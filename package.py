#!/usr/bin/env python3
"""Build the Space-RP Boards Manager package or install it in an Arduino IDE 2 profile."""
import argparse
import hashlib
import json
import re
from pathlib import Path
import shutil
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / "platform"
INDEX = "package_unknowrobot_index.json"
PLATFORM = "unknowrobot:rp2040"
PICO_INDEX = "package_rp2040_index.json"
# Digest of the six pinned tool records after normalization. The Arduino-Pico
# catalog changes over time, but these specific downloads must never drift.
TOOLS_SHA256 = "b2d827afb933e402f6afb46f4fc08297b5b56754e1c6b7b2c5ecb8e5f0ac416a"
VENDOR = PLATFORM.split(":")[0]
TOOL_VERSIONS = dict.fromkeys(("pqt-gcc", "pqt-mklittlefs", "pqt-openocd",
                               "pqt-picotool", "pqt-pioasm"), "5.0.0-9576866")
TOOL_VERSIONS["pqt-python3"] = "1.0.1-base-3a57aed-1"
DEFAULT_DATA = Path.home() / "Library/Arduino15"
PICO_ZIP = "rp2040-6.5.0.zip"
PICO_SHA256 = "87c6437523300457c18ccfa915142386497e7a05f8357dc9fcba328a4c413d21"
# Official releases from the Arduino Library Manager index. The IDE displays
# these shared libraries in the board menu unless the platform supplies them.
IDE_LIBRARIES = {
    "Ethernet-2.0.2": "e8688e417039c79d547d005f4deecbdaffde965823cfa79f64a18d67df1112d6",
    "Firmata-2.5.9": "281060ac597fd329fa700b60f6871385b1d8756802f0c83e3ba2516c3fef886b",
    "LiquidCrystal-1.0.7": "f7b14c42afbbdcfbe66073e6ef1e4cbaa03f5d11f52f9ab91c916b6ccac38434",
    "Stepper-1.1.3": "85e91305a7c2a853ce9201d8261f150241be8c840d05a9adaff78412dcf66f7e",
    "TFT-1.0.6": "00a4a29e43e06e5c22fe2294936784a69c94d13475d8624fa2239a1a6c6aa72b",
}
IDE_CLI = "/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli"
VERSION = next(line.split("=")[1] for line in (SOURCE / "platform.txt").read_text().splitlines()
               if line.startswith("version="))


def write_member(bundle, path, content, mode=0o100644):
    member = zipfile.ZipInfo(path)
    member.external_attr = mode << 16
    bundle.writestr(member, content, compress_type=zipfile.ZIP_DEFLATED)


def read_tools(index_path):
    """Read the pinned tool definitions at build time, never at install time."""
    if not index_path.is_file():
        raise SystemExit(f"Missing build input: {index_path}. Use --pico-index.")
    packages = json.loads(index_path.read_text(encoding="utf-8"))["packages"]
    upstream = next((p for p in packages if p["name"] in ("rp2040", VENDOR)), None)
    if upstream is None:
        raise SystemExit("Expected an Arduino-Pico or Unknow Robot tool catalog.")
    tools = []
    for name, version in sorted(TOOL_VERSIONS.items()):
        matches = [t for t in upstream["tools"] if (t["name"], t["version"]) == (name, version)]
        if len(matches) != 1:
            raise SystemExit(f"Expected one definition for {name}@{version}.")
        tool = matches[0]
        systems = {}
        for entry in tool["systems"]:
            host = entry["host"]
            if host in systems and entry != systems[host]:
                raise SystemExit(f"Conflicting entries for {name} on {host}.")
            systems[host] = entry
        tool["systems"] = [systems[host] for host in sorted(systems)]
        tools.append(tool)
    canonical = json.dumps(tools, sort_keys=True, separators=(",", ":")).encode()
    if hashlib.sha256(canonical).hexdigest() != TOOLS_SHA256:
        raise SystemExit("Tool metadata differs from the verified release. Review before updating.")
    return tools


# Space-RP has no on-board Bluetooth. Do not redistribute BlueKitchen BTstack,
# the Bluetooth-linked archive, or optional firmware images for other boards.
UNUSED = ("lib/rp2040/", "lib/rp2350-riscv/", "lib/rp2350/liblwip-bt.a",
          "pico-sdk/lib/btstack/", "pico-sdk/src/rp2_common/pico_btstack/",
          "pico-sdk/lib/mbedtls/tests/", "pico-sdk/tools/example_keys/",
          "cores/rp2040/BluetoothDebug.cpp", "cores/rp2040/sdkoverride/btstack_",
          "libraries/ESPHost/extras/firmware/", "libraries/iLabs_ESP-NOW/fw/",
          "libraries/iLabs_Hearth/fw/")
BT_LIBS = {"BTstackLib", "BluetoothAudio", "BluetoothHCI", "BluetoothHIDMaster",
           "HID_Bluetooth", "JoystickBT", "KeyboardBT", "MouseBT", "SerialBT"}


def without_btstack(content):
    # 6.5.0 includes this header and wrapper even for boards without Bluetooth.
    code = content.decode()
    code = code.replace("#include <pico/btstack_run_loop_async_context.h>", "")
    code, count = re.subn(r"    extern const btstack_run_loop_t \*__real_btstack_run_loop_async_context_get_instance.*?\n    }",
                          "", code, flags=re.S)
    if count != 1 or "btstack" in code:
        raise SystemExit("Review the upstream BTstack wrapper before packaging.")
    notice = "// Unknow Robot 2026-12-22: omitted the unused BTstack include and wrapper for Space-RP.\n"
    return (notice + code).encode()


def add_pico(bundle, name, pico_zip):
    # Referencing rp2040:rp2040 also imports its examples. Give Space-RP its
    # own copy of the build files and libraries, leaving the Pico install intact.
    with zipfile.ZipFile(pico_zip) as upstream:
        for item in upstream.infolist():
            if item.is_dir():
                continue
            path = item.filename.split("/", 1)[1]
            if path == "platform.txt":
                # Keep the original license and recipes, with one UF2 discovery service.
                lines = upstream.read(item).decode().splitlines(keepends=True)
                excluded = ("name=", "version=", "discovery.", "pluggable_discovery.",
                            "pluggable_monitor.")
                recipes = "".join(line for line in lines if not line.startswith(excluded))
                content = (SOURCE / path).read_bytes() + b"\n" + recipes.encode()
            else:
                if path.startswith("variants/") and path != "variants/generic/common.h":
                    continue
                if path.split("/")[0] in {"docs", "tests", ".github", "boards.txt",
                                         "package.json", ".readthedocs.yaml"}:
                    continue
                if "examples" in path.lower().split("/") or path.endswith((".ino", ".pde")):
                    continue
                # Space-RP uses the RP2350 Arm libraries. Omit unrelated binaries and SDK test data.
                if path.startswith(UNUSED) or (path.startswith("libraries/") and path.split("/")[1] in BT_LIBS):
                    continue
                content = upstream.read(item)
                if path == "cores/rp2040/lwip_wrap.cpp":
                    content = without_btstack(content)
            write_member(bundle, name + "/" + path, content, item.external_attr >> 16)


def add_ide_libraries(bundle, name, cache):
    # Package the real library sources without their example sketches. Never
    # edit Arduino15/libraries, which is shared with other boards.
    for release, expected in IDE_LIBRARIES.items():
        archive = cache / (release + ".zip")
        if not archive.is_file() or hashlib.sha256(archive.read_bytes()).hexdigest() != expected:
            raise SystemExit(f"Expected official library ZIP at {archive}. Use --library-cache.")
        library = release.rsplit("-", 1)[0]
        with zipfile.ZipFile(archive) as upstream:
            for item in upstream.infolist():
                path = item.filename.split("/", 1)[1]
                if item.is_dir() or "examples" in path.lower().split("/") or path.endswith((".ino", ".pde")):
                    continue
                write_member(bundle, f"{name}/libraries/{library}/{path}", upstream.read(item))


def make_zip(source, archive, name, pico_zip=None, library_cache=None):
    with zipfile.ZipFile(archive, "w") as bundle:
        if pico_zip:
            add_ide_libraries(bundle, name, library_cache or pico_zip.parent.parent / "libraries")
            add_pico(bundle, name, pico_zip)
            write_member(bundle, name + "/THIRD_PARTY.md", (ROOT / "THIRD_PARTY.md").read_bytes())
            write_member(bundle, name + "/tools/space_rp/package.py", (ROOT / "package.py").read_bytes())
        for path in sorted(source.rglob("*")):
            if pico_zip and path == SOURCE / "platform.txt":
                continue
            if path.is_file() and path.suffix in {".txt", ".properties", ".h", ".ino", ".cpp", ".c"}:
                write_member(bundle, name + "/" + path.relative_to(source).as_posix(), path.read_bytes())


def package(dest, pico_zip, pico_index, base_url=None, library_cache=None):
    tools = read_tools(pico_index)
    if not pico_zip.is_file() or hashlib.sha256(pico_zip.read_bytes()).hexdigest() != PICO_SHA256:
        raise SystemExit(f"Expected official Arduino-Pico 6.5.0 ZIP at {pico_zip}. Use --pico-archive.")
    dest.mkdir(parents=True, exist_ok=True)
    # Keep the archive name distinct from the early build cached by Arduino IDE.
    name = f"unknowrobot-space-rp-{VERSION}"
    archive = dest / (name + ".zip")
    make_zip(SOURCE, archive, name, pico_zip, library_cache)
    url = base_url.rstrip("/") + "/" + archive.name if base_url else archive.as_uri()
    release = {
        "name": "Unknow Robot", "architecture": "rp2040", "version": VERSION,
        "category": "Contributed", "boards": [{"name": "Space-RP"}],
        "url": url, "archiveFileName": archive.name,
        "checksum": "SHA-256:" + hashlib.sha256(archive.read_bytes()).hexdigest(),
        "size": str(archive.stat().st_size),
        "toolsDependencies": [
            {"packager": VENDOR, "name": t["name"], "version": t["version"]} for t in tools
        ],
        "help": {"online": "https://github.com/unknowrobot/Unknow-Robot-Core#readme"},
    }
    vendor = {"name": VENDOR, "maintainer": "Unknow Robot",
              "websiteURL": "https://github.com/unknowrobot/Unknow-Robot-Core",
              "platforms": [release], "tools": tools}
    index = dest / INDEX
    index.write_text(json.dumps({"packages": [vendor]}, indent=2) + "\n", encoding="utf-8")
    print(index.as_uri(), flush=True)
    return index, archive


def install(config, pico_zip, pico_index, library_cache=None):
    if not config.is_file():
        raise SystemExit(f"Missing Arduino IDE configuration: {config}")
    cli = IDE_CLI if Path(IDE_CLI).is_file() else shutil.which("arduino-cli")
    if not cli:
        raise SystemExit("Install Arduino CLI or Arduino IDE 2 first.")
    command = [cli, "--config-file", str(config)]

    def query(*args):
        return json.loads(subprocess.check_output([*command, *args, "--json"]))

    dirs = query("config", "get", "directories")
    data = Path(dirs["data"]).resolve()
    cache = Path(dirs.get("downloads") or data / "staging") / "packages"
    installed = {item["id"]: item["installed_version"]
                 for item in (query("core", "list").get("platforms") or [])}
    local = data / "UnknowRobot"
    uri = (local / INDEX).as_uri()
    urls = query("config", "get", "board_manager.additional_urls") or []
    if any(INDEX in url and url != uri for url in urls):
        raise SystemExit("An existing Unknow Robot index is already configured at another URL.")
    if PLATFORM in installed and uri not in urls:
        raise SystemExit("Another Unknow Robot installation already exists. Check Boards Manager.")

    target = data / "packages/unknowrobot/hardware/rp2040" / VERSION
    if installed.get(PLATFORM) == VERSION:
        for path in SOURCE.rglob("*"):
            if path.is_file() and not path.name.startswith("."):
                current = target / path.relative_to(SOURCE)
                actual = current.read_bytes() if current.is_file() else b""
                expected = path.read_bytes()
                if path == SOURCE / "platform.txt":
                    actual = actual[:len(expected)]  # Remaining lines are Arduino-Pico recipes.
                if actual != expected:
                    raise SystemExit("The installed files differ. Increment the package version and rebuild.")

    index, archive = package(local, pico_zip or cache / PICO_ZIP, pico_index, library_cache=library_cache)
    # CLI 1.5.1 reads file:// indexes but cannot fetch ZIP files using that scheme.
    # Preload the verified archive in the standard download cache for offline install.
    cache.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(archive, cache / archive.name)
    if uri not in urls:
        subprocess.run([*command, "config", "add", "board_manager.additional_urls",
                        index.as_uri()], check=True)
    subprocess.run([*command, "core", "install", f"{PLATFORM}@{VERSION}",
                    "--skip-post-install"], check=True)
    with zipfile.ZipFile(archive) as bundle:
        for member in bundle.namelist():
            if (target / member.split("/", 1)[1]).read_bytes() != bundle.read(member):
                raise SystemExit("The installed files differ. Increment the package version and rebuild.")
    subprocess.run([*command, "board", "details", "-b", PLATFORM + ":space_rp"], check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--install", action="store_true", help="install locally without uploading a sketch")
    action.add_argument("--base-url", help="HTTPS directory where the ZIP will be published")
    parser.add_argument("--config", type=Path, default=Path.home() / ".arduinoIDE/arduino-cli.yaml")
    parser.add_argument("--pico-index", type=Path, default=DEFAULT_DATA / PICO_INDEX,
                        help="Arduino-Pico or Unknow Robot catalog for verification of tool metadata")
    parser.add_argument("--pico-archive", type=Path, help="original rp2040-6.5.0.zip")
    parser.add_argument("--library-cache", type=Path, help="Arduino staging/libraries directory")
    args = parser.parse_args()
    if not args.pico_index.is_file() and args.pico_index == DEFAULT_DATA / PICO_INDEX:
        args.pico_index = DEFAULT_DATA / INDEX
    if args.install:
        install(args.config, args.pico_archive, args.pico_index, args.library_cache)
    else:
        if args.base_url and not args.base_url.startswith("https://"):
            parser.error("--base-url requires an HTTPS URL")
        package(ROOT / "dist", args.pico_archive or
                DEFAULT_DATA / "staging/packages" / PICO_ZIP, args.pico_index, args.base_url,
                args.library_cache)
        make_zip(SOURCE / "libraries/SpaceRP", ROOT / "dist" / f"SpaceRP-{VERSION}.zip", "SpaceRP")

"""Check board examples including the IDE libraries shown in the same menu."""
import json
from pathlib import Path
import shutil
import subprocess

cli = "/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli"
if not Path(cli).is_file():
    cli = shutil.which("arduino-cli") or "arduino-cli"
output = subprocess.check_output([
    cli, "--config-file", str(Path.home() / ".arduinoIDE/arduino-cli.yaml"),
    "lib", "list", "--all", "--fqbn", "unknowrobot:rp2040:space_rp", "--json",
])
libraries = [entry["library"] for entry in json.loads(output)["installed_libraries"]]
examples = sorted(
    (lib["name"], Path(path).name)
    for lib in libraries if lib["location"] in ("platform", "ide")
    for path in lib.get("examples", [])
)
expected = [("SpaceRP", name) for name in (
    "1_ButtonAndLED", "2_WaitButton", "3_SelectProgram", "4_MotorControl", "5_ReadSensor16CH", "6_BoardTestCode"
)]
if examples != expected:
    raise SystemExit(f"Unexpected board example list: {examples}")
print("PASS", examples)

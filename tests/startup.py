"""Check the first two setup statements in every shipped example without a board."""
import re
from pathlib import Path

examples = Path(__file__).resolve().parents[1] / "platform/libraries/SpaceRP/examples"
sketches = sorted(folder / (folder.name + ".ino") for folder in examples.iterdir() if folder.is_dir())
expected = {"1_ButtonAndLED", "2_WaitButton", "3_SelectProgram", "4_MotorControl", "5_ReadSensor16CH", "6_BoardTestCode"}
if {sketch.stem for sketch in sketches} != expected:
    raise SystemExit(f"Expected exactly {sorted(expected)}")

for sketch in sketches:
    source = re.sub(r"//[^\n]*|/\*.*?\*/", "", sketch.read_text(encoding="utf-8"), flags=re.S)
    setup = re.search(r"\bvoid\s+setup\s*\(\s*\)\s*\{", source)
    if not setup:
        raise SystemExit(f"{sketch.name}: missing setup()")
    body = re.sub(r"\s+", "", source[setup.end():]).split("}", 1)[0]
    if not body.startswith("Blink(5,50);delay(250);"):
        raise SystemExit(f"{sketch.name}: expected five 50 ms blinks and a 250 ms pause first")
    if sketch.stem == "4_MotorControl":
        wait = re.search(r"\bOK\(\);", body)
        motion = re.search(r"\b(?:Motor[12]?|Move)\(", body)
        if not wait or not motion or wait.end() > motion.start():
            raise SystemExit("4_MotorControl must wait for OK before the first motor command")
    print("PASS", sketch.name)

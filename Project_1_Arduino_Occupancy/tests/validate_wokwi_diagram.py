#!/usr/bin/env python3
"""Validate the Wokwi circuit JSON and its declared LiquidCrystal dependency."""
import json
import pathlib
import sys

root = pathlib.Path(__file__).resolve().parents[1]
diagram_path = root / "wokwi" / "diagram.json"
sketch_path = root / "wokwi" / "sketch.ino"
libraries_path = root / "wokwi" / "libraries.txt"


def fail(message: str) -> None:
    print(f"FAIL: {message}", file=sys.stderr)
    raise SystemExit(1)


try:
    diagram = json.loads(diagram_path.read_text(encoding="utf-8"))
except (OSError, json.JSONDecodeError) as error:
    fail(f"cannot parse Wokwi diagram: {error}")

parts = {part.get("id"): part for part in diagram.get("parts", [])}
if diagram.get("version") != 1:
    fail("diagram version must be 1")
if len(parts) != len(diagram.get("parts", [])):
    fail("part identifiers must be unique")

required_types = {
    "uno": "wokwi-arduino-uno",
    "lcd": "wokwi-lcd1602",
    "entryBtn": "wokwi-pushbutton",
    "exitBtn": "wokwi-pushbutton",
    "greenLed": "wokwi-led",
    "redLed": "wokwi-led",
    "greenResistor": "wokwi-resistor",
    "redResistor": "wokwi-resistor",
}
for part_id, expected_type in required_types.items():
    if part_id not in parts or parts[part_id].get("type") != expected_type:
        fail(f"required part {part_id!r} must be {expected_type!r}")

connections = diagram.get("connections", [])
pairs = {
    frozenset((connection[0], connection[1]))
    for connection in connections
    if len(connection) >= 2
}
required_connections = [
    ("uno:5V", "lcd:VDD"), ("uno:GND.1", "lcd:VSS"),
    ("lcd:RW", "uno:GND.1"), ("uno:12", "lcd:RS"),
    ("uno:11", "lcd:E"), ("uno:5", "lcd:D4"),
    ("uno:4", "lcd:D5"), ("uno:3", "lcd:D6"),
    ("uno:2", "lcd:D7"), ("uno:5V", "lcd:A"),
    ("uno:GND.1", "lcd:K"),
    ("uno:7", "entryBtn:1.l"), ("entryBtn:2.l", "uno:GND.1"),
    ("uno:8", "exitBtn:1.l"), ("exitBtn:2.l", "uno:GND.1"),
    ("uno:9", "greenResistor:1"), ("greenResistor:2", "greenLed:A"),
    ("greenLed:C", "uno:GND.1"), ("uno:10", "redResistor:1"),
    ("redResistor:2", "redLed:A"), ("redLed:C", "uno:GND.1"),
]
for left, right in required_connections:
    if frozenset((left, right)) not in pairs:
        fail(f"missing connection {left} <-> {right}")

for resistor_id in ("greenResistor", "redResistor"):
    if parts[resistor_id].get("attrs", {}).get("value") != "220":
        fail(f"{resistor_id} must be 220 ohms")

try:
    libraries = [
        line.strip()
        for line in libraries_path.read_text(encoding="utf-8").splitlines()
        if line.strip() and not line.lstrip().startswith("#")
    ]
except OSError as error:
    fail(f"cannot read Wokwi libraries.txt: {error}")
if "LiquidCrystal" not in libraries:
    fail("Wokwi libraries.txt must include LiquidCrystal")

sketch = sketch_path.read_text(encoding="utf-8")
required_code = [
    "#include <LiquidCrystal.h>",
    "LiquidCrystal lcd(LCD_RS, LCD_ENABLE, LCD_D4, LCD_D5, LCD_D6, LCD_D7)",
    "INPUT_PULLUP", "malloc(sizeof(OccupancyRecord))", "millis()",
    "ENTRY_BUTTON_PIN = 7", "EXIT_BUTTON_PIN = 8",
    "GREEN_LED_PIN = 9", "RED_LED_PIN = 10",
]
for marker in required_code:
    if marker not in sketch:
        fail(f"sketch is missing required marker: {marker}")
if "delay(" in sketch:
    fail("blocking delay() is not permitted")

print(
    "Wokwi validation passed: required components, 21 connections, "
    "220-ohm LED resistors and LiquidCrystal library manifest are present."
)

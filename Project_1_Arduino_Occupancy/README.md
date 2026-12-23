# Project 1 — Smart Occupancy Monitoring and Access Control

## Objective

Simulate a facility occupancy counter on an Arduino Uno. Two pull-up push buttons represent entry and exit. A 16×2 LCD shows current and remaining capacity; green/red LEDs indicate available/full status.

## Hardware

- Arduino Uno; 16×2 LCD compatible with the `LiquidCrystal` library
- Two momentary push buttons
- Green and red LEDs with suitable current-limiting resistors
- 10 kΩ LCD contrast potentiometer (or suitable contrast arrangement)
- Breadboard and jumper wires

## Pin map

| Signal | Arduino pin |
|---|---:|
| LCD RS, E | 12, 11 |
| LCD D4–D7 | 5, 4, 3, 2 |
| Entry button | 7 (button to GND) |
| Exit button | 8 (button to GND) |
| Green LED | 9 (through resistor) |
| Red LED | 10 (through resistor) |

Buttons use `INPUT_PULLUP`, so an unpressed button reads HIGH and a press reads LOW. LED cathodes connect to GND. Confirm the LCD pin numbering against the module before wiring.

## Build and run

1. Create an Arduino Uno circuit in Tinkercad Circuits.
2. Wire components using `documentation/pin_connections.md`.
3. Add the source from `src/occupancy_monitor.ino`.
4. Select Arduino Uno and start simulation.
5. Open the Serial Monitor and test all scenarios in `tests/manual_test_cases.md`.

The capacity is configured by `MAX_CAPACITY` in the sketch. The sketch allocates an `OccupancyRecord` with `malloc()` at startup and checks the allocation result. The record intentionally remains allocated for the lifetime of the running sketch because `loop()` uses it continuously; reset/power-off reclaims the Arduino memory. Arduino Uno SRAM is limited: do not increase fields or capacity storage unnecessarily.

## Required programming concepts

- `struct OccupancyRecord` groups occupancy state.
- A pointer accesses and modifies the record.
- `malloc()` allocates the record; allocation failure is checked.
- `millis()` drives debounce and periodic display refresh without `delay()`.
- Invalid entry/exit attempts are rejected and logged to Serial.

## Wokwi source-controlled circuit\n\nA synchronized Wokwi project is available in `wokwi/`. Replace both `diagram.json` and `sketch.ino` in a new Wokwi Arduino Uno project with these files. The JSON defines the LCD, buttons, LEDs, resistors and all virtual wires. Wokwi is supplementary; the assignment specifically names Tinkercad, so use Tinkercad for the graded circuit evidence unless the lecturer approves Wokwi as a substitute. Run `python3 tests/validate_wokwi_diagram.py` and `bash tests/verify_wokwi_sync.sh` to validate the circuit description and keep the two sketches synchronized.\n\n## Evidence

Capture real screenshots in `screenshots/` after simulation: full wiring, startup state, entry, exit, full capacity, rejected entry, zero occupancy, rejected exit and Serial Monitor messages. No placeholder image is treated as evidence.

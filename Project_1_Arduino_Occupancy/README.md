# Project 1 — Smart Occupancy Monitoring and Access Control

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Controller:** Arduino Uno R3  
**Primary simulator:** Wokwi  
**Maximum occupancy:** 10 people

## Live simulation

[Open Smart Occupancy Monitoring in Wokwi](https://wokwi.com/projects/484587573021609985)

The share link opens the interactive simulator. The repository copy of the project files is under `wokwi/`; the primary source is under `src/`.

## 1. Purpose

The system models a small facility entrance counter. An ENTRY button represents a person entering and an EXIT button represents a person leaving. A 16×2 LCD reports current occupancy and remaining capacity. The green LED indicates that space is available; the red LED indicates that the facility is full.

The implementation uses non-blocking input polling, a 35 ms debounce interval based on `millis()`, a 250 ms LCD refresh interval and a dynamically allocated `OccupancyRecord`.

## 2. Functional behaviour

| Condition | Occupancy change | Green LED | Red LED | Serial output |
|---|---:|---|---|---|
| Startup | 0 / 10 | ON | OFF | Ready message and statistics |
| Valid ENTRY | +1 | ON until full | ON only at 10 | ENTRY accepted + statistics |
| Valid EXIT | -1 | ON | OFF | EXIT accepted + statistics |
| ENTRY at 10 | None | OFF | ON | Capacity rejection |
| EXIT at 0 | None | ON | OFF | Zero-occupancy rejection |

The invariant is always `0 <= currentOccupancy <= maximumCapacity`.

## 3. Wokwi project files

| File | Purpose |
|---|---|
| `wokwi/diagram.json` | Arduino Uno, LCD1602, two pushbuttons, two status LEDs, two 220 Ω resistors and 21 virtual connections |
| `wokwi/sketch.ino` | Wokwi sketch; synchronized with primary source |
| `wokwi/libraries.txt` | LiquidCrystal dependency |
| `src/occupancy_monitor.ino` | Primary Arduino source used by the repository and CI |

The uploaded Wokwi diagram and sketch supplied for this refresh already match the repository files byte-for-byte. The implementation and pin assignments have been retained.

## 4. Run the Wokwi simulation

1. Open the [live Wokwi project](https://wokwi.com/projects/484587573021609985).
2. Confirm the project contains an Arduino Uno R3, LCD1602, green ENTRY button, red EXIT button, green/red status LEDs and two 220 Ω resistors.
3. Compare the live project files with `wokwi/diagram.json` and `wokwi/sketch.ino` in the repository.
4. Confirm the LiquidCrystal library is available. The dependency is listed in `wokwi/libraries.txt`.
5. Start the simulation.
6. Open Serial Monitor at 9600 baud.
7. Test entry, exit, capacity 10, rejected entry at capacity and rejected exit at zero.
8. Save the Wokwi project and capture genuine screenshots of the running simulator.

The virtual LCD1602 is used directly. This diagram does not contain a physical breadboard or a contrast potentiometer; do not add those parts when reproducing this Wokwi design.

## 5. Pin mapping

| Function | Arduino Uno pin |
|---|---:|
| LCD RS | D12 |
| LCD E | D11 |
| LCD D4 | D5 |
| LCD D5 | D4 |
| LCD D6 | D3 |
| LCD D7 | D2 |
| ENTRY button | D7 |
| EXIT button | D8 |
| Green LED | D9 through 220 Ω resistor |
| Red LED | D10 through 220 Ω resistor |

Both buttons are active-low and connect to GND. The sketch configures `INPUT_PULLUP`; a released button reads HIGH and a pressed button reads LOW. Both LED cathodes connect to GND.

See [pin connections](documentation/pin_connections.md) and [circuit operation](documentation/circuit_operation.md).

## 6. Build and automated checks

Run from the repository root:

~~~bash
bash Project_1_Arduino_Occupancy/tests/verify_sketch.sh
python3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.py
bash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh
~~~

The repository-wide `make check` runs these checks. GitHub Actions also compiles the sketch for Arduino Uno. These checks validate source structure, diagram connections, source synchronization and compilation; they do not replace operating the live Wokwi simulation.

## 7. Manual tests and evidence

- Test cases: `tests/manual_test_cases.md`
- Manual results: `tests/manual_test_results.md` (remain PENDING until actually run)
- Expected Serial output: `tests/expected_serial_output.txt`
- Evidence destination: `screenshots/` or the central `evidence/screenshots/` folder

Suggested live captures:

- Complete Wokwi circuit.
- Initial LCD state at 0/10.
- Accepted entry and exit.
- Full capacity at 10/10 with red LED ON.
- Rejected entry at capacity.
- Return to zero with green LED ON.
- Rejected exit at zero.
- Serial Monitor showing accepted/rejected counters.

Do not mark manual tests as passed until you have observed the live Wokwi behavior. Do not describe generated wiring artwork as a simulator screenshot.

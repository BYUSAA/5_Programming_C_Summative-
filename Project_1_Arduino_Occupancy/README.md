# Project 1 - Smart Occupancy Monitoring and Access Control System

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Controller:** Arduino Uno R3  
**Maximum occupancy:** 10 people  
**Required simulator:** Tinkercad Circuits

## 1. Purpose

This project simulates a small facility entrance counter. An ENTRY pushbutton represents a person entering and an EXIT pushbutton represents a person leaving. A 16x2 LCD reports current and remaining capacity. Green means at least one place remains; red means the facility is full.

The implementation is deliberately non-blocking: it polls the inputs continuously, debounces each button using `millis()`, and refreshes the LCD on a timed schedule. A bounded, dynamically allocated `OccupancyRecord` stores the system state and event counters.

## 2. Functional behaviour

| Condition | Occupancy change | Green LED | Red LED | Serial output |
|---|---|---|---|---|
| Startup | 0 / 10 | ON | OFF | Ready message and statistics |
| Valid ENTRY | +1 | ON until full | ON only at 10 | ENTRY accepted + statistics |
| Valid EXIT | -1 | ON | OFF | EXIT accepted + statistics |
| ENTRY at 10 | None | OFF | ON | Capacity rejection |
| EXIT at 0 | None | ON | OFF | Zero-occupancy rejection |

The occupancy invariant is always:

`0 <= currentOccupancy <= maximumCapacity`

## 3. Hardware and wiring

See:
- [Component inventory](documentation/component_inventory.md)
- [Pin connections](documentation/pin_connections.md)
- [Circuit operation](documentation/circuit_operation.md)

Important: fit the pushbuttons across the breadboard centre trench and wire each input to GND; the sketch uses `INPUT_PULLUP`, so pressed = LOW. Connect a suitable current-limiting resistor in series with each LED. Use a 10 kOhm potentiometer for LCD contrast in Tinkercad.

## 4. Source code

Primary Arduino source:

`src/occupancy_monitor.ino`

The Wokwi circuit in `wokwi/` is a code-driven development aid. It is not a substitute for the assignment's named Tinkercad simulation unless the instructor explicitly approves that substitution.

## 5. Run in Tinkercad

1. Open [Tinkercad Circuits](https://www.tinkercad.com/).
2. Create a circuit and add Arduino Uno R3, breadboard, LCD 16x2, two pushbuttons, green/red LEDs, current-limiting resistors and a 10 kOhm potentiometer.
3. Connect the components using `documentation/pin_connections.md`.
4. Select Code -> Text, paste the complete `src/occupancy_monitor.ino` and replace any starter code.
5. Start Simulation and open Serial Monitor at 9600 baud.
6. Run all cases in `tests/manual_test_cases.md`; record observed results in `tests/manual_test_results.md`.
7. Capture genuine screenshots of the actual running Tinkercad simulation in `screenshots/` or the central `evidence/screenshots/` folder.

## 6. Build check

The GitHub Actions workflow compiles the sketch for Arduino Uno using Arduino CLI and the LiquidCrystal library. That check proves the sketch compiles for the target board; it does not prove a correctly wired or functioning live circuit.

## 7. Test and evidence

- Automated checks: `tests/verify_sketch.sh`, `tests/validate_wokwi_diagram.py`, and `tests/verify_wokwi_sync.sh`.
- Manual cases: `tests/manual_test_cases.md`.
- Live results: `tests/manual_test_results.md` (leave pending until actually observed in Tinkercad).
- Expected Serial output: `tests/expected_serial_output.txt`.

Do not mark manual tests as passed or describe generated wiring artwork as a Tinkercad screenshot until the simulator has actually been operated.

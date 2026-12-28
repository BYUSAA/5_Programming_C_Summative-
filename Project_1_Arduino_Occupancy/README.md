# Project 1 — Smart Occupancy Monitoring and Access Control

**Board:** Arduino Uno R3  
**Maximum capacity:** 10 people  
**Primary source:** `src/occupancy_monitor.ino`  
**Current simulator project:** [Open the Wokwi circuit](https://wokwi.com/projects/484587573021609985)

## Assessment-platform note

The assignment wording specifies Arduino simulation in **Tinkercad**. The repository implementation and linked circuit currently use **Wokwi**. These are different services. Confirm with the lecturer that Wokwi is acceptable or recreate and test the same design in Tinkercad before submission. This README does not claim that the Wokwi circuit is a Tinkercad circuit.

## Purpose and operation

Two active-low pushbuttons model entry and exit. Each accepted press changes the occupancy count by one. The LCD1602 displays the current occupancy and available spaces. The green LED is on while capacity remains; the red LED is on at full capacity. Invalid entry and exit attempts are rejected and reported to the Serial Monitor.

The implementation enforces the invariant:

`0 <= currentOccupancy <= maximumCapacity`

| State/event | Count behavior | Green LED | Red LED |
|---|---|---|---|
| Startup / zero occupancy | 0 of 10 | ON | OFF |
| Accepted entry below capacity | Increase by 1 | ON | OFF |
| Accepted exit above zero | Decrease by 1 | ON | OFF |
| Full occupancy | 10 of 10 | OFF | ON |
| Entry while full | Count unchanged; error reported | OFF | ON |
| Exit while empty | Count unchanged; error reported | ON | OFF |

## Programming concepts

- `OccupancyRecord` groups current/max occupancy and accepted/rejected event counters.
- Functions receive pointers to the record and button state; validation and updates operate through those pointers.
- `malloc()` allocates one `OccupancyRecord` during `setup()`, and the allocation is checked before use.
- `millis()` drives a 35 ms stable-state button debounce and a 250 ms periodic LCD refresh. The loop does not use `delay()`.
- Serial communication runs at 9600 baud and reports startup statistics, accepted events, rejected events and current totals.
- The allocated record remains in use for the lifetime of the Arduino program. The sketch has no shutdown path, so it does not call `free()` during normal operation; explain this embedded-lifetime decision during the demonstration.

## Circuit and pin mapping

| Component/function | Connection |
|---|---|
| LCD RS / E | D12 / D11 |
| LCD D4 / D5 / D6 / D7 | D5 / D4 / D3 / D2 |
| ENTRY button | D7 to GND; `INPUT_PULLUP` |
| EXIT button | D8 to GND; `INPUT_PULLUP` |
| Green LED | D9 through 220 Ω resistor to LED anode; cathode to GND |
| Red LED | D10 through 220 Ω resistor to LED anode; cathode to GND |
| LCD supply | VDD to 5V; VSS and RW to GND |
| LCD backlight | A to 5V; K to GND |

The Wokwi diagram uses a virtual LCD1602 directly, with two buttons, two LEDs, two resistors and 21 virtual connections. It does not contain a separate physical breadboard or LCD contrast potentiometer. See [pin connections](documentation/pin_connections.md), [component inventory](documentation/component_inventory.md) and [circuit operation](documentation/circuit_operation.md).

## Run and validate

1. Open the [Wokwi project](https://wokwi.com/projects/484587573021609985).
2. Start the simulation and open Serial Monitor at 9600 baud.
3. Test an accepted entry, an accepted exit, capacity 10, entry while full, return to zero and exit while empty.
4. Check the LCD, both LEDs and Serial Monitor after each event.
5. Save genuine screenshots only after the live simulation has been operated.

From the repository root:

```bash
bash Project_1_Arduino_Occupancy/tests/verify_sketch.sh
python3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.py
bash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh
```

These commands validate source structure, diagram connections and source synchronization. GitHub Actions also compiles the sketch for Arduino Uno. They do not prove live button/LCD/LED behavior.

## Test records and evidence

- Manual cases: `tests/manual_test_cases.md`
- Observed manual results: `tests/manual_test_results.md`
- Expected Serial output reference: `tests/expected_serial_output.txt`
- Project screenshots: `screenshots/`
- Shared screenshots: `../evidence/screenshots/`

Keep manual test results marked PENDING until each live case has been executed and recorded. The Wokwi project is the current simulation evidence; it must not be labelled Tinkercad evidence.

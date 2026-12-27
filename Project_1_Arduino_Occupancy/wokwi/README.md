# Wokwi project — Smart Occupancy Monitoring

**Live simulator:** [Open the project in Wokwi](https://wokwi.com/projects/484587573021609985)  
**Board:** Arduino Uno R3  
**Capacity:** 10 people  
**Serial Monitor:** 9600 baud

This directory is the checked-in, reproducible Wokwi project and is the primary simulator workflow for Project 1.

## Project files

- `diagram.json` — virtual components and wiring.
- `sketch.ino` — Arduino implementation used by the Wokwi project.
- `libraries.txt` — LiquidCrystal library dependency.

The primary implementation remains `../src/occupancy_monitor.ino`. The synchronization test requires it to remain byte-for-byte identical to this folder's `sketch.ino`. Update both together whenever an intentional code change is made.

## Circuit inventory

| Component | Quantity | Wokwi identifier |
|---|---:|---|
| Arduino Uno R3 | 1 | `uno` |
| LCD1602 | 1 | `lcd` |
| ENTRY pushbutton | 1 | `entryBtn` |
| EXIT pushbutton | 1 | `exitBtn` |
| Green AVAILABLE LED | 1 | `greenLed` |
| Red FULL LED | 1 | `redLed` |
| 220 Ω resistor | 2 | `greenResistor`, `redResistor` |

The diagram contains 21 connections. It uses the Wokwi LCD1602 model directly; a separate breadboard and LCD contrast potentiometer are not part of this virtual circuit.

## Open and run

1. Open the [live Wokwi project](https://wokwi.com/projects/484587573021609985).
2. Confirm the circuit and source correspond to the repository files.
3. Confirm the LiquidCrystal library is available. Its dependency is recorded in `libraries.txt`.
4. Click **Start Simulation**.
5. Open the Serial Monitor at **9600 baud**.
6. Click and release ENTRY or EXIT to generate a debounced event.

To recreate the project in a new Wokwi workspace, use the contents of `diagram.json` and `sketch.ino`, then add the LiquidCrystal library listed in `libraries.txt`.

## Pin mapping

| Function | Uno pin / connection |
|---|---|
| LCD RS / E | D12 / D11 |
| LCD D4–D7 | D5 / D4 / D3 / D2 |
| ENTRY button | D7 to GND, `INPUT_PULLUP` |
| EXIT button | D8 to GND, `INPUT_PULLUP` |
| Green LED | D9 → 220 Ω resistor → LED anode; cathode to GND |
| Red LED | D10 → 220 Ω resistor → LED anode; cathode to GND |
| LCD supply | VDD to 5V; VSS and RW to GND |
| LCD backlight | A to 5V; K to GND |

## Expected behavior

| Test | Expected result |
|---|---|
| Startup | LCD: Inside 0/10 and Available 10; green ON, red OFF |
| ENTRY once | Occupancy becomes 1/10 |
| EXIT once | Occupancy decreases by one |
| Fill to capacity | LCD shows 10/10; green OFF, red ON |
| ENTRY while full | Count stays at 10; rejection appears in Serial Monitor |
| Return to empty | LCD shows 0/10; green ON, red OFF |
| EXIT while empty | Count stays at zero; rejection appears in Serial Monitor |

Press and release each button distinctly. The sketch uses a 35 ms debounce interval and registers a stable press transition. LCD refresh uses a 250 ms timer and does not block input polling.

## Validation

Run from the repository root:

~~~bash
python3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.py
bash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh
bash Project_1_Arduino_Occupancy/tests/verify_sketch.sh
~~~

These checks validate the checked-in project files. Record live test observations and screenshot filenames in `../tests/manual_test_results.md` only after operating the simulator.

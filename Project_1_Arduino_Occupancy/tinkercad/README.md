# Tinkercad Circuits - build and verification hand-off

The assignment requires a real Tinkercad Circuits simulation. The repository provides the synchronized sketch and a wiring reference; this guide describes how to assemble the assessed circuit in the Tinkercad editor.

## Required components

| Component | Quantity |
|---|---:|
| Arduino Uno R3 | 1 |
| Breadboard | 1 |
| 16x2 LCD (parallel/HD44780) | 1 |
| Momentary pushbutton | 2 |
| Green LED | 1 |
| Red LED | 1 |
| 220-330 ohm LED resistor | 2 |
| 10 kOhm potentiometer | 1 |
| Jumper wires | As required |

## Wiring

1. Connect Arduino 5V and GND to the breadboard power rails.
2. LCD VSS to GND, VDD to 5V, RW to GND, and VO to the potentiometer wiper.
3. Potentiometer outer legs connect to 5V and GND.
4. LCD RS to D12, E to D11, D4 to D5, D5 to D4, D6 to D3, and D7 to D2.
5. Place each button across the breadboard centre trench. Connect one side of ENTRY to D7 and the opposite side to GND. Connect EXIT similarly to D8 and GND. The sketch uses INPUT_PULLUP; pressed reads LOW.
6. Connect D9 through a 220-330 ohm resistor to the green LED anode; connect its cathode to GND.
7. Connect D10 through a 220-330 ohm resistor to the red LED anode; connect its cathode to GND.
8. Connect LCD A/K according to the module's backlight requirements (normally A to 5V through current limiting if not built in; K to GND).

## Load the code

Open ../src/occupancy_monitor.ino, copy the complete file into Tinkercad Code -> Text, and run the circuit. Set Serial Monitor to 9600 baud and adjust the contrast potentiometer until the characters are clear.

## Test cases to demonstrate

- Initial state: Inside 0/10, Available 10, green ON, red OFF.
- One ENTRY: 1/10 and Available 9.
- One EXIT: occupancy decreases by one.
- Ten ENTRY presses: 10/10, Available 0, green OFF, red ON.
- An additional ENTRY: count remains 10 and Serial reports rejection.
- Ten EXIT presses: occupancy returns to zero; green ON and red OFF.
- An additional EXIT: count remains zero and Serial reports rejection.
- A held button does not generate repeated events without a new press because the input is debounced.

## Evidence discipline

Capture screenshots while the simulation is running. A stopped editor view can prove that a design exists, but it does not prove the behavior. Record the actual simulation date, share URL and results in tests/manual_test_results.md; do not pre-mark tests as passed.

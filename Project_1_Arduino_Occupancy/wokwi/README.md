# Wokwi supplementary project

This folder contains a code-driven Wokwi version of the Arduino occupancy circuit.

## Files

- `diagram.json`: the Arduino Uno, LCD1602, two labelled push buttons, two LEDs, LED resistors and virtual wiring.
- `sketch.ino`: the synchronized Arduino sketch used by the repository.

## Open in Wokwi

1. Open https://wokwi.com/projects/new/arduino-uno.
2. Replace the project's `diagram.json` with this folder's `diagram.json`.
3. Replace `sketch.ino` with this folder's `sketch.ino`.
4. Save, then press Start Simulation.
5. Open Serial Monitor at 9600 baud.
6. Press ENTRY and EXIT to test the occupancy boundaries.

The virtual Wokwi design connects wires directly between simulated component pins. A physical breadboard is not needed by Wokwi. For the assignment's Tinkercad requirement, recreate the same pin map on a real virtual breadboard in Tinkercad and capture genuine Tinkercad screenshots. Wokwi is supplementary unless the instructor explicitly approves it as a replacement.

## Pin mapping

| Function | Uno pin |
|---|---:|
| LCD RS / E | D12 / D11 |
| LCD D4-D7 | D5 / D4 / D3 / D2 |
| ENTRY button | D7 to GND, INPUT_PULLUP |
| EXIT button | D8 to GND, INPUT_PULLUP |
| Green LED | D9 through 220 ohm resistor to LED anode; cathode to GND |
| Red LED | D10 through 220 ohm resistor to LED anode; cathode to GND |

The LCD uses the standard LiquidCrystal 4-bit interface. The LCD contrast pin is not simulated by Wokwi's LCD1602 model.

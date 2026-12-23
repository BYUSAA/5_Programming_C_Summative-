# Wokwi supplementary project

This folder is a complete code-driven Wokwi project for developing and checking the Arduino occupancy logic. It is supplementary to the assignment's required Tinkercad Circuits evidence.

## Files

- diagram.json: Arduino Uno, LCD1602, two labelled pushbuttons, two status LEDs, LED resistors and virtual wiring.
- sketch.ino: the primary Arduino sketch, synchronized with ../src/occupancy_monitor.ino.
- libraries.txt: Wokwi Library Manager manifest. It installs the LiquidCrystal library required by the sketch.

## Open in Wokwi

1. Open https://wokwi.com/projects/new/arduino-uno.
2. Replace the project's diagram.json with this folder's diagram.
3. Replace sketch.ino with this folder's sketch.
4. Add the line in libraries.txt to the Wokwi Library Manager (or copy the file into the project).
5. Save, then press Start Simulation.
6. Open Serial Monitor at 9600 baud.
7. Press ENTRY and EXIT and verify the 0-to-10 capacity boundaries.

The standard Wokwi LCD1602 model does not simulate the LCD contrast voltage at V0. The actual Tinkercad circuit should use a 10 kOhm potentiometer between 5V and GND with its wiper connected to LCD V0.

## Pin mapping

| Function | Uno pin / connection |
|---|---|
| LCD RS / E | D12 / D11 |
| LCD D4-D7 | D5 / D4 / D3 / D2 |
| ENTRY button | D7 to GND, INPUT_PULLUP |
| EXIT button | D8 to GND, INPUT_PULLUP |
| Green LED | D9 through 220 ohm resistor to LED anode; cathode to GND |
| Red LED | D10 through 220 ohm resistor to LED anode; cathode to GND |
| LCD supply | VDD to 5V; VSS and RW to GND |
| LCD backlight | A to 5V (current limiting as required); K to GND |
| LCD contrast (Tinkercad) | 10 kOhm potentiometer ends to 5V/GND; wiper to V0 |

For Tinkercad, use a breadboard and place each pushbutton across the centre trench. The button input is active-low; do not add a pull-down resistor.

## Assessment boundary

Wokwi is useful for development, but the assignment specifically names Tinkercad. Recreate the wiring in Tinkercad, run the simulation and save genuine screenshots of the actual running circuit before marking the manual test cases as passed.

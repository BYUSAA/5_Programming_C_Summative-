# Wokwi pin connections

The following table matches `wokwi/diagram.json` and `src/occupancy_monitor.ino`.

## Arduino Uno pin map

| Uno pin / supply | Wokwi component pin | Description |
|---|---|---|
| D12 | LCD RS | Register select |
| D11 | LCD E | Enable |
| D5 | LCD D4 | LCD data bit 4 |
| D4 | LCD D5 | LCD data bit 5 |
| D3 | LCD D6 | LCD data bit 6 |
| D2 | LCD D7 | LCD data bit 7 |
| D7 | ENTRY button terminal 1 | Active-low input |
| D8 | EXIT button terminal 1 | Active-low input |
| D9 | Green LED anode through 220 Ω resistor | Available-capacity indication |
| D10 | Red LED anode through 220 Ω resistor | Full-capacity indication |
| 5V | LCD VDD and LCD backlight A | Positive supply |
| GND | LCD VSS, LCD RW, LCD K, both button terminal 2 pins and both LED cathodes | Common ground |

LCD D0–D3 are unused because the sketch operates the LCD in 4-bit mode.

## Pushbutton behavior

Each pushbutton connects its signal terminal to the assigned digital input and its other terminal to GND. The sketch configures both pins as `INPUT_PULLUP`:

- Released button: HIGH.
- Pressed button: LOW.

No external pull-down resistor is used.

## LED wiring

- Green: Arduino D9 → 220 Ω resistor → green LED anode; green LED cathode → GND.
- Red: Arduino D10 → 220 Ω resistor → red LED anode; red LED cathode → GND.

Each LED has its own series resistor.

## Wokwi LCD model

The Wokwi diagram uses the virtual LCD1602 component directly. The model does not expose the LCD contrast input as a separately wired potentiometer connection. A breadboard and contrast potentiometer are therefore not part of this checked-in Wokwi design.

## Wiring validation

Run:

~~~bash
python3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.py
bash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh
~~~

The validator checks the required component identifiers, all 21 expected connections, the two 220 Ω resistor values and the LiquidCrystal dependency.

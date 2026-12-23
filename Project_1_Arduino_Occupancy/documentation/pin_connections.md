# Pin connections

## Arduino Uno pin map

| Uno pin | Component pin | Description |
|---|---|---|
| D12 | LCD RS | Register select |
| D11 | LCD E | Enable |
| D5 | LCD D4 | LCD data bit 4 |
| D4 | LCD D5 | LCD data bit 5 |
| D3 | LCD D6 | LCD data bit 6 |
| D2 | LCD D7 | LCD data bit 7 |
| D7 | ENTRY pushbutton terminal 1 | Active-low input |
| D8 | EXIT pushbutton terminal 1 | Active-low input |
| D9 | Green LED anode through resistor | Available-capacity indication |
| D10 | Red LED anode through resistor | Full-capacity indication |
| 5V | LCD VDD and potentiometer outer terminal | Positive supply |
| GND | LCD VSS, LCD RW, button terminal 2 and LED cathodes | Common ground |

LCD D0-D3 are not used in 4-bit mode and should remain disconnected.

## LCD contrast and backlight

- LCD VO connects to the centre/wiper pin of a 10 kOhm potentiometer.
- The potentiometer's other two pins connect to 5V and GND.
- LCD A (backlight anode) connects to 5V through suitable current limiting if not integrated on the module.
- LCD K (backlight cathode) connects to GND.

## Pushbutton orientation

Place each 4-pin tactile button across the breadboard's centre trench. The two legs on the same side are internally connected; connect D7/D8 to one side and GND to the opposite side. Since the sketch uses `INPUT_PULLUP`, do not add a pull-down resistor. Pressing the button reads LOW.

## Wiring checklist

- [ ] Common GND connects Arduino, LCD, LEDs and both buttons.
- [ ] Each LED has its own series resistor.
- [ ] Button legs cross the breadboard centre gap.
- [ ] LCD RW is tied to GND.
- [ ] LCD data lines match the sketch exactly: D4-D7 -> Uno pins 5,4,3,2.
- [ ] Contrast potentiometer is adjusted until characters are visible.

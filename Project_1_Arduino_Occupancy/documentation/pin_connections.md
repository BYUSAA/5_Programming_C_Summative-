# Pin connections

| Arduino Uno | Component | Connection |
|---:|---|---|
| 12 | LCD RS | LCD RS |
| 11 | LCD Enable | LCD E |
| 5, 4, 3, 2 | LCD data | LCD D4, D5, D6, D7 respectively |
| 7 | Entry button | Button between pin 7 and GND; `INPUT_PULLUP` |
| 8 | Exit button | Button between pin 8 and GND; `INPUT_PULLUP` |
| 9 | Green LED | Pin → current-limiting resistor → LED anode; cathode → GND |
| 10 | Red LED | Pin → current-limiting resistor → LED anode; cathode → GND |
| 5V / GND | LCD | Follow the LCD module pinout; connect VSS to GND and VDD to 5V |
| GND | LCD contrast | VO through a 10 kΩ potentiometer wiper; potentiometer ends to 5V/GND |
| 5V | LCD backlight | A/K backlight connections per module, with current limiting if the module does not include it |

Use a common ground. Check the physical LCD pin labels rather than assuming its header orientation.

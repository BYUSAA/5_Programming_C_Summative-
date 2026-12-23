# Component inventory

| Quantity | Component | Role | Notes |
|---:|---|---|---|
| 1 | Arduino Uno R3 | Main controller | ATmega328P board |
| 1 | 16x2 LCD | Operator display | HD44780-compatible parallel LCD |
| 2 | Momentary pushbuttons | Entry and exit events | Each wired between input pin and GND |
| 1 | Green LED | Capacity available | ON when occupancy < 10 |
| 1 | Red LED | Facility full | ON when occupancy = 10 |
| 2 | 220-330 Ohm resistors | LED current limiting | One in series with each LED |
| 1 | 10 kOhm potentiometer | LCD contrast | End pins to 5V/GND, wiper to VO |
| 1 | Breadboard | Circuit assembly | Use common ground |
| As required | Jumper wires | Interconnect components | Keep colour conventions consistent |

## Power and electrical safety

Use the Arduino's regulated 5V and GND rails for the low-current circuit. Do not connect an LED directly to an output pin without a current-limiting resistor. Check the specific LCD module's backlight requirements; add a resistor if the module does not include one. The simulation uses common ground across every component.

The Wokwi LCD model does not need a simulated contrast potentiometer; the assessed Tinkercad build should include one where supported.

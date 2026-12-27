# Wokwi component inventory

| Quantity | Component | Wokwi identifier | Role |
|---:|---|---|---|
| 1 | Arduino Uno R3 | `uno` | Main controller |
| 1 | LCD1602 | `lcd` | Current occupancy and available-capacity display |
| 1 | Green momentary pushbutton | `entryBtn` | ENTRY event |
| 1 | Red momentary pushbutton | `exitBtn` | EXIT event |
| 1 | Green LED | `greenLed` | Capacity-available indicator |
| 1 | Red LED | `redLed` | Full-capacity indicator |
| 2 | 220 Ω resistor | `greenResistor`, `redResistor` | Current limiting for the status LEDs |

The checked-in `wokwi/diagram.json` defines all components and 21 connections. Both LEDs have an individual 220 Ω series resistor. Both buttons are wired to ground and use the Uno's internal pull-up configuration in software.

## Power and connection notes

- LCD VDD connects to 5V; VSS and RW connect to GND.
- LCD RS, E and D4–D7 connect to Uno pins D12, D11, D5, D4, D3 and D2 respectively.
- LCD backlight A connects to 5V and K connects to GND in the Wokwi model.
- The standard Wokwi LCD1602 model is used directly; no separate contrast potentiometer is part of this virtual circuit.
- Keep the two LED resistors in series with their respective LED anodes. Never remove current limiting from a physical LED circuit.

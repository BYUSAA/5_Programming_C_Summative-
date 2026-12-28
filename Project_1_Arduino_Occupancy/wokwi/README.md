# Wokwi project — Smart Occupancy Monitoring

**Live project:** [Open in Wokwi](https://wokwi.com/projects/484587573021609985)  
**Board:** Arduino Uno R3  
**LCD:** LCD1602  
**Maximum occupancy:** 10  
**Serial Monitor:** 9600 baud

> The assessment brief names Tinkercad. This checked-in circuit is a Wokwi project; use Tinkercad as well if the lecturer requires that exact simulator.

## Files

- `diagram.json` — virtual circuit components and connections.
- `sketch.ino` — simulator sketch.
- `libraries.txt` — LiquidCrystal library dependency.
- Primary source: `../src/occupancy_monitor.ino`.

The synchronization check requires `sketch.ino` and the primary source to remain byte-for-byte identical. Update both copies together when changing the sketch.

## Components and pins

| Component | Quantity | Connection |
|---|---:|---|
| Arduino Uno R3 | 1 | Main controller |
| LCD1602 | 1 | RS D12, E D11, D4-D7 to D5/D4/D3/D2 |
| ENTRY pushbutton | 1 | D7 to GND (`INPUT_PULLUP`) |
| EXIT pushbutton | 1 | D8 to GND (`INPUT_PULLUP`) |
| Green LED | 1 | D9 through 220 Ω resistor; cathode to GND |
| Red LED | 1 | D10 through 220 Ω resistor; cathode to GND |
| 220 Ω resistor | 2 | One in series with each LED |

The JSON diagram contains 21 virtual connections and uses Wokwi's LCD1602 model directly. A physical breadboard and contrast potentiometer are not included in this virtual design.

## Run

1. Open the Wokwi link and confirm the circuit files.
2. Click **Start Simulation**.
3. Open the Serial Monitor at 9600 baud.
4. Press and release ENTRY or EXIT to create a button event.
5. Check the LCD and LED state after accepted and rejected events.

The sketch uses `millis()` for 35 ms debounce and 250 ms LCD refresh. It enforces occupancy from 0 to 10. When full, the red LED is ON; otherwise the green LED is ON.

## Validation

Run from the repository root:

```bash
python3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.py
bash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh
bash Project_1_Arduino_Occupancy/tests/verify_sketch.sh
```

Static checks and an Arduino Uno compile are not a substitute for running the live browser simulation. Record observations in `../tests/manual_test_results.md` only after testing.

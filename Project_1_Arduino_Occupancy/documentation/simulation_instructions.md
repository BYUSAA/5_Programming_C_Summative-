# Wokwi simulation instructions

**Live project:** [Smart Occupancy Monitoring on Wokwi](https://wokwi.com/projects/484587573021609985)

## 1. Open the project

1. Open the live Wokwi project link above.
2. Confirm the board is Arduino Uno R3.
3. Confirm the diagram contains the LCD1602, ENTRY and EXIT pushbuttons, green and red LEDs, and two 220 Ω resistors.
4. Compare the circuit with `../wokwi/diagram.json`.
5. Compare the sketch with `../wokwi/sketch.ino`.
6. Confirm the LiquidCrystal dependency from `../wokwi/libraries.txt` is available.

## 2. Start the simulation

1. Click **Start Simulation**.
2. Open the Serial Monitor.
3. Set the baud rate to **9600**.
4. Wait for the startup message and initial occupancy statistics.
5. Confirm that the LCD displays 0/10 and 10 available, the green LED is ON and the red LED is OFF.

## 3. Run the manual test cases

Use `../tests/manual_test_cases.md`. In particular:

- Press and release ENTRY once; occupancy should become 1/10.
- Press and release EXIT; occupancy should decrease by one.
- Press ENTRY until the count reaches 10/10.
- Press ENTRY once more; the count must remain at 10 and Serial must report rejection.
- Press EXIT until the count returns to zero.
- Press EXIT once more; the count must remain zero and Serial must report rejection.
- Hold a button and confirm one stable press does not produce repeated increments.

## 4. Save genuine evidence

Capture the actual running Wokwi project, not a generated illustration. Suggested filenames:

- `student_wokwi_complete_circuit.png`
- `student_wokwi_initial_0_of_10.png`
- `student_wokwi_entry_1_of_10.png`
- `student_wokwi_exit.png`
- `student_wokwi_full_capacity_10_of_10.png`
- `student_wokwi_rejected_entry.png`
- `student_wokwi_zero_occupancy.png`
- `student_wokwi_rejected_exit.png`
- `student_wokwi_serial_monitor.png`

Save captures in `../screenshots/` or the central `../../../evidence/screenshots/` folder. Record the simulation date, share URL, observed results and filenames in `../tests/manual_test_results.md`.

## 5. Simulator boundary

The checked-in Wokwi diagram models the LCD1602 directly. It does not include a separate breadboard or contrast potentiometer. Do not add those components when reproducing this Wokwi project. The diagram validator, Arduino compiler and sketch synchronization test are automated checks; they do not prove a live simulation was manually operated.

# Tinkercad Circuits simulation instructions

The assignment names Tinkercad, so use the actual Tinkercad Circuits simulator for graded Project 1 evidence.

1. Open https://www.tinkercad.com/ and sign in.
2. Choose Circuits -> Create new Circuit.
3. Rename the circuit `Smart Occupancy Monitoring - Byusa M Martin De Poles`.
4. Add an Arduino Uno R3, breadboard, 16x2 LCD, two pushbuttons, two LEDs, two current-limiting resistors and a 10 kOhm potentiometer.
5. Wire the parts exactly as listed in `pin_connections.md`. Place each pushbutton across the breadboard centre trench.
6. Open Code, choose Text, and paste the complete `src/occupancy_monitor.ino` file.
7. Start Simulation. Open Serial Monitor and set it to 9600 baud.
8. Adjust LCD contrast if necessary.
9. Run every case from `tests/manual_test_cases.md`. In particular, fill to 10, attempt another entry, return to zero, and attempt another exit.
10. Record the date, circuit share URL and actual pass/fail observations in `tests/manual_test_results.md`.
11. Capture real screenshots from the active simulation and save them in `screenshots/` or `evidence/screenshots/`.

## Evidence provenance

A Wokwi project and generated circuit illustration are provided for development/reference. Neither is a Tinkercad screenshot. Do not mark manual cases as passed until you observe the real Tinkercad circuit.

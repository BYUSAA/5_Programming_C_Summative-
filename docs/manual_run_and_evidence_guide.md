# Manual Run and Evidence Guide

> Windows 11 Surface users: see [Windows Surface setup and run guide](windows_surface_guide.md) for PowerShell launch commands, WSL setup and real screenshot capture steps.

Student: **Byusa M Martin De Poles**  
Student ID: **811201785**  
Repository: <https://github.com/BYUSAA/5_Programming_C_Summative->

This guide covers the two environments that need manual use: Autodesk Wokwi Circuits for Project 1 and Ubuntu/WSL for Project 2. Windows 11 Surface users can launch WSL commands from PowerShell using tools/windows/Run-Assessment.ps1. Capture screenshots only from your actual simulation and terminal runs. Do not use sample output as a substitute for execution evidence.

---

## Part A — Project 1: Wokwi Arduino occupancy simulation

### A1. Open the live project

1. Open the supplied [Smart Occupancy Monitoring Wokwi project](https://wokwi.com/projects/484587573021609985).
2. Confirm the board is Arduino Uno R3.
3. Confirm the diagram contains the LCD1602, ENTRY and EXIT pushbuttons, green/red status LEDs and two 220 Ω resistors.
4. Compare the circuit with `Project_1_Arduino_Occupancy/wokwi/diagram.json`.
5. Compare the sketch with `Project_1_Arduino_Occupancy/wokwi/sketch.ino`.
6. The primary sketch is `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino`. The repository checks that both sketches remain synchronized.

The Wokwi diagram and sketch uploaded for this refresh were compared with the repository copies and already match byte-for-byte. Preserve the existing implementation and circuit wiring unless a real simulation test reveals a defect.

### A2. Confirm the components and connections

The Wokwi circuit should contain:

- 1 Arduino Uno R3
- 1 LCD1602
- 1 green ENTRY pushbutton
- 1 red EXIT pushbutton
- 1 green AVAILABLE LED
- 1 red FULL LED
- 2 resistors set to 220 Ω

The checked-in diagram contains 21 connections. It uses the virtual LCD1602 directly; this design does not include a separate breadboard or a contrast potentiometer.

### A3. Confirm the pin mapping

| Function | Arduino Uno |
|---|---:|
| LCD RS | D12 |
| LCD E | D11 |
| LCD D4 | D5 |
| LCD D5 | D4 |
| LCD D6 | D3 |
| LCD D7 | D2 |
| ENTRY button | D7 to GND |
| EXIT button | D8 to GND |
| Green LED | D9 through 220 Ω resistor |
| Red LED | D10 through 220 Ω resistor |

Both button inputs use `INPUT_PULLUP`, so released = HIGH and pressed = LOW. Each LED has its own series resistor and its cathode connects to GND.

### A4. Start the simulation

1. Click **Start Simulation**.
2. Open the Serial Monitor.
3. Set the baud rate to **9600**.
4. Wait for the startup message.
5. Confirm the LCD initially displays:

~~~text
Inside: 0/10
Available: 10
~~~

The green LED should be ON and the red LED OFF.

### A5. Run the manual tests

| Test | Action | Expected result |
|---|---|---|
| Startup | Start simulation | 0/10; available 10; green ON, red OFF |
| Entry | Press/release ENTRY once | 1/10; available 9; ENTRY accepted |
| Exit | Press/release EXIT after entry | Count decreases by one |
| Full facility | Press/release ENTRY until 10 | 10/10; available 0; green OFF, red ON |
| Rejected entry | Press ENTRY at 10 | Count stays 10; capacity rejection in Serial |
| Empty facility | Press/release EXIT until 0 | 0/10; available 10; green ON, red OFF |
| Rejected exit | Press EXIT at 0 | Count stays 0; empty-occupancy rejection in Serial |
| Debounce | Hold ENTRY, then release | One stable press produces one event |

Press and release each button distinctly. The sketch uses a 35 ms debounce interval and registers a stable press transition.

### A6. Capture genuine Wokwi evidence

Use Windows Snipping Tool (**Win + Shift + S**) while the live simulation is running. Save actual captures under `Project_1_Arduino_Occupancy/screenshots/` or the central `evidence/screenshots/` folder.

Suggested filenames:

1. `student_wokwi_complete_circuit.png`
2. `student_wokwi_initial_0_of_10.png`
3. `student_wokwi_person_entering.png`
4. `student_wokwi_person_leaving.png`
5. `student_wokwi_full_capacity_10_of_10.png`
6. `student_wokwi_rejected_entry.png`
7. `student_wokwi_zero_occupancy.png`
8. `student_wokwi_rejected_exit.png`
9. `student_wokwi_serial_monitor.png`

Keep the Wokwi project visible, as well as the LCD, LED states and Serial Monitor where relevant. Do not use the generated wiring mockup as a substitute for a live simulator screenshot.

### A7. Record actual results

For every case in `Project_1_Arduino_Occupancy/tests/manual_test_cases.md`, record the observed result, PASS/FAIL, screenshot filename and any issue fixed in `Project_1_Arduino_Occupancy/tests/manual_test_results.md`.

Keep the overall status PENDING until the live Wokwi tests have actually been run. A successful source compile or diagram validation is not proof of a live simulation.

---

## Part B - Project 2: Linux System Health and Resource Monitoring Manager

### B1. Open Ubuntu / WSL

1. Open the Ubuntu application from the Windows Start menu. If Ubuntu/WSL is not installed, install/enable WSL first, then install Ubuntu.
2. At the Ubuntu terminal, update package metadata and install the required tools:

```bash
sudo apt update
sudo apt install -y git build-essential make procps util-linux coreutils
```

3. Check the tools are available:

```bash
git --version
gcc --version
make --version
bash --version
```

### B2. Download or update the repository

If you have **not cloned** the repository on this Ubuntu installation, run:

```bash
cd ~
git clone https://github.com/BYUSAA/5_Programming_C_Summative-.git
cd ~/5_Programming_C_Summative-
```

If you **already cloned** it, do not clone it again. Update the existing copy:

```bash
cd ~/5_Programming_C_Summative-
git pull origin main
```

### B3. Run the Linux monitoring tests first

From the repository root (`~/5_Programming_C_Summative-`), run:

```bash
bash Project_2_Linux_Monitoring/tests/run_tests.sh
```

Expected final line:

```text
All Linux monitoring tests passed.
```

This test suite uses a temporary directory for its test log/report outputs and does not terminate a real process. It checks Bash syntax, threshold validation, logging, protected PID handling, live CPU/memory/disk sampling, report generation, the menu and graceful exit.

### B4. Launch the actual monitoring application

Run:

```bash
chmod +x Project_2_Linux_Monitoring/scripts/system_monitor.sh
./Project_2_Linux_Monitoring/scripts/system_monitor.sh
```

The menu is:

```text
===== LINUX SYSTEM HEALTH MANAGER =====
1. Display system information
2. Monitor CPU utilization
3. Monitor memory utilization
4. Monitor disk utilization
5. View and search running processes
6. Terminate a process (with safety checks)
7. Generate a system health report
8. View activity history
9. Clear activity log
0. Exit
```

Choose the menu number and press Enter. The application creates runtime logs and report files inside the Project 2 folder. You do not need to run it with `sudo`.

### B5. Capture each required monitoring screen

Capture the following screens from the live application. When an option asks for a threshold, press Enter to accept its displayed default, unless you are deliberately demonstrating another valid threshold.

| Screenshot | Menu action | What should be visible |
|---|---|---|
| `01_main_menu.png` | Start the program | Full Linux System Health Manager menu |
| `02_system_information.png` | Enter `1` | Hostname, OS/kernel, architecture, date/time and uptime |
| `03_cpu_monitoring.png` | Enter `2`, then threshold (default 80) | CPU utilization, top CPU processes and threshold status/warning |
| `04_memory_monitoring.png` | Enter `3`, then threshold (default 80) | Total, used, available memory, percentage and threshold status |
| `05_disk_monitoring.png` | Enter `4`, then threshold (default 85) | Mounted filesystems, used/available space and threshold warnings if any |
| `06_process_listing.png` | Enter `5`, then press Enter at the search prompt | Running process table |
| `07_process_search.png` | Enter `5`, then type `bash` or another visible process name | Search results for the chosen process name |
| `08_process_management.png` | Follow the safe demonstration in B6 | The selected disposable test process, confirmation and SIGTERM result |
| `09_generated_report.png` | Enter `7` | Timestamped report path and/or report contents |
| `10_activity_log.png` | Enter `8` | Timestamped application and monitoring activity history |
| `11_invalid_input.png` | Enter an invalid menu value such as `abc` | Validation message and return to menu |

For options 2-4, the program prints monitoring results and then asks for a threshold from 0 through 100. The default is shown in the prompt; press Enter to use it. CPU sampling takes approximately one second.

### B6. Demonstrate safe process termination without risking system processes

Do not choose a Windows/WSL system process, the Ubuntu shell, or a process you need. Create a harmless temporary process in a **second Ubuntu terminal**:

```bash
nohup sleep 300 >/tmp/monitor-demo-sleep.log 2>&1 &
echo "Demo PID: $!"
```

Copy the numeric PID printed by the command. Return to the terminal running the monitoring application:

1. Select menu option `6`.
2. Paste the demo PID.
3. Read the displayed process details and confirm it is the `sleep` test process.
4. At the confirmation prompt, type exactly `YES` and press Enter.
5. The program sends SIGTERM to that user-owned test process.
6. In the second terminal, verify it has exited:

```bash
ps -p <DEMO_PID>
```

Replace `<DEMO_PID>` with the number you copied. No process row should remain. If the app says the PID is protected, unavailable or not owned by your current user, stop and do not try another sensitive PID. The manager deliberately blocks protected processes and does not use SIGKILL.

### B7. Open and inspect the generated report and activity log

After selecting menu option `7`, the application prints the full path of the generated report. The normal default folders are:

- Reports: `Project_2_Linux_Monitoring/reports/generated/`
- Activity log: `Project_2_Linux_Monitoring/logs/runtime/activity.log`

From the repository root, you can inspect the newest report with:

```bash
ls -lt Project_2_Linux_Monitoring/reports/generated/
cat Project_2_Linux_Monitoring/reports/generated/system_health_*.txt
```

Inspect the activity log with:

```bash
tail -n 40 Project_2_Linux_Monitoring/logs/runtime/activity.log
```

Capture the report and activity log in the terminal or open the text file in VS Code. Keep the sample files in `reports/examples/` separate from your actual generated report.

Option `9` clears the activity log only after the user types `YES`. Capture the history first, before you demonstrate clearing, because clearing removes earlier runtime entries and then records the clear event.

### B8. Save screenshots into the repository

Create/open the screenshot folder from Ubuntu:

```bash
cd ~/5_Programming_C_Summative-/Project_2_Linux_Monitoring/screenshots
explorer.exe .
```

Use `Win + Shift + S` or Windows Snipping Tool to capture the actual Ubuntu terminal. Save the image files into that folder with the exact names in the B5 table. Keep the terminal output readable; do not crop away the menu selection, prompt, PID or test result that proves the operation.

After capture, return to the repository root and push the evidence:

```bash
cd ~/5_Programming_C_Summative-
git status
git add Project_1_Arduino_Occupancy/screenshots/ Project_2_Linux_Monitoring/screenshots/
git commit -m "docs: add genuine Arduino and Linux execution evidence"
git push origin main
```

Only add screenshots you have actually captured. If you have not yet captured Project 1 screenshots, add only the Project 2 folder for now.

---

## Final evidence check

Before the final LMS upload, confirm that:

- The Wokwi circuit is saved and its LCD, LEDs, buttons and Serial Monitor have all been tested.
- The Linux monitor test script prints `All Linux monitoring tests passed.` on your own Ubuntu/WSL environment.
- The Linux screenshots show all required menu operations and their actual outputs.
- The generated report and activity log are present and readable.
- All genuine screenshots are committed and pushed to the public GitHub repository.
- You can explain the code and perform the 10-15-minute individual demonstration yourself.
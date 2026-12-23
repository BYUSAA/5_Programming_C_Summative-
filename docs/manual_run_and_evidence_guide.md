# Manual Run and Evidence Guide

> Windows 11 Surface users: see [Windows Surface setup and run guide](windows_surface_guide.md) for PowerShell launch commands, WSL setup and real screenshot capture steps.

Student: **Byusa M Martin De Poles**  
Student ID: **811201785**  
Repository: <https://github.com/BYUSAA/5_Programming_C_Summative->

This guide covers the two environments that need manual use: Autodesk Tinkercad Circuits for Project 1 and Ubuntu/WSL for Project 2. Windows 11 Surface users can launch WSL commands from PowerShell using tools/windows/Run-Assessment.ps1. Capture screenshots only from your actual simulation and terminal runs. Do not use sample output as a substitute for execution evidence.

---

## Part A - Project 1: Tinkercad Arduino occupancy circuit

### A1. Open the correct Tinkercad area

1. Sign in to <https://www.tinkercad.com/>.
2. On the dashboard shown in your screenshot, use the green **Learn Circuits** section.
3. Click **Create your first Circuits design**. Do not click the blue 3D Design tile or the purple Codeblocks tile.
4. Tinkercad opens a new circuit workspace. Rename the circuit to `Project 1 - Smart Occupancy Monitoring`.
5. Make sure the selected controller is an **Arduino Uno R3**.

### A2. Add the components

From the component search panel, add:

- 1 Arduino Uno R3
- 1 breadboard
- 1 LCD 16 x 2
- 2 momentary push buttons
- 1 green LED and 1 red LED
- 2 LED current-limiting resistors (220 ohm or 330 ohm)
- 1 potentiometer (10 k ohm) for LCD contrast
- Jumper wires

The buttons use the Arduino's internal pull-up resistors (`INPUT_PULLUP`), so no external button pull-down resistors are needed.

### A3. Power the breadboard

1. Connect Arduino **5V** to the breadboard positive rail.
2. Connect Arduino **GND** to the breadboard ground rail.
3. Use a common ground for the LCD, both buttons and both LEDs.

### A4. Wire the LCD 16 x 2

Use the pin labels printed on the LCD module. The usual 16-pin LCD mapping is:

| LCD pin | LCD label | Connect to |
|---:|---|---|
| 1 | VSS | GND |
| 2 | VDD | 5V |
| 3 | VO | Middle/wiper terminal of the 10 k ohm potentiometer |
| 4 | RS | Arduino D12 |
| 5 | RW | GND |
| 6 | E / Enable | Arduino D11 |
| 7-10 | D0-D3 | Leave unconnected (4-bit mode) |
| 11 | D4 | Arduino D5 |
| 12 | D5 | Arduino D4 |
| 13 | D6 | Arduino D3 |
| 14 | D7 | Arduino D2 |
| 15 | A / LED+ | 5V through a suitable backlight resistor if the LCD module requires one |
| 16 | K / LED- | GND |

Connect the two outer terminals of the 10 k ohm potentiometer to 5V and GND. Connect its middle terminal to LCD pin 3 (VO). Turn the potentiometer slowly if the LCD backlight is on but the characters are not visible. Do not connect LCD pin 5 (RW) to an Arduino input; it must be grounded for this sketch.

### A5. Wire the buttons and LEDs

| Component | First connection | Second connection |
|---|---|---|
| Entry push button | Arduino D7 | GND |
| Exit push button | Arduino D8 | GND |
| Green LED | Arduino D9 through 220-330 ohm resistor to LED anode (+, long leg) | LED cathode (-, short leg) to GND |
| Red LED | Arduino D10 through 220-330 ohm resistor to LED anode (+, long leg) | LED cathode (-, short leg) to GND |

Place each push button across the breadboard's centre gap. For each button, connect one side to the assigned digital pin and the opposite side to GND. The sketch configures both pins as `INPUT_PULLUP`, so released is HIGH and pressed is LOW.

### A6. Load the actual sketch

1. Open the repository file `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino` in VS Code or GitHub.
2. Copy the complete contents of that file.
3. In Tinkercad, open **Code** and switch the editor to **Text** mode (not Blocks). Confirm the switch if Tinkercad asks.
4. Replace the editor contents with the complete sketch.
5. Confirm the circuit still contains an Arduino Uno R3 and the LCD/button/LED wiring above.
6. Click **Start Simulation**.
7. Open the **Serial Monitor** and set/read it at **9600 baud**. The sketch uses `Serial.begin(9600)`.

The sketch's default maximum capacity is **10** (`MAX_CAPACITY` in the source). Initial occupancy should be 0/10.

### A7. Run the manual tests

| Test | Action | Expected LCD/LED result | Expected Serial result |
|---|---|---|---|
| Startup | Start simulation | Inside 0/10; Available 10; green ON; red OFF | `Smart Occupancy Monitor ready.` and occupancy 0/10 |
| Entry | Press and release entry once | Inside increases to 1/10; green remains ON | `ENTRY accepted.` and updated statistics |
| Exit | Press and release exit after entry | Inside decreases to 0/10 | `EXIT accepted.` |
| Full facility | Press/release entry until count is 10 | Inside 10/10; Available 0; green OFF; red ON | Occupancy reaches 10/10 |
| Entry while full | Press/release entry again | Remains 10/10; red stays ON | `ERROR: Entry rejected; facility is at maximum capacity.` |
| Empty facility | Press/release exit until count is 0 | Inside 0/10; Available 10; green ON; red OFF | Occupancy reaches 0/10 |
| Exit while empty | Press/release exit again | Remains 0/10 | `ERROR: Exit rejected; occupancy is already zero.` |
| Debounce | Hold entry button briefly, then release | One hold should register only one entry | One accepted entry event, not repeated increments |

Press and release each button distinctly. The sketch uses a 35 ms debounce interval and registers the press transition, not continuous holding.

### A8. Save actual Tinkercad evidence

Use Windows Snipping Tool (`Win + Shift + S`) to capture the actual Tinkercad circuit and Serial Monitor. Save the images in `Project_1_Arduino_Occupancy/screenshots/` using these names:

1. `01_complete_circuit.png`
2. `02_initial_occupancy.png`
3. `03_person_entering.png`
4. `04_person_leaving.png`
5. `05_available_capacity.png`
6. `06_maximum_capacity.png`
7. `07_rejected_entry.png`
8. `08_zero_occupancy.png`
9. `09_rejected_exit.png`
10. `10_serial_monitor.png`

Keep the LCD, LEDs and Serial Monitor visible wherever the screenshot is intended to prove their behavior. Do not create screenshots from mockups or sample text.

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

- The Tinkercad circuit is saved and its LCD, LEDs, buttons and Serial Monitor have all been tested.
- The Linux monitor test script prints `All Linux monitoring tests passed.` on your own Ubuntu/WSL environment.
- The Linux screenshots show all required menu operations and their actual outputs.
- The generated report and activity log are present and readable.
- All genuine screenshots are committed and pushed to the public GitHub repository.
- You can explain the code and perform the 10-15-minute individual demonstration yourself.
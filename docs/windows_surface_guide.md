# Windows 11 Surface setup and run guide

Student: **Byusa M Martin De Poles**  
Student ID: **811201785**

Use Windows 11 as your desktop environment and Ubuntu on WSL 2 for the Linux and POSIX projects. Launch commands from Windows Terminal or PowerShell.

## 1. Install Ubuntu on WSL 2

Open **PowerShell as Administrator** and run:

~~~powershell
wsl --install -d Ubuntu
~~~

Restart Windows if prompted. Open Ubuntu from the Start menu and create the Linux username/password. Then run inside Ubuntu:

~~~bash
sudo apt update
sudo apt install -y git build-essential make bash coreutils procps util-linux python3
~~~

Check WSL from PowerShell:

~~~powershell
wsl --status
wsl --list --verbose
~~~

Ubuntu should use WSL version 2.

## 2. Clone the repository in Windows

In PowerShell:

~~~powershell
cd $HOME\Documents
git clone https://github.com/BYUSAA/5_Programming_C_Summative-.git
cd 5_Programming_C_Summative-
~~~

## 3. Run the projects from Windows Terminal

Open PowerShell in the repository root. Enable the script for the current session only:

~~~powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
~~~

Run the automated checks:

~~~powershell
.\tools\windows\Run-Assessment.ps1 -Project check
~~~

Run one project:

~~~powershell
.\tools\windows\Run-Assessment.ps1 -Project project1
.\tools\windows\Run-Assessment.ps1 -Project project2
.\tools\windows\Run-Assessment.ps1 -Project project3
.\tools\windows\Run-Assessment.ps1 -Project project4
.\tools\windows\Run-Assessment.ps1 -Project project5
~~~

The launcher maps the current Windows repository path into WSL. Project 2 runs as Bash in Ubuntu; Projects 3–5 compile and run with GCC/Make/POSIX threads in Ubuntu. Project 1 opens Wokwi in the Windows browser and prints the source-file locations.

## 4. Arduino circuit on your Surface

Project 1 now uses the supplied [Wokwi simulation](https://wokwi.com/projects/484587573021609985).

1. Open the link in Edge or Chrome.
2. Confirm the project contains an Arduino Uno R3, LCD1602, ENTRY and EXIT pushbuttons, green/red status LEDs and two 220 Ω resistors.
3. Click **Start Simulation**.
4. Open the Serial Monitor and set it to **9600 baud**.
5. Press and release ENTRY and EXIT to confirm the counter responds.
6. Run the full-capacity and zero-occupancy boundary tests described in `Project_1_Arduino_Occupancy/tests/manual_test_cases.md`.

The editable Wokwi project files are under `Project_1_Arduino_Occupancy/wokwi/`. The primary Arduino source is `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino`. The Wokwi sketch is checked for synchronization with the primary source.

This virtual design uses the Wokwi LCD1602 directly. It does not require a breadboard or separate LCD contrast potentiometer.
 
## 5. Capture real screenshots on Windows

Create the target folder:

~~~powershell
.\tools\windows\Prepare-Surface-Evidence.ps1
~~~

Use **Win + Shift + S** to capture the actual Wokwi browser or Windows Terminal. Save the image directly into evidence/screenshots/.

Suggested filenames:
- surface_Wokwi_complete_circuit.png
- surface_Wokwi_initial_0_of_10.png
- surface_Wokwi_full_capacity_10_of_10.png
- surface_Wokwi_rejected_entry.png
- surface_Wokwi_rejected_exit.png
- surface_windows_terminal_project2_menu.png
- surface_windows_terminal_project3_records.png
- surface_windows_terminal_project4_callbacks.png
- surface_windows_terminal_project5_threads.png

Keep the application title, circuit components, LCD state or meaningful terminal output visible. Do not crop away the details that prove what was tested.

The existing CI images are program-output renders from GitHub's runner, not images captured from your Surface. The generated Arduino visual preview is marked as a mockup and is not evidence of an actual simulation.

## 6. Record your individual presentation

Use Windows Snipping Tool screen recording, Xbox Game Bar (Win + G), or another school-approved screen recorder. Record your actual desktop with narration. Demonstrate all five projects and explain the design, key programming concepts, tests and error handling. Save your own recording into evidence/demo video/.

The short automated MP4 preview in the repository is silent and does not replace the required 10–15-minute individual presentation.

## 7. Push your genuine evidence

After capturing your own files:

~~~powershell
git add evidence/
git status
git commit -m "evidence: add genuine Windows Surface and Wokwi captures"
git push origin main
~~~

Only add screenshots and recordings that you captured from your real environment. Do not label mockups or CI renders as personal screenshots.

# Development setup

## Windows 11 Surface (recommended desktop workflow)

Use Windows 11 and Windows Terminal as the main desktop. Run Bash, GCC and pthread projects inside Ubuntu on WSL 2.

### Install Ubuntu

Open PowerShell as Administrator:

```powershell
wsl --install -d Ubuntu
```

Restart if required, open Ubuntu from the Start menu and create its Linux username/password.

### Install development tools inside Ubuntu

```bash
sudo apt update
sudo apt install -y git build-essential make bash coreutils procps util-linux python3
```

Check WSL:

```powershell
wsl --status
wsl --list --verbose
```

Use WSL 2 for the Ubuntu distribution.

## Clone the repository

From PowerShell:

```powershell
cd $HOME\Documents
git clone https://github.com/BYUSAA/5_Programming_C_Summative-.git
cd 5_Programming_C_Summative-
```

## Run from PowerShell

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
.\tools\windows\Run-Assessment.ps1 -Project check
```

Run one project:

```powershell
.\tools\windows\Run-Assessment.ps1 -Project project1
.\tools\windows\Run-Assessment.ps1 -Project project2
.\tools\windows\Run-Assessment.ps1 -Project project3
.\tools\windows\Run-Assessment.ps1 -Project project4
.\tools\windows\Run-Assessment.ps1 -Project project5
```

The PowerShell launcher locates Ubuntu, maps the current Windows repository path to a WSL path, then runs the appropriate Linux command. Project 1 opens Wokwi in the browser.

## Individual Linux commands

From Ubuntu in the repository root:

```bash
make check
make test
make clean
```

Build/run individual applications:

```bash
bash Project_2_Linux_Monitoring/scripts/system_monitor.sh
make -C Project_3_Student_Records && ./Project_3_Student_Records/build/student_records
make -C Project_4_Sales_Management && ./Project_4_Sales_Management/build/sales_manager
make -C Project_5_Document_Analyzer && ./Project_5_Document_Analyzer/build/document_analyzer "IoT" Project_5_Document_Analyzer/input/sample/document1.txt Project_5_Document_Analyzer/input/sample/document2.txt Project_5_Document_Analyzer/input/sample/document3.txt
```

## Arduino environment

Use the supplied [Wokwi occupancy project](https://wokwi.com/projects/484587573021609985) for Project 1. The editable circuit and sketch are stored in `Project_1_Arduino_Occupancy/wokwi/`; the primary sketch is in `Project_1_Arduino_Occupancy/src/`.

GitHub Actions compiles the synchronized sketch for Arduino Uno. Repository checks validate the Wokwi diagram, its 21 required connections, resistor values, LiquidCrystal dependency and primary/Wokwi source synchronization.

These automated checks do not operate the live browser simulation. Start the Wokwi project yourself, open Serial Monitor at 9600 baud, execute the test cases and record only the results you actually observe.

## Visual Studio Code

VS Code can edit the repository folder stored on Windows. For Linux builds, open the folder with the WSL extension or use the PowerShell launcher in Windows Terminal. Keep the repository under your user profile and do not run the process-management demo as Administrator/root.

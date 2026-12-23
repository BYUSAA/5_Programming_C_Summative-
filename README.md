# Programming C Summative

A five-part individual programming assessment for Byusa M Martin De Poles (Student ID 811201785), covering Arduino occupancy monitoring, Linux system monitoring, dynamic student records, function-pointer-driven sales processing, and POSIX-thread document analysis.

## Assessment and technical documentation

- [Project overview](docs/project_overview.md)
- [Windows 11 Surface setup and run guide](docs/windows_surface_guide.md)
- [Development environment](docs/development_setup.md)
- [Coding standards](docs/coding_standards.md)
- [Requirements traceability](docs/requirements_traceability.md)
- [Testing strategy](docs/testing_strategy.md)
- [Presentation script](docs/presentation/demonstration_script.md)
- [Presentation checklist](docs/presentation/demonstration_checklist.md)
- [Technical viva questions and concept explanations](docs/presentation/technical_questions.md)
- [Final submission checklist](docs/final_submission/submission_checklist.md)
- [Automated verification record](docs/test_results.md)
- [Evidence provenance index](docs/evidence_index.md)

## Projects

| Project | Main technologies | Entry point | Main evidence |
|---|---|---|---|
| 1. Smart Occupancy Monitoring | Arduino Uno, C++, LiquidCrystal, `millis()` | `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino` | Tinkercad circuit and Serial/LCD screenshots |
| 2. Linux System Health Manager | Bash, `/proc`, `ps`, `free`, `df` | `Project_2_Linux_Monitoring/scripts/system_monitor.sh` | Monitoring, process-safety, reports and log screenshots |
| 3. Student Academic Records | C11, structures, pointers, dynamic memory, files | `Project_3_Student_Records/src/main.c` | CRUD, search, sort, analytics and persistence tests |
| 4. Sales Transaction Processing | C11, function pointers, callbacks, dynamic memory | `Project_4_Sales_Management/src/main.c` | Function-pointer dispatch and callback evidence |
| 5. Multi-threaded Document Analyzer | C11, POSIX threads, file I/O | `Project_5_Document_Analyzer/src/main.c` | Thread status and per-file reports |

## Repository principles

- Each project is independent and has its own README, tests and documentation.
- Screenshots must be captured from real application executions. No fabricated evidence is committed.
- `data/runtime`, `logs/runtime`, `reports/generated` and `build` contain generated data and are excluded from version control except for `.gitkeep` placeholders.
- Sample inputs are committed; generated output is reproducible.
- Do not place passwords, access tokens, personal student records or other secrets in this repository.

## Quick start (Windows 11 Surface + Ubuntu/WSL)

Windows users can run the helper from PowerShell in the repository root:

~~~powershell
Set-ExecutionPolicy -Scope Process Bypass
.\tools\windows\Run-Assessment.ps1 -Project check
~~~

For WSL setup, individual project launch commands and genuine Surface screenshot capture, see [Windows 11 Surface guide](docs/windows_surface_guide.md).

## Quick start (Ubuntu / WSL)

Install the tools:

```bash
sudo apt update
sudo apt install -y git build-essential make bash coreutils procps util-linux
```

From the repository root:

```bash
make all       # build the three C applications
make test      # run Bash and C integration checks
make check     # syntax/build/test checks
make clean     # remove generated build products
```

Project-specific instructions are in each project's `README.md`.

## Project 1 simulation

Open `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino` in the Arduino IDE or copy it into a Tinkercad Circuits Arduino Uno project. Wiring, library and simulation instructions are in `Project_1_Arduino_Occupancy/documentation/`.

## Windows launcher

The repository includes PowerShell launchers under `tools/windows/`. Run `.\\tools\\windows\\Run-Assessment.ps1 -Project project2` from a PowerShell window opened at the repository root to start the Linux monitor in Ubuntu WSL; use `project3`, `project4`, or `project5` for the C applications. `project1` opens Tinkercad and prints source paths.

## Manual run and screenshot guide

For step-by-step instructions to assemble the Tinkercad occupancy circuit, load the sketch, test entry/exit boundary conditions, launch the Linux monitoring manager in Ubuntu/WSL, safely demonstrate process termination and capture each required screenshot, see **[Manual Run and Evidence Guide](docs/manual_run_and_evidence_guide.md)**.

## Data and outputs

Run C applications from their own project directory so their documented relative data and report paths resolve correctly. Sample data is under each project's `data/sample/` or `input/sample/` directory. Runtime databases and reports are generated on first use.

## Automated checks

GitHub Actions runs strict C builds/tests and sanitizer checks on Ubuntu, and compiles the occupancy sketch for Arduino Uno using Arduino CLI. Arduino circuit behavior must additionally be simulated in Tinkercad; CI cannot verify physical pin wiring, LCD visibility or button behavior.

## Evidence and demonstration files

The `evidence/` directory contains CI-rendered program-output captures and a short silent demo preview generated from actual executions on GitHub Actions. These are supplementary technical evidence—not screenshots of your own desktop, not Tinkercad simulator captures, and not a replacement for your required individual 10–15-minute presentation. Add your genuine Tinkercad screenshots and your own narrated demonstration before final submission. See [evidence/README.md](evidence/README.md).

## Assessment alignment

`docs/requirements_traceability.md` maps assignment requirements to implementation files and verifiable evidence. `docs/evidence_index.md` records the real screenshots/reports collected during final verification.

## Limitations and honest verification status

A successful compiler/test run verifies only the scenarios exercised by those tests. It does not guarantee a particular academic grade or replace the required 10–15-minute live demonstration. Capture the Tinkercad evidence and final demonstration from the actual environment before submission.

## Final assessment report

- [Technical report (DOCX)](docs/final_submission/Programming_C_Summative_Report.docx)
- [Technical report (PDF)](docs/final_submission/Programming_C_Summative_Report.pdf)

The report's student name and ID fields have been filled in. Complete the genuine Tinkercad simulation, personal Ubuntu/WSL screenshots and individual live demonstration before the LMS submission.

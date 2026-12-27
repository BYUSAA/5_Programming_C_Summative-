# Programming C Summative

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Repository:** https://github.com/BYUSAA/5_Programming_C_Summative-  
**Project refresh:** 27 December 2026

A five-part individual programming assessment covering Arduino occupancy monitoring, Linux system monitoring, student records, sales processing and multi-threaded document analysis.

## Documentation

- [Project overview](docs/project_overview.md)
- [Windows 11 Surface setup and run guide](docs/windows_surface_guide.md)
- [Development setup](docs/development_setup.md)
- [Coding standards](docs/coding_standards.md)
- [Requirements traceability](docs/requirements_traceability.md)
- [Testing strategy](docs/testing_strategy.md)
- [Presentation script](docs/presentation/demonstration_script.md)
- [Presentation checklist](docs/presentation/demonstration_checklist.md)
- [Technical questions](docs/presentation/technical_questions.md)
- [Final submission checklist](docs/final_submission/submission_checklist.md)
- [Automated verification record](docs/test_results.md)
- [Evidence provenance index](docs/evidence_index.md)
- [Change history](CHANGELOG.md)

## Projects

| Project | Main technologies | Entry point | Main evidence |
|---|---|---|---|
| 1. Smart Occupancy Monitoring | Arduino Uno, C++, LiquidCrystal, structures, pointers and millis-based timing | `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino` | Wokwi simulation, LCD/LED states and Serial Monitor |
| 2. Linux System Health Manager | Bash, `/proc`, `ps`, `free`, `df` | `Project_2_Linux_Monitoring/scripts/system_monitor.sh` | Monitoring, process-safety, reports and logs |
| 3. Student Academic Records | C11, structures, pointers, dynamic memory and files | `Project_3_Student_Records/src/main.c` | CRUD, search, sort, analytics and persistence |
| 4. Sales Transaction Processing | C11, function pointers, callbacks and dynamic memory | `Project_4_Sales_Management/src/main.c` | Function-pointer dispatch, callbacks and reports |
| 5. Multi-threaded Document Analyzer | C11, POSIX threads and file I/O | `Project_5_Document_Analyzer/src/main.c` | Worker lifecycle, joins and per-file reports |

## Project 1 — Wokwi simulation

Open the live project:

**[Smart Occupancy Monitoring — open in Wokwi](https://wokwi.com/projects/484587573021609985)**

The checked-in Wokwi project files are under `Project_1_Arduino_Occupancy/wokwi/`:

- `diagram.json` — Arduino Uno, LCD1602, ENTRY/EXIT buttons, status LEDs, resistors and virtual wiring.
- `sketch.ino` — Wokwi sketch, synchronized with the primary source.
- `libraries.txt` — LiquidCrystal library dependency.

The primary source is `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino`. The primary source and Wokwi sketch are checked for synchronization. See the [Project 1 README](Project_1_Arduino_Occupancy/README.md) and [Wokwi instructions](Project_1_Arduino_Occupancy/wokwi/README.md).

## Quick start — Ubuntu / WSL

Install the development tools:

~~~bash
sudo apt update
sudo apt install -y git build-essential make bash coreutils procps util-linux python3
~~~

From the repository root:

~~~bash
make all       # build the three C applications
make test      # run C and Bash integration checks
make check     # run build, syntax, static and integration checks
make clean     # remove generated build products
~~~

## Quick start — Windows PowerShell

From the repository root in PowerShell:

~~~powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
.\tools\windows\Run-Assessment.ps1 -Project check
~~~

Run an individual project with `-Project project1` through `-Project project5`. Project 1 opens the supplied Wokwi project in your browser. Projects 2–5 run through Ubuntu/WSL.

## Manual run and evidence

Use the [Manual Run and Evidence Guide](docs/manual_run_and_evidence_guide.md) for the Wokwi simulation and Ubuntu/WSL workflows. Capture real screenshots from the live Wokwi simulation and your own Surface/WSL executions. Do not treat generated CI mockups as personal screenshots.

## Repository principles

- Each project is independent and has its own README, tests and documentation.
- Sample records and documents are fictional; runtime databases and reports are generated locally.
- Build products, runtime data, logs and reports are excluded from version control.
- Never commit passwords, access tokens, private student data or other secrets.
- Earlier Git timestamps are preserved. New improvements are recorded using their actual commit dates.

## Automated verification

GitHub Actions builds and tests the C applications, runs Bash checks, validates the Wokwi diagram and synchronized sketch, compiles the Arduino Uno sketch, runs sanitizer checks and validates the Windows PowerShell helpers. CI does not operate the live Wokwi browser simulation or capture your personal desktop.

See [docs/test_results.md](docs/test_results.md) for the most recent recorded verification snapshot and its date.

## Evidence and presentation

The `evidence/` directory contains CI-generated program-output renders and a short silent preview. They are supplementary evidence, not screenshots of your Surface and not proof that the live Wokwi simulation was operated.

You must capture genuine Wokwi and Windows/Ubuntu evidence and complete your own 10–15-minute narrated presentation. See [evidence/README.md](evidence/README.md) and [docs/evidence_index.md](docs/evidence_index.md).

## Final submission files

- [Technical report (DOCX)](docs/final_submission/Programming_C_Summative_Report.docx)
- [Technical report (PDF)](docs/final_submission/Programming_C_Summative_Report.pdf)

The report is a dated verification snapshot. Refresh and inspect it after the current CI run and after genuine manual evidence has been collected.

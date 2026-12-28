# Programming C Summative

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Repository:** https://github.com/BYUSAA/5_Programming_C_Summative-  
**Assessment:** Five technical projects plus an individual presentation (30 points total)

This repository contains the five practical projects for the Programming C Summative. It is organized around the assignment outcomes: Arduino I/O, Bash system administration, C structures and dynamic memory, function pointers and callbacks, file handling, manual algorithms, and POSIX threads.

## Project map

| Project | Implementation | Main entry point | Key concepts |
|---|---|---|---|
| 1. Smart Occupancy Monitoring | Arduino Uno sketch and Wokwi circuit | `Project_1_Arduino_Occupancy/src/occupancy_monitor.ino` | Structures, pointers, `malloc()`, `millis()`, debouncing, LCD, LEDs and Serial Monitor |
| 2. Linux System Health Manager | Interactive Bash application | `Project_2_Linux_Monitoring/scripts/system_monitor.sh` | Shell functions, Linux metrics, process inspection, safe termination, logging and reports |
| 3. Student Academic Records | Modular C11 application | `Project_3_Student_Records/src/main.c` | Structures, nested dynamic memory, CRUD, manual search/sort, analytics and persistence |
| 4. Sales Transaction Analysis | Modular C11 application | `Project_4_Sales_Management/src/main.c` | Function-pointer dispatch, callbacks, dynamic memory, manual search/sort and reports |
| 5. Multi-threaded Document Analyzer | Modular C11 application using pthreads | `Project_5_Document_Analyzer/src/main.c` | One worker per file, case-insensitive search, occurrence counts, joins and per-file reports |

Each project has its own README, implementation files, tests, supporting documentation and sample data. The sample students, course records, transactions and documents are fictional.

## Important Project 1 simulator note

The assessment brief names **Tinkercad** as the required simulator. The circuit currently maintained in this repository is a **Wokwi** simulation:

[Open the Smart Occupancy Monitoring project in Wokwi](https://wokwi.com/projects/484587573021609985)

Wokwi is not Tinkercad. Do not describe the current circuit as a Tinkercad implementation. Confirm with the lecturer whether Wokwi is accepted, or reproduce and verify the circuit in Tinkercad before claiming that exact requirement is met. The repository's circuit files and pin mapping are documented in [Project 1](Project_1_Arduino_Occupancy/README.md).

## Quick start — Ubuntu / WSL

Install the standard tools:

```bash
sudo apt update
sudo apt install -y build-essential make bash coreutils procps util-linux python3
```

From the repository root:

```bash
make all       # Build Projects 3, 4 and 5
make test      # Run C, Bash and Arduino-file validation tests
make check     # Build and run the complete local verification suite
make clean     # Remove C build products
```

Run a specific project:

```bash
# Project 2 — run the interactive Bash menu
bash Project_2_Linux_Monitoring/scripts/system_monitor.sh

# Project 3 — Student Records
make -C Project_3_Student_Records clean all test
./Project_3_Student_Records/build/student_records

# Project 4 — Sales Management
make -C Project_4_Sales_Management clean all test
./Project_4_Sales_Management/build/sales_manager

# Project 5 — Document Analyzer
make -C Project_5_Document_Analyzer clean all test
./Project_5_Document_Analyzer/build/document_analyzer "IoT" \
  Project_5_Document_Analyzer/input/sample/document1.txt \
  Project_5_Document_Analyzer/input/sample/document2.txt \
  Project_5_Document_Analyzer/input/sample/document3.txt
```

For Project 1, open the Wokwi link above and start the simulation. The repository contains static diagram validation, source synchronization checks and an Arduino Uno compile workflow; those checks do not replace operating the live simulator.

## Documentation and evidence

- [Project overview](docs/project_overview.md)
- [Repository structure](docs/repository_structure.md)
- [Development setup](docs/development_setup.md)
- [Windows Surface and Ubuntu/WSL guide](docs/windows_surface_guide.md)
- [Requirement traceability](docs/requirements_traceability.md)
- [Testing strategy](docs/testing_strategy.md)
- [Manual run and evidence guide](docs/manual_run_and_evidence_guide.md)
- [Presentation script](docs/presentation/demonstration_script.md)
- [Presentation checklist](docs/presentation/demonstration_checklist.md)
- [Technical questions](docs/presentation/technical_questions.md)
- [Evidence index](docs/evidence_index.md)
- [Final submission checklist](docs/final_submission/submission_checklist.md)

Capture screenshots yourself from the actual simulator and your own Windows Surface / Ubuntu-WSL runs, then save them in the relevant project `screenshots/` folder or `evidence/screenshots/`. Earlier GitHub Actions-generated terminal images, wiring illustrations and the short automated preview were removed because they were not captured by the student and must not be presented as personal evidence. Do not mark a manual test as passed until you have personally observed and recorded its result.

## Individual demonstration video

[Open the project demonstration video on Google Drive](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)

The assignment requires a 10–15-minute individual live demonstration. Check that this Drive link is accessible to the lecturer and that the recording shows the actual running applications and your explanations. A link to a video is not itself proof of the recording's duration or contents.

## Final submission report

- [Download the final PDF report](docs/final_submission/Programming_C_Summative_Report.pdf)
- [Open the editable Word report](docs/final_submission/Programming_C_Summative_Report.docx)

The report reflects the current project implementations and latest verified automated run. It also identifies manual evidence that still needs the student's own confirmation.

## Reports and sample outputs

- Project 2: `Project_2_Linux_Monitoring/reports/examples/`
- Project 3: `Project_3_Student_Records/reports/sample_academic_report.txt`
- Project 4: `Project_4_Sales_Management/reports/sample_sales_report.txt`
- Project 5: `Project_5_Document_Analyzer/reports/examples/`

These examples are distinguished from reports generated at runtime. Runtime databases, logs and reports are kept in project-local runtime/generated folders and are not treated as test evidence unless captured and reviewed.

## Automated verification

GitHub Actions is configured to build and test the C applications, execute Bash integration checks, validate the Wokwi circuit files, compile the Arduino Uno sketch and validate the Windows PowerShell helper scripts. Check the repository's [Actions page](https://github.com/BYUSAA/5_Programming_C_Summative-/actions) for the status of the latest run; do not rely on an older green run when a newer run has failed.

## Repository principles

- Keep the repository public until the Registrar's Office (RO) publishes the grades, as instructed by the assignment.
- Preserve the source code, tests, sample fixtures and genuine evidence.
- Do not commit passwords, API tokens, private records or unredacted personal system logs.
- Do not fabricate screenshots, report contents, test outcomes or claims of simulator execution.

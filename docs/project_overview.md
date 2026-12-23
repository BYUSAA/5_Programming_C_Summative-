# Programming C Summative - Project Overview

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Repository:** https://github.com/BYUSAA/5_Programming_C_Summative-

## Assessment scope

The assignment is an individual 30-point assessment with five technical projects worth 5 points each and a final 5-point presentation/recording criterion.

| Project | Core discipline | Target environment |
|---|---|---|
| 1. Smart Occupancy Monitoring | Arduino I/O, LCD, state constraints, structures, pointers, dynamic memory and millis-based timing | Arduino Uno + Tinkercad Circuits |
| 2. Linux System Health Manager | Bash, Linux resource monitoring, process inspection/safety, logs and reports | Ubuntu Linux / Ubuntu on WSL 2 |
| 3. Student Academic Records | C structures, nested dynamic arrays, CRUD, manual search/sort, analytics and persistence | GCC on Ubuntu/WSL |
| 4. Sales Transaction Processing | C structures, function pointers, callbacks, sorting/searching and reports | GCC on Ubuntu/WSL |
| 5. Multithreaded Document Analyzer | C file I/O, POSIX threads, per-file results and reports | GCC + pthreads on Ubuntu/WSL |

## Design principles

- The five projects are independent and can be built/run separately.
- Source files are split into focused modules with public interfaces in headers or shell libraries.
- Sample data is fictional and committed; runtime databases, logs and reports are generated locally.
- Validation occurs before records are mutated or serialized.
- Automated tests use temporary directories to avoid changing sample data.
- CI compiles the C programs with strict warnings, runs the unit/integration suites and sanitizers, compiles the Arduino sketch for Uno, validates the Wokwi JSON, and parses the PowerShell launch scripts on Windows.

## Assessment evidence boundary

The Arduino compile and Wokwi JSON validation do not prove that a real Tinkercad circuit has been wired or operated. CI-generated terminal images are reproducible outputs from a GitHub runner, not screenshots of the student's Surface. The short silent MP4 is a preview, not the required individual 10-15-minute narrated presentation. The student must provide genuine Tinkercad screenshots and perform/record the required presentation.

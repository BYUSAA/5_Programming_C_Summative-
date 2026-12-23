# Test results and verification record

Last verified: **2026-12-23**.

## Final automated verification

**Result: PASS** — [GitHub Actions run #51379513166](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/51379513166), triggered by source/documentation commit `1184d2ca10f2f056c94bfb724e2164a2944d7d12`. The workflow completed all three jobs successfully. The evidence job then published commit `7427de12cbb26a1006815b566c74b23f230b18ed` to `main`.

| Check | Result | What was verified |
|---|---|---|
| Strict C build | PASS | Student Records, Sales Management and Document Analyzer compile using `-std=c11 -Wall -Wextra -Werror -pedantic`; Project 5 links with pthread support. |
| Project 2 Linux manager | PASS | Bash syntax; interactive menu; system information; CPU, memory and disk sampling; threshold validation; process search and safety checks; system-log inspection; user-selected report directory; health report generation; activity history and clearing. |
| Project 3 Student Records | PASS | Unit and integration coverage for dynamic records, student CRUD, course registration, marks updates, search, manual sorting, weighted academic analytics, duplicate rejection and save/reload persistence. |
| Project 4 Sales Management | PASS | Unit and integration coverage for transaction CRUD, validation, runtime function-pointer dispatch, predicate callbacks, callback comparators, manual sorting/search, sales analytics, timestamped report output and persistence. |
| Project 5 Document Analyzer | PASS | Case-insensitive keyword search, occurrence and matching-line counts, exact line numbers, concurrent per-file workers, separate reports, missing-file failure status and duplicate-basename report collision handling. |
| Project 1 sketch checks | PASS | Static sketch requirements, Wokwi diagram JSON validity, required component definitions and 21 virtual wire connections, plus source/Wokwi sketch synchronization. |
| AddressSanitizer | PASS | C unit and integration suite under AddressSanitizer and UndefinedBehaviorSanitizer. |
| Arduino Uno build | PASS | Arduino CLI compilation with Arduino AVR core and LiquidCrystal library. |
| Evidence generation | PASS | Actual CI program output rendered to screenshots and a silent MP4 preview; files published into the requested evidence folders. |

## Evidence files produced by the workflow

The generated screenshot set includes:
- Project 1 Wokwi wiring reference (not a simulator screenshot).
- Project 2 main menu, system information, CPU, memory, disk, process search, safe process termination, system-log inspection, user-selected report, and activity-log captures.
- Project 3 Student Records workflow capture.
- Project 4 Sales function-pointer/callback/report capture.
- Project 5 multithreaded analysis and generated per-file reports.

The video `evidence/demo video/automated_demo_preview.mp4` is a short silent preview assembled from selected generated screenshots.

## What is not verified by CI

- A real circuit simulation in **Tinkercad** with the physical virtual LCD, buttons and LEDs wired and operated. Wokwi is provided as a code-driven supplementary circuit; the assignment specifically names Tinkercad, so obtain lecturer approval before substituting it.
- Screenshots taken from the student's own Ubuntu/WSL and Tinkercad sessions.
- The student's individual 10–15-minute live demonstration or narrated recording.
- The student's ability to explain the code and answer the lecturer's questions.

CI-generated screenshots are renders of real program output from the GitHub runner. They are not photographs or screenshots of the student's own computer and do not count as the student's personal Tinkercad circuit evidence. The silent preview does not replace the required individual presentation.

A passing test suite improves confidence in the tested behavior; it cannot guarantee a particular grade.

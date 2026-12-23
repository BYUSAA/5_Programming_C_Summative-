# Test results and verification record

Last verified: **23 December 2026**.

## Final automated verification

**Result: PASS** — [GitHub Actions run #51405343119](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/51405343119), triggered by source/documentation commit `40366abd29aa55da414f7c165aa1c522747113da`. All four jobs completed successfully. The evidence-generation job published the final PNG/MP4 bundle to the `main` branch; the current evidence publication commit is `d1916c2f2830600f0308330cd0cecfd6da6b43e5`.

| Job / check | Result | What was verified |
|---|---|---|
| Linux build and integration | PASS | Strict C11 compilation for Projects 3-5; Bash syntax and integration checks for Project 2; Project 1 sketch, Wokwi diagram and sketch synchronization checks. |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | C unit and integration suites executed with memory/undefined-behavior instrumentation. |
| Arduino Uno compile | PASS | Arduino CLI compiled the occupancy sketch for `arduino:avr:uno` with the AVR platform and LiquidCrystal library. |
| Windows PowerShell validation | PASS | PowerShell parser validated both Windows Surface helper scripts on a Windows GitHub Actions runner. |
| Evidence generation and publication | PASS | Actual program commands ran through pseudo-terminals, interactive input echo was captured, Windows 11-style frames were rendered, the silent MP4 preview was created and binary assets were published to `main`. |

## Project-level verification detail

### Project 1 - Arduino

- Sketch static requirements checked: named pin definitions, OccupancyRecord structure, checked dynamic allocation, pointer usage, `millis()`, `INPUT_PULLUP`, and no blocking `delay()`.
- Wokwi JSON was parsed and validated for required parts and 21 virtual connections; the Wokwi sketch is checked for synchronization with the primary sketch.
- Arduino Uno target compilation passed.
- **Not verified:** a live Tinkercad circuit, LCD contrast, button behavior, LED behavior and the Serial Monitor in the student's own account. Those are still manual assessment activities.

### Project 2 - Linux System Health Manager

The Bash test suite checks shell syntax, menu startup/exit, system information, CPU/memory/disk sampling, threshold validation, process search/safety, root-mode termination refusal, log viewing/clearing, system-log inspection, user-selected report directories and health report generation.

### Project 3 - Student Records

The strict build, unit/integration tests and sanitizers cover dynamic student/course arrays, CRUD, course/marks updates, deletion/compaction, duplicate rejection, search, manual sorting, weighted academic analytics, sample data, save/reload and corrupt/truncated database handling.

### Project 4 - Sales Management

The strict build, unit/integration tests and sanitizers cover transaction CRUD, numeric/date validation, function-pointer dispatch, predicate callbacks, comparator callbacks, manual search/sort, report calculation, multiple report generation, persistence and corrupt/truncated database handling.

### Project 5 - Document Analyzer

The strict build, unit/integration tests and sanitizers cover case-insensitive/non-overlapping matching, occurrence and matching-line counts, exact line numbers, one worker per input, thread creation/join status, missing-file handling, duplicate input basenames, report collision handling and per-file report output.

## Evidence files published

The central `evidence/screenshots/` folder contains **19 PNGs**:
- A generated Arduino wiring concept (explicitly labelled mockup, not a Tinkercad capture).
- Linux monitor output views.
- Student Records workflow and generated academic report.
- Sales function-pointer/callback output and generated sales report.
- Multi-threaded worker output and the summary extracted from all three actual per-file reports.
- Intro and closing cards for the automated preview.

The `evidence/demo video/automated_demo_preview.mp4` is an approximately **50-second silent preview** with title/closing cards. It is not the individual 10-15-minute presentation.

## Checks that still require the student

- Run the actual circuit in **Tinkercad Circuits** and capture genuine screenshots of the wired circuit, LCD, buttons, LEDs, boundary cases and Serial Monitor.
- Run Projects 2-5 from the student's own Windows Surface/Ubuntu WSL environment and capture personal Windows Terminal screenshots.
- Perform or record the required 10-15-minute individual presentation, speaking through all five projects and answering questions.
- Update this file and `docs/evidence_index.md` only when the real manual observations have been completed.

A passing CI run verifies the tested code paths on clean runners. It does not prove that the student's desktop or Tinkercad session was operated and cannot guarantee a particular grade.

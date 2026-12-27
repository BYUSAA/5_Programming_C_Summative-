# Test results and verification record

> Simulator documentation was refreshed on 27 December 2026. The CI snapshot below is still the most recently recorded automated run at the time of this edit; it has not yet re-run against the documentation/helper changes. Live Wokwi behavior remains a manual check and is not marked PASS here.


Last successful automated verification: **27 December 2026**.

## Final automated verification

**Verification snapshot:** GitHub Actions run [#52157382376](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52157382376); source commit [18805af7744c5dbf8c4b0aa0210466c5f969dcf7](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/18805af7744c5dbf8c4b0aa0210466c5f969dcf7); evidence commit [07715e2292084ce1192f5ce9fd03eaee9c8d0f0d](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/07715e2292084ce1192f5ce9fd03eaee9c8d0f0d).

**Result: PASS** — [GitHub Actions run #52157382376](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52157382376), triggered by source/documentation/workflow commit `18805af7744c5dbf8c4b0aa0210466c5f969dcf7`. All four jobs completed successfully. The evidence-generation job published the regenerated PNG/MP4 bundle to the `main` branch as commit `07715e2292084ce1192f5ce9fd03eaee9c8d0f0d`.

| Job / check | Result | What was verified |
|---|---|---|
| Linux build and integration | PASS | `make check` completed: strict C11 builds for Projects 3-5; Bash syntax and integration checks for Project 2; Arduino sketch static validation; Wokwi diagram validation and sketch synchronization. |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | C unit and integration suites executed with memory and undefined-behavior instrumentation. |
| Arduino Uno compile | PASS | Arduino CLI compiled the occupancy sketch for `arduino:avr:uno` with the AVR platform and LiquidCrystal library. |
| Windows PowerShell validation | PASS | PowerShell parser validated both Windows Surface helper scripts on a Windows GitHub Actions runner. |
| Evidence generation and publication | PASS | Actual application commands ran through pseudo-terminals, interactive input echo was captured, Windows 11-style frames were rendered, the silent MP4 preview was created and PNG/MP4 assets were pushed to `main`. |

## Project-level verification detail

### Project 1 - Arduino

- Sketch static requirements checked: named pin definitions, `OccupancyRecord` structure, checked dynamic allocation, pointer usage, `millis()`, `INPUT_PULLUP`, and no blocking `delay()`.
- Wokwi JSON was parsed and validated for required parts and 21 virtual connections; the Wokwi sketch is checked for synchronization with the primary sketch.
- Arduino Uno target compilation passed.
- **Not verified:** a live Wokwi circuit, LCD display rendering, button behavior, LED behavior and Serial Monitor in the student's own account. Those remain manual assessment activities.

### Project 2 - Linux System Health Manager

The Bash test suite checks shell syntax, menu startup/exit, system information, CPU/memory/disk sampling, threshold validation, process search and safety, root-mode termination refusal, log viewing/clearing, system-log inspection, user-selected report directories and health report generation.

Additional regression cases verify that leading-zero thresholds are interpreted as decimal (for example, `08`), oversized values are rejected, Linux guest CPU counters are not double-counted, and two health reports created in the same second receive distinct filenames.

### Project 3 - Student Records

The strict build, unit/integration tests and sanitizers cover dynamic student/course arrays, CRUD, course/marks updates, deletion/compaction, duplicate rejection, search, manual sorting, weighted academic analytics, sample data, save/reload and corrupt/truncated database handling.

Academic-report publication uses a temporary sibling file and atomic rename. Tests check successful report creation and preservation of an existing destination on failed publication. The integration run also exercises the selected `STUDENT_REPORT_PATH` output.

### Project 4 - Sales Management

The strict build, unit/integration tests and sanitizers cover transaction CRUD, numeric/date validation, function-pointer dispatch, predicate callbacks, comparator callbacks, manual search/sort, report calculation, repeated report generation, persistence and corrupt/truncated database handling.

Additional API guards cover null database/callback inputs. Product text rejects pipe delimiters and carriage-return/newline characters so serialized rows cannot be injected. A final database-save failure returns a non-zero process status.

### Project 5 - Document Analyzer

The strict build, unit/integration tests and sanitizers cover case-insensitive/non-overlapping matching, occurrence and matching-line counts, exact line numbers, one worker per input, thread creation/join status, missing-file handling, duplicate input basenames, report collision handling and per-file report output.

The keyword search handles null line/keyword pointers safely. Before an atomic report is published, the matching line numbers are checked to be non-zero, strictly ascending and within the processed line count.

## Evidence files published

The central `evidence/screenshots/` folder contains **19 PNGs**:
- A generated Arduino wiring concept (explicitly labelled mockup, not a Wokwi capture).
- Focused Linux monitor views, including the measured CPU percentage, memory totals/available value, mounted filesystems, safe process termination, activity history and the actual user-selected health-report file contents.
- Student Records workflow and generated academic report.
- Sales function-pointer/callback output and generated sales report.
- Multi-threaded worker output and summaries from the actual per-file reports.
- Intro and closing cards for the automated preview.

The `evidence/demo video/automated_demo_preview.mp4` is an approximately **50-second silent preview** with title/closing cards. It is not the individual 10-15-minute presentation.

## Workflow behavior

Main-branch runs are serialized so concurrent evidence publishers cannot race while committing binary PNG/MP4 files. Documentation-only pushes (`docs/**` and Markdown files) are excluded from the CI push trigger; source, workflow and tooling changes still trigger verification.

## Checks that still require the student

- Run the actual circuit in **Wokwi** and capture genuine screenshots of the virtual circuit, LCD, buttons, LEDs, boundary cases and Serial Monitor.
- Run Projects 2-5 from the student's own Windows Surface/Ubuntu WSL environment and capture personal Windows Terminal screenshots.
- Perform or record the required 10-15-minute individual presentation, speaking through all five projects and answering questions.
- Update this file and `docs/evidence_index.md` only when the real manual observations have been completed.

A passing CI run verifies the tested code paths on clean runners. It does not prove that the student's desktop or Wokwi session was operated and cannot guarantee a particular grade.

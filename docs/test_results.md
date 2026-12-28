# Test results and verification record

## Latest successful automated run

**Result:** PASS  
**Workflow:** [GitHub Actions run #52291117583](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52291117583)  
**Tested source commit:** [69ffebd5016aabee94568828f0997eda7a3f8bcc](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/69ffebd5016aabee94568828f0997eda7a3f8bcc)  
**CI evidence commit:** [a782db2702110a6df96feabba7cefed32e8de4d4](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/a782db2702110a6df96feabba7cefed32e8de4d4)  
**Report refresh commit:** [2626f60b2da5d23bfcfea863bb245376886da750](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/2626f60b2da5d23bfcfea863bb245376886da750)

The run completed all four jobs successfully. The repair restored the Project 2 menu entry point at `Project_2_Linux_Monitoring/scripts/system_monitor.sh`, which the existing integration suite expects and executes.

| Job | Result | Verified work |
|---|---|---|
| Linux build and integration | PASS | `make check` built Projects 3–5 with strict C11 flags and ran the Bash integration checks, Arduino diagram/synchronization validation and shell syntax checks |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | C build and unit/integration suites completed with address and undefined-behavior sanitizers |
| Arduino Uno compile | PASS | Arduino CLI compiled the occupancy sketch for `arduino:avr:uno` with LiquidCrystal |
| Windows PowerShell validation | PASS | PowerShell parser validated the Windows assessment/evidence helper scripts |
| Evidence and report generation | PASS | CI built applications, captured repeatable output renders, generated a short silent preview, published evidence and refreshed the DOCX/PDF |

## Project-level verification boundaries

### Project 1 — Arduino Occupancy

CI validated the sketch's structure/pointer/allocation/timing patterns, Wokwi diagram JSON and source synchronization, and compiled the Arduino Uno sketch.

**Not established by CI:** live button operation, debouncing under real interaction, LCD display, LED state transitions or Serial Monitor behavior in a browser simulator. The repository project is on Wokwi, while the assessment brief specifies Tinkercad; this discrepancy must be resolved or disclosed.

### Project 2 — Linux System Health Manager

The integration suite exercised the interactive Bash entry point, menu startup/exit, system information, CPU/memory/disk sampling, threshold validation, activity log writing/viewing/clearing, system-log inspection, selected report directories, health-report generation and protected-process checks. Process termination is disabled in root mode and only permits a confirmed SIGTERM for a process owned by the current user.

### Project 3 — Student Records

The test suite covers strict C11 compilation, dynamic student/course storage, CRUD, input validation, weighted-average calculations, search, manual sorting, academic analytics, save/reload and malformed/corrupt-file handling. The sanitizer job also passed.

### Project 4 — Sales Management

The test suite covers transaction operations, validation, function-pointer dispatch, predicate/comparator callbacks, manual search/sort, report generation, persistence and malformed-file handling. The sanitizer job also passed.

### Project 5 — Document Analyzer

The test suite covers keyword matching, case-insensitive search, occurrence and line counts, per-file reports, multiple worker threads, joins, no-match behavior, missing files, duplicate basenames and invalid arguments. The sanitizer job also passed.

## CI-generated evidence

CI generated named output renders for the Project 1 wiring reference and Projects 2–5, plus `evidence/demo video/automated_demo_preview.mp4`. These items are generated on a GitHub runner. They are not screenshots of the student's Surface, not proof of a live Wokwi/Tinkercad session, and the short silent MP4 is not the 10–15-minute individual presentation.

Timestamped screenshot files are also present in project-specific and shared screenshot folders. Review each image before citing it in the final report.

## Presentation link

The student-provided recording is hosted externally:

[Google Drive — Programming C Summative demonstration](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)

Verify its access permissions, actual duration and contents before submission.

## Remaining manual requirements

- Resolve the Project 1 simulator difference: brief specifies Tinkercad; repository circuit currently uses Wokwi.
- Operate the accepted live simulator and record LCD/button/LED/Serial observations.
- Review all timestamped project screenshots and assign accurate captions.
- Confirm the Drive presentation is accessible and meets the 10–15-minute requirement.
- Keep the GitHub repository public until RO publishes grades.

A green CI run verifies the tested code paths on clean GitHub runners. It does not guarantee a grade or replace live assessment evidence.

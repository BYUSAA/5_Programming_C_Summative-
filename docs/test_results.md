# Test results and verification record

## Latest successful automated run

**Result:** PASS  
**Workflow:** [GitHub Actions run #52307918593](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52307918593)  
**Tested source commit:** [6e7f88a269379aeb8695946e66ffb5f20cac6884](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/6e7f88a269379aeb8695946e66ffb5f20cac6884)  
**CI evidence commit:** [625bf2f6cd07ac3f1f05a6e574884bb889439c26](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/625bf2f6cd07ac3f1f05a6e574884bb889439c26)  
Last successful automated verification: **28 December 2026**.

| Job | Result | What was verified |
|---|---|---|
| Linux build and integration | PASS | make check, strict C11 builds, Bash integration and Arduino source/diagram validation. |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | C unit/integration checks under memory and undefined-behavior instrumentation. |
| Arduino Uno compile | PASS | Arduino CLI compile for arduino:avr:uno with LiquidCrystal. |
| Windows PowerShell validation | PASS | Parser validation of Windows helper scripts. |
| Evidence/report generation | PASS | CI output renders, automated preview and DOCX/PDF report refresh. |

## Project coverage

- **Project 1:** Sketch structure/pointer/allocation/timing checks, Wokwi diagram validation, source synchronization and Arduino Uno compilation. Live button, LCD, LED and Serial Monitor behavior is not verified by CI. The assignment asks for Tinkercad; the current project uses Wokwi.
- **Project 2:** Interactive menu, system information, CPU/memory/disk sampling, thresholds, process safety, activity logging, system-log inspection, selected report destinations and health-report generation.
- **Project 3:** C11 build, dynamic student/course arrays, CRUD, validation, weighted calculations, manual search/sort, analytics, persistence and malformed-file handling.
- **Project 4:** C11 build, transactions, validation, function-pointer dispatch, predicate/comparator callbacks, manual search/sort, reports, persistence and malformed-file handling.
- **Project 5:** C11/pthread build, case-insensitive search, occurrence/line counts, worker lifecycle/joins, per-file reports, no-match/missing-file handling and invalid arguments.

## Evidence provenance and remaining manual work

CI renders are produced on GitHub-hosted runners, not on the student's Surface. The Project 1 wiring image is generated from the Wokwi diagram, not from a live simulator. The short automated preview is not the 10-15-minute individual presentation.

Remaining manual work: resolve the Tinkercad/Wokwi simulator requirement; operate and record the accepted simulator; review personal screenshots; personally demonstrate Projects 2-5; and verify the Drive presentation's access, duration and contents.

Presentation link: [Google Drive demonstration video](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing). The link is included in the report and README files but has not been independently verified for access or recording length.

A successful CI run verifies only the paths exercised on GitHub runners. It does not guarantee a grade or replace the required manual demonstration and presentation.

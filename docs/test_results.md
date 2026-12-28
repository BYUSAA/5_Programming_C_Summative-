# Test results and verification record

## Latest successful automated run

**Result:** PASS  
**Workflow:** [GitHub Actions run #52307636697](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52307636697)  
**Tested source commit:** [d6f0ee198f7a509b1c24066034a19efc88b8c7c5](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/d6f0ee198f7a509b1c24066034a19efc88b8c7c5)  
**CI evidence commit:** [d35b2cd2d40509405cad96ddba5a756f238a4a28](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/d35b2cd2d40509405cad96ddba5a756f238a4a28)  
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

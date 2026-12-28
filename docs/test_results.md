# Test results and verification record

## Latest successful automated run

**Result:** PASS  
**Workflow:** [GitHub Actions run #52293339433](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52293339433)  
**Tested source commit:** [b3ec33e5c9fbfdacaa8a86ca74d079db497bf1c0](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/b3ec33e5c9fbfdacaa8a86ca74d079db497bf1c0)  
**CI evidence commit:** [02af009ee938b6436158291d657b00354d82ee8d](https://github.com/BYUSAA/5_Programming_C_Summative-/commit/02af009ee938b6436158291d657b00354d82ee8d)  
Last successful automated verification: **28 December 2026**.

| Job | Result | What was verified |
|---|---|---|
| Linux build and integration | PASS | make check, strict C11 builds, Bash integration and Arduino source/diagram validation. |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | C unit/integration checks under memory and undefined-behavior instrumentation. |
| Arduino Uno compile | PASS | Arduino CLI compile for arduino:avr:uno with LiquidCrystal. |
| Windows PowerShell validation | PASS | Parser validation of Windows helper scripts. |
| Evidence/report generation | PASS (historical CI job) | The job generated temporary CI renders/preview assets and refreshed the DOCX/PDF. CI-only renders and preview assets have since been removed; they are not student-captured evidence. |

## Project coverage

- **Project 1:** Sketch structure/pointer/allocation/timing checks, Wokwi diagram validation, source synchronization and Arduino Uno compilation. Live button, LCD, LED and Serial Monitor behavior is not verified by CI. The assignment asks for Tinkercad; the current project uses Wokwi.
- **Project 2:** Interactive menu, system information, CPU/memory/disk sampling, thresholds, process safety, activity logging, system-log inspection, selected report destinations and health-report generation.
- **Project 3:** C11 build, dynamic student/course arrays, CRUD, validation, weighted calculations, manual search/sort, analytics, persistence and malformed-file handling.
- **Project 4:** C11 build, transactions, validation, function-pointer dispatch, predicate/comparator callbacks, manual search/sort, reports, persistence and malformed-file handling.
- **Project 5:** C11/pthread build, case-insensitive search, occurrence/line counts, worker lifecycle/joins, per-file reports, no-match/missing-file handling and invalid arguments.

## Evidence provenance and remaining manual work

The historical CI run generated terminal render images, a Wokwi wiring illustration, title/closing graphics and a short automated preview. These assets were produced by GitHub Actions, not captured by the student. They have since been removed from the repository so they cannot be mistaken for personal practical evidence. Their deletion does not change the historical result of the automated checks, but none of those generated assets should be submitted as the student's screenshots or presentation.

Remaining manual work: resolve the Tinkercad/Wokwi simulator requirement; personally operate and record the accepted simulator; capture and review genuine screenshots from the student's own Surface/Ubuntu-WSL environment for Projects 2–5; and verify the Google Drive presentation's access, duration and contents.

Presentation link supplied by the student: [Google Drive demonstration video](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing). The link has been included in the report and README, but access and recording length have not been independently verified.

A successful CI run verifies only the code paths exercised on GitHub-hosted runners. It does not prove personal simulator operation, personal screenshot capture, a live demonstration or a grade outcome.

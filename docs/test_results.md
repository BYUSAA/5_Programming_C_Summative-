# Test results

Recorded on 2026-12-18. The repository has been verified locally and in GitHub Actions.

## Local verification

| Command | Result | Notes |
|---|---|---|
| `make clean && make check` | PASS | All three C applications compiled with `-std=c11 -Wall -Wextra -Werror -pedantic`; Project 2 Bash checks, C unit/integration tests, Arduino sketch static checks, and Bash syntax checks passed. |
| `make sanitize-test` | PASS | All three C applications and their unit/integration tests passed with AddressSanitizer and UndefinedBehaviorSanitizer enabled. |
| Project 2 menu smoke test | PASS | The interactive entry point displayed the menu, accepted exit, and logged the exit event. |
| Project 1 static sketch checks | PASS | Checked required structure, allocation, pointer, LCD, `millis()` and debounce markers, and absence of `delay(`. This does not validate circuit wiring or electrical behavior. |

Final remote workflow on the verified implementation commit passed both Linux and Arduino jobs. The local container used GCC 14.2.0. ShellCheck, Valgrind and Arduino CLI were not installed in the local container, so no local result is claimed for those tools.

## Remote GitHub Actions verification

**Result: PASS** — [final GitHub Actions run](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/50340330503) on commit `8b27cf3a96428cc5bd3e088de653372d4aaa9048`.

| Job / check | Result | Evidence |
|---|---|---|
| Strict C build | PASS | All three applications built using `-std=c11 -Wall -Wextra -Werror -pedantic`. |
| Student Records | PASS | Unit and integration tests passed for CRUD, course management, search/sort, analytics and persistence. |
| Sales Management | PASS | Unit and integration tests passed for CRUD, function-pointer dispatch, callbacks, search/sort, reports and persistence. |
| Document Analyzer | PASS | Keyword-search unit tests and multithreaded integration tests passed. |
| Linux Monitoring | PASS | Bash syntax, thresholds, activity logging, protected-PID checks, confirmed log clearing, CPU/memory/disk monitoring, report generation, process safety, menu startup and graceful exit passed. |
| Arduino static checks | PASS | Sketch requirements checker passed. |
| AddressSanitizer / UndefinedBehaviorSanitizer | PASS | The complete C unit and integration suite passed in the sanitizer job. |
| Arduino Uno compilation | PASS | `arduino-cli compile --fqbn arduino:avr:uno` succeeded with Arduino AVR core 1.8.8 and LiquidCrystal 1.0.7. The compiled sketch used 5,342 bytes (16%) of flash and 281 bytes (13%) of global SRAM. |

## Checks still requiring the target environment

- Import the sketch into Tinkercad, assemble the documented circuit, run button/LCD/LED/Serial Monitor scenarios, and capture genuine simulation screenshots.
- Repeat the Linux shell application checks on the student's own Ubuntu/WSL environment and capture screenshots from that environment.
- Capture terminal screenshots showing student CRUD, sales function-pointer/callback execution, and multithreaded processing with per-file reports.
- Perform and record the required 10–15-minute live demonstration.
- Update `docs/evidence_index.md` with the captured evidence.

A compiler/test pass verifies the scenarios exercised by the suite; it does not prove a live Tinkercad simulation or guarantee a particular academic grade.

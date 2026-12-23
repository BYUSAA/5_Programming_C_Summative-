# Assignment requirements traceability

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Assessment:** Programming C Summative — 30 points

This matrix maps the assignment brief to the current implementation. A passing CI check verifies only the exercised software behavior. It does not turn a required manual Tinkercad simulation or student presentation into an automated pass.

## Project 1 — Smart Occupancy Monitoring and Access Control (5 points)

| Rubric requirement | Implementation | Verification / evidence |
|---|---|---|
| Arduino Uno and required electronic components | `Project_1_Arduino_Occupancy/wokwi/diagram.json`; Tinkercad assembly instructions | Wokwi JSON validator; actual Tinkercad circuit still required |
| Entry and exit buttons | D7 / D8, active-low `INPUT_PULLUP` | `tests/verify_sketch.sh`; manual Tinkercad button testing pending |
| LCD displays current occupancy and available capacity | `updateOccupancyDisplay()` in `src/occupancy_monitor.ino` | Arduino Uno compile; actual LCD display test pending |
| Green/red LEDs represent available/full states | `updateLedStatus()`, D9/D10 | Arduino compile; actual LED state tests pending |
| Occupancy cannot exceed max or fall below zero | `validateEntry()`, `validateExit()`; capacity invariant | Source check; manual 0/10 and 10/10 boundary tests pending |
| Structures and pointers | `OccupancyRecord` and its pointer | Source review / static checks |
| Dynamic memory allocation | Checked `malloc()` of occupancy record | Source review / static checks |
| Non-blocking timing and debounce | `millis()`-based button debounce and LCD refresh; no `delay()` | Static sketch validation; actual press/hold test pending |
| Serial Monitor messages/statistics and errors | Startup, accepted/rejected events, occupancy and counters | 9600-baud Serial Monitor test in Tinkercad pending |
| Documentation and testing | `documentation/`, `tests/manual_test_cases.md` | Manual results file remains PENDING until Tinkercad run |

## Project 2 — Linux System Health and Resource Monitoring Manager (5 points)

| Rubric requirement | Implementation | Verification / evidence |
|---|---|---|
| Interactive Bash menu and input validation | `scripts/system_monitor.sh`, `lib/input_validation.sh` | `tests/run_tests.sh`, CI Linux job |
| Hostname, OS, kernel, architecture, time and uptime | `lib/system_info.sh` | CI menu/system-information scenario |
| CPU utilization, high-CPU processes and threshold | `lib/cpu_monitor.sh`, `/proc/stat`, `ps` | CI live CPU sampling test and render |
| Memory total/used/available/percentage and threshold | `lib/memory_monitor.sh`, `free` | CI memory test and render |
| Disk usage and threshold | `lib/disk_monitor.sh`, `df` | CI disk test and render |
| Process listing and search by PID/name | `lib/process_manager.sh` | CI process/list/search checks and render |
| Safe process termination after confirmation | PID validation, root-mode block, ownership check, protected PIDs, exact `YES`, SIGTERM only | CI protected-PID and disposable process scenario; personal Ubuntu/WSL screenshot pending |
| User-selected health-report location | `read_report_directory()`, `lib/report_generator.sh` | CI selected-directory integration test and render |
| Timestamped health reports | `lib/report_generator.sh` | CI report-generation check |
| Activity log, view and confirmed clearing | `lib/activity_logger.sh` | CI log write/view/clear tests |
| System log inspection and error fallback | `lib/system_log_viewer.sh` | CI controlled-log test |
| Modular shell functions and documentation | `lib/*.sh`, `documentation/` | Syntax checks and integration tests |

## Project 3 — Student Academic Records and Performance Analytics (5 points)

| Rubric requirement | Implementation | Verification / evidence |
|---|---|---|
| Student/course structures | `include/student.h` | Strict C build and unit tests |
| Register, view, update and delete students | `src/student_manager.c`, menu in `src/main.c` | CRUD integration test |
| Add courses and update/view marks | `src/course_manager.c` | Course/marks integration tests |
| Dynamic memory with allocation, growth, shrink and free | `src/student_manager.c`, nested course arrays, delete compaction | Unit tests, ASan/UBSan |
| Manual search by ID/name/programme | `src/search.c` | Search integration test |
| Manual sorting by ID/name/average/programme | `src/sort.c`; no `qsort()` | Sort integration test and source review |
| Weighted average and pass/fail at 50% | `src/student_manager.c`, `src/analytics.c` | Analytics integration tests |
| Cohort analytics, highest/lowest, course averages, programme counts | `src/analytics.c` | Academic report assertions |
| File saving/loading and malformed-data handling | `src/storage.c`; temporary file + fsync + rename; fail-closed load | Save/reload and corrupt-file preservation tests |
| Documentation and sample data | `documentation/`, `data/sample/` | Documentation review and automated fixtures |

## Project 4 — Sales Transaction Processing and Analysis (5 points)

| Rubric requirement | Implementation | Verification / evidence |
|---|---|---|
| Transaction structure and dynamic database | `include/transaction.h`, `src/transaction_manager.c` | Unit tests and strict build |
| Add, display, update and delete transactions | `src/transaction_manager.c` | CRUD integration tests |
| Valid IDs, quantities, finite prices and calendar dates | `src/validation.c` | Validation unit/integration tests |
| Runtime function-pointer dispatch | `sales_operation_t`, operation table in `src/sales_operations.c` | Function-pointer integration test |
| Predicate callbacks for filtering/counting | `transaction_predicate_t`, `src/callbacks.c` | Callback integration tests |
| Comparator callbacks and manual sorting | `transaction_compare_t`, `src/sort.c`, no `qsort()` | Comparator/sort unit tests |
| Manual searching | `src/search.c` | Search integration test |
| Revenue, average, highest/lowest, units and product revenue | `src/analytics.c` | Report assertions |
| File persistence and data validation | `src/storage.c`; atomic replacement and fail-closed loading | Save/reload and corrupt-file tests |
| Documentation and demonstration | `documentation/`, Project 4 README | Explain and show actual pointer/callback execution in individual presentation |

## Project 5 — Multi-threaded Document Search and Analysis (5 points)

| Rubric requirement | Implementation | Verification / evidence |
|---|---|---|
| Command-line keyword and multiple input paths | `src/main.c`, `src/input_validation.c` | Argument integration tests |
| One POSIX worker per input file | `pthread_create()` in `src/main.c` | Multi-file integration test |
| Worker processes input independently | `src/thread_worker.c` | Per-file output and unit/integration tests |
| Main joins every created thread | `pthread_join()` in `src/main.c` | Worker joined messages and integration test |
| Case-insensitive keyword matching | `src/keyword_search.c` | Case-insensitive unit tests |
| Count occurrences, lines and matching line numbers | `DocumentResult`, `src/thread_worker.c` | Exact count/line-number integration assertions |
| Separate report per input | `src/path_utils.c`, `src/report_writer.c` | Multiple reports and duplicate-basename collision test |
| Per-thread creation/processing/completion/error status | `src/main.c`, `src/thread_worker.c` | Lifecycle assertions |
| Handle input, allocation, thread and report failures | `src/main.c`, `src/thread_worker.c`, `src/report_writer.c` | Missing-file and report-collision tests; join failure path code review |
| Cleanup and memory safety | Main cleanup after join, worker line buffers and matching-line arrays | ASan/UBSan suite |

## Presentation–Recording (5 points)

| Rubric requirement | Preparation | Actual completion |
|---|---|---|
| Prepared 10–15-minute individual demonstration | `docs/presentation/demonstration_script.md`, checklist | Student must perform/record it |
| Explain purpose, design, programming concepts and code | Project READMEs and implementation documentation | Student must explain in own words |
| Demonstrate working behavior and error handling | Test scripts and demo sequence | Tinkercad and personal Surface runs required |
| Answer questions confidently | Prepared revision guide at `docs/presentation/technical_questions.md`; use it to practise explaining the implementation in your own words | Lecturer assesses the student's live answers |

## Status summary

- Automated build, integration and sanitizer checks are recorded in `docs/test_results.md`.
- CI-rendered Windows Terminal-style program captures are in `evidence/screenshots/`; they are from the GitHub runner, not the student's device.
- `project1_wokwi_wiring_reference.png` is a generated wiring concept, not a simulator screenshot.
- The actual Tinkercad circuit and individual 10–15-minute presentation remain manual assessment requirements.

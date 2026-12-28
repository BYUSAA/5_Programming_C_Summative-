# Assignment requirements traceability

**Assessment:** Programming C Summative — 30 points  
**Structure:** five project criteria (5 points each) plus the presentation criterion (5 points).

This matrix describes where the current implementation addresses the supplied assignment. Automated tests verify only the paths they execute. Manual simulator operation, personal demonstrations and the student's presentation remain separate evidence.

## Project 1 — Smart Occupancy Monitoring and Access Control

| Assignment requirement | Current implementation | Evidence / status |
|---|---|---|
| Arduino Uno and electronic components | Uno, LCD1602, ENTRY/EXIT buttons, green/red LEDs and resistors in `wokwi/diagram.json` | Wokwi diagram validation and Arduino compile; brief asks for Tinkercad, so platform difference must be resolved |
| Entry/exit events | D7/D8 with `INPUT_PULLUP` | Live simulator event tests still need recorded observations |
| Max/min occupancy limits | `validateEntry()`, `validateExit()` enforce 0–10 | Static/source checks; live boundary tests must be recorded |
| LCD occupancy and remaining capacity | `updateOccupancyDisplay()` | Arduino compile; live display behavior requires observation |
| Green/full red LED status | `updateLedStatus()` on D9/D10 | Arduino compile; live LED status requires observation |
| Structure and pointers | `OccupancyRecord`, `OccupancyRecord *occupancy`, pointer-based functions | Present in sketch |
| Dynamic allocation | Checked `malloc()` during setup | Present in sketch; object remains allocated for the embedded program lifetime |
| Non-blocking debounce/update | `millis()`, 35 ms debounce, 250 ms display refresh, no `delay()` | Static check; live input behavior requires observation |
| Serial statistics/errors | 9600 baud, accepted/rejected event counters | Verify in live Serial Monitor |

**Simulator note:** the assignment explicitly requests Tinkercad; current repository files describe Wokwi. The report must not represent Wokwi as Tinkercad.

## Project 2 — Linux System Health and Resource Monitoring Manager

| Assignment requirement | Current implementation | Evidence / status |
|---|---|---|
| Interactive menu and reusable functions | `scripts/system_monitor.sh` and `lib/*.sh` | Run `tests/run_tests.sh` and manually navigate the menu |
| System identity/date/uptime | `lib/system_info.sh` | Integration test |
| CPU usage and high-CPU processes | `lib/cpu_monitor.sh`, `/proc/stat`, `ps` | Integration test |
| Memory totals/percentage | `lib/memory_monitor.sh`, `free` | Integration test |
| Disk usage and threshold warnings | `lib/disk_monitor.sh`, `df` | Integration test |
| Process list and search | `lib/process_manager.sh` | Integration test |
| Confirmed safe termination | Root refusal, protected-PID and ownership checks, exact `YES`, SIGTERM only | Protected-target test; demonstrate only with a disposable process you own |
| User-selected timestamped report | `lib/report_generator.sh` | Integration test creates reports in selected folders |
| Activity view/clear | `lib/activity_logger.sh` | Log write/view/confirmed-clear integration test |
| System-log inspection | `lib/system_log_viewer.sh` | Test with a readable controlled file; live journal availability varies by system |
| Input validation and error handling | `lib/input_validation.sh`, command checks and guarded actions | Integration and syntax tests |

## Project 3 — Student Academic Records and Performance Analytics

| Assignment requirement | Current implementation | Evidence / status |
|---|---|---|
| Student and course structures | `include/student.h` and related headers | Strict C build |
| Student/course CRUD | `student_manager.c`, `course_manager.c` | Unit/integration tests |
| Dynamic memory and pointers | Dynamic student array and per-student course arrays; checked allocation, growth and cleanup | Unit tests and sanitizer workflow |
| Manual searching | `src/search.c` | Search integration tests |
| Manual sorting without `qsort()` | `src/sort.c` | Sorting tests and source |
| Weighted average and 50% pass threshold | `src/student_manager.c`, `src/analytics.c` | Analytics tests |
| Cohort and course reports | Student/course totals, weighted average, highest/lowest, pass/fail, course average and programme counts | Generated academic report |
| File persistence | `src/storage.c`, temporary write + flush/sync + rename, validated load | Save/reload and corrupt-file tests |
| Input/error handling | Validation and failed-load/report protection | Integration tests |

## Project 4 — Sales Transaction Processing and Analysis

| Assignment requirement | Current implementation | Evidence / status |
|---|---|---|
| Transaction structures and CRUD | `include/transaction.h`, transaction manager | Unit/integration tests |
| Dynamic memory | Expandable transaction array with checked allocation and cleanup | Unit tests/sanitizers |
| Function pointers | `sales_operation_t` and runtime operation table | Function-pointer dispatch test and demonstration |
| Callback functions | Predicate callback for filtering/counting and comparator callback for manual sorting | Callback unit/integration tests |
| Manual searching/sorting | Search and sorting modules; no `qsort()` | Integration tests |
| Sales calculations and report | Revenue, average, highest/lowest, units and selected-product revenue | Sample and generated report |
| File persistence and validation | Transaction save/load with validation and safe replacement | Save/reload and malformed-file tests |

## Project 5 — Multi-threaded Document Search and Analysis

| Assignment requirement | Current implementation | Evidence / status |
|---|---|---|
| Keyword and multiple input files | Command-line interface in `src/main.c` | Argument integration tests |
| One worker for each input file | `pthread_create()` and worker argument/result structures | Multi-file test |
| Join successfully created workers | `pthread_join()` before final result handling | Thread lifecycle test |
| Case-insensitive search | Keyword matching module | Unit tests |
| Occurrence/line counts and matching line numbers | Worker result counters and 1-based line list | Exact report assertions |
| Separate file reports | Report writer with unique per-input paths | Report tests |
| Status and failure handling | Thread status messages, input/report errors and cleanup | Missing-file and report tests |

## Presentation / recording

The rubric requires a 10–15-minute individual demonstration. Use the repository's demonstration script and technical questions to prepare, then demonstrate the actual applications and explain the implementation. The supplied video link is [hosted on Google Drive](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing). Verify access and the recording's actual duration/content before submission.

## Verification record

Consult `docs/test_results.md` and the repository's [GitHub Actions page](https://github.com/BYUSAA/5_Programming_C_Summative-/actions) for the latest workflow result. A successful automated run is not proof of live simulator operation, personal desktop use or presentation completion.

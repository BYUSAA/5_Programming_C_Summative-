---
title: "Programming C Summative Technical Report"
author: "Byusa M Martin De Poles"
date: "28 December 2026"
toc: true
toc-depth: 2
numbersections: false
---

PROGRAMMING C

SUMMATIVE TECHNICAL REPORT

Five practical projects in embedded systems, Linux administration and C programming


| REPORT DETAIL | VALUE |
| --- | --- |
| Student | Byusa M Martin De Poles |
| Student ID | 811201785 |
| Assessment | Programming C Summative |
| Repository | https://github.com/BYUSAA/5_Programming_C_Summative- |
| Report date | 28 December 2026 |
| Assessment structure | Five technical projects and an individual presentation criterion; 30 points total as stated in repository assessment documentation. |

Prepared from the repository contents and verification records available on 28 December 2026.


# Document status and evidence boundary

This report describes the implementations currently documented in the GitHub repository and the automated verification record available when the report was prepared. It does not claim that every feature has been personally demonstrated, that every retained screenshot has been individually reviewed, or that the supplied video link has been independently checked.

The report contains no generated terminal screenshots, generated wiring illustration or automated preview video. Earlier GitHub Actions-generated visual assets were removed because they were not captured by the student and must not be presented as personal practical evidence.


| ITEM | CURRENT REPORT TREATMENT |
| --- | --- |
| Source code and project structure | Described from current repository files and project READMEs. |
| Automated test result | Historical successful GitHub Actions run is identified by workflow ID and tested source commit; it is not represented as a run on this report revision. |
| Project 1 live simulator | Pending; repository circuit uses Wokwi while the assignment wording specifies Tinkercad. |
| Personal screenshots | Timestamped screenshots in project folders were sampled. The sampled examples show the student-style WSL prompt and project output; all files still require the student final review. |
| Individual presentation | The supplied Google Drive link is reproduced, but access, duration and contents remain unverified. |


# Contents

- 1. Executive summary
- 2. Assessment scope and repository organisation
- 3. Development environment and engineering approach
- 4. Project 1 - Smart Occupancy Monitoring and Access Control
- 5. Project 2 - Linux System Health and Resource Monitoring Manager
- 6. Project 3 - Student Academic Records and Performance Analytics
- 7. Project 4 - Sales Transaction Processing and Analysis
- 8. Project 5 - Multi-threaded Document Search and Analysis
- 9. Automated verification and test coverage
- 10. Practical evidence, limitations and outstanding work
- 11. Build and execution reference
- 12. Conclusion
- Appendix A - Repository map
- Appendix B - Presentation reference
- Repository references

# 1. Executive summary

The Programming C Summative repository contains five independent practical projects designed to demonstrate embedded programming, Linux system administration, structured C programming, callback and function-pointer design, file persistence, algorithm implementation and concurrent processing. The work is organised in a single public GitHub repository with project-level source, tests, sample data, documentation and execution instructions.

Project 1 is an Arduino Uno occupancy counter with two button inputs, an LCD, status LEDs and Serial Monitor feedback. Project 2 is an interactive Bash tool for inspecting Linux system health and managing a limited set of user-owned processes safely. Project 3 manages students and course records using structures and nested dynamic arrays. Project 4 manages sales transactions and demonstrates function pointers and callbacks. Project 5 searches multiple text files concurrently using POSIX threads and creates an individual report for each input file.

The repository records a successful GitHub Actions run for source commit b3ec33e5c9fbfdacaa8a86ca74d079db497bf1c0. The run completed successfully on 28 December 2026 and included Linux build/test, sanitizer, Arduino Uno compilation, Windows PowerShell validation and an evidence/report-generation job. That run predates the later evidence cleanup and report/documentation-only commits; this report does not claim a new workflow run was executed for the final report revision.

The principal outstanding assessment issue is Project 1 platform alignment: the current implementation uses Wokwi, whereas the assignment documentation names Tinkercad. Live simulator behaviour must be tested on the platform accepted by the lecturer. The Google Drive presentation link and retained timestamped screenshots also require final access/content review by the student.


## Report outcomes at a glance


| PROJECT | IMPLEMENTATION | KEY TECHNICAL EMPHASIS |
| --- | --- | --- |
| 1. Occupancy monitor | Arduino C/C++ sketch on Uno R3 | Structures, pointers, malloc, button debouncing, LCD/LED/Serial I/O. |
| 2. Linux health manager | Bash on Ubuntu / WSL 2 | System metrics, validation, process safety, logging and reports. |
| 3. Student records | C11 command-line application | Nested dynamic memory, CRUD, manual search/sort, weighted analytics and persistence. |
| 4. Sales management | C11 command-line application | Transaction data, function-pointer dispatch, callback predicates/comparators and persistence. |
| 5. Document analyzer | C11 with POSIX threads | Concurrent per-file work, case-insensitive matching, joins and per-file reports. |


# 2. Assessment scope and repository organisation

The repository overview describes the assessment as five technical projects worth five points each, plus an individual presentation/recording criterion worth five points, for 30 points in total. The work is divided into the five project folders below. The project READMEs and requirements traceability document map the implementation to the intended outcomes.


| FOLDER | PURPOSE |
| --- | --- |
| Project_1_Arduino_Occupancy/ | Arduino sketch, Wokwi circuit files, component/pin documentation, static checks and manual simulator test records. |
| Project_2_Linux_Monitoring/ | Bash menu controller, reusable shell libraries, configuration, integration tests, runtime log/report locations and screenshots. |
| Project_3_Student_Records/ | C source and headers, student/course sample data, tests, documentation and academic report generation. |
| Project_4_Sales_Management/ | C source and headers, transaction fixtures, tests, callback/function-pointer documentation and sales reporting. |
| Project_5_Document_Analyzer/ | C source and headers, sample text documents, pthread worker implementation, tests and per-file reporting. |
| docs/ | Architecture and setup notes, requirements traceability, test records, evidence index, submission checklist and presentation preparation. |
| tools/ and .github/ | Local validation/Windows helper scripts and GitHub Actions workflows. |


## Assessment boundary

The source code and automated tests address the technical implementation. They do not independently demonstrate a student’s live operation of an electronic simulator, personal use of a local desktop environment, authorship of every screenshot, or completion of the individual oral/video presentation. Those elements are treated separately in Section 10.


# 3. Development environment and engineering approach

The repository setup guidance recommends Windows 11 as the desktop environment with Ubuntu on WSL 2 for Bash, GCC, make and pthread work. The Arduino project is maintained as an Arduino Uno sketch with a Wokwi circuit. The C applications target C11 and use strict compiler warnings. The documented build flags are -std=c11, -Wall, -Wextra, -Werror and -pedantic; Project 5 also links pthread support.


## 3.1 Shared design principles

- Separation of concerns: application entry points, domain operations, validation, storage, display/reporting and tests are separated into focused modules or shell libraries.
- Validation before mutation: user input and loaded records are checked before they alter persistent in-memory state.
- Explicit resource ownership: dynamic allocations are checked and released by the owning database or worker lifecycle, with nested allocations handled deliberately.
- Safe persistence: database/report writes use temporary files and rename where documented, reducing the risk of replacing a valid file with a partial write.
- Manual algorithm implementation: Projects 3 and 4 implement search and sorting in project code rather than delegating sorting to qsort().
- Test separation: committed fixtures are fictional examples; runtime databases, reports, logs and build outputs are kept separate from sample fixtures.

## 3.2 Install and verify tools


```bash
sudo apt updatesudo apt install -y git build-essential make bash coreutils procps util-linux python3git --versiongcc --versionmake --versionbash --version
```

The command block is a setup reference from the repository documentation. It is not a statement that these commands were executed during preparation of this report.


# 4. Project 1 - Smart Occupancy Monitoring and Access Control

Project 1 models a small facility with a maximum occupancy of 10 people. An ENTRY pushbutton increments the count and an EXIT pushbutton decrements it. An LCD1602 displays the current occupancy and spaces available. The green LED indicates capacity remains; the red LED indicates the facility has reached maximum capacity. Serial output reports accepted and rejected events.


| ATTRIBUTE | IMPLEMENTATION |
| --- | --- |
| Board | Arduino Uno R3 |
| Capacity | 10 occupants |
| Input pins | ENTRY D7 and EXIT D8; both use INPUT_PULLUP. |
| Output pins | Green LED D9 and red LED D10. |
| LCD pins | RS D12, E D11, D4-D7 mapped to D5, D4, D3 and D2. |
| Timing | 35 ms button debounce; 250 ms periodic display refresh using millis(). |
| Serial | 9600 baud. |


## 4.1 State model and boundary rules

The OccupancyRecord structure stores current occupancy, maximum capacity and accepted/rejected entry/exit counters. The system is designed to maintain the invariant: 0 <= currentOccupancy <= maximumCapacity. An entry is accepted only below capacity; an exit is accepted only when occupancy is greater than zero. Rejected events leave the occupancy count unchanged and update the corresponding rejection counter.


| CONDITION | EXPECTED STATE |
| --- | --- |
| Start / empty | 0 of 10; 10 spaces available; green ON; red OFF. |
| Entry accepted | Occupancy increases by one; available spaces decrease by one. |
| Exit accepted | Occupancy decreases by one; available spaces increase by one. |
| At full capacity | 10 of 10; green OFF; red ON. |
| Entry while full | Rejected; count remains 10; Serial Monitor reports the boundary violation. |
| Exit while empty | Rejected; count remains 0; Serial Monitor reports the boundary violation. |


## 4.2 Implementation details

- The OccupancyRecord is allocated with malloc() during setup(), and the returned pointer is checked before the application uses the record.
- Functions receive pointers to occupancy and debounced-button records, so validation and updates operate on the shared record without copying the structure.
- Both buttons use INPUT_PULLUP. A stable HIGH-to-LOW transition is treated as a press after the 35 ms debounce interval.
- millis() is used for debounce and periodic LCD refresh, avoiding delay()-based blocking in the main loop.
- LCD lines are padded to 16 characters to clear leftover characters after shorter updates.
- The allocation remains in use for the lifetime of the embedded program. The sketch has no normal shutdown path, so it does not call free() during operation; this is a lifetime decision to explain in the presentation.

## 4.3 Circuit and simulator status

The repository diagram contains an Arduino Uno R3, an LCD1602, two buttons, two LEDs and two 220-ohm resistors. The virtual LCD is connected directly in the Wokwi diagram; the documented design does not include a separate breadboard or contrast potentiometer. The project link is:


[Open the Smart Occupancy Wokwi project](https://wokwi.com/projects/484587573021609985)

Simulator alignment: Pending - The assignment brief specifies Tinkercad but the repository currently uses Wokwi. The report does not represent Wokwi as Tinkercad or assume lecturer acceptance.

Live button/LCD/LED/Serial tests: Pending - The repository manual test-results file records PENDING until the student has run and documented all cases in the accepted simulator.


# 5. Project 2 - Linux System Health and Resource Monitoring Manager

Project 2 is an interactive Bash application for inspecting Linux system identity, resource utilisation, processes, system logs and activity history. It can generate a timestamped system health report in a user-selected directory. The intended environment is Ubuntu Linux, including Ubuntu on WSL 2.


## 5.1 Main features


| MENU OPTION | FUNCTION |
| --- | --- |
| 1 | Display hostname, operating system, kernel, architecture, date/time and uptime. |
| 2 | Sample CPU use, show high-CPU processes and compare use with a threshold. |
| 3 | Display total, used and available memory and compare use with a threshold. |
| 4 | List mounted filesystems and compare disk usage with a threshold. |
| 5 | List processes and search by process name or PID. |
| 6 | Request safe termination after validating PID, ownership and exact YES confirmation. |
| 7 | Generate a timestamped health report in the selected report directory. |
| 8-9 | View activity history or clear it after the user types YES. |
| 10 | Inspect the system journal or a readable configured log file. |
| 0 | Exit the application. |


## 5.2 Design and resource collection

- The main controller is scripts/system_monitor.sh. Reusable operations are sourced from shell libraries in lib/.
- The application uses set -Eeuo pipefail and loads a local configuration file only when it is readable. Because that configuration is executable Bash, the README warns users to trust the file they source.
- Default threshold values are 80% CPU, 80% memory and 85% disk. They can be overridden by configuration/environment settings.
- CPU utilisation is derived from two samples of /proc/stat separated by a one-second interval; guest counters are not double-counted.
- Memory statistics are read from free, and filesystem statistics from standard Linux utilities such as df.
- Runtime activity logs and generated reports are stored in project-local runtime/generated directories by default; environment variables can redirect them for tests or custom runs.

## 5.3 Process-termination safety

Process termination is deliberately constrained. The function refuses to operate when the monitor is running as root, validates the PID format and size, protects PID 0, PID 1 and the monitor shell/parent shell, checks that the process exists and belongs to the current user, displays the selected process and requires the exact word YES. Immediately before signalling, it rechecks process existence and ownership. It sends SIGTERM only; it does not use SIGKILL. The documented demonstration uses a disposable sleep process created by the student.


## 5.4 Testing scope

The Project 2 integration test checks shell syntax, threshold validation, activity logging, protected process identifiers, system information, CPU/memory/disk collection, report generation in chosen directories, repeated report naming, system-log inspection and the interactive menu exit path. The test suite is designed not to terminate unrelated processes. A local manual run is still needed to capture the student’s own terminal screens and show the application in use.


# 6. Project 3 - Student Academic Records and Performance Analytics

Project 3 is a menu-driven C11 application that manages students and the courses attached to each student. Its functions include registration, listing, detailed viewing, updates, deletion, course registration, mark updates, academic performance display, search, sorting, report generation and file persistence.


## 6.1 Data structures and memory ownership

The database owns a dynamically resized array of Student structures. Each student owns a separate dynamically resized array of Course structures. The program checks memory allocations, uses realloc() as collections grow, frees nested course arrays when a student is deleted and releases all owned allocations when the database is destroyed. Pointer-based operations allow modules to update the database and individual records.


## 6.2 Validation and academic calculations


| RULE | BEHAVIOUR |
| --- | --- |
| Student identifier | Must be positive and unique. |
| Course code | Unique within an individual student record. |
| Marks | Must be finite and between zero and a positive maximum mark. |
| Year of study | Validated from 1 through 8. |
| Pass rule | A course passes at 50% or more of its maximum mark. |
| Weighted average | Sum of marks obtained divided by sum of maximum marks, multiplied by 100. |

The academic report summarises student and course counts, overall weighted average, highest and lowest student averages, pass/fail counts, average by course and students per programme. This is a combined weighted calculation rather than a simple unweighted average of course percentages.


## 6.3 Search, sort and persistence

Search supports student ID, first name, last name and programme. Sorting supports ID, name, average and programme. Search and sorting are implemented in project source rather than delegated to qsort(). The default database path is data/runtime/students.db relative to the project directory, and STUDENT_DB_PATH can override it. The default academic report path is reports/generated/academic_report.txt, with STUDENT_REPORT_PATH available to select another path.

The storage module validates serialized records while loading and reconstructs nested allocations. Database/report writes use temporary output and rename after successful completion, so a failed write does not silently replace a previous valid file. Malformed or truncated input is covered by tests.


## 6.4 Build and run


```bash
make -C Project_3_Student_Records clean all test./Project_3_Student_Records/build/student_records
```


# 7. Project 4 - Sales Transaction Processing and Analysis

Project 4 is a menu-driven C11 application for recording and analysing sales transactions. Each transaction contains a unique identifier, product name, quantity, unit price, calculated amount and date. The menu supports create/read/update/delete operations, calculation dispatch, callback filtering, searching, sorting, report generation and persistence.


## 7.1 Function pointers and callbacks

A sales operation function-pointer type is used to select and invoke a calculation at runtime. Menu option 5 dispatches a selected operation through a table of compatible functions. Menu option 6 supplies callback predicates to filtering/counting operations. A comparator callback controls the manual sorting routine. These mechanisms allow shared algorithms to operate with different calculation or selection behaviour without duplicating the traversal logic.


## 7.2 Validation, calculations and algorithms

- Transaction IDs must be positive and unique; quantities must be positive.
- Unit prices must be finite and non-negative. Dates are checked as calendar dates.
- Transaction totals are recalculated from quantity and unit price and checked when stored data is loaded.
- Manual searching supports transaction ID, product name and transaction amount.
- Manual sorting supports transaction ID, product and amount ordering. The implementation does not rely on qsort().
- The summary report includes transaction count, total revenue, average transaction value, highest and lowest transaction, total units and optional revenue for a selected product.

## 7.3 Persistence and testing

The default transaction database is data/runtime/transactions.db relative to the project directory. SALES_DB_PATH can select another path. Runtime reports are written under reports/generated/ with unique names. Saves use temporary files and atomic rename so an incomplete save does not overwrite the previous valid database. Tests cover CRUD, invalid values/dates, function-pointer dispatch, callback predicates/comparators, search/sort, repeated report naming, persistence and corrupt-file protection.


## 7.4 Build and run


```bash
make -C Project_4_Sales_Management clean all test./Project_4_Sales_Management/build/sales_manager
```


# 8. Project 5 - Multi-threaded Document Search and Analysis

Project 5 is a C11 command-line program that accepts a keyword and one or more text files. It starts one POSIX worker thread for each valid file input. Each worker processes its assigned document, counts lines and keyword occurrences, records the 1-based line numbers containing matches and writes a separate report. The main thread joins every worker that was successfully created before reading final worker results.


## 8.1 Input and search semantics


| RULE | IMPLEMENTATION |
| --- | --- |
| Command line | document_analyzer <keyword> <file1> [file2 ...] |
| Inputs | At least one file and a non-empty keyword are required. |
| Maximum inputs | Up to 256 files in one run. |
| Matching | Case-insensitive ASCII keyword matching. |
| Occurrence count | Non-overlapping matches. |
| Matching lines | A line is counted once even when it contains multiple occurrences. |
| Line numbers | 1-based line numbering. |
| Failures | Missing/unreadable files and report errors are recorded per task; successfully created workers are joined. |


## 8.2 Thread lifecycle and result ownership

The main function allocates arrays for pthread identifiers, DocumentResult records and flags indicating successful thread creation. It prepares each input path and keyword, derives a distinct report path and calls pthread_create(). It records which calls succeeded. A subsequent join loop calls pthread_join() only for successfully created workers. If a join itself fails, the program reports a fatal error and exits without inspecting or freeing result memory that may still be used by a live worker. After successful joins, the main thread prints a summary and frees per-result matching-line arrays and shared allocations.


## 8.3 Reports and error handling

Each worker writes a report under reports/generated/. The report includes worker number, input path, keyword, line count, occurrence count, matching-line count, matching line numbers, processing status and any error message. Output is written to a temporary sibling file and renamed only after the write completes. Input index is part of report naming to avoid collisions when two input files share a basename. Error paths include invalid arguments, excessive input count, long paths/keywords, memory allocation failure, thread creation/join failure, file read/open problems and report-write failures.


## 8.4 Build and run


```bash
make -C Project_5_Document_Analyzer clean all test./Project_5_Document_Analyzer/build/document_analyzer "IoT" \  Project_5_Document_Analyzer/input/sample/document1.txt \  Project_5_Document_Analyzer/input/sample/document2.txt \  Project_5_Document_Analyzer/input/sample/document3.txt
```


# 9. Automated verification and test coverage

The repository test strategy distinguishes static checks, strict builds, unit tests, integration tests, sanitizer checks and manual target-environment tests. Automated checks validate only the paths that they actually execute. They cannot prove all possible runtime behaviour or replace manual simulator operation and the assessed presentation.


## 9.1 Historical successful GitHub Actions run


| FIELD | RECORDED VALUE |
| --- | --- |
| Workflow | Build and test |
| Run number / ID | Run #8 / 52293339433 |
| Conclusion | success (completed) |
| Tested source commit | b3ec33e5c9fbfdacaa8a86ca74d079db497bf1c0 |
| Run date | 28 December 2026 |
| Run link | https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52293339433 |


[Open the recorded GitHub Actions run](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52293339433)

The run’s job records show successful completion for Windows PowerShell script validation, Arduino Uno compilation, Linux build-and-test (including AddressSanitizer and UndefinedBehaviorSanitizer checks), and the evidence/report-generation workflow. The evidence-generation job created CI-only terminal renders and a short preview at that time. Those visual assets were subsequently removed because they were not captured by the student and must not be submitted as personal evidence.

Historical automated run: Historically passed - The workflow conclusion was success for the tested source commit stated above.

Current report revision workflow: Needs review - A new workflow run on the exact revision containing this report has not been confirmed. This report does not claim otherwise.


## 9.2 Scope of automated checks


| CHECK AREA | WHAT THE REPOSITORY RECORDS |
| --- | --- |
| C compilation | Projects 3, 4 and 5 build under strict C11 warning flags; Project 5 is linked with pthread. |
| C unit/integration tests | Student/course data operations, validation, weighted analytics, sales function pointers and callbacks, document keyword matching and worker/report behaviour. |
| Bash integration | Project 2 menu, resource collection, thresholds, logs, report directories, process-safety guards and system-log handling. |
| Arduino checks | Sketch structure/static checks, Wokwi diagram validation, sketch synchronization and Arduino Uno compilation. |
| Sanitizers | C tests are run with AddressSanitizer and UndefinedBehaviorSanitizer in the historical workflow. |
| Windows helper validation | PowerShell launcher scripts are parser-validated on a Windows runner. |


## 9.3 Interpretation

A successful automated run is useful evidence that the checked code paths passed on the GitHub runner. It is not proof of live Wokwi input behaviour, acceptance of Wokwi in place of Tinkercad, operation on the student’s local Surface/WSL installation, correctness of every retained screenshot, or completion/accessibility of the individual presentation.


# 10. Practical evidence, limitations and outstanding work


## 10.1 Evidence cleanup and provenance

The central evidence folder previously contained terminal renders generated by GitHub Actions, an automatically produced Wokwi wiring illustration, title/closing cards and a short automated preview video. These items were not captured by the student. They were removed from the current main branch and are not included or relied upon by this report.

Timestamped files named like Windows "Capture d’écran ..." remain in the project-specific screenshot folders. A sample of them was inspected. The sampled images show a WSL terminal prompt and commands/output from the project folders, consistent with captures from the student’s development environment. The report does not certify every retained image; the student must open each file, confirm it is their own unaltered capture and verify that it demonstrates the stated feature before submission.


## 10.2 Evidence status by project


| PROJECT | CURRENTLY SUPPORTED | STILL REQUIRED |
| --- | --- | --- |
| 1 - Occupancy | Source, Wokwi project files, static diagram checks and Arduino Uno compile are documented. | Resolve Wokwi/Tinkercad requirement; run the live accepted simulator; record every boundary result and capture the LCD/LED/Serial behaviour. |
| 2 - Linux monitor | Source, tests and sampled WSL screenshots are present in repository. | Review all retained screenshots; rerun locally if needed and capture any missing menu/metrics/process/report/log cases. |
| 3 - Student records | Source, tests and sampled WSL screenshots are present in repository. | Review all retained screenshots and ensure the student’s own run shows CRUD, validation, search/sort, analytics and persistence. |
| 4 - Sales | Source, tests and sampled WSL screenshots are present in repository. | Review all retained screenshots and ensure the student’s own run shows function-pointer dispatch, callbacks, CRUD and report generation. |
| 5 - Analyzer | Source, tests and sampled WSL screenshots are present in repository. | Review all retained screenshots and ensure the student’s own run shows multiple workers, joins, results, error handling and reports. |


## 10.3 Individual demonstration video

The following Google Drive URL was supplied for the individual demonstration:


[https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)

The assignment documentation describes a 10-15-minute individual presentation. This report records the supplied URL only. It does not claim that the lecturer can access the file or that the recording has the required duration/content; these must be checked directly before submission.


## 10.4 Outstanding checklist

- Confirm with the lecturer whether Wokwi is accepted for Project 1. If not, build and test the corresponding circuit in Tinkercad.
- Run Project 1 live boundary tests: initial state, accepted entry/exit, full capacity, rejected entry, return to zero and rejected exit. Save only genuine captures and update manual_test_results.md with observed results.
- Open every retained screenshot in the project-specific screenshot folders. Remove anything that is not a genuine student capture, is misleading, or does not show what its filename suggests.
- Complete any missing personal screenshots for Projects 2-5 from the student’s own Surface/Ubuntu-WSL runs.
- Open the Google Drive presentation link from an account/session that represents lecturer access; verify sharing permission, actual duration and contents.
- Inspect the GitHub Actions result for the latest source revision before final submission. Do not treat the historical run in Section 9 as a run on the current report revision.
- Read the complete report and ensure the student can personally explain the implementation and answer questions about the code.

# 11. Build and execution reference

Run the following commands from the repository root in Ubuntu/WSL. They are execution instructions taken from the current project documentation, not a claim that the commands were run as part of report preparation.


## 11.1 Build and run the complete local check suite


```bash
make allmake testmake checkmake clean
```


## 11.2 Launch Project 2


```bash
bash Project_2_Linux_Monitoring/tests/run_tests.shbash Project_2_Linux_Monitoring/scripts/system_monitor.sh
```


## 11.3 Build, test and run Project 3


```bash
make -C Project_3_Student_Records clean all test./Project_3_Student_Records/build/student_records
```


## 11.4 Build, test and run Project 4


```bash
make -C Project_4_Sales_Management clean all test./Project_4_Sales_Management/build/sales_manager
```


## 11.5 Build, test and run Project 5


```bash
make -C Project_5_Document_Analyzer clean all test./Project_5_Document_Analyzer/build/document_analyzer "IoT" \  Project_5_Document_Analyzer/input/sample/document1.txt \  Project_5_Document_Analyzer/input/sample/document2.txt \  Project_5_Document_Analyzer/input/sample/document3.txt
```


## 11.6 Project 1 source and diagram checks


```bash
bash Project_1_Arduino_Occupancy/tests/verify_sketch.shpython3 Project_1_Arduino_Occupancy/tests/validate_wokwi_diagram.pybash Project_1_Arduino_Occupancy/tests/verify_wokwi_sync.sh
```

These Project 1 commands validate repository source and diagram consistency. They do not operate the browser simulator or demonstrate the LCD, buttons and LEDs in a live session.


# 12. Conclusion

The repository brings together five practical implementations covering embedded event handling, Linux resource monitoring, dynamic record management, callback/function-pointer programming and multi-threaded file analysis. The technical design uses validation, explicit memory ownership, manual algorithms, controlled persistence and tests that target both normal and error paths.

The historical GitHub Actions run provides a recorded successful automated baseline for the stated source commit. Subsequent evidence cleanup removed CI-generated visual assets that could have been mistaken for student-captured practical evidence. The current report therefore distinguishes the automated verification record from personal screenshots and the individual presentation rather than using generated images as proof.

The submission is not yet complete from an evidence perspective. The Tinkercad/Wokwi discrepancy remains unresolved, Project 1 live testing remains pending, retained screenshots require final student review, and the Google Drive presentation link requires access, duration and content verification. These are stated as outstanding rather than reported as completed.


# Appendix A - Repository map


| PATH | DESCRIPTION |
| --- | --- |
| README.md | Repository overview, quick start, project map, report/video links and submission notes. |
| Project_1_Arduino_Occupancy/src/occupancy_monitor.ino | Primary occupancy-monitor sketch. |
| Project_1_Arduino_Occupancy/wokwi/ | Wokwi sketch and circuit diagram. |
| Project_2_Linux_Monitoring/scripts/system_monitor.sh | Interactive Bash menu entry point. |
| Project_2_Linux_Monitoring/lib/ | Reusable monitoring, process, logging, validation and report functions. |
| Project_3_Student_Records/src/ and include/ | Student/course records implementation and interfaces. |
| Project_4_Sales_Management/src/ and include/ | Sales transaction implementation and interfaces. |
| Project_5_Document_Analyzer/src/ and include/ | Document search, thread worker, path and report modules. |
| docs/requirements_traceability.md | Maps stated assignment outcomes to implementation and verification. |
| docs/testing_strategy.md | Describes static, build, unit, integration, sanitizer and manual test layers. |
| docs/test_results.md | Historical automated run record and remaining evidence work. |
| docs/evidence_index.md | Defines genuine personal evidence requirements and evidence provenance. |
| docs/final_submission/submission_checklist.md | Final review checklist. |


# Appendix B - Presentation reference

The repository’s demonstration script allocates approximately two minutes each to the technical projects, followed by a testing/reliability explanation and a short reflection/questions section. The presentation should use the student’s actual desktop and the live applications, with fictional sample data.


| TIME | DEMONSTRATION SECTION |
| --- | --- |
| 0:00-1:00 | Introduction and repository layout. |
| 1:00-3:00 | Project 1: circuit, live occupancy changes and boundary cases. |
| 3:00-5:00 | Project 2: Linux metrics, safe process example and logs. |
| 5:00-7:00 | Project 3: student/course records, analytics and persistence. |
| 7:00-9:00 | Project 4: transaction processing, function pointers and callbacks. |
| 9:00-11:00 | Project 5: worker threads, joins and per-file reports. |
| 11:00-13:00 | Testing strategy and what automation does/does not prove. |
| 13:00-15:00 | Reflection and questions. |

The supplied Drive URL is repeated here for convenience:


[Open individual demonstration video](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)


# Repository references


[R1] Repository README - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/README.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/README.md)


[R2] Project overview - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/project_overview.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/project_overview.md)


[R3] Requirements traceability - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/requirements_traceability.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/requirements_traceability.md)


[R4] Testing strategy - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/testing_strategy.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/testing_strategy.md)


[R5] Test results record - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/test_results.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/test_results.md)


[R6] Evidence index - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/evidence_index.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/docs/evidence_index.md)


[R7] Project 1 README - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_1_Arduino_Occupancy/README.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_1_Arduino_Occupancy/README.md)


[R8] Project 2 README - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_2_Linux_Monitoring/README.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_2_Linux_Monitoring/README.md)


[R9] Project 3 README - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_3_Student_Records/README.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_3_Student_Records/README.md)


[R10] Project 4 README - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_4_Sales_Management/README.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_4_Sales_Management/README.md)


[R11] Project 5 README - [https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_5_Document_Analyzer/README.md](https://github.com/BYUSAA/5_Programming_C_Summative-/blob/main/Project_5_Document_Analyzer/README.md)


[R12] Historical GitHub Actions run #52293339433 - [https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52293339433](https://github.com/BYUSAA/5_Programming_C_Summative-/actions/runs/52293339433)


[R13] Wokwi circuit link supplied in repository - [https://wokwi.com/projects/484587573021609985](https://wokwi.com/projects/484587573021609985)

All technical descriptions in this report are drawn from the repository files listed above. No external technical claims or fabricated personal test results have been added.
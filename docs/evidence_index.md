# Evidence index

Evidence is separated by provenance. CI-generated terminal images are reproducible captures of actual program output in GitHub Actions. They are not screenshots of the student's desktop. The Project 1 wiring graphic is generated from `diagram.json`, not from a simulator. Only add genuine Tinkercad screenshots after operating the simulator; do not describe a wiring reference or CI render as Tinkercad evidence.

## Project 1 - Arduino occupancy circuit

Save genuine Tinkercad screenshots in `evidence/screenshots/` (or `Project_1_Arduino_Occupancy/screenshots/`) after running the actual circuit. The generated `project1_wokwi_wiring_reference.png` is only a wiring reference; Wokwi is supplemental, and the rubric explicitly says Tinkercad.

| Filename | Required proof | Status |
|---|---|---|
| `01_complete_circuit.png` | Whole Arduino/breadboard/LCD/buttons/LED wiring | Capture in Tinkercad |
| `02_initial_occupancy.png` | LCD at 0/10; green on, red off | Capture in Tinkercad |
| `03_person_entering.png` | Entry button press and updated 1/10 count | Capture in Tinkercad |
| `04_person_leaving.png` | Exit press and decremented count | Capture in Tinkercad |
| `05_available_capacity.png` | Available-capacity LCD and green LED state | Capture in Tinkercad |
| `06_maximum_capacity.png` | 10/10; red on, green off | Capture in Tinkercad |
| `07_rejected_entry.png` | Rejected entry at full capacity and Serial message | Capture in Tinkercad |
| `08_zero_occupancy.png` | 0/10 after exits; green on, red off | Capture in Tinkercad |
| `09_rejected_exit.png` | Rejected exit at zero and Serial message | Capture in Tinkercad |
| `10_serial_monitor.png` | Accepted/rejected events and occupancy statistics | Capture in Tinkercad |

## Project 2 - Linux System Health Manager

Use the CI-generated `project2_*.png` captures as reproducible program-output evidence, then add your own Ubuntu/WSL screenshots to `evidence/screenshots/` for the personal environment demonstration.

| Filename | Required proof | Status |
|---|---|---|
| `01_main_menu.png` | Main interactive menu | Capture in Ubuntu/WSL |
| `02_system_information.png` | Hostname, OS, kernel, time and uptime | Capture in Ubuntu/WSL |
| `03_cpu_monitoring.png` | CPU usage, top CPU processes and threshold | Capture in Ubuntu/WSL |
| `04_memory_monitoring.png` | Total/used/available memory and percentage | Capture in Ubuntu/WSL |
| `05_disk_monitoring.png` | Mounted filesystem space and threshold | Capture in Ubuntu/WSL |
| `06_process_listing.png` | Running process table | Capture in Ubuntu/WSL |
| `07_process_search.png` | Search by process name or PID | Capture in Ubuntu/WSL |
| `08_process_management.png` | Safe termination of a disposable user-owned test process | Capture in Ubuntu/WSL |
| `09_generated_report.png` | Timestamped generated health report | Capture in Ubuntu/WSL |
| `10_activity_log.png` | Timestamped activity history | Capture in Ubuntu/WSL |
| `11_invalid_input.png` | Invalid menu input handled correctly | Capture in Ubuntu/WSL |

The automated Linux tests already cover shell syntax, thresholds, activity logging, protected-PID logic, CPU/memory/disk sampling, report generation, menu startup and safe process handling. The student's screenshots remain to be collected.

## Projects 3-5

| Project | Evidence to capture | Status |
|---|---|---|
| 3. Student Records | Student CRUD, course/mark updates, search, sorting, academic report, save/load and invalid data | Capture from student's terminal |
| 4. Sales Management | Transaction CRUD, function-pointer selection/execution, callback filtering/counting, search, sorting, report and persistence | Capture from student's terminal |
| 5. Document Analyzer | Multiple worker threads, status summary, case-insensitive keyword results and individual generated reports | Capture from student's terminal |

## Presentation

| Evidence | Status |
|---|---|
| 10-15-minute individual live demonstration or recording showing the five projects and explaining implementation decisions | Student to perform/record |

See [Manual Run and Evidence Guide](manual_run_and_evidence_guide.md) for exact steps and screenshot filenames.


## CI-generated evidence

The GitHub Actions workflow produces images under `evidence/screenshots/` by rendering actual program output from successful CI executions. It also creates `evidence/demo video/automated_demo_preview.mp4`, a short silent project walkthrough. These generated files support the demonstration but do not meet the separate requirement for the student's narrated 10–15-minute live demonstration/recording. Your genuine Tinkercad circuit screenshots remain outstanding until the circuit is run in Tinkercad.


## CI-generated images now committed

The following reproducible program-output images are in `evidence/screenshots/`:

| File | Provenance |
|---|---|
| `project1_wokwi_wiring_reference.png` | Rendered wiring reference from Wokwi `diagram.json`; not a simulator capture |
| `project2_main_menu.png` | Actual Bash menu output in CI |
| `project2_system_information.png` | Actual system info output in CI |
| `project2_cpu_monitoring.png` | Actual CPU sampling output in CI |
| `project2_memory_monitoring.png` | Actual memory sampling output in CI |
| `project2_disk_monitoring.png` | Actual filesystem output in CI |
| `project2_process_search.png` | Actual process list/search output in CI |
| `project2_safe_process_termination.png` | Actual termination of a disposable CI `sleep` process |
| `project2_system_log_inspection.png` | Actual system-log viewer reading a controlled sample log |
| `project2_user_selected_health_report.png` | Actual report generation to a selected output folder |
| `project2_activity_log.png` | Actual activity history output in CI |
| `project3_student_records_workflow.png` | Actual C executable output using fictional test students |
| `project4_sales_function_pointers_callbacks.png` | Actual C executable output using fictional sample transactions |
| `project5_multithreaded_document_analysis.png` | Actual concurrent document analyzer output |
| `project5_generated_per_file_reports.png` | Actual reports generated by document worker threads |

Add your own genuine Tinkercad and Ubuntu/WSL screenshots to the same central folder. Keep their origin clear in their filenames and descriptions.

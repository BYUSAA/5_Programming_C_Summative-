# Evidence index

Only add evidence captured from the actual Tinkercad simulator or program execution. The checked-in sample reports and automated test outputs are useful test fixtures, not substitutes for the student's own screenshots.

## Project 1 - Arduino occupancy circuit

Save genuine Tinkercad screenshots in `Project_1_Arduino_Occupancy/screenshots/`.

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

Save genuine Ubuntu/WSL screenshots in `Project_2_Linux_Monitoring/screenshots/`.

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

# Evidence index

This index separates automated program-output renders from evidence the student must capture personally.

## A. CI-generated Windows 11 / Windows Terminal-style captures

These images are rendered from actual program output captured by pseudo-terminal executions on GitHub Actions, then placed inside a Windows 11/Windows Terminal-style frame. They are **not screenshots of the student's Surface**.

| File | What the CI run exercised |
|---|---|
| `00_preview_title_card.png` | Intro card for the silent preview |
| `project1_wokwi_wiring_reference.png` | Generated Arduino wiring concept from Wokwi diagram JSON; not a Wokwi capture |
| `project2_main_menu.png` | Bash manager menu and exit |
| `project2_system_information.png` | System identity and uptime query |
| `project2_cpu_monitoring.png` | Live CPU sample and top-process output on CI runner |
| `project2_memory_monitoring.png` | Memory sample on CI runner |
| `project2_disk_monitoring.png` | Filesystem utilization on CI runner |
| `project2_process_search.png` | Actual process listing/search |
| `project2_safe_process_termination.png` | Confirmed SIGTERM against a disposable CI `sleep` process |
| `project2_system_log_inspection.png` | Log viewer using a controlled readable test log |
| `project2_user_selected_health_report.png` | Actual generated report read back from the selected directory, showing SYSTEM, CPU, MEMORY and DISK sections |
| `project2_activity_log.png` | Timestamped activity log |
| `project3_student_records_workflow.png` | Student CRUD, course, search/sort and academic workflow using fictional records |
| `project3_academic_report.png` | Actual generated academic report file |
| `project4_sales_function_pointers_callbacks.png` | Function-pointer operation and predicate/callback workflow |
| `project4_generated_sales_report.png` | Actual generated timestamped sales report |
| `project5_multithreaded_document_analysis.png` | Three worker threads processing three sample documents, with lifecycle/join output |
| `project5_generated_per_file_reports.png` | Summary extracted from the three actual reports written by worker threads |
| `99_preview_closing_card.png` | Closing card for the silent preview |

Every terminal frame includes a visible `CI RENDER - NOT A PERSONAL WINDOWS SCREENSHOT` marker. The Project 1 image includes a visible mockup disclaimer. The Project 2 CPU panel shows the measured percentage and top processes; memory shows totals/used/available; disk shows mounted filesystems; process termination shows confirmed SIGTERM to a disposable CI `sleep` process.

## B. Personal Windows Surface / Ubuntu WSL screenshots - still required

Capture using **Win + Shift + S** while the actual programs are running on your Surface. Save the real captures into `evidence/screenshots/`.

Suggested filenames:
- `surface_windows_terminal_full_ci_check.png`
- `surface_windows_terminal_project2_cpu_memory_disk.png`
- `surface_windows_terminal_project2_safe_process_termination.png`
- `surface_windows_terminal_project3_student_crud_report.png`
- `surface_windows_terminal_project4_function_pointer_callback.png`
- `surface_windows_terminal_project5_thread_summary_reports.png`

Keep the Windows Terminal title and actual output visible. Do not rename a CI-rendered file to imply it came from your Surface.

## C. Wokwi live simulation screenshots — still required

The primary Project 1 simulator is the supplied Wokwi project. Open the actual circuit, start simulation, and capture:
- `student_wokwi_complete_circuit.png` - complete Uno/breadboard/LCD/buttons/LED wiring.
- `student_wokwi_initial_0_of_10.png` - initial LCD and green/red LED state.
- `student_wokwi_person_entering.png` - entry increments occupancy.
- `student_wokwi_person_leaving.png` - exit decrements occupancy.
- `student_wokwi_full_capacity_10_of_10.png` - full state and red LED.
- `student_wokwi_rejected_entry.png` - rejected entry plus Serial message.
- `student_wokwi_zero_occupancy.png` - zero state and green LED.
- `student_wokwi_rejected_exit.png` - rejected exit plus Serial message.
- `student_wokwi_serial_monitor.png` - accepted/rejected counters and current capacity.

Save these only after running the live Wokwi simulation at https://wokwi.com/projects/484587573021609985. The Wokwi JSON and generated Project 1 image are design references, not Wokwi evidence.

## D. Individual presentation - still required

The CI-generated MP4 is an approximately 50-second silent preview with title, project and closing cards. It does not meet the 10-15-minute Presentation-Recording criterion.

Record the student's own narrated walkthrough using the actual Surface and save it as:

`evidence/demo video/Byusa_M_Martin_De_Poles_Presentation.mp4`

Follow `docs/presentation/demonstration_script.md`, `docs/presentation/demonstration_checklist.md` and `docs/presentation/technical_questions.md`.

# Evidence index

This index distinguishes timestamped screenshot captures, CI-generated output renders, simulator evidence and the individual presentation recording. Review the content of each image/video before claiming it proves a particular requirement.

## 1. Timestamped screenshot locations

| Project | Location |
|---|---|
| 1 — Smart Occupancy | `Project_1_Arduino_Occupancy/screenshots/` |
| 2 — Linux System Health | `Project_2_Linux_Monitoring/screenshots/` |
| 3 — Student Records | `Project_3_Student_Records/screenshots/` |
| 4 — Sales Management | `Project_4_Sales_Management/screenshots/` |
| 5 — Document Analyzer | `Project_5_Document_Analyzer/screenshots/` |
| Shared captures | `evidence/screenshots/` |

These locations contain timestamped PNG files. Open each one to confirm what it shows before citing it in the technical report. Do not infer a test result from the filename alone.

## 2. CI-generated output renders

GitHub Actions generates the following named assets under `evidence/screenshots/`:

| File/group | What it represents |
|---|---|
| `00_preview_title_card.png`, `99_preview_closing_card.png` | Title and closing cards for the automated preview |
| `project1_wokwi_wiring_reference.png` | Generated wiring illustration from the Wokwi diagram; not a live simulator capture |
| `project2_main_menu.png`, `project2_system_information.png`, `project2_cpu_monitoring.png`, `project2_memory_monitoring.png`, `project2_disk_monitoring.png`, `project2_process_search.png`, `project2_safe_process_termination.png`, `project2_system_log_inspection.png`, `project2_user_selected_health_report.png`, `project2_activity_log.png` | Terminal/output captures generated from Project 2 runs on a GitHub runner |
| `project3_student_records_workflow.png`, `project3_academic_report.png` | Project 3 program-output renders |
| `project4_sales_function_pointers_callbacks.png`, `project4_generated_sales_report.png` | Project 4 function-pointer/callback and report-output renders |
| `project5_multithreaded_document_analysis.png`, `project5_generated_per_file_reports.png` | Project 5 worker and per-file report-output renders |

These assets are reproducible automated evidence from a GitHub-hosted runner. They are not screenshots from the student's Windows Surface or personal WSL desktop. The Project 1 wiring image is not proof that the live circuit was operated.

## 3. Project 1 simulator

The current repository circuit is [hosted on Wokwi](https://wokwi.com/projects/484587573021609985). The assignment brief specifies **Tinkercad**. Do not describe the Wokwi project or its CI wiring render as Tinkercad evidence. Confirm with the lecturer whether Wokwi is accepted or reproduce the project in Tinkercad if that is mandatory.

Capture the actual simulator's initial state, accepted entry/exit, full capacity, rejected entry, zero occupancy, rejected exit and Serial Monitor after running those cases. Record observations in `Project_1_Arduino_Occupancy/tests/manual_test_results.md`; do not change PENDING to PASS without testing.

## 4. Automated preview and individual presentation

The automated file `evidence/demo video/automated_demo_preview.mp4` is a short, silent CI-generated preview. It is not the required 10–15-minute individual presentation.

The student-provided presentation is hosted on Google Drive:

[Open the demonstration video](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)

Verify the link works for the lecturer and confirm the actual recording duration/content before submission. The video is not stored as an MP4 in this repository.

## 5. Current automated verification

Check the latest workflow result at:

https://github.com/BYUSAA/5_Programming_C_Summative-/actions

See `docs/test_results.md` for the verified run ID, source commit and checks. A passing CI run does not establish that the student operated the live simulator or completed the individual presentation.

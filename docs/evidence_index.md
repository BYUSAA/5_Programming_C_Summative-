# Evidence index

This index defines what may be submitted as practical evidence. Only screenshots and recordings personally captured by the student from the actual simulator or local execution environment should be presented as the student's practical evidence.

## 1. Evidence that must be captured by the student

| Project | Genuine evidence to capture |
|---|---|
| 1 — Smart Occupancy | Screenshots from the live accepted simulator showing the circuit, initial state, entry/exit behavior, full capacity, rejected entry, empty state, rejected exit and Serial Monitor. |
| 2 — Linux System Health | Screenshots from the student's own Ubuntu/WSL terminal showing the real menu, system information, CPU, memory, disk, process search/safe test-process termination, generated report and activity history. |
| 3 — Student Records | Screenshots from the student's own run showing student/course CRUD, validation, search, sorting, analytics and save/reload. |
| 4 — Sales Management | Screenshots from the student's own run showing transaction CRUD, function-pointer dispatch, callback filtering, searching/sorting and report generation. |
| 5 — Document Analyzer | Screenshots from the student's own run showing the command, multiple worker threads, search results, joins and per-file reports. |

Store genuine captures in the relevant project's `screenshots/` folder. The shared `evidence/screenshots/` folder may be used for captures that support more than one project. Use Windows Snipping Tool or another genuine screen-capture method; do not create screenshots by rendering expected output or reconstructing a terminal window.

## 2. Removed generated material

Earlier repository revisions contained GitHub Actions-generated terminal render images, a generated Wokwi wiring illustration, title/closing graphics and a short automated preview video. Those files were produced by automation, not personally captured by the student. They have been removed from the repository and must not be represented as the student's screenshots, simulator evidence or individual presentation.

A CI pass, generated report image, mock terminal render or circuit illustration is not a substitute for operating the application and capturing the result personally.

The timestamped Windows “Capture d’écran ...” screenshots in the project-specific folders were left in place. Sampled files show terminal sessions using the `BYUSAA@LAPTOP-22T3EU75` WSL prompt and project command output. They appear consistent with captures from the student's environment, but the student should confirm ownership and review every image before submission.

## 3. Project 1 simulator requirement

The current circuit is hosted on [Wokwi](https://wokwi.com/projects/484587573021609985). The assignment brief specifies **Tinkercad**. These are different services. Confirm with the lecturer whether Wokwi is accepted, or recreate and test the project in Tinkercad if that is mandatory.

The live simulator tests remain pending until the student operates the accepted simulator and records the observed results in `Project_1_Arduino_Occupancy/tests/manual_test_results.md`. Do not mark any case PASS based only on source compilation, diagram validation or CI.

## 4. Individual demonstration video

The student-provided presentation link is:

[Open the demonstration video on Google Drive](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)

This is the supplied link; its access permissions, duration and contents have not been independently verified. Confirm that the lecturer can open it and that it contains the required 10–15-minute individual presentation.

## 5. Automated verification versus personal evidence

The historical automated verification record is documented in [`docs/test_results.md`](test_results.md). Automated tests can verify the code paths they execute on GitHub-hosted runners. They do not prove that the student personally operated the simulator, used Ubuntu/WSL on their Surface, captured screenshots or completed the individual presentation.

Before submission, open every personal screenshot and verify that it visibly shows the stated action and result. Record only observed outcomes.
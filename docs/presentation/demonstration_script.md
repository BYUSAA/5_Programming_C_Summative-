# Individual presentation script (10-15 minutes)

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785

Use your actual Windows 11 Surface screen. Keep Windows Terminal and the browser ready. Review [technical questions and preparation answers](technical_questions.md) before the demonstration. The 10-15-minute limit includes explaining the design and showing the applications; do not spend the whole time scrolling source code.

## 0:00-1:00 - Introduction and repository

"Hello. My name is Byusa M Martin De Poles, student ID 811201785. This is my Programming C Summative. It contains five independent projects. I have organized the source, tests, sample data, documentation and evidence separately so that each project can be built and demonstrated."

Show the GitHub root README and five project folders.

## 1:00-3:00 - Project 1: Smart Occupancy

Open the actual Wokwi project at https://wokwi.com/projects/484587573021609985. Identify the Arduino Uno, LCD, ENTRY/EXIT buttons and green/red LEDs. Start the simulation and Serial Monitor at 9600 baud. Show the initial 0/10 state, one entry, one exit, full capacity and rejected entry, then zero occupancy and rejected exit.

Explain the occupancy structure, pointer/dynamic allocation, active-low inputs, `millis()` debounce and the invariant 0 <= occupancy <= 10.

## 3:00-5:00 - Project 2: Linux System Monitor

Run the Bash application in Ubuntu WSL. Show system information, CPU, memory, disk, process search and report generation. Use a disposable `sleep` process for the confirmed termination example. Explain the reason for rejecting root-mode termination and protected PIDs. Show the activity log.

## 5:00-7:00 - Project 3: Student Records

Register a fictional student, add a course, update marks, search and sort. Display the academic report and show save/reload. Explain structures, nested arrays, pointer ownership, `realloc()` growth/shrink and weighted average.

## 7:00-9:00 - Project 4: Sales Management

Create sample transactions. Select a revenue calculation through the function-pointer menu. Run a predicate callback to filter by amount/product and show sorting through a comparator callback. Generate a report and explain transaction validation.

## 9:00-11:00 - Project 5: Document Analyzer

Run the analyzer against at least three documents. Show the worker number for each input, processing/completion messages, joined status and final summary. Open an individual report and point to its matching line numbers. Explain why each thread has its own result and report.

## 11:00-13:00 - Testing and reliability

Show the latest successful GitHub Actions run. Explain the strict C flags, integration tests, sanitizer checks, Arduino Uno compilation and Windows PowerShell syntax validation. Clarify that automated tests complement, rather than replace, manual Wokwi and live tests.

## 13:00-15:00 - Reflection and questions

Summarize the most important programming concepts learned. Be prepared to explain why the project uses manual search/sort, how allocation failure is handled, how file persistence avoids overwriting a valid database, and why thread results are read only after join.

## Presentation reminders

- Only show test results you have actually run.
- Use fictional student/transaction data.
- Keep the Wokwi simulation running and the circuit clearly visible.
- Do not use the silent automated preview as the assessed presentation.
- Answer questions in your own words; the lecturer is evaluating your understanding. Use the technical questions guide as revision, not as a script to memorize.

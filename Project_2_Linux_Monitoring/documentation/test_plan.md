# Project 2 test plan

## Automated checks

Run:

```bash
bash tests/run_tests.sh
```

The test suite verifies shell syntax, threshold validation, activity logging, confirmed log clearing, protected-PID checks, system information, live CPU/memory/disk sampling, system-log inspection from a controlled readable file, health report generation in a user-selected directory, process safety and menu startup/exit.

## Manual demonstration cases

| ID | Menu operation | Demonstration |
|---|---|---|
| LNX-01 | Start | Show the full menu and application title |
| LNX-02 | 1 | Show hostname, OS, kernel, date/time and uptime |
| LNX-03 | 2 | Show CPU utilization, high-CPU process list and threshold |
| LNX-04 | 3 | Show total, used and available memory, percentage and threshold |
| LNX-05 | 4 | Show mounted filesystem capacity and threshold |
| LNX-06 | 5 | List processes, then search by name and PID |
| LNX-07 | 6 | Refuse a protected PID and safely terminate a disposable user process |
| LNX-08 | 7 | Choose a report folder and open the generated report |
| LNX-09 | 8 | Show timestamped activity log |
| LNX-10 | 9 | Decline clearing, then confirm clearing with YES |
| LNX-11 | 10 | Inspect journal or an approved readable log file |
| LNX-12 | Invalid input | Enter letters and out-of-range values; show validation |

## Evidence policy

CI output proves test-runner behavior only. Capture screenshots from your own Windows Terminal/Ubuntu WSL run for the personal demonstration. Do not run the monitor as root for the process-management case.

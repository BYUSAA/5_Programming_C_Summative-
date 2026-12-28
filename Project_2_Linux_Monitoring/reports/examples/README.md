# Project 2 — example system health reports

`system_health_report_sample.txt` is a sanitized example of the report structure. It illustrates the system, CPU, memory and disk sections and uses redacted host/process identifiers. The metrics shown are sample-environment values, not a promise of the values on another machine.

Run `scripts/system_monitor.sh` and select menu option 7 to generate a fresh report. The application prompts for a destination directory and writes a uniquely named, timestamped report. The default destination is `reports/generated/`; `MONITOR_REPORT_DIR` can override it.

Do not commit unreviewed live reports because they can contain a real hostname, usernames, process names, filesystem mount paths or other local-system details.

# Project 2 — activity-log example

`activity_log_sample.txt` is a small illustrative, sanitized log excerpt. It shows the timestamped event format used by the activity logger.

The live activity log is written to `logs/runtime/activity.log` by default. Override it with `MONITOR_LOG_FILE` or `LOG_FILE` when testing. Runtime logs may expose host, path or process details, so review and redact them before sharing; generated runtime logs should not be committed as if they were generic sample data.

To create log events, run `scripts/system_monitor.sh` and perform monitoring, report generation or process-management operations. Option 8 displays the activity history and option 9 clears it only after the exact confirmation `YES`.

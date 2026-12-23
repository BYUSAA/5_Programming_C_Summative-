# Activity logging and health reports

## Activity log

`activity_logger.sh` records local-time timestamps with numeric UTC offset. Events include application start/exit, invalid menu entries, monitoring results, threshold warnings, process searches/termination outcomes, report generation and log clearing.

Default file:

`logs/runtime/activity.log`

Menu option 8 displays the log if it exists. Menu option 9 asks for the exact word `YES` before truncating the file. The clear operation itself is then written as a new audit event.

## Health report

Menu option 7 asks for a destination directory. If the user presses Enter, the configured default directory is used; otherwise the chosen directory is created and checked for writability.

The report contains:
- Generation date/time and timezone offset.
- Hostname, kernel and uptime.
- CPU utilization snapshot and top CPU processes.
- Memory summary.
- Mounted filesystem table.

Reports use the filename pattern:

`system_health_YYYYMMDD_HHMMSS.txt`

## Runtime vs sample files

- `reports/examples/` contains committed illustrative sample output.
- `reports/generated/` contains reports created on the local machine.
- `logs/examples/` contains sample log records.
- `logs/runtime/` contains the live activity log.

Runtime files should not be committed with personal host information. Only sanitized sample content belongs in Git.

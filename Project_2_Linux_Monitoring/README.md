# Project 2 — Linux System Health and Resource Monitoring Manager

## Run

```bash
chmod +x scripts/system_monitor.sh
./scripts/system_monitor.sh
```

The program is designed for Linux/Ubuntu/WSL. It uses common commands and `/proc` where available. Set `MONITOR_CONFIG`, `MONITOR_LOG_FILE` or `MONITOR_REPORT_DIR` to override local paths. Copy `config/monitor.conf.example` to `config/monitor.conf` to set thresholds.

## Features

- Hostname, OS release, kernel, architecture, current date/time and uptime.
- CPU utilization snapshot and top CPU-consuming processes.
- Total, used and available memory plus utilization percentage.
- Mounted filesystem capacity and configurable disk warning threshold.
- Process listing and name/PID search.
- Conservative process termination: numeric PID validation, protected PID checks, current-user ownership check and explicit `YES` confirmation; sends SIGTERM, never SIGKILL.
- Timestamped system health reports and activity audit log.
- Input validation and graceful handling of missing utilities/files.

## Modules

The menu controller is `scripts/system_monitor.sh`; reusable operations live in `lib/`. Every library is sourced by the controller. Do not source untrusted config files: `monitor.conf` is executable shell input and should only be created/edited by the local user.

## Test

```bash
bash tests/run_tests.sh
```

The test suite checks shell syntax, thresholds, activity logging and log clearing, protected PID logic, live system/CPU/memory/disk sampling, report generation, the interactive menu and graceful exit. It never kills a real process. Run `shellcheck` when available.

## Safety notes

The process manager intentionally refuses PID 1, PID 0, the running application shell and its parent shell. It only allows signaling processes owned by the current user, then requires confirmation. This reduces risk but is not a substitute for careful review of the target process.

## Evidence

Capture real screenshots for all required monitoring operations and store them in `screenshots/`. Example report/log output belongs in `reports/examples/` and `logs/examples/`; these are sanitized development-run samples. Local runtime output is ignored by Git.

# Project 2 — Linux System Health and Resource Monitoring Manager

**Language:** Bash  
**Target:** Ubuntu Linux (Ubuntu on WSL 2 is supported)  
**Interactive entry point:** `scripts/system_monitor.sh`

## Purpose

This application provides an interactive terminal menu for checking system identity, CPU utilization, memory use, mounted filesystem capacity, running processes and system logs. It can create a timestamped health report in a directory selected by the user and maintain an activity log.

The main controller sources reusable functions from `lib/`. Linux metrics are collected from standard utilities and `/proc`; no monitoring daemon is required.

## Install and run

On Ubuntu:

```bash
sudo apt update
sudo apt install -y bash coreutils procps util-linux
```

From the repository root:

```bash
bash Project_2_Linux_Monitoring/tests/run_tests.sh
bash Project_2_Linux_Monitoring/scripts/system_monitor.sh
```

Or from this project folder:

```bash
cd Project_2_Linux_Monitoring
chmod +x scripts/system_monitor.sh
./scripts/system_monitor.sh
```

Run as a normal user, not with `sudo`. The process-termination function refuses to operate when the monitor is running as root.

## Menu

| Option | Operation | Implementation |
|---:|---|---|
| 1 | Display hostname, OS, kernel, architecture, date/time and uptime | `lib/system_info.sh` |
| 2 | Sample CPU utilization, show top CPU processes and check threshold | `lib/cpu_monitor.sh` |
| 3 | Show total/used/available memory and check threshold | `lib/memory_monitor.sh` |
| 4 | List mounted filesystems and check disk threshold | `lib/disk_monitor.sh` |
| 5 | List and search running processes by name or PID | `lib/process_manager.sh` |
| 6 | Confirmed safe process termination | `lib/process_manager.sh` |
| 7 | Generate a health report in a chosen directory | `lib/report_generator.sh` |
| 8 | View activity history | `lib/activity_logger.sh` |
| 9 | Clear activity log after typing `YES` | `lib/activity_logger.sh` |
| 10 | Inspect journal or a readable log file | `lib/system_log_viewer.sh` |
| 0 | Exit | Main controller |

## Thresholds, configuration and outputs

Default thresholds are CPU 80%, memory 80% and disk 85%. Copy `config/monitor.conf.example` to `config/monitor.conf` to set local defaults. The configuration file is sourced as Bash code; only use a file that you trust.

Supported environment variables:
- `MONITOR_CONFIG` — trusted configuration path.
- `MONITOR_LOG_FILE` (or `LOG_FILE`) — activity log path.
- `MONITOR_REPORT_DIR` — default report directory.
- `SYSTEM_LOG_FILE` — optional readable log path for system-log inspection.
- `SYSTEM_LOG_LINES` — number of log lines to show (1–500).

Default locations are `logs/runtime/activity.log` and `reports/generated/`. The live report includes timestamp, host/kernel/uptime, a CPU sample and process list, memory information, and mounted filesystem information.

## Process safety

The process manager validates numeric PIDs, protects PID 0 and PID 1 and the monitor's own shell/parent shell, refuses root-mode termination, confirms that the target belongs to the current user, displays the selected process, and requires the exact word `YES`. It sends SIGTERM only. Use a harmless process such as `sleep 300` for a controlled demonstration; do not terminate unknown or system processes.

## Testing

```bash
bash tests/run_tests.sh
bash tests/test_shell_syntax.sh
```

The integration suite checks shell syntax, threshold validation, system information, live CPU/memory/disk sampling, report generation in selected directories, logging, log clearing, readable system-log inspection, menu behavior and protected-process handling. The test suite deliberately avoids terminating unrelated processes.

See `documentation/` for architecture, command references, process safety, error handling, report generation and the testing plan. Save genuine terminal evidence in `screenshots/` and the shared `../../evidence/screenshots/` directory.

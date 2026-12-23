# Project 2 - Linux System Health and Resource Monitoring Manager

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Target environment:** Ubuntu Linux (Ubuntu on WSL 2 is supported)  
**Entry point:** `scripts/system_monitor.sh`

## 1. Purpose

This Bash application presents an interactive menu for inspecting system identity, CPU load, memory pressure, mounted filesystem capacity, processes and system logs. It can produce a timestamped health report in a folder selected by the user and keeps an audit log of monitoring and management actions.

The project uses standard Linux utilities and `/proc` data rather than requiring an external monitoring daemon.

## 2. Install and run

Install the required commands on Ubuntu:

```bash
sudo apt update
sudo apt install -y bash coreutils procps util-linux
```

From the repository root:

```bash
bash Project_2_Linux_Monitoring/tests/run_tests.sh
bash Project_2_Linux_Monitoring/scripts/system_monitor.sh
```

Or change into this project folder and run:

```bash
chmod +x scripts/system_monitor.sh
./scripts/system_monitor.sh
```

Do not run the monitor with `sudo` for the demonstration. Process termination is intentionally disabled when the monitor runs as root.

## 3. Menu and capabilities

| Option | Operation | Main implementation |
|---:|---|---|
| 1 | System information | `lib/system_info.sh` |
| 2 | CPU utilization and top processes | `lib/cpu_monitor.sh` |
| 3 | Memory usage and threshold | `lib/memory_monitor.sh` |
| 4 | Mounted filesystem capacity | `lib/disk_monitor.sh` |
| 5 | List and search processes | `lib/process_manager.sh` |
| 6 | Confirmed safe process termination | `lib/process_manager.sh` |
| 7 | Generate report in selected directory | `lib/report_generator.sh` |
| 8 | View activity history | `lib/activity_logger.sh` |
| 9 | Clear log after exact confirmation | `lib/activity_logger.sh` |
| 10 | Inspect journal or readable system log | `lib/system_log_viewer.sh` |
| 0 | Exit | Main controller |

## 4. Configuration and output locations

Defaults:
- CPU threshold: 80%.
- Memory threshold: 80%.
- Disk threshold: 85%.
- Activity log: `logs/runtime/activity.log`.
- Health reports: `reports/generated/`.

Copy `config/monitor.conf.example` to `config/monitor.conf` to adjust thresholds. The configuration is sourced as Bash code, so only edit it yourself; never source an untrusted file.

Environment overrides:
- `MONITOR_CONFIG`: trusted local config path.
- `MONITOR_LOG_FILE`: activity log path.
- `MONITOR_REPORT_DIR`: default report destination.
- `SYSTEM_LOG_FILE`: optional readable log file for the log-inspection feature.
- `SYSTEM_LOG_LINES`: number of log lines to display (1-500).

## 5. Measurement and reporting details

The CPU calculation samples `/proc/stat` twice and sums the user-through-steal counters (fields 2-9). Linux `guest` and `guest_nice` are excluded because that time is already included in `user` and `nice`. Threshold input is normalized as decimal, so a leading-zero value such as `08` is treated as eight rather than octal. Health reports use a unique temporary file and atomic rename; two reports created in the same second cannot overwrite one another.

## 6. Safety

The process manager validates numeric PIDs, refuses PID 0, PID 1 and the monitor's own shell/parent shell, refuses to run termination when EUID is root, verifies that the target is owned by the current user, displays the target process, and requires the exact word `YES`. It sends SIGTERM only; it never uses SIGKILL. Use a disposable process such as `sleep 300` for assessment demonstrations.

## 7. Tests and evidence

Run the integration suite with `bash tests/run_tests.sh`. It checks syntax, thresholds, logging, live system metrics, selected report directories, log inspection, menu operation and process-safety logic. CI tests execute on a Linux runner; capture separate genuine terminal screenshots from your own Windows Surface/Ubuntu WSL session.

See [system architecture](documentation/system_architecture.md), [command reference](documentation/command_reference.md), [process management](documentation/process_management.md), and [testing plan](documentation/test_plan.md).

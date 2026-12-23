# Linux monitor system architecture

## Process model

`scripts/system_monitor.sh` is the entry point and menu controller. It determines the project directory from `BASH_SOURCE`, creates runtime directories, loads an optional trusted configuration file, sets default thresholds and sources each module in `lib/`.

## Module boundaries

| Module | Responsibility |
|---|---|
| `common.sh` | Formatting and command-availability helpers |
| `system_info.sh` | Hostname, OS, kernel, architecture, date/time and uptime |
| `cpu_monitor.sh` | CPU delta calculation, top CPU processes and threshold warning |
| `memory_monitor.sh` | Total/used/available memory, percentage and threshold warning |
| `disk_monitor.sh` | Mounted filesystem table and per-filesystem warnings |
| `process_manager.sh` | Process listing/search and guarded SIGTERM operation |
| `report_generator.sh` | Timestamped health report in a selected directory |
| `activity_logger.sh` | Timestamped audit events, viewing and confirmed clearing |
| `system_log_viewer.sh` | journalctl or readable log-file inspection |
| `input_validation.sh` | Menu input, thresholds and writable report directory |

## Control flow

```mermaid
flowchart TD
  A[Start system_monitor.sh] --> B[Load config and libraries]
  B --> C[Display menu]
  C --> D{Selected operation}
  D -->|1| E[System info]
  D -->|2| F[CPU sample]
  D -->|3| G[Memory sample]
  D -->|4| H[Disk sample]
  D -->|5| I[Process list/search]
  D -->|6| J[Safe termination workflow]
  D -->|7| K[Select report directory]
  D -->|8| L[View activity log]
  D -->|9| M[Confirm then clear log]
  D -->|10| N[Inspect system logs]
  D -->|0| O[Log exit and stop]
  E --> P[Log action]
  F --> P
  G --> P
  H --> P
  I --> P
  J --> P
  K --> P
  L --> C
  M --> C
  N --> P
  P --> C
```

## Data sources

- `/etc/os-release` for distribution identity.
- `uname` and `uptime` for kernel and system runtime.
- `/proc/stat` for CPU counters; the script samples twice one second apart and calculates utilization from counter deltas.
- `free` for memory totals, used memory and available memory.
- `df` for mounted filesystem utilization.
- `ps` and `kill` for process inspection and confirmed SIGTERM.
- `journalctl`, `/var/log/syslog` or `/var/log/messages` for permitted system-log inspection.

## Error policy

Unavailable commands and inaccessible files are reported to the user and, where possible, recorded in the activity log. The menu continues after recoverable operation errors. Invalid menu values and thresholds are rejected instead of being passed to shell arithmetic or system commands.

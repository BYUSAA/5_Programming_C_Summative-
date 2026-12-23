# Configuration guide

The example defaults are in `config/monitor.conf.example`:

```bash
CPU_THRESHOLD=80
MEMORY_THRESHOLD=80
DISK_THRESHOLD=85
```

Copy this file to `config/monitor.conf` and edit the values:

```bash
cp config/monitor.conf.example config/monitor.conf
```

Each threshold must be an integer from 0 through 100. Press Enter at a runtime prompt to use the configured default. Invalid or non-numeric values are rejected and the application prompts again.

## Environment overrides

| Variable | Purpose | Default |
|---|---|---|
| `MONITOR_CONFIG` | Optional trusted shell config file | Project's `config/monitor.conf` |
| `MONITOR_LOG_FILE` | Activity log file | `logs/runtime/activity.log` |
| `MONITOR_REPORT_DIR` | Default report directory | `reports/generated` |
| `SYSTEM_LOG_FILE` | Explicit readable log file for log inspection | Empty; use journal/fallback |
| `SYSTEM_LOG_LINES` | Number of lines to inspect, 1-500 | 50 |

## Security note

`monitor.conf` is sourced by Bash and can execute commands. Do not point `MONITOR_CONFIG` at an untrusted file. Never store secrets or credentials in the configuration file.

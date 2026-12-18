# Configuration guide

Copy `config/monitor.conf.example` to `config/monitor.conf` and edit CPU, memory and disk thresholds as integers from 0 through 100. `MONITOR_CONFIG`, `MONITOR_LOG_FILE` and `MONITOR_REPORT_DIR` can override configuration and output paths. Treat the configuration as trusted shell code.

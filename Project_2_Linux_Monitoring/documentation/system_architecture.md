# System architecture

`system_monitor.sh` initializes paths/configuration and sources reusable functions from `lib/`. The menu delegates to separate system information, CPU, memory, disk, process management, report, logging and validation modules. Runtime output locations can be overridden using environment variables, which makes tests isolated and repeatable.

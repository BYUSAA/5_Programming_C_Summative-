# Project 2 — Bash test suite

Run from the repository root:

```bash
bash Project_2_Linux_Monitoring/tests/run_tests.sh
```

Or from this project directory:

```bash
bash tests/run_tests.sh
bash tests/test_shell_syntax.sh
```

The integration test sources the production libraries and invokes the real menu entry point at `scripts/system_monitor.sh`. It redirects logs and report output to a temporary directory. It checks Bash syntax, decimal threshold validation, logging, system information, CPU/memory/disk sampling, health-report creation, selectable report destinations, system-log inspection, menu operation and safe process termination protections.

The process-safety tests exercise protected targets and root-mode refusal. They do not terminate a real unrelated user or system process. Temporary test files are removed at the end of the suite.

Capture additional evidence from your own Ubuntu/WSL terminal after running the application manually. A passing automated test is not a personal desktop screenshot.

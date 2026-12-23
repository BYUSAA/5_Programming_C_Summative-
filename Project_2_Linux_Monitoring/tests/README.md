# Project 2 tests

Run from the repository root:

```bash
bash Project_2_Linux_Monitoring/tests/run_tests.sh
```

The tests use a temporary directory for activity logs and reports. They do not kill a real system process. Process-safety tests exercise protected PID checks and run the termination workflow against protected targets so no unrelated process is signalled.

The integration suite covers:
- Bash syntax in the controller and all library scripts.
- Numeric threshold validation and invalid input handling.
- Activity logging and confirmation-gated log clearing.
- System information and live CPU/memory/disk sampling.
- Log inspection using a controlled temporary log file.
- Health report creation in a selected directory.
- Process termination safety, including the elevated-shell refusal.
- Menu entry, log-inspection option and clean exit.

Add manual Tinkercad/Ubuntu screenshots only after observing the application in the real target environment.

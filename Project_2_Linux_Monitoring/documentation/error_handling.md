# Error handling and validation

| Risk / input | Handling |
|---|---|
| Non-numeric menu selection | Reject and write an activity event |
| Menu value outside available range | Display an invalid-choice message and return to menu |
| Threshold contains letters or is outside 0-100 | Prompt again |
| CPU counters unavailable | Explain that CPU measurement is unavailable |
| Missing `free`, `df`, `ps` or other utility | Report the missing command; avoid pretending a measurement succeeded |
| Missing or inaccessible log | Explain the condition; record read failure where possible |
| Invalid PID / PID not found | Reject before sending a signal |
| Protected PID or root execution | Refuse termination |
| Process not owned by current user | Refuse termination |
| User declines termination | Do not send a signal; log cancellation |
| Report directory cannot be created/written | Cancel report creation and log the problem |
| Log is cleared without exact YES | Keep the contents and log cancellation |

The application uses `set -Eeuo pipefail` in the controller. Each menu operation is isolated so a recoverable failure does not end the entire interactive session.

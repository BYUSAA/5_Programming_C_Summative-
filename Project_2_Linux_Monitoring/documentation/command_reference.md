# Command and utility reference

| Command / source | Use in the application | Failure handling |
|---|---|---|
| `hostname` | System hostname | Print unavailable/error message if missing |
| `/etc/os-release` | Distribution name/version | Fall back to generic OS information |
| `uname -r`, `uname -m` | Kernel and architecture | Report command unavailability |
| `date`, `uptime` | Current time and uptime | Use `/proc/uptime` fallback |
| `/proc/stat` | CPU cumulative counters | Return unavailable if unreadable |
| `awk` | CPU percentage calculation and parsing | Uses standard Ubuntu awk |
| `ps` | Top CPU processes, process inventory and target details | Reports unavailable command |
| `free -b` | Memory totals and available bytes | Checks command and parsed total |
| `df -P` | Mounted filesystem capacity | Requires df |
| `kill -0`, `kill -TERM` | Test process existence and send SIGTERM | Validates ownership and confirms |
| `journalctl` | Recent system journal entries | Falls back to readable traditional logs |
| `tail`, `cat` | View log contents | Checks readable file |
| `mkdir`, `date`, `printf` | Create report/log directory, timestamp and write output | Checks creation and write status |

## CPU calculation

The monitor reads the aggregate CPU line in `/proc/stat` twice. It calculates:

`usage% = (total_delta - idle_delta) * 100 / total_delta`

where idle includes idle and I/O-wait counters. If the file is absent or the counter delta is invalid, the monitor reports that the measurement is unavailable.

## Exit status

Module functions return non-zero when a required command, input, file or permission is unavailable. The menu catches recoverable errors and returns to the main menu rather than terminating the full application.

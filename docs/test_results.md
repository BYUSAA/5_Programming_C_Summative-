# Test results

Recorded on 2026-12-18 in the provided Linux container. The C compiler was GCC 14.2.0. These results describe the commands actually run here; they are not a claim that Tinkercad or the live presentation has been verified.

| Command | Result | Notes |
|---|---|---|
| `make clean && make check` | PASS | All three C applications compiled with `-std=c11 -Wall -Wextra -Werror -pedantic`; Project 2 Bash checks, C unit/integration tests, Arduino sketch static checks, and Bash syntax checks passed. |
| `make sanitize-test` | PASS | All three C applications and their unit/integration tests passed with AddressSanitizer and UndefinedBehaviorSanitizer enabled. |
| Project 2 menu smoke test | PASS | The real interactive entry point displayed its menu, accepted exit, and logged the exit event. |
| Project 1 static sketch checks | PASS | Checked required structure, allocation, pointer, LCD, `millis()` and debounce markers, and absence of `delay(`. This does not validate circuit wiring or electrical behavior. |

## Checks still requiring the target environment

- Import the Arduino sketch into Tinkercad, assemble the documented circuit, run it, and capture genuine LCD/LED/button/Serial Monitor screenshots.
- Repeat the Linux shell application checks on the student's own Ubuntu/WSL environment.
- Perform the 10–15-minute live demonstration and record the actual result.
- Capture the final submission evidence and update `docs/evidence_index.md` with real screenshots.

`ShellCheck`, `Valgrind`, and the Arduino CLI were not installed in the local verification environment, so no result is claimed for those tools. GitHub Actions is configured to repeat strict build/tests and ASan/UBSan checks on Ubuntu, and to compile the Arduino sketch for Arduino Uno. The remote CI result must be checked after the commit is pushed.

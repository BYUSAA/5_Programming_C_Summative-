# Testing strategy

Testing uses several levels so a successful compile is not mistaken for full correctness.

## 1. Static and syntax checks

- Bash entry point and all shell libraries are checked with `bash -n`.
- Arduino source is checked for required pin, structure, allocation, debounce and non-blocking markers.
- Wokwi `diagram.json` is parsed and checked for required parts, connections and resistor values.
- The primary Arduino sketch and Wokwi sketch are checked for synchronization.
- PowerShell helper scripts are parsed by a Windows GitHub Actions runner.

## 2. Strict compilation

The C programs are built using C11 and strict warnings:

`-std=c11 -Wall -Wextra -Werror -pedantic`

Project 5 is linked with pthread support.

## 3. Unit tests

Unit tests target small deterministic functions: dynamic record operations, validation, weighted calculations, function-pointer operations, callback predicates/comparators, keyword counting and case-insensitive matching.

## 4. Integration tests

- Project 2 runs Bash modules against the live Linux runner and isolated temporary files; it does not terminate important runner processes.
- Project 3 uses a temporary database for CRUD/course/search/sort/analytics/persistence and corrupted-file preservation.
- Project 4 uses a temporary transaction database and generates multiple reports to check unique filenames and file persistence.
- Project 5 processes several sample documents concurrently and tests missing files, no matches, duplicate basenames, exact line numbers and report-write failures.

## 5. Memory and undefined behavior

AddressSanitizer and UndefinedBehaviorSanitizer are run on the C unit/integration suites. These tests look for memory misuse and undefined behavior in the executed cases; they cannot prove the absence of every defect.

## 6. Target-environment manual testing

The automated pipeline cannot verify Tinkercad wiring, physical virtual button operation, LCD contrast, a student's personal WSL configuration or the human presentation. Those must be performed and evidenced manually. Record observed results instead of pre-marking them as passed.

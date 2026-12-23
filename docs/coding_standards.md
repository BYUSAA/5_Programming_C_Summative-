# Coding standards

## C projects

- Target C11 and compile with `-Wall -Wextra -Werror -pedantic`.
- Keep declarations in `include/` and implementations in `src/`.
- Use include guards in every header.
- Use descriptive snake_case names for functions and variables.
- Use const-qualified pointers when a function must not mutate the pointed-to record.
- Check every allocation and file/stream operation before using its result.
- Store `realloc()` results in temporary pointers so failed growth preserves the original allocation.
- Document ownership and who releases each dynamic allocation.
- Validate input before mutating records.
- Avoid unsafe input functions such as `gets()`; use the bounded input module.
- Implement the required search/sort algorithms manually; do not substitute `qsort()`.
- Keep test data fictional and deterministic.

## Arduino sketch

- Use named constants for pin assignments and capacity.
- Use `millis()` for non-blocking debounce and periodic work; do not block the loop with `delay()`.
- Keep the occupancy invariant between zero and maximum capacity.
- Check the allocation result before dereferencing the dynamic occupancy record.
- Keep Serial messages useful and consistent at 9600 baud.

## Bash

- Use `#!/usr/bin/env bash` and `set -Eeuo pipefail` in the entry point.
- Quote variable expansions and paths.
- Use functions for reusable work; separate concerns into `lib/`.
- Validate numeric thresholds and PIDs before arithmetic or signalling.
- Treat commands/files as potentially unavailable and report failures.
- Never terminate a process without explicit confirmation and safety checks.
- Run ShellCheck when it is installed; at minimum, run `bash -n` for every script.

## Git and documentation

- Use commit messages that describe the change and project.
- Update the relevant README/test/documentation when behavior changes.
- Do not commit binaries, runtime databases, private logs, tokens or credentials.
- Never claim a manual test or screenshot exists unless it has been captured from the real target environment.

# Coding standards

C code uses C11, `-Wall -Wextra -Werror -pedantic`, clear function names, bounded input, header guards, explicit ownership and checked allocation/file operations. Bash scripts use `set -Eeuo pipefail`, quoted expansions, `--` for path arguments where supported, and functions for reusable operations. Arduino code uses named pins, structures and non-blocking `millis()` timing.

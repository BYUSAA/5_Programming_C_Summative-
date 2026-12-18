#!/usr/bin/env bash
set -Eeuo pipefail
missing=0
for tool in gcc make bash awk ps free df; do
    if command -v "$tool" >/dev/null 2>&1; then printf 'FOUND: %s\n' "$tool"; else printf 'MISSING: %s\n' "$tool"; missing=1; fi
done
if command -v shellcheck >/dev/null 2>&1; then printf 'FOUND: shellcheck\n'; else printf 'OPTIONAL: shellcheck is not installed\n'; fi
if command -v valgrind >/dev/null 2>&1; then printf 'FOUND: valgrind\n'; else printf 'OPTIONAL: valgrind is not installed\n'; fi
exit "$missing"

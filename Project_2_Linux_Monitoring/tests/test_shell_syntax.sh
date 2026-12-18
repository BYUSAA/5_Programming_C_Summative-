#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)"
find "$ROOT/Project_2_Linux_Monitoring" -name '*.sh' -print0 | while IFS= read -r -d '' file; do bash -n "$file"; done
printf 'Shell syntax checks passed.\n'

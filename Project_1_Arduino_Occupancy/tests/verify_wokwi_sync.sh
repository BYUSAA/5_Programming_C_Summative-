#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cmp -s "$ROOT/src/occupancy_monitor.ino" "$ROOT/wokwi/sketch.ino" || {
    echo "The Wokwi sketch and primary Arduino source are out of sync." >&2
    exit 1
}
echo "Primary Arduino sketch and Wokwi sketch are synchronized."

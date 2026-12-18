#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
SKETCH="$ROOT/src/occupancy_monitor.ino"
grep -q 'struct OccupancyRecord' "$SKETCH"
grep -q 'malloc(sizeof(OccupancyRecord))' "$SKETCH"
grep -q 'OccupancyRecord \*occupancy' "$SKETCH"
grep -q 'millis()' "$SKETCH"
grep -q 'DEBOUNCE_INTERVAL_MS' "$SKETCH"
grep -q 'LiquidCrystal lcd' "$SKETCH"
if grep -Fq 'delay(' "$SKETCH"; then
    echo 'Blocking delay() is not allowed in the occupancy sketch.' >&2
    exit 1
fi
printf 'Arduino sketch static requirement checks passed. Run Tinkercad simulation separately.\n'

#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
python3 - "$ROOT/src/occupancy_monitor.ino" "$ROOT/wokwi/sketch.ino" <<'PY'
from pathlib import Path
import sys

primary = Path(sys.argv[1]).read_bytes().rstrip(b"\r\n")
wokwi = Path(sys.argv[2]).read_bytes().rstrip(b"\r\n")
if primary != wokwi:
    print("The Wokwi sketch and primary Arduino source are out of sync.", file=sys.stderr)
    raise SystemExit(1)
print("Primary Arduino sketch and Wokwi sketch are synchronized.")
PY

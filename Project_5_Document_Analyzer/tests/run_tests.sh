#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT/build/document_analyzer"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/input" "$TMP/reports/generated"
cat > "$TMP/input/one.txt" <<'DATA'
IoT iot IoT
No match here
smart IOT systems
DATA
cat > "$TMP/input/two.txt" <<'DATA'
IoT devices
Second line with iot twice: IoT
DATA
OUT="$TMP/output.txt"
(
  cd "$TMP"
  "$BIN" IoT input/one.txt input/two.txt > "$OUT"
)
grep -q 'input/one.txt: Completed | 3 lines | 4 occurrences | 2 matching lines' "$OUT"
grep -q 'input/two.txt: Completed | 2 lines | 3 occurrences | 2 matching lines' "$OUT"
grep -q 'Processing status: SUCCESS' "$TMP/reports/generated/one_report.txt"
grep -q 'Matching line numbers: 1, 3' "$TMP/reports/generated/one_report.txt"
grep -q 'Matching line numbers: 1, 3' "$TMP/reports/generated/one_report.txt"
grep -q 'Matching line numbers: 1, 3' "$TMP/reports/generated/one_report.txt"

# Missing input is handled and a failure report is written; overall status is non-zero.
if (cd "$TMP" && "$BIN" test input/missing.txt > "$TMP/missing.txt" 2>&1); then
  echo 'Expected missing input file to produce a non-zero status.' >&2; exit 1
fi
grep -q 'input/missing.txt: Failed' "$TMP/missing.txt"
grep -q 'Processing status: FAILED' "$TMP/reports/generated/missing_report.txt"

# Keyword not found is a successful search with zero matches.
(
  cd "$TMP"
  "$BIN" absENT input/one.txt > "$TMP/not-found.txt"
)
grep -q '0 occurrences | 0 matching lines' "$TMP/not-found.txt"

# Empty keyword and no arguments should be rejected.
if "$BIN" '' "$TMP/input/one.txt" >/dev/null 2>&1; then exit 1; fi
if "$BIN" >/dev/null 2>&1; then exit 1; fi
printf 'Document Analyzer integration tests passed.\n'

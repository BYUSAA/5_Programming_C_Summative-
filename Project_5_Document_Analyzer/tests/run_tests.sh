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
grep -q '\[Thread 1\] Creating worker for input/one.txt' "$OUT"
grep -Eq '\[Thread [12]\] Successfully processed input/(one|two)\.txt' "$OUT"
grep -q '\[Thread 1\] Joined successfully' "$OUT"
grep -q 'Worker thread: 1' "$TMP/reports/generated/one_file1_report.txt"
grep -q 'input/two.txt: Completed | 2 lines | 3 occurrences | 2 matching lines' "$OUT"
grep -q 'Processing status: SUCCESS' "$TMP/reports/generated/one_file1_report.txt"
grep -q 'Matching line numbers: 1, 3' "$TMP/reports/generated/one_file1_report.txt"
grep -q 'Matching line numbers: 1, 2' "$TMP/reports/generated/two_file2_report.txt"
grep -q 'Matching line numbers: 1, 3' "$TMP/reports/generated/one_file1_report.txt"
grep -q 'Matching line numbers: 1, 2' "$TMP/reports/generated/two_file2_report.txt"
grep -q 'Worker thread: 2' "$TMP/reports/generated/two_file2_report.txt"

# Missing input is handled and a failure report is written; overall status is non-zero.
if (cd "$TMP" && "$BIN" test input/missing.txt > "$TMP/missing.txt" 2>&1); then
  echo 'Expected missing input file to produce a non-zero status.' >&2; exit 1
fi
grep -q 'input/missing.txt: Failed' "$TMP/missing.txt"
grep -q '\[Thread 1\] ERROR: cannot open input/missing.txt' "$TMP/missing.txt"
grep -q 'Processing status: FAILED' "$TMP/reports/generated/missing_file1_report.txt"

# Keyword not found is a successful search with zero matches.
(
  cd "$TMP"
  "$BIN" absENT input/one.txt > "$TMP/not-found.txt"
)
grep -q '0 occurrences | 0 matching lines' "$TMP/not-found.txt"


# Repeated basenames from different directories must never overwrite reports.
mkdir -p "$TMP/input/a" "$TMP/input/b"
cp "$TMP/input/one.txt" "$TMP/input/a/shared.txt"
cp "$TMP/input/two.txt" "$TMP/input/b/shared.txt"
(
  cd "$TMP"
  "$BIN" IoT input/a/shared.txt input/b/shared.txt > "$TMP/duplicate-basename.txt"
)
[[ -s "$TMP/reports/generated/shared_file1_report.txt" ]] || { echo 'First duplicate-basename report missing.' >&2; exit 1; }
[[ -s "$TMP/reports/generated/shared_file2_report.txt" ]] || { echo 'Second duplicate-basename report missing.' >&2; exit 1; }


# A destination collision must produce an error and must not leave a partial report.
cp "$TMP/input/one.txt" "$TMP/input/blocked.txt"
mkdir -p "$TMP/reports/generated/blocked_file1_report.txt"
if (
  cd "$TMP"
  "$BIN" IoT input/blocked.txt > "$TMP/report-failure.txt" 2>&1
); then
  echo 'A report destination that is a directory should fail.' >&2
  exit 1
fi
grep -q 'Failed' "$TMP/report-failure.txt" || { echo 'Report failure was not reflected in the processing result.' >&2; exit 1; }
[[ -d "$TMP/reports/generated/blocked_file1_report.txt" ]] || { echo 'Report destination directory was unexpectedly replaced.' >&2; exit 1; }
[[ -z "$(find "$TMP/reports/generated" -maxdepth 1 -name 'blocked_file1_report.txt.tmp.*' -print -quit)" ]] || { echo 'Temporary report file was not cleaned up.' >&2; exit 1; }

# Empty keyword and no arguments should be rejected.
if "$BIN" '' "$TMP/input/one.txt" >/dev/null 2>&1; then exit 1; fi
if "$BIN" >/dev/null 2>&1; then exit 1; fi
printf 'Document Analyzer integration tests passed.\n'

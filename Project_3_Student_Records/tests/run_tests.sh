#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT/build/student_records"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
DB="$TMP/students.db"
OUT="$TMP/first-run.txt"

# Register two students and courses; update identity and course marks; search, sort and report.
printf '1\n1001\nAda\nLovelace\nComputing\n2\n1\n1002\nGrace\nHopper\nComputing\n1\n6\n1001\nCS101\nProgramming\n90\n100\n6\n1002\nCS102\nAlgorithms\n40\n100\n4\n1001\nAda\nByron\nComputer Science\n3\n7\n1001\nCS101\n95\n9\nByron\n10\n3\n8\n1001\n11\n5\n1002\n2\n0\n' | STUDENT_DB_PATH="$DB" STUDENT_REPORT_PATH="$TMP/academic-report.txt" "$BIN" >"$OUT"
grep -q 'Student 1001 registered successfully' "$OUT"
grep -q 'Student 1002 registered successfully' "$OUT"
grep -q 'Course CS101 added' "$OUT"
grep -q 'Course CS102 added' "$OUT"
grep -q 'Student updated successfully' "$OUT"
grep -q 'Marks updated' "$OUT"
grep -q 'Ada Byron' "$OUT"
grep -q 'Students sorted' "$OUT"
grep -q 'Overall weighted average: 95.00%' "$OUT"
grep -q 'Registered students: 2' "$OUT"
grep -q 'Total registered courses: 2' "$OUT"
grep -q 'Highest average: Ada Byron' "$OUT"
grep -q 'Report saved to ' "$OUT" || { echo 'Academic report was not saved successfully.' >&2; exit 1; }
[[ -s "$TMP/academic-report.txt" ]] || { echo 'Academic report file is empty.' >&2; exit 1; }
grep -q 'Lowest average: Grace Hopper' "$OUT"
grep -q 'Student 1002 deleted' "$OUT"
grep -q '^S|1001|Ada|Byron|Computer Science|3|1$' "$DB"
! grep -q '^S|1002|' "$DB"

# A failed report publication must preserve an existing destination directory and marker.
mkdir "$TMP/protected-report"
printf 'preserve-report\n' > "$TMP/protected-report/marker.txt"
printf '11\n0\n' | STUDENT_DB_PATH="$DB" STUDENT_REPORT_PATH="$TMP/protected-report" "$BIN" >"$TMP/report-failure.txt" 2>&1 || true
grep -q 'Academic report could not be saved' "$TMP/report-failure.txt" || { echo 'Report publication failure was not reported.' >&2; exit 1; }
grep -q 'preserve-report' "$TMP/protected-report/marker.txt" || { echo 'Failed report damaged its destination.' >&2; exit 1; }
[[ -z "$(find "$TMP" -maxdepth 1 -name 'protected-report.tmp.*' -type f -print -quit)" ]] || { echo 'Academic report temporary file was not cleaned up.' >&2; exit 1; }

# Reload persisted data and confirm updated student/course marks survive.
printf '2\n3\n1001\n8\n1001\n0\n' | STUDENT_DB_PATH="$DB" "$BIN" >"$TMP/reload.txt"
grep -q 'Ada Byron' "$TMP/reload.txt"
grep -q 'CS101 - Programming: 95.00 / 100.00' "$TMP/reload.txt"
! grep -q 'Grace Hopper' "$TMP/reload.txt"

# Supplied sample data must load with its nested course records.
cp "$ROOT/data/sample/students.txt" "$TMP/sample-students.db"
printf '2\n3\n1001\n0\n' | STUDENT_DB_PATH="$TMP/sample-students.db" "$BIN" >"$TMP/sample-load.txt"
grep -q 'Loaded 2 student record(s)' "$TMP/sample-load.txt"
grep -q 'CS101 - Introduction to Programming' "$TMP/sample-load.txt"

# Duplicate ID must be rejected.
printf '1\n1001\nOther\nPerson\nComputing\n1\n0\n' | STUDENT_DB_PATH="$DB" "$BIN" >"$TMP/duplicate.txt"
grep -q 'Registration rejected' "$TMP/duplicate.txt"

# Corrupted input must fail closed and preserve the original database byte-for-byte.
printf 'S|1001|Ada|Byron|Computer Science|3|1\nC|CS101|Incomplete' > "$TMP/truncated.db"
before_hash="$(sha256sum "$TMP/truncated.db" | awk '{print $1}')"
if printf '0\n' | STUDENT_DB_PATH="$TMP/truncated.db" "$BIN" >"$TMP/truncated-load.txt" 2>&1; then
    echo 'Corrupted student database should not start silently.' >&2
    exit 1
fi
after_hash="$(sha256sum "$TMP/truncated.db" | awk '{print $1}')"
[[ "$before_hash" == "$after_hash" ]] || { echo 'Corrupted student database was overwritten.' >&2; exit 1; }
grep -q 'original file was left untouched' "$TMP/truncated-load.txt" || { echo 'Safe student load failure was not explained.' >&2; exit 1; }

# Delete the remaining record and verify the persisted database is empty.
printf '5\n1001\n0\n' | STUDENT_DB_PATH="$DB" "$BIN" >"$TMP/delete.txt"
grep -q 'Student 1001 deleted' "$TMP/delete.txt"
[[ ! -s "$DB" ]] || { echo 'Expected empty database after deleting the last student.' >&2; exit 1; }
printf 'Student Records CRUD, course management, search/sort, analytics and persistence tests passed.\n'

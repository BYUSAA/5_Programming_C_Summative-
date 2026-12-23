#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT/build/sales_manager"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
DB="$TMP/transactions.db"
OUT="$TMP/run.txt"

# Add/update transactions; invoke function pointers and callbacks; search, sort, report, save and delete.
printf '1\n501\nNotebook\n3\n12.5\n2026-12-18\n1\n502\nMouse\n1\n10\n2026-12-18\n3\n502\nErgonomic Mouse\n2\n15\n2026-12-19\n5\n1\n5\n2\n6\n1\n20\n6\n2\nMouse\n7\nNotebook\n8\n4\n9\nNotebook\n10\n4\n502\n2\n0\n' | SALES_DB_PATH="$DB" "$BIN" >"$OUT"
grep -q 'Transaction 501 added; total 37.50' "$OUT"
grep -q 'Transaction 502 added; total 10.00' "$OUT"
grep -q 'Transaction updated.' "$OUT"
grep -q 'Total revenue: 67.50' "$OUT"
grep -q 'Average transaction value: 33.75' "$OUT"
grep -q 'Callback matched 2 transaction' "$OUT"
grep -q 'Callback matched 1 transaction' "$OUT"
grep -q 'Transactions sorted using the selected comparator callback' "$OUT"
grep -q 'Revenue for Notebook: 37.50' "$OUT"
grep -q 'Report saved to reports/generated/sales_report_' "$OUT"
[[ -n "$(find "$ROOT/reports/generated" -maxdepth 1 -name 'sales_report_*.txt' -print -quit)" ]] || { echo 'Sales report file was not generated.' >&2; exit 1; }
grep -q 'Transaction 502 deleted' "$OUT"
grep -q '^T|501|Notebook|3|12.5|37.5|2026-12-18$' "$DB"
! grep -q '^T|502|' "$DB"

# Reload the saved transaction after update and confirm persistence.
printf '2\n0\n' | SALES_DB_PATH="$DB" "$BIN" >"$TMP/reload.txt"
grep -q 'Notebook' "$TMP/reload.txt"
! grep -q 'Ergonomic Mouse' "$TMP/reload.txt"

# Supplied sample transactions must load and display.
cp "$ROOT/data/sample/transactions.txt" "$TMP/sample-transactions.db"
printf '2\n0\n' | SALES_DB_PATH="$TMP/sample-transactions.db" "$BIN" >"$TMP/sample-load.txt"
grep -q 'Loaded 2 transaction(s)' "$TMP/sample-load.txt"
grep -q 'Notebook' "$TMP/sample-load.txt"

# Duplicate transaction ID must be rejected.
printf '1\n501\nDuplicate\n1\n1\n2026-12-18\n0\n' | SALES_DB_PATH="$DB" "$BIN" >"$TMP/duplicate.txt"
grep -q 'Transaction rejected' "$TMP/duplicate.txt"
printf 'Sales Management CRUD, function-pointer dispatch, callbacks, search/sort, reports and persistence tests passed.\n'

# Per-file report format

Each input file receives one report.

Example:

```text
DOCUMENT SEARCH REPORT
Worker thread: 1
Input file: input/sample/document1.txt
Search keyword: IoT
Total lines processed: 12
Keyword occurrences: 5
Lines containing keyword: 4
Matching line numbers: 1, 3, 7, 11
Processing status: SUCCESS
```

If an input cannot be opened, the report contains a FAILED status and an error description. The overall process returns non-zero if any input fails.

## Unique report names

The name is derived from the sanitized input basename and its 1-based argument index, for example `document1_file1_report.txt`. Two inputs with the same basename in different folders therefore do not overwrite one another.

## Atomic publication

The report writer creates a unique temporary sibling file, writes the complete report, flushes and synchronizes it, closes it, then renames it to the final path. A failed write removes the temporary file and does not replace a previous report.

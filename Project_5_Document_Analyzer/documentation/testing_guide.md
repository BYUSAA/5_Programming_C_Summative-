# Testing guide

Run:

```bash
make -C Project_5_Document_Analyzer clean all test
```

## Unit tests

The unit test verifies case-insensitive matching, repeated non-overlapping occurrences, empty keyword behavior and a keyword longer than the input line.

## Integration tests

The integration suite verifies:
- Multiple inputs and one worker per file.
- Worker creation, processing, completion and join messages.
- Total lines, occurrences, matching-line counts and exact line numbers.
- Case-insensitive no-match behavior.
- Missing-file failure and FAILED report.
- Duplicate basenames in separate folders do not overwrite reports.
- Report destination collision fails without replacing an existing directory or leaving a temporary report.
- Empty keyword and missing argument rejection.

## Manual demonstration

Run the program with at least three sample files. Show the worker messages, final summary, a successful per-file report and a missing-file failure. Explain why each worker owns a distinct result and why the main thread joins before reading those results.

# Input and report file handling

## Input

Each worker opens exactly one file in read mode and reads it using POSIX `getline()`, so document lines are not limited to a small fixed buffer. The worker increments the total-line counter, counts keyword occurrences and stores the 1-based number of each matching line.

An open, read or close failure marks that file as failed. The line buffer is released with `free()` before the worker returns.

## Output

The report directory is created if needed. A report name uses a sanitized input basename plus the input's 1-based position. This makes report paths unique for one invocation even when two input paths share a basename.

The report writer uses `mkstemp()` to create a unique sibling temporary file. It writes the full report, flushes/synchronizes it, closes it, and renames it into place. Any failed write removes the temporary file.

## Cleanup

After all workers have joined, the main thread frees every matching-line-number array and then frees the top-level thread, result and created-flag arrays.

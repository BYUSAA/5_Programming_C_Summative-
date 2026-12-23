# Project 5 — Multi-threaded Document Search and Analysis System

## Build and run

```bash
make
./build/document_analyzer "IoT" input/sample/document1.txt input/sample/document2.txt input/sample/document3.txt
```

Run from this project directory. Each input file is assigned to one POSIX worker thread. Reports are created under `reports/generated/` using the sanitized input basename plus its argument index, so repeated basenames in different folders do not overwrite one another. Example reports generated from the included sample documents are in `reports/examples/`.

## Features

- Command-line keyword and multiple file arguments.
- One `pthread_create()` worker per valid input file and `pthread_join()` for each successfully created worker.
- Independent per-thread result structures and per-file reports.
- `getline()`-based line reading; total lines, non-overlapping case-insensitive keyword occurrences, matching-line count and exact 1-based matching line numbers.
- Handles missing/unreadable input files, invalid arguments, oversized paths/keywords, allocation errors, report errors and pthread creation/join errors.
- Reports contain input path, keyword, counters, matching line numbers and SUCCESS/FAILED status.

## Thread design

Each worker writes only to its own `DocumentResult`; no shared mutable counters or common report stream are used. Therefore these result updates do not require a mutex. The main thread reads results only after joining workers. The program returns a non-zero status if any input worker fails.

## Tests

```bash
make clean all test
```

Unit tests cover case-insensitive matching and repeated occurrences. Integration tests cover multiple files, counts, exact line-number lists, separate reports, missing input, no-match behavior and invalid command-line arguments.

## Report naming

For `input/sample/document1.txt` supplied as the first input produces `reports/generated/document1_file1_report.txt`. The input index guarantees a distinct report filename even when two files share the same basename.

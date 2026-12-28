# Project 5 — Multi-threaded Document Search and Analysis System

**Language:** C11  
**Concurrency:** POSIX threads (`pthread`)  
**Main source:** `src/main.c`  
**Executable:** `build/document_analyzer`

## Purpose

The program accepts a search keyword and one or more text files. It creates one worker thread for each input file. Each worker independently reads its assigned file, counts lines and non-overlapping keyword occurrences, records 1-based line numbers containing at least one match, and writes a separate report. The main thread joins every successfully created worker before summarizing the results.

## Build and run

From the repository root:

```bash
make -C Project_5_Document_Analyzer clean all test
./Project_5_Document_Analyzer/build/document_analyzer "IoT" \
  Project_5_Document_Analyzer/input/sample/document1.txt \
  Project_5_Document_Analyzer/input/sample/document2.txt \
  Project_5_Document_Analyzer/input/sample/document3.txt
```

Or from this project directory:

```bash
make clean all test
./build/document_analyzer "IoT" input/sample/document1.txt input/sample/document2.txt input/sample/document3.txt
```

Usage: `document_analyzer <keyword> <file1> [file2 ...]`. A non-empty keyword and at least one file are required. Up to 256 input files are supported in one run.

## Thread lifecycle

The main thread initializes a result/argument structure and calls `pthread_create()` for each valid file. It records each successful thread creation and calls `pthread_join()` for every successfully created worker before reading the worker's final result. The worker owns its counters, matching-line array and report path. Thread output order may vary because workers run concurrently.

## Search rules

- Text matching is case-insensitive for ASCII characters.
- Occurrence counts are non-overlapping.
- A matching line is counted once even if it contains the keyword multiple times.
- Line numbers are 1-based.
- A no-match result is a valid completed search and is represented in the report.
- Invalid, missing or unreadable input files are reported as failed tasks without preventing other successfully created workers from being joined.

## Reports

Each worker writes a separate report under `reports/generated/`. The report includes worker number, input file, keyword, total lines, occurrence count, matching-line count, exact matching line numbers, status and an error message when applicable. Output is written to a temporary sibling file and renamed only when complete. Input index is included in report filenames to avoid collisions when different files share a basename.

## Error handling and testing

The code handles invalid command-line arguments, long paths/keywords, memory allocation failures, thread creation/join failures, missing or unreadable input files, input read errors and report-write failures.

```bash
make -C Project_5_Document_Analyzer clean all test
```

Tests cover keyword matching, case-insensitivity, exact occurrence and line counts, multi-file worker lifecycle, no-match behavior, missing files, duplicate basenames, report naming and invalid arguments. See `documentation/` for thread architecture, file handling, matching rules, report format and testing.

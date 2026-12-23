# Project 5 - Multi-threaded Document Search and Analysis System

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Language:** C11  
**Concurrency API:** POSIX threads (pthreads)

## Purpose

The program searches one or more text files for a keyword. It creates one POSIX worker thread per input file, joins every successfully created worker, summarizes the outcome and writes a separate report for every input.

Reports contain the input path, worker number, keyword, total lines processed, non-overlapping keyword occurrence count, matching-line count, exact 1-based matching line numbers and processing status.

## Build and run

From the repository root:

```bash
make -C Project_5_Document_Analyzer clean all test
./Project_5_Document_Analyzer/build/document_analyzer "IoT" \
  Project_5_Document_Analyzer/input/sample/document1.txt \
  Project_5_Document_Analyzer/input/sample/document2.txt \
  Project_5_Document_Analyzer/input/sample/document3.txt
```

Or from the project directory:

```bash
cd Project_5_Document_Analyzer
make clean all test
./build/document_analyzer "IoT" input/sample/document1.txt input/sample/document2.txt input/sample/document3.txt
```

Usage: `document_analyzer <keyword> <file1> [file2 ...]`. A non-empty keyword and at least one file are required. Up to 256 input files are supported per run.

## Thread lifecycle

For each valid input, the main thread initializes one `DocumentResult`, creates a worker with `pthread_create()`, records whether creation succeeded, joins every created worker with `pthread_join()`, and reads the result only after successful join. Each worker owns its counters, matching-line array and unique report path.

## Search behavior

Matching is case-insensitive for ASCII text. Occurrences are non-overlapping. A line is counted once in matching-lines even if the keyword occurs several times on that line. Line numbers are 1-based. The search function treats null line/keyword pointers and empty keywords as zero matches. Before publication, each report's matching line numbers are checked to be non-zero, ascending and within the processed line count.

## Reports

Reports are written to `reports/generated/`. A sanitized basename plus input index gives each input a unique name, for example `document1_file1_report.txt`. Reports are written to a unique temporary sibling file, flushed and synchronized, then renamed only after complete output is ready.

## Error handling and tests

Invalid arguments, overlong paths/keywords, allocation failures, thread creation/join errors, missing/unreadable files, read errors and report-write errors are handled. Run `make -C Project_5_Document_Analyzer clean all test` for unit/integration coverage.

See the `documentation/` directory for thread design, line-matching rules, report format, file handling and test cases.

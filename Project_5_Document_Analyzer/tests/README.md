# Project 5 — document analyzer tests

Run from the repository root:

```bash
make -C Project_5_Document_Analyzer clean all test
```

The test target builds the application and keyword-search unit test using strict C11 warnings and links the application with `-pthread`.

Coverage includes case-insensitive and non-overlapping keyword matching, occurrence counts, matching-line counts and exact 1-based line numbers; worker creation and joining for multiple input files; no-match handling; missing/unreadable inputs; duplicate input basenames; report writing and collision handling; and invalid command-line arguments.

Tests use committed sample documents and temporary output locations where applicable. A failed worker must not prevent the main program from joining all other successfully created workers.

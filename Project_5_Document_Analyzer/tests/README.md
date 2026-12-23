# Project 5 test suite

Run from the repository root:

```bash
make -C Project_5_Document_Analyzer clean all test
```

The suite contains a keyword-search unit test and integration tests for multiple file workers, exact report counts and line numbers, case-insensitive matching, missing input, no-match behavior, duplicate input basenames, worker lifecycle messages, report-write collision handling and invalid command-line arguments.

Temporary files are created in a temporary directory and removed when the suite finishes. The tests do not modify the committed sample documents.

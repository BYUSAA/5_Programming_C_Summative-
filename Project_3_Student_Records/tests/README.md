# Project 3 test suite

The unit and integration tests run against the actual C implementation. Unit tests are compiled with the same strict compiler flags as the application. Integration tests use a temporary database path so they do not modify the sample database.

Run:

```bash
make -C Project_3_Student_Records clean all test
```

The test suite covers dynamic array growth, nested course ownership, deletion, validation, weighted average, CRUD, search/sort, analytics, file persistence, sample data and corrupt-file safety.

Test fixtures use fictional student names and IDs. Do not replace these with classmates' personal information.

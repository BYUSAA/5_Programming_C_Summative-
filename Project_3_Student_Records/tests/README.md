# Project 3 — student records tests

Run from the repository root:

```bash
make -C Project_3_Student_Records clean all test
```

The unit tests compile the actual C modules with the same strict C11 warnings as the application. Integration tests exercise the menu-driven program using temporary database/report paths so committed sample data is not overwritten.

Coverage includes dynamic student-array growth, nested course allocation, duplicate IDs and course codes, student/course CRUD, mark validation, weighted averages, manual search and sorting, analytics, save/reload, missing-file handling, malformed/truncated database rejection and atomic report publication.

The sample student names and identifiers are fictional. Do not replace test fixtures with classmates' personal data. Test results are not a substitute for demonstrating the program yourself.

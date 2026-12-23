# Project 4 test suite

Run from the repository root:

```bash
make -C Project_4_Sales_Management clean all test
```

Unit tests verify transaction storage, validation, function-pointer calculations, predicate callbacks and comparator sorting. Integration tests run the actual menu-driven program with fictional data, generate two separate reports, and verify database persistence and corrupted-file handling.

The generated reports are written under the project-local `reports/generated/` folder during tests. Runtime reports are ignored by Git.

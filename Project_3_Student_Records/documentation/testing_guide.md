# Testing guide

Run all Project 3 checks from the repository root:

```bash
make -C Project_3_Student_Records clean all test
```

## Unit coverage

`tests/unit/test_database.c` tests:
- Empty database initialization and cleanup.
- Student append and duplicate ID rejection.
- Dynamic student array growth.
- Course append and duplicate course rejection.
- Weighted average.
- Invalid finite-score boundaries.
- Student removal, count update and missing-ID behavior.

## Integration coverage

`tests/run_tests.sh` exercises:
- Student registration and duplicate rejection.
- Student update and deletion.
- Course add and marks update.
- Search and manual sorting.
- Individual performance and cohort analytics.
- Sample file load, save and reload.
- Corrupt/truncated input rejection and preservation of the original file.

## Manual demonstration

Use fictional records only. Demonstrate create/read/update/delete, course operations, search, all four sort fields, report, save/reload and invalid input. Capture actual terminal output from the Windows Surface/Ubuntu WSL session.

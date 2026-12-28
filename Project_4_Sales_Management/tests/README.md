# Project 4 — sales management tests

Run from the repository root:

```bash
make -C Project_4_Sales_Management clean all test
```

The unit and integration suites compile and execute the actual C implementation. They cover transaction storage and dynamic growth, duplicate rejection, quantity/price/date validation, CRUD, function-pointer calculations, predicate callbacks, comparator-based manual sorting, searching, report calculations and unique report creation.

Persistence tests verify save/reload and rejection of corrupt or truncated records. Reports created during tests are written under the project-local `reports/generated/` directory; runtime files are ignored by Git.

For the presentation, demonstrate a selected function-pointer calculation and a callback operation separately so the two concepts are clear.

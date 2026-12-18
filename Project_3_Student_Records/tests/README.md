# Student records tests

`make test` compiles with strict C11 warnings, runs unit coverage for duplicate detection, dynamic growth, weighted averages, allocation-safe score validation and cleanup, then runs non-interactive integration scenarios. Integration coverage includes two-student registration, student update/delete, course creation/mark update, search, manual average sorting, academic analytics, sample-data loading, save/reload and duplicate-ID rejection. All databases used by tests are placed in a temporary directory.

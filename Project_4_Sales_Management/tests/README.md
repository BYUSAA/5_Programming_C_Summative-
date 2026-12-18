# Sales management tests

`make test` compiles with strict C11 warnings and runs unit tests for dynamic insertion, duplicate protection, finite numeric validation, function-pointer calculations, predicate callbacks, comparator callbacks, sorting and date validation. Integration tests exercise transaction add/update/delete, function-pointer dispatch, amount/product callbacks, search, sorting, sales reports, sample-data loading, persistence/reload and duplicate-ID rejection. Tests use temporary database files.

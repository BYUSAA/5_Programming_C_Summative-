# Project 4 — Sales Transaction Processing and Analysis System

## Build and run

```bash
make
./build/sales_manager
```

The default database is `data/runtime/transactions.db`. To load the provided sample, copy `data/sample/transactions.txt` to that path. Set `SALES_DB_PATH` to use another file. The application loads at startup and saves when requested or on exit.

## Features

- Add, display, update and delete sales transactions.
- Unique positive transaction IDs; positive quantities; non-negative unit prices; validated `YYYY-MM-DD` calendar dates.
- Transaction totals calculated from quantity × unit price.
- Function-pointer dispatch for revenue, average transaction, highest/lowest transaction and units sold.
- Callback predicates for amount and product filtering; callback comparator functions for sorting.
- Manual linear search and bubble sorting (no `qsort()`).
- Revenue, average, high/low, units-sold and selected-product revenue summaries, displayed in the terminal and saved to a timestamped report under `reports/generated/`.
- Dynamic transaction array using checked `realloc()` and `free()`.
- Text-file persistence, malformed/duplicate row validation and zero-record-safe averages.

## Function pointers and callbacks

`sales_operation_t` describes the selected analysis operation. The menu selects an array entry and invokes it through that pointer. `transaction_predicate_t` callbacks are passed into filtering/counting routines; comparator callbacks are passed into the manual sorting routine. See `documentation/function_pointer_implementation.md` and `documentation/callback_implementation.md`.

## Tests

```bash
make clean all test
```

The unit test checks dynamic insertion, duplicate rejection, function-pointer calculation, predicate callbacks, comparator sorting, date validation and statistics. Integration tests exercise add, function-pointer execution, callback filtering, report calculations and save/reload.

## Runtime file format

`T|id|product|quantity|unit_price|total|YYYY-MM-DD`. Product text cannot contain `|`. See `documentation/data_format.md`.

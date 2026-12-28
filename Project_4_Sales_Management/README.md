# Project 4 — Sales Transaction Processing and Analysis System

**Language:** C11  
**Application:** Menu-driven terminal program  
**Main source:** `src/main.c`  
**Executable:** `build/sales_manager`

## Purpose

The application stores sales transactions containing a unique ID, product name, quantity, unit price, calculated amount and date. It supports transaction CRUD, function-pointer dispatch for sales calculations, callback-based filtering/counting, manual searching and sorting, report generation and file persistence.

## Build, test and run

From the repository root:

```bash
make -C Project_4_Sales_Management clean all test
./Project_4_Sales_Management/build/sales_manager
```

From this project directory:

```bash
make clean all test
./build/sales_manager
```

The default database path is `data/runtime/transactions.db`, relative to this project directory. Set `SALES_DB_PATH=/path/to/file` to select another database. Fictional example transactions are stored in `data/sample/transactions.txt`.

## Menu operations

| Option | Operation |
|---:|---|
| 1–4 | Add, display, update and delete transactions |
| 5 | Select and execute a sales calculation through a function pointer |
| 6 | Filter/count transactions through callback predicates |
| 7 | Search by transaction ID, product name or transaction amount |
| 8 | Manually sort by transaction ID, product or amount |
| 9 | Generate and save a sales summary report |
| 10–11 | Save transactions or reload from disk |
| 0 | Save, release memory and exit |

## Function pointers and callbacks

The sales operation type points to compatible calculation functions. Menu option 5 selects an operation from a table and invokes it through the function pointer. Callback predicates are passed to filter/count functions and are called for individual transactions. A comparator callback controls the manual sorting routine.

See `documentation/function_pointer_implementation.md` and `documentation/callback_implementation.md` for types, parameters and invocation flow.

## Dynamic memory, validation and algorithms

The transaction database is dynamically allocated and grown as needed using `realloc()`; memory is released when the database is destroyed. The code validates positive unique IDs, positive quantities, finite non-negative prices and calendar dates. Transaction totals are recalculated from quantity and unit price and checked when loading stored data.

Manual searching and sorting are implemented in the project source. The implementation does not rely on `qsort()`. Search options include exact transaction IDs, product names and total amounts; sort options include ID, product and amount ascending/descending.

## Reports and persistence

The report includes transaction count, total revenue, average value, highest/lowest transaction, total units and optional revenue for a selected product. Runtime reports are written under `reports/generated/` with unique names. Database saves use temporary files and atomic rename so a failed write does not replace the previous valid database.

## Tests and evidence

```bash
make -C Project_4_Sales_Management clean all test
```

Tests cover CRUD, invalid values and dates, function-pointer dispatch, predicate and comparator callbacks, manual search/sort, reporting, repeated report naming, persistence and corrupt-file safety. Run the application with the fictional sample transactions and capture the function-pointer/callback behavior for the demonstration.

See `documentation/` for architecture, data format, memory management, calculations, callbacks, algorithms and testing.

# Project 4 - Sales Transaction Processing and Analysis System

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Language:** C11  
**Interface:** Menu-driven command-line application

## 1. Purpose

This application manages a variable number of sales transactions. Each transaction records an ID, product, quantity, unit price, calculated total and calendar date. The system supports CRUD, search, manual sorting, function-pointer analysis, callback filtering and reporting, and text-file persistence.

The required C concepts are demonstrated directly in the running application: a function-pointer array dispatches a selected sales calculation, predicate callbacks are passed to filter/count functions, comparator callbacks control manual sorting, and the transaction list is dynamically allocated.

## 2. Build and run

From the repository root:

```bash
make -C Project_4_Sales_Management clean all test
./Project_4_Sales_Management/build/sales_manager
```

The default database is `data/runtime/transactions.db` relative to the Project 4 directory. Set `SALES_DB_PATH=/path/to/file` to select a different database. The supplied sample contains fictional transactions.

## 3. Menu operations

| Option | Operation |
|---:|---|
| 1-4 | Add, display, update and delete transactions |
| 5 | Select a sales operation through a function pointer |
| 6 | Run a callback predicate to filter/count transactions |
| 7 | Search by transaction ID, product or exact total amount |
| 8 | Manually sort by ID, product or amount ascending/descending |
| 9 | Generate a sales summary and write a timestamped report |
| 10-11 | Save database or reload from disk |
| 0 | Save, release memory and exit |

## 4. Calculations and validation

- Transaction total = quantity x unit price.
- Revenue = sum of transaction totals.
- Average transaction = revenue / transaction count (zero-safe).
- Highest/lowest transaction and total units sold are supported.
- Product revenue comparison is case-insensitive.
- Product text rejects pipe delimiters and carriage-return/newline characters so text fields cannot inject extra database rows.
- IDs and quantities must be positive.
- Unit price is finite and non-negative.
- Date must be a valid calendar date in `YYYY-MM-DD` form.
- Transaction totals are recalculated from validated inputs; loaded totals are checked against their source fields.

## 5. Function pointers and callbacks

The `sales_operation_t` type points to a calculation function taking the transaction array and its count. Menu option 5 selects an element of an operation table and invokes it through the pointer.

The `transaction_predicate_t` callback type accepts a transaction plus a context pointer. The filter/count functions call the supplied predicate for each record. The `transaction_compare_t` callback type is used by a manual bubble-sort routine to decide whether adjacent items should swap.

See the implementation notes under `documentation/`.

## 6. Reports and persistence

Reports are created in `reports/generated/` with a unique timestamp plus a random suffix. Multiple reports created within the same second do not overwrite one another. Database saves use a temporary sibling file and atomic rename, so a failed save preserves the previous database. Malformed input data fails closed. The application reports a final save failure with a non-zero exit status rather than silently returning success.

## 7. Tests and evidence

```bash
make -C Project_4_Sales_Management clean all test
```

The suite covers transactions, updates, invalid dates/prices, function-pointer dispatch, predicate and comparator callbacks, manual sorting/search, repeated report generation, save/reload and corrupt database preservation. Capture actual execution from Windows Terminal/Ubuntu WSL for your presentation.

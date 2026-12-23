# Sales Management system architecture

## Data ownership

`SalesDatabase` owns one dynamic contiguous array of `Transaction`. The count tracks initialized records; capacity tracks allocated slots. The array grows with checked `realloc()` and is released with `sales_database_free()`.

## Module boundaries

| Module | Responsibility |
|---|---|
| `main.c` | Load database and dispatch menu operations |
| `transaction_manager.c` | Array lifecycle, CRUD, transaction total |
| `sales_operations.c` | Calculation functions and function-pointer operation table |
| `callbacks.c` | Predicate callbacks, filter/count operations and comparator callbacks |
| `search.c` | Manual linear search by ID/product/amount |
| `sort.c` | Manual bubble sort using selected comparator callback |
| `analytics.c` | Human-readable report and unique report file creation |
| `storage.c` | Atomic save and validated transactional load |
| `validation.c` | IDs, product text, quantity, price and calendar date validation |
| `input.c` | Typed input helpers |
| `display.c` | Menu and table presentation |

## Operation flow

1. Load the serialized transaction database into temporary memory.
2. Validate every record; adopt the loaded array only if all records pass.
3. Present a menu and validate the selected operation.
4. Update the dynamic array or invoke the selected calculation/callback.
5. Save explicitly or automatically on normal exit.
6. Release the allocated array.

## Invariants

- Each transaction ID is positive and unique.
- Quantity is positive.
- Unit price is finite and non-negative.
- Date is a real calendar date in ISO format.
- `total_amount == quantity * unit_price` within the same computed representation.
- `count <= capacity`.

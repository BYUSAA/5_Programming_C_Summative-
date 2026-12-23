# Testing guide

Run:

```bash
make -C Project_4_Sales_Management clean all test
```

## Unit coverage

The unit suite verifies:
- Dynamic append and duplicate transaction IDs.
- Total calculation and zero-safe statistics.
- Function-pointer selection/callable calculations.
- Predicate callback filtering/counting.
- Comparator callbacks and sorting.
- Date validation and invalid numeric values.

## Integration coverage

The end-to-end script uses fictional transactions to test:
- Add, display, update and delete.
- Function-pointer operation dispatch.
- Callback filtering by amount and product.
- Search and manual sorting.
- Two report generations in rapid succession with distinct filenames.
- Save/reload persistence.
- Duplicate ID rejection.
- Corrupt/truncated database fail-closed behavior.

## Presentation evidence

Capture the running program showing one example of each key concept: function-pointer operation selection, callback filtering, callback comparator sorting, report output and save/reload. Explain the actual pointer types and where the callbacks are invoked.

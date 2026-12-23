# Function-pointer implementation

## Type definition

`sales_operation_t` is a pointer to a function with the signature:

`double operation(const Transaction *items, size_t count)`

## Operation table

The sales-operation menu creates an array of compatible function pointers:

- `calculate_total_revenue`
- `calculate_average_transaction`
- `calculate_highest_transaction`
- `calculate_lowest_transaction`
- `calculate_total_units`

The user selects an index. The program validates the index and invokes the chosen function through the corresponding pointer. This is runtime dispatch; the menu does not contain a separate hard-coded call for each result.

## Why this matters

All functions share one signature, so the same menu logic can call different calculations without changing its control flow. Adding a compatible operation requires adding the implementation, a label and its pointer to the table.

## Edge cases

An empty transaction list returns zero for average, high/low and totals. The menu rejects an out-of-range operation.

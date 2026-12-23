# Dynamic memory management

`SalesDatabase.items` is a pointer to a dynamically allocated array of `Transaction`.

- Initial capacity is zero.
- The first append allocates a small initial capacity.
- When count reaches capacity, the array grows geometrically with `realloc()`.
- Capacity multiplication is checked for overflow.
- The result of `realloc()` is stored in a temporary pointer; the original database pointer is changed only after success.
- A failed growth leaves all existing transactions intact.
- `sales_database_free()` frees the array and resets pointer/count/capacity.

Transactions have fixed-size fields and no nested dynamic arrays, so swapping or shifting a transaction does not require separate pointer ownership operations.

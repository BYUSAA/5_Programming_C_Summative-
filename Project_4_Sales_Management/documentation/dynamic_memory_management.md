# Dynamic memory management

The transaction list grows through `realloc()` as the number of records increases. The resized pointer is checked before replacing the existing pointer, capacity multiplication is checked for overflow, and `sales_database_free()` releases the array. Allocation failure rejects the insertion without losing prior records.

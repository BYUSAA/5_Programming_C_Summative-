# Dynamic memory management

Student storage uses `realloc()` to grow the unknown-length database; per-student course arrays also grow with `realloc()`. Initial allocations occur on first insertion. Capacity growth is checked for overflow and allocation failure. `database_free()` frees every nested course allocation and then the database array. Student structures are moved by value while their course pointers remain owned by exactly one array element.

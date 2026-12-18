# Pointer usage

The application uses pointers to find and update students, to access course arrays, and to transfer dynamically owned student data into the database. `database_find_by_id()` returns a pointer to an existing element; callers check for `NULL` before dereferencing. Reallocation results are first stored in temporary pointers so a failed `realloc()` does not lose the original allocation.

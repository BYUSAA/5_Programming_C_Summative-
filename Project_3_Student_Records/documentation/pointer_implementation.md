# Pointer implementation

Pointers are used for ownership, efficient lookup and in-place updates.

- `StudentDatabase.students` points to the allocated array of student structures.
- `Student.courses` points to the course array owned by that student.
- `database_find_by_id()` returns a pointer to a stored student or NULL.
- `student_append_course()` receives a pointer to the owning student and a const pointer to the course value to append.
- Analytics and display functions that do not mutate data receive const pointers.
- CRUD functions that update records receive a mutable database pointer.

## Ownership transfer

`database_append()` copies a temporary student into the database array. On success it clears the temporary student's nested course pointer/count/capacity so that there is one clear owner. On failure the caller still owns the temporary data and must release it.

`database_free()` walks all stored students, frees each course array, then frees the student array and resets the database to an empty state.

## Failure checks

Every dynamic allocation result is checked before updating the owning pointer. The result of `realloc()` is first stored in a temporary pointer; the original pointer is replaced only after success.

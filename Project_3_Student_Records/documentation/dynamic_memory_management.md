# Dynamic memory management

## Allocation strategy

The application does not know the number of students or courses in advance.

- The student array starts with capacity 4 and doubles when full.
- Each student's course array starts with capacity 2 and doubles when full.
- `malloc()` is used by test/support paths where a standalone dynamic record is required; `realloc()` grows or compacts the main arrays.
- `free()` releases removed student courses, all course arrays during shutdown, and the owning student array.

## Safe growth

The code checks capacity multiplication for overflow before allocating. It stores the `realloc()` result in a temporary pointer. If allocation fails, the original allocation remains valid and count/capacity are not changed.

## Safe deletion and shrink

Deleting a student first frees that student's nested course array, shifts subsequent student structures down, decrements count and clears the now-unused last slot. It then:
- Frees the student array and resets capacity to zero when no records remain.
- Otherwise attempts to shrink the allocation to the new count with `realloc()`.
- If shrinking fails, it retains the existing valid pointer and old capacity; the deletion is still complete.

## Shutdown

`database_free()` frees each nested `courses` pointer before freeing `students`. It then resets the database. This order prevents nested allocations from being leaked.

## Verification

The database unit tests exercise student-array growth, course-array growth, deletion, duplicate handling, weighted average and final cleanup. The project also runs under AddressSanitizer and UndefinedBehaviorSanitizer in CI.

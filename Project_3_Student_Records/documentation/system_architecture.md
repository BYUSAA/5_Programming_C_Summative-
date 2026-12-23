# Student Records system architecture

## Main data ownership

`StudentDatabase` owns a contiguous dynamic array of `Student` records. Each student owns a separate dynamic array of `Course` records. The database is the root owner; temporary student records transfer ownership only after `database_append()` succeeds.

## Modules

| Module | Responsibility |
|---|---|
| `main.c` | Load database, menu dispatch, save/cleanup on exit |
| `student_manager.c` | Database lifecycle, student CRUD and student-level memory ownership |
| `course_manager.c` | Course registration, marks updates and per-student performance |
| `search.c` | Manual ID/name/programme search |
| `sort.c` | Manual bubble sort by supported fields |
| `analytics.c` | Weighted academic analytics and report generation |
| `storage.c` | Serialized file save/load with atomic replacement |
| `validation.c` | Text, ID, year and numeric mark validation |
| `input.c` | Safe typed input helpers |
| `display.c` | Main menu and user-facing presentation |

## Lifecycle

1. Initialize an empty database.
2. Load a saved file into a temporary database and adopt it only if the entire file is valid.
3. Process menu requests and validate data before mutation.
4. Use dynamic arrays to store an unknown number of students and per-student courses.
5. Save on explicit request and on normal exit.
6. Release nested course arrays and the student array.

## Important invariants

- `count <= capacity` for the student array and every course array.
- Every stored student has a positive unique ID.
- Every course has a unique code within its owning student.
- Every stored mark is finite and satisfies `0 <= marks <= maximum_marks`, with maximum greater than zero.
- A successful load replaces the current database as one transaction; a failed load leaves existing data intact.

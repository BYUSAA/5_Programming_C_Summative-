# Project 3 — Student Academic Records and Performance Analytics System

**Language:** C11  
**Application:** Menu-driven terminal program  
**Main source:** `src/main.c`  
**Executable:** `build/student_records`

## Purpose

The application manages an expandable collection of students and each student's course records. It supports student registration, listing, detailed viewing, updates, deletion, course registration, mark updates, searching, sorting, academic performance analysis and file persistence.

## Build, test and run

From the repository root:

```bash
make -C Project_3_Student_Records clean all test
./Project_3_Student_Records/build/student_records
```

From this project directory:

```bash
make clean all test
./build/student_records
```

The default database path is `data/runtime/students.db`, relative to the project directory. Set `STUDENT_DB_PATH=/path/to/file` to use another database. The committed fixtures are under `data/sample/`.

## Menu operations

| Option | Operation |
|---:|---|
| 1–5 | Register, display all, view one, update and delete students |
| 6–8 | Add course, update course marks and display academic performance |
| 9 | Search by student ID, first name, last name or programme |
| 10 | Manually sort by ID, name, average or programme |
| 11 | Generate academic performance analytics and save a report |
| 12–13 | Save records or reload the saved database |
| 0 | Save, release allocated memory and exit |

## Structures and memory ownership

A database owns a dynamically resized array of `Student` structures. Each student owns a separate dynamically resized array of `Course` structures. The implementation checks allocations, uses `realloc()` when growing the arrays, frees nested course arrays when deleting students, and releases all owned allocations when the database is destroyed.

Pointers are used to access and update database, student and course records. See `documentation/structure_definitions.md`, `documentation/pointer_implementation.md` and `documentation/dynamic_memory_management.md`.

## Academic rules and analytics

- Student IDs must be positive and unique.
- Course codes are unique within a student's record.
- Marks must be finite and between zero and the positive maximum mark.
- Year of study is validated from 1 through 8.
- A course passes at 50% or more of its maximum mark.
- A student's average is weighted by the sum of obtained marks divided by the sum of maximum marks, multiplied by 100.
- The report includes student/course totals, overall weighted average, highest and lowest student averages, pass/fail counts, average by course and students per programme.

Reports are saved by default to `reports/generated/academic_report.txt`. Set `STUDENT_REPORT_PATH` to choose another path. The database and academic report are published through temporary files and renamed only after a complete write.

## Search, sort and persistence

Search and sorting are implemented in project source rather than delegated to `qsort()`. The program supports ID/name/programme search and ID/name/average/programme ordering. Database loading validates serialized records and reconstructs nested allocations; malformed data does not silently replace valid in-memory records.

## Tests and evidence

```bash
make -C Project_3_Student_Records clean all test
```

The unit and integration suites cover dynamic array growth, course ownership, duplicate rejection, CRUD, validation, weighted averages, search/sort, report generation, save/reload and corrupt/truncated-file handling. Test fixtures use fictional records.

See `documentation/` for the data format, algorithms, memory ownership, file handling, calculations and testing. Project screenshots are stored in `screenshots/`.

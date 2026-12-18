# Project 3 — Student Academic Records and Performance Analytics System

## Build and run

```bash
make
./build/student_records
```

The default database is `data/runtime/students.db`. To start with the supplied records, copy `data/sample/students.txt` to that path first; it contains both student rows and their course rows. `data/sample/courses.txt` is a human-readable course catalogue example, not a separate import file. Alternatively set `STUDENT_DB_PATH=/path/to/database`. The program saves on explicit Save and on exit; it also loads a saved database on startup.

## Features

- Register, list, view, update and delete student records.
- Add courses and update marks for each student.
- Unique positive student IDs and unique course codes per student.
- Manual linear search by ID, first/last name and programme.
- Manual bubble sort by ID, name, average (descending) and programme; no `qsort()`.
- Weighted academic average using each course's obtained and maximum marks.
- Pass/fail threshold of 50%; total students/courses, overall average, highest/lowest average, average per course and students per programme.
- Text-file persistence with transactional loading: malformed files do not replace the current in-memory database.
- Dynamic student/course arrays using checked `realloc()` and explicit `free()` ownership.

## Data model and memory ownership

`StudentDatabase` owns a dynamic array of `Student`. Each `Student` owns a dynamic array of `Course`. `database_append()` transfers the course pointer into the database and clears the temporary owner. `database_free()` frees every nested course list before freeing the student array. Failed `realloc()` calls leave the previous allocation intact.

## Tests

```bash
make clean all test
```

The unit test covers duplicate detection, course growth, weighted average, student-array growth, finite-score validation and cleanup. Integration tests exercise student registration/update/deletion, course creation and mark updates, search, sorting, analytics, sample-data loading, save/reload and duplicate-ID rejection. Add the manual evidence still listed in `docs/evidence_index.md` before demonstration.

## Runtime file format

Student rows: `S|id|first|last|programme|year|course_count`; the following course rows: `C|code|name|marks|max_marks`. User text rejects `|` and newlines so the record format remains parseable. See `documentation/data_format.md`.

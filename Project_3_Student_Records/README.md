# Project 3 - Student Academic Records and Performance Analytics System

**Student:** Byusa M Martin De Poles  
**Student ID:** 811201785  
**Language:** C11  
**Interface:** Menu-driven command-line application

## 1. Purpose

The Student Records application stores student identity and programme details together with a variable number of course results. Users can register, view, update and delete students; add courses and update marks; search and sort the data; generate academic analytics; and save/reload the database.

It demonstrates structures, pointers, nested dynamic allocation, checked `malloc/realloc/free`, manual algorithms and persistent file handling.

## 2. Build and run

From the repository root:

```bash
make -C Project_3_Student_Records clean all test
./Project_3_Student_Records/build/student_records
```

The default database is `data/runtime/students.db` relative to the Project 3 directory. Set `STUDENT_DB_PATH=/path/to/file` to select another database. The supplied fictional sample includes student and course records in `data/sample/students.txt`.

## 3. Menu operations

| Option | Operation |
|---:|---|
| 1-5 | Register, list, view, update and delete students |
| 6-8 | Add a course, update marks and view student performance |
| 9 | Search by ID, first name, last name or programme |
| 10 | Manually sort by ID, name, academic average or programme |
| 11 | Generate academic analytics |
| 12-13 | Save database or reload saved data |
| 0 | Save, release dynamic memory and exit |

## 4. Data and academic rules

- Student IDs must be positive and unique.
- Course codes are unique within a student's record.
- Marks must be finite, at least zero, and no greater than a positive maximum.
- Years of study are validated from 1 through 8.
- A course percentage of at least 50% is a pass.
- A student's overall average is weighted by maximum course marks, not a simple average of course percentages.

See [academic calculations](documentation/academic_calculations.md) for formulas.

## 5. Dynamic memory

`StudentDatabase` owns a dynamically resized array of `Student`. Each `Student` owns its own dynamically resized `Course` array. Adding grows capacity with checked `realloc()`; deleting a student releases its nested course array and attempts to shrink the student array with `realloc()`. If shrinking fails, the existing allocation remains valid and the deletion still succeeds. `database_free()` releases all nested arrays and resets the database.

## 6. Persistent storage

The application writes a complete new database to a unique temporary file in the destination directory, flushes it, synchronizes it, closes it and atomically renames it over the old file. A failed save leaves the previous valid database untouched. Loading occurs into a separate temporary database; malformed or truncated records do not replace the current in-memory data. The main program fails closed if the saved database is corrupt rather than silently replacing it with an empty one. Academic reports are also written to a temporary sibling file and atomically renamed only when complete. Set `STUDENT_REPORT_PATH=/path/to/report.txt` to choose the report destination; a failed report write is reported without truncating an existing report.

## 7. Tests and evidence

```bash
make -C Project_3_Student_Records clean all test
```

Unit and integration coverage includes database growth, course growth, duplicate IDs/course codes, weighted averages, finite-score validation, CRUD, searching, sorting, academic reports, sample loading, corrupted-file handling and save/reload. Capture your actual menu and report execution from Windows Terminal/Ubuntu WSL for the presentation.

See [testing guide](documentation/testing_guide.md), [data format](documentation/data_format.md) and [memory ownership](documentation/dynamic_memory_management.md).

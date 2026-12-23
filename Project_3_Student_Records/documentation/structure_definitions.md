# Structure definitions

The public definitions are in `include/student.h`.

## Course

| Field | Type | Meaning |
|---|---|---|
| `code` | fixed char array | Unique course identifier within a student |
| `name` | fixed char array | Human-readable course name |
| `marks` | double | Marks obtained |
| `maximum_marks` | double | Maximum available marks; must be positive |

## Student

A `Student` contains positive integer ID, first name, last name, programme, year of study, pointer to a dynamic array of `Course`, current course count and course capacity. The `courses` pointer is owned by that student while the student is stored in the database.

## StudentDatabase

A `StudentDatabase` contains the pointer to a dynamic `Student` array, current count and allocated capacity. It owns each student record and, transitively, each nested course array.

## Design decisions

Text fields are fixed-size arrays to bound memory usage and simplify safe serialization. Variable record counts are represented by pointer/count/capacity triples and grow only when needed. These definitions avoid hard-coded limits on the number of students or courses while keeping each text field bounded.

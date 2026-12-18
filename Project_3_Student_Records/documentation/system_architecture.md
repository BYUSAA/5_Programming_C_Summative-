# System architecture

The program separates the interactive menu (`main.c`), validated input, student/course operations, manual search/sort, analytics and text-file persistence. `StudentDatabase` owns a dynamically resized array of `Student`; each `Student` owns a dynamically resized array of `Course`. Ownership transfers into the database when a student is appended. `database_free()` releases each course array and then the student array.

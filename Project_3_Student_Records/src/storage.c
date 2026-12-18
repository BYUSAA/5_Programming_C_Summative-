#include "storage.h"
#include <errno.h>
#include "validation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

bool storage_save(const StudentDatabase *database, const char *path)
{
    FILE *stream;
    size_t i, j;
    (void)mkdir("data", 0755);
    (void)mkdir("data/runtime", 0755);
    stream = fopen(path, "w");
    if (stream == NULL) { perror("Could not open student database for writing"); return false; }
    for (i = 0; i < database->count; i++) {
        const Student *student = &database->students[i];
        if (fprintf(stream, "S|%d|%s|%s|%s|%d|%zu\n", student->id, student->first_name,
                    student->last_name, student->programme, student->year_of_study,
                    student->course_count) < 0) goto write_error;
        for (j = 0; j < student->course_count; j++) {
            const Course *course = &student->courses[j];
            if (fprintf(stream, "C|%s|%s|%.17g|%.17g\n", course->code, course->name,
                        course->marks, course->maximum_marks) < 0) goto write_error;
        }
    }
    if (fclose(stream) != 0) { perror("Could not close student database"); return false; }
    printf("Saved %zu student record(s) to %s.\n", database->count, path);
    return true;
write_error:
    perror("Could not write student database");
    fclose(stream);
    return false;
}

bool storage_load(StudentDatabase *database, const char *path)
{
    FILE *stream = fopen(path, "r");
    StudentDatabase loaded;
    char line[512];
    if (stream == NULL) {
        if (errno == ENOENT) { printf("No saved database at %s; starting empty.\n", path); return true; }
        perror("Could not open student database");
        return false;
    }
    database_init(&loaded);
    while (fgets(line, sizeof(line), stream) != NULL) {
        Student student = {0};
        int consumed = 0;
        unsigned long long course_count;
        if (line[0] != 'S' || sscanf(line, "S|%d|%31[^|]|%31[^|]|%63[^|]|%d|%llu%n",
                &student.id, student.first_name, student.last_name, student.programme,
                &student.year_of_study, &course_count, &consumed) != 6 ||
                (line[consumed] != '\n' && line[consumed] != '\0') ||
                student.id <= 0 || !validation_year(student.year_of_study) ||
                !validation_text(student.first_name) || !validation_text(student.last_name) ||
                !validation_text(student.programme) || course_count > 10000ULL) {
            fprintf(stderr, "Invalid student record in %s.\n", path);
            goto load_error;
        }
        if (!database_append(&loaded, &student)) goto load_error;
        Student *stored = &loaded.students[loaded.count - 1];
        for (unsigned long long c = 0; c < course_count; c++) {
            Course course = {0};
            consumed = 0;
            if (fgets(line, sizeof(line), stream) == NULL || line[0] != 'C' ||
                sscanf(line, "C|%15[^|]|%63[^|]|%lf|%lf%n", course.code, course.name,
                       &course.marks, &course.maximum_marks, &consumed) != 4 ||
                (line[consumed] != '\n' && line[consumed] != '\0') ||
                !validation_text(course.code) || !validation_text(course.name) ||
                !validation_marks(course.marks, course.maximum_marks) ||
                !student_append_course(stored, &course)) {
                fprintf(stderr, "Invalid course record in %s.\n", path);
                goto load_error;
            }
        }
    }
    if (ferror(stream)) { perror("Could not read student database"); goto load_error; }
    fclose(stream);
    database_free(database);
    *database = loaded;
    printf("Loaded %zu student record(s) from %s.\n", database->count, path);
    return true;
load_error:
    fclose(stream);
    database_free(&loaded);
    return false;
}

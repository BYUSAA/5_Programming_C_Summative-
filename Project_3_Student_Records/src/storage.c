#define _POSIX_C_SOURCE 200809L
#include "storage.h"
#include "validation.h"
#include <errno.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdbool.h>

/* Use a sibling temporary file so a failed save never truncates the last good database. */
bool storage_save(const StudentDatabase *database, const char *path)
{
    FILE *stream = NULL;
    int descriptor = -1;
    char *temporary_path = NULL;
    size_t path_length, i, j;
    bool success = false;

    if (database == NULL || path == NULL || path[0] == '\0') {
        fprintf(stderr, "Invalid student database or destination path.\n");
        return false;
    }

    (void)mkdir("data", 0755);
    (void)mkdir("data/runtime", 0755);
    path_length = strlen(path);
    if (path_length > SIZE_MAX - sizeof(".tmp.XXXXXX")) {
        fprintf(stderr, "Student database path is too long.\n");
        return false;
    }
    temporary_path = malloc(path_length + sizeof(".tmp.XXXXXX"));
    if (temporary_path == NULL) {
        perror("Could not allocate temporary student database path");
        return false;
    }
    (void)snprintf(temporary_path, path_length + sizeof(".tmp.XXXXXX"),
                   "%s.tmp.XXXXXX", path);

    descriptor = mkstemp(temporary_path);
    if (descriptor < 0) {
        perror("Could not create temporary student database");
        goto cleanup;
    }
    stream = fdopen(descriptor, "w");
    if (stream == NULL) {
        perror("Could not open temporary student database stream");
        goto cleanup;
    }
    descriptor = -1;

    for (i = 0; i < database->count; i++) {
        const Student *student = &database->students[i];
        if (fprintf(stream, "S|%d|%s|%s|%s|%d|%zu\n",
                    student->id, student->first_name, student->last_name,
                    student->programme, student->year_of_study,
                    student->course_count) < 0)
            goto write_error;
        for (j = 0; j < student->course_count; j++) {
            const Course *course = &student->courses[j];
            if (fprintf(stream, "C|%s|%s|%.17g|%.17g\n",
                        course->code, course->name, course->marks,
                        course->maximum_marks) < 0)
                goto write_error;
        }
    }

    if (fflush(stream) != 0 || fsync(fileno(stream)) != 0)
        goto write_error;
    if (fclose(stream) != 0) {
        stream = NULL;
        perror("Could not close temporary student database");
        goto cleanup;
    }
    stream = NULL;

    if (rename(temporary_path, path) != 0) {
        perror("Could not atomically replace student database");
        goto cleanup;
    }
    printf("Saved %zu student record(s) to %s.\n", database->count, path);
    success = true;
    goto cleanup;

write_error:
    perror("Could not write temporary student database");

cleanup:
    if (stream != NULL)
        (void)fclose(stream);
    if (descriptor >= 0)
        (void)close(descriptor);
    if (!success && temporary_path != NULL)
        (void)unlink(temporary_path);
    free(temporary_path);
    return success;
}

/* Reject truncated records; valid serialized records are shorter than this buffer. */
static bool read_complete_record_line(FILE *stream, char *line, size_t capacity)
{
    size_t length;
    if (fgets(line, (int)capacity, stream) == NULL)
        return false;
    length = strlen(line);
    if (length == 0 || (line[length - 1] != '\n' && !feof(stream))) {
        errno = EOVERFLOW;
        return false;
    }
    return true;
}

bool storage_load(StudentDatabase *database, const char *path)
{
    FILE *stream;
    StudentDatabase loaded;
    char line[512];

    if (database == NULL || path == NULL || path[0] == '\0') {
        fprintf(stderr, "Invalid student database or source path.\n");
        return false;
    }
    stream = fopen(path, "r");
    if (stream == NULL) {
        if (errno == ENOENT) {
            printf("No saved database at %s; starting empty.\n", path);
            return true;
        }
        perror("Could not open student database");
        return false;
    }

    database_init(&loaded);
    while (true) {
        errno = 0;
        if (!read_complete_record_line(stream, line, sizeof(line))) {
            if (errno == EOVERFLOW || ferror(stream)) {
                fprintf(stderr, "Truncated or unreadable student database record in %s.\n", path);
                goto load_error;
            }
            break;
        }
        Student student = {0};
        Student *stored;
        int consumed = 0;
        unsigned long long course_count;

        if (line[0] != 'S' ||
            sscanf(line, "S|%d|%31[^|]|%31[^|]|%63[^|]|%d|%llu%n",
                   &student.id, student.first_name, student.last_name,
                   student.programme, &student.year_of_study,
                   &course_count, &consumed) != 6 ||
            (line[consumed] != '\n' && line[consumed] != '\0') ||
            student.id <= 0 || !validation_year(student.year_of_study) ||
            !validation_text(student.first_name) ||
            !validation_text(student.last_name) ||
            !validation_text(student.programme) ||
            course_count > 10000ULL) {
            fprintf(stderr, "Invalid or truncated student record in %s.\n", path);
            goto load_error;
        }

        if (!database_append(&loaded, &student)) {
            fprintf(stderr, "Duplicate student ID or memory allocation failure in %s.\n", path);
            goto load_error;
        }
        stored = &loaded.students[loaded.count - 1];

        for (unsigned long long course_index = 0;
             course_index < course_count; course_index++) {
            Course course = {0};
            consumed = 0;
            if (!read_complete_record_line(stream, line, sizeof(line)) ||
                line[0] != 'C' ||
                sscanf(line, "C|%15[^|]|%63[^|]|%lf|%lf%n",
                       course.code, course.name, &course.marks,
                       &course.maximum_marks, &consumed) != 4 ||
                (line[consumed] != '\n' && line[consumed] != '\0') ||
                !validation_text(course.code) ||
                !validation_text(course.name) ||
                !validation_marks(course.marks, course.maximum_marks) ||
                !student_append_course(stored, &course)) {
                fprintf(stderr, "Invalid, duplicate or truncated course record in %s.\n", path);
                goto load_error;
            }
        }
    }

    if (ferror(stream)) {
        perror("Could not read student database");
        goto load_error;
    }
    if (fclose(stream) != 0) {
        perror("Could not close student database");
        database_free(&loaded);
        return false;
    }

    database_free(database);
    *database = loaded;
    printf("Loaded %zu student record(s) from %s.\n", database->count, path);
    return true;

load_error:
    fclose(stream);
    database_free(&loaded);
    return false;
}

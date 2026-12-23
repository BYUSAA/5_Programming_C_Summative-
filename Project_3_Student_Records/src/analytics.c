#define _POSIX_C_SOURCE 200809L
#include "analytics.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void write_summary(FILE *stream, const StudentDatabase *database)
{
    size_t i, j, k, total_courses = 0, pass = 0, fail = 0;
    double obtained = 0.0, maximum = 0.0;
    const Student *highest = NULL, *lowest = NULL;

    fprintf(stream, "STUDENT ACADEMIC PERFORMANCE REPORT\n");
    fprintf(stream, "Registered students: %zu\n", database->count);

    for (i = 0; i < database->count; i++) {
        const Student *student = &database->students[i];
        double average = student_average(student);

        total_courses += student->course_count;
        for (j = 0; j < student->course_count; j++) {
            obtained += student->courses[j].marks;
            maximum += student->courses[j].maximum_marks;
        }

        if (average >= 0.0) {
            if (average >= 50.0)
                pass++;
            else
                fail++;
            if (highest == NULL || average > student_average(highest))
                highest = student;
            if (lowest == NULL || average < student_average(lowest))
                lowest = student;
        }
    }

    fprintf(stream, "Total registered courses: %zu\n", total_courses);
    if (maximum > 0.0)
        fprintf(stream, "Overall weighted average: %.2f%%\n", obtained * 100.0 / maximum);
    else
        fprintf(stream, "Overall weighted average: N/A (no marks recorded)\n");

    fprintf(stream, "Students passing (average >= 50%%): %zu\n", pass);
    fprintf(stream, "Students failing (average < 50%%): %zu\n", fail);

    if (highest != NULL) {
        fprintf(stream, "Highest average: %s %s (ID %d) - %.2f%%\n",
                highest->first_name, highest->last_name, highest->id,
                student_average(highest));
    } else {
        fprintf(stream, "Highest average: N/A\n");
    }

    if (lowest != NULL) {
        fprintf(stream, "Lowest average: %s %s (ID %d) - %.2f%%\n",
                lowest->first_name, lowest->last_name, lowest->id,
                student_average(lowest));
    } else {
        fprintf(stream, "Lowest average: N/A\n");
    }

    fprintf(stream, "\nAVERAGE PERFORMANCE PER COURSE\n");
    for (i = 0; i < database->count; i++) {
        for (j = 0; j < database->students[i].course_count; j++) {
            const Course *course = &database->students[i].courses[j];
            double course_obtained = 0.0, course_maximum = 0.0;
            bool already_seen = false;

            for (k = 0; k < i && !already_seen; k++) {
                size_t m;
                for (m = 0; m < database->students[k].course_count; m++) {
                    if (strcmp(database->students[k].courses[m].code,
                               course->code) == 0) {
                        already_seen = true;
                        break;
                    }
                }
            }
            for (k = 0; k < j && !already_seen; k++) {
                if (strcmp(database->students[i].courses[k].code,
                           course->code) == 0)
                    already_seen = true;
            }
            if (already_seen)
                continue;

            for (k = 0; k < database->count; k++) {
                size_t m;
                for (m = 0; m < database->students[k].course_count; m++) {
                    const Course *candidate = &database->students[k].courses[m];
                    if (strcmp(candidate->code, course->code) == 0) {
                        course_obtained += candidate->marks;
                        course_maximum += candidate->maximum_marks;
                    }
                }
            }
            if (course_maximum > 0.0) {
                fprintf(stream, "%s - %s: %.2f%%\n", course->code,
                        course->name, course_obtained * 100.0 / course_maximum);
            }
        }
    }

    fprintf(stream, "\nSTUDENTS PER PROGRAMME\n");
    for (i = 0; i < database->count; i++) {
        size_t count = 0;
        bool seen = false;

        for (j = 0; j < i; j++) {
            if (strcmp(database->students[j].programme,
                       database->students[i].programme) == 0) {
                seen = true;
                break;
            }
        }
        if (seen)
            continue;

        for (j = 0; j < database->count; j++) {
            if (strcmp(database->students[j].programme,
                       database->students[i].programme) == 0)
                count++;
        }
        fprintf(stream, "%s: %zu\n", database->students[i].programme, count);
    }
}

bool analytics_write_report(const StudentDatabase *database, const char *path)
{
    FILE *stream = NULL;
    char *temporary_path = NULL;
    size_t path_length;
    int descriptor = -1;
    bool success = false;

    if (database == NULL || path == NULL || path[0] == '\0') {
        fprintf(stderr, "Invalid academic report database or path.\n");
        return false;
    }

    (void)mkdir("reports", 0755);
    (void)mkdir("reports/generated", 0755);
    path_length = strlen(path);
    if (path_length > SIZE_MAX - sizeof(".tmp.XXXXXX")) {
        fprintf(stderr, "Academic report path is too long.\n");
        return false;
    }

    temporary_path = malloc(path_length + sizeof(".tmp.XXXXXX"));
    if (temporary_path == NULL) {
        perror("Could not allocate academic report path");
        return false;
    }
    (void)snprintf(temporary_path, path_length + sizeof(".tmp.XXXXXX"),
                   "%s.tmp.XXXXXX", path);

    descriptor = mkstemp(temporary_path);
    if (descriptor < 0) {
        perror("Could not create temporary academic report");
        goto cleanup;
    }
    stream = fdopen(descriptor, "w");
    if (stream == NULL) {
        perror("Could not open academic report stream");
        goto cleanup;
    }
    descriptor = -1;

    write_summary(stream, database);
    if (ferror(stream) || fflush(stream) != 0 || fsync(fileno(stream)) != 0) {
        perror("Could not write academic report");
        goto cleanup;
    }
    if (fclose(stream) != 0) {
        stream = NULL;
        perror("Could not close academic report");
        goto cleanup;
    }
    stream = NULL;

    if (rename(temporary_path, path) != 0) {
        perror("Could not atomically publish academic report");
        goto cleanup;
    }

    success = true;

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

void analytics_display_report(const StudentDatabase *database)
{
    const char *path = getenv("STUDENT_REPORT_PATH");

    if (database == NULL) {
        fprintf(stderr, "Cannot display an empty student database pointer.\n");
        return;
    }

    write_summary(stdout, database);
    if (path == NULL || path[0] == '\0')
        path = "reports/generated/academic_report.txt";

    if (analytics_write_report(database, path)) {
        printf("\nReport saved to %s\n", path);
    } else {
        fprintf(stderr, "\nAcademic report could not be saved; displayed results remain available above.\n");
    }
}

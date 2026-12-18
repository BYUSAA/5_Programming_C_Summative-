#include "analytics.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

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
            if (average >= 50.0) pass++; else fail++;
            if (highest == NULL || average > student_average(highest)) highest = student;
            if (lowest == NULL || average < student_average(lowest)) lowest = student;
        }
    }
    fprintf(stream, "Total registered courses: %zu\n", total_courses);
    if (maximum > 0.0) fprintf(stream, "Overall weighted average: %.2f%%\n", obtained * 100.0 / maximum);
    else fprintf(stream, "Overall weighted average: N/A (no marks recorded)\n");
    fprintf(stream, "Students passing (average >= 50%%): %zu\n", pass);
    fprintf(stream, "Students failing (average < 50%%): %zu\n", fail);
    if (highest != NULL) fprintf(stream, "Highest average: %s %s (ID %d) - %.2f%%\n", highest->first_name, highest->last_name, highest->id, student_average(highest));
    else fprintf(stream, "Highest average: N/A\n");
    if (lowest != NULL) fprintf(stream, "Lowest average: %s %s (ID %d) - %.2f%%\n", lowest->first_name, lowest->last_name, lowest->id, student_average(lowest));
    else fprintf(stream, "Lowest average: N/A\n");

    fprintf(stream, "\nAVERAGE PERFORMANCE PER COURSE\n");
    for (i = 0; i < database->count; i++) {
        for (j = 0; j < database->students[i].course_count; j++) {
            const Course *course = &database->students[i].courses[j];
            double course_obtained = 0.0, course_maximum = 0.0;
            bool already_seen = false;
            for (k = 0; k < i && !already_seen; k++) {
                size_t m;
                for (m = 0; m < database->students[k].course_count; m++)
                    if (strcmp(database->students[k].courses[m].code, course->code) == 0) already_seen = true;
            }
            for (k = 0; k < j && !already_seen; k++)
                if (strcmp(database->students[i].courses[k].code, course->code) == 0) already_seen = true;
            if (already_seen) continue;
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
            if (course_maximum > 0.0)
                fprintf(stream, "%s - %s: %.2f%%\n", course->code, course->name, course_obtained * 100.0 / course_maximum);
        }
    }

    fprintf(stream, "\nSTUDENTS PER PROGRAMME\n");
    for (i = 0; i < database->count; i++) {
        size_t count = 0;
        bool seen = false;
        for (j = 0; j < i; j++) if (strcmp(database->students[j].programme, database->students[i].programme) == 0) seen = true;
        if (seen) continue;
        for (j = 0; j < database->count; j++)
            if (strcmp(database->students[j].programme, database->students[i].programme) == 0) count++;
        fprintf(stream, "%s: %zu\n", database->students[i].programme, count);
    }
}

bool analytics_write_report(const StudentDatabase *database, const char *path)
{
    FILE *stream;
    (void)mkdir("reports", 0755);
    (void)mkdir("reports/generated", 0755);
    stream = fopen(path, "w");
    if (stream == NULL) {
        perror("Could not create academic report");
        return false;
    }
    write_summary(stream, database);
    if (fclose(stream) != 0) {
        perror("Could not finish academic report");
        return false;
    }
    return true;
}

void analytics_display_report(const StudentDatabase *database)
{
    write_summary(stdout, database);
    if (analytics_write_report(database, "reports/generated/academic_report.txt"))
        printf("\nReport saved to reports/generated/academic_report.txt\n");
}

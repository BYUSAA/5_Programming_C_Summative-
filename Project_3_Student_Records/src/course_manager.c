#include "course_manager.h"
#include "input.h"
#include "validation.h"
#include <stdio.h>
#include <string.h>

void course_add_interactive(StudentDatabase *database)
{
    int id;
    Student *student;
    Course course = {0};
    if (!input_read_int("Student ID: ", &id)) return;
    student = database_find_by_id(database, id);
    if (student == NULL) { printf("Student not found.\n"); return; }
    if (!input_read_text("Course code: ", course.code, sizeof(course.code)) ||
        !input_read_text("Course name: ", course.name, sizeof(course.name)) ||
        !input_read_double("Marks obtained: ", &course.marks) ||
        !input_read_double("Maximum marks: ", &course.maximum_marks)) return;
    if (!validation_marks(course.marks, course.maximum_marks)) {
        printf("Invalid marks: require 0 <= marks <= maximum and maximum > 0.\n");
        return;
    }
    if (!student_append_course(student, &course)) {
        printf("Could not add course: duplicate course code or memory allocation failure.\n");
        return;
    }
    printf("Course %s added to student %d.\n", course.code, id);
}

void course_update_marks_interactive(StudentDatabase *database)
{
    int id;
    char code[COURSE_CODE_MAX];
    double marks;
    size_t index;
    Student *student;
    if (!input_read_int("Student ID: ", &id) ||
        !input_read_text("Course code: ", code, sizeof(code)) ||
        !input_read_double("New marks: ", &marks)) return;
    student = database_find_by_id(database, id);
    if (student == NULL) { printf("Student not found.\n"); return; }
    for (index = 0; index < student->course_count; index++) {
        Course *course = &student->courses[index];
        if (strcmp(course->code, code) == 0) {
            if (!validation_marks(marks, course->maximum_marks)) {
                printf("Marks must be between zero and %.2f.\n", course->maximum_marks);
                return;
            }
            course->marks = marks;
            printf("Marks updated.\n");
            return;
        }
    }
    printf("Course not found.\n");
}

void course_display_performance(const StudentDatabase *database, int student_id)
{
    size_t index, course_index;
    for (index = 0; index < database->count; index++) {
        const Student *student = &database->students[index];
        if (student->id == student_id) {
            printf("Academic performance: %s %s (ID %d)\n", student->first_name, student->last_name, student_id);
            if (student->course_count == 0) { printf("No courses registered; average is undefined.\n"); return; }
            for (course_index = 0; course_index < student->course_count; course_index++) {
                const Course *course = &student->courses[course_index];
                double percentage = course->marks * 100.0 / course->maximum_marks;
                printf("%s - %s: %.2f%% (%s)\n", course->code, course->name, percentage,
                       percentage >= 50.0 ? "PASS" : "FAIL");
            }
            printf("Overall weighted average: %.2f%%\n", student_average(student));
            return;
        }
    }
    printf("Student not found.\n");
}

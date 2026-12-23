#include "student_manager.h"
#include "input.h"
#include "validation.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void database_init(StudentDatabase *database)
{
    database->students = NULL;
    database->count = 0;
    database->capacity = 0;
}

void database_free(StudentDatabase *database)
{
    size_t index;
    if (database == NULL)
        return;
    for (index = 0; index < database->count; index++) {
        free(database->students[index].courses);
        database->students[index].courses = NULL;
    }
    free(database->students);
    database_init(database);
}

Student *database_find_by_id(StudentDatabase *database, int id)
{
    size_t index;
    if (database == NULL)
        return NULL;
    for (index = 0; index < database->count; index++)
        if (database->students[index].id == id)
            return &database->students[index];
    return NULL;
}

bool database_append(StudentDatabase *database, Student *student)
{
    Student *resized;
    size_t next_capacity;
    if (database == NULL || student == NULL || student->id <= 0 ||
        database_find_by_id(database, student->id) != NULL)
        return false;
    if (database->count == database->capacity) {
        next_capacity = database->capacity == 0 ? 4 : database->capacity * 2;
        if (next_capacity < database->capacity || next_capacity > SIZE_MAX / sizeof(Student))
            return false;
        resized = realloc(database->students, next_capacity * sizeof(Student));
        if (resized == NULL)
            return false;
        database->students = resized;
        database->capacity = next_capacity;
    }
    database->students[database->count++] = *student;
    student->courses = NULL;
    student->course_count = 0;
    student->course_capacity = 0;
    return true;
}

bool student_append_course(Student *student, const Course *course)
{
    Course *resized;
    size_t index, next_capacity;
    if (student == NULL || course == NULL)
        return false;
    for (index = 0; index < student->course_count; index++)
        if (strcmp(student->courses[index].code, course->code) == 0)
            return false;
    if (student->course_count == student->course_capacity) {
        next_capacity = student->course_capacity == 0 ? 2 : student->course_capacity * 2;
        if (next_capacity < student->course_capacity || next_capacity > SIZE_MAX / sizeof(Course))
            return false;
        resized = realloc(student->courses, next_capacity * sizeof(Course));
        if (resized == NULL)
            return false;
        student->courses = resized;
        student->course_capacity = next_capacity;
    }
    student->courses[student->course_count++] = *course;
    return true;
}

double student_average(const Student *student)
{
    size_t index;
    double obtained = 0.0, maximum = 0.0;
    if (student == NULL || student->course_count == 0)
        return -1.0;
    for (index = 0; index < student->course_count; index++) {
        obtained += student->courses[index].marks;
        maximum += student->courses[index].maximum_marks;
    }
    return maximum > 0.0 ? obtained * 100.0 / maximum : -1.0;
}

void student_register_interactive(StudentDatabase *database)
{
    Student student = {0};
    if (!input_read_int("Student ID: ", &student.id) ||
        !input_read_text("First name: ", student.first_name, sizeof(student.first_name)) ||
        !input_read_text("Last name: ", student.last_name, sizeof(student.last_name)) ||
        !input_read_text("Programme: ", student.programme, sizeof(student.programme)) ||
        !input_read_int("Year of study (1-8): ", &student.year_of_study))
        return;
    if (student.id <= 0 || !validation_student_id(database, student.id)) {
        printf("Registration rejected: ID must be positive and unique.\n");
        return;
    }
    if (!validation_year(student.year_of_study)) {
        printf("Registration rejected: year must be between 1 and 8.\n");
        return;
    }
    if (!database_append(database, &student)) {
        printf("Could not register student (memory allocation or duplicate ID error).\n");
        free(student.courses);
        return;
    }
    printf("Student %d registered successfully.\n", student.id);
}

void student_display_all(const StudentDatabase *database)
{
    size_t index;
    if (database->count == 0) {
        printf("No students are registered.\n");
        return;
    }
    printf("%-8s %-18s %-18s %-24s %-5s %-8s %-8s\n", "ID", "First", "Last", "Programme", "Year", "Courses", "Average");
    for (index = 0; index < database->count; index++) {
        const Student *student = &database->students[index];
        double average = student_average(student);
        printf("%-8d %-18s %-18s %-24s %-5d %-8zu ", student->id, student->first_name,
               student->last_name, student->programme, student->year_of_study, student->course_count);
        if (average < 0.0) printf("N/A\n"); else printf("%.2f%%\n", average);
    }
}

void student_display_one(const StudentDatabase *database, int id)
{
    size_t index;
    for (index = 0; index < database->count; index++) {
        const Student *student = &database->students[index];
        if (student->id == id) {
            size_t course_index;
            printf("Student %d: %s %s | %s | Year %d\n", student->id, student->first_name,
                   student->last_name, student->programme, student->year_of_study);
            for (course_index = 0; course_index < student->course_count; course_index++) {
                const Course *course = &student->courses[course_index];
                printf("  %s - %s: %.2f / %.2f\n", course->code, course->name,
                       course->marks, course->maximum_marks);
            }
            printf("  Overall average: ");
            if (student_average(student) < 0.0) printf("N/A (no courses)\n");
            else printf("%.2f%%\n", student_average(student));
            return;
        }
    }
    printf("Student ID %d was not found.\n", id);
}

void student_update_interactive(StudentDatabase *database)
{
    int id, year;
    Student *student;
    char first[STUDENT_FIRST_NAME_MAX], last[STUDENT_LAST_NAME_MAX], programme[STUDENT_PROGRAM_MAX];
    if (!input_read_int("Student ID to update: ", &id)) return;
    student = database_find_by_id(database, id);
    if (student == NULL) { printf("Student not found.\n"); return; }
    if (!input_read_text("New first name: ", first, sizeof(first)) ||
        !input_read_text("New last name: ", last, sizeof(last)) ||
        !input_read_text("New programme: ", programme, sizeof(programme)) ||
        !input_read_int("New year (1-8): ", &year)) return;
    if (!validation_year(year)) { printf("Invalid year; no changes made.\n"); return; }
    strcpy(student->first_name, first);
    strcpy(student->last_name, last);
    strcpy(student->programme, programme);
    student->year_of_study = year;
    printf("Student updated successfully.\n");
}

bool database_remove_by_id(StudentDatabase *database, int id)
{
    Student *resized;
    size_t index, next_index;

    if (database == NULL || id <= 0)
        return false;

    for (index = 0; index < database->count; index++) {
        if (database->students[index].id != id)
            continue;

        free(database->students[index].courses);
        for (next_index = index + 1; next_index < database->count; next_index++)
            database->students[next_index - 1] = database->students[next_index];

        database->count--;
        memset(&database->students[database->count], 0, sizeof(Student));

        if (database->count == 0) {
            free(database->students);
            database->students = NULL;
            database->capacity = 0;
        } else if (database->count < database->capacity) {
            /*
             * Shrink storage after deletion. If realloc fails, the deletion is
             * still successful and the existing allocation remains valid.
             */
            resized = realloc(database->students,
                              database->count * sizeof(Student));
            if (resized != NULL) {
                database->students = resized;
                database->capacity = database->count;
            }
        }
        return true;
    }
    return false;
}

void student_delete_interactive(StudentDatabase *database)
{
    int id;

    if (!input_read_int("Student ID to delete: ", &id))
        return;
    if (database_remove_by_id(database, id)) {
        printf("Student %d deleted.\\n", id);
        return;
    }
    printf("Student ID %d was not found.\\n", id);
}

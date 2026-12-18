#ifndef STUDENT_H
#define STUDENT_H

#include <stdbool.h>
#include <stddef.h>

#define STUDENT_FIRST_NAME_MAX 32
#define STUDENT_LAST_NAME_MAX 32
#define STUDENT_PROGRAM_MAX 64
#define COURSE_CODE_MAX 16
#define COURSE_NAME_MAX 64

typedef struct {
    char code[COURSE_CODE_MAX];
    char name[COURSE_NAME_MAX];
    double marks;
    double maximum_marks;
} Course;

typedef struct {
    int id;
    char first_name[STUDENT_FIRST_NAME_MAX];
    char last_name[STUDENT_LAST_NAME_MAX];
    char programme[STUDENT_PROGRAM_MAX];
    int year_of_study;
    Course *courses;
    size_t course_count;
    size_t course_capacity;
} Student;

typedef struct {
    Student *students;
    size_t count;
    size_t capacity;
} StudentDatabase;

void database_init(StudentDatabase *database);
void database_free(StudentDatabase *database);
Student *database_find_by_id(StudentDatabase *database, int id);
bool database_append(StudentDatabase *database, Student *student);
bool student_append_course(Student *student, const Course *course);
double student_average(const Student *student);

#endif

#include "student.h"
#include "student_manager.h"
#include "validation.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    StudentDatabase database;
    Student student = {0};
    Course course = {0};
    size_t index;
    database_init(&database);
    student.id = 1001;
    strcpy(student.first_name, "Ada");
    strcpy(student.last_name, "Lovelace");
    strcpy(student.programme, "Computing");
    student.year_of_study = 2;
    assert(validation_student_id(&database, student.id));
    assert(database_append(&database, &student));
    assert(!validation_student_id(&database, 1001));
    assert(database_find_by_id(&database, 1001) != NULL);
    strcpy(course.code, "CS101");
    strcpy(course.name, "Programming");
    course.marks = 75.0;
    course.maximum_marks = 100.0;
    assert(student_append_course(database_find_by_id(&database, 1001), &course));
    assert(!student_append_course(database_find_by_id(&database, 1001), &course));
    assert(student_average(database_find_by_id(&database, 1001)) == 75.0);
    for (index = 0; index < 12; index++) {
        Student extra = {0};
        extra.id = (int)index + 2000;
        strcpy(extra.first_name, "Extra");
        strcpy(extra.last_name, "Student");
        strcpy(extra.programme, "Computing");
        extra.year_of_study = 1;
        assert(database_append(&database, &extra));
    }
    assert(database.count == 13);
    assert(database.capacity >= database.count);
    assert(database_find_by_id(&database, 1001)->course_count == 1);

    /* Removing a student must release nested courses and compact the array. */
    assert(database_remove_by_id(&database, 2000));
    assert(database.count == 12);
    assert(database_find_by_id(&database, 2000) == NULL);
    assert(database.capacity >= database.count);
    assert(!database_remove_by_id(&database, 999999));
    assert(!validation_marks(101.0, 100.0));
    assert(!validation_marks(1.0, 0.0));
    assert(!validation_marks(NAN, 100.0));
    assert(!validation_marks(10.0, INFINITY));
    database_free(&database);
    assert(database.count == 0 && database.students == NULL);
    puts("Student database unit tests passed.");
    return 0;
}

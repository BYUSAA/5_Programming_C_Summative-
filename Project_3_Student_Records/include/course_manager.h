#ifndef COURSE_MANAGER_H
#define COURSE_MANAGER_H
#include "student.h"
void course_add_interactive(StudentDatabase *database);
void course_update_marks_interactive(StudentDatabase *database);
void course_display_performance(const StudentDatabase *database, int student_id);
#endif

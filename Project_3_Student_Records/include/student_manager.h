#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H
#include "student.h"
void student_register_interactive(StudentDatabase *database);
void student_display_all(const StudentDatabase *database);
void student_display_one(const StudentDatabase *database, int id);
void student_update_interactive(StudentDatabase *database);
void student_delete_interactive(StudentDatabase *database);
bool database_remove_by_id(StudentDatabase *database, int id);
#endif

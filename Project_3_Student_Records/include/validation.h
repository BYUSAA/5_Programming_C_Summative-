#ifndef VALIDATION_H
#define VALIDATION_H
#include <stdbool.h>
#include "student.h"
bool validation_text(const char *value);
bool validation_student_id(const StudentDatabase *database, int id);
bool validation_marks(double marks, double maximum_marks);
bool validation_year(int year);
#endif

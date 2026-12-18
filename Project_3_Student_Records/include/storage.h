#ifndef STORAGE_H
#define STORAGE_H
#include "student.h"
bool storage_save(const StudentDatabase *database, const char *path);
bool storage_load(StudentDatabase *database, const char *path);
#endif

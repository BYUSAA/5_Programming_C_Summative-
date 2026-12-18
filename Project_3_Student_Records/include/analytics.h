#ifndef ANALYTICS_H
#define ANALYTICS_H
#include "student.h"
bool analytics_write_report(const StudentDatabase *database, const char *path);
void analytics_display_report(const StudentDatabase *database);
#endif

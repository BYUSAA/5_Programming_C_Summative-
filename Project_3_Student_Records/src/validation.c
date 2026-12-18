#include "validation.h"
#include <math.h>
#include <string.h>

bool validation_text(const char *value)
{
    return value != NULL && value[0] != '\0' && strchr(value, '|') == NULL &&
           strchr(value, '\n') == NULL && strchr(value, '\r') == NULL;
}

bool validation_student_id(const StudentDatabase *database, int id)
{
    size_t index;
    if (database == NULL || id <= 0)
        return false;
    for (index = 0; index < database->count; index++)
        if (database->students[index].id == id)
            return false;
    return true;
}

bool validation_marks(double marks, double maximum_marks)
{
    return isfinite(marks) && isfinite(maximum_marks) && maximum_marks > 0.0 &&
           marks >= 0.0 && marks <= maximum_marks;
}

bool validation_year(int year)
{
    return year >= 1 && year <= 8;
}

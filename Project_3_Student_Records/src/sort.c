#include "sort.h"
#include "input.h"
#include "student_manager.h"
#include <stdio.h>
#include <strings.h>

static int should_swap(const Student *left, const Student *right, int field)
{
    double left_average, right_average;
    switch (field) {
    case 1: return left->id > right->id;
    case 2:
        if (strcasecmp(left->last_name, right->last_name) == 0)
            return strcasecmp(left->first_name, right->first_name) > 0;
        return strcasecmp(left->last_name, right->last_name) > 0;
    case 3:
        left_average = student_average(left);
        right_average = student_average(right);
        if (left_average < 0.0) left_average = -1.0;
        if (right_average < 0.0) right_average = -1.0;
        return left_average < right_average;
    case 4: return strcasecmp(left->programme, right->programme) > 0;
    default: return 0;
    }
}

void sort_students_interactive(StudentDatabase *database)
{
    int field;
    size_t i, j;
    if (!input_read_int("Sort by 1) ID 2) Name 3) Average (descending) 4) Programme: ", &field)) return;
    if (field < 1 || field > 4) { printf("Invalid sort selection.\n"); return; }
    for (i = 0; i < database->count; i++)
        for (j = 0; j + 1 < database->count - i; j++)
            if (should_swap(&database->students[j], &database->students[j + 1], field)) {
                Student temporary = database->students[j];
                database->students[j] = database->students[j + 1];
                database->students[j + 1] = temporary;
            }
    printf("Students sorted.\n");
    student_display_all(database);
}

#include "analytics.h"
#include "course_manager.h"
#include "display.h"
#include "input.h"
#include "search.h"
#include "sort.h"
#include "storage.h"
#include "student_manager.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    StudentDatabase database;
    const char *path = getenv("STUDENT_DB_PATH");
    int choice, id;
    if (path == NULL || path[0] == '\0') path = "data/runtime/students.db";
    database_init(&database);
    if (!storage_load(&database, path)) {
        fprintf(stderr,
                "Student database could not be loaded safely. The original file was left untouched.\n");
        database_free(&database);
        return EXIT_FAILURE;
    }
    while (true) {
        display_main_menu();
        if (!input_read_int("Select an option: ", &choice)) break;
        switch (choice) {
        case 1: student_register_interactive(&database); break;
        case 2: student_display_all(&database); break;
        case 3:
            if (input_read_int("Student ID: ", &id)) student_display_one(&database, id);
            break;
        case 4: student_update_interactive(&database); break;
        case 5: student_delete_interactive(&database); break;
        case 6: course_add_interactive(&database); break;
        case 7: course_update_marks_interactive(&database); break;
        case 8:
            if (input_read_int("Student ID: ", &id)) course_display_performance(&database, id);
            break;
        case 9: search_students(&database); break;
        case 10: sort_students_interactive(&database); break;
        case 11: analytics_display_report(&database); break;
        case 12:
            if (!storage_save(&database, path))
                fprintf(stderr, "Save failed. The previous database was preserved.\n");
            break;
        case 13: if (!storage_load(&database, path)) printf("Reload failed; current in-memory data was retained.\n"); break;
        case 0: {
            bool saved = storage_save(&database, path);
            database_free(&database);
            if (!saved) {
                fprintf(stderr, "Exit completed, but the latest changes were not saved.\n");
                return EXIT_FAILURE;
            }
            puts("Goodbye.");
            return EXIT_SUCCESS;
        }
        default: puts("Invalid menu selection."); break;
        }
    }
    {
        bool saved = storage_save(&database, path);
        database_free(&database);
        return saved ? EXIT_SUCCESS : EXIT_FAILURE;
    }
}

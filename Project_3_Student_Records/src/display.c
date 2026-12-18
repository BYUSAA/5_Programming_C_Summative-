#include "display.h"
#include <stdio.h>
void display_main_menu(void)
{
    puts("\n===== STUDENT ACADEMIC RECORDS SYSTEM =====");
    puts("1. Register student");
    puts("2. Display all students");
    puts("3. View student details");
    puts("4. Update student information");
    puts("5. Delete student");
    puts("6. Add course to student");
    puts("7. Update course marks");
    puts("8. Display academic performance");
    puts("9. Search students");
    puts("10. Sort students");
    puts("11. Generate academic report");
    puts("12. Save records");
    puts("13. Reload records from file");
    puts("0. Save and exit");
}

#include "search.h"
#include "input.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool contains_case_insensitive(const char *text, const char *query)
{
    size_t i, j;
    if (query[0] == '\0') return true;
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; query[j] != '\0' && text[i + j] != '\0'; j++)
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)query[j])) break;
        if (query[j] == '\0') return true;
    }
    return false;
}

void search_students(const StudentDatabase *database)
{
    char query[128], *end;
    long id;
    size_t index;
    bool found = false;
    if (!input_read_text("Search ID, name or programme: ", query, sizeof(query))) return;
    id = strtol(query, &end, 10);
    for (index = 0; index < database->count; index++) {
        const Student *student = &database->students[index];
        bool match = (end != query && *end == '\0' && id == student->id) ||
            contains_case_insensitive(student->first_name, query) ||
            contains_case_insensitive(student->last_name, query) ||
            contains_case_insensitive(student->programme, query);
        if (match) {
            printf("%d | %s %s | %s | Year %d\n", student->id, student->first_name,
                   student->last_name, student->programme, student->year_of_study);
            found = true;
        }
    }
    if (!found) printf("No matching students found.\n");
}

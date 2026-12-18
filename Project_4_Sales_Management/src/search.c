#include "search.h"
#include "input.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool contains_ci(const char *text, const char *query)
{ size_t i, j; for (i = 0; text[i]; i++) { for (j = 0; query[j] && text[i + j]; j++) if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)query[j])) break; if (!query[j]) return true; } return !query[0]; }
void search_transactions(const SalesDatabase *database)
{
    char query[PRODUCT_NAME_MAX]; char *end; long id; size_t i; bool found = false;
    if (!input_read_text("Search transaction ID, product or amount: ", query, sizeof(query))) return;
    id = strtol(query, &end, 10);
    for (i = 0; i < database->count; i++) {
        const Transaction *t = &database->items[i];
        bool match = (end != query && *end == '\0' && id == t->id) || contains_ci(t->product, query);
        if (!match) { char amount[64]; snprintf(amount, sizeof(amount), "%.2f", t->total_amount); match = strcmp(amount, query) == 0; }
        if (match) { printf("%d | %s | %d | %.2f | %s\n", t->id, t->product, t->quantity, t->total_amount, t->date); found = true; }
    }
    if (!found) puts("No matching transactions found.");
}

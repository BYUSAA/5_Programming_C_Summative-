#include "sort.h"
#include "callbacks.h"
#include "input.h"
#include "sales_manager.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
static int compare_id(const Transaction *a, const Transaction *b) { return (a->id > b->id) - (a->id < b->id); }
static int compare_product(const Transaction *a, const Transaction *b) { return strcasecmp(a->product, b->product); }
void sort_transactions_interactive(SalesDatabase *database)
{
    int field; size_t i;
    if (!input_read_int("Sort by 1) ID 2) Product 3) Amount ascending 4) Amount descending: ", &field)) return;
    if (field < 1 || field > 4) { puts("Invalid sort selection."); return; }
    transaction_compare_t compare = field == 1 ? compare_id : field == 2 ? compare_product : field == 3 ? compare_by_amount_ascending : compare_by_amount_descending;
    sort_transactions_with_callback(database, compare);
    puts("Transactions sorted using the selected comparator callback.");
    for (i = 0; i < database->count; i++) printf("%d | %s | %.2f\n", database->items[i].id, database->items[i].product, database->items[i].total_amount);
}

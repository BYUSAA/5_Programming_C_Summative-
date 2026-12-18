#include "callbacks.h"
#include "input.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool predicate_amount_above(const Transaction *transaction, const void *context)
{ const double *minimum = context; return transaction->total_amount > *minimum; }
bool predicate_product_match(const Transaction *transaction, const void *context)
{
    const char *query = context; size_t i, j;
    if (!query || !*query) return false;
    for (i = 0; transaction->product[i]; i++) {
        for (j = 0; query[j] && transaction->product[i + j]; j++)
            if (tolower((unsigned char)transaction->product[i + j]) != tolower((unsigned char)query[j])) break;
        if (!query[j]) return true;
    }
    return false;
}
size_t filter_transactions(const SalesDatabase *database, transaction_predicate_t predicate, const void *context)
{
    size_t i, count = 0;
    for (i = 0; i < database->count; i++) if (predicate(&database->items[i], context)) {
        const Transaction *t = &database->items[i];
        printf("%d | %s | %d units | %.2f\n", t->id, t->product, t->quantity, t->total_amount); count++;
    }
    return count;
}
size_t count_transactions(const SalesDatabase *database, transaction_predicate_t predicate, const void *context)
{ size_t i, count = 0; for (i = 0; i < database->count; i++) if (predicate(&database->items[i], context)) count++; return count; }
int compare_by_amount_ascending(const Transaction *left, const Transaction *right)
{ return (left->total_amount > right->total_amount) - (left->total_amount < right->total_amount); }
int compare_by_amount_descending(const Transaction *left, const Transaction *right)
{ return compare_by_amount_ascending(right, left); }
void sort_transactions_with_callback(SalesDatabase *database, transaction_compare_t compare)
{
    size_t i, j;
    for (i = 0; i < database->count; i++) for (j = 0; j + 1 < database->count - i; j++)
        if (compare(&database->items[j], &database->items[j + 1]) > 0) {
            Transaction temp = database->items[j]; database->items[j] = database->items[j + 1]; database->items[j + 1] = temp;
        }
}
void callback_menu(const SalesDatabase *database)
{
    int choice; double minimum; char product[PRODUCT_NAME_MAX]; size_t matches;
    puts("\nCallback operations:\n1. Filter amount above threshold\n2. Filter by product\n3. Count transactions above threshold");
    if (!input_read_int("Select callback: ", &choice)) return;
    if (choice == 1 || choice == 3) {
        if (!input_read_double("Minimum transaction amount: ", &minimum)) return;
        if (choice == 1) { puts("Matching transactions (predicate callback):"); matches = filter_transactions(database, predicate_amount_above, &minimum); }
        else matches = count_transactions(database, predicate_amount_above, &minimum);
    } else if (choice == 2) {
        if (!input_read_text("Product search text: ", product, sizeof(product))) return;
        puts("Matching transactions (product predicate callback):");
        matches = filter_transactions(database, predicate_product_match, product);
    } else { puts("Invalid callback selection."); return; }
    printf("Callback matched %zu transaction(s).\n", matches);
}

#include "callbacks.h"
#include "input.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool predicate_amount_above(const Transaction *transaction, const void *context)
{
    const double *minimum = context;
    return transaction != NULL && minimum != NULL &&
           transaction->total_amount > *minimum;
}

bool predicate_product_match(const Transaction *transaction, const void *context)
{
    const char *query = context;
    size_t index, offset;

    if (transaction == NULL || query == NULL || query[0] == '\0')
        return false;

    for (index = 0; transaction->product[index] != '\0'; index++) {
        for (offset = 0;
             query[offset] != '\0' && transaction->product[index + offset] != '\0';
             offset++) {
            if (tolower((unsigned char)transaction->product[index + offset]) !=
                tolower((unsigned char)query[offset]))
                break;
        }
        if (query[offset] == '\0')
            return true;
    }
    return false;
}

size_t filter_transactions(const SalesDatabase *database,
                           transaction_predicate_t predicate,
                           const void *context)
{
    size_t index, count = 0;

    if (database == NULL || predicate == NULL)
        return 0;

    for (index = 0; index < database->count; index++) {
        const Transaction *transaction = &database->items[index];
        if (predicate(transaction, context)) {
            printf("%d | %s | %d units | %.2f\n",
                   transaction->id, transaction->product,
                   transaction->quantity, transaction->total_amount);
            count++;
        }
    }
    return count;
}

size_t count_transactions(const SalesDatabase *database,
                          transaction_predicate_t predicate,
                          const void *context)
{
    size_t index, count = 0;

    if (database == NULL || predicate == NULL)
        return 0;

    for (index = 0; index < database->count; index++) {
        if (predicate(&database->items[index], context))
            count++;
    }
    return count;
}

int compare_by_amount_ascending(const Transaction *left, const Transaction *right)
{
    if (left == NULL || right == NULL)
        return 0;
    return (left->total_amount > right->total_amount) -
           (left->total_amount < right->total_amount);
}

int compare_by_amount_descending(const Transaction *left, const Transaction *right)
{
    return compare_by_amount_ascending(right, left);
}

void sort_transactions_with_callback(SalesDatabase *database,
                                     transaction_compare_t compare)
{
    size_t pass, index;

    if (database == NULL || compare == NULL || database->count < 2)
        return;

    for (pass = 0; pass < database->count; pass++) {
        for (index = 0; index + 1 < database->count - pass; index++) {
            if (compare(&database->items[index],
                        &database->items[index + 1]) > 0) {
                Transaction temporary = database->items[index];
                database->items[index] = database->items[index + 1];
                database->items[index + 1] = temporary;
            }
        }
    }
}

void callback_menu(const SalesDatabase *database)
{
    int choice;
    double minimum;
    char product[PRODUCT_NAME_MAX];
    size_t matches;

    if (database == NULL) {
        fputs("Sales database is unavailable.\n", stderr);
        return;
    }

    puts("\nCallback operations:\n"
         "1. Filter amount above threshold\n"
         "2. Filter by product\n"
         "3. Count transactions above threshold");
    if (!input_read_int("Select callback: ", &choice))
        return;

    if (choice == 1 || choice == 3) {
        if (!input_read_double("Minimum transaction amount: ", &minimum))
            return;
        if (choice == 1) {
            puts("Matching transactions (predicate callback):");
            matches = filter_transactions(database, predicate_amount_above, &minimum);
        } else {
            matches = count_transactions(database, predicate_amount_above, &minimum);
        }
    } else if (choice == 2) {
        if (!input_read_text("Product search text: ", product, sizeof(product)))
            return;
        puts("Matching transactions (product predicate callback):");
        matches = filter_transactions(database, predicate_product_match, product);
    } else {
        puts("Invalid callback selection.");
        return;
    }

    printf("Callback matched %zu transaction(s).\n", matches);
}

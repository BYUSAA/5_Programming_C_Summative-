#include "sales_manager.h"
#include "input.h"
#include "validation.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sales_database_init(SalesDatabase *database)
{
    if (database == NULL)
        return;
    database->items = NULL;
    database->count = 0;
    database->capacity = 0;
}

void sales_database_free(SalesDatabase *database)
{
    if (database == NULL)
        return;
    free(database->items);
    sales_database_init(database);
}

Transaction *sales_find_by_id(SalesDatabase *database, int id)
{
    size_t index;

    if (database == NULL || id <= 0)
        return NULL;

    for (index = 0; index < database->count; index++) {
        if (database->items[index].id == id)
            return &database->items[index];
    }
    return NULL;
}

bool sales_append(SalesDatabase *database, const Transaction *transaction)
{
    Transaction *resized;
    size_t next_capacity;

    if (database == NULL || !sales_valid_transaction(transaction) ||
        sales_find_by_id(database, transaction->id) != NULL)
        return false;

    if (database->count == database->capacity) {
        next_capacity = database->capacity == 0 ? 4 : database->capacity * 2;
        if (next_capacity < database->capacity ||
            next_capacity > SIZE_MAX / sizeof(Transaction))
            return false;

        resized = realloc(database->items, next_capacity * sizeof(Transaction));
        if (resized == NULL)
            return false;

        database->items = resized;
        database->capacity = next_capacity;
    }

    database->items[database->count++] = *transaction;
    return true;
}

double transaction_total(const Transaction *transaction)
{
    if (transaction == NULL)
        return 0.0;
    return (double)transaction->quantity * transaction->unit_price;
}

void add_transaction_interactive(SalesDatabase *database)
{
    Transaction item = {0};

    if (database == NULL ||
        !input_read_int("Transaction ID: ", &item.id) ||
        !input_read_text("Product name: ", item.product, sizeof(item.product)) ||
        !input_read_int("Quantity sold: ", &item.quantity) ||
        !input_read_double("Unit price: ", &item.unit_price) ||
        !input_read_text("Date (YYYY-MM-DD): ", item.date, sizeof(item.date)))
        return;

    item.total_amount = transaction_total(&item);
    if (!sales_valid_transaction(&item)) {
        puts("Invalid transaction: ID and quantity must be positive; price and date must be valid.");
        return;
    }

    if (!sales_append(database, &item)) {
        puts("Transaction rejected (duplicate ID or memory allocation failure).");
        return;
    }

    printf("Transaction %d added; total %.2f.\n", item.id, item.total_amount);
}

void display_transactions(const SalesDatabase *database)
{
    size_t index;

    if (database == NULL || database->count == 0) {
        puts("No transactions recorded.");
        return;
    }

    puts("ID | Product | Quantity | Unit price | Total | Date");
    for (index = 0; index < database->count; index++) {
        const Transaction *transaction = &database->items[index];
        printf("%d | %s | %d | %.2f | %.2f | %s\n",
               transaction->id, transaction->product, transaction->quantity,
               transaction->unit_price, transaction->total_amount,
               transaction->date);
    }
}

void update_transaction_interactive(SalesDatabase *database)
{
    int id, quantity;
    double price;
    char product[PRODUCT_NAME_MAX], date[TRANSACTION_DATE_MAX];
    Transaction *transaction;
    Transaction candidate;

    if (database == NULL || !input_read_int("Transaction ID to update: ", &id))
        return;

    transaction = sales_find_by_id(database, id);
    if (transaction == NULL) {
        puts("Transaction not found.");
        return;
    }

    if (!input_read_text("New product: ", product, sizeof(product)) ||
        !input_read_int("New quantity: ", &quantity) ||
        !input_read_double("New unit price: ", &price) ||
        !input_read_text("New date (YYYY-MM-DD): ", date, sizeof(date)))
        return;

    candidate = *transaction;
    if (strlen(product) >= sizeof(candidate.product) ||
        strlen(date) >= sizeof(candidate.date)) {
        puts("Product or date is too long; no changes made.");
        return;
    }

    strcpy(candidate.product, product);
    strcpy(candidate.date, date);
    candidate.quantity = quantity;
    candidate.unit_price = price;
    candidate.total_amount = transaction_total(&candidate);

    if (!sales_valid_transaction(&candidate)) {
        puts("Invalid transaction details; no changes made.");
        return;
    }

    *transaction = candidate;
    printf("Transaction updated. New total: %.2f.\n", transaction->total_amount);
}

void delete_transaction_interactive(SalesDatabase *database)
{
    int id;
    size_t index;

    if (database == NULL || !input_read_int("Transaction ID to delete: ", &id))
        return;

    for (index = 0; index < database->count; index++) {
        if (database->items[index].id != id)
            continue;

        if (index + 1 < database->count) {
            memmove(&database->items[index], &database->items[index + 1],
                    (database->count - index - 1) * sizeof(Transaction));
        }
        database->count--;
        printf("Transaction %d deleted.\n", id);
        return;
    }

    puts("Transaction not found.");
}

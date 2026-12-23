#include "sales_manager.h"
#include "input.h"
#include "validation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
void sales_database_init(SalesDatabase *database) { database->items = NULL; database->count = 0; database->capacity = 0; }
void sales_database_free(SalesDatabase *database) { if (database) { free(database->items); sales_database_init(database); } }
Transaction *sales_find_by_id(SalesDatabase *database, int id)
{
    size_t i; for (i = 0; i < database->count; i++) if (database->items[i].id == id) return &database->items[i]; return NULL;
}
bool sales_append(SalesDatabase *database, const Transaction *transaction)
{
    Transaction *resized; size_t capacity;
    if (!sales_valid_transaction(transaction) || sales_find_by_id(database, transaction->id)) return false;
    if (database->count == database->capacity) {
        capacity = database->capacity ? database->capacity * 2 : 4;
        if (capacity < database->capacity || capacity > SIZE_MAX / sizeof(Transaction)) return false;
        resized = realloc(database->items, capacity * sizeof(Transaction));
        if (!resized) return false;
        database->items = resized; database->capacity = capacity;
    }
    database->items[database->count++] = *transaction; return true;
}
double transaction_total(const Transaction *transaction) { return transaction->quantity * transaction->unit_price; }
void add_transaction_interactive(SalesDatabase *database)
{
    Transaction item = {0};
    if (!input_read_int("Transaction ID: ", &item.id) || !input_read_text("Product name: ", item.product, sizeof(item.product)) ||
        !input_read_int("Quantity sold: ", &item.quantity) || !input_read_double("Unit price: ", &item.unit_price) ||
        !input_read_text("Date (YYYY-MM-DD): ", item.date, sizeof(item.date))) return;
    item.total_amount = transaction_total(&item);
    if (!sales_valid_transaction(&item)) { printf("Invalid transaction: ID and quantity must be positive; date must be YYYY-MM-DD.\n"); return; }
    if (!sales_append(database, &item)) { printf("Transaction rejected (duplicate ID or allocation failure).\n"); return; }
    printf("Transaction %d added; total %.2f.\n", item.id, item.total_amount);
}
void display_transactions(const SalesDatabase *database)
{
    size_t i;
    if (!database->count) { puts("No transactions recorded."); return; }
    puts("ID | Product | Quantity | Unit price | Total | Date");
    for (i = 0; i < database->count; i++) {
        const Transaction *t = &database->items[i];
        printf("%d | %s | %d | %.2f | %.2f | %s\n", t->id, t->product, t->quantity, t->unit_price, t->total_amount, t->date);
    }
}
void update_transaction_interactive(SalesDatabase *database)
{
    int id, quantity;
    double price;
    char product[PRODUCT_NAME_MAX], date[TRANSACTION_DATE_MAX];
    Transaction *transaction;
    Transaction candidate;

    if (!input_read_int("Transaction ID to update: ", &id)) return;
    transaction = sales_find_by_id(database, id);
    if (!transaction) {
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
    int id; size_t i;
    if (!input_read_int("Transaction ID to delete: ", &id)) return;
    for (i = 0; i < database->count; i++) if (database->items[i].id == id) {
        for (; i + 1 < database->count; i++) database->items[i] = database->items[i + 1];
        database->count--; printf("Transaction %d deleted.\n", id); return;
    }
    puts("Transaction not found.");
}

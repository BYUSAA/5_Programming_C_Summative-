#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <stdbool.h>
#include <stddef.h>
#define PRODUCT_NAME_MAX 64
#define TRANSACTION_DATE_MAX 11

typedef struct {
    int id;
    char product[PRODUCT_NAME_MAX];
    int quantity;
    double unit_price;
    double total_amount;
    char date[TRANSACTION_DATE_MAX];
} Transaction;

typedef struct {
    Transaction *items;
    size_t count;
    size_t capacity;
} SalesDatabase;

void sales_database_init(SalesDatabase *database);
void sales_database_free(SalesDatabase *database);
Transaction *sales_find_by_id(SalesDatabase *database, int id);
bool sales_append(SalesDatabase *database, const Transaction *transaction);
double transaction_total(const Transaction *transaction);
#endif

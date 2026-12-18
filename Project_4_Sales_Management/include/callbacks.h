#ifndef SALES_CALLBACKS_H
#define SALES_CALLBACKS_H
#include "transaction.h"
typedef bool (*transaction_predicate_t)(const Transaction *, const void *);
typedef int (*transaction_compare_t)(const Transaction *, const Transaction *);
bool predicate_amount_above(const Transaction *transaction, const void *context);
bool predicate_product_match(const Transaction *transaction, const void *context);
size_t filter_transactions(const SalesDatabase *database, transaction_predicate_t predicate, const void *context);
size_t count_transactions(const SalesDatabase *database, transaction_predicate_t predicate, const void *context);
int compare_by_amount_ascending(const Transaction *left, const Transaction *right);
int compare_by_amount_descending(const Transaction *left, const Transaction *right);
void sort_transactions_with_callback(SalesDatabase *database, transaction_compare_t compare);
void callback_menu(const SalesDatabase *database);
#endif

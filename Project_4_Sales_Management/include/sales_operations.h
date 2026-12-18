#ifndef SALES_OPERATIONS_H
#define SALES_OPERATIONS_H
#include "transaction.h"
typedef double (*sales_operation_t)(const Transaction *, size_t);
double calculate_total_revenue(const Transaction *items, size_t count);
double calculate_average_transaction(const Transaction *items, size_t count);
double calculate_highest_transaction(const Transaction *items, size_t count);
double calculate_lowest_transaction(const Transaction *items, size_t count);
double calculate_total_units(const Transaction *items, size_t count);
void process_sales_operation_menu(const SalesDatabase *database);
#endif

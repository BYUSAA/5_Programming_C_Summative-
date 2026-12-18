#include "sales_operations.h"
#include "input.h"
#include <stdio.h>

double calculate_total_revenue(const Transaction *items, size_t count)
{ size_t i; double total = 0.0; for (i = 0; i < count; i++) total += items[i].total_amount; return total; }
double calculate_average_transaction(const Transaction *items, size_t count)
{ return count ? calculate_total_revenue(items, count) / (double)count : 0.0; }
double calculate_highest_transaction(const Transaction *items, size_t count)
{ size_t i; double highest = 0.0; for (i = 0; i < count; i++) if (items[i].total_amount > highest) highest = items[i].total_amount; return highest; }
double calculate_lowest_transaction(const Transaction *items, size_t count)
{ size_t i; double lowest; if (!count) return 0.0; lowest = items[0].total_amount; for (i = 1; i < count; i++) if (items[i].total_amount < lowest) lowest = items[i].total_amount; return lowest; }
double calculate_total_units(const Transaction *items, size_t count)
{ size_t i; double total = 0.0; for (i = 0; i < count; i++) total += items[i].quantity; return total; }
void process_sales_operation_menu(const SalesDatabase *database)
{
    const char *labels[] = {"Total revenue", "Average transaction value", "Highest transaction", "Lowest transaction", "Total units sold"};
    sales_operation_t operations[] = {calculate_total_revenue, calculate_average_transaction, calculate_highest_transaction, calculate_lowest_transaction, calculate_total_units};
    int choice; size_t i;
    puts("\nSales operations (function-pointer dispatch):");
    for (i = 0; i < sizeof(operations) / sizeof(operations[0]); i++) printf("%zu. %s\n", i + 1, labels[i]);
    if (!input_read_int("Select operation: ", &choice)) return;
    if (choice < 1 || choice > (int)(sizeof(operations) / sizeof(operations[0]))) { puts("Invalid operation."); return; }
    printf("%s: %.2f\n", labels[choice - 1], operations[choice - 1](database->items, database->count));
}

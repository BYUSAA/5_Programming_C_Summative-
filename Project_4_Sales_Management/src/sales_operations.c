#include "sales_operations.h"
#include "input.h"
#include <stdio.h>

double calculate_total_revenue(const Transaction *items, size_t count)
{
    size_t index;
    double total = 0.0;

    if (items == NULL)
        return 0.0;
    for (index = 0; index < count; index++)
        total += items[index].total_amount;
    return total;
}

double calculate_average_transaction(const Transaction *items, size_t count)
{
    if (count == 0 || items == NULL)
        return 0.0;
    return calculate_total_revenue(items, count) / (double)count;
}

double calculate_highest_transaction(const Transaction *items, size_t count)
{
    size_t index;
    double highest = 0.0;

    if (items == NULL || count == 0)
        return 0.0;
    highest = items[0].total_amount;
    for (index = 1; index < count; index++) {
        if (items[index].total_amount > highest)
            highest = items[index].total_amount;
    }
    return highest;
}

double calculate_lowest_transaction(const Transaction *items, size_t count)
{
    size_t index;
    double lowest;

    if (items == NULL || count == 0)
        return 0.0;
    lowest = items[0].total_amount;
    for (index = 1; index < count; index++) {
        if (items[index].total_amount < lowest)
            lowest = items[index].total_amount;
    }
    return lowest;
}

double calculate_total_units(const Transaction *items, size_t count)
{
    size_t index;
    double total = 0.0;

    if (items == NULL)
        return 0.0;
    for (index = 0; index < count; index++)
        total += items[index].quantity;
    return total;
}

void process_sales_operation_menu(const SalesDatabase *database)
{
    static const char *const labels[] = {
        "Total revenue",
        "Average transaction value",
        "Highest transaction",
        "Lowest transaction",
        "Total units sold"
    };
    static const sales_operation_t operations[] = {
        calculate_total_revenue,
        calculate_average_transaction,
        calculate_highest_transaction,
        calculate_lowest_transaction,
        calculate_total_units
    };
    const size_t operation_count = sizeof(operations) / sizeof(operations[0]);
    int choice;

    if (database == NULL) {
        fputs("Sales database is unavailable.\n", stderr);
        return;
    }

    puts("\nSales operations (function-pointer dispatch):");
    for (size_t index = 0; index < operation_count; index++)
        printf("%zu. %s\n", index + 1, labels[index]);

    if (!input_read_int("Select operation: ", &choice))
        return;
    if (choice < 1 || (size_t)choice > operation_count) {
        puts("Invalid operation.");
        return;
    }

    printf("%s: %.2f\n", labels[choice - 1],
           operations[choice - 1](database->items, database->count));
}

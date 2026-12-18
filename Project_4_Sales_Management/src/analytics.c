#include "analytics.h"
#include "input.h"
#include <stdio.h>
#include <string.h>

void generate_sales_report(const SalesDatabase *database)
{
    size_t i;
    double revenue = 0.0, units = 0.0, highest = 0.0, lowest = 0.0, product_revenue = 0.0;
    char product[64];
    for (i = 0; i < database->count; i++) {
        const Transaction *transaction = &database->items[i];
        revenue += transaction->total_amount;
        units += transaction->quantity;
        if (i == 0 || transaction->total_amount > highest) highest = transaction->total_amount;
        if (i == 0 || transaction->total_amount < lowest) lowest = transaction->total_amount;
    }
    printf("\nSALES SUMMARY REPORT\nTransactions: %zu\nTotal revenue: %.2f\nAverage transaction: %.2f\n",
           database->count, revenue, database->count ? revenue / (double)database->count : 0.0);
    if (database->count)
        printf("Highest transaction: %.2f\nLowest transaction: %.2f\n", highest, lowest);
    else
        printf("Highest transaction: N/A\nLowest transaction: N/A\n");
    printf("Total units sold: %.0f\n", units);
    if (!input_read_text("Product name for product revenue (or - to skip): ", product, sizeof(product))) return;
    if (strcmp(product, "-") != 0) {
        for (i = 0; i < database->count; i++)
            if (strcmp(database->items[i].product, product) == 0)
                product_revenue += database->items[i].total_amount;
        printf("Revenue for %s: %.2f\n", product, product_revenue);
    }
}

#include "analytics.h"
#include "input.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static void write_sales_report(FILE *stream, const SalesDatabase *database,
                               const char *selected_product, const char *generated_at)
{
    size_t i;
    double revenue = 0.0, units = 0.0, highest = 0.0, lowest = 0.0;
    double product_revenue = 0.0;

    for (i = 0; i < database->count; i++) {
        const Transaction *transaction = &database->items[i];
        revenue += transaction->total_amount;
        units += transaction->quantity;
        if (i == 0 || transaction->total_amount > highest)
            highest = transaction->total_amount;
        if (i == 0 || transaction->total_amount < lowest)
            lowest = transaction->total_amount;
        if (selected_product != NULL &&
            strcmp(selected_product, "-") != 0 &&
            strcmp(transaction->product, selected_product) == 0)
            product_revenue += transaction->total_amount;
    }

    fprintf(stream, "SALES SUMMARY REPORT\n");
    fprintf(stream, "Generated: %s\n", generated_at);
    fprintf(stream, "Transactions: %zu\nTotal revenue: %.2f\nAverage transaction: %.2f\n",
            database->count, revenue,
            database->count ? revenue / (double)database->count : 0.0);
    if (database->count)
        fprintf(stream, "Highest transaction: %.2f\nLowest transaction: %.2f\n",
                highest, lowest);
    else
        fprintf(stream, "Highest transaction: N/A\nLowest transaction: N/A\n");
    fprintf(stream, "Total units sold: %.0f\n", units);
    if (selected_product != NULL && strcmp(selected_product, "-") != 0)
        fprintf(stream, "Revenue for %s: %.2f\n", selected_product, product_revenue);
}

void generate_sales_report(const SalesDatabase *database)
{
    char product[64];
    char report_path[256];
    char timestamp[32];
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);
    FILE *report;

    if (!input_read_text("Product name for product revenue (or - to skip): ",
                         product, sizeof(product)))
        return;
    if (local_time == NULL ||
        strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", local_time) == 0) {
        strcpy(timestamp, "undated");
    }

    (void)mkdir("reports", 0755);
    if (mkdir("reports/generated", 0755) != 0) {
        /* Existing report directory is expected; fopen below verifies access. */
    }
    if (snprintf(report_path, sizeof(report_path),
                 "reports/generated/sales_report_%s.txt", timestamp) >=
        (int)sizeof(report_path)) {
        fputs("Sales report path is too long.\n", stderr);
        return;
    }

    write_sales_report(stdout, database, product, timestamp);
    report = fopen(report_path, "w");
    if (report == NULL) {
        perror("Could not create sales report");
        return;
    }
    write_sales_report(report, database, product, timestamp);
    if (fclose(report) != 0) {
        perror("Could not finish sales report");
        return;
    }
    printf("Report saved to %s\n", report_path);
}

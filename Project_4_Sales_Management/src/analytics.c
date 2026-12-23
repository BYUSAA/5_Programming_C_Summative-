#define _POSIX_C_SOURCE 200809L
#include "analytics.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static bool product_names_equal(const char *left, const char *right)
{
    size_t index = 0;
    if (left == NULL || right == NULL)
        return false;
    while (left[index] != '\0' && right[index] != '\0') {
        if (tolower((unsigned char)left[index]) !=
            tolower((unsigned char)right[index]))
            return false;
        index++;
    }
    return left[index] == right[index];
}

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
            product_names_equal(transaction->product, selected_product))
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
    char temporary_path[256];
    char report_path[264];
    char timestamp[32];
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);
    FILE *report = NULL;
    int descriptor = -1;
    bool published = false;

    if (!input_read_text("Product name for product revenue (or - to skip): ",
                         product, sizeof(product)))
        return;
    if (local_time == NULL ||
        strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", local_time) == 0) {
        strcpy(timestamp, "undated");
    }

    if (mkdir("reports", 0755) != 0 && errno != EEXIST) {
        perror("Could not create reports directory");
        return;
    }
    if (mkdir("reports/generated", 0755) != 0 && errno != EEXIST) {
        perror("Could not create generated reports directory");
        return;
    }

    if (snprintf(temporary_path, sizeof(temporary_path),
                 "reports/generated/sales_report_%s_XXXXXX", timestamp) >=
        (int)sizeof(temporary_path)) {
        fputs("Sales report path is too long.\n", stderr);
        return;
    }

    /* mkstemp gives every report a unique name, even within the same second. */
    descriptor = mkstemp(temporary_path);
    if (descriptor < 0) {
        perror("Could not create unique sales report");
        return;
    }
    report = fdopen(descriptor, "w");
    if (report == NULL) {
        perror("Could not open sales report stream");
        close(descriptor);
        unlink(temporary_path);
        return;
    }
    descriptor = -1;

    write_sales_report(stdout, database, product, timestamp);
    write_sales_report(report, database, product, timestamp);

    if (fflush(report) != 0 || fsync(fileno(report)) != 0) {
        perror("Could not flush sales report");
        goto cleanup;
    }
    if (fclose(report) != 0) {
        report = NULL;
        perror("Could not close sales report");
        goto cleanup;
    }
    report = NULL;

    if (snprintf(report_path, sizeof(report_path), "%s.txt", temporary_path) >=
        (int)sizeof(report_path)) {
        fputs("Final sales report path is too long.\n", stderr);
        goto cleanup;
    }
    if (rename(temporary_path, report_path) != 0) {
        perror("Could not publish sales report");
        goto cleanup;
    }

    printf("Report saved to %s\n", report_path);
    published = true;

cleanup:
    if (report != NULL)
        (void)fclose(report);
    if (!published)
        (void)unlink(temporary_path);
}

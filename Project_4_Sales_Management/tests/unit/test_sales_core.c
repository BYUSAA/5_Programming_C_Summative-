#include "callbacks.h"
#include "sales_operations.h"
#include "validation.h"
#include "sales_manager.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    SalesDatabase database;
    Transaction first = {0}, second = {0};
    sales_operation_t revenue_operation = calculate_total_revenue;
    double threshold = 20.0;
    sales_database_init(&database);
    first.id = 10; strcpy(first.product, "Laptop"); first.quantity = 2;
    first.unit_price = 25.0; first.total_amount = transaction_total(&first);
    strcpy(first.date, "2026-12-18");
    second.id = 11; strcpy(second.product, "Mouse"); second.quantity = 1;
    second.unit_price = 10.0; second.total_amount = transaction_total(&second);
    strcpy(second.date, "2026-12-18");
    assert(sales_append(&database, &first));
    assert(sales_append(&database, &second));
    assert(!sales_append(&database, &second));
    assert(revenue_operation(database.items, database.count) == 60.0);
    assert(calculate_average_transaction(database.items, database.count) == 30.0);
    assert(calculate_highest_transaction(database.items, database.count) == 50.0);
    assert(calculate_lowest_transaction(database.items, database.count) == 10.0);
    assert(calculate_total_units(database.items, database.count) == 3.0);
    assert(count_transactions(&database, predicate_amount_above, &threshold) == 1);
    assert(predicate_product_match(&database.items[0], "top"));
    sort_transactions_with_callback(&database, compare_by_amount_ascending);
    assert(database.items[0].id == 11);
    sort_transactions_with_callback(&database, compare_by_amount_descending);
    assert(database.items[0].id == 10);
    assert(!sales_valid_date("2026-02-30"));
    assert(sales_find_by_id(NULL, 10) == NULL);
    assert(!sales_append(NULL, &first));
    assert(transaction_total(NULL) == 0.0);
    assert(calculate_total_revenue(NULL, 1) == 0.0);
    assert(count_transactions(NULL, predicate_amount_above, &threshold) == 0);
    assert(count_transactions(&database, NULL, &threshold) == 0);
    sort_transactions_with_callback(NULL, NULL);
    {
        Transaction invalid = first;
        strcpy(invalid.product, "Line\nBreak");
        invalid.total_amount = transaction_total(&invalid);
        assert(!sales_valid_transaction(&invalid));
    }
    assert(sales_valid_date("2024-02-29"));
    {
        Transaction invalid = first;
        invalid.unit_price = NAN;
        assert(!sales_valid_transaction(&invalid));
        invalid = first;
        invalid.total_amount += 1.0;
        assert(!sales_valid_transaction(&invalid));
    }
    sales_database_free(&database);
    puts("Sales core unit tests passed.");
    return 0;
}

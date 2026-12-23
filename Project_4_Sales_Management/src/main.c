#include "analytics.h"
#include "callbacks.h"
#include "display.h"
#include "input.h"
#include "sales_manager.h"
#include "sales_operations.h"
#include "search.h"
#include "sort.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
int main(void)
{
    SalesDatabase database; const char *path=getenv("SALES_DB_PATH"); int choice;
    if (!path || !*path) path="data/runtime/transactions.db";
    sales_database_init(&database);
    if (!sales_load(&database,path)) {
        fputs("Sales database could not be loaded safely. The original file was left untouched.\n", stderr);
        sales_database_free(&database);
        return EXIT_FAILURE;
    }
    while (1) {
        display_sales_menu(); if (!input_read_int("Select option: ",&choice)) break;
        switch(choice) {
        case 1: add_transaction_interactive(&database); break;
        case 2: display_transactions(&database); break;
        case 3: update_transaction_interactive(&database); break;
        case 4: delete_transaction_interactive(&database); break;
        case 5: process_sales_operation_menu(&database); break;
        case 6: callback_menu(&database); break;
        case 7: search_transactions(&database); break;
        case 8: sort_transactions_interactive(&database); break;
        case 9: generate_sales_report(&database); break;
        case 10: (void)sales_save(&database,path); break;
        case 11: if (!sales_load(&database,path)) puts("Reload failed; current in-memory records retained."); break;
        case 0: (void)sales_save(&database,path); sales_database_free(&database); puts("Goodbye."); return 0;
        default: puts("Invalid menu selection."); break;
        }
    }
    (void)sales_save(&database,path); sales_database_free(&database); return 0;
}

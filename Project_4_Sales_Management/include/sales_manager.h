#ifndef SALES_MANAGER_H
#define SALES_MANAGER_H
#include "transaction.h"
void add_transaction_interactive(SalesDatabase *database);
void display_transactions(const SalesDatabase *database);
void update_transaction_interactive(SalesDatabase *database);
void delete_transaction_interactive(SalesDatabase *database);
#endif

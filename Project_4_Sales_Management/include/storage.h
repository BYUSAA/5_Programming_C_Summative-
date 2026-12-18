#ifndef SALES_STORAGE_H
#define SALES_STORAGE_H
#include "transaction.h"
bool sales_save(const SalesDatabase *database, const char *path);
bool sales_load(SalesDatabase *database, const char *path);
#endif

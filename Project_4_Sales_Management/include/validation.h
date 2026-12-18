#ifndef SALES_VALIDATION_H
#define SALES_VALIDATION_H
#include "transaction.h"
bool sales_valid_transaction(const Transaction *transaction);
bool sales_valid_date(const char *date);
#endif

#include "validation.h"
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
bool sales_valid_date(const char *date)
{
    size_t i;
    int year, month, day, maximum_day;
    if (date == NULL || strlen(date) != 10 || date[4] != '-' || date[7] != '-') return false;
    for (i = 0; i < 10; i++) if (i != 4 && i != 7 && !isdigit((unsigned char)date[i])) return false;
    year = (date[0]-'0')*1000 + (date[1]-'0')*100 + (date[2]-'0')*10 + date[3]-'0';
    month = (date[5]-'0')*10 + date[6]-'0';
    day = (date[8]-'0')*10 + date[9]-'0';
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    if (month == 2) {
        bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        maximum_day = leap ? 29 : 28;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) maximum_day = 30;
    else maximum_day = 31;
    return day <= maximum_day;
}
bool sales_valid_transaction(const Transaction *transaction)
{
    if (transaction == NULL || transaction->id <= 0 || transaction->quantity <= 0 ||
        memchr(transaction->product, '\0', sizeof(transaction->product)) == NULL ||
        transaction->product[0] == '\0' || strchr(transaction->product, '|') != NULL ||
        strchr(transaction->product, '\n') != NULL ||
        strchr(transaction->product, '\r') != NULL ||
        !isfinite(transaction->unit_price) || transaction->unit_price < 0.0 ||
        transaction->unit_price >= 1.0e12 || !isfinite(transaction->total_amount) || transaction->total_amount < 0.0 ||
        memchr(transaction->date, '\0', sizeof(transaction->date)) == NULL ||
        !sales_valid_date(transaction->date))
        return false;
    return transaction->total_amount == (double)transaction->quantity * transaction->unit_price;
}

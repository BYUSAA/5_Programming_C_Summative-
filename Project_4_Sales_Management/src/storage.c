#include "storage.h"
#include "validation.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
bool sales_save(const SalesDatabase *database, const char *path)
{
    FILE *file; size_t i; (void)mkdir("data",0755); (void)mkdir("data/runtime",0755);
    file = fopen(path,"w"); if (!file) { perror("Could not write sales database"); return false; }
    for (i=0;i<database->count;i++) { const Transaction *t=&database->items[i];
        if (fprintf(file,"T|%d|%s|%d|%.17g|%.17g|%s\n",t->id,t->product,t->quantity,t->unit_price,t->total_amount,t->date)<0) { perror("Sales database write failed"); fclose(file); return false; }
    }
    if (fclose(file)!=0) { perror("Sales database close failed"); return false; }
    printf("Saved %zu transaction(s) to %s.\n",database->count,path); return true;
}
bool sales_load(SalesDatabase *database, const char *path)
{
    FILE *file=fopen(path,"r"); SalesDatabase loaded; char line[256];
    if (!file) { if (errno==ENOENT) { printf("No saved sales database at %s; starting empty.\n",path); return true; } perror("Could not load sales database"); return false; }
    sales_database_init(&loaded);
    while (fgets(line,sizeof(line),file)) { Transaction item={0}; int consumed=0;
        if (sscanf(line,"T|%d|%63[^|]|%d|%lf|%lf|%10[^|]%n",&item.id,item.product,&item.quantity,&item.unit_price,&item.total_amount,item.date,&consumed)!=6 || (line[consumed]!='\n'&&line[consumed]!='\0') || !sales_valid_transaction(&item) || item.total_amount != transaction_total(&item) || !sales_append(&loaded,&item)) {
            fprintf(stderr,"Invalid or duplicate transaction in %s.\n",path); sales_database_free(&loaded); fclose(file); return false;
        }
    }
    if (ferror(file)) { perror("Sales database read failed"); sales_database_free(&loaded); fclose(file); return false; }
    fclose(file); sales_database_free(database); *database=loaded;
    printf("Loaded %zu transaction(s) from %s.\n",database->count,path); return true;
}

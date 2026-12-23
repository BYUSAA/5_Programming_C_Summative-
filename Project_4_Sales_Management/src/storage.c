#define _POSIX_C_SOURCE 200809L
#include "storage.h"
#include "validation.h"
#include <errno.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Write the replacement beside the database and rename only after a full flush. */
bool sales_save(const SalesDatabase *database, const char *path)
{
    FILE *stream = NULL;
    int descriptor = -1;
    char *temporary_path = NULL;
    size_t path_length, index;
    bool success = false;

    if (database == NULL || path == NULL || path[0] == '\0') {
        fprintf(stderr, "Invalid sales database or destination path.\n");
        return false;
    }
    (void)mkdir("data", 0755);
    (void)mkdir("data/runtime", 0755);

    path_length = strlen(path);
    if (path_length > SIZE_MAX - sizeof(".tmp.XXXXXX")) {
        fprintf(stderr, "Sales database path is too long.\n");
        return false;
    }
    temporary_path = malloc(path_length + sizeof(".tmp.XXXXXX"));
    if (temporary_path == NULL) {
        perror("Could not allocate temporary sales database path");
        return false;
    }
    (void)snprintf(temporary_path, path_length + sizeof(".tmp.XXXXXX"),
                   "%s.tmp.XXXXXX", path);

    descriptor = mkstemp(temporary_path);
    if (descriptor < 0) {
        perror("Could not create temporary sales database");
        goto cleanup;
    }
    stream = fdopen(descriptor, "w");
    if (stream == NULL) {
        perror("Could not open temporary sales database stream");
        goto cleanup;
    }
    descriptor = -1;

    for (index = 0; index < database->count; index++) {
        const Transaction *transaction = &database->items[index];
        if (fprintf(stream, "T|%d|%s|%d|%.17g|%.17g|%s\n",
                    transaction->id, transaction->product,
                    transaction->quantity, transaction->unit_price,
                    transaction->total_amount, transaction->date) < 0)
            goto write_error;
    }
    if (fflush(stream) != 0 || fsync(fileno(stream)) != 0)
        goto write_error;
    if (fclose(stream) != 0) {
        stream = NULL;
        perror("Could not close temporary sales database");
        goto cleanup;
    }
    stream = NULL;

    if (rename(temporary_path, path) != 0) {
        perror("Could not atomically replace sales database");
        goto cleanup;
    }
    printf("Saved %zu transaction(s) to %s.\n", database->count, path);
    success = true;
    goto cleanup;

write_error:
    perror("Could not write temporary sales database");

cleanup:
    if (stream != NULL)
        (void)fclose(stream);
    if (descriptor >= 0)
        (void)close(descriptor);
    if (!success && temporary_path != NULL)
        (void)unlink(temporary_path);
    free(temporary_path);
    return success;
}

bool sales_load(SalesDatabase *database, const char *path)
{
    FILE *file;
    SalesDatabase loaded;
    char line[256];

    if (database == NULL || path == NULL || path[0] == '\0') {
        fprintf(stderr, "Invalid sales database or source path.\n");
        return false;
    }
    file = fopen(path, "r");
    if (file == NULL) {
        if (errno == ENOENT) {
            printf("No saved sales database at %s; starting empty.\n", path);
            return true;
        }
        perror("Could not load sales database");
        return false;
    }

    sales_database_init(&loaded);
    while (fgets(line, sizeof(line), file) != NULL) {
        Transaction transaction = {0};
        int consumed = 0;
        size_t length = strlen(line);

        if (length == 0 ||
            (line[length - 1] != '\n' && !feof(file)) ||
            sscanf(line, "T|%d|%63[^|]|%d|%lf|%lf|%10[^|]%n",
                   &transaction.id, transaction.product,
                   &transaction.quantity, &transaction.unit_price,
                   &transaction.total_amount, transaction.date,
                   &consumed) != 6 ||
            (line[consumed] != '\n' && line[consumed] != '\0') ||
            !sales_valid_transaction(&transaction) ||
            !sales_append(&loaded, &transaction)) {
            fprintf(stderr, "Invalid, truncated or duplicate transaction in %s.\n", path);
            sales_database_free(&loaded);
            fclose(file);
            return false;
        }
    }
    if (ferror(file)) {
        perror("Sales database read failed");
        sales_database_free(&loaded);
        fclose(file);
        return false;
    }
    if (fclose(file) != 0) {
        perror("Sales database close failed");
        sales_database_free(&loaded);
        return false;
    }

    sales_database_free(database);
    *database = loaded;
    printf("Loaded %zu transaction(s) from %s.\n", database->count, path);
    return true;
}

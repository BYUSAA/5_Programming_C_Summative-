#include "path_utils.h"
#include "document_analyzer.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

bool build_report_path(char *destination, size_t size, const char *input_path,
                       size_t input_index)
{
    const char *base;
    char stem[PATH_MAX_LEN];
    size_t length, index;
    int written;

    if (destination == NULL || size == 0 || input_path == NULL ||
        input_path[0] == '\0' || input_index == 0)
        return false;

    base = strrchr(input_path, '/');
    base = base == NULL ? input_path : base + 1;
    length = strlen(base);
    if (length == 0 || length >= sizeof(stem))
        return false;
    memcpy(stem, base, length + 1);

    {
        char *dot = strrchr(stem, '.');
        if (dot != NULL && dot != stem)
            *dot = '\0';
    }

    /* Keep report names portable and prevent path separator injection. */
    for (index = 0; stem[index] != '\0'; index++) {
        unsigned char character = (unsigned char)stem[index];
        if (!isalnum(character) && character != '_' && character != '-' &&
            character != '.')
            stem[index] = '_';
    }

    (void)mkdir("reports", 0755);
    (void)mkdir("reports/generated", 0755);
    written = snprintf(destination, size,
                       "reports/generated/%s_file%zu_report.txt",
                       stem, input_index);
    return written > 0 && (size_t)written < size;
}

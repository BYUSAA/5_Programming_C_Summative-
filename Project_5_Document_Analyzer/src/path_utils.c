#include "path_utils.h"
#include "document_analyzer.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
bool build_report_path(char *destination, size_t size, const char *input_path)
{
    const char *base = strrchr(input_path, '/');
    char stem[PATH_MAX_LEN];
    size_t length;
    int written;
    base = base ? base + 1 : input_path;
    length = strlen(base);
    if (length >= sizeof(stem)) return false;
    memcpy(stem, base, length + 1);
    char *dot = strrchr(stem, '.');
    if (dot != NULL && dot != stem) *dot = '\0';
    (void)mkdir("reports", 0755);
    (void)mkdir("reports/generated", 0755);
    written = snprintf(destination, size, "reports/generated/%s_report.txt", stem);
    return written > 0 && (size_t)written < size;
}

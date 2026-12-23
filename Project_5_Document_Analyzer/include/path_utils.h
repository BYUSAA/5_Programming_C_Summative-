#ifndef PATH_UTILS_H
#define PATH_UTILS_H
#include <stdbool.h>
#include <stddef.h>
bool build_report_path(char *destination, size_t size, const char *input_path,
                       size_t input_index);
#endif

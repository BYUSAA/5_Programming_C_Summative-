#ifndef SALES_INPUT_H
#define SALES_INPUT_H
#include <stdbool.h>
#include <stddef.h>
bool input_read_line(const char *prompt, char *buffer, size_t size);
bool input_read_text(const char *prompt, char *buffer, size_t size);
bool input_read_int(const char *prompt, int *value);
bool input_read_double(const char *prompt, double *value);
#endif

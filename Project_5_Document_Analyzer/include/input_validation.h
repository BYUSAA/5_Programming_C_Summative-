#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H
#include <stdbool.h>
#include <stddef.h>
bool valid_keyword(const char *keyword);
bool copy_argument(char *destination, size_t size, const char *source);
#endif

#include "input.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
bool input_read_line(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int character;
    if (prompt) { printf("%s", prompt); fflush(stdout); }
    if (fgets(buffer, (int)size, stdin) == NULL) return false;
    length = strlen(buffer);
    if (length && buffer[length - 1] == '\n') buffer[--length] = '\0';
    else {
        character = getchar();
        if (character != '\n' && character != EOF) {
            while (character != '\n' && character != EOF) character = getchar();
            fprintf(stderr, "Input is too long.\n"); return false;
        }
    }
    if (length && buffer[length - 1] == '\r') buffer[length - 1] = '\0';
    return true;
}
bool input_read_text(const char *prompt, char *buffer, size_t size)
{
    while (true) {
        if (!input_read_line(prompt, buffer, size)) return false;
        if (!buffer[0] || strchr(buffer, '|')) { fprintf(stderr, "Enter non-empty text without |.\n"); continue; }
        return true;
    }
}
bool input_read_int(const char *prompt, int *value)
{
    char buffer[128], *end; long parsed;
    while (true) {
        if (!input_read_line(prompt, buffer, sizeof(buffer))) return false;
        errno = 0; parsed = strtol(buffer, &end, 10);
        if (!errno && end != buffer && !*end && parsed >= -2147483647L - 1L && parsed <= 2147483647L) { *value = (int)parsed; return true; }
        fprintf(stderr, "Enter a valid whole number.\n");
    }
}
bool input_read_double(const char *prompt, double *value)
{
    char buffer[128], *end; double parsed;
    while (true) {
        if (!input_read_line(prompt, buffer, sizeof(buffer))) return false;
        errno = 0; parsed = strtod(buffer, &end);
        if (!errno && end != buffer && !*end && parsed >= 0.0 && parsed < 1.0e12) { *value = parsed; return true; }
        fprintf(stderr, "Enter a valid non-negative number.\n");
    }
}

#include "input.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool input_read_line(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int character;
    if (buffer == NULL || size < 2)
        return false;
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buffer, (int)size, stdin) == NULL)
        return false;
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else {
        character = getchar();
        if (character != '\n' && character != EOF) {
            while (character != '\n' && character != EOF)
                character = getchar();
            fprintf(stderr, "Input is too long; please try again.\n");
            return false;
        }
    }
    if (length > 0 && buffer[length - 1] == '\r')
        buffer[length - 1] = '\0';
    return true;
}

bool input_read_text(const char *prompt, char *buffer, size_t size)
{
    while (true) {
        if (!input_read_line(prompt, buffer, size))
            return false;
        if (buffer[0] == '\0') {
            fprintf(stderr, "Value cannot be empty.\n");
            continue;
        }
        if (strchr(buffer, '|') != NULL) {
            fprintf(stderr, "The | character is reserved by the data format.\n");
            continue;
        }
        return true;
    }
}

bool input_read_int(const char *prompt, int *value)
{
    char buffer[128], *end;
    long parsed;
    while (true) {
        if (!input_read_line(prompt, buffer, sizeof(buffer)))
            return false;
        errno = 0;
        parsed = strtol(buffer, &end, 10);
        if (errno == 0 && end != buffer && *end == '\0' && parsed >= -2147483647L - 1L && parsed <= 2147483647L) {
            *value = (int)parsed;
            return true;
        }
        fprintf(stderr, "Enter a valid whole number.\n");
    }
}

bool input_read_double(const char *prompt, double *value)
{
    char buffer[128], *end;
    double parsed;
    while (true) {
        if (!input_read_line(prompt, buffer, sizeof(buffer)))
            return false;
        errno = 0;
        parsed = strtod(buffer, &end);
        if (errno == 0 && end != buffer && *end == '\0' && parsed >= 0.0 && parsed < 1.0e9) {
            *value = parsed;
            return true;
        }
        fprintf(stderr, "Enter a valid non-negative number.\n");
    }
}

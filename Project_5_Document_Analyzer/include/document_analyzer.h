#ifndef DOCUMENT_ANALYZER_H
#define DOCUMENT_ANALYZER_H
#include <stdbool.h>
#include <stddef.h>
#define KEYWORD_MAX 128
#define PATH_MAX_LEN 512

typedef struct {
    size_t thread_number;
    char input_path[PATH_MAX_LEN];
    char keyword[KEYWORD_MAX];
    char report_path[PATH_MAX_LEN];
    size_t lines_processed;
    size_t occurrences;
    size_t matching_lines;
    size_t *matching_line_numbers;
    size_t line_number_capacity;
    bool success;
    char error_message[160];
} DocumentResult;
#endif

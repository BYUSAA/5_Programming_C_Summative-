#define _POSIX_C_SOURCE 200809L
#include "thread_worker.h"
#include "keyword_search.h"
#include "report_writer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *process_document_thread(void *argument)
{
    DocumentResult *result = argument;
    FILE *input;
    if (result == NULL) {
        fprintf(stderr, "[Thread] ERROR: received a null worker result.\n");
        return NULL;
    }
    input = fopen(result->input_path, "r");
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    printf("[Thread %zu] Processing %s\n", result->thread_number, result->input_path);
    if (!input) {
        snprintf(result->error_message, sizeof(result->error_message), "Cannot open input file");
        result->success = false;
        if (write_document_report(result) != 0)
            fprintf(stderr, "[Thread %zu] ERROR: input open failed and failure report could not be written.\n", result->thread_number);
        fprintf(stderr, "[Thread %zu] ERROR: cannot open %s\n", result->thread_number, result->input_path);
        return result;
    }
    while ((length = getline(&line, &capacity, input)) != -1) {
        size_t matches;
        (void)length;
        if (result->lines_processed == (size_t)-1) {
            snprintf(result->error_message, sizeof(result->error_message), "Line counter overflow");
            result->success = false;
            break;
        }
        result->lines_processed++;
        matches = count_keyword_occurrences(line, result->keyword);
        if (matches > (size_t)-1 - result->occurrences) {
            snprintf(result->error_message, sizeof(result->error_message), "Occurrence counter overflow");
            result->success = false;
            break;
        }
        result->occurrences += matches;
        if (matches > 0) {
            size_t *resized;
            size_t next_capacity;
            if (result->matching_lines == result->line_number_capacity) {
                next_capacity = result->line_number_capacity ? result->line_number_capacity * 2 : 8;
                if (next_capacity < result->line_number_capacity || next_capacity > (size_t)-1 / sizeof(size_t)) {
                    snprintf(result->error_message, sizeof(result->error_message), "Matching line number allocation overflow");
                    result->success = false;
                    break;
                }
                resized = realloc(result->matching_line_numbers, next_capacity * sizeof(size_t));
                if (resized == NULL) {
                    snprintf(result->error_message, sizeof(result->error_message), "Could not allocate matching line numbers");
                    result->success = false;
                    break;
                }
                result->matching_line_numbers = resized;
                result->line_number_capacity = next_capacity;
            }
            result->matching_line_numbers[result->matching_lines] = result->lines_processed;
            result->matching_lines++;
        }
    }
    if (ferror(input)) {
        snprintf(result->error_message, sizeof(result->error_message), "Error reading input file");
        result->success = false;
    } else if (result->error_message[0] == '\0') result->success = true;
    free(line);
    if (fclose(input) != 0) {
        snprintf(result->error_message, sizeof(result->error_message), "Error closing input file");
        result->success = false;
    }
    if (write_document_report(result) != 0) {
        snprintf(result->error_message, sizeof(result->error_message), "Could not write report file");
        result->success = false;
    }
    if (result->success) {
        printf("[Thread %zu] Successfully processed %s (%zu line(s), %zu occurrence(s), %zu matching line(s)).\n",
               result->thread_number, result->input_path, result->lines_processed,
               result->occurrences, result->matching_lines);
    } else {
        fprintf(stderr, "[Thread %zu] ERROR: %s (%s)\n", result->thread_number,
                result->input_path, result->error_message);
    }
    return result;
}

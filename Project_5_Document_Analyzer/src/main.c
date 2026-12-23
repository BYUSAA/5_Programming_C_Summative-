#include "document_analyzer.h"
#include "input_validation.h"
#include "path_utils.h"
#include "report_writer.h"
#include "thread_worker.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    const char *keyword;
    size_t count, i, created = 0;
    bool all_success = true;
    pthread_t *threads;
    DocumentResult *results;
    int *thread_created;
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <keyword> <file1> [file2 ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    keyword = argv[1];
    if (!valid_keyword(keyword)) { fprintf(stderr, "Keyword must be non-empty and shorter than %d characters.\n", KEYWORD_MAX); return EXIT_FAILURE; }
    count = (size_t)(argc - 2);
    if (count > 256) { fprintf(stderr, "A maximum of 256 input files is supported.\n"); return EXIT_FAILURE; }
    threads = calloc(count, sizeof(*threads));
    results = calloc(count, sizeof(*results));
    thread_created = calloc(count, sizeof(*thread_created));
    if (!threads || !results || !thread_created) {
        fprintf(stderr, "Memory allocation failed while preparing threads.\n");
        free(threads); free(results); free(thread_created); return EXIT_FAILURE;
    }
    printf("===== MULTI-THREADED DOCUMENT ANALYZER =====\nSearch keyword: %s\nNumber of input files: %zu\n", keyword, count);
    for (i = 0; i < count; i++) {
        int status;
        results[i].thread_number = i + 1;
        if (!copy_argument(results[i].input_path, sizeof(results[i].input_path), argv[i + 2]) ||
            !copy_argument(results[i].keyword, sizeof(results[i].keyword), keyword) ||
            !build_report_path(results[i].report_path, sizeof(results[i].report_path), argv[i + 2], i + 1)) {
            snprintf(results[i].error_message, sizeof(results[i].error_message), "Input path or keyword is too long");
            results[i].success = false;
            fprintf(stderr, "[Thread %zu] ERROR: invalid or excessively long input path.\n", i + 1);
            continue;
        }
        printf("[Thread %zu] Creating worker for %s\n", i + 1, results[i].input_path);
        status = pthread_create(&threads[i], NULL, process_document_thread, &results[i]);
        if (status != 0) {
            snprintf(results[i].error_message, sizeof(results[i].error_message), "pthread_create failed: %s", strerror(status));
            results[i].success = false;
            if (write_document_report(&results[i]) != 0)
                fprintf(stderr, "[Thread %zu] ERROR: could not write thread-creation failure report.\n", i + 1);
            fprintf(stderr, "[Thread %zu] ERROR: worker creation failed: %s\n", i + 1, strerror(status));
        } else {
            thread_created[i] = 1;
            created++;
        }
    }
    for (i = 0; i < count; i++) {
        if (thread_created[i]) {
            int status = pthread_join(threads[i], NULL);
            if (status != 0) {
                /*
                 * A failed join does not establish that the worker has stopped.
                 * Do not inspect/free its result memory; process exit reclaims
                 * the address space and terminates any still-running workers.
                 */
                fprintf(stderr, "[Thread %zu] FATAL: pthread_join failed: %s; aborting safely.\n",
                        i + 1, strerror(status));
                return EXIT_FAILURE;
            } else {
                printf("[Thread %zu] Joined successfully.\n", i + 1);
            }
        }
    }
    printf("\n===== PROCESSING SUMMARY =====\n");
    for (i = 0; i < count; i++) {
        if (!results[i].success) all_success = false;
        printf("%s: %s", results[i].input_path[0] ? results[i].input_path : argv[i + 2], results[i].success ? "Completed" : "Failed");
        if (results[i].error_message[0]) printf(" (%s)", results[i].error_message);
        if (results[i].success) printf(" | %zu lines | %zu occurrences | %zu matching lines", results[i].lines_processed, results[i].occurrences, results[i].matching_lines);
        printf("\n");
    }
    printf("Workers successfully created: %zu/%zu\nReports: reports/generated/\n", created, count);
    for (i = 0; i < count; i++) free(results[i].matching_line_numbers);
    free(threads); free(results); free(thread_created);
    return (created == count && all_success) ? EXIT_SUCCESS : EXIT_FAILURE;
}

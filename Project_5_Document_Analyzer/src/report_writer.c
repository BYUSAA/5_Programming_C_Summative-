#define _POSIX_C_SOURCE 200809L
#include "report_writer.h"
#include "document_analyzer.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int write_document_report(const DocumentResult *result)
{
    char temporary_path[PATH_MAX_LEN + 16];
    FILE *output = NULL;
    int descriptor = -1;
    int written;
    size_t index;
    bool success = false;

    if (result == NULL || result->report_path[0] == '\0' ||
        memchr(result->report_path, '\0', sizeof(result->report_path)) == NULL ||
        memchr(result->input_path, '\0', sizeof(result->input_path)) == NULL ||
        memchr(result->keyword, '\0', sizeof(result->keyword)) == NULL ||
        (result->matching_lines > 0 && result->matching_line_numbers == NULL)) {
        errno = EINVAL;
        return -1;
    }

    written = snprintf(temporary_path, sizeof(temporary_path),
                       "%s.tmp.XXXXXX", result->report_path);
    if (written < 0 || (size_t)written >= sizeof(temporary_path)) {
        errno = ENAMETOOLONG;
        return -1;
    }

    descriptor = mkstemp(temporary_path);
    if (descriptor < 0)
        return -1;

    output = fdopen(descriptor, "w");
    if (output == NULL) {
        int saved_errno = errno;
        (void)close(descriptor);
        (void)unlink(temporary_path);
        errno = saved_errno;
        return -1;
    }
    descriptor = -1; /* FILE owns the descriptor now. */

    if (fprintf(output,
                "DOCUMENT SEARCH REPORT\n"
                "Worker thread: %zu\n"
                "Input file: %s\n"
                "Search keyword: %s\n",
                result->thread_number, result->input_path,
                result->keyword) < 0)
        goto write_error;

    if (fprintf(output,
                "Total lines processed: %zu\n"
                "Keyword occurrences: %zu\n"
                "Lines containing keyword: %zu\n",
                result->lines_processed, result->occurrences,
                result->matching_lines) < 0)
        goto write_error;

    if (fprintf(output, "Matching line numbers: ") < 0)
        goto write_error;
    if (result->matching_lines == 0 && fprintf(output, "None") < 0)
        goto write_error;

    for (index = 0; index < result->matching_lines; index++) {
        size_t line_number = result->matching_line_numbers[index];
        if (line_number == 0 || line_number > result->lines_processed ||
            (index > 0 && line_number <= result->matching_line_numbers[index - 1])) {
            errno = EINVAL;
            goto write_error;
        }
        if (fprintf(output, "%s%zu", index == 0 ? "" : ", ",
                    line_number) < 0)
            goto write_error;
    }

    if (fprintf(output, "\nProcessing status: %s\n",
                result->success ? "SUCCESS" : "FAILED") < 0)
        goto write_error;
    if (result->error_message[0] &&
        fprintf(output, "Error: %s\n", result->error_message) < 0)
        goto write_error;

    if (fflush(output) != 0 || fsync(fileno(output)) != 0)
        goto write_error;
    if (fclose(output) != 0) {
        output = NULL;
        goto cleanup;
    }
    output = NULL;

    /* Publish only a complete report. A partial report never replaces a good one. */
    if (rename(temporary_path, result->report_path) != 0)
        goto cleanup;

    success = true;
    goto cleanup;

write_error:
    {
        int saved_errno = errno == 0 ? EIO : errno;
        (void)fclose(output);
        output = NULL;
        errno = saved_errno;
    }

cleanup:
    if (output != NULL)
        (void)fclose(output);
    if (!success)
        (void)unlink(temporary_path);
    return success ? 0 : -1;
}

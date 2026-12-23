#include "report_writer.h"
#include <stdio.h>
int write_document_report(const DocumentResult *result)
{
    FILE *output = fopen(result->report_path, "w");
    size_t index;
    if (!output) return -1;
    fprintf(output, "DOCUMENT SEARCH REPORT\nWorker thread: %zu\nInput file: %s\nSearch keyword: %s\n",
            result->thread_number, result->input_path, result->keyword);
    fprintf(output, "Total lines processed: %zu\nKeyword occurrences: %zu\nLines containing keyword: %zu\n",
            result->lines_processed, result->occurrences, result->matching_lines);
    fprintf(output, "Matching line numbers: ");
    if (result->matching_lines == 0) fprintf(output, "None");
    for (index = 0; index < result->matching_lines; index++)
        fprintf(output, "%s%zu", index == 0 ? "" : ", ", result->matching_line_numbers[index]);
    fprintf(output, "\nProcessing status: %s\n", result->success ? "SUCCESS" : "FAILED");
    if (result->error_message[0]) fprintf(output, "Error: %s\n", result->error_message);
    if (fclose(output) != 0) return -1;
    return 0;
}

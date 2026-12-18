#include "keyword_search.h"
#include <ctype.h>
#include <string.h>
size_t count_keyword_occurrences(const char *line, const char *keyword)
{
    size_t count = 0, i = 0, j, line_length = strlen(line), keyword_length = strlen(keyword);
    if (keyword_length == 0 || keyword_length > line_length) return 0;
    while (i + keyword_length <= line_length) {
        for (j = 0; j < keyword_length; j++)
            if (tolower((unsigned char)line[i + j]) != tolower((unsigned char)keyword[j])) break;
        if (j == keyword_length) { count++; i += keyword_length; }
        else i++;
    }
    return count;
}

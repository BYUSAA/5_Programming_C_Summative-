#include "keyword_search.h"
#include <ctype.h>
#include <string.h>

size_t count_keyword_occurrences(const char *line, const char *keyword)
{
    size_t count = 0;
    size_t index = 0;
    size_t line_length, keyword_length;

    if (line == NULL || keyword == NULL)
        return 0;

    line_length = strlen(line);
    keyword_length = strlen(keyword);
    if (keyword_length == 0 || keyword_length > line_length)
        return 0;

    while (index <= line_length - keyword_length) {
        size_t offset;

        for (offset = 0; offset < keyword_length; offset++) {
            if (tolower((unsigned char)line[index + offset]) !=
                tolower((unsigned char)keyword[offset]))
                break;
        }

        if (offset == keyword_length) {
            count++;
            index += keyword_length;
        } else {
            index++;
        }
    }

    return count;
}

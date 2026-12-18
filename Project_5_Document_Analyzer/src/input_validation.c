#include "input_validation.h"
#include "document_analyzer.h"
#include <string.h>
bool valid_keyword(const char *keyword) { return keyword != NULL && keyword[0] != '\0' && strlen(keyword) < KEYWORD_MAX; }
bool copy_argument(char *destination, size_t size, const char *source)
{
    size_t length;
    if (!destination || !source || size == 0) return false;
    length = strlen(source); if (length >= size) return false;
    memcpy(destination, source, length + 1); return true;
}

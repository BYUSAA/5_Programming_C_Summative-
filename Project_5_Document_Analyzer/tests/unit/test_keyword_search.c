#include "keyword_search.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    assert(count_keyword_occurrences(NULL, "iot") == 0);
    assert(count_keyword_occurrences("IoT", NULL) == 0);
    assert(count_keyword_occurrences("IoT iot IOT", "iot") == 3);
    assert(count_keyword_occurrences("aaaa", "aa") == 2);
    assert(count_keyword_occurrences("no match", "IoT") == 0);
    assert(count_keyword_occurrences("anything", "") == 0);
    puts("Document analyzer keyword unit tests passed.");
    return 0;
}

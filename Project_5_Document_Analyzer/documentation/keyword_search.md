# Keyword search algorithm

`count_keyword_occurrences()` receives one input line and a keyword.

1. Determine the line and keyword lengths.
2. Return zero if the keyword is empty or longer than the line.
3. Compare each candidate substring case-insensitively.
4. When the complete keyword matches, increment the occurrence count and advance by the full keyword length.
5. Otherwise advance by one character and continue.

The search counts non-overlapping occurrences. For example, keyword `aa` in text `aaaa` produces two occurrences, not three. The worker counts a line once in the matching-line total even if several occurrences appear on that line.

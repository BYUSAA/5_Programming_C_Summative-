# Case-insensitive matching

The implementation normalizes each compared character using `tolower((unsigned char)character)`. The cast to unsigned char avoids undefined behavior when plain char is signed and contains a byte greater than 127.

For ASCII text, `IoT`, `iot` and `IOT` match the same keyword. The implementation is byte-oriented; it is not a Unicode case-folding engine. Use ASCII-compatible text for the specified behavior.

Occurrence counting is non-overlapping. Matching line numbers are 1-based. A line appears once in the matching-line list even when multiple keyword occurrences exist on that line.

# Case-insensitive matching

Each compared character is converted to `unsigned char` before calling `tolower()`. This avoids undefined behavior for negative signed-char values. Matching is byte-oriented and appropriate for the ASCII keywords used in the assignment examples.

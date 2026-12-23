# Student database text format

The database is UTF-8/ASCII-compatible line-oriented text. User text fields cannot contain the pipe delimiter or embedded newline characters.

## Student row

`S|id|first_name|last_name|programme|year_of_study|course_count`

Example:

`S|1001|Ada|Lovelace|Computing|2|1`

## Course row

Each student row is followed immediately by exactly `course_count` course records:

`C|course_code|course_name|marks_obtained|maximum_marks`

Example:

`C|CS101|Introduction to Programming|90|100`

Floating-point values are written with enough precision for round-trip parsing.

## Validation during load

- Student IDs must be positive and unique.
- Student names and programme must be non-empty and contain no pipe/newline.
- Year must be between 1 and 8.
- Course code/name must be non-empty and parseable.
- Marks and maximum marks must be finite; maximum > 0 and marks are within [0, maximum].
- A student row must be followed by the declared number of valid course rows.
- Truncated or extra malformed data is rejected; the previous in-memory database remains unchanged.

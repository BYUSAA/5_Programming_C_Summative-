# Error handling

Input parsing validates whole numbers and non-negative numeric prices. IDs and quantities must be positive; dates must use `YYYY-MM-DD`; duplicate IDs and missing records are reported. File access and dynamic memory failures are checked. Average calculations explicitly handle an empty list.

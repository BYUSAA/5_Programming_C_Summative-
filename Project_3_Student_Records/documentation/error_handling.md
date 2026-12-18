# Error handling

Input is parsed with `strtol()`/`strtod()` and checked for trailing characters and range. Invalid marks, years, IDs and duplicate course codes are rejected. Missing records are reported. `fopen()`, write/close operations and memory allocations are checked. Division by zero is avoided when no course marks are present.

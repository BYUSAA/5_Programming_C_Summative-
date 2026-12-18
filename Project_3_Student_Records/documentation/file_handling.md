# File handling

The runtime database is a text file. Each student starts with `S|id|first|last|programme|year|course_count`; the following `course_count` lines start with `C|code|name|marks|maximum`. The parser validates the record type, field widths, IDs, years and marks. Loading occurs into a temporary database; the existing in-memory database is replaced only after a full successful parse. Missing database is treated as a first run.

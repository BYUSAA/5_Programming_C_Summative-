# File handling and persistence

## Database format

The text database uses one student row followed by that student's course rows. See `data_format.md`.

## Save procedure

1. Validate the database pointer and destination path.
2. Create a unique temporary file beside the target database using `mkstemp()`.
3. Serialize every student and nested course row.
4. Flush the C stream and synchronize the file descriptor.
5. Close the temporary file.
6. Rename the temporary file over the target path.

The temporary file is created in the same directory so that rename is an atomic replacement on the same filesystem. If a write, flush, close or rename fails, the temporary file is removed and the previous database is not truncated.

## Load procedure

Records are read into a separate temporary `StudentDatabase`. Every row is checked for correct type, length, delimiters, ID uniqueness, year, text and marks. If any line is truncated or invalid, the temporary database is freed and the live database is not replaced. On a fully valid file, the old in-memory database is freed and ownership of the loaded database is adopted.

A missing file is treated as a first run and starts an empty database. An unreadable or corrupt file is a real error; the application stops safely instead of starting empty and overwriting the original file.

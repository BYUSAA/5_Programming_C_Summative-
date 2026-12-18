# File handling

Workers open each input independently, use POSIX `getline()` to handle arbitrarily long lines, count lines and matches, check `ferror()`, close the input and write a separate report. Input open/read/close and report write failures are reflected in the worker result.

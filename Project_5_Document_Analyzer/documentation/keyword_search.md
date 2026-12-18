# Keyword search

Each input is processed with `getline()`. The analyzer counts the total number of lines, non-overlapping keyword occurrences and matching lines. The occurrence counter advances by the keyword length after a match, so overlapping matches are not double-counted.

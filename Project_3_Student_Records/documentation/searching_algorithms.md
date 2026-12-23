# Searching algorithms

The search implementation is a manual linear scan; it does not call a library search routine.

For each student, the query is checked as:
1. A complete numeric ID string matching the stored integer ID.
2. A case-insensitive substring of the first name.
3. A case-insensitive substring of the last name.
4. A case-insensitive substring of the programme name.

The search is O(n) in the number of students, plus the bounded string comparisons for each field. A search may return multiple records when a name or programme fragment matches multiple students.

An empty query is treated as matching all records by the string helper; the input layer is expected to require non-empty text for the menu search.

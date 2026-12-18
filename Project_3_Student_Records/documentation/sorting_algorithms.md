# Manual sorting

The application uses an in-place bubble sort (not `qsort()`) by ID, last/first name, overall weighted average (descending), or programme. Bubble sort is O(n²), suitable for a small educational record set and easy to inspect during the demonstration. Student structures are swapped by value; nested course pointers move with their owning student.

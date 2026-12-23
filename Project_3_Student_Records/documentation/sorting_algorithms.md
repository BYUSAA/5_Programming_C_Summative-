# Sorting algorithms

The application implements bubble sort directly; it does not use `qsort()`.

Supported orderings:
1. Student ID ascending.
2. Last name ascending, then first name ascending.
3. Weighted average descending.
4. Programme name ascending.

For each pass, adjacent records are compared and swapped when out of order. The algorithm is O(n^2) time and O(1) additional storage because it uses one temporary `Student` value for a swap. Moving a `Student` structure copies its course pointer along with its scalar fields; ownership remains with exactly one array slot at each point in the swap, and the underlying course allocation is not duplicated or freed.

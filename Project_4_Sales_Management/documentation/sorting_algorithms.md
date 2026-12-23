# Sorting algorithms

The interactive sort option uses a manual bubble-sort loop. The comparison function is selected at runtime and passed into `sort_transactions_with_callback()`.

Supported order:
1. Transaction ID ascending.
2. Product name ascending (case-insensitive).
3. Total amount ascending.
4. Total amount descending.

The comparator returns negative, zero or positive according to the relative order of two records. The bubble-sort routine swaps adjacent structures when the comparator returns a positive result. Time complexity is O(n^2); auxiliary storage is O(1). No `qsort()` is used.

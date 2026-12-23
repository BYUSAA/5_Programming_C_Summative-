# Callback implementation

## Predicate callback

`transaction_predicate_t` accepts a transaction pointer and a context pointer and returns true/false. The context carries the criterion without global variables.

Examples:
- `predicate_amount_above` receives a pointer to a minimum amount.
- `predicate_product_match` receives a product-search string.

`filter_transactions()` invokes the supplied predicate for every transaction and displays matches. `count_transactions()` invokes the same callback contract and returns the number of matches without displaying each item.

## Comparator callback

`transaction_compare_t` accepts two transaction pointers and returns an ordering result. The implementation includes amount ascending and amount descending comparators. The manual bubble-sort function receives the selected comparator and calls it to decide whether adjacent records need swapping.

## Callback flow

1. The menu reads a filter/sort option and its context.
2. The user-facing function passes the callback pointer and context to the generic routine.
3. The generic routine invokes the callback for each relevant record.
4. The returned count or sorted list is displayed.

Callbacks are explicit function parameters, not functions that happen to be named “callback”.

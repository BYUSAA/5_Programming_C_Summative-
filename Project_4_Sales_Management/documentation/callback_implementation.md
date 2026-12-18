# Callback functions

`transaction_predicate_t` and `transaction_compare_t` are callback types. Filtering/counting functions receive a predicate pointer, context pointer and invoke the predicate for each record. Sorting receives a comparator callback and invokes it to order records.

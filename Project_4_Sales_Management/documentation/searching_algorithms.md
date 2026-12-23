# Searching algorithms

The search operation uses a manual linear scan over the transaction array. For each transaction it checks:
- A complete numeric string against the integer transaction ID.
- The query as a case-insensitive substring of the product name.
- The query against a formatted exact total-amount value.

The search is O(n) in the number of transactions. It can return multiple rows when a product fragment matches more than one transaction. This implementation deliberately avoids library sorting/search convenience routines so the assessment's manual-algorithm requirement remains visible.

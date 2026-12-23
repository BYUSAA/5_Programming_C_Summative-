# Transaction structure

The `Transaction` structure in `include/transaction.h` contains:

| Field | Type | Purpose |
|---|---|---|
| `id` | int | Unique positive transaction ID |
| `product` | bounded char array | Product name |
| `quantity` | int | Positive units sold |
| `unit_price` | double | Finite, non-negative price per unit |
| `total_amount` | double | Calculated quantity multiplied by unit price |
| `date` | bounded char array | Valid calendar date `YYYY-MM-DD` |

`SalesDatabase` stores a pointer to the dynamic array, record count and allocated capacity. The database owns the array. Transactions contain fixed-size fields so each record can be moved/swapped without transferring nested dynamic pointers.

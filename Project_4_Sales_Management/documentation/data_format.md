# Sales transaction file format

Each non-empty database line represents one transaction:

`T|id|product|quantity|unit_price|total_amount|YYYY-MM-DD`

Example:

`T|501|Notebook|3|12.5|37.5|2026-12-18`

Rules:
- ID > 0 and unique.
- Product non-empty and cannot contain pipe or newline.
- Quantity > 0.
- Unit price is finite and at least zero.
- Total is validated against quantity x unit price on load.
- Date is a valid calendar date in YYYY-MM-DD format.

The loader rejects truncated, malformed or duplicate records and preserves the previous in-memory database.

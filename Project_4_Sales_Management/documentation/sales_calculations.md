# Sales calculations

For each transaction:

`total_amount = quantity * unit_price`

For the complete database:
- Total revenue = sum of all transaction totals.
- Average transaction value = total revenue / transaction count (0 when count is zero).
- Highest transaction = maximum transaction total (0 when empty).
- Lowest transaction = minimum transaction total (0 when empty).
- Total units = sum of all quantities.
- Selected product revenue = sum of totals for product names matching the selected product case-insensitively.

The report displays a generation timestamp and writes the same summary to a unique file under `reports/generated/`.

# Transaction management

## Create

The user enters ID, product, quantity, unit price and date. The application computes total amount rather than trusting a user-entered total. It validates all fields and rejects duplicates before appending.

## Read

The display operation prints ID, product, quantity, unit price, total and date. Empty databases are reported explicitly.

## Update

The update routine first locates the original transaction, then reads all replacement fields into a candidate copy. It validates field lengths, quantity, finite/non-negative price, product text and calendar date before assigning the candidate back to the database. Invalid input leaves the original record unchanged.

## Delete

The delete routine finds the ID, shifts later array elements into the gap, reduces count and leaves storage ownership with the database. The database array is freed during shutdown.

## Total calculation

`transaction_total()` returns quantity multiplied by unit price. The total is recomputed after add/update and checked when loading from disk.

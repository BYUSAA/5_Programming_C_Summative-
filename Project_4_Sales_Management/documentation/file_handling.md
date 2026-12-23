# File handling and persistence

## Transaction format

Each transaction is serialized as:

`T|id|product|quantity|unit_price|total_amount|YYYY-MM-DD`

User product text rejects the pipe delimiter and line breaks to preserve the row structure.

## Save

The save routine creates a unique sibling temporary file with `mkstemp()`, serializes every row, flushes and synchronizes the file, closes it, and atomically renames it over the destination. If a write/flush/close/rename fails, the temporary file is removed and the previous database is preserved.

## Load

A new temporary `SalesDatabase` is constructed. Every line is parsed, checked for complete syntax, validated and checked for duplicate IDs. The stored total must match quantity multiplied by price. The live database is replaced only after the whole file has loaded successfully.

A missing file starts a new empty database. A malformed or truncated file produces a non-zero startup failure and is not overwritten automatically.

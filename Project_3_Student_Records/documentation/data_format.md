# Runtime data format

Fields are pipe-delimited and user text rejects the `|` character and newlines. Example:

```text
S|1001|Ada|Lovelace|Computing|2|1
C|CS101|Programming|90|100
```

The runtime path defaults to `data/runtime/students.db` and can be overridden with `STUDENT_DB_PATH`.

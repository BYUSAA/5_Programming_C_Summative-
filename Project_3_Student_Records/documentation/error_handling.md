# Error handling

| Condition | Expected handling |
|---|---|
| Duplicate or non-positive student ID | Registration rejected without changing data |
| Year outside 1-8 | Registration/update rejected |
| Duplicate course code | Course addition rejected |
| Marks negative, above maximum, NaN or infinity | Marks rejected |
| Student/course lookup missing | Explain missing ID/code and return to menu |
| Dynamic allocation failure | Keep previous pointer/data valid and report failure |
| Student delete not found | No data change |
| Missing database file | Start with an empty database for first run |
| Corrupted/truncated database | Fail closed; do not overwrite the original file |
| Save temporary file cannot be created/written | Remove temporary output and keep prior database |
| Unknown menu choice | Report invalid option and continue |

The save and load paths are designed to avoid silent data loss. Do not catch a corrupt database by saving an empty replacement.

# Error handling and validation

| Condition | Response |
|---|---|
| Invalid/duplicate transaction ID | Reject add/update without mutation |
| Quantity <= 0 | Reject transaction |
| Negative, NaN or infinite unit price | Reject transaction |
| Invalid calendar date | Reject transaction |
| Product contains delimiter/newline or is too long | Reject input |
| Missing transaction ID for update/delete | Report not found |
| Invalid function-pointer menu index | Reject operation |
| Invalid callback operation | Reject and return to menu |
| Empty database | Display empty state and zero-safe summary |
| Memory growth fails | Keep prior allocation/data intact |
| Report directory/file cannot be created | Report file-system error and remove incomplete temporary file |
| Database is corrupt/truncated | Fail closed without replacing the original file |

Input and calculation errors should not partially update a transaction.

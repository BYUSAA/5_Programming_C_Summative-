# Error handling

| Condition | Response |
|---|---|
| No keyword or no input file | Print usage and exit non-zero |
| Empty/overlong keyword | Reject before thread creation |
| More than 256 files | Reject before allocation |
| Input path too long | Mark the file failed and report validation error |
| Top-level allocation fails | Free successful allocations and exit non-zero |
| `pthread_create()` fails | Record error and attempt a FAILED report |
| Input file missing/unreadable | Worker records error and attempts a FAILED report |
| Read/close error | Worker marks result failed |
| Matching-line array growth fails | Preserve original pointer, mark failed and clean up |
| Line/occurrence counter overflow | Mark failed rather than wrap |
| Report temp file cannot be created/written/renamed | Mark failed and remove incomplete temp file |
| `pthread_join()` fails | Fatal fail-stop; do not free memory possibly used by worker |

The process returns success only when all inputs are valid, all required worker threads were created and every worker completed successfully.

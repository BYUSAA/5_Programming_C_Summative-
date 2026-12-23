# Thread lifecycle and status reporting

| Stage | Action | Visible result |
|---|---|---|
| Initialize | Main prepares one result per file | Worker number and paths assigned |
| Create | Main calls `pthread_create()` | Creation message or creation error |
| Process | Worker opens and reads its file | Processing message |
| Analyze | Worker counts occurrences and matching lines | Independent per-file counters |
| Report | Worker publishes its report | Report success or write error |
| Complete | Worker records success/failure and returns | Completion or error message |
| Join | Main calls `pthread_join()` for every created worker | Joined message or fatal join error |
| Summarize | Main reads completed results | Per-file status and overall exit code |

If opening the input fails, the worker records the error and attempts a FAILED report. If report publication fails, the result becomes failed. If a join fails, the main program exits without releasing result memory that may still be in use by a worker.

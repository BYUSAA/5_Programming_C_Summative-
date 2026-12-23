# Document Analyzer system architecture

## Main components

| File | Responsibility |
|---|---|
| `main.c` | Validate arguments, allocate thread/result arrays, create/join workers and display summary |
| `thread_worker.c` | Process one input file and update its own result |
| `keyword_search.c` | Case-insensitive, non-overlapping occurrence counter |
| `path_utils.c` | Sanitize input basename and build unique report path |
| `report_writer.c` | Publish a complete per-file report using a temporary file |
| `input_validation.c` | Validate keyword and bounded command-line copies |

## Concurrency model

The main thread allocates a `pthread_t` slot and one independent `DocumentResult` per input. A worker receives a pointer to its own result structure. It never writes another worker's counters or report. The main thread reads a worker result only after `pthread_join()` succeeds.

## Data flow

```mermaid
flowchart TD
  A[Read keyword and paths] --> B[Validate arguments]
  B --> C[Allocate thread/result arrays]
  C --> D[Initialize one result per file]
  D --> E[pthread_create per valid input]
  E --> F[Worker opens its assigned file]
  F --> G[Read lines and count matches]
  G --> H[Write separate report]
  H --> I[Worker returns]
  I --> J[Main joins created threads]
  J --> K[Display per-file processing summary]
  K --> L[Release allocated memory]
```

## Synchronization

No shared mutable counters or common report stream are used. Each worker has a distinct result structure and report destination; the main thread waits for joins before reading the results. A mutex is therefore not required for result access. Console messages can arrive in a different order due to concurrency; worker numbers and file paths identify them.

## Limits

At most 256 input files are accepted per run. Keyword and input-path buffers are bounded. Matching-line numbers grow dynamically through checked `realloc()`.

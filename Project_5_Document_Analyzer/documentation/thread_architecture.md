# Thread architecture

The main thread handles argument validation, worker creation/joining and the final summary. It does not scan document contents.

Each input has one `DocumentResult` initialized with a 1-based worker number, source path, keyword copy, unique report path, zeroed counters and an initially empty matching-line pointer.

The result array is allocated once before workers start, so the address passed to `pthread_create()` remains stable. Each worker reads one file and updates only its own result. The main thread reads that result only after successful join.

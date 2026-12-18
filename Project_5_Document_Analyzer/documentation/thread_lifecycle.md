# Thread lifecycle

Allocate worker arrays; initialize one result per file; call `pthread_create()`; record only successful thread creations; call `pthread_join()` for every successfully created thread; then print results and release arrays. A failed `pthread_create()` is recorded and does not lead to an invalid join.

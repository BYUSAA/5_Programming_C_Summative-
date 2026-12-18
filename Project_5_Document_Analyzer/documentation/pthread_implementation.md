# POSIX thread implementation

The worker function has the required `void *(*)(void *)` shape. It opens and processes one input document and returns its result pointer. `pthread_create()` errors are reported using the returned error code; `pthread_join()` waits for every created worker. Workers have no shared writable buffers, so a mutex is not required for the per-file counters or reports.

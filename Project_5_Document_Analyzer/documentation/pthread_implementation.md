# POSIX pthread implementation

## Thread creation

The main program creates arrays for `pthread_t` handles and `DocumentResult` records. For each valid path it calls:

`pthread_create(&threads[i], NULL, process_document_thread, &results[i])`

The last parameter is the address of the per-file result. The worker follows the POSIX entry-point signature:

`void *process_document_thread(void *argument)`

It converts the argument to a `DocumentResult *`, processes that input and returns.

## Joining

The main program calls `pthread_join(threads[i], NULL)` only when the corresponding creation flag is set. A successful join establishes that the worker has stopped before the main thread reads the result or releases its matching-line array.

## Failure behavior

A failed creation is recorded against that file and a FAILED report is attempted. A failed join is treated as fatal: the main program exits without freeing result memory that might still be accessed by a worker. The operating system reclaims the process memory when the process terminates.

## Synchronization decision

Workers own separate result structures and separate reports. There is no shared mutable counter or shared report stream. The main thread reads result structures only after join, so a mutex is not needed for this data model. The terminal can show worker messages in different orders because processing is concurrent.

# Thread architecture

One POSIX worker thread is created per input path. Each worker receives a pointer to its unique `DocumentResult`, containing bounded copies of the input path and keyword plus its own counters and output path. The main thread does not read a result until after joining its worker.

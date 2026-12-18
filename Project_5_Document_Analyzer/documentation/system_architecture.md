# System architecture

The main thread validates the command line, allocates one `DocumentResult` and one `pthread_t` slot per input file, starts one worker per valid input and joins every successfully created thread before printing the summary. Each worker reads only its assigned file, updates only its own result structure and writes its own report. No shared result counters or shared file streams are used.

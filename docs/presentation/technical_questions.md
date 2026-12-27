# Technical questions and preparation answers

Use these as revision notes, not as a script to memorize. Be able to explain each answer using the actual source files and demonstrate the behavior in the running program.

## Project 1 - Arduino Occupancy Monitoring

### Why use a structure?
An `OccupancyRecord` groups related state: current occupancy, maximum capacity and accepted/rejected event counters. Passing a pointer lets multiple functions update/read one consistent record instead of copying independent values.

### Why use a pointer and dynamic allocation for one record?
The assignment requires pointers and dynamic allocation. The record is allocated once with `malloc()`, checked for NULL and retained for the lifetime of the embedded application. It is a fixed-size allocation and does not grow at runtime, which is appropriate for the Uno's limited SRAM.

### Why use INPUT_PULLUP?
The Uno provides an internal pull-up resistor, so an open button reads HIGH and a pressed button connected to GND reads LOW. This avoids a floating input and reduces external components.

### Why use millis() instead of delay()?
`delay()` blocks the loop and prevents prompt button sampling. `millis()` allows the loop to continue reading inputs while checking elapsed time for debounce and LCD refresh. Unsigned elapsed-time subtraction also handles millis rollover for short intervals.

### How do you prevent occupancy errors?
Entry is accepted only when current occupancy is below maximum capacity. Exit is accepted only when current occupancy is above zero. These checks preserve the invariant `0 <= occupancy <= capacity`.

## Project 2 - Linux System Health Manager

### How is CPU usage calculated?
The application reads aggregate CPU counters from `/proc/stat` twice. It calculates deltas between samples and uses the difference between total and idle time to calculate utilization percentage.

### Why use free and df?
`free` provides memory totals and available memory. `df` provides used/available capacity for mounted filesystems. These commands are standard Linux utilities and avoid implementing filesystem/memory kernel interfaces manually.

### Why is process termination restricted?
A wrong PID can kill a critical service or the current shell. The monitor refuses termination as root, rejects protected PIDs, checks existence and ownership, displays the target command and asks for exact YES confirmation. It sends SIGTERM only, which requests a graceful exit.

### Why keep an activity log?
The log provides an audit trail of menu actions, warnings, process requests and generated reports. Clearing is confirmation-gated, and the clear event itself is logged after truncation.

## Project 3 - Student Academic Records

### Why use nested dynamic arrays?
The number of students is not known in advance, and each student can take a different number of courses. A dynamic student array and a dynamic course array per student avoid arbitrary fixed record limits.

### How do you avoid realloc() losing the original pointer?
The result of `realloc()` is first stored in a temporary pointer. The owning pointer is updated only if the allocation succeeds. If it fails, the original allocation remains valid.

### How is the weighted average calculated?
The weighted average is `100 * sum(obtained marks) / sum(maximum marks)`. This accounts for courses with different maximum marks. A score of 50% or above is a pass.

### Why implement bubble sort manually?
The assignment asks for manual sorting. Bubble sort repeatedly compares adjacent records and swaps them if they are out of order. It takes O(n²) time and O(1) extra memory, which is simple to explain for a small academic dataset.

### How does file persistence avoid corrupting a good database?
Save writes to a unique temporary file in the same directory, flushes/synchronizes it, closes it and atomically renames it over the destination. Load parses into a separate temporary database and replaces live memory only when the entire file passes validation.

## Project 4 - Sales Transaction Processing

### What is a function pointer?
A function pointer stores the address of a function with a compatible signature. The sales menu stores compatible calculations in an operation table and invokes the selected function through that pointer at runtime.

### What is a callback?
A callback is a function passed to another function to be invoked later. The transaction filter/count routines receive a predicate pointer and context, then call that predicate for each transaction. The manual sort routine receives a comparator callback.

### Why pass a context pointer to a predicate?
The same generic filter function can apply different criteria without global variables. For example, one predicate receives a minimum amount through context; another receives product text.

### How are totals calculated?
The program calculates total amount as quantity multiplied by unit price. It does not trust a user-entered total, and it validates IDs, quantity, finite/non-negative price and calendar date.

## Project 5 - Multi-threaded Document Analyzer

### Why use one thread per file?
The input files can be processed independently. Each worker opens and scans one file, updates its own result structure and writes its own report. This allows the work to proceed concurrently.

### Why is a mutex not required for result counters?
Each thread writes only to its own `DocumentResult`. The main thread reads that result only after `pthread_join()` succeeds. There is no shared mutable counter or common report stream to protect.

### Why call pthread_join()?
Join waits for the corresponding worker to finish. It also ensures the main thread does not read or free a result array while the worker may still be updating it.

### How are matching lines counted?
The keyword counter performs case-insensitive ASCII matching and counts non-overlapping occurrences. The worker increments the matching-line count once per line with at least one occurrence and stores its 1-based line number.

### How do you avoid reports overwriting each other?
The report name combines a sanitized input basename with the input argument index. Report data is first written to a unique temporary file and renamed into place only after the full write succeeds.

## General assessment questions

### How do unit tests differ from integration tests?
Unit tests exercise a small function or module with controlled inputs. Integration tests run multiple modules together through the real application flow, such as CRUD plus persistence or thread processing plus report writing.

### What does AddressSanitizer test?
It can detect memory misuse in the exercised test paths, including out-of-bounds access and use-after-free. It does not prove that every possible execution is defect-free.

### What does a successful Arduino compile prove?
It proves the source compiles for the selected board/core and libraries. It does not prove that the live Wokwi simulation has been started or that the LCD display, buttons and LEDs have been manually exercised. Those require a real simulation.

### What evidence is still your responsibility?
You must capture the actual Wokwi simulation, run the applications in your own Windows Surface/Ubuntu WSL environment, and perform or record the required 10-15-minute individual presentation.

# Function pointers

`sales_operation_t` is a pointer type for functions receiving a transaction array and its count and returning a numeric result. The process menu stores five operation functions in an array and invokes the selected operation through the function pointer at runtime.

# Testing strategy

Use strict C compiler warnings; test each project in isolation; use temporary data files for persistence tests; verify positive and negative paths; validate Bash syntax and run ShellCheck when installed; run GitHub Actions after push. For memory-sensitive C projects, use AddressSanitizer/UndefinedBehaviorSanitizer where supported, and Valgrind where installed. Arduino must be verified in Tinkercad separately.

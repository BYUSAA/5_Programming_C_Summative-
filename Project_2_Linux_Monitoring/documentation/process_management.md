# Process management

Process search accepts a process name or PID. Termination requires a positive integer PID, rejects PID 0/1, the manager shell and its parent, checks that the process is owned by the current user and requires the exact response `YES`. It sends SIGTERM only.

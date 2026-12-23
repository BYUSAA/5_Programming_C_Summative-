# Process inspection and safe management

## Listing and searching

Option 5 displays a process table sorted by CPU usage and accepts a search term. Numeric input is treated as a PID; other input is matched case-insensitively against the process table. The displayed columns include PID, owner, CPU percentage, memory percentage, process state and command name.

## Termination controls

Option 6 sends SIGTERM only after the target has passed all checks:

1. The monitor refuses the operation entirely if running as root.
2. The PID must be a positive decimal integer of a supported length.
3. PID 0, PID 1, the current monitor shell and its parent shell are protected.
4. `kill -0` checks that the process exists and is accessible.
5. `ps` confirms that the target belongs to the current user.
6. The program displays the target process and asks the user to type exactly `YES`.
7. Existence and ownership are rechecked immediately before sending SIGTERM.
8. The result is recorded in the activity log.

The application never sends SIGKILL. SIGTERM asks a process to exit cleanly; a process may take time to stop.

## Safe demonstration

Use a disposable process created in a second terminal:

```bash
nohup sleep 300 >/tmp/monitor-demo.log 2>&1 &
echo "PID: $!"
```

Enter that PID in option 6, confirm the displayed command is `sleep`, then type `YES`. Verify it has exited:

```bash
ps -p YOUR_PID
```

Replace `YOUR_PID` with the actual ID. Do not demonstrate termination using a system service, the WSL init process, desktop shell or an important application.

## Limitations

The ownership check is a conservative safety guard, not a complete process-policy engine. Always inspect the exact PID and command before approving termination.

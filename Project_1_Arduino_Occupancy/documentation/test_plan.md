# Project 1 test plan

Run each case from a reset state. Use a capacity of 10.

| ID | Action | Expected state | Evidence |
|---|---|---|---|
| ARD-01 | Start simulation | 0/10; available 10; green ON; red OFF | LCD + Serial |
| ARD-02 | Press ENTRY once | 1/10; available 9 | LCD + Serial |
| ARD-03 | Press EXIT once | 0/10; available 10 | LCD + Serial |
| ARD-04 | Press ENTRY ten times | 10/10; available 0; green OFF; red ON | LCD + LEDs |
| ARD-05 | Press ENTRY when full | Count remains 10; rejection counter increments | Serial |
| ARD-06 | Press EXIT ten times | 0/10; available 10; green ON; red OFF | LCD + LEDs |
| ARD-07 | Press EXIT when empty | Count remains zero; rejection counter increments | Serial |
| ARD-08 | Hold ENTRY for 1 second | Only one event for one stable press | Serial count |
| ARD-09 | Press both buttons separately | Each debounced press is handled without a blocking pause | Serial |
| ARD-10 | Observe periodic refresh | LCD remains correct while loop continues polling | LCD |

## Allocation failure

The NULL-allocation path is implemented and can be reviewed in source. The Wokwi browser simulation does not provide a deterministic way to force `malloc()` to fail for this one-record allocation. Record this as code-path inspection rather than a simulated pass.

## Results policy

Only enter PASS/FAIL in `tests/manual_test_results.md` after running the case in Wokwi. Add screenshot filenames and notes for any deviations.

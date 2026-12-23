# Circuit operation

## Initial state

At startup the dynamically allocated occupancy record is initialized to current occupancy 0, capacity 10, and all accepted/rejected counters zero. The LCD displays:

```text
Inside: 0/10
Available: 10
```

The green LED is ON and red LED is OFF.

## Entry sequence

A stable press on D7 is recognized after the 35 ms debounce interval. If current occupancy is below maximum capacity, the count and accepted-entry counter increase by one. Otherwise the count is unchanged, the rejected-entry counter increases, and Serial prints a capacity error.

## Exit sequence

A stable press on D8 is recognized after the debounce interval. If current occupancy is greater than zero, the count and accepted-exit counter decrease/increase respectively. At zero, the count is unchanged and a rejection is reported.

## Output states

| Occupancy | LCD first line | LCD second line | Green | Red |
|---|---|---|---|---|
| 0 | Inside: 0/10 | Available: 10 | ON | OFF |
| 1-9 | Inside: n/10 | Available: 10-n | ON | OFF |
| 10 | Inside: 10/10 | Available: 0 | OFF | ON |

The output state is derived from the occupancy record after every press. The LCD is refreshed after events and at a 250 ms periodic interval.

## Statistics

Serial output reports occupancy, available spaces, accepted entry count, accepted exit count and rejected entry/exit counts. This makes each state transition auditable during manual testing.

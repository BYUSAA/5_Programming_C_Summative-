# Test plan

Perform each test in a fresh simulation (or reset the Arduino between scenarios where needed). The configured capacity is 10.

- Startup: LCD 0/10, available 10; green ON, red OFF.
- One entry: 1/10 and available 9; exactly one count increment per press.
- One exit after entry: return to 0/10.
- Fill capacity: 10/10; green OFF, red ON.
- Attempt entry at 10: count remains 10 and Serial reports rejection.
- Empty facility: 0/10; green ON, red OFF.
- Attempt exit at 0: count remains 0 and Serial reports rejection.
- Button bounce/hold: a single physical press should produce one event; holding does not repeatedly increment.
- Refresh: display updates without blocking button processing.
- Allocation failure: inspect code path; Tinkercad does not provide a straightforward deterministic malloc-failure injection test.

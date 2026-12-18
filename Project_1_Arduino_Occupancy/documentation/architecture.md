# System architecture

The Arduino Uno continuously polls two active-low push buttons. Each button has independent debounce state (last raw reading, stable reading and last change time). A stable HIGH-to-LOW transition is treated as one press. Entry/exit operations update an allocated `OccupancyRecord` only after validating the capacity boundary. The LED state is derived from occupancy, the LCD is refreshed periodically, and all accepted/rejected actions are written to Serial Monitor.

No `delay()` is used: debounce and LCD refresh intervals are measured with `millis()` and unsigned elapsed-time subtraction, which remains safe across the `millis()` counter rollover for the short intervals used.

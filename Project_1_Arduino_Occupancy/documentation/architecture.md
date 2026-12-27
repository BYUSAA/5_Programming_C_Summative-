# System architecture

## Runtime sequence

1. `setup()` initializes Serial at 9600 baud, LED outputs, two active-low button inputs and the 16x2 LCD.
2. The program allocates one `OccupancyRecord` with `malloc()`. Allocation is checked before the pointer is used.
3. All occupancy fields and accepted/rejected counters are initialized.
4. The LCD and LEDs are set to the zero-occupancy state.
5. `loop()` repeatedly samples both buttons, processes only a stable HIGH-to-LOW transition, updates outputs after events, and refreshes the LCD every 250 ms.

## Module responsibilities

| Function | Responsibility |
|---|---|
| `initializeButton()` | Configure INPUT_PULLUP and initialize debounce state |
| `buttonPressed()` | Detect a debounced press without blocking |
| `validateEntry()` / `validateExit()` | Enforce lower/upper occupancy invariants |
| `registerEntry()` / `registerExit()` | Update counters and emit event/error messages |
| `updateLedStatus()` | Derive red/green outputs from current occupancy |
| `updateOccupancyDisplay()` | Format the two LCD rows |
| `printStatistics()` | Emit counters and current capacity through Serial |

## State transition

```mermaid
flowchart TD
  A[Sample entry and exit buttons] --> B{Debounced ENTRY press?}
  B -- Yes --> C{Current < maximum?}
  C -- Yes --> D[Increment occupancy and accepted entries]
  C -- No --> E[Increment rejected entries and log error]
  B -- No --> F{Debounced EXIT press?}
  D --> F
  E --> F
  F -- Yes --> G{Current > 0?}
  G -- Yes --> H[Decrement occupancy and accepted exits]
  G -- No --> I[Increment rejected exits and log error]
  F -- No --> J[Timed LCD refresh]
  H --> J
  I --> J
  J --> A
```

## Non-blocking timing

Each button stores its last raw reading, stable reading and timestamp of the last transition. The unsigned expression `now - lastChangeMs` handles `millis()` rollover for the short debounce interval. The LCD timer is independent, so display refresh does not delay button sampling. No `delay()` call is used.

## Hardware boundary

The sketch expects a standard parallel HD44780-compatible 16x2 LCD in 4-bit mode and active-low buttons. The checked-in Wokwi diagram is the wiring source of truth. It uses the virtual LCD1602 directly and does not contain a separate contrast potentiometer.

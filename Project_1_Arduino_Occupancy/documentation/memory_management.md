# Structures, pointers and dynamic memory

## OccupancyRecord

The `OccupancyRecord` structure groups:
- Current number of occupants.
- Maximum capacity.
- Accepted entry count.
- Accepted exit count.
- Rejected entry count.
- Rejected exit count.

The fields are bounded integer counters; the maximum capacity is 10.

## Pointer usage

The global `occupancy` pointer refers to the dynamically allocated record. Functions that read the state receive a `const OccupancyRecord *`; functions that modify the state receive an `OccupancyRecord *`. This makes ownership and mutation intent explicit.

## Allocation and failure handling

`setup()` uses `malloc(sizeof(OccupancyRecord))` and checks the returned pointer before any dereference. If allocation fails, the LCD and Serial Monitor report a fatal memory error, green is turned off, red is turned on, and the application remains unavailable.

## Lifetime and release

The Arduino sketch is a continuously running embedded application with no normal exit path. The one small record is intentionally owned for the lifetime of the sketch and is reclaimed by the runtime when the board is reset or powered off. Calling `free()` during ordinary operation would invalidate the record while the loop still depends on it. The allocation is fixed-size, bounded and performed only once, so it does not grow during operation.

## Embedded-memory trade-off

The Uno has limited SRAM. The design allocates a single small structure instead of an unbounded list, uses fixed-size button state, and formats LCD strings into small 17-byte buffers.

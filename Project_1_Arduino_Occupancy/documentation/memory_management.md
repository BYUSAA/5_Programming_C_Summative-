# Structures, pointers and dynamic memory

`OccupancyRecord` groups current/max occupancy and accepted/rejected entry/exit counters. `occupancy` is a pointer to this record; functions that modify occupancy receive the pointer and update the record through it. `setup()` calls `malloc(sizeof(OccupancyRecord))`, checks for `NULL`, initializes every field and keeps the allocation for the life of the running Arduino sketch. The AVR program does not normally terminate, so the allocation remains owned by the application until reset/power-off; there is no useful point to free it during normal operation. The failure path leaves normal operation disabled.

The Uno has limited SRAM. The allocation is deliberately one small fixed-size record rather than an unbounded collection. Allocation failure is reported and the red error indication is activated.

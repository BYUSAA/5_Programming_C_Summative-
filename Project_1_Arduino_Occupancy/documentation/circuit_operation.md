# Circuit operation

The system starts at zero occupants. Each debounced entry press increments the count while it is below `MAX_CAPACITY`; each debounced exit press decrements the count while greater than zero. Entry at full capacity and exit at zero are rejected. The green LED is ON whenever capacity remains; the red LED is ON only at maximum occupancy. The LCD shows `Inside: current/max` and `Available: remaining`. Serial Monitor logs events, rejected operations and running statistics.

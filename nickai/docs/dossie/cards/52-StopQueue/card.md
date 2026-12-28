# StopQueue.h: where people stand who wait for the bus
```cpp
struct Spot { float along = 0, back = 0, turn = 0; };
Spot WaitSpot(int place, unsigned seed);
```
In m and degrees. along: from the bus door along the kerb, away from the bus's direction of travel; back: from the kerb towards the houses; turn: how far the person looks away from the street.
Random: unsigned 32 bit h = seed * 2654435761u + 77u, if h is 0 use 1; next(): h ^= h << 13; h ^= h >> 17; h ^= h << 5; return float(h >> 8) / 16777216.0f. Draw a, b, c in this order.
row = place % 2, col = place / 2 (whole number).
along = 0.9 + 0.95 * col + 0.45 * row + 0.3 * (a - 0.5).
back = 0.9 + 0.85 * row + 0.25 * b.
turn = 70 * (c - 0.5); if place > 0 and seed % 3 == 0 they talk to the person beside them: turn = row == 0 ? 180 : 0.

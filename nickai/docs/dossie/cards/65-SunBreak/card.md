# SunBreak.h: gaps in the clouds let the sun through for a while
```cpp
struct SunState { float sun = 0, goal = 0, left = 0; unsigned rng = 1; };
void SunBreak(SunState& s, float dt, float rain);
```
sun: 0 closed cloud, 1 full sun. Call dt <= 0: change nothing.
Random: next(): rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5 (unsigned; when rng is 0 set it to 1 first). unit() = float(rng >> 8) / 16777216.0f after next().
1. left -= dt. When rain > 0.05f: goal = 0 and left = 20 (no random number is used).
2. Otherwise, when left <= 0: if goal > 0 then goal = 0 and left = 25 + 45 * unit(); else goal = 0.45f + 0.55f * unit() and then left = 35 + 60 * unit().
3. sun moves towards goal by at most dt / 9 (when rain > 0.05f by at most dt / 5) and stops exactly at goal. sun always stays between 0 and 1.

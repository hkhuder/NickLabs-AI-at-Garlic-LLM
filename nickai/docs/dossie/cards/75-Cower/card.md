# Cower.h: some people freeze and duck near a gunshot before they run
```cpp
struct Cower { float left = 0, down = 0; bool done = false; };
bool CowerStep(Cower& s, float dt, unsigned seed, float distance, bool fleeing, float courage);
```
distance: metres to the danger. fleeing: the person has just decided to run. left: seconds the person still ducks. down: 0 stands, 1 fully ducked with the hands over the head. done: this person has already ducked in this scare. Returns true while the person must not run yet.
1. When dt < 0: use dt = 0. When dt > 0.1: use dt = 0.1.
2. When fleeing is false: left = 0 and done = false.
3. When fleeing is true and done is false: done = true, and when distance < 9 and courage < 0.75 and seed % 5 < 3: left = 1.2 + (seed % 11) * 0.2.
4. When left > 0: left -= dt, but never below 0.
5. target = 1 when left > 0.35, otherwise 0.
6. step = 5 * dt when target > down, otherwise step = 2.8 * dt. Move down towards target by step, never past target.
7. Return left > 0.

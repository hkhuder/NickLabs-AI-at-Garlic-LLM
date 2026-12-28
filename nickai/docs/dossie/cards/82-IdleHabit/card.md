# IdleHabit.h: small things people do while they stand
```cpp
struct Habit { int kind = 0; float weight = 0, x = 0, y = 0, z = 0, headPitch = 0, headYaw = 0; bool left = false; };
Habit IdleHabit(float clock, unsigned seed);
```
clock: seconds. weight: 0 to 1, how much the arm follows the target. x, y, z: target of the hand in metres; x forward, y to the side of that hand (outwards is positive), z above the ground. headPitch (down is negative) and headYaw: degrees. The same input always gives the same result. pi = 3.14159265f as a local constant inside the function.
1. unsigned mix(unsigned a) is a helper: a ^= a >> 16; a *= 2246822519u; a ^= a >> 13; a *= 3266489917u; a ^= a >> 16; return a.
2. period = 11 + (seed % 9) (a float, seconds). shifted = clock + (seed % 97) * 0.31f. n = (int)floor(shifted / period). local = shifted - n * period (seconds inside this period).
3. r = mix(seed * 31u + (unsigned)n * 2654435761u). kind = 1 + (int)(r % 5). When (r / 7) % 3 == 0 the person does nothing in this period: return a Habit with all default values.
4. Length of the action by kind: kind 1: 2.6, kind 2: 2.2, kind 3: 1.8, kind 4: 3.2, kind 5: 2.4 (seconds). When local > length: return a Habit with all default values.
5. u = local / length. up = smooth(u / 0.25f), down = smooth((1 - u) / 0.25f), where smooth(v) clamps v to 0..1 and returns v * v * (3 - 2 * v). weight = min(up, down).
6. By kind, set the fields (w means weight):
   - 1, looks at the watch: left = true, x = 0.30, y = -0.02, z = 1.22, headPitch = -24 * w, headYaw = -10 * w.
   - 2, scratches the head: left = false, x = -0.02 + 0.015 * sin(2 * pi * 3.5 * local), y = 0.06, z = 1.70 + 0.02 * sin(2 * pi * 3.5 * local), headPitch = -8 * w, headYaw = 6 * w.
   - 3, straightens the jacket: left = false, x = 0.20, y = -0.10, z = 1.30 - 0.10 * u, headPitch = -14 * w, headYaw = 0.
   - 4, rubs the nose or coughs into the hand: left = false, x = 0.16, y = -0.14, z = 1.56, headPitch = -10 * w + 3 * sin(2 * pi * 2 * local) * w, headYaw = 0.
   - 5, stretches the neck: the arm does nothing. headPitch = 8 * w * sin(2 * pi * u), headYaw = 28 * w * sin(2 * pi * u). At the end set weight = 0.
7. Return the Habit with kind and weight set.

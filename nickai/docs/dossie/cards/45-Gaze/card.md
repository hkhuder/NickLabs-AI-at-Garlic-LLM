# Gaze.h: a seated person looks around now and then
```cpp
struct Gaze { unsigned rng = 1; float yaw = 0, pitch = 0, goalYaw = 0, goalPitch = 0, left = 0; };
Gaze MakeGaze(unsigned seed);
float Next01(Gaze& g);
void StepGaze(Gaze& g, float dt, float windowSide);
```
Degrees and seconds. windowSide: +1 when the window is on the person's right, -1 on the left, 0 without a window.
MakeGaze: rng = seed * 2654435761u + 1u (unsigned 32 bit); if rng is 0 use 1. Then left = 3 * Next01.
Next01: xorshift: rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return float(rng >> 8) / 16777216.0f.
StepGaze: if dt <= 0 return. left -= dt. If left <= 0 choose anew, drawing in exactly this order: a = Next01, b = Next01, c = Next01.
 a < 0.45: straight ahead: goalYaw = (b - 0.5) * 12, goalPitch = -3 + 4 * c.
 a < 0.75: out of the window: goalYaw = windowSide * (35 + 30 * b), goalPitch = -4 + 6 * c.
 otherwise: down at a phone: goalYaw = (b - 0.5) * 8, goalPitch = -24 - 8 * c.
 Then left = 2.5 + 6 * Next01.
Then in every call: k = 1 - exp(-3.5 * dt); yaw += (goalYaw - yaw) * k; pitch += (goalPitch - pitch) * k.

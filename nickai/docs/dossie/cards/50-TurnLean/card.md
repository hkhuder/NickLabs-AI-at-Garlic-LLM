# TurnLean.h: a walking or running body leans into a turn
```cpp
struct TurnLean { float roll = 0, last = 0; bool known = false; };
float StepLean(TurnLean& s, float dt, float yaw, float speed);
```
yaw in degrees, positive to the right; speed in m/s; roll in degrees, positive to the right.
First call (known is false): known = true, last = yaw, return roll. If dt <= 0 return roll.
d = std::remainder(yaw - last, 360.0f); last = yaw. rate = d / dt in degrees per second, limited to [-240, 240].
goal = atan(speed * (rate * pi / 180) / 9.81) in degrees, times 0.8, limited to [-14, 14].
roll += (goal - roll) * (1 - exp(-6 * dt)); return roll.

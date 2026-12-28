# DoorTone.h: warning tone before the bus doors close
```cpp
float DoorToneSample(float t);
std::vector<float> DoorTone(int sampleRate);
```
Three beeps. Beep k (k = 0, 1, 2) starts at 0.28 * k seconds and lasts 0.16 seconds. Inside a beep x = t - 0.28 * k, 0 <= x < 0.16: env = min(1, min(x, 0.16 - x) / 0.008); value = 0.35 * env * (sin(2*pi*1250*x) + 0.25 * sin(2*pi*2500*x)). Everywhere else, also for t < 0, the value is 0.
DoorTone: int(0.8 * sampleRate + 0.5) samples; sample i = DoorToneSample(float(i) / sampleRate).

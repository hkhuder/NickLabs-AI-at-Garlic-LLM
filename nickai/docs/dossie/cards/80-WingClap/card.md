# WingClap.h: the sound of one pigeon flying up
```cpp
std::vector<float> WingClap(int rate, unsigned seed);
```
rate: samples per second. Result: mono samples between -1 and 1. Includes: <vector>, <cmath>, <algorithm>. The same input always gives the same result. pi = 3.14159265f as a local constant.
1. When rate <= 0 return an empty vector.
2. n = (int)(1.1f * rate). Make a vector s of n zeros.
3. Noise: unsigned h = seed * 2654435761u + 12345u; when h == 0 set h = 1. next() does h ^= h << 13; h ^= h >> 17; h ^= h << 5; and returns (h >> 8) / 8388608.0f - 1.0f.
4. There are 9 wing beats, k = 0 to 8. Beat k starts at the time start = 0.115f * k seconds. Its strength is power = 1.0f - 0.09f * k.
5. float low = 0. Loop once over all samples i from 0 to n - 1, t = i / (float)rate:
   a. x = next(). low = low + 0.22f * (x - low).
   b. sum = 0. For each beat k: u = t - start of beat k. Only when u >= 0 and u < 0.09f: e = min(1, u / 0.004f) * exp(-45 * u); sum = sum + power * e.
   c. s[i] = sum * (0.75f * low + 0.25f * x).
6. Let peak be the largest absolute value in s. When peak > 0 multiply every sample by 0.9f / peak.
7. Return s.

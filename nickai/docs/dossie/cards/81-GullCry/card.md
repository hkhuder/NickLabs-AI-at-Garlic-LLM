# GullCry.h: the call of a gull
```cpp
std::vector<float> GullCry(int rate, unsigned seed);
```
rate: samples per second. Result: mono samples between -1 and 1. Includes: <vector>, <cmath>, <algorithm>. The same input always gives the same result. pi = 3.14159265f as a local constant.
1. When rate <= 0 return an empty vector.
2. calls = 3 + seed % 3. tone = 0.92f + 0.16f * ((seed / 3) % 10) / 9.0f. gap = 0.42f.
3. n = (int)((calls * gap + 0.1f) * rate). Make a vector s of n zeros.
4. For each call k from 0 to calls - 1:
   a. begin = (int)(k * gap * rate). len = 0.34f - 0.03f * k (seconds). count = (int)(len * rate). phase = 0.
   b. For j from 0 to count - 1, only while begin + j < n: u = j / (float)count (0 to 1).
      When u < 0.25f: f = 900 + 700 * (u / 0.25f). Otherwise: f = 1600 - 750 * ((u - 0.25f) / 0.75f).
      phase = phase + 2 * pi * f * tone / rate.
      v = sin(phase) + 0.55f * sin(2 * phase) + 0.35f * sin(3 * phase) + 0.15f * sin(4 * phase).
      e = min(1, u / 0.08f) * min(1, (1 - u) / 0.35f).
      s[begin + j] = v * e * (1.0f - 0.12f * k).
5. Let peak be the largest absolute value in s. When peak > 0 multiply every sample by 0.8f / peak.
6. Return s.

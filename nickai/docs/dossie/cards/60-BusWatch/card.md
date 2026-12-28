# BusWatch.h: looking down the street for the bus
```cpp
float BusWatch(unsigned seed, float waited);
```
Returns how far somebody looks towards the coming bus, 0 (not) to 1 (fully). waited in s; when waited <= 0 return 0.
impatience = waited / 60, limited to at most 1. period = 16 - 9 * impatience. look = 1.6 + float(seed % 5) * 0.3.
c = waited + float(seed % 13), c = c - floor(c / period) * period.
When c >= look return 0. x = the smallest of c / 0.4, (look - c) / 0.4 and 1. Return x * x * (3 - 2 * x).

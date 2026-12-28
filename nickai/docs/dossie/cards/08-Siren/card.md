# Siren.h: police siren waveform
```cpp
enum class SirenMode { Wail, Yelp };
struct SirenState { float phase = 0; float time = 0; };   // phase 0..1, time in seconds
float SirenPitch(SirenMode m, float t);                    // Hz
float NextSample(SirenState& s, SirenMode m, float rate);  // one audio sample
```
SirenPitch: period P is 5 s for Wail and 0.3 s for Yelp. x = 0.5 - 0.5*cos(2*pi*t/P). The pitch is 600 + 750*x.
NextSample: f = SirenPitch(m, s.time). Output y = 0.8*sin(2*pi*s.phase) + 0.2*sin(4*pi*s.phase), computed with the phase before it is advanced. Then advance: s.phase += f/rate; while s.phase >= 1 subtract 1; s.time += 1/rate; if s.time >= P (the period of the mode) subtract P. Return y.
Use a constexpr float for pi. Use std::sin and std::cos.

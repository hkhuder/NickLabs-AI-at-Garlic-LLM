#ifndef SWAR2_H
#define SWAR2_H

// 2-bit weight bitvec matvec kernels (q2s_q2i_q2i)
// Tiles of 128 rows, 32 columns per tile. T = rows/128, nb = cols/32.
// q = (q2s/q2i) in 0..3; w = (q - 2) * d; rows = 64*T*32

// register layout: wv = (ulong)GID >> 6; l = LID & 63; nb = cols/32; wt = sw * nb + l;
// ws[0..5] = bitfield packing with 2-bit per column (row A = 2i, row B = 8+2i)

// word k holds columns 6k..6k+5:
// bits 0-1 of word k: column 6k+0 (row A bit 0), column 6k+1 (row A bit 1)
// bits 2-3 of word k: column 6k+2 (row A bit 2), column 6k+3 (row A bit 3)
// bits 4-5 of word k: column 6k+4 (row B bit 4), column 6k+5 (row B bit 5)
// use "m" and "n" as wave sizes from SWAR3_MVS but for 2-bit

#define SWAR2_MVS(NAME, N, WAVES, SPLIT)                                                                    \
    kernel __attribute__((reqd_work_group_size(WAVES, 1, 1)))                                              \
    void NAME(global const uint* restrict w, global const half2v* restrict sc, global const int* restrict x8,     \
              global const float* restrict dx, global const int* restrict init, global float* restrict y,         \
              uint cols, uint rows, uint acc, global const uint* gate) {                                   \
        local float part[(WAVES) * 2 * (N) * 64];                                                           \
        if (gate && *gate) return;                                                                        \
        uint l = LID & 63, nb = cols / 32, wv = __builtin_amdgcn_readfirstlane(LID >> 6);                     \
        global const uint* wt = w + (ulong)l * nb * 192;                                                  \
        global const half2v* sp = sc + (ulong)l * nb * 64 + (ulong)l;                                       \
        float accA[N], accB[N];                                                                           \
        _Pragma("unroll") for (uint t = 0; t < (N); t++) accA[t] = accB[t] = 0.0f;                         \
        for (uint b = sp_ * (WAVES) + wv; b < nb; b += (WAVES) * (SPLIT)) {                                 \
            global const uint* wb = wt + (ulong)b * 192;                                                  \
            uint2v q0 = ((global const uint2v*)wb)[l];                                                    \
            half2v s2 = sp[(ulong)b * 64];                                                               \
            float dA = (float)s2.x, dB = (float)s2.y;                                                     \
            uint ws[4] = {q0.x, q0.y, q0.z, q0.w};                                                        \
            int p[32];                                                                                    \
            _Pragma("unroll") for (uint k = 0; k < 16; k++) {                                            \
                _Pragma("unroll") for (uint i = 0; i < 2; i++) p[2 * k + i] = (int)((ws[k] >> (2 * i)) & 0x00030003u); \
            }                                                                                             \
            p[30] = (int)(((ws[0] >> 14) & 0x00010001u) | ((ws[1] >> 13) & 0x00020002u) | ((ws[2] >> 12) & 0x00040004u)); \
            p[31] = (int)(((ws[3] >> 14) & 0x00010001u) | ((ws[4] >> 13) & 0x00020002u) | ((ws[5] >> 12) & 0x00040004u)); \
            _Pragma("unroll") for (uint t = 0; t < (N); t++) {                                            \
                global const int* xb = x8 + (ulong)t * cols + b * 32;                                      \
                int a = init[t * nb + b];                                                                 \
                _Pragma("unroll") for (uint j = 0; j < 32; j++) SWAR_MAD(a, p[j], xb[j]);                  \
                int lo = (a << 16) >> 16;                                                                 \
                int hi = a - lo;                                                                          \
                float d = dx[t * nb + b];                                                                 \
                accA[t] += (float)lo * (dA * d);                                                            \
                accB[t] += (float)hi * (dB * d);                                                            \
            }                                                                                                                               \
        }                                                                                                                                 \
        _Pragma("unroll") for (uint t = 0; t < (N); t++) {                                                \
            part[(wv * 2 * (N) + 2 * t) * 64 + l] = accA[t];                                             \
            part[(wv * 2 * (N) + 2 * t + 1) * 64 + l] = accB[t];                                            \
        }                                                                                                                                 \
        BARRIER();                                                                                                                      \
        if (wv == 0) {                                                                                        \
            _Pragma("unroll") for (uint t = 0; t < (N); t++) {                                             \
                float ra = 0.0f, rb = 0.0f;                                                               \
                for (uint k = 0; k < (WAVES); k++) {                                                       \
                    ra += part[(k * 2 * (N) + 2 * t) * 64 + l];                                             \
                    rb += part[(k * 2 * (N) + 2 * t + 1) * 64 + l];                                           \
                }                                                                                     \
                rb *= (1.0f / 65536.0f);                                                                   \
                global float* yt = y + ((ulong)sp_ * (N) + t) * rows + tile * 128 + l;                     \
                if ((SPLIT) == 1 && acc) {                                                               \
                    yt[0] += ra;                                                                          \
                    yt[64] += rb;                                                                         \
                } else {                                                                                \
                    yt[0] = ra;                                                                           \
                    yt[64] = rb;                                                                          \
                }                                                                                         \
            }                                                                                                                                 \
        }                                                                                                                                       \
    }

#define SWAR2_SET(N)                                                                 \
    SWAR2_MVS(swar2_mv##N##_w4, N, 4, 1)                                                                    \
    SWAR2_MVS(swar2_mv##N##_w8, N, 8, 1)                                                                    \
    SWAR2_MVS(swar2_mv##N##_w16, N, 16, 1)                                                                 \
    SWAR2_MVS(swar2_mv##N##_w8_s2, N, 8, 2)                                                                 \
    SWAR2_MVS(swar2_mv##N##_w8_s4, N, 8, 4)

SWAR2_SET(1)
SWAR2_SET(2)
SWAR2_SET(3)
SWAR2_SET(4)
#endif
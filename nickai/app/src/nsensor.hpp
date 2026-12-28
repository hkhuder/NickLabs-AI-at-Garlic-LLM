// SPDX-License-Identifier: GPL-3.0-or-later
// Temperatures of the console. libkernel's own functions (sceKernelGetCpuTemperature, sceKernelGetSocSensorTemperature) open /dev/sbi, which ordinary apps do not
// see: they answer 0x80020002 (no such file). GoldHEN can lend an app more rights. They are borrowed for the few microseconds of one reading, every ten seconds, on the
// thread that asks, and given back at once; if giving back ever fails, no further reading is made. Without GoldHEN's help there is simply no reading.
#pragma once
#include "nclock.hpp"
#include "json.hpp"
#include <cerrno>
#include <cstdint>
#include <mutex>
#include <string>
#ifdef __ORBIS__
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
extern "C" int ioctl(int, unsigned long, ...);
#endif
namespace nsensor {
struct Temps { int soc_c = 0, cpu_c = 0; std::string note; };   // 0 = no reading, and the note says why
struct State { std::mutex mu; int fd = -1; bool broken = false; double at = -99; Temps last; std::string note; };
inline State& state() { static State s; return s; }
inline bool sane(int v) { return v > 0 && v < 130; }
#ifdef __ORBIS__
// GoldHEN's interface for apps (GoldHEN Plugins SDK, MIT): system call 500, 0 = version, 2 = more rights, 3 = give them back
struct Rights { uint32_t uid, ruid, rgid, groups; uint64_t paid, caps[2]; void *prison, *cdir, *jdir, *rdir; };
inline long goldhen(unsigned long cmd, void* data) {
    long r; unsigned char failed;
    __asm__ volatile("syscall\n setc %1" : "=a"(r), "=q"(failed) : "0"(500L), "D"(cmd), "S"(data) : "rcx", "rdx", "r8", "r9", "r10", "r11", "memory", "cc");
    return failed ? -r : r;
}
// f runs with borrowed rights; returns false, with the reason in the note, when they are not to be had
template<class F> inline bool borrowed(State& s, F f) {
    if (s.broken) return false;
    auto old = signal(SIGSYS, SIG_IGN);   // without GoldHEN the system call does not exist, and that would end the app
    const long version = -goldhen(0, nullptr);   // it answers 0x100 through the error flag; a kernel without the call answers 78
    signal(SIGSYS, old); if (version < 0x100) { s.note = "GoldHEN did not answer: " + std::to_string(version); return false; }
    Rights keep{}; const uid_t uid = getuid(); const long got = goldhen(2, &keep); if (got < 0) { s.note = "GoldHEN refused: " + std::to_string(got); return false; }
    f(); const long back = goldhen(3, &keep); if (back < 0 || getuid() != uid) { s.broken = true; s.note = "rights were not given back: " + std::to_string(back); return false; }
    return true;
}
#endif
inline Temps read() {
    auto& s = state(); std::lock_guard<std::mutex> l(s.mu);
    const double now = nclock::mono_s(); if (now - s.at < 10) return s.last; s.at = now; Temps t; s.note.clear();
#ifdef __ORBIS__
    int32_t cpu = 0, soc[4][2]{}; int e_open = 0, e_cpu = 0, e_soc[4]{};
    if (borrowed(s, [&] {
        if (s.fd < 0 && (s.fd = ::open("/dev/sbi", O_RDWR)) < 0) { e_open = errno; return; }
        if (ioctl(s.fd, 0x4004a501, &cpu)) e_cpu = errno;
        for (int i = 0; i < 4; i++) { soc[i][0] = i; if (ioctl(s.fd, 0xc008a502, soc[i])) e_soc[i] = errno; }
    })) {
        if (e_open) s.note = "sensor device: error " + std::to_string(e_open);
        else {
            if (!e_cpu && sane(cpu)) t.cpu_c = cpu;
            s.note = "processor " + (e_cpu ? "error " + std::to_string(e_cpu) : std::to_string(cpu)) + ", graphics";
            for (int i = 0; i < 4; i++) { s.note += " " + (e_soc[i] ? "error " + std::to_string(e_soc[i]) : std::to_string(soc[i][1])); if (!e_soc[i] && sane(soc[i][1]) && soc[i][1] > t.soc_c) t.soc_c = soc[i][1]; }
        }
    }
#endif
    t.note = s.note; return s.last = t;
}
}

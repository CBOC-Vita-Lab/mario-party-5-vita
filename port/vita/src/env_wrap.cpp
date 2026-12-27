// envcache (GXV_ENVCACHE, default 0): link wrappers around getenv and the calls that change the environment (port/gx/vgx/include/port/env_cache.h
// has the design and the argument for its exactness).
//   getenv      GXV_ENVCACHE=0: two relaxed loads and a compare in front of the library's getenv, which is called as before.
//               GXV_ENVCACHE=1: a table of answers valid while the environment's generation is unchanged.
//   setenv, unsetenv, putenv    the library's call, then the generation +1 (always, whatever the switch says, so that the switch may be
//               turned on by config.txt after other names were set).
// The wraps are in the CMake link line (-Wl,--wrap=getenv ... ). They catch every reference in the link, the port's, the runtime's and the static
// libraries' (vitaGL, net/), but not calls made inside the C library itself (tzset reading TZ, say): those see the real environment.
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <reent.h>

#include <psp2/kernel/threadmgr.h>

#include "port/env_cache.h"

namespace {
std::atomic<uintptr_t> sEnvLockOwner{0};
int sEnvLockDepth = 0;                   // only touched by the owner
std::atomic<uint32_t> sEnvLockWaits{0};
inline uintptr_t EnvLockSelf() {
    void* p;
    __asm__ volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(p));  // TPIDRURO: unique per thread, never 0
    return reinterpret_cast<uintptr_t>(p);
}
}  // namespace

// Recursive newlib environment lock: prevents _getenv_r / tzset inside libc from racing with setenv/unsetenv/putenv.
extern "C" void __env_lock(struct _reent*) {
    const uintptr_t me = EnvLockSelf();
    if (sEnvLockOwner.load(std::memory_order_acquire) == me) {
        ++sEnvLockDepth;
        return;
    }
    uintptr_t expected = 0;
    bool waited = false;
    for (unsigned tries = 0;
         !sEnvLockOwner.compare_exchange_weak(expected, me, std::memory_order_acquire, std::memory_order_relaxed);
         ++tries) {
        expected = 0;
        waited = true;
        if (tries >= 32) sceKernelDelayThread(50);
    }
    if (waited) sEnvLockWaits.fetch_add(1, std::memory_order_relaxed);
    sEnvLockDepth = 1;
}
extern "C" void __env_unlock(struct _reent*) {
    if (sEnvLockOwner.load(std::memory_order_relaxed) != EnvLockSelf()) return;
    if (--sEnvLockDepth <= 0) {
        sEnvLockDepth = 0;
        sEnvLockOwner.store(0, std::memory_order_release);
    }
}
extern "C" unsigned port_envlock_waits(void) { return sEnvLockWaits.load(std::memory_order_relaxed); }

extern "C" {
char* __real_getenv(const char* name);
int __real_setenv(const char* name, const char* value, int overwrite);
int __real_unsetenv(const char* name);
int __real_putenv(char* string);
void port_log_summary(const char* fmt, ...) __attribute__((weak));
}

namespace {
struct RealGetenv {
    const char* operator()(const char* name) const { return __real_getenv(name); }
};
}  // namespace

extern "C" char* __wrap_getenv(const char* name) {
    return const_cast<char*>(port::envcache::Lookup(name, RealGetenv{}));
}
extern "C" int __wrap_setenv(const char* name, const char* value, int overwrite) {
    const int r = __real_setenv(name, value, overwrite);
    port::envcache::NoteChange();
    return r;
}
extern "C" int __wrap_unsetenv(const char* name) {
    const int r = __real_unsetenv(name);
    port::envcache::NoteChange();
    return r;
}
extern "C" int __wrap_putenv(char* string) {
    const int r = __real_putenv(string);
    port::envcache::NoteChange();
    return r;
}

// One basic-log line (vita_main.c): the switch as the table sees it now, and how many answers it holds.
extern "C" void port_envcache_report(void) {
    if (!port_log_summary) return;
    const uint32_t gen = port::envcache::Generation();
    const bool on = port::envcache::Enabled(gen, RealGetenv{});
    port_log_summary("envcache: GXV_ENVCACHE=%d (%s; environment generation %u, %u answers held)", on ? 1 : 0,
                     on ? "getenv is answered from a table until the next setenv / unsetenv / putenv" : "getenv is the library's, unchanged", gen,
                     on ? port::envcache::LiveEntries() : 0u);
}

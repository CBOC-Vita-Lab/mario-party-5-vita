/* SPDX-License-Identifier: GPL-3.0-or-later */
/* kubridge guard: the two ku* calls the renderer host makes (-Wl,--wrap=kuKernelFlushCaches,--wrap=kuPowerGetSysClockFrequency).
 * libkubridge_stub_weak.a imports are weak, so without kubridge.skprx the stubs answer -1; with an OLDER kubridge (< 0.3.1) that lacks
 * kuPowerGetSysClockFrequency the stub is an unresolved weak import and calling it jumps to PC 0 (prefetch abort at boot: Melee HD FINDINGS BL8,
 * Galaxy kubridge_guard.cpp).  So each wrapper calls kubridge only after reading the import stub and finding the 3-word ARM syscall sequence
 * (mov/movw r12, #imm; svc #0; bx lr); otherwise it answers -1 / does nothing.  No exception handler is installed anywhere (a handler that exits
 * turns a recoverable fault into a lost crash dump). */
#include <psp2/types.h>
#include <stdint.h>
#include "vita_log.h"
#include "vita_options.h"

extern void __real_kuKernelFlushCaches(const void* ptr, SceSize len);
extern int __real_kuPowerGetSysClockFrequency(void);

enum { KU_FLUSH = 0, KU_CLOCK = 1, KU_COUNT = 2 };
static const char* const k_names[KU_COUNT] = { "kuKernelFlushCaches", "kuPowerGetSysClockFrequency" };
static int g_state[KU_COUNT] = { -1, -1 };   /* -1 not looked at yet, 0 not linked, 1 linked */
static int g_logged = 0;

static const void* ku_stub_of(int fn)
{
    /* volatile: the addresses are link-time constants, and the compiler must still read the code behind them */
    const void* volatile stubs[KU_COUNT] = {
        (const void*) &__real_kuKernelFlushCaches,
        (const void*) &__real_kuPowerGetSysClockFrequency,
    };
    return stubs[fn];
}

static int ku_syscall_stub(const void* fn, uint32_t w[3])
{
    const uintptr_t p = (uintptr_t) fn & ~(uintptr_t) 3u;
    if (p == 0) return 0;
    const volatile uint32_t* code = (const volatile uint32_t*) p;
    w[0] = code[0];
    w[1] = code[1];
    w[2] = code[2];
    const int movw = (w[0] & 0xFFF0F000u) == 0xE300C000u;   /* movw r12, #imm16 */
    const int mov  = (w[0] & 0xFFFFF000u) == 0xE3A0C000u;   /* mov r12, #imm */
    return (movw || mov) && w[1] == 0xEF000000u /* svc #0 */ && w[2] == 0xE12FFF1Eu /* bx lr */;
}

static int ku_forced_off(void)
{
    return melee_cfg_int("GXV_KUBRIDGE_OFF", 0) != 0 || melee_cfg_int("GXV_KUBRIDGE", 1) == 0;
}

static int ku_linked(int fn)
{
    int s = __atomic_load_n(&g_state[fn], __ATOMIC_ACQUIRE);
    if (s >= 0) return s != 0;
    uint32_t w[3] = { 0, 0, 0 };
    int ok = ku_syscall_stub(ku_stub_of(fn), w);
    const int forced = ku_forced_off();
    if (forced) ok = 0;
    __atomic_store_n(&g_state[fn], ok ? 1 : 0, __ATOMIC_RELEASE);
    if (__atomic_fetch_or(&g_logged, 1 << fn, __ATOMIC_ACQ_REL) & (1 << fn)) return ok;
    melee_vita_log_boot("kubridge: %d %s (import stub %08x %08x %08x)%s", ok ? 1 : 0, k_names[fn],
                        (unsigned) w[0], (unsigned) w[1], (unsigned) w[2], forced ? " [GXV_KUBRIDGE_OFF]" : "");
    return ok;
}

void __wrap_kuKernelFlushCaches(const void* ptr, SceSize len)
{
    if (ku_linked(KU_FLUSH)) __real_kuKernelFlushCaches(ptr, len);
}

int __wrap_kuPowerGetSysClockFrequency(void)
{
    /* "Usable kubridge" for every caller means the clock AND the cache flush answer. */
    if (!ku_linked(KU_CLOCK) || !ku_linked(KU_FLUSH)) return -1;
    return __real_kuPowerGetSysClockFrequency();
}

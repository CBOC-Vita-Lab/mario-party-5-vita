/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Boot clocks of the MP5 Vita port: ARM 500 MHz (444 when refused), GPU 222, bus 222, GPU crossbar 166, asked again after a sleep.
 * A reduction of Melee HD's clocks.c (Galaxy 3.1.2's boot clock logic): no HD options, no network suspend hooks. */
#include "vita_clocks.h"
#include "vita_cores.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_psvshell.h"

#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>

static volatile int s_keep_arm;
static int s_keep_bus, s_keep_gpu, s_keep_xbar;

static void request_arm(int want)
{
    int rc = scePowerSetArmClockFrequency(want), fb = 0;
    int keep;
    if (rc < 0 && want > 444) fb = scePowerSetArmClockFrequency(444);
    if (scePowerGetArmClockFrequency() < 444) fb = scePowerSetArmClockFrequency(444);   /* a refused request must not leave the core below 444 */
    keep = scePowerGetArmClockFrequency() >= want ? want : (scePowerGetArmClockFrequency() >= 444 ? 444 : 0);
    __atomic_store_n(&s_keep_arm, keep, __ATOMIC_RELEASE);
    melee_vita_log_boot("clocks: ARM request %d MHz rc=0x%08X, fallback 444 rc=0x%08X; the system reports %d MHz", want, (unsigned) rc, (unsigned) fb,
                        scePowerGetArmClockFrequency());
}

static void restore_clocks(void)
{
    const int keep_arm = __atomic_load_n(&s_keep_arm, __ATOMIC_ACQUIRE);
    if (keep_arm && scePowerGetArmClockFrequency() < keep_arm && scePowerSetArmClockFrequency(keep_arm) < 0 && keep_arm > 444)
        scePowerSetArmClockFrequency(444);
    if (s_keep_bus && scePowerGetBusClockFrequency() < s_keep_bus) scePowerSetBusClockFrequency(s_keep_bus);
    if (s_keep_gpu && scePowerGetGpuClockFrequency() < s_keep_gpu) scePowerSetGpuClockFrequency(s_keep_gpu);
    if (s_keep_xbar && scePowerGetGpuXbarClockFrequency() < s_keep_xbar) scePowerSetGpuXbarClockFrequency(s_keep_xbar);
}

/* the resume path (vita_power.c): ask again at once for every clock this game got that now reads lower, then again 0.5 s, 1.5 s and 3 s later (Melee HD
 * clocks.c power_thread: the OS re-applies its own clocks for a moment after a wake and can overwrite the first request).  mp5_clocks_poll() makes the
 * retries; it runs on the power thread (100 ms), the same thread that calls restore_now, so the schedule needs no lock. */
static const unsigned k_retry_ms[3] = { 500u, 1500u, 3000u };
static uint64_t s_retry_base_us;
static int s_retry_next = 3;   /* index into k_retry_ms of the next look; 3 = none pending */

void mp5_clocks_restore_now(const char* why)
{
    const int before = scePowerGetArmClockFrequency();
    restore_clocks();
    melee_vita_log_boot("clocks: %s: ARM was %d, now %d MHz (bus %d, GPU %d, xbar %d)", why, before, scePowerGetArmClockFrequency(), scePowerGetBusClockFrequency(),
                        scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency());
    s_retry_base_us = (uint64_t) sceKernelGetProcessTimeWide();
    s_retry_next = 0;
}

static int clocks_short(void)
{
    const int keep_arm = __atomic_load_n(&s_keep_arm, __ATOMIC_ACQUIRE);
    return (keep_arm && scePowerGetArmClockFrequency() < keep_arm) || (s_keep_bus && scePowerGetBusClockFrequency() < s_keep_bus) ||
           (s_keep_gpu && scePowerGetGpuClockFrequency() < s_keep_gpu) || (s_keep_xbar && scePowerGetGpuXbarClockFrequency() < s_keep_xbar);
}

void mp5_clocks_poll(void)
{
    uint64_t now;
    if (s_retry_next >= 3) return;
    now = (uint64_t) sceKernelGetProcessTimeWide();
    if (now - s_retry_base_us < (uint64_t) k_retry_ms[s_retry_next] * 1000u) return;
    {
        const int idx = s_retry_next++;
        const int short_before = clocks_short();
        if (short_before) restore_clocks();
        if (short_before || idx == 2)
            melee_vita_log_boot("clocks: resume retry %d/3 (+%u ms): %s; ARM %d, bus %d, GPU %d, xbar %d MHz", idx + 1, k_retry_ms[idx],
                                short_before ? (clocks_short() ? "asked again, still below the request" : "asked again, restored") : "all clocks held",
                                scePowerGetArmClockFrequency(), scePowerGetBusClockFrequency(), scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency());
        if (idx == 2 && clocks_short())
            melee_vita_log_warn("clocks: after resume the clocks are still below what this game asked for (the 5 s keep thread goes on asking)");
    }
}

/* every 5 s: after a sleep the clocks are back at the console's defaults (Galaxy KeepClocks) */
static int keep_thread(SceSize args, void* argp)
{
    (void) args; (void) argp;
    sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_CLOCK));
    for (;;) {
        sceKernelDelayThread(5u * 1000u * 1000u);
        restore_clocks();
    }
    return 0;
}

/* ARM request 1 s into the process (Melee 72d6490c, from Galaxy 3.1.2): a PSVshell profile is applied 0.25-0.45 s after the start, and a request that overlaps it
 * can leave the core at 444 under a lock for the whole run (Galaxy: 1 slow launch in 40 with the early request, 0 in 92 deferred).  Only when the core
 * MEASURES below 470 MHz then (no profile, or one that did not apply).  MP5_CLOCK_DEFER=0 asks at once, as before.  The About page's speed reading and the
 * first-run check use mp5_clocks_arm_measured(), which is this thread's number (0 until it has run). */
static volatile int s_arm_measured, s_arm_decided;

int mp5_clocks_arm_measured(void) { return s_arm_measured; }

/* The speed checks (first-run requirements, About page) look at the clock only after the 1 s decision has run (at most ~2.5 s of process time; 1 when decided). */
int mp5_clocks_wait_decided(void)
{
    while (!s_arm_decided && sceKernelGetProcessTimeWide() < 2500000ull) sceKernelDelayThread(10u * 1000u);
    return s_arm_decided;
}

static void arm_decision(void)
{
    const int arm = melee_cfg_int("MP5_ARM_MHZ", 500);
    const int pre = mp5_measure_arm_mhz();
    s_arm_measured = pre;
    if (melee_cfg_int("MP5_CLOCKS_SYSTEM", 0)) {
        melee_vita_log_boot("clocks: Clock Speed = System: no ARM request; the core measures %d MHz (the system reports %d)", pre, scePowerGetArmClockFrequency());
    } else if (pre >= 470) {
        /* a PSVshellPlus profile owns the clocks (it locks CPU, GPU and crossbar): do not fight it;
         * record a 444 MHz floor so post-resume 333 MHz drops recover to 444 MHz without overriding active 500 MHz. */
        __atomic_store_n(&s_keep_arm, 444, __ATOMIC_RELEASE);
        melee_vita_log_boot("clocks: the ARM core measures %d MHz (the system reports %d): a plug-in profile owns the clock, no request made (444 MHz floor kept)", pre, scePowerGetArmClockFrequency());
    } else {
        request_arm(arm);
    }
    melee_vita_log_boot("clocks: ARM now %d MHz measured (%d reported), bus %d, GPU %d, xbar %d MHz", mp5_measure_arm_mhz(), scePowerGetArmClockFrequency(),
                        scePowerGetBusClockFrequency(), scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency());
    s_arm_decided = 1;
}

static int deferred_arm_thread(SceSize args, void* argp)
{
    const unsigned long long elapsed = sceKernelGetProcessTimeWide();
    (void) args; (void) argp;
    sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_CLOCK));   /* the measuring loops spin ~60 ms: not on the game's core */
    if (elapsed < 1000000ull) sceKernelDelayThread((SceUInt) (1000000ull - elapsed));
    arm_decision();
    return sceKernelExitDeleteThread(0);
}

#ifndef MELEE_VITA_RELEASE
/* every 30 s (test builds): log the measured ARM clock when it moved (under a profile the system keeps reporting 444) */
static int watch_thread(SceSize args, void* argp)
{
    int last = 0;
    (void) args; (void) argp;
    sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_CLOCK));
    for (;;) {
        int mhz;
        sceKernelDelayThread(30u * 1000u * 1000u);
        mhz = mp5_measure_arm_mhz();
        if (!last || mhz > last + 15 || mhz + 15 < last) {
            melee_vita_log_info("clocks: the ARM core measures %d MHz now (system reports %d)", mhz, scePowerGetArmClockFrequency());
            last = mhz;
        }
    }
    return 0;
}
#endif

void mp5_clocks_start(void)
{
    int deferred = 0;
    if (!melee_cfg_int("MP5_CLOCKS_SYSTEM", 0)) {   /* Settings > Speed > Clock Speed: System leaves bus / GPU / crossbar alone */
        if (scePowerSetBusClockFrequency(222) >= 0) s_keep_bus = 222;
        if (scePowerSetGpuClockFrequency(222) >= 0) s_keep_gpu = 222;
        if (scePowerSetGpuXbarClockFrequency(166) >= 0) s_keep_xbar = 166;
    }
    if (melee_cfg_int("MP5_CLOCK_DEFER", 1)) {
        SceUID t = sceKernelCreateThread("mp5_clock_req", deferred_arm_thread, melee_cores_priority(MELEE_ROLE_CLOCK), 64 * 1024, 0, 0, NULL);
        if (t >= 0) {
            if (sceKernelStartThread(t, 0, NULL) >= 0) deferred = 1;
            else sceKernelDeleteThread(t);
        }
    }
    if (deferred) melee_vita_log_boot("clocks: bus 222 / GPU 222 / xbar 166 asked for at once (now ARM %d, bus %d, GPU %d, xbar %d MHz reported); the ARM request is made 1 s into the process, only if the core measures under 470 MHz",
                                      scePowerGetArmClockFrequency(), scePowerGetBusClockFrequency(), scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency());
    else arm_decision();
    if (melee_cfg_int("MP5_CLOCK_KEEP", 1)) {
        SceUID t = sceKernelCreateThread("mp5_clock_keep", keep_thread, melee_cores_priority(MELEE_ROLE_CLOCK), 64 * 1024, 0, 0, NULL);
        if (t >= 0 && sceKernelStartThread(t, 0, NULL) < 0) sceKernelDeleteThread(t);
    }
#ifndef MELEE_VITA_RELEASE
    if (melee_cfg_int("MP5_CLOCK_WATCH", 1)) {
        SceUID t = sceKernelCreateThread("mp5_clock_watch", watch_thread, melee_cores_priority(MELEE_ROLE_CLOCK), 64 * 1024, 0, 0, NULL);
        if (t >= 0 && sceKernelStartThread(t, 0, NULL) < 0) sceKernelDeleteThread(t);
    }
#endif
}

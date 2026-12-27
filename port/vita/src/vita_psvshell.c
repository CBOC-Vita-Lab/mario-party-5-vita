/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PSVshellPlus per-title profile (500 MHz).  Format and the restart-once rule: port/research/platform-and-testing.md section 2 (Infected / PSP launcher).
 * Power rule: 500 MHz is a PSVshellPlus profile the game asks for, never a custom overclock kernel module. */
#include "vita_psvshell.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_paths.h"

#include <psp2/appmgr.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>

#include <stdio.h>
#include <string.h>

#ifndef MP5_VITA_TITLE_ID_STR
#define MP5_VITA_TITLE_ID_STR "MP5V00001"
#endif
#define PROFILE_DIR "ur0:data/PSVshell/profiles"
#define PROFILE_PATH PROFILE_DIR "/" MP5_VITA_TITLE_ID_STR

static void put32(unsigned char* p, unsigned v) { p[0] = (unsigned char) v; p[1] = (unsigned char) (v >> 8); p[2] = (unsigned char) (v >> 16); p[3] = (unsigned char) (v >> 24); }

static void make_profile(unsigned char out[28], unsigned cpu_mhz)
{
    memcpy(out, "PSVS0300", 8);
    put32(out + 8, 0x0b);      /* lock flags: CPU + GPU + crossbar (the game's own scePowerSet*Clock calls are ignored) */
    put32(out + 12, cpu_mhz);
    put32(out + 16, 222);      /* GPU */
    put32(out + 20, 222);      /* bus (read by the shell, not applied) */
    put32(out + 24, 166);      /* crossbar */
}

static int exists(const char* p)
{
    SceIoStat st;
    return sceIoGetstat(p, &st) >= 0;
}

/* One dependent `sub` per cycle on the Cortex-A9; 16 per loop iteration.  The best of three runs (a preempted run reads low). */
int mp5_measure_arm_mhz(void)
{
    unsigned best = 0;
    int run;
    for (run = 0; run < 3; ++run) {
        const unsigned iters = 600000u;        /* 600k * 16 cycles = 9.6 M cycles: ~19 ms at 500 MHz */
        unsigned n = iters;
        const unsigned long long t0 = sceKernelGetProcessTimeWide();
        unsigned long long t1;
        __asm__ volatile(
            ".balign 16\n"
            "1:\n\t"
            "subs %0, %0, #1\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t"
            "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t"
            "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t"
            "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t" "subs %0, %0, #0\n\t"
            "bne 1b\n"
            : "+r"(n) : : "cc");
        t1 = sceKernelGetProcessTimeWide();
        if (t1 > t0) {
            const unsigned mhz = (unsigned) (((unsigned long long) iters * 16ull) / (t1 - t0));
            if (mhz > best) best = mhz;
        }
    }
    return (int) best;
}

int mp5_restart_app(void)
{
    int rc;
    melee_vita_log_boot("restart: starting the app again");
    melee_vita_log_flush();
    rc = sceAppMgrLoadExec("app0:eboot.bin", NULL, NULL);
    melee_vita_log_warn("restart: sceAppMgrLoadExec returned 0x%08X", (unsigned) rc);
    return rc;
}

int mp5_psvshell_present(void)
{
    return exists("ur0:tai/PSVshellPlus_Kernel.skprx") || exists("ux0:tai/PSVshellPlus_Kernel.skprx");
}

int mp5_psvshell_ensure(void)
{
    unsigned char want[28], have[28], old444[28];
    int fd, n, measured;
    int present;
    if (melee_cfg_int("MP5_PSVSHELL", 1) == 0) { melee_vita_log_boot("psvshell: off (MP5_PSVSHELL=0)"); return 0; }
    measured = mp5_measure_arm_mhz();
    present = mp5_psvshell_present();
    melee_vita_log_boot("psvshell: PSVshell %s, ARM core measures %d MHz before any request", present ? "found" : "not found", measured);
    if (!present) return 0;
    make_profile(want, 500);
    make_profile(old444, 444);
    memset(have, 0, sizeof have);
    fd = sceIoOpen(PROFILE_PATH, SCE_O_RDONLY, 0);
    n = fd >= 0 ? sceIoRead(fd, have, sizeof have) : -1;
    if (fd >= 0) sceIoClose(fd);
    if (n == 28 && !memcmp(have, want, 28)) {
        melee_vita_log_boot("psvshell: profile %s in place (500 MHz)%s", PROFILE_PATH, measured >= 470 ? ", active" : ", NOT active (plugin disabled for this title?)");
        return 0;
    }
    if (fd < 0 ? fd != (int) 0x80010002 && fd != (int) 0x80010014 : n < 0) {   /* there, or nobody knows: not ours to replace */
        melee_vita_log_warn("psvshell: %s cannot be read (0x%08X): left alone", PROFILE_PATH, (unsigned) (fd < 0 ? fd : n));
        return 0;
    }
    if (n > 0 && memcmp(have, old444, 28) != 0) {
        melee_vita_log_boot("psvshell: %s is a profile of the player's own: left alone", PROFILE_PATH);
        return 0;
    }
    /* write <id>.tmp, then rename over the profile */
    sceIoMkdir("ur0:data/PSVshell", 0777);
    sceIoMkdir(PROFILE_DIR, 0777);
    fd = sceIoOpen(PROFILE_PATH ".tmp", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (fd < 0) { melee_vita_log_warn("psvshell: cannot write %s.tmp (0x%08X)", PROFILE_PATH, (unsigned) fd); return 0; }
    n = sceIoWrite(fd, want, sizeof want);
    sceIoClose(fd);
    if (n != 28) { melee_vita_log_warn("psvshell: short write of the profile (%d)", n); sceIoRemove(PROFILE_PATH ".tmp"); return 0; }
    sceIoRemove(PROFILE_PATH);
    if (sceIoRename(PROFILE_PATH ".tmp", PROFILE_PATH) < 0) { melee_vita_log_warn("psvshell: cannot rename the profile into place"); return 0; }
    melee_vita_log_boot("psvshell: profile written (%s, 500/222/222/166, locked); it acts from the next start", PROFILE_PATH);
    if (measured >= 470 || melee_cfg_int("MP5_PSVSHELL_RESTART", 1) == 0) return 0;
    melee_vita_log_boot("psvshell: restarting once so the profile takes effect");
    {
        int rc = mp5_restart_app();
        melee_vita_log_warn("psvshell: restart failed (0x%08X); running at the system clock this time", (unsigned) rc);
    }
    return 0;
}

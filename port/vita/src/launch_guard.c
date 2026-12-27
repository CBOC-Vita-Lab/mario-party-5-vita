/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Launch Guard / Safe Start: see launch_guard.h.  Copied from Melee HD's launch_guard.c (GPL-3.0-or-later), key list adapted to Mario Party 5. */
#include "launch_guard.h"
#include "vita_options.h"
#include "vita_paths.h"
#include "vita_io.h"
#include "vita_log.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __vita__
#include <psp2/ctrl.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/processmgr.h>
#endif

#ifndef MELEE_HD_LAUNCH_GUARD_FILE
#define MELEE_HD_LAUNCH_GUARD_FILE MELEE_HD_ROOT "/launch_guard.txt"
#endif

static int s_previous = -1;
static int s_mode = MELEE_LAUNCH_NORMAL;
static int s_armed;
static int s_paused;
static int s_count;   /* the count written when armed (rewritten by melee_launch_guard_resume) */
static unsigned s_frames;
static char s_detail[200];

static const char* const k_safe[][2] = {
    { "GXV_KUBRIDGE", "0" }, { "GXV_VGL_STREAM_CACHED", "0" }, { "GXV_FAST_TLS", "0" }, { "GXV_CORE3", "0" }, { "core3", "0" },
    { "GXV_SPLIT", "0" },    { "GXV_HDTEX", "0" },    { "GXV_SMALLCOPY", "0" },         { "GXV_REND_ARENA", "0" },
    { "MP5_TITLEART", "0" }, { "MP5_BOOTUI_STALL", "0" }, { "MP5_ARM_MHZ", "444" },
    { "MP5_GX_HASH_ALWAYS", "1" },   /* Safe Start: content-hash every texture / display list again (the pre-cache behaviour) */
};

int melee_launch_guard_previous(void)
{
    if (s_previous < 0) {
        char text[32];
        FILE* f = fopen(MELEE_HD_LAUNCH_GUARD_FILE, "r");
        s_previous = 0;
        if (f != NULL) {
            if (fgets(text, sizeof text, f) != NULL) {
                const long v = strtol(text, NULL, 10);
                s_previous = v < 0 ? 0 : v > 99 ? 99 : (int) v;
            }
            fclose(f);
        }
    }
    return s_previous;
}

int melee_launch_guard_decide(int previous, int lr_held, int cfg_safe)
{
    if (cfg_safe == 0) return MELEE_LAUNCH_OFF;
    if (cfg_safe == 1 || lr_held) return MELEE_LAUNCH_SAFE;
    if (previous <= 0) return MELEE_LAUNCH_NORMAL;
    return previous <= MELEE_LAUNCH_GUARD_SAFE_MAX ? MELEE_LAUNCH_SAFE : MELEE_LAUNCH_GAVE_UP;
}

static void write_count(int count)
{
    char text[16];
    const int n = snprintf(text, sizeof text, "%d\n", count);
    FILE* f;
    mio_mkdir(MELEE_HD_ROOT);
    f = fopen(MELEE_HD_LAUNCH_GUARD_FILE, "w");
    if (f == NULL) return;
    if (n > 0) fwrite(text, 1, (size_t) n, f);
    fclose(f);
}

int melee_launch_guard_begin(int lr_held)
{
    const char* cfg = melee_cfg_get("MP5_SAFE_START");   /* (melee_cfg_get: an empty value counts as unset) */
    const int cfg_safe = cfg ? (atoi(cfg) != 0 ? 1 : 0) : -1;
    const int previous = melee_launch_guard_previous();
    char applied[256] = "", kept[256] = "";
    size_t i;
    s_mode = melee_launch_guard_decide(previous, lr_held, cfg_safe);
    if (s_mode != MELEE_LAUNCH_OFF) {
        s_count = previous < 99 ? previous + 1 : 99;
        write_count(s_count);   /* armed: removed after the first pictures */
        __atomic_store_n(&s_armed, 1, __ATOMIC_RELEASE);
    }
    if (s_mode == MELEE_LAUNCH_SAFE) {
        for (i = 0; i < sizeof k_safe / sizeof k_safe[0]; ++i) {
            char* list = melee_cfg_get(k_safe[i][0]) ? kept : applied;
            const size_t have = strlen(list);
            if (list == applied) {
                const char* e = getenv(k_safe[i][0]);
                setenv(k_safe[i][0], k_safe[i][1], e != NULL && e[0] == '\0');   /* an empty value is unset: replaced */
            }
            snprintf(list + have, sizeof applied - have, "%s%s", have ? " " : "", k_safe[i][0]);
        }
        snprintf(s_detail, sizeof s_detail, "%s: 4th core, kubridge, title art and the overclock are off",
                 cfg_safe == 1 ? "MP5_SAFE_START=1" : lr_held ? "L+R held at start" : "the last start did not finish");
    }
    melee_vita_log_boot("[guard] launch guard: previous unfinished starts %d, L+R %s, MP5_SAFE_START %s -> %s%s%s%s%s", previous, lr_held ? "held" : "no",
                        cfg ? cfg : "unset",
                        s_mode == MELEE_LAUNCH_SAFE ? "SAFE START" : s_mode == MELEE_LAUNCH_GAVE_UP ? "normal (gave up after repeated failures)"
                                                     : s_mode == MELEE_LAUNCH_OFF ? "guard off" : "normal",
                        applied[0] ? "; set: " : "", applied, kept[0] ? "; kept from config.txt: " : "", kept);
    return s_mode;
}

int melee_launch_guard_mode(void) { return s_mode; }
const char* melee_launch_guard_detail(void) { return s_detail; }

void melee_launch_guard_frame(void)
{
    if (!__atomic_load_n(&s_armed, __ATOMIC_ACQUIRE)) return;
    if (__atomic_add_fetch(&s_frames, 1u, __ATOMIC_RELAXED) != MELEE_LAUNCH_GUARD_CLEAR_FRAMES) return;
    if (!__atomic_exchange_n(&s_armed, 0, __ATOMIC_ACQ_REL)) return;
    remove(MELEE_HD_LAUNCH_GUARD_FILE);   /* one small syscall, once */
    melee_vita_log_boot("[guard] %u pictures shown: this start counts as good", MELEE_LAUNCH_GUARD_CLEAR_FRAMES);
}

void melee_launch_guard_disarm(void)
{
    if (!__atomic_exchange_n(&s_armed, 0, __ATOMIC_ACQ_REL)) return;
    remove(MELEE_HD_LAUNCH_GUARD_FILE);
    melee_vita_log_boot("[guard] deliberate exit: this start is not counted as unfinished");
}

/* Player screens before the game (first-run checks, the disc-prep / convert screen, error screens waiting for an answer): a close with the PS button
 * there is the player's choice, not a failed start, so the guard is paused around them (review_vita B: otherwise the next start was Safe Start). */
void melee_launch_guard_pause(void)
{
    if (!__atomic_exchange_n(&s_armed, 0, __ATOMIC_ACQ_REL)) return;
    s_paused = 1;
    remove(MELEE_HD_LAUNCH_GUARD_FILE);
}
void melee_launch_guard_resume(void)
{
    if (!s_paused) return;
    s_paused = 0;
    write_count(s_count);
    __atomic_store_n(&s_armed, 1, __ATOMIC_RELEASE);
}

#ifdef __vita__
/* One look at the pads (from Melee HD main.c lr_look); *alive is set when a real sample (a time stamp) came back. */
static int lr_look(const int tv, int* alive)
{
    const unsigned l = SCE_CTRL_LTRIGGER | SCE_CTRL_L1, r = SCE_CTRL_RTRIGGER | SCE_CTRL_R1, bad = SCE_CTRL_START | SCE_CTRL_SELECT;
    int now = 0, port;
    SceCtrlData pad;
    if (tv) {
        for (port = 0; port <= 4; ++port) {
            memset(&pad, 0, sizeof pad);
            if (sceCtrlPeekBufferPositiveExt2(port, &pad, 1) >= 1) {
                const unsigned b = pad.buttons;
                if (pad.timeStamp != 0) *alive = 1;
                if ((b & l) && (b & r) && !(b & bad)) now = 1;
            }
        }
    } else {
        memset(&pad, 0, sizeof pad);
        if (sceCtrlPeekBufferPositive(0, &pad, 1) >= 1) {
            if (pad.timeStamp != 0) *alive = 1;
            if ((pad.buttons & l) && (pad.buttons & r) && !(pad.buttons & bad)) now = 1;
        }
    }
    return now;
}

int melee_launch_guard_boot_lr_held(void)
{
    const int tv = sceKernelIsPSVitaTV() > 0;
    int alive = 0, samples = 0, ms;
    for (ms = 0; ms <= 300; ms += 15) {
        const int was_alive = alive;
        if (lr_look(tv, &alive)) return 1;
        if (!tv && alive && was_alive && ++samples >= 2) break;
        sceKernelDelayThread(15 * 1000);
    }
    return 0;
}
#else
int melee_launch_guard_boot_lr_held(void) { return 0; }
#endif

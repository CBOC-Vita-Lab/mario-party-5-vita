/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Controller of the boot / loading / error screens: who owns the display, the progress, the stall detector, the hand-off back to the game.
 * Portable (the display, clock and buttons come in through BootUiOps) so the host tests drive the very logic the console runs. */
#ifndef MP5_VITA_BOOT_CTL_H
#define MP5_VITA_BOOT_CTL_H

#include "boot.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BootUiOps {
    double (*now_s)(void);                    /* process seconds */
    void (*show)(const uint32_t* px);         /* put a finished 960x544 picture on the display (and wait for it: one picture per vblank) */
    int (*buttons)(void);                     /* buttons that went down since the last call: bit 0 cross, bit 1 circle, bit 2 triangle, bit 3 up, bit 4 down */
    void (*sleep_ms)(unsigned ms);
    void (*power_tick)(void);                 /* keep-awake tick (called at most once a second, only while a loading picture is up) */
    void (*set_fatal)(int on);                /* an error screen is up: the keep-awake policy must not hold the console awake */
    float (*cache_fraction)(void);            /* disc-cache warm-up: 0..1, or < 0 when idle / unknown */
    void (*log)(const char* line);
    void (*abort_boot)(const char* why);      /* optional (P5): the player chose Exit on the "not getting anywhere" screen (ends the process) */
    void (*hold_awake)(void);                 /* optional: a long job runs under a setup panel (bootui_ctl_modal): called about once a second.  It must keep the console from
                                               * auto-suspending and must NOT reset the dim / screen-off timers (the screen follows the system settings) */
} BootUiOps;

typedef struct BootUiConfig {
    double hint_after_s;       /* the slow-start hint (default 90, as the Galaxy port) */
    double stall_after_s;      /* a stretch without a game picture that shows the loading screen again (default 1.0) */
    double min_show_s;         /* a stall screen stays at least this long (default 0.6) */
    double cache_wait_s;       /* the longest the end of the boot waits for the disc-cache warm-up (default 10) */
    int shaders_expected;      /* the first start's shader count (bar estimate; the bar never reaches its end on an estimate) */
    int compile_awake;         /* hold the console awake while a loading picture is up */
    int stalls;                /* 0: no loading screen after the boot (MP5_BOOTUI_STALL=0) */
    double slow_note_s;        /* P5: nothing moved for this long: the screen says "Waiting... M:SS without progress" and keeps counting (default 45; 0 = never) */
    double stuck_after_s;      /* P5: nothing moved for this long: the "not getting anywhere" screen, X keep waiting / O exit (default 240; 0 = never) */
    double stuck_answer_s;     /* P5: that screen's default answer (keep waiting) after this long with nobody there (default 600; an unattended run: a few seconds) */
} BootUiConfig;

void bootui_ctl_defaults(BootUiConfig* c);
void bootui_ctl_init(const BootUiOps* ops, const BootUiConfig* cfg);   /* the boot screen is up from here (owned) */

/* ---- calls from the game / platform threads ---- */
void bootui_ctl_stage(int stage);                  /* BUI_STAGE_*: never backwards */
void bootui_ctl_fraction(float f);                 /* honest fraction of the current stage */
void bootui_ctl_shader_compiled(unsigned total);   /* a shader was compiled (not in a pack): how many so far */
void bootui_ctl_game_ready(void);                  /* the game is running pictures of its own: finish the boot screen (bar to the end, fade, hand over) */
void bootui_ctl_activity(void);                    /* P5: something moved (a file read, a step, a shader): the no-progress clocks start again */
void bootui_ctl_scene(int in_match);               /* 1 while a match's frame loop runs: no stall screens then */
int bootui_ctl_present_filter(void);               /* called for every game picture: 1 = the loading screen owns the display, drop this picture */
int bootui_ctl_owned(void);                        /* the loading screen is (still) on the display */

/* A modal error screen (any thread; returns when a button was pressed): 1 = continue chosen, 0 = exit, -1 = UI unavailable/shut down. */
int bootui_ctl_error(int err, const char* detail, int can_continue, double timeout_s);   /* timeout_s > 0: gives up after that long (an unattended run): continue if offered, else exit */

/* A setup panel (the "Prepare the disc for faster loading" screen): the boot screen is replaced by a panel that `frame` fills, until `frame` returns 1.
 * `frame` is called on the screen's thread once per picture with the buttons that went down (bit 0 cross, 1 circle, 2 triangle, 3 up, 4 down); it fills *panel
 * and sets *hold_awake to 1 while a long job runs (then ops->hold_awake is called about once a second).  Any thread calls bootui_ctl_modal; it returns when the
 * panel ended: 0 = ended, -1 = no screen (the caller goes on without it).  The boot screen continues where it was. */
typedef int (*BootUiPanelFrame)(void* ctx, double now_s, int buttons, BootUiPanel* panel, int* hold_awake);
int bootui_ctl_modal(BootUiPanelFrame frame, void* ctx);

/* ---- the screen's own thread (or a test) ---- */
void bootui_ctl_tick(void);                        /* one step; call every ~16-33 ms while bootui_ctl_active() */
int bootui_ctl_active(void);
void bootui_ctl_shutdown(void);
unsigned bootui_ctl_frames_shown(void);

#ifdef __cplusplus
}
#endif
#endif

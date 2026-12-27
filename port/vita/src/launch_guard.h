/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Mario Party 5 Launch Guard / Safe Start (copied from Melee HD's launch_guard.h, itself after Galaxy 3.0.4+ port/launch_guard.h, Strikers np_launch_guard.h, NHL nhl_launch_guard.c).
 *
 * ux0:data/mp5/launch_guard.txt counts launches that did not get as far as MELEE_LAUNCH_GUARD_CLEAR_FRAMES presented pictures.  At start
 * the count is read and written back plus one; after that many pictures the file is removed.  A close during play therefore never counts (the
 * file is gone by then); a crash or a hang during start-up does.  Previous count 1..2, or L+R held while the game starts, or MP5_SAFE_START=1 in
 * config.txt: this start is a Safe Start (the optional risky paths below are turned off once, the player is told on the loading screen);
 * 3 or more: the guard gives up (normal start) so no console is trapped.  MP5_SAFE_START=0 turns the guard off.
 *
 * Safe Start turns off, unless config.txt (or the environment) already sets the key, an empty `KEY=` counting as unset:
 *   GXV_KUBRIDGE=0 (no ku* calls: older kubridge), GXV_VGL_STREAM_CACHED=0, GXV_FAST_TLS=0, GXV_CORE3=0 and core3=0 (nothing on the fourth core),
 *   GXV_SPLIT=0, GXV_HDTEX=0, MP5_TITLEART=0 (no title capture), MP5_BOOTUI_STALL=0 (no stall screens), MP5_ARM_MHZ=444 (no overclock).
 * The shader pack stays on (without it a console with no libshacccg could not draw at all). */
#ifndef MELEE_HD_LAUNCH_GUARD_H
#define MELEE_HD_LAUNCH_GUARD_H

#ifdef __cplusplus
extern "C" {
#endif

#define MELEE_LAUNCH_GUARD_CLEAR_FRAMES 300u
#define MELEE_LAUNCH_GUARD_SAFE_MAX 2

enum { MELEE_LAUNCH_NORMAL = 0, MELEE_LAUNCH_SAFE = 1, MELEE_LAUNCH_GAVE_UP = 2, MELEE_LAUNCH_OFF = 3 };

/* The previous launch's count (0 = it reached the pictures or there was none), read once from the file; never writes. */
int melee_launch_guard_previous(void);
/* Pure decision (host-tested): previous count, L+R held at start, config MP5_SAFE_START (-1 unset, 0 off, 1 force) -> MELEE_LAUNCH_*. */
int melee_launch_guard_decide(int previous, int lr_held, int cfg_safe);
/* At start, after mp5_config_load / mp5s_apply_env and before any reader of the switches: decides, arms the file (count + 1), applies Safe Start's
 * switches, logs one boot-level line.  lr_held: 1 when L+R (and neither START nor SELECT: START+SELECT opens the standalone Settings screen) is held.  Returns MELEE_LAUNCH_*. */
int melee_launch_guard_begin(int lr_held);
int melee_launch_guard_mode(void);
const char* melee_launch_guard_detail(void);   /* one line for the Safe Start notice: why, and what was turned off */
/* Every picture actually shown (bootui_vita.c melee_bootui_present_filter): after MELEE_LAUNCH_GUARD_CLEAR_FRAMES the file is removed. */
void melee_launch_guard_frame(void);
/* A deliberate exit (the player chose Exit on an error screen, or closed the game): this start did not fail, so the file is removed now and the next
 * start is a normal one.  Not for a crash or a fatal error (those stay counted).  Safe to call more than once or when the guard is off. */
void melee_launch_guard_disarm(void);
void melee_launch_guard_pause(void);    /* around player screens before the game: a close there is not a failed start */
void melee_launch_guard_resume(void);

/* L+R held while the game starts (and not START / SELECT): looks at the pads for up to 300 ms (handheld: ~40 ms; PS TV pads wake late).
 * Vita only; the host build has no pad here and always answers 0. */
int melee_launch_guard_boot_lr_held(void);

#ifdef __cplusplus
}
#endif
#endif

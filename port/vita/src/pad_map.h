/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita controls for up to four players (V2b): handheld = one pad (+ rear touch), PS TV / Vita TV = up to four DualShock 3/4 pads.
 * vita_glue.c's __wrap_PADRead / __wrap_PADInit / new __wrap_PADControlMotor call these (see port/reports/v2b-controls.md). */
#ifndef MP5_PAD_MAP_H
#define MP5_PAD_MAP_H
#include "pad_map_core.h"
#ifdef __cplusplus
extern "C" {
#endif

void mp5_padmap_init(void);                       /* idempotent; loads config.ini through mp5s_load when not loaded yet */
/* Fills one game seat = GameCube channel (0..3), through the seat map (pad_seats.h: identity offline); returns 1 when a controller is there, 0 for PAD_ERR_NO_CONTROLLER. Call once per PADRead. */
int mp5_padmap_read(int ch, mp5_gcpad* out);
/* PADControlMotor(chan, cmd): 0 stop, 1 rumble, 2 stop hard.  Vibration only reaches DualShock pads on a PS TV; a handheld Vita has no motor. */
void mp5_padmap_motor(int ch, unsigned cmd);
int mp5_padmap_is_pstv(void);
void mp5_padmap_tap_starts(int on);               /* 1: a tap anywhere on the front screen is START (the title), whatever Touch Controls says */
/* Hook for pads that are not sceCtrl pads (ad hoc players, a network or Bluetooth source later): channel 1..3 asks it when no real pad fills the channel.
 * fn returns 1 and fills *out when the player is there.  Player 1 (channel 0) is always the Vita itself; NULL removes the hook. */
typedef int (*mp5_extra_pad_fn)(int ch, mp5_gcpad* out);
void mp5_padmap_set_extra(int ch, mp5_extra_pad_fn fn);
unsigned mp5_padmap_device_mask(void);           /* devices with a pad now, bit d = device d (feeds mp5_seats_begin_session); see pad_seats.h */
int mp5_padmap_pad_count(void);                   /* pads present now (1 on a handheld) */

#ifdef __cplusplus
}
#endif
#endif

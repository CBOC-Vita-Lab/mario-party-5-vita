/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
void mp5_vita_pace_wait(void);                          /* one tick: returns when the display clock owes the game its next tick (see vita_pace.c) */
void mp5_vita_pace_reanchor(void);                      /* system resume (any thread): the next tick starts from the display count as it is then, nothing owed */
void mp5_vita_pace_stats(unsigned* frames, unsigned* late);
unsigned mp5_vita_refresh_count(void);                  /* display clock (hardware vcount + wall-time continuation while the panel is off) */
int mp5_vita_display_stalled(void);                     /* 1 while the panel is not scanning out (screen off / suspended): the display callback must not wait for a vblank */
void mp5_vita_ui_wait_vblank(void);                    /* UI screens: next refresh, never hangs with the panel off (OLED-safe tests) */
void mp5_vita_stat_audio_us(unsigned us);               /* the game thread reports how long one port_audio_frame took (feeds the [stat] line) */
#ifdef __cplusplus
}
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
void mp5_clocks_start(void);   /* once, after mp5_config_load() and before melee_cores_init() */
int mp5_clocks_arm_measured(void);   /* the 1 s decision's ARM measurement in MHz (0 = not made yet) */
int mp5_clocks_wait_decided(void);   /* blocks (bounded) until the 1 s ARM decision has run; 1 = decided */
void mp5_clocks_poll(void);   /* power thread, every 100 ms: the +0.5 / +1.5 / +3 s retries after a restore_now */
void mp5_clocks_restore_now(const char* why);   /* on resume: re-ask once for every clock that fell back (the 5 s keep thread is the fallback) */
#ifdef __cplusplus
}
#endif

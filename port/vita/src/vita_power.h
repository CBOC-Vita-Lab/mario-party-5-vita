/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* The keep-awake thread: sceKernelPowerTick every 5 s so the console does not auto-suspend while the game waits on a long scene or a movie
 * (DISABLE_AUTO_SUSPEND; with MP5_KEEP_BRIGHT=1 also the default tick: no dimming).  Started before the renderer is brought up. */
void mp5_power_start(void);
void mp5_power_hold_awake(void);   /* a long job under a screen (the disc conversion): only DISABLE_AUTO_SUSPEND, never the default tick: the screen still dims / turns off by the system's own timers, and nothing wakes it */
void mp5_power_ui_tick(void);   /* boot / settings screens, once per picture: the default tick (no dimming) only while the panel scans out (OLED-safe tests: screen off) */
#ifdef __cplusplus
}
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* 500 MHz through PSVshellPlus: writes ur0:data/PSVshell/profiles/<title id> (28 bytes: CPU 500, GPU 222, bus 222, xbar 166, all locked) when PSVshell is installed
 * and no profile of the player's own is there.  A profile acts from the next start, so when it was just written (or repaired) and the ARM core still measures
 * below 470 MHz the app restarts itself ONCE (sceAppMgrLoadExec; the second start finds the profile in place, so it cannot loop).
 * Returns 1 when a restart was requested (the caller must exit at once), 0 otherwise.  MP5_PSVSHELL=0 in config.txt turns it off. */
int mp5_psvshell_ensure(void);
/* Starts the app again (sceAppMgrLoadExec of app0:eboot.bin; the process ends by itself when it works, so a return means it failed: the value is the error code).
 * Used by the restart-once above and by the Settings "Save and Start Again" answer.  Flushes the log first. */
int mp5_restart_app(void);
/* 1 when PSVshell (plugin file or ur0:data/PSVshell) is installed */
int mp5_psvshell_present(void);
/* The real ARM clock in MHz: a loop of dependent subtractions, one cycle each (the system's own answer stays 444 under the plug-in). */
int mp5_measure_arm_mhz(void);
#ifdef __cplusplus
}
#endif

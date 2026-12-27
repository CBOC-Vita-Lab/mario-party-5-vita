/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Hang watch (P5): a low-priority thread that notices a game that stopped moving, and the freeze button (L + R + SELECT held 3 s).
 * Melee HD's watchdog.c is the model (test builds log the thread state every 2 s; MP5_WATCHDOG_DUMP=<s> crashes the thread for a core dump);
 * release builds keep only the one "no frame for N s" FATAL line.  On by default (MP5_WATCHDOG=0 turns it off). */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
void mp5_watchdog_start(void);           /* from the game thread (main), after the log and config are up */
void mp5_watchdog_frame(void);           /* every game frame (PortFrameEnd) */
void mp5_watchdog_note_progress(void);   /* any other sign of life: a disc read, a loading step (cheap, any thread) */
unsigned mp5_watchdog_progress(void);    /* the counter the thread watches (tests) */
#ifdef __cplusplus
}
#endif

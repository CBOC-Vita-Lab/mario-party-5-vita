/* SPDX-License-Identifier: GPL-3.0-or-later
 * MP5 on-device PC sampler (test builds only). Adapted from Galaxy Vita's sampler30/samp57 (port/sampler_ring.h, sampler_hist.h, usage notes in
 * sampler_vita.h there); the stage hooks are replaced by the overlay id of the main loop and the game-phase word of port/prof.h.
 * Needs the CapUnlocker kernel plug-in (sceKernelSuspendThreadForVM / GetThreadContextForVM are refused without it: one log line, no sampling, game untouched).
 * In a MELEE_VITA_RELEASE build every function is an empty stub and the file adds no strings.
 *
 * Switches (config.txt "KEY=value", read by vita_config.c into the environment; ignored in release builds):
 *   MP5_SAMPLER=1               turn it on (also switches the game-phase word of MP5_PROF on; the [prof] lines stay off unless MP5_PROF=1)
 *   MP5_SAMPLER_THREADS=game,vgx   comma list: game (the main / game thread), vgx (front end, back end, finisher, fe2: every thread that placed itself through
 *                               PlaceRole), all (every thread that registered), or one registered label / kernel thread name.  Default game,vgx.
 *   MP5_SAMPLER_US=4000         period in microseconds (default 4000), clamped to 250..10000
 *   MP5_SAMPLER_AT_SEC=20       the window opens this many seconds after the main loop's first picture (default 20)
 *   MP5_SAMPLER_SEC=30          the window lasts this long (default 30, at most 3600)
 *   MP5_SAMPLER_OVL=N           optional: open the window only while overlay id N is running, and close it when the overlay changes (board, one minigame, ...)
 *   MP5_SAMPLER_DUMP_SECS=10    write ux0:data/mp5/sampler-<n>.bin every N seconds of the window (and a last one when it closes); 0 = only the last
 * Output: ux0:data/mp5/sampler-<n>.bin (layout: port/sampler_hist.h; the pc/lr histogram, per-thread stop times, the game-phase word of each sample in the
 * wait-type field of the meta word) and "[sampler]" lines in log.txt.  Read with port/tools/prof/symbolize.py (needs the unstripped ELF of the same build). */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
void port_sampler_boot(void);                      /* once, on the game thread, after config.txt is read (vita_main.c); registers it as "game" */
void port_sampler_note_thread(const char* label);  /* the CALLING thread registers itself (vgx front/back/finisher: PlaceRole); cheap, any thread, any time */
#ifdef __cplusplus
}
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The Vita side of "Prepare the disc for faster loading" (disc/mp5_dprep.c is the logic and the screen's state machine; vita_disc_convert.c does the converting).
 * Called from the first-run check, after the disc was found and before the game starts. */
#ifndef MP5_VITA_DISC_PREP_H
#define MP5_VITA_DISC_PREP_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Looks at the dump at `path`.  A slow format (GCZ, WIA / RVZ with lzma / lzma2 / bzip2) that the player has not declined is offered the one-time screen (the
 * conversion runs here, on the Vita).  Always tells Settings > About which file and format the game reads (mp5s_set_disc).
 * Returns 1 when the game should read another file now (new_path = the plain ISO); 0 = keep `path`.  Never blocks when there is no screen. */
int mp5_disc_prep_run(const char* path, char* new_path, size_t cap);
/* Settings > About > "Convert for faster loading": remembers the wish (the player's earlier "play without converting" no longer counts); the caller then starts the
 * app again, and the screen comes up at the next start. */
void mp5_disc_prep_request(void);
#ifdef __cplusplus
}
#endif
#endif

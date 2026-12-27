/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Where is the player's disc dump?  The Vita side of disc/mp5_dfind.c: lists folders with sceIoDread, reads files with sceIoPread, and holds the places to look. */
#ifndef MP5_VITA_DISC_FIND_H
#define MP5_VITA_DISC_FIND_H
#include "disc/mp5_dfind.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Looks (once; the answer is kept) in config.txt disc_iso= / disc_root= (a file), ux0:data/mp5/ (and one folder level below), ux0:data/, ux0:download/,
 * uma0:data/mp5/, imc0:data/mp5/.  The result is also written to the log. */
const Mp5DFound* mp5_disc_find(void);
void mp5_disc_find_forget(void);     /* look again next time (after the player copied a file while the screen was up) */
int mp5_disc_find_read_root_file(const char* path, const char* name, unsigned char* buf, unsigned cap, unsigned* got);   /* 0 = ok */
#ifdef __cplusplus
}
#endif
#endif

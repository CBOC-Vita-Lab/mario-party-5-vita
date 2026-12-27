/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* Reads the Vita system language and settles the port's language.  Call after mp5_config_load().  config.txt `lang=auto|en|ja|de|fr|it|es` (default auto);
 * the settled code is put in the in-memory config as `lang_active` (nothing is written to disk).
 * Returns the game language number (MP5_LANG_*, the same numbers as HUWIN_LANG_* in gamework.h). */
int mp5_lang_init(void);
int mp5_lang_current(void);          /* the value mp5_lang_init settled (English before it ran) */
#ifdef __cplusplus
}
#endif

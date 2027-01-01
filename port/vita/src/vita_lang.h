/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#define MP5_FRENCH_ENTRY (1u << 29)
#ifdef __cplusplus
extern "C" {
#endif
enum { MP5_LANG_ENGLISH = 1, MP5_LANG_FRANCE = 3 };
/* Apply the saved language for this process after mp5s_load(). */
int mp5_lang_init(void);
int mp5_lang_current(void);
const char *mp5_lang_error(void);
const char *mp5_lang_asset(const char *dvd_path);
unsigned char *mp5_lang_font_widths(void);
#ifdef __cplusplus
}
#endif

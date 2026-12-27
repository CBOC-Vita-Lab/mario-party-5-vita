/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The port's own text table (P11): mp5_str(MP5_STR_<ID>) returns the string for the active UI language.  Header-only so the boot screens, the
 * Settings frame and the host tests share it.  Today only English exists (strings_en.h); another language adds strings_<code>.h with the same
 * X() list and a case in mp5_ui_table(). */
#ifndef MP5_UI_STRINGS_H
#define MP5_UI_STRINGS_H
#ifdef __cplusplus
extern "C" {
#endif

enum {
#define X(id, text) MP5_STR_##id,
#include "strings_en.h"
#undef X
    MP5_STR_COUNT
};

static const char* const mp5_strings_en[MP5_STR_COUNT] = {
#define X(id, text) text,
#include "strings_en.h"
#undef X
};

/* UI language = the game language number of vita_lang_core.h (0 ja, 1 en, ...); only 1 has a table */
static int mp5_ui_lang_no = 1;
static inline void mp5_ui_lang_set(int lang) { mp5_ui_lang_no = lang; }
static inline const char* mp5_str(int id)
{
    const char* const* t = mp5_strings_en;       /* every language falls back to English until its table exists */
    return (id >= 0 && id < MP5_STR_COUNT) ? t[id] : "";
}
#ifdef __cplusplus
}
#endif
#endif

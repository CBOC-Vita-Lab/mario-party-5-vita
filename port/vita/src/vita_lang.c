/* SPDX-License-Identifier: GPL-3.0-or-later */
/* System language (P11): sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG) -> config key lang_active, see vita_lang_core.h for what the disc offers. */
#include "vita_lang.h"
#include "vita_lang_core.h"
#include "vita_options.h"
#include "vita_log.h"
#include <stdio.h>
#ifdef __vita__
#include <psp2/apputil.h>
#include <psp2/system_param.h>
#endif
#ifndef __vita__
/* host: MP5_SYS_LANG in the environment stands in for the console setting (tests), default US English */
#include <stdlib.h>
#endif

static int s_lang = MP5_LANG_ENGLISH;

static int read_system_lang(void)
{
#ifdef __vita__
    int v = MP5_SYS_ENGLISH_US;
    if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG, &v) < 0) {
        SceAppUtilInitParam init = { 0 };
        SceAppUtilBootParam boot = { 0 };
        (void) sceAppUtilInit(&init, &boot);      /* may already be initialised elsewhere: the error is harmless */
        if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG, &v) < 0) v = MP5_SYS_ENGLISH_US;
    }
    return v;
#else
    const char* e = getenv("MP5_SYS_LANG");
    return e && *e ? atoi(e) : MP5_SYS_ENGLISH_US;
#endif
}

int mp5_lang_init(void)
{
    static const char* const codes[6] = { "ja", "en", "de", "fr", "it", "es" };
    int sys = read_system_lang();
    s_lang = mp5_lang_parse(melee_cfg_get("lang"), sys, MP5_LANG_DISC_MASK);
    melee_cfg_set("lang_active", codes[s_lang]);
    melee_vita_log_boot("language: system %d, lang=%s -> %s (disc has Japanese and English message files; only English is cleared)",
                        sys, melee_cfg_get("lang") ? melee_cfg_get("lang") : "auto", codes[s_lang]);
    return s_lang;
}
int mp5_lang_current(void) { return s_lang; }

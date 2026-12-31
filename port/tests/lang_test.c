/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vita_lang.h"
#include "vita_options.h"
#include "mp5_settings.h"
#include "mp5_msgfix.h"
#include "ui/strings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static char active[8];
static int errors;
void melee_vita_log_boot(const char *fmt, ...) { (void)fmt; }
void melee_vita_log_err(const char *fmt, ...) { (void)fmt; ++errors; }
void melee_cfg_set(const char *key, const char *value)
{
    assert(!strcmp(key, "lang_active"));
    snprintf(active, sizeof active, "%s", value);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    mp5s_set_path("test.ini");
    mp5s_load();
    if (!strcmp(argv[1], "enable")) {
        assert(mp5s_get(MP5S_LANGUAGE) == 0);
        assert(mp5_lang_init() == MP5_LANG_ENGLISH && !strcmp(active, "en"));
        assert(!mp5_lang_error() && !mp5_lang_asset("data/win.bin"));
        mp5s_set(MP5S_LANGUAGE, 1);
        assert(mp5s_needs_restart() && mp5s_save());
        assert(mp5_lang_current() == MP5_LANG_ENGLISH);
        return 0;
    }
    if (!strcmp(argv[1], "english")) {
        assert(mp5s_get(MP5S_LANGUAGE) == 0 && !mp5s_needs_restart());
        assert(mp5_lang_init() == MP5_LANG_ENGLISH && !strcmp(active, "en") && !mp5_lang_error());
        puts("language: English default, French persistence, resource selection, glyph and recovery passed");
        return 0;
    }
    assert(!strcmp(argv[1], "french"));
    assert(mp5s_get(MP5S_LANGUAGE) == 1 && !mp5s_needs_restart());
    assert(mp5_lang_init() == MP5_LANG_ENGLISH && errors == 1);
    assert(strstr(mp5_lang_error(), "files.txt"));
    assert(!mp5_lang_asset("data/win.bin"));

    assert(rename("pack", "fr") == 0);
    assert(mp5_lang_init() == MP5_LANG_FRANCE && !strcmp(active, "fr"));
    assert(!mp5_lang_error());
    assert(!strcmp(mp5_lang_asset("/DATA/Win.bin"), "fr/data/win.bin"));
    assert(!strcmp(mp5_lang_asset("mess/messdata_eng.bin"), "fr/mess/messdata_eng.bin"));
    assert(!mp5_lang_asset("sound/sound.bin") && !mp5_lang_asset("../data/win.bin"));
    assert(mp5_lang_font_widths()[212] > 0);

    FILE *font = fopen("fr/fontwidth.bin", "ab");
    assert(font && fputc(0, font) == 0 && fclose(font) == 0);
    assert(mp5_lang_init() == MP5_LANG_ENGLISH && errors == 2);
    assert(strstr(mp5_lang_error(), "fontwidth.bin"));
    assert(!mp5_lang_asset("data/mdparty.bin"));

    mp5s_set(MP5S_LANGUAGE, 0);
    assert(mp5s_needs_restart() && mp5s_save());
    unsigned char encoded[32];
    assert(mp5_msg_encode("Fran\xc3\xa7" "ais", encoded, sizeof encoded) == 8 && encoded[4] == 212);
    for (int i = 0; i < MP5_STR_COUNT; ++i) assert(mp5_str(i)[0] && !strchr(mp5_str(i), '\n'));
    assert(!strcmp(mp5_str(MP5_STR_BTN_EXIT), "Exit"));
    return 0;
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vita_lang.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_paths.h"
#include "mp5_settings.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int strcasecmp(const char *left, const char *right);

#ifndef MP5_FRENCH_ROOT
#define MP5_FRENCH_ROOT MELEE_HD_ROOT "/fr"
#endif

static const struct { const char *dvd; const char *file; } assets[] = {
#define MP5_FRENCH_ASSET(path) { path, MP5_FRENCH_ROOT "/" path },
#include "vita_french_assets.inc"
#undef MP5_FRENCH_ASSET
};
static int s_lang = MP5_LANG_ENGLISH;
static char s_error[128];
static unsigned char s_widths[304];

static int check_assets(void)
{
    const char *path = "files.txt";
    FILE *manifest = fopen(MP5_FRENCH_ROOT "/files.txt", "rb");
    char line[128], expected[128];
    if (!manifest) goto invalid;
    if (!fgets(line, sizeof line, manifest) || strcmp(line, "MP5-FR-1\n")) goto invalid;
    for (unsigned i = 0; i < sizeof assets / sizeof assets[0]; ++i) {
        struct stat info;
        path = assets[i].dvd;
        if (stat(assets[i].file, &info) || !S_ISREG(info.st_mode) || info.st_size < 8) goto invalid;
        snprintf(expected, sizeof expected, "%s %lu\n", path, (unsigned long)info.st_size);
        if (!fgets(line, sizeof line, manifest) || strcmp(line, expected)) goto invalid;
    }
    if (fgetc(manifest) != EOF || ferror(manifest)) goto invalid;
    fclose(manifest);
    manifest = NULL;
    path = "fontwidth.bin";
    FILE *font = fopen(MP5_FRENCH_ROOT "/fontwidth.bin", "rb");
    if (!font) goto invalid;
    int ok = fread(s_widths, 1, sizeof s_widths, font) == sizeof s_widths && fgetc(font) == EOF && !ferror(font);
    fclose(font);
    if (!ok) goto invalid;
    for (unsigned i = 0; i < sizeof s_widths; ++i) if (s_widths[i] > 80) goto invalid;
    return 1;

invalid:
    if (manifest) fclose(manifest);
    snprintf(s_error, sizeof s_error, "French install: check fr/%s", path);
    melee_vita_log_err("[language=fr] mp5_lang_init: missing or invalid %s/%s", MP5_FRENCH_ROOT, path);
    return 0;
}

int mp5_lang_init(void)
{
    s_error[0] = 0;
    s_lang = MP5_LANG_ENGLISH;
    if (mp5s_get(MP5S_LANGUAGE) == 1 && check_assets()) s_lang = MP5_LANG_FRANCE;
    const char *code = s_lang == MP5_LANG_FRANCE ? "fr" : "en";
    melee_cfg_set("lang_active", code);
    melee_vita_log_boot("language: %s", code);
    return s_lang;
}

int mp5_lang_current(void) { return s_lang; }
const char *mp5_lang_error(void) { return s_error[0] ? s_error : NULL; }
unsigned char *mp5_lang_font_widths(void) { return s_widths; }

const char *mp5_lang_asset(const char *dvd_path)
{
    if (s_lang != MP5_LANG_FRANCE || !dvd_path) return NULL;
    while (*dvd_path == '/') ++dvd_path;
    for (unsigned i = 0; i < sizeof assets / sizeof assets[0]; ++i) {
        if (!strcasecmp(dvd_path, assets[i].dvd)) return assets[i].file;
    }
    return NULL;
}

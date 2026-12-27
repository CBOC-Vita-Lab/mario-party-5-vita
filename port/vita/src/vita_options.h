/* SPDX-License-Identifier: GPL-3.0-or-later */
/* config.txt switches (the part of Melee HD's vita_options.h the platform files here use). */
#ifndef MP5_VITA_OPTIONS_H
#define MP5_VITA_OPTIONS_H
#ifdef __cplusplus
extern "C" {
#endif
/* Tester switches: key=value lines in ux0:data/mp5/config.txt (also the environment). GXV_* / MELEE_* keys are copied into the environment too. */
void mp5_config_load(void);                         /* once, first thing in main */
const char* melee_cfg_get(const char* key);         /* NULL when unset */
int melee_cfg_int(const char* key, int fallback);
int mp5_cfg_release_allowed(const char* key);      /* 1 when config.txt may set this key in this build (all keys in test builds) */
void melee_cfg_set(const char* key, const char* value);
#ifdef __cplusplus
}
#endif
#endif

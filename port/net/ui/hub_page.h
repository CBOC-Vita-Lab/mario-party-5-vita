/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Multiplayer hub (M1-3): the game-styled page behind the "Multiplayer" hint on the mode-select screen.  Built from the game's own window
 * system like the Settings page (port/vita/src/ui/settings_page.c).  Rows: Online, Same Wi-Fi, Nearby, Online Settings (disabled for now),
 * plus the first-use privacy page.  See port/reports/mp-design.md section 6. */
#ifndef MP5_HUB_PAGE_H
#define MP5_HUB_PAGE_H
#ifdef __cplusplus
extern "C" {
#endif
/* The native entry (mode select, Party Mode and Mini-Game Mode): when the player chooses one of these modes the game's own choice window asks how to play.
 * The window's message (mp5_hub_way_msg) holds the choices, the help line follows the cursor (mp5_hub_way_help).  "On this Vita" is first and the default;
 * it is the game as it always was.  Every other way runs here: */
enum { MP5_WAY_VITA = 0, MP5_WAY_WIFI = 1, MP5_WAY_ONLINE = 2, MP5_WAY_NEARBY = 3, MP5_WAY_SETTINGS = 4, MP5_WAY_COUNT = 5 };
const unsigned char* mp5_hub_way_msg(int def);       /* choice message (game control codes) with the cursor on `def`, valid until the next call */
const unsigned char* mp5_hub_way_help(int way);      /* one help line for the cursor on `way` */
/* Runs the page for `way` (not MP5_WAY_VITA) for Party Mode (kind 0) or Mini-Game Mode (kind 1) and returns when the player leaves it.  Returns 1 when a
 * party was launched (the overlay changes: leave the mode select alone), else 0.  Call from a Hudson process (it sleeps with HuPrcVSleep). */
int mp5_hub_play(int way, int kind);
/* The full Multiplayer list (Online, Same Wi-Fi, Nearby, Online Settings) as one page, for callers that have no mode yet. */
void mp5_hub_page_run(void);
/* Engine identity for the link (Mp5HubConfig*: build fingerprint, version, disc id, port): the wiring task registers it; default = dev identity. */
void mp5_hub_set_config_provider(int (*fn)(void* cfg, void* ud), void* ud);
#ifdef __cplusplus
}
#endif
#endif

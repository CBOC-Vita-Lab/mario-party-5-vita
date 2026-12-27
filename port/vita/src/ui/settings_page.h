/* SPDX-License-Identifier: GPL-3.0-or-later */
/* In-game Settings page (V2b), built from the game's own window system so it looks like the other menus. */
#ifndef MP5_SETTINGS_PAGE_H
#define MP5_SETTINGS_PAGE_H
#ifdef __cplusplus
extern "C" {
#endif
/* Opens the page and returns when the player leaves it.  Call from a Hudson process (it sleeps with HuPrcVSleep). Writes config.ini when something changed. */
void mp5_settings_page_run(void);
/* Message (game encoding) of the pause screen's choice window: Continue (default), then the lines asked for, in this order: Restart, Settings, Quit */
#define PAUSE_MENU_RESTART 1
#define PAUSE_MENU_SETTINGS 2
#define PAUSE_MENU_QUIT 4
const unsigned char* mp5_pause_menu_mes(int lines);
/* The board pause screen's help text `orig` (message bytes: Change Settings / Return to Game) with a line for the Settings page (Y / Triangle) before its last line */
const unsigned char* mp5_board_pause_mes(const unsigned char* orig);
/* Applies the stored volumes to the sound system (call after the sound system started and after a change) */
void mp5_settings_apply_audio(void);
#ifdef __cplusplus
}
#endif
#endif

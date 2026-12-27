/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Standalone Settings screen in the boot-UI style (V2b / V2a): the same blue glass look as the loading and error screens, drawn into a 960x544 RGBA buffer
 * (pixels only, host testable) and driven by Vita buttons.  Opened before the game starts (hold SELECT + START while the game launches; L + R is Safe Start), so the player can fix a
 * layout or picture choice even when the in-game Settings page (Options menu, Y) cannot be reached.  Both edit the same config.ini through mp5_settings.h. */
#ifndef MP5_SETTINGS_SCREEN_H
#define MP5_SETTINGS_SCREEN_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int page, sel;
    int saved_flash;
    int prompt;        /* 1: the "save your changes?" box is open */
    int psel;          /* its selected answer */
    int save_failed;   /* the last Save did not work (shown in red) */
    int restart_now;   /* set when the screen was left with "Save and Start Again": the caller starts the app again (mp5_restart_app) */
} Mp5SettingsScreen;

/* button bits of the pad mapper (pad_map_core.h MPB_*) */
void mp5_ss_init(Mp5SettingsScreen* s);
void mp5_ss_draw(uint32_t* px, const Mp5SettingsScreen* s);       /* 960 x 544, 0xAABBGGRR */
/* One step.  down = buttons newly pressed (MPB_* bits); Cross changes, Circle goes back (the screen keeps the PlayStation way whatever the game layout is).
 * Leaving with nothing changed just leaves.  Leaving with unsaved changes (mp5s_dirty) opens a box: Save / Discard Changes / Keep Editing; when a row that
 * applies at the next start changed (mp5s_needs_restart) the Save answer is two: "Save and Start Again" (s->restart_now, the caller relaunches) and "Save, Restart Later".
 * Returns 1 when the player left the screen (saved or discarded by then). */
int mp5_ss_input(Mp5SettingsScreen* s, uint32_t down);

#if defined(__vita__)
/* True when L and R are held right now (call at start-up). */
int mp5_settings_screen_wanted(void);
/* Runs the screen to the end (own display buffer, own loop).  Call before the game renderer starts. */
void mp5_settings_screen_run(void);
#endif
#ifdef __cplusplus
}
#endif
#endif

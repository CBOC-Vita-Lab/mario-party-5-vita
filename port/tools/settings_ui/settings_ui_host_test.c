/* Host test of the standalone Settings screen (V2b): draws every page, a changed-values state and a Nintendo-layout state into PPMs, and drives
 * the input logic (navigation, change, default, reset, page flip, leave = save).  usage: settings_ui_host_test <outdir> */
#include "ui/settings_screen.h"
#include "mp5_settings.h"
#include "pad_map_core.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* no settings file and no .bak / .tmp of an earlier run either (mp5s_load would bring that one back) */
static void no_file(void) { unlink("/tmp/mp5_settings_ui.ini"); unlink("/tmp/mp5_settings_ui.ini.bak"); unlink("/tmp/mp5_settings_ui.ini.tmp"); }

static void ppm(const char* dir, const char* name, const uint32_t* px)
{
    char p[300];
    FILE* f;
    int i;
    snprintf(p, sizeof p, "%s/%s.ppm", dir, name);
    f = fopen(p, "wb");
    fprintf(f, "P6\n960 544\n255\n");
    for (i = 0; i < 960 * 544; i++) { unsigned char c[3] = { (unsigned char) px[i], (unsigned char) (px[i] >> 8), (unsigned char) (px[i] >> 16) }; fwrite(c, 1, 3, f); }
    fclose(f);
}

/* ---- leaving with unsaved changes: Save / Discard / Keep Editing, and the restart answers ---- */
static void to_page_row(Mp5SettingsScreen* s, int id)
{
    int ids[8], n, p, i;
    for (p = 0; p < MP5S_PAGES; p++) { n = mp5s_page_rows(p, ids); for (i = 0; i < n; i++) if (ids[i] == id) { s->page = p; s->sel = i; return; } }
    assert(0);
}
static int count_default(void) { int i, c = 0; for (i = 0; i < MP5S_COUNT; i++) c += mp5s_is_default(i); return c; }

static void flow_tests(uint32_t* px, const char* out)
{
    Mp5SettingsScreen s;
    FILE* f;
    no_file();
    mp5s_load();
    assert(!mp5s_dirty() && !mp5s_needs_restart() && count_default() == MP5S_COUNT);

    /* 1. nothing changed: leaving just leaves, no box */
    mp5_ss_init(&s);
    assert(mp5_ss_input(&s, MPB_CIRCLE) == 1 && !s.prompt && !s.restart_now);

    /* 2. a change and putting it back is not a change */
    mp5_ss_init(&s); to_page_row(&s, MP5S_MUSIC); s.page = 2; s.sel = 0;
    mp5_ss_input(&s, MPB_LEFT); assert(mp5s_dirty());
    mp5_ss_input(&s, MPB_RIGHT); assert(!mp5s_dirty());
    assert(mp5_ss_input(&s, MPB_CIRCLE) == 1 && !s.prompt);

    /* 3. Discard puts the old values back and writes nothing */
    mp5_ss_init(&s); s.page = 2; s.sel = 0;
    mp5_ss_input(&s, MPB_LEFT); mp5_ss_input(&s, MPB_LEFT); assert(mp5s_get(MP5S_MUSIC) == 8);
    assert(mp5_ss_input(&s, MPB_CIRCLE) == 0 && s.prompt && s.psel == 0);
    mp5_ss_input(&s, MPB_DOWN); assert(s.psel == 1);          /* Discard Changes */
    assert(mp5_ss_input(&s, MPB_CROSS) == 1 && !s.restart_now);
    assert(mp5s_get(MP5S_MUSIC) == 10 && !mp5s_dirty() && access("/tmp/mp5_settings_ui.ini", F_OK) != 0);

    /* 4. Keep Editing (answer 3, and Circle on the box) stays; the changes are still there */
    mp5_ss_init(&s); s.page = 2; s.sel = 0;
    mp5_ss_input(&s, MPB_LEFT);
    mp5_ss_input(&s, MPB_START); assert(s.prompt);
    mp5_ss_input(&s, MPB_DOWN); mp5_ss_input(&s, MPB_DOWN); assert(s.psel == 2);
    assert(mp5_ss_input(&s, MPB_CROSS) == 0 && !s.prompt && mp5s_get(MP5S_MUSIC) == 9);
    mp5_ss_input(&s, MPB_CIRCLE); assert(s.prompt);
    assert(mp5_ss_input(&s, MPB_CIRCLE) == 0 && !s.prompt && mp5s_get(MP5S_MUSIC) == 9);
    mp5_ss_input(&s, MPB_UP);                                 /* the box wraps (keeps being a list) */
    mp5_ss_input(&s, MPB_START); assert(s.prompt);
    mp5_ss_input(&s, MPB_UP); assert(s.psel == 2);            /* from the first answer up = the last */
    mp5_ss_input(&s, MPB_UP); mp5_ss_input(&s, MPB_UP); assert(s.psel == 0);
    assert(mp5_ss_input(&s, MPB_CROSS) == 1);                 /* Save */
    f = fopen("/tmp/mp5_settings_ui.ini", "r"); assert(f); fclose(f);
    assert(!mp5s_dirty() && !s.restart_now);
    mp5s_load(); assert(mp5s_get(MP5S_MUSIC) == 9);           /* saved for real */

    /* 5. a next-start row changed (Anti-Aliasing): the box has four answers; Save and Start Again asks for a relaunch */
    mp5_ss_init(&s); to_page_row(&s, MP5S_AA);
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_get(MP5S_AA) == 1 && mp5s_needs_restart());
    assert(mp5_ss_input(&s, MPB_CIRCLE) == 0 && s.prompt);
    mp5_ss_draw(px, &s); ppm(out, "settings_prompt_restart", px);
    assert(mp5_ss_input(&s, MPB_CROSS) == 1 && s.restart_now);   /* first answer = Save and Start Again */
    assert(!mp5s_dirty());
    mp5s_load(); assert(mp5s_get(MP5S_AA) == 1);

    /* 6. "Save, Restart Later": saved, no relaunch; the restart stays pending for the next time the screen is left */
    mp5_ss_init(&s); to_page_row(&s, MP5S_CORE4);
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_get(MP5S_CORE4) == 1 && mp5s_needs_restart());
    mp5_ss_input(&s, MPB_CIRCLE); mp5_ss_input(&s, MPB_DOWN); assert(s.psel == 1);
    assert(mp5_ss_input(&s, MPB_CROSS) == 1 && !s.restart_now && !mp5s_dirty());
    assert(mp5s_needs_restart());   /* still differs from what this run started with */

    /* 7. a row that applies at once (Music) changed while a restart is pending: still offered, as this run has not restarted yet */
    mp5_ss_init(&s); s.page = 2; s.sel = 0; mp5_ss_input(&s, MPB_LEFT);
    mp5_ss_input(&s, MPB_CIRCLE); assert(s.prompt);
    mp5_ss_input(&s, MPB_CROSS); assert(s.restart_now == 1);

    /* 8. a restart row changed only: Discard is also last-but-one and puts the row back, then nothing is pending */
    mp5_ss_init(&s); to_page_row(&s, MP5S_PERF);
    mp5_ss_input(&s, MPB_CROSS);
    mp5_ss_input(&s, MPB_CIRCLE); mp5_ss_input(&s, MPB_DOWN); mp5_ss_input(&s, MPB_DOWN); assert(s.psel == 2);
    assert(mp5_ss_input(&s, MPB_CROSS) == 1 && !s.restart_now && mp5s_get(MP5S_PERF) == 0);

    /* Game page: Unlock Everything goes On with Cross and needs no restart of its own */
    mp5_ss_init(&s); to_page_row(&s, MP5S_UNLOCK); assert(s.page == MP5S_PAGES - 1 && s.sel == 0);
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_unlock_all());
    mp5_ss_draw(px, &s); ppm(out, "settings_game_on", px);
    mp5_ss_input(&s, MPB_TRIANGLE); assert(!mp5s_unlock_all());

    /* 9. Reset to Defaults counts as a change, can be discarded */
    mp5_ss_init(&s); s.page = MP5S_PAGES - 1;
    { int ids[8], n = mp5s_page_rows(s.page, ids); s.sel = n; }
    mp5_ss_input(&s, MPB_CROSS); assert(count_default() == MP5S_COUNT && mp5s_dirty());
    mp5_ss_input(&s, MPB_CIRCLE); assert(s.prompt);
    mp5_ss_input(&s, MPB_DOWN); mp5_ss_input(&s, MPB_DOWN); mp5_ss_input(&s, MPB_DOWN);   /* Reset puts every row back to its default = the values this run started with, so no restart is pending: 3 answers, the third Down wraps to the first */
    assert(s.psel == 0);
    no_file();
}

int main(int argc, char** argv)
{
    const char* out = argc > 1 ? argv[1] : "/tmp/mp5set";
    uint32_t* px = malloc(960 * 544 * 4);
    Mp5SettingsScreen s;
    int p;
    char name[40];
    no_file();
    mp5s_set_path("/tmp/mp5_settings_ui.ini");
    mp5s_load();
    mp5_ss_init(&s);
    for (p = 0; p < MP5S_TABS; p++) { s.page = p; s.sel = p == 0 ? 0 : 1; snprintf(name, sizeof name, "settings_page%d", p); mp5_ss_draw(px, &s); ppm(out, name, px); }
    /* input: the first row of page 1 "Vita" (Rear Touch) goes Off -> Z -> L and R by Cross, wraps back to Off */
    mp5_ss_init(&s); s.page = 1;
    assert(s.sel == 0);
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_get(MP5S_REAR) == MP5_REAR_Z);
    mp5_ss_input(&s, MPB_RIGHT); assert(mp5s_get(MP5S_REAR) == MP5_REAR_LR);
    mp5_ss_input(&s, MPB_RIGHT); assert(mp5s_get(MP5S_REAR) == MP5_REAR_LR);   /* clamped, no wrap with the d-pad */
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_get(MP5S_REAR) == MP5_REAR_OFF);
    mp5_ss_input(&s, MPB_L2); assert(s.page == 0 && s.sel == 0);
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_NINTENDO);   /* Circle-confirm layout */
    mp5_ss_input(&s, MPB_DOWN); mp5_ss_input(&s, MPB_RIGHT); mp5_ss_input(&s, MPB_RIGHT);   /* page 0 row 2: Stick Sensitivity */
    assert(mp5s_get(MP5S_STICK) == 7);
    mp5_ss_input(&s, MPB_TRIANGLE); assert(mp5s_get(MP5S_STICK) == 5);
    mp5_ss_input(&s, MPB_UP); mp5_ss_input(&s, MPB_UP); mp5_ss_input(&s, MPB_UP); assert(s.sel == s.sel);
    mp5_ss_input(&s, MPB_R2); assert(s.page == 1 && s.sel == 0);
    mp5_ss_input(&s, MPB_L2); assert(s.page == 0);
    mp5_ss_input(&s, MPB_L1); assert(s.page == MP5S_INFO_PAGE);   /* About */
    mp5_ss_input(&s, MPB_CROSS); assert(s.page == MP5S_INFO_PAGE && mp5s_is_default(MP5S_LAYOUT) == 0);   /* nothing to change there */
    mp5_ss_input(&s, MPB_R1); assert(s.page == 0);
    s.page = 1; s.sel = 1;   /* Touch Controls row (page 1: Rear Touch, Touch Controls, Extra Pads) */
    mp5_ss_input(&s, MPB_CROSS); assert(mp5s_get(MP5S_TOUCH) == 1);
    s.page = 0; s.sel = 0;
    mp5_ss_draw(px, &s); ppm(out, "settings_changed", px);
    assert(mp5s_dirty());
    assert(mp5_ss_input(&s, MPB_CIRCLE) == 0 && s.prompt);   /* unsaved changes: the box opens (no restart row changed: Save / Discard / Keep Editing) */
    assert(!mp5s_needs_restart());
    mp5_ss_draw(px, &s); ppm(out, "settings_prompt", px);
    assert(mp5_ss_input(&s, MPB_CROSS) == 1 && !s.restart_now);   /* first answer: Save */
    assert(access("/tmp/mp5_settings_ui.ini", F_OK) == 0);
    assert(!mp5s_dirty());
    /* last page: Reset to Defaults row restores everything and the file goes away on leaving */
    s.page = MP5S_PAGES - 1; s.sel = 4;
    { int ids[8]; int n = mp5s_page_rows(s.page, ids); s.sel = n; }
    mp5_ss_draw(px, &s); ppm(out, "settings_reset_row", px);
    mp5_ss_input(&s, MPB_CROSS);
    { int i; for (i = 0; i < MP5S_COUNT; i++) assert(mp5s_is_default(i)); }
    assert(mp5_ss_input(&s, MPB_START) == 0 && s.prompt);
    assert(mp5_ss_input(&s, MPB_CROSS) == 1);                 /* Save: the file goes away, everything is default again */
    assert(access("/tmp/mp5_settings_ui.ini", F_OK) != 0);
    flow_tests(px, out);
    puts("settings screen ok");
    return 0;
}

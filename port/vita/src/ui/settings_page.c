/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "port/test_env.h"
#include "settings_page.h"
#include "mp5_settings.h"
#include "mp5_msgfix.h"
#include "controls_layout.h"
#include "strings.h"
#include "port/widescreen.h"

#include "dolphin.h"
#include "game/window.h"
#include "game/process.h"
#include "game/pad.h"
#include "game/audio.h"
#include "msm.h"
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#ifdef __vita__
#include <psp2/kernel/sysmem.h>
#endif

extern u8 charWETbl[];
extern void HuWinIconsRefresh(void);
extern void msmSeSetMasterVolume(s32 vol);
extern void mp5_gxm_set_autoq(int on) __attribute__((weak));   /* port/gxm/gxm_core.cpp */

#define LINE_COL_VALUE 312          /* the value column, a multiple of the window's 24 px tab */
#define BUF_MAX 900

typedef struct { u8 b[BUF_MAX]; int n; int x; } Msg;

static void m_byte(Msg* m, int c) { if (m->n < BUF_MAX - 4) m->b[m->n++] = (u8) c; }
static void m_code(Msg* m, int c, int a) { m_byte(m, c); m_byte(m, a); }
static void m_nl(Msg* m) { m_byte(m, 10); m->x = 0; }
static void m_blank(Msg* m) { m_byte(m, 10); m_byte(m, 16); m_byte(m, 10); m->x = 0; }
static void m_color(Msg* m, int c) { m_code(m, 30, c); }
/* the message font draws ';' as a star: a sentence break instead (the next word is capitalised) */
static void semi_fix(char* d, const char* s, int n)
{
    int i;
    for (i = 0; s[i] && i < n - 1; i++) {
        d[i] = s[i] == ';' ? '.' : s[i];
        if (i > 1 && s[i - 2] == ';' && s[i - 1] == ' ' && s[i] >= 'a' && s[i] <= 'z') d[i] = (char) (s[i] - 32);
    }
    d[i] = 0;
}
static void m_text(Msg* m, const char* s)
{
    u8 tmp[200];
    char fixed[200];
    int i, k;
    semi_fix(fixed, s, sizeof fixed);
    k = mp5_msg_encode(fixed, tmp, sizeof tmp);
    for (i = 0; i < k; i++) { m_byte(m, tmp[i]); m->x += charWETbl[tmp[i]] + 1; }
}
/* wording2: text that wraps at maxw game pixels (the window does not wrap it, and a long help line ran out of the window) */
static int m_wrap(Msg* m, const char* s0, int maxw)   /* returns the number of lines */
{
    char word[64], fixed[200];
    const char* s = fixed;
    int lines = 1;
    semi_fix(fixed, s0, sizeof fixed);
    while (*s) {
        int k = 0, ww = 0, i;
        u8 tmp[64];
        while (*s == ' ') s++;
        while (*s && *s != ' ' && k < (int) sizeof word - 1) word[k++] = *s++;
        word[k] = 0;
        if (!k) break;
        k = mp5_msg_encode(word, tmp, sizeof tmp);
        for (i = 0; i < k; i++) ww += charWETbl[tmp[i]] + 1;
        if (m->x > 0 && m->x + charWETbl[16] + 1 + ww > maxw) { m_nl(m); lines++; }
        else if (m->x > 0) m_text(m, " ");
        m_text(m, word);
    }
    return lines;
}
static void m_tab_to(Msg* m, int col)
{
    while (m->x < col) { m_byte(m, 12); m->x = 24 * ((m->x + 24) / 24); }
}
static void m_icon(Msg* m, int code) { m_code(m, 14, code); m->x += 21; }

#ifdef __vita__
extern int mp5_restart_app(void);   /* vita_psvshell.c */
#endif
extern void mp5_report_page_run(void);   /* net/ui/report_page.c (P6): About page row "Send a problem report" */
#ifdef __vita__
extern void mp5_disc_prep_request(void);   /* vita_disc_prep.c: About page row "Convert for faster loading" */
#endif
static int s_conv_armed;                    /* the convert row was pressed once: the second press restarts the game into the conversion screen */

static int s_page, s_sel;
static int s_prompt, s_psel, s_save_failed;     /* the mp5_str(MP5_STR_SET_SAVE_Q) box (leaving with unsaved changes) */
static int s_custom, s_csel;                    /* Customize Buttons sub-screen (Controls -> Layout: Custom) */
static int s_audio_touched;                     /* a volume was moved in this run: apply even when it is back at full */
enum { PR_SAVE_RESTART, PR_SAVE_LATER, PR_SAVE, PR_DISCARD, PR_STAY };
static HUWINID s_win = HUWIN_NONE;

static int page_rows(int page, int* ids)
{
    int n;
    if (page == MP5S_INFO_PAGE) { ids[0] = -2; if (mp5s_about_convert_row()) { ids[1] = -3; return 2; } return 1; }   /* About: lines and one or two action rows (-2 problem report, -3 convert the disc) */
    n = mp5s_page_rows(page, ids);
    if (page == MP5S_PAGES - 1) ids[n++] = -1;      /* the mp5_str(MP5_STR_SET_RESET_ROW) row closes the last page with rows */
    return n;
}

static int prompt_opts(int* k)
{
    int n = 0;
    if (mp5s_needs_restart()) { k[n++] = PR_SAVE_RESTART; k[n++] = PR_SAVE_LATER; }
    else k[n++] = PR_SAVE;
    k[n++] = PR_DISCARD; k[n++] = PR_STAY;
    return n;
}

static void build_prompt(Msg* m)
{
    const char* const label[] = { mp5_str(MP5_STR_SET_LBL_SAVE_RESTART), mp5_str(MP5_STR_SET_LBL_SAVE_LATER), mp5_str(MP5_STR_SET_LBL_SAVE), mp5_str(MP5_STR_SET_LBL_DISCARD), mp5_str(MP5_STR_SET_LBL_KEEP_EDITING) };
    int k[4], n = prompt_opts(k), i;
    m->n = 0; m->x = 0;
    m_color(m, 6);
    m_text(m, mp5_str(MP5_STR_SET_SAVE_Q));
    m_color(m, 8);
    m_blank(m);
    m_text(m, mp5s_needs_restart() ? mp5_str(MP5_STR_SET_NEEDS_RESTART) : mp5_str(MP5_STR_SET_NOT_SAVED));
    m_nl(m);
    m_blank(m);
    for (i = 0; i < n; i++) {
        m_color(m, i == s_psel ? 7 : 8);
        if (i == s_psel) m_icon(m, 15); else m_text(m, "   ");
        m_text(m, " ");
        m_text(m, label[k[i]]);
        m_nl(m);
    }
    for (; i < 4; i++) { m_byte(m, 16); m_nl(m); }
    m_color(m, 6);
    if (s_save_failed) m_text(m, mp5_str(MP5_STR_SET_SAVE_FAILED));
    m_color(m, 8);
    m_nl(m);
    m_blank(m);
    m_icon(m, 1); m_text(m, mp5_str(MP5_STR_SET_CHOOSE));
    m_icon(m, 3); m_text(m, " OK  ");   /* the confirm button picks the marked line */
    m_icon(m, 4); m_text(m, mp5_str(MP5_STR_SET_KEEP_EDITING_HINT));
    m_byte(m, 0);
}

static const int k_custom_srcs[] = {
    VS_CROSS, VS_CIRCLE, VS_SQUARE, VS_TRIANGLE, VS_L, VS_R, VS_START, VS_SELECT, VS_REAR
};
#define N_CUSTOM_SRCS ((int) (sizeof k_custom_srcs / sizeof k_custom_srcs[0]))

/* a PS TV has no back panel */
static int custom_src_ok(int vs)
{
#ifdef __vita__
    if (vs == VS_REAR && sceKernelIsPSVitaTV() > 0) return 0;
#endif
    (void) vs;
    return 1;
}

/* On leaving the editor: A and B must each be pressable and not the same button, or the menus cannot be used to put it right */
static void custom_fix_confirm_cancel(void)
{
    int role, i, r;
    for (role = 0; role < 2; role++) {
        int vs = mp5s_custom_bind_get(role);
        if (custom_src_ok(vs) && !(role == 1 && vs == mp5s_custom_bind_get(0))) continue;
        for (i = 0; i < N_CUSTOM_SRCS; i++) {
            if (k_custom_srcs[i] == VS_REAR) continue;
            for (r = 0; r < MP5_CUSTOM_BIND_COUNT; r++) if (r != role && mp5s_custom_bind_get(r) == k_custom_srcs[i]) break;
            if (r == MP5_CUSTOM_BIND_COUNT) { mp5s_custom_bind_set(role, k_custom_srcs[i]); break; }
        }
    }
}

static void custom_cycle(int role, int dir)
{
    int cur = mp5s_custom_bind_get(role), idx = 0, i;
    for (i = 0; i < N_CUSTOM_SRCS; i++) {
        if (k_custom_srcs[i] == cur) { idx = i; break; }
    }
    do idx = (idx + dir + N_CUSTOM_SRCS) % N_CUSTOM_SRCS; while (!custom_src_ok(k_custom_srcs[idx]));
    mp5s_custom_bind_set(role, k_custom_srcs[idx]);
    HuAudFXPlay(0);
}

static void build_custom(Msg* m)
{
    int cpage = s_csel / 4, start = cpage * 4, i, hl;
    char head[64];
    m->n = 0; m->x = 0;
    m_color(m, 6);
    sprintf(head, "Customize Buttons (%d/2)", cpage + 1);
    m_text(m, head);
    m_color(m, 8);
    m_blank(m);
    for (i = start; i < start + 4 && i < MP5_CUSTOM_BIND_COUNT; i++) {
        int sel = i == s_csel;
        int src = mp5s_custom_bind_get(i);
        m_color(m, sel ? 7 : 8);
        if (sel) m_icon(m, 15); else m_text(m, "   ");
        m_text(m, " ");
        m_text(m, mp5s_custom_bind_action_name(i));
        m_tab_to(m, LINE_COL_VALUE);
        if (sel) m_icon(m, 14); else m_text(m, "   ");
        m_text(m, mp5_vs_name(src));
        if (sel) { m_text(m, " "); m_icon(m, 15); }
        m_color(m, 8);
        m_nl(m);
    }
    m_byte(m, 16); m_nl(m);
    m_blank(m);
    m_color(m, 8);
    hl = m_wrap(m, "Choose the Vita button for each action.", 496);
    m_color(m, 8);
    m_nl(m);
    if (hl < 2) { m_byte(m, 16); m_nl(m); }
    m_byte(m, 16);
    m_nl(m);
    m_icon(m, 1); m_icon(m, 14); m_icon(m, 15); m_text(m, mp5_str(MP5_STR_SET_CHANGE));
    m_icon(m, 4); m_text(m, mp5_str(MP5_STR_SET_BACK));
    m_icon(m, 6); m_text(m, mp5_str(MP5_STR_SET_DEFAULT));
    m_icon(m, 9); m_icon(m, 7); m_text(m, mp5_str(MP5_STR_SET_PAGE));
    m_byte(m, 0);
}

static void build(Msg* m)
{
    if (s_prompt) { build_prompt(m); return; }
    if (s_custom) { build_custom(m); return; }
    int ids[MP5S_ROWS_MAX + 1], n = page_rows(s_page, ids), i;
    char head[64], val[40];
    m->n = 0; m->x = 0;
    m_color(m, 6);
    sprintf(head, "%s (%d/%d)", mp5s_page_title(s_page), s_page + 1, MP5S_TABS);
    m_text(m, head);
    m_color(m, 8);
    m_blank(m);
    if (s_page == MP5S_INFO_PAGE) {
        char line[120];
        for (i = 0; mp5s_about_line(i, line, sizeof line); i++) {
            const char* t = line;
            int col = 8;
            if (*t == '!') { t++; col = 6; } else if (*t == '-') { t++; col = 8; }
            m_color(m, col);
            m_text(m, t);
            m_nl(m);
        }
        m_color(m, s_sel == 0 ? 7 : 8);
        if (s_sel == 0) m_icon(m, 15); else m_text(m, "   ");
        m_text(m, " Send a problem report");   /* P6: the About page's first row; A opens net/ui/report_page.c */
        m_nl(m);
        if (mp5s_about_convert_row()) {
            m_color(m, s_sel == 1 ? 7 : 8);
            if (s_sel == 1) m_icon(m, 15); else m_text(m, "   ");
            if (s_conv_armed) { m_text(m, " Press "); m_icon(m, 3); m_text(m, " again: restarts and converts"); }   /* {14:3} = the confirm button of the control layout */
            else m_text(m, " " MP5S_ABOUT_CONVERT_LABEL);
            m_nl(m);
        }
        m_color(m, 8);
        m_icon(m, 3); m_text(m, " Open  ");   /* {14:3} = the confirm button (was the stick glyph) */
        m_icon(m, 4); m_text(m, mp5_str(MP5_STR_SET_BACK));
        m_icon(m, 9); m_icon(m, 7); m_text(m, mp5_str(MP5_STR_SET_PAGE));
        m_byte(m, 0);
        return;
    }
    for (i = 0; i < n; i++) {
        int sel = i == s_sel;
        m_color(m, sel ? 7 : 8);
        if (ids[i] < 0) {
            m_text(m, mp5_str(MP5_STR_SET_RESET_ROW));
        } else {
            const mp5s_desc* d = mp5s_info(ids[i]);
            m_text(m, d->name);
            m_tab_to(m, LINE_COL_VALUE);
            if (sel && !(mp5s_get(ids[i]) <= (d->is_scale ? 1 : 0))) m_icon(m, 14); else m_text(m, "   ");
            m_text(m, mp5s_value_text(ids[i], val, sizeof val));
            const int wide = m->x > LINE_COL_VALUE + 160;   /* "Nintendo-style": no room for the spaces, the star would go to the next line */
            if (sel && !(d->is_scale ? mp5s_get(ids[i]) >= 10 : mp5s_get(ids[i]) >= d->nchoice - 1)) { if (!wide) m_text(m, " "); m_icon(m, 15); }
            if (!mp5s_is_default(ids[i])) { if (!wide) m_text(m, " "); m_icon(m, 18); }
        }
        m_color(m, 8);
        m_nl(m);
    }
    for (; i < MP5S_ROWS_MAX; i++) { m_byte(m, 16); m_nl(m); }
    {
        /* the help is always two lines high and the footer stays put: with the applies-next-start line the blank above is one line shorter */
        int next = ids[s_sel] >= 0 && mp5s_info(ids[s_sel])->next_start, hl;
        const char* help;
        if (next) m_nl(m); else m_blank(m);
        if (next) { m_color(m, 6); m_text(m, mp5_str(MP5_STR_SET_APPLIES_NEXT)); m_nl(m); }
        m_color(m, 8);   /* white: the grey of code 10 was hard to read on the window's purple */
        if (ids[s_sel] < 0) help = mp5_str(MP5_STR_SET_RESET_HELP);
        else if (ids[s_sel] == MP5S_LAYOUT && mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_CUSTOM)
            help = "Custom layout: press Confirm to remap buttons.";
        else help = mp5s_info(ids[s_sel])->help;
        hl = m_wrap(m, help, 496);
        m_color(m, 8);
        m_nl(m);
        if (hl < 2) { m_byte(m, 16); m_nl(m); }
        m_byte(m, 16);   /* one spacer line so two help lines still fit the window */
        m_nl(m);
    }
    m_icon(m, 1); m_icon(m, 14); m_icon(m, 15); m_text(m, mp5_str(MP5_STR_SET_CHANGE));
    m_icon(m, 4); m_text(m, mp5_str(MP5_STR_SET_BACK));
    m_icon(m, 6); m_text(m, mp5_str(MP5_STR_SET_DEFAULT));
    m_icon(m, 9); m_icon(m, 7); m_text(m, mp5_str(MP5_STR_SET_PAGE));
    m_byte(m, 0);
}

void mp5_settings_apply_audio(void)
{
    /* the stored volumes are applied only when they differ from full, so an untouched game keeps the original mix */
    if (mp5s_get(MP5S_MUSIC) != 10 || s_audio_touched) msmMusSetMasterVolume(mp5s_volume_pct(MP5S_MUSIC) * 127 / 100);
    if (mp5s_get(MP5S_SFX) != 10 || s_audio_touched) msmSeSetMasterVolume(mp5s_volume_pct(MP5S_SFX) * 127 / 100);
}

static void applied(int id)
{
    switch (id) {
        case MP5S_LAYOUT: case MP5S_REAR: HuWinIconsRefresh(); break;
        case MP5S_MUSIC: case MP5S_SFX: s_audio_touched = 1; mp5_settings_apply_audio(); break;
        case MP5S_ASPECT: PortWsSetMode(mp5s_widescreen_mode()); break;
        case MP5S_AUTOQ: if (mp5_gxm_set_autoq) mp5_gxm_set_autoq(mp5s_autoq_enabled()); break;
        default: break;
    }
}

static void change(int id, int dir)
{
    const mp5s_desc* d = mp5s_info(id);
    int v = mp5s_get(id), nv;
    if (d->is_scale) nv = v + dir < 1 ? 1 : v + dir > 10 ? 10 : v + dir;
    else nv = (v + dir < 0) ? 0 : (v + dir >= d->nchoice) ? d->nchoice - 1 : v + dir;
    if (nv == v) return;
    mp5s_set(id, nv);
    HuAudFXPlay(0);
    applied(id);
}

static void to_default(int id)
{
    if (!mp5s_is_default(id)) { mp5s_set(id, mp5s_info(id)->def); HuAudFXPlay(0); applied(id); }
}

static u16 pad_down(void) { return HuPadBtnDown[0] | HuPadBtnDown[1] | HuPadBtnDown[2] | HuPadBtnDown[3]; }
static u8 pad_rep(void)
{
    int i;
    u8 r = 0;
    for (i = 0; i < 4; i++) r |= (u8) (HuPadDStkRep[i] | (HuPadBtnRep[i] & PAD_BUTTON_DIR));
    return r;
}

void mp5_settings_page_run(void)
{
    extern void host_test_note(const char *key, int val);   /* pad_script.c: a test script waits for the page */
    static Msg m;
    int ids[MP5S_ROWS_MAX + 1], n, done = 0, redraw = 1, restart = 0;
    GXColor unused;
    (void) unused;
    s_page = 0; s_sel = 0; s_prompt = 0; s_psel = 0; s_save_failed = 0;
    s_custom = 0; s_csel = 0;
    s_win = HuWinCreate(16.0f, 56.0f, 544, 368, 0);
    if (s_win == HUWIN_NONE) return;
    HuWinMesSpeedSet(s_win, 0);
    HuWinPriSet(s_win, 0);
    HuWinBGTPLvlSet(s_win, 1.0f);   /* opaque: the wheel / pause text behind must not show through */
    HuAudFXPlay(2);
    HuWinDispOff(s_win);
    HuWinExOpen(s_win);             /* the game's own window opening (and HuWinExClose below) */
    while (!done) {
        u16 down;
        u8 rep;
        n = page_rows(s_page, ids);
        down = pad_down();
        rep = pad_rep();
        host_test_note(s_prompt ? "setask" : "setpage", s_prompt ? s_psel : s_page);
        host_test_note("unlock", mp5s_unlock_all());
        if (s_prompt) {
            int k[4], pn = prompt_opts(k);
            if (rep & PAD_BUTTON_UP) { s_psel = (s_psel + pn - 1) % pn; HuAudFXPlay(0); redraw = 1; }
            else if (rep & PAD_BUTTON_DOWN) { s_psel = (s_psel + 1) % pn; HuAudFXPlay(0); redraw = 1; }
            if (down & PAD_BUTTON_B) { s_prompt = 0; HuAudFXPlay(3); redraw = 1; }
            else if (down & PAD_BUTTON_A) {
                int what = k[s_psel];
                if (what == PR_STAY) { s_prompt = 0; HuAudFXPlay(3); }
                else if (what == PR_DISCARD) {
                    int i;
                    mp5s_discard();
                    for (i = 0; i < MP5S_COUNT; i++) applied(i);   /* the changes were live while editing: put the picture, sound and icons back */
                    HuAudFXPlay(3);
                    done = 1;
                } else if (!mp5s_save()) { s_save_failed = 1; HuAudFXPlay(3); }
                else {
                    HuAudFXPlay(2);
                    done = 1;
                    restart = what == PR_SAVE_RESTART;
                }
                redraw = 1;
            }
        } else if (s_custom) {
            if (rep & PAD_BUTTON_UP) { s_csel = (s_csel + MP5_CUSTOM_BIND_COUNT - 1) % MP5_CUSTOM_BIND_COUNT; HuAudFXPlay(0); redraw = 1; }
            else if (rep & PAD_BUTTON_DOWN) { s_csel = (s_csel + 1) % MP5_CUSTOM_BIND_COUNT; HuAudFXPlay(0); redraw = 1; }
            else if (rep & PAD_BUTTON_LEFT) { custom_cycle(s_csel, -1); redraw = 1; }
            else if (rep & PAD_BUTTON_RIGHT) { custom_cycle(s_csel, +1); redraw = 1; }
            if (down & PAD_BUTTON_A) { custom_cycle(s_csel, +1); redraw = 1; }
            if (down & PAD_BUTTON_Y) { mp5s_custom_bind_reset(); HuAudFXPlay(0); redraw = 1; }
            if (down & (PAD_TRIGGER_L | PAD_TRIGGER_R)) { s_csel = (s_csel + 4) % MP5_CUSTOM_BIND_COUNT; HuAudFXPlay(0); redraw = 1; }
            if (down & PAD_BUTTON_B) { s_custom = 0; custom_fix_confirm_cancel(); HuWinIconsRefresh(); HuAudFXPlay(3); redraw = 1; }
        } else {
        if (rep & PAD_BUTTON_UP) { s_sel = (s_sel + n - 1) % n; HuAudFXPlay(0); redraw = 1; }
        else if (rep & PAD_BUTTON_DOWN) { s_sel = (s_sel + 1) % n; HuAudFXPlay(0); redraw = 1; }
        else if (rep & PAD_BUTTON_LEFT) { if (ids[s_sel] >= 0) change(ids[s_sel], -1); redraw = 1; }
        else if (rep & PAD_BUTTON_RIGHT) { if (ids[s_sel] >= 0) change(ids[s_sel], +1); redraw = 1; }
        if (s_page == MP5S_INFO_PAGE && (down & (PAD_BUTTON_UP | PAD_BUTTON_DOWN | PAD_TRIGGER_L | PAD_TRIGGER_R | PAD_BUTTON_B))) s_conv_armed = 0;
        if ((down & PAD_BUTTON_A) && s_page == MP5S_INFO_PAGE) {
            if (s_sel == 1 && mp5s_about_convert_row()) {   /* Convert for faster loading: the second press remembers the wish and starts the app again; the screen comes up at the start */
                if (!s_conv_armed) { s_conv_armed = 1; HuAudFXPlay(2); }
                else {
#ifdef __vita__
                    mp5_disc_prep_request();
                    (void) mp5_restart_app();
#else
                    printf("[settings] convert the disc requested (host build: nothing to convert)\n");
#endif
                    s_conv_armed = 0;
                }
            } else mp5_report_page_run();
            redraw = 1;
        }
        else if (down & PAD_BUTTON_A) {
            if (ids[s_sel] == -1) { int i; mp5s_reset(); HuAudFXPlay(2); for (i = 0; i < MP5S_COUNT; i++) applied(i); }
            else if (ids[s_sel] == MP5S_LAYOUT && mp5s_get(MP5S_LAYOUT) == MP5_LAYOUT_CUSTOM) {
                s_custom = 1; s_csel = 0; HuAudFXPlay(2);
            } else {
                const mp5s_desc* d = mp5s_info(ids[s_sel]);
                if (d->is_scale) change(ids[s_sel], mp5s_get(ids[s_sel]) >= 10 ? -9 : +1);
                else { int v = mp5s_get(ids[s_sel]); change(ids[s_sel], v + 1 >= d->nchoice ? -v : +1); }
            }
            redraw = 1;
        }
        if (down & PAD_BUTTON_Y) { if (ids[s_sel] >= 0) to_default(ids[s_sel]); redraw = 1; }
        if (down & PAD_TRIGGER_L) { s_page = (s_page + MP5S_TABS - 1) % MP5S_TABS; s_sel = 0; HuAudFXPlay(0); redraw = 1; }
        if (down & PAD_TRIGGER_R) { s_page = (s_page + 1) % MP5S_TABS; s_sel = 0; HuAudFXPlay(0); redraw = 1; }
        if (down & PAD_BUTTON_B) {
            if (mp5s_dirty()) { s_prompt = 1; s_psel = 0; s_save_failed = 0; HuAudFXPlay(2); redraw = 1; }   /* unsaved changes: ask */
            else { HuAudFXPlay(3); done = 1; }
        }
        }
        if (redraw) {
            n = page_rows(s_page, ids);
            if (s_sel >= n) s_sel = n - 1;
            build(&m);
            HuWinHomeClear(s_win);
            HuWinMesSet(s_win, (u32) (uintptr_t) m.b);
            if (MP5_TEST_ENV("MP5_SETTINGS_LOG")) fprintf(stderr, "[settings] page %d row %d prompt %d unlock %d\n", s_page, s_sel, s_prompt, mp5s_unlock_all());
            redraw = 0;
        }
        HuPrcVSleep();
    }
    s_prompt = 0;
    s_custom = 0;
    HuWinExClose(s_win);
    HuWinKill(s_win);
    s_win = HUWIN_NONE;
    HuPrcVSleep();
    if (restart) {   /* "Save and Start Again": the settings are written; start the app again (only returns when that failed) */
#ifdef __vita__
        (void) mp5_restart_app();
#else
        printf("[settings] restart requested (host build: nothing to start again)\n");
#endif
    }
}

/* The pause screen's choice (Continue is the default; in Free Play also Restart and Quit): a normal window choice message (13 = default item, 15 = item).
 * The caller shows it in a game window and reads the choice with HuWinChoiceSet / HuWinChoiceNowGet. */
const u8* mp5_pause_menu_mes(int lines)
{
    static Msg m;
    const char* st = mp5_str(MP5_STR_SET_SETTINGS);
    m.n = 0; m.x = 0;
    m_color(&m, 8);
    m_byte(&m, 12); m_byte(&m, 13); m_text(&m, mp5_str(MP5_STR_BTN_CONTINUE)); m_nl(&m);   /* 12: a tab, room for the hand inside the window */
    if (lines & PAUSE_MENU_RESTART) { m_byte(&m, 12); m_byte(&m, 15); m_text(&m, mp5_str(MP5_STR_PAUSE_RESTART)); m_nl(&m); }
    m_byte(&m, 12); m_byte(&m, 15); m_text(&m, *st == ' ' ? st + 1 : st);
    if (lines & PAUSE_MENU_QUIT) { m_nl(&m); m_byte(&m, 12); m_byte(&m, 15); m_text(&m, mp5_str(MP5_STR_PAUSE_QUIT)); }
    m_byte(&m, 0);
    return m.b;
}

/* The board's pause screen (src/game/board/pause.c): its help text with one line more, " Vita Settings" on Y (Triangle in the Standard layout) */
const u8* mp5_board_pause_mes(const u8* orig)
{
    static Msg m;
    int i, last = -1;
    for (i = 0; orig[i]; i++) {
        if (orig[i] == 14 || orig[i] == 28 || orig[i] == 30 || orig[i] == 31) { if (!orig[++i]) break; }
        else if (orig[i] == 10) last = i;
    }
    if (last < 0) return orig;
    m.n = 0; m.x = 0;
    for (i = 0; i <= last; i++) m_byte(&m, orig[i]);
    m_icon(&m, 6);
    m_text(&m, mp5_str(MP5_STR_SET_VITA_SETTINGS));
    m_nl(&m);
    for (i = last + 1; orig[i]; i++) m_byte(&m, orig[i]);
    m_byte(&m, 0);
    return m.b;
}

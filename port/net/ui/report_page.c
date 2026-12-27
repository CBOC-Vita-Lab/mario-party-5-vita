/* SPDX-License-Identifier: GPL-3.0-or-later */
/* "Send a problem report" page (P6): see report_page.h.  Window and message helpers follow vita/src/ui/settings_page.c and hub_page.c (same game window, same control codes). */
#include "report_page.h"
#include "mp5_msgfix.h"

#include "dolphin.h"
#include "game/window.h"
#include "game/process.h"
#include "game/pad.h"
#include "game/audio.h"
#include <string.h>
#include <stdint.h>
#include <stdio.h>

extern u8 charWETbl[];

/* vita/src/vita_report.c (weak: a build without it shows "not available") */
extern int mp5_report_queue(const char* kind, const char* note) __attribute__((weak));
extern int mp5_report_pending(void) __attribute__((weak));
extern int mp5_report_online_live(void) __attribute__((weak));
extern int mp5_report_online_ready(void) __attribute__((weak));
extern int mp5_report_sent(void) __attribute__((weak));
extern void mp5_report_pump(void) __attribute__((weak));
extern const char* mp5_report_error(void) __attribute__((weak));
extern int mp5_report_what_line(int i, char* out, int n) __attribute__((weak));
/* net/vendor/vlink/np_keyboard.h (the Vita system keyboard; kind 2 = free text) */
extern int NpKeyboardAvailable(void);
extern int NpKeyboardOpen(const char* title, const char* initial, int maxChars, int kind);
extern int NpKeyboardPoll(char* out, size_t size);

#define BUF_MAX 1500
#define TEXT_W 500
#define NOTE_CHARS 100          /* one line: what the Vita keyboard takes here */
typedef struct { u8 b[BUF_MAX]; int n; int x; } Msg;

static void m_byte(Msg* m, int c) { if (m->n < BUF_MAX - 4) m->b[m->n++] = (u8) c; }
static void m_code(Msg* m, int c, int a) { m_byte(m, c); m_byte(m, a); }
static void m_nl(Msg* m) { m_byte(m, 10); m->x = 0; }
static void m_blank(Msg* m) { m_byte(m, 10); m_byte(m, 16); m_byte(m, 10); m->x = 0; }
static void m_color(Msg* m, int c) { m_code(m, 30, c); }
static void m_text(Msg* m, const char* s)
{
    u8 tmp[200];
    int i, k = mp5_msg_encode(s, tmp, sizeof tmp);
    for (i = 0; i < k; i++) { m_byte(m, tmp[i]); m->x += charWETbl[tmp[i]] + 1; }
}
static void m_icon(Msg* m, int code) { m_code(m, 14, code); m->x += 21; }
static void m_para(Msg* m, const char* s)
{
    char word[48];
    while (*s) {
        int k = 0, w = 0;
        u8 enc[48];
        while (*s == ' ') s++;
        while (*s && *s != ' ' && k < (int) sizeof word - 1) word[k++] = *s++;
        word[k] = 0;
        if (!k) break;
        k = mp5_msg_encode(word, enc, sizeof enc);
        for (w = 0, k = k - 1; k >= 0; k--) w += charWETbl[enc[k]] + 1;
        if (m->x > 0 && m->x + 8 + w > TEXT_W) m_nl(m);
        else if (m->x > 0) m_text(m, " ");
        m_text(m, word);
    }
    m_nl(m);
}

static u16 pad_down(void) { return HuPadBtnDown[0] | HuPadBtnDown[1] | HuPadBtnDown[2] | HuPadBtnDown[3]; }
static u8 pad_rep(void)
{
    int i;
    u8 r = 0;
    for (i = 0; i < 4; i++) r |= (u8) (HuPadDStkRep[i] | (HuPadBtnRep[i] & PAD_BUTTON_DIR));
    return r;
}

static const char* const k_preset[] = {
    "", "The game froze", "The game closed by itself", "The picture looks wrong", "The sound is wrong",
    "The game is too slow", "A Mini-Game has a problem", "The controls do not work", "Something else is wrong"
};
#define N_PRESET ((int) (sizeof k_preset / sizeof k_preset[0]))

enum { R_NONE, R_SAVED, R_SENDING, R_SENT, R_ERROR, R_UNAVAILABLE };
enum { ROW_NOTE, ROW_SEND, ROW_COUNT };

static char s_note[NOTE_CHARS * 4 + 1];
static int s_sel, s_preset, s_result, s_kb;

static int keyboard_ok(void) { return NpKeyboardAvailable(); }

static void build(Msg* m)
{
    char line[160];
    int i;
    m->n = 0; m->x = 0;
    m_color(m, 6);
    m_text(m, "Send a problem report");
    m_color(m, 8);
    m_blank(m);
    m_color(m, s_sel == ROW_NOTE ? 7 : 8);
    if (s_sel == ROW_NOTE) m_icon(m, 15); else m_text(m, "   ");
    m_text(m, " Note: ");
    m_color(m, 10);
    snprintf(line, sizeof line, "%.50s", s_note[0] ? s_note : "(none)");
    m_text(m, line);
    m_nl(m);
    m_color(m, s_sel == ROW_SEND ? 7 : 8);
    if (s_sel == ROW_SEND) m_icon(m, 15); else m_text(m, "   ");
    m_text(m, " Send report");
    m_nl(m);
    m_color(m, 8);
    m_blank(m);
    m_color(m, 6);
    m_text(m, "What is sent:");
    m_nl(m);
    m_color(m, 10);
    for (i = 0; mp5_report_what_line && mp5_report_what_line(i, line, sizeof line); i++) { m_text(m, "- "); m_text(m, line); m_nl(m); }
    m_color(m, 8);
    m_blank(m);
    switch (s_result) {
        case R_SAVED:
            m_color(m, 6);
            m_para(m, "Saved on the memory card. Online is not available yet, so it is sent later, when Online is available and you are signed in.");
            break;
        case R_SENDING: m_color(m, 6); m_para(m, "Sending..."); break;
        case R_SENT: m_color(m, 6); m_para(m, "Sent. Thank you."); break;
        case R_ERROR:
            m_color(m, 6);
            m_para(m, mp5_report_error && mp5_report_error()[0] ? mp5_report_error() : "The report could not be sent. It stays on the memory card.");
            break;
        case R_UNAVAILABLE: m_color(m, 6); m_para(m, "Reports are not available in this build."); break;
        default:
            m_color(m, 10);
            m_para(m, mp5_report_online_live && mp5_report_online_live()
                       ? "Nothing is sent until you choose Send report. If Online is not reachable, the report waits on the memory card."
                       : "Online is not available yet. A report is saved on the memory card and sent later, when Online is available. Nothing is sent until you choose Send report.");
            break;
    }
    m_color(m, 8);
    m_blank(m);
    m_icon(m, 1);
    m_text(m, s_sel == ROW_NOTE ? (keyboard_ok() ? " Write note  " : " Next note  ") : " Send  ");
    if (s_sel == ROW_NOTE && keyboard_ok()) { m_icon(m, 14); m_icon(m, 15); m_text(m, " Presets  "); }
    m_icon(m, 4); m_text(m, " Back");
    m_byte(m, 0);
}

void mp5_report_page_run(void)
{
    static Msg m;
    HUWINID win;
    int done = 0, redraw = 1;
    s_note[0] = 0; s_sel = ROW_NOTE; s_preset = 0; s_result = R_NONE; s_kb = 0;
    win = HuWinCreate(16.0f, 16.0f, 544, 480, 0);
    if (win == HUWIN_NONE) return;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0);
    HuAudFXPlay(2);
    HuPrcVSleep();
    while (!done) {
        const u16 down = pad_down();
        const u8 rep = pad_rep();
        if (s_kb) {   /* the system keyboard is open: it has the pad until it answers */
            char out[NOTE_CHARS * 4 + 1];
            const int r = NpKeyboardPoll(out, sizeof out);
            if (r == 1) { snprintf(s_note, sizeof s_note, "%.*s", NOTE_CHARS * 4, out); s_kb = 0; redraw = 1; }
            else if (r != 0) { s_kb = 0; redraw = 1; }
        } else {
            if (rep & (PAD_BUTTON_UP | PAD_BUTTON_DOWN)) { s_sel = (s_sel + 1) % ROW_COUNT; HuAudFXPlay(0); redraw = 1; }
            if (s_sel == ROW_NOTE && (rep & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT))) {
                s_preset = (s_preset + ((rep & PAD_BUTTON_RIGHT) ? 1 : N_PRESET - 1)) % N_PRESET;
                snprintf(s_note, sizeof s_note, "%s", k_preset[s_preset]);
                HuAudFXPlay(0); redraw = 1;
            }
            if (down & PAD_BUTTON_A) {
                if (s_sel == ROW_NOTE) {
                    if (keyboard_ok()) { if (NpKeyboardOpen("Note (one line)", s_note, NOTE_CHARS, 2) == 0) s_kb = 1; }
                    else { s_preset = (s_preset + 1) % N_PRESET; snprintf(s_note, sizeof s_note, "%s", k_preset[s_preset]); }
                    HuAudFXPlay(0);
                } else if (s_result != R_SENDING) {
                    if (!mp5_report_queue) s_result = R_UNAVAILABLE;
                    else if (!mp5_report_queue("manual", s_note)) s_result = R_ERROR;
                    else s_result = (mp5_report_online_ready && mp5_report_online_ready()) ? R_SENDING : R_SAVED;
                    HuAudFXPlay(2);
                }
                redraw = 1;
            }
            if (down & PAD_BUTTON_B) { HuAudFXPlay(3); done = 1; }
        }
        if (mp5_report_pump) mp5_report_pump();
        if (s_result == R_SENDING) {   /* the queue empties when the server has it */
            if (mp5_report_pending && mp5_report_pending() == 0) { s_result = R_SENT; redraw = 1; }
            else if (mp5_report_error && mp5_report_error()[0]) { s_result = R_ERROR; redraw = 1; }
        }
        if (redraw) {
            build(&m);
            HuWinHomeClear(win);
            HuWinMesSet(win, (u32) (uintptr_t) m.b);
            redraw = 0;
        }
        HuPrcVSleep();
    }
    HuWinKill(win);
    HuPrcVSleep();
}

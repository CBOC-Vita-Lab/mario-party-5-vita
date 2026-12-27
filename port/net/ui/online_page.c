/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Online pages (M3-4).  See online_page.h and port/reports/mp_online.md.  Window and message helpers follow hub_page.c / lobby_page.c (same game window,
 * same control codes, Vita glyphs through the game's icon codes, the game's own sounds).  Every page is one blocking loop that sleeps one frame at a time
 * (HuPrcVSleep) and returns to the page that opened it; "launched" (a party started) unwinds all of them at once. */
#include "online_page.h"

#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* ================================================ model (no game code) ================================================ */

static int has(const char* s, const char* t) { return s && t && strstr(s, t) != NULL; }

int mp5_online_err_kind(const char* s)
{
    if (!s || !*s) return MP5_OERR_GENERIC;
    if (has(s, "update") || has(s, "different version") || has(s, "Update the game") || has(s, "version of the game")) return MP5_OERR_VERSION;
    if (has(s, "name is taken") || has(s, "name is not allowed") || has(s, "A name needs") || has(s, "A name can have")) return MP5_OERR_NAME;
    if (has(s, "is full")) return MP5_OERR_FULL;
    if (has(s, "could not be reached") || has(s, "did not answer") || has(s, "Check your connection") || has(s, "No connection") || has(s, "busy talking") ||
        has(s, "no internet") || has(s, "Wi-Fi") || has(s, "efused") || has(s, "resolve") || has(s, "timed out") || has(s, "imeout") ||
        has(s, "nreachable") || has(s, "ould not connect") || has(s, "onnection") || has(s, "network") || has(s, "Network")) return MP5_OERR_NO_NETWORK;
    if (has(s, "answered with an error") || has(s, "unexpected answer") || has(s, "maintenance") || has(s, "too busy") || has(s, "is busy") || has(s, "try again later") ||
        has(s, "Try again later") || has(s, "not available right now")) return MP5_OERR_SERVER;
    if (has(s, "No room has that code") || has(s, "is closed") || has(s, "was closed") || has(s, "already started") || has(s, "host left") ||
        has(s, "removed from the room") || has(s, "party is over") || has(s, "no open room") || has(s, "no longer")) return MP5_OERR_CLOSED;
    return MP5_OERR_GENERIC;
}

const char* mp5_online_err_title(int kind)
{
    switch (kind) {
        case MP5_OERR_NO_NETWORK: return "No Connection";
        case MP5_OERR_SERVER: return "Service Unavailable";
        case MP5_OERR_FULL: return "Room Full";
        case MP5_OERR_CLOSED: return "Room Closed";
        case MP5_OERR_VERSION: return "Different Version";
        case MP5_OERR_NAME: return "Name Not Accepted";
    }
    return "Something Went Wrong";
}

const char* mp5_online_err_help(int kind)
{
    switch (kind) {
        case MP5_OERR_NO_NETWORK: return "Check that your Vita is connected to Wi-Fi. Same Wi-Fi and Nearby games still work without it.";
        case MP5_OERR_SERVER: return "This is not a problem with your Vita. Try again in a few minutes. Same Wi-Fi and Nearby games still work.";
        case MP5_OERR_FULL: return "Try another room, or create your own.";
        case MP5_OERR_CLOSED: return "Try Quick Join, or create your own room.";
        case MP5_OERR_VERSION: return "Everyone in a room needs the same version of the game.";
        case MP5_OERR_NAME: return "Names have 2 to 10 letters or digits.";
    }
    return "";
}

void mp5_online_err_text(int kind, const char* s, char* out, int cap)
{
    const char* fallback;
    int i, bad = 0;
    if (cap <= 0) return;
    switch (kind) {
        case MP5_OERR_NO_NETWORK: fallback = "The online service could not be reached."; break;
        case MP5_OERR_SERVER: fallback = "The online service is not available right now."; break;
        case MP5_OERR_FULL: fallback = "That room is full."; break;
        case MP5_OERR_CLOSED: fallback = "That room is closed."; break;
        case MP5_OERR_VERSION: fallback = "That room runs a different version of the game."; break;
        case MP5_OERR_NAME: fallback = "That name cannot be used. Pick another."; break;
        default: fallback = "Something went wrong. Please try again."; break;
    }
    if (!s || !*s || kind == MP5_OERR_NO_NETWORK) bad = 1;   /* the client's own text for a lost connection can be a socket message: always the plain sentence */
    for (i = 0; s && s[i]; i++) {
        if (s[i] == '(' || s[i] == '{' || s[i] == '[' || s[i] == '_' || s[i] == '/' || s[i] == '=' || s[i] == '\\' || (unsigned char) s[i] > 126 || (unsigned char) s[i] < 32) bad = 1;
        if (isdigit((unsigned char) s[i]) && i > 0 && isdigit((unsigned char) s[i - 1]) && isdigit((unsigned char) s[i + 1])) bad = 1;   /* a status number */
    }
    if (s && strlen(s) > 120) bad = 1;
    if (s && (has(s, "X-") || has(s, "header") || has(s, "token") || has(s, "JSON") || has(s, "json") || has(s, "request") || has(s, "endpoint") || has(s, "exception") ||
              has(s, "null") || has(s, "undefined") || has(s, "client is too old") || has(s, " must ") || has(s, "bad_") || has(s, "HTTP") || has(s, "TLS") || has(s, "SSL"))) bad = 1;
    for (i = 0; s && s[i]; i++) if (isdigit((unsigned char) s[i]) && s[i + 1] == '.' && isdigit((unsigned char) s[i + 2])) bad = 1;   /* a version number or an address */
    snprintf(out, (size_t) cap, "%s", bad ? fallback : s);
}

int mp5_online_norm_room_code(const char* in, char out[8])
{
    static const char alpha[] = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";
    int n = 0;
    if (!in) return 0;
    for (; *in; in++) {
        int c = (unsigned char) *in;
        if (c == ' ' || c == '-' || c == '\t' || c == '\r' || c == '\n') continue;
        c = toupper(c);
        if (n >= 6 || !strchr(alpha, c)) return 0;
        out[n++] = (char) c;
    }
    out[n] = 0;
    return n == 6;
}

int mp5_online_norm_connect_code(const char* in, char* out, int cap)
{
    char t[24];
    int n = 0, hash = -1, i;
    if (!in || cap < 24) return 0;
    while (*in == ' ') in++;
    for (; *in && n < 22; in++) {
        int c = (unsigned char) *in;
        if (c == ' ' && hash < 0) continue;
        if (c == '#') { if (hash >= 0) return 0; hash = n; }
        else if (hash < 0 ? !(isalnum(c) || c == '-' || c == '_' || c == '.') : !isdigit(c)) { if (c == ' ') break; return 0; }
        t[n++] = (char) (hash < 0 ? toupper(c) : c);
    }
    t[n] = 0;
    if (hash < 2 || hash > 10 || n - hash - 1 < 2 || n - hash - 1 > 8) return 0;
    for (i = 0; i <= n; i++) out[i] = t[i];
    return 1;
}

int mp5_online_name_ok(const char* name)
{
    int n = 0;
    if (!name) return 0;
    for (; name[n]; n++) {
        int c = (unsigned char) name[n];
        if (!(isalnum(c) || c == ' ' || c == '-' || c == '_' || c == '.')) return 0;
    }
    if (n < 2 || n > 10) return 0;
    return name[0] != ' ' && name[n - 1] != ' ';
}

const char* mp5_online_presence_text(int p)
{
    switch (p) {
        case 1: return "Online";
        case 2: return "In a room";
        case 3: return "Playing";
    }
    return "Offline";
}

#ifndef MP5_ONLINE_NO_UI
/* ================================================ page ================================================ */

#include "mp5_msgfix.h"
#include "dolphin.h"
#include "game/window.h"
#include "game/process.h"
#include "game/pad.h"
#include "game/audio.h"

#ifdef MP5HUB_ONLINE
#include "../mp5svc.h"
#include "../mp5net_hub.h"
#include "../mp5net_game.h"
#include "lobby_page.h"
#endif

extern u8 charWETbl[];

#define BUF_MAX 1400
#define TEXT_W 500
#define BOX_TEXT_W 388          /* ... inside the 416 px boxes over the page */
static int s_textW = TEXT_W;
#define COL_RIGHT 288
#define VIS 8                          /* list rows on the screen at once */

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
static void m_tab_to(Msg* m, int col)
{
    while (m->x < col) { m_byte(m, 12); m->x = 24 * ((m->x + 24) / 24); }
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
        if (m->x > 0 && m->x + 8 + w > s_textW) m_nl(m);
        else if (m->x > 0) m_text(m, " ");
        m_text(m, word);
    }
    m_nl(m);
}
/* a name that has something to its right: cut where the column begins (a room's name may have 20 wide letters) */
static void m_text_cut(Msg* m, const char* s, int col)
{
    char t[64];
    u8 enc[80];
    int k = (int) strlen(s), i, j, w;
    if (k > (int) sizeof t - 4) k = (int) sizeof t - 4;
    for (i = k; i > 0; i--) {
        snprintf(t, sizeof t, i < (int) strlen(s) ? "%.*s.." : "%.*s", i, s);
        j = mp5_msg_encode(t, enc, sizeof enc);
        for (w = 0, j = j - 1; j >= 0; j--) w += charWETbl[enc[j]] + 1;
        if (m->x + w <= col - 10) break;
    }
    m_text(m, t);
}
static void m_footer(Msg* m, const char* a, const char* b, const char* x, const char* y)
{
    m_color(m, 8);
    if (a) { m_icon(m, 3); m_text(m, " "); m_text(m, a); m_text(m, "  "); }
    if (x) { m_icon(m, 5); m_text(m, " "); m_text(m, x); m_text(m, "  "); }
    if (y) { m_icon(m, 6); m_text(m, " "); m_text(m, y); m_text(m, "  "); }
    if (b) { m_icon(m, 4); m_text(m, " "); m_text(m, b); }
}

static u16 pad_down(void) { return HuPadBtnDown[0] | HuPadBtnDown[1] | HuPadBtnDown[2] | HuPadBtnDown[3]; }
/* direction with its own key repeat: one step per press, then every 5 frames after half a second (as hub_page.c) */
static u8 pad_rep(void)
{
    static u8 prev;
    static int held;
    int i;
    u8 cur = 0, out = 0;
    for (i = 0; i < 4; i++) cur |= (u8) (HuPadDStk[i] | (HuPadBtnRep[i] & PAD_BUTTON_DIR));
    cur &= (u8) PAD_BUTTON_DIR;
    if (cur != prev) { out = (u8) (cur & ~prev); held = 0; }
    else if (cur && ++held > 30 && (held % 5) == 0) out = cur;
    prev = cur;
    return out;
}

/* ---------------------------------------------------------------- session state ----------------------------------------------------------------- */
static HUWINID s_win = HUWIN_NONE;
static int s_own_win;
static Msg s_m;
static int s_launched;
static const char* s_screen = "";
static int s_screen_age;
static int (*s_cfg_fn)(void* cfg, void* ud) __attribute__((unused));
static void* s_cfg_ud;
static u8 s_last[BUF_MAX];
static int s_lastn = -1;
static int s_trace = -1;
static int s_kind = -1;                 /* -1 the player has not chosen yet, 0 Party Mode, 1 Mini-Game Mode (chosen on the mode select) */

void mp5_online_page_set_kind(int kind) { s_kind = kind == 1 ? 1 : kind == 0 ? 0 : -1; }

const char* mp5_online_page_screen(int* age) { if (age) *age = s_screen_age; return s_screen; }

static void scr(const char* name)
{
    if (strcmp(name, s_screen) == 0) return;
    s_screen = name;
    s_screen_age = 0;
    if (s_trace < 0) s_trace = getenv("MP5_ONLINE_TRACE") != NULL;
    if (s_trace) fprintf(stderr, "[online] screen %s\n", name);
}

/* puts s_m on the window when it changed */
static void show(void)
{
    s_m.b[s_m.n < BUF_MAX ? s_m.n : BUF_MAX - 1] = 0;
    if (s_m.n != s_lastn || memcmp(s_last, s_m.b, (size_t) s_m.n)) {
        memcpy(s_last, s_m.b, (size_t) s_m.n);
        s_lastn = s_m.n;
        HuWinHomeClear(s_win);
        HuWinMesSet(s_win, (u32) (uintptr_t) s_m.b);
    }
}
static void m_begin(const char* title)
{
    s_m.n = 0; s_m.x = 0;
    m_color(&s_m, 6);
    m_text(&s_m, title);
    m_color(&s_m, 8);
    m_blank(&s_m);
}
static void m_end(void) { m_byte(&s_m, 0); }

#ifdef MP5HUB_ONLINE

static int s_hub_open;

static void frame(void)
{
    mp5svc_pump();
    if (s_hub_open) mp5hub_poll();
    s_screen_age++;
    HuPrcVSleep();
}

/* A window set up like MdMessWinOpen does it (hub_page.c win_open). */
static HUWINID win_open(float x, float y, s16 w, s16 h)
{
    HUWINID win = HuWinCreate(x, y, w, h, 0);
    if (win == HUWIN_NONE) return win;
    HuWinPosSet(win, x, y);
    HuWinDrawNoSet(win, 0);
    HuWinPriSet(win, 0);
    HuWinMesSpeedSet(win, 0);
    HuWinDispOn(win);
    return win;
}

/* A small box on top of the page (invite toast, confirmations).  It reads the pad only from the frame after it opened (Melee audit B1), and the page sleeps
 * one frame after it closed, so the press that answered cannot reach the page.  1 = A, 0 = B.  b_label NULL: an OK box. */
static int modal(const char* title, const char* body, const char* a_label, const char* b_label)
{
    static Msg m;
    HUWINID win = HuWinCreate(80.0f, 112.0f, 416, 200, 0);
    int ret = 0;
    if (win == HUWIN_NONE) return 0;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0);
    HuWinBGTPLvlSet(win, 1.0f);                     /* the page's lines do not show through */
    m.n = 0; m.x = 0;
    m_color(&m, 6); m_text(&m, title);
    m_color(&m, 8); m_blank(&m);
    s_textW = BOX_TEXT_W; m_para(&m, body); s_textW = TEXT_W;
    m_nl(&m);
    m_icon(&m, 3); m_text(&m, " "); m_text(&m, a_label ? a_label : "OK");
    if (b_label) { m_text(&m, "  "); m_icon(&m, 4); m_text(&m, " "); m_text(&m, b_label); }
    m_byte(&m, 0);
    HuWinHomeClear(win);
    HuWinMesSet(win, (u32) (uintptr_t) m.b);
    HuAudFXPlay(2);
    frame();                                         /* the frame the box opened ends here: nothing was read in it */
    for (;;) {
        u16 down = pad_down();
        if (down & PAD_BUTTON_A) { HuAudFXPlay(2); ret = 1; break; }
        if (b_label && (down & PAD_BUTTON_B)) { HuAudFXPlay(3); ret = 0; break; }
        if (!b_label && (down & PAD_BUTTON_B)) { HuAudFXPlay(3); ret = 1; break; }
        frame();
    }
    HuWinKill(win);
    frame();
    s_lastn = -1;
    return ret;
}

/* ---------------------------------------------------------------- text entry ------------------------------------------------------------------------ */
extern int NpKeyboardAvailable(void);
extern int NpKeyboardOpen(const char* title, const char* initial, int maxChars, int kind);
extern int NpKeyboardPoll(char* out, size_t size);
extern const char* NpKeyboardSuggestion(void) __attribute__((weak));
/* Online Settings reader (port/net/mp5net_settings.c): weak so this page links without it */
extern const char* mp5net_settings_name(char* buf, int cap, const char* fallback) __attribute__((weak));
extern int mp5net_settings_delay(void) __attribute__((weak));
extern int mp5net_settings_relay_only(void) __attribute__((weak));
extern void mp5net_settings_apply(void) __attribute__((weak));

/* Pad character editor (no keyboard on the platform): Up/Down change the last character, Right adds one, Left removes one, A OK, B cancel. */
static int pad_edit(const char* title, const char* charset, const char* init, char* out, int cap, int maxlen)
{
    char buf[40];
    int n = (int) strlen(init), nset = (int) strlen(charset);
    if (n > maxlen) n = maxlen;
    if (n > 38) n = 38;
    memcpy(buf, init, (size_t) n); buf[n] = 0;
    scr("pad_edit");
    for (;;) {
        u16 down;
        u8 rep;
        m_begin(title);
        m_text(&s_m, "  "); m_text(&s_m, buf); m_text(&s_m, "_"); m_nl(&s_m); m_blank(&s_m);
        m_color(&s_m, 10);
        m_para(&s_m, "Up and Down change the last character. Right adds one. Left removes one.");
        m_color(&s_m, 8); m_blank(&s_m);
        m_icon(&s_m, 3); m_text(&s_m, " OK  "); m_icon(&s_m, 4); m_text(&s_m, " Back");
        m_end();
        show();
        frame();
        down = pad_down();
        rep = pad_rep();
        if (rep & (PAD_BUTTON_UP | PAD_BUTTON_DOWN)) {
            if (n == 0) { buf[n++] = charset[0]; buf[n] = 0; }
            else {
                const char* at = strchr(charset, buf[n - 1]);
                int k = at ? (int) (at - charset) : 0;
                k = (rep & PAD_BUTTON_UP) ? (k + nset - 1) % nset : (k + 1) % nset;
                buf[n - 1] = charset[k];
            }
            HuAudFXPlay(0);
        } else if (rep & PAD_BUTTON_RIGHT) { if (n < maxlen) { buf[n] = n ? buf[n - 1] : charset[0]; buf[++n] = 0; HuAudFXPlay(0); } }
        else if (rep & PAD_BUTTON_LEFT) { if (n > 0) { buf[--n] = 0; HuAudFXPlay(0); } }
        if ((down & PAD_BUTTON_A) && n > 0) { HuAudFXPlay(2); snprintf(out, (size_t) cap, "%s", buf); return 1; }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); return 0; }
    }
}

/* Text from the Vita keyboard (sceImeDialog; the host build has the scripted test keyboard of np_keyboard_host.cpp).  kind 0 name, 1 code, 2 any text.
 * Without a keyboard on this platform the pad editor takes over.  1 = text in out, 0 = cancelled. */
static int ask_text(const char* title, const char* initial, int maxchars, int kind, const char* charset, char* out, int cap)
{
    if (NpKeyboardAvailable() && NpKeyboardOpen(title, initial, maxchars, kind) == 0) {
        scr("keyboard");
        for (;;) {
            char text[96];
            int r;
            m_begin(title);
            m_para(&s_m, "Type on the keyboard that opened. Choose OK on the keyboard when you are done.");
            m_end();
            show();
            frame();
            r = NpKeyboardPoll(text, sizeof text);
            if (r == 1) { snprintf(out, (size_t) cap, "%s", text); return 1; }
            if (r == 2 || r < 0) return 0;
        }
    }
    return pad_edit(title, charset, initial, out, cap, maxchars);
}

static const char kNameChars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
static const char kRoomChars[] = "ABCDEFGHJKMNPQRSTUVWXYZ23456789";
static const char kConnChars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789#";

/* ---------------------------------------------------------------- lists ----------------------------------------------------------------------------- */
typedef struct List {
    char title[56];
    int n, sel, top;
    char label[16][48];
    char right[16][26];
    u8 dim[16];
    char note[220];
    int note_dim, fa_force;
    const char *fa, *fb, *fx, *fy;
} List;
enum { EV_NONE = 0, EV_A = 1, EV_B = 2, EV_X = 4, EV_Y = 8, EV_LEFT = 16, EV_RIGHT = 32 };

static void list_init(List* L, const char* title)
{
    memset(L, 0, sizeof *L);       /* keeps sel / top out: callers restore them */
    snprintf(L->title, sizeof L->title, "%s", title);
    L->fa = "Select"; L->fb = "Back";
}
static void list_add(List* L, const char* label, const char* right, int dim)
{
    if (L->n >= 16) return;
    snprintf(L->label[L->n], sizeof L->label[0], "%s", label);
    snprintf(L->right[L->n], sizeof L->right[0], "%s", right ? right : "");
    L->dim[L->n] = (u8) dim;
    L->n++;
}
static void list_draw(const List* L)
{
    int i, last;
    m_begin(L->title);
    last = L->top + VIS < L->n ? L->top + VIS : L->n;
    for (i = L->top; i < last; i++) {
        m_color(&s_m, i == L->sel ? 7 : (L->dim[i] ? 10 : 8));
        if (L->right[i][0]) m_text_cut(&s_m, L->label[i], COL_RIGHT); else m_text(&s_m, L->label[i]);
        if (L->right[i][0]) { m_tab_to(&s_m, COL_RIGHT); m_text(&s_m, L->right[i]); }
        m_nl(&s_m);
    }
    if (L->n > VIS) {
        m_color(&s_m, 10);
        m_text(&s_m, L->top > 0 && last < L->n ? "(more above and below)" : L->top > 0 ? "(more above)" : "(more below)");
        m_nl(&s_m);
    }
    m_color(&s_m, 8);
    m_nl(&s_m);
    if (L->note[0]) { m_color(&s_m, L->note_dim ? 10 : 6); m_para(&s_m, L->note); m_color(&s_m, 8); if (L->n <= VIS) m_nl(&s_m); }
    if (L->n > 1 && !(L->fx && L->fy)) { m_icon(&s_m, 1); m_text(&s_m, " Move  "); }   /* (five hints do not fit in one line) */
    m_footer(&s_m, (L->n || L->fa_force) ? L->fa : NULL, L->fb, L->fx, L->fy);
    m_end();
    show();
}
static int list_input(List* L)
{
    u16 down = pad_down();
    u8 rep = pad_rep();
    int ev = EV_NONE;
    if (L->n > 0) {
        if (rep & PAD_BUTTON_UP) { L->sel = (L->sel + L->n - 1) % L->n; HuAudFXPlay(0); L->note[0] = 0; }
        else if (rep & PAD_BUTTON_DOWN) { L->sel = (L->sel + 1) % L->n; HuAudFXPlay(0); L->note[0] = 0; }
    }
    if (L->sel >= L->n) L->sel = L->n - 1;
    if (L->sel < 0) L->sel = 0;
    if (L->sel < L->top) L->top = L->sel;
    if (L->sel >= L->top + VIS) L->top = L->sel - VIS + 1;
    if (L->top < 0) L->top = 0;
    if (rep & PAD_BUTTON_LEFT) ev |= EV_LEFT;
    if (rep & PAD_BUTTON_RIGHT) ev |= EV_RIGHT;
    if (down & PAD_BUTTON_A) { HuAudFXPlay(2); ev |= EV_A; }
    if (down & PAD_BUTTON_B) { HuAudFXPlay(3); ev |= EV_B; }
    if ((down & PAD_BUTTON_X) && L->fx) ev |= EV_X;
    if ((down & PAD_BUTTON_Y) && L->fy) ev |= EV_Y;
    return ev;
}

/* ---------------------------------------------------------------- waiting, errors, toasts ------------------------------------------------------------ */
static int err_screen(int kind, const char* sentence, int can_retry)
{
    char text[160];
    int retry = 0;
    scr(kind == MP5_OERR_NO_NETWORK ? "error_no_network" : kind == MP5_OERR_SERVER ? "error_server" : kind == MP5_OERR_FULL ? "error_full" :
        kind == MP5_OERR_CLOSED ? "error_closed" : kind == MP5_OERR_VERSION ? "error_version" : kind == MP5_OERR_NAME ? "error_name" : "error");
    mp5_online_err_text(kind, sentence, text, sizeof text);
    if (s_trace > 0) fprintf(stderr, "[online] error kind=%d sentence='%s'\n", kind, sentence ? sentence : "");
    for (;;) {
        u16 down;
        m_begin(mp5_online_err_title(kind));
        m_para(&s_m, text);
        m_blank(&s_m);
        if (mp5_online_err_help(kind)[0]) { m_color(&s_m, 10); m_para(&s_m, mp5_online_err_help(kind)); m_color(&s_m, 8); }
        m_blank(&s_m);
        if (can_retry) { m_icon(&s_m, 3); m_text(&s_m, " Try Again  "); }
        m_icon(&s_m, 4); m_text(&s_m, " Back");
        m_end();
        show();
        frame();
        down = pad_down();
        if (can_retry && (down & PAD_BUTTON_A)) { HuAudFXPlay(2); retry = 1; break; }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); break; }
    }
    s_lastn = -1;
    return retry;
}

/* the error of the last service operation as a screen */
static int op_error_screen(int can_retry)
{
    const char* e = mp5svc_error();
    return err_screen(mp5svc_update_required() ? MP5_OERR_VERSION : mp5_online_err_kind(e), e, can_retry);
}

/* Waits for the last service operation.  1 = done, 0 = error (mp5svc_error()), -1 = the player cancelled with B (cancel_ok) */
static int op_wait(const char* name, const char* title, const char* text, int cancel_ok)
{
    int t = 0;
    scr(name);
    for (;;) {
        Mp5SvcState st = mp5svc_op();
        char dots[8];
        int d = (t / 20) % 4;
        if (st == MP5SVC_READY) return 1;
        if (st == MP5SVC_ERROR || st == MP5SVC_IDLE) return st == MP5SVC_IDLE ? 1 : 0;
        dots[0] = 0;
        memset(dots, '.', (size_t) d); dots[d] = 0;
        m_begin(title);
        m_text(&s_m, text); m_text(&s_m, dots); m_nl(&s_m);
        m_blank(&s_m);
        if (cancel_ok) { m_icon(&s_m, 4); m_text(&s_m, " Cancel"); }
        m_end();
        show();
        frame();
        t++;
        if (cancel_ok && (pad_down() & PAD_BUTTON_B)) { HuAudFXPlay(3); return -1; }
    }
}

static int link_lobby(int hosted);

/* Joins the room whose code is given (invite toast, friend's room, public list): 1 = a party was launched. */
static int join_room_code(const char* code)
{
    int r;
    mp5svc_room_join(code);
    r = op_wait("joining", "Joining", "Joining the room", 1);
    if (r < 0) { mp5svc_room_leave(); return 0; }
    if (!r) { op_error_screen(0); return 0; }
    return link_lobby(0);
}

/* an invite or a call that arrived: ask, then join.  1 = a party was launched. */
static int toast_check(void)
{
    char text[64], room[16];
    if (!mp5svc_toast_take(text, (int) sizeof text, room)) return 0;
    if (!room[0]) { modal("Online", text, "OK", NULL); return 0; }
    {
        char body[120];
        snprintf(body, sizeof body, "%s. Join the room?", text);
        scr("invite");
        if (modal(strstr(text, "calling") ? "Incoming Call" : "Invitation", body, "Join", "Not Now")) return join_room_code(room);
    }
    return 0;
}

/* ---------------------------------------------------------------- privacy, account ---------------------------------------------------------------- */
static int privacy_page(int first_use)
{
    scr("privacy");
    for (;;) {
        u16 down;
        m_begin(first_use ? "Before You Play Online" : "Privacy");
        m_para(&s_m, "Online games share your console's internet address with the other players.");
        m_color(&s_m, 10);
        m_para(&s_m, "Turn on Relay Only in Online Settings to hide it.");
        m_color(&s_m, 8);
        m_nl(&s_m);
        m_para(&s_m, "mp5.psvita.dev keeps your online name, friends and game counts until you choose Delete Online Account.");
        m_nl(&s_m);
        m_para(&s_m, "Same Wi-Fi and Nearby never contact the server.");
        m_nl(&s_m);
        m_icon(&s_m, 3); m_text(&s_m, first_use ? " Continue  " : " OK  ");
        m_icon(&s_m, 4); m_text(&s_m, " Back");
        m_end();
        show();
        frame();
        down = pad_down();
        if (down & PAD_BUTTON_A) { HuAudFXPlay(2); s_lastn = -1; return 1; }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); s_lastn = -1; return 0; }
    }
}

/* Every name exists once on the service.  "Player", what a console without a name of its own suggests, would be free for the first player only:
 * the start of the name and four digits, which fits in the 10 characters. */
static void number_name(char* name, int cap)
{
    char t[32];
    u32 r = OSGetTick();
    r = (r ^ (r >> 13)) * 2654435761u;
    snprintf(t, sizeof t, "%.6s%04u", name, (unsigned) ((r >> 8) % 10000u));
    if (mp5_online_name_ok(t) && !mp5svc_name_filtered(t)) snprintf(name, (size_t) cap, "%s", t);
}

static const char* default_name(char* buf, int cap)
{
    char t[40];
    const char* n = mp5net_settings_name ? mp5net_settings_name(t, sizeof t, "Player") : "Player";
    snprintf(buf, (size_t) cap, "%.10s", n && *n ? n : "Player");
    if (!mp5_online_name_ok(buf) || mp5svc_name_filtered(buf)) snprintf(buf, (size_t) cap, "Player");
    if (!strcmp(buf, "Player")) number_name(buf, cap);
    return buf;
}

/* privacy -> name -> proof of work -> account.  1 = account exists */
static int register_flow(void)
{
    char name[32];
    List L;
    int sel = 0;
    if (!privacy_page(1)) return 0;
    default_name(name, sizeof name);
    for (;;) {
        int ev;
        scr("register");
        list_init(&L, "Your Online Name");
        L.sel = sel;
        {
            char l[56];
            snprintf(l, sizeof l, "Register as %s", name);
            list_add(&L, l, "", 0);
        }
        list_add(&L, "Change Name", "", 0);
        snprintf(L.note, sizeof L.note, "Other players see this name. It can be changed later in Online Settings.");
        L.note_dim = 1;
        list_draw(&L);
        frame();
        ev = list_input(&L);
        sel = L.sel;
        if (ev & EV_B) return 0;
        if (ev & EV_A) {
            if (L.sel == 1) {
                char t[32];
                if (ask_text("Online Name", name, 10, 0, kNameChars, t, sizeof t)) {
                    if (mp5_online_name_ok(t)) snprintf(name, sizeof name, "%s", t);
                    else err_screen(MP5_OERR_NAME, "A name needs 2 to 10 letters or digits.", 0);
                }
                s_lastn = -1;
            } else {
                int r;
                if (mp5svc_name_filtered(name)) { err_screen(MP5_OERR_NAME, "That name is not allowed. Pick another.", 0); continue; }
                mp5svc_register(name);
                r = op_wait("creating_account", "Creating Your Account", "Setting up your online account", 0);
                if (r == 1 && mp5svc_account()->registered) {
                    char body[120];
                    snprintf(body, sizeof body, "Welcome, %s! Your connect code is %s. Friends use it to find you.", mp5svc_account()->name, mp5svc_account()->code);
                    scr("welcome");
                    modal("Account Ready", body, "OK", NULL);
                    return 1;
                }
                if (strstr(mp5svc_error(), "name is taken")) number_name(name, sizeof name);   /* the next press works */
                op_error_screen(0);   /* back to the name page (a taken name, a service fault) */
                s_lastn = -1;
            }
        }
    }
}

/* ---------------------------------------------------------------- friends ------------------------------------------------------------------------ */
/* A code typed or picked: connect code.  1 = valid text taken. */
static int ask_connect_code(const char* title, char* out, int cap)
{
    char t[40];
    if (!ask_text(title, "", 20, 2, kConnChars, t, sizeof t)) return 0;
    if (!mp5_online_norm_connect_code(t, out, cap)) { err_screen(MP5_OERR_GENERIC, "That is not a connect code. A code looks like NAME#123.", 0); return 0; }
    return 1;
}

typedef struct FrRow { int kind; char code[20]; char room[8]; } FrRow;
enum { FR_ADD = 0, FR_REQUEST, FR_FRIEND, FR_RECENT };

static int friends_page(void)
{
    List L;
    FrRow rows[16];
    int sel = 0, top = 0, launched = 0, first = 1;
    scr("friends");
    mp5svc_friends_request();
    mp5svc_friends_watch(1);
    while (!launched && !s_launched) {
        const Mp5SvcFriends* F = mp5svc_friends();
        int i, ev, nrow = 0;
        scr("friends");
        list_init(&L, "Friends");
        L.sel = sel; L.top = top;
        L.fx = "Remove / Decline"; L.fy = NULL;
        list_add(&L, "Add a Friend by Code", "", 0); rows[nrow].kind = FR_ADD; rows[nrow].code[0] = 0; rows[nrow].room[0] = 0; nrow++;
        for (i = 0; i < F->request_count && nrow < 15; i++) {
            char l[40];
            snprintf(l, sizeof l, "%s", F->requests[i].name);
            list_add(&L, l, "Friend request", 0);
            rows[nrow].kind = FR_REQUEST; snprintf(rows[nrow].code, 20, "%s", F->requests[i].code); rows[nrow].room[0] = 0; nrow++;
        }
        for (i = 0; i < F->count && nrow < 15; i++) {
            const Mp5SvcFriend* f = &F->friends[i];
            list_add(&L, f->name, f->status[0] && f->presence ? f->status : mp5_online_presence_text(f->presence), f->presence == 0);
            rows[nrow].kind = FR_FRIEND; snprintf(rows[nrow].code, 20, "%s", f->code); snprintf(rows[nrow].room, 8, "%s", f->room); nrow++;
        }
        for (i = 0; i < F->recent_count && nrow < 16; i++) {
            char l[40];
            int dup = 0, k;
            for (k = 0; k < F->count; k++) if (!strcmp(F->friends[k].code, F->recent[i].code)) dup = 1;
            if (dup) continue;
            snprintf(l, sizeof l, "%s", F->recent[i].name);
            list_add(&L, l, "Played with recently", 1);
            rows[nrow].kind = FR_RECENT; snprintf(rows[nrow].code, 20, "%s", F->recent[i].code); rows[nrow].room[0] = 0; nrow++;
        }
        if (F->state == MP5SVC_LOADING && first) { snprintf(L.note, sizeof L.note, "Loading your friends..."); L.note_dim = 1; }
        else if (F->state == MP5SVC_ERROR) { snprintf(L.note, sizeof L.note, "Your friends could not be loaded. Press the Back button and try again."); }
        else if (!F->count && !F->request_count) { snprintf(L.note, sizeof L.note, "No friends yet. Add one with the code shown on their Online menu."); L.note_dim = 1; }
        if (F->state != MP5SVC_LOADING) first = 0;
        L.n = nrow;
        if (L.sel >= L.n) L.sel = L.n - 1;
        list_draw(&L);
        frame();
        if (toast_check()) { launched = 1; break; }
        if (s_launched) break;
        ev = list_input(&L);
        sel = L.sel; top = L.top;
        if (ev & EV_B) break;
        if (ev & EV_A) {
            const FrRow* r = &rows[L.sel];
            if (r->kind == FR_ADD) {
                char code[24];
                if (ask_connect_code("Friend's Connect Code", code, sizeof code)) {
                    mp5svc_friend_add(code);
                    if (op_wait("friend_add", "Friends", "Sending the request", 0) == 1) { mp5svc_friends_request(); modal("Friends", "Friend request sent.", "OK", NULL); }
                    else op_error_screen(0);
                }
                s_lastn = -1;
            } else if (r->kind == FR_REQUEST) {
                mp5svc_friend_accept(r->code);
                if (op_wait("friend_accept", "Friends", "Adding your friend", 0) == 1) mp5svc_friends_request(); else op_error_screen(0);
                s_lastn = -1;
            } else if (r->kind == FR_FRIEND) {
                if (r->room[0]) {
                    char body[100];
                    snprintf(body, sizeof body, "Join %s's room?", L.label[L.sel]);
                    if (modal("Friends", body, "Join", "Back")) { launched = join_room_code(r->room); mp5svc_friends_watch(1); }
                    s_lastn = -1;
                } else { snprintf(L.note, sizeof L.note, "%s is not in a room right now.", L.label[L.sel]); }
            } else if (r->kind == FR_RECENT) {
                char body[100];
                snprintf(body, sizeof body, "Send %s a friend request?", L.label[L.sel]);
                if (modal("Friends", body, "Send", "Back")) {
                    mp5svc_friend_add(r->code);
                    if (op_wait("friend_add", "Friends", "Sending the request", 0) == 1) { mp5svc_friends_request(); modal("Friends", "Friend request sent.", "OK", NULL); }
                    else op_error_screen(0);
                }
                s_lastn = -1;
            }
        }
        if (ev & EV_X) {
            const FrRow* r = &rows[L.sel];
            if (r->kind == FR_REQUEST) {
                mp5svc_friend_decline(r->code);
                if (op_wait("friend_decline", "Friends", "Declining the request", 0) == 1) mp5svc_friends_request(); else op_error_screen(0);
                s_lastn = -1;
            } else if (r->kind == FR_FRIEND) {
                char body[100];
                snprintf(body, sizeof body, "Remove %s from your friends?", L.label[L.sel]);
                scr("friend_remove");
                if (modal("Remove Friend", body, "Remove", "Keep")) {
                    mp5svc_friend_remove(r->code);
                    if (op_wait("friend_remove", "Friends", "Removing your friend", 0) == 1) mp5svc_friends_request(); else op_error_screen(0);
                }
                scr("friends");
                s_lastn = -1;
            }
        }
    }
    mp5svc_friends_watch(0);
    return launched || s_launched;
}

/* Invite one of my online friends into the room I am in (host, before the lobby).  Returns 0. */
static void invite_page(void)
{
    List L;
    char codes[16][20];
    int sel = 0, top = 0;
    scr("invite_friend");
    mp5svc_friends_request();
    for (;;) {
        const Mp5SvcFriends* F = mp5svc_friends();
        int i, n = 0, ev;
        scr("invite_friend");
        list_init(&L, "Invite a Friend");
        L.sel = sel; L.top = top; L.fa = "Invite";
        for (i = 0; i < F->count && n < 16; i++) {
            const Mp5SvcFriend* f = &F->friends[i];
            list_add(&L, f->name, mp5_online_presence_text(f->presence), f->presence != 1);
            snprintf(codes[n++], 20, "%s", f->code);
        }
        if (!n) { snprintf(L.note, sizeof L.note, F->state == MP5SVC_LOADING ? "Loading your friends..." : "You have no friends to invite yet."); L.note_dim = 1; }
        list_draw(&L);
        frame();
        ev = list_input(&L);
        sel = L.sel; top = L.top;
        if (ev & EV_B) break;
        if ((ev & EV_A) && n) {
            if (F->friends[L.sel].presence != 1) { snprintf(L.note, sizeof L.note, "%s is not online, so cannot be invited.", L.label[L.sel]); continue; }
            mp5svc_friend_invite(codes[L.sel]);
            if (op_wait("invite_send", "Invite", "Sending the invitation", 0) == 1) modal("Invite", "Invitation sent. They can join from their Online menu.", "OK", NULL);
            else op_error_screen(0);
            scr("invite_friend");
            s_lastn = -1;
        }
    }
    s_lastn = -1;
}

/* ---------------------------------------------------------------- rooms: link + lobby ------------------------------------------------------------------ */
static void hub_close_link(void)
{
    mp5hub_close();
    s_hub_open = 1;
    while (mp5hub_closing() || mp5hub_phase() == MP5HUB_CLOSING) frame();
    s_hub_open = 0;
}

static void hub_config(Mp5HubConfig* cfg)
{
    static char name[32];
    memset(cfg, 0, sizeof *cfg);
    snprintf(cfg->net.version, sizeof cfg->net.version, "dev");
    cfg->net.local_seats = 1;
    cfg->net.delay = mp5net_settings_delay ? mp5net_settings_delay() : 0;
    cfg->link = MP5HUB_LINK_ONLINE;
    if (s_cfg_fn) s_cfg_fn(cfg, s_cfg_ud);
    cfg->link = MP5HUB_LINK_ONLINE;
    /* Online shows the online account's name and nothing else.  The identity provider falls back to the console's own user name (fine beside each other or at
     * home, not for strangers), and a new name from Online Settings reaches the account by itself (mp5net_settings_apply). */
    snprintf(name, sizeof name, "%s", mp5svc_account()->name[0] ? mp5svc_account()->name : "Player");
    cfg->net.name = name;
    /* the service and the engine must agree on the build: rooms only take equal ones */
    if (cfg->net.fingerprint) {
        char hex[16];
        snprintf(hex, sizeof hex, "%08x", (unsigned) cfg->net.fingerprint);
        mp5svc_set_build(hex);
    } else cfg->net.fingerprint = mp5svc_build_fingerprint();
    if (mp5net_settings_apply) mp5net_settings_apply();
}

static const char* link_stage_text(const Mp5HubOnlineInfo* oi, int phase)
{
    if (phase == MP5HUB_JOINING) return "Joining the room";
    switch (oi->stage) {
        case 1: return "Asking the online service";
        case 2: return "Finding a way to the other players";
        case 3: return "Setting up a relay connection";
        case 4: return "Connected";
    }
    return "Connecting to the room";
}

/* after a room exists on the service: attach the link, wait for the paths, run the lobby, launch.  1 = a party was launched. */
static int link_lobby(int hosted)
{
    Mp5HubConfig cfg;
    int rc, t = 0, launched = 0, left = 0;
    (void) hosted;
    hub_config(&cfg);
    rc = mp5hub_open(&cfg, mp5net_game_callbacks());
    if (rc < 0) {
        const char* w = mp5hub_why();
        mp5svc_room_leave();
        err_screen(mp5_online_err_kind(w) == MP5_OERR_GENERIC ? MP5_OERR_NO_NETWORK : mp5_online_err_kind(w), w, 0);
        return 0;
    }
    s_hub_open = 1;
    scr("linking");
    for (;;) {
        Mp5HubOnlineInfo oi;
        int ph = (int) mp5hub_phase();
        char line[80], dots[8];
        int d = (t / 20) % 4;
        if (ph == MP5HUB_HOSTING || ph == MP5HUB_IN_ROOM || ph == MP5HUB_READY) break;
        if (ph == MP5HUB_FAILED || ph == MP5HUB_ENDED) {
            char w[160];
            snprintf(w, sizeof w, "%s", mp5hub_why());
            hub_close_link();
            err_screen(mp5_online_err_kind(w) == MP5_OERR_GENERIC ? MP5_OERR_NO_NETWORK : mp5_online_err_kind(w), w[0] ? w : "The connection to the other players could not be made.", 0);
            return 0;
        }
        memset(&oi, 0, sizeof oi);
        mp5hub_online_info(&oi);
        memset(dots, '.', (size_t) d); dots[d] = 0;
        m_begin("Online");
        snprintf(line, sizeof line, "%s%s", link_stage_text(&oi, ph), dots);
        m_para(&s_m, line);
        if (mp5svc_room_code()[0]) { snprintf(line, sizeof line, "Room code: %s", mp5svc_room_code()); m_color(&s_m, 10); m_para(&s_m, line); m_color(&s_m, 8); }
        if (oi.nmembers > 0) { snprintf(line, sizeof line, "Players linked: %d of %d", oi.nconnected, oi.nmembers); m_color(&s_m, 10); m_para(&s_m, line); m_color(&s_m, 8); }
        m_blank(&s_m);
        m_icon(&s_m, 4); m_text(&s_m, " Leave");
        m_end();
        show();
        frame();
        t++;
        if (pad_down() & PAD_BUTTON_B) { HuAudFXPlay(3); left = 1; break; }
    }
    if (left) { hub_close_link(); mp5svc_room_leave(); s_lastn = -1; return 0; }
    {
        Mp5LobbyOpts o;
        Mp5LobbyResult r;
        Mp5LobbyEnd e;
        memset(&o, 0, sizeof o);
        memset(&r, 0, sizeof r);
        o.online = 1;
        o.room_code = mp5svc_room_code();
        o.mode_fixed = s_kind >= 0;
        o.mode = s_kind == 1 ? MP5_LOBBY_MODE_MINIGAME : MP5_LOBBY_MODE_PARTY;
        scr("lobby");
        if (s_win != HUWIN_NONE) HuWinDispOff(s_win);      /* the lobby has its own window; ours must not show through it */
        e = mp5_lobby_run(&o, &r);
        if (s_win != HUWIN_NONE) HuWinDispOn(s_win);
        if (e == MP5_LOBBY_START) {
            if (mp5net_game_launch(r.mode == MP5_LOBBY_MODE_MINIGAME ? MP5G_KIND_MINIGAME : MP5G_KIND_PARTY) == 0) { s_launched = 1; launched = 1; }
            else { hub_close_link(); err_screen(MP5_OERR_GENERIC, "The party could not be started from here.", 0); }
        } else {
            hub_close_link();           /* LEFT, or the room ended (the lobby already told the player why) */
            mp5svc_room_leave();
        }
    }
    s_lastn = -1;
    return launched;
}

/* the host's page before the lobby: the code to share, invite a friend, leave.  1 = open the lobby */
static int host_room_page(void)
{
    List L;
    int sel = 0;
    scr("room_host");
    for (;;) {
        int ev;
        char l[56];
        scr("room_host");
        list_init(&L, "Your Room");
        L.sel = sel;
        snprintf(l, sizeof l, "Room code: %s", mp5svc_room_code());
        list_add(&L, "Open the Lobby", "", 0);
        list_add(&L, "Invite a Friend", "", 0);
        L.fb = "Leave Room";
        snprintf(L.note, sizeof L.note, "%s. Share this code: players type it under Join with Code.", l);
        L.note_dim = 0;
        list_draw(&L);
        frame();
        if (toast_check()) return -1;
        ev = list_input(&L);
        sel = L.sel;
        if (ev & EV_B) {
            if (modal("Leave Room", "Close this room?", "Leave", "Stay")) { mp5svc_room_leave(); s_lastn = -1; return 0; }
            s_lastn = -1;
        }
        if (ev & EV_A) {
            if (L.sel == 0) return 1;
            invite_page();
            scr("room_host");
        }
    }
}

/* Creates a room with these settings, then the host's page, link and lobby.  1 = launched. */
static int create_and_enter(const Mp5SvcRoomCreate* c)
{
    int r, h;
    for (;;) {
        mp5svc_room_create(c);
        r = op_wait("creating_room", "Create a Room", "Creating your room", 1);
        if (r < 0) { mp5svc_room_leave(); return 0; }
        if (r == 1) break;
        if (!op_error_screen(1)) return 0;
    }
    h = host_room_page();
    if (h < 0) return s_launched;
    if (!h) return 0;
    return link_lobby(1);
}

static int create_page(int* launched);

static int quick_join(void)
{
    int r;
    for (;;) {
        mp5svc_room_quick(s_kind);
        r = op_wait("quick_wait", "Quick Join", "Looking for a room", 1);
        if (r < 0) { mp5svc_room_leave(); return 0; }
        if (r == 1) return link_lobby(0);
        if (mp5svc_error_is_no_room()) {
            /* no open room: offer to create one */
            List L;
            scr("no_room");
            for (;;) {
                int ev;
                list_init(&L, "No Open Room");
                L.fa = "Create a Room"; L.fb = "Back"; L.fa_force = 1;
                snprintf(L.note, sizeof L.note, "There is no open room right now. Do you want to create one? Other players can then find it with Quick Join.");
                list_draw(&L);
                frame();
                ev = list_input(&L);
                if (ev & EV_B) { s_lastn = -1; return 0; }
                if (ev & EV_A) {
                    Mp5SvcRoomCreate c;
                    memset(&c, 0, sizeof c);
                    c.visibility = MP5SVC_VIS_PUBLIC; c.mode = s_kind == 1 ? MP5SVC_MODE_MINIGAME : MP5SVC_MODE_PARTY; c.max_players = 4;
                    s_lastn = -1;
                    return create_and_enter(&c);
                }
            }
        }
        if (!op_error_screen(1)) return 0;
    }
}

/* ---------------------------------------------------------------- public rooms ------------------------------------------------------------------------- */
static int rooms_page(void)
{
    List L;
    char codes[MP5SVC_MAX_ROOMS][8];
    int sel = 0, top = 0, launched = 0, requested = 0, t = 0;
    scr("rooms");
    mp5svc_friends_request();
    mp5svc_friends_watch(1);
    while (!launched && !s_launched) {
        const Mp5SvcRooms* R;
        int i, ev;
        scr("rooms");
        if (!requested) { mp5svc_rooms_request(s_kind, 1); requested = 1; }
        R = mp5svc_rooms();
        list_init(&L, "Public Rooms");
        L.sel = sel; L.top = top; L.fx = "Refresh"; L.fy = "Create";
        for (i = 0; i < R->count && i < MP5SVC_MAX_ROOMS; i++) {
            const Mp5SvcRoomRow* w = &R->rows[i];
            char l[40], r[28];
            snprintf(l, sizeof l, "%s", w->name[0] ? w->name : w->host);
            if (!w->compatible) snprintf(r, sizeof r, "Other version");
            else if (w->full) snprintf(r, sizeof r, "Full");
            else if (!w->joinable) snprintf(r, sizeof r, "Playing");
            else snprintf(r, sizeof r, "%d/%d  %s", w->players, w->max_players, w->mode == MP5SVC_MODE_MINIGAME ? "Mini-Games" : "Party");
            list_add(&L, l, r, !w->joinable || !w->compatible);
            snprintf(codes[i], 8, "%s", w->code);
        }
        if (R->state == MP5SVC_LOADING) { snprintf(L.note, sizeof L.note, "Looking for rooms%s", t / 20 % 3 == 0 ? "." : t / 20 % 3 == 1 ? ".." : "..."); L.note_dim = 1; }
        else if (R->state == MP5SVC_ERROR) {
            char txt[160];
            int k = mp5_online_err_kind(mp5svc_error());
            mp5_online_err_text(k, mp5svc_error(), txt, sizeof txt);
            snprintf(L.note, sizeof L.note, "%s Choose Refresh to try again.", txt);
        } else if (!R->count) { snprintf(L.note, sizeof L.note, "No public rooms right now. Choose Create to open one."); L.note_dim = 1; }
        list_draw(&L);
        frame();
        t++;
        if (toast_check()) { launched = 1; break; }
        if (s_launched) break;
        ev = list_input(&L);
        sel = L.sel; top = L.top;
        if (ev & EV_B) break;
        if (ev & EV_X) { mp5svc_rooms_request(s_kind, 1); L.note[0] = 0; }
        if (ev & EV_Y) { int l2 = 0; mp5svc_friends_watch(0); create_page(&l2); launched = l2; scr("rooms"); mp5svc_friends_watch(1); requested = 0; s_lastn = -1; }
        if ((ev & EV_A) && R->count > 0 && L.sel < R->count) {
            const Mp5SvcRoomRow* w = &R->rows[L.sel];
            if (!w->compatible) { err_screen(MP5_OERR_VERSION, "That room runs a different version of the game.", 0); scr("rooms"); s_lastn = -1; }
            else if (w->full) { err_screen(MP5_OERR_FULL, "That room is full.", 0); scr("rooms"); s_lastn = -1; requested = 0; }
            else if (!w->joinable) { err_screen(MP5_OERR_CLOSED, "That party has already started.", 0); scr("rooms"); s_lastn = -1; requested = 0; }
            else {
                mp5svc_friends_watch(0);
                launched = join_room_code(codes[L.sel]);
                if (!launched) { scr("rooms"); mp5svc_friends_watch(1); requested = 0; s_lastn = -1; }
            }
        }
    }
    mp5svc_friends_watch(0);
    return launched || s_launched;
}

/* ---------------------------------------------------------------- create a room / join by code ----------------------------------------------------------- */
static int create_page(int* launched)
{
    List L;
    Mp5SvcRoomCreate c;
    char rname[28] = "";
    int vis = MP5SVC_VIS_CODE, mode = s_kind == 1 ? MP5SVC_MODE_MINIGAME : MP5SVC_MODE_PARTY, players = 4, sel = 0;
    static const char* const kVis[3] = { "Code only", "Friends", "Public" };
    scr("create");
    for (;;) {
        int ev;
        char l[40];
        list_init(&L, "Create a Room");
        L.sel = sel; L.fa = "Select";
        L.fx = NULL; L.fy = NULL;
        list_add(&L, "Room Name", rname[0] ? rname : "Automatic", 0);
        list_add(&L, "Who Can Join", kVis[vis], 0);
        list_add(&L, s_kind >= 0 ? "Mode" : "Starting Mode", mode == MP5SVC_MODE_PARTY ? "Party Mode" : "Mini-Game Mode", s_kind >= 0);
        snprintf(l, sizeof l, "%d players", players);
        list_add(&L, "Players", l, 0);
        list_add(&L, "Create Room", "", 0);
        snprintf(L.note, sizeof L.note, "%s", vis == MP5SVC_VIS_PUBLIC ? "Anyone can find a public room in the list and with Quick Join." :
                 vis == MP5SVC_VIS_FRIENDS ? "Your friends can see this room. Others need the code." : "Only players with the room code can join.");
        L.note_dim = 1;
        list_draw(&L);
        frame();
        ev = list_input(&L);
        sel = L.sel;
        if (ev & EV_B) { s_lastn = -1; return 0; }
        if (ev & (EV_LEFT | EV_RIGHT)) {
            int dir = (ev & EV_RIGHT) ? 1 : -1;
            if (L.sel == 1) vis = (vis + 3 + dir) % 3;
            else if (L.sel == 2) { if (s_kind < 0) mode = !mode; }
            else if (L.sel == 3) { players += dir; if (players < 2) players = 4; if (players > 4) players = 2; }
            HuAudFXPlay(0);
        }
        if (ev & EV_A) {
            if (L.sel == 0) {
                char t[40];
                if (ask_text("Room Name", rname, 20, 2, kNameChars, t, sizeof t)) snprintf(rname, sizeof rname, "%.20s", t);
                s_lastn = -1;
            } else if (L.sel == 1) vis = (vis + 1) % 3;
            else if (L.sel == 2) { if (s_kind < 0) mode = !mode; }
            else if (L.sel == 3) { players = players >= 4 ? 2 : players + 1; }
            else {
                memset(&c, 0, sizeof c);
                snprintf(c.name, sizeof c.name, "%s", rname);
                c.visibility = vis; c.mode = mode; c.max_players = players;
                s_lastn = -1;
                *launched = create_and_enter(&c);
                return 1;
            }
        }
    }
}

static int join_code_page(void)
{
    char t[40], code[8];
    int r;
    scr("join_code");
    if (!ask_text("Room Code", "", 6, 1, kRoomChars, t, sizeof t)) { s_lastn = -1; return 0; }
    if (!mp5_online_norm_room_code(t, code)) { err_screen(MP5_OERR_CLOSED, "No room has that code.", 0); s_lastn = -1; return 0; }
    r = join_room_code(code);
    s_lastn = -1;
    return r;
}

static int call_page(void)
{
    char code[24];
    int r;
    static char last[24];
    scr("call");
    if (!ask_connect_code("Call a Player", code, sizeof code)) { s_lastn = -1; return 0; }
    snprintf(last, sizeof last, "%s", code);
    if (!mp5svc_call(code)) { op_error_screen(0); s_lastn = -1; return 0; }
    r = op_wait("calling", "Calling", "Calling", 1);
    if (r < 0) { mp5svc_room_leave(); s_lastn = -1; return 0; }
    if (!r) { op_error_screen(0); s_lastn = -1; return 0; }
    return link_lobby(1);
}

/* ---------------------------------------------------------------- problem report ------------------------------------------------------------------------ */
static void report_page(void)
{
    List L;
    static const char* const kWhat[4] = { "I could not join a room", "The connection dropped in a party", "The game froze or got out of sync", "Something else" };
    int sel = 0;
    scr("report");
    for (;;) {
        int ev, i;
        list_init(&L, "Report a Problem");
        L.sel = sel;
        for (i = 0; i < 4; i++) list_add(&L, i == 3 ? "Something else (type a note)" : kWhat[i], "", 0);
        snprintf(L.note, sizeof L.note, "Pick what happened. The report holds no names and no addresses. It is only sent when you choose Send.");
        L.note_dim = 1;
        L.fa = "Send";
        list_draw(&L);
        frame();
        ev = list_input(&L);
        sel = L.sel;
        if (ev & EV_B) break;
        if (ev & EV_A) {
            char note[420], conn[80];
            int rc, t = 0, st;
            snprintf(note, sizeof note, "%s", kWhat[L.sel]);
            if (L.sel == 3) {
                char t2[120];
                if (!ask_text("Describe the problem", "", 100, 2, kNameChars, t2, sizeof t2)) { s_lastn = -1; continue; }
                snprintf(note, sizeof note, "%s", t2);
            }
            snprintf(conn, sizeof conn, "path=%d", mp5hub_path_kind());
            rc = mp5svc_report_problem(note, "", "", conn);
            if (rc < 0) { err_screen(MP5_OERR_GENERIC, "A report could not be sent right now. Try again in a moment.", 0); scr("report"); s_lastn = -1; continue; }
            scr("report_sending");
            for (;;) {
                char dots[8];
                int d = (t++ / 20) % 4;
                st = mp5svc_report_state();
                if (st == 2 || st == -1 || st == 0) break;
                memset(dots, '.', (size_t) d); dots[d] = 0;
                m_begin("Report a Problem");
                m_text(&s_m, "Sending the report"); m_text(&s_m, dots); m_nl(&s_m);
                m_end();
                show();
                frame();
            }
            if (st == 2) { modal("Report a Problem", "Thank you. Your report was sent.", "OK", NULL); scr("report"); s_lastn = -1; break; }
            err_screen(mp5_online_err_kind(mp5svc_report_error()), mp5svc_report_error(), 0);
            scr("report");
            s_lastn = -1;
        }
    }
    s_lastn = -1;
}

/* ---------------------------------------------------------------- start: service status, account, main menu --------------------------------------------- */
static int s_configured;

/* 1 = the service answered and is usable */
static int service_check(void)
{
    for (;;) {
        const Mp5SvcStatus* S;
        int t = 0;
        mp5svc_status_request();
        scr("contacting");
        for (;;) {
            char dots[8];
            int d = (t / 20) % 4;
            S = mp5svc_status();
            if (S->state == MP5SVC_READY || S->state == MP5SVC_ERROR) break;
            memset(dots, '.', (size_t) d); dots[d] = 0;
            m_begin("Online");
            m_text(&s_m, "Contacting the online service"); m_text(&s_m, dots); m_nl(&s_m);
            m_blank(&s_m);
            m_icon(&s_m, 4); m_text(&s_m, " Back");
            m_end();
            show();
            frame();
            t++;
            if (pad_down() & PAD_BUTTON_B) { HuAudFXPlay(3); return 0; }
        }
        if (S->state == MP5SVC_ERROR) {
            /* a status request that fails: no answer = no connection; an answer that is not a status (a fault, a gateway page) = the service is down */
            int k = mp5svc_update_required() ? MP5_OERR_VERSION : mp5_online_err_kind(mp5svc_error());
            if (k == MP5_OERR_GENERIC) k = MP5_OERR_SERVER;
            if (!err_screen(k, mp5svc_error(), 1)) return 0;
            continue;
        }
        if (mp5svc_update_required()) { err_screen(MP5_OERR_VERSION, mp5svc_error(), 0); return 0; }
        if (!S->online || S->maintenance) {
            if (!err_screen(MP5_OERR_SERVER, S->message[0] ? S->message : "The online service is not available right now.", 1)) return 0;
            continue;
        }
        return 1;
    }
}

static int main_menu(void)
{
    List L;
    int sel = 0, top = 0, launched = 0, soon = 0;
    enum { M_QUICK, M_ROOMS, M_CREATE, M_CODE, M_CALL, M_FRIENDS, M_REPORT, M_PRIVACY };
    scr("main");
    mp5svc_friends_request();
    mp5svc_friends_watch(1);
    while (!launched && !s_launched) {
        const Mp5SvcStatus* S = mp5svc_status();
        const Mp5SvcAccount* A = mp5svc_account();
        int ev;
        char t[80];
        if (!A->registered) {   /* the service has just answered that it does not know this console's account (removed there): nothing in this menu works without one */
            mp5svc_friends_watch(0);
            modal("Online", "This online account no longer exists. You can make a new one now.", "OK", NULL);
            if (S->kill_register) { err_screen(MP5_OERR_SERVER, "New online accounts are paused right now. Please try again later.", 0); break; }
            if (!register_flow()) break;
            scr("main");
            s_lastn = -1; sel = 0; top = 0; soon = 0;
            mp5svc_friends_request();
            mp5svc_friends_watch(1);
            continue;
        }
        list_init(&L, "Online");
        L.sel = sel; L.top = top;
        L.fy = "Privacy";
        list_add(&L, "Quick Join", "", S->kill_quick);
        list_add(&L, "Public Rooms", "", S->kill_rooms);
        list_add(&L, "Create a Room", "", S->kill_rooms);
        list_add(&L, "Join with Code", "", S->kill_rooms);
        list_add(&L, "Call a Player", "", S->kill_friends);
        list_add(&L, "Friends", "", S->kill_friends);
        list_add(&L, "Report a Problem", "", S->kill_report);
        list_add(&L, "Privacy", "", 0);
        snprintf(t, sizeof t, "Your connect code: %s", A->code);
        if (soon) snprintf(L.note, sizeof L.note, "That is switched off for now. Please try again later.");
        else snprintf(L.note, sizeof L.note, "%s", t);
        L.note_dim = !soon;
        list_draw(&L);
        frame();
        if (toast_check()) { launched = 1; break; }
        if (s_launched) break;
        ev = list_input(&L);
        sel = L.sel; top = L.top;
        if (ev & EV_B) break;
        if (ev & (EV_X | EV_Y)) { privacy_page(0); scr("main"); s_lastn = -1; }
        if (ev & EV_A) {
            int off = 0;
            soon = 0;
            switch (L.sel) {
                case M_QUICK: off = S->kill_quick; break;
                case M_ROOMS: case M_CREATE: case M_CODE: off = S->kill_rooms; break;
                case M_CALL: case M_FRIENDS: off = S->kill_friends; break;
                case M_REPORT: off = S->kill_report; break;
            }
            if (off) { soon = 1; continue; }
            mp5svc_friends_watch(0);
            switch (L.sel) {
                case M_QUICK: launched = quick_join(); break;
                case M_ROOMS: launched = rooms_page(); break;
                case M_CREATE: { int l2 = 0; create_page(&l2); launched = l2; break; }
                case M_CODE: launched = join_code_page(); break;
                case M_CALL: launched = call_page(); break;
                case M_FRIENDS: launched = friends_page(); break;
                case M_REPORT: report_page(); break;
                case M_PRIVACY: privacy_page(0); break;
            }
            scr("main");
            s_lastn = -1;
            mp5svc_friends_request();
            mp5svc_friends_watch(1);
        }
    }
    mp5svc_friends_watch(0);
    return launched || s_launched;
}

int mp5_online_page_run(int win, int (*cfg_fn)(void* cfg, void* ud), void* cfg_ud)
{
    int ok = 1;
    s_cfg_fn = cfg_fn; s_cfg_ud = cfg_ud;
    s_launched = 0;
    s_hub_open = 0;
    s_win = (HUWINID) win;
    s_own_win = 0;
    if (s_win == HUWIN_NONE) { s_win = win_open(16.0f, 48.0f, 544, 400); s_own_win = 1; }
    if (s_win == HUWIN_NONE) return 0;
    s_lastn = -1;
    if (!s_configured) {
        /* the app version the service gates on ("1.0.0"): the engine identity's text when it is one, else the default */
        Mp5HubConfig c;
        memset(&c, 0, sizeof c);
        if (s_cfg_fn) s_cfg_fn(&c, s_cfg_ud);
        mp5svc_configure(NULL, isdigit((unsigned char) c.net.version[0]) ? c.net.version : "1.0.0", NULL, NULL);
        s_configured = 1;
    }
    if (!service_check()) ok = 0;
    if (ok && !mp5svc_account()->registered) {
        const Mp5SvcStatus* S = mp5svc_status();
        if (S->kill_register) { err_screen(MP5_OERR_SERVER, "New online accounts are paused right now. Please try again later.", 0); ok = 0; }
        else if (!register_flow()) ok = 0;
    }
    if (ok) main_menu();
    mp5svc_friends_watch(0);
    if (s_own_win) { HuWinKill(s_win); HuPrcVSleep(); s_win = HUWIN_NONE; }
    s_lastn = -1;
    return s_launched;
}

#else  /* !MP5HUB_ONLINE: a build without the service client */

static void frame(void) { s_screen_age++; HuPrcVSleep(); }

int mp5_online_page_run(int win, int (*cfg_fn)(void* cfg, void* ud), void* cfg_ud)
{
    (void) cfg_fn; (void) cfg_ud;
    s_win = (HUWINID) win;
    if (s_win == HUWIN_NONE) return 0;
    s_lastn = -1;
    scr("unavailable");
    for (;;) {
        m_begin("Online");
        m_para(&s_m, "Online play is not available in this build.");
        m_color(&s_m, 10);
        m_para(&s_m, "Same Wi-Fi and Nearby games work without it.");
        m_color(&s_m, 8);
        m_blank(&s_m);
        m_icon(&s_m, 4); m_text(&s_m, " Back");
        m_end();
        show();
        frame();
        if (pad_down() & PAD_BUTTON_B) { HuAudFXPlay(3); break; }
    }
    s_lastn = -1;
    return 0;
}

#endif /* MP5HUB_ONLINE */
#endif /* MP5_ONLINE_NO_UI */

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Multiplayer pages (M1-3, entry + Online Settings M1-4): reached from the mode select's own "how do you want to play" choice window (mp5_hub_way_*, mp5_hub_play).  Window and message helpers follow port/vita/src/ui/settings_page.c (same game window, same control codes). */
#include "hub_page.h"
#include "mp5_msgfix.h"
#include "../mp5net_hub.h"
#include "../mp5net_game.h"
#include "lobby_page.h"
#include "mp5_settings.h"
#include "../mp5net_settings.h"
#include "port/test_env.h"
#include <stdlib.h>

#include "dolphin.h"
#include "game/window.h"
#include "game/process.h"
#include "game/pad.h"
#include "game/audio.h"
#include <string.h>
#include <stdint.h>
#include <stdio.h>

extern u8 charWETbl[];

#define BUF_MAX 1400
#define TEXT_W 500                   /* usable text width inside the 544 px window */
#define LINE_COL_STATE 352           /* the value column, a multiple of the window's 24 px tab */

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

/* Word-wrapped paragraph: breaks at spaces so no line is wider than TEXT_W. */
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
        else if (m->x > 0) { m_text(m, " "); }
        m_text(m, word);
    }
    m_nl(m);
}

enum { ROW_ONLINE, ROW_WIFI, ROW_NEARBY, ROW_SETTINGS, ROW_COUNT };
static const char* const k_row_name[ROW_COUNT] = { "Online", "Same Wi-Fi", "Nearby", "Online Settings" };
static const char* const k_row_help[ROW_COUNT] = {
    "Play with friends and other players over the internet.",
    "Play with people who are on the same Wi-Fi network as you.",
    "Play with a Vita close by, without a Wi-Fi network.",
    "Your name, connection and input delay for online play."
};

static int s_sel;
static int s_privacy_seen;           /* first-use page shown once per run (only used when the online pages are not linked) */

static void build_hub(Msg* m)
{
    int i;
    m->n = 0; m->x = 0;
    m_color(m, 6);
    m_text(m, "Multiplayer");
    m_color(m, 8);
    m_blank(m);
    for (i = 0; i < ROW_COUNT; i++) {
        m_color(m, i == s_sel ? 7 : 8);
        m_text(m, i == ROW_NEARBY ? mp5hub_nearby_label() : k_row_name[i]);
        m_color(m, 8);
        m_nl(m);
    }
    m_blank(m);
    m_color(m, 8);
    m_para(m, k_row_help[s_sel]);
    if (s_sel == ROW_NEARBY) { m_color(m, 10); m_para(m, mp5hub_nearby_note()); m_color(m, 8); }
    m_nl(m);
    m_color(m, 8);
    m_blank(m);
    m_icon(m, 1); m_text(m, " Move  ");
    m_icon(m, 3); m_text(m, " Select  ");
    m_icon(m, 4); m_text(m, " Back");
    m_byte(m, 0);
}

static void build_privacy(Msg* m, int first_use)
{
    m->n = 0; m->x = 0;
    m_color(m, 6);
    m_text(m, first_use ? "Before You Play Online" : "Privacy");
    m_color(m, 8);
    m_blank(m);
    m_para(m, "Online games share your console's internet address with the other players.");
    m_color(m, 10);
    m_para(m, "Turn on Relay Only in Online Settings to hide it.");
    m_color(m, 8);
    m_nl(m);
    m_para(m, "mp5.psvita.dev keeps your online name, friends and game counts. Delete Online Account removes them.");
    m_nl(m);
    m_para(m, "Same Wi-Fi and Nearby never contact the server.");
    m_nl(m);
    m_icon(m, 3); m_text(m, first_use ? " Continue  " : " OK  ");
    m_icon(m, 4); m_text(m, " Back");
    m_byte(m, 0);
}

static u16 pad_down(void) { return HuPadBtnDown[0] | HuPadBtnDown[1] | HuPadBtnDown[2] | HuPadBtnDown[3]; }
/* D-pad / stick direction with its own key repeat: one step per press, then a step every 5 frames after half a second.  (HuPadBtnRep stays set for
 * every frame of a held press on the host, which made one tap move the cursor several rows.) */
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

/* A window set up like MdMessWinOpen does it (mdselDll/object.c): position, background, draw order, then shown. */
static HUWINID win_open(float x, float y, s16 w, s16 h)
{
    HUWINID win = HuWinCreate(x, y, w, h, 0);
    if (win == HUWIN_NONE) return win;
    HuWinPosSet(win, x, y);
    HuWinDrawNoSet(win, 0);
    HuWinPriSet(win, 0);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 1.0f);   /* opaque: the mode select behind must not show through */
    HuWinDispOn(win);
    return win;
}

/* The privacy page; returns 1 on Continue / OK, 0 on Back. */
static int privacy_run(HUWINID win, Msg* m, int first_use)
{
    int redraw = 1;
    for (;;) {
        u16 down = pad_down();
        if (redraw) {
            build_privacy(m, first_use);
            HuWinHomeClear(win);
            HuWinMesSet(win, (u32) (uintptr_t) m->b);
            redraw = 0;
        }
        HuPrcVSleep();
        down = pad_down();
        if (down & PAD_BUTTON_A) { HuAudFXPlay(2); s_privacy_seen = 1; return 1; }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); return 0; }
    }
}

/* ---- Same Wi-Fi / Nearby: link, room list, Host, Join by IP, then the lobby (M2-2) ------------------------------------------------------ */

/* The platform / wiring task fills the engine identity (build fingerprint, version, disc id); the default is the dev identity (fingerprint 0). */
static int (*s_cfg_fn)(Mp5HubConfig* cfg, void* ud);
static void* s_cfg_ud;
void mp5_hub_set_config_provider(int (*fn)(void* cfg, void* ud), void* ud) { s_cfg_fn = (int (*)(Mp5HubConfig*, void*)) fn; s_cfg_ud = ud; }

/* Online Settings reader (port/net/mp5net_settings.c, not in a build target yet): weak so this page links without it */
extern const char* mp5net_settings_name(char* buf, int cap, const char* fallback) __attribute__((weak));
extern int mp5net_settings_delay(void) __attribute__((weak));

static int s_launched;          /* the lobby started a party: leave every page at once */
static int s_kind = -1;         /* Party Mode (0) / Mini-Game Mode (1) the player chose on the mode select; -1 = the lobby asks */

static int hub_open_link(int link, char* why, int cap)
{
    static char name[32];
    Mp5HubConfig cfg;
    int rc;
    memset(&cfg, 0, sizeof cfg);
    snprintf(cfg.net.version, sizeof cfg.net.version, "dev");
    cfg.net.name = mp5net_settings_name ? mp5net_settings_name(name, sizeof name, "Player") : "Player";
    cfg.net.local_seats = 1;
    cfg.net.delay = mp5net_settings_delay ? mp5net_settings_delay() : 0;
    cfg.link = link;
    if (s_cfg_fn) s_cfg_fn(&cfg, s_cfg_ud);
    rc = mp5hub_open(&cfg, mp5net_game_callbacks());
    if (rc < 0) snprintf(why, (size_t) cap, "%s", mp5hub_why()[0] ? mp5hub_why() : "The connection could not be started.");
    return rc;
}

static void hub_close_link(void)
{
    mp5hub_close();
    while (mp5hub_closing() || mp5hub_phase() == MP5HUB_CLOSING) { mp5hub_poll(); HuPrcVSleep(); }
}

/* Character editor for an IP address or a passcode: Up/Down change the last character, Right adds one, Left removes one, A OK, B cancel.
 * (The Vita keyboard comes with the Online name work; this works with the pad alone.)  Returns 1 on OK. */
static int text_edit(HUWINID win, Msg* m, const char* title, const char* charset, const char* init, char* out, int cap, int maxlen)
{
    char buf[40];
    int n = (int) strlen(init), nset = (int) strlen(charset), redraw = 1;
    if (n > maxlen) n = maxlen;
    memcpy(buf, init, (size_t) n); buf[n] = 0;
    for (;;) {
        u16 down;
        u8 rep;
        if (redraw) {
            m->n = 0; m->x = 0;
            m_color(m, 6); m_text(m, title); m_color(m, 8); m_blank(m);
            m_text(m, "  "); m_text(m, buf); m_text(m, "_"); m_nl(m); m_blank(m);
            m_color(m, 10);
            m_para(m, "Up and Down change the last character. Right adds one. Left removes one.");
            m_color(m, 8); m_blank(m);
            m_icon(m, 3); m_text(m, " OK  "); m_icon(m, 4); m_text(m, " Back");
            m_byte(m, 0);
            HuWinHomeClear(win);
            HuWinMesSet(win, (u32) (uintptr_t) m->b);
            redraw = 0;
        }
        HuPrcVSleep();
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
            redraw = 1;
        } else if (rep & PAD_BUTTON_RIGHT) { if (n < maxlen) { buf[n] = n ? buf[n - 1] : charset[0]; buf[++n] = 0; HuAudFXPlay(0); redraw = 1; } }
        else if (rep & PAD_BUTTON_LEFT) { if (n > 0) { buf[--n] = 0; HuAudFXPlay(0); redraw = 1; } }
        if ((down & PAD_BUTTON_A) && n > 0) { HuAudFXPlay(2); snprintf(out, (size_t) cap, "%s", buf); return 1; }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); return 0; }
    }
}

/* Runs the lobby after Host or Join; returns after the party was launched, or back at the room list (why = sentence to show, may be ""). */
static void hub_lobby(char* why, int cap)
{
    Mp5LobbyOpts o;
    Mp5LobbyResult r;
    Mp5LobbyEnd e;
    memset(&o, 0, sizeof o);
    memset(&r, 0, sizeof r);
    o.mode_fixed = s_kind >= 0;
    o.mode = s_kind >= 0 ? s_kind : 0;
    e = mp5_lobby_run(&o, &r);
    why[0] = 0;
    if (e == MP5_LOBBY_START) {
        if (mp5net_game_launch(r.mode == MP5_LOBBY_MODE_MINIGAME ? MP5G_KIND_MINIGAME : MP5G_KIND_PARTY) == 0) s_launched = 1;
        else snprintf(why, (size_t) cap, "The party could not be started from here.");
    } else if (e == MP5_LOBBY_ENDED) snprintf(why, (size_t) cap, "%s", r.why);
}

enum { FIX_HOST, FIX_HOST_SEALED, FIX_IP, FIX_COUNT };

static void link_run(HUWINID win, Msg* m, int link)
{
    static const char kIpChars[] = "0123456789.:";
    static const char kCodeChars[] = "ABCDEFGHIJKLMNPQRSTUVWXYZ23456789";
    char msg[160] = "", ip[40] = "", code[20] = "";
    int sel = 0, done = 0, join_kind = 0, join_idx = 0, lastn = -1;
    const int nearby = link == MP5HUB_LINK_ADHOC;
    const int nfix = nearby ? FIX_IP : FIX_COUNT;      /* Nearby has no IP addresses */
    if (hub_open_link(link, msg, sizeof msg) < 0) { /* shown below as the notice, then Back */
        m->n = 0; m->x = 0;
        m_color(m, 6); m_text(m, nearby ? mp5hub_nearby_label() : "Same Wi-Fi"); m_color(m, 8); m_blank(m);
        m_para(m, msg); m_blank(m);
        m_icon(m, 4); m_text(m, " Back"); m_byte(m, 0);
        HuWinHomeClear(win); HuWinMesSet(win, (u32) (uintptr_t) m->b);
        for (;;) {
            HuPrcVSleep();
            if (pad_down() & PAD_BUTTON_B) { HuAudFXPlay(3); return; }
        }
    }
    while (!done && !s_launched) {
        static u8 last[BUF_MAX];
        Mp5HubEntry ent[6];
        int ne = 0, nrow, ph, i;
        u16 down;
        u8 rep;
        mp5hub_poll();
        ph = (int) mp5hub_phase();
        if (ph == MP5HUB_BROWSE) ne = mp5hub_list(ent, 6);
        nrow = ne + nfix;
        if (sel >= nrow) sel = nrow - 1;
        if (sel < 0) sel = 0;
        m->n = 0; m->x = 0;
        m_color(m, 6); m_text(m, nearby ? mp5hub_nearby_label() : "Same Wi-Fi"); m_color(m, 8); m_blank(m);
        if (ph == MP5HUB_LINKING || ph == MP5HUB_IDLE) {
            m_para(m, nearby ? "Starting the radio..." : "Connecting to the Wi-Fi network...");
            if (nearby) { m_color(m, 10); m_para(m, mp5hub_nearby_hint()); m_color(m, 8); }
        } else if (ph == MP5HUB_FAILED || ph == MP5HUB_ENDED) {
            m_para(m, mp5hub_why()[0] ? mp5hub_why() : "The connection ended.");
            if (nearby && mp5hub_nearby_hint()[0]) { m_color(m, 10); m_para(m, mp5hub_nearby_hint()); m_color(m, 8); }
        } else {
            if (!ne) { m_color(m, 10); m_text(m, "Looking for rooms..."); m_nl(m); m_color(m, 8); }
            for (i = 0; i < ne; i++) {
                char line[40];
                m_color(m, i == sel ? 7 : 8);
                m_text(m, ent[i].name);
                m_tab_to(m, 240);
                snprintf(line, sizeof line, "%d/%d players%s", ent[i].consoles, ent[i].max_consoles, ent[i].in_session ? "  In game" : "");
                m_text(m, line);
                m_nl(m);
            }
            for (i = 0; i < nfix; i++) {
                static const char* const fixn[FIX_COUNT] = { "Host a Room", "Host with Passcode", "Join by IP" };
                m_color(m, ne + i == sel ? 7 : 8);
                m_text(m, fixn[i]);
                m_nl(m);
            }
            m_color(m, 8); m_blank(m);
            if (msg[0]) { m_color(m, 6); m_para(m, msg); m_color(m, 8); }
            if (nearby) {
                if (mp5hub_nearby_hint()[0]) { m_color(m, 10); m_para(m, mp5hub_nearby_hint()); m_color(m, 8); }
                else { m_color(m, 10); m_para(m, mp5hub_nearby_note()); m_color(m, 8); }
            } else if (mp5hub_local_ip()[0]) { char t[64]; snprintf(t, sizeof t, "Your address: %s", mp5hub_local_ip()); m_color(m, 10); m_para(m, t); m_color(m, 8); }
        }
        m_blank(m);
        if (ph == MP5HUB_BROWSE) { m_icon(m, 1); m_text(m, " Move  "); m_icon(m, 3); m_text(m, " Select  "); }
        m_icon(m, 4); m_text(m, " Back");
        m_byte(m, 0);
        if (m->n != lastn || memcmp(last, m->b, (size_t) m->n)) {
            memcpy(last, m->b, (size_t) m->n); lastn = m->n;
            HuWinHomeClear(win);
            HuWinMesSet(win, (u32) (uintptr_t) m->b);
        }
        HuPrcVSleep();
        down = pad_down();
        rep = pad_rep();
        if (ph == MP5HUB_BROWSE) {
            if ((rep & PAD_BUTTON_UP) && nrow > 0) { sel = (sel + nrow - 1) % nrow; HuAudFXPlay(0); msg[0] = 0; }
            else if ((rep & PAD_BUTTON_DOWN) && nrow > 0) { sel = (sel + 1) % nrow; HuAudFXPlay(0); msg[0] = 0; }
            if (down & PAD_BUTTON_A) {
                int fire = 0;      /* 1 = join entry, 2 = join ip, 3 = host */
                HuAudFXPlay(2);
                msg[0] = 0;
                if (sel < ne) { join_kind = 1; join_idx = sel; code[0] = 0; fire = 1; }
                else switch (sel - ne) {
                    case FIX_HOST: code[0] = 0; fire = 3; break;
                    case FIX_HOST_SEALED:
                    {
                        char fresh[8];
                        mp5hub_suggest_passcode(fresh);   /* a good code to begin with; the player may change it */
                        if (text_edit(win, m, "Passcode for your room", kCodeChars, fresh, code, sizeof code, 15)) fire = 3;
                        break;
                    }
                    case FIX_IP:
                        if (text_edit(win, m, "Address of the host", kIpChars, ip, ip, sizeof ip, 21)) { join_kind = 2; code[0] = 0; fire = 1; }
                        break;
                }
                lastn = -1;
                for (;;) {
                    int rc = -1;
                    if (!fire) break;
                    if (fire == 3) rc = mp5hub_host(code[0] ? code : NULL);
                    else if (join_kind == 1) rc = mp5hub_join_entry(join_idx, code[0] ? code : NULL);
                    else rc = mp5hub_join_ip(ip, code[0] ? code : NULL);
                    if (rc < 0) { snprintf(msg, sizeof msg, "%s", mp5hub_why()[0] ? mp5hub_why() : "That did not work."); break; }
                    hub_lobby(msg, sizeof msg);
                    if (s_launched) break;
                    /* a join that got no answer: the room may be sealed, ask for the passcode and try again */
                    if (fire == 1 && mp5hub_join_may_need_passcode() && !code[0]) {
                        if (text_edit(win, m, "This room may need a passcode", kCodeChars, "", code, sizeof code, 15)) { msg[0] = 0; continue; }
                    }
                    break;
                }
            }
        }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); done = 1; }
    }
    if (!s_launched) hub_close_link();   /* the party that starts now runs over this link; the next mp5hub_open closes it */
}

/* ---- the choice window of the mode select: how do you want to play? ------------------------------------------------------------------- */

/* Two lines in the mode select's message window (512 x 64): "On this Vita  Same Wi-Fi  Online" / "Nearby (beta)  Online Settings".  The cursor goes left of each
 * choice like in the game's own Yes / No windows (control code 13 = the choice the cursor starts on, 15 = another choice; a message ends with 0). */
static const char* const k_way_name[MP5_WAY_COUNT] = { "On this Vita", "Same Wi-Fi", "Online", NULL /* Nearby label */, "Online Settings" };
static const char* const k_way_help[MP5_WAY_COUNT] = {     /* one line in the mode select's help window (448 px) */
    "Play here, on this Vita.",
    "Play with others on the same Wi-Fi.",
    "Play with others over the internet.",
    "Play with a Vita close by.",
    "Your online name, connection and delay."
};
static const char* way_name(int w) { return w == MP5_WAY_NEARBY ? mp5hub_nearby_label() : k_way_name[w]; }

const unsigned char* mp5_hub_way_msg(int def)
{
    static Msg m;
    static const int col[MP5_WAY_COUNT] = { 0, 200, 360, 0, 200 };
    if (def < 0 || def >= MP5_WAY_COUNT) def = MP5_WAY_VITA;
    int w;
    m.n = 0; m.x = 0;
    for (w = 0; w < MP5_WAY_COUNT; w++) {
        if (w == MP5_WAY_NEARBY) m_nl(&m);
        if (w != MP5_WAY_VITA && w != MP5_WAY_NEARBY) {
            while (m.x < col[w] - 36) { m_byte(&m, 12); m.x = 24 * ((m.x + 24) / 24); }   /* the cursor sits left of the text: a tab, then room for it */
        }
        m_byte(&m, 32); m_byte(&m, 32); m_byte(&m, 32); m.x += 3 * (charWETbl[32] + 1);
        m_byte(&m, w == def ? 13 : 15);
        m_text(&m, way_name(w));
    }
    m_byte(&m, 0);
    return m.b;
}

const unsigned char* mp5_hub_way_help(int way)
{
    static Msg m;
    if (way < 0 || way >= MP5_WAY_COUNT) way = 0;
    m.n = 0; m.x = 0;
    m_text(&m, k_way_help[way]);
    m_byte(&m, 0);
    return m.b;
}

/* ---- Online Settings (M1-4): name, connection, input delay, privacy, delete account ------------------------------------------------------- */

extern int NpKeyboardAvailable(void);
extern int NpKeyboardOpen(const char* title, const char* initial, int maxChars, int kind);
extern int NpKeyboardPoll(char* out, size_t size);
extern void mp5net_settings_apply(void) __attribute__((weak));
extern const char* mp5net_settings_shown_name(void) __attribute__((weak));
extern int mp5net_settings_has_account(void) __attribute__((weak));
extern int mp5net_settings_delete_account(void) __attribute__((weak));
extern int mp5net_settings_account_busy(const char** err) __attribute__((weak));
extern int mp5_online_page_run(int win, int (*cfg_fn)(void* cfg, void* ud), void* cfg_ud) __attribute__((weak));
extern void mp5_online_page_set_kind(int kind) __attribute__((weak));

/* A name the lobby can show: 2 to 10 characters, letters, digits, space, - _ . (the online pages check the same). */
static int name_ok(const char* n)
{
    int len = (int) strlen(n), i;
    if (len < 2 || len > 10) return 0;
    for (i = 0; i < len; i++) {
        char c = n[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == ' ' || c == '-' || c == '_' || c == '.')) return 0;
    }
    return n[0] != ' ' && n[len - 1] != ' ';
}

/* The on-screen keyboard: the Vita's system keyboard (sceImeDialog through np_keyboard).  The host has none: its test stub answers with MP5_KEYBOARD_NAME (default
 * "Kira") after a short wait, and the page says so.  Returns 1 with the text in out, 0 when cancelled. */
static int keyboard_name(HUWINID win, Msg* m, const char* initial, char* out, int cap)
{
    int frames = 0, rc;
    const int real = NpKeyboardAvailable();
#ifdef TARGET_VITA
    if (!real) return 0;      /* never the test stub on a console: the keyboard is not there, the name stays as it is */
#endif
    if (real && NpKeyboardOpen("Online Name", initial, 10, 0) != 0) return 0;
    m->n = 0; m->x = 0;
    m_color(m, 6); m_text(m, "Online Name"); m_color(m, 8); m_blank(m);
    m_text(m, real ? "Type your name on the keyboard." : "Keyboard (test stub): typing your name...");
    m_nl(m); m_blank(m);
    m_color(m, 10); m_para(m, "2 to 10 letters, numbers, spaces, - _ or .  This is the name other players see.");
    m_color(m, 8);
    m_byte(m, 0);
    HuWinHomeClear(win);
    HuWinMesSet(win, (u32) (uintptr_t) m->b);
    for (;;) {
        HuPrcVSleep();
        frames++;
        if (real) {
            rc = NpKeyboardPoll(out, (size_t) cap);
            if (rc == 1) return 1;
            if (rc != 0) return 0;
        }
#if !defined(TARGET_VITA) && !defined(MELEE_VITA_RELEASE)
        else if (frames > 45) {
            const char* e = MP5_TEST_ENV("MP5_KEYBOARD_NAME");
            if (e && !strcmp(e, "-")) return 0;           /* the stub is cancelled */
            snprintf(out, (size_t) cap, "%s", e && *e ? e : "Kira");
            return 1;
        }
#endif
    }
}

enum { OS_NAME, OS_CONN, OS_DELAY, OS_PRIVACY, OS_DELETE, OS_COUNT };
static const char* const k_os_name[OS_COUNT] = { "Online Name", "Connection", "Input Delay", "Privacy", "Delete Online Account" };
static const char* const k_os_help[OS_COUNT] = {
    "The name other players see in online lobbies.",
    "Auto connects directly when it can. Relay Only hides your address.",
    "Auto picks the delay from your connection. A fixed delay is steadier but adds lag.",
    "What an online game shares, and with whom.",
    "Removes your online name, friends and game counts from the service."
};

static void os_value(int row, char* buf, int cap)
{
    switch (row) {
    case OS_NAME: snprintf(buf, (size_t) cap, "%s", mp5net_settings_shown_name ? mp5net_settings_shown_name() : mp5s_player_name()[0] ? mp5s_player_name() : "Player"); break;
    case OS_CONN: mp5s_value_text(MP5S_CONNECTION, buf, cap); break;
    case OS_DELAY: mp5s_value_text(MP5S_DELAY, buf, cap); break;
    default: buf[0] = 0;
    }
}

static void os_store(void)
{
    mp5s_save();
    if (mp5net_settings_apply) mp5net_settings_apply();
}

/* Yes / No in the game's choice window: No first and the default, B = No.  Returns 1 for Yes. */
static int confirm_yes_no(HUWINID win, Msg* m, const char* title, const char* line)
{
    s16 c;
    m->n = 0; m->x = 0;
    m_color(m, 6); m_text(m, title); m_color(m, 8); m_blank(m);
    m_para(m, line);
    m_blank(m);
    m_byte(m, 32); m_byte(m, 32); m_byte(m, 32); m_byte(m, 13); m_text(m, "No");
    m_byte(m, 32); m_byte(m, 32); m_byte(m, 32); m_byte(m, 32); m_byte(m, 15); m_text(m, "Yes");
    m_byte(m, 0);
    HuWinHomeClear(win);
    HuWinMesSet(win, (u32) (uintptr_t) m->b);
    HuPrcVSleep();
    c = HuWinChoiceGet(win, -1);
    return c == 1;
}

static void notice(HUWINID win, Msg* m, const char* title, const char* text)
{
    m->n = 0; m->x = 0;
    m_color(m, 6); m_text(m, title); m_color(m, 8); m_blank(m);
    m_para(m, text); m_blank(m);
    m_icon(m, 3); m_text(m, " OK");
    m_byte(m, 0);
    HuWinHomeClear(win);
    HuWinMesSet(win, (u32) (uintptr_t) m->b);
    for (;;) {
        HuPrcVSleep();
        if (pad_down() & (PAD_BUTTON_A | PAD_BUTTON_B)) { HuAudFXPlay(2); HuPrcVSleep(); return; }
    }
}

static void delete_account(HUWINID win, Msg* m)
{
    const char* err = "";
    int waited = 0;
    if (!mp5net_settings_has_account || !mp5net_settings_has_account()) {
        notice(win, m, "Delete Online Account", "There is no online account on this console.");
        return;
    }
    if (!confirm_yes_no(win, m, "Delete Online Account?", "This removes your online name, friends and game counts from the service. It cannot be undone.")) return;
    if (mp5net_settings_delete_account() < 0) { notice(win, m, "Delete Online Account", "There is no online account on this console."); return; }
    for (;;) {
        m->n = 0; m->x = 0;
        m_color(m, 6); m_text(m, "Delete Online Account"); m_color(m, 8); m_blank(m);
        m_text(m, "Deleting your online account..."); m_nl(m);
        m_byte(m, 0);
        HuWinHomeClear(win);
        HuWinMesSet(win, (u32) (uintptr_t) m->b);
        HuPrcVSleep();
        if (!mp5net_settings_account_busy || !mp5net_settings_account_busy(&err)) break;
        if (++waited > 60 * 30) { err = "The service did not answer in time."; break; }
    }
    HuPrcVSleep();
    if (err && err[0]) notice(win, m, "Delete Online Account", err);
    else notice(win, m, "Delete Online Account", "Your online account was deleted.");
}

static void build_os(Msg* m, int sel, const char* note)
{
    int i;
    char v[32];
    m->n = 0; m->x = 0;
    m_color(m, 6); m_text(m, "Online Settings"); m_color(m, 8); m_blank(m);
    for (i = 0; i < OS_COUNT; i++) {
        m_color(m, i == sel ? 7 : 8);
        m_text(m, k_os_name[i]);
        os_value(i, v, sizeof v);
        if (v[0]) {
            m_tab_to(m, LINE_COL_STATE);
            if (i == sel && i != OS_NAME) { m_icon(m, 14); m_text(m, " "); }
            m_text(m, v);
            if (i == sel && i != OS_NAME) { m_text(m, " "); m_icon(m, 15); }
        }
        m_color(m, 8);
        m_nl(m);
    }
    m_nl(m);                                        /* (one empty line: every line before ended itself) */
    {
        const int at = m->n;
        int k, lines = 0;
        m_para(m, k_os_help[sel]);
        for (k = at; k < m->n; k++) lines += m->b[k] == 10;
        if (lines < 2) m_nl(m);                      /* the hints stay where they are whether the help has one line or two */
    }
    if (note && note[0]) { m_color(m, 6); m_para(m, note); m_color(m, 8); }
    else m_nl(m);
    m_nl(m);
    m_icon(m, 1); m_text(m, " Move  ");
    m_icon(m, 14); m_icon(m, 15); m_text(m, " Change  ");
    m_icon(m, 3); m_text(m, sel == OS_CONN || sel == OS_DELAY ? " Next  " : " Select  ");
    m_icon(m, 4); m_text(m, " Back");
    m_byte(m, 0);
}

/* step one choice of a row (dir +1 / -1, wraps) */
static void os_step(int id, int dir)
{
    const mp5s_desc* d = mp5s_info(id);
    int v = mp5s_get(id) + dir;
    if (v < 0) v = d->nchoice - 1;
    if (v >= d->nchoice) v = 0;
    mp5s_set(id, v);
    os_store();
    HuAudFXPlay(0);
}

static void settings_run(HUWINID win, Msg* m)
{
    int sel = 0, redraw = 1;
    char note[96] = "";
    for (;;) {
        u16 down;
        u8 rep;
        if (redraw) { build_os(m, sel, note); HuWinHomeClear(win); HuWinMesSet(win, (u32) (uintptr_t) m->b); redraw = 0; }
        HuPrcVSleep();
        down = pad_down();
        rep = pad_rep();
        if (rep & PAD_BUTTON_UP) { sel = (sel + OS_COUNT - 1) % OS_COUNT; note[0] = 0; HuAudFXPlay(0); redraw = 1; }
        else if (rep & PAD_BUTTON_DOWN) { sel = (sel + 1) % OS_COUNT; note[0] = 0; HuAudFXPlay(0); redraw = 1; }
        else if ((rep & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) && (sel == OS_CONN || sel == OS_DELAY)) {
            os_step(sel == OS_CONN ? MP5S_CONNECTION : MP5S_DELAY, (rep & PAD_BUTTON_RIGHT) ? 1 : -1);
            redraw = 1;
        }
        if (down & PAD_BUTTON_A) {
            HuAudFXPlay(2);
            note[0] = 0;
            if (sel == OS_CONN) os_step(MP5S_CONNECTION, 1);
            else if (sel == OS_DELAY) os_step(MP5S_DELAY, 1);
            else if (sel == OS_NAME) {
                char t[40];
                if (keyboard_name(win, m, mp5s_player_name(), t, sizeof t)) {
                    if (!name_ok(t)) snprintf(note, sizeof note, "That name does not work. Use 2 to 10 letters, numbers, spaces, - _ or .");
                    else { mp5s_set_player_name(t); os_store(); }
                }
            } else if (sel == OS_PRIVACY) privacy_run(win, m, 0);
            else if (sel == OS_DELETE) delete_account(win, m);
            HuPrcVSleep();
            redraw = 1;
        }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); os_store(); return; }
    }
}

/* ---- the pages behind the choice window ----------------------------------------------------------------------------------------------- */

/* Online: the online pages (online_page.c, M3-4) once they are switched on; until then one plain page with a way back. */
static void online_run(HUWINID win, Msg* m)
{
    if (mp5_online_page_run) {
        if (mp5_online_page_set_kind) mp5_online_page_set_kind(s_kind);
        if (mp5_online_page_run((int) win, s_cfg_fn ? (int (*)(void*, void*)) s_cfg_fn : NULL, s_cfg_ud)) s_launched = 1;
        return;
    }
    if (!s_privacy_seen && !privacy_run(win, m, 1)) return;
    m->n = 0; m->x = 0;
    m_color(m, 6); m_text(m, "Online"); m_color(m, 8); m_blank(m);
    m_para(m, "Online play is not available in this version.");
    m_blank(m);
    m_icon(m, 4); m_text(m, " Back");
    m_byte(m, 0);
    HuWinHomeClear(win);
    HuWinMesSet(win, (u32) (uintptr_t) m->b);
    for (;;) {
        HuPrcVSleep();
        if (pad_down() & PAD_BUTTON_B) { HuAudFXPlay(3); return; }
    }
}

static void way_run(HUWINID win, Msg* m, int way)
{
    switch (way) {
    case MP5_WAY_WIFI: link_run(win, m, MP5HUB_LINK_WIFI); break;
    case MP5_WAY_NEARBY: link_run(win, m, MP5HUB_LINK_ADHOC); break;
    case MP5_WAY_ONLINE: online_run(win, m); break;
    case MP5_WAY_SETTINGS: settings_run(win, m); break;
    default: break;
    }
}

int mp5_hub_play(int way, int kind)
{
    static Msg m;
    HUWINID win;
    if (way <= MP5_WAY_VITA || way >= MP5_WAY_COUNT) return 0;
    s_launched = 0;
    s_kind = kind == 1 ? 1 : 0;
    win = win_open(16.0f, 48.0f, 544, 400);
    if (win == HUWIN_NONE) return 0;
    HuPrcVSleep();
    way_run(win, &m, way);
    HuWinKill(win);
    HuPrcVSleep();
    s_kind = -1;
    return s_launched;
}

void mp5_hub_page_run(void)
{
    static Msg m;
    static const int row_way[ROW_COUNT] = { MP5_WAY_ONLINE, MP5_WAY_WIFI, MP5_WAY_NEARBY, MP5_WAY_SETTINGS };
    HUWINID win;
    int done = 0, redraw = 1;
    s_sel = 0;
    s_launched = 0;
    s_kind = -1;
    win = win_open(16.0f, 48.0f, 544, 400);   /* WS1: tall enough to cover the mode select's message bar behind it */
    if (win == HUWIN_NONE) return;
    HuAudFXPlay(2);
    HuPrcVSleep();
    while (!done) {
        u16 down = pad_down();
        u8 rep = pad_rep();
        if (rep & PAD_BUTTON_UP) { s_sel = (s_sel + ROW_COUNT - 1) % ROW_COUNT; HuAudFXPlay(0); redraw = 1; }
        else if (rep & PAD_BUTTON_DOWN) { s_sel = (s_sel + 1) % ROW_COUNT; HuAudFXPlay(0); redraw = 1; }
        if (down & PAD_BUTTON_A) {
            HuAudFXPlay(2);
            way_run(win, &m, row_way[s_sel]);
            HuPrcVSleep();
            if (s_launched) done = 1;
            redraw = 1;
        }
        if (down & PAD_BUTTON_B) { HuAudFXPlay(3); done = 1; }
        if (redraw) {
            build_hub(&m);
            HuWinHomeClear(win);
            HuWinMesSet(win, (u32) (uintptr_t) m.b);
            redraw = 0;
        }
        HuPrcVSleep();
    }
    HuWinKill(win);
    HuPrcVSleep();
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Multiplayer lobby page (M2-2).  Window and message helpers follow port/net/ui/hub_page.c and port/vita/src/ui/settings_page.c (same game
 * window, same control codes); the layout follows Melee HD's mnonlinehub.c room screen.  See lobby_page.h and port/reports/mp_m2_2.md. */
#include "lobby_page.h"

#include <string.h>
#include <stdint.h>
#include <stdio.h>

#ifndef MP5_LOBBY_NO_UI
#include "mp5_msgfix.h"
#include "dolphin.h"
#include "game/window.h"
#include "game/process.h"
#include "game/pad.h"
#include "game/audio.h"
#endif

/* ================================================ model (no game code) ================================================ */

void mp5_lobby_short_name(const char* name, char* out, int cap)
{
    int i, n = 0;
    if (cap <= 0) return;
    for (i = 0; name && name[i] && n < 10; i++) out[n++] = name[i];
    if (name && name[i] && n + 3 < cap) { out[n++] = '.'; out[n++] = '.'; out[n++] = '.'; }
    out[n < cap ? n : cap - 1] = 0;
}

int mp5_lobby_rows(const Mp5HubPlayer* p, int np, const uint8_t ready[4], Mp5LobbyRow rows[4])
{
    int seat = 0, c, s, humans = 0;
    memset(rows, 0, sizeof(Mp5LobbyRow) * 4);
    for (s = 0; s < 4; s++) rows[s].seat = s;
    for (c = 0; c < np && seat < 4; c++) {
        int n = p[c].nseats < 1 ? 1 : p[c].nseats;
        for (s = 0; s < n && seat < 4; s++, seat++) {
            Mp5LobbyRow* r = &rows[seat];
            r->human = 1;
            r->console = c;
            r->second = s;
            r->is_host = p[c].is_host;
            r->is_local = p[c].is_local;
            r->connected = p[c].connected;
            r->rtt_ms = p[c].rtt_ms;
            r->ready = (p[c].slot >= 0 && p[c].slot < 4) ? ready[p[c].slot] != 0 : 0;
            strncpy(r->name, p[c].name, sizeof r->name - 1);
            humans++;
        }
    }
    return humans;
}

int mp5_lobby_can_start(const Mp5HubPlayer* p, int np, const uint8_t ready[4], const char** why)
{
    int c;
    const char* w = "";
    if (np < 2) { w = "Waiting for other players to join."; if (why) *why = w; return 0; }
    for (c = 0; c < np; c++) {
        if (p[c].is_host) continue;
        if (!p[c].connected) { w = "Waiting for a player whose connection is not answering."; break; }
        if (!(p[c].slot >= 0 && p[c].slot < 4 && ready[p[c].slot])) { w = "Waiting for everyone to get ready."; break; }
    }
    if (why) *why = w;
    return w[0] == 0;
}

int mp5_lobby_msg_build(uint8_t out[4], int slot, int ready, int mode)
{
    out[0] = 1;
    out[1] = (uint8_t) slot;
    out[2] = ready ? 1 : 0;
    out[3] = (uint8_t) mode;
    return 4;
}

int mp5_lobby_msg_parse(const uint8_t* d, int len, int* slot, int* ready, int* mode)
{
    if (!d || len != 4 || d[0] != 1 || d[1] > 3 || d[2] > 1 || d[3] > MP5_LOBBY_MODE_MINIGAME) return -1;
    *slot = d[1]; *ready = d[2]; *mode = d[3];
    return 0;
}

#ifndef MP5_LOBBY_NO_UI
/* ================================================ page ================================================ */

extern u8 charWETbl[];

#define BUF_MAX 1400
#define TEXT_W 500
#define BOX_TEXT_W 388          /* ... inside the 416 px boxes over the page */
static int s_textW = TEXT_W;
#define COL_NAME 48
#define COL_STATE 240
#define COL_PING 384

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

static u16 pad_down(void) { return HuPadBtnDown[0] | HuPadBtnDown[1] | HuPadBtnDown[2] | HuPadBtnDown[3]; }
static u8 pad_rep(void)
{
    int i;
    u8 r = 0;
    for (i = 0; i < 4; i++) r |= (u8) (HuPadDStkRep[i] | (HuPadBtnRep[i] & PAD_BUTTON_DIR));
    return r;
}

static const char* const k_mode_name[2] = { "Party Mode", "Mini-Game Mode" };

typedef struct Lobby {
    const Mp5LobbyOpts* opts;
    uint8_t ready[4];          /* by console slot */
    int mode;                  /* host's choice (guests: last heard) */
    int sel;                   /* cursor row (host) */
    int np;
    Mp5HubPlayer pl[4];
    int rtt_shown[4];          /* by console slot, refreshed twice a second */
    int last_np, last_ready_sent, last_mode_sent, last_count;
    int frame;
    char note[96];             /* one-line message under the rows (a refused Start, ...) */
    int note_age, note_refusal;   /* refusal notes go away once Start is possible */
} Lobby;

static void lobby_send(Lobby* L)
{
    uint8_t b[4];
    int slot = mp5net_my_slot();
    if (slot < 0) return;
    mp5_lobby_msg_build(b, slot, L->ready[slot], L->mode);
    mp5net_app_send(MP5_LOBBY_MSG, b, 4);
}

static void lobby_recv(Lobby* L)
{
    uint8_t type, d[64];
    int n, i;
    int from;
    while ((n = mp5net_app_recv_from(&type, d, sizeof d, &from)) >= 0) {
        int slot, rdy, mode;
        if (type != MP5_LOBBY_MSG || mp5_lobby_msg_parse(d, n, &slot, &rdy, &mode) != 0) continue;
        if (slot != from) continue;   /* the slot in the payload must be the console it came from: a guest cannot speak for another */
        if (slot == mp5net_my_slot()) continue;
        L->ready[slot] = (uint8_t) rdy;
        for (i = 0; i < L->np; i++)
            if (L->pl[i].slot == slot && L->pl[i].is_host) L->mode = mode;   /* only the host's message sets the mode */
    }
}

static void lobby_players(Lobby* L)
{
    int i, s, present[4] = { 0, 0, 0, 0 };
    L->np = mp5hub_players(L->pl, 4);
    for (i = 0; i < L->np; i++) {
        s = L->pl[i].slot;
        if (s < 0 || s > 3) continue;
        present[s] = 1;
        if (L->frame % 60 == 0 || L->rtt_shown[s] < -1) L->rtt_shown[s] = L->pl[i].rtt_ms < 0 ? -1 : (L->pl[i].rtt_ms + 5) / 10 * 10;   /* 10 ms steps: the page redraws only when something shows a change */
        L->pl[i].rtt_ms = L->rtt_shown[s];
    }
    for (s = 0; s < 4; s++) if (!present[s]) { L->ready[s] = 0; L->rtt_shown[s] = -2; }
}

static const char* link_badge(const Lobby* L)
{
    if (L->opts && L->opts->online) {
        int c;
        for (c = 0; c < L->np; c++) {
            Mp5netConsoleInfo ci;
            if (mp5net_console_info(L->pl[c].slot, &ci) && ci.path_kind == 3) return "Online - Relay";
        }
        return "Online";
    }
    return mp5hub_link() == MP5HUB_LINK_ADHOC ? "Nearby" : "Same Wi-Fi";
}

static void build_lobby(Msg* m, Lobby* L)
{
    Mp5LobbyRow rows[4];
    const char* why = "";
    int i, host = 0, me_ready = 0, can, c;
    for (c = 0; c < L->np; c++) if (L->pl[c].is_local) { host = L->pl[c].is_host; me_ready = L->ready[L->pl[c].slot] != 0; }
    mp5_lobby_rows(L->pl, L->np, L->ready, rows);
    can = host ? mp5_lobby_can_start(L->pl, L->np, L->ready, &why) : 0;

    m->n = 0; m->x = 0;
    m_color(m, 6);
    m_text(m, "Lobby");
    m_color(m, 10);
    m_text(m, "   ");
    m_text(m, link_badge(L));
    if (mp5hub_sealed()) {
        const char* code = mp5hub_passcode();   /* "" on a guest: only the host has it to tell the others */
        m_text(m, code[0] ? "   Passcode " : "   Private");
        m_text(m, code);
    }
    if (L->opts && L->opts->online && L->opts->room_code && L->opts->room_code[0]) {
        m_text(m, "   Room Code ");
        m_text(m, L->opts->room_code);
    }
    m_color(m, 8);
    m_blank(m);
    for (i = 0; i < 4; i++) {
        const Mp5LobbyRow* r = &rows[i];
        char nm[24], buf[40];
        int sel = host && i == L->sel;
        m_color(m, sel ? 7 : (r->human ? 8 : 10));
        snprintf(buf, sizeof buf, "%d", i + 1);
        m_text(m, buf);
        m_tab_to(m, COL_NAME);
        if (!r->human) {
            m_text(m, "Computer");
        } else {
            mp5_lobby_short_name(r->name, nm, sizeof nm);
            if (r->second) { snprintf(buf, sizeof buf, "%s (%d)", nm, r->second + 1); m_text(m, buf); }
            else m_text(m, nm);
            m_tab_to(m, COL_STATE);
            if (!r->connected) { m_text(m, "No signal"); }
            else if (r->is_host) m_text(m, "Host");
            else m_text(m, r->ready ? "Ready" : "Not ready");
            if (!r->second && !r->is_local && r->connected && r->rtt_ms >= 0) {
                m_tab_to(m, COL_PING);
                snprintf(buf, sizeof buf, "%d ms", r->rtt_ms > 999 ? 999 : r->rtt_ms);
                m_text(m, buf);
            }
        }
        m_color(m, 8);
        m_nl(m);
    }
    m_nl(m);                                          /* one empty line */
    m_color(m, 8);
    m_text(m, "Mode   ");
    if (host && !(L->opts && L->opts->mode_fixed)) { m_icon(m, 14); m_text(m, " "); }
    m_color(m, host ? 7 : 8);
    m_text(m, k_mode_name[L->mode]);
    if (host && !(L->opts && L->opts->mode_fixed)) { m_color(m, 8); m_text(m, " "); m_icon(m, 15); }
    m_color(m, 8);
    m_nl(m);
    m_nl(m);
    if (L->note[0] && !(L->note_refusal && can)) { m_color(m, 6); m_para(m, L->note); }
    else if (host) {
        if (can) { m_color(m, 8); m_para(m, "Everyone is ready."); }
        else { m_color(m, 10); m_para(m, why); }
    } else {
        m_color(m, 10);
        m_para(m, me_ready ? "Waiting for the host to start..." : "Choose Ready when you are ready to play.");
    }
    m_nl(m);
    m_color(m, 8);
    if (host) {
        if (can) { m_icon(m, 3); m_text(m, " Start  "); }
        m_icon(m, 5); m_text(m, " Kick  ");
        m_icon(m, 1); m_text(m, " Move  ");
    } else {
        m_icon(m, 3); m_text(m, me_ready ? " Not Ready  " : " Ready  ");
    }
    m_icon(m, 4); m_text(m, " Leave");
    m_byte(m, 0);
}

static void build_wait(Msg* m, const char* title, const char* body)
{
    m->n = 0; m->x = 0;
    m_color(m, 6);
    m_text(m, title);
    m_color(m, 8);
    m_blank(m);
    m_para(m, body);
    m_nl(m);
    m_icon(m, 4); m_text(m, " Cancel");
    m_byte(m, 0);
}

/* A small box over the page.  kind 0 = notice (A: OK), 1 = question (A: Yes, B: No).  Returns 1 for A, 0 for B, -1 when the room changed under it
 * (phase left HOSTING / IN_ROOM, or console `watch_slot` (>= 0) is gone).  Input is read only from the frame after it opened (rule B1). */
static int modal_box(const char* title, const char* body, int kind, int watch_slot)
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
    if (kind) { m_icon(&m, 3); m_text(&m, " Yes  "); m_icon(&m, 4); m_text(&m, " No"); }
    else { m_icon(&m, 3); m_text(&m, " OK"); }
    m_byte(&m, 0);
    HuWinHomeClear(win);
    HuWinMesSet(win, (u32) (uintptr_t) m.b);
    HuAudFXPlay(2);
    HuPrcVSleep();                                  /* the frame the box opened ends here: nothing was read in it (B1) */
    for (;;) {
        u16 down;
        mp5hub_poll();
        if (kind && (mp5hub_phase() != MP5HUB_HOSTING && mp5hub_phase() != MP5HUB_IN_ROOM)) { ret = -1; break; }
        if (kind && watch_slot >= 0) {
            Mp5HubPlayer p[4];
            int n = mp5hub_players(p, 4), i, found = 0;
            for (i = 0; i < n; i++) if (p[i].slot == watch_slot) found = 1;
            if (!found) { ret = -1; break; }
        }
        down = pad_down();
        if (down & PAD_BUTTON_A) { HuAudFXPlay(2); ret = 1; break; }
        if (kind && (down & PAD_BUTTON_B)) { HuAudFXPlay(3); ret = 0; break; }
        HuPrcVSleep();
    }
    HuWinKill(win);
    HuPrcVSleep();                                  /* the press that answered must not reach the page */
    return ret;
}

static void why_set(Mp5LobbyResult* res, const char* s)
{
    if (!res) return;
    strncpy(res->why, s ? s : "", sizeof res->why - 1);
    res->why[sizeof res->why - 1] = 0;
}

Mp5LobbyEnd mp5_lobby_run(const Mp5LobbyOpts* opts, Mp5LobbyResult* res)
{
    static Msg m, last;
    static Lobby L;
    HUWINID win;
    Mp5LobbyEnd end = MP5_LOBBY_ENDED;
    uint8_t type, junk[64];
    int redraw_force = 1, done = 0, last_sig = -1;

    if (res) { memset(res, 0, sizeof *res); res->mode = MP5_LOBBY_MODE_PARTY; }
    memset(&L, 0, sizeof L);
    L.opts = opts;
    if (opts && opts->mode_fixed) L.mode = opts->mode == MP5_LOBBY_MODE_MINIGAME ? MP5_LOBBY_MODE_MINIGAME : MP5_LOBBY_MODE_PARTY;
    for (last_sig = 0; last_sig < 4; last_sig++) L.rtt_shown[last_sig] = -2;
    last_sig = -1;
    last.n = -1;
    while (mp5net_app_recv(&type, junk, sizeof junk) >= 0) {}   /* stale messages from an earlier room */
    win = HuWinCreate(16.0f, 48.0f, 544, 400, 0);   /* place, size and layer of the other network pages */
    if (win == HUWIN_NONE) return MP5_LOBBY_ENDED;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0);                             /* above the mode banner, which hid the first line (the passcode) */
    HuWinBGTPLvlSet(win, 1.0f);
    HuWinTouchMarkOnly(win);
    HuAudFXPlay(2);
    HuPrcVSleep();

    while (!done) {
        Mp5HubPhase ph;
        u16 down;
        u8 rep;
        int c, host = 0, local_slot = -1, sig;

        mp5hub_poll();
        L.frame++;
        ph = mp5hub_phase();
        if (ph == MP5HUB_READY || ph == MP5HUB_RUNNING) { end = MP5_LOBBY_START; if (res) res->mode = L.mode; break; }
        if (ph != MP5HUB_HOSTING && ph != MP5HUB_IN_ROOM && ph != MP5HUB_JOINING) {
            /* the room ended under us: the hub keeps the plain sentence */
            const char* w = mp5hub_why();
            why_set(res, w);
            if (w && w[0]) modal_box("Room Closed", w, 0, -1);
            end = MP5_LOBBY_ENDED;
            break;
        }
        if (ph == MP5HUB_JOINING) {
            build_wait(&m, "Joining", "Asking the host to let you in...");
            if (m.n != last.n || memcmp(m.b, last.b, (size_t) m.n)) {
                HuWinHomeClear(win); HuWinMesSet(win, (u32) (uintptr_t) m.b); memcpy(&last, &m, sizeof m);
            }
            if (pad_down() & PAD_BUTTON_B) { HuAudFXPlay(3); mp5hub_leave_room(); end = MP5_LOBBY_LEFT; break; }
            HuPrcVSleep();
            continue;
        }

        lobby_recv(&L);
        lobby_players(&L);
        for (c = 0; c < L.np; c++) if (L.pl[c].is_local) { host = L.pl[c].is_host; local_slot = L.pl[c].slot; }
        if (L.sel >= 4) L.sel = 3;

        /* say who we are: on change, when the room changes, and about once a second */
        sig = L.np * 16 + (local_slot >= 0 ? L.ready[local_slot] : 0) * 4 + L.mode;
        if (sig != last_sig || L.frame % 60 == 0) { lobby_send(&L); last_sig = sig; }
        if (L.note[0] && ++L.note_age > 180) L.note[0] = 0;

        down = pad_down();
        rep = pad_rep();
        if (host) {
            if (rep & PAD_BUTTON_UP) { L.sel = (L.sel + 3) % 4; HuAudFXPlay(0); }
            else if (rep & PAD_BUTTON_DOWN) { L.sel = (L.sel + 1) % 4; HuAudFXPlay(0); }
            if ((rep & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) && !(L.opts && L.opts->mode_fixed)) { L.mode = !L.mode; HuAudFXPlay(0); }
            if (down & PAD_BUTTON_A) {
                const char* why = "";
                if (!mp5_lobby_can_start(L.pl, L.np, L.ready, &why)) {
                    HuAudFXPlay(0);
                    strncpy(L.note, why, sizeof L.note - 1); L.note_age = 0; L.note_refusal = 1;
                } else {
                    int rc;
                    lobby_send(&L);
                    rc = L.opts && L.opts->start ? L.opts->start(L.mode, L.opts->ud) : mp5hub_start(0, 0, NULL, NULL, 0);
                    if (rc != 0) {
                        HuAudFXPlay(0);
                        snprintf(L.note, sizeof L.note, "The party could not be started. Try again.");
                        L.note_age = 0; L.note_refusal = 0;
                    } else HuAudFXPlay(2);
                }
            }
            if (down & PAD_BUTTON_X) {
                Mp5LobbyRow rows[4];
                mp5_lobby_rows(L.pl, L.np, L.ready, rows);
                if (rows[L.sel].human && !rows[L.sel].is_host && !rows[L.sel].is_local) {
                    char q[96], nm[24];
                    int slot = L.pl[rows[L.sel].console].slot, r;
                    mp5_lobby_short_name(rows[L.sel].name, nm, sizeof nm);
                    snprintf(q, sizeof q, "Remove %s from the room?", nm);
                    r = modal_box("Kick", q, 1, slot);
                    if (r == 1) mp5hub_kick(slot);
                    redraw_force = 1;
                    continue;                       /* the box slept a frame after its answer; read everything fresh */
                } else HuAudFXPlay(0);
            }
            if (down & PAD_BUTTON_B) {
                int r = L.np > 1 ? modal_box("Close Room", "Leaving closes the room for everyone. Leave?", 1, -1) : 1;
                if (r == 1) { mp5hub_leave_room(); end = MP5_LOBBY_LEFT; break; }
                redraw_force = 1;
                continue;
            }
        } else {
            if ((down & PAD_BUTTON_A) && local_slot >= 0) {
                L.ready[local_slot] = !L.ready[local_slot];
                HuAudFXPlay(2);
                lobby_send(&L);
            }
            if (down & PAD_BUTTON_B) { HuAudFXPlay(3); mp5hub_leave_room(); end = MP5_LOBBY_LEFT; break; }
        }

        build_lobby(&m, &L);
        if (redraw_force || m.n != last.n || memcmp(m.b, last.b, (size_t) m.n)) {
            HuWinHomeClear(win);
            HuWinMesSet(win, (u32) (uintptr_t) m.b);
            memcpy(&last, &m, sizeof m);
            redraw_force = 0;
        }
        HuPrcVSleep();
    }
    HuWinKill(win);
    HuPrcVSleep();
    (void) done;
    return end;
}
#endif /* MP5_LOBBY_NO_UI */

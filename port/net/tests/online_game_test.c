/* SPDX-License-Identifier: GPL-3.0-or-later */
/* M3-4: host-side driver that opens the Online pages inside the real game (host build) and drives them like a player, so they can be photographed and a
 * whole online party can be played through the fake service.  NOT part of the product: it is linked only into a private test exe (online_test.sh), through
 * the linker options --wrap=mp5net_det_frame (host_main calls that once per frame) and --wrap=host_pad_state (adds the driver's button presses to pad 0).
 *
 * Env:  MP5_ONLINE_TEST=<script file>     turns it on (one script per console)
 *       MP5_ONLINE_KIND=0|1               the mode the player "chose on the mode select" (default: not chosen)
 *       MP5_ONLINE_AT (frames after the mode select was entered, default 60), MP5_NET_DELAY, MP5_NET_DROP_MS, MP5_NET_NAME (engine name)
 * Script lines (frame counters run while the page runs):
 *   wait SCREEN [timeout]     until mp5_online_page_screen() == SCREEN (prefix match) and it has been up for 3 frames (default timeout 3600 frames)
 *   relay                     the account's Relay only on (what Online Settings > Connection does)
 *   press BTN [n]             A B X Y UP DOWN LEFT RIGHT START, n times (default 1; 3 frames down, 5 up)
 *   sleep N | shot NAME | log TEXT
 *   write FILE TEXT           (re)writes FILE with one line   |  savecode FILE  the room code of the account's room  |  saveconn FILE  the account's connect code
 *   waitfile FILE [timeout]   until FILE has a line           |  expect SCREEN  fails the run now when another screen is up
 * Prints "[onlinetest] ..." lines (the test script greps them).  When the page returns 1 (a party was launched) the game continues by itself. */
#include "dolphin.h"
#include "game/process.h"
#include "game/pad.h"
#include "../ui/online_page.h"
#include "../mp5svc.h"
#include "../mp5net_hub.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern long long host_frame(void);
extern const char* host_ovl_current(void);
extern void host_gfx_shot_now(const char* name);
extern void __real_mp5net_det_frame(long long frame);
extern int __real_host_pad_state(int chan, u16* b, s8* sx, s8* sy, s8* cx, s8* cy);

#define MAXC 400
typedef struct { char op[12]; char a[200]; char b[200]; int n; } Cmd;
static Cmd s_cmd[MAXC];
static int s_ncmd, s_pc;
static int s_running, s_finished, s_failed;
static long long s_start_frame = -1, s_wait_from, s_sleep_until, s_file_wait_from;
static int s_press_left, s_press_btn, s_press_phase;   /* the injected button */
static u16 s_pad_now;
static int s_logged_pc = -1;
static int s_scr_age;          /* frames the current screen has been up (counted here: the lobby page is not ours and does not count frames) */
static char s_scr_last[40];

static u16 btn_of(const char* s)
{
    if (!strcmp(s, "A")) return 0x0100;
    if (!strcmp(s, "B")) return 0x0200;
    if (!strcmp(s, "X")) return 0x0400;
    if (!strcmp(s, "Y")) return 0x0800;
    if (!strcmp(s, "START")) return 0x1000;
    if (!strcmp(s, "LEFT")) return 0x0001;
    if (!strcmp(s, "RIGHT")) return 0x0002;
    if (!strcmp(s, "DOWN")) return 0x0004;
    if (!strcmp(s, "UP")) return 0x0008;
    return 0;
}

static void load_script(const char* path)
{
    FILE* fp = fopen(path, "r");
    char line[500];
    if (!fp) { fprintf(stderr, "[onlinetest] cannot open script %s\n", path); return; }
    while (fgets(line, sizeof line, fp) && s_ncmd < MAXC) {
        Cmd* c = &s_cmd[s_ncmd];
        char* p;
        memset(c, 0, sizeof *c);
        line[strcspn(line, "\r\n")] = 0;
        p = line;
        while (*p == ' ') p++;
        if (!*p || *p == '#') continue;
        {
            int k = 0;
            while (*p && *p != ' ' && k < 11) c->op[k++] = *p++;
            while (*p == ' ') p++;
            k = 0;
            if (!strcmp(c->op, "write") || !strcmp(c->op, "log")) {
                if (!strcmp(c->op, "write")) { while (*p && *p != ' ' && k < 199) c->a[k++] = *p++; while (*p == ' ') p++; }
                strncpy(c->b, p, sizeof c->b - 1);
            } else {
                while (*p && *p != ' ' && k < 199) c->a[k++] = *p++;
                while (*p == ' ') p++;
                c->n = atoi(p);
            }
        }
        s_ncmd++;
    }
    fclose(fp);
}

static int file_line(const char* path, char* out, int cap)
{
    FILE* f = fopen(path, "r");
    int ok = 0;
    if (!f) return 0;
    if (fgets(out, cap, f)) { out[strcspn(out, "\r\n")] = 0; ok = out[0] != 0; }
    fclose(f);
    return ok;
}

static void fail(const char* why) { s_failed = 1; fprintf(stderr, "[onlinetest] FAIL: %s\n", why); }

/* one script step per frame; returns when blocked */
static void run_script(long long rel)
{
    for (;;) {
        Cmd* c;
        int age = s_scr_age;
        const char* scr = mp5_online_page_screen(NULL);
        if (s_press_left > 0 || s_failed) return;
        if (rel < s_sleep_until) return;
        if (s_pc >= s_ncmd) return;
        c = &s_cmd[s_pc];
        if (s_logged_pc != s_pc) { s_logged_pc = s_pc; fprintf(stderr, "[onlinetest] f=%lld cmd %d: %s %s%s%s\n", rel, s_pc, c->op, c->a, c->b[0] ? " " : "", c->b); }
        if (!strcmp(c->op, "wait")) {
            int to = c->n > 0 ? c->n : 3600;
            if (s_wait_from == 0) s_wait_from = rel + 1;
            if (!strncmp(scr, c->a, strlen(c->a)) && age >= 3) { s_wait_from = 0; s_pc++; continue; }
            if (rel - s_wait_from > to) { char m[300]; snprintf(m, sizeof m, "timeout waiting for screen '%s' (now '%s')", c->a, scr); fail(m); }
            return;
        } else if (!strcmp(c->op, "expect")) {
            if (strncmp(scr, c->a, strlen(c->a))) { char m[300]; snprintf(m, sizeof m, "expected screen '%s', now '%s'", c->a, scr); fail(m); return; }
            fprintf(stderr, "[onlinetest] ok: screen %s\n", scr);
            s_pc++;
        } else if (!strcmp(c->op, "press")) {
            s_press_btn = btn_of(c->a);
            s_press_left = c->n > 0 ? c->n : 1;
            s_press_phase = 0;
            s_pc++;
            return;
        } else if (!strcmp(c->op, "sleep")) { s_sleep_until = rel + (c->n ? c->n : atoi(c->a)); s_pc++; return; }
        else if (!strcmp(c->op, "shot")) { fprintf(stderr, "[onlinetest] shot %s (screen %s)\n", c->a, scr); host_gfx_shot_now(c->a); s_pc++; s_sleep_until = rel + 4; return; }
        else if (!strcmp(c->op, "log")) { fprintf(stderr, "[onlinetest] log: %s\n", c->b); s_pc++; }
        else if (!strcmp(c->op, "relay")) { mp5svc_set_relay_only(1); fprintf(stderr, "[onlinetest] relay-only on\n"); s_pc++; s_sleep_until = rel + 60; return; }
        else if (!strcmp(c->op, "write")) { FILE* f = fopen(c->a, "w"); if (f) { fprintf(f, "%s\n", c->b); fclose(f); } s_pc++; }
        else if (!strcmp(c->op, "savecode") || !strcmp(c->op, "saveconn")) {
            FILE* f = fopen(c->a, "w");
            const char* v = c->op[4] == 'c' && c->op[5] == 'o' && c->op[6] == 'd' ? mp5svc_room_code() : mp5svc_account()->code;
            if (f) { fprintf(f, "%s\n", v); fclose(f); }
            fprintf(stderr, "[onlinetest] %s = %s\n", c->op, v);
            s_pc++;
        } else if (!strcmp(c->op, "waitfile")) {
            char t[100];
            int to = c->n > 0 ? c->n : 3600;
            if (s_file_wait_from == 0) s_file_wait_from = rel + 1;
            if (file_line(c->a, t, sizeof t)) { s_file_wait_from = 0; s_pc++; continue; }
            if (rel - s_file_wait_from > to) { fail("timeout waiting for a file"); }
            return;
        } else { char m[100]; snprintf(m, sizeof m, "bad script op %s", c->op); fail(m); return; }
    }
}

static int cfg_fn(void* cfgv, void* ud)
{
    Mp5HubConfig* cfg = (Mp5HubConfig*) cfgv;
    static char name[16];
    const char* v;
    (void) ud;
    cfg->net.fingerprint = 0x4d503501u;
    snprintf(cfg->net.version, sizeof cfg->net.version, "1.0");
    cfg->net.disc_id = 0x1234abcdu;
    v = getenv("MP5_NET_NAME");
    if (v) { strncpy(name, v, sizeof name - 1); cfg->net.name = name; }
    cfg->net.local_seats = 1;
    cfg->net.drop_ms = getenv("MP5_NET_DROP_MS") ? atoi(getenv("MP5_NET_DROP_MS")) : 3000;
    cfg->net.delay = getenv("MP5_NET_DELAY") ? atoi(getenv("MP5_NET_DELAY")) : 0;
    return 0;
}

static void test_process(void)
{
    int r;
    HuPrcAllPause(1);
    HuPrcResetStat(HuPrcCurrentGet(), HU_PRC_STAT_PAUSE);
    if (getenv("MP5_ONLINE_KIND")) mp5_online_page_set_kind(atoi(getenv("MP5_ONLINE_KIND")));
    s_running = 1;
    fprintf(stderr, "[onlinetest] page opens\n");
    r = mp5_online_page_run(-1, cfg_fn, NULL);
    s_running = 0;
    fprintf(stderr, "[onlinetest] page returned %d (launched=%d) script %d/%d%s\n", r, r, s_pc, s_ncmd, s_failed ? " FAILED" : "");
    s_finished = 1;
    HuPrcAllPause(0);
    HuPrcEnd();
}

void __wrap_mp5net_det_frame(long long frame)
{
    static int init, enabled, at = 60;
    static long long ovl_seen = -1;
    __real_mp5net_det_frame(frame);
    if (!init) {
        const char* s = getenv("MP5_ONLINE_TEST");
        init = 1;
        enabled = s && *s;
        if (getenv("MP5_ONLINE_AT")) at = atoi(getenv("MP5_ONLINE_AT"));
        if (enabled) load_script(s);
    }
    if (!enabled || s_finished) return;
    if (s_start_frame < 0) {
        const char* want = getenv("MP5_ONLINE_OVL") ? getenv("MP5_ONLINE_OVL") : "mdseldll";
        if (strcasestr(host_ovl_current(), want)) {
            if (ovl_seen < 0) ovl_seen = host_frame();
            if (host_frame() - ovl_seen >= at) {
                s_start_frame = host_frame();
                HuPrcCreate(test_process, 100, 0x10000, 0);
                fprintf(stderr, "[onlinetest] process created at retrace %lld\n", s_start_frame);
            }
        }
        return;
    }
    usleep(16000);   /* ~60 frames a second while the pages run: the service answers in wall time */
    {
        static long long tick; long long rel = ++tick;
        /* the injected press: 3 frames down, 5 frames up, n times */
        if (s_press_left > 0) {
            if (s_press_phase == 0) { s_pad_now = (u16) s_press_btn; s_press_phase = 1; }
            else if (s_press_phase == 3) { s_pad_now = 0; }
            else if (s_press_phase == 8) { s_press_left--; s_press_phase = 0; return; }
            if (s_press_phase) s_press_phase++;
        } else s_pad_now = 0;
        if (s_running) {
            const char* now = mp5_online_page_screen(NULL);
            if (strcmp(now, s_scr_last)) { snprintf(s_scr_last, sizeof s_scr_last, "%s", now); s_scr_age = 0; } else s_scr_age++;
            if (!strcmp(now, "lobby") && s_scr_age % 180 == 90) {
                Mp5HubPlayer pl[4];
                int n = mp5hub_players(pl, 4), i;
                fprintf(stderr, "[onlinetest] lobby age %d phase=%d players=%d linked=%d ready-ish:", s_scr_age, (int) mp5hub_phase(), n, (int) mp5hub_online_all_linked());
                for (i = 0; i < n; i++) fprintf(stderr, " [%s slot%d host%d conn%d rtt%d]", pl[i].name, pl[i].slot, pl[i].is_host, pl[i].connected, pl[i].rtt_ms);
                fprintf(stderr, "\n");
            }
            run_script(rel);
        }
    }
}

int __wrap_host_pad_state(int chan, u16* b, s8* sx, s8* sy, s8* cx, s8* cy)
{
    int r = __real_host_pad_state(chan, b, sx, sy, cx, cy);
    if (chan == 0 && s_running && s_pad_now) { *b |= s_pad_now; return 1; }
    return r;
}

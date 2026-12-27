/* SPDX-License-Identifier: GPL-3.0-or-later */
/* M2-2: host-side driver that opens the lobby page inside the real game (host build) so it can be photographed and scripted.  NOT part of the
 * product: it is linked only into a private test exe (see lobby_test.sh), through the linker option --wrap=mp5net_det_frame (host_main calls that
 * once per frame), so no shared file is touched.
 *
 * Env:  MP5_LOBBY_TEST=host|guest      turns it on
 *       MP5_LOBBY_PORT, MP5_LOBBY_NAME, MP5_LOBBY_SEATS, MP5_LOBBY_FIND (guest: host name to join), MP5_LOBBY_OVL (default mdseldll),
 *       MP5_LOBBY_AT (frames after the overlay was entered, default 60), MP5_LOBBY_SCRIPT (file), MP5_LOBBY_CUEDIR (dir for cue files)
 * Script lines (frame counted from the page's start):  <frame> shot <name> | <frame> cue <who> <text...> (appends a line to CUEDIR/<who>.txt)
 * The game itself is paused while the page runs (HuPrcAllPause) so the pad script only talks to the lobby.
 * Prints "[lobbytest] ..." lines (the test script greps them). When the page returns START the driver calls mp5hub_begin() like the game hook will. */
#include "dolphin.h"
#include "game/process.h"
#include "game/pad.h"
#include "../ui/lobby_page.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern long long host_frame(void);
extern const char* host_ovl_current(void);
extern void host_gfx_shot_now(const char* name);
extern void __real_mp5net_det_frame(long long frame);

typedef struct { int frame; int is_shot; char who[24]; char text[96]; int done; } Cmd;
static Cmd s_cmd[128];
static int s_ncmd;
static long long s_start_frame = -1;
static int s_running, s_finished;
static const char* s_role;

static void load_script(void)
{
    const char* f = getenv("MP5_LOBBY_SCRIPT");
    FILE* fp = f ? fopen(f, "r") : NULL;
    char line[200];
    if (!fp) return;
    while (fgets(line, sizeof line, fp) && s_ncmd < 128) {
        Cmd* c = &s_cmd[s_ncmd];
        char kind[16];
        int n = 0;
        memset(c, 0, sizeof *c);
        if (line[0] == '#' || sscanf(line, "%d %15s %n", &c->frame, kind, &n) < 2) continue;
        line[strcspn(line, "\r\n")] = 0;
        if (!strcmp(kind, "shot")) { c->is_shot = 1; strncpy(c->text, line + n, sizeof c->text - 1); }
        else if (!strcmp(kind, "cue")) { int m = 0; sscanf(line + n, "%23s %n", c->who, &m); strncpy(c->text, line + n + m, sizeof c->text - 1); }
        else continue;
        s_ncmd++;
    }
    fclose(fp);
}

static void run_cmds(long long rel)
{
    int i;
    for (i = 0; i < s_ncmd; i++) {
        Cmd* c = &s_cmd[i];
        if (c->done || rel < c->frame) continue;
        c->done = 1;
        if (c->is_shot) { fprintf(stderr, "[lobbytest] frame %lld: shot %s\n", rel, c->text); host_gfx_shot_now(c->text); }
        else {
            const char* dir = getenv("MP5_LOBBY_CUEDIR");
            char path[300];
            FILE* f;
            snprintf(path, sizeof path, "%s/%s.txt", dir ? dir : ".", c->who);
            f = fopen(path, "a");
            if (f) { fprintf(f, "%s\n", c->text); fclose(f); }
            fprintf(stderr, "[lobbytest] frame %lld: cue %s: %s\n", rel, c->who, c->text);
        }
    }
}

static void test_process(void)
{
    Mp5HubConfig hc;
    Mp5netCallbacks cb;
    Mp5LobbyResult res;
    Mp5LobbyEnd end;
    int i, host = !strcmp(s_role, "host");
    const char* v;
    static char name[16];

    HuPrcAllPause(1);
    HuPrcResetStat(HuPrcCurrentGet(), HU_PRC_STAT_PAUSE);
    memset(&hc, 0, sizeof hc);
    memset(&cb, 0, sizeof cb);
    v = getenv("MP5_LOBBY_NAME");
    strncpy(name, v ? v : "KIRA", sizeof name - 1);
    hc.net.fingerprint = 0x4d503501u;
    snprintf(hc.net.version, sizeof hc.net.version, "1.0");
    hc.net.disc_id = 0x1234abcdu;
    hc.net.port = (unsigned short) (getenv("MP5_LOBBY_PORT") ? atoi(getenv("MP5_LOBBY_PORT")) : 0);
    hc.net.name = name;
    hc.net.local_seats = getenv("MP5_LOBBY_SEATS") ? atoi(getenv("MP5_LOBBY_SEATS")) : 1;
    hc.net.drop_ms = 3000;
    hc.link = MP5HUB_LINK_UDP;
    if (mp5hub_open(&hc, &cb) < 0) { fprintf(stderr, "[lobbytest] open failed: %s\n", mp5hub_why()); goto out; }
    for (i = 0; i < 600 && mp5hub_phase() != MP5HUB_BROWSE; i++) { mp5hub_poll(); HuPrcVSleep(); }
    if (host) {
        if (mp5hub_host("") != 0) { fprintf(stderr, "[lobbytest] host failed: %s\n", mp5hub_why()); goto out; }
    } else {
        Mp5HubEntry e[8];
        const char* find = getenv("MP5_LOBBY_FIND") ? getenv("MP5_LOBBY_FIND") : "host";
        int found = -1;
        for (i = 0; i < 3000 && found < 0; i++) {
            int n, k;
            mp5hub_poll();
            n = mp5hub_list(e, 8);
            for (k = 0; k < n; k++) if (!strcmp(e[k].name, find)) found = k;
            if (found < 0) HuPrcVSleep();
        }
        if (found < 0 || mp5hub_join_entry(found, "") != 0) { fprintf(stderr, "[lobbytest] no host '%s'\n", find); goto out; }
    }
    fprintf(stderr, "[lobbytest] lobby opens (%s)\n", s_role);
    s_running = 1;
    end = mp5_lobby_run(NULL, &res);
    s_running = 0;
    fprintf(stderr, "[lobbytest] lobby returned %s mode=%d why='%s'\n", end == MP5_LOBBY_START ? "START" : end == MP5_LOBBY_LEFT ? "LEFT" : "ENDED", res.mode, res.why);
    if (end == MP5_LOBBY_START) {
        int rc = mp5hub_begin();
        fprintf(stderr, "[lobbytest] begin rc=%d phase=%d\n", rc, (int) mp5hub_phase());
        for (i = 0; i < 90; i++) { mp5hub_poll(); HuPrcVSleep(); }   /* let the other console pass its begin barrier */
        mp5net_leave();
        for (i = 0; i < 20; i++) { mp5hub_poll(); HuPrcVSleep(); }
    }
    mp5hub_close();
out:
    s_running = 0;
    s_finished = 1;
    HuPrcAllPause(0);
    fprintf(stderr, "[lobbytest] done\n");
    HuPrcEnd();
}

void __wrap_mp5net_det_frame(long long frame)
{
    static int init, enabled, at = 60;
    static long long ovl_seen = -1;
    __real_mp5net_det_frame(frame);
    if (!init) {
        init = 1;
        s_role = getenv("MP5_LOBBY_TEST");
        enabled = s_role && *s_role;
        if (getenv("MP5_LOBBY_AT")) at = atoi(getenv("MP5_LOBBY_AT"));
        if (enabled) load_script();
    }
    if (!enabled || s_finished) return;
    if (s_start_frame < 0) {
        const char* want = getenv("MP5_LOBBY_OVL") ? getenv("MP5_LOBBY_OVL") : "mdseldll";
        if (strcasestr(host_ovl_current(), want)) {
            if (ovl_seen < 0) ovl_seen = host_frame();
            if (host_frame() - ovl_seen >= at) {
                s_start_frame = host_frame();
                HuPrcCreate(test_process, 100, 0x10000, 0);
                fprintf(stderr, "[lobbytest] process created at retrace %lld\n", s_start_frame);
            }
        }
        return;
    }
    usleep(16000);   /* ~60 frames a second while the lobby page runs: the scripted consoles answer in wall time */
    run_cmds(host_frame() - s_start_frame);
}

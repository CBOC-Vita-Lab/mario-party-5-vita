/* M2-2: a scripted console for the lobby tests (no UI).  One process = one console.  It speaks the lobby page's wire protocol (MP5_LOBBY_MSG: Ready and
 * mode) through the real hub + engine, and takes its orders from a cue file (lines appended by the test driver or by hand), so the game-side page
 * can be photographed in every state without wall-clock timing:
 *   usage: lobby_toy --role host|guest --port P --name NAME [--seats K] [--find HOSTNAME] [--cue FILE] [--mode 0|1] [--auto-ready] [--auto-join]
 *   cues:  join | ready | unready | leave | start | kick SLOT | mode N | quit
 *   output (stdout, line buffered): LINK UP, JOINED slot=N, PLAYERS n, READY_MSG slot=N ready=R, MODE m, BROWSE why=..., ROOM ended why=..., START mode=M, BEGIN rc=R, DONE
 * Exit: 0 ok (quit cue or started and left), 6 failure. */
#include "../ui/lobby_page.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern "C" uint64_t hdnet_now_us(void);
extern "C" void hdnet_sleep_us(unsigned us);

static void on_stall(int, void*) {}

int main(int argc, char** argv) {
    const char* role = "guest"; const char* name = "toy"; const char* find = "host"; const char* cue = NULL;
    int port = 0, seats = 1, mode = 0; bool auto_ready = false, auto_join = false;
    for (int i = 1; i < argc; i++) {
        auto is = [&](const char* k) { return !strcmp(argv[i], k) && i + 1 < argc; };
        if (is("--role")) role = argv[++i];
        else if (is("--port")) port = atoi(argv[++i]);
        else if (is("--name")) name = argv[++i];
        else if (is("--seats")) seats = atoi(argv[++i]);
        else if (is("--find")) find = argv[++i];
        else if (is("--cue")) cue = argv[++i];
        else if (is("--mode")) mode = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--auto-ready")) auto_ready = true;
        else if (!strcmp(argv[i], "--auto-join")) auto_join = true;
        else { fprintf(stderr, "bad arg %s\n", argv[i]); return 7; }
    }
    setvbuf(stdout, NULL, _IOLBF, 0);
    bool host = !strcmp(role, "host");
    Mp5HubConfig hc; memset(&hc, 0, sizeof hc);
    hc.net.fingerprint = 0x4d503501u; snprintf(hc.net.version, sizeof hc.net.version, "1.0"); hc.net.disc_id = 0x1234abcdu;
    hc.net.port = (uint16_t)port; hc.net.name = name; hc.net.local_seats = seats; hc.net.drop_ms = 3000;
    hc.link = MP5HUB_LINK_UDP;
    Mp5netCallbacks cb; memset(&cb, 0, sizeof cb); cb.on_stall = on_stall;
    if (mp5hub_open(&hc, &cb) < 0) { printf("OPEN FAILED: %s\n", mp5hub_why()); return 6; }
    for (int i = 0; i < 2000 && mp5hub_phase() != MP5HUB_BROWSE; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }
    if (mp5hub_phase() != MP5HUB_BROWSE) { printf("LINK FAILED\n"); return 6; }
    printf("LINK UP %s\n", name);
    if (host && mp5hub_host("") != 0) { printf("HOST FAILED: %s\n", mp5hub_why()); return 6; }

    uint8_t ready[4] = { 0, 0, 0, 0 }; int my_ready = 0, last_np = -1, last_phase = -1; uint64_t last_send = 0;
    long cue_off = 0; bool want_join = auto_join; bool announced_join = false;
    if (auto_ready) my_ready = 1;
    for (;;) {
        mp5hub_poll();
        Mp5HubPhase ph = mp5hub_phase();
        if ((int)ph != last_phase) {
            last_phase = (int)ph;
            if (ph == MP5HUB_BROWSE) printf("BROWSE why=%s\n", mp5hub_why());
            else if (ph == MP5HUB_IN_ROOM && !announced_join) { announced_join = true; printf("JOINED slot=%d\n", mp5net_my_slot()); }
            else if (ph == MP5HUB_ENDED || ph == MP5HUB_FAILED) printf("ROOM ended why=%s\n", mp5hub_why());
            if (ph == MP5HUB_BROWSE) announced_join = false;
        }
        if (ph == MP5HUB_READY) {
            int m = mode;
            printf("START mode=%d\n", m);
            int rc = mp5hub_begin();
            printf("BEGIN rc=%d\n", rc);
            for (int i = 0; i < 1500; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }   /* let the others pass their begin barrier */
            mp5net_leave();
            for (int i = 0; i < 200; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }
            mp5hub_close();
            printf("DONE\n");
            return rc == 0 ? 0 : 6;
        }
        if (!host && want_join && ph == MP5HUB_BROWSE) {
            Mp5HubEntry e[8]; int n = mp5hub_list(e, 8);
            for (int i = 0; i < n; i++) if (!strcmp(e[i].name, find)) { if (mp5hub_join_entry(i, "") == 0) want_join = false; break; }
        }
        Mp5HubPlayer pl[4]; int np = 0;
        if (ph == MP5HUB_HOSTING || ph == MP5HUB_IN_ROOM) np = mp5hub_players(pl, 4);
        if (np != last_np) { last_np = np; printf("PLAYERS %d\n", np); }
        uint8_t t, d[64]; int n, from;
        while ((n = mp5net_app_recv_from(&t, d, sizeof d, &from)) >= 0) {
            int s, r, m;
            if (t != MP5_LOBBY_MSG || mp5_lobby_msg_parse(d, n, &s, &r, &m) != 0 || s != from || s == mp5net_my_slot()) continue;
            if (ready[s] != r) printf("READY_MSG slot=%d ready=%d\n", s, r);
            ready[s] = (uint8_t)r;
            for (int i = 0; i < np; i++) if (pl[i].slot == s && pl[i].is_host && !host && m != mode) { mode = m; printf("MODE %d\n", mode); }
        }
        uint64_t now = hdnet_now_us();
        if ((ph == MP5HUB_HOSTING || ph == MP5HUB_IN_ROOM) && now - last_send > 1000000) {
            uint8_t b[4]; int slot = mp5net_my_slot();
            if (slot >= 0) { mp5_lobby_msg_build(b, slot, host ? 0 : my_ready, mode); mp5net_app_send(MP5_LOBBY_MSG, b, 4); }
            last_send = now;
        }
        if (cue) {
            FILE* f = fopen(cue, "r");
            if (f) {
                char line[128];
                fseek(f, cue_off, SEEK_SET);
                while (fgets(line, sizeof line, f)) {
                    size_t l = strlen(line);
                    if (l == 0 || line[l - 1] != '\n') break;      /* partial line: read it next time */
                    cue_off = ftell(f);
                    line[l - 1] = 0;
                    printf("CUE %s\n", line);
                    if (!strcmp(line, "join")) want_join = true;
                    else if (!strcmp(line, "ready") || !strcmp(line, "unready")) {
                        my_ready = line[0] == 'r';
                        uint8_t b[4]; int slot = mp5net_my_slot();
                        if (slot >= 0) { mp5_lobby_msg_build(b, slot, my_ready, mode); mp5net_app_send(MP5_LOBBY_MSG, b, 4); last_send = now; }
                    } else if (!strcmp(line, "leave")) { mp5hub_leave_room(); }
                    else if (!strcmp(line, "start")) {
                        const char* why = ""; int ok = mp5_lobby_can_start(pl, np, ready, &why);
                        if (!ok) printf("CANNOT START: %s\n", why);
                        else printf("START RC %d\n", mp5hub_start(0, 0, NULL, NULL, 0));
                    } else if (!strncmp(line, "kick ", 5)) mp5net_kick(atoi(line + 5));
                    else if (!strncmp(line, "mode ", 5)) { mode = atoi(line + 5); last_send = 0; }
                    else if (!strcmp(line, "quit")) { fclose(f); mp5hub_close(); printf("DONE\n"); return 0; }
                }
                fclose(f);
            }
        }
        hdnet_sleep_us(1000);
    }
}

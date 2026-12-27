/* online toy game (task M3-5): one process = one console. The hub's ONLINE link end to end against the server's local fake:
 *   mp5svc (register, relay-only, create room / join by code)  ->  mp5hub_open(ONLINE) (STUN, punch, TURN relay, lobby)  ->  mp5hub_start / READY  ->
 *   the toy simulation of mp5hub_toy.cpp (copied) through the real engine  ->  finish  ->  mp5hub_online_end (acting host)  ->  mp5hub_close.
 * usage: online_toy --base URL --name NAME --role host|join --room-file FILE [--consoles N] [--seats K] [--frames F] [--relay-only] [--die-at F]
 *          [--leave-at F] [--drop-ms MS] [--delay D] [--pace-us US] [--hold-ms MS] [--leave-when-count N] [--seed S] [--out FILE] [--version V] [--build HEX] [--leave-in-lobby] [--wait-ms MS]
 * exit: 0 ok, 3 refused / failed to link (sentence printed), 4 session ended early, 5 desync, 6 lobby failure / timeout, 7 usage */
#include "mp5net_hub.h"
#include "mp5svc.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern "C" uint64_t hdnet_now_us(void);
extern "C" void hdnet_sleep_us(unsigned us);

namespace {

uint32_t fnv(uint32_t h, uint32_t v) {
    for (int i = 0; i < 4; i++) { h ^= (v >> (8 * i)) & 255; h *= 16777619u; }
    return h;
}
uint32_t mix(uint32_t a, uint32_t b, uint32_t c) {
    uint32_t h = 2166136261u;
    h = fnv(h, a); h = fnv(h, b); h = fnv(h, c);
    h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; h ^= h >> 15;
    return h;
}
Mp5Pad script_pad(uint32_t base, int s, int32_t f) {
    uint32_t r = mix(base, (uint32_t)s, (uint32_t)f / 3u);
    Mp5Pad p;
    memset(&p, 0, sizeof p);
    if (r & 1) p.button = (uint16_t)(r >> 8);
    p.sx = (int8_t)((r >> 3) & 0x7f) - 40;
    p.sy = (int8_t)((r >> 11) & 0x7f) - 40;
    p.cx = (int8_t)((r >> 17) & 0x3f) - 16;
    p.lt = (uint8_t)(r >> 24);
    return p;
}
struct Toy { uint32_t rng; int32_t x[4], y[4]; uint32_t score[4]; uint8_t cpu[4]; uint32_t hash; };
uint32_t xs(uint32_t* s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
void toy_step(Toy* t, int32_t f, const Mp5Pad pad[4], const uint8_t state[4]) {
    uint32_t h = 2166136261u;
    for (int s = 0; s < 4; s++) {
        Mp5Pad p = pad[s];
        if (state[s] != MP5NET_SEAT_HUMAN) {
            uint32_t r = xs(&t->rng);
            p.button = (uint16_t)(r >> 4); p.sx = (int8_t)((r >> 3) & 0x3f) - 32; p.sy = (int8_t)((r >> 12) & 0x3f) - 32; p.lt = (uint8_t)(r >> 20);
            t->cpu[s] = 1;
        }
        t->x[s] += p.sx / 8 + (p.cx / 16);
        t->y[s] += p.sy / 8;
        uint32_t r = xs(&t->rng);
        t->score[s] += (uint32_t)__builtin_popcount(p.button) * (r & 3) + p.lt;
        h = fnv(h, (uint32_t)t->x[s]); h = fnv(h, (uint32_t)t->y[s]); h = fnv(h, t->score[s]); h = fnv(h, t->cpu[s]);
    }
    h = fnv(h, t->rng); h = fnv(h, (uint32_t)f);
    t->hash = fnv(t->hash, h);
}

struct Opts {
    const char* role = "host";
    const char* base = "";
    const char* name = "toy";
    const char* room_file = "";
    const char* version = "1.0";
    const char* build = "4d503500a001";
    int leave_count = 0, hold_ms = 0, pace_us = 4000, consoles = 2, seats = 1, frames = 600, drop_ms = 3000, delay = 0, die_at = -1, leave_at = -1, wait_ms = 90000;
    bool relay_only = false, leave_in_lobby = false;
    uint32_t seed = 0xC0FFEEu, disc = 0x1234abcdu;
    const char* out = NULL;
};
Opts o;
int g_stalls = 0;
void on_stall(int, void*) { g_stalls++; }
int g_events[16];
void on_event(int ev, int arg, void*) {
    if (ev >= 0 && ev < 16) g_events[ev]++;
    if (ev == MP5NET_EV_PEER_DROPPED) printf("EVENT %s: console %d dropped\n", o.name, arg);
    if (ev == MP5NET_EV_HOST_CHANGED) printf("EVENT %s: acting host is now console %d\n", o.name, arg);
    fflush(stdout);
}

void pump_for(int ms) {
    uint64_t t = hdnet_now_us();
    while ((hdnet_now_us() - t) / 1000 < (uint64_t)ms) { mp5hub_poll(); mp5svc_pump(); hdnet_sleep_us(1000); }
}

template <class F> bool wait_for(F pred, int timeout_ms) {
    uint64_t t = hdnet_now_us();
    while (!pred()) {
        mp5hub_poll();
        mp5svc_pump();
        if ((hdnet_now_us() - t) / 1000 > (uint64_t)timeout_ms) return false;
        hdnet_sleep_us(1000);
    }
    return true;
}

bool svc_wait_op(int ms = 30000) {
    uint64_t t = hdnet_now_us();
    for (;;) {
        mp5svc_pump();
        Mp5SvcState st = mp5svc_op();
        if (st == MP5SVC_READY) return true;
        if (st == MP5SVC_ERROR) return false;
        if ((hdnet_now_us() - t) / 1000 > (uint64_t)ms) return false;
        hdnet_sleep_us(2000);
    }
}

void print_path(const char* tag) {
    Mp5HubOnlineInfo oi;
    if (mp5hub_online_info(&oi) == 0) {
        printf("%s %s: stage %d members %d linked %d worst_path %d relay_state %d using_relay %d\n", tag, o.name, oi.stage, oi.nmembers, oi.nconnected, oi.worst_path, oi.relay_state, oi.using_relay);
        fflush(stdout);
    }
}

} // namespace

int main(int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        auto is = [&](const char* k) { return strcmp(argv[i], k) == 0 && i + 1 < argc; };
        if (is("--role")) o.role = argv[++i];
        else if (is("--base")) o.base = argv[++i];
        else if (is("--name")) o.name = argv[++i];
        else if (is("--room-file")) o.room_file = argv[++i];
        else if (is("--consoles")) o.consoles = atoi(argv[++i]);
        else if (is("--seats")) o.seats = atoi(argv[++i]);
        else if (is("--frames")) o.frames = atoi(argv[++i]);
        else if (is("--drop-ms")) o.drop_ms = atoi(argv[++i]);
        else if (is("--delay")) o.delay = atoi(argv[++i]);
        else if (is("--die-at")) o.die_at = atoi(argv[++i]);
        else if (is("--leave-at")) o.leave_at = atoi(argv[++i]);
        else if (is("--wait-ms")) o.wait_ms = atoi(argv[++i]);
        else if (is("--pace-us")) o.pace_us = atoi(argv[++i]);
        else if (is("--hold-ms")) o.hold_ms = atoi(argv[++i]);
        else if (is("--leave-when-count")) o.leave_count = atoi(argv[++i]);
        else if (is("--version")) o.version = argv[++i];
        else if (is("--build")) o.build = argv[++i];
        else if (is("--seed")) o.seed = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (is("--out")) o.out = argv[++i];
        else if (!strcmp(argv[i], "--relay-only")) o.relay_only = true;
        else if (!strcmp(argv[i], "--leave-in-lobby")) o.leave_in_lobby = true;
        else { fprintf(stderr, "bad arg %s\n", argv[i]); return 7; }
    }
    bool host = strcmp(o.role, "host") == 0;

    /* ---- the service: account, relay-only, room ---- */
    mp5svc_configure(o.base, "1.0.0", o.build, NULL);
    if (!mp5svc_account()->registered) {
        mp5svc_register(o.name);
        if (!svc_wait_op()) { printf("REGISTER FAILED %s: %s\n", o.name, mp5svc_error()); return 6; }
    }
    if (o.relay_only) {
        mp5svc_set_relay_only(true);
        if (!svc_wait_op()) { printf("RELAY-ONLY FAILED %s: %s\n", o.name, mp5svc_error()); return 6; }
    }
    if (host) {
        Mp5SvcRoomCreate rc;
        memset(&rc, 0, sizeof rc);
        rc.visibility = MP5SVC_VIS_CODE;
        rc.mode = MP5SVC_MODE_PARTY;
        rc.max_players = o.consoles;
        mp5svc_room_create(&rc);
        if (!svc_wait_op() || !mp5svc_room_code()[0]) { printf("ROOM CREATE FAILED %s: %s\n", o.name, mp5svc_error()); return 6; }
        FILE* f = fopen(o.room_file, "w");
        if (f) { fprintf(f, "%s\n", mp5svc_room_code()); fclose(f); }
        printf("ROOM %s %s\n", o.name, mp5svc_room_code());
    } else {
        char code[16] = {};
        uint64_t t = hdnet_now_us();
        for (;;) {
            FILE* f = fopen(o.room_file, "r");
            if (f) { if (fgets(code, sizeof code, f)) { size_t n = strlen(code); while (n && (code[n - 1] == '\n' || code[n - 1] == ' ')) code[--n] = 0; } fclose(f); }
            if (code[0]) break;
            if ((hdnet_now_us() - t) / 1000 > 60000) { printf("NO ROOM FILE %s\n", o.name); return 6; }
            hdnet_sleep_us(50000);
        }
        mp5svc_room_join(code);
        if (!svc_wait_op() || !mp5svc_room_code()[0]) { printf("ROOM JOIN FAILED %s: %s\n", o.name, mp5svc_error()); return 6; }
    }
    fflush(stdout);

    /* ---- the hub ---- */
    Mp5HubConfig hc;
    memset(&hc, 0, sizeof hc);
    snprintf(hc.net.version, sizeof hc.net.version, "%s", o.version);
    hc.net.disc_id = o.disc;
    hc.net.name = o.name;
    hc.net.local_seats = o.seats;
    hc.net.delay = o.delay;
    hc.net.drop_ms = o.drop_ms;
    hc.link = MP5HUB_LINK_ONLINE;
    Mp5netCallbacks cb;
    memset(&cb, 0, sizeof cb);
    cb.on_stall = on_stall;
    cb.on_event = on_event;
    if (mp5hub_open(&hc, &cb) != 0) { printf("OPEN FAILED %s: %s\n", o.name, mp5hub_why()); return 3; }
    bool ok = wait_for([] { Mp5HubPhase p = mp5hub_phase(); return p == MP5HUB_HOSTING || p == MP5HUB_IN_ROOM || p == MP5HUB_READY || p == MP5HUB_FAILED; }, o.wait_ms);
    if (!ok || mp5hub_phase() == MP5HUB_FAILED) { printf("LINK FAILED %s: %s\n", o.name, mp5hub_why()); print_path("PATH"); return 3; }
    printf("LOBBY %s phase=%d\n", o.name, (int)mp5hub_phase());
    fflush(stdout);

    uint8_t gw[1400];
    for (int i = 0; i < (int)sizeof gw; i++) gw[i] = (uint8_t)(i * 37 + (o.seed & 255));
    Mp5HubRules rules;
    memset(&rules, 0, sizeof rules);
    rules.mg_pack = 3; rules.mess_speed = 2; rules.mg_inst = 1; rules.mg_com = 1; rules.save_mode = 1;

    if (o.leave_in_lobby) {
        pump_for(500);
        mp5hub_leave_room();
        printf("LEFT %s phase=%d room=%s\n", o.name, (int)mp5hub_phase(), mp5svc_room_code());
        fflush(stdout);
        pump_for(500);
        return mp5hub_phase() == MP5HUB_IDLE ? 0 : 6;
    }
    if (o.leave_count) {   /* leave the lobby (room and link) once this many consoles are in it: the others carry on (host migration in the service's lobby) */
        if (!wait_for([] { return mp5net_console_count() >= o.leave_count; }, o.wait_ms)) { printf("LOBBY TIMEOUT 3 %s\n", o.name); return 6; }
        pump_for(800);
        mp5hub_leave_room();
        printf("LEFT %s phase=%d room=%s\n", o.name, (int)mp5hub_phase(), mp5svc_room_code());
        fflush(stdout);
        pump_for(500);
        return mp5hub_phase() == MP5HUB_IDLE ? 0 : 6;
    }
    /* the lobby: whoever is the room's host now (the creator, or a guest after host migration) starts the party once the room is full and linked */
    {
        uint64_t t0 = hdnet_now_us(), hold_until = 0;
        for (;;) {
            mp5hub_poll();
            Mp5HubPhase ph = mp5hub_phase();
            if (ph == MP5HUB_READY) break;
            if (ph == MP5HUB_FAILED || ph == MP5HUB_ENDED) { printf("START NOT SEEN %s: %s\n", o.name, mp5hub_why()); return 6; }
            if ((hdnet_now_us() - t0) / 1000 > (uint64_t)o.wait_ms) { printf("LOBBY TIMEOUT %s (%d consoles, phase %d): %s\n", o.name, mp5net_console_count(), (int)ph, mp5hub_why()); return 6; }
            if (ph == MP5HUB_HOSTING && mp5net_console_count() >= o.consoles && mp5hub_online_all_linked()) {
                if (o.hold_ms && !hold_until) hold_until = hdnet_now_us() + (uint64_t)o.hold_ms * 1000;
                if (!hold_until || hdnet_now_us() >= hold_until) {
                    pump_for(300);
                    int rc = mp5hub_start(o.seed, 1766000000ull, &rules, gw, (int)sizeof gw);
                    if (rc != 0 && rc != -6) { printf("START FAILED %s: %d %s\n", o.name, rc, mp5hub_why()); return 6; }
                    if (rc == 0) { printf("STARTED %s as host\n", o.name); fflush(stdout); }
                }
            } else hold_until = 0;
            hdnet_sleep_us(1000);
        }
    }
    const Mp5HubRules* rr = mp5hub_rules();
    int gl = 0;
    const uint8_t* g = mp5hub_gw(&gl);
    if (!rr || !rr->unlock_all || rr->mg_pack != 3 || gl != (int)sizeof gw || memcmp(g, gw, sizeof gw) != 0) { printf("RULE BLOCK WRONG %s\n", o.name); return 6; }

    /* ---- the party ---- */
    if (mp5hub_begin() != 0) { printf("BEGIN FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
    print_path("PATH");
    Toy toy;
    memset(&toy, 0, sizeof toy);
    toy.rng = mp5net_seed() | 1;
    toy.hash = 2166136261u;
    for (int i = 0; i < gl; i++) toy.hash = fnv(toy.hash, g[i]);
    toy.hash = fnv(toy.hash, (uint32_t)(rr->unlock_all | rr->mg_pack << 4 | rr->mess_speed << 8 | rr->mg_inst << 12 | rr->mg_com << 14 | rr->save_mode << 16));
    int first = mp5net_local_first_seat(), ns = mp5net_local_seats();
    int code = 0, done = 0;
    for (int32_t f = 0; f < o.frames; f++) {
        if (f == o.die_at) { fflush(NULL); raise(SIGKILL); }
        if (f == o.leave_at) { mp5net_leave(); printf("LEFT-MID %s at %d\n", o.name, f); fflush(stdout); mp5hub_close(); return 0; }
        Mp5Pad local[4], out[4];
        uint8_t st[4];
        memset(local, 0, sizeof local);
        for (int s = 0; s < ns; s++) local[s] = script_pad(o.seed, first + s, f);
        if (!mp5net_tick_begin(local, out, st)) { code = mp5net_end_reason() == MP5NET_END_DESYNC ? 5 : 4; break; }
        toy_step(&toy, f, out, st);
        mp5net_tick_checksum(f, toy.hash);
        mp5net_tick_end();
        mp5hub_poll();
        if (o.pace_us > 0) hdnet_sleep_us((unsigned)o.pace_us);   /* the game runs at 60 Hz: the service calls of the first frames need real time */
        done = f + 1;
        if (getenv("ONLINE_TOY_TRACE") && f % 60 == 0) { printf("TRACE %s f=%d playing=%d lost=%d t=%llu\n", o.name, f, mp5svc_playing_state(), mp5svc_lost_state(), (unsigned long long)(hdnet_now_us() / 1000)); fflush(stdout); }
    }
    if (code == 0) mp5net_finish();
    mp5hub_poll();
    char dg[16];
    snprintf(dg, sizeof dg, "%08x", toy.hash);
    printf("PLAYED %s frames=%d hash=%s acting=%d\n", o.name, done, dg, mp5net_acting_host());
    fflush(stdout);

    /* ---- the end: the acting host tells the service; everybody leaves ---- */
    if (mp5svc_lost_state() != 0) {
        wait_for([] { return mp5svc_lost_state() != 1; }, 10000);
        const Mp5SvcRoomView* rv = mp5svc_room();
        printf("LOST %s state=%d removed=%x host_slot=%d host_epoch=%d\n", o.name, mp5svc_lost_state(), mp5svc_lost_removed(), rv->host_slot, rv->host_epoch);
    }
    bool acting = code == 0 && mp5net_is_acting_host();
    if (acting) {
        int rc = mp5hub_online_end(3, 1, MP5SVC_MODE_PARTY, done, dg, "ok");
        if (rc != 0) printf("END CALL FAILED %s: %d\n", o.name, rc);
        wait_for([] { return mp5svc_end_state() == 2 || mp5svc_end_state() == -1; }, 15000);
        printf("END %s state=%d\n", o.name, mp5svc_end_state());
    } else {
        pump_for(1500);
    }
    printf("SVC %s playing=%d lost=%d end=%d err=%s\n", o.name, mp5svc_playing_state(), mp5svc_lost_state(), mp5svc_end_state(), mp5svc_error());
    printf("DROPS %s dropped_events=%d hostchg=%d stalls=%d\n", o.name, g_events[MP5NET_EV_PEER_DROPPED], g_events[MP5NET_EV_HOST_CHANGED], g_stalls);
    char line[200];
    snprintf(line, sizeof line, "RESULT %s code=%d rounds=1 hashes=%s", o.name, code, dg);
    printf("%s\n", line);
    fflush(stdout);
    if (o.out) { FILE* f = fopen(o.out, "w"); if (f) { fprintf(f, "%s\n", line); fclose(f); } }
    mp5hub_close();
    pump_for(300);
    mp5svc_shutdown();
    return code;
}

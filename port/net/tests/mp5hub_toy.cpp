/* mp5hub toy game: the hub (browse / host / join / sealed room / rule block / return to lobby) driving the toy simulation through the REAL engine.
 * One process = one console. The toy simulation is the one of mp5net_toy.cpp (copied, so the existing test stays untouched).
 *
 * usage: mp5hub_toy --role host|join --port P --link udp|wifi|adhoc [--find NAME | --join-ip A.B.C.D:P | --join-first] [--consoles N] [--seats K]
 *          [--frames F] [--rounds R] [--name NAME] [--version V] [--fp HEX] [--disc HEX] [--passcode CODE] [--join-code CODE] [--lobby-wait-ms MS]
 *          [--leave-in-lobby] [--watch-leave] [--host-leaves-in-lobby] [--expect-refused] [--list-only] [--seed S] [--out FILE]
 * roles:   host   opens the hub, hosts (sealed when --passcode), waits for --consoles consoles, starts, plays --frames x --rounds (returns to the lobby between rounds)
 *          join   browses (--find waits for a host called NAME in the beacon list; --join-first takes the first; --join-ip joins by address), joins, plays
 *          --leave-in-lobby        a joiner that leaves as soon as it is in the lobby (prints LEFT), exit 0
 *          --watch-leave           host: first lobby member that arrives must leave again (the player count has to drop back), then waits for the real players
 *          --host-leaves-in-lobby  host: leaves the room as soon as a joiner is in (the joiner must see the room close and be back in the list)
 *          --expect-refused        a joiner that is expected to be refused: prints REFUSED <why> and exits 3 when the hub says so, 6 otherwise
 *          --bad-block             host: sends a rule block without unlock_all (hub must refuse it on every console)
 *          --list-only             browse for --find NAME, print the entry (name, consoles, ip) and exit 0 (the host side is any running host)
 * exit: 0 ok, 3 refused (plain sentence printed), 4 session ended early, 5 desync, 6 lobby failure/timeout, 7 usage */
#include "mp5net_hub.h"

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
    int port = 0;
    const char* link = "udp";
    const char* find = NULL;
    const char* join_ip = NULL;
    bool join_first = false;
    int consoles = 2, seats = 1, frames = 300, rounds = 1, drop_ms = 3000, delay = 0, lobby_wait_ms = 30000;
    const char* name = "toy";
    const char* version = "1.0";
    uint32_t fp = 0x4d503501u, disc = 0x1234abcdu;
    const char* passcode = "";
    const char* join_code = "";
    int cancel_linking_ms = -1;       /* Nearby tests: press Back this long after open (during the radio bring-up) */
    bool expect_link_fail = false, expect_hint = false, nearby_checks = false, reopen_after_back = false;
    bool bad_block = false, leave_in_lobby = false, watch_leave = false, host_leaves = false, expect_refused = false, list_only = false;
    uint32_t seed = 0xC0FFEEu;
    const char* out = NULL;
};

Opts o;
uint64_t g_t0;
int g_stalls = 0;
void on_stall(int, void*) { g_stalls++; }


/* pump the hub until pred() or the timeout; returns false on timeout / FAILED */
template <class F> bool wait_for(F pred, int timeout_ms) {
    uint64_t t = hdnet_now_us();
    while (!pred()) {
        mp5hub_poll();
        if (mp5hub_phase() == MP5HUB_FAILED) return false;
        if ((hdnet_now_us() - t) / 1000 > (uint64_t)timeout_ms) return false;
        hdnet_sleep_us(1000);
    }
    return true;
}

int play_round(int round, uint32_t* hash_out, int* code_out) {
    mp5net_log("toy: round %d begins", round);
    if (mp5hub_begin() != 0) { fprintf(stderr, "%s: begin failed: %s\n", o.name, mp5hub_why()); return 6; }
    Toy toy;
    memset(&toy, 0, sizeof toy);
    toy.rng = mp5net_seed() | 1;
    toy.hash = 2166136261u;
    int bl = 0;
    const uint8_t* gw = mp5hub_gw(&bl);
    for (int i = 0; i < bl; i++) toy.hash = fnv(toy.hash, gw[i]);
    const Mp5HubRules* r = mp5hub_rules();
    if (r) toy.hash = fnv(toy.hash, (uint32_t)(r->unlock_all | r->mg_pack << 4 | r->mess_speed << 8 | r->mg_inst << 12 | r->mg_com << 14 | r->save_mode << 16));
    int first = mp5net_local_first_seat(), ns = mp5net_local_seats();
    int code = 0;
    for (int32_t f = 0; f < o.frames; f++) {
        Mp5Pad local[4], out[4];
        uint8_t st[4];
        memset(local, 0, sizeof local);
        for (int s = 0; s < ns; s++) local[s] = script_pad(o.seed + (uint32_t)round, first + s, f);
        if (!mp5net_tick_begin(local, out, st)) { code = mp5net_end_reason() == MP5NET_END_DESYNC ? 5 : 4; break; }
        toy_step(&toy, f, out, st);
        mp5net_tick_checksum(f, toy.hash);
        mp5net_tick_end();
    }
    if (code == 0) mp5net_finish();
    mp5hub_poll();
    *hash_out = toy.hash;
    *code_out = code;
    return 0;
}

} // namespace

int main(int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        auto is = [&](const char* k) { return strcmp(argv[i], k) == 0 && i + 1 < argc; };
        if (is("--role")) o.role = argv[++i];
        else if (is("--port")) o.port = atoi(argv[++i]);
        else if (is("--link")) o.link = argv[++i];
        else if (is("--find")) o.find = argv[++i];
        else if (is("--join-ip")) o.join_ip = argv[++i];
        else if (!strcmp(argv[i], "--join-first")) o.join_first = true;
        else if (is("--consoles")) o.consoles = atoi(argv[++i]);
        else if (is("--seats")) o.seats = atoi(argv[++i]);
        else if (is("--frames")) o.frames = atoi(argv[++i]);
        else if (is("--rounds")) o.rounds = atoi(argv[++i]);
        else if (is("--name")) o.name = argv[++i];
        else if (is("--version")) o.version = argv[++i];
        else if (is("--fp")) o.fp = (uint32_t)strtoul(argv[++i], NULL, 16);
        else if (is("--disc")) o.disc = (uint32_t)strtoul(argv[++i], NULL, 16);
        else if (is("--passcode")) o.passcode = argv[++i];
        else if (is("--join-code")) o.join_code = argv[++i];
        else if (is("--drop-ms")) o.drop_ms = atoi(argv[++i]);
        else if (is("--delay")) o.delay = atoi(argv[++i]);
        else if (is("--lobby-wait-ms")) o.lobby_wait_ms = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--leave-in-lobby")) o.leave_in_lobby = true;
        else if (!strcmp(argv[i], "--watch-leave")) o.watch_leave = true;
        else if (!strcmp(argv[i], "--host-leaves-in-lobby")) o.host_leaves = true;
        else if (!strcmp(argv[i], "--expect-refused")) o.expect_refused = true;
        else if (!strcmp(argv[i], "--list-only")) o.list_only = true;
        else if (!strcmp(argv[i], "--bad-block")) o.bad_block = true;
        else if (is("--cancel-linking-ms")) o.cancel_linking_ms = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--expect-link-fail")) o.expect_link_fail = true;
        else if (!strcmp(argv[i], "--expect-hint")) o.expect_hint = true;
        else if (!strcmp(argv[i], "--nearby-checks")) o.nearby_checks = true;
        else if (!strcmp(argv[i], "--reopen-after-back")) o.reopen_after_back = true;
        else if (is("--seed")) o.seed = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (is("--out")) o.out = argv[++i];
        else if (is("--sim")) setenv("HDNET_SIM", argv[++i], 1);
        else { fprintf(stderr, "bad arg %s\n", argv[i]); return 7; }
    }
    bool host = strcmp(o.role, "host") == 0;
    g_t0 = hdnet_now_us();

    Mp5HubConfig hc;
    memset(&hc, 0, sizeof hc);
    hc.net.fingerprint = o.fp;
    snprintf(hc.net.version, sizeof hc.net.version, "%s", o.version);
    hc.net.disc_id = o.disc;
    hc.net.port = (uint16_t)o.port;
    hc.net.name = o.name;
    hc.net.local_seats = o.seats;
    hc.net.delay = o.delay;
    hc.net.drop_ms = o.drop_ms;
    hc.link = !strcmp(o.link, "wifi") ? MP5HUB_LINK_WIFI : !strcmp(o.link, "adhoc") ? MP5HUB_LINK_ADHOC : MP5HUB_LINK_UDP;
    Mp5netCallbacks cb;
    memset(&cb, 0, sizeof cb);
    cb.on_stall = on_stall;
    if (mp5hub_open(&hc, &cb) < 0) { printf("OPEN FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
    if (o.cancel_linking_ms >= 0) {
        /* Back during the bring-up (the NetCheck dialog): the hub must go to IDLE (through CLOSING when the radio is torn down) and say nothing wrong */
        uint64_t t = hdnet_now_us();
        while ((hdnet_now_us() - t) / 1000 < (uint64_t)o.cancel_linking_ms) { mp5hub_poll(); hdnet_sleep_us(1000); }
        int before = (int)mp5hub_phase();
        mp5hub_close();
        bool closing = mp5hub_closing();
        if (o.reopen_after_back) {
            /* open again at once, while the radio may still be closing: the hub must wait for the teardown, then come up (BROWSE) */
            int rc = mp5hub_open(&hc, &cb);
            if (!wait_for([] { return mp5hub_phase() == MP5HUB_BROWSE; }, 20000)) { printf("REOPEN FAILED %s rc=%d: %s\n", o.name, rc, mp5hub_why()); return 6; }
            printf("REOPENED %s closing_at_back=%d\n", o.name, closing ? 1 : 0);
            fflush(stdout);
            mp5hub_close();
            for (int i = 0; i < 3000 && mp5hub_phase() != MP5HUB_IDLE; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }
            return mp5hub_phase() == MP5HUB_IDLE ? 0 : 6;
        }
        t = hdnet_now_us();
        while (mp5hub_phase() != MP5HUB_IDLE && (hdnet_now_us() - t) < 5000000ull) { mp5hub_poll(); hdnet_sleep_us(1000); }
        printf("BACK %s from=%d closing=%d phase=%d\n", o.name, before, closing ? 1 : 0, (int)mp5hub_phase());
        fflush(stdout);
        return mp5hub_phase() == MP5HUB_IDLE ? 0 : 6;
    }
    if (!wait_for([] { return mp5hub_phase() == MP5HUB_BROWSE; }, 20000)) {
        if (o.expect_link_fail && mp5hub_phase() == MP5HUB_FAILED) {
            printf("LINK FAILED %s: %s | hint: %s\n", o.name, mp5hub_why(), mp5hub_nearby_hint());
            fflush(stdout);
            mp5hub_close();
            for (int i = 0; i < 3000 && mp5hub_phase() != MP5HUB_IDLE; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }
            printf("BACK %s phase=%d\n", o.name, (int)mp5hub_phase());
            fflush(stdout);
            return mp5hub_phase() == MP5HUB_IDLE ? 3 : 6;
        }
        printf("LINK FAILED %s: %s\n", o.name, mp5hub_why()); return 6;
    }
    if (o.nearby_checks) {
        if (strcmp(mp5hub_nearby_label(), "Nearby (beta)") != 0 || !strstr(mp5hub_nearby_note(), "not been tested between two consoles") || mp5hub_nearby_hint()[0]) {
            printf("NEARBY LABEL WRONG %s\n", o.name); return 6;
        }
        printf("LABEL %s: %s | %s\n", o.name, mp5hub_nearby_label(), mp5hub_nearby_note());
    }
    printf("LINK UP %s ip=%s\n", o.name, mp5hub_local_ip());
    fflush(stdout);

    uint8_t gw[1400];
    for (int i = 0; i < (int)sizeof gw; i++) gw[i] = (uint8_t)(i * 37 + (o.seed & 255));
    Mp5HubRules rules;
    memset(&rules, 0, sizeof rules);
    rules.mg_pack = 3; rules.mess_speed = 2; rules.mg_inst = 1; rules.mg_com = 1; rules.save_mode = 1; /* unlock_all is forced by the hub */

    if (o.expect_hint) {
        /* nobody else is there: after MP5HUB_HINT_MS the hub must give the hint, and Back must leave cleanly (IDLE) */
        if (host && mp5hub_host(o.passcode) != 0) { printf("HOST FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
        if (mp5hub_nearby_hint()[0]) { printf("HINT TOO EARLY %s\n", o.name); return 6; }
        uint64_t t = hdnet_now_us();
        while (!mp5hub_nearby_hint()[0] && (hdnet_now_us() - t) < 40000000ull) { mp5hub_poll(); hdnet_sleep_us(1000); }
        double dt = (double)(hdnet_now_us() - t) / 1e6;
        printf("HINT %s after %.1fs: %s\n", o.name, dt, mp5hub_nearby_hint());
        fflush(stdout);
        mp5hub_close();
        t = hdnet_now_us();
        while (mp5hub_phase() != MP5HUB_IDLE && (hdnet_now_us() - t) < 5000000ull) { mp5hub_poll(); hdnet_sleep_us(1000); }
        printf("BACK %s phase=%d hint=[%s]\n", o.name, (int)mp5hub_phase(), mp5hub_nearby_hint());
        fflush(stdout);
        return mp5hub_phase() == MP5HUB_IDLE ? 0 : 6;
    }
    if (host) {
        if (mp5hub_host(o.passcode) != 0) { printf("HOST FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
        if (mp5hub_sealed() != (o.passcode[0] != 0)) { printf("SEALED FLAG WRONG\n"); return 6; }
    } else {
        if (o.join_ip) {
            if (mp5hub_join_ip(o.join_ip, o.join_code) != 0) { printf("JOIN FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
        } else {
            Mp5HubEntry e[8];
            int found = -1, n = 0;
            if (!wait_for([&] {
                    n = mp5hub_list(e, 8);
                    for (int i = 0; i < n; i++) if (o.join_first || (o.find && !strcmp(e[i].name, o.find))) { found = i; return true; }
                    return false;
                }, o.lobby_wait_ms)) { printf("NO HOST FOUND %s\n", o.name); return 6; }
            printf("FOUND %s: '%s' %s consoles %d/%d seats %d\n", o.name, e[found].name, e[found].ip, e[found].consoles, e[found].max_consoles, e[found].seats_used);
            fflush(stdout);
            if (o.list_only) return 0;
            if (mp5hub_join_entry(found, o.join_code) != 0) { printf("JOIN FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
        }
    }

    uint32_t hashes[16] = {};
    int exit_code = 0;
    for (int round = 0; round < o.rounds; round++) {
        if (host) {
            if (round == 0 && o.watch_leave) {
                if (!wait_for([] { return mp5net_console_count() >= 2; }, o.lobby_wait_ms)) { printf("LOBBY TIMEOUT %s\n", o.name); return 6; }
                if (!wait_for([] { return mp5net_console_count() < 2; }, 8000)) { printf("LEAVE NOT SEEN %s\n", o.name); return 6; }
                printf("LEAVE SEEN %s\n", o.name);
                fflush(stdout);
            }
            if (round == 0 && o.host_leaves) {
                if (!wait_for([] { return mp5net_console_count() >= 2; }, o.lobby_wait_ms)) { printf("LOBBY TIMEOUT %s\n", o.name); return 6; }
                for (int i = 0; i < 200; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }
                mp5hub_leave_room();
                printf("HOST LEFT ROOM %s phase=%d\n", o.name, (int)mp5hub_phase());
                fflush(stdout);
                /* then open a fresh room and carry on normally */
                if (mp5hub_host(o.passcode) != 0) { printf("HOST FAILED %s: %s\n", o.name, mp5hub_why()); return 6; }
            }
            if (!wait_for([] { return mp5net_console_count() >= o.consoles; }, o.lobby_wait_ms)) { printf("LOBBY TIMEOUT %s (%d consoles)\n", o.name, mp5net_console_count()); return 6; }
            for (int i = 0; i < 200; i++) { mp5hub_poll(); hdnet_sleep_us(1000); } /* let the roster reach everybody */
            if (o.bad_block) { /* a host build that sends a block without unlock_all: every console must refuse it with a sentence */
                uint8_t bb[32];
                int bn = mp5hub_rules_build(&rules, NULL, 0, bb, sizeof bb);
                bb[5] = 0;
                int r2 = mp5net_host_start(o.seed, 1766000000ull, bb, bn);
                for (int i = 0; i < 3000; i++) { mp5net_poll(); hdnet_sleep_us(1000); } /* the engine only: the host's own hub would leave at once */
                printf("BAD BLOCK SENT %s rc=%d\n", o.name, r2);
                fflush(stdout);
                return r2 == 0 ? 0 : 6;
            }
            int rc = mp5hub_start(o.seed + (uint32_t)round * 7, 1766000000ull + (uint64_t)round, &rules, gw, (int)sizeof gw);
            if (rc != 0) { printf("START FAILED %s: %d %s\n", o.name, rc, mp5hub_why()); return 6; }
        } else {
            if (!wait_for([] { return mp5hub_phase() == MP5HUB_IN_ROOM || mp5hub_phase() == MP5HUB_READY || mp5hub_phase() == MP5HUB_BROWSE; }, 30000) ||
                mp5hub_phase() == MP5HUB_BROWSE) {
                if (o.expect_refused || mp5hub_phase() == MP5HUB_BROWSE) {
                    printf("REFUSED %s: %s\n", o.name, mp5hub_why());
                    fflush(stdout);
                    return o.expect_refused ? 3 : 6;
                }
                printf("JOIN TIMEOUT %s: %s\n", o.name, mp5hub_why());
                return 6;
            }
            if (o.expect_refused) { printf("NOT REFUSED %s\n", o.name); return 6; }
            if (round == 0 && o.leave_in_lobby) {
                for (int i = 0; i < 300; i++) { mp5hub_poll(); hdnet_sleep_us(1000); }
                mp5hub_leave_room();
                printf("LEFT %s phase=%d\n", o.name, (int)mp5hub_phase());
                fflush(stdout);
                return mp5hub_phase() == MP5HUB_BROWSE ? 0 : 6;
            }
            if (round == 0 && o.host_leaves) {
                /* the host will leave and open a new room: we must see "The host left the room." and be back in BROWSE, then join again */
                if (!wait_for([] { return mp5hub_phase() == MP5HUB_BROWSE; }, 15000)) { printf("HOST LEAVE NOT SEEN %s\n", o.name); return 6; }
                printf("ROOM CLOSED %s: %s\n", o.name, mp5hub_why());
                fflush(stdout);
                Mp5HubEntry e[8];
                int found = -1;
                if (!wait_for([&] { int n = mp5hub_list(e, 8); for (int i = 0; i < n; i++) if (!strcmp(e[i].name, o.find ? o.find : "")) { found = i; return true; } return false; }, 15000)) {
                    printf("NEW ROOM NOT FOUND %s\n", o.name); return 6;
                }
                if (mp5hub_join_entry(found, o.join_code) != 0) { printf("REJOIN FAILED %s\n", o.name); return 6; }
                if (!wait_for([] { return mp5hub_phase() == MP5HUB_IN_ROOM || mp5hub_phase() == MP5HUB_READY; }, 20000)) { printf("REJOIN TIMEOUT %s\n", o.name); return 6; }
            }
            if (!wait_for([] { return mp5hub_phase() == MP5HUB_READY; }, o.lobby_wait_ms + 20000)) { printf("START NOT SEEN %s: %s\n", o.name, mp5hub_why()); return 6; }
        }
        /* the verified rule block */
        const Mp5HubRules* rr = mp5hub_rules();
        int gl = 0;
        const uint8_t* g = mp5hub_gw(&gl);
        if (!rr || !rr->unlock_all || rr->mg_pack != 3 || rr->mess_speed != 2 || gl != (int)sizeof gw || memcmp(g, gw, sizeof gw) != 0) { printf("RULE BLOCK WRONG %s\n", o.name); return 6; }
        uint32_t h = 0;
        int code = 0;
        int rc = play_round(round, &h, &code);
        if (rc) return rc;
        hashes[round] = h;
        if (code) { exit_code = code; printf("END TEXT %s: %s\n", o.name, mp5hub_why()); break; }
        printf("ROUND %d %s hash=%08x\n", round, o.name, h);
        fflush(stdout);
        if (mp5hub_phase() != MP5HUB_ENDED) { printf("PHASE AFTER FINISH %d\n", (int)mp5hub_phase()); return 6; }
        if (round + 1 < o.rounds) {
            if (mp5hub_return_to_lobby() != 0) { printf("RETURN FAILED %s\n", o.name); return 6; }
        }
    }
    char line[400];
    int n = snprintf(line, sizeof line, "RESULT %s code=%d rounds=%d hashes=", o.name, exit_code, o.rounds);
    for (int r = 0; r < o.rounds && n < 360; r++) n += snprintf(line + n, sizeof line - (size_t)n, "%08x%s", hashes[r], r + 1 < o.rounds ? "," : "");
    printf("%s\n", line);
    fflush(stdout);
    if (o.out) { FILE* f = fopen(o.out, "w"); if (f) { fprintf(f, "%s\n", line); fclose(f); } }
    mp5hub_close();
    return exit_code;
}

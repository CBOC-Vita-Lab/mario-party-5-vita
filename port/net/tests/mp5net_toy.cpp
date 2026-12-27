/* mp5net toy game: a tiny deterministic 4-seat simulation driven through the REAL engine (mp5net_core.cpp + vendored UDP transport + auth).
 * One process = one console. Used by run_matrix.sh (2/3/4 consoles over loopback with HDNET_SIM loss / latency / jitter, kills, host kills,
 * version mismatch). The toy state is hashed every frame; the hash is the digest handed to mp5net_tick_checksum, so a divergence ends the
 * session with DESYNC and the per-frame logs (MP5NET_CK_LOG) can be compared across consoles.
 *
 * usage: mp5net_toy --role host|join --port P [--host 127.0.0.1:P0] [--consoles N] [--max-consoles M] [--seats K] [--frames F] [--name NAME]
 *        [--version V] [--fp HEX] [--disc HEX] [--drop-ms MS] [--delay D] [--die-at F] [--leave-at F] [--poke-at F] [--block-len N] [--seed S] [--out FILE]
 *        [--sim "delay=..,jitter=..,loss=.."] [--noauth] [--session-timeout-s S]
 * exit: 0 all frames played, 3 refused at join (INCOMPATIBLE: the sentence is printed), 4 the session ended early (reason printed),
 *       5 desync, 6 lobby/begin failure, 7 killed by --die-at (never returns). */
#include "mp5net.h"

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

/* the scripted pad of global seat s at frame f: a pure function, the same whichever console owns the seat */
Mp5Pad script_pad(uint32_t base, int s, int32_t f) {
    uint32_t r = mix(base, (uint32_t)s, (uint32_t)f / 3u); /* held for 3 frames like a human */
    Mp5Pad p;
    memset(&p, 0, sizeof p);
    if (r & 1) p.button = (uint16_t)(r >> 8);
    p.sx = (int8_t)((r >> 3) & 0x7f) - 40;
    p.sy = (int8_t)((r >> 11) & 0x7f) - 40;
    p.cx = (int8_t)((r >> 17) & 0x3f) - 16;
    p.lt = (uint8_t)(r >> 24);
    return p;
}

struct Toy {
    uint32_t rng;
    int32_t x[4], y[4];
    uint32_t score[4];
    uint8_t cpu[4];
    int32_t takeover_frame[4];
    uint32_t hash;
    int32_t total;   /* frames played in all epochs (a resync can find a console one boundary behind or ahead of the host: it takes the host's) */
};

uint32_t xs(uint32_t* s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }

void toy_step(Toy* t, int32_t f, const Mp5Pad pad[4], const uint8_t state[4]) {
    uint32_t h = 2166136261u;
    for (int s = 0; s < 4; s++) {
        Mp5Pad p = pad[s];
        if (state[s] == MP5NET_SEAT_TAKEOVER && !t->cpu[s]) { t->cpu[s] = 1; t->takeover_frame[s] = f; }
        if (state[s] != MP5NET_SEAT_HUMAN) { /* CPU: acts from the shared rng */
            uint32_t r = xs(&t->rng);
            p.button = (uint16_t)(r >> 4);
            p.sx = (int8_t)((r >> 3) & 0x3f) - 32;
            p.sy = (int8_t)((r >> 12) & 0x3f) - 32;
            p.lt = (uint8_t)(r >> 20);
            t->cpu[s] = state[s] == MP5NET_SEAT_TAKEOVER ? 1 : (t->cpu[s] | 1);
        } else if (t->cpu[s] && state[s] == MP5NET_SEAT_HUMAN) {
            /* a human seat that was CPU before can never come back in this engine: that would be a bug */
            t->cpu[s] = 2;
        }
        t->x[s] += p.sx / 8 + (p.cx / 16);
        t->y[s] += p.sy / 8;
        uint32_t r = xs(&t->rng);
        t->score[s] += (uint32_t)__builtin_popcount(p.button) * (r & 3) + p.lt;
        h = fnv(h, (uint32_t)t->x[s]); h = fnv(h, (uint32_t)t->y[s]); h = fnv(h, t->score[s]); h = fnv(h, t->cpu[s]);
    }
    h = fnv(h, t->rng);
    h = fnv(h, (uint32_t)f);
    t->hash = fnv(t->hash, h);
}

struct Opts {
    const char* role = "host";
    int port = 0;
    const char* host = "127.0.0.1:24590";
    int consoles = 2, max_consoles = 4, seats = 1, frames = 600, drop_ms = 3000, delay = 0;
    const char* name = "toy";
    const char* version = "1.0";
    uint32_t fp = 0x4d503501u, disc = 0x1234abcdu;
    int resync = 0, diverge_at = -1, diverge_at2 = -1, diverge_every = 0, boundary_every = 250;
    int die_ready_ms = -1, die_lobby_ms = -1, begin_delay_ms = 0, lobby_wait_ms = 0;
    int rejoin = 0, pause_at = -1, pause_ms = 0, pace_us = 0, linger_ms = 0, rstall_ms = 0, late = 0, behind_ms = 300;
    int die_at = -1, leave_at = -1, poke_at = -1, block_len = 1400, noauth = 0, timeout_s = 600;
    uint32_t seed = 0xC0FFEEu;
    const char* out = NULL;
    int verbose = 0;
};

int g_events_drop[4];
int g_stall_calls = 0;
int g_host_changes = 0;
int g_new_host = -1;

void on_event(int ev, int arg, void*) {
    if (ev == MP5NET_EV_PEER_DROPPED && arg >= 0 && arg < 4) g_events_drop[arg] = 1;
    if (ev == MP5NET_EV_HOST_CHANGED) { g_host_changes++; g_new_host = arg; }
}
void on_stall(int, void*) { g_stall_calls++; }

} // namespace

int main(int argc, char** argv) {
    Opts o;
    for (int i = 1; i < argc; i++) {
        auto is = [&](const char* k) { return strcmp(argv[i], k) == 0 && i + 1 < argc; };
        if (is("--role")) o.role = argv[++i];
        else if (is("--port")) o.port = atoi(argv[++i]);
        else if (is("--host")) o.host = argv[++i];
        else if (is("--consoles")) o.consoles = atoi(argv[++i]);
        else if (is("--max-consoles")) o.max_consoles = atoi(argv[++i]);
        else if (is("--seats")) o.seats = atoi(argv[++i]);
        else if (is("--frames")) o.frames = atoi(argv[++i]);
        else if (is("--name")) o.name = argv[++i];
        else if (is("--version")) o.version = argv[++i];
        else if (is("--fp")) o.fp = (uint32_t)strtoul(argv[++i], NULL, 16);
        else if (is("--disc")) o.disc = (uint32_t)strtoul(argv[++i], NULL, 16);
        else if (is("--drop-ms")) o.drop_ms = atoi(argv[++i]);
        else if (is("--delay")) o.delay = atoi(argv[++i]);
        else if (is("--die-at")) o.die_at = atoi(argv[++i]);
        else if (is("--leave-at")) o.leave_at = atoi(argv[++i]);
        else if (is("--poke-at")) o.poke_at = atoi(argv[++i]); /* flips one bit of this console's state: the digest check must end the session */
        else if (is("--resync")) o.resync = atoi(argv[++i]);              /* 1: a desync heals at the next turn boundary (toy boundary every --boundary-every frames) */
        else if (is("--diverge-at")) o.diverge_at = atoi(argv[++i]);      /* really change this console's toy state at that frame (not just the digest) */
        else if (is("--late")) o.late = atoi(argv[++i]);                  /* after it diverged this console reaches its next boundary that many frames later */
        else if (is("--behind-ms")) o.behind_ms = atoi(argv[++i]);        /* join waiting consoles at the boundary after this long (as the game does after 3 s) */
        else if (is("--diverge-at2")) o.diverge_at2 = atoi(argv[++i]);
        else if (is("--boundary-every")) o.boundary_every = atoi(argv[++i]);
        else if (is("--rejoin")) o.rejoin = atoi(argv[++i]);              /* 1: when the others drop this console, ask to come back at the next turn boundary */
        else if (is("--pause-at")) o.pause_at = atoi(argv[++i]);          /* stop calling the engine for --pause-ms at that toy frame (a console that lost its connection) */
        else if (is("--pause-ms")) o.pause_ms = atoi(argv[++i]);
        else if (is("--pace-us")) o.pace_us = atoi(argv[++i]);            /* sleep per frame (so the party lasts a few seconds) */
        else if (is("--linger-ms")) o.linger_ms = atoi(argv[++i]);        /* after the last frame keep answering the network this long (a party that has ended refuses a rejoin) */
        else if (is("--rejoin-stall-ms")) o.rstall_ms = atoi(argv[++i]);  /* after asking to rejoin, go silent this long (a second drop during the rejoin) */
        else if (is("--die-ready-ms")) o.die_ready_ms = atoi(argv[++i]);   /* SIGKILL this many ms after START was sent / received (the begin barrier) */
        else if (is("--die-lobby-ms")) o.die_lobby_ms = atoi(argv[++i]);   /* SIGKILL this many ms after the lobby was joined / opened (before START) */
        else if (is("--begin-delay-ms")) o.begin_delay_ms = atoi(argv[++i]); /* pump this long before calling mp5net_begin (a slow loader): the barrier stays open */
        else if (is("--lobby-wait-ms")) o.lobby_wait_ms = atoi(argv[++i]);  /* host: wait at least this long in the lobby before START */
        else if (is("--block-len")) o.block_len = atoi(argv[++i]);
        else if (is("--seed")) o.seed = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (is("--out")) o.out = argv[++i];
        else if (is("--sim")) setenv("HDNET_SIM", argv[++i], 1);
        else if (is("--session-timeout-s")) o.timeout_s = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--noauth")) o.noauth = 1;
        else if (!strcmp(argv[i], "-v")) o.verbose = 1;
        else { fprintf(stderr, "bad arg %s\n", argv[i]); return 2; }
    }
    bool host = strcmp(o.role, "host") == 0;
    if (host && !o.port) o.port = 24590;
    if (!o.port) o.port = 24591;
    if (o.noauth) setenv("MP5NET_NOAUTH", "1", 1);

    Mp5netConfig cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.fingerprint = o.fp;
    snprintf(cfg.version, sizeof cfg.version, "%s", o.version);
    cfg.disc_id = o.disc;
    cfg.port = (uint16_t)o.port;
    cfg.name = o.name;
    cfg.max_consoles = o.max_consoles;
    cfg.local_seats = o.seats;
    cfg.delay = o.delay;
    cfg.drop_ms = o.drop_ms;
    cfg.transport = HDNET_TX_UDP;
    Mp5netCallbacks cb;
    memset(&cb, 0, sizeof cb);
    cb.on_event = on_event;
    cb.on_stall = on_stall;
    cfg.transport = HDNET_TX_UDP;
    if (mp5net_init(&cfg, &cb) < 0) { fprintf(stderr, "%s: init failed\n", o.name); return 6; }

    uint64_t t0 = hdnet_now_us();
    uint8_t block[MP5NET_BLOCK_MAX];
    for (int i = 0; i < o.block_len; i++) block[i] = (uint8_t)(i * 37 + (o.seed & 255));

    if (host) {
        mp5net_host();
        while (mp5net_console_count() < o.consoles || (hdnet_now_us() - t0) / 1000 < (uint64_t)o.lobby_wait_ms) {
            mp5net_poll();
            if (o.die_lobby_ms >= 0 && (hdnet_now_us() - t0) / 1000 >= (uint64_t)o.die_lobby_ms && mp5net_console_count() >= o.consoles) { fflush(NULL); raise(SIGKILL); }
            if (hdnet_now_us() - t0 > 30000000ull) { fprintf(stderr, "%s: lobby timeout\n", o.name); return 6; }
            hdnet_sleep_us(1000);
        }
        for (int i = 0; i < 200; i++) { mp5net_poll(); hdnet_sleep_us(1000); } /* let the roster reach everybody (pumping, like a lobby frame loop) */
        int rc = mp5net_host_start(o.seed, 1766000000ull, block, o.block_len);
        if (rc < 0) { fprintf(stderr, "%s: host_start %d\n", o.name, rc); return 6; }
    } else {
        HdnetAddr a;
        unsigned b1, b2, b3, b4, p;
        if (sscanf(o.host, "%u.%u.%u.%u:%u", &b1, &b2, &b3, &b4, &p) != 5) return 2;
        a.ip = b1 << 24 | b2 << 16 | b3 << 8 | b4;
        a.port = (uint16_t)p;
        mp5net_join(&a);
        bool took_over = false;
        while (mp5net_state() != MP5NET_READY) {
            mp5net_poll();
            if (o.die_lobby_ms >= 0 && (hdnet_now_us() - t0) / 1000 >= (uint64_t)o.die_lobby_ms && mp5net_state() == MP5NET_LOBBY) { fflush(NULL); raise(SIGKILL); }
            if (mp5net_state() == MP5NET_HOSTING && !took_over) { /* the lobby host left and this console is the host now: it starts the party for the rest */
                if (mp5net_console_count() >= o.consoles - 1 && mp5net_console_count() >= 2) {
                    for (int i = 0; i < 200; i++) { mp5net_poll(); hdnet_sleep_us(1000); }
                    int rc = mp5net_host_start(o.seed, 1766000000ull, block, o.block_len);
                    if (rc < 0) { fprintf(stderr, "%s: host_start (took over) %d\n", o.name, rc); return 6; }
                    took_over = true;
                    fprintf(stderr, "%s: took over the lobby and started the party\n", o.name);
                }
            }
            if (mp5net_state() == MP5NET_ENDED) {
                printf("REFUSED %s: reason=%d text=\"%s\"\n", o.name, mp5net_end_reason(), mp5net_end_text());
                fflush(stdout);
                return mp5net_end_reason() == MP5NET_END_INCOMPATIBLE ? 3 : 6;
            }
            if (hdnet_now_us() - t0 > 30000000ull) { fprintf(stderr, "%s: join timeout\n", o.name); return 6; }
            hdnet_sleep_us(1000);
        }
        int bl = 0;
        const uint8_t* got = mp5net_block(&bl);
        if (bl != o.block_len || (bl && memcmp(got, block, (size_t)bl) != 0)) { printf("BLOCK MISMATCH %s len=%d\n", o.name, bl); return 6; }
    }
    if (o.die_ready_ms >= 0) { uint64_t t1 = hdnet_now_us(); while ((hdnet_now_us() - t1) / 1000 < (uint64_t)o.die_ready_ms) { mp5net_poll(); hdnet_sleep_us(1000); } fflush(NULL); raise(SIGKILL); }
    if (o.begin_delay_ms > 0) { uint64_t t1 = hdnet_now_us(); while ((hdnet_now_us() - t1) / 1000 < (uint64_t)o.begin_delay_ms) { mp5net_poll(); hdnet_sleep_us(1000); } }
    if (mp5net_begin() < 0) { fprintf(stderr, "%s: begin failed: %s\n", o.name, mp5net_end_text()); return 6; }

    Toy toy;
    memset(&toy, 0, sizeof toy);
    toy.rng = mp5net_seed() | 1;
    toy.hash = 2166136261u;
    for (int s = 0; s < 4; s++) toy.takeover_frame[s] = -1;
    { int bl; const uint8_t* b = mp5net_block(&bl); for (int i = 0; i < bl; i++) toy.hash = fnv(toy.hash, b[i]); }
    int first = mp5net_local_first_seat(), ns = mp5net_local_seats();
    int me = mp5net_my_slot();
    fprintf(stderr, "%s: console %d seats %d..%d\n", o.name, me, first, first + ns - 1);

    int exit_code = 0;
    int32_t played = 0, total = 0, resyncs = 0, last_resync_at = -1, rejoins = 0, rejoin_refused = 0, late_by = 0;
    if (o.resync) mp5net_resync_enable(true);
    for (int32_t f = 0; total < o.frames; f++, total++) {
        if (f == o.die_at) { fflush(NULL); raise(SIGKILL); }
        if (total == o.pause_at && o.pause_ms > 0) { fprintf(stderr, "%s: pausing %d ms at total frame %d\n", o.name, o.pause_ms, total); for (int ms = 0; ms < o.pause_ms; ms += 100) hdnet_sleep_us(100000u);   /* (nanosleep rejects more than a second) */ o.pause_at = -1; }
        if (o.pace_us > 0) hdnet_sleep_us((unsigned)o.pace_us);
        if (f == o.leave_at) { mp5net_leave(); printf("LEFT %s at %d\n", o.name, f); return 0; }
        Mp5Pad local[4], out[4];
        uint8_t st[4];
        if (o.resync && mp5net_resync_behind_ms() >= o.behind_ms) {   /* the others wait at the boundary and this console is not near it */
            uint8_t blob[4096]; int blen = 0; uint32_t nseed = 0;
            if (mp5net_resync_skip(blob, sizeof blob, &blen, &nseed) > 0 && blen == (int)sizeof toy) {
                memcpy(&toy, blob, sizeof toy); total = toy.total; toy.rng ^= nseed | 1; toy.hash ^= mp5net_resync_last_skip() * 0x9E3779B1u;  resyncs++; last_resync_at = total; late_by = 0;
                for (int s = 0; s < 4; s++) { int c = mp5net_seat_console(s); if (c >= 0 && (mp5net_rejoin_last_mask() >> c & 1)) { toy.cpu[s] = 0; toy.takeover_frame[s] = -1; } }
                f = -1;
                fprintf(stderr, "%s: SKIPPED to the boundary at total frame %d\n", o.name, total);
                continue;
            }
            if (mp5net_state() == MP5NET_ENDED) { exit_code = 4; break; }
        }
        memset(local, 0, sizeof local);
        for (int s = 0; s < ns; s++) local[s] = script_pad(o.seed, first + s, f);
        if (!mp5net_tick_begin(local, out, st)) {
            if (o.rejoin && mp5net_end_reason() == MP5NET_END_DROPPED && mp5net_rejoin_possible() && rejoins < 4) {   /* the others dropped this console: come back at the next turn boundary */
                uint8_t blob[4096]; int blen = 0; uint32_t nseed = 0;
                fprintf(stderr, "%s: dropped at total frame %d, asking to rejoin\n", o.name, total);
                if (mp5net_rejoin_begin() == 0) {
                    if (o.rstall_ms > 0) { { uint64_t t1 = hdnet_now_us(); while (hdnet_now_us() - t1 < 1500000ull) { mp5net_poll(); hdnet_sleep_us(1000); } }   /* the request and the host's answer go through first */
                        for (int ms = 0; ms < o.rstall_ms; ms += 100) hdnet_sleep_us(100000u); o.rstall_ms = 0; fprintf(stderr, "%s: was silent during the rejoin\n", o.name); }
                    int rc = mp5net_rejoin_boundary(blob, sizeof blob, &blen, &nseed);
                    if (rc > 0 && blen == (int)sizeof toy) {
                        memcpy(&toy, blob, sizeof toy);
                        total = toy.total;
                        toy.rng ^= nseed | 1; toy.hash ^= mp5net_resync_last_skip() * 0x9E3779B1u; 
                        rejoins++; resyncs++;
                        for (int s = 0; s < 4; s++) { int c = mp5net_seat_console(s); if (c >= 0 && (mp5net_rejoin_last_mask() >> c & 1)) { toy.cpu[s] = 0; toy.takeover_frame[s] = -1; } }
                        f = -1;
                        fprintf(stderr, "%s: REJOINED at total frame %d (blob %d bytes, seed %08x)\n", o.name, total, blen, nseed);
                        continue;
                    }
                    if (mp5net_end_reason() == MP5NET_END_REJOIN_REFUSED) { rejoin_refused = 1; printf("REJOIN REFUSED %s: %s\n", o.name, mp5net_end_text()); }
                }
            }
            exit_code = mp5net_end_reason() == MP5NET_END_DESYNC ? 5 : 4; break;
        }
        if (mp5net_frame() != f) { printf("FRAME MISMATCH %d vs %d\n", mp5net_frame(), f); return 6; }
        toy_step(&toy, f, out, st);
        if (f == o.poke_at) toy.hash ^= 1;
        if (total == o.diverge_at || total == o.diverge_at2) { toy.x[1] += 7; toy.score[2] ^= 0x55; late_by = o.late; fprintf(stderr, "%s: diverged my toy state at frame %d\n", o.name, total); }
        mp5net_tick_checksum(f, toy.hash);
        mp5net_tick_end();
        played = total + 1;
        if (o.resync && f > 0 && f >= late_by && (f - late_by) % o.boundary_every == 0 && f != late_by) {   /* the toy's turn boundary */
            uint8_t out[4096]; int olen = 0; uint32_t nseed = 0;
            toy.total = total;
            int rc = mp5net_resync_boundary(&toy, (int)sizeof toy, out, sizeof out, &olen, &nseed);
            if (rc < 0) { if (mp5net_state() == MP5NET_ENDED && o.rejoin && mp5net_end_reason() == MP5NET_END_DROPPED) continue;   /* dropped at the boundary: the next tick offers the rejoin, as in the game */
                          if (mp5net_state() == MP5NET_ENDED) { exit_code = 4; break; } if (mp5net_resync_fails() >= 2) { mp5net_resync_give_up(); exit_code = 5; break; } }
            else if (rc > 0) {
                if (olen != (int)sizeof toy) { printf("RESYNC BLOB SIZE %d\n", olen); return 6; }
                memcpy(&toy, out, sizeof toy);
                total = toy.total;
                toy.rng ^= nseed | 1; toy.hash ^= mp5net_resync_last_skip() * 0x9E3779B1u; 
                resyncs++; last_resync_at = total; late_by = 0;
                for (int s = 0; s < 4; s++) { int c = mp5net_seat_console(s); if (c >= 0 && (mp5net_rejoin_last_mask() >> c & 1)) { toy.cpu[s] = 0; toy.takeover_frame[s] = -1; } }   /* a console is back: its seats are human again */
                f = -1;   /* the next frame is frame 0 of the new epoch */
                fprintf(stderr, "%s: resynced at total frame %d (blob %d bytes, seed %08x)\n", o.name, total, olen, nseed);
            }
        }
        if ((uint64_t)(hdnet_now_us() - t0) > (uint64_t)o.timeout_s * 1000000ull) { fprintf(stderr, "%s: session timeout\n", o.name); exit_code = 4; break; }
        if (o.verbose && f % 1000 == 0) fprintf(stderr, "%s: frame %d\n", o.name, f);
    }
    int reason = mp5net_end_reason();
    char drops[160] = "";
    for (int c = 0; c < 4; c++) {
        int32_t df = mp5net_drop_frame(c);
        if (df >= 0) { char t[32]; snprintf(t, sizeof t, "%d@%d ", c, df); strcat(drops, t); }
    }
    char tk[160] = "";
    for (int s = 0; s < 4; s++) if (toy.takeover_frame[s] >= 0) { char t[32]; snprintf(t, sizeof t, "s%d@%d ", s, toy.takeover_frame[s]); strcat(tk, t); }
    Mp5netStats stt;
    mp5net_stats(&stt);
    if (exit_code == 0) mp5net_finish();
    if (o.linger_ms > 0) { uint64_t t1 = hdnet_now_us(); while ((hdnet_now_us() - t1) / 1000 < (uint64_t)o.linger_ms) { mp5net_poll(); hdnet_sleep_us(1000); } }
    char line[512];
    snprintf(line, sizeof line, "RESULT %s console=%d code=%d frames=%d hash=%08x end=%d drops=[%s] takeovers=[%s] acting=%d hostchg=%d delay=%d stalls=%u resent=%u resyncs=%d rejoins=%d refused=%d",
             o.name, me, exit_code, played, toy.hash, reason, drops, tk, mp5net_acting_host(), g_host_changes, stt.delay_frames, stt.stalls, stt.resent, resyncs, rejoins, rejoin_refused);
    printf("%s\n", line);
    if (exit_code) printf("END TEXT %s: %s\n", o.name, mp5net_end_text());
    fflush(stdout);
    if (o.out) { FILE* f = fopen(o.out, "w"); if (f) { fprintf(f, "%s\n", line); fclose(f); } }
    mp5net_shutdown();
    return exit_code;
}

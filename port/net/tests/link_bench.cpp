/* How a session feels on a given link: N consoles (one process each, forked here) drive the REAL engine at 60 Hz the way the game does: tick_begin, <work> ms of
 * game, then the next vblank of this console's own clock (own phase, own rate error).  A frame that is not ready in time shows the old picture for another vblank.
 *   link_bench --consoles N --seconds S --sim "delay=..,jitter=..,loss=.." [--delay D] [--work MS] [--port P] [--ppm N] [--change-at S --sim2 ...]
 * One line per console: frames per second, repeated pictures (all, and after the first 5 s), longest gap, input delay (mean, max), packets and bytes a second
 * (UDP payload as the engine counts it, and with 28 bytes of IP/UDP and the 25 bytes of the link's encryption). */
#include "mp5net.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
extern "C" uint64_t hdnet_now_us(void);
extern "C" void hdnet_sleep_us(unsigned us);
static void sleep_to(uint64_t t) { for (;;) { uint64_t n = hdnet_now_us(); if (n >= t) return; hdnet_sleep_us((unsigned)(t - n > 500000 ? 500000 : t - n)); } }
static double g_hitch, g_hevery = 10; /* a loading pause of the game: <hitch> ms every <hevery> s, on every console at the same lockstep frame */
static int console(int me, int n, int port, int seconds, double work, int delay, double ppm) {
    Mp5netConfig c; Mp5netCallbacks cb; char name[8];
    memset(&c, 0, sizeof c); memset(&cb, 0, sizeof cb); snprintf(name, sizeof name, "c%d", me);
    c.fingerprint = 0x4d503401u; snprintf(c.version, sizeof c.version, "1.0"); c.disc_id = 1; c.port = (uint16_t)(port + me); c.name = name; c.local_seats = 1; c.max_consoles = n;
    c.delay = delay; c.drop_ms = 20000;
    if (mp5net_init(&c, &cb) < 0) { printf("c%d init failed\n", me); return 1; }
    HdnetAddr h; h.ip = 0x7f000001; h.port = (uint16_t)port;
    if (me == 0) mp5net_host(); else { hdnet_sleep_us(300000 + 100000u * (unsigned)me); mp5net_join(&h); }
    uint64_t t0 = hdnet_now_us();
    while (mp5net_state() != MP5NET_READY) {
        mp5net_poll();
        if (me == 0 && mp5net_state() == MP5NET_HOSTING && mp5net_console_count() == n && hdnet_now_us() - t0 > 2000000ull) { char b[28] = {}; mp5net_host_start(1, 1, b, sizeof b); }
        if (hdnet_now_us() - t0 > 20000000ull || mp5net_state() == MP5NET_ENDED) { printf("c%d lobby failed\n", me); return 1; }
        hdnet_sleep_us(16000);
    }
    if (mp5net_begin() < 0) { printf("c%d begin failed\n", me); return 1; }
    const double T = 1e6 / 60.0 * (1.0 + ppm * (me - (n - 1) / 2.0) * 1e-6);
    double vb = (double)hdnet_now_us() + T * 0.37 * me;
    uint64_t start = hdnet_now_us(), last = 0, b0 = 0; double gapmax = 0, dsum = 0; int dmax = 0, rep = 0, rep5 = 0, frames = 0, f5 = 0, longn = 0; uint32_t st0 = 0;
    long gaps[8] = {}; Mp5netStats fin; memset(&fin, 0, sizeof fin);
    while (hdnet_now_us() - start < (uint64_t)(seconds + 2) * 1000000ull) {
        Mp5Pad l[4], o[4]; uint8_t s[4];
        memset(l, 0, sizeof l); l[0].button = (uint16_t)((frames / 7 * 37 + me) & 0xf00); l[0].sx = (int8_t)((frames * 3) % 100 - 50);
        if (frames % 40 < 20) memset(l, 0, sizeof l);
        if (!mp5net_tick_begin(l, o, s)) { printf("c%d ended: %s\n", me, mp5net_end_text()); return 1; }
        hdnet_sleep_us((unsigned)(work * 1000));
        if (g_hitch > 0 && frames % (int)(g_hevery * 60) == 200) { uint64_t e = hdnet_now_us() + (uint64_t)((g_hitch + 40 * me) * 1000); sleep_to(e); }
        uint32_t ck = 2166136261u; for (int i = 0; i < 4; i++) { ck = (ck ^ o[i].button) * 16777619u; ck = (ck ^ (uint8_t)o[i].sx) * 16777619u; }
        mp5net_tick_checksum(mp5net_frame(), ck);
        mp5net_tick_end();
        double now = (double)hdnet_now_us(); int k = 0;
        while (vb <= now) vb += T, k++;          /* vblanks that passed */
        sleep_to((uint64_t)vb); uint64_t v = (uint64_t)vb; vb += T;
        bool late5 = v - start > 5000000ull && v - start < (uint64_t)seconds * 1000000ull; if (v - start >= (uint64_t)seconds * 1000000ull && !fin.frame) mp5net_stats(&fin);
        if (last) { int miss = (int)((double)(v - last) / T + 0.5) - 1; if (miss > 0) { rep += miss; if (late5) rep5 += miss, longn += miss > 1, gaps[miss > 7 ? 7 : miss]++; } double g = (double)(v - last) / 1000; if (late5 && g > gapmax) gapmax = g; }
        last = v; frames++; if (late5) f5++;
        Mp5netStats st; mp5net_stats(&st); if (late5) { if (!b0) { b0 = 1; } dsum += st.delay_frames; if (st.delay_frames > dmax) dmax = st.delay_frames; }
    }
    Mp5netStats st = fin; double secs = seconds - 5.0; 
    printf("c%d fps %.1f repeats %.2f/s (1:%ld 2:%ld 3:%ld 4+:%ld) longest %.0f ms delay mean %.1f max %d rtt %d jit %d loss %d desyncs %u\n", me, f5 / secs, rep5 / secs, gaps[1], gaps[2], gaps[3],
           gaps[4] + gaps[5] + gaps[6] + gaps[7], gapmax, dsum / (f5 ? f5 : 1), dmax, st.rtt_ms, st.jitter_ms, st.loss_permille, (unsigned)st.desyncs);
    fflush(stdout); hdnet_sleep_us(200000); mp5net_finish(); (void)rep;
    return st.desyncs != 0;
}
int main(int argc, char** argv) {
    int n = 2, sec = 30, port = 26200, delay = 0; double work = 9, ppm = 0; const char* sim = ""; const char* sim1 = NULL; /* the other consoles' sending side, if it differs */
    for (int i = 1; i + 1 < argc; i += 2) {
        const char *k = argv[i], *v = argv[i + 1];
        if (!strcmp(k, "--consoles")) n = atoi(v); else if (!strcmp(k, "--seconds")) sec = atoi(v); else if (!strcmp(k, "--sim")) sim = v; else if (!strcmp(k, "--sim1")) sim1 = v; else if (!strcmp(k, "--delay")) delay = atoi(v);
        else if (!strcmp(k, "--work")) work = atof(v); else if (!strcmp(k, "--port")) port = atoi(v); else if (!strcmp(k, "--ppm")) ppm = atof(v); else if (!strcmp(k, "--hitch")) g_hitch = atof(v); else if (!strcmp(k, "--hitch-every")) g_hevery = atof(v); else { fprintf(stderr, "bad arg %s\n", k); return 2; }
    }
    for (int i = 0; i < n; i++) if (!fork()) { char b[200]; if (i && sim1) sim = sim1; if (*sim) { snprintf(b, sizeof b, "%s,seed=%d", sim, i + 3); setenv("HDNET_SIM", b, 1); } freopen("/dev/null", "w", stderr); _exit(console(i, n, port, sec, work, delay, ppm)); }
    int bad = 0, s; while (wait(&s) > 0) if (s) bad = 1;
    return bad;
}

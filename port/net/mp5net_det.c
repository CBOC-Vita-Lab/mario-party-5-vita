/* MP5 multiplayer: session determinism (mp-design.md 2.1 D1-D5, D11, D12 and 2.2 steps 3-4).
 *
 * mp5net_det_enter(seed, epoch, hist_ovl) is called on every console on the same lockstep frame (the begin barrier of the session engine).
 * It makes the states that differ per console after boot identical:
 *   D1  frand's seed            -> frand_port_seed_set (src/game/frand.c, TARGET_PC)
 *   D2  rand8's rnd_seed        -> set here
 *   D3/D5 OSGetTime/OSGetTick   -> the session clock (runtime/os_host.c): epoch + retraces since begin, so the 16 CRandom::setSeed(OSGetTick())
 *       sites in the C++ minigames read the same value on every console; no game edit
 *   D4  MusyX sndRand last_rnd  -> set here; all sounds stopped (HuAudAllStop)
 *   D11 soft reset              -> mp5net_det_active() is read by HuSoftResetCountCheck (src/game/sreset.c, TARGET_PC)
 *   D12 overlay history         -> history restarted at {hist_ovl} (pass < 0 to leave it alone)
 *   and GlobalCounter (frames since boot; m519 uses GlobalCounter % 3 for game logic) -> 0
 * mp5net_det_leave() ends the session clock (time continues without a jump) and soft reset works again.
 *
 * Offline play is untouched: nothing here runs unless a session (or the test env below) calls enter.
 *
 * Host test entry (mp5net_det_frame is called once per frame from PortFrameEnd):
 *   MP5_NET_DET=<seed>          enable (decimal or 0x..)
 *   MP5_NET_DET_AT=frame:N|ovl:NAME   when to enter (default frame:1; ovl: the first frame the game reports overlay NAME, e.g. ovl:mdparty)
 *   MP5_NET_DET_EPOCH=<n>       session epoch in OS ticks (default: 2026-01-01, the virtual clock's base)
 *   MP5_NET_DET_LEN=<n>         leave after n frames (default: stay)
 *   MP5_NET_DET_LOG=<file>      per-frame line "F rel ovl stat counter frand rnd8 last_rnd" and one "T" line per OSGetTick read while in session
 *                               (value + overlay + frame since entry: the CRandom seeds); two runs must give identical files
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin.h>
#include "game/object.h"
#include "game/main.h"
#include "game/audio.h"
#include "port/test_env.h"

extern void frand_port_seed_set(u32 seed);
extern u32 frand_port_seed_get(void);
extern s32 rnd_seed;
extern u32 last_rnd;                      /* MusyX sndRand state (third_party/musyx snd_service.c, MUSY_TARGET_PC) */
extern void host_session_clock_begin(OSTime epoch);
extern void host_session_clock_end(void);
extern void host_session_clock_restart(OSTime epoch, u32 plus);
extern void host_set_tick_hook(void (*hook)(OSTick));
extern long long host_frame(void);
extern const char *host_ovl_current(void);
extern void host_log(const char *fmt, ...);

static int s_active;
static long long s_entry_retrace;
static u32 s_seed;
static OSTime s_epoch;
static FILE *s_log;

int mp5net_det_active(void) { return s_active; }

/* splitmix-style: one session seed -> independent words for each generator */
static u32 mix(u32 seed, u32 k) {
    u32 z = seed + k * 0x9E3779B9u;
    z = (z ^ (z >> 16)) * 0x85EBCA6Bu;
    z = (z ^ (z >> 13)) * 0xC2B2AE35u;
    return z ^ (z >> 16);
}

static void tick_hook(OSTick t) {
    static int n;
    if (!s_log || !s_active || n >= 4000) return;
    n++;
    fprintf(s_log, "T %lld %s %08x\n", host_frame() - s_entry_retrace, host_ovl_current(), (unsigned)t);
}

void mp5net_det_enter(u32 seed, OSTime epoch, int hist_ovl) {
    s_seed = seed;
    s_entry_retrace = host_frame();
    frand_port_seed_set(mix(seed, 1) & 0x7FFFFFFF);
    rnd_seed = (s32)(mix(seed, 2) & 0x7FFFFFFF);
    last_rnd = mix(seed, 3) | 1;
    GlobalCounter = 0;
    HuAudAllStop();
    if (hist_ovl >= 0) {
        omovlhisidx = 0;
        omOvlHisChg(0, (OMOVL)hist_ovl, 0, 0);
    }
    host_session_clock_begin(epoch);
    s_epoch = epoch;
    s_active = 1;
    host_set_tick_hook(tick_hook);
    host_log("mp5net_det: session entered, seed %08x epoch %lld", (unsigned)seed, (long long)epoch);
}

/* A turn-boundary resync (M5-2): the same generators as at the begin, reseeded from the agreed new seed.  The session clock starts again too: it counts retraces, and
 * a console that was away has fewer of them (m522 and eight more minigames seed their random numbers with OSGetTick).  The overlay history is left alone. */
void mp5net_det_resync(u32 seed) {
    if (!s_active) return;
    s_seed = seed;
    frand_port_seed_set(mix(seed, 1) & 0x7FFFFFFF);
    rnd_seed = (s32)(mix(seed, 2) & 0x7FFFFFFF);
    last_rnd = mix(seed, 3) | 1;
    GlobalCounter = 0;
    host_session_clock_restart(s_epoch, seed & 0xFFFFu);
    host_log("mp5net_det: resync reseed %08x", (unsigned)seed);
}

void mp5net_det_leave(void) {
    if (!s_active) return;
    s_active = 0;
    host_session_clock_end();
    host_set_tick_hook(NULL);
    host_log("mp5net_det: session left");
}

/* ---- host test driver ---- */
void mp5net_det_frame(long long frame) {
    static int init, enabled, at_ovl, done;
    static long long at_frame = 1, len;
    static char ovl[64];
    static u32 seed;
    static OSTime epoch;
    if (!init) {
        init = 1;
        const char *e = MP5_TEST_ENV("MP5_NET_DET");
        if (e && *e) {
            enabled = 1;
            seed = (u32)strtoul(e, NULL, 0);
            const char *a = MP5_TEST_ENV("MP5_NET_DET_AT");
            if (a && !strncmp(a, "ovl:", 4)) { at_ovl = 1; snprintf(ovl, sizeof ovl, "%s", a + 4); }
            else if (a && !strncmp(a, "frame:", 6)) at_frame = atoll(a + 6);
            const char *p = MP5_TEST_ENV("MP5_NET_DET_EPOCH");
            epoch = p ? (OSTime)strtoull(p, NULL, 0) : (OSTime)(1767225600LL - 946684800LL) * (OSTime)OS_TIMER_CLOCK;
            const char *l = MP5_TEST_ENV("MP5_NET_DET_LEN");
            len = l ? atoll(l) : 0;
            const char *f = MP5_TEST_ENV("MP5_NET_DET_LOG");
            if (f && *f) { s_log = fopen(f, "w"); if (s_log) setvbuf(s_log, NULL, _IOLBF, 0); }
        }
    }
    if (!enabled || done) return;
    if (!s_active) {
        if (at_ovl ? !strcmp(host_ovl_current(), ovl) : frame >= at_frame) mp5net_det_enter(seed, epoch, -1);
        return;
    }
    long long rel = host_frame() - s_entry_retrace;
    if (s_log) {
        fprintf(s_log, "F %lld %s %d %u %08x %08x %08x\n", rel, host_ovl_current(), (int)omovlstat, (unsigned)GlobalCounter,
                (unsigned)frand_port_seed_get(), (unsigned)rnd_seed, (unsigned)last_rnd);
    }
    if (len && rel >= len) {
        mp5net_det_leave();
        done = 1;
        if (s_log) { fflush(s_log); }
    }
}

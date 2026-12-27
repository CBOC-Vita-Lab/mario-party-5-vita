/* MP5 native port: the audio mixer pump and sinks. See port_audio.h. */
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "musyx/musyx.h"
#include "musyx/pc.h"
#include "port_audio.h"

#ifdef __vita__
#include <stdatomic.h>
#include <psp2/kernel/threadmgr.h>
#include "vita_cores.h"
#include "vita_fpu.h"
#include "vita_options.h"
#include "../include/port/perfwait.h"
#else
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#endif

/* ---- AI DMA emulation (ai_host.c) ---------------------------------------------------------------------------------- */
extern void port_ai_tick(int16_t *pcm, uint32_t frames); /* mixes a user DMA buffer (THP) in, then runs the DMA callback */

/* ---- sinks ---------------------------------------------------------------------------------------------------------- */
static int null_open(void *u, uint32_t r, uint32_t c) { (void)u; (void)r; (void)c; return 0; }
static void null_write(void *u, const int16_t *p, uint32_t f) { (void)u; (void)p; (void)f; }
static void null_close(void *u) { (void)u; }
const port_audio_sink port_audio_sink_null = { "null", null_open, null_write, null_close, NULL };

typedef struct {
    FILE *f;
    char path[512];
    uint32_t rate, channels;
    uint64_t bytes;
} wav_state;
static wav_state s_wav;

static void put32(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static void put16(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; }

static void wav_header(wav_state *w, uint8_t h[44])
{
    uint32_t data = (uint32_t)(w->bytes > 0xFFFFFFD0u ? 0xFFFFFFD0u : w->bytes);
    memcpy(h, "RIFF", 4);
    put32(h + 4, 36 + data);
    memcpy(h + 8, "WAVEfmt ", 8);
    put32(h + 16, 16);
    put16(h + 20, 1); /* PCM */
    put16(h + 22, w->channels);
    put32(h + 24, w->rate);
    put32(h + 28, w->rate * w->channels * 2);
    put16(h + 32, w->channels * 2);
    put16(h + 34, 16);
    memcpy(h + 36, "data", 4);
    put32(h + 40, data);
}
static int wav_open(void *u, uint32_t rate, uint32_t channels)
{
    wav_state *w = &s_wav;
    uint8_t h[44];
    const char *path = u ? (const char *)u : "mp5_audio.wav";
    snprintf(w->path, sizeof(w->path), "%s", path);
    w->f = fopen(w->path, "wb");
    if (!w->f) {
        fprintf(stderr, "port_audio: cannot open %s\n", w->path);
        return -1;
    }
    w->rate = rate;
    w->channels = channels;
    w->bytes = 0;
    wav_header(w, h);
    fwrite(h, 1, 44, w->f);
    return 0;
}
static void wav_write(void *u, const int16_t *pcm, uint32_t frames)
{
    wav_state *w = &s_wav;
    (void)u;
    if (!w->f) return;
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#error "WAV sink assumes a little-endian host"
#endif
    fwrite(pcm, 2 * w->channels, frames, w->f);
    w->bytes += (uint64_t)frames * w->channels * 2;
}
static void wav_close(void *u)
{
    wav_state *w = &s_wav;
    uint8_t h[44];
    (void)u;
    if (!w->f) return;
    wav_header(w, h);
    fseek(w->f, 0, SEEK_SET);
    fwrite(h, 1, 44, w->f);
    fclose(w->f);
    w->f = NULL;
}
#ifndef __vita__
/* MP5_AUDIO_REALTIME=1 (tests): the WAV sink behaves like a device that plays 32000 frames per wall-clock second.  When the frames written
 * fall behind the clock, that is an underrun: the gap is written as silence, counted, and printed at close. */
static struct {
    uint64_t t0, written, gap_frames;
    unsigned gaps;
} s_rt;
#define RT_AHEAD 1440 /* 45 ms kept queued */
static uint64_t rt_now_frames(void)
{
    struct timespec t;
    uint64_t ns;
    clock_gettime(CLOCK_MONOTONIC, &t);
    ns = (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
    if (!s_rt.t0) s_rt.t0 = ns;
    return (ns - s_rt.t0) / 31250u; /* 32 kHz */
}
static void rt_catch_up(void)
{
    static const int16_t zero[2 * 160];
    uint64_t now = rt_now_frames();
    if (now <= s_rt.written) return;
    if (s_rt.written) {
        s_rt.gaps++;
        s_rt.gap_frames += now - s_rt.written;
    }
    while (s_rt.written < now) {
        uint32_t n = now - s_rt.written > 160 ? 160u : (uint32_t)(now - s_rt.written);
        wav_write(NULL, zero, n);
        s_rt.written += n;
    }
}
static void rt_write(void *u, const int16_t *pcm, uint32_t frames)
{
    rt_catch_up();
    wav_write(u, pcm, frames);
    s_rt.written += frames;
}
static uint32_t rt_want(void *u)
{
    uint64_t now, queued;
    (void)u;
    now = rt_now_frames();
    queued = s_rt.written > now ? s_rt.written - now : 0;
    return queued + 160 <= RT_AHEAD ? (uint32_t)(RT_AHEAD - queued) : 0;
}
static void rt_close(void *u)
{
    fprintf(stderr, "AUDIO_RT underruns=%u gap_ms=%llu\n", s_rt.gaps, (unsigned long long)(s_rt.gap_frames / 32));
    wav_close(u);
}
#endif
port_audio_sink port_audio_sink_wav(const char *path)
{
    port_audio_sink s = { "wav", wav_open, wav_write, wav_close, (void *)path, NULL };
#ifndef __vita__
    const char *rt = MP5_TEST_ENV("MP5_AUDIO_REALTIME");
    if (rt && *rt == '1') {
        s.write = rt_write;
        s.close = rt_close;
        s.want = rt_want;
    }
#endif
    return s;
}

/* ---- mixer ------------------------------------------------------------------------------------------------------------ */
static port_audio_sink s_sink;
static int s_sink_set, s_init, s_sink_open, s_atexit;
static uint64_t s_frames_total;
static uint32_t s_frame_no;
static int s_peak_last, s_peak_total;
static int s_audio_kicked_this_frame;
static int s_free_capable;            /* free running wanted and possible (fixed at init) */
static volatile int s_lockstep;       /* network session: mix per tick (changed under the audio lock) */

static void cycle(void);

int port_audio_free_running(void) { return s_free_capable && !s_lockstep; }

/* free running: mix until the sink is full */
static void free_fill(void)
{
    int n;
    for (n = 0; n < 24; n++) {
        if (!port_audio_free_running() || !s_sink.want(s_sink.user)) return;
        port_audio_lock();
        if (port_audio_free_running()) cycle();
        port_audio_unlock();
    }
}

#ifndef __vita__
static pthread_t s_host_thread;
static volatile int s_host_thread_run, s_host_thread_tid_set;
static __thread int t_mix_thread;
static void *host_mix_thread(void *arg)
{
    (void)arg;
    t_mix_thread = 1;
    while (s_host_thread_run) {
        free_fill();
        usleep(3000);
    }
    return NULL;
}
#endif

#ifdef __vita__
static int s_async;
static SceUID s_mix_thread = -1;
static SceUID s_mix_start_sema = -1;
static SceUID s_mix_done_sema = -1;
static uint32_t s_job_cycles;
/* 0 = idle, 1 = worker running, 2 = worker running and joiner waiting on s_mix_done_sema */
static _Atomic int s_mix_inflight;
static _Atomic int s_mix_stop;

/* MP5_AUDIO_MIX_YIELD=1 (default 0): the mixer shares cores 1 and 2 with the renderer's back end and front end and used to stop whichever it woke on. The ring holds 45 ms of
 * sound, so with this on it runs at THEIR priority while the ring is well filled: it takes a core that is idle and never interrupts one that is drawing (nor is it
 * interrupted, so it cannot be left holding the audio lock the game waits for). When the output thread sees the ring half empty, it gives the mixer its high
 * priority back until the ring is full again. */
static int s_mix_yield;
static _Atomic int s_mix_urgent = 1;
#define MIX_PRIO_SHARED 0x9F   /* what the renderer's threads run at (the log: "affinity ..., priority 0x9F") */
void port_audio_mix_urgent(void)
{
    if (s_mix_yield && s_mix_thread >= 0 && !atomic_exchange_explicit(&s_mix_urgent, 1, memory_order_acq_rel))
        sceKernelChangeThreadPriority(s_mix_thread, melee_cores_priority(MELEE_ROLE_AUDIO_MIX));
}
static void mix_relax(void)
{
    if (!s_mix_yield || !port_audio_free_running()) return;
    if (atomic_exchange_explicit(&s_mix_urgent, 0, memory_order_acq_rel)) sceKernelChangeThreadPriority(0, MIX_PRIO_SHARED);
}

static int audio_mix_thread(SceSize args, void *argp)
{
    (void)args;
    (void)argp;
    melee_fpu_thread_init();
    {
        int m = melee_cores_place_self(MELEE_ROLE_AUDIO_MIX);
        if (!m) sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_AUDIO_MIX));
    }
    for (;;) {
        SceUInt us = 3000u;   /* free running: poll the sink's level */
        const int rc = sceKernelWaitSema(s_mix_start_sema, 1, s_free_capable ? &us : NULL);
        if (atomic_load_explicit(&s_mix_stop, memory_order_acquire)) break;
        if (rc >= 0 && atomic_load_explicit(&s_mix_inflight, memory_order_acquire)) {   /* a lockstep job */
            uint32_t c = s_job_cycles;
            while (c--) cycle();
            if (atomic_exchange_explicit(&s_mix_inflight, 0, memory_order_acq_rel) == 2) {
                sceKernelSignalSema(s_mix_done_sema, 1);
            }
        }
        if (s_free_capable) { free_fill(); mix_relax(); }
    }
    return 0;
}
#endif

/* The DVD layer must not run completion callbacks on the audio threads (msmstream polls DVD status from them). */
int port_audio_on_mix_thread(void)
{
    if (port_audio_on_stream_thread()) return 1;
#ifdef __vita__
    return s_mix_thread >= 0 && sceKernelGetThreadId() == s_mix_thread;
#else
    return t_mix_thread;
#endif
}

void port_audio_set_lockstep(int on)
{
    if (!s_free_capable || s_lockstep == !!on) return;
    port_audio_lock();
    s_lockstep = !!on;
    port_audio_unlock();
#ifdef __vita__
    port_audio_mix_urgent();
#endif
    if (on) port_audio_stream_flush();   /* every posted stream read is finished before the session's sound starts */
}

void port_audio_wait_frame(void)
{
    if (!port_audio_free_running()) {
        port_audio_frame();
        return;
    }
#ifdef __vita__
    sceKernelDelayThread(16667u);
#else
    usleep(16667u);
#endif
}

void port_audio_set_sink(const port_audio_sink *sink)
{
    if (sink) {
        s_sink = *sink;
        s_sink_set = 1;
    }
}

int port_audio_is_init(void) { return s_init; }

void port_audio_init(void)
{
    SND_PC_CONFIG cfg = { PORT_AUDIO_RATE, PORT_AUDIO_CHANNELS };
    if (s_init) return;
    if (!s_sink_set) {
        const char *dump = MP5_TEST_ENV("MP5_AUDIO_DUMP");
        if (dump && *dump) {
            static char path[512];
            snprintf(path, sizeof(path), "%s", dump);
            s_sink = port_audio_sink_wav(path);
        } else {
            s_sink = port_audio_sink_null;
        }
        s_sink_set = 1;
    }
    if (!sndPCConfigure(&cfg)) {
        fprintf(stderr, "port_audio: sndPCConfigure(%u Hz, %u ch) failed\n", cfg.mixRate, cfg.channels);
    }
    s_sink_open = s_sink.open ? (s_sink.open(s_sink.user, PORT_AUDIO_RATE, PORT_AUDIO_CHANNELS) == 0) : 1;
    s_frames_total = 0;
    s_frame_no = 0;
    s_peak_last = s_peak_total = 0;
    s_audio_kicked_this_frame = 0;
    /* before sndInit (AIInit comes first): MusyX takes the audio lock where the console disabled interrupts */
    port_audio_lock_init();
    sndPCSetSynchronization(port_audio_lock, port_audio_unlock);
    s_lockstep = 0;
#ifdef __vita__
    s_async = melee_cfg_int("MP5_AUDIO_ASYNC", 1) != 0;
    s_mix_yield = melee_cfg_int("MP5_AUDIO_MIX_YIELD", 0) != 0;
    s_free_capable = s_async && s_sink_open && s_sink.want && melee_cfg_int("MP5_AUDIO_THREAD", 1) != 0;
    if (s_free_capable) port_audio_stream_start();
    atomic_store_explicit(&s_mix_inflight, 0, memory_order_relaxed);
    atomic_store_explicit(&s_mix_stop, 0, memory_order_relaxed);
    if (s_async) {
        s_mix_start_sema = sceKernelCreateSema("mp5_amix_go", 0, 0, 1, NULL);
        s_mix_done_sema = sceKernelCreateSema("mp5_amix_done", 0, 0, 1, NULL);
        if (s_mix_start_sema >= 0 && s_mix_done_sema >= 0) {
            s_mix_thread = sceKernelCreateThread("mp5_audio_mix", audio_mix_thread,
                                                 melee_cores_priority(MELEE_ROLE_AUDIO_MIX), 0x10000, 0,
                                                 melee_cores_mask(MELEE_ROLE_AUDIO_MIX), NULL);
            if (s_mix_thread >= 0 && sceKernelStartThread(s_mix_thread, 0, NULL) < 0) {
                sceKernelDeleteThread(s_mix_thread);
                s_mix_thread = -1;
            }
        }
        if (s_mix_thread < 0) {
            if (s_mix_start_sema >= 0) { sceKernelDeleteSema(s_mix_start_sema); s_mix_start_sema = -1; }
            if (s_mix_done_sema >= 0) { sceKernelDeleteSema(s_mix_done_sema); s_mix_done_sema = -1; }
            s_async = 0;
            s_free_capable = 0;
        }
    }
#else
    {
        const char *rt = MP5_TEST_ENV("MP5_AUDIO_REALTIME");
        const char *th = MP5_TEST_ENV("MP5_AUDIO_THREAD");
        s_free_capable = rt && *rt == '1' && s_sink_open && s_sink.want && !(th && *th == '0');
        if (s_free_capable) {
            port_audio_stream_start();
            s_host_thread_run = 1;
            if (pthread_create(&s_host_thread, NULL, host_mix_thread, NULL) != 0) s_host_thread_run = s_free_capable = 0;
        }
    }
#endif
    s_init = 1;
    if (!s_atexit) {
        atexit(port_audio_shutdown);
        s_atexit = 1;
    }
}

void port_audio_shutdown(void)
{
    if (!s_init) return;
    if (port_audio_on_mix_thread() || port_audio_lock_held()) return;   /* exit() from inside the mixer: joining would never end */
    port_audio_frame_join();
#ifdef __vita__
    if (s_mix_thread >= 0) {
        atomic_store_explicit(&s_mix_stop, 1, memory_order_release);
        sceKernelSignalSema(s_mix_start_sema, 1);
        sceKernelWaitThreadEnd(s_mix_thread, NULL, NULL);
        sceKernelDeleteThread(s_mix_thread);
        s_mix_thread = -1;
    }
    if (s_mix_start_sema >= 0) { sceKernelDeleteSema(s_mix_start_sema); s_mix_start_sema = -1; }
    if (s_mix_done_sema >= 0) { sceKernelDeleteSema(s_mix_done_sema); s_mix_done_sema = -1; }
    s_async = 0;
#else
    if (s_host_thread_run) {
        s_host_thread_run = 0;
        pthread_join(s_host_thread, NULL);
    }
#endif
    port_audio_stream_stop();
    s_free_capable = 0;
    s_audio_kicked_this_frame = 0;
    if (s_sink_open && s_sink.close) s_sink.close(s_sink.user);
    s_sink_open = 0;
    s_init = 0;
}

/* tk_audio: MP5_AUDIO_STATS=1 prints, at exit, the mix cost per cycle and an FNV-1a hash of every PCM byte the mixer produced (the bit-exactness check
 * for mixer optimisations: same hash before and after).  Host only; the Vita build does not compile it. */
#if !defined(__vita__)
#include <time.h>
static int s_stats = -1;
static uint64_t s_hash = 14695981039346656037ull, s_ns_total, s_ns_max, s_ncyc;
static uint64_t s_ns_hist[8];
static uint64_t now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000000ull + t.tv_nsec; }
static void stats_report(void)
{
    if (s_stats > 0 && s_ncyc)
        fprintf(stderr, "AUDIO_STATS cycles=%llu pcm_fnv=%016llx mix_us_avg=%.2f mix_us_max=%.1f per_60hz_frame_us=%.1f\n", (unsigned long long)s_ncyc,
                (unsigned long long)s_hash, s_ns_total / 1000.0 / s_ncyc, s_ns_max / 1000.0, s_ns_total / 1000.0 / s_ncyc * 200.0 / 60.0);
}
#endif

static void cycle(void)
{
    int16_t pcm[PORT_AUDIO_CYCLE_FRAMES * PORT_AUDIO_CHANNELS];
#if !defined(__vita__)
    int i, peak = 0;
    uint64_t t0 = 0;
    if (s_stats < 0) { const char *e = MP5_TEST_ENV("MP5_AUDIO_STATS"); s_stats = e && (*e == '1' || *e == '2'); if (s_stats) atexit(stats_report); }
    if (s_stats) t0 = now_ns();
#endif
    port_audio_lock();
    memset(pcm, 0, sizeof(pcm));
    if (sndIsInstalled()) {
        sndPCRender(pcm, PORT_AUDIO_CYCLE_FRAMES);
    }
#if !defined(__vita__)
    if (s_stats) {
        uint64_t d = now_ns() - t0;
        s_ns_total += d; if (d > s_ns_max) s_ns_max = d; s_ncyc++;
    }
#endif
    port_ai_tick(pcm, PORT_AUDIO_CYCLE_FRAMES);
#if !defined(__vita__)
    if (s_stats) {
        const uint8_t *b = (const uint8_t *)pcm;
        for (i = 0; i < (int)sizeof(pcm); i++) { s_hash ^= b[i]; s_hash *= 1099511628211ull; }
    }
    for (i = 0; i < PORT_AUDIO_CYCLE_FRAMES * PORT_AUDIO_CHANNELS; i++) {
        int a = pcm[i] < 0 ? -pcm[i] : pcm[i];
        if (a > peak) peak = a;
    }
    s_peak_last = peak;
    if (peak > s_peak_total) s_peak_total = peak;
#endif
    if (s_sink_open && s_sink.write) s_sink.write(s_sink.user, pcm, PORT_AUDIO_CYCLE_FRAMES);
    s_frames_total += PORT_AUDIO_CYCLE_FRAMES;
    port_audio_unlock();
}

int port_audio_is_inflight(void)
{
#ifdef __vita__
    return atomic_load_explicit(&s_mix_inflight, memory_order_acquire) != 0;
#else
    return 0;
#endif
}

int port_audio_consume_kicked(void)
{
    int k = s_audio_kicked_this_frame;
    s_audio_kicked_this_frame = 0;
    return k;
}

void port_audio_frame_kick(void)
{
#ifdef __vita__
    uint32_t n, before, after, cycles;
    if (!s_init || !s_async || s_mix_thread < 0 || port_audio_free_running()) return;
    if (atomic_load_explicit(&s_mix_inflight, memory_order_acquire))
        port_audio_frame_join();
    n = s_frame_no++;
    before = (uint32_t)(((uint64_t)n * 200) / 60);
    after = (uint32_t)(((uint64_t)(n + 1) * 200) / 60);
    if (s_frame_no == 60) s_frame_no = 0;
    cycles = after - before;
    s_audio_kicked_this_frame = 1;
    if (cycles == 0) return;
    s_job_cycles = cycles;
    atomic_store_explicit(&s_mix_inflight, 1, memory_order_release);
    sceKernelSignalSema(s_mix_start_sema, 1);
#endif
}

void port_audio_frame_join(void)
{
#ifdef __vita__
    int expected;
    if (!atomic_load_explicit(&s_mix_inflight, memory_order_acquire)) return;
    if (port_audio_lock_held()) return;   /* the mixer needs that lock: waiting here would never end */
    expected = 1;
    if (atomic_compare_exchange_strong_explicit(&s_mix_inflight, &expected, 2,
                                                memory_order_acq_rel, memory_order_acquire)) {
        const uint64_t pw = port_perf_begin();
        sceKernelWaitSema(s_mix_done_sema, 1, NULL);
        port_perf_end(PW_AUDIO, pw);
    }
#endif
}

uint32_t port_audio_pump(uint32_t frames)
{
    uint32_t done = 0;
    if (!s_init) return 0;
    port_audio_frame_join();
    while (done < frames) {
        cycle();
        done += PORT_AUDIO_CYCLE_FRAMES;
    }
    return done;
}

void port_audio_frame(void)
{
    /* 200 cycles per 60 video frames: cycles due after frame n = floor(n * 200 / 60) */
    uint32_t n, before, after;
    if (!s_init || port_audio_free_running()) return;
    port_audio_frame_join();
    n = s_frame_no++;
    before = (uint32_t)(((uint64_t)n * 200) / 60);
    after = (uint32_t)(((uint64_t)(n + 1) * 200) / 60);
    while (before++ < after) cycle();
    if (s_frame_no == 60) s_frame_no = 0;
}

/* M0-7 (multiplayer): the 200-cycles-per-60-frames cadence above depends on how many frames this console has run since boot (3,3,4 per frame by
 * s_frame_no % 3 ...), so two consoles entering a session at different times would render a different number of audio cycles in the same frame and
 * the game would see a sound finish on different frames (design D4/D6).  The session begin restarts the cadence on every console. */
void port_audio_cadence_reset(void)
{
    port_audio_frame_join();
    s_frame_no = 0;
    s_audio_kicked_this_frame = 0;
}

uint64_t port_audio_frames_rendered(void) { return s_frames_total; }
int port_audio_peak_last(void) { return s_peak_last; }
int port_audio_peak_total(void) { return s_peak_total; }

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SceAudio sink for port/audio (port_audio_sink): the game thread pumps 32 kHz stereo S16 (port_audio_frame, once per video frame); write() resamples it to
 * 48 kHz (NEON 4-point Catmull-Rom, scalar linear fallback) into a single-producer single-consumer ring; an audio thread (off core 0: the table's AUDIO_OUT role,
 * the fourth core when proven) feeds a SceAudio main port in 256-frame grains (5.3 ms), Strikers-style low latency: the ring is kept at about three grains (a pump
 * of one video frame is ~800 output frames); when the ring is behind the thread outputs silence for the missing part, when it is far ahead the oldest audio is
 * dropped so latency cannot grow.  MP5_AUDIO_GRAIN (128..1024, multiple of 64; default 256) and MP5_AUDIO_RING_MS (default 60) are config.txt switches. */
#include "vita_audio_sink.h"
#include "vita_cores.h"
#include "vita_log.h"
#include "vita_options.h"

#include <psp2/audioout.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif

#define OUT_RATE 48000      /* the default port rate; Settings > Audio Output = 32 kHz (MP5_AUDIO_OUT_RATE=32000) opens the port at the game's own rate instead */
#define RING_FRAMES 8192u   /* power of two, output frames (stereo S16 each) */
#define VITA_FADE_FRAMES 384u /* 8 ms @ 48 kHz ramp at an underrun's edges */

static int16_t* s_ring;                       /* RING_FRAMES * 2 */
static _Atomic uint32_t s_wr, s_rd;           /* frame counters (free running) */
static _Atomic uint64_t s_port_state = ((uint64_t) 0u << 32) | (uint32_t) (int32_t) -1;   /* packed (gen << 32) | (uint32_t)port */
static _Atomic int s_reopening;
static int s_grain = 256;
static _Atomic int s_ring_target;
static int s_ring_target_base, s_ring_target_cap, s_ring_step, s_ring_relax_step;
static uint32_t s_ring_relax_frames, s_reopen_cooldown_grains;
static int s_in_rate = 32000;
static int s_out_rate = OUT_RATE;               /* 48000, or 32000 when the port accepted it (the game mixes at 32 kHz: then write() is a plain copy, no resampling) */
static volatile int s_run;
static _Atomic int s_primed;
static SceUID s_thread = -1;
extern int mp5_ui_owned(void) __attribute__((weak));
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
static int16_t s_hist[3][2];                  /* previous block's last 3 stereo frames for 4-point Catmull-Rom */
static double s_pos = 1.0;                    /* next output position; index 0 = s_hist[0] */
static int16_t* s_work;                       /* reusable scratch buffer: (frames + 3) stereo frames */
static size_t s_work_cap;                     /* capacity of s_work in stereo frames */
#else
static uint32_t s_phase;                      /* 16.16 position of the next output sample between prev (0) and cur (1) */
static int16_t s_prev[2];
#endif
static unsigned s_under, s_drop, s_reopens;
static _Atomic uint32_t s_reopen_req, s_reopen_done, s_app_resumes;
static _Atomic uint32_t s_out_seq;            /* sceAudioOutOutput calls that came back (the stall watchdog's progress counter) */
static unsigned s_out_errors, s_watch_trips, s_fade;   /* audio thread / game thread respectively (logging only); s_fade = frames of fade-in left */

static inline uint64_t pack_port(uint32_t gen, int port)
{
    return ((uint64_t) gen << 32) | (uint32_t) (int32_t) port;
}
static inline uint32_t unpack_gen(uint64_t state) { return (uint32_t) (state >> 32); }
static inline int unpack_port(uint64_t state) { return (int) (int32_t) (uint32_t) state; }
static int detach_port(void)
{
    uint64_t cur = atomic_load_explicit(&s_port_state, memory_order_acquire);
    while (!atomic_compare_exchange_weak_explicit(&s_port_state, &cur, pack_port(unpack_gen(cur) + 1u, -1),
                                                  memory_order_acq_rel, memory_order_acquire)) {}
    return unpack_port(cur);
}
static void install_port(int port)
{
    uint64_t cur = atomic_load_explicit(&s_port_state, memory_order_acquire);
    while (!atomic_compare_exchange_weak_explicit(&s_port_state, &cur, pack_port(unpack_gen(cur) + 1u, port),
                                                  memory_order_acq_rel, memory_order_acquire)) {}
}

void mp5_vita_audio_request_reopen(void) { atomic_fetch_add(&s_reopen_req, 1u); }
void mp5_vita_audio_on_app_resume(void)
{
    atomic_fetch_add(&s_app_resumes, 1u);
}

static void release_port_drained(int port)
{
    if (port >= 0) {
        (void) sceAudioOutOutput(port, NULL);
        sceAudioOutReleasePort(port);
    }
}

static int open_port(void)
{
    const int p = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, s_grain, s_out_rate, SCE_AUDIO_OUT_MODE_STEREO);
    if (p >= 0) { int vol[2] = { SCE_AUDIO_VOLUME_0DB, SCE_AUDIO_VOLUME_0DB }; sceAudioOutSetVolume(p, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, vol); }
    return p;
}

/* Release the old port and open a fresh one with the same parameters (sink_open's grain, 48 kHz stereo): 3 attempts, 20 ms then 50 ms apart (Melee HD
 * audio.c reopen_audio_port).  Stores s_port before clearing s_reopening so watchdog_poll never races with reopen_port. */
static int reopen_port(const char* why)
{
    int attempt, old, result = -1;
    atomic_store_explicit(&s_reopening, 1, memory_order_release);
    old = detach_port();
    if (old >= 0) sceAudioOutReleasePort(old);   /* never drain DMA here: sceAudioOutOutput(old, NULL) can wedge forever on a dead port */
    for (attempt = 0; attempt < 3 && s_run; ++attempt) {
        int fresh;
        sceKernelDelayThread(attempt == 0 ? 20u * 1000u : 50u * 1000u);
        if (!s_run) break;
        fresh = open_port();
        if (fresh >= 0) {
            if (!s_run) {
                sceAudioOutReleasePort(fresh);
                break;
            }
            install_port(fresh);
            ++s_reopens;
            melee_vita_log_boot("power: audio port reopened (%s): port %d -> %d, attempt %d, reopen #%u", why, old, fresh, attempt + 1, s_reopens);
            result = fresh;
            break;
        }
        melee_vita_log_warn("power: audio port reopen (%s) attempt %d/3 failed 0x%08X", why, attempt + 1, (unsigned) fresh);
    }
    if (result < 0 && s_run)
        melee_vita_log_warn("power: audio port could NOT be reopened (%s): silence until a later attempt succeeds", why);
    atomic_store_explicit(&s_reopening, 0, memory_order_release);
    return result;
}

/* ---- audio thread ------------------------------------------------------------------------------------------------------------------ */
static int audio_thread(SceSize args, void* argp)
{
    /* SceAudioOut DMA reads the submitted buffer while sceAudioOutOutput blocks on the previous one;
     * rotate three 64-byte-aligned buffers so we never overwrite a grain currently in hardware DMA. */
    static int16_t grains[3][1024u * 2u] __attribute__((aligned(64)));
    uint32_t grain_idx = 0u;
    uint32_t seen_reopen = atomic_load(&s_reopen_done);
    uint32_t seen_app = atomic_load(&s_app_resumes);
    uint32_t cooldown = 0u;
    uint32_t clean_frames = 0u;
    int starved = 0;
    int fade_in = 0;
    int16_t last_out_l = 0, last_out_r = 0;
    (void) args; (void) argp;
    memset(grains, 0, sizeof grains);
    { int m = melee_cores_place_self(MELEE_ROLE_AUDIO_OUT);
      if (!m) sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_AUDIO_OUT)); }
    while (s_run) {
        if (cooldown != 0u) --cooldown;
        {
            const uint32_t cur_reopen = atomic_load(&s_reopen_req);
            const uint32_t cur_app = atomic_load(&s_app_resumes);
            const int cur_port = unpack_port(atomic_load_explicit(&s_port_state, memory_order_acquire));
            int need_reopen = 0;
            const char* why = "resume";
            if (cur_port < 0) {
                need_reopen = 1;
                why = cur_reopen != seen_reopen ? "resume" : "port lost";
            } else if (cur_reopen != seen_reopen && cooldown == 0u) {
                need_reopen = 1;
                why = "resume";
            } else if (cur_app != seen_app && cooldown == 0u) {
                seen_app = cur_app;
                if (sceAudioOutGetRestSample(cur_port) < 0) {
                    need_reopen = 1;
                    why = "app resume";
                }
            }
            if (need_reopen) {
                int fresh;
                seen_reopen = atomic_load(&s_reopen_req);
                atomic_store(&s_reopen_done, seen_reopen);
                seen_app = atomic_load(&s_app_resumes);
                fresh = reopen_port(why);
                if (fresh >= 0) {
                    s_fade = 6u;
                    fade_in = 0;
                    last_out_l = 0;
                    last_out_r = 0;
                    cooldown = s_reopen_cooldown_grains;
                } else {   /* keep trying about once a second; the game goes on without sound meanwhile (the ring drops the oldest audio) */
                    uint32_t k;
                    for (k = 0; k < 10u && s_run; ++k) sceKernelDelayThread(100u * 1000u);
                    continue;
                }
            }
        }
        {
        int16_t* const out = grains[grain_idx];
        uint32_t rd = atomic_load_explicit(&s_rd, memory_order_relaxed), wr = atomic_load_explicit(&s_wr, memory_order_acquire);
        uint32_t avail = wr - rd, n = avail < (uint32_t) s_grain ? avail : (uint32_t) s_grain, i;
        int ring_target = atomic_load_explicit(&s_ring_target, memory_order_relaxed);
        grain_idx = (grain_idx + 1u == 3u) ? 0u : grain_idx + 1u;
        if (avail * 2u < (uint32_t) ring_target) port_audio_mix_urgent();
        if (avail > (uint32_t) ring_target + (uint32_t) s_grain * 2u) {   /* far ahead: drop the oldest so the latency stays bounded */
            uint32_t skip = avail - (uint32_t) ring_target;
            rd += skip; avail -= skip; s_drop += skip; n = avail < (uint32_t) s_grain ? avail : (uint32_t) s_grain;
        }
        for (i = 0; i < n; ++i) {
            const int16_t* p = &s_ring[((rd + i) & (RING_FRAMES - 1u)) * 2];
            out[i * 2] = p[0]; out[i * 2 + 1] = p[1];
        }
        if (n != 0 && fade_in) {   /* first real samples after an underrun gap: ramp in so the restart does not click */
            const uint32_t f = n < VITA_FADE_FRAMES ? n : VITA_FADE_FRAMES;
            for (i = 0; i < f; ++i) {
                out[i * 2u] = (int16_t) ((int) out[i * 2u] * (int) (i + 1u) / (int) (VITA_FADE_FRAMES + 1u));
                out[i * 2u + 1u] = (int16_t) ((int) out[i * 2u + 1u] * (int) (i + 1u) / (int) (VITA_FADE_FRAMES + 1u));
            }
            fade_in = 0;
        }
        if (n < (uint32_t) s_grain) {
            /* Underrun: smooth VITA_FADE_FRAMES-sample linear fade-down ramp from the last output sample instead of cutting to zero. */
            const int16_t last_l = n != 0 ? out[(n - 1u) * 2u] : last_out_l;
            const int16_t last_r = n != 0 ? out[(n - 1u) * 2u + 1u] : last_out_r;
            for (i = n; i < (uint32_t) s_grain; ++i) {
                const uint32_t k = i - n;
                if (k < VITA_FADE_FRAMES) {
                    out[i * 2u] = (int16_t) ((int) last_l * (int) (VITA_FADE_FRAMES - k) / (int) (VITA_FADE_FRAMES + 1u));
                    out[i * 2u + 1u] = (int16_t) ((int) last_r * (int) (VITA_FADE_FRAMES - k) / (int) (VITA_FADE_FRAMES + 1u));
                } else {
                    out[i * 2u] = 0;
                    out[i * 2u + 1u] = 0;
                }
            }
            fade_in = 1;
            clean_frames = 0u;
            if (s_run) ++s_under;
            if (s_run && atomic_load_explicit(&s_primed, memory_order_relaxed) &&
                (!mp5_ui_owned || !mp5_ui_owned()) && !starved) {
                if (ring_target < s_ring_target_cap) {
                    int next_target = ring_target + s_ring_step;
                    if (next_target > s_ring_target_cap) next_target = s_ring_target_cap;
                    atomic_store_explicit(&s_ring_target, next_target, memory_order_relaxed);
                }
            }
            starved = 1;
        } else {
            starved = 0;
            if (!mp5_ui_owned || !mp5_ui_owned()) {
                atomic_store_explicit(&s_primed, 1, memory_order_relaxed);
                if (ring_target > s_ring_target_base) {
                    clean_frames += (uint32_t) s_grain;
                    if (clean_frames >= s_ring_relax_frames) {
                        int next_target = ring_target - s_ring_relax_step;
                        if (next_target < s_ring_target_base) next_target = s_ring_target_base;
                        atomic_store_explicit(&s_ring_target, next_target, memory_order_relaxed);
                        clean_frames = 0u;
                    }
                }
            }
        }
        atomic_store_explicit(&s_rd, rd + n, memory_order_release);
        if (s_fade) {   /* first grains on a fresh port: ramp in so the restart does not click */
            const uint32_t total = 6u, step = total - s_fade + 1u;
            for (i = 0; i < (uint32_t) s_grain * 2u; ++i) out[i] = (int16_t) (((int) out[i] * (int) step) / (int) (total + 1u));
            --s_fade;
        }
        last_out_l = out[((uint32_t) s_grain - 1u) * 2u];
        last_out_r = out[((uint32_t) s_grain - 1u) * 2u + 1u];
        {
            const int port = unpack_port(atomic_load_explicit(&s_port_state, memory_order_acquire));
            const int rc = port >= 0 ? sceAudioOutOutput(port, out) : -1;   /* blocks for one grain */
            atomic_fetch_add(&s_out_seq, 1u);
            if (rc < 0) {
                ++s_out_errors;
                melee_vita_log_warn("[audio] sceAudioOutOutput failed 0x%08X (port %d): %u errors so far; reopening", (unsigned) rc, port, s_out_errors);
                if (s_run) {
                    int fresh;
                    seen_reopen = atomic_load(&s_reopen_req);
                    atomic_store(&s_reopen_done, seen_reopen);
                    seen_app = atomic_load(&s_app_resumes);
                    fresh = reopen_port("output error");
                    s_fade = 6u;
                    fade_in = 0;
                    last_out_l = 0;
                    last_out_r = 0;
                    if (fresh >= 0) cooldown = s_reopen_cooldown_grains;
                    else sceKernelDelayThread(50u * 1000u);
                }
            }
        }
        }
    }
    return 0;
}

/* ---- sink ------------------------------------------------------------------------------------------------------------------------- */
static int sink_open(void* user, uint32_t rate, uint32_t channels)
{
    int ms, target, max_cap, port;
    (void) user;
    if (rate != 32000 || channels != 2) { melee_vita_log_err("[audio] unexpected format %u Hz x %u", (unsigned) rate, (unsigned) channels); return -1; }
    s_in_rate = (int) rate;
    s_grain = melee_cfg_int("MP5_AUDIO_GRAIN", 256);
    if (s_grain < 128) s_grain = 128;
    if (s_grain > 1024) s_grain = 1024;
    s_grain &= ~63;
    /* free running the ring is refilled every 3 ms, so it needs less (and effects start sooner) */
    ms = melee_cfg_int("MP5_AUDIO_RING_MS", melee_cfg_int("MP5_AUDIO_THREAD", 1) != 0 ? 45 : 60);
    s_out_rate = melee_cfg_int("MP5_AUDIO_OUT_RATE", OUT_RATE) == 32000 ? 32000 : OUT_RATE;
    target = ms * s_out_rate / 1000;
    if (target < s_grain * 3) target = s_grain * 3;   /* at least triple buffering */
    if (target > (int) RING_FRAMES / 2) target = (int) RING_FRAMES / 2;
    s_ring = (int16_t*) calloc(RING_FRAMES * 2, sizeof(int16_t));
    if (!s_ring) return -1;
    port = open_port();
    if (port < 0 && s_out_rate != OUT_RATE) {   /* never silent: say that the 32 kHz port was refused, then use the console's rate */
        melee_vita_log_warn("[audio] 32 kHz port refused (0x%08X): falling back to 48 kHz", (unsigned) port);
        s_out_rate = OUT_RATE; target = ms * s_out_rate / 1000;
        if (target < s_grain * 3) target = s_grain * 3;
        if (target > (int) RING_FRAMES / 2) target = (int) RING_FRAMES / 2;
        port = open_port();
    }
    if (port < 0) { melee_vita_log_err("[audio] sceAudioOutOpenPort failed 0x%08X", (unsigned) port); free(s_ring); s_ring = NULL; return -1; }
    atomic_store_explicit(&s_port_state, pack_port(0u, port), memory_order_release);
    s_ring_target_base = target;
    s_ring_step = s_out_rate * 10 / 1000;
    s_ring_relax_step = s_out_rate * 5 / 1000;
    s_ring_relax_frames = (uint32_t) s_out_rate * 30u;
    s_ring_target_cap = s_ring_target_base + s_out_rate * 40 / 1000;
    max_cap = (int) RING_FRAMES - s_grain * 3;
    if (s_ring_target_cap > max_cap) s_ring_target_cap = max_cap;
    if (s_ring_target_cap < s_ring_target_base) s_ring_target_cap = s_ring_target_base;
    s_reopen_cooldown_grains = ((uint32_t) s_out_rate * 3u / 2u) / (uint32_t) s_grain;
    if (s_reopen_cooldown_grains == 0u) s_reopen_cooldown_grains = 1u;
    atomic_store_explicit(&s_ring_target, target, memory_order_relaxed);
    atomic_store_explicit(&s_primed, 0, memory_order_relaxed);
    atomic_store(&s_wr, 0); atomic_store(&s_rd, 0);
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    memset(s_hist, 0, sizeof s_hist);
    s_pos = 1.0;
    if (s_out_rate != s_in_rate) {
        s_work_cap = 1024u;
        s_work = (int16_t*) calloc(s_work_cap * 2u, sizeof(int16_t));
        if (!s_work) s_work_cap = 0;
    }
#else
    s_phase = 0; s_prev[0] = s_prev[1] = 0;
#endif
    s_run = 1;
    s_thread = sceKernelCreateThread("mp5_audio_out", audio_thread, melee_cores_priority(MELEE_ROLE_AUDIO_OUT), 0x10000, 0, melee_cores_mask(MELEE_ROLE_AUDIO_OUT), NULL);
    if (s_thread < 0 || sceKernelStartThread(s_thread, 0, NULL) < 0) {
        melee_vita_log_err("[audio] thread start failed");
        s_run = 0;
        if (s_thread >= 0) { sceKernelDeleteThread(s_thread); s_thread = -1; }
        release_port_drained(detach_port());
        free(s_ring); s_ring = NULL;
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
        free(s_work); s_work = NULL; s_work_cap = 0;
#endif
        return -1;
    }
    melee_vita_log_boot("[audio] SceAudio port %d: %d Hz stereo%s, grain %d, ring target %d frames (%d ms)", unpack_port(atomic_load(&s_port_state)), s_out_rate,
                        s_out_rate == s_in_rate ? " (no resampling)" :
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
                        " (NEON Catmull-Rom)"
#else
                        ""
#endif
                        , s_grain, target, target * 1000 / s_out_rate);
    return 0;
}

/* 150 ms drain-stall watchdog after a resume (Galaxy a73a3870, Melee HD audio.c): if the audio thread stays blocked inside sceAudioOutOutput with no progress
 * for 150 ms after a system / app resume, release the dead port from here to unblock it; the audio thread then reopens.  Runs on the game thread, once per
 * pumped frame.  A normal PS-button return advances s_out_seq within one grain (5 ms) and the watch ends without a gap. */
static void watchdog_poll(void)
{
    static uint32_t seen_reopen, seen_app, wseq, wgen;
    static int wport = -1;
    static uint64_t wstart;
    static int active;
    const uint32_t r = atomic_load(&s_reopen_req), a = atomic_load(&s_app_resumes), seq = atomic_load(&s_out_seq);
    const uint64_t now = (uint64_t) sceKernelGetProcessTimeWide();
    const uint64_t ps = atomic_load_explicit(&s_port_state, memory_order_acquire);
    const uint32_t cur_gen = unpack_gen(ps);
    const int cur_port = unpack_port(ps);
    if (atomic_load_explicit(&s_reopening, memory_order_acquire)) { active = 0; return; }
    if (r != seen_reopen || a != seen_app) {
        seen_reopen = r; seen_app = a;
        if (!active && cur_port >= 0) { active = 1; wstart = now; wseq = seq; wgen = cur_gen; wport = cur_port; }
    }
    if (!active) return;
    if (cur_port < 0 || cur_gen != wgen || cur_port != wport || seq != wseq) { active = 0; return; }
    if (now >= wstart && now - wstart >= 150000u) {
        uint64_t expected = pack_port(wgen, wport);
        const uint64_t desired = pack_port(wgen + 1u, -1);
        active = 0;
        if (atomic_load_explicit(&s_reopening, memory_order_acquire)) return;
        if (!atomic_compare_exchange_strong_explicit(&s_port_state, &expected, desired,
                                                   memory_order_acq_rel, memory_order_acquire)) {
            return;
        }
        ++s_watch_trips;
        melee_vita_log_warn("power: audio output thread stalled >= 150 ms after resume; releasing port %d to recover (trip #%u)", wport, s_watch_trips);
        sceAudioOutReleasePort(wport);   /* wedged port: force-kill without draining DMA */
        atomic_fetch_add(&s_reopen_req, 1u);
        seen_reopen = atomic_load(&s_reopen_req);
    }
}

#if defined(__ARM_NEON) || defined(__ARM_NEON__)
static inline int16_t clamp_s16_f32(float v)
{
    return (int16_t) (v < -32768.0f ? -32768.0f : (v > 32767.0f ? 32767.0f : v));
}

static inline float32x4_t neon_load_pair_f32(const int16_t* w, int idx0, int idx1)
{
    uint32_t a, b;
    uint32x2_t u;
    memcpy(&a, w + idx0 * 2, 4);
    memcpy(&b, w + idx1 * 2, 4);
    u = vdup_n_u32(a);
    u = vset_lane_u32(b, u, 1);
    return vcvtq_f32_s32(vmovl_s16(vreinterpret_s16_u32(u)));
}
#endif

/* 32 kHz -> 48 kHz (NEON 4-point Catmull-Rom; scalar linear fallback) */
static void sink_write(void* user, const int16_t* pcm, uint32_t frames)
{
    uint32_t wr = atomic_load_explicit(&s_wr, memory_order_relaxed), rd = atomic_load_explicit(&s_rd, memory_order_acquire), i;
    (void) user;
    if (!s_ring) return;
    watchdog_poll();
    if (!pcm || frames == 0 || frames > (1u << 20)) return;
    if (s_out_rate == s_in_rate) {   /* the mixer's rate: copy */
        for (i = 0; i < frames; ++i) {
            if (wr - rd >= RING_FRAMES - 1u) { ++s_drop; continue; }
            { int16_t* o = &s_ring[(wr & (RING_FRAMES - 1u)) * 2]; o[0] = pcm[i * 2]; o[1] = pcm[i * 2 + 1]; }
            ++wr;
        }
        atomic_store_explicit(&s_wr, wr, memory_order_release);
        return;
    }
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    {
        const size_t total = (size_t) frames + 3u;
        const int limit = (int) total - 2;
        const double step = (double) s_in_rate / (double) s_out_rate;
        double pos = s_pos < 1.0 ? 1.0 : s_pos;
        const int16_t* w;
        const float32x4_t cHalf = vdupq_n_f32(0.5f);
        const float32x4_t cTwo = vdupq_n_f32(2.0f);
        const float32x4_t cThree = vdupq_n_f32(3.0f);
        const float32x4_t cFour = vdupq_n_f32(4.0f);
        const float32x4_t cFive = vdupq_n_f32(5.0f);
        const float32x4_t cMin = vdupq_n_f32(-32768.0f);
        const float32x4_t cMax = vdupq_n_f32(32767.0f);

        if (total > s_work_cap) {
            int16_t* nw = (int16_t*) realloc(s_work, total * 2u * sizeof(int16_t));
            if (!nw) return;
            s_work = nw;
            s_work_cap = total;
        }
        memcpy(s_work, s_hist, sizeof s_hist);
        memcpy(s_work + 6u, pcm, (size_t) frames * 4u);
        w = s_work;

        for (;;) {
            const int i0 = (int) pos;
            const double pos1 = pos + step;
            const int i1 = (int) pos1;
            if (i1 >= limit) break;
            {
                const float t0 = (float) (pos - i0);
                const float t1 = (float) (pos1 - i1);
                const float32x4_t t = vcombine_f32(vdup_n_f32(t0), vdup_n_f32(t1));
                const float32x4_t p0 = neon_load_pair_f32(w, i0 - 1, i1 - 1);
                const float32x4_t p1 = neon_load_pair_f32(w, i0, i1);
                const float32x4_t p2 = neon_load_pair_f32(w, i0 + 1, i1 + 1);
                const float32x4_t p3 = neon_load_pair_f32(w, i0 + 2, i1 + 2);
                /* v = p1 + 0.5*t * (p2 - p0 + t * (2*p0 - 5*p1 + 4*p2 - p3 + t * (3*(p1 - p2) + p3 - p0))) */
                float32x4_t c3 = vmlaq_f32(vsubq_f32(p3, p0), cThree, vsubq_f32(p1, p2));
                float32x4_t c2 = vsubq_f32(vmlaq_f32(vmulq_f32(cTwo, p0), cFour, p2), vmlaq_f32(p3, cFive, p1));
                float32x4_t acc = vmlaq_f32(c2, t, c3);
                float32x4_t v;
                int16x4_t s;
                int16_t out2[4];
                acc = vmlaq_f32(vsubq_f32(p2, p0), t, acc);
                v = vmlaq_f32(p1, vmulq_f32(cHalf, t), acc);
                v = vmaxq_f32(vminq_f32(v, cMax), cMin);
                s = vqmovn_s32(vcvtq_s32_f32(v));
                vst1_s16(out2, s);
                if (wr - rd >= RING_FRAMES - 1u) ++s_drop;
                else { int16_t* o = &s_ring[(wr & (RING_FRAMES - 1u)) * 2u]; o[0] = out2[0]; o[1] = out2[1]; ++wr; }
                if (wr - rd >= RING_FRAMES - 1u) ++s_drop;
                else { int16_t* o = &s_ring[(wr & (RING_FRAMES - 1u)) * 2u]; o[0] = out2[2]; o[1] = out2[3]; ++wr; }
            }
            pos = pos1 + step;
        }
        for (;;) {
            const int idx = (int) pos;
            if (idx >= limit) break;
            if (wr - rd >= RING_FRAMES - 1u) {
                ++s_drop;
            } else {
                const float t = (float) (pos - idx);
                const int16_t* const f0 = w + (idx - 1) * 2;
                const int16_t* const f1 = w + idx * 2;
                const int16_t* const f2 = w + (idx + 1) * 2;
                const int16_t* const f3 = w + (idx + 2) * 2;
                int16_t* o = &s_ring[(wr & (RING_FRAMES - 1u)) * 2u];
                int c;
                for (c = 0; c < 2; ++c) {
                    const float p0 = f0[c], p1 = f1[c], p2 = f2[c], p3 = f3[c];
                    const float v = p1 + 0.5f * t * (p2 - p0 + t * (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3 + t * (3.0f * (p1 - p2) + p3 - p0)));
                    o[c] = clamp_s16_f32(v);
                }
                ++wr;
            }
            pos += step;
        }
        memcpy(s_hist, w + (total - 3u) * 2u, sizeof s_hist);
        s_pos = pos - (double) frames;
    }
#else
    for (i = 0; i < frames; ++i) {
        const int16_t* cur = &pcm[i * 2];
        /* emit every output sample whose position falls in [i-1, i): phase counts from prev (= input i-1) towards cur (= input i) */
        while (s_phase < 0x10000u) {
            if (wr - rd >= RING_FRAMES - 1u) { ++s_drop; s_phase += 0xAAAAu; continue; }   /* ring full: drop this output frame */
            {
                int16_t* o = &s_ring[(wr & (RING_FRAMES - 1u)) * 2];
                int l = s_prev[0] + (int) (((int64_t) (cur[0] - s_prev[0]) * (int64_t) s_phase) >> 16);
                int r = s_prev[1] + (int) (((int64_t) (cur[1] - s_prev[1]) * (int64_t) s_phase) >> 16);
                o[0] = (int16_t) l; o[1] = (int16_t) r;
            }
            ++wr;
            s_phase += 0xAAAAu;   /* 2/3 input sample per output sample */
        }
        s_phase -= 0x10000u;
        s_prev[0] = cur[0]; s_prev[1] = cur[1];
    }
#endif
    atomic_store_explicit(&s_wr, wr, memory_order_release);
}

/* Free running (port_audio.h): the mix thread asks how many input frames bring the ring back to its target.  Also the place that runs the
 * stall watchdog then (a wedged port leaves the ring full, so write() is not called) and logs underruns. */
static uint32_t sink_want(void* user)
{
    static uint64_t next_log;
    static unsigned logged_under, logged_drop;
    uint32_t queued, target, room;
    uint64_t now;
    (void) user;
    if (!s_ring) return 0;
    watchdog_poll();
    now = (uint64_t) sceKernelGetProcessTimeWide();
    if (now >= next_log) {
        next_log = now + 10u * 1000u * 1000u;
        if (s_under != logged_under || s_drop != logged_drop) {
            logged_under = s_under; logged_drop = s_drop;
            melee_vita_log_boot("[audio] %u underrun grains, %u frames dropped so far (ring target %d frames)", s_under, s_drop,
                                atomic_load_explicit(&s_ring_target, memory_order_relaxed));
        }
    }
    queued = atomic_load_explicit(&s_wr, memory_order_relaxed) - atomic_load_explicit(&s_rd, memory_order_acquire);
    target = (uint32_t) atomic_load_explicit(&s_ring_target, memory_order_relaxed);
    if (queued >= target) return 0;
    room = (uint32_t) ((uint64_t) (target - queued) * (uint32_t) s_in_rate / (uint32_t) s_out_rate);
    return room >= 160u ? room : 0u;
}

static void sink_close(void* user)
{
    (void) user;
    s_run = 0;
    if (s_thread >= 0) {
        SceUInt limit = 1000u * 1000u;
        if (sceKernelWaitThreadEnd(s_thread, NULL, &limit) < 0) {   /* stuck in the output of a port that died: it still uses the ring, and only the process's end lets go of it */
            melee_vita_log_warn("[audio] the output thread does not end: left to the end of the process");
            s_thread = -1;
            return;
        }
        sceKernelDeleteThread(s_thread);
        s_thread = -1;
    }
    release_port_drained(detach_port());
    melee_vita_log_boot("[audio] closed: %u underruns, %u frames dropped", s_under, s_drop);
    free(s_ring); s_ring = NULL;
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    free(s_work); s_work = NULL; s_work_cap = 0;
#endif
}

port_audio_sink port_vita_audio_sink(void)
{
    port_audio_sink s;
    memset(&s, 0, sizeof s);
    s.name = "vita-sceaudio";
    s.open = sink_open;
    s.write = sink_write;
    s.close = sink_close;
    s.want = sink_want;
    return s;
}

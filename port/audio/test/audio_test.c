/* Host test for the native audio: msm (src/msm) on the disc's /sound/MP5_SND.msm + MP5_Str.pdt, AxioDL musyx, WAV output.
 *   mp5_audio_test [--disc DIR] [--out FILE.wav] [--se ID] [--stream ID] [--grp N] [--secs N] [--se-secs N]
 * Plays sound effect ID (default 1) for --se-secs, then stream ID (default 3) for the rest of --secs, drives the mixer the
 * way the game does (one port_audio_frame() per 60 Hz frame, DVD/ARQ completions delivered once per frame), writes the WAV,
 * and checks it is neither silent nor noise (exit 0 = pass).
 *   --tick-ms N: each tick takes N ms of wall clock (a slow scene); --stall-at S --stall-ms M: the game thread stops for M ms at second S.
 * With MP5_AUDIO_REALTIME=1 the WAV sink consumes in real time and prints its underruns (MP5_AUDIO_THREAD=0: the per-tick mix). */
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dolphin.h>
#include "msm.h"
#include "msm_grp.h"
#include "port_audio.h"
#include "host.h"

extern void host_dvd_deliver(void);
extern void host_arq_deliver(void);

static int check_wav(const char *path, int se_secs, int total_secs)
{
    FILE *f = fopen(path, "rb");
    uint8_t h[44];
    long n;
    int16_t *d;
    double sumsq = 0, zc = 0, tot = 0;
    long frames, i, seg;
    double rms[3] = {0, 0, 0};
    if (!f || fread(h, 1, 44, f) != 44) { printf("FAIL: cannot read %s\n", path); return 1; }
    fseek(f, 0, SEEK_END);
    n = (ftell(f) - 44) / 2;
    fseek(f, 44, SEEK_SET);
    d = malloc(n * 2);
    if (fread(d, 2, n, f) != (size_t)n) { printf("FAIL: short read\n"); return 1; }
    fclose(f);
    frames = n / 2;
    /* RMS of the SE window, the stream window, and whole file; zero-crossing rate of the loudest part */
    for (seg = 0; seg < 2; seg++) {
        long a = seg == 0 ? 0 : (long)se_secs * 32000, b = seg == 0 ? (long)se_secs * 32000 : frames;
        double s = 0; long c = 0;
        if (b > frames) b = frames;
        for (i = a; i < b; i++) { double v = d[2 * i] / 32768.0; s += v * v; c++; }
        rms[seg] = c ? sqrt(s / c) : 0;
    }
    for (i = 0; i < frames; i++) {
        double v = d[2 * i] / 32768.0;
        sumsq += v * v;
        if (i && ((d[2 * i] < 0) != (d[2 * (i - 1)] < 0))) zc++;
        tot++;
    }
    rms[2] = sqrt(sumsq / (tot ? tot : 1));
    printf("wav: %ld frames (%.2f s), rms se-window %.4f, stream-window %.4f, overall %.4f, zero-cross rate %.3f/sample\n",
           frames, frames / 32000.0, rms[0], rms[1], rms[2], zc / (tot ? tot : 1));
    free(d);
    /* silence: rms < 0.001; white noise: zero-cross rate near 0.5 */
    if (rms[2] < 0.001) { printf("FAIL: silent\n"); return 1; }
    if (zc / tot > 0.40) { printf("FAIL: looks like noise\n"); return 1; }
    if (rms[0] < 0.0005) { printf("WARN: nothing in the SE window\n"); }
    if (rms[1] < 0.0005 && total_secs > se_secs) { printf("WARN: nothing in the stream window\n"); }
    printf("PASS\n");
    return 0;
}

/* --sweep: every group, every SE and stream id: which requests never make a sound, which reach full scale. */
static void tick_audio(void)
{
    port_audio_frame();
    host_dvd_deliver();
    host_arq_deliver();
}
#define SWEEP_SE 4096
static void sweep(void)
{
    static unsigned char played[SWEEP_SE], heard[SWEEP_SE], clipped[SWEEP_SE];
    static int peak_of[SWEEP_SE];
    int g, id, i, n_played = 0, n_silent = 0, n_clip = 0, se_end = 0, groups = 0, streams = 0, s_silent = 0, s_clip = 0;
    for (g = 0; g < 256; g++) {
        void *buf;
        int r, a = msmSysGetSampSize(FALSE), b = msmSysGetSampSize(TRUE);
        msmSeStopAll(FALSE, 0);
        for (i = 0; i < 10; i++) tick_audio();
        msmSysDelGroupAll();
        if (g) {
            buf = malloc(a > b ? a : b);
            r = msmSysLoadGroup(g, buf, FALSE);
            free(buf);
            if (r < 0) continue;
            groups++;
        }
        for (id = 0; id < SWEEP_SE; id++) {
            MSM_SEPARAM p;
            int no, peak = 0, clips = 0;
            if (heard[id]) continue;
            memset(&p, 0, sizeof(p));
            no = msmSePlay(id, &p);
            if (no == MSM_ERR_INVALIDID && id) { se_end = id; break; }
            if (no < 0) continue;
            played[id] = 1;
            for (i = 0; i < 90; i++) {
                int pk;
                tick_audio();
                pk = port_audio_peak_last();
                if (pk > peak) peak = pk;
                if (pk >= 32767) clips++;
                if (peak > 200 && i > 20) break;
            }
            msmSeStop(no, 0);
            for (i = 0; i < 3; i++) tick_audio();
            if (peak > 0) heard[id] = 1;
            if (peak > peak_of[id]) peak_of[id] = peak;
            if (clips) clipped[id] = 1;
        }
    }
    for (id = 0; id < se_end; id++) {
        if (played[id]) n_played++;
        if (played[id] && !heard[id]) { n_silent++; printf("SWEEP silent se %d\n", id); }
        if (clipped[id]) n_clip++;
    }
    printf("SWEEP se: ids %d, groups loaded %d, accepted %d, never audible %d, reaching full scale %d\n", se_end, groups, n_played, n_silent, n_clip);
    msmSeStopAll(FALSE, 0);
    for (i = 0; i < 30; i++) tick_audio();
    for (id = 0; id < 4096; id++) {
        MSM_STREAMPARAM sp;
        int no, peak = 0, clips = 0;
        memset(&sp, 0, sizeof(sp));
        no = msmStreamPlay(id, &sp);
        if (no == MSM_ERR_INVALIDID && id) break;
        if (no < 0) continue;
        streams++;
        for (i = 0; i < 180; i++) {
            int pk;
            tick_audio();
            pk = port_audio_peak_last();
            if (pk > peak) peak = pk;
            if (pk >= 32767) clips++;
        }
        msmStreamStopAll(0);
        for (i = 0; i < 6; i++) tick_audio();
        if (peak == 0) { s_silent++; printf("SWEEP silent stream %d\n", id); }
        if (clips > 3) { s_clip++; printf("SWEEP stream %d at full scale in %d frames\n", id, clips); }
    }
    printf("SWEEP streams: accepted %d, silent in the first 3 s %d, at full scale in >3 frames %d\n", streams, s_silent, s_clip);
}

/* --groups: every sound group is loaded, its effects (and a music track) are started and left sounding, and the group is taken away again under the playing
 * voices, the next one loaded while the mixer runs.  Build with -DMP5_SANITIZE=ON: a voice that still reads a freed group's memory is reported. */
static void groups(void)
{
    int round, g, id, i, loaded = 0, started = 0, size = msmSysGetSampSize(TRUE) > msmSysGetSampSize(FALSE) ? msmSysGetSampSize(TRUE) : msmSysGetSampSize(FALSE);
    void *buf = malloc(size);
    for (round = 0; round < 3; round++) {
        for (g = 1; g <= MSM_GRP_MGKOOPA; g++) {
            msmSysDelGroupAll();   /* nothing stopped before it */
            for (i = 0; i < 2 + round * 3; i++) tick_audio();
            if (msmSysLoadGroup(g, buf, FALSE) < 0) continue;
            loaded++;
            for (id = round; id < SWEEP_SE; id++) {
                MSM_SEPARAM p;
                int no;
                memset(&p, 0, sizeof(p));
                no = msmSePlay(id, &p);
                if (no == MSM_ERR_INVALIDID && id) break;
                if (no < 0) continue;
                started++;
                if (started % (3 + round) == 0) tick_audio();
            }
            for (id = 0; id < 4; id++) {
                MSM_MUSPARAM mp;
                memset(&mp, 0, sizeof(mp));
                if (msmMusPlay((g + id * 7) % 40, &mp) >= 0) break;
            }
            for (i = 0; i < 1 + (g + round * 5) % 40; i++) tick_audio();
        }
    }
    msmSysDelGroupAll();
    for (i = 0; i < 120; i++) tick_audio();
    { extern unsigned salPCForgottenVoices; printf("GROUPS: %d loads, %d effects started, %u voices pointed into freed group data\n", loaded, started, salPCForgottenVoices); }
    free(buf);
}

int main(int argc, char **argv)
{
    int do_sweep = 0, do_groups = 0;
    const char *disc = getenv("MP5_DISC"), *out = "mp5_audio_test.wav";
    int tick_ms = 0, stall_at = -1, stall_ms = 0;
    int stress = 0, se = 1, stream = 3, grp = 0, secs = 12, se_secs = 3, i, r;
    MSM_INIT init;
    MSM_ARAM aram;
    port_audio_sink wav;
    void *buf;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--disc") && i + 1 < argc) disc = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc) out = argv[++i];
        else if (!strcmp(argv[i], "--se") && i + 1 < argc) se = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--stream") && i + 1 < argc) stream = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--stress")) stress = 1;
        else if (!strcmp(argv[i], "--sweep")) do_sweep = 1;
        else if (!strcmp(argv[i], "--groups")) do_groups = 1;
        else if (!strcmp(argv[i], "--tick-ms") && i + 1 < argc) tick_ms = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--stall-at") && i + 1 < argc) stall_at = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--stall-ms") && i + 1 < argc) stall_ms = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--grp") && i + 1 < argc) grp = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--secs") && i + 1 < argc) secs = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--se-secs") && i + 1 < argc) se_secs = atoi(argv[++i]);
        else { fprintf(stderr, "usage: %s [--disc DIR] [--out F.wav] [--se ID] [--stream ID] [--grp N] [--secs N] [--se-secs N]\n", argv[0]); return 2; }
    }
    if (!disc) { fprintf(stderr, "no disc: --disc DIR or MP5_DISC\n"); return 2; }
    host_set_disc_path(disc);
    OSInit();
    DVDInit();
    wav = port_audio_sink_wav(out);
    port_audio_set_sink(&wav);

    memset(&init, 0, sizeof(init));
    init.heap = aligned_alloc(32, 0xBFC00);
    init.heapSize = 0xBFC00;
    init.msmPath = "/sound/MP5_SND.msm";
    init.pdtPath = "/sound/MP5_Str.pdt";
    aram.skipARInit = TRUE;
    aram.aramEnd = 0x808000;
    r = msmSysInit(&init, &aram);
    printf("msmSysInit -> %d\n", r);
    if (r < 0) return 1;
    msmSysSetOutputMode(SND_OUTPUTMODE_STEREO);
    buf = malloc(msmSysGetSampSize(FALSE));
    r = msmSysLoadGroup(0, buf, FALSE);
    printf("msmSysLoadGroup(base) -> %d (sample buffer %d bytes)\n", r, msmSysGetSampSize(FALSE));
    free(buf);
    if (r < 0) return 1;
    if (grp) { /* a non-base group (msm group index): its SEs become playable */
        buf = malloc(msmSysGetSampSize(TRUE) > msmSysGetSampSize(FALSE) ? msmSysGetSampSize(TRUE) : msmSysGetSampSize(FALSE));
        r = msmSysLoadGroup(grp, buf, FALSE);
        printf("msmSysLoadGroup(%d) -> %d\n", grp, r);
        free(buf);
        if (r < 0) return 1;
    }

    if (do_groups) {
        groups();
        port_audio_shutdown();
        return 0;
    }
    if (do_sweep) {
        sweep();
        port_audio_shutdown();
        return 0;
    }
    for (i = 0; i < secs * 60; i++) {
        if (i == 0) {
            MSM_SEPARAM p;
            memset(&p, 0, sizeof(p));
            r = msmSePlay(se, &p);
            printf("msmSePlay(%d) -> %d\n", se, r);
        }
        if (i == se_secs * 60) {
            MSM_STREAMPARAM sp;
            memset(&sp, 0, sizeof(sp));
            r = msmStreamPlay(stream, &sp);
            printf("msmStreamPlay(%d) -> %d\n", stream, r);
        }
        port_audio_frame();
        host_dvd_deliver();
        host_arq_deliver();
        if (getenv("MP5_AUDIO_REALTIME")) usleep(tick_ms ? tick_ms * 1000 : 16500);
        if (stall_at >= 0 && i == stall_at * 60) usleep(stall_ms * 1000);
        if (i % 60 == 59)
            printf("t=%2ds se status %d numPlay %d, stream0 status %d, peak %d\n", (i + 1) / 60, msmSeGetStatus(1),
                   msmSeGetNumPlay(FALSE), msmStreamGetStatus(0), port_audio_peak_last());
    }
    if (stress) { /* stop/reload/replay cycles: group set changes, streams stop and restart, pause */
        int round;
        for (round = 0; round < 6; round++) {
            MSM_SEPARAM p;
            MSM_STREAMPARAM sp;
            memset(&p, 0, sizeof(p));
            memset(&sp, 0, sizeof(sp));
            msmStreamStopAll(0);
            msmSeStopAll(FALSE, 0);
            port_audio_set_lockstep(round & 1);   /* free running: both modes, switched with streams in flight */
            for (i = 0; i < 20; i++) { port_audio_wait_frame(); host_dvd_deliver(); host_arq_deliver(); }
            msmSysDelGroupAll();
            buf = malloc(msmSysGetSampSize(TRUE) > msmSysGetSampSize(FALSE) ? msmSysGetSampSize(TRUE) : msmSysGetSampSize(FALSE));
            r = msmSysLoadGroup(14 + round, buf, FALSE);
            free(buf);
            printf("stress %d: LoadGroup(%d) -> %d, StreamPlay(%d) -> %d, SePlay -> %d\n", round, 14 + round, r, 10 + round * 7,
                   msmStreamPlay(10 + round * 7, &sp), msmSePlay(1, &p));
            for (i = 0; i < 120; i++) {
                if (i == 40) msmStreamPauseAll(TRUE, 0);
                if (i == 60) msmStreamPauseAll(FALSE, 0);
                if (i == 90) port_audio_set_lockstep(!(round & 1));
                port_audio_wait_frame(); host_dvd_deliver(); host_arq_deliver();
            }
        }
    }
    port_audio_shutdown();
    printf("rendered %llu frames, peak %d\n", (unsigned long long)port_audio_frames_rendered(), port_audio_peak_total());
    return check_wav(out, se_secs, secs);
}

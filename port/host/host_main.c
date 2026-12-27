/* mp5_host32: headless host entry for the Mario Party 5 port.
 *   mp5_host32 [--disc DIR] [--frames N] [--pad-script FILE] [--verbose] [--realtime] [--pads N] [--save-dir D] [--watchdog SEC]
 * --disc DIR      extracted GP5E01 disc (files/ + sys/); default $MP5_DISC
 * --frames N      leave the main loop after N frames (default 600; 0 = run until the game quits)
 * --pad-script F  lines "frame hexbuttons [stickx sticky]" for pad 0 (from that retrace on)
 * --verbose       OSReport output to stderr (also MP5_VERBOSE=1)
 * --realtime      OSGetTime follows the host clock (default: virtual 60 Hz clock)
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <execinfo.h>
#include <pthread.h>
#include "port/game_main.h"
#include "host.h"
#include "port_audio.h"

extern void host_pad_load_script(const char *path);
extern void host_pad_set_count(int n);
extern void host_ovl_summary(void);
extern int host_card_sleep_barrier(unsigned ms);   /* runtime/card_host.c: waits for the writer thread */
/* main() leaves with _exit (see its end), which runs no atexit() handler: verify_cache.sh, MP5_AUDIO_STATS and others got no report any more.  This atexit() takes the
 * place of the C library's in this program and keeps the list itself; static destructors are registered another way and are not in it. */
static void (*s_at_exit[64])(void);
static int s_n_at_exit;
static void run_at_exit(void) { while (s_n_at_exit > 0) s_at_exit[--s_n_at_exit](); }
static void run_on_exit(int rc, void *arg) { (void)rc; (void)arg; run_at_exit(); }   /* exit() called somewhere else */
int atexit(void (*fn)(void)) {
    static int hooked;
    if (s_n_at_exit >= (int)(sizeof s_at_exit / sizeof s_at_exit[0])) return -1;
    if (!hooked) { hooked = 1; on_exit(run_on_exit, NULL); }
    s_at_exit[s_n_at_exit++] = fn;
    return 0;
}
extern void host_state_print(long long frame);
extern void host_probe_frame(long long frame);
extern unsigned mp5net_digest_frame(unsigned frame);   /* M0-1 state digest (port/net/mp5net_digest.c): light digest every frame; logs only with MP5_NET_DIGEST_LOG / MP5_NET_STATE_LOG */
extern void mp5net_digest_shutdown(void);
extern void gxglue_shutdown(void);   /* gxglue.h */
extern void mp5net_replay_frame(unsigned frame, unsigned hash);   /* M0-3 record/replay (runtime/net_replay.c): no-op unless MP5_NET_RECORD / MP5_NET_REPLAY */
extern void mp5net_det_frame(long long frame);   /* M0-2 test entry (MP5_NET_DET), no-op unless the env is set */
extern const char *host_ovl_current(void);
extern void host_set_save_dir(const char *d);
extern void host_dvd_deliver(void);
extern void host_arq_deliver(void);

extern void host_gfx_set_shots_dir(const char*), host_gfx_set_every(long), host_gfx_set_at(const char*), host_gfx_set_render(const char*), host_gfx_frame_begin(long);
static long long s_frames_left = 600, s_nframe;

static volatile long long s_wd_seen = -1; static int s_wd_secs = 60;
static void on_stall(int sig) {
    void *bt[48];
    int n = backtrace(bt, 48);
    fprintf(stderr, "\n[host] HANG: no frame progress for %d s at frame %lld (overlay %s); backtrace:\n", s_wd_secs, s_nframe, host_ovl_current());
    backtrace_symbols_fd(bt, n, 2);
    host_ovl_summary();
    _exit(99);
}
static void *watchdog(void *arg) {
    long long last = -1; int stuck = 0;
    for (;;) {
        sleep(1);
        long long cur = s_nframe + host_frame();
        if (cur != last) { last = cur; stuck = 0; }
        else if (++stuck >= s_wd_secs) pthread_kill(*(pthread_t *)arg, SIGUSR1);
    }
    return NULL;
}
static void on_crash(int sig) {
    void *bt[48];
    int n = backtrace(bt, 48);
    fprintf(stderr, "\n[host] fatal signal %d after %lld frames; backtrace:\n", sig, s_nframe);
    backtrace_symbols_fd(bt, n, 2);
    _exit(128 + sig);
}

int PortFrameBegin(void) {
    if (host_quit_requested()) return 0;
    if (s_frames_left > 0 && s_nframe >= s_frames_left) return 0;
    host_gfx_frame_begin((long)s_nframe);
    return 1;
}
void PortFrameEnd(void) {
    s_nframe++;
    host_dvd_deliver();
    host_arq_deliver();
    port_audio_frame();
    host_probe_frame(s_nframe);
    mp5net_det_frame(s_nframe);
    mp5net_replay_frame((unsigned)s_nframe, mp5net_digest_frame((unsigned)s_nframe));
    if (s_nframe % 300 == 0) host_state_print(s_nframe);
    if (s_nframe == 1 || s_nframe % 60 == 0) host_log("frame %lld (retrace %lld)", s_nframe, host_frame());
}

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IOLBF, 0);
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--disc") && i + 1 < argc) host_set_disc_path(argv[++i]);
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc) s_frames_left = atoll(argv[++i]);
        else if (!strcmp(argv[i], "--pad-script") && i + 1 < argc) host_pad_load_script(argv[++i]);
        else if (!strcmp(argv[i], "--pads") && i + 1 < argc) host_pad_set_count(atoi(argv[++i]));
        else if (!strcmp(argv[i], "--save-dir") && i + 1 < argc) host_set_save_dir(argv[++i]);
        else if (!strcmp(argv[i], "--watchdog") && i + 1 < argc) s_wd_secs = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--verbose")) setenv("MP5_VERBOSE", "1", 1);
        else if (!strcmp(argv[i], "--realtime")) setenv("MP5_CLOCK", "real", 1);
        else if (!strcmp(argv[i], "--shots") && i + 1 < argc) host_gfx_set_shots_dir(argv[++i]);
        else if (!strcmp(argv[i], "--shot-every") && i + 1 < argc) host_gfx_set_every(atol(argv[++i]));
        else if (!strcmp(argv[i], "--shot-at") && i + 1 < argc) host_gfx_set_at(argv[++i]);
        else if (!strcmp(argv[i], "--render") && i + 1 < argc) host_gfx_set_render(argv[++i]);
        else { fprintf(stderr, "usage: %s [--disc DIR] [--frames N] [--pad-script FILE] [--verbose] [--realtime] [--shots DIR --shot-every N --shot-at f1,f2] [--render WxH]\n", argv[0]); return 2; }
    }
    if (!host_disc_path()[0]) {
        const char *e = getenv("MP5_DISC");
        if (!e) { fprintf(stderr, "mp5_host32: no disc: use --disc DIR or MP5_DISC\n"); return 2; }
        host_set_disc_path(e);
    }
    signal(SIGSEGV, on_crash); signal(SIGABRT, on_crash); signal(SIGBUS, on_crash); signal(SIGFPE, on_crash);
    signal(SIGUSR1, on_stall);
    static pthread_t main_th, wd_th; main_th = pthread_self();
    if (s_wd_secs > 0) pthread_create(&wd_th, NULL, watchdog, &main_th);
    host_log("mp5_host32 start, disc=%s", host_disc_path());
    int rc = game_main();
    /* Join the renderer's threads before exit() runs the static destructors: left running, the front end writes into vgx state that is being
     * destroyed (glibc "corrupted double-linked list" after the last frame).  The Vita leaves with sceKernelExitProcess and runs no destructors. */
    gxglue_shutdown();
    port_audio_shutdown();
    mp5net_digest_shutdown();
    host_ovl_summary();
    host_log("game_main returned %d after %lld frames", rc, s_nframe);
    /* Leave as the Vita does, without static destructors: a module's global object still holds what it held in its last scene (m521's two door models),
     * and destroying it now works on the game's torn-down heaps (crash after the last frame).  The atexit() reports are called here. */
    host_card_sleep_barrier(30000);   /* a save still being written */
    run_at_exit();
    fflush(NULL);
    _exit(rc);
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Computer Turns: Fast, with the real frame clock (vita_pace.c), the real choice of drawn steps (skip_draw.c) and play_options.c on a made-up clock:
 * how many steps and pictures a refresh gets for given step costs, and that the picture rate comes back at once.  Built and run by fast_turns_test.sh. */
#include "port/play_options.h"
#include "port/skip_draw.h"
#include "vita_pace.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REFRESH 16683.0
static uint64_t t_us = 1000000;
int sceDisplayGetVcount(void) { return (int) (t_us / REFRESH); }
uint64_t sceKernelGetProcessTimeWide(void) { return t_us += 2; }
int sceKernelDelayThread(unsigned us) { t_us += us + 30; return 0; }
int sceKernelGetFreeMemorySize(void* p) { (void) p; return -1; }
int melee_cfg_int(const char* k, int d) { const char* e = getenv(k); return e && *e ? atoi(e) : d; }
const char* melee_cfg_get(const char* k) { return getenv(k); }
void melee_vita_log_info(const char* f, ...) { (void) f; }
void melee_vita_log_boot(const char* f, ...) { (void) f; }
void gxglue_set_skip_draws(int on) { (void) on; }
void gxglue_mark_frame_end(void) {}
void GXFlush(void) {}
static int s_session, s_setting = 1;
int host_card_session_active(void) { return s_session; }
int mp5s_fast_turns(void) { return s_setting; }
int mp5s_screen_shake(void) { return 1; }
int mp5s_party_last_used(void) { return 0; }
int mp5s_last_party(int* v) { (void) v; return 0; }
int mp5s_set_last_party(const int* v) { (void) v; return 0; }
int mp5s_save(void) { return 1; }

static double s_speed, s_pics;
/* n steps: `logic` us before the choice, then draw or undrawn; forced: every such step needs its picture */
static void run(int n, unsigned drawn, unsigned undrawn, int turn, int forced_every)
{
    const uint64_t t0 = t_us;
    int i, pics = 0;
    for (i = 0; i < n; i++) {
        const unsigned logic = undrawn * 2 / 3;
        mp5_vita_pace_wait();
        t_us += logic;
        PortFastTurnsStep(turn);
        PortDrawStepDecide(5, forced_every && i % forced_every == 0);
        t_us += (gPortDrawSkip ? undrawn : drawn) - logic;
        pics += !gPortDrawSkip;
        if (gPortDrawSkip) PortDrawStepEnd();
    }
    s_speed = n / ((t_us - t0) / REFRESH);
    s_pics = pics / ((t_us - t0) / REFRESH);
    printf("  drawn %5u undrawn %5u us, turn %d: %.2f steps, %.2f pictures a refresh\n", drawn, undrawn, turn, s_speed, s_pics);
}
#define NEAR(a, b) ((a) > (b) - 0.02 && (a) < (b) + 0.02)

int main(int argc, char** argv)
{
    const int steady = argc > 1 && !strcmp(argv[1], "steady");
    if (steady) { setenv("MP5_PACE_CATCHUP", "0", 1); setenv("MP5_SKIP_DRAW", "0", 1); }
    printf("%s\n", steady ? "Steady" : "Auto 60");
    run(600, 9000, 3000, 0, 0); assert(NEAR(s_speed, 1.0) && NEAR(s_pics, 1.0));
    run(1200, 9000, 3000, 1, 0); assert(NEAR(s_speed, 2.0) && NEAR(s_pics, 1.0));       /* a board as measured on the Vita: twice the speed, every refresh a picture */
    run(120, 9000, 3000, 0, 0); assert(NEAR(s_speed, 1.0) && NEAR(s_pics, 1.0));        /* back at 60 at once */
    run(1200, 13000, 6000, 1, 0); assert(s_speed > 1.3 && s_pics > 0.6);                /* too much for twice: as fast as it goes, pictures go on */
    run(120, 9000, 3000, 0, 0); assert(NEAR(s_speed, 1.0) && s_pics > 0.95);
    run(600, 9000, 3000, 1, 3); assert(s_speed > 1.5);                                  /* pictures the game itself needs */
    run(120, 9000, 3000, 0, 0); assert(NEAR(s_speed, 1.0) && s_pics > 0.95);
    if (!steady) { run(1200, 18000, 6000, 1, 0); assert(s_speed > 0.98); }              /* a scene that cannot hold 60 keeps the game's speed */
    run(300, 9000, 3000, 0, 0);
    s_session = 1; run(300, 9000, 3000, 1, 0); assert(NEAR(s_speed, 1.0) && NEAR(s_pics, 1.0)); s_session = 0;
    s_setting = 0; run(300, 9000, 3000, 1, 0); assert(NEAR(s_speed, 1.0) && NEAR(s_pics, 1.0));
    printf("fast turns ok\n");
    return 0;
}

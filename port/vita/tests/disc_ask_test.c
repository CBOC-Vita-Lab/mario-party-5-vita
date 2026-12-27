/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the "Try again / Exit" question of the disc thread (vita/src/disc/mp5_dworker.c) when TWO threads wait for a read at that moment, as the game thread
 * and the sound's stream thread do when the card stops answering: one screen, and the next question gets its own answer. */
#include "../src/disc/mp5_dworker.h"
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static Mp5DWorker* W;
static int s_questions, s_screens, s_exits;
static int rd(void* c, void* out, size_t n, uint64_t off)
{
    int k;
    (void) c;
    if (off == 0) for (k = 0; k < s_questions; ++k) if (!mp5_dw_ask(W, "card")) { ++s_exits; return -1; }
    memset(out, 0x5A, n);
    return 0;
}
static int ask(void* c, const char* d) { (void) c; (void) d; __atomic_add_fetch(&s_screens, 1, __ATOMIC_RELAXED); usleep(80000); return 1; }   /* the player always chooses Try again */
static void* waiter(void* a)
{
    Mp5DWReq* q = (Mp5DWReq*) a;
    (void) mp5_dw_wait(W, q);
    return NULL;
}
int main(void)
{
    Mp5DWConfig c;
    Mp5DWReq q[2];
    unsigned char buf[2][64];
    pthread_t t;
    int i, round, bad = 0;
    memset(&c, 0, sizeof c);
    c.read = rd; c.ask_ui = ask;
    W = mp5_dw_start(&c);
    s_questions = 3;
    for (round = 0; round < 3; ++round) {
        memset(q, 0, sizeof q);
        for (i = 0; i < 2; ++i) { q[i].out = buf[i]; q[i].n = 64; q[i].off = (uint64_t) i; mp5_dw_post(W, &q[i]); }
        pthread_create(&t, NULL, waiter, &q[1]);
        if (mp5_dw_wait(W, &q[0]) != 0) ++bad;
        pthread_join(t, NULL);
    }
    mp5_dw_stop(W);
    printf("disc_ask_test: %d screens for 9 questions, %d taken as Exit, %d failed reads: %s\n", s_screens, s_exits, bad, s_screens == 9 && !s_exits && !bad ? "PASS" : "FAIL");
    return s_screens == 9 && !s_exits && !bad ? 0 : 1;
}

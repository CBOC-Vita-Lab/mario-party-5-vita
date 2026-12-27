/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the sleep/resume logic (vita_power.c built with MP5_POWER_TEST and stubbed kernel calls): replays Melee HD's power-callback flag sequences.
 * build+run: port/vita/tests/power_test.sh */
#include "vita_resume.h"
#include "vita_power_core.h"
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

void mp5_power_test_reset(uint64_t wall, uint64_t proc);
int mp5_power_test_callback(int count, unsigned flags);
void mp5_power_test_step(uint64_t wall, uint64_t proc);

static int n_reanchor, n_netsleep, n_clocks, n_reopen, n_reprobe, n_app, n_susp, n_res, n_pad; static uint32_t last_hook_epoch; static uint64_t g_proc;
static char last_why[32];
uint64_t sceKernelGetProcessTimeWide(void) { return g_proc; }
void mp5_clocks_restore_now(const char* why) { ++n_clocks; snprintf(last_why, sizeof last_why, "%s", why); }
void melee_vita_cores_on_resume(void) { ++n_reprobe; }
void mp5_vita_audio_request_reopen(void) { ++n_reopen; }
void mp5_clocks_poll(void) {}

void mp5_vita_pace_reanchor(void) { ++n_reanchor; }
void mp5net_note_sleep(void) { ++n_netsleep; }
void mp5_vita_audio_on_app_resume(void) { ++n_app; }
void mp5_vita_pad_power_suspend(void) { ++n_pad; }
void melee_vita_log_boot(const char* f, ...) { va_list a; va_start(a, f); printf("   | "); vprintf(f, a); printf("\n"); va_end(a); }
void melee_vita_log_warn(const char* f, ...) { (void) f; }
int melee_cfg_int(const char* k, int d) { (void) k; return d; }
int melee_cores_mask(int r) { (void) r; return 1; }
int melee_cores_priority(int r) { (void) r; return 0; }

static int fails;
static uint64_t wall = 1000000000ull;
#define CHECK(c, ...) do { if (!(c)) { ++fails; printf("FAIL line %d: %s  ", __LINE__, #c); printf(__VA_ARGS__); printf("\n"); } } while (0)
static void hook_susp(void* u) { (void) u; ++n_susp; }
static void hook_res(void* u, uint32_t e) { (void) u; ++n_res; last_hook_epoch = e; }
static void reset(void) { n_clocks = n_reopen = n_reprobe = n_app = n_susp = n_res = n_pad = 0; n_reanchor = n_netsleep = 0; g_proc = 10000000; mp5_power_test_reset(wall, g_proc); mp5_resume_register(hook_susp, hook_res, NULL); }
/* advance the clocks by ms (both clocks, i.e. no sleep) and run the power thread tick */
static void tick(unsigned ms) { g_proc += (uint64_t) ms * 1000u; wall += (uint64_t) ms * 1000u; mp5_power_test_step(wall, g_proc); }
static void cb(unsigned ms_after, int count, unsigned flags) { g_proc += (uint64_t) ms_after * 1000u; wall += (uint64_t) ms_after * 1000u; mp5_power_test_callback(count, flags); tick(100); }

int main(void)
{
    /* 1: the boot status callback (0x00401000-style, count 1, within 2.5 s) is ignored; AFTER_SYSTEM_RESUME at boot does nothing */
    reset();
    cb(100, 1, 0x00401000u); cb(300, 2, 0x00401080u);
    CHECK(mp5_resume_epoch() == 0 && n_clocks == 0 && n_reopen == 0 && n_reprobe == 0, "boot status triggered an action");

    /* 2: sleep: SYSTEM_SUSPEND then RESUMING / RESUME / AFTER_SYSTEM_RESUME inside 1.5 s -> one epoch step per phase, ONE action set */
    reset(); g_proc += 5000000; wall += 5000000;
    cb(0, 5, MP5PW_CB_SYSTEM_SUSPEND);
    CHECK(n_susp == 1, "suspend hook runs once, got %d", n_susp);
    cb(0, 6, MP5PW_CB_SYSTEM_RESUMING);
    cb(200, 7, MP5PW_CB_SYSTEM_RESUME);
    cb(300, 8, MP5PW_CB_AFTER_SYSTEM_RESUME);
    CHECK(mp5_resume_epoch() == 2, "epoch %u (RESUMING + RESUME count; AFTER_SYSTEM_RESUME after RESUME does not)", (unsigned) mp5_resume_epoch());
    CHECK(n_clocks == 1 && n_reopen == 1 && n_reprobe == 1 && n_res == 1, "clocks %d reopen %d reprobe %d hooks %d (want 1 each)", n_clocks, n_reopen, n_reprobe, n_res);
    CHECK(n_reanchor == 1 && n_netsleep == 1, "resume: pacer re-anchor %d, net sleep note %d (want 1 each)", n_reanchor, n_netsleep);
    CHECK(n_app == 0, "app resume path must not run for a system resume");

    /* 3: a second sleep 10 s later is a new action set */
    cb(10000, 9, MP5PW_CB_SYSTEM_SUSPEND);
    cb(0, 10, MP5PW_CB_SYSTEM_RESUMING);
    cb(100, 11, MP5PW_CB_AFTER_SYSTEM_RESUME);
    CHECK(n_clocks == 2 && n_reopen == 2 && n_reprobe == 2 && n_res == 2 && last_hook_epoch <= mp5_resume_epoch() && last_hook_epoch > 0, "second resume: %d %d %d %d", n_clocks, n_reopen, n_reprobe, n_res);

    /* 4: AFTER_SYSTEM_RESUME with no suspend seen first (a stray status) is not a resume */
    reset(); g_proc += 5000000; wall += 5000000;
    cb(0, 5, MP5PW_CB_AFTER_SYSTEM_RESUME);
    CHECK(mp5_resume_epoch() == 0 && n_clocks == 0, "stray AFTER_SYSTEM_RESUME acted");

    /* 5: plain APP_RESUME (PS button return): app epoch only, clocks re-asked once, audio told, no reopen, no reprobe */
    reset(); g_proc += 5000000; wall += 5000000;
    cb(0, 5, MP5PW_CB_APP_SUSPEND);
    cb(2000, 6, MP5PW_CB_APP_RESUME);
    CHECK(mp5_resume_epoch() == 0 && mp5_app_resume_epoch() == 1, "epochs sys %u app %u", (unsigned) mp5_resume_epoch(), (unsigned) mp5_app_resume_epoch());
    CHECK(n_clocks == 1 && n_app == 1 && n_reopen == 0 && n_reprobe == 0, "app resume: clocks %d app %d reopen %d reprobe %d", n_clocks, n_app, n_reopen, n_reprobe);
    CHECK(n_reanchor == 0 && n_netsleep == 0, "a PS-button return must not end a net session or re-anchor the pacer (%d %d)", n_reanchor, n_netsleep);

    /* 6: silent standby: wall jumps 20 s while the process clock does not, no callback -> synthesised system resume, once */
    reset(); wall += 5000000; g_proc += 5000000;
    mp5_power_test_step(wall, g_proc);
    wall += 20000000; g_proc += 100000; mp5_power_test_step(wall, g_proc);
    CHECK(mp5_resume_epoch() == 1 && n_clocks == 1 && n_reopen == 1 && n_reprobe == 1, "standby: epoch %u clocks %d reopen %d reprobe %d", (unsigned) mp5_resume_epoch(), n_clocks, n_reopen, n_reprobe);
    tick(100); tick(100);
    CHECK(n_clocks == 1, "standby counted twice");
    CHECK(n_netsleep == 0, "a clock that was set forward must not end a network party (%d)", n_netsleep);

    /* 7: a real sleep whose callback arrived AND a wall gap: handled once (the gap is attributed to the callback) */
    reset(); wall += 5000000; g_proc += 5000000; mp5_power_test_step(wall, g_proc);
    mp5_power_test_callback(5, MP5PW_CB_SYSTEM_SUSPEND);
    wall += 30000000; g_proc += 50000;
    mp5_power_test_callback(6, MP5PW_CB_SYSTEM_RESUME);
    mp5_power_test_step(wall, g_proc);
    CHECK(n_clocks == 1 && n_reopen == 1 && n_reprobe == 1 && mp5_resume_epoch() == 1, "cb+gap: clocks %d reopen %d reprobe %d epoch %u", n_clocks, n_reopen, n_reprobe, (unsigned) mp5_resume_epoch());
    CHECK(n_netsleep == 1, "a real sleep ends it (%d)", n_netsleep);

    printf("power_test: %s\n", fails ? "FAILED" : "all passed");
    return fails ? 1 : 0;
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of launch_guard.c + the crash-log keep of vita_log.c, with a fake data folder (MELEE_HD_ROOT) and no kernel calls (the pad look is the
 * Vita-only function, stubbed to 0 on the host).  Build and run: port/vita/tests/run_tests.sh */
#include "launch_guard.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); ++fails; } } while (0)
#define PATH_GUARD MELEE_HD_ROOT "/launch_guard.txt"

static int exists(const char* p) { FILE* f = fopen(p, "r"); if (f) fclose(f); return f != NULL; }
static void put(const char* p, const char* t) { FILE* f = fopen(p, "w"); if (f) { fputs(t, f); fclose(f); } }
static int count_file(void) { char b[16] = ""; FILE* f = fopen(PATH_GUARD, "r"); if (!f) return -1; if (fgets(b, sizeof b, f)) {} fclose(f); return atoi(b); }
/* a "process": state is static in launch_guard.c, so every simulated start is a fresh child run of this binary with argv[1] = scenario step */
static void clean(void) { char c[256]; snprintf(c, sizeof c, "rm -rf %s && mkdir -p %s", MELEE_HD_ROOT, MELEE_HD_ROOT); if (system(c)) {} }

static void test_decide(void)
{
    /* previous, lr, cfg -> mode */
    CHECK(melee_launch_guard_decide(0, 0, -1) == MELEE_LAUNCH_NORMAL);
    CHECK(melee_launch_guard_decide(1, 0, -1) == MELEE_LAUNCH_SAFE);
    CHECK(melee_launch_guard_decide(2, 0, -1) == MELEE_LAUNCH_SAFE);
    CHECK(melee_launch_guard_decide(3, 0, -1) == MELEE_LAUNCH_GAVE_UP);
    CHECK(melee_launch_guard_decide(99, 0, -1) == MELEE_LAUNCH_GAVE_UP);
    CHECK(melee_launch_guard_decide(0, 1, -1) == MELEE_LAUNCH_SAFE);
    CHECK(melee_launch_guard_decide(3, 1, -1) == MELEE_LAUNCH_SAFE);   /* L+R wins over the give-up */
    CHECK(melee_launch_guard_decide(0, 0, 1) == MELEE_LAUNCH_SAFE);
    CHECK(melee_launch_guard_decide(2, 1, 0) == MELEE_LAUNCH_OFF);     /* MP5_SAFE_START=0: off */
    CHECK(melee_launch_guard_decide(0, 0, 0) == MELEE_LAUNCH_OFF);
    CHECK(melee_launch_guard_boot_lr_held() == 0);                      /* host stub */
}

/* one simulated start in this process: step 0 = first start that "crashes" (nothing more happens), 1 = start that reaches 300 pictures */
static void run_start(int lr, int frames, int deliberate)
{
    CHECK(melee_vita_log_start() == 0);
    melee_vita_log_boot("run marker");
    melee_launch_guard_begin(lr);
    { int i; for (i = 0; i < frames; ++i) melee_launch_guard_frame(); }
    if (deliberate) melee_launch_guard_disarm();
    melee_vita_log_stop();
}

int main(int argc, char** argv)
{
    if (argc > 1 && !strcmp(argv[1], "start")) {   /* child: argv: start <lr> <frames> <deliberate> */
        run_start(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]));
        printf("%d\n", melee_launch_guard_mode());
        printf("%s\n", melee_launch_guard_detail());
        return 0;
    }
    test_decide();
    {   /* pure helpers need no files; the sequence below runs each start as its own process, as on the console */
        char cmd[512];
        char self[256];
        FILE* p;
        int mode = -1;
        char line[256];
#define START(lr, fr, de) do { snprintf(cmd, sizeof cmd, "%s start %d %d %d", self, lr, fr, de); p = popen(cmd, "r"); mode = -1; line[0] = 0; \
                               if (p) { if (fscanf(p, "%d\n", &mode)) {} if (fgets(line, sizeof line, p)) {} pclose(p); } } while (0)
        snprintf(self, sizeof self, "%s", argv[0]);
        clean();
        START(0, 299, 0);                     /* 1: normal; dies at 299 pictures */
        CHECK(mode == MELEE_LAUNCH_NORMAL);
        CHECK(count_file() == 1);             /* armed: count + 1 written */
        CHECK(!exists(MELEE_HD_LOG ".crash"));
        START(0, 300, 0);                     /* 2: the previous start did not finish: Safe Start; reaches 300 pictures */
        CHECK(mode == MELEE_LAUNCH_SAFE);
        CHECK(strstr(line, "the last start did not finish") && strstr(line, "off"));   /* what the boot screen shows */
        CHECK(!exists(PATH_GUARD));           /* removed after 300 PortFrameEnd calls */
        CHECK(exists(MELEE_HD_LOG ".crash")); /* the log of start 1 was kept */
        START(0, 300, 0);                     /* 3: normal again */
        CHECK(mode == MELEE_LAUNCH_NORMAL);
        CHECK(!exists(PATH_GUARD));
        START(0, 0, 0); START(0, 0, 0); START(0, 0, 0);   /* three starts that never show a picture: counts 1, 2, 3 */
        CHECK(count_file() == 3);
        START(0, 0, 0);                       /* previous 3: gave up (normal start), count 4 */
        CHECK(mode == MELEE_LAUNCH_GAVE_UP);
        CHECK(count_file() == 4);
        START(1, 0, 1);                       /* L+R forces Safe Start even then; deliberate exit disarms */
        CHECK(mode == MELEE_LAUNCH_SAFE);
        CHECK(!exists(PATH_GUARD));
        CHECK(strstr(line, "L+R held at start") != NULL);
        /* crash logs: up to 3 kept (.crash, .crash.1, .crash.2), never a 4th */
        clean();
        { int i; for (i = 0; i < 6; ++i) START(0, 0, 0); }
        CHECK(exists(MELEE_HD_LOG ".crash") && exists(MELEE_HD_LOG ".crash.1") && exists(MELEE_HD_LOG ".crash.2"));
        CHECK(!exists(MELEE_HD_LOG ".crash.3"));
        /* a clean run keeps no crash copy: wipe, two good starts */
        clean();
        START(0, 300, 0); START(0, 300, 1);
        CHECK(!exists(MELEE_HD_LOG ".crash"));
        /* a FATAL line in the previous log keeps it even when the guard was disarmed */
        put(MELEE_HD_LOG, "boot\nFATAL: something\n");
        START(0, 300, 0);
        CHECK(exists(MELEE_HD_LOG ".crash"));
        /* MP5_SAFE_START=0 in the environment: no file at all */
        clean();
        setenv("MP5_SAFE_START", "0", 1);
        START(0, 0, 0);
        CHECK(mode == MELEE_LAUNCH_OFF && !exists(PATH_GUARD));
        unsetenv("MP5_SAFE_START");
        /* Safe Start does not override a key set by the player (config.txt / environment) */
        clean();
        put(PATH_GUARD, "1\n");
        setenv("MP5_ARM_MHZ", "500", 1);
        START(0, 300, 0);
        CHECK(mode == MELEE_LAUNCH_SAFE);
    }
    printf(fails ? "launch_guard_test: %d FAILED\n" : "launch_guard_test: PASS\n", fails);
    return fails != 0;
}

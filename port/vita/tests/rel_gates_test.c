/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the release config allowlist: build twice (with and without -DMELEE_VITA_RELEASE) against vita_config.c, argv[1] = config file, argv[2] = "release"|"test". */
#include "../src/vita_options.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int bad;
#define EXPECT(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); ++bad; } } while (0)
int main(int argc, char** argv)
{
    int rel = argc > 2 && !strcmp(argv[2], "release");
    unsetenv("MP5_AUTOEXIT_FRAMES"); unsetenv("MP5_SAFE_START");
    mp5_config_load();
    EXPECT(melee_cfg_get("disc_root") && !strcmp(melee_cfg_get("disc_root"), "ux0:data/x"));
    EXPECT(melee_cfg_int("core3", -1) == 0);
    EXPECT(melee_cfg_int("MP5_ARM_MHZ", 0) == 444);
    EXPECT(melee_cfg_int("MP5_SAFE_START", -1) == 1);
    EXPECT(melee_cfg_int("MP5_REQUIRE_OC", -1) == 0);
    if (rel) {
        EXPECT(melee_cfg_get("MP5_AUTOEXIT_FRAMES") == NULL);
        EXPECT(getenv("MP5_AUTOEXIT_FRAMES") == NULL);
        EXPECT(melee_cfg_get("MP5_TEST_TURNS") == NULL);
        EXPECT(melee_cfg_get("GXV_DEBUG") == NULL);
    } else {
        EXPECT(melee_cfg_int("MP5_AUTOEXIT_FRAMES", 0) == 5);
        EXPECT(getenv("MP5_AUTOEXIT_FRAMES") != NULL);
    }
    printf(bad ? "rel_gates_test(%s): FAIL\n" : "rel_gates_test(%s): PASS\n", rel ? "release" : "test");
    return bad != 0;
}

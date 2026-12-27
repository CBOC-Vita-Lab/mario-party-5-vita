/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdarg.h>
/* Host test of vita_shots.c: schedule parsing, the PPM at the asked second (fake clock, stubbed gxglue_last_frame), the [mark] lines, a failing write. */
#include "vita_shots.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); ++fails; } } while (0)

static unsigned char s_px[960 * 544 * 4]; static int s_have = 1;
int gxglue_last_frame(const unsigned char** p, int* w, int* h) { if (!s_have) return 0; *p = s_px; *w = 960; *h = 544; return 1; }
static char s_log[8192];
void melee_vita_log_boot(const char* f, ...) { va_list a; size_t n = strlen(s_log); va_start(a, f); vsnprintf(s_log + n, sizeof s_log - n, f, a); va_end(a); strcat(s_log, "\n"); }
const char* melee_cfg_get(const char* k) { return !strcmp(k, "shot_at_s") ? "90, 30,30,-5,x,5" : NULL; }

static long fsize(const char* p) { struct stat st; return stat(p, &st) ? -1 : (long) st.st_size; }
int main(void)
{
    int a[16], n, i;
    char buf[64];
    FILE* f;
    n = mp5_shots_parse("90,30,30,-5,x,5", a, 16);
    CHECK(n == 3 && a[0] == 5 && a[1] == 30 && a[2] == 90);
    CHECK(mp5_shots_parse("", a, 16) == 0);
    for (i = 0; i < 960 * 544; ++i) { s_px[i * 4] = 10; s_px[i * 4 + 1] = (unsigned char) (i % 960); s_px[i * 4 + 2] = 200; s_px[i * 4 + 3] = 0; }
    mkdir(MP5_SHOTS_DIR, 0777);
    remove(MP5_SHOTS_DIR "/shot-5.ppm"); remove(MP5_SHOTS_DIR "/shot-30.ppm"); remove(MP5_SHOTS_DIR "/shot-90.ppm");
    mp5_marks_set_frame(1);
    mp5_shots_frame();   /* reads the list (5,30,90) and starts the clock: nothing due yet at ~0 s */
    CHECK(fsize(MP5_SHOTS_DIR "/shot-5.ppm") < 0);
    mp5_shots_poll(4.9); CHECK(fsize(MP5_SHOTS_DIR "/shot-5.ppm") < 0);
    mp5_shots_poll(5.0); CHECK(fsize(MP5_SHOTS_DIR "/shot-5.ppm") == 15 + 960 * 544 * 3);   /* "P6\n960 544\n255\n" = 15 bytes */
    CHECK(fsize(MP5_SHOTS_DIR "/shot-30.ppm") < 0);
    f = fopen(MP5_SHOTS_DIR "/shot-5.ppm", "rb");
    CHECK(f && fread(buf, 1, 15, f) == 15 && !memcmp(buf, "P6\n960 544\n255\n", 15));
    CHECK(f && fread(buf, 1, 6, f) == 6 && buf[0] == 10 && buf[1] == 0 && (unsigned char) buf[2] == 200 && buf[3] == 10 && buf[4] == 1);   /* RGB, alpha dropped */
    if (f) fclose(f);
    CHECK(fsize(MP5_SHOTS_DIR "/shot-5.ppm.tmp") < 0);
    s_have = 0; mp5_shots_poll(31.0);   /* no picture yet: marked as failed, not retried */
    CHECK(strstr(s_log, "[mark] shot failed shot-30.ppm"));
    s_have = 1; mp5_shots_poll(32.0); CHECK(fsize(MP5_SHOTS_DIR "/shot-30.ppm") < 0);
    mp5_shots_poll(95.0); CHECK(fsize(MP5_SHOTS_DIR "/shot-90.ppm") > 0);
    CHECK(strstr(s_log, "[mark] shot shot-5.ppm 960x544 t=") && strstr(s_log, "[mark] shot shot-90.ppm 960x544"));
    CHECK(mp5_shots_write_ppm("/nonexistent-dir/x.ppm", s_px, 4, 4) != 0);
    mp5_mark_from_stderr("[pad] frame 120: script finished");
    mp5_mark_from_stderr("[warp] reached w01");
    mp5_mark_from_stderr("[pad] frame 3: shot x");
    CHECK(strstr(s_log, "[mark] script finished t=") && strstr(s_log, "[mark] warp reached t="));
    CHECK(!strstr(s_log, "shot x t="));
    printf(fails ? "shots_test: %d FAILED\n" : "shots_test: ALL PASS\n", fails);
    return fails != 0;
}

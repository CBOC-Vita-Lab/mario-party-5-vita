/* SPDX-License-Identifier: GPL-3.0-or-later */
/* M2-3 host test of port/net/ui/stall_overlay.c: drives a FAKE stall (no engine, no game) and checks the model, the Leave rule and the drawing.
 * usage: stall_overlay_test <background.ppm 960x544 (P6)> <outdir>
 * Writes outdir/stall_*.ppm (banner composited on the background = "the last game frame") and prints PASS/FAIL lines; exit 0 when all pass. */
#include "stall_overlay.h"
#include "controls_layout.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define W 960
#define H 544
static uint8_t bg[W * H * 4], frame[W * H * 4];

static int load_ppm(const char* path)
{
    FILE* f = fopen(path, "rb");
    int w, h, mx, i;
    if (!f) return -1;
    if (fscanf(f, "P6 %d %d %d", &w, &h, &mx) != 3 || w != W || h != H) { fclose(f); return -2; }
    fgetc(f);
    for (i = 0; i < W * H; i++) { bg[i * 4] = (uint8_t) fgetc(f); bg[i * 4 + 1] = (uint8_t) fgetc(f); bg[i * 4 + 2] = (uint8_t) fgetc(f); bg[i * 4 + 3] = 255; }
    fclose(f);
    return 0;
}

static void save_ppm(const char* dir, const char* name, const uint8_t* px, int w, int h)
{
    char p[512];
    FILE* f;
    int i;
    snprintf(p, sizeof p, "%s/%s.ppm", dir, name);
    f = fopen(p, "wb");
    if (!f) { printf("cannot write %s\n", p); return; }
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (i = 0; i < w * h; i++) fwrite(px + i * 4, 1, 3, f);
    fclose(f);
}

static Mp5StallModel at(int ms, int reconnecting, int silent, unsigned btn, int* leave)
{
    Mp5StallIn in;
    Mp5StallModel m;
    memset(&in, 0, sizeof in);
    in.stalled_ms = ms; in.reconnecting = reconnecting; in.name = "KIRA"; in.silent_ms = silent; in.drop_ms = 20000; in.buttons = btn;
    *leave = mp5_stall_update(&in, &m);
    return m;
}

static void shot(const char* dir, const char* name, const Mp5StallModel* m)
{
    memcpy(frame, bg, sizeof frame);
    mp5_stall_draw(m, frame, W, H, W * 4);
    save_ppm(dir, name, frame, W, H);
}

int main(int argc, char** argv)
{
    int lv, ms, i;
    Mp5StallModel m;
    const char* dir;
    if (argc < 3) { fprintf(stderr, "usage: %s bg.ppm outdir\n", argv[0]); return 2; }
    dir = argv[2];
    if (load_ppm(argv[1])) { fprintf(stderr, "cannot read background %s\n", argv[1]); return 2; }

    /* 1. timeline with nobody touching the pad: banner at 500 ms, countdown at 1.5 s, Leave at 3 s, never leaves by itself */
    mp5_stall_reset();
    mp5_stall_set_leave_glyph(mp5_layout_source(0, 0, GCB_B));
    for (ms = 0; ms <= 6000; ms += 16) {
        int rec = ms >= 1500;
        m = at(ms, rec, rec ? ms + 500 : -1, 0, &lv);
        CHECK(!lv, "left by itself at %d", ms);
        if (ms < MP5_STALL_SHOW_MS) CHECK(!m.visible, "banner too early at %d", ms);
        else CHECK(m.visible, "no banner at %d", ms);
        if (ms >= MP5_STALL_SHOW_MS && ms < MP5_STALL_LOST_MS) CHECK(m.stage == 1 && !strcmp(m.title, "Waiting for KIRA..."), "stage1 at %d: '%s'", ms, m.title);
        if (ms >= MP5_STALL_LOST_MS) CHECK(m.stage == 2 && strstr(m.title, "KIRA's connection was lost."), "stage2 at %d: '%s'", ms, m.title);
        CHECK(m.leave_offered == (ms >= MP5_STALL_LEAVE_MS), "leave offered=%d at %d", m.leave_offered, ms);
        if (ms == 1504) { mp5_stall_end(); m = at(1504, 1, 2000, 0, &lv); CHECK(!strcmp(m.sub, "Waiting 18 s"), "sub '%s'", m.sub); }
        if (ms == 560) shot(dir, "stall_1_waiting", &m);
        if (ms == 2000) shot(dir, "stall_2_lost_countdown", &m);
        if (ms == 3008) shot(dir, "stall_3_leave_offered", &m);
    }
    m = at(100, 0, -1, 0, &lv);
    CHECK(!m.visible, "model must restart for a new wait");

    /* 2. press (edge) B after 3 s leaves on that tick; before 3 s it does not */
    mp5_stall_reset();
    for (ms = 0; ms <= 2992; ms += 16) { at(ms, 1, ms, 0, &lv); at(ms, 1, ms, 0, &lv); }
    mp5_stall_reset();
    for (ms = 0; ms < 2000; ms += 16) at(ms, 1, ms, 0, &lv);
    m = at(2000, 1, 2000, MP5_STALL_PAD_B, &lv);
    CHECK(!lv, "B at 2.0 s must not leave");
    mp5_stall_reset();
    for (ms = 0; ms < 3200; ms += 16) at(ms, 1, ms, 0, &lv);
    at(3200, 1, 3200, MP5_STALL_PAD_A, &lv); CHECK(!lv, "A must not leave");
    at(3216, 1, 3216, 0, &lv);
    at(3232, 1, 3232, MP5_STALL_PAD_B, &lv); CHECK(lv, "B press at 3.2 s leaves");
    mp5_stall_reset();
    for (ms = 0; ms < 3200; ms += 16) at(ms, 1, ms, 0, &lv);
    at(3200, 1, 3200, MP5_STALL_PAD_START, &lv); CHECK(lv, "Start press at 3.2 s leaves");

    /* 3. a button held from play is not a press; holding it for 1 s leaves; releasing resets the hold */
    mp5_stall_reset();
    for (ms = 0; ms < 3000; ms += 16) at(ms, 1, ms, MP5_STALL_PAD_B, &lv);   /* held through the whole stall */
    for (ms = 3000, i = 0; ms < 3900; ms += 16) { m = at(ms, 1, ms, MP5_STALL_PAD_B, &lv); CHECK(!lv, "held B left too early at %d (hold %d)", ms, m.hold_ms); i++; }
    m = at(3900, 1, 3900, MP5_STALL_PAD_B, &lv);
    shot(dir, "stall_4_hold_progress", &m);
    for (ms = 3916; ms < 4100 && !lv; ms += 16) at(ms, 1, ms, MP5_STALL_PAD_B, &lv);
    CHECK(lv && ms >= 4000 && ms <= 4100, "held B leaves after about 1 s (left at %d)", ms);
    mp5_stall_reset();
    for (ms = 0; ms < 3000; ms += 16) at(ms, 1, ms, MP5_STALL_PAD_B, &lv);
    for (ms = 3000; ms < 3600; ms += 16) at(ms, 1, ms, MP5_STALL_PAD_B, &lv);
    m = at(3600, 1, 3600, 0, &lv);   /* released */
    CHECK(!lv && m.hold_ms == 0, "release resets hold (%d)", m.hold_ms);
    for (ms = 3616; ms < 4500; ms += 16) { at(ms, 1, ms, 0, &lv); }
    CHECK(!lv, "no leave after release");

    /* 4. a long frame (a load) does not count as a long hold */
    mp5_stall_reset();
    for (ms = 0; ms < 3000; ms += 16) at(ms, 1, ms, MP5_STALL_PAD_B, &lv);
    at(3100, 1, 3100, MP5_STALL_PAD_B, &lv);
    at(3700, 1, 3700, MP5_STALL_PAD_B, &lv);
    CHECK(!lv, "a 600 ms jump must not fill the 1 s hold");

    /* 5. names: unprintable and long names are cleaned; unknown = "a player" */
    mp5_stall_reset();
    { Mp5StallIn in; memset(&in, 0, sizeof in); in.stalled_ms = 600; in.name = "A\x01\xc3\xa9Z"; mp5_stall_update(&in, &m); CHECK(!strcmp(m.title, "Waiting for A???Z..."), "clean '%s'", m.title);
      in.name = NULL; mp5_stall_update(&in, &m); CHECK(!strcmp(m.title, "Waiting for a player..."), "null '%s'", m.title); }

    /* 6. countdown shows the time to the CPU takeover and never goes negative */
    mp5_stall_reset();
    m = at(1600, 1, 19500, 0, &lv); CHECK(!strcmp(m.sub, "Waiting 1 s") && m.drop_left_ms == 500, "sub '%s' left %d", m.sub, m.drop_left_ms);
    m = at(1616, 1, 25000, 0, &lv); CHECK(m.drop_left_ms == 0 && !strcmp(m.sub, "Waiting 0 s"), "sub '%s'", m.sub);

    /* 7. toast after the drop */
    mp5_stall_reset();
    mp5_stall_toast("KIRA", 1000, 4000);
    mp5_stall_toast_tick(1100, &m); CHECK(m.toast && !strcmp(m.toast_text, "KIRA left. A computer player takes over."), "toast '%s'", m.toast_text);
    shot(dir, "stall_5_toast", &m);
    mp5_stall_toast_tick(5200, &m); CHECK(!m.toast, "toast expires");
    /* M5: own wording for the host change / resync notices and the resync banner (no Leave prompt) */
    mp5_stall_toast_text("KIRA is the host now.", 6000, 4000);
    mp5_stall_toast_tick(6100, &m); CHECK(m.toast && !strcmp(m.toast_text, "KIRA is the host now."), "host toast '%s'", m.toast_text);
    shot(dir, "stall_6_host_toast", &m);
    mp5_stall_toast_tick(10200, &m); CHECK(!m.toast, "host toast expires");
    mp5_stall_message("Getting back in sync", "The party goes on in a moment.", 1200, &m);
    CHECK(m.visible && !m.leave_offered && !strcmp(m.title, "Getting back in sync"), "resync banner '%s' leave %d", m.title, m.leave_offered);
    shot(dir, "stall_7_resync", &m);

    /* M5-4: rejoin offer on the dropped console, "is back" banner on the others */
    {
        int r;
        mp5_stall_reset(); mp5_stall_rejoin_reset();
        r = mp5_stall_rejoin_update(0, 100, MP5_STALL_PAD_A, &m);   /* A held when the window opens: nothing */
        CHECK(r == 0 && m.visible && m.offer && !strcmp(m.title, "Connection lost") && m.accept_vs == VS_CROSS && m.leave_vs == VS_CIRCLE, "offer r %d '%s'", r, m.title);
        shot(dir, "stall_8_rejoin_offer", &m);
        r = mp5_stall_rejoin_update(0, 150, 0, &m); CHECK(r == 0, "offer idle r %d", r);
        r = mp5_stall_rejoin_update(0, 200, MP5_STALL_PAD_A, &m); CHECK(r == 1, "A rejoins r %d", r);
        r = mp5_stall_rejoin_update(0, 250, 0, &m);
        r = mp5_stall_rejoin_update(0, 300, MP5_STALL_PAD_B, &m); CHECK(r == 2, "B leaves r %d", r);
        mp5_stall_rejoin_reset();
        r = mp5_stall_rejoin_update(1, 500, 0, &m);
        CHECK(r == 0 && m.visible && !m.offer && m.leave_offered && !strcmp(m.title, "Rejoining the party"), "waiting '%s'", m.title);
        shot(dir, "stall_9_rejoin_waiting", &m);
        r = mp5_stall_rejoin_update(1, 600, MP5_STALL_PAD_START, &m); CHECK(r == 2, "Start leaves while waiting r %d", r);
        r = mp5_stall_rejoin_update(1, 650, 0, &m); r = mp5_stall_rejoin_update(1, 700, MP5_STALL_PAD_A, &m); CHECK(r == 0, "A does nothing while waiting r %d", r);
        mp5_stall_rejoin_reset();
        mp5_stall_set_accept_glyph(VS_CIRCLE);
        r = mp5_stall_rejoin_update(0, 100, 0, &m); CHECK(m.accept_vs == VS_CIRCLE, "nintendo layout accept glyph %d", m.accept_vs);
        mp5_stall_set_accept_glyph(VS_CROSS);
        mp5_stall_toast_back("KIRA", 7000, 4000);
        mp5_stall_toast_tick(7100, &m); CHECK(m.toast && !strcmp(m.toast_text, "KIRA is back."), "back toast '%s'", m.toast_text);
        shot(dir, "stall_10_back_toast", &m);
        mp5_stall_toast_tick(11200, &m); CHECK(!m.toast, "back toast expires");
        mp5_stall_toast_back(NULL, 12000, 4000);
        mp5_stall_toast_tick(12100, &m); CHECK(!strcmp(m.toast_text, "A player is back."), "back toast without a name '%s'", m.toast_text);
        mp5_stall_toast_tick(20000, &m);
    }
    /* 8. glyph follows the control layout (Nintendo layout: B is Cross) */
    mp5_stall_reset();
    mp5_stall_set_leave_glyph(mp5_layout_source(1, 0, GCB_B));
    m = at(3500, 1, 3500, 0, &lv); CHECK(m.leave_vs == VS_CROSS, "nintendo layout leave glyph %d", m.leave_vs);
    shot(dir, "stall_6_leave_nintendo_layout", &m);
    mp5_stall_set_leave_glyph(mp5_layout_source(0, 0, GCB_B));

    /* 9. drawing: it only touches the buffer it is given; a transparent overlay stays transparent outside the banner; the frame changes */
    {
        static uint8_t ov[W * H * 4];
        size_t k, covered = 0, edge_alpha = 0;
        mp5_stall_reset();
        m = at(3500, 1, 3500, 0, &lv);
        mp5_stall_draw(&m, ov, W, H, W * 4);
        for (k = 0; k < (size_t) W * H; k++) if (ov[k * 4 + 3]) covered++;
        edge_alpha = ov[3];
        CHECK(covered > (size_t) W * H / 2, "overlay covers the frame (dim): %zu", covered);
        CHECK(edge_alpha > 100 && edge_alpha < 160, "dim alpha %zu", edge_alpha);
        CHECK(ov[(272 * W + 480) * 4 + 3] > 200, "panel is opaque in the middle");
        save_ppm(dir, "stall_overlay_alpha_as_rgb", ov, W, H);
        /* invisible model draws nothing */
        memset(ov, 0, sizeof ov);
        m = at(100, 0, -1, 0, &lv);
        mp5_stall_draw(&m, ov, W, H, W * 4);
        for (k = 0; k < sizeof ov; k++) if (ov[k]) break;
        CHECK(k == sizeof ov, "hidden banner drew pixels");
        /* other sizes and strides, tiny and odd buffers must not write outside */
        {
            static const int sz[][2] = { {480, 272}, {1920, 1088}, {640, 480}, {64, 64}, {97, 131} };
            for (i = 0; i < 5; i++) {
                int w = sz[i][0], h = sz[i][1], stride = w * 4 + 12;
                uint8_t* b = calloc((size_t) stride * (size_t) h + 64, 1);
                size_t j;
                memset(b + (size_t) stride * h, 0xAB, 64);
                m = at(3500, 1, 3500, 0, &lv);
                mp5_stall_draw(&m, b, w, h, stride);
                for (j = 0; j < 64; j++) if (b[(size_t) stride * h + j] != 0xAB) break;
                CHECK(j == 64, "overrun at %dx%d", w, h);
                for (int y = 0; y < h; y++) for (int x = w * 4; x < stride; x++) if (b[(size_t) y * stride + x]) { j = 0; }
                CHECK(j == 64, "stride padding touched at %dx%d", w, h);
                if (w == 480) save_ppm(dir, "stall_small_480x272", b, w, h);   /* stride differs: not a valid ppm of the picture, size check only */
                free(b);
            }
        }
    }
    printf("%s: %d checks, %d failed\n", fails ? "FAIL" : "PASS", checks, fails);
    return fails ? 1 : 0;
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* P12b/c host test: ping HUD model + drawing (port/net/ui/ping_hud.c) and the Online Settings hand-over (port/net/mp5net_settings.c) with stubbed engine calls.
 * usage: ping_hud_test <outdir>   writes ping_*.ppm; exit 0 when all checks pass. */
#include "ping_hud.h"
#include "mp5net_settings.h"
#include "mp5_settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define W 960
#define H 544
static uint8_t frame[W * H * 4];

/* stubs for the engine / service calls mp5net_settings_apply makes */
static int g_relay = -1, g_svc_delay = -1, g_eng_delay = -1;
void mp5svc_set_relay_only(int on) { g_relay = on; }
void mp5svc_set_input_delay(int f) { g_svc_delay = f; }
void mp5net_set_delay(int s) { g_eng_delay = s; }
static char g_acct_name[16], g_renamed[16]; static int g_deleted, g_busy;
const char* mp5svc_account_name(void) { return g_acct_name; }
void mp5svc_rename(const char* n) { snprintf(g_renamed, sizeof g_renamed, "%s", n); }
void mp5svc_delete_account(void) { g_deleted = 1; g_busy = 1; }
static int g_pumps, g_failed;
_Bool mp5svc_busy(void) { return g_busy != 0; }
void mp5svc_pump(void) { g_pumps++; }
int mp5svc_op_failed(void) { return g_failed; }
const char* mp5svc_error(void) { return "Something went wrong."; }   /* (what the client says when it has no error text) */

static void save_ppm(const char* dir, const char* name)
{
    char p[512]; FILE* f; int i;
    snprintf(p, sizeof p, "%s/%s.ppm", dir, name);
    f = fopen(p, "wb");
    if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", W, H);
    for (i = 0; i < W * H; i++) fwrite(frame + i * 4, 1, 3, f);
    fclose(f);
}
static void bg(void) { int i; for (i = 0; i < W * H; i++) { frame[i*4] = 70; frame[i*4+1] = 90; frame[i*4+2] = 120; frame[i*4+3] = 255; } }
static int changed(int x0, int y0, int x1, int y1)
{
    int x, y, n = 0;
    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) { const uint8_t* p = frame + (y * W + x) * 4; if (p[0] != 70 || p[1] != 90 || p[2] != 120) n++; }
    return n;
}

int main(int argc, char** argv)
{
    const char* dir = argc > 1 ? argv[1] : "/tmp/mp5_ping";
    Mp5PingIn in; Mp5PingModel m; int t, q;
    char buf[40];
    memset(&in, 0, sizeof in);

    /* ---- model ---- */
    in.rtt_ms = -1; in.quality = 0; in.now_ms = 0;
    mp5_ping_reset();
    mp5_ping_update(&in, 0, &m);  CHECK(!m.visible, "hidden when the row is off");
    mp5_ping_update(&in, 1, &m);  CHECK(m.visible && m.rtt_ms == -1 && !strcmp(m.line1, "-- ms"), "unknown rtt shows -- ms, got '%s'", m.line1);
    in.rtt_ms = 40; in.path_kind = 1; in.delay_frames = 3; in.now_ms = 100;
    mp5_ping_update(&in, 1, &m);  CHECK(m.rtt_ms == 40 && !strcmp(m.line1, "40 ms") && !strcmp(m.line2, "Direct  delay 3"), "first sample is shown at once: '%s' '%s'", m.line1, m.line2);
    in.rtt_ms = 140; in.now_ms = 200;   /* a spike: smoothing and the 500 ms update rate keep the shown number calm */
    mp5_ping_update(&in, 1, &m);  CHECK(m.rtt_ms == 40, "number changes at most twice a second (got %d)", m.rtt_ms);
    for (t = 300; t <= 4000; t += 100) { in.now_ms = t; mp5_ping_update(&in, 1, &m); }
    CHECK(m.rtt_ms >= 125 && m.rtt_ms <= 140, "follows a lasting change within ~3 s (got %d)", m.rtt_ms);
    in.rtt_ms = 5000; in.now_ms += 1000; for (t = 0; t < 60; t++) { in.now_ms += 500; mp5_ping_update(&in, 1, &m); }
    CHECK(m.rtt_ms == 999 && !strcmp(m.line1, "999 ms"), "capped at 999 ms");
    in.quality = 9; mp5_ping_update(&in, 1, &m);  CHECK(m.quality == 3, "quality clamped");
    in.path_kind = 3; in.delay_frames = 0; mp5_ping_update(&in, 1, &m); CHECK(!strcmp(m.line2, "Relay"), "relay, delay unknown: '%s'", m.line2);
    in.path_kind = 0; in.delay_frames = 4; mp5_ping_update(&in, 1, &m); CHECK(!strcmp(m.line2, "delay 4"), "delay only: '%s'", m.line2);
    mp5_ping_update(&in, 0, &m); mp5_ping_update(&in, 1, &m);
    CHECK(m.rtt_ms == 999, "re-enabled starts again from the first sample (got %d)", m.rtt_ms);   /* reset on disable, first sample shown */

    /* ---- drawing ---- */
    bg(); mp5_ping_draw(&m, frame, W, H, W * 4);   /* still the model of the last update: visible */
    CHECK(changed(0, 0, W / 2, H) == 0, "draws only in the right half");
    CHECK(changed(W - 200, 0, W, 60) > 300, "readout drawn in the top right corner");
    CHECK(changed(0, 100, W, H) == 0, "nothing below the corner");
    save_ppm(dir, "ping_a");
    for (q = 0; q < 4; q++) {
        char nm[32];
        Mp5PingModel mm; memset(&mm, 0, sizeof mm);
        mm.visible = 1; mm.quality = q; snprintf(mm.line1, sizeof mm.line1, "%d ms", 30 + 90 * q); snprintf(mm.line2, sizeof mm.line2, q == 0 ? "Direct  delay 2" : q == 3 ? "Relay  delay 6" : "Internet  delay 4");
        bg(); mp5_ping_draw(&mm, frame, W, H, W * 4); snprintf(nm, sizeof nm, "ping_q%d", q); save_ppm(dir, nm);
        CHECK(changed(W - 200, 0, W, 60) > 300, "quality %d drawn", q);
    }
    { Mp5PingModel off; memset(&off, 0, sizeof off); bg(); mp5_ping_draw(&off, frame, W, H, W * 4); CHECK(changed(0, 0, W, H) == 0, "invisible model draws nothing"); }
    { static uint8_t small[480 * 272 * 4]; Mp5PingModel mm; memset(&mm, 0, sizeof mm); mm.visible = 1; strcpy(mm.line1, "42 ms"); strcpy(mm.line2, "Direct  delay 3");
      memset(small, 0, sizeof small); mp5_ping_draw(&mm, small, 480, 272, 480 * 4);
      { int n = 0, i; for (i = 0; i < 480 * 272; i++) if (small[i * 4 + 3]) n++; CHECK(n > 100, "scales to a transparent 480x272 overlay (%d px)", n); } }

    /* ---- Online Settings -> net layer ---- */
    remove("/tmp/mp5_ping_test.ini");
    mp5s_set_path("/tmp/mp5_ping_test.ini"); mp5s_load(); mp5s_reset();
    CHECK(mp5net_settings_delay() == 0 && !mp5net_settings_relay_only(), "defaults: Auto, direct allowed");
    CHECK(!strcmp(mp5net_settings_name(buf, sizeof buf, "Acct"), "Acct") && !strcmp(mp5net_settings_name(buf, sizeof buf, NULL), "Player"), "name falls back to the account, then Player");
    mp5s_set(MP5S_DELAY, 3); mp5s_set(MP5S_CONNECTION, 1); mp5s_set_player_name("Kira");
    CHECK(mp5net_settings_delay() == 3 && mp5net_settings_relay_only(), "delay row 3 = 3 frames, relay on");
    CHECK(!strcmp(mp5net_settings_name(buf, sizeof buf, "Acct"), "Kira"), "player name wins over the account name");
    mp5net_settings_apply();
    CHECK(g_relay == 1 && g_svc_delay == 3 && g_eng_delay == 3, "apply reaches service client and engine (%d %d %d)", g_relay, g_svc_delay, g_eng_delay);
    mp5s_save(); mp5s_load();
    CHECK(mp5net_settings_delay() == 3 && mp5net_settings_relay_only() && !strcmp(mp5s_player_name(), "Kira"), "values survive a restart");
    CHECK(!mp5net_settings_has_account() && mp5net_settings_delete_account() < 0 && !g_deleted, "no account: nothing to delete");
    strcpy(g_acct_name, "KIRA"); mp5net_settings_apply();
    CHECK(!strcmp(g_renamed, "Kira"), "apply renames the account to the player name");
    CHECK(mp5net_settings_has_account() && mp5net_settings_delete_account() == 0 && g_deleted, "delete reaches the service client");
    { const char* e = "x"; CHECK(mp5net_settings_account_busy(&e) == 1 && !e[0], "busy while the delete runs"); g_busy = 0; CHECK(mp5net_settings_account_busy(&e) == 0 && !e[0] && g_pumps == 2, "done without an error sentence, and the service client was pumped");
      g_failed = 1; CHECK(mp5net_settings_account_busy(&e) == 0 && e[0], "a failure has its sentence"); g_failed = 0; }
    mp5s_set(MP5S_DELAY, 0); mp5s_set(MP5S_CONNECTION, 0); mp5net_settings_apply();
    CHECK(g_relay == 0 && g_svc_delay == 0 && g_eng_delay == 0, "back to Auto reaches the engine as 0");
    mp5s_reset(); mp5s_save();

    printf("ping_hud_test: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}

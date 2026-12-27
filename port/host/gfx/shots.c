/* P5-B: picture output for the host build. Options (parsed by host_main.c):
 *   --shots DIR --shot-every N --shot-at f1,f2,...   PNG of the presented frame (gxglue_request_png) into DIR as fNNNNN.png
 *   --render WxH                                      back end render size (default: the GC EFB 640x480; Vita 960x544)
 * Needs MP5_GX_BACKEND=gl (the null back end draws nothing; the PNG is then black/absent). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "gxglue.h"

static char s_dir[512];
static long s_every;
static long s_at[256]; static int s_nat;

int host_gfx_render_w, host_gfx_render_h;     /* read by host_gx_init */

void host_gfx_set_shots_dir(const char *d) { snprintf(s_dir, sizeof s_dir, "%s", d); mkdir(d, 0755); }
void host_gfx_set_every(long n) { s_every = n; }
void host_gfx_set_at(const char *list) {
    char *c = strdup(list), *sv = 0;
    for (char *t = strtok_r(c, ",", &sv); t && s_nat < 256; t = strtok_r(0, ",", &sv)) s_at[s_nat++] = atol(t);
    free(c);
}
void host_gfx_set_render(const char *wxh) { if (sscanf(wxh, "%dx%d", &host_gfx_render_w, &host_gfx_render_h) != 2) host_gfx_render_w = host_gfx_render_h = 0; }

/* MP5_SKIP_FORCE=n (n > 1; port/skip_draw.h) draws one step in n, which makes a long route with a software OpenGL many times faster.  A picture then
 * needs the steps before it drawn too (screen copies, water): it is asked for SHOT_LEAD steps early. */
#define SHOT_LEAD 24
extern void PortDrawRequire(int steps) __attribute__((weak));
static char s_wait_name[64][128]; static long s_wait_at[64]; static int s_nwait;
static long s_frame;
static int undrawn_steps(void) { static int n = -1; if (n < 0) { const char *e = getenv("MP5_SKIP_FORCE"); n = e ? atoi(e) : 0; } return n > 1 && PortDrawRequire; }

/* P5-A: "shot NAME" in a pad script: PNG of the next presented frame as NAME.png in the shots dir (default /tmp/mp5shots). */
void host_gfx_shot_now(const char *name) {
    if (!s_dir[0]) { snprintf(s_dir, sizeof s_dir, "%s", getenv("MP5_SHOTS") ? getenv("MP5_SHOTS") : "/tmp/mp5shots"); mkdir(s_dir, 0755); }
    if (undrawn_steps() && s_nwait < 64) {
        snprintf(s_wait_name[s_nwait], sizeof s_wait_name[0], "%s", name); s_wait_at[s_nwait++] = s_frame + SHOT_LEAD;
        PortDrawRequire(SHOT_LEAD + 4);
        return;
    }
    char p[640]; snprintf(p, sizeof p, "%s/%s.png", s_dir, name);
    gxglue_request_png(p);
}

/* Called from PortFrameBegin with the number of the frame about to run: the next display copy (end of that frame) is written. */
void host_gfx_frame_begin(long frame) {
    s_frame = frame;
    if (!s_dir[0]) return;
    if (undrawn_steps()) {
        int early = (s_every > 0 && (frame + SHOT_LEAD) % s_every == 0);
        for (int i = 0; i < s_nat; i++) if (s_at[i] == frame + SHOT_LEAD) early = 1;
        if (early) PortDrawRequire(SHOT_LEAD + 4);
        for (int i = 0; i < s_nwait; i++)
            if (s_wait_at[i] <= frame) {
                char p[640]; snprintf(p, sizeof p, "%s/%s.png", s_dir, s_wait_name[i]);
                gxglue_request_png(p);
                --s_nwait; memmove(&s_wait_at[i], &s_wait_at[i + 1], (size_t) (s_nwait - i) * sizeof s_wait_at[0]);
                memmove(s_wait_name[i], s_wait_name[i + 1], (size_t) (s_nwait - i) * sizeof s_wait_name[0]);
                return;
            }
    }
    int due = (s_every > 0 && frame % s_every == 0);
    for (int i = 0; i < s_nat; i++) if (s_at[i] == frame) due = 1;
    if (!due) return;
    char p[640]; snprintf(p, sizeof p, "%s/f%05ld.png", s_dir, frame);
    gxglue_request_png(p);
}

/* Host build has no Vita UI layer (port/vita/src/ui/prompts.c); window.c calls this hook, so keep the original icons. */
struct ANIMDATA_; 
__attribute__((weak)) void mp5_prompts_patch_icons(void *anim, short *w, short *cx) { (void) anim; (void) w; (void) cx; }

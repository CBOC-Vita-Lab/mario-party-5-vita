/* E3: widescreen state and per-scene policy (see port/include/port/widescreen.h, port/reports/e3-widescreen.md). */
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port/widescreen.h"
#include "port/aspect.h"
#include "port/ws_overrides.h"

/* module names in ovl_table.h order (same order as the game's OMOVL enum) */
#define DLL(name) #name,
static const char *const s_ovlName[] = {
#include "ovl_table.h"
    0
};
#undef DLL
#define OVL_COUNT ((int)(sizeof s_ovlName / sizeof s_ovlName[0]) - 1)

static int s_mode = -1;      /* -1: not set by code */
static int s_envMode = -1;   /* -1: environment not read yet */
static int s_wide;           /* the current picture */
static int s_last = -1;
static int s_ovl = -1;       /* module of the current picture */
static int s_split;          /* WS2: the picture has split-screen viewports and is drawn wide anyway */
extern int mp5s_hud_edges(void) __attribute__((weak));
extern int mp5s_movies_fill(void) __attribute__((weak));
extern int HuTHPFullScreenCheck(void) __attribute__((weak));   /* a full-screen (sprite) THP movie is loaded (src/game/thpmain.c) */
static volatile int s_presentWide;
static volatile int s_presentPillarBlack;
static int s_pillarStyle = -1;

void port_present_set_wide(int wide) { s_presentWide = wide != 0; }
int port_present_is_wide(void) { return s_presentWide; }
int port_present_is_pillar_black(void) { return s_presentPillarBlack; }
int port_present_pillar_style(void)
{
    if (s_pillarStyle < 0) {
        const char *e = MP5_TEST_ENV("MP5_PILLAR");
        s_pillarStyle = (e && !strcasecmp(e, "black")) ? PORT_PILLAR_BLACK : PORT_PILLAR_EDGE_BLUR;
    }
    if (s_presentPillarBlack) return PORT_PILLAR_BLACK;
    return s_pillarStyle;
}

/* the player's Aspect setting (port/config/mp5_settings.c; weak: absent in the unit tests) */
extern int mp5s_widescreen_mode(void) __attribute__((weak));

void PortWsSetMode(int mode) { s_mode = mode < 0 ? 0 : (mode > 2 ? 2 : mode); }

/* Switch, strongest first: env MP5_ASPECT=16:9|4:3 (default 16:9); env MP5_WIDESCREEN=0|1|2 (testing: 2 = every scene wide, ignoring the pillar table);
 * PortWsSetMode() by code (window.c, from the player's setting at start); the Settings page's Aspect row (read live, so changing it takes effect on the next picture). */
int PortWsGetMode(void)
{
    if (s_envMode < 0) {
        const char *a = MP5_TEST_ENV("MP5_ASPECT"), *w = MP5_TEST_ENV("MP5_WIDESCREEN");
        s_envMode = 9;   /* 9: no environment choice */
        if (a && *a) {
            if (!strcmp(a, "4:3") || !strcmp(a, "4x3") || !strcasecmp(a, "off")) s_envMode = 0;
            else if (!strcmp(a, "16:9") || !strcmp(a, "16x9") || !strcasecmp(a, "on")) s_envMode = w && atoi(w) == 2 ? 2 : 1;
        } else if (w && *w) {
            s_envMode = atoi(w) < 0 ? 0 : (atoi(w) > 2 ? 2 : atoi(w));
        }
    }
    if (s_envMode != 9) return s_envMode;
    if (s_mode >= 0) return s_mode;
    return mp5s_widescreen_mode ? mp5s_widescreen_mode() : 1;
}

/* ---- per module decision ----------------------------------------------------------------------------------------------------------------
 * WS1: 16:9 (native) is the default in EVERY scene.  The old "pillar list" (modules whose 2D plates / fixed layouts were drawn for the 4:3 frame:
 * boot logos, file select, party setup, instructions, results, save plates, memory-card pages ...) is now the behaviour of Settings > Aspect "4:3 (original)":
 * that mode draws every scene 4:3 with bars.  Per-scene layout fixes for 16:9 are in ws_overrides.c. */
int PortWsSceneAllowsWide(int ovl)
{
    return ovl >= -1;
}

int PortWsViewportIsFull(float x, float y, float w, float h)
{
    return x <= 0.5f && y <= 0.5f && w >= 639.5f && h >= 479.5f;
}

int PortWsViewportBlocksWide(float x, float y, float w, float h)
{
    /* WS2 hook: a split-screen picture (partial viewports) stays 4:3 until ws_overrides.c says otherwise (PortWsOverrideBlocked / PORT_WSF_SPLIT_WIDE) */
    if (PortWsViewportIsFull(x, y, w, h)) return 0;
    return w * h >= 0.15f * 640.0f * 480.0f;   /* split-screen quarters and bigger; small capture cameras do not count */
}

/* WS2: a partial viewport that is on screen (split-screen quarter / strip, not a small capture camera) in a wide picture: its horizontal view is widened like a
 * full-frame camera's (the whole 640x480 EFB is stretched to 960x544, so every visible viewport is stretched by PORT_WS_SCALE and needs the matching aspect). */
int PortWsViewportWidens(float x, float y, float w, float h)
{
    /* HUDWS: every partial viewport of a minigame is on screen (read from code: none is a capture camera), also while it is still small: Curtain Call's inset
     * picture (m547) and split views that slide in were drawn 32 % too wide until they passed the size test below */
    if (PortWsSceneFlags(PortWsOvlName(s_ovl)) & PORT_WSF_INSET) return PortWsViewportIsFull(x, y, w, h);
    if (w > 0.0f && h > 0.0f && PortWsIsMinigame()) return 1;
    return PortWsViewportIsFull(x, y, w, h) || w * h >= 0.15f * 640.0f * 480.0f;
}

int PortWsViewportInset(int cameraNo, float x, float y, float w, float h)
{
    return s_wide && cameraNo >= 3 && !PortWsViewportIsFull(x, y, w, h) && (PortWsSceneFlags(PortWsOvlName(s_ovl)) & PORT_WSF_INSET);
}

static int s_wideFrame;      /* s_wide of the whole picture; s_wide is 0 during the camera pass of a picture that is copied out of the EFB */

void PortWsCameraBegin(int cameraNo, float x, float y, float w, float h)
{
    s_wide = s_wideFrame;
    if (s_wide && cameraNo < 3 && !PortWsViewportIsFull(x, y, w, h) && (PortWsSceneFlags(PortWsOvlName(s_ovl)) & PORT_WSF_INSET)) s_wide = 0;
}

void PortWsCameraEnd(void) { s_wide = s_wideFrame; }

void PortWsInsetX(float* x, float* w)
{
    if (*x <= 0.0f && *x + *w >= 640.0f) return;
    *x = 320.0f + (*x - 320.0f) / PORT_WS_SCALE;
    *w /= PORT_WS_SCALE;
}

void PortWsFrameBegin(int ovl, int blocked)
{
    int mode = PortWsGetMode();
    s_split = 0;
    if (blocked && ovl >= 0 && ovl < OVL_COUNT) { blocked = PortWsOverrideBlocked(s_ovlName[ovl], blocked); s_split = !blocked && !(PortWsSceneFlags(s_ovlName[ovl]) & PORT_WSF_INSET); }
    s_ovl = ovl;
    int wide = mode != 0 && !blocked && (mode == 2 || PortWsSceneAllowsWide(ovl));
    if (wide != s_wide || ovl != s_last) {
        if (MP5_TEST_ENV("MP5_WS_LOG"))
            fprintf(stderr, "[ws] ovl %d (%s): %s%s\n", ovl, ovl >= 0 && ovl < OVL_COUNT ? s_ovlName[ovl] : "none", wide ? "WIDE" : "4:3", blocked ? " (partial viewport)" : "");
        s_last = ovl;
    }
    /* WS5: a scene whose content is a fixed 4:3 picture is drawn 4:3 (the present layer fills its bars with the blurred edge columns) */
    const unsigned sceneFlags = (ovl >= 0 && ovl < OVL_COUNT) ? PortWsSceneFlags(s_ovlName[ovl]) : 0u;
    if (wide && (sceneFlags & PORT_WSF_FIXED_43)) wide = 0;
    /* WS1: Settings > Movies = Fit: while a movie plays the picture is 4:3 (blurred sides) instead of zoomed to fill */
    if (wide && HuTHPFullScreenCheck && HuTHPFullScreenCheck() && mp5s_movies_fill && !mp5s_movies_fill()) wide = 0;
    s_wide = s_wideFrame = wide;
    s_presentPillarBlack = (!wide && (sceneFlags & PORT_WSF_PILLAR_BLACK)) ? 1 : 0;
    port_present_set_wide(wide);
}

int PortWsActive(void) { return s_wide; }
float PortWsScale(void) { return s_wide ? PORT_WS_SCALE : 1.0f; }
float PortWsPad(void) { return s_wide ? PORT_WS_PAD : 0.0f; }
float PortWsAspect(float a) { return a * PortWsScale(); }

static int ws_proj_on(void)   /* MP5_WS_PROJ=0: before/after pictures */
{
    static int on = -1;
    if (on < 0) { const char* e = MP5_TEST_ENV("MP5_WS_PROJ"); on = !(e && *e == '0'); }
    return on;
}
float PortWsViewAspect(float a, float x, float y, float w, float h)
{
    return s_wide && ws_proj_on() && PortWsViewportWidens(x, y, w, h) ? a * PORT_WS_SCALE : a;
}
float PortWsCoverScale(void) { return s_wide && ws_proj_on() ? PORT_WS_SCALE : 1.0f; }

float PortWsEfbX(float x)
{
    /* sprite ortho spans [-pad, 576+pad] (wide) or [0, 576] over the 640 px EFB */
    return (x + PortWsPad()) * (640.0f / (PORT_WS_LOGICAL_W + 2.0f * PortWsPad()));
}
float PortWsEfbY(float y) { return y; }   /* vertical: 480 logical rows = 480 EFB rows */
/* a sprite scissor the game computed for its 4:3 layout (EFB columns = logical * 640/576): move it to where those sprites are drawn in a wide picture.
 * An edge that is already at the side of the frame stays there.  MP5_WS_SCISSOR=0: the old rectangle, for before/after pictures. */
void PortWsScissorX(float* x, float* w)
{
    static int off = -1;
    float x0 = *x, x1 = *x + *w;
    if (off < 0) { const char* e = MP5_TEST_ENV("MP5_WS_SCISSOR"); off = e && *e == '0'; }
    if (off || !s_wide || *w <= 0.0f) return;
    if (x0 > 0.0f) x0 = PortWsEfbX(x0 * (PORT_WS_LOGICAL_W / 640.0f));
    if (x1 < 640.0f) x1 = PortWsEfbX(x1 * (PORT_WS_LOGICAL_W / 640.0f));
    *x = x0; *w = x1 > x0 ? x1 - x0 : 0.0f;
}
float PortWsEfbPad(void) { return s_wide ? 640.0f * (PORT_WS_SCALE - 1.0f) * 0.5f : 0.0f; }

/* ---- WS1: where a 2D element goes in a 16:9 picture ------------------------------------------------------------------------------------------
 * Sprite space is 0..576 x 0..480 for the 4:3 layout; in a wide picture it spans -PAD..576+PAD.  Each sprite group (window, HUD block, plate) is placed as a
 * whole: x' = 288 + (x - 288) * scale + shift.  PortWsGroupBegin() is called once per picture, then PortWsGroupSet() per group with the group's 4:3 horizontal
 * extent; the drawing code reads the result with PortWsGroupXform(). */
#define WS_GRP_MAX 256
static float s_gShift[WS_GRP_MAX], s_gScale[WS_GRP_MAX];
static unsigned char s_gExt[WS_GRP_MAX];
static int s_logPlace = -1;

static const char* ws_scene_name(void) { return s_ovl >= 0 && s_ovl < OVL_COUNT ? s_ovlName[s_ovl] : NULL; }

void PortWsGroupBegin(void)
{
    for (int i = 0; i < WS_GRP_MAX; i++) { s_gShift[i] = 0.0f; s_gScale[i] = 1.0f; s_gExt[i] = 0; }
}

/* classify one element: 4:3 extent [minx, maxx], returns the PORT_WSA_* decision and fills shift / scale */
static int ws_place(int group, int forced, int path, float minx, float maxx, float* shift, float* scale)
{
    const char* scene = ws_scene_name();
    unsigned fl = PortWsSceneFlags(scene);
    float w = maxx - minx, cx = 0.5f * (minx + maxx);
    int a = forced != PORT_WSA_AUTO ? forced : PortWsOverrideAnchor(scene, group, path, cx);
    int edges = !(fl & PORT_WSF_HUD_CENTRED) && (mp5s_hud_edges ? mp5s_hud_edges() : 1);
    *shift = 0.0f; *scale = 1.0f;
    if (a == PORT_WSA_AUTO) {
        if (!(path & 4) && w >= PORT_WS_LOGICAL_W - 0.5f && minx <= 8.0f && maxx >= PORT_WS_LOGICAL_W - 8.0f) a = (fl & PORT_WSF_NO_FILL) ? PORT_WSA_CENTRE : PORT_WSA_FILL;
        else if (s_split && !(fl & PORT_WSF_NO_SPREAD)) a = PORT_WSA_SPREAD;   /* WS2: split screen: HUD follows its quarter */
        else if (!edges) a = PORT_WSA_CENTRE;
        else if (cx < PORT_WS_LOGICAL_W / 3.0f) a = PORT_WSA_LEFT;
        else if (cx > PORT_WS_LOGICAL_W * 2.0f / 3.0f) a = PORT_WSA_RIGHT;
        else a = PORT_WSA_CENTRE;
    }
    switch (a) {
    case PORT_WSA_LEFT:  *shift = -PORT_WS_PAD; break;
    case PORT_WSA_RIGHT: *shift = PORT_WS_PAD; break;
    case PORT_WSA_HUD_L: *shift = edges ? -PORT_WS_PAD : 0.0f; break;
    case PORT_WSA_HUD_R: *shift = edges ? PORT_WS_PAD : 0.0f; break;
    case PORT_WSA_FILL:  *scale = (PORT_WS_LOGICAL_W + 2.0f * PORT_WS_PAD) / PORT_WS_LOGICAL_W; break;
    case PORT_WSA_FILL_L:   /* left edge out to -PAD, right edge fixed: x' = maxx + (x - maxx) * scale */
        if (w > 1.0f) { *scale = (w + PORT_WS_PAD) / w; *shift = (maxx - 288.0f) * (1.0f - *scale); }
        break;
    case PORT_WSA_SPREAD: *shift = (cx - 288.0f) * (PORT_WS_SCALE - 1.0f); break;   /* WS2 */
    case PORT_WSA_SLIDE: {
        float d = cx - 288.0f, k = ((d < 0.0f ? -d : d) - 212.0f) / 100.0f;
        if (k > 0.0f) *shift = (d < 0.0f ? -PORT_WS_PAD : PORT_WS_PAD) * (k > 1.0f ? 1.0f : k);
        break;
    }
    case PORT_WSA_FILL_R:   /* right edge out to 576+PAD, left edge fixed */
        if (w > 1.0f) { *scale = (w + PORT_WS_PAD) / w; *shift = (minx - 288.0f) * (1.0f - *scale); }
        break;
    default: break;
    }
    return a;
}

void PortWsGroupSet(int group, int path, float minx, float maxx)
{
    float sh, sc;
    int a;
    if (!s_wide || group < 0 || group >= WS_GRP_MAX) return;
    a = ws_place(group, PORT_WSA_AUTO, path, minx, maxx, &sh, &sc);
    s_gShift[group] = sh; s_gScale[group] = sc; s_gExt[group] = (a == PORT_WSA_EXTEND);
    if (s_logPlace < 0) { const char* e = MP5_TEST_ENV("MP5_WS_LOG"); s_logPlace = (e && atoi(e) >= 2) ? 1 : 0; }
    if (s_logPlace) {
        static float lastMin[WS_GRP_MAX], lastMax[WS_GRP_MAX]; static int lastA[WS_GRP_MAX], lastOvl[WS_GRP_MAX];
        if (lastMin[group] != minx || lastMax[group] != maxx || lastA[group] != a + 1 || lastOvl[group] != s_ovl) {
            lastMin[group] = minx; lastMax[group] = maxx; lastA[group] = a + 1; lastOvl[group] = s_ovl;
            fprintf(stderr, "[ws] %s grp %d x %.0f..%.0f (w %.0f) -> anchor %d shift %.1f scale %.3f\n", ws_scene_name() ? ws_scene_name() : "?", group, minx, maxx, maxx - minx, a, sh, sc);
        }
    }
}

/* HUDWS: placement of a single element (a sprite of the shared esprite group, a score window, a group with an anchor set by its code) */
void PortWsPlace(int group, int anchor, int path, float minx, float maxx, float* shift, float* scale)
{
    *shift = 0.0f; *scale = 1.0f;
    if (s_wide) ws_place(group, anchor, path, minx, maxx, shift, scale);
}

void PortWsGroupForce(int group, float shift, float scale)
{
    if (!s_wide || group < 0 || group >= WS_GRP_MAX) return;
    s_gShift[group] = shift; s_gScale[group] = scale; s_gExt[group] = 0;
}

const char* PortWsOvlName(int ovl) { return ovl >= 0 && ovl < OVL_COUNT ? s_ovlName[ovl] : NULL; }

int PortWsIsMinigame(void)
{
    const char* o = ws_scene_name();
    if (PortWsSceneFlags(o) & PORT_WSF_SPLIT_WIDE) return 1;   /* Super Duel's battle: built like one */
    return o && (o[0] == 'm' || o[0] == 'M') && (o[1] == '4' || o[1] == '5') && o[2] >= '0' && o[2] <= '9' && o[3] >= '0' && o[3] <= '9';
}

int PortWsGroupExtend(int group) { return s_wide && group >= 0 && group < WS_GRP_MAX && s_gExt[group]; }

/* the group's placement; text blocks (window text) ask with PORT_WSP_TEXT through PortWsGroupXformText, which honours text-only override rows */
void PortWsGroupXform(int group, float* shift, float* scale)
{
    if (!s_wide || group < 0 || group >= WS_GRP_MAX) { *shift = 0.0f; *scale = 1.0f; return; }
    *shift = s_gShift[group]; *scale = s_gScale[group];
}

/* WS3: the horizontal shift (sprite px, 0 in a 4:3 picture) the group got last frame.  3D objects placed from a sprite group's 4:3 position (portraits, bubbles)
 * add it to the 2D x before Hu3D2Dto3D so they follow their panel. */
float PortWsGroupShift(int group)
{
    float sh, sc;
    PortWsGroupXform(group, &sh, &sc);
    return sh;
}

/* apply x' = 288 + (x-288)*scale + shift to a 3x4 model-view matrix that maps to sprite space (row 0 is the x output) */
void PortWsMtxPlace(float m[3][4], float shift, float scale)
{
    if (shift == 0.0f && scale == 1.0f) return;
    m[0][0] *= scale; m[0][1] *= scale; m[0][2] *= scale;
    m[0][3] = 288.0f + (m[0][3] - 288.0f) * scale + shift;
}

/* WS1 movies: Fill.  A movie that covers the 4:3 frame (sprite space 576x480 after its matrix m) is zoomed uniformly by PORT_WS_SCALE about the frame centre,
 * so it covers the 16:9 picture and about 12% of the height is cut at the top and at the bottom.  w, h: the movie's size in the matrix's input space.
 * Returns 1 when m was changed.  No-op unless the picture is wide and Settings > Movies is Fill. */
int PortWsMovieFill(float m[3][4], float w, float h)
{
    float k = PORT_WS_SCALE, pw, ph;
    if (!s_wide || (mp5s_movies_fill && !mp5s_movies_fill())) return 0;
    pw = w * (m[0][0] < 0 ? -m[0][0] : m[0][0]);
    ph = h * (m[1][1] < 0 ? -m[1][1] : m[1][1]);
    if (pw < 0.9f * PORT_WS_LOGICAL_W || ph < 0.9f * 480.0f) return 0;   /* a movie in a window / thumbnail keeps its size */
    for (int c = 0; c < 3; c++) { m[0][c] *= k; m[1][c] *= k; }
    m[0][3] = 288.0f + (m[0][3] - 288.0f) * k;
    m[1][3] = 240.0f + (m[1][3] - 240.0f) * k;
    return 1;
}

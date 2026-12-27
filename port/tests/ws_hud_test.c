/* 16:9 HUD placement (sprman.c HuSprBegin + widescreen.c) on fake sprites laid out like the minigames' own: checks that a score window and everything in it
 * get the same shift, that split lines stand where the views meet, and that START / FINISH letters stay together.  Run: port/tests/ws_hud_test.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <math.h>
#include "game/sprite.h"
#include "game/esprite.h"
#include "port/widescreen.h"
#include "port/ws_overrides.h"

static HUSPRGRPID espGid;
HUSPRGRPID espGrpIDGet(void) { return espGid; }
void *HuMemDirectMalloc(HEAPID heap, s32 size) { return calloc(1, size); }
void HuMemDirectFree(void *p) { free(p); }

void HuSprExecLayerInit(void) { }
void OSReport(const char *f, ...) { }

static int fails;
#define CHECK(c, ...) do { if(!(c)) { fails++; printf("  FAIL: " __VA_ARGS__); printf("\n"); } } while(0)

static ANIMDATA *Anim(int w, int h)
{
    ANIMDATA *a = calloc(1, sizeof(*a)); ANIMLAYER *l = calloc(1, sizeof(*l));
    a->bank = calloc(1, sizeof(*a->bank)); a->bank->frame = calloc(1, sizeof(*a->bank->frame)); a->pat = calloc(1, sizeof(*a->pat)); a->bmp = calloc(1, sizeof(*a->bmp));
    a->bankNum = a->patNum = a->bmpNum = 1; a->useNum = 1000; a->bank->timeNum = 1;
    a->pat->layerNum = 1; a->pat->layer = l; a->pat->sizeX = w; a->pat->sizeY = h; a->pat->centerX = w/2; a->pat->centerY = h/2;
    l->vtx[2] = l->vtx[4] = w; l->vtx[5] = l->vtx[7] = h;
    return a;
}
static void Dummy(HUSPRITE *sp) { }
static HUSPRGRPID Win(int w, int h, float x, float y)   /* MgScoreWinCreate */
{
    HUSPRGRPID g = HuSprGrpCreate(1); HUSPRID s = HuSprFuncCreate(Dummy, 100); ANIMDATA *bg = Anim(1, 1);
    bg->bmp->sizeX = ((w+7)&~7)/8; bg->bmp->sizeY = ((h+7)&~7)/8;
    HuSprGrpMemberSet(g, 0, s); HuSprData[s].bg = bg; HuSprGrpPosSet(g, x, y); return g;
}
static HUSPRGRPID Grp(int n, int w, float x0, float dx, float x, float y)
{
    HUSPRGRPID g = HuSprGrpCreate(n); int i;
    for(i=0; i<n; i++) { HuSprGrpMemberSet(g, i, HuSprCreate(Anim(w, w), 0, 0)); HuSprPosSet(g, i, x0+dx*i, 0); }
    HuSprGrpPosSet(g, x, y); return g;
}
static int espN;
static int Esp(int w, int h, float x, float y) { int m = espN++; HuSprGrpMemberSet(espGid, m, HuSprCreate(Anim(w, h), 0, 0)); HuSprPosSet(espGid, m, x, y); return m; }
static HUSPRITE *Spr(HUSPRGRPID g, int m) { return &HuSprData[HuSprGrpData[g].sprId[m]]; }
static float Sh(HUSPRGRPID g, int m) { float s, k; Spr(g, m)->groupMtx = &HuSprGrpData[g].mtx; HuSprWsXform(Spr(g, m), &s, &k); return s; }
/* where a sprite's centre lands in a 600 px wide picture (the coordinates of the photo sheets) */
static float X600(HUSPRGRPID g, int m)
{
    float s, k, x = HuSprGrpData[g].mtx[0][3]+Spr(g, m)->pos.x; Sh(g, m); HuSprWsXform(Spr(g, m), &s, &k);
    return (288+(x-288)*k+s+PORT_WS_PAD)*600.0f/(576+2*PORT_WS_PAD);
}
static int Ovl(const char *n) { int i; for(i=0; PortWsOvlName(i); i++) if(!strcasecmp(PortWsOvlName(i), n)) return i; printf("no module %s\n", n); exit(1); }
static void Begin(const char *title) { printf("%s\n", title); HuSprInit(); espGid = HuSprGrpCreate(HUSPR_MAX); espN = 0; }
static void Run(const char *ovl, int split) { PortWsFrameBegin(Ovl(ovl), split); HuSprBegin(); }

int main(void)
{
    int i, j;
    PortWsSetMode(1);
    Begin("m579 (idx 78): window, icon group, score group");
    {
        static const float p[4][2] = { { 55, 59 }, { 521, 59 }, { 55, 422 }, { 521, 422 } }; HUSPRGRPID w[4], ic[4], sc[4];
        for(i=0; i<4; i++) { w[i] = Win(0x50, 0x28, p[i][0], p[i][1]); ic[i] = Grp(1, 24, -21, 0, p[i][0], p[i][1]); sc[i] = Grp(2, 20, 0, 20, p[i][0]+3, p[i][1]); }
        Run("m579dll", 0);
        for(i=0; i<4; i++) { CHECK(Sh(w[i], 0) == Sh(ic[i], 0) && Sh(w[i], 0) == Sh(sc[i], 1) && fabsf(Sh(w[i], 0)) > 90, "panel %d: %.1f %.1f %.1f", i, Sh(w[i], 0), Sh(ic[i], 0), Sh(sc[i], 0)); printf("  panel %d at %.0f of 600\n", i, X600(w[i], 0)); }
    }
    Begin("m529 (idx 28): windows + scores, crown esprite + record");
    {
        HUSPRGRPID a = Win(0x40, 0x28, 48, 60), b = Win(0x40, 0x28, 528, 60), c = Win(0x48, 0x28, 288, 416), sa = Grp(2, 20, 0, 20, 38, 60), sb = Grp(2, 20, 0, 20, 518, 60); int cr = Esp(24, 24, 269, 416);
        Run("m529dll", 0);
        CHECK(Sh(a, 0) == Sh(sa, 0) && Sh(a, 0) < -90, "left"); CHECK(Sh(b, 0) == Sh(sb, 0) && Sh(b, 0) > 90, "right"); CHECK(Sh(c, 0) == 0 && Sh(espGid, cr) == 0, "record");
    }
    Begin("m572 (idx 71): four windows, three esprites and a score group each");
    {
        static const float x[4] = { 71, 191, 385, 505 }; HUSPRGRPID w[4], sc[4]; int e[4][3];
        for(i=0; i<4; i++) { w[i] = Win(0x70, 0x28, x[i], 60); sc[i] = Grp(2, 20, 0, 20, x[i]+22, 60); e[i][0] = Esp(24, 24, x[i]-38, 60); e[i][1] = Esp(24, 24, x[i]-15, 60); e[i][2] = Esp(16, 16, x[i]+4, 60); }
        Run("m572dll", 0);
        for(i=0; i<4; i++) { for(j=0; j<3; j++) CHECK(Sh(espGid, e[i][j]) == Sh(w[i], 0), "panel %d esprite %d: %.1f, window %.1f", i, j, Sh(espGid, e[i][j]), Sh(w[i], 0)); CHECK(Sh(sc[i], 0) == Sh(w[i], 0), "panel %d score", i); printf("  window %d at %.0f of 600\n", i, X600(w[i], 0)); }
    }
    Begin("m547 (idx 46): record window, crown; parked and frame esprites");
    {
        HUSPRGRPID w = Win(0x78, 0x28, 288, 68), s = Grp(4, 12, 0, 12, 259, 60); int cr = Esp(20, 20, 238, 60), pk = Esp(32, 32, -100, 0), f = Esp(3, 480, 432, 240); HuSprWsSet(espGid, f, PORT_WSA_FILL);
        Run("m547dll", 0);
        CHECK(Sh(w, 0) == 0 && Sh(s, 0) == 0 && Sh(espGid, cr) == 0, "record %.1f %.1f %.1f", Sh(w, 0), Sh(s, 0), Sh(espGid, cr));
        CHECK(X600(espGid, pk) < -13, "the parked sprite shows at %.0f", X600(espGid, pk)); CHECK(fabsf(X600(espGid, f)-450) < 1, "frame at %.1f", X600(espGid, f));
    }
    Begin("m506 (idx 5): split lines");
    {
        int l[3]; HUSPRGRPID w = Win(0x70, 0x20, 288, 420); int cr = Esp(20, 20, 236, 420); for(i=0; i<3; i++) l[i] = Esp(6, 480, 144*(i+1), 240);
        Run("m506dll", 1);
        for(i=0; i<3; i++) { printf("  line %d at %.1f of 600\n", i, X600(espGid, l[i])); CHECK(fabsf(X600(espGid, l[i])-150*(i+1)) < 1, "line %d", i); }
        CHECK(Sh(w, 0) == 0 && Sh(espGid, cr) == 0, "record %.1f %.1f", Sh(w, 0), Sh(espGid, cr));
    }
    Begin("m577 (idx 76): progress strip and its marks");
    {
        int bar = Esp(32, 480, 288, 240), a = Esp(24, 48, 276, 200), b = Esp(24, 48, 300, 300);
        Run("m577dll", 1); CHECK(Sh(espGid, bar) == 0 && Sh(espGid, a) == 0 && Sh(espGid, b) == 0, "%.1f %.1f %.1f", Sh(espGid, bar), Sh(espGid, a), Sh(espGid, b));
    }
    Begin("START letters: at rest and on their way");
    {
        HUSPRGRPID g = Grp(5, 56, 176, 56, 0, 240); HuSprGrpWsSet(g, PORT_WSA_SLIDE); Run("m501dll", 0);
        for(i=0; i<5; i++) CHECK(Sh(g, i) == 0, "letter %d moved %.1f", i, Sh(g, i));
        for(i=0; i<5; i++) HuSprPosSet(g, i, 600+i*56, 240);
        Run("m501dll", 0); CHECK(X600(g, 0) > 600+18, "first letter at %.0f of 600", X600(g, 0));
    }
    Begin("4:3 setting: nothing moves");
    {
        HUSPRGRPID w = Win(0x50, 0x28, 55, 59); int e = Esp(24, 24, 34, 59); PortWsSetMode(0); Run("m579dll", 0); CHECK(Sh(w, 0) == 0 && Sh(espGid, e) == 0, "moved");
    }
    printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    return fails != 0;
}

#include "game/sprite.h"
#include "game/memory.h"
#include "game/init.h"

#include "dolphin/mtx.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/ws_overrides.h"
#include "port/test_env.h"
#include "port/skip_draw.h"
#include "game/esprite.h"
#include <stdio.h>
extern void HuSprBatchFlush(void);
#endif

#ifdef BYTESWAPPING
#include "port/byteswap.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct SprAnimRawEntry_s {
    ANIMDATA *anim;
    void *raw;
} SPR_ANIM_RAW_ENTRY;

typedef struct SprRawRefEntry_s {
    void *raw;
    s32 refCount;
} SPR_RAW_REF_ENTRY;

static SPR_ANIM_RAW_ENTRY *sprAnimRawTbl = NULL;
static s32 sprAnimRawNum = 0;
static s32 sprAnimRawCap = 0;

static SPR_RAW_REF_ENTRY *sprRawRefTbl = NULL;
static s32 sprRawRefNum = 0;
static s32 sprRawRefCap = 0;

static BOOL HuSprIsHeapBlock(const void *ptr)
{
    HEAPID h;
    uintptr_t addr = (uintptr_t)ptr;
    if(!ptr) {
        return FALSE;
    }
    for(h = 0; h < HEAP_MAX; h++) {
        void *base = HuMemHeapPtrGet(h);
        u32 size = HuMemHeapSizeGet(h);
        if(base && size > 32) {
            uintptr_t lo = (uintptr_t)base + 32;
            uintptr_t hi = (uintptr_t)base + (uintptr_t)size;
            if(addr >= lo && addr < hi) {
                return HuMemMemorySizeGet((void *)ptr) > 0;
            }
        }
    }
    return FALSE;
}

static void HuSprRawRefAdd(void *raw)
{
    s32 i;
    for(i = 0; i < sprRawRefNum; i++) {
        if(sprRawRefTbl[i].raw == raw) {
            sprRawRefTbl[i].refCount++;
            return;
        }
    }
    if(sprRawRefNum == sprRawRefCap) {
        s32 newCap = sprRawRefCap ? (sprRawRefCap * 2) : 64;
        SPR_RAW_REF_ENTRY *newTbl = (SPR_RAW_REF_ENTRY *)realloc(sprRawRefTbl, (size_t)newCap * sizeof(*newTbl));
        if(!newTbl) {
            return;
        }
        sprRawRefTbl = newTbl;
        sprRawRefCap = newCap;
    }
    sprRawRefTbl[sprRawRefNum].raw = raw;
    sprRawRefTbl[sprRawRefNum].refCount = 1;
    sprRawRefNum++;
}

static void HuSprRawRefRelease(void *raw, BOOL freeOnZero)
{
    s32 i;
    for(i = 0; i < sprRawRefNum; i++) {
        if(sprRawRefTbl[i].raw == raw) {
            if(--sprRawRefTbl[i].refCount <= 0) {
                sprRawRefTbl[i] = sprRawRefTbl[--sprRawRefNum];
                if(freeOnZero && HuSprIsHeapBlock(raw)) {
                    HuMemDirectFree(raw);
                }
            }
            return;
        }
    }
}

static void HuSprAnimRawRegister(ANIMDATA *anim, void *raw)
{
    s32 i;
    if(!anim || !HuSprIsHeapBlock(raw)) {
        return;
    }
    for(i = 0; i < sprAnimRawNum; i++) {
        if(sprAnimRawTbl[i].anim == anim) {
            void *oldRaw = sprAnimRawTbl[i].raw;
            if(oldRaw != raw) {
                sprAnimRawTbl[i].raw = raw;
                HuSprRawRefRelease(oldRaw, FALSE);
                HuSprRawRefAdd(raw);
            }
            return;
        }
    }
    if(sprAnimRawNum == sprAnimRawCap) {
        s32 newCap = sprAnimRawCap ? (sprAnimRawCap * 2) : 64;
        SPR_ANIM_RAW_ENTRY *newTbl = (SPR_ANIM_RAW_ENTRY *)realloc(sprAnimRawTbl, (size_t)newCap * sizeof(*newTbl));
        if(!newTbl) {
            return;
        }
        sprAnimRawTbl = newTbl;
        sprAnimRawCap = newCap;
    }
    sprAnimRawTbl[sprAnimRawNum].anim = anim;
    sprAnimRawTbl[sprAnimRawNum].raw = raw;
    sprAnimRawNum++;
    HuSprRawRefAdd(raw);
}

static void HuSprAnimRawRelease(ANIMDATA *anim)
{
    s32 i;
    for(i = 0; i < sprAnimRawNum; i++) {
        if(sprAnimRawTbl[i].anim == anim) {
            void *raw = sprAnimRawTbl[i].raw;
            sprAnimRawTbl[i] = sprAnimRawTbl[--sprAnimRawNum];
            HuSprRawRefRelease(raw, TRUE);
            return;
        }
    }
}

/* The console converts the file's tables where they are, so they die with the file.  Here they are copies: a copy of a file that is
 * freed at the end of the overlay gets the same tag, or every picture that no sprite killed stays for ever (Free Play reads 77 of
 * them on each visit).  MP5_ANIM_FREE=0 turns this off. */
u32 HuMemMemoryNumGet(void *ptr);

static u32 HuSprAnimTag(void *raw)
{
    static int on = -1;
    if(on < 0) {
        const char *e = getenv("MP5_ANIM_FREE");
        on = !e || *e != '0';
    }
    if(on && HuSprIsHeapBlock(raw) && HuMemMemoryNumGet(raw) == HU_MEMNUM_OVL) {
        return HU_MEMNUM_OVL;
    }
    return (u32)-256;
}

/* omOvlKill, before the tagged blocks go: forget the raw buffers of the copies that are about to be freed */
void HuSprAnimOvlForget(void)
{
    s32 i = 0;
    while(i < sprAnimRawNum) {
        if(HuSprIsHeapBlock(sprAnimRawTbl[i].anim) && HuMemMemoryNumGet(sprAnimRawTbl[i].anim) == HU_MEMNUM_OVL) {
            void *raw = sprAnimRawTbl[i].raw;
            sprAnimRawTbl[i] = sprAnimRawTbl[--sprAnimRawNum];
            HuSprRawRefRelease(raw, FALSE);
        } else {
            i++;
        }
    }
}

static void HuSprAnimRawPrune(void)
{
    s32 i = 0;
    while(i < sprAnimRawNum) {
        ANIMDATA *anim = sprAnimRawTbl[i].anim;
        if(HuSprIsHeapBlock(anim) && anim->valid == ANIM_DATA_ALLOCATION_VALID) {
            i++;
        } else {
            void *raw = sprAnimRawTbl[i].raw;
            sprAnimRawTbl[i] = sprAnimRawTbl[--sprAnimRawNum];
            HuSprRawRefRelease(raw, FALSE);
        }
    }
}
#endif

#define HUSPR_ORDER_MAX 768

#define SPRITE_DIRTY_ATTR 0x1
#define SPRITE_DIRTY_XFORM 0x2
#define SPRITE_DIRTY_COLOR 0x4

typedef struct HuSprOrder_s {
    u16 grpId;
    u16 sprId;
    u16 prio;
    u16 next;
} HUSPRORDER;

#ifdef PORT_ID_FRONT
HUSPRITE HuSprDataTbl[HUSPR_MAX+1];
#else
HUSPRITE HuSprData[HUSPR_MAX];
#endif
#ifdef PORT_ID_FRONT
HUSPRGRP HuSprGrpDataTbl[HUSPR_GRP_MAX+1];
#else
HUSPRGRP HuSprGrpData[HUSPR_GRP_MAX];
#endif
#ifdef TARGET_PC
int HuSprMemberOk(int grpId, int memberNo)
{
    const HUSPRGRP *gp;
    if(!ID_IN(grpId, HUSPR_GRP_MAX)) {
        return 0;
    }
    gp = &HuSprGrpData[grpId];
    return ID_IN(memberNo, gp->sprNum) && ID_IN(gp->sprId[memberNo], HUSPR_MAX); /* a killed group has sprNum 0 */
}
#endif
static HUSPRORDER HuSprOrder[HUSPR_ORDER_MAX];
#ifdef TARGET_PC
static HUSPRORDER HuSprOrderTmp[HUSPR_ORDER_MAX];
typedef struct SprWsPatCache_s {
    ANIMDATA *data;
    ANIMPAT *pat;
    float l;
    float h;
} SPRWSPATCACHE;
static SPRWSPATCACHE sprWsPatCache[HUSPR_MAX];
static u8 sprWsCover[HUSPR_MAX];         /* HuSprWsCoverSet */
static s8 sprWsAnchor[HUSPR_MAX];        /* PORT_WSA_* set by code (HuSprWsSet), 0 = the generic rule */
static s8 sprWsGrpAnchor[HUSPR_GRP_MAX];
static u8 sprWsOwn[HUSPR_MAX];           /* the sprite has a placement of its own in this picture */
static float sprWsShift[HUSPR_MAX], sprWsScale[HUSPR_MAX];
#endif

static s16 HuSprOrderNum;
static s16 HuSprOrderNo;
static BOOL HuSprPauseF;

static void HuSprOrderEntry(HUSPRGRPID grpId, HUSPRID sprId);


void HuSprInit(void)
{
    s16 i;
    HUSPRITE *sp;
    HUSPRGRP *gp;
    for(sp = &HuSprData[1], i=1; i<HUSPR_MAX; i++, sp++) {
        sp->data = NULL;
#ifdef TARGET_PC
        sprWsPatCache[i].pat = NULL;
#endif
    }
    for(gp = HuSprGrpData, i=0; i<HUSPR_GRP_MAX; i++, gp++) {
        gp->sprNum = 0;
    }
    HuSprExecLayerInit();
    sp = &HuSprData[0];
    sp->prio = 0;
    sp->data = (void *)1;
    HuSprPauseF = FALSE;
#ifdef BYTESWAPPING
    HuSprAnimRawPrune();
#endif
}

void HuSprClose(void)
{
    s16 i;
    HUSPRGRP *gp;
    HUSPRITE *sp;
    
    for(gp = HuSprGrpData, i=0; i<HUSPR_GRP_MAX; i++, gp++) {
        if(gp->sprNum != 0) {
            HuSprGrpKill(i);
        }
    }
    for(sp = &HuSprData[1], i=1; i<HUSPR_MAX; i++, sp++) {
        if(sp->data) {
            HuSprKill(i);
        }
    }
    HuSprExecLayerInit();
    HuSprPauseF = FALSE;
}

void HuSprExec(s16 drawNo)
{
    HUSPRITE *sp;
    while(sp = HuSprCall()) {
        if(!(sp->attr & HUSPR_ATTR_DISPOFF) && sp->drawNo == drawNo) {
#ifdef TARGET_PC
            /* undrawn step: only function sprites (their functions may keep state) */
            if(PortDrawSkipping() && !(sp->attr & HUSPR_ATTR_FUNC)) {
                continue;
            }
#endif
            HuSprDisp(sp);
        }
    }
#ifdef TARGET_PC
    HuSprBatchFlush();
#endif
}

#ifdef TARGET_PC
/* A sprite can only be placed, stepped or drawn when its animation data is alive and has the bank it asks for. The original read whatever was there
 * (memory in front of the bank table for bank -1), here that is a wild pointer. Such a sprite is left out, with one line in the log. */
static BOOL HuSprBroken(HUSPRITE *sp)
{
    static u8 told[HUSPR_MAX];
    int id = (int)(sp-HuSprData);
    if(!told[id]) {
        ANIMDATA *anim = sp->data;
        told[id] = 1;
        fprintf(stderr, "[spr] sprite %d left out: %s (data %p, bank %d of %d, attr 0x%x, prio %d)\n", id,
            !anim ? "no animation data" : anim->valid != ANIM_DATA_ALLOCATION_VALID ? "animation data was freed" : "no such bank",
            (void *)anim, sp->bank, anim ? anim->bankNum : 0, (unsigned)sp->attr, sp->prio);
    }
    return FALSE;
}

static inline BOOL HuSprUsable(HUSPRITE *sp)
{
    ANIMDATA *anim = sp->data;
    if(sp->attr & HUSPR_ATTR_FUNC) {
        return TRUE;
    }
    if(__builtin_expect(anim && anim->valid == ANIM_DATA_ALLOCATION_VALID && (u16)sp->bank < (u16)anim->bankNum, 1)) {
        return TRUE;
    }
    return HuSprBroken(sp);
}

/* WS1: horizontal extent (4:3 sprite space) of a sprite group's visible members; returns 0 when nothing measurable (function sprites only) */
static int HuSprGrpExtentX(HUSPRGRP *gp, float *minX, float *maxX, int *winF)
{
    float lo = 1.0e9f, hi = -1.0e9f;
    s16 j;
    int n = 0;
    *winF = 0;
    for(j=0; j<gp->sprNum; j++) {
        HUSPRITE *sp;
        float l, h, a, b;
        if(gp->sprId[j] == -1) {
            continue;
        }
        sp = &HuSprData[gp->sprId[j]];
        if(sp->attr & HUSPR_ATTR_FUNC) {
            *winF = 1;   /* a function sprite (window text) makes it a window: windows anchor, they never fill */
        }
        if((sp->attr & (HUSPR_ATTR_DISPOFF|HUSPR_ATTR_FUNC)) || !sp->data || !HuSprUsable(sp)) {
            continue;
        }
        {
            ANIMFRAME *frame = &sp->data->bank[sp->bank].frame[sp->animNo];
            ANIMPAT *pat = &sp->data->pat[frame->pat];
            s16 i;
            l = 1.0e9f;
            h = -1.0e9f;
            if(sp->bg) {
                ANIMFRAME *bgFrame = sp->bg->bank[sp->bgBank].frame;
                ANIMBMP *bmp = &sp->bg->bmp[sp->bg->pat[bgFrame->pat].layer->bmpNo];
                l = -(bmp->sizeX*16)/2;
                h = l+(bmp->sizeX*16);
            } else {
                SPRWSPATCACHE *ce = &sprWsPatCache[gp->sprId[j]];
                if(ce->pat == pat && ce->data == sp->data) {
                    l = ce->l;
                    h = ce->h;
                } else {
                    for(i=0; i<pat->layerNum; i++) {
                        ANIMLAYER *layer = &pat->layer[i];
                        s16 k;
                        for(k=0; k<4; k++) {
                            float v = layer->vtx[k*2]-pat->centerX;
                            if(v < l) l = v;
                            if(v > h) h = v;
                        }
                    }
                    ce->data = sp->data;
                    ce->pat = pat;
                    ce->l = l;
                    ce->h = h;
                }
            }
            if(h < l) {
                continue;
            }
            a = sp->pos.x+l*sp->scale.x;
            b = sp->pos.x+h*sp->scale.x;
            if(a > b) {
                float t = a; a = b; b = t;
            }
            if(a < lo) lo = a;
            if(b > hi) hi = b;
            n++;
        }
    }
    if(!n) {
        return 0;
    }
    if(gp->zRot != 0.0f) {
        float c = 0.5f*(lo+hi);
        lo = hi = c;
    }
    *minX = gp->mtx[0][0]*lo+gp->mtx[0][3];
    *maxX = gp->mtx[0][0]*hi+gp->mtx[0][3];
    if(*minX > *maxX) {
        float t = *minX; *minX = *maxX; *maxX = t;
    }
    return 1;
}

/* ---- HUDWS: score windows and what stands in them, and the shared esprite group -----------------------------------------------------------------
 * The generic rule (widescreen.c) places whole sprite groups.  Two things broke it in the minigames:
 *  - MgScoreWinCreate() windows are function sprites with a draw code of their own: they were not measured and stayed at their 4:3 place, while the icons
 *    and digits that belong to them (other groups) went out to the edge;
 *  - ALL esprites (espEntry: digits of MgTimer, icons, split-screen lines ...) are members of ONE group, so they were placed by the extent of everything
 *    visible: usually "centre", whatever they were.
 * Now: a window is placed first (touching windows as one); a group or esprite whose centre lies in a window follows it; the other esprites of a minigame
 * are placed in clusters of neighbours.  Screen-high lines between split views go where the views meet. */
#define WS_NODE_MAX HUSPR_MAX
typedef struct WsNode_s {
    s16 id;         /* sprite, or group for a window */
    s16 root;
    float x0, x1, y0, y1;
    float shift, scale;
} WSNODE;
static WSNODE wsWin[32];
static int wsWinNum;
static WSNODE wsEsp[WS_NODE_MAX];

static float sprWsLogX[HUSPR_MAX];
static int HuSprWsLog(void)
{
    static int v = -1;
    if(v < 0) {
        const char *e = MP5_TEST_ENV("MP5_WS_LOG");
        v = e ? atoi(e) : 0;
    }
    return v;
}

/* MP5_WS_HUD=0: the old placement (windows stay, esprites as one group), for before/after pictures */
static int HuSprWsHudOn(void)
{
    static int v = -1;
    if(v < 0) {
        const char *e = MP5_TEST_ENV("MP5_WS_HUD");
        v = !(e && *e == '0');
    }
    return v;
}

static s16 WsRoot(WSNODE *n, s16 i)
{
    while(n[i].root != i) {
        i = n[i].root;
    }
    return i;
}

/* joins the boxes that are closer than gapX / gapY; the roots get the box of their whole cluster */
static void WsCluster(WSNODE *n, int num, float gapX, float gapY)
{
    int i, j;
    for(i=0; i<num; i++) {
        n[i].root = i;
    }
    for(i=0; i<num; i++) {
        for(j=i+1; j<num; j++) {
            if(n[i].x0-gapX <= n[j].x1 && n[j].x0-gapX <= n[i].x1 && n[i].y0-gapY <= n[j].y1 && n[j].y0-gapY <= n[i].y1) {
                s16 a = WsRoot(n, i), b = WsRoot(n, j);
                if(a < b) {
                    n[b].root = a;
                } else if(b < a) {
                    n[a].root = b;
                }
            }
        }
    }
    for(i=0; i<num; i++) {
        WSNODE *r = &n[WsRoot(n, i)];
        if(r != &n[i]) {
            if(n[i].x0 < r->x0) r->x0 = n[i].x0;
            if(n[i].x1 > r->x1) r->x1 = n[i].x1;
            if(n[i].y0 < r->y0) r->y0 = n[i].y0;
            if(n[i].y1 > r->y1) r->y1 = n[i].y1;
        }
    }
}

/* the visible score window of a group (DrawScoreWin: a function sprite with a tile map; it draws the map at half its size) */
static HUSPRITE *WsScoreWin(HUSPRGRP *gp)
{
    HUSPRITE *sp;
    if(gp->sprNum != 1 || gp->sprId[0] == HUSPR_NONE) {
        return NULL;
    }
    sp = &HuSprData[gp->sprId[0]];
    if(!(sp->attr & HUSPR_ATTR_FUNC) || (sp->attr & HUSPR_ATTR_DISPOFF) || !sp->bg || !sp->bg->bmp) {
        return NULL;
    }
    return sp;
}

static void WsBox(HUSPRGRP *gp, HUSPRITE *sp, float l, float r, float t, float b, WSNODE *n)
{
    float x0 = gp->mtx[0][0]*(sp->pos.x+l*sp->scale.x)+gp->mtx[0][3], x1 = gp->mtx[0][0]*(sp->pos.x+r*sp->scale.x)+gp->mtx[0][3];
    float y0 = gp->mtx[1][1]*(sp->pos.y+t*sp->scale.y)+gp->mtx[1][3], y1 = gp->mtx[1][1]*(sp->pos.y+b*sp->scale.y)+gp->mtx[1][3];
    n->x0 = x0 < x1 ? x0 : x1;
    n->x1 = x0 < x1 ? x1 : x0;
    n->y0 = y0 < y1 ? y0 : y1;
    n->y1 = y0 < y1 ? y1 : y0;
}

static void WsWindowsPlace(void)
{
    s16 i;
    HUSPRGRP *gp = HuSprGrpData;
    wsWinNum = 0;
    for(i=0; i<HUSPR_GRP_MAX && wsWinNum < 32; i++, gp++) {
        HUSPRITE *sp;
        if(gp->sprNum == 0 || !(sp = WsScoreWin(gp))) {
            continue;
        }
        wsWin[wsWinNum].id = i;
        WsBox(gp, sp, -4.0f*sp->bg->bmp->sizeX, 4.0f*sp->bg->bmp->sizeX, -4.0f*sp->bg->bmp->sizeY, 4.0f*sp->bg->bmp->sizeY, &wsWin[wsWinNum]);
        wsWinNum++;
    }
    WsCluster(wsWin, wsWinNum, 10.0f, 10.0f);
    for(i=0; i<wsWinNum; i++) {
        WSNODE *n = &wsWin[i], *r = &wsWin[WsRoot(wsWin, i)];
        if(n == r) {
            PortWsPlace(n->id, sprWsGrpAnchor[n->id], PORT_WSP_SPRITE|4, n->x0, n->x1, &n->shift, &n->scale);
        } else {   /* a root has a smaller index than its members: already placed */
            n->shift = r->shift;
            n->scale = r->scale;
        }
        PortWsGroupForce(n->id, n->shift, n->scale);
    }
}

static WSNODE *WsWindowAt(float x, float y, float width)
{
    int i;
    for(i=0; i<wsWinNum; i++) {
        if(x > wsWin[i].x0-12.0f && x < wsWin[i].x1+12.0f && y > wsWin[i].y0-6.0f && y < wsWin[i].y1+6.0f && width < wsWin[i].x1-wsWin[i].x0+64.0f) {
            return &wsWin[WsRoot(wsWin, i)];
        }
    }
    return NULL;
}

/* the mean height of a group's visible sprites */
static float WsGroupY(HUSPRGRP *gp)
{
    float y = 0.0f;
    int n = 0;
    s16 j;
    for(j=0; j<gp->sprNum; j++) {
        HUSPRITE *sp;
        if(gp->sprId[j] == HUSPR_NONE) {
            continue;
        }
        sp = &HuSprData[gp->sprId[j]];
        if(!(sp->attr & HUSPR_ATTR_DISPOFF) && sp->data) {
            y += sp->pos.y;
            n++;
        }
    }
    return gp->mtx[1][1]*(n ? y/n : 0.0f)+gp->mtx[1][3];
}

static void WsSprSet(s16 sprId, float shift, float scale)
{
    sprWsOwn[sprId] = 1;
    sprWsShift[sprId] = shift;
    sprWsScale[sprId] = scale;
}

/* one group whose sprites are placed one by one: the shared esprite group of a minigame, or a group with PORT_WSA_SLIDE */
static void WsMembersPlace(HUSPRGRPID grpId)
{
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    WSNODE tall[8];
    int num = 0, tallNum = 0;
    s16 i, j, k;
    BOOL espF = (grpId == espGrpIDGet());
    for(j=0; j<gp->sprNum; j++) {
        WSNODE *n = &wsEsp[num];
        HUSPRITE *sp;
        ANIMPAT *pat;
        float l = 1.0e9f, r = -1.0e9f, t = 1.0e9f, b = -1.0e9f, shift, scale;
        int anchor;
        if(gp->sprId[j] == HUSPR_NONE) {
            continue;
        }
        sp = &HuSprData[gp->sprId[j]];
        if((sp->attr & (HUSPR_ATTR_DISPOFF|HUSPR_ATTR_FUNC)) || !sp->data || sp->bg || !HuSprUsable(sp)) {
            continue;
        }
        pat = &sp->data->pat[sp->data->bank[sp->bank].frame[sp->animNo].pat];
        for(i=0; i<pat->layerNum; i++) {
            for(k=0; k<4; k++) {
                float vx = pat->layer[i].vtx[k*2]-pat->centerX, vy = pat->layer[i].vtx[k*2+1]-pat->centerY;
                if(vx < l) l = vx;
                if(vx > r) r = vx;
                if(vy < t) t = vy;
                if(vy > b) b = vy;
            }
        }
        if(r < l) {
            continue;
        }
        n->id = gp->sprId[j];
        WsBox(gp, sp, l, r, t, b, n);
        anchor = sprWsAnchor[n->id];
        if(!anchor && !espF) {
            anchor = sprWsGrpAnchor[grpId];
        }
        if(!anchor && n->x1-n->x0 >= 575.5f) {
            anchor = PORT_WSA_FILL;       /* a plate, or the horizontal line between split views */
        } else if(!anchor && n->x1-n->x0 <= 40.0f && n->y1-n->y0 >= 400.0f) {
            anchor = PORT_WSA_SPREAD;     /* the vertical line between split views */
        }
        if(anchor) {
            PortWsPlace(grpId, anchor, PORT_WSP_SPRITE, n->x0, n->x1, &shift, &scale);
            WsSprSet(n->id, shift, scale);
            if(HuSprWsLog() >= 2 && sprWsLogX[n->id] != n->x0) {
                sprWsLogX[n->id] = n->x0;
                fprintf(stderr, "[ws] esp spr %d x %.0f..%.0f y %.0f..%.0f anchor %d shift %.1f scale %.3f\n", n->id, n->x0, n->x1, n->y0, n->y1, anchor, shift, scale);
            }
            if(anchor == PORT_WSA_SPREAD && tallNum < 8) {
                tall[tallNum] = *n;
                tall[tallNum].shift = shift;
                tallNum++;
            }
            continue;
        }
        num++;
    }
    if(!num) {
        return;
    }
    {
        static float lastSum = -1.0f;
        float sum = 0.0f;
        BOOL logF;
        for(i=0; i<num; i++) {
            WSNODE *n = &wsEsp[i];
            n->shift = 1.0e9f;
            sum += n->x0+n->y0*3.0f;
        }
        logF = HuSprWsLog() >= 2 && sum != lastSum;
        lastSum = sum;
        /* what stands in a score window, or on a split line (progress marks), takes its whole cluster with it */
        for(i=0; i<num; i++) {
            WSNODE *n = &wsEsp[i], *w;
            float cx = 0.5f*(n->x0+n->x1), cy = 0.5f*(n->y0+n->y1);
            if((w = WsWindowAt(cx, cy, n->x1-n->x0))) {
                n->shift = w->shift;
            } else {
                for(k=0; k<tallNum; k++) {
                    if(cx > tall[k].x0-12.0f && cx < tall[k].x1+12.0f) {
                        n->shift = tall[k].shift;
                    }
                }
            }
        }
        WsCluster(wsEsp, num, 12.0f, 8.0f);
        for(i=0; i<num; i++) {
            s16 r = WsRoot(wsEsp, i);
            if(wsEsp[r].shift > 1.0e8f && wsEsp[i].shift < 1.0e8f) {
                wsEsp[r].shift = wsEsp[i].shift;
            }
        }
        for(i=0; i<num; i++) {
            WSNODE *n = &wsEsp[i];
            if(n->root == i && n->shift > 1.0e8f) {
                PortWsPlace(grpId, 0, PORT_WSP_SPRITE|4, n->x0, n->x1, &n->shift, &n->scale);
            }
        }
        for(i=0; i<num; i++) {
            WSNODE *n = &wsEsp[i];
            float shift = n->shift < 1.0e8f ? n->shift : wsEsp[WsRoot(wsEsp, i)].shift;
            WsSprSet(n->id, shift, 1.0f);
            if(logF) {
                fprintf(stderr, "[ws] esp spr %d x %.0f..%.0f y %.0f..%.0f cluster %d shift %.1f\n", n->id, n->x0, n->x1, n->y0, n->y1, WsRoot(wsEsp, i), shift);
            }
        }
    }
}

void HuSprWsSet(HUSPRGRPID grpId, s16 memberNo, s16 anchor)
{
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] == HUSPR_NONE) {
        return;
    }
    sprWsAnchor[gp->sprId[memberNo]] = anchor;
}

/* a photo that fills the 4:3 frame: in a 16:9 picture it is drawn larger about the middle of the screen by the same factor in both directions, so it reaches all
 * four edges in its own proportions (a strip at its top and bottom is outside), and filtered, because it is then clearly larger than its texels */
void HuSprWsCoverSet(HUSPRGRPID grpId, s16 memberNo)
{
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] == HUSPR_NONE) {
        return;
    }
    sprWsCover[gp->sprId[memberNo]] = 1;
}

BOOL HuSprWsCover(HUSPRITE *sp)
{
    int id = (int)(sp-HuSprData);
    return PortWsActive() && id >= 0 && id < HUSPR_MAX && sprWsCover[id];
}

void HuSprGrpWsSet(HUSPRGRPID grpId, s16 anchor)
{
    SPR_GRP_GUARD(grpId, )
    if(grpId >= 0 && grpId < HUSPR_GRP_MAX) {
        sprWsGrpAnchor[grpId] = anchor;
    }
}

void HuSprWsXform(HUSPRITE *sp, float *shift, float *scale)
{
    int id = (int)(sp-HuSprData);
    if(PortWsActive() && id >= 0 && id < HUSPR_MAX && sprWsOwn[id]) {
        *shift = sprWsShift[id];
        *scale = sprWsScale[id];
        return;
    }
    PortWsGroupXform((int)(((char *)sp->groupMtx-(char *)&HuSprGrpData[0].mtx)/sizeof(HUSPRGRP)), shift, scale);
}
#endif

#ifdef TARGET_PC
/* Stable descending sort on prio preserving exact original insertion order for equal prio. */
static void HuSprOrderSort(void)
{
    s32 n = HuSprOrderNum;
    s32 i, width;
    HUSPRORDER *src = HuSprOrder;
    HUSPRORDER *dst = HuSprOrderTmp;
    if(n <= 1) {
        return;
    }
    for(i = 0; i < n; i += 16) {
        s32 hi = i + 16;
        s32 a;
        if(hi > n) {
            hi = n;
        }
        for(a = i + 1; a < hi; a++) {
            HUSPRORDER key = src[a];
            s32 b = a - 1;
            while(b >= i && src[b].prio < key.prio) {
                src[b + 1] = src[b];
                b--;
            }
            src[b + 1] = key;
        }
    }
    for(width = 16; width < n; width <<= 1) {
        for(i = 0; i < n; i += width << 1) {
            s32 mid = i + width;
            s32 hi = i + (width << 1);
            s32 l = i, r, k = i;
            if(mid >= n) {
                memcpy(&dst[i], &src[i], (size_t)(n - i) * sizeof(HUSPRORDER));
                break;
            }
            if(hi > n) {
                hi = n;
            }
            if(src[mid - 1].prio >= src[mid].prio) {
                memcpy(&dst[i], &src[i], (size_t)(hi - i) * sizeof(HUSPRORDER));
                continue;
            }
            r = mid;
            while(l < mid && r < hi) {
                if(src[l].prio >= src[r].prio) {
                    dst[k++] = src[l++];
                } else {
                    dst[k++] = src[r++];
                }
            }
            while(l < mid) {
                dst[k++] = src[l++];
            }
            while(r < hi) {
                dst[k++] = src[r++];
            }
        }
        {
            HUSPRORDER *tmp = src;
            src = dst;
            dst = tmp;
        }
    }
    if(src != HuSprOrder) {
        memcpy(HuSprOrder, src, (size_t)n * sizeof(HUSPRORDER));
    }
}
#endif

#ifdef TARGET_PC
static void HuSprWsPlaceAll(void)
{
    s16 i;
    HUSPRGRP *gp = HuSprGrpData;
    BOOL hudF = HuSprWsHudOn(), espF = hudF && PortWsIsMinigame();
    memset(sprWsOwn, 0, sizeof(sprWsOwn));
    wsWinNum = 0;
    if(hudF) {
        WsWindowsPlace();
    }
    for(i=0; i<HUSPR_GRP_MAX; i++, gp++) {
        float x0, x1;
        int winF;
        if(gp->sprNum == 0) {
            continue;
        }
        if((espF && i == espGrpIDGet()) || sprWsGrpAnchor[i] == PORT_WSA_SLIDE) {
            WsMembersPlace(i);
        } else if(HuSprGrpExtentX(gp, &x0, &x1, &winF)) {
            WSNODE *w;
            if(sprWsGrpAnchor[i]) {
                float shift, scale;
                PortWsPlace(i, sprWsGrpAnchor[i], winF ? 7 : 3, x0, x1, &shift, &scale);
                PortWsGroupForce(i, shift, scale);
            } else if(!winF && wsWinNum && (w = WsWindowAt(0.5f*(x0+x1), WsGroupY(gp), x1-x0))) {
                PortWsGroupForce(i, w->shift, w->scale);
            } else {
                PortWsGroupSet(i, winF ? 7 : 3, x0, x1);
            }
        }
    }
}
#endif

void HuSprBegin(void)
{
    Mtx temp, rot;
    s16 i, j;
    Vec axis = {0, 0, 1};
    HUSPRGRP *gp;
#ifdef TARGET_PC
    int wsActive;
    PortWsGroupBegin();
    wsActive = PortWsActive();
#endif
    gp = HuSprGrpData;
#ifdef TARGET_PC
    HuSprOrderNum = 0;
#else
    HuSprOrderNum = 1;
    HuSprOrder[0].next = 0;
    HuSprOrder[0].prio = -1;
#endif
    for(i=0; i<HUSPR_GRP_MAX; i++, gp++) {
        if(gp->sprNum != 0) {
#ifdef TARGET_PC
            if(gp->zRot == 0.0f && gp->scale.x == 1.0f && gp->scale.y == 1.0f && gp->center.x == 0.0f && gp->center.y == 0.0f) {
                gp->mtx[0][0] = 1.0f; gp->mtx[0][1] = 0.0f; gp->mtx[0][2] = 0.0f; gp->mtx[0][3] = gp->pos.x;
                gp->mtx[1][0] = 0.0f; gp->mtx[1][1] = 1.0f; gp->mtx[1][2] = 0.0f; gp->mtx[1][3] = gp->pos.y;
                gp->mtx[2][0] = 0.0f; gp->mtx[2][1] = 0.0f; gp->mtx[2][2] = 1.0f; gp->mtx[2][3] = 0.0f;
            } else
#endif
            {
                MTXTrans(temp, gp->center.x*gp->scale.x, gp->center.y*gp->scale.y, 0.0f);
                MTXRotAxisDeg(rot, &axis, gp->zRot);
                MTXConcat(rot, temp, gp->mtx);
                MTXScale(temp, gp->scale.x, gp->scale.y, 1.0f);
                MTXConcat(gp->mtx, temp, gp->mtx);
                mtxTransCat(gp->mtx, gp->pos.x, gp->pos.y, 0);
            }
#ifdef TARGET_PC
#endif
            for(j=0; j<gp->sprNum; j++) {
                if(gp->sprId[j] != -1) {
#ifdef TARGET_PC
                    if(!HuSprUsable(&HuSprData[gp->sprId[j]])) {
                        continue;
                    }
#endif
                    HuSprOrderEntry(i, gp->sprId[j]);
                }
            }
        }
    }
#ifdef TARGET_PC
    if(wsActive) {
        HuSprWsPlaceAll();
    }
    HuSprOrderSort();
#endif
    HuSprOrderNo = 0;
}

static void HuSprOrderEntry(HUSPRGRPID grpId, HUSPRID sprId)
{
#ifdef TARGET_PC
    HUSPRORDER *order;
    if(HuSprOrderNum >= HUSPR_ORDER_MAX - 1) {
        OSReport("Order Max Over!\n");
        return;
    }
    order = &HuSprOrder[HuSprOrderNum++];
    {
        // A sprite priority below 0 (the icons and cursor of a window at priority 0 get -1) must not wrap to 65535 in the unsigned
        // sort key: that draws it first, behind its own window. MP5_SPR_NEGPRIO=1: the wrapped value as before.
        static int wrap = -1;
        s16 prio = HuSprData[sprId].prio;
        if(wrap < 0) {
            const char *e = MP5_TEST_ENV("MP5_SPR_NEGPRIO");
            wrap = e && e[0] == '1';
        }
        order->prio = (prio < 0 && !wrap) ? 0 : (u16)prio;
    }
    order->grpId = grpId;
    order->sprId = sprId;
    order->next = 0;
#else
    HUSPRORDER *order = &HuSprOrder[HuSprOrderNum];
    s16 prio = HuSprData[sprId].prio;
    s16 prev, next;
    if(HuSprOrderNum >= HUSPR_ORDER_MAX) {
        OSReport("Order Max Over!\n");
        return;
    }
    next = HuSprOrder[0].next;
    for(prev = 0; next != 0; prev = next, next = HuSprOrder[next].next) {
        if(HuSprOrder[next].prio < prio) {
            break;
        }
    }
    order->next = HuSprOrder[prev].next;
    HuSprOrder[prev].next = HuSprOrderNum;
    order->prio = prio;
    order->grpId = grpId;
    order->sprId = sprId;
    HuSprOrderNum++;
#endif
}

HUSPRITE *HuSprCall(void)
{
#ifdef TARGET_PC
    if(HuSprOrderNo < HuSprOrderNum) {
        HUSPRORDER *order = &HuSprOrder[HuSprOrderNo++];
        HUSPRITE *sp = &HuSprData[order->sprId];
        sp->groupMtx = &HuSprGrpData[order->grpId].mtx;
        if(sp->attr & HUSPR_ATTR_FUNC) {
            return sp;
        }
        sp->frameP = &sp->data->bank[sp->bank].frame[sp->animNo];
        sp->patP = &sp->data->pat[sp->frameP->pat];
        return sp;
    } else {
        HuSprOrderNo = 0;
        return NULL;
    }
#else
    HuSprOrderNo = HuSprOrder[HuSprOrderNo].next;
    if(HuSprOrderNo != 0) {
        HUSPRORDER *order = &HuSprOrder[HuSprOrderNo];
        HUSPRITE *sp = &HuSprData[order->sprId];
        sp->groupMtx = &HuSprGrpData[order->grpId].mtx;
        if(sp->attr & HUSPR_ATTR_FUNC) {
            return sp;
        }
        sp->frameP = &sp->data->bank[sp->bank].frame[sp->animNo];
        sp->patP = &sp->data->pat[sp->frameP->pat];
        return sp;
    } else {
        return NULL;
    }
#endif
}

static inline void SpriteCalcFrame(HUSPRITE *sp, ANIMBANK *bank, ANIMFRAME **frame, s16 loopF)
{
    if(sp->time >= (*frame)->time) {
        sp->animNo++;
        sp->time -= (*frame)->time;
        if(sp->animNo >= bank->timeNum || (*frame)[1].time == -1) {
            if(loopF) {
                sp->animNo = 0;
            } else {
                sp->animNo = bank->timeNum-1;
            }
        }
        *frame = &bank->frame[sp->animNo];
    } else if(sp->time < 0) {
        sp->animNo--;
        if(sp->animNo < 0) {
            if(loopF) {
                sp->animNo = bank->timeNum-1;
            } else {
                sp->animNo = 0;
            }
        }
        *frame = &bank->frame[sp->animNo];
        sp->time += (*frame)->time;
    }
}

void HuSprFinish(void)
{
    ANIMDATA *anim;
    ANIMBANK *bank;
    ANIMFRAME *frame;
    HUSPRITE *sp;
    s16 i;
    s16 j;
    s16 loopF;
    s16 timeInc;
    
    for(sp = &HuSprData[1], i=1; i<HUSPR_MAX; i++, sp++) {
        if(sp->data && !(sp->attr & HUSPR_ATTR_FUNC)) {
#ifdef TARGET_PC
            if(!HuSprUsable(sp)) {
                continue;
            }
#endif
            if(!HuSprPauseF || (sp->attr & HUSPR_ATTR_NOPAUSE)) {
                anim = sp->data;
                bank = &anim->bank[sp->bank];
                frame = &bank->frame[sp->animNo];
                loopF = (sp->attr & HUSPR_ATTR_LOOP) ? 0 : 1;
                if(!(sp->attr & HUSPR_ATTR_NOANIM)) {
                    timeInc = (sp->attr & HUSPR_ATTR_REVERSE) ? -1 : 1;
                    for(j=0; j<(s32)sp->speed*minimumVcount; j++) {
                        sp->time += timeInc;
                        SpriteCalcFrame(sp, bank, &frame, loopF);
                    }
                    sp->time += (sp->speed*(float)minimumVcount)-j;
                    SpriteCalcFrame(sp, bank, &frame, loopF);
                }
                sp->dirty = 0;
            }
        }
    }
}

void HuSprPauseSet(BOOL value)
{
    HuSprPauseF = value;
}

ANIMDATA *HuSprAnimRead(void *data)
{
    s16 i;
    ANIMBMP *bmp;
    ANIMBANK *bank;
    ANIMPAT *pat;
    
    ANIMDATA *anim = (ANIMDATA *)data;
#ifdef BYTESWAPPING
    s16 j;
    BOOL swapped;
    u32 tag;
    if(anim->valid == ANIM_DATA_ALLOCATION_VALID) {
        anim->useNum++;
        return anim;
    }
    // file data is big endian: build native-endian copies of the tables
    tag = HuSprAnimTag(data);
    anim = HuMemDirectMallocNum(HEAP_MODEL, sizeof(ANIMDATA), tag);
    byteswap_animdata(data, anim);
    anim->valid = ANIM_DATA_ALLOCATION_VALID;
    bank = HuMemDirectMallocNum(HEAP_MODEL, anim->bankNum * sizeof(ANIMBANK), tag);
    for(i=0; i<anim->bankNum; i++) {
        byteswap_animbankdata(&((AnimBankData32b *)((uintptr_t)anim->bank+(uintptr_t)data))[i], &bank[i]);
    }
    anim->bank = bank;
    pat = HuMemDirectMallocNum(HEAP_MODEL, anim->patNum * sizeof(ANIMPAT), tag);
    for(i=0; i<anim->patNum; i++) {
        byteswap_animpatdata(&((AnimPatData32b *)((uintptr_t)anim->pat+(uintptr_t)data))[i], &pat[i]);
    }
    anim->pat = pat;
    bmp = HuMemDirectMallocNum(HEAP_MODEL, anim->bmpNum * sizeof(ANIMBMP), tag);
    for(i=0; i<anim->bmpNum; i++) {
        byteswap_animbmpdata(&((AnimBmpData32b *)((uintptr_t)anim->bmp+(uintptr_t)data))[i], &bmp[i]);
    }
    anim->bmp = bmp;
    /* PORT: frames / layers are swapped in place inside the file buffer (their layout there matters: the game reads past a bank's last frame).
     * The same buffer can be read more than once (the console's `bank & 0xFFFF0000` shortcut), and a second in-place swap would swap them back
     * (m534/m574/mdparty texture anims: pat 1 -> 256).  The buffer's own header slot `useNum` (0 in the file, unused: the copy above is zeroed
     * below) marks the buffer as swapped. */
    swapped = ((AnimData32b *)data)->useNum == (s16)0x7A5E;
    for(i=0; i<anim->bankNum; i++, bank++) {
        bank->frame = (ANIMFRAME *)((uintptr_t)bank->frame+(uintptr_t)data);
        for(j=0; j<bank->timeNum && !swapped; j++) {
            byteswap_animframedata(&bank->frame[j]);
        }
    }
    for(i=0; i<anim->patNum; i++, pat++) {
        pat->layer = (ANIMLAYER *)((uintptr_t)pat->layer+(uintptr_t)data);
        for(j=0; j<pat->layerNum && !swapped; j++) {
            byteswap_animlayerdata(&pat->layer[j]);
        }
    }
    ((AnimData32b *)data)->useNum = (s16)0x7A5E;
    for(i=0; i<anim->bmpNum; i++, bmp++) {
        bmp->palData = (void *)((uintptr_t)bmp->palData+(uintptr_t)data);
        bmp->data = (void *)((uintptr_t)bmp->data+(uintptr_t)data);
    }
    anim->useNum = 0;
    HuSprAnimRawRegister(anim, data);
    return anim;
#else
    if((u32)anim->bank & 0xFFFF0000) {
        anim->useNum++;
        return anim;
    }
    bank = (ANIMBANK *)((u32)anim->bank+(u32)data);
    anim->bank = bank;
    pat = (ANIMPAT *)((u32)anim->pat+(u32)data);
    anim->pat = pat;
    bmp = (ANIMBMP *)((u32)anim->bmp+(u32)data);
    anim->bmp = bmp;
    for(i=0; i<anim->bankNum; i++, bank++) {
        bank->frame = (ANIMFRAME *)((u32)bank->frame+(u32)data);
    }
    for(i=0; i<anim->patNum; i++, pat++) {
        pat->layer = (ANIMLAYER *)((u32)pat->layer+(u32)data);
    }
    for(i=0; i<anim->bmpNum; i++, bmp++) {
        bmp->palData = (void *)((u32)bmp->palData+(u32)data);
        bmp->data = (void *)((u32)bmp->data+(u32)data);
    }
    anim->useNum = 0;
    return anim;
#endif
}

void HuSprAnimLock(ANIMDATA *anim)
{
    anim->useNum++;
}

HUSPRID HuSprCreate(ANIMDATA *anim, s16 prio, s16 bank)
{
    HUSPRITE *sp;
    s16 i;
    for(sp = &HuSprData[1], i=1; i<HUSPR_MAX; i++, sp++) {
        if(!sp->data) {
            break;
        }
    }
    if(i == HUSPR_MAX) {
        OSReport("Error: Sprite Max Over!\n");
        return HUSPR_NONE;
    }
    sp->data = anim;
    sp->speed = 1.0f;
    sp->animNo = 0;
    sp->bank = bank;
    sp->time = 0.0f;
    sp->attr = 0;
    sp->drawNo = 0;
    sp->r = sp->g = sp->b = sp->a = 255;
    sp->pos.x = sp->pos.y = sp->zRot = 0.0f;
    sp->prio = prio;
    sp->scale.x = sp->scale.y = 1.0f;
    sp->wrapS = sp->wrapT = GX_CLAMP;
    sp->uvScaleX = sp->uvScaleY = 1;
    sp->bg = NULL;
    sp->scissorX = sp->scissorY = 0;
    sp->scissorW = 640;
    sp->scissorH = 480;
    if(anim) {
        HuSprAnimLock(anim);
    }
#ifdef TARGET_PC
    sprWsPatCache[i].pat = NULL;
    sprWsAnchor[i] = 0;
    sprWsCover[i] = 0;
    sprWsOwn[i] = 0;
#endif
    return i;
}

HUSPRID HuSprFuncCreate(HUSPRFUNC func, s16 prio)
{
    HUSPRITE *sp;
    HUSPRID sprId = HuSprCreate(NULL, prio, 0);
    if(sprId == HUSPR_NONE) {
        return HUSPR_NONE;
    }
    sp = &HuSprData[sprId];
    sp->func = func;
    sp->attr |= HUSPR_ATTR_FUNC;
    return sprId;
}

HUSPRGRPID HuSprGrpCreate(s16 sprNum)
{
    HUSPRGRP *gp;
    s16 i, j;
    for(gp = HuSprGrpData, i=0; i<HUSPR_GRP_MAX; i++, gp++) {
        if(gp->sprNum == 0) {
            break;
        }
    }
    if(i == HUSPR_GRP_MAX) {
        return HUSPR_GRP_NONE;
    }
    gp->sprId = HuMemDirectMalloc(HEAP_HEAP, sizeof(HUSPRID)*sprNum);
    for(j=0; j<sprNum; j++) {
        gp->sprId[j] = HUSPR_NONE;
    }
    gp->sprNum = sprNum;
    gp->pos.x = gp->pos.y = gp->zRot = gp->center.x = gp->center.y = 0.0f;
    gp->scale.x = gp->scale.y = 1.0f;
#ifdef TARGET_PC
    sprWsGrpAnchor[i] = 0;
#endif
    return i;
}

HUSPRGRPID HuSprGrpCopy(HUSPRGRPID grpId)
{
    SPR_GRP_GUARD(grpId, -1)
    HUSPRGRP *newGp;
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    HUSPRGRPID newGrpId = HuSprGrpCreate(gp->sprNum);
    s16 i;
    if(newGrpId == HUSPR_GRP_NONE) {
        return HUSPR_GRP_NONE;
    }
    newGp = &HuSprGrpData[newGrpId];
#ifdef TARGET_PC
    sprWsGrpAnchor[newGrpId] = sprWsGrpAnchor[grpId];
#endif
    newGp->pos.x = gp->pos.x;
    newGp->pos.y = gp->pos.y;
    newGp->zRot = gp->zRot;
    newGp->scale.x = gp->scale.x;
    newGp->scale.y = gp->scale.y;
    newGp->center.x = gp->center.x;
    newGp->center.y = gp->center.y;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HUSPRITE *sp = &HuSprData[gp->sprId[i]];
            s16 sprId = HuSprCreate(sp->data, sp->prio, sp->bank);
#ifdef TARGET_PC
            if(sprId == HUSPR_NONE) {
                continue;
            }
#endif
            HuSprData[sprId] = *sp;
            HuSprGrpMemberSet(newGrpId, i, sprId);
        }
    }
    return newGrpId;
}

void HuSprGrpMemberSet(HUSPRGRPID grpId, s16 memberNo, HUSPRID sprId)
{
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    HUSPRITE *sp = &HuSprData[sprId];
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] != HUSPR_NONE) {
        return;
    }
    gp->sprId[memberNo] = sprId;
}

void HuSprGrpMemberKill(HUSPRGRPID grpId, s16 memberNo)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] == HUSPR_NONE) {
        return;
    }
    HuSprKill(gp->sprId[memberNo]);
    gp->sprId[memberNo] = HUSPR_NONE;
}

void HuSprGrpKill(HUSPRGRPID grpId)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprKill(gp->sprId[i]);
        }
    }
    gp->sprNum = 0;
    HuMemDirectFree(gp->sprId);
#ifdef TARGET_PC
    gp->sprId = NULL; /* a second kill freed the same address again: somebody else's block by then */
#endif
}

void HuSprKill(HUSPRID sprId)
{
    SPR_GUARD(sprId, )
    HUSPRITE *sp = &HuSprData[sprId];
    if(!sp->data) {
        return;
    }
    if(!(sp->attr & HUSPR_ATTR_FUNC)) {
        HuSprAnimKill(sp->data);
    }
    if(sp->bg) {
        HuSprAnimKill(sp->bg);
        sp->bg = NULL;
    }
    sp->data = NULL;
#ifdef TARGET_PC
    sprWsPatCache[sprId].pat = NULL;
#endif
}

void HuSprAnimKill(ANIMDATA *anim)
{
    if(--anim->useNum <= 0) {
        if(anim->bmpNum & ANIM_BMP_ALLOC) {
#ifdef BYTESWAPPING
            s16 i;
#endif
            if(anim->bmp->data) {
                HuMemDirectFree(anim->bmp->data);
            }
            if(anim->bmp->palData) {
                HuMemDirectFree(anim->bmp->palData);
            }
#ifdef BYTESWAPPING
            if(anim->bank) {
                for(i=0; i<anim->bankNum; i++) {
                    if(anim->bank[i].frame) {
                        HuMemDirectFree(anim->bank[i].frame);
                    }
                }
            }
            if(anim->pat) {
                for(i=0; i<anim->patNum; i++) {
                    if(anim->pat[i].layer) {
                        HuMemDirectFree(anim->pat[i].layer);
                    }
                }
            }
#endif
        }
#ifdef BYTESWAPPING
        HuMemDirectFree(anim->bank);
        HuMemDirectFree(anim->pat);
        HuMemDirectFree(anim->bmp);
        HuSprAnimRawRelease(anim);
        anim->valid = 0;   /* a sprite that still points here is noticed (HuSprUsable) */
#endif
        HuMemDirectFree(anim);
    }
}

void HuSprAttrSet(HUSPRGRPID grpId, s16 memberNo, s32 attr)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    HUSPRITE *sp;
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] == HUSPR_NONE) {
        return;
    }
    sp = &HuSprData[gp->sprId[memberNo]];
    sp->attr |= attr;
    sp->dirty |= SPRITE_DIRTY_ATTR;
}

void HuSprAttrReset(HUSPRGRPID grpId, s16 memberNo, s32 attr)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    HUSPRITE *sp;
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] == HUSPR_NONE) {
        return;
    }
    sp = &HuSprData[gp->sprId[memberNo]];
    sp->attr &= ~attr;
    sp->dirty |= SPRITE_DIRTY_ATTR;
}

u16 HuSprAttrGet(HUSPRGRPID grpId, s16 memberNo)
{
    SPR_GRP_GUARD(grpId, 0)
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    HUSPRITE *sp;
    if(gp->sprNum == 0 || gp->sprNum <= memberNo || gp->sprId[memberNo] == HUSPR_NONE) {
#ifdef TARGET_PC
        return grpId; /* r3 still holds the first argument on the console */
#else
        return;
#endif
    }
    sp = &HuSprData[gp->sprId[memberNo]];
    return sp->attr;
}

void HuSprPosSet(HUSPRGRPID grpId, s16 memberNo, float posX, float posY)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->pos.x = posX;
    sp->pos.y = posY;
    sp->dirty |= SPRITE_DIRTY_XFORM;
}

void HuSprZRotSet(HUSPRGRPID grpId, s16 memberNo, float zRot)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->zRot = zRot;
    sp->dirty |= SPRITE_DIRTY_XFORM;
}

void HuSprScaleSet(HUSPRGRPID grpId, s16 memberNo, float scaleX, float scaleY)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->scale.x = scaleX;
    sp->scale.y = scaleY;
    sp->dirty |= SPRITE_DIRTY_XFORM;
}

void HuSprTPLvlSet(HUSPRGRPID grpId, s16 memberNo, float tpLvl)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->a = tpLvl*255;
    sp->dirty |= SPRITE_DIRTY_COLOR;
}

void HuSprColorSet(HUSPRGRPID grpId, s16 memberNo, u8 r, u8 g, u8 b)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->r = r;
    sp->g = g;
    sp->b = b;
    sp->dirty |= SPRITE_DIRTY_COLOR;
}

void HuSprSpeedSet(HUSPRGRPID grpId, s16 memberNo, float speed)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    HuSprData[gp->sprId[memberNo]].speed = speed;
}

void HuSprBankSet(HUSPRGRPID grpId, s16 memberNo, s16 bank)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    ANIMDATA *anim = sp->data;
    ANIMBANK *bank_ptr = &anim->bank[sp->bank];
    ANIMFRAME *frame_ptr = &bank_ptr->frame[sp->animNo];
    sp->bank = bank;
    if(sp->attr & HUSPR_ATTR_REVERSE) {
        sp->animNo = bank_ptr->timeNum-1;
        frame_ptr = &bank_ptr->frame[sp->animNo];
        sp->time = frame_ptr->time;
    } else {
        sp->time = 0;
        sp->animNo = 0;
    }
}

void HuSprAnimNoSet(HUSPRGRPID grpId, s16 memberNo, s16 animNo)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    ANIMDATA *anim = sp->data;
    ANIMBANK *bank_ptr = &anim->bank[sp->bank];
    if(bank_ptr->timeNum <= animNo) {
        OSReport("Error: AnimNoSet Over %d\n", animNo);
        animNo = 0;
    }
    sp->animNo = animNo;
    sp->time = 0;
}

void HuSprAnimNoSetPause(HUSPRGRPID grpId, s16 memberNo, s16 animNo)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    HuSprAnimNoSet(grpId, memberNo, animNo);
    sp->attr |= HUSPR_ATTR_NOANIM;
}

void HuSprGrpPosSet(HUSPRGRPID grpId, float posX, float posY)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    gp->pos.x = posX;
    gp->pos.y = posY;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != -1) {
            HuSprData[gp->sprId[i]].dirty |= SPRITE_DIRTY_XFORM;
        }
    }
}

void HuSprGrpCenterSet(HUSPRGRPID grpId, float centerX, float centerY)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    gp->center.x = centerX;
    gp->center.y = centerY;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprData[gp->sprId[i]].dirty |= SPRITE_DIRTY_XFORM;
        }
    }
}

void HuSprGrpZRotSet(HUSPRGRPID grpId, float zRot)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    gp->zRot = zRot;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprData[gp->sprId[i]].dirty |= SPRITE_DIRTY_XFORM;
        }
    }
}

void HuSprGrpScaleSet(HUSPRGRPID grpId, float scaleX, float scaleY)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    gp->scale.x = scaleX;
    gp->scale.y = scaleY;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprData[gp->sprId[i]].dirty |= SPRITE_DIRTY_XFORM;
        }
    }
}

void HuSprGrpTPLvlSet(HUSPRGRPID grpId, float tpLvl)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprData[gp->sprId[i]].a = tpLvl*255;
            HuSprData[gp->sprId[i]].dirty |= SPRITE_DIRTY_COLOR;
        }
    }
}

void HuSprGrpDrawNoSet(HUSPRGRPID grpId, s32 drawNo)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprData[gp->sprId[i]].drawNo = drawNo;
        }
    }
}

void HuSprDrawNoSet(HUSPRGRPID grpId, s16 memberNo, s32 drawNo)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->drawNo = drawNo;
}

void HuSprPriSet(HUSPRGRPID grpId, s16 memberNo, s16 prio)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->prio = prio;
}

void HuSprGrpScissorSet(HUSPRGRPID grpId, s16 x, s16 y, s16 w, s16 h)
{
    SPR_GRP_GUARD(grpId, )
    HUSPRGRP *gp = &HuSprGrpData[grpId];
    s16 i;
    for(i=0; i<gp->sprNum; i++) {
        if(gp->sprId[i] != HUSPR_NONE) {
            HuSprScissorSet(grpId, i, x, y, w, h);
        }
    }
}

void HuSprScissorSet(HUSPRGRPID grpId, s16 memberNo, s16 x, s16 y, s16 w, s16 h)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    sp->scissorX = x;
    sp->scissorY = y;
    sp->scissorW = w;
    sp->scissorH = h;
}

static s16 bitSizeTbl[11] = { 32, 24, 16, 8, 4, 16, 8, 8, 4, 8, 4 };

ANIMDATA *HuSprAnimMake(s16 sizeX, s16 sizeY, s16 dataFmt)
{
    ANIMLAYER *layer;
    ANIMBMP *bmp;
    ANIMDATA *anim;
    ANIMPAT *pat;
    ANIMFRAME *frame;
    void *temp;
    ANIMBANK *bank;
    ANIMDATA *newAnim;

#ifdef BYTESWAPPING
    // allocated separately, as HuSprAnimRead does, so HuSprAnimKill can free them
    anim = newAnim = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMDATA));
    anim->bank = bank = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMBANK));
    bank->frame = frame = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMFRAME));
    anim->pat = pat = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMPAT));
    pat->layer = layer = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMLAYER));
    anim->bmp = bmp = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMBMP));
    anim->valid = ANIM_DATA_ALLOCATION_VALID;
#else
    anim = newAnim = HuMemDirectMalloc(HEAP_MODEL, sizeof(ANIMDATA)+sizeof(ANIMBANK)+sizeof(ANIMFRAME)
                                            +sizeof(ANIMPAT)+sizeof(ANIMLAYER)+sizeof(ANIMBMP));

    bank = temp = &newAnim[1];
    anim->bank = bank;
    frame = temp = ((char *)temp+sizeof(ANIMBANK));
    bank->frame = frame;
    pat = temp = ((char *)temp+sizeof(ANIMFRAME));
    anim->pat = pat;
    layer = temp = ((char *)temp+sizeof(ANIMPAT));
    pat->layer = layer;
    bmp = temp = ((char *)temp+sizeof(ANIMLAYER));
    anim->bmp = bmp;
#endif
    anim->useNum = 0;
    anim->bankNum = 1;
    anim->patNum = 1;
    anim->bmpNum = (1|ANIM_BMP_ALLOC);
    bank->timeNum = 1;
    bank->unk = 10;
    frame->pat = 0;
    frame->time = 10;
    frame->shiftX = frame->shiftY = frame->flip = 0;
    pat->layerNum = 1;
    pat->centerX = sizeX/2;
    pat->centerY = sizeY/2;
    pat->sizeX = sizeX;
    pat->sizeY = sizeY;
    layer->alpha = 255;
    layer->flip = 0;
    layer->bmpNo = 0;
    layer->startX = layer->startY = 0;
    layer->sizeX = sizeX;
    layer->sizeY = sizeY;
    layer->shiftX = layer->shiftY = 0;
    layer->vtx[0] = layer->vtx[1] = 0;
    layer->vtx[2] = sizeX;
    layer->vtx[3] = 0;
    layer->vtx[4] = sizeX;
    layer->vtx[5] = sizeY;
    layer->vtx[6] = 0;
    layer->vtx[7] = sizeY;
    bmp->pixSize = bitSizeTbl[dataFmt];
    bmp->dataFmt = dataFmt;
    bmp->palNum = 0;
    bmp->sizeX = sizeX;
    bmp->sizeY = sizeY;
    bmp->dataSize = sizeX*sizeY*bitSizeTbl[dataFmt]/8;
    bmp->palData = NULL;
    bmp->data = NULL;
    return anim;
}

void HuSprBGSet(HUSPRGRPID grpId, s16 memberNo, ANIMDATA *bg, s16 bgBank)
{
    SPR_MEMBER_GUARD(grpId, memberNo, )
    HUSPRID sprite = HuSprGrpData[grpId].sprId[memberNo];
    HuSprSprBGSet(sprite, bg, bgBank);
}

void HuSprSprBGSet(HUSPRID sprite, ANIMDATA *bg, s16 bgBank)
{
    HUSPRITE *sp = &HuSprData[sprite];
    sp->bg = bg;
    sp->bgBank = bgBank;
    sp->wrapT = sp->wrapS = GX_REPEAT;
    sp->attr &= ~HUSPR_ATTR_LINEAR;
    HuSprAnimLock(bg);
}

void AnimDebug(ANIMDATA *anim)
{
    ANIMPAT *pat;
    ANIMLAYER *layer;
    s16 i;
    s16 j;
    ANIMFRAME *frame;
    ANIMBANK *bank;
    ANIMBMP *bmp;
    
    OSReport("patNum %d,bankNum %d,bmpNum %d\n", anim->patNum, anim->bankNum, anim->bmpNum & ANIM_BMP_NUM_MASK);
    pat = anim->pat;
    for(i=0; i<anim->patNum; i++) {
        OSReport("PATTERN%d:\n", i);
        OSReport("\tlayerNum %d,center (%d,%d),size (%d,%d)\n", pat->layerNum, pat->centerX, pat->centerX, pat->sizeX, pat->sizeY);
        layer = pat->layer;
        for(j=0; j<pat->layerNum; j++) {
            OSReport("\t\tfileNo %d,flip %x\n", layer->bmpNo, layer->flip);
            OSReport("\t\tstart (%d,%d),size (%d,%d),shift (%d,%d)\n", layer->startX, layer->startY, layer->sizeX, layer->sizeY, layer->shiftX, layer->shiftY);
            if(j != pat->layerNum-1) {
                OSReport("\n");
            }
            layer++;
        }
        pat++;
    }
    bank = anim->bank;
    for(i=0; i<anim->bankNum; i++) {
        OSReport("BANK%d:\n", i);
        OSReport("\ttimeNum %d\n", bank->timeNum);
        frame = bank->frame;
        for(j=0; j<bank->timeNum; j++) {
            OSReport("\t\tpat %d,time %d,shift(%d,%d),flip %x\n", frame->pat, frame->time, frame->shiftX, frame->shiftY, frame->flip);
            frame++;
        }
        bank++;
    }
    bmp = anim->bmp;
    for(i=0; i<anim->bmpNum & ANIM_BMP_NUM_MASK; i++) {
        OSReport("BMP%d:\n", i);
        OSReport("\tpixSize %d,palNum %d,size (%d,%d)\n", bmp->pixSize, bmp->palNum, bmp->sizeX, bmp->sizeY);
        bmp++;
    }
}
#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/firering.h"
#include "REL/m562dll/player.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/sprite.h"
#include "game/mg/timer.h"
#include "humath.h"
#include "string.h"

extern double sin(double x);
extern double cos(double x);
extern double fmod(double x, double y);

// Fire ring attack (rings of fire closing in on / expanding from the arena center)

static void fn_1_19518(M562RingObj *ring);
static s32 fn_1_19694(M562RingObj *ring, s16 pat);
static void fn_1_19790(M562RingPiece *piece, s16 idx, M562RingObj *ring);
static void fn_1_19A3C(M562RingPiece *piece);
static void fn_1_19A98(M562RingPiece *piece);
static void fn_1_1A6E8(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static s32 fn_1_1A728(M562RingPiece *piece);
static s32 fn_1_1A804(M562RingObj *ring);
static s32 fn_1_1AC94(M562RingObj *ring);
static s32 fn_1_1AFB4(M562RingObj *ring);
static s32 fn_1_1B4FC(M562RingObj *ring);
static s32 fn_1_1B9D4(M562RingObj *ring);
static s32 fn_1_1BD6C(M562RingObj *ring);
static s32 fn_1_1C418(M562RingObj *ring);
static s32 fn_1_1CCC4(M562RingObj *ring);
static s32 fn_1_1D320(M562RingObj *ring);
static s32 fn_1_1D9F8(M562RingObj *ring);

// Polyline path used by the zig-zag ring patterns (fn_1_1E9C8..fn_1_1EBBC)
typedef struct M562RingPath_s {
    /* 0x00 */ Vec pt[12];
    /* 0x90 */ s16 num;
    /* 0x92 */ char unk92[2];
} M562RingPath;

void fn_1_1E9C8(M562RingPath *path);
void fn_1_1E9F8(M562RingPath *path, Vec *pt);
void fn_1_1EA38(Vec *out, M562RingPath *path, float t);
Vec *fn_1_1EBBC(Vec *out, M562RingPath *path, s16 from, s16 to, float t);

// TODO(shared header): other units of this module
extern s32 fn_1_814(s32 seNo);
extern void fn_1_83C(s32 seNo);

#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))

extern Vec lbl_1_data_A8C;
extern Vec lbl_1_data_A98;
extern GXColor lbl_1_data_AA4;
extern GXColor lbl_1_data_AA8;

Vec lbl_1_bss_7848;
Vec lbl_1_bss_7854;
Vec lbl_1_bss_7860;
M562RingPath lbl_1_bss_786C;

void fn_1_18E88(M562RingObj *ring, M562Work *work)
{
    M562Work *w = work;
    M562RingPiece *p;
    s32 i;

    memset(ring, 0, 0xD0);
    ring->work = work;
    ring->enable = 0;
    ring->sndId = -1;
    ring->anim0 = HuSprAnimRead(HuDataSelHeapReadNum(0x75006A, 0x10000000, HEAP_MODEL));
    ring->anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x75006B, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        p = &ring->piece[i];
        fn_1_19790(p, (s16)i, ring);
    }
}

void fn_1_18F5C(M562RingObj *ring)
{
    M562Work *w = ring->work;
    s32 i;

    for (i = 0; i < 3; i++) {
        fn_1_19A3C(&ring->piece[i]);
    }
    memset(ring, 0, 0xD0);
}

void fn_1_18FC8(M562RingObj *ring)
{
    M562Work *w = ring->work;
    M562PlayerObj *player = M562_PLAYER(w);
    M562RingPiece *p;
    Vec v;
    float ang;
    float rad;
    float t;
    s32 i;

    if (ring->running == 0) {
        if (ring->state == 4) {
            ring->state = 4;
        } else if (ring->state >= 1) {
            ring->state = 1;
        }
    }
    switch (ring->state) {
    case 4:
        break;
    case 0:
        rad = 650.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        fn_1_19518(ring);
        ring->patNo = 0;
        ring->timer = 0;
        ring->state = 1;
    case 1:
        if (ring->running != 0) {
            if (ring->sndId >= 0) {
                fn_1_83C(ring->sndId);
                ring->sndId = -1;
            }
            ring->timer = 0;
            ring->state = 2;
        }
        break;
    case 2:
        if (ring->sndId < 0) {
            ring->sndId = fn_1_814(0x8A2);
        }
        t = (float)ring->timer / 60.0f;
        rad = 450.0f + 200.0f * (1.0f - t);
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        if (++ring->timer >= 0x3C) {
            MgTimerModeOnSet(w->timer, 1);
            ring->timer = 0;
            ring->state = 3;
            ring->timerA = 0;
            ring->mode = 0;
        }
        break;
    case 3:
        if (ring->sndId < 0) {
            ring->sndId = fn_1_814(0x8A2);
        }
        if (fn_1_19694(ring, ring->order[ring->patNo]) != 0) {
            ring->timerA = 0;
            ring->mode = 0;
            ring->patNo++;
            if (ring->patNo >= 6) {
                ring->patNo = 0;
                ring->timer = 0;
                ring->state = 4;
            } else if (ring->sndId >= 0) {
                fn_1_83C(ring->sndId);
                ring->sndId = -1;
            }
        }
        break;
    }
    for (i = 0; i < 3; i++) {
        p = &ring->piece[i];
        if (ring->enable != 0) {
            p->active = 1;
        } else {
            p->active = 0;
        }
        fn_1_19A98(p);
        if (p->lit != 0 && ring->state != 4 && w->mode == 4 && fn_1_1A728(p) != 0
            && (player->state == 1 || player->state == 2) && player->blink == 0) {
            player->timerA = 0;
            player->mode = 0;
            player->sub = 0;
            player->state = 4;
        }
    }
}

static void fn_1_19518(M562RingObj *ring)
{
    M562Work *w = ring->work;
    s32 i;
    s32 flag;
    s16 val;
    s32 dup;
    s32 j;

    for (i = 0; i < 6; i++) {
        flag = 0;
        do {
            if (w->dif == 0) {
                if (i == 1 || i == 3 || i == 4 || i == 5) {
                    flag = 1;
                }
            } else if (w->dif == 1) {
                if (i == 3 || i == 4 || i == 5) {
                    flag = 1;
                }
            } else if (w->dif == 2) {
                if (i == 4 || i == 5) {
                    flag = 1;
                }
            } else {
                if (i == 5) {
                    flag = 1;
                }
            }
            if (flag != 0) {
                val = (frand() % 5) + 5;
            } else {
                val = frand() % 5;
            }
            dup = 0;
            for (j = 0; j < i; j++) {
                if (ring->order[j] == val) {
                    dup = 1;
                    break;
                }
            }
        } while (dup != 0);
        ring->order[i] = val;
    }
}

static s32 fn_1_19694(M562RingObj *ring, s16 pat)
{
    s32 done = 0;

    {
        switch (pat) {
        case 0:
            done = fn_1_1A804(ring);
            break;
        case 1:
            done = fn_1_1AC94(ring);
            break;
        case 2:
            done = fn_1_1AFB4(ring);
            break;
        case 3:
            done = fn_1_1B4FC(ring);
            break;
        case 4:
            done = fn_1_1B9D4(ring);
            break;
        case 5:
            done = fn_1_1BD6C(ring);
            break;
        case 6:
            done = fn_1_1C418(ring);
            break;
        case 7:
            done = fn_1_1CCC4(ring);
            break;
        case 8:
            done = fn_1_1D320(ring);
            break;
        case 9:
            done = fn_1_1D9F8(ring);
            break;
        }
    }
    return done;
}

static void fn_1_19790(M562RingPiece *piece, s16 idx, M562RingObj *ring)
{
    M562RingObj *rg = ring;
    M562Work *w = rg->work;
    M562Camera *cam = &w->camera[0];
    HU3DPARTICLE *pt;
    HU3DPARTICLEDATA *pd;
    s16 mdl;
    s32 i;

    memset(piece, 0, 0x34);
    piece->ring = ring;
    {
        Vec v = { 0.0f, 0.0f, 0.0f };
        Vec *pv = &v;
        piece->pos = *pv;
    }
    piece->radius = 800.0f;
    piece->count = 0x50;
    piece->light = -1;
    piece->active = piece->lit = 0;
    piece->no = idx;
    piece->angle = ((360.0f / (float)piece->count) / 3.0f) * (float)idx;
    mdl = Hu3DParticleCreate(rg->anim0, 0x50);
    piece->mdl = mdl;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DParticleHookSet(mdl, fn_1_1A6E8);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DParticleAnimModeSet(mdl, 0);
    pt = Hu3DData[mdl].hookData;
    pt->emitCnt = 0;
    pt->work = NULL;
    pt->count = 1;
    pd = pt->data;
    for (i = 0; i < pt->maxCnt; i++) {
        pd->scale = 0.0f;
        pd++;
    }
    mdl = Hu3DParticleCreate(rg->anim1, 0xA0);
    piece->mdl2 = mdl;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DParticleHookSet(mdl, fn_1_1A6E8);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DParticleAnimModeSet(mdl, 0);
    pt = Hu3DData[mdl].hookData;
    pt->emitCnt = 0;
    pt->work = NULL;
    pt->count = 1;
    pd = pt->data;
    for (i = 0; i < pt->maxCnt; i++) {
        pd->scale = 0.0f;
        pd++;
    }
}

static void fn_1_19A3C(M562RingPiece *piece)
{
    if (piece->light >= 0) {
        Hu3DGLightKill(piece->light);
    }
    Hu3DModelKill(piece->mdl2);
    Hu3DModelKill(piece->mdl);
    memset(piece, 0, 0x34);
}

static void fn_1_19A98(M562RingPiece *piece)
{
    M562RingObj *ring = piece->ring;
    M562Work *w = ring->work;
    M562Camera *cam = &w->camera[0];
    GXColor c0 = { 0xFF, 0xE0, 0xE0, 0xE0 };
    GXColor c1 = { 0xFF, 0xE0, 0xD0, 0xFF };
    GXColor glow;
    HU3DPARTICLE *pt;
    HU3DPARTICLEDATA *pd;
    Vec lightPos;
    float t;
    float ang;
    float cl;
    float cl2;
    float sc;
    float cl3;
    float cl4;
    HU3DPARTICLE *pt3;
    HU3DPARTICLE *pt4;
    HU3DPARTICLEDATA *pd3;
    HU3DPARTICLEDATA *pd4;
    s32 i;

    if (piece->active != 0 && piece->lit == 0) {
        piece->light = Hu3DGLightCreateV(&lbl_1_data_A8C, &lbl_1_data_A98, &lbl_1_data_AA4);
        Hu3DGLightStaticSet(piece->light, 1);
        Hu3DGLightSpotSet(piece->light, 2, 36.0f);
        piece->lit = 1;
        piece->glow = 0;
    } else if (piece->active == 0 && piece->lit != 0) {
        pt = Hu3DData[piece->mdl].hookData;
        pd = pt->data;
        for (i = 0; i < pt->maxCnt; i++) {
            pd->scale = 0.0f;
            pd++;
        }
        pt = Hu3DData[piece->mdl2].hookData;
        pd = pt->data;
        for (i = 0; i < pt->maxCnt; i++) {
            pd->scale = 0.0f;
            pd++;
        }
        piece->lit = 0;
    }
    if (piece->lit == 0) {
        if (piece->light >= 0) {
            if (piece->glow > 0) {
                t = (float)piece->glow / 120.0f;
                Hu3DGLightColorSet(piece->light, lbl_1_data_AA8.r * t, lbl_1_data_AA8.g * t, lbl_1_data_AA8.b * t,
                                   lbl_1_data_AA8.a * t);
                piece->glow--;
            } else if (piece->glow == 0) {
                Hu3DGLightKill(piece->light);
                piece->light = -1;
            }
        }
        return;
    }
    if (piece->glow < 0x78 && piece->light >= 0) {
        t = (float)piece->glow / 120.0f;
        Hu3DGLightColorSet(piece->light, lbl_1_data_AA8.r * t, lbl_1_data_AA8.g * t, lbl_1_data_AA8.b * t,
                           lbl_1_data_AA8.a * t);
        piece->glow++;
    } else if (piece->glow >= 0x78) {
        glow = lbl_1_data_AA8;
        t = (float)(w->frameCnt % 4);
        t *= 0.25f;
        t = 0.7f + 0.3f * sin(3.141592653589793 * (180.0f * t) / 180.0);
        glow.r = (float)lbl_1_data_AA8.r * t;
        Hu3DGLightColorSet(piece->light, glow.r, glow.g, glow.b, glow.a);
    }
    t = piece->radius / 800.0f;
    if (t > 1.0f) {
        cl = 1.0f;
    } else {
        if (t < 0.0f) {
            cl2 = 0.0f;
        } else {
            cl2 = t;
        }
        cl = cl2;
    }
    t = cl;
    t = 0.25f + 0.75f * t;
    piece->count = 80.0f * t;
    pt3 = Hu3DData[piece->mdl].hookData;
    pd3 = pt3->data;
    pt4 = Hu3DData[piece->mdl2].hookData;
    pd4 = pt4->data;
    for (i = 0; i < pt3->maxCnt; i++) {
        if (i >= piece->count) {
            pd3->scale = 0.0f;
            pd3++;
            pd4->scale = 0.0f;
            pd4++;
            pd4->scale = 0.0f;
            pd4++;
        } else {
            ang = piece->angle + (float)i * (360.0f / (float)piece->count);
            pd3->cameraBit = cam->camNo;
            pd3->pos.x = piece->pos.x + piece->radius * sin(3.141592653589793 * ang / 180.0);
            pd3->pos.y = 40.0f + piece->pos.y;
            pd3->pos.z = piece->pos.z + piece->radius * cos(3.141592653589793 * ang / 180.0);
            if ((i & 1) != 0) {
                sc = 120.0f;
            } else {
                sc = 140.0f;
            }
            pd3->scale = sc;
            pd3->color = c0;
            pd3++;
            ang = piece->angle + 2.0f * (float)i * (360.0f / (float)(piece->count * 2));
            pd4->cameraBit = cam->camNo;
            pd4->pos.x = piece->pos.x + piece->radius * sin(3.141592653589793 * ang / 180.0);
            pd4->pos.y = 40.0f + piece->pos.y;
            pd4->pos.z = piece->pos.z + piece->radius * cos(3.141592653589793 * ang / 180.0);
            pd4->scale = 50.0f;
            pd4->color = c1;
            pd4++;
            ang = piece->angle + (1.0f + 2.0f * (float)i) * (360.0f / (float)(piece->count * 2));
            pd4->cameraBit = cam->camNo;
            pd4->pos.x = piece->pos.x + piece->radius * sin(3.141592653589793 * ang / 180.0);
            pd4->pos.y = 40.0f + piece->pos.y;
            pd4->pos.z = piece->pos.z + piece->radius * cos(3.141592653589793 * ang / 180.0);
            pd4->scale = 80.0f;
            pd4->color = c1;
            pd4++;
        }
    }
    t = (piece->radius - 190.0f) / 610.0f;
    if (t > 1.0f) {
        cl3 = 1.0f;
    } else {
        if (t < 0.0f) {
            cl4 = 0.0f;
        } else {
            cl4 = t;
        }
        cl3 = cl4;
    }
    t = cl3;
    lightPos = piece->pos;
    lightPos.y += 1000.0f * t;
    Hu3DGLightPosSetV(piece->light, &lightPos, &lbl_1_data_A98);
    piece->angle -= 0.5f;
    piece->frame++;
}

static void fn_1_1A6E8(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data = particleP->data;

    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

static s32 fn_1_1A728(M562RingPiece *piece)
{
    M562RingObj *ring = piece->ring;
    M562Work *w = ring->work;
    M562PlayerObj *player = M562_PLAYER(w);
    s32 hit = 0;
    Vec diff;
    float mag;

    PSVECSubtract(&player->pos, &piece->pos, &diff);
    diff.y = 0.0f;
    mag = PSVECMag(&diff);
    if (mag >= piece->radius - 50.0f) {
        if (mag <= 50.0f + piece->radius && player->pos.y < 50.0f) {
            hit = 1;
        }
    }
    return hit;
}

static s32 fn_1_1A804(M562RingObj *ring)
{
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float ang;
    float rad;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        ring->timerA = 0;
        ring->mode++;
    case 1:
        rad = 450.0f;
        t = (float)ring->timerA / 150.0f;
        rad *= (1.0f - t);
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
        }
        if (ring->timerA++ >= 0x96) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        rad = 450.0f;
        t = (float)ring->timerA / 150.0f;
        rad *= t;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
        }
        if (++ring->timerA >= 0x96) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1AC94(M562RingObj *ring)
{
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float ang;
    float rad;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        ring->timerA = 0;
        ring->mode++;
    case 1:
        rad = 450.0f;
        t = (float)ring->timerA / 300.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            ang -= 360.0f * t;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
        }
        if (++ring->timerA >= 0x12C) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1AFB4(M562RingObj *ring)
{
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float ang;
    float rad;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        ring->timerA = 0;
        ring->mode++;
    case 1:
        rad = 450.0f;
        t = (float)ring->timerA / 150.0f;
        rad *= (0.4f + 0.6f * (1.0f - t));
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f * (0.5f + 0.5f * (1.0f - t));
        }
        if (ring->timerA++ >= 0x96) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        rad = 450.0f;
        t = (float)ring->timerA / 150.0f;
        rad *= (0.4f + 0.6f * t);
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f * (0.5f + 0.5f * t);
        }
        if (++ring->timerA >= 0x96) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1B4FC(M562RingObj *ring)
{
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float ang;
    float rad;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        ring->timerA = 0;
        ring->mode++;
    case 1:
        rad = 450.0f;
        t = (float)ring->timerA / 150.0f;
        rad *= (1.0f - t);
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f + 420.0f * t;
        }
        if (ring->timerA++ >= 0x96) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        rad = 450.0f;
        t = (float)ring->timerA / 150.0f;
        rad *= t;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 800.0f + -420.0f * t;
        }
        if (++ring->timerA >= 0x96) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1B9D4(M562RingObj *ring)
{
    M562RingPiece *p0 = &ring->piece[0];
    M562RingPiece *p1 = &ring->piece[1];
    M562RingPiece *p2 = &ring->piece[2];
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float rad;
    float ang;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        lbl_1_bss_7860 = p0->pos;
        lbl_1_bss_7854 = p1->pos;
        lbl_1_bss_7848 = p2->pos;
        ring->timerA = 0;
        ring->mode++;
    case 1:
        t = (float)ring->timerA / 150.0f;
        p0->pos.z = lbl_1_bss_7860.z + -lbl_1_bss_7860.z * t;
        p1->pos.z = lbl_1_bss_7854.z + -lbl_1_bss_7854.z * t;
        p2->pos.z = lbl_1_bss_7848.z + -lbl_1_bss_7848.z * t;
        if (ring->timerA++ >= 0x96) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        t = (float)ring->timerA / 150.0f;
        p0->pos.z = lbl_1_bss_7860.z * t;
        p1->pos.z = lbl_1_bss_7854.z * t;
        p2->pos.z = lbl_1_bss_7848.z * t;
        if (++ring->timerA >= 0x96) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1BD6C(M562RingObj *ring)
{
    M562RingPiece *p0 = &ring->piece[0];
    M562RingPiece *p1 = &ring->piece[1];
    M562RingPiece *p2 = &ring->piece[2];
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float rad;
    float ang;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        lbl_1_bss_7860 = p0->pos;
        lbl_1_bss_7854 = p1->pos;
        lbl_1_bss_7848 = p2->pos;
        ring->timerA = 0;
        ring->mode++;
    case 1:
        t = (float)ring->timerA / 75.0f;
        p0->radius = 380.0f + 420.0f * t;
        p1->radius = 380.0f + -190.0f * t;
        p2->radius = 380.0f + -190.0f * t;
        p0->pos.x = lbl_1_bss_7860.x + -lbl_1_bss_7860.x * t;
        p0->pos.z = lbl_1_bss_7860.z + -lbl_1_bss_7860.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        t = (float)ring->timerA / 75.0f;
        p0->radius = 800.0f + -610.0f * t;
        p2->radius = 190.0f + 610.0f * t;
        p1->radius = 190.0f;
        p0->pos.x = lbl_1_bss_7860.x * t;
        p0->pos.z = lbl_1_bss_7860.z * t;
        p2->pos.x = lbl_1_bss_7848.x + -lbl_1_bss_7848.x * t;
        p2->pos.z = lbl_1_bss_7848.z + -lbl_1_bss_7848.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 3:
        t = (float)ring->timerA / 75.0f;
        p2->radius = 800.0f + -610.0f * t;
        p1->radius = 190.0f + 610.0f * t;
        p0->radius = 190.0f;
        p2->pos.x = lbl_1_bss_7848.x * t;
        p2->pos.z = lbl_1_bss_7848.z * t;
        p1->pos.x = lbl_1_bss_7854.x + -lbl_1_bss_7854.x * t;
        p1->pos.z = lbl_1_bss_7854.z + -lbl_1_bss_7854.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 4:
        t = (float)ring->timerA / 75.0f;
        p2->radius = 190.0f + 190.0f * t;
        p1->radius = 800.0f + -420.0f * t;
        p0->radius = 190.0f + 190.0f * t;
        p1->pos.x = lbl_1_bss_7854.x * t;
        p1->pos.z = lbl_1_bss_7854.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1C418(M562RingObj *ring)
{
    M562RingPiece *p0 = &ring->piece[0];
    M562RingPiece *p1 = &ring->piece[1];
    M562RingPiece *p2 = &ring->piece[2];
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float rad;
    float ang;
    float t;
    Vec v;
    Vec r1a, r1b, r1c;
    Vec r2a, r2b, r2c;
    Vec r3a, r3b, r3c;
    Vec r4a, r4b, r4c;
    Vec r5a, r5b, r5c;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        fn_1_1E9C8(&lbl_1_bss_786C);
        v.x = p1->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p2->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p2->pos.x;
        v.y = 0.0f;
        v.z = p2->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p1->pos.x;
        v.y = 0.0f;
        v.z = p2->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p0->pos.x;
        v.y = 0.0f;
        v.z = p0->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p0->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p1->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        ring->timerA = 0;
        ring->mode++;
    case 1:
        t = (float)ring->timerA / 60.0f;
        fn_1_1EBBC(&r1a, &lbl_1_bss_786C, 0, 2, t);
        p1->pos = r1a;
        fn_1_1EBBC(&r1b, &lbl_1_bss_786C, 2, 3, t);
        p2->pos = r1b;
        fn_1_1EBBC(&r1c, &lbl_1_bss_786C, 4, 4, t);
        p0->pos = r1c;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        t = (float)ring->timerA / 60.0f;
        fn_1_1EBBC(&r2a, &lbl_1_bss_786C, 2, 2, t);
        p1->pos = r2a;
        fn_1_1EBBC(&r2b, &lbl_1_bss_786C, 3, 4, t);
        p2->pos = r2b;
        fn_1_1EBBC(&r2c, &lbl_1_bss_786C, 4, 5, t);
        p0->pos = r2c;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 3:
        t = (float)ring->timerA / 60.0f;
        fn_1_1EBBC(&r3a, &lbl_1_bss_786C, 2, 2, t);
        p1->pos = r3a;
        fn_1_1EBBC(&r3b, &lbl_1_bss_786C, 4, 4, t);
        p2->pos = r3b;
        fn_1_1EBBC(&r3c, &lbl_1_bss_786C, 5, 7, t);
        p0->pos = r3c;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 4:
        t = (float)ring->timerA / 60.0f;
        fn_1_1EBBC(&r4a, &lbl_1_bss_786C, 2, 4, t);
        p1->pos = r4a;
        fn_1_1EBBC(&r4b, &lbl_1_bss_786C, 4, 7, t);
        p2->pos = r4b;
        fn_1_1EBBC(&r4c, &lbl_1_bss_786C, 1, 2, t);
        p0->pos = r4c;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 5:
        t = (float)ring->timerA / 60.0f;
        fn_1_1EBBC(&r5a, &lbl_1_bss_786C, 4, 6, t);
        p1->pos = r5a;
        fn_1_1EBBC(&r5b, &lbl_1_bss_786C, 1, 2, t);
        p2->pos = r5b;
        fn_1_1EBBC(&r5c, &lbl_1_bss_786C, 2, 4, t);
        p0->pos = r5c;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x3C) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1CCC4(M562RingObj *ring)
{
    M562RingPiece *p0 = &ring->piece[0];
    M562RingPiece *p1 = &ring->piece[1];
    M562RingPiece *p2 = &ring->piece[2];
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float rad;
    float ang;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        lbl_1_bss_7860 = p0->pos;
        lbl_1_bss_7854 = p1->pos;
        lbl_1_bss_7848 = p2->pos;
        ring->timerA = 0;
        ring->mode++;
    case 1:
        t = (float)ring->timerA / 75.0f;
        p0->radius = 380.0f;
        p1->radius = 380.0f + 420.0f * t;
        p2->radius = 380.0f;
        p1->pos.x = lbl_1_bss_7854.x + -lbl_1_bss_7854.x * t;
        p1->pos.z = lbl_1_bss_7854.z + -lbl_1_bss_7854.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        t = (float)ring->timerA / 75.0f;
        p0->radius = 380.0f + 420.0f * t;
        p1->radius = 800.0f + -420.0f * t;
        p2->radius = 380.0f;
        p0->pos.x = lbl_1_bss_7860.x + -lbl_1_bss_7860.x * t;
        p0->pos.z = lbl_1_bss_7860.z + -lbl_1_bss_7860.z * t;
        p1->pos.x = lbl_1_bss_7854.x * t;
        p1->pos.z = lbl_1_bss_7854.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 3:
        t = (float)ring->timerA / 75.0f;
        p0->radius = 800.0f + -420.0f * t;
        p1->radius = 380.0f;
        p2->radius = 380.0f + 420.0f * t;
        p0->pos.x = lbl_1_bss_7860.x * t;
        p0->pos.z = lbl_1_bss_7860.z * t;
        p2->pos.x = lbl_1_bss_7848.x + -lbl_1_bss_7848.x * t;
        p2->pos.z = lbl_1_bss_7848.z + -lbl_1_bss_7848.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 4:
        t = (float)ring->timerA / 75.0f;
        p0->radius = 380.0f;
        p1->radius = 380.0f;
        p2->radius = 800.0f + -420.0f * t;
        p2->pos.x = lbl_1_bss_7848.x * t;
        p2->pos.z = lbl_1_bss_7848.z * t;
        if (ring->timerA++ >= 0x4B) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1D320(M562RingObj *ring)
{
    M562RingPiece *p0 = &ring->piece[0];
    M562RingPiece *p1 = &ring->piece[1];
    M562RingPiece *p2 = &ring->piece[2];
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float rad;
    float ang;
    float t;
    Vec v;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        lbl_1_bss_7860 = p0->pos;
        lbl_1_bss_7854 = p1->pos;
        lbl_1_bss_7848 = p2->pos;
        ring->timerA = 0;
        ring->mode++;
    case 1:
        t = (float)ring->timerA / 60.0f;
        p0->radius = 380.0f + 420.0f * t;
        p1->radius = 380.0f + 420.0f * t;
        p2->radius = 380.0f + 420.0f * t;
        p0->pos.x = lbl_1_bss_7860.x + -lbl_1_bss_7860.x * t;
        p0->pos.z = lbl_1_bss_7860.z + -lbl_1_bss_7860.z * t;
        p1->pos.x = lbl_1_bss_7854.x + -lbl_1_bss_7854.x * t;
        p1->pos.z = lbl_1_bss_7854.z + -lbl_1_bss_7854.z * t;
        p2->pos.x = lbl_1_bss_7848.x + -lbl_1_bss_7848.x * t;
        p2->pos.z = lbl_1_bss_7848.z + -lbl_1_bss_7848.z * t;
        if (ring->timerA++ >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        t = (float)ring->timerA / 60.0f;
        p1->radius = 800.0f + -610.0f * t;
        p1->pos.x = lbl_1_bss_7854.x * t;
        p1->pos.z = lbl_1_bss_7854.z * t;
        if (ring->timerA++ >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 3:
        t = (float)ring->timerA / 60.0f;
        p0->radius = 800.0f + -610.0f * t;
        p0->pos.x = lbl_1_bss_7860.x * t;
        p0->pos.z = lbl_1_bss_7860.z * t;
        p1->radius = 190.0f + 190.0f * t;
        if (ring->timerA++ >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 4:
        t = (float)ring->timerA / 60.0f;
        p2->radius = 800.0f + -610.0f * t;
        p2->pos.x = lbl_1_bss_7848.x * t;
        p2->pos.z = lbl_1_bss_7848.z * t;
        p0->radius = 190.0f + 190.0f * t;
        if (ring->timerA++ >= 0x3C) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 5:
        t = (float)ring->timerA / 60.0f;
        p2->radius = 190.0f + 190.0f * t;
        if (ring->timerA++ >= 0x3C) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

static s32 fn_1_1D9F8(M562RingObj *ring)
{
    M562RingPiece *p0 = &ring->piece[0];
    M562RingPiece *p1 = &ring->piece[1];
    M562RingPiece *p2 = &ring->piece[2];
    M562RingPiece *p;
    s32 done = 0;
    s32 i;
    float rad;
    float ang;
    float t;
    Vec v;
    Vec q2, q3, q4, q5, q6, q7, q8, q9, q10, q11;

    switch (ring->mode) {
    case 0:
        rad = 450.0f;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
            p->radius = 380.0f;
        }
        fn_1_1E9C8(&lbl_1_bss_786C);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p2->pos.x;
        v.y = 0.0f;
        v.z = 0.0f;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p2->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p1->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p0->pos.x;
        v.y = 0.0f;
        v.z = p1->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p0->pos.x;
        v.y = 0.0f;
        v.z = 0.0f;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p0->pos.x;
        v.y = 0.0f;
        v.z = p0->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = p0->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p2->pos.x;
        v.y = 0.0f;
        v.z = p2->pos.z;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = p2->pos.x;
        v.y = 0.0f;
        v.z = 0.0f;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        fn_1_1E9F8(&lbl_1_bss_786C, &v);
        ring->timerA = 0;
        ring->mode++;
    case 1:
        rad = 450.0f;
        t = (float)ring->timerA / 50.0f;
        rad *= (1.0f - t);
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
        }
        if (ring->timerA++ >= 0x32) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 2:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q2, &lbl_1_bss_786C, 0, 1, t);
        p2->pos = q2;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 3:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q3, &lbl_1_bss_786C, 1, 2, t);
        p2->pos = q3;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 4:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q4, &lbl_1_bss_786C, 2, 3, t);
        p2->pos = q4;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 5:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q5, &lbl_1_bss_786C, 3, 4, t);
        p2->pos = q5;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 6:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q6, &lbl_1_bss_786C, 4, 5, t);
        p2->pos = q6;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 7:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q7, &lbl_1_bss_786C, 5, 6, t);
        p2->pos = q7;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 8:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q8, &lbl_1_bss_786C, 6, 7, t);
        p2->pos = q8;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 9:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q9, &lbl_1_bss_786C, 7, 8, t);
        p2->pos = q9;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 10:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q10, &lbl_1_bss_786C, 8, 9, t);
        p2->pos = q10;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 11:
        t = (float)ring->timerA / 20.0f;
        fn_1_1EBBC(&q11, &lbl_1_bss_786C, 9, 10, t);
        p2->pos = q11;
        p1->pos = p2->pos;
        p0->pos = p1->pos;
        p0->pos.y = p1->pos.y = p2->pos.y = 40.0f;
        if (++ring->timerA >= 0x14) {
            ring->timerA = 0;
            ring->mode++;
        }
        break;
    case 12:
        rad = 450.0f;
        t = (float)ring->timerA / 50.0f;
        rad *= t;
        for (i = 0; i < 3; i++) {
            p = &ring->piece[i];
            ang = 60.0f + 120.0f * (float)i;
            v.x = rad * sin(3.141592653589793 * ang / 180.0);
            v.y = 40.0f;
            v.z = rad * cos(3.141592653589793 * ang / 180.0);
            p->pos = v;
        }
        if (++ring->timerA >= 0x32) {
            ring->timerA = 0;
            ring->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

void fn_1_1E9C8(M562RingPath *path)
{
    memset(path, 0, sizeof(M562RingPath));
}

void fn_1_1E9F8(M562RingPath *path, Vec *pt)
{
    if (path->num < 12) {
        path->pt[path->num] = *pt;
        path->num++;
    }
}

void fn_1_1EA38(Vec *out, M562RingPath *path, float t)
{
    Vec diff;
    Vec res;
    float step;
    float frac;
    s16 idx;

    if (t >= 1.0f) {
        t = fmod(t, 1.0);
    }
    step = 1.0f / (float)(path->num - 1);
    idx = t / step;
    PSVECSubtract(&path->pt[idx + 1], &path->pt[idx], &diff);
    frac = (t - step * (float)idx) / step;
    PSVECScale(&diff, &diff, frac);
    PSVECAdd(&path->pt[idx], &diff, &res);
    *out = res;
}

Vec *fn_1_1EBBC(Vec *out, M562RingPath *path, s16 from, s16 to, float t)
{
    Vec res;
    Vec diff;
    float inv;
    float a;
    float b;
    float mid;
    float pos;
    float step;
    float frac;
    s16 idx;

    inv = 1.0f / (float)(path->num - 1);
    a = (float)from * inv;
    b = (float)to * inv;
    mid = a + t * (b - a);
    pos = mid;
    if (pos >= 1.0f) {
        pos = fmod(pos, 1.0);
    }
    step = 1.0f / (float)(path->num - 1);
    idx = pos / step;
    PSVECSubtract(&path->pt[idx + 1], &path->pt[idx], &diff);
    frac = (pos - step * (float)idx) / step;
    PSVECScale(&diff, &diff, frac);
    PSVECAdd(&path->pt[idx], &diff, &res);
    *out = res;
    {
        Vec **pp = &out;
        return *pp;
    }
}

Vec lbl_1_data_A8C = { 0.0f, 7000.0f, 0.0f };
Vec lbl_1_data_A98 = { 0.0f, -1.0f, 0.02f };
GXColor lbl_1_data_AA4 = { 0, 0, 0, 0 };
GXColor lbl_1_data_AA8 = { 0xA0, 0x20, 0x00, 0xFF };

#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/effect.h"
#include "REL/m562dll/col.h"
#include "REL/m562dll/koopa.h"
#include "REL/m562dll/koopaboss.h"
#include "REL/m562dll/player.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "string.h"

extern double sin(double x);
extern double cos(double x);
extern double atan2(double y, double x);
extern float fn_1_36EC(float cur, float target, float rate);

// Bowser boss (the giant one): attack states, sun bombs, fire breath
static void fn_1_10348(M562KoopaCol *a, M562KoopaCol *b);
static void fn_1_10520(M562PlayerObj *player);
static void fn_1_10588(M562BossBomb *bomb, M562KoopaCol *col);
static void fn_1_10784(M562BossBomb *a, M562BossBomb *b);
static void fn_1_10918(M562BossBomb *bomb, M562KoopaCol *col);
static void fn_1_10AF0(M562PlayerObj *player, M562BossBomb *bomb);
static void fn_1_10FEC(M562PlayerObj *player);
static void fn_1_11634(M562BossObj *boss);
static s32 fn_1_1183C(M562BossObj *boss);
static s32 fn_1_12280(M562BossObj *boss);
static s32 fn_1_12A38(M562BossObj *boss);
static void fn_1_12BA8(M562BossObj *boss);
static void fn_1_13A24(M562BossObj *boss);
static s32 fn_1_13C1C(M562PlayerObj *player, Vec *center, float radius);

// TODO(shared header): other units of this module
extern M562MechaBolt *fn_1_181FC(M562Mecha *mecha, Vec *pos, float angle);
extern void fn_1_1EE3C(M562BossBombMgr *mgr, M562BossObj *boss);
extern void fn_1_1F138(M562BossBombMgr *mgr);
extern void fn_1_1F208(M562BossBombMgr *mgr);
extern M562BossBomb *fn_1_1F298(M562BossBombMgr *mgr, Vec *pos);

#define M562_ANG(x, z) (180.0 * (atan2((x), (z)) / 3.141592653589793))
#define M562_ANGW(x, z) \
    (M562_ANG(x, z) > 180.0 ? M562_ANG(x, z) - 360.0 \
                            : (M562_ANG(x, z) <= -180.0 ? 360.0 + M562_ANG(x, z) : M562_ANG(x, z)))
#define M562_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))
// TODO(shared header): M562Work.mode is read as u16 (lhz/cmplwi) in this unit
#define M562_MODE(w) (*(u16 *)&(w)->mode)

s32 lbl_1_data_880[19] = {
    0x75003D, 0x75003E, 0x75003F, 0x750040, 0x750041, 0x750042, 0x750043, 0x750044, 0x750045, 0x750046,
    0x750047, 0x750048, 0x750049, 0x75004A, 0x75004B, 0x75004C, 0x75004D, 0x75004E, 0x75004F,
};
Vec lbl_1_data_8CC = { 0.0f, -500.0f, -1250.0f };
Vec lbl_1_data_8D8 = { 0.0f, 0.0f, -100.0f };
char lbl_1_data_8E4[19] = "g000mSP-itemhook_R";
char lbl_1_data_8F7[19] = "g000mSP-itemhook_L";
char lbl_1_data_90A[14] = "g000mSP-head";

M562BossBomb *lbl_1_bss_7828;
s16 lbl_1_bss_782C;
s16 lbl_1_bss_782E;
M562MechaBolt *lbl_1_bss_7830;
s32 lbl_1_bss_7834;
float lbl_1_bss_7838;
s16 lbl_1_bss_783C;

void fn_1_F784(M562BossObj *boss, M562Work *work)
{
    M562Work *w = work;
    M562Camera *cam = &w->camera[0];
    s16 mdl;
    s32 i;

    memset(boss, 0, 0x3F8);
    boss->work = work;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x75001A, 0x10000000, HEAP_MODEL));
    boss->mdl = mdl;
    Hu3DModelScaleSet(mdl, 5.5f, 5.5f, 5.5f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    boss->enable = boss->shown = 0;
    boss->pos = lbl_1_data_8CC;
    Hu3DModelPosSet(mdl, boss->pos.x, boss->pos.y, boss->pos.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 19; i++) {
        boss->mot[i] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_880[i], 0x10000000, HEAP_MODEL));
    }
    Hu3DMotionSet(mdl, boss->mot[1]);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DMotionShiftSet(mdl, boss->mot[1], 0.0f, 4.0f, 0x40000001);
    boss->motNo = boss->motGoal = 1;
    boss->motLoop = 1;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x75001C, 0x10000000, HEAP_MODEL));
    boss->fireMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    boss->fireMot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750051, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, boss->fireMot);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x75001F, 0x10000000, HEAP_MODEL));
    boss->impactMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    boss->impactMot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750054, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, boss->impactMot);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x75001D, 0x10000000, HEAP_MODEL));
    boss->orbMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    boss->orbMot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750052, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, boss->orbMot);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x75001E, 0x10000000, HEAP_MODEL));
    boss->hitMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.5f, 1.5f, 1.5f);
    Hu3DModelRotSet(mdl, -30.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    boss->hitMot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750053, 0x10000000, HEAP_MODEL));
    Hu3DMotionSpeedSet(mdl, 0.75f);
    Hu3DMotionSet(mdl, boss->hitMot);
    Hu3DModelAttrReset(mdl, 0x40000001);
    boss->hitOn = 0;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x750015, 0x10000000, HEAP_MODEL));
    boss->fireShadowMdl = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x750022, 0x10000000, HEAP_MODEL));
    boss->chargeMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    boss->chargeMot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750057, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, boss->chargeMot);
    Hu3DMotionSpeedSet(mdl, 9.66f);
    Hu3DModelAttrSet(mdl, 0x40000001);
    boss->light = -1;
    boss->lightAmt = 0.0f;
    boss->sndId = -1;
    if (w->dif == 0) {
        boss->interval = 0x3C;
    } else if (w->dif == 1) {
        boss->interval = 0x50;
    } else if (w->dif == 2) {
        boss->interval = 0x64;
    } else {
        boss->interval = 0x78;
    }
    boss->hp = 5;
    fn_1_1EE3C(&boss->bombs, boss);
    boss->state = 1;
    boss->timer = 0x64;
    fn_1_2CD6C((M562ColList *)((char *)w + 0x288C), 0x2D);
    fn_1_2CE3C((M562ColList *)((char *)w + 0x288C), (M562ColCallback)fn_1_10348);
}

void fn_1_10018(M562BossObj *boss)
{
    M562Work *w = boss->work;
    s32 i;

    if (boss->light >= 0) {
        Hu3DGLightKill(boss->light);
    }
    fn_1_2CDE8((M562ColList *)((char *)w + 0x288C));
    fn_1_1F138(&boss->bombs);
    Hu3DMotionKill(boss->chargeMot);
    Hu3DModelKill(boss->chargeMdl);
    Hu3DModelKill(boss->fireShadowMdl);
    Hu3DMotionKill(boss->hitMot);
    Hu3DModelKill(boss->hitMdl);
    Hu3DMotionKill(boss->orbMot);
    Hu3DModelKill(boss->orbMdl);
    Hu3DMotionKill(boss->impactMot);
    Hu3DModelKill(boss->impactMdl);
    Hu3DMotionKill(boss->fireMot);
    Hu3DModelKill(boss->fireMdl);
    for (i = 0; i < 19; i++) {
        Hu3DMotionKill(boss->mot[i]);
    }
    Hu3DModelKill(boss->mdl);
    memset(boss, 0, 0x3F8);
}

Mtx *fn_1_1010C(M562BossObj *boss)
{
    if (boss->hookRValid == 0) {
        Hu3DModelObjMtxGet(boss->mdl, lbl_1_data_8E4, boss->hookR);
        boss->hookRValid = 1;
    }
    return &boss->hookR;
}

Mtx *fn_1_10160(M562BossObj *boss)
{
    if (boss->hookLValid == 0) {
        Hu3DModelObjMtxGet(boss->mdl, lbl_1_data_8F7, boss->hookL);
        boss->hookLValid = 1;
    }
    return &boss->hookL;
}

Mtx *fn_1_101B4(M562BossObj *boss)
{
    if (boss->headValid == 0) {
        Hu3DModelObjMtxGet(boss->mdl, lbl_1_data_90A, boss->head);
        boss->headValid = 1;
    }
    return &boss->head;
}

void fn_1_10208(M562BossObj *boss)
{
    M562BossBombMgr *mgr = &boss->bombs;
    s32 i;
    s32 cleared;
    M562BossBomb *bomb;

    if (boss->state != 7) {
        boss->motGoal = 9;
        boss->motLoop = 0;
        if (boss->sndId >= 0) {
            fn_1_83C(boss->sndId);
            boss->sndId = -1;
        }
        fn_1_814(0x8B4);
        cleared = 0;
        if (boss->fireStep != 1 && boss->fireStep == 2) {
            boss->fireTimer = 0;
            boss->fireStep = 5;
            cleared = 1;
        }
        boss->prevState = boss->state;
        boss->timer = 0x3C;
        if (boss->state == 6 && cleared == 0) {
            boss->prevState = 1;
            boss->timer = boss->interval;
        }
        boss->state = 7;
        Hu3DModelAttrSet(boss->orbMdl, 1);
        for (i = 0; i < 5; i++) {
            bomb = &mgr->bomb[i];
            if (bomb->active != 0 && bomb->state <= 2) {
                bomb->unk8 = 0;
                bomb->state = 8;
            }
        }
        boss->hp--;
    }
}

static void fn_1_10348(M562KoopaCol *a, M562KoopaCol *b)
{
    if (a->id == 0 && b->id == 4) {
        fn_1_10520((M562PlayerObj *)a->user);
    } else if (b->id == 0 && a->id == 4) {
        fn_1_10520((M562PlayerObj *)b->user);
    } else if (a->id == 0 && b->id == 5) {
        fn_1_10AF0((M562PlayerObj *)a->user, (M562BossBomb *)b->user);
    } else if (b->id == 0 && a->id == 5) {
        fn_1_10AF0((M562PlayerObj *)b->user, (M562BossBomb *)a->user);
    } else if (a->id == 0 && b->id == 6) {
        fn_1_10FEC((M562PlayerObj *)a->user);
    } else if (b->id == 0 && a->id == 6) {
        fn_1_10FEC((M562PlayerObj *)b->user);
    } else if (a->id == 5 && b->id == 4) {
        fn_1_10588((M562BossBomb *)a->user, b);
    } else if (b->id == 5 && a->id == 4) {
        fn_1_10588((M562BossBomb *)b->user, a);
    } else if (a->id == 5 && b->id == 7) {
        fn_1_10918((M562BossBomb *)a->user, b);
    } else if (b->id == 5 && a->id == 7) {
        fn_1_10918((M562BossBomb *)b->user, a);
    } else if (b->id == 5 && a->id == 5) {
        fn_1_10784((M562BossBomb *)a->user, (M562BossBomb *)b->user);
    }
}

static void fn_1_10520(M562PlayerObj *player)
{
    M562Work *w = player->work;

    if ((player->state == 1 || player->state == 2) && player->blink == 0 && M562_MODE(w) == 4) {
        player->timerA = 0;
        player->mode = 0;
        player->sub = 0;
        player->state = 4;
    }
}

static void fn_1_10588(M562BossBomb *bomb, M562KoopaCol *col)
{
    M562KoopaCol *c = col;
    float dist;
    float t;
    Vec diff;

    PSVECSubtract(&bomb->pos, &c->pos, &diff);
    diff.y = 0.0f;
    dist = PSVECMag(&diff);
    if (dist < 100.0f) {
        if (bomb->state == 5) {
            bomb->state = 6;
        }
        PSVECSubtract(&bomb->pos, &lbl_1_data_8D8, &diff);
        diff.y = 0.0f;
        dist = PSVECMag(&diff);
        t = dist / 800.0f;
        t = M562_CLAMP01(t);
        t = 1.0f - t;
        if (diff.z < 200.0f) {
            diff.z = 200.0f;
        }
        if (!diff.x && !diff.z) {
            diff.z = 800.0f;
        }
        PSVECScale(&diff, &diff, 0.05f * t);
        PSVECAdd(&bomb->pos, &diff, &bomb->pos);
    }
}

static void fn_1_10784(M562BossBomb *a, M562BossBomb *b)
{
    Vec diff;
    float dist;

    PSVECSubtract(&a->pos, &b->pos, &diff);
    dist = PSVECMag(&diff);
    if (dist < 80.0f) {
        diff.y = 0.0f;
        dist = PSVECMag(&diff);
        if (diff.x || diff.z) {
            PSVECNormalize(&diff, &diff);
        } else {
            diff.z = 1.0f;
        }
        PSVECScale(&diff, &diff, 0.5f * (80.0f - dist));
        PSVECAdd(&a->pos, &diff, &a->pos);
        PSVECScale(&diff, &diff, -1.0f);
        PSVECAdd(&b->pos, &diff, &b->pos);
        if (a->pos.y < 0.0f) {
            a->pos.y = 0.0f;
        }
        if (b->pos.y < 0.0f) {
            b->pos.y = 0.0f;
        }
    }
}

static void fn_1_10918(M562BossBomb *bomb, M562KoopaCol *col)
{
    M562BossBombMgr *mgr = bomb->mgr;
    M562BossObj *boss = mgr->boss;
    M562Work *w = boss->work;
    M562PlayerObj *player = M562_PLAYER(w);
    M562Camera *cam = &w->camera[0];
    float dist;
    Vec diff;

    PSVECSubtract(&bomb->pos, &col->pos, &diff);
    dist = PSVECMag(&diff);
    if (dist < 40.0f + col->radius) {
        if (diff.x || diff.z) {
            PSVECNormalize(&diff, &diff);
        } else {
            diff.z = 1.0f;
        }
        PSVECScale(&diff, &diff, (40.0f + col->radius) - dist);
        PSVECAdd(&bomb->pos, &diff, &bomb->pos);
        if (bomb->kind == 2 && boss->state != 7) {
            fn_1_10208(boss);
            Hu3DMotionTimeSet(boss->hitMdl, 0.0f);
            Hu3DModelPosSet(boss->hitMdl, bomb->pos.x, 100.0f + bomb->pos.y, bomb->pos.z);
            Hu3DModelAttrReset(boss->hitMdl, 1);
            boss->hitOn = 1;
            bomb->state = 0xA;
            fn_1_814(0x8B2);
            fn_1_21B68(cam, 1, 0x32, 80.0f, 0.9f, 90.0f);
            omVibrate(player->padNo, 0xA, 0xC, 0);
        }
    }
}

static void fn_1_10AF0(M562PlayerObj *player, M562BossBomb *bomb)
{
    s32 hit;
    M562Work *w = player->work;
    float pLo;
    float pHi;
    float bLo;
    float bHi;
    float dist;
    float midP;
    float midB;
    float dP;
    float dB;
    float dMax;
    float dMin;
    float dMid;
    float ratio;
    Vec diff;

    pLo = player->pos.y;
    pHi = pLo + player->height;
    bLo = bomb->pos.y;
    bHi = 80.0f + bLo;
    diff.x = player->pos.x - bomb->pos.x;
    diff.y = 0.0f;
    diff.z = player->pos.z - bomb->pos.z;
    dist = PSVECMag(&diff);
    if (((pHi == bHi && pLo == bLo) || (pHi <= bHi && pHi >= bLo) || (pLo <= bHi && pLo >= bLo)
         || (bHi <= pHi && bHi >= pLo) || (bLo <= pHi && bLo >= pLo))
        && dist < 100.0f) {
        if (diff.x || diff.z) {
            PSVECNormalize(&diff, &diff);
        } else {
            diff.x = 0.0f;
            diff.z = 1.0f;
        }
        PSVECScale(&diff, &diff, 100.0f - dist);
        midP = 0.5f * (pLo + pHi);
        midB = 0.5f * (bLo + bHi);
        dP = M562_ABS(midP - pLo);
        dB = M562_ABS(midB - bLo);
        dMax = dP > dB ? dP : dB;
        dMin = dP > dB ? dB : dP;
        dMid = M562_ABS(midP - midB);
        ratio = dMid < dMax ? 1.0f : 1.0f - ((dMid - dMax) / dMin);
        player->pos.x += 0.5f * diff.x * ratio;
        player->pos.z += 0.5f * diff.z * ratio;
        bomb->pos.x -= 0.5f * diff.x * ratio;
        bomb->pos.z -= 0.5f * diff.z * ratio;
    }
    hit = 0;
    diff.x = player->pos.x - bomb->pos.x;
    diff.y = player->pos.y - bomb->pos.y;
    diff.z = player->pos.z - bomb->pos.z;
    dist = PSVECMag(&diff);
    if (dist < bomb->radius && bomb->kind == 0) {
        hit = 1;
    }
    if (hit != 0 && (player->state == 1 || player->state == 2) && player->blink == 0 && M562_MODE(w) == 4) {
        player->timerA = 0;
        player->mode = 0;
        player->sub = 0;
        player->state = 4;
    }
}

static void fn_1_10FEC(M562PlayerObj *player)
{
    M562Work *w = player->work;

    if ((player->state == 1 || player->state == 2) && player->blink == 0 && M562_MODE(w) == 4) {
        player->timerA = 0;
        player->mode = 0;
        player->sub = 0;
        player->state = 5;
    }
}

void fn_1_11054(M562BossObj *boss)
{
    M562Work *w = boss->work;
    M562PlayerObj *player = M562_PLAYER(w);
    s16 mdl;
    u32 attr;
    Mtx *head;
    float t;
    float maxTime;
    Mtx mtxB;
    Mtx mtxA;
    Vec ofs;
    Vec pos;
    Vec dir;

    if (boss->enable != 0 && boss->shown == 0) {
        Hu3DModelAttrReset(boss->mdl, 1);
        boss->shown = 1;
    } else if (boss->enable == 0 && boss->shown != 0) {
        Hu3DModelAttrSet(boss->mdl, 1);
        boss->shown = 0;
    }
    if (boss->shown != 0) {
        if (boss->unk1C == 0) {
            if (boss->state != 0 && boss->state != 7) {
                Hu3DModelAttrSet(boss->orbMdl, 1);
                boss->rotGoal = 0.0f;
                boss->motGoal = 1;
                boss->motLoop = 1;
                boss->state = 0;
            }
        } else if (boss->state == 0) {
            boss->state = 1;
        }
        switch (boss->state) {
        case 1:
            fn_1_11634(boss);
            if (--boss->timer <= 0) {
                boss->state = 2;
                boss->timer = 0;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        case 2:
            if (fn_1_1183C(boss) != 0) {
                boss->state = 3;
                boss->timer = boss->interval;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        case 3:
            fn_1_11634(boss);
            if (--boss->timer <= 0) {
                boss->state = 4;
                boss->timer = 0;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        case 4:
            if (fn_1_12280(boss) != 0) {
                boss->state = 5;
                boss->timer = boss->interval;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        case 5:
            fn_1_11634(boss);
            if (--boss->timer <= 0) {
                boss->state = 6;
                boss->timer = 0;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        case 6:
            if (fn_1_12A38(boss) != 0) {
                boss->state = 1;
                boss->timer = boss->interval;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        case 7:
            if (--boss->timer <= 0) {
                if (boss->unk1C == 0) {
                    boss->rotGoal = 0.0f;
                    boss->motGoal = 1;
                    boss->motLoop = 1;
                    boss->state = 0;
                } else {
                    boss->state = boss->prevState;
                }
                boss->timer = 0;
                boss->mode = 0;
                boss->timerA = 0;
            }
            break;
        }
        mdl = boss->mdl;
        if (boss->motNo != boss->motGoal && Hu3DMotionShiftIDGet(mdl) < 0) {
            boss->motNo = boss->motGoal;
            Hu3DModelAttrReset(mdl, 0x40000001);
            if (boss->motLoop != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, boss->mot[boss->motNo], 0.0f, 4.0f, attr);
        }
        Hu3DModelPosSet(boss->mdl, boss->pos.x, boss->pos.y, boss->pos.z);
        Hu3DModelRotSet(boss->mdl, boss->rot.x, boss->rot.y, boss->rot.z);
        if (M562_MODE(w) == 4 || M562_MODE(w) == 5) {
            boss->rotY = fn_1_36EC(boss->rotGoal, boss->rotY, 0.96f);
            Hu3DMotionForceSet(boss->mdl, lbl_1_data_90A, 0x100, boss->rotY);
        }
        fn_1_1F208(&boss->bombs);
        fn_1_12BA8(boss);
        fn_1_13A24(boss);
        t = 0.5f * player->height;
        pos = player->pos;
        pos.y += t;
        fn_1_2CE8C((M562ColList *)((char *)w + 0x288C), 0, 0, &pos, t, (s32)player);
        if (boss->headValid == 0) {
            Hu3DModelObjMtxGet(boss->mdl, lbl_1_data_90A, boss->head);
            boss->headValid = 1;
        }
        head = &boss->head;
        PSMTXCopy(*head, mtxB);
        dir.x = mtxB[0][2];
        dir.y = mtxB[1][2];
        dir.z = mtxB[2][2];
        PSVECNormalize(&dir, &dir);
        PSMTXRotRad(mtxA, 'X', -1.2217305f);
        PSMTXMultVec(mtxA, &dir, &ofs);
        PSVECScale(&ofs, &ofs, 220.0f);
        Hu3DMtxTransGet(*head, &pos);
        PSVECAdd(&pos, &ofs, &pos);
        fn_1_2CE8C((M562ColList *)((char *)w + 0x288C), 7, 0, &pos, 250.0f, (s32)boss);
        fn_1_2CE44((M562ColList *)((char *)w + 0x288C));
        if (boss->hitOn != 0) {
            maxTime = Hu3DMotionMaxTimeGet(boss->hitMdl);
            if (Hu3DMotionTimeGet(boss->hitMdl) >= maxTime) {
                Hu3DModelAttrSet(boss->hitMdl, 1);
                boss->hitOn = 0;
            }
        }
        boss->hookRValid = 0;
        boss->hookLValid = 0;
        boss->headValid = 0;
    }
}

static void fn_1_11634(M562BossObj *boss)
{
    M562Work *w = boss->work;
    M562PlayerObj *player = M562_PLAYER(w);
    Vec diff;

    boss->motGoal = 1;
    boss->motLoop = 1;
    PSVECSubtract(&player->pos, &boss->pos, &diff);
    diff.y = 0.0f;
    // ORIGINAL BUG: tests diff.y (always 0) instead of diff.z
    if (diff.x || diff.y) {
        PSVECNormalize(&diff, &diff);
    }
    boss->rotGoal = M562_ANGW(diff.x, diff.z);
}

static s32 fn_1_1183C(M562BossObj *boss)
{
    M562Work *w = boss->work;
    M562PlayerObj *player = M562_PLAYER(w);
    M562BossBombMgr *mgr = &boss->bombs;
    M562BossBomb *bomb;
    s32 done;
    float r;
    Vec diff;
    Vec pos;

    PSVECSubtract(&player->pos, &boss->pos, &diff);
    diff.y = 0.0f;
    // ORIGINAL BUG: tests diff.y (always 0) instead of diff.z
    if (diff.x || diff.y) {
        PSVECNormalize(&diff, &diff);
    }
    boss->rotGoal = M562_ANGW(diff.x, diff.z);
    done = 0;
    switch (boss->mode) {
    case 0:
        lbl_1_bss_782C = (frand() % 3) + 2;
        if (lbl_1_bss_782C + mgr->count > 4) {
            lbl_1_bss_782C -= lbl_1_bss_782C + (mgr->count - 4);
        }
        lbl_1_bss_782C = lbl_1_bss_782C > 4 ? 4 : (lbl_1_bss_782C < 0 ? 0 : lbl_1_bss_782C);
        if (lbl_1_bss_782C == 0) {
            done = 1;
            break;
        }
        lbl_1_bss_782E = 0;
        boss->timerA = 0;
        boss->mode++;
    case 1:
        boss->motGoal = 2;
        boss->motLoop = 0;
        boss->timerA++;
        if (boss->timerA == 0x28) {
            bomb = fn_1_1F298(mgr, &player->pos);
            if (!bomb) {
                return 1;
            }
            {
                Vec vel0 = { 0.0f, 50.0f, 150.0f };
                Vec *pv0 = &vel0;
                bomb->vel = *pv0;
            }
            lbl_1_bss_7828 = bomb;
            if (boss->sndId < 0) {
                boss->sndId = fn_1_814(0x8A9);
            }
            break;
        }
        if (boss->timerA >= 0x5A) {
            boss->timerA = 0;
            boss->mode++;
        }
        break;
    case 2:
        if (player->pos.x <= -341.66666f) {
            boss->motGoal = 4;
            boss->motLoop = 0;
        } else if (player->pos.x >= 341.66666f) {
            boss->motGoal = 5;
            boss->motLoop = 0;
        } else {
            boss->motGoal = 3;
            boss->motLoop = 0;
        }
        boss->timerA = 0;
        boss->mode++;
        break;
    case 3:
        if (boss->timerA == 0x14) {
            fn_1_814(0x8AA);
        }
        if (++boss->timerA > 0x1E) {
            bomb = lbl_1_bss_7828;
            bomb->unk18 = 1;
            r = (float)(frand() % 10000) / 10000.0f;
            pos = player->pos;
            if (w->dif == 0) {
                if ((u32)(frand() % 10000) < 0x1770U) {
                    pos.x = pos.x + 40.0 * (player->unkC0 * sin(3.141592653589793 * player->rotY / 180.0));
                    pos.z = pos.z + 40.0 * (player->unkC0 * cos(3.141592653589793 * player->rotY / 180.0));
                } else {
                    pos.x = pos.x + (r - 0.5f) * (100.0 * sin(3.141592653589793 * player->rotY / 180.0));
                    pos.z = pos.z + (r - 0.5f) * (100.0 * cos(3.141592653589793 * player->rotY / 180.0));
                }
            } else {
                pos.x = pos.x + (r - 0.5f) * (500.0 * sin(3.141592653589793 * player->rotY / 180.0));
                pos.z = pos.z + (r - 0.5f) * (500.0 * cos(3.141592653589793 * player->rotY / 180.0));
            }
            pos.x = pos.x > 1025.0f ? 1025.0f : (pos.x < -1025.0f ? -1025.0f : pos.x);
            pos.z = pos.z > 500.0f ? 500.0f : (pos.z < -300.0f ? -300.0f : pos.z);
            bomb->target = pos;
            boss->timerA = 0;
            boss->mode++;
        }
        break;
    case 4:
        bomb = lbl_1_bss_7828;
        bomb->vel.x *= 0.9f;
        bomb->vel.z *= 0.9f;
        boss->timerA++;
        if (lbl_1_bss_782E >= lbl_1_bss_782C - 1) {
            if (boss->sndId >= 0) {
                fn_1_83C(boss->sndId);
                boss->sndId = -1;
            }
            if (++boss->timerA >= 0x28) {
                boss->motGoal = 1;
                boss->motLoop = 1;
                boss->timerA = 0;
                boss->mode = 0;
                done = 1;
            }
            break;
        }
        if (boss->timerA == 0x28) {
            bomb = fn_1_1F298(mgr, &player->pos);
            if (!bomb) {
                return 1;
            }
            {
                Vec vel1 = { 0.0f, 50.0f, 150.0f };
                Vec *pv1 = &vel1;
                bomb->vel = *pv1;
            }
            lbl_1_bss_7828 = bomb;
            break;
        }
        if (boss->timerA >= 0x3C) {
            lbl_1_bss_782E++;
            boss->motNo = 2;
            boss->timerA = 0;
            boss->mode = 2;
        }
        break;
    }
    return done;
}

char lbl_1_data_938[20] = "g000mSP-itemhook_M";

static s32 fn_1_12280(M562BossObj *boss)
{
    M562Work *w = boss->work;
    M562PlayerObj *player = M562_PLAYER(w);
    M562Mecha *mecha = (M562Mecha *)w->mecha;
    Mtx mtx;
    Vec pos;
    Vec off;
    M562MechaBolt *bolt;
    s32 done;
    float t;
    float scale;
    float y;
    float cl;
    float cl2;

    Hu3DModelObjMtxGet(boss->mdl, lbl_1_data_938, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    done = 0;
    switch (boss->mode) {
    case 0:
        boss->motGoal = 6;
        boss->motLoop = 0;
        Hu3DModelScaleSet(boss->orbMdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(boss->orbMdl, 1);
        lbl_1_bss_7834 = 0;
        lbl_1_bss_7830 = NULL;
        lbl_1_bss_7838 = boss->rotGoal;
        boss->timerA = 0;
        boss->mode++;
    case 1:
        if (boss->sndId < 0) {
            boss->sndId = fn_1_814(0x8AC);
        }
        off.x = 50.0 * sin(3.141592653589793 * boss->rotY / 180.0);
        off.y = 0.0f;
        off.z = 50.0 * cos(3.141592653589793 * boss->rotY / 180.0);
        PSVECAdd(&pos, &off, &pos);
        t = (float)boss->timerA / 90.0f;
        y = pos.y + 3.0 * cos(3.141592653589793 * (24.0f * (360.0f * t)) / 180.0);
        Hu3DModelPosSet(boss->orbMdl, pos.x + 3.0 * sin(3.141592653589793 * (24.0f * (360.0f * t)) / 180.0), y, pos.z);
        scale = 8.0f * t;
        scale = scale + 0.5 * sin(3.141592653589793 * (18.0f * (360.0f * t)) / 180.0);
        Hu3DModelScaleSet(boss->orbMdl, scale, scale, scale);
        if (++boss->timerA >= 0x5A) {
            lbl_1_bss_783C = frand();
            boss->motGoal = 7;
            boss->motLoop = 0;
            boss->timerA = 0;
            boss->mode++;
        }
        break;
    case 2:
        if (boss->sndId >= 0) {
            fn_1_83C(boss->sndId);
            boss->sndId = -1;
        }
        if (boss->timerA % 8 == 0) {
            omVibrate(player->padNo, 5, 0xC, 0);
        }
        t = (float)(boss->timerA % 90) / 90.0f;
        if ((lbl_1_bss_783C & 1) != 0) {
            boss->rotGoal = lbl_1_bss_7838 + 45.0 * sin(3.141592653589793 * (360.0f * t) / 180.0);
        } else {
            boss->rotGoal = lbl_1_bss_7838 + 45.0 * sin(3.141592653589793 * (360.0f * (1.0f - t)) / 180.0);
        }
        if (boss->timerA % 2 == 0) {
            bolt = fn_1_181FC(mecha, &pos, boss->rotY);
            if (lbl_1_bss_7834 == 0 && bolt) {
                lbl_1_bss_7830 = bolt;
                lbl_1_bss_7834 = 1;
            }
        }
        if (++boss->timerA >= 0xB4) {
            boss->timerA = 0;
            boss->mode++;
        }
        break;
    case 3:
        boss->motGoal = 1;
        boss->motLoop = 1;
        boss->timerA = 0;
        boss->mode = 0;
        done = 1;
        break;
    }
    if (lbl_1_bss_7830) {
        if (boss->mode > 1) {
            t = (float)boss->timerA * 0.03125f;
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
            scale = 8.0f + 16.0f * cl;
            Hu3DModelScaleSet(boss->orbMdl, scale, scale, scale);
            Hu3DModelPosSet(boss->orbMdl, lbl_1_bss_7830->pos.x, lbl_1_bss_7830->pos.y, lbl_1_bss_7830->pos.z);
        }
        if (boss->timerA >= 0x20) {
            Hu3DModelScaleSet(boss->orbMdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(boss->orbMdl, 1);
            lbl_1_bss_7830 = NULL;
        }
    }
    return done;
}

static s32 fn_1_12A38(M562BossObj *boss)
{
    M562Work *w = boss->work;
    M562Camera *cam = &w->camera[0];
    M562PlayerObj *player = M562_PLAYER(w);
    M562BossBombMgr *mgr = &boss->bombs;
    Vec v1;
    Vec v0 = { 0.0f, 50.0f, 100.0f };
    s32 done;
    Vec *pv0 = &v0;

    v1 = *pv0;
    done = 0;
    switch (boss->mode) {
    case 0:
        boss->rotGoal = 0.0f;
        boss->motGoal = 1;
        boss->motLoop = 1;
        boss->timerA = 0;
        boss->mode++;
    case 1:
        if (boss->fireStep == 1) {
            boss->motGoal = 8;
            boss->motLoop = 0;
            boss->fireStart = 1;
            boss->timerA = 0;
            boss->mode++;
        }
        break;
    case 2:
        if (boss->fireStep >= 3) {
            boss->timerA = 0;
            boss->mode++;
        }
        break;
    case 3:
        if (++boss->timerA >= 0x78) {
            boss->timerA = 0;
            boss->mode = 0;
            done = 1;
        }
        break;
    }
    return done;
}

Vec lbl_1_data_94C = { 0.0f, 0.0f, 0.0f };

static void fn_1_12BA8(M562BossObj *boss)
{
    M562Work *w = boss->work;
    s32 i;
    M562BossBomb *bomb;
    M562BossBombMgr *mgr = &boss->bombs;
    M562PlayerObj *player = M562_PLAYER(w);
    M562Camera *cam = &w->camera[0];
    Vec pos;
    Vec dir;
    Vec off;
    Vec v0 = { 0.0f, 50.0f, 100.0f };
    Vec *pv0 = &v0;
    float t;
    float scale;
    float u;
    float rad;
    float clA, clA2, clB, clB2, clC, clC2, clD, clD2;
    float mag;
    Mtx *hook;

    off = *pv0;
    switch (boss->fireStep) {
    case 0:
        boss->fireScale = 0.0f;
        Hu3DModelScaleSet(boss->fireMdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(boss->fireMdl, 1);
        Hu3DModelScaleSet(boss->fireShadowMdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(boss->fireShadowMdl, 1);
        Hu3DMotionSpeedSet(boss->fireMdl, 0.5f);
        boss->fireTimer = 0;
        boss->fireStep = 1;
        return;
    case 1:
        if (boss->fireStart != 0) {
            Hu3DModelAttrReset(boss->fireMdl, 1);
            Hu3DModelAttrReset(boss->fireShadowMdl, 1);
            boss->fireTimer = 0;
            boss->fireStep = 2;
            boss->fireStart = 0;
            return;
        }
        break;
    case 2:
    {
        t = (float)(boss->fireTimer - 0x28) / 60.0f;
        if (t > 1.0f) {
            clA = 1.0f;
        } else {
            if (t < 0.0f) {
                clA2 = 0.0f;
            } else {
                clA2 = t;
            }
            clA = clA2;
        }
        t = clA;
        scale = 2.0f * t;
        boss->fireScale = scale;
        Hu3DModelScaleSet(boss->fireMdl, scale, scale, scale);
        scale = scale * 1.5f;
        Hu3DModelScaleSet(boss->fireShadowMdl, scale, scale, scale);
        hook = fn_1_10160(boss);
        Hu3DMtxTransGet(*hook, &pos);
        PSVECAdd(&pos, &off, &pos);
        Hu3DModelPosSet(boss->fireMdl, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(boss->fireShadowMdl, pos.x, 0.0f, pos.z);
        boss->fireTimer++;
        if (boss->fireTimer == 0x28) {
            Hu3DModelScaleSet(boss->fireMdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(boss->fireMdl, 1);
            Hu3DMotionSpeedSet(boss->fireMdl, 0.5f);
            if (boss->sndId < 0) {
                boss->sndId = fn_1_814(0x8AF);
                return;
            }
        } else if (boss->fireTimer >= 0x64) {
            lbl_1_data_94C = pos;
            boss->fireTimer = 0;
            boss->fireStep = 3;
            if (boss->sndId >= 0) {
                fn_1_83C(boss->sndId);
                boss->sndId = -1;
            }
            fn_1_814(0x8AA);
            return;
        }
        break;
    }
    case 3:
    {
        t = (float)boss->fireTimer / 40.0f;
        if (t < 0.4f) {
            u = t / 0.4f;
            u = (float)sin(3.141592653589793 * (90.0f * u) / 180.0);
            pos.y = lbl_1_data_94C.y + 250.0f * u;
        } else {
            u = (t - 0.4f) / 0.6f;
            u = (float)sin(3.141592653589793 * (90.0f + 90.0f * u) / 180.0);
            pos.y = lbl_1_data_8D8.y + u * (250.0f + (lbl_1_data_94C.y - lbl_1_data_8D8.y));
        }
        pos.x = lbl_1_data_94C.x + t * (lbl_1_data_8D8.x - lbl_1_data_94C.x);
        pos.z = lbl_1_data_94C.z + t * (lbl_1_data_8D8.z - lbl_1_data_94C.z);
        Hu3DModelPosSet(boss->fireMdl, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(boss->fireShadowMdl, pos.x, 0.0f, pos.z);
        fn_1_2CE8C((M562ColList *)((char *)w + 0x288C), 6, 0, &pos, 120.0f, 0);
        boss->fireTimer++;
        if (boss->fireTimer >= 0x28) {
            fn_1_934(0x8B0, &pos);
            if (boss->sndId >= 0) {
                fn_1_83C(boss->sndId);
                boss->sndId = -1;
            }
            boss->sndId = fn_1_934(0x8B1, &pos);
            if (M562_MODE(w) > 4) {
                boss->fireTimer = 0;
                boss->fireStep = 5;
                return;
            }
            Hu3DModelScaleSet(boss->impactMdl, 1.0f, 1.0f, 1.0f);
            Hu3DModelPosSet(boss->impactMdl, lbl_1_data_8D8.x, 55.0f + lbl_1_data_8D8.y, lbl_1_data_8D8.z);
            Hu3DMotionSpeedSet(boss->impactMdl, 4.1666665f);
            Hu3DMotionTimeSet(boss->impactMdl, 0.0f);
            Hu3DModelAttrReset(boss->impactMdl, 1);
            fn_1_21B68(cam, 1, 0x32, 40.0f, 0.9f, 90.0f);
            omVibrate(player->padNo, 0xA, 0xC, 0);
            boss->fireTimer = 0;
            boss->fireStep = 4;
            return;
        }
        break;
    }
    case 4:
    {
        if (boss->fireTimer > 0xA) {
            if (boss->fireTimer % 4 == 0) {
                fn_1_21B68(cam, 1, 0x32, 10.0f, 0.7f, 90.0f);
            }
        }
        if (boss->fireTimer % 8 == 0) {
            omVibrate(player->padNo, 5, 0xC, 0);
        }
        if (boss->fireTimer < 0xA) {
            t = (float)boss->fireTimer / 10.0f;
            if (t > 1.0f) {
                clB = 1.0f;
            } else {
                if (t < 0.0f) {
                    clB2 = 0.0f;
                } else {
                    clB2 = t;
                }
                clB = clB2;
            }
            t = 1.0f - clB;
            t = 0.3f + 0.7f * t;
            scale = t;
            Hu3DModelScaleSet(boss->fireMdl, scale, scale, scale);
            scale = scale * 1.5f;
            Hu3DModelScaleSet(boss->fireShadowMdl, scale, scale, scale);
        } else if (boss->fireTimer == 0xA) {
            Hu3DModelScaleSet(boss->fireMdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(boss->fireMdl, 1);
            Hu3DModelScaleSet(boss->fireShadowMdl, 0.0f, 0.0f, 0.0f);
            // ORIGINAL BUG: hides fireMdl again instead of fireShadowMdl
            Hu3DModelAttrSet(boss->fireMdl, 1);
            boss->fireScale = 0.0f;
        }
        t = (float)boss->fireTimer / 60.0f;
        if (t > 1.0f) {
            clC = 1.0f;
        } else {
            if (t < 0.0f) {
                clC2 = 0.0f;
            } else {
                clC2 = t;
            }
            clC = clC2;
        }
        t = clC;
        rad = 1400.0f * t;
        mgr->ringOn = 1;
        mgr->ringPos = lbl_1_data_8D8;
        mgr->ringRadius = rad;
        if (boss->sndId >= 0) {
            PSVECSubtract(&cam->pos, &lbl_1_data_94C, &dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, rad);
            PSVECAdd(&dir, &lbl_1_data_94C, &dir);
            fn_1_964(boss->sndId, &dir);
        }
        if (M562_MODE(w) == 4 && fn_1_13C1C(player, &lbl_1_data_8D8, rad) != 0
            && (player->state == 1 || player->state == 2) && player->blink == 0 && M562_MODE(w) == 4) {
            player->timerA = 0;
            player->mode = 0;
            player->sub = 0;
            player->state = 5;
        }
        boss->lightAmt = sin(3.141592653589793 * (180.0f * t) / 180.0);
        boss->fireTimer++;
        if (boss->fireTimer >= 0x3C) {
            boss->lightAmt = 0.0f;
            if (boss->sndId >= 0) {
                fn_1_83C(boss->sndId);
                boss->sndId = -1;
            }
            for (i = 0; i < 5; i++) {
                bomb = &mgr->bomb[i];
                PSVECSubtract(&bomb->pos, &lbl_1_data_8D8, &dir);
                dir.y = 0.0f;
                mag = PSVECMag(&dir);
                if (bomb->unk20 != 0 && bomb->active != 0 && bomb != player->holdBomb) {
                    bomb->state = 0xA;
                    bomb->unk20 = 0;
                }
            }
            boss->fireTimer = 0;
            boss->fireStep = 6;
            return;
        }
        break;
    }
    case 5:
    {
        t = (float)boss->fireTimer / 10.0f;
        if (t > 1.0f) {
            clD = 1.0f;
        } else {
            if (t < 0.0f) {
                clD2 = 0.0f;
            } else {
                clD2 = t;
            }
            clD = clD2;
        }
        t = 1.0f - clD;
        scale = boss->fireScale * t;
        Hu3DModelScaleSet(boss->fireMdl, scale, scale, scale);
        scale = scale * 1.5f;
        Hu3DModelScaleSet(boss->fireShadowMdl, scale, scale, scale);
        if (++boss->fireTimer >= 0xA) {
            boss->fireTimer = 0;
            boss->fireStep = 6;
            return;
        }
        break;
    }
    case 6:
        Hu3DModelScaleSet(boss->impactMdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(boss->impactMdl, 1);
        Hu3DModelScaleSet(boss->fireMdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(boss->fireMdl, 1);
        boss->fireScale = 0.0f;
        boss->fireTimer = 0;
        boss->fireStep = 1;
        break;
    }
}

Vec lbl_1_data_974 = { 0.0f, 1200.0f, 0.0f };
Vec lbl_1_data_980 = { 0.0f, -1.0f, 0.01f };
GXColor lbl_1_data_98C = { 0, 0, 0, 0 };
GXColor lbl_1_data_990 = { 0x80, 0xB0, 0xFF, 0xFF };

static void fn_1_13A24(M562BossObj *boss)
{
    GXColor color;
    float amt;

    if (boss->lightAmt > 0.0f) {
        color = lbl_1_data_990;
        if (boss->light < 0) {
            boss->light = Hu3DGLightCreateV(&lbl_1_data_974, &lbl_1_data_980, &lbl_1_data_98C);
            Hu3DGLightStaticSet(boss->light, 1);
            Hu3DGLightSpotSet(boss->light, GX_SP_COS, 30.0f);
            Hu3DGLightInfinitytSet(boss->light);
        }
        if (boss->light >= 0) {
            amt = boss->lightAmt;
            color.r = lbl_1_data_990.r * amt;
            color.g = lbl_1_data_990.g * amt;
            color.b = lbl_1_data_990.b * amt;
            color.a = 0xFF;
            Hu3DGLightColorSet(boss->light, color.r, color.g, color.b, color.a);
        }
    } else if (boss->light >= 0) {
        Hu3DGLightColorSet(boss->light, 0, 0, 0, 0);
        Hu3DGLightKill(boss->light);
        boss->light = -1;
    }
}

static s32 fn_1_13C1C(M562PlayerObj *player, Vec *center, float radius)
{
    s32 hit = 0;
    Vec diff;
    float mag;

    PSVECSubtract(&player->pos, center, &diff);
    diff.y = 0.0f;
    mag = PSVECMag(&diff);
    if (mag >= radius - 70.0f) {
        if (mag <= 70.0f + radius && player->pos.y < 40.0f) {
            hit = 1;
        }
    }
    return hit;
}

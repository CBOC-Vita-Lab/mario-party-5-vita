#define HU_ORIG_CharFXPlay
#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/col.h"
#include "REL/m562dll/effect.h"
#include "REL/m562dll/fire.h"
#include "REL/m562dll/koopa.h"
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


// Koopa (the large Bowser walking on the arena): move, motion shifting, tile collisions
static void fn_1_B7F0(M562KoopaObj *koopa);
static void fn_1_BAE8(M562KoopaObj *koopa);
static void fn_1_BDA4(M562KoopaObj *koopa);
static void fn_1_CE10(M562KoopaObj *koopa);
static void fn_1_CE24(M562KoopaObj *koopa);
static s32 fn_1_D404(M562KoopaObj *koopa);
static s32 fn_1_DCC4(M562KoopaObj *koopa);
static s32 fn_1_E558(M562KoopaObj *koopa);
static void fn_1_ED90(M562KoopaObj *koopa, Vec *src, Vec *dst);
static void fn_1_EEC4(M562KoopaCol *a, M562KoopaCol *b);
static void fn_1_F014(M562PlayerObj *player, M562KoopaObj *koopa);

// TODO(shared header): other units of this module
extern M562MechaBolt *fn_1_181FC(M562Mecha *mecha, Vec *pos, float angle);

#define M562_ANG(x, z) (180.0 * (atan2((x), (z)) / 3.141592653589793))
#define M562_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))
// TODO(shared header): M562Work.mode is read as u16 (lhz/cmplwi) in this unit
#define M562_MODE(w) (*(u16 *)&(w)->mode)
#define M562_ANGW(x, z) \
    (M562_ANG(x, z) > 180.0 ? M562_ANG(x, z) - 360.0 \
                            : (M562_ANG(x, z) <= -180.0 ? 360.0 + M562_ANG(x, z) : M562_ANG(x, z)))
#define M562_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))

s32 lbl_1_data_7F8[14] = {
    0x75002D, 0x75002E, 0x75002F, 0x750030, 0x750031, 0x750032, 0x750033,
    0x750034, 0x750035, 0x750036, 0x750037, 0x750038, 0x750039, 0x75003A,
};
Vec lbl_1_data_830 = { 0.0f, 2000.0f, -1100.0f };
Vec lbl_1_data_83C = { 0.0f, 0.0f, -125.0f };

s16 lbl_1_bss_7820;
s16 lbl_1_bss_7822;
s32 lbl_1_bss_7824; // unreferenced in the code, present in the original .bss

void fn_1_B2E0(M562KoopaObj *koopa, M562Work *work)
{
    M562Work *w = work;
    s16 mdl;
    s32 i;

    memset(koopa, 0, 0xB8);
    koopa->work = work;
    koopa->prevTime = 0.0f;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x750017, 0x10000000, HEAP_MODEL));
    koopa->mdl = mdl;
    Hu3DModelScaleSet(mdl, 1.5f, 1.5f, 1.5f);
    Hu3DModelCameraSet(mdl, (u16)(w->camera[0].camNo | w->camera[1].camNo));
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelShadowSet(mdl);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    koopa->pos = lbl_1_data_830;
    Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 14; i++) {
        koopa->mot[i] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_7F8[i], 0x10000000, HEAP_MODEL));
    }
    Hu3DMotionSet(mdl, koopa->mot[0]);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DMotionShiftSet(mdl, koopa->mot[0], 0.0f, 4.0f, 0x40000001);
    koopa->motNo = koopa->motGoal = 0;
    koopa->motLoop = 1;
    fn_1_2CD6C((M562ColList *)((char *)w + 0x287C), 0x24);
    fn_1_2CE3C((M562ColList *)((char *)w + 0x287C), (M562ColCallback)fn_1_EEC4);
}

void fn_1_B4F8(M562KoopaObj *koopa)
{
    s32 i;
    M562Work *w = koopa->work;

    fn_1_2CDE8((M562ColList *)((char *)w + 0x287C));
    for (i = 0; i < 14; i++) {
        Hu3DMotionKill(koopa->mot[i]);
    }
    Hu3DModelKill(koopa->mdl);
    memset(koopa, 0, 0xB8);
}

void fn_1_B578(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562Mecha *mecha = (M562Mecha *)((char *)w + 0x1B90);
    float shift;
    s16 mdl;
    u32 attr;

    if (koopa->enable != 0 && koopa->shown == 0) {
        Hu3DModelAttrReset(koopa->mdl, 1);
        koopa->shown = 1;
    } else if (koopa->enable == 0 && koopa->shown != 0) {
        Hu3DModelAttrSet(koopa->mdl, 1);
        koopa->shown = 0;
    }
    if (koopa->shown != 0) {
        switch (koopa->state) {
        case 0:
            break;
        case 1:
            fn_1_B7F0(koopa);
            break;
        case 2:
            fn_1_BAE8(koopa);
            break;
        case 3:
            fn_1_BDA4(koopa);
            break;
        }
        mdl = koopa->mdl;
        if (koopa->motNo != koopa->motGoal && Hu3DMotionShiftIDGet(mdl) < 0 && koopa->shiftTimer <= 0) {
            shift = (koopa->motNo == 10) ? 30.0f : ((koopa->motGoal == 9) ? 8.0f : ((koopa->motNo == 9) ? 15.0f : 4.0f));
            koopa->motNo = koopa->motGoal;
            Hu3DModelAttrReset(mdl, 0x40000001);
            if (koopa->motLoop != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, koopa->mot[koopa->motNo], 0.0f, shift, attr);
            koopa->shiftTimer = koopa->shiftWait;
            koopa->shiftWait = 0;
            koopa->prevTime = Hu3DMotionTimeGet(koopa->mdl);
        }
        if (koopa->shiftTimer != 0) {
            koopa->shiftTimer--;
        }
    }
}

static void fn_1_B7F0(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562PlayerObj *player = M562_PLAYER(w);
    M562FireMain *fire = (M562FireMain *)((char *)w + 0x88C);
    float time;
    s16 mdl;

    if (koopa->unk1C == 0) {
        mdl = koopa->mdl;
        koopa->pos = lbl_1_data_830;
        Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    }
    switch (koopa->mode) {
    case 10:
        break;
    case 0:
        mdl = koopa->mdl;
        Hu3DModelCameraSet(mdl, (u16)(w->camera[0].camNo | w->camera[1].camNo));
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelShadowReset(mdl);
        Hu3DMotionSpeedSet(mdl, 1.0f);
        koopa->pos = lbl_1_data_830;
        Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        koopa->mode = 1;
        koopa->timerA = 0;
    case 1:
        koopa->motGoal = 0;
        koopa->motLoop = 1;
        if (player->state == 4) {
            koopa->motGoal = 2;
            koopa->motLoop = 0;
            koopa->mode = 2;
            koopa->timerA = 0xA0;
        } else if (fire->aliveCnt < lbl_1_bss_7822) {
            koopa->motGoal = 9;
            koopa->motLoop = 0;
            koopa->mode = 2;
            koopa->timerA = 0x14;
        } else if (M562_MODE(w) > 4 && w->unk22 == 0) {
            fn_1_814(0x8C5);
            koopa->motGoal = 0xA;
            koopa->motLoop = 0;
            koopa->mode = 3;
            koopa->timerA = 0;
        }
        break;
    case 2:
        if (koopa->motNo == 2 && koopa->timerA == 0x6E) {
            fn_1_814(0x8B3);
        }
        if (--koopa->timerA <= 0) {
            koopa->mode = 1;
            koopa->timerA = 0;
        }
        break;
    case 3:
        time = Hu3DMotionMaxTimeGet(koopa->mdl);
        if (Hu3DMotionTimeGet(koopa->mdl) >= time) {
            Hu3DMotionTimeSet(koopa->mdl, 40.0f);
        }
        break;
    }
    lbl_1_bss_7822 = fire->aliveCnt;
}

static void fn_1_BAE8(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562PlayerObj *player = M562_PLAYER(w);
    M562FireMain *fire = (M562FireMain *)((char *)w + 0x88C);
    float time;
    s16 mdl;

    if (koopa->unk1C == 0) {
        mdl = koopa->mdl;
        koopa->pos = lbl_1_data_830;
        Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    }
    switch (koopa->mode) {
    case 10:
        break;
    case 0:
        mdl = koopa->mdl;
        Hu3DModelCameraSet(mdl, (u16)(w->camera[0].camNo | w->camera[1].camNo));
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelShadowReset(mdl);
        Hu3DMotionSpeedSet(mdl, 1.0f);
        koopa->pos = lbl_1_data_830;
        Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        koopa->mode = 1;
        koopa->timerA = 0;
    case 1:
        koopa->motGoal = 0;
        koopa->motLoop = 1;
        if (player->state == 4) {
            koopa->motGoal = 2;
            koopa->motLoop = 0;
            koopa->mode = 2;
            koopa->timerA = 0xA0;
        } else if (M562_MODE(w) > 4 && w->unk22 == 0) {
            fn_1_814(0x8C5);
            koopa->motGoal = 0xA;
            koopa->motLoop = 0;
            koopa->mode = 3;
            koopa->timerA = 0;
        }
        break;
    case 2:
        if (koopa->motNo == 2 && koopa->timerA == 0x6E) {
            fn_1_814(0x8B3);
        }
        if (--koopa->timerA <= 0) {
            koopa->mode = 1;
            koopa->timerA = 0;
        }
        break;
    case 3:
        time = Hu3DMotionMaxTimeGet(koopa->mdl);
        if (Hu3DMotionTimeGet(koopa->mdl) >= time) {
            Hu3DMotionTimeSet(koopa->mdl, 40.0f);
        }
        break;
    }
}

static void fn_1_BDA4(M562KoopaObj *koopa)
{
    float clA;
    float clB;
    M562Work *w = koopa->work;
    M562Camera *cam = &w->camera[0];
    s16 mdl;
    Vec pp;
    s32 r;
    float t;
    float tc;
    float minX;
    float stepX;
    M562PlayerObj *player = M562_PLAYER(w);
    float ts;
    float maxX;
    float minZ;
    float maxZ;
    float time;
    float stepZ;

    if (koopa->unk1C == 0) {
        if (koopa->mode >= 2 && koopa->mode < 7) {
            koopa->mode = 2;
            koopa->timer10 = 1;
        }
    } else if (koopa->mode == 1) {
        koopa->timerC = 0xB4;
        koopa->mode = 3;
    }
    switch (koopa->mode) {
    case 0:
        mdl = koopa->mdl;
        Hu3DModelCameraSet(mdl, (u16)w->camera[0].camNo);
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelShadowSet(mdl);
        Hu3DMotionSet(mdl, koopa->mot[0]);
        Hu3DMotionSpeedSet(mdl, 1.0f);
        koopa->pos = lbl_1_data_83C;
        Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        koopa->motGoal = koopa->motNo = 0;
        koopa->motLoop = 1;
        if (w->dif == 0) {
            koopa->speed = 6.0f;
        } else if (w->dif == 1) {
            koopa->speed = 5.5f;
        } else if (w->dif == 2) {
            koopa->speed = 5.0f;
        } else {
            koopa->speed = 4.5f;
        }
        koopa->speedBase = koopa->speed;
        koopa->timerC = 0xB4;
        koopa->mode = 3;
        break;
    case 2:
        fn_1_CE10(koopa);
        if (koopa->tile && koopa->tile->state > 2) {
            koopa->velY = 0.0f;
            koopa->timerC = 0;
            koopa->mode = 7;
        }
        if (--koopa->timer10 <= 0) {
            koopa->mode = 3;
        }
        break;
    case 3:
        fn_1_CE24(koopa);
        if (--koopa->timerC <= 0) {
            r = frand() % 10000;
            if (r < 0x7D0) {
                koopa->timerC = 0;
                koopa->mode = 4;
                koopa->sub = 0;
                koopa->timerE = 0;
            } else if (r < 0xFA0) {
                koopa->timerC = 0;
                koopa->mode = 5;
                koopa->sub = 0;
                koopa->timerE = 0;
            } else {
                koopa->timerC = 0;
                koopa->mode = 6;
                koopa->sub = 0;
                koopa->timerE = 0;
            }
        }
        break;
    case 4:
        if (fn_1_D404(koopa) != 0) {
            koopa->timerC = 0xB4;
            koopa->timer10 = 0x3C;
            koopa->mode = 2;
        }
        break;
    case 5:
        if (fn_1_DCC4(koopa) != 0) {
            koopa->timerC = 0xB4;
            koopa->timer10 = 0x3C;
            koopa->mode = 2;
        }
        break;
    case 6:
        if (fn_1_E558(koopa) != 0) {
            koopa->timerC = 0xB4;
            koopa->timer10 = 0x3C;
            koopa->mode = 2;
            if (koopa->tile && koopa->tile->state > 2) {
                koopa->velY = 0.0f;
                koopa->timerC = 0;
                koopa->mode = 7;
            }
        }
        break;
    case 7:
        koopa->motGoal = 3;
        koopa->motLoop = 0;
        if (koopa->timerC == 0x14) {
            fn_1_814(0x2CB);
        }
        if (koopa->timerC >= 0x14) {
            koopa->velY -= 1.5f;
            if (koopa->timerC >= 0x19) {
                t = (float)(koopa->timerC - 0x19) / 20.0f;
                if (t > 1.0f) {
                    clA = 1.0f;
                } else {
                    if (t < 0.0f) {
                        clB = 0.0f;
                    } else {
                        clB = t;
                    }
                    clA = clB;
                }
                t = 1.0f - clA;
                t = 0.6f + 0.4f * t;
                Hu3DModelScaleSet(koopa->mdl, 1.5f * t, 1.5f * t, 1.5f * t);
            }
        }
        koopa->pos.y += koopa->velY;
        Hu3DModelPosSet(koopa->mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
        koopa->timerC++;
        if (koopa->pos.y < -150.0f) {
            Hu3DModelShadowReset(koopa->mdl);
        }
        if (koopa->pos.y < -5000.0f) {
            Hu3DModelAttrSet(koopa->mdl, 1);
            koopa->timerC = 0;
            koopa->mode = 8;
        }
        break;
    case 8:
        break;
    }
    if (koopa->tile) {
        if (koopa->tile->state > 2 && koopa->mode != 7 && koopa->mode != 0 && koopa->mode != 8 && koopa->mode != 1) {
            koopa->velY = 0.0f;
            koopa->timerC = 0;
            koopa->mode = 7;
        }
        if (koopa->tile->state > 2) {
            pp = player->pos;
            minX = koopa->tile->pos.x - 175.0f;
            maxX = 175.0f + koopa->tile->pos.x;
            minZ = koopa->tile->pos.z - 175.0f;
            maxZ = 175.0f + koopa->tile->pos.z;
            if (pp.x > minX && pp.x < maxX && pp.z > minZ && pp.z < maxZ) {
                if (M562_ABS(minX - pp.x) < M562_ABS(maxX - pp.x)) {
                    stepX = 0.4f * (minX - pp.x);
                } else {
                    stepX = 0.4f * (maxX - pp.x);
                }
                if (M562_ABS(minZ - pp.z) < M562_ABS(maxZ - pp.z)) {
                    stepZ = 0.4f * (minZ - pp.z);
                } else {
                    stepZ = 0.4f * (maxZ - pp.z);
                }
                if (M562_ABS(stepX) < M562_ABS(stepZ)) {
                    pp.x += stepX;
                } else {
                    pp.z += stepZ;
                }
            }
            player->pos = pp;
        }
    }
    mdl = koopa->mdl;
    koopa->pos.x = (koopa->pos.x > 525.0f) ? 525.0f : ((koopa->pos.x < -525.0f) ? -525.0f : koopa->pos.x);
    koopa->pos.z = (koopa->pos.z > 400.0f) ? 400.0f : ((koopa->pos.z < -400.0f) ? -400.0f : koopa->pos.z);
    Hu3DModelPosSet(mdl, koopa->pos.x, koopa->pos.y, koopa->pos.z);
    Hu3DModelRotSet(mdl, koopa->rot.x, koopa->rot.y, koopa->rot.z);
    time = Hu3DMotionTimeGet(koopa->mdl);
    if (koopa->motNo == 12 || koopa->motNo == 13) {
        Vec a = { -80.0f, 0.0f, 50.0f };
        Vec b = { 80.0f, 0.0f, 50.0f };
        Vec ra;
        Vec rb;
        Mtx m;

        if (koopa->prevTime < 10.0f && time >= 10.0f) {
            if (lbl_1_bss_7820 == 0) {
                fn_1_814(0x2C7);
                lbl_1_bss_7820 = 0xF;
            }
            fn_1_21B68(cam, 1, 0x32, 10.0f, 0.75f, 90.0f);
            PSMTXRotRad(m, 'Y', 0.017453292f * koopa->rotY);
            PSMTXMultVec(m, &a, &ra);
            PSVECAdd(&ra, &koopa->pos, &ra);
            fn_1_2DC08(cam->camNo, &ra, 1);
        } else if (koopa->prevTime < 60.0f && time >= 60.0f) {
            if (lbl_1_bss_7820 == 0) {
                fn_1_814(0x2C7);
                lbl_1_bss_7820 = 0xF;
            }
            fn_1_21B68(cam, 1, 0x32, 10.0f, 0.75f, 90.0f);
            PSMTXRotRad(m, 'Y', 0.017453292f * koopa->rotY);
            PSMTXMultVec(m, &b, &rb);
            PSVECAdd(&rb, &koopa->pos, &rb);
            fn_1_2DC08(cam->camNo, &rb, 1);
        }
    } else if (koopa->motNo == 8) {
        Vec a = { -80.0f, 0.0f, 30.0f };
        Vec b = { 80.0f, 0.0f, 30.0f };
        Vec ra;
        Vec rb;
        Mtx m;

        if (koopa->prevTime < 1.0f && time >= 1.0f) {
            if (lbl_1_bss_7820 == 0) {
                fn_1_814(0x2C8);
                lbl_1_bss_7820 = 0xA;
            }
            fn_1_21B68(cam, 1, 0x32, 10.0f, 0.75f, 90.0f);
            PSMTXRotRad(m, 'Y', 0.017453292f * koopa->rotY);
            PSMTXMultVec(m, &a, &ra);
            PSVECAdd(&ra, &koopa->pos, &ra);
            fn_1_2DC08(cam->camNo, &ra, 1);
        } else if (koopa->prevTime < 16.0f && time >= 16.0f) {
            if (lbl_1_bss_7820 == 0) {
                fn_1_814(0x2C8);
                lbl_1_bss_7820 = 0xA;
            }
            fn_1_21B68(cam, 1, 0x32, 10.0f, 0.75f, 90.0f);
            PSMTXRotRad(m, 'Y', 0.017453292f * koopa->rotY);
            PSMTXMultVec(m, &b, &rb);
            PSVECAdd(&rb, &koopa->pos, &rb);
            fn_1_2DC08(cam->camNo, &rb, 1);
        }
    }
    koopa->prevTime = time;
    if (lbl_1_bss_7820 != 0) {
        lbl_1_bss_7820--;
    }
    pp = koopa->pos;
    pp.y += 200.0f;
    fn_1_2CE8C((M562ColList *)((char *)w + 0x287C), 3, 0, &pp, 200.0f, (s32)koopa);
    t = 0.5f * player->height;
    pp = player->pos;
    pp.y += t;
    fn_1_2CE8C((M562ColList *)((char *)w + 0x287C), 0, 0, &pp, t, (s32)player);
    fn_1_2CE44((M562ColList *)((char *)w + 0x287C));
    if (koopa->mode != 6 && koopa->mode < 7) {
        if (koopa->pos.y > 0.0f) {
            koopa->velY -= 1.5f;
            koopa->pos.y += koopa->velY;
            return;
        }
        koopa->velY = 0.0f;
        koopa->pos.y = 0.0f;
    }
}

static void fn_1_CE10(M562KoopaObj *koopa)
{
    koopa->motGoal = 0;
    koopa->motLoop = 1;
}

static void fn_1_CE24(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562PlayerObj *player = M562_PLAYER(w);
    float spd;
    float time;
    float t;
    Vec dir;
    Vec target;

    koopa->motGoal = 0xC;
    koopa->motLoop = 1;
    t = (koopa->speed - 4.5f) / 4.0f;
    t = M562_CLAMP01(t);
    Hu3DMotionSpeedSet(koopa->mdl, 1.0 + t);
    {
        s32 hold = 0;
        if (hold == 0) {
        fn_1_ED90(koopa, &player->pos, &target);
        PSVECSubtract(&target, &koopa->pos, &dir);
        dir.y = 0.0f;
        if (dir.x || dir.z) {
            PSVECNormalize(&dir, &dir);
        }
        koopa->rotGoal = M562_ANGW(dir.x, dir.z);
        }
    }
    koopa->rotY = fn_1_36EC(koopa->rotGoal, koopa->rotY, 0.98f);
    spd = koopa->speed;
    time = Hu3DMotionTimeGet(koopa->mdl);
    if (M562_ABS(time - 15.0f) < 10.0f) {
        t = M562_ABS(time - 15.0f) / 10.0f;
        t = 0.3f + 0.7f * t;
        spd *= t;
    } else if (M562_ABS(time - 65.0f) < 10.0f) {
        t = M562_ABS(time - 65.0f) / 10.0f;
        t = 0.3f + 0.7f * t;
        spd *= t;
    }
    dir.x = spd * sin(3.141592653589793 * koopa->rotY / 180.0);
    dir.z = spd * cos(3.141592653589793 * koopa->rotY / 180.0);
    koopa->pos.x += dir.x;
    koopa->pos.z += dir.z;
    koopa->rot.y = koopa->rotY;
}

char lbl_1_data_86C[20] = "g000m0-ns_hed";

static s32 fn_1_D404(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562Mecha *mecha = (M562Mecha *)((char *)w + 0x1B90);
    M562PlayerObj *player = M562_PLAYER(w);
    s32 done;
    float t;
    float spd;
    float time;
    Mtx mtx;
    Vec dir;
    Vec pos;

    t = (koopa->speed - 4.5f) / 4.0f;
    t = M562_CLAMP01(t);
    Hu3DMotionSpeedSet(koopa->mdl, 1.0 + t);
    done = 0;
    switch (koopa->sub) {
    case 0:
        koopa->motGoal = 6;
        koopa->motLoop = 0;
        koopa->sub++;
        break;
    case 1:
        if (koopa->motNo == 6) {
            time = Hu3DMotionMaxTimeGet(koopa->mdl);
            if (Hu3DMotionTimeGet(koopa->mdl) >= time) {
                koopa->motGoal = 0xD;
                koopa->motLoop = 1;
                koopa->timerE = 0xB4;
                koopa->sub++;
            }
        }
        break;
    case 2:
        if (koopa->timerE % 3 == 0) {
            float ang;

            Hu3DModelObjMtxGet(koopa->mdl, lbl_1_data_86C, mtx);
            Hu3DMtxTransGet(mtx, &pos);
            dir.x = mtx[0][0];
            dir.y = 0.0f;
            dir.z = mtx[2][0];
            ang = koopa->rotY;
            if (dir.x || dir.z) {
                PSVECNormalize(&dir, &dir);
                ang = M562_ANGW(dir.x, dir.z);
            }
            fn_1_181FC(mecha, &pos, ang);
        }
        if (--koopa->timerE <= 0) {
            done = 1;
        }
        break;
    }
    {
        s32 hold = 0;
        if (hold == 0) {
            fn_1_ED90(koopa, &player->pos, &pos);
            PSVECSubtract(&pos, &koopa->pos, &dir);
            dir.y = 0.0f;
            if (dir.x || dir.z) {
                PSVECNormalize(&dir, &dir);
            }
            koopa->rotGoal = M562_ANGW(dir.x, dir.z);
        }
    }
    if (koopa->sub > 1) {
        spd = koopa->speed;
        time = Hu3DMotionTimeGet(koopa->mdl);
        if (M562_ABS(time - 15.0f) < 10.0f) {
            t = M562_ABS(time - 15.0f) / 10.0f;
            t = 0.3f + 0.7f * t;
            spd *= t;
        } else if (M562_ABS(time - 65.0f) < 10.0f) {
            t = M562_ABS(time - 65.0f) / 10.0f;
            t = 0.3f + 0.7f * t;
            spd *= t;
        }
        dir.x = spd * sin(3.141592653589793 * koopa->rotY / 180.0);
        dir.z = spd * cos(3.141592653589793 * koopa->rotY / 180.0);
        koopa->pos.x += dir.x;
        koopa->pos.z += dir.z;
    }
    koopa->rotY = fn_1_36EC(koopa->rotGoal, koopa->rotY, 0.98f);
    koopa->rot.y = koopa->rotY;
    return done;
}

static s32 fn_1_DCC4(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562Camera *cam = &w->camera[0];
    M562PlayerObj *player = M562_PLAYER(w);
    s32 done;
    s32 hit;
    float dot;
    Vec diff;
    Vec dir;
    Vec cur;

    Hu3DMotionSpeedSet(koopa->mdl, 1.0f);
    done = 0;
    switch (koopa->sub) {
    case 0:
        fn_1_ED90(koopa, &player->pos, &koopa->target);
        PSVECSubtract(&koopa->target, &koopa->pos, &diff);
        dir = diff;
        dir.y = 0.0f;
        if (dir.x || dir.z) {
            PSVECNormalize(&dir, &dir);
        } else {
            done = 1;
            break;
        }
        cur.x = sin(3.141592653589793 * koopa->rotY / 180.0);
        cur.y = 0.0f;
        cur.z = cos(3.141592653589793 * koopa->rotY / 180.0);
        dot = PSVECDotProduct(&dir, &cur);
        if (dot > cos(0.05235987755982988)) {
            koopa->sub = 2;
        } else {
            koopa->sub = 1;
        }
        koopa->timerE = 0;
        break;
    case 1:
        PSVECSubtract(&koopa->target, &koopa->pos, &diff);
        dir = diff;
        dir.y = 0.0f;
        if (dir.x || dir.z) {
            PSVECNormalize(&dir, &dir);
        } else {
            done = 1;
            break;
        }
        cur.x = sin(3.141592653589793 * koopa->rotY / 180.0);
        cur.y = 0.0f;
        cur.z = cos(3.141592653589793 * koopa->rotY / 180.0);
        dot = PSVECDotProduct(&dir, &cur);
        if (dot > cos(0.05235987755982988)) {
            koopa->timerE = 0;
            koopa->sub = 2;
        } else {
            koopa->rotGoal = M562_ANGW(dir.x, dir.z);
            koopa->motGoal = 0xC;
            koopa->motLoop = 1;
        }
        break;
    case 2:
        PSVECSubtract(&koopa->target, &koopa->pos, &diff);
        diff.y = 0.0f;
        if (diff.x || diff.z) {
            PSVECNormalize(&diff, &diff);
        } else {
            diff.x = sin(3.141592653589793 * koopa->rotY / 180.0);
            diff.z = cos(3.141592653589793 * koopa->rotY / 180.0);
        }
        koopa->dir = diff;
        koopa->motGoal = 8;
        koopa->motLoop = 1;
        koopa->timerE = 0;
        koopa->sub++;
        break;
    case 3:
        koopa->timerE++;
        PSVECNormalize(&koopa->dir, &diff);
        koopa->rotGoal = M562_ANGW(diff.x, diff.z);
        diff.x = 1.6f * (10.0f * koopa->dir.x);
        diff.z = 1.6f * (10.0f * koopa->dir.z);
        koopa->pos.x += diff.x;
        koopa->pos.z += diff.z;
        koopa->motGoal = 8;
        koopa->motLoop = 1;
        break;
    }
    koopa->rotY = fn_1_36EC(koopa->rotGoal, koopa->rotY, 0.9f);
    koopa->rot.y = koopa->rotY;
    hit = 0;
    if (koopa->pos.z <= -400.0f) {
        hit = 1;
    } else if (koopa->pos.z >= 400.0f) {
        hit = 1;
    }
    if (koopa->pos.x <= -525.0f) {
        hit = 1;
    } else if (koopa->pos.x >= 525.0f) {
        hit = 1;
    }
    if (koopa->sub < 3 || koopa->timerE < 10) {
        hit = 0;
    }
    if (hit != 0) {
        fn_1_21B68(cam, 1, 0x32, 40.0f, 0.95f, 90.0f);
        omVibrate(player->padNo, 0x14, 0xC, 0);
        fn_1_814(0x8A6);
        done = 1;
    }
    return done;
}

static s32 fn_1_E558(M562KoopaObj *koopa)
{
    M562Work *w = koopa->work;
    M562Camera *cam = &w->camera[0];
    M562Stage *stage = &w->stageTiles;
    M562PlayerObj *player = M562_PLAYER(w);
    s32 done;
    M562Tile *tile;
    s16 gx;
    s16 gz;
    float dot;
    float t;
    float sn;
    Vec dir;
    Vec cur;

    Hu3DMotionSpeedSet(koopa->mdl, 1.0f);
    done = 0;
    switch (koopa->sub) {
    case 0:
        gx = (s16)((0.99f * (125.0f + (player->pos.x - -500.0f))) / 250.0f);
        gz = (s16)((0.99f * (125.0f + (player->pos.z - -375.0f))) / 250.0f);
        tile = &stage->tile[gx + gz * 5];
        koopa->tilePos = tile->pos;
        koopa->tile = tile;
        PSVECSubtract(&koopa->tilePos, &koopa->pos, &dir);
        dir.y = 0.0f;
        if (dir.x || dir.z) {
            PSVECNormalize(&dir, &dir);
        } else {
            done = 1;
            break;
        }
        cur.x = sin(3.141592653589793 * koopa->rotY / 180.0);
        cur.y = 0.0f;
        cur.z = cos(3.141592653589793 * koopa->rotY / 180.0);
        dot = PSVECDotProduct(&dir, &cur);
        if (dot > cos(0.08726646259971647)) {
            koopa->sub = 2;
        } else {
            koopa->sub = 1;
        }
    case 1:
        PSVECSubtract(&koopa->tilePos, &koopa->pos, &dir);
        dir.y = 0.0f;
        if (dir.x || dir.z) {
            PSVECNormalize(&dir, &dir);
        } else {
            done = 1;
            break;
        }
        cur.x = sin(3.141592653589793 * koopa->rotY / 180.0);
        cur.y = 0.0f;
        cur.z = cos(3.141592653589793 * koopa->rotY / 180.0);
        dot = PSVECDotProduct(&dir, &cur);
        if (dot > cos(0.08726646259971647)) {
            koopa->sub = 2;
        } else {
            koopa->rotGoal = M562_ANGW(dir.x, dir.z);
            koopa->motGoal = 0xC;
            koopa->motLoop = 1;
        }
        break;
    case 2:
        koopa->startPos = koopa->pos;
        koopa->motGoal = 3;
        koopa->motLoop = 0;
        koopa->timerE = 0;
        koopa->sub++;
        break;
    case 3:
        if (koopa->timerE >= 0x14 && koopa->timerE <= 0x3C) {
            t = (float)(koopa->timerE - 0x14) / 40.0f;
            t = M562_CLAMP01(t);
            sn = sin(3.141592653589793 * (180.0f * t) / 180.0);
            koopa->pos.y = 500.0f * sn;
            koopa->pos.x = koopa->startPos.x + t * (koopa->tilePos.x - koopa->startPos.x);
            koopa->pos.z = koopa->startPos.z + t * (koopa->tilePos.z - koopa->startPos.z);
        } else if (koopa->timerE == 0x3D) {
            koopa->tile->change = 1;
            stage->shakePos = koopa->tilePos;
            stage->shake = 1;
            fn_1_21B68(cam, 1, 0x32, 40.0f, 0.95f, 90.0f);
            fn_1_2DC08(cam->camNo, &koopa->pos, 0);
            omVibrate(player->padNo, 0x14, 0xC, 0);
            fn_1_814(0x8A7);
        }
        koopa->timerE++;
        if (koopa->timerE >= 0x50) {
            if (w->dif == 0 || w->dif == 1) {
                koopa->speed += 0.5f;
                koopa->speed = (koopa->speed > 8.5f) ? 8.5f : ((koopa->speed < 0.0f) ? 0.0f : koopa->speed);
            }
            done = 1;
        }
        break;
    }
    koopa->rotY = fn_1_36EC(koopa->rotGoal, koopa->rotY, 0.9f);
    koopa->rot.y = koopa->rotY;
    return done;
}

static void fn_1_ED90(M562KoopaObj *koopa, Vec *src, Vec *dst)
{
    M562Work *w = koopa->work;
    M562Stage *stage = &w->stageTiles;
    M562Tile *tile;
    float minX;
    float maxX;
    float minZ;
    float maxZ;

    tile = &stage->tile[0];
    minX = tile->pos.x;
    minZ = tile->pos.z;
    tile = &stage->tile[19];
    maxX = tile->pos.x;
    maxZ = tile->pos.z;
    dst->x = (src->x > maxX) ? maxX : ((src->x < minX) ? minX : src->x);
    dst->y = src->y;
    dst->z = (src->z > maxZ) ? maxZ : ((src->z < minZ) ? minZ : src->z);
}

static void fn_1_EEC4(M562KoopaCol *a, M562KoopaCol *b)
{
    M562PlayerObj *player;

    if (a->id == 0 && b->id == 3) {
        fn_1_F014((M562PlayerObj *)a->user, (M562KoopaObj *)b->user);
    } else if (a->id == 3 && b->id == 0) {
        fn_1_F014((M562PlayerObj *)b->user, (M562KoopaObj *)a->user);
    } else if (a->id == 4 && b->id == 0) {
        player = (M562PlayerObj *)b->user;
        if ((player->state == 1 || player->state == 2) && player->blink == 0) {
            player->timerA = 0;
            player->mode = 0;
            player->sub = 0;
            player->state = 4;
        }
    } else if (a->id == 0 && b->id == 4) {
        player = (M562PlayerObj *)a->user;
        if ((player->state == 1 || player->state == 2) && player->blink == 0) {
            player->timerA = 0;
            player->mode = 0;
            player->sub = 0;
            player->state = 4;
        }
    }
}

static void fn_1_F014(M562PlayerObj *player, M562KoopaObj *koopa)
{
    M562Work *w = player->work;
    M562Camera *cam = &w->camera[0];
    float pLo;
    float pHi;
    float ratio;
    float kHi;
    float dist;
    float midP;
    float midK;
    float dP;
    Vec diff;
    float dMax;
    float dMin;
    float dMid;
    float kLo;
    float dK;

    pLo = player->pos.y;
    pHi = pLo + player->height;
    kLo = koopa->pos.y;
    kHi = 300.0f + kLo;
    if ((pHi == kHi && pLo == kLo) || (pHi <= kHi && pHi >= kLo) || (pLo <= kHi && pLo >= kLo)
        || (kHi <= pHi && kHi >= pLo) || (kLo <= pHi && kLo >= pLo)) {
        diff.x = player->pos.x - koopa->pos.x;
        diff.y = 0.0f;
        diff.z = player->pos.z - koopa->pos.z;
        dist = PSVECMag(&diff);
        if (dist < 230.0f) {
            if (diff.x || diff.z) {
                PSVECNormalize(&diff, &diff);
            } else {
                diff.x = 0.0f;
                diff.z = 1.0f;
            }
            koopa->rotGoal = M562_ANGW(-diff.x, -diff.z);
            PSVECScale(&diff, &diff, 230.0f - dist);
            midP = 0.5f * (pLo + pHi);
            midK = 0.5f * (kLo + kHi);
            dP = M562_ABS(midP - pLo);
            dK = M562_ABS(midK - kLo);
            dMax = dP > dK ? dP : dK;
            dMin = dP > dK ? dK : dP;
            dMid = M562_ABS(midP - midK);
            ratio = dMid < dMax ? 1.0f : 1.0f - ((dMid - dMax) / dMin);
            player->pos.x += 0.9f * diff.x * ratio;
            player->pos.z += 0.9f * diff.z * ratio;
            koopa->pos.x -= 0.1f * diff.x * ratio;
            koopa->pos.z -= 0.1f * diff.z * ratio;
            if (koopa->mode == 7) {
                return;
            }
            if (koopa->mode == 3) {
                koopa->timer10 = 0x78;
                koopa->mode = 2;
            } else if (koopa->mode == 4) {
                koopa->timer10 = 0x78;
                koopa->mode = 2;
            } else if (koopa->mode == 6) {
                if (koopa->sub >= 3 && koopa->timerE >= 0x14) {
                    if (kLo >= pLo && (player->state == 1 || player->state == 2) && player->blink == 0) {
                        player->blink = player->invuln = 0x8C;
                        player->hp--;
                        omVibrate(player->padNo, 0x1E, 4, 2);
                        CharFXPlay(player->charNo, 0x202);
                    }
                    fn_1_21B68(cam, 1, 0x32, 40.0f, 0.95f, 90.0f);
                    koopa->timerC = 0xB4;
                    koopa->timer10 = 0x3C;
                    koopa->mode = 2;
                }
            }
            if ((player->state == 1 || player->state == 2) && player->blink == 0) {
                if (koopa->mode == 5) {
                    player->timerA = 0;
                    player->mode = 0;
                    player->sub = 0;
                    player->state = 6;
                    koopa->timerC = 0xB4;
                    koopa->timer10 = 0x3C;
                    koopa->mode = 2;
                    return;
                }
                player->timerA = 0;
                player->mode = 0;
                player->sub = 0;
                player->state = 3;
            }
        }
    }
}

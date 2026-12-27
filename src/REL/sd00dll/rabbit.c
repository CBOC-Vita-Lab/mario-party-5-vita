#define _MATH_H

#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "game/sprite.h"

#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"

double sin(double x);
double cos(double x);

// Local declarations (not yet in the shared header)
typedef struct SdFlagWork_s { // size 0x28 (same layout as the flag unit's work)
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
    /* 0x10 */ s32 unk10; // 1 = picked up
    /* 0x14 */ s32 count[2];
    /* 0x1C */ s16 spr[2][3];
} SdFlagWork;

typedef struct SdRabbitModel_s { // size 0x28
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
    /* 0x10 */ u8 pad10[0x18];
} SdRabbitModel;

typedef struct SdRabbitTransform_s { // size 0x60
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ Vec off[3];
    /* 0x54 */ Vec rot;
} SdRabbitTransform;

typedef struct SdRabbitMode_s {
    /* 0x0 */ s32 mode;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 move;
} SdRabbitMode;

s32 SdFlagPosSet(SdFlagWork *work);
void SdFlagSprUpdate(SdFlagWork *work);
int rand8(void);
void SdImpactSoundStart(s32 seId, Vec pos, float vol);
void DCStoreRangeNoSync(void *addr, u32 nBytes);

void SdRabbitInit(void);
void SdRabbitUpdate(void);
void SdRabbitClose(void);
static void RabbitModeMove(void);
static s32 RabbitStageEdgeCheck(Vec pos);
static void RabbitRotUpdate(void);
static s32 RabbitImpactDirGet(void);
static s32 RabbitShrinkCheck(void);
static void RabbitEffectCreate(void);
static void RabbitEffectHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void RabbitEffectPosSet(void);
static void RabbitEffectUpdate(s32 type);
void SdRabbitPosGet(Vec *dst);
s32 SdRabbitCheck(void);
void SdRabbitPlayerCheck(s32 side);
s32 SdRabbitDoneCheck(void);
s32 SdRabbitDispTimerGet(s32 side);
float SdRabbitSpeedGet(void);
void SdRabbitZAxisGet(Vec *dst);
void SdRabbitSprDispOff(void);

static s16 rabbitEffectMdlId;
static s32 rabbitDispTimer;
static float rabbitFadeTimer;
static Vec rabbitRot[5];
static SdRabbitModel rabbitModelData[5];
static Vec rabbitZAxis;
static float rabbitSpeed;
static s32 rabbitEffectTimer;
static s32 rabbitEffectFadeTimer[2]; // [0] tick counter (bss 0x3D4), [1] fade step (bss 0x3D8)
static Vec rabbitScale;
// unnamed in the symbol map: 3E8 prev move speed, 3EC shrink alpha, 3F0 drop height, 3F4 model scale,
// 3F8 turn direction, 3FC distance moved, 400 move speed
static float lbl_1_bss_3E8;
static float lbl_1_bss_3EC;
static float lbl_1_bss_3F0;
static float lbl_1_bss_3F4;
static float lbl_1_bss_3F8;
static float lbl_1_bss_3FC;
static float lbl_1_bss_400;
static struct {
    s32 blink;
    s32 count;
    s32 total;
} rabbitShrinkTimer;
static s32 rabbitOverridePos;
static struct {
    s32 a;
    s32 b;
} rabbitImpactTimer;
static s32 randomMoveTimer;
static s32 rabbitIdleTimerMax;
static s32 rabbitIdleTimer;
static SdRabbitMode rabbitMode;
static SdRabbitTransform rabbitTransform;
static SdFlagWork rabbitBaseModel;

void SdRabbitInit(void)
{
    s32 i;
    s32 j;

    if (sys->mode == 2) {
        rabbitMode.mode = 0;
        rabbitMode.unk4 = 0;
        rabbitMode.move = 0;
        lbl_1_bss_400 = 0.0f;
        rabbitBaseModel.model = -1;
        for (i = 0; i < 2; i++) {
            rabbitBaseModel.count[i] = 0;
            for (j = 0; j < 3; j++) {
                rabbitBaseModel.spr[i][j] = -1;
            }
        }
        {
            Vec zero = { 0.0f, 0.0f, 0.0f };
            Vec *zp = &zero;

            rabbitBaseModel.pos = *zp;
        }
        RabbitEffectCreate();
        PSMTXIdentity(rabbitTransform.mtx);
        {
            Vec o0 = { 62.0f, 0.0f, 69.0f };
            Vec *p0 = &o0;

            rabbitTransform.off[0] = *p0;
        }
        {
            Vec o1 = { -62.0f, 0.0f, 69.0f };
            Vec *p1 = &o1;

            rabbitTransform.off[1] = *p1;
        }
        {
            Vec o2 = { 62.0f, 0.0f, -69.0f };
            Vec *p2 = &o2;

            rabbitTransform.off[2] = *p2;
        }
        randomMoveTimer = 0;
        lbl_1_bss_3F8 = (frandmod(2) != 0) ? 1.0f : -1.0f;
    }
}

// NONMATCHING: 96.5% - MathPlaneRotMtxGet arg load order, sys->mode register choice
void SdRabbitUpdate(void)
{
    Mtx rotMtx;
    s32 i;
    s32 j;
    s32 k;

    if (sys->mode == 2 && MgSeqModeGet() >= 5) {
        switch (rabbitMode.mode) {
            case 0:
                if (rabbitBaseModel.model == -1) {
                    rabbitBaseModel.model = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC0069, 0x10000000, HEAP_MODEL));
                    Hu3DModelCameraSet(rabbitBaseModel.model, 3);
                    Hu3DModelAttrSet(rabbitBaseModel.model, 1);
                    Hu3DModelLayerSet(rabbitBaseModel.model, 3);
                    if (rabbitBaseModel.model != -1) {
                        for (i = 0; i < 5; i++) {
                            rabbitModelData[i].model = Hu3DModelLink(rabbitBaseModel.model);
                            Hu3DModelCameraSet(rabbitModelData[i].model, 3);
                            Hu3DModelAttrSet(rabbitModelData[i].model, 1);
                            rabbitFadeTimer = 1.0f;
                            Hu3DModelTPLvlSet(rabbitModelData[i].model, (rabbitFadeTimer - ((rabbitFadeTimer / 5.0f) * (float)i)) * 0.25f);
                            Hu3DModelLayerSet(rabbitModelData[i].model, 3);
                        }
                        RabbitEffectUpdate(-1);
                    }
                    rabbitDispTimer = 0;
                }
                if (SdFlagPosSet(&rabbitBaseModel) != 0) {
                    rabbitMode.mode = 0xB;
                    lbl_1_bss_3F4 = 1.0f;
                    lbl_1_bss_3F0 = 2000.0f;
                    Hu3DModelPosSet(rabbitBaseModel.model, rabbitBaseModel.pos.x, rabbitBaseModel.pos.y + lbl_1_bss_3F0, rabbitBaseModel.pos.z);
                    Hu3DModelAttrReset(rabbitBaseModel.model, 1);
                    for (j = 4; j >= 0; j--) {
                        rabbitModelData[j].pos = rabbitBaseModel.pos;
                        {
                            Vec zero = { 0.0f, 0.0f, 0.0f };
                            Vec *zp = &zero;

                            rabbitRot[j] = *zp;
                        }
                    }
                }
                break;
            case 1:
                RabbitModeMove();
                RabbitEffectUpdate(0);
                break;
            case 2:
                if (rabbitBaseModel.unk10 != 0) {
                    rabbitMode.mode = 0xA;
                    lbl_1_bss_3EC = 1.0f;
                    {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *op = &one;

                        rabbitScale = *op;
                    }
                    rabbitShrinkTimer.blink = rabbitShrinkTimer.count = rabbitShrinkTimer.total = 0;
                } else {
                    rabbitMode.mode = 3;
                }
                break;
            case 3:
                if (SdFlagPosSet(&rabbitBaseModel) != 0) {
                    if (rabbitBaseModel.unk10 != 0) {
                        rabbitMode.mode = 0xB;
                        lbl_1_bss_3F0 = 2000.0f;
                        Hu3DModelPosSet(rabbitBaseModel.model, rabbitBaseModel.pos.x, rabbitBaseModel.pos.y + lbl_1_bss_3F0, rabbitBaseModel.pos.z);
                        Hu3DModelAttrReset(rabbitBaseModel.model, 1);
                    } else if (rabbitOverridePos == 0) {
                        SdImpactSoundStart(0x56B, rabbitBaseModel.pos, 1.0f);
                        rabbitMode.mode = 0xC;
                        rabbitEffectTimer = 0;
                    }
                    rabbitMode.move = 1;
                    for (k = 4; k >= 0; k--) {
                        rabbitModelData[k].pos = rabbitBaseModel.pos;
                        {
                            Vec zero = { 0.0f, 0.0f, 0.0f };
                            Vec *zp = &zero;

                            rabbitRot[k] = *zp;
                        }
                    }
                }
                break;
            case 0xA:
                if (RabbitShrinkCheck() != 0) {
                    lbl_1_bss_3EC -= 0.02f;
                    if (lbl_1_bss_3EC < 0.0f) {
                        lbl_1_bss_3EC = 0.0f;
                    }
                    Hu3DModelTPLvlSet(rabbitBaseModel.model, lbl_1_bss_3EC);
                    if (lbl_1_bss_3EC == 0.0f) {
                        if (rabbitBaseModel.count[0] == 3 || rabbitBaseModel.count[1] == 3) {
                            rabbitMode.mode = 0x63;
                        } else {
                            rabbitMode.mode = 3;
                        }
                        lbl_1_bss_3F4 = 1.0f;
                        Hu3DModelScaleSet(rabbitBaseModel.model, lbl_1_bss_3F4, lbl_1_bss_3F4, lbl_1_bss_3F4);
                        Hu3DModelAttrSet(rabbitBaseModel.model, 1);
                        Hu3DModelTPLvlSet(rabbitBaseModel.model, 1.0f);
                        rabbitMode.unk4 = 0;
                        RabbitEffectUpdate(-1);
                    }
                }
                break;
            case 0x63:
                break;
            case 0xB:
                Hu3DModelPosSet(rabbitBaseModel.model, rabbitBaseModel.pos.x, rabbitBaseModel.pos.y + lbl_1_bss_3F0, rabbitBaseModel.pos.z);
                lbl_1_bss_3F0 -= 10.0f;
                if (lbl_1_bss_3F0 < 0.0f) {
                    lbl_1_bss_3F0 = 0.0f;
                }
                if (lbl_1_bss_3F0 == 0.0f) {
                    rabbitBaseModel.unk10 = 0;
                    rabbitMode.mode = 1;
                }
                Hu3DModelRotSet(rabbitBaseModel.model, 0.0f, 0.0f, 0.0f);
                break;
            case 0xC:
                if (++rabbitEffectTimer == 3) {
                    RabbitEffectPosSet();
                }
                lbl_1_bss_3F4 += 0.05f;
                if (lbl_1_bss_3F4 > 1.0f) {
                    lbl_1_bss_3F4 = 1.0f;
                }
                Hu3DModelScaleSet(rabbitBaseModel.model, lbl_1_bss_3F4, lbl_1_bss_3F4, lbl_1_bss_3F4);
                if (lbl_1_bss_3F4 == 1.0f) {
                    rabbitMode.mode = 1;
                }
                PSMTXRotRad(rotMtx, 'y', 0.7853982f);
                PSMTXConcat(rabbitTransform.mtx, rotMtx, rabbitTransform.mtx);
                MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
                Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
                break;
        }
        SdFlagSprUpdate(&rabbitBaseModel);
    }
}

void SdRabbitClose(void)
{
    s32 j;
    s32 i;

    if (sys->mode == 2) {
        if (rabbitBaseModel.model != -1) {
            for (j = 0; j < 5; j++) {
                Hu3DModelKill(rabbitModelData[j].model);
            }
        }
        if (rabbitBaseModel.model != -1) {
            Hu3DModelKill(rabbitBaseModel.model);
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (rabbitBaseModel.spr[i][j] != -1) {
                    espKill(rabbitBaseModel.spr[i][j]);
                }
            }
        }
        Hu3DModelKill(rabbitEffectMdlId);
    }
}

// NONMATCHING: 96.0% - MathPlaneRotMtxGet arg load order
static void RabbitModeMove(void)
{
    Mtx rotMtxA;
    Mtx rotMtxB;
    Mtx rotMtxC;
    Vec dir;
    Vec move;
    Vec newPos;
    float spd;
    s32 done;
    s32 i;

    done = 0;
    switch (rabbitMode.move) {
        case 0:
            rabbitMode.move++;
            break;
        case 1:
            if (randomMoveTimer == 0) {
                randomMoveTimer = frandmod(12) * 10;
            }
            if (sys->machine[0].gunNo == 7 || sys->machine[1].gunNo == 7) {
                PSMTXRotRad(rotMtxA, 'y', 0.017453292f * (float)randomMoveTimer);
                PSMTXConcat(rabbitTransform.mtx, rotMtxA, rabbitTransform.mtx);
                MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
                Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
                randomMoveTimer = 0;
                done = 1;
            } else {
                PSMTXRotRad(rotMtxB, 'y', 0.05235988f);
                PSMTXConcat(rabbitTransform.mtx, rotMtxB, rabbitTransform.mtx);
                MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
                Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
                if (--randomMoveTimer <= 0) {
                    randomMoveTimer = 0;
                    done = 1;
                }
            }
            break;
        case 2:
            if (lbl_1_bss_3FC > 1000.0f) {
                done = 1;
            }
            break;
        case 3:
            if (lbl_1_bss_3FC > 2000.0f) {
                done = 1;
            }
            break;
        case 4:
            if (rabbitIdleTimer > rabbitIdleTimerMax) {
                done = 1;
            }
            break;
        case 5:
            if (++rabbitEffectTimer == 3) {
                RabbitEffectPosSet();
            }
            lbl_1_bss_3F4 -= 0.05f;
            if (lbl_1_bss_3F4 < 0.0f) {
                lbl_1_bss_3F4 = 0.0f;
            }
            Hu3DModelScaleSet(rabbitBaseModel.model, lbl_1_bss_3F4, lbl_1_bss_3F4, lbl_1_bss_3F4);
            if (lbl_1_bss_3F4 == 0.0f) {
                rabbitImpactTimer.a = rabbitImpactTimer.b = 0;
                rabbitMode.mode = 2;
                rabbitBaseModel.pos.y = -1000.0f;
                Hu3DModelPosSetV(rabbitBaseModel.model, &rabbitBaseModel.pos);
            }
            PSMTXRotRad(rotMtxC, 'y', 0.7853982f);
            PSMTXConcat(rabbitTransform.mtx, rotMtxC, rabbitTransform.mtx);
            MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
            Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
            return;
    }
    if (done != 0) {
        lbl_1_bss_3E8 = lbl_1_bss_400;
        lbl_1_bss_400 = (float)(frandmod(3) * 2 + 3);
        lbl_1_bss_3FC = 0.0f;
        rabbitIdleTimerMax = frandmod(3) * 30 + 60;
        rabbitIdleTimer = 0;
        if (rabbitMode.move == 1) {
            rabbitMode.move++;
        } else if (sys->machine[0].gunNo == 7 || sys->machine[1].gunNo == 7) {
            rabbitMode.move = frandmod(3) + 1;
        } else {
            rabbitMode.move = frandmod(4) + 1;
            if (rabbitMode.move == 4) {
                lbl_1_bss_400 = -2.0f;
            }
        }
        if (lbl_1_bss_400 == -2.0f || (lbl_1_bss_3E8 >= 0.0f && lbl_1_bss_400 - lbl_1_bss_3E8 >= 2.0f)) {
            SdImpactSoundStart((rand8() % 4) * 2 + 0x56D, rabbitBaseModel.pos, 1.0f);
        }
        lbl_1_bss_3F8 = (frandmod(2) != 0) ? 1.0f : -1.0f;
    } else {
        if (rabbitMode.move != 4) {
            spd = (100.0f * (2.0f + lbl_1_bss_400)) / 60.0f;
            lbl_1_bss_3FC += spd;
            {
                Vec zAxis = { 0.0f, 0.0f, 0.0f };
                Vec *zp;

                zAxis.x = rabbitTransform.mtx[0][2];
                zAxis.y = rabbitTransform.mtx[1][2];
                zAxis.z = rabbitTransform.mtx[2][2];
                zp = &zAxis;
                dir = *zp;
            }
            PSVECScale(&dir, &move, spd);
            PSVECAdd(&rabbitBaseModel.pos, &move, &newPos);
            rabbitSpeed = spd;
            rabbitZAxis = dir;
            if (RabbitStageEdgeCheck(newPos) != 0) {
                rabbitBaseModel.pos = newPos;
                rabbitBaseModel.pos.y = SdStageDistCalc(rabbitBaseModel.pos);
                Hu3DModelPosSetV(rabbitBaseModel.model, &rabbitBaseModel.pos);
            } else {
                rabbitMode.move = 1;
            }
        } else {
            rabbitIdleTimer++;
        }
        if (RabbitImpactDirGet() == -1 && rabbitOverridePos == 0) {
            rabbitMode.move = 5;
            SdImpactSoundStart(0x569, rabbitBaseModel.pos, 1.0f);
            rabbitEffectTimer = 0;
        }
        RabbitRotUpdate();
    }
    if (rabbitDispTimer == 0) {
        for (i = 4; i >= 0; i--) {
            if (i == 0) {
                rabbitModelData[i].pos = rabbitBaseModel.pos;
                rabbitRot[i] = rabbitTransform.rot;
            } else {
                rabbitModelData[i].pos = rabbitModelData[i - 1].pos;
                rabbitRot[i] = rabbitRot[i - 1];
            }
            Hu3DModelPosSet(rabbitModelData[i].model, rabbitModelData[i].pos.x, rabbitModelData[i].pos.y, rabbitModelData[i].pos.z);
            Hu3DModelRotSetV(rabbitModelData[i].model, &rabbitRot[i]);
            Hu3DModelTPLvlSet(rabbitModelData[i].model, (rabbitFadeTimer - ((rabbitFadeTimer / 5.0f) * (float)i)) * 0.25f);
            if (rabbitMode.move != 5) {
                Hu3DModelAttrReset(rabbitModelData[i].model, 1);
            }
        }
    }
    rabbitDispTimer++;
    if (rabbitDispTimer == 0xF) {
        rabbitDispTimer = 0;
    }
}

static s32 RabbitStageEdgeCheck(Vec pos)
{
    float dist;
    s32 ret;

    ret = 0;
    if (SdStageEdgeDistGet(pos) >= 200.0f) {
        dist = SdStageDistCalc(pos);
        if (SdStageRadiusCalc() < dist) {
            if (SdStageBaseObjHitCheck(pos, 69.0f) == 0) {
                ret = 1;
            }
        }
    }
    return ret;
}

static void RabbitRotUpdate(void)
{
    Vec pts[3];
    Mtx m;
    Vec right;
    Vec up;
    Vec fwd;
    s32 i;

    for (i = 0; i < 3; i++) {
        PSMTXTrans(m, rabbitTransform.off[i].x, rabbitTransform.off[i].y, rabbitTransform.off[i].z);
        PSMTXConcat(rabbitTransform.mtx, m, m);
        {
            Vec t = { 0.0f, 0.0f, 0.0f };
            Vec *tp;

            t.x = m[0][3];
            t.y = m[1][3];
            t.z = m[2][3];
            tp = &t;
            pts[i] = *tp;
        }
        PSVECAdd(&pts[i], &rabbitBaseModel.pos, &pts[i]);
    }
    for (i = 0; i < 3; i++) {
        pts[i].y = SdStageDistCalc(pts[i]);
    }
    PSVECSubtract(&pts[0], &pts[2], &fwd);
    PSVECNormalize(&fwd, &fwd);
    PSVECSubtract(&pts[1], &pts[0], &right);
    PSVECNormalize(&right, &right);
    PSVECCrossProduct(&right, &fwd, &up);
    PSVECNormalize(&up, &up);
    PSVECCrossProduct(&up, &fwd, &right);
    PSVECNormalize(&right, &right);
    rabbitTransform.mtx[0][0] = right.x;
    rabbitTransform.mtx[1][0] = right.y;
    rabbitTransform.mtx[2][0] = right.z;
    rabbitTransform.mtx[0][1] = up.x;
    rabbitTransform.mtx[1][1] = up.y;
    rabbitTransform.mtx[2][1] = up.z;
    rabbitTransform.mtx[0][2] = fwd.x;
    rabbitTransform.mtx[1][2] = fwd.y;
    rabbitTransform.mtx[2][2] = fwd.z;
    MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
    Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
}

// NONMATCHING: 95.2% - register/temp ordering
static s32 RabbitImpactDirGet(void)
{
    Mtx rotMtx;
    Vec p0;
    Vec p1;
    Vec d;
    float mag;
    s32 ret;
    s32 i;
    SdMachine *m0;
    SdMachine *m1;

    ret = 0;
    m0 = &sys->machine[0];
    m1 = &sys->machine[1];
    p0 = m0->pos;
    p1 = m1->pos;
    PSVECSubtract(&p0, &rabbitBaseModel.pos, &d);
    mag = PSVECMag(&d);
    if (mag <= 300.0f + m0->unk358) {
        if (PSVECMag(&d) == 0.0f) {
            d = (Vec) { 1.0f, 1.0f, 1.0f };
        }
        PSVECNormalize(&d, &d);
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * (120.0f * lbl_1_bss_3F8));
        PSMTXMultVec(rotMtx, &d, &d);
        MathPlaneRotMtxGet(&d, 0, (float (*)[4])&rabbitTransform, 0.0f);
        MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
        Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
        rabbitImpactTimer.a++;
        lbl_1_bss_400 = 18.0f;
        ret = (rabbitImpactTimer.a > 30) ? -1 : 1;
    } else {
        rabbitImpactTimer.a = 0;
        if ((HuPadBtn[m0->padNo] & 0x200) != 0) {
            if (m0->gunNo == 1 || m0->gunNo == 5 || m0->gunNo == 0xA) {
                if (mag <= 1200.0f + m0->unk358) {
                    ret = (frandmod(3) != 0) ? ret : -1;
                }
            } else {
                if (PSVECMag(&d) == 0.0f) {
                    d = (Vec) { 1.0f, 1.0f, 1.0f };
                }
                PSVECNormalize(&d, &d);
                PSMTXRotRad(rotMtx, 'y', 0.017453292f * (90.0f * lbl_1_bss_3F8));
                PSMTXMultVec(rotMtx, &d, &d);
                MathPlaneRotMtxGet(&d, 0, (float (*)[4])&rabbitTransform, 0.0f);
                MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
                Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
                lbl_1_bss_400 = (frandmod(2) != 0) ? 10.0f : 8.0f;
            }
        }
    }
    PSVECSubtract(&p1, &rabbitBaseModel.pos, &d);
    mag = PSVECMag(&d);
    if (mag <= 300.0f + m1->unk358) {
        if (PSVECMag(&d) == 0.0f) {
            d = (Vec) { 1.0f, 1.0f, 1.0f };
        }
        PSVECNormalize(&d, &d);
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * (120.0f * lbl_1_bss_3F8));
        PSMTXMultVec(rotMtx, &d, &d);
        MathPlaneRotMtxGet(&d, 0, (float (*)[4])&rabbitTransform, 0.0f);
        MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
        Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
        rabbitImpactTimer.b++;
        lbl_1_bss_400 = 18.0f;
        ret = (rabbitImpactTimer.b > 30) ? -1 : ((ret == 0) ? 1 : ret);
    } else {
        rabbitImpactTimer.b = 0;
        if ((HuPadBtn[m1->padNo] & 0x200) != 0) {
            if (m1->gunNo == 1 || m1->gunNo == 5 || m1->gunNo == 0xA) {
                if (mag <= 1200.0f + m1->unk358) {
                    ret = (frandmod(3) != 0) ? ret : -1;
                }
            } else {
                if (PSVECMag(&d) == 0.0f) {
                    d = (Vec) { 1.0f, 1.0f, 1.0f };
                }
                PSVECNormalize(&d, &d);
                PSMTXRotRad(rotMtx, 'y', 0.017453292f * (90.0f * lbl_1_bss_3F8));
                PSMTXMultVec(rotMtx, &d, &d);
                MathPlaneRotMtxGet(&d, 0, (float (*)[4])&rabbitTransform, 0.0f);
                MathMtxRotGet(rabbitTransform.mtx, &rabbitTransform.rot);
                Hu3DModelRotSetV(rabbitBaseModel.model, &rabbitTransform.rot);
                lbl_1_bss_400 = (frandmod(2) != 0) ? 10.0f : 8.0f;
            }
        }
    }
    if (ret == -1) {
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrSet(rabbitModelData[i].model, 1);
        }
    }
    return ret;
}

static s32 RabbitShrinkCheck(void)
{
    s32 ret;
    s32 i;

    ret = 0;
    if (rabbitShrinkTimer.blink != 0) {
        Hu3DModelAttrReset(rabbitBaseModel.model, 1);
    } else {
        Hu3DModelAttrSet(rabbitBaseModel.model, 1);
    }
    if (++rabbitShrinkTimer.count == 2) {
        rabbitShrinkTimer.blink ^= 1;
        rabbitShrinkTimer.count = 0;
        rabbitShrinkTimer.total++;
    }
    if (rabbitShrinkTimer.total > 0xB) {
        rabbitScale.x -= 0.03f;
        if (rabbitScale.x < 0.0f) {
            rabbitScale.x = 0.0f;
        }
        rabbitScale.z = rabbitScale.x;
        rabbitScale.y += 0.05f;
        Hu3DModelScaleSetV(rabbitBaseModel.model, &rabbitScale);
        ret = 1;
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelAttrSet(rabbitModelData[i].model, 1);
    }
    return ret;
}

static void RabbitEffectCreate(void)
{
    rabbitEffectMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBC008B, 0x10000000, HEAP_MODEL)), 0x1E);
    Hu3DModelPosSet(rabbitEffectMdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(rabbitEffectMdlId, 0.2f, 0.2f, 0.2f);
    Hu3DModelLayerSet(rabbitEffectMdlId, 5);
    Hu3DModelCameraSet(rabbitEffectMdlId, 3);
    Hu3DParticleTPLvlSet(rabbitEffectMdlId, 0.1f);
    Hu3DParticleScaleSet(rabbitEffectMdlId, 0.0f);
    Hu3DParticleHookSet(rabbitEffectMdlId, RabbitEffectHook);
    RabbitEffectUpdate(1);
    rabbitOverridePos = 0;
    rabbitImpactTimer.a = rabbitImpactTimer.b = 0;
}

// NONMATCHING: 94.8% - register/temp ordering
static void RabbitEffectHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    float ang;
    float spd;
    s32 done;
    s32 i;

    done = 0;
    if (rabbitOverridePos != 0) {
        data = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->cameraBit = 3;
            if (data->scale == 0.0f) {
                data->pos.x = data->pos.y = data->pos.z = 0.0f;
                ang = (float)(((frand() & 0xFF) * 0x168) >> 8);
                spd = (float)(frand() & 0x1F);
                data->vel.x = (float)((double)spd * sin((3.141592653589793 * (double)ang) / 180.0));
                data->vel.y = 50.0f + (float)(frand() & 0x1F);
                data->vel.z = (float)((double)spd * cos((3.141592653589793 * (double)ang) / 180.0));
                data->scale = 300.0f;
            }
        }
        data = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            if (data->scale != 0.0f) {
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                data->vel.x *= 0.999f;
                data->vel.y -= 3.0f;
                data->vel.z *= 0.999f;
                data->scale -= 3.0f;
                if (data->scale <= 0.0f) {
                    data->scale = 0.0f;
                }
            }
            if (data->scale == 0.0f) {
                done++;
            }
        }
        if (done == particleP->maxCnt) {
            rabbitOverridePos = 0;
        }
        DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
    }
}

static void RabbitEffectPosSet(void)
{
    rabbitOverridePos = 1;
    Hu3DModelPosSetV(rabbitEffectMdlId, &rabbitBaseModel.pos);
}

// NONMATCHING: 95.8% - register/temp ordering
static void RabbitEffectUpdate(s32 type)
{
    u8 colR[8] = { 0xFF, 0x96, 0x46, 0xC8, 0x5A, 0xAA, 0x96, 0x5A };
    u8 colG[8] = { 0xFF, 0x78, 0x46, 0x8C, 0xAA, 0x8C, 0xB4, 0x50 };
    u8 colB[8] = { 0xFF, 0x64, 0x5A, 0x50, 0xBE, 0x6E, 0xB4, 0x64 };
    s32 idx;
    u8 r;
    s32 i;
    u8 g;
    u8 b;
    s32 valid;

    valid = 0;
    if (sys->stage >= 1 && sys->stage <= 7) {
        valid = 1;
    }
    idx = (valid != 0) ? sys->stage : 0;
    if (type == 0) {
        if (idx > 0) {
            if (rabbitEffectFadeTimer[1] <= 0x3C) {
                rabbitEffectFadeTimer[0]++;
                if (rabbitEffectFadeTimer[0] >= 0x28) {
                    rabbitEffectFadeTimer[0] = 0;
                    rabbitEffectFadeTimer[1]++;
                }
            }
            r = 0xFF - (((0xFF - colR[idx]) * rabbitEffectFadeTimer[1]) / 60);
            g = 0xFF - (((0xFF - colG[idx]) * rabbitEffectFadeTimer[1]) / 60);
            b = 0xFF - (((0xFF - colB[idx]) * rabbitEffectFadeTimer[1]) / 60);
            LightColorSet(rabbitBaseModel.model, 0xFF, r, g, b);
            for (i = 0; i < 5; i++) {
                LightColorSet(rabbitModelData[i].model, 0xFF, r, g, b);
            }
        }
    } else if (type == 1) {
        Hu3DParticleColSet(rabbitEffectMdlId, colR[idx], colG[idx], colB[idx]);
    } else if (type == -1) {
        rabbitEffectFadeTimer[0] = rabbitEffectFadeTimer[1] = 0;
        LightColorSet(rabbitBaseModel.model, 0xFF, colR[0], colG[0], colB[0]);
        for (i = 0; i < 5; i++) {
            LightColorSet(rabbitModelData[i].model, 0xFF, colR[0], colG[0], colB[0]);
        }
    }
}

void SdRabbitPosGet(Vec *dst)
{
    Vec p;

    if (rabbitMode.move == 5) {
        p = rabbitBaseModel.pos;
        p.y = -1000.0f;
        *dst = p;
        return;
    }
    *dst = rabbitBaseModel.pos;
}

s32 SdRabbitCheck(void)
{
    s32 ret;

    if (rabbitMode.mode == 1) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void SdRabbitPlayerCheck(s32 side)
{
    if (rabbitMode.mode == 1) {
        rabbitMode.mode++;
        rabbitBaseModel.count[side]++;
        rabbitBaseModel.unk10 = 1;
    }
}

s32 SdRabbitDoneCheck(void)
{
    return rabbitBaseModel.unk10;
}

s32 SdRabbitDispTimerGet(s32 side)
{
    return rabbitBaseModel.count[side];
}

float SdRabbitSpeedGet(void)
{
    return rabbitSpeed;
}

void SdRabbitZAxisGet(Vec *dst)
{
    *dst = rabbitZAxis;
}

void SdRabbitSprDispOff(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (rabbitBaseModel.spr[i][j] != -1) {
                espDispOff(rabbitBaseModel.spr[i][j]);
            }
        }
    }
}

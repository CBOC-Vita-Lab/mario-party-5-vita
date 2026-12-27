// NOT YET CONVERTED (still missing from this file, see build/port/drafts/sd00dll/REL/sd00dll/sd00.m2c.c):
//   SdSeqFadeIn, SdSeqPreWinner, SdSeqMachineUpdate, MachineExhaustAdd, MachineTrackEffAdd, MachineModeLaunch.
// Functions are kept in original address order; do not move SdSeqMachineSet above SdSeqInit (it would be inlined).
// Fields not named in include/REL/sd00dll/machine.h are reached through SD_AT / SDM_* / SYSX (include/REL/sd00dll/sd00.h).
#include "game/charman.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/gamemes.h"
#include "game/mgdata.h"
#include "game/window.h"
#include "game/wipe.h"
#include <string.h>
#define SD_SYS_B70(s) (*(s32 *)((u8 *)(s) + 0xB70))

#define _MATH_H
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "game/audio.h"

#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"
#include "REL/sd00dll/sd00.h"

// TODO: only the camera/vibrate/machine-transform part of this unit is converted so far.

#define SD_RAD(deg) (3.141592653589793 * (deg) / 180.0)

s32 sdCameraBitTbl[8] = { 1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80 };

static s32 p1MotFileTbl[12] = {
    0xBC0071, 0xBC0073, 0xBC0075, 0xBC0077, 0xBC0079, 0xBC007B,
    0xBC007D, 0xBC007F, 0xBC0081, 0xBC0083, 0xBC0086, 0xBC0089,
};

static s32 p2MotFileTbl[12] = {
    0xBC0072, 0xBC0074, 0xBC0076, 0xBC0078, 0xBC007A, 0xBC007C,
    0xBC007E, 0xBC0080, 0xBC0082, 0xBC0084, 0xBC0087, 0xBC008A,
};

static float cameraYOfsTbl[10] = {
    400.0f, 0.0f, 1000.0f, 800.0f, 500.0f, 1000.0f, 1000.0f, 1000.0f, 500.0f, 0.0f,
};

SdSys *sys;

// View of the SdSys field at 0x160 (colMdl[2], see REL/sd00dll/stage.h) used by SdSeqPreWinner
typedef struct SdColView_s {
    u8 pad0[0x160];
    s16 colMdl[2];
} SdColView;

void MachineDispSet(SdMachine *m, s32 disp);
void MachineScaleSet(SdMachine *m, Vec scale);
void MachineCameraBitSet(SdMachine *m, s32 bit);
void MachinePosSet(SdMachine *m, Vec pos);
void MachineRotSet(SdMachine *m, Vec rot);
void MachineRotApply(SdMachine *m, Vec *rot);
void MachineRotAngleSet(SdMachine *m, Vec *rot);
void MachineRotAngleApply(SdMachine *m, Vec *rot);
void SdCharInit(SdMachine *m1, SdMachine *m2);
void SdCameraCreate(void);
void SdCameraSplitSet(float x);
// NONMATCHING: 97.8% - register allocation / stack layout only (logic checked against asm)
void SdSinLerp(Vec *dst, Vec *a, Vec *b, float t);
void CameraSetViewPos(s32 idx, Vec pos, Vec up, Vec target);
void SdCameraViewSet(s32 idx, Vec pos, Vec up, Vec target, float follow);
void SdCameraViewBeginSet(s32 idx, Vec pos, Vec up, Vec target);
void SdCameraViewEndSet(s32 idx, Vec pos, Vec up, Vec target);
void SdCameraViewSpeedSet(s32 idx, float speed);
// NONMATCHING: 99.1% - register allocation / stack layout only (logic checked against asm)
s32 SdCameraViewUpdate(s32 idx, Vec *up, float time);
void SdVibrate(s32 side, s32 type, s32 power);
void SdVibrateUpdate(void);
// NONMATCHING: 90.2% - register allocation / stack layout only (logic checked against asm)
void PlayDamageSound(void);
// NONMATCHING: 99.0% - register allocation / stack layout only (logic checked against asm)
s32 SdMachineDamage(SdMachine *m, Vec dir, s32 dmg);
void UpdateEnginePitch(SdMachine *m, float dt);
void MachineVelocityApply(SdMachine *m, Vec *camPos, Vec *camTarget);
void MachineCameraInit(SdMachine *m, s32 mode);

// NONMATCHING: 99.6% - register allocation / stack layout only (logic checked against asm)
void SdSeqInit(s16 mode, s16 frameNo);
// TODO(shared header): machine.c / util.c
void SdAuxSet(void);
void SdHpSprCreate(s32 jingle);
void SdHpSprKill(void);
void SdStageClose(void);
void SdSprHideAll(void);
void SdParticleCameraSet(s32 side);
// NONMATCHING: 55.5% - register allocation / stack layout only (logic checked against asm)
void SdSeqFadeIn(s16 mode, s16 frameNo);
void SdSeqStart(s16 mode, s16 frameNo);
void SdSeqMain(s16 mode, s16 frameNo);
void SdSeqFinish(s16 mode, s16 frameNo);
// NONMATCHING: 56.5% - register allocation / stack layout only (logic checked against asm)
void SdSeqPreWinner(s16 mode, s16 frameNo);
void SdSeqWinner(s16 mode, s16 frameNo);
void SdSeqFadeOut(s16 mode, s16 frameNo);
void SdSeqClose(s16 mode, s16 frameNo);
void SdCameraUpdate(OMOBJ *obj);
void ObjectSetup(void);
void SdSeqUpdate(void);
void SdSeqMachineSet(SdMachine *m, s32 side, s32 tireNo, s32 bodyNo, s32 armorNo, s32 gunNo, s32 charNo);
// TODO(shared header): machine.c / gun.c / stage.c / rabbit.c / com.c
void SdComMain(SdMachine *m);
void SdGunUpdate(SdMachine *m);
void SdMachineCreate(SdMachine *m);
void SdBulletUpdate(SdMachine *m);
void SdStageUpdate(void);
void SdStageMachineCol(SdMachine *m);
void SdSprUpdate(void);
void SdRabbitUpdate(void);
void SdImpactUpdate(void);
// NONMATCHING: 74.6% - register allocation / stack layout only (logic checked against asm)
s32 SdSeqMachineUpdate(SdMachine *m);
void MachineParticleUpdate(SdMachine *m);
void MachineColUpdate(void);
void MachineColSeparate(SdMachine *m);
void SdMachineConfigSet(s32 idx);
void SdMachineEffectCreate(void);
void SdStageInit(s32 stage);
void SdMachineParticleCreate(void);
void SdStageObjCreate(void);
void SdSprCreate(void);
void SdRabbitInit(void);
// NONMATCHING: 98.0% - register allocation / stack layout only (logic checked against asm)
void MachinePosInit(SdMachine *m);
void MachineModeIdle(SdMachine *m);
void MachineFireCreate(SdMachine *m);
// TODO(shared header): stage.c
float SdStageEdgeDistRadiusGet(Vec pos, float radius);
void SdStageBackRotYSet(s32 idx, float after, float before);
int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration
void MachineViewUpdate(s32 idx, s32 mode, Vec a, Vec b, Vec out, float t);
void SdMachineFxStop(SdMachine *m);
// NONMATCHING: 91.2% - register allocation / stack layout only (logic checked against asm)
void MachineExhaustAdd(SdMachine *m);
void MachineModeDamage(SdMachine *m);
// NONMATCHING: 86.1% - register allocation / stack layout only (logic checked against asm)
void MachineModeLaunch(SdMachine *m);
void MachineModeDie(SdMachine *m);
void MachineMotionUpdate(SdMachine *m);
void MachineEffectUpdate(SdMachine *m);
void SdMachineFxUpdate(SdMachine *m);
void MachineExhaustUpdate(SdMachine *m);
// NONMATCHING: 23.7% - register allocation / stack layout only (logic checked against asm)
void MachineTrackEffAdd(SdMachine *m);
void MachineTrackEffUpdate(SdMachine *m);
// TODO(shared header): rabbit.c
void SdRabbitClose(void);

static MGSEQ_PARAM seqModeTbl = {
    0,
    0,
    SdSeqInit,
    SdSeqFadeIn,
    SdSeqStart,
    SdSeqMain,
    SdSeqFinish,
    SdSeqPreWinner,
    SdSeqWinner,
    SdSeqFadeOut,
    SdSeqClose,
};

static u8 winnerSoundDelayTbl[12] = { 0x0D, 0x00, 0x17, 0x69, 0x0D, 0x1D, 0x14, 0x0D, 0x0D, 0x0D, 0x00, 0x00 };

// ENDIAN: the original is a table of s32 (0xRRGGBBAA, big-endian), read bytewise (R, G, B) in MachineExhaustUpdate.
static u8 particleColorTbl[11][4] = {
    { 0xFF, 0xFF, 0xFF, 0xB4 }, { 0xFF, 0xC0, 0x00, 0xB4 }, { 0xFF, 0xC4, 0xDC, 0xB4 }, { 0xFF, 0xFF, 0xFF, 0xB4 },
    { 0x00, 0xFF, 0x4C, 0xB4 }, { 0xFF, 0xA8, 0x7D, 0xB4 }, { 0xFF, 0xFF, 0xFF, 0xB4 }, { 0xC6, 0x00, 0xFF, 0xB4 },
    { 0xBE, 0x71, 0x35, 0xB4 }, { 0x00, 0xFF, 0xFF, 0xB4 }, { 0x40, 0x40, 0x96, 0xB4 },
};

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

s32 _prolog(void)
{
    const VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    sys = HuMemDirectMallocNum(HEAP_MODEL, 0xFF4, 0x10000000);
    memset(sys, 0, 0xFF4);
    SD_AT(sys, OMOBJMAN *, 0) = omInitObjMan(200, 0x2000);
    omGameSysInit(SD_AT(sys, OMOBJMAN *, 0));
    SdCameraCreate();
    SD_AT(sys, OMOBJ *, 4) = omAddObjEx(SD_AT(sys, OMOBJMAN *, 0), 0, 0, 0, -1, SdCameraUpdate);
    sys->bulletHook = -1;
    SD_AT(sys, s16, 0x15C) = -1;
    SD_AT(sys, s32, 0xFF0) = -1;
    SD_AT(sys, s32, 0xB74) = -1;
    MgSeqCreate(&seqModeTbl);
    HuWinInit(1);
}

void SdSeqInit(s16 mode, s16 frameNo)
{
    GWSDBATTLE *battle = &GwSdBattle;
    s32 i;
    SdMachine *m;
    s32 saved;
    Vec dir;
    Vec tgt;

    Hu3DBGColorSet(0, 0, 0);
    Hu3DShadowMultiCreate(60.0f, 20.0f, 35000.0f, 3);
    Hu3DShadowMultiTPLvlSet(0.5f, 3);
    Hu3DShadowMultiSizeSet(0x80, 3);
    sys->mode = battle->gameType;
    SYSX->stageNo = battle->stageNo;
    if (battle->stageType1 != -1) {
        sys->comLevel = battle->stageType1;
    } else {
        sys->comLevel = battle->stageType2;
    }
    for (i = 0; i < 2; i++) {
        SdMachineConfigSet(i);
        *(s32 *)((u8 *)sys + i * 4 + 0x40) = battle->padNo[i];
    }
    SYSX->unk8 = 0;
    SdMachineEffectCreate();
    SdStageInit(SYSX->stageNo);
    SYSX->stageNo = 0;
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        saved = SD_AT(m, s32, 0x2E8);
        SdSeqMachineSet(m, i, m->tireNo, m->bodyNo, m->armorNo, m->gunNo, m->charNo);
        SD_AT(m, s32, 0x2E8) = saved;
        MachinePosInit(m);
        MachineCameraInit(m, 0);
    }
    SdMachineParticleCreate();
    SdStageObjCreate();
    SdSprCreate();
    SdCameraSplitSet(640.0f);
    for (i = 0; i < 60; i++) {
        SdSeqUpdate();
    }
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        {
            Vec fwd = { 0.0f, 0.0f, 0.0f };
            Vec *fp;

            fwd.x = m->mtx[0][2];
            fwd.y = m->mtx[1][2];
            fwd.z = m->mtx[2][2];
            fp = &fwd;
            dir = *fp;
        }
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 1500.0f);
        PSVECAdd(&m->pos, &dir, &dir);
        dir.y += 300.0f;
        tgt = m->pos;
        tgt.y += 100.0f;
        CameraSetViewPos(i, dir, (Vec){ 0.0f, 1.0f, 0.0f }, tgt);
    }
    SdFlagInit();
    SdRabbitInit();
    MgSeqModeNext();
}

void SdSeqFadeIn(s16 mode, s16 frameNo)
{
    SdSprWork *spr = &sys->spr;
    s32 i;
    s32 j;
    s32 k;
    s32 done;
    s32 lim;
    s32 base;
    s32 off;
    float t;
    Vec camTgt;
    Vec camPos;

    switch (SYSX->unk8) {
        case 0:
            SdAuxSet();
            SdHpSprCreate(HuAudJinglePlay(0x85));
            SYSX->unk8++;
        case 1:
            for (i = 0; i < 2; i++) {
                SD_CAM(i)->lockOn = 1;
                SD_CAM(i)->lockDist = 500.0f;
            }
            SYSX->frame = SYSX->timer20 = SYSX->timer24 = SYSX->timer28 = 0;
            SYSX->introA = SYSX->introB = SYSX->introC = 0;
            SYSX->unk8++;
            break;
        case 2:
            SYSX->frame++;
            t = MathLerp(2, (float)SYSX->frame / 234.0f);
            for (i = 0; i < 2; i++) {
                SD_CAM(i)->lockDist = 500.0f + 500.0f * t;
                MachineVelocityApply(&sys->machine[i], &camPos, &camTgt);
                SD_CAM(i)->target.y = SD_CAM(i)->curTarget.y = sys->machine[i].pos.y + 300.0f * t;
                camTgt = (Vec){ 300.0f + sys->machine[i].pos.x - 600.0f * (float)i, 100.0f + sys->machine[i].pos.y,
                                sys->machine[i].pos.z };
                MachineViewUpdate(i, i, camTgt, camPos, sys->machine[i].pos, t);
            }
            if (t >= 1.0f) {
                SD_AT(sys, s32, 0x50) = SD_AT(sys, s32, 0xD8) = 1;
            }
            if ((float)SYSX->frame >= 60.0f && SYSX->introA == 0) {
                SYSX->introA = 1;
            }
            if ((float)SYSX->frame >= 108.0f && SYSX->introB == 0 && sys->mode == 0) {
                SYSX->introB = 1;
            }
            if ((float)SYSX->frame >= 138.0f && SYSX->introC == 0) {
                SYSX->introC = 1;
            }
            if ((float)SYSX->frame > 234.0f) {
                SYSX->unk8++;
            }
            break;
        case 3:
            SYSX->frame++;
            SdHpSprKill();
            SYSX->unk8++;
            break;
        case 4:
            SYSX->frame++;
            break;
    }
    switch (SYSX->introA) {
        case 0:
        case 4:
            break;
        case 1:
            espDispOn(spr->mapSpr);
            espScaleSet(spr->mapSpr, 0.5f * ((float)SYSX->timer20 / 12.0f), 0.05f);
            if (!((float)++SYSX->timer20 < 12.0f)) {
                SYSX->timer20 = 0;
                SYSX->introA++;
            }
            break;
        case 2:
            espScaleSet(spr->mapSpr, 0.5f, 0.05f + 0.45f * ((float)SYSX->timer20 / 9.0f));
            if (!((float)++SYSX->timer20 < 9.0f)) {
                espScaleSet(spr->mapSpr, 0.5f, 0.5f);
                SYSX->timer20 = 0;
                SYSX->introA++;
            }
            break;
        case 3:
            done = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 3; j++) {
                    if ((float)SYSX->timer20 == 6.0f * (float)j) {
                        espDispOn(spr->hitSpr[i][j]);
                    }
                    t = (float)(s32)((float)SYSX->timer20 - 6.0f * (float)j) / 12.0f;
                    if (t > 1.0f) {
                        t = 1.0f;
                        if (j == 2) {
                            done = 1;
                        }
                    }
                    espScaleSet(spr->hitSpr[i][j], 2.5f - 2.0f * t, 2.5f - 2.0f * t);
                    espTPLvlSet(spr->hitSpr[i][j], 0.1f + 0.9f * t);
                }
            }
            SYSX->timer20++;
            if (done != 0) {
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 3; j++) {
                        espDispOff(spr->hitSpr[i][j]);
                    }
                    espDispOn(spr->posSpr[i]);
                }
                SYSX->timer20 = 0;
                SYSX->introA++;
            }
            break;
    }
    switch (SYSX->introB) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 8; j++) {
                    lim = sys->machine[i].hp - j * 4;
                    base = (s32)(10.0f * (float)j);
                    done = 0;
                    for (k = 0; k < 3; k++) {
                        off = (s32)(6.0f * (float)k);
                        if (SYSX->timer24 == base + off && lim > 0) {
                            espDispOn(spr->hitHpSpr[i][j][k]);
                        }
                        t = (float)(SYSX->timer24 - (base + off)) / 12.0f;
                        if (t > 1.0f) {
                            t = 1.0f;
                            if (k == 2) {
                                done = 1;
                                if (j == 7) {
                                    done = 2;
                                }
                            }
                        }
                        espScaleSet(spr->hitHpSpr[i][j][k], 2.6f - 2.0f * t, 2.6f - 2.0f * t);
                        espTPLvlSet(spr->hitHpSpr[i][j][k], 0.1f + 0.9f * t);
                    }
                    if (done != 0) {
                        if (lim > 0) {
                            espDispOn(spr->hpSpr[i][j]);
                        }
                        for (k = 0; k < 3; k++) {
                            espDispOff(spr->hitHpSpr[i][j][k]);
                        }
                    }
                    for (k = 0; k < 3; k++) {
                        if (spr->hitHpSpr[i][j][k] != -1) {
                            SdSprScissorUpdate(spr->hitHpSpr[i][j][k], i);
                        }
                    }
                    SdSprScissorUpdate(spr->hpSpr[i][j], i);
                }
            }
            SYSX->timer24++;
            if (done == 2) {
                SYSX->timer24 = 0;
                SYSX->introB++;
            }
            break;
    }
    switch (SYSX->introC) {
        case 0:
            break;
        case 1:
            SYSX->timer28++;
            SdCameraSplitSet(640.0f - 320.0f * MathLerp(1, (float)SYSX->timer28 / 90.0f));
            if ((float)SYSX->timer28 > 90.0f) {
                SdCameraSplitSet(320.0f);
                SYSX->timer28 = 0;
                SYSX->introC++;
            }
            break;
    }
    SdSeqUpdate();
}

void SdSeqStart(s16 mode, s16 frameNo)
{
    SYSX->frame++;
    SYSX->unk8 = 0;
    if (SYSX->bgm == -1 && (GameMesStatGet(-1) & 0x10) != 0) {
        SYSX->bgm = HuAudBGMPlay(sys->mode + 0x2C);
    }
    SdSeqUpdate();
    if (!SYSX->timer) {
        SYSX->timer = MgTimerCreate(0);
        MgTimerParamSet(SYSX->timer, 0x1518, 0, 0);
    }
}

void SdSeqMain(s16 mode, s16 frameNo)
{
    s32 winCond = 0;
    s32 winSide;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        SYSX->unk8 = 0;
        if (SYSX->unk38 == 0) {
            MgTimerModeOnSet(SYSX->timer, 1);
        }
    }
    SYSX->frame++;
    SYSX->sec = MgTimerValueGet(SYSX->timer);
    SYSX->sec /= 60.0f;
    SdSeqUpdate();
    winCond = winSide = 0;
    if (sys->mode == 0) {
        if (sys->machine[0].hp <= 0 || sys->machine[1].hp <= 0) {
            winSide = 1;
        }
    } else if (sys->mode == 1) {
        if (SdFlagDispTimerGet(0) >= 3) {
            winCond = winSide = 1;
        } else if (SdFlagDispTimerGet(1) >= 3) {
            winCond = winSide = 2;
        }
    } else if (sys->mode == 2) {
        if (SdRabbitDispTimerGet(0) >= 3) {
            winCond = winSide = 1;
        } else if (SdRabbitDispTimerGet(1) >= 3) {
            winCond = winSide = 2;
        }
    }
    if (winCond != 0 && sys->machine[0].unk0 < 2 && sys->machine[1].unk0 < 2) {
        if (winCond == 1) {
            sys->machine[0].unk0 = 5;
            sys->machine[1].unk0 = 4;
        } else {
            sys->machine[1].unk0 = 5;
            sys->machine[0].unk0 = 4;
        }
    }
    winCond = 1;
    if (sys->machine[0].unk0 == 4 && sys->machine[1].unk0 != 4) {
        MgTimerModeOffSet(SYSX->timer);
        sys->machine[1].unk0 = 5;
    }
    if (sys->machine[1].unk0 == 4 && sys->machine[0].unk0 != 4) {
        MgTimerModeOffSet(SYSX->timer);
        sys->machine[0].unk0 = 5;
    }
    for (i = 0; i < 2; i++) {
        if (sys->machine[i].unk0 < 4) {
            winCond = 0;
            break;
        }
        if (sys->machine[i].unk4 == 0) {
            winCond = 0;
            break;
        }
    }
    if (winSide == 0 && MgTimerDoneCheck(SYSX->timer)) {
        SYSX->timeUp = 1;
    }
    if (winCond == 1 || SYSX->timeUp != 0) {
        if (winCond == 1 && SYSX->timeUp == 0) {
            SYSX->allDone = 1;
        }
        if (SYSX->unk38 == 0 && SYSX->timer->stopF == 0) {
            SYSX->timer->stopF = 1;
            SYSX->timer->mode = 1;
        }
        MgSeqModeNext();
    }
}

void SdSeqFinish(s16 mode, s16 frameNo)
{
    GWSDBATTLE *battle = &GwSdBattle;

    SdSeqUpdate();
    SYSX->winner = -1;
    if (sys->machine[0].unk0 == 5) {
        SYSX->winner = 0;
    } else if (sys->machine[1].unk0 == 5) {
        SYSX->winner = 1;
    }
    if (SYSX->bgm != -1) {
        HuAudSStreamFadeOut(SYSX->bgm, 0x64);
        SYSX->bgm = -1;
    }
    if (SYSX->winner == -1) {
        SdMachineFxStop(&sys->machine[0]);
        SdMachineFxStop(&sys->machine[1]);
    }
    battle->winnerNo = SYSX->winner;
    if (sys->mode == 0) {
        sdHealthLoss[0] = sys->machine[0].param[4] * 4 - sys->machine[0].hp;
        sdHealthLoss[1] = sys->machine[1].param[4] * 4 - sys->machine[1].hp;
    } else if (sys->mode == 1) {
        sdHealthLoss[0] = SdFlagDispTimerGet(0);
        sdHealthLoss[1] = SdFlagDispTimerGet(1);
    } else {
        sdHealthLoss[0] = SdRabbitDispTimerGet(0);
        sdHealthLoss[1] = SdRabbitDispTimerGet(1);
    }
}

void SdSeqPreWinner(s16 mode, s16 frameNo)
{
    SdSprWork *spr;
    SdMachine *m;
    SdMachine *m2;
    SdMachine *cur;
    SdCamera *cam;
    s32 side;
    s32 i;
    s32 j;
    s32 charNo;
    float x;
    float y;
    float z;
    float lerp;

    side = SYSX->winner;
    spr = &sys->spr;
    if (SYSX->timeUp != 0
        && (sys->machine[0].unk0 == 2 || sys->machine[0].unk0 == 3 || sys->machine[0].unk90 != 0
            || sys->machine[1].unk0 == 2 || sys->machine[1].unk0 == 3 || sys->machine[1].unk90 != 0)) {
        SdSeqUpdate();
        return;
    }
    if (side == -1) {
        SYSX->unkB70 = 1;
        MgSeqWinnerSet(-1, -1, -1, -1);
        MgSeqModeNext();
        return;
    }
    m = &sys->machine[side];
    m2 = &sys->machine[side ^ 1];
    cam = SD_CAM(side);
    MgSeqModeChangeOff();
    switch (SYSX->unk8) {
        case 0:
            WipeCreate(2, 0, 0x2D);
            WipeColorSet(0xFF, 0xFF, 0xFF);
            SYSX->introA = SYSX->timer20 = 0;
            SYSX->unk8++;
            break;
        case 1:
            if (WipeCheckEnd() == 0) {
                SYSX->unkB70 = 1;
                cam->lockOn = 0;
                SdStageClose();
                SdSprHideAll();
                SdCharInit(m, m2);
                Hu3DModelCameraSet(SD_AT(sys, s16, 0x15E), sdCameraBitTbl[side]);
                if (SD_AT(sys, s16, 0x168) != -1) {
                    Hu3DModelCameraSet(SD_AT(sys, s16, 0x168), sdCameraBitTbl[side]);
                }
                if (((SdColView *)sys)->colMdl[side ^ 1] != -1) {
                    Hu3DModelAttrSet(((SdColView *)sys)->colMdl[side ^ 1], 1);
                }
                if (sys->stage == 7) {
                    SdParticleCameraSet(side);
                }
                for (i = 0; i < 2; i++) {
                    if (i == 0) {
                        cur = m;
                    } else {
                        cur = m2;
                    }
                    SdMachineFxStop(cur);
                    Hu3DModelPosSetV(SDM_MDL3B0(cur), &m->pos);
                    Hu3DModelAttrSet(cur->charMdl, 1);
                    Hu3DModelAttrReset(SDM_MDL3B0(cur), 1);
                    Hu3DModelAttrSet(SDM_MDL3B0(cur), 0x40000002);
                    if (sys->stage != 7 && sys->stage != 2) {
                        Hu3DModelAttrSet(cur->shadowMdl, 1);
                        Hu3DModelShadowSet(cur->bodyMdl);
                        Hu3DModelShadowSet(cur->gunMdl);
                    }
                    Hu3DMotionTimeSet(cur->bodyMdl, 0.0f);
                    Hu3DMotionSpeedSet(cur->bodyMdl, 0.0f);
                    Hu3DMotionShapeTimeSet(cur->bodyMdl, 0.0f);
                    Hu3DMotionShapeSpeedSet(cur->bodyMdl, 0.0f);
                    Hu3DModelAttrSet(cur->gunMdl, 0x40000082);
                    for (j = 0; j < 4; j++) {
                        if (cur->tireMdl[j] != -1 && sys->stage != 7 && sys->stage != 2) {
                            Hu3DModelShadowSet(cur->tireMdl[j]);
                        }
                    }
                    MachineCameraBitSet(cur, sdCameraBitTbl[side]);
                    Hu3DModelCameraSet(SDM_MDL3B0(cur), sdCameraBitTbl[side]);
                }
                Hu3DModelAttrSet(sys->impactMdl, 1);
                Hu3DModelAttrSet(sys->mdl1E6, 1);
                Hu3DModelAttrSet(sys->mdl1E8, 1);
                Hu3DModelAttrSet(sys->mdl1EA, 1);
                MachineCameraBitSet(m, 3);
                MachineCameraBitSet(m2, 3);
                x = y = z = 0.0f;
                if (sys->stage == 2 || sys->stage == 7) {
                    z = -1500.0f;
                } else if (sys->stage == 5) {
                    x = 150.0f;
                } else if (sys->stage == 6) {
                    y = 130.0f;
                }
                if (m->bodyNo == 3 && m->tireNo == 5) {
                    y += 10.0f;
                }
                if ((m->unk368 & 2) != 0) {
                    MachinePosSet(m, (Vec){ x - 170.0f, y + m->unk360, z + (60.0f + m->unk358) });
                } else {
                    MachinePosSet(m, (Vec){ x - 170.0f, y, z + (60.0f + m->unk358) });
                }
                MachineRotSet(m, (Vec){ 0.0f, 200.0f, 0.0f });
                Hu3DModelPosSet(SDM_MDL3B0(m), x, y, z);
                Hu3DModelRotSet(SDM_MDL3B0(m), 0.0f, 180.0f, 0.0f);
                cam->target = (Vec){ x, 150.0f + y, z };
                cam->curTarget = cam->target;
                cam->pos = (Vec){ x, 250.0f + y, z - 400.0f };
                cam->curPos = cam->pos;
                y = 0.0f;
                if (sys->stage == 6) {
                    y = 130.0f;
                }
                if (m2->bodyNo == 3 && m2->tireNo == 5) {
                    y += 10.0f;
                }
                MachineRotSet(m2, (Vec){ 0.0f, -60.0f, 0.0f });
                if ((m2->unk368 & 2) != 0) {
                    MachinePosSet(m2, (Vec){ 260.0f + x, y + m2->unk360, 15.0f + (m2->unk360 + (300.0f + z + m2->unk358)) });
                } else {
                    MachinePosSet(m2, (Vec){ 260.0f + x, y, 15.0f + (m2->unk360 + (300.0f + z + m2->unk358)) });
                }
                if (m->charNo != 0xB) {
                    Hu3DModelPosSet(SDM_MDL3B0(m2), 200.0f + x, y, 250.0f + z);
                } else {
                    Hu3DModelPosSet(SDM_MDL3B0(m2), 250.0f + x, y, 200.0f + z);
                }
                Hu3DModelRotSet(SDM_MDL3B0(m2), 0.0f, 200.0f, 0.0f);
                if (sys->stage != 7 && sys->stage != 2) {
                    Hu3DShadowMultiSizeSet(0xF0, 3);
                } else {
                    Hu3DModelPosSetV(m->shadowMdl, &m->pos);
                    Hu3DModelPosSetV(m2->shadowMdl, &m2->pos);
                }
                if (sys->stage != 3) {
                    Hu3DShadowBuf[side].camTarget = (Vec){ x, y };
                    Hu3DShadowBuf[side].camPos = (Vec){ x, 1250.0f + y };
                } else {
                    Hu3DShadowBuf[side].camTarget = (Vec){ x, y - 1000.0f, 1000.0f };
                    Hu3DShadowBuf[side].camPos = (Vec){ x, 1000.0f + y, -1000.0f };
                }
                Hu3DShadowMultiTPLvlSet(0.35f, 3);
                Hu3DShadowBuf[side].camTarget.z += z;
                Hu3DShadowBuf[side].camPos.z += z;
                WipeCreate(1, 0, 0x2D);
                SYSX->unk8++;
            }
            break;
        case 2:
            if (WipeCheckEnd() == 0) {
                SYSX->frame = SYSX->timer20 = 0;
                Hu3DModelAttrReset(SDM_MDL3B0(m), 0x40000002);
                Hu3DModelAttrReset(SDM_MDL3B0(m2), 0x40000002);
                if (sys->machine[side].charNo < 10) {
                    charNo = sys->machine[side].charNo;
                } else if (sys->machine[side].charNo == 10) {
                    charNo = 13;
                } else {
                    charNo = 14;
                }
                MgSeqWinnerSet(charNo, -1, -1, -1);
                WipeColorSet(0, 0, 0);
                MgSeqModeDelaySet(8, 0x104);
                MgSeqModeNext();
            }
            break;
    }
    if (SYSX->introA == 0 && side != -1) {
        SYSX->timer20++;
        lerp = 320.0f * MathLerp(0, (float)SYSX->timer20 / 45.0f);
        if (side == 0) {
            SdCameraSplitSet(320.0f + lerp);
        } else {
            SdCameraSplitSet(320.0f - lerp);
        }
        if ((float)SYSX->timer20 > 45.0f) {
            SdCameraSplitSet(640.0f - 640.0f * (float)side);
            SYSX->timer20 = 0;
            SYSX->introA++;
        }
    }
    SdSeqUpdate();
}

void SdSeqWinner(s16 mode, s16 frameNo)
{
    if (SYSX->winner != -1 && SYSX->timer20 == winnerSoundDelayTbl[sys->machine[SYSX->winner].charNo]) {
        SdPlayerSoundPlay(&sys->machine[SYSX->winner], 5);
    }
    SYSX->timer20++;
    SdSeqUpdate();
}

void SdSeqFadeOut(s16 mode, s16 frameNo)
{
    if (SYSX->fx != -1) {
        HuAudFXStop(SYSX->fx);
        SYSX->fx = -1;
    }
    SdSeqUpdate();
}

void SdSeqClose(s16 mode, s16 frameNo)
{
    HuAudAUXSet(0, 1);
    SdFlagClose();
    SdRabbitClose();
    GameMesClose();
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
}

void SdSeqUpdate(void)
{
    s32 i;
    SdMachine *m;

    SdStageUpdate();
    for (i = 0; i < 2; i++) {
        if (MgSeqModeGet() >= 5 && MgSeqModeGet() <= 7 && SD_SYS_B70(sys) == 0) {
            SdSeqMachineUpdate(&sys->machine[i]);
        }
        if (MgSeqModeGet() >= 5 && MgSeqModeGet() < 7) {
            SdBulletUpdate(&sys->machine[i]);
        }
    }
    if (MgSeqModeGet() <= 7 && SD_SYS_B70(sys) == 0) {
        MachineColUpdate();
    }
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        if (MgSeqModeGet() <= 5) {
            MachineColSeparate(m);
        }
        if (MgSeqModeGet() <= 7 && SD_SYS_B70(sys) == 0) {
            SdStageMachineCol(m);
            Hu3DModelPosSetV(m->bodyMdl, &m->pos);
            Hu3DModelRotSetV(m->bodyMdl, &SDM_ROT(m));
            Hu3DModelPosSetV(m->shadowMdl, &m->pos);
            MachineCameraInit(m, 1);
            if (MgSeqModeGet() < 5) {
                PSMTXCopy(m->mtx, SDM_ROTMTX_PREV(m));
                SDM_POSNEXT(m) = m->pos;
                SDM_ROT_PREV(m) = SDM_ROT(m);
                SD_AT(m, float, 0x15C) = SDM_SPEED(m);
                {
                    Vec zero = { 0.0f, 0.0f, 0.0f };
                    Vec *zp = &zero;

                    SD_AT(m, Vec, 0xE8) = *zp;
                }
                SD_AT(m, Vec, 0xF8) = SD_AT(m, Vec, 0xE8);
            }
            PSVECSubtract(&m->pos, &SDM_POSNEXT(m), &m->vel);
        }
        if (MgSeqModeGet() > 1 && MgSeqModeGet() < 7) {
            MachineParticleUpdate(&sys->machine[i]);
        }
    }
    if (MgSeqModeGet() == 5) {
        PlayDamageSound();
    }
    SdVibrateUpdate();
    SdSprUpdate();
    SdFlagUpdate();
    SdRabbitUpdate();
    SdImpactUpdate();
}

void SdSeqMachineSet(SdMachine *m, s32 side, s32 tireNo, s32 bodyNo, s32 armorNo, s32 gunNo, s32 charNo)
{
    memset(m, 0, 0x3F8);
    m->unk0 = 1;
    m->side = side;
    SD_AT(m, s32, 0x350) = side;
    m->padNo = *(s32 *)((u8 *)sys + side * 4 + 0x40);
    m->tireNo = tireNo;
    m->bodyNo = bodyNo;
    m->armorNo = armorNo;
    m->gunNo = gunNo;
    m->charNo = charNo;
    SdMachineCreate(m);
    PSMTXIdentity(m->mtx);
    PSMTXCopy(m->mtx, SDM_ROTMTX_PREV(m));
}

#define SD_CLAMP8(v) ((v) > 8 ? 8 : ((v) < 1 ? 1 : (v)))
#define SD_CLAMP9(v) ((v) > 9 ? 9 : ((v) < 1 ? 1 : (v)))
#define SD_CLAMP10(v) ((v) > 10 ? 10 : ((v) < 1 ? 1 : (v)))

s32 SdSeqMachineUpdate(SdMachine *m)
{
    Vec rot;
    s32 ret;
    s16 mdlA;
    s16 mdlB;
    s32 i;
    s32 sec;

    ret = 0;
    PSMTXCopy(m->mtx, SDM_ROTMTX_PREV(m));
    SDM_POSNEXT(m) = m->pos;
    SDM_ROT_PREV(m) = SDM_ROT(m);
    SD_AT(m, float, 0x15C) = SDM_SPEED(m);
    SDM_ENGINE_POWER(m) = m->param[1];
    SDM_GEAR(m) = m->param[2];
    m->unk288 = m->param[0];
    if ((m->unk368 & 0x10) == 0) {
        if (m->state == 1) {
            SDM_GEAR(m) += 1;
            SDM_ENGINE_POWER(m) += 1;
        } else if (m->state == 2) {
            SDM_GEAR(m) += 2;
            SDM_ENGINE_POWER(m) += 2;
        }
    }
    if ((m->unk368 & 0x50) != 0x50) {
        if (m->state == 3) {
            m->unk288 -= 1;
            SDM_ENGINE_POWER(m) -= 1;
        } else if (m->state == 4) {
            m->unk288 -= 2;
            SDM_ENGINE_POWER(m) -= 2;
        }
    }
    if ((m->unk368 & 0x40) == 0 && m->state == 5 && m->unk0 == 1 && m->unk210 == 0) {
        Vec dir;

        dir = (Vec){ m->mtx[0][2], m->mtx[1][2], m->mtx[2][2] };
        PSVECScale(&dir, &dir, -1.0f);
        if (m->bodyNo == 10) {
            SdMachineDamage(m, dir, 2);
        } else {
            SdMachineDamage(m, dir, 4);
        }
    }
    SDM_ENGINE_POWER(m) = SD_CLAMP8(SDM_ENGINE_POWER(m));
    SDM_GEAR(m) = SD_CLAMP8(SDM_GEAR(m));
    m->unk288 = SD_CLAMP8(m->unk288);
    if (GwPlayerConf[m->side].type != 0 && SD_AT(m, s32, 0x2E8) == 0) {
        sec = SYSX->sec;
        if (sec >= 0x2D) {
            sec = 9;
        } else {
            sec = sec / 5;
        }
        m->unk288 = 10 - sec;
        SDM_GEAR(m) = sec;
        SDM_ENGINE_POWER(m) = sec;
        m->unk288 = SD_CLAMP8(m->unk288);
        SDM_ENGINE_POWER(m) = SD_CLAMP9(SDM_ENGINE_POWER(m));
        SDM_GEAR(m) = SD_CLAMP9(SDM_GEAR(m));
    }
    if (SD_AT(m, s32, 0x328) != 0) {
        if (SD_AT(m, s32, 0x328) == 1) {
            SDM_ENGINE_POWER(m) += 2;
            m->unk288 -= 1;
            SDM_GEAR(m) += 2;
            SDM_ENGINE_POWER(m) = SD_CLAMP10(SDM_ENGINE_POWER(m));
            SDM_GEAR(m) = SD_CLAMP10(SDM_GEAR(m));
            m->unk288 = SD_CLAMP10(m->unk288);
        } else {
            SDM_ENGINE_POWER(m) -= 2;
            m->unk288 += 1;
            SDM_GEAR(m) -= 2;
            SDM_ENGINE_POWER(m) = SD_CLAMP8(SDM_ENGINE_POWER(m));
            SDM_GEAR(m) = SD_CLAMP8(SDM_GEAR(m));
            m->unk288 = SD_CLAMP8(m->unk288);
        }
        SD_AT(m, s32, 0x32C) += 1;
        if (SD_AT(m, s32, 0x328) == 1) {
            mdlA = sys->impactMdl;
        } else {
            mdlA = sys->mdl1E8;
        }
        if (SD_AT(m, s32, 0x328) == 1) {
            mdlB = sys->mdl1E6;
        } else {
            mdlB = sys->mdl1EA;
        }
        if ((float)SD_AT(m, s32, 0x32C) < 540.0f) {
            Hu3DModelAttrReset(mdlA, 1);
            Hu3DModelAttrSet(mdlB, 1);
        } else {
            Hu3DModelAttrSet(mdlA, 1);
            Hu3DModelAttrReset(mdlB, 1);
        }
        if ((float)SD_AT(m, s32, 0x32C) == 60.0f) {
            Hu3DModelAttrSet(mdlA, 0x40000001);
        } else if ((float)SD_AT(m, s32, 0x32C) == 540.0f) {
            Hu3DModelAttrReset(mdlA, 0x40000001);
            Hu3DMotionTimeSet(mdlB, 0.0f);
        } else if ((float)SD_AT(m, s32, 0x32C) == 600.0f) {
            Hu3DModelAttrSet(sys->impactMdl, 1);
            Hu3DModelAttrSet(sys->mdl1E6, 1);
            Hu3DModelAttrSet(sys->mdl1E8, 1);
            Hu3DModelAttrSet(sys->mdl1EA, 1);
            SD_AT(m, s32, 0x32C) = SD_AT(m, s32, 0x328) = 0;
        }
        if (SD_AT(m, s32, 0x330) == 1) {
            Hu3DModelCameraSet(mdlA, sdCameraBitTbl[m->side]);
            Hu3DModelCameraSet(mdlB, sdCameraBitTbl[m->side]);
        } else {
            Hu3DModelCameraSet(mdlA, 3);
            Hu3DModelCameraSet(mdlB, 3);
        }
        MathMtxRotGet(m->mtx, &rot);
        Hu3DModelPosSetV(mdlA, &m->pos);
        Hu3DModelRotSetV(mdlA, &rot);
        Hu3DModelPosSetV(mdlB, &m->pos);
        Hu3DModelRotSetV(mdlB, &rot);
        MachineEffectUpdate(m);
    }
    if (m->bodyNo == 7) {
        if (SYSX->sec % 10 < 5) {
            MachineCameraBitSet(m, sdCameraBitTbl[m->side]);
            SD_AT(m, s32, 0x330) = 1;
        } else {
            MachineCameraBitSet(m, 3);
            SD_AT(m, s32, 0x330) = 0;
        }
    }
    switch (m->unk0) {
        case 0:
            break;
        case 1:
            MachineModeIdle(m);
            break;
        case 2:
            MachineModeDamage(m);
            break;
        case 3:
            MachineModeLaunch(m);
            break;
        case 4:
            MachineModeDie(m);
            break;
        case 5:
            MachineModeDie(m);
            break;
    }
    if (m->unk210 == 1) {
        SD_AT(m, s32, 0x214) += 1;
        if (SD_AT(m, s32, 0x214) % 2 != 0) {
            MachineDispSet(m, 1);
        } else {
            MachineDispSet(m, 0);
        }
        if (SD_AT(m, s32, 0x214) >= SDM_DAMAGE_TIMER(m)) {
            MachineDispSet(m, 1);
            m->unk210 = SD_AT(m, s32, 0x214) = 0;
        }
    }
    MachineMotionUpdate(m);
    SdMachineFxUpdate(m);
    if (m->hp == 1) {
        HuAudFXVolSet(m->unk3F0, 0x7F);
    } else {
        HuAudFXVolSet(m->unk3F0, 0);
    }
    if (MgSeqModeGet() > 5 && SYSX->unkB70 == 0) {
        MachineDispSet(m, 1);
        MachineScaleSet(m, (Vec){ 1.0f, 1.0f, 1.0f });
        for (i = 0; i < 4; i++) {
            if (m->tireMdl[i] != -1) {
                Hu3DMotionSpeedSet(m->tireMdl[i], 0.0f);
                Hu3DMotionShapeSpeedSet(m->tireMdl[i], 0.0f);
            }
        }
    }
    return ret;
}

void MachineParticleUpdate(SdMachine *m)
{
    if (MgSeqModeGet() <= 5) {
        if (m->bodyNo != 1 && m->bodyNo != 9 && m->bodyNo != 10) {
            if (SYSX->frame % 2 != 0) {
                MachineExhaustAdd(m);
            }
        } else {
            MachineExhaustAdd(m);
        }
        if (SYSX->frame % 2 != 0) {
            MachineTrackEffAdd(m);
        }
    }
    MachineExhaustUpdate(m);
    MachineTrackEffUpdate(m);
}

void MachineExhaustUpdate(SdMachine *m)
{
    HU3DPARTICLEDATA *d;
    s32 i;
    s32 j;
    HU3DPARTICLE *par;
    s32 isFlame;
    s32 limit;
    HU3DPARTICLE *parA = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLE *parB = Hu3DData[sys->effMdl[10]].hookData;

    if (m->bodyNo != 1 && m->bodyNo != 9 && m->bodyNo != 10) {
        isFlame = 0;
        par = parA;
        limit = 60;
    } else {
        isFlame = 1;
        par = parB;
        limit = 30;
    }
    for (i = 0; i < 30; i++) {
        d = &par->data[m->hookP[0].unk0];
        if (d[i].time != 0) {
            for (j = 0; j < m->hookNum; j++) {
                d = &par->data[m->hookP[j].unk0];
                d[i].pos.x += d[i].vel.x;
                d[i].pos.y += d[i].vel.y + d[i].accel.y;
                d[i].pos.z += d[i].vel.z;
                PSVECScale(&d[i].vel, &d[i].vel, 0.9f);
                if (m->bodyNo == 3) {
                    d[i].accel.y *= 1.02f;
                    d[i].scale *= 1.04f;
                    if (d[i].scale > 180.0f) {
                        d[i].scale = 180.0f;
                    }
                    d[i].color.a *= 0.9f;
                } else {
                    d[i].accel.y *= 1.01f;
                    if (m->bodyNo == 1 && j >= 2) {
                        d[i].scale *= 1.02f;
                    } else {
                        d[i].scale *= 1.01f;
                    }
                    if (d[i].scale > 128.0f) {
                        d[i].scale = 128.0f;
                    }
                    if (isFlame == 0) {
                        d[i].color.a *= 0.95f;
                    } else {
                        if (d[i].parManId <= 8) {
                            d[i].color.r = 0xFF - ((0xFF - particleColorTbl[m->bodyNo][0]) * d[i].parManId) / 8;
                            d[i].color.g = 0xFF - ((0xFF - particleColorTbl[m->bodyNo][1]) * d[i].parManId) / 8;
                            d[i].color.b = 0xFF - ((0xFF - particleColorTbl[m->bodyNo][2]) * d[i].parManId) / 8;
                        }
                        d[i].color.a *= 0.9f;
                    }
                }
                if (++d[i].parManId >= limit) {
                    d[i].time = d[i].parManId = 0;
                    d[i].scale = 0.0f;
                }
            }
        }
    }
}

void MachineExhaustAdd(SdMachine *m)
{
    Vec dir[4];
    Vec pos[4];
    HU3DPARTICLE *parA = Hu3DData[sys->effMdl[3]].hookData;
    s32 a;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *d;
    GXColor col;
    s32 isFlame;
    s32 i;
    s32 j;
    HU3DPARTICLE *parB = Hu3DData[sys->effMdl[10]].hookData;

    if (m->bodyNo != 1 && m->bodyNo != 9 && m->bodyNo != 10) {
        isFlame = 0;
        par = parA;
    } else {
        isFlame = 1;
        par = parB;
    }
    for (i = 0; i < m->hookNum; i++) {
        if (m->bodyNo == 3) {
            dir[i] = (Vec){ m->mtx[0][1], m->mtx[1][1], m->mtx[2][1] };
        } else {
            dir[i] = (Vec){ m->mtx[0][2], m->mtx[1][2], m->mtx[2][2] };
            PSVECScale(&dir[i], &dir[i], -1.0f);
        }
        pos[i] = m->hookP[i].pos;
        PSMTXMultVec(m->mtx, &pos[i], &pos[i]);
        PSVECAdd(&m->pos, &pos[i], &pos[i]);
    }
    for (i = 0; i < 30; i++) {
        d = &par->data[m->hookP[0].unk0];
        if (isFlame == 0) {
            col = *(GXColor *)particleColorTbl[m->bodyNo];
        } else {
            GXColor *cp;

            a = (s32)(0.2f * SDM_SPEED(m));
            {
            s32 aa = (a > 0xFF) ? 0xFF : ((a < 0) ? 0 : a);
            GXColor tmp = { 0xFF, 0xFF, 0xFF, 0x00 };
            tmp.a = aa;
            cp = &tmp;
            col = *cp;
            }
        }
        if (d[i].time == 0) {
            for (j = 0; j < m->hookNum; j++) {
                if (isFlame == 0) {
                    d = &par->data[m->hookP[j].unk0];
                } else {
                    d = &parB->data[m->hookP[j].unk0];
                }
                if (SD_AT(m, s32, 0x330) == 1) {
                    d[i].cameraBit = sdCameraBitTbl[m->side];
                } else {
                    d[i].cameraBit = 3;
                }
                d[i].time = 1;
                d[i].parManId = 0;
                d[i].vel = dir[j];
                if (m->bodyNo == 3) {
                    d[i].pos = (Vec){ (pos[j].x - 5.0f) + (float)(rand8() % 10), (pos[j].y - 5.0f) + (float)(rand8() % 10),
                                      (pos[j].z - 5.0f) + (float)(rand8() % 10) };
                    PSVECScale(&d[i].vel, &d[i].vel, 10.0f);
                    d[i].scale = 30.0f + (float)(rand8() % 40);
                    d[i].accel = (Vec){ 0.0f, 5.0f, 0.0f };
                } else if (isFlame == 0) {
                    d[i].pos = (Vec){ (pos[j].x - 2.0f) + (float)(rand8() % 5), (pos[j].y - 2.0f) + (float)(rand8() % 5),
                                      (pos[j].z - 2.0f) + (float)(rand8() % 5) };
                    d[i].scale = 30.0f + (float)(rand8() % 10);
                    d[i].accel = (Vec){ 0.0f, 3.0f, 0.0f };
                    PSVECScale(&d[i].vel, &d[i].vel, 5.0f);
                } else {
                    d[i].pos = (Vec){ pos[j].x, pos[j].y, pos[j].z };
                    if (m->bodyNo == 1 && j >= 2) {
                        d[i].scale = 60.0f;
                    } else {
                        d[i].scale = 30.0f;
                    }
                    d[i].accel = (Vec){ 0.0f, 0.0f, 0.0f };
                    PSVECScale(&d[i].vel, &d[i].vel, 0.0f);
                }
                d[i].color = col;
            }
            return;
        }
    }
}

void MachineTrackEffUpdate(SdMachine *m)
{
    s32 i;
    s32 j;
    HU3DPARTICLEDATA *d;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 30; j++) {
            d = ((SdMachineFx *)m->fxP)->track[i][j];
            if (d && d->time != 0) {
                d->pos.x = d->pos.x + d->vel.x;
                d->pos.y = d->pos.y + (d->vel.y + d->accel.y);
                d->pos.z = d->pos.z + d->vel.z;
                PSVECScale(&d->vel, &d->vel, 0.9f);
                if (d->parManId == 2) {
                        d->color.r *= 0.995f;
                        d->color.g *= 0.98f;
                        d->color.b *= 0.9f;
                        d->color.a *= 0.92f;
                        d->scale *= 1.01f;
                        d->accel.y *= 1.01f;
                        if (d->scale > 64.0f) {
                            d->scale = 64.0f;
                        }
                } else if (d->parManId == 4) {
                        if (d->time <= 30) {
                            d->scale *= 1.005f;
                        } else {
                            d->scale *= 0.95f;
                        }
                        d->accel.y *= 1.06f;
                        if (d->scale > 128.0f) {
                            d->scale = 128.0f;
                        }
                } else if (d->parManId == 6) {
                        d->color.a *= 0.9f;
                        if (d->time <= 30) {
                            d->scale *= 1.005f;
                        } else {
                            d->scale *= 0.95f;
                            if (d->pos.y < 0.0f) {
                                d->scale = 0.0f;
                                d->color.a = 0;
                            }
                        }
                        d->accel.y *= 1.06f;
                        if (d->scale > 128.0f) {
                            d->scale = 128.0f;
                        }
                } else {
                        d->color.a *= 0.95f;
                        if (d->parManId == 1) {
                            d->scale *= 1.02f;
                            d->accel.y *= 1.03f;
                        } else {
                            d->scale *= 1.04f;
                            d->accel.y *= 1.01f;
                        }
                        if (d->scale > 128.0f) {
                            d->scale = 128.0f;
                        }
                }
                if (++d->time >= 60) {
                    d->time = d->parManId = 0;
                    d->scale = 0.0f;
                    ((SdMachineFx *)m->fxP)->track[i][j] = NULL;
                }
            }
        }
    }
}

void MachineTrackEffAdd(SdMachine *m)
{
    Vec dirs[2];
    Vec pos2[2];
    GXColor col;
    float rot;
    float mag;
    float z;
    s32 i;
    HU3DPARTICLEDATA *d;
    s32 k;
    s32 s;
    s32 c;
    HU3DPARTICLE *parA = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLE *parB = Hu3DData[sys->effMdl[2]].hookData;
    HU3DPARTICLE *parC = Hu3DData[sys->effMdl[9]].hookData;
    HU3DPARTICLE *parD = Hu3DData[sys->effMdl[11]].hookData;

    if ((m->unk368 & 2) == 0) {
        mag = PSVECMag(&m->vel);
        if (!(mag < 1.0f)) {
            for (i = 0; i < 2; i++) {
                dirs[i] = (Vec){ m->mtx[0][2], m->mtx[1][2], m->mtx[2][2] };
                PSVECScale(&dirs[i], &dirs[i], -1.0f);
                if (SDMX(m)->fxType[i + 2] == 1 || SDMX(m)->fxType[i + 2] == 4) {
                    dirs[i].y += 0.25f * mag;
                } else if (SDMX(m)->fxType[i + 2] == 6) {
                    dirs[i].y += 0.25f * mag;
                }
                pos2[i] = SDMX(m)->fxPos[i + 2];
                pos2[i].y -= m->unk364;
            }
            for (i = 0; i < 2; i++) {
                if (SDMX(m)->fxOn[i + 2] != 0 && SDMX(m)->fxType[i + 2] != 5) {
                    if (SDMX(m)->fxType[i + 2] == 0 || SDMX(m)->fxType[i + 2] == 3) {
                        d = &parA->data[((s32 (*)[4])m->fxP)[i][0]];
                        if (SDMX(m)->fxType[i + 2] == 0) {
                            GXColor tmp = { 0xDA, 0xCB, 0x9E, 0x64 };
                            GXColor *tp = &tmp;

                            col = *tp;
                        } else {
                            GXColor tmp = { 0xDA, 0xCB, 0x80, 0x64 };
                            GXColor *tp = &tmp;

                            col = *tp;
                        }
                        rot = 0.0f;
                        z = 1.0f;
                    } else if (SDMX(m)->fxType[i + 2] == 4) {
                        d = &parB->data[((s32 (*)[4])m->fxP)[i][1]];
                        c = (rand8() % 64) + 0x80;
                        {
                        GXColor tmp = { 0x00, 0x00, 0x00, 0xFF };
                        GXColor *tp;

                        tmp.r = c;
                        tmp.g = c;
                        tmp.b = c;
                        tp = &tmp;
                        col = *tp;
                        }
                        rot = 0.017453292f * (4.0f * (float)(rand8() % 90));
                        z = -1.0f;
                    } else if (SDMX(m)->fxType[i + 2] == 6) {
                        d = &parD->data[((s32 (*)[4])m->fxP)[i][3]];
                        rot = 0.017453292f * (4.0f * (float)(rand8() % 90));
                        {
                        GXColor tmp = { 0xFF, 0xFF, 0xFF, 0xFF };
                        GXColor *tp = &tmp;

                        col = *tp;
                        }
                        rot = 0.017453292f * (4.0f * (float)(rand8() % 90));
                        z = -1.0f;
                    } else if (SDMX(m)->fxType[i + 2] == 1 || SDMX(m)->fxType[i + 2] == 2) {
                        d = &parC->data[((s32 (*)[4])m->fxP)[i][2]];
                        rot = 0.017453292f * (4.0f * (float)(rand8() % 90));
                        if (SDMX(m)->fxType[i + 2] == 1) {
                            GXColor tmp = { 0x00, 0x00, 0xFF, 0xFF };
                            GXColor *tp;

                            tmp.r = rand8() % 256;
                            tmp.g = (rand8() % 128) + 0x80;
                            tp = &tmp;
                            col = *tp;
                        } else {
                            GXColor tmp = { 0xFF, 0x00, 0x00, 0xFF };
                            GXColor *tp;

                            tmp.g = (rand8() % 192) + 0x40;
                            tmp.b = rand8() % 64;
                            tp = &tmp;
                            col = *tp;
                            if (col.g < col.b) {
                                col.b = col.g;
                            }
                        }
                        z = -1.0f;
                    }
                    for (k = 0; k < 30; k++) {
                        if (d[k].time == 0) {
                            for (s = 0; s < 30; s++) {
                                if (((SdMachineFx *)m->fxP)->track[i][s] == 0) {
                                    ((SdMachineFx *)m->fxP)->track[i][s] = &d[k];
                                    break;
                                }
                            }
                            if (s != 30) {
                                if (SD_AT(m, s32, 0x330) == 1) {
                                    d[k].cameraBit = sdCameraBitTbl[m->side];
                                } else {
                                    d[k].cameraBit = 3;
                                }
                                d[k].time = 1;
                                d[k].parManId = SDMX(m)->fxType[i + 2];
                                d[k].vel = dirs[i];
                                d[k].accel = (Vec){ 0.0f, z, 0.0f };
                                d[k].color = col;
                                d[k].zRot = rot;
                                if (d[k].parManId == 6) {
                                    PSVECScale(&d[k].vel, &d[k].vel, 0.5f);
                                    d[k].pos = (Vec){ (pos2[i].x - 20.0f) + (float)(rand8() % 40), pos2[i].y + (float)(rand8() % 20),
                                                      (pos2[i].z - 20.0f) + (float)(rand8() % 40) };
                                } else {
                                    PSVECScale(&d[k].vel, &d[k].vel, 2.5f);
                                    d[k].pos = (Vec){ (pos2[i].x - 20.0f) + (float)(rand8() % 40), pos2[i].y + (float)(rand8() % 20),
                                                      (pos2[i].z - 20.0f) + (float)(rand8() % 40) };
                                }
                                d[k].scale = (4.0f * mag) + (float)(rand8() % 20);
                            }
                        }
                    }
                }
            }
        }
    }
}

void MachineEffectUpdate(SdMachine *m)
{
    float t;
    float amt;

    if (!((float)SD_AT(m, s32, 0x32C) >= 21.0f)) {
        if ((float)SD_AT(m, s32, 0x32C) < 6.0f) {
            if (SD_AT(m, s32, 0x328) == 1) {
                amt = 1.0f + (0.1f * (float)SD_AT(m, s32, 0x32C)) / 6.0f;
            } else {
                amt = 1.0f - (0.1f * (float)SD_AT(m, s32, 0x32C)) / 6.0f;
            }
        } else if ((float)SD_AT(m, s32, 0x32C) < 9.0f) {
            amt = (double)SD_AT(m, s32, 0x32C) - 6.0;
            if (SD_AT(m, s32, 0x328) == 1) {
                amt = 1.1f - (0.1f * amt) / 3.0f;
            } else {
                amt = 0.9f + (0.1f * amt) / 3.0f;
            }
        } else if ((float)SD_AT(m, s32, 0x32C) < 15.0f) {
            amt = (float)SD_AT(m, s32, 0x32C) - 9.0f;
            if (SD_AT(m, s32, 0x328) == 1) {
                amt = 1.0f + (0.1f * amt) / 6.0f;
            } else {
                amt = 1.0f - (0.1f * amt) / 6.0f;
            }
        } else if ((float)SD_AT(m, s32, 0x32C) < 18.0f) {
            amt = (float)SD_AT(m, s32, 0x32C) - 15.0f;
            if (SD_AT(m, s32, 0x328) == 1) {
                amt = 1.1f - (0.1f * amt) / 3.0f;
            } else {
                amt = 0.9f + (0.1f * amt) / 3.0f;
            }
        } else {
            amt = 1.0f;
        }
        MachineScaleSet(m, (Vec){ amt, amt, amt });
    }
}

void MachineModeIdle(SdMachine *m)
{
    Mtx rot;
    Vec a;
    Vec b;
    Vec c;
    Vec rightCopy;
    Vec negRight;
    Vec fwdCopy;
    float radius;
    float dt;
    float stick;
    float stickAbs;
    float spin;
    s32 unused = 0;

    if (SYSX->timeUp == 0 && (sys->mode == 0 || SD_AT(m, s32, 0x210) == 0)) {
        if (GwPlayerConf[m->side].type != 0) {
            SdComMain(m);
        }
        SdGunUpdate(m);
        if (m->unk90 == 0) {
            if ((HuPadBtn[m->padNo] & 0x100) != 0) {
                UpdateEnginePitch(m, 1.0f);
            } else {
                UpdateEnginePitch(m, -1.0f);
            }
        }
        dt = SDM_SPEED(m) / 60.0f;
        stick = HuPadStkX[m->padNo];
        stickAbs = (stick < 0.0f) ? -stick : stick;
        if (stickAbs > 60.0f) {
            stickAbs = 60.0f;
        }
        {
            Vec fwd = { 0.0f, 0.0f, 0.0f };
            Vec *fp;

            fwd.x = m->mtx[0][2];
            fwd.y = m->mtx[1][2];
            fwd.z = m->mtx[2][2];
            fp = &fwd;
            fwdCopy = *fp;
        }
        {
            Vec right = { 0.0f, 0.0f, 0.0f };
            Vec *rp;

            right.x = m->mtx[0][0];
            right.y = m->mtx[1][0];
            right.z = m->mtx[2][0];
            rp = &right;
            rightCopy = *rp;
        }
        PSVECScale(&rightCopy, &negRight, -1.0f);
        if (0.0f == stick) {
            PSVECScale(&fwdCopy, &a, dt);
            PSVECAdd(&m->pos, &a, &m->pos);
            spin = 0.0f;
        } else if ((m->unk368 & 0xF) == 1 && 0.0f == dt && m->tireNo != 5) {
            if (stick > 0.0f) {
                spin = 0.005f * -(stickAbs * (float)(9 - m->unk288));
            } else {
                spin = 0.005f * (stickAbs * (float)(9 - m->unk288));
            }
            PSMTXRotRad(rot, 'y', 0.017453292f * spin);
            PSMTXConcat(m->mtx, rot, m->mtx);
        } else {
            spin = 100.0f + (50.0f * (float)m->unk288);
            radius = spin + ((2000.0f - spin) * (1.0f - (stickAbs / 60.0f)));
            PSVECScale(&rightCopy, &rightCopy, radius);
            PSVECScale(&negRight, &negRight, radius);
            spin = 3.141592653589793 * (2.0f * radius);
            spin = dt / spin;
            if (stick > 0.0f) {
                a = rightCopy;
                b = negRight;
                spin *= -360.0f;
            } else {
                a = negRight;
                b = rightCopy;
                spin *= 360.0f;
            }
            PSMTXRotRad(rot, 'y', 0.017453292f * spin);
            PSMTXMultVec(rot, &a, &c);
            PSVECAdd(&b, &m->pos, &b);
            PSVECAdd(&b, &c, &m->pos);
            PSMTXConcat(m->mtx, rot, m->mtx);
        }
        MathMtxRotGet(m->mtx, &SDM_ROT(m));
    }
}

void MachineMotionUpdate(SdMachine *m)
{
    float dt;
    float stick;
    float stickAbs;
    float k;
    s32 i;
    Vec rotOut;

    if (SYSX->timeUp == 0) {
        dt = SDM_SPEED(m) / 60.0f;
        if (m->unk0 == 1) {
            stick = HuPadStkX[m->padNo];
            stickAbs = (stick < 0.0f) ? -stick : stick;
            if (stickAbs > 60.0f) {
                stickAbs = 60.0f;
            }
        } else {
            stick = 0.0f;
            UpdateEnginePitch(m, -1.0f);
        }
        k = 3.141592653589793 * (2.0f * SD_AT(m, float, 0x360));
        k = dt / k;
        SD_AT(m, float, 0x180) = SD_AT(m, float, 0x180) + (360.0f * k);
        k = 3.141592653589793 * (2.0f * SD_AT(m, float, 0x364));
        k = dt / k;
        SD_AT(m, float, 0x198) = SD_AT(m, float, 0x198) + (360.0f * k);
        SD_AT(m, float, 0x184) = SD_AT(m, float, 0x184) + (0.1f * ((0.25f * -stick) - SD_AT(m, float, 0x184)));
        SD_AT(m, float, 0x19C) = -SD_AT(m, float, 0x184);
        SD_AT(m, float, 0x18C) = SD_AT(m, float, 0x198) = SD_AT(m, float, 0x1A4) = SD_AT(m, float, 0x180);
        SD_AT(m, float, 0x194) = SD_AT(m, float, 0x1A0) = SD_AT(m, float, 0x1AC) = SD_AT(m, float, 0x188);
        SD_AT(m, float, 0x190) = SD_AT(m, float, 0x184);
        SD_AT(m, float, 0x1A8) = SD_AT(m, float, 0x19C);
        if (m->bodyNo == 6 || m->bodyNo == 4 || m->bodyNo == 1 || m->bodyNo == 7 || m->bodyNo == 0) {
            Hu3DMotionSpeedSet(m->bodyMdl, 0.1f * dt);
            Hu3DMotionShapeSpeedSet(m->bodyMdl, 0.1f * dt);
        } else if (m->bodyNo == 3) {
            Hu3DMotionShapeSpeedSet(m->bodyMdl, 1.0f + (0.2f * dt));
        }
        for (i = 0; i < 4; i++) {
            if (m->tireMdl[i] != -1 && (m->unk368 & 0xF) != 2) {
                if ((m->unk368 & 0xF) != 1) {
                    MathMtxRotSet((Vec *)((u8 *)m + i * 0xC + 0x180), &rotOut, NULL);
                    SD_AT(m->tireObj[i], float, 0x28) = rotOut.x;
                    SD_AT(m->tireObj[i], float, 0x2C) = rotOut.y;
                    SD_AT(m->tireObj[i], float, 0x30) = rotOut.z;
                } else if (dt > 0.0f) {
                    Hu3DMotionShapeSpeedSet(m->tireMdl[i], 0.4f * dt);
                    Hu3DMotionSpeedSet(m->tireMdl[i], 0.4f * dt);
                } else if (m->tireNo != 5) {
                    if (stick > 0.0f) {
                        k = 0.01f * (stickAbs * (float)(9 - m->unk288));
                    } else {
                        k = -0.01f * (stickAbs * (float)(9 - m->unk288));
                    }
                    if (i % 2 != 0) {
                        k *= -1.0f;
                    }
                    Hu3DMotionShapeSpeedSet(m->tireMdl[i], k);
                    Hu3DMotionSpeedSet(m->tireMdl[i], k);
                }
            }
        }
    }
}

void MachineModeDamage(SdMachine *m)
{
    Vec dir;
    float spd;

    {
        Vec fwd = { 0.0f, 0.0f, 0.0f };
        Vec *fp;

        fwd.x = SDM_DAMAGE_MTX(m)[0][2];
        fwd.y = SDM_DAMAGE_MTX(m)[1][2];
        fwd.z = SDM_DAMAGE_MTX(m)[2][2];
        fp = &fwd;
        dir = *fp;
    }
    dir.y = 0.0f;
    switch (SDM_SUBMODE(m)) {
        case 0:
            PSMTXCopy(m->mtx, SD_AT(m, Mtx, 0x24C));
            SD_AT(m, float, 0x280) = 0.0f;
            SDM_SUBMODE(m)++;
            break;
        case 1:
            SDM_TIMER18(m)++;
            spd = 30.0f * MathLerp(5, (float)SDM_TIMER18(m) / 30.0f);
            spd = 8.333333f;
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, spd);
            PSVECAdd(&m->pos, &dir, &m->pos);
            SD_AT(m, Vec, 0xE8) = dir;
            spd = 50.0f * MathLerp(5, (float)SDM_TIMER18(m) / 30.0f);
            m->pos.y += spd - SD_AT(m, float, 0x280);
            if (spd > 0.0f) {
                SD_AT(m, float, 0x280) = spd;
            }
            if ((float)SDM_TIMER18(m) >= 30.0f) {
                SD_AT(m, float, 0x280) = 0.0f;
                SDM_SUBMODE(m)++;
                SDM_TIMER18(m) = 0;
            }
            break;
        case 2:
            SDM_TIMER18(m)++;
            spd = 8.333333f;
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, spd);
            PSVECAdd(&m->pos, &dir, &m->pos);
            spd = 5.0f * MathLerp(5, (float)SDM_TIMER18(m) / 15.0f);
            m->pos.y += spd - SD_AT(m, float, 0x280);
            if (spd > 0.0f) {
                SD_AT(m, float, 0x280) = spd;
            }
            if ((float)SDM_TIMER18(m) >= 15.0f) {
                SD_AT(m, float, 0x27C) = 0.0f;
                SDM_SUBMODE(m)++;
                SDM_TIMER18(m) = 0;
            }
            break;
        case 3:
            SDM_TIMER18(m)++;
            spd = 80.0f * MathLerp(1, (float)SDM_TIMER18(m) / 15.0f);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, spd - SD_AT(m, float, 0x27C));
            PSVECAdd(&m->pos, &dir, &m->pos);
            SD_AT(m, float, 0x27C) = spd;
            if ((float)SDM_TIMER18(m) >= 15.0f) {
                SD_AT(m, s32, 0x214) = SDM_SUBMODE(m) = SDM_TIMER18(m) = 0;
                if (m->hp > 0) {
                    SD_AT(m, s32, 0x210) = 1;
                    m->unk0 = 1;
                } else {
                    m->unk0 = 4;
                }
            }
            break;
    }
}

void MachineFireCreate(SdMachine *m)
{
    s16 *mdl = &SD_AT(m, s16, 0x314);
    HU3DPARTICLE *par1 = Hu3DData[mdl[0]].hookData;
    HU3DPARTICLE *par2 = Hu3DData[mdl[1]].hookData;
    HU3DPARTICLEDATA *data;
    s32 j;

    data = par1->data;
    for (j = 0; j < 20; j++) {
        if (data[j].time == 0) {
            data[j].time = 1;
            data[j].parManId = 0;
            {
                Vec pos = { 0.0f, 0.0f, 0.0f };
                Vec *pp;

                pos.x = (m->pos.x - 25.0f) + (float)(rand8() % 50);
                pos.y = m->pos.y;
                pos.z = (m->pos.z - 25.0f) + (float)(rand8() % 50);
                pp = &pos;
                data[j].pos = *pp;
            }
            data[j].scale = 100.0f + (float)(rand8() % 40);
            {
                Vec vel = { 0.0f, 1.0f, 0.0f };
                Vec *vp = &vel;

                data[j].vel = *vp;
            }
            {
                GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
                GXColor *cp = &col;

                data[j].color = *cp;
            }
            break;
        }
    }
    data = par2->data;
    for (j = 0; j < 20; j++) {
        if (data[j].time == 0) {
            data[j].time = 1;
            data[j].parManId = 0;
            {
                Vec pos = { 0.0f, 0.0f, 0.0f };
                Vec *pp;

                pos.x = (m->pos.x - 25.0f) + (float)(rand8() % 50);
                pos.y = m->pos.y;
                pos.z = (m->pos.z - 25.0f) + (float)(rand8() % 50);
                pp = &pos;
                data[j].pos = *pp;
            }
            data[j].scale = 100.0f + (float)(rand8() % 40);
            {
                Vec vel = { 0.0f, 1.0f, 0.0f };
                Vec *vp = &vel;

                data[j].vel = *vp;
            }
            {
                GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
                GXColor *cp = &col;

                data[j].color = *cp;
            }
            break;
        }
    }
}

void MachineFireHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    data = particleP->data;
    for (i = 0; i < 20; i++) {
        if (data[i].time != 0) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 1.01f);
            data[i].scale *= 1.04f;
            if (data[i].scale > 320.0f) {
                data[i].scale = 320.0f;
            }
            if (particleP->dataCnt == 0) {
                if (data[i].parManId < 30) {
                    data[i].color.r += 5;
                    data[i].color.g += 5;
                    data[i].color.b += 5;
                } else {
                    data[i].color.r -= 15;
                    data[i].color.g -= 15;
                    data[i].color.b -= 15;
                }
            } else {
                data[i].color.r *= 0.995f;
                data[i].color.g *= 0.98f;
                data[i].color.b *= 0.9f;
                data[i].color.a *= 0.92f;
                if (data[i].color.a < 2) {
                    data[i].scale = 0.0f;
                }
            }
            if (++data[i].parManId >= 40) {
                data[i].time = data[i].parManId = 0;
                data[i].scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(data, 0x550);
}

// VARS OK: flagged spot is a by-value Vec temp in the second launch block; the original gives each block's Vec temps
// their own stack slots (0x90 then 0x6c), ours reuses one slot. Values are fully rewritten before each use.
void MachineModeLaunch(SdMachine *m)
{
    Vec right;
    Vec fwd;
    Vec out;
    SdLaunchWork *w = (SdLaunchWork *)((u8 *)m + 0x314);
    s32 animIdx[2] = { 3, 5 };
    s32 blend[2] = { 2, 1 };
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    float len;
    float stickX;
    float stickY;
    s32 i;
    s32 k;

    if (GwPlayerConf[m->side].type != 0) {
        SdComMain(m);
    }
    switch (SDM_SUBMODE(m)) {
        case 0:
            for (i = 0; i < 2; i++) {
                w->mdl[i] = Hu3DParticleCreate(sys->effAnim[animIdx[i]], 0x14);
                par = Hu3DData[w->mdl[i]].hookData;
                par->dataCnt = i;
                data = par->data;
                Hu3DParticleColSet(w->mdl[i], 0xFF, 0xFF, 0xFF);
                Hu3DParticleBlendModeSet(w->mdl[i], blend[i]);
                Hu3DParticleHookSet(w->mdl[i], MachineFireHook);
                Hu3DModelLayerSet(w->mdl[i], 5);
                Hu3DModelPosSet(w->mdl[i], 0.0f, 0.0f, 0.0f);
                Hu3DParticleAnimModeSet(w->mdl[i], 0);
                for (k = 0; k < par->maxCnt; k++, data++) {
                    data->time = 0;
                    data->scale = 0.0f;
                    data->cameraBit = 3;
                }
            }
            w->cnt = 0;
            w->base = m->pos;
            SD_AT(m, s32, 0x16C) = 1;
            SDM_TIMER18(m) = 0;
            SDM_SUBMODE(m)++;
            break;
        case 1:
            len = 90.0f;
            if ((float)SDM_TIMER18(m) >= 0.5f * len) {
                SD_AT(m, s32, 0x16C) = 0;
                for (i = 0; i < 4; i++) {
                    m->unk170[i] = 1.0f;
                }
                if (m->unk90 == 0) {
                    SdVibrate(m->side, 1, 15);
                    HuAudFXPlayVolPan(m->side + 0x555, 0x7F, (s16)((m->side << 5) + 0x30));
                    w->base = m->pos;
                    SDM_TIMER18(m) = 0;
                    SDM_SUBMODE(m)++;
                    break;
                }
            }
            w->base.x = m->pos.x;
            w->base.z = m->pos.z;
            SDM_TIMER18(m)++;
            MathVecInterpolate(&out, w->base, w->base, 1500.0f, (float)SDM_TIMER18(m) / len);
            m->pos = out;
            SDM_POSNEXT(m) = m->pos;
            SDM_POSNEXT(m).x = m->pos.x = w->base.x;
            SDM_POSNEXT(m).z = m->pos.z = w->base.z;
            break;
        case 2:
            len = 30.0f;
            if ((float)SDM_TIMER18(m) >= 0.5f * len && m->unk90 == 0) {
                SdVibrate(m->side, 1, 5);
                HuAudFXPlayVolPan(m->side + 0x555, 0x5F, (s16)((m->side << 5) + 0x30));
                w->base = m->pos;
                SDM_TIMER18(m) = 0;
                SDM_SUBMODE(m)++;
            } else {
                w->base.x = m->pos.x;
                w->base.z = m->pos.z;
                SDM_TIMER18(m)++;
                MathVecInterpolate(&out, w->base, w->base, 50.0f, (float)SDM_TIMER18(m) / len);
                m->pos = out;
                SDM_POSNEXT(m) = m->pos;
                SDM_POSNEXT(m).x = m->pos.x = w->base.x;
                SDM_POSNEXT(m).z = m->pos.z = w->base.z;
            }
            break;
        case 3:
            len = 15.0f;
            if ((float)SDM_TIMER18(m) >= 0.5f * len && m->unk90 == 0) {
                HuAudFXPlayVolPan(m->side + 0x555, 0x3F, (s16)((m->side << 5) + 0x30));
                w->base = m->pos;
                SDM_TIMER18(m) = 0;
                SDM_SUBMODE(m)++;
            } else {
                w->base.x = m->pos.x;
                w->base.z = m->pos.z;
                SDM_TIMER18(m)++;
                MathVecInterpolate(&out, w->base, w->base, 25.0f, (float)SDM_TIMER18(m) / len);
                m->pos = out;
                SDM_POSNEXT(m) = m->pos;
                SDM_POSNEXT(m).x = m->pos.x = w->base.x;
                SDM_POSNEXT(m).z = m->pos.z = w->base.z;
            }
            break;
        case 4:
            SD_AT(m, s32, 0x214) = SDM_SUBMODE(m) = SDM_TIMER18(m) = 0;
            Hu3DModelKill(w->mdl[0]);
            Hu3DModelKill(w->mdl[1]);
            if (m->hp > 0) {
                SDM_MODE(m) = 1;
            } else {
                SDM_MODE(m) = 4;
            }
            return;
    }
    stickX = (float)HuPadStkX[m->padNo] / 56.0f;
    stickY = (float)HuPadStkY[m->padNo] / 56.0f;
    if (SYSX->timeUp != 0) {
        stickY = stickX = 0.0f;
    }
    right = (Vec){ m->mtx[0][0], m->mtx[1][0], m->mtx[2][0] };
    fwd = (Vec){ m->mtx[0][2], m->mtx[1][2], m->mtx[2][2] };
    PSVECScale(&right, &right, -8.0f * stickX);
    PSVECScale(&fwd, &fwd, 8.0f * stickY);
    PSVECAdd(&m->pos, &right, &m->pos);
    PSVECAdd(&m->pos, &fwd, &m->pos);
    w->cnt++;
    if (w->cnt % 2 == 0 && SDM_SUBMODE(m) == 1) {
        MachineFireCreate(m);
    }
}

void MachineModeDie(SdMachine *m)
{
    Vec rightCopy;
    Vec fwdCopy;

    {
        Vec right = { 0.0f, 0.0f, 0.0f };
        Vec *rp;

        right.x = SDM_DAMAGE_MTX(m)[0][0];
        right.y = SDM_DAMAGE_MTX(m)[1][0];
        right.z = SDM_DAMAGE_MTX(m)[2][0];
        rp = &right;
        rightCopy = *rp;
    }
    {
        Vec fwd = { 0.0f, 0.0f, 0.0f };
        Vec *fp;

        fwd.x = SDM_DAMAGE_MTX(m)[0][2];
        fwd.y = SDM_DAMAGE_MTX(m)[1][2];
        fwd.z = SDM_DAMAGE_MTX(m)[2][2];
        fp = &fwd;
        fwdCopy = *fp;
    }
    fwdCopy.y = 0.0f;
    switch (SDM_SUBMODE(m)) {
        case 0:
            UpdateEnginePitch(m, -1.0f);
            if (SDM_SPEED(m) < 0.001f) {
                SDM_SUBMODE(m)++;
            }
            break;
        case 1:
            SDM_SPEED(m) = 0.0f;
            break;
    }
}

void MachineColUpdate(void)
{
    SdMachine *a;
    SdMachine *b;
    Vec d;
    Vec rel;
    float dist;
    float push;

    a = &sys->machine[0];
    b = &sys->machine[1];
    PSVECSubtract(&a->pos, &b->pos, &d);
    d.y = 0.0f;
    dist = PSVECMag(&d);
    if (!(dist > (a->unk358 + b->unk358)) && !((a->pos.y - a->unk354) > (b->pos.y + b->unk35C))
        && !((b->pos.y - b->unk354) > (a->pos.y + a->unk35C))) {
        if (SD_AT(a, s32, 0x334) == 0) {
            if (SYSX->timeUp != 0 || SYSX->allDone != 0) {
                SD_AT(a, s32, 0x334) = SD_AT(b, s32, 0x334) = 1;
            }
            SdVibrate(a->side, 0, 5);
            SdVibrate(b->side, 0, 5);
            HuAudFXPlayVolPan(0x561, 0x7F, 0x40);
        }
        PSVECSubtract(&SDM_POSNEXT(a), &SDM_POSNEXT(b), &rel);
        push = PSVECMag(&rel);
        PSVECSubtract(&a->pos, &b->pos, &rel);
        push = push - PSVECMag(&rel);
        if (PSVECMag(&d) == 0.0f) {
            Vec def = { 1.0f, 1.0f, 1.0f };
            Vec *dp = &def;

            d = *dp;
        }
        PSVECNormalize(&d, &d);
        PSVECScale(&d, &d, 0.5f * ((a->unk358 + b->unk358) - dist));
        a->pos.x = a->pos.x + d.x;
        a->pos.z = a->pos.z + d.z;
        b->pos.x = b->pos.x - d.x;
        b->pos.z = b->pos.z - d.z;
        if (PSVECMag(&d) == 0.0f) {
            Vec def = { 1.0f, 1.0f, 1.0f };
            Vec *dp = &def;

            d = *dp;
        }
        PSVECNormalize(&d, &d);
        if (push < 5.0f) {
            push = 5.0f;
        }
        PSVECScale(&d, &d, 0.5f * push);
        {
            Vec t = { 0.0f, 0.0f, 0.0f };
            Vec *tp;

            t.x = d.x;
            t.z = d.z;
            tp = &t;
            SD_AT(a, Vec, 0xE8) = *tp;
        }
        {
            Vec t = { 0.0f, 0.0f, 0.0f };
            Vec *tp;

            t.x = -d.x;
            t.z = -d.z;
            tp = &t;
            SD_AT(b, Vec, 0xE8) = *tp;
        }
    }
}

void MachineColSeparate(SdMachine *m)
{
    Vec d;
    Mtx rot;
    float dAng;
    float scale;
    float p1;
    float p2;
    float p3;
    float absY;
    float dy;
    double angMove;
    s32 set;

    set = 0;
    if (SYSX->timeUp == 0 && m->unk0 != 4) {
        PSVECSubtract(&m->pos, &SDM_POSNEXT(m), &d);
        angMove = 180.0 * (atan2(SDM_ROTMTX_PREV(m)[0][2], SDM_ROTMTX_PREV(m)[2][2]) / 3.141592653589793);
        dAng = 180.0 * (atan2(m->mtx[0][2], m->mtx[2][2]) / 3.141592653589793) - angMove;
        if (dAng > 180.0f) {
            dAng -= 360.0f;
        }
        if (dAng < -180.0f) {
            dAng += 360.0f;
        }
        dy = d.y;
        if (!(m->unk368 & 0x10)) {
            if (!(m->unk368 & 0x20)) {
                scale = 1.0f;
            } else {
                scale = 0.5f;
            }
            if (m->state == 1) {
                SD_AT(m, float, 0x104) = 60.0f * scale;
                p1 = 1.0 + (0.25f * scale);
                p2 = 1.0f + (1.5f * scale);
                p3 = 0.087f;
                set = 1;
            } else if (m->state == 2) {
                SD_AT(m, float, 0x104) = 120.0f * scale;
                p1 = 1.0f + (0.5f * scale);
                p2 = 1.0f + (4.0f * scale);
                p3 = 0.087f;
                set = 1;
            }
        }
        if (set == 0) {
            SD_AT(m, float, 0x104) *= 0.95f;
            if (SD_AT(m, float, 0x104) < 10.0f) {
                SD_AT(m, float, 0x104) = 10.0f;
            }
            p1 = 1.0f;
            p2 = 0.2f;
            p3 = 0.19f;
        }
        PSVECScale(&SD_AT(m, Vec, 0xE8), &SD_AT(m, Vec, 0xE8), SD_AT(m, float, 0x104) - 1.0f);
        PSVECAdd(&SD_AT(m, Vec, 0xE8), &d, &SD_AT(m, Vec, 0xE8));
        SD_AT(m, float, 0xF4) = SD_AT(m, float, 0xF4) * (SD_AT(m, float, 0x104) - 1.0f);
        SD_AT(m, float, 0xF4) = SD_AT(m, float, 0xF4) + dAng;
        if (PSVECMag(&SD_AT(m, Vec, 0xF8))) {
            if (PSVECMag(&SD_AT(m, Vec, 0xF8)) == 0.0f) {
                Vec def = { 1.0f, 1.0f, 1.0f };
                Vec *dp = &def;

                SD_AT(m, Vec, 0xF8) = *dp;
            }
            PSVECNormalize(&SD_AT(m, Vec, 0xF8), &SD_AT(m, Vec, 0xF8));
            if (SD_AT(m, float, 0xFC) < 0.0f) {
                absY = -SD_AT(m, float, 0xFC);
            } else {
                absY = SD_AT(m, float, 0xFC);
            }
            if (absY > p3) {
                PSVECScale(&SD_AT(m, Vec, 0xF8), &SD_AT(m, Vec, 0xF8), p2);
                SD_AT(m, float, 0xFC) = 0.0f;
                PSVECAdd(&SD_AT(m, Vec, 0xE8), &SD_AT(m, Vec, 0xF8), &SD_AT(m, Vec, 0xE8));
            }
        }
        SD_AT(m, float, 0xF4) = SD_AT(m, float, 0xF4) / SD_AT(m, float, 0x104);
        PSVECScale(&SD_AT(m, Vec, 0xE8), &SD_AT(m, Vec, 0xE8), 1.0f / SD_AT(m, float, 0x104));
        SD_AT(m, float, 0xEC) = 0.0f;
        PSVECScale(&SD_AT(m, Vec, 0xE8), &d, p1);
        d.y = dy;
        PSVECAdd(&SDM_POSNEXT(m), &d, &m->pos);
        PSMTXRotRad(rot, 'y', 0.017453292f * SD_AT(m, float, 0xF4));
        PSMTXConcat(SDM_ROTMTX_PREV(m), rot, m->mtx);
        MathMtxRotGet(m->mtx, &SDM_ROT(m));
    }
}

s32 SdMachineDamage(SdMachine *m, Vec dir, s32 dmg)
{
    Mtx rotMtx;
    float ang;

    if (SD_AT(sys, s32, 0xB68) != 0) {
        return 0;
    }
    if (SDM_MODE(m) >= 2) {
        return 0;
    }
    if (SDM_MODE(m->enemy) >= 4) {
        return 0;
    }
    if (sys->mode == 1) {
        if (SdFlagDispTimerGet(0) >= 3 || SdFlagDispTimerGet(1) >= 3) {
            return 0;
        }
    } else if (sys->mode == 2 && (SdRabbitDispTimerGet(0) >= 3 || SdRabbitDispTimerGet(1) >= 3)) {
        return 0;
    }
    HuAudFXPlayVolPan(m->side + 0x55D, 0x7F, (m->side << 5) + 0x30);
    if (dmg <= 2) {
        SdVibrate(m->side, 0, 15);
    } else if (dmg <= 5) {
        SdVibrate(m->side, 1, 15);
    } else {
        SdVibrate(m->side, 2, 15);
    }
    dir.y = 0.0f;
    if (PSVECMag(&dir) == 0.0f) {
        Vec fallback = { 1.0f, 1.0f, 1.0f };
        Vec *p = &fallback;

        dir = *p;
    }
    PSVECNormalize(&dir, &dir);
    ang = 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * ang);
    PSMTXCopy(rotMtx, SDM_DAMAGE_MTX(m));
    if (sys->mode == 0) {
        if (m->enemy->hp > 0 && SDM_PENDING_DAMAGE(m) == 0) {
            SDM_PENDING_DAMAGE(m) = dmg;
        }
        SDM_DAMAGE_TIMER(m) = 240;
    } else {
        SDM_DAMAGE_TIMER(m) = 60.0f + (15.0f * (float)dmg);
    }
    SDM_MODE(m) = 2;
    if (m->state == 5 && sys->mode != 0) {
        SDM_MODE(m) = 3;
    }
    SDM_SUBMODE(m) = SDM_TIMER18(m) = 0;
    return 1;
}

void PlayDamageSound(void)
{
    SdMachine *m;
    s32 i;

    for (i = 0; i < 2; i++) {
        m = sys->machine + i;
        if (SDM_PENDING_DAMAGE(m) > 0) {
            m->hp -= SDM_PENDING_DAMAGE(m);
            SDM_PENDING_DAMAGE(m) = 0;
            if (m->hp > 0) {
                SdPlayerSoundPlay(m, 0);
            } else {
                m->hp = 0;
                HuAudFXPlayVolPan(m->side + 0x57B, 0x7F, (m->side << 5) + 0x30);
                SdPlayerSoundPlay(m, 1);
            }
        }
    }
}

void UpdateEnginePitch(SdMachine *m, float dt)
{
    float power;
    float pitch;
    float gearScale;
    Vec dir;

    power = 200.0f + (100.0f * (float)SDM_ENGINE_POWER(m));
    {
        Vec fwd = { 0.0f, 0.0f, 0.0f };
        Vec *fp;

        fwd.x = m->mtx[0][2];
        fwd.y = m->mtx[1][2];
        fwd.z = m->mtx[2][2];
        fp = &fwd;
        dir = *fp;
    }
    pitch = (dir.y > 0.5f) ? 0.5f : ((dir.y < -0.5f) ? -0.5f : dir.y);
    if (power < 0.0f) {
        pitch = 1.0f + (-pitch / 0.5f);
    }
    if (power > 0.0f) {
        if (m->unk39C & 1) {
            pitch = 1.0f;
        } else {
            pitch = 1.0f - ((0.5f * pitch) / 0.5f);
        }
    }
    pitch = (pitch > 2.0f) ? 2.0f : ((pitch < 0.5f) ? 0.5f : pitch);
    if (SDM_GEAR(m) == 10) {
        gearScale = 0.25f;
    } else if (SDM_GEAR(m) == 9) {
        gearScale = 0.5f;
    } else {
        gearScale = (float)(9 - SDM_GEAR(m));
    }
    SDM_SPEED(m) = SDM_SPEED(m) + (dt * (power / (30.0f * gearScale)));
    SDM_SPEED(m) = (SDM_SPEED(m) > power * pitch) ? power * pitch : ((SDM_SPEED(m) < 0.0f) ? 0.0f : SDM_SPEED(m));
    HuAudFXPitchSet(m->engineSe, (8191.0f * SDM_SPEED(m)) / 1500.0f);
}

void MachineDispSet(SdMachine *m, s32 disp)
{
    s32 i;

    if (disp == 0) {
        Hu3DModelAttrSet(m->shadowMdl, 1);
        Hu3DModelAttrSet(m->bodyMdl, 1);
        Hu3DModelAttrSet(m->gunMdl, 1);
        Hu3DModelAttrSet(m->charMdl, 1);
        for (i = 0; i < 4; i++) {
            if (m->tireMdl[i] != -1) {
                Hu3DModelAttrSet(m->tireMdl[i], 1);
            }
        }
        return;
    }
    Hu3DModelAttrReset(m->shadowMdl, 1);
    Hu3DModelAttrReset(m->bodyMdl, 1);
    Hu3DModelAttrReset(m->gunMdl, 1);
    Hu3DModelAttrReset(m->charMdl, 1);
    for (i = 0; i < 4; i++) {
        if (m->tireMdl[i] != -1) {
            Hu3DModelAttrReset(m->tireMdl[i], 1);
        }
    }
}

void MachineScaleSet(SdMachine *m, Vec scale)
{
    s32 i;

    Hu3DModelScaleSet(m->bodyMdl, scale.x, scale.y, scale.z);
    Hu3DModelScaleSet(m->gunMdl, scale.x, scale.y, scale.z);
    Hu3DModelScaleSet(m->charMdl, scale.x, scale.y, scale.z);
    for (i = 0; i < 4; i++) {
        if (m->tireMdl[i] != -1) {
            Hu3DModelScaleSet(m->tireMdl[i], scale.x, scale.y, scale.z);
        }
    }
}

void MachineCameraBitSet(SdMachine *m, s32 bit)
{
    s32 i;

    Hu3DModelCameraSet(m->bodyMdl, bit);
    Hu3DModelCameraSet(m->gunMdl, bit);
    Hu3DModelCameraSet(m->charMdl, bit);
    for (i = 0; i < 4; i++) {
        if (m->tireMdl[i] != -1) {
            Hu3DModelCameraSet(m->tireMdl[i], bit);
        }
    }
    Hu3DModelCameraSet(m->shadowMdl, bit);
}

void MachineCameraInit(SdMachine *m, s32 mode)
{
    SdCamera *cam;
    Vec camPos;
    Vec camTarget;
    Vec dirToTarget;
    Vec fwdCopy;
    float follow;

    cam = SD_CAM(SD_AT(m, s32, 0x350));
    if (cam->unk4 != 0) {
        cam->lockOn = 1;
        cam->lockDist = 1000.0f;
        MachineVelocityApply(m, &camPos, &camTarget);
        if (mode == 0) {
            CameraSetViewPos(SD_AT(m, s32, 0x350), camPos, (Vec){ 0.0f, 1.0f, 0.0f }, camTarget);
        } else {
            PSVECSubtract(&Hu3DCamera[SD_AT(m, s32, 0x350)].target, &Hu3DCamera[SD_AT(m, s32, 0x350)].pos, &dirToTarget);
            fwdCopy = (Vec){ m->mtx[0][2], m->mtx[1][2], m->mtx[2][2] };
            dirToTarget.y = fwdCopy.y = 0.0f;
            PSVECNormalize(&dirToTarget, &dirToTarget);
            PSVECNormalize(&fwdCopy, &fwdCopy);
            follow = PSVECDotProduct(&dirToTarget, &fwdCopy);
            follow = 0.25f + (0.75f * (1.0f - follow));
            SdCameraViewSet(SD_AT(m, s32, 0x350), camPos, (Vec){ 0.0f, 1.0f, 0.0f }, camTarget, follow);
        }
    }
}

void MachineVelocityApply(SdMachine *m, Vec *camPos, Vec *camTarget)
{
    SdCamera *cam;
    Vec dir;

    cam = SD_CAM(SD_AT(m, s32, 0x350));
    {
        Vec fwd = { 0.0f, 0.0f, 0.0f };
        Vec *fp;

        fwd.x = m->mtx[0][2];
        fwd.y = m->mtx[1][2];
        fwd.z = m->mtx[2][2];
        fp = &fwd;
        dir = *fp;
    }
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, -500.0f);
    dir.y += 350.0f;
    PSVECAdd(&m->pos, &dir, camPos);
    *camTarget = m->pos;
    camTarget->y += 300.0f;
}

void MachineViewUpdate(s32 idx, s32 mode, Vec a, Vec b, Vec out, float t)
{
    SdCamera *cam;
    Vec v1;
    Vec v2;
    Vec w;
    Mtx rot;
    float ang1;
    float ang2;
    float len1;
    float len2;
    float dAng;
    float dLen;

    cam = SD_CAM(idx);
    if (t >= 1.0f) {
        cam->pos = b;
        cam->curPos = cam->pos;
    } else {
        cam->unk4 = 0;
        PSVECSubtract(&a, &out, &v1);
        v1.y = 0.0f;
        len1 = PSVECMag(&v1);
        if (PSVECMag(&v1) == 0.0f) {
            Vec def = { 1.0f, 1.0f, 1.0f };
            Vec *dp = &def;

            v1 = *dp;
        }
        PSVECNormalize(&v1, &v1);
        ang1 = 180.0 * (atan2(v1.x, v1.z) / 3.141592653589793);
        PSVECSubtract(&b, &out, &v2);
        v2.y = 0.0f;
        len2 = PSVECMag(&v2);
        if (PSVECMag(&v2) == 0.0f) {
            Vec def = { 1.0f, 1.0f, 1.0f };
            Vec *dp = &def;

            v2 = *dp;
        }
        PSVECNormalize(&v2, &v2);
        ang2 = 180.0 * (atan2(v2.x, v2.z) / 3.141592653589793);
        dAng = ang2 - ang1;
        dLen = len2 - len1;
        if (mode == 1) {
            dAng *= -1.0f;
        }
        out.y = 0.0f;
        {
            Vec zero = { 0.0f, 0.0f, 0.0f };
            Vec *zp;

            zero.z = len1 + (dLen * t);
            zp = &zero;
            w = *zp;
        }
        PSMTXRotRad(rot, 'y', 0.017453292f * (ang1 + (dAng * t)));
        PSMTXMultVec(rot, &w, &w);
        PSVECAdd(&w, &out, &out);
        ang1 = b.y - a.y;
        out.y = a.y + (ang1 * t);
        cam->pos = out;
        cam->curPos = cam->pos;
    }
}

void MachinePosSet(SdMachine *m, Vec pos)
{
    SDM_POSNEXT(m) = pos;
    m->pos = SDM_POSNEXT(m);
    m->pos.y = m->pos.y + m->unk354;
    Hu3DModelPosSetV(m->bodyMdl, &m->pos);
}

void MachinePosInit(SdMachine *m)
{
    if (sys->stage == 7 || sys->stage == 6) {
        {
            Vec tmp;
            Vec v = { 0.0f, 300.0f, 0.0f };
            Vec *p;

            v.x = -1400.0f + (100.0f * (float)(m->side * 0x1C));
            v.z = -1400.0f + (100.0f * (float)(m->side * 0x1C));
            p = &v;
            tmp = *p;
            SDM_POSNEXT(m) = tmp;
            m->pos = SDM_POSNEXT(m);
            m->pos.y += m->unk354;
            Hu3DModelPosSetV(m->bodyMdl, &m->pos);
        }
    } else if (sys->stage == 5) {
        {
            Vec tmp;
            Vec v = { 0.0f, 300.0f, 0.0f };
            Vec *p;

            v.x = -1900.0f + (100.0f * (float)(m->side * 0x26));
            v.z = -1400.0f + (100.0f * (float)(m->side * 0x1C));
            p = &v;
            tmp = *p;
            SDM_POSNEXT(m) = tmp;
            m->pos = SDM_POSNEXT(m);
            m->pos.y += m->unk354;
            Hu3DModelPosSetV(m->bodyMdl, &m->pos);
        }
    } else if (sys->stage == 3) {
        if (m->tireNo == 9) {
            {
                Vec tmp;
                Vec v = { 0.0f, 300.0f, 0.0f };
                Vec *p;

                v.x = -1904.9999f + (100.0f * (38.1f * (float)m->side));
                v.z = -1900.0f + (100.0f * (float)(m->side * 0x26));
                p = &v;
                tmp = *p;
                SDM_POSNEXT(m) = tmp;
                m->pos = SDM_POSNEXT(m);
                m->pos.y += m->unk354;
                Hu3DModelPosSetV(m->bodyMdl, &m->pos);
            }
        } else {
            {
                Vec tmp;
                Vec v = { 0.0f, 300.0f, 0.0f };
                Vec *p;

                v.x = -1900.0f + (100.0f * (float)(m->side * 0x26));
                v.z = -1900.0f + (100.0f * (float)(m->side * 0x26));
                p = &v;
                tmp = *p;
                SDM_POSNEXT(m) = tmp;
                m->pos = SDM_POSNEXT(m);
                m->pos.y += m->unk354;
                Hu3DModelPosSetV(m->bodyMdl, &m->pos);
            }
        }
    } else {
        {
            Vec tmp;
            Vec v = { 0.0f, 300.0f, 0.0f };
            Vec *p;

            v.x = -1900.0f + (100.0f * (float)(m->side * 0x26));
            v.z = -1900.0f + (100.0f * (float)(m->side * 0x26));
            p = &v;
            tmp = *p;
            SDM_POSNEXT(m) = tmp;
            m->pos = SDM_POSNEXT(m);
            m->pos.y += m->unk354;
            Hu3DModelPosSetV(m->bodyMdl, &m->pos);
        }
    }
    {
        Vec rot = { 0.0f, 0.0f, 0.0f };
        Vec *rp;

        rot.y = 90.0f + (180.0f * (float)m->side);
        rp = &rot;
        MachineRotSet(m, *rp);
    }
}

void MachineRotSet(SdMachine *m, Vec rot)
{
    MathMtxRotSet(&rot, &SDM_ROT(m), SDM_ROTMTX(m));
    Hu3DModelRotSetV(m->bodyMdl, &SDM_ROT(m));
    PSMTXCopy(SDM_ROTMTX(m), SDM_ROTMTX_PREV(m));
    SDM_ROT_PREV(m) = SDM_ROT(m);
}

void MachineRotApply(SdMachine *m, Vec *rot)
{
    Mtx tmp;

    PSMTXRotRad(tmp, 'y', 0.017453292f * rot->y);
    PSMTXConcat(SDM_ROTMTX(m), tmp, SDM_ROTMTX(m));
    PSMTXRotRad(tmp, 'x', 0.017453292f * rot->x);
    PSMTXConcat(SDM_ROTMTX(m), tmp, SDM_ROTMTX(m));
    PSMTXRotRad(tmp, 'z', 0.017453292f * rot->z);
    PSMTXConcat(SDM_ROTMTX(m), tmp, SDM_ROTMTX(m));
    MathMtxRotGet(SDM_ROTMTX(m), &SDM_ROT(m));
    Hu3DModelRotSetV(m->bodyMdl, &SDM_ROT(m));
    PSMTXCopy(SDM_ROTMTX(m), SDM_ROTMTX_PREV(m));
    SDM_ROT_PREV(m) = SDM_ROT(m);
}

void MachineRotAngleSet(SdMachine *m, Vec *rot)
{
    MathMtxRotSet(rot, &SDM_ROT(m), NULL);
    Hu3DModelRotSetV(m->bodyMdl, &SDM_ROT(m));
    SDM_ROT_PREV(m) = SDM_ROT(m);
}

void MachineRotAngleApply(SdMachine *m, Vec *rot)
{
    Mtx res;
    Mtx tmp;

    PSMTXIdentity(res);
    PSMTXRotRad(tmp, 'y', 0.017453292f * rot->y);
    PSMTXConcat(res, tmp, res);
    PSMTXRotRad(tmp, 'x', 0.017453292f * rot->x);
    PSMTXConcat(res, tmp, res);
    PSMTXRotRad(tmp, 'z', 0.017453292f * rot->z);
    PSMTXConcat(res, tmp, res);
    PSMTXConcat(res, SDM_ROTMTX(m), res);
    MathMtxRotGet(res, &SDM_ROT(m));
    Hu3DModelRotSetV(m->bodyMdl, &SDM_ROT(m));
    SDM_ROT_PREV(m) = SDM_ROT(m);
}

void SdCharInit(SdMachine *m1, SdMachine *m2)
{
    s32 i;
    SdMachine *m;
    u32 dataNum;
    void *motData;

    for (i = 0; i < 2; i++) {
        m = (i == 0) ? m1 : m2;
        if (m->charNo < 10) {
            dataNum = charDataDirTbl[m->charNo][3];
        } else if (m->charNo == 10) {
            dataNum = 0xBC0085;
        } else {
            dataNum = 0xBC0088;
        }
        SD_AT(m, s16, 0x3B0) = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        motData = (i == 0) ? HuDataSelHeapReadNum(p1MotFileTbl[m->charNo], 0x10000000, HEAP_MODEL)
                           : HuDataSelHeapReadNum(p2MotFileTbl[m->charNo], 0x10000000, HEAP_MODEL);
        SD_AT(m, s16, 0x3B2) = Hu3DJointMotion(SD_AT(m, s16, 0x3B0), motData);
        Hu3DMotionSet(SD_AT(m, s16, 0x3B0), SD_AT(m, s16, 0x3B2));
        Hu3DMotionTimeSet(SD_AT(m, s16, 0x3B0), 1.0f);
        Hu3DModelShadowSet(SD_AT(m, s16, 0x3B0));
    }
}

void SdCameraCreate(void)
{
    s32 i;
    SdCamera *cam;

    for (i = 0; i < 2; i++) {
        cam = SD_CAM(i);
        cam->camBit = sdCameraBitTbl[i];
        {
            Vec upInit = { 0.0f, 1.0f, 0.0f };
            Vec *p = &upInit;

            cam->up = *p;
        }
        {
            Vec posInit = { 0.0f, 0.0f, 2000.0f };
            Vec *p = &posInit;

            cam->pos = *p;
        }
        {
            Vec targetInit = { 0.0f, 0.0f, 500.0f };
            Vec *p = &targetInit;

            cam->curPos = *p;
        }
        cam->follow = 0.1f;
        Hu3DCameraCreate(sdCameraBitTbl[i]);
        Hu3DCameraPosSetV(sdCameraBitTbl[i], &cam->curPos, &cam->up, &cam->curTarget);
    }
    Hu3DCameraViewportSet(sdCameraBitTbl[0], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(sdCameraBitTbl[0], 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(sdCameraBitTbl[0], 60.0f, 20.0f, 35000.0f, 1.2f);
    Hu3DCameraViewportSet(sdCameraBitTbl[1], 640.0f, 0.0f, 32.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(sdCameraBitTbl[1], 640, 0, 32, 480);
    Hu3DCameraPerspectiveSet(sdCameraBitTbl[1], 60.0f, 20.0f, 35000.0f, 0.060000002f);
}

void SdCameraSplitSet(float x)
{
    float vpX;
    float vpW;

    vpX = 0.0f;
    vpW = x;
    if (vpW < 32.0f) {
        vpW = 32.0f;
        vpX = x - 32.0f;
    }
    Hu3DCameraViewportSet(sdCameraBitTbl[0], vpX, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(sdCameraBitTbl[0], 0, 0, (u32)x, 480);
    Hu3DCameraPerspectiveSet(sdCameraBitTbl[0], 60.0f, 20.0f, 35000.0f, 1.2f * (vpW / 640.0f));
    vpW = 640.0f - x;
    if (vpW < 32.0f) {
        vpW = 32.0f;
    }
    Hu3DCameraViewportSet(sdCameraBitTbl[1], x, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(sdCameraBitTbl[1], (u32)x, 0, (u32)vpW, 480);
    Hu3DCameraPerspectiveSet(sdCameraBitTbl[1], 60.0f, 20.0f, 35000.0f, 1.2f * (vpW / 640.0f));
    espPosSet(SD_AT(sys, s16, 0xB52), 0.9f * x, 240.0f);
}

void SdCameraUpdate(OMOBJ *obj)
{
    s32 i;
    SdCamera *cam;
    Vec posDelta;
    Vec tgtDelta;
    Vec lockDir;
    Vec pos;
    Vec dir;
    float angAfter;
    float angBefore;
    float edge;

    for (i = 0; i < 2; i++) {
        PSVECSubtract(&Hu3DCamera[i].target, &Hu3DCamera[i].pos, &dir);
        PSVECNormalize(&dir, &dir);
        angBefore = 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
        cam = SD_CAM(i);
        PSVECSubtract(&cam->pos, &cam->curPos, &posDelta);
        PSVECSubtract(&cam->target, &cam->curTarget, &tgtDelta);
        PSVECScale(&posDelta, &posDelta, cam->follow);
        PSVECScale(&tgtDelta, &tgtDelta, cam->follow);
        PSVECAdd(&cam->curPos, &posDelta, &cam->curPos);
        PSVECAdd(&cam->curTarget, &tgtDelta, &cam->curTarget);
        pos = cam->curPos;
        edge = SdStageEdgeDistRadiusGet(pos, 500.0f);
        if (edge < 0.0f) {
            edge = 0.0f;
        }
        if (edge < 1500.0f) {
            edge = (1500.0f - edge) / 1500.0f;
            pos.y = pos.y + (cameraYOfsTbl[sys->stage] * MathLerp(0, edge));
        }
        if (cam->lockOn != 0) {
            PSVECSubtract(&pos, &cam->curTarget, &lockDir);
            PSVECNormalize(&lockDir, &lockDir);
            PSVECScale(&lockDir, &lockDir, cam->lockDist);
            PSVECAdd(&lockDir, &cam->curTarget, &pos);
        }
        Hu3DCameraPosSetV(cam->camBit, &pos, &cam->up, &cam->curTarget);
        PSVECSubtract(&Hu3DCamera[i].target, &Hu3DCamera[i].pos, &dir);
        PSVECNormalize(&dir, &dir);
        angAfter = 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
        SdStageBackRotYSet(i, angAfter, angBefore);
        if (cam->vibe > 0.0f) {
            edge = (rand8() % 2) ? -1.0f : 1.0f;
            Hu3DCamera[i].pos.x += cam->vibe * edge MUL_SHAKE;
            Hu3DCamera[i].target.x += cam->vibe * edge MUL_SHAKE;
            edge = (rand8() % 2) ? -1.0f : 1.0f;
            Hu3DCamera[i].pos.y += cam->vibe * edge MUL_SHAKE;
            Hu3DCamera[i].target.y += cam->vibe * edge MUL_SHAKE;
            edge = (rand8() % 2) ? -1.0f : 1.0f;
            Hu3DCamera[i].pos.z += cam->vibe * edge MUL_SHAKE;
            Hu3DCamera[i].target.z += cam->vibe * edge MUL_SHAKE;
            cam->vibe *= 0.9f;
        }
    }
    if (sys->stage == 2) {
        Hu3DCamera[2] = Hu3DCamera[0];
        Hu3DCamera[3] = Hu3DCamera[1];
    }
}

void SdSinLerp(Vec *dst, Vec *a, Vec *b, float t)
{
    Vec res;
    float s;

    if (1.0f < t) {
        t = 1.0f;
    }
    s = sin(SD_RAD(90.0f * t)) * sin(SD_RAD(90.0f * t));
    res.x = a->x + (s * (b->x - a->x));
    res.y = a->y + (s * (b->y - a->y));
    res.z = a->z + (s * (b->z - a->z));
    *dst = res;
}

void CameraSetViewPos(s32 idx, Vec pos, Vec up, Vec target)
{
    SdCamera *cam = SD_CAM(idx);

    cam->up = up;
    cam->beginPos = pos;
    cam->curPos = cam->beginPos;
    cam->pos = cam->curPos;
    cam->beginTarget = target;
    cam->curTarget = cam->beginTarget;
    cam->target = cam->curTarget;
}

void SdCameraViewSet(s32 idx, Vec pos, Vec up, Vec target, float follow)
{
    SdCamera *cam = SD_CAM(idx);

    cam->up = up;
    cam->pos = pos;
    cam->target = target;
    cam->follow = follow;
}

void SdCameraViewBeginSet(s32 idx, Vec pos, Vec up, Vec target)
{
    SdCamera *cam = SD_CAM(idx);

    cam->up = up;
    cam->beginPos = pos;
    cam->beginTarget = target;
}

void SdCameraViewEndSet(s32 idx, Vec pos, Vec up, Vec target)
{
    SdCamera *cam = SD_CAM(idx);

    cam->up = up;
    cam->endPos = pos;
    cam->endTarget = target;
    cam->t = 0.0f;
}

void SdCameraViewSpeedSet(s32 idx, float speed)
{
    SdCamera *cam = SD_CAM(idx);

    cam->t = speed;
}

s32 SdCameraViewUpdate(s32 idx, Vec *up, float time)
{
    Vec pos;
    Vec target;
    Vec posNow;
    Vec targetNow;
    SdCamera *cam;
    float t1;
    float t2;
    float s1;
    float s2;

    cam = SD_CAM(idx);
    cam->t = cam->t + (1.0f / time);
    t1 = cam->t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    s1 = sin(SD_RAD(90.0f * t1)) * sin(SD_RAD(90.0f * t1));
    posNow.x = cam->beginPos.x + (s1 * (cam->endPos.x - cam->beginPos.x));
    posNow.y = cam->beginPos.y + (s1 * (cam->endPos.y - cam->beginPos.y));
    posNow.z = cam->beginPos.z + (s1 * (cam->endPos.z - cam->beginPos.z));
    pos = posNow;
    t2 = cam->t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = sin(SD_RAD(90.0f * t2)) * sin(SD_RAD(90.0f * t2));
    targetNow.x = cam->beginTarget.x + (s2 * (cam->endTarget.x - cam->beginTarget.x));
    targetNow.y = cam->beginTarget.y + (s2 * (cam->endTarget.y - cam->beginTarget.y));
    targetNow.z = cam->beginTarget.z + (s2 * (cam->endTarget.z - cam->beginTarget.z));
    target = targetNow;
    cam->up = *up;
    cam->curPos = pos;
    cam->pos = cam->curPos;
    cam->curTarget = target;
    cam->target = cam->curTarget;
    if (1.0f <= cam->t) {
        return 1;
    }
    return 0;
}

void SdVibrate(s32 side, s32 type, s32 power)
{
    s32 doIt = 0;

    if (GwPlayerConf[side].type == 0) {
        if (SD_VIBE(side).type < type) {
            doIt = 1;
        } else if (SD_VIBE(side).type == type && SD_VIBE(side).timer < power) {
            doIt = 1;
        }
        if (doIt) {
            if (type == 0) {
                omVibrate(sys->machine[side].side, power, 6, 6);
            } else if (type == 1) {
                omVibrate(sys->machine[side].side, power, 4, 2);
            } else if (type == 2) {
                omVibrate(sys->machine[side].side, power, 12, 0);
            }
            SD_VIBE(side).type = type;
            SD_VIBE(side).timer = power;
        }
    }
}

void SdVibrateUpdate(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (--SD_VIBE(i).timer < 0) {
            SD_VIBE(i).timer = 0;
            SD_VIBE(i).type = -1;
        }
    }
}


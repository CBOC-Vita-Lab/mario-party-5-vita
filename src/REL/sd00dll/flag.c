#define _MATH_H

#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"

#include <string.h>

#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"
#ifdef TARGET_PC
#include "port/ws_overrides.h"
/* 16:9: the left hearts and the flags keep to their screen edge however many are left, the right hearts to the divider and the timer beside them; the radar and all that moves on it stay in the middle */
#define SD_WS(espId, anchor) espWsSet((espId), (anchor))
#else
#define SD_WS(espId, anchor)
#endif

double sin(double x);

// TODO(shared header): SdSys has no fields for sys + 0xB5C / 0xB70 (owned by sd00.c).
#define SD_SYS_B5C(s) (*(s32 *)((u8 *)(s) + 0xB5C))
#define SD_SYS_B70(s) (*(s32 *)((u8 *)(s) + 0xB70))

typedef struct SdFlagWork_s { // size 0x28
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 count[2]; // flags held per side (also used as display timer)
    /* 0x1C */ s16 spr[2][3];
} SdFlagWork;

typedef struct SdFlagMode_s { // size 0xC
    /* 0x0 */ s32 mode;
    /* 0x4 */ s32 sprMode;
    /* 0x8 */ s32 unk8;
} SdFlagMode;

void SdFlagInit(void);
void SdFlagUpdate(void);
void SdFlagClose(void);
void SdFlagRotUpdate(void);
s32 SdFlagPosSet(SdFlagWork *work);
static s32 FlagNextPosGet(Vec *pos);
static s32 FlagPickupCheck(void);
void SdFlagSprUpdate(SdFlagWork *work);
static void FlagRippleInit(void);
static void FlagRippleUpdate(void);
void SdFlagPosGet(Vec *dst);
s32 SdFlagCheck(void);
s32 SdFlagDispTimerGet(s32 side);
void SdFlagSprDispOff(void);

static s32 flagRippleTimer;
static HSFBUFFER *flag2Vtx;
static HSFBUFFER *flag1Vtx;
static s32 flagRespawnTimer;
static float flagScale;
static float flagRotY;
static SdFlagMode flagMode;
static SdFlagWork flagWork;

void SdFlagInit(void)
{
    s32 i;
    s32 j;

    if (sys->mode == 1) {

        flagMode.mode = 0;
        flagMode.sprMode = 0;
        flagMode.unk8 = 0;
        flagWork.model = -1;
        for (i = 0; i < 2; i++) {
            flagWork.count[i] = 0;
            for (j = 0; j < 3; j++) {
                flagWork.spr[i][j] = -1;
            }
        }
        {
            Vec zero = { 0.0f, 0.0f, 0.0f };
            Vec *zp = &zero;

            flagWork.pos = *zp;
        }
        flagRespawnTimer = 0;
    }
}

void SdFlagUpdate(void)
{
    if (sys->mode == 1 && MgSeqModeGet() >= 5) {
        switch (flagMode.mode) {
            case 0:
                if (flagWork.model == -1) {
                    flagWork.model = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC0068, 0x10000000, HEAP_MODEL));
                    Hu3DModelCameraSet(flagWork.model, 3);
                    Hu3DModelAttrSet(flagWork.model, 1);
                    Hu3DModelAttrSet(flagWork.model, 0x40000001);
                    FlagRippleInit();
                }
                if (SdFlagPosSet(&flagWork)) {
                    flagMode.mode = 0xA;
                    flagRotY = 0.0f;
                    flagScale = 0.0f;
                    Hu3DModelScaleSet(flagWork.model, flagScale, flagScale, flagScale);
                    Hu3DModelAttrReset(flagWork.model, 1);
                }
                break;
            case 1:
                if (FlagPickupCheck()) {
                    flagMode.mode = 0xB;
                }
                break;
            case 2:
                Hu3DModelAttrSet(flagWork.model, 1);
                if (flagWork.count[0] == 3 || flagWork.count[1] == 3) {
                    flagMode.mode = 99;
                } else {
                    flagMode.mode++;
                }
                break;
            case 3:
                if (SdFlagPosSet(&flagWork)) {
                    flagMode.mode = 0xA;
                    Hu3DModelAttrReset(flagWork.model, 1);
                    flagRotY = 0.0f;
                }
                break;
            case 0xA:
                flagScale += 0.05f;
                if (flagScale > 1.0f) {
                    flagScale = 1.0f;
                }
                Hu3DModelScaleSet(flagWork.model, flagScale, flagScale, flagScale);
                if (flagScale == 1.0f) {
                    flagMode.mode = 1;
                }
                break;
            case 0xB:
                flagScale -= 0.05f;
                if (flagScale < 0.0f) {
                    flagScale = 0.0f;
                }
                Hu3DModelScaleSet(flagWork.model, flagScale, flagScale, flagScale);
                if (flagScale == 0.0f) {
                    flagMode.mode = 2;
                }
                break;
            case 99:
                break;
        }
        SdFlagSprUpdate(&flagWork);
        FlagRippleUpdate();
    }
}

void SdFlagClose(void)
{
    s32 i;
    s32 j;

    if (sys->mode == 1) {
        if (flagWork.model != -1) {
            Hu3DModelKill(flagWork.model);
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (flagWork.spr[i][j] != -1) {
                    espKill(flagWork.spr[i][j]);
                }
            }
        }
    }
}

void SdFlagRotUpdate(void)
{
    float rot;

    Hu3DModelRotSet(flagWork.model, 0.0f, flagRotY, 0.0f);
    if (flagRotY < 358.0f) {
        rot = 2.0f + flagRotY;
    } else {
        rot = 0.0f;
    }
    flagRotY = rot;
}

s32 SdFlagPosSet(SdFlagWork *work)
{
    Vec cand;
    s32 ret;

    ret = 0;
    cand = work->pos;
    if (FlagNextPosGet(&cand)) {
        cand.y = SdStageDistCalc(cand);
        if (cand.y != -10000.0f && SdStageRadiusCalc() < cand.y) {
            work->pos = cand;
            Hu3DModelPosSetV(work->model, &work->pos);
            ret = 1;
        }
    }
    return ret;
}

static s32 FlagNextPosGet(Vec *out)
{
    s32 found;
    SdMachine *m0;
    SdMachine *m1;
    Vec p0;
    Vec p1;
    Vec cand;
    Vec diff;
    float midX;
    float midZ;
    float slope;
    float minDist;
    float maxDist;
    float dist;
    s32 r;

    found = 0;
    m0 = &sys->machine[0];
    m1 = &sys->machine[1];
    p0 = m0->pos;
    p1 = m1->pos;
    cand = *out;
    p0.y = p1.y = cand.y = 0.0f;
    if (p0.x != p1.x && p0.z != p1.z) {
        midX = (p0.x + p1.x) / 2.0f;
        midZ = (p0.z + p1.z) / 2.0f;
        slope = (p0.z - p1.z) / (p0.x - p1.x);
        cand.x = (float)frandmod(15000);
        cand.z = midZ + (-(1.0f / slope) * (cand.x - midX));
        r = frandmod(100);
        if (r < 5) {
            minDist = 500.0f;
            maxDist = 1000.0f;
        } else if (r < 40) {
            minDist = 1100.0f;
            maxDist = 2000.0f;
        } else if (r < 85) {
            minDist = 2100.0f;
            maxDist = 3000.0f;
        } else {
            minDist = 3100.0f;
            maxDist = 50000.0f;
        }
        PSVECSubtract(&p0, &cand, &diff);
        dist = PSVECMag(&diff);
        if (dist >= minDist && dist <= maxDist) {
            if (SdStageEdgeDistGet(cand) >= 200.0f) {
                if (SdStageBaseObjHitCheck(cand, 100.0f) == 0) {
                    *out = cand;
                    found = 1;
                    flagRespawnTimer = 0;
                }
            }
        }
    }
    if (found == 0) {
        if (++flagRespawnTimer > 300) {
            SdStageRandomPosGet(&cand, -200.0f);
            if (SdStageBaseObjHitCheck(cand, 100.0f) == 0) {
                *out = cand;
                found = 1;
                flagRespawnTimer = 0;
            }
        }
    }
    return found;
}

static s32 FlagPickupCheck(void)
{
    s32 ret;
    SdMachine *m0;
    SdMachine *m1;
    Vec p0;
    Vec p1;
    Vec flagPos;
    Vec diff;
    float dist;

    ret = 0;
    if (MgSeqModeGet() > 5) {
        return 0;
    }
    m0 = &sys->machine[0];
    m1 = &sys->machine[1];
    p0 = m0->pos;
    p1 = m1->pos;
    flagPos = flagWork.pos;
    flagPos.y += 150.0f;
    PSVECSubtract(&p0, &flagPos, &diff);
    dist = PSVECMag(&diff);
    if (dist <= 100.0f + m0->unk358) {
        flagWork.count[0]++;
        ret = 1;
    }
    PSVECSubtract(&p1, &flagPos, &diff);
    dist = PSVECMag(&diff);
    if (dist <= 100.0f + m1->unk358) {
        if (ret == 0) {
            flagWork.count[1]++;
            ret = 2;
        } else {
            flagWork.count[0]--;
            ret = -1;
        }
    }
    if (ret == 1) {
        SdVibrate(m0->side, 2, 15);
    }
    if (ret == 2) {
        SdVibrate(m1->side, 2, 15);
    }
    if (ret == 1 || ret == 2) {
        HuAudFXPlayVolPan(ret + 0x564, 0x7F, ((ret - 1) << 5) + 0x30);
        SdPlayerSoundPlay(&sys->machine[ret - 1], 4);
    }
    return ret;
}

void SdFlagSprUpdate(SdFlagWork *work)
{
    float half = 0.5f;
    u32 dataNum;
    s32 i;

    dataNum = (sys->mode == 1) ? 0xBC009F : 0xBC00A0;
    switch (flagMode.sprMode) {
        case 0:
            for (i = 0; i < 3; i++) {
                work->spr[0][i] = espEntry(dataNum, 0, 0);
                SD_WS(work->spr[0][i], PORT_WSA_HUD_L);
                espDrawNoSet(work->spr[0][i], 0);
                espPosSet(work->spr[0][i], 16.0f + (32.0f * half) + (69.0f * (float)i * half), 40.0f + (32.0f * half));
                espScaleSet(work->spr[0][i], half, half);
                espDispOff(work->spr[0][i]);
                work->spr[1][i] = espEntry(dataNum, 0, 0);
                SD_WS(work->spr[1][i], PORT_WSA_HUD_R);
                espDrawNoSet(work->spr[1][i], 0);
                espPosSet(work->spr[1][i], (560.0f - (32.0f * half)) - (69.0f * (float)i * half), 40.0f + (32.0f * half));
                espScaleSet(work->spr[1][i], half, half);
                espDispOff(work->spr[1][i]);
            }
            flagMode.sprMode++;
            break;
        case 1:
            if (SD_SYS_B70(sys) == 0 || SD_SYS_B5C(sys) == -1) {
                if (work->count[0] > 0 && work->count[0] <= 3) {
                    espDispOn(work->spr[0][work->count[0] - 1]);
                }
                if (work->count[1] > 0 && work->count[1] <= 3) {
                    espDispOn(work->spr[1][work->count[1] - 1]);
                }
            }
            break;
    }
    for (i = 0; i < 3; i++) {
        SdSprScissorUpdate(work->spr[0][i], 0);
        SdSprScissorUpdate(work->spr[1][i], 1);
    }
}

static void FlagRippleInit(void)
{
    const char *names[2] = { "flag", "flag1" };
    u32 len;
    s32 i;
    HSFDATA *hsf;
    HSFBUFFER *vtx;
    s32 j;

    flagRippleTimer = 0;
    flag1Vtx = flag2Vtx = NULL;
    hsf = Hu3DData[flagWork.model].hsf;
    for (i = 0; i < hsf->vertexNum; i++) {
        vtx = &hsf->vertex[i];
        for (j = 0; j < 2; j++) {
            len = strlen(vtx->name);
            if (len == strlen(names[j]) && memcmp(names[j], vtx->name, strlen(names[j])) == 0) {
                if (j == 0) {
                    flag1Vtx = vtx;
                } else {
                    flag2Vtx = vtx;
                }
            }
        }
    }
}

static void FlagRippleUpdate(void)
{
    HSFBUFFER *v1;
    HSFBUFFER *v2;
    s32 speed;
    float amp;
    float angle;
    float ampScale;
    float waveOfs;
    s32 i;

    if (!flag1Vtx || !flag2Vtx) {
        return;
    }
    speed = 8;
    ampScale = 0.2f;
    waveOfs = 24.0f;
    flagRippleTimer -= speed;
    v1 = flag1Vtx;
    v2 = flag2Vtx;
    for (i = 0; i < v1->count; i++) {
        amp = ampScale * (((Vec *)v1->data)[i].x - 10.0f);
        angle = (float)flagRippleTimer + ((float)(i / 2) * waveOfs);
        ((Vec *)v2->data)[i].z = ((Vec *)v1->data)[i].z = amp * sin(3.141592653589793 * angle / 180.0);
    }
}

void SdFlagPosGet(Vec *dst)
{
    *dst = flagWork.pos;
}

s32 SdFlagCheck(void)
{
    s32 ret;

    if (flagMode.mode == 1) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

s32 SdFlagDispTimerGet(s32 side)
{
    return flagWork.count[side];
}

void SdFlagSprDispOff(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (flagWork.spr[i][j] != -1) {
                espDispOff(flagWork.spr[i][j]);
            }
        }
    }
}

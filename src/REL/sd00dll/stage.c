#define _MATH_H

// NONMATCHING (19 Dec verify sweep, harmless only; see tools/port/notes/sd00dll.md): functions still marked DIFF by
// structdiff differ from the original only by (a) Vec/GXColor copies through a hidden pointer temp (the original loads
// the constant into a stack Vec and copies via a register pointer, we copy directly), (b) sys re-loaded per use vs
// hoisted, (c) 0x31 kept in a variable in the original, (d) inlined StageTrial/MainDistCalc loops (goto/break shape,
// dead flags), (e) dead locals/stores in the original. No behaviour differs.
#include "string.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "game/audio.h"
#include "game/frand.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/object.h"

#include "REL/sd00dll.h"
#include "REL/sd00dll/stage.h"

// TODO(shared header): REL/sd00dll.h (owned by another worker)
extern s32 sdCameraBitTbl[];
extern int rand8(void);
// TODO(shared header): string.h lacks memcmp
#ifndef TARGET_PC
int memcmp(const void *a, const void *b, unsigned long n);
#else
#include <string.h>
#endif
s32 fn_1_237D8(SdStageTri *tri, Vec *pos);
s32 fn_1_23924(SdStageTri *tri, Vec *pos);
double sin(double x);
double atan2(double y, double x);
void SdVibrate(s32 side, s32 type, s32 power);

static void MakeStage(s32 type, s32 arg, float scale);
static void MakeTrialStage(s32 smooth, float height);
static void MakeTrialStageMesh(void);
static void StageTrialMakeGround(void);
static void StageTrialAddSpecial(s32 x, s32 z, s32 num, s32 type);
static void StageTrialAddBoundary(void);
static void StageTrialClearDist(Vec pos, float dist);
static void StageTrialAddSlope(Vec pos, float radius);
static void StageTrialAddSlope2(Vec a, Vec b, float width);
static void MakeMainStage(void);
static void MakeStageLight(void);
static void StageHamonCreate(SdSys *unused);
static void StageHamonLayerHook(s16 layerNo);
static void StageHamonMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
static void StageHamonPosSet(Vec a, Vec b);
static void StageHamonSpeedSet(float speed);
static void StageBackObjInit(void);
static void StageShadowInit(void);
static void StageDataClose(void);
static void StageObjCol(SdStageObj *obj);
static void StageUpdateFire(SdStageObj *obj);
static void StageTrialObjCreate(void);
static void StageMainObjCreate(void);
static void StageBomheiUpdate(SdStageObj *obj);
static s32 StageKinokoCheck(Vec *pos, float radius);
static void StageCreateDust(SdStageObj *obj, float scale);
void SdImpactStart(s32 seId, Vec pos, float vol, s32 vibrate, float range);
void SdImpactSoundStart(s32 seId, Vec pos, float vol);
s32 SdRabbitCheck(void);
s32 SdRabbitDoneCheck(void);
void SdRabbitPosGet(Vec *dst);
// TODO(shared header): game/sprite.h has HuSprTexLoad commented out
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void SdMachineParticleCreate(void);
void SdMachineParticleKill(void);
static void StageRabbitUpdate(void);
static void StageObjUpdate(void);
static void Stage07SmokeMain(void);
static void Stage07SmokeCreate(void);
static void Stage07SmokeUpdate(void);
s32 SdStageObjHitCheck(Vec pos, float radius);
s32 SdStageObjHitCheck2(Vec pos, float radius, s32 mark);
s32 SdStageBaseObjHitCheck2(Vec pos, float radius, s32 mark);
float SdStageEdgeDistRadiusGet(Vec pos, float radius);
static s32 StageTrialFloorCheck(Vec *pos, Vec *normOut, float yOfs);
static s32 StageMainFloorCheck(Vec *pos, Vec *normOut, float yOfs);
static s32 StageTrialWallCheck(Vec *pos, Vec *normOut, float radius);
static s32 StageMainWallCheck(Vec *pos, Vec *normOut, float radius);
static inline float StageTrialDistCalc(Vec pos);
static inline float StageMainDistCalc(Vec pos);
static void ReadFace(s32 idx, HSFFACE *face, HSFBUFFER *vtx, s8 *nrm, Vec *outPos[3], s8 *outNrm[3]);
void SdStageCreate(s32 type);

static s16 trialModelId[4] = { -1, -1, -1, -1 };

typedef struct SdStageData_s {
    /* 0x00 */ s32 mdlNum;
    /* 0x04 */ s32 colNum;
    /* 0x08 */ s32 type;
    /* 0x0C */ float sizeX;
    /* 0x10 */ float sizeZ;
} SdStageData;

static SdStageData stageDataTbl[8] = {
    { 0xBC0000, 0xBC000A, 0, 2350.0f, 2350.0f },
    { 0xBC0002, 0xBC000B, 1, 3500.0f, 3500.0f },
    { 0xBC0003, 0xBC000C, 1, 3000.0f, 3000.0f },
    { 0xBC0004, 0xBC000D, 1, 4200.0f, 4200.0f },
    { 0xBC0005, 0xBC000E, 1, 3000.0f, 3000.0f },
    { 0xBC0006, 0xBC000F, 1, 2950.0f, 2950.0f },
    { 0xBC0007, 0xBC0010, 1, 2500.0f, 2500.0f },
    { 0xBC0008, 0xBC0011, 2, 3000.0f, 3000.0f },
};

static s32 objModelFile[6] = { 0xBC0060, 0xBC0061, 0xBC0064, 0xBC0067, 0xBC006A, 0xBC006B };
static s32 objBomheiMotTbl[2] = { 0xBC0062, 0xBC0063 };
static s32 objBomheiBigMotTbl[2] = { 0xBC0065, 0xBC0066 };

static SdStageObjData objDataTbl[6] = {
    { 1, { 0.0f, 0.0f, 0.0f }, { 150.0f, 300.0f, 150.0f }, 0, 0, 0.0f, 0 },
    { 0, { 0.0f, 80.0f, 0.0f }, { 60.0f, 60.0f, 60.0f }, 300, 300, 450.0f, 2 },
    { 0, { 0.0f, 100.0f, 0.0f }, { 70.0f, 70.0f, 70.0f }, 600, 600, 750.0f, 3 },
    { 0, { 0.0f, 0.0f, 0.0f }, { 68.0f, 68.0f, 68.0f }, 0, 0, 0.0f, 1 },
    { 1, { 0.0f, 0.0f, 0.0f }, { 100.0f, 160.0f, 100.0f }, 0, 0, 0.0f, 0 },
    { 1, { 0.0f, 0.0f, 0.0f }, { 75.0f, 120.0f, 75.0f }, 0, 0, 0.0f, 0 },
};

typedef struct SdStageWork_s { // size 0x20
    /* 0x00 */ s32 frame;
    /* 0x04 */ float half; // trial stage half size
    /* 0x08 */ float *st[4]; // lava texture scroll (ST buffers)
    /* 0x18 */ HSFMATERIAL *lavaMat;
    /* 0x1C */ s32 pad1C;
} SdStageWork;

// trial stage 49x49 bucket cell, size 0x24
typedef struct SdTrialCell_s {
    /* 0x00 */ s32 num;
    /* 0x04 */ void *ptr[8];
} SdTrialCell;

typedef struct SdStage07Smoke_s { // size 0x18
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} SdStage07Smoke;

// bss in asm order
static void *textureBackupPtr;
s32 lbl_1_bss_C;
static SdStage07Smoke stage07Smoke[20];
static u8 *texturePtr;
static s32 stageTrialLavaFloorOnF;
static s32 stageTrialClearOff;
static s32 stageTrialNoiseDec;
static s32 stageTrialNoiseY;
static s32 stageTrialNoiseX;
static s32 stageTrialNoiseNum;
s32 lbl_1_bss_20C;
static s32 stageTrialSmooth;
static float stageTrialHeight;
static s16 stageLavaModelId;
static s32 stageColWallNum;
static s32 stageColFloorNum;
static SdStageTri *stageColCurTriangle;
static void *stageColWall;
static void *stageColMesh;
static SdTrialCell *stageTrialMapNum;
static SdTrialCell *stageTrialMapHeight;
static void *stageTrialMapColType;
static s8 *stageTrialMap;
static SdStageWork stageWork;

void SdStageInit(s32 type)
{
    stageColWall = stageTrialMapColType = stageTrialMap = 0;
    stageColMesh = HuMemDirectMallocNum(HEAP_MODEL, 0x15A800, 0x10000000);
    SdStageCreate(type);
    MakeStage(type, 5, 75.0f);
}

// NONMATCHING: register allocation (original keeps 9 callee-saved regs; vec copy pointer temps) - logic verified against asm
void SdStageCreate(s32 type)
{
    s32 i;
    char *name;
    s32 j;
    HSFBITMAP *bitmap;
    u8 *tex;
    u32 len;

    name = "sd00_g00";
    if (stageColWall != 0) {
        HuMemDirectFree(stageColWall);
        stageColWall = NULL;
    }
    if (stageTrialMapColType != 0) {
        HuMemDirectFree(stageTrialMapColType);
        stageTrialMapColType = NULL;
    }
    if (stageTrialMap != 0) {
        HuMemDirectFree(stageTrialMap);
        stageTrialMap = NULL;
    }
    texturePtr = 0;
    {
        Vec baseVec = { -10000.0f, 0.0f, 0.0f };
        Vec *baseVecP = &baseVec;

        SSYS->basePos[0] = SSYS->basePos[1] = SSYS->basePos[2] = SSYS->basePos[3] = SSYS->basePos[4] = *baseVecP;
    }
    SSYS->stageMdl = SSYS->skyMdl = SSYS->colMdl[0] = SSYS->colMdl[1] = SSYS->hamonMdl[0] = SSYS->hamonMdl[1] = stageLavaModelId = -1;
    SSYS->stage = type;
    SSYS->stageMdl = Hu3DModelCreate(HuDataSelHeapReadNum(stageDataTbl[SSYS->stage].mdlNum, 0x10000000, HEAP_MODEL));
    if (SSYS->stage == 2) {
        SSYS->hamonMdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC0009, 0x10000000, HEAP_MODEL));
        SSYS->hamonMdl[1] = Hu3DModelLink(SSYS->hamonMdl[0]);
        StageHamonCreate((SdSys *)sys);
        Hu3DLayerHookSet(14, StageHamonLayerHook);
        {
            StageHamonPosSet((Vec) { 0.0f, 0.0f, 0.03f }, (Vec) { 0.0f, 0.0f, 0.03f });
        }
        StageHamonSpeedSet(-0.005f);
        for (i = 0; i < 2; i++) {
            Hu3DCameraCreate(sdCameraBitTbl[i + 2]);
            Hu3DCameraViewportSet(sdCameraBitTbl[i + 2], 320.0f * i, 0.0f, 320.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(sdCameraBitTbl[i + 2], 320.0f * i, 0, 320, 480);
            Hu3DCameraPerspectiveSet(sdCameraBitTbl[i + 2], 60.0f, 20.0f, 35000.0f, 0.6f);
            Hu3DModelCameraSet(SSYS->hamonMdl[i], sdCameraBitTbl[i + 2]);
            Hu3DModelLayerSet(SSYS->hamonMdl[i], 7);
            Hu3DModelMatHookSet(SSYS->hamonMdl[i], StageHamonMatHook);
        }
    }
    SSYS->colMdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(stageDataTbl[SSYS->stage].colNum, 0x10000000, HEAP_MODEL));
    SSYS->colMdl[1] = Hu3DModelLink(SSYS->colMdl[0]);
    if (SSYS->stage == 1) {
        SSYS->skyMdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC0001, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(SSYS->skyMdl, 0x40000001);
        Hu3DModelLayerSet(SSYS->skyMdl, 0);
        Hu3DModelLayerSet(SSYS->stageMdl, 1);
    } else {
        Hu3DModelLayerSet(SSYS->stageMdl, 0);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelCameraSet(SSYS->colMdl[i], sdCameraBitTbl[i]);
        Hu3DModelLayerSet(SSYS->colMdl[i], 0);
    }
    StageShadowInit();
    StageBackObjInit();
    if (SSYS->stage == 2 || SSYS->stage == 7) {
        Hu3DModelAmbSet(SSYS->stageMdl, 0.1f, 0.1f, 0.1f);
    } else if (SSYS->stage == 6) {
        Hu3DModelAmbSet(SSYS->stageMdl, 1.0f, 1.0f, 1.0f);
    } else {
        Hu3DModelAmbSet(SSYS->stageMdl, 1.0f, 1.0f, 1.0f);
    }
    Hu3DMotionTimeSet(SSYS->stageMdl, 0.0f);
    if (SSYS->stage == 1) {
        Hu3DMotionSpeedSet(SSYS->colMdl[0], 0.04f);
        Hu3DMotionSpeedSet(SSYS->colMdl[1], 0.04f);
    } else if (SSYS->stage == 2 || SSYS->stage == 6) {
        Hu3DMotionSpeedSet(SSYS->colMdl[0], 1.0f);
        Hu3DMotionSpeedSet(SSYS->colMdl[1], 1.0f);
        Hu3DModelAttrSet(SSYS->colMdl[0], 0x40000001);
        Hu3DModelAttrSet(SSYS->colMdl[1], 0x40000001);
    } else {
        Hu3DMotionSpeedSet(SSYS->stageMdl, 1.0f);
    }
    Hu3DModelAttrSet(SSYS->stageMdl, 0x40000041);
    Hu3DModelCameraSet(SSYS->stageMdl, 3);
    if (SSYS->stage == 0) {
        textureBackupPtr = HuMemDirectMallocNum(HEAP_HEAP, 0x40000, 0x10000000);
        for (i = 0; i < Hu3DData[SSYS->stageMdl].hsf->bitmapNum; i++) {
            len = strlen(name);
            if (strlen(Hu3DData[SSYS->stageMdl].hsf->attribute->bitmap[i].name) == len
                && memcmp(name, Hu3DData[SSYS->stageMdl].hsf->attribute->bitmap[i].name, strlen(name)) == 0) {
                break;
            }
        }
        tex = Hu3DData[SSYS->stageMdl].hsf->attribute->bitmap[i].data;
        texturePtr = tex;
        memcpy(textureBackupPtr, tex + (rand8() % 2) * 0x40000, 0x40000);
        memcpy(tex, textureBackupPtr, 0x40000);
        memcpy(tex + 0x40000, textureBackupPtr, 0x40000);
        HuMemDirectFree(textureBackupPtr);
    }
    if (SSYS->stageSe != -1) {
        HuAudFXStop(SSYS->stageSe);
        SSYS->stageSe = -1;
    }
    if (SSYS->stage == 5) {
        SSYS->stageSe = HuAudFXPlay(0x3A3);
        return;
    }
    if (SSYS->stage == 7) {
        SSYS->stageSe = HuAudFXPlay(0x3A2);
    }
}

static char *stage1Obj[] = { "sky", NULL };
static float stage1ObjScale[] = { 1.25f };
static char *stage2Obj[] = { "sky", "cloud", "hill", "mt", NULL };
static float stage2ObjScale[] = { 1.25f, 1.1f, 0.025f, 0.0125f };
static char *stage3Obj[] = { "sky", "moon", "s01", "s02", "s03", "s04", "s05", "woods01", "woods02", "woods03", NULL };
static float stage3ObjScale[] = { 1.25f, 1.25f, 1.25f, 1.25f, 1.25f, 1.25f, 1.25f, 0.1f, 0.05f, 0.025f };
static char *stage4Obj[] = { "sky", "cloud", "mt1", "mt2", NULL };
static float stage4ObjScale[] = { 1.25f, 1.0f, 0.3f, 0.2f };
static char *stage5Obj[] = { "sky", "mt", "cloud", NULL };
static float stage5ObjScale[] = { 1.15f, 1.0f, 0.5f };
static char *stage6Obj[] = { "sky", "palm01", "palm02", NULL };
static float stage6ObjScale[] = { 0.5f, 0.15f, 0.1f };
static char *stage7Obj[] = { "cosmos", "gus", "earth_add", "earth_mat", "moonbase", "antena1", "antena2", "antena3", "antena4", "pipeline", NULL };
static float stage7ObjScale[] = { 1.25f, 1.15f, 1.0f, 1.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f };
static char *stage8Obj[] = { "sky", "mt", "fp1", "fp2", "cloud", NULL };
static float stage8ObjScale[] = { 1.25f, 1.1f, 1.0f, 0.75f, 1.15f };

static char **stageObjTbl[8] = { stage1Obj, stage2Obj, stage3Obj, stage4Obj, stage5Obj, stage6Obj, stage7Obj, stage8Obj };
static float *stageObjScaleTbl[8] = { stage1ObjScale, stage2ObjScale, stage3ObjScale, stage4ObjScale, stage5ObjScale,
    stage6ObjScale, stage7ObjScale, stage8ObjScale };

static void StageBackObjInit(void)
{
    s32 i;
    s32 j;
    char **tbl;

    memset(&SSYS->backObj[0][0], 0, 0xA0);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 20; i++) {
            tbl = stageObjTbl[SSYS->stage];
            if (tbl[i] == NULL) {
                break;
            }
            SSYS->backObj[j][i] = Hu3DModelObjPtrGet(SSYS->colMdl[j], tbl[i]);
        }
    }
}

// NONMATCHING: original spills f31 to 0xc(r1) (dead store); everything else identical (99.4%)
void SdStageBackRotYSet(s32 side, float diff, float prevRot)
{
    s32 i;

    if (MgSeqModeGet() >= 2) {
        diff = diff - prevRot;        if (diff > 180.0f) {
            diff -= 360.0f;
        }
        if (diff < -180.0f) {
            diff += 360.0f;
        }
        for (i = 0; SSYS->backObj[side][i] != 0; i++) {
            SSYS->backObj[side][i]->mesh.base.rot.y -= diff * stageObjScaleTbl[SSYS->stage][i];
        }
        if (SSYS->stage == 7) {
            SSYS->backObj[side][4]->mesh.base.rot.y += 0.1f;
            return;
        }
        if (SSYS->stage == 1) {
            SSYS->backObj[side][0]->mesh.base.rot.y -= 0.0125f;
            SSYS->backObj[side][1]->mesh.base.rot.y -= 0.025f;
            return;
        }
        if (SSYS->stage == 4) {
            SSYS->backObj[side][0]->mesh.base.rot.y += 0.1f;
            SSYS->backObj[side][2]->mesh.base.rot.y += 2.0f;
        }
    }
}

static char *stage1ShadowObj[] = { "grid1", NULL };
static char *stage2ShadowObj[] = { "y01", NULL };
static char *stage3ShadowObj[] = { "y01", "y02", "y03", NULL };
static char *stage4ShadowObj[] = { "y01", "y02", "y03", "y04", NULL };
static char *stage5ShadowObj[] = { "y01", NULL };
static char *stage6ShadowObj[] = { "y01", "y02", "y03", NULL };
static char *stage7ShadowObj[] = { "y01", "y02", NULL };
static char *stage8ShadowObj[] = { "y01", NULL };

static char **stageShadowObjTbl[8] = { stage1ShadowObj, stage2ShadowObj, stage3ShadowObj, stage4ShadowObj,
    stage5ShadowObj, stage6ShadowObj, stage7ShadowObj, stage8ShadowObj };

static void StageShadowInit(void)
{
    s32 i;
    char **tbl;

    tbl = stageShadowObjTbl[SSYS->stage];
    for (i = 0; tbl[i] != 0; i++) {
        Hu3DModelShadowMapObjSet(SSYS->stageMdl, tbl[i]);
    }
}

// NONMATCHING: harmless; norm index (i*3+1) uses add+stb in ours vs addi+stbx in original (same address)
void SdStageClose(void)
{
    s32 i;
    HSFDATA *hsf;
    s8 *normData;
    HSFBUFFER *vtxBuf;
    HSFBUFFER *nrmBuf;
    char *name;
    u32 len;

    name = "grid1";
    if (SSYS->stage == 0) {
        hsf = Hu3DData[SSYS->stageMdl].hsf;
        for (i = 0; i < hsf->faceNum; i++) {
            len = strlen(name);
            if (len == strlen(hsf->face[i].name) && memcmp(name, hsf->face[i].name, strlen(name)) == 0) {
                break;
            }
        }
        vtxBuf = &hsf->vertex[i];
        nrmBuf = &hsf->normal[i];
        normData = nrmBuf->data;
        for (i = 0; i < vtxBuf->count; i++) {
            ((Vec *)vtxBuf->data)[i].y = 0.0f;
        }
        for (i = 0; i < nrmBuf->count; i++) {
            normData[i * 3] = 0;
            normData[i * 3 + 1] = 127;
            normData[i * 3 + 2] = 0;
        }
        if (stageLavaModelId != -1) {
            Hu3DModelAttrSet(stageLavaModelId, 1);
        }
    }
    StageDataClose();
    if (stageColMesh != 0) {
        HuMemDirectFree(stageColMesh);
        stageColMesh = NULL;
    }
    if (stageColWall != 0) {
        HuMemDirectFree(stageColWall);
        stageColWall = NULL;
    }
    if (stageTrialMapColType != 0) {
        HuMemDirectFree(stageTrialMapColType);
        stageTrialMapColType = NULL;
    }
    if (stageTrialMap != 0) {
        HuMemDirectFree(stageTrialMap);
        stageTrialMap = NULL;
    }
}

static void ReadFace(s32 idx, HSFFACE *face, HSFBUFFER *vtx, s8 *nrm, Vec *outPos[3], s8 *outNrm[3])
{
    HSFFACEINDEX *p[3];

    switch (face->type) {
        case 2:
            p[0] = &face->index[0];
            p[1] = &face->index[1];
            p[2] = &face->index[2];
            break;
        case 3:
            if (idx == 0) {
                p[0] = &face->index[0];
                p[1] = &face->index[1];
                p[2] = &face->index[2];
            } else {
                p[0] = &face->index[1];
                p[1] = &face->index[3];
                p[2] = &face->index[2];
            }
            break;
        case 4:
            if (idx == 0) {
                p[0] = &face->index[0];
                p[1] = &face->index[1];
                p[2] = &face->index[2];
            } else if (idx == 1) {
                p[0] = &face->index[2];
                p[1] = &face->index[1];
                p[2] = face->strip.data;
            } else if (idx == 2) {
                p[0] = &face->index[1];
                p[1] = face->strip.data + 1;
                p[2] = face->strip.data;
            } else if (idx % 2 != 0) {
                p[0] = face->strip.data + (idx - 3);
                p[1] = face->strip.data + (idx - 2);
                p[2] = face->strip.data + (idx - 1);
            } else {
                p[0] = face->strip.data + (idx - 3);
                p[1] = face->strip.data + (idx - 1);
                p[2] = face->strip.data + (idx - 2);
            }
            break;
    }
    outPos[0] = (Vec *)vtx->data + p[0]->vertex;
    outPos[1] = (Vec *)vtx->data + p[1]->vertex;
    outPos[2] = (Vec *)vtx->data + p[2]->vertex;
    if (nrm != 0) {
        outNrm[0] = nrm + p[0]->normal * 3;
        outNrm[1] = nrm + p[1]->normal * 3;
        outNrm[2] = nrm + p[2]->normal * 3;
    }
}

static void MakeStage(s32 type, s32 arg, float scale)
{
    if (SSYS->stage == 0) {
        MakeTrialStage(arg, scale);
    } else {
        MakeMainStage();
    }
    MakeStageLight();
}

// NONMATCHING: harmless; reviewed 19 Dec (verify_14): original uses an if/else chain (switch here, same values incl. k<0),
// keeps 0x31 in a local, stores v[1] via vertex[i].y, and has dead assigns in an empty `if (>4)`
static void MakeTrialStage(s32 smooth, float height)
{
    Vec unusedScale = { 1.0f, -1.0f, 1.0f };
    char *name = "grid1";
    s32 i;
    s32 j;
    s32 k;
    s32 rnd;
    u32 len;
    HSFDATA *hsf;
    HSFBUFFER *vtx;
    HSFBUFFER *nrm;
    HSFBUFFER *faceBuf;
    s32 cx;
    s32 cz;
    s32 mx;
    s32 mz;
    s32 sx;
    s32 sz;
    SdTrialCell *cell;
    s32 n;
    float sum;
    float *v;
    HSFFACE *face;
    s8 *nrmData;
    Vec *pos[3];
    s8 *nrmP[3];
    Vec e1;
    Vec e2;
    SdStageTri *tri;
    Vec cen;
    Mtx m;
    Vec zero;
    Vec acc;
    Vec nv;
    Vec *pc;
    Vec *pz;
    Vec *pa;
    Vec *pn;

    stageTrialLavaFloorOnF = 0;
    stageTrialClearOff = 0;
    stageTrialHeight = height;
    stageTrialSmooth = smooth;
    memset(stageColMesh, 0, 0x15A800);
    stageTrialMapColType = HuMemDirectMallocNum(HEAP_HEAP, 0x4000, 0x10000000);
    memset(stageTrialMapColType, 0, 0x4000);
    stageTrialMap = HuMemDirectMallocNum(HEAP_HEAP, 0x100, 0x10000000);
    rnd = rand8() % 5;
    if (rnd == 1) {
        stageTrialClearOff = 1;
    }
    memset(stageTrialMap, rnd * 0x10 + 2, 0x100);
    hsf = Hu3DData[SSYS->stageMdl].hsf;
    for (i = 0; i < hsf->faceNum; i++) {
        len = strlen(name);
        if (strlen(hsf->face[i].name) == len && memcmp(name, hsf->face[i].name, strlen(name)) == 0) {
            break;
        }
    }
    vtx = &hsf->vertex[i];
    nrm = &hsf->normal[i];
    faceBuf = &hsf->face[i];
    if (stageLavaModelId == -1) {
        stageLavaModelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC005F, 0x10000000, HEAP_MODEL));
        for (i = 0; i < Hu3DData[stageLavaModelId].hsf->st->count; i++) {
            stageWork.st[i] = (float *)Hu3DData[stageLavaModelId].hsf->st->data + i * 2;
        }
        stageWork.lavaMat = Hu3DData[stageLavaModelId].hsf->material;
        Hu3DModelShadowMapSet(stageLavaModelId);
        Hu3DModelCameraSet(stageLavaModelId, 3);
    }
    Hu3DData[stageLavaModelId].pos.y = 90.0f;
    stageWork.half = 90.0f;
    stageTrialMapHeight = HuMemDirectMallocNum(HEAP_HEAP, 0x31 * 0x31 * sizeof(SdTrialCell), 0x10000000);
    memset(stageTrialMapHeight, 0, 0x31 * 0x31 * sizeof(SdTrialCell));
    StageTrialMakeGround();
    for (i = 0; i < vtx->count; i++) {
        v = (float *)vtx->data + i * 3;
        cx = 24.0f + v[0] / 100.0f;
        cz = 24.0f + v[2] / 100.0f;
        cell = &stageTrialMapHeight[cx + cz * 0x31];
        cell->ptr[cell->num++] = v;
        mx = cx / 3;
        mx = (mx > 0xF) ? 0xF : ((mx < 0) ? 0 : mx);
        mz = cz / 3;
        mz = (mz > 0xF) ? 0xF : ((mz < 0) ? 0 : mz);
        if ((stageTrialMap[mx + mz * 0x10] & 0xF) > 4) {
        }
        if (height > 0.0f) {
            k = stageTrialMap[mx + mz * 0x10] & 0xF;
            switch (k) {
                case 0:
                    v[1] = 0.0f;
                    break;
                case 1:
                    v[1] = 50.0f;
                    break;
                case 2:
                    v[1] = 100.0f;
                    break;
                default:
                    v[1] = 100.0f + (k - 2) * height;
                    break;
            }
        } else {
            v[1] = 100.0f;
        }
    }
    if (smooth >= 3) {
        for (i = 0; i < 0x31; i++) {
            for (j = 0; j < 0x31; j++) {
                sum = 0.0f;
                for (k = 0; k < smooth * smooth; k++) {
                    sx = i + (k / smooth - smooth / 2);
                    sx = (sx > 0x30) ? 0x30 : ((sx < 0) ? 0 : sx);
                    sz = j + (k % smooth - smooth / 2);
                    sz = (sz > 0x30) ? 0x30 : ((sz < 0) ? 0 : sz);
                    sum += ((float *)stageTrialMapHeight[sz + sx * 0x31].ptr[0])[1];
                }
                for (k = 0; k < stageTrialMapHeight[j + i * 0x31].num; k++) {
                    ((float *)stageTrialMapHeight[j + i * 0x31].ptr[k])[1] = sum / (float)(smooth * smooth);
                }
            }
        }
    }
    HuMemDirectFree(stageTrialMapHeight);
    stageTrialMapNum = HuMemDirectMallocNum(HEAP_HEAP, 0x31 * 0x31 * sizeof(SdTrialCell), 0x10000000);
    memset(stageTrialMapNum, 0, 0x31 * 0x31 * sizeof(SdTrialCell));
    nrmData = nrm->data;
    for (i = 0; i < faceBuf->count; i++) {
        face = (HSFFACE *)faceBuf->data + i;
        n = 0;
        if (face->type == 2) {
            n = 1;
        } else if (face->type == 3) {
            n = 2;
        } else if (face->type == 4) {
            n = face->strip.count + 1;
        }
        if (n != 0) {
            for (j = 0; j < n; j++) {
                ReadFace(j, face, vtx, nrmData, pos, nrmP);
                PSVECSubtract(pos[1], pos[0], &e1);
                PSVECNormalize(&e1, &e1);
                PSVECSubtract(pos[2], pos[1], &e2);
                PSVECNormalize(&e2, &e2);
                PSVECCrossProduct(&e1, &e2, &e2);
                PSVECNormalize(&e2, &e2);
                nrmP[0][0] = nrmP[1][0] = nrmP[2][0] = (s8)(127.0f * e2.x);
                nrmP[0][1] = nrmP[1][1] = nrmP[2][1] = (s8)(127.0f * e2.y);
                nrmP[0][2] = nrmP[1][2] = nrmP[2][2] = (s8)(127.0f * e2.z);
                for (k = 0; k < 3; k++) {
                    cx = 24.0f + pos[k]->x / 100.0f;
                    cz = 24.0f + pos[k]->z / 100.0f;
                    cell = &stageTrialMapNum[cx + cz * 0x31];
                    cell->ptr[cell->num++] = nrmP[k];
                }
                tri = (SdStageTri *)stageColMesh
                    + ((s32)(48.0f + (pos[2]->x + (pos[0]->x + pos[1]->x)) / 150.0f)
                       + (s32)(24.0f + (pos[2]->z + (pos[0]->z + pos[1]->z)) / 300.0f) * 0x60);
                tri->normal = e2;
                PSVECCrossProduct(&e1, &tri->normal, &e2);
                PSVECNormalize(&e2, &e2);
                cen = (Vec){ 0.0f, 0.0f, 0.0f };
                cen.x = (pos[2]->x + (pos[0]->x + pos[1]->x)) / 3.0f;
                cen.y = (pos[2]->y + (pos[0]->y + pos[1]->y)) / 3.0f;
                cen.z = (pos[2]->z + (pos[0]->z + pos[1]->z)) / 3.0f;
                pc = &cen;
                tri->center = *pc;
                PSMTXIdentity(m);
                m[0][0] = e1.x;
                m[1][0] = e1.y;
                m[2][0] = e1.z;
                m[0][1] = tri->normal.x;
                m[1][1] = tri->normal.y;
                m[2][1] = tri->normal.z;
                m[0][2] = e2.x;
                m[1][2] = e2.y;
                m[2][2] = e2.z;
                PSMTXCopy(m, tri->toWorld);
                PSMTXInverse(tri->toWorld, tri->toLocal);
                zero = (Vec){ 0.0f, -1.0f, 0.0f };
                pz = &zero;
                e1 = *pz;
                PSMTXMultVec(tri->toLocal, &e1, &e1);
                e1.y = 0.0f;
                PSMTXMultVec(tri->toWorld, &e1, &tri->p0);
            }
        }
    }
    if (smooth >= 3) {
        for (i = 0; i < 0x31; i++) {
            for (j = 0; j < 0x31; j++) {
                acc = (Vec){ 0.0f, 0.0f, 0.0f };
                pa = &acc;
                e1 = *pa;
                for (k = 0; k < smooth * smooth; k++) {
                    sx = i + (k % smooth - smooth / 2);
                    sx = (sx > 0x30) ? 0x30 : ((sx < 0) ? 0 : sx);
                    sz = j + (k / smooth - smooth / 2);
                    sz = (sz > 0x30) ? 0x30 : ((sz < 0) ? 0 : sz);
                    nv = (Vec){ 0.0f, 0.0f, 0.0f };
                    nv.x = (float)((s8 *)stageTrialMapNum[sx + sz * 0x31].ptr[0])[0] / 127.0f;
                    nv.y = (float)((s8 *)stageTrialMapNum[sx + sz * 0x31].ptr[0])[1] / 127.0f;
                    nv.z = (float)((s8 *)stageTrialMapNum[sx + sz * 0x31].ptr[0])[2] / 127.0f;
                    pn = &nv;
                    e2 = *pn;
                    PSVECAdd(&e1, &e2, &e1);
                }
                PSVECScale(&e1, &e1, 1.0f / (float)(smooth * smooth));
                for (k = 0; k < stageTrialMapNum[j + i * 0x31].num; k++) {
                    ((s8 *)stageTrialMapNum[j + i * 0x31].ptr[k])[0] = (s8)(127.0f * e1.x);
                    ((s8 *)stageTrialMapNum[j + i * 0x31].ptr[k])[1] = (s8)(127.0f * e1.y);
                    ((s8 *)stageTrialMapNum[j + i * 0x31].ptr[k])[2] = (s8)(127.0f * e1.z);
                }
            }
        }
    }
    HuMemDirectFree(stageTrialMapNum);
    trialModelId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC005B, 0x10000000, HEAP_MODEL));
    trialModelId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC005C, 0x10000000, HEAP_MODEL));
    trialModelId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC005D, 0x10000000, HEAP_MODEL));
    trialModelId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC005E, 0x10000000, HEAP_MODEL));
    MakeTrialStageMesh();
    Hu3DModelKill(trialModelId[0]);
    Hu3DModelKill(trialModelId[1]);
    Hu3DModelKill(trialModelId[2]);
    Hu3DModelKill(trialModelId[3]);
}

// NONMATCHING: STRUCT OK~; stack layout of locals/dead unusedCol differs (verify_14)
static void MakeMainStage(void)
{
    GXColor unusedCol = { 0xFF, 0x00, 0x00, 0xFF };
    SdStageTri *wallBase;
    SdStageTri *floorBase;
    char *names[3] = { "g", "w", NULL };
    Vec unusedScale = { 1.0f, -1.0f, 1.0f };
    Vec off;
    Vec *pos[3];
    Vec d2;
    Vec d1;
    Vec v[3];
    HSFDATA *hsf;
    s32 wallNum;
    s32 floorNum;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 kind;
    u32 len;
    HSFBUFFER *faceBuf;
    HSFBUFFER *vtx;
    HSFFACE *face;
    SdStageTri *tri;
    HSFMATERIAL *mat;
    float maxDist;
    float dist;

    hsf = Hu3DData[SSYS->stageMdl].hsf;
    wallNum = floorNum = 0;
    for (i = 0; i < hsf->faceNum; i++) {
        faceBuf = &hsf->face[i];
        vtx = &hsf->vertex[i];
        for (j = 0; names[j] != 0; j++) {
            len = strlen(names[j]);
            if (strlen(faceBuf->name) == len && memcmp(names[j], faceBuf->name, strlen(names[j])) == 0) {
                break;
            }
        }
        if (names[j] != 0) {
            for (k = 0; k < faceBuf->count; k++) {
                face = (HSFFACE *)faceBuf->data + k;
                n = 0;
                if (face->type == 2) {
                    n = 1;
                } else if (face->type == 3) {
                    n = 2;
                } else if (face->type == 4) {
                    n = face->strip.count + 1;
                }
                if (n != 0) {
                    for (m = 0; m < n; m++) {
                        ReadFace(m, face, vtx, NULL, pos, NULL);
                        PSVECSubtract(pos[1], pos[0], &d1);
                        if (PSVECMag(&d1) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d1 = *p;
                        }
                        PSVECNormalize(&d1, &d1);
                        PSVECSubtract(pos[2], pos[1], &d2);
                        if (PSVECMag(&d2) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d2 = *p;
                        }
                        PSVECNormalize(&d2, &d2);
                        PSVECCrossProduct(&d1, &d2, &d1);
                        if (PSVECMag(&d1) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d1 = *p;
                        }
                        PSVECNormalize(&d1, &d1);
                        if (d1.y >= 0.5f) {
                            floorNum++;
                        } else {
                            wallNum++;
                        }
                    }
                }
            }
        }
    }
    stageColFloorNum = floorNum;
    stageColWallNum = wallNum;
    floorBase = stageColMesh;
    wallBase = stageColWall = HuMemDirectMallocNum(HEAP_HEAP, wallNum * sizeof(SdStageTri), 0x10000000);
    memset(stageColMesh, 0, floorNum * sizeof(SdStageTri));
    memset(stageColWall, 0, wallNum * sizeof(SdStageTri));
    wallNum = floorNum = 0;
    for (i = 0; i < hsf->faceNum; i++) {
        vtx = &hsf->vertex[i];
        faceBuf = &hsf->face[i];
        for (kind = 0; names[kind] != 0; kind++) {
            len = strlen(names[kind]);
            if (strlen(faceBuf->name) == len && memcmp(names[kind], faceBuf->name, strlen(names[kind])) == 0) {
                break;
            }
        }
        if (names[kind] != 0) {
            Hu3DModelObjPosGet(SSYS->stageMdl, names[kind], &off);
            for (k = 0; k < faceBuf->count; k++) {
                face = (HSFFACE *)faceBuf->data + k;
                n = 0;
                if (face->type == 2) {
                    n = 1;
                } else if (face->type == 3) {
                    n = 2;
                } else if (face->type == 4) {
                    n = face->strip.count + 1;
                }
                if (n != 0) {
                    for (m = 0; m < n; m++) {
                        ReadFace(m, face, vtx, NULL, pos, NULL);
                        PSVECAdd(pos[0], &off, &v[0]);
                        PSVECAdd(pos[1], &off, &v[1]);
                        PSVECAdd(pos[2], &off, &v[2]);
                        PSVECSubtract(&v[1], &v[0], &d1);
                        if (PSVECMag(&d1) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d1 = *p;
                        }
                        PSVECNormalize(&d1, &d1);
                        PSVECSubtract(&v[2], &v[1], &d2);
                        if (PSVECMag(&d2) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d2 = *p;
                        }
                        PSVECNormalize(&d2, &d2);
                        PSVECCrossProduct(&d1, &d2, &d2);
                        if (PSVECMag(&d2) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d2 = *p;
                        }
                        PSVECNormalize(&d2, &d2);
                        if (d2.y >= 0.5f) {
                            tri = floorBase + floorNum++;
                        } else {
                            tri = wallBase + wallNum++;
                        }
                        if (kind == 0) {
                            tri->unk130 = 1;
                        }
                        if (kind == 1) {
                            tri->unk130 = 2;
                        }
                        tri->normal = d2;
                        PSVECCrossProduct(&d1, &tri->normal, &d2);
                        if (PSVECMag(&d2) == 0.0f) {
                            Vec fb = { 1.0f, 1.0f, 1.0f };
                            Vec *p = &fb;

                            d2 = *p;
                        }
                        PSVECNormalize(&d2, &d2);
                        {
                            Vec cen = { 0.0f, 0.0f, 0.0f };
                            Vec *p;

                            cen.x = (v[2].x + (v[0].x + v[1].x)) / 3.0f;
                            cen.y = (v[2].y + (v[0].y + v[1].y)) / 3.0f;
                            cen.z = (v[2].z + (v[0].z + v[1].z)) / 3.0f;
                            p = &cen;
                            tri->center = *p;
                        }
                        MathPlaneRotMtxGet(&d1, &tri->normal, tri->toWorld, 0.0f);
                        PSMTXInverse(tri->toWorld, tri->toLocal);
                        {
                            Vec dn = { 0.0f, -1.0f, 0.0f };
                            Vec *p = &dn;

                            d1 = *p;
                        }
                        PSMTXMultVec(tri->toLocal, &d1, &d1);
                        d1.y = 0.0f;
                        PSMTXMultVec(tri->toWorld, &d1, &tri->p0);
                        maxDist = -10000.0f;
                        for (j = 0; j < 3; j++) {
                            PSVECSubtract(&v[j], &tri->center, &tri->wallPos[j]);
                            tri->edgePos[j] = tri->wallPos[j];
                            tri->edgePos[j].y = 0.0f;
                            dist = PSVECMag(&tri->edgePos[j]);
                            if (maxDist < dist) {
                                maxDist = dist;
                            }
                            PSMTXMultVec(tri->toLocal, &tri->wallPos[j], &tri->wallPos[j]);
                            tri->wallPos[j].y = 0.0f;
                        }
                        tri->radius = maxDist;
                        mat = &hsf->material[face->mat & 0xFFF];
                        if (mat->color[0] == 0 && mat->color[1] == 0 && mat->color[2] == 0xFF) {
                            tri->unk130 |= 0x10;
                        }
                        if (mat->color[0] == 0xFF && mat->color[1] == 0xFF && mat->color[2] == 0) {
                            tri->unk130 |= 0x20;
                        }
                        if (mat->color[0] == 0 && mat->color[1] == 0xFF && mat->color[2] == 0) {
                            tri->unk130 |= 0x40;
                        }
                        for (j = 0; j < 3; j++) {
                            PSVECSubtract(&tri->wallPos[(j + 1) % 3], &tri->wallPos[j], &d1);
                            PSVECNormalize(&d1, &d1);
                            PSVECSubtract(&tri->wallPos[(j + 2) % 3], &tri->wallPos[j], &d2);
                            PSVECNormalize(&d2, &d2);
                            PSVECAdd(&d1, &d2, &tri->wallDir[j]);
                            PSVECNormalize(&tri->wallDir[j], &tri->wallDir[j]);
                            tri->wallDist[j] = PSVECDotProduct(&tri->wallDir[j], &d1);
                            PSVECSubtract(&tri->edgePos[(j + 1) % 3], &tri->edgePos[j], &d1);
                            PSVECNormalize(&d1, &d1);
                            PSVECSubtract(&tri->edgePos[(j + 2) % 3], &tri->edgePos[j], &d2);
                            PSVECNormalize(&d2, &d2);
                            PSVECAdd(&d1, &d2, &tri->edgeDir[j]);
                            PSVECNormalize(&tri->edgeDir[j], &tri->edgeDir[j]);
                            tri->edgeDist[j] = PSVECDotProduct(&tri->edgeDir[j], &d1);
                        }
                    }
                }
            }
        }
    }
}

// NONMATCHING: harmless; only hidden Vec-pointer temp copies differ (verify_14)
void SdStageMachineCol(SdMachine *machine)
{
    SdColMachine *m = (SdColMachine *)machine;
    s32 i;
    Vec prevTire[4];
    s32 cnt[6] = { 0, 0, 0, 0, 0, 0 };
    s32 doneFlag;
    s32 nBlue;
    s32 nYellow;
    s32 nGreen;
    s32 tireCnt; // counted in the original, never read
    Vec mv;
    Vec norm;
    Vec refl;
    Vec tmp;
    Vec axisZ;
    Vec axisY;
    Vec axisX;
    Mtx t;
    float limit;
    float yOfs;
    float scale;
    float mag;
    Vec a;
    Vec savedPos;
    float fade;
    Vec half;
    Vec back;
    s32 gx;
    s32 gz;

    nBlue = 0;
    nYellow = 0;
    nGreen = 0;
    doneFlag = 0;
    if (m->flags & 2) {
        m->pos.y = m->pos.y - m->unk354;
    }
    m->airborne = 1;
    tireCnt = 0;
    PSVECSubtract(&m->pos, &m->prevPos, &mv);
    if (SdStageYOfsWallCheck(&m->pos, &norm, m->unk358) != 0) {
        mv.y = 0.0f;
        C_VECReflect(&mv, &norm, &refl);
        if (m->type == 2) {
            Vec dir = { 0.0f, 0.0f, 0.0f };
            Vec dirCopy;

            dir.x = m->dirMtx[0][2];
            dir.y = m->dirMtx[1][2];
            dir.z = m->dirMtx[2][2];
            dirCopy = dir;
            C_VECReflect(&dirCopy, &norm, &dirCopy);
            dirCopy.y = 0.0f;
            MathPlaneRotMtxGet(&dirCopy, NULL, m->dirMtx, 0.0f);
        }
        if (PSVECDotProduct(&norm, &refl) > 0.05f) {
            if (PSVECMag(&m->hitVel) == 0.0f) {
                Vec one = { 1.0f, 1.0f, 1.0f };

                m->hitVel = one;
            }
            PSVECNormalize(&m->hitVel, &axisZ);
            if (PSVECDotProduct(&norm, &axisZ) < -0.25f && PSVECMag(&m->hitVel) > 1.5f + (float)m->unk28C) {
                HuAudFXPlayVolPan(m->side + 0x563, 0x7F, (m->side << 5) + 0x30);
                SdVibrate(m->side, 0, 5);
            }
            mag = PSVECMag(&m->vel);
            scale = (mag > 10.0f) ? 10.0f : ((mag < 1.0f) ? 1.0f : mag);
            PSVECScale(&refl, &m->vel, scale);
        }
    }
    for (i = 0; i < 4; i++) {
        PSMTXTrans(t, m->tirePos[i].x, m->tirePos[i].y, m->tirePos[i].z);
        PSMTXConcat(m->mtx, t, t);
        {
            Vec tp = { 0.0f, 0.0f, 0.0f };
            Vec *p;

            tp.x = t[0][3];
            tp.y = t[1][3];
            tp.z = t[2][3];
            p = &tp;
            m->tire[i] = *p;
        }
        PSVECAdd(&m->tire[i], &m->pos, &m->tire[i]);
        if (m->unk16C == 0) {
            m->tire[i].y -= m->tireDrop[i];
        }
        m->tireHit[i] = 0;
        prevTire[i] = m->tire[i];
        if (i < 2) {
            yOfs = m->tireOfsF;
        } else {
            yOfs = m->tireOfsB;
        }
        if (SdStageYOfsFloorCheck(&m->tire[i], NULL, yOfs) != 0) {
            m->tireHit[i] = 1;
            m->airborne = m->airTimer = 0;
            PSVECAdd(&m->push, &stageColCurTriangle->p0, &m->push);
            m->tireKind[i] = 0;
            if (stageColCurTriangle->unk130 & 0x10) {
                m->tireKind[i] = 2;
                nBlue++;
            } else if (stageColCurTriangle->unk130 & 0x20) {
                m->tireKind[i] = 3;
                nYellow++;
            } else if (stageColCurTriangle->unk130 & 0x40) {
                m->tireKind[i] = 4;
                nGreen++;
            }
            if (SSYS->stage == 4) {
                m->tireKind[i] = 1;
            } else if (m->tire[i].y - m->tireOfsF < -50.0f) {
                if (SSYS->stage == 2) {
                    m->tireKind[i] = 6;
                } else if (SSYS->stage == 7) {
                    m->tireKind[i] = 5;
                }
            }
            tireCnt++;
            m->tireDrop[i] = 2.0f;
        }
        m->tireDrop[i] *= 1.06f;
        m->tireDrop[i] = (m->tireDrop[i] > 100.0f) ? 100.0f : ((m->tireDrop[i] < 2.0f) ? 2.0f : m->tireDrop[i]);
        PSVECSubtract(&m->tire[i], &prevTire[i], &half);
        PSVECScale(&half, &half, 0.5f);
        PSVECAdd(&prevTire[i], &half, &m->tire[i]);
        if (m->flags & 2) {
            if (SSYS->stage == 0) {
                if (m->tire[i].y - m->tireOfsF < 100.0f) {
                    m->tire[i].y = 100.0f + m->tireOfsF;
                    m->tireHit[i] = 1;
                    m->airborne = m->airTimer = 0;
                }
            } else if ((SSYS->stage == 2 || SSYS->stage == 7) && m->tire[i].y - m->tireOfsF < 0.0f) {
                m->tire[i].y = m->tireOfsF;
                m->tireHit[i] = 1;
                m->airborne = m->airTimer = 0;
            }
        }
    }
    m->tire[2].y = m->tire[2].y + (m->tireOfsF - m->tireOfsB);
    PSVECSubtract(&m->tire[0], &m->tire[2], &axisZ);
    PSVECNormalize(&axisZ, &axisZ);
    PSVECSubtract(&m->tire[1], &m->tire[0], &axisY);
    PSVECNormalize(&axisY, &axisY);
    PSVECCrossProduct(&axisY, &axisZ, &axisX);
    PSVECNormalize(&axisX, &axisX);
    PSVECCrossProduct(&axisX, &axisZ, &axisY);
    PSVECNormalize(&axisY, &axisY);
    if (SSYS->stage < 8) {
        limit = 45.0f;
    } else {
        limit = 65.0f;
    }
    a.y = (float)(180.0 * (atan2((double)m->mtx[0][2], (double)m->mtx[2][2]) / 3.141592653589793));
    PSMTXIdentity(m->mtx);
    PSMTXRotRad(t, 'y', 0.017453292f * a.y);
    PSMTXConcat(m->mtx, t, m->mtx);
    PSMTXRotRad(t, 'y', 0.017453292f * -a.y);
    PSMTXMultVec(t, &axisZ, &axisZ);
    PSMTXMultVec(t, &axisY, &axisY);
    a.x = (float)-(180.0 * (atan2((double)axisZ.y, (double)axisZ.z) / 3.141592653589793));
    a.x = (a.x > limit) ? limit : ((a.x < -limit) ? -limit : a.x);
    fade = 1.0f;
    if (m->airborne != 0) {
        if ((float)++m->airTimer > 120.0f) {
            m->airTimer = 0x78;
        }
        fade = 1.0f - (float)m->airTimer / 120.0f;
    }
    a.x = a.x * fade;
    PSMTXRotRad(t, 'x', 0.017453292f * -a.x);
    PSMTXMultVec(t, &axisY, &axisY);
    a.z = (float)(180.0 * (atan2((double)axisY.y, (double)axisY.x) / 3.141592653589793));
    a.z = (a.z > limit) ? limit : ((a.z < -limit) ? -limit : a.z);
    a.z *= fade;
    PSVECSubtract(&a, &m->ang, &a);
    PSVECScale(&a, &a, 0.5f);
    PSVECAdd(&m->ang, &a, &a);
    PSMTXRotRad(t, 'x', 0.017453292f * a.x);
    PSMTXConcat(m->mtx, t, m->mtx);
    PSMTXRotRad(t, 'z', 0.017453292f * a.z);
    PSMTXConcat(m->mtx, t, m->mtx);
    MathMtxRotGet(m->mtx, &m->rot);
    m->ang.x = a.x;
    m->ang.y = a.y;
    m->ang.z = a.z;
    savedPos = m->pos;
    PSVECScale(&m->tirePos[0], &back, -1.0f);
    PSMTXMultVec(m->mtx, &back, &back);
    PSVECAdd(&back, &m->tire[0], &m->pos);
    m->pos.x = savedPos.x;
    m->pos.z = savedPos.z;
    if (m->flags & 2) {
        m->pos.y = m->pos.y + m->unk354;
    }
    if (m->pos.y < -5000.0f) {
        m->pos.y = -5000.0f;
    }
    if (m->state == 5) {
        m->state = 0;
    }
    for (i = 0; i < 4; i++) {
        PSMTXTrans(t, m->tirePos[i].x, m->tirePos[i].y, m->tirePos[i].z);
        PSMTXConcat(m->mtx, t, t);
        {
            Vec tp = { 0.0f, 0.0f, 0.0f };
            Vec *p;

            tp.x = t[0][3];
            tp.y = t[1][3];
            tp.z = t[2][3];
            p = &tp;
            m->tire[i] = *p;
        }
        PSVECAdd(&m->tire[i], &m->pos, &m->tire[i]);
        if (SSYS->stage == 0) {
            if (i < 2) {
                yOfs = m->tireOfsF;
            } else {
                yOfs = m->tireOfsB;
            }
            if (m->tire[i].y - yOfs < stageWork.half - 25.0f && stageTrialLavaFloorOnF != 0) {
                m->tireKind[i] = m->state = 5;
            } else if (m->tireHit[i] != 0) {
                gx = (s32)(2400.0f + m->tire[i].x) << 7;
                gx = (s32)((float)gx / 4800.0f);
                gx = (gx > 0x7F) ? 0x7F : ((gx < 0) ? 0 : gx);
                gz = (s32)(2400.0f + m->tire[i].z) << 7;
                gz = (s32)((float)gz / 4800.0f);
                gz = (gz > 0x7F) ? 0x7F : ((gz < 0) ? 0 : gz);
                m->tireKind[i] = ((u8 *)stageTrialMapColType)[gx + (gz << 7)];
                if (m->state != 5 && doneFlag == 0) {
                    if (++cnt[((u8 *)stageTrialMapColType)[gx + (gz << 7)]] >= 2) {
                        m->state = ((u8 *)stageTrialMapColType)[gx + (gz << 7)];
                        doneFlag = 1;
                    }
                }
            }
        } else if (m->state != 5) {
            m->state = 0;
            if (nBlue != 0) {
                m->state = 2;
            }
            if (nYellow >= 2) {
                m->state = 3;
            }
            if (nGreen >= 2) {
                m->state = 4;
            }
            if (SSYS->stage == 4) {
                m->state = 1;
            } else if (m->tire[i].y - m->tireOfsF < -50.0f) {
                if (SSYS->stage == 2) {
                    m->state = 4;
                } else if (SSYS->stage == 7) {
                    m->state = 5;
                }
            }
        }
    }
}

s32 fn_1_237D8(SdStageTri *tri, Vec *pos)
{
    Vec diff;
    s32 i;
    float dot;
    Vec *defP;

    if (pos->y > 0.0f) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        PSVECSubtract(pos, &tri->wallPos[i], &diff);
        diff.y = 0.0f;
        if (PSVECMag(&diff) == 0.0f) {
            Vec def = { 1.0f, 1.0f, 1.0f };

            defP = &def;
            diff = *defP;
        }
        PSVECNormalize(&diff, &diff);
        dot = PSVECDotProduct(&tri->wallDir[i], &diff);
        if (dot < tri->wallDist[i]) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_23924(SdStageTri *tri, Vec *pos)
{
    Vec diff;
    s32 i;
    float dot;
    Vec *defP;

    for (i = 0; i < 3; i++) {
        PSVECSubtract(pos, &tri->edgePos[i], &diff);
        diff.y = 0.0f;
        if (PSVECMag(&diff) == 0.0f) {
            Vec def = { 1.0f, 1.0f, 1.0f };

            defP = &def;
            diff = *defP;
        }
        PSVECNormalize(&diff, &diff);
        dot = PSVECDotProduct(&tri->edgeDir[i], &diff);
        if (dot < tri->edgeDist[i]) {
            return 0;
        }
    }
    return 1;
}

s32 SdStageFloorCheck(Vec *pos, Vec *normOut)
{
    if (SSYS->stage == 0) {
        return StageTrialFloorCheck(pos, normOut, 0.0f);
    }
    return StageMainFloorCheck(pos, normOut, 0.0f);
}

s32 SdStageYOfsFloorCheck(Vec *pos, Vec *normOut, float yOfs)
{
    if (SSYS->stage == 0) {
        return StageTrialFloorCheck(pos, normOut, yOfs);
    }
    return StageMainFloorCheck(pos, normOut, yOfs);
}

// NONMATCHING: original holds the inner `upP` pointer in the lowest GPR (after the clamp temps) and reassociates (xi + i%3) - 1; register-only
static s32 StageTrialFloorCheck(Vec *pos, Vec *normOut, float yOfs)
{
    s32 zi;
    s32 xx;
    SdStageTri *nearest;
    s32 i;
    SdStageTri *tri;
    s32 hit;
    s32 xi;
    float minDist;
    float dist;
    Vec local;
    Vec diff;

    hit = 0;
    xi = 48.0f + pos->x / 50.0f;
    zi = 24.0f + pos->z / 100.0f;
    zi = (zi > 0x2F) ? 0x2F : ((zi < 0) ? 0 : zi);
    minDist = 10000.0f;
    for (i = 0; i < 3; i++) {
        xx = xi + i % 3 - 1;
        xx = (xx > 0x5F) ? 0x5F : ((xx < 0) ? 0 : xx);
        tri = (SdStageTri *)stageColMesh + (xx + zi * 0x60);
        PSVECSubtract(pos, &tri->center, &diff);
        dist = PSVECMag(&diff);
        if (minDist > dist) {
            minDist = dist;
            local = diff;
            nearest = tri;
            stageColCurTriangle = nearest;
        }
    }
#ifdef TARGET_PC
    if (minDist == 10000.0f) { /* 10000 units or more away from every triangle: nearest was never set; the sister functions return early here */
        nearest = tri;
        local = diff;
        stageColCurTriangle = nearest;
    }
#endif
    local.y -= yOfs;
    PSMTXMultVec(nearest->toLocal, &local, &local);
    if (local.y <= 0.0f) {
        hit = 1;
        {
            Vec up = { 0.0f, 0.0f, 0.0f };
            Vec *upP;

            up.y = -local.y;
            upP = &up;
            local = *upP;
        }
        PSMTXMultVec(nearest->toWorld, &local, &local);
        PSVECAdd(pos, &local, pos);
        if (normOut != 0) {
            *normOut = nearest->normal;
        }
    }
    return hit;
}

// NONMATCHING: stack order of the block-scope `def` Vec vs `diff` (original has def above diff); logic identical
static s32 StageMainFloorCheck(Vec *pos, Vec *normOut, float yOfs)
{
    Vec flat;
    Vec rotUp;
    Vec local;
    Vec up = { 0.0f, 1.0f, 0.0f };
    SdStageTri *tri;
    s32 i;
    s32 j;
    s32 inside;
    Vec *defP;
    float dot;
    Vec diff;

    for (i = 0; i < stageColFloorNum; i++) {
        tri = (SdStageTri *)stageColMesh + i;
        stageColCurTriangle = tri;
        PSVECSubtract(pos, &tri->center, &local);
        flat = local;
        flat.y = 0.0f;
        if (!(PSVECMag(&flat) - yOfs > tri->radius)) {
            for (j = 0; j < 3; j++) {
                PSVECSubtract(&local, &tri->edgePos[j], &diff);
                diff.y = 0.0f;
                if (PSVECMag(&diff) == 0.0f) {
                    Vec def = { 1.0f, 1.0f, 1.0f };

                    defP = &def;
                    diff = *defP;
                }
                PSVECNormalize(&diff, &diff);
                dot = PSVECDotProduct(&tri->edgeDir[j], &diff);
                if (dot < tri->edgeDist[j]) {
                    inside = 0;
                    goto insideDone;
                }
            }
            inside = 1;
insideDone:
            if (inside != 0) {
                local.y -= yOfs;
                PSMTXMultVec(tri->toLocal, &local, &local);
                PSMTXMultVec(tri->toLocal, &up, &rotUp);
                if (!(local.y > 0.0f)) {
                    PSVECScale(&up, &flat, -local.y / rotUp.y);
                    PSVECAdd(pos, &flat, pos);
                    if (normOut != 0) {
                        *normOut = tri->normal;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

float SdStageDistCalc(Vec pos)
{
    pos.y = -5000.0f;
    if (SSYS->stage == 0) {
        return StageTrialDistCalc(pos);
    }
    return StageMainDistCalc(pos);
}

// NONMATCHING: (xi + i%3) - 1 is reassociated by the compiler differently (subi before add); register-only diff
static inline float StageTrialDistCalc(Vec pos)
{
    Vec scaled;
    Vec rotUp;
    Vec local;
    Vec diff;
    Vec up = { 0.0f, 1.0f, 0.0f };
    SdStageTri *nearest;
    SdStageTri *tri;
    s32 zi;
    s32 xx;
    s32 i;
    s32 xi;
    float minDist;
    float dist;

    xi = 48.0f + pos.x / 50.0f;
    zi = 24.0f + pos.z / 100.0f;
    zi = (zi > 0x2F) ? 0x2F : ((zi < 0) ? 0 : zi);
    minDist = 10000.0f;
    for (i = 0; i < 3; i++) {
        xx = xi + i % 3 - 1;
        xx = (xx > 0x5F) ? 0x5F : ((xx < 0) ? 0 : xx);
        tri = (SdStageTri *)stageColMesh + (xx + zi * 0x60);
        PSVECSubtract(&pos, &tri->center, &diff);
        dist = PSVECMag(&diff);
        if (minDist > dist) {
            minDist = dist;
            local = diff;
            nearest = tri;
        }
    }
    if (minDist == 10000.0f) {
        return -10000.0f;
    }
    PSMTXMultVec(nearest->toLocal, &local, &local);
    PSMTXMultVec(nearest->toLocal, &up, &rotUp);
    PSVECScale(&up, &scaled, -local.y / rotUp.y);
    PSVECAdd(&pos, &scaled, &pos);
    return pos.y;
}

// NONMATCHING: stack order of the block-scope `def` Vec vs `diff` (original has def above diff); logic identical
static inline float StageMainDistCalc(Vec pos)
{
    Vec flat;
    Vec rotUp;
    Vec local;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec diff;
    Vec *defP;
    SdStageTri *tri;
    s32 i;
    s32 j;
    s32 inside;
    float dot;

    for (i = 0; i < stageColFloorNum; i++) {
        tri = (SdStageTri *)stageColMesh + i;
        PSVECSubtract(&pos, &tri->center, &local);
        flat = local;
        flat.y = 0.0f;
        if (!(PSVECMag(&flat) > tri->radius)) {
            for (j = 0; j < 3; j++) {
                PSVECSubtract(&local, &tri->edgePos[j], &diff);
                diff.y = 0.0f;
                if (PSVECMag(&diff) == 0.0f) {
                    Vec def = { 1.0f, 1.0f, 1.0f };

                    defP = &def;
                    diff = *defP;
                }
                PSVECNormalize(&diff, &diff);
                dot = PSVECDotProduct(&tri->edgeDir[j], &diff);
                if (dot < tri->edgeDist[j]) {
                    inside = 0;
                    goto insideDone;
                }
            }
            inside = 1;
insideDone:
            if (inside != 0) {
                PSMTXMultVec(tri->toLocal, &local, &local);
                PSMTXMultVec(tri->toLocal, &up, &rotUp);
                PSVECScale(&up, &flat, -local.y / rotUp.y);
                PSVECAdd(&pos, &flat, &pos);
                return pos.y;
            }
        }
    }
    return -10000.0f;
}

float SdStageRadiusCalc(void)
{
    if (SSYS->stage == 0) {
        return stageWork.half - 25.0f;
    }
    if (SSYS->stage == 2 || SSYS->stage == 7) {
        return -25.0f;
    }
    return -10000.0f;
}

void SdStageSprPosGet(s32 *type, Vec *out)
{
    float y;

    *type = stageDataTbl[SSYS->stage].type;
    out->x = stageDataTbl[SSYS->stage].sizeX;
    out->z = stageDataTbl[SSYS->stage].sizeZ;
    if (SSYS->stage == 0) {
        y = stageWork.half - 25.0f;
    } else if (SSYS->stage == 2 || SSYS->stage == 7) {
        y = -25.0f;
    } else {
        y = -10000.0f;
    }
    out->y = y;
}

s32 SdStageWallCheck(Vec *pos, Vec *normOut)
{
    if (SSYS->stage == 0) {
        return StageTrialWallCheck(pos, normOut, 0.0f);
    }
    return StageMainWallCheck(pos, normOut, 0.0f);
}

s32 SdStageYOfsWallCheck(Vec *pos, Vec *normOut, float radius)
{
    if (SSYS->stage == 0) {
        return StageTrialWallCheck(pos, normOut, radius);
    }
    return StageMainWallCheck(pos, normOut, radius);
}

static s32 StageTrialWallCheck(Vec *pos, Vec *normOut, float radius)
{
    s32 hit;

    hit = 0;
    if (pos->x + radius >= 2350.0f) {
        if (normOut != 0) {
            Vec n = { -1.0f, 0.0f, 0.0f };
            Vec *np = &n;

            *normOut = *np;
        }
        pos->x = 2350.0f - radius;
        hit = 1;
    } else if (pos->x - radius <= -2350.0f) {
        if (normOut != 0) {
            Vec n = { 1.0f, 0.0f, 0.0f };
            Vec *np = &n;

            *normOut = *np;
        }
        pos->x = -2350.0f + radius;
        hit = 1;
    }
    if (pos->z + radius >= 2350.0f) {
        if (normOut != 0) {
            Vec n = { 0.0f, 0.0f, -1.0f };
            Vec *np = &n;

            *normOut = *np;
        }
        pos->z = 2350.0f - radius;
        hit = 1;
    } else if (pos->z - radius <= -2350.0f) {
        if (normOut != 0) {
            Vec n = { 0.0f, 0.0f, 1.0f };
            Vec *np = &n;

            *normOut = *np;
        }
        pos->z = -2350.0f + radius;
        hit = 1;
    }
    return hit;
}

// NONMATCHING: register/stack layout differs
static s32 StageMainWallCheck(Vec *pos, Vec *normOut, float radius)
{
    Vec flat;
    Vec p;
    Vec rotN;
    Vec nrm;
    Vec local;
    Vec cp;
    Vec diff;
    Vec *defP;
    SdStageTri *tri;
    float maxR;
    s32 hit;
    s32 i;
    s32 j;
    s32 ok;
    float dot;

    if (stageDataTbl[SSYS->stage].type == 1) {
        p = *pos;
        flat = p;
        flat.y = 0.0f;
        maxR = stageDataTbl[SSYS->stage].sizeX;
        if (PSVECMag(&flat) + radius > maxR) {
            PSVECNormalize(&flat, &flat);
            PSVECScale(&flat, pos, maxR - radius);
            pos->y = p.y;
            if (normOut != 0) {
                PSVECScale(&flat, normOut, -1.0f);
            }
            return 1;
        }
        return 0;
    }
    hit = 0;
    for (i = 0; i < stageColWallNum; i++) {
        tri = (SdStageTri *)stageColWall + i;
        {
            Vec t = { 0.0f, 0.0f, 0.0f };

            t.x = pos->x;
            t.y = pos->y;
            t.z = pos->z;
            local = t;
        }
        PSVECSubtract(&local, &tri->center, &local);
        PSMTXMultVec(tri->toLocal, &local, &local);
        local.y -= radius;
        if ((tri->unk130 & 2) != 0 || !(local.y < -40.0f)) {
            {
                Vec n = { 0.0f, 0.0f, 0.0f };

                n.x = tri->normal.x;
                n.z = tri->normal.z;
                nrm = n;
            }
            PSVECNormalize(&nrm, &nrm);
            PSMTXMultVec(tri->toLocal, &nrm, &rotN);
            if ((tri->unk130 & 2) == 0) {
                if (local.y > 0.0f) {
                    ok = 0;
                } else {
                    for (j = 0; j < 3; j++) {
                        PSVECSubtract(&local, &tri->wallPos[j], &diff);
                        diff.y = 0.0f;
                        if (PSVECMag(&diff) == 0.0f) {
                            Vec def = { 1.0f, 1.0f, 1.0f };

                            defP = &def;
                            diff = *defP;
                        }
                        PSVECNormalize(&diff, &diff);
                        dot = PSVECDotProduct(&tri->wallDir[j], &diff);
                        if (dot < tri->wallDist[j]) {
                            ok = 0;
                            goto wallDone;
                        }
                    }
                    ok = 1;
wallDone:;
                }
                if (ok != 0) {
                    goto hitwall;
                }
            } else if (!(local.y > 0.0f)) {
hitwall:
                if (normOut != 0) {
                    *normOut = nrm;
                }
                PSVECScale(&nrm, &nrm, (-local.y - 1.0f) / rotN.y);
                PSVECAdd(pos, &nrm, pos);
                hit = 1;
            }
        }
    }
    if (hit == 1) {
        return 1;
    }
    return 0;
}

float SdStageEdgeDistGet(Vec pos)
{
    return SdStageEdgeDistRadiusGet(pos, 0.0f);
}

float SdStageEdgeDistRadiusGet(Vec pos, float radius)
{
    Vec size;
    float dx;
    float y;
    float dz;
    s32 type;

    type = stageDataTbl[SSYS->stage].type;
    size.x = stageDataTbl[SSYS->stage].sizeX;
    size.z = stageDataTbl[SSYS->stage].sizeZ;
    if (SSYS->stage == 0) {
        y = stageWork.half - 25.0f;
    } else if (SSYS->stage == 2 || SSYS->stage == 7) {
        y = -25.0f;
    } else {
        y = -10000.0f;
    }
    size.y = y;
    size.x += radius;
    size.z += radius;
    pos.y = 0.0f;
    if (type == 0) {
        if (pos.x < 0.0f) {
            pos.x *= -1.0f;
        }
        if (pos.z < 0.0f) {
            pos.z *= -1.0f;
        }
        dx = size.x - pos.x;
        dz = size.z - pos.z;
        if (dx <= dz) {
            return dx;
        }
        return dz;
    }
    dx = PSVECMag(&pos);
    return size.x - dx;
}

// NONMATCHING: inlined Trial/Main dist calc, register/stack layout differs - logic verified
void SdStageRandomPosGet(Vec *out, float ofs)
{
    Vec rnd = { 0.0f, 0.0f, 0.0f };
    Vec size;
    Vec p;
    Mtx rotMtx;
    s32 type;
    float y;

    type = stageDataTbl[SSYS->stage].type;
    size.x = stageDataTbl[SSYS->stage].sizeX;
    size.z = stageDataTbl[SSYS->stage].sizeZ;
    size.y = SdStageRadiusCalc();
    size.x += ofs;
    size.z += ofs;
    if (type == 0) {
        rnd.x = -size.x + frandmod(2.0f * size.x);
        rnd.z = -size.z + frandmod(2.0f * size.z);
    } else {
        rnd.x = frandmod(size.x);
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * frandmod(360));
        PSMTXMultVec(rotMtx, &rnd, &rnd);
    }
    p.x = rnd.x;
    p.y = rnd.y;
    p.z = rnd.z;
    p.y = -5000.0f;
    if (SSYS->stage == 0) {
        y = StageTrialDistCalc(p);
    } else {
        y = StageMainDistCalc(p);
    }
    rnd.y = y;
    out->x = rnd.x;
    out->y = rnd.y;
    out->z = rnd.z;
}

#pragma dont_inline on
s32 SdStageObjHitCheck(Vec pos, float radius)
{
    return SdStageObjHitCheck2(pos, radius, 0);
}

s32 SdStageBaseObjHitCheck(Vec pos, float radius)
{
    return SdStageBaseObjHitCheck2(pos, radius, 0);
}

s32 SdStageObjHitCheck2(Vec pos, float radius, s32 mark)
{
    Vec diff;
    Vec orig;
    float dist;
    s32 i;
    SdStageObj *obj;

    if (SSYS->objP == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        obj = &SSYS->objP[i];
        if (obj->model != -1 && obj->active != 0) {
            PSVECAdd(&obj->pos, &obj->data->ofs, &diff);
            PSVECSubtract(&pos, &diff, &diff);
            orig = diff;
            if (obj->data->type == 1) {
                diff.y = 0.0f;
            }
            dist = PSVECMag(&diff);
            if (!(dist > radius + obj->radius)) {
                if (mark == 1) {
                    if (obj->data->type != 1 || (!(orig.y < 0.0f) && !(orig.y > obj->height))) {
                        obj->hit = 1;
                    } else {
                        continue;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

s32 SdStageBaseObjHitCheck2(Vec pos, float radius, s32 mark)
{
    Vec diff;
    Vec orig;
    float dist;
    s32 i;
    SdStageObj *obj;

    if (SSYS->objP == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        obj = &SSYS->objP[i];
        if (obj->model != -1) {
            PSVECAdd(&obj->pos, &obj->data->ofs, &diff);
            PSVECSubtract(&pos, &diff, &diff);
            orig = diff;
            if (obj->data->type == 1) {
                diff.y = 0.0f;
            }
            dist = PSVECMag(&diff);
            if (!(dist > radius + obj->data->size.x)) {
                if (mark == 1) {
                    if (obj->data->type != 1 || (!(orig.y < 0.0f) && !(orig.y > obj->data->size.y))) {
                        obj->hit = 1;
                    } else {
                        continue;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
#pragma dont_inline reset

// NONMATCHING: original keeps one more callee-saved pointer (savegpr_26) and a different Vec temp layout; logic identical
static void StageRabbitUpdate(void)
{
    s32 i;
    SdMachine *mach;
    SdColMachine *mc;
    Vec rpos;
    Vec v;
    Vec vCopy;
    Vec d;
    float dist;
    float rel;

    if (SSYS->mode == 2 && SdRabbitDoneCheck() == 0 && SdRabbitCheck() != 0) {
        SdRabbitPosGet(&rpos);
        for (i = 0; i < 2; i++) {
            mach = &((SdSys *)sys)->machine[i];
            mc = (SdColMachine *)mach;
            v = mc->pos;
            if (!((v.y - mc->unk354) > (90.0f + rpos.y)) && !((v.y + mc->unk35C) < rpos.y)) {
                PSVECSubtract(&v, &rpos, &v);
                vCopy = v;
                v.y = 0.0f;
                dist = PSVECMag(&v);
                if (!(dist > 100.0f + mc->unk358)) {
                    PSVECSubtract(&mc->prevPos, &rpos, &d);
                    rel = PSVECMag(&d);
                    PSVECSubtract(&mc->pos, &rpos, &d);
                    rel = rel - PSVECMag(&d);
                    if (PSVECMag(&v) == 0.0f) {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *pp = &one;

                        v = *pp;
                    }
                    PSVECNormalize(&v, &v);
                    PSVECScale(&v, &v, (100.0f + mc->unk358) - dist);
                    mc->pos.x = mc->pos.x + v.x;
                    mc->pos.z = mc->pos.z + v.z;
                    if (PSVECMag(&v) == 0.0f) {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *pp = &one;

                        v = *pp;
                    }
                    PSVECNormalize(&v, &v);
                    if (rel < 5.0f) {
                        rel = 5.0f;
                    }
                    PSVECScale(&v, &v, 0.5f * rel);
                    {
                        Vec pv = { 0.0f, 0.0f, 0.0f };
                        Vec *pp;

                        pv.x = v.x;
                        pv.z = v.z;
                        pp = &pv;
                        mc->vel = *pp;
                    }
                }
            }
        }
    }
}

void SdParticleCameraSet(s32 side)
{
    s32 i;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;

    particle = Hu3DData[SSYS->mdl19C].hookData;
    data = particle->data + SSYS->unkFE8;
    for (i = 0; i < 0x1FE; i++) {
        data[i].cameraBit = sdCameraBitTbl[side];
    }
}

static s32 auxATbl[8] = { 0, 0, 0, 0, 3, 3, 0, 4 };

void SdStageUpdate(void)
{
    Vec unused = { 0.707f, 0.0f, -0.707f };
    float t;
    float wave;

    if (stageLavaModelId != -1) {
        stageWork.frame++;
        t = stageWork.frame;
        wave = (1.0 + sin(3.141592653589793 * (4.0f * t) / 180.0)) / 2.0;
        Hu3DModelAmbSet(stageLavaModelId, wave, wave, wave);
        t = t / 4.0f;
        wave = (1.0 + sin(3.141592653589793 * t / 180.0)) / 2.0;
        stageWork.st[0][0] = 0.25f * wave;
        stageWork.st[0][1] = 0.25f * wave;
        stageWork.st[1][0] = 1.0f - 0.25f * wave;
        stageWork.st[1][1] = 0.25f * wave;
        stageWork.st[2][0] = 0.25f * wave;
        stageWork.st[2][1] = 1.0f - 0.25f * wave;
        stageWork.st[3][0] = 1.0f - 0.25f * wave;
        stageWork.st[3][1] = 1.0f - 0.25f * wave;
        DCStoreRangeNoSync(stageWork.st[0], 8);
        DCStoreRangeNoSync(stageWork.st[1], 8);
        DCStoreRangeNoSync(stageWork.st[2], 8);
        DCStoreRangeNoSync(stageWork.st[3], 8);
    }
    if (MgSeqModeGet() >= 5) {
        StageRabbitUpdate();
        StageObjUpdate();
    }
    SSYS->frame++;
    if (SSYS->stage == 7) {
        Stage07SmokeMain();
    }
}

void SdAuxSet(void)
{
    HuAudAUXSet(auxATbl[SSYS->stage], 1);
}

void SdStageObjCreate(void)
{
    StageDataClose();
    SSYS->objActive = 1;
    SSYS->objP = HuMemDirectMallocNum(HEAP_HEAP, 0x380, 0x10000000);
    memset(SSYS->objP, 0, 0x380);
    if (SSYS->stage == 0) {
        StageTrialObjCreate();
    } else {
        StageMainObjCreate();
    }
    SdMachineParticleKill();
    SdMachineParticleCreate();
}

// NONMATCHING: harmless; original reads the map type before computing pos.y (pure reads, same values) and keeps
// tri pointer in a register (verify_14)
static void StageTrialObjCreate(void)
{
    s32 *occ;
    s32 i;
    s32 tries = 0;
    s32 gx;
    s32 gz;
    s32 cx;
    s32 cz;
    s32 kind;
    SdStageObj *obj;
    Vec pos;
    Vec d;
    float shadowScale;
    float z;

    occ = HuMemDirectMallocNum(HEAP_HEAP, 0x400, 0x10000000);
    memset(occ, 0, 0x380);
    for (i = 0; i < 8; i++) {
        tries = 0;
        obj = &SSYS->objP[i];
        obj->model = obj->mdl18 = obj->mdl16 = -1;
        obj->mot1A = obj->mot1C = -1;
        obj->flameIdx0 = obj->flameIdx1 = -1;
        if (SSYS->mode == 0 || i < 1 || i >= 3) {
            if (i < 6) {
                while (++tries < 10) {
                    gx = rand8() % 8;
                    if (i < 4) {
                        gx = gx + 2;
                    } else {
                        gx = gx + 6;
                    }
                    gx = (gx > 0x10) ? 0x10 : ((gx < 0) ? 0 : gx);
                    gz = rand8() % 8;
                    if (i < 4) {
                        gz = gz + 2;
                    } else {
                        gz = gz + 6;
                    }
                    gz = (gz > 0x10) ? 0x10 : ((gz < 0) ? 0 : gz);
                    {
                        Vec p0 = { 0.0f, 0.0f, 0.0f };

                        pos = p0;
                    }
                    pos.x = (150.0f + 3.0f * (100.0f * (float)gx)) - 2400.0f;
                    pos.z = (150.0f + 3.0f * (100.0f * (float)gz)) - 2400.0f;
                    cx = 48.0f + pos.x / 50.0f;
                    cz = 24.0f + pos.z / 100.0f;
                    pos.y = ((SdStageTri *)stageColMesh)[cx + cz * 0x60].center.y;
                    if (((stageTrialMap[gx + gz * 0x10] >> 4) & 0xF) < 3 && occ[gx + gz * 0x10] == 0 && !(pos.y < 100.0f)) {
                        PSVECSubtract(&((SdSys *)sys)->machine[0].pos, &pos, &d);
                        d.y = 0.0f;
                        if (!(PSVECMag(&d) < 300.0f + ((SdSys *)sys)->machine[0].unk358)) {
                            PSVECSubtract(&((SdSys *)sys)->machine[1].pos, &pos, &d);
                            d.y = 0.0f;
                            if (!(PSVECMag(&d) < 300.0f + ((SdSys *)sys)->machine[1].unk358)) {
                                break;
                            }
                        }
                    }
                }
            } else {
                Vec p0 = { 0.0f, 0.0f, 0.0f };
                Vec *pp = &p0;

                pos = *pp;
            }
            if (tries < 10) {
                if (i < 6) {
                    kind = rand8() % 4;
                } else if (i == 6) {
                    kind = 4;
                } else {
                    kind = 5;
                }
                obj->model = Hu3DModelCreate(HuDataSelHeapReadNum(objModelFile[kind], 0x10000000, HEAP_MODEL));
                if (kind == 1 || kind == 2) {
                    Hu3DModelAttrSet(obj->model, 0x40000001);
                    Hu3DMotionSpeedSet(obj->model, 1.0f);
                    obj->mdl16 = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC006C, 0x10000000, HEAP_MODEL));
                    Hu3DModelHookSet(obj->model, "itemhook_c", obj->mdl16);
                    Hu3DModelAttrSet(obj->mdl16, 1);
                    Hu3DModelAttrSet(obj->mdl16, 0x40000001);
                    Hu3DModelLayerSet(obj->mdl16, 3);
                    Hu3DModelCameraSet(obj->mdl16, 3);
                    Hu3DMotionSpeedSet(obj->mdl16, 1.0f);
                    if (kind == 1) {
                        Hu3DModelScaleSet(obj->mdl16, 1.5f, 1.5f, 1.5f);
                        obj->mot1A = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiMotTbl[0], 0x10000000, HEAP_MODEL));
                        obj->mot1C = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiMotTbl[1], 0x10000000, HEAP_MODEL));
                    } else {
                        Hu3DModelScaleSet(obj->mdl16, 2.0f, 2.0f, 2.0f);
                        obj->mot1A = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiBigMotTbl[0], 0x10000000, HEAP_MODEL));
                        obj->mot1C = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiBigMotTbl[1], 0x10000000, HEAP_MODEL));
                    }
                    Hu3DMotionSet(obj->model, obj->mot1A);
                }
                obj->kind = kind;
                obj->data = &objDataTbl[kind];
                obj->pos = pos;
                obj->active = 1;
                *(Vec *)&obj->radius = obj->data->size; // radius/height/depth are consecutive
                obj->unk60 = obj->data->unk28;
                Hu3DModelPosSetV(obj->model, &pos);
                Hu3DModelLayerSet(obj->model, 0);
                Hu3DModelCameraSet(obj->model, 3);
                if (obj->kind == 0) {
                    Hu3DModelScaleSet(obj->model, 3.0f, 3.0f, 3.0f);
                }
                obj->mdl18 = Hu3DModelLink(SSYS->mdl1EC);
                shadowScale = (2.0f * obj->radius) / 100.0f;
                Hu3DModelShadowSet(obj->mdl18);
                Hu3DModelPosSetV(obj->mdl18, &pos);
                Hu3DModelScaleSet(obj->mdl18, shadowScale, 1.0f, shadowScale);
                Hu3DModelLayerSet(obj->mdl18, 3);
                Hu3DModelCameraSet(obj->mdl18, 3);
                Hu3DModelAttrReset(obj->mdl18, 1);
                Hu3DModelAttrSet(obj->mdl18, 8);
                occ[gx + gz * 0x10] = 1;
                if (i >= 6) {
                    Hu3DModelScaleSet(obj->model, 1.5f, 1.5f, 1.5f);
                    Hu3DModelAttrSet(obj->model, 1);
                    Hu3DModelAttrSet(obj->mdl18, 1);
                }
            }
        }
    }
    HuMemDirectFree(occ);
}

// NONMATCHING: harmless; retry loop shape (tries++ at loop head vs jump into increment), original hoists minY+24 into
// a variable, dead flag r26 (verify_14)
static void StageMainObjCreate(void)
{
    s32 i;
    s32 tries = 0;
    s32 kind;
    SdStageObj *obj;
    Vec pos;
    Vec d;
    Vec posCopy;
    float minY;
    float margin;
    float shadowScale;
    float mag;

    if (SSYS->stage == 0) {
        minY = stageWork.half - 25.0f;
    } else if (SSYS->stage == 2 || SSYS->stage == 7) {
        minY = -25.0f;
    } else {
        minY = -10000.0f;
    }
    for (i = 0; i < 8; i++) {
        obj = &SSYS->objP[i];
        obj->model = obj->mdl18 = obj->mdl16 = -1;
        obj->mot1A = obj->mot1C = -1;
        obj->flameIdx0 = obj->flameIdx1 = -1;
    }
    if (((SdSys *)sys)->machine[0].unk358 > ((SdSys *)sys)->machine[1].unk358) {
        margin = 2.0f * ((SdSys *)sys)->machine[0].unk358;
    } else {
        margin = 2.0f * ((SdSys *)sys)->machine[1].unk358;
    }
    for (i = 0; i < 8; i++) {
        if ((SSYS->mode == 0 && SSYS->stage != 7) || i < 3 || i >= 6) {
            tries = 0;
            obj = &SSYS->objP[i];
            if (i < 6) {
                while (++tries < 10) {
                    SdStageRandomPosGet(&pos, -(150.0f + margin));
                    if (pos.y == -10000.0f) {
                        continue;
                    }
                    if (pos.y < minY + 24.0f) {
                        continue;
                    }
                    PSVECSubtract(&((SdSys *)sys)->machine[0].pos, &pos, &d);
                    d.y = 0.0f;
                    if (PSVECMag(&d) < 300.0f + ((SdSys *)sys)->machine[0].unk358) {
                        continue;
                    }
                    PSVECSubtract(&((SdSys *)sys)->machine[1].pos, &pos, &d);
                    d.y = 0.0f;
                    if (PSVECMag(&d) < 300.0f + ((SdSys *)sys)->machine[1].unk358) {
                        continue;
                    }
                    if (SSYS->stage == 7) {
                        d = pos;
                        d.y = 0.0f;
                        mag = PSVECMag(&d);
                        if (mag < 1000.0f + obj->radius || mag > 2450.0f - obj->radius) {
                            continue;
                        }
                    }
                    posCopy = pos;
                    if (SdStageObjHitCheck(posCopy, 150.0f + margin) != 0) {
                        continue;
                    }
                    break;
                }
            } else {
                Vec p0 = { 0.0f, 0.0f, 0.0f };
                Vec *pp = &p0;

                pos = *pp;
            }
            if (tries < 10) {
                if (i < 6) {
                    if (SSYS->stage == 2 || SSYS->stage == 5 || SSYS->stage == 7) {
                        kind = (rand8() % 2) * 3;
                    } else {
                        kind = rand8() % 4;
                    }
                } else if (i == 6) {
                    kind = 4;
                } else {
                    kind = 5;
                }
                obj->model = Hu3DModelCreate(HuDataSelHeapReadNum(objModelFile[kind], 0x10000000, HEAP_MODEL));
                if (kind == 1 || kind == 2) {
                    Hu3DModelAttrSet(obj->model, 0x40000001);
                    Hu3DMotionSpeedSet(obj->model, 1.0f);
                    obj->mdl16 = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC006C, 0x10000000, HEAP_MODEL));
                    Hu3DModelHookSet(obj->model, "itemhook_c", obj->mdl16);
                    Hu3DModelAttrSet(obj->mdl16, 1);
                    Hu3DModelAttrSet(obj->mdl16, 0x40000001);
                    Hu3DModelLayerSet(obj->mdl16, 3);
                    Hu3DModelCameraSet(obj->mdl16, 3);
                    Hu3DMotionSpeedSet(obj->mdl16, 1.0f);
                    if (kind == 1) {
                        Hu3DModelScaleSet(obj->mdl16, 1.5f, 1.5f, 1.5f);
                        obj->mot1A = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiMotTbl[0], 0x10000000, HEAP_MODEL));
                        obj->mot1C = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiMotTbl[1], 0x10000000, HEAP_MODEL));
                    } else {
                        Hu3DModelScaleSet(obj->mdl16, 2.0f, 2.0f, 2.0f);
                        obj->mot1A = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiBigMotTbl[0], 0x10000000, HEAP_MODEL));
                        obj->mot1C = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(objBomheiBigMotTbl[1], 0x10000000, HEAP_MODEL));
                    }
                    Hu3DMotionSet(obj->model, obj->mot1A);
                }
                obj->kind = kind;
                obj->data = &objDataTbl[kind];
                obj->pos = pos;
                obj->active = 1;
                *(Vec *)&obj->radius = obj->data->size; // radius/height/depth are consecutive
                obj->unk60 = obj->data->unk28;
                Hu3DModelPosSetV(obj->model, &pos);
                Hu3DModelLayerSet(obj->model, 0);
                Hu3DModelCameraSet(obj->model, 3);
                if (obj->kind == 0) {
                    Hu3DModelScaleSet(obj->model, 3.0f, 3.0f, 3.0f);
                }
                obj->mdl18 = Hu3DModelLink(SSYS->mdl1EC);
                shadowScale = (2.0f * obj->radius) / 100.0f;
                Hu3DModelShadowSet(obj->mdl18);
                Hu3DModelPosSetV(obj->mdl18, &pos);
                Hu3DModelScaleSet(obj->mdl18, shadowScale, 1.0f, shadowScale);
                Hu3DModelLayerSet(obj->mdl18, 3);
                Hu3DModelCameraSet(obj->mdl18, 3);
                Hu3DModelAttrReset(obj->mdl18, 1);
                Hu3DModelAttrSet(obj->mdl18, 8);
                if (i >= 6) {
                    obj->active = 0;
                    Hu3DModelAttrSet(obj->model, 1);
                    Hu3DModelScaleSet(obj->model, 1.5f, 1.5f, 1.5f);
                    Hu3DModelAttrSet(obj->mdl18, 1);
                }
            }
        }
    }
}

static void StageDataClose(void)
{
    s32 i;
    SdStageObj *obj;

    if (SSYS->objActive != 0) {
        for (i = 0; i < 8; i++) {
            obj = &SSYS->objP[i];
            if (obj->mot1A != -1) {
                Hu3DMotionSet(obj->model, -1);
                Hu3DMotionKill(obj->mot1A);
                Hu3DMotionKill(obj->mot1C);
                obj->mot1A = obj->mot1C = -1;
            }
            if (obj->mdl16 != -1) {
                Hu3DModelHookReset(obj->model);
                Hu3DModelKill(obj->mdl16);
            }
            if (obj->model != -1) {
                Hu3DModelKill(obj->model);
            }
            if (obj->mdl18 != -1) {
                Hu3DModelKill(obj->mdl18);
            }
            obj->model = obj->mdl18 = obj->mdl16 = -1;
        }
        HuMemDirectFree(SSYS->objP);
        SSYS->objP = NULL;
    }
    SSYS->objActive = 0;
}

static void StageDokanUpdate(SdStageObj *obj);
static void StageTogezoUpdate(SdStageObj *obj);
static void StageBomheiBigUpdate(SdStageObj *obj);
static void StageKinokoUpdate(SdStageObj *obj);
static void StageNKinokoUpdate(SdStageObj *obj);

static void (*objUpdateFuncTbl[6])(SdStageObj *) = {
    StageDokanUpdate, StageBomheiUpdate, StageBomheiBigUpdate, StageTogezoUpdate, StageKinokoUpdate, StageNKinokoUpdate,
};

static void StageObjUpdate(void)
{
    s32 i;
    SdStageObj *obj;

    if (SSYS->objP != 0) {
        if (MgTimerValueGet(SSYS->timer) == 3600.0f || MgTimerValueGet(SSYS->timer) == 1800.0f) {
            if (rand8() % 10 == 0) {
                SSYS->objP[7].state = 1;
            } else {
                SSYS->objP[6].state = 1;
            }
        }
        for (i = 0; i < 8; i++) {
            obj = &SSYS->objP[i];
            if (obj->model != -1) {
                objUpdateFuncTbl[obj->kind](obj);
                StageUpdateFire(obj);
            }
        }
    }
}

static void StageDokanUpdate(SdStageObj *obj)
{
    StageObjCol(obj);
}

static void StageTogezoUpdate(SdStageObj *obj)
{
    StageObjCol(obj);
}

// NONMATCHING: stack slot order of the block-scope Vec temps (original puts later blocks lower); same code otherwise
static void StageBomheiUpdate(SdStageObj *obj)
{
    float scale;

    switch (obj->state) {
        case 0:
            obj->unk60 = 0;
            if (MgSeqModeGet() == 5 && (obj->hit != 0 || !(++obj->timer < obj->data->hp))) {
                Hu3DMotionSet(obj->model, obj->mot1C);
                Hu3DMotionTimeSet(obj->model, 0.0f);
                Hu3DModelAttrReset(obj->mdl16, 1);
                Hu3DMotionTimeSet(obj->mdl16, 0.0f);
                obj->state++;
                obj->timer = 0;
            }
            StageObjCol(obj);
            return;
        case 1:
            if (MgSeqModeGet() == 5) {
                if ((float)(++obj->timer) >= 60.0f) {
                    if (obj->kind == 1) {
                        SdImpactStart(0x557, obj->pos, 1.0f, 1, obj->data->unk24);
                    } else {
                        SdImpactStart(0x559, obj->pos, 1.0f, 1, obj->data->unk24);
                    }
                    Hu3DModelAttrSet(obj->model, 1);
                    Hu3DModelAttrSet(obj->mdl18, 1);
                    Hu3DModelAttrSet(obj->mdl16, 1);
                    Hu3DMotionSet(obj->model, obj->mot1A);
                    Hu3DMotionTimeSet(obj->model, 0.0f);
                    Hu3DModelScaleSet(obj->model, 0.0f, 0.0f, 0.0f);
                    Hu3DModelScaleSet(obj->mdl18, 0.0f, 0.0f, 0.0f);
                    SdModelGlowSet(obj->model);
                    obj->unk60 = 1;
                    StageCreateDust(obj, obj->data->unk24 / 450.0f);
                    obj->timer = 0;
                    obj->state++;
                }
            }
            StageObjCol(obj);
            return;
        case 2:
            if (MgSeqModeGet() == 5) {
                scale = obj->data->size.x + ((float)obj->timer * (obj->data->unk24 - obj->data->size.x)) / 15.0f;
                {
                    Vec sz = { 0.0f, 0.0f, 0.0f };
                    Vec *p;

                    sz.x = scale;
                    sz.y = scale;
                    sz.z = scale;
                    p = &sz;
                    *(Vec *)&obj->radius = *p;
                }
                StageObjCol(obj);
                if ((float)(++obj->timer) >= 15.0f) {
                    obj->active = 0;
                    obj->timer = 0;
                    obj->state++;
                    return;
                }
            }
            return;
        case 3:
            if (MgSeqModeGet() == 5) {
                obj->hit = obj->unk60 = 0;
                *(Vec *)&obj->radius = obj->data->size; // radius/height/depth are consecutive
                if (++obj->timer >= obj->data->maxHp) {
                    Hu3DModelAttrReset(obj->model, 1);
                    Hu3DModelAttrReset(obj->mdl18, 1);
                    obj->active = 1;
                    obj->timer = 0;
                    obj->state++;
                    return;
                }
            }
            break;
        case 4:
            if (MgSeqModeGet() == 5) {
                obj->timer++;
                scale = (float)obj->timer / 60.0f;
                Hu3DModelScaleSet(obj->model, scale, scale, scale);
                scale = scale * ((2.0f * obj->data->size.x) / 100.0f);
                Hu3DModelScaleSet(obj->mdl18, scale, scale, scale);
                if (scale <= 0.0f) {
                    scale = 0.01f;
                }
                {
                    Vec sz = { 0.0f, 0.0f, 0.0f };
                    Vec *p;

                    sz.x = obj->data->size.x * scale;
                    sz.y = obj->data->size.y * scale;
                    sz.z = obj->data->size.z * scale;
                    p = &sz;
                    *(Vec *)&obj->radius = *p;
                }
            }
            StageObjCol(obj);
            if (MgSeqModeGet() == 5) {
                if ((float)obj->timer >= 60.0f) {
                    Hu3DModelScaleSet(obj->model, 1.0f, 1.0f, 1.0f);
                    scale = (2.0f * obj->data->size.x) / 100.0f;
                    Hu3DModelScaleSet(obj->mdl18, scale, scale, scale);
                    obj->hit = 0;
                    obj->state = obj->timer = 0;
                }
            }
            break;
    }
}

static void StageBomheiBigUpdate(SdStageObj *obj)
{
    StageBomheiUpdate(obj);
}

// NONMATCHING: harmless; original inlines StageTrialDistCalc with stack-held clamp temps, ours hand-expanded (verify_14)
static void StageKinokoUpdate(SdStageObj *obj)
{
    s32 tries;
    s32 winner;
    s32 side;
    s32 i;
    s32 gx;
    s32 gz;
    s32 cx;
    s32 cz;
    float best;
    float dist;
    float floorY;
    float other;
    SdStageTri *tri;
    SdStageTri *nearest;
    Vec a;
    Vec b;
    Vec mid;
    Vec dir;
    Vec cand;
    Vec candCopy;
    Vec base;
    Vec p;
    Vec local;
    Vec hit;
    Vec up;
    Vec t1;
    Vec t2;
    Vec d;
    Vec posCopy;
    Mtx rot;
    s32 inside;

    if (MgSeqModeGet() == 5) {
        switch (obj->state) {
            case 0:
                break;
            case 1:
                if (SSYS->mode == 0) {
                    if (((SdSys *)sys)->machine[0].hp == ((SdSys *)sys)->machine[1].hp) {
                        winner = 0;
                    } else if (((SdSys *)sys)->machine[0].hp < ((SdSys *)sys)->machine[1].hp) {
                        winner = 1;
                    } else {
                        winner = 2;
                    }
                } else if (SSYS->mode == 1) {
                    winner = SdFlagDispTimerGet(0) - SdFlagDispTimerGet(1);
                    if (winner == -1) {
                        winner = 1;
                    } else if (winner == 1) {
                        winner = 2;
                    }
                } else if (SSYS->mode == 2) {
                    winner = SdRabbitDispTimerGet(0) - SdRabbitDispTimerGet(1);
                    if (winner == -1) {
                        winner = 1;
                    } else if (winner == 1) {
                        winner = 2;
                    }
                }
                if (winner == 0) {
                    a = ((SdSys *)sys)->machine[0].pos;
                    b = ((SdSys *)sys)->machine[1].pos;
                    b.y = 0.0f;
                    a.y = 0.0f;
                    {
                        Vec m0 = { 0.0f, 0.0f, 0.0f };

                        mid = m0;
                    }
                    mid.x = (a.x + b.x) * 0.5f;
                    mid.z = (a.z + b.z) * 0.5f;
                    PSVECSubtract(&a, &b, &a);
                    if (PSVECMag(&a) == 0.0f) {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *pp = &one;

                        a = *pp;
                    }
                    PSVECNormalize(&a, &a);
                    MathPlaneRotMtxGet(&a, NULL, rot, 0.0f);
                    {
                        Vec zero = { 0.0f, 0.0f, 0.0f };

                        zero.x = rot[0][0];
                        zero.y = rot[1][0];
                        zero.z = rot[2][0];
                        {
                            Vec *pz = &zero;

                            a = *pz;
                        }
                    }
                    tries = 0;
                    for (;;) {
                        PSVECScale(&a, &b, 200.0f * (float)((rand8() % 72) - 0x24));
                        PSVECAdd(&b, &mid, &b);
                        tries++;
                        if (tries > 0x19) {
                            break;
                        }
                        candCopy = b;
                        {
                            Vec *pc = &candCopy;

                            if (StageKinokoCheck(pc, 100.0f) != 0 && !(PSVECDistance(&b, &((SdSys *)sys)->machine[0].pos) < 300.0f)) {
                                mid = b;
                                break;
                            }
                        }
                    }
                } else {
                    side = winner - 1;
                    tries = 0;
                    for (;;) {
                        base = ((SdSys *)sys)->machine[side].pos;
                        {
                            Vec *pb = &base;

                            SdRandomPosGet(&mid, 0, pb, NULL, 1000.0f, 300.0f);
                        }
                        tries++;
                        if (tries > 0x19) {
                            break;
                        }
                        candCopy = mid;
                        {
                            Vec *pc = &candCopy;

                            if (StageKinokoCheck(pc, 100.0f) == 0
                                || (other = PSVECDistance(&mid, &((SdSys *)sys)->machine[side ^ 1].pos),
                                    PSVECDistance(&mid, &((SdSys *)sys)->machine[side].pos) > other)) {
                                continue;
                            }
                            break;
                        }
                    }
                }
                if (tries <= 0x19) {
                    cand = mid;
                    cand.y = -5000.0f;
                    if (SSYS->stage == 0) {
                        p = cand;
                        {
                            Vec upv = { 0.0f, 1.0f, 0.0f };

                            up = upv;
                        }
                        cx = 48.0f + p.x / 50.0f;
                        cz = 24.0f + p.z / 100.0f;
                        cz = (cz > 0x2F) ? 0x2F : ((cz < 0) ? 0 : cz);
                        best = 10000.0f;
                        for (i = 0; i < 3; i++) {
                            gx = (cx + i % 3) - 1;
                            gx = (gx > 0x5F) ? 0x5F : ((gx < 0) ? 0 : gx);
                            tri = (SdStageTri *)stageColMesh + (gx + cz * 0x60);
                            PSVECSubtract(&p, &tri->center, &d);
                            dist = PSVECMag(&d);
                            if (best > dist) {
                                best = dist;
                                local = d;
                                nearest = tri;
                            }
                        }
                        if (best == 10000.0f) {
                            floorY = -10000.0f;
                        } else {
                            PSMTXMultVec(nearest->toLocal, &local, &local);
                            PSMTXMultVec(nearest->toLocal, &up, &t1);
                            PSVECScale(&up, &t2, -local.y / t1.y);
                            PSVECAdd(&p, &t2, &p);
                            floorY = p.y;
                        }
                    } else {
                        p = cand;
                        {
                            Vec upv = { 0.0f, 1.0f, 0.0f };

                            up = upv;
                        }
                        for (i = 0;; i++) {
                            if (i >= stageColFloorNum) {
                                floorY = -10000.0f;
                                break;
                            }
                            tri = (SdStageTri *)stageColMesh + i;
                            PSVECSubtract(&p, &tri->center, &local);
                            hit = local;
                            hit.y = 0.0f;
                            if (!(PSVECMag(&hit) > tri->radius)) {
                                for (gx = 0;; gx++) {
                                    if (gx >= 3) {
                                        inside = 1;
                                        break;
                                    }
                                    PSVECSubtract(&local, &tri->edgePos[gx], &d);
                                    d.y = 0.0f;
                                    if (PSVECMag(&d) == 0.0f) {
                                        Vec one = { 1.0f, 1.0f, 1.0f };
                                        Vec *pp = &one;

                                        d = *pp;
                                    }
                                    PSVECNormalize(&d, &d);
                                    if (PSVECDotProduct(&tri->edgeDir[gx], &d) < tri->edgeDist[gx]) {
                                        inside = 0;
                                        break;
                                    }
                                }
                                if (inside != 0) {
                                    PSMTXMultVec(tri->toLocal, &local, &local);
                                    PSMTXMultVec(tri->toLocal, &up, &t1);
                                    PSVECScale(&up, &hit, -local.y / t1.y);
                                    PSVECAdd(&p, &hit, &p);
                                    floorY = p.y;
                                    break;
                                }
                            }
                        }
                    }
                    mid.y = floorY;
                    obj->home = mid;
                    posCopy = mid;
                    SdImpactSoundStart(0x579, posCopy, 1.0f);
                    mid.y -= 150.0f;
                    Hu3DModelAttrReset(obj->model, 1);
                    Hu3DModelPosSetV(obj->model, &mid);
                    if (SSYS->stage != 3) {
                        mid.y += 150.0f;
                    } else {
                        mid.y += 180.0f;
                    }
                    Hu3DModelPosSetV(obj->mdl18, &mid);
                    obj->timer = 0;
                    obj->state++;
                    return;
                }
                break;
            case 2:
                obj->timer++;
                Hu3DData[obj->model].pos.y = obj->home.y - (150.0f - 150.0f * MathLerp(1, (float)obj->timer / 60.0f));
                if ((float)obj->timer >= 12.0f) {
                    Hu3DModelAttrReset(obj->mdl18, 1);
                }
                if ((float)obj->timer >= 60.0f) {
                    obj->active = 1;
                    obj->pos = Hu3DData[obj->model].pos;
                    obj->timer = 0;
                    obj->state++;
                    return;
                }
                break;
            case 3:
                obj->timer++;
                if ((float)obj->timer >= 660.0f) {
                    if (obj->timer % 2 != 0) {
                        Hu3DModelAttrReset(obj->model, 1);
                        Hu3DModelAttrReset(obj->mdl18, 1);
                    } else {
                        Hu3DModelAttrSet(obj->model, 1);
                        Hu3DModelAttrSet(obj->mdl18, 1);
                    }
                }
                if ((float)obj->timer >= 900.0f) {
                    Hu3DModelAttrSet(obj->model, 1);
                    Hu3DModelAttrSet(obj->mdl18, 1);
                    obj->timer = 0;
                    obj->state = 0;
                    obj->active = 0;
                }
                StageObjCol(obj);
                break;
        }
    }
}

// NONMATCHING: harmless; same logic as original (floorY = -10000 when no triangle found, stage-7 ring test, shared
// `return 1`), original inlines the DistCalc helpers and merges the return paths (verify_14)
static s32 StageKinokoCheck(Vec *pos, float radius)
{
    Vec p;
    Vec copy;
    Vec cur;
    Vec local;
    Vec up;
    Vec d;
    Vec t1;
    Vec hit;
    Vec t2;
    float sizeX;
    float sizeZ;
    float minY;
    float v;
    float dx;
    float dz;
    float best;
    float dist;
    float floorY;
    s32 type;
    s32 i;
    s32 j;
    s32 cx;
    s32 cz;
    s32 gx;
    s32 inside;
    SdStageTri *tri;
    SdStageTri *nearest;

    p = *pos;
    type = stageDataTbl[SSYS->stage].type;
    sizeX = stageDataTbl[SSYS->stage].sizeX;
    sizeZ = stageDataTbl[SSYS->stage].sizeZ;
    if (SSYS->stage == 0) {
        minY = stageWork.half - 25.0f;
    } else if (SSYS->stage == 2 || SSYS->stage == 7) {
        minY = -25.0f;
    } else {
        minY = -10000.0f;
    }
    sizeX += -(200.0f + radius);
    sizeZ += -(200.0f + radius);
    p.y = 0.0f;
    if (type == 0) {
        if (p.x < 0.0f) {
            p.x *= -1.0f;
        }
        if (p.z < 0.0f) {
            p.z *= -1.0f;
        }
        dx = sizeX - p.x;
        dz = sizeZ - p.z;
        if (dx <= dz) {
            v = dx;
        } else {
            v = dz;
        }
    } else {
        v = sizeX - PSVECMag(&p);
    }
    if (v <= 0.0f) {
        return 0;
    }
    copy = *pos;
    if (SdStageBaseObjHitCheck(copy, radius) != 0) {
        return 0;
    }
    if (SSYS->stage == 7) {
        pos->y = 0.0f;
        v = PSVECMag(pos);
        if (v < 1000.0f + radius || v > 2450.0f - radius) {
            return 0;
        }
        return 1;
    }
    cur = *pos;
    cur.y = -5000.0f;
    if (SSYS->stage == 0) {
        {
            Vec upv = { 0.0f, 1.0f, 0.0f };

            up = upv;
        }
        cx = 48.0f + cur.x / 50.0f;
        cz = 24.0f + cur.z / 100.0f;
        cz = (cz > 0x2F) ? 0x2F : ((cz < 0) ? 0 : cz);
        best = 10000.0f;
        for (i = 0; i < 3; i++) {
            gx = (cx + i % 3) - 1;
            gx = (gx > 0x5F) ? 0x5F : ((gx < 0) ? 0 : gx);
            tri = (SdStageTri *)stageColMesh + (gx + cz * 0x60);
            PSVECSubtract(&cur, &tri->center, &d);
            dist = PSVECMag(&d);
            if (best > dist) {
                best = dist;
                local = d;
                nearest = tri;
            }
        }
        if (best == 10000.0f) {
            floorY = -10000.0f;
        } else {
            PSMTXMultVec(nearest->toLocal, &local, &local);
            PSMTXMultVec(nearest->toLocal, &up, &t1);
            PSVECScale(&up, &t2, -local.y / t1.y);
            PSVECAdd(&cur, &t2, &cur);
            floorY = cur.y;
        }
    } else {
        {
            Vec upv = { 0.0f, 1.0f, 0.0f };

            up = upv;
        }
        for (i = 0;; i++) {
            if (i >= stageColFloorNum) {
                floorY = -10000.0f;
                break;
            }
            tri = (SdStageTri *)stageColMesh + i;
            PSVECSubtract(&cur, &tri->center, &local);
            hit = local;
            hit.y = 0.0f;
            if (!(PSVECMag(&hit) > tri->radius)) {
                for (j = 0;; j++) {
                    if (j >= 3) {
                        inside = 1;
                        break;
                    }
                    PSVECSubtract(&local, &tri->edgePos[j], &d);
                    d.y = 0.0f;
                    if (PSVECMag(&d) == 0.0f) {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *pp = &one;

                        d = *pp;
                    }
                    PSVECNormalize(&d, &d);
                    if (PSVECDotProduct(&tri->edgeDir[j], &d) < tri->edgeDist[j]) {
                        inside = 0;
                        break;
                    }
                }
                if (inside != 0) {
                    PSMTXMultVec(tri->toLocal, &local, &local);
                    PSMTXMultVec(tri->toLocal, &up, &t1);
                    PSVECScale(&up, &hit, -local.y / t1.y);
                    PSVECAdd(&cur, &hit, &cur);
                    floorY = cur.y;
                    break;
                }
            }
        }
    }
    if (SSYS->stage == 0) {
        minY = stageWork.half - 25.0f;
    } else if (SSYS->stage == 2 || SSYS->stage == 7) {
        minY = -25.0f;
    } else {
        minY = -10000.0f;
    }
    if (floorY <= 24.0f + minY) {
        return 0;
    }
    return 1;
}

static void StageNKinokoUpdate(SdStageObj *obj)
{
    StageKinokoUpdate(obj);
}

// NONMATCHING: harmless; hidden by-value Vec temp copies for SdMachineDamage args (verify_14)
static void StageObjCol(SdStageObj *obj)
{
    s32 i;
    SdMachine *mach;
    SdColMachine *mc;
    Vec v;
    Vec vCopy;
    Vec d;
    Vec rotDir;
    Vec rotCopy;
    Vec nrm;
    Vec push;
    Vec pushDir;
    float dist;
    float rel;
    float dmg;
    s16 motMdl;

    if (obj->active != 0) {
        for (i = 0; i < 2; i++) {
            mach = &((SdSys *)sys)->machine[i];
            mc = (SdColMachine *)mach;
            v = mc->pos;
            if (mc->flags & 2) {
                v.y -= mc->unk354;
            }
            if (!((v.y - mc->unk354) > (obj->pos.y + obj->height)) && !((v.y + mc->unk35C) < obj->pos.y)) {
                PSVECSubtract(&v, &obj->pos, &v);
                vCopy = v;
                v.y = 0.0f;
                dist = PSVECMag(&v);
                if (!(dist > mc->unk358 + obj->radius)) {
                    if (obj->kind == 4 || obj->kind == 5) {
                        Hu3DModelAttrSet(obj->model, 1);
                        Hu3DModelAttrSet(obj->mdl18, 1);
                        obj->active = 0;
                        obj->state = obj->timer = 0;
                        mc->unk32C = 0;
                        if (obj->kind == 4) {
                            mc->power = 1;
                            motMdl = SSYS->mdl1E4;
                            SdPlayerSoundPlay(mach, 2);
                            HuAudFXPlayVolPan(mc->side + 0x575, 0x7F, (mc->side << 5) + 0x30);
                        } else {
                            mc->power = 2;
                            motMdl = SSYS->mdl1E8;
                            SdPlayerSoundPlay(mach, 3);
                            HuAudFXPlayVolPan(mc->side + 0x577, 0x7F, (mc->side << 5) + 0x30);
                        }
                        Hu3DMotionTimeSet(motMdl, 0.0f);
                        SdVibrate(mc->side, 1, 0xF);
                        return;
                    }
                    obj->hit = 1;
                    PSVECSubtract(&mc->prevPos, &obj->pos, &nrm);
                    rel = PSVECMag(&nrm);
                    PSVECSubtract(&mc->pos, &obj->pos, &nrm);
                    rel = rel - PSVECMag(&nrm);
                    if (PSVECMag(&v) == 0.0f) {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *pp = &one;

                        v = *pp;
                    }
                    PSVECNormalize(&v, &v);
                    PSVECScale(&v, &v, (mc->unk358 + obj->radius) - dist);
                    if (obj->data->unk24 == 0.0f || obj->state < 2 || obj->state >= 4) {
                        if (mc->type == 2) {
                            Vec dir = { 0.0f, 0.0f, 0.0f };

                            dir.x = mc->dirMtx[0][2];
                            dir.y = mc->dirMtx[1][2];
                            dir.z = mc->dirMtx[2][2];
                            rotCopy = dir;
                            if (PSVECMag(&nrm) == 0.0f) {
                                Vec one = { 1.0f, 1.0f, 1.0f };
                                Vec *pp = &one;

                                nrm = *pp;
                            }
                            PSVECNormalize(&nrm, &nrm);
                            PSVECScale(&nrm, &nrm, -1.0f);
                            C_VECReflect(&rotCopy, &nrm, &rotCopy);
                            rotCopy.y = 0.0f;
                            MathPlaneRotMtxGet(&rotCopy, NULL, mc->dirMtx, 0.0f);
                        }
                        if (PSVECMag(&mc->hitVel) > 1.5f + (float)mc->unk28C && mc->unk334 == 0) {
                            if (SSYS->unkB68 != 0 || SSYS->unkB6C != 0) {
                                mc->unk334 = 1;
                            }
                            HuAudFXPlayVolPan(mc->side + 0x563, 0x7F, (mc->side << 5) + 0x30);
                            SdVibrate(mc->side, 0, 5);
                        }
                        mc->pos.x = mc->pos.x + v.x;
                        mc->pos.z = mc->pos.z + v.z;
                    }
                    if (PSVECMag(&v) == 0.0f) {
                        Vec one = { 1.0f, 1.0f, 1.0f };
                        Vec *pp = &one;

                        v = *pp;
                    }
                    PSVECNormalize(&v, &v);
                    if (rel < 5.0f) {
                        rel = 5.0f;
                    }
                    PSVECScale(&v, &v, 0.5f * rel);
                    {
                        Vec pv = { 0.0f, 0.0f, 0.0f };
                        Vec *pp;

                        pv.x = v.x;
                        pv.z = v.z;
                        pp = &pv;
                        mc->vel = *pp;
                    }
                    if (mc->unk210 == 0 && obj->unk60 != 0) {
                        PSVECSubtract(&mc->pos, &obj->pos, &v);
                        if (mc->bodyNo == 0xA) {
                            pushDir = v;
                            dmg = (float)obj->data->unk28;
                            SdMachineDamage(mach, pushDir, (s32)(dmg * 0.5f));
                        } else {
                            push = v;
                            SdMachineDamage(mach, push, obj->data->unk28);
                        }
                    }
                }
            }
        }
    }
}

// TODO(shared header): REL/sd00dll.h (effect helpers live in machine.c / gun.c)
void SdEffectDustCreateData(Vec *pos, HU3DPARTICLEDATA *a, HU3DPARTICLEDATA *b, float scale);
void SdEffectFlameUpdate(HU3DPARTICLEDATA *data, s32 cnt);
void SdEffectFlameUpdateData(HU3DPARTICLEDATA *data, s32 cnt);

static void StageCreateDust(SdStageObj *obj, float scale)
{
    Vec pos;
    HU3DPARTICLE *p0;
    HU3DPARTICLE *p1;
    HU3DPARTICLEDATA *d0;
    HU3DPARTICLEDATA *d1;
    Vec *pp;

    p0 = Hu3DData[SSYS->mdl1A2].hookData;
    d0 = p0->data + obj->flameIdx0;
    p1 = Hu3DData[SSYS->mdl1A4].hookData;
    d1 = p1->data + obj->flameIdx1;
    pos = obj->pos;
    pp = &pos;
    SdEffectDustCreateData(pp, d0, d1, scale);
}

static void StageUpdateFire(SdStageObj *obj)
{
    HU3DPARTICLE *p0;
    HU3DPARTICLE *p1;
    HU3DPARTICLEDATA *d0;
    HU3DPARTICLEDATA *d1;

    if (obj->flameIdx0 != -1) {
        p0 = Hu3DData[SSYS->mdl1A2].hookData;
        d0 = p0->data + obj->flameIdx0;
        p1 = Hu3DData[SSYS->mdl1A4].hookData;
        d1 = p1->data + obj->flameIdx1;
        SdEffectFlameUpdate(d0, 0x30);
        SdEffectFlameUpdateData(d1, 0x19);
    }
}

static Vec shadowCamPos = { 0.0f, 6000.0f, 0.0f };
static Vec shadowCamUp = { 0.0f, 0.0f, -1.0f };
static Vec shadowCamTarget = { 0.0f, 0.0f, 0.0f };

// NONMATCHING: harmless; hidden Vec/GXColor temp pointer copies (verify_14)
static void MakeStageLight(void)
{
    Vec lightPos = { 0.0f, 1000.0f, 0.0f };
    Vec lightDir = { 1.0f, -1.0f, 1.0f };
    GXColor lightCol = { 0xFF, 0xFF, 0xFF, 0x80 };
    Vec camPos;
    Vec camUp;
    Vec camTarget;

    if (SSYS->glight != -1) {
        Hu3DGLightKill(SSYS->glight);
    }
    SSYS->glight = Hu3DGLightCreateV(&lightPos, &lightDir, &lightCol);
    Hu3DGLightStaticSet(SSYS->glight, 1);
    if (SSYS->stage == 3) {
        Vec p0 = { 0.0f, 1000.0f, 0.0f };
        Vec d0 = { 0.0f, -1.0f, 1.0f };
        GXColor c0 = { 0xFF, 0x80, 0x00, 0xFF };
        Vec cp = { 0.0f, 3000.0f, -7000.0f };
        Vec cu = { 0.0f, 1.0f, 0.0f };
        Vec ct = { 0.0f, -3000.0f, 7000.0f };

        lightPos = p0;
        lightDir = d0;
        lightCol = c0;
        camPos = cp;
        camUp = cu;
        camTarget = ct;
        Hu3DGLightInfinitytSet(SSYS->glight);
    } else if (SSYS->stage == 7) {
        Vec p0 = { 0.0f, 3000.0f, 0.0f };

        lightPos = p0;
        camPos = shadowCamPos;
        camUp = shadowCamUp;
        camTarget = shadowCamTarget;
        Hu3DGLightPointSet(SSYS->glight, 3000.0f, 0.95f, GX_DA_MEDIUM);
    } else {
        Vec p0 = { 0.0f, 1000.0f, 0.0f };

        lightPos = p0;
        camPos = shadowCamPos;
        camUp = shadowCamUp;
        camTarget = shadowCamTarget;
        Hu3DGLightInfinitytSet(SSYS->glight);
    }
    Hu3DGLightPosSetV(SSYS->glight, &lightPos, &lightDir);
    Hu3DGLightColorSet(SSYS->glight, lightCol.r, lightCol.g, lightCol.b, lightCol.a);
    Hu3DShadowMultiPosSet(&camPos, &camUp, &camTarget, 3);
}

static void StageHamonCreate(SdSys *unused)
{
    SSYS->texBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0), 0x10000000);
    SSYS->hamonAnim0 = HuSprAnimRead(HuDataSelHeapReadNum(0xBC009D, 0x10000000, HEAP_MODEL));
    SSYS->hamonAnim1 = HuSprAnimRead(HuDataSelHeapReadNum(0xBC009E, 0x10000000, HEAP_MODEL));
    SSYS->hamonMtx[0][0] = SSYS->hamonMtx[0][1] = SSYS->hamonMtx[0][2] = SSYS->hamonMtx[1][0] = SSYS->hamonMtx[1][1] = SSYS->hamonMtx[1][2] = 0.0f;
    {
        GXColor col = { 0, 0, 0, 0 };
        GXColor *colP = &col;

        *(GXColor *)SSYS->hamonColor = *colP;
    }
    SSYS->hamonScroll = 0.0f;
    SSYS->hamonSpeed = -0.02f;
}

void StageHamonKill(void)
{
    if (SSYS->texBuf != 0) {
        HuMemDirectFree(SSYS->texBuf);
        SSYS->texBuf = NULL;
        HuSprAnimKill(SSYS->hamonAnim0);
        HuSprAnimKill(SSYS->hamonAnim1);
    }
}

static void StageHamonLayerHook(s16 layerNo)
{
    HU3DWATER *water = &Hu3DWaterData;

    if (Hu3DCameraBit & 4) {
        GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
        GXSetTexCopyDst(0x140, 0xF0, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(SSYS->texBuf, GX_FALSE);
        if (omUPauseFlag + omPauseChk() != 0) {
            return;
        }
    }
}

static void StageHamonPosSet(Vec a, Vec b)
{
    SSYS->hamonMtx[0][0] = a.x;
    SSYS->hamonMtx[0][1] = a.y;
    SSYS->hamonMtx[0][2] = a.z;
    SSYS->hamonMtx[1][0] = b.x;
    SSYS->hamonMtx[1][1] = b.y;
    SSYS->hamonMtx[1][2] = b.z;
}

void StageHamonColorSet(GXColor col)
{
    *(GXColor *)SSYS->hamonColor = col;
}

static void StageHamonSpeedSet(float speed)
{
    SSYS->hamonSpeed = speed;
}

static void StageHamonMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    HU3DCAMERA *cam;
    float cx;
    Mtx tmp;
    Mtx scl;
    Mtx fin;
    Mtx proj;
    Mtx invCam;
    GXTexObj texObj;
    s32 pause;

    cam = &Hu3DCamera[Hu3DCameraNo];
    if ((pause = omUPauseFlag + omPauseChk()) == 0) {
        SSYS->hamonScroll += SSYS->hamonSpeed;
    }
    GXInitTexObj(&texObj, SSYS->texBuf, 0x140, 0xF0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(SSYS->hamonAnim0, 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(SSYS->hamonAnim1, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    cx = ((float)Hu3DCamera[Hu3DCameraNo - 2].scissorX + (float)Hu3DCamera[Hu3DCameraNo - 2].scissorW / 2.0f) / 640.0f;
#ifdef TARGET_PC
    C_MTXLightPerspective(proj, cam->fov, PortWsViewAspect(1.2f, cam->viewportX, cam->viewportY, cam->viewportW, cam->viewportH), 0.5f, -0.5f, cx, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(proj, cam->fov, 1.2f, 0.5f, -0.5f, cx, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, invCam);
    PSMTXConcat(invCam, drawObj->matrix, tmp);
    PSMTXConcat(proj, Hu3DCameraMtx, fin);
    PSMTXConcat(fin, tmp, fin);
    GXLoadTexMtxImm(fin, GX_TEXMTX0 + 3, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0 + 3, GX_FALSE, GX_PTIDENTITY);
    PSMTXTrans(tmp, 0.0f, SSYS->hamonScroll, 0.0f);
    PSMTXScale(scl, 0.8f, 0.8f, 1.0f);
    PSMTXConcat(scl, tmp, fin);
    GXLoadTexMtxImm(fin, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevColor(GX_TEVREG0, *(GXColor *)SSYS->hamonColor);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, SSYS->hamonMtx, -1);
}

// NONMATCHING: harmless; remaining diffs are hidden Vec temp pointer copies (specTbl is now [2][4], verify_14)
static void StageTrialMakeGround(void)
{
    s32 specTbl[2][4] = { { 0x10, 0x20, 0x30, 0x40 }, { 0x20, 0x20, 0x30, 0x40 } };
    s32 lava;

    if (stageTrialHeight > 0.0f) {
        if (rand8() % 6 == 0) {
            if (rand8() % 2 != 0) {
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                Vec copy;

                p.x = 300.0f * (float)(rand8() % 6);
                p.z = 300.0f * (float)(rand8() % 6 + 10);
                pp = &p;
                SSYS->basePos[0] = *pp;
                copy = SSYS->basePos[0];
                StageTrialClearDist(copy, 800.0f);
            }
            if (rand8() % 2 != 0) {
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                Vec copy;

                p.x = 300.0f * (float)(rand8() % 6 + 10);
                p.z = 300.0f * (float)(rand8() % 6);
                pp = &p;
                SSYS->basePos[1] = *pp;
                copy = SSYS->basePos[1];
                StageTrialClearDist(copy, 800.0f);
            }
        }
        {
            Vec a = { 0.0f, 0.0f, 0.0f };

            a.x = 300.0f * (float)(rand8() % 16);
            a.y = 2.6f * stageTrialHeight;
            a.z = 300.0f * (float)(rand8() % 16);
            StageTrialAddSlope(a, 1000.0f);
        }
        {
            Vec b = { 0.0f, 0.0f, 0.0f };

            b.x = 300.0f * (float)(rand8() % 16);
            b.y = 2.6f * stageTrialHeight;
            b.z = 300.0f * (float)(rand8() % 16);
            StageTrialAddSlope(b, 1000.0f);
        }
        {
            Vec c = { 300.0f, 0.0f, 300.0f };

            c.y = 2.6f * stageTrialHeight;
            StageTrialAddSlope(c, 1000.0f);
        }
        {
            Vec d = { 4200.0f, 0.0f, 4200.0f };

            d.y = 2.6f * stageTrialHeight;
            StageTrialAddSlope(d, 1000.0f);
        }
        {
            Vec e = { 3600.0f, 0.0f, 3600.0f };
            Vec f = { 900.0f, 0.0f, 900.0f };

            e.y = 0.6f * stageTrialHeight;
            f.y = 0.6f * stageTrialHeight;
            StageTrialAddSlope2(f, e, 600.0f);
        }
        if (rand8() % 2 != 0) {
            Vec g = { 3600.0f, 0.0f, 900.0f };
            Vec h = { 900.0f, 0.0f, 3600.0f };

            g.y = 1.6f * stageTrialHeight;
            h.y = 1.6f * stageTrialHeight;
            StageTrialAddSlope2(h, g, 300.0f);
        }
    }
    lava = (stageTrialLavaFloorOnF != 0) ? 1 : 0;
    if (rand8() % 2 != 0) {
        StageTrialAddSpecial(rand8() % 3, rand8() % 3, rand8() % 15 + 10, specTbl[lava][rand8() % 4]);
        StageTrialAddSpecial(rand8() % 5 + 10, rand8() % 5 + 10, rand8() % 15 + 10, specTbl[lava][rand8() % 4]);
        StageTrialAddSpecial(rand8() % 5, rand8() % 5 + 10, rand8() % 15 + 10, specTbl[lava][rand8() % 4]);
        StageTrialAddSpecial(rand8() % 5 + 10, rand8() % 5,rand8() % 15 + 10, specTbl[lava][rand8() % 4]);
        StageTrialAddSpecial(8, 8, rand8() % 15 + 10, specTbl[lava][rand8() % 4]);
    }
    StageTrialAddBoundary();
}

static s32 StageTrialAddNoise(s32 *x, s32 *z, s32 type)
{
    stageTrialMap[*z * 0x10 + *x] &= 0x8F;
    stageTrialMap[*z * 0x10 + *x] |= type;
    if (--stageTrialNoiseNum > 0) {
        stageTrialNoiseDec = rand8() % 4;
        if (stageTrialNoiseDec == 0) {
            stageTrialNoiseX = *x;
            stageTrialNoiseY = *z - 1;
        } else if (stageTrialNoiseDec == 1) {
            stageTrialNoiseX = *x;
            stageTrialNoiseY = *z + 1;
        } else if (stageTrialNoiseDec == 2) {
            stageTrialNoiseX = *x - 1;
            stageTrialNoiseY = *z;
        } else {
            stageTrialNoiseX = *x + 1;
            stageTrialNoiseY = *z;
        }
        stageTrialNoiseX = (stageTrialNoiseX > 0xF) ? 0xF : ((stageTrialNoiseX < 0) ? 0 : stageTrialNoiseX);
        stageTrialNoiseY = (stageTrialNoiseY > 0xF) ? 0xF : ((stageTrialNoiseY < 0) ? 0 : stageTrialNoiseY);
        StageTrialAddNoise(&stageTrialNoiseX, &stageTrialNoiseY, type);
    }
#ifdef TARGET_PC
    return 0;
#endif
    // ORIGINAL BUG: no return (the original is declared s32 and falls off the end; callers ignore the value)
}

static void StageTrialAddSpecial(s32 x, s32 z, s32 num, s32 type)
{
    s32 x2;
    s32 z2;

    x2 = (x < 8) ? x + 1 : x - 1;
    z2 = (z < 8) ? z + 1 : z - 1;
    stageTrialMap[z * 0x10 + x] &= 0x8F;
    stageTrialMap[z * 0x10 + x] |= type;
    stageTrialMap[z * 0x10 + x2] &= 0x8F;
    stageTrialMap[z * 0x10 + x2] |= type;
    stageTrialMap[z2 * 0x10 + x] &= 0x8F;
    stageTrialMap[z2 * 0x10 + x] |= type;
    stageTrialMap[z2 * 0x10 + x2] &= 0x8F;
    stageTrialMap[z2 * 0x10 + x2] |= type;
    stageTrialNoiseNum = num;
    StageTrialAddNoise(&x2, &z2, type);
}

// NONMATCHING: stbx operand order and (row + i/3) - 1 constant reassociation differ; same loads/stores/constants (STRUCT OK)
static void StageTrialAddBoundary(void)
{
    s32 row;
    s32 col;
    s32 i;
    s32 j;
    s32 k;
    s32 gx;
    s32 gz;
    s32 center;
    s32 n;
    s32 nA;
    s32 nB;
    s32 amp;
    s32 flags = 0;
    s32 len;
    float ang;

    for (row = 0; row < 0x10; row++) {
        for (col = 0; col < 0x10; col++) {
            for (i = 0; i < 8; i++) {
                for (j = 0; j < 8; j++) {
                    ((u8 *)stageTrialMapColType)[col * 8 + (i + row * 8) * 0x80 + j] = (stageTrialMap[row * 0x10 + col] >> 4) & 7;
                }
            }
        }
    }
    if (stageTrialSmooth >= 3) {
        for (row = 0; row < 0x10; row++) {
            for (col = 0; col < 0x10; col++) {
                flags = 0;
                center = (stageTrialMap[row * 0x10 + col] >> 4) & 7;
                for (i = 0; i < 9; i++) {
                    gz = (row + i / 3) - 1;
                    gz = (gz > 0xF) ? 0xF : ((gz < 0) ? 0 : gz);
                    gx = (col + i % 3) - 1;
                    gx = (gx > 0xF) ? 0xF : ((gx < 0) ? 0 : gx);
                    n = (stageTrialMap[gz * 0x10 + gx] >> 4) & 7;
                    if (center != n) {
                        stageTrialMap[row * 0x10 + col] |= 0x80;
                        if (i == 5) {
                            flags |= 1;
                            nA = n;
                        }
                        if (i == 7) {
                            flags |= 2;
                            nB = n;
                        }
                    }
                }
                if (flags & 1) {
                    for (i = 0; i < 8; i++) {
                        if (i % 4 == 0) {
                            amp = rand8() % 2 + 1;
                            ang = (amp == 0) ? 45.0f : 22.5f;
                        }
                        len = amp + amp * sin(3.141592653589793 * (i * ang) / 180.0);
                        for (j = 0; j < len; j++) {
                            ((u8 *)stageTrialMapColType)[(i + row * 8) * 0x80 + col * 8 + (7 - j)] = nA;
                        }
                    }
                }
                if (flags & 2) {
                    for (j = 0; j < 8; j++) {
                        if (j % 4 == 0) {
                            amp = rand8() % 2 + 1;
                            ang = (amp == 0) ? 45.0f : 22.5f;
                        }
                        len = amp + amp * sin(3.141592653589793 * (j * ang) / 180.0);
                        for (i = 0; i < len; i++) {
                            ((u8 *)stageTrialMapColType)[((7 - i) + row * 8) * 0x80 + col * 8 + j] = nB;
                        }
                    }
                }
            }
        }
    }
}

static void StageTrialClearDist(Vec pos, float dist)
{
    s32 x;
    s32 z;

    if (stageTrialClearOff == 0) {
        stageTrialLavaFloorOnF = 1;
        for (z = 0; z < 0x10; z++) {
            for (x = 0; x < 0x10; x++) {
                Vec q;
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                float mag;

                p.x = pos.x - 3.0f * (100.0f * (float)x);
                p.z = pos.z - 3.0f * (100.0f * (float)z);
                pp = &p;
                q = *pp;
                mag = PSVECMag(&q);
                if (!(dist < mag)) {
                    stageTrialMap[z * 0x10 + x] &= 0xF0;
                }
            }
        }
    }
}

static void StageTrialAddSlope(Vec pos, float radius)
{
    s32 x;
    s32 z;

    for (z = 0; z < 0x10; z++) {
        for (x = 0; x < 0x10; x++) {
            Vec q;
            Vec p = { 0.0f, 0.0f, 0.0f };
            s32 lev;
            Vec *pp;
            float mag;

            p.x = pos.x - 3.0f * (100.0f * (float)x);
            p.z = pos.z - 3.0f * (100.0f * (float)z);
            pp = &p;
            q = *pp;
            mag = PSVECMag(&q);
            if (!(radius < mag)) {
                lev = (s32)((pos.y * MathLerp(1, (radius - mag) / radius)) / stageTrialHeight) + 2;
                if (!(lev < (stageTrialMap[z * 0x10 + x] & 0xF))) {
                    stageTrialMap[z * 0x10 + x] &= 0xF0;
                    stageTrialMap[z * 0x10 + x] |= lev;
                }
            }
        }
    }
}

static void StageTrialAddSlope2(Vec a, Vec b, float width)
{
    s32 x;
    s32 z;
    Vec q;
    Vec dir;
    Mtx rot;
    float len;
    float ang;

    PSVECSubtract(&b, &a, &dir);
    dir.y = 0.0f;
    len = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    ang = (float)-(180.0 * (atan2((double)dir.x, (double)dir.z) / 3.141592653589793));
    for (z = 0; z < 0x10; z++) {
        for (x = 0; x < 0x10; x++) {
            Vec p = { 0.0f, 0.0f, 0.0f };
            s32 lev;
            Vec *pp;
            float ax;
            float mag;

            p.x = 3.0f * (100.0f * (float)x);
            p.z = 3.0f * (100.0f * (float)z);
            pp = &p;
            q = *pp;
            PSVECSubtract(&q, &a, &dir);
            dir.y = 0.0f;
            PSMTXRotRad(rot, 'y', 0.017453292f * ang);
            PSMTXMultVec(rot, &dir, &dir);
            if (dir.x < 0.0f) {
                ax = -dir.x;
            } else {
                ax = dir.x;
            }
            if (!(ax > width) && !(dir.z < 0.0f) && !(dir.z > len)) {
                mag = PSVECMag(&dir);
                lev = (s32)((a.y + (b.y - a.y) * (mag / len)) / stageTrialHeight) + 2;
                if (!(lev < (stageTrialMap[z * 0x10 + x] & 0xF))) {
                    stageTrialMap[z * 0x10 + x] &= 0xF0;
                    stageTrialMap[z * 0x10 + x] |= lev;
                }
            }
        }
    }
}

#ifdef TARGET_PC
#define TRIAL_BE16(v) ((u16)__builtin_bswap16(v)) /* texture data stays big-endian, as the console's GX reads it */
#else
#define TRIAL_BE16(v) (v)
#endif
// RGB565 texture index inside a 4x4-texel tile layout; w = texture width in texels
#define TRIAL_TEX_IDX(x, y, w) (((x) % 4) + (((y) % 4) * 4) + (((y) / 4) * ((w) * 4)) + (((x) / 4) * 16))

// NONMATCHING: harmless; original keeps the 25-tap clamp temps on the stack (we use registers) - same values (verify_14)
static void MakeTrialStageMesh(void)
{
    void *tex[5];
    u8 *colType;
    u16 *dst;
    s32 dx;
    s32 dy;
    s32 sx;
    s32 sy;
    s32 by;
    s32 bx;
    s32 dx2;
    s32 dy2;
    s32 row;
    s32 col;
    s32 i;
    s32 j;
    s32 type;
    void *src;
    s32 chR[5];
    s32 chG[5];
    s32 chB[5];
    s32 y0;
    s32 y1;
    s32 y2;
    s32 y3;
    s32 y4;
    s32 x0;
    s32 x1;
    s32 x2;
    s32 x3;
    s32 x4;
    s32 dstIdx;
    s32 srcIdx;
    s32 sumR;
    s32 sumG;
    s32 sumB;
    s32 kind;
    s32 rowOfs;
    u16 *p;
    u16 pix;
    s32 tx;
    s32 ty;

    tex[0] = texturePtr;
    tex[1] = Hu3DData[trialModelId[0]].hsf->attribute->bitmap->data;
    tex[2] = Hu3DData[trialModelId[1]].hsf->attribute->bitmap->data;
    tex[3] = Hu3DData[trialModelId[2]].hsf->attribute->bitmap->data;
    tex[4] = Hu3DData[trialModelId[3]].hsf->attribute->bitmap->data;
    colType = stageTrialMapColType;
    for (row = 0; row < 0x10; row++) {
        for (col = 0; col < 0x10; col++) {
            dst = (u16 *)tex[0];
            dx = col << 5;
            dy = row << 5;
            sx = (col % 4) << 5;
            sy = (row % 4) << 5;
            by = row * 8;
            bx = col * 8;
            dx2 = col << 5;
            dy2 = row << 5;
            if ((stageTrialMap[row * 0x10 + col] & 0x80) == 0) {
                type = (stageTrialMap[row * 0x10 + col] >> 4) & 7;
                if (type != 0) {
                    src = tex[type];
                    for (i = 0; i < 0x20; i++) {
                        for (j = 0; j < 0x20; j++) {
                            tx = dx + (j % 512);
                            ty = dy + (i % 512);
                            dstIdx = TRIAL_TEX_IDX(tx, ty, 512);
                            tx = sx + (j % 128);
                            ty = sy + (i % 128);
                            srcIdx = TRIAL_TEX_IDX(tx, ty, 128);
                            memcpy((u8 *)dst + dstIdx * 2, (u8 *)src + srcIdx * 2, 2);
                        }
                    }
                }
            } else {
                for (i = 0; i < 0x20; i++) {
                    for (j = 0; j < 0x20; j++) {
                        tx = dx + (j % 512);
                        ty = dy + (i % 512);
                        dstIdx = TRIAL_TEX_IDX(tx, ty, 512);
                        tx = sx + (j % 128);
                        ty = sy + (i % 128);
                        srcIdx = TRIAL_TEX_IDX(tx, ty, 128);
                        p = (u16 *)tex[0] + dstIdx;
                        chR[0] = (TRIAL_BE16(*p) >> 8) & 0xF8;
                        chG[0] = (TRIAL_BE16(*p) >> 3) & 0xFC;
                        chB[0] = (TRIAL_BE16(*p) << 3) & 0xF8;
                        p = (u16 *)tex[1] + srcIdx;
                        chR[1] = (TRIAL_BE16(*p) >> 8) & 0xF8;
                        chG[1] = (TRIAL_BE16(*p) >> 3) & 0xFC;
                        chB[1] = (TRIAL_BE16(*p) << 3) & 0xF8;
                        p = (u16 *)tex[2] + srcIdx;
                        chR[2] = (TRIAL_BE16(*p) >> 8) & 0xF8;
                        chG[2] = (TRIAL_BE16(*p) >> 3) & 0xFC;
                        chB[2] = (TRIAL_BE16(*p) << 3) & 0xF8;
                        p = (u16 *)tex[3] + srcIdx;
                        chR[3] = (TRIAL_BE16(*p) >> 8) & 0xF8;
                        chG[3] = (TRIAL_BE16(*p) >> 3) & 0xFC;
                        chB[3] = (TRIAL_BE16(*p) << 3) & 0xF8;
                        p = (u16 *)tex[4] + srcIdx;
                        chR[4] = (TRIAL_BE16(*p) >> 8) & 0xF8;
                        chG[4] = (TRIAL_BE16(*p) >> 3) & 0xFC;
                        chB[4] = (TRIAL_BE16(*p) << 3) & 0xF8;
                        y0 = by + (i - 2) / 4;
                        x0 = bx + (j - 2) / 4;
                        y0 = (y0 > 0x7F) ? 0x7F : ((y0 < 0) ? 0 : y0);
                        x0 = (x0 > 0x7F) ? 0x7F : ((x0 < 0) ? 0 : x0);
                        y1 = by + (i - 1) / 4;
                        x1 = bx + (j - 1) / 4;
                        y1 = (y1 > 0x7F) ? 0x7F : ((y1 < 0) ? 0 : y1);
                        x1 = (x1 > 0x7F) ? 0x7F : ((x1 < 0) ? 0 : x1);
                        y2 = by + i / 4;
                        x2 = bx + j / 4;
                        y2 = (y2 > 0x7F) ? 0x7F : ((y2 < 0) ? 0 : y2);
                        x2 = (x2 > 0x7F) ? 0x7F : ((x2 < 0) ? 0 : x2);
                        y3 = by + (i + 1) / 4;
                        x3 = bx + (j + 1) / 4;
                        y3 = (y3 > 0x7F) ? 0x7F : ((y3 < 0) ? 0 : y3);
                        x3 = (x3 > 0x7F) ? 0x7F : ((x3 < 0) ? 0 : x3);
                        y4 = by + (i + 2) / 4;
                        x4 = bx + (j + 2) / 4;
                        y4 = (y4 > 0x7F) ? 0x7F : ((y4 < 0) ? 0 : y4);
                        x4 = (x4 > 0x7F) ? 0x7F : ((x4 < 0) ? 0 : x4);
                        sumB = sumG = sumR = 0;
#define TRIAL_CELL(xx)           \
    kind = colType[(xx) + rowOfs]; \
    sumR += chR[kind];           \
    sumG += chG[kind];           \
    sumB += chB[kind];
#define TRIAL_ROW(yy)    \
    rowOfs = (yy) << 7;  \
    TRIAL_CELL(x0)       \
    TRIAL_CELL(x1)       \
    TRIAL_CELL(x2)       \
    TRIAL_CELL(x3)       \
    TRIAL_CELL(x4)
                        TRIAL_ROW(y0)
                        TRIAL_ROW(y1)
                        TRIAL_ROW(y2)
                        TRIAL_ROW(y3)
                        TRIAL_ROW(y4)
#undef TRIAL_ROW
#undef TRIAL_CELL
                        sumR = sumR / 25;
                        sumG = sumG / 25;
                        sumB = sumB / 25;
                        pix = ((sumB & 0xF8) >> 3) | (u16)(((sumR & 0xF8) * 0x100) | ((sumG & 0xFC) * 8));
                        pix = TRIAL_BE16(pix);
                        memcpy((u8 *)dst + dstIdx * 2, &pix, 2);
                    }
                }
            }
        }
    }
    DCStoreRangeNoSync(tex[0], 0x80000);
}

static void Stage07SmokeMain(void)
{
    if (SSYS->frame % 5 == 0) {
        Stage07SmokeCreate();
    }
    Stage07SmokeUpdate();
}

Vec lbl_1_data_18AC[20] = {
    { -250.0f, -0.0f, 3750.0f }, { -230.0f, -0.0f, 3710.0f }, { -210.0f, -0.0f, 3680.0f }, { -195.0f, -0.0f, 3655.0f },
    { -180.0f, -0.0f, 3630.0f }, { -150.0f, -0.0f, 3590.0f }, { -120.0f, -0.0f, 3550.0f }, { -80.0f, -0.0f, 3550.0f },
    { -45.0f, -0.0f, 3550.0f },  { -20.0f, -0.0f, 3550.0f },  { 250.0f, -0.0f, 3750.0f },  { 230.0f, -0.0f, 3710.0f },
    { 210.0f, -0.0f, 3680.0f },  { 195.0f, -0.0f, 3655.0f },  { 180.0f, -0.0f, 3630.0f },  { 150.0f, -0.0f, 3590.0f },
    { 120.0f, -0.0f, 3550.0f },  { 80.0f, -0.0f, 3550.0f },   { 45.0f, -0.0f, 3550.0f },   { 20.0f, -0.0f, 3550.0f },
};

// NONMATCHING: harmless; GXColor/Vec hidden temp pointer copies (verify_14)
static void Stage07SmokeCreate(void)
{
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    HU3DPARTICLEDATA *p;
    s32 i;
    s32 j;
    s32 k;
    Mtx rot;
    Vec *pv;
    Vec *pp;
    GXColor *colP;
    Vec *pv2;
    Vec *baseP;
    GXColor *colP2;

    particle = Hu3DData[SSYS->mdl19C].hookData;
    data = particle->data + SSYS->unkFE8;
    for (i = 0; i < 20; i++) {
        stage07Smoke[i].unk0 = 6.0f + (float)(rand8() % 8);
        stage07Smoke[i].unk4 = lbl_1_data_18AC[i].x + (float)(rand8() % 20) - 10.0f;
        stage07Smoke[i].unk8 = lbl_1_data_18AC[i].y + (float)(rand8() % 20) - 10.0f;
        stage07Smoke[i].unkC = lbl_1_data_18AC[i].z + (float)(rand8() % 20) - 10.0f;
        stage07Smoke[i].unk10 = 50.0f + (float)(rand8() % 120);
        stage07Smoke[i].unk14 = rand8() % 128 + 0x80;
    }
    for (i = 0; i < 8; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (45.0f * (float)i));
        k = 0;
        for (j = 0; j < 0x3C; j++) {
            p = data + (j + i * 0x3C);
            if (p->time == 0) {
                Vec vel = { 0.0f, 0.0f, 0.0f };
                Vec pos = { 0.0f, 0.0f, 0.0f };
                GXColor col = { 0x00, 0x00, 0x00, 0x80 };

                p->time = 1;
                p->parManId = 0;
                vel.y = (float)stage07Smoke[k].unk0;
                pv = &vel;
                p->vel = *pv;
                pos.x = (float)stage07Smoke[k].unk4;
                pos.y = (float)stage07Smoke[k].unk8;
                pos.z = (float)stage07Smoke[k].unkC;
                pp = &pos;
                p->pos = *pp;
                p->scale = (float)stage07Smoke[k].unk10;
                col.r = stage07Smoke[k].unk14;
                col.g = stage07Smoke[k].unk14;
                col.b = stage07Smoke[k].unk14;
                colP = &col;
                p->color.r = colP->r;
                p->color.g = colP->g;
                p->color.b = colP->b;
                p->color.a = colP->a;
                PSMTXMultVec(rot, &p->pos, &p->pos);
                k++;
                if (!(k < 20)) {
                    break;
                }
            }
        }
    }
    for (i = 0; i < 20; i++) {
        stage07Smoke[i].unk0 = 2.0f + (float)(rand8() % 2);
        stage07Smoke[i].unk10 = 30.0f + (float)(rand8() % 40);
    }
    k = 0;
    for (j = 0; j < 0x1E; j++) {
        p = data + (j + 0x1E0);
        if (p->time == 0) {
            Vec vel = { 0.0f, 0.0f, 0.0f };
            Vec base = { 0.0f, -10.0f, 0.0f };
            Vec baseCopy;
            Vec rpos;
            GXColor col = { 0x00, 0x00, 0x00, 0xFF };

            p->time = 1;
            p->parManId = 0;
            vel.y = (float)stage07Smoke[k].unk0;
            pv2 = &vel;
            p->vel = *pv2;
            baseP = &base;
            baseCopy = *baseP;
            SdRandomPosGet(&rpos, 0, &baseCopy, NULL, 300.0f, 0.0f);
            p->pos.x = rpos.x;
            p->pos.y = rpos.y;
            p->pos.z = rpos.z;
            p->scale = (float)stage07Smoke[k].unk10;
            col.r = stage07Smoke[k].unk14;
            col.g = stage07Smoke[k].unk14;
            col.b = stage07Smoke[k].unk14;
            colP2 = &col;
            p->color.r = colP2->r;
            p->color.g = colP2->g;
            p->color.b = colP2->b;
            p->color.a = colP2->a;
            k++;
            if (!(k < 10)) {
                break;
            }
        }
    }
}

static void Stage07SmokeUpdate(void)
{
    HU3DPARTICLEDATA *data;
    s32 i;
    HU3DPARTICLE *particle;

    particle = Hu3DData[SSYS->mdl19C].hookData;
    data = particle->data + SSYS->unkFE8;
    for (i = 0; i < 0x1FE; i++) {
        if (data[i].time != 0) {
            if (data[i].scale > 0.0f) {
                data[i].pos.y += data[i].vel.y;
                data[i].vel.y *= 1.01f;
                data[i].scale *= 0.95f;
                data[i].color.r *= 0.995f;
                data[i].color.g *= 0.98f;
                data[i].color.b *= 0.9f;
                data[i].color.a *= 0.95f;
                if (data[i].color.a < 2) {
                    data[i].scale = 0.0f;
                }
            }
            if (++data[i].parManId >= 0xF) {
                data[i].time = data[i].parManId = 0;
                data[i].scale = 0.0f;
            }
        }
    }
}

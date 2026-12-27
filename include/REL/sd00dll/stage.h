#ifndef _REL_SD00DLL_STAGE_H
#define _REL_SD00DLL_STAGE_H

// Declarations for sd00dll/stage.c (Super Duel stage, collision and stage objects).
// Header owner of include/REL/sd00dll.h is another worker; the sys view used by the
// stage code lives here until the shared SdSys covers these fields.

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "REL/sd00dll.h"

// Collision triangle, size 0x134 (stageColMesh / stageColWall entries)
typedef struct SdStageTri_s {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec p0;
    /* 0x18 */ Vec normal;
    /* 0x24 */ Mtx toWorld;
    /* 0x54 */ Mtx toLocal;
    /* 0x84 */ Vec edgePos[3];
    /* 0xA8 */ Vec edgeDir[3];
    /* 0xCC */ float edgeDist[3];
    /* 0xD8 */ Vec wallPos[3];
    /* 0xFC */ Vec wallDir[3];
    /* 0x120 */ float wallDist[3];
    /* 0x12C */ float radius;
    /* 0x130 */ s32 unk130;
} SdStageTri;

// objDataTbl entry, size 0x2C (stage object kinds: dokan, bomhei, ...)
typedef struct SdStageObjData_s {
    /* 0x00 */ s32 type; // 1 = cylinder (height check)
    /* 0x04 */ Vec ofs; // hit center offset
    /* 0x10 */ Vec size; // x = radius, y = height
    /* 0x1C */ s32 hp;
    /* 0x20 */ s32 maxHp;
    /* 0x24 */ float unk24;
    /* 0x28 */ s32 unk28;
} SdStageObjData;

// Stage object, size 0x70 (sys->objP[0..7])
typedef struct SdStageObj_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ s32 timer;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s32 kind; // index of objDataTbl / objUpdateFuncTbl
    /* 0x14 */ s16 model; // -1 = unused
    /* 0x16 */ s16 mdl16;
    /* 0x18 */ s16 mdl18;
    /* 0x1A */ s16 mot1A;
    /* 0x1C */ s16 mot1C;
    /* 0x1E */ u8 pad1E[2];
    /* 0x20 */ s32 flameIdx0;
    /* 0x24 */ s32 flameIdx1;
    /* 0x28 */ Vec pos;
    /* 0x34 */ float radius;
    /* 0x38 */ float height;
    /* 0x3C */ float depth;
    /* 0x40 */ Vec home;
    /* 0x4C */ u8 pad4C[0xC];
    /* 0x58 */ s32 hit;
    /* 0x5C */ s32 active;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ SdStageObjData *data;
    /* 0x68 */ u8 pad68[8];
} SdStageObj;

// View of the SdSys fields the stage code uses
typedef struct SdStageSys_s {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ MGTIMER *timer;
    /* 0x034 */ u8 pad34[0x14];
    /* 0x048 */ s32 mode;
    /* 0x04C */ u8 pad4C[0x10C];
    /* 0x158 */ u8 pad158[4];
    /* 0x15C */ s16 glight;
    /* 0x15E */ s16 stageMdl;
    /* 0x160 */ s16 colMdl[2];
    /* 0x164 */ s16 hamonMdl[2];
    /* 0x168 */ s16 skyMdl;
    /* 0x16A */ u8 pad16A[0x32];
    /* 0x19C */ s16 mdl19C;
    /* 0x19E */ u8 pad19E[4];
    /* 0x1A2 */ s16 mdl1A2;
    /* 0x1A4 */ s16 mdl1A4;
    /* 0x1A6 */ u8 pad1A6[0x3E];
    /* 0x1E4 */ s16 mdl1E4;
    /* 0x1E6 */ u8 pad1E6[2];
    /* 0x1E8 */ s16 mdl1E8;
    /* 0x1EA */ u8 pad1EA[2];
    /* 0x1EC */ s16 mdl1EC;
    /* 0x1EE */ u8 pad1EE[2];
    /* 0x1F0 */ s32 stage;
    /* 0x1F4 */ u8 pad1F4[0x3A0 - 0x1F4];
    /* 0x3A0 */ u8 pad3A0[0xA34 - 0x3A0];
    /* 0xA34 */ Vec basePos[5];
    /* 0xA70 */ void *texBuf;
    /* 0xA74 */ ANIMDATA *hamonAnim0;
    /* 0xA78 */ ANIMDATA *hamonAnim1;
    /* 0xA7C */ float hamonScroll;
    /* 0xA80 */ float hamonSpeed;
    /* 0xA84 */ float hamonMtx[2][3];
    /* 0xA9C */ u8 hamonColor[4];
    /* 0xAA0 */ u8 padAA0[0xB60 - 0xAA0];
    /* 0xB60 */ s32 objActive;
    /* 0xB64 */ SdStageObj *objP;
    /* 0xB68 */ s32 unkB68;
    /* 0xB6C */ s32 unkB6C;
    /* 0xB70 */ u8 padB70[8];
    /* 0xB78 */ HSFOBJECT *backObj[2][20];
    /* 0xC18 */ u8 padC18[0xFE8 - 0xC18];
    /* 0xFE8 */ s32 unkFE8;
    /* 0xFEC */ s32 frame;
    /* 0xFF0 */ s32 stageSe;
} SdStageSys;

// View of SdMachine used by the stage code (collision, stage object hits)
typedef struct SdColMachine_s {
    /* 0x000 */ s32 type;
    /* 0x004 */ u8 pad4[0x24];
    /* 0x028 */ s32 state;
    /* 0x02C */ u8 pad2C[0x64];
    /* 0x090 */ s32 airborne;
    /* 0x094 */ s32 airTimer;
    /* 0x098 */ Mtx mtx;
    /* 0x0C8 */ Vec pos;
    /* 0x0D4 */ Vec rot;
    /* 0x0E0 */ u8 padE0[0x4];
    /* 0x0E4 */ s32 hp;
    /* 0x0E8 */ Vec vel;
    /* 0x0F4 */ u8 padF4[0x4];
    /* 0x0F8 */ Vec push;
    /* 0x104 */ u8 pad104[0x34];
    /* 0x138 */ Vec prevPos;
    /* 0x144 */ u8 pad144[0xC];
    /* 0x150 */ Vec ang;
    /* 0x15C */ u8 pad15C[0x4];
    /* 0x160 */ Vec hitVel;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ float tireDrop[4];
    /* 0x180 */ u8 pad180[0x30];
    /* 0x1B0 */ Vec tire[4];
    /* 0x1E0 */ s32 tireHit[4];
    /* 0x1F0 */ s32 tireKind[4];
    /* 0x200 */ u8 pad200[0x10];
    /* 0x210 */ s32 unk210;
    /* 0x214 */ u8 pad214[0x8];
    /* 0x21C */ Mtx dirMtx;
    /* 0x24C */ u8 pad24C[0x40];
    /* 0x28C */ s32 unk28C;
    /* 0x290 */ u8 pad290[0x98];
    /* 0x328 */ s32 power;
    /* 0x32C */ s32 unk32C;
    /* 0x330 */ u8 pad330[0x4];
    /* 0x334 */ s32 unk334;
    /* 0x338 */ u8 pad338[0xC];
    /* 0x344 */ s32 side;
    /* 0x348 */ u8 pad348[0xC];
    /* 0x354 */ float unk354;
    /* 0x358 */ float unk358;
    /* 0x35C */ float unk35C;
    /* 0x360 */ float tireOfsF;
    /* 0x364 */ float tireOfsB;
    /* 0x368 */ s32 flags;
    /* 0x36C */ Vec tirePos[4];
    /* 0x39C */ u8 pad39C[0x20];
    /* 0x3BC */ s32 bodyNo;
    /* 0x3C0 */ u8 pad3C0[0x38];
} SdColMachine;

#define SSYS ((SdStageSys *)sys)

// ---- public API of stage.c (Vec parameters are passed by value) ----
void SdStageInit(s32 type);
void SdStageMachineCol(SdMachine *m);
void SdStageCreate(s32 type);
void SdStageClose(void);
void SdStageUpdate(void);
void SdStageObjCreate(void);
void SdStageBackRotYSet(s32 side, float rot, float prevRot);
s32 SdStageFloorCheck(Vec *pos, Vec *normOut);
s32 SdStageYOfsFloorCheck(Vec *pos, Vec *normOut, float yOfs);
s32 SdStageWallCheck(Vec *pos, Vec *normOut);
s32 SdStageYOfsWallCheck(Vec *pos, Vec *normOut, float radius);
float SdStageDistCalc(Vec pos);
float SdStageRadiusCalc(void);
void SdStageSprPosGet(s32 *type, Vec *out);
void SdStageRandomPosGet(Vec *out, float ofs);
float SdStageEdgeDistGet(Vec pos);
float SdStageEdgeDistRadiusGet(Vec pos, float radius);
s32 SdStageObjHitCheck(Vec pos, float radius);
s32 SdStageBaseObjHitCheck(Vec pos, float radius);
s32 SdStageObjHitCheck2(Vec pos, float radius, s32 mark);
s32 SdStageBaseObjHitCheck2(Vec pos, float radius, s32 mark);
void SdParticleCameraSet(s32 side);
void SdAuxSet(void);
void StageHamonKill(void);
void StageHamonColorSet(GXColor col);

#endif

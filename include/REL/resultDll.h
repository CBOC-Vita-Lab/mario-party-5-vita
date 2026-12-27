#ifndef REL_RESULTDLL_H
#define REL_RESULTDLL_H

#include "game/data.h"
#include "game/hu3d.h"
#if defined(__MWERKS__) && defined(RESULT_NO_HU3D2DTO3D_PROTO)
// result.c and team.c see no prototype for Hu3D2Dto3D (implicit int return, no argument conversion).
#define Hu3D2Dto3D Hu3D2Dto3D__proto
#include "game/hsfex.h"
#undef Hu3D2Dto3D
int Hu3D2Dto3D();
#else
#include "game/hsfex.h"
#endif
#include "game/sprite.h"
#ifndef __MWERKS__
// The original does not include esprite.h when built with CodeWarrior (implicit declarations).
#include "game/esprite.h"
#endif
#include "game/gamework.h"
#include "game/object.h"
#include "game/process.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/charman.h"
#include "datadir_enum.h"

#define RESULT_DATA(n) DATANUM(DATA_result, n)

typedef struct StageModel_s {
    /* 0x00 */ s32 datanum;
    /* 0x04 */ u32 attr;
    /* 0x08 */ s16 type;
    /* 0x0A */ s16 link;
    /* 0x0C */ s16 mot_link;
    /* 0x0E */ s16 layer;
    /* 0x10 */ u16 camera;
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec rot;
    /* 0x2C */ Vec scale;
} StageModel; // size 0x38

typedef struct StageSprite_s {
    /* 0x00 */ u32 datanum;
    /* 0x04 */ s16 attr;
    /* 0x06 */ s16 prio;
    /* 0x08 */ float x;
    /* 0x0C */ float y;
    /* 0x10 */ GXColor color;
} StageSprite; // size 0x14

void StageModelCreate(StageModel *model_list);
void StageSpriteCreate(StageSprite *sprite_list);
void StageSpriteKill(void);

// result.c
void Result_BattleMain(void);
void Result_TeamMain(void);
void Result_SetScoreSprNum(s16 grpId, s16 num);
#ifdef RESULT_C
void Result_SetBonusSprNum(s16 grpId, s16 num);
#else
// Original callers outside result.c see no prototype (no argument conversion, implicit int return).
int Result_SetBonusSprNum();
#endif
void Result_BgRead(void);
void Result_AddBonusCoin(void);
void Result_GetCoin(s16 *coin);
s32 Result_CharMotEnd(s16 no);
void Result_BoardSave(void);
void Result_Debug(void);

// toueidisp.c
void ToueiDispInit(s16 *charNo);
void ToueiDispClose(void);

extern s32 Result_FastF;
extern s32 Result_BgReadEndF;
extern s16 Result_RandomCoinPlayer;
extern s16 Result_MgNo;
extern s16 StageToueiMdlId[4];
extern s16 StageCharMotId[4][3];
extern s16 StageCharMdlId[4];
extern s16 StageMdlId[128];
extern s16 StageMotId[128];
extern s16 StageSprId[128];

#endif

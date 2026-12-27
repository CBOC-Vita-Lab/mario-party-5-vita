#ifndef _GAME_SPRITE_H
#define _GAME_SPRITE_H

#include "port/id_guard.h"
#include "dolphin.h"
#include "humath.h"

#define HUSPR_DRAWNO_FRONT 0
#define HUSPR_DRAWNO_BACK 127

#define HUSPR_MAX 400
#define HUSPR_GRP_MAX 256

#define HUSPR_NONE -1
#define HUSPR_GRP_NONE -1

#define HUSPR_ATTR_NOANIM 0x1
#define HUSPR_ATTR_LOOP 0x2
#define HUSPR_ATTR_DISPOFF 0x4
#define HUSPR_ATTR_LINEAR 0x8
#define HUSPR_ATTR_FUNC 0x10
#define HUSPR_ATTR_NOPAUSE 0x20
#define HUSPR_ATTR_REVERSE 0x40
#define HUSPR_ATTR_ADDCOL 0x80
#define HUSPR_ATTR_INVCOL 0x100

#include "game/animdata.h"
#include "game/data.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HuSprDispOff(grpId, memberNo) HuSprAttrSet(grpId, memberNo, HUSPR_ATTR_DISPOFF)
#define HuSprDispOn(grpId, memberNo) HuSprAttrReset(grpId, memberNo, HUSPR_ATTR_DISPOFF)

#define HuSprAnimDataRead(fileNum) HuSprAnimRead(HuDataSelHeapReadNum(fileNum, HU_MEMNUM_OVL, HEAP_MODEL))

typedef struct HuSprite_s HUSPRITE;

typedef s16 HUSPRID;
typedef s16 HUSPRGRPID;

typedef void (*HUSPRFUNC)(HUSPRITE *);

struct HuSprite_s {
    u8 r;
    u8 g;
    u8 b;
    u8 drawNo;
    s16 animNo;
    s16 bank;
    s16 attr;
    s16 dirty;
    s16 prio;
    float time;
    HuVec2f pos;
    float zRot;
    HuVec2f scale;
    float speed;
    float a;
    GXTexWrapMode wrapS;
    GXTexWrapMode wrapT;
    s16 uvScaleX;
    s16 uvScaleY;
    Mtx *groupMtx;
    union {
        ANIMDATA *data;
        HUSPRFUNC func;
    };
    ANIMPAT *patP;
    ANIMFRAME *frameP;
    s16 work[4];
    ANIMDATA *bg;
    u16 bgBank;
    s16 scissorX;
    s16 scissorY;
    s16 scissorW;
    s16 scissorH;
};

typedef struct HuSprGrp_s {
    s16 sprNum;
    HuVec2f pos;
    float zRot;
    HuVec2f scale;
    HuVec2f center;
    HUSPRID *sprId;
    Mtx mtx;
    s16 work[4];
} HUSPRGRP;

extern HUSPRITE PORT_ID_TABLE(HuSprData, HUSPR_MAX);
#ifdef PORT_ID_FRONT
#define HuSprData (&HuSprDataTbl[1])
#endif
extern HUSPRGRP PORT_ID_TABLE(HuSprGrpData, HUSPR_GRP_MAX);
#ifdef PORT_ID_FRONT
#define HuSprGrpData (&HuSprGrpDataTbl[1])
#endif

void HuSprInit(void);
void HuSprClose(void);
void HuSprExec(s16 drawNo);
void HuSprBegin(void);
HUSPRITE *HuSprCall(void);
void HuSprFinish(void);
void HuSprPauseSet(BOOL value);
ANIMDATA *HuSprAnimRead(void *data);
void HuSprAnimLock(ANIMDATA *anim);
HUSPRID HuSprCreate(ANIMDATA *anim, s16 prio, s16 bank);
HUSPRID HuSprFuncCreate(HUSPRFUNC func, s16 prio);
HUSPRGRPID HuSprGrpCreate(s16 sprNum);
HUSPRGRPID HuSprGrpCopy(HUSPRGRPID grpId);
void HuSprGrpMemberSet(HUSPRGRPID grpId, s16 memberNo, HUSPRID sprId);
void HuSprGrpMemberKill(HUSPRGRPID grpId, s16 memberNo);
void HuSprGrpKill(HUSPRGRPID grpId);
void HuSprKill(HUSPRID sprId);
void HuSprAnimKill(ANIMDATA *anim);
void HuSprAttrSet(HUSPRGRPID grpId, s16 memberNo, s32 attr);
void HuSprAttrReset(HUSPRGRPID grpId, s16 memberNo, s32 attr);
void HuSprPosSet(HUSPRGRPID grpId, s16 memberNo, float posX, float posY);
void HuSprZRotSet(HUSPRGRPID grpId, s16 memberNo, float z_rot);
void HuSprScaleSet(HUSPRGRPID grpId, s16 memberNo, float scaleX, float scaleY);
void HuSprTPLvlSet(HUSPRGRPID grpId, s16 memberNo, float tpLvl);
void HuSprColorSet(HUSPRGRPID grpId, s16 memberNo, u8 r, u8 g, u8 b);
void HuSprSpeedSet(HUSPRGRPID grpId, s16 memberNo, float speed);
void HuSprBankSet(HUSPRGRPID grpId, s16 memberNo, s16 bank);
void HuSprGrpPosSet(HUSPRGRPID grpId, float posX, float posY);
void HuSprGrpCenterSet(HUSPRGRPID grpId, float centerX, float centerY);
void HuSprGrpZRotSet(HUSPRGRPID grpId, float z_rot);
void HuSprGrpScaleSet(HUSPRGRPID grpId, float scaleX, float scaleY);
void HuSprGrpTPLvlSet(HUSPRGRPID grpId, float tpLvl);
void HuSprGrpDrawNoSet(HUSPRGRPID grpId, s32 drawNo);
void HuSprDrawNoSet(HUSPRGRPID grpId, s16 memberNo, s32 drawNo);
void HuSprPriSet(HUSPRGRPID grpId, s16 memberNo, s16 prio);
void HuSprGrpScissorSet(HUSPRGRPID grpId, s16 x, s16 y, s16 w, s16 h);
void HuSprScissorSet(HUSPRGRPID grpId, s16 memberNo, s16 x, s16 y, s16 w, s16 h);
ANIMDATA *HuSprAnimMake(s16 sizeX, s16 sizeY, s16 dataFmt);
void HuSprBGSet(HUSPRGRPID grpId, s16 memberNo,  ANIMDATA *bg, s16 bgBank);
void HuSprSprBGSet(HUSPRID sprId, ANIMDATA *bg, s16 bgBank);
void AnimDebug(ANIMDATA *anim);

#ifdef TARGET_PC
/* 16:9: where a sprite / group goes in a wide picture, for code that knows better than the generic rule (PORT_WSA_* of port/ws_overrides.h; 0 = the rule).
 * PORT_WSA_CENTRE: positions that come from Hu3D3Dto2D or slide across the screen; PORT_WSA_FILL: positions and sizes made from a camera viewport. */
void HuSprWsSet(HUSPRGRPID grpId, s16 memberNo, s16 anchor);
void HuSprGrpWsSet(HUSPRGRPID grpId, s16 anchor);
void HuSprWsXform(HUSPRITE *sp, float *shift, float *scale);
void HuSprWsCoverSet(HUSPRGRPID grpId, s16 memberNo);   /* 16:9: a photo that covers the picture */
BOOL HuSprWsCover(HUSPRITE *sp);
#endif

void HuSprDispInit(void);
void HuSprDisp(HUSPRITE *sp);
void HuSprAnimNoSetPause(HUSPRGRPID grpId, s16 memberNo, s16 animNo);
#ifndef HU_ENGINE_SRC
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
#endif
void HuSprExecLayerInit(void);
#ifdef HU_ENGINE_SRC
void HuSprExecLayerCameraSet(s16 drawNo, s16 camera, s16 layer);
#else
void HuSprExecLayerCameraSet(s16 drawNo, u16 camera, s16 layer);
#endif
void HuSprExecLayerSet(s16 drawNo, s16 layer);

#ifdef __cplusplus
}
#endif

#endif
#ifndef _PARTYRESULTDLL_STAT_H
#define _PARTYRESULTDLL_STAT_H

#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"

// Per-player result record (0xF6 bytes); owned by partyresult.c.
typedef struct PResStatPlayer_s {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 stars;
    /* 0x06 */ s16 coins;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 detail[10]; // per-category results shown in the detail table
    /* 0x24 */ s16 turnNum;
    /* 0x26 */ s16 starHist[0x34]; // stars per turn
    /* 0x8E */ s16 coinHist[0x34]; // coins per turn
} PResStatPlayer; // size 0xF6

// Per-player motion record (0x14 bytes); owned by partyresult.c.
typedef struct PResStatMotion_s {
    /* 0x00 */ s16 motNo;
    /* 0x02 */ s16 unk2[9];
} PResStatMotion;

// Variables owned by partyresult.c
extern s32 PResLightId;
extern s32 PResTeamF;
extern s16 PResCharNo[4];
extern PResStatPlayer PResPlayer[4];
extern PResStatMotion PResPlayerMotion[4];
extern HU3DMODELID PResPlayerModelId[4];
extern HUPROCESS *objman;

// Functions owned by other units of the module
// TODO(shared header): include/REL/partyresultdll.h
void PResBtnAWait(void);
void PResResultOrderGet(s16 *order, s16 *charOrder, s16 *rank);
void PResResultTeamOrderGet(s16 *order);
s32 PResTeamNameMesGet(s16 charNo0, s16 charNo1);
void ToueiDispInit(HU3DMODELID *mdlId);

void PResStatCreate(void);
void PResStatMain(void);

#endif

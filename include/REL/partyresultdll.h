#ifndef _PARTYRESULTDLL_H
#define _PARTYRESULTDLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/gamework.h"

// Shared structs and globals of the end-of-party results module
// (units partyresult / result / stat / toueidisp / util).

#define PRES_PLAYER_MAX 4
#define PRES_STAT_LEN 52

// Indices into PResPlayerData.detail
#define PRES_DETAIL_STAR 0
#define PRES_DETAIL_COIN 1
#define PRES_DETAIL_MGCOIN 2
#define PRES_DETAIL_MAXCOIN 3
#define PRES_DETAIL_BLUE 4
#define PRES_DETAIL_RED 5
#define PRES_DETAIL_CAPSULE 6
#define PRES_DETAIL_HATENA 7
#define PRES_DETAIL_KUPA 8
#define PRES_DETAIL_DONKEY 9
#define PRES_DETAIL_MAX 10

// Per-player result data, built by PResPlayerCreate (partyresult.c).
// Players are stored in display order (see PResPlayerOrder).
typedef struct PResPlayerData_s {
    /* 0x00 */ s16 charNo;
    /* 0x02 */ s16 playerNo; // original GwPlayer index
    /* 0x04 */ s16 star;
    /* 0x06 */ s16 coin;
    /* 0x08 */ s16 rank; // cleared on creation
    /* 0x0A */ s16 bonusStat[3]; // minigame coins, max coins, ? spaces (one per bonus star)
    /* 0x10 */ s16 detail[PRES_DETAIL_MAX]; // per-category totals shown in the stat detail table (PRES_DETAIL_*)
    /* 0x24 */ s16 turnMax;
    /* 0x26 */ s16 starStat[PRES_STAT_LEN]; // [0] holds the handicap
    /* 0x8E */ s16 coinStat[PRES_STAT_LEN]; // [0] holds the starting coins (10)
} PResPlayerData; // size = 0xF6

// Motion ids per player (PResPlayerMotion[i].motion[n])
typedef struct PResMotionData_s {
    /* 0x00 */ s16 motion[10];
} PResMotionData; // size = 0x14

// partyresult.c
extern s32 PResLightId;
extern s32 PResTeamF;
extern s16 PResCharNo[PRES_PLAYER_MAX];
extern s16 PResPlayerOrder[PRES_PLAYER_MAX];
extern PResPlayerData PResPlayer[PRES_PLAYER_MAX];
extern PResMotionData PResPlayerMotion[PRES_PLAYER_MAX];
extern HU3DMODELID PResPlayerModelId[PRES_PLAYER_MAX * 2];
extern u8 PResLanguageNo;
extern HUPROCESS *objman;
extern void PResExit(void);

// result.c
extern void PResResultCreate(void);
extern void PResResultMain(void);
extern s32 PResResultOrderGet(s16 *order, s16 *charOrder, s16 *rank);
extern s32 PResResultTeamOrderGet(s16 *order);

// stat.c
extern void PResStatCreate(void);
extern void PResStatMain(void);

// toueidisp.c
extern void ToueiDispInit(HU3DMODELID *modelIdP);

// util.c
extern s32 PResTeamNameMesGet(s16 a, s16 b);
extern void PResBtnAWait(void);
extern void PResComInputWait(s16 winId); // winId is unused by the original

#endif

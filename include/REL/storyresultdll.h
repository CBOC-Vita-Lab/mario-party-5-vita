#ifndef _STORYRESULTDLL_H
#define _STORYRESULTDLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/gamework.h"

// Shared declarations of the story mode results module
// (units storyresult / rank / effect).

// Rank work, built by PResCreate (storyresult.c) and read by SRankCreate (rank.c).
typedef struct SRankWork_s {
    /* 0x00 */ s16 dif; // story difficulty (GwPlayerConf->dif)
    /* 0x02 */ s16 totalRank; // overall rank 0..4
    /* 0x04 */ s16 mapNum; // number of boards played
    /* 0x06 */ s16 mapRank[5]; // per-board rank 0..3 (3 is best)
} SRankWork_t; // size = 0x10

// storyresult.c
extern SRankWork_t SRankWork;
extern s16 CapsuleMdlId;
extern s16 CharMdlId;
extern s16 PResDiff;
extern HUPROCESS *objman;

// rank.c
extern void SRankCreate(void);
extern void SRankExec(void);

// effect.c
extern float CapsuleGlowTPLvl;
extern void ToueiDispInit(void);
extern void DispZClear(void);

#endif

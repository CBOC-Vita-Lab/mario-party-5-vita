#ifndef _MGMATCHDLL_H
#define _MGMATCHDLL_H

#include "dolphin.h"
#include "game/hsfex.h"

// TODO: fill in from mgmatch.c (size 0x34)
typedef struct MatchPlayer_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 mot[11];
    /* 0x18 */ s16 playerNo;
    /* 0x1A */ s16 charNo;
    /* 0x1C */ s16 vibNo;
    /* 0x1E */ s8 unk1E;
    /* 0x1F */ s8 state;
    /* 0x20 */ float unk20;
    /* 0x24 */ float unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
    /* 0x30 */ float unk30;
} MatchPlayer;

typedef struct MatchGame_s {
    /* 0x0 */ u16 ovl;
    /* 0x2 */ s16 snd;
    /* 0x4 */ s8 game;
    /* 0x5 */ s8 isFinal;
} MatchGame;

typedef struct MatchObj28_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 state;
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ float sx;
    /* 0x0C */ float sy;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec scale;
} MatchObj28;

typedef struct MatchSeq_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec target;
    /* 0x1C */ Vec target2;
    /* 0x28 */ s16 player;
    /* 0x2A */ s16 mot0;
    /* 0x2C */ s16 mot1;
    /* 0x2E */ u8 unk2E[2];
} MatchSeq;

typedef struct MatchWork_s {
    /* 0x000 */ void *objman;
    /* 0x004 */ s16 camNo;
    /* 0x006 */ s16 winId;
    /* 0x008 */ s8 curPlayer;
    /* 0x009 */ u8 unk9[3];
    /* 0x00C */ u32 flagsA;
    /* 0x010 */ u32 flagsB;
    /* 0x014 */ MatchPlayer players[4];
    /* 0x0E4 */ s16 posModel;
    /* 0x0E6 */ s16 posFrames;
    /* 0x0E8 */ Vec posTarget;
    /* 0x0F4 */ Vec posStart;
    /* 0x100 */ Vec posCur;
    /* 0x10C */ u8 unk10C[0x118 - 0x10C];
    /* 0x118 */ s16 unk118;
    /* 0x11A */ u8 unk11A[2];
    /* 0x11C */ Vec camCur;
    /* 0x128 */ Vec camStart;
    /* 0x134 */ Vec parPos;
    /* 0x140 */ MatchObj28 objs[7];
    /* 0x258 */ s16 modelIds[0x3D];
    /* 0x2D2 */ s16 camMot[2];
    /* 0x2D6 */ u8 unk2D6[2];
    /* 0x2D8 */ CAMMOTIONWORK path[0x32];
    /* 0xC38 */ s32 pathCnt;
    /* 0xC3C */ s32 movieState;
    /* 0xC40 */ void *movieAnims[21];
    /* 0xC94 */ s32 parman[4];
    /* 0xCA4 */ s16 parTimer[4];
    /* 0xCAC */ s16 parMaxTime;
    /* 0xCAE */ u8 unkCAE[2];
    /* 0xCB0 */ MatchSeq seq[7];
    /* 0xE00 */ s32 unkE00;
    /* 0xE04 */ u32 syncMask;
    /* 0xE08 */ s16 movieAnim;
    /* 0xE0A */ s16 movieIdx;
    /* 0xE0C */ s32 sfxId;
    /* 0xE10 */ s32 bgm;
    /* 0xE14 */ s32 loadDone;
    /* 0xE18 */ s32 dirIdx;
    /* 0xE1C */ s16 turnMode;
    /* 0xE1E */ u8 unkE1E[2];
    /* 0xE20 */ float turnSpeed;
    /* 0xE24 */ s16 light;
    /* 0xE26 */ s16 camReq;
    /* 0xE28 */ float camSpeed;
    /* 0xE2C */ s16 camPan;
    /* 0xE2E */ u8 unkE2E[2];
} MatchWork;

typedef struct MatchData_s {
    /* 0x00 */ s8 round;
    /* 0x01 */ s8 gameIdx[0x15];
    /* 0x16 */ u8 flags;
    /* 0x17 */ s8 score[4];
    /* 0x1B */ s8 mode;
    /* 0x1C */ s8 nTeams;
    /* 0x1D */ s8 cols;
    /* 0x1E */ s8 cur;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ s32 chars[4];
    /* 0x30 */ s8 nGames;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ MatchGame games[20];
    /* 0xAA */ u8 unkAA[6];
    /* 0xB0 */ Vec camPos;
    /* 0xBC */ Vec camUp;
    /* 0xC8 */ Vec camTarget;
    /* 0xD4 */ float camFov;
} MatchData;

// Helpers defined in mgmatch.c, used by mess.c / score.c
s16 fn_1_458(void);
void fn_1_46C(void);
void fn_1_4B4(void);
s32 fn_1_510(void);
u32 fn_1_528(void);
s8 fn_1_588(void);
s8 fn_1_59C(void);
s8 fn_1_5B0(s32 arg0);
void fn_1_5D0(s32 arg0, s32 arg1);
s8 fn_1_624(void);
s32 fn_1_638(void);
s32 fn_1_64C(s32 *arg0, s32 *arg1, s32 *arg2);
void fn_1_87C(s32 arg0);
void fn_1_898(u32 arg0);
u32 fn_1_8B4(s32 arg0);
void fn_1_924(s32 arg0);
void fn_1_940(u32 arg0);

#endif

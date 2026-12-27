#ifndef M562DLL_FIRE_H
#define M562DLL_FIRE_H

#include "game/hu3d.h"
#include "dolphin.h"

struct M562Work_s;
struct M562FireMain_s;
struct M562FireFx_s;

// One fireball enemy, size 0x7C
typedef struct M562FireObj_s {
    /* 0x00 */ struct M562FireMain_s *main;
    /* 0x04 */ s16 no;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s32 active;
    /* 0x0C */ s32 shown;
    /* 0x10 */ u16 state;
    /* 0x12 */ u16 subState;
    /* 0x14 */ s16 timer;
    /* 0x16 */ s16 subTimer;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 modelId;
    /* 0x1E */ s16 motId[8];
    /* 0x2E */ s16 shadowId;
    /* 0x30 */ s32 isLeader;
    /* 0x34 */ float angle;
    /* 0x38 */ float angleGoal;
    /* 0x3C */ s16 motNo;
    /* 0x3E */ s16 motNoGoal;
    /* 0x40 */ s32 motLoop;
    /* 0x44 */ Vec pos;
    /* 0x50 */ Vec rot;
    /* 0x5C */ char unk5C[8];
    /* 0x64 */ float velY;
    /* 0x68 */ struct M562FireFx_s *fx;
    /* 0x6C */ s16 fxStep;
    /* 0x6E */ s16 fxTimer;
    /* 0x70 */ s16 fxWait;
    /* 0x72 */ s16 savedMotNo;
    /* 0x74 */ s16 smokeModelId;
    /* 0x76 */ char unk76[2];
    /* 0x78 */ s32 smokeOn;
} M562FireObj;

// Flame breath effect, size 0x54
typedef struct M562FireFx_s {
    /* 0x00 */ struct M562FireMain_s *main;
    /* 0x04 */ char unk4[2];
    /* 0x06 */ s16 timer;
    /* 0x08 */ s32 active;
    /* 0x0C */ s32 shown;
    /* 0x10 */ s32 hold;
    /* 0x14 */ s32 running;
    /* 0x18 */ s32 emitting;
    /* 0x1C */ s16 particleId;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ Vec pos;
    /* 0x2C */ float angle;
    /* 0x30 */ s16 life[12];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ char unk4A[2];
    /* 0x4C */ M562FireObj *owner;
    /* 0x50 */ s32 sndId;
} M562FireFx;

// Fire minigame object, size 0x1304, at M562Work+0x88C
typedef struct M562FireMain_s {
    /* 0x0000 */ struct M562Work_s *work;
    /* 0x0004 */ s32 running;
    /* 0x0008 */ s32 active;
    /* 0x000C */ M562FireObj obj[35];
    /* 0x1100 */ s16 aliveCnt;
    /* 0x1102 */ char unk1102[2];
    /* 0x1104 */ ANIMDATA *flameAnim;
    /* 0x1108 */ M562FireFx fx[6];
    /* 0x1300 */ s16 smokeModelId;
    /* 0x1302 */ s16 smokeMotId;
} M562FireMain;

void fn_1_13CFC(M562FireMain *fire, struct M562Work_s *work);
void fn_1_140E4(M562FireMain *fire);
void fn_1_14190(M562FireMain *fire);

#endif

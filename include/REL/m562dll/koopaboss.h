#ifndef M562DLL_KOOPABOSS_H
#define M562DLL_KOOPABOSS_H

#include "dolphin.h"
#include "REL/m562dll.h"

struct M562BossObj_s;
struct M562BossBombMgr_s;

// View of one sun bomb (sunbomb.c), size 0x78, as koopaboss.c reads it
typedef struct M562BossBomb_s {
    /* 0x00 */ struct M562BossBombMgr_s *mgr;
    /* 0x04 */ u16 state;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ s16 kind;
    /* 0x0E */ char unkE[2];
    /* 0x10 */ s32 active;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ float radius;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char unk24[0x14];
    /* 0x38 */ Vec pos;
    /* 0x44 */ Vec vel;
    /* 0x50 */ char unk50[0xC];
    /* 0x5C */ Vec target;
    /* 0x68 */ float velY;
    /* 0x6C */ float velX;
    /* 0x70 */ char unk70[4];
    /* 0x74 */ float velZ;
} M562BossBomb;

// Sun bomb manager embedded in the boss at +0x14C (sunbomb.c), size 0x2A8
typedef struct M562BossBombMgr_s {
    /* 0x000 */ struct M562BossObj_s *boss;
    /* 0x004 */ M562BossBomb bomb[5];
    /* 0x25C */ s16 count;
    /* 0x260 */ char unk260[0x34];
    /* 0x294 */ s32 ringOn;
    /* 0x298 */ Vec ringPos;
    /* 0x2A4 */ float ringRadius;
} M562BossBombMgr;

// Bowser boss (koopaboss.c), size 0x3F8, at M562Work+0x3C4 (M562Koopa.boss)
typedef struct M562BossObj_s {
    /* 0x000 */ M562Work *work;
    /* 0x004 */ u16 state;
    /* 0x006 */ u16 mode;
    /* 0x008 */ s16 timer;
    /* 0x00A */ s16 timerA;
    /* 0x00C */ u16 prevState;
    /* 0x00E */ s16 interval;
    /* 0x010 */ s32 enable;
    /* 0x014 */ s32 shown;
    /* 0x018 */ s16 hp;
    /* 0x01A */ char unk1A[2];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s16 mdl;
    /* 0x022 */ s16 mot[19];
    /* 0x048 */ char unk48[8];
    /* 0x050 */ s16 motNo;
    /* 0x052 */ s16 motGoal;
    /* 0x054 */ s32 motLoop;
    /* 0x058 */ Vec pos;
    /* 0x064 */ Vec rot;
    /* 0x070 */ char unk70[8];
    /* 0x078 */ float rotY;
    /* 0x07C */ float rotGoal;
    /* 0x080 */ Mtx hookR;
    /* 0x0B0 */ Mtx hookL;
    /* 0x0E0 */ Mtx head;
    /* 0x110 */ s32 hookRValid;
    /* 0x114 */ s32 hookLValid;
    /* 0x118 */ s32 headValid;
    /* 0x11C */ s16 fireMdl;
    /* 0x11E */ s16 fireMot;
    /* 0x120 */ s16 impactMdl;
    /* 0x122 */ s16 impactMot;
    /* 0x124 */ s16 fireStep;
    /* 0x126 */ s16 fireTimer;
    /* 0x128 */ float fireScale;
    /* 0x12C */ s32 fireStart;
    /* 0x130 */ s16 fireShadowMdl;
    /* 0x132 */ s16 chargeMdl;
    /* 0x134 */ s16 chargeMot;
    /* 0x136 */ s16 orbMdl;
    /* 0x138 */ s16 orbMot;
    /* 0x13A */ s16 hitMdl;
    /* 0x13C */ s16 hitMot;
    /* 0x140 */ s32 hitOn;
    /* 0x144 */ s16 light;
    /* 0x146 */ char unk146[2];
    /* 0x148 */ float lightAmt;
    /* 0x14C */ M562BossBombMgr bombs;
    /* 0x3F4 */ s32 sndId;
} M562BossObj;

#define M562_BOSSOBJ(w) ((M562BossObj *)((char *)(w) + 0x3C4))

void fn_1_F784(M562BossObj *boss, M562Work *work);
void fn_1_10018(M562BossObj *boss);
Mtx *fn_1_1010C(M562BossObj *boss);
Mtx *fn_1_10160(M562BossObj *boss);
Mtx *fn_1_101B4(M562BossObj *boss);
void fn_1_10208(M562BossObj *boss);
void fn_1_11054(M562BossObj *boss);

#endif

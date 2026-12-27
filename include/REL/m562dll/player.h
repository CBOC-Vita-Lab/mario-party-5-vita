#ifndef M562DLL_PLAYER_H
#define M562DLL_PLAYER_H

#include "dolphin.h"
#include "game/object.h"
#include "REL/m562dll.h"

// Pad snapshot, size 0x1C, embedded at M562PlayerObj+0x6C
typedef struct M562PlayerInput_s {
    /* 0x00 */ struct M562PlayerObj_s *player;
    /* 0x04 */ s32 padNo;
    /* 0x08 */ s32 btn;
    /* 0x0C */ s32 btnDown;
    /* 0x10 */ s8 stkX;
    /* 0x11 */ s8 stkY;
    /* 0x12 */ u16 btnRep;
    /* 0x14 */ s8 subStkX;
    /* 0x15 */ s8 subStkY;
    /* 0x16 */ u8 trigL;
    /* 0x17 */ u8 trigR;
    /* 0x18 */ u8 dStk;
    /* 0x19 */ u8 dStkRep;
    /* 0x1A */ char unk1A[2];
} M562PlayerInput;

struct M562FireObj_s;
struct M562BossBomb_s;

// Player object (player.c), size 0x138, at M562Work+0x28.
// Offsets verified against player.s and the users in koopa.s/fire.s; replaces M562Player of m562dll.h.
typedef struct M562PlayerObj_s {
    /* 0x000 */ M562Work *work;
    /* 0x004 */ u16 state;
    /* 0x006 */ u16 mode;
    /* 0x008 */ u16 sub;
    /* 0x00A */ s16 timerA;
    /* 0x00C */ s32 visible;
    /* 0x010 */ s16 blink;
    /* 0x012 */ s16 invuln;
    /* 0x014 */ s16 padNo;
    /* 0x016 */ char unk16[2];
    /* 0x018 */ s32 charNo;
    /* 0x01C */ s32 grp;
    /* 0x020 */ OMOBJ *obj;
    /* 0x024 */ s16 mdl;
    /* 0x026 */ char unk26[0x3E];
    /* 0x064 */ s16 mdl64;
    /* 0x066 */ s16 mot66;
    /* 0x068 */ float height;
    /* 0x06C */ M562PlayerInput input;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ s16 hp;
    /* 0x08E */ char unk8E[2];
    /* 0x090 */ float rotY;
    /* 0x094 */ float unk94;
    /* 0x098 */ s16 unk98;
    /* 0x09A */ s16 unk9A;
    /* 0x09C */ s32 unk9C;
    /* 0x0A0 */ Vec pos;
    /* 0x0AC */ Vec unkAC;
    /* 0x0B8 */ Vec *modelPos;
    /* 0x0BC */ Vec *modelRot;
    /* 0x0C0 */ float unkC0;
    /* 0x0C4 */ float jumpSpd;
    /* 0x0C8 */ Mtx hookR;
    /* 0x0F8 */ Mtx hookL;
    /* 0x128 */ s32 hookRValid;
    /* 0x12C */ s32 hookLValid;
    /* 0x130 */ struct M562FireObj_s *holdFire;
    /* 0x134 */ struct M562BossBomb_s *holdBomb;
} M562PlayerObj;

void fn_1_6B28(M562PlayerObj *player, s16 idx, M562Work *work);
void fn_1_6FBC(M562PlayerObj *player);
Mtx *fn_1_7044(M562PlayerObj *player);
Mtx *fn_1_70A8(M562PlayerObj *player);
void fn_1_710C(M562PlayerObj *player);
s32 fn_1_7174(M562PlayerObj *player);
void fn_1_AD68(M562PlayerObj *player);
s32 fn_1_AD98(M562PlayerObj *player, Vec *dir, float rate);

#define M562_PLAYER(w) ((M562PlayerObj *)((char *)(w) + 0x28))

#endif

#ifndef M562DLL_KOOPA_H
#define M562DLL_KOOPA_H

#include "dolphin.h"
#include "REL/m562dll.h"

// Koopa object (koopa.c), size 0x4B0, at M562Work+0x30C. The part at +0xB8 is the boss (koopaboss.c).
// NOTE for the header owner: m562dll.h's M562Koopa is incomplete; this is the verified layout.
typedef struct M562KoopaObj_s {
    /* 0x000 */ M562Work *work;
    /* 0x004 */ u16 state;
    /* 0x006 */ u16 mode;
    /* 0x008 */ u16 sub;
    /* 0x00A */ s16 timerA;
    /* 0x00C */ s16 timerC;
    /* 0x00E */ s16 timerE;
    /* 0x010 */ s16 timer10;
    /* 0x012 */ char unk12[2];
    /* 0x014 */ s32 enable;
    /* 0x018 */ s32 shown;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s16 mdl;
    /* 0x022 */ s16 mot[14];
    /* 0x03E */ char unk3E[2];
    /* 0x040 */ float rotY;
    /* 0x044 */ float rotGoal;
    /* 0x048 */ s16 motNo;
    /* 0x04A */ s16 motGoal;
    /* 0x04C */ s32 motLoop;
    /* 0x050 */ s16 shiftWait;
    /* 0x052 */ s16 shiftTimer;
    /* 0x054 */ Vec pos;
    /* 0x060 */ Vec rot;
    /* 0x06C */ char unk6C[8];
    /* 0x074 */ float velY;
    /* 0x078 */ float speed;
    /* 0x07C */ float speedBase;
    /* 0x080 */ Vec dir;
    /* 0x08C */ Vec target;
    /* 0x098 */ Vec tilePos;
    /* 0x0A4 */ Vec startPos;
    /* 0x0B0 */ struct M562Tile_s *tile;
    /* 0x0B4 */ float prevTime;
    /* 0x0B8 */ char boss[0x3F8];
} M562KoopaObj;

#define M562_KOOPA(w) ((M562KoopaObj *)((char *)(w) + 0x30C))

void fn_1_B2E0(M562KoopaObj *koopa, M562Work *work);
void fn_1_B4F8(M562KoopaObj *koopa);
void fn_1_B578(M562KoopaObj *koopa);

#endif

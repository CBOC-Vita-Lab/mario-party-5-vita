#ifndef M562DLL_FIRERING_H
#define M562DLL_FIRERING_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "REL/m562dll.h"

struct M562RingObj_s;

// One fire ring (particle circle around the arena), size 0x34
typedef struct M562RingPiece_s {
    /* 0x00 */ struct M562RingObj_s *ring;
    /* 0x04 */ s16 frame;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s32 active;
    /* 0x0C */ s32 lit;
    /* 0x10 */ s16 mdl;
    /* 0x12 */ s16 mdl2;
    /* 0x14 */ s16 no;
    /* 0x16 */ s16 count;
    /* 0x18 */ s16 glow;
    /* 0x1A */ char unk1A[2];
    /* 0x1C */ Vec pos;
    /* 0x28 */ float angle;
    /* 0x2C */ float radius;
    /* 0x30 */ s16 light;
    /* 0x32 */ char unk32[2];
} M562RingPiece;

// Fire ring attack controller (firering.c), size 0xD0, at M562Work+0x7BC
typedef struct M562RingObj_s {
    /* 0x00 */ M562Work *work;
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 mode;
    /* 0x08 */ s16 timer;
    /* 0x0A */ s16 timerA;
    /* 0x0C */ s16 patNo;
    /* 0x0E */ char unkE[2];
    /* 0x10 */ s32 enable;
    /* 0x14 */ s32 running;
    /* 0x18 */ M562RingPiece piece[3];
    /* 0xB4 */ char unkB4[4];
    /* 0xB8 */ ANIMDATA *anim0;
    /* 0xBC */ ANIMDATA *anim1;
    /* 0xC0 */ s16 order[6];
    /* 0xCC */ s32 sndId;
} M562RingObj;

#define M562_FIRERING(w) ((M562RingObj *)((char *)(w) + 0x7BC))

void fn_1_18E88(M562RingObj *ring, M562Work *work);
void fn_1_18F5C(M562RingObj *ring);
void fn_1_18FC8(M562RingObj *ring);

#endif

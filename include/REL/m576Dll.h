#ifndef _M576DLL_H
#define _M576DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/mg/actman.h"

// AI work of one computer player (0x44 bytes, allocated by fn_1_C1EC in stage.c)
typedef struct M576AiWork_s {
    /* 0x00 */ MGPLAYER *player;
    /* 0x04 */ s8 unk4;
    /* 0x08 */ Vec *unk8; // recorded path points (unkE capacity)
    /* 0x0C */ s16 unkC; // number of points
    /* 0x0E */ s16 unkE; // capacity
    /* 0x10 */ Vec unk10; // target position
    /* 0x1C */ Vec unk1C; // actor position of the last frame
    /* 0x28 */ float unk28; // arrive distance
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s8 unk38;
    /* 0x3C */ s32 unk3C; // AI mode
    /* 0x40 */ s8 unk40;
    /* 0x41 */ s8 unk41;
} M576AiWork; // size 0x44

// Functions of m576.c used by stage.c (AI) and score.c
s32 fn_1_174(s32 idx, Vec *out);
s32 fn_1_1BC(Vec *out);
s32 fn_1_234(Vec *out);
s32 fn_1_424(s32 playerNo);
s32 fn_1_59C(void);
s32 fn_1_5F4(s32 id, Vec *pos);
s32 fn_1_668(MGPLAYER **player, Vec *outPos, float *outDist);
s32 fn_1_798(MGPLAYER **player);
s32 fn_1_854(s32 id);
s32 fn_1_8AC(s32 *outPlayer, Vec *outPos);
void fn_1_9A4(s32 playerNo, Vec *pos);
s32 fn_1_9EC(s32 id);
u32 fn_1_A54(s32 id);

// Functions of score.c used by m576.c
void fn_1_EA08(HUPROCESS *proc);
void fn_1_EEC0(s32 playerNo);
void fn_1_EEF8(s32 playerNo);

#endif

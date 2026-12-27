#ifndef _M505DLL_H
#define _M505DLL_H

#include "game/object.h"
#include "game/hu3d.h"

// Per-player work (OMOBJ.data of the four player objects), size 0x68
typedef struct M505Player_s {
    /* 0x00 */ s32 no; // index in the objects, 0-3
    /* 0x04 */ s32 playerNo; // GwPlayerConf index
    /* 0x08 */ s32 charIdx; // character index, capped at 9
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 padNo; // -1 for CPU
    /* 0x14 */ s32 dif; // CPU difficulty
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 motNo;
    /* 0x20 */ s32 forceMotNo;
    /* 0x24 */ s32 state;
    /* 0x28 */ s32 stateTime;
    /* 0x2C */ float unk2C;
    /* 0x30 */ float speed;
    /* 0x34 */ float velX;
    /* 0x38 */ float velY;
    /* 0x3C */ float velZ;
    /* 0x40 */ float headRot;
    /* 0x44 */ float prevX;
    /* 0x48 */ s32 prevMotId;
    /* 0x4C */ float prevMotTime;
    /* 0x50 */ s32 stkX;
    /* 0x54 */ s32 stkY;
    /* 0x58 */ s32 aiDir;
    /* 0x5C */ s32 aiTime;
    /* 0x60 */ s32 moveDir;
    /* 0x64 */ s32 moveTime;
} M505Player; // size 0x68

// Billboard effect (lbl_1_bss_1F7C[0x280]), size 0x30
typedef struct M505Effect_s {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ float rotA;
    /* 0x10 */ float rotB;
    /* 0x14 */ float zOfs;
    /* 0x18 */ float unk18;
    /* 0x1C */ float unk1C;
    /* 0x20 */ float scaleZ;
    /* 0x24 */ float scaleX;
    /* 0x28 */ u8 side;
    /* 0x29 */ u8 type;
    /* 0x2C */ s32 time; // -1: unused
} M505Effect; // size 0x30

// Object slot (lbl_1_bss_9D1C[0x40]), size 0x940
typedef struct M505Obj_s {
    /* 0x000 */ float x;
    /* 0x004 */ float y;
    /* 0x008 */ float z;
    /* 0x00C */ float unkC;
    /* 0x010 */ float unk10;
    /* 0x014 */ float unk14;
    /* 0x018 */ float unk18;
    /* 0x01C */ float unk1C;
    /* 0x020 */ float unk20;
    /* 0x024 */ float unk24;
    /* 0x028 */ s32 no; // -1: unused
    /* 0x02C */ u8 kind;
    /* 0x02D */ u8 unk2D;
    /* 0x02E */ u8 pic;
    /* 0x02F */ u8 pad2F;
    /* 0x030 */ s16 unk30;
    /* 0x032 */ s16 unk32;
    /* 0x034 */ s16 unk34;
    /* 0x036 */ s8 unk36;
    /* 0x037 */ u8 unk37;
    /* 0x038 */ u8 unk38[0x904];
    /* 0x93C */ u8 alpha;
    /* 0x93D */ u8 pad93D[3];
} M505Obj; // size 0x940

// Dust puff (lbl_1_bss_977C[0x48]), size 0x14
typedef struct M505Dust_s {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ u8 type;
    /* 0x10 */ s32 time; // -1: unused
} M505Dust; // size 0x14

// Splash/spark (lbl_1_bss_11FC[0x60]), size 0x24
typedef struct M505Splash_s {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ float unkC;
    /* 0x10 */ s8 unk10;
    /* 0x14 */ float unk14;
    /* 0x18 */ u8 alpha;
    /* 0x19 */ u8 frame;
    /* 0x1A */ u8 type;
    /* 0x1C */ s32 time; // -1: unused
    /* 0x20 */ s8 flag;
} M505Splash; // size 0x24

// Queued sound effect slot (lbl_1_bss_2ED50[11]), size 0x20
typedef struct M505Snd_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ float x[3];
    /* 0x10 */ s32 pan[3]; // nonzero: pan by x position
    /* 0x1C */ s32 handle;
} M505Snd; // size 0x20

#endif

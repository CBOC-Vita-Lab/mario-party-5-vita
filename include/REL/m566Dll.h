#ifndef _M566DLL_H
#define _M566DLL_H

#include "dolphin.h"
#include "game/object.h"

// spawn position + facing of each player (data_15C)
typedef struct M566SpawnPos_s {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ float rotY;
} M566SpawnPos;

// Per-player work, size 0x108 (OMOBJ.data of the four player objects)
typedef struct M566Player_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C[4];
    /* 0x3C */ float unk3C;
    /* 0x40 */ float unk40;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ float unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ float unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70[0x1D];
    /* 0xE4 */ s32 unkE4;
    /* 0xE8 */ float unkE8;
    /* 0xEC */ float unkEC;
    /* 0xF0 */ float unkF0;
    /* 0xF4 */ s32 unkF4;
    /* 0xF8 */ float unkF8;
    /* 0xFC */ s32 unkFC;
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 unk104;
} M566Player;

// bss_1810[0x1D], size 0x60
typedef struct M566Item_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
    /* 0x30 */ float unk30;
    /* 0x34 */ float unk34;
    /* 0x38 */ float unk38;
    /* 0x3C */ float unk3C;
    /* 0x40 */ char unk40[0xC];
    /* 0x4C */ Quaternion unk4C;
    /* 0x5C */ char unk5C[4];
} M566Item;

// bss_1600[0xB], size 0x30
typedef struct M566Obstacle_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ float unk10;
    /* 0x14 */ float unk14;
    /* 0x18 */ float unk18;
    /* 0x1C */ float unk1C;
    /* 0x20 */ float unk20;
    /* 0x24 */ float unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
} M566Obstacle;

// bss_600[0x80], size 0x20
typedef struct M566Particle_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ float unk8;
    /* 0x0C */ float unkC;
    /* 0x10 */ float unk10;
    /* 0x14 */ float unk14;
    /* 0x18 */ float unk18;
    /* 0x1C */ float unk1C;
} M566Particle;

// bss_E0[0x29], size 0x20: queued sound effects (position per queued play)
typedef struct M566Snd_s {
    /* 0x00 */ s32 cnt;
    /* 0x04 */ float x[3];
    /* 0x10 */ float z[3];
    /* 0x1C */ s32 handle;
} M566Snd;

#endif

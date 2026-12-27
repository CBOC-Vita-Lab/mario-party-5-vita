#ifndef _M518DLL_H
#define _M518DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/process.h"
#include "game/sprite.h"

typedef struct M518Tile_s M518Tile;
typedef struct M518Hud_s M518Hud;
typedef struct M518Dec_s M518Dec;
typedef struct M518Eff_s M518Eff;
typedef struct M518Map_s M518Map;     // board map data (fn_1_9860)


// Particle holder (0x1C bytes, allocated by fn_1_DD40).
typedef struct M518Part_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s16 mdl;
    /* 0x06 */ char pad6[2];
    /* 0x08 */ ANIMDATA *anim;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 size;
} M518Part;

// Ring buffer queue used for tile coordinates (0x10 bytes, fn_1_DC14).
typedef struct M518Queue_s {
    /* 0x00 */ s32 *buf;
    /* 0x04 */ s32 cap;
    /* 0x08 */ s32 tail;
    /* 0x0C */ s32 head;
} M518Queue;

typedef struct M518ModelPair_s {
    s32 id[2];
} M518ModelPair;

typedef struct M518Size_s {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} M518Size;

// Grid position (by-value struct arguments are passed as pointers to a copy).
typedef struct M518Pos_s {
    s8 x;
    s8 y;
} M518Pos;

// Unsigned view of a grid position (the original loads the player's grid bytes unsigned).
typedef struct M518UPos_s {
    u8 x;
    u8 y;
} M518UPos;

typedef struct M518PosRot_s {
    Vec pos;
    Vec rot;
} M518PosRot;

// Light data in rodata (position, aim, color).
typedef struct M518Light_s {
    Vec pos;
    Vec aim;
    GXColor color;
} M518Light;

// Per-player piece/cursor actor (0xF0 bytes, allocated by fn_1_2D24).
typedef struct M518Player_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 slot;
    /* 0x06 */ s16 playerNo;
    /* 0x08 */ s16 kind;
    /* 0x0A */ s16 charNo;
    /* 0x0C */ s16 mdl[2];
    /* 0x10 */ char pad10[2];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ char pad1E[2];
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec rot;
    /* 0x38 */ Vec scale;
    /* 0x44 */ char pad44[0x18];
    /* 0x5C */ Vec unk5C;
    /* 0x68 */ Vec unk68;
    /* 0x74 */ Vec unk74;
    /* 0x80 */ Vec unk80;
    /* 0x8C */ Vec unk8C;
    /* 0x98 */ float tpLvl;
    /* 0x9C */ union {
        M518Pos grid;
        M518UPos ugrid;
    };
    /* 0x9E */ M518Pos prevGrid;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ char padA2[2];
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ s16 unkAA;
    /* 0xAC */ s16 unkAC;
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ s16 unkC2;
    /* 0xC4 */ s16 unkC4;
    /* 0xC6 */ s16 unkC6;
    /* 0xC8 */ s16 unkC8;
    /* 0xCA */ s16 unkCA;
    /* 0xCC */ M518Pos target;
    /* 0xCE */ s16 padNo;
    /* 0xD0 */ s16 unkD0;
    /* 0xD2 */ s16 unkD2;
    /* 0xD4 */ s16 unkD4;
    /* 0xD6 */ char padD6[2];
    /* 0xD8 */ M518Queue *unkD8;
    /* 0xDC */ M518Queue *unkDC[4];
    /* 0xEC */ HUPROCESS *proc;
} M518Player; // size = 0xF0

// Board cell actor (0x34 bytes, allocated by fn_1_C9F4).
struct M518Tile_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 idx;
    /* 0x06 */ s16 type;
    /* 0x08 */ s16 mdl;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ M518Pos grid;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec rot;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ HUPROCESS *proc;
}; // size = 0x34

// Per-player character/HUD actor (0x4C bytes, allocated by fn_1_A9A4).
struct M518Hud_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 playerNo;
    /* 0x06 */ s16 mdl;
    /* 0x08 */ s16 mot[7];
    /* 0x16 */ char pad16[2];
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec rot;
    /* 0x30 */ Vec unk30;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 charNo;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ HUPROCESS *proc;
}; // size = 0x4C

// Decoration actor (0x1C bytes, allocated by fn_1_BC28).
struct M518Dec_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 mdl[3];
    /* 0x0A */ char padA[2];
    /* 0x0C */ Vec pos;
    /* 0x18 */ HUPROCESS *proc;
}; // size = 0x1C

// Scenery actor (0x44 bytes, allocated by fn_1_BFAC).
struct M518Eff_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 idx;
    /* 0x06 */ s16 type;
    /* 0x08 */ s16 mdl[1];
    /* 0x0A */ s16 mot;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ Vec target;
    /* 0x30 */ Vec scale;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ HUPROCESS *proc;
}; // size = 0x44

// Board map actor (0x3B8 bytes, allocated by fn_1_9860). Cells are indexed x + y * 12.
struct M518Map_s {
    /* 0x000 */ s16 state;
    /* 0x002 */ s16 prevState;
    /* 0x004 */ s16 mdl[20];
    /* 0x02C */ char pad2C[0x24];
    /* 0x050 */ u16 cellA[0x90];
    /* 0x170 */ u16 cellB[0x90]; // backup of cellA
    /* 0x290 */ u16 cellC[0x90];
    /* 0x3B0 */ s16 unk3B0;
    /* 0x3B2 */ s16 unk3B2;
    /* 0x3B4 */ HUPROCESS *proc;
}; // size = 0x3B8

#endif

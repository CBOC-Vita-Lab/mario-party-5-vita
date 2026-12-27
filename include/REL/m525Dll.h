#ifndef _M525DLL_H
#define _M525DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/hu3d.h"
#include "game/charman.h"
#include "game/memory.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/data.h"


// Per-object work (OMOBJ::data). idx 0 is the swinging ring object, 1..3 are the players.
typedef struct M525Work_s {
    /* 0x00 */ s32 idx;
    /* 0x04 */ s32 playerNo;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 padNo;
    /* 0x14 */ s32 dif;
    /* 0x18 */ s32 motNo;
    /* 0x1C */ s32 forceMot;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 onGround;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ f32 unk64[3];
    /* 0x70 */ f32 unk70[3];
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ f32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ f32 unk9C;
    /* 0xA0 */ f32 unkA0;
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ f32 unkBC;
    /* 0xC0 */ s16 lightId; // original is s16 (lha/sth); was s32 (overran into 0xC2)
} M525Work;

// lbl_1_bss_339C: the swinging ring state
typedef struct M525Ring_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 ang;
    /* 0x08 */ f32 vel;
    /* 0x0C */ f32 acc;
    /* 0x10 */ f32 y;
} M525Ring;

// lbl_1_bss_316C: thrown balls (0x1C each)
typedef struct M525Ball_s {
    /* 0x00 */ s32 time;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 vx;
    /* 0x10 */ f32 vy;
    /* 0x14 */ s32 hit;
    /* 0x18 */ s16 lightId;
} M525Ball;

// lbl_1_bss_A4: sound pan queues (0x14 each)
typedef struct M525PanQueue_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 pan[3];
    /* 0x10 */ s32 unk10;
} M525PanQueue;


// lbl_1_bss_16C: falling confetti particles (0x30 each)
typedef struct M525Particle_s {
    /* 0x00 */ s32 time;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 vx;
    /* 0x18 */ f32 vy;
    /* 0x1C */ f32 vz;
    /* 0x20 */ f32 axisX;
    /* 0x24 */ f32 axisY;
    /* 0x28 */ f32 axisZ;
    /* 0x2C */ f32 rate;
} M525Particle;

#endif

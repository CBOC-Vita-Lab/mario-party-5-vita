#ifndef _M519DLL_H
#define _M519DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/audio.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"

// Light description used by the setup tables (0x1C bytes)
typedef struct M519Light_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec aim;
    /* 0x18 */ u8 color[4];
} M519LIGHT;

// Camera description (0x38 bytes): perspective, viewport, scissor
typedef struct M519Cam_s {
    /* 0x00 */ f32 fov;
    /* 0x04 */ f32 near;
    /* 0x08 */ f32 far;
    /* 0x0C */ f32 aspect;
    /* 0x10 */ f32 vpX;
    /* 0x14 */ f32 vpY;
    /* 0x18 */ f32 vpW;
    /* 0x1C */ f32 vpH;
    /* 0x20 */ f32 vpNear;
    /* 0x24 */ f32 vpFar;
    /* 0x28 */ f32 scX;
    /* 0x2C */ f32 scY;
    /* 0x30 */ f32 scW;
    /* 0x34 */ f32 scH;
} M519CAM;

// Polar camera offset (radius, angle, rotation)
typedef struct M519Polar_s {
    f32 radius;
    f32 angle;
    f32 rot;
} M519POLAR;

typedef struct M519Vec2_s {
    f32 x;
    f32 y;
} M519VEC2;

// Spawn description of a UI object (0xC bytes)
typedef struct M519Spawn_s {
    /* 0x0 */ s16 type;
    /* 0x4 */ M519VEC2 pos;
} M519SPAWN;


// Placement of a decoration object (0x1C bytes)
typedef struct M519DecorDef_s {
    /* 0x00 */ s16 type;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
} M519DECORDEF;

// Circle on the ground plane (x, z, radius); used by the CPU AI and the panel tests
typedef struct M519Circle_s {
    f32 x;
    f32 z;
    f32 r;
} M519CIRCLE;

typedef struct M519Panel_s M519PANEL;
typedef struct M519Enemy_s M519ENEMY;
typedef struct M519Decor_s M519DECOR;
typedef struct M519Part_s M519PART;

// 3D stage (bss_178): background models and decoration objects, 0x48 bytes
typedef struct M519Stage_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 model[7];
    /* 0x12 */ s16 pad12;
    /* 0x14 */ M519DECOR *decor[12];
    /* 0x44 */ HUPROCESS *process;
} M519STAGE;

// Enemy / hazard object (bss_38), 0x50 bytes
struct M519Enemy_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 id;
    /* 0x0E */ s16 type;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 model[2];
    /* 0x18 */ s16 owner;
    /* 0x1A */ s16 pad1A;
    /* 0x1C */ f32 speed;
    /* 0x20 */ f32 curSpeed;
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec rot;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 scale;
    /* 0x48 */ s16 life;
    /* 0x4A */ s16 rampTime;
    /* 0x4C */ HUPROCESS *process;
};

// Decoration object (bss_178 decor[]), 0x38 bytes
struct M519Decor_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 type;
    /* 0x06 */ s16 model[3];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 pad12;
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec rot;
    /* 0x2C */ f32 radius;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ HUPROCESS *process;
};

// HUD panel of one player (bss_20), 0xCC bytes
struct M519Panel_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 type;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 playerNo;
    /* 0x0A */ s16 spr[0x12];
    /* 0x2E */ s16 pad2E;
    /* 0x30 */ M519VEC2 pos;
    /* 0x38 */ M519VEC2 offs[0x12];
    /* 0xC8 */ HUPROCESS *process;
};

// Particle emitter (two per player), 0x14 bytes
struct M519Part_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 pad2;
    /* 0x04 */ Vec pos;
    /* 0x10 */ ANIMDATA *anim;
};

// Player conf wrapper (bss_E8), 0x40 bytes
typedef struct M519Info_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 group;
    /* 0x06 */ s16 playerNo;
    /* 0x08 */ s16 partner;
    /* 0x0A */ s16 charNo;
    /* 0x0C */ s32 type;
    /* 0x10 */ s16 dif;
    /* 0x12 */ s16 padNo;
    /* 0x14 */ s16 model[2]; // [0] character, [1] hook
    /* 0x18 */ s16 motion[6];
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec rot;
    /* 0x3C */ HUPROCESS *process;
} M519INFO;

// Game character (bss_F8): the captain and the three runners, 0xFC bytes
typedef struct M519Player_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 prevState;
    /* 0x04 */ s16 type;
    /* 0x06 */ s16 playerNo;
    /* 0x08 */ s16 partner;
    /* 0x0A */ s16 model[9];
    /* 0x1C */ s16 motion[7];
    /* 0x2A */ s16 motNo;
    /* 0x2C */ s16 prevMotNo;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ char pad40[4];
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;
    /* 0x6C */ f32 unk6C;
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ char pad78[0xC];
    /* 0x84 */ Vec pos;
    /* 0x90 */ Vec rot;
    /* 0x9C */ Vec prevPos;
    /* 0xA8 */ Vec prevRot;
    /* 0xB4 */ M519PART *part[2];
    /* 0xBC */ HUPROCESS *process;
    /* 0xC0 */ s32 unkC0;
    /* 0xC4 */ s32 unkC4;
    /* 0xC8 */ s16 btnDown;
    /* 0xCA */ s16 btn;
    /* 0xCC */ s16 stickX;
    /* 0xCE */ s16 stickY;
    /* 0xD0 */ s16 trigL;
    /* 0xD2 */ s16 trigR;
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ Vec aiTarget;
    /* 0xE4 */ s16 aiTargetNo;
    /* 0xE6 */ s16 unkE6;
    /* 0xE8 */ s16 unkE8;
    /* 0xEA */ s16 unkEA;
    /* 0xEC */ s16 unkEC;
    /* 0xEE */ s16 unkEE;
    /* 0xF0 */ s32 unkF0;
    /* 0xF4 */ char padF4[4];
    /* 0xF8 */ f32 unkF8;
} M519PLAYER;

#endif

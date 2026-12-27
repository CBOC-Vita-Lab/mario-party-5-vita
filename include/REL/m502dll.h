#ifndef _M502DLL_H
#define _M502DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/process.h"
#include "game/mg/timer.h"

// camera.c
typedef struct M502Camera_s {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 mask1;
    /* 0x08 */ s32 mask2;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ Vec posGoal;
    /* 0x1C */ Vec targetGoal;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec target;
    /* 0x40 */ Vec up;
    /* 0x4C */ float follow;
    /* 0x50 */ float t;
    /* 0x54 */ Vec posStart;
    /* 0x60 */ Vec targetStart;
    /* 0x6C */ Vec posEnd;
    /* 0x78 */ Vec targetEnd;
} M502Camera; // size 0x84

void fn_1_1830(M502Camera *camera, s32 arg1, s32 arg2);
void fn_1_1990(M502Camera *camera, s32 cameraMask);
void fn_1_1A60(M502Camera *camera);
void fn_1_1A90(M502Camera *camera);
void fn_1_1B40(Vec *dst, float t, Vec *a, Vec *b);
void fn_1_1CB4(M502Camera *camera, Vec *pos, Vec *up, Vec *target);
void fn_1_1D60(M502Camera *camera, Vec *pos, Vec *up, Vec *target, float *follow);
void fn_1_1DB4(M502Camera *camera, Vec *pos, Vec *up, Vec *target);
void fn_1_1E00(M502Camera *camera, Vec *pos, Vec *up, Vec *target);
void fn_1_1E5C(M502Camera *camera, float t);
s32 fn_1_1E64(M502Camera *camera, float speed, Vec *up);


// forward declarations (structs are filled in below, in unit order)
typedef struct M502Input_s M502Input;
typedef struct M502Player_s M502Player;
typedef struct M502Slot_s M502Slot;
typedef struct M502Game_s M502Game;

typedef struct M502Ai_s {
    /* 0x00 */ M502Input *input;
    /* 0x04 */ u16 kind; // 0 = hammer-hitting AI, 1 = other AI
    /* 0x06 */ u16 step;
    /* 0x08 */ u16 timer;
    /* 0x0A */ u16 wait;
    /* 0x0C */ s32 enable; // GwPlayerConf type (nonzero = CPU)
    /* 0x10 */ u16 targetCol;
    /* 0x12 */ u16 targetSet;
} M502Ai; // size 0x14

struct M502Input_s {
    /* 0x00 */ M502Player *player;
    /* 0x04 */ M502Ai ai;
    /* 0x18 */ s32 padNo;
    /* 0x1C */ s32 btn;
    /* 0x20 */ s32 btnDown;
    /* 0x24 */ s8 stkX;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u16 btnRep;
    /* 0x28 */ s8 stkY;
    /* 0x29 */ s8 subStkX;
    /* 0x2A */ s8 subStkY;
    /* 0x2B */ u8 trigL;
    /* 0x2C */ u8 trigR;
    /* 0x2D */ u8 dStk;
    /* 0x2E */ u8 dStkRep;
    /* 0x2F */ u8 unk2F;
}; // size 0x30

// player.c
struct M502Player_s {
    /* 0x00 */ M502Slot *slot;
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 mode;
    /* 0x08 */ u16 state2;
    /* 0x0A */ u16 phase;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 idx;
    /* 0x14 */ s32 charNo;
    /* 0x18 */ s32 grp;
    /* 0x1C */ OMOBJ *obj;
    /* 0x20 */ s32 active;
    /* 0x24 */ M502Input input;
    /* 0x54 */ s32 landed;
    /* 0x58 */ float floorY;
    /* 0x5C */ float peakY;
    /* 0x60 */ s32 col;
    /* 0x64 */ s32 holdFlag;
    /* 0x68 */ float velY;
    /* 0x6C */ float fallVel;
    /* 0x70 */ s16 delay;
    /* 0x72 */ s16 pad72;
    /* 0x74 */ s32 flag74;
    /* 0x78 */ u16 hitRow;
    /* 0x7A */ u16 pad7A;
}; // size 0x7C

// stage.c
typedef struct M502Stage_s {
    /* 0x00 */ M502Slot *slot;
    /* 0x04 */ s16 pillar[5]; // scrolling water "pillar" models
    /* 0x0E */ s16 splash[3];
    /* 0x14 */ s16 core;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s32 state;
    /* 0x1C */ s32 splashIdx;
    /* 0x20 */ s32 state2;
    /* 0x24 */ float riseY;
    /* 0x28 */ float scaleX;
    /* 0x2C */ float scaleY;
    /* 0x30 */ float splashScaleY;
    /* 0x34 */ float scrollY;
    /* 0x38 */ float scrollSpeed;
    /* 0x3C */ s16 model[4];
    /* 0x44 */ s16 modelNo[8];
    /* 0x54 */ char *modelName[8];
} M502Stage; // size 0x74

// block.c
typedef struct M502Cell_s {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 state; // 0 = empty, 1 = breakable, 2 = solid block
    /* 0x06 */ u16 kind; // 0..2 = pattern colour, 3 = marked, 4 = solid
    /* 0x08 */ s32 visible;
    /* 0x0C */ s16 timerA; // >= 0x2710: idle
    /* 0x0E */ s16 timerB; // >= 0x2710: idle
    /* 0x10 */ Vec pos;
    /* 0x1C */ s16 model;
    /* 0x1E */ s16 hp;
    /* 0x20 */ u16 hitRow;
    /* 0x22 */ u16 pad22;
} M502Cell; // size 0x24

typedef struct M502Field_s M502Field;

// falling debris of a broken block
typedef struct M502Fx_s {
    /* 0x000 */ M502Field *field;
    /* 0x004 */ u16 state;
    /* 0x006 */ u16 timer;
    /* 0x008 */ s32 active;
    /* 0x00C */ Vec pos[8];
    /* 0x06C */ Vec vel[8];
    /* 0x0CC */ Vec acc[8];
    /* 0x12C */ s16 model[8];
} M502Fx; // size 0x13C

// water splash
typedef struct M502Splash_s {
    /* 0x00 */ M502Field *field;
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 timer;
    /* 0x08 */ float amb[3];
    /* 0x14 */ s16 model;
    /* 0x16 */ s16 pad16;
} M502Splash; // size 0x18

struct M502Field_s {
    /* 0x000 */ M502Slot *slot;
    /* 0x004 */ M502Cell cells[3][27];
    /* 0xB68 */ M502Fx fx[3];
    /* 0xF1C */ M502Splash splash[2];
    /* 0xF4C */ s16 hook;
    /* 0xF4E */ s16 padF4E;
}; // size 0xF50

// m502.c: model list and shared textures (size 0x35C)
typedef struct M502Res_s {
    /* 0x000 */ s16 model[0x8D];
    /* 0x11A */ s16 pad11A;
    /* 0x11C */ char *name[0x8D];
    /* 0x350 */ void *buf; // 320x240 RGB565 framebuffer copy
    /* 0x354 */ ANIMDATA *anim1;
    /* 0x358 */ ANIMDATA *anim2;
} M502Res;

typedef struct M502Light_s {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s16 id; // Hu3DGLightCreateV id
    /* 0x6 */ s16 pad6;
} M502Light; // size 8

// opening.c
typedef struct M502Opening_s {
    /* 0x00 */ M502Game *game;
    /* 0x04 */ u8 pad04[0x18];
    /* 0x1C */ s16 esp[3];
    /* 0x22 */ s16 pad22;
} M502Opening; // size 0x24

// bat.c
typedef struct M502BatGroup_s M502BatGroup;

typedef struct M502Bat_s {
    /* 0x00 */ M502BatGroup *group;
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 timer;
    /* 0x08 */ u16 timerB;
    /* 0x0A */ u16 wave;
    /* 0x0C */ s16 model;
    /* 0x0E */ s16 motion[3];
    /* 0x14 */ s32 visible;
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec offset;
    /* 0x30 */ Vec rot;
    /* 0x3C */ s32 dirLeft;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ float power;
} M502Bat; // size 0x48

struct M502BatGroup_s {
    /* 0x000 */ M502Slot *slot;
    /* 0x004 */ u16 state;
    /* 0x006 */ u16 pad06;
    /* 0x008 */ M502Bat bats[8];
}; // size 0x248

void fn_1_C468(M502BatGroup *group, M502Slot *slot);
void fn_1_C4F0(M502BatGroup *group);
void fn_1_C554(M502BatGroup *group);
void fn_1_CAC8(M502BatGroup *group);

// Per-player slot (0x1318 bytes each, 4 of them in M502Game)
struct M502Slot_s {
    /* 0x0000 */ M502Game *game;
    /* 0x0004 */ s32 idx;
    /* 0x0008 */ M502Field field; // block.c (3 layers of 27 cells)
    /* 0x0F58 */ M502Player player;
    /* 0x0FD4 */ M502Stage stage;
    /* 0x1048 */ M502Camera camera;
    /* 0x10CC */ M502BatGroup bat;
    /* 0x1314 */ MGTIMER *timer;
}; // size 0x1318

struct M502Game_s {
    /* 0x0000 */ HUPROCESS *process;
    /* 0x0004 */ OMOBJ *obj;
    /* 0x0008 */ s32 state;
    /* 0x000C */ s32 unkC;
    /* 0x0010 */ s32 timer;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ s32 mesId;
    /* 0x001C */ M502Res res;
    /* 0x0378 */ M502Light light;
    /* 0x0380 */ M502Opening opening;
    /* 0x03A4 */ M502Slot slots[4];
    /* 0x5004 */ s16 winner;
    /* 0x5006 */ s16 pad5006;
    /* 0x5008 */ s32 unk5008;
    /* 0x500C */ s32 timeLeft;
    /* 0x5010 */ MGTIMER *timerP;
    /* 0x5014 */ s32 multi; // _CheckFlag(0x30002)
    /* 0x5018 */ s32 jingleId;
    /* 0x501C */ s32 seId;
    /* 0x5020 */ s32 unk5020;
}; // size 0x5024

void fn_1_58E0(M502Ai *ai);
void fn_1_5EB8(M502Ai *ai);
void fn_1_6250(M502Ai *ai, s16 *layer, s16 *row, s16 *col);
void fn_1_6400(M502Input *input, s32 idx, M502Player *player);
void fn_1_6478(M502Input *input);
void fn_1_64B8(M502Input *input);

#endif

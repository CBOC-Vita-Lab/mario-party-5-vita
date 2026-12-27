#ifndef _M534DLL_H
#define _M534DLL_H

#include "game/object.h"
#include "game/hu3d.h"

// Game state work (OMOBJ.data of the main object, 0x60 bytes)
typedef struct M534Work_s {
    /* 0x00 */ u32 mode; // 0: intro, 1: camera intro, 2: game, 3: result, 4: exit request, 5: exit
    /* 0x04 */ s32 modeTimer;
    /* 0x08 */ s32 pauseFlag;
    /* 0x0C */ u32 camState;
    /* 0x10 */ u32 camTimer;
    /* 0x14 */ s32 gameState;
    /* 0x18 */ s32 gameTimer;
    /* 0x1C */ s32 resultState;
    /* 0x20 */ u32 resultTimer;
    /* 0x24 */ u32 side[4];
    /* 0x34 */ s32 team[4];
    /* 0x44 */ s32 winner[4];
    /* 0x54 */ u32 winSide;
    /* 0x58 */ u32 readyFlags;
    /* 0x5C */ u32 doneFlags;
} M534Work;

// Player work (OMOBJ.data of the player objects, 0x60 bytes)
typedef struct M534Player_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ u32 side; // team (0 or 1)
    /* 0x08 */ u32 slot; // position slot (0-3)
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 motNo;
    /* 0x14 */ u32 btnDown;
    /* 0x18 */ u32 btn;
    /* 0x1C */ s32 type; // non-zero: CPU
    /* 0x20 */ f32 comWait;
    /* 0x24 */ f32 comTimer;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 timer;
    /* 0x30 */ s32 counter30;
    /* 0x34 */ s32 flag34;
    /* 0x38 */ s32 tapTimer;
    /* 0x3C */ f32 motSpeed;
    /* 0x40 */ Vec pos;
    /* 0x4C */ f32 rotY;
    /* 0x50 */ f32 scaleY;
    /* 0x54 */ f32 scaleXZ;
    /* 0x58 */ s32 flag58;
    /* 0x5C */ s32 flag5C;
} M534Player;

// m534.c
void ObjectSetup(void);
void fn_1_36C(OMOBJ *obj);
void fn_1_444(OMOBJ *obj);
void fn_1_518(OMOBJ *obj);
s32 fn_1_1694(void);
u32 fn_1_16AC(void);
u32 fn_1_16C4(void);
u32 fn_1_16DC(void);
void fn_1_16F4(s32 side);
s32 fn_1_170C(s32 no);
void fn_1_173C(s32 no);
void fn_1_176C(s32 no);
s32 fn_1_179C(void);
s32 fn_1_17C8(void);
void fn_1_1800(s32 no, s32 side, s32 team);

// effect.c
void fn_1_6314(OMOBJMAN *objman);
void fn_1_6338(void);
void fn_1_6458(HuVecF *pos);
void fn_1_6938(HuVecF *pos, HuVecF *accel);

// score.c
void fn_1_6BDC(OMOBJMAN *objman);
void fn_1_6C74(void);
void fn_1_74B0(s32 no, s32 add);
s32 fn_1_74E8(s32 no);

// player.c
void fn_1_2290(OMOBJMAN *objman);
void fn_1_2438(void);
s32 fn_1_318C(OMOBJ *obj, u32 motNo);

// camera.c
s32 fn_1_189C(Vec *pos);
void fn_1_1930(s32 seId, Vec *pos);
OMOBJFUNC fn_1_19E8(OMOBJMAN *objman);
OMOBJFUNC fn_1_1DF4(OMOBJMAN *objman, OMOBJ *obj);

#endif

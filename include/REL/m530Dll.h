#ifndef _M530DLL_H
#define _M530DLL_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// Camera (size 0x48)
typedef struct M530Camera_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 mode; // 1 = angle/distance mode
    /* 0x08 */ f32 fov;
    /* 0x0C */ f32 near;
    /* 0x10 */ f32 far;
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec up;
    /* 0x2C */ Vec target;
    /* 0x38 */ f32 rotX;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 rotZ;
    /* 0x44 */ f32 dist;
} M530Camera;

// Camera move work (size 0xA0)
typedef struct M530CamMove_s {
    /* 0x00 */ M530Camera *camera;
    /* 0x04 */ M530Camera start;
    /* 0x4C */ M530Camera end;
    /* 0x94 */ f32 maxTime;
    /* 0x98 */ f32 time;
    /* 0x9C */ s32 flag;
} M530CamMove;

// Flow work (size 0x68)
typedef struct M530Flow_s {
    /* 0x00 */ s32 step;
    /* 0x04 */ void (**funcTbl)(OMOBJ *);
    /* 0x08 */ s32 stepMax;
    /* 0x0C */ s16 mesId;
    /* 0x10 */ MGTIMER *timer;
    /* 0x14 */ s32 timerType;
    /* 0x18 */ s32 timerMax;
    /* 0x1C */ s32 timerEnd;
    /* 0x20 */ s32 timerRecord;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 work[16];
} M530Flow;

typedef struct M530Light_s {
    Vec pos;
    Vec dir;
    GXColor color;
} M530Light;

// Player work (OMOBJ.data of the four player objects, size 0x9C)
typedef struct M530Player_s {
    /* 0x00 */ s16 no;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 team;
    /* 0x08 */ s16 dif;
    /* 0x0C */ s32 type; // 0 = human, nonzero = CPU
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 side;
    /* 0x30 */ s32 win;
    /* 0x34 */ char *hookName;
    /* 0x38 */ s32 timer;
    /* 0x3C */ s32 aiMode;
    /* 0x40 */ s32 aiTimer;
    /* 0x44 */ s32 target; // fruit index, -1 = none
    /* 0x48 */ Vec targetPos;
    /* 0x54 */ s16 espId;
    /* 0x58 */ Vec cursor; // side 0: aim cursor (screen)
    /* 0x64 */ Vec cursorPos; // side 0: cursor on the ground plane
    /* 0x70 */ struct M530Shot_s *shot; // side 0: thrown object
    /* 0x74 */ s32 moveState;
    /* 0x78 */ Vec move;
    /* 0x84 */ f32 angle;
    /* 0x88 */ s32 slide;
    /* 0x8C */ Vec slideTarget;
    /* 0x98 */ f32 slideSpeed;
} M530Player;

// Shot work (OMOBJ.data of the thrown objects, size 0x38)
typedef struct M530Shot_s {
    /* 0x00 */ s16 no;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
    /* 0x1C */ u8 unk1C[0xC];
    /* 0x28 */ s32 hit; // fruit index, -1 = none
    /* 0x2C */ s32 timer;
    /* 0x30 */ s32 held;
    /* 0x34 */ s16 mdlId;
} M530Shot;

// Team work (bss_4C, size 0x10)
typedef struct M530Team_s {
    /* 0x00 */ s32 member0;
    /* 0x04 */ s32 member1;
    /* 0x08 */ s32 score;
    /* 0x0C */ s32 unkC;
} M530Team;

// Fruit work (lbl_1_bss_DC, 21 entries, size 0x50)
typedef struct M530Fruit_s {
    /* 0x00 */ s16 no;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec pos2d;
    /* 0x1C */ s16 mdlId;
    /* 0x1E */ s16 effId;
    /* 0x20 */ s16 shadowId;
    /* 0x24 */ Vec basePos;
    /* 0x30 */ Vec rot;
    /* 0x3C */ s32 state;
    /* 0x40 */ s32 sub;
    /* 0x44 */ s32 type;
    /* 0x48 */ s32 timer;
    /* 0x4C */ s32 timer2;
} M530Fruit;

extern OMOBJMAN *lbl_1_bss_B8;
extern OMOBJ **lbl_1_bss_40;
extern M530Team lbl_1_bss_4C[2];
extern s16 lbl_1_bss_44[4];
extern M530Camera lbl_1_data_6C;
extern M530Fruit lbl_1_bss_DC[21];

extern Vec lbl_1_bss_D0;
extern Vec lbl_1_data_300;
extern char *lbl_1_data_258[21];
extern Vec lbl_1_data_348[2];
extern Vec lbl_1_data_2E8[2];
extern Vec lbl_1_data_378[2];
extern Vec lbl_1_data_360[2];
extern s32 lbl_1_data_390[3];
extern unsigned int lbl_1_data_C0[15];

// m530.c
void fn_1_1A50(Vec *pos, s16 *vol, s16 *pan);
void fn_1_1B78(Vec *pos, s16 seId);
void fn_1_10E8(OMOBJ *obj, s32 motNo);
void fn_1_1648(s32 team);
f32 fn_1_342C(s16 pad);
f32 fn_1_3FF4(f32 from, f32 to, f32 step);
s32 fn_1_4164(Vec *a, Vec *b, Vec *c, f32 radius);
f32 fn_1_4414(Vec *normal, Vec *origin, Vec *point);
s32 fn_1_4458(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out);
// effect.c
void fn_1_8848(void);
void fn_1_8958(OMOBJ *obj);
s32 fn_1_8E2C(M530Player *player, Vec *pos);
// kinomi.c
s32 fn_1_6518(Vec *pos, f32 radius);
s32 fn_1_66D8(s32 idx);
s32 fn_1_6B80(Vec *pos, s16 dif);
void fn_1_6740(void);
void fn_1_45A0(void);
void fn_1_439C(Vec *a, Vec *b, Vec *c, Vec *out);
void fn_1_6868(void);
void fn_1_69B4(void);
s32 fn_1_645C(Vec *pos, f32 radius);
s32 fn_1_65D4(Vec *pos, f32 radius);
void fn_1_694C(s32 idx);
void fn_1_6980(s32 idx);
s32 fn_1_6C50(s32 dif, s32 exclude);

#define M530_DEG2RAD(x) ((3.141592653589793 * (x)) / 180.0)
#define M530_RAD2DEG(x) (180.0 * ((x) / 3.141592653589793))

#endif

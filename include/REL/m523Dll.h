#ifndef _M523DLL_H
#define _M523DLL_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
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
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// Camera (size 0x48)
typedef struct M523Camera_s {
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
} M523Camera;

// Camera move work (size 0xA0)
typedef struct M523CamMove_s {
    /* 0x00 */ M523Camera *camera;
    /* 0x04 */ M523Camera start;
    /* 0x4C */ M523Camera end;
    /* 0x94 */ f32 maxTime;
    /* 0x98 */ f32 time;
    /* 0x9C */ s32 flag;
} M523CamMove;

// Flow work (size 0x68)
typedef struct M523Flow_s {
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
} M523Flow;

typedef struct M523Light_s {
    Vec pos;
    Vec dir;
    GXColor color;
} M523Light;

// Dust/shadow effect list node (size 0x24)
typedef struct M523Fx_s {
    /* 0x00 */ struct M523Fx_s *next;
    /* 0x04 */ struct M523Fx_s *prev;
    /* 0x08 */ s16 mdlId;
    /* 0x0C */ Vec pos;
    /* 0x18 */ s16 index;
    /* 0x1A */ s16 timer;
    /* 0x1C */ s16 state;
    /* 0x20 */ s32 doneF;
} M523Fx;

// Player work (size 0xB0)
typedef struct M523Player_s {
    /* 0x00 */ s16 no;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 grp;
    /* 0x08 */ s16 dif;
    /* 0x0C */ s32 type;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ s32 state;
    /* 0x2C */ OMOBJ *obj;
    /* 0x30 */ s16 slot;
    /* 0x32 */ s16 motNo;
    /* 0x34 */ f32 radius;
    /* 0x38 */ s8 stkX;
    /* 0x39 */ s8 stkY;
    /* 0x3C */ Vec vel;
    /* 0x48 */ Vec target;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s16 unk58;
    /* 0x5C */ Vec prevPos;
    /* 0x68 */ Vec homePos;
    /* 0x74 */ Vec prevVel;
    /* 0x80 */ s16 unk80;
    /* 0x82 */ s16 unk82;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 seId;
    /* 0x8C */ M523Fx *unk8C;
    /* 0x90 */ s16 hookMdl;
    /* 0x92 */ s16 hookMot;
    /* 0x94 */ s16 hookMot94;
    /* 0x96 */ s16 hookMot96;
    /* 0x98 */ s16 hookMot98;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ s16 unkA2;
    /* 0xA4 */ Vec unkA4;
} M523Player;

extern M523Player *lbl_1_bss_13C;
extern M523Player *lbl_1_bss_140[4];

#define M523_DEG2RAD(x) ((3.141592653589793 * (x)) / 180.0)
#define M523_RAD2DEG(x) (180.0 * ((x) / 3.141592653589793))

#endif

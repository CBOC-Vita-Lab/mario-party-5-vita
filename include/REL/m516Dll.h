#ifndef _M516DLL_H
#define _M516DLL_H

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/audio.h"
#include "game/hu3d.h"

#include "game/mg/timer.h"

// Main game work (OMOBJ.data of the manager object lbl_1_bss_18), size 0x64
typedef struct M516Work_s {
    /* 0x00 */ u32 state; // 0 wipe-in/intro, 1 camera intro, 2 start, 3 play, 4 exit, 5 end
    /* 0x04 */ s32 timer04;
    /* 0x08 */ s32 lockAdvance;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 introState; // camera intro state (cam 1F90)
    /* 0x14 */ u32 timer14;
    /* 0x18 */ s32 subState;
    /* 0x1C */ s32 timer1C;
    /* 0x20 */ s32 outroState; // camera outro state (cam 21C4)
    /* 0x24 */ u32 timer24;
    /* 0x28 */ s32 unk28[4];
    /* 0x38 */ s32 charNo[4];
    /* 0x48 */ s32 coinPlayer[4];
    /* 0x58 */ s32 unk58;
    /* 0x5C */ u32 unk5C;
    /* 0x60 */ u32 unk60;
} M516Work; // size 0x64

// Collision body (registered with actor.c: slots 0-3 players, 4-70 static boxes)
typedef struct M516Collider_s {
    /* 0x00 */ u32 flags; // bit 0: active
    /* 0x04 */ u32 type;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 disabled;
    /* 0x10 */ void *owner;
    /* 0x14 */ void (*update)(void *owner);
    /* 0x18 */ HuVecF *pos;
    /* 0x1C */ HuVecF *vel;
    union {
        struct { // dynamic body
            /* 0x20 */ float height;
            /* 0x24 */ float halfWidth;
            /* 0x28 */ s32 hitTop; // set when this body lands on another
            /* 0x2C */ s32 hitBottom; // set when another body lands on this
        } body;
        struct { // static box, offsets from pos
            /* 0x20 */ float left;
            /* 0x24 */ float top;
            /* 0x28 */ float right;
            /* 0x2C */ float bottom;
        } box;
    } u;
    /* 0x30 */ s32 hitId; // PTR: 83FC stores the other body's owner pointer here (32-bit on GC); static boxes store an id
} M516Collider; // size 0x34

// Static box body as allocated by stage.c: collider + stomp bookkeeping
typedef struct M516Box_s {
    /* 0x00 */ M516Collider c;
    /* 0x34 */ s32 hitPlayer;
    /* 0x38 */ s32 hitFlag;
    /* 0x3C */ OMOBJ *hitObj;
} M516Box; // size 0x40

// Shadow disc request (effect.c hook 2): owned by the caller, 0xC bytes
typedef struct M516ShadowRef_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ float size;
    /* 0x08 */ HuVecF *pos;
} M516ShadowRef;

// Player work (OMOBJ.data), size 0xDC
typedef struct M516Player_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 grp;
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 motion; // -1 none
    /* 0x14 */ u32 btnDown;
    /* 0x18 */ u32 btn;
    /* 0x1C */ float stickAngle;
    /* 0x20 */ float stickMag;
    /* 0x24 */ s32 type; // 0 human, else CPU
    /* 0x28 */ u32 dif; // CPU level 0-3
    /* 0x2C */ float aiAngle;
    /* 0x30 */ float aiMag;
    /* 0x34 */ s32 aiJumpCnt;
    /* 0x38 */ s32 aiWait;
    /* 0x3C */ s32 aiAirF;
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 stateTimer;
    /* 0x48 */ s32 frame;
    /* 0x4C */ HuVecF pos;
    /* 0x58 */ HuVecF vel;
    /* 0x64 */ HuVecF shadowPos;
    /* 0x70 */ float rotY;
    /* 0x74 */ float height; // 0.8 * model height
    /* 0x78 */ float floorVelX; // velocity of the body stood on
    /* 0x7C */ s32 lockMove;
    /* 0x80 */ s32 landing;
    /* 0x84 */ s32 airborne;
    /* 0x88 */ s32 squashState;
    /* 0x8C */ s32 squashTimer;
    /* 0x90 */ s32 blinkTimer;
    /* 0x94 */ float moveScale;
    /* 0x98 */ float yScale;
    /* 0x9C */ M516Collider body; // 0x34 bytes: height at 0xBC, halfWidth at 0xC0, hitTop 0xC4, hitBottom 0xC8, hitId 0xCC
    /* 0xD0 */ M516ShadowRef shadow;
} M516Player; // size 0xDC

extern void ObjectSetup(void);

// m516.c
void fn_1_330(OMOBJ *obj);
void fn_1_410(OMOBJ *obj);
void fn_1_524(OMOBJ *obj);
void fn_1_654(OMOBJ *obj);
void fn_1_970(OMOBJ *obj);
void fn_1_CA8(OMOBJ *obj);
void fn_1_EF8(OMOBJ *obj);
void fn_1_11EC(OMOBJ *obj);
void fn_1_14B0(OMOBJ *obj);
s32 fn_1_1820(void);
s32 fn_1_1838(void);
u32 fn_1_1850(void);
s32 fn_1_1868(void);
s32 fn_1_1880(void);
void fn_1_1898(s32 arg0);
s32 fn_1_18B0(s32 arg0);
void fn_1_18E0(s32 arg0);
void fn_1_1910(s32 arg0);
s32 fn_1_1940(void);
u32 fn_1_1978(void);
void fn_1_19E0(s32 arg0, s32 arg1, s32 arg2);
void fn_1_1A20(s32 arg0);
s32 fn_1_1A9C(float arg0);
s32 fn_1_1AF8(); // (HuVecF *pos): ORIGINAL: the player.c callers pass an unused second argument (1)
s32 fn_1_1B8C(s32 arg0, HuVecF *arg1);
void fn_1_1C60(s32 arg0, HuVecF *arg1);
float fn_1_1D34(float arg0, float arg1, float arg2);
float fn_1_1E50(float arg0, float arg1);

// actor.c
void fn_1_80C0(HUPROCESS *proc);
void fn_1_8148(void);
s32 fn_1_89EC(HuVecF *pos, float halfWidth);
void fn_1_8BF0(HuVecF *pos, HuVecF *outPos);
s32 fn_1_8D88(M516Collider *collider);
s32 fn_1_8E00(M516Collider *collider);
M516Collider *fn_1_8E78(s32 idx);
void fn_1_8EE8(s32 idx);

// player.c
void fn_1_254C(HUPROCESS *proc);
void fn_1_2600(void);
s32 fn_1_471C(OMOBJ *obj, u32 motion);
s32 fn_1_485C(OMOBJ *obj);
s32 fn_1_4878(OMOBJ *obj, HuVecF *pos, float *rotY);

// stage.c
void fn_1_48CC(HUPROCESS *proc);
void fn_1_495C(void);
s32 fn_1_6D78(void);
s32 fn_1_6DEC(s32 playerNo, HuVecF *pos, float *rotY);
float fn_1_6E94(float x);

// effect.c
void fn_1_6F24(HUPROCESS *proc);
void fn_1_6F80(void);
void fn_1_78B8(HuVecF *pos, float size);
void fn_1_796C(M516ShadowRef *ref);

// score.c
void fn_1_79F8(HUPROCESS *proc);
void fn_1_7A80(void);
void fn_1_800C(void *obj, s32 coins);
s32 fn_1_8088(s32 arg0);

// camera.c
OMOBJFUNC fn_1_1F04(HUPROCESS *proc);
OMOBJFUNC fn_1_2108(HUPROCESS *proc, OMOBJ *obj);

#endif

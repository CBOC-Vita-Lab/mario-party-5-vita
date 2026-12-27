#ifndef _M503DLL_H
#define _M503DLL_H

#include "dolphin.h"
#include "game/object.h"

// Main game flow work (allocated in fn_1_348, 0x80 bytes)
typedef struct M503MainWork_s {
    u32 mode; //0x00 0 intro, 1 opening camera, 2 game, 3 result, 4 exit request, 5 leave
    s32 modeTime; //0x04
    s32 hold; //0x08
    s32 wipeF; //0x0C
    s32 openingState; //0x10
    u32 openingTime; //0x14
    s32 playState; //0x18
    s32 playTime; //0x1C
    s32 resultState; //0x20
    u32 resultTime; //0x24
    s32 unk28[4]; //0x28
    s32 charNo[4]; //0x38
    s32 winChar[4]; //0x48
    s32 winCount; //0x58
    s32 loseCount; //0x5C
    u32 rank[4]; //0x60
    u32 resultType; //0x70 0 draw, 1 win, 2 unset
    u32 unk74; //0x74
    u32 unk78; //0x78
    u32 unk7C; //0x7C
} M503_MAIN_WORK;

// Collision actor (actor.c). Registered with fn_1_DF30 (moving) or fn_1_DFA8 (fixed)
typedef struct M503Actor_s {
    u32 flags; //0x00 bit 0: active
    s32 unk4; //0x04
    s32 unk8; //0x08
    s32 disabled; //0x0C
    void *cbArg; //0x10
    void (*callback)(void *arg); //0x14
    HuVecF *pos; //0x18
    float radius; //0x1C
    s32 inside; //0x20 keep other actors inside the radius instead of outside
} M503_ACTOR;

typedef struct M503ActorWork_s {
    M503_ACTOR *moving[0x28]; //0x00
    M503_ACTOR *fixed[8]; //0xA0
} M503_ACTOR_WORK;

// m503.c
void ObjectSetup(void);
void fn_1_430(OMOBJ *obj);
void fn_1_5B0(OMOBJ *obj);
s32 fn_1_1AB0(void);
s32 fn_1_1AC8(void);
u32 fn_1_1AE0(void);
u32 fn_1_1AF8(void);
u32 fn_1_1B10(void);
void fn_1_1B28(s32 arg0);
s32 fn_1_1B40(s32 arg0);
void fn_1_1B70(s32 arg0);
void fn_1_1BA0(s32 arg0, s32 arg1);
s32 fn_1_1BFC(s32 arg0);
void fn_1_1C80(s32 arg0);
s32 fn_1_1CB0(void);
u32 fn_1_1CE8(void);
u32 fn_1_1D00(void);
u32 *fn_1_1D18(void);
s32 fn_1_1D30(void);
void fn_1_1D98(s32 arg0, s32 arg1, s32 arg2);
void fn_1_1DD8(s32 idx);
s32 fn_1_1E54(float x);
s32 fn_1_1EB0(HuVecF *pos);
s32 fn_1_1F44(HuVecF *pos);
s32 fn_1_1FD8(s32 sfx, HuVecF *pos);
void fn_1_210C(s32 sfx, HuVecF *pos);
void fn_1_2260(s32 sfx, float x);
void fn_1_2AD4(void *arg0);
s32 fn_1_2B4C(void);
float fn_1_2B7C(float arg0, float arg1, float arg2);
float fn_1_2C98(float arg0, float arg1);

// opening.c
void (*fn_1_2D4C(HUPROCESS *process))(OMOBJ *);
void (*fn_1_2E80(HUPROCESS *process, OMOBJ *obj))(OMOBJ *);

// actor.c
void fn_1_D7B0(HUPROCESS *process);
void fn_1_D838(void);
s32 fn_1_DF30(M503_ACTOR *actor);
s32 fn_1_DFA8(M503_ACTOR *actor);
void fn_1_E020(s32 id);

// player.c
typedef struct M503PlayerWork_s {
    u32 idx; //0x00
    s32 grp; //0x04
    s32 slot; //0x08
    s32 charNo; //0x0C
    s32 motion; //0x10
    float ovTime; //0x14
    u32 btnDown; //0x18
    u32 btn; //0x1C
    float aimAngle; //0x20
    float speed; //0x24
    s32 type; //0x28
    s32 dif; //0x2C
    s32 aiTimer; //0x30
    s32 prevHold; //0x34
    OMOBJ *targetSaru; //0x38
    s32 aiTime; //0x3C
    HuVecF aiTarget; //0x40
    s32 state; //0x4C
    s32 stateTime; //0x50
    s32 frame; //0x54
    s32 unk58; //0x58
    HuVecF pos; //0x5C
    HuVecF vel; //0x68
    float rotY; //0x74
    s32 lockF; //0x78
    s32 busyF; //0x7C
    s32 voiceF; //0x80
    s32 holding; //0x84
    OMOBJ *heldSaru; //0x88
    M503_ACTOR actor; //0x8C (the allocation is 0xAC bytes, the `inside` member is not used for players)
} M503_PLAYER_WORK;

void fn_1_3440(HUPROCESS *process);
void fn_1_34F4(void);
s32 fn_1_53B8(OMOBJ *obj);
OMOBJ *fn_1_53D4(HuVecF *pos, float angle, float fov, float range);
s32 fn_1_5708(OMOBJ *obj, HuVecF *pos, float *rotY);

typedef struct M503Puff_s {
    s32 active; //0x00
    float size; //0x04
    HuVecF *pos; //0x08
    HuVecF *offset; //0x0C
} M503_PUFF;

// saru.c
// Work of a saru object (0xD8 bytes)
typedef struct M503SaruWork_s {
    u32 kind; //0x00 0-3 player owned saru, 4-7 wild saru, 8 big saru
    s32 variant; //0x04
    u32 index; //0x08
    s32 motion; //0x0C
    s32 state; //0x10
    s32 timer; //0x14
    s32 step; //0x18
    s32 stepTime; //0x1C
    s32 flag; //0x20
    s32 step2; //0x24
    s32 step2Time; //0x28
    s32 unk2C; //0x2C
    s32 frame; //0x30
    s32 sfx; //0x34
    HuVecF pos; //0x38
    HuVecF vel; //0x44
    float rotY; //0x50
    s32 unk54; //0x54
    s32 bellF; //0x58
    u32 slot; //0x5C
    float bellTime; //0x60
    u32 group; //0x64
    s32 capturedF; //0x68
    s32 capturedIdx; //0x6C
    s32 jumpF; //0x70
    HuVecF capturePos; //0x74
    s32 heldF; //0x80
    OMOBJ *holder; //0x84
    s32 airF; //0x88
    HuVecF launchVel; //0x8C
    HuVecF dest; //0x98
    float destAngle; //0xA4
    u32 actor[8]; //0xA8 M503_ACTOR (without the `inside` member)
    M503_PUFF puff; //0xC8
} M503_SARU_WORK;

void fn_1_5810(HUPROCESS *process);
void fn_1_5D4C(void);
s32 fn_1_9D08(void);
OMOBJ *fn_1_9D18(HuVecF *pos, float angle, float fov, float range);
s32 fn_1_A080(OMOBJ *saru, HuVecF *pos, HuVecF *dest);
void fn_1_A338(s32 n, HuVecF *out);
s16 fn_1_A368(OMOBJ *saru, OMOBJ *holder);
void fn_1_A438(OMOBJ *saru, HuVecF *pos, s32 mode);

// stage.c
void fn_1_A6FC(HUPROCESS *process);
void fn_1_A78C(void);
float fn_1_BFE8(float x, float z);
float fn_1_C18C(float x, float z);
void fn_1_C424(float x, float z, float strength);

// particle.c
void fn_1_C574(HUPROCESS *process);
void fn_1_C598(void);
void fn_1_CE1C(HuVecF *pos);
void fn_1_CEB0(HuVecF *pos);
void fn_1_D134(M503_PUFF *puff);

// score.c
void fn_1_D1B4(HUPROCESS *process);
void fn_1_D23C(void);
void fn_1_D6D4(s32 player, s32 add);
s32 fn_1_D778(s32 player);

#endif

#ifndef _M580DLL_H
#define _M580DLL_H

#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/animdata.h"
#include "game/mg/score.h"

// Collider slots (fn_1_11DC4 / fn_1_11E3C): 20 dynamic + 20 static.
#define M580_COLLIDER_MAX 20

// Stage work (OMOBJ.data of the stage object), see stage.c
#define M580_STAGE_WALL_MAX 5

typedef struct M580Collider_s M580Collider;

// One wall segment in world space (0x28 bytes): plane nrm . p + d = 0 (nrm.y is 0)
typedef struct M580Seg_s {
    /* 0x00 */ Vec p0;
    /* 0x0C */ Vec p1;
    /* 0x18 */ Vec nrm;
    /* 0x24 */ float d;
} M580Seg;

// One wall segment in model space (0x1C bytes)
typedef struct M580RawSeg_s {
    /* 0x00 */ Vec p0;
    /* 0x0C */ Vec p1;
    /* 0x18 */ MtxPtr mtx; // transform of the owning object
} M580RawSeg;

struct M580Collider_s {
    /* 0x00 */ u32 flags; // bit0: enabled, bit1: skip wall checks
    /* 0x04 */ u32 mask;
    /* 0x08 */ u32 shape;
    /* 0x0C */ s32 id;
    /* 0x10 */ s32 kind; // 0 = dynamic (circle), 10 = wall
    /* 0x14 */ OMOBJ *user;
    /* 0x18 */ void (*callback)(OMOBJ *user);
    /* 0x1C */ s32 (*hitCallback)(M580Collider *self, M580Collider *other);
    union {
        struct { // kind 0
            /* 0x20 */ Vec *pos;
            /* 0x24 */ Vec *vel;
            /* 0x28 */ Vec prevPos;
            /* 0x34 */ float radius;
            /* 0x38 */ float mass;
        } dyn;
        struct { // kind 10
            /* 0x20 */ s32 segCount;
            /* 0x24 */ M580Seg *segs;
            /* 0x28 */ M580Seg *segsPrev;
            /* 0x2C */ M580RawSeg *raw;
            /* 0x30 */ s32 objCount;
            /* 0x34 */ HSFTRANSFORM **xforms;
            /* 0x38 */ Mtx *mats;
            /* 0x3C */ M580Seg *lastSeg;
        } wall;
    } u;
}; // size 0x40

typedef struct M580ColMan_s {
    /* 0x00 */ M580Collider *dyn[M580_COLLIDER_MAX];
    /* 0x50 */ M580Collider *stat[M580_COLLIDER_MAX];
} M580ColMan; // size 0xA0

typedef struct M580StageWork_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 anim;
    /* 0x0C */ M580Collider wall[M580_STAGE_WALL_MAX];
} M580StageWork; // size 0x14C

// Blob shadow / direction marker entry drawn by effect.c (registered with fn_1_ED34)
typedef struct M580ShadowEntry_s {
    /* 0x00 */ s32 enabled;
    /* 0x04 */ s32 type; // index into the sprite table in effect.c
    /* 0x08 */ s32 unk08;
    /* 0x0C */ Vec *pos;
    /* 0x10 */ Vec *offset;
    /* 0x14 */ float *rotY;
    /* 0x18 */ ANIMDATA *anim;
    /* 0x1C */ s32 frame; // -1 = none
} M580ShadowEntry;

typedef struct M580PuckWork_s {
    /* 0x00 */ s32 hitPrev;
    /* 0x04 */ s32 hit;
    /* 0x08 */ s32 inactive;
    /* 0x0C */ s32 hidden;
    /* 0x10 */ s32 scoredSide;
    /* 0x14 */ s32 state;
    /* 0x18 */ s32 frame;
    /* 0x1C */ s32 timer;
    /* 0x20 */ HU3DMODELID mdlId;
    /* 0x22 */ HU3DMODELID shadowMdlId;
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec vel;
    /* 0x3C */ OMOBJ *lastHitter;
    /* 0x40 */ s32 lastHitTimer;
    /* 0x44 */ s32 hitCountActive;
    /* 0x48 */ s32 hitCountTimer;
    /* 0x4C */ s32 hitCount[4];
    /* 0x5C */ M580Collider collider;
    /* 0x9C */ M580Collider goal[2];
} M580PuckWork; // size 0x11C

// Score HUD (score.c)
// One 2-digit sprite pair that flies in and out when the score changes (0x2C bytes)
typedef struct M580ScoreSpr_s {
    /* 0x00 */ s16 id[2]; // tens / ones sprites, -1 = none
    /* 0x04 */ float ofs[2]; // horizontal offset of each digit
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float vx;
    /* 0x18 */ float vy;
    /* 0x1C */ float scaleX;
    /* 0x20 */ float scaleY;
    /* 0x24 */ float tpLvl;
    /* 0x28 */ float rot;
} M580ScoreSpr; // size 0x2C

typedef struct M580ScoreAnim_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ u32 time;
    /* 0x08 */ u32 time2;
    /* 0x0C */ s32 prevScore[2];
    /* 0x14 */ s32 newScore[2];
    /* 0x1C */ u32 side;
    /* 0x20 */ M580ScoreSpr spr[4];
    /* 0xD0 */ s32 sprIds[3][20][4];
    /* 0x490 */ s32 sprIdsExtra[2];
    /* 0x498 */ s32 pad[2];
} M580ScoreAnim; // size 0x4A0

typedef struct M580ScorePlayer_s {
    /* 0x00 */ s32 value;
    /* 0x04 */ s16 win;
    /* 0x08 */ MGSCORE *score;
} M580ScorePlayer; // size 0xC

typedef struct M580ScoreWork_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ float alpha;
    /* 0x08 */ s32 timerState;
    /* 0x0C */ float timerAlpha;
    /* 0x10 */ s32 time;
    /* 0x14 */ s16 timerWin;
    /* 0x16 */ HUSPRGRPID timerGrp;
    /* 0x18 */ MGSCORE *timerMin;
    /* 0x1C */ MGSCORE *timerSec;
    /* 0x20 */ MGSCORE *timerFrac;
    /* 0x24 */ M580ScorePlayer player[2];
    /* 0x3C */ M580ScoreAnim anim;
} M580ScoreWork; // size 0x4DC


// Player (kicker) work (OMOBJ.data of a player object, 0x148 bytes), see player.c
typedef struct M580PlayerWork_s {
    /* 0x00 */ u32 no; // player number
    /* 0x04 */ u32 team;
    /* 0x08 */ s32 slot; // position of the player on the field (0..3)
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 motion; // current motion (-1 = none)
    /* 0x14 */ s32 motionTime;
    /* 0x18 */ u32 btnDown;
    /* 0x1C */ u32 btn;
    /* 0x20 */ float stickAng;
    /* 0x24 */ float stickLen;
    /* 0x28 */ s32 cpu;
    /* 0x2C */ s32 dif;
    /* 0x30 */ s32 unk30; // CPU brain state
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38; // CPU countdown
    /* 0x3C */ s32 unk3C; // CPU target
    /* 0x40 */ Vec cpuTarget;
    /* 0x4C */ void (*cpuFunc)(OMOBJ *obj);
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ float unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 state;
    /* 0x6C */ s32 timer;
    /* 0x70 */ s32 frame;
    /* 0x74 */ Vec pos;
    /* 0x80 */ Vec vel;
    /* 0x8C */ float rotY;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ s32 busy; // an action motion is playing
    /* 0x98 */ s32 unk98;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ s32 footSide;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ s32 unkC0;
    /* 0xC4 */ s32 unkC4;
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ s32 voiceVol;
    /* 0xD8 */ s32 sfx; // handle of the playing effect (-1 = none)
    /* 0xDC */ OMOBJ *partner; // other player of the team (lazily looked up)
    /* 0xE0 */ s32 shadowOn;
    /* 0xE4 */ float shadowAlpha;
    /* 0xE8 */ M580ShadowEntry shadow;
    /* 0x108 */ M580Collider collider;
} M580PlayerWork; // size 0x148

s32 fn_1_11E3C(M580Collider *collider);
void fn_1_1229C(M580Collider *collider, HSFOBJECT *obj);
void fn_1_122D0(M580Collider *collider);
void fn_1_11F88(M580Collider *wall, HSFOBJECT *objects, s32 objCount);
void fn_1_11EB4(s32 id);
M580Collider *fn_1_11F18(s32 id);
s32 fn_1_D544(void);
s32 fn_1_D7B8(void);
s32 fn_1_11DC4(M580Collider *collider);
s32 fn_1_126C8(M580Collider *collider, Vec *pos);
void fn_1_10F58(s32 side, s32 add);
s32 fn_1_D054(Vec *pos, float rotY, float range, float dist);
OMOBJ *fn_1_D30C(Vec *pos, Vec *vel);
OMOBJ *fn_1_D390(Vec *pos, float blend, Vec *vel, OMOBJ *hitter);
s32 fn_1_D714(OMOBJ *hitter);
s16 fn_1_D56C(void);
void fn_1_D60C(Vec *pos);
void fn_1_D654(void);
void fn_1_D68C(void);
void fn_1_1908(Vec *pos);
void fn_1_212C(s32 arg0, Vec *pos);
s32 fn_1_7E2C(OMOBJ *player);
void fn_1_EC74(Vec *pos, Vec *vel);
void fn_1_EBCC(Vec *pos);
void fn_1_ED34(M580ShadowEntry *entry);
float fn_1_1970(void);
void fn_1_EDF8(s32 arg0);

// m580.c: camera, scoring bookkeeping and sound helpers
void fn_1_1838(void *motionData);
s32 fn_1_18A8(void);
void fn_1_18D8(s32 follow);
void fn_1_246C(s32 time);
void fn_1_248C(void);
s32 fn_1_1100C(s32 side);
s32 fn_1_11044(void);
s32 fn_1_1104C(void);
s32 fn_1_D6EC(void);
void fn_1_EE34(HUPROCESS *process);
void fn_1_EEBC(void);
void fn_1_110A0(HUPROCESS *process);
void fn_1_11128(void);
void fn_1_8358(HUPROCESS *process);
void fn_1_83F8(void);
void fn_1_2804(HUPROCESS *process);
void fn_1_29EC(void);
void fn_1_8A64(HUPROCESS *process);
void fn_1_8B60(void);
void fn_1_C8F8(HUPROCESS *process);
void fn_1_C998(void);
void fn_1_D7E0(HUPROCESS *process);

// m580.c: sound, team bookkeeping and math helpers
s32 fn_1_1D04(void);
s32 fn_1_1D40(s32 idx);
s32 fn_1_1D58(u32 team);
void fn_1_1E14(s32 player, s32 team, s32 charNo);
s16 fn_1_1E4C(u32 team, u32 nth);
void fn_1_1EC4(s32 player);
s32 fn_1_1EE4(void);
void fn_1_1F34(s32 player);
s32 fn_1_1FA8(float x);
s32 fn_1_2004(Vec *pos);
s32 fn_1_2098(Vec *pos);
void fn_1_2260(s32 sfx, Vec *pos);
void fn_1_2318(s32 sfx, Vec *pos);
float fn_1_2634(float start, float end, float t);
float fn_1_2750(float start, float end);

// player.c
OMOBJ *fn_1_7E48(u32 team, OMOBJ *exclude, Vec *pos, float rotY, float cone, float maxDist, s32 nearest);
s32 fn_1_7BE4(OMOBJ *obj, Vec *target, float cone);
s32 fn_1_8194(OMOBJ *obj, Vec *pos, float *rot);
s32 fn_1_77B8(OMOBJ *obj);
s32 fn_1_8258(u32 team);
void fn_1_82CC(u32 team);

// score.c, effect.c, reflect.c
void fn_1_10880(s32 score0, s32 score1, s32 side);
void fn_1_D868(void);
void fn_1_12248(M580Collider *wall, HU3DMODELID mdlId);

// stage.c
BOOL fn_1_89A8(s32 idx, Vec *pos, float *rotY);

#endif

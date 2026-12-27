#ifndef _REL_M577DLL_H
#define _REL_M577DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"

typedef struct M577Vec2_s {
    float x;
    float y;
} M577Vec2;

// Stage outline: list of 2D points, plus a value taken from the third-last point
// Line through two points: y = slope * x + b, or x = b when vertical
typedef struct M577Line_s {
    /* 0x00 */ float slope;
    /* 0x04 */ float norm;
    /* 0x08 */ float b;
    /* 0x0C */ s16 vert;
    /* 0x0E */ s16 pad0E;
} M577Line;

typedef struct M577Path_s {
    /* 0x00 */ M577Vec2 *points;
    /* 0x04 */ s32 count;
    /* 0x08 */ float lastY;
} M577Path;

struct M577Player_s;

// Sub object of an entity: position plus two model ids
typedef struct M577Sub_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec *anchor;
    /* 0x10 */ struct M577EffectWork_s *effect;
    /* 0x14 */ float unk14;
    /* 0x18 */ float unk18;
    /* 0x1C */ float unk1C;
    /* 0x20 */ float unk20;
    /* 0x24 */ float unk24;
    /* 0x28 */ s16 id28;
    /* 0x2A */ s16 id2A;
    /* 0x2C */ s16 id2C;
    /* 0x2E */ s16 pad2E;
} M577Sub;

// Entity (vehicle/body) driven by a player
typedef struct M577Ent_s {
    /* 0x00 */ struct M577Player_s *player;
    /* 0x04 */ struct M577Team_s *team;
    /* 0x08 */ M577Line line;
    /* 0x18 */ M577Vec2 pt;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec rot;
    /* 0x38 */ Vec *anchorB;
    /* 0x3C */ Vec *anchorA;
    /* 0x40 */ M577Sub *sub;
    /* 0x44 */ struct M577EffectWork_s *effect;
    /* 0x48 */ float unk48;
    /* 0x4C */ float unk4C;
    /* 0x50 */ float unk50;
    /* 0x54 */ float unk54;
    /* 0x58 */ float unk58;
    /* 0x5C */ s16 id5C;
    /* 0x5E */ s16 id5E;
    /* 0x60 */ s16 id60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ s16 pad66;
} M577Ent;
struct M577Team_s;
struct M577Boat_s;
struct M577Eff_s;


// Orbit camera (0x38 bytes, two of them at work+0x920)
typedef struct M577Cam_s {
    /* 0x00 */ Vec target;
    /* 0x0C */ float rotX;
    /* 0x10 */ float rotY;
    /* 0x14 */ float dist;
    /* 0x18 */ u8 pad18[0x1C];
    /* 0x34 */ s16 camNo;
    /* 0x36 */ s16 pad36;
} M577Cam;

typedef void (*M577PlayerFunc)(struct M577Player_s *player);
typedef void (*M577TeamFunc)(struct M577Team_s *team);

// Per-character work, allocated 0x54 bytes in ObjectSetup
typedef struct M577Player_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ OMOBJ *obj;
    /* 0x1C */ struct M577Team_s *team;
    /* 0x20 */ M577Ent *ent;
    /* 0x24 */ M577PlayerFunc func;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
    /* 0x30 */ s16 *unk30;
    /* 0x34 */ s16 state;
    /* 0x36 */ s16 modelId;
    /* 0x38 */ s16 playerNo;
    /* 0x3A */ s16 charNo;
    /* 0x3C */ s16 grp;
    /* 0x3E */ s16 padNo;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 type;
    /* 0x46 */ s16 dif;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
} M577Player;

// Team (0x4C bytes, two of them at work+0x10)
typedef struct M577Team_s {
    /* 0x00 */ M577Player *member[3];
    /* 0x0C */ M577Ent *ent[3];
    /* 0x18 */ M577Cam *cam;
    /* 0x1C */ struct M577Boat_s *boat;
    /* 0x20 */ struct M577Eff_s *eff[2];
    /* 0x28 */ M577Path *ref;
    /* 0x2C */ M577TeamFunc func;
    /* 0x30 */ float unk30;
    /* 0x34 */ float unk34;
    /* 0x38 */ float unk38;
    /* 0x3C */ float progress;
    /* 0x40 */ s16 teamNo;
    /* 0x42 */ s16 entCount;
    /* 0x44 */ s16 mode;
    /* 0x46 */ s16 state;
    /* 0x48 */ s16 timer;
    /* 0x4A */ s16 unk4A;
} M577Team;

// Pool of 0x14-byte list nodes (fn_1_263C..fn_1_2714): used list head and free list head
typedef struct M577PoolNode_s M577PoolNode;
typedef s32 (*M577PoolFunc)(M577PoolNode *node);
struct M577PoolNode_s {
    /* 0x00 */ M577PoolNode *prev;
    /* 0x04 */ M577PoolNode *next;
    /* 0x08 */ struct M577Pool_s *pool;
    /* 0x0C */ M577PoolFunc func;
    /* 0x10 */ void *data;
};

typedef struct M577Pool_s {
    /* 0x00 */ M577PoolNode *used;
    /* 0x04 */ M577PoolNode *free;
} M577Pool;

typedef struct M577EffectWork_s {
    /* 0x00 */ HU3DPARTICLE *particleP;
    /* 0x04 */ ANIMDATA *anim;
    /* 0x08 */ HuVecF *pos;
    /* 0x0C */ s16 modelId;
} M577EffectWork;

// stagedata.c
s16 *fn_1_B430(s32 a, s32 b);
s16 *fn_1_B460(s32 a, s32 b, s32 c);
void fn_1_B498(M577Path *path);
s32 fn_1_B4D0(M577Vec2 *pt, M577Vec2 *quad);

void fn_1_B5D4(M577EffectWork *work, u16 camera, HuVecF *pos);
void fn_1_B71C();
void fn_1_B720(M577EffectWork *work, s32 emitCnt);

#endif

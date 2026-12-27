#ifndef _M574DLL_H
#define _M574DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/hsfformat.h"

// Simple circle/rect collision body used by the ball, player and stage code (collide.c).
// Size 0x30. Bodies are registered with fn_1_8AD0.
typedef struct M574Collider_s {
    /* 0x00 */ u32 flags;        // bit0 = active, bit1 = no wall collision
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 type;         // 0 = circle, 1 = rect/wall
    /* 0x10 */ void *user;       // argument for callback
    /* 0x14 */ void (*callback)(void *);
    /* 0x18 */ Vec *pos;
    /* 0x1C */ Vec *vel;
    /* 0x20 */ Vec prev;
    /* 0x2C */ f32 radius;
} M574Collider;


// One wall segment after transform (0x28 bytes): end points, plane normal and plane offset
typedef struct M574Seg_s {
    /* 0x00 */ Vec p0;
    /* 0x0C */ Vec p1;
    /* 0x18 */ Vec nrm;
    /* 0x24 */ f32 d;       // plane: nrm . p + d = 0
} M574Seg;

// One wall segment in model space (0x1C bytes)
typedef struct M574RawSeg_s {
    /* 0x00 */ Vec p0;
    /* 0x0C */ Vec p1;
    /* 0x18 */ MtxPtr mtx;  // transform of the owning object
} M574RawSeg;

// Static collision body: circle (type 0) or wall made from model quads (type 1).
// Registered with fn_1_8B48. The first 0x1C bytes are shared by both kinds.
typedef struct M574Circle_s {
    /* 0x00 */ u32 flags;        // bit0 = active
    /* 0x04 */ u32 kind;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 type;         // 0 = circle
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 (*callback)(void *self, void *body);
    /* 0x1C */ Vec *pos;
    /* 0x20 */ f32 radius;
} M574Circle;

typedef struct M574Wall_s {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 kind;         // 6 = wall with side check
    /* 0x08 */ s32 id;           // id >> 1 = side of the court
    /* 0x0C */ s32 type;         // 1 = wall
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 (*callback)(void *self, void *body);
    /* 0x1C */ s32 segCount;
    /* 0x20 */ M574Seg *segs;    // current transformed segments
    /* 0x24 */ M574Seg *segsPrev;// spare buffer swapped with segs each update
    /* 0x28 */ M574RawSeg *raw;
    /* 0x2C */ s32 objCount;
    /* 0x30 */ HSFTRANSFORM **xforms;
    /* 0x34 */ Mtx *mats;
    /* 0x38 */ M574Seg *lastSeg; // segment hit by the last collision
} M574Wall;

#endif

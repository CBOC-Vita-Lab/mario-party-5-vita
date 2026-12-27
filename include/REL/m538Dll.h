#ifndef _M538DLL_H
#define _M538DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/mg/seqman.h"

// Module work structures (offsets verified against the original code)

struct M538Player_s;
struct M538Work_s;

// Generic animated prop (hook-fall task, orb): size 0x30
typedef struct M538Prop_s {
    Vec pos;       // 0x00
    Vec rot;       // 0x0C
    f32 ang;       // 0x18
    f32 rad;       // 0x1C
    f32 unk20;     // 0x20
    f32 unk24;     // 0x24
    s16 mdl;       // 0x28
    s16 state;     // 0x2A
    s16 timer;     // 0x2C
    s16 pad_2E;
} M538Prop;

// Linked-list node of the generic task list (size 0x10)
typedef struct M538Task_s {
    struct M538Task_s *prev;
    struct M538Task_s *next;
    s32 (*func)(struct M538Task_s *);
    void *data;
} M538Task;

// Linked-list node of an effect pool (size 0x38)
typedef struct M538Fx_s {
    struct M538Fx_s *prev;   // 0x00
    struct M538Fx_s *next;   // 0x04
    struct M538Pool_s *pool; // 0x08
    s32 (*func)(struct M538Fx_s *); // 0x0C
    Vec pos;                 // 0x10
    Vec rot;                 // 0x1C
    f32 unk28;               // 0x28
    f32 unk2C;               // 0x2C
    s16 state;               // 0x30
    s16 timer;               // 0x32
    s16 mdl;                 // 0x34
    s16 pad_36;
} M538Fx;

typedef struct M538Pool_s {
    M538Fx *head;
    M538Fx *free;
} M538Pool;

// Camera control (size 0x34)
typedef struct M538Cam_s {
    Vec pos;       // 0x00
    f32 rotX;      // 0x0C
    f32 rotY;      // 0x10
    f32 dist;      // 0x14
    Vec from;      // 0x18
    Vec to;        // 0x24
    s16 state;     // 0x30
    s16 timer;     // 0x32
} M538Cam;

// Arena ring/marker (size 0x18)
typedef struct M538Marker_s {
    f32 radius;                 // 0x00
    s32 active;                 // 0x04
    s32 (*func)(struct M538Marker_s *); // 0x08
    s16 state;                  // 0x0C
    s16 timer;                  // 0x0E
    s16 type;                   // 0x10
    s16 mdl[3];                 // 0x12
} M538Marker;

// Intro props (size 0x30)
typedef struct M538Intro_s {
    u8 pad_00[0x18];
    f32 unk18;     // 0x18
    f32 unk1C;     // 0x1C
    f32 unk20;     // 0x20
    s16 state;     // 0x24
    s16 timer;     // 0x26
    s16 mdl[4];    // 0x28
} M538Intro;



// Blink task (player + 0x7C)
typedef struct M538Blink_s {
    s16 mdl;       // 0x00
    s16 timer;     // 0x02
    s32 (*func)(struct M538Blink_s *); // 0x04
} M538Blink;

// CPU controller state (player + 0xD0, size 0xC)
typedef struct M538Ai_s {
    struct M538Player_s *target; // 0x00
    s16 state;     // 0x04
    s16 timer;     // 0x06
    s16 time;      // 0x08
    s16 flag;      // 0x0A
} M538Ai;

// Per-player state (size 0x104)
typedef struct M538Player_s {
    Vec pos;               // 0x00
    Vec rot;               // 0x0C
    Vec vel;               // 0x18
    Vec push;              // 0x24
    Vec hookPos;           // 0x30
    Vec hookRot;           // 0x3C
    M538Prop fall;         // 0x48
    s16 itemMdl;           // 0x78
    s16 pad_7A;
    M538Blink blink;       // 0x7C
    s32 (*func)(struct M538Player_s *); // 0x84
    s32 state;             // 0x88
    u8 pad_8C[0x18];
    f32 spinAng;           // 0xA4
    f32 spinRad;           // 0xA8
    u8 pad_AC[0x10];
    f32 tgtAng;            // 0xBC
    f32 turnSpeed;         // 0xC0
    OMOBJ *obj;            // 0xC4
    M538Pool *poolHit;     // 0xC8
    M538Pool *poolFall;    // 0xCC
    M538Ai ai;             // 0xD0
    s32 sndHandle;         // 0xDC
    s16 pan;               // 0xE0
    s16 vol;               // 0xE2
    s16 swing;             // 0xE4
    s16 falling;           // 0xE6
    s16 swingTimer;        // 0xE8
    s16 rank;              // 0xEA
    s16 alive;             // 0xEC
    s16 mdl;               // 0xEE
    s16 idx;               // 0xF0
    s16 charNo;            // 0xF2
    s16 grp;               // 0xF4
    s16 padNo;             // 0xF6
    u8 pad_F8[4];
    s16 type;              // 0xFC
    s16 dif;               // 0xFE
    s16 unk100;            // 0x100
    s16 unk102;            // 0x102
} M538Player;

// Scale task data (tick + 4)
typedef struct M538Scale_s {
    u8 pad_00[4];
    s16 mdl;       // 0x04
    s16 state;     // 0x06
    s16 timer;     // 0x08
} M538Scale;

// Speed-up ticker (work + 0x17DC, size 0x18)
typedef struct M538Tick_s {
    s16 state;     // 0x00
    s16 timer;     // 0x02
    M538Scale scale; // 0x04
    u8 pad_0E[6];
    s32 (*func)(struct M538Tick_s *); // 0x14
} M538Tick;

// Falling orbs (work + 0x17F4, size 0xD4)
typedef struct M538Orbs_s {
    u8 pad_00[0x10];
    M538Prop orb[4];  // 0x10
    s16 state;        // 0xD0
    s16 timer;        // 0xD2
} M538Orbs;

// Main work (size 0x1920)
typedef struct M538Work_s {
    M538Player *players[4];   // 0x0000
    M538Task *taskHead;       // 0x0010
    M538Task *taskFree;       // 0x0014
    M538Task tasks[32];       // 0x0018
    M538Cam cam;              // 0x0218
    M538Marker marker[3];     // 0x024C
    M538Intro intro;          // 0x0294
    M538Pool pool[3];         // 0x02C4
    M538Fx fx0[16];           // 0x02DC
    M538Fx fx1[16];           // 0x065C
    M538Fx fx2[64];           // 0x09DC
    M538Tick tick;            // 0x17DC
    M538Orbs orbs;            // 0x17F4
    s16 light;                // 0x18C8
    s16 pad_18CA;
    f32 radius;               // 0x18CC
    s16 rankCnt;              // 0x18D0
    s16 noContest;            // 0x18D2
    s16 fxCnt;                // 0x18D4
    s16 step;                 // 0x18D6
    s16 stepTimer;            // 0x18D8
    s16 subStep;              // 0x18DA
    s16 started;              // 0x18DC
    s16 mdl[0x1D];            // 0x18DE
    s16 mot[3];               // 0x1918
    s16 endFlag;     // 0x191E
} M538Work;

#endif

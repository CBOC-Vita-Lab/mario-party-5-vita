#ifndef _M528DLL_H
#define _M528DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/mg/seqman.h"

// Module work structures (offsets verified against the original code)

struct M528Player_s;
struct M528Work_s;

// Camera control (size 0x1C), work + 0x20
typedef struct M528Cam_s {
    Vec target;    // 0x00
    f32 rotX;      // 0x0C
    f32 rotY;      // 0x10
    f32 dist;      // 0x14
    s16 unk18;     // 0x18
    s16 unk1A;     // 0x1A
} M528Cam;

// One player's position on a team's seesaw (size 0x20)
typedef struct M528Slot_s {
    struct M528Team_s *team; // 0x00
    f32 x;         // 0x04
    f32 y;         // 0x08
    f32 z;         // 0x0C
    f32 power;     // 0x10
    f32 active;    // 0x14
    s16 hit;       // 0x18
    s16 mdl;       // 0x1A
    s16 flag;      // 0x1C
    s16 pad_1E;
} M528Slot;

// Per-team state (size 0x68), work + 0x3C and + 0xA4
typedef struct M528Team_s {
    M528Slot slot[2];  // 0x00
    f32 rot;           // 0x40
    s16 mdl40;         // 0x44
    s16 pad_46;
    f32 cx;            // 0x48
    f32 cy;            // 0x4C
    f32 cz;            // 0x50
    struct M528Pole_s *pole; // 0x54
    f32 angle;         // 0x58
    f32 unk5C;         // 0x5C
    s16 mdl;           // 0x60
    s16 unk62;         // 0x62
    s16 unk64;         // 0x64
    s16 sfx;           // 0x66
} M528Team;

// CPU controller state (player + 0x50)
typedef struct M528Ai_s {
    s16 state;     // 0x00
    s16 timer;     // 0x02
    s16 wait;      // 0x04
} M528Ai;

// Per-player state (size 0x5C)
typedef struct M528Player_s {
    Vec pos;           // 0x00
    Vec rot;           // 0x0C
    OMOBJ *obj;        // 0x18
    s32 (*func)(struct M528Player_s *); // 0x1C
    s32 state;         // 0x20
    s32 timer;         // 0x24
    s16 gIdx;          // 0x28
    s16 charNo;        // 0x2A
    s16 grp;           // 0x2C
    s16 padNo;         // 0x2E
    s16 unk30;         // 0x30
    s16 unk32;         // 0x32
    s16 type;          // 0x34
    s16 dif;           // 0x36
    s16 unk38;         // 0x38
    s16 holdTimer;     // 0x3A
    s16 jumpType;      // 0x3C
    s16 grounded;      // 0x3E
    f32 peakY;         // 0x40
    f32 baseY;         // 0x44
    f32 power;         // 0x48
    struct M528Player_s *partner; // 0x4C
    M528Ai ai;         // 0x50
    s16 pad_56;
    M528Slot *slot;    // 0x58
} M528Player;

// Rotating wheel pole/segment (size 0x2C), work + 0x10C
typedef struct M528Pole_s {
    Vec pos;       // 0x00
    Vec pos2;      // 0x0C
    f32 prog;      // 0x18
    f32 baseAng;   // 0x1C
    s16 mdl[3];    // 0x20
    s16 state;     // 0x26
    s16 timer;     // 0x28
    s16 kind;      // 0x2A
} M528Pole;

// Linked-list node of the task list (size 0x10), work + 0x3E4
typedef struct M528Node_s {
    struct M528Node_s *prev;   // 0x00
    struct M528Node_s *next;   // 0x04
    s32 (*func)(struct M528Node_s *); // 0x08
    void *data;                // 0x0C
} M528Node;

// Effect particle (size unknown), node data of the task list
typedef struct M528Fx_s {
    Vec pos;       // 0x00
    Vec rot;       // 0x0C
    Vec vel;       // 0x18
    f32 spinX;     // 0x24
    f32 spinY;     // 0x28
    f32 spin;      // 0x2C
    s16 state;     // 0x30
    s16 timer;     // 0x32
    s16 life;      // 0x34
    s16 mdl;       // 0x36
} M528Fx;

// Mover that follows the lbl_1_bss_4 path (size 0x2C), work + 0x4BE4
typedef struct M528Mover_s {
    Vec pos;       // 0x00
    Vec rot;       // 0x0C
    f32 angA;      // 0x18
    f32 angB;      // 0x1C
    s16 mdl;       // 0x20
    s16 state;     // 0x22
    s16 timer;     // 0x24
    s16 seg;       // 0x26
    s16 wait;      // 0x28
    s16 count;     // 0x2A
} M528Mover;

// Per-module work (size 0x4D70), OMOBJ data of the manager object
typedef struct M528Work_s {
    struct M528Player_s *players[4];        // 0x00
    struct M528Player_s *teamPlayers[2][2]; // 0x10
    M528Cam cam;                            // 0x20
    M528Team team[2];                       // 0x3C
    M528Pole pole[16];                      // 0x10C
    s32 (*camFunc)(M528Cam *);              // 0x3CC
    s32 (*teamFunc[2])(M528Team *);         // 0x3D0
    s32 (*poleFunc)(M528Pole *);            // 0x3D8
    M528Node *used;                         // 0x3DC
    M528Node *free;                         // 0x3E0
    M528Node nodes[0x100];                  // 0x3E4
    M528Fx fxs[0x100];                       // 0x13E4
    M528Mover fx[4];                        // 0x4BE4
    f32 spinMax;                            // 0x4C94
    f32 angle;                              // 0x4C98
    f32 speed;                              // 0x4C9C
    f32 target;                             // 0x4CA0
    s32 pad_4CA4;
    s16 pick[2];                            // 0x4CA8
    s16 mode;                               // 0x4CAC
    s16 timer;                              // 0x4CAE
    s16 winner;                             // 0x4CB0
    s16 playing;                            // 0x4CB2
    s16 mdl[0x36];                          // 0x4CB4
    s16 unk4D20[7];                         // 0x4D20
    s16 unk4D2E[0x10];                      // 0x4D2E
    s16 unk4D4E[0x10];                      // 0x4D4E
    s16 unk4D6E;                            // 0x4D6E
} M528Work;

#endif

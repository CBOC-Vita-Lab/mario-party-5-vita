#ifndef _M555DLL_TYPES_H
#define _M555DLL_TYPES_H
#include "dolphin.h"

// Particle slot of lbl_1_bss_B88 (stride 0x20, 50 entries); each one drives model 0x23 + index.
typedef struct M555Part_s {
    s16 active;   // 0x00
    s16 step;     // 0x02
    u8 pad04[8];  // 0x04
    f32 dz;       // 0x0C added to model pos.z every frame
    f32 drx;      // 0x10 added to model rot.x
    f32 dry;      // 0x14 added to model rot.y
    f32 unk18;    // 0x18
    f32 tpLvl;    // 0x1C
} M555Part;

// Spawner state lbl_1_bss_11C8 (size 0x1A).
typedef struct M555Spawn_s {
    s16 step;     // 0x00
    s16 tick;     // 0x02
    s16 interval; // 0x04
    s16 timer;    // 0x06
    s16 speedUp;  // 0x08
    s16 speedCnt; // 0x0A
    s16 used[6];  // 0x0C how many times each spawn area was used
    s16 alive;    // 0x18
    u8 pad1A[2];  // 0x1A
} M555Spawn;

// Effect slot of lbl_1_bss_214 (stride 0x18, 100 entries).
typedef struct M555Fx_s {
    s16 active;  // 0x00
    s16 step;    // 0x02
    s16 f4;      // 0x04
    s16 kind;    // 0x06
    s16 mdl;     // 0x08 model slot driven by this effect
    s16 src;     // 0x0A model slot (+0x21) it follows
    f32 f0C;     // 0x0C
    f32 f10;     // 0x10
    f32 f14;     // 0x14
} M555Fx;

// Small state block lbl_1_bss_11E4 (0x28 bytes).
typedef struct M555S11E4_s {
    s16 step;   // 0x00
    u8 pad02[2];
    s16 timer;  // 0x04
    u8 pad06[2];
    s16 unk8;   // 0x08
    u8 padA[2];
    f32 angle;  // 0x0C
    f32 vx;     // 0x10
    f32 vy;     // 0x14
    u8 pad18[4];
    f32 ax;     // 0x1C
    f32 ay;     // 0x20
    u8 pad24[4];
} M555S11E4;

// Background object state lbl_1_bss_C (size 0x208).
typedef struct M555BgA_s {
    s16 active;  // 0x00
    s16 step;    // 0x02
    f32 baseY;   // 0x04
    f32 ang;     // 0x08
} M555BgA;

typedef struct M555BgB_s {
    s16 active;  // 0x00
    s16 step;    // 0x02
} M555BgB;

typedef struct M555BgC_s {
    s16 active;  // 0x00
    s16 step;    // 0x02
    u8 pad04[4];
    f32 baseY;   // 0x08
    f32 phase;   // 0x0C
    f32 rotY;    // 0x10
    f32 vz;      // 0x14
    u8 pad18[0x18];
} M555BgC;

typedef struct M555Bg_s {
    u8 pad00[8];
    s16 st8;         // 0x08
    s16 timerA;      // 0x0A
    s16 usedA[3];    // 0x0C
    s16 usedB[4];    // 0x12
    u8 pad1A[2];
    M555BgA bg[12];  // 0x1C
    u8 padAC[0x10C - 0xAC];
    s16 st10C;       // 0x10C
    s16 timer10E;    // 0x10E
    u8 pad110[4];
    M555BgB fl[4];   // 0x114
    s16 st124;       // 0x124
    u8 pad126[2];
    s16 st128;       // 0x128
    s16 timer12A;    // 0x12A
    u8 pad12C[0x10];
    s16 usedC[4];    // 0x13C
    M555BgC fish[4]; // 0x144
    s16 st204;       // 0x204
    u8 pad206[2];
} M555Bg;

extern M555Fx lbl_1_bss_214[100];
extern M555S11E4 lbl_1_bss_11E4;
extern M555Bg lbl_1_bss_C;
extern M555Spawn lbl_1_bss_11C8;
extern M555Part lbl_1_bss_B88[50];
extern s16 lbl_1_bss_B74[10]; // TODO(m555.c): real type in m555.c
extern M555Plr lbl_1_bss_120C[2];

#endif

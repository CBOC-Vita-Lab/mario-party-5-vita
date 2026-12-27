#ifndef _M541DLL_M541_H
#define _M541DLL_M541_H

// Local types of m541Dll/m541.c that the shared header include/REL/m541Dll.h lacks.
// Notes for the shared-header owner:
//  - M541Cam: in the asm 0x38 is the ASPECT and 0x4C is the FOV (Hu3DCameraPerspectiveSet(bit, fov=0x4C, near, far, aspect=0x38)).
//  - M541Misc (lbl_1_bss_2734): bgm/jingle stream ids at 0x68/0x6C are s32 (lwz/stw), not s16; the sound
//    id table at 0x74 has 4 entries (fn_1_270C accepts 0..3), sndState[4] at 0x84.
//  - lbl_1_bss_14 is the shadow camera record (M541Shadow) and lbl_1_bss_18 the light record (M541Light).

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"

// Initial values of a camera record (lbl_1_data_1F8, stride 0x34).
typedef struct M541CamInit_s {
    Vec target;  // 0x00
    Vec rot;     // 0x0C
    f32 zoom;    // 0x18
    f32 aspect;  // 0x1C
    f32 vpX;     // 0x20
    f32 vpY;     // 0x24
    f32 vpW;     // 0x28
    f32 vpH;     // 0x2C
    f32 fov;     // 0x30
} M541CamInit;

// Light record lbl_1_bss_18 (size 0x3C).
typedef struct M541Light_s {
    s16 id;      // 0x00
    u8 pad02[2];
    Vec pos;     // 0x04
    Vec rot;     // 0x10
    Vec target;  // 0x1C
    Vec dir;     // 0x28
    f32 dist;    // 0x34
    GXColor col; // 0x38
} M541Light;

// Shadow camera record lbl_1_bss_14 (size 0x50).
typedef struct M541Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M541Shadow;

// Fade state of one player = one M541Hud (stride 0x90) of lbl_1_bss_2614.
typedef struct M541Fade_s {
    u8 pad00[0x14];
    f32 fade;     // 0x14 material fade factor (255 = normal)
    u8 *colors;   // 0x18 saved material colours (3 bytes each)
    u8 pad1C[0x74];
} M541Fade; // size = 0x90

// Sound state lbl_1_bss_2734 (M541Misc in the shared header, size 0x8C).
typedef struct M541Snd_s {
    u8 pad00[0x68];
    s32 bgmId;        // 0x68
    s32 jingleId;     // 0x6C
    u8 pad70[4];
    s32 fxId[4];      // 0x74
    s16 fxPlaying[4]; // 0x84 (-1 = stopped, 1 = playing)
} M541Snd;

#endif

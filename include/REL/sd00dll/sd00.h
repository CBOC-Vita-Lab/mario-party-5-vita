#ifndef _REL_SD00DLL_SD00_H
#define _REL_SD00DLL_SD00_H

// Types and accessors used by sd00dll/sd00.c.
// TODO(shared header): SdSys/SdMachine live in include/REL/sd00dll/machine.h (machine.c worker).
// Fields that struct does not name yet are reached with SD_AT (byte offset); fold them into the
// shared structs when machine.h is merged into sd00dll.h.

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/mg/timer.h"
#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"

#define SD_AT(p, type, off) (*(type *)((u8 *)(p) + (off)))

// Per-machine effect work (SdMachine.fxP), track effect particle slots at +0x20
typedef struct SdMachineFx_s {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ HU3DPARTICLEDATA *track[2][30];
} SdMachineFx;

// SdSys fields not named in machine.h (byte offsets)
typedef struct SdSysX_s {
    /* 0x00 */ void *omMan;
    /* 0x04 */ void *obj;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ union {
        s32 stageNo;
        s32 introA; // intro sub-state (SdSeqFadeIn)
    };
    /* 0x10 */ s32 introB;
    /* 0x14 */ s32 introC;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ s32 frame;
    /* 0x20 */ s32 timer20;
    /* 0x24 */ s32 timer24;
    /* 0x28 */ s32 timer28;
    /* 0x2C */ u8 pad2C[4];
    /* 0x30 */ MGTIMER *timer;
    /* 0x34 */ s32 sec;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ u8 pad3C[0xB5C - 0x3C];
    /* 0xB5C */ s32 winner;
    /* 0xB60 */ u8 padB60[8];
    /* 0xB68 */ s32 timeUp;
    /* 0xB6C */ s32 allDone;
    /* 0xB70 */ s32 unkB70;
    /* 0xB74 */ s32 bgm;
    /* 0xB78 */ u8 padB78[0xFF0 - 0xB78];
    /* 0xFF0 */ s32 fx;
} SdSysX;
#define SYSX ((SdSysX *)sys)

// Camera work, 2 entries at sys + 0x4C, size 0x88 (the last float is SdSys.cam[].vibe)
typedef struct SdCamera_s {
    /* 0x00 */ s32 camBit;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ Vec pos; // copy of curPos
    /* 0x14 */ Vec target; // copy of curTarget
    /* 0x20 */ Vec curPos;
    /* 0x2C */ Vec curTarget;
    /* 0x38 */ Vec up;
    /* 0x44 */ float follow; // 0.1 default: fraction of the pos -> curPos distance applied per frame
    /* 0x48 */ float t; // interpolation time for begin -> end
    /* 0x4C */ Vec beginPos;
    /* 0x58 */ Vec beginTarget;
    /* 0x64 */ Vec endPos;
    /* 0x70 */ Vec endTarget;
    /* 0x7C */ s32 lockOn;
    /* 0x80 */ float lockDist;
    /* 0x84 */ float vibe;
} SdCamera;

typedef struct SdCamView_s {
    u8 pad[0x4C];
    SdCamera cam[2];
} SdCamView;

// vibration state at sys + 0xFD8, one entry per side
typedef struct SdVibe_s {
    /* 0x0 */ s32 type; // strength class, -1 = none
    /* 0x4 */ s32 timer; // frames left
} SdVibe;

typedef struct SdVibView_s {
    u8 pad[0xFD8];
    SdVibe vibe[2];
} SdVibView;

#define SD_VIBE(i) (((SdVibView *)sys)->vibe[i])

#define SD_CAM(i) (&((SdCamView *)sys)->cam[i])

// Track effect work inside SdMachine (indices 2 and 3 are the rear tires), byte offsets 0x1B0..0x200
typedef struct SdMachineX_s {
    /* 0x000 */ u8 pad0[0x1B0];
    /* 0x1B0 */ Vec fxPos[4];
    /* 0x1E0 */ s32 fxOn[4];
    /* 0x1F0 */ s32 fxType[4];
} SdMachineX;
#define SDMX(m) ((SdMachineX *)(m))

// Launch effect work at SdMachine + 0x314 (MachineModeLaunch)
typedef struct SdLaunchWork_s {
    /* 0x0 */ s16 mdl[2];
    /* 0x4 */ s32 cnt;
    /* 0x8 */ Vec base;
} SdLaunchWork;

// machine fields not yet named in SdMachine
#define SDM_ROTMTX(m) (*(Mtx *)((u8 *)(m) + 0x98))
#define SDM_ROT(m) (*(Vec *)((u8 *)(m) + 0xD4))
#define SDM_ROTMTX_PREV(m) (*(Mtx *)((u8 *)(m) + 0x108))
#define SDM_POSNEXT(m) (*(Vec *)((u8 *)(m) + 0x138))
#define SDM_ROT_PREV(m) (*(Vec *)((u8 *)(m) + 0x144))

#define SDM_MDL3B0(m) SD_AT(m, s16, 0x3B0)
#define SDM_MODE(m) SD_AT(m, s32, 0x0)
#define SDM_SUBMODE(m) SD_AT(m, s32, 0x4)
#define SDM_TIMER18(m) SD_AT(m, s32, 0x18)
#define SDM_SPEED(m) SD_AT(m, float, 0xE0)
#define SDM_DAMAGE_TIMER(m) SD_AT(m, s32, 0x218)
#define SDM_DAMAGE_MTX(m) (*(Mtx *)((u8 *)(m) + 0x21C))
#define SDM_ENGINE_POWER(m) SD_AT(m, s32, 0x28C)
#define SDM_GEAR(m) SD_AT(m, s32, 0x290)
#define SDM_PENDING_DAMAGE(m) SD_AT(m, s32, 0x338)

#endif

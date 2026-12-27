#ifndef _M550DLL_H
#define _M550DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// Per-player record, 0x1C bytes. The two records follow the object manager pointer in M550Work.
typedef struct M550Char_s {
    /* 0x00 */ s16 idx;            // index into GwPlayerConf
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 cpuLvl;         // 0 = human, otherwise CPU difficulty + 1
    /* 0x06 */ s16 padNo;
    /* 0x08 */ s32 btn;
    /* 0x0C */ s32 btnDown;
    /* 0x10 */ s8 stkX;
    /* 0x11 */ s8 stkY;
    /* 0x12 */ u16 btnRep;
    /* 0x14 */ s8 subStkX;
    /* 0x15 */ s8 subStkY;
    /* 0x16 */ u8 trigL;
    /* 0x17 */ u8 trigR;
    /* 0x18 */ u8 dStk;
    /* 0x19 */ u8 dStkRep;
    /* 0x1A */ u8 pad1A[2];
} M550Char;

// Slot for a model instance (character parts, hooks, etc), 0x1C bytes.
typedef struct M550Slot_s {
    /* 0x00 */ s16 model;      // HU3DMODEL index, -1 when unused
    /* 0x02 */ u8 pad02[2];
    /* 0x04 */ Point3d pos;
    /* 0x10 */ Point3d rot;
} M550Slot;


// Per-player pick table entry, 0x10 bytes (2 entries at lbl_1_bss_4).
typedef struct M550Pick_s {
    /* 0x00 */ s16 mode;
    /* 0x02 */ u8 pad02[0x6];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
} M550Pick;

// Per-character set of 5 motion data ids (one row of lbl_1_data_F8).
typedef struct M550F8_s {
    u32 dataNum[5];
} M550F8;

// Motion driver state for one character model, 0x54 bytes. The *Req fields are written by the
// game logic and applied to the model by fn_1_61E8, which mirrors them into the *Cur fields.
typedef struct M550MotState_s {
    /* 0x00 */ s16 motReq;         // index into motIds[player]
    /* 0x02 */ s16 motCur;
    /* 0x04 */ f32 speedReq;
    /* 0x08 */ f32 speedCur;
    /* 0x0C */ f32 timeReq;
    /* 0x10 */ f32 timeCur;
    /* 0x14 */ f32 maxTime;
    /* 0x18 */ u32 attrReq;
    /* 0x1C */ u32 attrCur;
    /* 0x20 */ u32 attrReset;
    /* 0x24 */ s32 endFlag;        // Hu3DMotionEndCheck result
    /* 0x28 */ s16 chainOn;        // when set, jump to the chain motion once the motion ends
    /* 0x2A */ s16 chainMot;
    /* 0x2C */ f32 chainTime;
    /* 0x30 */ u32 chainAttr;
    /* 0x34 */ u32 chainReset;
    /* 0x38 */ s16 shiftState;     // 0 idle, 1 start shift, 2 shifting, 3 finished
    /* 0x3A */ s16 shiftMot;
    /* 0x3C */ u32 shiftAttr;
    /* 0x40 */ f32 shiftTime;
    /* 0x44 */ f32 shiftFrames;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 shiftMaxTime;
    /* 0x50 */ s32 unk50;
} M550MotState;

// Animated stage-object record, 0x4C bytes (one per object group, see fn_1_6600 and following).
typedef struct M550StageRec_s {
    /* 0x00 */ s32 init;           // 0 until the object has been set up
    /* 0x04 */ s32 cnt[3];         // frame counters
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
} M550StageRec;

// Work block shared by all units of this module, 0xA14 bytes.
typedef struct M550Work_s {
    /* 0x000 */ OMOBJMAN *objMan;   // object manager of the module
    /* 0x004 */ M550Char player[2];
    /* 0x03C */ M550Slot *slots;
    /* 0x040 */ u32 *dataIds[2];   // per-player data id tables (5 entries)
    /* 0x048 */ s16 *motIds[2];    // per-player motion id tables (5 entries)
    /* 0x050 */ M550MotState mot[2];
    /* 0x0F8 */ s32 *modelIds;
    /* 0x0FC */ s16 unkFC;
    /* 0x0FE */ s16 pad0FE;
    /* 0x100 */ s32 ctr[3];        // [0] = sequence state, [1] = sub state; [1],[2] also indexed by winner
    /* 0x10C */ u8 pad10C[4];
    /* 0x110 */ s32 timer;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ s32 score[4];      // [0..1] current score per player, [2..3] copy taken at time-up
    /* 0x130 */ s32 winner;        // 0 = undecided, otherwise winning player + 1
    /* 0x134 */ s32 phase;
    /* 0x138 */ f32 unk138[2];
    /* 0x140 */ u8 pad140[0x08];
    /* 0x148 */ Point3d unk148[4];   // [0] pos, [1] rot, [2] pos, [3] rot per player
    /* 0x178 */ M550StageRec stage[29];
} M550Work;

// Camera block used by the module (0x70 bytes)
typedef struct M550Cam_s {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ u8 pad38[0x38];
} M550Cam;

// Shared globals (defined in m550.c)
extern MGTIMER *lbl_1_bss_0;
extern M550Pick lbl_1_bss_4[2];
extern M550Work lbl_1_bss_14AC;
extern M550Cam lbl_1_bss_38;
extern M550Slot lbl_1_bss_A8[0xB7];

void fn_1_4E8C(M550Work *work, M550Slot *slots, s32 *modelIds);
void fn_1_984(s32 slotNo, f32 alpha);

#endif

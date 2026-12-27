#ifndef _M541DLL_H
#define _M541DLL_H

#include "game/audio.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/charman.h"
#include "game/sprite.h"
#include "game/frand.h"
#include "game/data.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"
#include "game/mg/seqman.h"
#include "game/flag.h"

// One entry of the model table (lbl_1_bss_27E0, 0x1C bytes each, ~0x70 entries; Work.mdl points at it)
typedef struct M541Mdl_s {
    /* 0x00 */ s16 id; // HU3DMODELID
    /* 0x02 */ s16 pad2;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF rot;
} M541Mdl; // size = 0x1C

// Per-player setup (inside M541Work, stride 0x1C; filled by fn_1_19AB0 / fn_1_19D54).
// NOTE: the pad copy in fn_1_19D54 writes 3 bytes past the stride (original bug: overlaps the next entry's unk0).
typedef struct M541PlayerCfg_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 playerNo;
    /* 0x06 */ s16 charNo;
    /* 0x08 */ s16 dif; // 0 = human, else CPU level + 1
    /* 0x0A */ s16 padNo;
    /* 0x0C */ char pad0C[0x10]; // pad state (btn, btnDown, stk..., see fn_1_19D54)
} M541PlayerCfg; // size = 0x1C

// Motion state of the 2 player models (inside M541Work, stride 0x54, see fn_1_1A320)
typedef struct M541MotState_s {
    /* 0x00 */ s16 motNo;
    /* 0x02 */ s16 curMotNo;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 curSpeed;
    /* 0x0C */ f32 time;
    /* 0x10 */ f32 curTime;
    /* 0x14 */ f32 maxTime;
    /* 0x18 */ u32 attrSet;
    /* 0x1C */ u32 attrCur;
    /* 0x20 */ u32 attrReset;
    /* 0x24 */ s32 endFlag;
    /* 0x28 */ s16 chainOn;
    /* 0x2A */ s16 chainMotNo;
    /* 0x2C */ f32 chainTime;
    /* 0x30 */ u32 chainAttrSet;
    /* 0x34 */ u32 chainAttrReset;
    /* 0x38 */ s16 shiftState;
    /* 0x3A */ s16 shiftMotNo;
    /* 0x3C */ u32 shiftAttr;
    /* 0x40 */ f32 shiftTime0;
    /* 0x44 */ f32 shiftTime1;
    /* 0x48 */ f32 shiftNow;
    /* 0x4C */ f32 shiftMax;
    /* 0x50 */ char pad50[4];
} M541MotState; // size = 0x54

// Work area shared by the m541Dll files (lbl_1_bss_33B0, 0x2E8 bytes, set up by fn_1_19AB0).
typedef struct M541Work_s {
    /* 0x000 */ M541PlayerCfg ply[2];
    /* 0x038 */ char pad38[0x20];
    /* 0x058 */ M541Mdl *mdl; // lbl_1_bss_27E0
    /* 0x05C */ u32 *motData[2]; // fn_1_19D10
    /* 0x064 */ char pad64[4];
    /* 0x068 */ s16 *motId[2]; // fn_1_19D30 (lbl_1_bss_27C0 rows)
    /* 0x070 */ char pad70[4];
    /* 0x074 */ M541MotState mot[2];
    /* 0x11C */ char pad11C[0x54];
    /* 0x170 */ s32 *dataNum; // lbl_1_data_1C8
    /* 0x174 */ s16 unk174;
    /* 0x176 */ char pad176[2];
    /* 0x178 */ s32 unk178;
    /* 0x17C */ char pad17C[0x16C];
} M541Work; // size = 0x2E8

// lbl_1_bss_0 (0x14 bytes)
typedef struct M541Actors_s {
    /* 0x00 */ HU3DMODELID colMdl;
    /* 0x02 */ s16 pad2;
    /* 0x04 */ MGPLAYER *player[2];
    /* 0x0C */ char padC[8];
} M541Actors;

// lbl_1_bss_20 (15 entries of 0x30 bytes)
typedef struct M541Obj_s {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ char pad6[6];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ char pad12[2];
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ HuVecF saveVel;
    /* 0x2C */ f32 ang;
} M541Obj; // size = 0x30

// lbl_1_bss_2F0 (0x16C bytes)
typedef struct M541Game_s {
    /* 0x000 */ s16 unk0;
    /* 0x002 */ s16 unk2;
    /* 0x004 */ s16 unk4;
    /* 0x006 */ s16 unk6; // timer
    /* 0x008 */ s16 unk8; // chain length
    /* 0x00A */ s16 idx[10]; // chain of object numbers, -1 = unused
    /* 0x01E */ char pad1E[2];
    /* 0x020 */ HuVecF scaleA[10];
    /* 0x098 */ HuVecF scaleB[10];
    /* 0x110 */ f32 dist[10];
    /* 0x138 */ f32 angle[10];
    /* 0x160 */ f32 speed;
    /* 0x164 */ s16 unk164;
    /* 0x166 */ s16 unk166;
    /* 0x168 */ s16 objNum;
    /* 0x16A */ s16 unk16A;
} M541Game; // size = 0x16C

// lbl_1_bss_45C (0x21B8 bytes)
typedef struct M541Field_s {
    /* 0x0000 */ s16 unk0;
    /* 0x0002 */ s16 unk2; // frame counter
    /* 0x0004 */ s16 unk4; // phase
    /* 0x0006 */ s16 unk6; // count
    /* 0x0008 */ f32 unk8; // speed
    /* 0x000C */ HuVecF trail[17][30]; // position history per object; row 15 = wall path nodes, row 16 = linked chain
    /* 0x17F4 */ s16 nodeList[17][30]; // node indices into trail[]
    /* 0x1BF0 */ s16 nodeCnt[17]; // [15] = wall path, [16] = chain
    /* 0x1C12 */ s16 unk1C12[15];
    /* 0x1C30 */ s16 unk1C30[15];
    /* 0x1C4E */ s16 unk1C4E[15];
    /* 0x1C6C */ s16 unk1C6C[15];
    /* 0x1C8A */ char pad1C8A[2];
    /* 0x1C8C */ HuVecF pos[23];
    /* 0x1DA0 */ HuVecF vel[23];
    /* 0x1EB4 */ HuVecF saveVel[15];
    /* 0x1F68 */ char pad1F68[0x60];
    /* 0x1FC8 */ f32 ang[15];
    /* 0x2004 */ s16 unk2004;
    /* 0x2006 */ s16 unk2006;
    /* 0x2008 */ s16 unk2008;
    /* 0x200A */ s16 unk200A;
    /* 0x200C */ s16 hold[15];
    /* 0x202A */ s16 unk202A[10];
    /* 0x203E */ s16 unk203E[10];
    /* 0x2052 */ s16 unk2052[10];
    /* 0x2066 */ s16 spawnState[15];
    /* 0x2084 */ s16 spawnFlag[15];
    /* 0x20A2 */ char pad20A2[2];
    /* 0x20A4 */ HuVecF spawn[15]; // x = start angle, y = radius, z = heading
    /* 0x2158 */ s16 spawnTimer[15];
    /* 0x2176 */ s16 unk2176;
    /* 0x2178 */ s16 unk2178;
    /* 0x217A */ s16 unk217A;
    /* 0x217C */ s16 unk217C;
    /* 0x217E */ s16 unk217E;
    /* 0x2180 */ s16 unk2180;
    /* 0x2182 */ char pad2182[0x36];
} M541Field; // size = 0x21B8

// lbl_1_bss_2614: 2 entries of 0x90 (one per player)
typedef struct M541Hud_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 sub;
    /* 0x04 */ s16 hitType;
    /* 0x06 */ char pad6[2];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ char padA[2];
    /* 0x0C */ char *hook;
    /* 0x10 */ s16 lock;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ f32 alpha;
    /* 0x18 */ u8 *colSave;
    /* 0x1C */ HuVecF pos;
    /* 0x28 */ HuVecF oldPos;
    /* 0x34 */ s16 input; // hit flag (2 = hit)
    /* 0x36 */ char pad36[2];
    /* 0x38 */ f32 rotY;
    /* 0x3C */ s16 active;
    /* 0x3E */ s16 level; // CPU level (0..3), only valid when active
    /* 0x40 */ s16 aiState;
    /* 0x42 */ char pad42[4];
    /* 0x46 */ s16 unk46; // CPU think timer
    /* 0x48 */ s16 rayObj; // object hit by the chosen ray
    /* 0x4A */ s16 chase; // CPU chase state
    /* 0x4C */ char pad4C[4];
    /* 0x50 */ HuVecF target; // CPU move target
    /* 0x5C */ f32 radius;
    /* 0x60 */ f32 velZ;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ s16 unk68;
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ s16 unk6C;
    /* 0x6E */ s16 rayIdx; // chosen ray index
    /* 0x70 */ f32 rayX;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 rayZ;
    /* 0x7C */ f32 rayDist;
    /* 0x80 */ s32 btn;
    /* 0x84 */ s32 btnDown;
    /* 0x88 */ s32 stkX;
    /* 0x8C */ s32 stkY;
} M541Hud; // size = 0x90 (more fields are named as the unit is decompiled)

// lbl_1_bss_2734 (0x8C bytes)
typedef struct M541Misc_s {
    /* 0x00 */ s16 phase;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ char padC[0x14];
    /* 0x20 */ s16 winner; // 0 = none, else (loser ^ 1) | (loser * 2)
    /* 0x22 */ char pad22[2];
    /* 0x24 */ MGTIMER *timer;
    /* 0x28 */ char pad28[4];
    /* 0x2C */ HuVecF p0;
    /* 0x38 */ HuVecF p1;
    /* 0x44 */ HuVecF v0;
    /* 0x50 */ HuVecF v1;
    /* 0x5C */ s16 cnt;
    /* 0x5E */ char pad5E[2];
    /* 0x60 */ f32 grav;
    /* 0x64 */ char pad64[4];
    /* 0x68 */ s32 bgmStream;
    /* 0x6C */ s32 jingleStream;
    /* 0x70 */ char pad70[4];
    /* 0x74 */ s32 sndId[4];
    /* 0x84 */ s16 sndState[4]; // -1 = free
} M541Misc; // size = 0x8C

// Camera record (lbl_1_bss_1C points to 4 of these, 0x50 bytes each; allocated in ObjectSetup)
typedef struct M541Cam_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF rot;
    /* 0x1C */ HuVecF center;
    /* 0x28 */ HuVecF up;
    /* 0x34 */ f32 zoom;
    /* 0x38 */ f32 aspect;
    /* 0x3C */ f32 vp[4];
    /* 0x4C */ f32 fov;
} M541Cam; // size = 0x50

extern M541Actors lbl_1_bss_0;
#ifdef TARGET_PC
extern M541Obj lbl_1_bss_20[23];
#else
extern M541Obj lbl_1_bss_20[15];
#endif
extern M541Game lbl_1_bss_2F0;
extern M541Field lbl_1_bss_45C;
extern M541Hud lbl_1_bss_2614[2];
extern M541Misc lbl_1_bss_2734;
extern M541Work lbl_1_bss_33B0;
extern M541Mdl lbl_1_bss_27E0[];
extern s16 lbl_1_bss_27C0[2][8];
extern M541Cam *lbl_1_bss_1C;
// lbl_1_bss_14 is the shadow camera record (M541Shadow, 0x50 bytes) and lbl_1_bss_18 the light record
// (M541Light, 0x3C bytes); both types are in include/REL/m541Dll/m541.h. Kept void* here to avoid a dependency.
extern void *lbl_1_bss_14;
extern void *lbl_1_bss_18;
extern HUPROCESS *lbl_1_bss_3698;
extern M541Work *lbl_1_bss_3730; // = &lbl_1_bss_33B0 (set by fn_1_2AD4)
extern M541Work *lbl_1_bss_3738; // = &lbl_1_bss_33B0 (set by fn_1_19AB0)

extern s32 lbl_1_data_1C8[];

// functions of m541.c / stage.c used by game.c
void fn_1_91C(s16 camNo);
void fn_1_10C4(void);
void fn_1_14C4(void);
s32 fn_1_1850(f32 *val, f32 frames, f32 from, f32 to);
MGTIMER *fn_1_1970(s32 type, s32 sec, s32 sec2, f32 x, f32 y);
void fn_1_19E4(MGTIMER *timer);
BOOL fn_1_1A10(MGTIMER *timer);
void fn_1_1A38(MGTIMER *timer);
void fn_1_2280(s16 playerNo);
s32 fn_1_2378(s16 playerNo, f32 fac);
void fn_1_24E8(s16 playerNo);
void fn_1_25E4(void);
void fn_1_2614(void);
void fn_1_2644(s16 stream, s16 frames);
void fn_1_26AC(s16 stream);
void fn_1_270C(s16 snd);
void fn_1_27C8(s16 snd, s16 vol, s16 pan);
void fn_1_2894(s16 snd, s16 pan);
void fn_1_2924(s16 snd);
void fn_1_29EC(s16 snd);
void fn_1_2AB4(void);
void fn_1_1A16C(void);

#define M541_DEG2RAD(x) ((3.141592653589793 * (x)) / 180.0)
#define M541_RAD2DEG(x) (180.0 * ((x) / 3.141592653589793))

#endif

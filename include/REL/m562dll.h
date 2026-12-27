#ifndef _M562DLL_H
#define _M562DLL_H

#include "dolphin.h"
#include "game/mg/timer.h"
#include "game/sprite.h"

struct M562Work_s;

// Player gauge (sprite.c), size 0x30; embedded in M562Work at 0x221C and 0x224C
typedef struct M562Gauge_s {
    /* 0x00 */ struct M562Work_s *work;
    /* 0x04 */ s32 show;
    /* 0x08 */ s32 shown;
    /* 0x0C */ s16 grpId;
    /* 0x0E */ s16 baseSpr;
    /* 0x10 */ ANIMDATA *baseAnim;
    /* 0x14 */ s16 iconSpr[10];
    /* 0x28 */ ANIMDATA *iconAnim;
    /* 0x2C */ s16 target;
    /* 0x2E */ s16 value;
} M562Gauge;

// Camera controller (camera.c), size 0x9C; two of them in M562Work (0x1BC and 0x258)
typedef struct M562Camera_s {
    /* 0x00 */ struct M562Work_s *work;
    /* 0x04 */ s32 camNo;        // Hu3D camera bit
    /* 0x08 */ u16 step;         // sub-step inside a camera mode
    /* 0x0A */ u16 mode;         // 0 follow, 1 look-at slerp, 2/3 player-tracking
    /* 0x0C */ u16 modeOld;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ Vec posGoal;
    /* 0x1C */ Vec lookGoal;
    /* 0x28 */ Vec dirGoal;
    /* 0x34 */ Vec pos;
    /* 0x40 */ Vec look;
    /* 0x4C */ Vec dir;
    /* 0x58 */ Vec posOfs;
    /* 0x64 */ Vec lookOfs;
    /* 0x70 */ Vec up;
    /* 0x7C */ float rate;
    /* 0x80 */ float slerpRate;
    /* 0x84 */ u16 shakeAxis;
    /* 0x86 */ char unk86[2];
    /* 0x88 */ s32 shakeTime;
    /* 0x8C */ float shakeAmp;
    /* 0x90 */ float shakeDecay;
    /* 0x94 */ float shakeSpeed;
    /* 0x98 */ float shakePhase;
} M562Camera;

// Player (player.c), size 0x138, at M562Work+0x28
typedef struct M562Player_s {
    /* 0x000 */ char unk0[4];
    /* 0x004 */ s16 unk4;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ char unk8[4];
    /* 0x00C */ s32 unkC;
    /* 0x010 */ char unk10[4];
    /* 0x014 */ s16 unk14;       // player/pad index
    /* 0x016 */ char unk16[2];
    /* 0x018 */ s32 unk18;
    /* 0x01C */ char unk1C[8];
    /* 0x024 */ s16 unk24;       // model id
    /* 0x026 */ char unk26[0x62];
    /* 0x088 */ s32 unk88;
    /* 0x08C */ s16 unk8C;
    /* 0x08E */ char unk8E[2];
    /* 0x090 */ float unk90;
    /* 0x094 */ float unk94;
    /* 0x098 */ char unk98[2];
    /* 0x09A */ s16 unk9A;
    /* 0x09C */ s32 unk9C;
    /* 0x0A0 */ Vec pos;
    /* 0x0AC */ char unkAC[4];
    /* 0x0B0 */ float unkB0;
    /* 0x0B4 */ char unkB4[0x10];
    /* 0x0C4 */ float unkC4;
    /* 0x0C8 */ char unkC8[0x6C];
    /* 0x134 */ void *unk134;    // object the player carries (sun bomb)
} M562Player;

// Background / cage scenery (back.c), size 0x5C, at M562Work+0x160
typedef struct M562Back_s {
    /* 0x00 */ struct M562Work_s *work;
    /* 0x04 */ char unk4[8];
    /* 0x0C */ s16 mdlC;
    /* 0x0E */ s16 mdlE;
    /* 0x10 */ s16 mdl10;
    /* 0x12 */ s16 mdl12;        // left cage door
    /* 0x14 */ s16 mdl14;        // right cage door
    /* 0x16 */ s16 mot16;
    /* 0x18 */ s16 mot18;
    /* 0x1A */ s16 mdl1A;
    /* 0x1C */ s16 mdl1C;
    /* 0x1E */ s16 mot1E;
    /* 0x20 */ s16 mdl20;
    /* 0x22 */ s16 mot22;
    /* 0x24 */ s32 unk24;        // read via work+0x184 by the water-warp material hook
    /* 0x28 */ s32 unk28;        // read via work+0x188
    /* 0x2C */ s32 bobTime;
    /* 0x30 */ s32 unk30;        // nonzero: bobTime advances
    /* 0x34 */ float unk34;      // x of the floating emblem (pos 0x34..0x3C)
    /* 0x38 */ float unk38;      // y
    /* 0x3C */ float unk3C;      // z
    /* 0x40 */ s16 mdl40;        // sun
    /* 0x42 */ s16 mot42;
    /* 0x44 */ s16 mdl44;
    /* 0x46 */ s16 mdl46;
    /* 0x48 */ s16 mot48;
    /* 0x4A */ s16 mot4A;
    /* 0x4C */ s16 state4C;
    /* 0x4E */ s16 state4E;
    /* 0x50 */ s16 wait50;
    /* 0x52 */ s16 wait52;
    /* 0x54 */ float flareScale;
    /* 0x58 */ s16 flareWait;
    /* 0x5A */ char unk5A[2];
} M562Back;

// Light controller (light.c), size 0x18, at M562Work+0x2F4
typedef struct M562Light_s {
    /* 0x00 */ struct M562Work_s *work;
    /* 0x04 */ s16 gLightA;      // main directional light
    /* 0x06 */ s16 gLightB;      // spot light
    /* 0x08 */ s32 spotOnModel;  // 1 while the spot light is a local light on the stage model
    /* 0x0C */ Vec amb;
} M562Light;

struct M562Tile_s;

// Sub-part of M562Koopa at +0xB8, size 0x3F8
typedef struct M562KoopaPart_s {
    /* 0x00 */ u32 active;
    /* 0x04 */ char unk4[0x1C];
    /* 0x20 */ s16 mdl20;
    /* 0x22 */ char unk22[0x1E];
    /* 0x40 */ float rotY;
    /* 0x44 */ char unk44[0x3B4];
} M562KoopaPart;

// Koopa (koopa.c), size 0x4B0, at M562Work+0x30C
typedef struct M562Koopa_s {
    /* 0x000 */ char unk0[4];
    /* 0x004 */ u16 unk4;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ char unk8[0xC];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ char unk18[4];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s16 mdl20;
    /* 0x022 */ s16 mot[15];       // motion ids, indexed by unk4A / unk48
    /* 0x040 */ float rotY;
    /* 0x044 */ float rotGoal;
    /* 0x048 */ s16 unk48;
    /* 0x04A */ s16 unk4A;
    /* 0x04C */ s32 unk4C;
    /* 0x050 */ s16 unk50;
    /* 0x052 */ s16 unk52;
    /* 0x054 */ Vec pos;
    /* 0x060 */ char unk60[4];
    /* 0x064 */ float unk64;
    /* 0x068 */ char unk68[0x10];
    /* 0x078 */ float speed;
    /* 0x07C */ char unk7C[0x34];
    /* 0x0B0 */ struct M562Tile_s *tile;  // tile Koopa stands on
    /* 0x0B4 */ char unkB4[4];
    /* 0x0B8 */ M562KoopaPart part;
} M562Koopa;

// One floor tile of the stage, size 0x48
typedef struct M562Tile_s {
    /* 0x00 */ struct M562Stage_s *stage;
    /* 0x04 */ u16 state;        // 10 = starts falling, 20 = fallen, 0..2 = floor kind
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s16 mdl;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ s16 gridX;
    /* 0x0E */ s16 gridZ;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec rotSpeed;
    /* 0x34 */ s32 change;       // request to swap the tile model
    /* 0x38 */ float fallSpeed;
    /* 0x3C */ Vec vel;
} M562Tile;

// Stage tiles (stage.c), at M562Work+0x227C, size 0x5DC
typedef struct M562Stage_s {
    /* 0x000 */ struct M562Work_s *work;
    /* 0x004 */ u16 mode;
    /* 0x006 */ char unk6[2];
    /* 0x008 */ M562Tile tile[20];
    /* 0x5A8 */ s16 mdl5A8;
    /* 0x5AA */ s16 mdl5AA;
    /* 0x5AC */ s16 mdl5AC;
    /* 0x5AE */ s16 mdl5AE;
    /* 0x5B0 */ s16 mdl5B0;
    /* 0x5B2 */ s16 mot5B2;
    /* 0x5B4 */ s16 mdl5B4;
    /* 0x5B6 */ s16 mdl5B6;
    /* 0x5B8 */ s16 mot5B8;
    /* 0x5BA */ char unk5BA[2];
    /* 0x5BC */ s32 play5BC;
    /* 0x5C0 */ s16 mdl5C0;
    /* 0x5C2 */ s16 mot5C2;
    /* 0x5C4 */ s32 play5C4;
    /* 0x5C8 */ s16 shake;
    /* 0x5CA */ char unk5CA[2];
    /* 0x5CC */ Vec shakePos;
    /* 0x5D8 */ s32 shakeSnd;
} M562Stage;

// Fire ring (firering.c), size 0xD0, at M562Work+0x7BC
typedef struct M562FireElem_s {
    /* 0x00 */ char unk0[0x1C];
    /* 0x1C */ Vec pos;
    /* 0x28 */ char unk28[0xC];
} M562FireElem;

typedef struct M562FireRing_s {
    /* 0x00 */ char unk0[0x10];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ M562FireElem elem[3];
    /* 0xB4 */ char unkB4[0x18];
    /* 0xCC */ s32 unkCC;
} M562FireRing;

// Mini Mechakoopa swarm (mini_mechakoopa.c), size 0x68C, at M562Work+0x1B90
typedef struct M562MechaBolt_s {
    /* 0x00 */ struct M562Mecha_s *mecha;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 mdl6;
    /* 0x08 */ s16 mdl8;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ s32 active;
    /* 0x10 */ float angle;
    /* 0x14 */ Vec start;
    /* 0x20 */ Vec pos;
    /* 0x2C */ s32 flip;
} M562MechaBolt;

typedef struct M562Mecha_s {
    /* 0x000 */ struct M562Work_s *work;
    /* 0x004 */ s32 enable;
    /* 0x008 */ s32 running;
    /* 0x00C */ M562MechaBolt bolt[34];
    /* 0x66C */ s16 mdlA;
    /* 0x66E */ s16 mdlB;
    /* 0x670 */ s16 motA;
    /* 0x672 */ s16 motB;
    /* 0x674 */ s16 count;
    /* 0x676 */ s16 light;
    /* 0x678 */ float yaw;
    /* 0x67C */ Vec soundPos;
    /* 0x688 */ s32 snd;
} M562Mecha;

// Main work area of the Bowser boss minigame, allocated in fn_1_E8 (m562.c),
// pointed to by lbl_1_bss_0, size 0x28B4. Fields are added as units are decompiled;
// regions not yet understood are char arrays with exact offsets.
typedef struct M562Work_s {
    /* 0x0000 */ void *objman;
    /* 0x0004 */ char unk4[4];
    /* 0x0008 */ s32 frameCnt;
    /* 0x000C */ u16 mode;       // sequence mode id, set by every MgSeq hook
    /* 0x000E */ u16 stage;      // 1..4, current boss stage
    /* 0x0010 */ u16 unk10;
    /* 0x0012 */ u16 unk12;       // stage index
    /* 0x0014 */ s32 unk14;
    /* 0x0018 */ char unk18[4];
    /* 0x001C */ s32 unk1C;
    /* 0x0020 */ s16 dif;
    /* 0x0022 */ s16 unk22;
    /* 0x0024 */ MGTIMER *timer;
    /* 0x0028 */ M562Player player;
    /* 0x0160 */ M562Back back;               // back.c, fn_1_3808
    /* 0x01BC */ M562Camera camera[2];       // camera.c, 0x1BC and 0x258
    /* 0x02F4 */ M562Light light;             // light.c, fn_1_2253C
    /* 0x030C */ M562Koopa koopa;             // koopa.c, fn_1_B2E0
    /* 0x07BC */ char firering[0xD0];        // firering.c, fn_1_18E88; view as M562FireRing        // firering.c, fn_1_18E88
    /* 0x088C */ char fire[0x1304];          // fire.c, fn_1_13CFC
    /* 0x1B90 */ char mecha[0x68C];          // mini_mechakoopa.c, fn_1_177EC
    /* 0x221C */ M562Gauge gauge[2];
    /* 0x227C */ M562Stage stageTiles;
    /* 0x2858 */ char unk2858[0xC];          // main.c, fn_1_10A4
    /* 0x2864 */ void *texBuf;
    /* 0x2868 */ ANIMDATA *anim;
    /* 0x286C */ char unk286C[0x34];
    /* 0x28A0 */ s32 unk28A0;
    /* 0x28A4 */ s16 winId;
    /* 0x28A6 */ char unk28A6[2];
    /* 0x28A8 */ s32 bgmStream;
    /* 0x28AC */ s32 unk28AC;
    /* 0x28B0 */ s32 unk28B0;
} M562Work;

extern M562Work *lbl_1_bss_0;

// light.c
void fn_1_2253C(M562Light *light, M562Work *work);
void fn_1_22620(M562Light *light);
void fn_1_22694(M562Light *light, s16 stage, float t);
void fn_1_23CB8(M562Work *work, Vec *amb);

// camera.c
void fn_1_20CE0(M562Camera *cam, s32 camNo, s32 arg2, M562Work *work);
void fn_1_2102C(M562Camera *cam);
void fn_1_2105C(M562Camera *cam);
void fn_1_21B68(M562Camera *cam, u16 axis, s32 time, float amp, float decay, float speed);
void fn_1_21BA8(M562Camera *cam);


// m562.c: audio wrappers
s32 fn_1_814(s32 seNo);
void fn_1_83C(s32 seNo);
void fn_1_864(s32 seNo, s32 speed);
void fn_1_894(s32 seNo, s16 pan);
void fn_1_8C4(Vec *pos, Vec *heading, float sndDist, float sndSpeed);
void fn_1_904(Vec *pos, Vec *heading);
s32 fn_1_934(s32 seId, Vec *pos);
void fn_1_964(s32 seNo, Vec *pos);
s32 fn_1_994(s16 streamId);
void fn_1_9BC(s32 streamNo, u8 vol, u32 speed);
void fn_1_9F4(s32 streamNo, s32 speed);
void fn_1_A24(void);
s32 fn_1_A44(s16 streamId);
s32 fn_1_A6C(s16 streamId);
s32 fn_1_A94(s16 streamId, s16 chanNo);

// evt_winner.c
s32 fn_1_2C118(M562Work *work);
s32 fn_1_2C648(M562Work *work);
s32 fn_1_2CB80(Vec *a, Vec *p0, Vec *p1, float *dist);

#endif

#ifndef _REL_SD00DLL_H
#define _REL_SD00DLL_H

// Super Duel Mode battle (sd00dll). Header owner: the util/math/flag/hook/sd00 worker.
// Shared structs/prototypes for all units of the module.

#include "dolphin.h"
#include "game/hu3d.h"

// ---- machine.c data ----
// sdMachineTireTbl entry, size 0x38 (11 entries in the original)
typedef struct SdMachineTire_s {
    /* 0x00 */ s32 dataNum[4];
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ float hookOfs;
    /* 0x20 */ float hookOfs2;
    /* 0x24 */ float unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
    /* 0x30 */ float unk30;
    /* 0x34 */ u32 flags; // low nibble = tire layout type
} SdMachineTire;

extern SdMachineTire sdMachineTireTbl[];
extern const char *sdMachineHookTbl[];

// ---- machine types (merged from machine.h) ----
typedef struct SdMachine_s SdMachine;
typedef struct SdBullet_s SdBullet;
typedef struct SdGunMount_s SdGunMount;

// sdBulletParam entry, size 0x54 (13 entries)
typedef struct SdBulletParam_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ float unkC;
    /* 0x10 */ float unk10;
    /* 0x14 */ float unk14;
    /* 0x18 */ float unk18;
    /* 0x1C */ float unk1C;
    /* 0x20 */ float unk20;
    /* 0x24 */ s32 particleCnt[12];
} SdBulletParam;

// sdMachineBodyTbl entry, size 0x1C (11 entries)
typedef struct SdMachineBody_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ float unk10;
    /* 0x14 */ float unk14;
    /* 0x18 */ s32 unk18;
} SdMachineBody;

// sdMachineGunTbl entry, size 0x1C (13 entries)
typedef struct SdMachineGun_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 bulletDataNum;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} SdMachineGun;

// lbl_1_data_DB4 entry, size 0x14 (11 entries)
typedef struct SdMachineArmor_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} SdMachineArmor;

typedef struct SdMachineHook_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Vec pos;
} SdMachineHook; // size 0x10

struct SdBullet_s { // size 0x140
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ u8 pad8[0xC];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ u8 pad1C[0xC];
    /* 0x028 */ s16 model;
    /* 0x02A */ s16 shadow;
    /* 0x02C */ s16 hookModel;
    /* 0x02E */ s16 motionA;
    /* 0x030 */ s16 motionB;
    /* 0x034 */ s32 particleOfs[12];
    /* 0x064 */ float unk64;
    /* 0x068 */ SdBulletParam *param;
    /* 0x06C */ Mtx mtx;
    /* 0x09C */ u8 pad9C[0x30];
    /* 0x0CC */ Vec pos;
    /* 0x0D8 */ Vec prev;
    /* 0x0E4 */ Vec rot;
    /* 0x0F0 */ u8 padF0[0xC];
    /* 0x0FC */ float unkFC;
    /* 0x100 */ u8 pad100[4];
    /* 0x104 */ Vec target0;
    /* 0x110 */ Vec target1;
    /* 0x11C */ float speed;
    /* 0x120 */ float unk120;
    /* 0x124 */ float unk124;
    /* 0x128 */ SdMachine *owner;
    /* 0x12C */ SdGunMount *mount;
    /* 0x130 */ u8 pad130[0x10];
};

struct SdGunMount_s { // size 0x44
    /* 0x00 */ s32 cooldown;
    /* 0x04 */ Mtx mtx;
    /* 0x34 */ SdBullet *cur;
    /* 0x38 */ SdBullet *bullet;
    /* 0x3C */ u8 color[4];
    /* 0x40 */ u8 pad40[4];
};

typedef struct SdCom_s { // size 0x90, at SdMachine + 0x2AC (CPU player work)
    /* 0x00 */ s32 turnDir;
    /* 0x04 */ s32 turnTimer;
    /* 0x08 */ s32 turnWait;
    /* 0x0C */ float stick;
    /* 0x10 */ u8 pad10[0x20];
    /* 0x30 */ s32 avoid;
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 mode;
    /* 0x3C */ s32 cpuType;
    /* 0x40 */ s32 level;
    /* 0x44 */ float stickX;
    /* 0x48 */ u8 pad48[4];
    /* 0x4C */ float stickY;
    /* 0x50 */ Vec objPos;
    /* 0x5C */ Vec randPos;
    /* 0x68 */ u8 pad68[0x1C];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 pad88[8];
} SdCom;

struct SdMachine_s { // size 0x3F8
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ u8 pad8[0x20];
    /* 0x028 */ s32 state;
    /* 0x02C */ u8 pad2C[0x64];
    /* 0x090 */ s32 unk90;
    /* 0x094 */ u8 pad94[4];
    /* 0x098 */ Mtx mtx;
    /* 0x0C8 */ Vec pos;
    /* 0x0D4 */ u8 padD4[0x10];
    /* 0x0E4 */ s32 hp;
    /* 0x0E8 */ u8 padE8[0x78];
    /* 0x160 */ Vec vel;
    /* 0x16C */ u8 pad16C[4];
    /* 0x170 */ float unk170[4];
    /* 0x180 */ u8 pad180[0x80];
    /* 0x200 */ s32 gunNum;
    /* 0x204 */ s32 bulletNum;
    /* 0x208 */ s32 hookNum;
    /* 0x20C */ s32 unk20C;
    /* 0x210 */ s32 unk210;
    /* 0x214 */ u8 pad214[0x74];
    /* 0x288 */ s32 unk288;
    /* 0x28C */ s32 unk28C;
    /* 0x290 */ u8 pad290[4];
    /* 0x294 */ HSFOBJECT *tireObj[4];
    /* 0x2A4 */ SdMachine *enemy;
    /* 0x2A8 */ SdGunMount *mount;
    /* 0x2AC */ SdCom com;
    /* 0x33C */ SdMachineHook *hookP;
    /* 0x340 */ s32 *fxP;
    /* 0x344 */ s32 side;
    /* 0x348 */ s32 padNo;
    /* 0x34C */ s32 charNo;
    /* 0x350 */ u8 pad350[4];
    /* 0x354 */ float unk354;
    /* 0x358 */ float unk358;
    /* 0x35C */ float unk35C;
    /* 0x360 */ float unk360;
    /* 0x364 */ float unk364;
    /* 0x368 */ s32 unk368;
    /* 0x36C */ Vec tirePos[4];
    /* 0x39C */ s32 unk39C;
    /* 0x3A0 */ s16 tireMdl[4];
    /* 0x3A8 */ s16 bodyMdl;
    /* 0x3AA */ s16 gunMdl;
    /* 0x3AC */ s16 unk3AC;
    /* 0x3AE */ s16 charMdl;
    /* 0x3B0 */ u8 pad3B0[4];
    /* 0x3B4 */ s16 shadowMdl;
    /* 0x3B6 */ u8 pad3B6[2];
    /* 0x3B8 */ s32 tireNo;
    /* 0x3BC */ s32 bodyNo;
    /* 0x3C0 */ s32 armorNo;
    /* 0x3C4 */ s32 gunNo;
    /* 0x3C8 */ s32 param[5];
    /* 0x3DC */ s32 engineSe;
    /* 0x3E0 */ s32 slideSe;
    /* 0x3E4 */ u8 pad3E4[0xC];
    /* 0x3F0 */ s32 unk3F0;
    /* 0x3F4 */ s32 gunSe;
};

typedef struct SdImpact_s { // size 0x20
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 timer;
    /* 0x04 */ s32 seId[2];
    /* 0x0C */ s16 delay[2];
    /* 0x10 */ s16 pan[2];
    /* 0x14 */ s16 vol[2];
    /* 0x18 */ s32 vibrate;
    /* 0x1C */ u8 pad1C[4];
} SdImpact;

typedef struct SdSprWork_s { // at sys + 0xAA0
    /* 0x00 */ s32 frame;
    /* 0x04 */ s16 hpSpr[2][8];
    /* 0x24 */ s16 mapSpr;
    /* 0x26 */ s16 posSpr[2];
    /* 0x2A */ u8 pad2A[0x12];
    /* 0x3C */ s16 *bulletSpr[2];
    /* 0x44 */ u8 pad44[2];
    /* 0x46 */ s16 hitSpr[2][3];
    /* 0x52 */ s16 hitHpSpr[2][8][3];
    /* 0xB2 */ s16 centerSpr;
    /* 0xB4 */ s16 flagSpr;
    /* 0xB6 */ s16 rabbitSpr;
    /* 0xB8 */ s32 hidden;
    /* 0xBC */ u8 padBC[8];
} SdSprWork;

typedef struct SdBoxObj_s {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec pos;
    /* 0x10 */ u8 pad10[0x18];
    /* 0x28 */ s32 priority;
} SdBoxObj;

typedef struct SdBox_s { // size 0x70
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 type;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[0xA];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ Vec pos;
    /* 0x34 */ float radius;
    /* 0x38 */ u8 pad38[0x24];
    /* 0x5C */ s32 active;
    /* 0x60 */ u8 pad60[4];
    /* 0x64 */ SdBoxObj *obj;
    /* 0x68 */ u8 pad68[8];
} SdBox;

typedef struct SdSys_s {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 comLevel;
    /* 0x040 */ u8 pad40[8];
    /* 0x048 */ s32 mode;
    /* 0x04C */ u8 pad4C[0x84];
    /* 0x0D0 */ union {
        struct {
            float vibe; // SdImpactUpdate writes sys + 0xD0 + i * 0x88
            u8 pad4[0x84];
        } cam[2];
        struct {
            u8 padEff[0x9C];
            /* 0x16C */ ANIMDATA *effAnim[12];
            /* 0x19C */ s16 effMdl[12];
            /* 0x1B4 */ s32 effCnt[12];
        };
    };
    /* 0x1E4 */ s16 impactMdl;
    /* 0x1E6 */ s16 mdl1E6;
    /* 0x1E8 */ s16 mdl1E8;
    /* 0x1EA */ s16 mdl1EA;
    /* 0x1EC */ s16 shadowMdl;
    /* 0x1EE */ s16 bulletHook;
    /* 0x1F0 */ s32 stage;
    /* 0x1F4 */ u8 pad1F4[0x50];
    /* 0x244 */ SdMachine machine[2];
    /* 0xA34 */ Vec basePos[5];
    /* 0xA70 */ u8 padA70[0x30];
    /* 0xAA0 */ SdSprWork spr;
    /* 0xB64 */ SdBox *box;
    /* 0xB68 */ u8 padB68[0xB0];
    /* 0xC18 */ SdImpact impact[30];
    /* 0xFD8 */ u8 padFD8[0x10];
    /* 0xFE8 */ s32 unkFE8;
} SdSys;

extern SdSys *sys;

// ---- hook.c ----
float SdMachineHookSet(s32 machineType, s16 modelId, s16 *tireMdl, s16 mdl3, s16 mdl4);

// ---- math.c ----
void MathMtxRotGet(Mtx mtx, Vec *rot);
void MathMtxRotSet(Vec *rot, Vec *dst, Mtx outMtx);
void MathPlaneRotMtxGet(Vec *dir, Vec *up, Mtx dst, float angle);
// Vec parameters are passed by value (callee gets pointer to caller's copy)
Vec *MathVecInterpolate(Vec *dst, Vec a, Vec b, float f1, float f2);
void MathVecInterpolate2(Vec *dst, Vec a, Vec b, Vec c, float f1, float f2);
void LightColorSet(s16 modelId, s32 matNo, u8 r, u8 g, u8 b);
float MathLerp(s32 type, float t);
void MathRotVecMulti(Vec *rot, s32 num, Vec *src, Vec *dst);
void MathMultVecMulti(Mtx mtx, s32 num, Vec *src, Vec *dst);

// ---- flag.c ----
void SdFlagInit(void);
void SdFlagUpdate(void);
void SdFlagClose(void);
void SdFlagRotUpdate(void);
void SdFlagPosGet(Vec *dst);
s32 SdFlagCheck(void);
s32 SdFlagDispTimerGet(s32 side);
void SdFlagSprDispOff(void);

// ---- rabbit.c ----
// TODO(shared header): signature taken from the call sites in sd00.c
s32 SdRabbitDispTimerGet(s32 side);

// ---- util.c ----
void SdRandomPosGet(Vec *dst, s32 mode, Vec *base, Vec *dir, float max, float min);
void SdModelGlowSet(s16 modelId);
void SdScreenPosGet(Vec *pos, s16 camBits, Vec *out);

// ---- functions of other units used by flag.c (Vec parameters are by value) ----
// TODO(shared header): signatures taken from the call sites in flag.c
float SdStageDistCalc(Vec pos);
float SdStageRadiusCalc(void);
float SdStageEdgeDistGet(Vec pos);
s32 SdStageBaseObjHitCheck(Vec pos, float radius);
void SdStageRandomPosGet(Vec *out, float ofs);
void SdVibrate(s32 side, s32 type, s32 power);
s32 SdMachineDamage(SdMachine *m, Vec dir, s32 dmg);
s32 SdStageObjHitCheck2(Vec pos, float radius, s32 type);
void SdPlayerSoundPlay(SdMachine *m, s32 idx);
void SdSprScissorUpdate(s16 spr, s32 side);

#endif

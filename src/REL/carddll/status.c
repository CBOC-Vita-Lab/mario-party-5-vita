#pragma inline_max_total_size(200000)
#include "game/audio.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
#define Hu3D2Dto3D Hu3D2Dto3D__proto
#include "game/hu3d.h"
#include "game/hsfex.h"
#undef Hu3D2Dto3D
int Hu3D2Dto3D(); // K&R: Vec arguments are passed by value (copied to a stack temp)
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/memory.h"
#include "math.h"
#include "string.h"
#include "REL/carddll.h"

// Single effect model slot (effect pool entry, size 0x18)
typedef struct CardFxObj_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 light;
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 time;
    /* 0x0C */ Vec pos;
} CARDFXOBJ;

// Effect pool description (data_8D8, size 0x10)
typedef struct CardFxDef_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 motType; // 1: model motion, 0: shape motion
    /* 0x08 */ s32 autoKill;
    /* 0x0C */ CARDFXOBJ *objs;
} CARDFXDEF;

// Scene work of the "card use" sequence (lbl_1_bss_21D8, size 0xAC)
typedef struct CardUseFx_s {
    /* 0x00 */ s16 model[2];
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 fxId;
    /* 0x0C */ f32 baseY;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec fxPos[2];
    /* 0x40 */ f32 rotY;
    /* 0x44 */ f32 scale;
    /* 0x48 */ f32 scaleBase;
    /* 0x4C */ s32 type;
    /* 0x50 */ s32 kind;
    /* 0x54 */ s32 phase;
    /* 0x58 */ Vec startPos[2];
    /* 0x70 */ Vec scrPos[2];
    /* 0x88 */ Vec target;
    /* 0x94 */ Vec camPos;
    /* 0xA0 */ Vec camTarget;
} CARDUSEFX;

// Dice work. Lives at offset 0x10 of an element of lbl_1_bss_2034 (stride 0x7C).
// NOTE: fields reach past the 0x7C stride (offset 0x78 -> abs 0x88): the original overlaps elements.
typedef struct CardDice_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 model2;
    /* 0x04 */ s16 model3;
    /* 0x06 */ s16 model4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 light;
    /* 0x0C */ s32 state;
    /* 0x10 */ s32 time;
    /* 0x14 */ s32 limit;
    /* 0x18 */ Vec posA;
    /* 0x24 */ Vec posB;
    /* 0x30 */ Vec scrA; // screen/3D position used by the effect helpers
    /* 0x3C */ Vec scrB;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ s32 cnt[3];
    /* 0x58 */ Vec rot;
    /* 0x64 */ Vec holdPos;
    /* 0x70 */ f32 rotZ;
    /* 0x74 */ f32 scale;
    /* 0x78 */ s32 face;
} CARDDICE;

// Work area lbl_1_bss_2034 (size 0x1A4)
typedef struct CardStatBss_s {
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ char dice[0x174]; // 3 x CARDDICE (see CARDDICE_OF)
    /* 0x184 */ s16 spr;
    /* 0x186 */ s16 pad186;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ Vec unk194;
    /* 0x1A0 */ f32 unk1A0;
} CARDSTATBSS;

#define CARDDICE_OF(i) ((CARDDICE *)((u8 *)&lbl_1_bss_2034 + (i) * 0x7C + 0x10))

// Work area lbl_1_bss_1848 (size 0x94): "move a stat card" sequence
typedef struct CardStat1848_s {
    /* 0x00 */ s16 model[3];
    /* 0x06 */ s16 model2[3];
    /* 0x0C */ s16 motion[4];
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec camPos;
    /* 0x2C */ char unk2C[0x20];
    /* 0x4C */ s32 timer;
    /* 0x50 */ f32 scale;
    /* 0x54 */ Vec rot;
    /* 0x60 */ Vec pos2;
    /* 0x6C */ Vec dir;
    /* 0x78 */ s16 light[3];
    /* 0x7E */ s16 pad7E;
    /* 0x80 */ Vec hold;
    /* 0x8C */ s32 kind;
    /* 0x90 */ s32 target;
} CARDSTAT1848;

// Camera position/target pair (lbl_1_data_A78)
typedef struct CardCamPos_s {
    Vec pos;
    Vec target;
} CARDCAMPOS;

// Work area lbl_1_bss_18DC (size 0x68): "stat bonus" camera sequence
typedef struct CardStat18DC_s {
    /* 0x00 */ s16 model[3];
    /* 0x06 */ s16 model2[3];
    /* 0x0C */ s16 motion[6];
    /* 0x18 */ s16 light;
    /* 0x1A */ s16 light2;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec pos2;
    /* 0x34 */ Vec camPos;
    /* 0x40 */ Vec camTarget;
    /* 0x4C */ s32 state;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 timer;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ f32 dist;
} CARDSTAT18DC;

// Window/message work (lbl_1_bss_12A8, size 0x54)
typedef struct CardStatWin_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 speed;
    /* 0x08 */ u32 insert[8];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 winId;
    /* 0x48 */ ANIMDATA *anim;
    /* 0x4C */ s16 sprId;
    /* 0x50 */ s32 unk50;
} CARDSTATWIN;

// Movement/easing work (lbl_1_bss_12FC, element size 0x28)
typedef struct CardStatMove_s {
    /* 0x00 */ s32 time;
    /* 0x04 */ Vec start;
    /* 0x10 */ Vec end;
    /* 0x1C */ s32 frames;
    /* 0x20 */ f32 amp;
    /* 0x24 */ s32 flags;
} CARDSTATMOVE;

// Water/reflection effect work (lbl_1_bss_1944, size 0x30)
typedef struct CardStatWater_s {
    /* 0x00 */ void *buf;
    /* 0x04 */ ANIMDATA *tex[2];
    /* 0x0C */ f32 scroll;
    /* 0x10 */ f32 scrollSpeed;
    /* 0x14 */ Vec ind0;
    /* 0x20 */ Vec ind1;
    /* 0x2C */ GXColor color;
} CARDSTATWATER;

// Ending-pose work (lbl_1_bss_17AC, size 0x9C)
typedef struct CardStat17AC_s {
    /* 0x00 */ s16 model[5];
    /* 0x0A */ s16 pad0A[3];
    /* 0x10 */ s16 motion[10];
    /* 0x24 */ s16 lightL[2];
    /* 0x28 */ s16 light[2];
    /* 0x2C */ s16 spr;
    /* 0x2E */ s16 fx[3];
    /* 0x34 */ Vec pos;
    /* 0x40 */ Vec rel;
    /* 0x4C */ Vec holdPos;
    /* 0x58 */ Vec camPos;
    /* 0x64 */ Vec camTarget;
    /* 0x70 */ s32 phase;
    /* 0x74 */ s32 state;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 alpha;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ char pad8C[4];
    /* 0x90 */ f32 angle;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ u8 col;
    /* 0x99 */ char pad99[3];
} CARDSTAT17AC;

// Converts a screen-space point to world space (the source builds the Vec literal, copies it to a stack temp, then calls)
#define CARD_VEC_SET(X, Y, Z)    \
    do {                         \
        Vec v_ = { X, Y, Z };    \
        Vec *pp_ = &v_;          \
        scr = *pp_;              \
    } while (0)
#define CARD_2DTO3D(dst, X, Y, Z)             \
    do {                                      \
        CARD_VEC_SET(X, Y, Z);                \
        Hu3D2Dto3D(&scr, 1, (dst));           \
    } while (0)
#define CARD_2DTO3D_IN(dst, X, Y, Z) CARD_VEC_SET(X, Y, Z)

// unit functions
s32 fn_1_36C00(CARDWORK *arg0);
void fn_1_392B8(void);
s32 fn_1_393C4(CARDWORK *arg0);
s32 fn_1_3D780(CARDDICE *arg0);
s32 fn_1_3EA44(CARDWORK *arg0);
void fn_1_3EAA0(void);
s32 fn_1_3ED3C(s32 arg0, Vec arg1);
void fn_1_3F278(s32 arg0, s32 arg1);
void fn_1_3F380(s32 arg0, s32 arg1, s32 arg2);
void fn_1_3F3D8(s32 arg0, s32 arg1, Vec arg2);
void fn_1_3F498(s32 arg0, s32 arg1, Vec arg2);
void fn_1_3F4EC(s32 arg0, s32 arg1, u32 arg2);
void fn_1_3F540(s32 arg0, s32 arg1, u32 arg2);
void fn_1_3F594(s32 arg0, s32 arg1, f32 arg2);
void fn_1_3F658(s32 arg0, s32 arg1, s32 arg2);
void fn_1_3F6B0(s32 arg0, s32 arg1, Vec arg2);
s32 fn_1_3F714(s32 arg0, s32 arg1);
f32 fn_1_4EEA0(s32 arg0, f32 arg1);
void fn_1_4EDB8(Vec *arg0, Vec arg1, f32 arg2, f32 arg3);
void fn_1_4FBC8(CARDWORK *arg0, s32 arg1);
s32 fn_1_502DC(s32 arg0);
void fn_1_4E5A4(void);
void fn_1_4FBFC(CARDWORK *arg0, s32 arg1);
void fn_1_4FFEC(void);
void fn_1_500D0(CARDWORK *arg0, s16 arg1);
void fn_1_501B4(s32 arg0);
void fn_1_3FDF0(CARDWORK *arg0);
void fn_1_40F14(CARDWORK *arg0);
void fn_1_414AC(CARDWORK *arg0);
void fn_1_424A0(CARDWORK *arg0);
void fn_1_4E7A8(s16 layerNo);

// externs from other units
extern u32 lbl_1_data_3AC[3];
extern u32 lbl_1_data_3EC[5];
extern u32 lbl_1_data_400[10];
extern s32 lbl_1_bss_314;
extern u8 lbl_1_bss_5E;
s32 fn_1_48860(CARDWORK *arg0);
s32 fn_1_48EF8(CARDWORK *arg0);
s32 fn_1_493F4(CARDWORK *arg0);
s32 fn_1_4AB58(CARDWORK *arg0);
// TODO(shared header): include/game/sprite.h (declaration is commented out there)
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void fn_1_3F278(s32 arg0, s32 arg1);
void fn_1_2FBCC(CARDWORK *arg0);
extern char lbl_1_data_B98[16];
s32 fn_1_4B840(CARDWORK *arg0);
s32 fn_1_4BDD4(CARDWORK *arg0);
s32 fn_1_4C1E4(CARDWORK *arg0);
s32 fn_1_4D8C4(CARDWORK *arg0);
s32 fn_1_4E388(CARDWORK *arg0);
extern Vec lbl_1_bss_E68[3];
extern s32 lbl_1_bss_F3C[10];
// TODO(shared header): fn_1_31710/31788 are in camera.c, fn_1_31AC0 is static there
void fn_1_31710(Vec *pos);
void fn_1_31788(Vec *target);
void fn_1_31AC0(Vec *arg0, Vec *arg1);
s32 fn_1_5710(CARDWORK *work, s32 arg1, s32 arg2);
// TODO(shared header): fn_1_5710 is defined in cardmain.c

extern u32 lbl_1_data_3B8[6];
extern Vec lbl_1_bss_BF4;
extern f32 lbl_1_bss_C00;
extern s16 lbl_1_bss_BE8;
extern s16 lbl_1_bss_1050[3];
s32 fn_1_227A4(s32 arg0, CARDWORK *work); // TODO(shared header): include/REL/carddll.h
void fn_1_317F0(Vec *pos, Vec *v, Vec *target, Vec *target2);
s32 fn_1_318E4(void);
void fn_1_4E848(Vec *arg0, Vec *arg1);
void fn_1_4E8E8(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
extern s16 lbl_1_bss_F9E[2];
extern u32 lbl_1_data_2B4[36];
extern s32 lbl_1_bss_1C;
void fn_1_30B00(CARDWORK *work, s32 arg1); // TODO(shared header): include/REL/carddll.h
void fn_1_4F144(s32 arg0, Vec *arg1, Vec *arg2, s32 arg3, s32 arg4, f32 arg5);
s32 fn_1_4F1EC(s32 arg0, Vec *arg1);
void fn_1_502E0(s32 arg0);
void fn_1_50460(void);
s32 fn_1_8D04(s32, s16, s32);
s32 fn_1_8E88(void);
s32 fn_1_1328C(s32 arg0);
void fn_1_2FFAC(CARDWORK *arg0);
extern u32 lbl_1_data_B0[122];
extern u32 lbl_1_data_344[26];
extern struct { f32 x; f32 y; } lbl_1_data_528[4];
extern s32 lbl_1_bss_8[2];
extern s32 lbl_1_bss_20[10];
extern s16 lbl_1_bss_430[4][7];
extern s16 lbl_1_bss_468[4];
extern s32 lbl_1_bss_1168[3];

// data (unit .data starts at 0x810)
Vec lbl_1_data_810[3] = {
    { 500.0f, 1000.0f, 500.0f },
    { -800.0f, 400.0f, 800.0f },
    { 300.0f, 800.0f, -1200.0f },
};

f32 lbl_1_data_834[21] = {
    0.24149999f, 0.12449999f, 0.24149999f, 90.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    90.0f, 0.0f, 0.0f, -90.0f, 0.0f, 0.0f, 180.0f, -90.0f, 0.0f, 0.0f,
};

// bss (unit .bss starts at 0x12A8)
CARDSTATWIN lbl_1_bss_12A8;
CARDSTATMOVE lbl_1_bss_12FC[30];
CARDSTAT17AC lbl_1_bss_17AC;
CARDSTAT1848 lbl_1_bss_1848;

CARDSTAT18DC lbl_1_bss_18DC;
CARDSTATWATER lbl_1_bss_1944;
CARDSTATBSS lbl_1_bss_2034;
CARDFXOBJ lbl_1_bss_1974[1];
CARDFXOBJ lbl_1_bss_198C[1];
CARDFXOBJ lbl_1_bss_19A4[1];
CARDFXOBJ lbl_1_bss_19BC[1];
CARDFXOBJ lbl_1_bss_19D4[1];
CARDFXOBJ lbl_1_bss_19EC[1];
CARDFXOBJ lbl_1_bss_1A04[1];
CARDFXOBJ lbl_1_bss_1A1C[4];
CARDFXOBJ lbl_1_bss_1A7C[5];
CARDFXOBJ lbl_1_bss_1AF4[3];
CARDFXOBJ lbl_1_bss_1B3C[30];
CARDFXOBJ lbl_1_bss_1E0C[1];
CARDFXOBJ lbl_1_bss_1E24[1];
CARDFXOBJ lbl_1_bss_1E3C[1];
CARDFXOBJ lbl_1_bss_1E54[1];
CARDFXOBJ lbl_1_bss_1E6C[2];
CARDFXOBJ lbl_1_bss_1E9C[2];
CARDFXOBJ lbl_1_bss_1ECC[2];
CARDFXOBJ lbl_1_bss_1EFC[1];
CARDFXOBJ lbl_1_bss_1F14[1];
CARDFXOBJ lbl_1_bss_1F2C[1];
CARDFXOBJ lbl_1_bss_1F44[4];
CARDFXOBJ lbl_1_bss_1FA4[1];
CARDFXOBJ lbl_1_bss_1FBC[1];
CARDFXOBJ lbl_1_bss_1FD4[3];
CARDFXOBJ lbl_1_bss_201C[1];
CARDUSEFX lbl_1_bss_21D8;

extern CARDFXDEF lbl_1_data_8D8[26];
extern f32 lbl_1_data_834[21];
extern CARDCAMPOS lbl_1_data_A78[4];
extern u32 lbl_1_data_3D0[3];
extern u32 lbl_1_data_3DC[4];
s32 fn_1_502DC(s32 arg0);

// NONMATCHING: hidden struct temporaries (by-value Vec args) are spilled to the stack in the original, in registers here
s32 fn_1_36C00(CARDWORK *arg0)
{
    Vec pos;
    s32 result = 0;
    s32 kind = 0;
    CARDPLAYER *player;
    s32 count;
    s32 i;
    s32 rnd;
    s32 id;
    f32 s;
    f32 x;
    f32 y;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    count = 1;
    if ((lbl_1_bss_8C4[player->row][player->col] & 0x1000) != 0) {
        kind = 0;
    } else if ((lbl_1_bss_8C4[player->row][player->col] & 0x2000) != 0) {
        kind = 1;
        count = 2;
    } else {
        kind = 2;
    }
    switch (lbl_1_bss_1168[1]) {
        case 0:
            memset(&lbl_1_bss_21D8, 0, sizeof(CARDUSEFX));
            Hu3DCamera[1] = Hu3DCamera[0];
            lbl_1_bss_21D8.fxId = 9;
            if (kind == 0) {
                lbl_1_bss_21D8.model[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4E], HU_MEMNUM_OVL, HEAP_MODEL));
                lbl_1_bss_21D8.model[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4F], HU_MEMNUM_OVL, HEAP_MODEL));
            } else if (kind == 1) {
                lbl_1_bss_21D8.model[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4E], HU_MEMNUM_OVL, HEAP_MODEL));
                lbl_1_bss_21D8.model[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4E], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                lbl_1_bss_21D8.fxId = 10;
                lbl_1_bss_21D8.model[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4F], HU_MEMNUM_OVL, HEAP_MODEL));
                lbl_1_bss_21D8.model[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4E], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            fn_1_9C74(&pos, player->row, player->col, 1, 1);
            for (i = 0; i < 2; i++) {
                Hu3DModelPosSetV(lbl_1_bss_21D8.model[i], &pos);
                Hu3DModelRotSet(lbl_1_bss_21D8.model[i], -90.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(lbl_1_bss_21D8.model[i], 2);
                Hu3DModelLayerSet(lbl_1_bss_21D8.model[i], 7);
                Hu3DModelAttrSet(lbl_1_bss_21D8.model[i], 1);
            }
            lbl_1_bss_21D8.pos = Hu3DData[lbl_1_bss_478[player->row][player->col]].pos;
            lbl_1_bss_21D8.rot = Hu3DData[lbl_1_bss_478[player->row][player->col]].rot;
            lbl_1_bss_21D8.baseY = lbl_1_bss_21D8.pos.y;
            lbl_1_bss_21D8.scale = lbl_1_bss_21D8.scaleBase = 1.0f;
            lbl_1_bss_1168[1]++;
            break;
        case 1:
            lbl_1_bss_21D8.pos.y += 4.0f;
            Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_21D8.pos);
            lbl_1_bss_21D8.rot.y -= 12.0f;
            if (lbl_1_bss_21D8.rot.y < 0.0f) {
                lbl_1_bss_21D8.rot.y += 360.0f;
            }
            if (++lbl_1_bss_21D8.time >= 0x3C) {
                lbl_1_bss_21D8.rot.y = 0.0f;
                for (i = 0; i < count; i++) {
                    Vec p = { 0.0f, 0.0f, 0.0f };
                    Vec *pp = &p;
                    p.x = lbl_1_bss_21D8.pos.x;
                    p.y = 100.0f + lbl_1_bss_21D8.pos.y;
                    p.z = lbl_1_bss_21D8.pos.z;
                    lbl_1_bss_21D8.fxPos[i] = *pp;
                    lbl_1_bss_21D8.fxPos[i].x += 6.0f;
                    lbl_1_bss_21D8.fxPos[i].z += 8.0f;
                    fn_1_3ED3C(lbl_1_bss_21D8.fxId, lbl_1_bss_21D8.fxPos[i]);
                    {
                        Vec rot = { -90.0f, 0.0f, 0.0f };
                        fn_1_3F498(lbl_1_bss_21D8.fxId, i, rot);
                    }
                }
                lbl_1_bss_21D8.time = 0;
                lbl_1_bss_1168[1]++;
                {
                if (kind != 2) {
                    id = 0x44C;
                } else {
                    id = 0x44D;
                }
                fn_1_8D04(id, lbl_1_bss_478[player->row][player->col], 1);
                }
            }
            Hu3DModelRotSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_21D8.rot);
            break;
        case 2:
            if (count == 2) {
                lbl_1_bss_21D8.fxPos[0].x -= 1.0f;
                lbl_1_bss_21D8.fxPos[1].x += 1.0f;
                fn_1_3F3D8(lbl_1_bss_21D8.fxId, 0, lbl_1_bss_21D8.fxPos[0]);
                fn_1_3F3D8(lbl_1_bss_21D8.fxId, 1, lbl_1_bss_21D8.fxPos[1]);
            }
            if (++lbl_1_bss_21D8.time > 0x37) {
                for (i = 0; i < count; i++) {
                    Hu3DModelPosSetV(lbl_1_bss_21D8.model[i], &lbl_1_bss_21D8.fxPos[i]);
                    Hu3DModelAttrReset(lbl_1_bss_21D8.model[i], 1);
                }
                lbl_1_bss_21D8.time = 0;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 3:
            if (++lbl_1_bss_21D8.time < 0x28 && count == 2) {
                lbl_1_bss_21D8.fxPos[0].x -= 1.0f;
                lbl_1_bss_21D8.fxPos[1].x += 1.0f;
                Hu3DModelPosSetV(lbl_1_bss_21D8.model[0], &lbl_1_bss_21D8.fxPos[0]);
                Hu3DModelPosSetV(lbl_1_bss_21D8.model[1], &lbl_1_bss_21D8.fxPos[1]);
                fn_1_3F3D8(lbl_1_bss_21D8.fxId, 0, lbl_1_bss_21D8.fxPos[0]);
                fn_1_3F3D8(lbl_1_bss_21D8.fxId, 1, lbl_1_bss_21D8.fxPos[1]);
            }
            if (fn_1_3F714(lbl_1_bss_21D8.fxId, 0) != 0) {
                lbl_1_bss_21D8.kind = 1;
                lbl_1_bss_21D8.time = 0;
                if (kind != 1) {
                    rnd = frandmod(0x80);
                    if (rnd < 2) {
                        lbl_1_bss_1168[1]++;
                        if (kind == 0) {
                            lbl_1_bss_21D8.type = 0xB;
                            lbl_1_bss_21D8.kind = 2;
                        } else if (rnd == 0) {
                            lbl_1_bss_21D8.type = 0xD;
                            lbl_1_bss_21D8.kind = 0;
                        } else {
                            lbl_1_bss_21D8.type = 0xE;
                            lbl_1_bss_21D8.kind = 2;
                        }
                        break;
                    }
                }
                lbl_1_bss_21D8.kind = kind;
                lbl_1_bss_21D8.time = 0;
                lbl_1_bss_1168[1] = 0xA;
            }
            break;
        case 4:
            if (++lbl_1_bss_21D8.time > 0x1E) {
                Hu3DModelAttrSet(lbl_1_bss_21D8.model[0], 1);
                fn_1_3ED3C(lbl_1_bss_21D8.type, lbl_1_bss_21D8.fxPos[0]);
                {
                    Vec rot = { -90.0f, 0.0f, 0.0f };
                    fn_1_3F498(lbl_1_bss_21D8.type, 0, rot);
                }
                lbl_1_bss_21D8.time = 0;
                lbl_1_bss_1168[1]++;
                if (lbl_1_bss_21D8.kind == 2) {
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0x32, 6, 6);
                    if (lbl_1_bss_21D8.type == 0xB) {
                        fn_1_8D04(0x41E, lbl_1_bss_478[player->row][player->col], 1);
                    }
                }
            }
            break;
        case 5:
            if (lbl_1_bss_21D8.kind == 0) {
                if (lbl_1_bss_21D8.time == 0) {
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0x50, 6, 6);
                }
                if (lbl_1_bss_21D8.time == 0x50) {
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xA0, 4, 2);
                }
                if (lbl_1_bss_21D8.time == 0x28) {
                    fn_1_8D04(0x420, lbl_1_bss_478[player->row][player->col], 1);
                }
            }
            if (lbl_1_bss_21D8.type == 0xE) {
                if (lbl_1_bss_21D8.time == 0x28) {
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0x19, 4, 2);
                }
                if (lbl_1_bss_21D8.time == 0x41) {
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0x28, 6, 6);
                }
                if (lbl_1_bss_21D8.time == 0x26) {
                    fn_1_8D04(0x421, lbl_1_bss_478[player->row][player->col], 1);
                }
            }
            lbl_1_bss_21D8.time++;
            if (lbl_1_bss_21D8.time == 0x50 && lbl_1_bss_21D8.type == 0xD) {
                lbl_1_bss_21D8.fxId = 9;
                fn_1_3ED3C(lbl_1_bss_21D8.fxId, lbl_1_bss_21D8.fxPos[0]);
                {
                    Vec rot = { -90.0f, 0.0f, 0.0f };
                    fn_1_3F498(lbl_1_bss_21D8.fxId, 0, rot);
                }
                fn_1_8D04(0x44C, lbl_1_bss_478[player->row][player->col], 1);
            }
            if (fn_1_3F714(lbl_1_bss_21D8.type, 0) != 0) {
                lbl_1_bss_21D8.time = 0;
                fn_1_3F278(lbl_1_bss_21D8.type, 0);
                if (lbl_1_bss_21D8.type == 0xB) {
                    fn_1_3ED3C(0xC, lbl_1_bss_21D8.fxPos[0]);
                    {
                        Vec rot = { -90.0f, 0.0f, 0.0f };
                        fn_1_3F498(0xC, 0, rot);
                    }
                    lbl_1_bss_21D8.time = 0;
                    lbl_1_bss_21D8.fxId = 0xA;
                    lbl_1_bss_21D8.camPos = Hu3DCamera[0].pos;
                    lbl_1_bss_21D8.camTarget = Hu3DCamera[0].target;
                    lbl_1_bss_21D8.phase = 0;
                    lbl_1_bss_1168[1]++;
                } else {
                    if (lbl_1_bss_21D8.type == 0xD) {
                        Hu3DModelPosSetV(lbl_1_bss_21D8.model[1], &lbl_1_bss_21D8.fxPos[0]);
                        Hu3DModelAttrReset(lbl_1_bss_21D8.model[1], 1);
                        lbl_1_bss_1168[1] = 7;
                    } else {
                        Hu3DModelPosSetV(lbl_1_bss_21D8.model[0], &lbl_1_bss_21D8.fxPos[0]);
                        Hu3DModelAttrReset(lbl_1_bss_21D8.model[0], 1);
                        lbl_1_bss_1168[1] = 0xA;
                    }
                    lbl_1_bss_21D8.time = 0;
                }
            }
            break;
        case 6:
            if (lbl_1_bss_21D8.time == 0xF) {
                omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xF, 0xC, 0);
                fn_1_8D04(0x41F, lbl_1_bss_21D8.model[1], 2);
            }
            if (++lbl_1_bss_21D8.time >= 0x1E) {
                if (lbl_1_bss_21D8.phase < 4) {
                    fn_1_3F278(0xC, 0);
                    fn_1_3ED3C(0xC, lbl_1_bss_21D8.fxPos[0]);
                    {
                        Vec rot = { -90.0f, 0.0f, 0.0f };
                        fn_1_3F498(0xC, 0, rot);
                    }
                    if (lbl_1_bss_21D8.phase < 3) {
                        lbl_1_bss_21D8.time = 0;
                        Hu3DCamera[0].target = lbl_1_bss_21D8.fxPos[0];
                        PSVECAdd(&lbl_1_data_810[lbl_1_bss_21D8.phase], &Hu3DCamera[0].target, &Hu3DCamera[0].pos);
                    } else {
                        Hu3DCamera[0].pos = lbl_1_bss_21D8.camPos;
                        Hu3DCamera[0].target = lbl_1_bss_21D8.camTarget;
                    }
                    lbl_1_bss_21D8.phase++;
                } else {
                    if (lbl_1_bss_21D8.time == 0x2D) {
                            fn_1_3ED3C(lbl_1_bss_21D8.fxId, lbl_1_bss_21D8.fxPos[0]);
                        {
                            Vec rot = { -90.0f, 0.0f, 0.0f };
                            fn_1_3F498(lbl_1_bss_21D8.fxId, 0, rot);
                        }
                        omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xAA, 4, 2);
                        fn_1_8D04(0x41F, lbl_1_bss_21D8.model[1], 2);
                        fn_1_8D04(0x44D, lbl_1_bss_478[player->row][player->col], 1);
                    }
                    if (fn_1_3F714(0xC, 0) != 0) {
                        fn_1_3F278(0xC, 0);
                        Hu3DModelPosSetV(lbl_1_bss_21D8.model[1], &lbl_1_bss_21D8.fxPos[0]);
                        Hu3DModelAttrReset(lbl_1_bss_21D8.model[1], 1);
                        lbl_1_bss_21D8.time = 0;
                        lbl_1_bss_1168[1] = 7;
                    }
                }
            }
            break;
        case 7:
            if (fn_1_3F714(lbl_1_bss_21D8.fxId, 0) != 0) {
                lbl_1_bss_21D8.time = 0;
                lbl_1_bss_1168[1] = 8;
            }
            break;
        case 8:
            if (++lbl_1_bss_21D8.time >= 0x1E) {
                if (lbl_1_bss_21D8.time == 0x1E) {
                    if (lbl_1_bss_21D8.type == 0xD) {
                        id = 0x44E;
                    } else {
                        id = 0x455;
                    }
                    fn_1_8D04(id, lbl_1_bss_478[player->row][player->col], 1);
                }
                s = 0.5f * fn_1_4EEA0(2, (f32)(lbl_1_bss_21D8.time - 0x1E) / 30.0f);
                for (i = 0; i < 2; i++) {
                    Hu3DModelScaleSet(lbl_1_bss_21D8.model[i], 1.0f + s, 1.0f + s, 1.0f + s);
                }
                if (lbl_1_bss_21D8.time >= 0x5A) {
                    lbl_1_bss_21D8.scaleBase = 1.5f;
                    lbl_1_bss_21D8.time = 0;
                    lbl_1_bss_1168[1] = 0xA;
                }
            }
            break;
        case 10: {
            Vec p = { 0.0f, 0.0f, 0.0f };
            p.x = lbl_1_data_528[arg0->g.curPlayer].x - 7.0f;
            p.y = lbl_1_data_528[arg0->g.curPlayer].y - 12.0f;
            lbl_1_bss_21D8.target = p;
            for (i = 0; i < 2; i++) {
                lbl_1_bss_21D8.startPos[i] = Hu3DData[lbl_1_bss_21D8.model[i]].pos;
                Hu3D3Dto2D(&Hu3DData[lbl_1_bss_21D8.model[i]].pos, 1, &lbl_1_bss_21D8.scrPos[i]);
            }
            fn_1_8D04(0x353, lbl_1_bss_21D8.model[0], 1);
            lbl_1_bss_1168[1]++;
        } break;
        case 11:
            fn_1_8D04(0x8353, lbl_1_bss_21D8.model[0], 1);
            lbl_1_bss_21D8.rotY -= 10.0f + 5.5f * fn_1_4EEA0(0, (f32)lbl_1_bss_21D8.time / 60.0f);
            lbl_1_bss_21D8.scale = lbl_1_bss_21D8.scaleBase - (lbl_1_bss_21D8.scaleBase - 0.2f) * fn_1_4EEA0(0, (f32)lbl_1_bss_21D8.time / 60.0f);
            for (i = 0; i < 2; i++) {
                Vec p;
                Hu3DModelRotSet(lbl_1_bss_21D8.model[i], -90.0f, lbl_1_bss_21D8.rotY, 0.0f);
                Hu3DModelScaleSet(lbl_1_bss_21D8.model[i], lbl_1_bss_21D8.scale, lbl_1_bss_21D8.scale, lbl_1_bss_21D8.scale);
                x = lbl_1_bss_21D8.scrPos[i].x + (1.0f - (f32)cos(M_PI * (f64)(90.0f * ((f32)lbl_1_bss_21D8.time / 60.0f)) / 180.0)) * (lbl_1_bss_21D8.target.x - lbl_1_bss_21D8.scrPos[i].x);
                y = lbl_1_bss_21D8.scrPos[i].y + (f32)sin(M_PI * (f64)(90.0f * ((f32)lbl_1_bss_21D8.time / 60.0f)) / 180.0) * (lbl_1_bss_21D8.target.y - lbl_1_bss_21D8.scrPos[i].y);
                fn_1_4EDB8(&p, lbl_1_bss_21D8.startPos[i], x, y);
                Hu3DData[lbl_1_bss_21D8.model[i]].pos = p;
            }
            if (++lbl_1_bss_21D8.time > 0x3C) {
                Hu3DModelAttrSet(lbl_1_bss_21D8.model[0], 1);
                Hu3DModelAttrSet(lbl_1_bss_21D8.model[1], 1);
                (&player->unk44)[lbl_1_bss_21D8.kind]++;
                player->unk40 = player->unk44 + (player->unk48 * 2 + player->unk4C * -1);
                lbl_1_bss_1168[2] = 0;
                lbl_1_bss_1168[1]++;
                fn_1_2FFAC(arg0);
                if (lbl_1_bss_21D8.kind != 2) {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][0], 0.0f, 10.0f, 0);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x1F6;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1E2;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x25A;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2AA;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x282;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1BA;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x296;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                } else {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][1], 0.0f, 10.0f, 0);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x200;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1EC;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x264;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2B4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x28C;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1C4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x2A0;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                }
                HuAudFXPlay(8);
                if (lbl_1_bss_21D8.kind == 1) {
                    lbl_1_bss_21D8.time = 0;
                }
            }
            if (lbl_1_bss_21D8.time == 0x3A) {
                omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xF, 0xC, 0);
            }
            break;
        case 12:
            fn_1_1328C(lbl_1_bss_21D8.kind);
            if (lbl_1_bss_21D8.kind == 1) {
                if (++lbl_1_bss_21D8.time == 0x14) {
                    HuAudFXPlay(8);
                }
                if (lbl_1_bss_21D8.time >= 0x14 && lbl_1_bss_1168[2] == 2) {
                    lbl_1_bss_1168[1]++;
                }
            } else if (lbl_1_bss_1168[2] == 2) {
                lbl_1_bss_1168[1]++;
            }
            break;
        case 13:
            if (Hu3DMotionEndCheck(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]) != 0) {
                lbl_1_bss_1168[1]++;
            }
            break;
        case 14:
            lbl_1_bss_12A8.unk28 = 0x3C;
            lbl_1_bss_12A8.insert[0] = fn_1_502DC(player->charNo);
            if (lbl_1_bss_21D8.type == 0xB) {
                fn_1_4FBC8(arg0, 0x27);
            } else if (lbl_1_bss_21D8.type == 0xD) {
                fn_1_4FBC8(arg0, 0x26);
            } else {
                fn_1_4FBC8(arg0, lbl_1_bss_21D8.kind + 0x1A);
            }
            lbl_1_bss_1168[2]++;
            lbl_1_bss_1168[1]++;
            break;
        case 15:
        case 16:
            if (lbl_1_bss_1168[1] == 0xF && fn_1_1328C(lbl_1_bss_21D8.kind) != 0) {
                lbl_1_bss_1168[1] = 0x10;
            }
            lbl_1_bss_21D8.pos.y -= 8.0f;
            Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_21D8.pos);
            if (lbl_1_bss_21D8.pos.y < lbl_1_bss_21D8.baseY) {
                lbl_1_bss_21D8.pos.y = lbl_1_bss_21D8.baseY;
                fn_1_3ED3C(0, lbl_1_bss_21D8.pos);
                Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_21D8.pos);
                lbl_1_bss_1168[1] = 0;
                Hu3DModelKill(lbl_1_bss_21D8.model[0]);
                Hu3DModelKill(lbl_1_bss_21D8.model[1]);
                fn_1_8D04(0x454, lbl_1_bss_478[player->row][player->col], 1);
                lbl_1_bss_1168[1] = 0x63;
                Hu3DModelShadowMapSet(lbl_1_bss_478[player->row][player->col]);
            }
            break;
        case 0x63:
            break;
    }
    if (lbl_1_bss_8[1] != 0) {
        if (HuAudSStreamStatGet(lbl_1_bss_8[0]) == 0) {
            HuAudSStreamVolSet(0, 0x7F, 0x3E8);
            lbl_1_bss_8[1] = 0;
            lbl_1_bss_8[0] = 0;
            if (lbl_1_bss_1168[1] == 0x63) {
                lbl_1_bss_1168[1] = 0;
                result = 1;
            }
        }
    } else if (lbl_1_bss_1168[1] == 0x63) {
        lbl_1_bss_1168[1] = 0;
        result = 1;
    }
    return result;
}

void fn_1_392B8(void)
{
    memset(&lbl_1_bss_2034, 0, sizeof(CARDSTATBSS));
}

void fn_1_392E8(s16 arg0, Vec arg1, Vec arg2)
{
    CARDDICE_OF(arg0)->posA = arg1;
    CARDDICE_OF(arg0)->posB = arg2;
    CARDDICE_OF(arg0)->unk48 = frandmod(0x5A) - 0x2D;
}

// effect pool tables
// Card-use "dice roll" sequence (state machine on lbl_1_bss_2034.state)
// NONMATCHING: the original keeps every hidden Vec temporary pointer in its own stack/register slot; register allocation and frame size (0x4F0) differ
s32 fn_1_393C4(CARDWORK *arg0)
{
    Vec scr;
    CARDPLAYER *player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    f32 scales[3] = { 0.24149999f, 0.12449999f, 0.24149999f }; // orig bits 3e774bc6 3dfef9da (1 ulp below 0.2415f/0.1245f)
    s32 layers[3] = { 0, 2, 0 };
    s32 i;
    s32 rnd;
    s32 all;
    s32 msg;

    switch (lbl_1_bss_2034.state) {
        case 0:
            Hu3DZClearLayerSet(0xF);
            if (lbl_1_bss_2034.unk188 == 0) {
                lbl_1_bss_2034.unk18C = 1;
                if ((player->flags & 2) != 0) {
                    lbl_1_bss_2034.unk8 = 2;
                } else {
                    lbl_1_bss_2034.unk8 = 1;
                }
                if ((player->flags & 2) != 0) {
                    lbl_1_bss_2034.unkC = 1;
                } else if ((player->flags & 4) != 0) {
                    lbl_1_bss_2034.unkC = 2;
                } else {
                    lbl_1_bss_2034.unkC = 0;
                }
                if ((player->flags & 0x800) != 0) {
                    lbl_1_bss_2034.unk8 = lbl_1_bss_2034.unk8 + 1;
                }
                if ((player->flags & 0x2000) != 0) {
                    lbl_1_bss_2034.unk18C = 0;
                    lbl_1_bss_2034.unkC = 3;
                    lbl_1_bss_2034.unk8 = 2;
                }
                if ((player->flags & 0x1000) != 0 && lbl_1_bss_2034.unk190 == 0) {
                    lbl_1_bss_2034.unk190 = 1;
                    lbl_1_bss_2034.unk18C = 0;
                    lbl_1_bss_2034.unkC = 4;
                    lbl_1_bss_2034.unk8 = 1;
                }
            } else {
                lbl_1_bss_2034.unk18C = 0;
                espDrawNoSet(lbl_1_bss_F9E[0], 0x40);
                espDrawNoSet(lbl_1_bss_F9E[1], 0x40);
                lbl_1_bss_2034.spr = espEntry(lbl_1_data_2B4[0xB], 0, 0);
                espDrawNoSet(lbl_1_bss_2034.spr, 0x40);
                espPosSet(lbl_1_bss_2034.spr, 0.0f, 0.0f);
                espBankSet(lbl_1_bss_2034.spr, 0);
                espDispOff(lbl_1_bss_2034.spr);
                fn_1_9C74(&lbl_1_bss_2034.unk194, player->row, player->col, 1, 1);
                lbl_1_bss_2034.unk194.x = lbl_1_bss_2034.unk194.x + -50.0f;
                lbl_1_bss_2034.unk194.y = lbl_1_bss_2034.unk194.y + 100.0f;
                lbl_1_bss_2034.unk8 = 1;
                lbl_1_bss_2034.unkC = 0;
            }
            for (i = 0; i < 3; i++) {
                CARDDICE_OF(i)->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[lbl_1_bss_2034.unkC + 0x39], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSet(CARDDICE_OF(i)->model, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                Hu3DModelCameraSet(CARDDICE_OF(i)->model, 2);
                Hu3DModelLayerSet(CARDDICE_OF(i)->model, layers[i]);
                if (lbl_1_bss_2034.unkC == 3) {
                    CARDDICE_OF(i)->model2 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x3E], HU_MEMNUM_OVL, HEAP_MODEL));
                    CARDDICE_OF(i)->model3 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x3F], HU_MEMNUM_OVL, HEAP_MODEL));
                    CARDDICE_OF(i)->model4 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x4E], HU_MEMNUM_OVL, HEAP_MODEL));
                    CARDDICE_OF(i)->light = Hu3DLLightCreate(CARDDICE_OF(i)->model4, Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, 0.0f, 0.0f, -1.0f, 0xFF, 0xFF, 0xFF);
                    Hu3DLLightInfinitytSet(CARDDICE_OF(i)->model4, CARDDICE_OF(i)->light);
                    Hu3DModelAttrSet(CARDDICE_OF(i)->model2, 1);
                    Hu3DModelAttrSet(CARDDICE_OF(i)->model3, 1);
                    Hu3DModelAttrSet(CARDDICE_OF(i)->model4, 1);
                    Hu3DModelLayerSet(CARDDICE_OF(i)->model2, layers[i]);
                    Hu3DModelLayerSet(CARDDICE_OF(i)->model3, layers[i]);
                    Hu3DModelLayerSet(CARDDICE_OF(i)->model4, 4);
                }
                Hu3DModelScaleSet(CARDDICE_OF(i)->model, scales[i], scales[i], scales[i]);
                CARDDICE_OF(i)->face = -1;
                CARDDICE_OF(i)->limit = i * 10;
            }
            if (lbl_1_bss_2034.unk8 == 1) {
                Vec a;
                Vec b;
                CARD_2DTO3D(&a, 80.0f, 380.0f, 1000.0f);
                CARD_2DTO3D(&b, 280.0f, 240.0f, 1000.0f);
                fn_1_392E8(0, a, b);
                CARD_2DTO3D(&CARDDICE_OF(0)->scrA, 80.0f, 380.0f, 1000.0f);
                CARD_2DTO3D(&CARDDICE_OF(0)->scrB, 280.0f, 240.0f, 1000.0f);
            } else if (lbl_1_bss_2034.unk8 == 2) {
                Vec a;
                Vec b;
                CARD_2DTO3D(&a, 60.0f, 360.0f, 1000.0f);
                CARD_2DTO3D(&b, 260.0f, 220.0f, 1000.0f);
                fn_1_392E8(0, a, b);
                CARD_2DTO3D(&CARDDICE_OF(0)->scrA, 60.0f, 360.0f, 1000.0f);
                CARD_2DTO3D(&CARDDICE_OF(0)->scrB, 260.0f, 220.0f, 1000.0f);
                CARD_2DTO3D(&a, 100.0f, 400.0f, 500.0f);
                CARD_2DTO3D(&b, 300.0f, 260.0f, 500.0f);
                fn_1_392E8(1, a, b);
                CARD_2DTO3D(&CARDDICE_OF(1)->scrA, 100.0f, 400.0f, 500.0f);
                CARD_2DTO3D(&CARDDICE_OF(1)->scrB, 300.0f, 260.0f, 500.0f);
            } else {
                Vec a;
                Vec b;
                CARD_2DTO3D(&a, 60.0f, 360.0f, 1000.0f);
                CARD_2DTO3D(&b, 260.0f, 220.0f, 1000.0f);
                fn_1_392E8(0, a, b);
                CARD_2DTO3D(&CARDDICE_OF(0)->scrA, 60.0f, 360.0f, 1000.0f);
                CARD_2DTO3D(&CARDDICE_OF(0)->scrB, 260.0f, 220.0f, 1000.0f);
                CARDDICE_OF(0)->limit = 10;
                CARD_2DTO3D(&a, 100.0f, 400.0f, 500.0f);
                CARD_2DTO3D(&b, 300.0f, 260.0f, 500.0f);
                fn_1_392E8(1, a, b);
                CARD_2DTO3D(&CARDDICE_OF(1)->scrA, 100.0f, 400.0f, 500.0f);
                CARD_2DTO3D(&CARDDICE_OF(1)->scrB, 300.0f, 260.0f, 500.0f);
                CARDDICE_OF(1)->limit = 20;
                CARD_2DTO3D(&a, 135.0f, 355.0f, 1000.0f);
                CARD_2DTO3D(&b, 335.0f, 215.0f, 1000.0f);
                fn_1_392E8(2, a, b);
                CARD_2DTO3D(&CARDDICE_OF(2)->scrA, 135.0f, 355.0f, 1000.0f);
                CARD_2DTO3D(&CARDDICE_OF(2)->scrB, 335.0f, 215.0f, 1000.0f);
                CARDDICE_OF(2)->limit = 0;
            }
            for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                Hu3DMotionTimeSet(CARDDICE_OF(i)->model, 1.0f);
                Hu3DMotionSpeedSet(CARDDICE_OF(i)->model, 0.0f);
                if (lbl_1_bss_2034.unk188 != 0) {
                    Hu3D3Dto2D(&lbl_1_bss_2034.unk194, 1, &lbl_1_bss_2034.unk194);
                    {
                        Vec v = { 0.0f, 0.0f, 1000.0f };
                        Vec *pp = &v;
                        v.x = lbl_1_bss_2034.unk194.x;
                        v.y = lbl_1_bss_2034.unk194.y;
                        scr = *pp;
                    }
                    Hu3D2Dto3D(&scr, 1, &lbl_1_bss_2034.unk194);
                    Hu3DModelPosSetV(CARDDICE_OF(i)->model, &lbl_1_bss_2034.unk194);
                } else {
                    Hu3DModelPosSetV(CARDDICE_OF(i)->model, &CARDDICE_OF(i)->posA);
                }
                Hu3DModelRotSet(CARDDICE_OF(i)->model, 0.0f, CARDDICE_OF(i)->unk48, 0.0f);
                {
                    Vec zero = { 0.0f, 0.0f, 0.0f };
                    Vec *pp = &zero;
                    CARDDICE_OF(i)->rot = *pp;
                }
                rnd = frandmod(0x64);
                if ((player->flags & 4) != 0) {
                    if (rnd < 0x50) {
                        CARDDICE_OF(i)->face = frandmod(2);
                    } else {
                        CARDDICE_OF(i)->face = 2;
                    }
                } else if ((player->flags & 2) != 0) {
                    if (rnd < 0xA) {
                        CARDDICE_OF(i)->face = frandmod(2);
                    } else if (rnd < 0x14) {
                        CARDDICE_OF(i)->face = 2;
                    } else {
                        CARDDICE_OF(i)->face = frandmod(3) + 3;
                    }
                } else if (rnd < 0xA) {
                    CARDDICE_OF(i)->face = frandmod(2);
                } else {
                    CARDDICE_OF(i)->face = frandmod(4) + 2;
                }
                if (lbl_1_bss_2034.unk188 != 0) {
                    if (rnd < 0xA) {
                        CARDDICE_OF(i)->face = frandmod(2);
                    } else {
                        CARDDICE_OF(i)->face = frandmod(4) + 2;
                    }
                }
                CARDDICE_OF(i)->cnt[0] = frandmod(3) + 2;
                CARDDICE_OF(i)->cnt[1] = 1;
                CARDDICE_OF(i)->cnt[2] = 1;
                if (lbl_1_bss_2034.unk188 != 0) {
                    Hu3D3Dto2D(&lbl_1_bss_2034.unk194, 1, &scr);
                    scr.z = 1000.0f;
                    Hu3D2Dto3D(&scr, 1, &scr);
                    fn_1_3ED3C(0x10, scr);
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xF, 0xC, 0);
                } else {
                    fn_1_3ED3C(0x10, CARDDICE_OF(i)->scrA);
                }
                {
                    Vec v = { 0.0f, 0.0f, 0.0f };
                    v.y = CARDDICE_OF(i)->unk48;
                    fn_1_3F498(0x10, i, v);
                }
                fn_1_3F380(0x10, i, 2);
                fn_1_3F658(0x10, i, layers[i] + 1);
                {
                    Vec v = { 0.0f, 0.0f, 0.0f };
                    v.x = lbl_1_data_834[i];
                    v.y = lbl_1_data_834[i];
                    v.z = lbl_1_data_834[i];
                    fn_1_3F6B0(0x10, i, v);
                }
                lbl_1_bss_2034.unk1A0 = 2.0f;
                fn_1_3F594(0x10, i, lbl_1_bss_2034.unk1A0);
                Hu3DMotionForceSet(CARDDICE_OF(i)->model, "dice_jnt", 0x80, CARDDICE_OF(i)->rot.x);
                Hu3DMotionForceSet(CARDDICE_OF(i)->model, "dice_jnt", 0x100, CARDDICE_OF(i)->rot.y);
                Hu3DMotionForceSet(CARDDICE_OF(i)->model, "dice_jnt", 0x200, CARDDICE_OF(i)->rot.z);
            }
            fn_1_8D04(0x442, CARDDICE_OF(0)->model, 1);
            lbl_1_bss_2034.unk4 = 0;
            if (lbl_1_bss_2034.unk188 != 0) {
                lbl_1_bss_2034.state = 0xB;
            } else {
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
            }
            break;
        case 1:
            lbl_1_bss_2034.unk4 = lbl_1_bss_2034.unk4 + 1;
            if ((f32)lbl_1_bss_2034.unk4 == 12.0f / lbl_1_bss_2034.unk1A0) {
                for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                    Hu3DModelAttrReset(CARDDICE_OF(i)->model, 1);
                }
            }
            if ((f32)lbl_1_bss_2034.unk4 >= 60.0f / lbl_1_bss_2034.unk1A0) {
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].type == 0) {
                    if (lbl_1_bss_2034.unk18C == 1) {
                        if (player->unk34 == -1 || (player->flags & 0x20) != 0) {
                            fn_1_502E0(0xF);
                        } else {
                            fn_1_502E0(0x10);
                        }
                    } else {
                        fn_1_502E0(0x18);
                    }
                }
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
                lbl_1_bss_1C = HuAudFXPlay(0x35C);
                fn_1_8D04(0x2F7, CARDDICE_OF(0)->model, 1);
            }
            break;
        case 2:
            for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                CARDDICE_OF(i)->rot.x = CARDDICE_OF(i)->rot.x + 50.0f;
                CARDDICE_OF(i)->rot.y = CARDDICE_OF(i)->rot.y + 30.0f;
                CARDDICE_OF(i)->rot.z = CARDDICE_OF(i)->rot.z + 50.0f;
                Hu3DMotionForceSet(CARDDICE_OF(i)->model, "dice_jnt", 0x80, CARDDICE_OF(i)->rot.x);
                Hu3DMotionForceSet(CARDDICE_OF(i)->model, "dice_jnt", 0x100, CARDDICE_OF(i)->rot.y);
                Hu3DMotionForceSet(CARDDICE_OF(i)->model, "dice_jnt", 0x200, CARDDICE_OF(i)->rot.z);
            }
            if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x100) != 0) {
                for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                    CARDDICE_OF(i)->time = 0;
                    CARDDICE_OF(i)->state = 0;
                }
                fn_1_50460();
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
                fn_1_8D04(0x446, CARDDICE_OF(0)->model, 1);
                HuAudFXStop(lbl_1_bss_1C);
                lbl_1_bss_20[8] = 0;
            } else if (lbl_1_bss_2034.unk18C != 0) {
                if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x1000) != 0) {
                    lbl_1_bss_2034.state = 0;
                    for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                        Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                        fn_1_3F278(0x10, i);
                    }
                    Hu3DLayerHookSet(0xF, NULL);
                    fn_1_50460();
                    arg0->g.unk188 = 0xCA;
                    HuAudFXPlay(0x3FA);
                    HuAudSStreamVolSet(0, 0x60, 0x1F4);
                    goto block_103;
                }
                if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x200) != 0) {
                    if (player->unk34 != -1 && (player->flags & 0x20) == 0) {
                        lbl_1_bss_2034.state = 0;
                        for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                            Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                            fn_1_3F278(0x10, i);
                        }
                        fn_1_50460();
                        Hu3DLayerHookSet(0xF, NULL);
                        arg0->g.unk188 = 0xCB;
                        arg0->g.cameraMode = 7;
                        HuAudFXPlay(0x3F9);
                        HuAudSStreamVolSet(0, 0x60, 0x1F4);
                        goto block_103;
                    }
                } else {
                    if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x800) != 0) {
                        lbl_1_bss_2034.state = 0;
                        for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                            Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                            fn_1_3F278(0x10, i);
                        }
                        fn_1_50460();
                        Hu3DLayerHookSet(0xF, NULL);
                        arg0->g.unk188 = 0xCD;
                        HuAudFXPlay(0x3FB);
                        HuAudSStreamVolSet(0, 0x60, 0x1F4);
                    } else if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x20) != 0) {
                        lbl_1_bss_2034.state = 0;
                        for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                            Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                            fn_1_3F278(0x10, i);
                        }
                        fn_1_50460();
                        Hu3DLayerHookSet(0xF, NULL);
                        arg0->g.unk188 = 0xCC;
                        HuAudFXPlay(0x3FB);
                        HuAudSStreamVolSet(0, 0x60, 0x1F4);
                    }
                block_103:
                    if (lbl_1_bss_2034.state == 0) {
                        for (i = 0; i < 3; i++) {
                            if (lbl_1_bss_2034.unkC == 3) {
                                Hu3DLLightKill(CARDDICE_OF(i)->model4, CARDDICE_OF(i)->light);
                                Hu3DModelKill(CARDDICE_OF(i)->model2);
                                Hu3DModelKill(CARDDICE_OF(i)->model3);
                                Hu3DModelKill(CARDDICE_OF(i)->model4);
                            }
                            Hu3DModelKill(CARDDICE_OF(i)->model);
                            fn_1_3F658(0x10, i, 4);
                            fn_1_3F278(0x10, i);
                        }
                        if (lbl_1_bss_2034.unk188 != 0) {
                            espKill(lbl_1_bss_2034.spr);
                            espDrawNoSet(lbl_1_bss_F9E[0], 0);
                            espDrawNoSet(lbl_1_bss_F9E[1], 0);
                        }
                        HuAudFXStop(lbl_1_bss_1C);
                    }
                }
            }
            break;
        case 3:
            lbl_1_bss_20[8] = lbl_1_bss_20[8] + 1;
            if (lbl_1_bss_20[8] < 0x2F) {
                fn_1_8D04(0x8446, CARDDICE_OF(0)->model, 1);
            }
            all = 1;
            for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                lbl_1_bss_20[9] = i + 1;
                if (fn_1_3D780(CARDDICE_OF(i)) == 0) {
                    all = 0;
                }
            }
            if (all != 0) {
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
                lbl_1_bss_2034.unk4 = 0;
                lbl_1_bss_20[9] = 0;
                lbl_1_bss_20[8] = 0;
            }
            break;
        case 4:
            if (++lbl_1_bss_2034.unk4 >= 0x2D) {
                all = 0;
                for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                    fn_1_3ED3C(0x10, CARDDICE_OF(i)->scrB);
                    {
                        Vec v = { 0.0f, 0.0f, 0.0f };
                        v.y = CARDDICE_OF(i)->unk48;
                        fn_1_3F498(0x10, i, v);
                    }
                    fn_1_3F380(0x10, i, 2);
                    {
                        Vec v = { 0.0f, 0.0f, 0.0f };
                        v.x = lbl_1_data_834[i];
                        v.y = lbl_1_data_834[i];
                        v.z = lbl_1_data_834[i];
                        fn_1_3F6B0(0x10, i, v);
                    }
                    if (lbl_1_bss_2034.unk188 != 0) {
                        fn_1_3F658(0x10, i, 7);
                    } else {
                        fn_1_3F658(0x10, i, layers[i] + 1);
                    }
                    fn_1_3F594(0x10, i, lbl_1_bss_2034.unk1A0);
                    if (lbl_1_bss_2034.unkC == 3 && CARDDICE_OF(i)->face == 3) {
                        fn_1_3F4EC(0x10, i, 1);
                        Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                        Hu3DModelAttrReset(CARDDICE_OF(i)->model2, 1);
                        Hu3DMotionShapeTimeSet(CARDDICE_OF(i)->model2, 0.0f);
                        Hu3DMotionShapeSpeedSet(CARDDICE_OF(i)->model2, 2.0f);
                        Hu3DData[CARDDICE_OF(i)->model3].pos = Hu3DData[CARDDICE_OF(i)->model].pos;
                        Hu3DData[CARDDICE_OF(i)->model2].pos = Hu3DData[CARDDICE_OF(i)->model3].pos;
                        Hu3DData[CARDDICE_OF(i)->model3].rot = Hu3DData[CARDDICE_OF(i)->model].rot;
                        Hu3DData[CARDDICE_OF(i)->model2].rot = Hu3DData[CARDDICE_OF(i)->model3].rot;
                        {
                            Vec v = { 0.0f, 0.0f, 0.0f };
                            Vec *pp = &v;
                            Hu3DData[CARDDICE_OF(i)->model4].rot.x = pp->x;
                            Hu3DData[CARDDICE_OF(i)->model4].rot.y = pp->y;
                            Hu3DData[CARDDICE_OF(i)->model4].rot.z = pp->z;
                        }
                        Hu3DData[CARDDICE_OF(i)->model4].scale = Hu3DData[CARDDICE_OF(i)->model].scale;
                        Hu3DData[CARDDICE_OF(i)->model3].scale = Hu3DData[CARDDICE_OF(i)->model4].scale;
                        Hu3DData[CARDDICE_OF(i)->model2].scale = Hu3DData[CARDDICE_OF(i)->model3].scale;
                        if (i == 0) {
                            CARD_2DTO3D_IN(&scr, 260.0f, 215.0f, 900.0f);
                        } else {
                            CARD_2DTO3D_IN(&scr, 300.0f, 255.0f, 450.0f);
                        }
                        Hu3D2Dto3D(&scr, 1, &scr);
                        Hu3DData[CARDDICE_OF(i)->model4].pos = scr;
                        all = 1;
                    }
                }
                if (lbl_1_bss_2034.unkC != 3 || CARDDICE_OF(0)->face != 3 || CARDDICE_OF(1)->face != 3) {
                    fn_1_8D04(0x445, CARDDICE_OF(0)->model, 1);
                }
                lbl_1_bss_2034.unk4 = 0;
                if (all == 0) {
                    lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
                } else {
                    lbl_1_bss_2034.state = lbl_1_bss_2034.state + 2;
                }
            }
            break;
        case 5:
            if ((f32)lbl_1_bss_2034.unk4 == 12.0f / lbl_1_bss_2034.unk1A0) {
                for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                    Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                }
                if (lbl_1_bss_2034.unk188 != 0) {
                    espPosSet(lbl_1_bss_2034.spr, 286.0f, 238.0f);
                    espBankSet(lbl_1_bss_2034.spr, CARDDICE_OF(0)->face + 1);
                    espDispOn(lbl_1_bss_2034.spr);
                    lbl_1_bss_2034.unk4 = 0;
                    lbl_1_bss_2034.state = 0xD;
                }
            }
            lbl_1_bss_2034.unk4 = lbl_1_bss_2034.unk4 + 1;
            if (!((f32)lbl_1_bss_2034.unk4 < 60.0f / lbl_1_bss_2034.unk1A0)) {
                arg0->g.unk184 = CARDDICE_OF(0)->face + (CARDDICE_OF(1)->face + CARDDICE_OF(2)->face + 3);
                lbl_1_bss_2034.state = 0x14;
                if (lbl_1_bss_2034.unkC == 3) {
                    lbl_1_bss_12A8.insert[0] = GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo;
                    fn_1_4FBC8(arg0, 0x35);
                }
            }
            break;
        case 6:
            if ((f32)lbl_1_bss_2034.unk4 == 12.0f / lbl_1_bss_2034.unk1A0) {
                for (i = 0; i < lbl_1_bss_2034.unk8; i++) {
                    if (CARDDICE_OF(i)->face != 3) {
                        Hu3DModelAttrSet(CARDDICE_OF(i)->model, 1);
                    }
                }
            }
            if (++lbl_1_bss_2034.unk4 >= 0x14) {
                for (i = 0; i < 2; i++) {
                    if (CARDDICE_OF(i)->face == 3) {
                        Hu3DModelAttrSet(CARDDICE_OF(i)->model2, 1);
                        Hu3DModelAttrReset(CARDDICE_OF(i)->model3, 1);
                        Hu3DMotionShapeTimeSet(CARDDICE_OF(i)->model3, 0.0f);
                        Hu3DMotionShapeSpeedSet(CARDDICE_OF(i)->model3, 2.0f);
                        CARDDICE_OF(i)->unk8 = fn_1_3ED3C(9, Hu3DData[CARDDICE_OF(i)->model3].pos);
                        {
                            Vec v = { 0.0f, 0.0f, 0.0f };
                            v.x = scales[i];
                            v.y = scales[i];
                            v.z = scales[i];
                            fn_1_3F6B0(9, CARDDICE_OF(i)->unk8, v);
                        }
                        fn_1_8D04(0x42F, CARDDICE_OF(i)->model3, 1);
                        fn_1_8D04(0x457, CARDDICE_OF(i)->model3, 1);
                    }
                }
                lbl_1_bss_2034.unk4 = 0;
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
            }
            break;
        case 7:
            if (++lbl_1_bss_2034.unk4 >= 0x37) {
                for (i = 0; i < 2; i++) {
                    if (CARDDICE_OF(i)->face == 3) {
                        Hu3DModelAttrReset(CARDDICE_OF(i)->model4, 1);
                        Hu3DModelCameraSet(CARDDICE_OF(i)->model4, 2);
                        Hu3DModelLayerSet(CARDDICE_OF(i)->model4, 7);
                    }
                }
                lbl_1_bss_2034.unk4 = 0;
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
            }
            break;
        case 8:
            all = 0;
            for (i = 0; i < 2; i++) {
                if (CARDDICE_OF(i)->face == 3) {
                    if (fn_1_3F714(9, CARDDICE_OF(i)->unk8) != 0) {
                        CARDDICE_OF(i)->holdPos = Hu3DData[CARDDICE_OF(i)->model4].pos;
                        {
                            Vec from;
                            Vec to = { 0.0f, 0.0f, 0.0f };
                            Hu3D3Dto2D(&Hu3DData[CARDDICE_OF(i)->model4].pos, 1, &from);
                            to.x = lbl_1_data_528[arg0->g.curPlayer].x - 12.0f;
                            to.y = lbl_1_data_528[arg0->g.curPlayer].y - 12.0f;
                            fn_1_4F144(i, &from, &to, 0x3C, 0x21, 0.0f);
                        }
                        CARDDICE_OF(i)->scale = scales[i];
                        CARDDICE_OF(i)->rotZ = 0.0f;
                        all = 1;
                        lbl_1_bss_20[0] = i;
                    }
                }
            }
            if (all == 1) {
                lbl_1_bss_2034.unk4 = 0;
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
                fn_1_8D04(0x353, CARDDICE_OF(lbl_1_bss_20[0])->model4, 1);
            }
            break;
        case 9:
            fn_1_8D04(0x8353, CARDDICE_OF(lbl_1_bss_20[0])->model4, 1);
            lbl_1_bss_2034.unk4 = lbl_1_bss_2034.unk4 + 1;
            all = 0;
            for (i = 0; i < 2; i++) {
                if (CARDDICE_OF(i)->face == 3) {
                    CARDDICE_OF(i)->scale = scales[i] - 0.6f * scales[i] * fn_1_4EEA0(0, (f32)lbl_1_bss_2034.unk4 / 60.0f);
                    CARDDICE_OF(i)->rotZ = CARDDICE_OF(i)->rotZ - (10.0f + 5.5f * fn_1_4EEA0(0, (f32)lbl_1_bss_2034.unk4 / 60.0f));
                    Hu3DModelRotSet(CARDDICE_OF(i)->model4, 0.0f, 0.0f, CARDDICE_OF(i)->rotZ);
                    Hu3DModelScaleSet(CARDDICE_OF(i)->model4, CARDDICE_OF(i)->scale, CARDDICE_OF(i)->scale, CARDDICE_OF(i)->scale);
                    if (fn_1_4F1EC(i, &scr) != 0) {
                        all = 1;
                    }
                    {
                        Vec out;
                        fn_1_4EDB8(&out, CARDDICE_OF(i)->holdPos, scr.x, scr.y);
                        Hu3DData[CARDDICE_OF(i)->model4].pos = out;
                    }
                }
            }
            if (all == 1) {
                arg0->g.unk184 = 0;
                if (CARDDICE_OF(0)->face == 3) {
                    arg0->g.unk184 = arg0->g.unk184 + 1;
                    player->unk44 = player->unk44 + 1;
                }
                if (CARDDICE_OF(1)->face == 3) {
                    arg0->g.unk184 = arg0->g.unk184 + 1;
                    player->unk44 = player->unk44 + 1;
                }
                player->unk40 = player->unk44 + (player->unk48 * 2 + player->unk4C * -1);
                fn_1_2FFAC(arg0);
                Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][0], 0.0f, 10.0f, 0);
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                    lbl_1_bss_20[1] = 0x1F6;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                    lbl_1_bss_20[1] = 0x1E2;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                    lbl_1_bss_20[1] = 0x25A;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                    lbl_1_bss_20[1] = 0x2AA;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                    lbl_1_bss_20[1] = 0x282;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                    lbl_1_bss_20[1] = 0x1BA;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                    lbl_1_bss_20[1] = 0x296;
                }
                fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                lbl_1_bss_20[1] = 0;
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(CARDDICE_OF(i)->model4, 1);
                }
                lbl_1_bss_2034.state = 0x10;
                HuAudFXPlay(8);
                if (CARDDICE_OF(0)->face == 3 && CARDDICE_OF(1)->face == 3) {
                    lbl_1_bss_2034.unk4 = 0;
                }
                lbl_1_bss_20[0] = 0;
            }
            if (lbl_1_bss_2034.unk4 == 0x3A) {
                omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xF, 0xC, 0);
            }
            break;
        case 10:
            if (Hu3DMotionEndCheck(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]) != 0) {
                lbl_1_bss_2034.state = 0x14;
            }
            break;
        case 11:
            lbl_1_bss_2034.unk4 = lbl_1_bss_2034.unk4 + 1;
            if ((f32)lbl_1_bss_2034.unk4 == 12.0f / lbl_1_bss_2034.unk1A0) {
                Hu3DModelAttrReset(CARDDICE_OF(0)->model, 1);
            }
            if ((f32)lbl_1_bss_2034.unk4 >= 60.0f / lbl_1_bss_2034.unk1A0) {
                HuAudFXPlay(0x413);
                fn_1_4FBC8(arg0, 0x3E);
                Hu3D3Dto2D(&lbl_1_bss_2034.unk194, 1, &scr);
                {
                    Vec to = { 80.0f, 380.0f, 0.0f };
                    Vec from = scr;
                    fn_1_4F144(0, &from, &to, 0x3C, 0x355, 200.0f);
                }
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
                fn_1_8D04(0x446, CARDDICE_OF(0)->model, 1);
            }
            break;
        case 12:
            fn_1_8D04(0x8446, CARDDICE_OF(0)->model, 1);
            if (fn_1_4F1EC(0, &scr) != 0) {
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].type == 0) {
                    fn_1_502E0(0x18);
                }
                lbl_1_bss_2034.state = 2;
                lbl_1_bss_1C = HuAudFXPlay(0x35C);
                fn_1_8D04(0x2F7, CARDDICE_OF(0)->model, 1);
            }
            {
                Vec out;
                fn_1_4EDB8(&out, lbl_1_bss_2034.unk194, scr.x, scr.y);
                Hu3DData[CARDDICE_OF(0)->model].pos = out;
            }
            CARDDICE_OF(0)->rot.y = CARDDICE_OF(0)->rot.y + 24.0f;
            Hu3DMotionForceSet(CARDDICE_OF(0)->model, "dice_jnt", 0x100, CARDDICE_OF(0)->rot.y);
            break;
        case 13:
            lbl_1_bss_2034.unk4 = lbl_1_bss_2034.unk4 + 1;
            if (!((f32)lbl_1_bss_2034.unk4 < 30.0f / lbl_1_bss_2034.unk1A0)) {
                Vec unused = { 286.0f, 238.0f, 0.0f };
                Vec to = { 210.0f, 90.0f, 0.0f };
                Vec from = scr;
                fn_1_4F144(0, &from, &to, 0x3C, 0x355, 100.0f);
                lbl_1_bss_2034.unk4 = 0;
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
            }
            break;
        case 14:
            if (++lbl_1_bss_2034.unk4 == 0x30) {
                Vec p;
                CARD_2DTO3D(&p, 210.0f, 90.0f, 700.0f);
                fn_1_3ED3C(1, p);
                fn_1_3F380(1, 0, 2);
                fn_1_3F658(1, 0, 7);
                {
                    Vec s = { 0.6f, 0.6f, 0.6f };
                    fn_1_3F6B0(1, 0, s);
                }
            }
            if (fn_1_4F1EC(0, &scr) != 0) {
                arg0->g.unk184 = CARDDICE_OF(0)->face + arg0->g.unk184 + 1;
                espDispOff(lbl_1_bss_2034.spr);
                fn_1_30B00(arg0, 1);
                lbl_1_bss_2034.unk4 = 0;
                lbl_1_bss_2034.state = lbl_1_bss_2034.state + 1;
            }
            espScaleSet(lbl_1_bss_2034.spr, (f32)cos(3.141592653589793 * (f64)(18.0f * (f32)lbl_1_bss_2034.unk4) / 180.0), 1.0f);
            espPosSet(lbl_1_bss_2034.spr, scr.x, scr.y);
            break;
        case 15:
            if (++lbl_1_bss_2034.unk4 >= 0x1E) {
                lbl_1_bss_2034.state = 0x14;
            }
            break;
        case 16:
            if (CARDDICE_OF(0)->face == 3 && CARDDICE_OF(1)->face == 3) {
                if (++lbl_1_bss_2034.unk4 == 0x14) {
                    HuAudFXPlay(8);
                    goto block_237;
                }
            } else {
            block_237:
                lbl_1_bss_12A8.insert[0] = GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo;
                if (arg0->g.unk184 == 1) {
                    msg = 0x40;
                } else {
                    msg = 0x41;
                }
                fn_1_4FBC8(arg0, msg);
                lbl_1_bss_2034.state = 0xA;
            }
            break;
        default:
            for (i = 0; i < 3; i++) {
                if (lbl_1_bss_2034.unkC == 3) {
                    Hu3DLLightKill(CARDDICE_OF(i)->model4, CARDDICE_OF(i)->light);
                    Hu3DModelKill(CARDDICE_OF(i)->model2);
                    Hu3DModelKill(CARDDICE_OF(i)->model3);
                    Hu3DModelKill(CARDDICE_OF(i)->model4);
                }
                Hu3DModelKill(CARDDICE_OF(i)->model);
                fn_1_3F658(0x10, i, 4);
                fn_1_3F278(0x10, i);
            }
            if (lbl_1_bss_2034.unk188 != 0) {
                espKill(lbl_1_bss_2034.spr);
                espDrawNoSet(lbl_1_bss_F9E[0], 0);
                espDrawNoSet(lbl_1_bss_F9E[1], 0);
            }
            lbl_1_bss_2034.state = 0;
            Hu3DLayerHookSet(0xF, NULL);
            return 1;
    }
    Hu3DCamera[1] = Hu3DCamera[0];
    return 0;
}

s32 fn_1_3D780(CARDDICE *arg0)
{
    Vec tbl[6] = {
        { 90.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 90.0f },
        { 0.0f, 0.0f, -90.0f },
        { 0.0f, 0.0f, 180.0f },
        { -90.0f, 0.0f, 0.0f },
    };
    Vec pos;
    f32 end = 84.0f;
    f32 t;

    switch (arg0->state) {
        case 0:
            arg0->rot.x += 50.0f;
            arg0->rot.y += 30.0f;
            arg0->rot.z += 50.0f;
            Hu3DMotionForceSet(arg0->model, "dice_jnt", 0x80, arg0->rot.x);
            Hu3DMotionForceSet(arg0->model, "dice_jnt", 0x100, arg0->rot.y);
            Hu3DMotionForceSet(arg0->model, "dice_jnt", 0x200, arg0->rot.z);
            if (++arg0->time >= arg0->limit) {
                Hu3DMotionSpeedSet(arg0->model, 1.0f);
                arg0->state++;
            }
            break;
        case 1:
            t = Hu3DMotionTimeGet(arg0->model);
            if (t > end) {
                t = end;
                arg0->time = 0;
                arg0->state++;
            }
            if (t <= 47.0f) {
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                p.x = arg0->posA.x + ((0.6f * (t * (arg0->posB.x - arg0->posA.x))) / 47.0f);
                p.y = arg0->posA.y + ((0.6f * (t * (arg0->posB.y - arg0->posA.y))) / 47.0f);
                p.z = arg0->posA.z + ((0.6f * (t * (arg0->posB.z - arg0->posA.z))) / 47.0f);
                pp = &p;
                pos = *pp;
                arg0->rot.x = -(0.7f * (t * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x))) / 47.0f;
                arg0->rot.y = (0.7f * (t * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y))) / 47.0f;
                arg0->rot.z = (0.7f * (t * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z))) / 47.0f;
            } else if (t <= 67.0f) {
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                p.x = arg0->posA.x + (0.6f * (arg0->posB.x - arg0->posA.x));
                p.y = arg0->posA.y + (0.6f * (arg0->posB.y - arg0->posA.y));
                p.z = arg0->posA.z + (0.6f * (arg0->posB.z - arg0->posA.z));
                pp = &p;
                pos = *pp;
                pos.x += (0.25f * ((t - 47.0f) * (arg0->posB.x - arg0->posA.x))) / 20.0f;
                pos.y += (0.25f * ((t - 47.0f) * (arg0->posB.y - arg0->posA.y))) / 20.0f;
                pos.z += (0.25f * ((t - 47.0f) * (arg0->posB.z - arg0->posA.z))) / 20.0f;
                arg0->rot.x = -(0.7f * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x));
                arg0->rot.y = 0.7f * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y);
                arg0->rot.z = 0.7f * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z);
                arg0->rot.x = arg0->rot.x - ((0.2f * ((t - 47.0f) * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x))) / 20.0f);
                arg0->rot.y = arg0->rot.y + ((0.2f * ((t - 47.0f) * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y))) / 20.0f);
                arg0->rot.z = arg0->rot.z + ((0.2f * ((t - 47.0f) * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z))) / 20.0f);
            } else if (t <= 77.0f) {
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                p.x = arg0->posA.x + (0.85f * (arg0->posB.x - arg0->posA.x));
                p.y = arg0->posA.y + (0.85f * (arg0->posB.y - arg0->posA.y));
                p.z = arg0->posA.z + (0.85f * (arg0->posB.z - arg0->posA.z));
                pp = &p;
                pos = *pp;
                pos.x += (0.1f * ((t - 67.0f) * (arg0->posB.x - arg0->posA.x))) / 10.0f;
                pos.y += (0.1f * ((t - 67.0f) * (arg0->posB.y - arg0->posA.y))) / 10.0f;
                pos.z += (0.1f * ((t - 67.0f) * (arg0->posB.z - arg0->posA.z))) / 10.0f;
                arg0->rot.x = -(0.9f * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x));
                arg0->rot.y = 0.9f * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y);
                arg0->rot.z = 0.9f * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z);
                arg0->rot.x = arg0->rot.x - ((0.075f * ((t - 67.0f) * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x))) / 10.0f);
                arg0->rot.y = arg0->rot.y + ((0.075f * ((t - 67.0f) * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y))) / 10.0f);
                arg0->rot.z = arg0->rot.z + ((0.075f * ((t - 67.0f) * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z))) / 10.0f);
            } else {
                Vec p = { 0.0f, 0.0f, 0.0f };
                Vec *pp;
                p.x = arg0->posA.x + (0.95000005f * (arg0->posB.x - arg0->posA.x));
                p.y = arg0->posA.y + (0.95000005f * (arg0->posB.y - arg0->posA.y));
                p.z = arg0->posA.z + (0.95000005f * (arg0->posB.z - arg0->posA.z));
                pp = &p;
                pos = *pp;
                pos.x += (0.049999952f * ((t - 77.0f) * (arg0->posB.x - arg0->posA.x))) / (end - 77.0f);
                pos.y += (0.049999952f * ((t - 77.0f) * (arg0->posB.y - arg0->posA.y))) / (end - 77.0f);
                pos.z += (0.049999952f * ((t - 77.0f) * (arg0->posB.z - arg0->posA.z))) / (end - 77.0f);
                arg0->rot.x = -(0.97499996f * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x));
                arg0->rot.y = 0.97499996f * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y);
                arg0->rot.z = 0.97499996f * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z);
                arg0->rot.x = arg0->rot.x - ((0.025000036f * ((t - 77.0f) * (360.0f * (f32)arg0->cnt[0] + tbl[arg0->face].x))) / (end - 77.0f));
                arg0->rot.y = arg0->rot.y + ((0.025000036f * ((t - 77.0f) * (360.0f * (f32)arg0->cnt[1] + tbl[arg0->face].y))) / (end - 77.0f));
                arg0->rot.z = arg0->rot.z + ((0.025000036f * ((t - 77.0f) * (360.0f * (f32)arg0->cnt[2] + tbl[arg0->face].z))) / (end - 77.0f));
            }
            Hu3DModelPosSetV(arg0->model, &pos);
            Hu3DMotionForceSet(arg0->model, "dice_jnt", 0x80, arg0->rot.x);
            Hu3DMotionForceSet(arg0->model, "dice_jnt", 0x100, arg0->rot.y);
            Hu3DMotionForceSet(arg0->model, "dice_jnt", 0x200, arg0->rot.z);
            if (t == 47.0f || t == 67.0f || t == 77.0f) {
                if ((fn_1_8E88() & 0x2000) != 0) {
                    fn_1_8D04(0x42E, arg0->model, 1);
                } else if (lbl_1_bss_20[9] == 1) {
                    fn_1_8D04(0x444, arg0->model, 1);
                } else {
                    fn_1_8D04(0x44B, arg0->model, 1);
                }
            }
            break;
        case 2:
            return 1;
    }
    return 0;
}

s32 fn_1_3EA44(CARDWORK *arg0)
{
    lbl_1_bss_2034.unk188 = 1;
    if (fn_1_393C4(arg0) == 0) {
        return 0;
    }
    lbl_1_bss_2034.unk188 = 0;
    return 1;
}

CARDFXDEF lbl_1_data_8D8[26] = {
    { 1, 0, 1, lbl_1_bss_201C },
    { 3, 1, 1, lbl_1_bss_1FD4 },
    { 1, 1, 1, lbl_1_bss_1FBC },
    { 1, 0, 0, lbl_1_bss_1FA4 },
    { 4, 1, 0, lbl_1_bss_1F44 },
    { 1, 1, 0, lbl_1_bss_1F2C },
    { 1, 1, 1, lbl_1_bss_1F14 },
    { 1, 1, 1, lbl_1_bss_1EFC },
    { 2, 0, 1, lbl_1_bss_1ECC },
    { 2, 1, 1, lbl_1_bss_1E9C },
    { 2, 1, 1, lbl_1_bss_1E6C },
    { 1, 1, 0, lbl_1_bss_1E54 },
    { 1, 0, 0, lbl_1_bss_1E3C },
    { 1, 0, 0, lbl_1_bss_1E24 },
    { 1, 1, 0, lbl_1_bss_1E0C },
    { 30, 0, 1, lbl_1_bss_1B3C },
    { 3, 1, 1, lbl_1_bss_1AF4 },
    { 5, 1, 1, lbl_1_bss_1A7C },
    { 4, 2, 1, lbl_1_bss_1A1C },
    { 1, 0, 1, lbl_1_bss_1A04 },
    { 1, 0, 1, lbl_1_bss_19EC },
    { 1, 0, 1, lbl_1_bss_19D4 },
    { 1, 1, 1, lbl_1_bss_19BC },
    { 1, 1, 1, lbl_1_bss_19A4 },
    { 1, 1, 1, lbl_1_bss_198C },
    { 1, 1, 1, lbl_1_bss_1974 },
};

CARDCAMPOS lbl_1_data_A78[4] = {
    { { -50.0f, 300.0f, -1200.0f }, { -50.0f, 125.0f, 0.0f } },
    { { -300.0f, 150.0f, -1000.0f }, { -50.0f, 125.0f, -200.0f } },
    { { 300.0f, 150.0f, -1000.0f }, { 0.0f, 125.0f, -200.0f } },
    { { 0.0f, 150.0f, -400.0f }, { 0.0f, 225.0f, 0.0f } },
};

Vec lbl_1_data_AF8[2] = {
    { 1000.0f, 300.0f, -1000.0f },
    { 0.0f, 150.0f, -200.0f },
};

void fn_1_3EAA0(void)
{
    s32 i;
    s32 j;

    fn_1_4E5A4();
    Hu3DLayerHookSet(0xC, fn_1_4E7A8);
    for (i = 0; i < 0x1A; i++) {
        for (j = 0; j < lbl_1_data_8D8[i].count; j++) {
            memset(&lbl_1_data_8D8[i].objs[j], 0, sizeof(CARDFXOBJ));
            lbl_1_data_8D8[i].objs[j].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_344[i], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_data_8D8[i].objs[j].model, -900.0f + 500.0f * (f32)(i % 6), 1000.0f - 500.0f * (f32)(i / 6), 0.0f);
            Hu3DModelRotSet(lbl_1_data_8D8[i].objs[j].model, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(lbl_1_data_8D8[i].objs[j].model, 1);
            Hu3DModelCameraSet(lbl_1_data_8D8[i].objs[j].model, 1);
            Hu3DModelLayerSet(lbl_1_data_8D8[i].objs[j].model, 4);
            lbl_1_data_8D8[i].objs[j].light = -1;
        }
    }
}

s32 fn_1_3ED3C(s32 arg0, Vec arg1)
{
    s32 i;

    for (i = 0; i < lbl_1_data_8D8[arg0].count; i++) {
        if (lbl_1_data_8D8[arg0].objs[i].active == 0) {
            lbl_1_data_8D8[arg0].objs[i].active = 1;
            lbl_1_data_8D8[arg0].objs[i].time = 0;
            Hu3DModelRotSet(lbl_1_data_8D8[arg0].objs[i].model, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(lbl_1_data_8D8[arg0].objs[i].model, 1);
            Hu3DModelLayerSet(lbl_1_data_8D8[arg0].objs[i].model, 4);
            Hu3DModelScaleSet(lbl_1_data_8D8[arg0].objs[i].model, 1.0f, 1.0f, 1.0f);
            if (arg0 == 0x12) {
                Hu3DModelTPLvlSet(lbl_1_data_8D8[arg0].objs[i].model, 0.2f);
                arg1.y -= 12.0f;
            }
            if (arg0 == 4) {
                Hu3DModelAttrSet(lbl_1_data_8D8[arg0].objs[i].model, 0x40000001);
                arg1.y += 150.0f;
            }
            if (arg0 == 3) {
                Hu3DModelAttrSet(lbl_1_data_8D8[arg0].objs[i].model, 0x40000040);
                arg1.y += 100.0f;
            }
            lbl_1_data_8D8[arg0].objs[i].pos = arg1;
            Hu3DModelPosSetV(lbl_1_data_8D8[arg0].objs[i].model, &lbl_1_data_8D8[arg0].objs[i].pos);
            Hu3DModelAttrReset(lbl_1_data_8D8[arg0].objs[i].model, 1);
            if (lbl_1_data_8D8[arg0].motType == 1) {
                Hu3DMotionTimeSet(lbl_1_data_8D8[arg0].objs[i].model, 0.0f);
            } else if (lbl_1_data_8D8[arg0].motType == 0) {
                Hu3DMotionShapeTimeSet(lbl_1_data_8D8[arg0].objs[i].model, 0.0f);
            }
            if (arg0 == 3 || arg0 == 8 || arg0 == 9 || arg0 == 0xB || arg0 == 0xC || arg0 == 0xD || arg0 == 0xE) {
                lbl_1_data_8D8[arg0].objs[i].light = Hu3DLLightCreate(lbl_1_data_8D8[arg0].objs[i].model, Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, 0.0f, 0.0f, -1.0f, 0xFF, 0xFF, 0xFF);
                Hu3DLLightInfinitytSet(lbl_1_data_8D8[arg0].objs[i].model, lbl_1_data_8D8[arg0].objs[i].light);
            }
            if (arg0 == 1 || arg0 == 2) {
                if ((fn_1_8E88() & 0x4000) != 0) {
                    fn_1_8D04(0x42C, lbl_1_data_8D8[arg0].objs[i].model, 1);
                } else {
                    fn_1_8D04(0x319, lbl_1_data_8D8[arg0].objs[i].model, 1);
                }
            }
            return i;
        }
    }
    return -1;
}

void fn_1_3F278(s32 arg0, s32 arg1)
{
    lbl_1_data_8D8[arg0].objs[arg1].active = 0;
    Hu3DModelAttrSet(lbl_1_data_8D8[arg0].objs[arg1].model, 1);
    if (lbl_1_data_8D8[arg0].objs[arg1].light != -1) {
        Hu3DLLightKill(lbl_1_data_8D8[arg0].objs[arg1].model, lbl_1_data_8D8[arg0].objs[arg1].light);
        lbl_1_data_8D8[arg0].objs[arg1].light = -1;
    }
}

void fn_1_3F380(s32 arg0, s32 arg1, s32 arg2)
{
    Hu3DModelCameraSet(lbl_1_data_8D8[arg0].objs[arg1].model, arg2);
}

void fn_1_3F3D8(s32 arg0, s32 arg1, Vec arg2)
{
    if (arg0 == 0x12) {
        arg2.y -= 12.0f;
    }
    if (arg0 == 4) {
        arg2.y += 150.0f;
    }
    if (arg0 == 3) {
        arg2.y += 100.0f;
    }
    Hu3DModelPosSetV(lbl_1_data_8D8[arg0].objs[arg1].model, &arg2);
}

void fn_1_3F498(s32 arg0, s32 arg1, Vec arg2)
{
    Hu3DModelRotSetV(lbl_1_data_8D8[arg0].objs[arg1].model, &arg2);
}

void fn_1_3F4EC(s32 arg0, s32 arg1, u32 arg2)
{
    Hu3DModelAttrSet(lbl_1_data_8D8[arg0].objs[arg1].model, arg2);
}

void fn_1_3F540(s32 arg0, s32 arg1, u32 arg2)
{
    Hu3DModelAttrReset(lbl_1_data_8D8[arg0].objs[arg1].model, arg2);
}

void fn_1_3F594(s32 arg0, s32 arg1, f32 arg2)
{
    if (lbl_1_data_8D8[arg0].motType == 1) {
        Hu3DMotionSpeedSet(lbl_1_data_8D8[arg0].objs[arg1].model, arg2);
    } else if (lbl_1_data_8D8[arg0].motType == 0) {
        Hu3DMotionShapeSpeedSet(lbl_1_data_8D8[arg0].objs[arg1].model, arg2);
    }
}

void fn_1_3F658(s32 arg0, s32 arg1, s32 arg2)
{
    Hu3DModelLayerSet(lbl_1_data_8D8[arg0].objs[arg1].model, arg2);
}

void fn_1_3F6B0(s32 arg0, s32 arg1, Vec arg2)
{
    Hu3DModelScaleSet(lbl_1_data_8D8[arg0].objs[arg1].model, arg2.x, arg2.y, arg2.z);
}

s32 fn_1_3F714(s32 arg0, s32 arg1)
{
    return lbl_1_data_8D8[arg0].objs[arg1].active ^ 1;
}

void fn_1_3F73C(void)
{
    Vec dir;
    Mtx mtx;
    f32 t;
    f32 end;
    s32 i;
    s32 j;

    for (i = 0; i < 0x1A; i++) {
        for (j = 0; j < lbl_1_data_8D8[i].count; j++) {
            if (lbl_1_data_8D8[i].objs[j].active != 0) {
                if (++lbl_1_data_8D8[i].objs[j].time >= 3) {
                    if (i == 3 || i == 4 || i == 0x13 || i == 0x14 || i == 0x15) {
                        PSVECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &dir);
                        PSVECNormalize(&dir, &dir);
                        t = (f32)(180.0 * (atan2(dir.x, dir.z) / M_PI));
                        Hu3DData[lbl_1_data_8D8[i].objs[j].model].rot.y = t;
                        PSMTXIdentity(mtx);
                        PSMTXRotRad(mtx, 'y', 0.017453292f * -t);
                        PSMTXMultVec(mtx, &dir, &dir);
                        t = (f32)-(180.0 * (atan2(dir.y, dir.z) / M_PI));
                        if (t < -45.0f) {
                            t = -45.0f;
                        }
                        Hu3DData[lbl_1_data_8D8[i].objs[j].model].rot.x = t;
                    }
                    if (lbl_1_data_8D8[i].motType == 1) {
                        if (Hu3DMotionEndCheck(lbl_1_data_8D8[i].objs[j].model) != 0) {
                            lbl_1_data_8D8[i].objs[j].active = 0;
                        }
                    } else if (lbl_1_data_8D8[i].motType == 0) {
                        t = Hu3DData[lbl_1_data_8D8[i].objs[j].model].motShapeWork.time;
                        end = Hu3DMotionShapeMaxTimeGet(lbl_1_data_8D8[i].objs[j].model);
                        if (t >= end) {
                            lbl_1_data_8D8[i].objs[j].active = 0;
                        }
                    }
                    if (lbl_1_data_8D8[i].objs[j].active == 0 && lbl_1_data_8D8[i].autoKill == 1) {
                        lbl_1_data_8D8[i].objs[j].active = 0;
                        Hu3DModelAttrSet(lbl_1_data_8D8[i].objs[j].model, 1);
                        if (lbl_1_data_8D8[i].objs[j].light != -1) {
                            Hu3DLLightKill(lbl_1_data_8D8[i].objs[j].model, lbl_1_data_8D8[i].objs[j].light);
                            lbl_1_data_8D8[i].objs[j].light = -1;
                        }
                    }
                }
            }
        }
    }
}

void fn_1_3FBB0(f32 arg0, f32 arg1, f32 arg2)
{
    s32 i;
    s32 j;

    for (i = 0; i < 0x1A; i++) {
        for (j = 0; j < lbl_1_data_8D8[i].count; j++) {
            Hu3DModelAmbSet(lbl_1_data_8D8[i].objs[j].model, arg0, arg1, arg2);
        }
    }
}

s32 fn_1_3FC50(CARDWORK *arg0)
{
    switch (lbl_1_bss_1168[2]) {
        case 0:
            memset(&lbl_1_bss_18DC, 0, sizeof(CARDSTAT18DC));
            lbl_1_bss_1168[2]++;
            break;
        case 1:
            fn_1_3FDF0(arg0);
            break;
        case 2:
            fn_1_40F14(arg0);
            break;
        case 3:
            fn_1_414AC(arg0);
            break;
        case 4:
            fn_1_424A0(arg0);
            break;
        default:
            lbl_1_bss_1168[2] = 0;
            return 1;
    }
    Hu3DCamera[1] = Hu3DCamera[0];
    return 0;
}

void fn_1_3FD5C(void)
{
    Hu3DModelAttrReset(lbl_1_bss_18DC.model[1], 1);
    Hu3DModelPosSetV(lbl_1_bss_18DC.model[1], &Hu3DData[lbl_1_bss_18DC.model[0]].pos);
    Hu3DMotionTimeSet(lbl_1_bss_18DC.model[1], 0.0f);
    fn_1_8D04(0x319, lbl_1_bss_18DC.model[1], 2);
}

// NONMATCHING: logic and call order match; the original keeps more values in callee-saved registers (_savegpr_17, inline-helper pointers) and a 0x10 larger frame
// VARS OK: flagged spot is the hidden pointer temp of a by-value Vec argument (r28/r27/r20/r19); the original gives
// each temp its own register in a different order, same Vec values copied to the same call arguments.
void fn_1_3FDF0(CARDWORK *arg0)
{
    Mtx mtx;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec sub;
    Vec v;
    CARDPLAYER *player;
    f32 t;
    s32 i;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_18DC.state) {
        case 0:
            lbl_1_bss_18DC.unk60 = 0;
            lbl_1_bss_18DC.unk5C = -1;
            fn_1_9C74(&lbl_1_bss_18DC.pos, player->row, player->col, 1, 1);
            lbl_1_bss_18DC.pos.x = lbl_1_bss_18DC.pos.x + -50.0f;
            for (i = 0; i < 3; i++) {
                lbl_1_bss_18DC.model2[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[i + 0x21], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSet(lbl_1_bss_18DC.model2[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_18DC.model2[i], 1);
                Hu3DModelAttrSet(lbl_1_bss_18DC.model2[i], 0x400000);
                Hu3DModelLayerSet(lbl_1_bss_18DC.model2[i], 7);
                Hu3DModelCameraSet(lbl_1_bss_18DC.model2[i], 2);
                Hu3DModelScaleSet(lbl_1_bss_18DC.model2[i], 0.0625f, 0.0375f, 0.0625f);
            }
            for (i = 0; i < 3; i++) {
                lbl_1_bss_18DC.model[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3AC[i], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSetV(lbl_1_bss_18DC.model[i], &lbl_1_bss_18DC.pos);
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[i], 0x40000003);
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[i], 1);
                Hu3DModelLayerSet(lbl_1_bss_18DC.model[i], 3);
                Hu3DModelCameraSet(lbl_1_bss_18DC.model[i], 1);
            }
            Hu3DModelPosSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.pos.x, lbl_1_bss_18DC.pos.y - 50.0f, lbl_1_bss_18DC.pos.z);
            Hu3DModelCameraSet(lbl_1_bss_18DC.model[2], 2);
            Hu3DModelScaleSet(lbl_1_bss_18DC.model[2], 1.0f, 1.0f, 1.0f);
            Hu3DModelMatHookSet(lbl_1_bss_18DC.model[2], fn_1_4E8E8);
            for (i = 0; i < 6; i++) {
                lbl_1_bss_18DC.motion[i] = Hu3DJointMotion(lbl_1_bss_18DC.model[0], HuDataSelHeapReadNum(lbl_1_data_3B8[i], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DMotionSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[0]);
            Hu3DModelAttrReset(lbl_1_bss_18DC.model[2], 1);
            v.x = Hu3DCamera[0].pos.x;
            v.y = Hu3DCamera[0].pos.y;
            v.z = Hu3DCamera[0].pos.z;
            v.y = v.y - 1400.0f;
            fn_1_317F0(&Hu3DCamera[0].pos, &v, &Hu3DCamera[0].target, &Hu3DCamera[0].target);
            lbl_1_bss_18DC.light = Hu3DLLightCreate(lbl_1_bss_18DC.model[0], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
            Hu3DLLightInfinitytSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.light);
            Hu3DLLightStaticSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.light, 1);
            Hu3DModelScaleSet(lbl_1_bss_18DC.model[1], 0.9f, 0.9f, 0.9f);
            Hu3DModelCameraSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 2);
            lbl_1_bss_18DC.state++;
            fn_1_8D04(0x449, lbl_1_bss_478[player->row][player->col], 1);
            break;
        case 1:
            lbl_1_bss_18DC.timer = lbl_1_bss_18DC.timer + 2;
            if (lbl_1_bss_18DC.timer > 0x5A) {
                lbl_1_bss_18DC.timer = 0x5A;
            }
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec *pa = &a;
                Vec b;
                a.z = 0.0015f * (f32)lbl_1_bss_18DC.timer;
                b = *pa;
                {
                    Vec c = { 0.0f, 0.0f, 0.0f };
                    Vec *pc = &c;
                    Vec d;
                    c.z = 0.0015f * (f32)lbl_1_bss_18DC.timer;
                    d = *pc;
                    fn_1_4E848(&d, &b);
                }
            }
            if (fn_1_318E4() != 0) {
                lbl_1_bss_18DC.timer = 0x5A;
                Hu3DModelAttrReset(lbl_1_bss_18DC.model[0], 0x40000003);
                Hu3DModelAttrReset(lbl_1_bss_18DC.model[0], 1);
                Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 3);
                Hu3DMotionTimeSet(lbl_1_bss_18DC.model[0], 0.0f);
                lbl_1_bss_18DC.pos2.x = lbl_1_bss_18DC.pos.x;
                lbl_1_bss_18DC.pos2.y = lbl_1_bss_18DC.pos.y;
                lbl_1_bss_18DC.pos2.z = lbl_1_bss_18DC.pos.z;
                lbl_1_bss_18DC.state++;
            }
            break;
        case 2:
            if (lbl_1_bss_18DC.timer == 0x50) {
                fn_1_8D04(0x419, lbl_1_bss_478[player->row][player->col], 1);
            }
            lbl_1_bss_18DC.timer = lbl_1_bss_18DC.timer - 1;
            if (Hu3DMotionEndCheck(lbl_1_bss_18DC.model[0]) == 0) {
                lbl_1_bss_18DC.pos2.y = 150.0f - 200.0f * fn_1_4EEA0(0, (f32)lbl_1_bss_18DC.timer / 90.0f);
            }
            Hu3DModelPosSetV(lbl_1_bss_18DC.model[0], &lbl_1_bss_18DC.pos2);
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec *pa = &a;
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec *pc = &c;
                Vec d;
                a.z = 0.0015f * (f32)lbl_1_bss_18DC.timer;
                b = *pa;
                c.z = 0.0015f * (f32)lbl_1_bss_18DC.timer;
                d = *pc;
                fn_1_4E848(&d, &b);
            }
            if (lbl_1_bss_18DC.timer == 0x3C) {
                Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 2);
            }
            if (lbl_1_bss_18DC.timer <= 0) {
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[2], 1);
                Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 1);
                lbl_1_bss_18DC.camPos.x = Hu3DCamera[0].pos.x;
                lbl_1_bss_18DC.camPos.y = Hu3DCamera[0].pos.y;
                lbl_1_bss_18DC.camPos.z = Hu3DCamera[0].pos.z;
                PSVECSubtract(&Hu3DData[lbl_1_bss_18DC.model[0]].pos, &Hu3DCamera[0].pos, &sub);
                lbl_1_bss_18DC.dist = PSVECMag(&sub);
                PSVECSubtract(&Hu3DCamera[0].target, &Hu3DCamera[0].pos, &v);
                PSVECNormalize(&v, &v);
                PSVECScale(&v, &v, lbl_1_bss_18DC.dist);
                PSVECAdd(&v, &Hu3DCamera[0].pos, &Hu3DCamera[0].target);
                lbl_1_bss_18DC.unk58 = 0;
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_18DC.unk58 = arg0->player[i].unk44 + (arg0->player[i].unk48 + arg0->player[i].unk4C + lbl_1_bss_18DC.unk58);
                }
                lbl_1_bss_18DC.unk58 = lbl_1_bss_18DC.unk58 - (arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk44 + (arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk48 + arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk4C));
                Hu3DMotionShiftSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[5], 0.0f, 10.0f, 0x40000001);
                for (i = 0; i < 4; i++) {
                    if ((arg0->player[i].flags & 0x200) == 0) {
                        if ((arg0->player[i].flags & 2) != 0) {
                            fn_1_3F4EC(3, arg0->player[i].unk56, 1);
                        }
                        if ((arg0->player[i].flags & 4) != 0) {
                            fn_1_3F4EC(4, arg0->player[i].unk56, 1);
                        }
                    }
                }
                if (player->angle != 180.0f) {
                    if ((player->flags & 2) != 0) {
                        fn_1_3F540(3, player->unk56, 1);
                    }
                    if ((player->flags & 4) != 0) {
                        fn_1_3F540(4, player->unk56, 1);
                    }
                }
                lbl_1_bss_18DC.timer = 0;
                lbl_1_bss_18DC.state++;
            }
            break;
        case 3:
            t = 1.0f - ((f32)lbl_1_bss_18DC.timer / 60.0f);
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(lbl_1_bss_468[i], t, t, t);
                }
            }
            if (player->angle != 180.0f) {
                Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
            }
            lbl_1_bss_18DC.timer = lbl_1_bss_18DC.timer + 1;
            PSVECSubtract(&lbl_1_bss_18DC.camPos, &Hu3DCamera[0].target, &v);
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'x', 0.017453292f * (85.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_18DC.timer / 60.0f)));
            PSMTXMultVec(mtx, &v, &v);
            PSVECAdd(&v, &Hu3DCamera[0].target, &Hu3DCamera[0].pos);
            if ((f32)lbl_1_bss_18DC.timer >= 60.0f) {
                fn_1_8D04(0x272, lbl_1_bss_478[player->row][player->col], 1);
                lbl_1_bss_18DC.state = 0;
                lbl_1_bss_12A8.unk28 = 0x3C;
                fn_1_4FBC8(arg0, 0x12);
                if (lbl_1_bss_18DC.unk58 == 0) {
                    lbl_1_bss_18DC.timer = lbl_1_bss_18DC.state = 0;
                    lbl_1_bss_12A8.unk28 = 0x3C;
                    fn_1_4FBC8(arg0, 0x13);
                    lbl_1_bss_1168[2] = 4;
                } else {
                    lbl_1_bss_1168[2] = 2;
                }
            }
            Hu3DModelCameraSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
            break;
    }
    Hu3DCamera[1] = Hu3DCamera[0];
}

void fn_1_40F14(CARDWORK *arg0)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    s32 cnt;
    s32 i;
    s32 r;

    switch (lbl_1_bss_18DC.state) {
        case 0:
            Hu3DMotionShiftSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[1], 0.0f, 40.0f, 0);
            Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 2);
            Hu3DZClearLayerSet(0xF);
            lbl_1_bss_18DC.state++;
            return;
        case 1:
            if (lbl_1_bss_18DC.motion[1] == Hu3DData[lbl_1_bss_18DC.model[0]].motId) {
                if (Hu3DMotionTimeGet(lbl_1_bss_18DC.model[0]) >= 115.0f) {
                    Hu3DModelAttrReset(lbl_1_bss_18DC.model[1], 0x40000003);
                    Hu3DModelAttrReset(lbl_1_bss_18DC.model[1], 1);
                    Hu3DModelPosSetV(lbl_1_bss_18DC.model[1], &Hu3DData[lbl_1_bss_18DC.model[0]].pos);
                    Hu3DMotionTimeSet(lbl_1_bss_18DC.model[1], 0.0f);
                    lbl_1_bss_18DC.state++;
                    fn_1_8D04(0x319, lbl_1_bss_18DC.model[1], 2);
                    return;
                }
            }
            break;
        case 2:
            cnt = 0; // dead store in the original (cnt is unused in this case)
            if (Hu3DMotionTimeGet(lbl_1_bss_18DC.model[0]) >= 118.0f) {
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[0], 1);
                Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 1);
                Hu3DLayerHookSet(0xF, NULL);
                cnt++; // dead (see above)
            }
            if (Hu3DMotionTimeGet(lbl_1_bss_18DC.model[1]) >= 12.0f) {
                lbl_1_bss_18DC.timer = 0;
                lbl_1_bss_18DC.state++;
                lbl_1_bss_BF4 = Hu3DData[lbl_1_bss_18DC.model[0]].pos;
                lbl_1_bss_C00 = 0.38f;
                lbl_1_bss_BE8 = lbl_1_bss_18DC.model[1];
                lbl_1_bss_1168[1] = 0;
                return;
            }
            break;
        case 3:
            r = fn_1_227A4(0, arg0);
            if (r != 0) {
                if (r == 1) {
                    lbl_1_bss_18DC.unk60 = 1;
                }
                lbl_1_bss_18DC.timer = 0;
                lbl_1_bss_18DC.state++;
                return;
            }
            break;
        case 4:
            if (Hu3DMotionTimeGet(lbl_1_bss_18DC.model[1]) >= 10.0f) {
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_1050[i], 1);
                }
                Hu3DMotionSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[2]);
                Hu3DModelAttrReset(lbl_1_bss_18DC.model[0], 1);
                Hu3DMotionTimeSet(lbl_1_bss_18DC.model[0], 0.0f);
                lbl_1_bss_18DC.state++;
                fn_1_8D04(0x319, lbl_1_bss_18DC.model[1], 2);
                return;
            }
            break;
        case 5:
            cnt = 0;
            if (Hu3DMotionEndCheck(lbl_1_bss_18DC.model[0]) != 0) {
                cnt += 1;
            }
            if (Hu3DMotionEndCheck(lbl_1_bss_18DC.model[1]) != 0) {
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[1], 1);
                cnt += 1;
            }
            if (cnt == 2) {
                lbl_1_bss_18DC.timer = lbl_1_bss_18DC.state = 0;
                if (lbl_1_bss_18DC.unk5C != -1) {
                    lbl_1_bss_1168[2] = 3;
                    return;
                }
                Hu3DMotionShiftSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[5], 0.0f, 10.0f, 0x40000001);
                if (lbl_1_bss_18DC.unk60 == 0) {
                    lbl_1_bss_12A8.unk28 = 0x3C;
                    fn_1_4FBC8(arg0, 0x14);
                }
                lbl_1_bss_1168[2] = 4;
            }
            break;
    }
}

void fn_1_4149C(s32 arg0)
{
    lbl_1_bss_18DC.unk5C = arg0;
}

// NONMATCHING: logic and call order match; register allocation differs (original _savegpr_19, hidden by-value Vec pointers)
void fn_1_414AC(CARDWORK *arg0)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec pos;
    Vec v;
    Vec out;
    f32 t;
    s32 i;
    s32 j;

    switch (lbl_1_bss_18DC.state) {
        case 0:
            lbl_1_bss_18DC.unk60 = 1;
            Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 2);
            Hu3DMotionShiftSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[4], 0.0f, 10.0f, 0);
            lbl_1_bss_18DC.timer = 0;
            for (i = 1; i < 4; i++) {
                if ((&arg0->player[lbl_1_bss_18DC.unk5C].unk40)[i] != 0) {
                    lbl_1_bss_18DC.unk58 = i - 1;
                    break;
                }
            }
            lbl_1_bss_18DC.light2 = Hu3DLLightCreate(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, 0.0f, 0.0f, -1.0f, 0xFF, 0xFF, 0xFF);
            Hu3DLLightInfinitytSet(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], lbl_1_bss_18DC.light2);
            Hu3DLLightStaticSet(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], lbl_1_bss_18DC.light2, 1);
            Hu3DModelAttrReset(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], 1);
            Hu3DModelRotSet(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], 90.0f, 0.0f, 0.0f);
            i = 0;
            while (1) { if (arg0->g.idx[i] == lbl_1_bss_18DC.unk5C) { break; }
                i++;
            }
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec *pa;
                a.x = lbl_1_data_528[i].x - 7.0f;
                a.y = lbl_1_data_528[i].y - 12.0f;
                pa = &a;
                pos = *pa;
            }
            j = 0;
            while (1) { if (arg0->g.idx[j] == arg0->g.idx[arg0->g.curPlayer]) { break; }
                j++;
            }
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec *pa;
                Vec b;
                Vec to;
                Vec from;
                Vec *pto;
                Vec *pfrom;
                a.x = lbl_1_data_528[j].x - 7.0f;
                a.y = lbl_1_data_528[j].y - 12.0f;
                pa = &a;
                b = *pa;
                to = b;
                pto = &to;
                from = pos;
                pfrom = &from;
                fn_1_4F144(0, pfrom, pto, 0x78, 0x155, 420.0f);
            }
            lbl_1_bss_18DC.timer = 0;
            lbl_1_bss_18DC.state++;
            /* fallthrough */
        case 1:
            if (lbl_1_bss_18DC.timer == 4) {
                fn_1_8D04(0x456, lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], 1);
            } else {
                fn_1_8D04(0x8456, lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], 1);
            }
            if (fn_1_4F1EC(0, &pos) != 0) {
                Hu3DModelAttrSet(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], 1);
                (&arg0->player[lbl_1_bss_18DC.unk5C].unk40)[lbl_1_bss_18DC.unk58 + 1]--;
                (&arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk40)[lbl_1_bss_18DC.unk58 + 1]++;
                arg0->player[lbl_1_bss_18DC.unk5C].unk40 = arg0->player[lbl_1_bss_18DC.unk5C].unk44 + (arg0->player[lbl_1_bss_18DC.unk5C].unk48 * 2 + arg0->player[lbl_1_bss_18DC.unk5C].unk4C * -1);
                arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk40 = arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk44 + (arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk48 * 2 + arg0->player[arg0->g.idx[arg0->g.curPlayer]].unk4C * -1);
                if (lbl_1_bss_18DC.unk58 != 2) {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][0], 0.0f, 10.0f, 0);
                    Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_18DC.unk5C], lbl_1_bss_430[lbl_1_bss_18DC.unk5C][1], 0.0f, 10.0f, 0);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x1F6;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1E2;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x25A;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2AA;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x282;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1BA;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x296;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                } else {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][1], 0.0f, 10.0f, 0);
                    Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_18DC.unk5C], lbl_1_bss_430[lbl_1_bss_18DC.unk5C][0], 0.0f, 10.0f, 0);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x200;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1EC;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x264;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2B4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x28C;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1C4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x2A0;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                }
                fn_1_2FFAC(arg0);
                HuAudFXPlay(8);
                if (lbl_1_bss_18DC.unk58 == 1) {
                    lbl_1_bss_18DC.timer = 0;
                }
                lbl_1_bss_18DC.state++;
            }
            t = fn_1_4EEA0(5, (f32)lbl_1_bss_18DC.timer / 120.0f);
            Hu3DData[lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58]].rot.y += 30.0f - 26.0f * t;
            Hu3DModelScaleSet(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], 0.0625f * (1.0f + 3.0f * t), 0.0375f * (1.0f + 3.0f * t), 0.0625f * (1.0f + 3.0f * t));
            lbl_1_bss_18DC.timer++;
            v.x = Hu3DCamera[0].pos.x;
            v.y = Hu3DCamera[0].pos.y;
            v.z = Hu3DCamera[0].pos.z;
            v.z -= lbl_1_bss_18DC.dist;
            fn_1_4EDB8(&out, v, pos.x, pos.y);
            Hu3DData[lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58]].pos = out;
            break;
        case 2:
            if (lbl_1_bss_18DC.unk58 == 1) {
                if (++lbl_1_bss_18DC.timer == 0x14) {
                    HuAudFXPlay(8);
                }
                if (lbl_1_bss_18DC.timer >= 0x14) {
                    goto block_61;
                }
            } else {
            block_61:
                if (Hu3DMotionEndCheck(lbl_1_bss_18DC.model[0]) != 0) {
                    Hu3DMotionShiftSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[5], 0.0f, 10.0f, 0x40000001);
                    Hu3DLLightKill(lbl_1_bss_18DC.model2[lbl_1_bss_18DC.unk58], lbl_1_bss_18DC.light2);
                    Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 1);
                    lbl_1_bss_18DC.timer = lbl_1_bss_18DC.state = 0;
                    lbl_1_bss_1168[2] = 4;
                }
            }
            break;
    }
    Hu3DCamera[1] = Hu3DCamera[0];
}

// NONMATCHING: logic and call order match; register allocation differs (original _savegpr_19, hidden by-value Vec pointers), frame 0xD0 vs 0xC0
// VARS OK: flagged spot is the hidden pointer temp of a by-value Vec argument (r28/r27/r22); same Vec values copied to
// the same call arguments, only the temps' register order differs.
void fn_1_424A0(CARDWORK *arg0)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    CARDPLAYER *player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    f32 t;
    s32 i;
    Vec *pa1;
    Vec *pc1;
    Vec *pa2;
    Vec *pc2;

    switch (lbl_1_bss_18DC.state) {
        case 0:
            if (lbl_1_bss_18DC.unk60 == 1) {
                fn_1_8D04(0x272, lbl_1_bss_478[player->row][player->col], 1);
                lbl_1_bss_12A8.unk28 = 0x3C;
                fn_1_4FBC8(arg0, 0x15);
            }
            lbl_1_bss_18DC.timer = 0;
            lbl_1_bss_18DC.state++;
            lbl_1_bss_18DC.pos2 = Hu3DData[lbl_1_bss_18DC.model[0]].pos;
            lbl_1_bss_18DC.camTarget = Hu3DCamera[0].target;
            lbl_1_bss_18DC.camPos = Hu3DCamera[0].pos;
            Hu3DMotionShiftSet(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.motion[3], 0.0f, 25.0f, 0x40000001);
            Hu3DModelAttrReset(lbl_1_bss_18DC.model[2], 1);
            Hu3DModelPosSet(lbl_1_bss_18DC.model[2], lbl_1_bss_18DC.pos.x, lbl_1_bss_18DC.pos.y, lbl_1_bss_18DC.pos.z);
            Hu3DModelCameraSet(lbl_1_bss_18DC.model[0], 3);
            fn_1_8D04(0x449, lbl_1_bss_478[player->row][player->col], 1);
            return;
        case 1:
            if (lbl_1_bss_18DC.timer == 0xA) {
                fn_1_8D04(0x41A, lbl_1_bss_478[player->row][player->col], 1);
            }
            if (lbl_1_bss_18DC.timer <= 0x5A) {
                Hu3DCamera[0].target.y = lbl_1_bss_18DC.camTarget.y - 50.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_18DC.timer / 90.0f);
                Hu3DCamera[0].pos.y = lbl_1_bss_18DC.camPos.y + 50.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_18DC.timer / 90.0f);
            }
            Hu3DCamera[1] = Hu3DCamera[0];
            lbl_1_bss_18DC.timer++;
            lbl_1_bss_18DC.pos2.y = lbl_1_bss_18DC.pos2.y - 1.5f;
            Hu3DModelPosSetV(lbl_1_bss_18DC.model[0], &lbl_1_bss_18DC.pos2);
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec d;
                pa1 = &a;
                a.z = 0.001f * (f32)lbl_1_bss_18DC.timer;
                b = *pa1;
                pc1 = &c;
                c.z = 0.001f * (f32)lbl_1_bss_18DC.timer;
                d = *pc1;
                fn_1_4E848(&d, &b);
            }
            if (lbl_1_bss_18DC.timer >= 0x78) {
                lbl_1_bss_18DC.timer = 0x78;
                lbl_1_bss_18DC.state++;
                return;
            }
            return;
        case 2:
            lbl_1_bss_18DC.timer--;
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec d;
                pa2 = &a;
                a.z = 0.001f * (f32)lbl_1_bss_18DC.timer;
                b = *pa2;
                pc2 = &c;
                c.z = 0.001f * (f32)lbl_1_bss_18DC.timer;
                d = *pc2;
                fn_1_4E848(&d, &b);
            }
            if (lbl_1_bss_18DC.timer <= 0) {
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[2], 1);
                Hu3DModelAttrSet(lbl_1_bss_18DC.model[0], 1);
                lbl_1_bss_18DC.timer = 0;
                Hu3DLLightKill(lbl_1_bss_18DC.model[0], lbl_1_bss_18DC.light);
                Hu3DMotionSet(lbl_1_bss_18DC.model[0], -1);
                for (i = 0; i < 6; i++) {
                    Hu3DMotionKill(lbl_1_bss_18DC.motion[i]);
                }
                for (i = 0; i < 3; i++) {
                    Hu3DModelKill(lbl_1_bss_18DC.model2[i]);
                }
                for (i = 0; i < 3; i++) {
                    Hu3DModelKill(lbl_1_bss_18DC.model[i]);
                }
                lbl_1_bss_18DC.state++;
                return;
            }
            break;
        case 3:
            lbl_1_bss_18DC.timer++;
            t = (f32)lbl_1_bss_18DC.timer / 30.0f;
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(lbl_1_bss_468[i], t, t, t);
                }
            }
            if (player->angle != 180.0f) {
                Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
            }
            if (lbl_1_bss_18DC.timer >= 0x1E) {
                for (i = 0; i < 4; i++) {
                    if ((arg0->player[i].flags & 0x200) == 0) {
                        if ((arg0->player[i].flags & 2) != 0) {
                            fn_1_3F540(3, arg0->player[i].unk56, 1);
                        }
                        if ((arg0->player[i].flags & 4) != 0) {
                            fn_1_3F540(4, arg0->player[i].unk56, 1);
                        }
                        Hu3DModelScaleSet(lbl_1_bss_468[i], 1.0f, 1.0f, 1.0f);
                    }
                }
                fn_1_317F0(&Hu3DCamera[0].pos, &Hu3DCamera[0].pos, &Hu3DCamera[0].target, &Hu3DCamera[0].target);
                lbl_1_bss_18DC.state = 0;
                lbl_1_bss_1168[2]++;
            }
            break;
    }
}

// Card use: "move a stat card" sequence (state machine on lbl_1_bss_1168[1])
// NONMATCHING: block order of the angle chains and the hidden Vec temporaries/pointer registers differ
s32 fn_1_42EDC(CARDWORK *arg0)
{
    s32 ret = 0;
    Vec v = { 0.0f, 1.0f, 0.0f };
    Mtx mtx;
    Vec v2;
    CARDPLAYER *player;
    s32 i;
    s32 k;
    s32 total;
    s32 rnd;
    f32 t;
    s32 vib;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_1168[1]) {
        case 0:
            lbl_1_bss_1848.light[2] = -1;
            lbl_1_bss_1848.light[1] = -1;
            lbl_1_bss_1848.light[0] = -1;
            lbl_1_bss_1848.kind = -1;
            fn_1_9C74(&lbl_1_bss_1848.pos, player->row, player->col, 1, 1);
            lbl_1_bss_1848.pos.x = lbl_1_bss_1848.pos.x + -50.0f;
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
            v = lbl_1_data_A78[0].pos;
            v2 = lbl_1_data_A78[0].target;
            PSMTXMultVec(mtx, &v, &v);
            PSVECAdd(&lbl_1_bss_1848.pos, &v, &v);
            PSMTXMultVec(mtx, &v2, &v2);
            PSVECAdd(&lbl_1_bss_1848.pos, &v2, &v2);
            fn_1_317F0(&Hu3DCamera[0].pos, &v, &Hu3DCamera[0].target, &v2);
            {
                Vec z = { 0.0f, 0.0f, 1.0f };
                v = z;
            }
            PSMTXMultVec(mtx, &v, &v);
            for (i = 0; i < 3; i++) {
                lbl_1_bss_1848.model2[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[i + 0x21], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSet(lbl_1_bss_1848.model2[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_1848.model2[i], 1);
                Hu3DModelLayerSet(lbl_1_bss_1848.model2[i], 3);
                Hu3DModelCameraSet(lbl_1_bss_1848.model2[i], 1);
                Hu3DModelScaleSet(lbl_1_bss_1848.model2[i], 0.5f, 0.3f, 0.5f);
            }
            for (i = 0; i < 3; i++) {
                lbl_1_bss_1848.model[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D0[i], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSet(lbl_1_bss_1848.model[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_1848.model[i], 0x40000003);
                Hu3DModelAttrSet(lbl_1_bss_1848.model[i], 1);
                Hu3DModelLayerSet(lbl_1_bss_1848.model[i], 3);
                Hu3DModelCameraSet(lbl_1_bss_1848.model[i], 1);
            }
            Hu3DModelCameraSet(lbl_1_bss_1848.model[2], 2);
            Hu3DModelMatHookSet(lbl_1_bss_1848.model[2], fn_1_4E8E8);
            for (i = 0; i < 4; i++) {
                lbl_1_bss_1848.motion[i] = Hu3DJointMotion(lbl_1_bss_1848.model[0], HuDataSelHeapReadNum(lbl_1_data_3DC[i], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DMotionSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.motion[0]);
            lbl_1_bss_1848.light[0] = Hu3DLLightCreate(lbl_1_bss_478[player->row][player->col], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, v.x, v.y, v.z, 0xFF, 0xFF, 0xFF);
            Hu3DLLightInfinitytSet(lbl_1_bss_478[player->row][player->col], lbl_1_bss_1848.light[0]);
            Hu3DLLightStaticSet(lbl_1_bss_478[player->row][player->col], lbl_1_bss_1848.light[0], 1);
            lbl_1_bss_1848.light[1] = Hu3DLLightCreate(lbl_1_bss_1848.model[0], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, v.x, v.y, v.z, 0xFF, 0xFF, 0xFF);
            Hu3DLLightInfinitytSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.light[1]);
            Hu3DLLightStaticSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.light[1], 1);
            Hu3DModelPosSetV(lbl_1_bss_1848.model[0], &lbl_1_bss_1848.pos);
            Hu3DModelPosSetV(lbl_1_bss_1848.model[2], &lbl_1_bss_1848.pos);
            Hu3DMotionSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.motion[0]);
            Hu3DModelCameraSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 2);
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    if ((arg0->player[i].flags & 2) != 0) {
                        k = arg0->player[i].unk56;
                        fn_1_3F4EC(3, k, 1);
                    }
                    if ((arg0->player[i].flags & 4) != 0) {
                        k = arg0->player[i].unk56;
                        fn_1_3F4EC(4, k, 1);
                    }
                }
            }
            if ((player->flags & 2) != 0) {
                k = player->unk56;
                fn_1_3F540(3, k, 1);
            }
            if ((player->flags & 4) != 0) {
                k = player->unk56;
                fn_1_3F540(4, k, 1);
            }
            if (player->angle == 0.0f) {
                lbl_1_bss_1848.camPos.x = Hu3DCamera[0].pos.x;
                lbl_1_bss_1848.camPos.y = Hu3DCamera[0].pos.y;
                lbl_1_bss_1848.camPos.z = Hu3DCamera[0].pos.z;
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1] = 0x64;
            } else {
                lbl_1_bss_1168[1]++;
            }
            break;
        case 1:
            lbl_1_bss_1848.timer++;
            t = 1.0f - ((f32)lbl_1_bss_1848.timer / 60.0f);
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(lbl_1_bss_468[i], t, t, t);
                }
            }
            Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
            if (fn_1_318E4() != 0) {
                lbl_1_bss_1848.timer = 0;
                {
                    Vec z = { 0.0f, 0.0f, 0.0f };
                    lbl_1_bss_1848.rot.x = z.x;
                    lbl_1_bss_1848.rot.y = z.y;
                    lbl_1_bss_1848.rot.z = z.z;
                }
                lbl_1_bss_1848.pos2.x = lbl_1_bss_1848.rot.x;
                lbl_1_bss_1848.pos2.y = lbl_1_bss_1848.rot.y;
                lbl_1_bss_1848.pos2.z = lbl_1_bss_1848.rot.z;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 2:
            lbl_1_bss_1848.pos2.x = lbl_1_bss_1848.pos.x;
            lbl_1_bss_1848.pos2.y = lbl_1_bss_1848.pos.y;
            lbl_1_bss_1848.pos2.z = lbl_1_bss_1848.pos.z;
            lbl_1_bss_1848.timer++;
            if (player->angle == 180.0f) {
                goto block_180a;
            } else if (player->angle == 0.0f) {
                lbl_1_bss_1848.rot.y = 180.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 30.0f);
            } else if (player->angle == 90.0f) {
                lbl_1_bss_1848.rot.y = -90.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 30.0f);
            } else {
                lbl_1_bss_1848.rot.y = 90.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 30.0f);
            }
            lbl_1_bss_1848.pos2.y = lbl_1_bss_1848.pos2.y + 50.0f * fn_1_4EEA0(5, (f32)lbl_1_bss_1848.timer / 30.0f);
            Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.pos2);
            Hu3DModelRotSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.rot);
            if (lbl_1_bss_1848.timer >= 0x1E) {
                v = lbl_1_bss_1848.pos;
                fn_1_3ED3C(0, v);
                fn_1_8D04(0x454, lbl_1_bss_478[player->row][player->col], 1);
            block_180a:
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 3:
            lbl_1_bss_1848.timer++;
            if (lbl_1_bss_1848.timer >= 0xF) {
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x41B, lbl_1_bss_478[player->row][player->col], 1);
            }
            break;
        case 4:
            lbl_1_bss_1848.timer++;
            {
                Vec z = { 0.0f, 0.0f, 0.0f };
                lbl_1_bss_1848.pos2.x = z.x;
                lbl_1_bss_1848.pos2.y = z.y;
                lbl_1_bss_1848.pos2.z = z.z;
            }
            lbl_1_bss_1848.pos2.y = lbl_1_bss_1848.pos2.y + 150.0f * fn_1_4EEA0(1, (f32)lbl_1_bss_1848.timer / 30.0f);
            lbl_1_bss_1848.pos2.z = lbl_1_bss_1848.pos2.z + 140.0f * ((f32)lbl_1_bss_1848.timer / 30.0f);
            if (player->angle == 0.0f) {
                lbl_1_bss_1848.rot.x = lbl_1_bss_1848.rot.x + 3.0f;
            } else if (player->angle == 90.0f) {
                lbl_1_bss_1848.rot.z = lbl_1_bss_1848.rot.z + 3.0f;
            } else if (player->angle == 180.0f) {
                lbl_1_bss_1848.rot.x = lbl_1_bss_1848.rot.x + 3.0f;
            } else {
                lbl_1_bss_1848.rot.z = lbl_1_bss_1848.rot.z - 3.0f;
            }
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
            PSMTXMultVec(mtx, &lbl_1_bss_1848.pos2, &lbl_1_bss_1848.pos2);
            PSVECAdd(&lbl_1_bss_1848.pos2, &lbl_1_bss_1848.pos, &lbl_1_bss_1848.pos2);
            Hu3DModelRotSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.rot);
            Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.pos2);
            if (lbl_1_bss_1848.timer >= 0x1E) {
                lbl_1_bss_1848.timer = 0;
                Hu3DModelAttrReset(lbl_1_bss_1848.model[2], 1);
                Hu3DModelRotSetV(lbl_1_bss_1848.model[2], &lbl_1_bss_1848.rot);
                Hu3DModelPosSetV(lbl_1_bss_1848.model[2], &lbl_1_bss_1848.pos2);
                Hu3DCamera[1] = Hu3DCamera[0];
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x449, lbl_1_bss_478[player->row][player->col], 1);
            }
            break;
        case 5:
            lbl_1_bss_1848.timer++;
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec d;
                a.z = 0.0015f * (f32)lbl_1_bss_1848.timer;
                b = a;
                c.z = 0.0015f * (f32)lbl_1_bss_1848.timer;
                d = c;
                fn_1_4E848(&d, &b);
            }
            if (lbl_1_bss_1848.timer >= 0x5A) {
                Vec r = { 0.0f, 0.0f, 0.0f };
                Vec r2;
                {
                    Vec p = { 0.0f, 0.0f, -50.0f };
                    v = p;
                }
                r.y = 180.0f + player->angle;
                r2 = r;
                PSMTXIdentity(mtx);
                PSMTXRotRad(mtx, 'y', 0.017453292f * (180.0f + player->angle));
                PSMTXMultVec(mtx, &v, &v);
                PSVECAdd(&v, &lbl_1_bss_1848.pos2, &v);
                Hu3DModelPosSetV(lbl_1_bss_1848.model[0], &v);
                Hu3DModelRotSetV(lbl_1_bss_1848.model[0], &r2);
                Hu3DModelAttrReset(lbl_1_bss_1848.model[0], 0x40000003);
                Hu3DModelAttrReset(lbl_1_bss_1848.model[0], 1);
                Hu3DModelCameraSet(lbl_1_bss_1848.model[0], 3);
                Hu3DMotionTimeSet(lbl_1_bss_1848.model[0], 0.0f);
                {
                    Vec q = { 0.0f, 0.0f, 1.0f };
                    v = q;
                }
                PSMTXMultVec(mtx, &v, &v);
                lbl_1_bss_1848.dir.x = v.x;
                lbl_1_bss_1848.dir.y = v.y;
                lbl_1_bss_1848.dir.z = v.z;
                lbl_1_bss_1848.camPos.x = lbl_1_bss_1848.pos.x;
                lbl_1_bss_1848.camPos.y = lbl_1_bss_1848.pos.y;
                lbl_1_bss_1848.camPos.z = lbl_1_bss_1848.pos.z;
                lbl_1_bss_1848.timer = 0x5A;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 6:
            if (lbl_1_bss_1848.timer == 0x5A) {
                fn_1_8D04(0x419, lbl_1_bss_478[player->row][player->col], 1);
            }
            PSVECScale(&lbl_1_bss_1848.dir, &v, 0.035f * (f32)lbl_1_bss_1848.timer);
            PSVECAdd(&v, &Hu3DData[lbl_1_bss_1848.model[0]].pos, &Hu3DData[lbl_1_bss_1848.model[0]].pos);
            if (lbl_1_bss_1848.timer == 0x3C) {
                Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][2], 0.0f, 10.0f, 0);
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                    lbl_1_bss_20[1] = 0x1FD;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                    lbl_1_bss_20[1] = 0x1E9;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                    lbl_1_bss_20[1] = 0x261;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                    lbl_1_bss_20[1] = 0x2B1;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                    lbl_1_bss_20[1] = 0x289;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                    lbl_1_bss_20[1] = 0x1C1;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                    lbl_1_bss_20[1] = 0x29D;
                }
                fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                lbl_1_bss_20[1] = 0;
            }
            lbl_1_bss_1848.timer--;
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec d;
                a.z = 0.0015f * (f32)lbl_1_bss_1848.timer;
                b = a;
                c.z = 0.0015f * (f32)lbl_1_bss_1848.timer;
                d = c;
                fn_1_4E848(&d, &b);
            }
            if (lbl_1_bss_1848.timer <= 0) {
                fn_1_8D04(0x272, lbl_1_bss_478[player->row][player->col], 1);
                Hu3DMotionShiftSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.motion[3], 0.0f, 10.0f, 0x40000001);
                lbl_1_bss_12A8.unk28 = 0x3C;
                fn_1_4FBC8(arg0, 0x16);
                lbl_1_bss_1848.timer = 0;
                Hu3DModelAttrSet(lbl_1_bss_1848.model[2], 1);
                Hu3DModelCameraSet(lbl_1_bss_1848.model[0], 1);
                lbl_1_bss_1848.camPos.x = Hu3DData[lbl_1_bss_1848.model[0]].pos.x;
                lbl_1_bss_1848.camPos.y = Hu3DData[lbl_1_bss_1848.model[0]].pos.y;
                lbl_1_bss_1848.camPos.z = Hu3DData[lbl_1_bss_1848.model[0]].pos.z;
                if (player->unk44 + (player->unk48 + player->unk4C) == 0) {
                    lbl_1_bss_12A8.unk28 = 0x3C;
                    fn_1_4FBC8(arg0, 0x17);
                    Hu3DMotionShiftSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.motion[0], 0.0f, 10.0f, 0);
                    Hu3DModelAttrReset(lbl_1_bss_1848.model[2], 1);
                    lbl_1_bss_1168[1] = 0x11;
                } else {
                    Hu3DMotionShiftSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.motion[1], 0.0f, 10.0f, 0);
                    lbl_1_bss_1168[1]++;
                }
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            lbl_1_bss_1848.timer++;
            PSVECScale(&lbl_1_bss_1848.dir, &v, 5.0f);
            PSVECAdd(&v, &Hu3DData[lbl_1_bss_1848.model[0]].pos, &Hu3DData[lbl_1_bss_1848.model[0]].pos);
            Hu3DData[lbl_1_bss_1848.model[0]].pos.y = lbl_1_bss_1848.camPos.y;
            Hu3DData[lbl_1_bss_1848.model[0]].pos.y = Hu3DData[lbl_1_bss_1848.model[0]].pos.y + 2.0f * (f32)lbl_1_bss_1848.timer;
            Hu3DData[lbl_1_bss_1848.model[0]].pos.y += 100.0f * fn_1_4EEA0(5, (f32)lbl_1_bss_1848.timer / 30.0f);
            if (lbl_1_bss_1168[1] == 0xA) {
                Hu3DCamera[0].target.x = Hu3DData[lbl_1_bss_1848.model[0]].pos.x;
                Hu3DCamera[0].target.y = Hu3DData[lbl_1_bss_1848.model[0]].pos.y;
                Hu3DCamera[0].target.z = Hu3DData[lbl_1_bss_1848.model[0]].pos.z;
            }
            if (lbl_1_bss_1848.timer >= 0x1E) {
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1] += 4;
            }
            if (lbl_1_bss_1848.timer == 0x1C) {
                if (lbl_1_bss_1168[1] < 0xA) {
                    vib = 0xF;
                } else {
                    vib = 0x5A;
                }
                omVibrate(arg0->g.idx[arg0->g.curPlayer], vib, 0xC, 0);
                HuAudFXPlay(0x453);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
            lbl_1_bss_1848.timer++;
            if (lbl_1_bss_1848.timer >= 0x1E) {
                lbl_1_bss_1848.timer = 0;
                if (lbl_1_bss_1168[1] < 0xE) {
                    Hu3DData[lbl_1_bss_1848.model[0]].pos.x = lbl_1_bss_1848.camPos.x;
                    Hu3DData[lbl_1_bss_1848.model[0]].pos.y = lbl_1_bss_1848.camPos.y;
                    Hu3DData[lbl_1_bss_1848.model[0]].pos.z = lbl_1_bss_1848.camPos.z;
                    Hu3DMotionTimeSet(lbl_1_bss_1848.model[0], 0.0f);
                    PSMTXIdentity(mtx);
                    PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
                    v.x = lbl_1_data_A78[lbl_1_bss_1168[1] - 0xA].pos.x;
                    v.y = lbl_1_data_A78[lbl_1_bss_1168[1] - 0xA].pos.y;
                    v.z = lbl_1_data_A78[lbl_1_bss_1168[1] - 0xA].pos.z;
                    v2.x = lbl_1_data_A78[lbl_1_bss_1168[1] - 0xA].target.x;
                    v2.y = lbl_1_data_A78[lbl_1_bss_1168[1] - 0xA].target.y;
                    v2.z = lbl_1_data_A78[lbl_1_bss_1168[1] - 0xA].target.z;
                    PSMTXMultVec(mtx, &v, &v);
                    PSVECAdd(&lbl_1_bss_1848.pos, &v, &Hu3DCamera[0].pos);
                    PSMTXMultVec(mtx, &v2, &v2);
                    PSVECAdd(&lbl_1_bss_1848.pos, &v2, &Hu3DCamera[0].target);
                    if (lbl_1_bss_1168[1] == 0xD) {
                        Hu3DModelAttrSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                        if ((player->flags & 2) != 0) {
                            k = player->unk56;
                            fn_1_3F4EC(3, k, 1);
                        }
                        if ((player->flags & 4) != 0) {
                            k = player->unk56;
                            fn_1_3F4EC(4, k, 1);
                        }
                    }
                    lbl_1_bss_1168[1] -= 3;
                } else {
                    WipeCreate(2, 0, 0x3C);
                    WipeColorSet(0, 0, 0);
                    lbl_1_bss_1168[1]++;
                }
            }
            break;
        case 15:
            if (WipeCheckEnd() == 0) {
                PSMTXIdentity(mtx);
                PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
                v.x = lbl_1_data_A78[0].pos.x;
                v.y = lbl_1_data_A78[0].pos.y;
                v.z = lbl_1_data_A78[0].pos.z;
                v2.x = lbl_1_data_A78[0].target.x;
                v2.y = lbl_1_data_A78[0].target.y;
                v2.z = lbl_1_data_A78[0].target.z;
                PSMTXMultVec(mtx, &v, &v);
                PSVECAdd(&lbl_1_bss_1848.pos, &v, &Hu3DCamera[0].pos);
                PSMTXMultVec(mtx, &v2, &v2);
                PSVECAdd(&lbl_1_bss_1848.pos, &v2, &Hu3DCamera[0].target);
                Hu3DData[lbl_1_bss_1848.model[0]].pos.x = lbl_1_bss_1848.camPos.x;
                Hu3DData[lbl_1_bss_1848.model[0]].pos.y = lbl_1_bss_1848.camPos.y;
                Hu3DData[lbl_1_bss_1848.model[0]].pos.z = lbl_1_bss_1848.camPos.z;
                Hu3DModelAttrReset(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                if ((player->flags & 2) != 0) {
                    k = player->unk56;
                    fn_1_3F540(3, k, 1);
                }
                if ((player->flags & 4) != 0) {
                    k = player->unk56;
                    fn_1_3F540(4, k, 1);
                }
                Hu3DMotionSet(lbl_1_bss_1848.model[0], lbl_1_bss_1848.motion[2]);
                Hu3DModelAttrSet(lbl_1_bss_1848.model[0], 0x40000002);
                Hu3DMotionTimeSet(lbl_1_bss_1848.model[0], 0.0f);
                WipeCreate(1, 0, 0x3C);
                WipeColorSet(0, 0, 0);
                lbl_1_bss_1168[1]++;
            }
            break;
        case 16:
            if (WipeCheckEnd() == 0) {
                total = player->unk44 + (player->unk48 + player->unk4C);
                Hu3DModelAttrReset(lbl_1_bss_1848.model[0], 0x40000002);
                rnd = frandmod(total);
                if (rnd < player->unk44) {
                    lbl_1_bss_1848.kind = 0;
                } else if (rnd - player->unk44 < player->unk48) {
                    lbl_1_bss_1848.kind = 1;
                } else {
                    lbl_1_bss_1848.kind = 2;
                }
                PSVECScale(&lbl_1_bss_1848.dir, &v, -1.0f);
                lbl_1_bss_1848.light[2] = Hu3DLLightCreate(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, v.x, v.y, v.z, 0xFF, 0xFF, 0xFF);
                Hu3DLLightInfinitytSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], lbl_1_bss_1848.light[2]);
                Hu3DLLightStaticSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], lbl_1_bss_1848.light[2], 1);
                lbl_1_bss_1168[1] = 0x13;
            }
            break;
        case 17:
            if (lbl_1_bss_1848.timer == 0) {
                fn_1_8D04(0x449, lbl_1_bss_478[player->row][player->col], 1);
            }
            if (lbl_1_bss_1848.timer == 0xA) {
                fn_1_8D04(0x41A, lbl_1_bss_478[player->row][player->col], 1);
            }
            lbl_1_bss_1848.timer++;
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec d;
                a.z = 0.002f * (f32)lbl_1_bss_1848.timer;
                b = a;
                c.z = 0.002f * (f32)lbl_1_bss_1848.timer;
                d = c;
                fn_1_4E848(&d, &b);
            }
            PSVECScale(&lbl_1_bss_1848.dir, &v, -0.06f * (f32)lbl_1_bss_1848.timer);
            PSVECAdd(&v, &Hu3DData[lbl_1_bss_1848.model[0]].pos, &Hu3DData[lbl_1_bss_1848.model[0]].pos);
            if (lbl_1_bss_1848.timer <= 0x1E) {
                Hu3DData[lbl_1_bss_1848.model[0]].rot.y += 6.0f;
            }
            if (lbl_1_bss_1848.timer >= 0x50) {
                Hu3DModelAttrSet(lbl_1_bss_1848.model[0], 1);
                lbl_1_bss_1168[1]++;
            }
            break;
        case 18:
            lbl_1_bss_1848.timer--;
            {
                Vec a = { 0.0f, 0.0f, 0.0f };
                Vec b;
                Vec c = { 0.0f, 0.0f, 0.0f };
                Vec d;
                a.z = 0.002f * (f32)lbl_1_bss_1848.timer;
                b = a;
                c.z = 0.002f * (f32)lbl_1_bss_1848.timer;
                d = c;
                fn_1_4E848(&d, &b);
            }
            if (lbl_1_bss_1848.timer <= 0) {
                Hu3DModelAttrSet(lbl_1_bss_1848.model[2], 1);
                lbl_1_bss_1168[1] = 0x17;
            }
            break;
        case 19:
            if (Hu3DMotionTimeGet(lbl_1_bss_1848.model[0]) >= 20.0f) {
                Hu3DModelPosSetV(lbl_1_bss_1848.model[1], &Hu3DData[lbl_1_bss_1848.model[0]].pos);
                Hu3DModelRotSetV(lbl_1_bss_1848.model[1], &Hu3DData[lbl_1_bss_1848.model[0]].rot);
                Hu3DModelAttrReset(lbl_1_bss_1848.model[1], 0x40000003);
                Hu3DModelAttrReset(lbl_1_bss_1848.model[1], 1);
                Hu3DMotionTimeSet(lbl_1_bss_1848.model[1], 0.0f);
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x319, lbl_1_bss_1848.model[1], 2);
            }
            break;
        case 20:
            if (Hu3DMotionTimeGet(lbl_1_bss_1848.model[1]) >= 5.0f) {
                Hu3DModelAttrSet(lbl_1_bss_1848.model[0], 1);
            }
            if (Hu3DMotionTimeGet(lbl_1_bss_1848.model[1]) >= 17.0f) {
                Hu3DModelPosSetV(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], &Hu3DData[lbl_1_bss_1848.model[0]].pos);
                Hu3DModelRotSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 90.0f, Hu3DData[lbl_1_bss_1848.model[0]].rot.y, 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 1);
                lbl_1_bss_1168[1]++;
            }
            break;
        case 21:
            if (Hu3DMotionEndCheck(lbl_1_bss_1848.model[1]) != 0) {
                do {
                    lbl_1_bss_1848.target = frandmod(0x64) / 25;
                } while (lbl_1_bss_1848.target == arg0->g.idx[arg0->g.curPlayer]);
                lbl_1_bss_12A8.unk28 = 0x3C;
                lbl_1_bss_12A8.insert[0] = fn_1_502DC(arg0->player[lbl_1_bss_1848.target].charNo);
                fn_1_4FBC8(arg0, 0x18);
                lbl_1_bss_1848.hold.x = Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].pos.x;
                lbl_1_bss_1848.hold.y = Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].pos.y;
                lbl_1_bss_1848.hold.z = Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].pos.z;
                Hu3D3Dto2D(&Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].pos, 1, &v2);
                i = 0;
                while (1) { if (arg0->g.idx[i] == lbl_1_bss_1848.target) { break; }
                    i++;
                }
                {
                    Vec to = { 0.0f, 0.0f, 0.0f };
                    Vec from;
                    to.x = lbl_1_data_528[i].x - 7.0f;
                    to.y = lbl_1_data_528[i].y - 12.0f;
                    from = v2;
                    fn_1_4F144(0, &from, &to, 0x3C, 0x21, 0.0f);
                }
                Hu3DModelAttrSet(lbl_1_bss_1848.model[1], 1);
                lbl_1_bss_1848.scale = 1.0f;
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x353, lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 1);
            }
            break;
        case 22:
            fn_1_8D04(0x8353, lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 1);
            lbl_1_bss_1848.scale = 1.0f - 0.85f * fn_1_4EEA0(1, (f32)lbl_1_bss_1848.timer / 60.0f);
            Hu3DModelScaleSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 0.5f * lbl_1_bss_1848.scale, 0.3f * lbl_1_bss_1848.scale, 0.5f * lbl_1_bss_1848.scale);
            Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].rot.y = Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].rot.y - (10.0f + (f32)lbl_1_bss_1848.timer * 0.5f);
            fn_1_4F1EC(0, &v);
            {
                Vec h = lbl_1_bss_1848.hold;
                Vec out;
                fn_1_4EDB8(&out, h, v.x, v.y);
                Hu3DData[lbl_1_bss_1848.model2[lbl_1_bss_1848.kind]].pos = out;
            }
            if (lbl_1_bss_1848.timer == 0x23) {
                Hu3DModelLayerSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 7);
                Hu3DModelCameraSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 2);
            }
            lbl_1_bss_1848.timer++;
            if (lbl_1_bss_1848.timer > 0x3C) {
                CARDPLAYER *tp;
                Hu3DModelAttrSet(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], 1);
                lbl_1_bss_1848.timer = 0;
                (&player->unk40)[lbl_1_bss_1848.kind + 1] = (&player->unk40)[lbl_1_bss_1848.kind + 1] - 1;
                player->unk40 = player->unk44 + (player->unk48 * 2 + player->unk4C * -1);
                tp = &arg0->player[lbl_1_bss_1848.target];
                (&tp->unk40)[lbl_1_bss_1848.kind + 1] = (&tp->unk40)[lbl_1_bss_1848.kind + 1] + 1;
                tp->unk40 = tp->unk44 + (tp->unk48 * 2 + tp->unk4C * -1);
                if (lbl_1_bss_1848.kind != 2) {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][1], 0.0f, 10.0f, 0);
                    Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_1848.target], lbl_1_bss_430[lbl_1_bss_1848.target][0], 0.0f, 10.0f, 0);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x200;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1EC;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x264;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2B4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x28C;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1C4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x2A0;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                } else {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][0], 0.0f, 10.0f, 0);
                    Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_1848.target], lbl_1_bss_430[lbl_1_bss_1848.target][1], 0.0f, 10.0f, 0);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x1F6;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1E2;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x25A;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2AA;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x282;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1BA;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x296;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                }
                fn_1_2FFAC(arg0);
                HuAudFXPlay(8);
                if (lbl_1_bss_1848.kind == 1) {
                    lbl_1_bss_1848.timer = 0;
                }
                lbl_1_bss_1168[1]++;
            }
            break;
        case 23:
            if (lbl_1_bss_1848.kind == 1) {
                lbl_1_bss_1848.timer++;
                if (lbl_1_bss_1848.timer == 0x14) {
                    HuAudFXPlay(8);
                    lbl_1_bss_1848.timer = 0;
                    goto block_202;
                }
            } else {
            block_202:
                if (lbl_1_bss_1848.kind >= 0) {
                    fn_1_8D04(0x272, lbl_1_bss_478[player->row][player->col], 1);
                    lbl_1_bss_12A8.unk28 = 0x3C;
                    fn_1_4FBC8(arg0, 0x19);
                }
                lbl_1_bss_1848.pos2.x = Hu3DData[lbl_1_bss_478[player->row][player->col]].pos.x;
                lbl_1_bss_1848.pos2.y = Hu3DData[lbl_1_bss_478[player->row][player->col]].pos.y;
                lbl_1_bss_1848.pos2.z = Hu3DData[lbl_1_bss_478[player->row][player->col]].pos.z;
                lbl_1_bss_1848.rot.x = Hu3DData[lbl_1_bss_478[player->row][player->col]].rot.x;
                lbl_1_bss_1848.rot.y = Hu3DData[lbl_1_bss_478[player->row][player->col]].rot.y;
                lbl_1_bss_1848.rot.z = Hu3DData[lbl_1_bss_478[player->row][player->col]].rot.z;
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x41C, lbl_1_bss_478[player->row][player->col], 1);
            }
            break;
        case 24:
            lbl_1_bss_1848.timer++;
            {
                Vec z = { 0.0f, 0.0f, 0.0f };
                v.x = z.x;
                v.y = z.y;
                v.z = z.z;
            }
            v.y -= 150.0f * fn_1_4EEA0(0, (f32)lbl_1_bss_1848.timer / 30.0f);
            v.z -= 140.0f * ((f32)lbl_1_bss_1848.timer / 30.0f);
            if (player->angle == 0.0f) {
                lbl_1_bss_1848.rot.x = lbl_1_bss_1848.rot.x - 3.0f;
            } else if (player->angle == 90.0f) {
                lbl_1_bss_1848.rot.z = lbl_1_bss_1848.rot.z - 3.0f;
            } else if (player->angle == 180.0f) {
                lbl_1_bss_1848.rot.x = lbl_1_bss_1848.rot.x - 3.0f;
            } else {
                lbl_1_bss_1848.rot.z = lbl_1_bss_1848.rot.z + 3.0f;
            }
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
            PSMTXMultVec(mtx, &v, &v);
            PSVECAdd(&lbl_1_bss_1848.pos2, &v, &v);
            Hu3DModelRotSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.rot);
            Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &v);
            if (lbl_1_bss_1848.timer >= 0x1E) {
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 25:
            lbl_1_bss_1848.timer++;
            if (lbl_1_bss_1848.timer >= 0xF) {
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 26:
            lbl_1_bss_1848.pos2.x = lbl_1_bss_1848.pos.x;
            lbl_1_bss_1848.pos2.y = lbl_1_bss_1848.pos.y;
            lbl_1_bss_1848.pos2.z = lbl_1_bss_1848.pos.z;
            lbl_1_bss_1848.timer++;
            if (player->angle == 180.0f) {
                goto block_180b;
            } else if (player->angle == 0.0f) {
                lbl_1_bss_1848.rot.y = 180.0f - 180.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 30.0f);
            } else if (player->angle == 90.0f) {
                lbl_1_bss_1848.rot.y = -90.0f + 90.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 30.0f);
            } else {
                lbl_1_bss_1848.rot.y = 90.0f - 90.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 30.0f);
            }
            lbl_1_bss_1848.pos2.y = lbl_1_bss_1848.pos2.y + 50.0f * fn_1_4EEA0(5, (f32)lbl_1_bss_1848.timer / 30.0f);
            Hu3DModelPosSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.pos2);
            Hu3DModelRotSetV(lbl_1_bss_478[player->row][player->col], &lbl_1_bss_1848.rot);
            if (lbl_1_bss_1848.timer >= 0x1E) {
                v = lbl_1_bss_1848.pos;
                fn_1_3ED3C(0, v);
                fn_1_8D04(0x454, lbl_1_bss_478[player->row][player->col], 1);
            block_180b:
                lbl_1_bss_1848.timer = 0;
                Hu3DLLightKill(lbl_1_bss_478[player->row][player->col], lbl_1_bss_1848.light[0]);
                Hu3DLLightKill(lbl_1_bss_1848.model[0], lbl_1_bss_1848.light[1]);
                if (lbl_1_bss_1848.light[2] != -1) {
                    Hu3DLLightKill(lbl_1_bss_1848.model2[lbl_1_bss_1848.kind], lbl_1_bss_1848.light[2]);
                }
                Hu3DMotionSet(lbl_1_bss_1848.model[0], -1);
                for (i = 0; i < 4; i++) {
                    Hu3DMotionKill(lbl_1_bss_1848.motion[i]);
                }
                for (i = 0; i < 3; i++) {
                    Hu3DModelKill(lbl_1_bss_1848.model[i]);
                }
                for (i = 0; i < 3; i++) {
                    Hu3DModelKill(lbl_1_bss_1848.model2[i]);
                }
                Hu3DModelCameraSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                if (player->angle == 0.0f) {
                    PSVECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &lbl_1_bss_1848.camPos);
                    lbl_1_bss_1168[1] = 0x65;
                } else {
                    lbl_1_bss_1168[1] = 0x1B;
                }
            }
            break;
        case 27:
            lbl_1_bss_1848.timer++;
            t = (f32)lbl_1_bss_1848.timer / 30.0f;
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(lbl_1_bss_468[i], t, t, t);
                }
            }
            Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
            if ((f32)lbl_1_bss_1848.timer >= 30.0f) {
                for (i = 0; i < 4; i++) {
                    if ((arg0->player[i].flags & 0x200) == 0) {
                        if ((arg0->player[i].flags & 2) != 0) {
                            k = arg0->player[i].unk56;
                            fn_1_3F540(3, k, 1);
                        }
                        if ((arg0->player[i].flags & 4) != 0) {
                            k = arg0->player[i].unk56;
                            fn_1_3F540(4, k, 1);
                        }
                        Hu3DModelScaleSet(lbl_1_bss_468[i], 1.0f, 1.0f, 1.0f);
                    }
                }
                fn_1_317F0(&Hu3DCamera[0].pos, &Hu3DCamera[0].pos, &Hu3DCamera[0].target, &Hu3DCamera[0].target);
                lbl_1_bss_1168[1] = 0;
                ret = 1;
            }
            break;
        case 100:
            lbl_1_bss_1848.timer += 3;
            {
                Vec up = { 0.0f, 0.0f, 1.0f };
                Hu3DCamera[0].up.x = up.x;
                Hu3DCamera[0].up.y = up.y;
                Hu3DCamera[0].up.z = up.z;
            }
            PSMTXIdentity(mtx);
            Hu3DCamera[0].pos.z -= 5.0f;
            PSMTXRotRad(mtx, 'y', 0.017453292f * (180.0f - 180.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 180.0f)));
            PSMTXMultVec(mtx, &Hu3DCamera[0].up, &Hu3DCamera[0].up);
            if (lbl_1_bss_1848.timer == 0xB4) {
                {
                    Vec up = { 0.0f, 1.0f, 0.0f };
                    Hu3DCamera[0].up.x = up.x;
                    Hu3DCamera[0].up.y = up.y;
                    Hu3DCamera[0].up.z = up.z;
                }
                lbl_1_bss_1848.timer = 0;
                PSMTXIdentity(mtx);
                PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
                v.x = lbl_1_data_A78[0].pos.x;
                v.y = lbl_1_data_A78[0].pos.y;
                v.z = lbl_1_data_A78[0].pos.z;
                v2.x = lbl_1_data_A78[0].target.x;
                v2.y = lbl_1_data_A78[0].target.y;
                v2.z = lbl_1_data_A78[0].target.z;
                PSMTXMultVec(mtx, &v, &v);
                PSVECAdd(&lbl_1_bss_1848.pos, &v, &v);
                PSMTXMultVec(mtx, &v2, &v2);
                PSVECAdd(&lbl_1_bss_1848.pos, &v2, &v2);
                fn_1_317F0(&Hu3DCamera[0].pos, &v, &Hu3DCamera[0].target, &v2);
                lbl_1_bss_1168[1] = 1;
            }
            break;
        case 101:
            lbl_1_bss_1848.timer += 3;
            PSMTXIdentity(mtx);
            Hu3DCamera[0].pos.z -= 5.0f;
            if (Hu3DCamera[0].target.x >= 0.0f) {
                PSMTXRotRad(mtx, 'y', 0.017453292f * (180.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 180.0f)));
            } else {
                PSMTXRotRad(mtx, 'y', 0.017453292f * -(180.0f * fn_1_4EEA0(2, (f32)lbl_1_bss_1848.timer / 180.0f)));
            }
            PSMTXMultVec(mtx, &lbl_1_bss_1848.camPos, &v);
            PSVECAdd(&Hu3DCamera[0].target, &v, &Hu3DCamera[0].pos);
            Hu3DCamera[0].target.x += 1.0f;
            if (lbl_1_bss_1848.timer >= 0xB4) {
                lbl_1_bss_1848.timer = 0;
                lbl_1_bss_1168[1] = 0x1B;
            }
            break;
    }
    Hu3DCamera[1] = Hu3DCamera[0];
    return ret;
}

// NONMATCHING: the original inlines fn_1_47848 into its callers; with the build flags only an
// `inline` copy gets inlined, so the body is duplicated here.
static inline void fn_1_47848_inl(CARDWORK *arg0, f32 r, f32 g, f32 b)
{
    HU3DMODEL *model = Hu3DData;
    s32 level;
    u8 col;
    s32 i;
    s32 k;
    s32 l;

    level = (s32)(255.0f * r);
    for (i = 0; i < 0x200; i++, model++) {
        if (model->hsf) {
            model->ambR = r;
            model->ambG = g;
            model->ambB = b;
        }
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelAmbSet(lbl_1_bss_17AC.model[i], 1.0f, 1.0f, 1.0f);
    }
    Hu3DModelAmbSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
    for (k = 0; k < 0x1A; k++) {
        for (l = 0; l < lbl_1_data_8D8[k].count; l++) {
            Hu3DModelAmbSet(lbl_1_data_8D8[k].objs[l].model, 1.0f, 1.0f, 1.0f);
        }
    }
    col = (s32)(64.0f + 0.75f * (f32)(u8)level);
    Hu3DGLightColorSet(lbl_1_bss_314, col, col, col, col);
    col = 0xFF - level;
    Hu3DGLightColorSet(lbl_1_bss_17AC.light[0], col, col, col, col);
}

// Sets the ambient colour of every model to (r, g, b) and fades the two global lights accordingly
void fn_1_47848(CARDWORK *arg0, f32 r, f32 g, f32 b)
{
    HU3DMODEL *model = Hu3DData;
    s32 level;
    u8 col;
    s32 i;
    s32 k;
    s32 l;

    level = (s32)(255.0f * r);
    for (i = 0; i < 0x200; i++, model++) {
        if (model->hsf) {
            model->ambR = r;
            model->ambG = g;
            model->ambB = b;
        }
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelAmbSet(lbl_1_bss_17AC.model[i], 1.0f, 1.0f, 1.0f);
    }
    Hu3DModelAmbSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
    for (k = 0; k < 0x1A; k++) {
        for (l = 0; l < lbl_1_data_8D8[k].count; l++) {
            Hu3DModelAmbSet(lbl_1_data_8D8[k].objs[l].model, 1.0f, 1.0f, 1.0f);
        }
    }
    col = (s32)(64.0f + 0.75f * (f32)(u8)level);
    Hu3DGLightColorSet(lbl_1_bss_314, col, col, col, col);
    col = 0xFF - level;
    Hu3DGLightColorSet(lbl_1_bss_17AC.light[0], col, col, col, col);
}

// Card use: ending sequence of the stat card scene (state machine on lbl_1_bss_1168[1])
// NONMATCHING: logic and call order match; the original saves one more register (_savegpr_17) and addresses lbl_1_bss_17AC through a pointer
s32 fn_1_47AA8(CARDWORK *arg0)
{
    s32 ret = 0;
    Vec lp = { 0.0f, 1.0f, 0.0f };
    CARDPLAYER *player;
    s32 i;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_1168[1]) {
        case 0:
            memset(&lbl_1_bss_17AC, 0, sizeof(CARDSTAT17AC));
            fn_1_9C74(&lbl_1_bss_17AC.pos, player->row, player->col, 1, 1);
            lbl_1_bss_17AC.pos.x += -50.0f;
            for (i = 0; i < 5; i++) {
                lbl_1_bss_17AC.model[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3EC[i], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSet(lbl_1_bss_17AC.model[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[i], 1);
                Hu3DModelLayerSet(lbl_1_bss_17AC.model[i], 3);
                Hu3DModelCameraSet(lbl_1_bss_17AC.model[i], 1);
            }
            for (i = 0; i < 6; i++) {
                lbl_1_bss_17AC.motion[i] = Hu3DJointMotion(lbl_1_bss_17AC.model[0], HuDataSelHeapReadNum(lbl_1_data_400[i], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DMotionSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[0]);
            for (; i < 0xA; i++) {
                lbl_1_bss_17AC.motion[i] = Hu3DJointMotion(lbl_1_bss_17AC.model[1], HuDataSelHeapReadNum(lbl_1_data_400[i], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            PSVECSubtract(&Hu3DData[lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]].pos, &lbl_1_bss_17AC.pos, &lp);
            PSVECScale(&lp, &lp, 0.75f);
            PSVECAdd(&lbl_1_bss_17AC.pos, &lp, &lp);
            lp.y += 100.0f;
            lbl_1_bss_17AC.light[0] = Hu3DGLightCreate(lp.x, lp.y, lp.z, 0.0f, 1.0f, 0.0f, 0, 0, 0);
            Hu3DGLightPointSet(lbl_1_bss_17AC.light[0], 200.0f, 1.0f, GX_DA_MEDIUM);
            Hu3DGLightStaticSet(lbl_1_bss_17AC.light[0], 1);
            lbl_1_bss_17AC.light[1] = Hu3DGLightCreate(lp.x, lp.y, lp.z, 0.0f, 1.0f, 0.0f, 0, 0, 0);
            Hu3DGLightPointSet(lbl_1_bss_17AC.light[1], 200.0f, 1.0f, GX_DA_MEDIUM);
            Hu3DGLightStaticSet(lbl_1_bss_17AC.light[1], 1);
            Hu3DMotionSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.motion[6]);
            lbl_1_bss_17AC.alpha = 0;
            lbl_1_bss_1168[1]++;
            break;
        case 1:
            lbl_1_bss_1168[1]++;
            break;
        case 2:
            if (fn_1_48860(arg0) != 0) {
                lbl_1_bss_5E = 0;
                Hu3DZClearLayerSet(0xF);
                lbl_1_bss_17AC.alpha = 0xFF;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 3:
            lbl_1_bss_17AC.alpha -= 8;
            if (lbl_1_bss_17AC.alpha <= 0x10) {
                lbl_1_bss_17AC.alpha = 0x10;
                if (frandmod(0xA) >= 7U) {
                    lbl_1_bss_1168[1]++;
                } else {
                    lbl_1_bss_1168[1] += 2;
                }
            }
            fn_1_47848_inl(arg0, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f);
            break;
        case 4:
            if (fn_1_493F4(arg0) != 0) {
                if (lbl_1_bss_17AC.unk84 == 0) {
                    lbl_1_bss_1168[1] = 7;
                } else {
                    lbl_1_bss_1168[1]++;
                }
            }
            break;
        case 5:
            if (fn_1_4AB58(arg0) != 0) {
                lbl_1_bss_17AC.alpha = 0x10;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 6:
            if (lbl_1_bss_17AC.alpha == 0x10) {
                if (lbl_1_bss_8[0] != -1) {
                    HuAudSStreamStop(lbl_1_bss_8[0]);
                    HuAudSStreamVolSet(0, 0x7F, 0x3E8);
                }
                lbl_1_bss_8[0] = 0;
            }
            lbl_1_bss_17AC.alpha += 8;
            if (lbl_1_bss_17AC.alpha >= 0xFF) {
                lbl_1_bss_17AC.alpha = 0xFF;
                lbl_1_bss_1168[1]++;
            }
            fn_1_47848_inl(arg0, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f);
            break;
        case 7:
            if (fn_1_48EF8(arg0) != 0) {
                Hu3DMotionSet(lbl_1_bss_17AC.model[0], -1);
                Hu3DMotionSet(lbl_1_bss_17AC.model[1], -1);
                for (i = 0; i < 0xA; i++) {
                    Hu3DMotionKill(lbl_1_bss_17AC.motion[i]);
                }
                for (i = 0; i < 5; i++) {
                    Hu3DModelKill(lbl_1_bss_17AC.model[i]);
                }
                Hu3DGLightKill(lbl_1_bss_17AC.light[0]);
                Hu3DGLightKill(lbl_1_bss_17AC.light[1]);
                Hu3DLayerHookSet(0xF, NULL);
                lbl_1_bss_1168[1] = 0;
                ret = 1;
            }
            break;
    }
    Hu3DCamera[1] = Hu3DCamera[0];
    return ret;
}

s32 fn_1_48860(CARDWORK *arg0)
{
    s32 ret = 0;
    CARDPLAYER *player;
    Mtx mtx;
    Vec v;
    Vec v2;
    Vec *pp1;
    Vec *pp2;
    f32 t;
    s32 i;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_17AC.phase) {
        case 0:
            lbl_1_bss_17AC.camPos = Hu3DCamera[0].pos;
            lbl_1_bss_17AC.camTarget = Hu3DCamera[0].target;
            lbl_1_bss_17AC.alpha = 0;
            if (player->angle == 0.0f) {
                lbl_1_bss_17AC.angle = 130.0f;
            } else if (player->angle == 90.0f) {
                lbl_1_bss_17AC.angle = -140.0f;
            } else if (player->angle == 180.0f) {
                lbl_1_bss_17AC.angle = -50.0f;
            } else {
                lbl_1_bss_17AC.angle = 40.0f;
            }
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    if ((arg0->player[i].flags & 2) != 0) {
                        fn_1_3F4EC(3, arg0->player[i].unk56, 1);
                    }
                    if ((arg0->player[i].flags & 4) != 0) {
                        fn_1_3F4EC(4, arg0->player[i].unk56, 1);
                    }
                }
            }
            if ((player->flags & 2) != 0) {
                fn_1_3F540(3, player->unk56, 1);
            }
            if ((player->flags & 4) != 0) {
                fn_1_3F540(4, player->unk56, 1);
            }
            lbl_1_bss_17AC.phase++;
            break;
        case 1:
            lbl_1_bss_17AC.alpha++;
            {
                Vec up1 = { 0.0f, 0.0f, -1.0f };
                pp1 = &up1;
                Hu3DCamera[0].up = *pp1;
            }
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * (lbl_1_bss_17AC.angle * fn_1_4EEA0(2, (f32)lbl_1_bss_17AC.alpha / 45.0f)));
            PSMTXMultVec(mtx, &Hu3DCamera[0].up, &Hu3DCamera[0].up);
            PSVECSubtract(&lbl_1_bss_17AC.camPos, &lbl_1_bss_17AC.camTarget, &v);
            v.z += (f32)lbl_1_bss_17AC.alpha;
            PSMTXMultVec(mtx, &v, &v);
            PSVECAdd(&v, &lbl_1_bss_17AC.camTarget, &Hu3DCamera[0].pos);
            t = 1.0f - ((f32)lbl_1_bss_17AC.alpha / 45.0f);
            for (i = 0; i < 4; i++) {
                if ((arg0->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(lbl_1_bss_468[i], t, t, t);
                }
            }
            Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
            if (lbl_1_bss_17AC.alpha >= 0x2D) {
                {
                    Vec up2 = { 0.0f, 1.0f, 0.0f };
                    pp2 = &up2;
                    Hu3DCamera[0].up = *pp2;
                }
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.phase++;
            }
            break;
        case 2:
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
            PSMTXMultVec(mtx, &lbl_1_data_AF8[0], &v);
            PSVECAdd(&v, &lbl_1_bss_17AC.pos, &v);
            PSMTXMultVec(mtx, &lbl_1_data_AF8[1], &v2);
            PSVECAdd(&v2, &lbl_1_bss_17AC.pos, &v2);
            fn_1_317F0(&Hu3DCamera[0].pos, &v, &Hu3DCamera[0].target, &v2);
            lbl_1_bss_17AC.phase++;
            break;
        case 3:
            if (fn_1_318E4() != 0) {
                lbl_1_bss_17AC.phase = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_48EF8(CARDWORK *arg0)
{
    s32 ret = 0;
    CARDPLAYER *player;
    Mtx mtx;
    Vec v;
    f32 t;
    s32 i;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_17AC.phase) {
        case 0:
            PSVECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &lbl_1_bss_17AC.rel);
            PSVECSubtract(&lbl_1_bss_17AC.pos, &Hu3DCamera[0].target, &lbl_1_bss_17AC.camTarget);
            lbl_1_bss_17AC.camTarget.x -= -75.0f;
            lbl_1_bss_17AC.camTarget.y += 150.0f;
            PSVECScale(&lbl_1_bss_17AC.camTarget, &lbl_1_bss_17AC.camTarget, 0.016666668f);
            lbl_1_bss_17AC.angle = 180.0 * (atan2((f64)lbl_1_bss_17AC.rel.z, (f64)lbl_1_bss_17AC.rel.x) / 3.141592653589793) - 90.0;
            lbl_1_bss_17AC.alpha = 0;
            lbl_1_bss_17AC.phase++;
            break;
        case 1:
            lbl_1_bss_17AC.alpha++;
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * (lbl_1_bss_17AC.angle * fn_1_4EEA0(2, (f32)lbl_1_bss_17AC.alpha / 45.0f)));
            PSMTXMultVec(mtx, &lbl_1_bss_17AC.rel, &v);
            PSVECAdd(&lbl_1_bss_17AC.camTarget, &Hu3DCamera[0].target, &Hu3DCamera[0].target);
            PSVECAdd(&v, &Hu3DCamera[0].target, &Hu3DCamera[0].pos);
            t = (f32)lbl_1_bss_17AC.alpha / 45.0f;
            if (arg0->g.unk1D4 != 0xA) {
                for (i = 0; i < 4; i++) {
                    if ((arg0->player[i].flags & 0x200) == 0) {
                        Hu3DModelScaleSet(lbl_1_bss_468[i], t, t, t);
                    }
                }
                Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1.0f, 1.0f, 1.0f);
            }
            if (lbl_1_bss_17AC.alpha >= 0x2D) {
                if (arg0->g.unk1D4 != 0xA) {
                    for (i = 0; i < 4; i++) {
                        if ((arg0->player[i].flags & 0x200) == 0) {
                            if ((arg0->player[i].flags & 2) != 0) {
                                fn_1_3F540(3, arg0->player[i].unk56, 1);
                            }
                            if ((arg0->player[i].flags & 4) != 0) {
                                fn_1_3F540(4, arg0->player[i].unk56, 1);
                            }
                            Hu3DModelScaleSet(lbl_1_bss_468[i], 1.0f, 1.0f, 1.0f);
                        }
                    }
                }
                fn_1_317F0(&Hu3DCamera[0].pos, &Hu3DCamera[0].pos, &Hu3DCamera[0].target, &Hu3DCamera[0].target);
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.phase = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

// Card use: "bad luck" ending pose, falls a model from above and takes the player's card
// NONMATCHING: logic and call order match; original inlines Vec helpers (hidden pointers, a bigger frame)
s32 fn_1_493F4(CARDWORK *arg0)
{
    s32 ret = 0;
    CARDPLAYER *player;
    Mtx mtx;
    Vec scr;
    Vec b;
    Vec rel;
    Vec lit;
    Vec *pp;
    Vec to;
    Vec from;
    Vec out;
    Vec np;
    f32 y;
    s32 id;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_17AC.phase) {
        case 0:
            Hu3DModelPosSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.pos.x, 400.0f, lbl_1_bss_17AC.pos.z);
            Hu3DModelRotSet(lbl_1_bss_17AC.model[1], 0.0f, 180.0f + player->angle, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_17AC.model[1], 1);
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[1], 0x40000001);
            Hu3DMotionTimeSet(lbl_1_bss_17AC.model[1], 0.0f);
            Hu3DModelPosSet(lbl_1_bss_17AC.model[2], lbl_1_bss_17AC.pos.x, 400.0f, lbl_1_bss_17AC.pos.z);
            Hu3DModelRotSet(lbl_1_bss_17AC.model[2], 0.0f, 180.0f + player->angle, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_17AC.model[2], 1);
            lbl_1_bss_17AC.alpha = 0;
            lbl_1_bss_17AC.phase++;
            break;
        case 1:
            lbl_1_bss_17AC.alpha++;
            y = 400.0f - 250.0f * fn_1_4EEA0(1, (f32)lbl_1_bss_17AC.alpha / 60.0f);
            Hu3DData[lbl_1_bss_17AC.model[2]].pos.y = y;
            Hu3DData[lbl_1_bss_17AC.model[1]].pos.y = y;
            if (lbl_1_bss_17AC.alpha >= 0x3C) {
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.phase++;
            }
            break;
        case 2:
            PSVECSubtract(&Hu3DData[lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]].pos, &lbl_1_bss_17AC.pos, &scr);
            PSVECScale(&scr, &scr, 7.0f);
            scr.y = 300.0f;
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
            lit.x = -75.0f;
            lit.y = 0.0f;
            lit.z = 0.0f;
            pp = &lit;
            rel = *pp;
            PSMTXMultVec(mtx, &rel, &rel);
            PSVECAdd(&scr, &lbl_1_bss_17AC.pos, &scr);
            PSVECAdd(&scr, &rel, &scr);
            b.x = lbl_1_bss_17AC.pos.x;
            b.y = lbl_1_bss_17AC.pos.y;
            b.z = lbl_1_bss_17AC.pos.z;
            b.y += 150.0f;
            PSVECAdd(&b, &rel, &b);
            fn_1_317F0(&Hu3DCamera[0].pos, &scr, &Hu3DCamera[0].target, &b);
            lbl_1_bss_17AC.alpha = 0;
            lbl_1_bss_17AC.phase++;
            break;
        case 3:
            lbl_1_bss_17AC.alpha += 4;
            if (lbl_1_bss_17AC.alpha >= 0xFF) {
                lbl_1_bss_17AC.alpha = 0xFF;
            }
            fn_1_47848_inl(arg0, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f);
            if (fn_1_318E4() != 0) {
                HuAudSStreamVolSet(0, 0x7F, 0x3E8);
                fn_1_8D04(0x237, lbl_1_bss_17AC.model[1], 1);
                lbl_1_bss_17AC.alpha = 0;
                fn_1_4FBC8(arg0, 0x30);
                if (frandmod(0x64) < 0x3CU) {
                    lbl_1_bss_17AC.phase++;
                } else {
                    lbl_1_bss_17AC.phase = 0xA;
                }
                if (fn_1_5710(arg0, arg0->g.curPlayer, 2) != 0) {
                    lbl_1_bss_17AC.phase = 0xA;
                }
            }
            break;
        case 4:
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.motion[7], 0.0f, 10.0f, 0);
            fn_1_4FBC8(arg0, 0x32);
            lbl_1_bss_17AC.phase++;
            break;
        case 5:
            if (lbl_1_bss_17AC.motion[7] == Hu3DData[lbl_1_bss_17AC.model[1]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[1]) != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.motion[6], 0.0f, 10.0f, 0x40000001);
                lbl_1_bss_17AC.fx[2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x67], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelPosSet(lbl_1_bss_17AC.fx[2], Hu3DData[lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]].pos.x, 400.0f, Hu3DData[lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]].pos.z);
                Hu3DModelCameraSet(lbl_1_bss_17AC.fx[2], 1);
                Hu3DModelRotSet(lbl_1_bss_17AC.fx[2], 0.0f, 180.0f + player->angle, 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_17AC.fx[2], 1);
                lbl_1_bss_17AC.phase++;
            }
            break;
        case 6:
            if (lbl_1_bss_20[0] == 0 && fn_1_8D04(0x319, lbl_1_bss_17AC.fx[2], 1) != -1) {
                lbl_1_bss_20[0] = 1;
            }
            Hu3DData[lbl_1_bss_17AC.fx[2]].pos.y -= 5.0f;
            if (Hu3DData[lbl_1_bss_17AC.fx[2]].pos.y <= 250.0f) {
                Hu3DData[lbl_1_bss_17AC.fx[2]].pos.y = 250.0f;
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.unk94 = 1.0f;
                lbl_1_bss_17AC.phase++;
            }
            break;
        case 7:
            if (++lbl_1_bss_17AC.alpha >= 0x1E) {
                if (lbl_1_bss_17AC.alpha == 0x1E) {
                    fn_1_8D04(0x31B, lbl_1_bss_17AC.fx[2], 1);
                    lbl_1_bss_20[0] = 0;
                }
                Hu3DData[lbl_1_bss_17AC.fx[2]].pos.y -= 6.0f;
                lbl_1_bss_17AC.unk94 = lbl_1_bss_17AC.unk94 * 0.85f;
                Hu3DModelScaleSet(lbl_1_bss_17AC.fx[2], lbl_1_bss_17AC.unk94, lbl_1_bss_17AC.unk94, lbl_1_bss_17AC.unk94);
                if (lbl_1_bss_17AC.alpha > 0x2D) {
                    Hu3DModelKill(lbl_1_bss_17AC.fx[2]);
                    if ((player->flags & 4) == 0) {
                        if ((player->flags & 2) != 0) {
                            player->flags &= ~2;
                            fn_1_3F278(3, player->unk56);
                        }
                        np = Hu3DData[lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]].pos;
                        player->unk56 = fn_1_3ED3C(4, np);
                        player->flags |= 4;
                        arg0->g.unk1D4 = 0x14;
                    }
                    lbl_1_bss_17AC.alpha = 0;
                    lbl_1_bss_17AC.phase++;
                }
            }
            break;
        case 8:
            if (++lbl_1_bss_17AC.alpha >= 5) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.motion[9], 0.0f, 10.0f, 0x40000001);
                fn_1_8D04(0x237, lbl_1_bss_17AC.model[1], 1);
                fn_1_4FBC8(arg0, 0x33);
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.phase++;
            }
            break;
        case 9:
            lbl_1_bss_17AC.alpha++;
            y = 150.0f + 250.0f * fn_1_4EEA0(0, (f32)lbl_1_bss_17AC.alpha / 60.0f);
            Hu3DData[lbl_1_bss_17AC.model[2]].pos.y = y;
            Hu3DData[lbl_1_bss_17AC.model[1]].pos.y = y;
            if (lbl_1_bss_17AC.alpha >= 0x3C) {
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[1], 1);
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[2], 1);
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.phase = 0;
                ret = 1;
                lbl_1_bss_8[0] = -1;
            }
            break;
        case 10:
            fn_1_4FBC8(arg0, 0x31);
            fn_1_8D04(0x236, lbl_1_bss_17AC.model[1], 1);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.motion[8], 0.0f, 10.0f, 0);
            lbl_1_bss_17AC.phase++;
            break;
        case 11:
            if (lbl_1_bss_17AC.motion[8] == Hu3DData[lbl_1_bss_17AC.model[1]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[1]) != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[1], lbl_1_bss_17AC.motion[6], 0.0f, 10.0f, 0x40000001);
                lbl_1_bss_17AC.holdPos = Hu3DData[lbl_1_bss_17AC.model[1]].pos;
                Hu3D3Dto2D(&Hu3DData[lbl_1_bss_17AC.model[1]].pos, 1, &scr);
                to.x = -120.0f;
                to.y = 140.0f;
                to.z = 0.0f;
                from = scr;
                fn_1_4F144(0, &from, &to, 0x3C, 0x455, 60.0f);
                lbl_1_bss_17AC.alpha = 0xFF;
                lbl_1_bss_17AC.unk80 = 0;
                lbl_1_bss_17AC.phase++;
                HuAudSStreamVolSet(0, 0, 0x3E8);
            }
            break;
        case 12:
            if (++lbl_1_bss_17AC.unk80 < 0x1E) {
                Hu3DData[lbl_1_bss_17AC.model[1]].rot.y -= 1.5f;
                Hu3DData[lbl_1_bss_17AC.model[2]].rot.y -= 1.5f;
            }
            lbl_1_bss_17AC.alpha -= 8;
            if (lbl_1_bss_17AC.alpha <= 0x10) {
                lbl_1_bss_17AC.alpha = 0x10;
            }
            fn_1_47848_inl(arg0, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f, (f32)lbl_1_bss_17AC.alpha / 255.0f);
            if (fn_1_4F1EC(0, &scr) != 0) {
                lbl_1_bss_17AC.phase++;
            }
            np = lbl_1_bss_17AC.holdPos;
            fn_1_4EDB8(&out, np, scr.x, scr.y);
            Hu3DData[lbl_1_bss_17AC.model[1]].pos = Hu3DData[lbl_1_bss_17AC.model[2]].pos = out;
            break;
        case 13:
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[1], 1);
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[2], 1);
            lbl_1_bss_17AC.phase = 0;
            lbl_1_bss_17AC.unk84 = 1;
            ret = 1;
            break;
    }
    return ret;
}

// Card use: ending pose of the "good luck" card (camera shake, then a sub-sequence chosen at random)
// NONMATCHING: logic and call order match; original has one more saved register (_savegpr_26) and different temp registers in the charNo chains
s32 fn_1_4AB58(CARDWORK *arg0)
{
    s32 ret = 0;
    CARDPLAYER *player;
    Mtx mtx;
    Vec lit;
    Vec rel;
    Vec tgt;
    Vec cam;
    s32 hit;
    s32 pick;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_17AC.phase) {
        case 0:
            Hu3DModelPosSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.pos.x, 0.0f, lbl_1_bss_17AC.pos.z);
            Hu3DModelRotSet(lbl_1_bss_17AC.model[0], 0.0f, 180.0f + player->angle, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_17AC.model[0], 1);
            Hu3DMotionTimeSet(lbl_1_bss_17AC.model[0], 100.0f);
            lbl_1_bss_17AC.phase++;
            break;
        case 1:
            if (Hu3DMotionTimeGet(lbl_1_bss_17AC.model[0]) >= 136.0f) {
                Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][2], 0.0f, 10.0f, 0);
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                    lbl_1_bss_20[1] = 0x1FD;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                    lbl_1_bss_20[1] = 0x1E9;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                    lbl_1_bss_20[1] = 0x261;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                    lbl_1_bss_20[1] = 0x2B1;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                    lbl_1_bss_20[1] = 0x289;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                    lbl_1_bss_20[1] = 0x1C1;
                }
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                    lbl_1_bss_20[1] = 0x29D;
                }
                fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                lbl_1_bss_20[1] = 0;
                fn_1_8D04(0x2C7, lbl_1_bss_17AC.model[0], 1);
                fn_1_31AC0(&lbl_1_bss_E68[1], &lbl_1_bss_E68[2]);
                lbl_1_bss_F3C[0] = 0x32;
                lbl_1_bss_17AC.phase++;
                omVibrate(0, 0xF, 0xC, 0);
                omVibrate(1, 0xF, 0xC, 0);
                omVibrate(2, 0xF, 0xC, 0);
                omVibrate(3, 0xF, 0xC, 0);
            }
            break;
        case 2:
            hit = 0;
            if (Hu3DMotionEndCheck(lbl_1_bss_17AC.model[0]) != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[1], 0.0f, 10.0f, 0x40000001);
                hit = 1;
            }
            cam.x = lbl_1_bss_E68[1].x + (f32)frandmod(lbl_1_bss_F3C[0]);
            cam.y = lbl_1_bss_E68[1].y + (f32)frandmod(lbl_1_bss_F3C[0]);
            cam.z = lbl_1_bss_E68[1].z + (f32)frandmod(lbl_1_bss_F3C[0]);
            fn_1_31710(&cam);
            cam.x = lbl_1_bss_E68[2].x + (f32)frandmod(lbl_1_bss_F3C[0]);
            cam.y = lbl_1_bss_E68[2].y + (f32)frandmod(lbl_1_bss_F3C[0]);
            cam.z = lbl_1_bss_E68[2].z + (f32)frandmod(lbl_1_bss_F3C[0]);
            fn_1_31788(&cam);
            if (lbl_1_bss_F3C[0] == 5) {
                omVibrate(0, 0x3C, 4, 2);
                omVibrate(1, 0x3C, 4, 2);
                omVibrate(2, 0x3C, 4, 2);
                omVibrate(3, 0x3C, 4, 2);
            }
            lbl_1_bss_F3C[0] -= 3;
            if (lbl_1_bss_F3C[0] < 3) {
                lbl_1_bss_F3C[0] = 3;
                if (hit != 0) {
                    fn_1_31710(&lbl_1_bss_E68[1]);
                    fn_1_31788(&lbl_1_bss_E68[2]);
                    lbl_1_bss_17AC.alpha = 0;
                    if (lbl_1_bss_17AC.unk84 == 0) {
                        lbl_1_bss_17AC.phase++;
                    } else {
                        lbl_1_bss_17AC.phase = 5;
                    }
                    if (lbl_1_bss_17AC.phase == 5) {
                        lbl_1_bss_8[0] = HuAudSStreamChanPlay(0x10, 2);
                    }
                }
            }
            break;
        case 3:
            PSVECSubtract(&Hu3DData[lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]]].pos, &lbl_1_bss_17AC.pos, &cam);
            PSVECScale(&cam, &cam, 7.0f);
            cam.y = 300.0f;
            PSMTXIdentity(mtx);
            PSMTXRotRad(mtx, 'y', 0.017453292f * player->angle);
            {
                Vec lit = { -75.0f, 0.0f, 0.0f };
                Vec *pl = &lit;
                rel = *pl;
            }
            PSMTXMultVec(mtx, &rel, &rel);
            PSVECAdd(&cam, &lbl_1_bss_17AC.pos, &cam);
            PSVECAdd(&cam, &rel, &cam);
            tgt.x = lbl_1_bss_17AC.pos.x;
            tgt.y = lbl_1_bss_17AC.pos.y;
            tgt.z = lbl_1_bss_17AC.pos.z;
            tgt.y += 150.0f;
            PSVECAdd(&tgt, &rel, &tgt);
            fn_1_317F0(&Hu3DCamera[0].pos, &cam, &Hu3DCamera[0].target, &tgt);
            lbl_1_bss_17AC.phase++;
            break;
        case 4:
            if (fn_1_318E4() != 0) {
                lbl_1_bss_17AC.phase++;
            }
            if (lbl_1_bss_17AC.phase == 5) {
                lbl_1_bss_8[0] = HuAudSStreamChanPlay(0x10, 2);
            }
            break;
        case 5:
            fn_1_8D04(0x2C9, lbl_1_bss_17AC.model[0], 1);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[4], 0.0f, 10.0f, 0);
            fn_1_4FBC8(arg0, 0x29);
            if (lbl_1_bss_17AC.motion[4] == Hu3DData[lbl_1_bss_17AC.model[0]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[0]) != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[1], 0.0f, 10.0f, 0x40000001);
            }
            fn_1_4FBC8(arg0, 0x2A);
            if (lbl_1_bss_17AC.motion[4] == Hu3DData[lbl_1_bss_17AC.model[0]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[0]) != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[1], 0.0f, 10.0f, 0x40000001);
            }
            fn_1_4FBC8(arg0, 0x2B);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[2], 0.0f, 10.0f, 0);
            fn_1_8D04(0x2CB, lbl_1_bss_17AC.model[0], 1);
            if ((player->flags & 0x1000) != 0) {
                pick = frandmod(2);
            } else {
                pick = frandmod(3);
            }
            lbl_1_bss_17AC.unk78 = pick;
            // The three slot words are tested at raw offsets 0x34, 0x90, 0x3C, 0x148 of the work
            if (lbl_1_bss_17AC.unk78 == 0 && arg0->player[0].unk34 == -1 && arg0->player[1].unk34 == -1 && arg0->player[0].unk3C == -1 && arg0->player[3].unk34 == -1) {
                lbl_1_bss_17AC.unk78 = 1;
            }
            lbl_1_bss_17AC.phase++;
            break;
        case 6:
            if (fn_1_4B840(arg0) != 0) {
                lbl_1_bss_17AC.phase = lbl_1_bss_17AC.unk78 + lbl_1_bss_17AC.phase + 1;
            }
            break;
        case 7:
            if (fn_1_4BDD4(arg0) != 0) {
                lbl_1_bss_17AC.phase = 0xA;
            }
            break;
        case 8:
            if (fn_1_4C1E4(arg0) != 0) {
                lbl_1_bss_17AC.phase = 0xA;
            }
            break;
        case 9:
            if (fn_1_4D8C4(arg0) != 0) {
                lbl_1_bss_17AC.phase = 0xA;
            }
            break;
        case 10:
            if (fn_1_4E388(arg0) != 0) {
                lbl_1_bss_17AC.phase = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

// Card use: shows a result sprite that pops up and shrinks away
s32 fn_1_4B840(CARDWORK *arg0)
{
    s32 ret = 0;
    s32 tbl[10] = { 3, 4, 3, 0, 2, 3, 2, 0, 1, 0 };

    switch (lbl_1_bss_17AC.state) {
        case 0:
            if (lbl_1_bss_17AC.motion[2] == Hu3DData[lbl_1_bss_17AC.model[0]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[0]) != 0) {
                lbl_1_bss_17AC.spr = espEntry(lbl_1_data_2B4[lbl_1_bss_17AC.unk78 + 0x12], 0, 0);
                espDrawNoSet(lbl_1_bss_17AC.spr, 0);
                espPosSet(lbl_1_bss_17AC.spr, 210.0f, 100.0f);
                espScaleSet(lbl_1_bss_17AC.spr, 3.0f, 3.0f);
                lbl_1_bss_17AC.unk80 = 0x1E;
                lbl_1_bss_17AC.state++;
            }
            break;
        case 1:
            lbl_1_bss_17AC.unk80 -= 1;
            if (lbl_1_bss_17AC.unk80 <= 0xA) {
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.unk80 = 0xA;
                lbl_1_bss_17AC.state++;
                HuAudFXPlay(0x438);
            }
            espScaleSet(lbl_1_bss_17AC.spr, 0.1f * (f32)lbl_1_bss_17AC.unk80, 0.1f * (f32)lbl_1_bss_17AC.unk80);
            break;
        case 2:
            espScaleSet(lbl_1_bss_17AC.spr, 1.0f + 0.05f * (f32)tbl[lbl_1_bss_17AC.alpha], 1.0f + 0.05f * (f32)tbl[lbl_1_bss_17AC.alpha]);
            lbl_1_bss_17AC.alpha++;
            if (lbl_1_bss_17AC.alpha > 0xA) {
                espScaleSet(lbl_1_bss_17AC.spr, 1.0f, 1.0f);
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.unk80 = 0xA;
                lbl_1_bss_17AC.state++;
            }
            break;
        case 3:
            if (++lbl_1_bss_17AC.alpha >= 0x1E) {
                lbl_1_bss_17AC.unk80 -= 1;
                if (lbl_1_bss_17AC.unk80 <= 0) {
                    lbl_1_bss_17AC.unk80 = 0;
                    lbl_1_bss_17AC.state++;
                }
                espScaleSet(lbl_1_bss_17AC.spr, 0.1f * (f32)lbl_1_bss_17AC.unk80, 0.1f * (f32)lbl_1_bss_17AC.unk80);
            }
            break;
        case 4:
            espKill(lbl_1_data_2B4[lbl_1_bss_17AC.unk78 + 0x12]);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[1], 0.0f, 30.0f, 0x40000001);
            lbl_1_bss_17AC.state = 0;
            ret = 1;
            break;
    }
    return ret;
}

// Card use: white flash, then the three card slots of every player are shuffled among the players
s32 fn_1_4BDD4(CARDWORK *arg0)
{
    s32 ret = 0;
    s32 pool[12];
    s32 cnt[4];
    s32 used[4];
    CARDPLAYER *p;
    s32 j;
    s32 n;
    s32 q;
    s32 i;
    s32 r;

    switch (lbl_1_bss_17AC.state) {
        case 0:
            fn_1_4FBC8(arg0, 0x2C);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[5], 0.0f, 10.0f, 0);
            lbl_1_bss_17AC.state++;
            lbl_1_bss_20[0] = 0;
            break;
        case 1:
            if (++lbl_1_bss_20[0] == 0x1E) {
                fn_1_8D04(0x2CC, lbl_1_bss_17AC.model[0], 1);
            }
            if (lbl_1_bss_17AC.motion[5] == Hu3DData[lbl_1_bss_17AC.model[0]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[0]) != 0) {
                WipeCreate(2, 0, 0x3C);
                WipeColorSet(0xFF, 0xFF, 0xFF);
                lbl_1_bss_17AC.state++;
                omVibrate(0, 0x3C, 6, 6);
                omVibrate(1, 0x3C, 6, 6);
                omVibrate(2, 0x3C, 6, 6);
                omVibrate(3, 0x3C, 6, 6);
                HuAudFXPlay(0x439);
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 2:
            if (WipeCheckEnd() == 0) {
                memset(pool, -1, 0x30);
                n = 0;
                for (i = 0; i < 4; i++) {
                    cnt[i] = used[i] = 0;
                    p = &arg0->player[i];
                    for (j = 0; j < 3; j++) {
                        if (p->slot[j] == -1) {
                            break;
                        }
                        pool[n] = p->slot[j];
                        n++;
                    }
                    p->unk34 = p->unk38 = p->unk3C = -1;
                }
                q = n / 4;
                for (i = 0; i < q * 4; i++) {
                    do {
                        r = frandmod(0x64) / 25;
                    } while (cnt[r] >= q);
                    arg0->player[r].slot[cnt[r]] = pool[i];
                    cnt[r]++;
                }
                for (i = q * 4; i < n; i++) {
                    do {
                        r = frandmod(0x64) / 25;
                    } while (used[r] != 0);
                    arg0->player[r].slot[cnt[r]] = pool[i];
                    used[r] = 1;
                }
                fn_1_2FFAC(arg0);
                WipeCreate(1, 0, 0x3C);
                lbl_1_bss_17AC.state++;
            }
            break;
        case 3:
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_17AC.state = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

// Card use: summons lightning bolts that strike a random player
// NONMATCHING: logic and call order match; hidden by-value Vec copies / pointer registers of the original are not reproduced
s32 fn_1_4C1E4(CARDWORK *arg0)
{
    s32 ret = 0;
    Vec rot = { 0.0f, 0.0f, 0.0f };
    CARDPLAYER *player;
    Mtx m1;
    Mtx m2;
    Vec v;
    Vec sc;
    Vec lit;
    Vec *pp;
    Vec to;
    Vec from;
    Vec out;
    Vec np;
    s32 i;
    s32 j;

    player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    switch (lbl_1_bss_17AC.state) {
        case 0:
            fn_1_4FBC8(arg0, 0x2D);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[5], 0.0f, 10.0f, 0);
            lbl_1_bss_17AC.state++;
            lbl_1_bss_20[0] = 0;
            break;
        case 1:
            if (++lbl_1_bss_20[0] == 0x1E) {
                fn_1_8D04(0x2CC, lbl_1_bss_17AC.model[0], 1);
            }
            if (lbl_1_bss_17AC.motion[5] == Hu3DData[lbl_1_bss_17AC.model[0]].motId && Hu3DMotionEndCheck(lbl_1_bss_17AC.model[0]) != 0) {
                for (i = 0; i < 2; i++) {
                    lbl_1_bss_17AC.fx[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[i + 0x4E], HU_MEMNUM_OVL, HEAP_MODEL));
                    Hu3DModelPosSet(lbl_1_bss_17AC.fx[i], 0.0f, 0.0f, 0.0f);
                    Hu3DModelAttrSet(lbl_1_bss_17AC.fx[i], 1);
                    Hu3DModelLayerSet(lbl_1_bss_17AC.fx[i], 3);
                    Hu3DModelCameraSet(lbl_1_bss_17AC.fx[i], 1);
                    Hu3DModelScaleSet(lbl_1_bss_17AC.fx[i], 0.5f, 0.5f, 1.0f);
                }
                lit.x = 0.0f;
                lit.y = 200.0f;
                lit.z = -150.0f;
                pp = &lit;
                v = *pp;
                PSMTXIdentity(m1);
                PSMTXRotRad(m1, 'y', 0.017453292f * player->angle);
                PSMTXMultVec(m1, &v, &v);
                PSVECAdd(&v, &lbl_1_bss_17AC.pos, &lbl_1_bss_17AC.rel);
                Hu3DGLightPosSet(lbl_1_bss_17AC.light[1], lbl_1_bss_17AC.rel.x, lbl_1_bss_17AC.rel.y, lbl_1_bss_17AC.rel.z, 0.0f, 1.0f, 0.0f);
                lbl_1_bss_17AC.lightL[0] = Hu3DLLightCreate(lbl_1_bss_17AC.fx[0], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, 0.0f, 0.0f, -1.0f, 0xFF, 0xFF, 0xFF);
                Hu3DLLightInfinitytSet(lbl_1_bss_17AC.fx[0], lbl_1_bss_17AC.lightL[0]);
                lbl_1_bss_17AC.lightL[1] = Hu3DLLightCreate(lbl_1_bss_17AC.fx[1], Hu3DCamera[0].pos.x, Hu3DCamera[0].pos.y, Hu3DCamera[0].pos.z, 0.0f, 0.0f, -1.0f, 0xFF, 0xFF, 0xFF);
                Hu3DLLightInfinitytSet(lbl_1_bss_17AC.fx[1], lbl_1_bss_17AC.lightL[1]);
                np = lbl_1_bss_17AC.rel;
                fn_1_3ED3C(9, np);
                rot.y = 180.0f + player->angle;
                fn_1_3F498(9, 0, rot);
                lit.x = 0.5f;
                lit.y = 0.5f;
                lit.z = 1.0f;
                pp = &lit;
                sc = *pp;
                fn_1_3F6B0(9, 0, sc);
                lbl_1_bss_17AC.unk80 = 0;
                lbl_1_bss_17AC.state++;
                lbl_1_bss_17AC.col = 0;
                fn_1_8D04(0x44C, lbl_1_bss_17AC.model[0], 1);
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 2:
            lbl_1_bss_17AC.col += 4;
            if (lbl_1_bss_17AC.col > 0xFF) {
                lbl_1_bss_17AC.col = 0xFF;
            }
            Hu3DGLightColorSet(lbl_1_bss_17AC.light[1], lbl_1_bss_17AC.col, lbl_1_bss_17AC.col, lbl_1_bss_17AC.col, lbl_1_bss_17AC.col);
            if (++lbl_1_bss_17AC.unk80 > 0x37) {
                Hu3DModelPosSetV(lbl_1_bss_17AC.fx[0], &lbl_1_bss_17AC.rel);
                rot.y = 180.0f + player->angle;
                Hu3DModelRotSetV(lbl_1_bss_17AC.fx[0], &rot);
                Hu3DModelAttrReset(lbl_1_bss_17AC.fx[0], 1);
                lbl_1_bss_17AC.alpha = 0;
                lbl_1_bss_17AC.unk80 = 0;
                lbl_1_bss_17AC.state++;
            }
            break;
        case 3:
            if (++lbl_1_bss_17AC.alpha >= 0x96) {
                if (lbl_1_bss_17AC.col >= 8) {
                    lbl_1_bss_17AC.col -= 8;
                }
                Hu3DGLightColorSet(lbl_1_bss_17AC.light[1], lbl_1_bss_17AC.col, lbl_1_bss_17AC.col, lbl_1_bss_17AC.col, lbl_1_bss_17AC.col);
            }
            if (fn_1_3F714(9, 0) != 0) {
                if (++lbl_1_bss_17AC.unk80 > 0x1E) {
                    Hu3DModelAttrSet(lbl_1_bss_17AC.fx[0], 1);
                    np = lbl_1_bss_17AC.rel;
                    fn_1_3ED3C(0xB, np);
                    lit.x = 0.0f;
                    lit.y = 0.0f;
                    lit.z = 0.0f;
                    lit.y = 180.0f + player->angle;
                    pp = &lit;
                    v = *pp;
                    fn_1_3F498(0xB, 0, v);
                    lit.x = 0.5f;
                    lit.y = 0.5f;
                    lit.z = 1.0f;
                    pp = &lit;
                    sc = *pp;
                    fn_1_3F6B0(0xB, 0, sc);
                    lbl_1_bss_17AC.unk80 = 0;
                    lbl_1_bss_17AC.state++;
                    omVibrate(arg0->g.idx[arg0->g.curPlayer], 0x32, 6, 6);
                    fn_1_8D04(0x41E, lbl_1_bss_17AC.fx[0], 1);
                }
            }
            break;
        case 4:
            if (fn_1_3F714(0xB, 0) != 0) {
                fn_1_3F278(0xB, 0);
                np = lbl_1_bss_17AC.rel;
                fn_1_3ED3C(0xC, np);
                lit.x = 0.0f;
                lit.y = 0.0f;
                lit.z = 0.0f;
                lit.y = 180.0f + player->angle;
                pp = &lit;
                v = *pp;
                fn_1_3F498(0xC, 0, v);
                lit.x = 0.5f;
                lit.y = 0.5f;
                lit.z = 1.0f;
                pp = &lit;
                sc = *pp;
                fn_1_3F6B0(0xC, 0, sc);
                lbl_1_bss_17AC.unk80 = 0;
                lbl_1_bss_17AC.state++;
            }
            break;
        case 5:
            if (++lbl_1_bss_17AC.unk80 == 0xA) {
                np = lbl_1_bss_17AC.rel;
                fn_1_3ED3C(0xA, np);
                lit.x = 0.0f;
                lit.y = 0.0f;
                lit.z = 0.0f;
                lit.y = 180.0f + player->angle;
                pp = &lit;
                v = *pp;
                fn_1_3F498(0xA, 0, v);
                lit.x = 0.5f;
                lit.y = 0.5f;
                lit.z = 1.0f;
                pp = &lit;
                sc = *pp;
                fn_1_3F6B0(0xA, 0, sc);
                omVibrate(arg0->g.idx[arg0->g.curPlayer], 0xF, 0xC, 0);
                fn_1_8D04(0x41F, lbl_1_bss_17AC.fx[0], 1);
                fn_1_8D04(0x44D, lbl_1_bss_17AC.fx[0], 1);
            }
            if (fn_1_3F714(0xC, 0) != 0) {
                fn_1_3F278(0xC, 0);
                Hu3DModelPosSetV(lbl_1_bss_17AC.fx[1], &lbl_1_bss_17AC.rel);
                rot.y = 180.0f + player->angle;
                Hu3DModelRotSetV(lbl_1_bss_17AC.fx[1], &rot);
                Hu3DModelCameraSet(lbl_1_bss_17AC.fx[1], 1);
                Hu3DModelLayerSet(lbl_1_bss_17AC.fx[1], 7);
                Hu3DModelAttrReset(lbl_1_bss_17AC.fx[1], 1);
                lbl_1_bss_17AC.state++;
            }
            break;
        case 6:
            if (fn_1_3F714(0xA, 0) != 0) {
                Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[1], 0.0f, 30.0f, 0x40000001);
                lbl_1_bss_17AC.unk88 = frandmod(0x64) / 25;
                lbl_1_bss_17AC.holdPos = Hu3DData[lbl_1_bss_17AC.fx[1]].pos;
                Hu3D3Dto2D(&Hu3DData[lbl_1_bss_17AC.fx[1]].pos, 1, &sc);
                j = 0;
                while (1) {
                    if (arg0->g.idx[j] == lbl_1_bss_17AC.unk88) {
                        break;
                    }
                    j++;
                }
                {
                    Vec a = { 0.0f, 0.0f, 0.0f };
                    Vec *pa = &a;
                    Vec b;
                    a.x = lbl_1_data_528[j].x - 7.0f;
                    a.y = lbl_1_data_528[j].y - 12.0f;
                    b = *pa;
                    to = b;
                }
                from = sc;
                fn_1_4F144(0, &from, &to, 0x3C, 0x21, 0.0f);
                lbl_1_bss_17AC.angle = 0.0f;
                lbl_1_bss_17AC.unk94 = 1.0f;
                lbl_1_bss_17AC.unk80 = 0;
                lbl_1_bss_17AC.state++;
                fn_1_8D04(0x353, lbl_1_bss_17AC.fx[1], 1);
            }
            break;
        case 7:
            fn_1_8D04(0x8353, lbl_1_bss_17AC.fx[1], 1);
            lbl_1_bss_17AC.unk94 = 0.5f - 0.4f * fn_1_4EEA0(0, (f32)lbl_1_bss_17AC.unk80 / 60.0f);
            lbl_1_bss_17AC.angle = lbl_1_bss_17AC.angle - (10.0f + 5.5f * fn_1_4EEA0(0, (f32)lbl_1_bss_17AC.unk80 / 60.0f));
            PSMTXIdentity(m1);
            PSMTXRotRad(m2, 'y', 0.017453292f * (180.0f + player->angle));
            PSMTXConcat(m1, m2, m1);
            PSMTXRotRad(m2, 'z', 0.017453292f * lbl_1_bss_17AC.angle);
            PSMTXConcat(m1, m2, m1);
            Hu3DMtxRotGet(m1, &rot);
            Hu3DModelRotSetV(lbl_1_bss_17AC.fx[1], &rot);
            Hu3DModelScaleSet(lbl_1_bss_17AC.fx[1], lbl_1_bss_17AC.unk94, lbl_1_bss_17AC.unk94, lbl_1_bss_17AC.unk94);
            fn_1_4F1EC(0, &v);
            np = lbl_1_bss_17AC.holdPos;
            fn_1_4EDB8(&out, np, v.x, v.y);
            Hu3DData[lbl_1_bss_17AC.fx[1]].pos = out;
            if (lbl_1_bss_17AC.unk80 == 0x28) {
                Hu3DModelCameraSet(lbl_1_bss_17AC.fx[1], 2);
            }
            if (++lbl_1_bss_17AC.unk80 > 0x3C) {
                Hu3DModelAttrSet(lbl_1_bss_17AC.fx[1], 1);
                {
                    CARDPLAYER *pl = &arg0->player[lbl_1_bss_17AC.unk88];
                    pl->unk4C = pl->unk4C + 1;
                    pl->unk40 = pl->unk44 + (pl->unk48 * 2 + pl->unk4C * -1);
                }
                fn_1_2FFAC(arg0);
                Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_17AC.unk88], lbl_1_bss_430[lbl_1_bss_17AC.unk88][1], 0.0f, 10.0f, 0);
                if (lbl_1_bss_17AC.unk88 == arg0->g.idx[arg0->g.curPlayer]) {
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x200;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1EC;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x264;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2B4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x28C;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1C4;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x2A0;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                }
                lbl_1_bss_17AC.state++;
                HuAudFXPlay(8);
            }
            if (lbl_1_bss_17AC.unk80 == 0x3A) {
                omVibrate(lbl_1_bss_17AC.unk88, 0xF, 0xC, 0);
            }
            break;
        case 8:
            if (Hu3DMotionEndCheck(lbl_1_bss_468[lbl_1_bss_17AC.unk88]) != 0) {
                Hu3DLLightKill(lbl_1_bss_17AC.fx[0], lbl_1_bss_17AC.lightL[0]);
                Hu3DLLightKill(lbl_1_bss_17AC.fx[1], lbl_1_bss_17AC.lightL[1]);
                for (i = 0; i < 2; i++) {
                    Hu3DModelKill(lbl_1_bss_17AC.fx[i]);
                }
                lbl_1_bss_17AC.state = 0;
                ret = 1;
                lbl_1_bss_12A8.insert[0] = GwPlayerConf[lbl_1_bss_17AC.unk88].charNo;
                fn_1_4FBC8(arg0, 0x42);
            }
            break;
    }
    return ret;
}

// Card use: the light beam from the item hook, ending with a black wipe
// NONMATCHING: logic and call order match; the original expands an inline helper (4 literal Vecs, _savegpr_26) at each of the 4 mtx/pos sites
s32 fn_1_4D8C4(CARDWORK *arg0)
{
    s32 ret = 0;
    Mtx mtx;
    Vec pos;
    Vec rot;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec *pp;

    switch (lbl_1_bss_17AC.state) {
        case 0:
            fn_1_4FBC8(arg0, 0x2E);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[3], 0.0f, 10.0f, 0);
            Hu3DMotionTimeSet(lbl_1_bss_17AC.model[3], 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_17AC.model[4], 0.0f);
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[3], 1);
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[4], 1);
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[3], 0x40000002);
            Hu3DModelAttrSet(lbl_1_bss_17AC.model[4], 0x40000002);
            lbl_1_bss_17AC.state++;
            break;
        case 1:
            if (lbl_1_bss_17AC.motion[3] == Hu3DData[lbl_1_bss_17AC.model[0]].motId) {
                if (Hu3DMotionTimeGet(lbl_1_bss_17AC.model[0]) >= 50.0f) {
                    Hu3DMotionShiftSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][2], 0.0f, 10.0f, 0x40000001);
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x1F9;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1E5;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x25D;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2AD;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x285;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1BD;
                    }
                    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x299;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                    lbl_1_bss_20[1] = 0;
                    Hu3DModelObjMtxGet(lbl_1_bss_17AC.model[0], lbl_1_data_B98, mtx);
                    d.x = 0.0f;
                    d.y = 0.0f;
                    d.z = 0.0f;
                    pp = &d;
                    d.x = mtx[0][3];
                    d.y = mtx[1][3];
                    d.z = mtx[2][3];
                    pos = *pp;
                    Hu3DMtxRotGet(mtx, &rot);
                    Hu3DModelPosSetV(lbl_1_bss_17AC.model[3], &pos);
                    Hu3DModelRotSetV(lbl_1_bss_17AC.model[3], &rot);
                    Hu3DModelPosSetV(lbl_1_bss_17AC.model[4], &pos);
                    Hu3DModelRotSetV(lbl_1_bss_17AC.model[4], &rot);
                    Hu3DModelAttrReset(lbl_1_bss_17AC.model[3], 1);
                    Hu3DModelAttrReset(lbl_1_bss_17AC.model[3], 0x40000002);
                    lbl_1_bss_17AC.col = 0;
                    lbl_1_bss_17AC.state++;
                    omVibrate(0, 0xAA, 4, 2);
                    omVibrate(1, 0xAA, 4, 2);
                    omVibrate(2, 0xAA, 4, 2);
                    omVibrate(3, 0xAA, 4, 2);
                    lbl_1_bss_20[0] = fn_1_8D04(0x43A, lbl_1_bss_17AC.model[4], 1);
                }
            }
            break;
        case 2:
            lbl_1_bss_17AC.col += 0xC;
            if (lbl_1_bss_17AC.col > 0xC8) {
                lbl_1_bss_17AC.col = 0xC8;
            }
            Hu3DGLightColorSet(lbl_1_bss_17AC.light[1], lbl_1_bss_17AC.col, lbl_1_bss_17AC.col / 2, 0, 0x7F);
            Hu3DModelObjMtxGet(lbl_1_bss_17AC.model[0], lbl_1_data_B98, mtx);
            c.x = 0.0f;
            c.y = 0.0f;
            c.z = 0.0f;
            pp = &c;
            c.x = mtx[0][3];
            c.y = mtx[1][3];
            c.z = mtx[2][3];
            pos = *pp;
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(lbl_1_bss_17AC.model[3], &pos);
            Hu3DModelRotSetV(lbl_1_bss_17AC.model[3], &rot);
            Hu3DModelPosSetV(lbl_1_bss_17AC.model[4], &pos);
            Hu3DModelRotSetV(lbl_1_bss_17AC.model[4], &rot);
            fn_1_8D04(0x843A, lbl_1_bss_17AC.model[4], 1);
            if (Hu3DMotionTimeGet(lbl_1_bss_17AC.model[3]) >= 26.0f) {
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[3], 1);
                Hu3DModelAttrReset(lbl_1_bss_17AC.model[4], 1);
                Hu3DModelAttrReset(lbl_1_bss_17AC.model[4], 0x40000002);
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[4], 0x40000001);
                lbl_1_bss_17AC.state++;
            }
            break;
        case 3:
            Hu3DModelObjMtxGet(lbl_1_bss_17AC.model[0], lbl_1_data_B98, mtx);
            b.x = 0.0f;
            b.y = 0.0f;
            b.z = 0.0f;
            pp = &b;
            b.x = mtx[0][3];
            b.y = mtx[1][3];
            b.z = mtx[2][3];
            pos = *pp;
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(lbl_1_bss_17AC.model[4], &pos);
            Hu3DModelRotSetV(lbl_1_bss_17AC.model[4], &rot);
            fn_1_8D04(0x843A, lbl_1_bss_17AC.model[4], 1);
            if (Hu3DMotionTimeGet(lbl_1_bss_17AC.model[0]) >= 170.0f) {
                WipeCreate(2, 0, 0x3C);
                WipeColorSet(0, 0, 0);
                lbl_1_bss_17AC.state++;
                HuAudFXFadeOut(lbl_1_bss_20[0], 0x64);
            }
            break;
        case 4:
            Hu3DModelObjMtxGet(lbl_1_bss_17AC.model[0], lbl_1_data_B98, mtx);
            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 0.0f;
            pp = &a;
            a.x = mtx[0][3];
            a.y = mtx[1][3];
            a.z = mtx[2][3];
            pos = *pp;
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(lbl_1_bss_17AC.model[4], &pos);
            Hu3DModelRotSetV(lbl_1_bss_17AC.model[4], &rot);
            if (WipeCheckEnd() == 0) {
                fn_1_2FBCC(arg0);
                Hu3DMotionSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_430[arg0->g.idx[arg0->g.curPlayer]][6]);
                Hu3DGLightColorSet(lbl_1_bss_17AC.light[1], 0, 0, 0, 0);
                Hu3DMotionSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[1]);
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[0], 0x40000001);
                Hu3DModelAttrSet(lbl_1_bss_17AC.model[4], 1);
                Hu3DModelHookReset(lbl_1_bss_17AC.model[0]);
                WipeCreate(1, 0, 0x3C);
                lbl_1_bss_17AC.state++;
                HuAudFXStop(lbl_1_bss_20[0]);
            }
            break;
        case 5:
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_17AC.state = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_4E388(CARDWORK *arg0)
{
    s32 result = 0;

    switch (lbl_1_bss_17AC.state) {
        case 0:
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[4], 0.0f, 10.0f, 0);
            lbl_1_bss_17AC.state++;
            break;
        case 1:
            fn_1_8D04(0x2C9, lbl_1_bss_17AC.model[0], 1);
            fn_1_4FBC8(arg0, 0x2F);
            Hu3DMotionShiftSet(lbl_1_bss_17AC.model[0], lbl_1_bss_17AC.motion[0], 0.0f, 10.0f, 0);
            HuAudSStreamFadeOut(lbl_1_bss_8[0], 0x3E8);
            lbl_1_bss_17AC.state++;
            lbl_1_bss_20[0] = 0;
            break;
        case 2:
            if (++lbl_1_bss_20[0] == 0x32) {
                fn_1_8D04(0x2CC, lbl_1_bss_17AC.model[0], 1);
            }
            if (lbl_1_bss_17AC.motion[0] == Hu3DData[lbl_1_bss_17AC.model[0]].motId) {
                if (Hu3DMotionTimeGet(lbl_1_bss_17AC.model[0]) >= 100.0f) {
                    Hu3DModelAttrSet(lbl_1_bss_17AC.model[0], 1);
                    lbl_1_bss_17AC.state = 0;
                    result = 1;
                    lbl_1_bss_20[0] = 0;
                }
            }
            break;
    }
    return result;
}

void fn_1_4E5A4(void)
{
    lbl_1_bss_1944.buf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(0x140, 0xF0, 4, 0, 0), HU_MEMNUM_OVL);
    lbl_1_bss_1944.tex[0] = HuSprAnimRead(HuDataSelHeapReadNum(0x1100DC, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1944.tex[1] = HuSprAnimRead(HuDataSelHeapReadNum(0x1100DD, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1944.ind0.x = 0.0f;
    lbl_1_bss_1944.ind0.y = 0.0f;
    lbl_1_bss_1944.ind0.z = 0.0f;
    lbl_1_bss_1944.ind1.x = 0.0f;
    lbl_1_bss_1944.ind1.y = 0.0f;
    lbl_1_bss_1944.ind1.z = 0.0f;
    {
        GXColor color = { 0, 0, 0, 0 };
        GXColor *pp = &color;
        lbl_1_bss_1944.color = *pp;
    }
    lbl_1_bss_1944.scroll = 0.0f;
    lbl_1_bss_1944.scrollSpeed = -0.02f;
}

void fn_1_4E758(void)
{
    if (lbl_1_bss_1944.buf != 0) {
        HuMemDirectFree(lbl_1_bss_1944.buf);
        lbl_1_bss_1944.buf = 0;
    }
}

void fn_1_4E7A8(s16 layerNo)
{
    HU3DWATER *water = &Hu3DWaterData;
    s32 pause;

    if ((Hu3DCameraBit & 1) != 0) {
        GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
        GXSetTexCopyDst(0x140, 0xF0, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(lbl_1_bss_1944.buf, GX_FALSE);
        if ((pause = omUPauseFlag + omPauseChk()) == 0) {
            (void)0; // original body compiled to nothing
        }
    }
}

void fn_1_4E848(Vec *arg0, Vec *arg1)
{
    lbl_1_bss_1944.ind0.x = arg0->x;
    lbl_1_bss_1944.ind0.y = arg0->y;
    lbl_1_bss_1944.ind0.z = arg0->z;
    lbl_1_bss_1944.ind1.x = arg1->x;
    lbl_1_bss_1944.ind1.y = arg1->y;
    lbl_1_bss_1944.ind1.z = arg1->z;
}

void fn_1_4E8AC(GXColor *arg0)
{
    lbl_1_bss_1944.color = *arg0;
}

void fn_1_4E8D8(f32 arg0)
{
    lbl_1_bss_1944.scrollSpeed = arg0;
}

void fn_1_4E8E8(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    HU3DCAMERA *cam;
    Mtx tmp;
    Mtx scale;
    Mtx tex;
    Mtx proj;
    Mtx inv;
    GXTexObj texObj;
    s32 pause;

    cam = &Hu3DCamera[Hu3DCameraNo];
    if ((pause = omUPauseFlag + omPauseChk()) == 0) {
        lbl_1_bss_1944.scroll += lbl_1_bss_1944.scrollSpeed;
    }
    GXInitTexObj(&texObj, lbl_1_bss_1944.buf, 0x140, 0xF0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(lbl_1_bss_1944.tex[0], 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_1944.tex[1], 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
#ifdef TARGET_PC
    C_MTXLightPerspective(proj, cam->fov, PortWsViewAspect(1.2f, cam->viewportX, cam->viewportY, cam->viewportW, cam->viewportH), 0.5f, -0.5f, 0.5f, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(proj, cam->fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, inv);
    PSMTXConcat(inv, drawObj->matrix, tmp);
    PSMTXConcat(proj, Hu3DCameraMtx, tex);
    PSMTXConcat(tex, tmp, tex);
    GXLoadTexMtxImm(tex, 0x21, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x21, GX_FALSE, 0x7D);
    PSMTXTrans(tmp, 0.0f, lbl_1_bss_1944.scroll, 0.0f);
    PSMTXScale(scale, 0.8f, 0.8f, 1.0f);
    PSMTXConcat(scale, tmp, tex);
    GXLoadTexMtxImm(tex, 0x1E, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetTevColor(GX_TEVREG0, lbl_1_bss_1944.color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])&lbl_1_bss_1944.ind0, -1);
}

void fn_1_4EDB8(Vec *arg0, Vec arg1, f32 arg2, f32 arg3)
{
    Vec diff;
    f32 dist;
    Vec scr;
    Vec out;
    Vec *pp;

    PSVECSubtract(&Hu3DCamera[0].pos, &arg1, &diff);
    dist = PSVECMag(&diff);
    {
        Vec p = { 0.0f, 0.0f, 0.0f };
        p.x = arg2;
        p.y = arg3;
        p.z = dist;
        pp = &p;
        scr = *pp;
    }
    Hu3D2Dto3D(&scr, 1, &out);
    *arg0 = out;
}

f32 fn_1_4EEA0(s32 arg0, f32 arg1)
{
    f32 ret;

    if (arg1 >= 1.0f) {
        arg1 = 1.0f;
    }
    switch (arg0) {
        case 0:
            ret = (f32)(1.0 - cos((M_PI * (f64)(90.0f * arg1)) / 180.0));
            break;
        case 1:
            ret = (f32)sin((M_PI * (f64)(90.0f * arg1)) / 180.0);
            break;
        case 2:
            ret = (f32)((1.0 - cos((M_PI * (f64)(180.0f * arg1)) / 180.0)) / 2.0);
            break;
        case 3:
            if (arg1 < 0.5) {
                ret = (f32)sin((M_PI * (f64)(90.0f * arg1)) / 180.0);
            } else {
                ret = (f32)(2.0 - cos((M_PI * (f64)(90.0f * arg1)) / 180.0));
            }
            ret = ret / 2.0f;
            break;
        case 4:
            ret = arg1;
            break;
        case 5:
            ret = (f32)sin((M_PI * (f64)(180.0f * arg1)) / 180.0);
            break;
    }
    return ret;
}

void fn_1_4F114(void)
{
    memset(lbl_1_bss_12FC, 0, sizeof(lbl_1_bss_12FC));
}

void fn_1_4F144(s32 arg0, Vec *arg1, Vec *arg2, s32 arg3, s32 arg4, f32 arg5)
{
    lbl_1_bss_12FC[arg0].time = 0;
    lbl_1_bss_12FC[arg0].start = *arg1;
    lbl_1_bss_12FC[arg0].end = *arg2;
    lbl_1_bss_12FC[arg0].frames = arg3;
    lbl_1_bss_12FC[arg0].amp = arg5;
    lbl_1_bss_12FC[arg0].flags = arg4;
}

s32 fn_1_4F1EC(s32 arg0, Vec *arg1)
{
    f32 ratio;
    s32 mode;
    f32 e;

    ratio = (f32)lbl_1_bss_12FC[arg0].time;
    ratio = ratio / (f32)lbl_1_bss_12FC[arg0].frames;
    *arg1 = lbl_1_bss_12FC[arg0].start;
    mode = lbl_1_bss_12FC[arg0].flags & 0xF;
    if (mode != 0) {
        e = fn_1_4EEA0(mode - 1, ratio);
        arg1->x += e * (lbl_1_bss_12FC[arg0].end.x - lbl_1_bss_12FC[arg0].start.x);
    }
    mode = (lbl_1_bss_12FC[arg0].flags & 0xF0) >> 4;
    if (mode != 0) {
        e = fn_1_4EEA0(mode - 1, ratio);
        arg1->y += e * (lbl_1_bss_12FC[arg0].end.y - lbl_1_bss_12FC[arg0].start.y);
    }
    mode = (lbl_1_bss_12FC[arg0].flags & 0xF00) >> 8;
    if (mode == 0) {
    } else if (mode == 1) {
        arg1->x -= lbl_1_bss_12FC[arg0].amp * fn_1_4EEA0(5, ratio);
    } else if (mode == 2) {
        arg1->x += lbl_1_bss_12FC[arg0].amp * fn_1_4EEA0(5, ratio);
    } else if (mode == 3) {
        arg1->y = arg1->y - (lbl_1_bss_12FC[arg0].amp * fn_1_4EEA0(5, ratio));
    } else {
        arg1->y = arg1->y + (lbl_1_bss_12FC[arg0].amp * fn_1_4EEA0(5, ratio));
    }
    lbl_1_bss_12FC[arg0].time++;
    if (lbl_1_bss_12FC[arg0].time > lbl_1_bss_12FC[arg0].frames) {
        lbl_1_bss_12FC[arg0].time = lbl_1_bss_12FC[arg0].frames;
        return 1;
    }
    return 0;
}

void fn_1_4FBC8(CARDWORK *arg0, s32 arg1)
{
    fn_1_4FBFC(arg0, arg1);
    fn_1_4FFEC();
}


char lbl_1_data_B98[16] = "itemhook_M_1";

u32 lbl_1_data_BA8[67] = {
    0x130000,
    0x130001,
    0x130002,
    0x130007,
    0x130009,
    0x13000A,
    0x13000B,
    0x13000C,
    0x13000D,
    0x13000E,
    0x13000F,
    0x130010,
    0x130011,
    0x130012,
    0x130013,
    0x130014,
    0x130015,
    0x130016,
    0x130017,
    0x130018,
    0x130019,
    0x13001A,
    0x13001B,
    0x13001C,
    0x13001D,
    0x13001E,
    0x13001F,
    0x130020,
    0x130021,
    0x130022,
    0x130023,
    0x130008,
    0x130003,
    0x130004,
    0x130005,
    0x130006,
    0x130024,
    0x130025,
    0x130026,
    0x130027,
    0x130028,
    0x130029,
    0x13002A,
    0x13002B,
    0x13002C,
    0x13002D,
    0x13002E,
    0x13002F,
    0x130030,
    0x130031,
    0x130032,
    0x130033,
    0x130034,
    0x130035,
    0x130036,
    0x130037,
    0x130038,
    0x130039,
    0x13003A,
    0x13003B,
    0x13003C,
    0x13003D,
    0x13003E,
    0x13003F,
    0x130040,
    0x130041,
    0x130042,
};


u32 lbl_1_data_CB4[27] = {
    0x20000,
    0x20001,
    0x20002,
    0x20003,
    0x20004,
    0x20005,
    0x20006,
    0x20007,
    0x20008,
    0x20009,
    0x2000A,
    0x2000B,
    0x2000C,
    0x2000D,
    0x2000E,
    0x2000F,
    0x20010,
    0x20011,
    0x20012,
    0x20013,
    0x20014,
    0x20015,
    0x20016,
    0x20017,
    0x20018,
    0x20019,
    0x2001A,
};

void fn_1_4FBFC(CARDWORK *arg0, s32 arg1)
{
    HuVec2f size;
    f32 y;
    s32 i;
    s32 j;
    u32 mesId;

    if (lbl_1_bss_12A8.unk40 == 0) {
        if (lbl_1_bss_12A8.winId != -1) {
            HuWinExKill(lbl_1_bss_12A8.winId);
        }
        if (lbl_1_bss_12A8.sprId != -1) {
            HuWinSprKill(lbl_1_bss_12A8.winId, lbl_1_bss_12A8.sprId);
            HuSprAnimKill(lbl_1_bss_12A8.anim);
        }
        for (i = 0; lbl_1_bss_12A8.insert[i] != -1; i++) {
            HuWinInsertMesSizeGet(lbl_1_bss_12A8.insert[i], i);
        }
        if (lbl_1_bss_12A8.unk30 == 0) {
            mesId = lbl_1_data_BA8[arg1 - 1];
        } else {
            mesId = arg1 + 0x13FFFF;
        }
        HuWinMesMaxSizeGet(1, &size, mesId);
        if (lbl_1_bss_12A8.unk2C != 0 || lbl_1_bss_12A8.unk30 != 0) {
            size.x = 448.0f;
            size.y = 94.0f;
        }
        y = 340.0f;
        if (lbl_1_bss_12A8.unk30 != 0 && lbl_1_bss_12A8.unk34 != 0) {
            y = 48.0f;
        }
        lbl_1_bss_12A8.winId = HuWinExCreateFrame(-10000.0f, y, size.x, size.y, -1, 1);
        if (lbl_1_bss_12A8.unk3C != -1) {
            lbl_1_bss_12A8.anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_bss_12A8.unk3C, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_12A8.sprId = HuWinAnimSet(lbl_1_bss_12A8.winId, lbl_1_bss_12A8.anim, 0, 48.0f, size.y * 0.5f);
        }
        if (lbl_1_bss_12A8.unk0 == 0) {
            HuWinExOpen(lbl_1_bss_12A8.winId);
        } else {
            HuWinDispOn(lbl_1_bss_12A8.winId);
        }
        HuWinMesPalSet(lbl_1_bss_12A8.winId, 7, 0, 0, 0);
        for (j = 0; lbl_1_bss_12A8.insert[j] != -1; j++) {
            HuWinInsertMesSet(lbl_1_bss_12A8.winId, lbl_1_bss_12A8.insert[j], j);
        }
        if (lbl_1_bss_12A8.unk38 != 0) {
            fn_1_500D0(arg0, lbl_1_bss_12A8.winId);
        }
        HuWinMesSpeedSet(lbl_1_bss_12A8.winId, lbl_1_bss_12A8.speed);
        HuWinMesSet(lbl_1_bss_12A8.winId, mesId);
    }
}

void fn_1_4FFEC(void)
{
    if (lbl_1_bss_12A8.unk40 == 0 && lbl_1_bss_12A8.winId != -1) {
        HuWinMesWait(lbl_1_bss_12A8.winId);
        if (lbl_1_bss_12A8.unk0 == 0) {
            HuWinExClose(lbl_1_bss_12A8.winId);
        }
        if (lbl_1_bss_12A8.sprId != -1) {
            HuWinSprKill(lbl_1_bss_12A8.winId, lbl_1_bss_12A8.sprId);
            HuSprAnimKill(lbl_1_bss_12A8.anim);
        }
        HuWinExKill(lbl_1_bss_12A8.winId);
        HuWinComKeyReset();
        fn_1_501B4(1);
    }
}

void fn_1_500D0(CARDWORK *arg0, s16 arg1)
{
    HUWIN *win = &winData[arg1];
    s16 i;

    win->padMask = 1 << GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].padNo;
    if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].type != 0) {
        for (i = 0; i < 10; i++) {
            HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, GWComKeyDelayGet());
        }
    }
}

void fn_1_501B4(s32 arg0)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_12A8.insert[i] = -1;
    }
    lbl_1_bss_12A8.winId = -1;
    lbl_1_bss_12A8.speed = 1;
    lbl_1_bss_12A8.unk2C = lbl_1_bss_12A8.unk28 = lbl_1_bss_12A8.unk0 = 0;
    lbl_1_bss_12A8.unk34 = 0;
    lbl_1_bss_12A8.unk3C = lbl_1_bss_12A8.sprId = -1;
    lbl_1_bss_12A8.anim = NULL;
    if (arg0 == 0) {
        lbl_1_bss_12A8.unk38 = lbl_1_bss_12A8.unk30 = 0;
        lbl_1_bss_12A8.unk50 = -1;
        lbl_1_bss_12A8.unk40 = 0;
        HuWinComKeyReset();
    }
}

// ORIGINAL BUG: no return (callers use the argument register as the result)
s32 fn_1_502DC(s32 arg0)
{
#ifdef TARGET_PC
    return arg0; /* empty body on the console: r3 still holds arg0 and the callers use it as the result */
#endif
}

void fn_1_502E0(s32 arg0)
{
    HuVec2f size;
    f32 x;
    f32 y;

    if (lbl_1_bss_12A8.unk40 == 0 && lbl_1_bss_12A8.unk50 == -1) {
        HuWinMesMaxSizeGet(1, &size, lbl_1_data_CB4[arg0 - 1]);
        x = -10000.0f;
        if (lbl_1_bss_12A8.unk2C == 0) {
            y = 432.0f - size.y;
        } else {
            y = 305.0f;
        }
        lbl_1_bss_12A8.unk50 = HuWinCreate(x, y, size.x, size.y, 0);
        HuWinBGTPLvlSet(lbl_1_bss_12A8.unk50, 0.0f);
        HuWinMesSpeedSet(lbl_1_bss_12A8.unk50, 0);
        HuWinMesSet(lbl_1_bss_12A8.unk50, lbl_1_data_CB4[arg0 - 1]);
    }
}

void fn_1_50460(void)
{
    if (lbl_1_bss_12A8.unk40 == 0 && lbl_1_bss_12A8.unk50 != -1) {
        HuWinKill(lbl_1_bss_12A8.unk50);
        lbl_1_bss_12A8.unk50 = -1;
    }
}

// TODO(shared header): game/thpmain.h declares HuTHPSprCreateVol(.., float volume), but the original passes an int in r6
#define HuTHPSprCreateVol HuTHPSprCreateVol_hdr
// TODO(shared header): game/hu3d.h declares Hu3DLLightColorSet with u8 colour args, the original passes plain ints (no clrlwi)
#define Hu3DLLightColorSet Hu3DLLightColorSet_hdr
#include "REL/storymodedll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/esprite.h"
#include "game/mgdata.h"
#include "game/thpmain.h"
#undef HuTHPSprCreateVol
#undef Hu3DLLightColorSet
extern void Hu3DLLightColorSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, s32 r, s32 g, s32 b, s32 a);
#ifdef TARGET_PC
/* kr_audit: the real signature has a float volume (f1); the original passes an int in r6 and f1 is left over */
extern HUSPRID HuTHPSprCreateVol(char *path, s16 loop, s16 prio, float volume);
#else
extern HUSPRID HuTHPSprCreateVol(char *path, s16 loop, s16 prio, s32 arg3);
#endif

#define _MATH_H
extern double sin(double);
extern double cos(double);
#define M_PI_D 3.141592653589793

typedef struct OpeningWinWork_s {
    s32 noClose; // 0x00: if nonzero, window is shown without open/close animation
    s16 speed; // 0x04: message speed
    s16 pad06;
    s32 insert[8]; // 0x08: insert message numbers (-1 terminated slots)
    s32 animNum; // 0x28: sprite anim data number or -1
    s32 winId; // 0x2C
    ANIMDATA *anim; // 0x30
    s16 sprId; // 0x34
    s32 unk38; // 0x38
} OPENINGWINWORK;

extern s16 fn_1_1280(); // original calls it without a prototype (arguments are promoted)
void fn_1_13E8(void);
s32 fn_1_2448(void);
static void fn_1_66C4(s32 arg0, s32 arg1);
static void fn_1_6924(Vec *arg0);
static void fn_1_69CC(s32 arg0);
static void fn_1_6AAC(void);
static void fn_1_6B38(void);
static void fn_1_6CBC(Vec *arg0);
static void fn_1_6D00(s32 arg0);
static void fn_1_6D90(void);
static void fn_1_6E0C(void);
static void fn_1_6F5C(Vec *arg0);
static void fn_1_6FF8(s32 arg0);
static void fn_1_7088(void);
static void fn_1_70F4(s32 arg0);
static void fn_1_7408(Vec *arg0);
static void fn_1_744C(s32 arg0);
static void fn_1_75E0(void);
static void fn_1_7660(void);
static void fn_1_7BE4(void);
static void fn_1_7DE0(Vec *arg0);
static void fn_1_7E24(s32 arg0);
static void fn_1_7F98(void);
static void fn_1_8018(void);
static s32 fn_1_8150(s32 arg0);
static s32 fn_1_8B34(void);
static s32 fn_1_914C(void);
static s32 fn_1_96CC(s32 arg0);
static void fn_1_98D0(s32 arg0);
static void fn_1_9C00(void);
static void fn_1_9CCC(s32 arg0);
static void fn_1_9D84(s32 arg0);
static s32 fn_1_9EE8(s32 arg0);
static void fn_1_A294(s32 arg0, s32 arg1);
static s32 *fn_1_A2B8(ANIMDATA *arg0, s16 arg1, s32 arg2);
static void fn_1_A4F4(s32 *arg0, Vec *arg1);
static void fn_1_A5D0(s32 *arg0);
static s32 *fn_1_A61C(ANIMDATA *arg0, s16 arg1, s16 arg2);
static void fn_1_A6F8(s32 *arg0, Vec *arg1);
static void fn_1_A764(s32 *arg0);

static HU3DPARMANPARAM lbl_1_data_38 = {
    30, 0, 50.0f, 10.0f, 180.0f, { 0.0f, -0.05f, 0.0f }, 20.0f, 0.8f, 10.0f, 1.0f, 2,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x40, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0x80, 0x80, 0 }, { 0xFF, 0x40, 0x20, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
static HU3DPARMANPARAM lbl_1_data_88 = {
    40, 0, 50.0f, 0.0f, 90.0f, { 0.0f, -0.05f, 0.0f }, 35.0f, 0.88f, 25.0f, 0.99f, 1,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0x80, 0x80, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
static HU3DPARMANPARAM lbl_1_data_D8 = {
    30, 0, 30.0f, 60.0f, 180.0f, { 0.0f, 0.0f, 0.0f }, 0.2f, 1.0f, 100.0f, 1.0f, 2,
    { { 0xFF, 0xFF, 0xFF, 0x20 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0x40, 0x20, 0x20, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
static HU3DPARMANPARAM lbl_1_data_128 = {
    50, 0, 2.0f, 30.0f, 180.0f, { 0.0f, -0.2f, 0.0f }, 1.0f, 0.8f, 30.0f, 0.95f, 3,
    { { 0x80, 0xC0, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x40, 0xFF }, { 0xFF, 0x60, 0x80, 0xFF }, { 0, 0, 0, 0 } },
    { { 0x80, 0xC0, 0xFF, 0 }, { 0xFF, 0x40, 0x20, 0 }, { 0x80, 0x10, 0x10, 0 }, { 0, 0, 0, 0 } },
};
static Vec lbl_1_data_178 = { 288.0f, 240.0f, 1500.0f };
static f32 lbl_1_data_184[10] = {
    0.0f, 0.0f, 46.87f, -10.54f, -10.89f, 46.87f, 53.7f, -30.43f, 21.96f, -24.16f,
};
static char lbl_1_data_1AC[] = "S3TC_mg_movie";
static char lbl_1_data_1BA[] = "itemhook_R";
static char lbl_1_data_1C5[] = "ske_head";
static char lbl_1_data_1CE[] = "root_motion";
static char lbl_1_data_1DA[] = "itemhook_M";
static char lbl_1_data_1E5[15] = "itemhook_head";
static u32 lbl_1_data_1F4[54] = {
    0xC0000, 0xC0003, 0xC0004, 0xC0005, 0xC0006, 0xC001D, 0xC001E, 0xC001F, 0xC0020,
    0xC0021, 0xC0022, 0xC0023, 0xC0025, 0xC0008, 0xC0009, 0xC000B, 0xC000C, 0xC000E,
    0xC000F, 0xC0010, 0xC0011, 0xC0012, 0xC0013, 0xC0014, 0xC0015, 0xC0016, 0xC0017,
    0xC0018, 0xC0019, 0xC001A, 0xC001B, 0xC001C, 0xC0002, 0xC0001, 0xC0007, 0xC000A,
    0xC000D, 0xC0024, 0xC0026, 0xC0027, 0xC0028, 0xC0029, 0xC002A, 0xC002B, 0xC002C,
    0xC002D, 0xC002E, 0xC002F, 0xC0030, 0xC0031, 0xC0032, 0xC0033, 0xC0034, 0xC0035,
};
static s32 lbl_1_data_2CC[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };

static s32 *lbl_1_bss_58[2];
static OPENINGWINWORK lbl_1_bss_60;
static f32 lbl_1_bss_9C[3];
static f32 lbl_1_bss_A8[4];
static s32 lbl_1_bss_B8;
static s16 lbl_1_bss_BC[2];
static s16 lbl_1_bss_C0[3];
static s16 lbl_1_bss_C6[5];
static s16 lbl_1_bss_D0[9];
static s16 lbl_1_bss_E2;
static s32 lbl_1_bss_E4;
static s32 lbl_1_bss_E8;
static f32 lbl_1_bss_EC;
static f32 lbl_1_bss_F0;
static s16 lbl_1_bss_F4[16];
static s16 lbl_1_bss_114;
static s32 lbl_1_bss_118;
static s16 lbl_1_bss_11C[2];
static s16 lbl_1_bss_120;
static s32 lbl_1_bss_124;
static s16 lbl_1_bss_128[3];
static s16 lbl_1_bss_12E;
static s32 lbl_1_bss_130;
static s32 lbl_1_bss_134;
static s16 lbl_1_bss_138[4];
static s16 lbl_1_bss_140;
static f32 lbl_1_bss_144[4];
static f32 lbl_1_bss_154[2];
static f32 lbl_1_bss_15C[4];
static s32 lbl_1_bss_16C;
static s32 lbl_1_bss_170;
static s32 lbl_1_bss_174;
static s32 lbl_1_bss_178;
static s32 lbl_1_bss_17C;
static s32 lbl_1_bss_180;
static s32 lbl_1_bss_184;
static s32 lbl_1_bss_188;
static Vec lbl_1_bss_18C[3];
static f32 lbl_1_bss_1B0[3];
static s32 lbl_1_bss_1BC[3];

static s32 *fn_1_A61C(ANIMDATA *arg0, s16 arg1, s16 arg2)
{
    s16 temp_r3;
    s32 *work;

    work = HuMemDirectMallocNum(HEAP_HEAP, 12, HU_MEMNUM_OVL);
    temp_r3 = Hu3DParManCreate(arg0, 100, &lbl_1_data_128);
    work[0] = temp_r3;
    Hu3DParManAttrSet(temp_r3, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(temp_r3), 1);
    Hu3DParManRotSet(temp_r3, 90.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(temp_r3), arg1);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(temp_r3), arg2);
    return work;
}

// NONMATCHING: register allocation differs (original spills more locals, ternary temps sit one register lower, struct copy of the up vector goes through r23)
void fn_1_13E8(void)
{
    Vec v;
    ANIMDATA *anim3;
    ANIMDATA *anim1;
    ANIMDATA *anim2;
    s32 mot;
    s32 storyNo;
    s32 var_r30;
    s32 var_r26;
    s16 mdl;

    storyNo = GwCommon.storyNo;
    HuWinInit(1);
    fn_1_9CCC(0);
    if (storyNo == -2) {
        var_r30 = 0;
    } else if (storyNo == -3) {
        var_r30 = 100;
    } else if (storyNo == 5) {
        var_r30 = 300;
        var_r26 = 0;
    } else if (storyNo < 6) {
        var_r30 = 200;
    } else if (GwPlayer->mgCoinBonus != 0) {
        var_r30 = 400;
    } else {
        var_r30 = 300;
        var_r26 = 1;
    }
    lbl_1_bss_188 = GwPlayerConf->charNo;
    switch (var_r30) {
        case 0:
            lbl_1_bss_184 = 1;
            lbl_1_bss_17C = 1;
            fn_1_70F4(8);
            v = lbl_1_data_178;
            v.x += 60.0f;
            v.y += 90.0f;
            fn_1_7408(&v);
            v = Hu3DData[lbl_1_bss_114].pos;
            lbl_1_bss_C0[0] = Hu3DLLightCreate(lbl_1_bss_114, v.x, v.y, v.z, 0.0f, 0.0f, -1.0f, 0, 0, 0);
            Hu3DLLightStaticSet(lbl_1_bss_114, lbl_1_bss_C0[0], 1);
            Hu3DLLightInfinitytSet(lbl_1_bss_114, lbl_1_bss_C0[0]);
            lbl_1_bss_E4 = 0;
            HuPrcChildCreate(fn_1_7660, 100, 0x2000, 0, HuPrcCurrentGet());
            fn_1_7BE4();
            Hu3DData[lbl_1_bss_E2].pos.x = Hu3DData[lbl_1_bss_114].pos.x - 128.72514f;
            Hu3DData[lbl_1_bss_E2].pos.y = Hu3DData[lbl_1_bss_114].pos.y - 1.991341f;
            Hu3DData[lbl_1_bss_E2].pos.z = 142.54988f + Hu3DData[lbl_1_bss_114].pos.z;
            v = Hu3DData[lbl_1_bss_E2].pos;
            lbl_1_bss_C0[1] = Hu3DLLightCreate(lbl_1_bss_E2, v.x, v.y, v.z, 0.0f, 0.0f, -1.0f, 0, 0, 0);
            Hu3DLLightStaticSet(lbl_1_bss_E2, lbl_1_bss_C0[1], 1);
            Hu3DLLightInfinitytSet(lbl_1_bss_E2, lbl_1_bss_C0[1]);
            HuPrcChildCreate(fn_1_8018, 100, 0x2000, 0, HuPrcCurrentGet());
            lbl_1_bss_18C[0] = Hu3DData[lbl_1_bss_114].pos;
            lbl_1_bss_18C[0].y += 170.0f;
            lbl_1_bss_18C[1] = lbl_1_bss_18C[0];
            lbl_1_bss_18C[0].z += 480.0f;
            {
                // NONMATCHING: the original copies this Vec through a pointer temp (addi r23); same value either way
                Vec up = { 0.0f, 1.0f, 0.0f };
                lbl_1_bss_18C[2] = up;
            }
            Hu3DCameraPosSetV(2, &lbl_1_bss_18C[0], &lbl_1_bss_18C[2], &lbl_1_bss_18C[1]);
            Hu3DGLightColorSet(lbl_1_bss_40[0], 0, 0, 0, 255);
            Hu3DGLightColorSet(lbl_1_bss_40[1], 0, 0, 0, 255);
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xC10061, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(mdl, 0x40000001);
            Hu3DModelCameraSet(mdl, 2);
            Hu3DModelLayerSet(mdl, 7);
            v = Hu3DData[lbl_1_bss_E2].pos;
            v.x = 0.0f;
            v.y -= 10.0f;
            Hu3DModelPosSetV(mdl, &v);
            lbl_1_bss_C = 28;
            break;
        case 100:
            lbl_1_bss_184 = 101;
            fn_1_66C4(lbl_1_bss_188, 1);
            v = lbl_1_data_178;
            v.x += 120.0f;
            fn_1_6924(&v);
            fn_1_6B38();
            v = lbl_1_data_178;
            v.x -= 120.0f;
            fn_1_6CBC(&v);
            fn_1_6E0C();
            v = lbl_1_data_178;
            v.x += 420.0f;
            fn_1_6F5C(&v);
            lbl_1_bss_C = 29;
            break;
        case 200:
            if (GWPlayerCoinGet(0) > 0) {
                if (storyNo < 4) {
                    lbl_1_bss_184 = GwCommon.storyBoardNo[storyNo - 1] == 0 ? 0xCC
                        : GwCommon.storyBoardNo[storyNo - 1] == 1 ? 0xCD
                        : GwCommon.storyBoardNo[storyNo - 1] == 2 ? 0xCE
                        : GwCommon.storyBoardNo[storyNo - 1] == 3 ? 0xCF
                        : GwCommon.storyBoardNo[storyNo - 1] == 4 ? 0xD0
                        : 0xD1;
                } else {
                    lbl_1_bss_184 = 0xD4;
                }
                lbl_1_bss_17C = 1;
                fn_1_66C4(lbl_1_bss_188, 1);
            } else {
                lbl_1_bss_184 = 0xC9;
                fn_1_66C4(lbl_1_bss_188, 3);
            }
            v = lbl_1_data_178;
            v.x += 120.0f;
            fn_1_6924(&v);
            fn_1_6B38();
            v = lbl_1_data_178;
            v.x -= 120.0f;
            fn_1_6CBC(&v);
            fn_1_6E0C();
            v = lbl_1_data_178;
            v.x += 420.0f;
            fn_1_6F5C(&v);
            lbl_1_bss_C = 29;
            break;
        case 300:
            lbl_1_bss_184 = var_r26 == 0 ? 0x12D : 0x131;
            mot = var_r26 == 0 ? 1 : 3;
            fn_1_66C4(lbl_1_bss_188, mot);
            v = lbl_1_data_178;
            v.x += 120.0f;
            fn_1_6924(&v);
            fn_1_70F4(1);
            v = lbl_1_data_178;
            v.x -= 140.0f;
            fn_1_7408(&v);
            HuPrcChildCreate(fn_1_7660, 100, 0x2000, 0, HuPrcCurrentGet());
            anim3 = HuSprAnimRead(HuDataReadNumHeapShortForce(mgDataTbl[61].instPic[0], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DAnimCreate(anim3, lbl_1_bss_3C, lbl_1_data_1AC);
#ifdef TARGET_PC
            HuTHPSprCreateVol(mgDataTbl[61].movie[0], 1, 100, 110.0f); /* kr_audit: default volume of HuTHPSprCreate */
#else
            HuTHPSprCreateVol(mgDataTbl[61].movie[0], 1, 100, 0);
#endif
            Hu3DModelMatHookSet(lbl_1_bss_3C, HuTHPMatHook);
            lbl_1_bss_C = 30;
            break;
        case 400:
            lbl_1_bss_184 = 0x191;
            fn_1_66C4(lbl_1_bss_188, 1);
            v = lbl_1_data_178;
            v.x += 120.0f;
            fn_1_6924(&v);
            fn_1_70F4(1);
            v = lbl_1_data_178;
            v.x -= 140.0f;
            fn_1_7408(&v);
            HuPrcChildCreate(fn_1_7660, 100, 0x2000, 0, HuPrcCurrentGet());
            fn_1_6B38();
            v = lbl_1_data_178;
            v.x -= 420.0f;
            fn_1_6CBC(&v);
            fn_1_6E0C();
            v = lbl_1_data_178;
            v.x += 420.0f;
            fn_1_6F5C(&v);
            fn_1_6FF8(2);
            lbl_1_bss_C = 31;
            break;
    }
    lbl_1_bss_1BC[0] = lbl_1_bss_1BC[1] = lbl_1_bss_1BC[2] = 0;
    lbl_1_bss_1B0[0] = lbl_1_bss_1B0[1] = lbl_1_bss_1B0[2] = 0.0f;
    lbl_1_bss_178 = 0;
    lbl_1_bss_154[0] = lbl_1_bss_154[1] = 0.0f;
    lbl_1_bss_174 = 0;
    if (GwCommon.storyNo == -2) {
        lbl_1_bss_C6[0] = espEntry(0xC1005E, 0, 0);
        lbl_1_bss_C6[1] = espEntry(0xC1005F, 0, 0);
        lbl_1_bss_C6[2] = espEntry(0xC1005F, 0, 0);
        lbl_1_bss_C6[3] = espEntry(0xC10060, 0, 0);
        lbl_1_bss_C6[4] = espEntry(0xC10060, 0, 0);
        espScaleSet(lbl_1_bss_C6[0], 0.0f, 0.0f);
        espScaleSet(lbl_1_bss_C6[1], 0.0f, 0.0f);
        espScaleSet(lbl_1_bss_C6[2], 0.0f, 0.0f);
        espScaleSet(lbl_1_bss_C6[3], 0.0f, 0.0f);
        espScaleSet(lbl_1_bss_C6[4], 0.0f, 0.0f);
    }
    if (GwCommon.storyNo != -2) {
        anim1 = HuSprAnimRead(HuDataReadNum(0xC1006C, HU_MEMNUM_OVL));
        lbl_1_bss_58[0] = fn_1_A61C(anim1, 4, 2);
        anim2 = HuSprAnimRead(HuDataReadNum(0xC1006C, HU_MEMNUM_OVL));
        lbl_1_bss_58[1] = fn_1_A61C(anim2, 4, 2);
    }
}

// NONMATCHING: logic follows the original, but register/scratch allocation is off by two saved registers (r28/r29 unused as variables in the original), so most instructions differ in register numbers only
s32 fn_1_2448(void)
{
    Vec pos2d;
    Vec vecA;
    Vec vecB;
    s32 var_r30;
    s32 storyNo;
    HSFOBJECT *obj;
    HSFOBJECT *obj2;

    var_r30 = 0;
    storyNo = GwCommon.storyNo;
    switch (lbl_1_bss_184) {
        case 1:
            if (lbl_1_bss_17C == 1) {
                if (lbl_1_bss_1BC[0] == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x2C9), 0x38);
                }
                if (++lbl_1_bss_1BC[0] > 30) {
                    f32 var_f31 = 180.0f;
                    vecA = lbl_1_bss_18C[0];
                    vecB = lbl_1_bss_18C[1];
                    vecA.x -= lbl_1_bss_18C[0].x * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    vecA.y -= lbl_1_bss_18C[0].y * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    vecA.z += (1550.0f - lbl_1_bss_18C[0].z) * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    vecB.x -= lbl_1_bss_18C[1].x * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    vecB.y -= lbl_1_bss_18C[1].y * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    Hu3DCameraPosSetV(2, &vecA, &lbl_1_bss_18C[2], &vecB);
                    lbl_1_bss_1B0[0] += 90.0f / var_f31;
                    if (lbl_1_bss_1B0[0] >= 90.0f) {
                        lbl_1_bss_17C = 2;
                        lbl_1_bss_1BC[0] = 0;
                        lbl_1_bss_9C[0] = 0.0f;
                        lbl_1_bss_9C[1] = 0.0f;
                        lbl_1_bss_9C[2] = 0.0f;
                        Hu3DModelAttrReset(lbl_1_bss_BC[0], 0x40000002);
                        Hu3DModelAttrReset(lbl_1_bss_BC[1], 0x40000002);
                    }
                }
            } else if (lbl_1_bss_17C == 2) {
                lbl_1_bss_9C[1] += 9.0f;
                lbl_1_bss_9C[2] += 12.0f;
                Hu3DLLightColorSet(lbl_1_bss_114, lbl_1_bss_C0[0], (s32)lbl_1_bss_9C[0], (s32)lbl_1_bss_9C[1], (s32)lbl_1_bss_9C[2], 255);
                Hu3DLLightColorSet(lbl_1_bss_E2, lbl_1_bss_C0[1], (s32)lbl_1_bss_9C[0], (s32)lbl_1_bss_9C[1], (s32)lbl_1_bss_9C[2], 255);
                if (++lbl_1_bss_1BC[0] == 20) {
                    lbl_1_bss_17C = 0;
                }
            } else {
                HuAudFXPanning(HuAudFXPlay(0x2C9), 0x38);
                fn_1_744C(9);
                fn_1_9D84(0x29);
                lbl_1_bss_1BC[0] = lbl_1_bss_E8 == 8 ? 10 : 0;
                lbl_1_bss_184 = 2;
            }
            break;
        case 2:
            if (++lbl_1_bss_1BC[0] == 20) {
                fn_1_744C(10);
                fn_1_9D84(0x2A);
                fn_1_744C(8);
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 3;
            }
            break;
        case 3:
            if (++lbl_1_bss_1BC[0] == 10) {
                fn_1_7E24(2);
                fn_1_9D84(0x2B);
                fn_1_7E24(1);
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 4;
            }
            break;
        case 4:
            if (++lbl_1_bss_1BC[0] == 10) {
                fn_1_744C(10);
                fn_1_9D84(0x2C);
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 5;
            }
            break;
        case 5:
            if (++lbl_1_bss_1BC[0] == 10) {
                HuAudFXPanning(HuAudFXPlay(0x2CB), 0x38);
                fn_1_744C(13);
                fn_1_9D84(0x2D);
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 6;
            }
            break;
        case 6:
            if (++lbl_1_bss_1BC[0] == 15) {
                fn_1_7E24(5);
                fn_1_9D84(0x2E);
                fn_1_7E24(4);
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 7;
            }
            break;
        case 7:
            if (++lbl_1_bss_1BC[0] == 10) {
                fn_1_744C(15);
                fn_1_9D84(0x2F);
                fn_1_744C(14);
                lbl_1_bss_184 = 8;
            }
            break;
        case 8:
            HuAudFXPanning(HuAudFXPlay(0x237), 0x38);
            fn_1_7E24(6);
            fn_1_9D84(0x30);
            fn_1_7E24(4);
            lbl_1_bss_1BC[0] = 0;
            lbl_1_bss_184 = 9;
            break;
        case 9:
            if (++lbl_1_bss_1BC[0] == 10) {
                fn_1_744C(11);
                fn_1_9D84(0x31);
                fn_1_744C(12);
                fn_1_7E24(8);
                lbl_1_bss_17C = 1;
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 11;
            }
            break;
        case 10:
            if (++lbl_1_bss_1BC[0] == 60) {
                HuAudFXPanning(HuAudFXPlay(0x59C), 0x38);
                fn_1_7E24(9);
                fn_1_9D84(0x32);
                fn_1_7E24(8);
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_184 = 11;
            }
            break;
        case 11:
            if (lbl_1_bss_17C == 1) {
                if (++lbl_1_bss_1BC[0] == 15) {
                    espDrawNoSet(lbl_1_bss_C6[0], 0);
                    espPriSet(lbl_1_bss_C6[0], 0x5DC);
                    espDrawNoSet(lbl_1_bss_C6[1], 0);
                    espPriSet(lbl_1_bss_C6[1], 0x5DC);
                    espDrawNoSet(lbl_1_bss_C6[2], 0);
                    espPriSet(lbl_1_bss_C6[2], 0x5DC);
                    espDrawNoSet(lbl_1_bss_C6[3], 0);
                    espPriSet(lbl_1_bss_C6[3], 0x5DC);
                    espDrawNoSet(lbl_1_bss_C6[4], 0);
                    espPriSet(lbl_1_bss_C6[4], 0x5DC);
                    espScaleSet(lbl_1_bss_C6[0], 4.0f, 4.0f);
                    espScaleSet(lbl_1_bss_C6[1], 1.0f, 4.0f);
                    espScaleSet(lbl_1_bss_C6[2], 1.0f, 4.0f);
                    espScaleSet(lbl_1_bss_C6[3], 4.0f, 1.0f);
                    espScaleSet(lbl_1_bss_C6[4], 4.0f, 1.0f);
                    Hu3DModelObjPosGet(lbl_1_bss_114, lbl_1_data_1BA, &lbl_1_bss_18C[0]);
                    lbl_1_bss_18C[0].x += 5.0f;
                    lbl_1_bss_18C[0].y -= 25.0f;
                    Hu3D3Dto2D(&lbl_1_bss_18C[0], 2, &pos2d);
                    lbl_1_bss_A8[0] = pos2d.x - 384.0f - 127.0f;
                    lbl_1_bss_A8[1] = 127.0f + (384.0f + pos2d.x);
                    lbl_1_bss_A8[2] = pos2d.y - 384.0f - 127.0f;
                    lbl_1_bss_A8[3] = 127.0f + (384.0f + pos2d.y);
                    espPosSet(lbl_1_bss_C6[0], pos2d.x, pos2d.y);
                    espPosSet(lbl_1_bss_C6[1], lbl_1_bss_A8[0], pos2d.y);
                    espPosSet(lbl_1_bss_C6[2], lbl_1_bss_A8[1], pos2d.y);
                    espPosSet(lbl_1_bss_C6[3], pos2d.x, lbl_1_bss_A8[2]);
                    espPosSet(lbl_1_bss_C6[4], pos2d.x, lbl_1_bss_A8[3]);
                    lbl_1_bss_17C++;
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_1B0[0] = 4.0f;
                }
            } else if (lbl_1_bss_17C == 2) {
                lbl_1_bss_1B0[0] -= 0.05f;
                if (lbl_1_bss_1B0[0] < 1.0f) {
                    lbl_1_bss_1B0[0] = 1.0f;
                }
                lbl_1_bss_1B0[1] = 1024.0f - 256.0f * lbl_1_bss_1B0[0];
                espScaleSet(lbl_1_bss_C6[0], lbl_1_bss_1B0[0], lbl_1_bss_1B0[0]);
                espScaleSet(lbl_1_bss_C6[1], lbl_1_bss_1B0[1], 4.0f);
                espScaleSet(lbl_1_bss_C6[2], lbl_1_bss_1B0[1], 4.0f);
                espScaleSet(lbl_1_bss_C6[3], 4.0f, lbl_1_bss_1B0[1]);
                espScaleSet(lbl_1_bss_C6[4], 4.0f, lbl_1_bss_1B0[1]);
                Hu3D3Dto2D(&lbl_1_bss_18C[0], 2, &pos2d);
                espPosSet(lbl_1_bss_C6[1], lbl_1_bss_A8[0] - lbl_1_bss_1B0[1] / 2.0f, pos2d.y);
                espPosSet(lbl_1_bss_C6[2], lbl_1_bss_A8[1] - lbl_1_bss_1B0[1] / 2.0f, pos2d.y);
                espPosSet(lbl_1_bss_C6[3], pos2d.x, lbl_1_bss_A8[2] - lbl_1_bss_1B0[1] / 2.0f);
                espPosSet(lbl_1_bss_C6[4], pos2d.x, lbl_1_bss_A8[3] - lbl_1_bss_1B0[1] / 2.0f);
                if (lbl_1_bss_1B0[0] == 1.0f) {
                    lbl_1_bss_17C++;
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_184 = 10;
                }
            } else if (lbl_1_bss_17C == 3) {
                if (++lbl_1_bss_1BC[0] == 15) {
                    HuAudSStreamFadeOut(lbl_1_bss_10, 500);
                    lbl_1_bss_17C++;
                }
            } else if (lbl_1_bss_17C == 4) {
                lbl_1_bss_1B0[0] -= 0.08f;
                if (lbl_1_bss_1B0[0] < 0.0f) {
                    lbl_1_bss_1B0[0] = 0.0f;
                }
                lbl_1_bss_1B0[1] = 1024.0f - 256.0f * lbl_1_bss_1B0[0];
                espScaleSet(lbl_1_bss_C6[0], lbl_1_bss_1B0[0], lbl_1_bss_1B0[0]);
                espScaleSet(lbl_1_bss_C6[1], lbl_1_bss_1B0[1], 4.0f);
                espScaleSet(lbl_1_bss_C6[2], lbl_1_bss_1B0[1], 4.0f);
                espScaleSet(lbl_1_bss_C6[3], 4.0f, lbl_1_bss_1B0[1]);
                espScaleSet(lbl_1_bss_C6[4], 4.0f, lbl_1_bss_1B0[1]);
                Hu3D3Dto2D(&lbl_1_bss_18C[0], 2, &pos2d);
                espPosSet(lbl_1_bss_C6[1], lbl_1_bss_A8[0] - lbl_1_bss_1B0[1] / 2.0f, pos2d.y);
                espPosSet(lbl_1_bss_C6[2], lbl_1_bss_A8[1] - lbl_1_bss_1B0[1] / 2.0f, pos2d.y);
                espPosSet(lbl_1_bss_C6[3], pos2d.x, lbl_1_bss_A8[2] - lbl_1_bss_1B0[1] / 2.0f);
                espPosSet(lbl_1_bss_C6[4], pos2d.x, lbl_1_bss_A8[3] - lbl_1_bss_1B0[1] / 2.0f);
                if (lbl_1_bss_1B0[0] == 0.0f) {
                    lbl_1_bss_17C = 0;
                }
            } else if (HuAudSStreamStatGet(lbl_1_bss_10) == 0) {
                var_r30 = -1;
                lbl_1_bss_184 = 1000;
            }
            break;
        case 0x65:
            if (++lbl_1_bss_1BC[0] > 120) {
                HuAudFXPanning(HuAudFXPlay(0x2F3), 0x38);
                fn_1_6D00(2);
                fn_1_9D84(0);
                lbl_1_bss_17C = 1;
                lbl_1_bss_184 = 0x66;
            }
            break;
        case 0x66:
            if (lbl_1_bss_17C == 1) {
                if (fn_1_9EE8(0x21) != 0) {
                    lbl_1_bss_180 = lbl_1_bss_184;
                    lbl_1_bss_184 = 500;
                } else {
                    lbl_1_bss_17C = 0;
                }
            } else if (fn_1_96CC(0) != 0) {
                lbl_1_bss_17C = 1;
                fn_1_6D00(1);
                lbl_1_bss_184 = 0x67;
            }
            break;
        case 0x67:
            if (lbl_1_bss_17C != 0) {
                Hu3DModelAttrReset(lbl_1_bss_3C, 1);
                lbl_1_bss_1B0[0] += 0.025f;
                if (lbl_1_bss_1B0[0] > 1.0f) {
                    lbl_1_bss_1B0[0] = 1.0f;
                }
                Hu3DModelScaleSet(lbl_1_bss_3C, lbl_1_bss_1B0[0], lbl_1_bss_1B0[0], lbl_1_bss_1B0[0]);
                if (lbl_1_bss_1B0[0] == 1.0f) {
                    fn_1_6D00(2);
                    lbl_1_bss_17C = 0;
                }
            } else {
                fn_1_A294(lbl_1_bss_188, 0);
                fn_1_9D84(1);
                fn_1_6D00(1);
                lbl_1_bss_184 = 0x68;
            }
            break;
        case 0x68:
            if (fn_1_8150(0) != 0) {
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_1B0[0] = 0.0f;
                lbl_1_bss_1B0[1] = 150.0f;
                lbl_1_bss_17C = 1;
                lbl_1_bss_184 = 0x69;
            }
            break;
        case 0x69:
            if (++lbl_1_bss_1BC[0] > 60) {
                if (lbl_1_bss_17C != 0) {
                    lbl_1_bss_1B0[0] += 1.0f;
                    if (lbl_1_bss_1B0[0] > 90.0f) {
                        lbl_1_bss_1B0[0] = 90.0f;
                    }
                    pos2d = lbl_1_data_178;
                    pos2d.x += 420.0f;
                    pos2d.x -= 300.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    pos2d.y -= lbl_1_bss_1B0[1];
                    if (pos2d.x <= 616.0f) {
                        lbl_1_bss_1B0[1] -= lbl_1_bss_1B0[1] / 9.0f;
                        if (pos2d.y > lbl_1_data_178.y) {
                            pos2d.y = lbl_1_data_178.y;
                        }
                    }
                    fn_1_6F5C(&pos2d);
                    if (lbl_1_bss_1B0[0] == 90.0f) {
                        lbl_1_bss_17C = 0;
                    }
                } else {
                    HuAudFXPanning(HuAudFXPlay(0x1D0), 0x38);
                    fn_1_A294(lbl_1_bss_188, 0);
                    fn_1_9D84(2);
                    fn_1_6D00(2);
                    lbl_1_bss_184 = 0x6A;
                }
            }
            break;
        case 0x6A:
            fn_1_9D84(3);
            fn_1_6D00(1);
            lbl_1_bss_17C = 1;
            lbl_1_bss_184 = 0x6B;
            break;
        case 0x6B:
            if (lbl_1_bss_17C == 1) {
                if (fn_1_96CC(1) != 0) {
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_17C = 2;
                }
            } else if (lbl_1_bss_17C == 2) {
                if (++lbl_1_bss_1BC[0] > 30 && fn_1_8150(1) != 0) {
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_17C = 0;
                }
            } else {
                if (++lbl_1_bss_1BC[0] > 60) {
                    var_r30 = 1;
                    lbl_1_bss_184 = 1000;
                }
            }
            break;
        case 0xC9:
            if (++lbl_1_bss_1BC[0] > 60) {
                HuAudFXPanning(HuAudFXPlay(0x2F3), 0x38);
                lbl_1_bss_17C = 1;
                fn_1_6D00(2);
                fn_1_A294(lbl_1_bss_188, 0);
                fn_1_9D84(4);
                lbl_1_bss_184 = storyNo < 4 ? 0xCA : 0xCB;
            }
            break;
        case 0xCA:
            if (lbl_1_bss_17C == 1) {
                if (fn_1_9EE8(0x22) != 0) {
                    lbl_1_bss_180 = lbl_1_bss_184;
                    lbl_1_bss_184 = 500;
                } else {
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_17C = 2;
                    fn_1_69CC(1);
                }
            } else if (lbl_1_bss_17C == 2) {
                if (++lbl_1_bss_1BC[0] > 30) {
                    lbl_1_bss_17C = 0;
                }
            } else if (fn_1_96CC(0) != 0) {
                lbl_1_bss_17C = 1;
                fn_1_6D00(1);
                lbl_1_bss_184 = 0x67;
            }
            break;
        case 0xCB:
            if (lbl_1_bss_17C == 1) {
                if (fn_1_9EE8(0x26) != 0) {
                    lbl_1_bss_180 = lbl_1_bss_184;
                    lbl_1_bss_184 = 500;
                } else {
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_17C = 2;
                    fn_1_69CC(1);
                }
            } else if (lbl_1_bss_17C == 2) {
                if (++lbl_1_bss_1BC[0] > 30) {
                    lbl_1_bss_17C = 0;
                }
            } else if (fn_1_96CC(0) != 0) {
                lbl_1_bss_17C = 1;
                fn_1_6D00(1);
                lbl_1_bss_184 = 0x67;
            }
            break;
        case 0xCC:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(5);
            lbl_1_bss_184 = storyNo < 4 ? 0xD2 : 0xD4;
            break;
        case 0xCD:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(6);
            lbl_1_bss_184 = storyNo < 4 ? 0xD2 : 0xD4;
            break;
        case 0xCE:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(7);
            lbl_1_bss_184 = storyNo < 4 ? 0xD2 : 0xD4;
            break;
        case 0xCF:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(8);
            lbl_1_bss_184 = storyNo < 4 ? 0xD2 : 0xD4;
            break;
        case 0xD0:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(9);
            lbl_1_bss_184 = storyNo < 4 ? 0xD2 : 0xD4;
            break;
        case 0xD1:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(10);
            lbl_1_bss_184 = storyNo < 4 ? 0xD2 : 0xD4;
            break;
        case 0xD2:
            fn_1_9D84(11);
            lbl_1_bss_17C = 1;
            lbl_1_bss_184 = 0xD3;
            break;
        case 0xD3:
            if (lbl_1_bss_17C == 1) {
                if (fn_1_9EE8(0x25) != 0) {
                    lbl_1_bss_180 = lbl_1_bss_184;
                    lbl_1_bss_184 = 500;
                } else {
                    lbl_1_bss_17C = 0;
                }
            } else if (fn_1_96CC(0) != 0) {
                lbl_1_bss_17C = 1;
                fn_1_69CC(1);
                fn_1_6D00(1);
                lbl_1_bss_184 = 0x67;
            }
            break;
        case 0xD4:
            HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(12);
            lbl_1_bss_17C = 1;
            lbl_1_bss_184 = 0xD5;
            break;
        case 0xD5:
            if (lbl_1_bss_17C == 1) {
                if (fn_1_9EE8(0x26) != 0) {
                    lbl_1_bss_180 = lbl_1_bss_184;
                    lbl_1_bss_184 = 500;
                } else {
                    lbl_1_bss_17C = 0;
                }
            } else if (fn_1_96CC(0) != 0) {
                lbl_1_bss_17C = 1;
                fn_1_69CC(1);
                fn_1_6D00(1);
                lbl_1_bss_184 = 0x67;
            }
            break;
        case 0x12D:
            if (++lbl_1_bss_1BC[0] > 60) {
                HuAudFXPanning(HuAudFXPlay(0x2C9), 0x38);
                fn_1_744C(7);
                fn_1_A294(lbl_1_bss_188, 0);
                fn_1_9D84(13);
                fn_1_744C(6);
                lbl_1_bss_184 = 0x12E;
            }
            break;
        case 0x12E:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                fn_1_9D84(14);
                lbl_1_bss_17C = 1;
                fn_1_744C(1);
                lbl_1_bss_184 = 0x12F;
            }
            break;
        case 0x12F:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                if (lbl_1_bss_17C == 1) {
                    if (fn_1_9EE8(0x23) != 0) {
                        lbl_1_bss_180 = lbl_1_bss_184;
                        lbl_1_bss_184 = 500;
                    } else {
                        lbl_1_bss_17C = 0;
                    }
                } else if (fn_1_96CC(0) != 0) {
                    lbl_1_bss_17C = 0;
                    fn_1_744C(6);
                    lbl_1_bss_184 = 0x130;
                }
            }
            break;
        case 0x130:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1 && lbl_1_bss_17C == 0) {
                HuAudFXPanning(HuAudFXPlay(0x2CB), 0x38);
                fn_1_A294(lbl_1_bss_188, 0);
                fn_1_9D84(15);
                lbl_1_bss_17C = 1;
            }
            break;
        case 0x131:
            if (++lbl_1_bss_1BC[0] > 60) {
                HuAudFXPanning(HuAudFXPlay(0x2C9), 0x38);
                fn_1_744C(7);
                fn_1_A294(lbl_1_bss_188, 0);
                fn_1_9D84(16);
                lbl_1_bss_17C = 1;
                fn_1_744C(1);
                lbl_1_bss_184 = 0x132;
            }
            break;
        case 0x132:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                if (lbl_1_bss_17C == 1) {
                    if (fn_1_9EE8(0x24) != 0) {
                        lbl_1_bss_180 = lbl_1_bss_184;
                        lbl_1_bss_184 = 500;
                    } else {
                        lbl_1_bss_1BC[0] = 0;
                        lbl_1_bss_17C = 2;
                        fn_1_69CC(1);
                    }
                } else if (lbl_1_bss_17C == 2) {
                    if (++lbl_1_bss_1BC[0] > 30) {
                        lbl_1_bss_17C = 0;
                    }
                } else if (fn_1_96CC(0) != 0) {
                    lbl_1_bss_17C = 0;
                    fn_1_744C(6);
                    lbl_1_bss_184 = 0x130;
                }
            }
            break;
        case 0x133:
            if (lbl_1_bss_17C == 1 && fn_1_8B34() != 0) {
                lbl_1_bss_17C = 0;
            }
            if (++lbl_1_bss_1BC[0] > 30 && fn_1_8150(0) != 0) {
                var_r30 = 1;
                lbl_1_bss_184 = 1000;
            }
            break;
        case 0x191:
            HuAudFXPanning(HuAudFXPlay(0x2CA), 0x38);
            fn_1_744C(3);
            fn_1_9D84(17);
            fn_1_744C(1);
            lbl_1_bss_184 = 0x192;
            break;
        case 0x192:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                fn_1_9D84(18);
                lbl_1_bss_17C = 1;
                lbl_1_bss_184 = 0x193;
            }
            break;
        case 0x193:
            if (lbl_1_bss_17C == 1) {
                if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                    fn_1_744C(4);
                    fn_1_9D84(19);
                    fn_1_744C(1);
                    lbl_1_bss_17C = 0;
                }
            } else if (fn_1_96CC(0) != 0) {
                lbl_1_bss_14[0] = 0;
                lbl_1_bss_184 = 0x194;
                fn_1_744C(6);
            }
            break;
        case 0x194:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                fn_1_9D84(20);
                lbl_1_bss_14[0] = 0;
                lbl_1_bss_184 = 0x195;
            }
            break;
        case 0x195:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                HuAudFXPanning(HuAudFXPlay(0x2CB), 0x38);
                fn_1_744C(4);
                fn_1_9D84(21);
                fn_1_744C(1);
                lbl_1_bss_184 = 0x196;
            }
            break;
        case 0x196:
            if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                HuAudFXPanning(HuAudFXPlay(0x2C9), 0x38);
                fn_1_744C(7);
                fn_1_9D84(22);
                fn_1_744C(1);
                lbl_1_bss_17C = 0;
                lbl_1_bss_184 = 0x197;
            }
            break;
        case 0x197:
            if (lbl_1_bss_17C == 0) {
                if (Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
                    fn_1_744C(6);
                    fn_1_A294(lbl_1_bss_188, 0);
                    fn_1_9D84(23);
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_17C = 1;
                    fn_1_744C(1);
                }
            } else {
                if (++lbl_1_bss_1BC[0] > 15) {
                    obj = Hu3DModelObjPtrGet(lbl_1_bss_140, lbl_1_data_1C5);
                    lbl_1_bss_EC = obj->mesh.curr.rot.z;
                    lbl_1_bss_1B0[1] = lbl_1_bss_EC;
                    if (lbl_1_bss_134 == 2 || lbl_1_bss_134 == 5) {
                        obj = Hu3DModelObjPtrGet(lbl_1_bss_140, lbl_1_data_1CE);
                        lbl_1_bss_F0 = obj->mesh.curr.rot.x;
                        lbl_1_bss_1B0[2] = lbl_1_bss_F0;
                    }
                    lbl_1_bss_1B0[0] = 0.0f;
                    lbl_1_bss_184 = 0x198;
                }
            }
            break;
        case 0x198:
            if (fn_1_914C() != 0) {
                lbl_1_bss_1BC[0] = 0;
                lbl_1_bss_17C = 1;
                lbl_1_bss_184 = 0x199;
            }
            if (lbl_1_bss_E8 == 5) {
                if (lbl_1_bss_134 == 2 || lbl_1_bss_134 == 5) {
                    lbl_1_bss_1B0[1] -= 0.03846154f;
                    Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                    lbl_1_bss_1B0[2] -= 0.07692308f;
                    Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1CE, 0x80, lbl_1_bss_1B0[2]);
                } else {
                    lbl_1_bss_1B0[1] -= 0.115384616f;
                    Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                }
            } else {
                lbl_1_bss_1B0[0] += 0.7f;
                Hu3DModelRotSet(lbl_1_bss_140, 0.0f, -60.0f - lbl_1_bss_1B0[0], 0.0f);
            }
            break;
        case 0x199:
            if (lbl_1_bss_17C == 1) {
                if (++lbl_1_bss_1BC[0] > 65) {
                    lbl_1_bss_1B0[0] += 0.6923077f;
                    if (lbl_1_bss_1B0[0] > 90.0f) {
                        lbl_1_bss_1B0[0] = 90.0f;
                    }
                    pos2d = lbl_1_data_178;
                    pos2d.x -= 420.0f;
                    pos2d.x += 300.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                    pos2d.y += lbl_1_bss_1B0[1];
                    if (pos2d.x >= -40.0f) {
                        lbl_1_bss_1B0[1] -= lbl_1_bss_1B0[1] / 20.0f;
                        if (pos2d.y < lbl_1_data_178.y) {
                            pos2d.y = lbl_1_data_178.y;
                        }
                    }
                    fn_1_6CBC(&pos2d);
                    if (lbl_1_bss_1B0[0] == 90.0f) {
                        lbl_1_bss_1B0[0] = 0.0f;
                        lbl_1_bss_1B0[1] = 200.0f;
                        lbl_1_bss_17C = 2;
                    }
                } else {
                    lbl_1_bss_1B0[0] -= 0.8f;
                    if (lbl_1_bss_1B0[0] < 0.0f) {
                        lbl_1_bss_1B0[0] = 0.0f;
                    }
                    Hu3DModelRotSet(lbl_1_bss_140, 0.0f, -60.0f - lbl_1_bss_1B0[0], 0.0f);
                    if (lbl_1_bss_134 == 2 || lbl_1_bss_134 == 5) {
                        lbl_1_bss_1B0[1] += 0.15384616f;
                        if (lbl_1_bss_1B0[1] > lbl_1_bss_EC) {
                            lbl_1_bss_1B0[1] = lbl_1_bss_EC;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                        lbl_1_bss_1B0[2] += 0.30769232f;
                        if (lbl_1_bss_1B0[2] > lbl_1_bss_F0) {
                            lbl_1_bss_1B0[2] = lbl_1_bss_F0;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1CE, 0x80, lbl_1_bss_1B0[2]);
                    } else {
                        lbl_1_bss_1B0[1] += 0.46153846f;
                        if (lbl_1_bss_1B0[1] > lbl_1_bss_EC) {
                            lbl_1_bss_1B0[1] = lbl_1_bss_EC;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                    }
                    if (lbl_1_bss_1BC[0] == 65) {
                        lbl_1_bss_1B0[1] = 150.0f;
                    }
                }
            } else if (lbl_1_bss_17C == 2) {
                lbl_1_bss_1B0[0] += 1.0f;
                if (lbl_1_bss_1B0[0] > 90.0f) {
                    lbl_1_bss_1B0[0] = 90.0f;
                }
                pos2d = lbl_1_data_178;
                pos2d.x += 420.0f;
                pos2d.x -= 420.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                pos2d.y -= lbl_1_bss_1B0[1];
                if (pos2d.x <= 616.0f) {
                    lbl_1_bss_1B0[1] -= lbl_1_bss_1B0[1] / 9.0f;
                    if (pos2d.y > lbl_1_data_178.y) {
                        pos2d.y = lbl_1_data_178.y;
                    }
                }
                pos2d.y += 30.0f;
                pos2d.z += 700.0f;
                fn_1_6F5C(&pos2d);
                Hu3DModelRotSet(lbl_1_bss_120, 0.0f, -90.0f + lbl_1_bss_1B0[0], 0.0f);
                if (lbl_1_bss_1B0[0] == 90.0f) {
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_1B0[0] = 0.0f;
                    lbl_1_bss_17C = 0;
                    fn_1_6FF8(1);
                }
            } else {
                if (++lbl_1_bss_1BC[0] > 60) {
                    HuAudFXPanning(HuAudFXPlay(0x1D0), 0x38);
                    fn_1_A294(lbl_1_bss_188, 0);
                    fn_1_9D84(24);
                    lbl_1_bss_17C = 1;
                    fn_1_6D00(3);
                    lbl_1_bss_184 = 0x19A;
                } else {
                    lbl_1_bss_1B0[0] += 0.7f;
                    Hu3DModelRotSet(lbl_1_bss_140, 0.0f, -60.0f - lbl_1_bss_1B0[0], 0.0f);
                }
            }
            break;
        case 0x19A:
            if (lbl_1_bss_17C == 1) {
                HuAudFXPanning(HuAudFXPlay(0x2F1), 0x38);
                fn_1_A294(lbl_1_bss_188, 0);
                fn_1_9D84(25);
                lbl_1_bss_17C = 2;
            } else if (lbl_1_bss_17C == 2) {
                if (fn_1_96CC(1) != 0) {
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_17C = 0;
                }
            } else {
                if (++lbl_1_bss_1BC[0] > 30) {
                    obj2 = Hu3DModelObjPtrGet(lbl_1_bss_140, lbl_1_data_1C5);
                    lbl_1_bss_EC = obj2->mesh.curr.rot.z;
                    lbl_1_bss_1B0[1] = lbl_1_bss_EC;
                    if (lbl_1_bss_134 == 2 || lbl_1_bss_134 == 5) {
                        obj2 = Hu3DModelObjPtrGet(lbl_1_bss_140, lbl_1_data_1CE);
                        lbl_1_bss_F0 = obj2->mesh.curr.rot.x;
                        lbl_1_bss_1B0[2] = lbl_1_bss_F0;
                    }
                    lbl_1_bss_1BC[0] = 0;
                    lbl_1_bss_1B0[0] = 0.0f;
                    lbl_1_bss_17C = 1;
                    fn_1_6D00(1);
                    fn_1_6FF8(2);
                    lbl_1_bss_184 = 0x19B;
                }
            }
            break;
        case 0x19B:
            if (lbl_1_bss_17C == 1) {
                if (++lbl_1_bss_1BC[0] >= 15) {
                    lbl_1_bss_1B0[0] += 2.6153846f;
                    if (lbl_1_bss_1B0[0] > 340.0f) {
                        lbl_1_bss_1B0[0] = 340.0f;
                    }
                    pos2d = lbl_1_data_178;
                    pos2d.y -= lbl_1_bss_1B0[0];
                    pos2d.y += 30.0f;
                    pos2d.z += 700.0f;
                    fn_1_6F5C(&pos2d);
                    if (lbl_1_bss_134 == 2 || lbl_1_bss_134 == 5) {
                        lbl_1_bss_1B0[1] -= 0.07692308f;
                        if (lbl_1_bss_1B0[1] < lbl_1_bss_EC - 10.0f) {
                            lbl_1_bss_1B0[1] = lbl_1_bss_EC - 10.0f;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                        lbl_1_bss_1B0[2] -= 0.07692308f;
                        if (lbl_1_bss_1B0[2] < lbl_1_bss_F0 - 10.0f) {
                            lbl_1_bss_1B0[2] = lbl_1_bss_F0 - 10.0f;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1CE, 0x80, lbl_1_bss_1B0[2]);
                        if (lbl_1_bss_1B0[1] == lbl_1_bss_EC - 10.0f && lbl_1_bss_1B0[2] == lbl_1_bss_F0 - 10.0f) {
                            lbl_1_bss_1BC[0] = 0;
                            lbl_1_bss_17C = 2;
                        }
                    } else {
                        lbl_1_bss_1B0[1] -= 0.1923077f;
                        if (lbl_1_bss_1B0[1] < lbl_1_bss_EC - 25.0f) {
                            lbl_1_bss_1B0[1] = lbl_1_bss_EC - 25.0f;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                        if (lbl_1_bss_1B0[1] == lbl_1_bss_EC - 25.0f) {
                            lbl_1_bss_1BC[0] = 0;
                            lbl_1_bss_17C = 2;
                        }
                    }
                }
            } else if (lbl_1_bss_17C == 2) {
                if (++lbl_1_bss_1BC[0] > 30) {
                    if (lbl_1_bss_134 == 2 || lbl_1_bss_134 == 5) {
                        lbl_1_bss_1B0[1] += 0.115384616f;
                        if (lbl_1_bss_1B0[1] > lbl_1_bss_EC) {
                            lbl_1_bss_1B0[1] = lbl_1_bss_EC;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                        if (lbl_1_bss_1B0[1] == lbl_1_bss_EC) {
                            lbl_1_bss_17C = 0;
                            lbl_1_bss_1B0[0] = 42.0f;
                        }
                        lbl_1_bss_1B0[2] += 0.115384616f;
                        if (lbl_1_bss_1B0[2] > lbl_1_bss_F0) {
                            lbl_1_bss_1B0[2] = lbl_1_bss_F0;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1CE, 0x80, lbl_1_bss_1B0[2]);
                    } else {
                        lbl_1_bss_1B0[1] += 0.23076923f;
                        if (lbl_1_bss_1B0[1] > lbl_1_bss_EC) {
                            lbl_1_bss_1B0[1] = lbl_1_bss_EC;
                        }
                        Hu3DMotionForceSet(lbl_1_bss_140, lbl_1_data_1C5, 0x200, lbl_1_bss_1B0[1]);
                        if (lbl_1_bss_1B0[1] == lbl_1_bss_EC) {
                            lbl_1_bss_17C = 0;
                            lbl_1_bss_1B0[0] = 42.0f;
                        }
                    }
                }
            } else {
                lbl_1_bss_1B0[0] -= 0.7f;
                if (lbl_1_bss_1B0[0] < 0.0f) {
                    lbl_1_bss_1B0[0] = 0.0f;
                }
                Hu3DModelRotSet(lbl_1_bss_140, 0.0f, -60.0f - lbl_1_bss_1B0[0], 0.0f);
                if (lbl_1_bss_1B0[0] == 0.0f) {
                    fn_1_6D00(2);
                    lbl_1_bss_184 = 0x19C;
                }
            }
            break;
        case 0x19C:
            fn_1_A294(lbl_1_bss_188, 0);
            fn_1_9D84(26);
            fn_1_6D00(3);
            lbl_1_bss_184 = 0x19D;
            break;
        case 0x19D:
            fn_1_9D84(27);
            lbl_1_bss_184 = 0x19E;
            break;
        case 0x19E:
            fn_1_9D84(28);
            lbl_1_bss_1BC[0] = 0;
            fn_1_6D00(1);
            lbl_1_bss_184 = 0x19F;
            break;
        case 0x19F:
            if (++lbl_1_bss_1BC[0] > 90) {
                fn_1_9D84(29);
                lbl_1_bss_184 = 0x1A0;
            }
            break;
        case 0x1A0:
            fn_1_9D84(30);
            lbl_1_bss_184 = 0x1A1;
            break;
        case 0x1A1:
            fn_1_9D84(31);
            lbl_1_bss_184 = 0x1A2;
            Hu3DCameraPosGet(2, &lbl_1_bss_18C[0], &lbl_1_bss_18C[2], &lbl_1_bss_18C[1]);
            lbl_1_bss_1BC[0] = 0;
            lbl_1_bss_1B0[0] = 0.0f;
            lbl_1_bss_1B0[1] = 0.0f;
            break;
        case 0x1A2:
            if (++lbl_1_bss_1BC[0] > 15) {
                Vec pos;
                Vec camPos;
                Vec camTarget;
                f32 var_f30 = 180.0f;

                pos = Hu3DData[lbl_1_bss_140].pos;
                camPos = lbl_1_bss_18C[0];
                camTarget = lbl_1_bss_18C[1];
                camPos.x += (pos.x - lbl_1_bss_18C[0].x) * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                if (lbl_1_bss_134 != 3) {
                    camPos.y -= 15.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                } else {
                    camPos.y -= -150.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                }
                camPos.z -= 600.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                camTarget.x += camPos.x;
                camTarget.y -= 20.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                Hu3DCameraPosSetV(1, &camPos, &lbl_1_bss_18C[2], &camTarget);
                Hu3DCameraPosSetV(2, &camPos, &lbl_1_bss_18C[2], &camTarget);
                Hu3DCameraPosSetV(4, &camPos, &lbl_1_bss_18C[2], &camTarget);
                lbl_1_bss_1B0[1] = 60.0 * sin(M_PI_D * lbl_1_bss_1B0[0] / 180.0);
                Hu3DModelRotSet(lbl_1_bss_140, 0.0f, -60.0f + lbl_1_bss_1B0[1], 0.0f);
                lbl_1_bss_1B0[0] += 90.0f / var_f30;
                if (lbl_1_bss_1B0[0] >= 90.0f) {
                    fn_1_69CC(4);
                    var_r30 = 1;
                    lbl_1_bss_184 = 1000;
                }
            }
            break;
        case 500:
            if (fn_1_9EE8(0x20) != 0) {
                lbl_1_bss_184 = lbl_1_bss_180;
            } else {
                var_r30 = -1;
                lbl_1_bss_184 = 1000;
            }
            break;
    }
    return var_r30;
}

static void fn_1_66C4(s32 arg0, s32 arg1)
{
    s16 mot;

    Hu3DZClearLayerSet(15);
    lbl_1_bss_140 = Hu3DModelCreate(HuDataSelHeapReadNum(arg0 * 5 + 0xC10009, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_138[0] = Hu3DJointMotion(lbl_1_bss_140, HuDataSelHeapReadNum(arg0 * 5 + 0xC1000A, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_138[1] = Hu3DJointMotion(lbl_1_bss_140, HuDataSelHeapReadNum(arg0 * 5 + 0xC1000B, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_138[2] = Hu3DJointMotion(lbl_1_bss_140, HuDataSelHeapReadNum(arg0 * 5 + 0xC1000C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_138[3] = Hu3DJointMotion(lbl_1_bss_140, HuDataSelHeapReadNum(arg0 * 5 + 0xC1000D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_140, lbl_1_bss_138[arg1 - 1]);
    Hu3DModelCameraSet(lbl_1_bss_140, 2);
    Hu3DModelRotSet(lbl_1_bss_140, 0.0f, -60.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_140, 6);
    if (arg1 != 4) {
        Hu3DModelAttrSet(lbl_1_bss_140, 0x40000001);
    }
    mot = Hu3DJointMotion(lbl_1_bss_140, HuDataSelHeapReadNum(arg0 + 0xC10062, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionOverlaySet(lbl_1_bss_140, mot);
    Hu3DModelAttrSet(lbl_1_bss_140, 0x40000200);
    lbl_1_bss_134 = arg0;
    lbl_1_bss_130 = arg1;
}

static void fn_1_6924(Vec *arg0)
{
    Vec pos;
    Vec out;
    f32 height;

    pos = *arg0;
    height = CharModelHeightGet(lbl_1_bss_134);
    pos.y += height / 2.0f;
    Hu3D2Dto3D(&pos, 2, &out);
    Hu3DModelPosSetV(lbl_1_bss_140, &out);
}

static void fn_1_69CC(s32 arg0)
{
    if (arg0 != lbl_1_bss_130) {
        if (arg0 != 4) {
            Hu3DMotionShiftSet(lbl_1_bss_140, lbl_1_bss_138[arg0 - 1], 0.0f, 20.0f, 0x40000001);
        } else {
            Hu3DMotionShiftSet(lbl_1_bss_140, lbl_1_bss_138[arg0 - 1], 0.0f, 30.0f, 0);
        }
    }
    lbl_1_bss_130 = arg0;
}

static void fn_1_6AAC(void)
{
    Hu3DMotionSet(lbl_1_bss_140, -1);
    Hu3DMotionKill(lbl_1_bss_138[0]);
    Hu3DMotionKill(lbl_1_bss_138[1]);
    Hu3DMotionKill(lbl_1_bss_138[2]);
    Hu3DMotionKill(lbl_1_bss_138[3]);
    Hu3DModelKill(lbl_1_bss_140);
    Hu3DLayerHookSet(14, NULL);
}

static void fn_1_6B38(void)
{
    Hu3DZClearLayerSet(15);
    lbl_1_bss_12E = Hu3DModelCreate(HuDataSelHeapReadNum(0xC10057, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_128[0] = Hu3DJointMotion(lbl_1_bss_12E, HuDataSelHeapReadNum(0xC10058, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_128[1] = Hu3DJointMotion(lbl_1_bss_12E, HuDataSelHeapReadNum(0xC10059, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_128[2] = Hu3DJointMotion(lbl_1_bss_12E, HuDataSelHeapReadNum(0xC1005A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_12E, lbl_1_bss_128[0]);
    Hu3DModelCameraSet(lbl_1_bss_12E, 4);
    Hu3DModelRotSet(lbl_1_bss_12E, 0.0f, 30.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_12E, 7);
    Hu3DModelAttrSet(lbl_1_bss_12E, 0x40000001);
    lbl_1_bss_124 = 1;
}

static void fn_1_6CBC(Vec *arg0)
{
    Vec out;

    Hu3D2Dto3D(arg0, 4, &out);
    Hu3DModelPosSetV(lbl_1_bss_12E, &out);
}

static void fn_1_6D00(s32 arg0)
{
    if (arg0 != lbl_1_bss_124) {
        Hu3DMotionShiftSet(lbl_1_bss_12E, lbl_1_bss_128[arg0 - 1], 0.0f, 20.0f, 0x40000001);
    }
    lbl_1_bss_124 = arg0;
}

static void fn_1_6D90(void)
{
    Hu3DMotionSet(lbl_1_bss_12E, -1);
    Hu3DMotionKill(lbl_1_bss_128[0]);
    Hu3DMotionKill(lbl_1_bss_128[1]);
    Hu3DMotionKill(lbl_1_bss_128[2]);
    Hu3DModelKill(lbl_1_bss_12E);
    Hu3DLayerHookSet(15, NULL);
}

static void fn_1_6E0C(void)
{
    Hu3DZClearLayerSet(15);
    lbl_1_bss_120 = Hu3DModelCreate(HuDataSelHeapReadNum(0xC1002C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_11C[0] = Hu3DJointMotion(lbl_1_bss_120, HuDataSelHeapReadNum(0xC1002D, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_11C[1] = Hu3DJointMotion(lbl_1_bss_120, HuDataSelHeapReadNum(0xC1002E, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_120, lbl_1_bss_11C[0]);
    Hu3DModelCameraSet(lbl_1_bss_120, 2);
    Hu3DModelRotSet(lbl_1_bss_120, 0.0f, -60.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_120, 5);
    Hu3DModelAttrSet(lbl_1_bss_120, 0x40000001);
    lbl_1_bss_118 = 1;
}

// exact (19 Dec mu_07): `height / 2.0f`
static void fn_1_6F5C(Vec *arg0)
{
    Vec pos;
    Vec out;
    f32 height;

    pos = *arg0;
    height = CharModelHeightGet(7);
    pos.y += height / 2.0f;
    Hu3D2Dto3D(&pos, 2, &out);
    Hu3DModelPosSetV(lbl_1_bss_120, &out);
}

static void fn_1_6FF8(s32 arg0)
{
    if (arg0 != lbl_1_bss_118) {
        Hu3DMotionShiftSet(lbl_1_bss_120, lbl_1_bss_11C[arg0 - 1], 0.0f, 20.0f, 0x40000001);
    }
    lbl_1_bss_118 = arg0;
}

static void fn_1_7088(void)
{
    Hu3DMotionSet(lbl_1_bss_120, -1);
    Hu3DMotionKill(lbl_1_bss_11C[0]);
    Hu3DMotionKill(lbl_1_bss_11C[1]);
    Hu3DModelKill(lbl_1_bss_120);
    Hu3DLayerHookSet(13, NULL);
}

static void fn_1_70F4(s32 arg0)
{
    f32 var_f31;
    s32 var_r29;
    s32 var_r30;

    Hu3DZClearLayerSet(15);
    if (arg0 < 8) {
        lbl_1_bss_114 = Hu3DModelCreate(HuDataSelHeapReadNum(0xC10045, HU_MEMNUM_OVL, HEAP_MODEL));
        var_r29 = 0;
    } else {
        lbl_1_bss_114 = Hu3DModelCreate(HuDataSelHeapReadNum(0xC1004D, HU_MEMNUM_OVL, HEAP_MODEL));
        var_r29 = 1;
    }
    for (var_r30 = 0; var_r30 < 16; var_r30++) {
        lbl_1_bss_F4[var_r30] = Hu3DJointMotion(lbl_1_bss_114, HuDataSelHeapReadNum(var_r29 + 0xC10000 + var_r30 + 0x46, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(lbl_1_bss_114, lbl_1_bss_F4[arg0 - 1]);
    Hu3DModelCameraSet(lbl_1_bss_114, 2);
    if (arg0 == 8) {
        var_f31 = 0.0f;
    } else {
        var_f31 = 60.0f;
    }
    Hu3DModelRotSet(lbl_1_bss_114, 0.0f, var_f31, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_114, 7);
    if (arg0 == 1 || arg0 == 5 || arg0 == 6 || arg0 == 8 || arg0 == 10 || arg0 == 12 || arg0 == 14 || arg0 == 15 || arg0 == 16) {
        Hu3DModelAttrSet(lbl_1_bss_114, 0x40000001);
    } else if (arg0 == 13) {
        Hu3DModelAttrSet(lbl_1_bss_114, 0x40000001);
        Hu3DMotionAttrSet(lbl_1_bss_F4[arg0 - 1], 1);
    }
    if (arg0 == 8) {
        Hu3DModelAmbSet(lbl_1_bss_114, 0.0f, 0.0f, 0.0f);
        lbl_1_bss_BC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xC1005C, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_BC[0], 0x40000002);
        Hu3DModelCameraSet(lbl_1_bss_BC[0], 2);
        Hu3DModelLayerSet(lbl_1_bss_BC[0], 7);
        Hu3DModelHookSet(lbl_1_bss_114, lbl_1_data_1DA, lbl_1_bss_BC[0]);
    }
    lbl_1_bss_E8 = arg0;
}

static void fn_1_7408(Vec *arg0)
{
    Vec out;

    Hu3D2Dto3D(arg0, 2, &out);
    Hu3DModelPosSetV(lbl_1_bss_114, &out);
}

static void fn_1_744C(s32 arg0)
{
    if (arg0 != lbl_1_bss_E8) {
        if (arg0 == 1 || arg0 == 5 || arg0 == 6 || arg0 == 8 || arg0 == 10 || arg0 == 12 || arg0 == 14 || arg0 == 15 || arg0 == 16) {
            Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[arg0 - 1], 0.0f, 20.0f, 0x40000001);
        } else if (arg0 == 13) {
            Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[arg0 - 1], 0.0f, 20.0f, 0x40000001);
            Hu3DMotionAttrSet(lbl_1_bss_F4[arg0 - 1], 1);
        } else {
            Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[arg0 - 1], 0.0f, 20.0f, 0);
        }
    }
    lbl_1_bss_E8 = arg0;
}

static void fn_1_75E0(void)
{
    s32 i;

    Hu3DMotionSet(lbl_1_bss_114, -1);
    for (i = 0; i < 16; i++) {
        Hu3DMotionKill(lbl_1_bss_F4[i]);
    }
    Hu3DModelKill(lbl_1_bss_114);
    Hu3DLayerHookSet(15, NULL);
}

static void fn_1_7660(void)
{
    if (Hu3DMotionEndCheck(lbl_1_bss_114) != 0) {
        if (lbl_1_bss_E8 == 3 || lbl_1_bss_E8 == 4 || lbl_1_bss_E8 == 7) {
            if (lbl_1_bss_E8 != 1) {
                Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[0], 0.0f, 20.0f, 0x40000001);
            }
            lbl_1_bss_E8 = 1;
        } else if (lbl_1_bss_E8 == 9) {
            if (lbl_1_bss_E8 != 8) {
                Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[7], 0.0f, 20.0f, 0x40000001);
            }
            lbl_1_bss_E8 = 8;
        } else if (lbl_1_bss_E8 == 11) {
            if (lbl_1_bss_E8 != 12) {
                Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[11], 0.0f, 20.0f, 0x40000001);
            }
            lbl_1_bss_E8 = 12;
        }
    }
    if (lbl_1_bss_184 == 6 && HuWinStatGet(lbl_1_bss_60.winId) == 2) {
        if (lbl_1_bss_E8 != 16) {
            Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[15], 0.0f, 20.0f, 0x40000001);
        }
        lbl_1_bss_E8 = 16;
    }
    if (lbl_1_bss_184 == 0x130 && Hu3DMotionShiftIDGet(lbl_1_bss_114) == -1) {
        if (lbl_1_bss_E8 == 6 && (HuPadBtnDown[0] & 0x300) != 0) {
            if (lbl_1_bss_E8 != 7) {
                Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[6], 0.0f, 20.0f, 0);
            }
            lbl_1_bss_E8 = 7;
        }
        if (lbl_1_bss_E8 == 1) {
            lbl_1_bss_1BC[0] = 0;
            lbl_1_bss_17C = 1;
            lbl_1_bss_184 = 0x133;
        }
    }
    if (lbl_1_bss_E8 == 11) {
        lbl_1_bss_E4++;
        if (lbl_1_bss_E4 == 20) {
            HuAudFXPanning(HuAudFXPlay(0x59B), 0x38);
            fn_1_7E24(7);
        }
        if (lbl_1_bss_E4 >= 20) {
            Hu3DModelObjPosGet(lbl_1_bss_114, lbl_1_data_1BA, &Hu3DData[lbl_1_bss_E2].pos);
            Hu3DData[lbl_1_bss_E2].pos.x += 5.0f;
            Hu3DData[lbl_1_bss_E2].pos.y += -85.0f;
            Hu3DData[lbl_1_bss_E2].pos.z += 57.0f;
        }
    } else if (lbl_1_bss_E8 == 12) {
        Hu3DModelObjPosGet(lbl_1_bss_114, lbl_1_data_1BA, &Hu3DData[lbl_1_bss_E2].pos);
        Hu3DData[lbl_1_bss_E2].pos.x += 5.0f;
        Hu3DData[lbl_1_bss_E2].pos.y += -85.0f;
        Hu3DData[lbl_1_bss_E2].pos.z += 57.0f;
    }
    HuPrcVSleep();
}

static void fn_1_7BE4(void)
{
    s32 i;

    Hu3DZClearLayerSet(15);
    lbl_1_bss_E2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xC10044, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 9; i++) {
        lbl_1_bss_D0[i] = Hu3DJointMotion(lbl_1_bss_E2, HuDataSelHeapReadNum(i + 0xC1003B, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(lbl_1_bss_E2, lbl_1_bss_D0[0]);
    Hu3DModelCameraSet(lbl_1_bss_E2, 2);
    Hu3DModelRotSet(lbl_1_bss_E2, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_E2, 7);
    Hu3DModelAttrSet(lbl_1_bss_E2, 0x40000001);
    Hu3DModelAmbSet(lbl_1_bss_E2, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_BC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xC1005D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_BC[1], 0x40000002);
    Hu3DModelCameraSet(lbl_1_bss_BC[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_BC[1], 7);
    Hu3DModelHookSet(lbl_1_bss_E2, lbl_1_data_1E5, lbl_1_bss_BC[1]);
    lbl_1_bss_B8 = 1;
}

static void fn_1_7DE0(Vec *arg0)
{
    Vec out;

    Hu3D2Dto3D(arg0, 2, &out);
    Hu3DModelPosSetV(lbl_1_bss_E2, &out);
}

static void fn_1_7E24(s32 arg0)
{
    if (arg0 != lbl_1_bss_B8) {
        if (arg0 == 1 || arg0 == 2 || arg0 == 4 || arg0 == 5 || arg0 == 8) {
            Hu3DMotionShiftSet(lbl_1_bss_E2, lbl_1_bss_D0[arg0 - 1], 0.0f, 20.0f, 0x40000001);
        } else if (arg0 == 9) {
            Hu3DMotionShiftSet(lbl_1_bss_E2, lbl_1_bss_D0[arg0 - 1], 0.0f, 20.0f, 0x40000001);
            Hu3DMotionAttrSet(lbl_1_bss_D0[arg0 - 1], 1);
        } else {
            Hu3DMotionShiftSet(lbl_1_bss_E2, lbl_1_bss_D0[arg0 - 1], 0.0f, 20.0f, 0);
        }
    }
    lbl_1_bss_B8 = arg0;
}

static void fn_1_7F98(void)
{
    s32 i;

    Hu3DMotionSet(lbl_1_bss_E2, -1);
    for (i = 0; i < 9; i++) {
        Hu3DMotionKill(lbl_1_bss_D0[i]);
    }
    Hu3DModelKill(lbl_1_bss_E2);
    Hu3DLayerHookSet(15, NULL);
}

static void fn_1_8018(void)
{
    if (Hu3DMotionEndCheck(lbl_1_bss_E2) != 0) {
        if (lbl_1_bss_B8 == 3 || lbl_1_bss_B8 == 6) {
            if (lbl_1_bss_B8 != 4) {
                Hu3DMotionShiftSet(lbl_1_bss_E2, lbl_1_bss_D0[3], 0.0f, 20.0f, 0x40000001);
            }
            lbl_1_bss_B8 = 4;
        } else if (lbl_1_bss_B8 == 7) {
            if (lbl_1_bss_B8 != 8) {
                Hu3DMotionShiftSet(lbl_1_bss_E2, lbl_1_bss_D0[7], 0.0f, 20.0f, 0x40000001);
            }
            lbl_1_bss_B8 = 8;
        }
    }
    HuPrcVSleep();
}


// exact (19 Dec mu_07): halves are written `x / 2.0f`
static s32 fn_1_8150(s32 arg0)
{
    Vec v;
    Vec out1;
    Vec in1;
    Vec out2;
    Vec in2;
    s16 var_r31;
    s32 *parman;
    s32 *parman2;
    s32 var_r27;
    s16 var_r26;
    s32 var_r25;
    f32 var_f31;
    f32 var_f30;
    f32 var_f29;
    f32 var_f28;
    f32 height1;
    f32 height2;

    var_r27 = 0;
    if (arg0 == 0) {
        var_r26 = lbl_1_bss_140;
    } else {
        var_r26 = lbl_1_bss_120;
    }
    var_r31 = var_r26;
    switch (lbl_1_bss_178) {
        case 0:
            lbl_1_bss_15C[0] = 0.0f;
            lbl_1_bss_15C[1] = 0.0f;
            lbl_1_bss_15C[2] = 0.0f;
            lbl_1_bss_15C[3] = 1.0f;
            if (arg0 == 0) {
                if (lbl_1_bss_130 != 2) {
                    Hu3DMotionShiftSet(lbl_1_bss_140, lbl_1_bss_138[1], 0.0f, 20.0f, 0x40000001);
                }
                lbl_1_bss_130 = 2;
            } else {
                if (lbl_1_bss_118 != 2) {
                    Hu3DMotionShiftSet(lbl_1_bss_120, lbl_1_bss_11C[1], 0.0f, 20.0f, 0x40000001);
                }
                lbl_1_bss_118 = 2;
            }
            lbl_1_bss_178++;
            parman = lbl_1_bss_58[0];
            Hu3DParManPosSet(*parman, Hu3DData[var_r31].pos.x, Hu3DData[var_r31].pos.y, Hu3DData[var_r31].pos.z);
            Hu3DParManTimeLimitSet(*parman, 2);
            Hu3DParManAttrReset(*parman, 1);
            fn_1_1280(0x580, var_r31, 2);
            break;
        case 1:
            v = lbl_1_data_178;
            v.x += 120.0f;
            v.x -= 288.0 * cos(M_PI_D * (-90.0f + lbl_1_bss_15C[0]) / 180.0);
            if (arg0 != 0) {
                var_r25 = 7;
            } else {
                var_r25 = lbl_1_bss_134;
            }
            v.y += (1.3f * (120.0f + lbl_1_data_184[var_r25] / 2.0f)) * sin(M_PI_D * lbl_1_bss_15C[1] / 180.0);
            if (arg0 == 0) {
                in1 = v;
                height1 = CharModelHeightGet(lbl_1_bss_134);
                in1.y += height1 / 2.0f;
                Hu3D2Dto3D(&in1, 2, &out1);
                Hu3DModelPosSetV(lbl_1_bss_140, &out1);
            } else {
                in2 = v;
                height2 = CharModelHeightGet(7);
                in2.y += height2 / 2.0f;
                Hu3D2Dto3D(&in2, 2, &out2);
                Hu3DModelPosSetV(lbl_1_bss_120, &out2);
            }
            lbl_1_bss_15C[0] += 1.6f;
            if (lbl_1_bss_15C[0] > 160.0f) {
                lbl_1_bss_15C[0] = 160.0f;
            }
            lbl_1_bss_15C[1] -= 1.6f;
            if (lbl_1_bss_15C[1] > 160.0f) {
                lbl_1_bss_15C[1] = 160.0f;
            }
            lbl_1_bss_15C[2] += 0.9f;
            if (lbl_1_bss_15C[2] > 90.0f) {
                lbl_1_bss_15C[2] = 90.0f;
            }
            if (lbl_1_bss_15C[2] < 45.0f) {
                var_f31 = 0.0f;
            } else {
                var_f31 = lbl_1_bss_15C[2] - 45.0f;
            }
            var_f30 = var_f31;
            var_f29 = -60.0 - 180.0 * sin(M_PI_D * lbl_1_bss_15C[2] / 180.0);
            var_f28 = 0.0f;
            Hu3DModelRotSet(var_r31, var_f30, var_f29, var_f28);
            lbl_1_bss_15C[3] -= 0.01f;
            if (lbl_1_bss_15C[3] < 0.0f) {
                lbl_1_bss_15C[3] = 0.0f;
            }
            Hu3DModelScaleSet(var_r31, lbl_1_bss_15C[3], lbl_1_bss_15C[3], lbl_1_bss_15C[3]);
            if (lbl_1_bss_15C[3] == 0.0f) {
                if (lbl_1_bss_184 < 0x12C && arg0 == 0) {
                    lbl_1_bss_178 = 2;
                } else {
                    lbl_1_bss_178 = 0;
                    var_r27 = 1;
                }
            }
            if (lbl_1_bss_15C[3] > 0.1f) {
                parman2 = lbl_1_bss_58[0];
                Hu3DParManPosSet(*parman2, Hu3DData[var_r31].pos.x, Hu3DData[var_r31].pos.y, Hu3DData[var_r31].pos.z);
                Hu3DParManTimeLimitSet(*parman2, 2);
                Hu3DParManAttrReset(*parman2, 1);
            }
            if (lbl_1_bss_184 < 0x12C) {
                Hu3DModelRotSet(lbl_1_bss_12E, 0.0f, 30.0 + 120.0 * sin(M_PI_D * lbl_1_bss_15C[2] / 180.0), 0.0f);
            }
            fn_1_1280(0x8580, var_r31, 2);
            break;
        case 2:
            lbl_1_bss_15C[2] -= 0.9f;
            if (lbl_1_bss_15C[2] < 0.0f) {
                lbl_1_bss_15C[2] = 0.0f;
                lbl_1_bss_178 = 0;
                var_r27 = 1;
            }
            Hu3DModelRotSet(lbl_1_bss_12E, 0.0f, 30.0 + 120.0 * (1.0 - cos(M_PI_D * lbl_1_bss_15C[2] / 180.0)), 0.0f);
            break;
    }
    return var_r27;
}

static s32 fn_1_8B34(void)
{
    Vec v;
    Vec out;
    s16 temp_r31;
    s32 *parman;
    s32 *parman2;
    s32 var_r28;
    f32 var_f31;
    f32 var_f30;
    f32 var_f29;

    var_r28 = 0;
    temp_r31 = lbl_1_bss_114;
    switch (lbl_1_bss_170) {
        case 0:
            lbl_1_bss_144[0] = 0.0f;
            lbl_1_bss_144[1] = 0.0f;
            lbl_1_bss_144[2] = 0.0f;
            lbl_1_bss_144[3] = 1.0f;
            if (lbl_1_bss_E8 != 2) {
                Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[1], 0.0f, 20.0f, 0);
            }
            lbl_1_bss_E8 = 2;
            lbl_1_bss_170++;
            parman = lbl_1_bss_58[1];
            Hu3DParManPosSet(*parman, Hu3DData[temp_r31].pos.x, Hu3DData[temp_r31].pos.y, Hu3DData[temp_r31].pos.z);
            Hu3DParManTimeLimitSet(*parman, 2);
            Hu3DParManAttrReset(*parman, 1);
            fn_1_1280(0x580, temp_r31, 2);
            break;
        case 1:
            v = lbl_1_data_178;
            v.x -= 140.0f;
            v.x += 336.0 * cos(M_PI_D * (-90.0f + lbl_1_bss_144[0]) / 180.0);
            v.y += 156.0 * sin(M_PI_D * lbl_1_bss_144[1] / 180.0);
            Hu3D2Dto3D(&v, 2, &out);
            Hu3DModelPosSetV(lbl_1_bss_114, &out);
            lbl_1_bss_144[0] += 1.6f;
            if (lbl_1_bss_144[0] > 160.0f) {
                lbl_1_bss_144[0] = 160.0f;
            }
            lbl_1_bss_144[1] -= 1.85f;
            if (lbl_1_bss_144[1] > 185.0f) {
                lbl_1_bss_144[1] = 185.0f;
            }
            lbl_1_bss_144[2] += 0.9f;
            if (lbl_1_bss_144[2] > 90.0f) {
                lbl_1_bss_144[2] = 90.0f;
            }
            var_f31 = 0.0f;
            var_f30 = 60.0 + 180.0 * sin(M_PI_D * lbl_1_bss_144[2] / 180.0);
            var_f29 = 0.0f;
            Hu3DModelRotSet(temp_r31, var_f31, var_f30, var_f29);
            lbl_1_bss_144[3] -= 0.01f;
            if (lbl_1_bss_144[3] < 0.0f) {
                lbl_1_bss_144[3] = 0.0f;
            }
            Hu3DModelScaleSet(temp_r31, lbl_1_bss_144[3], lbl_1_bss_144[3], lbl_1_bss_144[3]);
            if (lbl_1_bss_144[3] == 0.0f) {
                lbl_1_bss_170 = 0;
                var_r28 = 1;
            }
            if (lbl_1_bss_144[3] > 0.1f) {
                parman2 = lbl_1_bss_58[1];
                Hu3DParManPosSet(*parman2, Hu3DData[temp_r31].pos.x, Hu3DData[temp_r31].pos.y, Hu3DData[temp_r31].pos.z);
                Hu3DParManTimeLimitSet(*parman2, 2);
                Hu3DParManAttrReset(*parman2, 1);
            }
            fn_1_1280(0x8580, temp_r31, 2);
            break;
    }
    return var_r28;
}

static s32 fn_1_914C(void)
{
    Vec v;
    Vec out;
    f32 temp_f1;
    s32 var_r31;
    s16 var_r30;
    s16 temp_r26;

    var_r31 = 0;
    temp_r26 = lbl_1_bss_114;
    switch (lbl_1_bss_178) {
        case 0:
            lbl_1_bss_15C[0] = 0.0f;
            lbl_1_bss_15C[1] = 0.0f;
            lbl_1_bss_178++;
            break;
        case 1:
            lbl_1_bss_15C[1] += 0.9230769f;
            if (lbl_1_bss_15C[1] > 60.0f) {
                lbl_1_bss_15C[1] = 60.0f;
            }
            Hu3DModelRotSet(temp_r26, 0.0f, 60.0 + 180.0 * sin(M_PI_D * lbl_1_bss_15C[1] / 180.0), 0.0f);
            if (lbl_1_bss_15C[1] == 60.0f) {
                lbl_1_bss_15C[0] = 0.0f;
                lbl_1_bss_15C[1] = 0.0f;
                lbl_1_bss_15C[2] = 0.0f;
                lbl_1_bss_15C[3] = 0.0f;
                lbl_1_bss_16C = 0;
                if (lbl_1_bss_E8 != 5) {
                    Hu3DMotionShiftSet(lbl_1_bss_114, lbl_1_bss_F4[4], 0.0f, 20.0f, 0x40000001);
                }
                lbl_1_bss_E8 = 5;
                lbl_1_bss_178++;
            }
            break;
        case 2:
            if (lbl_1_bss_E8 == 5) {
                temp_f1 = Hu3DMotionTimeGet(lbl_1_bss_114);
                var_r30 = temp_f1 == 10.0f ? 0x581 : temp_f1 == 60.0f ? 0x582 : lbl_1_bss_15C[3] == 10.0f ? 0x581 : -1;
                if (var_r30 != -1) {
                    fn_1_1280(var_r30, lbl_1_bss_114, 2);
                }
                lbl_1_bss_15C[3] += 1.0f;
            }
            lbl_1_bss_15C[0] += 0.003f;
            if (lbl_1_bss_15C[0] > 1.0f) {
                lbl_1_bss_15C[0] = 1.0f;
            }
            Hu3DModelScaleSet(lbl_1_bss_114, 1.0f - lbl_1_bss_15C[0], 1.0f - lbl_1_bss_15C[0], 1.0f - lbl_1_bss_15C[0]);
            lbl_1_bss_15C[1] += 0.7f;
            lbl_1_bss_15C[2] += 1.0f;
            v = lbl_1_data_178;
            v.x -= 140.0f;
            v.x -= lbl_1_bss_15C[1];
            v.y -= lbl_1_bss_15C[2];
            Hu3D2Dto3D(&v, 2, &out);
            Hu3DModelPosSetV(lbl_1_bss_114, &out);
            if ((f32)(++lbl_1_bss_16C) >= 260.0f) {
                lbl_1_bss_178 = 0;
                var_r31 = 1;
            }
            break;
    }
    return var_r31;
}

static s32 fn_1_96CC(s32 arg0)
{
    s32 var_r31;
    s16 var_r30;
    HSFOBJECT *obj;
    s16 var_r28;

    var_r31 = 0;
    if (arg0 == 0) {
        var_r28 = lbl_1_bss_140;
    } else {
        var_r28 = lbl_1_bss_120;
    }
    var_r30 = var_r28;
    if (lbl_1_bss_174 == 0) {
        obj = Hu3DModelObjPtrGet(var_r30, lbl_1_data_1C5);
        lbl_1_bss_154[1] = obj->mesh.curr.rot.z;
        lbl_1_bss_154[0] = 0.0f;
        lbl_1_bss_174 = 1;
    } else if (lbl_1_bss_174 == 1) {
        lbl_1_bss_154[0] += 1.5f;
        if (lbl_1_bss_154[0] > 18.0f) {
            lbl_1_bss_154[0] = 18.0f;
            lbl_1_bss_174 = 2;
        }
    } else {
        lbl_1_bss_154[0] -= 1.5f;
        if (lbl_1_bss_154[0] < 0.0f) {
            lbl_1_bss_154[0] = 0.0f;
            lbl_1_bss_174 = 0;
            var_r31 = 1;
        }
    }
    Hu3DMotionForceSet(var_r30, lbl_1_data_1C5, 0x200, lbl_1_bss_154[1] + lbl_1_bss_154[0]);
    return var_r31;
}

// exact (19 Dec mu_07): `x / 2.0f` (MWCC turns it into x * 0.5f with the variable as the first fmuls operand)
static void fn_1_98D0(s32 arg0)
{
    HuVec2f size;
    f32 var_f30;
    void *data;
    s32 i;
    u32 mes;
    HUWIN *win;

    if (lbl_1_bss_60.winId != -1) {
        HuWinExKill(lbl_1_bss_60.winId);
    }
    if (lbl_1_bss_60.sprId != -1) {
        HuWinSprKill(lbl_1_bss_60.winId, lbl_1_bss_60.sprId);
        HuSprAnimKill(lbl_1_bss_60.anim);
    }
    for (i = 0; (u32)(lbl_1_bss_60.insert[i] + 0x10000) != 0xFFFF; i++) {
        HuWinInsertMesSizeGet(lbl_1_bss_60.insert[i], i);
    }
    mes = lbl_1_data_1F4[arg0];
    HuWinMesMaxSizeGet(1, &size, mes);
    var_f30 = arg0 < 41 ? 340.0f : 360.0f;
    lbl_1_bss_60.winId = HuWinExCreateFrame(-10000.0f, var_f30, size.x, size.y, -1, 0);
    if (lbl_1_bss_60.animNum != -1) {
        data = HuDataSelHeapReadNum(lbl_1_bss_60.animNum, HU_MEMNUM_OVL, HEAP_MODEL);
        lbl_1_bss_60.anim = HuSprAnimRead(data);
        lbl_1_bss_60.sprId = HuWinAnimSet(lbl_1_bss_60.winId, lbl_1_bss_60.anim, 0, 48.0f, size.y / 2.0f);
    }
    if (lbl_1_bss_60.noClose == 0) {
        HuWinExOpen(lbl_1_bss_60.winId);
    } else {
        HuWinDispOn(lbl_1_bss_60.winId);
    }
    for (i = 0; (u32)(lbl_1_bss_60.insert[i] + 0x10000) != 0xFFFF; i++) {
        HuWinInsertMesSet(lbl_1_bss_60.winId, lbl_1_bss_60.insert[i], i);
    }
    HuWinMesSpeedSet(lbl_1_bss_60.winId, lbl_1_bss_60.speed);
    HuWinMesSet(lbl_1_bss_60.winId, mes);
    win = &winData[lbl_1_bss_60.winId];
    win->padMask = 1;
    win->disablePlayer = 14;
}

static void fn_1_9C00(void)
{
    if (lbl_1_bss_60.winId != -1) {
        HuWinMesWait(lbl_1_bss_60.winId);
        if (lbl_1_bss_60.noClose == 0) {
            HuWinExClose(lbl_1_bss_60.winId);
        }
        if (lbl_1_bss_60.sprId != -1) {
            HuWinSprKill(lbl_1_bss_60.winId, lbl_1_bss_60.sprId);
            HuSprAnimKill(lbl_1_bss_60.anim);
        }
        HuWinExKill(lbl_1_bss_60.winId);
        fn_1_9CCC(1);
    }
}

static void fn_1_9CCC(s32 arg0)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_60.insert[i] = -1;
    }
    lbl_1_bss_60.winId = -1;
    lbl_1_bss_60.speed = 1;
    lbl_1_bss_60.noClose = 0;
    lbl_1_bss_60.animNum = lbl_1_bss_60.sprId = -1;
    lbl_1_bss_60.anim = NULL;
    if (arg0 == 0) {
        lbl_1_bss_60.unk38 = -1;
    }
}

static void fn_1_9D84(s32 arg0)
{
    s32 i;

    fn_1_98D0(arg0);
    if (lbl_1_bss_60.winId != -1) {
        HuWinMesWait(lbl_1_bss_60.winId);
        if (lbl_1_bss_60.noClose == 0) {
            HuWinExClose(lbl_1_bss_60.winId);
        }
        if (lbl_1_bss_60.sprId != -1) {
            HuWinSprKill(lbl_1_bss_60.winId, lbl_1_bss_60.sprId);
            HuSprAnimKill(lbl_1_bss_60.anim);
        }
        HuWinExKill(lbl_1_bss_60.winId);
        for (i = 0; i < 8; i++) {
            lbl_1_bss_60.insert[i] = -1;
        }
        lbl_1_bss_60.winId = -1;
        lbl_1_bss_60.speed = 1;
        lbl_1_bss_60.noClose = 0;
        lbl_1_bss_60.animNum = lbl_1_bss_60.sprId = -1;
        lbl_1_bss_60.anim = NULL;
    }
}

static s32 fn_1_9EE8(s32 arg0)
{
    HUWIN *win;
    s32 temp_r28;
    s32 var_r27;
    s32 i;
    s32 dir;

    fn_1_98D0(arg0);
    win = &winData[lbl_1_bss_60.winId];
    win->padMask = 1 << GwPlayerConf->padNo;
    if (arg0 == 0x20) {
        var_r27 = 1;
    } else {
        var_r27 = 0;
    }
    temp_r28 = HuWinChoiceGet(lbl_1_bss_60.winId, var_r27);
    if (lbl_1_bss_60.winId != -1) {
        HuWinMesWait(lbl_1_bss_60.winId);
        if (lbl_1_bss_60.noClose == 0) {
            HuWinExClose(lbl_1_bss_60.winId);
        }
        if (lbl_1_bss_60.sprId != -1) {
            HuWinSprKill(lbl_1_bss_60.winId, lbl_1_bss_60.sprId);
            HuSprAnimKill(lbl_1_bss_60.anim);
        }
        HuWinExKill(lbl_1_bss_60.winId);
        for (i = 0; i < 8; i++) {
            lbl_1_bss_60.insert[i] = -1;
        }
        lbl_1_bss_60.winId = -1;
        lbl_1_bss_60.speed = 1;
        lbl_1_bss_60.noClose = 0;
        lbl_1_bss_60.animNum = lbl_1_bss_60.sprId = -1;
        lbl_1_bss_60.anim = NULL;
    }
    if (GwCommon.storyNo != -2 && GwCommon.storyNo < 5 && arg0 != 0x20 && arg0 != 0x23 && arg0 != 0x24 && temp_r28 == 0) {
        if (GwCommon.storyNo == -3) {
            GwCommon.storyNo = 0;
        }
        dir = GwCommon.storyBoardNo[GwCommon.storyNo] == 0 ? 0xCC0000
            : GwCommon.storyBoardNo[GwCommon.storyNo] == 1 ? 0xCE0000
            : GwCommon.storyBoardNo[GwCommon.storyNo] == 2 ? 0xD00000
            : GwCommon.storyBoardNo[GwCommon.storyNo] == 3 ? 0xD20000
            : GwCommon.storyBoardNo[GwCommon.storyNo] == 4 ? 0xD40000
            : GwCommon.storyBoardNo[GwCommon.storyNo] == 5 ? 0xD60000
            : 0xD80000;
        fn_1_19C(dir);
    }
    return temp_r28;
}

static void fn_1_A294(s32 arg0, s32 arg1)
{
    lbl_1_bss_60.insert[0] = lbl_1_data_2CC[arg0];
}

static s32 *fn_1_A2B8(ANIMDATA *arg0, s16 arg1, s32 arg2)
{
    f32 temp_f31;
    s16 temp_r3;
    s32 *work;

    work = HuMemDirectMallocNum(HEAP_HEAP, 12, HU_MEMNUM_OVL);
    temp_r3 = Hu3DParManCreate(arg0, 100, &lbl_1_data_38);
    work[0] = temp_r3;
    Hu3DParManAttrSet(temp_r3, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(temp_r3), 1);
    Hu3DParManRotSet(temp_r3, 90.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(temp_r3), arg1);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(temp_r3), arg2);
    temp_r3 = Hu3DParManCreate(arg0, 100, &lbl_1_data_88);
    work[1] = temp_r3;
    Hu3DParManAttrSet(temp_r3, 0x163);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(temp_r3), 1);
    temp_f31 = frandmod(80) - 40;
    Hu3DParManRotSet(temp_r3, frandmod(40) + 70, 0.0f, temp_f31);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(temp_r3), arg1);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(temp_r3), arg2);
    temp_r3 = Hu3DParManCreate(arg0, 100, &lbl_1_data_D8);
    work[2] = temp_r3;
    Hu3DParManAttrSet(temp_r3, 0x21);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(temp_r3), 1);
    Hu3DParManRotSet(temp_r3, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(temp_r3), arg1);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(temp_r3), arg2);
    return work;
}

static void fn_1_A4F4(s32 *arg0, Vec *arg1)
{
    Hu3DParManPosSet(arg0[0], arg1->x, arg1->y, arg1->z);
    Hu3DParManTimeLimitSet(arg0[0], 2);
    Hu3DParManAttrReset(arg0[0], 1);
    Hu3DParManPosSet(arg0[1], arg1->x, arg1->y, arg1->z);
    Hu3DParManTimeLimitSet(arg0[1], 2);
    Hu3DParManAttrReset(arg0[1], 1);
    Hu3DParManPosSet(arg0[2], arg1->x, arg1->y, arg1->z);
    Hu3DParManTimeLimitSet(arg0[2], 5);
    Hu3DParManAttrReset(arg0[2], 1);
}

static void fn_1_A5D0(s32 *arg0)
{
    Hu3DParManKill(arg0[0]);
    Hu3DParManKill(arg0[1]);
    Hu3DParManKill(arg0[2]);
}

static void fn_1_A6F8(s32 *arg0, Vec *arg1)
{
    Hu3DParManPosSet(arg0[0], arg1->x, arg1->y, arg1->z);
    Hu3DParManTimeLimitSet(arg0[0], 2);
    Hu3DParManAttrReset(arg0[0], 1);
}

static void fn_1_A764(s32 *arg0)
{
    Hu3DParManKill(arg0[0]);
}

#include "REL/m543Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/mg/colman.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include <math.h>
#include <string.h>

// Pointer to the module work struct (lbl_1_bss_12EC), set up by fn_1_3CEC.
static M543Work *lbl_1_bss_15E0;

#define MDL(i) (lbl_1_bss_15E0->models[(i)])

extern MGTIMER *fn_1_1A8C(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
extern void fn_1_239C(void);
extern void fn_1_3CCC(void);
extern void fn_1_391C(s16 arg0, s16 arg1);
extern void fn_1_1B00(MGTIMER *arg0);
extern s32 fn_1_1B2C(MGTIMER *arg0);
extern void fn_1_1B54(MGTIMER *arg0);
extern void fn_1_6770(void);
extern s32 fn_1_69BC(s16 arg0);
extern s32 fn_1_71AC(void);
extern s16 fn_1_86E4(void);
extern s16 fn_1_E144(s16 arg0);
extern s16 fn_1_E340(s16 arg0);
extern s16 fn_1_EF58(s16 arg0);
extern void fn_1_7A74(void);
extern s32 fn_1_1850(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
extern void fn_1_38EC(void);
extern s16 fn_1_91F8(void);
extern void fn_1_A6B0(M543Plr *plr);
extern s32 fn_1_D9E8(s16 arg0);
extern void fn_1_D408(s16 arg0);
extern int fn_1_A308(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
extern void fn_1_A69C(MGACTOR *actor, int param);
s32 fn_1_7394(s16 arg0);
s32 fn_1_7704(s16 arg0);
s16 fn_1_6CF0(s16 arg0);
extern void fn_1_3A5C(s16 arg0, s16 arg1, s16 arg2);
extern void fn_1_91C(s16 arg0);
extern void fn_1_10C4(void);
extern void fn_1_14C4(void);
extern s32 fn_1_1970(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
extern void fn_1_2898(Vec *arg0, s16 arg1);
extern void fn_1_39E4(s16 arg0);
s16 fn_1_7C18(void);

// Board edge table: x0, z0, x1, z1, and two direction flags.
static f32 lbl_1_data_380[0x10][6] = {
    { 230.0f, -554.0f, 554.0f, -230.0f, 1.0f, 1.0f },
    { 554.0f, -230.0f, 554.0f, -150.0f, 1.0f, 0.0f },
    { 554.0f, -150.0f, 754.0f, -150.0f, 0.0f, 1.0f },
    { 754.0f, -150.0f, 754.0f, 150.0f, 1.0f, 0.0f },
    { 754.0f, 150.0f, 554.0f, 150.0f, 0.0f, 1.0f },
    { 554.0f, 150.0f, 554.0f, 230.0f, 1.0f, 0.0f },
    { 554.0f, 230.0f, 230.0f, 554.0f, 1.0f, 1.0f },
    { 230.0f, 554.0f, -230.0f, 554.0f, 0.0f, 1.0f },
    { -230.0f, 554.0f, -554.0f, 230.0f, 1.0f, 1.0f },
    { -554.0f, 230.0f, -554.0f, 150.0f, 1.0f, 0.0f },
    { -554.0f, 150.0f, -754.0f, 150.0f, 0.0f, 1.0f },
    { -754.0f, 150.0f, -754.0f, -150.0f, 1.0f, 0.0f },
    { -754.0f, -150.0f, -554.0f, -150.0f, 0.0f, 1.0f },
    { -554.0f, -150.0f, -554.0f, -230.0f, 1.0f, 0.0f },
    { -554.0f, -230.0f, -230.0f, -554.0f, 1.0f, 1.0f },
    { -230.0f, -554.0f, 230.0f, -554.0f, 0.0f, 1.0f },
};

static f32 lbl_1_data_500[0xC][2] = {
    { 554.0f, -150.0f },
    { 554.0f, 150.0f },
    { -554.0f, 150.0f },
    { -554.0f, -150.0f },
    { 230.0f, -554.0f },
    { 554.0f, -230.0f },
    { 554.0f, 230.0f },
    { 230.0f, 554.0f },
    { -230.0f, 554.0f },
    { -554.0f, 230.0f },
    { -554.0f, -230.0f },
    { -230.0f, -554.0f },
};

// Per-layout lists of cell ids (+0xF), terminated by -1.
static s16 lbl_1_data_560[0xF][0x15] = {
    { 16, 46, 21, 26, 48, 44, 29, 45, 34, 15, 47, 19, 39, 23, 28, 41, -1, 0, 0, 0, 0 },
    { 15, 19, 43, 25, 48, 31, 35, 16, 46, 21, 51, 52, 45, 24, 29, 45, -1, 0, 0, 0, 0 },
    { 17, 21, 51, 27, 52, 48, 44, 29, 33, 16, 20, 43, 39, 23, 28, 41, -1, 0, 0, 0, 0 },
    { 16, 20, 25, 48, 31, 49, 45, 33, 15, 17, 21, 40, 19, 24, 44, -1, 0, 0, 0, 0, 0 },
    { 15, 42, 46, 21, 26, 48, 30, 34, 51, 27, 32, 38, 18, 39, 31, 44, 29, -1, 0, 0, 0 },
    { 17, 21, 51, 27, 52, 31, 35, 15, 19, 39, 23, 40, 44, 48, 29, -1, 0, 0, 0, 0, 0 },
    { 16, 42, 19, 43, 25, 30, 45, 33, 39, 24, 46, 17, 50, 22, 27, 52, 31, 49, -1, 0, 0 },
    { 17, 21, 26, 48, 26, 44, 29, 33, 16, 20, 47, 51, 52, 43, 39, 23, 40, 31, -1, 0, 0 },
    { 15, 19, 39, 23, 40, 29, 45, 34, 43, 47, 26, 42, 46, 50, 48, 31, 49, -1, 0, 0, 0 },
    { 16, 46, 21, 26, 31, 49, 30, 44, 29, 33, 17, 51, 27, 15, 19, 39, 23, -1, 0, 0, 0 },
    { 16, 20, 43, 24, 40, 28, 41, 45, 34, 15, 25, 46, 47, 51, 27, 32, 38, 18, 23, -1, 0 },
    { 17, 50, 22, 27, 52, 31, 49, 30, 25, 43, 24, 29, 33, 15, 16, 51, 32, 39, 40, -1, 0 },
    { 15, 19, 24, 44, 48, 52, 32, 53, 35, 38, 18, 17, 50, 22, 51, 26, 29, 30, -1, 0, 0 },
    { 17, 21, 47, 25, 44, 29, 45, 34, 16, 26, 31, 53, 15, 38, 18, 23, 28, 41, -1, 0, 0 },
    { 15, 17, 38, 18, 23, 28, 41, 29, 44, 48, 52, 32, 53, 49, 34, 16, 20, 21, 51, 24, -1 },
};

static s32 (*lbl_1_data_7F4[2])(s16) = { fn_1_7394, fn_1_7704 };

static s16 lbl_1_data_8A0[2][4] = {
    { 5, -1, 1, -5 },
    { 5, -1, 1, -5 },
};

static s16 lbl_1_data_8B0[2][4] = {
    { 3, 0, 1, 2 },
    { 3, 0, 1, 2 },
};

static f32 lbl_1_data_8FC[25] = {
    0.0f, 0.0f, 0.0f, 0.0f, 913.0f, 0.0f, -1177.0f, 993.0f, 0.0f, -1038.0f, 550.0f, 1000.0f, -3250.0f, 593.0f, 312.0f, -1119.0f, -462.0f, 330.0f, -1100.0f, -1000.0f, 40.0f, -2100.0f, -2500.0f, 0.0f, -3900.0f,
};

void fn_1_3CEC(M543Work *work)
{
    s32 ids[3] = { 0x650010, 0x650011, 0x650012 };
    MGACTOR_PARAM param;
    s16 nb[0x28][4] = {
            { -1, -1, -1, -1 },
            { -1, 56, -1, 15 },
            { 56, 57, -1, 16 },
            { 57, -1, -1, 17 },
            { -1, -1, -1, -1 },
            { -1, 38, -1, 18 },
            { 38, 42, 15, 19 },
            { 42, 46, 16, 20 },
            { 46, 50, 17, 21 },
            { 50, -1, -1, 22 },
            { 36, 39, 18, 23 },
            { 39, 43, 19, 24 },
            { 43, 47, 20, 25 },
            { 47, 51, 21, 26 },
            { 51, 54, 22, 27 },
            { 37, 40, 23, 28 },
            { 40, 44, 24, 29 },
            { 44, 48, 25, 30 },
            { 48, 52, 26, 31 },
            { 52, 55, 27, 32 },
            { -1, 41, 28, -1 },
            { 41, 45, 29, 33 },
            { 45, 49, 30, 34 },
            { 49, 53, 31, 35 },
            { 53, -1, 32, -1 },
            { -1, -1, -1, -1 },
            { -1, 58, 33, -1 },
            { 58, 59, 34, -1 },
            { 59, -1, 35, -1 },
            { -1, -1, -1, -1 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
            { 0, 0, 0, 0 },
    };
    f32 pos[0x1E][2] = {
            { -520.0f, -422.0f },
            { -520.0f, -162.0f },
            { -530.0f, 0.0f },
            { -520.0f, 162.0f },
            { -520.0f, 422.0f },
            { -316.0f, -422.0f },
            { -316.0f, -211.0f },
            { -316.0f, 0.0f },
            { -316.0f, 211.0f },
            { -316.0f, 422.0f },
            { -105.0f, -422.0f },
            { -105.0f, -211.0f },
            { -105.0f, 0.0f },
            { -105.0f, 211.0f },
            { -105.0f, 422.0f },
            { 105.0f, -422.0f },
            { 105.0f, -211.0f },
            { 105.0f, 0.0f },
            { 105.0f, 211.0f },
            { 105.0f, 422.0f },
            { 316.0f, -422.0f },
            { 316.0f, -211.0f },
            { 316.0f, 0.0f },
            { 316.0f, 211.0f },
            { 316.0f, 422.0f },
            { 480.0f, -422.0f },
            { 480.0f, -211.0f },
            { 480.0f, 0.0f },
            { 480.0f, 211.0f },
            { 480.0f, 422.0f },
    };
    s16 i;
    s16 j;
    s16 k;
    s16 rnd;

    memset(&lbl_1_bss_B94, 0, sizeof(lbl_1_bss_B94));
    memset(lbl_1_bss_8DC, 0, sizeof(lbl_1_bss_8DC));
    memset(lbl_1_bss_33C, 0, sizeof(lbl_1_bss_33C));
    memset(lbl_1_bss_1C, 0, sizeof(lbl_1_bss_1C));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_15E0 = work;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_B94.fxPlaying[i] = -1;
    }
    for (i = 0; i < 0x2D; i++) {
        lbl_1_bss_33C[i].active = 1;
    }
    rnd = frandmod(1000);
    for (i = 1; i < rnd; i++) {
        frandmod(i);
    }
    rnd = frandmod(0xF);
    for (i = 0; i < 0x15; i++) {
        if (lbl_1_data_560[rnd][i] == -1) {
            break;
        }
        lbl_1_bss_33C[lbl_1_data_560[rnd][i] - 0xF].active = 0;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_33C[i + 0x29].active = 0;
    }
    for (i = 0; i < 0x28; i++) {
        // ORIGINAL BUG: i runs to 0x28 but pos[] only has 0x1E entries
#ifdef TARGET_PC
        lbl_1_bss_1C[i].pos.x = (i < 0x1E) ? pos[i][0] : 0.0f;
#else
        lbl_1_bss_1C[i].pos.x = pos[i][0];
#endif
        lbl_1_bss_1C[i].pos.y = 100.0f;
#ifdef TARGET_PC
        lbl_1_bss_1C[i].pos.z = (i < 0x1E) ? pos[i][1] : 0.0f;
#else
        lbl_1_bss_1C[i].pos.z = pos[i][1];
#endif
        for (j = 0; j < 4; j++) {
            if (nb[i][j] != -1) {
                lbl_1_bss_1C[i].nb[j] = nb[i][j] - 0xF;
            } else {
                lbl_1_bss_1C[i].nb[j] = -1;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15E0->data[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 0);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        Hu3DModelShadowMapSet(MDL(i).modelId);
        Hu3DModelAttrReset(MDL(i).modelId, 1);
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
    }
    MDL(6).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15E0->data[6], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(MDL(6).modelId, 1);
    Hu3DModelCameraSet(MDL(6).modelId, 1);
    Hu3DModelLayerSet(MDL(6).modelId, 1);
    MDL(6).pos.x = 0.0f;
    MDL(6).pos.y = 0.0f;
    MDL(6).pos.z = 0.0f;
    MDL(6).rot.x = 0.0f;
    MDL(6).rot.y = 0.0f;
    MDL(6).rot.z = 0.0f;
    Hu3DModelAttrReset(MDL(6).modelId, 1);
    Hu3DModelAttrSet(MDL(6).modelId, 0x40000001);
    for (i = 0, j = 0xC; i < 3; i++, j++) {
        MDL(i + 0xC).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15E0->data[j], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i + 0xC).modelId, 1);
        Hu3DModelCameraSet(MDL(i + 0xC).modelId, 1);
        MDL(i + 0xC).pos.x = 0.0f;
        MDL(i + 0xC).pos.y = 0.0f;
        MDL(i + 0xC).pos.z = 0.0f;
        MDL(i + 0xC).rot.x = 0.0f;
        MDL(i + 0xC).rot.y = 0.0f;
        MDL(i + 0xC).rot.z = 0.0f;
    }
    for (i = 8, j = 8; i <= 0xB; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15E0->data[j], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 0);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        if (i != 0xA && i != 0xB) {
            Hu3DModelAttrReset(MDL(i).modelId, 1);
        }
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
    }
    Hu3DModelAttrSet(MDL(8).modelId, 1);
    Hu3DModelAttrSet(MDL(9).modelId, 1);
    for (i = 0, j = 0xF; i < 0x29; i++, j++) {
        MDL(j).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15E0->data[0xF], HU_MEMNUM_OVL, HEAP_MODEL));
        for (k = 0; k < 3; k++) {
            lbl_1_bss_33C[i].mot[k] = Hu3DJointMotion(MDL(j).modelId, HuDataSelHeapReadNum(ids[k], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DModelAttrSet(MDL(j).modelId, 1);
        Hu3DModelCameraSet(MDL(j).modelId, 1);
        Hu3DModelLayerSet(MDL(j).modelId, 0);
        Hu3DModelScaleSet(MDL(j).modelId, 1.154f, 1.0f, 1.0f);
        Hu3DMotionSet(MDL(j).modelId, lbl_1_bss_33C[i].mot[0]);
        Hu3DMotionSpeedSet(MDL(j).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(j).modelId, 0.0f);
        Hu3DModelAttrReset(MDL(j).modelId, 1);
        Hu3DModelAttrReset(MDL(j).modelId, 0x40000001);
        MDL(j).pos.x = 0.0f;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = 0.0f;
        MDL(j).rot.x = 0.0f;
        MDL(j).rot.y = 0.0f;
        MDL(j).rot.z = 0.0f;
    }
    for (i = 0xF; i <= 0x23; i++) {
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = -90.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0, j = 0xF; i < 3; i++, j++) {
        MDL(j).pos.x = -422.0f;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -211.0f + 211.0f * i;
    }
    for (i = 0, j = 0x12; i < 5; i++, j++) {
        MDL(j).pos.x = -211.0f;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -422.0f + 211.0f * i;
    }
    for (i = 0, j = 0x17; i < 5; i++, j++) {
        MDL(j).pos.x = 0.0f;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -422.0f + 211.0f * i;
    }
    for (i = 0, j = 0x1C; i < 5; i++, j++) {
        MDL(j).pos.x = 211.0f;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -422.0f + 211.0f * i;
    }
    for (i = 0, j = 0x21; i < 3; i++, j++) {
        MDL(j).pos.x = 422.0f;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -211.0f + 211.0f * i;
    }
    for (i = 0, j = 0x24; i < 2; i++, j++) {
        MDL(j).pos.x = -105.5f + 211.0f * i;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -527.5f;
    }
    for (i = 0, j = 0x26; i < 4; i++, j++) {
        MDL(j).pos.x = -316.5f + 211.0f * i;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -316.5f;
    }
    for (i = 0, j = 0x2A; i < 4; i++, j++) {
        MDL(j).pos.x = -316.5f + 211.0f * i;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = -105.5f;
    }
    for (i = 0, j = 0x2E; i < 4; i++, j++) {
        MDL(j).pos.x = -316.5f + 211.0f * i;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = 105.5f;
    }
    for (i = 0, j = 0x32; i < 4; i++, j++) {
        MDL(j).pos.x = -316.5f + 211.0f * i;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = 316.5f;
    }
    for (i = 0, j = 0x36; i < 2; i++, j++) {
        MDL(j).pos.x = -105.5f + 211.0f * i;
        MDL(j).pos.y = 100.0f;
        MDL(j).pos.z = 527.5f;
    }
    lbl_1_bss_0.colMdl[0] = MDL(12).modelId;
    lbl_1_bss_0.colMdl[1] = MDL(13).modelId;
    lbl_1_bss_0.colMdl[2] = MDL(14).modelId;
    MgActorColMapInit(lbl_1_bss_0.colMdl, 3, 10);
    param.height = 150.0f;
    param.radius = 35.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0x8000;
    param.narrowHook = fn_1_A308;
    param.correctHookParam = 0;
    param.correctHook = fn_1_A69C;
    lbl_1_bss_0.pl[0] = MgPlayerCreate(lbl_1_bss_15E0->pl[0].plIdx, &param, 1, 1, -0x3F, NULL);
    lbl_1_bss_0.pl[0]->actor->pos.x = -614.0f;
    lbl_1_bss_0.pl[0]->actor->pos.y = 140.0f;
    lbl_1_bss_0.pl[0]->actor->pos.z = -100.0f;
    lbl_1_bss_0.pl[0]->actor->rotY = 90.0f;
    Hu3DModelLayerSet(lbl_1_bss_0.pl[0]->actor->mdlId, 1);
    Hu3DModelShadowSet(lbl_1_bss_0.pl[0]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[0]->actor->mdlId);
    MDL(60).modelId = lbl_1_bss_0.pl[0]->actor->mdlId;
    param.param = 1;
    lbl_1_bss_0.pl[1] = MgPlayerCreate(lbl_1_bss_15E0->pl[1].plIdx, &param, 1, 1, -0x3F, NULL);
    lbl_1_bss_0.pl[1]->actor->pos.x = -614.0f;
    lbl_1_bss_0.pl[1]->actor->pos.y = 140.0f;
    lbl_1_bss_0.pl[1]->actor->pos.z = 100.0f;
    lbl_1_bss_0.pl[1]->actor->rotY = 90.0f;
    Hu3DModelLayerSet(lbl_1_bss_0.pl[1]->actor->mdlId, 1);
    Hu3DModelShadowSet(lbl_1_bss_0.pl[1]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[1]->actor->mdlId);
    MDL(61).modelId = lbl_1_bss_0.pl[1]->actor->mdlId;
    CharModelStepFxSet(lbl_1_bss_15E0->pl[0].charNo, 0);
    CharModelStepFxSet(lbl_1_bss_15E0->pl[1].charNo, 0);
    CharEffectLayerSet(2);
    fn_1_D408(0);
    fn_1_D408(1);
    fn_1_10150();
    fn_1_239C();
    fn_1_6770();
    lbl_1_bss_B94.timer = fn_1_1A8C(0, 0x1E, 0, 292.0f, 64.0f);
}

s32 fn_1_5A6C(M543Work *work)
{
    HU3DMODEL *modelP;
    s32 ret = 1;

    fn_1_3CEC(work);
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    modelP = &Hu3DData[MDL(60).modelId];
    lbl_1_bss_8DC[0].pos = modelP->pos;
    modelP = &Hu3DData[MDL(61).modelId];
    lbl_1_bss_8DC[1].pos = modelP->pos;
    return ret;
}

s32 fn_1_5B78(void)
{
    s32 ret = 0;

    ret = fn_1_86E4();
    fn_1_6770();
    return ret;
}

s32 fn_1_5BB0(void)
{
    s32 ret = 0;

    lbl_1_bss_B94.phase = 0;
    lbl_1_bss_B94.unk2 = 0;
    lbl_1_bss_B94.unk4 = 0;
    lbl_1_bss_B94.unk6 = 0;
    fn_1_6770();
    return ret;
}

s32 fn_1_5C20(void)
{
    Vec pos;
    s16 i;
    s32 plNo;
    s32 ret;
    s16 over;
    s16 timeUp;

    ret = 0;
    over = 0;
    switch (lbl_1_bss_B94.phase) {
        case 0:
            fn_1_1B00(lbl_1_bss_B94.timer);
            lbl_1_bss_B94.phase++;
        case 1:
            timeUp = fn_1_1B2C(lbl_1_bss_B94.timer);
            for (i = 0; i < 2; i++) {
                fn_1_69BC(i);
            }
            if (lbl_1_bss_B94.winner == 0 && timeUp == 0) {
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_8DC[i].unk50 != 0) {
                        if (lbl_1_bss_8DC[i].unk5A == -1) {
                            fn_1_D9E8(i);
                        } else {
                            lbl_1_bss_8DC[i].unk5A--;
                        }
                        if (lbl_1_bss_8DC[i].unk5A == 0) {
                            lbl_1_bss_8DC[i].unk5A = -1;
                            lbl_1_bss_8DC[i].unk5C = 0;
                        }
                    }
                }
            }
            if (lbl_1_bss_B94.winner != 0 || timeUp != 0) {
                lbl_1_bss_8DC[0].unk14 = 1;
                lbl_1_bss_8DC[1].unk14 = 1;
                over = 1;
            }
            if (over != 0 || timeUp != 0) {
                lbl_1_bss_B94.phase++;
            }
            break;
        case 2:
            fn_1_391C(1, 100);
            fn_1_1B54(lbl_1_bss_B94.timer);
            if (lbl_1_bss_B94.winner != 0) {
                MgSeqWinnerSet(lbl_1_bss_15E0->pl[lbl_1_bss_B94.winner & 1].charNo, -1, -1, -1);
                plNo = lbl_1_bss_15E0->pl[lbl_1_bss_B94.winner & 1].plIdx;
                GWMgCoinBonusSet(plNo, 10);
            } else {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            ret = 1;
            break;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_8DC[i].unk50 != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], lbl_1_bss_8DC[i].unk154, lbl_1_bss_8DC[i].unk158, lbl_1_bss_8DC[i].unk150, lbl_1_bss_8DC[i].unk14C);
        }
        if (lbl_1_bss_8DC[i].unk14 != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], 0, 0, 0, 0);
        }
    }
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_8DC[0].oldPos.x = pos.x;
    lbl_1_bss_8DC[0].oldPos.y = pos.y;
    lbl_1_bss_8DC[0].oldPos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_8DC[1].oldPos.x = pos.x;
    lbl_1_bss_8DC[1].oldPos.y = pos.y;
    lbl_1_bss_8DC[1].oldPos.z = pos.z;
    MgActorExec();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_8DC[0].pos.x = pos.x;
    lbl_1_bss_8DC[0].pos.y = pos.y;
    lbl_1_bss_8DC[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_8DC[1].pos.x = pos.x;
    lbl_1_bss_8DC[1].pos.y = pos.y;
    lbl_1_bss_8DC[1].pos.z = pos.z;
    fn_1_A6B0(lbl_1_bss_8DC);
    pos.x = lbl_1_bss_8DC[0].pos.x;
    pos.y = lbl_1_bss_8DC[0].pos.y;
    pos.z = lbl_1_bss_8DC[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
    pos.x = lbl_1_bss_8DC[1].pos.x;
    pos.y = lbl_1_bss_8DC[1].pos.y;
    pos.z = lbl_1_bss_8DC[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
    if (lbl_1_bss_B94.unk22 == 0) {
        lbl_1_bss_8DC[0].unk5C = 0;
        lbl_1_bss_8DC[1].unk5C = 0;
    }
    lbl_1_bss_B94.unk22 = 0;
    fn_1_71AC();
    fn_1_6770();
    return ret;
}

s32 fn_1_623C(void)
{
    s32 ret = 0;

    lbl_1_bss_B94.phase = 0;
    lbl_1_bss_B94.unk2 = 0;
    lbl_1_bss_B94.unk4 = 0;
    lbl_1_bss_B94.unk6 = 0;
    lbl_1_bss_8DC[0].unk2 = 0;
    lbl_1_bss_8DC[1].unk2 = 0;
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    fn_1_71AC();
    fn_1_6770();
    return ret;
}

s32 fn_1_6314(void)
{
    s32 ret = 0;

    ret = fn_1_91F8();
    fn_1_6770();
    return ret;
}

s32 fn_1_634C(void)
{
    M543Anim *animP;
    HU3DMODEL *modelP;
    s32 ret;

    modelP = &Hu3DData[MDL((lbl_1_bss_B94.winner & 1) + 0x3C).modelId];
    ret = 0;
    if (lbl_1_bss_15E0->unk178 == 0) {
        if (lbl_1_bss_B94.winner != 0) {
            animP = &lbl_1_bss_15E0->anim[lbl_1_bss_B94.winner & 1];
            animP->motNo = 5;
            animP->speed = 1.0f;
            animP->time = 0.0f;
            animP->attr = 0;
            animP->attrReset = 0x40000001;
        }
        lbl_1_bss_15E0->unk178 = 1;
        lbl_1_bss_B94.unk24 = modelP->rot.y;
    }
    fn_1_6770();
    CharModelVoicePanSet(lbl_1_bss_15E0->pl[lbl_1_bss_B94.winner & 1].charNo, 0x40);
    return ret;
}

s32 fn_1_64AC(void)
{
    s32 ret = 1;

    fn_1_6770();
    return ret;
}

s32 fn_1_64DC(void)
{
    s32 ret = 1;

    fn_1_3CCC();
    MgActorKill(lbl_1_bss_0.pl[0]->actor);
    MgActorKill(lbl_1_bss_0.pl[1]->actor);
    return ret;
}

void fn_1_6534(void)
{
    HU3DMODEL *modelP0;
    HU3DMODEL *modelP1;
    s16 i;
    s16 pan;
    f32 panF;

    modelP0 = &Hu3DData[MDL(60).modelId];
    modelP1 = &Hu3DData[MDL(61).modelId];
    for (i = 0; i <= 0x37; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    panF = 0.042666666f * modelP0->pos.x;
    pan = 64.0f + panF;
    CharModelVoicePanSet(lbl_1_bss_15E0->pl[0].charNo, pan);
    panF = 0.042666666f * modelP1->pos.x;
    pan = 64.0f + panF;
    CharModelVoicePanSet(lbl_1_bss_15E0->pl[1].charNo, pan);
}

void fn_1_6770(void)
{
    HU3DMODEL *modelP1;
    HU3DMODEL *modelP0;
    s16 i;
    s16 pan;
    f32 panF;

    modelP0 = &Hu3DData[MDL(60).modelId];
    modelP1 = &Hu3DData[MDL(61).modelId];
    for (i = 0; i <= 0x37; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    panF = 0.042666666f * modelP0->pos.x;
    pan = 64.0f + panF;
    CharModelVoicePanSet(lbl_1_bss_15E0->pl[0].charNo, pan);
    panF = 0.042666666f * modelP1->pos.x;
    pan = 64.0f + panF;
    CharModelVoicePanSet(lbl_1_bss_15E0->pl[1].charNo, pan);
    fn_1_91C(0);
    fn_1_10C4();
    fn_1_14C4();
}

s32 fn_1_69BC(s16 arg0)
{
    M543Anim *animP;
    s32 ret;
    s16 pan;
    f32 panF;
    s16 res = 0;

    animP = &lbl_1_bss_15E0->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_8DC[arg0].phase) {
        case 0:
            if (lbl_1_bss_8DC[arg0].unk18 != 0) {
                omVibrate(lbl_1_bss_15E0->pl[arg0].plIdx, 0x14, 0xC, 0);
                panF = 0.042666666f * MDL(arg0 + 0x3C).pos.x;
                pan = 64.0f + panF;
                fn_1_3A5C(1, 0x7E, pan);
                lbl_1_bss_8DC[arg0].unk14 = 1;
                lbl_1_bss_8DC[arg0].phase++;
            }
            break;
        case 1:
            if (lbl_1_bss_0.pl[arg0]->mode == 0) {
                lbl_1_bss_8DC[arg0].phase++;
            }
            break;
        case 2:
            MgPlayerPauseOn(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_8DC[arg0].phase++;
            break;
        case 3:
            res = fn_1_6CF0(arg0);
        if (res != 0) {
                lbl_1_bss_8DC[arg0].unk18 = 0;
                lbl_1_bss_8DC[arg0].phase++;
            }
            break;
        case 4:
            MgPlayerPauseOff(lbl_1_bss_0.pl[arg0], &lbl_1_bss_8DC[arg0].pos);
            lbl_1_bss_8DC[arg0].unk16 = 0;
            lbl_1_bss_8DC[arg0].phase++;
            break;
        case 5:
            lbl_1_bss_8DC[arg0].unk14 = 0;
            lbl_1_bss_8DC[arg0].phase = 0;
            break;
        case 6:
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_6CF0(s16 arg0)
{
    Vec pos;
    HU3DMODEL *modelP;
    M543Anim *animP;
    s32 hit;
    s16 ret;

    modelP = &Hu3DData[MDL(arg0 + 0x3C).modelId];
    animP = &lbl_1_bss_15E0->anim[arg0];
    ret = 0;
    hit = 0;
    switch (lbl_1_bss_8DC[arg0].unk2) {
        case 0:
            animP->motNo = 2;
            animP->speed = 1.0f;
            animP->time = 0.0f;
            animP->attr = 0;
            animP->attrReset = 0x40000001;
            lbl_1_bss_8DC[arg0].unk1A = 0;
            lbl_1_bss_8DC[arg0].unk2++;
            break;
        case 1:
            hit += fn_1_1970(&lbl_1_bss_8DC[arg0].pos.x, 42.0f, lbl_1_bss_8DC[arg0].limA.x, lbl_1_bss_8DC[arg0].limB.x);
            hit += fn_1_1970(&lbl_1_bss_8DC[arg0].pos.z, 42.0f, lbl_1_bss_8DC[arg0].limA.z, lbl_1_bss_8DC[arg0].limB.z);
            lbl_1_bss_8DC[arg0].unk1A++;
            pos.x = lbl_1_bss_8DC[arg0].pos.x;
            pos.y = lbl_1_bss_8DC[arg0].pos.y;
            pos.z = lbl_1_bss_8DC[arg0].pos.z;
            MgActorPosUpdate(lbl_1_bss_0.pl[arg0]->actor, &pos);
            if (animP->endFlag != 0 || (s16) hit == 0 || lbl_1_bss_8DC[arg0].unk1A >= 0x2A) {
                animP->shiftState = 1;
                animP->shiftMot = 3;
                animP->shiftSpeed = 0.0f;
                animP->shiftLen = 8.0f;
                animP->shiftAttr = 0x40000001;
                animP->attrReset = 0;
                lbl_1_bss_8DC[arg0].unk1A = 0;
                lbl_1_bss_8DC[arg0].unk34 = 1;
                lbl_1_bss_8DC[arg0].unk2++;
            }
            break;
        case 2:
            if (lbl_1_bss_8DC[arg0].unk1A++ >= 0x19) {
                animP->shiftState = 1;
                animP->shiftMot = 4;
                animP->shiftSpeed = 0.0f;
                animP->shiftLen = 8.0f;
                animP->shiftAttr = 0;
                animP->attrReset = 0x40000001;
                lbl_1_bss_8DC[arg0].unk34 = 0;
                lbl_1_bss_8DC[arg0].unk2++;
            }
            break;
        case 3:
            if (animP->endFlag != 0) {
                animP->motNo = 0;
                animP->speed = 1.0f;
                animP->time = 0.0f;
                animP->attr = 0x40000001;
                animP->attrReset = 0;
                lbl_1_bss_8DC[arg0].unk2 = 0;
                ret = 1;
            }
            break;
    }
    modelP->pos.x = lbl_1_bss_8DC[arg0].pos.x;
    modelP->pos.z = lbl_1_bss_8DC[arg0].pos.z;
    return ret;
}

s32 fn_1_71AC(void)
{
    s16 i;
    s32 ret = 0;

    for (i = 0; i < 0x29; i++) {
        if (lbl_1_bss_33C[i].active != 0) {
            switch (lbl_1_bss_33C[i].unk4) {
                case 0:
                    lbl_1_bss_33C[i].unk6 = lbl_1_bss_33C[i].unk8 = 1;
                    lbl_1_bss_33C[i].unkA = 2;
                    lbl_1_bss_33C[i].unkE = 0;
                    lbl_1_bss_33C[i].unk4++;
                case 1:
                    if (lbl_1_bss_33C[i].unk6 != lbl_1_bss_33C[i].unk8) {
                        lbl_1_bss_33C[i].unkA = 0;
                    }
                    lbl_1_bss_33C[i].unk8 = lbl_1_bss_33C[i].unk6;
                    lbl_1_data_7F4[lbl_1_bss_33C[i].unk6](i);
                    break;
            }
        }
    }
    return ret;
}

s32 fn_1_7394(s16 arg0)
{
    Vec pos;
    s16 idx;
    s32 ret;

    ret = 0;
    idx = arg0 + 0xF;
    switch (lbl_1_bss_33C[arg0].unkA) {
        case 0:
            Hu3DMotionSet(MDL(idx).modelId, lbl_1_bss_33C[arg0].mot[0]);
            Hu3DMotionSpeedSet(MDL(idx).modelId, 1.0f);
            lbl_1_bss_33C[arg0].time = 0.0f;
            Hu3DMotionTimeSet(MDL(idx).modelId, lbl_1_bss_33C[arg0].time);
            Hu3DModelAttrReset(MDL(idx).modelId, 0x40000001);
            pos.x = MDL(idx).pos.x;
            pos.y = 100.0f;
            pos.z = MDL(idx).pos.z;
            if (arg0 < 0x15) {
                fn_1_2898(&pos, 1);
            } else {
                fn_1_2898(&pos, 0);
            }
            lbl_1_bss_33C[arg0].unkA++;
        case 1:
            lbl_1_bss_33C[arg0].time = Hu3DMotionTimeGet(MDL(idx).modelId);
            if (Hu3DMotionEndCheck(MDL(idx).modelId) != 0) {
                Hu3DMotionSet(MDL(idx).modelId, lbl_1_bss_33C[arg0].mot[2]);
                Hu3DModelAttrSet(MDL(idx).modelId, 0x40000001);
                Hu3DMotionSpeedSet(MDL(idx).modelId, 1.0f);
                Hu3DMotionTimeSet(MDL(idx).modelId, 0.0f);
                lbl_1_bss_33C[arg0].time = 0.0f;
                lbl_1_bss_33C[arg0].unkA++;
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_7704(s16 arg0)
{
    Vec pos;
    s16 idx;
    s32 ret;

    ret = 0;
    idx = arg0 + 0xF;
    switch (lbl_1_bss_33C[arg0].unkA) {
        case 0:
            Hu3DMotionSet(MDL(idx).modelId, lbl_1_bss_33C[arg0].mot[1]);
            Hu3DMotionSpeedSet(MDL(idx).modelId, 1.0f);
            lbl_1_bss_33C[arg0].time = 0.0f;
            Hu3DMotionTimeSet(MDL(idx).modelId, lbl_1_bss_33C[arg0].time);
            Hu3DModelAttrReset(MDL(idx).modelId, 0x40000001);
            pos.x = MDL(idx).pos.x;
            pos.y = 100.0f;
            pos.z = MDL(idx).pos.z;
            if (arg0 < 0x15) {
                fn_1_2898(&pos, 1);
            } else {
                fn_1_2898(&pos, 0);
            }
            lbl_1_bss_33C[arg0].unkA++;
        case 1:
            lbl_1_bss_33C[arg0].time = Hu3DMotionTimeGet(MDL(idx).modelId);
            if (Hu3DMotionEndCheck(MDL(idx).modelId) != 0) {
                Hu3DMotionSet(MDL(idx).modelId, lbl_1_bss_33C[arg0].mot[0]);
                Hu3DMotionSpeedSet(MDL(idx).modelId, 0.0f);
                Hu3DMotionTimeSet(MDL(idx).modelId, 0.0f);
                Hu3DModelAttrReset(MDL(idx).modelId, 0x40000001);
                lbl_1_bss_33C[arg0].time = 0.0f;
                lbl_1_bss_33C[arg0].unkA++;
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_7A74(void)
{
    s16 unusedA = 0;
    s16 unused8 = 0;
    f32 offs[4][2] = { { 8.0f, 0.0f }, { -8.0f, 0.0f }, { 0.0f, 8.0f }, { 0.0f, -8.0f } };

    switch (lbl_1_bss_B94.unkC) {
        case 0:
            lbl_1_bss_B94.unk14 = 0.0f;
            lbl_1_bss_B94.unk1C = 0.0f;
            lbl_1_bss_B94.unk10 = 0;
            lbl_1_bss_B94.unkC++;
            return;
        case 1:
            lbl_1_bss_18->target.x += offs[lbl_1_bss_B94.unkE][0];
            lbl_1_bss_18->target.z += offs[lbl_1_bss_B94.unkE][1];
            if (++lbl_1_bss_B94.unk10 >= 2) {
                if (++lbl_1_bss_B94.unkE >= 4) {
                    lbl_1_bss_B94.unkE = 0;
                }
                lbl_1_bss_B94.unkC = 0;
            }
            return;
    }
}

s16 fn_1_7C18(void)
{
    s16 ret = 0;
    s16 rows[9][7] = {
        { 18, 19, 20, -1, 0, 0, 0 },
        { 26, 30, 34, 38, -1, 0, 0 },
        { 13, 14, 15, 16, 17, -1, 0 },
        { 22, 25, 29, 33, 37, 40, -1 },
        { 8, 9, 10, 11, 12, -1, 0 },
        { 21, 24, 28, 32, 36, 39, -1 },
        { 3, 4, 5, 6, 7, -1, 0 },
        { 23, 27, 31, 35, -1, 0, 0 },
        { 0, 1, 2, -1, 0, 0, 0 },
    };
    s16 vib[9] = { 15, 15, 15, 15, 15, 15, 15, 18, 25 };
    s16 i;
    s32 done;

    if (lbl_1_bss_B94.unkA++ > 0x19) {
        lbl_1_bss_B94.unkA = 0;
        if (lbl_1_bss_B94.unk8 < 9) {
            for (i = 0;; i++) {
                if (rows[lbl_1_bss_B94.unk8][i] == -1) {
                    break;
                }
                lbl_1_bss_33C[rows[lbl_1_bss_B94.unk8][i]].unk2 = 1;
            }
            fn_1_39E4(3);
            switch (lbl_1_bss_B94.unk8) {
                case 0:
                case 1:
                case 2:
                    omVibrate(lbl_1_bss_15E0->pl[0].plIdx, vib[lbl_1_bss_B94.unk8], 6, 6);
                    omVibrate(lbl_1_bss_15E0->pl[1].plIdx, vib[lbl_1_bss_B94.unk8], 6, 6);
                    break;
                case 3:
                case 4:
                case 5:
                    omVibrate(lbl_1_bss_15E0->pl[0].plIdx, vib[lbl_1_bss_B94.unk8], 4, 2);
                    omVibrate(lbl_1_bss_15E0->pl[1].plIdx, vib[lbl_1_bss_B94.unk8], 4, 2);
                    break;
                case 6:
                case 7:
                case 8:
                    omVibrate(lbl_1_bss_15E0->pl[0].plIdx, vib[lbl_1_bss_B94.unk8], 0xC, 0);
                    omVibrate(lbl_1_bss_15E0->pl[1].plIdx, vib[lbl_1_bss_B94.unk8], 0xC, 0);
                    break;
            }
        }
        if (++lbl_1_bss_B94.unk8 >= 9) {
            ret = 1;
        }
    }
    for (i = 0; i < 0x29; i++) {
        if (lbl_1_bss_33C[i].unk2 != 0) {
            done = 0;
            switch (lbl_1_bss_33C[i].unkC) {
                case 0:
                    lbl_1_bss_33C[i].unkC++;
                case 1:
                    done += fn_1_7394(i);
                    if ((s16) done != 0) {
                        lbl_1_bss_33C[i].unkA = 0;
                        lbl_1_bss_33C[i].unkC++;
                    }
                    break;
                case 2:
                    done += fn_1_7704(i);
                    if ((s16) done != 0) {
                        lbl_1_bss_33C[i].unk2 = 0;
                        lbl_1_bss_33C[i].unkA = 0;
                        lbl_1_bss_33C[i].unkC = 0;
                    }
                    break;
            }
        }
    }
    return ret;
}

s16 fn_1_86E4(void)
{
    s32 res = 0;
    f32 spd;
    s16 i;
    s16 j;
    s16 ret;

    ret = 0;
    switch (lbl_1_bss_B94.phase) {
        case 0:
            fn_1_38EC();
            lbl_1_bss_B94.phase++;
        case 1:
            if (lbl_1_bss_B94.unk6++ > 0x3C) {
                fn_1_39E4(2);
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 2:
            fn_1_7A74();
            if (lbl_1_bss_B94.unk6++ > 0x1E) {
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 3:
            fn_1_7A74();
            fn_1_7C18();
            if (lbl_1_bss_B94.unk6++ > 0x23) {
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 4:
            fn_1_7A74();
            spd = 250.0f;
            fn_1_1850(&lbl_1_bss_18->target.x, spd, 500.0f, -654.0f);
            if (fn_1_7C18() != 0) {
                lbl_1_bss_B94.phase++;
            }
            break;
        case 5:
            fn_1_7A74();
            spd = 250.0f;
            res = fn_1_1850(&lbl_1_bss_18->target.x, spd, 500.0f, -654.0f);
            fn_1_7C18();
            if (lbl_1_bss_B94.unk6++ > 0x23 && (s16) res == 0) {
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 6:
            if (lbl_1_bss_B94.unk6++ > 0x3C) {
                lbl_1_bss_B94.unk14 = lbl_1_bss_18->target.x;
                lbl_1_bss_B94.unk1C = lbl_1_bss_18->target.z;
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 7:
            spd = 30.0f;
            res = fn_1_1850(&lbl_1_bss_18->target.x, spd, lbl_1_bss_B94.unk14, lbl_1_data_1D8[1].target.x);
            res += fn_1_1850(&lbl_1_bss_18->target.z, spd, lbl_1_bss_B94.unk1C, lbl_1_data_1D8[1].target.z);
            res += fn_1_1850(&lbl_1_bss_18->rot.x, spd, lbl_1_data_1D8[0].rot.x, lbl_1_data_1D8[1].rot.x);
            res += fn_1_1850(&lbl_1_bss_18->zoom, spd, lbl_1_data_1D8[0].zoom, lbl_1_data_1D8[1].zoom);
            if ((s16) res == 0) {
                for (i = 0, j = 0xF; i < 0x2D; i++, j++) {
                    if (lbl_1_bss_33C[i].active == 0) {
                        MDL(j).pos.y = 0.0f;
                    }
                }
                lbl_1_bss_B94.phase++;
            }
            break;
        case 8:
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_91F8(void)
{
    HU3DMODEL *modelP = &Hu3DData[MDL((lbl_1_bss_B94.winner & 1) + 0x3C).modelId];
    M543Anim *animP = &lbl_1_bss_15E0->anim[lbl_1_bss_B94.winner & 1];
    s16 ret = 0;
    s32 res = 0;
    M543Anim *animP2;
    s16 rows[5][12] = {
        { 18, 19, 20, 26, 30, 34, 38, -1, 0, 0, 0, 0 },
        { 13, 14, 15, 16, 17, 22, 25, 29, 33, 37, 40, -1 },
        { 8, 9, 10, 11, 12, 21, 24, 28, 32, 36, 39, -1 },
        { 3, 4, 5, 6, 7, 23, 27, 31, 35, -1, 0, 0 },
        { 0, 1, 2, -1, 0, 0, 0, 0, 0, 0, 0, 0 },
    };
    s16 xs[5] = { 316, 105, -105, -316, -480 };
    s16 i;
    s16 done;
    s16 cnt;
    s16 cnt2;
    s16 c;
    f32 spd;
    s16 pan;
    f32 panF;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 w;

    switch (lbl_1_bss_B94.phase) {
        case 0:
            if (lbl_1_bss_B94.unk6++ > 0x1E) {
                for (i = 0; i < 0x29; i++) {
                    lbl_1_bss_33C[i].unkA = 0;
                }
                omVibrate(lbl_1_bss_15E0->pl[0].plIdx, 0x1E, 0xC, 0);
                omVibrate(lbl_1_bss_15E0->pl[1].plIdx, 0x1E, 0xC, 0);
                panF = 0.042666666f * xs[0];
                pan = 64.0f + panF;
                fn_1_3A5C(3, 0x7E, pan);
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.unk8 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 1:
            i = 0;
            cnt = 0;
            done = 0;
            do {
                if (lbl_1_bss_33C[rows[lbl_1_bss_B94.unk8][i]].active != 0 && lbl_1_bss_33C[rows[lbl_1_bss_B94.unk8][i]].unk6 == 1) {
                    c = rows[lbl_1_bss_B94.unk8][i];
                    done += fn_1_7394(c);
                    cnt++;
                }
                i++;
            } while (rows[lbl_1_bss_B94.unk8][i] != -1);
            if (done == cnt) {
                if (++lbl_1_bss_B94.unk8 >= 5) {
                    lbl_1_bss_B94.unkA = 0;
                    lbl_1_bss_B94.phase++;
                } else {
                    i = 0;
                    cnt2 = 0;
                    do {
                        if (lbl_1_bss_33C[rows[lbl_1_bss_B94.unk8][i]].active != 0 && lbl_1_bss_33C[rows[lbl_1_bss_B94.unk8][i]].unk6 == 1) {
                            cnt2++;
                        }
                        i++;
                    } while (rows[lbl_1_bss_B94.unk8][i] != -1);
                    if (cnt2 != 0) {
                        omVibrate(lbl_1_bss_15E0->pl[0].plIdx, 0x1E, 0xC, 0);
                        omVibrate(lbl_1_bss_15E0->pl[1].plIdx, 0x1E, 0xC, 0);
                        panF = 0.042666666f * xs[lbl_1_bss_B94.unk8];
                        pan = 64.0f + panF;
                        fn_1_3A5C(3, 0x7E, pan);
                    }
                }
            }
            break;
        case 2:
            if (lbl_1_bss_B94.unk6++ > 0x5A) {
                lbl_1_bss_B94.unk6 = 0;
                lbl_1_bss_B94.phase++;
            }
            break;
        case 3:
            if (lbl_1_bss_B94.winner == 0) {
                lbl_1_bss_B94.phase = 5;
            } else {
                lbl_1_bss_B94.phase = 4;
            }
            break;
        case 4:
            spd = 30.0f;
            res += fn_1_1850(&lbl_1_bss_18->target.x, spd, lbl_1_data_1D8[1].target.x, modelP->pos.x);
            res += fn_1_1850(&lbl_1_bss_18->target.y, spd, lbl_1_data_1D8[1].target.y, 70.0f + modelP->pos.y);
            res += fn_1_1850(&lbl_1_bss_18->target.z, spd, lbl_1_data_1D8[1].target.z, modelP->pos.z);
            res += fn_1_1850(&lbl_1_bss_18->rot.x, spd, lbl_1_data_1D8[1].rot.x, -18.0f);
            res += fn_1_1850(&lbl_1_bss_18->zoom, spd, lbl_1_data_1D8[1].zoom, 500.0f);
            if ((s16) res == 0) {
                lbl_1_bss_B94.phase++;
            }
            break;
        case 5:
            ret = 1;
            break;
    }
    if (lbl_1_bss_B94.winner != 0) {
        switch (lbl_1_bss_B94.unk2) {
            case 0:
                lbl_1_bss_B94.unk2++;
                break;
            case 1:
                MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
                MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
                w = lbl_1_bss_B94.winner & 1;
                lbl_1_bss_8DC[w].tgt.x = 654.0f;
                lbl_1_bss_8DC[w].tgt.z = 0.0f;
                lbl_1_bss_8DC[w].unkA0 = 7.0f;
                lbl_1_bss_8DC[w].unk9C = 0.0f;
                dx = 654.0f - modelP->pos.x;
                dz = -modelP->pos.z;
                dist = sqrt(dx * dx + dz * dz);
                fn_1_E144(w);
                MgActorExec();
                if (dist < 20.0f) {
                    lbl_1_bss_B94.unk24 = modelP->rot.y;
                    lbl_1_bss_B94.unk2++;
                }
                break;
            case 2:
                if (fn_1_1850(&modelP->rot.y, 30.0f, lbl_1_bss_B94.unk24, 0.0f) == 0) {
                    animP->shiftState = 1;
                    animP->shiftMot = 0;
                    animP->shiftSpeed = 0.0f;
                    animP->shiftLen = 8.0f;
                    animP->shiftAttr = 0x40000001;
                    animP->attrReset = 0;
                    lbl_1_bss_B94.unk2++;
                }
                break;
            case 3:
                break;
        }
    }
    for (i = 0; i < 2; i++) {
        switch (lbl_1_bss_8DC[i].unk2) {
            case 1:
                break;
            case 0:
                animP2 = &lbl_1_bss_15E0->anim[i];
                if (animP2->motNo == 2 || animP2->motNo == 3 || animP2->motNo == 4) {
                    animP2->shiftState = 1;
                    animP2->shiftMot = 0;
                    animP2->shiftSpeed = 0.0f;
                    animP2->shiftLen = 8.0f;
                    animP2->shiftAttr = 0x40000001;
                    animP2->attrReset = 0;
                }
                lbl_1_bss_8DC[i].unk2++;
                break;
        }
    }
    return ret;
}

void fn_1_A164(void)
{
    if (lbl_1_bss_8DC[0].unk34 == 0) {
        if (lbl_1_bss_8DC[0].unk50 != 0) {
            lbl_1_bss_8DC[0].unk5C++;
        }
        if (lbl_1_bss_8DC[0].unk5C > 0x28) {
            lbl_1_bss_8DC[0].unk5A = 0x50;
            lbl_1_bss_8DC[1].unk5A = -1;
            lbl_1_bss_8DC[1].unk5C = 0;
        }
        if (lbl_1_bss_8DC[0].unk5C > 0xB4) {
            lbl_1_bss_8DC[0].unk5A = -1;
            lbl_1_bss_8DC[0].unk5C = 0;
        }
    } else {
        lbl_1_bss_8DC[0].unk5C = 0;
    }
    if (lbl_1_bss_8DC[1].unk34 == 0) {
        if (lbl_1_bss_8DC[1].unk50 != 0) {
            lbl_1_bss_8DC[1].unk5C++;
        }
        if (lbl_1_bss_8DC[1].unk5C > 0x28) {
            lbl_1_bss_8DC[1].unk5A = 0x50;
            lbl_1_bss_8DC[0].unk5A = -1;
            lbl_1_bss_8DC[0].unk5C = 0;
        }
        if (lbl_1_bss_8DC[1].unk5C > 0xB4) {
            lbl_1_bss_8DC[1].unk5A = -1;
            lbl_1_bss_8DC[1].unk5C = 0;
        }
    } else {
        lbl_1_bss_8DC[1].unk5C = 0;
    }
    lbl_1_bss_B94.unk22 = 1;
}

int fn_1_A308(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 ret = 0;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 sq;

    switch (b->type) {
        case 0:
            if (a->paramB == 0) {
                dx = lbl_1_bss_8DC[0].pos.x - lbl_1_bss_8DC[1].pos.x;
                dz = lbl_1_bss_8DC[0].pos.z - lbl_1_bss_8DC[1].pos.z;
                sq = dx * dx + dz * dz;
                dist = sqrt(sq);
                if (lbl_1_bss_8DC[0].unk34 == 0) {
                    if (lbl_1_bss_8DC[0].unk50 != 0) {
                        lbl_1_bss_8DC[0].unk5C++;
                    }
                    if (lbl_1_bss_8DC[0].unk5C > 0x28) {
                        lbl_1_bss_8DC[0].unk5A = 0x50;
                        lbl_1_bss_8DC[1].unk5A = -1;
                        lbl_1_bss_8DC[1].unk5C = 0;
                    }
                    if (lbl_1_bss_8DC[0].unk5C > 0xB4) {
                        lbl_1_bss_8DC[0].unk5A = -1;
                        lbl_1_bss_8DC[0].unk5C = 0;
                    }
                } else {
                    lbl_1_bss_8DC[0].unk5C = 0;
                }
                if (lbl_1_bss_8DC[1].unk34 == 0) {
                    if (lbl_1_bss_8DC[1].unk50 != 0) {
                        lbl_1_bss_8DC[1].unk5C++;
                    }
                    if (lbl_1_bss_8DC[1].unk5C > 0x28) {
                        lbl_1_bss_8DC[1].unk5A = 0x50;
                        lbl_1_bss_8DC[0].unk5A = -1;
                        lbl_1_bss_8DC[0].unk5C = 0;
                    }
                    if (lbl_1_bss_8DC[1].unk5C > 0xB4) {
                        lbl_1_bss_8DC[1].unk5A = -1;
                        lbl_1_bss_8DC[1].unk5C = 0;
                    }
                } else {
                    lbl_1_bss_8DC[1].unk5C = 0;
                }
                lbl_1_bss_B94.unk22 = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
    }
    return 0;
}

void fn_1_A69C(MGACTOR *actor, int arg)
{
    s32 v = actor->param;
}

// VARS OK: register-pressure artifact. The original spills the quotient used twice (the scale) to a stack slot and
// keeps the centre values in f18/f19; ours keeps the quotient in f19 and spills a centre value. Same variables.
void fn_1_A6B0(M543Plr *plr)
{
    f32 segs[4][4];
    f32 dirs[4][2];
    s16 order[4];
    f32 pushX[2];
    f32 pushZ[2];
    f32 tt;
    f32 vx;
    f32 vz;
    f32 scl;
    f32 lim;
    f32 xmin;
    f32 zmin;
    f32 xmax;
    f32 zmax;
    f32 panF;
    f32 cz;
    s16 ret;
    f32 rad;
    f32 len;
    f32 ang;
    f32 sign;
    f32 cx;
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;
    s16 i;
    s16 j;
    s16 idx;
    s16 k;
    s16 n;
    s16 hit;
    s16 flag;
    s16 edge = 0;
    s16 corner = 0;
    s32 pan;

    ret = 0;
    rad = 25.0f;
    for (i = 0; i < 2; i++) {
        pushX[i] = 0.0f;
        pushZ[i] = 0.0f;
    }
    lim = 40.0f + rad;
    for (j = 0, k = 0xF; j < 0x29; j++, k++) {
        if (lbl_1_bss_33C[j].active == 0) {
            continue;
        }
        if (k < 0x24) {
            xmin = MDL(k).pos.x - 25.0f;
            zmin = MDL(k).pos.z - 80.5f;
            xmax = 25.0f + MDL(k).pos.x;
            zmax = 80.5f + MDL(k).pos.z;
            vx = 1.0f;
            vz = 0.0f;
        } else {
            xmin = MDL(k).pos.x - 80.5f;
            zmin = MDL(k).pos.z - 25.0f;
            xmax = 80.5f + MDL(k).pos.x;
            zmax = 25.0f + MDL(k).pos.z;
            vx = 0.0f;
            vz = 1.0f;
        }
        for (i = 0, hit = 0; i < 2; i++) {
            vx = 1.0f;
            vz = 1.0f;
            if (lbl_1_bss_8DC[i].pos.x + lim * vx >= xmin
                && lbl_1_bss_8DC[i].pos.x - lim * vx <= xmax
                && lbl_1_bss_8DC[i].pos.z + lim * vz >= zmin
                && lbl_1_bss_8DC[i].pos.z - lim * vz <= zmax) {
                hit = 1;
                lbl_1_bss_33C[j].unk10 = i;
                if (lbl_1_bss_8DC[i].pos.x + rad * vx >= xmin
                    && lbl_1_bss_8DC[i].pos.x - rad * vx <= xmax
                    && lbl_1_bss_8DC[i].pos.z + rad * vz >= zmin
                    && lbl_1_bss_8DC[i].pos.z - rad * vz <= zmax) {
                    lbl_1_bss_8DC[i].unk18 = 1;
                    lbl_1_bss_8DC[i].unk16 = 1;
                    segs[0][0] = xmin;
                    segs[0][1] = zmin;
                    segs[0][2] = xmax;
                    segs[0][3] = zmin;
                    segs[1][0] = xmax;
                    segs[1][1] = zmin;
                    segs[1][2] = xmax;
                    segs[1][3] = zmax;
                    segs[2][0] = xmax;
                    segs[2][1] = zmax;
                    segs[2][2] = xmin;
                    segs[2][3] = zmax;
                    segs[3][0] = xmin;
                    segs[3][1] = zmax;
                    segs[3][2] = xmin;
                    segs[3][3] = zmin;
                    dirs[0][0] = 1.0f;
                    dirs[0][1] = 1.0f;
                    dirs[1][0] = 1.0f;
                    dirs[1][1] = 1.0f;
                    dirs[2][0] = 1.0f;
                    dirs[2][1] = 1.0f;
                    dirs[3][0] = 1.0f;
                    dirs[3][1] = 1.0f;
                    sign = 1.0f;
                    ang = lbl_1_bss_0.pl[i]->actor->rotY;
                    if (ang <= 45.0f && ang > -45.0f) {
                        order[0] = 0;
                        order[3] = 2;
                        if (ang <= 45.0f && ang > 0.0f) {
                            order[1] = 3;
                            order[2] = 1;
                        }
                        if (ang <= 0.0f && ang > -45.0f) {
                            order[1] = 1;
                            order[2] = 3;
                        }
                    }
                    if (ang <= 135.0f && ang > 45.0f) {
                        order[0] = 3;
                        order[3] = 1;
                        if (ang <= 135.0f && ang > 90.0f) {
                            order[1] = 2;
                            order[2] = 0;
                        }
                        if (ang <= 90.0f && ang > 45.0f) {
                            order[1] = 0;
                            order[2] = 2;
                        }
                    }
                    if (ang <= -45.0f && ang > -135.0f) {
                        order[0] = 1;
                        order[3] = 3;
                        if (ang <= -45.0f && ang > -90.0f) {
                            order[1] = 0;
                            order[2] = 2;
                        }
                        if (ang <= -90.0f && ang > -135.0f) {
                            order[1] = 2;
                            order[2] = 0;
                        }
                    }
                    if (ang <= -135.0f || ang > 135.0f) {
                        order[0] = 2;
                        order[3] = 0;
                        if (ang <= -135.0f) {
                            order[1] = 1;
                            order[2] = 3;
                        }
                        if (ang > 135.0f) {
                            order[1] = 3;
                            order[2] = 1;
                        }
                    }
                    for (n = 0, flag = 0; n < 4; n++) {
                        idx = order[n];
                        if (lbl_1_bss_8DC[i].pos.x + rad * dirs[idx][0] >= xmin
                            && lbl_1_bss_8DC[i].pos.x - rad * dirs[idx][0] <= xmax
                            && lbl_1_bss_8DC[i].pos.z + rad * dirs[idx][1] >= zmin
                            && lbl_1_bss_8DC[i].pos.z - rad * dirs[idx][1] <= zmax) {
                            dx = segs[idx][0] - segs[idx][2];
                            dz = segs[idx][1] - segs[idx][3];
                            vx = dx * dx + dz * dz;
                            vz = -1.0f * (dx * (segs[idx][0] - lbl_1_bss_8DC[i].pos.x) + dz * (segs[idx][1] - lbl_1_bss_8DC[i].pos.z));
                            tt = vz / vx;
                            px = dx * tt + segs[idx][0];
                            pz = dz * tt + segs[idx][1];
                            dx = lbl_1_bss_8DC[i].pos.x - px;
                            dz = lbl_1_bss_8DC[i].pos.z - pz;
                            len = sqrt(dx * dx + dz * dz);
                            if (len < rad) {
                                if (len <= 1.0f) {
                                    len = 1.0f;
                                }
                                scl = (1.0f + rad) / len;
                                lbl_1_bss_8DC[i].pos.x = px + sign * (dx * scl);
                                lbl_1_bss_8DC[i].pos.z = pz + sign * (dz * scl);
                                if (flag == 0) {
                                    switch (idx) {
                                        case 0:
                                            pushZ[i] = -1.0f;
                                            break;
                                        case 1:
                                            pushX[i] = 1.0f;
                                            break;
                                        case 2:
                                            pushZ[i] = 1.0f;
                                            break;
                                        case 3:
                                            pushX[i] = -1.0f;
                                            break;
                                    }
                                    flag = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (hit != 0 && lbl_1_bss_33C[j].unkA == 2) {
            lbl_1_bss_33C[j].unk6 = 0;
            if (lbl_1_bss_33C[j].unk6 != lbl_1_bss_33C[j].unk8) {
                omVibrate(lbl_1_bss_15E0->pl[lbl_1_bss_33C[j].unk10].plIdx, 10, 4, 2);
                lbl_1_bss_8DC[0].hitCell[j] = 1;
                lbl_1_bss_8DC[1].hitCell[j] = 1;
                panF = 0.042666666f * MDL(k).pos.x;
                pan = 64.0f + panF;
                fn_1_3A5C(0, 0x7E, pan);
            }
        } else if (lbl_1_bss_33C[j].unkA == 2) {
            lbl_1_bss_33C[j].unk6 = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (pushX[i] != 0.0f || pushZ[i] != 0.0f) {
            lbl_1_bss_8DC[i].limA = lbl_1_bss_8DC[i].pos;
            lbl_1_bss_8DC[i].limB = lbl_1_bss_8DC[i].pos;
            if (pushX[i] != 0.0f) {
                lbl_1_bss_8DC[i].limB.x = lbl_1_bss_8DC[i].pos.x + 30.0f * pushX[i];
            }
            if (pushZ[i] != 0.0f) {
                lbl_1_bss_8DC[i].limB.z = lbl_1_bss_8DC[i].pos.z + 30.0f * pushZ[i];
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_8DC[i ^ 1].unk16 != 0) {
            dx = lbl_1_bss_8DC[i ^ 1].pos.x - lbl_1_bss_8DC[i].pos.x;
            dz = lbl_1_bss_8DC[i ^ 1].pos.z - lbl_1_bss_8DC[i].pos.z;
            len = sqrt(dx * dx + dz * dz);
            if (len < 70.0f) {
                if (len <= 1.0f) {
                    len = 1.0f;
                }
                scl = 70.0f / len;
                lbl_1_bss_8DC[i].pos.x = lbl_1_bss_8DC[i ^ 1].pos.x - dx * scl;
                lbl_1_bss_8DC[i].pos.z = lbl_1_bss_8DC[i ^ 1].pos.z - dz * scl;
                fn_1_A164();
            }
        }
        for (j = 0; j < 4; j++) {
            dx = lbl_1_data_500[j][0] - lbl_1_bss_8DC[i].pos.x;
            dz = lbl_1_data_500[j][1] - lbl_1_bss_8DC[i].pos.z;
            len = sqrt(dx * dx + dz * dz);
            if (len < 1.0f + rad) {
                if (len <= 1.0f) {
                    len = 1.0f;
                }
                scl = (1.0f + rad) / len;
                lbl_1_bss_8DC[i].pos.x = lbl_1_data_500[j][0] - dx * scl;
                lbl_1_bss_8DC[i].pos.z = lbl_1_data_500[j][1] - dz * scl;
                corner = 1;
            }
        }
        dx = lbl_1_bss_8DC[i].pos.x;
        dz = lbl_1_bss_8DC[i].pos.z;
        if (!(-dx + dz > -784.0f && dx < 554.0f && dx + dz < 784.0f && dz < 554.0f && -dx + dz < 784.0f && dx > -554.0f && dx + dz > -784.0f && dz > -554.0f)
            && !(dx > -754.0f && dz > -150.0f && dz < 150.0f)
            && !(dx < 754.0f && dz > -150.0f && dz < 150.0f)) {
            lbl_1_bss_8DC[i].pos.x = lbl_1_bss_8DC[i].oldPos.x;
            lbl_1_bss_8DC[i].pos.z = lbl_1_bss_8DC[i].oldPos.z;
        }
        dx = lbl_1_bss_8DC[i].pos.x;
        dz = lbl_1_bss_8DC[i].pos.z;
        for (j = 0; j < 0x10; j++) {
            if (lbl_1_data_380[j][0] < lbl_1_data_380[j][2]) {
                dx = lbl_1_data_380[j][0];
                px = lbl_1_data_380[j][2];
            } else {
                dx = lbl_1_data_380[j][2];
                px = lbl_1_data_380[j][0];
            }
            if (lbl_1_data_380[j][1] < lbl_1_data_380[j][3]) {
                dz = lbl_1_data_380[j][1];
                pz = lbl_1_data_380[j][3];
            } else {
                dz = lbl_1_data_380[j][3];
                pz = lbl_1_data_380[j][1];
            }
            if (lbl_1_bss_8DC[i].pos.x + rad * lbl_1_data_380[j][4] >= dx
                && lbl_1_bss_8DC[i].pos.x - rad * lbl_1_data_380[j][4] <= px
                && lbl_1_bss_8DC[i].pos.z + rad * lbl_1_data_380[j][5] >= dz
                && lbl_1_bss_8DC[i].pos.z - rad * lbl_1_data_380[j][5] <= pz) {
                dx = lbl_1_data_380[j][0] - lbl_1_data_380[j][2];
                dz = lbl_1_data_380[j][1] - lbl_1_data_380[j][3];
                vx = dx * dx + dz * dz;
                vz = -1.0f * (dx * (lbl_1_data_380[j][0] - lbl_1_bss_8DC[i].pos.x) + dz * (lbl_1_data_380[j][1] - lbl_1_bss_8DC[i].pos.z));
                tt = vz / vx;
                px = dx * tt + lbl_1_data_380[j][0];
                pz = dz * tt + lbl_1_data_380[j][1];
                dx = lbl_1_bss_8DC[i].pos.x - px;
                dz = lbl_1_bss_8DC[i].pos.z - pz;
                len = sqrt(dx * dx + dz * dz);
                if (len < rad) {
                    if (len <= 1.0f) {
                        len = 1.0f;
                    }
                    sign = 1.0f;
                    cx = lbl_1_bss_8DC[i].pos.x;
                    cz = lbl_1_bss_8DC[i].pos.z;
                    switch (j) {
                        case 0:
                            if (-cx + cz < -784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 1:
                            if (cx > 554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 5:
                            if (cx > 554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 6:
                            if (cx + cz > 784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 7:
                            if (cz > 554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 8:
                            if (-cx + cz > 784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 9:
                            if (cx < -554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 13:
                            if (cx < -554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 14:
                            if (cx + cz < -784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 15:
                            if (cz < -554.0f) {
                                sign = -1.0f;
                            }
                            break;
                    }
                    edge = 1;
                    scl = (1.0f + rad) / len;
                    lbl_1_bss_8DC[i].pos.x = px + sign * (dx * scl);
                    lbl_1_bss_8DC[i].pos.z = pz + sign * (dz * scl);
                }
            }
        }
        dx = lbl_1_bss_8DC[i].pos.x;
        dz = lbl_1_bss_8DC[i].pos.z;
        for (j = 0; j < 0x10; j++) {
            if (lbl_1_data_380[j][0] < lbl_1_data_380[j][2]) {
                dx = lbl_1_data_380[j][0];
                px = lbl_1_data_380[j][2];
            } else {
                dx = lbl_1_data_380[j][2];
                px = lbl_1_data_380[j][0];
            }
            if (lbl_1_data_380[j][1] < lbl_1_data_380[j][3]) {
                dz = lbl_1_data_380[j][1];
                pz = lbl_1_data_380[j][3];
            } else {
                dz = lbl_1_data_380[j][3];
                pz = lbl_1_data_380[j][1];
            }
            if (lbl_1_bss_8DC[i].pos.x + rad * lbl_1_data_380[j][4] >= dx
                && lbl_1_bss_8DC[i].pos.x - rad * lbl_1_data_380[j][4] <= px
                && lbl_1_bss_8DC[i].pos.z + rad * lbl_1_data_380[j][5] >= dz
                && lbl_1_bss_8DC[i].pos.z - rad * lbl_1_data_380[j][5] <= pz) {
                dx = lbl_1_data_380[j][0] - lbl_1_data_380[j][2];
                dz = lbl_1_data_380[j][1] - lbl_1_data_380[j][3];
                vx = dx * dx + dz * dz;
                vz = -1.0f * (dx * (lbl_1_data_380[j][0] - lbl_1_bss_8DC[i].pos.x) + dz * (lbl_1_data_380[j][1] - lbl_1_bss_8DC[i].pos.z));
                tt = vz / vx;
                px = dx * tt + lbl_1_data_380[j][0];
                pz = dz * tt + lbl_1_data_380[j][1];
                dx = lbl_1_bss_8DC[i].pos.x - px;
                dz = lbl_1_bss_8DC[i].pos.z - pz;
                len = sqrt(dx * dx + dz * dz);
                if (len < rad) {
                    if (len <= 1.0f) {
                        len = 1.0f;
                    }
                    sign = 1.0f;
                    cx = lbl_1_bss_8DC[i].pos.x;
                    cz = lbl_1_bss_8DC[i].pos.z;
                    switch (j) {
                        case 0:
                            if (-cx + cz < -784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 1:
                            if (cx > 554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 5:
                            if (cx > 554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 6:
                            if (cx + cz > 784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 7:
                            if (cz > 554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 8:
                            if (-cx + cz > 784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 9:
                            if (cx < -554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 13:
                            if (cx < -554.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 14:
                            if (cx + cz < -784.0f) {
                                sign = -1.0f;
                            }
                            break;
                        case 15:
                            if (cz < -554.0f) {
                                sign = -1.0f;
                            }
                            break;
                    }
                    edge = 1;
                    scl = (1.0f + rad) / len;
                    lbl_1_bss_8DC[i].pos.x = px + sign * (dx * scl);
                    lbl_1_bss_8DC[i].pos.z = pz + sign * (dz * scl);
                }
            }
        }
        if (lbl_1_bss_B94.winner == 0 && lbl_1_data_500[0][0] < lbl_1_bss_8DC[i].pos.x) {
            lbl_1_bss_B94.winner = i | ((i ^ 1) * 2);
        }
    }
}

void fn_1_D408(s16 arg0)
{
    f32 tbl4[4] = { 7.2f, 8.0f, 9.0f, 10.285714f };
    f32 tbl[4][5] = {
        { 25.0f, 25.0f, 25.0f, 25.0f, 10.0f },
        { 25.0f, 25.0f, 15.0f, 35.0f, 15.0f },
        { 20.0f, 20.0f, 5.0f, 55.0f, 20.0f },
        { 15.0f, 15.0f, 10.0f, 60.0f, 30.0f },
    };
    f32 tbl18[4] = { 2.88f, 3.6f, 4.8f, 7.2f };
    s16 tbl10[4] = { 50, 40, 30, 15 };
    s16 tbl8[4] = { 20, 15, 10, 3 };

    if (lbl_1_bss_15E0->pl[arg0].dif != 0) {
        lbl_1_bss_8DC[arg0].unk50 = 1;
        lbl_1_bss_8DC[arg0].unk52 = lbl_1_bss_15E0->pl[arg0].dif - 1;
        lbl_1_bss_8DC[arg0].unkA4 = tbl4[lbl_1_bss_8DC[arg0].unk52];
        lbl_1_bss_8DC[arg0].unk9C = 11.0f;
        lbl_1_bss_8DC[arg0].unk74[0] = tbl[lbl_1_bss_8DC[arg0].unk52][0];
        lbl_1_bss_8DC[arg0].unk74[1] = tbl[lbl_1_bss_8DC[arg0].unk52][1];
        lbl_1_bss_8DC[arg0].unk74[2] = tbl[lbl_1_bss_8DC[arg0].unk52][2];
        lbl_1_bss_8DC[arg0].unk74[3] = tbl[lbl_1_bss_8DC[arg0].unk52][3];
        lbl_1_bss_8DC[arg0].unk7C = tbl[lbl_1_bss_8DC[arg0].unk52][4];
        lbl_1_bss_8DC[arg0].unk7E = tbl10[lbl_1_bss_8DC[arg0].unk52];
        lbl_1_bss_8DC[arg0].unkA8 = tbl18[lbl_1_bss_8DC[arg0].unk52];
        lbl_1_bss_8DC[arg0].unk142 = tbl8[lbl_1_bss_8DC[arg0].unk52];
        lbl_1_bss_8DC[arg0].nodeState[0] = -1;
        lbl_1_bss_8DC[arg0].nodeState[4] = -1;
        lbl_1_bss_8DC[arg0].nodeState[25] = -1;
        lbl_1_bss_8DC[arg0].nodeState[29] = -1;
        lbl_1_bss_8DC[arg0].hitCell[0x15] = 1;
        lbl_1_bss_8DC[arg0].hitCell[0x16] = 1;
        lbl_1_bss_8DC[arg0].hitCell[0x27] = 1;
        lbl_1_bss_8DC[arg0].hitCell[0x28] = 1;
        if (arg0 == 0) {
            lbl_1_bss_8DC[arg0].unk146 = frandmod(2) + 1;
        } else if (arg0 == 1) {
            if (lbl_1_bss_8DC[0].unk146 == 1) {
                lbl_1_bss_8DC[1].unk146 = frandmod(2) + 2;
            } else if (lbl_1_bss_8DC[0].unk146 == 2) {
                lbl_1_bss_8DC[1].unk146 = 3;
            } else {
                lbl_1_bss_8DC[1].unk146 = frandmod(3) + 1;
            }
        }
        lbl_1_bss_8DC[arg0].unk148 = lbl_1_bss_8DC[arg0].unk144 = lbl_1_bss_8DC[arg0].unk146;
    }
}

s32 fn_1_D9E8(s16 arg0)
{
    s16 vals[4];
    s16 t56C[4] = { -1, 1, -5, 5 };
    s16 t574[4] = { 0, 0, 0, 0 };
    s16 t57C[4] = { 0, 0, 0, 0 };
    s16 bi[2];
    s16 i;
    s16 j;
    s32 ret = 0;
    s16 r = 0;

    lbl_1_bss_8DC[arg0].unk154 = 0;
    lbl_1_bss_8DC[arg0].unk158 = 0;
    lbl_1_bss_8DC[arg0].unk150 = 0;
    lbl_1_bss_8DC[arg0].unk14C = 0;
    switch (lbl_1_bss_8DC[arg0].unk54) {
        case 0:
            lbl_1_bss_8DC[arg0].tgt = lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk148].pos;
            lbl_1_bss_8DC[arg0].unkA0 = lbl_1_bss_8DC[arg0].unkA4;
            lbl_1_bss_8DC[arg0].unk54++;
        case 1:
            r = fn_1_E144(arg0);
            if (r != 0) {
                if (lbl_1_bss_8DC[arg0].unk146 == 0x1A || lbl_1_bss_8DC[arg0].unk146 == 0x1B || lbl_1_bss_8DC[arg0].unk146 == 0x1C) {
                    lbl_1_bss_8DC[arg0].unk54 = 3;
                } else {
                    r = fn_1_EF58(arg0);
                    if (r == 2) {
                        lbl_1_bss_8DC[arg0].unk54 = 2;
                    } else if (r == 1) {
                        lbl_1_bss_8DC[arg0].tgt = lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk148].pos;
                        lbl_1_bss_8DC[arg0].unkA0 = lbl_1_bss_8DC[arg0].unkA4;
                        if ((lbl_1_bss_8DC[arg0].unk52 == 2 || lbl_1_bss_8DC[arg0].unk52 == 3) && lbl_1_bss_8DC[arg0].unk146 >= 0xF) {
                            switch (lbl_1_bss_8DC[arg0].unk146) {
                                case 15:
                                case 16:
                                case 20:
                                case 21:
                                case 25:
                                case 26:
                                    t57C[1] = lbl_1_bss_8DC[arg0].unk7C;
                                    break;
                                case 18:
                                case 19:
                                case 23:
                                case 24:
                                case 28:
                                case 29:
                                    t57C[0] = lbl_1_bss_8DC[arg0].unk7C;
                                    break;
                            }
                        }
                        for (i = 0; i < 4; i++) {
                            for (j = 0; j < 4; j++) {
                                if (t574[j] == 0) {
                                    vals[j] = frandmod(lbl_1_bss_8DC[arg0].unk74[j] + t57C[j]);
                                } else {
                                    vals[j] = -1;
                                }
                            }
                            bi[0] = 0;
                            bi[1] = 0;
                            for (j = 0; j < 4; j++) {
                                if (vals[j] >= bi[0]) {
                                    bi[0] = vals[j];
                                    bi[1] = j;
                                }
                            }
                            t574[bi[1]] = 1;
                            lbl_1_data_8B0[arg0][i] = bi[1];
                        }
                        for (i = 0; i < 4; i++) {
                            lbl_1_data_8A0[arg0][i] = t56C[lbl_1_data_8B0[arg0][i]];
                        }
                    }
                }
            }
            break;
        case 2:
            r = fn_1_E340(arg0);
            if (r != 0) {
                lbl_1_bss_8DC[arg0].unk54 = 1;
            }
            break;
        case 3:
            lbl_1_bss_8DC[arg0].tgt = lbl_1_bss_1C[27].pos;
            lbl_1_bss_8DC[arg0].unkA0 = lbl_1_bss_8DC[arg0].unkA4;
            r = fn_1_E144(arg0);
            if (r != 0) {
                lbl_1_bss_8DC[arg0].unk54++;
            }
            break;
        case 4:
            lbl_1_bss_8DC[arg0].tgt.x = 654.0f;
            lbl_1_bss_8DC[arg0].tgt.z = 0.0f;
            lbl_1_bss_8DC[arg0].unkA0 = lbl_1_bss_8DC[arg0].unkA4;
            r = fn_1_E144(arg0);
            break;
    }
    return ret;
}

s16 fn_1_E144(s16 arg0)
{
    Vec pos;
    s16 ret = 0;
    s16 r = 0;

    switch (lbl_1_bss_8DC[arg0].unk80) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_8DC[arg0].unk80++;
            break;
        case 1:
            pos = lbl_1_bss_8DC[arg0].tgt;
            if (arg0 == 0) {
                pos.x += 4.0f;
                pos.z += 4.0f;
            } else {
                pos.x -= 4.0f;
                pos.z -= 4.0f;
            }
            r = MgPlayerVecChase(lbl_1_bss_0.pl[arg0], &pos, lbl_1_bss_8DC[arg0].unkA0, lbl_1_bss_8DC[arg0].unk9C);
            if (r != 0) {
                ret = 1;
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_8DC[arg0].unk80 = 0;
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_E340(s16 arg0)
{
    f32 chance = 0.0f;
    s16 ret = 0;
    f32 t[4][4] = {
        { 0.0f, -40.0f, 0.0f, -40.0f },
        { 0.0f, 40.0f, 0.0f, 40.0f },
        { -40.0f, 0.0f, -40.0f, 0.0f },
        { 40.0f, 0.0f, 40.0f, 0.0f },
    };
    s16 done = 0;
    s16 r;
    s16 rnd;

    switch (lbl_1_bss_8DC[arg0].unk62) {
        case 0:
            if (lbl_1_bss_33C[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]]].active != 0) {
                rnd = frandmod(0x65);
                if (rnd < lbl_1_bss_8DC[arg0].unk7E) {
                    chance = 1.0f;
                }
            }
            lbl_1_bss_8DC[arg0].tgt.x = lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].pos.x + t[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]][0] + chance * t[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]][2];
            lbl_1_bss_8DC[arg0].tgt.z = lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].pos.z + t[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]][1] + chance * t[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]][3];
            lbl_1_bss_8DC[arg0].unkA0 = 5.0f * chance + lbl_1_bss_8DC[arg0].unkA8;
            lbl_1_bss_8DC[arg0].unk5E = 0;
            lbl_1_bss_8DC[arg0].tgt2 = lbl_1_bss_8DC[arg0].tgt;
            lbl_1_bss_8DC[arg0].unk62++;
        case 1:
            done = fn_1_E144(arg0);
            if (done == 0) {
                if (lbl_1_bss_8DC[arg0].unk5E++ >= 0x5A) {
                    done = 1;
                }
            }
            if (lbl_1_bss_8DC[arg0].unk18 != 0) {
                done = 1;
            }
            if (done != 0) {
                lbl_1_bss_8DC[arg0].unk64 = 0;
                lbl_1_bss_8DC[arg0].unk62++;
            }
            break;
        case 2:
            if (lbl_1_bss_8DC[arg0].unk64++ > lbl_1_bss_8DC[arg0].unk142) {
                lbl_1_bss_8DC[arg0].unk62++;
            }
            break;
        case 3:
            if (lbl_1_bss_33C[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]]].active != 0) {
                lbl_1_bss_8DC[arg0].hitCell[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]]] = 1;
                lbl_1_bss_8DC[arg0].unk66 = -1;
                lbl_1_bss_8DC[arg0].unk62++;
            } else {
                lbl_1_bss_8DC[arg0].hitCell[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][lbl_1_bss_8DC[arg0].unk66]]] = 2;
                lbl_1_bss_8DC[arg0].unk60++;
                lbl_1_bss_8DC[arg0].unk62 = 0;
                ret = 1;
            }
            break;
        case 4:
            lbl_1_bss_8DC[arg0].tgt.x = lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].pos.x;
            lbl_1_bss_8DC[arg0].tgt.z = lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].pos.z;
            lbl_1_bss_8DC[arg0].unkA0 = lbl_1_bss_8DC[arg0].unkA8;
            r = fn_1_E144(arg0);
            if (r != 0) {
                lbl_1_bss_8DC[arg0].unk62 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_EF58(s16 arg0)
{
    s16 ret = 0;
    s16 cnt = 0;
    s16 i;
    s16 a;
    s16 t;

    switch (lbl_1_bss_8DC[arg0].unk60) {
        case 0:
            i = 0;
            lbl_1_bss_8DC[arg0].unk66 = -1;
            lbl_1_bss_8DC[arg0].unk68 = 0;
            lbl_1_bss_8DC[arg0].unk6A = 0;
            for (; i < 4; i++) {
                t = lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][i];
                if (t != lbl_1_bss_8DC[arg0].unk144
                    && lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][i]] != -1
                    && t >= 0 && t <= 0x1D) {
                    if (lbl_1_bss_8DC[arg0].hitCell[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][i]]] == 0) {
                        if (lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][i]] < 0x29) {
                            lbl_1_bss_8DC[arg0].unk66 = i;
                            return 2;
                        }
                        lbl_1_bss_8DC[arg0].unk66 = i;
                    } else if (lbl_1_bss_8DC[arg0].hitCell[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[lbl_1_data_8B0[arg0][i]]] == 2) {
                        if (lbl_1_bss_8DC[arg0].unk144 != lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][i]) {
                            lbl_1_bss_8DC[arg0].unk68 = i;
                        }
                        lbl_1_bss_8DC[arg0].nbList[lbl_1_bss_8DC[arg0].unk6A] = i;
                        lbl_1_bss_8DC[arg0].unk6A++;
                    }
                }
            }
            lbl_1_bss_8DC[arg0].unk60++;
            break;
        case 1:
            if (lbl_1_bss_8DC[arg0].unk66 != -1) {
                lbl_1_bss_8DC[arg0].unk14A = 0;
            } else {
                lbl_1_bss_8DC[arg0].unk14A = 1;
            }
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[i] == -1) {
                    cnt++;
                } else if (lbl_1_bss_8DC[arg0].hitCell[lbl_1_bss_1C[lbl_1_bss_8DC[arg0].unk146].nb[i]] == 1) {
                    cnt++;
                }
            }
            a = 0;
            t = 0;
            if (cnt >= 3) {
                lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146] = 3;
                lbl_1_bss_8DC[arg0].unk14A = 1;
            } else if (cnt == 2) {
                if (lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][lbl_1_bss_8DC[arg0].unk68]] == 2) {
                    lbl_1_bss_8DC[arg0].unk14A = 1;
                }
                lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146] = 2;
                if (lbl_1_bss_8DC[arg0].unk14A != 0) {
                    lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146] = 3;
                }
            } else if (cnt <= 1) {
                if (lbl_1_bss_8DC[arg0].unk14A != 0) {
                    i = 0;
                    a = 0;
                    for (; i < lbl_1_bss_8DC[arg0].unk6A; i++) {
                        if (lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][lbl_1_bss_8DC[arg0].nbList[i]]] != 3) {
                            if (a == 0) {
                                t = lbl_1_bss_8DC[arg0].nbList[i];
                            }
                            a++;
                        }
                    }
                    lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146] = 3;
                } else {
                    lbl_1_bss_8DC[arg0].nodeState[lbl_1_bss_8DC[arg0].unk146] = 1;
                }
            }
            if (lbl_1_bss_8DC[arg0].unk66 != -1) {
                lbl_1_bss_8DC[arg0].unk148 = lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][lbl_1_bss_8DC[arg0].unk66];
            } else if (lbl_1_bss_8DC[arg0].unk14A != 0) {
                if (a != 0) {
                    lbl_1_bss_8DC[arg0].unk148 = lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][t];
                } else if (cnt >= 3) {
                    lbl_1_bss_8DC[arg0].unk148 = lbl_1_bss_8DC[arg0].unk144;
                } else {
                    lbl_1_bss_8DC[arg0].unk148 = lbl_1_bss_8DC[arg0].unk146 + lbl_1_data_8A0[arg0][lbl_1_bss_8DC[arg0].unk68];
                }
            }
            lbl_1_bss_8DC[arg0].unk144 = lbl_1_bss_8DC[arg0].unk146;
            lbl_1_bss_8DC[arg0].unk146 = lbl_1_bss_8DC[arg0].unk148;
            // The original evaluates this comparison and discards the result.
            lbl_1_bss_8DC[arg0].unk146 == lbl_1_bss_8DC[arg0].unk148;
            lbl_1_bss_8DC[arg0].unk60 = 0;
            ret = 1;
            break;
    }
    return ret;
}

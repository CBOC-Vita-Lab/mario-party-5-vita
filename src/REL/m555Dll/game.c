#include "REL/m555Dll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include <math.h>
#include <string.h>

static M555Work *lbl_1_bss_3030;

#define W lbl_1_bss_3030
#define MDL(i) (W->models[(i)])
#define GS lbl_1_bss_1894

// ---- prototypes of this unit ----
void fn_1_3010(M555Work *work);
s32 fn_1_69C4(M555Work *work);
s32 fn_1_6A0C(void);
s32 fn_1_6A60(void);
s32 fn_1_6AF0(void);
s32 fn_1_6DF0(void);
s32 fn_1_6ECC(void);
s32 fn_1_6F3C(void);
s32 fn_1_71B4(void);
s32 fn_1_7364(void);
void fn_1_73A4(void);
void fn_1_7840(void);
void fn_1_78DC(void);
void fn_1_7D88(s16 arg0);
void fn_1_8928(s16 arg0);
s32 fn_1_8F4C(s16 arg0);
void fn_1_90C4(void);
void fn_1_9B8C(void);
void fn_1_A758(void);
void fn_1_CFB8(void);
s16 fn_1_FB2C(void);
s16 fn_1_FD64(void);
s32 fn_1_103D8(s16 arg0);
s16 fn_1_10E20(void);
s32 fn_1_119EC(void);
void fn_1_11DFC(s16 arg0);
void fn_1_12CAC(s16 arg0);
void fn_1_12E04(void);
s16 fn_1_130D8(void);
s32 fn_1_13430(void);
void fn_1_14420(void);
void fn_1_152D8(s16 arg0);
s32 fn_1_155DC(s16 arg0);
s32 fn_1_15CF4(s16 arg0);
s16 fn_1_16104(s16 arg0);
s16 fn_1_16958(s16 arg0);
s16 fn_1_171C8(s16 arg0, f32 farg0);
s16 fn_1_17400(f32 *arg0, f32 farg0, f32 farg1);
void fn_1_176C4(s16 arg0);
s16 fn_1_19C0C(s16 arg0);
s16 fn_1_1A4B0(s16 arg0);
s16 fn_1_1A6F4(s16 arg0);
s16 fn_1_1A880(s16 arg0, s16 arg1);

// ---- functions of m555.c used here ----
s32 fn_1_1898(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
s32 fn_1_19B8(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
void fn_1_110C(void);
void fn_1_150C(void);
void fn_1_247C(void);
void fn_1_25D8(Vec *arg0);
#ifdef TARGET_PC
extern s32 fn_1_2800(Vec, Vec, f32, f32); /* kr_audit */
#define fn_1_2800(a0, a1, a2, a3) (fn_1_2800)((*(a0)), (*(a1)), a2, a3)
#else
s32 fn_1_2800(Vec *arg0, Vec *arg1, f32 farg0, f32 farg1);
#endif
void fn_1_2A18(void);
void fn_1_2A48(s16 arg0, s16 arg1);
void fn_1_2B10(s16 arg0);
void fn_1_2BD8(s16 arg0, s16 arg1, s16 arg2);
void fn_1_2CB0(s16 arg0, s32 arg1);
void fn_1_2D40(s16 arg0, s16 arg1);
void fn_1_2FF0(void);
void fn_1_964(s16 arg0);

char lbl_1_data_2D0[] = "itemhook_sao";
s32 lbl_1_data_33C[2] = { 0, 0 };

// Sets up model slot i: create/link, attr, camera, layer, zeroed pos/rot.
#define MDL_COMMON(i, layer)                                                                  \
    Hu3DModelAttrSet(MDL(i).modelId, 1);                                                      \
    Hu3DModelCameraSet(MDL(i).modelId, 1);                                                    \
    Hu3DModelLayerSet(MDL(i).modelId, (layer));                                               \
    MDL(i).pos.x = 0.0f;                                                                      \
    MDL(i).pos.y = 0.0f;                                                                      \
    MDL(i).pos.z = 0.0f;                                                                      \
    MDL(i).rot.x = 0.0f;                                                                      \
    MDL(i).rot.y = 0.0f;                                                                      \
    MDL(i).rot.z = 0.0f

void fn_1_3010(M555Work *work)
{
    s16 i;
    s16 j;
    s16 k;
    s16 ids[10];
    f32 xs[8];
    s16 mot;
    M555Anim *anim;

    memset(&GS, 0, 0x1E8);
    memset(&lbl_1_bss_120C, 0, 0x688);
    memset(&lbl_1_bss_11E4, 0, 0x28);
    memset(&lbl_1_bss_11C8, 0, 0x1A);
    memset(&lbl_1_bss_B88, 0, 0x640);
    memset(&lbl_1_bss_B74, 0, 0x14);
    memset(&lbl_1_bss_214, 0, 0x960);
    memset(&lbl_1_bss_C, 0, 0x208);
    W = work;
    for (i = 0; i < 12; i++) {
        GS.fxPlaying[i] = -1;
    }
    lbl_1_bss_120C[0].unk1A = 1;
    lbl_1_bss_120C[1].unk1A = 1;
    lbl_1_bss_120C[0].hp = 5;
    lbl_1_bss_120C[1].hp = 5;
    // models 0..1: the two players
    for (i = 0, j = 0; i <= 1; i++, j++) {
        MDL(i).modelId = Hu3DModelCreateData(W->data[j]);
        MDL_COMMON(i, 0);
        Hu3DModelAttrReset(MDL(i).modelId, 1);
        if (i == 1) {
            Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
            Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
        }
    }
    // models 2..5: data[2], layer 7, linked copies
    for (i = 2, j = 0; i <= 5; i++, j++) {
        if (i == 2) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[2]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(2).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 6, j = 0; i <= 9; i++, j++) {
        if (i == 6) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[3]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(6).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 10, j = 0; i <= 13; i++, j++) {
        if (i == 10) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[4]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(10).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 14, j = 0; i <= 17; i++, j++) {
        if (i == 14) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[6]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(14).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 18, j = 0; i <= 21; i++, j++) {
        if (i == 18) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[8]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(18).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 22, j = 0; i <= 25; i++, j++) {
        if (i == 22) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[9]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(22).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    // model 0x1A
    MDL(0x1C).modelId = Hu3DModelCreateData(W->data[10]);
    MDL_COMMON(0x1C, 2);
    Hu3DMotionTimeSet(MDL(0x1C).modelId, 0.0f);
    Hu3DMotionSpeedSet(MDL(0x1C).modelId, 0.0f);
    for (i = 0x1D, j = 0; i <= 0x20; i++, j++) {
        if (i == 0x1D) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[11]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x1D).modelId);
        }
        MDL_COMMON(i, 7);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 0x60, j = 0; i <= 0x61; i++, j++) {
        if (i == 0x60) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[0x2E]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x60).modelId);
        }
        MDL_COMMON(i, 0);
        mot = Hu3DJointMotionData(MDL(i).modelId, 0x710031);
        Hu3DMotionSet(MDL(i).modelId, mot);
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 0x62, j = 0; i <= 0x63; i++, j++) {
        if (i == 0x62) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[0x2F]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x62).modelId);
        }
        MDL_COMMON(i, 0);
        mot = Hu3DJointMotionData(MDL(i).modelId, 0x710032);
        Hu3DMotionSet(MDL(i).modelId, mot);
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    GS.unk144 = Hu3DJointMotionData(MDL(0x62).modelId, 0x710033);
    GS.unk146 = Hu3DJointMotionData(MDL(0x63).modelId, 0x710033);
    // models 0x21..0x22: player-side models
    for (i = 0x21, j = 0xC, k = 0; i <= 0x22; i++, j++, k++) {
        MDL(i).modelId = Hu3DModelCreateData(W->data[j]);
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 0);
        Hu3DModelAttrReset(MDL(i).modelId, 1);
        MDL(i).pos.x = -200.0f + 400.0f * (f32) k;
        MDL(i).pos.y = -100.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 180.0f;
        MDL(i).rot.z = 0.0f;
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.5f);
    }
    for (i = 0x23, j = 0; i <= 0x54; i++, j++) {
        if (i == 0x23) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[0xE]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x23).modelId);
        }
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 2);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = -10000.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0x55; i <= 0x57; i++) {
        if (i == 0x55) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[0xF]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x55).modelId);
        }
        MDL_COMMON(i, 2);
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
    }
    for (i = 0x58; i <= 0x5C; i++) {
        if (i == 0x58) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[0x10]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x58).modelId);
        }
        MDL_COMMON(i, 2);
        Hu3DModelAttrReset(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    MDL(0x5D).modelId = Hu3DModelCreateData(W->data[0x11]);
    MDL_COMMON(0x5D, 2);
    Hu3DModelAttrReset(MDL(0x5D).modelId, 0x40000001);
    Hu3DMotionTimeSet(MDL(0x5D).modelId, 0.0f);
    Hu3DMotionSpeedSet(MDL(0x5D).modelId, 0.0f);
    MDL(0x5E).modelId = Hu3DModelCreateData(W->data[0x12]);
    Hu3DModelAttrSet(MDL(0x5E).modelId, 1);
    Hu3DModelCameraSet(MDL(0x5E).modelId, 1);
    Hu3DModelLayerSet(MDL(0x5E).modelId, 0);
    MDL(0x5E).pos.x = 0.0f;
    MDL(0x5E).pos.y = 0.0f;
    MDL(0x5E).pos.z = 0.0f;
    MDL(0x5E).rot.x = 0.0f;
    MDL(0x5E).rot.y = 0.0f;
    MDL(0x5E).rot.z = 0.0f;
    Hu3DModelAttrReset(MDL(0x5E).modelId, 1);
    Hu3DMotionTimeSet(MDL(0x5E).modelId, 0.0f);
    Hu3DMotionSpeedSet(MDL(0x5E).modelId, 0.0f);
    MDL(0x5F).modelId = Hu3DModelCreateData(W->data[0x2D]);
    Hu3DModelAttrSet(MDL(0x5F).modelId, 1);
    Hu3DModelCameraSet(MDL(0x5F).modelId, 1);
    Hu3DModelLayerSet(MDL(0x5F).modelId, 0);
    MDL(0x5F).pos.x = 0.0f;
    MDL(0x5F).pos.y = 30.0f;
    MDL(0x5F).pos.z = -200.0f;
    MDL(0x5F).rot.x = 0.0f;
    MDL(0x5F).rot.y = 0.0f;
    MDL(0x5F).rot.z = 0.0f;
    Hu3DModelAttrReset(MDL(0x5F).modelId, 1);
    lbl_1_bss_11E4.unk8 = Hu3DJointMotionData(MDL(0x5F).modelId, 0x710030);
    Hu3DMotionSet(MDL(0x5F).modelId, lbl_1_bss_11E4.unk8);
    Hu3DModelAttrSet(MDL(0x5F).modelId, 0x40000001);
    Hu3DMotionTimeSet(MDL(0x5F).modelId, 0.0f);
    Hu3DMotionSpeedSet(MDL(0x5F).modelId, 1.0f);
    Hu3DModelHookSet(MDL(0x5F).modelId, lbl_1_data_2D0, MDL(0x5E).modelId);
    ids[0] = 0x13;
    ids[1] = 0x13;
    ids[2] = 0x14;
    ids[3] = 0x14;
    ids[4] = 0x15;
    ids[5] = 0x15;
    ids[6] = 0x17;
    ids[7] = 0x17;
    ids[8] = 0x18;
    ids[9] = 0x18;
    for (i = 0x64, j = 0; i <= 0x6D; i++, j++) {
        MDL(i).modelId = Hu3DModelCreateData(W->data[ids[j]]);
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 3);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 180.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        Hu3DModelAttrReset(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 0x6E; i <= 0x9F; i++) {
        if (i == 0x6E) {
            MDL(i).modelId = Hu3DModelCreateData(W->data[0x16]);
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x6E).modelId);
        }
        MDL_COMMON(i, 3);
        Hu3DModelAttrReset(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    ids[0] = W->pl[0].charNo + 0x20;
    ids[1] = W->pl[1].charNo + 0x20;
    ids[2] = 0x1D;
    ids[3] = 0x1E;
    ids[4] = 0x1B;
    ids[5] = 0x1C;
    ids[6] = 0x19;
    ids[7] = 0x1A;
    xs[0] = -568.0f;
    xs[1] = 568.0f;
    xs[2] = -520.0f;
    xs[3] = 520.0f;
    xs[4] = -520.0f;
    xs[5] = 520.0f;
    xs[6] = -520.0f;
    xs[7] = 520.0f;
    for (i = 0xA1, j = 0; i <= 0xA8; i++, j++) {
        MDL(i).modelId = Hu3DModelCreateData(W->data[ids[j]]);
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        if (i == 0xA7 || i == 0xA8) {
            Hu3DModelLayerSet(MDL(i).modelId, 7);
        } else {
            Hu3DModelLayerSet(MDL(i).modelId, 6);
        }
        MDL(i).pos.x = xs[j];
        MDL(i).pos.y = -364.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        Hu3DModelAttrReset(MDL(i).modelId, 1);
        Hu3DModelAttrReset(MDL(i).modelId, 0x40000001);
        Hu3DModelAttrSet(MDL(i).modelId, 0x400000);
        if (i == 0xA5 || i == 0xA6) {
            Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
            Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        }
    }
    MDL(0xA0).modelId = Hu3DModelCreateData(W->data[0x1F]);
    MDL_COMMON(0xA0, 6);
    Hu3DMotionTimeSet(MDL(0xA0).modelId, 0.0f);
    Hu3DMotionSpeedSet(MDL(0xA0).modelId, 0.0f);
    anim = &W->anim[0];
    anim->motNo = 0;
    anim->speed = 1.0f;
    anim->time = 0.0f;
    anim->attr = 0x40000001;
    anim->attrReset = 0;
    anim = &W->anim[1];
    anim->motNo = 0;
    anim->speed = 1.0f;
    anim->time = 0.0f;
    anim->attr = 0x40000001;
    anim->attrReset = 0;
    fn_1_152D8(0);
    fn_1_152D8(1);
    GS.fogReq = 1;
    GS.fogOn = 0;
    GS.fogStart = 10000.0f;
    GS.fogEnd = 23000.0f;
    GS.fogR = 0xFF;
    GS.fogG = 0xFF;
    GS.fogB = 0xFF;
    fn_1_247C();
    fn_1_7840();
    fn_1_78DC();
}

s32 fn_1_69C4(M555Work *work)
{
    s32 ret = 1;

    fn_1_3010(work);
    GS.mode = 0;
    return ret;
}

s32 fn_1_6A0C(void)
{
    s32 ret = 0;

    ret = fn_1_130D8();
    fn_1_A758();
    fn_1_9B8C();
    fn_1_CFB8();
    fn_1_78DC();
    GS.mode = 1;
    return ret;
}

s32 fn_1_6A60(void)
{
    s32 ret = 0;

    fn_1_FB2C();
    GS.step = 0;
    GS.st2 = 0;
    GS.st4 = 0;
    GS.st6 = 0;
    fn_1_A758();
    fn_1_9B8C();
    fn_1_CFB8();
    fn_1_78DC();
    GS.mode = 2;
    return ret;
}

s32 fn_1_6AF0(void)
{
    s16 i;
    s32 plIdx;
    s32 ret = 0;
    s16 ok = 0;

    GS.frame++;
    switch (GS.step) {
        case 0:
            ok = 1;
            ok = fn_1_FB2C();
            if (ok != 0) {
                GS.step++;
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_120C[i].unk52 != 0) {
                    fn_1_155DC(i);
                }
            }
            for (i = 0; i < 2; i++) {
                fn_1_8F4C(i);
            }
            if (GS.winner != 0 || GS.unk2A != 0) {
                if (GS.winner == 0) {
                    if (lbl_1_bss_120C[0].hp > lbl_1_bss_120C[1].hp) {
                        GS.winner = 2;
                    } else if (lbl_1_bss_120C[0].hp < lbl_1_bss_120C[1].hp) {
                        GS.winner = 1;
                    } else {
                        GS.winner = 0;
                    }
                    GS.unk40 = 1;
                }
                GS.step++;
            }
            break;
        case 2:
            if (GS.winner != 0) {
                MgSeqWinnerSet(W->pl[GS.winner & 1].charNo, -1, -1, -1);
                plIdx = W->pl[GS.winner & 1].plIdx;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[plIdx].mgCoinBonus = 10;
                }
            } else {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            fn_1_2A48(1, 100);
            ret = 1;
            break;
    }
    fn_1_A758();
    fn_1_90C4();
    fn_1_9B8C();
    fn_1_CFB8();
    fn_1_14420();
    fn_1_78DC();
    GS.mode = 3;
    return ret;
}

s32 fn_1_6DF0(void)
{
    s32 ret = 0;

    GS.step = 0;
    GS.st2 = 0;
    GS.st4 = 0;
    GS.st6 = 0;
    W->unk178 = 0;
    lbl_1_bss_120C[0].unk2 = 0;
    lbl_1_bss_120C[1].unk2 = 0;
    fn_1_8F4C(0);
    fn_1_8F4C(1);
    fn_1_A758();
    fn_1_90C4();
    fn_1_9B8C();
    fn_1_CFB8();
    fn_1_14420();
    fn_1_12E04();
    fn_1_78DC();
    GS.mode = 4;
    return ret;
}

s32 fn_1_6ECC(void)
{
    s32 ret = 0;

    ret = (s16) fn_1_13430();
    fn_1_8F4C(0);
    fn_1_8F4C(1);
    fn_1_A758();
    fn_1_90C4();
    fn_1_9B8C();
    fn_1_CFB8();
    fn_1_14420();
    fn_1_12E04();
    fn_1_78DC();
    GS.mode = 5;
    return ret;
}

s32 fn_1_6F3C(void)
{
    M555Anim *anim;
    s32 ret = 0;

    if (W->unk178 == 0) {
        if (GS.winner != 0) {
            anim = &W->anim[GS.winner & 1];
            anim->motNo = 1;
            anim->speed = 1.0f;
            anim->time = 0.0f;
            anim->attr = 0;
            anim->attrReset = 0x40000001;
        }
        W->unk178 = 1;
    } else if (GS.winner != 0) {
        if (GS.unk2C == 0) {
            CharFXPlay(W->pl[GS.winner & 1].charNo, 0x1FA);
            GS.unk2C = 1;
        }
        anim = &W->anim[GS.winner & 1];
        if (anim->time >= 38.0f) {
            anim->time = 10.0f;
        }
    }
    if (GS.winner == 0) {
        fn_1_119EC();
    }
    if (GS.winner != 0) {
        fn_1_103D8(GS.winner >> 1);
    }
    if (GS.winner != 0) {
        fn_1_12CAC(GS.winner & 1);
    }
    if (GS.unk40 != 0 && GS.winner != 0) {
        fn_1_11DFC(GS.winner & 1);
    }
    fn_1_8F4C(0);
    fn_1_8F4C(1);
    fn_1_A758();
    fn_1_CFB8();
    fn_1_12E04();
    fn_1_78DC();
    GS.mode = 6;
    return ret;
}

s32 fn_1_71B4(void)
{
    M555Anim *anim;
    s32 ret = 1;

    if (GS.winner != 0) {
        anim = &W->anim[GS.winner & 1];
        if (anim->time >= 38.0f) {
            anim->time = 10.0f;
        }
    }
    if (W->unk178 == 1) {
        fn_1_2E60(0xB, 0x64);
        W->unk178 = 2;
    }
    if (GS.winner == 0) {
        fn_1_119EC();
    }
    if (GS.winner != 0) {
        fn_1_12CAC(GS.winner & 1);
    }
    if (GS.winner != 0) {
        fn_1_103D8(GS.winner >> 1);
    }
    if (GS.unk40 != 0 && GS.winner != 0) {
        fn_1_11DFC(GS.winner & 1);
    }
    fn_1_8F4C(0);
    fn_1_8F4C(1);
    fn_1_A758();
    fn_1_CFB8();
    fn_1_78DC();
    GS.mode = 7;
    return ret;
}

s32 fn_1_7364(void)
{
    s32 ret = 1;

    fn_1_2FF0();
    GS.mode = 8;
    return ret;
}

// Copies the model table into the engine (variant of fn_1_78DC without the camera/light/effect updates).
void fn_1_73A4(void)
{
    s16 i;

    MDL(0).rot.y -= 0.005f;
    for (i = 0; i < 0xAB; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    for (i = 0; i < 2; i++) {
        if (W->pl[i].charNo == 6) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, MDL(i + 0xA9).pos.y, 15.0f + MDL(i + 0xA9).pos.z);
        }
        if (W->pl[i].charNo == 8) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, MDL(i + 0xA9).pos.y - 20.0f, MDL(i + 0xA9).pos.z - 20.0f);
        }
        if (W->pl[i].charNo == 7) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, 10.0f + MDL(i + 0xA9).pos.y, MDL(i + 0xA9).pos.z);
        }
        if (W->pl[i].charNo == 4) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, MDL(i + 0xA9).pos.y, 20.0f + MDL(i + 0xA9).pos.z);
        }
    }
}

void fn_1_7840(void)
{
    if (GS.fogReq != 0) {
        if (GS.fogOn != 0) {
            Hu3DFogSet(GS.fogStart, GS.fogEnd, GS.fogR, GS.fogG, GS.fogB);
        } else {
            Hu3DFogClear();
        }
    }
    GS.fogReq = 0;
}

void fn_1_78DC(void)
{
    s16 i;

    MDL(0).rot.y -= 0.005f;
    for (i = 0; i < 0xAB; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    for (i = 0; i < 2; i++) {
        if (W->pl[i].charNo == 6) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, MDL(i + 0xA9).pos.y, 15.0f + MDL(i + 0xA9).pos.z);
        }
        if (W->pl[i].charNo == 8) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, MDL(i + 0xA9).pos.y - 20.0f, MDL(i + 0xA9).pos.z - 20.0f);
        }
        if (W->pl[i].charNo == 7) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, 10.0f + MDL(i + 0xA9).pos.y, MDL(i + 0xA9).pos.z);
        }
        if (W->pl[i].charNo == 4) {
            Hu3DModelPosSet(MDL(i + 0xA9).modelId, MDL(i + 0xA9).pos.x, MDL(i + 0xA9).pos.y, 20.0f + MDL(i + 0xA9).pos.z);
        }
    }
    fn_1_964(0);
    fn_1_110C();
    fn_1_150C();
}

void fn_1_7D88(s16 arg0)
{
    f32 delta;
    f32 axis;
    Vec *ptrPos = &MDL(arg0 + 0xA9).pos;
    Vec *shPos = &MDL(arg0 + 0x21).pos;
    Vec *ptrRot = &MDL(arg0 + 0xA9).rot;
    Vec *shRot = &MDL(arg0 + 0x21).rot;

    if (lbl_1_bss_120C[arg0].unkC != 0 && lbl_1_bss_120C[arg0].unkE == 0) {
        memset(&W->pl[arg0].btn, 0, 0x14);
    }
    if (W->pl[arg0].stkX > 0) {
        if ((lbl_1_bss_120C[arg0].tiltX += 6.0f * ((f32) W->pl[arg0].stkX / 56.0f)) > 90.0f) {
            lbl_1_bss_120C[arg0].tiltX = 90.0f;
        }
    } else if (W->pl[arg0].stkX < 0) {
        if ((lbl_1_bss_120C[arg0].tiltX += 6.0f * ((f32) W->pl[arg0].stkX / 56.0f)) < -90.0f) {
            lbl_1_bss_120C[arg0].tiltX = -90.0f;
        }
    }
    if (W->pl[arg0].stkY > 0) {
        axis = 6.0f * ((f32) W->pl[arg0].stkY / 56.0f);
        if (lbl_1_bss_120C[arg0].unk1A != 0) {
            if ((lbl_1_bss_120C[arg0].tiltY += axis * -1.0f) < -90.0f) {
                lbl_1_bss_120C[arg0].tiltY = -90.0f;
            }
        } else {
            if ((lbl_1_bss_120C[arg0].tiltY += axis) > 90.0f) {
                lbl_1_bss_120C[arg0].tiltY = 90.0f;
            }
        }
    } else if (W->pl[arg0].stkY < 0) {
        axis = 6.0f * ((f32) W->pl[arg0].stkY / 56.0f);
        if (lbl_1_bss_120C[arg0].unk1A != 0) {
            if ((lbl_1_bss_120C[arg0].tiltY += axis * -1.0f) > 90.0f) {
                lbl_1_bss_120C[arg0].tiltY = 90.0f;
            }
        } else {
            if ((lbl_1_bss_120C[arg0].tiltY += axis) < -90.0f) {
                lbl_1_bss_120C[arg0].tiltY = -90.0f;
            }
        }
    }
    if (W->pl[arg0].stkX == 0) {
        if (lbl_1_bss_120C[arg0].tiltX > 0.0f) {
            if (lbl_1_bss_120C[arg0].tiltX >= 2.5f) {
                delta = -2.5f;
            } else {
                delta = -lbl_1_bss_120C[arg0].tiltX;
            }
        } else if (lbl_1_bss_120C[arg0].tiltX < 0.0f) {
            if (lbl_1_bss_120C[arg0].tiltX <= -2.5f) {
                delta = 2.5f;
            } else {
                delta = -lbl_1_bss_120C[arg0].tiltX;
            }
        } else {
            delta = 0.0f;
        }
        lbl_1_bss_120C[arg0].tiltX += delta;
    }
    if (W->pl[arg0].stkY == 0) {
        if (lbl_1_bss_120C[arg0].tiltY > 0.0f) {
            if (lbl_1_bss_120C[arg0].tiltY >= 2.5f) {
                delta = -2.5f;
            } else {
                delta = -lbl_1_bss_120C[arg0].tiltY;
            }
        } else if (lbl_1_bss_120C[arg0].tiltY < 0.0f) {
            if (lbl_1_bss_120C[arg0].tiltY <= -2.5f) {
                delta = 2.5f;
            } else {
                delta = -lbl_1_bss_120C[arg0].tiltY;
            }
        } else {
            delta = 0.0f;
        }
        lbl_1_bss_120C[arg0].tiltY += delta;
    }
    ptrPos->x = ptrPos->x + 10.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltX / 180.0);
    ptrPos->y = ptrPos->y + 10.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltY / 180.0);
    shPos->x = shPos->x + 10.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltX / 180.0);
    shPos->y = shPos->y + 10.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltY / 180.0);
    ptrRot->z = -(30.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltX / 180.0));
    ptrRot->x = -(30.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltY / 180.0));
    shRot->z = -(30.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltX / 180.0));
    shRot->x = -(30.0 * sin(3.141592653589793 * lbl_1_bss_120C[arg0].tiltY / 180.0));
}

void fn_1_8928(s16 arg0)
{
    f32 time;
    s16 n;
    s32 pan;

    switch (lbl_1_bss_120C[arg0].unk10) {
        case 0:
            if (lbl_1_bss_120C[arg0].unk12 != 0) {
                lbl_1_bss_120C[arg0].unk16 = 0;
                lbl_1_bss_120C[arg0].unk10++;
                Hu3DMotionSpeedSet(MDL(arg0 + 0xA5).modelId, 1.0f);
                omVibrate(W->pl[arg0].plIdx, 0x14, 0xC, 0);
                if ((s16) (5 - lbl_1_bss_120C[arg0].hp) == 4) {
                    pan = 64.0f + 0.05818182f * MDL(arg0 + 0xA9).pos.x;
                    fn_1_2BD8(arg0 + 6, 0x7F, pan);
                }
            }
            break;
        case 1:
            if (Hu3DModelAttrGet(MDL(arg0 + 0xA9).modelId) & 1) {
                Hu3DModelAttrReset(MDL(arg0 + 0x21).modelId, 1);
                Hu3DModelAttrReset(MDL(arg0 + 0xA9).modelId, 1);
            } else {
                Hu3DModelAttrSet(MDL(arg0 + 0x21).modelId, 1);
                Hu3DModelAttrSet(MDL(arg0 + 0xA9).modelId, 1);
            }
            time = Hu3DMotionTimeGet(MDL(arg0 + 0xA5).modelId);
            n = 5 - lbl_1_bss_120C[arg0].hp;
            if (n != 5) {
                if (time >= 14.9f * (f32) n) {
                    Hu3DMotionTimeSet(MDL(arg0 + 0xA5).modelId, 15.0f * (f32) n);
                    Hu3DMotionSpeedSet(MDL(arg0 + 0xA5).modelId, 0.0f);
                }
            }
            if (lbl_1_bss_120C[arg0].unk16++ >= 0x78) {
                Hu3DModelAttrReset(MDL(arg0 + 0x21).modelId, 1);
                Hu3DModelAttrReset(MDL(arg0 + 0xA9).modelId, 1);
                lbl_1_bss_120C[arg0].unk12 = 0;
                lbl_1_bss_120C[arg0].unk10 = 0;
            }
            break;
    }
    if ((s16) (5 - lbl_1_bss_120C[arg0].hp) == 4) {
        if (GS.mode <= 3) {
            pan = 64.0f + 0.05818182f * MDL(arg0 + 0x21).pos.x;
            fn_1_2CB0(arg0 + 6, pan);
        }
        if (GS.mode == 4 && lbl_1_bss_120C[arg0].hp == 1) {
            fn_1_2E60(arg0 + 6, 0x64);
        }
        if (lbl_1_bss_120C[arg0].unk18++ >= 2) {
            if (Hu3DModelAttrGet(MDL(arg0 + 0xA5).modelId) & 1) {
                Hu3DModelAttrReset(MDL(arg0 + 0xA5).modelId, 1);
            } else {
                Hu3DModelAttrSet(MDL(arg0 + 0xA5).modelId, 1);
            }
            lbl_1_bss_120C[arg0].unk18 = 0;
        }
    }
}

s32 fn_1_8F4C(s16 arg0)
{
    s32 ret = 0;
    s32 pan;
    f32 x;

    if ((GS.winner != 0 || GS.unk2A != 0) && lbl_1_bss_120C[arg0].unkE == 0) {
        memset(&W->pl[arg0].btn, 0, 0x14);
    }
    fn_1_7D88(arg0);
    fn_1_8928(arg0);
    if (lbl_1_bss_120C[arg0].hp > 0 && GS.mode <= 3 && GS.unk36 == 0) {
        x = 0.05818182f * MDL(arg0 + 0x21).pos.x;
        pan = 64.0f + x;
        fn_1_2CB0(arg0 + 2, pan);
    }
    return ret;
}

// Spawns and moves the falling objects (lbl_1_bss_B88, models 0x23..0x54).
void fn_1_90C4(void)
{
    s16 lim[6] = { 3, 3, 3, 3, 3, 3 };
    f32 tbl[6][4] = {
        { -550.0f, -217.0f, -336.0f, -20.0f },
        { -550.0f, -217.0f, 20.0f, 336.0f },
        { -177.0f, 177.0f, -336.0f, -20.0f },
        { -177.0f, 177.0f, 20.0f, 336.0f },
        { 217.0f, 550.0f, -336.0f, -20.0f },
        { 217.0f, 550.0f, 20.0f, 336.0f },
    };
    s16 i;
    s16 mi;
    s16 m;
    s16 r;
    s16 cnt;
    s16 w = 0x162;
    s16 h = 0x13C;
    s16 flag = 0;
    s16 alive;

    lbl_1_bss_11C8.tick++;
    switch (lbl_1_bss_11C8.step) {
        case 4:
            break;
        case 0:
            lbl_1_bss_11C8.alive = 0;
            lbl_1_bss_11C8.timer = 0;
            lbl_1_bss_11C8.interval = 0x1E;
            lbl_1_bss_11C8.speedUp = 0x28;
            lbl_1_bss_11C8.speedCnt = 0;
            lbl_1_bss_11C8.step++;
            break;
        case 1:
            if (GS.winner != 0) {
                lbl_1_bss_11C8.step = 4;
            } else if (GS.frame >= 0x708) {
                lbl_1_bss_11C8.step = 3;
            } else {
                if (lbl_1_bss_11C8.speedCnt++ > lbl_1_bss_11C8.speedUp) {
                    if (lbl_1_bss_11C8.interval-- <= 2) {
                        lbl_1_bss_11C8.interval = 2;
                    }
                    lbl_1_bss_11C8.speedCnt = 0;
                }
                if (lbl_1_bss_11C8.timer++ > lbl_1_bss_11C8.interval) {
                    for (i = 0; i < 0x32; i++) {
                        if (lbl_1_bss_B88[i].active == 0) {
                            mi = i + 0x23;
                            lbl_1_bss_B88[i].active = 1;
                            lbl_1_bss_B88[i].step = 0;
                            lbl_1_bss_B88[i].tpLvl = 1.0f;
                            lbl_1_bss_B88[i].dz = 200.0f;
                            do {
                                r = frandmod(6);
                            } while (lbl_1_bss_11C8.used[r] >= lim[r]);
                            lbl_1_bss_11C8.used[r]++;
                            cnt = 0;
                            for (m = 0; m < 6; m++) {
                                if (lbl_1_bss_11C8.used[m] == lim[m]) {
                                    cnt++;
                                }
                            }
                            if (cnt >= 6) {
                                for (m = 0; m < 6; m++) {
                                    lbl_1_bss_11C8.used[m] = 0;
                                }
                            }
                            flag = 1;
                            MDL(mi).pos.x = tbl[r][0] + (f32) frandmod(w);
                            MDL(mi).pos.y = tbl[r][2] + (f32) frandmod(h);
                            MDL(mi).pos.z = -37000.0f;
                            Hu3DModelAttrReset(MDL(mi).modelId, 1);
                            Hu3DModelAttrSet(MDL(mi).modelId, 0x40000001);
                            Hu3DMotionTimeSet(MDL(mi).modelId, 0.0f);
                            Hu3DMotionSpeedSet(MDL(mi).modelId, 1.0f);
                            Hu3DModelTPLvlSet(MDL(mi).modelId, lbl_1_bss_B88[i].tpLvl);
                            lbl_1_bss_11C8.timer = 0;
                            lbl_1_bss_11C8.alive++;
                            break;
                        }
                    }
                }
            }
            break;
        case 2:
            alive = 0;
            for (i = 0; i < 0x32; i++) {
                if (lbl_1_bss_B88[i].active != 0) {
                    alive++;
                    if ((lbl_1_bss_B88[i].tpLvl -= 0.05f) <= 0.0f) {
                        lbl_1_bss_B88[i].tpLvl = 0.0f;
                        lbl_1_bss_B88[i].active = 0;
                        Hu3DModelAttrSet(MDL(i + 0x23).modelId, 1);
                    }
                    Hu3DModelTPLvlSet(MDL(i + 0x23).modelId, lbl_1_bss_B88[i].tpLvl);
                }
            }
            if (alive == 0) {
                lbl_1_bss_11C8.step = 4;
            }
            break;
        case 3:
            if (GS.winner != 0) {
                lbl_1_bss_11C8.step = 4;
            }
            break;
    }
    for (i = 0; i < 0x32; i++) {
        if (lbl_1_bss_B88[i].active != 0) {
            mi = i + 0x23;
            MDL(mi).pos.z += lbl_1_bss_B88[i].dz;
            MDL(mi).rot.x += lbl_1_bss_B88[i].drx;
            MDL(mi).rot.y += lbl_1_bss_B88[i].dry;
            switch (lbl_1_bss_B88[i].step) {
                case 0:
                    lbl_1_bss_B88[i].step++;
                    break;
                case 1:
                    if (MDL(mi).pos.z >= 1500.0f) {
                        if (GS.winner != 0 || GS.unk2A != 0 || lbl_1_bss_B74[9] != 0) {
                            lbl_1_bss_B88[i].step++;
                        } else {
                            lbl_1_bss_B88[i].active = 0;
                            Hu3DModelAttrSet(MDL(mi).modelId, 1);
                            lbl_1_bss_11C8.alive--;
                        }
                    } else if (MDL(mi).pos.z >= 100.0f) {
                        lbl_1_bss_B88[i].tpLvl = 0.3f;
                        Hu3DModelTPLvlSet(MDL(mi).modelId, lbl_1_bss_B88[i].tpLvl);
                    }
                    break;
                case 2:
                    if (MDL(mi).pos.z >= 1500.0f) {
                        lbl_1_bss_B88[i].active = 0;
                        Hu3DModelAttrSet(MDL(mi).modelId, 1);
                        lbl_1_bss_11C8.alive--;
                    }
                    break;
            }
        }
    }
}

// Moves the scrolling background models (0x55..0x5D).
void fn_1_9B8C(void)
{
    f32 t;
    f32 speed;
    f32 speed2;
    s16 i;
    s16 j;

    if (GS.unk26 == 0 && GS.mode >= 2) {
        Hu3DMotionSpeedSet(MDL(1).modelId, 4.0f);
        GS.unk26 = 1;
    }
    if (GS.mode >= 2) {
        speed2 = speed = 300.0f;
    } else {
        speed2 = speed = 100.0f;
    }
    for (i = 0x55, j = 0; i <= 0x57; i++, j++) {
        switch (lbl_1_bss_B74[j]) {
            case 4:
                break;
            case 0:
                MDL(i).pos.x = 0.0f;
                MDL(i).pos.y = 0.0f;
                MDL(i).pos.z = -36000.0f + 12000.0f * (f32) j;
                Hu3DModelAttrReset(MDL(i).modelId, 1);
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                Hu3DMotionSpeedSet(MDL(i).modelId, 1.5f);
                lbl_1_bss_B74[j] = 2;
                break;
            case 1:
                if ((MDL(i).pos.z += speed) >= -36000.0f) {
                    Hu3DMotionSpeedSet(MDL(i).modelId, 1.5f);
                }
                if ((t = Hu3DMotionTimeGet(MDL(i).modelId)) >= 50.0f) {
                    lbl_1_bss_B74[j]++;
                }
                break;
            case 2:
                if ((MDL(i).pos.z += speed) >= 1500.0f) {
                    MDL(i).pos.z = -36000.0f;
                    Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                    lbl_1_bss_B74[j] = 1;
                    if (GS.winner != 0) {
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                        MDL(i).pos.z = 1500.0f;
                        lbl_1_bss_B74[j] = 3;
                    } else if (GS.frame >= 0x6E0) {
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                        lbl_1_bss_B74[9] = 1;
                        MDL(i).pos.z = 1500.0f;
                        lbl_1_bss_B74[j] = 3;
                    }
                }
                if ((t = Hu3DMotionTimeGet(MDL(i).modelId)) >= 96.0f) {
                    Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                }
                break;
            case 3:
                if ((t = Hu3DMotionTimeGet(MDL(i).modelId)) >= 96.0f) {
                    Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                }
                if ((MDL(i).pos.z += speed) >= 1500.0f) {
                    Hu3DModelAttrSet(MDL(i).modelId, 1);
                    lbl_1_bss_B74[j]++;
                }
                break;
        }
    }
    if (lbl_1_bss_B74[9] != 0) {
        for (i = 0x58, j = 0; i <= 0x5D; i++, j++) {
            switch (lbl_1_bss_B74[j + 3]) {
                case 0:
                    MDL(i).pos.x = 0.0f;
                    MDL(i).pos.y = 0.0f;
                    MDL(i).pos.z = -36000.0f - 5000.0f * (f32) j;
                    Hu3DModelAttrReset(MDL(i).modelId, 1);
                    Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                    Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                    Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
                    lbl_1_bss_B74[j + 3]++;
                    break;
                case 1:
                    if ((MDL(i).pos.z += 300.0f) >= -36000.0f) {
                        Hu3DMotionSpeedSet(MDL(i).modelId, 1.5f);
                    }
                    if ((t = Hu3DMotionTimeGet(MDL(i).modelId)) >= 50.0f) {
                        lbl_1_bss_B74[j + 3]++;
                    }
                    break;
                case 2:
                    if ((MDL(i).pos.z += 300.0f) >= 1500.0f) {
                        lbl_1_bss_B74[j + 3]++;
                        if (i == 0x5D) {
                            GS.unk2A = 1;
                        }
                    }
                    if ((t = Hu3DMotionTimeGet(MDL(i).modelId)) >= 96.0f) {
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                    }
                    break;
                case 3:
                    if ((t = Hu3DMotionTimeGet(MDL(i).modelId)) >= 96.0f) {
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                    }
                    if ((MDL(i).pos.z += 300.0f) >= 37000.0f) {
                        Hu3DModelAttrSet(MDL(i).modelId, 1);
                        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
                    }
                    break;
            }
        }
    }
}

// Updates the effect slots of lbl_1_bss_214 (100 entries). Each effect drives a model and follows another one.
void fn_1_A758(void)
{
    s16 i;
    s16 j;
    s16 n;
    f32 t;

    for (i = 0; i < 100; i++) {
        if (lbl_1_bss_214[i].active == 0) {
            continue;
        }
        switch (lbl_1_bss_214[i].kind) {
            case 0:
                switch (lbl_1_bss_214[i].step) {
                    case 0:
                        lbl_1_bss_214[i].step = 1;
                        lbl_1_bss_214[i].mdl = 100;
                        lbl_1_bss_214[i].src = 0;
                        for (j = 0; j < 100; j++) {
                            if (lbl_1_bss_214[j].active == 0) {
                                lbl_1_bss_214[j].active = 1;
                                lbl_1_bss_214[j].step = 1;
                                lbl_1_bss_214[j].kind = 0;
                                lbl_1_bss_214[j].mdl = 0x65;
                                lbl_1_bss_214[j].src = 1;
                                break;
                            }
                        }
                        if (i > j) {
                            break;
                        }
                        // fallthrough
                    case 1:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000001);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1.0f);
                        lbl_1_bss_214[i].step++;
                        break;
                    case 2:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        if ((t = Hu3DMotionTimeGet(MDL(lbl_1_bss_214[i].mdl).modelId)) >= 49.0f) {
                            lbl_1_bss_214[i].step++;
                        }
                        break;
                    case 3:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        if ((t = Hu3DMotionTimeGet(MDL(lbl_1_bss_214[i].mdl).modelId)) >= 97.0f) {
                            Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 50.0f);
                        }
                        if (Hu3DModelAttrGet(MDL(lbl_1_bss_214[i].src + 0x21).modelId) & 1) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        } else {
                            Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        }
                        break;
                    case 4:
                        Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000004);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 50.0f);
                        lbl_1_bss_214[i].step++;
                        // fallthrough
                    case 5:
                        if ((t = Hu3DMotionTimeGet(MDL(lbl_1_bss_214[i].mdl).modelId)) <= 2.0f) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            lbl_1_bss_214[i].step++;
                        }
                        break;
                    case 6:
                        break;
                }
                break;
            case 1:
                switch (lbl_1_bss_214[i].step) {
                    case 0:
                        lbl_1_bss_214[i].step = 1;
                        lbl_1_bss_214[i].mdl = 0x66;
                        lbl_1_bss_214[i].src = 0;
                        for (j = 0; j < 100; j++) {
                            if (lbl_1_bss_214[j].active == 0) {
                                lbl_1_bss_214[j].active = 1;
                                lbl_1_bss_214[j].step = 1;
                                lbl_1_bss_214[j].kind = 1;
                                lbl_1_bss_214[j].mdl = 0x67;
                                lbl_1_bss_214[j].src = 1;
                                break;
                            }
                        }
                        if (i > j) {
                            break;
                        }
                        // fallthrough
                    case 1:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000001);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.7f);
                        lbl_1_bss_214[i].step++;
                        break;
                    case 2:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        if ((t = Hu3DMotionTimeGet(MDL(lbl_1_bss_214[i].mdl).modelId)) >= 98.0f) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            lbl_1_bss_214[i].active = 0;
                            lbl_1_bss_214[i].step = 0;
                        }
                        break;
                }
                break;
            case 2:
                switch (lbl_1_bss_214[i].step) {
                    case 0:
                        lbl_1_bss_214[i].step = 1;
                        lbl_1_bss_214[i].mdl = 0x68;
                        lbl_1_bss_214[i].src = 0;
                        for (j = 0; j < 100; j++) {
                            if (lbl_1_bss_214[j].active == 0) {
                                lbl_1_bss_214[j].active = 1;
                                lbl_1_bss_214[j].step = 1;
                                lbl_1_bss_214[j].kind = 2;
                                lbl_1_bss_214[j].mdl = 0x69;
                                lbl_1_bss_214[j].src = 1;
                                break;
                            }
                        }
                        if (i > j) {
                            break;
                        }
                        // fallthrough
                    case 1:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000001);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_214[i].mdl).modelId, 4.0f);
                        lbl_1_bss_214[i].step++;
                        break;
                    case 2:
                        if ((t = Hu3DMotionTimeGet(MDL(lbl_1_bss_214[i].mdl).modelId)) >= 97.0f) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            lbl_1_bss_214[i].active = 0;
                            lbl_1_bss_214[i].step = 0;
                        }
                        break;
                }
                break;
            case 3:
                switch (lbl_1_bss_214[i].step) {
                    case 4:
                        break;
                    case 0:
                        for (j = 0, n = 0; j < 100; j++) {
                            if (lbl_1_bss_214[j].active == 0) {
                                lbl_1_bss_214[j].active = 1;
                                lbl_1_bss_214[j].step = 2;
                                lbl_1_bss_214[j].f4 = 0;
                                lbl_1_bss_214[j].kind = 3;
                                lbl_1_bss_214[j].mdl = n + 0x6E;
                                lbl_1_bss_214[j].src = 0;
                                n++;
                            }
                            if (n >= 0x32) {
                                break;
                            }
                        }
                        lbl_1_bss_214[i].f4 = 0;
                        lbl_1_bss_214[i].src = 0;
                        lbl_1_bss_214[i].step++;
                        break;
                    case 1:
                        if (lbl_1_bss_214[i].f4++ > 1) {
                            for (j = 0, n = 0; j < 100; j++) {
                                if (lbl_1_bss_214[j].active != 0 && lbl_1_bss_214[j].f4 == 0 && lbl_1_bss_214[j].kind == 3 && lbl_1_bss_214[j].step == 2) {
                                    if (lbl_1_bss_214[i].src == 0) {
                                        lbl_1_bss_214[j].f4 = 1;
                                        lbl_1_bss_214[j].src = n;
                                    } else {
                                        lbl_1_bss_214[j].f4 = 1;
                                        lbl_1_bss_214[j].src = (lbl_1_bss_214[i].src - 1) ^ 1;
                                        n = 1;
                                    }
                                    n++;
                                }
                                if (n >= 2) {
                                    break;
                                }
                            }
                            lbl_1_bss_214[i].f4 = 0;
                        }
                        break;
                    case 2:
                        if (lbl_1_bss_214[i].f4 != 0) {
                            MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                            MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                            Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000001);
                            Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.0f);
                            Hu3DMotionSpeedSet(MDL(lbl_1_bss_214[i].mdl).modelId, 8.0f);
                            lbl_1_bss_214[i].f14 = 0.0f;
                            lbl_1_bss_214[i].step++;
                        }
                        break;
                    case 3:
                        if (Hu3DModelAttrGet(MDL(lbl_1_bss_214[i].src + 0x21).modelId) & 1) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        } else {
                            Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        }
                        MDL(lbl_1_bss_214[i].mdl).pos.z += 10.0f;
                        if ((lbl_1_bss_214[i].f14 += 1.0f) >= 12.5f) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            lbl_1_bss_214[i].f4 = 0;
                            lbl_1_bss_214[i].step = 2;
                        }
                        break;
                }
                break;
            case 4:
                switch (lbl_1_bss_214[i].step) {
                    case 0:
                        lbl_1_bss_214[i].step = 1;
                        lbl_1_bss_214[i].mdl = 0x6A;
                        lbl_1_bss_214[i].src = 0;
                        for (j = 0; j < 100; j++) {
                            if (lbl_1_bss_214[j].active == 0) {
                                lbl_1_bss_214[j].active = 1;
                                lbl_1_bss_214[j].step = 1;
                                lbl_1_bss_214[j].kind = 4;
                                lbl_1_bss_214[j].mdl = 0x6B;
                                lbl_1_bss_214[j].src = 1;
                                break;
                            }
                        }
                        if (i > j) {
                            break;
                        }
                        // fallthrough
                    case 1:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000001);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1.0f);
                        lbl_1_bss_214[i].step++;
                        break;
                    case 2:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        if (Hu3DModelAttrGet(MDL(lbl_1_bss_214[i].src + 0x21).modelId) & 1) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        } else {
                            Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        }
                        break;
                    case 3:
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).rot = MDL(lbl_1_bss_214[i].src + 0x21).rot;
                        break;
                }
                break;
            case 6:
                switch (lbl_1_bss_214[i].step) {
                    case 0:
                        lbl_1_bss_214[i].mdl = lbl_1_bss_214[i].src + 0x6C;
                        MDL(lbl_1_bss_214[i].mdl).pos = MDL(lbl_1_bss_214[i].src + 0x21).pos;
                        MDL(lbl_1_bss_214[i].mdl).pos.z += 130.0f;
                        Hu3DModelAttrReset(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                        Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0x40000001);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_214[i].mdl).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_214[i].mdl).modelId, 8.0f);
                        lbl_1_bss_214[i].step++;
                        // fallthrough
                    case 1:
                        MDL(lbl_1_bss_214[i].mdl).pos.x = MDL(lbl_1_bss_214[i].src + 0x21).pos.x + 80.0 * cos(3.141592653589793 * lbl_1_bss_214[i].f0C / 180.0);
                        MDL(lbl_1_bss_214[i].mdl).pos.y = (30.0f + MDL(lbl_1_bss_214[i].src + 0x21).pos.y) + 80.0 * sin(3.141592653589793 * lbl_1_bss_214[i].f10 / 180.0);
                        if ((t = Hu3DMotionTimeGet(MDL(lbl_1_bss_214[i].mdl).modelId)) >= 90.0f) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            lbl_1_bss_214[i].active = 0;
                        }
                        break;
                }
                break;
            case 7:
                switch (lbl_1_bss_214[i].step) {
                    case 0:
                        Hu3DModelAttrReset(MDL(0xA0).modelId, 1);
                        Hu3DModelAttrReset(MDL(0xA0).modelId, 0x40000001);
                        Hu3DMotionTimeSet(MDL(0xA0).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(0xA0).modelId, 1.0f);
                        lbl_1_bss_214[i].step++;
                        // fallthrough
                    case 1:
                        if ((t = Hu3DMotionTimeGet(MDL(0xA0).modelId)) >= 50.0f) {
                            Hu3DMotionSpeedSet(MDL(0xA0).modelId, 4.0f);
                            lbl_1_bss_214[i].step++;
                        }
                        break;
                    case 2:
                        MDL(0xA0).pos = lbl_1_bss_8->target;
                        if ((t = Hu3DMotionTimeGet(MDL(0xA0).modelId)) >= 94.0f) {
                            Hu3DMotionTimeSet(MDL(0xA0).modelId, 50.0f);
                        }
                        break;
                    case 3:
                        Hu3DMotionSpeedSet(MDL(0xA0).modelId, 0.5f);
                        GS.unk17C = 4.0f;
                        lbl_1_bss_214[i].step++;
                        // fallthrough
                    case 4:
                        if ((GS.unk17C -= 0.035f) <= 0.5f) {
                            GS.unk17C = 0.5f;
                        }
                        Hu3DMotionSpeedSet(MDL(1).modelId, GS.unk17C);
                        if ((t = Hu3DMotionTimeGet(MDL(0xA0).modelId)) >= 148.0f) {
                            Hu3DModelAttrSet(MDL(0xA0).modelId, 1);
                            lbl_1_bss_214[i].step++;
                        }
                        break;
                }
                break;
        }
    }
}

void fn_1_CFB8(void)
{
    s16 sp8 = 0;
    s16 grp[3][2] = { { 2, 0 }, { 6, 4 }, { 0xA, 8 } };
    s16 rng[4][4] = { { 3000, 1000, 2000, -1000 }, { 3000, -4000, 2000, -1000 }, { 1000, -500, 500, 1000 }, { 1000, -500, 100, -2000 } };
    f32 speed;
    f32 speed2;
    s16 i;
    s16 j;
    s16 k;
    s16 m;
    s16 e;
    s16 r;
    s16 r2;
    s16 side;

    if (GS.mode >= 2) {
        speed = 200.0f;
    } else {
        speed = 66.666664f;
    }
    switch (lbl_1_bss_C.st204) {
        case 0:
            for (i = 0x12, j = 0; i <= 0x15; i++, j++) {
                MDL(i).pos.x = 0.0f;
                MDL(i).pos.y = 0.0f;
                MDL(i).pos.z = 0.0f;
                MDL(i).rot.x = 0.0f;
                MDL(i).rot.y = 90.0f * (f32) j;
                MDL(i).rot.z = 0.0f;
                Hu3DModelLayerSet(MDL(i).modelId, 1);
                Hu3DModelAttrReset(MDL(i).modelId, 1);
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(i).modelId, 25.0f * (f32) j);
                Hu3DMotionSpeedSet(MDL(i).modelId, 0.5f);
            }
            for (i = 0x16, j = 0; i <= 0x19; i++, j++) {
                MDL(i).pos.x = 0.0f;
                MDL(i).pos.y = 0.0f;
                MDL(i).pos.z = 0.0f;
                MDL(i).rot.x = 0.0f;
                MDL(i).rot.y = 45.0f + 90.0f * (f32) j;
                MDL(i).rot.z = 0.0f;
                Hu3DModelLayerSet(MDL(i).modelId, 1);
                Hu3DModelAttrReset(MDL(i).modelId, 1);
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(i).modelId, 25.0f * (f32) j);
                Hu3DMotionSpeedSet(MDL(i).modelId, 0.5f);
            }
            lbl_1_bss_C.st204++;
            // fallthrough
        case 1:
            for (i = 0x12; i <= 0x19; i++) {
                MDL(i).rot.y -= 0.01f;
            }
            break;
    }
    switch (lbl_1_bss_C.st124) {
        case 0:
            for (i = 0xE, j = 0; i <= 0x11; i++, j++) {
                MDL(i).pos.x = (f32) frandmod(0x5DC) - 750.0f;
                MDL(i).pos.y = (f32) frandmod(0x5DC) - 750.0f;
                MDL(i).pos.z = -37000.0f + 9000.0f * (f32) j;
                Hu3DModelLayerSet(MDL(i).modelId, 2);
                Hu3DModelAttrReset(MDL(i).modelId, 1);
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
            }
            lbl_1_bss_C.st124++;
            // fallthrough
        case 1:
            for (i = 0xE, j = 0; i <= 0x11; i++, j++) {
                if (Hu3DMotionTimeGet(MDL(i).modelId) >= 97.0f) {
                    Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                }
                if ((MDL(i).pos.z += speed) >= 1500.0f) {
                    MDL(i).pos.x = (f32) frandmod(0x5DC) - 750.0f;
                    MDL(i).pos.y = (f32) frandmod(0x5DC) - 750.0f;
                    MDL(i).pos.z = -37000.0f;
                    Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                    Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
                    if (GS.winner != 0 || GS.frame >= 0x708) {
                        Hu3DModelAttrSet(MDL(i).modelId, 1);
                    }
                }
            }
            break;
    }
    switch (lbl_1_bss_C.st8) {
        case 3:
            break;
        case 0:
            for (i = 2, j = 0; i <= 0xD; i++, j++) {
                Hu3DModelLayerSet(MDL(i).modelId, 2);
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
            }
            for (k = 0; k < 10; k++) {
                r = frandmod(3);
                m = grp[r][0];
                e = grp[r][1];
                while (e <= grp[r][1] + 3) {
                    if (lbl_1_bss_C.bg[e].active == 0) {
                        lbl_1_bss_C.bg[e].active = 1;
                        lbl_1_bss_C.bg[e].step = 0;
                        lbl_1_bss_C.bg[e].ang = (f32) frandmod(0x168);
                        r2 = frandmod(4);
                        MDL(m).pos.x = (f32) (s16) (rng[r2][1] + frandmod(rng[r2][0]));
                        MDL(m).pos.y = (f32) (s16) (rng[r2][3] + frandmod(rng[r2][2]));
                        MDL(m).pos.z = -37000.0f + 4000.0f * (f32) k;
                        lbl_1_bss_C.bg[e].baseY = (f32) MDL(m).pos.y;
                        Hu3DModelAttrReset(MDL(m).modelId, 1);
                        Hu3DMotionTimeSet(MDL(m).modelId, 50.0f);
                        Hu3DMotionSpeedSet(MDL(m).modelId, 1.0f);
                        break;
                    } else {
                        m++;
                        e++;
                    }
                }
            }
            lbl_1_bss_C.st8++;
            // fallthrough
        case 1:
            if (GS.mode >= 2) {
                lbl_1_bss_C.timerA = 0xA;
            } else {
                lbl_1_bss_C.timerA = frandmod(0xA) + 0x3C;
            }
            lbl_1_bss_C.st8++;
            // fallthrough
        case 2:
            if (GS.winner != 0 || GS.frame >= 0x708) {
                lbl_1_bss_C.st8++;
            } else if (lbl_1_bss_C.timerA-- <= 0) {
                do {
                    r = frandmod(3);
                } while (lbl_1_bss_C.usedA[r] != 0);
                lbl_1_bss_C.usedA[r] = 1;
                if (lbl_1_bss_C.usedA[0] != 0 && lbl_1_bss_C.usedA[1] != 0 && lbl_1_bss_C.usedA[2] != 0) {
                    lbl_1_bss_C.usedA[2] = lbl_1_bss_C.usedA[1] = lbl_1_bss_C.usedA[0] = 0;
                }
                m = grp[r][0];
                e = grp[r][1];
                while (e <= grp[r][1] + 3) {
                    if (lbl_1_bss_C.bg[e].active == 0) {
                        lbl_1_bss_C.bg[e].active = 1;
                        lbl_1_bss_C.bg[e].step = 0;
                        lbl_1_bss_C.bg[e].ang = (f32) frandmod(0x168);
                        do {
                            r2 = frandmod(4);
                        } while (lbl_1_bss_C.usedB[r2] != 0);
                        lbl_1_bss_C.usedB[r2] = 1;
                        if (lbl_1_bss_C.usedB[0] != 0 && lbl_1_bss_C.usedB[1] != 0 && lbl_1_bss_C.usedB[2] != 0
                            && lbl_1_bss_C.usedB[3] != 0) {
                            lbl_1_bss_C.usedB[3] = lbl_1_bss_C.usedB[2] = lbl_1_bss_C.usedB[1] = lbl_1_bss_C.usedB[0] = 0;
                        }
                        MDL(m).pos.x = (f32) (s16) (rng[r2][1] + frandmod(rng[r2][0]));
                        MDL(m).pos.y = (f32) (s16) (rng[r2][3] + frandmod(rng[r2][2]));
                        MDL(m).pos.z = -37000.0f;
                        lbl_1_bss_C.bg[e].baseY = (f32) MDL(m).pos.y;
                        Hu3DModelAttrReset(MDL(m).modelId, 1);
                        Hu3DMotionTimeSet(MDL(m).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(m).modelId, 1.0f);
                        break;
                    } else {
                        m++;
                        e++;
                    }
                }
                lbl_1_bss_C.st8 = 1;
            }
            break;
    }
    for (i = 2, j = 0; i <= 0xD; i++, j++) {
        if (lbl_1_bss_C.bg[j].active != 0) {
            switch (lbl_1_bss_C.bg[j].step) {
                case 0:
                    if (Hu3DMotionTimeGet(MDL(i).modelId) >= 97.0f) {
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                    }
                    lbl_1_bss_C.bg[j].ang += 0.5f;
                    if ((MDL(i).pos.z += speed) >= 1500.0f) {
                        if (GS.winner != 0 || GS.frame >= 0x708) {
                            lbl_1_bss_C.bg[j].step++;
                        } else {
                            lbl_1_bss_C.bg[j].active = 0;
                            Hu3DModelAttrSet(MDL(i).modelId, 1);
                            Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                            Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
                        }
                    }
                    break;
                case 1:
                    if (Hu3DMotionTimeGet(MDL(i).modelId) >= 97.0f) {
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                    }
                    if ((MDL(i).pos.z += speed) >= 1500.0f) {
                        lbl_1_bss_C.bg[j].active = 0;
                        Hu3DModelAttrSet(MDL(i).modelId, 1);
                    }
                    break;
            }
        }
    }
    switch (lbl_1_bss_C.st10C) {
        case 2:
            break;
        case 0:
            MDL(0x1C).pos.x = 16000.0f;
            MDL(0x1C).pos.y = 1000.0f;
            MDL(0x1C).pos.z = -30000.0f;
            MDL(0x1C).rot.x = 0.0f;
            MDL(0x1C).rot.y = -90.0f;
            MDL(0x1C).rot.z = 0.0f;
            Hu3DModelAttrReset(MDL(0x1C).modelId, 1);
            Hu3DModelAttrSet(MDL(0x1C).modelId, 0x40000001);
            Hu3DModelLayerSet(MDL(0x1C).modelId, 2);
            Hu3DMotionTimeSet(MDL(0x1C).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(0x1C).modelId, 2.0f);
            for (i = 0x1D, j = 0; i <= 0x20; i++, j++) {
                Hu3DModelLayerSet(MDL(i).modelId, 2);
            }
            lbl_1_bss_C.st10C++;
            // fallthrough
        case 1:
            if (GS.mode >= 2) {
                speed2 = 50.0f;
            } else {
                speed2 = 10.0f;
            }
            MDL(0x1C).pos.x -= 19.0f;
            MDL(0x1C);
            MDL(0x1C).pos.z += speed2;
            if ((f32) lbl_1_bss_C.timer10E++ >= 30.0f) {
                for (i = 0x1D, j = 0; i <= 0x20; i++, j++) {
                    if (lbl_1_bss_C.fl[j].active == 0) {
                        lbl_1_bss_C.fl[j].active = 1;
                        lbl_1_bss_C.fl[j].step = 0;
                        MDL(i).pos.x = 150.0f + MDL(0x1C).pos.x;
                        MDL(i).pos.y = MDL(0x1C).pos.y;
                        MDL(i).pos.z = MDL(0x1C).pos.z;
                        Hu3DModelAttrReset(MDL(i).modelId, 1);
                        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
                        break;
                    }
                }
                lbl_1_bss_C.timer10E = 0;
            }
            if (MDL(0x1C).pos.z >= 36000.0f) {
                Hu3DModelAttrSet(MDL(0x1C).modelId, 1);
                lbl_1_bss_C.st10C++;
            }
            break;
        case 3:
            MDL(0x1C).pos.x -= 10.0f;
            if ((f32) lbl_1_bss_C.timer10E++ >= 30.0f) {
                for (i = 0x1D, j = 0; i <= 0x20; i++, j++) {
                    if (lbl_1_bss_C.fl[j].active == 0) {
                        lbl_1_bss_C.fl[j].active = 1;
                        lbl_1_bss_C.fl[j].step = 0;
                        MDL(i).pos.x = 150.0f + MDL(0x1C).pos.x;
                        MDL(i).pos.y = MDL(0x1C).pos.y;
                        MDL(i).pos.z = MDL(0x1C).pos.z;
                        Hu3DModelAttrReset(MDL(i).modelId, 1);
                        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                        Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
                        break;
                    }
                }
                lbl_1_bss_C.timer10E = 0;
            }
            break;
    }
    for (i = 0x1D, j = 0; i <= 0x20; i++, j++) {
        if (lbl_1_bss_C.fl[j].active != 0) {
            switch (lbl_1_bss_C.fl[j].step) {
                case 0:
                    if (GS.mode >= 2) {
                        speed2 = 50.0f;
                    } else {
                        speed2 = 10.0f;
                    }
                    MDL(i).pos.z += speed2;
                    if (Hu3DMotionTimeGet(MDL(i).modelId) >= 97.0f) {
                        lbl_1_bss_C.fl[j].active = 0;
                        Hu3DModelAttrSet(MDL(i).modelId, 1);
                    }
                    break;
            }
        }
    }
    switch (lbl_1_bss_C.st128) {
        case 4:
            break;
        case 0:
            for (i = 0x60, j = 0; i <= 0x63; i++, j++) {
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
                Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
            }
            lbl_1_bss_C.st128++;
            // fallthrough
        case 1:
            if (GS.mode >= 1) {
                lbl_1_bss_C.st128++;
            }
            break;
        case 2:
            lbl_1_bss_C.timer12A = 0xC8;
            lbl_1_bss_C.st128++;
            break;
        case 3:
            if (GS.winner != 0 || GS.frame >= 0x708) {
                lbl_1_bss_C.st128 = 3;
            } else if (lbl_1_bss_C.timer12A-- <= 0) {
                do {
                    r = frandmod(4);
                    m = r + 0x60;
                } while (lbl_1_bss_C.usedC[r] != 0);
                lbl_1_bss_C.usedC[r] = 1;
                if (lbl_1_bss_C.usedC[0] != 0 && lbl_1_bss_C.usedC[1] != 0 && lbl_1_bss_C.usedC[2] != 0
                    && lbl_1_bss_C.usedC[3] != 0) {
                    lbl_1_bss_C.usedC[3] = lbl_1_bss_C.usedC[2] = lbl_1_bss_C.usedC[1] = lbl_1_bss_C.usedC[0] = 0;
                }
                if (lbl_1_bss_C.fish[r].active == 0) {
                    side = frandmod(2);
                    lbl_1_bss_C.fish[r].active = 1;
                    lbl_1_bss_C.fish[r].step = 0;
                    if (side != 0) {
                        MDL(m).pos.x = 600.0f + (f32) frandmod(0x64);
                    } else {
                        MDL(m).pos.x = (f32) frandmod(0x64) - 700.0f;
                    }
                    MDL(m).pos.y = (f32) frandmod(0x3E8) - 500.0f;
                    MDL(m).pos.z = -30000.0f;
                    lbl_1_bss_C.fish[r].baseY = (f32) MDL(m).pos.y;
                    lbl_1_bss_C.fish[r].phase = 0.0f;
                    if (side != 0) {
                        MDL(m).rot.y = 225.0f;
                    } else {
                        MDL(m).rot.y = 135.0f;
                    }
                    Hu3DModelAttrReset(MDL(m).modelId, 1);
                }
                lbl_1_bss_C.st128 = 1;
            }
            break;
    }
    for (i = 0x60, j = 0; i <= 0x63; i++, j++) {
        if (lbl_1_bss_C.fish[j].active != 0) {
            switch (lbl_1_bss_C.fish[j].step) {
                case 0:
                    lbl_1_bss_C.fish[j].phase += 3.0f;
                    MDL(i).pos.y = (f32) ((f64) lbl_1_bss_C.fish[j].baseY + 50.0 * sin(3.141592653589793 * lbl_1_bss_C.fish[j].phase / 180.0));
                    if ((MDL(i).pos.z += 50.0f) >= 1500.0f) {
                        side = frandmod(2);
                        if (side != 0) {
                            MDL(i).rot.y = 225.0f;
                            MDL(i).pos.x = 600.0f + (f32) frandmod(0x64);
                        } else {
                            MDL(i).rot.y = 135.0f;
                            MDL(i).pos.x = (f32) frandmod(0x64) - 700.0f;
                        }
                        MDL(i).pos.y = (f32) frandmod(0x3E8) - 500.0f;
                        MDL(i).pos.z = -30000.0f;
                        lbl_1_bss_C.fish[j].baseY = (f32) MDL(i).pos.y;
                        lbl_1_bss_C.fish[j].phase = 0.0f;
                        if (GS.winner != 0 || GS.frame >= 0x4B0) {
                            Hu3DModelAttrSet(MDL(i).modelId, 1);
                            MDL(i).pos.z = 1500.0f;
                            lbl_1_bss_C.fish[j].step = 2;
                        }
                    }
                    if (GS.winner != 0 || GS.frame >= 0x7D0) {
                        lbl_1_bss_C.fish[j].rotY = (f32) MDL(i).rot.y;
                        lbl_1_bss_C.fish[j].step++;
                    }
                    break;
                case 1:
                    lbl_1_bss_C.fish[j].phase += 3.0f;
                    MDL(i).pos.y = (f32) ((f64) lbl_1_bss_C.fish[j].baseY + 50.0 * sin(3.141592653589793 * lbl_1_bss_C.fish[j].phase / 180.0));
                    if ((MDL(i).pos.z += 50.0f) >= 1500.0f) {
                        lbl_1_bss_C.fish[j].vz += 0.3f;
                        MDL(i).pos.z += lbl_1_bss_C.fish[j].vz;
                        if (MDL(i).pos.z >= 50000.0f) {
                            Hu3DModelAttrSet(MDL(i).modelId, 1);
                            lbl_1_bss_C.fish[j].step++;
                        }
                    }
                    break;
                case 2:
                    break;
            }
        }
    }
}

s16 fn_1_FB2C(void)
{
    s16 ret;
    Vec *pos;

    pos = &MDL(0x5F).pos;
    ret = 0;
    switch (lbl_1_bss_11E4.step) {
        case 0:
            lbl_1_bss_11E4.vx = 2.5f;
            lbl_1_bss_11E4.vy = -4.0f;
            lbl_1_bss_11E4.ax = -0.15f;
            lbl_1_bss_11E4.ay = 0.1f;
            Hu3DMotionSpeedSet(MDL(0x21).modelId, 3.0f);
            Hu3DMotionSpeedSet(MDL(0x22).modelId, 3.0f);
            lbl_1_bss_11E4.step++;
            // fallthrough
        case 1:
            pos->x += lbl_1_bss_11E4.vx;
            pos->y += lbl_1_bss_11E4.vy;
            lbl_1_bss_11E4.vx += lbl_1_bss_11E4.ax;
            lbl_1_bss_11E4.vy += lbl_1_bss_11E4.ay;
            if (pos->x < -1000.0f) {
                Hu3DModelHookReset(MDL(0x5F).modelId);
                Hu3DModelAttrSet(MDL(0x5E).modelId, 1);
                Hu3DModelAttrSet(MDL(0x5F).modelId, 1);
                lbl_1_bss_11E4.step++;
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_FD64(void)
{
    s16 ret = 0;
    s32 r = 0;
    s16 i;
    Vec *pos;
    f32 spd;

    pos = &MDL(0x5F).pos;
    pos->y = 20.0 * sin(3.141592653589793 * lbl_1_bss_11E4.angle / 180.0);
    lbl_1_bss_11E4.angle += 2.5f;
    switch (lbl_1_bss_11E4.step) {
        case 0:
            MDL(0x21).pos.x = -200.0f;
            MDL(0x21).pos.y = -100.0f;
            MDL(0x21).pos.z = 1400.0f;
            MDL(0x22).pos.x = 200.0f;
            MDL(0x22).pos.y = -100.0f;
            MDL(0x22).pos.z = 1400.0f;
            lbl_1_bss_11E4.step++;
            // fallthrough
        case 1:
            if (lbl_1_bss_11E4.timer++ > 0x78) {
                lbl_1_bss_11E4.timer = 0;
                lbl_1_bss_11E4.step++;
            }
            break;
        case 2:
            spd = 90.0f;
            r += fn_1_1898(&MDL(0x21).pos.z, spd, 1400.0f, 0.0f);
            r += fn_1_1898(&MDL(0x22).pos.z, spd, 1400.0f, 0.0f);
            if (r == 0) {
                Hu3DMotionSpeedSet(MDL(0x5E).modelId, 1.0f);
                Hu3DModelAttrReset(MDL(0x5E).modelId, 0x40000001);
                for (i = 0; i < 100; i++) {
                    if (lbl_1_bss_214[i].active == 0) {
                        lbl_1_bss_214[i].active = 1;
                        lbl_1_bss_214[i].step = 0;
                        lbl_1_bss_214[i].kind = 0;
                        lbl_1_bss_214[i].mdl = 0;
                        break;
                    }
                }
                for (i = 0; i < 100; i++) {
                    if (lbl_1_bss_214[i].active == 0) {
                        lbl_1_bss_214[i].active = 1;
                        lbl_1_bss_214[i].step = 0;
                        lbl_1_bss_214[i].kind = 1;
                        lbl_1_bss_214[i].mdl = 0;
                        break;
                    }
                }
                omVibrate(W->pl[0].plIdx, 0x8C, 6, 6);
                omVibrate(W->pl[1].plIdx, 0x8C, 6, 6);
                fn_1_2BD8(2, 0x7F, 64.0f + 0.05818182f * MDL(0x21).pos.x);
                fn_1_2BD8(3, 0x7F, 64.0f + 0.05818182f * MDL(0x22).pos.x);
                lbl_1_bss_11E4.timer = 0;
                lbl_1_bss_11E4.step++;
            }
            break;
        case 3:
            if (lbl_1_bss_11E4.timer == 1 || lbl_1_bss_11E4.timer == 0x3C) {
                fn_1_2B10(0);
            } else if (lbl_1_bss_11E4.timer == 0x78) {
                fn_1_2B10(1);
            }
            if (lbl_1_bss_11E4.timer++ > 0x8C) {
                fn_1_2D40(2, 0x1F40);
                fn_1_2D40(3, 0x1F40);
                lbl_1_bss_11E4.timer = 0;
                ret = 1;
            }
            break;
    }
    MDL(0xA9).pos = MDL(0x21).pos;
    MDL(0xAA).pos = MDL(0x22).pos;
    return ret;
}

s32 fn_1_103D8(s16 arg0)
{
    Vec *pos = &MDL(arg0 + 0x21).pos;
    Vec *rot = &MDL(arg0 + 0x21).rot;
    s32 ret = 1;
    f32 tbl[8][2] = {
        { 2.0f, 0.0f },
        { 2.0f, 0.0f },
        { -2.0f, 0.0f },
        { -2.0f, 0.0f },
        { 0.0f, 2.0f },
        { 0.0f, 2.0f },
        { 0.0f, -2.0f },
        { 0.0f, -2.0f },
    };
    Vec v;
    s16 i;
    s32 pan;
    f32 x;

    {
        switch (GS.st2) {
            case 0:
                lbl_1_bss_120C[arg0].ax = -0.012f;
                lbl_1_bss_120C[arg0].ay = 0.015f;
                lbl_1_bss_120C[arg0].unk8 = 0;
                omVibrate(W->pl[arg0].plIdx, 0x7D0, 6, 6);
                fn_1_2B10(8);
                fn_1_2D40(arg0 + 2, 0);
                x = 0.05818182f * MDL(arg0 + 0xA9).pos.x;
                pan = 64.0f + x;
                CharFXPlayVolPan(W->pl[arg0].charNo, 0x1F9, 0x7F, pan);
                GS.st2++;
                // fallthrough
            case 1:
                lbl_1_bss_120C[arg0].vx += lbl_1_bss_120C[arg0].ax;
                lbl_1_bss_120C[arg0].vy += lbl_1_bss_120C[arg0].ay;
                pos->y += lbl_1_bss_120C[arg0].vx;
                pos->z += lbl_1_bss_120C[arg0].vy;
                if (lbl_1_bss_120C[arg0].unk8++ > 0x1E) {
                    for (i = 0; i < 100; i++) {
                        if (lbl_1_bss_214[i].active != 0 && lbl_1_bss_214[i].kind == 0 && arg0 == lbl_1_bss_214[i].src) {
                            lbl_1_bss_214[i].step = 4;
                        }
                        if (lbl_1_bss_214[i].active != 0 && lbl_1_bss_214[i].kind == 3 && lbl_1_bss_214[i].step == 1) {
                            lbl_1_bss_214[i].src = arg0 + 1;
                        }
                        if (lbl_1_bss_214[i].active != 0 && lbl_1_bss_214[i].kind == 4 && arg0 == lbl_1_bss_214[i].src) {
                            Hu3DModelAttrSet(MDL(lbl_1_bss_214[i].mdl).modelId, 1);
                            lbl_1_bss_214[i].step = 3;
                        }
                    }
                    lbl_1_bss_120C[arg0].unk8 = 0;
                    GS.st2 = 4;
                }
                break;
            case 4:
                lbl_1_bss_120C[arg0].vx += lbl_1_bss_120C[arg0].ax;
                lbl_1_bss_120C[arg0].vy += lbl_1_bss_120C[arg0].ay;
                pos->y += lbl_1_bss_120C[arg0].vx;
                pos->z += lbl_1_bss_120C[arg0].vy;
                if (lbl_1_bss_120C[arg0].unk8++ >= 0x30) {
                    lbl_1_bss_120C[arg0].ax = -0.08f;
                    lbl_1_bss_120C[arg0].ay = 0.08f;
                    lbl_1_bss_120C[arg0].unk8 = 0;
                    GS.st2++;
                }
                break;
            case 5:
                lbl_1_bss_120C[arg0].vx += lbl_1_bss_120C[arg0].ax;
                lbl_1_bss_120C[arg0].vy += lbl_1_bss_120C[arg0].ay;
                pos->y += lbl_1_bss_120C[arg0].vx;
                pos->z += lbl_1_bss_120C[arg0].vy;
                if (pos->y <= -1000.0f) {
                    omVibrate(W->pl[arg0].plIdx, 1, 6, 6);
                    fn_1_2E60(arg0 + 2, 0x3E8);
                    GS.st2++;
                }
                break;
            case 6:
                lbl_1_bss_120C[arg0].vx += lbl_1_bss_120C[arg0].ax;
                lbl_1_bss_120C[arg0].vy += lbl_1_bss_120C[arg0].ay;
                pos->y += lbl_1_bss_120C[arg0].vx;
                pos->z += lbl_1_bss_120C[arg0].vy;
                if (pos->y <= -6000.0f) {
                    GS.st2++;
                }
                break;
            case 7:
                ret = 0;
                break;
        }
    }
    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    v.y -= 20.5f;
    v.z += 112.0f;
    fn_1_25D8(&v);
    MDL(arg0 + 0x21).pos.y += tbl[GS.unk178][0];
    MDL(arg0 + 0x21).pos.y += tbl[GS.unk178][1];
    if (++GS.unk178 >= 8) {
        GS.unk178 = 0;
    }
    MDL(arg0 + 0xA9).pos = MDL(arg0 + 0x21).pos;
    return ret;
}

s16 fn_1_10E20(void)
{
    Vec v;
    s16 ret = 0;
    s16 cnt = 0;
    s16 ok = 0;
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_data_33C[i] == 0) {
            lbl_1_bss_120C[i].tgt.x = -200.0f + 400.0f * (f32) i;
            lbl_1_bss_120C[i].tgt.y = 0.0f;
            lbl_1_bss_120C[i].unk2FC = 0;
            lbl_1_bss_120C[i].unk2FE = 0;
            lbl_1_bss_120C[i].unk320 = 5.0f;
            lbl_1_bss_120C[i].unk324 = 56.0f;
            lbl_1_bss_120C[i].unk302 = 0;
            lbl_1_bss_120C[i].unk304 = 0;
            lbl_1_bss_120C[i].unkE = 1;
            GS.unk148 = 0;
            lbl_1_data_33C[i] = 1;
        }
        memset(&W->pl[i].btn, 0, 0x14);
        lbl_1_bss_120C[i].aiBtn = 0;
        lbl_1_bss_120C[i].aiBtnDown = 0;
        lbl_1_bss_120C[i].aiStkX = 0;
        lbl_1_bss_120C[i].aiStkY = 0;
        switch (lbl_1_bss_120C[i].unkA) {
            case 0:
                ok = fn_1_16958(i);
                if (ok != 0) {
                    cnt++;
                }
                break;
        }
        W->pl[i].btn = lbl_1_bss_120C[i].aiBtn;
        W->pl[i].btnDown = lbl_1_bss_120C[i].aiBtnDown;
        W->pl[i].stkX = (s8) lbl_1_bss_120C[i].aiStkX;
        W->pl[i].stkY = (s8) lbl_1_bss_120C[i].aiStkY;
        if (lbl_1_bss_120C[i].unkA == 0 && MDL(i + 0xA9).pos.x == lbl_1_bss_120C[i].lastPos.x
            && MDL(i + 0xA9).pos.y == lbl_1_bss_120C[i].lastPos.y) {
            lbl_1_bss_120C[i].unk50++;
        } else {
            lbl_1_bss_120C[i].unk50 = 0;
        }
        if (i == 0) {
            if (lbl_1_bss_120C[i].unk50 >= 0x3C && GS.unk34 != 0) {
                lbl_1_bss_120C[i].tgt.x += 50.0f;
                lbl_1_bss_120C[i].tgt.y += 50.0f;
            } else {
                lbl_1_bss_120C[i].tgt.x = -200.0f;
                lbl_1_bss_120C[i].tgt.y = 0.0f;
            }
        }
        lbl_1_bss_120C[i].lastPos = MDL(i + 0xA9).pos;
    }
    if ((-200.0f - MDL(0x21).pos.x) > 0.0f) {
        v.x = -200.0f - MDL(0x21).pos.x;
    } else {
        v.x = -1.0f * (-200.0f - MDL(0x21).pos.x);
    }
    if (-MDL(0x21).pos.y > 0.0f) {
        v.y = -MDL(0x21).pos.y;
    } else {
        v.y = -1.0f * -MDL(0x21).pos.y;
    }
    v.z = sqrt(v.x * v.x + v.y * v.y);
    if (v.z <= 30.0f) {
        if ((200.0f - MDL(0x22).pos.x) > 0.0f) {
            v.x = 200.0f - MDL(0x22).pos.x;
        } else {
            v.x = -1.0f * (200.0f - MDL(0x22).pos.x);
        }
        if (-MDL(0x22).pos.y > 0.0f) {
            v.y = -MDL(0x22).pos.y;
        } else {
            v.y = -1.0f * -MDL(0x22).pos.y;
        }
        v.z = sqrt(v.x * v.x + v.y * v.y);
        if (v.z <= 30.0f) {
            cnt = 2;
        }
    }
    if (cnt == 2) {
        lbl_1_bss_120C[0].unkE = 0;
        lbl_1_bss_120C[1].unkE = 0;
        GS.unk148 = 1;
        ret = 1;
    } else {
        lbl_1_bss_120C[0].unkE = 1;
        lbl_1_bss_120C[1].unkE = 1;
        GS.unk148 = 0;
    }
    return ret;
}

s32 fn_1_119EC(void)
{
    s16 i;
    s32 ret = 0;
    Vec *pos;

    switch (GS.st2) {
        case 0:
            for (i = 0; i < 2; i++) {
                lbl_1_bss_120C[i].ax = -0.07f;
                lbl_1_bss_120C[i].ay = 0.05f;
            }
            GS.st2++;
            // fallthrough
        case 1:
            for (i = 0; i < 2; i++) {
                pos = &MDL(i + 0x21).pos;
                lbl_1_bss_120C[i].vx += lbl_1_bss_120C[i].ax;
                lbl_1_bss_120C[i].vy += lbl_1_bss_120C[i].ay;
                pos->y += lbl_1_bss_120C[i].vx;
                pos->z += lbl_1_bss_120C[i].vy;
                MDL(i + 0xA9).pos = MDL(i + 0x21).pos;
            }
            if (pos->y <= -1000.0f) {
                fn_1_2E60(2, 0x3E8);
                fn_1_2E60(3, 0x3E8);
                GS.st2++;
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                pos = &MDL(i + 0x21).pos;
                lbl_1_bss_120C[i].vx += lbl_1_bss_120C[i].ax;
                lbl_1_bss_120C[i].vy += lbl_1_bss_120C[i].ay;
                pos->y += lbl_1_bss_120C[i].vx;
                pos->z += lbl_1_bss_120C[i].vy;
                MDL(i + 0xA9).pos = MDL(i + 0x21).pos;
            }
            if (pos->y <= -6000.0f) {
                GS.st2++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

// NONMATCHING: harmless - the two empty `switch (k) { case 0: case 4: break; }` blocks (step 2 and 3) compile to two
// extra beq's here (the original's empty-case switches branch straight to the end); no side effects either way.
void fn_1_11DFC(s16 arg0)
{
    Vec base;
    s16 unusedA = 0;
    s16 unusedB = 0x1C;
    s16 i;
    s16 k;
    s16 side;

    base = MDL(arg0 + 0xA9).pos;
    for (i = 0x60, k = 0, side = 0; i <= 0x63; i++, k++, side = k % 2) {
        switch (GS.ent[k].step) {
            case 0:
                if ((f32) GS.ent[k].timer++ >= 30.0f) {
                    GS.ent[k].timer = 0;
                    GS.ent[k].step++;
                }
                break;
            case 1:
                switch (k) {
                    case 0:
                        GS.ent[k].ang = 0.0f;
                        Hu3DMotionTimeSet(MDL(i).modelId, 60.0f);
                        MDL(i).pos.x = -900.0f;
                        MDL(i).pos.y = 0.0f;
                        MDL(i).pos.z = 400.0f;
                        MDL(i).rot.x = 15.0f;
                        MDL(i).rot.y = 135.0f;
                        MDL(i).rot.z = 0.0f;
                        GS.ent[k].vx = 2.0f;
                        GS.ent[k].vy = 0.5f;
                        GS.ent[k].f20 = 0.0f;
                        GS.ent[k].f24 = 0.0f;
                        GS.ent[k].f28 = 0.0f;
                        GS.ent[k].f2C = 0.0f;
                        break;
                    case 1:
                        GS.ent[k].ang = 135.0f;
                        Hu3DMotionTimeSet(MDL(i).modelId, 60.0f);
                        MDL(i).pos.x = -400.0f;
                        MDL(i).pos.y = -750.0f;
                        MDL(i).pos.z = 400.0f;
                        MDL(i).rot.x = 0.0f;
                        MDL(i).rot.y = 135.0f;
                        MDL(i).rot.z = 0.0f;
                        GS.ent[k].vx = 0.5f;
                        GS.ent[k].vy = 2.0f;
                        GS.ent[k].f20 = 0.0f;
                        GS.ent[k].f24 = 0.0f;
                        GS.ent[k].f28 = 0.0f;
                        GS.ent[k].f2C = 0.0f;
                        break;
                    case 2:
                        GS.ent[k].ang = 45.0f;
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                        Hu3DMotionSpeedSet(MDL(i).modelId, 1.5f);
                        MDL(i).pos.x = 800.0f;
                        MDL(i).pos.y = 0.0f;
                        MDL(i).pos.z = 400.0f;
                        MDL(i).rot.x = 0.0f;
                        MDL(i).rot.y = 225.0f;
                        MDL(i).rot.z = 0.0f;
                        GS.ent[k].vx = -2.0f;
                        GS.ent[k].vy = 0.5f;
                        GS.ent[k].f20 = 0.0f;
                        GS.ent[k].f24 = 0.0f;
                        GS.ent[k].f28 = 0.0f;
                        GS.ent[k].f2C = 0.0f;
                        break;
                    case 3:
                        GS.ent[k].ang = 180.0f;
                        Hu3DMotionTimeSet(MDL(i).modelId, 50.0f);
                        Hu3DMotionSpeedSet(MDL(i).modelId, 1.5f);
                        MDL(i).pos.x = 900.0f;
                        MDL(i).pos.y = -150.0f;
                        MDL(i).pos.z = 400.0f;
                        MDL(i).rot.x = 0.0f;
                        MDL(i).rot.y = 225.0f;
                        MDL(i).rot.z = 0.0f;
                        GS.ent[k].vx = -2.0f;
                        GS.ent[k].vy = -0.5f;
                        GS.ent[k].f20 = 0.0f;
                        GS.ent[k].f24 = 0.0f;
                        GS.ent[k].f28 = 0.0f;
                        GS.ent[k].f2C = 0.0f;
                        break;
                }
                MDL(i).pos.x += base.x;
                MDL(i).pos.y += base.y;
                GS.ent[k].baseY = MDL(i).pos.y;
                Hu3DModelAttrReset(MDL(i).modelId, 1);
                Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
                Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
                GS.ent[k].step++;
                break;
            case 2:
                switch (k) {
                    case 0:
                    case 4:
                        break;
                }
                GS.ent[k].ang += 3.0f;
                MDL(i).pos.x += GS.ent[k].vx;
                GS.ent[k].baseY += GS.ent[k].vy;
                MDL(i).pos.y = (f32) ((f64) GS.ent[k].baseY + 50.0 * sin(3.141592653589793 * GS.ent[k].ang / 180.0));
                if ((f32) GS.ent[k].timer++ >= 240.0f) {
                    GS.ent[k].step++;
                }
                break;
            case 3:
                switch (k) {
                    case 0:
                    case 4:
                        break;
                }
                GS.ent[k].ang += 3.0f;
                MDL(i).pos.y = (f32) ((f64) GS.ent[k].baseY + 50.0 * sin(3.141592653589793 * GS.ent[k].ang / 180.0));
                break;
        }
    }
}

void fn_1_12CAC(s16 arg0)
{
    switch (GS.unk160) {
        case 0:
            GS.unk160++;
            // fallthrough
        case 1:
            GS.unk164 += 2.5f;
            MDL(arg0 + 0x21).pos.y = (f32) ((f64) GS.basePos.y + 10.0 * sin(3.141592653589793 * GS.unk164 / 180.0));
            MDL(arg0 + 0xA9).pos = MDL(arg0 + 0x21).pos;
    }
}

void fn_1_12E04(void)
{
    f32 lim[8];
    f32 xs[8];
    f32 spd;
    s16 cnt = 0;
    s16 i;
    s16 j;

    xs[0] = -568.0f;
    xs[1] = 568.0f;
    xs[2] = -520.0f;
    xs[3] = 520.0f;
    xs[4] = -520.0f;
    xs[5] = 520.0f;
    xs[6] = -520.0f;
    xs[7] = 520.0f;
    lim[0] = -868.0f;
    lim[1] = 868.0f;
    lim[2] = -820.0f;
    lim[3] = 820.0f;
    lim[4] = -820.0f;
    lim[5] = 820.0f;
    lim[6] = -820.0f;
    lim[7] = 820.0f;
    switch (GS.unk2E) {
        case 0:
            if (GS.unk30++ > 0x1E) {
                GS.unk2E++;
                return;
            }
            return;
        case 1:
            spd = 120.0f;
            for (i = 0xA1, j = 0; i <= 0xA8; i++, j++) {
                cnt += fn_1_1898(&MDL(i).pos.x, spd, xs[j], lim[j]);
            }
            if (cnt == 0) {
                for (i = 0xA1, j = 0; i <= 0xA8; i++, j++) {
                    Hu3DModelAttrSet(MDL(i).modelId, 1);
                }
                GS.unk2E++;
                return;
            }
            break;
        case 2:
            for (i = 0xA1, j = 0; i <= 0xA8; i++, j++) {
                Hu3DModelAttrSet(MDL(i).modelId, 1);
            }
            break;
    }
}

s16 fn_1_130D8(void)
{
    s16 i;
    s16 ret = 0;
    s16 ok = 0;

    switch (GS.step) {
        case 0:
            fn_1_2B10(0xA);
            fn_1_2B10(0xB);
            GS.step++;
            // fallthrough
        case 1:
            ok = fn_1_FD64();
            if (ok != 0) {
                lbl_1_bss_11E4.step = 0;
                GS.step++;
                for (i = 0; i < 100; i++) {
                    if (lbl_1_bss_214[i].active == 0) {
                        lbl_1_bss_214[i].active = 1;
                        lbl_1_bss_214[i].step = 0;
                        lbl_1_bss_214[i].kind = 2;
                        break;
                    }
                }
                for (i = 0; i < 100; i++) {
                    if (lbl_1_bss_214[i].active == 0) {
                        lbl_1_bss_214[i].active = 1;
                        lbl_1_bss_214[i].step = 0;
                        lbl_1_bss_214[i].kind = 3;
                        break;
                    }
                }
                for (i = 0; i < 100; i++) {
                    if (lbl_1_bss_214[i].active == 0) {
                        lbl_1_bss_214[i].active = 1;
                        lbl_1_bss_214[i].step = 0;
                        lbl_1_bss_214[i].kind = 4;
                        break;
                    }
                }
                for (i = 0; i < 100; i++) {
                    if (lbl_1_bss_214[i].active == 0) {
                        lbl_1_bss_214[i].active = 1;
                        lbl_1_bss_214[i].step = 0;
                        lbl_1_bss_214[i].kind = 7;
                        break;
                    }
                }
                omVibrate(W->pl[0].plIdx, 0x1E, 4, 2);
                omVibrate(W->pl[1].plIdx, 0x1E, 4, 2);
                fn_1_2A18();
                ret = 1;
            }
            break;
    }
    return ret;
}

// Sways the winner's model and its shadow (same body as fn_1_12CAC).
#define M555_WIN_BOB(idx)                                                                     \
    switch (GS.unk160) {                                                                      \
        case 0:                                                                               \
            GS.unk160++;                                                                      \
            /* fallthrough */                                                                 \
        case 1:                                                                               \
            GS.unk164 += 2.5f;                                                                \
            MDL((idx) + 0x21).pos.y = (f32) ((f64) GS.basePos.y + 10.0 * sin(3.141592653589793 * GS.unk164 / 180.0)); \
            MDL((idx) + 0xA9).pos = MDL((idx) + 0x21).pos;                                    \
            break;                                                                            \
    }

s32 fn_1_13430(void)
{
    s32 ret = 0;
    s16 ok = 0;
    s16 i;
    s16 idx;
    s16 t;
    s16 cnt;
    f32 rate;
    f32 fv;
    Vec d;
    M555Anim *anim;

    if (GS.step >= 2) {
        if (W->unk178 == 0) {
            if (GS.winner != 0) {
                anim = &W->anim[GS.winner & 1];
                anim->shiftState = 1;
                anim->shiftMot = 1;
                anim->shiftSpeed = 0.0f;
                anim->shiftLen = 4.0f;
                anim->shiftAttr = 0;
                anim->attrReset = 0x40000001;
            }
            W->unk178 = 1;
        } else if (GS.winner != 0) {
            anim = &W->anim[GS.winner & 1];
            if (anim->shiftState == 0) {
                if (anim->time >= 38.0f) {
                    anim->time = 10.0f;
                }
            }
        }
    }
    switch (GS.step) {
        case 0:
            GS.unk148 = 1;
            GS.unk14A = 1;
            GS.st6 = 0;
            GS.step += 1;
            // fallthrough
        case 1:
            if (GS.winner == 0) {
                ok = fn_1_10E20();
            } else {
                ok = 1;
            }
            if (GS.st6++ > 0x64 && ok != 0) {
                if (GS.winner != 0) {
                    for (i = 0; i < 0x64; i++) {
                        if (lbl_1_bss_214[i].active != 0 && lbl_1_bss_214[i].kind == 7) {
                            lbl_1_bss_214[i].step += 1;
                            break;
                        }
                    }
                }
                GS.unk36 = 1;
                GS.unk38 = 0.05818182f * MDL((GS.winner & 1) + 0x21).pos.x;
                GS.unk3C = GS.unk38;
                GS.basePos = MDL((GS.winner & 1) + 0x21).pos;
                GS.camPos0 = lbl_1_bss_8->pos;
                GS.st6 = 0x78;
                GS.step += 1;
            }
            break;
        case 2:
            if (GS.winner == 0) {
                fn_1_119EC();
            }
            if (GS.winner != 0) {
                rate = 120.0f;
                if (lbl_1_bss_8->rot.y >= 90.0f) {
                    idx = GS.winner & 1;
                    M555_WIN_BOB(idx);
                }
                if (GS.st6-- >= 0) {
                    GS.st6 = 0;
                }
                t = GS.st6 * 0x42;
                fn_1_2D40((GS.winner & 1) + 2, t);
                fv = GS.unk38;
                fn_1_1898(&GS.unk3C, rate, fv, 64.0f);
                cnt = GS.unk3C;
                fn_1_2CB0((GS.winner & 1) + 2, cnt);
                ok += fn_1_1898(&lbl_1_bss_8->target.x, rate, lbl_1_data_150[1].target.x, GS.basePos.x);
                ok += fn_1_1898(&lbl_1_bss_8->target.y, rate, lbl_1_data_150[1].target.y, 40.0f + GS.basePos.y);
                ok += fn_1_1898(&lbl_1_bss_8->target.z, rate, lbl_1_data_150[1].target.z, GS.basePos.z);
                ok += fn_1_1898(&lbl_1_bss_8->rot.x, rate, lbl_1_data_150[1].rot.x, -15.0f);
                ok += fn_1_1898(&lbl_1_bss_8->rot.y, rate, 0.0f, 180.0f);
                ok += fn_1_1898(&lbl_1_bss_8->zoom, rate, lbl_1_data_150[1].zoom, 700.0f);
                d.x = lbl_1_bss_8->pos.x - GS.camPos0.x;
                d.y = lbl_1_bss_8->pos.y - GS.camPos0.y;
                d.z = lbl_1_bss_8->pos.z - GS.camPos0.z;
            } else {
                rate = 120.0f;
                ok += fn_1_1898(&lbl_1_bss_8->rot.y, rate, 0.0f, 180.0f);
            }
            if (ok == 0) {
                GS.st6 = 0;
                GS.step += 1;
            }
            break;
        case 3:
            if (GS.winner == 0) {
                fn_1_119EC();
            }
            if (GS.winner != 0) {
                idx = GS.winner & 1;
                M555_WIN_BOB(idx);
            }
            if (ok == 0) {
                GS.st6 = 0;
                GS.step += 1;
            }
            break;
        case 4:
            if (GS.winner == 0) {
                fn_1_119EC();
            }
            if (GS.winner != 0) {
                idx = GS.winner & 1;
                M555_WIN_BOB(idx);
            }
            if (GS.unk40 != 0 && GS.winner != 0) {
                fn_1_11DFC(GS.winner & 1);
            }
            if (GS.st6++ > 0x3C) {
                GS.st6 = 0;
                GS.step += 1;
            }
            break;
        case 5:
            if (GS.winner == 0) {
                fn_1_119EC();
            }
            if (GS.winner != 0) {
                idx = GS.winner & 1;
                M555_WIN_BOB(idx);
            }
            if (ok == 0) {
                GS.step += 1;
            }
            break;
        case 6:
            if (GS.winner == 0) {
                ret = fn_1_119EC();
            }
            if (GS.winner != 0) {
                idx = GS.winner & 1;
                M555_WIN_BOB(idx);
            }
            ret = 1;
            break;
    }
    if (GS.winner != 0) {
        fn_1_103D8(GS.winner >> 1);
    }
    return ret;
}

void fn_1_14420(void)
{
    f32 sp8 = 50.0f;
    f32 r80 = 80.0f;
    f32 r50 = 50.0f;
    Vec *p0 = &MDL(0x21).pos;
    Vec *p1 = &MDL(0x22).pos;
    Vec *s0 = &MDL(0xA9).pos;
    Vec *s1 = &MDL(0xAA).pos;
    Vec dv;
    Vec va;
    Vec vb;
    f32 dist;
    f32 pf;
    f32 scale;
    s16 pan;
    s16 i;
    s16 j;
    s16 k;
    s16 idx;

    if (GS.unk148 == 0) {
        f32 amp = 20.0f;

        dv.x = p0->x - p1->x;
        dv.y = p0->y - p1->y;
        dist = sqrt(dv.x * dv.x + dv.y * dv.y);
        va.x = dv.x / (0.1f + dist);
        va.y = dv.y / (0.1f + dist);
        vb.x = 180.0 * (acos(va.x) / 3.141592653589793);
        vb.y = 180.0 * (asin(va.y) / 3.141592653589793);
        if (vb.y < 0.0f) {
            vb.x = 360.0f - vb.x;
        }
        vb.y = (sin(3.141592653589793 * vb.x / 180.0) > 0.0) ? sin(3.141592653589793 * vb.x / 180.0)
                                                              : -1.0 * sin(3.141592653589793 * vb.x / 180.0);
        vb.y = r80 + vb.y * amp;
        if (dist < 2.0f * vb.y) {
            if (dist != 0.0f) {
                scale = vb.y / dist;
            } else {
                scale = 0.0f;
            }
            dv.x = dv.x * scale;
            dv.y = dv.y * scale;
            va = *p0;
            vb = *p1;
            va.x = (p0->x + p1->x) * 0.5f;
            va.y = (p0->y + p1->y) * 0.5f;
            p1->x = va.x - dv.x;
            p1->y = va.y - dv.y;
            s1->x = va.x - dv.x;
            s1->y = va.y - dv.y;
            p0->x = va.x + dv.x;
            p0->y = va.y + dv.y;
            s0->x = va.x + dv.x;
            s0->y = va.y + dv.y;
            if (GS.unk34 == 0 && GS.mode <= 4) {
                pf = 0.05818182f * va.x;
                pan = 64.0f + pf;
                fn_1_2BD8(9, 0x7F, pan);
            }
            GS.unk32 += 1;
            GS.unk34 = 1;
        } else {
            GS.unk32 = 0;
            GS.unk34 = 0;
        }
        for (i = 0; i < 2; i++) {
            Vec *sp = &MDL(i + 0xA9).pos;
            Vec *pp = &MDL(i + 0x21).pos;

            if (lbl_1_bss_120C[i].unk12 == 0 && GS.winner == 0) {
                for (j = 0; j < 0x32; j++) {
                    idx = j + 0x23;
                    if (lbl_1_bss_B88[j].active != 0 && MDL(idx).pos.z >= -121.0f && MDL(idx).pos.z <= 121.0f) {
                        dv.x = MDL(idx).pos.x - pp->x;
                        dv.y = MDL(idx).pos.y - (30.0f + pp->y);
                        dist = sqrt(dv.x * dv.x + dv.y * dv.y);
                        if (dist < r80 + r50) {
                            if (--lbl_1_bss_120C[i].hp <= 0) {
                                GS.winner = (i * 2) | (i ^ 1);
                                fn_1_2E60(i + 6, 0x3E8);
                            }
                            if (0.0f == dist) {
                                va.x = 0.0f;
                                va.y = 0.0f;
                            } else {
                                va.x = dv.x / (0.1f + dist);
                                va.y = dv.y / (0.1f + dist);
                                vb.x = 180.0 * (acos(va.x) / 3.141592653589793);
                                vb.y = 180.0 * (asin(va.y) / 3.141592653589793);
                                if (vb.y < 0.0f) {
                                    vb.x = 360.0f - vb.x;
                                }
                                va.x = pp->x + r80 * cos(3.141592653589793 * vb.x / 180.0);
                                va.y = (30.0f + pp->y) + r80 * sin(3.141592653589793 * vb.y / 180.0);
                            }
                            for (k = 0; k < 0x64; k++) {
                                if (lbl_1_bss_214[k].active == 0) {
                                    lbl_1_bss_214[k].active = 1;
                                    lbl_1_bss_214[k].step = 0;
                                    lbl_1_bss_214[k].kind = 6;
                                    lbl_1_bss_214[k].src = i;
                                    lbl_1_bss_214[k].f0C = vb.x;
                                    lbl_1_bss_214[k].f10 = vb.y;
                                    break;
                                }
                            }
                            pf = 0.05818182f * va.x;
                            pan = 64.0f + pf;
                            fn_1_2BD8(5, 0x7F, pan);
                            pf = 0.05818182f * MDL(i + 0xA9).pos.x;
                            pan = 64.0f + pf;
                            CharFXPlayVolPan(W->pl[i].charNo, 0x1FD, 0x7F, pan);
                            lbl_1_bss_120C[i].unk12 = 1;
                            break;
                        } else {
                            if (dist < 80.0f + (r80 + r50)) {
                                pf = 0.05818182f * MDL(j + 0x23).pos.x;
                                pan = 64.0f + pf;
                                fn_1_2BD8(4, 0x7F, pan);
                            }
                        }
                    }
                }
            }
            if (GS.unk14A == 0) {
                if (pp->x > 530.0f) {
                    sp->x = 530.0f;
                    pp->x = 530.0f;
                }
                if (pp->x < -530.0f) {
                    sp->x = -530.0f;
                    pp->x = -530.0f;
                }
                if (30.0f + pp->y > 316.0f) {
                    sp->y = 286.0f;
                    pp->y = 286.0f;
                }
                if (30.0f + pp->y < -316.0f) {
                    sp->y = -346.0f;
                    pp->y = -346.0f;
                }
            }
        }
    }
}

void fn_1_152D8(s16 arg0)
{
    f32 t320[4] = { 10.0f, 25.0f, 40.0f, 56.0f };
    f32 t324[4] = { 0.0f, 20.0f, 40.0f, 56.0f };
    f32 t328[4] = { -30000.0f, -30000.0f, -30000.0f, -30000.0f };
    f32 t32C[4] = { 25.0f, 25.0f, 2.0f, 1.0f };
    f32 t32E[4] = { 30.0f, 20.0f, 0.0f, 0.0f };
    f32 t330[4] = { 30.0f, 5.0f, 0.0f, 0.0f };

    if (W->pl[arg0].dif != 0) {
        lbl_1_bss_120C[arg0].unk52 = 1;
        lbl_1_bss_120C[arg0].unk54 = W->pl[arg0].dif - 1;
        lbl_1_bss_120C[arg0].unk320 = t320[lbl_1_bss_120C[arg0].unk54];
        lbl_1_bss_120C[arg0].unk324 = t324[lbl_1_bss_120C[arg0].unk54];
        lbl_1_bss_120C[arg0].unk328 = t328[lbl_1_bss_120C[arg0].unk54];
        lbl_1_bss_120C[arg0].unk32C = t32C[lbl_1_bss_120C[arg0].unk54];
        lbl_1_bss_120C[arg0].unk32E = t32E[lbl_1_bss_120C[arg0].unk54];
        lbl_1_bss_120C[arg0].unk330 = t330[lbl_1_bss_120C[arg0].unk54];
    }
}

s32 fn_1_155DC(s16 arg0)
{
    Vec v;
    Vec v2;
    s32 ret = 0;
    s16 r;
    s16 ok = 0;
    f32 *p1;
    f32 *p2;

    lbl_1_bss_120C[arg0].aiBtn = 0;
    lbl_1_bss_120C[arg0].aiBtnDown = 0;
    lbl_1_bss_120C[arg0].aiStkX = 0;
    lbl_1_bss_120C[arg0].aiStkY = 0;
    switch (lbl_1_bss_120C[arg0].unk56) {
        case 0:
            lbl_1_bss_120C[arg0].unk56 += 1;
            // fallthrough
        case 1:
            v = MDL(arg0 + 0x21).pos;
            p1 = &v.x;
            ok = lbl_1_bss_120C[arg0].unk5E = fn_1_17400(p1, 130.0f, -10000.0f);
            ok = fn_1_1A880(arg0, ok);
            if (ok != 0) {
                r = frandmod(100);
                if (r < lbl_1_bss_120C[arg0].unk32E) {
                    lbl_1_bss_120C[arg0].unk5C = 0;
                    lbl_1_bss_120C[arg0].unk56 = 4;
                } else {
                    fn_1_176C4(arg0);
                    lbl_1_bss_120C[arg0].unk56 = 2;
                }
            } else {
                if (lbl_1_bss_120C[arg0].unk54 == 3 && GS.frame > 0x258) {
                    lbl_1_bss_120C[arg0].unk32C = 0;
                }
                r = frandmod(100);
                if (r < lbl_1_bss_120C[arg0].unk32C) {
                    ok = fn_1_1A4B0(arg0);
                    if (ok != 0) {
                        lbl_1_bss_120C[arg0].unk302 = 1;
                        lbl_1_bss_120C[arg0].unk304 = 1;
                        lbl_1_bss_120C[arg0].unk56 = 3;
                    }
                } else {
                    r = frandmod(100);
                    if (r < lbl_1_bss_120C[arg0].unk330) {
                        ok = fn_1_1A6F4(arg0);
                        if (ok != 0) {
                            lbl_1_bss_120C[arg0].unk56 = 5;
                        }
                    }
                }
            }
            break;
        case 2:
            if (fn_1_171C8(arg0, 50.0f) != 0) {
                v2 = MDL(arg0 + 0x21).pos;
                p2 = &v2.x;
                if (fn_1_17400(p2, 230.0f, -10000.0f) == 0) {
                    lbl_1_bss_120C[arg0].unk2FC = 1;
                    lbl_1_bss_120C[arg0].unk2FE = 1;
                } else if (fn_1_19C0C(arg0) != 0) {
                    lbl_1_bss_120C[arg0].unk2FC = 1;
                    lbl_1_bss_120C[arg0].unk2FE = 1;
                }
            }
            ok = fn_1_16104(arg0);
            if (ok != 0) {
                lbl_1_bss_120C[arg0].unk56 = 1;
            }
            break;
        case 3:
            ok = fn_1_16104(arg0);
            if (ok != 0) {
                lbl_1_bss_120C[arg0].unk302 = 0;
                lbl_1_bss_120C[arg0].unk304 = 0;
                lbl_1_bss_120C[arg0].unk56 = 1;
            }
            break;
        case 4:
            if (lbl_1_bss_120C[arg0].unk5C++ > 0x3C) {
                lbl_1_bss_120C[arg0].unk5C = 0;
                lbl_1_bss_120C[arg0].unk56 = 1;
            }
            break;
        case 5:
            ok = fn_1_16104(arg0);
            if (ok != 0) {
                lbl_1_bss_120C[arg0].unk56 = 6;
            }
            break;
        case 6:
            if (lbl_1_bss_120C[arg0].unk5C++ > 0x3C) {
                lbl_1_bss_120C[arg0].unk5C = 0;
                lbl_1_bss_120C[arg0].unk56 = 1;
            }
            break;
    }
    W->pl[arg0].btn = lbl_1_bss_120C[arg0].aiBtn;
    W->pl[arg0].btnDown = lbl_1_bss_120C[arg0].aiBtnDown;
    W->pl[arg0].stkX = lbl_1_bss_120C[arg0].aiStkX;
    W->pl[arg0].stkY = lbl_1_bss_120C[arg0].aiStkY;
    return ret;
}

s32 fn_1_15CF4(s16 arg0)
{
    Vec a;
    Vec d;
    f32 sgn0;
    f32 sgn1;
    f32 sgn2;
    s32 ret = 0;
    s16 cnt = 0;

    d.x = lbl_1_bss_120C[arg0].aim.x - MDL(arg0 + 0xA9).pos.x;
    d.y = lbl_1_bss_120C[arg0].aim.y - MDL(arg0 + 0xA9).pos.y;
    a.x = (d.x > 0.0f) ? d.x : -1.0f * d.x;
    a.y = (d.y > 0.0f) ? d.y : -1.0f * d.y;
    switch (lbl_1_bss_120C[arg0].unk2E8) {
        case 0:
            if (a.y >= 20.0f) {
                sgn0 = (lbl_1_bss_120C[arg0].unk1A != 0) ? -1.0f : 1.0f;
                sgn1 = (d.y > 0.0f) ? 1.0f : -1.0f;
                lbl_1_bss_120C[arg0].aiStkY = sgn0 * (sgn1 * lbl_1_bss_120C[arg0].unk320);
            } else {
                lbl_1_bss_120C[arg0].unk2E8 += 1;
            }
            break;
        case 1:
            cnt += 1;
            break;
    }
    switch (lbl_1_bss_120C[arg0].unk2EA) {
        case 0:
            if (a.x >= 20.0f) {
                sgn2 = (d.x > 0.0f) ? 1.0f : -1.0f;
                lbl_1_bss_120C[arg0].aiStkX = sgn2 * lbl_1_bss_120C[arg0].unk320;
            } else {
                lbl_1_bss_120C[arg0].unk2EA += 1;
            }
            break;
        case 1:
            cnt += 1;
            break;
    }
    if (cnt >= 2) {
        lbl_1_bss_120C[arg0].unk2E8 = 0;
        lbl_1_bss_120C[arg0].unk2EA = 0;
        ret = 1;
    }
    return ret;
}

s16 fn_1_16104(s16 arg0)
{
    Vec a;
    Vec d;
    f32 sgn0;
    f32 sgn1;
    s16 ret = 0;
    s16 cnt = 0;

    d.x = lbl_1_bss_120C[arg0].tgt.x - MDL(arg0 + 0xA9).pos.x;
    d.y = lbl_1_bss_120C[arg0].tgt.y - MDL(arg0 + 0xA9).pos.y;
    a.x = (d.x > 0.0f) ? d.x : -1.0f * d.x;
    a.y = (d.y > 0.0f) ? d.y : -1.0f * d.y;
    switch (lbl_1_bss_120C[arg0].unk2FC) {
        case 0:
            if (a.y >= 20.0f) {
                sgn0 = (lbl_1_bss_120C[arg0].unk1A != 0) ? -1.0f : 1.0f;
                sgn1 = (d.y > 0.0f) ? 1.0f : -1.0f;
                lbl_1_bss_120C[arg0].aiStkY = sgn0 * (sgn1 * lbl_1_bss_120C[arg0].unk320);
            } else {
                lbl_1_bss_120C[arg0].unk2FC += 1;
            }
            break;
        case 1:
            // ORIGINAL BUG: ABS(x) >= 6.0f is missing its parentheses, so any positive tilt passes.
            if (((lbl_1_bss_120C[arg0].tiltY > 0.0f) ? lbl_1_bss_120C[arg0].tiltY : -1.0f * lbl_1_bss_120C[arg0].tiltY >= 6.0f) != 0.0f
                && lbl_1_bss_120C[arg0].unk304 == 0) {
                sgn0 = (lbl_1_bss_120C[arg0].unk1A != 0) ? -1.0f : 1.0f;
                sgn1 = (lbl_1_bss_120C[arg0].tiltY > 0.0f) ? -1.0f : 1.0f;
                lbl_1_bss_120C[arg0].aiStkY = sgn0 * (sgn1 * lbl_1_bss_120C[arg0].unk324);
            } else {
                lbl_1_bss_120C[arg0].unk2FC += 1;
                cnt += 1;
            }
            break;
        case 2:
            cnt += 1;
            break;
    }
    switch (lbl_1_bss_120C[arg0].unk2FE) {
        case 0:
            if (a.x >= 20.0f) {
                sgn1 = (d.x > 0.0f) ? 1.0f : -1.0f;
                lbl_1_bss_120C[arg0].aiStkX = sgn1 * lbl_1_bss_120C[arg0].unk320;
            } else {
                lbl_1_bss_120C[arg0].unk2FE += 1;
            }
            break;
        case 1:
            // ORIGINAL BUG: same missing parentheses as above.
            if (((lbl_1_bss_120C[arg0].tiltX > 0.0f) ? lbl_1_bss_120C[arg0].tiltX : -1.0f * lbl_1_bss_120C[arg0].tiltX >= 6.0f) != 0.0f
                && lbl_1_bss_120C[arg0].unk302 == 0) {
                sgn1 = (lbl_1_bss_120C[arg0].tiltX > 0.0f) ? -1.0f : 1.0f;
                lbl_1_bss_120C[arg0].aiStkX = sgn1 * lbl_1_bss_120C[arg0].unk324;
            } else {
                lbl_1_bss_120C[arg0].unk2FE += 1;
                cnt += 1;
            }
            break;
        case 2:
            cnt += 1;
            break;
    }
    if (cnt >= 2) {
        lbl_1_bss_120C[arg0].unk2FC = 0;
        lbl_1_bss_120C[arg0].unk2FE = 0;
        ret = 1;
    } else if (GS.unk32 >= 0x78) {
        lbl_1_bss_120C[arg0].unk2FC = 0;
        lbl_1_bss_120C[arg0].unk2FE = 0;
        ret = 1;
    }
    return ret;
}

s16 fn_1_16958(s16 arg0)
{
    Vec a;
    Vec d;
    f32 sgn0;
    f32 sgn1;
    s16 ret = 0;
    s16 cnt = 0;

    d.x = lbl_1_bss_120C[arg0].tgt.x - MDL(arg0 + 0x21).pos.x;
    d.y = lbl_1_bss_120C[arg0].tgt.y - MDL(arg0 + 0x21).pos.y;
    a.x = (d.x > 0.0f) ? d.x : -1.0f * d.x;
    a.y = (d.y > 0.0f) ? d.y : -1.0f * d.y;
    switch (lbl_1_bss_120C[arg0].unk2FC) {
        case 0:
            if (a.y >= 20.0f) {
                sgn0 = (lbl_1_bss_120C[arg0].unk1A != 0) ? -1.0f : 1.0f;
                sgn1 = (d.y > 0.0f) ? 1.0f : -1.0f;
                lbl_1_bss_120C[arg0].aiStkY = sgn0 * (sgn1 * lbl_1_bss_120C[arg0].unk320);
            } else {
                lbl_1_bss_120C[arg0].unk2FC += 1;
            }
            break;
        case 1:
            // ORIGINAL BUG: ABS(x) >= 6.0f is missing its parentheses, so any positive tilt passes.
            if (((lbl_1_bss_120C[arg0].tiltY > 0.0f) ? lbl_1_bss_120C[arg0].tiltY : -1.0f * lbl_1_bss_120C[arg0].tiltY >= 6.0f) != 0.0f
                && lbl_1_bss_120C[arg0].unk304 == 0) {
                sgn0 = (lbl_1_bss_120C[arg0].unk1A != 0) ? -1.0f : 1.0f;
                sgn1 = (lbl_1_bss_120C[arg0].tiltY > 0.0f) ? -1.0f : 1.0f;
                lbl_1_bss_120C[arg0].aiStkY = sgn0 * (sgn1 * lbl_1_bss_120C[arg0].unk324);
            } else {
                lbl_1_bss_120C[arg0].unk2FC += 1;
            }
            break;
        case 2:
            if (a.y >= 20.0f) {
                lbl_1_bss_120C[arg0].unk2FC = 0;
            } else {
                cnt += 1;
            }
            break;
    }
    switch (lbl_1_bss_120C[arg0].unk2FE) {
        case 0:
            if (a.x >= 20.0f) {
                sgn1 = (d.x > 0.0f) ? 1.0f : -1.0f;
                lbl_1_bss_120C[arg0].aiStkX = sgn1 * lbl_1_bss_120C[arg0].unk320;
            } else {
                lbl_1_bss_120C[arg0].unk2FE += 1;
            }
            break;
        case 1:
            // ORIGINAL BUG: same missing parentheses as above.
            if (((lbl_1_bss_120C[arg0].tiltX > 0.0f) ? lbl_1_bss_120C[arg0].tiltX : -1.0f * lbl_1_bss_120C[arg0].tiltX >= 6.0f) != 0.0f
                && lbl_1_bss_120C[arg0].unk302 == 0) {
                sgn1 = (lbl_1_bss_120C[arg0].tiltX > 0.0f) ? -1.0f : 1.0f;
                lbl_1_bss_120C[arg0].aiStkX = sgn1 * lbl_1_bss_120C[arg0].unk324;
            } else {
                lbl_1_bss_120C[arg0].unk2FE += 1;
            }
            break;
        case 2:
            if (a.x >= 20.0f) {
                lbl_1_bss_120C[arg0].unk2FE = 0;
            } else {
                cnt += 1;
            }
            break;
    }
    if (cnt >= 2) {
        lbl_1_bss_120C[arg0].unk2FC = 0;
        lbl_1_bss_120C[arg0].unk2FE = 0;
        ret = 1;
    }
    return ret;
}

s16 fn_1_171C8(s16 arg0, f32 farg0)
{
    Vec d;
    f32 dist;
    s16 ret = 0;

    d.x = lbl_1_bss_120C[arg0].selfPos.x - MDL(arg0 + 0x21).pos.x;
    d.y = lbl_1_bss_120C[arg0].selfPos.y - MDL(arg0 + 0x21).pos.y;
    dist = sqrt(d.x * d.x + d.y * d.y);
    if (dist >= farg0) {
        ret = 1;
    }
    return ret;
}

s16 fn_1_17400(f32 *arg0, f32 farg0, f32 farg1)
{
    Vec d;
    f32 dist;
    s16 ret = 0;
    s16 i;
    s16 idx;

    for (i = 0; i < 0x32; i++) {
        idx = i + 0x23;
        if (lbl_1_bss_B88[i].active != 0 && MDL(idx).pos.z > farg1 && MDL(idx).pos.z <= 121.0f) {
            d.x = MDL(idx).pos.x - arg0[0];
            d.y = MDL(idx).pos.y - (30.0f + arg0[1]);
            dist = sqrt(d.x * d.x + d.y * d.y);
            if (dist < farg0) {
                ret = 1;
            }
        }
    }
    return ret;
}

void fn_1_176C4(s16 arg0)
{
    f32 a8;
    f32 aC;
    f32 a10;
    f32 a14;
    f32 maxDist = 180.0f;
    f32 b1C;
    f32 b20;
    f32 b24;
    f32 b28;
    Vec e;
    Vec h;
    Vec dir;
    Vec q;
    Vec p0;
    Vec r;
    f32 walls[4][3] = {
        { 1.0f, 0.0f, -531.0f },
        { 1.0f, 0.0f, 531.0f },
        { 0.0f, 1.0f, -317.0f },
        { 0.0f, 1.0f, 317.0f },
    };
    f32 ang;
    f32 ca;
    f32 cb;
    f32 wa;
    f32 wb;
    s16 miss = 0;
    s16 k;
    s16 i;
    s16 j;
    s16 best;
    s16 idx;
    s16 fx;
    s16 fy;

    for (i = 0; i < 0x24; i++) {
        lbl_1_bss_120C[arg0].candDist[i] = 2000.0f;
        lbl_1_bss_120C[arg0].cand[i].x = 0.0f;
        lbl_1_bss_120C[arg0].cand[i].y = 0.0f;
        lbl_1_bss_120C[arg0].cand[i].z = 0.0f;
        lbl_1_bss_120C[arg0].candKind[i] = -1;
    }
    p0 = MDL(arg0 + 0x21).pos;
    p0.y += 30.0f;
    for (i = 0, ang = 0.0f; i < 8; i++, ang += 45.0f) {
        r.x = p0.x + 10.0 * cos(3.141592653589793 * ang / 180.0);
        r.y = p0.y + 10.0 * sin(3.141592653589793 * ang / 180.0);
        dir.x = r.x - p0.x;
        dir.y = r.y - p0.y;
        ca = r.y - p0.y;
        cb = p0.x - r.x;
        a14 = (-ca * p0.x) - (cb * p0.y);
        for (j = 0; j < 0x32; j++) {
            idx = j + 0x23;
            q = MDL(idx).pos;
            if (lbl_1_bss_B88[j].active != 0 && q.z > -13000.0f && q.z < 150.0f) {
                h.x = q.x - p0.x;
                h.y = q.y - p0.y;
                fx = 0;
                fy = 0;
                if ((ang >= 0.0f && ang < 90.0f) || (ang > 270.0f && ang <= 360.0f)) {
                    if (h.x > 0.0f) {
                        fx = 1;
                    }
                } else if (ang == 90.0f || ang == 270.0f) {
                    fx = 1;
                } else if (h.x < 0.0f) {
                    fx = 1;
                }
                if (ang > 0.0f && ang < 180.0f) {
                    if (h.y > 0.0f) {
                        fy = 1;
                    }
                } else if (ang == 0.0f || ang == 180.0f || ang == 360.0f) {
                    fy = 1;
                } else if (h.y < 0.0f) {
                    fy = 1;
                }
                b28 = sqrt(h.x * h.x + h.y * h.y);
                if (fx != 0 && fy != 0) {
                    b24 = dir.x * dir.x + dir.y * dir.y;
                    b20 = -1.0f * (dir.x * (r.x - q.x) + dir.y * (r.y - q.y));
                    if (b24 != 0.0f) {
                        b1C = b20 / b24;
                    } else {
                        b1C = 0.0f;
                    }
                    h.x = r.x + dir.x * b1C;
                    h.y = r.y + dir.y * b1C;
                    e.x = q.x - h.x;
                    e.y = q.y - h.y;
                    b28 = sqrt(e.x * e.x + e.y * e.y);
                    if (h.x >= -530.0f && h.x <= 530.0f && h.y >= -316.0f && h.y <= 316.0f && b28 < maxDist) {
                        e.x = h.x - p0.x;
                        e.y = h.y - p0.y;
                        b28 = sqrt(e.x * e.x + e.y * e.y);
                        if ((s16) ang % 90 != 0) {
                            aC = sqrt(200.0);
                        } else {
                            aC = 10.0f;
                        }
                        if (q.z / 200.0f > 0.0f) {
                            a8 = q.z / 200.0f;
                        } else {
                            a8 = -1.0f * (q.z / 200.0f);
                        }
                        if (!(a8 > 50.0f + (15.0f + b28 / aC))) {
                            if (lbl_1_bss_120C[arg0].candDist[i] >= b28) {
                                e.x = h.x - p0.x;
                                e.y = h.y - p0.y;
                                b28 = sqrt(e.x * e.x + e.y * e.y);
                                if (b28 != 0.0f) {
                                    aC = (b28 - 150.0f) / b28;
                                } else {
                                    aC = 0.0f;
                                }
                                h.y -= 30.0f;
                                // ORIGINAL BUG: h.z is never initialised before being stored.
#ifdef TARGET_PC
                                h.z = 0.0f;
#endif
                                lbl_1_bss_120C[arg0].cand[i] = h;
                                lbl_1_bss_120C[arg0].candDist[i] = b28;
                                lbl_1_bss_120C[arg0].candKind[i] = 0;
                            }
                        }
                    }
                }
            }
        }
        p0 = MDL(arg0 + 0x21).pos;
        p0.y = p0.y + 30.0f;
        r.x = p0.x + 10.0 * cos(3.141592653589793 * ang / 180.0);
        r.y = p0.y + 10.0 * sin(3.141592653589793 * ang / 180.0);
        dir.x = r.x - p0.x;
        dir.y = r.y - p0.y;
        ca = r.y - p0.y;
        cb = p0.x - r.x;
        a14 = (-ca * p0.x) - (cb * p0.y);
        for (k = 0; k < 4; k++) {
            wa = walls[k][0];
            wb = walls[k][1];
            a10 = walls[k][2];
            if (sqrt(ca * ca + cb * cb) != 0.0) {
                if (sqrt(wa * wa + wb * wb) != 0.0) {
                    b24 = (ca * wa + cb * wb) / (sqrt(ca * ca + cb * cb) * sqrt(wa * wa + wb * wb));
                } else {
                    goto zero_cos;
                }
            } else {
            zero_cos:
                b24 = 0.0f;
            }
            if (b24 < 0.984f && b24 > -0.984f) {
                if (ca != 0.0f && cb != 0.0f && wa != 0.0f && wb != 0.0f) {
                    h.x = wa * (-cb / ca);
                    h.y = -1.0f * (wa * (-a14 / ca));
                    h.x += wb;
                    h.y -= a10;
                    if (h.x != 0.0f) {
                        e.y = h.y / h.x;
                    } else {
                        e.y = 0.0f;
                    }
                    e.x = ((-wb * e.y) - a10) / wa;
                } else if (ca == 0.0f && cb != 0.0f && wa != 0.0f && wb != 0.0f) {
                    e.y = -a14 / cb;
                    e.x = ((-wb * e.y) - a10) / wa;
                } else if (ca != 0.0f && cb == 0.0f && wa != 0.0f && wb != 0.0f) {
                    e.x = -a14 / ca;
                    e.y = ((-wa * e.x) - a10) / wb;
                } else if (ca != 0.0f && cb != 0.0f && wa == 0.0f && wb != 0.0f) {
                    e.y = -a10 / wb;
                    e.x = ((-cb * e.y) - a14) / ca;
                } else if (ca != 0.0f && cb != 0.0f && wa != 0.0f && wb == 0.0f) {
                    e.x = -a10 / wa;
                    e.y = ((-ca * e.x) - a14) / cb;
                } else if (ca == 0.0f && cb != 0.0f && wa != 0.0f && wb == 0.0f) {
                    e.y = -a14 / cb;
                    e.x = -a10 / wa;
                } else if (ca != 0.0f && cb == 0.0f && wa == 0.0f && wb != 0.0f) {
                    e.x = -a14 / ca;
                    e.y = -a10 / wb;
                }
                h.x = e.x - p0.x;
                h.y = e.y - p0.y;
                fx = 0;
                fy = 0;
                if ((ang >= 0.0f && ang < 90.0f) || (ang > 270.0f && ang <= 360.0f)) {
                    if (h.x > 0.0f) {
                        fx = 1;
                    }
                } else if (ang == 90.0f || ang == 270.0f) {
                    fx = 1;
                } else if (h.x < 0.0f) {
                    fx = 1;
                }
                if (ang > 0.0f && ang < 180.0f) {
                    if (h.y > 0.0f) {
                        fy = 1;
                    }
                } else if (ang == 0.0f || ang == 180.0f || ang == 360.0f) {
                    fy = 1;
                } else if (h.y < 0.0f) {
                    fy = 1;
                }
                if (e.x >= -531.0f && e.x <= 531.0f && e.y >= -317.0f && e.y <= 317.0f && fx != 0 && fy != 0) {
                    h.x = e.x - p0.x;
                    h.y = e.y - p0.y;
                    b28 = sqrt(h.x * h.x + h.y * h.y);
                    if (lbl_1_bss_120C[arg0].candDist[i] >= b28) {
                        e.y -= 30.0f;
                        // ORIGINAL BUG: e.z is never initialised before being stored.
#ifdef TARGET_PC
                        e.z = 0.0f;
#endif
                        lbl_1_bss_120C[arg0].cand[i] = e;
                        lbl_1_bss_120C[arg0].candDist[i] = b28;
                        lbl_1_bss_120C[arg0].candKind[i] = 1;
                    } else {
                        miss++;
                    }
                }
            }
        }
    }
    best = 0;
    b28 = 0.0f;
    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_120C[arg0].candDist[i] > b28 && lbl_1_bss_120C[arg0].candDist[i] != 2000.0f) {
            b28 = lbl_1_bss_120C[arg0].candDist[i];
            best = i;
        }
    }
    if ((s32) lbl_1_bss_120C[arg0].cand[best].x < -0x276 || (s32) lbl_1_bss_120C[arg0].cand[best].x > 0x276
        || (s32) lbl_1_bss_120C[arg0].cand[best].y < -0x1A0 || (s32) lbl_1_bss_120C[arg0].cand[best].y > 0x1A0) {
        return;
    }
    lbl_1_bss_120C[arg0].aim = lbl_1_bss_120C[arg0].cand[best];
    lbl_1_bss_120C[arg0].tgt = lbl_1_bss_120C[arg0].cand[best];
    lbl_1_bss_120C[arg0].selfPos = MDL(arg0 + 0x21).pos;
    ang = 45.0f * best;
}

s16 fn_1_19C0C(s16 arg0)
{
    s16 ret = 0;
    f32 rad = 130.0f;
    f32 v8;
    f32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C = 0.0f;
    f32 xv;
    f32 num;
    Vec hi;
    Vec lo;
    Vec e;
    Vec h;
    Vec d;
    Vec q;
    Vec a;
    Vec b;
    f32 den;
    f32 t;
    f32 dist;
    f32 len;
    s16 i;
    s16 idx;

    a = MDL(arg0 + 0x21).pos;
    a.y = a.y + 30.0f;
    b = lbl_1_bss_120C[arg0].tgt;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    len = sqrt(d.x * d.x + d.y * d.y);
    len = len / 300.0f;
    b.x = a.x + d.x * len;
    b.y = a.y + d.y * len;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    if (a.x > b.x) {
        hi.x = a.x;
        xv = v18 = lo.x = b.x;
    } else {
        hi.x = b.x;
        xv = v14 = lo.x = a.x;
    }
    if (a.y > b.y) {
        hi.y = a.y;
        vC = v10 = lo.y = b.y;
    } else {
        hi.y = b.y;
        vC = v8 = lo.y = a.y;
    }
    hi.x += rad;
    lo.x -= rad;
    hi.y += rad;
    lo.y -= rad;
    for (i = 0; i < 0x32; i++) {
        idx = i + 0x23;
        q = MDL(idx).pos;
        if (lbl_1_bss_B88[i].active != 0 && q.z >= -12000.0f && q.x <= hi.x && q.x >= lo.x && q.y <= hi.y && q.y >= lo.y) {
            den = d.x * d.x + d.y * d.y;
            num = -1.0f * (d.x * (b.x - q.x) + d.y * (b.y - q.y));
            if (den != 0.0f) {
                t = num / den;
            } else {
                t = 0.0f;
            }
            h.x = b.x + d.x * t;
            h.y = b.y + d.y * t;
            e.x = q.x - h.x;
            e.y = q.y - h.y;
            dist = sqrt(e.x * e.x + e.y * e.y);
            if (dist < rad) {
                e.x = h.x - a.x;
                e.y = h.y - a.y;
                dist = sqrt(e.x * e.x + e.y * e.y);
                if (dist <= 300.0f) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
s16 fn_1_1A4B0(s16 arg0)
{
    Vec tgt;
    Vec pos;
    f32 rad;
    f32 ang;
    s16 ret = 0;
    s16 tries = 0;

    pos = MDL(arg0 + 0xA9).pos;
    do {
        ang = frandmod(0x168);
        rad = 50.0f + frandmod(0xC8);
        tgt.x = pos.x + rad * cos(3.141592653589793 * ang / 180.0);
        tgt.y = pos.y + rad * sin(3.141592653589793 * ang / 180.0);
        if (tgt.x <= 530.0f && tgt.x >= -530.0f && 30.0f + tgt.y <= 316.0f && 30.0f + tgt.y >= -316.0f) {
            // ORIGINAL BUG: tgt.z is never set before being copied into the player record.
#ifdef TARGET_PC
            tgt.z = 0.0f;
#endif
            lbl_1_bss_120C[arg0].tgt = tgt;
            ret = 1;
            break;
        }
    } while (tries++ < 0x14);
    return ret;
}

s16 fn_1_1A6F4(s16 arg0)
{
    Vec p;
    s16 ret = 0;
    s16 i;

    for (i = 0; i < 0x32; i++) {
        p = MDL(i + 0x23).pos;
        if (lbl_1_bss_B88[i].active != 0 && p.z < -10000.0f && p.z > -16000.0f && p.x <= 530.0f && p.x >= -530.0f
            && 30.0f + p.y <= 316.0f && 30.0f + p.y >= -316.0f) {
            lbl_1_bss_120C[arg0].tgt = p;
            ret = 1;
            break;
        }
    }
    return ret;
}

s16 fn_1_1A880(s16 arg0, s16 arg1)
{
    s16 ret = 0;
    s16 idx = arg0 + 0xA9;

    if (arg1 == 0) {
        if (MDL(idx).pos.x <= 100.0f && MDL(idx).pos.x >= -100.0f && MDL(idx).pos.y <= 100.0f
            && MDL(idx).pos.y >= -150.0f) {
            ret = 1;
        }
    } else {
        ret = 1;
    }
    return ret;
}

// ---- NEXT ----

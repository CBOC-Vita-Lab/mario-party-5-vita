#include "REL/m553Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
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

// Pointer to the module work struct (lbl_1_bss_16DC), set up by fn_1_3AE4.
static M553Work *lbl_1_bss_1EF8;

#define MDL(i) (lbl_1_bss_1EF8->models[(i)])

void fn_1_6C64(void);
void fn_1_6F30(void);
s32 fn_1_7300(s16 arg0);
void fn_1_7368(void);
s16 fn_1_80B8(s16 arg0);
s16 fn_1_84C8(void);
s32 fn_1_8948(s16 arg0);
s32 fn_1_984C(void);
s32 fn_1_9A70(void);
int fn_1_B5F4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_B654(MGACTOR *actorP, int param);
void fn_1_B668(void);
void fn_1_C650(s16 arg0);
s32 fn_1_C92C(s16 arg0);
s32 fn_1_CA98(s16 arg0);
s16 fn_1_CC28(s16 arg0);
void fn_1_D070(s16 arg0);
void fn_1_D1B8(s16 arg0);
void fn_1_E690(void);

void fn_1_3AE4(M553Work *work)
{
    s16 i;
    s16 j;
    s16 k;
    s16 cell;
    s16 dup;
    MGACTOR_PARAM param;
    s16 ids[4];

    memset(&lbl_1_bss_70C, 0, sizeof(lbl_1_bss_70C));
    memset(lbl_1_bss_48C, 0, sizeof(lbl_1_bss_48C));
    memset(&lbl_1_bss_478, 0, 0x12);
    memset(lbl_1_bss_18, 0, sizeof(lbl_1_bss_18));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_1EF8 = work;
    for (i = 0; i < 0x16; i++) {
        lbl_1_bss_70C.fxPlaying[i] = -1;
    }
    lbl_1_bss_70C.unk3C = 0.0f;
    lbl_1_bss_70C.unk40 = 0.0f;
    for (i = 0, j = 0; i <= 1; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[j], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 0);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        Hu3DModelAttrReset(MDL(i).modelId, 1);
        if (i == 1) {
            MDL(i).rot.x = 0.0f;
            MDL(i).rot.y = 22.5f;
            MDL(i).rot.z = 0.0f;
            Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
            Hu3DMotionSpeedSet(MDL(i).modelId, 0.25f);
            Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        }
    }
    MDL(0x65).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[0xB], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(MDL(0x65).modelId, 1);
    Hu3DModelCameraSet(MDL(0x65).modelId, 1);
    MDL(0x65).pos.x = 0.0f;
    MDL(0x65).pos.y = 0.0f;
    MDL(0x65).pos.z = 0.0f;
    MDL(0x65).rot.x = 0.0f;
    MDL(0x65).rot.y = 0.0f;
    MDL(0x65).rot.z = 0.0f;
    lbl_1_bss_0.unk0 = MDL(0x65).modelId;
    MgActorColMapInit((HU3DMODELID *) &lbl_1_bss_0, 1, 10);
    param.height = 150.0f;
    param.radius = 35.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_B5F4;
    param.correctHookParam = 0;
    param.correctHook = fn_1_B654;
    lbl_1_bss_0.pl[0] = MgPlayerCreate(lbl_1_bss_1EF8->pl[0].plIdx, &param, 1, 1, -0x3D, NULL);
    lbl_1_bss_0.pl[0]->actor->pos.x = -150.0f;
    lbl_1_bss_0.pl[0]->actor->pos.y = 100.0f;
    lbl_1_bss_0.pl[0]->actor->pos.z = 0.0f;
    lbl_1_bss_0.pl[0]->actor->rotY = 0.0f;
    Hu3DModelLayerSet(lbl_1_bss_0.pl[0]->actor->mdlId, 0);
    Hu3DModelShadowSet(lbl_1_bss_0.pl[0]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[0]->actor->mdlId);
    MDL(0x86).modelId = lbl_1_bss_0.pl[0]->actor->mdlId;
    CharModelStepFxSet(lbl_1_bss_1EF8->pl[0].charNo, 2);
    param.param = 1;
    lbl_1_bss_0.pl[1] = MgPlayerCreate(lbl_1_bss_1EF8->pl[1].plIdx, &param, 1, 1, -0x3D, NULL);
    lbl_1_bss_0.pl[1]->actor->pos.x = 150.0f;
    lbl_1_bss_0.pl[1]->actor->pos.y = 100.0f;
    lbl_1_bss_0.pl[1]->actor->pos.z = 0.0f;
    lbl_1_bss_0.pl[1]->actor->rotY = 0.0f;
    Hu3DModelLayerSet(lbl_1_bss_0.pl[1]->actor->mdlId, 0);
    Hu3DModelShadowSet(lbl_1_bss_0.pl[1]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[1]->actor->mdlId);
    MDL(0x87).modelId = lbl_1_bss_0.pl[1]->actor->mdlId;
    CharModelStepFxSet(lbl_1_bss_1EF8->pl[1].charNo, 2);
    MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &lbl_1_bss_0.pl[0]->actor->pos);
    MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &lbl_1_bss_0.pl[1]->actor->pos);
    for (i = 0x61, j = 0; i <= 0x62; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[10], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 1);
        Hu3DModelScaleSet(MDL(i).modelId, 0.0f, 0.0f, 0.0f);
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        MDL(i).pos.x = -200.0f + 400.0f * (f32) j;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
    }
    for (i = 0x63, j = 0; i <= 0x64; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[9], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelAttrSet(MDL(i).modelId, 0x04000000);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 1);
        Hu3DModelScaleSet(MDL(i).modelId, 0.0f, 0.0f, 0.0f);
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        MDL(i).pos.x = -200.0f + 400.0f * (f32) j;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
    }
    MDL(2).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[2], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(MDL(2).modelId, 1);
    Hu3DModelCameraSet(MDL(2).modelId, 1);
    Hu3DModelLayerSet(MDL(2).modelId, 1);
    Hu3DModelShadowMapSet(MDL(2).modelId);
    MDL(2).pos.x = 0.0f;
    MDL(2).pos.y = 0.0f;
    MDL(2).pos.z = 0.0f;
    MDL(2).rot.x = 0.0f;
    MDL(2).rot.y = 0.0f;
    MDL(2).rot.z = 0.0f;
    Hu3DModelAttrSet(MDL(2).modelId, 0x40000001);
    Hu3DMotionSpeedSet(MDL(2).modelId, 0.25f);
    Hu3DMotionTimeSet(MDL(2).modelId, 0.0f);
    Hu3DModelAttrReset(MDL(2).modelId, 1);
    for (i = 3; i <= 0x25; i++) {
        if (i == 3) {
            MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[3], 0x10000000, HEAP_MODEL));
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(3).modelId);
        }
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 5);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 500.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0x26; i <= 0x39; i++) {
        if (i == 0x26) {
            MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[4], 0x10000000, HEAP_MODEL));
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x26).modelId);
        }
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 5);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 500.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0x3A; i <= 0x48; i++) {
        if (i == 0x3A) {
            MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[5], 0x10000000, HEAP_MODEL));
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x3A).modelId);
        }
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 5);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 500.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0x49; i <= 0x5C; i++) {
        if (i == 0x49) {
            MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[6], 0x10000000, HEAP_MODEL));
        } else {
            MDL(i).modelId = Hu3DModelLink(MDL(0x49).modelId);
        }
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 5);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 500.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    ids[0] = 7;
    ids[1] = 7;
    ids[2] = 8;
    ids[3] = 8;
    for (i = 0x5D, j = 0; i <= 0x60; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1EF8->data[ids[j]], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 5);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        if (ids[j] == 7) {
            Hu3DModelShadowMapSet(MDL(i).modelId);
        }
    }
    lbl_1_bss_478.nA = frandmod(5) + 0xF;
    lbl_1_bss_478.nB = frandmod(5) + 5;
    lbl_1_bss_478.nTotal = lbl_1_bss_478.nA + lbl_1_bss_478.nB;
    lbl_1_bss_478.nA = 0x14;
    lbl_1_bss_478.nB = 0xF;
    lbl_1_bss_478.nTotal = lbl_1_bss_478.nA + lbl_1_bss_478.nB;
    for (i = 0; i < lbl_1_bss_478.nA; i++) {
        do {
            cell = frandmod(0x40);
            dup = 0;
            for (k = 0; k < i; k++) {
                if (cell == lbl_1_bss_18[k].cell) {
                    dup = 1;
                }
            }
        } while (dup != 0);
        lbl_1_bss_18[i].active = 1;
        lbl_1_bss_18[i].unk2 = 1;
        lbl_1_bss_18[i].cell = cell;
        lbl_1_bss_18[i].mdlA = i + 0x26;
        lbl_1_bss_18[i].mdlB = i + 0x49;
        lbl_1_bss_18[i].mdlC = i + 3;
        lbl_1_bss_18[i].type = 1;
        lbl_1_bss_18[i].alpha = 1.0f;
        MDL(lbl_1_bss_18[i].mdlA).pos.x = 100.0f * (f32) (cell % 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlA).pos.z = 100.0f * (f32) (cell / 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlB).pos.x = 100.0f * (f32) (cell % 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlB).pos.z = 100.0f * (f32) (cell / 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlC).pos.x = 100.0f * (f32) (cell % 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlC).pos.z = 100.0f * (f32) (cell / 8) - 360.0f;
    }
    for (i = lbl_1_bss_478.nA, j = 0; i < lbl_1_bss_478.nTotal; i++, j++) {
        do {
            cell = frandmod(0x40);
            dup = 0;
            for (k = 0; k < i; k++) {
                if (cell == lbl_1_bss_18[k].cell) {
                    dup = 1;
                }
            }
        } while (dup != 0);
        lbl_1_bss_18[i].active = 1;
        lbl_1_bss_18[i].unk2 = 1;
        lbl_1_bss_18[i].cell = cell;
        lbl_1_bss_18[i].mdlA = j + 0x3A;
        lbl_1_bss_18[i].mdlB = -1;
        lbl_1_bss_18[i].mdlC = i + 3;
        lbl_1_bss_18[i].type = 0;
        lbl_1_bss_18[i].alpha = 1.0f;
        MDL(lbl_1_bss_18[i].mdlA).pos.x = 100.0f * (f32) (cell % 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlA).pos.z = 100.0f * (f32) (cell / 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlC).pos.x = 100.0f * (f32) (cell % 8) - 360.0f;
        MDL(lbl_1_bss_18[i].mdlC).pos.z = 100.0f * (f32) (cell / 8) - 360.0f;
    }
    MgPlayerAttrSet(lbl_1_bss_0.pl[0], 2);
    MgPlayerAttrSet(lbl_1_bss_0.pl[1], 2);
    CharEffectLayerSet(2);
    fn_1_C650(0);
    fn_1_C650(1);
    fn_1_E690();
    fn_1_23CC();
    fn_1_6F30();
    lbl_1_bss_70C.timer = fn_1_1ABC(0, 0xF, 0, 292.0f, 64.0f);
}

s32 fn_1_6064(M553Work *work)
{
    HU3DMODEL *model;
    s32 ret = 1;

    fn_1_3AE4(work);
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    model = &Hu3DData[lbl_1_bss_1EF8->models[0x86].modelId];
    lbl_1_bss_48C[0].pos = model->pos;
    model = &Hu3DData[lbl_1_bss_1EF8->models[0x87].modelId];
    lbl_1_bss_48C[1].pos = model->pos;
    return ret;
}

s16 fn_1_6170(void)
{
    s16 ret = 0;

    ret = fn_1_984C();
    fn_1_6F30();
    return ret;
}

s32 fn_1_61A8(void)
{
    s32 ret = 0;

    lbl_1_bss_70C.mode = 0;
    lbl_1_bss_70C.mode2 = 0;
    lbl_1_bss_70C.mode4 = 0;
    lbl_1_bss_70C.mode6 = 0;
    fn_1_6F30();
    return ret;
}

s32 fn_1_6218(void)
{
    Vec pos;
    s32 ret = 0;
    s16 i;
    s16 timeUp;
    s16 hit = 0;

    switch (lbl_1_bss_70C.mode) {
        case 0:
            fn_1_1B30(lbl_1_bss_70C.timer);
            lbl_1_bss_70C.mode++;
            // fallthrough
        case 1:
            if (HuPadBtn[0] & PAD_BUTTON_Y) {
                pos.x = 0.0f;
                pos.y = 200.0f;
                pos.z = 15.0f;
                fn_1_2B4C(&pos);
            }
            timeUp = fn_1_1B5C(lbl_1_bss_70C.timer);
            if (lbl_1_bss_478.allGone == 0 && timeUp == 0) {
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_48C[i].active != 0) {
                        if (lbl_1_bss_48C[i].unk18 <= 0) {
                            fn_1_C92C(i);
                        } else {
                            lbl_1_bss_48C[i].unk18--;
                        }
                    }
                }
            }
            if (lbl_1_bss_478.allGone != 0 || timeUp != 0) {
                lbl_1_bss_48C[0].done = 1;
                lbl_1_bss_48C[1].done = 1;
                if (lbl_1_bss_478.hit == 0) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                if (lbl_1_bss_48C[0].score == lbl_1_bss_48C[1].score) {
                    lbl_1_bss_70C.winMask = 0;
                } else if (lbl_1_bss_48C[0].score > lbl_1_bss_48C[1].score) {
                    lbl_1_bss_70C.winMask = 2;
                } else {
                    lbl_1_bss_70C.winMask = 1;
                }
                lbl_1_bss_70C.mode++;
            }
            break;
        case 2:
            fn_1_1B84(lbl_1_bss_70C.timer);
            if (lbl_1_bss_70C.winMask != 0) {
                s16 plIdx;

                MgSeqWinnerSet(lbl_1_bss_1EF8->pl[lbl_1_bss_70C.winMask & 1].charNo, -1, -1, -1);
                plIdx = lbl_1_bss_1EF8->pl[lbl_1_bss_70C.winMask & 1].plIdx;
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer[plIdx].mgCoin = 10;
                }
            } else {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            fn_1_3714(1, 0x64);
            ret = 1;
            break;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_48C[i].active != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], lbl_1_bss_48C[i].padArg[2], lbl_1_bss_48C[i].padArg[3], lbl_1_bss_48C[i].padArg[1], lbl_1_bss_48C[i].padArg[0]);
        }
        if (lbl_1_bss_48C[i].done != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], 0, 0, 0, 0);
        }
    }
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, (HuVecF *) &pos);
    lbl_1_bss_48C[0].pos2.x = pos.x;
    lbl_1_bss_48C[0].pos2.y = pos.y;
    lbl_1_bss_48C[0].pos2.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, (HuVecF *) &pos);
    lbl_1_bss_48C[1].pos2.x = pos.x;
    lbl_1_bss_48C[1].pos2.y = pos.y;
    lbl_1_bss_48C[1].pos2.z = pos.z;
    MgActorExec();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, (HuVecF *) &pos);
    lbl_1_bss_48C[0].pos.x = pos.x;
    lbl_1_bss_48C[0].pos.y = pos.y;
    lbl_1_bss_48C[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, (HuVecF *) &pos);
    lbl_1_bss_48C[1].pos.x = pos.x;
    lbl_1_bss_48C[1].pos.y = pos.y;
    lbl_1_bss_48C[1].pos.z = pos.z;
    fn_1_B668();
    fn_1_7368();
    pos.x = lbl_1_bss_48C[0].pos.x;
    pos.y = lbl_1_bss_48C[0].pos.y;
    pos.z = lbl_1_bss_48C[0].pos.z;
    MgActorPosSet(lbl_1_bss_0.pl[0]->actor, (HuVecF *) &pos);
    pos.x = lbl_1_bss_48C[1].pos.x;
    pos.y = lbl_1_bss_48C[1].pos.y;
    pos.z = lbl_1_bss_48C[1].pos.z;
    MgActorPosSet(lbl_1_bss_0.pl[1]->actor, (HuVecF *) &pos);
    fn_1_6F30();
    return ret;
}

s32 fn_1_6850(void)
{
    s32 ret = 0;

    fn_1_84C8();
    lbl_1_bss_70C.mode = 0;
    lbl_1_bss_70C.mode2 = 0;
    lbl_1_bss_70C.mode4 = 0;
    lbl_1_bss_70C.mode6 = 0;
    lbl_1_bss_48C[0].unk2 = 0;
    lbl_1_bss_48C[1].unk2 = 0;
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    fn_1_6F30();
    return ret;
}

s16 fn_1_6928(void)
{
    s16 ret = 0;

    ret = fn_1_9A70();
    fn_1_B668();
    fn_1_6F30();
    return ret;
}

s32 fn_1_6964(void)
{
    M553Anim *a;
    s32 ret = 0;

    if (lbl_1_bss_1EF8->endFlag == 0) {
        if (lbl_1_bss_70C.winMask != 0) {
            a = &lbl_1_bss_1EF8->anim[lbl_1_bss_70C.winMask & 1];
            a->motNo = 3;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            a = &lbl_1_bss_1EF8->anim[(lbl_1_bss_70C.winMask & 2) >> 1];
            a->motNo = 4;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
        } else if (lbl_1_bss_48C[0].score != 0 || lbl_1_bss_48C[1].score != 0) {
            a = &lbl_1_bss_1EF8->anim[0];
            a->motNo = 4;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            a = &lbl_1_bss_1EF8->anim[1];
            a->motNo = 4;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            CharLoseVoicePlay(lbl_1_bss_1EF8->pl[0].charNo, lbl_1_bss_1EF8->pl[1].charNo, -1, -1);
        }
        lbl_1_bss_1EF8->endFlag = 1;
    }
    fn_1_6F30();
    if (lbl_1_bss_70C.winMask != 0) {
        CharModelVoicePanSet(lbl_1_bss_1EF8->pl[lbl_1_bss_70C.winMask & 1].charNo, 0x40);
    }
    return ret;
}

s32 fn_1_6BDC(void)
{
    s32 ret;

    ret = 1;
    fn_1_6F30();
    return ret;
}

s32 fn_1_6C0C(void)
{
    s32 ret;

    ret = 1;
    fn_1_3AC4();
    MgActorKill(lbl_1_bss_0.pl[0]->actor);
    MgActorKill(lbl_1_bss_0.pl[1]->actor);
    return ret;
}

void fn_1_6C64(void)
{
    HU3DMODEL *mdlA;
    HU3DMODEL *mdlB;
    s16 vol;
    s16 pan;
    s16 i;
    f32 volF;
    f32 panF;

    mdlA = &Hu3DData[MDL(0x86).modelId];
    mdlB = &Hu3DData[MDL(0x87).modelId];
    for (i = 0; i < 0x86; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    volF = 0.020666666f * mdlA->pos.z;
    panF = 0.042666666f * mdlA->pos.x;
    vol = (s16) (111.0f + volF);
    pan = (s16) (64.0f + panF);
    CharModelVoiceVolSet(lbl_1_bss_1EF8->pl[0].charNo, vol);
    CharModelVoicePanSet(lbl_1_bss_1EF8->pl[0].charNo, pan);
    volF = 0.020666666f * mdlB->pos.z;
    panF = 0.042666666f * mdlB->pos.x;
    vol = (s16) (111.0f + volF);
    pan = (s16) (64.0f + panF);
    CharModelVoiceVolSet(lbl_1_bss_1EF8->pl[1].charNo, vol);
    CharModelVoicePanSet(lbl_1_bss_1EF8->pl[1].charNo, pan);
}

void fn_1_6F30(void)
{
    HU3DMODEL *mdlA;
    HU3DMODEL *mdlB;
    s16 vol;
    s16 pan;
    s16 i;
    f32 volF;
    f32 panF;

    Hu3DModelAttrSet(MDL(0x75).modelId, 0x400000);
    Hu3DModelLayerSet(MDL(0x75).modelId, 7);
    MDL(0x75).pos.x = -1100.0f + lbl_1_bss_14->pos.x;
    MDL(0x75).pos.y = 1150.0f + (lbl_1_bss_14->pos.y - 953.0f);
    MDL(0x75).pos.z = -800.0f + (lbl_1_bss_14->pos.z - 1556.0f);
    mdlA = &Hu3DData[MDL(0x86).modelId];
    mdlB = &Hu3DData[MDL(0x87).modelId];
    for (i = 0; i < 0x86; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    volF = 0.020666666f * mdlA->pos.z;
    panF = 0.042666666f * mdlA->pos.x;
    vol = (s16) (111.0f + volF);
    pan = (s16) (64.0f + panF);
    CharModelVoiceVolSet(lbl_1_bss_1EF8->pl[0].charNo, vol);
    CharModelVoicePanSet(lbl_1_bss_1EF8->pl[0].charNo, pan);
    volF = 0.020666666f * mdlB->pos.z;
    panF = 0.042666666f * mdlB->pos.x;
    vol = (s16) (111.0f + volF);
    pan = (s16) (64.0f + panF);
    CharModelVoiceVolSet(lbl_1_bss_1EF8->pl[1].charNo, vol);
    CharModelVoicePanSet(lbl_1_bss_1EF8->pl[1].charNo, pan);
    fn_1_94C(0);
    fn_1_10F4();
    fn_1_14F4();
}

s32 fn_1_7300(s16 arg0)
{
    s32 ret;
    s16 unused;
    M553Anim *anim;

    anim = &lbl_1_bss_1EF8->anim[arg0];
    ret = 0;
    unused = 0;
    switch (lbl_1_bss_48C[arg0].unk0) {
        case 0:
            break;
    }
    return ret;
}

void fn_1_7368(void)
{
    s16 i;
    s16 anyActive;
    s16 anyPicked;
    s16 unusedA;
    s16 unusedB;
    s32 vol;
    s32 pan;
    f32 fVol;
    f32 fPan;

    unusedB = unusedA = anyActive = anyPicked = 0;
    for (i = 0; i < lbl_1_bss_478.nTotal; i++) {
        if (lbl_1_bss_18[i].active == 0) {
            continue;
        }
        anyActive = 1;
        if (lbl_1_bss_18[i].picked != 0) {
            lbl_1_bss_48C[0].grid[lbl_1_bss_18[i].cell] = 1;
            lbl_1_bss_48C[1].grid[lbl_1_bss_18[i].cell] = 1;
            anyPicked = 1;
        }
        if (lbl_1_bss_18[i].type != 0) {
            switch (lbl_1_bss_18[i].phase) {
                case 0:
                    if (lbl_1_bss_18[i].picked != 0) {
                        Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlA).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlA).modelId, 0x40000001);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 1.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 0.0f);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlB).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlB).modelId, 0x40000001);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_18[i].mdlB).modelId, 1.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_18[i].mdlB).modelId, 0.0f);
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].items[lbl_1_bss_48C[lbl_1_bss_18[i].plr].score] = lbl_1_bss_18[i].mdlA;
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].score++;
                        fVol = 0.020666666f * MDL(lbl_1_bss_18[i].mdlB).pos.z;
                        fPan = 0.042666666f * MDL(lbl_1_bss_18[i].mdlB).pos.x;
                        vol = (s32) (111.0f + fVol);
                        pan = (s32) (64.0f + fPan);
                        fn_1_3854(0, vol, pan);
                        lbl_1_bss_18[i].phase++;
                    }
                    break;
                case 1:
                    if (lbl_1_bss_0.pl[lbl_1_bss_18[i].plr]->actor->velY >= 0.0f && lbl_1_bss_48C[lbl_1_bss_18[i].plr].pos.y >= 250.0f) {
                        lbl_1_bss_0.pl[lbl_1_bss_18[i].plr]->actor->velY = 0.0f;
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].pos.y = 250.0f;
                    } else {
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].unk44 = 0;
                        lbl_1_bss_18[i].phase++;
                    }
                    break;
                case 2:
                    fVol = Hu3DMotionMaxTimeGet(MDL(lbl_1_bss_18[i].mdlA).modelId) - 1.0f;
                    fPan = Hu3DMotionTimeGet(MDL(lbl_1_bss_18[i].mdlA).modelId);
                    if (Hu3DMotionEndCheck(MDL(lbl_1_bss_18[i].mdlA).modelId) != 0 && fVol <= fPan) {
                        Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 1);
                        Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlB).modelId, 1);
                        lbl_1_bss_18[i].active = 0;
                    }
                    break;
            }
        } else {
            switch (lbl_1_bss_18[i].phase) {
                case 0:
                    if (lbl_1_bss_18[i].picked != 0) {
                        Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlA).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlA).modelId, 0x40000001);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 1.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 0.0f);
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].unk48++;
                        fVol = 0.020666666f * MDL(lbl_1_bss_18[i].mdlA).pos.z;
                        fPan = 0.042666666f * MDL(lbl_1_bss_18[i].mdlA).pos.x;
                        vol = (s32) (111.0f + fVol);
                        pan = (s32) (64.0f + fPan);
                        fn_1_3854(1, vol, pan);
                        lbl_1_bss_18[i].phase++;
                        lbl_1_bss_18[i].unk2 = 0;
                    }
                    break;
                case 1:
                    if (lbl_1_bss_0.pl[lbl_1_bss_18[i].plr]->actor->velY >= 0.0f) {
                        lbl_1_bss_0.pl[lbl_1_bss_18[i].plr]->actor->velY = 0.0f;
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].pos.y = 250.0f;
                    } else {
                        lbl_1_bss_48C[lbl_1_bss_18[i].plr].unk44 = 0;
                        lbl_1_bss_18[i].phase++;
                    }
                    break;
                case 2:
                    fVol = Hu3DMotionMaxTimeGet(MDL(lbl_1_bss_18[i].mdlA).modelId) - 2.0f;
                    if (fVol <= Hu3DMotionTimeGet(MDL(lbl_1_bss_18[i].mdlA).modelId)) {
                        Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 1);
                        lbl_1_bss_18[i].active = 0;
                    }
                    break;
            }
        }
    }
    if (anyActive == 0) {
        lbl_1_bss_478.allGone = 1;
    }
    if (anyPicked != 0) {
        lbl_1_bss_478.hit = 1;
    } else {
        lbl_1_bss_478.hit = 0;
    }
    fn_1_80B8(0);
}

s16 fn_1_80B8(s16 arg0)
{
    s16 tbl[2] = { 300, 600 };
    s16 ret = 0;
    s16 i;

    lbl_1_bss_478.timer2++;
    switch (lbl_1_bss_478.phase) {
        case 0:
#ifdef TARGET_PC /* two times only */
            if (lbl_1_bss_478.idx < 2 && lbl_1_bss_478.timer2 == tbl[lbl_1_bss_478.idx]) {
#else
            if (lbl_1_bss_478.timer2 == tbl[lbl_1_bss_478.idx]) {
#endif
                lbl_1_bss_478.phase++;
                lbl_1_bss_478.idx++;
            }
            if (arg0 != 0) {
                lbl_1_bss_478.phase++;
            }
            if (lbl_1_bss_478.phase == 1) {
                fn_1_37DC(2);
            }
            break;
        case 1:
            for (i = 0; i < lbl_1_bss_478.nTotal; i++) {
                if (lbl_1_bss_18[i].active != 0 && lbl_1_bss_18[i].picked == 0) {
                    Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlC).modelId, 1);
                    Hu3DMotionSpeedSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 1.0f);
                    Hu3DMotionTimeSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 0.0f);
                }
            }
            lbl_1_bss_478.timer = 0;
            lbl_1_bss_478.phase++;
            break;
        case 2:
            if (lbl_1_bss_478.timer++ >= 0x3C) {
                for (i = 0; i < lbl_1_bss_478.nTotal; i++) {
                    if (lbl_1_bss_18[i].active != 0 && lbl_1_bss_18[i].picked == 0) {
                        Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 1);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 0.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_18[i].mdlC).modelId, 0.0f);
                    }
                }
                if (arg0 != 0) {
                    lbl_1_bss_478.timer2 = 0;
                } else {
                    fn_1_D070(0);
                    fn_1_D070(1);
                }
                lbl_1_bss_478.phase = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_84C8(void)
{
    Vec pos;
    s16 ret = 0;
    s16 done = 0;
    s16 i;
    s16 active = 0;

    for (i = 0; i < lbl_1_bss_478.nA; i++) {
        if (lbl_1_bss_18[i].active == 0) {
            continue;
        }
        active++;
        switch (lbl_1_bss_18[i].phase2) {
            case 0:
                Hu3DModelAttrReset(MDL(lbl_1_bss_18[i].mdlA).modelId, 1);
                Hu3DModelTPLvlSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 0.0f);
                lbl_1_bss_18[i].timer = 0;
                lbl_1_bss_18[i].alpha = 0.0f;
                lbl_1_bss_18[i].phase2++;
                // fallthrough
            case 1:
                if ((lbl_1_bss_18[i].alpha += 0.05f) >= 1.0f) {
                    lbl_1_bss_18[i].alpha = 1.0f;
                    lbl_1_bss_18[i].phase2++;
                }
                Hu3DModelTPLvlSet(MDL(lbl_1_bss_18[i].mdlA).modelId, lbl_1_bss_18[i].alpha);
                break;
            case 2:
                if (lbl_1_bss_18[i].timer++ > 0x3C) {
                    pos = MDL(lbl_1_bss_18[i].mdlA).pos;
                    fn_1_28D4(&pos);
                    if (lbl_1_bss_70C.unk54 == 0) {
                        fn_1_37DC(0x15);
                        lbl_1_bss_70C.unk54 = 1;
                    }
                    lbl_1_bss_18[i].phase2++;
                }
                break;
            case 3:
                if ((lbl_1_bss_18[i].alpha -= 0.05f) <= 0.0f) {
                    Hu3DModelAttrSet(MDL(lbl_1_bss_18[i].mdlA).modelId, 1);
                    lbl_1_bss_18[i].alpha = 0.0f;
                    lbl_1_bss_18[i].phase2++;
                }
                Hu3DModelTPLvlSet(MDL(lbl_1_bss_18[i].mdlA).modelId, lbl_1_bss_18[i].alpha);
                break;
            case 4:
                done++;
                break;
        }
    }
    if (done >= active) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_8948(s16 arg0)
{
    HU3DMODEL *model = &Hu3DData[MDL(arg0 + 0x86).modelId];
    M553Anim *anim = &lbl_1_bss_1EF8->anim[arg0];
    s32 ret = 0;
    s32 res = 0;
    f32 tbl[2][3] = { { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f } };
    f32 speed = 7.0f;
    f32 dist;
    f32 ang;
    f32 turn;
    s16 deg;
    s16 neg;

    switch (lbl_1_bss_48C[arg0].unk2) {
        case 0:
            (&lbl_1_bss_70C.cnt18)[arg0 + 2] = 0;
            lbl_1_bss_48C[arg0].unk34 = tbl[arg0][0] - model->pos.x;
            lbl_1_bss_48C[arg0].unk3C = tbl[arg0][2] - model->pos.z;
            dist = sqrt(lbl_1_bss_48C[arg0].unk34 * lbl_1_bss_48C[arg0].unk34
                        + lbl_1_bss_48C[arg0].unk3C * lbl_1_bss_48C[arg0].unk3C);
            if (dist != 0.0f) {
                (&lbl_1_bss_70C.cnt18)[arg0 + 2] = 1;
                anim->shiftState = 1;
                anim->shiftMot = 1;
                anim->shiftSpeed = 0.0f;
                anim->shiftLen = 4.0f;
                anim->shiftAttr = 0x40000001;
                anim->attrReset = 0;
            }
            lbl_1_bss_70C.camMode = 1;
            lbl_1_bss_48C[arg0].unk2++;
            // fallthrough
        case 1:
            lbl_1_bss_48C[arg0].unk34 = tbl[arg0][0] - model->pos.x;
            lbl_1_bss_48C[arg0].unk3C = tbl[arg0][2] - model->pos.z;
            dist = sqrt(lbl_1_bss_48C[arg0].unk34 * lbl_1_bss_48C[arg0].unk34
                        + lbl_1_bss_48C[arg0].unk3C * lbl_1_bss_48C[arg0].unk3C);
            if (dist != 0.0f) {
                dist = speed / dist;
                lbl_1_bss_48C[arg0].unk34 *= dist;
                lbl_1_bss_48C[arg0].unk3C *= dist;
                if (lbl_1_bss_70C.unk38 >= 0x1E) {
                    if (arg0 == 0) {
                        lbl_1_bss_48C[arg0].unk3C += 3.0f;
                    } else {
                        lbl_1_bss_48C[arg0].unk3C -= 3.0f;
                    }
                    dist = sqrt(lbl_1_bss_48C[arg0].unk34 * lbl_1_bss_48C[arg0].unk34
                                + lbl_1_bss_48C[arg0].unk3C * lbl_1_bss_48C[arg0].unk3C);
                    if (dist != 0.0f) {
                        dist = speed / dist;
                    } else {
                        dist = 0.0f;
                    }
                    lbl_1_bss_48C[arg0].unk34 *= dist;
                    lbl_1_bss_48C[arg0].unk3C *= dist;
                }
                dist = 180.0 * (acos(lbl_1_bss_48C[arg0].unk34 / (0.1f + speed)) / 3.141592653589793);
                ang = 180.0 * (asin(lbl_1_bss_48C[arg0].unk3C / (0.1f + speed)) / 3.141592653589793);
                if (ang < 0.0f) {
                    dist = 360.0f - dist;
                }
                lbl_1_bss_48C[arg0].unk40 = 90.0f + -dist;
                model->pos.x += lbl_1_bss_48C[arg0].unk34;
                model->pos.z += lbl_1_bss_48C[arg0].unk3C;
                model->rot.y = lbl_1_bss_48C[arg0].unk40;
                dist = tbl[arg0][0] - model->pos.x;
                ang = tbl[arg0][2] - model->pos.z;
                dist = sqrt(dist * dist + ang * ang);
            }
            if (dist < 2.0f + speed) {
                lbl_1_bss_48C[arg0].unk40 = model->rot.y;
                deg = (s16)model->rot.y % 360;
                if (deg != 0) {
                    if (deg < 0) {
                        deg *= -1;
                        neg = 1;
                    } else {
                        neg = 0;
                    }
                    if (deg > 180) {
                        deg = 360 - deg;
                    } else {
                        deg *= -1;
                    }
                    if (neg != 0) {
                        deg *= -1;
                    }
                }
                lbl_1_bss_70C.f8[arg0] = model->rot.y + deg;
                if (arg0 == 0) {
                    lbl_1_bss_70C.camMode = 2;
                }
                lbl_1_bss_48C[arg0].unk2++;
            }
            break;
        case 2:
            turn = 30.0f;
            res = fn_1_1880(&model->rot.y, turn, lbl_1_bss_48C[arg0].unk40, lbl_1_bss_70C.f8[arg0]);
            if (res == 0) {
                if ((&lbl_1_bss_70C.cnt18)[arg0 + 2] != 0) {
                    anim->shiftState = 1;
                    anim->shiftMot = 0;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 4.0f;
                    anim->shiftAttr = 0x40000001;
                    anim->attrReset = 0;
                }
                lbl_1_bss_48C[arg0].pos = model->pos;
                lbl_1_bss_48C[arg0].unk2++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_984C(void)
{
    s32 ret = 0;
    s16 sum = 0;
    f32 steps;

    switch (lbl_1_bss_70C.mode) {
        case 0:
            fn_1_37DC(0x12);
            lbl_1_bss_70C.mode++;
            // fallthrough
        case 1:
            if (lbl_1_bss_70C.mode6++ >= 0x5A) {
                lbl_1_bss_70C.mode6 = 0;
                lbl_1_bss_70C.mode++;
            }
            break;
        case 2:
            steps = 50.0f;
            sum += fn_1_1880(&lbl_1_bss_14[0].zoom, steps, lbl_1_data_190[0].zoom, lbl_1_data_190[1].zoom);
            if (sum == 0) {
                lbl_1_bss_70C.mode++;
            }
            break;
        case 3:
            if (lbl_1_bss_70C.mode6++ >= 0x32) {
                lbl_1_bss_70C.mode6 = 0;
                lbl_1_bss_70C.mode++;
            }
            break;
        case 4:
            if (fn_1_80B8(1) != 0) {
                lbl_1_bss_70C.mode++;
            }
            break;
        case 5:
            if (lbl_1_bss_70C.mode6++ >= 0x3C) {
                lbl_1_bss_70C.mode++;
            }
            break;
        case 6:
            fn_1_36E4();
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_9A70(void)
{
    s32 ret = 0;
    s32 sumA = 0;
    s32 sumB = 0;
    s16 i;
    s16 j;
    s16 cnt;
    f32 dir[4][2] = { { 4.0f, 0.0f }, { -4.0f, 0.0f }, { 0.0f, 4.0f }, { 0.0f, -4.0f } };
    HU3DMODEL *mdl[2];
    Vec vec;
    f32 steps;

    mdl[0] = &Hu3DData[MDL(0x86).modelId];
    mdl[1] = &Hu3DData[MDL(0x87).modelId];
    switch (lbl_1_bss_70C.mode) {
        case 0:
            if (fn_1_84C8() != 0) {
                lbl_1_bss_70C.mode++;
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                sumA += fn_1_8948(i);
            }
            steps = 30.0f;
            sumB += fn_1_1880(&lbl_1_bss_14[0].rot.x, steps, lbl_1_data_190[1].rot.x, -24.0f);
            sumB += fn_1_1880(&lbl_1_bss_14[0].zoom, steps, lbl_1_data_190[1].zoom, 917.0f);
            if (sumA == 2 && sumB == 0) {
                lbl_1_bss_70C.mode6 = 0;
                if (lbl_1_bss_48C[0].score != 0 || lbl_1_bss_48C[1].score != 0) {
                    lbl_1_bss_70C.mode++;
                } else {
                    lbl_1_bss_70C.mode = 7;
                }
            }
            break;
        case 2:
            if (lbl_1_bss_70C.mode6++ > 0x78) {
                lbl_1_bss_70C.mode6 = 0;
                lbl_1_bss_70C.mode++;
            }
            break;
        case 3:
            if (lbl_1_bss_48C[0].score != 0 || lbl_1_bss_48C[1].score != 0) {
                fn_1_37DC(3);
            }
            lbl_1_bss_70C.cnt18 = lbl_1_bss_70C.unk1A = 0;
            lbl_1_bss_70C.f8[0] = lbl_1_bss_70C.f8[1] = lbl_1_bss_14[0].target.y;
            lbl_1_bss_70C.f8[2] = lbl_1_bss_70C.f8[3] = lbl_1_bss_C->target.y;
            lbl_1_bss_70C.mode++;
            // fallthrough
        case 4:
            lbl_1_bss_70C.unk1A++;
            for (i = 0; i < 2; i++) {
                lbl_1_bss_48C[i].pos = mdl[i]->pos;
                if (lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[i].score) {
                    if (lbl_1_bss_70C.unk1A % 2 == 0) {
                        vec.x = -10.0f * (f32) i + (5.0f + lbl_1_bss_48C[i].pos.x);
                        vec.y = 85.0f;
                        vec.z = 30.0f + lbl_1_bss_48C[i].pos.z;
                        fn_1_2B4C(&vec);
                    }
                }
            }
            if (lbl_1_bss_70C.mode6++ >= 0x14) {
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < lbl_1_bss_48C[i].score; j++) {
                        vec.x = mdl[i]->pos.x;
                        vec.y = 100.0f + (-100.0f * (f32) j);
                        vec.z = 15.0f + mdl[i]->pos.z;
                        MDL(lbl_1_bss_48C[i].items[j]).pos.x = vec.x;
                        MDL(lbl_1_bss_48C[i].items[j]).pos.y = vec.y;
                        MDL(lbl_1_bss_48C[i].items[j]).pos.z = vec.z;
                        Hu3DModelTPLvlSet(MDL(lbl_1_bss_48C[i].items[j]).modelId, 1.0f);
                        if (j != 0) {
                            Hu3DModelAttrReset(MDL(lbl_1_bss_48C[i].items[j]).modelId, 1);
                        } else {
                            Hu3DModelAttrReset(MDL(i + 0x5D).modelId, 1);
                            Hu3DModelAttrReset(MDL(i + 0x5F).modelId, 1);
                        }
                    }
                    MDL(i + 0x5D).pos = MDL(lbl_1_bss_48C[i].items[0]).pos;
                    MDL(i + 0x5F).pos = MDL(lbl_1_bss_48C[i].items[0]).pos;
                }
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_48C[i].score != 0) {
                        omVibrate(lbl_1_bss_1EF8->pl[i].plIdx, 10, 12, 0);
                    }
                }
                if (lbl_1_bss_48C[0].score != 0 || lbl_1_bss_48C[1].score != 0) {
                    fn_1_37DC(4);
                }
                lbl_1_bss_70C.unk26 = 0;
                lbl_1_bss_70C.mode++;
                lbl_1_bss_70C.mode6++;
            }
            break;
        case 5:
            steps = 30.0f;
            cnt = 0;
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[i].score) {
                    for (j = 0; j < lbl_1_bss_48C[i].score; j++) {
                        vec.x = 100.0f + (-100.0f * (f32) j) + (100.0f * (f32) lbl_1_bss_70C.cnt18);
                        vec.y = 100.0f + vec.x;
                        sumA += fn_1_1880(&MDL(lbl_1_bss_48C[i].items[j]).pos.y, steps, vec.x, vec.y);
                        MDL(lbl_1_bss_48C[i].items[j]).pos.x += dir[lbl_1_bss_70C.unk24][0];
                        MDL(lbl_1_bss_48C[i].items[j]).pos.z += dir[lbl_1_bss_70C.unk24][1];
                    }
                    vec.x = 100.0f + (100.0f * (f32) lbl_1_bss_70C.cnt18);
                    vec.y = 100.0f + vec.x;
                    sumA += fn_1_1880(&mdl[i]->pos.y, steps, vec.x, vec.y);
                    mdl[i]->pos.x += dir[lbl_1_bss_70C.unk24][0];
                    mdl[i]->pos.z += dir[lbl_1_bss_70C.unk24][1];
                } else {
                    cnt++;
                }
                MDL(i + 0x5D).pos = MDL(lbl_1_bss_48C[i].items[0]).pos;
                MDL(i + 0x5F).pos = MDL(lbl_1_bss_48C[i].items[0]).pos;
            }
            if (++lbl_1_bss_70C.unk26 >= 2) {
                if (++lbl_1_bss_70C.unk24 >= 4) {
                    lbl_1_bss_70C.unk24 = 0;
                }
                lbl_1_bss_70C.unk26 = 0;
            }
            if (cnt < 2) {
                sumA += fn_1_1880(&lbl_1_bss_14[0].target.y, steps, lbl_1_bss_70C.f8[0], lbl_1_bss_70C.f8[1]);
                sumA += fn_1_1880(&lbl_1_bss_C->target.y, steps, lbl_1_bss_70C.f8[2], lbl_1_bss_70C.f8[3]);
            }
            if (sumA == 0) {
                lbl_1_bss_70C.mode6 = 0;
                lbl_1_bss_70C.cnt18++;
                lbl_1_bss_70C.mode++;
                if (cnt < 2) {
                    if (lbl_1_bss_70C.cnt18 >= 1) {
                        lbl_1_bss_70C.f8[0] = lbl_1_bss_14[0].target.y;
                        lbl_1_bss_70C.f8[1] = 100.0f + lbl_1_bss_14[0].target.y;
                    }
                    if (lbl_1_bss_70C.cnt18 >= 5) {
                        lbl_1_bss_70C.f8[2] = lbl_1_bss_C->target.y;
                        lbl_1_bss_70C.f8[3] = 100.0f + lbl_1_bss_C->target.y;
                    }
                }
                if (lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[0].score || lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[1].score) {
                    fn_1_37DC(0x14);
                }
                if (cnt >= 2) {
                    lbl_1_bss_70C.mode = 7;
                }
            }
            break;
        case 6:
            lbl_1_bss_70C.unk1A++;
            for (i = 0, cnt = 0; i < 2; i++) {
                if (lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[i].score) {
                    if (lbl_1_bss_70C.unk1A % 2 == 0) {
                        vec.x = -10.0f * (f32) i + (5.0f + lbl_1_bss_48C[i].pos.x);
                        vec.y = 85.0f;
                        vec.z = 30.0f + lbl_1_bss_48C[i].pos.z;
                        fn_1_2B4C(&vec);
                    }
                    for (j = 0; j < lbl_1_bss_48C[i].score; j++) {
                        MDL(lbl_1_bss_48C[i].items[j]).pos.x += dir[lbl_1_bss_70C.unk24][0];
                        MDL(lbl_1_bss_48C[i].items[j]).pos.z += dir[lbl_1_bss_70C.unk24][1];
                    }
                    mdl[i]->pos.x += dir[lbl_1_bss_70C.unk24][0];
                    mdl[i]->pos.z += dir[lbl_1_bss_70C.unk24][1];
                    if (++lbl_1_bss_70C.unk26 >= 2) {
                        if (++lbl_1_bss_70C.unk24 >= 4) {
                            lbl_1_bss_70C.unk24 = 0;
                        }
                        lbl_1_bss_70C.unk26 = 0;
                    }
                }
                MDL(i + 0x5D).pos = MDL(lbl_1_bss_48C[i].items[0]).pos;
                MDL(i + 0x5F).pos = MDL(lbl_1_bss_48C[i].items[0]).pos;
            }
            if (lbl_1_bss_70C.mode6++ >= 0xA) {
                for (i = 0, cnt = 0; i < 2; i++) {
                    if (lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[i].score) {
                        omVibrate(lbl_1_bss_1EF8->pl[i].plIdx, 10, 12, 0);
                    }
                }
                if (lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[0].score || lbl_1_bss_70C.cnt18 < lbl_1_bss_48C[1].score) {
                    if (lbl_1_bss_70C.cnt18 <= 0xC) {
                        fn_1_37DC(lbl_1_bss_70C.cnt18 + 4);
                    } else {
                        fn_1_37DC(0x10);
                    }
                }
                lbl_1_bss_70C.mode = 5;
            }
            break;
        case 7:
            if (lbl_1_bss_70C.mode6++ > 0x3C) {
                if (lbl_1_bss_48C[0].score != 0 || lbl_1_bss_48C[1].score != 0) {
                    lbl_1_bss_70C.mode = 0xC;
                } else {
                    lbl_1_bss_70C.mode++;
                }
            }
            break;
        case 8:
            for (i = 0x61, j = 0; i <= 0x64; i++, j++) {
                if (i == 0x63) {
                    j = 0;
                }
                MDL(i).pos.x = mdl[j]->pos.x;
                MDL(i).pos.z = mdl[j]->pos.z;
                Hu3DModelAttrReset(MDL(i).modelId, 1);
            }
            fn_1_37DC(0x11);
            lbl_1_bss_70C.mode++;
            break;
        case 9:
            Hu3DModelScaleSet(MDL(0x61).modelId, lbl_1_bss_70C.unk40, 1.0f, lbl_1_bss_70C.unk40);
            Hu3DModelScaleSet(MDL(0x62).modelId, lbl_1_bss_70C.unk40, 1.0f, lbl_1_bss_70C.unk40);
            Hu3DModelScaleSet(MDL(0x63).modelId, lbl_1_bss_70C.unk3C, 1.0f, lbl_1_bss_70C.unk3C);
            Hu3DModelScaleSet(MDL(0x64).modelId, lbl_1_bss_70C.unk3C, 1.0f, lbl_1_bss_70C.unk3C);
            lbl_1_bss_70C.unk40 += 0.15f;
            lbl_1_bss_70C.unk3C += 0.15f;
            if (lbl_1_bss_70C.unk40 >= 1.5f) {
                lbl_1_bss_1EF8->anim[0].shiftState = 1;
                lbl_1_bss_1EF8->anim[0].shiftMot = 2;
                lbl_1_bss_1EF8->anim[0].shiftSpeed = 0.0f;
                lbl_1_bss_1EF8->anim[0].shiftLen = 8.0f;
                lbl_1_bss_1EF8->anim[0].shiftAttr = 0;
                lbl_1_bss_1EF8->anim[0].attrReset = 0x40000001;
                lbl_1_bss_1EF8->anim[1].shiftState = 1;
                lbl_1_bss_1EF8->anim[1].shiftMot = 2;
                lbl_1_bss_1EF8->anim[1].shiftSpeed = 0.0f;
                lbl_1_bss_1EF8->anim[1].shiftLen = 8.0f;
                lbl_1_bss_1EF8->anim[1].shiftAttr = 0;
                lbl_1_bss_1EF8->anim[1].attrReset = 0x40000001;
                lbl_1_bss_70C.flag[1] = 0;
                lbl_1_bss_70C.mode++;
            }
            break;
        case 10:
            if (lbl_1_bss_70C.flag[1]++ >= 0x19) {
                Hu3DModelShadowDispOff(lbl_1_bss_0.pl[0]->actor->mdlId);
                Hu3DModelShadowDispOff(lbl_1_bss_0.pl[1]->actor->mdlId);
                Hu3DMotionSpeedSet(MDL(0x86).modelId, 0.0f);
                Hu3DMotionSpeedSet(MDL(0x87).modelId, 0.0f);
                fn_1_37DC(0x13);
                lbl_1_bss_70C.mode++;
            }
            break;
        case 11:
            mdl[0]->pos.y -= 10.0f;
            mdl[1]->pos.y -= 10.0f;
            if (mdl[0]->pos.y <= -1000.0f) {
                lbl_1_bss_70C.mode++;
            }
            break;
        case 12:
            if (lbl_1_bss_70C.winMask != 0) {
                steps = 30.0f;
                sumA += fn_1_1880(&lbl_1_bss_14[0].target.x, steps, lbl_1_data_190[1].target.x, mdl[lbl_1_bss_70C.winMask & 1]->pos.x);
                sumA += fn_1_1880(&lbl_1_bss_14[0].target.y, steps, lbl_1_bss_70C.f8[0], 70.0f + mdl[lbl_1_bss_70C.winMask & 1]->pos.y);
                sumA += fn_1_1880(&lbl_1_bss_14[0].target.z, steps, lbl_1_data_190[1].target.z, mdl[lbl_1_bss_70C.winMask & 1]->pos.z);
                sumA += fn_1_1880(&lbl_1_bss_14[0].zoom, steps, 917.0f, 500.0f);
            }
            if (sumA == 0) {
                lbl_1_bss_70C.mode++;
            }
            break;
        case 13:
            ret = 1;
            break;
    }
    return ret;
}

// NONMATCHING: harmless - the original's switch on b->type tests 0 first, then <0, then 6 (a case that jumps to the end);
// only case 0 has a body, every other value returns 0 untouched, same behaviour.
int fn_1_B5F4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 unused = 0;

    switch (b->type) {
        case 0:
            lbl_1_bss_48C[b->paramB].unk16++;
            lbl_1_bss_70C.unk3A = 1;
            break;
        default:
            break;
    }
    return 0;
}

void fn_1_B654(MGACTOR *actorP, int param)
{
    s32 unused = actorP->param;
}

// VARS OK: flagged spot is the inlined sqrt() result (nan/huge branches): the original keeps the double result in an
// FPR (f21) and does frsp into dist; ours bounces it through a stack double. Same value, no variable mix-up. The
// original also spills the four box bounds to the stack where ours keeps them in FPRs.
void fn_1_B668(void)
{
    s16 unusedA = 0;
    s16 unusedB = 0;
    s16 unusedC = 0;
    s16 unusedD = 0;
    s16 unusedE = 0;
    s16 p;
    s16 j;
    s16 k;
    s16 hit;
    f32 tbl[6][6] = {
        { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 50.0f },
        { 0.0f, 0.0f, 1.0f, 50.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -50.0f },
        { 0.0f, 0.0f, 1.0f, -50.0f, 0.0f, 0.0f },
        { 0.0f, -1.0f, 0.0f, 0.0f, -50.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f, 50.0f, 0.0f },
    };
    Vec itemPos;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 segA;
    f32 segB;
    f32 scale;
    f32 radius = 35.0f;
    f32 depth;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 t;
    f32 cx;
    f32 cz;
    f32 push;
    Vec *pos;
    HU3DMODEL *mdl[2];
    for (p = 0; p < 2; p++) {
        pos = &lbl_1_bss_48C[p].pos;
        for (j = 0; j < lbl_1_bss_478.nTotal; j++) {
            if (lbl_1_bss_18[j].unk2 != 0 && lbl_1_bss_48C[p].unk44 == 0) {
                itemPos = MDL(lbl_1_bss_18[j].mdlA).pos;
                hit = 1;
                depth = 400.0f - (150.0f + pos->y);
                if (depth <= 0.0f && depth >= -20.0f) {
                    minX = itemPos.x - 50.0f;
                    maxX = 50.0f + itemPos.x;
                    minZ = itemPos.z - 50.0f;
                    maxZ = 50.0f + itemPos.z;
                    if (minX <= pos->x && maxX >= pos->x && minZ <= pos->z && maxZ >= pos->z
                        && lbl_1_bss_0.pl[p]->actor->velY > 0.0f) {
                        lbl_1_bss_0.pl[p]->actor->velY = 0.0f;
                        pos->y = 250.0f;
                        lbl_1_bss_18[j].picked = 1;
                        lbl_1_bss_18[j].plr = p;
                        lbl_1_bss_18[j].unk2 = 0;
                        lbl_1_bss_48C[p].unk44 = 1;
                        hit = 0;
                    }
                }
                if (hit != 0) {
                    for (k = 0; k < 4; k++) {
                        minX = (itemPos.x + tbl[k][3]) - 50.0f * tbl[k][0];
                        maxX = itemPos.x + tbl[k][3] + 50.0f * tbl[k][0];
                        minZ = (itemPos.z + tbl[k][5]) - 50.0f * tbl[k][2];
                        maxZ = itemPos.z + tbl[k][5] + 50.0f * tbl[k][2];
                        hit = 0;
                        switch (k) {
                            case 0:
                                if (pos->z - 10.0f > minZ) {
                                    hit = 1;
                                }
                                break;
                            case 1:
                                if (pos->x - 10.0f > minX) {
                                    hit = 1;
                                }
                                break;
                            case 2:
                                if (10.0f + pos->z < minZ) {
                                    hit = 1;
                                }
                                break;
                            case 3:
                                if (10.0f + pos->x < minX) {
                                    hit = 1;
                                }
                                break;
                        }
                        if (pos->x + radius >= minX && pos->x - radius <= maxX && pos->z + radius >= minZ && pos->z - radius <= maxZ) {
                            dx = maxX - minX;
                            dz = maxZ - minZ;
                            segA = dx * dx + dz * dz;
                            segB = -1.0f * (dx * (maxX - pos->x) + dz * (maxZ - pos->z));
                            if (segA != 0.0f) {
                                t = segB / segA;
                            } else {
                                t = 0.0f;
                            }
                            cx = maxX + dx * t;
                            cz = maxZ + dz * t;
                            dx = pos->x - cx;
                            dz = pos->z - cz;
                            dist = sqrt(dx * dx + dz * dz);
                            scale = 1.0f;
                            if (dist < radius) {
                                depth = 400.0f - (150.0f + pos->y);
                                if (depth <= 0.0f) {
                                    if (lbl_1_bss_0.pl[p]->actor->velY > 0.0f && depth >= -20.0f) {
                                        lbl_1_bss_0.pl[p]->actor->velY = 0.0f;
                                        pos->y = 250.0f;
                                        lbl_1_bss_18[j].picked = 1;
                                        lbl_1_bss_18[j].unk2 = 0;
                                        lbl_1_bss_18[j].plr = p;
                                        lbl_1_bss_48C[p].unk44 = 1;
                                    } else if (hit != 0) {
                                        if (dist <= 1.0f) {
                                            dist = 1.0f;
                                        }
                                        push = (1.0f + radius) / dist;
                                        dx = scale * (dx * push);
                                        dz = scale * (dz * push);
                                        pos->x = cx + dx;
                                        pos->z = cz + dz;
                                        if (p == 0) {
                                            unusedB = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        dx = -lbl_1_bss_48C[p].pos.x;
        dz = -lbl_1_bss_48C[p].pos.z;
        dist = sqrt(dx * dx + dz * dz);
        if (dist > 580.0f) {
            push = 580.0f / dist;
            lbl_1_bss_48C[p].pos.x = -(dx * push);
            lbl_1_bss_48C[p].pos.z = -(dz * push);
            unusedA = 1;
        }
    }
    if (lbl_1_bss_70C.camMode != 0) {
        mdl[0] = &Hu3DData[MDL(0x86).modelId];
        mdl[1] = &Hu3DData[MDL(0x87).modelId];
        dx = mdl[1]->pos.x - mdl[0]->pos.x;
        dz = mdl[1]->pos.z - mdl[0]->pos.z;
        dist = sqrt(dx * dx + dz * dz);
        if (dist < 70.0f) {
            if (dist <= 1.0f) {
                dist = 1.0f;
            }
            push = 70.0f / dist;
            dx *= push;
            dz *= push;
            if (lbl_1_bss_70C.camMode == 1) {
                mdl[0]->pos.x = mdl[1]->pos.x - dx;
                mdl[0]->pos.z = mdl[1]->pos.z - dz;
            } else {
                mdl[1]->pos.x = mdl[0]->pos.x + dx;
                mdl[1]->pos.z = mdl[0]->pos.z + dz;
            }
            lbl_1_bss_70C.unk38++;
        } else {
            lbl_1_bss_70C.unk38 = 0;
        }
    }
}

void fn_1_C650(s16 arg0)
{
    f32 tblA[4] = { 6.0f, 6.5454545f, 8.0f, 10.285714f };
    f32 tblB[4] = { 6.5454545f, 7.2f, 9.0f, 12.0f };
    s16 tblC[4] = { 14, 11, 8, 6 };
    s16 tblD[4] = { 2, 35, 40, 50 };
    s16 tblE[4] = { 1, 5, 10, 100 };

    if (lbl_1_bss_1EF8->pl[arg0].dif != 0) {
        lbl_1_bss_48C[arg0].active = 1;
        lbl_1_bss_48C[arg0].slot = lbl_1_bss_1EF8->pl[arg0].dif - 1;
        lbl_1_bss_48C[arg0].unkA0 = tblA[lbl_1_bss_48C[arg0].slot];
        lbl_1_bss_48C[arg0].unk9C = tblA[lbl_1_bss_48C[arg0].slot];
        lbl_1_bss_48C[arg0].unk98 = tblB[lbl_1_bss_48C[arg0].slot];
        lbl_1_bss_48C[arg0].unkA6 = tblC[lbl_1_bss_48C[arg0].slot];
        lbl_1_bss_48C[arg0].unk12A = tblD[lbl_1_bss_48C[arg0].slot];
        lbl_1_bss_48C[arg0].unk12E = tblE[lbl_1_bss_48C[arg0].slot];
        fn_1_D070(arg0);
    }
}

s32 fn_1_C92C(s16 arg0)
{
    s32 ret = 0;
    s16 unused = 0;

    lbl_1_bss_48C[arg0].padArg[2] = 0;
    lbl_1_bss_48C[arg0].padArg[3] = 0;
    lbl_1_bss_48C[arg0].padArg[1] = 0;
    lbl_1_bss_48C[arg0].padArg[0] = 0;
    switch (lbl_1_bss_48C[arg0].unk76) {
        case 0:
            lbl_1_bss_48C[arg0].unk76++;
            // fallthrough
        case 1:
            fn_1_D1B8(arg0);
            lbl_1_bss_48C[arg0].unk76++;
            // fallthrough
        case 2:
            if (fn_1_CC28(arg0) != 0) {
                lbl_1_bss_48C[arg0].unk76 = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_CA98(s16 arg0)
{
    s32 ret = 0;
    s16 unused = 0;

    switch (lbl_1_bss_48C[arg0].unk7C) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_48C[arg0].unk7C++;
            break;
        case 1:
            if (MgPlayerVecChase(lbl_1_bss_0.pl[arg0], (HuVecF *) &lbl_1_bss_48C[arg0].unk80, lbl_1_bss_48C[arg0].unk9C, lbl_1_bss_48C[arg0].unk98) != 0) {
                lbl_1_bss_48C[arg0].unk7C++;
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_48C[arg0].unk7C = 0;
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_CC28(s16 arg0)
{
    s16 ret = 0;
    s16 unusedA = 0;
    s16 unusedB;
    s16 done;

    switch (lbl_1_bss_48C[arg0].unkA4) {
        case 0:
            done = 0;
            unusedB = 0;
            switch (lbl_1_bss_48C[arg0].unk7C) {
                case 0:
                    MgPlayerComStkOn(lbl_1_bss_0.pl[arg0]);
                    lbl_1_bss_48C[arg0].unk7C++;
                    break;
                case 1:
                    if (MgPlayerVecChase(lbl_1_bss_0.pl[arg0], (HuVecF *) &lbl_1_bss_48C[arg0].unk80, lbl_1_bss_48C[arg0].unk9C, lbl_1_bss_48C[arg0].unk98) != 0) {
                        lbl_1_bss_48C[arg0].unk7C++;
                    }
                    break;
                case 2:
                    MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
                    lbl_1_bss_48C[arg0].unk7C = 0;
                    done = 1;
                    break;
            }
            if (done != 0) {
                lbl_1_bss_48C[arg0].unkA4++;
            } else {
                if (lbl_1_bss_48C[arg0].unk16 >= 0x3C) {
                    lbl_1_bss_48C[arg0].unk16 = 0;
                    lbl_1_bss_48C[arg0].unkA4 = 4;
                }
                if (lbl_1_bss_70C.unk3A == 0) {
                    lbl_1_bss_48C[arg0].unk16 = 0;
                }
            }
            break;
        case 1:
            if (lbl_1_bss_0.pl[arg0]->mode == 0) {
                lbl_1_bss_48C[arg0].padArg[1] |= 0x100;
                lbl_1_bss_48C[arg0].unkA8 = 0;
                lbl_1_bss_48C[arg0].unkA4++;
            }
            break;
        case 2:
            lbl_1_bss_48C[arg0].padArg[0] |= 0x100;
            if (lbl_1_bss_48C[arg0].unkA8++ >= lbl_1_bss_48C[arg0].unkA6) {
                lbl_1_bss_48C[arg0].unkA8 = 0;
                lbl_1_bss_48C[arg0].unkA4++;
            }
            break;
        case 3:
            if (lbl_1_bss_48C[arg0].unkA8++ >= lbl_1_bss_48C[arg0].unkA6) {
                lbl_1_bss_48C[arg0].unkA4 = 0;
                ret = 1;
            }
            break;
        case 4:
            lbl_1_bss_48C[arg0].unkA4 = 0;
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_D070(s16 arg0)
{
    s16 i;
    s16 j;
    s16 found;
    s16 rnd;

    for (i = 0; i < 0x40; i++) {
        if (lbl_1_bss_48C[arg0].grid[i] == 0) {
            found = 0;
            for (j = 0; j < lbl_1_bss_478.nTotal; j++) {
                if (lbl_1_bss_18[j].active != 0 && i == lbl_1_bss_18[j].cell) {
                    found = 1;
                    break;
                }
            }
            if (found == 0 && (rnd = frandmod(100)) < lbl_1_bss_48C[arg0].unk12A) {
                lbl_1_bss_48C[arg0].grid[i] = 1;
            }
        }
    }
}

void fn_1_D1B8(s16 arg0)
{
    s16 i;
    s16 cell;
    s16 cnt = 0;
    s16 best;
    s16 flag = 0;
    f32 minDist;
    f32 dx;
    f32 dz;
    f32 dist;

    lbl_1_bss_48C[arg0].grid[0] = 1;
    lbl_1_bss_48C[arg0].grid[7] = 1;
    lbl_1_bss_48C[arg0].grid[56] = 1;
    lbl_1_bss_48C[arg0].grid[63] = 1;
    cell = frandmod(lbl_1_bss_48C[arg0].unk12E);
    if (cell == 0) {
        while (1) {
            cnt++;
            cell = frandmod(64);
            flag = 1;
            if (flag == 0 && cnt < 100) {
                continue;
            }
            if (lbl_1_bss_48C[arg0].grid[cell] != 0 && cnt < 100) {
                continue;
            }
            break;
        }
        lbl_1_bss_48C[arg0].unk80.x = 100.0f * (cell % 8) - 360.0f;
        lbl_1_bss_48C[arg0].unk80.z = 100.0f * (cell / 8) - 360.0f;
        lbl_1_bss_48C[arg0].grid[cell] = 1;
        lbl_1_bss_48C[arg0].unk12C = cell;
    } else {
        i = 0;
        cnt = 0;
        minDist = 10000.0f;
        for (; i < 64; i++) {
            if (lbl_1_bss_48C[arg0].grid[i] != 0) {
                continue;
            }
            dx = lbl_1_bss_48C[arg0].pos.x - (100.0f * (i % 8) - 360.0f);
            dz = lbl_1_bss_48C[arg0].pos.z - (100.0f * (i / 8) - 360.0f);
            dist = sqrt(dx * dx + dz * dz);
            if (minDist >= dist) {
                cnt = 1;
                minDist = dist;
                best = i;
            }
        }
        if (cnt == 0) {
            cell = frandmod(64);
            lbl_1_bss_48C[arg0].unk80.x = 100.0f * (cell % 8) - 360.0f;
            lbl_1_bss_48C[arg0].unk80.z = 100.0f * (cell / 8) - 360.0f;
            lbl_1_bss_48C[arg0].grid[cell] = 1;
            lbl_1_bss_48C[arg0].unk12C = cell;
        } else {
            lbl_1_bss_48C[arg0].unk80.x = 100.0f * (best % 8) - 360.0f;
            lbl_1_bss_48C[arg0].unk80.z = 100.0f * (best / 8) - 360.0f;
            lbl_1_bss_48C[arg0].grid[best] = 1;
            lbl_1_bss_48C[arg0].unk12C = best;
        }
    }
}

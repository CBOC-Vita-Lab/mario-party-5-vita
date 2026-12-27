#include "REL/m551Dll.h"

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

// Pointer to the module work struct (lbl_1_bss_176A8), set up by fn_1_5FF4.
void *lbl_1_bss_17998;
s16 lbl_1_bss_1799C[2];
M551Slot lbl_1_bss_179A0[12];
M551Work *lbl_1_bss_17A00;
extern M551Model lbl_1_bss_16D94[0x53];

#define MDL(i) (lbl_1_bss_17A00->models[(i)])
#define MDL_ZERO_POSROT(i)           \
    do {                             \
        MDL(i).pos.x = 0.0f;         \
        MDL(i).pos.y = 0.0f;         \
        MDL(i).pos.z = 0.0f;         \
        MDL(i).rot.x = 0.0f;         \
        MDL(i).rot.y = 0.0f;         \
        MDL(i).rot.z = 0.0f;         \
    } while (0)

extern MGTIMER *fn_1_1A44(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
extern void fn_1_1AB8(MGTIMER *arg0);
extern s32 fn_1_1AE4(MGTIMER *arg0);
extern void fn_1_1B0C(MGTIMER *arg0);
extern void fn_1_2354(void);
extern void fn_1_43CC(void);
extern void fn_1_4CB0(void);
extern void fn_1_5860(s16 arg0);
extern void fn_1_5C24(s16 arg0, s16 arg1);
extern void fn_1_5FD4(void);
extern void fn_1_91C(s16 arg0);
extern void fn_1_10C4(void);
extern void fn_1_14C4(void);
extern void fn_1_170B0(void);
void fn_1_9360(void);
int fn_1_117B0(COL_NARROW_PARAM *arg0, COL_NARROW_PARAM *arg1);
void fn_1_117CC(MGACTOR *arg0, int arg1);
s16 fn_1_12178(s16 arg0);
s16 fn_1_12510(s16 arg0);
s16 fn_1_13384(s16 arg0);
s16 fn_1_13620(s16 arg0);
s16 fn_1_13AA4(s16 arg0);
s16 fn_1_13F68(s16 arg0);
s16 fn_1_143DC(s16 arg0);
s16 fn_1_14974(s16 arg0);
s32 fn_1_14FC4(s16 arg0);
void fn_1_11D34(s16 arg0);
s32 fn_1_9654(s16 arg0);
void fn_1_9934(void);
s32 fn_1_11F4C(s16 arg0);
void fn_1_115B0(void);
void fn_1_153A8(void);
s32 fn_1_A758(s16 arg0);
s16 fn_1_EA8C(void);
s32 fn_1_F814(void);
s16 fn_1_A078(s16 arg0, s16 arg1);
s16 fn_1_A5A4(s16 arg0);
s16 fn_1_ADA4(s16 arg0, s16 arg1);
s16 fn_1_B560(s16 arg0);
s16 fn_1_BE48(s16 arg0, s16 arg1);
extern s32 fn_1_5958(s16 arg0, f32 farg0);
extern void fn_1_5AC8(s16 arg0);
extern void fn_1_5BF4(void);
extern void fn_1_5CEC(s16 arg0);
extern s32 fn_1_1850(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
s16 fn_1_C680(s16 arg0, s16 arg1);
extern void fn_1_5D64(s32 arg0, s32 arg1, s32 arg2);
extern void fn_1_29DC(Vec *arg0);
extern void fn_1_3270(Vec *arg0);
extern void fn_1_41C8(M551Work *work, s16 arg1, Vec *arg2);

// Per-type step functions of the player action (called from fn_1_A078).
s16 (*lbl_1_data_5B0[5])(s16, s16) = { (s16 (*)(s16, s16)) fn_1_A5A4, fn_1_ADA4, (s16 (*)(s16, s16)) fn_1_B560, fn_1_BE48, fn_1_C680 };

void fn_1_5FF4(M551Work *work)
{
    MGACTOR_PARAM param;
    s16 tmp[12];
    Vec center = { 0.0f, 100.0f, 0.0f };
    f32 radius = 480.0f;
    Vec pos;
    s16 cnt[5] = { 0, 0, 0, 0, 0 };
    s16 lim[5] = { 1, 2, 3, 3, 3 };
    s16 i;
    s16 j;
    s16 k;
    s16 m;

    memset(&lbl_1_bss_16CB4, 0, sizeof(lbl_1_bss_16CB4));
    memset(lbl_1_bss_16A84, 0, sizeof(lbl_1_bss_16A84));
    memset(lbl_1_bss_16844, 0, sizeof(lbl_1_bss_16844));
    memset(&lbl_1_bss_1679C, 0, sizeof(lbl_1_bss_1679C));
    memset(lbl_1_bss_3C, 0, sizeof(lbl_1_bss_3C));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_17A00 = work;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_16CB4.fxPlaying[i] = -1;
    }
    for (i = 0; i < 12; i++) {
        lbl_1_bss_16CB4.order[i] = -1;
        tmp[i] = 0;
    }
    lbl_1_bss_16CB4.f5C = 0.0f;
    lbl_1_bss_16CB4.f60 = 1.0f;
    lbl_1_bss_16A84[0].fade = 255.0f;
    lbl_1_bss_16A84[1].fade = 255.0f;
    lbl_1_bss_16A84[0].f30 = 1.0f;
    lbl_1_bss_16A84[1].f30 = 1.0f;
    lbl_1_bss_16A84[0].f36 = -1;
    lbl_1_bss_16A84[1].f36 = -1;
    lbl_1_bss_16A84[0].f14 = -1;
    lbl_1_bss_16A84[1].f14 = -1;
    for (i = 0; i < 12; i++) {
        for (j = 0, k = i * 4 + 6; j < 4; j++, k++) {
            lbl_1_bss_179A0[i].mdl[j] = k;
        }
    }
    do {
        do {
            k = frandmod(12);
        } while (tmp[k] != 0);
        tmp[k] = 1;
        do {
            m = frandmod(5);
        } while (cnt[m] >= lim[m]);
        cnt[m]++;
        lbl_1_bss_16844[k].type = m;
        if (m == 0) {
            lbl_1_bss_16CB4.curIdx = k;
        }
        for (i = 0; i < 12; i++) {
            if (tmp[i] == 0) {
                i = 0x63;
            }
        }
    } while (i != 12);
    for (i = 0; i < 12; i++) {
        if (lbl_1_bss_16844[i].type == 0) {
            lbl_1_bss_16CB4.f4C = i;
        }
    }
    for (i = 0; i < 12; i++) {
        do {
            k = frandmod(12);
            m = 0;
            for (j = 0; j < 12; j++) {
                if (lbl_1_bss_16CB4.order[j] == k) {
                    m = 1;
                }
            }
        } while (m != 0);
        lbl_1_bss_16CB4.order[i] = k;
    }
    for (i = 0; i < 6; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 2);
        MDL_ZERO_POSROT(i);
        if (i == 0) {
            Hu3DModelShadowMapSet(MDL(i).modelId);
        } else {
            if (i == 4) {
                Hu3DMotionSpeedSet(MDL(i).modelId, 0.5f);
            } else {
                Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
            }
            Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
            Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
        }
        Hu3DModelAttrReset(MDL(i).modelId, 1);
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
    }
    MDL(0x50).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[0x18], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(MDL(0x50).modelId, 1);
    Hu3DModelCameraSet(MDL(0x50).modelId, 1);
    MDL_ZERO_POSROT(0x50);
    tmp[0] = 6;
    tmp[1] = 7;
    tmp[2] = 8;
    tmp[3] = 0x17;
    for (i = 6, j = 0, k = 0; i <= 0x35; i++, j++, k++) {
        if (j >= 4) {
            j = 0;
        }
        pos.x = center.x + radius * cos(M_PI * (30.0f * ((i - 6) / 4)) / 180.0);
        pos.y = 0.1f + center.y;
        pos.z = center.z + radius * sin(M_PI * (30.0f * ((i - 6) / 4)) / 180.0);
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[tmp[j]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        if (j != 0) {
            Hu3DModelLayerSet(MDL(i).modelId, 0);
        } else {
            Hu3DModelLayerSet(MDL(i).modelId, 3);
        }
        MDL(i).pos.x = pos.x;
        MDL(i).pos.y = pos.y;
        MDL(i).pos.z = pos.z;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        if (tmp[j] == 7 || tmp[j] == 7) {
            Hu3DModelShadowMapSet(MDL(i).modelId);
        }
        if (i == 0x2B) {
            MDL(i).pos.x = pos.x;
            MDL(i).pos.y = pos.y - 26.0f;
            MDL(i).pos.z = pos.z;
        }
    }
    for (i = 0; i < 12; i++) {
        for (j = 0; j <= 1; j++) {
            Hu3DModelAttrReset(MDL(lbl_1_bss_179A0[i].mdl[j]).modelId, 1);
        }
    }
    for (i = 0x36; i <= 0x37; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[10], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 3);
        MDL_ZERO_POSROT(i);
        Hu3DModelShadowSet(MDL(i).modelId);
        Hu3DModelShadowDispOn(MDL(i).modelId);
    }
    for (i = 0x38; i <= 0x39; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[9], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 0);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DModelShadowMapSet(MDL(i).modelId);
        MDL_ZERO_POSROT(i);
    }
    for (i = 0x3A, j = 0xB; i <= 0x3D; i++, j++) {
        if (i == 0x3C) {
            j = 0xB;
        }
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[j], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 3);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        MDL_ZERO_POSROT(i);
    }
    tmp[0] = 0x10;
    tmp[1] = 0x10;
    tmp[2] = 0xD;
    tmp[3] = 0xE;
    tmp[4] = 0xF;
    tmp[5] = 0x10;
    tmp[6] = 0x10;
    tmp[7] = 0xD;
    tmp[8] = 0xE;
    tmp[9] = 0xF;
    for (i = 0x3E, j = 0; i <= 0x47; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[tmp[j]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        if (j == 0x10) {
            Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
            Hu3DModelLayerSet(MDL(i).modelId, 3);
        } else {
            Hu3DModelLayerSet(MDL(i).modelId, 3);
        }
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        MDL_ZERO_POSROT(i);
    }
    for (i = 0x48, j = 0x11; i <= 0x4B; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[j], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
    }
    for (i = 0x4C, j = 0; i <= 0x4E; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[0x15], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 3);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
        Hu3DMotionTimeSet(MDL(i).modelId, 30.0f * j);
        Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
        Hu3DModelTPLvlSet(MDL(i).modelId, lbl_1_bss_16CB4.f5C);
        MDL_ZERO_POSROT(i);
    }
    MDL(0x4F).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_17A00->data[0x16], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(MDL(0x4F).modelId, 1);
    Hu3DModelCameraSet(MDL(0x4F).modelId, 1);
    Hu3DModelLayerSet(MDL(0x4F).modelId, 3);
    Hu3DModelTPLvlSet(MDL(0x4F).modelId, lbl_1_bss_16CB4.f5C);
    MDL_ZERO_POSROT(0x4F);
    for (i = 0, j = 0; i <= 0xB; i++, j++) {
        lbl_1_bss_0.colMdl[i] = MDL(lbl_1_bss_179A0[j].mdl[3]).modelId;
    }
    lbl_1_bss_0.colMdl[12] = MDL(0x50).modelId;
    MgActorColMapInit(lbl_1_bss_0.colMdl, 0xD, 5);
    param.height = 150.0f;
    param.radius = 35.0f;
    param.param = 0;
    param.type = 0;
    param.narrowHook = fn_1_117B0;
    param.attr = 0x8000;
    param.correctHookParam = 0;
    param.correctHook = fn_1_117CC;
    lbl_1_bss_0.pl[0] = MgPlayerCreate(lbl_1_bss_17A00->pl[0].plIdx, &param, 4, 1, -1, NULL);
    lbl_1_bss_0.pl[0]->actor->pos.x = -200.0f;
    lbl_1_bss_0.pl[0]->actor->pos.y = 140.0f;
    lbl_1_bss_0.pl[0]->actor->pos.z = 0.0f;
    Hu3DModelShadowSet(lbl_1_bss_0.pl[0]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[0]->actor->mdlId);
    MDL(0x51).modelId = lbl_1_bss_0.pl[0]->actor->mdlId;
    param.param = 1;
    lbl_1_bss_0.pl[1] = MgPlayerCreate(lbl_1_bss_17A00->pl[1].plIdx, &param, 4, 1, -1, NULL);
    lbl_1_bss_0.pl[1]->actor->pos.x = 200.0f;
    lbl_1_bss_0.pl[1]->actor->pos.y = 140.0f;
    lbl_1_bss_0.pl[1]->actor->pos.z = 0.0f;
    Hu3DModelShadowSet(lbl_1_bss_0.pl[1]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[1]->actor->mdlId);
    MDL(0x52).modelId = lbl_1_bss_0.pl[1]->actor->mdlId;
#ifdef TARGET_PC /* a model's id as the place in the table of 0x53 models: mostly far behind its end */
    if((u16)MDL(0x51).modelId < 0x53)
#endif
    Hu3DModelLayerSet(MDL(MDL(0x51).modelId).modelId, 2);
#ifdef TARGET_PC
    if((u16)MDL(0x52).modelId < 0x53)
#endif
    Hu3DModelLayerSet(MDL(MDL(0x52).modelId).modelId, 2);
    CharModelStepFxSet(lbl_1_bss_17A00->pl[0].charNo, 0);
    CharModelStepFxSet(lbl_1_bss_17A00->pl[1].charNo, 0);
    CharEffectLayerSet(5);
    fn_1_11D34(0);
    fn_1_11D34(1);
    lbl_1_bss_16A84[0].height = CharModelHeightGet(lbl_1_bss_0.pl[0]->charNo);
    lbl_1_bss_16A84[1].height = CharModelHeightGet(lbl_1_bss_0.pl[1]->charNo);
    lbl_1_bss_16A84[0].hook = CharModelItemHookGet(lbl_1_bss_0.pl[0]->charNo, 4, 4);
    lbl_1_bss_16A84[1].hook = CharModelItemHookGet(lbl_1_bss_0.pl[1]->charNo, 4, 4);
    lbl_1_bss_16A84[0].gravity = lbl_1_bss_0.pl[0]->actor->gravity;
    lbl_1_bss_16A84[1].gravity = lbl_1_bss_0.pl[1]->actor->gravity;
    fn_1_170B0();
    fn_1_5860(0);
    fn_1_5860(1);
    fn_1_2354();
    fn_1_9360();
    lbl_1_bss_16CB4.timerP = fn_1_1A44(0, 0x3C, 0, 292.0f, 64.0f);
}

s32 fn_1_805C(M551Work *work)
{
    Vec pos;
    s32 i;

    fn_1_5FF4(work);
    for (i = 0; i < 10; i++) {
        MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
        MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
        pos.x = -200.0f;
        pos.y = 110.0f;
        pos.z = 0.0f;
        MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
        pos.x = 200.0f;
        pos.y = 110.0f;
        pos.z = 0.0f;
        MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
        MgActorExec();
    }
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].pos = pos;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].pos = pos;
    return 1;
}

s16 fn_1_81F4(void)
{
    s16 ret = 0;

    ret = fn_1_EA8C();
    fn_1_9360();
    return ret;
}

s32 fn_1_822C(void)
{
    lbl_1_bss_16CB4.phase = 0;
    lbl_1_bss_16CB4.f02 = 0;
    lbl_1_bss_16CB4.f04 = 0;
    fn_1_9360();
    return 0;
}

s32 fn_1_828C(void)
{
    Vec pos;
    s32 done;
    s16 allDone;
    s16 i;

    done = 0;
    allDone = 1;
    switch (lbl_1_bss_16CB4.phase) {
        case 0:
            fn_1_1AB8(lbl_1_bss_16CB4.timerP);
            lbl_1_bss_16CB4.phase++;
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_16A84[i].active != 0) {
                    fn_1_11F4C(i);
                }
                allDone *= fn_1_9654(i);
            }
            if (fn_1_1AE4(lbl_1_bss_16CB4.timerP) != 0) {
                lbl_1_bss_16CB4.f54 = 1;
            }
            if (allDone != 0) {
                lbl_1_bss_16A84[0].f3C = 1;
                lbl_1_bss_16A84[1].f3C = 1;
                lbl_1_bss_16CB4.phase++;
            }
            break;
        case 2:
            if (lbl_1_bss_16CB4.winner == 0) {
                fn_1_5C24(1, 0x64);
            }
            lbl_1_bss_16CB4.timer = 0;
            lbl_1_bss_16CB4.phase++;
            break;
        case 3:
            if (lbl_1_bss_16CB4.timer++ > 0x1E) {
                s32 plIdx;

                if (lbl_1_bss_16CB4.winner == 0) {
                    fn_1_1B0C(lbl_1_bss_16CB4.timerP);
                }
                Hu3DModelAttrReset(MDL(0x51).modelId, 1);
                Hu3DModelAttrReset(MDL(0x52).modelId, 1);
                if (lbl_1_bss_16CB4.winner != 0) {
                    MgSeqWinnerSet(lbl_1_bss_17A00->pl[lbl_1_bss_16CB4.winner & 1].charNo, -1, -1, -1);
                    plIdx = lbl_1_bss_17A00->pl[lbl_1_bss_16CB4.winner & 1].plIdx;
                    if (_CheckFlag(0x1000F) == 0) {
                        GwPlayer[plIdx].mgCoinBonus = 0xA;
                    }
                } else {
                    MgSeqWinnerSet(-1, -1, -1, -1);
                }
                done = 1;
            }
            break;
    }
    fn_1_9360();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_16A84[i].active != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], lbl_1_bss_16A84[i].stkX, lbl_1_bss_16A84[i].stkY, lbl_1_bss_16A84[i].btnDown, lbl_1_bss_16A84[i].btn);
        }
        if (lbl_1_bss_16A84[i].f3C != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], 0, 0, 0, 0);
        }
    }
    fn_1_9934();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].posPrev.x = pos.x;
    lbl_1_bss_16A84[0].posPrev.y = pos.y;
    lbl_1_bss_16A84[0].posPrev.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].posPrev.x = pos.x;
    lbl_1_bss_16A84[1].posPrev.y = pos.y;
    lbl_1_bss_16A84[1].posPrev.z = pos.z;
    MgActorExec();
    fn_1_115B0();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_16A84[i].f38 != 0 || lbl_1_bss_16A84[i].f34 != 0) {
            MgActorPosGet(lbl_1_bss_0.pl[i]->actor, &pos);
            pos.x = lbl_1_bss_16A84[i].posPrev.x;
            pos.z = lbl_1_bss_16A84[i].posPrev.z;
            MgActorPosUpdate(lbl_1_bss_0.pl[i]->actor, &pos);
        }
    }
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].pos.x = pos.x;
    lbl_1_bss_16A84[0].pos.y = pos.y;
    lbl_1_bss_16A84[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].pos.x = pos.x;
    lbl_1_bss_16A84[1].pos.y = pos.y;
    lbl_1_bss_16A84[1].pos.z = pos.z;
    fn_1_153A8();
    pos.x = lbl_1_bss_16A84[0].pos.x;
    pos.y = lbl_1_bss_16A84[0].pos.y;
    pos.z = lbl_1_bss_16A84[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
    pos.x = lbl_1_bss_16A84[1].pos.x;
    pos.y = lbl_1_bss_16A84[1].pos.y;
    pos.z = lbl_1_bss_16A84[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(MDL(i + 0x51).modelId, lbl_1_bss_16A84[i].pos.x, lbl_1_bss_16A84[i].pos.y, lbl_1_bss_16A84[i].pos.z);
    }
    return done;
}

s32 fn_1_89B0(void)
{
    Vec pos;
    s32 i;

    lbl_1_bss_16CB4.phase = 0;
    lbl_1_bss_16CB4.f02 = 0;
    lbl_1_bss_16CB4.f04 = 0;
    lbl_1_bss_16CB4.timer = 0;
    if (lbl_1_bss_16CB4.winner != 0) {
        fn_1_A758(lbl_1_bss_16CB4.winner & 1);
    }
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].posPrev.x = pos.x;
    lbl_1_bss_16A84[0].posPrev.y = pos.y;
    lbl_1_bss_16A84[0].posPrev.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].posPrev.x = pos.x;
    lbl_1_bss_16A84[1].posPrev.y = pos.y;
    lbl_1_bss_16A84[1].posPrev.z = pos.z;
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].pos.x = pos.x;
    lbl_1_bss_16A84[0].pos.y = pos.y;
    lbl_1_bss_16A84[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].pos.x = pos.x;
    lbl_1_bss_16A84[1].pos.y = pos.y;
    lbl_1_bss_16A84[1].pos.z = pos.z;
    fn_1_153A8();
    pos.x = lbl_1_bss_16A84[0].pos.x;
    pos.y = lbl_1_bss_16A84[0].pos.y;
    pos.z = lbl_1_bss_16A84[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
    pos.x = lbl_1_bss_16A84[1].pos.x;
    pos.y = lbl_1_bss_16A84[1].pos.y;
    pos.z = lbl_1_bss_16A84[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(MDL(i + 0x51).modelId, lbl_1_bss_16A84[i].pos.x, lbl_1_bss_16A84[i].pos.y, lbl_1_bss_16A84[i].pos.z);
    }
    fn_1_9360();
    return 0;
}

s16 fn_1_8CBC(void)
{
    s16 ret = 0;

    if (lbl_1_bss_16CB4.winner != 0) {
        fn_1_A758(lbl_1_bss_16CB4.winner & 1);
    }
    ret = fn_1_F814();
    fn_1_9360();
    return ret;
}

s32 fn_1_8D20(void)
{
    HU3DMODEL *mdl;
    M551Anim *a;

    mdl = &Hu3DData[MDL((lbl_1_bss_16CB4.winner & 1) + 0x51).modelId];
    if (lbl_1_bss_17A00->f178 == 0) {
        if (lbl_1_bss_16CB4.winner != 0) {
            a = &lbl_1_bss_17A00->anim[lbl_1_bss_16CB4.winner & 1];
            a->motNo = 9;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            a = &lbl_1_bss_17A00->anim[(lbl_1_bss_16CB4.winner & 2) >> 1];
            a->motNo = 0xA;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
        } else {
            a = &lbl_1_bss_17A00->anim[0];
            a->motNo = 0xA;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            a = &lbl_1_bss_17A00->anim[1];
            a->motNo = 0xA;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            CharLoseVoicePlay(lbl_1_bss_17A00->pl[0].charNo, lbl_1_bss_17A00->pl[1].charNo, -1, -1);
        }
        lbl_1_bss_17A00->f178 = 1;
        lbl_1_bss_16CB4.f08 = mdl->rot.y;
    }
    fn_1_9360();
    if (lbl_1_bss_16CB4.winner != 0) {
        CharModelVoiceVolSet(lbl_1_bss_17A00->pl[lbl_1_bss_16CB4.winner & 1].charNo, 0x7F);
        CharModelVoicePanSet(lbl_1_bss_17A00->pl[lbl_1_bss_16CB4.winner & 1].charNo, 0x40);
    }
    return 0;
}

s32 fn_1_8FF4(void)
{
    s32 ret = 1;

    fn_1_9360();
    return ret;
}

s32 fn_1_9024(void)
{
    s32 ret = 1;

    fn_1_5FD4();
    MgActorKill(lbl_1_bss_0.pl[0]->actor);
    MgActorKill(lbl_1_bss_0.pl[1]->actor);
    if (lbl_1_bss_1679C.active != 0) {
        fn_1_43CC();
    }
    return ret;
}

void fn_1_9094(void)
{
    HU3DMODEL *m0;
    HU3DMODEL *m1;
    s16 i;
    s16 pan;
    f32 fVol;
    f32 fPan;

    m0 = &Hu3DData[MDL(0x51).modelId];
    m1 = &Hu3DData[MDL(0x52).modelId];
    for (i = 0; i < 0x51; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    fVol = 0.026956521f * m0->pos.z;
    fPan = 0.055652175f * m0->pos.x;
    pan = 64.0f + fPan;
    CharModelVoiceVolSet(lbl_1_bss_17A00->pl[0].charNo, 111.0f + fVol);
    CharModelVoicePanSet(lbl_1_bss_17A00->pl[0].charNo, pan);
    fVol = 0.026956521f * m1->pos.z;
    fPan = 0.055652175f * m1->pos.x;
    pan = 64.0f + fPan;
    CharModelVoiceVolSet(lbl_1_bss_17A00->pl[1].charNo, 111.0f + fVol);
    CharModelVoicePanSet(lbl_1_bss_17A00->pl[1].charNo, pan);
}

void fn_1_9360(void)
{
    HU3DMODEL *m0;
    HU3DMODEL *m1;
    s16 i;
    s16 pan;
    f32 fVol;
    f32 fPan;

    m0 = &Hu3DData[MDL(0x51).modelId];
    m1 = &Hu3DData[MDL(0x52).modelId];
    for (i = 0; i < 0x51; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    fVol = 0.026956521f * m0->pos.z;
    fPan = 0.055652175f * m0->pos.x;
    pan = 64.0f + fPan;
    CharModelVoiceVolSet(lbl_1_bss_17A00->pl[0].charNo, 111.0f + fVol);
    CharModelVoicePanSet(lbl_1_bss_17A00->pl[0].charNo, pan);
    fVol = 0.026956521f * m1->pos.z;
    fPan = 0.055652175f * m1->pos.x;
    pan = 64.0f + fPan;
    CharModelVoiceVolSet(lbl_1_bss_17A00->pl[1].charNo, 111.0f + fVol);
    CharModelVoicePanSet(lbl_1_bss_17A00->pl[1].charNo, pan);
    if (lbl_1_bss_1679C.active != 0) {
        fn_1_4CB0();
    }
    fn_1_91C(0);
    fn_1_10C4();
    fn_1_14C4();
}

s32 fn_1_9654(s16 arg0)
{
    s32 ret = 0;

    switch (lbl_1_bss_16A84[arg0].state) {
        case 0:
            if (lbl_1_bss_16A84[arg0].f34 != 0) {
                if (lbl_1_bss_16844[lbl_1_bss_16A84[arg0].f36].f0A != 0) {
                    lbl_1_bss_16A84[arg0].state++;
                }
            } else if (lbl_1_bss_16CB4.winner != 0 || lbl_1_bss_16CB4.f54 != 0) {
                lbl_1_bss_16A84[arg0].f3C = 1;
                lbl_1_bss_16A84[arg0].state = 2;
            }
            break;
        case 1:
            if (fn_1_A078(arg0, lbl_1_bss_16844[lbl_1_bss_16A84[arg0].f36].type) != 0) {
                if (lbl_1_bss_16844[lbl_1_bss_16A84[arg0].f36].type != 0) {
                    lbl_1_bss_16844[lbl_1_bss_16A84[arg0].f36].s0 = 0;
                    lbl_1_bss_16844[lbl_1_bss_16A84[arg0].f36].f0A = 0;
                    lbl_1_bss_16A84[arg0].f34 = 0;
                    lbl_1_bss_16A84[arg0].f36 = -1;
                }
                lbl_1_bss_16A84[arg0].state = 0;
                if (lbl_1_bss_16CB4.winner != 0 || lbl_1_bss_16CB4.f54 != 0) {
                    lbl_1_bss_16A84[arg0].f3C = 1;
                    lbl_1_bss_16A84[arg0].state = 2;
                }
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_9934(void)
{
    f32 diff;
    s16 i;

    for (i = 0; i < 12; i++) {
        if (lbl_1_bss_16844[i].s0 != lbl_1_bss_16844[i].s2) {
            switch (lbl_1_bss_16844[i].s0) {
                case 0:
                    lbl_1_bss_16844[i].f10 = 100.1f;
                    lbl_1_bss_16844[i].f14 = 1.8f;
                    break;
                case 1:
                    lbl_1_bss_16844[i].f10 = 96.5f;
                    if (MDL(lbl_1_bss_179A0[i].mdl[1]).pos.y >= 96.5f) {
                        lbl_1_bss_16844[i].f14 = -1.8f;
                    } else {
                        lbl_1_bss_16844[i].f14 = 1.8f;
                    }
                    break;
                case 2:
                    lbl_1_bss_16844[i].f10 = 82.1f;
                    lbl_1_bss_16844[i].f14 = -1.8f;
                    Hu3DModelAttrReset(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 1);
                    Hu3DModelAttrSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0x40000001);
                    Hu3DMotionSpeedSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 1.5f);
                    Hu3DMotionTimeSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0.0f);
                    break;
            }
            lbl_1_bss_16844[i].s4 = 1;
            lbl_1_bss_16844[i].s2 = lbl_1_bss_16844[i].s0;
            lbl_1_bss_16844[i].s6 = 0;
        }
        if (lbl_1_bss_16844[i].s4 != 0) {
            if ((MDL(lbl_1_bss_179A0[i].mdl[1]).pos.y - lbl_1_bss_16844[i].f10) > 0.0f) {
                diff = MDL(lbl_1_bss_179A0[i].mdl[1]).pos.y - lbl_1_bss_16844[i].f10;
            } else {
                diff = -1.0f * (MDL(lbl_1_bss_179A0[i].mdl[1]).pos.y - lbl_1_bss_16844[i].f10);
            }
            MDL(lbl_1_bss_179A0[i].mdl[1]).pos.y += lbl_1_bss_16844[i].f14;
            MDL(lbl_1_bss_179A0[i].mdl[2]).pos.y += lbl_1_bss_16844[i].f14;
            MDL(lbl_1_bss_179A0[i].mdl[3]).pos.y += lbl_1_bss_16844[i].f14;
            if (diff <= 2.0f) {
                MDL(lbl_1_bss_179A0[i].mdl[1]).pos.y = lbl_1_bss_16844[i].f10;
                MDL(lbl_1_bss_179A0[i].mdl[2]).pos.y = lbl_1_bss_16844[i].f10;
                MDL(lbl_1_bss_179A0[i].mdl[3]).pos.y = lbl_1_bss_16844[i].f10;
                lbl_1_bss_16844[i].s4 = 0;
                lbl_1_bss_16844[i].f0A = 1;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (lbl_1_bss_16844[i].s0 == 1) {
            lbl_1_bss_16844[i].s0 = 0;
        }
    }
}

s16 fn_1_A078(s16 arg0, s16 arg1)
{
    s16 tbl[2][5] = { { 0, 0x36, 0, 0x3A, 0x3E }, { 0, 0x37, 0, 0x3C, 0x43 } };
    s16 ret = 0;
    s32 pan;
    s32 vol;
    f32 fVol;
    f32 fPan;

    switch (lbl_1_bss_16A84[arg0].f20) {
        case 0:
            lbl_1_bss_16A84[arg0].f3C = 1;
            lbl_1_bss_16A84[arg0].f82[lbl_1_bss_16A84[arg0].f36]++;
            if (arg1 == 0) {
                fVol = 0.026956521f * MDL(arg0 + 0x51).pos.z;
                fPan = 0.055652175f * MDL(arg0 + 0x51).pos.x;
                vol = 111.0f + fVol;
                pan = 64.0f + fPan;
                fn_1_5D64(7, vol, pan);
            }
            lbl_1_bss_16A84[arg0].f20++;
            break;
        case 1:
            if (lbl_1_bss_0.pl[arg0]->mode == 0) {
                if (arg1 == 0) {
                    fn_1_5C24(1, 0x3E8);
                }
                lbl_1_bss_16A84[arg0].f20++;
            }
            break;
        case 2:
            lbl_1_bss_0.pl[arg0]->actor->gravity = 0.0f;
            lbl_1_bss_16A84[arg0].f20++;
            break;
        case 3:
            if (lbl_1_bss_16A84[arg0].f26++ > 0x14) {
                if (arg1 != 0) {
                    Hu3DModelAttrSet(MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].f36].mdl[2]).modelId, 1);
                }
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f20++;
            }
            if (arg1 == 0) {
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f20++;
            }
            break;
        case 4:
            if (lbl_1_data_5B0[arg1](arg0, tbl[arg0][arg1]) != 0) {
                if (arg1 != 0) {
                    lbl_1_bss_0.pl[arg0]->actor->gravity = lbl_1_bss_16A84[arg0].gravity;
                    MgPlayerAttrReset(lbl_1_bss_0.pl[arg0], 4);
                    MgPlayerAttrReset(lbl_1_bss_0.pl[arg0 ^ 1], 2);
                }
                lbl_1_bss_16A84[arg0].f20++;
            }
            break;
        case 5:
            lbl_1_bss_16A84[arg0].f3C = 0;
            lbl_1_bss_16A84[arg0].f20 = 0;
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_A5A4(s16 arg0)
{
    Vec pos;
    Vec tmp;
    s16 ret = 0;

    switch (lbl_1_bss_16A84[arg0].f22) {
        case 0:
            pos.x = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.x;
            pos.y = 1000.0f;
            pos.z = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.z;
            tmp = pos;
            fn_1_41C8(lbl_1_bss_17A00, 0x48, &tmp);
            lbl_1_bss_16A84[arg0].f22++;
            break;
        case 1:
            lbl_1_bss_16A84[arg0].f26 = 0;
            lbl_1_bss_16A84[arg0].f22 = 0;
            lbl_1_bss_16CB4.winner = arg0 | ((arg0 ^ 1) * 2);
            ret = 1;
            break;
    }
    return ret;
}

// NONMATCHING: switch dispatch order differs (case 0 falls through into case 1); logic identical
s32 fn_1_A758(s16 arg0)
{
    Vec pos;
    f32 d;
    f32 t;
    s16 cnt = 0;
    s16 i;
    s16 step;
    s32 den;
    s32 ret = 0;

    switch (lbl_1_bss_16A84[arg0].f24) {
        case 0:
            pos.x = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.x;
            pos.y = 0.0f;
            pos.z = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.z;
            for (i = 0x4C; i <= 0x4E; i++) {
                Hu3DModelAttrReset(MDL(i).modelId, 1);
                Hu3DMotionSpeedSet(MDL(i).modelId, 1.0f);
                MDL(i).pos.x = pos.x;
                MDL(i).pos.y = pos.y;
                MDL(i).pos.z = pos.z;
            }
            Hu3DModelAttrReset(MDL(0x4F).modelId, 1);
            MDL(0x4F).pos.x = pos.x;
            MDL(0x4F).pos.y = pos.y;
            MDL(0x4F).pos.z = pos.z;
            fn_1_1B0C(lbl_1_bss_16CB4.timerP);
            lbl_1_bss_16CB4.f64 = 1.0f;
            lbl_1_bss_16A84[arg0].f24++;
            // fallthrough
        case 1:
            den = 60;
            step = 200 / den;
            if ((lbl_1_bss_34->col.r -= step) <= 0x37) {
                lbl_1_bss_34->col.r = 0x37;
                cnt++;
            }
            if ((lbl_1_bss_34->col.g -= step) <= 0x37) {
                lbl_1_bss_34->col.g = 0x37;
                cnt++;
            }
            if ((lbl_1_bss_34->col.b -= step) <= 0x37) {
                lbl_1_bss_34->col.b = 0x37;
                cnt++;
            }
            if ((lbl_1_bss_34->col.a -= step) <= 0x37) {
                lbl_1_bss_34->col.a = 0x37;
                cnt++;
            }
            d = 0.3f / den;
            lbl_1_bss_16CB4.f64 += 2.0f * d;
            t = lbl_1_bss_16CB4.f60 - d;
            lbl_1_bss_16CB4.f60 = t;
            if (t <= 0.7f) {
                lbl_1_bss_16CB4.f64 -= 2.0f * d;
                lbl_1_bss_16CB4.f60 = 0.7f;
                cnt++;
            }
            Hu3DModelAmbSet(MDL(arg0 + 0x51).modelId, lbl_1_bss_16CB4.f64, lbl_1_bss_16CB4.f64, lbl_1_bss_16CB4.f64);
            Hu3DAmbColorSet(lbl_1_bss_16CB4.f60, lbl_1_bss_16CB4.f60, lbl_1_bss_16CB4.f60);
            t = lbl_1_bss_16CB4.f5C + 1.0f / (den * 2);
            lbl_1_bss_16CB4.f5C = t;
            if (t >= 1.0f) {
                lbl_1_bss_16CB4.f5C = 1.0f;
                cnt++;
            }
            Hu3DModelTPLvlSet(MDL(0x4C).modelId, lbl_1_bss_16CB4.f5C);
            Hu3DModelTPLvlSet(MDL(0x4D).modelId, lbl_1_bss_16CB4.f5C);
            Hu3DModelTPLvlSet(MDL(0x4E).modelId, lbl_1_bss_16CB4.f5C);
            Hu3DModelTPLvlSet(MDL(0x4F).modelId, lbl_1_bss_16CB4.f5C);
            if (cnt >= 6) {
                lbl_1_bss_16A84[arg0].f24++;
            }
            break;
        case 2:
            lbl_1_bss_16A84[arg0].f24++;
            break;
    }
    return ret;
}

// NONMATCHING: original has extra spilled locals (frame 0x60 vs 0x40); structure verified identical
s16 fn_1_ADA4(s16 arg0, s16 arg1)
{
    HU3DMODEL *mdl;
    M551Anim *a;
    f32 t;
    s16 ret;

    mdl = &Hu3DData[MDL(arg0 + 0x51).modelId];
    a = &lbl_1_bss_17A00->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_16A84[arg0].f22) {
        case 0:
            MDL(arg1).pos.x = lbl_1_bss_0.pl[arg0]->actor->pos.x;
            MDL(arg1).pos.y = 1200.0f;
            MDL(arg1).pos.z = lbl_1_bss_0.pl[arg0]->actor->pos.z;
            lbl_1_bss_16A84[arg0].f30 = 1.0f;
            Hu3DModelTPLvlSet(MDL(arg1).modelId, lbl_1_bss_16A84[arg0].f30);
            Hu3DModelAttrReset(MDL(arg1).modelId, 1);
            a->motNo = 6;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            lbl_1_bss_16A84[arg0].f2C = -40.0f;
            lbl_1_bss_16A84[arg0].f22++;
            break;
        case 1:
            if (a->endFlag != 0) {
                fn_1_5D64(3, (s32) (111.0f + (0.026956521f * MDL(arg1).pos.z)), (s32) (64.0f + (0.055652175f * MDL(arg1).pos.x)));
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 2:
            MDL(arg1).pos.y += lbl_1_bss_16A84[arg0].f2C;
            if (MDL(arg1).pos.y <= 100.0f) {
                MDL(arg1).pos.y = 100.0f;
                fn_1_29DC(&MDL(arg1).pos);
                mdl->pos.y += 1.0f;
                a->motNo = 0xB;
                a->speed = 0.0f;
                a->time = 10.0f;
                a->attr = 0;
                a->attrReset = 0x40000001;
                omVibrate(lbl_1_bss_17A00->pl[arg0].plIdx, 0x14, 0xC, 0);
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 3:
            if (lbl_1_bss_16A84[arg0].f26++ > 0x1E) {
                fn_1_3270(&MDL(arg1).pos);
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 4:
            if (lbl_1_bss_16A84[arg0].f26++ > 5) {
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 5:
            if ((lbl_1_bss_16A84[arg0].f30 -= 0.05f) <= 0.0f) {
                Hu3DModelAttrSet(MDL(arg1).modelId, 1);
                lbl_1_bss_16A84[arg0].f30 = 1.0f;
                lbl_1_bss_16A84[arg0].f22++;
                a->speed = 2.0f;
            }
            Hu3DModelTPLvlSet(MDL(arg1).modelId, lbl_1_bss_16A84[arg0].f30);
            break;
        case 6:
            if (a->endFlag != 0) {
                mdl->pos.y -= 1.0f;
                a->shiftState = 1;
                a->shiftMot = 0;
                a->shiftSpeed = 0.0f;
                a->shiftLen = 8.0f;
                a->shiftAttr = 0;
                a->attrReset = 0x40000001;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 7:
            if (a->shiftState == 3) {
                a->motNo = 0;
                a->speed = 1.0f;
                a->time = 0.0f;
                a->attr = 0x40000001;
                a->attrReset = 0;
                lbl_1_bss_16A84[arg0].f22 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_B560(s16 arg0)
{
    Vec pos;
    M551Anim *a;
    s16 ret;

    a = &lbl_1_bss_17A00->anim[arg0];
    ret = 0;
    MgActorPosGet(lbl_1_bss_0.pl[arg0]->actor, &pos);
    lbl_1_bss_16A84[arg0].pos.x = pos.x;
    lbl_1_bss_16A84[arg0].pos.y = pos.y;
    lbl_1_bss_16A84[arg0].pos.z = pos.z;
    switch (lbl_1_bss_16A84[arg0].f22) {
        case 0:
            a->shiftState = 1;
            a->shiftMot = 8;
            a->shiftSpeed = 0.0f;
            a->shiftLen = 8.0f;
            a->shiftAttr = 0x40000001;
            a->attrReset = 0;
            Hu3DModelAttrReset(MDL(arg0 + 0x38).modelId, 1);
            Hu3DMotionSpeedSet(MDL(arg0 + 0x38).modelId, 1.0f);
            Hu3DMotionTimeSet(MDL(arg0 + 0x38).modelId, 0.0f);
            MDL(arg0 + 0x38).pos = MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].f36].mdl[1]).pos;
            Hu3DModelAttrSet(MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].f36].mdl[1]).modelId, 1);
            Hu3DModelAttrSet(MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].f36].mdl[2]).modelId, 1);
            lbl_1_bss_16A84[arg0].f2C = 44.72f;
            omVibrate(lbl_1_bss_17A00->pl[arg0].plIdx, 0x14, 0xC, 0);
            fn_1_5D64(4, (s32) (111.0f + (0.026956521f * MDL(arg0 + 0x38).pos.z)), (s32) (64.0f + (0.055652175f * MDL(arg0 + 0x38).pos.x)));
            lbl_1_bss_16A84[arg0].f22++;
            break;
        case 1:
            lbl_1_bss_16A84[arg0].pos.y += lbl_1_bss_16A84[arg0].f2C;
            lbl_1_bss_16A84[arg0].f2C -= 1.0f;
            if (lbl_1_bss_16A84[arg0].f2C <= 0.0f) {
                lbl_1_bss_16A84[arg0].f2C = 0.0f;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 2:
            lbl_1_bss_16A84[arg0].pos.y += lbl_1_bss_16A84[arg0].f2C;
            lbl_1_bss_16A84[arg0].f2C -= 1.0f;
            if (lbl_1_bss_16A84[arg0].pos.y <= 125.0f) {
                a->shiftState = 1;
                a->shiftMot = 5;
                a->shiftSpeed = 0.0f;
                a->shiftLen = 8.0f;
                a->shiftAttr = 0;
                a->attrReset = 0x40000001;
                lbl_1_bss_16A84[arg0].pos.y = 125.0f;
                omVibrate(lbl_1_bss_17A00->pl[arg0].plIdx, 0x14, 0xC, 0);
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 3:
            if (a->shiftState == 3) {
                a->motNo = 4;
                a->speed = 1.0f;
                a->time = 0.0f;
                a->attr = 0;
                a->attrReset = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 4:
            if (a->endFlag != 0) {
                a->motNo = 0;
                a->speed = 1.0f;
                a->time = 0.0f;
                a->attr = 0x40000001;
                a->attrReset = 0;
                lbl_1_bss_16A84[arg0].f22 = 0;
                lbl_1_bss_16A84[arg0].f26 = 0;
                Hu3DModelAttrSet(MDL(arg0 + 0x38).modelId, 1);
                Hu3DMotionSpeedSet(MDL(arg0 + 0x38).modelId, 0.0f);
                Hu3DMotionTimeSet(MDL(arg0 + 0x38).modelId, 0.0f);
                Hu3DModelAttrReset(MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].f36].mdl[1]).modelId, 1);
                Hu3DModelAttrSet(MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].f36].mdl[2]).modelId, 1);
                ret = 1;
            }
            break;
    }
    pos.x = lbl_1_bss_16A84[arg0].pos.x;
    pos.y = lbl_1_bss_16A84[arg0].pos.y;
    pos.z = lbl_1_bss_16A84[arg0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[arg0]->actor, &pos);
    return ret;
}

s16 fn_1_BE48(s16 arg0, s16 arg1)
{
    Vec pos;
    M551Anim *a;
    s16 ret;
    s32 pan;
    s32 vol;
    f32 fVol;
    f32 fPan;

    a = &lbl_1_bss_17A00->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_16A84[arg0].f22) {
        case 0:
            a->motNo = 7;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            lbl_1_bss_16A84[arg0].f22++;
            break;
        case 1:
            if (a->time >= 10.0f) {
                Hu3DModelAttrReset(MDL(arg1).modelId, 1);
                Hu3DMotionSpeedSet(MDL(arg1).modelId, 4.0f);
                Hu3DModelAttrSet(MDL(arg1).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(arg1).modelId, 0.0f);
                Hu3DModelObjPosGet(MDL(arg0 + 0x51).modelId, lbl_1_bss_16A84[arg0].hook, &pos);
                MDL(arg1).pos.x = pos.x;
                MDL(arg1).pos.y = pos.y;
                MDL(arg1).pos.z = pos.z - 50.0f;
                Hu3DModelAttrReset(MDL(arg1 + 1).modelId, 1);
                Hu3DMotionSpeedSet(MDL(arg1 + 1).modelId, 4.0f);
                Hu3DModelAttrSet(MDL(arg1 + 1).modelId, 0x40000001);
                Hu3DMotionTimeSet(MDL(arg1 + 1).modelId, 0.0f);
                MDL(arg1 + 1).pos.x = pos.x;
                MDL(arg1 + 1).pos.y = pos.y;
                MDL(arg1 + 1).pos.z = pos.z - 20.0f;
                omVibrate(lbl_1_bss_17A00->pl[arg0].plIdx, 0x46, 0xC, 0);
                fVol = 0.026956521f * MDL(arg0 + 0x38).pos.z;
                fPan = 0.055652175f * MDL(arg0 + 0x38).pos.x;
                vol = 111.0f + fVol;
                pan = 64.0f + fPan;
                fn_1_5D64(5, vol, pan);
                lbl_1_bss_16A84[arg0].f3E = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 2:
            Hu3DModelObjPosGet(MDL(arg0 + 0x51).modelId, lbl_1_bss_16A84[arg0].hook, &pos);
            MDL(arg1).pos.x = pos.x;
            MDL(arg1).pos.y = pos.y;
            MDL(arg1).pos.z = pos.z - 50.0f;
            MDL(arg1 + 1).pos.x = pos.x;
            MDL(arg1 + 1).pos.y = pos.y;
            MDL(arg1 + 1).pos.z = pos.z - 50.0f;
            if (lbl_1_bss_16A84[arg0].f26++ == 0) {
                fn_1_5958(arg0, 0.25f);
            } else if (lbl_1_bss_16A84[arg0].f26 > 3) {
                if (lbl_1_bss_16A84[arg0].f26 <= 6) {
                    fn_1_5AC8(arg0);
                } else {
                    lbl_1_bss_16A84[arg0].f3E = 0;
                    lbl_1_bss_16A84[arg0].f26 = 0;
                }
            }
            if (a->time >= 80.0f) {
                Hu3DModelAttrSet(MDL(arg1).modelId, 1);
                Hu3DModelAttrSet(MDL(arg1 + 1).modelId, 1);
                fn_1_5AC8(arg0);
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 3:
            if (a->endFlag != 0) {
                a->motNo = 0;
                a->speed = 1.0f;
                a->time = 0.0f;
                a->attr = 0x40000001;
                a->attrReset = 0;
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f22 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

#define C680_SET(n)                                                                                     \
    MDL(arg1 + (n)).pos.x = lbl_1_bss_0.pl[arg0]->actor->pos.x;                                         \
    MDL(arg1 + (n)).pos.y = 25.0f + (100.0f + lbl_1_bss_16A84[arg0].height);                            \
    MDL(arg1 + (n)).pos.z = lbl_1_bss_0.pl[arg0]->actor->pos.z

s16 fn_1_C680(s16 arg0, s16 arg1)
{
    M551Anim *a;
    s16 ret;
    s16 k;
    s32 pan;
    s32 vol;
    f32 fVol;
    f32 fPan;
    f32 spdA = 2.5f;
    f32 spdB = 1.25f;

    a = &lbl_1_bss_17A00->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_16A84[arg0].f22) {
        case 0:
            C680_SET(2);
            C680_SET(3);
            C680_SET(4);
            C680_SET(0);
            C680_SET(1);
            Hu3DMotionSpeedSet(MDL(arg1 + 2).modelId, spdA);
            Hu3DMotionSpeedSet(MDL(arg1 + 3).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(arg1 + 4).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(arg1).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(arg1 + 1).modelId, 0.0f);
            Hu3DMotionTimeSet(MDL(arg1 + 2).modelId, 0.0f);
            Hu3DMotionTimeSet(MDL(arg1 + 3).modelId, 0.0f);
            Hu3DMotionTimeSet(MDL(arg1 + 4).modelId, 0.0f);
            Hu3DMotionTimeSet(MDL(arg1).modelId, 0.0f);
            Hu3DMotionTimeSet(MDL(arg1 + 1).modelId, 75.0f);
            Hu3DModelAttrReset(MDL(arg1 + 2).modelId, 1);
            a->motNo = 6;
            a->speed = 1.0f;
            a->time = 0.0f;
            a->attr = 0;
            a->attrReset = 0x40000001;
            lbl_1_bss_16A84[arg0].f22++;
            break;
        case 1:
            if (a->endFlag != 0) {
                lbl_1_bss_16A84[arg0].f22++;
                omVibrate(lbl_1_bss_17A00->pl[arg0].plIdx, 0x78, 6, 6);
                fVol = 0.026956521f * MDL(arg0 + 0x38).pos.z;
                fPan = 0.055652175f * MDL(arg0 + 0x38).pos.x;
                vol = 111.0f + fVol;
                pan = 64.0f + fPan;
                fn_1_5D64(6, vol, pan);
            }
            break;
        case 2:
            if (Hu3DMotionTimeGet(MDL(arg1 + 2).modelId) >= 80.0f && lbl_1_bss_16A84[arg0].f28 == 0) {
                Hu3DMotionSpeedSet(MDL(arg1).modelId, spdB);
                Hu3DModelAttrReset(MDL(arg1).modelId, 1);
                Hu3DModelAttrSet(MDL(arg1).modelId, 0x40000001);
                lbl_1_bss_16A84[arg0].f28 = 1;
            }
            if (Hu3DMotionEndCheck(MDL(arg1 + 2).modelId) != 0) {
                Hu3DModelAttrSet(MDL(arg1 + 2).modelId, 1);
                Hu3DMotionSpeedSet(MDL(arg1 + 3).modelId, spdA);
                Hu3DModelAttrReset(MDL(arg1 + 3).modelId, 1);
                lbl_1_bss_16A84[arg0].f28 = 0;
                lbl_1_bss_16A84[arg0].f3E = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 3:
            fn_1_5958(arg0, 0.983f);
            if (Hu3DMotionTimeGet(MDL(arg1).modelId) >= 13.0f && lbl_1_bss_16A84[arg0].f28 == 0) {
                Hu3DMotionSpeedSet(MDL(arg1 + 1).modelId, spdB);
                Hu3DModelAttrReset(MDL(arg1 + 1).modelId, 1);
                Hu3DModelAttrSet(MDL(arg1 + 1).modelId, 0x40000001);
                lbl_1_bss_16A84[arg0].f28 = 1;
            }
            if (Hu3DMotionEndCheck(MDL(arg1 + 3).modelId) != 0) {
                Hu3DModelAttrSet(MDL(arg1 + 3).modelId, 1);
                Hu3DMotionSpeedSet(MDL(arg1 + 4).modelId, spdA);
                Hu3DModelAttrReset(MDL(arg1 + 4).modelId, 1);
                lbl_1_bss_16A84[arg0].f3E = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 4:
            fn_1_5958(arg0, 0.983f);
            if (Hu3DMotionTimeGet(MDL(arg1 + 4).modelId) >= 50.0f) {
                k = Hu3DMotionTimeGet(MDL(arg1).modelId);
                if ((k % 25) >= 0x18 || (k % 25) <= 1) {
                    Hu3DModelAttrSet(MDL(arg1).modelId, 1);
                }
                k = Hu3DMotionTimeGet(MDL(arg1 + 1).modelId);
                if ((k % 25) >= 0x18 || (k % 25) <= 1) {
                    Hu3DModelAttrSet(MDL(arg1 + 1).modelId, 1);
                }
            }
            if (Hu3DMotionEndCheck(MDL(arg1 + 4).modelId) != 0) {
                Hu3DModelAttrSet(MDL(arg1 + 4).modelId, 1);
                Hu3DModelAttrSet(MDL(arg1).modelId, 1);
                Hu3DModelAttrSet(MDL(arg1 + 1).modelId, 1);
                a->shiftState = 1;
                a->shiftMot = 0;
                a->shiftSpeed = 0.0f;
                a->shiftLen = 8.0f;
                a->shiftAttr = 0;
                a->attrReset = 0x40000001;
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f22++;
            }
            break;
        case 5:
            if (a->shiftState == 3) {
                a->motNo = 0;
                a->speed = 1.0f;
                a->time = 0.0f;
                a->attr = 0x40000001;
                a->attrReset = 0;
                fn_1_5AC8(arg0);
                lbl_1_bss_16A84[arg0].f26 = 0;
                lbl_1_bss_16A84[arg0].f28 = 0;
                lbl_1_bss_16A84[arg0].f22 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_D6A0(s16 arg0)
{
    f32 sp8;
    f32 spd = 7.0f;
    f32 dist;
    f32 inv;
    f32 ang;
    f32 dx;
    f32 dz;
    M551Anim *a;
    s16 deg = 0;
    s16 neg;
    s32 ret;

    a = &lbl_1_bss_17A00->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_16CB4.sub[arg0]) {
        case 0:
            lbl_1_bss_16A84[arg0].tgt.x = -200.0f + (400.0f * (f32) arg0);
            lbl_1_bss_16A84[arg0].tgt.z = 0.0f;
            lbl_1_bss_16A84[arg0].f60 = lbl_1_bss_16A84[arg0].tgt.x - lbl_1_bss_16A84[arg0].pos.x;
            lbl_1_bss_16A84[arg0].f68 = lbl_1_bss_16A84[arg0].tgt.z - lbl_1_bss_16A84[arg0].pos.z;
            dist = sqrt((lbl_1_bss_16A84[arg0].f60 * lbl_1_bss_16A84[arg0].f60) + (lbl_1_bss_16A84[arg0].f68 * lbl_1_bss_16A84[arg0].f68));
            if (dist != 0.0f) {
                lbl_1_bss_16CB4.f28[arg0] = 1;
                a->shiftState = 1;
                a->shiftMot = 1;
                a->shiftSpeed = 0.0f;
                a->shiftLen = 4.0f;
                a->shiftAttr = 0x40000001;
                a->attrReset = 0;
            }
            lbl_1_bss_16CB4.f2E = 1;
            lbl_1_bss_16CB4.sub[arg0]++;
            // fallthrough
        case 1:
            lbl_1_bss_16A84[arg0].f60 = lbl_1_bss_16A84[arg0].tgt.x - lbl_1_bss_16A84[arg0].pos.x;
            lbl_1_bss_16A84[arg0].f68 = lbl_1_bss_16A84[arg0].tgt.z - lbl_1_bss_16A84[arg0].pos.z;
            dist = sqrt((lbl_1_bss_16A84[arg0].f60 * lbl_1_bss_16A84[arg0].f60) + (lbl_1_bss_16A84[arg0].f68 * lbl_1_bss_16A84[arg0].f68));
            if (dist != 0.0f) {
                dist = spd / dist;
                lbl_1_bss_16A84[arg0].f60 *= dist;
                lbl_1_bss_16A84[arg0].f68 *= dist;
                if (lbl_1_bss_16CB4.f2C >= 0x1E) {
                    if (arg0 == 0) {
                        lbl_1_bss_16A84[arg0].f68 += 3.0f;
                    } else {
                        lbl_1_bss_16A84[arg0].f68 -= 3.0f;
                    }
                    dist = sqrt((lbl_1_bss_16A84[arg0].f60 * lbl_1_bss_16A84[arg0].f60) + (lbl_1_bss_16A84[arg0].f68 * lbl_1_bss_16A84[arg0].f68));
                    if (dist != 0.0f) {
                        dist = spd / dist;
                    } else {
                        dist = 0.0f;
                    }
                    lbl_1_bss_16A84[arg0].f60 *= dist;
                    lbl_1_bss_16A84[arg0].f68 *= dist;
                }
                ang = 180.0 * (acos(lbl_1_bss_16A84[arg0].f60 / (0.1f + spd)) / 3.141592653589793);
                if ((f32) (180.0 * (asin(lbl_1_bss_16A84[arg0].f68 / (0.1f + spd)) / 3.141592653589793)) < 0.0f) {
                    ang = 360.0f - ang;
                }
                lbl_1_bss_16A84[arg0].f6C = 90.0f + -ang;
                if (lbl_1_bss_16CB4.f2C >= 0xB4 && arg0 == 0) {
                    lbl_1_bss_16A84[arg0].f60 = 0.0f;
                    lbl_1_bss_16A84[arg0].f68 = 0.0f;
                }
                lbl_1_bss_16A84[arg0].pos.x += lbl_1_bss_16A84[arg0].f60;
                lbl_1_bss_16A84[arg0].pos.z += lbl_1_bss_16A84[arg0].f68;
                lbl_1_bss_0.pl[arg0]->actor->rotY = lbl_1_bss_16A84[arg0].f6C;
                dx = lbl_1_bss_16A84[arg0].tgt.x - lbl_1_bss_16A84[arg0].pos.x;
                dz = lbl_1_bss_16A84[arg0].tgt.z - lbl_1_bss_16A84[arg0].pos.z;
                dist = sqrt((dx * dx) + (dz * dz));
            }
            if (dist < (2.0f + spd)) {
                lbl_1_bss_16A84[arg0].f6C = lbl_1_bss_0.pl[arg0]->actor->rotY;
                deg = (s16) lbl_1_bss_0.pl[arg0]->actor->rotY % 360;
                if (deg != 0) {
                    if (deg < 0) {
                        deg *= -1;
                        neg = 1;
                    } else {
                        neg = 0;
                    }
                    if (deg > 0xB4) {
                        deg = 0x168 - deg;
                    } else {
                        deg *= -1;
                    }
                    if (neg != 0) {
                        deg *= -1;
                    }
                }
                lbl_1_bss_16CB4.tgtAng[arg0] = lbl_1_bss_0.pl[arg0]->actor->rotY + (f32) deg;
                if (arg0 == 0) {
                    lbl_1_bss_16CB4.f2E = 2;
                }
                lbl_1_bss_16CB4.sub[arg0]++;
            }
            break;
        case 2:
            sp8 = 30.0f;
            if (fn_1_1850(&lbl_1_bss_0.pl[arg0]->actor->rotY, sp8, lbl_1_bss_16A84[arg0].f6C, lbl_1_bss_16CB4.tgtAng[arg0]) == 0) {
                if (lbl_1_bss_16CB4.f28[arg0] != 0) {
                    a->shiftState = 1;
                    a->shiftMot = 0;
                    a->shiftSpeed = 0.0f;
                    a->shiftLen = 4.0f;
                    a->shiftAttr = 0x40000001;
                    a->attrReset = 0;
                }
                lbl_1_bss_16CB4.sub[arg0]++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_E738(void)
{
    Vec pos;
    s16 done;
    s16 cnt;
    s16 i;

    done = 0;
    cnt = 0;
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    fn_1_9934();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].posPrev.x = pos.x;
    lbl_1_bss_16A84[0].posPrev.y = pos.y;
    lbl_1_bss_16A84[0].posPrev.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].posPrev.x = pos.x;
    lbl_1_bss_16A84[1].posPrev.y = pos.y;
    lbl_1_bss_16A84[1].posPrev.z = pos.z;
    MgActorExec();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_16A84[0].pos.x = pos.x;
    lbl_1_bss_16A84[0].pos.y = pos.y;
    lbl_1_bss_16A84[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_16A84[1].pos.x = pos.x;
    lbl_1_bss_16A84[1].pos.y = pos.y;
    lbl_1_bss_16A84[1].pos.z = pos.z;
    for (i = 0; i < 2; i++) {
        cnt += fn_1_D6A0(i);
        if (lbl_1_bss_16CB4.sub[i] >= 2) {
            lbl_1_bss_16A84[i].pos = lbl_1_bss_16A84[i].posPrev;
        }
    }
    if (cnt >= 2) {
        done = 1;
    }
    fn_1_153A8();
    pos.x = lbl_1_bss_16A84[0].pos.x;
    pos.y = lbl_1_bss_16A84[0].pos.y;
    pos.z = lbl_1_bss_16A84[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
    pos.x = lbl_1_bss_16A84[1].pos.x;
    pos.y = lbl_1_bss_16A84[1].pos.y;
    pos.z = lbl_1_bss_16A84[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(MDL(i + 0x51).modelId, lbl_1_bss_16A84[i].pos.x, lbl_1_bss_16A84[i].pos.y, lbl_1_bss_16A84[i].pos.z);
    }
    return done;
}

#define SLOTM() MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f10].mdl[2])

s16 fn_1_EA8C(void)
{
    f32 tbl[6][3] = {
        { 74.0f, 100.0f, 5.0f },
        { 100.0f, 85.0f, 5.0f },
        { 85.0f, 100.0f, 5.0f },
        { 100.0f, 95.0f, 5.0f },
        { 95.0f, 100.0f, 5.0f },
        { -1.0f, 0.0f, 0.0f },
    };
    s16 ret;
    s16 i;
    s16 r;
    s32 sum;
    s32 pan;
    s32 vol;
    f32 fVol;
    f32 fPan;
    f32 spd = 30.0f;

    ret = 0;
    {
        switch (lbl_1_bss_16CB4.phase) {
            case 0:
                fn_1_5BF4();
                lbl_1_bss_16CB4.phase++;
                // fallthrough
            case 1:
                if (lbl_1_bss_16CB4.timer++ > 0x1E) {
                    for (i = 0; i < 0xC; i++) {
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0.0f);
                    }
                    fVol = 0.026956521f * MDL(0x2B).pos.z;
                    fPan = 0.055652175f * MDL(0x2B).pos.x;
                    vol = 111.0f + fVol;
                    pan = 64.0f + fPan;
                    fn_1_5D64(1, vol, pan);
                    lbl_1_bss_16CB4.timer = 0;
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 2:
                if (fn_1_1850(&MDL(0x2B).pos.y, tbl[lbl_1_bss_16CB4.f02][2], tbl[lbl_1_bss_16CB4.f02][0], tbl[lbl_1_bss_16CB4.f02][1]) == 0) {
                    lbl_1_bss_16CB4.f02++;
                    if (tbl[lbl_1_bss_16CB4.f02][0] < 0.0f) {
                        lbl_1_bss_16CB4.f02 = 0;
                        lbl_1_bss_16CB4.phase++;
                    }
                }
                break;
            case 3:
                if (lbl_1_bss_16CB4.timer++ > 0x1E) {
                    lbl_1_bss_16CB4.timer = 0;
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 4:
                sum = 0;
                sum += fn_1_1850(&lbl_1_bss_38->target.x, spd, lbl_1_data_368[0].target.x, lbl_1_data_368[1].target.x);
                sum += fn_1_1850(&lbl_1_bss_38->target.y, spd, lbl_1_data_368[0].target.y, lbl_1_data_368[1].target.y);
                sum += fn_1_1850(&lbl_1_bss_38->target.z, spd, lbl_1_data_368[0].target.z, lbl_1_data_368[1].target.z);
                sum += fn_1_1850(&lbl_1_bss_38->rot.x, spd, lbl_1_data_368[0].rot.x, lbl_1_data_368[1].rot.x);
                sum += fn_1_1850(&lbl_1_bss_38->rot.y, spd, lbl_1_data_368[0].rot.y, lbl_1_data_368[1].rot.y);
                if ((s16) (sum + fn_1_1850(&lbl_1_bss_38->zoom, spd, lbl_1_data_368[0].zoom, lbl_1_data_368[1].zoom)) == 0) {
                    lbl_1_bss_16CB4.f02 = frandmod(3);
                    if (lbl_1_bss_16CB4.f02 != 2) {
                        r = frandmod(0xC);
                        lbl_1_bss_16CB4.f10 = r;
                        lbl_1_bss_16CB4.f12 = r;
                    } else {
                        lbl_1_bss_16CB4.f10 = lbl_1_bss_16CB4.order[0];
                        lbl_1_bss_16CB4.f12 = -1;
                        lbl_1_bss_16CB4.f14 = 0;
                    }
                    Hu3DModelAttrReset(SLOTM().modelId, 1);
                    Hu3DModelAttrReset(SLOTM().modelId, 0x40000001);
                    Hu3DMotionSpeedSet(SLOTM().modelId, 2.0f);
                    Hu3DMotionTimeSet(SLOTM().modelId, 0.0f);
                    fVol = 0.026956521f * SLOTM().pos.z;
                    fPan = 0.055652175f * SLOTM().pos.x;
                    vol = 111.0f + fVol;
                    pan = 64.0f + fPan;
                    fn_1_5D64(2, vol, pan);
                    lbl_1_bss_16CB4.cnt32 = 1;
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 5:
                if (lbl_1_bss_16CB4.timer++ > 5) {
                    if (lbl_1_bss_16CB4.f02 == 0) {
                        if (++lbl_1_bss_16CB4.f10 > 0xB) {
                            lbl_1_bss_16CB4.f10 = 0;
                        }
                    } else if (lbl_1_bss_16CB4.f02 == 1) {
                        if (--lbl_1_bss_16CB4.f10 < 0) {
                            lbl_1_bss_16CB4.f10 = 0xB;
                        }
                    } else {
                        lbl_1_bss_16CB4.f14++;
                        if (lbl_1_bss_16CB4.f14 < 0xC) {
                            lbl_1_bss_16CB4.f10 = lbl_1_bss_16CB4.order[lbl_1_bss_16CB4.f14];
                        } else {
                            lbl_1_bss_16CB4.f10 = 0;
                            lbl_1_bss_16CB4.f12 = 0;
                        }
                    }
                    Hu3DModelAttrReset(SLOTM().modelId, 1);
                    Hu3DModelAttrReset(SLOTM().modelId, 0x40000001);
                    Hu3DMotionSpeedSet(SLOTM().modelId, 2.0f);
                    Hu3DMotionTimeSet(SLOTM().modelId, 0.0f);
                    fVol = 0.026956521f * SLOTM().pos.z;
                    fPan = 0.055652175f * SLOTM().pos.x;
                    vol = 111.0f + fVol;
                    pan = 64.0f + fPan;
                    fn_1_5D64(2, vol, pan);
                    lbl_1_bss_16CB4.timer = 0;
                    if (++lbl_1_bss_16CB4.cnt32 >= 0xC) {
                        lbl_1_bss_16CB4.phase++;
                    }
                }
                break;
            case 6:
                if (lbl_1_bss_16CB4.timer++ > 0x32) {
                    for (i = 0; i < 0xC; i++) {
                        Hu3DModelAttrReset(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 1);
                        Hu3DModelAttrReset(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0x40000001);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 2.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0.0f);
                    }
                    fn_1_5CEC(2);
                    lbl_1_bss_16CB4.timer = 0;
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 7:
                if (lbl_1_bss_16CB4.timer++ > 0x32) {
                    for (i = 0; i < 0xC; i++) {
                        Hu3DModelAttrSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0x40000001);
                        Hu3DMotionSpeedSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0.0f);
                        Hu3DMotionTimeSet(MDL(lbl_1_bss_179A0[i].mdl[2]).modelId, 0.0f);
                    }
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 8:
                ret = 1;
                break;
        }
    }
    return ret;
}

s32 fn_1_F814(void)
{
    Vec pos;
    HU3DMODEL *a;
    HU3DMODEL *b;
    M551Anim *an0;
    M551Anim *an1;
    s16 ret;
    s16 cnt;
    s16 i;
    s16 found;
    s16 deg;
    s16 neg;
    s16 pl;
    s16 other;
    s32 f18;
    s32 f19;
    s32 sum;
    f32 spd;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 inv;
    f32 ang;

    a = &Hu3DData[MDL((lbl_1_bss_16CB4.winner & 1) + 0x51).modelId];
    b = &Hu3DData[MDL((lbl_1_bss_16CB4.winner >> 1) + 0x51).modelId];
    an0 = &lbl_1_bss_17A00->anim[lbl_1_bss_16CB4.winner & 1];
    an1 = &lbl_1_bss_17A00->anim[(lbl_1_bss_16CB4.winner & 1) ^ 1];
    ret = 0;
    cnt = 0;
    found = 0;
    pl = (s16) (lbl_1_bss_16CB4.winner & 1);
    other = (s16) (lbl_1_bss_16CB4.winner >> 1);
    neg = 0;
    {
        switch (lbl_1_bss_16CB4.phase) {
            case 0:
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_0.pl[i]->mode != 0) {
                        cnt++;
                    }
                    cnt += MgPlayerModeAttrCheck(lbl_1_bss_0.pl[i], 3);
                    MgPlayerPadSet(lbl_1_bss_0.pl[i], 0, 0, 0, 0);
                }
                MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
                lbl_1_bss_16A84[0].posPrev.x = pos.x;
                lbl_1_bss_16A84[0].posPrev.y = pos.y;
                lbl_1_bss_16A84[0].posPrev.z = pos.z;
                MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
                lbl_1_bss_16A84[1].posPrev.x = pos.x;
                lbl_1_bss_16A84[1].posPrev.y = pos.y;
                lbl_1_bss_16A84[1].posPrev.z = pos.z;
                MgActorExec();
                MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
                lbl_1_bss_16A84[0].pos.x = pos.x;
                lbl_1_bss_16A84[0].pos.y = pos.y;
                lbl_1_bss_16A84[0].pos.z = pos.z;
                MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
                lbl_1_bss_16A84[1].pos.x = pos.x;
                lbl_1_bss_16A84[1].pos.y = pos.y;
                lbl_1_bss_16A84[1].pos.z = pos.z;
                fn_1_153A8();
                pos.x = lbl_1_bss_16A84[0].pos.x;
                pos.y = lbl_1_bss_16A84[0].pos.y;
                pos.z = lbl_1_bss_16A84[0].pos.z;
                MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
                pos.x = lbl_1_bss_16A84[1].pos.x;
                pos.y = lbl_1_bss_16A84[1].pos.y;
                pos.z = lbl_1_bss_16A84[1].pos.z;
                MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
                for (i = 0; i < 2; i++) {
                    Hu3DModelPosSet(MDL(i + 0x51).modelId, lbl_1_bss_16A84[i].pos.x, lbl_1_bss_16A84[i].pos.y, lbl_1_bss_16A84[i].pos.z);
                }
                if (cnt == 0) {
                    if (lbl_1_bss_16CB4.timer++ >= 0x1E) {
                        Hu3DModelAttrReset(MDL(0x51).modelId, 1);
                        Hu3DModelAttrReset(MDL(0x52).modelId, 1);
                        lbl_1_bss_16CB4.timer = 0;
                        lbl_1_bss_16CB4.phase++;
                    }
                }
                break;
            case 1:
                if (lbl_1_bss_16CB4.winner != 0) {
                    dist = lbl_1_bss_16D94[0].pos.x; // dead load in the original
                    lbl_1_bss_16A84[pl].f60 = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.x - a->pos.x;
                    lbl_1_bss_16A84[pl].f68 = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.z - a->pos.z;
                    dist = sqrt((lbl_1_bss_16A84[pl].f60 * lbl_1_bss_16A84[pl].f60) + (lbl_1_bss_16A84[pl].f68 * lbl_1_bss_16A84[pl].f68));
                    if (dist >= 10.0f) {
                        inv = 4.0f / dist;
                        lbl_1_bss_16A84[pl].f60 *= inv;
                        lbl_1_bss_16A84[pl].f68 *= inv;
                        ang = 180.0 * (acos(lbl_1_bss_16A84[pl].f60 / 4.1f) / 3.141592653589793);
                        if ((f32) (180.0 * (asin(lbl_1_bss_16A84[pl].f68 / 4.1f) / 3.141592653589793)) < 0.0f) {
                            ang = 360.0f - ang;
                        }
                        lbl_1_bss_16A84[pl].f6C = ang;
                        lbl_1_bss_16A84[pl].f6C = 90.0f + -lbl_1_bss_16A84[pl].f6C;
                        an0->shiftState = 1;
                        an0->shiftMot = 1;
                        an0->shiftSpeed = 0.0f;
                        an0->shiftLen = 4.0f;
                        an0->shiftAttr = 0x40000001;
                        an0->attrReset = 0;
                    } else {
                        lbl_1_bss_16A84[pl].f60 = 0.0f;
                        lbl_1_bss_16A84[pl].f68 = 0.0f;
                        lbl_1_bss_16A84[pl].f6C = lbl_1_bss_0.pl[pl]->actor->rotY;
                    }
                    dx = b->pos.x - a->pos.x;
                    dz = b->pos.z - a->pos.z;
                    dist = sqrt((dx * dx) + (dz * dz));
                    if (dist <= 150.0f || (dist <= 350.0f && dz >= 0.0f)) {
                        lbl_1_bss_16A84[other].f60 = -b->pos.x;
                        lbl_1_bss_16A84[other].f68 = -b->pos.z;
                        dist = sqrt((lbl_1_bss_16A84[other].f60 * lbl_1_bss_16A84[other].f60) + (lbl_1_bss_16A84[other].f68 * lbl_1_bss_16A84[other].f68));
                        if (dist != 0.0f) {
                            inv = 7.0f / dist;
                        } else {
                            inv = 0.0f;
                        }
                        lbl_1_bss_16A84[other].f60 *= inv;
                        lbl_1_bss_16A84[other].f68 *= inv;
                        ang = 180.0 * (acos(lbl_1_bss_16A84[other].f60 / 7.1f) / 3.141592653589793);
                        if ((f32) (180.0 * (asin(lbl_1_bss_16A84[other].f68 / 7.1f) / 3.141592653589793)) < 0.0f) {
                            ang = 360.0f - ang;
                        }
                        lbl_1_bss_16A84[other].f6C = ang;
                        lbl_1_bss_16A84[other].f6C = 90.0f + -lbl_1_bss_16A84[other].f6C;
                        an1->shiftState = 1;
                        an1->shiftMot = 1;
                        an1->shiftSpeed = 0.0f;
                        an1->shiftLen = 4.0f;
                        an1->shiftAttr = 0x40000001;
                        an1->attrReset = 0;
                        lbl_1_bss_16CB4.f58 = 1;
                    }
                    lbl_1_bss_16CB4.phase++;
                } else {
                    lbl_1_bss_16CB4.phase = 5;
                }
                break;
            case 2:
                a->pos.x += lbl_1_bss_16A84[pl].f60;
                a->pos.z += lbl_1_bss_16A84[pl].f68;
                a->rot.y = lbl_1_bss_16A84[pl].f6C;
                dx = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.x - a->pos.x;
                dz = MDL(lbl_1_bss_179A0[lbl_1_bss_16CB4.f4C].mdl[0]).pos.z - a->pos.z;
                dist = sqrt((dx * dx) + (dz * dz));
                if (dist < 10.0f) {
                    lbl_1_bss_16A84[pl].f70 = a->rot.y;
                    deg = (s16) a->rot.y % 360;
                    if (deg != 0) {
                        if (deg < 0) {
                            deg *= -1;
                            neg = 1;
                        } else {
                            neg = 0;
                        }
                        if (deg > 0xB4) {
                            deg = 0x168 - deg;
                        } else {
                            deg *= -1;
                        }
                        if (neg != 0) {
                            deg *= -1;
                        }
                    }
                    lbl_1_bss_16CB4.f08 = a->rot.y + (f32) deg;
                    f19 = 0;
                    f18 = 0;
                    // NONMATCHING: the original materialises both float compares as ints (mfcr/cntlzw)
                    if (lbl_1_bss_16A84[pl].f60 == 0.0f && lbl_1_bss_16A84[pl].f68 == 0.0f) {
                        f18 = 1;
                    }
                    if (f18 != 0 && (lbl_1_bss_16A84[pl].f70 - lbl_1_bss_16CB4.f08) > 0.0f) {
                        f19 = 1;
                    }
                    if ((f19 != 0 ? (lbl_1_bss_16A84[pl].f70 - lbl_1_bss_16CB4.f08)
                                  : (f32) ((-1.0f * (lbl_1_bss_16A84[pl].f70 - lbl_1_bss_16CB4.f08)) >= 4.0f))
                        != 0.0f) {
                        an0->shiftState = 1;
                        an0->shiftMot = 1;
                        an0->shiftSpeed = 0.0f;
                        an0->shiftLen = 4.0f;
                        an0->shiftAttr = 0x40000001;
                        an0->attrReset = 0;
                    }
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 3:
                if (lbl_1_bss_16CB4.winner != 0) {
                    if (fn_1_1850(&a->rot.y, 30.0f, lbl_1_bss_16A84[pl].f70, lbl_1_bss_16CB4.f08) == 0) {
                        an0->shiftState = 1;
                        an0->shiftMot = 0;
                        an0->shiftSpeed = 0.0f;
                        an0->shiftLen = 4.0f;
                        an0->shiftAttr = 0;
                        an0->attrReset = 0x40000001;
                        lbl_1_bss_16CB4.phase++;
                    }
                }
                break;
            case 4:
                spd = 30.0f;
                sum = 0;
                sum += fn_1_1850(&lbl_1_bss_38->target.x, spd, lbl_1_data_368[1].target.x, a->pos.x);
                sum += fn_1_1850(&lbl_1_bss_38->target.y, spd, lbl_1_data_368[1].target.y, 70.0f + a->pos.y);
                sum += fn_1_1850(&lbl_1_bss_38->target.z, spd, lbl_1_data_368[1].target.z, a->pos.z);
                sum += fn_1_1850(&lbl_1_bss_38->rot.x, spd, lbl_1_data_368[1].rot.x, -18.0f);
                if ((s16) (sum + fn_1_1850(&lbl_1_bss_38->zoom, spd, lbl_1_data_368[1].zoom, 600.0f)) == 0) {
                    lbl_1_bss_16CB4.phase = 7;
                }
                break;
            case 5:
                if (fn_1_E738() != 0) {
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 6:
                if (lbl_1_bss_16CB4.f30++ > 0x3C) {
                    lbl_1_bss_16CB4.phase++;
                }
                break;
            case 7:
                ret = 1;
                break;
        }
    }
    if (lbl_1_bss_16CB4.f58 != 0) {
        b->pos.x += lbl_1_bss_16A84[other].f60;
        b->pos.z += lbl_1_bss_16A84[other].f68;
        b->rot.y = lbl_1_bss_16A84[other].f6C;
        for (i = 0, found = 0; i < 0xC; i++) {
            dx = MDL(lbl_1_bss_179A0[i].mdl[3]).pos.x - b->pos.x;
            dz = MDL(lbl_1_bss_179A0[i].mdl[3]).pos.z - b->pos.z;
            dist = sqrt((dx * dx) + (dz * dz));
            if (dist < 106.0f) {
                found = 1;
            }
        }
        if (found == 0) {
            if ((b->pos.y -= 10.0f) <= 100.0f) {
                b->pos.y = 100.0f;
            }
        }
        dx = -b->pos.x;
        dz = -b->pos.z;
        dist = sqrt((dx * dx) + (dz * dz));
        if (dist < 20.0f) {
            an1->shiftState = 1;
            an1->shiftMot = 0;
            an1->shiftSpeed = 0.0f;
            an1->shiftLen = 4.0f;
            an1->shiftAttr = 0;
            an1->attrReset = 0x40000001;
            lbl_1_bss_16CB4.f58 = 0;
        }
    }
    return ret;
}

void fn_1_115B0(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_0.pl[i]->mode == 5) {
            MgPlayerAttrSet(lbl_1_bss_0.pl[i], 4);
            MgPlayerAttrSet(lbl_1_bss_0.pl[i ^ 1], 2);
            lbl_1_bss_16A84[i].f38 = 1;
            if (lbl_1_bss_16A84[i].f34 != 0) {
                lbl_1_bss_16A84[i].f38 = 0;
            }
        } else if (lbl_1_bss_0.pl[i]->mode == 0) {
            if (lbl_1_bss_16A84[i].f34 != 0) {
                lbl_1_bss_16A84[i].f38 = 0;
            }
            if (lbl_1_bss_16A84[i].f38 != 0 && lbl_1_bss_16A84[i].f34 == 0) {
                MgPlayerAttrReset(lbl_1_bss_0.pl[i], 4);
                MgPlayerAttrReset(lbl_1_bss_0.pl[i ^ 1], 2);
                lbl_1_bss_16A84[i].f38 = 0;
            }
        }
    }
}

// NONMATCHING: original keeps a dead compare of arg1->type; always returns 0
int fn_1_117B0(COL_NARROW_PARAM *arg0, COL_NARROW_PARAM *arg1)
{
    if (arg1->type < 6) {
        switch (arg1->type) {
            case 0:
                break;
        }
    }
    return 0;
}

void fn_1_117CC(MGACTOR *arg0, int arg1)
{
    HU3DMODEL *mdl;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 fVol;
    f32 fPan;
    s32 vol;
    s32 pan;
    s32 idx;
    s16 slot;

    idx = arg0->param;
    mdl = &Hu3DData[MDL(idx + 0x51).modelId];
    if (arg0->colMesh <= 0xB && mdl->pos.y > 132.0f && (slot = arg0->colMesh, (slot == lbl_1_bss_16A84[idx ^ 1].f36) == 0)) {
        if (lbl_1_bss_0.pl[idx]->mode == 5 && lbl_1_bss_0.pl[idx]->subMode == 3 && lbl_1_bss_16CB4.winner == 0 && lbl_1_bss_16CB4.f54 == 0) {
            dx = MDL(lbl_1_bss_179A0[slot].mdl[0]).pos.x - mdl->pos.x;
            dz = MDL(lbl_1_bss_179A0[slot].mdl[0]).pos.z - mdl->pos.z;
            dist = sqrt((dx * dx) + (dz * dz));
            if (dist <= 71.0f) {
                if (dist == lbl_1_bss_16A84[idx].f18) {
                    fVol = 0.026956521f * MDL(idx + 0x51).pos.z;
                    fPan = 0.055652175f * MDL(idx + 0x51).pos.x;
                    vol = 111.0f + fVol;
                    pan = 64.0f + fPan;
                    fn_1_5D64(0, vol, pan);
                    lbl_1_bss_16844[slot].s0 = 2;
                    lbl_1_bss_16A84[idx].f34 = 1;
                    lbl_1_bss_16A84[idx].f36 = slot;
                    lbl_1_bss_16A84[idx].f18 = -1.0f;
                }
                lbl_1_bss_16A84[idx].f18 = dist;
                return;
            }
            lbl_1_bss_16844[slot].s0 = 1;
            return;
        }
        if (lbl_1_bss_16844[slot].s0 != 2 && lbl_1_bss_0.pl[idx]->mode != 5) {
            lbl_1_bss_16844[slot].s0 = 1;
        }
    }
}

void fn_1_11D34(s16 arg0)
{
    f32 d[4] = { 7.2f, 8.0f, 9.0f, 10.285714f };
    s16 c[4] = { 0x28, 0x14, 0xF, 0 };
    s16 b[4] = { 0x5F, 0x55, 0x32, 0 };
    s16 a[4] = { 0x14, 0x23, 0x28, 0x3C };

    if (lbl_1_bss_17A00->pl[arg0].dif != 0) {
        lbl_1_bss_16A84[arg0].active = 1;
        lbl_1_bss_16A84[arg0].f76 = lbl_1_bss_17A00->pl[arg0].dif - 1;
        lbl_1_bss_16A84[arg0].f9A = c[lbl_1_bss_16A84[arg0].f76];
        lbl_1_bss_16A84[arg0].f9C = b[lbl_1_bss_16A84[arg0].f76];
        lbl_1_bss_16A84[arg0].fB8 = d[lbl_1_bss_16A84[arg0].f76];
        lbl_1_bss_16A84[arg0].f104 = a[lbl_1_bss_16A84[arg0].f76];
    }
}

s32 fn_1_11F4C(s16 arg0)
{
    lbl_1_bss_16A84[arg0].btn = 0;
    lbl_1_bss_16A84[arg0].btnDown = 0;
    lbl_1_bss_16A84[arg0].stkX = 0;
    lbl_1_bss_16A84[arg0].stkY = 0;
    if (lbl_1_bss_16A84[arg0].f3C == 0) {
        switch (lbl_1_bss_16A84[arg0].fA0) {
            case 0:
                lbl_1_bss_16A84[arg0].fA0 = fn_1_12178(arg0);
                break;
            case 1:
                if (fn_1_12510(arg0) != 0) {
                    lbl_1_bss_16A84[arg0].fA0 = 0;
                }
                break;
            case 2:
                if (fn_1_13384(arg0) != 0) {
                    lbl_1_bss_16A84[arg0].fA0 = 0;
                }
                break;
            case 3:
                if (fn_1_13620(arg0) != 0) {
                    lbl_1_bss_16A84[arg0].fA0 = 0;
                }
                break;
            case 4:
                if (fn_1_143DC(arg0) != 0) {
                    lbl_1_bss_16A84[arg0].fA0 = 0;
                }
                break;
            case 5:
                if (fn_1_14974(arg0) != 0) {
                    lbl_1_bss_16A84[arg0].fA0 = 0;
                }
                break;
            case 6:
                break;
        }
        fn_1_14FC4(arg0);
    }
    return 0;
}

// NONMATCHING: one extra local init in the original (register allocation)
s16 fn_1_12178(s16 arg0)
{
    s16 ret = 0;
    s16 found = 0;
    s16 i;
    s16 j;

    switch (lbl_1_bss_16A84[arg0].fA4) {
        case 0:
            lbl_1_bss_16A84[arg0].fA6 = 0;
            if ((s16) (frandmod(0x64) + 1) < 0x55) {
                lbl_1_bss_16A84[arg0].fA4 = 3;
            } else {
                lbl_1_bss_16A84[arg0].fA4 = frandmod(2) + 1;
            }
            break;
        case 1:
            ret = 4;
            lbl_1_bss_16A84[arg0].fA4 = 0;
            break;
        case 2:
            ret = 5;
            lbl_1_bss_16A84[arg0].fA4 = 0;
            break;
        case 3:
            for (i = 0; i < 0xC; i++) {
                if (lbl_1_bss_16A84[arg0].f82[i] == 0 && lbl_1_bss_16A84[arg0 ^ 1].f82[i] != 0 && (s16) (frandmod(0x64) + 1) > lbl_1_bss_16A84[arg0].f9C) {
                    lbl_1_bss_16A84[arg0].f82[i] = 1;
                }
            }
            lbl_1_bss_16A84[arg0].fE8 = lbl_1_bss_16A84[arg0].fE6;
            do {
                lbl_1_bss_16A84[arg0].fE6 = frandmod(0xC);
                j = 0;
                found = 0;
                for (; j < 0xC; j++) {
                    if (lbl_1_bss_16A84[arg0].f82[j] == 0) {
                        found = 1;
                    }
                }
            } while (found != 0 && lbl_1_bss_16A84[arg0].f82[lbl_1_bss_16A84[arg0].fE6] != 0
                     && (s16) (frandmod(0x64) + 1) >= (s32) (lbl_1_bss_16A84[arg0].f9A / lbl_1_bss_16A84[arg0].f82[lbl_1_bss_16A84[arg0].fE6]));
            lbl_1_bss_16A84[arg0].fA4 = 0;
            ret = 1;
            break;
    }
    return ret;
}

#define SETTGT()                                                                          \
    do {                                                                                  \
        lbl_1_bss_16A84[arg0].tgt2.x = MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].fE6].mdl[0]).pos.x; \
        lbl_1_bss_16A84[arg0].tgt2.z = MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].fE6].mdl[0]).pos.z; \
        lbl_1_bss_16A84[arg0].tgt.x = MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].fE6].mdl[0]).pos.x;  \
        lbl_1_bss_16A84[arg0].tgt.z = MDL(lbl_1_bss_179A0[lbl_1_bss_16A84[arg0].fE6].mdl[0]).pos.z;  \
    } while (0)

s16 fn_1_12510(s16 arg0)
{
    f32 dx;
    f32 dz;
    f32 dist;
    s16 ret;
    s16 res;

    ret = 0;
    res = 0;
    switch (lbl_1_bss_16A84[arg0].f7E) {
        case 0:
            SETTGT();
            lbl_1_bss_16A84[arg0].fBC = 150.0f;
            lbl_1_bss_16A84[arg0].f7E++;
            break;
        case 1:
            if (lbl_1_bss_16A84[arg0].f102 == 0) {
                if (lbl_1_bss_16A84[arg0].f106 == 0 && lbl_1_bss_16A84[arg0].f7E == 1) {
                    dx = lbl_1_bss_16A84[arg0].pos.x - lbl_1_bss_16A84[arg0 ^ 1].pos.x;
                    dz = lbl_1_bss_16A84[arg0].pos.z - lbl_1_bss_16A84[arg0 ^ 1].pos.z;
                    dist = sqrt((dx * dx) + (dz * dz));
                    if (dist < 150.0f) {
                        if ((s16) (frandmod(0x64) + 1) < lbl_1_bss_16A84[arg0].f104) {
                            lbl_1_bss_16A84[arg0].f102 = frandmod(2) + 1;
                        } else if ((s16) (frandmod(0x64) + 1) < 0x32) {
                            lbl_1_bss_16A84[arg0].f106 = 1;
                        }
                    }
                }
                lbl_1_bss_16A84[arg0].fBC = 150.0f;
                res = fn_1_13384(arg0);
                if (res != 0) {
                    lbl_1_bss_16A84[arg0].f9E = 0;
                    lbl_1_bss_16A84[arg0].f106 = 0;
                    lbl_1_bss_16A84[arg0].f7E++;
                } else {
                    if (lbl_1_bss_16A84[arg0].f9E++ >= 0x168) {
                        lbl_1_bss_16A84[arg0].f106 = 0;
                    }
                }
            }
            if (lbl_1_bss_16A84[arg0 ^ 1].f14 == lbl_1_bss_16A84[arg0].fE6 && lbl_1_bss_16A84[arg0 ^ 1].f82[lbl_1_bss_16A84[arg0].fE6] != 0) {
                lbl_1_bss_16A84[arg0].f102 = 0;
                lbl_1_bss_16A84[arg0].f7E = 0;
                lbl_1_bss_16A84[arg0].fAA = 0;
                lbl_1_bss_16A84[arg0].fA8 = 0;
                lbl_1_bss_16A84[arg0].f82[lbl_1_bss_16A84[arg0].fE6]++;
                ret = 1;
            } else {
                switch (lbl_1_bss_16A84[arg0].f102) {
                    case 1:
                        if (fn_1_143DC(arg0) != 0) {
                            SETTGT();
                            lbl_1_bss_16A84[arg0].f102 = 0;
                        }
                        break;
                    case 2:
                        if (fn_1_14974(arg0) != 0) {
                            SETTGT();
                            lbl_1_bss_16A84[arg0].f102 = 0;
                        }
                        break;
                }
#ifdef TARGET_PC /* f36: -1 when the other one holds none */
                if (lbl_1_bss_16A84[arg0].f102 != 0 && lbl_1_bss_16A84[arg0 ^ 1].f36 >= 0 && lbl_1_bss_16844[lbl_1_bss_16A84[arg0 ^ 1].f36].f0A != 0) {
#else
                if (lbl_1_bss_16A84[arg0].f102 != 0 && lbl_1_bss_16844[lbl_1_bss_16A84[arg0 ^ 1].f36].f0A != 0) {
#endif
                    lbl_1_bss_16A84[arg0].fE0 = 0;
                    lbl_1_bss_16A84[arg0].fDC = 0;
                    SETTGT();
                    lbl_1_bss_16A84[arg0].f102 = 0;
                    lbl_1_bss_16A84[arg0].f106 = 1;
                }
            }
            break;
        case 2:
            if (fn_1_13AA4(arg0) != 0) {
                lbl_1_bss_16A84[arg0].f7E++;
            }
            break;
        case 3:
            lbl_1_bss_16A84[arg0].btnDown |= 0x100;
            lbl_1_bss_16A84[arg0].f7E++;
            break;
        case 4:
            if (lbl_1_bss_0.pl[arg0]->mode != 5) {
                lbl_1_bss_16A84[arg0].f7E = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_13384(s16 arg0)
{
    s16 ret;
    s16 res;

    ret = 0;
    res = 0;
    switch (lbl_1_bss_16A84[arg0].fA8) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_16A84[arg0].fAA = 1;
            lbl_1_bss_16A84[arg0].fA8++;
            break;
        case 1:
            res = MgPlayerVecChase(lbl_1_bss_0.pl[arg0], &lbl_1_bss_16A84[arg0].tgt, lbl_1_bss_16A84[arg0].fB8, lbl_1_bss_16A84[arg0].fBC);
            if (res != 0) {
                if (lbl_1_bss_16A84[arg0].fEC == 1) {
                    lbl_1_bss_16A84[arg0].tgt = lbl_1_bss_16A84[arg0].tgt3;
                    lbl_1_bss_16A84[arg0].fBC = lbl_1_bss_16A84[arg0].f100;
                    lbl_1_bss_16A84[arg0].fEC = 0;
                } else {
                    lbl_1_bss_16A84[arg0].fA8++;
                }
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_16A84[arg0].fAA = 0;
            lbl_1_bss_16A84[arg0].fA8 = 0;
            ret = 1;
            break;
    }
    return ret;
}

#define DIR_SETUP(div, negz)                                                         \
    PSVECSubtract(&lbl_1_bss_16A84[arg0].tgt2, &lbl_1_bss_16A84[arg0].pos, &sp8);    \
    sp8.x /= (div);                                                                  \
    sp8.z /= (div);                                                                  \
    sp8.x *= 5.6f;                                                                   \
    sp8.z *= 5.6f;                                                                   \
    if (sp8.x > 72.0f) {                                                             \
        sp8.x = 72.0f;                                                               \
    }                                                                                \
    if (sp8.x < -72.0f) {                                                            \
        sp8.x = -72.0f;                                                              \
    }                                                                                \
    if (sp8.z > 72.0f) {                                                             \
        sp8.z = 72.0f;                                                               \
    }                                                                                \
    if (sp8.z < -72.0f) {                                                            \
        sp8.z = -72.0f;                                                              \
    }                                                                                \
    lbl_1_bss_16A84[arg0].fD4 = sp8.x;                                               \
    lbl_1_bss_16A84[arg0].fD8 = negz sp8.z;                                          \
    lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;                          \
    lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;                          \
    lbl_1_bss_16A84[arg0].btnDown |= 0x100;                                          \
    lbl_1_bss_16A84[arg0].fD0 = 0;                                                   \
    lbl_1_bss_16A84[arg0].fC0++

s16 fn_1_13620(s16 arg0)
{
    Vec sp8;
    s16 ret;

    ret = 0;
    switch (lbl_1_bss_16A84[arg0].fC0) {
        case 0:
            DIR_SETUP(46.0f, );
            break;
        case 1:
            lbl_1_bss_16A84[arg0].btn |= 0x100;
            lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;
            lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;
            if (lbl_1_bss_16A84[arg0].fD0++ > 0xA) {
                lbl_1_bss_16A84[arg0].fD0 = 0;
                lbl_1_bss_16A84[arg0].fC0++;
            }
            break;
        case 2:
            lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;
            lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;
            if (lbl_1_bss_0.pl[arg0]->mode != 1) {
                lbl_1_bss_16A84[arg0].stkX = 0;
                lbl_1_bss_16A84[arg0].stkY = 0;
                lbl_1_bss_16A84[arg0].fC0 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_13AA4(s16 arg0)
{
    Vec sp8;
    s16 ret;

    ret = 0;
    switch (lbl_1_bss_16A84[arg0].fC0) {
        case 0:
            DIR_SETUP(23.0f, -);
            break;
        case 1:
            if (MgPlayerModeAttrCheck(lbl_1_bss_0.pl[arg0], 0x10) != 0) {
                lbl_1_bss_16A84[arg0].btn |= 0x100;
                lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;
                lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;
                if (lbl_1_bss_16A84[arg0].fD0++ > 0xA) {
                    lbl_1_bss_16A84[arg0].fC0++;
                }
            } else {
                lbl_1_bss_16A84[arg0].btnDown |= 0x100;
            }
            break;
        case 2:
            lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;
            lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;
            if (lbl_1_bss_16A84[arg0].fD0++ > 0x17) {
                lbl_1_bss_16A84[arg0].stkX = 0;
                lbl_1_bss_16A84[arg0].stkY = 0;
                lbl_1_bss_16A84[arg0].fC0 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_13F68(s16 arg0)
{
    Vec sp8;
    s16 ret;

    ret = 0;
    switch (lbl_1_bss_16A84[arg0].fC0) {
        case 0:
            DIR_SETUP(60.0f, -);
            break;
        case 1:
            lbl_1_bss_16A84[arg0].btn |= 0x100;
            lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;
            lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;
            if (lbl_1_bss_16A84[arg0].fD0++ > 0xA) {
                lbl_1_bss_16A84[arg0].fC0++;
            }
            break;
        case 2:
            lbl_1_bss_16A84[arg0].stkX = lbl_1_bss_16A84[arg0].fD4;
            lbl_1_bss_16A84[arg0].stkY = lbl_1_bss_16A84[arg0].fD8;
            if (lbl_1_bss_16A84[arg0].fD0++ > 0x14) {
                lbl_1_bss_16A84[arg0].stkX = 0;
                lbl_1_bss_16A84[arg0].stkY = 0;
                lbl_1_bss_16A84[arg0].fC0 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

#define CHASE_STEP(done)                                                                                         \
    switch (lbl_1_bss_16A84[arg0].fA8) {                                                                         \
        case 0:                                                                                                  \
            MgPlayerComStkOn(lbl_1_bss_0.pl[arg0]);                                                              \
            lbl_1_bss_16A84[arg0].fAA = 1;                                                                       \
            lbl_1_bss_16A84[arg0].fA8++;                                                                         \
            break;                                                                                               \
        case 1:                                                                                                  \
            if (MgPlayerVecChase(lbl_1_bss_0.pl[arg0], &lbl_1_bss_16A84[arg0].tgt, lbl_1_bss_16A84[arg0].fB8, lbl_1_bss_16A84[arg0].fBC) != 0) { \
                if (lbl_1_bss_16A84[arg0].fEC == 1) {                                                            \
                    lbl_1_bss_16A84[arg0].tgt = lbl_1_bss_16A84[arg0].tgt3;                                      \
                    lbl_1_bss_16A84[arg0].fBC = lbl_1_bss_16A84[arg0].f100;                                      \
                    lbl_1_bss_16A84[arg0].fEC = 0;                                                               \
                } else {                                                                                         \
                    lbl_1_bss_16A84[arg0].fA8++;                                                                 \
                }                                                                                                \
            }                                                                                                    \
            break;                                                                                               \
        case 2:                                                                                                  \
            MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);                                                             \
            lbl_1_bss_16A84[arg0].fAA = 0;                                                                       \
            lbl_1_bss_16A84[arg0].fA8 = 0;                                                                       \
            done = 1;                                                                                            \
            break;                                                                                               \
    }

// NONMATCHING: original has two extra zero-initialised locals
s16 fn_1_143DC(s16 arg0)
{
    s16 ret = 0;
    s16 done;

    switch (lbl_1_bss_16A84[arg0].fDC) {
        case 0:
            lbl_1_bss_16A84[arg0].fBC = 90.0f;
            lbl_1_bss_16A84[arg0].fDE = 0;
            lbl_1_bss_16A84[arg0].fDC++;
            break;
        case 1:
            if (lbl_1_bss_16A84[arg0].fEC == 0) {
                lbl_1_bss_16A84[arg0].tgt.x = lbl_1_bss_16A84[arg0 ^ 1].pos.x;
                lbl_1_bss_16A84[arg0].tgt.z = lbl_1_bss_16A84[arg0 ^ 1].pos.z;
            }
            lbl_1_bss_16A84[arg0].fDE++;
            done = 0;
            CHASE_STEP(done)
            if (done != 0) {
                lbl_1_bss_16A84[arg0].fF2 = 0;
                lbl_1_bss_16A84[arg0].fDC++;
            } else if (lbl_1_bss_16A84[arg0].fF2 >= 0x32 || lbl_1_bss_16A84[arg0].fDE >= 0xB4) {
                MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
                lbl_1_bss_16A84[arg0].fAA = 0;
                lbl_1_bss_16A84[arg0].fA8 = 0;
                lbl_1_bss_16A84[arg0].fF2 = 0;
                lbl_1_bss_16A84[arg0].fDC++;
            }
            break;
        case 2:
            lbl_1_bss_16A84[arg0].btnDown |= 0x200;
            lbl_1_bss_16A84[arg0].fDC++;
            break;
        case 3:
            if (lbl_1_bss_0.pl[arg0]->mode != 3) {
                lbl_1_bss_16A84[arg0].fDC = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

// NONMATCHING: original has two extra zero-initialised locals
s16 fn_1_14974(s16 arg0)
{
    s16 ret = 0;
    s16 done;

    switch (lbl_1_bss_16A84[arg0].fE0) {
        case 0:
            lbl_1_bss_16A84[arg0].fBC = 200.0f;
            lbl_1_bss_16A84[arg0].fE2 = 0;
            lbl_1_bss_16A84[arg0].fE0++;
            break;
        case 1:
            if (lbl_1_bss_16A84[arg0].fEC == 0) {
                lbl_1_bss_16A84[arg0].tgt.x = lbl_1_bss_16A84[arg0 ^ 1].pos.x;
                lbl_1_bss_16A84[arg0].tgt.z = lbl_1_bss_16A84[arg0 ^ 1].pos.z;
            }
            lbl_1_bss_16A84[arg0].fE2++;
            done = 0;
            CHASE_STEP(done)
            if (done != 0) {
                lbl_1_bss_16A84[arg0].tgt2.x = lbl_1_bss_16A84[arg0 ^ 1].pos.x;
                lbl_1_bss_16A84[arg0].tgt2.z = lbl_1_bss_16A84[arg0 ^ 1].pos.z;
                lbl_1_bss_16A84[arg0].fE0++;
            } else if (lbl_1_bss_16A84[arg0].fE2 >= 0xB4) {
                MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
                lbl_1_bss_16A84[arg0].fAA = 0;
                lbl_1_bss_16A84[arg0].fA8 = 0;
                lbl_1_bss_16A84[arg0].tgt2.x = lbl_1_bss_16A84[arg0 ^ 1].pos.x;
                lbl_1_bss_16A84[arg0].tgt2.z = lbl_1_bss_16A84[arg0 ^ 1].pos.z;
                lbl_1_bss_16A84[arg0].fE0++;
            }
            break;
        case 2:
            if (fn_1_13F68(arg0) != 0) {
                lbl_1_bss_16A84[arg0].fE0++;
            }
            break;
        case 3:
            lbl_1_bss_16A84[arg0].btnDown |= 0x200;
            lbl_1_bss_16A84[arg0].fE0++;
            break;
        case 4:
            if (lbl_1_bss_0.pl[arg0]->mode != 4) {
                lbl_1_bss_16A84[arg0].fE0 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_14FC4(s16 arg0)
{
    switch (lbl_1_bss_16A84[arg0].fEC) {
        case 0:
            if (lbl_1_bss_16A84[arg0].fEE != -1 && lbl_1_bss_16A84[arg0].fEE == lbl_1_bss_16A84[arg0].fF0
                && lbl_1_bss_16A84[arg0].fA8 == 1 && lbl_1_bss_0.pl[arg0]->mode != 6 && lbl_1_bss_0.pl[arg0]->mode != 7
                && lbl_1_bss_0.pl[arg0]->mode != 8 && lbl_1_bss_0.pl[arg0]->mode != 9) {
                if (lbl_1_bss_16A84[arg0].fF2++ > 0x3C) {
                    lbl_1_bss_16A84[arg0].tgt3 = lbl_1_bss_16A84[arg0].tgt;
                    lbl_1_bss_16A84[arg0].f100 = lbl_1_bss_16A84[arg0].fBC;
                    lbl_1_bss_16A84[arg0].tgt.x = 0.0f;
                    lbl_1_bss_16A84[arg0].tgt.y = lbl_1_bss_16A84[arg0].tgt3.y;
                    lbl_1_bss_16A84[arg0].tgt.z = 0.0f;
                    lbl_1_bss_16A84[arg0].fBC = 300.0f;
                    lbl_1_bss_16A84[arg0].fF2 = 0;
                    lbl_1_bss_16A84[arg0].fEC++;
                }
            } else {
                lbl_1_bss_16A84[arg0].fF2 = 0;
            }
            lbl_1_bss_16A84[arg0].fF0 = lbl_1_bss_16A84[arg0].fEE;
            lbl_1_bss_16A84[arg0].fEE = -1;
            break;
        case 1:
            lbl_1_bss_16A84[arg0].tgt.x = 0.0f;
            lbl_1_bss_16A84[arg0].tgt.y = lbl_1_bss_16A84[arg0].tgt3.y;
            lbl_1_bss_16A84[arg0].tgt.z = 0.0f;
            lbl_1_bss_16A84[arg0].fBC = 300.0f;
            break;
    }
    return 0;
}

// VARS OK: flagged pair is the hidden double temp of `dist = sqrt(...)` (original keeps it in f18, ours goes through
// the stack and reuses dist's register); dist/scale/dx/dz are the same variables as in the original.
void fn_1_153A8(void)
{
    f32 rad45 = 45.0f;
    f32 radius = 67.0f;
    f32 height = 32.0f;
    f32 seg[8][4] = {
        { 230.0f, -554.0f, 554.0f, -230.0f },
        { 554.0f, -230.0f, 554.0f, 230.0f },
        { 554.0f, 230.0f, 230.0f, 554.0f },
        { 230.0f, 554.0f, -230.0f, 554.0f },
        { -230.0f, 554.0f, -554.0f, 230.0f },
        { -554.0f, 230.0f, -554.0f, -230.0f },
        { -554.0f, -230.0f, -230.0f, -554.0f },
        { -230.0f, -554.0f, 230.0f, -554.0f },
    };
    f32 sgn[8];
    s16 idx[8];
    f32 dx;
    f32 dz;
    f32 dist;
    f32 scale;
    f32 px;
    f32 pz;
    f32 num;
    f32 den;
    f32 t;
    f32 cx;
    f32 cz;
    f32 ex;
    f32 ez;
    s16 p;
    s16 cnt;
    s16 n;
    s16 j;
    HU3DMODEL *m[2];

    for (p = 0; p < 2; p++) {
        cnt = 0;
        for (j = 0; j < 0xC; j++) {
            dx = MDL(lbl_1_bss_179A0[j].mdl[3]).pos.x - lbl_1_bss_16A84[p].pos.x;
            dz = MDL(lbl_1_bss_179A0[j].mdl[3]).pos.z - lbl_1_bss_16A84[p].pos.z;
            dist = sqrt((dx * dx) + (dz * dz));
            if (dist < (rad45 + radius)) {
                if (j == lbl_1_bss_16A84[p ^ 1].f14 || (height + MDL(lbl_1_bss_179A0[j].mdl[3]).pos.y) > lbl_1_bss_16A84[p].pos.y) {
                    if (dist != 0.0f) {
                        scale = (rad45 + radius) / dist;
                    } else {
                        scale = 0.0f;
                    }
                    dx *= scale;
                    dz *= scale;
                    lbl_1_bss_16A84[p].pos.x = MDL(lbl_1_bss_179A0[j].mdl[3]).pos.x - dx;
                    lbl_1_bss_16A84[p].pos.z = MDL(lbl_1_bss_179A0[j].mdl[3]).pos.z - dz;
                    lbl_1_bss_16A84[p].fEE = j;
                } else {
                    cnt++;
                    lbl_1_bss_16A84[p].f14 = j;
                }
            }
            if (cnt == 0) {
                lbl_1_bss_16A84[p].f14 = -1;
            }
        }
        px = lbl_1_bss_16A84[p].pos.x;
        pz = lbl_1_bss_16A84[p].pos.z;
        n = 0;
        for (j = 0; j < 8; j++) {
            sgn[j] = 1.0f;
            switch (j) {
                case 0:
                    if ((-px + pz) < -784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 1:
                    if (px > 554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 2:
                    if ((px + pz) > 784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 3:
                    if (pz > 554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 4:
                    if ((-px + pz) > 784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 5:
                    if (px < -554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 6:
                    if ((px + pz) < -784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 7:
                    if (pz < -554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
            }
        }
        for (j = 0; j < n; j++) {
            dx = seg[idx[j]][0] - seg[idx[j]][2];
            dz = seg[idx[j]][1] - seg[idx[j]][3];
            den = (dx * dx) + (dz * dz);
            num = -1.0f * ((dx * (seg[idx[j]][0] - lbl_1_bss_16A84[p].pos.x)) + (dz * (seg[idx[j]][1] - lbl_1_bss_16A84[p].pos.z)));
            if (den != 0.0f) {
                t = num / den;
            } else {
                t = 0.0f;
            }
            cx = (dx * t) + seg[idx[j]][0];
            cz = (dz * t) + seg[idx[j]][1];
            ex = lbl_1_bss_16A84[p].pos.x - cx;
            ez = lbl_1_bss_16A84[p].pos.z - cz;
            dist = sqrt((ex * ex) + (ez * ez));
            if (dist != 0.0f) {
                scale = rad45 / dist;
            } else {
                scale = 0.0f;
            }
            px =ex * scale * sgn[idx[j]];
            pz = ez * scale * sgn[idx[j]];
            lbl_1_bss_16A84[p].pos.x = cx + px;
            lbl_1_bss_16A84[p].pos.z = cz + pz;
        }
        n = 0;
        for (j = 0; j < 8; j++) {
            sgn[j] = 1.0f;
            switch (j) {
                case 0:
                    if ((-px + pz) < -784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 1:
                    if (px > 554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 2:
                    if ((px + pz) > 784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 3:
                    if (pz > 554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 4:
                    if ((-px + pz) > 784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 5:
                    if (px < -554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 6:
                    if ((px + pz) < -784.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
                case 7:
                    if (pz < -554.0f) {
                        sgn[j] = -1.0f;
                        idx[n] = j;
                        n++;
                    }
                    break;
            }
        }
        for (j = 0; j < 8; j++) {
            dx = seg[j][0] - seg[j][2];
            dz = seg[j][1] - seg[j][3];
            den = (dx * dx) + (dz * dz);
            num = -1.0f * ((dx * (seg[j][0] - lbl_1_bss_16A84[p].pos.x)) + (dz * (seg[j][1] - lbl_1_bss_16A84[p].pos.z)));
            if (den != 0.0f) {
                t = num / den;
            } else {
                t = 0.0f;
            }
            cx = (dx * t) + seg[j][0];
            cz = (dz * t) + seg[j][1];
            ex = lbl_1_bss_16A84[p].pos.x - cx;
            ez = lbl_1_bss_16A84[p].pos.z - cz;
            dist = sqrt((ex * ex) + (ez * ez));
            if (dist < rad45) {
                if (dist != 0.0f) {
                    scale = rad45 / dist;
                } else {
                    scale = 0.0f;
                }
                ex = ex * scale * sgn[j];
                ez = ez * scale * sgn[j];
                lbl_1_bss_16A84[p].pos.x = cx + ex;
                lbl_1_bss_16A84[p].pos.z = cz + ez;
            }
        }
    }
    if (lbl_1_bss_16CB4.f2E != 0) {
        m[0] = &Hu3DData[MDL(0x51).modelId];
        m[1] = &Hu3DData[MDL(0x52).modelId];
        dx = m[1]->pos.x - m[0]->pos.x;
        dz = m[1]->pos.z - m[0]->pos.z;
        dist = sqrt((dx * dx) + (dz * dz));
        if (dist < 75.0f) {
            if (dist <= 1.0f) {
                dist = 1.0f;
            }
            scale = 70.0f / dist;
            ex = dx * scale;
            ez = dz * scale;
            if (lbl_1_bss_16CB4.f2E == 1) {
                m[0]->pos.x = m[1]->pos.x - ex;
                m[0]->pos.z = m[1]->pos.z - ez;
            } else {
                m[1]->pos.x = m[0]->pos.x + ex;
                m[1]->pos.z = m[0]->pos.z + ez;
            }
            lbl_1_bss_16CB4.f2C++;
            return;
        }
        lbl_1_bss_16CB4.f2C = 0;
    }
}

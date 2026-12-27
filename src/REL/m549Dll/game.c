#define M549_KR_CALLS
#include "REL/m549Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/frand.h"
#include "game/printfunc.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "math.h"
#include <string.h>

void fn_1_7CC0(s16 arg0);
void fn_1_9324(Vec *pos, s16 pow);
s16 fn_1_6048(s16 arg0);
s16 fn_1_67E0(s16 arg0);
s16 fn_1_71B4(s16 arg0);
s32 fn_1_762C(s16 arg0);
void fn_1_8570(void);
void fn_1_98F0(void);
void fn_1_9DBC(void);
s32 fn_1_A18C(void);
s32 fn_1_A898(void);
int fn_1_AD78(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
s32 fn_1_99E8(s16 arg0);
static s32 fn_1_9FF4(s16 arg0, s16 arg1);
void fn_1_ADC8(MGACTOR *actor, int param);
void fn_1_ADDC(void);
void fn_1_BF34(s16 arg0);
s32 fn_1_C360(s16 arg0);
static s32 fn_1_C418(s16 arg0);
static void fn_1_C64C(s16 arg0);
static void fn_1_CA38(s16 arg0, s16 arg1);
s16 fn_1_D0C4(s16 arg0, s16 arg1);
s16 fn_1_D9E0(s16 arg0);
s32 fn_1_E160(s16 arg0, s16 arg1);
static void fn_1_E880(s16 arg0);
static s32 fn_1_CDD8(s16 arg0);
s16 fn_1_E90C(s16 arg0, s16 arg1);
static void fn_1_F0C8(s16 arg0);
s16 fn_1_F4A0(s16 arg0, s16 arg1);
s32 fn_1_FDB0(s16 arg0);
void fn_1_5CD4(void);

unsigned int lbl_1_data_440[0x11] = {
    0x8700A7, 0x8C007A, 0x8C007B, 0x8C0003, 0x8C0004, 0x8C0005, 0x8C0050, 0x8C0008, 0x8C000A,
    0x8C0009, 0x8C000F, 0x8C0010, 0x8C0012, 0x8C0013, 0x8C0017, 0x8C0018, 0,
};

f32 lbl_1_data_484[5] = { 1.0f, 0.9f, 0.8f, 0.6f, 0.4f };

f32 lbl_1_data_498 = 525.0f;

s16 (*lbl_1_data_49C[3])(s16) = { fn_1_6048, fn_1_67E0, fn_1_71B4 };


static M549Work *lbl_1_bss_15F4;

#define MDL(i) (lbl_1_bss_15F4->models[i])

void fn_1_3B74(M549Work *work)
{
    MGACTOR_PARAM param;
    s16 i;
    s16 j;

    memset(&lbl_1_bss_580, 0, 0x80);
    memset(&lbl_1_bss_3B0, 0, 0x1D0);
    memset(&lbl_1_bss_0, 0, 0xC);
    memset(&lbl_1_bss_158, 0, 0x258);
    memset(&lbl_1_bss_18, 0, 0x140);
    lbl_1_bss_15F4 = work;
    for (i = 0; i < 0xB; i++) {
        lbl_1_bss_580.fxPlaying[i] = -1;
    }
    lbl_1_bss_3B0[0].hp = 0x64;
    lbl_1_bss_3B0[1].hp = 0x64;
    for (i = 0, j = 0; i <= 2; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15F4->data->id[j], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 2);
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
        if (i == 2) {
            Hu3DModelShadowMapSet(MDL(i).modelId);
            Hu3DModelAttrSet(MDL(i).modelId, 0x40000001);
            Hu3DMotionSpeedSet(MDL(i).modelId, 0.25f);
            Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
            Hu3DModelScaleSet(MDL(i).modelId, 0.85f, 0.85f, 0.85f);
            Hu3DModelLayerSet(MDL(i).modelId, 0);
        }
    }
    for (i = 3, j = 3; i <= 4; i++, j++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15F4->data->id[j], HU_MEMNUM_OVL, HEAP_MODEL));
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
        Hu3DModelAttrReset(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    for (i = 5; i <= 0xE; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15F4->data->id[5], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 2);
        Hu3DModelLayerSet(MDL(i).modelId, 1);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0x1A; i <= 0x23; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15F4->data->id[8], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 1);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    for (i = 0xF; i <= 0x18; i++) {
        MDL(i).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15F4->data->id[6], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MDL(i).modelId, 1);
        Hu3DModelCameraSet(MDL(i).modelId, 1);
        Hu3DModelLayerSet(MDL(i).modelId, 3);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        Hu3DModelScaleSet(MDL(i).modelId, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrReset(MDL(i).modelId, 0x40000001);
        Hu3DMotionTimeSet(MDL(i).modelId, 0.0f);
        Hu3DMotionSpeedSet(MDL(i).modelId, 0.0f);
    }
    MDL(0x19).modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15F4->data->id[7], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(MDL(0x19).modelId, 1);
    Hu3DModelCameraSet(MDL(0x19).modelId, 1);
    MDL(0x19).pos.x = 0.0f;
    MDL(0x19).pos.y = -15.0f;
    MDL(0x19).pos.z = 0.0f;
    MDL(0x19).rot.x = 0.0f;
    MDL(0x19).rot.y = 0.0f;
    MDL(0x19).rot.z = 0.0f;
    lbl_1_bss_0.colMdl = MDL(0x19).modelId;
    MgActorColMapInit(&lbl_1_bss_0.colMdl, 1, 0xA);
    param.height = 150.0f;
    param.radius = 45.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0x8000;
    param.narrowHook = (COL_NARROW_HOOK) fn_1_AD78;
    param.correctHookParam = 0;
    param.correctHook = (MGACTOR_CORRECT_HOOK) fn_1_ADC8;
    lbl_1_bss_0.pl[0] = MgPlayerCreate(lbl_1_bss_15F4->pl[0].plIdx, &param, 1, 1, -0x3F, lbl_1_data_440);
    lbl_1_bss_0.pl[0]->actor->pos.x = -400.0f;
    lbl_1_bss_0.pl[0]->actor->pos.y = 120.0f;
    lbl_1_bss_0.pl[0]->actor->pos.z = 0.0f;
    lbl_1_bss_0.pl[0]->actor->rotY = 90.0f;
    Hu3DModelLayerSet(lbl_1_bss_0.pl[0]->actor->mdlId, 0);
    Hu3DModelShadowSet(lbl_1_bss_0.pl[0]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[0]->actor->mdlId);
    MDL(0x44).modelId = lbl_1_bss_0.pl[0]->actor->mdlId;
    param.param = 1;
    lbl_1_bss_0.pl[1] = MgPlayerCreate(lbl_1_bss_15F4->pl[1].plIdx, &param, 1, 1, -0x3F, lbl_1_data_440);
    lbl_1_bss_0.pl[1]->actor->pos.x = 400.0f;
    lbl_1_bss_0.pl[1]->actor->pos.y = 120.0f;
    lbl_1_bss_0.pl[1]->actor->pos.z = 0.0f;
    lbl_1_bss_0.pl[1]->actor->rotY = -90.0f;
    Hu3DModelLayerSet(lbl_1_bss_0.pl[1]->actor->mdlId, 0);
    Hu3DModelShadowSet(lbl_1_bss_0.pl[1]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.pl[1]->actor->mdlId);
    MDL(0x45).modelId = lbl_1_bss_0.pl[1]->actor->mdlId;
    CharModelStepFxSet(lbl_1_bss_15F4->pl[0].charNo, 2);
    CharModelStepFxSet(lbl_1_bss_15F4->pl[1].charNo, 2);
    CharEffectLayerSet(0);
    lbl_1_bss_3B0[0].hookName = CharModelItemHookGet(lbl_1_bss_15F4->pl[0].charNo, 1, 0);
    Hu3DModelHookSet(MDL(0x44).modelId, lbl_1_bss_3B0[0].hookName, MDL(0x3).modelId);
    lbl_1_bss_3B0[1].hookName = CharModelItemHookGet(lbl_1_bss_15F4->pl[1].charNo, 1, 0);
    Hu3DModelHookSet(MDL(0x45).modelId, lbl_1_bss_3B0[1].hookName, MDL(0x4).modelId);
    fn_1_BF34(0);
    fn_1_BF34(1);
    fn_1_128AC();
    fn_1_23FC();
    fn_1_5CD4();
    lbl_1_bss_580.timer = fn_1_1AEC(0, 0x3C, 0, 292.0f, 64.0f);
}

s32 fn_1_4EE0(M549Work *arg0)
{
    s32 ret = 1;
    HU3DMODEL *mdl;

    fn_1_3B74(arg0);
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    mdl = &Hu3DData[MDL(0x44).modelId];
    lbl_1_bss_3B0[0].pos = mdl->pos;
    mdl = &Hu3DData[MDL(0x45).modelId];
    lbl_1_bss_3B0[1].pos = mdl->pos;
    fn_1_115A8(arg0);
    return ret;
}

s16 fn_1_4FFC(void)
{
    s16 ret = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        lbl_1_bss_15F4->pl[i].btn = 0;
        lbl_1_bss_15F4->pl[i].btnDown = 0;
    }
    ret = fn_1_A18C();
    fn_1_762C(0);
    fn_1_762C(1);
    fn_1_8570();
    fn_1_98F0();
    fn_1_ADDC();
    fn_1_5CD4();
    return ret;
}

s32 fn_1_50A4(void)
{
    s32 ret = 0;
    s32 i;

    lbl_1_bss_580.phase = 0;
    lbl_1_bss_580.phase2 = 0;
    lbl_1_bss_580.phase4 = 0;
    lbl_1_bss_580.phase6 = 0;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_15F4->pl[i].btn = 0;
        lbl_1_bss_15F4->pl[i].btnDown = 0;
    }
    fn_1_762C(0);
    fn_1_762C(1);
    fn_1_8570();
    fn_1_98F0();
    fn_1_ADDC();
    fn_1_5CD4();
    return ret;
}

s32 fn_1_5184(void)
{
    s32 ret = 0;
    s16 unused = 0;
    Vec pos;
    s32 winIdx;
    s16 i;

    switch (lbl_1_bss_580.phase) {
        case 0:
            fn_1_1B60(lbl_1_bss_580.timer);
            lbl_1_bss_580.phase++;
        case 1:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_580.flag20 == 0 && lbl_1_bss_3B0[i].active != 0) {
                    fn_1_C360(i);
                    MgPlayerPadSet(lbl_1_bss_0.pl[i], lbl_1_bss_3B0[i].stkX, lbl_1_bss_3B0[i].stkY, lbl_1_bss_3B0[i].btnDown, lbl_1_bss_3B0[i].btn);
                    lbl_1_bss_15F4->pl[i].btn = lbl_1_bss_3B0[i].btn;
                    lbl_1_bss_15F4->pl[i].btnDown = lbl_1_bss_3B0[i].btnDown;
                }
                fn_1_762C(i);
            }
            if (lbl_1_bss_580.flag20 != 0) {
                lbl_1_bss_580.phase++;
            }
            break;
        case 2:
#ifdef TARGET_PC /* it is asked once more after its end */
            {
                static MGTIMER ended;
                MGTIMER *timer = (MGTIMER *)lbl_1_bss_580.timer;
                ended = *timer;
                lbl_1_bss_580.timer = (void *)&ended;
                fn_1_1BB4((void *)timer);
            }
#else
            fn_1_1BB4(lbl_1_bss_580.timer);
#endif
            if (lbl_1_bss_580.winner != 0) {
                MgSeqWinnerSet(lbl_1_bss_15F4->pl[lbl_1_bss_580.winner & 1].charNo, -1, -1, -1);
                winIdx = lbl_1_bss_15F4->pl[lbl_1_bss_580.winner & 1].plIdx;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[winIdx].mgCoinBonus = 10;
                }
            }
            else {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            fn_1_35DC(1, 100);
            ret = 1;
            break;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_3B0[i].fld28 != 0) {
            MgPlayerPadSet(lbl_1_bss_0.pl[i], 0, 0, 0, 0);
        }
    }
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_3B0[0].posOld.x = pos.x;
    lbl_1_bss_3B0[0].posOld.y = pos.y;
    lbl_1_bss_3B0[0].posOld.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_3B0[1].posOld.x = pos.x;
    lbl_1_bss_3B0[1].posOld.y = pos.y;
    lbl_1_bss_3B0[1].posOld.z = pos.z;
    MgActorExec();
    MgActorPosGet(lbl_1_bss_0.pl[0]->actor, &pos);
    lbl_1_bss_3B0[0].pos.x = pos.x;
    lbl_1_bss_3B0[0].pos.y = pos.y;
    lbl_1_bss_3B0[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.pl[1]->actor, &pos);
    lbl_1_bss_3B0[1].pos.x = pos.x;
    lbl_1_bss_3B0[1].pos.y = pos.y;
    lbl_1_bss_3B0[1].pos.z = pos.z;
    fn_1_8570();
    fn_1_98F0();
    fn_1_ADDC();
    pos.x = lbl_1_bss_3B0[0].pos.x;
    pos.y = lbl_1_bss_3B0[0].pos.y;
    pos.z = lbl_1_bss_3B0[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[0]->actor, &pos);
    pos.x = lbl_1_bss_3B0[1].pos.x;
    pos.y = lbl_1_bss_3B0[1].pos.y;
    pos.z = lbl_1_bss_3B0[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.pl[1]->actor, &pos);
    fn_1_9DBC();
    fn_1_5CD4();
    return ret;
}

s32 fn_1_569C(void)
{
    s32 ret = 0;

    lbl_1_bss_580.phase = 0;
    lbl_1_bss_580.phase2 = 0;
    lbl_1_bss_580.phase4 = 0;
    lbl_1_bss_580.phase6 = 0;
    lbl_1_bss_3B0[0].mode = 0;
    lbl_1_bss_3B0[1].mode = 0;
    fn_1_762C(0);
    fn_1_762C(1);
    fn_1_8570();
    fn_1_98F0();
    MgPlayerPadSet(lbl_1_bss_0.pl[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.pl[1], 0, 0, 0, 0);
    MgActorExec();
    fn_1_5CD4();
    return ret;
}

s16 fn_1_5788(void)
{
    s16 ret = 0;

    ret = fn_1_A898();
    fn_1_762C(0);
    fn_1_762C(1);
    fn_1_8570();
    fn_1_98F0();
    fn_1_5CD4();
    return ret;
}

s32 fn_1_57D8(void)
{
    s32 ret = 0;
    M549Anim *anim;

    if (lbl_1_bss_15F4->endFlag == 0) {
        if (lbl_1_bss_580.winner != 0) {
            anim = &lbl_1_bss_15F4->anim[lbl_1_bss_580.winner & 1];
            anim->motNo = 3;
            anim->speed = 1.0f;
            anim->time = 0.0f;
            anim->attr = 0;
            anim->attrReset = 0x40000001;
        }
        else {
            anim = &lbl_1_bss_15F4->anim[0];
            anim->motNo = 4;
            anim->speed = 1.0f;
            anim->time = 0.0f;
            anim->attr = 0;
            anim->attrReset = 0x40000001;
            anim = &lbl_1_bss_15F4->anim[1];
            anim->motNo = 4;
            anim->speed = 1.0f;
            anim->time = 0.0f;
            anim->attr = 0;
            anim->attrReset = 0x40000001;
            if (lbl_1_bss_3B0[0].fld14 == 0 && lbl_1_bss_3B0[1].fld14 == 0) {
                CharLoseVoicePlay(lbl_1_bss_15F4->pl[0].charNo, lbl_1_bss_15F4->pl[1].charNo, -1, -1);
            }
        }
        lbl_1_bss_15F4->endFlag = 1;
    }
    fn_1_762C(0);
    fn_1_762C(1);
    fn_1_8570();
    fn_1_98F0();
    fn_1_5CD4();
    if (lbl_1_bss_580.winner != 0) {
        CharModelVoicePanSet(lbl_1_bss_15F4->pl[lbl_1_bss_580.winner & 1].charNo, 0x40);
    }
    return ret;
}

s32 fn_1_5A00(void)
{
    s32 ret = 1;

    fn_1_762C(0);
    fn_1_762C(1);
    fn_1_5CD4();
    return ret;
}

s32 fn_1_5A40(void)
{
    s32 ret = 1;

    fn_1_3B54();
    MgActorKill(lbl_1_bss_0.pl[0]->actor);
    MgActorKill(lbl_1_bss_0.pl[1]->actor);
    return ret;
}

void fn_1_5A98(void)
{
    s16 pan;
    f32 offs;
    HU3DMODEL *mdl;
    HU3DMODEL *mdl2;
    s16 i;

    mdl = &Hu3DData[MDL(0x44).modelId];
    mdl2 = &Hu3DData[MDL(0x45).modelId];
    for (i = 0; i < 0x44; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    offs = 0.053333335f * mdl->pos.x;
    pan = 64.0f + offs;
    CharModelVoicePanSet(lbl_1_bss_15F4->pl[0].charNo, pan);
    offs = 0.053333335f * mdl2->pos.x;
    pan = 64.0f + offs;
    CharModelVoicePanSet(lbl_1_bss_15F4->pl[1].charNo, pan);
}

void fn_1_5CD4(void)
{
    s16 pan;
    f32 offs;
    HU3DMODEL *mdl2;
    HU3DMODEL *mdl;
    s16 i;

    fontcolor = 0;
    Hu3DModelCameraSet(MDL(0x33).modelId, 2);
    Hu3DModelAttrSet(MDL(0x33).modelId, 0x400000);
    Hu3DModelLayerSet(MDL(0x33).modelId, 7);
    MDL(0x33).pos.x = -1100.0f + lbl_1_bss_14->pos.x;
    MDL(0x33).pos.y = 1150.0f + (lbl_1_bss_14->pos.y - 953.0f);
    MDL(0x33).pos.z = -800.0f + (lbl_1_bss_14->pos.z - 1556.0f);
    mdl = &Hu3DData[MDL(0x44).modelId];
    mdl2 = &Hu3DData[MDL(0x45).modelId];
    for (i = 0; i < 0x44; i++) {
        Hu3DModelPosSet(MDL(i).modelId, MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDL(i).modelId, MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    offs = 0.053333335f * mdl->pos.x;
    pan = 64.0f + offs;
    CharModelVoicePanSet(lbl_1_bss_15F4->pl[0].charNo, pan);
    offs = 0.053333335f * mdl2->pos.x;
    pan = 64.0f + offs;
    CharModelVoicePanSet(lbl_1_bss_15F4->pl[1].charNo, pan);
    fn_1_97C(0);
    fn_1_97C(1);
    fn_1_1124();
    fn_1_1524();
}

s16 fn_1_6048(s16 arg0)
{
    M549Anim *anim;
    s16 mdlNo;
    s32 temp2;
    s32 snd;
    s16 ret;
    s32 pan;
    f32 offs;
    f32 time;

    anim = &lbl_1_bss_15F4->anim[arg0];
    ret = 0;
    mdlNo = arg0 + 3;
    switch (lbl_1_bss_3B0[arg0].state) {
        case 0:
            if (lbl_1_bss_580.flag22 != 0) {
                break;
            }
            time = Hu3DMotionTimeGet(MDL(mdlNo).modelId);
            if (time == 0.0f && (lbl_1_bss_15F4->pl[arg0].btnDown & 0x100) != 0 && lbl_1_bss_3B0[arg0].fld12 == 0) {
                Hu3DModelAttrReset(MDL(mdlNo).modelId, 0x40000004);
                Hu3DMotionTimeSet(MDL(mdlNo).modelId, 0.0f);
                Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 0.24166666f);
                offs = 0.026666667f * MDL(arg0 + 0x44).pos.x;
                pan = (s32)(64.0f + offs);
                fn_1_3754(arg0, 0x7F, pan);
                fn_1_38A4(arg0, -0x1F40);
                lbl_1_bss_3B0[arg0].cnt = 1;
                lbl_1_bss_3B0[arg0].state++;
            }
            break;
        case 1:
            if (lbl_1_bss_580.flag22 == 0) {
                if ((lbl_1_bss_15F4->pl[arg0].btn & 0x100) != 0) {
                    if (++lbl_1_bss_3B0[arg0].cnt >= 0x78) {
                        Hu3DMotionTimeSet(MDL(mdlNo).modelId, 29.0f);
                        Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 0.0f);
                        lbl_1_bss_3B0[arg0].cnt = 0x78;
                    }
                    else {
                        Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 0.24166666f);
                    }
                    offs = 0.026666667f * lbl_1_bss_3B0[arg0].pos.x;
                    pan = (s32)(64.0f + offs);
                    temp2 = (s16)(lbl_1_bss_3B0[arg0].cnt * 0x85 - 0x1F40);
                    fn_1_3814(arg0, pan);
                    fn_1_38A4(arg0, temp2);
                }
                else {
                    Hu3DModelAttrSet(MDL(mdlNo).modelId, 0x40000004);
                    Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 1.5f);
                    anim->motNo = 6;
                    anim->speed = 1.0f;
                    anim->time = 0.0f;
                    anim->attr = 0;
                    anim->attrReset = 0x40000001;
                    fn_1_7CC0(arg0);
                    snd = (s16)(lbl_1_bss_3B0[arg0].cnt / 30);
                    switch (snd) {
                        case 0:
                        case 1:
                            snd = 0;
                            break;
                        case 2:
                        case 3:
                            snd = 1;
                            break;
                        case 4:
                            snd = 2;
                            break;
                    }
                    snd += 2;
                    offs = 0.026666667f * lbl_1_bss_3B0[arg0].pos.x;
                    pan = (s32)(64.0f + offs);
                    fn_1_3754(snd, 0x7F, pan);
                    fn_1_39C4(arg0, 0x64);
                    lbl_1_bss_3B0[arg0].fld12 = 10;
                    lbl_1_bss_3B0[arg0].cnt = 0;
                    lbl_1_bss_3B0[arg0].fld28 = 1;
                    lbl_1_bss_3B0[arg0].state++;
                }
            }
            else {
                Hu3DModelAttrSet(MDL(mdlNo).modelId, 0x40000004);
                Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 1.5f);
                fn_1_39C4(arg0, 0x64);
                lbl_1_bss_3B0[arg0].state = 3;
            }
            break;
        case 2:
            if (anim->endFlag != 0 || anim->time >= 20.0f) {
                Hu3DModelAttrReset(MDL(mdlNo).modelId, 0x40000004);
                Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 0.0f);
                anim->motNo = 5;
                anim->speed = 1.0f;
                anim->time = 0.0f;
                anim->attr = 0x40000001;
                anim->attrReset = 0;
                lbl_1_bss_3B0[arg0].state++;
            }
            break;
        case 3:
            if (lbl_1_bss_580.flag22 == 0) {
                lbl_1_bss_3B0[arg0].fld28 = 0;
            }
            lbl_1_bss_3B0[arg0].state = 0;
            ret = 0;
            break;
    }
    return ret;
}

s16 fn_1_67E0(s16 arg0)
{
    M549Anim *anim;
    s16 mdlNo;
    s16 ret;
    s32 snd;
    s16 mot;
    s32 pan;
    f32 offs;
    f32 spd;
    f32 dAng;
    f32 ang;
    f32 rot;

    anim = &lbl_1_bss_15F4->anim[arg0];
    ret = 0;
    mdlNo = arg0 + 3;
    switch (lbl_1_bss_3B0[arg0].sub) {
        case 0:
            spd = 2.5f + 2.5f * lbl_1_bss_3B0[arg0].pow;
            lbl_1_bss_3B0[arg0].vel.x = spd * sin(3.141592653589793 * lbl_1_bss_3B0[arg0].ang / 180.0);
            lbl_1_bss_3B0[arg0].vel.z = spd * cos(3.141592653589793 * lbl_1_bss_3B0[arg0].ang / 180.0);
            ang = lbl_1_bss_3B0[arg0].ang;
            rot = lbl_1_bss_0.pl[arg0]->actor->rotY;
            dAng = ang - rot;
            if (dAng >= -90.0f && dAng <= 90.0f) {
                mot = 8;
            }
            else {
                mot = 7;
            }
            anim->shiftState = 1;
            anim->shiftMot = mot;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 4.0f;
            anim->shiftAttr = 0;
            anim->attrReset = 0x40000001;
            Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 0.0f);
            if (lbl_1_bss_3B0[arg0].fld6A != 0) {
                switch (lbl_1_bss_3B0[arg0].pow) {
                    case 0:
                        omVibrate(lbl_1_bss_15F4->pl[arg0].plIdx, 0x14, 6, 6);
                        break;
                    case 1:
                        omVibrate(lbl_1_bss_15F4->pl[arg0].plIdx, 0x1E, 6, 6);
                        break;
                    case 2:
                        omVibrate(lbl_1_bss_15F4->pl[arg0].plIdx, 0x14, 4, 2);
                        break;
                    case 3:
                        omVibrate(lbl_1_bss_15F4->pl[arg0].plIdx, 0x1E, 4, 2);
                        break;
                    case 4:
                        omVibrate(lbl_1_bss_15F4->pl[arg0].plIdx, 0x1E, 0xC, 0);
                        break;
                }
            }
            // ORIGINAL BUG: snd is uninitialised when pow is outside 0-4
            switch (lbl_1_bss_3B0[arg0].pow) {
                case 0:
                    snd = 0x54;
                    break;
                case 1:
                    snd = 0x60;
                    break;
                case 2:
                    snd = 0x6C;
                    break;
                case 3:
                    snd = 0x78;
                    break;
                case 4:
                    snd = 0x7F;
                    break;
            }
            offs = 0.026666667f * lbl_1_bss_3B0[arg0].pos.x;
            pan = (s32)(64.0f + offs);
            fn_1_3754(8, snd, pan);
            lbl_1_bss_3B0[arg0].fld0A = 0;
            lbl_1_bss_3B0[arg0].sub++;
        case 1:
            if (anim->shiftState == 3) {
                anim->speed = 1.5f;
                lbl_1_bss_3B0[arg0].sub++;
            }
            break;
        case 2:
            lbl_1_bss_3B0[arg0].pos.x += lbl_1_bss_3B0[arg0].vel.x;
            lbl_1_bss_3B0[arg0].pos.z += lbl_1_bss_3B0[arg0].vel.z;
            MgActorPosUpdate(lbl_1_bss_0.pl[arg0]->actor, &lbl_1_bss_3B0[arg0].pos);
            if (anim->endFlag != 0) {
                lbl_1_bss_3B0[arg0].velSave = lbl_1_bss_3B0[arg0].vel;
                lbl_1_bss_3B0[arg0].vel.x = 0.0f;
                lbl_1_bss_3B0[arg0].vel.z = 0.0f;
                anim->motNo = 9;
                anim->speed = 1.0f;
                anim->time = 0.0f;
                anim->attr = 0;
                anim->attrReset = 0x40000001;
                lbl_1_bss_3B0[arg0].sub++;
            }
            break;
        case 3:
            if (anim->endFlag != 0) {
                anim->motNo = 5;
                anim->speed = 1.0f;
                anim->time = 0.0f;
                anim->attr = 0x40000001;
                anim->attrReset = 0;
                lbl_1_bss_3B0[arg0].sub++;
            }
            break;
        case 4:
            lbl_1_bss_3B0[arg0].sub = 0;
            ret = 1;
            break;
    }
    if (ret == 0) {
        if ((Hu3DModelAttrGet(MDL(arg0 + 0x44).modelId) & 1) != 0) {
            Hu3DModelAttrReset(MDL(arg0 + 0x44).modelId, 1);
        }
        else {
            Hu3DModelAttrSet(MDL(arg0 + 0x44).modelId, 1);
        }
    }
    if (lbl_1_bss_3B0[arg0].state == 1) {
        if ((lbl_1_bss_15F4->pl[arg0].btn & 0x100) != 0) {
            offs = 0.026666667f * lbl_1_bss_3B0[arg0].pos.x;
            pan = (s32)(64.0f + offs);
            fn_1_3814(arg0, pan);
        }
        else {
            fn_1_39C4(arg0, 0x64);
            Hu3DModelAttrSet(MDL(mdlNo).modelId, 0x40000004);
            Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 1.5f);
            lbl_1_bss_3B0[arg0].cnt = 0;
            lbl_1_bss_3B0[arg0].state = 0;
        }
    }
    else if (lbl_1_bss_3B0[arg0].state == 0) {
        Hu3DModelAttrSet(MDL(mdlNo).modelId, 0x40000004);
        Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 1.5f);
    }
    return ret;
}

s16 fn_1_71B4(s16 arg0)
{
    HU3DMODEL *mdl;
    M549Anim *anim;
    s16 ret;
    s32 pan;
    f32 offs;

    mdl = &Hu3DData[MDL(arg0 + 0x44).modelId];
    anim = &lbl_1_bss_15F4->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_3B0[arg0].hit) {
        case 4:
            break;
        case 0:
            offs = 0.026666667f * lbl_1_bss_3B0[arg0].pos.x;
            pan = 64.0f + offs;
            if ((s16)pan > 0x50) {
                pan = 0x50;
            }
            else if ((s16)pan < 0x30) {
                pan = 0x30;
            }
            fn_1_3754(9, 0x7F, pan);
            if (lbl_1_bss_3B0[arg0].cnt != 0) {
                fn_1_39C4(arg0, 0x64);
            }
            lbl_1_bss_3B0[arg0].hit++;
        case 1:
            Hu3DModelAttrReset(MDL(arg0 + 0x44).modelId, 1);
            mdl->pos.x += lbl_1_bss_3B0[arg0].vel.x;
            mdl->pos.z += lbl_1_bss_3B0[arg0].vel.z;
            MgPlayerPauseOn(lbl_1_bss_0.pl[arg0]);
            lbl_1_bss_3B0[arg0].vel.y = 0.0f;
            lbl_1_bss_3B0[arg0].hit++;
            break;
        case 2:
            mdl->pos.x += lbl_1_bss_3B0[arg0].vel.x;
            mdl->pos.z += lbl_1_bss_3B0[arg0].vel.z;
            anim->shiftState = 1;
            anim->shiftMot = 2;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 16.0f;
            anim->shiftAttr = 0x40000001;
            anim->attrReset = 0;
            lbl_1_bss_3B0[arg0].hit++;
            break;
        case 3:
            mdl->pos.x += lbl_1_bss_3B0[arg0].vel.x;
            mdl->pos.z += lbl_1_bss_3B0[arg0].vel.z;
            if (lbl_1_bss_3B0[arg0].vel.y >= 20.0f && lbl_1_bss_3B0[arg0].vel.y <= 30.0f) {
                Hu3DModelShadowDispOff(lbl_1_bss_0.pl[arg0]->actor->mdlId);
            }
            lbl_1_bss_3B0[arg0].vel.y += 0.5f;
            if ((mdl->pos.y -= lbl_1_bss_3B0[arg0].vel.y) <= -4000.0f) {
                lbl_1_bss_3B0[arg0].hit++;
            }
            break;
    }
    return ret;
}

s32 fn_1_762C(s16 arg0)
{
    s32 padX;
    s16 ret;
    s32 padY;
    s32 retVal;
    f32 stkX;
    f32 stkY;

    retVal = 0;
    ret = 0;

    if (lbl_1_bss_3B0[arg0].hp > 0x14 && (lbl_1_bss_3B0[arg0].fld6A != 0 || lbl_1_bss_3B0[arg0].fld6C != 0)) {
        lbl_1_bss_3B0[arg0].fld28 = 1;
        if (lbl_1_bss_3B0[arg0].state != 1) {
            lbl_1_bss_3B0[arg0].state = 0;
        }
        lbl_1_bss_3B0[arg0].act = 1;
    }
    ret = lbl_1_data_49C[lbl_1_bss_3B0[arg0].act](arg0);
    if (ret != 0 && (lbl_1_bss_3B0[arg0].fld6A != 0 || lbl_1_bss_3B0[arg0].fld6C != 0)) {
        if (lbl_1_bss_580.flag22 == 0) {
            lbl_1_bss_3B0[arg0].fld28 = 0;
        }
        lbl_1_bss_3B0[arg0].hp = 0;
        lbl_1_bss_3B0[arg0].act = 0;
    }
    if (++lbl_1_bss_3B0[arg0].hp <= 0x14 && lbl_1_bss_3B0[arg0].act == 0) {
        if ((Hu3DModelAttrGet(MDL(arg0 + 0x44).modelId) & 1) != 0) {
            Hu3DModelAttrReset(MDL(arg0 + 0x44).modelId, 1);
        }
        else {
            Hu3DModelAttrSet(MDL(arg0 + 0x44).modelId, 1);
        }
    }
    else if (lbl_1_bss_3B0[arg0].act == 0 && (lbl_1_bss_3B0[arg0].fld6A != 0 || lbl_1_bss_3B0[arg0].fld6C != 0)) {
        lbl_1_bss_3B0[arg0].fld6A = 0;
        lbl_1_bss_3B0[arg0].fld6C = 0;
        Hu3DModelAttrReset(MDL(arg0 + 0x44).modelId, 1);
    }
    else {
        lbl_1_bss_3B0[arg0].hp = 0x78;
    }
    if (lbl_1_bss_3B0[arg0].fld12-- <= 0) {
        lbl_1_bss_3B0[arg0].fld12 = 0;
    }
    lbl_1_bss_3B0[arg0].level = lbl_1_bss_3B0[arg0].cnt / 30;
    if (lbl_1_bss_3B0[arg0].active == 0) {
        padX = HuPadStkX[lbl_1_bss_0.pl[arg0]->padNo];
        padY = HuPadStkY[lbl_1_bss_0.pl[arg0]->padNo];
        stkX = padX * lbl_1_data_484[lbl_1_bss_3B0[arg0].level];
        stkY = padY * lbl_1_data_484[lbl_1_bss_3B0[arg0].level];
        lbl_1_bss_3B0[arg0].stkScX = stkX;
        lbl_1_bss_3B0[arg0].stkScY = stkY;
        HuPadStkX[lbl_1_bss_0.pl[arg0]->padNo] = stkX;
        HuPadStkY[lbl_1_bss_0.pl[arg0]->padNo] = stkY;
    }
    if (lbl_1_bss_3B0[arg0].act == 2) {
        fn_1_99E8(arg0);
    }
    else if (lbl_1_bss_580.flag20 != 0) {
        fn_1_99E8(arg0);
    }
    return retVal;
}

void fn_1_7CC0(s16 arg0)
{
    Vec pos;
    f32 scale;
    s16 i;
    s16 mdlNo;

    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_158[i].state == 0) {
            mdlNo = i + 5;
            lbl_1_bss_158[i].state = 1;
            lbl_1_bss_158[i].fld02 = lbl_1_bss_158[i].fld04 = 0;
            lbl_1_bss_158[i].fld06 = 0;
            lbl_1_bss_158[i].plNo = arg0;
            lbl_1_bss_158[i].fld0A = 0;
            lbl_1_bss_158[i].ang = lbl_1_bss_0.pl[arg0]->actor->rotY;
            lbl_1_bss_158[i].pow = lbl_1_bss_3B0[arg0].cnt / 30;
            lbl_1_bss_158[i].chg = lbl_1_bss_3B0[arg0].cnt;
            lbl_1_bss_158[i].fld14 = 50.0f + 10.0f * lbl_1_bss_158[i].pow;
            lbl_1_bss_158[i].fld18 = 12.5f;
            lbl_1_bss_158[i].fld1C = 0.0f;
            lbl_1_bss_158[i].fld20 = 0.05f + 0.05f * lbl_1_bss_158[i].pow;
            lbl_1_bss_158[i].velX = (15.0f + 5.0f * lbl_1_bss_158[i].pow) * sin(3.141592653589793 * lbl_1_bss_158[i].ang / 180.0);
            lbl_1_bss_158[i].velZ = (15.0f + 5.0f * lbl_1_bss_158[i].pow) * cos(3.141592653589793 * lbl_1_bss_158[i].ang / 180.0);
            Hu3DModelObjPosGet(MDL(arg0 + 0x44).modelId, lbl_1_bss_3B0[arg0].hookName, &pos);
            lbl_1_bss_158[i].pos.x = pos.x + 40.0 * sin(3.141592653589793 * lbl_1_bss_158[i].ang / 180.0);
            lbl_1_bss_158[i].pos.y = 20.0f + pos.y;
            lbl_1_bss_158[i].pos.z = pos.z + 40.0 * cos(3.141592653589793 * lbl_1_bss_158[i].ang / 180.0);
            MDL(mdlNo).pos = lbl_1_bss_158[i].pos;
            MDL(mdlNo).rot.y = 90.0f + lbl_1_bss_158[i].ang;
            scale = lbl_1_bss_158[i].fld18 / 50.0f;
            Hu3DModelScaleSet(MDL(mdlNo).modelId, scale, scale, scale);
            Hu3DModelAttrReset(MDL(mdlNo).modelId, 1);
            mdlNo = i + 0x1A;
            MDL(mdlNo).pos = lbl_1_bss_158[i].pos;
            MDL(mdlNo).pos.y = 130.0f;
            MDL(mdlNo).rot.y = lbl_1_bss_158[i].ang;
            Hu3DMotionTimeSet(MDL(mdlNo).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 1.0f + 0.25f * lbl_1_bss_158[i].pow);
            Hu3DModelAttrReset(MDL(mdlNo).modelId, 1);
            Hu3DModelScaleSet(MDL(mdlNo).modelId, 1.0f, 1.0f, lbl_1_bss_158[i].fld1C);
            return;
        }
    }
}

void fn_1_8570(void)
{
    f32 scale;
    f32 dist;
    f32 distSq;
    f32 time;
    s16 i;
    s16 mdlA;
    s16 mdlB;

    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_158[i].state != 0) {
            mdlA = i + 0x1A;
            mdlB = i + 5;
            distSq = lbl_1_bss_158[i].pos.x * lbl_1_bss_158[i].pos.x + lbl_1_bss_158[i].pos.z * lbl_1_bss_158[i].pos.z;
            dist = sqrt(distSq);
            if (dist >= 645.0f && lbl_1_bss_158[i].fld06 == 0) {
                lbl_1_bss_158[i].fld06 = 1;
                lbl_1_bss_158[i].fld04 = 2;
            }
            if (lbl_1_bss_158[i].fld0A != 0 && lbl_1_bss_158[i].fld06 == 0) {
                Hu3DModelAttrSet(MDL(mdlB).modelId, 1);
                lbl_1_bss_158[i].fld06 = 1;
                lbl_1_bss_158[i].fld02 = 2;
                lbl_1_bss_158[i].fld04 = 4;
            }
            switch (lbl_1_bss_158[i].fld02) {
                case 0:
                    lbl_1_bss_158[i].pos.x += lbl_1_bss_158[i].velX;
                    lbl_1_bss_158[i].pos.z += lbl_1_bss_158[i].velZ;
                    if ((lbl_1_bss_158[i].fld18 += 10.0f) >= lbl_1_bss_158[i].fld14) {
                        lbl_1_bss_158[i].fld18 = lbl_1_bss_158[i].fld14;
                        lbl_1_bss_158[i].fld02++;
                    }
                    scale = lbl_1_bss_158[i].fld18 / 50.0f;
                    Hu3DModelScaleSet(MDL(mdlB).modelId, scale, scale, scale);
                    break;
                case 1:
                    lbl_1_bss_158[i].pos.x += lbl_1_bss_158[i].velX;
                    lbl_1_bss_158[i].pos.z += lbl_1_bss_158[i].velZ;
                    if (dist >= 695.0f) {
                        scale = lbl_1_bss_158[i].fld18 / 50.0f;
                        Hu3DModelScaleSet(MDL(mdlB).modelId, scale, scale, scale);
                        if ((lbl_1_bss_158[i].fld18 -= 1.5f) <= 0.0f) {
                            Hu3DModelAttrSet(MDL(mdlB).modelId, 1);
                            lbl_1_bss_158[i].state = 0;
                            lbl_1_bss_158[i].fld18 = 0.0f;
                        }
                    }
                    break;
                case 2:
                    break;
            }
            MDL(mdlB).pos = lbl_1_bss_158[i].pos;
            switch (lbl_1_bss_158[i].fld04) {
                case 0:
                    MDL(mdlA).pos.x = MDL(mdlB).pos.x;
                    MDL(mdlA).pos.z = MDL(mdlB).pos.z;
                    if ((lbl_1_bss_158[i].fld1C += lbl_1_bss_158[i].fld20) >= 1.0f) {
                        lbl_1_bss_158[i].fld1C = 1.0f;
                    }
                    Hu3DModelScaleSet(MDL(mdlA).modelId, 1.0f, 1.0f, lbl_1_bss_158[i].fld1C);
                    time = Hu3DMotionTimeGet(MDL(mdlA).modelId);
                    if (time >= 30.0f) {
                        lbl_1_bss_158[i].fld04++;
                    }
                    break;
                case 1:
                    MDL(mdlA).pos.x = MDL(mdlB).pos.x;
                    MDL(mdlA).pos.z = MDL(mdlB).pos.z;
                    if ((lbl_1_bss_158[i].fld1C += lbl_1_bss_158[i].fld20) >= 1.0f) {
                        lbl_1_bss_158[i].fld1C = 1.0f;
                    }
                    Hu3DModelScaleSet(MDL(mdlA).modelId, 1.0f, 1.0f, lbl_1_bss_158[i].fld1C);
                    time = Hu3DMotionTimeGet(MDL(mdlA).modelId);
                    if (time >= 60.0f) {
                        Hu3DMotionTimeSet(MDL(mdlA).modelId, 30.0f);
                    }
                    break;
                case 2:
                    Hu3DMotionTimeSet(MDL(mdlA).modelId, 60.0f);
                    lbl_1_bss_158[i].fld04++;
                case 3:
                    MDL(mdlA).pos.x = MDL(mdlB).pos.x;
                    MDL(mdlA).pos.z = MDL(mdlB).pos.z;
                    time = Hu3DMotionTimeGet(MDL(mdlA).modelId);
                    if (time >= 87.0f) {
                        Hu3DModelAttrSet(MDL(mdlA).modelId, 1);
                        lbl_1_bss_158[i].fld04 = 6;
                    }
                    break;
                case 4:
                    Hu3DMotionTimeSet(MDL(mdlA).modelId, 60.0f);
                    lbl_1_bss_158[i].fld04++;
                case 5:
                    if ((lbl_1_bss_158[i].fld1C -= lbl_1_bss_158[i].fld20) <= 0.0f) {
                        lbl_1_bss_158[i].fld1C = 0.0f;
                    }
                    Hu3DModelScaleSet(MDL(mdlA).modelId, 1.0f, 1.0f, lbl_1_bss_158[i].fld1C);
                    time = Hu3DMotionTimeGet(MDL(mdlA).modelId);
                    if (time >= 87.0f || lbl_1_bss_158[i].fld1C == 0.0f) {
                        Hu3DModelAttrSet(MDL(mdlA).modelId, 1);
                        lbl_1_bss_158[i].state = 0;
                        lbl_1_bss_158[i].fld04 = 6;
                    }
                    break;
                case 6:
                    break;
            }
        }
    }
}

void fn_1_9324(Vec *pos, s16 pow)
{
    s32 pan;
    f32 offs;
    s16 i;
    s16 j;
    s16 mdlNo;
    s32 snd;
    s16 scale;

    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_18[i].state == 0) {
            mdlNo = i + 0xF;
            lbl_1_bss_18[i].state = 1;
            lbl_1_bss_18[i].fld02 = lbl_1_bss_18[i].fld04 = 0;
            lbl_1_bss_18[i].fld06 = 0x1E;
            lbl_1_bss_18[i].fld08 = 0;
            lbl_1_bss_18[i].pow = pow;
            lbl_1_bss_18[i].fld0C = 100.0f + 50.0f * lbl_1_bss_18[i].pow;
            lbl_1_bss_18[i].fld10 = 100.0f + 50.0f * lbl_1_bss_18[i].pow;
            lbl_1_bss_18[i].pos = *pos;
            lbl_1_bss_18[i].pos.y = 150.0f;
            MDL(mdlNo).pos = lbl_1_bss_18[i].pos;
            scale = lbl_1_bss_18[i].fld10 / 50.0f;
            Hu3DModelAttrReset(MDL(mdlNo).modelId, 1);
            Hu3DModelScaleSet(MDL(mdlNo).modelId, scale, scale, scale);
            Hu3DMotionTimeSet(MDL(mdlNo).modelId, 0.0f);
            Hu3DMotionSpeedSet(MDL(mdlNo).modelId, 1.0f);
            for (j = 0; j < 2; j++) {
                switch (lbl_1_bss_18[i].pow) {
                    case 0:
                        omVibrate(lbl_1_bss_15F4->pl[j].plIdx, 0x14, 6, 6);
                        break;
                    case 1:
                        omVibrate(lbl_1_bss_15F4->pl[j].plIdx, 0x1E, 6, 6);
                        break;
                    case 2:
                        omVibrate(lbl_1_bss_15F4->pl[j].plIdx, 0x14, 4, 2);
                        break;
                    case 3:
                        omVibrate(lbl_1_bss_15F4->pl[j].plIdx, 0x1E, 4, 2);
                        break;
                    case 4:
                        omVibrate(lbl_1_bss_15F4->pl[j].plIdx, 0x1E, 0xC, 0);
                        break;
                }
            }
            switch (pow) {
                case 0:
                case 1:
                    snd = 0;
                    break;
                case 2:
                case 3:
                    snd = 1;
                    break;
                case 4:
                    snd = 2;
                    break;
            }
            snd += 5;
            offs = 0.026666667f * lbl_1_bss_18[i].pos.x;
            pan = (s32)(64.0f + offs);
            fn_1_3754(snd, 0x7F, pan);
            return;
        }
    }
}

// NONMATCHING: harmless - `if (fld02 != 0) continue;` is emitted as beq-over-b by the original; layout only
void fn_1_98F0(void)
{
    s16 i;
    s16 mdlNo;

    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_18[i].state != 0) {
            mdlNo = i + 0xF;
            if (lbl_1_bss_18[i].fld02 != 0) {
                continue;
            }
            if (Hu3DMotionEndCheck(MDL(mdlNo).modelId) != 0) {
                lbl_1_bss_18[i].state = 0;
                Hu3DModelAttrSet(MDL(mdlNo).modelId, 1);
            }
        }
    }
}

s32 fn_1_99E8(s16 arg0)
{
    M549Anim *anim;
    s32 ret;

    anim = &lbl_1_bss_15F4->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_3B0[arg0].fld06) {
        case 0:
            Hu3DModelObjPosGet(MDL(arg0 + 0x44).modelId, lbl_1_bss_3B0[arg0].hookName, &MDL(arg0 + 3).pos);
            MDL(arg0 + 3).rot.y = 90.0f - 180.0f * arg0;
            Hu3DModelHookObjReset(MDL(arg0 + 0x44).modelId, lbl_1_bss_3B0[arg0].hookName);
            if (lbl_1_bss_3B0[arg0].act == 0) {
                anim->shiftState = 1;
                anim->shiftMot = 0;
                anim->shiftSpeed = 0.0f;
                anim->shiftLen = 16.0f;
                anim->shiftAttr = 0x40000001;
                anim->attrReset = 0;
            }
            lbl_1_bss_3B0[arg0].fld20 = 1.0f;
            lbl_1_bss_3B0[arg0].fld06++;
            break;
        case 1:
            lbl_1_bss_3B0[arg0].fld20 -= 0.035f;
            MDL(arg0 + 3).pos.y += 10.0f;
            MDL(arg0 + 3).rot.x += 20.0f;
            Hu3DModelScaleSet(MDL(arg0 + 3).modelId, lbl_1_bss_3B0[arg0].fld20, lbl_1_bss_3B0[arg0].fld20, lbl_1_bss_3B0[arg0].fld20);
            if (lbl_1_bss_3B0[arg0].fld20 <= 0.1f) {
                Hu3DModelAttrSet(MDL(arg0 + 3).modelId, 1);
                lbl_1_bss_3B0[arg0].fld06++;
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_9DBC(void)
{
    s16 cnt;
    s16 i;
    s16 ended;

    cnt = 0;
    ended = fn_1_1B8C(lbl_1_bss_580.timer);
    if (ended != 0) {
        lbl_1_bss_580.flag22 = 1;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_3B0[i].fld14 != 0) {
            lbl_1_bss_3B0[i].fld6A = 0;
            lbl_1_bss_3B0[i].fld6C = 0;
            lbl_1_bss_3B0[i].act = 2;
            lbl_1_bss_580.flag22 = 1;
            lbl_1_bss_580.winner = (i ^ 1) | (i * 2);
        }
        if (lbl_1_bss_580.flag22 != 0) {
            lbl_1_bss_3B0[i].fld28 = 1;
            if (lbl_1_bss_3B0[i].act != 2) {
                if (lbl_1_bss_3B0[i].act == 0 && lbl_1_bss_3B0[i].state == 0) {
                    cnt++;
                }
            }
            else {
                cnt++;
            }
        }
    }
    if (cnt >= 2) {
        lbl_1_bss_580.flag20 = 1;
        if ((lbl_1_bss_3B0[0].fld14 != 0 && lbl_1_bss_3B0[1].fld14 != 0)
            || (lbl_1_bss_3B0[0].fld14 == 0 && lbl_1_bss_3B0[1].fld14 == 0)) {
            lbl_1_bss_580.winner = 0;
        }
    }
}

static s32 fn_1_9FF4(s16 arg0, s16 arg1)
{
    s32 ret;

    ret = 0;
    switch (lbl_1_bss_3B0[arg0].mode) {
        case 0:
            lbl_1_bss_15F4->pl[arg0].btnDown |= 0x100;
            lbl_1_bss_3B0[arg0].mode++;
        case 1:
            if (lbl_1_bss_3B0[arg0].state == 1) {
                lbl_1_bss_15F4->pl[arg0].btn |= 0x100;
                if (lbl_1_bss_3B0[arg0].cnt >= arg1) {
                    lbl_1_bss_3B0[arg0].mode++;
                }
            }
            else {
                lbl_1_bss_3B0[arg0].mode = 0;
            }
            break;
        case 2:
            if (lbl_1_bss_3B0[arg0].state != 2) {
                lbl_1_bss_3B0[arg0].mode++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_A18C(void)
{
    s16 ret;
    s32 cnt;
    s32 cnt2;
    f32 spd;

    ret = 0;
    cnt = 0;
    switch (lbl_1_bss_580.phase) {
        case 0:
            lbl_1_bss_15F4->pl[0].btn = 0;
            lbl_1_bss_15F4->pl[0].btnDown = 0;
            fn_1_36A4(0xA);
            lbl_1_bss_3B0[0].mode = 0;
            lbl_1_bss_3B0[1].mode = 0;
            lbl_1_bss_580.phase6 = 0;
            lbl_1_bss_580.phase++;
            break;
        case 1:
            if (lbl_1_bss_580.phase6++ >= 0x5A) {
                lbl_1_bss_580.phase6 = 0;
                lbl_1_bss_580.phase++;
            }
            break;
        case 2:
            fn_1_9FF4(0, 0xB4);
            lbl_1_bss_580.phase6++;
            spd = 50.0f;
            fn_1_18B0(&lbl_1_bss_14[0].zoom, spd, lbl_1_data_288[0].zoom, lbl_1_data_288[2].zoom);
            if (fn_1_18B0(&lbl_1_bss_14[1].zoom, spd, lbl_1_data_288[1].zoom, lbl_1_data_288[2].zoom) == 0) {
                lbl_1_bss_580.phase++;
            }
            break;
        case 3:
            fn_1_9FF4(0, 0xB4);
            if (lbl_1_bss_580.phase6++ >= 0x78) {
                lbl_1_bss_580.phase6 = 0;
                lbl_1_bss_580.phase++;
            }
            break;
        case 4:
            if (lbl_1_bss_580.phase6++ <= 0xB) {
                fn_1_9FF4(0, 0xB4);
            }
            else {
                cnt = 1;
            }
            cnt2 = fn_1_9FF4(1, 0);
            if ((s16)(cnt + cnt2) >= 2) {
                lbl_1_bss_580.phase6 = 0;
                lbl_1_bss_580.phase++;
            }
            break;
        case 5:
            if (lbl_1_bss_580.phase6++ >= 0x28) {
                lbl_1_bss_580.phase6 = 0;
                lbl_1_bss_580.phase++;
            }
            break;
        case 6:
            fn_1_35AC();
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_A898(void)
{
    HU3DMODEL *mdl;
    M549Anim *anim;
    s32 ret;
    s32 busy;
    f32 spd;

    mdl = &Hu3DData[MDL((lbl_1_bss_580.winner & 1) + 0x44).modelId];
    anim = &lbl_1_bss_15F4->anim[lbl_1_bss_580.winner & 1];
    ret = 0;
    busy = 0;
    switch (lbl_1_bss_580.phase) {
        case 0:
            if (lbl_1_bss_580.phase6++ >= 0x1E) {
                lbl_1_bss_580.phase6 = 0;
                if (lbl_1_bss_580.winner != 0) {
                    lbl_1_bss_580.fld08 = lbl_1_bss_0.pl[lbl_1_bss_580.winner & 1]->actor->rotY;
                    if (lbl_1_bss_580.fld08 <= 1.0f && lbl_1_bss_580.fld08 >= -1.0f) {
                        lbl_1_bss_580.phase = 2;
                        break;
                    }
                    anim->shiftState = 1;
                    anim->shiftMot = 1;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 4.0f;
                    anim->shiftAttr = 0x40000001;
                    anim->attrReset = 0;
                }
                lbl_1_bss_580.phase++;
            }
            break;
        case 1:
            if (lbl_1_bss_580.winner != 0) {
                busy = fn_1_18B0(&mdl->rot.y, 30.0f, 0.0f, lbl_1_bss_580.fld08);
                if ((s16)busy == 0) {
                    anim->shiftState = 1;
                    anim->shiftMot = 0;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 8.0f;
                    anim->shiftAttr = 0x40000001;
                    anim->attrReset = 0;
                    lbl_1_bss_580.phase++;
                }
            }
            else {
                lbl_1_bss_580.phase++;
            }
            break;
        case 2:
            if (lbl_1_bss_580.winner != 0) {
                spd = 30.0f;
                busy += fn_1_18B0(&lbl_1_bss_14[0].target.x, spd, lbl_1_data_288[2].target.x, mdl->pos.x);
                busy += fn_1_18B0(&lbl_1_bss_14[0].target.y, spd, lbl_1_data_288[2].target.y, 70.0f + mdl->pos.y);
                busy += fn_1_18B0(&lbl_1_bss_14[0].target.z, spd, lbl_1_data_288[2].target.z, mdl->pos.z);
                busy += fn_1_18B0(&lbl_1_bss_14[0].zoom, spd, lbl_1_data_288[2].zoom, 500.0f);
                busy += fn_1_18B0(&lbl_1_bss_14[1].target.x, spd, lbl_1_data_288[2].target.x, mdl->pos.x);
                busy += fn_1_18B0(&lbl_1_bss_14[1].target.y, spd, lbl_1_data_288[2].target.y, 70.0f + mdl->pos.y);
                busy += fn_1_18B0(&lbl_1_bss_14[1].target.z, spd, lbl_1_data_288[2].target.z, mdl->pos.z);
                busy += fn_1_18B0(&lbl_1_bss_14[1].zoom, spd, lbl_1_data_288[2].zoom, 500.0f);
            }
            if ((s16)busy == 0) {
                lbl_1_bss_580.phase++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

int fn_1_AD78(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 unused;

    unused = 0;
    // NONMATCHING: harmless - the original's switch tree compares 0 first (case values unknown); same behaviour
    switch (b->type) {
        case 0:
            lbl_1_bss_3B0[b->paramB].fld7A++;
            break;
        case 6:
            break;
        default:
            break;
    }
    return 0;
}

void fn_1_ADC8(MGACTOR *actor, int param)
{
    s32 val;

    val = actor->param;
}

void fn_1_ADDC(void)
{
    s16 unused0;
    s16 unused1;
    s16 unused2;
    s16 unused3;
    s16 unused4;
    f32 hitRad;
    Vec hit;
    Vec mid;
    s16 i;
    s16 j;
    s16 diff;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 len;
    f32 ang;

    hitRad = 45.0f;
    unused0 = 0;
    unused1 = 0;
    unused2 = 0;
    unused3 = 0;
    unused4 = 0;
    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_158[i].state != 0 && lbl_1_bss_158[i].fld0A == 0) {
            for (j = 0; j < 10; j++) {
                if (lbl_1_bss_158[j].state != 0 && lbl_1_bss_158[j].fld0A == 0 && i != j) {
                    dx = lbl_1_bss_158[j].pos.x - lbl_1_bss_158[i].pos.x;
                    dz = lbl_1_bss_158[j].pos.z - lbl_1_bss_158[i].pos.z;
                    dist = sqrt(dx * dx + dz * dz);
                    if (dist <= lbl_1_bss_158[i].fld14 + lbl_1_bss_158[j].fld14) {
                        lbl_1_bss_158[i].fld0A = 1;
                        lbl_1_bss_158[j].fld0A = 1;
                        mid.x = dx * 0.5f + lbl_1_bss_158[i].pos.x;
                        mid.y = 0.0f;
                        mid.z = dz * 0.5f + lbl_1_bss_158[i].pos.z;
                        diff = lbl_1_bss_158[i].pow - lbl_1_bss_158[j].pow;
                        diff = (diff > 0) ? diff : diff * -1;
                        hit = mid;
                        fn_1_9324(&hit, diff);
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        dx = -lbl_1_bss_3B0[i].pos.x;
        dz = -lbl_1_bss_3B0[i].pos.z;
        dist = sqrt(dx * dx + dz * dz);
        if (dist > lbl_1_data_498 && lbl_1_bss_3B0[i].fld14 == 0) {
            lbl_1_bss_3B0[i].vel.x = lbl_1_bss_3B0[i].pos.x;
            lbl_1_bss_3B0[i].vel.z = lbl_1_bss_3B0[i].pos.z;
            len = sqrt(lbl_1_bss_3B0[i].vel.x * lbl_1_bss_3B0[i].vel.x + lbl_1_bss_3B0[i].vel.z * lbl_1_bss_3B0[i].vel.z);
            lbl_1_bss_3B0[i].vel.x = 10.0f * (lbl_1_bss_3B0[i].vel.x / len);
            lbl_1_bss_3B0[i].vel.z = 10.0f * (lbl_1_bss_3B0[i].vel.z / len);
            lbl_1_bss_3B0[i].fld14 = 1;
        }
        if (lbl_1_bss_580.flag22 == 0) {
            for (j = 0; j < 10; j++) {
                if (lbl_1_bss_158[j].state != 0 && lbl_1_bss_158[j].fld0A == 0 && i != lbl_1_bss_158[j].plNo) {
                    dx = lbl_1_bss_158[j].pos.x - lbl_1_bss_3B0[i].pos.x;
                    dz = lbl_1_bss_158[j].pos.z - lbl_1_bss_3B0[i].pos.z;
                    dist = sqrt(dx * dx + dz * dz);
                    if (dist <= 45.0f + lbl_1_bss_158[j].fld14) {
                        lbl_1_bss_158[j].fld0A = 1;
                        if (lbl_1_bss_3B0[i].fld6A == 0 && lbl_1_bss_3B0[i].fld6C == 0) {
                            lbl_1_bss_3B0[i].ang = lbl_1_bss_158[j].ang;
                            lbl_1_bss_3B0[i].pow = lbl_1_bss_158[j].pow;
                            lbl_1_bss_3B0[i].fld6A = 1;
                        }
                    }
                }
            }
            if (lbl_1_bss_3B0[i].fld6A == 0 && lbl_1_bss_3B0[i].fld6C == 0) {
                for (j = 0; j < 10; j++) {
                    if (lbl_1_bss_18[j].state != 0) {
                        dx = lbl_1_bss_18[j].pos.x - lbl_1_bss_3B0[i].pos.x;
                        dz = lbl_1_bss_18[j].pos.z - lbl_1_bss_3B0[i].pos.z;
                        dist = sqrt(dx * dx + dz * dz);
                        if (dist <= lbl_1_bss_18[j].fld0C) {
                            ang = 180.0 * (acos(dx / (0.1f + dist)) / 3.141592653589793);
                            if ((f32)-(180.0 * (asin(dz / (0.1f + dist)) / 3.141592653589793)) < 0.0f) {
                                ang = 360.0f - ang;
                            }
                            lbl_1_bss_3B0[i].ang = ang - 90.0f;
                            lbl_1_bss_3B0[i].pow = lbl_1_bss_18[j].pow;
                            lbl_1_bss_3B0[i].fld6C = 1;
                        }
                    }
                }
            }
        }
    }
}

void fn_1_BF34(s16 arg0)
{
    f32 chaseSpd[4] = { 6.2222223f, 7.0f, 8.0f, 10.0f };
    s16 tblC8[4] = { 10, 8, 5, 1 };
    s16 tblCA[4] = { 5, 7, 8, 10 };
    s16 tblCC[4] = { 20, 30, 70, 100 };
    s16 tblCE[4] = { 20, 10, 3, 0 };
    s16 tblD0[4] = { 0, 10, 40, 60 };
    s16 tblD2[4] = { 20, 50, 80, 100 };
    s16 tblD4[4] = { 20, 5, 0, 0 };

    if (lbl_1_bss_15F4->pl[arg0].dif != 0) {
        lbl_1_bss_3B0[arg0].active = 1;
        lbl_1_bss_3B0[arg0].dif = lbl_1_bss_15F4->pl[arg0].dif - 1;
        lbl_1_bss_3B0[arg0].fldC4 = chaseSpd[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldA4 = chaseSpd[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldA0 = 10.0f;
        lbl_1_bss_3B0[arg0].fldC8 = tblC8[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldCA = tblCA[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldCC = tblCC[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldCE = tblCE[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldD0 = tblD0[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldD2 = tblD2[lbl_1_bss_3B0[arg0].dif];
        lbl_1_bss_3B0[arg0].fldD4 = tblD4[lbl_1_bss_3B0[arg0].dif];
        fn_1_C418(arg0);
    }
}

s32 fn_1_C360(s16 arg0)
{
    s16 unused;
    s32 ret;

    unused = 0;
    ret = 0;
    lbl_1_bss_3B0[arg0].stkX = 0;
    lbl_1_bss_3B0[arg0].stkY = 0;
    lbl_1_bss_3B0[arg0].btnDown = 0;
    lbl_1_bss_3B0[arg0].btn = 0;
    fn_1_FDB0(arg0);
    return ret;
}

static s32 fn_1_C418(s16 arg0)
{
    s32 ret = 0;
    s16 chased = 0;

    if (lbl_1_bss_3B0[arg0].fld6A == 0 && lbl_1_bss_3B0[arg0].fld6C == 0) {
        switch (lbl_1_bss_3B0[arg0].sub7C) {
            case 0:
                MgPlayerComStkOn(lbl_1_bss_0.pl[arg0]);
                lbl_1_bss_3B0[arg0].sub7C++;
                break;
            case 1:
                if (lbl_1_bss_3B0[arg0].fld28 == 0) {
                    lbl_1_bss_3B0[arg0].fldA4 = lbl_1_bss_3B0[arg0].fldC4 * lbl_1_data_484[lbl_1_bss_3B0[arg0].level];
                    chased = MgPlayerVecChase(lbl_1_bss_0.pl[arg0], &lbl_1_bss_3B0[arg0].tgt, lbl_1_bss_3B0[arg0].fldA4, lbl_1_bss_3B0[arg0].fldA0);
                    if (chased != 0) {
                        ret = 1;
                    }
                }
                break;
            case 2:
                MgPlayerComStkOff(lbl_1_bss_0.pl[arg0]);
                lbl_1_bss_3B0[arg0].sub7C = 0;
                ret = 1;
                break;
        }
    }
    return ret;
}

static void fn_1_C64C(s16 arg0)
{
    Vec tgt;
    Vec dir;
    f32 len;

    tgt.x = (lbl_1_bss_3B0[arg0 ^ 1].stkScX / 5.6f) * lbl_1_bss_3B0[arg0].fldC0;
    tgt.z = -((lbl_1_bss_3B0[arg0 ^ 1].stkScY / 5.6f) * lbl_1_bss_3B0[arg0].fldC0);
    tgt.x += lbl_1_bss_3B0[arg0 ^ 1].pos.x;
    tgt.z += lbl_1_bss_3B0[arg0 ^ 1].pos.z;
    dir.x = tgt.x - lbl_1_bss_3B0[arg0].pos.x;
    dir.z = tgt.z - lbl_1_bss_3B0[arg0].pos.z;
    len = sqrt(dir.x * dir.x + dir.z * dir.z);
    if (len != 0.0f) {
        dir.x = lbl_1_bss_3B0[arg0].pos.x + 20.0f * (dir.x / len);
        dir.z = lbl_1_bss_3B0[arg0].pos.z + 20.0f * (dir.z / len);
    }
    else {
        dir.x = lbl_1_bss_3B0[arg0].pos.x;
        dir.z = lbl_1_bss_3B0[arg0].pos.z;
    }
    lbl_1_bss_3B0[arg0].tgt.x = dir.x;
    lbl_1_bss_3B0[arg0].tgt.y = lbl_1_bss_3B0[arg0].pos.y;
    lbl_1_bss_3B0[arg0].tgt.z = dir.z;
}

static void fn_1_CA38(s16 arg0, s16 arg1)
{
    Vec tgt;
    f32 len;
    s16 i;

    tgt.x = lbl_1_bss_158[arg1].pos.x;
    tgt.z = lbl_1_bss_158[arg1].pos.z;
    for (i = 0; i < 5; i++) {
        tgt.x += lbl_1_bss_158[arg1].velX;
        tgt.z += lbl_1_bss_158[arg1].velZ;
    }
    tgt.x = tgt.x - lbl_1_bss_3B0[arg0].pos.x;
    tgt.z = tgt.z - lbl_1_bss_3B0[arg0].pos.z;
    len = sqrt(tgt.x * tgt.x + tgt.z * tgt.z);
    if (len != 0.0f) {
        tgt.x = lbl_1_bss_3B0[arg0].pos.x + 20.0f * (tgt.x / len);
        tgt.z = lbl_1_bss_3B0[arg0].pos.z + 20.0f * (tgt.z / len);
    }
    else {
        tgt.x = lbl_1_bss_3B0[arg0].pos.x;
        tgt.z = lbl_1_bss_3B0[arg0].pos.z;
    }
    lbl_1_bss_3B0[arg0].tgt.x = tgt.x;
    lbl_1_bss_3B0[arg0].tgt.y = lbl_1_bss_3B0[arg0].pos.y;
    lbl_1_bss_3B0[arg0].tgt.z = tgt.z;
}

static s32 fn_1_CDD8(s16 arg0)
{
    Vec tgt;
    f32 ang;
    f32 rad;
    f32 distSq;
    s32 ret = 0;

    tgt = lbl_1_bss_3B0[arg0].pos;
    do {
        ang = frandmod(0x168);
        rad = frandmod(0x18B);
        tgt.x = rad * cos(3.141592653589793 * ang / 180.0);
        tgt.z = rad * sin(3.141592653589793 * ang / 180.0);
        distSq = tgt.x * tgt.x + tgt.z * tgt.z;
        rad = sqrt(distSq);
    } while (!(rad < lbl_1_data_498));
    lbl_1_bss_3B0[arg0].tgt = tgt;
    ret = 1;
    return ret;
}

s16 fn_1_D0C4(s16 arg0, s16 arg1)
{
    s16 thresh;
    s16 ret;

    thresh = arg1;
    ret = 0;
    switch (lbl_1_bss_3B0[arg0].fldA8) {
        case 0:
            lbl_1_bss_3B0[arg0].btnDown |= 0x100;
            lbl_1_bss_3B0[arg0].fldAA = 0;
            lbl_1_bss_3B0[arg0].fldA8++;
        case 1:
            if (lbl_1_bss_3B0[arg0].state == 1) {
                lbl_1_bss_3B0[arg0].btn |= 0x100;
                if (lbl_1_bss_3B0[arg0].cnt >= thresh) {
                    fn_1_C64C(arg0);
                    lbl_1_bss_3B0[arg0].tgt2 = lbl_1_bss_3B0[arg0].tgt;
                    lbl_1_bss_3B0[arg0].fld82 = lbl_1_bss_3B0[arg0].fld80;
                    lbl_1_bss_3B0[arg0].fldA8++;
                }
            }
            else {
                lbl_1_bss_3B0[arg0].fldA8 = 0;
            }
            break;
        case 2:
            lbl_1_bss_3B0[arg0].fld80 = 0;
            fn_1_C418(arg0);
            if (lbl_1_bss_3B0[arg0].fldAA++ >= 5) {
                lbl_1_bss_3B0[arg0].tgt = lbl_1_bss_3B0[arg0].tgt2;
                lbl_1_bss_3B0[arg0].fld80 = lbl_1_bss_3B0[arg0].fld82;
                lbl_1_bss_3B0[arg0].fldA8++;
            }
            else {
                lbl_1_bss_3B0[arg0].btn |= 0x100;
            }
            break;
        case 3:
            if (lbl_1_bss_3B0[arg0].state != 2) {
                lbl_1_bss_3B0[arg0].fldA8 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_D9E0(s16 arg0)
{
    s16 ret;

    ret = 0;
    switch (lbl_1_bss_3B0[arg0].fldA8) {
        case 0:
            lbl_1_bss_3B0[arg0].btnDown |= 0x100;
            lbl_1_bss_3B0[arg0].fldAA = 0;
            lbl_1_bss_3B0[arg0].fldA8++;
        case 1:
            if (lbl_1_bss_3B0[arg0].state == 1) {
                lbl_1_bss_3B0[arg0].btn |= 0x100;
                fn_1_C64C(arg0);
                fn_1_C418(arg0);
                lbl_1_bss_3B0[arg0].fldA8++;
            }
            else {
                lbl_1_bss_3B0[arg0].btnDown |= 0x100;
            }
            break;
        case 2:
            if (lbl_1_bss_3B0[arg0].state != 2) {
                lbl_1_bss_3B0[arg0].fldA8 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_E160(s16 arg0, s16 arg1)
{
    s32 ret;

    ret = 0;
    switch (lbl_1_bss_3B0[arg0].fldA8) {
        case 0:
            lbl_1_bss_3B0[arg0].btnDown |= 0x100;
            lbl_1_bss_3B0[arg0].fldAA = 0;
            lbl_1_bss_3B0[arg0].fldA8++;
        case 1:
            if (lbl_1_bss_3B0[arg0].state == 1) {
                lbl_1_bss_3B0[arg0].btn |= 0x100;
                fn_1_CA38(arg0, arg1);
                fn_1_C418(arg0);
                lbl_1_bss_3B0[arg0].fldA8++;
            }
            else {
                lbl_1_bss_3B0[arg0].btnDown |= 0x100;
            }
            break;
        case 2:
            if (lbl_1_bss_3B0[arg0].state != 2) {
                lbl_1_bss_3B0[arg0].fldA8 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

// NONMATCHING: harmless - original emits beq-over-b for this test (branch layout only); logic identical
static void fn_1_E880(s16 arg0)
{
    if (lbl_1_bss_3B0[arg0].fldAC == 0) {
        if (lbl_1_bss_3B0[arg0].state == 1) {
            lbl_1_bss_3B0[arg0].btn |= 0x100;
        }
        else {
            lbl_1_bss_3B0[arg0].btnDown |= 0x100;
        }
    }
}

s16 fn_1_E90C(s16 arg0, s16 arg1)
{
    Vec a;
    Vec b;
    s16 ret = 0;
    f32 ang;
    f32 ang2;
    f32 dist;
    f32 distB;

    a.x = lbl_1_bss_158[arg1].pos.x - lbl_1_bss_3B0[arg0].pos.x;
    a.z = lbl_1_bss_158[arg1].pos.z - lbl_1_bss_3B0[arg0].pos.z;
    dist = sqrt(a.x * a.x + a.z * a.z);
    if (dist >= 130.0f) {
        ang = lbl_1_bss_3B0[arg0].fldBC;
        a.x = lbl_1_bss_3B0[arg0].pos.x + 200.0 * sin(3.141592653589793 * ang / 180.0);
        a.z = lbl_1_bss_3B0[arg0].pos.z + 200.0 * cos(3.141592653589793 * ang / 180.0);
        dist = sqrt(a.x * a.x + a.z * a.z);
        ang2 = 180.0f + lbl_1_bss_3B0[arg0].fldBC;
        b.x = lbl_1_bss_3B0[arg0].pos.x + 200.0 * sin(3.141592653589793 * ang2 / 180.0);
        b.z = lbl_1_bss_3B0[arg0].pos.z + 200.0 * cos(3.141592653589793 * ang2 / 180.0);
        distB = sqrt(b.x * b.x + b.z * b.z);
        if (distB < lbl_1_data_498) {
            lbl_1_bss_3B0[arg0].tgt.x = b.x;
            lbl_1_bss_3B0[arg0].tgt.z = b.z;
            ret = 1;
        }
        else if (dist <lbl_1_data_498) {
            lbl_1_bss_3B0[arg0].tgt.x = a.x;
            lbl_1_bss_3B0[arg0].tgt.z = a.z;
            ret = 1;
        }
        else {
            ret = -1;
        }
    }
    else {
        ret = -1;
    }
    return ret;
}

static void fn_1_F0C8(s16 arg0)
{
    Vec d;
    s16 other;

    other = arg0 ^ 1;
    d.x = lbl_1_bss_3B0[other].pos.x - lbl_1_bss_3B0[arg0].pos.x;
    d.z = lbl_1_bss_3B0[other].pos.z - lbl_1_bss_3B0[arg0].pos.z;
    lbl_1_bss_3B0[arg0].fldB4 = sqrt(d.x * d.x + d.z * d.z);
    d.x = lbl_1_bss_3B0[arg0].pos.x;
    d.z = lbl_1_bss_3B0[arg0].pos.z;
    lbl_1_bss_3B0[arg0].fldB8 = sqrt(d.x * d.x + d.z * d.z);
}

// VARS OK: original computes (p0.x + dx*t2) early into a float register temp, ours at its use; same value, only float register allocation differs (f31/f30 vs f26/f25)
s16 fn_1_F4A0(s16 arg0, s16 arg1)
{
    Vec lo;
    Vec hi;
    f32 unusedX;
    f32 unusedZ;
    Vec p0;
    Vec p1;
    Vec proj;
    s16 ret;
    f32 speed;
    f32 t;
    f32 t2;
    f32 dx;
    f32 dz;
    f32 len2;
    f32 ex;
    f32 ez;
    f32 dist;
    f32 ang;

    ret = 0;
    p0 = lbl_1_bss_158[arg1].pos;
    speed = sqrt(lbl_1_bss_158[arg1].velX * lbl_1_bss_158[arg1].velX + lbl_1_bss_158[arg1].velZ * lbl_1_bss_158[arg1].velZ);
    if (speed != 0.0f) {
        p1.x = p0.x + (1190.0f / speed) * lbl_1_bss_158[arg1].velX;
        p1.z = p0.z + (1190.0f / speed) * lbl_1_bss_158[arg1].velZ;
    }
    else {
        p1.x = p0.x;
        p1.z = p0.z;
    }
    if (p0.x > p1.x) {
        hi.x = p0.x;
        unusedX = lo.x = p1.x;
    }
    else {
        hi.x = p1.x;
        unusedX = lo.x = p0.x;
    }
    if (p0.z > p1.z) {
        hi.z = p0.z;
        unusedZ = lo.z = p1.z;
    }
    else {
        hi.z = p1.z;
        unusedZ = lo.z = p0.z;
    }
    hi.x = hi.x + (45.0f + lbl_1_bss_158[arg1].fld14);
    lo.x = lo.x - (45.0f + lbl_1_bss_158[arg1].fld14);
    hi.z = hi.z + (45.0f + lbl_1_bss_158[arg1].fld14);
    lo.z = lo.z - (45.0f + lbl_1_bss_158[arg1].fld14);
    if (lbl_1_bss_3B0[arg0].pos.x <= hi.x && lbl_1_bss_3B0[arg0].pos.x >= lo.x && lbl_1_bss_3B0[arg0].pos.z <= hi.z
        && lbl_1_bss_3B0[arg0].pos.z >= lo.z) {
        dx = p0.x - p1.x;
        dz = p0.z - p1.z;
        len2 = dx * dx + dz * dz;
        t = -1.0f * (dx * (p0.x - lbl_1_bss_3B0[arg0].pos.x) + dz * (p0.z - lbl_1_bss_3B0[arg0].pos.z));
        if (len2 != 0.0f) {
            t2 = t / len2;
        }
        else {
            t2 = 0.0f;
        }
        proj.z = p0.z + dz * t2;
        ex = lbl_1_bss_3B0[arg0].pos.x - (p0.x + dx * t2);
        ez = lbl_1_bss_3B0[arg0].pos.z - proj.z;
        dist = sqrt(ex * ex + ez * ez);
        if (dist < 45.0f + lbl_1_bss_158[arg1].fld14) {
            ang = 180.0 * (acos(ex / (0.1f + dist)) / 3.141592653589793);
            if ((f32)-(180.0 * (asin(ez / (0.1f + dist)) / 3.141592653589793)) <= 0.0f) {
                ang = 360.0f - ang;
            }
            lbl_1_bss_3B0[arg0].fldBC = ang - 90.0f;
            ret = 1;
        }
    }
    return ret;
}

// NONMATCHING: harmless - fn_1_E880 inlined here; only the beq-over-b branch layout of its fldAC test differs
s32 fn_1_FDB0(s16 arg0)
{
    s32 ret = 0;
    s16 res = 0;
    s16 other;
    s16 i;
    s16 v;
    s16 t;

    other = arg0 ^ 1;
    fn_1_F0C8(arg0);
    if (lbl_1_bss_3B0[arg0].sub == 0) {
        for (i = 0; i < 10; i++) {
            if (lbl_1_bss_158[i].state != 0 && (arg0 ^ 1) == lbl_1_bss_158[i].plNo && (res = fn_1_F4A0(arg0, i)) != 0
                && lbl_1_bss_3B0[arg0].fldCC > (v = frandmod(0x64)) && (res = fn_1_E90C(arg0, i)) == 1) {
                lbl_1_bss_3B0[arg0].fld80 = 1;
                lbl_1_bss_3B0[arg0].fld84 = 0;
            }
        }
    }
    switch (lbl_1_bss_3B0[arg0].fldB2) {
        case 0:
            if (lbl_1_bss_3B0[arg0].sub == 0) {
                lbl_1_bss_3B0[arg0].fld7A = 0;
                if (lbl_1_bss_3B0[arg0].fldB4 <= 120.0f) {
                    v = frandmod(2);
                    if (v != 0) {
                        if (lbl_1_bss_3B0[other].sub == 1) {
                            lbl_1_bss_3B0[arg0].fldB0 = 0x1E;
                            lbl_1_bss_3B0[arg0].fld80 = 0;
                            lbl_1_bss_3B0[arg0].fldB2 = 7;
                        }
                        else {
                            lbl_1_bss_3B0[arg0].fld80 = 0;
                            lbl_1_bss_3B0[arg0].fldB2 = 5;
                        }
                    }
                }
                else if (lbl_1_bss_3B0[arg0].fldD2 > (v = frandmod(0x64)) && lbl_1_bss_3B0[arg0].fldB8 >= 400.0f) {
                    lbl_1_bss_3B0[arg0].fld80 = 1;
                    lbl_1_bss_3B0[arg0].fld78 = 0;
                    lbl_1_bss_3B0[arg0].tgt.x = 0.0f;
                    lbl_1_bss_3B0[arg0].tgt.z = 0.0f;
                    lbl_1_bss_3B0[arg0].fldB2 = 8;
                }
                else if ((v = frandmod(2)) != 0) {
                    if (lbl_1_bss_3B0[arg0].fldCA > (v = frandmod(0x64))) {
                        t = 0x79 - lbl_1_bss_3B0[arg0].fldCE;
                        if (t > 0) {
                            v = lbl_1_bss_3B0[arg0].fldD0 + frandmod(t);
                        }
                        else {
                            v = lbl_1_bss_3B0[arg0].fldD0;
                        }
                        if (v >= 0x78) {
                            v = 0x78;
                        }
                        lbl_1_bss_3B0[arg0].fldB0 = v;
                        lbl_1_bss_3B0[arg0].fld80 = 0;
                        lbl_1_bss_3B0[arg0].fldB2 = 7;
                    }
                    else {
                        goto randTarget;
                    }
                }
                else if (lbl_1_bss_3B0[arg0].fldCA > (v = frandmod(0x64))) {
                    t = 0x79 - lbl_1_bss_3B0[arg0].fldCE;
                    if (t > 0) {
                        v = lbl_1_bss_3B0[arg0].fldD0 + frandmod(t);
                    }
                    else {
                        v = lbl_1_bss_3B0[arg0].fldD0;
                    }
                    if (v >= 0x78) {
                        v = 0x78;
                    }
                    lbl_1_bss_3B0[arg0].fldB0 = v;
                    fn_1_CDD8(arg0);
                    lbl_1_bss_3B0[arg0].fld80 = 1;
                    lbl_1_bss_3B0[arg0].fld84 = 0;
                    lbl_1_bss_3B0[arg0].fldB2 = 0xA;
                }
                else {
randTarget:
                    if (lbl_1_bss_3B0[arg0].fldC8 > (v = frandmod(0x64))) {
                        fn_1_CDD8(arg0);
                        lbl_1_bss_3B0[arg0].fld80 = 1;
                        lbl_1_bss_3B0[arg0].fld84 = 0;
                        lbl_1_bss_3B0[arg0].fldB2 = 6;
                    }
                    else if (lbl_1_bss_3B0[arg0].fldD4 > (v = frandmod(0x64))) {
                        lbl_1_bss_3B0[arg0].fldB2 = 8;
                    }
                }
            }
            break;
        case 5:
            lbl_1_bss_3B0[arg0].fldC0 = 0.0f;
            if ((res = fn_1_D9E0(arg0)) != 0) {
                lbl_1_bss_3B0[arg0].fldB2 = 0;
            }
            break;
        case 6:
            if (lbl_1_bss_3B0[arg0].fld84 != 0 || lbl_1_bss_3B0[arg0].fld6A != 0 || lbl_1_bss_3B0[arg0].fld6C != 0
                || lbl_1_bss_3B0[arg0].fld7A > 0x3C) {
                lbl_1_bss_3B0[arg0].fld80 = 0;
                lbl_1_bss_3B0[arg0].fldB2 = 0;
            }
            break;
        case 7:
            if (lbl_1_bss_3B0[arg0].fldB4 <= 150.0f) {
                lbl_1_bss_3B0[arg0].fldC0 = 0.0f;
                lbl_1_bss_3B0[arg0].fldB0 = 0;
            }
            else if (lbl_1_bss_3B0[arg0].fldB8 >= 500.0f) {
                lbl_1_bss_3B0[arg0].fldC0 = 20.0f;
                lbl_1_bss_3B0[arg0].fldB0 = 0;
            }
            else {
                lbl_1_bss_3B0[arg0].fldC0 = 20.0f;
            }
            if ((res = fn_1_D0C4(arg0, lbl_1_bss_3B0[arg0].fldB0)) != 0) {
                lbl_1_bss_3B0[arg0].fldB2 = 0;
            }
            break;
        case 8:
            if (lbl_1_bss_3B0[arg0].fld78++ > 0x28) {
                lbl_1_bss_3B0[arg0].fld78 = 0;
                lbl_1_bss_3B0[arg0].fldB2 = 0;
            }
            break;
        case 9:
            if (lbl_1_bss_3B0[arg0].fld84 != 0 || lbl_1_bss_3B0[arg0].fld6A == 0 || lbl_1_bss_3B0[arg0].fld6C == 0) {
                lbl_1_bss_3B0[arg0].fld78 = 0;
                lbl_1_bss_3B0[arg0].fldB2 = 0;
            }
            break;
        case 10:
            if (lbl_1_bss_3B0[arg0].fldB4 <= 150.0f) {
                lbl_1_bss_3B0[arg0].fldC0 = 0.0f;
                lbl_1_bss_3B0[arg0].fldB0 = 0;
            }
            else if (lbl_1_bss_3B0[arg0].fldB8 >= 500.0f) {
                lbl_1_bss_3B0[arg0].fldC0 = 20.0f;
                lbl_1_bss_3B0[arg0].fldB0 = 0;
            }
            else {
                lbl_1_bss_3B0[arg0].fldC0 = 20.0f;
            }
            if ((res = fn_1_D0C4(arg0, lbl_1_bss_3B0[arg0].fldB0)) != 0) {
                lbl_1_bss_3B0[arg0].fld80 = 0;
                lbl_1_bss_3B0[arg0].fldB2 = 0;
            }
            break;
    }
    if (lbl_1_bss_3B0[arg0].fld80 != 0) {
        lbl_1_bss_3B0[arg0].fld84 = fn_1_C418(arg0);
    }
    if (lbl_1_bss_3B0[arg0].fldAE != 0) {
        fn_1_E880(arg0);
    }
    return ret;
}

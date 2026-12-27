#define HU_ORIG_CharModelVoicePanSet
// The original unit has no weak sqrtf statics, so keep math.h (inline sqrtf) out.
#define _MATH_H

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/frand.h"
#include "string.h"

#include "REL/m570Dll.h"

typedef struct M570MotionParam_s {
    f32 unk0;  // 0x00 (shift end time)
    u32 unk4;  // 0x04 (attr)
    s32 unk8;  // 0x08 (loop flag)
} M570MotionParam;

typedef Vec M570Pos;

// Work of one of the 0x28 spectator models (size 0x14)
typedef struct M570ItemWork_s {
    s16 unk0;      // 0x00 (index)
    OMOBJ *obj;    // 0x04
    s32 unk8;      // 0x08 (delay)
    s32 unkC;      // 0x0C (loop count)
    s32 unk10;     // 0x10 (state)
} M570ItemWork;

void fn_1_4440(M570PlayerWork *work, s16 motNo);
void fn_1_457C(OMOBJ *obj);
void fn_1_45E4(OMOBJ *obj);
void fn_1_4AC8(M570PlayerWork *work);
void fn_1_4BB0(M570PlayerWork *work);
void fn_1_4CC8(M570PlayerWork *work);
void fn_1_558C(OMOBJ *obj);
void fn_1_58EC(OMOBJ *obj);

unsigned int lbl_1_data_350[0xB] = {
    0x8C0000,
    0x8C0001,
    0x8C0002,
    0x8700CA,
    0x8C0083,
    0x8700BF,
    0x8C000F,
    0x8C0051,
    0x8C0006,
    0x8C0007,
    0,
};

M570MotionParam lbl_1_data_37C[0xA] = {
    { 10.0f, 0x40000001, 0 },
    { 10.0f, 0x40000001, 0 },
    { 10.0f, 0x40000001, 0 },
    { 10.0f, 0x40000001, 1 },
    { 10.0f, 0x40000001, 1 },
    { 10.0f, 0x40000001, 1 },
    { 10.0f, 0, 0 },
    { 10.0f, 0x40000001, 0 },
    { 10.0f, 0, 0 },
    { 10.0f, 0, 0 },
};

M570Pos lbl_1_data_3F4[4] = {
    { 0.0f, 90.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
};

M570Pos lbl_1_data_424[4] = {
    { -300.0f, 0.0f, 50.0f },
    { 220.0f, 0.0f, -100.0f },
    { 280.0f, 0.0f, 50.0f },
    { 340.0f, 0.0f, 200.0f },
};

M570Pos lbl_1_data_454[4] = {
    { -200.0f, 0.0f, 50.0f },
    { 150.0f, 0.0f, -100.0f },
    { 175.0f, 0.0f, 50.0f },
    { 200.0f, 0.0f, 200.0f },
};

M570Pos lbl_1_data_484[4] = {
    { 0.0f, 0.0f, 300.0f },
    { -200.0f, 0.0f, 300.0f },
    { 0.0f, 0.0f, 300.0f },
    { 200.0f, 0.0f, 300.0f },
};

s32 lbl_1_data_4B4[3] = { 0x7D000B, 0x7D000C, 0x7D000D };

u16 lbl_1_data_4C0[4] = { 0x100, 0x200, 0x400, 0 };

M570Pos lbl_1_data_4C8[0x28] = {
    { -350.0f, -50.0f, -600.0f },
    { -250.0f, -50.0f, -600.0f },
    { -150.0f, -50.0f, -600.0f },
    { 350.0f, -50.0f, -600.0f },
    { 250.0f, -50.0f, -600.0f },
    { 150.0f, -50.0f, -600.0f },
    { -450.0f, -50.0f, -700.0f },
    { -350.0f, -50.0f, -700.0f },
    { -250.0f, -50.0f, -700.0f },
    { -150.0f, -50.0f, -700.0f },
    { 450.0f, -50.0f, -700.0f },
    { 350.0f, -50.0f, -700.0f },
    { 250.0f, -50.0f, -700.0f },
    { 150.0f, -50.0f, -700.0f },
    { -600.0f, -50.0f, -450.0f },
    { -600.0f, -50.0f, -325.0f },
    { -600.0f, -50.0f, -200.0f },
    { -600.0f, -50.0f, -75.0f },
    { -600.0f, -50.0f, 50.0f },
    { -600.0f, -50.0f, 175.0f },
    { -600.0f, -50.0f, 300.0f },
    { -600.0f, -50.0f, 425.0f },
    { -775.0f, -50.0f, -525.0f },
    { -775.0f, -50.0f, -325.0f },
    { -800.0f, -50.0f, -225.0f },
    { -925.0f, -50.0f, -350.0f },
    { -925.0f, -50.0f, -150.0f },
    { 600.0f, -50.0f, -450.0f },
    { 600.0f, -50.0f, -325.0f },
    { 600.0f, -50.0f, -200.0f },
    { 600.0f, -50.0f, -75.0f },
    { 600.0f, -50.0f, 50.0f },
    { 600.0f, -50.0f, 175.0f },
    { 600.0f, -50.0f, 300.0f },
    { 600.0f, -50.0f, 425.0f },
    { 750.0f, -50.0f, -650.0f },
    { 750.0f, -50.0f, -450.0f },
    { 750.0f, -50.0f, -175.0f },
    { 925.0f, -50.0f, -275.0f },
    { 900.0f, -50.0f, -475.0f },
};

char lbl_1_data_6D0[0xB] = "itemhook_R";

static const s32 lbl_1_rodata_128[4] = { 0x7D000F, 0x7D0010, 0x7D0011, 0x7D0012 };
static const s32 lbl_1_rodata_138[2] = { 0x7D0015, 0x7D0016 };

M570ItemWork *lbl_1_bss_110[0x28];
OMOBJ *lbl_1_bss_1B0;
M570PlayerWork *lbl_1_bss_1B4[3];
M570PlayerWork *lbl_1_bss_1C0;
M570PlayerWork *lbl_1_bss_1C4[4];

void fn_1_4210(void)
{
    OMOBJ *obj;
    M570PlayerWork *work;
    s32 i;
    s32 j;
    s32 count;
    s16 mdl;

    count = 0;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_108, i + 0x1000, 4, 0xA, -1, fn_1_457C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x54, HU_MEMNUM_OVL);
        memset(obj->data, 0, 0x54);
        work = obj->data;
        work->obj = obj;
        fn_1_3A74(work, i);
        if (work->unk6 == 0) {
            work->unk34 = 0;
            lbl_1_bss_1C0 = work;
        } else {
            work->unk34 = count + 1;
            lbl_1_bss_1B4[count++] = work;
        }
        lbl_1_bss_1C4[i] = work;
        work->pos = lbl_1_data_424[work->unk34];
        work->rot = lbl_1_data_3F4[work->unk34];
        work->unk28 = 0;
        work->unk48 = 0;
        work->unk36 = -1;
        mdl = CharModelMotListCreate(work->unk2, 2, lbl_1_data_350, obj->mtnId);
        obj->mdlId[0] = mdl;
        CharMotionSet(work->unk2, obj->mtnId[0]);
        Hu3DModelLayerSet(mdl, 2);
        Hu3DModelShadowSet(mdl);
        fn_1_4440(work, 0);
        for (j = 0; j < 3; j++) {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_4B4[j], HU_MEMNUM_OVL, HEAP_MODEL));
            obj->mdlId[j + 1] = mdl;
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        }
    }
    CharEffectLayerSet(3);
}

void fn_1_4440(M570PlayerWork *work, s16 motNo)
{
    OMOBJ *obj;
    f32 start;

    if (work->unk36 != motNo) {
        obj = work->obj;
        if (work->unk36 == 5 && motNo == 4) {
            start = 75.0f;
        } else {
            start = 0.0f;
        }
        CharMotionShiftSet(work->unk2, obj->mtnId[motNo], start, lbl_1_data_37C[motNo].unk0, lbl_1_data_37C[motNo].unk4);
        if (lbl_1_data_37C[motNo].unk8 != 0) {
            Hu3DMotionAttrSet(obj->mtnId[motNo], HU3D_MOTATTR_LOOP);
        } else {
            Hu3DMotionAttrReset(obj->mtnId[motNo], HU3D_MOTATTR_LOOP);
        }
        work->unk36 = motNo;
    }
}

void fn_1_457C(OMOBJ *obj)
{
    M570PlayerWork *work;

    work = obj->data;
    obj->objFunc = fn_1_45E4;
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

void fn_1_45E4(OMOBJ *obj)
{
    Point3d sp8;
    M570PlayerWork *work;

    work = obj->data;
    CharModelVoicePanSet(work->unk2, fn_1_17DC(&work->pos));
    switch (work->unk28) {
        case 7:
            if (fn_1_3B40(&work->pos, &work->target, &sp8, 5.0f) != 0) {
                work->unk28 = 0;
                fn_1_4440(work, 0);
            }
            break;
        case 8:
            if (fn_1_3B40(&work->pos, &work->target, &work->rot, 10.0f) != 0) {
                work->unk28 = 9;
            }
            break;
        case 9:
            work->rot.y = fn_1_3C64(work->rot.y, 0.0f, 10.0f);
            if (work->rot.y <= 0.1f) {
                fn_1_4440(work, 0);
                work->unk28 = 0;
            }
            break;
        case 1:
            fn_1_4AC8(work);
            break;
        case 2:
            if (work->unk44++ == 0xF) {
                fn_1_4BB0(work);
            }
            if (work->unk44 == 0x14) {
                fn_1_4CC8(work);
                work->unk28 = 0;
            }
            break;
        case 4:
            work->unk44++;
            if (work->unk44 == 0x14) {
                fn_1_4440(work, 4);
                work->unk44 = 0;
                work->unk28 = 0;
            }
            break;
        case 5:
            if (work->unk44 == 0) {
                omVibrate(work->unk0, 0x1E, 0xC, 0);
                fn_1_1864(&work->pos, 0x913);
            }
            if (work->unk6 == 0) {
                work->pos.x -= 3.0f;
            } else {
                work->pos.x += 3.0f;
            }
            if (work->unk44++ == 0x23) {
                work->unk48 = 1;
                fn_1_4440(work, 7);
                work->unk28 = 6;
            }
            break;
    }
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

void fn_1_4AC8(M570PlayerWork *work)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((HuPadBtnDown[work->unk4] & lbl_1_data_4C0[i]) != 0) {
            omVibrate(work->unk0, 0xC, 6, 6);
            work->unk4C = i;
            return;
        }
    }
}

s32 fn_1_4B64(M570PlayerWork *work)
{
    if (lbl_1_bss_1C0 == work) {
        return 0;
    }
    if (lbl_1_bss_1C0->unk4C == work->unk4C) {
        return 1;
    }
    return 0;
}

void fn_1_4BB0(M570PlayerWork *work)
{
    s16 mdl;
    char *hook;

    hook = CharModelItemHookGet(work->unk2, 2, 0);
    mdl = work->obj->mdlId[work->unk4C + 1];
    Hu3DModelHookSet(work->obj->mdlId[0], hook, mdl);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
}

void fn_1_4CC8(M570PlayerWork *work)
{
    Point3d sp8;
    char *hook;

    hook = CharModelItemHookGet(work->unk2, 2, 0);
    Hu3DModelObjPosGet(work->obj->mdlId[0], hook, &sp8);
    fn_1_16D4(&sp8);
}

void fn_1_4D2C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C4[i]->unk48 == 0) {
            lbl_1_bss_1C4[i]->unk28 = 1;
            lbl_1_bss_1C4[i]->unk4C = frandmod(3);
        }
    }
}

void fn_1_4DC4(void)
{
    s32 i;
    M570PlayerWork *work;

    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_1C4[i];
        work->unk28 = 7;
        work->target = lbl_1_data_454[work->unk34];
        fn_1_4440(work, 1);
    }
}

void fn_1_4EF8(void)
{
    s32 i;
    M570PlayerWork *work;

    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_1C4[i];
        if (work->unk6 == lbl_1_bss_52) {
            work->unk28 = 8;
            work->target = lbl_1_data_484[work->unk34];
            fn_1_4440(work, 2);
        }
    }
}

void fn_1_5048(void)
{
    s32 i;
    M570PlayerWork *work;

    HuAudFXPlay(0x911);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C4[i]->unk48 == 0) {
            lbl_1_bss_1C4[i]->unk28 = 2;
            lbl_1_bss_1C4[i]->unk44 = 0;
            work = lbl_1_bss_1C4[i];
            fn_1_4440(work, 5);
        }
    }
}

void fn_1_51A8(void)
{
    s32 i;
    M570PlayerWork *work;

    HuAudFXPlay(0x912);
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_1C4[i];
        if (work->unk48 == 0) {
            CharModelHookDustCreate(work->unk2, CharModelItemHookGet(work->unk2, 2, 0));
            if (fn_1_4B64(work) != 0) {
                work->unk48 = 1;
                work->unk28 = 5;
                fn_1_4440(work, 6);
            } else {
                work->unk28 = 4;
            }
            work->unk44 = 0;
        }
    }
}

void fn_1_5354(void)
{
    s32 i;
    M570PlayerWork *work;
    M570PlayerWork *work2;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_52 == lbl_1_bss_1C4[i]->unk6) {
            work = lbl_1_bss_1C4[i];
            fn_1_4440(work, 8);
        } else {
            work2 = lbl_1_bss_1C4[i];
            fn_1_4440(work2, 9);
        }
    }
}

s32 fn_1_5538(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_1B4[i]->unk48 == 0) {
            return 0;
        }
    }
    return 1;
}

void fn_1_558C(OMOBJ *obj)
{
    Point3d sp8;

    switch (obj->work[0]) {
        case 1:
            obj->work[1]++;
            if (obj->work[1] == 0x14) {
                HuAudFXPlay(0x910);
            }
            break;
        case 2:
            obj->work[1]++;
            if (obj->work[1] == obj->work[2] * 0xF + 0x19 && obj->work[2] < 5) {
                HuAudFXPlay(0x910);
                obj->work[2]++;
            }
            if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0 && Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0) {
                Hu3DModelObjPosGet(obj->mdlId[0], lbl_1_data_6D0, &sp8);
                CharEffectSmokeCreate(1, &sp8);
                Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
                fn_1_5820(0);
            }
            break;
    }
}

void fn_1_56A0(void)
{
    OMOBJ *obj;
    s16 mdl;
    s16 mot;
    s32 i;

    obj = omAddObjEx(lbl_1_bss_108, 0x1100, 2, 4, -1, fn_1_558C);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7D000E, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    for (i = 0; i < 4; i++) {
        mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_128[i], HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = mot;
    }
    Hu3DModelShadowSet(mdl);
    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(mdl, obj->mtnId[0]);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7D0013, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(obj->mdlId[0], lbl_1_data_6D0, mdl);
    obj->mdlId[1] = mdl;
    Hu3DModelShadowSet(mdl);
    omSetTra(obj, 0.0f, 0.0f, -345.0f);
    lbl_1_bss_1B0 = obj;
}

void fn_1_5820(s16 arg0)
{
    u32 attr[4] = { 0x40000001, 0, 0, 0x40000001 };
    OMOBJ *obj;

    obj = lbl_1_bss_1B0;
    obj->work[0] = arg0;
    obj->work[1] = 0;
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[arg0], 0.0f, 10.0f, attr[arg0]);
}

void fn_1_58EC(OMOBJ *obj)
{
    M570ItemWork *work;
    s16 mdl;
    f32 maxTime;

    work = obj->data;
    mdl = obj->mdlId[0];
    switch (work->unk10) {
        case 0:
            break;
        case 1:
            work->unk8--;
            if (work->unk8 <= 0) {
                Hu3DMotionSet(mdl, obj->mtnId[1]);
                work->unk10 = 2;
            }
            break;
        case 2:
            maxTime = Hu3DMotionMaxTimeGet(mdl) - 1.0f;
            if (maxTime == Hu3DMotionTimeGet(mdl)) {
                work->unkC--;
                if (work->unkC == 0) {
                    Hu3DMotionSet(mdl, obj->mtnId[0]);
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    work->unk10 = 0;
                }
            }
            break;
        case 3:
            Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
            Hu3DMotionSet(mdl, obj->mtnId[0]);
            work->unk10 = 0;
            break;
        case 4:
            if (Hu3DMotionEndCheck(mdl) != 0) {
                Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
                Hu3DMotionSet(mdl, obj->mtnId[0]);
                work->unk10 = 0;
            }
            break;
    }
}

void fn_1_5A78(void)
{
    OMOBJ *obj;
    s16 mdl;
    M570ItemWork *work;
    s32 i;
    HSFDATA *hsf;
    HSFMATERIAL *mat;
    s16 mot;
    s32 j;

    for (i = 0; i < 0x28; i++) {
        obj = omAddObjEx(lbl_1_bss_108, i + 0x1200, 1, 2, -1, fn_1_58EC);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x14, HU_MEMNUM_OVL);
        memset(obj->data, 0, 0x14);
        work = obj->data;
        lbl_1_bss_110[i] = work;
        work->unk0 = i;
        work->obj = obj;
        work->unk10 = 0;
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7D0014, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mdlId[0] = mdl;
        for (j = 0; j < 2; j++) {
            mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_138[j], HU_MEMNUM_OVL, HEAP_MODEL));
            obj->mtnId[j] = mot;
        }
        Hu3DMotionSet(mdl, obj->mtnId[1]);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        // ORIGINAL BUG: frandmod's argument is whatever r3 holds after Hu3DMotionMaxTimeGet (float returned in f1), not the time.
        // NONMATCHING: the original calls an unprototyped frandmod with the float time (passes a stale r3);
        // the intended behaviour is a random start time below the motion length.
        Hu3DMotionTimeSet(mdl, (s32)frandmod((u32)Hu3DMotionMaxTimeGet(mdl)));
        omSetTra(obj, lbl_1_data_4C8[i].x, lbl_1_data_4C8[i].y, lbl_1_data_4C8[i].z);
        if (lbl_1_data_4C8[i].x < -500.0f) {
            omSetRot(obj, 0.0f, 90.0f, 0.0f);
        } else if (lbl_1_data_4C8[i].x > 500.0f) {
            omSetRot(obj, 0.0f, -90.0f, 0.0f);
        } else {
            omSetRot(obj, 0.0f, 0.0f, 0.0f);
        }
        hsf = Hu3DData[mdl].hsf;
        j = 0;
        mat = hsf->material;
        for (; j < hsf->materialNum; j++, mat++) {
            mat->color[0] = 0xB2;
            mat->color[1] = 0xB2;
            mat->color[2] = 0xB2;
        }
    }
}

void fn_1_5D74(void)
{
    s32 i;

    for (i = 0; i < 0x28; i++) {
        lbl_1_bss_110[i]->unk10 = 3;
    }
}

void fn_1_5DB8(void)
{
    s32 i;

    for (i = 0; i < 0x28; i++) {
        Hu3DModelAttrReset(lbl_1_bss_110[i]->obj->mdlId[0], HU3D_MOTATTR_LOOP);
        lbl_1_bss_110[i]->unk10 = 4;
    }
}

void fn_1_5E38(void)
{
    s16 mdl;
    s32 i;

    for (i = 0; i < 0x28; i++) {
        lbl_1_bss_110[i]->unk10 = 0;
        mdl = lbl_1_bss_110[i]->obj->mdlId[0];
        Hu3DMotionSet(mdl, lbl_1_bss_110[i]->obj->mtnId[0]);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        // ORIGINAL BUG: frandmod's argument is whatever r3 holds after Hu3DMotionMaxTimeGet (float returned in f1), not the time.
        // NONMATCHING: the original calls an unprototyped frandmod with the float time (passes a stale r3);
        // the intended behaviour is a random start time below the motion length.
        Hu3DMotionTimeSet(mdl, (s32)frandmod((u32)Hu3DMotionMaxTimeGet(mdl)));
    }
}

void fn_1_5F24(s32 arg0)
{
    s32 i;

    for (i = 0; i < 0x28; i++) {
        lbl_1_bss_110[i]->unk10 = 1;
        lbl_1_bss_110[i]->unk8 = frandmod(0x3C);
        lbl_1_bss_110[i]->unkC = arg0;
    }
}

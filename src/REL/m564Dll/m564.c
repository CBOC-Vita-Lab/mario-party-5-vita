#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/frand.h"
#include "game/esprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "game/mg/score.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/process.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "math.h"

#include "REL/m564Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// bomb.c / player.c / com.c
void fn_1_3E7C(void);
void fn_1_4204(MGPLAYER *player, s16 motNo);
void fn_1_43E0(MGPLAYER *player, s16 mode);
s32 fn_1_5E5C(s16 no);
void fn_1_60E8(void);
void fn_1_653C(void);
void fn_1_6858(void);
void fn_1_7210(M564Bomb *bomb, s32 arg);
void fn_1_8DEC(void);
s32 fn_1_8EC8(void);
void fn_1_8F6C(void);

void ObjectSetup(void);
void fn_1_EC(s16 mode, s16 frameNo);
void fn_1_9FC(s16 mode, s16 frameNo);
void fn_1_C3C(s16 mode, s16 frameNo);
void fn_1_C50(s16 mode, s16 frameNo);
void fn_1_C98(s16 mode, s16 frameNo);
void fn_1_D00(s16 mode, s16 frameNo);
void fn_1_F24(s16 mode, s16 frameNo);
void fn_1_FEC(s16 mode, s16 frameNo);
void fn_1_10F0(s16 mode, s16 frameNo);
void fn_1_10F4(OMOBJ *obj);
void fn_1_118C(Point3d *center, f32 minR, f32 maxR, Point3d *out);
f32 fn_1_12D4(Point3d *a, Point3d *b);
f32 fn_1_1338(f32 from, f32 to);
f32 fn_1_13A4(Point3d *a, Point3d *b);
f32 fn_1_13F0(Point3d *a, Point3d *b, Point3d *out);
s16 fn_1_1448(Point3d *arg0);
void fn_1_14D0(Point3d *arg0, s16 arg1);
void fn_1_157C(void);
s32 fn_1_15D0(M564CamParam *arg0);
void fn_1_16BC(M564CamParam *arg0);
s16 fn_1_170C(Point3d *arg0);
void fn_1_1768(OMOBJ *arg0);
void fn_1_1BE0(M564CamParam *arg0);
void fn_1_1C8C(M564CamParam *arg0);
void fn_1_1CBC(f32 *arg0);
void fn_1_2380(M564CamParam *arg0);
void fn_1_2784(OMOBJ *arg0);
OMOBJ *MgCameraMoveEntry(M564CamParam *arg0, M564CamParam *arg1, f32 farg1);
s32 fn_1_2A9C(OMOBJ *arg0);
void fn_1_2AD0(OMOBJ *arg0);
void fn_1_2B04(OMOBJ *arg0);
void fn_1_2C4C(M564CamParam *arg0, u32 arg1, u32 arg2);
f32 fn_1_2D08(s16 arg0);
f32 fn_1_2E8C(s16 arg0);
void fn_1_2F9C(OMOBJ *arg0);
void fn_1_304C(OMOBJ *obj);
OMOBJ *fn_1_3084(void **arg0);
void MgFlowSet(OMOBJ *arg0, s32 arg1);
void MgFlowNext(OMOBJ *arg0);
s32 fn_1_3224(OMOBJ *arg0);
s32 fn_1_3240(OMOBJ *arg0, s32 arg1);
void fn_1_328C(OMOBJ *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_1_32C0(OMOBJ *arg0);
void fn_1_32FC(OMOBJ *arg0);
void fn_1_333C(void);
void fn_1_3340(OMOBJ *arg0);
void fn_1_33B8(void);
void fn_1_341C(OMOBJ *arg0, s16 arg1, s16 arg2);
void fn_1_34D8(OMOBJ *arg0);
void fn_1_358C(OMOBJ *arg0);
void fn_1_3640(OMOBJ *arg0);
void fn_1_36E0(M564Player *arg0, s16 arg1);
s32 fn_1_37AC(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0);
f32 fn_1_38D0(f32 farg0, f32 farg1, f32 farg2);
s32 fn_1_3A40(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0);
void fn_1_3C78(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3);
f32 fn_1_3CF0(Point3d *arg0, Point3d *arg1, Point3d *arg2);
s32 fn_1_3D34(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3, Point3d *arg4);

static char lbl_1_data_0[0x2D] = "MgCameraMoveEntry : Camera Number Different\n";
static char lbl_1_data_2D[0x1F] = "MgFlowSet : Value is Max Over\n";
static char lbl_1_data_4C[0x20] = "MgFlowNext : Value is Max Over\n";
static M564CamParam lbl_1_data_6C = {
    1,
    1,
    20.0f,
    20.0f,
    5000.0f,
    0.0f,
    0.0f,
    0.0f,
    0.0f,
    1.0f,
    0.0f,
    -170.0f,
    165.0f,
    70.0f,
    -15.0f,
    0.0f,
    0.0f,
    311.0f,
};
static Point3d lbl_1_data_B4 = { 0.0f, 4000.0f, 1.0f };
static Point3d lbl_1_data_C0 = { 0.0f, 1.0f, 0.0f };
static Point3d lbl_1_data_CC = { 0.0f, 0.0f, 0.0f };
Point3d lbl_1_data_D8 = { 0.0f, 0.0f, 0.0f };
static MGSEQ_PARAM lbl_1_data_E4 = {
    0x3C,
    0,
    fn_1_EC,
    fn_1_9FC,
    fn_1_C50,
    fn_1_C98,
    fn_1_D00,
    fn_1_F24,
    fn_1_FEC,
    NULL,
    fn_1_10F0,
};
static char lbl_1_data_10C[0xC] = "inf_light1";
static s32 lbl_1_bss_0;
static OMOBJ *lbl_1_bss_4;
static s32 lbl_1_bss_8;
static s16 lbl_1_bss_C[0xA];
static s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
static struct {
    Point3d pos[2];
    GXColor color;
} lbl_1_bss_28;
M564CamParam lbl_1_bss_44;
s16 lbl_1_bss_8C[0x10];
static M564CamParam lbl_1_bss_AC;
static s16 lbl_1_bss_F4;
HUPROCESS *lbl_1_bss_F8;
M564Player *lbl_1_bss_100[4];
static const s32 lbl_1_rodata_8C[0x10] = {
    0x770002,
    0x770003,
    0x770004,
    0x770000,
    0x770001,
    0x770005,
    0x770006,
    0x770007,
    0x770008,
    0x770009,
    0x77000A,
    0x77000B,
    0x77000C,
    0x77000D,
    0x77000E,
    0x77000F,
}; /* const */

int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void) {
    lbl_1_bss_F8 = MgActorObjectSetup();
    MgSeqCreatePrio(&lbl_1_data_E4, 0x7D0);
    MgSeqModeHookAdd(4, fn_1_C3C);
}


static inline f32 M564Sqrtf(f32 x) {
    volatile f32 y;

    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

void fn_1_EC(s16 mode, s16 frameNo) {
    f32 mtx[4][4];
    HU3DMODELID colMdl[3];
    f32 rot;
    f32 c1;
    f32 c0;
    f32 ang;
    f32 y;
    f32 z;
    f32 x;
    f32 sum;
    f32 spC;
    s16 light;
    s32 i;
    s32 j;
    s32 m;

    for (i = 0; i < 0x10; i++) {
        lbl_1_bss_8C[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_8C[i], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8C[i], 0x40000002U);
        Hu3DModelAttrSet(lbl_1_bss_8C[i], 0x40000001U);
        Hu3DModelLayerSet(lbl_1_bss_8C[i], 0);
        Hu3DModelPosSet(lbl_1_bss_8C[i], 0.0f, 0.0f, 0.0f);
        if (i >= 6 && i <= 0xF) {
            rot = -(18.0f + (36.0f * (f32) (i - 6)));
            Hu3DModelRotSet(lbl_1_bss_8C[i], 0.0f, rot, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_8C[i], 0x40000001U);
        } else {
            Hu3DModelRotSet(lbl_1_bss_8C[i], 0.0f, 0.0f, 0.0f);
        }
    }
    Hu3DModelLayerSet(lbl_1_bss_8C[5], 4);
    Hu3DModelAttrReset(lbl_1_bss_8C[5], 0x40000002U);
    Hu3DModelPosSet(lbl_1_bss_8C[5], 496.0f, 320.0f, 425.0f);
    for (i = 0; i < 3; i++) {
        colMdl[i] = lbl_1_bss_8C[i];
        Hu3DModelAttrSet(lbl_1_bss_8C[i], 1U);
    }
    MgActorColMapInit(colMdl, 3, 0x13);
    MgActorColMapMaskSet(0, 1U);
    MgActorColMapMaskSet(1, 2U);
    MgActorColMapMaskSet(2, 4U);
    Hu3DCameraCreate(lbl_1_data_6C.camNo);
    Hu3DCameraViewportSet(lbl_1_data_6C.camNo, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DModelCameraInfoSet(lbl_1_bss_8C[3], (u16) lbl_1_data_6C.camNo);
    Hu3DCameraPerspectiveGet(lbl_1_data_6C.camNo, &lbl_1_data_6C.unk08, &lbl_1_data_6C.unk0C, &lbl_1_data_6C.unk10);
    lbl_1_bss_44 = lbl_1_data_6C;
    Hu3DCameraPosGet(lbl_1_bss_44.camNo, (Point3d *) &lbl_1_bss_44.unk14, (Point3d *) &lbl_1_bss_44.unk20, (Point3d *) &lbl_1_bss_44.unk2C);
    x = lbl_1_bss_44.unk14 - lbl_1_bss_44.unk2C;
    y = lbl_1_bss_44.unk18 - lbl_1_bss_44.unk30;
    z = lbl_1_bss_44.unk1C - lbl_1_bss_44.unk34;
    sum = (z * z) + ((x * x) + (y * y));
    lbl_1_bss_44.unk44 = M564Sqrtf(sum);
    ang = 180.0 * (atan2(z, x) / 3.141592653589793);
    lbl_1_bss_44.unk3C = -(ang - 90.0f);
    for (m = 0; m < 4; m++) {
        for (j = 0; j < 4; j++) {
            mtx[m][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos((3.141592653589793 * -ang) / 180.0);
    mtx[2][0] = -sin((3.141592653589793 * -ang) / 180.0);
    mtx[0][2] = sin((3.141592653589793 * -ang) / 180.0);
    mtx[1][1] = mtx[3][3] = 1.0f;
    c0 = (z * mtx[2][0]) + ((x * mtx[0][0]) + (y * mtx[1][0]));
    c1 = (z * mtx[2][1]) + ((x * mtx[0][1]) + (y * mtx[1][1]));
    spC = (z * mtx[2][3]) + ((x * mtx[0][3]) + (y * mtx[1][3]));
    lbl_1_bss_44.unk38 = -(180.0 * (atan2(c1, c0) / 3.141592653589793));
    lbl_1_bss_44.unk40 = 0.0f;
    fn_1_16BC(&lbl_1_data_6C);
    Hu3DModelLightInfoSet(lbl_1_bss_8C[3], 1);
    light = Hu3DModelLightIdGet(lbl_1_bss_8C[3], lbl_1_data_10C);
    Hu3DGLightParamGet(light, &lbl_1_bss_28.pos[0], &lbl_1_bss_28.pos[1], &lbl_1_bss_28.color);
    Hu3DShadowCreate(lbl_1_bss_44.unk08, lbl_1_bss_44.unk0C, lbl_1_bss_44.unk10);
    Hu3DShadowTPLvlSet(0.35f);
    Hu3DShadowPosSet(&lbl_1_data_B4, &lbl_1_data_C0, &lbl_1_data_CC);
    for (i = 3; i <= 0xF; i++) {
        Hu3DModelShadowMapSet(lbl_1_bss_8C[i]);
    }
    fn_1_3E7C();
    fn_1_60E8();
    fn_1_6858();
    omAddObjEx(lbl_1_bss_F8, 0x1300, 0U, 0U, -1, fn_1_10F4);
    lbl_1_bss_24 = 0;
    MgSeqModeNext();
}

// The original inlines fn_1_2A9C/fn_1_2AD0 at their call sites.
static inline s32 CamDoneInl(OMOBJ *arg0) {
    M564CamWork *work = (M564CamWork *) arg0->data;
    if ((work->flags & 2) != 0) {
        return 1;
    }
    return 0;
}

static inline void CamDelInl(OMOBJ *arg0) {
    omDelObjEx(lbl_1_bss_F8, arg0);
}

void fn_1_9FC(s16 mode, s16 frameNo) {
    s32 i;

    lbl_1_bss_24 = 1;
    switch (lbl_1_bss_0) {
        case 0:
            if (frameNo == 0xA) {
                HuAudFXPlay(0x2D7);
            }
            if (frameNo == 0x3C) {
                lbl_1_bss_4 = MgCameraMoveEntry(&lbl_1_data_6C, &lbl_1_bss_44, 60.0f);
                lbl_1_bss_100[0]->unk28 = 1;
                lbl_1_bss_0 += 1;
            }
            break;
        case 1:
            lbl_1_bss_100[0]->unk28 = 1;
            if (CamDoneInl(lbl_1_bss_4) == 0) {
                CamDelInl(lbl_1_bss_4);
                lbl_1_bss_0 += 1;
            }
            break;
        case 2:
            if (lbl_1_bss_1E8[0]->unk20 == 7) {
                fn_1_43E0(lbl_1_bss_100[1]->player, 4);
                fn_1_43E0(lbl_1_bss_100[2]->player, 4);
                fn_1_43E0(lbl_1_bss_100[3]->player, 4);
                for (i = 0; i < 4; i++) {
                    omVibrate(lbl_1_bss_100[i]->no, 0xC, 0xC, 0);
                }
                lbl_1_bss_0 += 1;
            }
            break;
        case 3:
            break;
    }
    if (frameNo == 0x96) {
        MgSeqModeNext();
    }
}

void fn_1_C3C(s16 mode, s16 frameNo) {
    lbl_1_bss_24 = 2;
}

void fn_1_C50(s16 mode, s16 frameNo) {
    if (frameNo == 0) {
        lbl_1_bss_C[0] = HuAudBGMPlay(0x36);
    }
    fn_1_653C();
}

void fn_1_C98(s16 mode, s16 frameNo) {
    s32 i;
    s32 cnt;

    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (fn_1_5E5C(i) != 0) {
            cnt += 1;
        }
    }
    if (cnt >= 3) {
        MgSeqModeNext();
    }
    fn_1_653C();
}

void fn_1_D00(s16 mode, s16 frameNo) {
    s16 winner[4];
    s32 i;
    s32 cnt;

    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_C[0], 0x64);
    }
    switch (lbl_1_bss_8) {
        case 0:
            lbl_1_bss_24 = 3;
            fn_1_8DEC();
            lbl_1_bss_8 += 1;
            break;
        case 1:
            if (fn_1_8EC8() != 0) {
                lbl_1_bss_8 += 1;
            }
            break;
        case 2:
            cnt = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_100[i]->hasBomb != 0) {
                    cnt += 1;
                    lbl_1_bss_100[i]->unk28 = 1;
                    lbl_1_bss_1E8[lbl_1_bss_100[i]->bombNo]->unk58 = 1;
                }
            }
            if (cnt == 0) {
                lbl_1_bss_8 += 1;
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                winner[i] = -1;
                if (fn_1_5E5C(i) == 0) {
                    fn_1_43E0(lbl_1_bss_100[i]->player, 5);
                    winner[i] = lbl_1_bss_100[i]->charNo;
                }
            }
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
            break;
    }
}

void fn_1_F24(s16 mode, s16 frameNo) {
    s32 i;

    if (frameNo == 0x1E) {
        lbl_1_bss_20 = 1;
        for (i = 0; i < 4; i++) {
            if (fn_1_5E5C(i) == 0) {
                fn_1_4204(lbl_1_bss_100[i]->player, 5);
                if (_CheckFlag(0x1000FU) == 0) {
                    GwPlayer[i].mgCoinBonus = 0xA;
                }
                lbl_1_bss_20 = 0;
            }
        }
        MgSeqModeNext();
    }
}

void fn_1_FEC(s16 mode, s16 frameNo) {
    s32 i;

    if (lbl_1_bss_20 == 0) {
        if (frameNo == 0) {
            fn_1_8F6C();
        }
        if (frameNo == 0x64) {
            HuAudFXPlay(0x8D8);
            for (i = 0; i < 0xF; i++) {
                if (lbl_1_bss_1E8[i]->unk20 == 8) {
                    fn_1_7210(lbl_1_bss_1E8[i], 0);
                }
            }
            for (i = 0; i < 4; i++) {
                if (fn_1_5E5C(i) == 0) {
                    omVibrate(lbl_1_bss_100[i]->no, 0xC, 0xC, 0);
                }
            }
        }
    }
}

void fn_1_10F0(s16 mode, s16 frameNo) {
}

void fn_1_10F4(OMOBJ *obj) {
    s32 i;
    s16 mdl;

    MgActorExec();
    for (i = 0; i < 4; i++) {
        if (fn_1_5E5C(i) != 0) {
            mdl = lbl_1_bss_100[i]->player->actor->mdlId;
            Hu3DModelRotSetV(mdl, &lbl_1_bss_100[i]->rot);
        }
    }
}

void fn_1_118C(Point3d *center, f32 minR, f32 maxR, Point3d *out) {
    f32 ang;
    f32 r;

    r = minR + (f32) (s32) frandmod((u32) (s32) (maxR - minR));
    ang = (f32) (s32) frandmod(0x168U);
    out->x = center->x + (r * cos((3.141592653589793 * ang) / 180.0));
    out->z = center->z + (r * sin((3.141592653589793 * ang) / 180.0));
}

f32 fn_1_12D4(Point3d *a, Point3d *b) {
    Point3d d;

    PSVECSubtract(b, a, &d);
    return 180.0 * (atan2(d.x, d.z) / 3.141592653589793);
}

f32 fn_1_1338(f32 from, f32 to) {
    f32 d;

    d = to - from;
    if (d < -180.0f) {
        d += 360.0f;
    }
    if (d > 180.0f) {
        d -= 360.0f;
    }
    return d;
}

f32 fn_1_13A4(Point3d *a, Point3d *b) {
    Point3d d;

    PSVECSubtract(b, a, &d);
    d.y = 0.0f;
    return PSVECMag(&d);
}

f32 fn_1_13F0(Point3d *a, Point3d *b, Point3d *out) {
    PSVECSubtract(b, a, out);
    out->y = 0.0f;
    return PSVECMag(out);
}

s16 fn_1_1448(Point3d *arg0) {
    Point3d pos;
    s16 pan;

    Hu3D3Dto2D(arg0, (s16) lbl_1_bss_44.camNo, &pos);
    pan = 32.0f + (64.0f * (pos.x / 576.0f));
    return pan;
}

void fn_1_14D0(Point3d *arg0, s16 arg1) {
    HuAudFXPlayPan(arg1, fn_1_1448(arg0));
}

void fn_1_157C(void) {
    lbl_1_bss_F8 = omInitObjMan(0xC8, 0x1000);
    lbl_1_bss_F4 = -1;
    omGameSysInit(lbl_1_bss_F8);
}

// NONMATCHING: the copy into the heap block is a struct copy in the asm, written as memcpy here
s32 fn_1_15D0(M564CamParam *arg0) {
    s32 temp_r3;

    temp_r3 = (s32) HuMemDirectMallocNum(HEAP_HEAP, 0x48, 0x10000000U);
    *(M564CamParam *) temp_r3 = *arg0;
    Hu3DCameraCreate(arg0->camNo);
    Hu3DCameraViewportSet(arg0->camNo, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(arg0->camNo, arg0->unk08, arg0->unk0C, arg0->unk10, 1.2f);
    fn_1_16BC(arg0);
    return temp_r3;
}

// NONMATCHING-HACK: the original does not inline this into later callers (2B18, 2E98, ...)
#pragma dont_inline on
void fn_1_16BC(M564CamParam *arg0) {
    if (arg0->flag == 1) {
        fn_1_1CBC((f32 *) arg0);
    }
    Hu3DCameraPosSetV(arg0->camNo, (Point3d *) &arg0->unk14, (Point3d *) &arg0->unk20, (Point3d *) &arg0->unk2C);
}
#pragma dont_inline reset

s16 fn_1_170C(Point3d *arg0) {
    s16 temp_r3;

    temp_r3 = Hu3DGLightCreateV(arg0, &arg0[1], (GXColor *) ((u8 *) arg0 + 0x18));
    Hu3DGLightStaticSet(temp_r3, 1);
    Hu3DGLightInfinitytSet(temp_r3);
    return temp_r3;
}

void fn_1_1768(OMOBJ *arg0) {
    M564CamParam *temp_r31;

    temp_r31 = (M564CamParam *) arg0->work[0];
    if ((s32) (*HuPadBtn & 0x800) != 0) {
        if ((s32) (*HuPadBtnDown & 0x1000) != 0) {
            *temp_r31 = lbl_1_bss_AC;
        }
        if ((s32) (*HuPadBtnDown & 0x200) != 0) {
            arg0->work[1] += 1;
            if ((u32) arg0->work[1] == 2) {
                arg0->work[1] = 0;
            }
        }
        switch ((s32) arg0->work[1]) {
        case 0:
            temp_r31->unk1C = (f32) (temp_r31->unk1C - (0.1f * (f32) *HuPadTrigL));
            temp_r31->unk1C = (f32) (temp_r31->unk1C + (0.1f * (f32) *HuPadTrigR));
            temp_r31->unk14 = (f32) (temp_r31->unk14 + (0.1f * (f32) (s8) *HuPadStkX));
            temp_r31->unk18 = (f32) (temp_r31->unk18 + (0.1f * (f32) (s8) *HuPadStkY));
            fn_1_2380(temp_r31);
            break;
        case 1:
            temp_r31->unk38 = (f32) (temp_r31->unk38 - (0.1f * (f32) (s8) *HuPadStkY));
            temp_r31->unk3C = (f32) (temp_r31->unk3C + (0.1f * (f32) (s8) *HuPadStkX));
            temp_r31->unk44 = (f32) (temp_r31->unk44 - (0.1f * (f32) *HuPadTrigL));
            temp_r31->unk44 = (f32) (temp_r31->unk44 + (0.1f * (f32) *HuPadTrigR));
            fn_1_1CBC((f32 *) temp_r31);
            break;
        }
        if ((s32) (*HuPadBtn & 0x400) != 0) {
            temp_r31->unk34 = (f32) (temp_r31->unk34 - (0.1f * (f32) (s8) *HuPadSubStkY));
        } else {
            temp_r31->unk2C = (f32) (temp_r31->unk2C + (0.1f * (f32) (s8) *HuPadSubStkX));
            temp_r31->unk30 = (f32) (temp_r31->unk30 + (0.1f * (f32) (s8) *HuPadSubStkY));
        }
        Hu3DCameraPosSetV(temp_r31->camNo, (Point3d *) &temp_r31->unk14, (Point3d *) &temp_r31->unk20, (Point3d *) &temp_r31->unk2C);
    }
}

void fn_1_1BE0(M564CamParam *arg0) {
    OMOBJ *temp_r3;

    temp_r3 = omAddObjEx(lbl_1_bss_F8, 0x4000, 0U, 0U, -1, fn_1_1768);
    temp_r3->work[0] = (u32) (arg0);
    if (arg0->flag == 0) {
        temp_r3->work[1] = 0;
    } else {
        temp_r3->work[1] = 1;
    }
    lbl_1_bss_AC = *arg0;
}

void fn_1_1C8C(M564CamParam *arg0) {
    lbl_1_bss_AC = *arg0;
}

#define M564_RAD(x) ((3.141592653589793 * (f64) (x)) / 180.0)
void fn_1_1CBC(f32 *arg0) {
    Point3d sp8;
    f32 temp_f28;
    f32 temp_f27;
    f32 temp_f26;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;

    temp_f30 = arg0[0xE];
    temp_f29 = arg0[0xF];
    temp_f31 = arg0[0x10];
    arg0[5] = arg0[0xB] + (arg0[0x11] * (sin(M564_RAD(temp_f29)) * cos(M564_RAD(temp_f30))));
    arg0[6] = arg0[0xC] + (arg0[0x11] * -sin(M564_RAD(temp_f30)));
    arg0[7] = arg0[0xD] + (arg0[0x11] * (cos(M564_RAD(temp_f29)) * cos(M564_RAD(temp_f30))));
    PSVECSubtract((const Vec *) &arg0[5], (const Vec *) &arg0[0xB], (Vec *) &sp8);
    PSVECNormalize((const Vec *) &sp8, (Vec *) &sp8);
    temp_f28 = sin(M564_RAD(temp_f29)) * sin(M564_RAD(temp_f30));
    temp_f27 = cos(M564_RAD(temp_f30));
    temp_f26 = cos(M564_RAD(temp_f29)) * sin(M564_RAD(temp_f30));
    arg0[8] = (temp_f28 * ((f64) (sp8.x * sp8.x) + ((f64) (1.0f - (sp8.x * sp8.x)) * cos(M564_RAD(temp_f31)))))
        + (temp_f27 * (((f64) (sp8.x * sp8.y) * (1.0 - cos(M564_RAD(temp_f31)))) - (sp8.z * sin(M564_RAD(temp_f31)))))
        + (temp_f26 * (((f64) (sp8.x * sp8.z) * (1.0 - cos(M564_RAD(temp_f31)))) + (sp8.y * sin(M564_RAD(temp_f31)))));
    arg0[9] = (temp_f27 * ((f64) (sp8.y * sp8.y) + ((f64) (1.0f - (sp8.y * sp8.y)) * cos(M564_RAD(temp_f31)))))
        + (temp_f28 * (((f64) (sp8.x * sp8.y) * (1.0 - cos(M564_RAD(temp_f31)))) + (sp8.z * sin(M564_RAD(temp_f31)))))
        + (temp_f26 * (((f64) (sp8.y * sp8.z) * (1.0 - cos(M564_RAD(temp_f31)))) - (sp8.x * sin(M564_RAD(temp_f31)))));
    arg0[0xA] = (temp_f26 * ((f64) (sp8.z * sp8.z) + ((f64) (1.0f - (sp8.z * sp8.z)) * cos(M564_RAD(temp_f31)))))
        + ((temp_f28 * (((f64) (sp8.x * sp8.z) * (1.0 - cos(M564_RAD(temp_f31)))) - (sp8.y * sin(M564_RAD(temp_f31)))))
        + (temp_f27 * (((f64) (sp8.y * sp8.z) * (1.0 - cos(M564_RAD(temp_f31)))) + (sp8.x * sin(M564_RAD(temp_f31))))));
    PSVECNormalize((const Vec *) &arg0[8], (Vec *) &arg0[8]);
}

void fn_1_2380(M564CamParam *arg0) {
    f32 mtx[4][4];
    f32 temp_f31;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f27;
    f32 temp_f25;
    f32 temp_f24;
    f32 spC;
    s32 i;
    s32 j;

    temp_f31 = arg0->unk14 - arg0->unk2C;
    temp_f29 = arg0->unk18 - arg0->unk30;
    temp_f30 = arg0->unk1C - arg0->unk34;
    arg0->unk44 = M564Sqrtf((temp_f30 * temp_f30) + ((temp_f31 * temp_f31) + (temp_f29 * temp_f29)));
    temp_f27 = 180.0 * (atan2(temp_f30, temp_f31) / 3.141592653589793);
    arg0->unk3C = -(temp_f27 - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos((3.141592653589793 * -temp_f27) / 180.0);
    mtx[2][0] = -sin((3.141592653589793 * -temp_f27) / 180.0);
    mtx[0][2] = sin((3.141592653589793 * -temp_f27) / 180.0);
    mtx[1][1] = mtx[3][3] = 1.0f;
    temp_f25 = (temp_f30 * mtx[2][0]) + ((temp_f31 * mtx[0][0]) + (temp_f29 * mtx[1][0]));
    temp_f24 = (temp_f30 * mtx[2][1]) + ((temp_f31 * mtx[0][1]) + (temp_f29 * mtx[1][1]));
    spC = (temp_f30 * mtx[2][3]) + ((temp_f31 * mtx[0][3]) + (temp_f29 * mtx[1][3]));
    arg0->unk38 = -(180.0 * (atan2(temp_f24, temp_f25) / 3.141592653589793));
    arg0->unk40 = 0.0f;
}

void fn_1_2784(OMOBJ *arg0) {
    f32 temp_f31;
    M564CamParam *temp_r31;
    M564CamParam *temp_r29;
    M564CamParam *temp_r30;
    M564CamWork *temp_r28;

    temp_r28 = (M564CamWork *) arg0->data;
    if ((temp_r28->flags & 2) != 0) {
        temp_r30 = temp_r28->cam;
        temp_r31 = &temp_r28->from;
        temp_r29 = &temp_r28->to;
        temp_r28->elapsed += 1.0f;
        temp_f31 = temp_r28->elapsed / temp_r28->duration;
        if (temp_r30->flag == 0) {
            temp_r30->unk14 = temp_r31->unk14 + (temp_f31 * (temp_r29->unk14 - temp_r31->unk14));
            temp_r30->unk18 = temp_r31->unk18 + (temp_f31 * (temp_r29->unk18 - temp_r31->unk18));
            temp_r30->unk1C = temp_r31->unk1C + (temp_f31 * (temp_r29->unk1C - temp_r31->unk1C));
        } else {
            temp_r30->unk44 = temp_r31->unk44 + (temp_f31 * (temp_r29->unk44 - temp_r31->unk44));
            temp_r30->unk38 = temp_r31->unk38 + (temp_f31 * (temp_r29->unk38 - temp_r31->unk38));
            temp_r30->unk3C = temp_r31->unk3C + (temp_f31 * (temp_r29->unk3C - temp_r31->unk3C));
        }
        temp_r30->unk2C = temp_r31->unk2C + (temp_f31 * (temp_r29->unk2C - temp_r31->unk2C));
        temp_r30->unk30 = temp_r31->unk30 + (temp_f31 * (temp_r29->unk30 - temp_r31->unk30));
        temp_r30->unk34 = temp_r31->unk34 + (temp_f31 * (temp_r29->unk34 - temp_r31->unk34));
        if (temp_r28->elapsed >= temp_r28->duration) {
            *temp_r30 = *temp_r29;
            temp_r28->flags = temp_r28->flags & ~2;
        }
        fn_1_16BC(temp_r30);
    }
}

OMOBJ *MgCameraMoveEntry(M564CamParam *arg0, M564CamParam *arg1, f32 farg1) {
    OMOBJ *temp_r29;
    M564CamWork *temp_r31;

    if (arg0->camNo != arg1->camNo) {
        OSReport(lbl_1_data_0);
        // ORIGINAL BUG: no return value on this path (r3 is left over)
        return NULL;
    }
    temp_r29 = omAddObjEx(lbl_1_bss_F8, 0x2000, 0U, 0U, -1, fn_1_2784);
    temp_r29->data = HuMemDirectMallocNum(HEAP_HEAP, 0xA0, 0x10000000U);
    temp_r31 = (M564CamWork *) temp_r29->data;
    temp_r31->duration = farg1;
    temp_r31->elapsed = 0.0f;
    temp_r31->cam = arg0;
    temp_r31->from = *arg0;
    temp_r31->to = *arg1;
    temp_r31->flags = 3;
    if (arg0->flag == 1) {
        fn_1_1CBC((f32 *) &temp_r31->from);
        fn_1_1CBC((f32 *) &temp_r31->to);
    }
    return temp_r29;
}

s32 fn_1_2A9C(OMOBJ *arg0) {
    M564CamWork *temp_r31;

    temp_r31 = (M564CamWork *) arg0->data;
    if ((temp_r31->flags & 2) != 0) {
        return 1;
    }
    return 0;
}

void fn_1_2AD0(OMOBJ *arg0) {
    omDelObjEx(lbl_1_bss_F8, arg0);
}

void fn_1_2B04(OMOBJ *arg0) {
    s32 temp_r29;
    M564CamParam *temp_r30;

    temp_r30 = (M564CamParam *) arg0->data;
    temp_r29 = arg0->work[1];
    if ((u32) arg0->work[0] == 0) {
        fn_1_16BC((M564CamParam *) arg0->work[2]);
        omDelObjEx(lbl_1_bss_F8, arg0);
        return;
    }
    temp_r30->unk2C = (f32) ((((M564CamParam *) arg0->work[2])->unk2C + (f32) (s32) frandmod(temp_r29 * 2)) - (f32) temp_r29);
    temp_r30->unk30 = (f32) ((((M564CamParam *) arg0->work[2])->unk30 + (f32) (s32) frandmod(temp_r29 * 2)) - (f32) temp_r29);
    fn_1_16BC(temp_r30);
    arg0->work[0] -= 1;
}

void fn_1_2C4C(M564CamParam *arg0, u32 arg1, u32 arg2) {
    OMOBJ *temp_r31;
    M564CamParam *temp_r30;

    temp_r31 = omAddObjEx(lbl_1_bss_F8, 0x2000, 0U, 0U, -1, fn_1_2B04);
    temp_r31->data = HuMemDirectMallocNum(HEAP_HEAP, 0x48, 0x10000000U);
    temp_r30 = (M564CamParam *) temp_r31->data;
    temp_r31->work[0] = arg1;
    temp_r31->work[1] = arg2;
    *temp_r30 = *arg0;
    temp_r31->work[2] = (u32) (arg0);
}

f32 fn_1_2D08(s16 arg0) {
    f32 dist;

    dist = (f32) ((HuPadStkX[arg0] * HuPadStkX[arg0]) + (HuPadStkY[arg0] * HuPadStkY[arg0]));
    return M564Sqrtf(dist);
}

f32 fn_1_2E8C(s16 arg0) {
    f32 var_f31;

    var_f31 = (f32) ((180.0 * (atan2((f64) (f32) (s8) HuPadStkY[arg0], (f64) (f32) (s8) HuPadStkX[arg0]) / 3.141592653589793)) - 90.0);
    if (var_f31 < 0.0f) {
        var_f31 += 360.0f;
    }
    return var_f31;
}

typedef struct M564JumpWork_s {
    s32 unk0;   //0x00 (index into the table)
    void **unk4; //0x04 (function table)
} M564JumpWork;

void fn_1_2F9C(OMOBJ *arg0) {
    M564JumpWork *temp_r31;

    temp_r31 = (M564JumpWork *) arg0->data;
    if (omSysExitReq != 0) {
        if (lbl_1_bss_F4 != -1) {
            HuAudFadeOut(0x3E8);
            lbl_1_bss_F4 = -1;
        }
        arg0->objFunc = fn_1_304C;
        WipeCreate(2, 6, 0x3C);
        return;
    }
    // NONMATCHING: the original loads unk4 once and reuses it for both the call target and the argument; same values.
    ((void (*)(OMOBJ *, void **)) temp_r31->unk4[temp_r31->unk0])(arg0, temp_r31->unk4);
}

void fn_1_304C(OMOBJ *obj) {
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

OMOBJ *fn_1_3084(void **arg0) {
    OMOBJ *temp_r30;
    s32 i;
    s32 count;
    M564Flow *temp_r31;

    for (count = 0; arg0[count] != NULL; count++) {
    }
    temp_r30 = omAddObjEx(lbl_1_bss_F8, 0x2000, 0U, 0U, -1, fn_1_2F9C);
    temp_r30->data = HuMemDirectMallocNum(HEAP_HEAP, 0x68, 0x10000000U);
    temp_r31 = (M564Flow *) temp_r30->data;
    temp_r31->count = count;
    temp_r31->table = (u32 *) arg0;
    temp_r31->value = 0;
    temp_r31->unkC = -1;
    for (i = 0; i < 0x10; i++) {
        temp_r31->unk28[i] = 0;
    }
    return temp_r30;
}

void MgFlowSet(OMOBJ *arg0, s32 arg1) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    if (arg1 >= temp_r31->count) {
        OSReport(lbl_1_data_2D);
        return;
    }
    temp_r31->value = arg1;
}

void MgFlowNext(OMOBJ *arg0) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    if (temp_r31->value == (temp_r31->count - 1)) {
        OSReport(lbl_1_data_4C);
        return;
    }
    temp_r31->value = temp_r31->value + 1;
}

s32 fn_1_3224(OMOBJ *arg0) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    return temp_r31->value;
}

s32 fn_1_3240(OMOBJ *arg0, s32 arg1) {
    M564Flow *flow = (M564Flow *) arg0->data;

    if (arg1 == fn_1_3224(arg0)) {
        return 1;
    }
    return 0;
}

void fn_1_328C(OMOBJ *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    temp_r31->unk14 = arg1;
    temp_r31->unk18 = arg2 * 0x3C;
    temp_r31->unk1C = arg3 * 0x3C;
    temp_r31->unk20 = arg4 * 0x3C;
}

void fn_1_32C0(OMOBJ *arg0) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    MgTimerDoneCheck(temp_r31->timer);
}

void fn_1_32FC(OMOBJ *arg0) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    if (temp_r31->timer->stopF == 0) {
        temp_r31->timer->stopF = 1;
        temp_r31->timer->mode = 1;
    }
}

void fn_1_333C(void) {

}

void fn_1_3340(OMOBJ *arg0) {
    if (WipeCheckEnd() == 0) {
        MgFlowNext(arg0);
    }
}

void fn_1_33B8(void) {
    if (lbl_1_bss_F4 != -1) {
        HuAudFadeOut(0x3E8);
        lbl_1_bss_F4 = -1;
    }
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_341C(OMOBJ *arg0, s16 arg1, s16 arg2) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    if (temp_r31->unkC == -1) {
        temp_r31->unkC = GameMesCreate(arg1, arg2);
        return;
    }
    if (GameMesStatGet(temp_r31->unkC) == 0) {
        temp_r31->unkC = -1;
        MgFlowNext(arg0);
    }
}

void fn_1_34D8(OMOBJ *arg0) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    if (temp_r31->unkC == -1) {
        temp_r31->unkC = GameMesCreate(2, 0);
        return;
    }
    if (GameMesStatGet(temp_r31->unkC) == 0) {
        temp_r31->unkC = -1;
        MgFlowNext(arg0);
    }
}

void fn_1_358C(OMOBJ *arg0) {
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    if (temp_r31->unkC == -1) {
        temp_r31->unkC = GameMesCreate(2, 1);
        return;
    }
    if (GameMesStatGet(temp_r31->unkC) == 0) {
        temp_r31->unkC = -1;
        MgFlowNext(arg0);
    }
}

void fn_1_3640(OMOBJ *arg0) {
    M564Flow *temp_r30;
    M564Flow *temp_r31;

    temp_r31 = (M564Flow *) arg0->data;
    temp_r31->timer = MgTimerCreate(temp_r31->unk14);
    MgTimerParamSet(temp_r31->timer, temp_r31->unk18, temp_r31->unk1C, temp_r31->unk20);
    MgTimerModeOnSet(temp_r31->timer, 1);

    temp_r30 = (M564Flow *) arg0->data;
    if (temp_r30->value == (temp_r30->count - 1)) {
        OSReport(lbl_1_data_4C);
        return;
    }
    temp_r30->value = temp_r30->value + 1;
}

void fn_1_36E0(M564Player *arg0, s16 arg1) {
    arg0->no = arg1;
    arg0->charNo = GwPlayerConf[arg1].charNo;
    arg0->padNo = GwPlayerConf[arg1].padNo;
    arg0->grp = GwPlayerConf[arg1].grp;
    arg0->type = GwPlayerConf[arg1].type;
    arg0->dif = GwPlayerConf[arg1].dif;
    arg0->unk28 = 0;
    arg0->pos.x = arg0->pos.y = arg0->pos.z = 0.0f;
    arg0->rot.x = arg0->rot.y = arg0->rot.z = 0.0f;
}

s32 fn_1_37AC(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0) {
    Point3d spC;
    f32 temp_f1;

    PSVECSubtract(arg1, arg0, &spC);
    temp_f1 = PSVECMag(&spC);
    if (temp_f1 == 0.0f) {
        return 1;
    }
    PSVECNormalize(&spC, &spC);
    PSVECScale(&spC, &spC, farg0);
    if (PSVECMag(&spC) >= temp_f1) {
        *arg0 = *arg1;
        return 1;
    }
    PSVECAdd(arg0, &spC, arg0);
    arg2->y = (f32) (180.0 * (atan2((f64) spC.x, (f64) spC.z) / 3.141592653589793));
    return 0;
}

f32 fn_1_38D0(f32 farg0, f32 farg1, f32 farg2) {
    f32 var_f30;
    f32 var_f31;

    var_f31 = fmodf(farg1 - farg0, 360.0f);
    if (var_f31 < 0.0f) {
        var_f31 += 360.0f;
    }
    if (var_f31 > 180.0f) {
        var_f31 -= 360.0f;
    }
    if (fabs(var_f31) > farg2) {
        if (var_f31 < 0.0f) {
            var_f31 = -farg2;
        } else {
            var_f31 = farg2;
        }
    }
    var_f30 = fmodf(farg0 + var_f31, 360.0f);
    if (var_f30 < 0.0f) {
        var_f30 += 360.0f;
    }
    return var_f30;
}

s32 fn_1_3A40(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0) {
    Point3d sp20;
    Point3d sp14;
    Point3d sp8;
    f32 temp_f30;
    f32 temp_f31;

    sp8 = *arg1;
loop_1:
    PSVECSubtract(arg1, arg0, &sp20);
    if (PSVECMag(&sp20) == 0.0f) {
        return 0;
    }
    PSVECSubtract(arg1, arg2, &sp14);
    temp_f31 = PSVECMag(&sp14);
    if (temp_f31 < farg0) {
        if (temp_f31 != 0.0f) {
            PSVECNormalize(&sp14, &sp14);
            PSVECScale(&sp14, &sp14, farg0);
            PSVECAdd(arg2, &sp14, arg1);
        } else {
            *arg1 = *arg0;
        }
        PSVECSubtract(arg1, arg0, &sp14);
        if (PSVECMag(&sp14) < 0.001f) {
            temp_f31 = PSVECMag(&sp20);
            temp_f30 = (f32) (180.0 * (atan2((f64) sp14.z, (f64) sp14.x) / 3.141592653589793));
            temp_f30 += 30.0f;
            sp20.x = (f32) ((f64) temp_f31 * sin((3.141592653589793 * (f64) temp_f30) / 180.0));
            sp20.z = (f32) ((f64) temp_f31 * cos((3.141592653589793 * (f64) temp_f30) / 180.0));
            PSVECAdd(arg0, &sp20, arg1);
            goto loop_1;
        }
        return 1;
    }
    return 0;
}

void fn_1_3C78(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3) {
    Point3d sp1C;
    Point3d sp10;

    PSVECSubtract(arg2, arg1, &sp1C);
    PSVECSubtract(arg1, arg0, &sp10);
    PSVECCrossProduct(&sp1C, &sp10, arg3);
    PSVECNormalize(arg3, arg3);
}

f32 fn_1_3CF0(Point3d *arg0, Point3d *arg1, Point3d *arg2) {
    Point3d sp14;

    PSVECSubtract(arg2, arg1, &sp14);
    return PSVECDotProduct(arg0, &sp14);
}

s32 fn_1_3D34(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3, Point3d *arg4) {
    Point3d sp28;
    f32 f1, f2;

    PSVECSubtract(arg3, arg2, &sp28);
    f1 = fn_1_3CF0(arg0, arg1, arg2);
    f2 = fn_1_3CF0(arg0, arg3, arg2);
    if (f2 == 0.0f) {
        return 0;
    }
    PSVECScale(&sp28, &sp28, f1 / f2);
    PSVECAdd(arg2, &sp28, arg4);
    return 1;
}

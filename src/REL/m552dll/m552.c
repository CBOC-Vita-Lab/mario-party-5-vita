#include "REL/m552dll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "dolphin/gx.h"
#include "math.h"

#ifdef TARGET_PC
/* the write-gather pipe is a host buffer here, a raw store to 0xCC008000 would crash */
#define PORT_WGP16(v) GXPosition1x16(v)
#else
#define PORT_WGP16(v) *(volatile u16 *) 0xCC008000 = v
#endif

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_148(s16 arg0, s16 frameNo);
void fn_1_524(s16 mode, s16 frameNo);
void fn_1_568(s16 arg0, s16 frameNo);
void fn_1_620(s16 mode, s16 frameNo);
void fn_1_664(s16 arg0, s16 frameNo);
void fn_1_69C(s16 mode, s16 frameNo);
void fn_1_6E0(s16 mode, s16 frameNo);
void fn_1_700(s16 mode, s16 frameNo);
void fn_1_730(s16 mode, s16 frameNo);
void fn_1_734(void);
void fn_1_AE8(s16 layerNo);
void fn_1_B20(void);
void fn_1_132C(s32 arg0);
void fn_1_14D0(M552Eff *eff);
void fn_1_15A4(OMOBJ *obj);
void fn_1_1810(s32 arg0, f32 farg0);
void fn_1_188C(void);
void fn_1_18E8(void);
void fn_1_1914(HU3DMODEL *modelP, f32 (*mtx)[3][4]);

// game.c
void fn_1_1C40(void);
void fn_1_1FF4(void);
void fn_1_2180(void);
void fn_1_26BC(void);
void fn_1_27B4(void);
void fn_1_2890(void);
void fn_1_2930(void);
void fn_1_2AA0(void);
void fn_1_2E48(void);
// cube.c
void fn_1_7888(void);
void fn_1_88EC(void);
// com.c
void fn_1_91BC(void);
// stage.c
void fn_1_B33C(M552Work *work, M552Model *models, s32 *data);
void fn_1_B588(s16 arg0);
void fn_1_B810(s32 *dst, s32 *src);
void fn_1_B834(s16 *dst, s16 *src);
void fn_1_B858(void);
void fn_1_BF98(void);
void fn_1_C14C(OMOBJ *obj);

extern MGTIMER *lbl_1_bss_490C;

s32 lbl_1_data_0[0x30] = {
    0x6E0000, 0x6E0001, 0x6E0002, 0x6E0003, 0x6E0004, 0x6E0005, 0x6E0006, 0x6E0007,
    0x6E0008, 0x6E0009, 0x6E000A, 0x6E000B, 0x6E000C, 0x6E000D, 0x6E000E, 0x6E000F,
    0x6E0010, 0x6E0011, 0x6E0012, 0x6E0013, 0x6E0014, 0x6E0015, 0x6E0016, 0x6E0017,
    0x6E0018, 0x6E0019, 0x6E001A, 0x6E001B, 0x6E001C, 0x6E001D, 0x6E001E, 0x6E001F,
    0x6E0020, 0x6E0021, 0x6E0022, 0x6E0023, 0x6E0024, 0x6E0025, 0x6E0026, 0x6E0027,
    0x6E0028, 0x6E0029, 0x6E002A, 0x6E002B, 0x6E002C, 0x6E002D, 0x6E002E, 0x6E002F,
};

u32 lbl_1_data_C0[0x28] = {
    0x6E0030, 0x6E0031, 0x6E0032, 0x6E0033, 0x6E0034, 0x6E0035, 0x6E0036, 0x6E0037,
    0x6E0038, 0x6E0039, 0x6E0044, 0x6E0045, 0x6E0046, 0x6E0047, 0x6E0048, 0x6E0049,
    0x6E004A, 0x6E004B, 0x6E004C, 0x6E004D, 0x6E004E, 0x6E004F, 0x6E0050, 0x6E0051,
    0x6E0052, 0x6E0053, 0x6E0054, 0x6E0055, 0x6E0056, 0x6E0057, 0x6E003A, 0x6E003B,
    0x6E003C, 0x6E003D, 0x6E003E, 0x6E003F, 0x6E0040, 0x6E0041, 0x6E0042, 0x6E0043,
};

s32 lbl_1_data_160[0xD][2] = {
    { 0x008C0000, 0x008C0002 },
    { 0x00330000, 0x00330002 },
    { 0x00B70000, 0x00B70002 },
    { 0x00ED0000, 0x00ED0002 },
    { 0x00E60000, 0x00E60002 },
    { 0x00170000, 0x00170002 },
    { 0x00E00000, 0x00E00002 },
    { 0x008C0000, 0x008C0002 },
    { 0x008C0000, 0x008C0002 },
    { 0x008C0000, 0x008C0002 },
    { 0x008C0000, 0x008C0002 },
    { 0x008C0000, 0x008C0002 },
    { 0x008C0000, 0x008C0002 },
};

MGSEQ_PARAM lbl_1_data_1C8 = {
    0,
    0,
    fn_1_148,
    fn_1_524,
    fn_1_568,
    fn_1_620,
    fn_1_664,
    fn_1_69C,
    fn_1_6E0,
    fn_1_700,
    fn_1_730,
};

VoidFunc lbl_1_data_1F0[4] = { fn_1_1C40, fn_1_1FF4, fn_1_2180, fn_1_26BC };
VoidFunc lbl_1_data_200[3] = { fn_1_27B4, fn_1_2890, fn_1_2930 };
VoidFunc lbl_1_data_20C[1] = { fn_1_2E48 };

char lbl_1_data_210[0xC] = "m552score01";
char lbl_1_data_21C[0xC] = "m552score02";
char lbl_1_data_228[0xC] = "m552score03";
char lbl_1_data_234[0xC] = "m552score04";
char *lbl_1_data_240[4] = { lbl_1_data_210, lbl_1_data_21C, lbl_1_data_228, lbl_1_data_234 };

char lbl_1_data_250[0x10] = "TL32m552chara01";
char lbl_1_data_260[0x10] = "TL32m552chara02";
char lbl_1_data_270[0x10] = "TL32m552chara03";
char lbl_1_data_280[0x10] = "TL32m552chara04";
char lbl_1_data_290[0x10] = "TL32m552chara05";
char lbl_1_data_2A0[0x10] = "TL32m552chara06";
char lbl_1_data_2B0[0x10] = "TL32m552chara07";
char lbl_1_data_2C0[0x10] = "TL32m552chara08";
char lbl_1_data_2D0[0x10] = "TL32m552chara09";
char lbl_1_data_2E0[0x10] = "TL32m552chara10";
char lbl_1_data_2F0[0x10] = "TL32m552chara11";
char lbl_1_data_300[0x10] = "TL32m552chara12";
char lbl_1_data_310[0x10] = "TL32m552chara13";
char *lbl_1_data_320[0xD] = {
    lbl_1_data_250, lbl_1_data_260, lbl_1_data_270, lbl_1_data_280, lbl_1_data_290,
    lbl_1_data_2A0, lbl_1_data_2B0, lbl_1_data_2C0, lbl_1_data_2D0, lbl_1_data_2E0,
    lbl_1_data_2F0, lbl_1_data_300, lbl_1_data_310,
};
char lbl_1_data_354[0xC] = "m552count01";

s32 lbl_1_bss_0;
OMOBJ *lbl_1_bss_4;
s16 lbl_1_bss_8;
u8 lbl_1_bss_A;
s16 lbl_1_bss_C[2][2];
OMCAMERAVIEW lbl_1_bss_14[4];
M552Model lbl_1_bss_84[0x25];
M552Eff lbl_1_bss_490[4];
M552Eff lbl_1_bss_530[0xC];
M552Eff lbl_1_bss_710[0x46];
M552Eff lbl_1_bss_1200[8];
M552Eff lbl_1_bss_1340[0xD0];
s16 lbl_1_bss_33C0;
s16 lbl_1_bss_33C2[2][200];
s16 lbl_1_bss_36E2[2][7];
M552Game lbl_1_bss_3700;
M552Work lbl_1_bss_4794;

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    s16 i;

    for (i = 0; i < 0x25; i++) {
        lbl_1_bss_84[i].mdl = -1;
    }
    fn_1_B33C(&lbl_1_bss_4794, lbl_1_bss_84, lbl_1_data_0);
    lbl_1_bss_4794.objMan = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_4794.objMan);
    MgSeqCreate(&lbl_1_data_1C8);
}

void fn_1_148(s16 arg0, s16 frameNo)
{
    Point3d camPos;
    Point3d camUp;
    Point3d camTarget;
    s16 temp_r3;

    fn_1_B588(0);
    fn_1_7888();
    fn_1_B810(lbl_1_data_160[lbl_1_bss_4794.rec[0].chr], lbl_1_data_160[lbl_1_bss_4794.rec[1].chr]);
    fn_1_B834(lbl_1_bss_C[0], lbl_1_bss_C[1]);
    fn_1_B858();
    fn_1_BF98();
    omAddObjEx(lbl_1_bss_4794.objMan, 0x7FDA, 0, 0, -1, fn_1_C14C);
    fn_1_B20();
    fn_1_734();
    temp_r3 = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(temp_r3);
    Hu3DGLightStaticSet(temp_r3, 1);
    omAddObjEx(lbl_1_bss_4794.objMan, 0x7FDA, 0, 0, -1, fn_1_15A4);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DShadowCreate(45.0f, 20.0f, 15000.0f);
    camPos.x = 0.0f;
    camPos.y = 3600.0f;
    camPos.z = -10.0f;
    camUp.x = 0.0f;
    camUp.y = 1.0f;
    camUp.z = 0.0f;
    camTarget.x = 0.0f;
    camTarget.y = 0.0f;
    camTarget.z = 0.0f;
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&camPos, &camUp, &camTarget);
    Hu3DModelShadowSet(lbl_1_bss_4794.models[0].mdl);
    Hu3DModelShadowSet(lbl_1_bss_4794.models[1].mdl);
    Hu3DModelShadowMapSet(lbl_1_bss_4794.models[2].mdl);
    lbl_1_bss_4794.plr[0].mot = 1;
    lbl_1_bss_4794.plr[0].speed = 1.0f;
    lbl_1_bss_4794.plr[0].time = 0.0f;
    lbl_1_bss_4794.plr[0].attrSet = 0x40000001;
    lbl_1_bss_4794.plr[1].mot = 1;
    lbl_1_bss_4794.plr[1].speed = 1.0f;
    lbl_1_bss_4794.plr[1].time = 0.0f;
    lbl_1_bss_4794.plr[1].attrSet = 0x40000001;
    lbl_1_bss_3700.p[0].pos.x = -400.0f;
    lbl_1_bss_3700.p[1].pos.x = 400.0f;
    lbl_1_bss_3700.p[0].pos.y = 0.0f;
    lbl_1_bss_3700.p[1].pos.y = 0.0f;
    lbl_1_bss_3700.p[0].pos.z = 125.0f;
    lbl_1_bss_3700.p[1].pos.z = 125.0f;
    MgSeqModeDelaySet((s16) (arg0 + 1), -1);
    MgSeqModeNext();
    lbl_1_bss_0 = MgSubModeGet();
}

void fn_1_524(s16 mode, s16 frameNo)
{
    lbl_1_data_1F0[lbl_1_bss_4794.flow[0]]();
}

void fn_1_568(s16 arg0, s16 frameNo)
{
    lbl_1_bss_4794.flow[0] = 0;
    lbl_1_bss_4794.flow[1] = 0;
    if (mgSubMode == 1) {
        MgTimerParamSet(lbl_1_bss_490C, 0x2A30, 0, 0);
    }
    if (mgSubMode == 2) {
        MgTimerParamSet(lbl_1_bss_490C, 0x4650, 0, 0);
    }
    MgSeqModeDelaySet((s16) (arg0 + 1), -1);
    fn_1_88EC();
}

void fn_1_620(s16 mode, s16 frameNo)
{
    lbl_1_data_200[lbl_1_bss_4794.flow[0]]();
}

void fn_1_664(s16 arg0, s16 frameNo)
{
    MgSeqModeDelaySet((s16) (arg0 + 1), -1);
    fn_1_2AA0();
}

void fn_1_69C(s16 mode, s16 frameNo)
{
    lbl_1_data_20C[lbl_1_bss_4794.flow[0]]();
}

void fn_1_6E0(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_700(s16 mode, s16 frameNo)
{
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_730(s16 mode, s16 frameNo)
{
}

void fn_1_734(void)
{
    s32 cams[5] = { 1, 2, 4, 8, 0x10 };
    s32 i;

    lbl_1_bss_4 = omAddObjEx(lbl_1_bss_4794.objMan, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_4->work[0] = 3;
    lbl_1_bss_14[0].center.x = 0.0f;
    lbl_1_bss_14[0].center.y = 500.0f;
    lbl_1_bss_14[0].center.z = 0.0f;
    lbl_1_bss_14[0].rot.x = 0.0f;
    lbl_1_bss_14[0].rot.y = 0.0f;
    lbl_1_bss_14[0].rot.z = 0.0f;
    lbl_1_bss_14[0].zoom = 300.0f;
    lbl_1_bss_14[1].center.x = 0.0f;
    lbl_1_bss_14[1].center.y = 0.0f;
    lbl_1_bss_14[1].center.z = 0.0f;
    lbl_1_bss_14[1].rot.x = 0.0f;
    lbl_1_bss_14[1].rot.y = 0.0f;
    lbl_1_bss_14[1].rot.z = 0.0f;
    lbl_1_bss_14[1].zoom = 1950.0f;
    Hu3DCameraCreate(0x1F);
    for (i = 0; i < 3; i++) {
        Hu3DCameraPerspectiveSet(cams[i], 45.0f, 20.0f, 50000.0f, 1.2f);
        Hu3DCameraViewportSet(cams[i], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(cams[i], 0, 0, 640, 480);
        CenterM[i].x = 0.0f;
        CenterM[i].y = 0.0f;
        CenterM[i].z = 500.0f;
        CRotM[i].x = -20.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CZoomM[i] = 900.0f;
    }
    Hu3DLayerHookSet(0xB, fn_1_AE8);
    fn_1_91BC();
}

void fn_1_AE8(s16 layerNo)
{
    if ((Hu3DCameraBit & 4) != 0) {
        Hu3DZClear();
    }
}

void fn_1_B20(void)
{
    Vec pos[11] = {
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { -400.0f, 0.0f, 125.0f },
        { 400.0f, 0.0f, 125.0f },
        { -400.0f, 0.0f, 125.0f },
        { 400.0f, 0.0f, 125.0f },
        { -400.0f, 0.0f, 125.0f },
        { 400.0f, 0.0f, 125.0f },
        { 0.0f, 0.0f, 0.0f },
    };
    s32 i;
    s32 j;
    M552Model *model;
    M552Eff *eff;

    for (i = 0; i < 0xB; i++) {
        model = &lbl_1_bss_84[i + 8];
        model->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 0xE], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(model->mdl, 1);
        if (i >= 4 && i < 0xA) {
            Hu3DModelCameraSet(model->mdl, 4);
            if (i == 4 || i == 5) {
                Hu3DModelLayerSet(model->mdl, 4);
            } else {
                Hu3DModelLayerSet(model->mdl, 5);
            }
        } else {
            Hu3DModelCameraSet(model->mdl, 1);
        }
        Hu3DModelPosSetV(model->mdl, &pos[i]);
        model->pos.x = pos[i].x;
        model->pos.y = pos[i].y;
        model->pos.z = pos[i].z;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        if (i == 0 || i == 1) {
            Hu3DMotionSpeedSet(model->mdl, 1.0f);
        } else {
            Hu3DMotionSpeedSet(model->mdl, 0.0f);
        }
        Hu3DMotionTimeSet(model->mdl, 0.0f);
        Hu3DModelAttrReset(model->mdl, 0x40000001);
    }
    for (i = 0; i < 4; i++) {
        eff = &lbl_1_bss_1340[i * 0x28];
        for (j = 0; j < 0x28; j++, eff++) {
            if (j == 0) {
                eff->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 6], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                eff->mdl = Hu3DModelLink(lbl_1_bss_1340[i * 0x28].mdl);
            }
            Hu3DModelAttrSet(eff->mdl, 1);
            Hu3DModelCameraSet(eff->mdl, 1);
            eff->pos.z = -100.0f;
        }
        eff = &lbl_1_bss_1340[i * 0xC + 0xA0];
        for (j = 0; j < 0xC; j++, eff++) {
            if (j == 0) {
                eff->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 0xA], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                eff->mdl = Hu3DModelLink(lbl_1_bss_1340[i * 0xC + 0xA0].mdl);
            }
            Hu3DModelAttrSet(eff->mdl, 1);
            Hu3DModelCameraSet(eff->mdl, 2);
            eff->pos.z = -100.0f;
        }
        eff = &lbl_1_bss_1200[i * 2];
        for (j = 0; j < 2; j++, eff++) {
            eff->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 0xA], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(eff->mdl, 1);
            Hu3DModelAttrSet(eff->mdl, 1);
        }
        eff = &lbl_1_bss_490[i];
        eff->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 6], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(eff->mdl, 1);
        Hu3DModelAttrSet(eff->mdl, 1);
        eff->pos.z = -100.0f;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            model = &lbl_1_bss_84[i * 6 + j + 0x13];
            if (i == 0) {
                model->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[j + 0x19], HU_MEMNUM_OVL, HEAP_MODEL));
            } else {
                model->mdl = Hu3DModelLink(*(s16 *) ((u8 *) lbl_1_bss_4794.models + j * 0x1C + 0x214));
            }
            Hu3DModelAttrSet(model->mdl, 1);
            Hu3DModelCameraSet(model->mdl, 1);
            Hu3DModelPosSet(model->mdl, (f32) ((i * 0x3FC) - 0x1FE), 0.0f, 0.0f);
            model->pos.x = (f32) ((i * 0x3FC) - 0x1FE);
            model->pos.y = 0.0f;
            model->pos.z = 0.0f;
            lbl_1_bss_36E2[i][j] = Hu3DTexScrollCreate(model->mdl, lbl_1_data_354);
        }
    }
    for (i = 0; i < 4; i++) {
        model = &lbl_1_bss_84[i + 0x1F];
        model->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 0x1F], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(model->mdl, 1);
        Hu3DModelCameraSet(model->mdl, 1);
        Hu3DModelPosSet(model->mdl, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        model = &lbl_1_bss_84[i + 0x23];
        model->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[lbl_1_bss_4794.rec[i].chr + 0x23], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(model->mdl, 1);
        Hu3DModelCameraSet(model->mdl, 1);
        Hu3DModelPosSet(model->mdl, (f32) ((i * 0x320) - 0x190), 0.0f, 0.0f);
        model->pos.x = (f32) ((i * 0x320) - 0x190);
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        lbl_1_bss_36E2[i][6] = Hu3DTexScrollCreate(model->mdl, lbl_1_data_320[lbl_1_bss_4794.rec[i].chr]);
    }
    for (i = 0; i < 2; i++) {
        fn_1_132C(i);
    }
}

void fn_1_132C(s32 arg0)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 10; k++) {
                lbl_1_bss_33C2[arg0][i * 0x32 + j * 0xA + k] = -1;
                if (j != 0 || k < 4) {
                    lbl_1_bss_33C2[arg0][i * 0x32 + j * 0xA + k] = espEntry(lbl_1_data_C0[k + i * 10], 0xD2, 0);
                    espDispOff(lbl_1_bss_33C2[arg0][i * 0x32 + j * 0xA + k]);
                    espDrawNoSet(lbl_1_bss_33C2[arg0][i * 0x32 + j * 0xA + k], 0);
                }
            }
        }
    }
    lbl_1_bss_33C0 = espEntry(0x6E0058, 0xF, 0);
    espDispOff(lbl_1_bss_33C0);
}

void fn_1_14D0(M552Eff *eff)
{
    HU3DMODEL *model;
    HSFMATERIAL *mat;
    HSFDATA *hsf;
    f32 cnt;
    s32 i;

    model = &Hu3DData[eff->mdl];
    hsf = model->hsf;
    mat = hsf->material;
    eff->cnt++;
    cnt = eff->cnt;
    for (i = 0; i < model->hsf->materialNum; i++, mat++) {
        mat->invAlpha = cnt / 20.0f;
    }
    if (eff->cnt == 0x14) {
        eff->state = 0;
    }
}

void fn_1_15A4(OMOBJ *obj)
{
    M552Model *model;
    M552Eff *eff;
    HSFDATA *hsf;
    HSFMATERIAL *mat;
    HU3DMODEL *hmodel;
    f32 cnt;
    s32 i;
    s32 j;

    model = lbl_1_bss_84;
    eff = lbl_1_bss_1340;
    for (i = 0; i < 0x25; i++, model++) {
        if (model->mdl >= 0) {
            Hu3DModelPosSetV(model->mdl, &model->pos);
            Hu3DModelRotSetV(model->mdl, &model->rot);
        }
    }
    for (i = 0; i < 0xD0; i++, eff++) {
        if (eff->state != 0) {
            Hu3DModelPosSetV(eff->mdl, &eff->pos);
            Hu3DModelRotSetV(eff->mdl, &eff->rot);
            if (eff->state != 3) {
                eff->cnt++;
            }
            if (eff->cnt == 0x64) {
                Hu3DMotionTimeSet(eff->mdl, 0.0f);
                eff->cnt = 0;
            }
        }
    }
    eff = lbl_1_bss_710;
    for (i = 0; i < 0x46; i++, eff++) {
        if (eff->state != 0) {
            Hu3DModelPosSetV(eff->mdl, &eff->pos);
            Hu3DModelRotSet(eff->mdl, 0.0f, 0.0f, 0.0f);
            if (eff->state == 2) {
                hmodel = &Hu3DData[eff->mdl];
                hsf = hmodel->hsf;
                mat = hsf->material;
                eff->cnt++;
                cnt = eff->cnt;
                for (j = 0; j < hmodel->hsf->materialNum; j++, mat++) {
                    mat->invAlpha = cnt / 20.0f;
                }
                if (eff->cnt == 0x14) {
                    eff->state = 0;
                }
                if (eff->state == 0) {
                    Hu3DModelKill(eff->mdl);
                    eff->cnt = 0;
                }
            }
        }
    }
    eff = lbl_1_bss_530;
    for (i = 0; i < 0xC; i++, eff++) {
        if (eff->state != 0) {
            Hu3DModelPosSetV(eff->mdl, &eff->pos);
            Hu3DModelRotSetV(eff->mdl, &eff->rot);
        }
    }
}

void fn_1_1810(s32 arg0, f32 farg0)
{
    HU3DMODEL *model;
    HSFMATERIAL *mat;
    HSFDATA *hsf;
    s32 i;

    model = &Hu3DData[lbl_1_bss_4794.models[arg0].mdl];
    hsf = model->hsf;
    mat = hsf->material;
    for (i = 0; i < model->hsf->materialNum; i++, mat++) {
        mat->invAlpha = farg0;
    }
}

void fn_1_188C(void)
{
    lbl_1_bss_8 = Hu3DHookFuncCreate(fn_1_1914);
    Hu3DModelLayerSet(lbl_1_bss_8, 5);
    Hu3DModelCameraSet(lbl_1_bss_8, 1);
}

void fn_1_18E8(void)
{
    Hu3DModelKill(lbl_1_bss_8);
}

static const GXColor lbl_1_rodata_110 = { 0, 0, 0, 0 };

void fn_1_1914(HU3DMODEL *modelP, f32 (*mtx)[3][4])
{
    GXColor color;
    Mtx44 ortho;

    color = lbl_1_rodata_110;
    color.a = lbl_1_bss_A;
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    C_MTXOrtho(ortho, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -16777215.0f);
    GXSetProjection(ortho, GX_ORTHOGRAPHIC);
    PSMTXIdentity(*mtx);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetChanCtrl(GX_COLOR1A1, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    PORT_WGP16(0);
    PORT_WGP16(0);
    PORT_WGP16(0);
    PORT_WGP16(0x280);
    PORT_WGP16(0);
    PORT_WGP16(0);
    PORT_WGP16(0x280);
    PORT_WGP16(0x1E0);
    PORT_WGP16(0);
    PORT_WGP16(0);
    PORT_WGP16(0x1E0);
    PORT_WGP16(0);
}

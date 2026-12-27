#include "REL/m542dll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "dolphin/gx.h"
#include "math.h"

#ifdef TARGET_PC
/* the write-gather pipe is a host buffer here, a raw store to 0xCC008000 would crash */
#define PORT_WGP16(v) GXPosition1x16(v)
#else
#define PORT_WGP16(v) *(volatile u16 *) 0xCC008000 = v
#endif

typedef struct M542Tex_s {
    f32 x;
    f32 y;
} M542Tex;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_248(s16 arg0, s16 frameNo);
void fn_1_7A0(s16 mode, s16 frameNo);
void fn_1_7E4(s16 arg0, s16 frameNo);
void fn_1_838(s16 mode, s16 frameNo);
void fn_1_9F0(s16 arg0, s16 frameNo);
void fn_1_B70(s16 mode, s16 frameNo);
void fn_1_CC4(s16 mode, s16 frameNo);
void fn_1_CE8(s16 mode, s16 frameNo);
void fn_1_D1C(s16 mode, s16 frameNo);
void fn_1_D3C(OMOBJ *obj);
void fn_1_E20(s32 arg0, f32 farg0);
void fn_1_E9C(M542Model *model);
void fn_1_FC8(void);
void fn_1_249C(void);
void fn_1_24F8(void);
void fn_1_2524(HU3DMODEL *modelP, f32 (*mtx)[3][4]);

s32 lbl_1_data_0[0x20] = {
    0x640000, 0x640001, 0x640002, 0x640003, 0x640004, 0x640005,
    0x640010, 0x640011, 0x640012, 0x640013, 0x640014, 0x640015,
    0x640016, 0x640006, 0x640007, 0x640008, 0x640009, 0x64000A,
    0x64000B, 0x64000C, 0x64000D, 0x64000E, 0x64000F, 0x64001A,
    0x640019, 0x640018, 0x640017, 0x64001B, 0x64001C, 0x64001D,
    0x64001E, 0x64001F,
};

s32 lbl_1_data_80[0xD][9] = {
    { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C0008, 0x008C0009, 0x008C000A, 0x008C002F, 0x008C002B, 0x008C0079 },
    { 0x00330000, 0x00330003, 0x00330004, 0x00330008, 0x00330009, 0x0033000A, 0x0033002F, 0x0033002B, 0x00330079 },
    { 0x00B70000, 0x00B70003, 0x00B70004, 0x00B70008, 0x00B70009, 0x00B7000A, 0x00B7002F, 0x00B7002B, 0x00B70079 },
    { 0x00ED0000, 0x00ED0003, 0x00ED0004, 0x00ED0008, 0x00ED0009, 0x00ED000A, 0x00ED002F, 0x00ED002B, 0x00ED0079 },
    { 0x00E60000, 0x00E60003, 0x00E60004, 0x00E60008, 0x00E60009, 0x00E6000A, 0x00E6002F, 0x00E6002B, 0x00E60079 },
    { 0x00170000, 0x00170003, 0x00170004, 0x00170008, 0x00170009, 0x0017000A, 0x0017002F, 0x0017002B, 0x00170079 },
    { 0x00E00000, 0x00E00003, 0x00E00004, 0x00E00008, 0x00E00009, 0x00E0000A, 0x00E0002F, 0x00E0002B, 0x00E00079 },
    { 0x002D0000, 0x002D0003, 0x002D0004, 0x002D0008, 0x002D0009, 0x002D000A, 0x002D002F, 0x002D002B, 0x002D0079 },
    { 0x00C90000, 0x00C90003, 0x00C90004, 0x00C90008, 0x00C90009, 0x00C9000A, 0x00C9002F, 0x00C9002B, 0x00C90079 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B00009, 0x00B0000A, 0x00B0002F, 0x00B0002B, 0x00B00079 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B00009, 0x00B0000A, 0x00B0002F, 0x00B0002B, 0x00B00079 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B00009, 0x00B0000A, 0x00B0002F, 0x00B0002B, 0x00B00079 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B00009, 0x00B0000A, 0x00B0002F, 0x00B0002B, 0x00B00079 },
};

MGSEQ_PARAM lbl_1_data_254 = {
    0,
    0,
    fn_1_248,
    fn_1_7A0,
    fn_1_7E4,
    fn_1_838,
    fn_1_9F0,
    fn_1_B70,
    fn_1_CC4,
    fn_1_CE8,
    fn_1_D1C,
};

M542Func lbl_1_data_27C[4] = { fn_1_2858, fn_1_2978, fn_1_2A14, fn_1_2AD0 };
M542Func lbl_1_data_28C[3] = { fn_1_2BDC, fn_1_2DAC, fn_1_2F90 };
s32 lbl_1_data_298 = -1;
M542Func lbl_1_data_29C[3] = { fn_1_5420, fn_1_5D30, fn_1_6A30 };

M542Tex lbl_1_data_2A8[0xD] = {
    { 0.0f, 0.0f },
    { 0.25f, 0.0f },
    { 0.5f, 0.0f },
    { 0.75f, 0.0f },
    { 0.0f, 0.25f },
    { 0.25f, 0.25f },
    { 0.5f, 0.25f },
    { 0.75f, 0.25f },
    { 0.0f, 0.25f },
    { 0.25f, 0.5f },
    { 0.25f, 0.5f },
    { 0.25f, 0.5f },
    { 0.25f, 0.5f },
};

char lbl_1_data_310[0xC] = "m542count01";
char lbl_1_data_31C[0x14] = "TL32m542burst01";

s16 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_C;
u8 lbl_1_bss_10;
u8 lbl_1_bss_14[0x40];
u8 lbl_1_bss_54[0x24];
OMCAMERAVIEW lbl_1_bss_78[4];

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
    s16 j;

    for (i = 0; i < 0x22; i++) {
        lbl_1_bss_1588[i].modelId = -1;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x1E; j++) {
            lbl_1_bss_E8[i][j].active = 0;
            lbl_1_bss_E8[i][j].modelId = -1;
        }
    }
    fn_1_84D0(&lbl_1_bss_1954, lbl_1_bss_1588, lbl_1_data_0);
    lbl_1_bss_1954.objMan = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_1954.objMan);
    omAddObjEx(lbl_1_bss_1954.objMan, 0x7FDA, 0, 0, -1, omOutView);
    omAddObjEx(lbl_1_bss_1954.objMan, 0x7FDA, 0, 0, -1, fn_1_8C94);
    omAddObjEx(lbl_1_bss_1954.objMan, 0x7FDA, 0, 0, -1, fn_1_94B4);
    MgSeqCreate(&lbl_1_data_254);
}

void fn_1_248(s16 arg0, s16 frameNo)
{
    Point3d camPos;
    Point3d camUp;
    Point3d camTarget;
    s16 temp_r3;

    fn_1_871C(0);
    fn_1_89DC(lbl_1_data_80[lbl_1_bss_1954.pl[0].plIdx], lbl_1_data_80[lbl_1_bss_1954.pl[1].plIdx]);
    fn_1_8A00(lbl_1_bss_54, lbl_1_bss_54 + 0x12);
    fn_1_8A24();
    fn_1_9150();
    omAddObjEx(lbl_1_bss_1954.objMan, 0x7FDA, 0, 0, -1, fn_1_92A4);
    fn_1_FC8();
    Center.x = 0.0f;
    Center.y = 275.0f;
    Center.z = 0.0f;
    CRot.x = -50.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 800.0f;
    lbl_1_bss_78[0].center.x = 0.0f;
    lbl_1_bss_78[0].center.y = 185.0f;
    lbl_1_bss_78[0].center.z = 0.0f;
    lbl_1_bss_78[0].rot.x = -10.0f;
    lbl_1_bss_78[0].rot.y = 0.0f;
    lbl_1_bss_78[0].rot.z = 0.0f;
    lbl_1_bss_78[0].zoom = 1120.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    temp_r3 = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(temp_r3);
    Hu3DGLightStaticSet(temp_r3, 1);
    omAddObjEx(lbl_1_bss_1954.objMan, 0x7FDA, 0, 0, -1, fn_1_D3C);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DShadowCreate(45.0f, 20.0f, 15000.0f);
    camPos.x = 0.0f;
    camPos.y = 1200.0f;
    camPos.z = 600.0f;
    camUp.x = 0.0f;
    camUp.y = 1.0f;
    camUp.z = 0.0f;
    camTarget.x = 0.0f;
    camTarget.y = 0.0f;
    camTarget.z = 0.0f;
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet((Point3d *) &camPos, (Point3d *) &camUp, (Point3d *) &camTarget);
    Hu3DModelShadowSet(lbl_1_bss_1954.models[32].modelId);
    Hu3DModelShadowSet(lbl_1_bss_1954.models[33].modelId);
    Hu3DModelShadowMapSet(lbl_1_bss_1954.models[0].modelId);
    lbl_1_bss_1954.anim[0].motNo = 0;
    lbl_1_bss_1954.anim[0].speed = 1.0f;
    lbl_1_bss_1954.anim[0].time = 0.0f;
    lbl_1_bss_1954.anim[0].attr = 0x40000001;
    lbl_1_bss_1954.anim[1].motNo = 0;
    lbl_1_bss_1954.anim[1].speed = 1.0f;
    lbl_1_bss_1954.anim[1].time = 0.0f;
    lbl_1_bss_1954.anim[1].attr = 0x40000001;
    fn_1_4994();
    lbl_1_bss_10 = 0;
    fn_1_249C();
    Hu3DModelAttrReset(lbl_1_bss_0, 1);
    MgSeqModeDelaySet((s16) (arg0 + 1), -1);
    MgSeqModeNext();
}

void fn_1_7A0(s16 mode, s16 frameNo)
{
    lbl_1_data_27C[lbl_1_bss_1954.flow[0]]();
}

void fn_1_7E4(s16 arg0, s16 frameNo)
{
    lbl_1_bss_1954.flow[0] = 0;
    lbl_1_bss_1954.flow[1] = 0;
    MgSeqModeDelaySet((s16) (arg0 + 1), -1);
}

void fn_1_838(s16 mode, s16 frameNo)
{
    lbl_1_data_28C[lbl_1_bss_1954.flow[0]]();
    if (lbl_1_bss_4 != 0 || lbl_1_bss_8 != 0) {
        if (lbl_1_bss_C >= 0x12C) {
            if (lbl_1_data_298 < 0) {
                lbl_1_data_298 = HuAudFXPlay(0x812);
            }
            lbl_1_bss_8 = (lbl_1_bss_8 + 1) % 48;
            lbl_1_bss_10 = (96.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_8 * 0xB4) / 48)) / 180.0));
        }
    } else if (lbl_1_data_298 >= 0) {
        HuAudFXFadeOut(lbl_1_data_298, 0x14);
        lbl_1_data_298 = -1;
    }
}

void fn_1_9F0(s16 arg0, s16 frameNo)
{
    if (lbl_1_data_298 >= 0) {
        HuAudFXFadeOut(lbl_1_data_298, 0x14);
        lbl_1_data_298 = -1;
    }
    MgSeqModeDelaySet((s16) (arg0 + 1), -1);
    fn_1_5120();
    if ((lbl_1_bss_4 != 0 || lbl_1_bss_8 != 0) && lbl_1_bss_C >= 0x12C) {
        lbl_1_bss_8 = (lbl_1_bss_8 + 1) % 48;
        lbl_1_bss_10 = (96.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_8 * 0xB4) / 48)) / 180.0));
    }
}

void fn_1_B70(s16 mode, s16 frameNo)
{
    lbl_1_data_29C[lbl_1_bss_1954.flow[0]]();
    if ((lbl_1_bss_4 != 0 || lbl_1_bss_8 != 0) && lbl_1_bss_C >= 0x12C) {
        lbl_1_bss_8 = (lbl_1_bss_8 + 1) % 48;
        lbl_1_bss_10 = (96.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_8 * 0xB4) / 48)) / 180.0));
    }
}

void fn_1_CC4(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
    fn_1_737C();
}

void fn_1_CE8(s16 mode, s16 frameNo)
{
    fn_1_737C();
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_D1C(s16 mode, s16 frameNo)
{
    fn_1_24F8();
}

void fn_1_D3C(OMOBJ *obj)
{
    s32 i;
    s32 k;
    M542Model *model;
    M542Obj *o;

    model = lbl_1_bss_1588;
    for (i = 0; i < 0x22; i++, model++) {
        if (model->modelId >= 0) {
            Hu3DModelPosSetV(model->modelId, &model->pos);
            Hu3DModelRotSetV(model->modelId, &model->rot);
        }
    }
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 0x1E; k++) {
            o = &lbl_1_bss_E8[i][k];
            if (o->active != 0) {
                Hu3DModelPosSetV(o->modelId, &o->pos);
                Hu3DModelRotSetV(o->modelId, &o->rot);
            }
        }
    }
}

void fn_1_E20(s32 arg0, f32 farg0)
{
    HU3DMODEL *model;
    HSFMATERIAL *mat;
    HSFDATA *hsf;
    s32 i;

    model = &Hu3DData[lbl_1_bss_1954.models[arg0].modelId];
    hsf = model->hsf;
    mat = hsf->material;
    for (i = 0; i < model->hsf->materialNum; i++, mat++) {
        mat->invAlpha = farg0;
    }
}

void fn_1_E9C(M542Model *model)
{
    Hu3DModelAttrSet(model->modelId, 1);
    Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
    model->pos.x = 0.0f;
    model->pos.y = 0.0f;
    model->pos.z = 0.0f;
    model->rot.x = 0.0f;
    model->rot.y = 0.0f;
    model->rot.z = 0.0f;
    Hu3DModelCameraSet(model->modelId, 1);
    Hu3DMotionTimeSet(model->modelId, 0.0f);
    Hu3DMotionSpeedSet(model->modelId, 0.0f);
    Hu3DModelAttrReset(model->modelId, 1);
}

void fn_1_FC8(void)
{
    M542Model *model;
    s32 i;
    s32 j;

    model = &lbl_1_bss_1588[6];
    model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[6], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(model->modelId, 1);
    Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
    model->pos.x = 0.0f;
    model->pos.y = 0.0f;
    model->pos.z = 0.0f;
    model->rot.x = 0.0f;
    model->rot.y = 0.0f;
    model->rot.z = 0.0f;
    Hu3DModelCameraSet(model->modelId, 1);
    Hu3DMotionTimeSet(model->modelId, 0.0f);
    Hu3DMotionSpeedSet(model->modelId, 0.0f);
    Hu3DModelAttrReset(model->modelId, 1);
    for (i = 0; i < 4; i++) {
        model = &lbl_1_bss_1588[i + 7];
        model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 7], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        Hu3DModelCameraSet(model->modelId, 1);
        Hu3DMotionTimeSet(model->modelId, 0.0f);
        Hu3DMotionSpeedSet(model->modelId, 0.0f);
        Hu3DModelAttrReset(model->modelId, 1);
        Hu3DModelAttrReset(model->modelId, 0x40000001);
        if (i >= 2) {
            Hu3DModelShadowMapSet(model->modelId);
        }
    }
    for (i = 0; i < 2; i++) {
        model = &lbl_1_bss_1588[i + 0xB];
        if (i == 0) {
            model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[0xB], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            model->modelId = Hu3DModelLink(lbl_1_bss_1954.models[11].modelId);
        }
        Hu3DModelAttrSet(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        Hu3DModelCameraSet(model->modelId, 1);
        Hu3DMotionTimeSet(model->modelId, 0.0f);
        Hu3DMotionSpeedSet(model->modelId, 0.0f);
        Hu3DModelAttrReset(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, -210.0f + (420.0f * (f32) i), 0.0f, 254.0f);
        model->pos.x = -210.0f + (420.0f * (f32) i);
        model->pos.y = 0.0f;
        model->pos.z = 254.0f;
        Hu3DModelShadowMapSet(model->modelId);
    }
    for (i = 0; i < 2; i++) {
        model = &lbl_1_bss_1588[i + 0xD];
        if (i == 0) {
            model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[0xC], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            model->modelId = Hu3DModelLink(lbl_1_bss_1954.models[13].modelId);
        }
        Hu3DModelAttrSet(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        Hu3DModelCameraSet(model->modelId, 1);
        Hu3DMotionTimeSet(model->modelId, 0.0f);
        Hu3DMotionSpeedSet(model->modelId, 0.0f);
        Hu3DModelAttrReset(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, -210.0f + (420.0f * (f32) i), 0.0f, 254.0f);
        model->pos.x = -210.0f + (420.0f * (f32) i);
        model->pos.y = 0.0f;
        model->pos.z = 254.0f;
        Hu3DModelAttrSet(model->modelId, 1);
    }
    for (i = 0; i < 2; i++) {
        model = &lbl_1_bss_1588[i + 0xF];
        if (lbl_1_bss_1954.pl[i].charNo > 9) {
            model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[0x16], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[lbl_1_bss_1954.pl[i].charNo + 0xD], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DModelAttrSet(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        Hu3DModelCameraSet(model->modelId, 1);
        Hu3DMotionTimeSet(model->modelId, 0.0f);
        Hu3DMotionSpeedSet(model->modelId, 0.0f);
        Hu3DModelAttrReset(model->modelId, 1);
        Hu3DModelLayerSet(model->modelId, 4);
        Hu3DModelPosSet(model->modelId, -290.0f + (580.0f * (f32) i), 132.0f, -128.0f);
        model->pos.x = -290.0f + (580.0f * (f32) i);
        model->pos.y = 132.0f;
        model->pos.z = -128.0f;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 2; j++) {
            model = &lbl_1_bss_1588[0x11 + i + (j * 5)];
            model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 0x17], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(model->modelId, 1);
            Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
            model->pos.x = 0.0f;
            model->pos.y = 0.0f;
            model->pos.z = 0.0f;
            model->rot.x = 0.0f;
            model->rot.y = 0.0f;
            model->rot.z = 0.0f;
            Hu3DModelCameraSet(model->modelId, 1);
            Hu3DMotionTimeSet(model->modelId, 0.0f);
            Hu3DMotionSpeedSet(model->modelId, 0.0f);
            Hu3DModelAttrReset(model->modelId, 1);
            Hu3DModelPosSet(model->modelId, -210.0f + (420.0f * (f32) j), 0.0f, 0.0f);
            model->pos.x = -210.0f + (420.0f * (f32) j);
            model->pos.y = 0.0f;
            model->pos.z = 0.0f;
            if (i == 4) {
                Hu3DMotionTimeSet(model->modelId, 30.0f);
                Hu3DMotionSpeedSet(model->modelId, 0.0f);
                Hu3DModelAttrSet(model->modelId, 0x40000001);
            } else {
                lbl_1_bss_1940[j][i] = Hu3DTexScrollCreate(model->modelId, lbl_1_data_310);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        model = &lbl_1_bss_1588[i + 0x1B];
        model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[i + 0x1C], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        Hu3DModelCameraSet(model->modelId, 1);
        Hu3DMotionTimeSet(model->modelId, 0.0f);
        Hu3DMotionSpeedSet(model->modelId, 0.0f);
        Hu3DModelAttrReset(model->modelId, 1);
        Hu3DModelLayerSet(model->modelId, 4);
        Hu3DModelPosSet(model->modelId, -290.0f + (580.0f * (f32) i), 132.0f, -128.0f);
        model->pos.x = -290.0f + (580.0f * (f32) i);
        model->pos.y = 132.0f;
        model->pos.z = -128.0f;
        Hu3DModelAttrSet(model->modelId, 1);
        lbl_1_bss_1940[i][4] = Hu3DTexScrollCreate(model->modelId, lbl_1_data_31C);
        Hu3DTexScrollPosSet(lbl_1_bss_1940[i][4], lbl_1_data_2A8[lbl_1_bss_1954.pl[i].charNo].x, lbl_1_data_2A8[lbl_1_bss_1954.pl[i].charNo].y, 0.0f);
    }
    model = &lbl_1_bss_1588[0x1D];
    model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[0x1E], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(model->modelId, 1);
    Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
    model->pos.x = 0.0f;
    model->pos.y = 0.0f;
    model->pos.z = 0.0f;
    model->rot.x = 0.0f;
    model->rot.y = 0.0f;
    model->rot.z = 0.0f;
    Hu3DModelCameraSet(model->modelId, 1);
    Hu3DMotionTimeSet(model->modelId, 0.0f);
    Hu3DMotionSpeedSet(model->modelId, 0.0f);
    Hu3DModelAttrReset(model->modelId, 1);
    Hu3DModelAttrSet(model->modelId, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x1E; j++) {
            lbl_1_bss_E8[i][j].modelId = Hu3DModelLink(model->modelId);
            Hu3DModelAttrSet(model->modelId, 1);
            Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
            model->pos.x = 0.0f;
            model->pos.y = 0.0f;
            model->pos.z = 0.0f;
            model->rot.x = 0.0f;
            model->rot.y = 0.0f;
            model->rot.z = 0.0f;
            Hu3DModelCameraSet(model->modelId, 1);
            Hu3DMotionTimeSet(model->modelId, 0.0f);
            Hu3DMotionSpeedSet(model->modelId, 0.0f);
            Hu3DModelAttrReset(model->modelId, 1);
            Hu3DModelAttrSet(lbl_1_bss_E8[i][j].modelId, 1);
            Hu3DModelLayerSet(lbl_1_bss_E8[i][j].modelId, 5);
        }
    }
    for (i = 0; i < 2; i++) {
        model = &lbl_1_bss_1588[i + 0x1E];
        model->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_0[0x1F], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(model->modelId, 1);
        Hu3DModelPosSet(model->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model->modelId, 0.0f, 0.0f, 0.0f);
        model->pos.x = 0.0f;
        model->pos.y = 0.0f;
        model->pos.z = 0.0f;
        model->rot.x = 0.0f;
        model->rot.y = 0.0f;
        model->rot.z = 0.0f;
        Hu3DModelCameraSet(model->modelId, 1);
        Hu3DMotionTimeSet(model->modelId, 0.0f);
        Hu3DMotionSpeedSet(model->modelId, 0.0f);
        Hu3DModelAttrReset(model->modelId, 1);
        Hu3DModelLayerSet(model->modelId, 5);
        Hu3DModelPosSet(model->modelId, -290.0f + (580.0f * (f32) i), 464.0f, -128.0f);
        model->pos.x = -290.0f + (580.0f * (f32) i);
        model->pos.y = 464.0f;
        model->pos.z = -128.0f;
        Hu3DModelAttrSet(model->modelId, 1);
    }
}

void fn_1_249C(void)
{
    lbl_1_bss_0 = Hu3DHookFuncCreate(fn_1_2524);
    Hu3DModelLayerSet(lbl_1_bss_0, 6);
    Hu3DModelCameraSet(lbl_1_bss_0, 1);
}

void fn_1_24F8(void)
{
    Hu3DModelKill(lbl_1_bss_0);
}

static const GXColor lbl_1_rodata_A4 = { 0, 0, 0, 0 };

void fn_1_2524(HU3DMODEL *modelP, f32 (*mtx)[3][4])
{
    GXColor color;
    Mtx44 ortho;

    color = lbl_1_rodata_A4;
    color.r = 0xFF;
    color.a = lbl_1_bss_10;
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

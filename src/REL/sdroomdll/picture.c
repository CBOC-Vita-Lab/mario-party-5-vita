#include "REL/sdroomdll.h"
#ifdef TARGET_PC
#include "port/game_main.h"
#endif
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "humath.h"
#include "math.h"

// The original calls sprintf without crclr (no varargs prototype in view).
#ifndef TARGET_PC
int sprintf();
#else
#include <stdio.h>
#endif

typedef struct SdRoomPicSlot_s {
    /* 0x0 */ s16 model;
    /* 0x2 */ s16 anim;
    /* 0x4 */ ANIMDATA *animData;
    /* 0x8 */ void *buf;
} SdRoomPicSlot; // size 0xC

static void fn_1_19928(void);
static void fn_1_19FC0(void);
static void fn_1_1A17C(void);
static void fn_1_1A850(s16 layerNo);
static void fn_1_1A958(void);
static void fn_1_1B640(void);
static void fn_1_1B72C(s16 no);
static void fn_1_1BCD4(s16 no);
static void fn_1_1BDF8(float alpha);
void fn_1_1C13C(void);

OMCAMERAVIEW lbl_1_data_1860 = { { 433.0f, 200.0f, 250.0f }, { 0.0f, 240.0f, 0.0f }, 840.0f };
OMCAMERAVIEW lbl_1_data_187C = { { 0.0f, 100.0f, 0.0f }, { 330.0f, 0.0f, 0.0f }, 5300.0f };
Vec lbl_1_data_1898 = { 1314.6f, 335.0f, 759.0f };
Vec lbl_1_data_18A4[2] = { { 1344.6f, 335.0f, 707.0f }, { 1287.1f, 335.0f, 806.6f } };
Vec lbl_1_data_18BC[3] = {
    { 1314.6f, 335.0f, 759.0f },
    { 1344.6f, 220.0f, 707.0f },
    { 1287.1f, 220.0f, 806.6f },
};
Vec lbl_1_data_18E0[4] = {
    { 1344.6f, 335.0f, 707.0f },
    { 1287.1f, 335.0f, 806.6f },
    { 1344.6f, 220.0f, 707.0f },
    { 1287.1f, 220.0f, 806.6f },
};
Vec lbl_1_data_1910[5] = {
    { 1344.6f, 335.0f, 707.0f },
    { 1287.1f, 335.0f, 806.6f },
    { 1372.1f, 220.0f, 659.4f },
    { 1314.6f, 220.0f, 759.0f },
    { 1257.1f, 220.0f, 858.5f },
};
Vec lbl_1_data_194C[6] = {
    { 1372.1f, 335.0f, 659.4f },
    { 1314.6f, 335.0f, 759.0f },
    { 1257.1f, 335.0f, 858.5f },
    { 1372.1f, 220.0f, 659.4f },
    { 1314.6f, 220.0f, 759.0f },
    { 1257.1f, 220.0f, 858.5f },
};
Vec lbl_1_data_1994[7] = {
    { 1372.1f, 335.0f, 659.4f },
    { 1314.6f, 335.0f, 759.0f },
    { 1257.1f, 335.0f, 858.5f },
    { 1402.1f, 220.0f, 607.4f },
    { 1344.6f, 220.0f, 707.0f },
    { 1287.1f, 220.0f, 806.6f },
    { 1229.6f, 220.0f, 906.2f },
};
Vec lbl_1_data_19E8[8] = {
    { 1402.1f, 335.0f, 607.4f },
    { 1344.6f, 335.0f, 707.0f },
    { 1287.1f, 335.0f, 806.6f },
    { 1229.6f, 335.0f, 906.2f },
    { 1402.1f, 220.0f, 607.4f },
    { 1344.6f, 220.0f, 707.0f },
    { 1287.1f, 220.0f, 806.6f },
    { 1229.6f, 220.0f, 906.2f },
};
Vec lbl_1_data_1A48[9] = {
    { 1402.1f, 335.0f, 607.4f },
    { 1344.6f, 335.0f, 707.0f },
    { 1287.1f, 335.0f, 806.6f },
    { 1229.6f, 335.0f, 906.2f },
    { 1429.6f, 220.0f, 559.4f },
    { 1372.1f, 220.0f, 659.4f },
    { 1314.6f, 220.0f, 759.0f },
    { 1257.1f, 220.0f, 858.5f },
    { 1199.6f, 220.0f, 958.1f },
};
Vec lbl_1_data_1AB4[10] = {
    { 1429.6f, 335.0f, 559.8f },
    { 1372.1f, 335.0f, 659.4f },
    { 1314.6f, 335.0f, 759.0f },
    { 1257.1f, 335.0f, 858.5f },
    { 1199.6f, 335.0f, 958.1f },
    { 1429.6f, 220.0f, 559.4f },
    { 1372.1f, 220.0f, 659.4f },
    { 1314.6f, 220.0f, 759.0f },
    { 1257.1f, 220.0f, 858.5f },
    { 1199.6f, 220.0f, 958.1f },
};
Vec *lbl_1_data_1B2C[10] = {
    &lbl_1_data_1898,
    lbl_1_data_18A4,
    lbl_1_data_18BC,
    lbl_1_data_18E0,
    lbl_1_data_1910,
    lbl_1_data_194C,
    lbl_1_data_1994,
    lbl_1_data_19E8,
    lbl_1_data_1A48,
    lbl_1_data_1AB4,
};
char lbl_1_data_1B54[] = "picture";
char lbl_1_data_1B5C[] = "%d";

static float lbl_1_bss_A90;
static char lbl_1_bss_A94[10];
static s16 lbl_1_bss_A9E;
static s16 lbl_1_bss_AA0;
static SdRoomMachine lbl_1_bss_AA4;
static s16 lbl_1_bss_AD0;
static s16 lbl_1_bss_AD2;
static u8 lbl_1_bss_AD4[0x11C]; // original object is 0x11C bytes; the first 11 SdRoomPicSlot entries are used
#define PICSLOT ((SdRoomPicSlot *)lbl_1_bss_AD4)
static s16 lbl_1_bss_BF0;
static s16 lbl_1_bss_BF8[3];

void fn_1_19324(void)
{
    lbl_1_data_1860.center.x = 1500.0 * -sin(-2.0943951023931953);
    lbl_1_data_1860.center.y = 200.0f;
    lbl_1_data_1860.center.z = 1500.0 * -cos(-2.0943951023931953);
}

void fn_1_193C0(void)
{
    Vec pos;
    s16 i;

    fn_1_19928();
    fn_1_1A17C();
    pos.x = 1300.0 * -sin(-2.0943951023931953);
    pos.y = 70.0f;
    pos.z = 1300.0 * -cos(-2.0943951023931953);
    pos.x = pos.x + (190.0 * -sin(-0.5235987755982988));
    pos.z = pos.z + (190.0 * -cos(-0.5235987755982988));
    Hu3DModelRotSet(lbl_1_bss_58A, 0.0f, -110.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_58A, 1.2f, 1.2f, 1.2f);
    Hu3DModelAttrReset(lbl_1_bss_58C[6], 0x40000002);
    Hu3DMotionTimeSet(lbl_1_bss_58C[6], 0.0f);
    HuAudFXPlay(0x50F);
    omCameraViewMoveMulti(4, &lbl_1_data_1860, 60, 0);
    HuPrcSleep(20);
    HuAudFXPlay(0x510);
    HuPrcSleep(40);
    Hu3DModelAttrSet(lbl_1_bss_58C[6], 0x40000001);
    Hu3DMotionStartEndSet(lbl_1_bss_58C[6], 61.0f, 830.0f);
    for (i = 1; i <= 20; i++) {
        pos.y = 70.0 + (500.0 * (1.0 - HuSin(90.0 * (i / 20.0))));
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        HuPrcVSleep();
    }
    HuWinExOpen(lbl_1_bss_AD2);
    HuWinMesSet(lbl_1_bss_AD2, 0x19000C);
    HuAudFXPlay(0x2EF);
    HuWinMesWait(lbl_1_bss_AD2);
    if (lbl_1_bss_AA0 != 0) {
        fn_1_1A958();
    } else {
        fn_1_1B640();
    }
    HuWinExClose(lbl_1_bss_AD2);
    for (i = 1; i <= 20; i++) {
        pos.y = 90.0 + (500.0 * (1.0 - HuCos(90.0 * (i / 20.0))));
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        HuPrcVSleep();
    }
    HuAudFXPlay(0x510);
    Hu3DModelAttrReset(lbl_1_bss_58C[6], 0x40000001);
    Hu3DMotionStartEndSet(lbl_1_bss_58C[6], 61.0f, 890.0f);
    Hu3DMotionTimeSet(lbl_1_bss_58C[6], 831.0f);
    HuPrcSleep(40);
    HuAudFXPlay(0x50F);
    while (Hu3DMotionEndCheck(lbl_1_bss_58C[6]) == 0) {
        HuPrcVSleep();
    }
    Hu3DModelPosSet(lbl_1_bss_58A, 0.0f, 195.0f, -1155.0f);
    Hu3DModelRotSet(lbl_1_bss_58A, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_58A, 1.8f, 1.8f, 1.8f);
    fn_1_19FC0();
    fn_1_1C13C();
    HuDataDirClose(0xBC0000);
}

static void fn_1_19928(void)
{
    s16 i;
    s16 mdl;
    s16 winId;
    s16 grpId;
    HUWIN *w;
    s16 spr;

    lbl_1_bss_AA0 = i = 0;
    for (; i < 10; i++) {
        if (GwSdCommon.picture[i].number != 0xFFFF) {
            lbl_1_bss_AA0++;
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_58C[1], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[2], 1);
    fn_1_7320();
    fn_1_16064();
    lbl_1_bss_AD2 = HuWinExCreateFrame(156.0f, 344.0f, 400, 94, -1, 1);
    w = &winData[lbl_1_bss_AD2];
    w->padMask = 1;
    HuWinMesPalSet(lbl_1_bss_AD2, 7, 0, 0, 0);
    HuWinMesSpeedSet(lbl_1_bss_AD2, 0);
    HuWinPriSet(lbl_1_bss_AD2, 50);
    for (i = 0; i < 3; i++) {
        winId = HuWinCreate(-10000.0f, (i * 26) + 10, 576, 42, 0);
        lbl_1_bss_BF8[i] = winId;
        HuWinMesSpeedSet(winId, 0);
        HuWinPriSet(winId, 40);
        HuWinDrawNoSet(winId, 96);
        HuWinAttrSet(winId, 0x800);
        HuWinBGTPLvlSet(winId, 0.0f);
    }
    if (lbl_1_bss_AA0 != 0) {
        for (i = 0; i < lbl_1_bss_AA0; i++) {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0005, 0x10000000, HEAP_MODEL));
            PICSLOT[i].model = mdl;
            Hu3DModelCameraSet(mdl, 4);
            Hu3DModelPosSetV(mdl, &lbl_1_data_1B2C[lbl_1_bss_AA0 - 1][i]);
            Hu3DModelRotSet(mdl, 0.0f, -120.0f, 0.0f);
            PICSLOT[i].buf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(128, 128, GX_TF_RGB5A3, 0, 0), 0x10000000);
            PICSLOT[i].animData = HuSprAnimMake(128, 128, 2);
            PICSLOT[i].animData->bmp->data = PICSLOT[i].buf;
            PICSLOT[i].anim = Hu3DAnimCreate(PICSLOT[i].animData, mdl, lbl_1_data_1B54);
        }
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0005, 0x10000000, HEAP_MODEL));
        PICSLOT[10].model = mdl;
        Hu3DModelCameraSet(mdl, 4);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelPosSetV(mdl, &lbl_1_data_1B2C[lbl_1_bss_AA0 - 1][i]);
        Hu3DModelRotSet(mdl, 0.0f, -120.0f, 0.0f);
        PICSLOT[10].buf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(480, 480, GX_TF_RGB5A3, 0, 0), 0x10000000);
        PICSLOT[10].animData = HuSprAnimMake(480, 480, 2);
        PICSLOT[10].animData->bmp->data = PICSLOT[10].buf;
        PICSLOT[10].anim = Hu3DAnimCreate(PICSLOT[10].animData, mdl, lbl_1_data_1B54);
    }
    fn_1_480C(&lbl_1_bss_AA4);
    grpId = HuSprGrpCreate(1);
    lbl_1_bss_BF0 = grpId;
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xE70001, 0x10000000, HEAP_MODEL)), 50, 0);
    HuSprGrpMemberSet(grpId, 0, spr);
    HuSprPosSet(grpId, 0, 288.0f, -1000.0f);
    Hu3DCameraPerspectiveSet(8, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(8, -3.5555496f, 72.0f, 256.0f, 192.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 22, 76, 204, 184);
    omCameraViewSetMulti(8, &lbl_1_data_187C);
    HuSprExecLayerCameraSet(96, 1, 4);
}

static void fn_1_19FC0(void)
{
    s16 i;

    if (lbl_1_bss_AA0 != 0) {
        for (i = 0; i < lbl_1_bss_AA0; i++) {
            Hu3DModelKill(PICSLOT[i].model);
            Hu3DAnimKill(PICSLOT[i].anim);
            HuMemDirectFree(PICSLOT[i].buf);
        }
        Hu3DModelKill(PICSLOT[10].model);
        Hu3DAnimKill(PICSLOT[10].anim);
        HuMemDirectFree(PICSLOT[10].buf);
    }
    Hu3DModelAttrReset(lbl_1_bss_58C[1], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[2], 1);
    fn_1_7298();
    fn_1_16024();
    HuWinKill(lbl_1_bss_AD2);
    HuSprGrpKill(lbl_1_bss_BF0);
    for (i = 0; i < 3; i++) {
        HuWinKill(lbl_1_bss_BF8[i]);
    }
    fn_1_4724(&lbl_1_bss_AA4);
    Hu3DLayerHookReset(12);
    Hu3DLayerHookReset(4);
}

static void fn_1_1A17C(void)
{
    SdRoomMachine machine;
    char buf[10];
    GWSDPICTURE *pic;
    GWSDMACHINE *machine_;
    float sx;
    float sy;

    if (lbl_1_bss_AA0 != 0) {
        lbl_1_bss_A90 = 0.0f;
        Hu3DLayerHookSet(12, fn_1_1A850);
        Hu3DCameraPerspectiveSet(1, 5.0f, 20.0f, 15000.0f, 1.2f);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 128, 128);
        omCameraViewSetMulti(1, &lbl_1_data_187C);
        sx = 0.2f;
        sy = 0.26666668f;
        lbl_1_bss_A9E = 0;
        while (lbl_1_bss_A9E < lbl_1_bss_AA0) {
            pic = &GwSdCommon.picture[lbl_1_bss_A9E];
            machine_ = &pic->machine;
            sprintf(buf, lbl_1_data_1B5C, pic->number);
            HuWinInsertMesSet(lbl_1_bss_BF8[0], (u32)buf, 0);
            HuWinMesSet(lbl_1_bss_BF8[0], 0x190033);
            HuWinPosSet(lbl_1_bss_BF8[0], 0.0f, 0.0f);
            HuWinScaleSet(lbl_1_bss_BF8[0], sx, sy);
            HuWinInsertMesSet(lbl_1_bss_BF8[1], pic->type + 0x190035, 1);
            HuWinInsertMesSet(lbl_1_bss_BF8[1], pic->diff + 0x190038, 2);
            HuWinMesSet(lbl_1_bss_BF8[1], 0x190034);
            HuWinPosSet(lbl_1_bss_BF8[1], 0.0f, 6.933334f);
            HuWinScaleSet(lbl_1_bss_BF8[1], sx, sy);
            HuWinMesSet(lbl_1_bss_BF8[2], (u32)machine_->name);
            HuWinPosSet(lbl_1_bss_BF8[2], 0.0f, 118.66667f);
            HuWinScaleSet(lbl_1_bss_BF8[2], sx, sy);
            fn_1_42E0(&machine, machine_->partNo[0], machine_->partNo[1], machine_->partNo[3], machine_->charNo);
            fn_1_4638(&machine, 1);
            fn_1_4590(&machine, 0.0f, 60.0f, 0.0f);
            HuPrcSleep(2);
            fn_1_4724(&machine);
            lbl_1_bss_A9E++;
        }
        lbl_1_bss_A9E = -1;
    }
}


void fn_1_1A528(s16 no)
{
    GWSDPICTURE *pic;
    GWSDMACHINE *machine;
    float sx;
    float sy;

    Hu3DCameraPerspectiveSet(1, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 480.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 480, 480);
    omCameraViewSetMulti(1, &lbl_1_data_187C);
    pic = &GwSdCommon.picture[no];
    machine = &pic->machine;
    sx = 0.75f;
    sy = 1.0f;
    sprintf(lbl_1_bss_A94, lbl_1_data_1B5C, pic->number);
    HuWinInsertMesSet(lbl_1_bss_BF8[0], (u32)lbl_1_bss_A94, 0);
    HuWinMesSet(lbl_1_bss_BF8[0], 0x190033);
    HuWinPosSet(lbl_1_bss_BF8[0], 0.0f, 0.0f);
    HuWinScaleSet(lbl_1_bss_BF8[0], sx, sy);
    HuWinInsertMesSet(lbl_1_bss_BF8[1], pic->type + 0x190035, 1);
    HuWinInsertMesSet(lbl_1_bss_BF8[1], pic->diff + 0x190038, 2);
    HuWinMesSet(lbl_1_bss_BF8[1], 0x190034);
    HuWinPosSet(lbl_1_bss_BF8[1], 0.0f, 26.0f);
    HuWinScaleSet(lbl_1_bss_BF8[1], sx, sy);
    HuWinMesSet(lbl_1_bss_BF8[2], (u32)machine->name);
    HuWinPosSet(lbl_1_bss_BF8[2], 0.0f, 445.0f);
    HuWinScaleSet(lbl_1_bss_BF8[2], sx, sy);
    fn_1_4724(&lbl_1_bss_AA4);
    fn_1_42E0(&lbl_1_bss_AA4, machine->partNo[0], machine->partNo[1], machine->partNo[3], machine->charNo);
    fn_1_4638(&lbl_1_bss_AA4, 1);
    fn_1_4590(&lbl_1_bss_AA4, 0.0f, 60.0f, 0.0f);
    lbl_1_bss_A9E = 18;
}

static void fn_1_1A850(s16 layerNo)
{
    if (Hu3DCameraNo == 0 && lbl_1_bss_A9E >= 0) {
        if (lbl_1_bss_A9E >= 0 && lbl_1_bss_A9E < 10) {
            Hu3DFbCopyExec(0, 0, 128, 128, GX_TF_RGB5A3, 0, PICSLOT[lbl_1_bss_A9E].buf);
        } else {
            if (0.0 != lbl_1_bss_A90) {
                fn_1_1BDF8(lbl_1_bss_A90);
            }
            Hu3DFbCopyExec(0, 0, 480, 480, GX_TF_RGB5A3, 0, PICSLOT[10].buf);
        }
        Hu3DZClear();
    }
}

static void fn_1_1A958(void)
{
    OMCAMERAVIEW view = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 240.0f, 0.0f }, 160.0f };
    Vec scr;
    Vec *tbl;
    GWSDPICTURE *pic;
    GWSDMACHINE *mach;
    float sy;
    float sx;
    float f;
    s16 winId;
    s16 sel;
    s16 dx;
    s16 dy;
    s16 i;
    float dz;

    Hu3D3Dto2D(lbl_1_data_1B2C[lbl_1_bss_AA0 - 1], 4, &scr);
    HuSprPosSet(lbl_1_bss_BF0, 0, scr.x - 20.0f, scr.y - 15.0f);
    for (i = 1; i <= 10; i++) {
        f = i / 10.0;
        HuSprScaleSet(lbl_1_bss_BF0, 0, f, f);
        HuPrcVSleep();
    }
    winId = HuWinCreate(-10000.0f, 275.0f, 544, 26, 0);
    lbl_1_bss_AD0 = winId;
    HuWinMesSpeedSet(winId, 0);
    HuWinPriSet(winId, 40);
    HuWinAttrSet(winId, 0x800);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinMesSet(winId, 0x20004);
    sel = 0;
    HuWinMesSet(lbl_1_bss_AD2, 0x19005E);
    while (1) {
        tbl = lbl_1_data_1B2C[lbl_1_bss_AA0 - 1];
        dx = dy = 0;
        if (HuPadDStkRep[0] & 1) {
            for (i = lbl_1_bss_AA0 - 1; i >= 0; i--) {
                if (tbl[sel].z > tbl[i].z && tbl[sel].y == tbl[i].y) {
                    break;
                }
            }
            if (i >= 0) {
                sel = i;
                dx = -1;
            }
        } else if (HuPadDStkRep[0] & 2) {
            for (i = 0; i < lbl_1_bss_AA0; i++) {
                if (tbl[sel].z < tbl[i].z && tbl[sel].y == tbl[i].y) {
                    break;
                }
            }
            if (i != lbl_1_bss_AA0) {
                sel = i;
                dx = 1;
            }
        }
        if (HuPadDStkRep[0] & 8) {
            for (i = 0; i < lbl_1_bss_AA0; i++) {
                dz = tbl[sel].z - tbl[i].z;
                if (dz * dz < 8100.0f && tbl[sel].y < tbl[i].y) {
                    break;
                }
            }
            if (i != lbl_1_bss_AA0) {
                sel = i;
                dy = -1;
            }
        } else if (HuPadDStkRep[0] & 4) {
            for (i = 0; i < lbl_1_bss_AA0; i++) {
                dz = tbl[sel].z - tbl[i].z;
                if (dz * dz < 8100.0f && tbl[sel].y > tbl[i].y) {
                    break;
                }
            }
            if (i != lbl_1_bss_AA0) {
                sel = i;
                dy = 1;
            }
        }
        if (dx != 0 || dy != 0) {
            HuAudFXPlay(0);
            Hu3D3Dto2D(&lbl_1_data_1B2C[lbl_1_bss_AA0 - 1][sel], 4, &scr);
            HuSprPosSet(lbl_1_bss_BF0, 0, scr.x - 20.0f, scr.y - 15.0f);
        }
        if (HuPadBtnDown[0] & 0x100) {
            if (GwSdCommon.picture[sel].number != 0xFFFF) {
                HuAudFXPlay(1);
                HuWinDispOff(lbl_1_bss_AD0);
                HuWinExClose(lbl_1_bss_AD2);
                Hu3DCameraPerspectiveSet(1, 5.0f, 20.0f, 15000.0f, 1.2f);
                Hu3DCameraViewportSet(1, 0.0f, 0.0f, 480.0f, 480.0f, 0.0f, 1.0f);
                Hu3DCameraScissorSet(1, 0, 0, 480, 480);
                omCameraViewSetMulti(1, &lbl_1_data_187C);
                pic = &GwSdCommon.picture[sel];
                mach = &pic->machine;
                sx = 0.75f;
                sy = 1.0f;
                sprintf(lbl_1_bss_A94, lbl_1_data_1B5C, pic->number);
                HuWinInsertMesSet(lbl_1_bss_BF8[0], (u32)lbl_1_bss_A94, 0);
                HuWinMesSet(lbl_1_bss_BF8[0], 0x190033);
                HuWinPosSet(lbl_1_bss_BF8[0], 0.0f, 0.0f);
                HuWinScaleSet(lbl_1_bss_BF8[0], sx, sy);
                HuWinInsertMesSet(lbl_1_bss_BF8[1], pic->type + 0x190035, 1);
                HuWinInsertMesSet(lbl_1_bss_BF8[1], pic->diff + 0x190038, 2);
                HuWinMesSet(lbl_1_bss_BF8[1], 0x190034);
                HuWinPosSet(lbl_1_bss_BF8[1], 0.0f, 26.0f);
                HuWinScaleSet(lbl_1_bss_BF8[1], sx, sy);
                HuWinMesSet(lbl_1_bss_BF8[2], (u32)mach->name);
                HuWinPosSet(lbl_1_bss_BF8[2], 0.0f, 445.0f);
                HuWinScaleSet(lbl_1_bss_BF8[2], sx, sy);
                fn_1_4724(&lbl_1_bss_AA4);
                fn_1_42E0(&lbl_1_bss_AA4, mach->partNo[0], mach->partNo[1], mach->partNo[3], mach->charNo);
                fn_1_4638(&lbl_1_bss_AA4, 1);
                fn_1_4590(&lbl_1_bss_AA4, 0.0f, 60.0f, 0.0f);
                lbl_1_bss_A9E = 18;
                view.center = lbl_1_data_1B2C[lbl_1_bss_AA0 - 1][sel];
                omCameraViewMoveMulti(4, &view, 30, 0);
                for (i = 1; i <= 10; i++) {
                    f = 1.0 - (i / 10.0);
                    HuSprScaleSet(lbl_1_bss_BF0, 0, f, f);
                    HuPrcVSleep();
                }
                Hu3DModelAttrSet(PICSLOT[sel].model, 1);
                Hu3DModelAttrReset(PICSLOT[10].model, 1);
                Hu3DModelPosSetV(PICSLOT[10].model, &lbl_1_data_1B2C[lbl_1_bss_AA0 - 1][sel]);
                HuPrcSleep(20);
                HuWinPosSet(lbl_1_bss_AD0, -10000.0f, 406.0f);
                HuWinMesSet(lbl_1_bss_AD0, 0x2001A);
                HuWinDispOn(lbl_1_bss_AD0);
                fn_1_1B72C(sel);
                HuWinMesSet(lbl_1_bss_AD0, 0x20004);
                HuWinDispOff(lbl_1_bss_AD0);
                omCameraViewMoveMulti(4, &lbl_1_data_1860, 30, 0);
                for (i = 1; i <= 10; i++) {
                    f = i / 10.0;
                    HuSprScaleSet(lbl_1_bss_BF0, 0, f, f);
                    HuPrcVSleep();
                }
                Hu3DModelAttrReset(PICSLOT[sel].model, 1);
                Hu3DModelAttrSet(PICSLOT[10].model, 1);
                HuPrcSleep(20);
                HuWinPosSet(lbl_1_bss_AD0, -10000.0f, 275.0f);
                HuWinDispOn(lbl_1_bss_AD0);
                lbl_1_bss_A90 = 0.0f;
                HuWinExOpen(lbl_1_bss_AD2);
                HuWinMesSet(lbl_1_bss_AD2, 0x19005E);
            } else {
                HuAudFXPlay(4);
            }
        }
        if (HuPadBtnDown[0] & 0x200) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    HuWinKill(lbl_1_bss_AD0);
    for (i = 1; i <= 10; i++) {
        f = 1.0 - (i / 10.0);
        HuSprScaleSet(lbl_1_bss_BF0, 0, f, f);
        HuPrcVSleep();
    }
}

static void fn_1_1B640(void)
{
    s16 winId;

    winId = HuWinCreate(-10000.0f, 275.0f, 544, 26, 0);
    lbl_1_bss_AD0 = winId;
    HuWinMesSpeedSet(winId, 0);
    HuWinPriSet(winId, 40);
    HuWinAttrSet(winId, 0x800);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinMesSet(winId, 0x2000B);
    HuWinMesSet(lbl_1_bss_AD2, 0x19005F);
    while ((HuPadBtnDown[0] & 0x200) == 0) {
        HuPrcVSleep();
    }
    HuWinKill(lbl_1_bss_AD0);
}

static void fn_1_1B72C(s16 no)
{
    HuVec2f size;
    Vec rot;
    Vec cur;
    float zoom;
    float t;
    s16 winId;
    s16 choice;
    HUWIN *winP;
    s16 i;

    rot = lbl_1_data_187C.rot;
    zoom = lbl_1_data_187C.zoom;
    while ((HuPadBtnDown[0] & 0x200) == 0) {
        if (HuPadBtnDown[0] & 0x400) {
            HuWinMesMaxSizeGet(1, &size, 0x190066);
            winId = HuWinExCreate(-10000.0f, 200.0f, size.x, size.y, -1);
            winP = &winData[winId];
            winP->padMask = 1;
            HuWinPriSet(winId, 10);
            HuWinExOpen(winId);
            HuWinMesSet(winId, 0x190066);
            HuWinMesWait(winId);
            choice = HuWinChoiceGet(winId, -1);
            if (choice == 0) {
                HuWinExClose(winId);
                HuWinKill(winId);
                HuAudFXPlay(6);
                fn_1_1BCD4(no);
                return;
            }
            HuWinExClose(winId);
            HuWinKill(winId);
        }
        if ((HuPadStkX[0] & 0xF0) != 0) {
            rot.y = rot.y + (0.1 * HuPadStkX[0]);
            if (rot.y > 360.0f) {
                rot.y -= 360.0f;
            }
            if (rot.y < 0.0f) {
                rot.y += 360.0f;
            }
        }
        if ((HuPadStkY[0] & 0xF0) != 0) {
            rot.x = rot.x + (0.1 * HuPadStkY[0]);
            if (rot.x > 360.0f) {
                rot.x = 360.0f;
            }
            if (rot.x < 270.0f) {
                rot.x = 270.0f;
            }
        }
        zoom += HuPadTrigL[0];
        zoom -= HuPadTrigR[0];
        if (zoom < (lbl_1_data_187C.zoom - 2000.0f)) {
            zoom = lbl_1_data_187C.zoom - 2000.0f;
        }
        if (zoom > (4000.0f + lbl_1_data_187C.zoom)) {
            zoom = 4000.0f + lbl_1_data_187C.zoom;
        }
        CRotM[0] = rot;
        CZoomM[0] = zoom;
        HuPrcVSleep();
    }
    HuAudFXPlay(3);
    if (rot.x != lbl_1_data_187C.rot.x || rot.y != lbl_1_data_187C.rot.y) {
        if (rot.y > 180.0f) {
            rot.y -= 360.0f;
        }
        for (i = 1; i <= 10; i++) {
            t = i / 10.0;
            cur.x = rot.x + (t * (lbl_1_data_187C.rot.x - rot.x));
            cur.y = rot.y + (t * (lbl_1_data_187C.rot.y - rot.y));
            cur.z = rot.z;
            CRotM[0] = cur;
            CZoomM[0] = zoom + (t * (lbl_1_data_187C.zoom - zoom));
            HuPrcVSleep();
        }
    }
}

static void fn_1_1BCD4(s16 no)
{
    s16 i;
    u16 *p;
    s32 j;

    for (i = 1; i <= 30; i++) {
        lbl_1_bss_A90 = i / 30.0;
        HuPrcVSleep();
    }
    p = PICSLOT[no].buf;
    for (j = 0; j < 0x4000; j++, p++) {
        *p = 0x8000;
    }
    DCFlushRange(PICSLOT[no].buf, 0x8000);
#ifdef TARGET_PC
    port_gx_cpu_drop(PICSLOT[no].buf, 0x8000); /* PORT (readback2): the EFB copy that filled this slot must not shadow the blank */
#endif
    GwSdCommon.picture[no].number = 0xFFFF;
}

static void fn_1_1BDF8(float alpha)
{
    GXColor color = { 0, 0, 0, 0 };
    Mtx44 proj;
    Mtx mtx;

    color.a = 255.0f * alpha;
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(0);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2s16(0, 0);
    GXPosition2s16(640, 0);
    GXPosition2s16(640, 480);
    GXPosition2s16(0, 480);
    GXEnd();
}

void fn_1_1C13C(void)
{
    s16 i;
    s16 j;
    GWSDPICTURE *pic;

    for (i = 8; i >= 0; i--) {
        pic = &GwSdCommon.picture[i];
        if (pic->number == 0xFFFF) {
            for (j = i; j < 9; j++) {
                GwSdCommon.picture[j] = GwSdCommon.picture[j + 1];
            }
            GwSdCommon.picture[9].number = 0xFFFF;
        }
    }
}

// Super Duel garage (machine builder / shop room).
// TODO(shared header): include/game/gamework.h declares GwSdBackupNo as int; the original accesses it as s16 (lha/sth).
#define GwSdBackupNo GwSdBackupNo_int_decl
#include "REL/sdroomdll.h"
#include "REL/sdroomdll/garage.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/window.h"

#include "dolphin/os.h"
#include "math.h"
#include "string.h"
#undef GwSdBackupNo
extern s16 GwSdBackupNo;

// The original calls sprintf without crclr (no varargs prototype in view).
#ifndef TARGET_PC
int sprintf();
#else
#include <stdio.h>
#endif
// TODO(shared header): game/window.h (defined in src/game/window.c)
extern s16 winPrio;
// TODO(shared header): defined in src/game/hu3d (declared the same way in tournament.c)
void Hu3DLayerHookReset(s16 layerNo);
// TODO(shared header): game/sprite.h has this prototype commented out
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

static void fn_1_6264(void);
static void fn_1_7190(void);
static s32 fn_1_73A8(s16 no);
static void fn_1_8704(s16 no);
static void fn_1_88BC(void);
static s32 fn_1_8954(s16 no, s16 arg1);
static void fn_1_9FAC(s16 no);
static void fn_1_A464(void);
static void fn_1_A55C(void);
static void fn_1_A63C(void);
static void fn_1_A704(s16 win, s16 cat);
static void fn_1_A868(s16 cat, s16 top);
static void fn_1_AC08(float x, float y);
static void fn_1_AE4C(s16 no);
static s16 fn_1_AF04(s16 cat, s16 part);
static void fn_1_AFCC(SdRoomMachine *m, u32 mesNum);
static void fn_1_B8E8(SdRoomMachine *m);
static void fn_1_BAA0(HUSPRITE *sprite);
static void fn_1_C360(s16 a, s16 b);
static void fn_1_C384(s16 a, s16 b, s16 c, s16 d, s16 *out);
static void fn_1_C538(s16 a);
static void fn_1_DD3C(s16 *a, s16 b);
static void fn_1_DF94(s16 a, u8 b);
static void fn_1_113F8(s16 a);
static s16 fn_1_12940(s16 mask, s16 *out, void (*cb)(s16 *, s16));
static void fn_1_13688(void);
static void fn_1_138D0(void);


// ---- bss (0x568..0x750) ----
s16 lbl_1_bss_568[2]; // two lights: as two variables the second was somewhere else after linking
s16 lbl_1_bss_56C;
s16 lbl_1_bss_56E;
s16 lbl_1_bss_570;
static s16 lbl_1_bss_572_pad[9];
s16 lbl_1_bss_584[3]; // three motions
s16 lbl_1_bss_58A;
s16 lbl_1_bss_58C[16];
s32 lbl_1_bss_5AC;
static s32 lbl_1_bss_5B0_pad[2];
float lbl_1_bss_5B8;
s16 lbl_1_bss_5BC[4];
s16 lbl_1_bss_5C4;
s16 lbl_1_bss_5C6;
s16 lbl_1_bss_5C8[4];
static s16 lbl_1_bss_5D0[3];
static s16 lbl_1_bss_5D6[3];
static ANIMDATA *lbl_1_bss_5DC;
static s16 lbl_1_bss_5E0[5];
static s16 lbl_1_bss_5EA[5];
static s16 lbl_1_bss_5F4;
static s16 lbl_1_bss_5F6[5];
static ANIMDATA *lbl_1_bss_600;
static s16 lbl_1_bss_604;
static s16 lbl_1_bss_606;
static s8 lbl_1_bss_608[0x18];
static HU3DCAMERA lbl_1_bss_620;
static HUPROCESS *lbl_1_bss_678;
SdRoomMachine lbl_1_bss_67C[2];
static s16 lbl_1_bss_6D4[5];
static s16 lbl_1_bss_6DE[16];
static s16 lbl_1_bss_6FE;
static float lbl_1_bss_700;
static float lbl_1_bss_704;
static s16 lbl_1_bss_708[3];
static s16 lbl_1_bss_70E[3];
static s16 lbl_1_bss_714;
static s16 lbl_1_bss_716;
static s16 lbl_1_bss_718;
static s16 lbl_1_bss_71A;
static char lbl_1_bss_71C[6];
static s16 lbl_1_bss_722;
static s16 lbl_1_bss_724;
static s16 lbl_1_bss_726;
static s16 lbl_1_bss_728[7];
static s16 lbl_1_bss_736[10];
static s16 lbl_1_bss_74A_gap[3];

static float lbl_1_data_1060[11] = { -22.0f, -38.0f, -26.0f, -33.0f, 0.0f, 0.0f, 0.0f, -16.0f, -15.0f, -38.0f, -22.0f };
static char lbl_1_data_108C[] = "chn_tl";
static char lbl_1_data_1093[] = "chn_tr";
static char lbl_1_data_109A[] = "chn_hover";
static char *lbl_1_data_10A4[3] = { lbl_1_data_108C, lbl_1_data_1093, lbl_1_data_109A };
static OMCAMERAVIEW lbl_1_data_10B0[2] = {
    { { -433.0f, 200.0f, -250.0f }, { 0.0f, 60.0f, 0.0f }, 50.0f },
    { { -433.0f, 200.0f, 250.0f }, { 0.0f, 120.0f, 0.0f }, 50.0f },
};
static OMCAMERAVIEW lbl_1_data_10E8 = { { 0.0f, 70.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 5300.0f };
static OMCAMERAVIEW lbl_1_data_1104 = { { 0.0f, 120.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 7500.0f };
static OMCAMERAVIEW lbl_1_data_1120 = { { 0.0f, 80.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 6500.0f };
static OMCAMERAVIEW lbl_1_data_113C = { { 0.0f, 70.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 6800.0f };

// Puts the machines of both players into the garage and starts their idle motion
void fn_1_556C(void)
{
    GWSDMACHINE *machine;
    s16 i;

    for (i = 0; i < 2; i++) {
        machine = &GwSdCommon.machine[i];
        if (machine->charNo != -1) {
            Hu3DMotionTimeSet(lbl_1_bss_58C[i + 3], 61.0f);
            Hu3DMotionStartEndSet(lbl_1_bss_58C[i + 3], 61.0f, 240.0f);
            Hu3DModelAttrReset(lbl_1_bss_58C[i + 3], 0x40000002);
            Hu3DModelAttrSet(lbl_1_bss_58C[i + 3], 0x40000001);
            fn_1_44E4(&lbl_1_bss_67C[i], machine->partNo[0], machine->partNo[1], machine->partNo[3], 0x40);
            fn_1_4638(&lbl_1_bss_67C[i], 4);
            fn_1_4534(&lbl_1_bss_67C[i], 1450.0 * -sin((M_PI * (i * 60 + 60)) / 180.0), 0.0f, 1450.0 * -cos((M_PI * (i * 60 + 60)) / 180.0));
            fn_1_4590(&lbl_1_bss_67C[i], 0.0f, (i + 1) * 60 + 60, 0.0f);
        }
    }
    lbl_1_bss_608[0] = -1;
}

// Garage "visit" of one player: camera zoom, messages, and the shop/part menu loop
void fn_1_5854(s16 no)
{
    Vec pos;
    s16 i;
    GWSDMACHINE *machine;
    HUWIN *win;
    s16 choice;

    sdWorkInt[7] = no;
    fn_1_6264();
    win = &winData[lbl_1_bss_606];
    win->padMask = 1 << no;
    win = &winData[lbl_1_bss_570];
    win->padMask = 1 << no;
    Hu3DModelAttrSet(lbl_1_bss_58C[(no ^ 1) + 3], 1);
    pos.x = 1000.0 * -sin((M_PI * (no * 60 + 60)) / 180.0);
    pos.y = 90.0f;
    pos.z = 1000.0 * -cos((M_PI * (no * 60 + 60)) / 180.0);
    pos.x += 170.0 * -sin((M_PI * (no * 60 + 150)) / 180.0);
    pos.z += 170.0 * -cos((M_PI * (no * 60 + 150)) / 180.0);
    Hu3DModelRotSet(lbl_1_bss_58A, 0.0f, no * 60 + 70, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_58A, 1.1f, 1.1f, 1.1f);
    machine = &GwSdCommon.machine[no];
    if (omovlevtno == 2 || omovlevtno == 3) {
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        omCameraViewSetMulti(4, &lbl_1_data_10B0[no]);
        goto loop_test;
    }
    if (machine->charNo == -1) {
        HuAudFXPlay(0x509);
        Hu3DMotionTimeSet(lbl_1_bss_58C[no + 3], 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_58C[no + 3], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_58C[no + 3], 0x40000001);
        HuPrcSleep(60);
        Hu3DMotionStartEndSet(lbl_1_bss_58C[no + 3], 61.0f, 240.0f);
    }
    omCameraViewMoveMulti(4, &lbl_1_data_10B0[no], 60, 0);
    HuPrcSleep(60);
    for (i = 1; i <= 20; i++) {
        pos.y = 90.0 + 500.0 * (1.0 - sin((M_PI * (90.0 * ((double)i / 20.0))) / 180.0));
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        HuPrcVSleep();
    }
    HuWinExOpen(lbl_1_bss_606);
    if (GW_SDPART_FLAG(0) == 0 || GW_SDPART_FLAG(1) == 0 || GW_SDPART_FLAG(2) == 0 || GW_SDPART_FLAG(3) == 0) {
        HuWinMesSet(lbl_1_bss_606, 0x190074);
        HuWinMesWait(lbl_1_bss_606);
        HuWinExClose(lbl_1_bss_606);
        goto done;
    }
    HuWinMesSet(lbl_1_bss_606, no + 0x190009);
    HuAudFXPlay(0x2EF);
    HuWinMesWait(lbl_1_bss_606);
    do {
        if (machine->charNo == -1) {
            HuWinMesSet(lbl_1_bss_606, 0x19000D);
            HuWinMesWait(lbl_1_bss_606);
            choice = HuWinChoiceGet(lbl_1_bss_606, -1);
            if (choice != 0) {
                HuWinExClose(lbl_1_bss_606);
                goto done;
            }
            HuWinExClose(lbl_1_bss_606);
            if (fn_1_8954(no, 0) == 0) {
                goto done;
            }
            HuAudJinglePlay(0x7E);
            HuWinExOpen(lbl_1_bss_606);
            HuWinInsertMesSet(lbl_1_bss_606, MESSNUM_PTR(&lbl_1_bss_67C[no]), 0);
            HuWinMesSet(lbl_1_bss_606, 0x19001E);
            for (i = 0; i < 155; i++) {
                HuPrcVSleep();
            }
            HuAudSStreamPauseFadeOut(0, 0, 1000);
            HuWinMesWait(lbl_1_bss_606);
            fn_1_C360(no, lbl_1_bss_606);
        }
    loop_test:;
    } while (fn_1_73A8(no) != 0);
    HuWinExClose(lbl_1_bss_606);
done:
    win = &winData[lbl_1_bss_570];
    win->padMask = 7;
    for (i = 1; i <= 20; i++) {
        pos.y = 90.0 + 500.0 * (1.0 - cos((M_PI * (90.0 * ((double)i / 20.0))) / 180.0));
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        HuPrcVSleep();
    }
    if (machine->charNo == -1) {
        HuAudFXPlay(0x509);
        Hu3DMotionTimeSet(lbl_1_bss_58C[no + 3], 601.0f);
        Hu3DModelAttrReset(lbl_1_bss_58C[no + 3], 0x40000001);
        Hu3DMotionStartEndSet(lbl_1_bss_58C[no + 3], 0.0f, 640.0f);
    }
    Hu3DModelPosSet(lbl_1_bss_58A, 0.0f, 195.0f, -1155.0f);
    Hu3DModelRotSet(lbl_1_bss_58A, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_58A, 1.8f, 1.8f, 1.8f);
    fn_1_7190();
    Hu3DModelAttrReset(lbl_1_bss_58C[(no ^ 1) + 3], 1);
}

// Builds the garage room's windows, sprites and dummy models
static void fn_1_6264(void)
{
    s16 win;
    s16 grp;
    s16 i;
    ANIMDATA *anim;
    s16 mdl;
    s16 spr;

    Hu3DModelAttrSet(lbl_1_bss_58C[1], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[2], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[6], 1);
    lbl_1_bss_606 = HuWinExCreateFrame(156.0f, 344.0f, 0x190, 0x5E, -1, 1);
    HuWinMesPalSet(lbl_1_bss_606, 7, 0, 0, 0);
    HuWinMesSpeedSet(lbl_1_bss_606, 0);
    HuWinPriSet(lbl_1_bss_606, 0x32);
    win = HuWinCreate(-10000.0f, 310.0f, 0x230, 0x2A, 0);
    lbl_1_bss_604 = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinAttrSet(win, 0x800);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x20004);
    HuWinDispOff(win);
    grp = HuSprGrpCreate(0x17);
    lbl_1_bss_718 = grp;
    spr = HuSprCreate(HuSprAnimDataRead(0xBE001D), 0x64, 0);
    HuSprGrpMemberSet(grp, 0, spr);
    HuSprPosSet(grp, 0, 0.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE001E), 0x64, 0);
    HuSprGrpMemberSet(grp, 1, spr);
    HuSprPosSet(grp, 1, 0.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE001F), 0x64, 0);
    HuSprGrpMemberSet(grp, 2, spr);
    HuSprPosSet(grp, 2, 0.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0020), 0x64, 0);
    HuSprGrpMemberSet(grp, 3, spr);
    HuSprPosSet(grp, 3, 0.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0026), 0x37, 0);
    HuSprGrpMemberSet(grp, 4, spr);
    HuSprPosSet(grp, 4, 0.0f, -1000.0f);
    HuSprDrawNoSet(grp, 4, 0x40);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0024), 0x32, 0);
    HuSprGrpMemberSet(grp, 5, spr);
    HuSprPosSet(grp, 5, 0.0f, -1000.0f);
    HuSprDrawNoSet(grp, 5, 0x40);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0021), 0x32, 0);
    HuSprGrpMemberSet(grp, 6, spr);
    HuSprPosSet(grp, 6, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0022), 0x32, 0);
    HuSprGrpMemberSet(grp, 7, spr);
    HuSprPosSet(grp, 7, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0023), 0x32, 0);
    HuSprGrpMemberSet(grp, 8, spr);
    HuSprPosSet(grp, 8, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0027), 0x32, 0);
    HuSprGrpMemberSet(grp, 9, spr);
    HuSprPosSet(grp, 9, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0028), 0x32, 0);
    HuSprGrpMemberSet(grp, 0xA, spr);
    HuSprPosSet(grp, 0xA, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0029), 0x32, 0);
    HuSprGrpMemberSet(grp, 0xB, spr);
    HuSprPosSet(grp, 0xB, 352.0f, -1000.0f);
    anim = HuSprAnimDataRead(0xBE002F);
    spr = HuSprCreate(anim, 0x14, 0);
    HuSprGrpMemberSet(grp, 0xC, spr);
    HuSprPosSet(grp, 0xC, 352.0f, -1000.0f);
    HuSprColorSet(grp, 0xC, 0, 0, 0);
    HuSprTPLvlSet(grp, 0xC, 0.5f);
    spr = HuSprCreate(anim, 0x14, 0);
    HuSprGrpMemberSet(grp, 0xD, spr);
    HuSprPosSet(grp, 0xD, 352.0f, -1000.0f);
    HuSprColorSet(grp, 0xD, 0, 0, 0);
    HuSprTPLvlSet(grp, 0xD, 0.5f);
    spr = HuSprCreate(anim, 0x14, 0);
    HuSprGrpMemberSet(grp, 0xE, spr);
    HuSprPosSet(grp, 0xE, 352.0f, -1000.0f);
    HuSprColorSet(grp, 0xE, 0, 0, 0);
    HuSprTPLvlSet(grp, 0xE, 0.5f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0025), 0x32, 0);
    HuSprGrpMemberSet(grp, 0xF, spr);
    HuSprPosSet(grp, 0xF, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0030), 0x32, 0);
    HuSprGrpMemberSet(grp, 0x10, spr);
    HuSprPosSet(grp, 0x10, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0031), 0x32, 0);
    HuSprGrpMemberSet(grp, 0x11, spr);
    HuSprPosSet(grp, 0x11, 352.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0032), 0x14, 0);
    HuSprGrpMemberSet(grp, 0x12, spr);
    HuSprPosSet(grp, 0x12, 288.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0033), 0x14, 0);
    HuSprGrpMemberSet(grp, 0x13, spr);
    HuSprPosSet(grp, 0x13, 288.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE002B), 0x32, 0);
    HuSprGrpMemberSet(grp, 0x14, spr);
    HuSprPosSet(grp, 0x14, 288.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE002C), 0x32, 0);
    HuSprGrpMemberSet(grp, 0x15, spr);
    HuSprPosSet(grp, 0x15, 288.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE002D), 0x32, 0);
    HuSprGrpMemberSet(grp, 0x16, spr);
    HuSprPosSet(grp, 0x16, 288.0f, -1000.0f);
    grp = HuSprGrpCreate(9);
    lbl_1_bss_716 = grp;
    for (i = 0; i < 8; i++) {
        spr = HuSprCreate(HuSprAnimDataRead(i + 0xBE0034), 0x1E, 0);
    HuSprGrpMemberSet(grp, i, spr);
        HuSprAttrSet(grp, i, 4);
        HuSprPosSet(grp, i, 0.0f, -1000.0f);
    }
    grp = HuSprGrpCreate(0xF);
    lbl_1_bss_714 = grp;
    spr = HuSprCreate(HuSprAnimDataRead(0xBE003C), 0x64, 0);
    HuSprGrpMemberSet(grp, 0, spr);
    HuSprPosSet(grp, 0, 0.0f, 0.0f);
    anim = HuSprAnimDataRead(0xBE003D);
    for (i = 0; i < 11; i++) {
        spr = HuSprCreate(anim, 0x32, i);
    HuSprGrpMemberSet(grp, i + 1, spr);
        HuSprPosSet(grp, i + 1, 0.0f, 0.0f);
    }
    anim = HuSprAnimDataRead(0xBE0040);
    for (i = 0; i < 3; i++) {
        spr = HuSprCreate(anim, 0x28, i);
    HuSprGrpMemberSet(grp, i + 0xC, spr);
        HuSprPosSet(grp, i + 0xC, 0.0f, 0.0f);
    }
    for (i = 0; i < 15; i++) {
        HuSprAttrSet(grp, i, 4);
    }
    HuSprGrpDrawNoSet(grp, 0x40);
    anim = HuSprAnimDataRead(0xBE003F);
    lbl_1_bss_600 = anim;
    for (i = 0; i < 3; i++) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE003E, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_70E[i] = mdl;
        lbl_1_bss_708[i] = Hu3DAnimCreate(anim, mdl, "dummy");
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelCameraSet(mdl, 4);
        Hu3DModelLayerSet(mdl, 6);
        Hu3DModelRotSet(mdl, 0.0f, (sdWorkInt[7] + 1) * 60, 0.0f);
        Hu3DAnimBankSet(lbl_1_bss_708[i], 0);
    }
    Hu3DCameraPerspectiveSet(8, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(8, -3.5555496f, 72.0f, 256.0f, 192.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 0x16, 0x4C, 0xCC, 0xB8);
    omCameraViewSetMulti(8, &lbl_1_data_10E8);
    lbl_1_bss_5B8 = 0.0f;
    lbl_1_bss_5C6 = 0;
}

// Removes what fn_1_6264 built
static void fn_1_7190(void)
{
    s16 i;

    Hu3DModelAttrReset(lbl_1_bss_58C[1], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[2], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[6], 1);
    HuSprGrpKill(lbl_1_bss_716);
    HuSprGrpKill(lbl_1_bss_718);
    HuSprGrpKill(lbl_1_bss_714);
    HuWinKill(lbl_1_bss_606);
    HuWinKill(lbl_1_bss_604);
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(lbl_1_bss_70E[i]);
    }
    HuMemDirectFree(lbl_1_bss_600);
}

// Hides the machine models of both players
void fn_1_7298(void)
{
    GWSDMACHINE *machine;
    s16 i;

    for (i = 0; i < 2; i++) {
        machine = &GwSdCommon.machine[i];
        if (machine->charNo != -1) {
            fn_1_46C4(&lbl_1_bss_67C[i], 1);
        }
    }
}

// Shows the machine models of both players
void fn_1_7320(void)
{
    GWSDMACHINE *machine;
    s16 i;

    for (i = 0; i < 2; i++) {
        machine = &GwSdCommon.machine[i];
        if (machine->charNo != -1) {
            fn_1_46C4(&lbl_1_bss_67C[i], 0);
        }
    }
}

// Garage main menu for one player (change machine / pick machine / delete / name entry)
// returns 1 if the player's machine was deleted
static s32 fn_1_73A8(s16 no)
{
    SdRoomMachine view;
    HUPROCESS *proc;
    s16 i;
    s16 j;
    s16 sel;
    GWSDMACHINE *machine;
    s32 ret;
    s16 choice;
    float f;

    sel = 0;
    ret = 0;
    for (i = 0; i < 4; i++) {
        (&view.bodyNo)[i] = -1;
    }
    machine = &GwSdCommon.machine[no];
    fn_1_4D0C(0xD);
    if (omovlevtno == 2 || omovlevtno == 3) {
        HuSprPosSet(lbl_1_bss_718, 0, 96.0f, 128.0f);
        HuSprPosSet(lbl_1_bss_718, 1, 224.0f, 128.0f);
        HuSprPosSet(lbl_1_bss_718, 2, 352.0f, 128.0f);
        HuSprPosSet(lbl_1_bss_718, 3, 480.0f, 128.0f);
        for (i = 0; i < 4; i++) {
            HuSprScaleSet(lbl_1_bss_718, i, 0.0f, 0.0f);
        }
        goto menu_c538;
    }
    HuWinMesSet(lbl_1_bss_606, 0x19000E);
    HuWinMesWait(lbl_1_bss_606);
    for (i = 0; i < 4; i++) {
        HuSprScaleSet(lbl_1_bss_718, i, 0.8f, 0.8f);
    }
    for (i = 1; i <= 20; i++) {
        f = 128.0 - 500.0 * (1.0 - sin((M_PI * (90.0 * ((double)i / 20.0))) / 180.0));
        HuSprPosSet(lbl_1_bss_718, 0, 96.0f, f);
        HuSprPosSet(lbl_1_bss_718, 1, 224.0f, f);
        HuSprPosSet(lbl_1_bss_718, 2, 352.0f, f);
        HuSprPosSet(lbl_1_bss_718, 3, 480.0f, f);
        HuPrcVSleep();
    }
    for (i = 1; i <= 10; i++) {
        f = 0.8 + 0.2 * sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
        HuSprScaleSet(lbl_1_bss_718, sel, f, f);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_606, sel + 0x19000F);
    HuWinMesWait(lbl_1_bss_606);
    HuWinMesSet(lbl_1_bss_604, 0x20004);
    HuWinDispOn(lbl_1_bss_604);
    while (1) {
        if ((fn_1_507C(1 << no) & 1) && sel > 0) {
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                f = 0.8 + 0.2 * cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel, f, f);
                f = 0.8 + 0.2 * sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel - 1, f, f);
                HuPrcVSleep();
            }
            sel--;
            HuWinMesSet(lbl_1_bss_606, sel + 0x19000F);
            HuWinMesWait(lbl_1_bss_606);
        } else if ((fn_1_507C(1 << no) & 2) && sel < 3) {
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                f = 0.8 + 0.2 * cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel, f, f);
                f = 0.8 + 0.2 * sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel + 1, f, f);
                HuPrcVSleep();
            }
            sel++;
            HuWinMesSet(lbl_1_bss_606, sel + 0x19000F);
            HuWinMesWait(lbl_1_bss_606);
        } else if ((fn_1_4FD0(1 << no) & 0x100) && sel == 3) {
            HuAudFXPlay(1);
            HuWinDispOff(lbl_1_bss_604);
            HuWinMesSet(lbl_1_bss_606, 0x190014);
            HuWinMesWait(lbl_1_bss_606);
            choice = HuWinChoiceGet(lbl_1_bss_606, -1);
            if (choice == 0) {
                HuAudFXPlay(0x50D);
                for (i = 1; i <= 30; i++) {
                    f = cos((M_PI * (90.0 * ((double)i / 30.0))) / 180.0);
                    Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, 1.0f, f);
                    Hu3DModelRotSet(lbl_1_bss_67C[no].bodyMdl, 0.0f, 600.0 * (1.0 - f) + ((no + 1) * 60 + 60), 0.0f);
                    HuPrcVSleep();
                }
                fn_1_4724(&lbl_1_bss_67C[no]);
                machine->charNo = -1;
                ret = 1;
                break;
            }
            HuWinMesSet(lbl_1_bss_606, sel + 0x19000F);
            HuWinMesWait(lbl_1_bss_606);
            HuWinMesSet(lbl_1_bss_604, 0x20004);
            HuWinDispOn(lbl_1_bss_604);
        } else if (fn_1_4FD0(1 << no) & 0x100) {
            HuAudFXPlay(1);
            HuWinDispOff(lbl_1_bss_604);
            for (i = 1; i <= 10; i++) {
                f = 1.0 - (double)i / 10.0;
                for (j = 0; j < 4; j++) {
                    if (sel == j) {
                        HuSprScaleSet(lbl_1_bss_718, j, f, f);
                    } else {
                        HuSprScaleSet(lbl_1_bss_718, j, 0.8 * f, 0.8 * f);
                    }
                }
                HuPrcVSleep();
            }
            switch (sel) {
                case 0:
                    HuWinExClose(lbl_1_bss_606);
                    HuAudFXPlay(0x50D);
                    for (i = 1; i <= 30; i++) {
                        f = cos((M_PI * (90.0 * ((double)i / 30.0))) / 180.0);
                        Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, 1.0f, f);
                        Hu3DModelRotSet(lbl_1_bss_67C[no].bodyMdl, 0.0f, 600.0 * (1.0 - f) + ((no + 1) * 60 + 60), 0.0f);
                        HuPrcVSleep();
                    }
                    fn_1_4724(&lbl_1_bss_67C[no]);
                    if (fn_1_8954(no, 1) == 0) {
                        fn_1_44E4(&lbl_1_bss_67C[no], machine->partNo[0], machine->partNo[1], machine->partNo[3], 0x40);
                        fn_1_8704(no);
                        for (i = 1; i <= 30; i++) {
                            f = sin((M_PI * (90.0 * ((double)i / 30.0))) / 180.0);
                            Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, 1.0f, f);
                            Hu3DModelRotSet(lbl_1_bss_67C[no].bodyMdl, 0.0f, 600.0 * (1.0 - f) + ((no + 1) * 60 + 60), 0.0f);
                            HuPrcVSleep();
                        }
                        HuWinExOpen(lbl_1_bss_606);
                    } else {
                        HuWinExOpen(lbl_1_bss_606);
                        fn_1_C360(no, lbl_1_bss_606);
                    }
                    break;
                case 1:
                    HuWinExClose(lbl_1_bss_606);
                    lbl_1_bss_6D4[0] = machine->partNo[0];
                    lbl_1_bss_6D4[1] = machine->partNo[1];
                    lbl_1_bss_6D4[2] = machine->partNo[2];
                    lbl_1_bss_6D4[3] = machine->partNo[3];
                    lbl_1_bss_6D4[4] = machine->charNo;
                    strcpy((char *)&view, machine->name);
                    view.bodyNo = -1;
                    proc = HuPrcChildCreate(fn_1_88BC, 1000, 0x1000, 0, HuPrcCurrentGet());
                    proc->property = &view;
                    fn_1_AFCC(&view, 0x2000B);
                    while ((fn_1_4FD0(1 << no) & 0x200) == 0) {
                        HuPrcVSleep();
                    }
                    HuAudFXPlay(3);
                    HuPrcKill(proc);
                    fn_1_B8E8(&view);
                    fn_1_4724(&view);
                    HuWinExOpen(lbl_1_bss_606);
                    break;
                case 2:
                menu_c538:
                    fn_1_C538(no);
                    break;
            }
            for (i = 1; i <= 10; i++) {
                f = (double)i / 10.0;
                for (j = 0; j < 4; j++) {
                    if (sel == j) {
                        HuSprScaleSet(lbl_1_bss_718, j, f, f);
                    } else {
                        HuSprScaleSet(lbl_1_bss_718, j, 0.8 * f, 0.8 * f);
                    }
                }
                HuPrcVSleep();
            }
            HuWinMesSet(lbl_1_bss_606, sel + 0x19000F);
            HuWinMesWait(lbl_1_bss_606);
            HuWinMesSet(lbl_1_bss_604, 0x20004);
            HuWinDispOn(lbl_1_bss_604);
        } else if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            HuWinDispOff(lbl_1_bss_604);
            break;
        }
        HuPrcVSleep();
    }
    for (i = 1; i <= 20; i++) {
        f = 128.0 - 500.0 * (1.0 - cos((M_PI * (90.0 * ((double)i / 20.0))) / 180.0));
        HuSprPosSet(lbl_1_bss_718, 0, 96.0f, f);
        HuSprPosSet(lbl_1_bss_718, 1, 224.0f, f);
        HuSprPosSet(lbl_1_bss_718, 2, 352.0f, f);
        HuSprPosSet(lbl_1_bss_718, 3, 480.0f, f);
        HuPrcVSleep();
    }
    fn_1_4E14();
    return ret;
}

// Puts the machine model of a player on the garage pedestal
static void fn_1_8704(s16 no)
{
    fn_1_4638(&lbl_1_bss_67C[no], 4);
    fn_1_4534(&lbl_1_bss_67C[no], 1450.0 * -sin((M_PI * (no * 60 + 60)) / 180.0), 0.0f, 1450.0 * -cos((M_PI * (no * 60 + 60)) / 180.0));
    fn_1_4590(&lbl_1_bss_67C[no], 0.0f, (no + 1) * 60 + 60, 0.0f);
}

// Process: turns the preview machine around while it exists
static void fn_1_88BC(void)
{
    s16 angle;
    SdRoomMachine *machine;
    HUPROCESS *proc;

    angle = 0;
    proc = HuPrcCurrentGet();
    machine = proc->property;
    while (1) {
        if (machine->bodyNo >= 0) {
            Hu3DModelRotSet(machine->bodyMdl, 0.0f, angle, 0.0f);
            angle++;
            if (angle > 360) {
                angle -= 360;
            }
        }
        HuPrcVSleep();
    }
}

// Part picker / machine builder for one player. mode 0 = build a new machine (with name entry),
// mode 1 = change the parts of an existing one. Returns 1 if a machine was built.
static s32 fn_1_8954(s16 no, s16 mode)
{
    s16 sp8[5];
    s16 i;
    GWSDMACHINE *machine;
    s16 sel;
    s16 dir;
    s32 ret;
    s16 count;
    s16 choice;
    float f;

    ret = 0;
    Hu3DCameraPerspectiveSet(8, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(8, -3.5555496f, 72.0f, 256.0f, 192.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 0x16, 0x4C, 0xCC, 0xB8);
    omCameraViewSetMulti(8, &lbl_1_data_10E8);
    lbl_1_bss_724 = 0;
    fn_1_4D0C(0xD);
    lbl_1_bss_726 = lbl_1_bss_722 = sel = 0;
    machine = &GwSdCommon.machine[no];
    if (machine->charNo != -1) {
        for (i = 0; i < 4; i++) {
            sp8[i] = machine->partNo[i];
        }
        sp8[i] = machine->charNo;
    } else {
        for (i = 0; i < 5; i++) {
            sp8[i] = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        (&lbl_1_bss_67C[no].bodyNo)[i] = -1;
    }
    if (mode == 0) {
        for (i = 0; i < 5; i++) {
            lbl_1_bss_6D4[i] = -1;
        }
    } else {
        lbl_1_bss_6D4[0] = machine->partNo[0];
        lbl_1_bss_6D4[1] = machine->partNo[1];
        lbl_1_bss_6D4[2] = machine->partNo[2];
        lbl_1_bss_6D4[3] = machine->partNo[3];
        lbl_1_bss_6D4[4] = machine->charNo;
    }
    fn_1_9FAC(no);
    fn_1_A464();
    lbl_1_bss_724 = fn_1_AF04(lbl_1_bss_726, sp8[0]);
    lbl_1_bss_722 = lbl_1_bss_724 > 4 ? lbl_1_bss_724 - 4 : 0;
    sel = lbl_1_bss_724 - lbl_1_bss_722;
    OSReport("top:%d,idx:%d\n", lbl_1_bss_722, lbl_1_bss_724);
    fn_1_AC08(214.0f, 72.0f);
    fn_1_A868(lbl_1_bss_726, lbl_1_bss_722);
    if (mode == 1) {
        fn_1_AE4C(no);
        for (i = 1; i <= 10; i++) {
            f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
            Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, f, f);
            HuPrcVSleep();
        }
    }
    HuWinMesSet(lbl_1_bss_728[0], 0x190027);
    HuWinDispOn(lbl_1_bss_728[0]);
    while (1) {
        dir = 0;
        if (fn_1_507C(1 << no) & 8) {
            sel--;
            dir = -1;
            if (sel < 0) {
                if (lbl_1_bss_722 != 0) {
                    lbl_1_bss_722--;
                } else {
                    dir = 0;
                }
                sel = 0;
            }
        } else if (fn_1_507C(1 << no) & 4) {
            sel++;
            dir = 1;
            if (sel + lbl_1_bss_722 < lbl_1_bss_6FE) {
                if (sel >= 5) {
                    if (lbl_1_bss_722 + 5 < lbl_1_bss_6FE) {
                        lbl_1_bss_722++;
                    } else {
                        dir = 0;
                    }
                    sel = 4;
                }
            } else {
                dir = 0;
                sel--;
            }
        } else if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            lbl_1_bss_726--;
            if (lbl_1_bss_726 >= 0) {
                fn_1_4724(&lbl_1_bss_67C[no]);
                if (mode == 0) {
                    lbl_1_bss_6D4[lbl_1_bss_726] = -1;
                }
                if (lbl_1_bss_726 < 4) {
                    (&lbl_1_bss_67C[no].bodyNo)[lbl_1_bss_726] = -1;
                }
                fn_1_AE4C(no);
            }
            HuAudFXPlay(0x50C);
            lbl_1_bss_724 = fn_1_AF04(lbl_1_bss_726, sp8[lbl_1_bss_726]);
            lbl_1_bss_722 = lbl_1_bss_724 > 4 ? lbl_1_bss_724 - 4 : 0;
            sel = lbl_1_bss_724 - lbl_1_bss_722;
            if (lbl_1_bss_726 < 0) {
                if (mode == 1) {
                    for (i = 1; i <= 10; i++) {
                        f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                        Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, f, f);
                        HuPrcVSleep();
                    }
                }
                fn_1_A55C();
                ret = 1;
                break;
            }
            dir = -10;
        } else if (fn_1_4FD0(1 << no) & 0x100) {
            HuAudFXPlay(1);
            i = count = 0;
            for (; i < lbl_1_data_4F4[lbl_1_bss_726]; i++) {
                if (fn_1_3EC0(lbl_1_bss_726, i) != 0) {
                    if (count == lbl_1_bss_724) {
                        break;
                    }
                    count++;
                }
            }
            sp8[lbl_1_bss_726] = i;
            lbl_1_bss_6D4[lbl_1_bss_726] = i;
            HuAudFXPlay(0x50B);
            lbl_1_bss_6D4[4] = -1;
            fn_1_AE4C(no);
            lbl_1_bss_726++;
            lbl_1_bss_724 = fn_1_AF04(lbl_1_bss_726, sp8[lbl_1_bss_726]);
            lbl_1_bss_722 = lbl_1_bss_724 > 4 ? lbl_1_bss_724 - 4 : 0;
            sel = lbl_1_bss_724 - lbl_1_bss_722;
            if (lbl_1_bss_726 >= 4) {
                if (mode == 0) {
                    for (i = 1; i <= 10; i++) {
                        f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                        Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, f, f);
                        HuPrcVSleep();
                    }
                    fn_1_A55C();
                    omCameraViewSetMulti(8, &lbl_1_data_10E8);
                    while (1) {
                        if (NameEnterMain((char *)&lbl_1_bss_67C[no], 1 << no) != 0) {
                            fn_1_AFCC(&lbl_1_bss_67C[no], 0);
                            HuWinExOpen(lbl_1_bss_570);
                            HuWinMesSet(lbl_1_bss_570, 0x19001D);
                            HuWinMesWait(lbl_1_bss_570);
                            choice = HuWinChoiceGet(lbl_1_bss_570, -1);
                            HuWinExClose(lbl_1_bss_570);
                            fn_1_B8E8(&lbl_1_bss_67C[no]);
                            if (choice == 0) {
                                ret = 0;
                                goto done;
                            }
                        } else {
                            lbl_1_bss_726 = 3;
                            lbl_1_bss_724 = fn_1_AF04(lbl_1_bss_726, sp8[lbl_1_bss_726]);
                            lbl_1_bss_722 = lbl_1_bss_724 > 4 ? lbl_1_bss_724 - 4 : 0;
                            sel = lbl_1_bss_724 - lbl_1_bss_722;
                            fn_1_A464();
                            fn_1_A868(lbl_1_bss_726, lbl_1_bss_722);
                            fn_1_4724(&lbl_1_bss_67C[no]);
                            if (mode == 0) {
                                lbl_1_bss_6D4[lbl_1_bss_726] = -1;
                            }
                            fn_1_AE4C(no);
                            for (i = 1; i <= 10; i++) {
                                f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                                Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, f, f);
                                HuPrcVSleep();
                            }
                            break;
                        }
                    }
                } else {
                    strcpy((char *)&lbl_1_bss_67C[no], GwSdCommon.machine[no].name);
                    for (i = 1; i <= 10; i++) {
                        f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                        Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, f, f);
                        HuPrcVSleep();
                    }
                    fn_1_A55C();
                    omCameraViewSetMulti(8, &lbl_1_data_10E8);
                    fn_1_AFCC(&lbl_1_bss_67C[no], 0);
                    HuWinExOpen(lbl_1_bss_570);
                    HuWinMesSet(lbl_1_bss_570, 0x19001D);
                    HuWinMesWait(lbl_1_bss_570);
                    choice = HuWinChoiceGet(lbl_1_bss_570, -1);
                    HuWinExClose(lbl_1_bss_570);
                    fn_1_B8E8(&lbl_1_bss_67C[no]);
                    if (choice == 0) {
                        ret = 0;
                        goto done;
                    }
                    lbl_1_bss_726 = 3;
                    lbl_1_bss_724 = fn_1_AF04(lbl_1_bss_726, sp8[lbl_1_bss_726]);
                    lbl_1_bss_722 = lbl_1_bss_724 > 4 ? lbl_1_bss_724 - 4 : 0;
                    sel = lbl_1_bss_724 - lbl_1_bss_722;
                    fn_1_A464();
                    fn_1_A868(lbl_1_bss_726, lbl_1_bss_722);
                    fn_1_4724(&lbl_1_bss_67C[no]);
                    fn_1_AE4C(no);
                    for (i = 1; i <= 10; i++) {
                        f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                        Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, f, f);
                        HuPrcVSleep();
                    }
                }
            }
            dir = 10;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            lbl_1_bss_724 = lbl_1_bss_722 + sel;
            fn_1_A868(lbl_1_bss_726, lbl_1_bss_722);
            fn_1_A704(lbl_1_bss_728[5], lbl_1_bss_726);
            HuWinMesSet(lbl_1_bss_728[0], lbl_1_bss_726 + 0x190027);
            HuWinMesSet(lbl_1_bss_728[2], 0x20019);
            HuWinPosSet(lbl_1_bss_728[2], 16.0f, 354.0f);
        }
        CZoomM[3] += HuPadTrigL[no] / 2;
        CZoomM[3] -= HuPadTrigR[no] / 2;
        if (CZoomM[3] < 3000.0f) {
            CZoomM[3] = 3000.0f;
        }
        if (CZoomM[3] > 7000.0f) {
            CZoomM[3] = 7000.0f;
        }
        HuPrcVSleep();
    }
done:
    fn_1_4724(&lbl_1_bss_67C[no]);
    HuPrcKill(lbl_1_bss_678);
    if (ret == 0) {
        if (mode == 0) {
            HuAudSStreamPause(0, 1);
        }
        machine = &GwSdCommon.machine[no];
        for (i = 0; i < 4; i++) {
            machine->partNo[i] = lbl_1_bss_6D4[i];
        }
        machine->charNo = 0x40;
        strcpy(machine->name, (char *)&lbl_1_bss_67C[no]);
        fn_1_44E4(&lbl_1_bss_67C[no], lbl_1_bss_6D4[0], lbl_1_bss_6D4[1], lbl_1_bss_6D4[3], lbl_1_bss_6D4[4]);
        fn_1_4638(&lbl_1_bss_67C[no], 4);
        fn_1_4534(&lbl_1_bss_67C[no], 1450.0 * -sin((M_PI * (no * 60 + 60)) / 180.0), 0.0f, 1450.0 * -cos((M_PI * (no * 60 + 60)) / 180.0));
        HuAudFXPlay(0x50A);
        for (i = 1; i <= 30; i++) {
            f = sin((M_PI * (90.0 * ((double)i / 30.0))) / 180.0);
            Hu3DModelScaleSet(lbl_1_bss_67C[no].bodyMdl, f, 1.0f, f);
            Hu3DModelRotSet(lbl_1_bss_67C[no].bodyMdl, 0.0f, 600.0 * (1.0 - f) + ((no + 1) * 60 + 60), 0.0f);
            HuPrcVSleep();
        }
    }
    fn_1_4E14();
    fn_1_A63C();
    HuDataDirClose(0xBC0000);
    if (ret != 0) {
        return 0;
    }
    return 1;
}

// Creates the windows, sprites and preview process of the part picker
static void fn_1_9FAC(s16 no)
{
    s16 win;
    s16 i;
    s16 grp;
    ANIMDATA *anim;
    s16 spr;

    winPrio = 0x3E8;
    win = HuWinCreate(16.0f, 32.0f, 0x140, 0x28, 0);
    lbl_1_bss_728[0] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSpeedSet(win, 0);
    HuWinDispOff(win);
    win = HuWinCreate(16.0f, 354.0f, 0x140, 0x58, 0);
    lbl_1_bss_728[2] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x20019);
    HuWinDispOff(lbl_1_bss_728[2]);
    win = HuWinExCreate(16.0f, 72.0f, 0xC0, 0xC0, -1);
    lbl_1_bss_728[3] = win;
    HuWinDrawNoSet(win, 0x40);
    HuWinMesSpeedSet(win, 0);
    win = HuWinExCreate(214.0f, 72.0f, 0x15A, 0xD0, -1);
    lbl_1_bss_728[4] = win;
    HuWinMesSpeedSet(win, 0);
    win = HuWinCreate(332.0f, 240.0f, 0x7E, 0x30, 0);
    lbl_1_bss_728[5] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSpeedSet(win, 0);
    fn_1_A704(win, lbl_1_bss_726);
    HuWinDispOff(lbl_1_bss_728[5]);
    win = HuWinExCreate(214.0f, 280.0f, 0x15A, 0x92, -1);
    lbl_1_bss_728[6] = win;
    HuWinMesSpeedSet(win, 0);
    for (i = 0; i < 10; i++) {
        win = HuWinCreate(0.0f, 0.0f, 0x196, 0x28, 0);
        lbl_1_bss_736[i] = win;
        HuWinBGTPLvlSet(win, 0.0f);
        HuWinMesSpeedSet(win, 0);
    }
    anim = HuSprAnimDataRead(0xE70002);
    grp = HuSprGrpCreate(3);
    lbl_1_bss_71A = grp;
    spr = HuSprCreate(anim, 0x64, 0x13);
    HuSprGrpMemberSet(grp, 0, spr);
    HuSprPosSet(grp, 0, 320.0f, 240.0f);
    HuSprScaleSet(grp, 0, 1.0f, -1.0f);
    spr = HuSprCreate(anim, 0x64, 0x13);
    HuSprGrpMemberSet(grp, 1, spr);
    HuSprPosSet(grp, 1, 320.0f, 240.0f);
    anim = HuSprAnimDataRead(0xE70001);
    spr = HuSprCreate(anim, 0x64, 0);
    HuSprGrpMemberSet(grp, 2, spr);
    HuSprPosSet(grp, 2, 320.0f, 240.0f);
    HuSprGrpDrawNoSet(grp, 0);
    lbl_1_bss_678 = HuPrcChildCreate(fn_1_88BC, 1000, 0x1000, 0, HuPrcCurrentGet());
    lbl_1_bss_678->property = &lbl_1_bss_67C[no];
    HuSprGrpPosSet(lbl_1_bss_71A, -1000.0f, 0.0f);
}

// Shows the part picker windows
static void fn_1_A464(void)
{
    s16 i;

    HuSprAttrSet(lbl_1_bss_71A, 2, 4);
    HuWinExOpen(lbl_1_bss_728[3]);
    HuWinExOpen(lbl_1_bss_728[4]);
    HuWinExOpen(lbl_1_bss_728[6]);
    HuWinDispOn(lbl_1_bss_728[0]);
    HuWinDispOn(lbl_1_bss_728[2]);
    HuWinDispOn(lbl_1_bss_728[5]);
    for (i = 0; i < 10; i++) {
        HuWinDispOn(lbl_1_bss_736[i]);
    }
    HuSprGrpPosSet(lbl_1_bss_71A, 0.0f, 0.0f);
}

// Hides the part picker windows
static void fn_1_A55C(void)
{
    s16 i;

    HuWinDispOff(lbl_1_bss_728[0]);
    HuWinDispOff(lbl_1_bss_728[2]);
    HuWinDispOff(lbl_1_bss_728[5]);
    for (i = 0; i < 10; i++) {
        HuWinDispOff(lbl_1_bss_736[i]);
    }
    HuSprGrpPosSet(lbl_1_bss_71A, -1000.0f, 0.0f);
    HuWinExClose(lbl_1_bss_728[3]);
    HuWinExClose(lbl_1_bss_728[4]);
    HuWinExClose(lbl_1_bss_728[6]);
}

// Deletes the part picker windows and sprites
static void fn_1_A63C(void)
{
    s16 i;

    HuWinKill(lbl_1_bss_728[0]);
    HuWinKill(lbl_1_bss_728[2]);
    HuWinKill(lbl_1_bss_728[3]);
    HuWinKill(lbl_1_bss_728[4]);
    HuWinKill(lbl_1_bss_728[5]);
    HuWinKill(lbl_1_bss_728[6]);
    for (i = 0; i < 10; i++) {
        HuWinKill(lbl_1_bss_736[i]);
    }
    HuSprGrpKill(lbl_1_bss_71A);
}

// Sets the "owned / total" parts counter window of a category
static void fn_1_A704(s16 win, s16 cat)
{
    s16 owned;
    s16 i;

    if (cat != 4) {
        i = owned = 0;
        for (; i < lbl_1_data_4F4[cat]; i++) {
            if (GW_SDPART_FLAG(cat) & (1 << i)) {
                owned++;
            }
        }
    } else {
        owned = 11;
    }
    sprintf(lbl_1_bss_71C, "%02d", owned);
    sprintf(lbl_1_bss_71C + 3, "%02d", lbl_1_data_4F4[cat]);
    HuWinInsertMesSet(win, MESSNUM_PTR(lbl_1_bss_71C), 0);
    HuWinInsertMesSet(win, MESSNUM_PTR(lbl_1_bss_71C + 3), 1);
    HuWinMesSet(win, 0x19002C);
    HuWinScaleSet(win, 0.8f, 0.8f);
}

// Fills the part list windows for a category, starting at entry top
static void fn_1_A868(s16 cat, s16 top)
{
    SdRoomPart *part;
    s16 i;
    s16 count;
    float row;

    part = lbl_1_data_4E0[cat];
    i = lbl_1_bss_6FE = 0;
    for (; i < lbl_1_data_4F4[cat]; i++) {
        if (fn_1_3EC0(cat, i) != 0) {
            lbl_1_bss_6DE[lbl_1_bss_6FE] = i;
            lbl_1_bss_6FE++;
        }
    }
    for (i = 0; i < 5; i++) {
        if (i + top >= lbl_1_bss_6FE) {
            HuWinHomeClear(lbl_1_bss_736[i]);
        } else {
            HuWinMesSet(lbl_1_bss_736[i], part[lbl_1_bss_6DE[i + top]].dataNum[0]);
        }
    }
    if (top + 5 < lbl_1_bss_6FE) {
        HuSprAttrReset(lbl_1_bss_71A, 1, 4);
    } else {
        HuSprAttrSet(lbl_1_bss_71A, 1, 4);
    }
    if (top > 0) {
        HuSprAttrReset(lbl_1_bss_71A, 0, 4);
    } else {
        HuSprAttrSet(lbl_1_bss_71A, 0, 4);
    }
    if (lbl_1_bss_724 >= 0) {
        HuSprAttrReset(lbl_1_bss_71A, 2, 4);
    } else {
        HuSprAttrSet(lbl_1_bss_71A, 2, 4);
    }
    row = lbl_1_bss_724 - top;
    HuSprPosSet(lbl_1_bss_71A, 2, 10.0f + lbl_1_bss_704, 8.0f + (32.0f + (lbl_1_bss_700 + 32.0f * row)));
    i = count = 0;
    for (; i < lbl_1_data_4F4[cat]; i++) {
        if (fn_1_3EC0(cat, i) != 0) {
            if (count == lbl_1_bss_724) {
                break;
            }
            count++;
        }
    }
    part = &lbl_1_data_4E0[cat][i];
    HuWinMesSet(lbl_1_bss_728[6], part->dataNum[1]);
}

// Moves the part picker windows to (x, y)
static void fn_1_AC08(float x, float y)
{
    s16 i;

    for (i = 0; i < 5; i++) {
        HuWinPosSet(lbl_1_bss_736[i], 16.0f + x, 16.0f + (y + (i << 5)));
    }
    HuWinPosSet(lbl_1_bss_728[4], x, y);
    HuWinPosSet(lbl_1_bss_728[5], 15.0f + (240.0f + x), 16.0f + (160.0f + y));
    HuSprPosSet(lbl_1_bss_71A, 0, 173.0f + x, 16.0f + y);
    HuSprPosSet(lbl_1_bss_71A, 1, 173.0f + x, 32.0f + (160.0f + y));
    HuSprPosSet(lbl_1_bss_71A, 2, 10.0f + x, 8.0f + (32.0f + (y + (lbl_1_bss_724 << 5))));
    lbl_1_bss_704 = x;
    lbl_1_bss_700 = y;
}

// Rebuilds the preview machine from the parts chosen so far
static void fn_1_AE4C(s16 no)
{
    fn_1_4724(&lbl_1_bss_67C[no]);
    if (lbl_1_bss_6D4[0] != -1) {
        fn_1_42E0(&lbl_1_bss_67C[no], lbl_1_bss_6D4[0], lbl_1_bss_6D4[1], lbl_1_bss_6D4[3], lbl_1_bss_6D4[4]);
        fn_1_4638(&lbl_1_bss_67C[no], 8);
    }
}

// Returns the position of part within the owned parts of category cat
static s16 fn_1_AF04(s16 cat, s16 part)
{
    s16 count;
    s16 i;

    if (part < 0) {
        part = 0;
    }
    if (cat == 4) {
        return part;
    }
#ifdef TARGET_PC
    // Vita port: a machine built while Settings > Unlock Everything was on can hold a part the player does not own.  Its place in the list
    // could then be past the end: start at the first owned part (parts in use are always owned in the original game).
    if (cat >= 0 && part > 0 && fn_1_3EC0(cat, part) == 0) {
        return 0;
    }
#endif
    i = count = 0;
    for (; i < lbl_1_data_4F4[cat]; i++) {
        if (i == part) {
            break;
        }
        if (fn_1_3EC0(cat, i) != 0) {
            count++;
        }
    }
    return count;
}

static float lbl_1_data_1174[5][2] = {
    { 0.0f, -92.0f },
    { -88.0f, -28.0f },
    { -55.0f, 75.0f },
    { 54.0f, 75.0f },
    { 88.0f, -28.0f },
};
static float lbl_1_data_119C[5][2] = {
    { 0.0f, 0.0f },
    { -12.0f, 0.0f },
    { -18.0f, 0.0f },
    { 20.0f, 0.0f },
    { 10.0f, 0.0f },
};
static s16 lbl_1_data_11C4[10] = { 3, 12, -8, 20, -3, 8, -3, 13, 1, 9 };

// Opens the machine info windows (name, parts, torque graph) and the 3D preview
static void fn_1_AFCC(SdRoomMachine *m, u32 mesNum)
{
    s16 stat[5];
    Vec p2;
    Vec p3;
    s16 win;
    s16 grp;
    s16 mdl;
    s16 i;
    s16 spr;

    win = HuWinExCreateFrame(16.0f, 32.0f, 0x220, 0x136, -1, 0);
    lbl_1_bss_5F6[0] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0x32);
    HuWinDrawNoSet(win, 0x40);
    HuWinExOpen(win);
    win = HuWinCreate(48.0f, 304.0f, 0xC0, 0x2A, 0);
    lbl_1_bss_5F6[1] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0x28);
    HuWinAttrSet(win, 0x800);
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSet(win, MESSNUM_PTR(m));
    win = HuWinCreate(280.0f, 230.0f, 0x118, 0x78, 0);
    lbl_1_bss_5F6[2] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0x28);
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinInsertMesSet(win, lbl_1_bss_6D4[0] + 0x1A0017, 0);
    HuWinInsertMesSet(win, lbl_1_bss_6D4[1] + 0x1A0001, 1);
    HuWinInsertMesSet(win, lbl_1_bss_6D4[2] + 0x1A000C, 2);
    HuWinInsertMesSet(win, lbl_1_bss_6D4[3] + 0x1A0022, 3);
    HuWinMesSet(win, 0x450008);
    win = HuWinCreate(-10000.0f, 352.0f, 0x220, 0x1A, 0);
    lbl_1_bss_5F6[3] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0x28);
    HuWinAttrSet(win, 0x800);
    HuWinBGTPLvlSet(win, 0.0f);
    if (mesNum != 0) {
        HuWinMesSet(win, mesNum);
    }
    HuDataDirClose(0xBC0000);
    fn_1_C384(lbl_1_bss_6D4[0], lbl_1_bss_6D4[1], lbl_1_bss_6D4[2], lbl_1_bss_6D4[3], stat);
    lbl_1_bss_5E0[0] = stat[3];
    lbl_1_bss_5E0[1] = stat[1];
    lbl_1_bss_5E0[2] = lbl_1_data_11C4[4] + ((lbl_1_data_11C4[5] - lbl_1_data_11C4[4]) - (stat[2] - lbl_1_data_11C4[4]));
    OSReport("Toruque:%d\n", lbl_1_bss_5E0[2]);
    lbl_1_bss_5E0[3] = lbl_1_data_11C4[6] + ((lbl_1_data_11C4[7] - lbl_1_data_11C4[6]) - (stat[0] - lbl_1_data_11C4[6]));
    lbl_1_bss_5E0[4] = stat[4];
    grp = HuSprGrpCreate(3);
    lbl_1_bss_5F4 = grp;
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0041), 0x1E, 0);
    HuSprGrpMemberSet(grp, 0, spr);
    spr = HuSprCreate(HuSprAnimDataRead(0xBE0042), 0x19, 0);
    HuSprGrpMemberSet(grp, 1, spr);
    HuSprAttrSet(grp, 1, 8);
    if (lbl_1_bss_5E0[0] < -50 || lbl_1_bss_5E0[1] < -50 || lbl_1_bss_5E0[2] < -50 || lbl_1_bss_5E0[3] < -50 || lbl_1_bss_5E0[4] < -50) {
        spr = HuSprCreate(HuSprAnimDataRead(0xBE0044), 0x18, 0);
    } else {
        spr = HuSprFuncCreate(fn_1_BAA0, 0x1C);
    }
    HuSprGrpMemberSet(grp, 2, spr);
    HuSprGrpPosSet(grp, 424.0f, 151.0f);
    HuSprGrpScaleSet(grp, 1.0f, 1.0f);
    HuSprGrpDrawNoSet(grp, 0x40);
    lbl_1_bss_5DC = HuSprAnimDataRead(0xBE0043);
    for (i = 0; i < 5; i++) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(i + 0xBE0045, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_5EA[i] = mdl;
        Hu3DModelCameraSet(mdl, 4);
        p2.x = 424.0 + lbl_1_data_1174[i][0] + lbl_1_data_119C[i][0];
        p2.y = 151.0 + lbl_1_data_1174[i][1] + lbl_1_data_119C[i][1];
        p2.z = 500.0f;
        Hu3D2Dto3D(&p2, 4, &p3);
        Hu3DModelLayerSet(mdl, 6);
        Hu3DModelPosSetV(mdl, &p3);
        Hu3DModelRotSet(mdl, 0.0f, (sdWorkInt[7] + 1) * 60, 0.0f);
        Hu3DModelScaleSet(mdl, 1.3f, 1.3f, 1.3f);
        Hu3DModelAttrSet(mdl, 0x40000001);
    }
    HuDataDirClose(0xBE0000);
    fn_1_4724(m);
    fn_1_44E4(m, lbl_1_bss_6D4[0], lbl_1_bss_6D4[1], lbl_1_bss_6D4[3], lbl_1_bss_6D4[4]);
    fn_1_4638(m, 8);
    fn_1_4590(m, 0.0f, 45.0f, 0.0f);
    lbl_1_bss_620 = Hu3DCamera[3];
    omCameraViewSetMulti(8, &lbl_1_data_1120);
    Hu3DCameraViewportSet(8, -42.222218f, 34.0f, 400.0f, 300.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 0x16, 0x22, 0x137, 0x110);
    for (i = 1; i <= 10; i++) {
        float f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
        Hu3DModelScaleSet(m->bodyMdl, f, f, f);
        HuPrcVSleep();
    }
}

// Closes what fn_1_AFCC opened
static void fn_1_B8E8(SdRoomMachine *m)
{
    float f;
    s16 i;

    for (i = 1; i <= 10; i++) {
        f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
        Hu3DModelScaleSet(m->bodyMdl, f, f, f);
        HuPrcVSleep();
    }
    HuSprGrpKill(lbl_1_bss_5F4);
    for (i = 0; i < 5; i++) {
        Hu3DModelKill(lbl_1_bss_5EA[i]);
    }
    HuSprAnimKill(lbl_1_bss_5DC);
    HuWinKill(lbl_1_bss_5F6[1]);
    HuWinKill(lbl_1_bss_5F6[2]);
    HuWinKill(lbl_1_bss_5F6[3]);
    HuWinExClose(lbl_1_bss_5F6[0]);
    HuWinKill(lbl_1_bss_5F6[0]);
    Hu3DCamera[3] = lbl_1_bss_620;
}

// Sprite function: draws the torque graph of the machine (pentagon of 5 stats)
static void fn_1_BAA0(HUSPRITE *sprP)
{
    Mtx mtx;
    Vec pt;
    GXColor tevColor;
    s16 i;
    float range;
    float val;

    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    tevColor.r = 0xFD;
    tevColor.g = 0xFF;
    tevColor.b = 0;
    tevColor.a = 0xFF;
    GXSetChanAmbColor(GX_COLOR0A0, tevColor);
    GXSetChanMatColor(GX_COLOR0A0, tevColor);
    tevColor.a = sprP->a;
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColor(GX_TEVREG0, tevColor);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    if (sprP->attr & 0x80) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else if (sprP->attr & 0x100) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetZCompLoc(GX_FALSE);
    PSMTXScale(mtx, sprP->scale.x, sprP->scale.y, 1.0f);
    mtxTransCat(mtx, sprP->pos.x, sprP->pos.y, 0.0f);
    PSMTXConcat(*sprP->groupMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    HuSprTexLoad(lbl_1_bss_5DC, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    for (i = 0; i < 5; i++) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
        GXPosition3f32(0.0f, 8.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        range = lbl_1_data_11C4[i * 2 + 1] - lbl_1_data_11C4[i * 2];
        val = lbl_1_bss_5E0[i] - lbl_1_data_11C4[i * 2];
        pt.x = 0.1 * lbl_1_data_1174[i][0] + 0.9 * lbl_1_data_1174[i][0] * (val / range);
        pt.y = 0.1 * lbl_1_data_1174[i][1] + 0.9 * lbl_1_data_1174[i][1] * (val / range);
        GXPosition3f32(pt.x, 8.0f + pt.y, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        if (i < 4) {
            range = lbl_1_data_11C4[(i + 1) * 2 + 1] - lbl_1_data_11C4[(i + 1) * 2];
            val = lbl_1_bss_5E0[i + 1] - lbl_1_data_11C4[(i + 1) * 2];
            pt.x = 0.1 * lbl_1_data_1174[i + 1][0] + 0.9 * lbl_1_data_1174[i + 1][0] * (val / range);
            pt.y = 0.1 * lbl_1_data_1174[i + 1][1] + 0.9 * lbl_1_data_1174[i + 1][1] * (val / range);
        } else {
            range = lbl_1_data_11C4[1] - lbl_1_data_11C4[0];
            val = lbl_1_bss_5E0[0] - lbl_1_data_11C4[0];
            pt.x = 0.1 * lbl_1_data_1174[0][0] + 0.9 * lbl_1_data_1174[0][0] * (val / range);
            pt.y = 0.1 * lbl_1_data_1174[0][1] + 0.9 * lbl_1_data_1174[0][1] * (val / range);
        }
        GXPosition3f32(pt.x, 8.0f + pt.y, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
    }
}

// Empty in the original (only its stack frame remains)
// NONMATCHING: the original body is empty after dead-code removal, but its frame (0x20) still saves f31, r31 and r30 (no LR save).
// The locals that caused those saves are unknown, so the frame cannot be reproduced.
static void fn_1_C360(s16 a, s16 b)
{
    float f;
    s16 x;
    s16 y;
}

// Computes the 5 torque graph stats from the chosen parts
static void fn_1_C384(s16 body, s16 tire, s16 gun, s16 armor, s16 *out)
{
    s8 *p[4];

    p[0] = lbl_1_data_4E0[0][body].val;
    p[1] = lbl_1_data_4E0[1][tire].val;
    p[2] = lbl_1_data_4E0[2][gun].val;
    p[3] = lbl_1_data_4E0[3][armor].val;
    out[0] = p[1][0] + p[2][0] + 5;
    out[1] = p[1][1] + p[0][0] + p[2][1] + p[3][1] + 5;
    out[2] = p[1][2] + p[2][2] + 5;
    out[3] = p[0][2] + p[3][0] + 4;
    out[4] = p[0][1] + 5;
    OSReport("Point %d,%d,%d,%d,%d\n", out[0], out[1], out[2], out[3], out[4]);
}

// Garage "play" menu: pick Battle (multi player machine selection) or Practice
static void fn_1_C538(s16 no)
{
    s16 sp8[3];
    s16 i;
    s16 sel;
    s16 mask;
    GWSDMACHINE *machine;
    s16 ret;
    float f;

    if (omovlevtno == 3 || omovlevtno == 2) {
        HuSprPosSet(lbl_1_bss_718, 4, 224.0f, 128.0f);
        HuSprScaleSet(lbl_1_bss_718, 4, 0.0f, 0.0f);
        HuSprPosSet(lbl_1_bss_718, 5, 352.0f, 128.0f);
        HuSprScaleSet(lbl_1_bss_718, 5, 0.0f, 0.0f);
        sel = omovlevtno == 3 ? 1 : 0;
        omovlevtno = 0;
        HuWinDispOn(lbl_1_bss_606);
        HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
        HuWinMesWait(lbl_1_bss_606);
        HuSprPosSet(lbl_1_bss_718, 4, 224.0f, 128.0f);
        HuSprPosSet(lbl_1_bss_718, 5, 352.0f, 128.0f);
        if (sel == 0) {
            HuSprScaleSet(lbl_1_bss_718, 4, 1.0f, 1.0f);
            HuSprScaleSet(lbl_1_bss_718, 5, 0.8f, 0.8f);
        } else {
            HuSprScaleSet(lbl_1_bss_718, 4, 0.8f, 0.8f);
            HuSprScaleSet(lbl_1_bss_718, 5, 1.0f, 1.0f);
        }
        WipeCreate(1, 0, 60);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            if (GwSdCommon.machine[i].charNo != -1) {
                GwSdCommon.machine[i].charNo = 0x40;
            }
        }
        if (GwSdBackup[GwSdBackupNo].machine.charNo != -1) {
            GwSdBackup[GwSdBackupNo].machine.charNo = 0x40;
        }
    } else {
        HuSprScaleSet(lbl_1_bss_718, 4, 0.8f, 0.8f);
        HuSprScaleSet(lbl_1_bss_718, 5, 0.8f, 0.8f);
        for (i = 1; i <= 10; i++) {
            f = 128.0 - 500.0 * (1.0 - sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0));
            HuSprPosSet(lbl_1_bss_718, 4, 224.0f, f);
            HuSprPosSet(lbl_1_bss_718, 5, 352.0f, f);
            HuPrcVSleep();
        }
        sel = 0;
        for (i = 1; i <= 10; i++) {
            f = 0.8 + 0.2 * sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
            HuSprScaleSet(lbl_1_bss_718, 4, f, f);
            HuPrcVSleep();
        }
        HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
        HuWinMesWait(lbl_1_bss_606);
    }
    HuWinMesSet(lbl_1_bss_604, 0x20004);
    HuWinDispOn(lbl_1_bss_604);
    while (1) {
        if ((fn_1_507C(1 << no) & 1) && sel > 0) {
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                f = 0.8 + 0.2 * cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel + 4, f, f);
                f = 0.8 + 0.2 * sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel + 3, f, f);
                HuPrcVSleep();
            }
            sel--;
            HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
            HuWinMesWait(lbl_1_bss_606);
        } else if ((fn_1_507C(1 << no) & 2) && sel < 1) {
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                f = 0.8 + 0.2 * cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel + 4, f, f);
                f = 0.8 + 0.2 * sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                HuSprScaleSet(lbl_1_bss_718, sel + 5, f, f);
                HuPrcVSleep();
            }
            sel++;
            HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
            HuWinMesWait(lbl_1_bss_606);
        } else if (fn_1_4FD0(1 << no) & 0x100) {
            HuWinDispOff(lbl_1_bss_604);
            HuAudFXPlay(1);
            if (sel == 0) {
                mask = i = 0;
                if (GwSdCommon.machine[0].charNo != -1 && HuPadStatGet(0) != -1) {
                    i++;
                    mask |= 1;
                }
                if (GwSdCommon.machine[1].charNo != -1 && HuPadStatGet(1) != -1) {
                    i++;
                    mask |= 2;
                }
                if (GwSdBackupNo != -1 && HuPadStatGet(2) != -1) {
                    i++;
                    mask |= 4;
                }
                if (i >= 2) {
                    for (i = 1; i <= 15; i++) {
                        f = cos((M_PI * (90.0 * ((double)i / 15.0))) / 180.0);
                        HuSprScaleSet(lbl_1_bss_718, 5, 0.8 * f, 0.8 * f);
                        f = sin((M_PI * (90.0 * ((double)i / 15.0))) / 180.0);
                        HuSprPosSet(lbl_1_bss_718, 4, 224.0f + 64.0f * f, 128.0f + -48.0f * f);
                        HuPrcVSleep();
                    }
                    while (1) {
                        HuWinMesSet(lbl_1_bss_606, 0x190073);
                        ret = fn_1_12940(mask, sp8, fn_1_DD3C);
                        if (ret == 0) {
                            break;
                        }
                        HuWinExClose(lbl_1_bss_606);
                        for (i = 1; i <= 10; i++) {
                            f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                            HuSprScaleSet(lbl_1_bss_718, 4, f, f);
                            HuPrcVSleep();
                        }
                        if (sp8[0] != -1) {
                            GwSdCommon.machine[0].charNo = sp8[0];
                        }
                        if (sp8[1] != -1) {
                            GwSdCommon.machine[1].charNo = sp8[1];
                        }
                        if (sp8[2] != -1) {
                            GwSdBackup[GwSdBackupNo].machine.charNo = sp8[2];
                        }
                        fn_1_DF94(no, mask);
                        if (sp8[0] != -1) {
                            GwSdCommon.machine[0].charNo = 0x40;
                        }
                        if (sp8[1] != -1) {
                            GwSdCommon.machine[1].charNo = 0x40;
                        }
                        if (sp8[2] != -1) {
                            GwSdBackup[GwSdBackupNo].machine.charNo = 0x40;
                        }
                        for (i = 1; i <= 10; i++) {
                            f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                            HuSprScaleSet(lbl_1_bss_718, 4, f, f);
                            HuPrcVSleep();
                        }
                        HuWinExOpen(lbl_1_bss_606);
                    }
                    for (i = 1; i <= 10; i++) {
                        f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                        HuSprPosSet(lbl_1_bss_718, 4, 224.0f + 64.0f * f, 128.0f + -48.0f * f);
                        f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                        HuSprScaleSet(lbl_1_bss_718, 5, 0.8 * f, 0.8 * f);
                        HuPrcVSleep();
                    }
                    sel = 0;
                    HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
                    HuWinMesWait(lbl_1_bss_606);
                } else {
                    mask = i = 0;
                    if (GwSdCommon.machine[0].charNo != -1) {
                        i++;
                        mask |= 1;
                    }
                    if (GwSdCommon.machine[1].charNo != -1) {
                        i++;
                        mask |= 2;
                    }
                    if (GwSdBackupNo != -1) {
                        i++;
                        mask |= 4;
                    }
                    HuAudFXPlay(0x2F0);
                    if (i <= 1) {
                        HuWinMesSet(lbl_1_bss_606, 0x190013);
                    } else {
                        if (no == 0) {
                            if (mask == 7) {
                                HuWinInsertMesSet(lbl_1_bss_606, 0x190083, 0);
                            } else if (mask == 3) {
                                HuWinInsertMesSet(lbl_1_bss_606, 0x190080, 0);
                            } else {
                                HuWinInsertMesSet(lbl_1_bss_606, 0x190081, 0);
                            }
                        } else if (mask == 7) {
                            HuWinInsertMesSet(lbl_1_bss_606, 0x190082, 0);
                        } else if (mask == 3) {
                            HuWinInsertMesSet(lbl_1_bss_606, 0x19007F, 0);
                        } else {
                            HuWinInsertMesSet(lbl_1_bss_606, 0x190081, 0);
                        }
                        HuWinMesSet(lbl_1_bss_606, 0x19007E);
                    }
                    HuWinMesWait(lbl_1_bss_606);
                    HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
                    HuWinMesWait(lbl_1_bss_606);
                }
            } else {
                for (i = 1; i <= 10; i++) {
                    f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                    HuSprScaleSet(lbl_1_bss_718, 4, 0.8 * f, 0.8 * f);
                    f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                    HuSprPosSet(lbl_1_bss_718, 5, 352.0f + -64.0f * f, 128.0f + -48.0f * f);
                    HuPrcVSleep();
                }
                while (1) {
                    machine = &GwSdCommon.machine[no];
                    HuWinMesSet(lbl_1_bss_606, 0x190073);
                    ret = fn_1_12940(1 << no, sp8, fn_1_DD3C);
                    if (ret == 0) {
                        break;
                    }
                    if (sp8[no] != -1) {
                        machine->charNo = sp8[no];
                    }
                    fn_1_113F8(no);
                }
                for (i = 1; i <= 10; i++) {
                    f = sin((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                    HuSprScaleSet(lbl_1_bss_718, 4, 0.8 * f, 0.8 * f);
                    f = cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0);
                    HuSprPosSet(lbl_1_bss_718, 5, 352.0f + -64.0f * f, 128.0f + -48.0f * f);
                    HuPrcVSleep();
                }
                machine->charNo = 0x40;
                sel = 1;
                HuWinMesSet(lbl_1_bss_606, sel + 0x190015);
                HuWinMesWait(lbl_1_bss_606);
            }
            HuWinMesSet(lbl_1_bss_604, 0x20004);
            HuWinDispOn(lbl_1_bss_604);
        } else if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            HuWinDispOff(lbl_1_bss_604);
            for (i = 1; i <= 10; i++) {
                f = 128.0 - 500.0 * (1.0 - cos((M_PI * (90.0 * ((double)i / 10.0))) / 180.0));
                HuSprPosSet(lbl_1_bss_718, 4, 224.0f, f);
                HuSprPosSet(lbl_1_bss_718, 5, 352.0f, f);
                HuPrcVSleep();
            }
            break;
        }
        HuPrcVSleep();
    }
}

// Preview callback of the machine selection: shows the machine of the current player
static void fn_1_DD3C(s16 *out, s16 flag)
{
    GWSDMACHINE *machine;
    s16 no;
    s32 armor;

    no = sdWorkInt[7];
    machine = &GwSdCommon.machine[no];
    fn_1_4724(&lbl_1_bss_67C[no]);
    if (flag != 0) {
        armor = out[no];
    } else {
        armor = 0x40;
    }
    fn_1_44E4(&lbl_1_bss_67C[no], machine->partNo[0], machine->partNo[1], machine->partNo[3], armor);
    fn_1_4638(&lbl_1_bss_67C[no], 4);
    fn_1_4534(&lbl_1_bss_67C[no], 1450.0 * -sin((M_PI * (no * 60 + 60)) / 180.0), 0.0f, 1450.0 * -cos((M_PI * (no * 60 + 60)) / 180.0));
    fn_1_4590(&lbl_1_bss_67C[no], 0.0f, (no + 1) * 60 + 60, 0.0f);
}

static float lbl_1_data_11FC[8][4] = {
    { -33.777767f, 64.0f, 405.33334f, 304.0f },
    { 328.88892f, 40.0f, 284.44446f, 192.0f },
    { 328.88892f, 202.0f, 284.44446f, 192.0f },
    { -32.0f, 0.0f, 426.6667f, 288.0f },
    { 256.0f, 0.0f, 426.6667f, 288.0f },
    { 24.0f, 64.0f, 256.0f, 304.0f },
    { 296.0f, 64.0f, 256.0f, 144.0f },
    { 296.0f, 226.0f, 256.0f, 144.0f },
};
static float lbl_1_data_127C[3][2] = { { 248.0f, 352.0f }, { 520.0f, 192.0f }, { 520.0f, 354.0f } };
static float lbl_1_data_1294[2][2] = { { 64.0f, 200.0f }, { 512.0f, 200.0f } };
static u32 lbl_1_data_12A4[8] = { 0x19003B, 0x19003C, 0x19003D, 0x19003E, 0x19003F, 0x190040, 0x190041, 0x190042 };
static s32 lbl_1_data_12C4[8] = { 1, 2, 3, 4, 5, 6, 7, 0 };

// Machine / game type / opponent / stage selection for the Super Duel battle
static void fn_1_DF94(s16 no, u8 mask)
{
    SdRoomMachine mdl[3];
    s16 win[7];
    GWSDMACHINE *mach[3];
    s16 idx[3];
    float scr[2];
    s16 unk[1];
    GWSDMACHINE *machine;
    s16 i;
    s16 j;
    s16 sel;
    s16 dir;
    float t;
    float fx;
    float fy;

    sel = 0;
    dir = 0;
    unk[0] = 0;
    sdWorkInt[7] = no;
    for (i = 0; i < 2; i++) {
        machine = &GwSdCommon.machine[i];
        if (machine->charNo != -1 && no != i) {
            fn_1_46C4(&lbl_1_bss_67C[i], 0);
        }
    }
    win[0] = HuWinCreate(24.0f, 64.0f, 0x100, 0x130, 0);
    HuWinMesSpeedSet(win[0], 0);
    HuWinDrawNoSet(win[0], 0x40);
    win[1] = HuWinCreate(296.0f, 64.0f, 0x100, 0x90, 0);
    HuWinMesSpeedSet(win[1], 0);
    HuWinDrawNoSet(win[1], 0x40);
    win[2] = HuWinCreate(296.0f, 226.0f, 0x100, 0x90, 0);
    HuWinMesSpeedSet(win[2], 0);
    HuWinDrawNoSet(win[2], 0x40);
    win[3] = HuWinCreate(-10000.0f, 380.0f, 0x230, 0x2A, 0);
    HuWinBGTPLvlSet(win[3], 0.0f);
    HuWinAttrSet(win[3], 0x800);
    HuWinMesSpeedSet(win[3], 0);
    HuWinMesSet(win[3], 0x20004);
    win[4] = HuWinCreate(24.0f, 64.0f, 0x100, 0x2A, 0);
    HuWinMesSpeedSet(win[4], 0);
    HuWinBGTPLvlSet(win[4], 0.0f);
    HuWinAttrSet(win[4], 0x801);
    win[5] = HuWinCreate(296.0f, 64.0f, 0x100, 0x2A, 0);
    HuWinMesSpeedSet(win[5], 0);
    HuWinBGTPLvlSet(win[5], 0.0f);
    HuWinAttrSet(win[5], 0x801);
    win[6] = HuWinCreate(296.0f, 226.0f, 0x100, 0x2A, 0);
    HuWinMesSpeedSet(win[6], 0);
    HuWinBGTPLvlSet(win[6], 0.0f);
    HuWinAttrSet(win[6], 0x801);
    HuSprPosSet(lbl_1_bss_718, 0xC, 152.0f, 216.0f);
    HuSprScaleSet(lbl_1_bss_718, 0xC, 32.0f, 38.0f);
    HuSprPosSet(lbl_1_bss_718, 0xD, 424.0f, 136.0f);
    HuSprScaleSet(lbl_1_bss_718, 0xD, 32.0f, 18.0f);
    HuSprPosSet(lbl_1_bss_718, 0xE, 424.0f, 298.0f);
    HuSprScaleSet(lbl_1_bss_718, 0xE, 32.0f, 18.0f);
    if (no == 0) {
        idx[0] = 0;
        idx[1] = 1;
        idx[2] = 2;
    } else {
        idx[0] = 1;
        idx[1] = 0;
        idx[2] = 2;
    }
    mach[0] = &GwSdCommon.machine[0];
    mach[1] = &GwSdCommon.machine[1];
    if (GwSdBackupNo != -1) {
        mach[2] = &GwSdBackup[GwSdBackupNo].machine;
    } else {
        mach[2] = (GWSDMACHINE *)lbl_1_bss_608;
    }
    for (i = 0; i < 3; i++) {
        machine = mach[idx[i]];
        if (machine != 0 && (mask & (1 << idx[i])) != 0) {
            fn_1_44E4(&mdl[i], machine->partNo[0], machine->partNo[1], machine->partNo[3], machine->charNo);
            fn_1_4638(&mdl[i], 8 << i);
            fn_1_4590(&mdl[i], 0.0f, (i > 0 ? -1 : 1) * 45, 0.0f);
            fn_1_45E4(&mdl[i], 0.9f, 0.9f, 0.9f);
            HuWinMesSet(win[i + 4], MESSNUM_PTR(machine->name));
        } else {
            fn_1_480C(&mdl[i]);
        }
    }
    if (omovlevtno != 2) {
        sdWorkInt[1] = 0;
        if ((mask & (1 << idx[1])) != 0) {
            sdWorkInt[2] = 1;
        }
        if ((mask & (1 << idx[1])) == 0) {
            sdWorkInt[2] = 2;
        }
        sdWorkInt[3] = 0;
        sdWorkInt[4] = 0;
        sdWorkInt[5] = 0;
    }
machine_sel:
    scr[1] = 284.44446f;
    scr[0] = 192.0f;
    Hu3DCameraPerspectiveSet(0x38, 5.0f, 20.0f, 15000.0f, 1.2f);
    omCameraViewSetMulti(8, &lbl_1_data_10E8);
    omCameraViewSetMulti(0x30, &lbl_1_data_1104);
    Hu3DCameraViewportSet(8, lbl_1_data_11FC[0][0], lbl_1_data_11FC[0][1], lbl_1_data_11FC[0][2], lbl_1_data_11FC[0][3], 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 0x1F, 0x44, 0x114, 0x128);
    Hu3DCameraViewportSet(0x10, lbl_1_data_11FC[1][0], lbl_1_data_11FC[1][1], lbl_1_data_11FC[1][2], lbl_1_data_11FC[1][3], 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0x14A, 0x42, 0x11A, 0x8A);
    Hu3DCameraViewportSet(0x20, lbl_1_data_11FC[2][0], lbl_1_data_11FC[2][1], lbl_1_data_11FC[2][2], lbl_1_data_11FC[2][3], 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x20, 0x14A, 0xE4, 0x11A, 0x8A);
    HuSprScaleSet(lbl_1_bss_718, 0xF, 1.0f, 1.0f);
    if (omovlevtno == 2) {
        omovlevtno = 0;
        for (j = 0; j < 3; j++) {
            HuSprAttrSet(lbl_1_bss_718, j + 0xC, 4);
            HuWinBGTPLvlSet(win[j], 0.0f);
            HuWinDispOff(win[j + 4]);
            if (j != sdWorkInt[1] && j != sdWorkInt[2]) {
                fn_1_45E4(&mdl[j], 0.0f, 0.0f, 0.0f);
                HuSprTPLvlSet(lbl_1_bss_718, idx[j] + 9, 0.0f);
            }
        }
        Hu3DCameraScissorSet(8, 0, 0, 0x280, 0x1E0);
        Hu3DCameraScissorSet(0x10, 0, 0, 0x280, 0x1E0);
        Hu3DCameraScissorSet(0x20, 0, 0, 0x280, 0x1E0);
        for (j = 0; j < 2; j++) {
            sel = sdWorkInt[j + 1];
            Hu3DCameraViewportSet(8 << sel, lbl_1_data_11FC[j + 3][0], lbl_1_data_11FC[j + 3][1], lbl_1_data_11FC[j + 3][2], lbl_1_data_11FC[j + 3][3], 0.0f, 1.0f);
            HuSprPosSet(lbl_1_bss_718, idx[sel] + 9, lbl_1_data_1294[j][0], lbl_1_data_1294[j][1]);
        }
        HuSprPosSet(lbl_1_bss_718, 0xF, 288.0f, 180.0f);
        HuSprPosSet(lbl_1_bss_718, sdWorkInt[3] + 6, 64.0f, 250.0f);
        HuSprPosSet(lbl_1_bss_718, sdWorkInt[4] + 0x10, 130.0f, 250.0f);
        for (i = 0; i < 8; i++) {
            HuSprPosSet(lbl_1_bss_716, i, 288.0f, 250.0f);
        }
        HuSprAttrReset(lbl_1_bss_716, sdWorkInt[5], 4);
        HuSprPosSet(lbl_1_bss_718, 0x12, 224.0f, 250.0f);
        HuSprPosSet(lbl_1_bss_718, 0x13, 352.0f, 250.0f);
        if (sdWorkInt[5] != 0) {
            HuSprTPLvlSet(lbl_1_bss_718, 0x12, 1.0f);
        } else {
            HuSprTPLvlSet(lbl_1_bss_718, 0x12, 0.0f);
        }
        if (sdWorkInt[5] < 7) {
            HuSprTPLvlSet(lbl_1_bss_718, 0x13, 1.0f);
        } else {
            HuSprTPLvlSet(lbl_1_bss_718, 0x13, 0.0f);
        }
        HuWinPosSet(win[3], -10000.0f, 310.0f);
        HuWinDispOn(lbl_1_bss_606);
        WipeCreate(1, 0, 0x3C);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        goto stage_sel;
    }
    for (i = 0; i < 3; i++) {
        fn_1_4590(&mdl[i], 0.0f, (i > 0 ? -1 : 1) * 45, 0.0f);
    }
    for (j = 0; j < 3; j++) {
        HuWinDispOff(win[j + 4]);
    }
    for (i = 1; i <= 10; i++) {
        t = (double)i / 10.0;
        for (j = 0; j < 3; j++) {
            HuWinBGTPLvlSet(win[j], 1.0f);
            HuWinScaleSet(win[j], 1.0f, t);
            HuSprPosSet(lbl_1_bss_718, idx[j] + 9, lbl_1_data_127C[j][0], lbl_1_data_127C[j][1]);
            HuSprScaleSet(lbl_1_bss_718, idx[j] + 9, 1.0f, t);
            HuSprTPLvlSet(lbl_1_bss_718, idx[j] + 9, 1.0f);
            fn_1_45E4(&mdl[j], t, t, t);
            HuSprAttrSet(lbl_1_bss_718, j + 0xC, 4);
        }
        HuPrcVSleep();
    }
    for (j = 0; j < 3; j++) {
        HuWinDispOn(win[j + 4]);
    }
    sel = sdWorkInt[2];
    for (i = 0; i < 3; i++) {
        HuSprAttrReset(lbl_1_bss_718, i + 0xC, 4);
    }
    HuSprAttrSet(lbl_1_bss_718, 0xC, 4);
    HuSprAttrSet(lbl_1_bss_718, sel + 0xC, 4);
    while (!(fn_1_4FD0(1 << no) & 0x100)) {
        if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            goto leave;
        }
        dir = -1;
        if ((fn_1_507C(1 << no) & 8) && sel == 2 && (mask & (1 << idx[1]))) {
            dir = 1;
        } else if ((fn_1_507C(1 << no) & 4) && sel == 1 && (mask & (1 << idx[2]))) {
            dir = 2;
        }
        if (dir != -1) {
            HuAudFXPlay(0);
            sel = dir;
            for (i = 0; i < 3; i++) {
                HuSprAttrReset(lbl_1_bss_718, i + 0xC, 4);
            }
            HuSprAttrSet(lbl_1_bss_718, 0xC, 4);
            HuSprAttrSet(lbl_1_bss_718, sel + 0xC, 4);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    sdWorkInt[1] = 0;
    sdWorkInt[2] = sel;
    HuWinDispOff(win[3]);
    for (j = 0; j < 3; j++) {
        HuSprAttrSet(lbl_1_bss_718, j + 0xC, 4);
        HuWinDispOff(win[j + 4]);
    }
    for (i = 1; i <= 20; i++) {
        t = 1.0 - ((double)i / 20.0);
        for (j = 0; j < 3; j++) {
            HuWinBGTPLvlSet(win[j], t);
            if (j != sdWorkInt[1] && j != sdWorkInt[2]) {
                if (mach[j]->charNo != -1) {
                    if (j == 0) {
                        fn_1_45E4(&mdl[j], 0.9 * t, 0.9 * t, 0.9 * t);
                    } else {
                        fn_1_45E4(&mdl[j], t, t, t);
                    }
                }
                HuSprTPLvlSet(lbl_1_bss_718, idx[j] + 9, t);
            }
        }
        HuPrcVSleep();
    }
    Hu3DCameraScissorSet(8, 0, 0, 0x280, 0x1E0);
    Hu3DCameraScissorSet(0x10, 0, 0, 0x280, 0x1E0);
    Hu3DCameraScissorSet(0x20, 0, 0, 0x280, 0x1E0);
    omCameraViewMoveMulti(0x38, &lbl_1_data_113C, 0x14, 0);
    for (i = 1; i <= 20; i++) {
        t = (double)i / 20.0;
        for (j = 0; j < 2; j++) {
            sel = sdWorkInt[j + 1];
            Hu3DCameraViewportSet(8 << sel, lbl_1_data_11FC[sel][0] + t * (lbl_1_data_11FC[j + 3][0] - lbl_1_data_11FC[sel][0]),
                                  lbl_1_data_11FC[sel][1] + t * (lbl_1_data_11FC[j + 3][1] - lbl_1_data_11FC[sel][1]),
                                  lbl_1_data_11FC[sel][2] + t * (lbl_1_data_11FC[j + 3][2] - lbl_1_data_11FC[sel][2]),
                                  lbl_1_data_11FC[sel][3] + t * (lbl_1_data_11FC[j + 3][3] - lbl_1_data_11FC[sel][3]), 0.0f, 1.0f);
            {
                fx = lbl_1_data_127C[sel][0];
                fx = fx + t * (lbl_1_data_1294[j][0] - fx);
                fy = lbl_1_data_127C[sel][1];
                fy = fy + t * (lbl_1_data_1294[j][1] - fy);
                HuSprPosSet(lbl_1_bss_718, idx[sel] + 9, fx, fy);
            }
        }
        HuSprPosSet(lbl_1_bss_718, 0xF, 288.0f, 180.0 - 300.0 * (1.0 - t));
        HuPrcVSleep();
    }
    HuAudFXPlay(0x514);
    HuWinExOpen(lbl_1_bss_606);
game_sel:
    sel = sdWorkInt[3];
    for (j = 0; j < 3; j++) {
        HuSprPosSet(lbl_1_bss_718, j + 6, 188.0f + j * 100, 250.0f);
    }
    for (i = 1; i <= 20; i++) {
        t = (double)i / 20.0;
        for (j = 0; j < 3; j++) {
            if (sel == j) {
                HuSprScaleSet(lbl_1_bss_718, j + 6, t, t);
            } else {
                HuSprScaleSet(lbl_1_bss_718, j + 6, 0.8 * t, 0.8 * t);
            }
        }
        HuPrcVSleep();
    }
    HuWinPosSet(win[3], -10000.0f, 310.0f);
    HuWinDispOn(win[3]);
    HuWinMesSet(lbl_1_bss_606, sel + 0x19001F);
    while (!(fn_1_4FD0(1 << no) & 0x100)) {
        if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            HuWinExClose(lbl_1_bss_606);
            HuWinDispOff(win[3]);
            for (i = 1; i <= 10; i++) {
                t = 1.0 - ((double)i / 10.0);
                for (j = 0; j < 3; j++) {
                    if (sel == j) {
                        HuSprScaleSet(lbl_1_bss_718, j + 6, t, t);
                    } else {
                        HuSprScaleSet(lbl_1_bss_718, j + 6, 0.8 * t, 0.8 * t);
                    }
                }
                HuPrcVSleep();
            }
            for (i = 1; i <= 10; i++) {
                t = 1.0 - ((double)i / 10.0);
                HuSprScaleSet(lbl_1_bss_718, 0xF, t, t);
                for (j = 0; j < 3; j++) {
                    if (j == sdWorkInt[1] || j == sdWorkInt[2]) {
                        HuSprScaleSet(lbl_1_bss_718, idx[j] + 9, t, t);
                        fn_1_45E4(&mdl[j], t, t, t);
                    }
                }
                HuPrcVSleep();
            }
            HuSprPosSet(lbl_1_bss_718, 0xF, 0.0f, -1000.0f);
            HuWinPosSet(win[3], -10000.0f, 380.0f);
            HuWinDispOn(win[3]);
            goto machine_sel;
        }
        dir = 0;
        if ((fn_1_507C(1 << no) & 1) && sel != 0) {
            dir = -1;
        } else if ((fn_1_507C(1 << no) & 2) && sel < 2) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                t = 1.0 - (0.2 * ((double)i / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + 6, t, t);
                t = 0.8 + (0.2 * ((double)i / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + dir + 6, t, t);
                HuPrcVSleep();
            }
            sel += dir;
            HuWinMesSet(lbl_1_bss_606, sel + 0x19001F);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    HuWinHomeClear(lbl_1_bss_606);
    sdWorkInt[3] = sel;
    for (i = 1; i <= 10; i++) {
        t = (double)i / 10.0;
        for (j = 0; j < 3; j++) {
            if (sel != j) {
                HuSprScaleSet(lbl_1_bss_718, j + 6, 0.8 * (1.0 - t), 0.8 * (1.0 - t));
            } else {
                fx = 188.0f + j * 100;
                fx = fx + (64.0f - fx) * t;
                HuSprPosSet(lbl_1_bss_718, j + 6, fx, 250.0f);
            }
        }
        HuPrcVSleep();
    }
cpu_sel:
    HuSprPosSet(lbl_1_bss_718, 0x10, 238.0f, 250.0f);
    HuSprPosSet(lbl_1_bss_718, 0x11, 338.0f, 250.0f);
    sel = sdWorkInt[4];
    for (i = 1; i <= 20; i++) {
        t = (double)i / 20.0;
        for (j = 0; j < 2; j++) {
            if (sel == j) {
                HuSprScaleSet(lbl_1_bss_718, j + 0x10, t, t);
            } else {
                HuSprScaleSet(lbl_1_bss_718, j + 0x10, 0.8 * t, 0.8 * t);
            }
        }
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_606, sel + 0x190044);
    while (!(fn_1_4FD0(1 << no) & 0x100)) {
        if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            HuWinHomeClear(lbl_1_bss_606);
            for (i = 1; i <= 10; i++) {
                t = 1.0 - ((double)i / 10.0);
                for (j = 0; j < 2; j++) {
                    if (sel == j) {
                        HuSprScaleSet(lbl_1_bss_718, j + 0x10, t, t);
                    } else {
                        HuSprScaleSet(lbl_1_bss_718, j + 0x10, 0.8 * t, 0.8 * t);
                    }
                }
                HuPrcVSleep();
            }
            for (i = 1; i <= 10; i++) {
                t = 1.0 - ((double)i / 10.0);
                HuSprScaleSet(lbl_1_bss_718, sdWorkInt[3] + 6, t, t);
                HuPrcVSleep();
            }
            goto game_sel;
        }
        dir = 0;
        if ((fn_1_507C(1 << no) & 1) && sel != 0) {
            dir = -1;
        } else if ((fn_1_507C(1 << no) & 2) && sel < 1) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                t = 1.0 - (0.2 * ((double)i / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + 0x10, t, t);
                t = 0.8 + (0.2 * ((double)i / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + dir + 0x10, t, t);
                HuPrcVSleep();
            }
            sel += dir;
            HuWinMesSet(lbl_1_bss_606, sel + 0x190044);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    HuWinHomeClear(lbl_1_bss_606);
    sdWorkInt[4] = sel;
    for (i = 1; i <= 10; i++) {
        t = (double)i / 10.0;
        for (j = 0; j < 2; j++) {
            if (sel != j) {
                HuSprScaleSet(lbl_1_bss_718, j + 0x10, 0.8 * (1.0 - t), 0.8 * (1.0 - t));
            } else {
                fx = 238.0f + j * 100;
                fx = fx + (130.0f - fx) * t;
                HuSprPosSet(lbl_1_bss_718, j + 0x10, fx, 250.0f);
            }
        }
        HuPrcVSleep();
    }
    sel = sdWorkInt[5];
    for (i = 0; i < 8; i++) {
        HuSprPosSet(lbl_1_bss_716, i, 288.0f, 250.0f);
    }
    HuSprPosSet(lbl_1_bss_718, 0x12, 224.0f, 250.0f);
    HuSprPosSet(lbl_1_bss_718, 0x13, 352.0f, 250.0f);
    HuSprTPLvlSet(lbl_1_bss_718, 0x12, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_718, 0x13, 0.0f);
    HuSprAttrReset(lbl_1_bss_716, sel, 4);
    HuSprTPLvlSet(lbl_1_bss_716, sel, 1.0f);
    for (i = 1; i <= 20; i++) {
        t = (double)i / 20.0;
        HuSprScaleSet(lbl_1_bss_716, sel, t, t);
        if (sel != 0) {
            HuSprTPLvlSet(lbl_1_bss_718, 0x12, t);
        }
        if (sel < 7) {
            HuSprTPLvlSet(lbl_1_bss_718, 0x13, t);
        }
        HuPrcVSleep();
    }
stage_sel:
    sel = sdWorkInt[5];
    HuWinMesSet(lbl_1_bss_606, lbl_1_data_12A4[sel]);
    while (!(fn_1_4FD0(1 << no) & 0x100)) {
        if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            HuWinHomeClear(lbl_1_bss_606);
            for (i = 1; i <= 10; i++) {
                t = 1.0 - ((double)i / 10.0);
                HuSprTPLvlSet(lbl_1_bss_716, sel, t);
                if (sel != 0) {
                    HuSprTPLvlSet(lbl_1_bss_718, 0x12, t);
                }
                if (sel < 7) {
                    HuSprTPLvlSet(lbl_1_bss_718, 0x13, t);
                }
                HuPrcVSleep();
            }
            for (i = 1; i <= 10; i++) {
                t = 1.0 - ((double)i / 10.0);
                HuSprScaleSet(lbl_1_bss_718, sdWorkInt[4] + 0x10, t, t);
                HuPrcVSleep();
            }
            goto cpu_sel;
        }
        dir = 0;
        if ((fn_1_507C(1 << no) & 1) && sel != 0) {
            dir = -1;
        } else if ((fn_1_507C(1 << no) & 2) && sel < 7) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            HuSprAttrReset(lbl_1_bss_716, sel, 4);
            HuSprAttrReset(lbl_1_bss_716, sel + dir, 4);
            HuSprPriSet(lbl_1_bss_716, sel, 0x23);
            HuSprPriSet(lbl_1_bss_716, sel + dir, 0x1E);
            for (i = 1; i <= 10; i++) {
                t = (double)i / 10.0;
                HuSprTPLvlSet(lbl_1_bss_716, sel + dir, t);
                if (sel + dir == 0) {
                    HuSprTPLvlSet(lbl_1_bss_718, 0x12, 1.0 - t);
                } else if (sel == 0) {
                    HuSprTPLvlSet(lbl_1_bss_718, 0x12, t);
                }
                if (sel + dir >= 7) {
                    HuSprTPLvlSet(lbl_1_bss_718, 0x13, 1.0 - t);
                } else if (sel == 7) {
                    HuSprTPLvlSet(lbl_1_bss_718, 0x13, t);
                }
                HuPrcVSleep();
            }
            HuSprAttrSet(lbl_1_bss_716, sel, 4);
            sel += dir;
            HuWinMesSet(lbl_1_bss_606, lbl_1_data_12A4[sel]);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(2);
    HuPrcSleep(0x3C);
    sdWorkInt[5] = sel;
    GwSdBattle.gameType = sdWorkInt[3];
    GwSdBattle.stageNo = lbl_1_data_12C4[sdWorkInt[5]];
    if (sdWorkInt[4] == 0) {
        GwPlayerConf[0].type = GwPlayerConf[1].type = 0;
        GwSdBattle.stageType1 = GwSdBattle.stageType2 = -1;
    } else {
        GwPlayerConf[0].type = GwPlayerConf[1].type = 1;
        GwPlayerConf[0].dif = GwPlayerConf[1].dif = 1;
        GwSdBattle.stageType1 = GwSdBattle.stageType2 = 1;
    }
    for (i = 0; i < 2; i++) {
        s16 p = idx[sdWorkInt[i + 1]];
        if (p < 2) {
            GwSdBattle.machine[i] = GwSdCommon.machine[p];
        } else {
            GwSdBattle.machine[i] = GwSdBackup[GwSdBackupNo].machine;
        }
        GwSdBattle.padNo[i] = p;
        GwPlayerConf[i].padNo = p;
    }
    fn_1_4238(2);
    while (1) {
        HuPrcVSleep();
    }
leave:
    for (j = 0; j < 3; j++) {
        HuWinDispOff(win[j + 4]);
    }
    for (i = 1; i <= 10; i++) {
        t = 1.0 - ((double)i / 10.0);
        for (j = 0; j < 3; j++) {
            HuWinScaleSet(win[j], 1.0f, t);
            HuSprPosSet(lbl_1_bss_718, idx[j] + 9, lbl_1_data_127C[j][0], lbl_1_data_127C[j][1]);
            HuSprScaleSet(lbl_1_bss_718, idx[j] + 9, 1.0f, t);
            fn_1_45E4(&mdl[j], t, t, t);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 7; i++) {
        HuWinKill(win[i]);
    }
    for (i = 0; i < 3; i++) {
        HuSprPosSet(lbl_1_bss_718, i + 9, 0.0f, -1000.0f);
    }
    for (i = 0; i < 3; i++) {
        HuSprAttrSet(lbl_1_bss_718, i + 0xC, 4);
    }
    HuSprPosSet(lbl_1_bss_718, 0xF, 0.0f, -1000.0f);
    for (i = 0; i < 3; i++) {
        HuSprPosSet(lbl_1_bss_718, i + 6, 0.0f, -1000.0f);
    }
    for (i = 0; i < 2; i++) {
        HuSprPosSet(lbl_1_bss_718, i + 0x10, 0.0f, -1000.0f);
    }
    for (i = 0; i < 8; i++) {
        HuSprPosSet(lbl_1_bss_716, i, 0.0f, -1000.0f);
    }
    fn_1_4724(&mdl[0]);
    fn_1_4724(&mdl[1]);
    fn_1_4724(&mdl[2]);
    for (i = 0; i < 2; i++) {
        machine = &GwSdCommon.machine[i];
        if (machine->charNo != -1) {
            fn_1_46C4(&lbl_1_bss_67C[i], 1);
        }
    }
}

// Game type / difficulty selection of the one-player quick play (Super Duel)
static void fn_1_113F8(s16 no)
{
    Vec sp14;
    Vec sp8;
    s16 model;
    s16 cnt;
    s16 cnt2;
    s16 dir;
    s16 sel;
    s16 win;
    s16 i;
    s16 j;
    float t;
    float x;
    float y;
    float z;
    GWSDCOMMON *sd;

    sd = &GwSdCommon;
    sdWorkInt[7] = no;
    if (omovlevtno != 3) {
        sdWorkInt[6] = 0;
        sdWorkInt[3] = 0;
    }
    win = HuWinCreate(-10000.0f, 310.0f, 0x230, 0x2A, 0);
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinAttrSet(win, 0x800);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x20004);
game_sel:
    sel = sdWorkInt[3];
    if (GW_UNLOCKED(sd->flagHardWinF)) {
        cnt = 3;
    } else if (GW_UNLOCKED(sd->battleHardWinF)) {
        cnt = 2;
    } else {
        cnt = 1;
    }
#ifdef TARGET_PC
    if (sel >= cnt) {   // Vita port: Settings > Unlock Everything was switched off (pause menu) in a battle of a type that is still locked
        sel = 0;
    }
#endif
    for (i = 0; i < cnt; i++) {
        HuSprPosSet(lbl_1_bss_718, i + 6, 288.0f - (float)(cnt * 100 / 2 - 50) + (float)(i * 100), 270.0f);
    }
    for (j = 1; j <= 20; j++) {
        t = (double)j / 20.0;
        for (i = 0; i < cnt; i++) {
            if (sel == i) {
                HuSprScaleSet(lbl_1_bss_718, i + 6, t, t);
            } else {
                HuSprScaleSet(lbl_1_bss_718, i + 6, 0.8 * t, 0.8 * t);
            }
        }
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_606, sel + 0x19001F);
    while (!(fn_1_4FD0(1 << no) & 0x100)) {
        if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            goto cancel_exit;
        }
        dir = 0;
        if ((fn_1_507C(1 << no) & 1) && sel != 0) {
            dir = -1;
        } else if ((fn_1_507C(1 << no) & 2) && sel < cnt - 1) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            for (j = 1; j <= 10; j++) {
                t = 1.0 - (0.2 * ((double)j / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + 6, t, t);
                t = 0.8 + (0.2 * ((double)j / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + dir + 6, t, t);
                if (j == 5) {
                    HuWinMesSet(lbl_1_bss_606, 0x190000 + sel + dir + 0x1F);
                }
                HuPrcVSleep();
            }
            sel += dir;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    sdWorkInt[3] = sel;
    for (j = 1; j <= 10; j++) {
        t = (double)j / 10.0;
        for (i = 0; i < cnt; i++) {
            if (sel == i) {
                x = 288.0f - (float)(cnt * 100 / 2 - 50) + (float)(i * 100);
                x = x + (288.0f - x) * t;
                y = 270.0f + -68.0f * t;
                HuSprPosSet(lbl_1_bss_718, i + 6, x, y);
            } else {
                HuSprScaleSet(lbl_1_bss_718, i + 6, 0.8 * (1.0 - t), 0.8 * (1.0 - t));
            }
        }
        HuPrcVSleep();
    }
    sel = sdWorkInt[6] = 0;
    cnt2 = 2;
    if (sdWorkInt[3] == 0 && GW_UNLOCKED(sd->battleNormalWinF)) {
        cnt2 = 3;
    }
    if (sdWorkInt[3] == 1 && GW_UNLOCKED(sd->flagNormalWinF)) {
        cnt2 = 3;
    }
    if (sdWorkInt[3] == 2 && GW_UNLOCKED(sd->rabbitNormalWinF)) {
        cnt2 = 3;
    }
    for (i = 0; i < cnt2; i++) {
        HuSprPosSet(lbl_1_bss_718, i + 0x14, 288.0f - (float)(cnt2 * 100 / 2 - 50) + (float)(i * 100), 270.0f);
    }
    for (j = 1; j <= 20; j++) {
        t = (double)j / 20.0;
        for (i = 0; i < cnt2; i++) {
            // (19 Dec review: sel was reset to 0 above by `sel = sdWorkInt[6] = 0`, as in the asm; not a stale value)
            if (sel == i) {
                HuSprScaleSet(lbl_1_bss_718, i + 0x14, t, t);
            } else {
                HuSprScaleSet(lbl_1_bss_718, i + 0x14, 0.8 * t, 0.8 * t);
            }
        }
        HuPrcVSleep();
    }
    sel = sdWorkInt[6];
    HuWinMesSet(lbl_1_bss_606, sel + 0x190046);
    while (!(fn_1_4FD0(1 << no) & 0x100)) {
        if (fn_1_4FD0(1 << no) & 0x200) {
            HuAudFXPlay(3);
            for (j = 1; j <= 10; j++) {
                t = 1.0 - ((double)j / 10.0);
                for (i = 0; i < cnt2; i++) {
                    if (sel == i) {
                        HuSprScaleSet(lbl_1_bss_718, i + 0x14, t, t);
                    } else {
                        HuSprScaleSet(lbl_1_bss_718, i + 0x14, 0.8 * t, 0.8 * t);
                    }
                }
                HuPrcVSleep();
            }
            for (j = 1; j <= 10; j++) {
                t = 1.0 - ((double)j / 10.0);
                HuSprScaleSet(lbl_1_bss_718, sdWorkInt[3] + 6, t, t);
                HuPrcVSleep();
            }
            goto game_sel;
        }
        dir = 0;
        if ((fn_1_507C(1 << no) & 1) && sel != 0) {
            dir = -1;
        } else if ((fn_1_507C(1 << no) & 2) && sel < cnt2 - 1) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            for (j = 1; j <= 10; j++) {
                t = 1.0 - (0.2 * ((double)j / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + 0x14, t, t);
                t = 0.8 + (0.2 * ((double)j / 10.0));
                HuSprScaleSet(lbl_1_bss_718, sel + dir + 0x14, t, t);
                if (j == 5) {
                    HuWinMesSet(lbl_1_bss_606, 0x190000 + sel + dir + 0x46);
                }
                HuPrcVSleep();
            }
            sel += dir;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    sdWorkInt[6] = sel;
    for (j = 1; j <= 10; j++) {
        t = (double)j / 10.0;
        for (i = 0; i < cnt2; i++) {
            if (sel == i) {
                x = 288.0f - (float)(cnt2 * 100 / 2 - 50) + (float)(i * 100);
                x = x + (288.0f - x) * t;
                y = 270.0f + -2.0f * t;
                HuSprPosSet(lbl_1_bss_718, i + 0x14, x, y);
            } else {
                HuSprScaleSet(lbl_1_bss_718, i + 0x14, 0.8 * (1.0 - t), 0.8 * (1.0 - t));
            }
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0x50E);
    model = lbl_1_bss_58C[no + 3];
    Hu3DModelAttrReset(model, 1);
    Hu3DMotionStartEndSet(model, 61.0f, 600.0f);
    Hu3DMotionTimeSet(model, 361.0f);
    Hu3DModelObjPosGet(model, "cyl61", &sp14);
    while (Hu3DMotionTimeGet(model) < 599.0f) {
        Hu3DModelObjPosGet(model, "cyl61", &sp8);
        z = 1450.0 * -cos((M_PI * (no * 60 + 60)) / 180.0);
        fn_1_4534(&lbl_1_bss_67C[no], 1450.0 * -sin((M_PI * (no * 60 + 60)) / 180.0), sp8.y - sp14.y, z);
        if (Hu3DMotionTimeGet(model) == 540.0f) {
            WipeCreate(2, 6, 0x3C);
            HuAudFadeOut(1000);
        }
        HuPrcVSleep();
    }
    GwSdBattle.gameType = sdWorkInt[3];
    GwSdBattle.stageNo = 0;
    GwPlayerConf[0].type = 1;
    GwPlayerConf[1].type = 0;
    GwSdBattle.stageType1 = -1;
    GwSdBattle.stageType2 = 1;
    GwPlayerConf[1].dif = 1;
    GwSdBattle.machine[0] = GwSdCommon.machine[no];
    GwSdBattle.machine[1] = GwSdCommon.machine[no];
    GwSdBattle.padNo[0] = no;
    GwPlayerConf[0].padNo = no;
    GwSdBattle.padNo[1] = 3;
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    Hu3DModelKill(lbl_1_bss_58C[0]);
    Hu3DModelKill(lbl_1_bss_58C[3]);
    Hu3DModelKill(lbl_1_bss_58C[4]);
    Hu3DModelKill(lbl_1_bss_58A);
    fn_1_4724(&lbl_1_bss_67C[0]);
    fn_1_4724(&lbl_1_bss_67C[1]);
    HuWinKill(win);
    HuSprGrpKill(lbl_1_bss_718);
    HuWinKill(lbl_1_bss_606);
    lbl_1_bss_5B8 = 0.0f;
    Hu3DLayerHookReset(0xD);
    fn_1_1C260();
    while (1) {
        HuPrcVSleep();
    }
cancel_exit:
    HuWinKill(win);
    for (j = 1; j <= 10; j++) {
        t = 1.0 - ((double)j / 10.0);
        for (i = 0; i < 3; i++) {
            if (sdWorkInt[3] == i) {
                HuSprScaleSet(lbl_1_bss_718, i + 6, t, t);
            } else {
                HuSprScaleSet(lbl_1_bss_718, i + 6, 0.8 * t, 0.8 * t);
            }
        }
        HuPrcVSleep();
    }
}

static float lbl_1_data_12EC[10][2] = {
    { -150.0f, -40.0f }, { -75.0f, -40.0f }, { 0.0f, -40.0f }, { 75.0f, -40.0f }, { 150.0f, -40.0f },
    { -150.0f, 40.0f }, { -75.0f, 40.0f }, { 0.0f, 40.0f }, { 75.0f, 40.0f }, { 150.0f, 40.0f },
};
static float lbl_1_data_133C[11][2] = {
    { -175.0f, -40.0f }, { -105.0f, -40.0f }, { -35.0f, -40.0f }, { 35.0f, -40.0f }, { 105.0f, -40.0f }, { 175.0f, -40.0f },
    { -140.0f, 40.0f }, { -70.0f, 40.0f }, { 0.0f, 40.0f }, { 70.0f, 40.0f }, { 140.0f, 40.0f },
};
static float (*lbl_1_data_1394[2])[2] = { lbl_1_data_12EC, lbl_1_data_133C };
// Cursor movement table of the machine character selection: [cell + type * 10][dy * 3 + dx + 4] = cell offset
static s16 lbl_1_data_139C[21][9] = {
    { 0, 0, 0, 0, 0, 1, 0, 5, 6 },
    { 0, 0, 0, -1, 0, 1, 4, 5, 6 },
    { 0, 0, 0, -1, 0, 1, 4, 5, 6 },
    { 0, 0, 0, -1, 0, 1, 4, 5, 6 },
    { 0, 0, 0, -1, 0, 0, 4, 5, 0 },
    { 0, -5, -4, 0, 0, 1, 0, 0, 0 },
    { -6, -5, -4, -1, 0, 1, 0, 0, 0 },
    { -6, -5, -4, -1, 0, 1, 0, 0, 0 },
    { -6, -5, -4, -1, 0, 1, 0, 0, 0 },
    { -6, -5, 0, -1, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 1, 0, 6, 6 },
    { 0, 0, 0, -1, 0, 1, 5, 6, 6 },
    { 0, 0, 0, -1, 0, 1, 5, 6, 6 },
    { 0, 0, 0, -1, 0, 1, 5, 6, 6 },
    { 0, 0, 0, -1, 0, 1, 5, 6, 6 },
    { 0, 0, 0, -1, 0, 0, 5, 5, 0 },
    { -6, -6, -5, 0, 0, 1, 0, 0, 0 },
    { -6, -6, -5, -1, 0, 1, 0, 0, 0 },
    { -6, -6, -5, -1, 0, 1, 0, 0, 0 },
    { -6, -6, -5, -1, 0, 1, 0, 0, 0 },
    { -6, -6, -5, -1, 0, 0, 0, 0, 0 },
};

// Character selection: 3 cursors on a grid of portraits. Returns 0 if cancelled.
// VARS OK: the original keeps the HuPrcChildCreate result in a register (r20) and stores ->property after computing
// nothing else; ours evaluates the right-hand side first, so the registers differ; same variables (j, cur) are used.
static s16 fn_1_12940(s16 mask, s16 *out, void (*cb)(s16 *, s16))
{
    Vec src;
    Vec dst;
    s16 cell[3];
    s16 type;
    s32 sign;
    s16 cnt;
    void (*callback)(s16 *, s16);
    float t;
    s16 win;
    s32 running;
    s16 n;
    s16 i;
    s16 j;
    s16 m;
    s16 b;
    s16 pm;
    s16 dx;
    s16 dy;
    s16 cur;

    callback = cb;
    type = GW_UNLOCKED(GwSdCommon.extCharSelF) ? 1 : 0;
    cnt = type + 10;
    if (type == 0) {
        HuSprAttrSet(lbl_1_bss_714, 0xB, 4);
    }
    HuSprAttrReset(lbl_1_bss_714, 0, 4);
    for (i = 0; i < 3; i++) {
        HuSprAttrSet(lbl_1_bss_714, i + 0xC, 4);
    }
    for (i = 0; i < cnt; i++) {
        HuSprPosSet(lbl_1_bss_714, i + 1, lbl_1_data_1394[type][i][0], lbl_1_data_1394[type][i][1]);
        HuSprAttrReset(lbl_1_bss_714, i + 1, 4);
    }
    for (i = 1; i <= 20; i++) {
        t = (double)i / 20.0;
        HuSprGrpPosSet(lbl_1_bss_714, 288.0 + 640.0 * (1.0 - sin((M_PI * (double)(90.0f * t)) / 180.0)), 210.0f);
        HuPrcVSleep();
    }
    i = n = 0;
    for (; i < 3; i++) {
        if (mask & (1 << i)) {
            lbl_1_bss_5D0[i] = i;
            n++;
        } else {
            lbl_1_bss_5D0[i] = -1;
        }
        cell[i] = i;
        lbl_1_bss_5D6[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_5D0[i] != -1) {
            src.x = (288.0f + lbl_1_data_1394[type][i][0]) - 32.0f;
            src.y = (210.0f + lbl_1_data_1394[type][i][1]) - 32.0f;
            src.z = 500.0f;
            Hu3D2Dto3D(&src, 4, &dst);
            Hu3DModelPosSetV(lbl_1_bss_70E[i], &dst);
            Hu3DAnimAttrSet(lbl_1_bss_708[i], 1);
            Hu3DModelAttrReset(lbl_1_bss_70E[i], 1);
            Hu3DAnmNoSet(lbl_1_bss_708[i], lbl_1_bss_5D0[i]);
        }
    }
    running = 1;
    win = HuWinCreate(-10000.0f, 310.0f, 0x230, 0x28, 0);
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinAttrSet(win, 0x800);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x20004);
select_loop:
    for (j = 0; j < 3; j++) {
        if (lbl_1_bss_5D0[j] == -1) {
            continue;
        }
        pm = 1 << lbl_1_bss_5D0[j];
        if (lbl_1_bss_5D6[j] == -2) {
            continue;
        }
        if (lbl_1_bss_5D6[j] != -1) {
            if (fn_1_4FD0(pm) & 0x200) {
                HuAudFXPlay(3);
                HuPrcChildCreate(fn_1_138D0, 0x3E8, 0x1000, 0, HuPrcCurrentGet())->property = (void *)((j << 8) | lbl_1_bss_5D6[j]);
                Hu3DModelAttrReset(lbl_1_bss_70E[j], 1);
                lbl_1_bss_5D6[j] = -2;
            }
            continue;
        }
        cur = cell[j];
        dx = dy = 0;
        if (fn_1_507C(pm) & 1) {
            dx = -1;
        } else if (fn_1_507C(pm) & 2) {
            dx = 1;
        }
        if (fn_1_507C(pm) & 8) {
            dy = -1;
        } else if (fn_1_507C(pm) & 4) {
            dy = 1;
        }
        if (dx != 0 || dy != 0) {
            i = dy * 3 + dx + 4;
            i = lbl_1_data_139C[cur + type * 10][i];
            for (m = 0; m < 3; m++) {
                if (m == j || lbl_1_bss_5D0[m] == -1 || cur + i != cell[m]) {
                    continue;
                }
                break;
            }
            if (m != 3) {
                if (dy == 0) {
                    for (m = 1; m < 5; m++) {
                        for (b = 0; b < 3; b++) {
                            if (b == j || lbl_1_bss_5D0[b] == -1 || cell[b] != cur + m * dx) {
                                continue;
                            }
                            break;
                        }
                        if (b == 3) {
                            i = dx * m;
                            break;
                        } else if (lbl_1_data_139C[cur + (type * 10 + dx * m)][dx + 4] == 0) {
                            i = 0;
                            break;
                        }
                    }
                } else {
                    i = 0;
                }
            }
            if (i != 0) {
                HuAudFXPlay(0);
                cur += i;
                cell[j] = cur;
                src.x = (288.0f + lbl_1_data_1394[type][cur][0]) - 32.0f;
                src.y = (210.0f + lbl_1_data_1394[type][cur][1]) - 32.0f;
                src.z = 500.0f;
                Hu3D2Dto3D(&src, 4, &dst);
                Hu3DModelPosSetV(lbl_1_bss_70E[j], &dst);
            }
        }
        if (fn_1_4FD0(pm) & 0x100) {
            HuAudFXPlay(1);
            HuPrcChildCreate(fn_1_13688, 0x3E7, 0x1000, 0, HuPrcCurrentGet())->property = (void *)((j << 8) | cur);
            Hu3DModelAttrSet(lbl_1_bss_70E[j], 1);
            lbl_1_bss_5D6[j] = -2;
            continue;
        }
        if (j == sdWorkInt[7] && (fn_1_4FD0(pm) & 0x200)) {
            HuAudFXPlay(3);
            Hu3DModelAttrSet(lbl_1_bss_70E[0], 1);
            Hu3DModelAttrSet(lbl_1_bss_70E[1], 1);
            running = 0;
            break;
        }
    }
    if (running != 0) {
        i = m = 0;
        for (; i < 3; i++) {
            if (lbl_1_bss_5D6[i] >= 0) {
                m++;
            }
        }
        if (m == n) {
            running = 1;
        } else {
            HuPrcVSleep();
            goto select_loop;
        }
    }
    HuWinKill(win);
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_5D0[i] == -1) {
            out[i] = -1;
        } else {
            out[i] = lbl_1_bss_5D6[i];
        }
    }
    i = m = 0;
    for (; i < 3; i++) {
        Hu3DModelAttrSet(lbl_1_bss_70E[i], 1);
    }
    if (callback != 0) {
        callback(out, running);
    }
    for (i = 1; i <= 20; i++) {
        t = (double)i / 20.0;
        if (running != 0) {
            sign = -1;
        } else {
            sign = 1;
        }
        HuSprGrpPosSet(lbl_1_bss_714, 288.0 + (double)sign * (640.0 * (1.0 - cos((M_PI * (double)(90.0f * t)) / 180.0))), 210.0f);
        HuPrcVSleep();
    }
    for (i = 0; i < 15; i++) {
        HuSprAttrSet(lbl_1_bss_714, i, 4);
    }
    return running;
}

// Confirm animation of a character selection cursor
static void fn_1_13688(void)
{
    float t;
    double sc;
    s16 pl;
    s16 j;
    s16 cell;
    s16 type;
    HUPROCESS *proc;
    u32 prop;

    proc = HuPrcCurrentGet();
    prop = (u32)proc->property;
    pl = (prop >> 8) & 0xFF;
    cell = prop & 0xFF;
    type = GW_UNLOCKED(GwSdCommon.extCharSelF) ? 1 : 0;
    HuSprAttrReset(lbl_1_bss_714, pl + 0xC, 4);
    HuSprPosSet(lbl_1_bss_714, pl + 0xC, lbl_1_data_1394[type][cell][0], lbl_1_data_1394[type][cell][1] - 16.0f);
    HuSprBankSet(lbl_1_bss_714, pl + 0xC, lbl_1_bss_5D0[pl]);
    for (j = 1; j <= 10; j++) {
        t = (double)j / 10.0;
        sc = 0.2 * sin((M_PI * (double)(180.0f * t)) / 180.0);
        t = sc + sin((M_PI * (double)(90.0f * t)) / 180.0);
        HuSprScaleSet(lbl_1_bss_714, pl + 0xC, t, t);
        HuPrcVSleep();
    }
    lbl_1_bss_5D6[pl] = cell;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

// Cancel animation of a character selection cursor
static void fn_1_138D0(void)
{
    float t;
    double sc;
    s16 pl;
    s16 j;
    s16 type;
    HUPROCESS *proc;
    u32 prop;
    s16 cell;

    proc = HuPrcCurrentGet();
    prop = (u32)proc->property;
    pl = (prop >> 8) & 0xFF;
    cell = prop & 0xFF;
    type = GW_UNLOCKED(GwSdCommon.extCharSelF) ? 1 : 0;
    HuSprPosSet(lbl_1_bss_714, pl + 0xC, lbl_1_data_1394[type][cell][0], lbl_1_data_1394[type][cell][1] - 16.0f);
    HuSprBankSet(lbl_1_bss_714, pl + 0xC, lbl_1_bss_5D0[pl]);
    for (j = 1; j <= 5; j++) {
        t = (double)j / 5.0;
        sc = 0.2 * sin((M_PI * (double)(180.0f * t)) / 180.0);
        t = cos((M_PI * (double)(90.0f * t)) / 180.0) + sc;
        HuSprScaleSet(lbl_1_bss_714, pl + 0xC, t, t);
        HuPrcVSleep();
    }
    HuSprAttrSet(lbl_1_bss_714, pl + 0xC, 4);
    lbl_1_bss_5D6[pl] = -1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

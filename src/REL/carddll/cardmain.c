#define HU_ORIG_HuAudFXPanning // original passes pan as int (no extsh)
#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "math.h"

#include "REL/carddll.h"

// TODO(shared header): REL/carddll.h -- the following lack declarations there.
// card.c / player.c / camera.c / dice.c / status.c functions used by cardmain.
s32 fn_1_12E04(void);
s32 fn_1_182E0(CARDWORK *work);
s32 fn_1_187FC(CARDWORK *work, s32 arg1);
s32 fn_1_198F4(CARDWORK *work);
s32 fn_1_1AB2C(CARDWORK *work);
s32 fn_1_1B2F0(CARDWORK *work);
s32 fn_1_21028(CARDWORK *work);
s32 fn_1_25624(CARDWORK *work);
s32 fn_1_2930C(CARDWORK *work);
void fn_1_2FEF4(CARDWORK *work);
void fn_1_30910(void);
void fn_1_30B00(CARDWORK *work, s32 arg1);
s32 fn_1_32D70(CARDWORK *work);
s32 fn_1_345B4(CARDWORK *work);
void fn_1_34CC8(CARDWORK *work);
void fn_1_358F8(CARDWORK *work);
void fn_1_3678C(CARDWORK *work);
void fn_1_36828(void);
void fn_1_36A70(HuVecF *arg0);
void fn_1_36B10(s32 arg0);
void fn_1_392B8(void);
s32 fn_1_393C4(CARDWORK *work);
void fn_1_3EAA0(void);
s16 fn_1_3ED3C(s32 arg0, HuVecF arg1);
void fn_1_3F278(s32 arg0, s16 arg1);
void fn_1_3F3D8(s32 arg0, s16 arg1, HuVecF arg2);
void fn_1_3F6B0(s32 arg0, s16 arg1, HuVecF arg2);
void fn_1_3F73C(void);
void fn_1_4FBC8(CARDWORK *work, s32 arg1);
void fn_1_501B4(s32 arg0);
void fn_1_502E0(s32 arg0);
void fn_1_50460(void);
void fn_1_F24C(void);
void fn_1_FA24(void);
s32 fn_1_FB88(CARDWORK *work);

extern s16 lbl_1_bss_468[4];
extern s8 lbl_1_bss_540[][10][3][3];
extern s32 lbl_1_bss_8C4[][10];
extern s16 lbl_1_bss_F9E[2];
extern s32 lbl_1_bss_C3C;
extern u32 lbl_1_data_B0[];

// TODO(shared header): game/gamework.h -- GwCardCommon.pedestalF/starNum/ztarNum are u8 in the original.
#define CARD_TILE(p) (lbl_1_bss_540[(p)->row][(p)->col][(p)->subRow][(p)->subCol])
#define CARD_U8(x) (*(u8 *)&(x))

// unit functions
s32 _prolog(void);
void _epilog(void);
void ObjectSetup(void);
void fn_1_2E8(OMOBJ *obj);
void fn_1_70C(OMOBJ *obj);
void fn_1_934(OMOBJ *obj);
s32 fn_1_AB4(CARDWORK *work);
s32 fn_1_CA4(CARDWORK *work);
void fn_1_41EC(CARDWORK *work);
s32 fn_1_49E4(CARDWORK *work);
s32 fn_1_5248(CARDWORK *work);
void fn_1_5500(CARDWORK *work);
s32 fn_1_5710(CARDWORK *work, s32 arg1, s32 arg2);
void fn_1_5A00(CARDWORK *work);
u16 fn_1_62A4(CARDWORK *work);
u16 fn_1_7098(CARDWORK *work, s32 arg1, s32 arg2, s32 arg3);
void fn_1_7304(void);
void fn_1_77D0(HuVecF *arg0, CARDWORK *work);
void fn_1_7DFC(void);
void fn_1_7E28(void);
void fn_1_7E98(CARDPLAYER *player);
void fn_1_850C(void);
void fn_1_8568(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_8894(void);
void fn_1_8B84(CARDWORK *work);
void fn_1_8C78(void);
s32 fn_1_8D04(s32 arg0, s16 arg1, s16 arg2);
s32 fn_1_8E88(void);

// .bss
s16 lbl_1_bss_0[4];
s32 lbl_1_bss_8[3];
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20[10];
s16 lbl_1_bss_48;
s16 lbl_1_bss_4A;
s32 lbl_1_bss_4C[4];
s16 lbl_1_bss_5C;
u8 lbl_1_bss_5E;
s32 lbl_1_bss_60;
f32 lbl_1_bss_64;
s32 lbl_1_bss_68;
s32 lbl_1_bss_6C;
s16 lbl_1_bss_70;
s16 lbl_1_bss_72;
s32 lbl_1_bss_74[3];
f32 lbl_1_bss_80;
s32 lbl_1_bss_84;
HuVecF lbl_1_bss_88;
s32 lbl_1_bss_94;
s32 lbl_1_bss_98[2];
f32 lbl_1_bss_A0[2];
s16 lbl_1_bss_A8[2];
s32 lbl_1_bss_AC;
s32 lbl_1_bss_B0;
s32 lbl_1_bss_B4;
s32 lbl_1_bss_B8;
f32 lbl_1_bss_BC;
f32 lbl_1_bss_C0;
f32 lbl_1_bss_C4;
f32 lbl_1_bss_C8;
HuVecF lbl_1_bss_CC;
HuVecF lbl_1_bss_D8;
CARDWORK lbl_1_bss_E4;
f32 lbl_1_bss_2BC;
s32 lbl_1_bss_2C4;
HuVecF lbl_1_bss_2C8[4];
s16 lbl_1_bss_2F8[4][2];
s16 lbl_1_bss_308[6];
s32 lbl_1_bss_314;
OMOBJ *lbl_1_bss_318;
OMOBJMAN *lbl_1_bss_31C;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

s32 _prolog(void)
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
    HuVecF shadowPos = { 0.0f, 3000.0f, 500.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, 0.0f };
    HuVecF lightPos = { 0.0f, 8000.0f, 500.0f };
    HuVecF lightDir = { 0.0f, -1.0f, 0.0f };
    GXColor lightColor = { 255, 255, 255, 255 };

    lbl_1_bss_31C = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_31C);
    fn_1_30E08();
    lbl_1_bss_314 = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    Hu3DGLightStaticSet(lbl_1_bss_314, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_314);
    Hu3DShadowCreate(60.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    fn_1_8C78();
    lbl_1_bss_318 = omAddObjEx(lbl_1_bss_31C, 0, 0x7A, 0, -1, fn_1_2E8);
    lbl_1_bss_318->work[0] = 100;
    lbl_1_bss_5E = 128;
    fn_1_850C();
    Hu3DModelAttrSet(lbl_1_bss_5C, 1);
    HuWinInit(1);
    fn_1_501B4(0);
    lbl_1_bss_60 = 0;
}

void fn_1_2E8(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_E4.player[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_E4.player[i].unk54 = -1;
        lbl_1_bss_E4.player[i].unk56 = -1;
        lbl_1_bss_E4.player[i].unk58 = -1;
        lbl_1_bss_0[i] = -1;
    }
    lbl_1_bss_E4.g.boardEnd = GwCardCommon.boardSize + 7;
    lbl_1_bss_E4.player[0].pedestal = CARD_U8(GwCardCommon.pedestalF[0]);
    lbl_1_bss_E4.player[1].pedestal = CARD_U8(GwCardCommon.pedestalF[1]);
    lbl_1_bss_E4.player[2].pedestal = CARD_U8(GwCardCommon.pedestalF[2]);
    lbl_1_bss_E4.player[3].pedestal = CARD_U8(GwCardCommon.pedestalF[3]);
    fn_1_8EC8(&lbl_1_bss_E4);
    fn_1_392B8();
    fn_1_7304();
    for (i = 0; i < 6; i++) {
        lbl_1_bss_308[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_308[i], 1);
        Hu3DModelPosSet(lbl_1_bss_308[i], -50.0f, -10.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_308[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_308[i], 1);
    }
    Hu3DModelShadowMapSet(lbl_1_bss_308[0]);
    lbl_1_bss_C8 = 0.0f;
    lbl_1_bss_C4 = 0.0f;
    lbl_1_bss_C0 = 0.0f;
    lbl_1_bss_BC = 0.0f;
    lbl_1_bss_B8 = 0;
    lbl_1_bss_B4 = 0;
    lbl_1_bss_AC = 0;
    lbl_1_bss_A8[0] = lbl_1_bss_A8[1] = -1;
    lbl_1_bss_A0[0] = lbl_1_bss_A0[1] = 0.0f;
    lbl_1_bss_98[0] = lbl_1_bss_98[1] = -1;
    lbl_1_bss_94 = 0;
    lbl_1_bss_6C = -1;
    lbl_1_bss_E4.g.curPlayer = 0;
    lbl_1_bss_E4.g.unk188 = 200;
    lbl_1_bss_E4.g.unk18C = 300;
    lbl_1_bss_E4.g.unk190 = 0;
    lbl_1_bss_E4.g.cameraMode = 2;
    lbl_1_bss_E4.g.unk1D4 = 0;
    WipeColorSet(255, 255, 255);
    WipeCreate(1, 0, 60);
    obj->objFunc = fn_1_70C;
    fn_1_FA24();
    fn_1_2FEF4(&lbl_1_bss_E4);
    fn_1_30B00(&lbl_1_bss_E4, 0);
    fn_1_3EAA0();
}

void fn_1_70C(OMOBJ *obj)
{
    s32 i;

    if (omSysExitReq != 0) {
        WipeCreate(2, 0, 60);
        obj->objFunc = fn_1_934;
    }
    switch (obj->work[0]) {
        case 100:
            if (lbl_1_bss_14 == -1) {
                lbl_1_bss_14 = HuAudBGMPlay(0x27);
            }
            if (WipeCheckEnd() == 0) {
                obj->work[0]++;
            }
            break;
        case 101:
            if (fn_1_FB88(&lbl_1_bss_E4) != 0) {
                obj->work[0]++;
            }
            break;
        case 102:
            if ((lbl_1_bss_68 = fn_1_AB4(&lbl_1_bss_E4)) != 0) {
                if (lbl_1_bss_68 == -1) {
                    obj->work[0] = 104;
                } else {
                    obj->work[0]++;
                }
            }
            break;
        case 103:
            if (fn_1_12E04() != 0) {
                obj->work[0]++;
                for (i = 0; i < 4; i++) {
                    CARD_U8(GwCardCommon.starNum[i]) = (u8)(lbl_1_bss_E4.player[i].unk44 + lbl_1_bss_E4.player[i].unk48 * 2);
                    CARD_U8(GwCardCommon.ztarNum[i]) = (u8)lbl_1_bss_E4.player[i].unk4C;
                }
                lbl_1_bss_60 = 1;
            }
            break;
        case 104:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 60);
            obj->objFunc = fn_1_934;
            break;
    }
    fn_1_3F73C();
}

void fn_1_934(OMOBJ *obj)
{
    s32 i;

    if (lbl_1_bss_20[0] == 0 && lbl_1_bss_60 != 0) {
        HuAudFXFadeOut(lbl_1_bss_20[9], 1000);
    }
    lbl_1_bss_20[0]++;
    if (WipeCheckEnd() == 0) {
        if (lbl_1_bss_20[0] > 100) {
            HuAudAllStop();
        } else {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_0[i] != -1) {
                Hu3DLLightKill(lbl_1_bss_468[i], lbl_1_bss_0[i]);
            }
        }
        fn_1_34CC8(&lbl_1_bss_E4);
        fn_1_3678C(&lbl_1_bss_E4);
        Hu3DModelKill(lbl_1_bss_5C);
        fn_1_F24C();
        Hu3DModelAllKill();
        fn_1_30910();
        Hu3DLightAllKill();
        HuDataDirClose(0x110000);
        if (lbl_1_bss_60 != 0) {
            omOvlGotoEx(DLL_rescarddll, 1, 0, 0);
            return;
        }
        omOvlReturnEx(1, 1);
    }
}

s32 fn_1_AB4(CARDWORK *work)
{
    s32 ret = 0;
    CARDPLAYER *p;

    switch (work->g.unk188) {
        case 200:
            fn_1_CA4(work);
            break;
        case 201:
            if (fn_1_2930C(work) != 0) {
                if (work->g.unk1D0 == 0) {
                    ret = 1;
                } else {
                    work->g.unk188 = 200;
                }
            }
            break;
        case 202:
            if ((lbl_1_bss_68 = fn_1_187FC(work, lbl_1_bss_6C)) != 0) {
                if (lbl_1_bss_68 != -1) {
                    work->g.unk188 = 200;
                    lbl_1_bss_6C = -1;
                    espDrawNoSet(lbl_1_bss_F9E[0], 0);
                    espDrawNoSet(lbl_1_bss_F9E[1], 0);
                } else {
                    ret = -1;
                }
            }
            break;
        case 203:
            if (fn_1_1B2F0(work) != 0) {
                work->g.unk188 = 200;
                work->g.unk18C = 300;
                work->g.cameraMode = 2;
            }
            break;
        case 204:
            if (fn_1_198F4(work) != 0) {
                work->g.unk188 = 200;
            }
            break;
        case 205:
            if (fn_1_1AB2C(work) != 0) {
                work->g.unk188 = 200;
            }
            break;
        case 206:
            if (fn_1_32D70(work) != 0) {
                p = &work->player[work->g.idx[work->g.curPlayer]];
                if ((p->flags & 0x1000) == 0) {
                    fn_1_4FBC8(work, 0x3B);
                }
                work->g.unk188 = 200;
            }
            break;
    }
    fn_1_8894();
    fn_1_8B84(work);
    fn_1_358F8(work);
    return ret;
}

// .data
char lbl_1_data_1C[] = "s_mario";
char lbl_1_data_24[] = "s_luiji";
char lbl_1_data_2C[] = "s_peach";

#define CUR(work) ((work)->g.idx[(work)->g.curPlayer])

// NONMATCHING: logic complete, but CW register allocation differs (the original keeps dead call results
// in volatile registers, e.g. `mr r4, r3` after HuAudFXPlay, which shifts the scratch registers of the whole function)
s32 fn_1_CA4(CARDWORK *work)
{
    s32 ret = 0;
    CARDPLAYER *p = &work->player[CUR(work)];
    HuVecF pos;
    HuVecF dir;
    s32 j;

    fn_1_5A00(work);
    switch (work->g.unk18C) {
        case 300:
            if (fn_1_30FA4(work->g.cameraMode, work) != 0) {
                if (work->g.cameraMode == 2) {
                    lbl_1_bss_B0 = fn_1_5710(work, work->g.curPlayer, 0);
                    if (lbl_1_bss_B0 != 0 && p->unk0 == 0) {
                        fn_1_9DA8(&lbl_1_bss_88, work);
                        lbl_1_bss_84 = lbl_1_bss_B0;
                        lbl_1_bss_80 = 1.0f;
                        lbl_1_bss_74[0] = work->g.unk1B0;
                        if (lbl_1_bss_B0 >= 2) {
                            lbl_1_bss_74[1] = work->g.unk1B4;
                            if (lbl_1_bss_B0 >= 3) {
                                lbl_1_bss_74[2] = work->g.unk1B8;
                            }
                        }
                        p->flags |= 0x100;
                    }
                    if (p->flags & 0x80) {
                        s16 model;
                        work->g.unk18C = 312;
                        fn_1_9DA8(&pos, work);
                        pos.x += -50.0f;
                        pos.y += 150.0f;
                        {
                        HuVecF v = { 5.0f, 5.0f, 5.0f };
                        PSVECSubtract(&Hu3DCamera->pos, &Hu3DCamera->target, &dir);
                        PSVECNormalize(&dir, &dir);
                        PSVECScale(&dir, &dir, 100.0f);
                        PSVECAdd(&dir, &pos, &pos);
                        model = fn_1_3ED3C(1, pos);
                        fn_1_3F6B0(1, model, v);
                        }
                        work->g.unk1A4 = 0;
                    } else {
                        work->g.unk18C = 301;
                    }
                } else if (work->g.cameraMode == 3) {
                    work->g.unk18C = 303;
                }
            }
            break;
        case 301:
            if (lbl_1_bss_B4 == 0) {
                if (fn_1_182E0(work) != 0) {
                    lbl_1_bss_B4 = 1;
                    work->g.unk18C = 308;
                    lbl_1_bss_B8 = 0;
                }
            } else {
                work->g.unk18C = 308;
            }
            break;
        case 302:
            if (fn_1_393C4(work) != 0) {
                lbl_1_bss_2C4 = 0;
                lbl_1_bss_2BC = 0.0f;
                work->g.unk18C = 300;
                work->g.cameraMode = 3;
                work->g.unk1A0 = 1;
                p->flags &= ~0x400;
                fn_1_30B00(work, 1);
                lbl_1_bss_B8 = 0;
                lbl_1_bss_48 = 0;
            }
            break;
        case 303:
            fn_1_9DA8(&lbl_1_bss_D8, work);
            if (p->unk0 != 0) {
                lbl_1_bss_BC = 300.0f;
                work->g.unk184 -= 1;
                work->g.unk18C = 305;
                p->unk0 = 0;
            } else {
                if (GwPlayerConf[CUR(work)].type == 0) {
                    fn_1_502E0(0x11);
                }
                if (HuPadBtnDown[CUR(work)] & 0x800) {
                    fn_1_50460();
                    work->g.unk188 = 205;
                    fn_1_7E28();
                    fn_1_30B00(work, -1);
                    p->flags |= 0x40;
                    HuAudFXPlay(0x3FB);
                    HuAudSStreamVolSet(0, 0x60, 0x1F4);
                    break;
                } else if (HuPadBtnDown[CUR(work)] & 0x20) {
                    fn_1_50460();
                    work->g.unk188 = 204;
                    fn_1_7E28();
                    fn_1_30B00(work, -1);
                    p->flags |= 0x40;
                    HuAudFXPlay(0x3FB);
                    HuAudSStreamVolSet(0, 0x60, 0x1F4);
                    break;
                } else {
                    if (p->flags & 0x40) {
                        fn_1_30B00(work, 1);
                        p->flags &= ~0x40;
                    }
                    fn_1_7E98(p);
                    fn_1_77D0(&lbl_1_bss_D8, work);
                    if ((CARD_TILE(p) & 1) && (HuPadDStkRep[CUR(work)] & 8)) {
                        if (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != 0.0f)) {
                            if (p->angle != 180.0f) {
                                HuAudFXPlay(0);
                            }
                            p->angle = 180.0f;
                        }
                    } else if ((CARD_TILE(p) & 2) && (HuPadDStkRep[CUR(work)] & 4)) {
                        if (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != 180.0f)) {
                            if (p->angle != 0.0f) {
                                HuAudFXPlay(0);
                            }
                            p->angle = 0.0f;
                        }
                    } else if ((CARD_TILE(p) & 4) && (HuPadDStkRep[CUR(work)] & 1)) {
                        if (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != 90.0f)) {
                            if (p->angle != -90.0f) {
                                HuAudFXPlay(0);
                            }
                            p->angle = -90.0f;
                        }
                    } else if ((CARD_TILE(p) & 8) && (HuPadDStkRep[CUR(work)] & 2)
                        && (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != -90.0f))) {
                        if (p->angle != 90.0f) {
                            HuAudFXPlay(0);
                        }
                        p->angle = 90.0f;
                    }
                    Hu3DModelRotSet(lbl_1_bss_468[CUR(work)], 0.0f, p->angle, 0.0f);
                    if (HuPadBtnDown[CUR(work)] & 0x100) {
                        fn_1_50460();
                        work->g.unk184 -= 1;
                        fn_1_41EC(work);
                        p->unk1C = p->angle;
                        work->g.unk1A0 = 0;
                        fn_1_7E28();
                    }
                }
            }
            lbl_1_bss_CC.x = lbl_1_bss_D8.x;
            lbl_1_bss_CC.z = lbl_1_bss_D8.z;
            break;
        case 304:
            fn_1_9DA8(&lbl_1_bss_D8, work);
            if (p->angle == 180.0f) {
                if (CARD_TILE(p) == 3) {
                    p->angle = 180.0f;
                    p->unk1C = 180.0f;
                } else if (CARD_TILE(p) == 6) {
                    p->angle = -90.0f;
                    p->unk1C = -90.0f;
                } else if (CARD_TILE(p) == 0xA) {
                    p->angle = 90.0f;
                    p->unk1C = 90.0f;
                } else {
                    work->g.unk18C = 303;
                }
            } else if (p->angle == 0.0f) {
                if (CARD_TILE(p) == 3) {
                    p->angle = 0.0f;
                    p->unk1C = 0.0f;
                } else if (CARD_TILE(p) == 5) {
                    p->angle = -90.0f;
                    p->unk1C = -90.0f;
                } else if (CARD_TILE(p) == 9) {
                    p->angle = 90.0f;
                    p->unk1C = 90.0f;
                } else {
                    work->g.unk18C = 303;
                }
            } else if (p->angle == -90.0f) {
                if (CARD_TILE(p) == 0xC) {
                    p->angle = -90.0f;
                    p->unk1C = -90.0f;
                } else if (CARD_TILE(p) == 9) {
                    p->angle = 180.0f;
                    p->unk1C = 180.0f;
                } else if (CARD_TILE(p) == 0xA) {
                    p->angle = 0.0f;
                    p->unk1C = 0.0f;
                } else {
                    work->g.unk18C = 303;
                }
            } else if (p->angle == 90.0f) {
                if (CARD_TILE(p) == 0xC) {
                    p->angle = 90.0f;
                    p->unk1C = 90.0f;
                } else if (CARD_TILE(p) == 5) {
                    p->angle = 180.0f;
                    p->unk1C = 180.0f;
                } else if (CARD_TILE(p) == 6) {
                    p->angle = 0.0f;
                    p->unk1C = 0.0f;
                } else {
                    work->g.unk18C = 303;
                }
            }
            if (work->g.unk18C != 303) {
                work->g.unk184 -= 1;
                fn_1_41EC(work);
            }
            lbl_1_bss_CC.x = lbl_1_bss_D8.x;
            lbl_1_bss_CC.z = lbl_1_bss_D8.z;
            break;
        case 305:
            if (lbl_1_bss_8C4[p->row][p->col] & 0x10) {
                work->g.unk18C = 306;
            } else {
                work->g.unk188 = 201;
            }
            break;
        case 306: {
            s16 model;
            s32 i;
            f32 yoff;
            f32 yoff2;
            if (lbl_1_bss_4A == 0) {
                lbl_1_bss_20[0] = lbl_1_bss_48 == 0 ? 0x3EF : 0x3F0;
                fn_1_8D04(lbl_1_bss_20[0], lbl_1_bss_468[CUR(work)], 1);
                lbl_1_bss_20[0] = 0;
                lbl_1_bss_48 ^= 1;
                lbl_1_bss_4A = 1;
            }
            fn_1_30B00(work, 1);
            pos = lbl_1_bss_CC;
            pos.x = pos.x + 100.0f;
            fn_1_31788(&pos);
            if (lbl_1_bss_C8 <= lbl_1_bss_BC) {
                pos.x = lbl_1_bss_D8.x;
                pos.y = lbl_1_bss_D8.y;
                pos.z = lbl_1_bss_D8.z;
                if (p->angle == 180.0f) {
                    pos.z -= lbl_1_bss_C8;
                    Hu3DModelRotSet(lbl_1_bss_468[CUR(work)], lbl_1_bss_C0, p->angle, 0.0f);
                } else if (p->angle == 0.0f) {
                    pos.z += lbl_1_bss_C8;
                    Hu3DModelRotSet(lbl_1_bss_468[CUR(work)], lbl_1_bss_C0, p->angle, 0.0f);
                } else if (p->angle == -90.0f) {
                    pos.x -= lbl_1_bss_C8;
                    Hu3DModelRotSet(lbl_1_bss_468[CUR(work)], 0.0f, p->angle, lbl_1_bss_C0);
                } else if (p->angle == 90.0f) {
                    pos.x += lbl_1_bss_C8;
                    Hu3DModelRotSet(lbl_1_bss_468[CUR(work)], 0.0f, p->angle, lbl_1_bss_C0);
                }
                fn_1_5248(work);
                if ((lbl_1_bss_B0 = fn_1_5710(work, work->g.curPlayer, 0)) == 0) {
                    if (lbl_1_bss_C8 < lbl_1_bss_BC * 0.5f) {
                        if (lbl_1_bss_94 != 0) {
                            yoff = 15.0f;
                        } else {
                            yoff = 10.0f;
                        }
                        lbl_1_bss_C4 += yoff;
                        if (p->angle == 90.0f) {
                            lbl_1_bss_C0 += 2.0f;
                        } else {
                            lbl_1_bss_C0 -= 2.0f;
                        }
                    } else if (lbl_1_bss_C8 > lbl_1_bss_BC * 0.5f) {
                        if (lbl_1_bss_94 != 0) {
                            yoff2 = 15.0f;
                        } else {
                            yoff2 = 10.0f;
                        }
                        lbl_1_bss_C4 -= yoff2;
                        if (p->angle == 90.0f) {
                            lbl_1_bss_C0 -= 2.0f;
                        } else {
                            lbl_1_bss_C0 += 2.0f;
                        }
                    }
                    pos.y += lbl_1_bss_C4;
                } else {
                    if (lbl_1_bss_C8 < lbl_1_bss_BC * 0.5f) {
                        lbl_1_bss_C4 += 15.0f;
                        if (p->angle == 90.0f) {
                            lbl_1_bss_C0 += 2.0f;
                        } else {
                            lbl_1_bss_C0 -= 2.0f;
                        }
                    } else if (lbl_1_bss_C8 > lbl_1_bss_BC * 0.5f) {
                        lbl_1_bss_C4 -= 15.0f;
                        if (p->angle == 90.0f) {
                            lbl_1_bss_C0 -= 2.0f;
                        } else {
                            lbl_1_bss_C0 += 2.0f;
                        }
                        if (lbl_1_bss_A0[1] == 0.0f) {
                            s16 *mp = &lbl_1_bss_468[CUR(work)];
                            fn_1_8D04(0x3F4, *mp, 1);
                        }
                        for (i = 0; i < lbl_1_bss_B0; i++) {
                            if (Hu3DData[lbl_1_bss_468[(&work->g.unk1B0)[i]]].scale.y != 0.0f) {
                                model = lbl_1_bss_468[(&work->g.unk1B0)[i]];
                                lbl_1_bss_98[1] = (&work->g.unk1B0)[i];
                                break;
                            }
                        }
                        lbl_1_bss_A0[1] = lbl_1_bss_A0[1] + 0.1f;
                        if (lbl_1_bss_A0[1] > 1.0f) {
                            lbl_1_bss_A0[1] = 1.0f;
                        }
                        Hu3DModelScaleSet(model, 1.0f, 1.0f - lbl_1_bss_A0[1], 1.0f);
                        lbl_1_bss_A8[1] = model;
                        if (work->player[lbl_1_bss_98[1]].flags & 4) {
                            HuVecF v = { 1.0f, 1.0f, 1.0f };
                            v.y = v.y - lbl_1_bss_A0[1];
                            fn_1_3F6B0(4, work->player[lbl_1_bss_98[1]].unk56, v);
                        }
                        if (work->player[lbl_1_bss_98[1]].unk58 != -1) {
                            Hu3DModelScaleSet(work->player[lbl_1_bss_98[1]].unk58, 1.0f, 1.0f - lbl_1_bss_A0[1], 1.0f);
                        }
                        work->player[lbl_1_bss_98[1]].flags |= 0x200;
                    }
                    pos.y += lbl_1_bss_C4;
                }
                Hu3DModelPosSet(lbl_1_bss_468[CUR(work)], -50.0f + pos.x, pos.y, pos.z);
                lbl_1_bss_C8 += lbl_1_bss_BC / 20.0f;
                if (lbl_1_bss_0[CUR(work)] != -1) {
                    Hu3DLLightPosSet(lbl_1_bss_468[CUR(work)], lbl_1_bss_0[CUR(work)], -50.0f + pos.x, 80.0f + pos.y, 100.0f + pos.z, 0.0f, 0.0f, -1.0f);
                }
                lbl_1_bss_CC.x = pos.x;
                lbl_1_bss_CC.z = pos.z;
                if (p->flags & 2) {
                    pos.x = pos.x + -50.0f;
                    fn_1_3F3D8(3, p->unk56, pos);
                } else if (p->flags & 4) {
                    pos.x = pos.x + -50.0f;
                    fn_1_3F3D8(4, p->unk56, pos);
                }
            } else {
                lbl_1_bss_20[0] = p->pedestal == 0 ? 0x3F1 : (p->pedestal == 1 ? 0x3F1 : 0x3F1);
                fn_1_8D04(lbl_1_bss_20[0], lbl_1_bss_468[CUR(work)], 1);
                lbl_1_bss_20[0] = 0;
                lbl_1_bss_4A = 0;
                if (work->g.unk184 == 0) {
                    if (lbl_1_bss_A8[1] != -1) {
                        work->g.unk18C = 311;
                        work->g.unk1A4 = 0;
                    } else {
                        work->g.unk18C = 307;
                    }
                } else {
                    work->g.unk18C = 304;
                    if (lbl_1_bss_A8[1] != -1) {
                        lbl_1_bss_A8[0] = lbl_1_bss_A8[1];
                        lbl_1_bss_A8[1] = -1;
                        lbl_1_bss_A0[0] = lbl_1_bss_A0[1];
                        lbl_1_bss_A0[1] = 0.0f;
                        lbl_1_bss_98[0] = lbl_1_bss_98[1];
                        lbl_1_bss_98[1] = -1;
                        lbl_1_bss_AC = 1;
                    }
                    lbl_1_bss_94 = 0;
                }
                lbl_1_bss_C8 = 0.0f;
                lbl_1_bss_C4 = 0.0f;
                lbl_1_bss_C0 = 0.0f;
                Hu3DModelRotSet(lbl_1_bss_468[CUR(work)], lbl_1_bss_C0, p->angle, 0.0f);
            }
            if (work->g.unk18C == 306 && GwPlayerConf[CUR(work)].type != 0) {
                for (i = 0; i < 4; i++) {
                    if (GwPlayerConf[i].type == 0 && (HuPadBtnDown[i] & 0x1000)) {
                        lbl_1_bss_6C = i;
                        work->g.unk188 = 202;
                        espDrawNoSet(lbl_1_bss_F9E[0], 0x40);
                        espDrawNoSet(lbl_1_bss_F9E[1], 0x40);
                        HuAudFXPlay(0x3FA);
                        HuAudSStreamVolSet(0, 0x60, 0x1F4);
                        break;
                    }
                }
            }
            break;
        }
        case 307:
            if ((p->flags & 0x1000) == 0) {
                work->g.unk18C = 300;
                work->g.cameraMode = 2;
                work->g.curPlayer += 1;
                if (work->g.curPlayer == 4) {
                    work->g.curPlayer = 0;
                }
            } else {
                work->g.unk18C = 310;
            }
            if (p->flags & 2) {
                fn_1_3F278(3, p->unk56);
                p->unk56 = -1;
            } else if ((p->flags & 4) && work->g.unk1D4 != 0x14) {
                fn_1_3F278(4, p->unk56);
                p->unk56 = -1;
            }
            p->flags &= 0xFFC0;
            if (work->g.unk1D4 == 0x14) {
                p->flags |= 4;
                work->g.unk1D4 = -1;
            }
            lbl_1_bss_B4 = 0;
            fn_1_30B00(work, -1);
            break;
        case 308:
            if ((p->flags & 0x8000) == 0 && work->g.unk1D0 == 1 && p->unk30 == 4) {
                fn_1_36828();
                pos = (HuVecF) { 288.0f, 240.0f, 1500.0f };
                lbl_1_bss_64 = 400.0f;
                pos.y = pos.y - lbl_1_bss_64;
                fn_1_36A70(&pos);
                work->g.unk18C = 309;
            } else {
                if (lbl_1_bss_B4 == 1) {
                    if (p->flags & 4) {
                        fn_1_4FBC8(work, 0x25);
                    }
                    lbl_1_bss_B4 = -1;
                }
                work->g.unk18C = 302;
            }
            break;
        case 309:
            lbl_1_bss_64 -= 10.0f;
            if (lbl_1_bss_64 < 0.0f) {
                lbl_1_bss_64 = 0.0f;
            }
            pos = (HuVecF) { 288.0f, 240.0f, 1500.0f };
            pos.y = pos.y - lbl_1_bss_64;
            fn_1_36A70(&pos);
            if (lbl_1_bss_64 == 240.0f) {
                HuAudFXPlay(0x42A);
            }
            if (lbl_1_bss_64 <= 6.0f) {
                fn_1_36B10(1);
            }
            if (lbl_1_bss_64 == 0.0f) {
                fn_1_4FBC8(work, 0x34);
                work->g.unk188 = 206;
                work->g.unk18C = 308;
            }
            break;
        case 310: {
            s32 i;
            if ((i = fn_1_345B4(work)) != 0) {
                work->g.unk18C = 300;
                work->g.cameraMode = 2;
                if (i == 1) {
                    fn_1_4FBC8(work, 0x3B);
                    work->g.curPlayer += 1;
                    if (work->g.curPlayer == 4) {
                        work->g.curPlayer = 0;
                    }
                }
            }
            break;
        }
        case 311:
            fn_1_9DA8(&pos, work);
            if (work->g.unk1A4 == 0) {
                if (lbl_1_bss_B0 == 1) {
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[105], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[work->g.unk1B0].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    Hu3DModelScaleSet(lbl_1_bss_72, 1.0f, 0.0f, 1.0f);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B0].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DModelShadowSet(lbl_1_bss_72);
                    lbl_1_bss_A0[0] = 0.0f;
                    work->g.unk1A4 = 1;
                } else if (lbl_1_bss_B0 == 2) {
                    lbl_1_bss_72 = work->player[work->g.unk1B0].unk54;
                    lbl_1_bss_70 = work->g.unk1B0;
                    if (lbl_1_bss_72 == -1) {
                        lbl_1_bss_72 = work->player[work->g.unk1B4].unk54;
                        lbl_1_bss_70 = work->g.unk1B4;
                    }
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        work->player[lbl_1_bss_70].unk54 = -1;
                        for (j = 0; j < 4; j++) {
                            if ((s16)lbl_1_bss_72 == work->player[j].unk54) {
                                work->player[j].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[106], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[work->g.unk1B0].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    work->player[work->g.unk1B4].unk54 = lbl_1_bss_72;
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B0].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B4].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_24);
                    Hu3DModelShadowSet(lbl_1_bss_72);
                } else if (lbl_1_bss_B0 == 3) {
                    lbl_1_bss_72 = work->player[work->g.unk1B0].unk54;
                    lbl_1_bss_70 = work->g.unk1B0;
                    if (lbl_1_bss_72 == -1) {
                        lbl_1_bss_72 = work->player[work->g.unk1B4].unk54;
                        lbl_1_bss_70 = work->g.unk1B4;
                        if (lbl_1_bss_72 == -1) {
                            lbl_1_bss_72 = work->player[work->g.unk1B8].unk54;
                            lbl_1_bss_70 = work->g.unk1B8;
                        }
                    }
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        work->player[lbl_1_bss_70].unk54 = -1;
                        for (j = 0; j < 4; j++) {
                            if ((s16)lbl_1_bss_72 == work->player[j].unk54) {
                                work->player[j].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[107], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[work->g.unk1B0].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    work->player[work->g.unk1B4].unk54 = lbl_1_bss_72;
                    work->player[work->g.unk1B8].unk54 = lbl_1_bss_72;
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B0].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B4].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_24);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B8].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_2C);
                    Hu3DModelShadowSet(lbl_1_bss_72);
                }
                if (lbl_1_bss_B0 != 1) {
                    lbl_1_bss_AC = 0;
                    lbl_1_bss_A8[0] = lbl_1_bss_A8[1] = -1;
                    lbl_1_bss_A0[0] = lbl_1_bss_A0[1] = 0.0f;
                    lbl_1_bss_94 = 0;
                    work->player[work->g.unk1B0].flags |= 0x80;
                    work->g.unk18C = 307;
                }
            } else {
                lbl_1_bss_A0[0] += 0.1f;
                if (lbl_1_bss_A0[0] > 1.0f) {
                    lbl_1_bss_A0[0] = 1.0f;
                }
                lbl_1_bss_72 = work->player[work->g.unk1B0].unk54;
                Hu3DModelScaleSet(lbl_1_bss_72, 1.0f, lbl_1_bss_A0[0], 1.0f);
                if (lbl_1_bss_A0[0] == 1.0f) {
                    lbl_1_bss_AC = 0;
                    lbl_1_bss_A8[0] = lbl_1_bss_A8[1] = -1;
                    lbl_1_bss_A0[0] = lbl_1_bss_A0[1] = 0.0f;
                    lbl_1_bss_94 = 0;
                    work->player[work->g.unk1B0].flags |= 0x80;
                    work->g.unk18C = 307;
                }
            }
            break;
        case 312: {
            s32 i;
            s16 mdl;
            fn_1_9DA8(&pos, work);
            work->g.unk1A4 += 1;
            if (work->g.unk1A4 == 10) {
                for (i = 0; i < lbl_1_bss_B0; i++) {
                    if (Hu3DData[lbl_1_bss_468[(&work->g.unk1B0)[i]]].scale.y != 0.0f) {
                        mdl = lbl_1_bss_468[(&work->g.unk1B0)[i]];
                        work->player[(&work->g.unk1B0)[i]].flags |= 0x200;
                        if (work->player[(&work->g.unk1B0)[i]].flags & 4) {
                            HuVecF v = { 1.0f, 0.0f, 1.0f };
                            fn_1_3F6B0(4, work->player[(&work->g.unk1B0)[i]].unk56, v);
                        }
                        break;
                    }
                }
                Hu3DModelScaleSet(mdl, 1.0f, 0.0f, 1.0f);
                if (lbl_1_bss_B0 == 1) {
                    lbl_1_bss_72 = p->unk54;
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        p->unk54 = -1;
                        for (j = 0; j < 4; j++) {
                            if ((s16)lbl_1_bss_72 == work->player[j].unk54) {
                                work->player[j].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[105], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[work->g.unk1B0].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B0].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DModelShadowSet(lbl_1_bss_72);
                } else if (lbl_1_bss_B0 == 2) {
                    lbl_1_bss_72 = p->unk54;
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        p->unk54 = -1;
                        for (j = 0; j < 4; j++) {
                            if ((s16)lbl_1_bss_72 == work->player[j].unk54) {
                                work->player[j].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[106], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[work->g.unk1B0].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    work->player[work->g.unk1B4].unk54 = lbl_1_bss_72;
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B0].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B4].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_24);
                    Hu3DModelShadowSet(lbl_1_bss_72);
                } else if (lbl_1_bss_B0 == 3) {
                    lbl_1_bss_72 = p->unk54;
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        p->unk54 = -1;
                        for (j = 0; j < 4; j++) {
                            if ((s16)lbl_1_bss_72 == work->player[j].unk54) {
                                work->player[j].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[107], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[work->g.unk1B0].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    work->player[work->g.unk1B4].unk54 = lbl_1_bss_72;
                    work->player[work->g.unk1B8].unk54 = lbl_1_bss_72;
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B0].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B4].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_24);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[work->g.unk1B8].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_2C);
                    Hu3DModelShadowSet(lbl_1_bss_72);
                }
            }
            if (work->g.unk1A4 >= 20) {
                lbl_1_bss_A0[0] += 0.1f;
                if (lbl_1_bss_A0[0] > 1.0f) {
                    lbl_1_bss_A0[0] = 1.0f;
                }
                Hu3DModelScaleSet(lbl_1_bss_468[CUR(work)], 1.0f, lbl_1_bss_A0[0], 1.0f);
                if (p->flags & 4) {
                    HuVecF v = { 1.0f, 1.0f, 1.0f };
                    v.y = lbl_1_bss_A0[0];
                    fn_1_3F6B0(4, p->unk56, v);
                }
                if (lbl_1_bss_A0[0] == 1.0f) {
                    p->flags &= ~0x200;
                    lbl_1_bss_A0[0] = 0.0f;
                    p->flags &= ~0x80;
                    work->g.unk18C = 301;
                }
            }
            break;
        }
    }
    return ret;
}

void fn_1_41EC(CARDWORK *work)
{
    CARDPLAYER *p = &work->player[work->g.idx[work->g.curPlayer]];

    if (p->angle == 180.0f) {
        if (lbl_1_bss_8C4[p->row][p->col] & 0x40) {
            if (lbl_1_bss_8C4[p->row - 1][p->col] & 0x40) {
                p->row = p->row - 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 300.0f;
            } else {
                p->row = p->row - 1;
                p->subRow = 2;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 201.5625f;
            }
        } else {
            p->subRow = p->subRow - 1;
            if (p->subRow >= 0) {
                work->g.unk18C = 306;
                lbl_1_bss_BC = 98.4375f;
            } else if (lbl_1_bss_8C4[p->row - 1][p->col] & 0x40) {
                p->row = p->row - 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 201.5625f;
            } else {
                p->row = p->row - 1;
                p->subRow = 2;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 103.125f;
            }
        }
    } else if (p->angle == 0.0f) {
        if (lbl_1_bss_8C4[p->row][p->col] & 0x40) {
            if (lbl_1_bss_8C4[p->row + 1][p->col] & 0x40) {
                p->row = p->row + 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 300.0f;
            } else {
                p->row = p->row + 1;
                p->subRow = 0;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 201.5625f;
            }
        } else {
            p->subRow = p->subRow + 1;
            if (p->subRow <= 2) {
                work->g.unk18C = 306;
                lbl_1_bss_BC = 98.4375f;
            } else if (lbl_1_bss_8C4[p->row + 1][p->col] & 0x40) {
                p->row = p->row + 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 201.5625f;
            } else {
                p->row = p->row + 1;
                p->subRow = 0;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 103.125f;
            }
        }
    } else if (p->angle == -90.0f) {
        if (lbl_1_bss_8C4[p->row][p->col] & 0x40) {
            if (lbl_1_bss_8C4[p->row][p->col - 1] & 0x40) {
                p->col = p->col - 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 300.0f;
            } else {
                p->col = p->col - 1;
                p->subCol = 2;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 201.5625f;
            }
        } else {
            p->subCol = p->subCol - 1;
            if (p->subCol >= 0) {
                work->g.unk18C = 306;
                lbl_1_bss_BC = 98.4375f;
            } else if (lbl_1_bss_8C4[p->row][p->col - 1] & 0x40) {
                p->col = p->col - 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 201.5625f;
            } else {
                p->col = p->col - 1;
                p->subCol = 2;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 103.125f;
            }
        }
    } else if (p->angle == 90.0f) {
        if (lbl_1_bss_8C4[p->row][p->col] & 0x40) {
            if (lbl_1_bss_8C4[p->row][p->col + 1] & 0x40) {
                p->col = p->col + 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 300.0f;
            } else {
                p->col = p->col + 1;
                p->subCol = 0;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 201.5625f;
            }
        } else {
            p->subCol = p->subCol + 1;
            if (p->subCol <= 2) {
                work->g.unk18C = 306;
                lbl_1_bss_BC = 98.4375f;
            } else if (lbl_1_bss_8C4[p->row][p->col + 1] & 0x40) {
                p->col = p->col + 1;
                p->subRow = 1;
                p->subCol = 1;
                work->g.unk18C = 306;
                lbl_1_bss_BC = 201.5625f;
            } else {
                p->col = p->col + 1;
                p->subCol = 0;
                work->g.unk18C = 305;
                lbl_1_bss_BC = 103.125f;
            }
        }
    }
    Hu3DModelRotSet(lbl_1_bss_468[work->g.idx[work->g.curPlayer]], 0.0f, p->angle, 0.0f);
}

// NONMATCHING: only scratch-register allocation differs (struct copy of lbl_1_bss_88, flag-test temporaries)
s32 fn_1_49E4(CARDWORK *work)
{
    s32 ret = 0;
    CARDPLAYER *p = &work->player[work->g.idx[work->g.curPlayer]];
    HuVecF pos;
    s32 i;

    pos = lbl_1_bss_88;
    if ((p->flags & 0x100) != 0) {
        lbl_1_bss_80 -= 0.1f;
        if (lbl_1_bss_80 < 0.0f) {
            lbl_1_bss_80 = 0.0f;
        }
        Hu3DModelScaleSet(lbl_1_bss_468[lbl_1_bss_74[0]], 1.0f, 1.0f - lbl_1_bss_80, 1.0f);
        if (work->player[lbl_1_bss_74[0]].flags & 4) {
            HuVecF v = { 1.0f, 1.0f, 1.0f };
            v.y = v.y - lbl_1_bss_80;
            fn_1_3F6B0(4, work->player[lbl_1_bss_74[0]].unk56, v);
        }
        if (work->player[lbl_1_bss_74[0]].unk58 != -1) {
            Hu3DModelScaleSet(work->player[lbl_1_bss_74[0]].unk58, 1.0f, 1.0f - lbl_1_bss_80, 1.0f);
            work->player[lbl_1_bss_74[0]].flags &= ~0x80;
        }
        lbl_1_bss_94 = 1;
        if (lbl_1_bss_84 == 1) {
            lbl_1_bss_72 = work->player[lbl_1_bss_74[0]].unk54;
            Hu3DModelScaleSet(lbl_1_bss_72, 1.0f, lbl_1_bss_80, 1.0f);
        }
        if (lbl_1_bss_80 == 0.0f) {
            work->player[lbl_1_bss_74[0]].flags &= ~0x200;
            if (lbl_1_bss_84 == 1) {
                    lbl_1_bss_72 = work->player[lbl_1_bss_74[0]].unk54;
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        work->player[lbl_1_bss_74[0]].unk54 = -1;
                        for (i = 0; i < 4; i++) {
                            if (lbl_1_bss_72 == work->player[i].unk54) {
                                work->player[i].unk54 = -1;
                            }
                        }
                    }
            } else if (lbl_1_bss_84 == 2) {
                    lbl_1_bss_72 = work->player[lbl_1_bss_74[0]].unk54;
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        work->player[lbl_1_bss_74[0]].unk54 = -1;
                        for (i = 0; i < 4; i++) {
                            if (lbl_1_bss_72 == work->player[i].unk54) {
                                work->player[i].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[105], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[lbl_1_bss_74[1]].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[lbl_1_bss_74[1]].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DModelShadowSet(lbl_1_bss_72);
            } else if (lbl_1_bss_84 == 3) {
                    lbl_1_bss_72 = work->player[lbl_1_bss_74[0]].unk54;
                    if (lbl_1_bss_72 != -1) {
                        Hu3DModelShadowReset(lbl_1_bss_72);
                        Hu3DAnimModelKill(lbl_1_bss_72);
                        Hu3DModelKill(lbl_1_bss_72);
                        work->player[lbl_1_bss_74[0]].unk54 = -1;
                        for (i = 0; i < 4; i++) {
                            if (lbl_1_bss_72 == work->player[i].unk54) {
                                work->player[i].unk54 = -1;
                            }
                        }
                    }
                    lbl_1_bss_72 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[106], HU_MEMNUM_OVL, HEAP_MODEL));
                    work->player[lbl_1_bss_74[1]].unk54 = lbl_1_bss_72;
                    Hu3DModelCameraSet(lbl_1_bss_72, 1);
                    Hu3DModelLayerSet(lbl_1_bss_72, 2);
                    Hu3DModelPosSet(lbl_1_bss_72, -50.0f + pos.x, pos.y, pos.z);
                    work->player[lbl_1_bss_74[2]].unk54 = lbl_1_bss_72;
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[lbl_1_bss_74[1]].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_1C);
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[work->player[lbl_1_bss_74[2]].charNo + 0x6D], HU_MEMNUM_OVL), lbl_1_bss_72, lbl_1_data_24);
                    Hu3DModelShadowSet(lbl_1_bss_72);
            }
            p->flags &= ~0x100;
            ret = 1;
        }
    } else {
        ret = 1;
    }
    return ret;
}

s32 fn_1_5248(CARDWORK *work)
{
    s32 ret = 0;
    s32 done = fn_1_49E4(work);

    if (lbl_1_bss_AC != 0) {
        lbl_1_bss_A0[0] -= 0.1f;
        if (lbl_1_bss_A0[0] < 0.0f) {
            lbl_1_bss_A0[0] = 0.0f;
        }
        Hu3DModelScaleSet(lbl_1_bss_A8[0], 1.0f, 1.0f - lbl_1_bss_A0[0], 1.0f);
        if (work->player[lbl_1_bss_98[0]].flags & 4) {
            HuVecF v = { 1.0f, 1.0f, 1.0f };
            v.y = v.y - lbl_1_bss_A0[0];
            fn_1_3F6B0(4, work->player[lbl_1_bss_98[0]].unk56, v);
        }
        if (work->player[lbl_1_bss_98[0]].unk58 != -1) {
            Hu3DModelScaleSet(work->player[lbl_1_bss_98[0]].unk58, 1.0f, 1.0f - lbl_1_bss_A0[0], 1.0f);
        }
        if (lbl_1_bss_A0[0] == 0.0f) {
            work->player[lbl_1_bss_98[0]].flags &= ~0x200;
            lbl_1_bss_AC = 0;
            lbl_1_bss_A8[0] = -1;
            lbl_1_bss_98[0] = -1;
        }
        lbl_1_bss_94 = 1;
    }
    if (lbl_1_bss_AC == 0 && done != 0) {
        ret = 1;
    }
    return ret;
}

void fn_1_5500(CARDWORK *work)
{
    s32 i;
    s32 j;

    lbl_1_bss_AC = 0;
    lbl_1_bss_A8[0] = lbl_1_bss_A8[1] = -1;
    lbl_1_bss_A0[0] = lbl_1_bss_A0[1] = 0.0f;
    lbl_1_bss_98[0] = lbl_1_bss_98[1] = -1;
    lbl_1_bss_94 = 0;
    for (i = 0; i < 4; i++) {
        Hu3DModelScaleSet(lbl_1_bss_468[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrReset(lbl_1_bss_468[i], 1);
        lbl_1_bss_72 = work->player[i].unk54;
        if (lbl_1_bss_72 != -1) {
            Hu3DModelShadowReset(lbl_1_bss_72);
            Hu3DAnimModelKill(lbl_1_bss_72);
            Hu3DModelKill(lbl_1_bss_72);
            work->player[i].unk54 = -1;
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_72 == work->player[j].unk54) {
                    work->player[j].unk54 = -1;
                }
            }
        }
        work->player[i].flags &= ~0x80;
        work->player[i].flags &= ~0x100;
        work->player[i].flags &= ~0x200;
    }
}

s32 fn_1_5710(CARDWORK *work, s32 arg1, s32 arg2)
{
    CARDPLAYER *p;
    CARDPLAYER *q;
    s32 x;
    s32 y;
    s32 sx;
    s32 sy;
    s32 count;
    s32 before;
    s32 after;
    s32 i;
    s32 tmp;

    p = &work->player[work->g.idx[arg1]];
    x = p->row;
    y = p->col;
    sx = p->subRow;
    sy = p->subCol;
    if (arg2 > 0) {
        if (p->angle == 180.0f) {
            x += 1;
            if (lbl_1_bss_8C4[x][y] & 0x40) {
                sx = 1;
            } else {
                sx = 0;
            }
        } else if (p->angle == 0.0f) {
            x -= 1;
            if (lbl_1_bss_8C4[x][y] & 0x40) {
                sx = 1;
            } else {
                sx = 2;
            }
        } else if (p->angle == -90.0f) {
            y += 1;
            if (lbl_1_bss_8C4[x][y] & 0x40) {
                sy = 1;
            } else {
                sy = 0;
            }
        } else if (p->angle == 90.0f) {
            y -= 1;
            if (lbl_1_bss_8C4[x][y] & 0x40) {
                sy = 1;
            } else {
                sy = 2;
            }
        }
    }
    count = 0;
    before = 0;
    after = 0;
    for (i = 0; i < 4; i++) {
        if (i != arg1) {
            q = &work->player[work->g.idx[i]];
            if (x == q->row && y == q->col && sx == q->subRow && sy == q->subCol && q->unk0 == 0) {
                (&work->g.unk1B0)[count] = work->g.idx[i];
                count++;
                if (i < arg1) {
                    before++;
                } else if (i > arg1) {
                    after++;
                }
            }
        }
    }
    if (arg2 == 2) {
        return count;
    }
    if (before > 0 && after > 0) {
        if (before == 1 && after == 1) {
            tmp = work->g.unk1B0;
            work->g.unk1B0 = work->g.unk1B4;
            work->g.unk1B4 = tmp;
        } else if (before == 2 && after == 1) {
            tmp = work->g.unk1B8;
            work->g.unk1B8 = work->g.unk1B4;
            work->g.unk1B4 = work->g.unk1B0;
            work->g.unk1B0 = tmp;
        } else if (before == 1 && after == 2) {
            tmp = work->g.unk1B0;
            work->g.unk1B0 = work->g.unk1B4;
            work->g.unk1B4 = work->g.unk1B8;
            work->g.unk1B8 = tmp;
        }
    }
    return count;
}

void fn_1_5A00(CARDWORK *work)
{
    CARDPLAYER *p = &work->player[work->g.idx[work->g.curPlayer]];
    s32 wait = 30;

    if (GwPlayerConf[work->g.idx[work->g.curPlayer]].type != 0) {
        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0;
        HuPadDStkRep[work->g.idx[work->g.curPlayer]] = 0;
        switch (work->g.unk18C) {
            case 301:
                wait = 100;
                if (++lbl_1_bss_B8 >= wait) {
                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                    lbl_1_bss_B8 = 0;
                    return;
                }
                break;
            case 302:
                if (++lbl_1_bss_B8 >= wait) {
                    if (p->flags & 0x20) {
                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                        lbl_1_bss_B8 = 0;
                        return;
                    }
                    if (p->unk34 != -1) {
                        if (fn_1_25624(work) != 0) {
                            if (p->unk38 != -1) {
                                if (p->unk3C != -1) {
                                    if (p->unk34 == 0 && p->unk38 == 0 && p->unk3C == 0) {
                                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                    } else if (p->unk34 == 0 || p->unk38 == 0 || p->unk3C == 0) {
                                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                    } else {
                                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                    }
                                } else if (p->unk34 == 0 && p->unk38 == 0) {
                                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                } else if (p->unk34 == 0 || p->unk38 == 0) {
                                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                } else {
                                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                }
                            } else if (p->unk34 == 0) {
                                HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                            } else {
                                HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                            }
                        } else {
                            HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                            if (p->unk38 != -1) {
                                if (p->unk3C != -1) {
                                    if (p->unk34 == 0 && p->unk38 == 0 && p->unk3C == 0) {
                                        if (fn_1_21028(work) == 0) {
                                            HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                        } else {
                                            HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                        }
                                    } else {
                                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                    }
                                } else if (p->unk34 == 0 && p->unk38 == 0) {
                                    if (fn_1_21028(work) == 0) {
                                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                    } else {
                                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                    }
                                } else {
                                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                }
                            } else if (p->unk34 == 0) {
                                if (fn_1_21028(work) == 0) {
                                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                                } else {
                                    HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                                }
                            } else {
                                HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x200;
                            }
                        }
                    } else {
                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                    }
                    lbl_1_bss_B8 = 0;
                    return;
                }
                break;
            case 303:
                lbl_1_bss_B8 += 1;
                lbl_1_bss_B8 %= 300;
                if (p->unk0 != 0) {
                    if (work->g.idx[work->g.curPlayer] == 0 && lbl_1_bss_B8 >= wait) {
                        HuPadDStkRep[0] = 4;
                        lbl_1_bss_B8 = 0;
                        return;
                    }
                    if (work->g.idx[work->g.curPlayer] == 1 && lbl_1_bss_B8 >= wait) {
                        HuPadDStkRep[1] = 8;
                        lbl_1_bss_B8 = 0;
                        return;
                    }
                    if (work->g.idx[work->g.curPlayer] == 2 && lbl_1_bss_B8 >= wait) {
                        HuPadDStkRep[2] = 2;
                        lbl_1_bss_B8 = 0;
                        return;
                    }
                    if (work->g.idx[work->g.curPlayer] == 3 && lbl_1_bss_B8 >= wait) {
                        HuPadDStkRep[3] = 1;
                        lbl_1_bss_B8 = 0;
                        return;
                    }
                } else {
                    if (lbl_1_bss_B8 == wait) {
                        HuPadDStkRep[work->g.idx[work->g.curPlayer]] = fn_1_62A4(work);
                        return;
                    } else if (lbl_1_bss_B8 == wait * 2) {
                        HuPadBtnDown[work->g.idx[work->g.curPlayer]] = 0x100;
                        lbl_1_bss_B8 = 0;
                        lbl_1_bss_C3C = 0;
                    }
                }
                break;
        }
    }
}

#define CARD_62A4_TAIL(x, y, bound)                          \
    if (frandmod(2) != 0) {                                  \
        if (lbl_1_bss_8C4[x][y] & 0x400) {                   \
            x = bound;                                       \
            y = bound;                                       \
        } else if (frandmod(2) != 0) {                       \
            x = bound;                                       \
            y = bound;                                       \
        }                                                    \
    }

// NONMATCHING: only scratch-register choice / operand order in the index expressions differs
u16 fn_1_62A4(CARDWORK *work)
{
    u16 ret = 0;
    s32 found = 0;
    CARDPLAYER *p = &work->player[work->g.idx[work->g.curPlayer]];
    s32 dir;
    s32 i;
    s32 x;
    s32 y;

    if (lbl_1_bss_C3C != 0) {
        dir = fn_1_21028(work);
        if (dir != 0) {
            ret = dir == 1 ? 8 : (dir == 2 ? 4 : (dir == 3 ? 1 : 2));
            return ret;
        }
    }
    for (i = 0; i < 2; i++) {
        if ((CARD_TILE(p) & 1) && (p->row - i) > 0 && (lbl_1_bss_8C4[p->row - (i + 1)][p->col] & 0xF00) != 0
            && (lbl_1_bss_8C4[p->row - (i + 1)][p->col] & 0x800) == 0 && (lbl_1_bss_8C4[p->row][p->col] & 1) != 0) {
            if (lbl_1_bss_8C4[p->row - (i + 1)][p->col] & 0x400) {
                ret = 8;
                found = 1;
                if (frandmod(2) != 0) {
                    break;
                }
            } else if (found == 0) {
                ret = 8;
                found = -1;
            }
        }
        if ((CARD_TILE(p) & 2) && (p->row + i) < (work->g.boardEnd - 1) && (lbl_1_bss_8C4[i + p->row + 1][p->col] & 0xF00) != 0
            && (lbl_1_bss_8C4[i + p->row + 1][p->col] & 0x800) == 0 && (lbl_1_bss_8C4[p->row][p->col] & 2) != 0) {
            if (lbl_1_bss_8C4[i + p->row + 1][p->col] & 0x400) {
                ret = 4;
                found = 1;
                if (frandmod(2) != 0) {
                    break;
                }
            } else if (found == 0) {
                ret = 4;
                found = -1;
            }
        }
        if ((CARD_TILE(p) & 4) && (p->col - i) > 0 && (lbl_1_bss_8C4[p->row][p->col - (i + 1)] & 0xF00) != 0
            && (lbl_1_bss_8C4[p->row][p->col - (i + 1)] & 0x800) == 0 && (lbl_1_bss_8C4[p->row][p->col] & 4) != 0) {
            if (lbl_1_bss_8C4[p->row][p->col - (i + 1)] & 0x400) {
                ret = 1;
                found = 1;
                if (frandmod(2) != 0) {
                    break;
                }
            } else if (found == 0) {
                ret = 1;
                found = -1;
            }
        }
        if ((CARD_TILE(p) & 8) && (p->col + i) < (work->g.boardEnd - 1) && (lbl_1_bss_8C4[p->row][i + p->col + 1] & 0xF00) != 0
            && (lbl_1_bss_8C4[p->row][i + p->col + 1] & 0x800) == 0 && (lbl_1_bss_8C4[p->row][p->col] & 8) != 0) {
            if (lbl_1_bss_8C4[p->row][i + p->col + 1] & 0x400) {
                ret = 2;
                found = 1;
                if (frandmod(2) != 0) {
                    break;
                }
            } else if (found == 0) {
                ret = 2;
                found = -1;
            }
        }
        if (found == 1 || (found == -1 && frandmod(2) != 0)) {
            break;
        }
    }
    if (found == 0) {
        for (x = 0; x < work->g.boardEnd - 1; x++) {
            for (y = 0; y < work->g.boardEnd - 1; y++) {
                if (lbl_1_bss_8C4[x][y] & 0xF00) {
                    if (frandmod(2) != 0) {
                        if (x < p->row) {
                            if (CARD_TILE(p) & 1) {
                                ret = 8;
                            } else {
                                ret = fn_1_7098(work, x, y, 0);
                            }
                            CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                        } else if (x > p->row) {
                            if (CARD_TILE(p) & 2) {
                                ret = 4;
                            } else {
                                ret = fn_1_7098(work, x, y, 0);
                            }
                            CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                        } else if (y < p->col) {
                            if (CARD_TILE(p) & 4) {
                                ret = 1;
                            } else {
                                ret = fn_1_7098(work, x, y, 1);
                            }
                            CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                        } else {
                            if (CARD_TILE(p) & 8) {
                                ret = 2;
                            } else {
                                ret = fn_1_7098(work, x, y, 1);
                            }
                            CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                        }
                    } else if (y < p->col) {
                        if (CARD_TILE(p) & 4) {
                            ret = 1;
                        } else {
                            ret = fn_1_7098(work, x, y, 1);
                        }
                        CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                    } else if (y > p->col) {
                        if (CARD_TILE(p) & 8) {
                            ret = 2;
                        } else {
                            ret = fn_1_7098(work, x, y, 1);
                        }
                        CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                    } else if (x < p->row) {
                        if (CARD_TILE(p) & 1) {
                            ret = 8;
                        } else {
                            ret = fn_1_7098(work, x, y, 0);
                        }
                        CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                    } else {
                        if (CARD_TILE(p) & 2) {
                            ret = 4;
                        } else {
                            ret = fn_1_7098(work, x, y, 0);
                        }
                        CARD_62A4_TAIL(x, y, work->g.boardEnd - 1)
                    }
                }
            }
        }
    }
    return ret;
}

u16 fn_1_7098(CARDWORK *work, s32 arg1, s32 arg2, s32 arg3)
{
    u16 ret = 0;
    CARDPLAYER *p = &work->player[work->g.idx[work->g.curPlayer]];

    switch (arg3) {
        case 0:
            if (CARD_TILE(p) & 4) {
                ret = 1;
            }
            if (CARD_TILE(p) & 8) {
                if (ret == 1) {
                    ret = arg2 < p->col ? 1 : (arg2 > p->col ? 2 : (frandmod(2) != 0 ? 1 : 2));
                } else {
                    ret = 2;
                }
            }
            break;
        case 1:
            if (CARD_TILE(p) & 1) {
                ret = 8;
            }
            if (CARD_TILE(p) & 2) {
                if (ret == 8) {
                    ret = arg1 < p->row ? 8 : (arg1 > p->row ? 4 : (frandmod(2) != 0 ? 8 : 4));
                } else {
                    ret = 4;
                }
            }
            break;
    }
    return ret;
}

void fn_1_7304(void)
{
    HuVecF pos;
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_2F8[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[64], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_2F8[i][1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[65], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_2F8[i][0], 1);
        Hu3DModelCameraSet(lbl_1_bss_2F8[i][1], 1);
        if (i == 0) {
            pos.x = -50.0f;
            pos.y = 180.0f;
            pos.z = -55.0f;
            lbl_1_bss_2C8[i].x = 0.0f;
            lbl_1_bss_2C8[i].y = 0.0f;
            lbl_1_bss_2C8[i].z = 0.0f;
        } else if (i == 1) {
            pos.x = -50.0f;
            pos.y = 180.0f;
            pos.z = 55.0f;
            lbl_1_bss_2C8[i].x = 0.0f;
            lbl_1_bss_2C8[i].y = 180.0f;
            lbl_1_bss_2C8[i].z = 0.0f;
        } else if (i == 2) {
            pos.x = -105.0f;
            pos.y = 180.0f;
            pos.z = 0.0f;
            lbl_1_bss_2C8[i].x = 0.0f;
            lbl_1_bss_2C8[i].y = 90.0f;
            lbl_1_bss_2C8[i].z = 0.0f;
        } else {
            pos.x = 5.0f;
            pos.y = 180.0f;
            pos.z = 0.0f;
            lbl_1_bss_2C8[i].x = 0.0f;
            lbl_1_bss_2C8[i].y = -90.0f;
            lbl_1_bss_2C8[i].z = 0.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_2F8[i][0], &pos);
        Hu3DModelPosSetV(lbl_1_bss_2F8[i][1], &pos);
        Hu3DModelRotSetV(lbl_1_bss_2F8[i][0], &lbl_1_bss_2C8[i]);
        Hu3DModelRotSetV(lbl_1_bss_2F8[i][1], &lbl_1_bss_2C8[i]);
        Hu3DModelAttrSet(lbl_1_bss_2F8[i][0], 1);
        Hu3DModelAttrSet(lbl_1_bss_2F8[i][1], 1);
        Hu3DModelLayerSet(lbl_1_bss_2F8[i][0], 3);
        Hu3DModelLayerSet(lbl_1_bss_2F8[i][1], 3);
        Hu3DModelScaleSet(lbl_1_bss_2F8[i][0], 0.7f, 0.7f, 0.7f);
        Hu3DModelScaleSet(lbl_1_bss_2F8[i][1], 0.7f, 0.7f, 0.7f);
    }
    lbl_1_bss_2C4 = 0;
    lbl_1_bss_2BC = 0.0f;
}

void fn_1_77D0(HuVecF *base, CARDWORK *work)
{
    HuVecF pos;
    s32 i;
    CARDPLAYER *p;

    p = &work->player[work->g.idx[work->g.curPlayer]];
    if (lbl_1_bss_2C4 == 0) {
        lbl_1_bss_2BC += 2.0f;
        if (lbl_1_bss_2BC >= 20.0f) {
            lbl_1_bss_2C4 = 1;
        }
    } else {
        lbl_1_bss_2BC -= 2.0f;
        if (lbl_1_bss_2BC <= 0.0f) {
            lbl_1_bss_2C4 = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        pos = *base;
        if (i == 0) {
            pos.x += -50.0f;
            pos.y += 180.0f;
            pos.z += -55.0f - lbl_1_bss_2BC;
        } else if (i == 1) {
            pos.x += -50.0f;
            pos.y += 180.0f;
            pos.z += 55.0f + lbl_1_bss_2BC;
        } else if (i == 2) {
            pos.x += -50.0f + (-55.0f - lbl_1_bss_2BC);
            pos.y += 180.0f;
        } else {
            pos.x += -50.0f + (55.0f + lbl_1_bss_2BC);
            pos.y += 180.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_2F8[i][0], &pos);
        Hu3DModelPosSetV(lbl_1_bss_2F8[i][1], &pos);
        Hu3DModelAttrSet(lbl_1_bss_2F8[i][0], 1);
        Hu3DModelAttrSet(lbl_1_bss_2F8[i][1], 1);
    }
    if ((CARD_TILE(p) & 1) && (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != 0.0f))) {
        if (p->angle == 180.0f) {
            Hu3DModelAttrReset(lbl_1_bss_2F8[0][0], 1);
        } else {
            Hu3DModelAttrReset(lbl_1_bss_2F8[0][1], 1);
        }
    }
    if ((CARD_TILE(p) & 2) && (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != 180.0f))) {
        if (p->angle == 0.0f) {
            Hu3DModelAttrReset(lbl_1_bss_2F8[1][0], 1);
        } else {
            Hu3DModelAttrReset(lbl_1_bss_2F8[1][1], 1);
        }
    }
    if ((CARD_TILE(p) & 4) && (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != 90.0f))) {
        if (p->angle == -90.0f) {
            Hu3DModelAttrReset(lbl_1_bss_2F8[2][0], 1);
        } else {
            Hu3DModelAttrReset(lbl_1_bss_2F8[2][1], 1);
        }
    }
    if ((CARD_TILE(p) & 8) && (work->g.unk1A0 != 0 || (work->g.unk1A0 == 0 && p->unk1C != -90.0f))) {
        if (p->angle == 90.0f) {
            Hu3DModelAttrReset(lbl_1_bss_2F8[3][0], 1);
            return;
        }
        Hu3DModelAttrReset(lbl_1_bss_2F8[3][1], 1);
    }
}

void fn_1_7DFC(void)
{
    lbl_1_bss_2C4 = 0;
    lbl_1_bss_2BC = 0.0f;
}

void fn_1_7E28(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2F8[i][0], 1);
        Hu3DModelAttrSet(lbl_1_bss_2F8[i][1], 1);
    }
}

void fn_1_7E98(CARDPLAYER *p)
{
    if (p->angle == 180.0f) {
        if (CARD_TILE(p) == 0xE || CARD_TILE(p) == 0xC) {
            p->angle = frandmod(2) != 0 ? -90.0f : 90.0f;
            return;
        }
        if (CARD_TILE(p) == 6) {
            p->angle = -90.0f;
            return;
        }
        if (CARD_TILE(p) == 0xA) {
            p->angle = 90.0f;
            return;
        }
    } else if (p->angle == 0.0f) {
        if (CARD_TILE(p) == 0xD || CARD_TILE(p) == 0xC) {
            p->angle = frandmod(2) != 0 ? -90.0f : 90.0f;
            return;
        }
        if (CARD_TILE(p) == 5) {
            p->angle = -90.0f;
            return;
        }
        if (CARD_TILE(p) == 9) {
            p->angle = 90.0f;
            return;
        }
    } else if (p->angle == -90.0f) {
        if (CARD_TILE(p) == 0xB || CARD_TILE(p) == 3) {
            p->angle = frandmod(2) != 0 ? 180.0f : 0.0f;
            return;
        }
        if (CARD_TILE(p) == 9) {
            p->angle = 180.0f;
            return;
        }
        if (CARD_TILE(p) == 0xA) {
            p->angle = 0.0f;
            return;
        }
    } else if (p->angle == 90.0f) {
        if (CARD_TILE(p) == 7 || CARD_TILE(p) == 3) {
            p->angle = frandmod(2) != 0 ? 180.0f : 0.0f;
            return;
        }
        if (CARD_TILE(p) == 5) {
            p->angle = 180.0f;
            return;
        }
        if (CARD_TILE(p) == 6) {
            p->angle = 0.0f;
        }
    }
}

void fn_1_850C(void)
{
    lbl_1_bss_5C = Hu3DHookFuncCreate(fn_1_8568);
    Hu3DModelLayerSet(lbl_1_bss_5C, 5);
    Hu3DModelCameraSet(lbl_1_bss_5C, 1);
}

void fn_1_8568(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx44 proj;
    GXColor color = { 0, 0, 0, 0 };

    color.a = lbl_1_bss_5E;
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -16777215.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    MTXIdentity(*mtx);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 0);
    GXPosition3s16(640, 0, 0);
    GXPosition3s16(640, 480, 0);
    GXPosition3s16(0, 480, 0);
    GXEnd();
}

void fn_1_8894(void)
{
    HuVecF dir;
    Mtx rot;
    f32 yaw;
    f32 pitch;

    PSVECSubtract(&Hu3DCamera->target, &Hu3DCamera->pos, &dir);
    PSVECNormalize(&dir, &dir);
    yaw = 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
    Hu3DModelAttrReset(lbl_1_bss_308[2], 1);
    lbl_1_bss_4C[0] = 0;
    Hu3DModelAttrReset(lbl_1_bss_308[3], 1);
    lbl_1_bss_4C[1] = 0;
    Hu3DModelAttrReset(lbl_1_bss_308[4], 1);
    lbl_1_bss_4C[2] = 0;
    Hu3DModelAttrReset(lbl_1_bss_308[5], 1);
    lbl_1_bss_4C[3] = 0;
    PSMTXRotRad(rot, 'y', 0.017453292f * -yaw);
    PSMTXMultVec(rot, &dir, &dir);
    pitch = 180.0 * (atan2(dir.y, dir.z) / 3.141592653589793);
    if (!(pitch <= -30.0f)) {
        if (yaw >= 0.0f && yaw <= 90.0f) {
            Hu3DModelAttrSet(lbl_1_bss_308[2], 1);
            lbl_1_bss_4C[0] = 1;
        }
        if (yaw <= 0.0f && yaw >= -90.0f) {
            Hu3DModelAttrSet(lbl_1_bss_308[3], 1);
            lbl_1_bss_4C[1] = 1;
        }
        if (yaw >= 90.0f && yaw <= 180.0f) {
            Hu3DModelAttrSet(lbl_1_bss_308[4], 1);
            lbl_1_bss_4C[2] = 1;
        }
        if (yaw <= -90.0f && yaw >= -180.0f) {
            Hu3DModelAttrSet(lbl_1_bss_308[5], 1);
            lbl_1_bss_4C[3] = 1;
        }
    }
}

void fn_1_8B84(CARDWORK *work)
{
    switch (work->g.unk188) {
        case 204:
        case 200:
            Hu3DModelAttrReset(lbl_1_bss_308[2], 1);
            Hu3DModelAttrReset(lbl_1_bss_308[3], 1);
            Hu3DModelAttrReset(lbl_1_bss_308[4], 1);
            Hu3DModelAttrReset(lbl_1_bss_308[5], 1);
            return;
        case 205:
            if (lbl_1_bss_4C[2] == 0) {
                Hu3DModelAttrReset(lbl_1_bss_308[4], 1);
            }
            if (lbl_1_bss_4C[3] == 0) {
                Hu3DModelAttrReset(lbl_1_bss_308[5], 1);
            }
    }
}

void fn_1_8C78(void)
{
    s32 i;

    lbl_1_bss_4A = 0;
    lbl_1_bss_48 = 0;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_20[i] = 0;
    }
    lbl_1_bss_8[0] = lbl_1_bss_8[1] = 0;
    lbl_1_bss_14 = -1;
}

// NONMATCHING: HuAudFXPanning takes int pan in the original (extsh differs) but game/audio.h declares s16
s32 fn_1_8D04(s32 arg0, s16 arg1, s16 arg2)
{
    HuVecF pos3d;
    HuVecF pos2d;
    s32 se;
    s32 pan;

    pos3d = Hu3DData[arg1].pos;
    Hu3D3Dto2D(&pos3d, arg2, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    pan = (s32)(pos2d.x / 9.0f) + 0x20;
    if ((arg0 & 0x8000) == 0) {
        se = HuAudFXPlay(arg0 & 0x7FF);
        if (arg0 == 0x40B || arg0 == 0x40C || arg0 == 0x353 || arg0 == 0x43A || arg0 == 0x446 || arg0 == 0x456) {
            lbl_1_bss_18 = se;
        }
    } else {
        se = lbl_1_bss_18;
    }
    // TODO(shared header): game/audio.h -- HuAudFXPanning takes int pan in the original (no extsh)
    HuAudFXPanning(se, pan);
    return se;
}

s32 fn_1_8E88(void)
{
    CARDWORK *work = &lbl_1_bss_E4;
    CARDPLAYER *p = &work->player[work->g.idx[work->g.curPlayer]];
    return p->flags;
}

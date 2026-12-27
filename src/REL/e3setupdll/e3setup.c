#include "REL/e3setupdll.h"

#define E3(n) DATANUM(DATA_e3setup, n)

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_838(void);
void fn_1_D30(s32 arg0);
void fn_1_F24(void);
void fn_1_FE0(void);
void fn_1_22D8(void);
void fn_1_2540(void);
void fn_1_26FC(void);
void fn_1_28EC(s16 layerNo);
void fn_1_2A34(s16 arg0);
void fn_1_2C28(void);
void fn_1_2E08(void);
void fn_1_2E58(void);
void fn_1_33F8(void);
void fn_1_39E4(void);
void fn_1_4DD8(s16 arg0);
void fn_1_4E58(void);
void fn_1_5904(void);
void fn_1_6804(void);
void fn_1_71AC(float arg0);
s32 fn_1_7374(void);
s32 fn_1_7AF0(void);
s32 fn_1_95B4(void);
void fn_1_9A50(OMOBJ *obj);
void fn_1_A5B0(void);
void fn_1_A6E8(void);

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

s32 lbl_1_data_0[11] = {
    E3(0x30), E3(0x31), E3(0x32), E3(0x33), E3(0x34), E3(0x35), E3(0x36), E3(0x37), E3(0x37), E3(0x38), E3(0x38),
};
s16 lbl_1_data_2C = 2;
GXColor lbl_1_data_2E = { 0xFF, 0xDC, 0xDC, 0x00 };
OMCAMERAVIEW lbl_1_data_34 = { { 0, 250, 0 }, { 0, 0, 0 }, 7000 };
OMCAMERAVIEW lbl_1_data_50 = { { 0, 0, 0 }, { 0, 0, 0 }, 1600 };
OMCAMERAVIEW lbl_1_data_6C = { { 0, 150, 0 }, { 0, 0, 0 }, 140 };
struct {
    s16 mgNo;
    u32 dataNum;
} lbl_1_data_88[8] = {
    { 1, E3(0x42) },
    { 2, E3(0x43) },
    { 4, E3(0x44) },
    { 5, E3(0x45) },
    { 6, E3(0x46) },
    { 7, E3(0x47) },
    { 8, E3(0x48) },
    { 0x42, E3(0x49) },
};
Vec lbl_1_data_C8 = { 2.5f, 2.5f, 2.5f };
s16 lbl_1_data_D4[4] = { -1, -1, -1, -1 };
char lbl_1_data_DC[40] = "******* E3Setup ObjectSetup *********\n";
u32 lbl_1_data_104[9] = {
    E3(4), E3(4), E3(4), E3(4), E3(4), E3(4), E3(4), E3(4), E3(4),
};
char lbl_1_data_128[16] = "S3TC_mg_movie";
HU3DPARMANPARAM lbl_1_data_138 = {
    30, 0, 50, 10, 180, { 0, -0.05f, 0 }, 20, 0.8f, 10, 1, 2,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x40, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0x80, 0x80, 0 }, { 0xFF, 0x40, 0x20, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
HU3DPARMANPARAM lbl_1_data_188 = {
    40, 0, 50, 0, 90, { 0, -0.05f, 0 }, 35, 0.88f, 25, 0.99f, 1,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0x80, 0x80, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
HU3DPARMANPARAM lbl_1_data_1D8 = {
    30, 0, 30, 60, 180, { 0, 0, 0 }, 0.2f, 1, 100, 1, 2,
    { { 0xFF, 0xFF, 0xFF, 0x20 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0x40, 0x20, 0x20, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
HU3DPARMANPARAM lbl_1_data_228 = {
    50, 0, 2, 30, 180, { 0, -0.2f, 0 }, 1, 0.8f, 30, 0.95f, 3,
    { { 0x80, 0xC0, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x40, 0xFF }, { 0xFF, 0x60, 0x80, 0xFF }, { 0, 0, 0, 0 } },
    { { 0x80, 0xC0, 0xFF, 0 }, { 0xFF, 0x40, 0x20, 0 }, { 0x80, 0x10, 0x10, 0 }, { 0, 0, 0, 0 } },
};
Vec lbl_1_data_278[4] = {
    { -360, 227, 0 },
    { 360, 227, 0 },
    { -360, 82, 0 },
    { 360, 82, 0 },
};
u32 lbl_1_data_2A8[5] = { 0x420002, 0x420003, 0x420004, 0x420005, 0x420006 };
s32 lbl_1_data_2BC[13] = { 0 };
u32 lbl_1_data_2F0 = -1;
char lbl_1_data_2F4[] = "Load MiniGame Start!\n";
char lbl_1_data_30A[] = "Load MiniGame Canceled!\n";
char lbl_1_data_323[] = "Load MiniGame Finished!\n";
char lbl_1_data_33C[] = "Load Char Motion Start!\n";
char lbl_1_data_355[] = "Load Char Motion Canceled!\n";
char lbl_1_data_371[] = "Load Char Motion Finished!\n";

s32 lbl_1_bss_0;
s16 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_C;
s16 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
s32 lbl_1_bss_28;
ANIMDATA *lbl_1_bss_2C[2];
s16 lbl_1_bss_34[4];
s16 lbl_1_bss_3C[4];
s32 lbl_1_bss_44[2];
ANIMDATA *lbl_1_bss_4C;
ANIMDATA *lbl_1_bss_50;
s16 lbl_1_bss_54;
s16 lbl_1_bss_56;
s16 lbl_1_bss_58;
s16 lbl_1_bss_5A[4];
s16 lbl_1_bss_62[10];
HU3DMODELID lbl_1_bss_76[10];
HU3DMOTID lbl_1_bss_8A[10][5];
HU3DMODELID lbl_1_bss_EE[11];
s32 lbl_1_bss_104;
MGDATA *lbl_1_bss_108;
s16 lbl_1_bss_10C[2][4];
s16 lbl_1_bss_11C;
s16 lbl_1_bss_11E;
s16 lbl_1_bss_120;
s16 lbl_1_bss_122;
s16 lbl_1_bss_124;
s16 lbl_1_bss_126;
u8 lbl_1_bss_128;
s16 lbl_1_bss_12A;
float lbl_1_bss_12C;
s16 lbl_1_bss_130;
u16 lbl_1_bss_132;
u16 lbl_1_bss_134;
OMOBJMAN *lbl_1_bss_138;
OMOBJ *lbl_1_bss_13C;

void ObjectSetup(void)
{
    int i;
    OMOVLHIS *his;
    int GLightId;
    OSReport(lbl_1_data_DC);
    lbl_1_bss_138 = omInitObjMan(50, 8192);
    omGameSysInit(lbl_1_bss_138);
    lbl_1_bss_128 = GWLanguageGet();
    lbl_1_bss_134 = GwSystem.mgNo;
    for(lbl_1_bss_10=0; lbl_1_bss_10<8; lbl_1_bss_10++) {
        if(lbl_1_bss_134 == lbl_1_data_88[lbl_1_bss_10].mgNo-1) {
            break;
        }
    }
    if(lbl_1_bss_10 == 8) {
        lbl_1_bss_10 = 0;
    }
    lbl_1_bss_108 = &mgDataTbl[lbl_1_data_88[lbl_1_bss_10].mgNo-1];
    lbl_1_bss_130 = 0;
    lbl_1_bss_4 = 0;
    _ClearFlag(FLAG_MG_PRACTICE);
    if(lbl_1_bss_108->ovl == 0x3E7) { // E3 build overlay id (not a DLL_ enum value in the final game)
        if(GWSubGameNoGet() == -1) {
            GWSubGameNoSet(frandmod(3));
        }
    } else {
        GWSubGameNoSet(-1);
    }
    HuDataDirClose(lbl_1_bss_108->dataDir);
    his = omOvlHisGet(0);
    omOvlHisChg(0, DLL_e3setupdll, his->evtno, his->stat);
    if(omovlevtno == 0 && lbl_1_bss_108->ovl == DLL_m530dll) {
        int grpNum[2];
        int grpMap[2][2];
        grpNum[0] = grpNum[1] = 0;
        for(i=0; i<GW_PLAYER_MAX; i++) {
            grpMap[GwPlayerConf[i].grp][grpNum[GwPlayerConf[i].grp]++] = i;
        }
        if(frand() & 0x1) {
            GwPlayerConf[grpMap[0][0]].grp = 0;
            GwPlayerConf[grpMap[0][1]].grp = 1;
        } else {
            GwPlayerConf[grpMap[0][0]].grp = 1;
            GwPlayerConf[grpMap[0][1]].grp = 0;
        }
        if(frand() & 0x1) {
            GwPlayerConf[grpMap[1][0]].grp = 2;
            GwPlayerConf[grpMap[1][1]].grp = 3;
        } else {
            GwPlayerConf[grpMap[1][0]].grp = 3;
            GwPlayerConf[grpMap[1][1]].grp = 2;
        }
    }
    lbl_1_bss_12C = 20;
    lbl_1_bss_132 = GwSystem.boardNo;
    if(mgBoard2Force) {
        lbl_1_bss_132 = 1;
    }
    omSysPauseEnable(FALSE);
    Hu3DCameraCreate(HU3D_CAM0|HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 5, 20, 15000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, 30, 20, 15000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM1, 0, 0, 640, 480, 0, 1);
    omCameraViewSetMulti(HU3D_CAM0, &lbl_1_data_34);
    omCameraViewSetMulti(HU3D_CAM1, &lbl_1_data_50);
    GLightId = Hu3DGLightCreate(-1000, 1500, 1000, 1, -1.5f, -1, 208, 160, 160);
    Hu3DGLightInfinitytSet(GLightId);
    GLightId = Hu3DGLightCreate(0, 0, 1000, 0, 0, -1, 96, 96, 96);
    Hu3DGLightInfinitytSet(GLightId);
    lbl_1_bss_13C = omAddObjEx(lbl_1_bss_138, 32730, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_13C->work[0] = 2;
    omAddObjEx(lbl_1_bss_138, 0, 32, 32, -1, fn_1_9A50);
    HuAudSStreamPlay(0x30);
    Hu3DBGColorSet(0, 0, 0);
    HuWinInit(1);
    HuPrcChildCreate(fn_1_838, 1000, 12288, 0, lbl_1_bss_138);
    if(omprevovl >= DLL_m501dll && omprevovl <= DLL_m576dll) {
        lbl_1_data_2C = 4;
        lbl_1_bss_104 = 1;
    } else {
        lbl_1_data_2C = 0;
        lbl_1_bss_104 = 0;
    }
    for(i=0; i<GW_PLAYER_MAX; i++) {
        lbl_1_bss_5A[i] = GwPlayerConf[i].charNo;
    }
}

void fn_1_838(void)
{
    s32 exitF;
    s16 i;
    float t;
    exitF = 0;
    fn_1_FE0();
    HuPrcChildCreate(fn_1_6804, 100, 12288, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_5904, 100, 12288, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_33F8, 100, 12288, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_39E4, 100, 12288, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_F24, 100, 4096, 0, HuPrcCurrentGet());
    if(lbl_1_data_2C == 2) {
        lbl_1_data_2C = 3;
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
    } else {
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
    }
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
loop_7:
    while(lbl_1_data_2C < 2) {
        HuPrcVSleep();
    }
    lbl_1_data_2C = 3;
    if(lbl_1_bss_104 == 0) {
        fn_1_22D8();
    }
    lbl_1_bss_104 = 0;
    lbl_1_data_2C = 4;
    fn_1_4DD8(0);
    while(1) {
        lbl_1_bss_122 = HuPadBtn[0];
        lbl_1_bss_11E = HuPadDStkRep[0];
        lbl_1_bss_120 = HuPadBtnDown[0];
        if(lbl_1_bss_C == 0) {
            if(lbl_1_bss_120 & PAD_BUTTON_START) {
                break;
            }
            if(lbl_1_bss_120 & PAD_BUTTON_B) {
                HuAudFXPlay(0);
                lbl_1_data_2C = 1;
                for(i=1; i<=10; i++) {
                    t = i/10.0;
                    HuSprGrpPosSet(lbl_1_bss_12A, 288, 64-(100*(1-HuCos(90*t))));
                    HuSprGrpPosSet(lbl_1_bss_124, 288, 64-(100*(1-HuCos(90*t))));
                    HuPrcVSleep();
                }
                HuPrcSleep(20);
                HuTHPClose();
                lbl_1_data_2C = 0;
                goto loop_7;
            }
            if(lbl_1_bss_11E & 1) {
                HuAudFXPlay(0);
                lbl_1_bss_20 = 1;
                fn_1_4DD8(1);
                while(lbl_1_bss_28) {
                    HuPrcVSleep();
                }
                HuPrcChildCreate(fn_1_A5B0, 2000, 12288, 0, HuPrcCurrentGet());
            }
            if(lbl_1_bss_11E & 2) {
                HuAudFXPlay(0);
                lbl_1_bss_20 = 1;
                fn_1_4DD8(-1);
                while(lbl_1_bss_28) {
                    HuPrcVSleep();
                }
                HuPrcChildCreate(fn_1_A5B0, 2000, 12288, 0, HuPrcCurrentGet());
            }
        }
        if(omSysExitReq) {
            exitF = 1;
            break;
        }
        HuPrcVSleep();
    }
    if(exitF == 0) {
        lbl_1_data_2C = 5;
        fn_1_2540();
    }
    fn_1_D30(exitF);
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

#pragma dont_inline on
void fn_1_D30(s32 exitF)
{
    s16 i;
    if(lbl_1_bss_24 == 0) {
        lbl_1_bss_24 = 1;
        WipeCreate(WIPE_MODE_OUT, 6, 40);
        HuAudSStreamAllFadeOut(1000);
        while(WipeCheckEnd()) {
            HuPrcVSleep();
        }
        HuTHPClose();
        if(exitF == 0) {
            for(i=0; i<GW_PLAYER_MAX; i++) {
                GwPlayerConf[i].charNo = lbl_1_bss_5A[i];
                GwPlayerConf[i].dif = 0;
                if(lbl_1_bss_58 > i) {
                    GwPlayerConf[i].type = GW_TYPE_MAN;
                } else {
                    GwPlayerConf[i].type = GW_TYPE_COM;
                }
                GwPlayerConf[i].padNo = i;
            }
            GwSystem.mgNo = lbl_1_data_88[lbl_1_bss_10].mgNo-1;
            while(lbl_1_bss_1C) {
                HuPrcVSleep();
            }
            omOvlCallEx(lbl_1_bss_108->ovl, 1, 0, 0);
            return;
        }
        lbl_1_bss_20 = 1;
        HuPrcVSleep();
        omOvlReturnEx(1, 1);
    }
}

#pragma dont_inline reset

void fn_1_F24(void)
{
    u32 timer;
    u32 i;
    while(1) {
        for(timer=0; timer<10800; timer++) {
            for(i=0; i<4; i++) {
                if((HuPadBtn[i] | (HuPadStkX[i] & 0xF8) | (HuPadStkY[i] & 0xF8)) != 0) {
                    break;
                }
            }
            if(i != 4) {
                break;
            }
            HuPrcVSleep();
        }
        if(timer == 10800) {
            fn_1_D30(1);
            while(1) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
}

// NONMATCHING: callee-saved register assignment (original saves r26-r31, model-id temp in r28)
void fn_1_FE0(void)
{
    HuVecF pos3D;
    HuVecF pos2D;
    ANIMDATA *anim;
    HU3DMODEL *modelP;
    float t;
    s16 i;
    s16 grpId;
    s16 j;
    s16 sprId;

    lbl_1_bss_108->type = 0;
    StageMdlTbl[3].dataNum = lbl_1_data_104[lbl_1_bss_108->type];
    StageModelCreate(StageMdlTbl);
    MgNameInit();
    for(i=0; i<10; i++) {
        lbl_1_bss_EE[i] = Hu3DModelCreateData(E3(8)+i*4);
        lbl_1_bss_8A[i][0] = Hu3DJointMotionData(lbl_1_bss_EE[i], E3(9)+i*4);
        lbl_1_bss_8A[i][1] = Hu3DJointMotionData(lbl_1_bss_EE[i], E3(10)+i*4);
        lbl_1_bss_8A[i][2] = Hu3DJointMotionData(lbl_1_bss_EE[i], E3(11)+i*4);
        Hu3DMotionSet(lbl_1_bss_EE[i], lbl_1_bss_8A[i][0]);
        Hu3DModelCameraSet(lbl_1_bss_EE[i], HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_EE[i], (i%5)*150-300, (i/5)*270, 0);
        Hu3DModelScaleSet(lbl_1_bss_EE[i], 0.8f, 0.8f, 0.8f);
        Hu3DModelAttrSet(lbl_1_bss_EE[i], HU3D_MOTATTR_LOOP);
        lbl_1_bss_76[i] = Hu3DModelCreateData(E3(1));
        Hu3DModelScaleSet(lbl_1_bss_76[i], 0.7f, 0.7f, 0.3f);
        Hu3DModelCameraSet(lbl_1_bss_76[i], HU3D_CAM1);
        Hu3DModelLayerSet(lbl_1_bss_76[i], 2);
    }
    for(i=0; i<4; i++) {
        lbl_1_bss_3C[i] = Hu3DModelCreateData(E3(5));
        Hu3DModelScaleSet(lbl_1_bss_3C[i], 0.7f, 0.7f, 0.3f);
        Hu3DModelCameraSet(lbl_1_bss_3C[i], HU3D_CAM1);
        Hu3DModelLayerSet(lbl_1_bss_3C[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_3C[i], HU3D_ATTR_DISPOFF);
    }
    HuPrcChildCreate(fn_1_2E08, 50, 12288, 0, HuPrcCurrentGet());
    Hu3DModelScaleSet(lbl_1_bss_EE[8], 0.5f, 0.5f, 0.5f);
    Hu3DModelScaleSet(lbl_1_bss_EE[9], 0.7f, 0.7f, 0.7f);
    Hu3DModelScaleSet(lbl_1_bss_EE[7], 0.7f, 0.7f, 0.7f);
    fn_1_2A34(lbl_1_bss_EE[8]);
    fn_1_2A34(lbl_1_bss_EE[9]);
    Hu3DModelAttrSet(StageMdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(StageMdlId[3], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(StageMdlId[3], 0);
    Hu3DMotionSet(StageMdlId[1], StageMotId[2]);
    Hu3DModelAttrSet(StageMdlId[1], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(StageMdlId[1], 2);
    Hu3DLayerHookSet(1, fn_1_28EC);
    Hu3DLayerHookSet(9, fn_1_28EC);
    ToueiDispInit();
    for(i=0; i<8; i++) {
        lbl_1_bss_62[i] = Hu3DModelCreateData(E3(0));
        Hu3DAnimCreate(HuSprAnimDataRead(lbl_1_data_88[i].dataNum), lbl_1_bss_62[i], lbl_1_data_128);
        t = (600*HuCos((lbl_1_bss_10-i)*45)-600)-300;
        Hu3DModelPosSet(lbl_1_bss_62[i], 500*HuSin((lbl_1_bss_10-i)*45), 157, t);
        Hu3DModelScaleSet(lbl_1_bss_62[i], 0, 0, 0);
        Hu3DModelCameraSet(lbl_1_bss_62[i], HU3D_CAM1);
        Hu3DModelLayerSet(lbl_1_bss_62[i], 1);
    }
    lbl_1_bss_12A = MgNameCreate(lbl_1_bss_108->nameMes);
    HuSprGrpPosSet(lbl_1_bss_12A, 288, 64);
    HuSprGrpScaleSet(lbl_1_bss_12A, 0.9f, 1);
    grpId = HuSprGrpCreate(1);
    lbl_1_bss_126 = grpId;
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(HuSprAnimDataRead(E3(0x3D)), 100, 0));
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_LINEAR);
    modelP = &Hu3DData[StageMdlId[1]];
    pos3D = modelP->pos;
    pos3D.y += 70;
    Hu3D3Dto2D(&pos3D, HU3D_CAM1, &pos2D);
    HuSprGrpPosSet(grpId, pos2D.x, pos2D.y);
    HuPrcChildCreate(fn_1_2E58, 100, 12288, 0, HuPrcCurrentGet());
    grpId = HuSprGrpCreate(1);
    lbl_1_bss_124 = grpId;
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(HuSprAnimDataRead(E3(0x3E)), 100, 0));
    HuSprGrpPosSet(grpId, 288, 64);
    HuSprExecLayerCameraSet(64, 2, 8);
    grpId = HuSprGrpCreate(19);
    lbl_1_bss_11C = grpId;
    for(i=0; i<11; i++) {
        HuSprGrpMemberSet(grpId, i, HuSprCreate(HuSprAnimDataRead(lbl_1_data_0[i]), 100, 0));
    }
    HuSprGrpDrawNoSet(grpId, 64);
    HuSprPriSet(grpId, 5, 50);
    HuSprBankSet(lbl_1_bss_11C, 7, 3);
    HuSprDrawNoSet(lbl_1_bss_11C, 7, 0);
    HuSprBankSet(lbl_1_bss_11C, 8, 2);
    HuSprDrawNoSet(lbl_1_bss_11C, 8, 0);
    HuSprBankSet(lbl_1_bss_11C, 9, 3);
    HuSprDrawNoSet(lbl_1_bss_11C, 9, 0);
    HuSprAttrSet(lbl_1_bss_11C, 9, HUSPR_ATTR_ADDCOL);
    HuSprBankSet(lbl_1_bss_11C, 10, 2);
    HuSprDrawNoSet(lbl_1_bss_11C, 10, 0);
    HuSprAttrSet(lbl_1_bss_11C, 10, HUSPR_ATTR_ADDCOL);
    HuPrcChildCreate(fn_1_2C28, 50, 12288, 0, HuPrcCurrentGet());
    HuSprPosSet(lbl_1_bss_11C, 0, 288, 240);
    HuSprColorSet(lbl_1_bss_11C, 0, 40, 40, 80);
    HuSprTPLvlSet(lbl_1_bss_11C, 0, 0.7f);
    HuSprPosSet(lbl_1_bss_11C, 1, 288, 240);
    HuSprAttrSet(lbl_1_bss_11C, 6, HUSPR_ATTR_ADDCOL);
    HuSprTPLvlSet(lbl_1_bss_11C, 6, 0.5f);
    if(GWRumbleFGet()) {
        HuSprColorSet(lbl_1_bss_11C, 6, 0, 255, 255);
        HuSprBankSet(lbl_1_bss_11C, 5, 0);
    } else {
        HuSprColorSet(lbl_1_bss_11C, 6, 255, 0, 0);
        HuSprBankSet(lbl_1_bss_11C, 5, 1);
    }
    for(i=0; i<3; i++) {
        HuSprPosSet(lbl_1_bss_11C, i+2, 288, 240);
        HuSprDrawNoSet(lbl_1_bss_11C, i+2, 0);
        HuSprPriSet(grpId, i+2, 30);
        HuSprColorSet(grpId, i+2, 0, 0, 0);
        HuSprTPLvlSet(grpId, i+2, 0.5f);
    }
    anim = HuSprAnimDataRead(E3(0x39));
    for(j=0; i<15; i++, j++) {
        sprId = HuSprCreate(anim, 50, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprDrawNoSet(grpId, i, 0);
    }
    anim = HuSprAnimDataRead(E3(0x3A));
    for(j=0; i<19; i++, j++) {
        sprId = HuSprCreate(anim, 50, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprDrawNoSet(grpId, i, 0);
    }
    HuSprGrpPosSet(grpId, 0, 0);
    for(i=0; i<19; i++) {
        HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
    }
    for(j=0; j<2; j++) {
        for(i=0; i<4; i++) {
            lbl_1_bss_10C[j][i] = Hu3DModelCreateData(E3(0x3B)+j);
            Hu3DModelCameraSet(lbl_1_bss_10C[j][i], HU3D_CAM1);
            Hu3DModelAttrSet(lbl_1_bss_10C[j][i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_10C[j][i], HU3D_MOTATTR_LOOP);
            Hu3DModelLayerSet(lbl_1_bss_10C[j][i], 2);
        }
    }
    lbl_1_bss_50 = HuSprAnimDataRead(E3(0x3F));
    lbl_1_bss_4C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    HuPrcChildCreate(fn_1_26FC, 50, 12288, 0, HuPrcCurrentGet());
    lbl_1_bss_2C[0] = HuSprAnimDataRead(E3(0x40));
    lbl_1_bss_2C[1] = HuSprAnimDataRead(E3(0x41));
    HuDataDirClose(DATA_effect);
    HuDataDirClose(DATA_e3setup);
    if(lbl_1_bss_104 == 0) {
        HuSprGrpPosSet(lbl_1_bss_12A, 1000, 0);
        HuSprGrpScaleSet(lbl_1_bss_124, 0, 0);
        for(i=0; i<10; i++) {
            Hu3DModelPosSet(lbl_1_bss_76[i], 1000, 1000, 0);
        }
        HuSprGrpScaleSet(lbl_1_bss_126, 0, 0);
        Hu3DModelPosSet(StageMdlId[1], 0, -1000, 0);
    }
}

void fn_1_22D8(void)
{
    float t;
    s16 i;
    HuSprGrpPosSet(lbl_1_bss_12A, 1000, 0);
    HuSprGrpPosSet(lbl_1_bss_124, 288, 64);
    HuSprGrpScaleSet(lbl_1_bss_124, 1, 0);
    for(i=1; i<=30; i++) {
        if(i < 20) {
            t = i/20.0;
            HuSprGrpScaleSet(lbl_1_bss_124, 1, 1.1*HuSin(90*t));
        }
        if(i == 20) {
            HuSprGrpScaleSet(lbl_1_bss_124, 1, 1);
        }
        if(i >= 20) {
            t = (i-20)/10.0;
            HuSprGrpPosSet(lbl_1_bss_12A, 288+500*HuCos(90*t), 64);
        }
        HuPrcVSleep();
    }
}

void fn_1_2540(void)
{
    float t;
    s16 i;
    HuAudFXPlay(0);
    for(i=1; i<=10; i++) {
        t = i/10.0;
        HuSprGrpPosSet(lbl_1_bss_12A, 288, 64-(100*(1-HuCos(90*t))));
        HuSprGrpPosSet(lbl_1_bss_124, 288, 64-(100*(1-HuCos(90*t))));
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    omCameraViewMoveMulti(2, &lbl_1_data_6C, 40, 1);
}

void fn_1_26FC(void)
{
    HuVecF camPos;
    HuVecF diff;
    HU3DMODEL *modelP;
    HU3DCAMERA *cameraP = &Hu3DCamera[1];
    float rotY;
    s16 i;
    s16 j;
    while(1) {
        HuPrcVSleep();
        camPos = cameraP->pos;
        for(i=0; i<10; i++) {
            modelP = &Hu3DData[lbl_1_bss_76[i]];
            PSVECSubtract(&camPos, &modelP->pos, &diff);
            rotY = HuAtan(diff.x, diff.z);
            Hu3DModelRotSet(lbl_1_bss_76[i], 0, rotY, 0);
        }
        for(i=0; i<4; i++) {
            for(j=0; j<2; j++) {
                modelP = &Hu3DData[lbl_1_bss_10C[j][i]];
                PSVECSubtract(&camPos, &modelP->pos, &diff);
                rotY = HuAtan(diff.x, diff.z);
                Hu3DModelRotSet(lbl_1_bss_10C[j][i], 0, rotY, 0);
            }
        }
    }
}

void fn_1_28EC(s16 layerNo)
{
    GXColor fogColor = {};
    HU3DCAMERA *cameraP = &Hu3DCamera[1];
    if(Hu3DCameraNo == 1) {
        if(layerNo == 1) {
            GXSetFog(GX_FOG_PERSP_EXP2, 1500, 3700, cameraP->near, cameraP->far, lbl_1_data_2E);
            return;
        }
        GXSetFog(GX_FOG_NONE, 0, 0, 0, 0, fogColor);
    }
}

void fn_1_2A34(s16 modelId)
{
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    HSFMATERIAL *material = hsf->material;
    s32 i;
    for(i=0; i<hsf->materialNum; i++, material++) {
        material->litColor[0] *= 0.1;
        material->litColor[1] *= 0.1;
        material->litColor[2] *= 0.1;
        material->color[0] *= 0.3;
        material->color[1] *= 0.3;
        material->color[2] *= 0.3;
    }
}

void fn_1_2C28(void)
{
    HUSPRGRP *grpP;
    HUSPRITE *sprP[2];
    s16 i;
    grpP = &HuSprGrpData[lbl_1_bss_11C];
    sprP[0] = &HuSprData[grpP->sprId[7]];
    sprP[1] = &HuSprData[grpP->sprId[8]];
    HuSprTPLvlSet(lbl_1_bss_11C, 9, 0.5f);
    HuSprTPLvlSet(lbl_1_bss_11C, 10, 0.5f);
    lbl_1_bss_44[0] = lbl_1_bss_44[1] = 0;
    while(1) {
        for(i=0; i<2; i++) {
            if((sprP[i]->attr & HUSPR_ATTR_DISPOFF) || lbl_1_bss_44[i] == 0) {
                HuSprAttrSet(lbl_1_bss_11C, i+9, HUSPR_ATTR_DISPOFF);
            } else {
                HuSprAttrReset(lbl_1_bss_11C, i+9, HUSPR_ATTR_DISPOFF);
            }
            HuSprPosSet(lbl_1_bss_11C, i+9, sprP[i]->pos.x, sprP[i]->pos.y);
            HuSprScaleSet(lbl_1_bss_11C, i+9, sprP[i]->scale.x, sprP[i]->scale.y);
        }
        HuPrcVSleep();
    }
}

void fn_1_2E08(void)
{
    s16 i;
    while(1) {
        for(i=0; i<4; i++) {
            Hu3DModelAttrSet(lbl_1_bss_3C[i], HU3D_ATTR_DISPOFF);
        }
        HuPrcVSleep();
    }
}

void fn_1_2E58(void)
{
    s16 prevNo[4];
    s16 mode[4];
    s16 timer[4];
    s16 oldNo[4];
    float t;
    s16 i;
    for(i=0; i<4; i++) {
        lbl_1_bss_34[i] = prevNo[i] = -1;
        mode[i] = 0;
    }
    while(1) {
        for(i=0; i<4; i++) {
            if(prevNo[i] != lbl_1_bss_34[i]) {
                if(prevNo[i] == -1) {
                    mode[i] = 1;
                } else if(lbl_1_bss_34[i] == -1) {
                    mode[i] = 2;
                    oldNo[i] = prevNo[i];
                } else {
                    mode[i] = 3;
                }
                timer[i] = 0;
            }
            prevNo[i] = lbl_1_bss_34[i];
            switch(mode[i]) {
                case 1:
                    t = timer[i]/10.0;
                    HuSprAttrReset(lbl_1_bss_11C, i+15, HUSPR_ATTR_DISPOFF);
                    HuSprPosSet(lbl_1_bss_11C, i+15, 128.0f+(lbl_1_bss_34[i]%5)*80-10.0f, (lbl_1_bss_34[i]/5)*90+210);
                    HuSprScaleSet(lbl_1_bss_11C, i+15, t, t);
                    timer[i]++;
                    if(timer[i] > 10.0) {
                        mode[i] = 0;
                    }
                    break;
                case 2:
                    t = 1-timer[i]/10.0;
                    HuSprAttrReset(lbl_1_bss_11C, i+15, HUSPR_ATTR_DISPOFF);
                    HuSprPosSet(lbl_1_bss_11C, i+15, 128.0f+(oldNo[i]%5)*80-10.0f, (oldNo[i]/5)*90+210);
                    HuSprScaleSet(lbl_1_bss_11C, i+15, t, t);
                    timer[i]++;
                    if(timer[i] > 10.0) {
                        mode[i] = 0;
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

void fn_1_33F8(void)
{
    HuVecF pos3D;
    HuVecF pos2D;
    HU3DMODEL *modelP;
    float ang;
    float v;
    float t;
    s16 i;
    ang = 0;
loop_2:
    while(lbl_1_data_2C < 2) {
        HuPrcVSleep();
    }
    if(lbl_1_data_2C == 2 || lbl_1_data_2C == 3) {
        while(lbl_1_data_2C != 3) {
            HuPrcVSleep();
        }
        for(i=0; i<=20; i++) {
            t = 1-HuSin(90*(i/20.0));
            pos3D = StageMdlTbl[1].pos;
            Hu3DModelPosSet(StageMdlId[1], pos3D.x, pos3D.y-300*t, pos3D.z);
            HuPrcVSleep();
        }
        for(i=0; i<=20; i++) {
            t = HuSin(90*(i/20.0));
            HuSprGrpScaleSet(lbl_1_bss_126, t, t);
            HuPrcVSleep();
        }
    }
    v = 0;
    while(1) {
        pos3D = StageMdlTbl[1].pos;
        modelP = &Hu3DData[StageMdlId[1]];
        pos3D = modelP->pos;
        pos3D.y += 70;
        Hu3D3Dto2D(&pos3D, HU3D_CAM1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_126, pos2D.x, pos2D.y);
        HuSprGrpScaleSet(lbl_1_bss_126, 1+0.05*(v*HuSin(2*ang)), 1+0.05*(v*HuSin(2*ang)));
        ang += 2;
        if(ang > 720) {
            ang -= 720;
        }
        v += 0.002;
        if(v > 1.0) {
            v = 1;
        }
        if(lbl_1_data_2C == 5) {
            break;
        }
        if(lbl_1_data_2C == 1) {
            for(i=0; i<=20; i++) {
                t = HuSin(90*(i/20.0));
                pos3D = StageMdlTbl[1].pos;
                Hu3DModelPosSet(StageMdlId[1], pos3D.x, pos3D.y-300*t, pos3D.z);
                t = 1.0-t;
                HuSprGrpScaleSet(lbl_1_bss_126, t, t);
                HuPrcVSleep();
            }
            goto loop_2;
        }
        HuPrcVSleep();
    }
    for(i=0; i<=10; i++) {
        t = HuCos(90*(i/10.0));
        HuSprGrpScaleSet(lbl_1_bss_126, t, t);
        HuPrcVSleep();
    }
    while(1) {
        HuPrcVSleep();
    }
}

typedef struct E3Effect_s {
    int parManId[3];
} E3EFFECT;

E3EFFECT *fn_1_A894(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    E3EFFECT *effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(E3EFFECT), HU_MEMNUM_OVL);
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &lbl_1_data_138);
    Hu3DParManAttrSet(parManId, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[1] = parManId = Hu3DParManCreate(animP, 100, &lbl_1_data_188);
    Hu3DParManAttrSet(parManId, 0x163);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, frandmod(40)+70, 0, frandmod(80)-40);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[2] = parManId = Hu3DParManCreate(animP, 100, &lbl_1_data_1D8);
    Hu3DParManAttrSet(parManId, 0x21);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

void fn_1_ABB4(E3EFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
    Hu3DParManKill(effectP->parManId[1]);
    Hu3DParManKill(effectP->parManId[2]);
}

E3EFFECT *fn_1_AC00(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    E3EFFECT *effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(E3EFFECT), HU_MEMNUM_OVL);
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &lbl_1_data_228);
    Hu3DParManAttrSet(parManId, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

void fn_1_AAD8(E3EFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParManPosSet(effectP->parManId[1], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[1], 2);
    Hu3DParManAttrReset(effectP->parManId[1], HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParManPosSet(effectP->parManId[2], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[2], 5);
    Hu3DParManAttrReset(effectP->parManId[2], HU3D_PARMAN_ATTR_TIMEUP);
}

void fn_1_ACDC(E3EFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
}

void fn_1_AD48(E3EFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
}

// NONMATCHING: register allocation of the inlined particle helpers (original uses r17-r26 for inline temps)
void fn_1_39E4(void)
{
    E3EFFECT *dotEff[4];
    E3EFFECT *glowEff[4];
    HuVecF pos;
    HuVecF scale;
    HuVecF look;
    HuVecF diff;
    HU3DMODEL *modelP;
    float ang;
    float amp;
    float amp2;
    double sign;
    float t;
    int dir;
    s16 i;
    s16 j;
    s16 k;
    s16 mdl;
    ang = 0;
    for(i=0; i<4; i++) {
        dotEff[i] = fn_1_A894(lbl_1_bss_50, 3, HU3D_CAM1);
        glowEff[i] = fn_1_AC00(lbl_1_bss_4C, 3, HU3D_CAM1);
    }
    for(i=0; i<10; i++) {
        Hu3DModelPosSet(lbl_1_bss_76[i], 1000, 1000, 0);
    }
loop_8:
    while(lbl_1_data_2C < 2) {
        HuPrcVSleep();
    }
    if(lbl_1_data_2C == 2 || lbl_1_data_2C == 3) {
        while(lbl_1_data_2C != 3) {
            HuPrcVSleep();
        }
        for(i=0; i<=30; i++) {
            if(i > 10) {
                for(j=0; j<4; j++) {
                    pos = lbl_1_data_278[j];
                    if(pos.x < 0) {
                        sign = -1;
                    } else {
                        sign = 1;
                    }
                    pos.x = pos.x+(250*(sign*(1-HuSin(90*(float)((i-10)/20.0)))));
                    Hu3DModelPosSet(lbl_1_bss_76[lbl_1_bss_5A[j]], pos.x, pos.y, pos.z);
                }
            }
            t = 1.5*HuSin(90*(i/30.0));
            scale.x = scale.y = scale.z = t;
            for(j=0; j<8; j++) {
                Hu3DModelScaleSetV(lbl_1_bss_62[j], &scale);
            }
            HuPrcVSleep();
        }
    } else {
        scale.x = scale.y = scale.z = 1.5f;
        for(j=0; j<8; j++) {
            Hu3DModelScaleSetV(lbl_1_bss_62[j], &scale);
        }
        Hu3DModelScaleSetV(lbl_1_bss_62[lbl_1_bss_10], &lbl_1_data_C8);
        t = 600*HuCos(0)-600;
        Hu3DModelPosSet(lbl_1_bss_62[lbl_1_bss_10], 500*HuSin(0), 157, t);
    }
    amp = 0;
    while(1) {
        for(i=0; i<4; i++) {
            pos = lbl_1_data_278[i];
            Hu3DModelPosSet(lbl_1_bss_76[lbl_1_bss_5A[i]], pos.x, pos.y+(amp*(3*HuSin(ang+i*120))), pos.z);
        }
        for(i=0; i<8; i++) {
            modelP = &Hu3DData[lbl_1_bss_62[i]];
            modelP->pos.y = 157+(amp*(3*HuSin(ang+i*45)));
        }
        ang += 3;
        if(ang > 720) {
            ang -= 720;
        }
        amp = amp+0.05;
        if(amp > 1.0) {
            amp = 1;
        }
        if(lbl_1_data_2C == 5) {
            break;
        }
        if(lbl_1_data_2C == 1) {
            for(i=0; i<=30; i++) {
                if(i <= 20) {
                    look.x = look.y = 0;
                    look.z = 1600;
                    for(j=0; j<4; j++) {
                        pos = lbl_1_data_278[j];
                        if(pos.x < 0) {
                            sign = -1;
                        } else {
                            sign = 1;
                        }
                        pos.x = pos.x+(300*(sign*(1-HuCos(90*(float)(i/20.0)))));
                        Hu3DModelPosSet(lbl_1_bss_76[lbl_1_bss_5A[j]], pos.x, pos.y, pos.z);
                        PSVECSubtract(&look, &pos, &diff);
                        Hu3DModelRotSet(lbl_1_bss_76[lbl_1_bss_5A[j]], 0, HuAtan(diff.x, diff.z), 0);
                    }
                }
                t = HuCos(90*(i/30.0));
                for(j=0; j<8; j++) {
                    if(lbl_1_bss_10 == j) {
                        PSVECScale(&lbl_1_data_C8, &scale, t);
                    } else {
                        scale.x = scale.y = scale.z = 1.5f*t;
                    }
                    Hu3DModelScaleSetV(lbl_1_bss_62[j], &scale);
                }
                HuPrcVSleep();
            }
            for(j=0; j<8; j++) {
                Hu3DModelMatHookSet(lbl_1_bss_62[j], NULL);
            }
            goto loop_8;
        }
        HuPrcVSleep();
    }
    for(i=0; i<4; i++) {
        mdl = lbl_1_bss_EE[lbl_1_bss_5A[i]];
        Hu3DModelCameraSet(mdl, HU3D_CAM1);
        Hu3DMotionSet(mdl, lbl_1_bss_8A[lbl_1_bss_5A[i]][1]);
        pos = lbl_1_data_278[i];
        pos.y -= 70;
        Hu3DModelPosSetV(mdl, &pos);
        Hu3DModelScaleSet(mdl, 1, 1, 1);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(mdl, Hu3DMotionMaxTimeGet(mdl));
        Hu3DModelAttrSet(lbl_1_bss_76[lbl_1_bss_5A[i]], HU3D_ATTR_DISPOFF);
        lbl_1_data_D4[i] = -1;
        fn_1_AAD8(dotEff[i], &lbl_1_data_278[i]);
    }
    amp2 = 1;
    for(k=0; k<=50; k++) {
        t = k/50.0;
        for(i=0; i<4; i++) {
            look.x = 0;
            look.y = 157;
            look.z = 0;
            look.x += 0.3*lbl_1_data_278[i].x;
            look.y += 0.3*lbl_1_data_278[i].y;
            look.z -= 300;
            pos = lbl_1_data_278[i];
            pos.y -= 70;
            PSVECSubtract(&look, &pos, &diff);
            if(diff.x < 0) {
                dir = -1;
            } else {
                dir = 1;
            }
            Hu3DModelRotSet(lbl_1_bss_EE[lbl_1_bss_5A[i]], 70*t, 180*t*dir, 0);
            PSVECScale(&diff, &diff, t);
            PSVECAdd(&pos, &diff, &diff);
            diff.z += 300*HuSin(180*t);
            diff.y += 100*HuSin(180*t);
            Hu3DModelPosSetV(lbl_1_bss_EE[lbl_1_bss_5A[i]], &diff);
            if(t > 0.5) {
                Hu3DModelScaleSet(lbl_1_bss_EE[lbl_1_bss_5A[i]], amp2, amp2, amp2);
            }
            fn_1_ACDC(glowEff[i], &diff);
        }
        if(t > 0.5) {
            amp2 = amp2-0.02;
        }
        HuPrcVSleep();
    }
    while(1) {
        HuPrcVSleep();
    }
}

void fn_1_4DD8(s16 dir)
{
    HUPROCESS *process;
    while(lbl_1_bss_28) {
        HuPrcVSleep();
    }
    lbl_1_bss_28 = 1;
    process = HuPrcChildCreate(fn_1_4E58, 200, 8192, 0, HuPrcCurrentGet());
    process->property = (void *)dir;
}

// NONMATCHING: float temporaries use one more FPR than the original
void fn_1_4E58(void)
{
    HuVecF scale;
    float t;
    float baseAng;
    float z;
    s16 i;
    s16 j;
    s16 dir;
    HUPROCESS *process;
    s32 sign;
    process = HuPrcCurrentGet();
    dir = (s32)process->property;
    if(dir != 0) {
        HuTHPClose();
        Hu3DModelMatHookSet(lbl_1_bss_62[lbl_1_bss_10], NULL);
        baseAng = lbl_1_bss_10*45;
        for(i=1; i<=10; i++) {
            t = i/10.0;
            z = ((600*HuCos(0))-600)-(300*HuSin(90*t));
            Hu3DModelPosSet(lbl_1_bss_62[lbl_1_bss_10], 500*HuSin(0), 157, z);
            scale.x = 1.5+((lbl_1_data_C8.x-1.5f)*HuCos(90*t));
            scale.y = 1.5+((lbl_1_data_C8.y-1.5f)*HuCos(90*t));
            scale.z = 1.5+((lbl_1_data_C8.z-1.5f)*HuCos(90*t));
            Hu3DModelScaleSetV(lbl_1_bss_62[lbl_1_bss_10], &scale);
            HuSprGrpScaleSet(lbl_1_bss_12A, 0.9f, 1.0-t);
            HuPrcVSleep();
        }
        for(i=1; i<=10; i++) {
            if(dir < 0) {
                sign = -1;
            } else {
                sign = 1;
            }
            t = baseAng+(45*(i/10.0)*sign);
            for(j=0; j<8; j++) {
                z = ((600*HuCos(t-j*45))-600)-300;
                Hu3DModelPosSet(lbl_1_bss_62[j], 500*HuSin(t-j*45), 157, z);
            }
            HuPrcVSleep();
        }
        lbl_1_bss_10 += dir;
        if(lbl_1_bss_10 >= 8) {
            lbl_1_bss_10 = 0;
        }
        if(lbl_1_bss_10 < 0) {
            lbl_1_bss_10 = 7;
        }
        HuSprGrpKill(lbl_1_bss_12A);
        lbl_1_bss_108 = &mgDataTbl[lbl_1_data_88[lbl_1_bss_10].mgNo-1];
        lbl_1_bss_12A = MgNameCreate(lbl_1_bss_108->nameMes);
        HuSprGrpPosSet(lbl_1_bss_12A, 288, 64);
        HuSprGrpScaleSet(lbl_1_bss_12A, 0.9f, 0);
        lbl_1_bss_8 = 1;
    }
    if(Hu3DData[lbl_1_bss_62[lbl_1_bss_10]].scale.x != lbl_1_data_C8.x) {
        while(HuTHPProcCheck()) {
            HuPrcVSleep();
        }
        HuTHPSprCreateVol(lbl_1_bss_108->movie[0], TRUE, 100, 0);
        Hu3DModelMatHookSet(lbl_1_bss_62[lbl_1_bss_10], HuTHPMatHook);
        baseAng = lbl_1_bss_10*45; // dead store in the original (value is not used in this branch)
        for(i=1; i<=10; i++) {
            t = i/10.0;
            z = ((600*HuCos(0))-600)-(300*HuCos(90*t));
            Hu3DModelPosSet(lbl_1_bss_62[lbl_1_bss_10], 500*HuSin(0), 157, z);
            scale.x = 1.5+((lbl_1_data_C8.x-1.5f)*HuSin(90*t));
            scale.y = 1.5+((lbl_1_data_C8.y-1.5f)*HuSin(90*t));
            scale.z = 1.5+((lbl_1_data_C8.z-1.5f)*HuSin(90*t));
            Hu3DModelScaleSetV(lbl_1_bss_62[lbl_1_bss_10], &scale);
            if(dir != 0) {
                HuSprGrpScaleSet(lbl_1_bss_12A, 0.9f, t);
            }
            HuPrcVSleep();
        }
    } else {
        while(HuTHPProcCheck()) {
            HuPrcVSleep();
        }
        HuTHPSprCreateVol(lbl_1_bss_108->movie[0], TRUE, 100, 0);
        Hu3DModelMatHookSet(lbl_1_bss_62[lbl_1_bss_10], HuTHPMatHook);
    }
    lbl_1_bss_28 = 0;
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: float operand order and temp registers in the sprite position math
void fn_1_5904(void)
{
    HuVec2f instSize;
    HuVec2f ctrlSize;
    HuVec2f instPos;
    HuVec2f ctrlPos;
    ANIMDATA *ctrlAnim[2];
    s16 animId[2][2];
    HUWINID instWinId[2];
    HUWINID ctrlWinId[2];
    GXColor color = {};
    s16 i;
    s16 pageNo;
    HUSPRITE *sprP;
    s16 j;
    u32 ctrlMes;
    u32 instMes;
    HUWIN *winP;
    float t;
    ctrlAnim[0] = lbl_1_bss_2C[0];
    ctrlAnim[1] = lbl_1_bss_2C[1];
    for(i=0; i<2; i++) {
        instSize.x = 400;
        instSize.y = 128;
        instPos.x = 560-instSize.x;
        instPos.y = 440-instSize.y;
        instWinId[i] = HuWinCreate(instPos.x, instPos.y, instSize.x, instSize.y, 0);
        HuWinMesSpeedSet(instWinId[i], 0);
        HuWinMesSet(instWinId[i], lbl_1_bss_108->instMes[0][0]);
        ctrlSize.x = ctrlAnim[0]->bmp->sizeX;
        ctrlSize.y = 48;
        ctrlPos.x = 560-ctrlSize.x;
        ctrlPos.y = 10+((440-instSize.y)-ctrlSize.y);
        ctrlWinId[i] = HuWinCreate(ctrlPos.x, ctrlPos.y, ctrlSize.x, ctrlSize.y, 0);
        HuWinAttrSet(ctrlWinId[i], HUWIN_ATTR_ALIGN_CENTER);
        HuWinMesSpeedSet(ctrlWinId[i], 0);
        HuWinMesPalSet(ctrlWinId[i], 7, 255, 255, 0);
        HuWinMesSet(ctrlWinId[i], lbl_1_data_2A8[0]);
        winP = &winData[ctrlWinId[i]];
        for(j=0; j<2; j++) {
            animId[i][j] = HuWinAnimSet(ctrlWinId[i], ctrlAnim[j], 0, 0, 0);
            HuWinSprPriSet(ctrlWinId[i], animId[i][j], winP->prio+1);
            HuWinSprPosSet(ctrlWinId[i], animId[i][j], 0.5f*ctrlSize.x, (0.5f*ctrlSize.y)-4);
        }
        sprP = &HuSprData[HuWinSprIDGet(ctrlWinId[i], animId[i][1])];
        sprP->r = color.r;
        sprP->g = color.g;
        sprP->b = color.b;
        sprP->a = 178.5f;
        HuWinBGColSet(ctrlWinId[i], &color);
        HuWinBGTPLvlSet(ctrlWinId[i], 0);
        HuWinDispOff(instWinId[i]);
        HuWinDispOff(ctrlWinId[i]);
    }
loop_8:
    while(lbl_1_data_2C < 2) {
        HuPrcVSleep();
    }
    HuWinDispOn(instWinId[0]);
    HuWinDispOn(ctrlWinId[0]);
    if(lbl_1_data_2C == 2 || lbl_1_data_2C == 3) {
        HuWinPosSet(ctrlWinId[0], 1000, 0);
        HuWinPosSet(instWinId[0], 1000, 0);
        while(lbl_1_data_2C != 3) {
            HuPrcVSleep();
        }
        HuPrcSleep(20);
        for(i=0; i<=20; i++) {
            HuWinPosSet(ctrlWinId[0], ctrlPos.x+(400*(1-HuSin(90*(i/20.0)))), ctrlPos.y);
            HuWinPosSet(instWinId[0], instPos.x, instPos.y+(200*(1-HuSin(90*(i/20.0)))));
            HuPrcVSleep();
        }
    }
    pageNo = 0;
    ctrlMes = lbl_1_data_2A8[0];
    instMes = lbl_1_bss_108->instMes[0][0];
    while(1) {
        if(lbl_1_bss_122 & PAD_BUTTON_TRIGGER_R) {
            HuAudFXPlay(0);
            lbl_1_bss_C = 1;
            HuWinMesSet(ctrlWinId[1], ctrlMes);
            HuWinMesSet(instWinId[1], instMes);
            HuWinDispOn(instWinId[1]);
            HuWinDispOn(ctrlWinId[1]);
            HuWinPosSet(ctrlWinId[1], 1000, 0);
            HuWinPosSet(instWinId[1], 1000, 0);
            HuPrcVSleep();
            pageNo++;
            if(pageNo > 4) {
                pageNo = 0;
            }
            if(pageNo == 2 && lbl_1_bss_108->instMes[0][2] == 0) {
                pageNo++;
            }
            if(pageNo == 4 && lbl_1_bss_108->instMes[0][4] == 0) {
                pageNo = 0;
            }
            ctrlMes = lbl_1_data_2A8[pageNo];
            if(pageNo == 1 && lbl_1_bss_108->instMes[0][2] == 0) {
                ctrlMes = 0x420007;
            }
            if(pageNo == 3 && lbl_1_bss_108->instMes[0][4] == 0) {
                ctrlMes = 0x420008;
            }
            HuWinMesSet(ctrlWinId[0], ctrlMes);
            instMes = lbl_1_bss_108->instMes[0][pageNo];
            HuWinMesSet(instWinId[0], instMes);
            for(i=0; i<15; i++) {
                t = i/15.0;
                HuWinPosSet(ctrlWinId[1], ctrlPos.x+(30*HuSin(90*t)), ctrlPos.y+(200*(1-HuCos(90*t))));
                HuWinPosSet(instWinId[1], instPos.x+(30*HuSin(90*t)), instPos.y+(200*(1-HuCos(90*t))));
                HuPrcVSleep();
            }
            HuWinDispOff(instWinId[1]);
            HuWinDispOff(ctrlWinId[1]);
            lbl_1_bss_C = 0;
        }
        if(lbl_1_bss_8) {
            lbl_1_bss_8 = 0;
            pageNo = 0;
            for(i=1; i<=20; i++) {
                t = i/20.0;
                HuWinPosSet(ctrlWinId[0], ctrlPos.x+(500*HuSin(180*t)), ctrlPos.y);
                HuWinPosSet(instWinId[0], instPos.x+(500*HuSin(180*t)), instPos.y);
                if(i == 10) {
                    ctrlMes = lbl_1_data_2A8[pageNo];
                    instMes = lbl_1_bss_108->instMes[0][pageNo];
                    HuWinMesSet(ctrlWinId[0], ctrlMes);
                    HuWinMesSet(instWinId[0], instMes);
                }
                HuPrcVSleep();
            }
        }
        if(lbl_1_data_2C == 5) {
            break;
        }
        if(lbl_1_data_2C == 1) {
            for(i=0; i<=20; i++) {
                HuWinPosSet(ctrlWinId[0], ctrlPos.x+(400*(1-HuCos(90*(i/20.0)))), ctrlPos.y);
                HuWinPosSet(instWinId[0], instPos.x, instPos.y+(200*(1-HuCos(90*(i/20.0)))));
                HuPrcVSleep();
            }
            HuWinDispOff(instWinId[0]);
            HuWinDispOff(ctrlWinId[0]);
            goto loop_8;
        }
        HuPrcVSleep();
    }
    for(i=0; i<=10; i++) {
        HuWinPosSet(ctrlWinId[0], ctrlPos.x+(400*(1-HuCos(90*(i/10.0)))), ctrlPos.y);
        HuWinPosSet(instWinId[0], instPos.x, instPos.y+(200*(1-HuCos(90*(i/10.0)))));
        HuPrcVSleep();
    }
    while(1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: scratch register selection (r0/r3 swapped) in the switch/loop code
void fn_1_6804(void)
{
    HuVecF pos2D;
    HuVecF pos3D;
    float t;
    s16 i;
    s16 j;
    s16 pageNo;
    for(i=0; i<4; i++) {
        if(HuPadStatGet(i)) {
            break;
        }
    }
    lbl_1_bss_54 = i;
    if(lbl_1_bss_104) {
        pageNo = 2;
        for(i=0; i<4; i++) {
            if(GwPlayerConf[i].type != GW_TYPE_MAN) {
                break;
            }
        }
        lbl_1_bss_58 = i;
        lbl_1_bss_56 = 4-i;
        for(i=0; i<4; i++) {
            HuSprAttrReset(lbl_1_bss_11C, i+15, HUSPR_ATTR_DISPOFF);
            HuSprPosSet(lbl_1_bss_11C, i+15, (128.0f+(lbl_1_bss_5A[i]%5)*80)-10.0f, (lbl_1_bss_5A[i]/5)*90+210);
            if(GwPlayerConf[i].type == GW_TYPE_MAN) {
                HuSprBankSet(lbl_1_bss_11C, i+15, i);
            } else {
                HuSprBankSet(lbl_1_bss_11C, i+15, 4);
            }
            lbl_1_data_D4[i] = lbl_1_bss_5A[i];
            lbl_1_bss_34[i] = lbl_1_bss_5A[i];
        }
        HuSprGrpPosSet(lbl_1_bss_11C, 1000, 0);
    } else {
        pageNo = 0;
        lbl_1_bss_58 = lbl_1_bss_54;
        lbl_1_bss_56 = 4-lbl_1_bss_54;
        for(i=0; i<4; i++) {
            lbl_1_bss_5A[i] = -1;
        }
    }
loop_wait:
    while(lbl_1_data_2C != 0) {
        HuPrcVSleep();
    }
    HuSprAttrReset(lbl_1_bss_11C, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_11C, 1, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_11C, 5, 288, 406);
    HuSprAttrReset(lbl_1_bss_11C, 5, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_11C, 6, 288, 406);
    HuSprAttrReset(lbl_1_bss_11C, 6, HUSPR_ATTR_DISPOFF);
    for(i=0; i<=30; i++) {
        t = 480*(1-HuSin(90*(i/30.0)));
        HuSprGrpPosSet(lbl_1_bss_11C, 0, t);
        for(j=0; j<10; j++) {
            pos2D.x = 128.0f+(j%5)*80;
            pos2D.y = t+((j/5)*90+220);
            pos2D.z = 1600;
            Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos3D);
            Hu3DModelPosSetV(lbl_1_bss_76[j], &pos3D);
            Hu3DModelScaleSet(lbl_1_bss_76[j], 0.7f, 0.7f, 0.3f);
            Hu3DModelRotSet(lbl_1_bss_76[j], 0, 0, 0);
        }
        fn_1_71AC(t);
        HuPrcVSleep();
    }
loop_28:
    switch(pageNo) {
        case 0:
            if(fn_1_7374() == 0) {
                pageNo--;
            } else {
                pageNo++;
            }
            break;
        case 1:
            if(fn_1_7AF0() == 0) {
                pageNo--;
            } else {
                pageNo++;
            }
            break;
        case 2:
            if(fn_1_95B4() == 0) {
                pageNo--;
            } else {
                pageNo++;
            }
            break;
    }
    if(pageNo >= 0 && pageNo <= 2) {
        goto loop_28;
    }
    if(pageNo < 0) {
        fn_1_D30(1);
        while(1) {
            HuPrcVSleep();
        }
    }
    for(i=0; i<=60; i++) {
        t = 480*(1-HuCos(90*(i/60.0)));
        HuSprGrpPosSet(lbl_1_bss_11C, 0, t);
        for(j=0; j<10; j++) {
            pos2D.x = 128.0f+(j%5)*80;
            pos2D.y = t+((j/5)*90+220);
            pos2D.z = 1600;
            Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos3D);
            Hu3DModelPosSetV(lbl_1_bss_76[j], &pos3D);
        }
        fn_1_71AC(t);
        HuPrcVSleep();
    }
    for(i=0; i<10; i++) {
        Hu3DMotionSet(lbl_1_bss_EE[i], lbl_1_bss_8A[i][0]);
        Hu3DModelAttrSet(lbl_1_bss_EE[i], HU3D_MOTATTR_LOOP);
    }
    while(lbl_1_bss_14) {
        HuPrcVSleep();
    }
    lbl_1_data_2C = 2;
    pageNo = 2;
    goto loop_wait;
}

void fn_1_71AC(float yOfs)
{
    HuVecF pos2D;
    HuVecF pos3D;
    s16 i;
    s16 j;
    for(i=j=0; i<4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_10C[0][i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_10C[1][i], HU3D_ATTR_DISPOFF);
        if(lbl_1_bss_58 <= i) {
            j = 1;
        }
        Hu3DModelAttrReset(lbl_1_bss_10C[j][i], HU3D_ATTR_DISPOFF);
        pos2D.x = 168.0f+i*80;
        pos2D.y = 98.0f+yOfs;
        pos2D.z = 1600;
        Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos3D);
        Hu3DModelPosSetV(lbl_1_bss_10C[j][i], &pos3D);
        Hu3DModelScaleSet(lbl_1_bss_10C[j][i], 0.7f, 0.7f, 0.7f);
    }
}

s32 fn_1_7374(void)
{
    HuVecF pos3DL;
    HuVecF pos2DL;
    HuVecF pos3DR;
    HuVecF pos2DR;
    s16 i;
    s16 j;
    s16 jR;
    s16 k;
    s16 kR;
    float sinv;
    HuSprAttrReset(lbl_1_bss_11C, 7, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_11C, 7, 108, 98);
    HuSprAttrReset(lbl_1_bss_11C, 8, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_11C, 8, 468, 98);
    HuSprAttrReset(lbl_1_bss_11C, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_11C, 3, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_11C, 4, HUSPR_ATTR_DISPOFF);
    while(1) {
        HuPrcVSleep();
        if(HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            HuAudFXPlay(0);
            lbl_1_bss_58--;
            if(lbl_1_bss_58 < 1) {
                lbl_1_bss_58 = lbl_1_bss_54;
            }
            lbl_1_bss_44[0] = 1;
            for(i=1; i<=10; i++) {
                sinv = HuSin(180*(i/10.0));
                HuSprPosSet(lbl_1_bss_11C, 7, 108.0f-(20.0f*sinv), 98);
                if(i == 5) {
                    j = k = 0;
                    for(; j<4; j++) {
                        Hu3DModelAttrSet(lbl_1_bss_10C[0][j], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_10C[1][j], HU3D_ATTR_DISPOFF);
                        if(lbl_1_bss_58 <= j) {
                            k = 1;
                        }
                        Hu3DModelAttrReset(lbl_1_bss_10C[k][j], HU3D_ATTR_DISPOFF);
                        pos2DL.x = 168.0f+j*80;
                        pos2DL.y = 98;
                        pos2DL.z = 1600;
                        Hu3D2Dto3D(&pos2DL, HU3D_CAM1, &pos3DL);
                        Hu3DModelPosSetV(lbl_1_bss_10C[k][j], &pos3DL);
                        Hu3DModelScaleSet(lbl_1_bss_10C[k][j], 0.7f, 0.7f, 0.7f);
                    }
                }
                HuPrcVSleep();
            }
            lbl_1_bss_44[0] = 0;
        }
        if(HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            HuAudFXPlay(0);
            lbl_1_bss_58++;
            if(lbl_1_bss_58 > lbl_1_bss_54) {
                lbl_1_bss_58 = 1;
            }
            lbl_1_bss_44[1] = 1;
            for(i=1; i<=10; i++) {
                sinv = HuSin(180*(i/10.0));
                HuSprPosSet(lbl_1_bss_11C, 8, 468.0f+(20.0f*sinv), 98);
                if(i == 5) {
                    jR = kR = 0;
                    for(; jR<4; jR++) {
                        Hu3DModelAttrSet(lbl_1_bss_10C[0][jR], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_10C[1][jR], HU3D_ATTR_DISPOFF);
                        if(lbl_1_bss_58 <= jR) {
                            kR = 1;
                        }
                        Hu3DModelAttrReset(lbl_1_bss_10C[kR][jR], HU3D_ATTR_DISPOFF);
                        pos2DR.x = 168.0f+jR*80;
                        pos2DR.y = 98;
                        pos2DR.z = 1600;
                        Hu3D2Dto3D(&pos2DR, HU3D_CAM1, &pos3DR);
                        Hu3DModelPosSetV(lbl_1_bss_10C[kR][jR], &pos3DR);
                        Hu3DModelScaleSet(lbl_1_bss_10C[kR][jR], 0.7f, 0.7f, 0.7f);
                    }
                }
                HuPrcVSleep();
            }
            lbl_1_bss_44[1] = 0;
        }
        if(HuPadBtnDown[0] & PAD_BUTTON_A) {
            HuAudFXPlay(0);
            break;
        }
        if(HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(0);
            return 0;
        }
    }
    HuSprAttrSet(lbl_1_bss_11C, 7, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_11C, 8, HUSPR_ATTR_DISPOFF);
    return 1;
}

// NONMATCHING: scratch register selection only; logic and callee-saved registers match
s32 fn_1_7AF0(void)
{
    s16 slotGrid[5][2];
    s16 slotX[4];
    s16 slotY[4];
    s16 chrNo[4];
    s16 chrSet[4];
    s16 i;
    s16 k;
    s16 j;
    s16 dx;
    s16 dy;
    s16 oldX;
    s16 oldY;
    lbl_1_bss_18 = 1;
    HuSprAttrSet(lbl_1_bss_11C, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_11C, 3, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_11C, 4, HUSPR_ATTR_DISPOFF);
    for(i=0; i<4; i++) {
        chrNo[i] = -1;
        slotX[i] = 0;
        slotY[i] = 0;
        chrSet[i] = 0;
        if(lbl_1_bss_5A[i] != -1) {
            Hu3DMotionShiftSet(lbl_1_bss_EE[lbl_1_bss_5A[i]], lbl_1_bss_8A[lbl_1_bss_5A[i]][0], 0, 8, HU3D_MOTATTR_LOOP);
            lbl_1_data_D4[i] = lbl_1_bss_5A[i];
            lbl_1_bss_34[i] = lbl_1_bss_5A[i];
            Hu3DModelAttrReset(lbl_1_bss_3C[i], HU3D_ATTR_DISPOFF);
        }
    }
restart:
    for(i=0; i<5; i++) {
        for(j=0; j<2; j++) {
            slotGrid[i][j] = 0;
        }
    }
    slotGrid[3][1] = slotGrid[4][1] = 1;
    for(i=0; i<4; i++) {
        HuSprAttrSet(lbl_1_bss_11C, i+15, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(lbl_1_bss_11C, i+11, HUSPR_ATTR_DISPOFF);
        if(chrSet[i] != 0) {
            Hu3DMotionShiftSet(lbl_1_bss_EE[chrNo[i]], lbl_1_bss_8A[chrNo[i]][0], 0, 8, HU3D_MOTATTR_LOOP);
        }
        lbl_1_data_D4[i] = -1;
        lbl_1_bss_34[i] = -1;
    }
    for(i=0; i<lbl_1_bss_58; i++) {
        if(chrNo[i] == -1) {
            chrNo[i] = i;
            slotX[i] = i;
            slotY[i] = 0;
        }
        slotGrid[slotX[i]][slotY[i]] = 1;
        chrSet[i] = 0;
        HuSprAttrReset(lbl_1_bss_11C, i+11, HUSPR_ATTR_DISPOFF);
        HuSprBankSet(lbl_1_bss_11C, i+11, i);
        HuSprPosSet(lbl_1_bss_11C, i+11, 128.0f+(chrNo[i]%5)*80-20.0f, (chrNo[i]/5)*90+200);
    }
    while(1) {
        HuPrcVSleep();
        for(i=0; i<lbl_1_bss_58; i++) {
            if(chrSet[i] == 0) {
                dx = dy = 0;
                if(HuPadDStkRep[i] & PAD_BUTTON_LEFT) {
                    dx = -1;
                }
                if(HuPadDStkRep[i] & PAD_BUTTON_RIGHT) {
                    dx = 1;
                }
                if(HuPadDStkRep[i] & PAD_BUTTON_UP) {
                    dy = -1;
                }
                if(HuPadDStkRep[i] & PAD_BUTTON_DOWN) {
                    dy = 1;
                }
                if(dx != 0 || dy != 0) {
                    HuAudFXPlay(0);
                }
                slotGrid[slotX[i]][slotY[i]] = 0;
                oldX = slotX[i];
                oldY = slotY[i];
                slotX[i] += dx;
                if(slotX[i] < 0) {
                    slotX[i] = 0;
                }
                if(slotX[i] >= 5) {
                    slotX[i] = 4;
                }
                slotY[i] += dy;
                if(slotY[i] < 0) {
                    slotY[i] = 0;
                }
                if(slotY[i] >= 2) {
                    slotY[i] = 1;
                }
                if(slotGrid[slotX[i]][slotY[i]] != 0) {
                    if(dx != 0) {
                        if(dx > 0) {
                            for(j=slotX[i]; j<5; j++) {
                                if(slotGrid[j][slotY[i]] == 0) {
                                    break;
                                }
                            }
                            if(j == 5) {
                                slotX[i] -= dx;
                            } else {
                                slotX[i] = j;
                            }
                        } else {
                            for(j=slotX[i]; j>=0; j--) {
                                if(slotGrid[j][slotY[i]] == 0) {
                                    break;
                                }
                            }
                            if(j < 0) {
                                slotX[i] -= dx;
                            } else {
                                slotX[i] = j;
                            }
                        }
                    } else {
                        slotY[i] -= dy;
                    }
                }
                if(slotGrid[slotX[i]][slotY[i]] != 0) {
                    slotX[i] = oldX;
                    slotY[i] = oldY;
                }
                chrNo[i] = slotX[i]+slotY[i]*5;
                slotGrid[slotX[i]][slotY[i]] = 1;
                HuSprPosSet(lbl_1_bss_11C, i+11, 128.0f+(chrNo[i]%5)*80-20.0f, (chrNo[i]/5)*90+200);
                if(HuPadBtnDown[i] & PAD_BUTTON_A) {
                    HuAudFXPlay(lbl_1_data_2BC[chrNo[i]]);
                    HuSprAttrSet(lbl_1_bss_11C, i+11, HUSPR_ATTR_DISPOFF);
                    HuSprAttrReset(lbl_1_bss_11C, i+15, HUSPR_ATTR_DISPOFF);
                    HuSprBankSet(lbl_1_bss_11C, i+15, i);
                    HuSprPosSet(lbl_1_bss_11C, i+15, 128.0f+(chrNo[i]%5)*80-10.0f, (chrNo[i]/5)*90+210);
                    Hu3DMotionShiftSet(lbl_1_bss_EE[chrNo[i]], lbl_1_bss_8A[chrNo[i]][2], 0, 8, 0);
                    lbl_1_data_D4[i] = chrNo[i];
                    lbl_1_bss_34[i] = chrNo[i];
                    Hu3DModelAttrReset(lbl_1_bss_3C[i], HU3D_ATTR_DISPOFF);
                    chrSet[i] = 1;
                }
                if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(0);
                    for(i=0; i<4; i++) {
                        HuSprAttrSet(lbl_1_bss_11C, i+15, HUSPR_ATTR_DISPOFF);
                        HuSprAttrSet(lbl_1_bss_11C, i+11, HUSPR_ATTR_DISPOFF);
                        lbl_1_data_D4[i] = -1;
                        lbl_1_bss_34[i] = -1;
                        if(chrSet[i] != 0) {
                            Hu3DMotionShiftSet(lbl_1_bss_EE[chrNo[i]], lbl_1_bss_8A[chrNo[i]][0], 0, 8, HU3D_MOTATTR_LOOP);
                        }
                    }
                    return 0;
                }
            }
        }
        for(i=0; i<lbl_1_bss_58; i++) {
            if(chrSet[i] == 0) {
                break;
            }
        }
        if(i == lbl_1_bss_58) {
            break;
        }
    }
    for(k=lbl_1_bss_58; k<4; k++) {
        if(chrNo[k] != -1 && slotGrid[slotX[k]][slotY[k]] != 0) {
            chrNo[k] = -1;
        }
        if(chrNo[k] == -1) {
            for(i=0; i<5; i++) {
                if(slotGrid[i][0] == 0) {
                    chrNo[k] = i;
                    slotX[k] = i;
                    slotY[k] = 0;
                    break;
                }
            }
        }
        slotGrid[slotX[k]][slotY[k]] = 1;
        HuSprAttrReset(lbl_1_bss_11C, k+11, HUSPR_ATTR_DISPOFF);
        HuSprBankSet(lbl_1_bss_11C, k+11, 4);
        HuSprPosSet(lbl_1_bss_11C, k+11, 128.0f+(chrNo[k]%5)*80-20.0f, (chrNo[k]/5)*90+200);
        HuSprAttrSet(lbl_1_bss_11C, k+15, HUSPR_ATTR_DISPOFF);
        while(1) {
            HuPrcVSleep();
            dx = dy = 0;
            if(HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                dx = -1;
            }
            if(HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                dx = 1;
            }
            if(HuPadDStkRep[0] & PAD_BUTTON_UP) {
                dy = -1;
            }
            if(HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
                dy = 1;
            }
            if(dx != 0 || dy != 0) {
                HuAudFXPlay(0);
            }
            slotGrid[slotX[k]][slotY[k]] = 0;
            oldX = slotX[k];
            oldY = slotY[k];
            slotX[k] += dx;
            if(slotX[k] < 0) {
                slotX[k] = 0;
            }
            if(slotX[k] >= 5) {
                slotX[k] = 4;
            }
            slotY[k] += dy;
            if(slotY[k] < 0) {
                slotY[k] = 0;
            }
            if(slotY[k] >= 2) {
                slotY[k] = 1;
            }
            if(slotGrid[slotX[k]][slotY[k]] != 0) {
                if(dx != 0) {
                    if(dx > 0) {
                        for(j=slotX[k]; j<5; j++) {
                            if(slotGrid[j][slotY[k]] == 0) {
                                break;
                            }
                        }
                        if(j == 5) {
                            slotX[k] -= dx;
                        } else {
                            slotX[k] = j;
                        }
                    } else {
                        for(j=slotX[k]; j>=0; j--) {
                            if(slotGrid[j][slotY[k]] == 0) {
                                break;
                            }
                        }
                        if(j < 0) {
                            slotX[k] -= dx;
                        } else {
                            slotX[k] = j;
                        }
                    }
                } else {
                    slotY[k] -= dy;
                }
            }
            if(slotGrid[slotX[k]][slotY[k]] != 0) {
                slotX[k] = oldX;
                slotY[k] = oldY;
            }
            chrNo[k] = slotX[k]+slotY[k]*5;
            slotGrid[slotX[k]][slotY[k]] = 1;
            HuSprPosSet(lbl_1_bss_11C, k+11, 128.0f+(chrNo[k]%5)*80-20.0f, (chrNo[k]/5)*90+200);
            if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                HuAudFXPlay(lbl_1_data_2BC[chrNo[k]]);
                HuSprAttrSet(lbl_1_bss_11C, k+11, HUSPR_ATTR_DISPOFF);
                HuSprAttrReset(lbl_1_bss_11C, k+15, HUSPR_ATTR_DISPOFF);
                HuSprBankSet(lbl_1_bss_11C, k+15, 4);
                HuSprPosSet(lbl_1_bss_11C, k+15, 128.0f+(chrNo[k]%5)*80-10.0f, (chrNo[k]/5)*90+210);
                Hu3DMotionShiftSet(lbl_1_bss_EE[chrNo[k]], lbl_1_bss_8A[chrNo[k]][2], 0, 8, 0);
                lbl_1_data_D4[k] = chrNo[k];
                lbl_1_bss_34[k] = chrNo[k];
                Hu3DModelAttrReset(lbl_1_bss_3C[k], HU3D_ATTR_DISPOFF);
                break;
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                HuAudFXPlay(0);
                HuSprAttrSet(lbl_1_bss_11C, k+11, HUSPR_ATTR_DISPOFF);
                slotGrid[slotX[k]][slotY[k]] = 0;
                for(i=k; i<4; i++) {
                    chrNo[i] = -1;
                }
                k--;
                if(k >= lbl_1_bss_58) {
                    slotGrid[slotX[k]][slotY[k]] = 0;
                }
                Hu3DMotionShiftSet(lbl_1_bss_EE[chrNo[k]], lbl_1_bss_8A[chrNo[k]][0], 0, 8, HU3D_MOTATTR_LOOP);
                lbl_1_data_D4[k] = -1;
                lbl_1_bss_34[k] = -1;
                k = k-1;
                break;
            }
        }
        if(k+1 < lbl_1_bss_58) {
            goto restart;
        }
    }
    for(i=0; i<4; i++) {
        lbl_1_bss_5A[i] = chrNo[i];
    }
    HuPrcChildCreate(fn_1_A6E8, 2000, 4096, 0, HuPrcCurrentGet());
    return 1;
}

s32 fn_1_95B4(void)
{
    s32 rumble;
    s16 side;
    s16 i;
    s32 ret;
    float sinv;
    rumble = GWRumbleFGet();
    HuSprAttrSet(lbl_1_bss_11C, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_11C, 3, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_11C, 4, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_11C, 7, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_11C, 7, 208, 406);
    HuSprAttrReset(lbl_1_bss_11C, 8, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_11C, 8, 368, 406);
    omVibrate(0, 12, 4, 2);
    while(1) {
        HuPrcVSleep();
        if(HuPadDStkRep[0] & (PAD_BUTTON_LEFT|PAD_BUTTON_RIGHT)) {
            HuAudFXPlay(0);
            rumble = (rumble != 0) ? 0 : 1;
            GWRumbleFSet(rumble);
            if(HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                side = 0;
            } else {
                side = 1;
            }
            lbl_1_bss_44[side] = 1;
            for(i=1; i<=10; i++) {
                sinv = HuSin(180*(i/10.0));
                HuSprPosSet(lbl_1_bss_11C, side+7, (288.0f-((side == 0 ? 1 : -1)*80))-(20.0f*sinv*(side == 0 ? 1 : -1)), 406);
                if(i == 5) {
                    omVibrate(0, 12, 4, 2);
                    if(rumble != 0) {
                        HuSprColorSet(lbl_1_bss_11C, 6, 0, 255, 255);
                    } else {
                        HuSprColorSet(lbl_1_bss_11C, 6, 255, 0, 0);
                    }
                    HuSprBankSet(lbl_1_bss_11C, 5, (rumble != 0) ? 0 : 1);
                }
                HuPrcVSleep();
            }
            lbl_1_bss_44[side] = 0;
        }
        if(HuPadBtnDown[0] & PAD_BUTTON_A) {
            HuAudFXPlay(0);
            ret = 1;
            HuSprAttrSet(lbl_1_bss_11C, 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_11C, 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_11C, 4, HUSPR_ATTR_DISPOFF);
            break;
        } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(0);
            ret = 0;
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_11C, 7, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_11C, 8, HUSPR_ATTR_DISPOFF);
    return ret;
}

void fn_1_9A50(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;
    float rotZ;
    s8 stickPos;
    if(lbl_1_bss_0) {
        CRotM[1].y += 0.1f * HuPadStkX[0];
        CRotM[1].x += 0.1f * HuPadStkY[0];
        CZoomM[1] += HuPadTrigL[0] / 2;
        CZoomM[1] -= HuPadTrigR[0] / 2;
        if (CZoomM[1] < 100.0f) {
            CZoomM[1] = 100.0f;
        }
        pos.x = CenterM[1].x + (CZoomM[1] * (HuSin(CRotM[1].y) * HuCos(CRotM[1].x)));
        pos.y = (CenterM[1].y + (CZoomM[1] * -HuSin(CRotM[1].x)));
        pos.z = (CenterM[1].z + (CZoomM[1] * (HuCos(CRotM[1].y) * HuCos(CRotM[1].x))));
        offset.x = CenterM[1].x - pos.x;
        offset.y = CenterM[1].y - pos.y;
        offset.z = CenterM[1].z - pos.z;
        dir.x = (HuSin(CRotM[1].y) * HuSin(CRotM[1].x));
        dir.y = HuCos(CRotM[1].x);
        dir.z = (HuCos(CRotM[1].y) * HuSin(CRotM[1].x));
        rotZ = CRotM[1].z;
        yOfs.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
            + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
            + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));

        yOfs.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
            + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
            + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));

        yOfs.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
            + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
                + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));

        VECCrossProduct(&dir, &offset, &offset);
        VECNormalize(&offset, &offset);
        stickPos = (HuPadSubStkX[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[1].x += 0.05f * (offset.x * stickPos);
            CenterM[1].y += 0.05f * (offset.y * stickPos);
            CenterM[1].z += 0.05f * (offset.z * stickPos);
        }
        VECNormalize(&yOfs, &offset);
        stickPos = -(HuPadSubStkY[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[1].x += 0.05f * (offset.x * stickPos);
            CenterM[1].y += 0.05f * (offset.y * stickPos);
            CenterM[1].z += 0.05f * (offset.z * stickPos);
        }
    }
}

void fn_1_A5B0(void)
{
    s16 dirStat;
    u32 dataDir;
    dataDir = lbl_1_bss_108->dataDir;
    lbl_1_bss_1C = 1;
    lbl_1_bss_20 = 0;
    if(lbl_1_data_2F0 != HU_DATANUM_NONE) {
        HuDataDirClose(lbl_1_data_2F0);
    }
    lbl_1_data_2F0 = dataDir;
    OSReport("Load MiniGame Start!\n");
    dirStat = HuDataDirReadAsync(dataDir);
    while(!HuDataGetAsyncStat(dirStat)) {
        if(lbl_1_bss_20) {
            HuDataDirCancelAsync(dirStat);
            while(!HuDataDirCloseAsync(dirStat)) {
                HuPrcVSleep();
            }
            OSReport("Load MiniGame Canceled!\n");
            lbl_1_bss_1C = 0;
            HuPrcEnd();
            while(1) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    lbl_1_bss_1C = 0;
    OSReport("Load MiniGame Finished!\n");
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

void fn_1_A6E8(void)
{
    s16 i;
    s16 charNo;
    s16 dirStat;
    OSReport("Load Char Motion Start!\n");
    CharDataClose(-1);
    lbl_1_bss_18 = 0;
    lbl_1_bss_14 = 1;
    for(i=0; i<4; i++) {
        charNo = lbl_1_bss_5A[i];
        dirStat = HuDataDirReadAsync(charDataDirTbl[charNo][4]);
        while(!HuDataGetAsyncStat(dirStat)) {
            if(lbl_1_bss_18) {
                HuDataDirCancelAsync(dirStat);
                while(!HuDataDirCloseAsync(dirStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Char Motion Canceled!\n");
                CharDataClose(-1);
                lbl_1_bss_14 = 0;
                HuPrcEnd();
                while(1) {
                    HuPrcVSleep();
                }
            }
            HuPrcVSleep();
        }
        if(lbl_1_bss_18) {
            OSReport("Load Char Motion Canceled!\n");
            CharDataClose(-1);
            lbl_1_bss_14 = 0;
            HuPrcEnd();
            while(1) {
                HuPrcVSleep();
            }
        }
        CharMotionInit(charNo);
    }
    lbl_1_bss_14 = 0;
    OSReport("Load Char Motion Finished!\n");
    HuMemHeapDump(HuMemHeapPtrGet(HEAP_DVD), -1);
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

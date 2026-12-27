#define HU_ORIG_HuAudFXPlayPan // original passes pan as int (no extsh)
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

#include "datanum/mgconst.h"

#include "REL/m570Dll.h"

typedef struct M570CamData_s {
    u8 pad_00[0x9C];
    s32 unk9C; //0x9C
} M570CamData;

typedef struct M570CamParam_s {
    s32 camNo;   //0x00
    s32 flag;    //0x04
    f32 unk08;   //0x08
    f32 unk0C;   //0x0C
    f32 unk10;   //0x10
    f32 unk14;   //0x14 (pos x)
    f32 unk18;   //0x18
    f32 unk1C;   //0x1C
    f32 unk20;   //0x20 (target x)
    f32 unk24;   //0x24
    f32 unk28;   //0x28
    f32 unk2C;   //0x2C (up x)
    f32 unk30;   //0x30
    f32 unk34;   //0x34
    f32 unk38;   //0x38
    f32 unk3C;   //0x3C
    f32 unk40;   //0x40
    f32 unk44;   //0x44
} M570CamParam;

typedef struct M570CamWork_s {
    M570CamParam *cam;  //0x00 (live camera param, first word is the camera number)
    M570CamParam from;  //0x04
    M570CamParam to;    //0x4C
    f32 duration;       //0x94
    f32 elapsed;        //0x98
    s32 flags;          //0x9C (bit 1: active)
} M570CamWork; //size 0xA0

typedef struct M570Flow_s {
    s32 value;      //0x00 (also the jump index in fn_1_3330)
    u32 *table;     //0x04 (flow table / jump table)
    s32 count;      //0x08
    s16 unkC;       //0x0C
    MGTIMER *timer; //0x10
    s32 unk14;      //0x14
    s32 unk18;      //0x18
    s32 unk1C;      //0x1C
    s32 unk20;      //0x20
    s32 unk24;      //0x24
    s32 unk28[0x10]; //0x28
} M570Flow; //size 0x68

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);

void fn_1_120(s16 mode, s16 frameNo);

void fn_1_520(s16 mode, s16 frameNo);

void fn_1_A78(s16 mode, s16 frameNo);

void fn_1_A7C(s16 mode, s16 frameNo);

void fn_1_ABC(s16 mode, s16 frameNo);

void fn_1_D88(s16 arg1, s16 frameNo);

void fn_1_DEC(s16 arg1, s16 frameNo);

void fn_1_F54(s16 arg1, s16 frameNo);

void fn_1_1034(s16 mode, s16 frameNo);

void fn_1_1038(void);

void fn_1_1098(void);

void fn_1_1174(void);

void fn_1_12F0(void);

void fn_1_1354(OMOBJ *arg0);

void fn_1_1464(void);

void fn_1_14A8(OMOBJ *arg0);

void fn_1_15FC(s32 arg0);

void fn_1_1674(OMOBJ *arg0);

s16 fn_1_16D4(Point3d *arg0);

s32 fn_1_17DC(Point3d *arg0);

void fn_1_1864(Point3d *arg0, s16 arg1);

void fn_1_1910(void);
s32 fn_1_1964(M570CamParam *arg0);

void fn_1_1A50(M570CamParam *arg0);

s16 fn_1_1AA0(Point3d *arg0);

void fn_1_1AFC(OMOBJ *arg0);

void fn_1_1F74(M570CamParam *arg0);

void fn_1_2020(M570CamParam *arg0);

void fn_1_2050(f32 *arg0);

void fn_1_2714(M570CamParam *arg0);

void fn_1_2B18(OMOBJ *arg0);
OMOBJ *MgCameraMoveEntry(M570CamParam *arg0, M570CamParam *arg1, f32 farg1);

s32 fn_1_2E30(OMOBJ *arg0);

void fn_1_2E64(OMOBJ *arg0);

void fn_1_2E98(OMOBJ *arg0);

void fn_1_2FE0(M570CamParam *arg0, u32 arg1, u32 arg2);

f32 fn_1_309C(s16 arg0);

f32 fn_1_3220(s16 arg0);

void fn_1_3330(OMOBJ *arg0);

void fn_1_33E0(OMOBJ *obj);

OMOBJ *fn_1_3418(void **arg0);

void MgFlowSet(OMOBJ *arg0, s32 arg1);

void MgFlowNext(OMOBJ *arg0);

s32 fn_1_35B8(OMOBJ *arg0);

s32 fn_1_35D4(OMOBJ *arg0, s32 arg1);

void fn_1_3620(OMOBJ *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_1_3654(OMOBJ *arg0);

void fn_1_3690(OMOBJ *arg0);

void fn_1_36D0(void);

void fn_1_36D4(OMOBJ *arg0);

void fn_1_374C(void);

void fn_1_37B0(OMOBJ *arg0, s16 arg1, s16 arg2);

void fn_1_386C(OMOBJ *arg0);

void fn_1_3920(OMOBJ *arg0);

void fn_1_39D4(OMOBJ *arg0);

void fn_1_3A74(M570PlayerWork *arg0, s16 arg1);

s32 fn_1_3B40(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0);

f32 fn_1_3C64(f32 farg0, f32 farg1, f32 farg2);

s32 fn_1_3DD4(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0);

void fn_1_400C(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3);

f32 fn_1_4084(Point3d *arg0, Point3d *arg1, Point3d *arg2);

s32 fn_1_40C8(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3, Point3d *arg4);


static char lbl_1_data_0[0x2D] = "MgCameraMoveEntry : Camera Number Different\n";
static char lbl_1_data_2D[0x1F] = "MgFlowSet : Value is Max Over\n";
static char lbl_1_data_4C[0x20] = "MgFlowNext : Value is Max Over\n";
static MGSEQ_PARAM lbl_1_data_6C = {
    0,
    0,
    fn_1_120,
    fn_1_520,
    fn_1_A78,
    fn_1_ABC,
    fn_1_D88,
    fn_1_DEC,
    fn_1_F54,
    NULL,
    fn_1_1034,
};

typedef struct {
    Point3d pos;
    Point3d dir;
    GXColor color;
} M570Light;

static M570Light lbl_1_data_94 = { { 0.0f, 300.0f, 0.001f }, { 0.0f, -300.0f, 0.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } };
static Point3d lbl_1_data_B0 = { 0.0f, 1250.0f, 0.0f };
static Point3d lbl_1_data_BC = { 1.0f, 0.0f, 0.0f };
static Point3d lbl_1_data_C8 = { 0.0f, 0.0f, 0.0f };
static f32 lbl_1_data_D4[5] = { 244.0f, 266.0f, 288.0f, 310.0f, 332.0f };
static s32 lbl_1_data_E8[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    -0x3C6A0000,
    0x42C80000,
    0x42480000,
    -0x3E900000,
    0x42B40000,
    0,
    0x43FA0000,
};
static s32 lbl_1_data_130[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    -0x3C6A0000,
    0x42C80000,
    0x42480000,
    -0x3E900000,
    0,
    0,
    0x43FA0000,
};
static s32 lbl_1_data_178[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    0x43960000,
    0x42C80000,
    0x42480000,
    -0x3E900000,
    -0x3D4C0000,
    0,
    0x44160000,
};
static s32 lbl_1_data_1C0[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    0x43960000,
    0x42C80000,
    0x42480000,
    -0x3E900000,
    0,
    0,
    0x44160000,
};
static s32 lbl_1_data_208[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    0,
    0x42C80000,
    -0x3C6A0000,
    -0x3EE00000,
    0,
    0,
    0x43C80000,
};
static s32 lbl_1_data_250[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    0,
    0x43160000,
    0,
    -0x3E900000,
    0,
    0,
    0x447A0000,
};
static s32 lbl_1_data_298[0x12] = {
    1,
    1,
    0x42200000,
    0x41A00000,
    0x45FA0000,
    0,
    0,
    0,
    0,
    0x3F800000,
    0,
    0,
    0x43160000,
    0,
    -0x3E900000,
    0,
    0,
    0x44C80000,
};
static s32 lbl_1_bss_0;
static OMOBJ *lbl_1_bss_4;
static s32 lbl_1_bss_8;
static OMOBJ *lbl_1_bss_C[8];
static s16 lbl_1_bss_2C[5];
static s16 lbl_1_bss_36[5];
static s16 lbl_1_bss_40;
static s32 lbl_1_bss_44;
static s32 lbl_1_bss_48;
static s16 lbl_1_bss_4C;
static s16 lbl_1_bss_4E;
static s16 lbl_1_bss_50;
s16 lbl_1_bss_52;
static M570CamParam lbl_1_bss_54;
static MGTIMER *lbl_1_bss_9C;
static s16 lbl_1_bss_A0[0xE];
static M570CamParam lbl_1_bss_BC;
static s16 lbl_1_bss_104;
HUPROCESS *lbl_1_bss_108;
static const s32 lbl_1_rodata_8C[0xD] = {
    0x7D0000,
    0x7D0001,
    0x7D0002,
    0x7D0003,
    0x7D0004,
    0x7D0005,
    0x7D0006,
    0x7D0007,
    0x7D0008,
    0x7D0009,
    0x7D000A,
    0x7D0018,
    0x7D0018,
}; /* const */
static const u32 lbl_1_rodata_C0[5] = { 0x7D001A, 0x7D001C, 0x7D001E, 0x7D0020, 0x7D0022 };
static const u32 lbl_1_rodata_D4[5] = { 0x7D0019, 0x7D001B, 0x7D001D, 0x7D001F, 0x7D0021 };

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
    lbl_1_bss_108 = omInitObjMan(0xC8, 0x1000);
    lbl_1_bss_104 = -1;
    omGameSysInit(lbl_1_bss_108);
    MgSeqCreatePrio(&lbl_1_data_6C, 0x7D0);
    MgSeqModeHookAdd(4, fn_1_A7C);
    MgSeqModeDelaySet(2, 0x5DC);
}

void fn_1_120(s16 mode, s16 frameNo) {
    s16 temp_r3;
    s32 var_r31;

for (var_r31 = 0; var_r31 < 0xD; var_r31 += 1) {
        lbl_1_bss_A0[var_r31] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_8C[var_r31], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_A0[var_r31], 0x40000001U);
        Hu3DModelPosSet(lbl_1_bss_A0[var_r31], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_A0[var_r31], 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_A0[var_r31], 0);
        Hu3DModelAmbSet(lbl_1_bss_A0[var_r31], 1.0f, 1.0f, 1.0f);
}
    Hu3DModelPosSet(lbl_1_bss_A0[4], 0.0f, 0.0f, -270.0f);
    Hu3DModelAttrReset(lbl_1_bss_A0[0xA], 0x40000001U);
    Hu3DModelAttrSet(lbl_1_bss_A0[0xA], 0x40000002U);
    Hu3DModelAttrSet(lbl_1_bss_A0[0xB], 1U);
    Hu3DModelAttrSet(lbl_1_bss_A0[0xC], 1U);
    Hu3DModelAttrReset(lbl_1_bss_A0[0xB], 0x40000001U);
    Hu3DModelAttrReset(lbl_1_bss_A0[0xC], 0x40000001U);
    Hu3DModelAttrSet(lbl_1_bss_A0[0xB], 0x40000002U);
    Hu3DModelAttrSet(lbl_1_bss_A0[0xC], 0x40000002U);
    Hu3DModelPosSet(lbl_1_bss_A0[0xB], -350.0f, 0.0f, 540.0f);
    Hu3DModelPosSet(lbl_1_bss_A0[0xC], 350.0f, 0.0f, 540.0f);
    fn_1_1964((M570CamParam *) lbl_1_data_E8);
    lbl_1_bss_54 = *(M570CamParam *) lbl_1_data_E8;
    temp_r3 = Hu3DGLightCreateV(&lbl_1_data_94.pos, &lbl_1_data_94.dir, &lbl_1_data_94.color);
    Hu3DGLightStaticSet(temp_r3, 1);
    Hu3DGLightInfinitytSet(temp_r3);
    Hu3DShadowCreate(lbl_1_bss_54.unk08, lbl_1_bss_54.unk0C, lbl_1_bss_54.unk10);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&lbl_1_data_B0, &lbl_1_data_BC, &lbl_1_data_C8);
    Hu3DModelShadowMapSet(lbl_1_bss_A0[3]);
    fn_1_4210();
    lbl_1_bss_50 = 0;
    lbl_1_bss_4E = 0;
    lbl_1_bss_4C = 0;
    lbl_1_bss_52 = -1;
    lbl_1_bss_48 = -1;
    fn_1_56A0();
    fn_1_5A78();
    fn_1_1174();
    MgSeqModeNext();
}

void fn_1_4440(M570PlayerWork *work, s16 motNo); // defined in player.c

// The original inlines fn_1_2E30/fn_1_2E64 at their call sites in the functions below.
static inline s32 CamDoneInl(OMOBJ *arg0) {
    M570CamWork *work = (M570CamWork *) arg0->data;
    if ((work->flags & 2) != 0) {
        return 1;
    }
    return 0;
}

static inline void CamDelInl(OMOBJ *arg0) {
    omDelObjEx(lbl_1_bss_108, arg0);
}

void fn_1_520(s16 mode, s16 frameNo) {
    s32 i;

    if ((WipeCheckEnd() == 0) && (lbl_1_bss_48 == -1)) {
        lbl_1_bss_48 = HuAudSStreamPlay(0x25);
    }
    {
        switch (lbl_1_bss_50) {
        case 0:
            lbl_1_bss_C[0] = MgCameraMoveEntry((M570CamParam *) lbl_1_data_E8, (M570CamParam *) lbl_1_data_130, 120.0f);
            fn_1_4440(lbl_1_bss_1C0, 3);
            lbl_1_bss_50 = 1;
            lbl_1_bss_44 = HuAudFXPlay(0x39C);
            return;
        case 1:
            if (CamDoneInl(lbl_1_bss_C[0]) == 0) {
                CamDelInl(lbl_1_bss_C[0]);
                lbl_1_bss_50 = 2;
                lbl_1_bss_8 = 0;
                return;
            }
            break;
        case 2:
            lbl_1_bss_8 += 1;
            if (lbl_1_bss_8 == 0x1D) {
                WipeCreate(2, 0x81, 0x3C);
            }
            if (lbl_1_bss_8 == 0x1E) {
                lbl_1_bss_C[0] = MgCameraMoveEntry((M570CamParam *) lbl_1_data_178, (M570CamParam *) lbl_1_data_1C0, 120.0f);
                lbl_1_bss_50 = 3;
                WipeCreate(1, 0x81, 0x3C);
                lbl_1_bss_8 = 0;
                return;
            }
            break;
        case 3:
            if (lbl_1_bss_8 == 0) {
                fn_1_4440(lbl_1_bss_1B4[0], 3);
            } else if (lbl_1_bss_8 == 0x14) {
                fn_1_4440(lbl_1_bss_1B4[1], 3);
            } else if (lbl_1_bss_8 == 0x28) {
                fn_1_4440(lbl_1_bss_1B4[2], 3);
            }
            lbl_1_bss_8 += 1;
            if (CamDoneInl(lbl_1_bss_C[0]) == 0) {
                CamDelInl(lbl_1_bss_C[0]);
                lbl_1_bss_50 = 4;
                lbl_1_bss_8 = 0;
                return;
            }
            break;
        case 4:
            lbl_1_bss_8 += 1;
            if (lbl_1_bss_8 == 0x1D) {
                WipeCreate(2, 0x81, 0x3C);
            }
            if (lbl_1_bss_8 == 0x1E) {
                fn_1_1A50((M570CamParam *) lbl_1_data_208);
                lbl_1_bss_50 = 5;
                WipeCreate(1, 0x81, 0x3C);
                fn_1_5E38();
                fn_1_4DC4();
                HuAudFXStop(lbl_1_bss_44);
                lbl_1_bss_8 = 0;
                return;
            }
            break;
        case 5:
            if (WipeCheckEnd() == 0) {
                if (lbl_1_bss_8 == 0) {
                    Hu3DModelAttrReset(lbl_1_bss_A0[0xA], 0x40000002U);
                    Hu3DModelAttrSet(lbl_1_bss_A0[8], 1U);
                    Hu3DModelAttrSet(lbl_1_bss_A0[9], 1U);
                }
                if (Hu3DMotionEndCheck(lbl_1_bss_A0[0xA]) != 0) {
                    lbl_1_bss_C[0] = MgCameraMoveEntry((M570CamParam *) lbl_1_data_208, (M570CamParam *) lbl_1_data_250, 30.0f);
                    lbl_1_bss_50 = 6;
                }
                lbl_1_bss_8 += 1;
                return;
            }
            break;
        case 6:
            if (CamDoneInl(lbl_1_bss_C[0]) == 0) {
                CamDelInl(lbl_1_bss_C[0]);
                lbl_1_bss_50 = 8;
                for (i = 0; i < 4; i++) {
                    fn_1_4440(lbl_1_bss_1C4[i], 4);
                }
                return;
            }
            break;
        default:
            MgSeqModeNext();
            break;
        }
    }
}

void fn_1_A78(s16 mode, s16 frameNo) {

}

void fn_1_A7C(s16 mode, s16 frameNo) {
    lbl_1_bss_50 = 9;
    lbl_1_bss_4C = 0;
    fn_1_12F0();
}

void fn_1_ABC(s16 mode, s16 frameNo) {
    switch (lbl_1_bss_50) {
    case 9:
        if (lbl_1_bss_4C == 0) {
            fn_1_4D2C();
            fn_1_5820(1);
        }
        if (lbl_1_bss_4C++ == 0x14) {
            fn_1_1038();
            lbl_1_bss_44 = HuAudFXPlayVol(0x39C, 0x60);
            fn_1_5F24(1);
            fn_1_15FC(lbl_1_bss_4E);
            lbl_1_bss_50 = 0xA;
            lbl_1_bss_4C = 0;
        }
        break;
    case 10:
        if (lbl_1_bss_4C++ == 0x3C) {
            HuAudFXStop(lbl_1_bss_44);
        }
        if (MgTimerDoneCheck(lbl_1_bss_9C) != 0) {
            lbl_1_bss_50 = 0xB;
            fn_1_5048();
            lbl_1_bss_4C = 0;
        }
        break;
    case 11:
        lbl_1_bss_4C += 1;
        if (lbl_1_bss_4C == 0x5A) {
            lbl_1_bss_4E += 1;
            MgTimerKill(lbl_1_bss_9C);
            fn_1_51A8();
            if ((fn_1_5538() != 0) || (lbl_1_bss_4E == 5)) {
                if (fn_1_5538() != 0) {
                    lbl_1_bss_52 = 0;
                } else {
                    lbl_1_bss_52 = 1;
                    lbl_1_bss_1C0->unk48 = 1;
                    lbl_1_bss_1C0->unk28 = 5;
                    fn_1_4440(lbl_1_bss_1C0, 6);
                }
                fn_1_1098();
                lbl_1_bss_50 = 0xD;
                fn_1_5820(2);
                lbl_1_bss_44 = HuAudFXPlayVol(0x39C, 0x60);
                fn_1_5F24(2);
                fn_1_1464();
                MgSeqModeNext();
            }
        } else if (lbl_1_bss_4C == 0xB4) {
            lbl_1_bss_4C = 0;
            lbl_1_bss_50 = 9;
        }
        break;
    }
}

void fn_1_D88(s16 arg1, s16 frameNo) {
    if ((frameNo == 0) && ((s32) lbl_1_bss_48 != -1)) {
        HuAudSStreamFadeOut(lbl_1_bss_48, 0x64);
    }
    lbl_1_bss_50 = 0xD;
}

void fn_1_DEC(s16 arg1, s16 frameNo) {
    if (frameNo == 0) {
        HuAudFXStop(lbl_1_bss_44);
    }
    switch (lbl_1_bss_50) {
    case 13:
        lbl_1_bss_4 = MgCameraMoveEntry((M570CamParam *) lbl_1_data_250, (M570CamParam *) lbl_1_data_298, 80.0f);
        fn_1_4EF8();
        lbl_1_bss_50 = 0xE;
        break;
    case 14:
        if (CamDoneInl(lbl_1_bss_4) == 0) {
            lbl_1_bss_0 = 0;
            CamDelInl(lbl_1_bss_4);
            lbl_1_bss_50 = 0xF;
            fn_1_5354();
            fn_1_5820(3);
            lbl_1_bss_44 = HuAudFXPlayVol(0x39C, 0x60);
            fn_1_5F24(0x14);
            MgSeqModeNext();
        }
        break;
    }
}

void fn_1_F54(s16 arg1, s16 frameNo) {
    s32 var_r31;

    if (frameNo == 0) {
        lbl_1_bss_50 = 0x11;
    }
    if (frameNo == 0x64) {
for (var_r31 = 0; var_r31 < 4; var_r31 += 1) {
            omVibrate((s16) var_r31, 0x3C, 0xC, 0);
}
        HuAudFXPlay(0x914);
        Hu3DModelAttrReset(lbl_1_bss_A0[0xB], 1U);
        Hu3DModelAttrReset(lbl_1_bss_A0[0xC], 1U);
        Hu3DModelAttrReset(lbl_1_bss_A0[0xB], 0x40000002U);
        Hu3DModelAttrReset(lbl_1_bss_A0[0xC], 0x40000002U);
    }
}

void fn_1_1034(s16 mode, s16 frameNo) {

}

void fn_1_1038(void) {
    lbl_1_bss_9C = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_9C, 0xB4, 0, 0);
    MgTimerModeOnSet(lbl_1_bss_9C, 1);
}

void fn_1_1098(void) {
    s16 sp8[4];
    s32 var_r31;

for (var_r31 = 0; var_r31 < 4; var_r31 += 1) {
        sp8[var_r31] = -1;
        if ((s16) lbl_1_bss_52 == lbl_1_bss_1C4[var_r31]->unk6) {
            sp8[var_r31] = lbl_1_bss_1C4[var_r31]->unk2;
            if (_CheckFlag(0x1000FU) == 0) {
                GwPlayer[var_r31].mgCoinBonus = 0xA;
            }
        }
}
    MgSeqWinnerSet(sp8[0], sp8[1], sp8[2], sp8[3]);
}

void fn_1_1174(void) {
    s32 var_r31;
    s16 temp_r3;

    lbl_1_bss_40 = MgScoreWinCreate(0x84, 0x28);
    MgScoreWinPosSet(lbl_1_bss_40, 288.0f, 420.0f);
    MgScoreWinDispSet(lbl_1_bss_40, 0);
    for (var_r31 = 0; var_r31 < 5; var_r31 += 1) {
        temp_r3 = espEntry(lbl_1_rodata_D4[var_r31], 0x20, 0);
        espDrawNoSet(temp_r3, 0);
        espPosSet(temp_r3, lbl_1_data_D4[var_r31], 420.0f);
        espDispOff(temp_r3);
        lbl_1_bss_2C[var_r31] = temp_r3;
        temp_r3 = espEntry(lbl_1_rodata_C0[var_r31], 0x10, 0);
        espDrawNoSet(temp_r3, 0);
        espPosSet(temp_r3, lbl_1_data_D4[var_r31], 420.0f);
        espDispOff(temp_r3);
        lbl_1_bss_36[var_r31] = temp_r3;
    }
}

void fn_1_12F0(void) {
    s32 var_r31;

    MgScoreWinDispSet(lbl_1_bss_40, 1);
for (var_r31 = 0; var_r31 < 5; var_r31 += 1) {
        espDispOn(lbl_1_bss_2C[var_r31]);
}
}

void fn_1_1354(OMOBJ *arg0) {
    f32 temp_f31;
    s32 var_r30;

    arg0->work[0] += 1;
    temp_f31 = 1.0f - (0.05f * (f32) arg0->work[0]);
    MgScoreWinTPLvlSet(lbl_1_bss_40, temp_f31);
for (var_r30 = 0; var_r30 < 5; var_r30 += 1) {
        espTPLvlSet(lbl_1_bss_2C[var_r30], temp_f31);
        espTPLvlSet(lbl_1_bss_36[var_r30], temp_f31);
}
    if ((u32) arg0->work[0] == 0x14) {
        omDelObjEx(lbl_1_bss_108, arg0);
    }
}

void fn_1_1464(void) {
    omAddObjEx(lbl_1_bss_108, 0x1300, 0U, 0U, -1, fn_1_1354);
}

void fn_1_14A8(OMOBJ *arg0) {
    f32 temp_f31;
    f32 temp_f30;
    s16 temp_r30;

    temp_r30 = (s16) arg0->work[0];
    if ((u32) arg0->work[1] == 0) {
        espDispOn((s16) arg0->work[0]);
    }
    temp_f30 = (f32) sin((3.141592653589793 * (f64) ((90.0f * (f32) arg0->work[1]) / 60.0f)) / 180.0);
    temp_f31 = 1.0f + (2.0f - (2.0f * temp_f30));
    espScaleSet(temp_r30, temp_f31, temp_f31);
    espTPLvlSet(temp_r30, temp_f30);
    arg0->work[1] += 1;
    if ((u32) arg0->work[1] > 0x3CU) {
        omDelObjEx(lbl_1_bss_108, arg0);
    }
}

void fn_1_15FC(s32 arg0) {
    OMOBJ *temp_r3;

    temp_r3 = omAddObjEx(lbl_1_bss_108, 0x1300, 0U, 0U, -1, fn_1_14A8);
    temp_r3->work[0] = (u32) lbl_1_bss_36[arg0];
    temp_r3->work[1] = 0;
}

void fn_1_1674(OMOBJ *arg0) {
    arg0->work[0] -= 1;
    if ((u32) arg0->work[0] == 0) {
        Hu3DParManKill((s16) arg0->work[1]);
        omDelObjEx(lbl_1_bss_108, arg0);
    }
}

static HU3DPARMANPARAM lbl_1_data_2FC = {
    0x1E,
    0,
    100.0f,
    15.0f,
    180.0f,
    { 0.0f, 0.0f, 0.0f },
    1.2f,
    0.98f,
    30.0f,
    1.0f,
    1,
    { { 0xFF, 0xFF, 0xFF, 0x70 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0xFF, 0xFF, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

s16 fn_1_16D4(Point3d *arg0) {
    OMOBJ *temp_r3_2;
    s16 temp_r3;
    void *data;
    ANIMDATA *anim;

    data = HuDataSelHeapReadNum(0x210002, 0x10000000, HEAP_MODEL);
    anim = HuSprAnimRead(data);
    temp_r3 = Hu3DParManCreate(anim, 0x64, &lbl_1_data_2FC);
    Hu3DParManPosSet(temp_r3, arg0->x, arg0->y, arg0->z);
    Hu3DParManVecSet(temp_r3, 0.0f, 0.0f, 1.0f);
    Hu3DParManTimeLimitSet(temp_r3, 0x1E);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(temp_r3), 3);
    temp_r3_2 = omAddObjEx(lbl_1_bss_108, 0x1300, 0U, 0U, -1, fn_1_1674);
    temp_r3_2->work[0] = 0x1E;
    temp_r3_2->work[1] = (u32) ((u32) temp_r3);
    return temp_r3;
}

s32 fn_1_17DC(Point3d *arg0) {
    Point3d pos;
    s32 pan;

    Hu3D3Dto2D(arg0, (s16) lbl_1_bss_54.camNo, &pos);
    pan = 32.0f + (64.0f * (pos.x / 576.0f));
    return pan;
}

void fn_1_1864(Point3d *arg0, s16 arg1) {
    HuAudFXPlayPan(arg1, fn_1_17DC(arg0));
}

void fn_1_1910(void) {
    lbl_1_bss_108 = omInitObjMan(0xC8, 0x1000);
    lbl_1_bss_104 = -1;
    omGameSysInit(lbl_1_bss_108);
}

// NONMATCHING: the copy into the heap block is a struct copy in the asm, written as memcpy here
s32 fn_1_1964(M570CamParam *arg0) {
    s32 temp_r3;

    temp_r3 = (s32) HuMemDirectMallocNum(HEAP_HEAP, 0x48, 0x10000000U);
    *(M570CamParam *) temp_r3 = *arg0;
    Hu3DCameraCreate(arg0->camNo);
    Hu3DCameraViewportSet(arg0->camNo, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(arg0->camNo, arg0->unk08, arg0->unk0C, arg0->unk10, 1.2f);
    fn_1_1A50(arg0);
    return temp_r3;
}

// NONMATCHING-HACK: the original does not inline this into later callers (2B18, 2E98, ...)
#pragma dont_inline on
void fn_1_1A50(M570CamParam *arg0) {
    if (arg0->flag == 1) {
        fn_1_2050((f32 *) arg0);
    }
    Hu3DCameraPosSetV(arg0->camNo, (Point3d *) &arg0->unk14, (Point3d *) &arg0->unk20, (Point3d *) &arg0->unk2C);
}
#pragma dont_inline reset

s16 fn_1_1AA0(Point3d *arg0) {
    s16 temp_r3;

    temp_r3 = Hu3DGLightCreateV(arg0, &arg0[1], (GXColor *) ((u8 *) arg0 + 0x18));
    Hu3DGLightStaticSet(temp_r3, 1);
    Hu3DGLightInfinitytSet(temp_r3);
    return temp_r3;
}

void fn_1_1AFC(OMOBJ *arg0) {
    M570CamParam *temp_r31;

    temp_r31 = (M570CamParam *) arg0->work[0];
    if ((s32) (*HuPadBtn & 0x800) != 0) {
        if ((s32) (*HuPadBtnDown & 0x1000) != 0) {
            *temp_r31 = lbl_1_bss_BC;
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
            fn_1_2714(temp_r31);
            break;
        case 1:
            temp_r31->unk38 = (f32) (temp_r31->unk38 - (0.1f * (f32) (s8) *HuPadStkY));
            temp_r31->unk3C = (f32) (temp_r31->unk3C + (0.1f * (f32) (s8) *HuPadStkX));
            temp_r31->unk44 = (f32) (temp_r31->unk44 - (0.1f * (f32) *HuPadTrigL));
            temp_r31->unk44 = (f32) (temp_r31->unk44 + (0.1f * (f32) *HuPadTrigR));
            fn_1_2050((f32 *) temp_r31);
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

void fn_1_1F74(M570CamParam *arg0) {
    OMOBJ *temp_r3;

    temp_r3 = omAddObjEx(lbl_1_bss_108, 0x4000, 0U, 0U, -1, fn_1_1AFC);
    temp_r3->work[0] = (u32) (arg0);
    if (arg0->flag == 0) {
        temp_r3->work[1] = 0;
    } else {
        temp_r3->work[1] = 1;
    }
    lbl_1_bss_BC = *arg0;
}

void fn_1_2020(M570CamParam *arg0) {
    lbl_1_bss_BC = *arg0;
}

void fn_1_2050(f32 *arg0) {
    Point3d sp8;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f64 temp_f24;
    f64 temp_f25;

    temp_f30 = arg0[0xE];
    temp_f29 = arg0[0xF];
    temp_f31 = arg0[0x10];
    temp_f24 = cos((3.141592653589793 * (f64) temp_f30) / 180.0);
    arg0[5] = (f32) ((f64) arg0[0xB] + ((f64) arg0[0x11] * (sin((3.141592653589793 * (f64) temp_f29) / 180.0) * temp_f24)));
    arg0[6] = (f32) ((f64) arg0[0xC] + ((f64) arg0[0x11] * -sin((3.141592653589793 * (f64) temp_f30) / 180.0)));
    temp_f24 = cos((3.141592653589793 * (f64) temp_f30) / 180.0);
    arg0[7] = (f32) ((f64) arg0[0xD] + ((f64) arg0[0x11] * (cos((3.141592653589793 * (f64) temp_f29) / 180.0) * temp_f24)));
    PSVECSubtract((const Vec *) &arg0[5], (const Vec *) &arg0[0xB], (Vec *) &sp8);
    PSVECNormalize((const Vec *) &sp8, (Vec *) &sp8);
    temp_f24 = sin((3.141592653589793 * (f64) temp_f30) / 180.0);
    temp_f28 = (f32) (sin((3.141592653589793 * (f64) temp_f29) / 180.0) * temp_f24);
    temp_f27 = (f32) cos((3.141592653589793 * (f64) temp_f30) / 180.0);
    temp_f24 = sin((3.141592653589793 * (f64) temp_f30) / 180.0);
    temp_f26 = (f32) (cos((3.141592653589793 * (f64) temp_f29) / 180.0) * temp_f24);
    temp_f24 = (f64) sp8.y * sin((3.141592653589793 * (f64) temp_f31) / 180.0);
    temp_f25 = (f64) temp_f26 * (((f64) (sp8.x * sp8.z) * (1.0 - cos((3.141592653589793 * (f64) temp_f31) / 180.0))) + temp_f24);
    temp_f24 = (f64) sp8.z * sin((3.141592653589793 * (f64) temp_f31) / 180.0);
    temp_f24 = (f64) temp_f27 * (((f64) (sp8.x * sp8.y) * (1.0 - cos((3.141592653589793 * (f64) temp_f31) / 180.0))) - temp_f24);
    arg0[8] = (f32) (((f64) temp_f28 * ((f64) (sp8.x * sp8.x) + ((f64) (1.0f - (sp8.x * sp8.x)) * cos((3.141592653589793 * (f64) temp_f31) / 180.0)))) + temp_f24 + temp_f25);
    temp_f24 = (f64) sp8.x * sin((3.141592653589793 * (f64) temp_f31) / 180.0);
    temp_f25 = (f64) temp_f26 * (((f64) (sp8.y * sp8.z) * (1.0 - cos((3.141592653589793 * (f64) temp_f31) / 180.0))) - temp_f24);
    temp_f24 = (f64) sp8.z * sin((3.141592653589793 * (f64) temp_f31) / 180.0);
    temp_f24 = (f64) temp_f28 * (((f64) (sp8.x * sp8.y) * (1.0 - cos((3.141592653589793 * (f64) temp_f31) / 180.0))) + temp_f24);
    arg0[9] = (f32) (((f64) temp_f27 * ((f64) (sp8.y * sp8.y) + ((f64) (1.0f - (sp8.y * sp8.y)) * cos((3.141592653589793 * (f64) temp_f31) / 180.0)))) + temp_f24 + temp_f25);
    temp_f24 = (f64) sp8.x * sin((3.141592653589793 * (f64) temp_f31) / 180.0);
    temp_f24 = (f64) temp_f27 * (((f64) (sp8.y * sp8.z) * (1.0 - cos((3.141592653589793 * (f64) temp_f31) / 180.0))) + temp_f24);
    temp_f25 = (f64) sp8.y * sin((3.141592653589793 * (f64) temp_f31) / 180.0);
    temp_f25 = ((f64) temp_f28 * (((f64) (sp8.x * sp8.z) * (1.0 - cos((3.141592653589793 * (f64) temp_f31) / 180.0))) - temp_f25)) + temp_f24;
    arg0[0xA] = (f32) (((f64) temp_f26 * ((f64) (sp8.z * sp8.z) + ((f64) (1.0f - (sp8.z * sp8.z)) * cos((3.141592653589793 * (f64) temp_f31) / 180.0)))) + temp_f25);
    PSVECNormalize((const Vec *) &arg0[8], (Vec *) &arg0[8]);
}

static inline f32 M570Sqrtf(f32 x) {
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

void fn_1_2714(M570CamParam *arg0) {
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
    arg0->unk44 = M570Sqrtf((temp_f30 * temp_f30) + ((temp_f31 * temp_f31) + (temp_f29 * temp_f29)));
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

void fn_1_2B18(OMOBJ *arg0) {
    f32 temp_f31;
    M570CamParam *temp_r31;
    M570CamParam *temp_r30;
    M570CamParam *temp_r29;
    M570CamWork *temp_r28;

    temp_r28 = (M570CamWork *) arg0->data;
    if ((temp_r28->flags & 2) != 0) {
        temp_r30 = temp_r28->cam;
        temp_r31 = &temp_r28->from;
        temp_r29 = &temp_r28->to;
        temp_r28->elapsed = temp_r28->elapsed + 1.0f;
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
        fn_1_1A50(temp_r30);
    }
}

OMOBJ *MgCameraMoveEntry(M570CamParam *arg0, M570CamParam *arg1, f32 farg1) {
    OMOBJ *temp_r29;
    M570CamWork *temp_r31;

    if (arg0->camNo != arg1->camNo) {
        OSReport(lbl_1_data_0);
        // NONMATCHING: ORIGINAL BUG: the original has no return value here (returns leftover r3); NULL is the safe value
        return NULL;
    }
    temp_r29 = omAddObjEx(lbl_1_bss_108, 0x2000, 0U, 0U, -1, fn_1_2B18);
    temp_r29->data = HuMemDirectMallocNum(HEAP_HEAP, 0xA0, 0x10000000U);
    temp_r31 = (M570CamWork *) temp_r29->data;
    temp_r31->duration = farg1;
    temp_r31->elapsed = 0.0f;
    temp_r31->cam = arg0;
    temp_r31->from = *arg0;
    temp_r31->to = *arg1;
    temp_r31->flags = 3;
    if (arg0->flag == 1) {
        fn_1_2050((f32 *) &temp_r31->from);
        fn_1_2050((f32 *) &temp_r31->to);
    }
    return temp_r29;
}

s32 fn_1_2E30(OMOBJ *arg0) {
    M570CamWork *temp_r31;

    temp_r31 = (M570CamWork *) arg0->data;
    if ((temp_r31->flags & 2) != 0) {
        return 1;
    }
    return 0;
}

void fn_1_2E64(OMOBJ *arg0) {
    omDelObjEx(lbl_1_bss_108, arg0);
}

void fn_1_2E98(OMOBJ *arg0) {
    s32 temp_r29;
    M570CamParam *temp_r30;

    temp_r30 = (M570CamParam *) arg0->data;
    temp_r29 = arg0->work[1];
    if ((u32) arg0->work[0] == 0) {
        fn_1_1A50((M570CamParam *) arg0->work[2]);
        omDelObjEx(lbl_1_bss_108, arg0);
        return;
    }
    temp_r30->unk2C = (f32) ((((M570CamParam *) arg0->work[2])->unk2C + (f32) (s32) frandmod(temp_r29 * 2)) - (f32) temp_r29);
    temp_r30->unk30 = (f32) ((((M570CamParam *) arg0->work[2])->unk30 + (f32) (s32) frandmod(temp_r29 * 2)) - (f32) temp_r29);
    fn_1_1A50(temp_r30);
    arg0->work[0] -= 1;
}

void fn_1_2FE0(M570CamParam *arg0, u32 arg1, u32 arg2) {
    OMOBJ *temp_r31;
    M570CamParam *temp_r30;

    temp_r31 = omAddObjEx(lbl_1_bss_108, 0x2000, 0U, 0U, -1, fn_1_2E98);
    temp_r31->data = HuMemDirectMallocNum(HEAP_HEAP, 0x48, 0x10000000U);
    temp_r30 = (M570CamParam *) temp_r31->data;
    temp_r31->work[0] = arg1;
    temp_r31->work[1] = arg2;
    *temp_r30 = *arg0;
    temp_r31->work[2] = (u32) (arg0);
}

f32 fn_1_309C(s16 arg0) {
    f32 dist;

    dist = (f32) (((s8) HuPadStkX[arg0] * (s8) HuPadStkX[arg0]) + ((s8) HuPadStkY[arg0] * (s8) HuPadStkY[arg0]));
    return M570Sqrtf(dist);
}

f32 fn_1_3220(s16 arg0) {
    f32 var_f31;

    var_f31 = (f32) ((180.0 * (atan2((f64) (f32) (s8) HuPadStkY[arg0], (f64) (f32) (s8) HuPadStkX[arg0]) / 3.141592653589793)) - 90.0);
    if (var_f31 < 0.0f) {
        var_f31 += 360.0f;
    }
    return var_f31;
}

typedef struct M570JumpWork_s {
    s32 unk0;   //0x00 (index into the table)
    void **unk4; //0x04 (function table)
} M570JumpWork;

// NONMATCHING: only the load order of unk4/unk0 differs (same table[index] call, same args)
void fn_1_3330(OMOBJ *arg0) {
    M570JumpWork *temp_r31;

    temp_r31 = (M570JumpWork *) arg0->data;
    if (omSysExitReq != 0) {
        if (lbl_1_bss_104 != -1) {
            HuAudFadeOut(0x3E8);
            lbl_1_bss_104 = -1;
        }
        arg0->objFunc = fn_1_33E0;
        WipeCreate(2, 6, 0x3C);
        return;
    }
    ((void (*)(OMOBJ *, void **)) temp_r31->unk4[temp_r31->unk0])(arg0, temp_r31->unk4);
}

void fn_1_33E0(OMOBJ *obj) {
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

OMOBJ *fn_1_3418(void **arg0) {
    OMOBJ *temp_r30;
    s32 i;
    s32 count;
    M570Flow *temp_r31;

    for (count = 0; arg0[count] != NULL; count++) {
    }
    temp_r30 = omAddObjEx(lbl_1_bss_108, 0x2000, 0U, 0U, -1, fn_1_3330);
    temp_r30->data = HuMemDirectMallocNum(HEAP_HEAP, 0x68, 0x10000000U);
    temp_r31 = (M570Flow *) temp_r30->data;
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
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    if (arg1 >= temp_r31->count) {
        OSReport(lbl_1_data_2D);
        return;
    }
    temp_r31->value = arg1;
}

void MgFlowNext(OMOBJ *arg0) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    if (temp_r31->value == (temp_r31->count - 1)) {
        OSReport(lbl_1_data_4C);
        return;
    }
    temp_r31->value = temp_r31->value + 1;
}

s32 fn_1_35B8(OMOBJ *arg0) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    return temp_r31->value;
}

s32 fn_1_35D4(OMOBJ *arg0, s32 arg1) {
    M570Flow *tmp = (M570Flow *) arg0->data;
    M570Flow *temp_r31 = (M570Flow *) arg0->data;
    s32 v = temp_r31->value;
    s32 v2 = v;
    if (arg1 == v2) {
        return 1;
    }
    return 0;
}

void fn_1_3620(OMOBJ *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    temp_r31->unk14 = arg1;
    temp_r31->unk18 = arg2 * 0x3C;
    temp_r31->unk1C = arg3 * 0x3C;
    temp_r31->unk20 = arg4 * 0x3C;
}

void fn_1_3654(OMOBJ *arg0) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    MgTimerDoneCheck(temp_r31->timer);
}

void fn_1_3690(OMOBJ *arg0) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    if (temp_r31->timer->stopF == 0) {
        temp_r31->timer->stopF = 1;
        temp_r31->timer->mode = 1;
    }
}

void fn_1_36D0(void) {

}

void fn_1_36D4(OMOBJ *arg0) {
    if (WipeCheckEnd() == 0) {
        MgFlowNext(arg0);
    }
}

void fn_1_374C(void) {
    if (lbl_1_bss_104 != -1) {
        HuAudFadeOut(0x3E8);
        lbl_1_bss_104 = -1;
    }
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_37B0(OMOBJ *arg0, s16 arg1, s16 arg2) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    if (temp_r31->unkC == -1) {
        temp_r31->unkC = GameMesCreate(arg1, arg2);
        return;
    }
    if (GameMesStatGet(temp_r31->unkC) == 0) {
        temp_r31->unkC = -1;
        MgFlowNext(arg0);
    }
}

void fn_1_386C(OMOBJ *arg0) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    if (temp_r31->unkC == -1) {
        temp_r31->unkC = GameMesCreate(2, 0);
        return;
    }
    if (GameMesStatGet(temp_r31->unkC) == 0) {
        temp_r31->unkC = -1;
        MgFlowNext(arg0);
    }
}

void fn_1_3920(OMOBJ *arg0) {
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    if (temp_r31->unkC == -1) {
        temp_r31->unkC = GameMesCreate(2, 1);
        return;
    }
    if (GameMesStatGet(temp_r31->unkC) == 0) {
        temp_r31->unkC = -1;
        MgFlowNext(arg0);
    }
}

void fn_1_39D4(OMOBJ *arg0) {
    M570Flow *temp_r30;
    M570Flow *temp_r31;

    temp_r31 = (M570Flow *) arg0->data;
    temp_r31->timer = MgTimerCreate(temp_r31->unk14);
    MgTimerParamSet(temp_r31->timer, temp_r31->unk18, temp_r31->unk1C, temp_r31->unk20);
    MgTimerModeOnSet(temp_r31->timer, 1);

    temp_r30 = (M570Flow *) arg0->data;
    if (temp_r30->value == (temp_r30->count - 1)) {
        OSReport(lbl_1_data_4C);
        return;
    }
    temp_r30->value = temp_r30->value + 1;
}

void fn_1_3A74(M570PlayerWork *arg0, s16 arg1) {
    arg0->unk0 = arg1;
    arg0->unk2 = GwPlayerConf[arg1].charNo;
    arg0->unk4 = GwPlayerConf[arg1].padNo;
    arg0->unk6 = GwPlayerConf[arg1].grp;
    arg0->unkC = GwPlayerConf[arg1].type;
    arg0->unk8 = GwPlayerConf[arg1].dif;
    arg0->unk28 = 0;
    arg0->pos.x = arg0->pos.y = arg0->pos.z = 0.0f;
    arg0->rot.x = arg0->rot.y = arg0->rot.z = 0.0f;
}

s32 fn_1_3B40(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0) {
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

f32 fn_1_3C64(f32 farg0, f32 farg1, f32 farg2) {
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

s32 fn_1_3DD4(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0) {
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

void fn_1_400C(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3) {
    Point3d sp1C;
    Point3d sp10;

    PSVECSubtract(arg2, arg1, &sp1C);
    PSVECSubtract(arg1, arg0, &sp10);
    PSVECCrossProduct(&sp1C, &sp10, arg3);
    PSVECNormalize(arg3, arg3);
}

f32 fn_1_4084(Point3d *arg0, Point3d *arg1, Point3d *arg2) {
    Point3d sp14;

    PSVECSubtract(arg2, arg1, &sp14);
    return PSVECDotProduct(arg0, &sp14);
}

s32 fn_1_40C8(Point3d *arg0, Point3d *arg1, Point3d *arg2, Point3d *arg3, Point3d *arg4) {
    Point3d sp28;
    f32 f1, f2;

    PSVECSubtract(arg3, arg2, &sp28);
    f1 = fn_1_4084(arg0, arg1, arg2);
    f2 = fn_1_4084(arg0, arg3, arg2);
    if (f2 == 0.0f) {
        return 0;
    }
    PSVECScale(&sp28, &sp28, f1 / f2);
    PSVECAdd(arg2, &sp28, arg4);
    return 1;
}

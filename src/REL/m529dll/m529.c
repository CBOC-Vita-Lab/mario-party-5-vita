// TODO(shared header): include/game/audio.h, include/game/charman.h
// The original code compiles as if CharFXPlayPan takes an int charNo and
// CharModelVoicePanSet takes an int pan, so redeclare them locally.
#define CharFXPlayPan CharFXPlayPan_hdr
#define CharModelVoicePanSet CharModelVoicePanSet_hdr
#include <humath.h>
#include <math.h>

#include "game/frand.h"
#include "game/hsfex.h"

#include "REL/m529dll.h"

extern Vec lbl_1_bss_2F4;
extern Vec lbl_1_bss_300;
extern Vec lbl_1_bss_30C;
extern Vec lbl_1_bss_318;
extern s32 lbl_1_bss_224;
extern s32 lbl_1_bss_228;
extern Vec lbl_1_bss_234[4];
extern Vec lbl_1_bss_264[4];
extern Vec lbl_1_bss_294[4];
extern Vec lbl_1_bss_2C4[4];

void fn_1_67B0(float var_f30, Vec *arg0, Vec *arg1, Vec *arg2)
{
    float var_f31;

    if (1.0f < var_f30) {
        var_f30 = 1.0f;
    }
    var_f31 = HuSin(90.0f * var_f30) * HuSin(90.0f * var_f30);
    arg2->x = arg0->x + (var_f31 * (arg1->x - arg0->x));
    arg2->y = arg0->y + (var_f31 * (arg1->y - arg0->y));
    arg2->z = arg0->z + (var_f31 * (arg1->z - arg0->z));
}

void fn_1_690C(Vec *arg0, Vec *arg1, Vec *arg2)
{
    Hu3DCameraPosSetV(1, arg0, arg1, arg2);
    lbl_1_bss_318 = *arg0;
    lbl_1_bss_300 = *arg2;
}

s32 fn_1_6998(float var_f27, Vec *arg0)
{
    Vec sp18;
    Vec spC;
    float var_f31;
    float var_f30;
    float var_f29;
    float var_f28;

    var_f31 = var_f27;
    if (1.0f < var_f31) {
        var_f31 = 1.0f;
    }
    var_f29 = HuSin(90.0f * var_f31) * HuSin(90.0f * var_f31);
    sp18.x = lbl_1_bss_318.x + (var_f29 * (lbl_1_bss_30C.x - lbl_1_bss_318.x));
    sp18.y = lbl_1_bss_318.y + (var_f29 * (lbl_1_bss_30C.y - lbl_1_bss_318.y));
    sp18.z = lbl_1_bss_318.z + (var_f29 * (lbl_1_bss_30C.z - lbl_1_bss_318.z));
    var_f30 = var_f27;
    if (1.0f < var_f30) {
        var_f30 = 1.0f;
    }
    var_f28 = HuSin(90.0f * var_f30) * HuSin(90.0f * var_f30);
    spC.x = lbl_1_bss_300.x + (var_f28 * (lbl_1_bss_2F4.x - lbl_1_bss_300.x));
    spC.y = lbl_1_bss_300.y + (var_f28 * (lbl_1_bss_2F4.y - lbl_1_bss_300.y));
    spC.z = lbl_1_bss_300.z + (var_f28 * (lbl_1_bss_2F4.z - lbl_1_bss_300.z));
    Hu3DCameraPosSetV(1, &sp18, arg0, &spC);
    if (1.0f <= var_f27) {
        return 1;
    }
    lbl_1_bss_224 = 1;
    return 0;
}

s32 fn_1_6CCC(float var_f27, Vec *arg0)
{
    Vec sp18;
    Vec spC;
    s32 i;
    float var_f31;
    float var_f30;
    float var_f29;
    float var_f28;

    for (i = 0; i < 4; i++) {
        var_f31 = var_f27;
        if (1.0f < var_f31) {
            var_f31 = 1.0f;
        }
        var_f29 = HuSin(90.0f * var_f31) * HuSin(90.0f * var_f31);
        sp18.x = lbl_1_bss_2C4[i].x + (var_f29 * (lbl_1_bss_294[i].x - lbl_1_bss_2C4[i].x));
        sp18.y = lbl_1_bss_2C4[i].y + (var_f29 * (lbl_1_bss_294[i].y - lbl_1_bss_2C4[i].y));
        sp18.z = lbl_1_bss_2C4[i].z + (var_f29 * (lbl_1_bss_294[i].z - lbl_1_bss_2C4[i].z));
        var_f30 = var_f27;
        if (1.0f < var_f30) {
            var_f30 = 1.0f;
        }
        var_f28 = HuSin(90.0f * var_f30) * HuSin(90.0f * var_f30);
        spC.x = lbl_1_bss_264[i].x + (var_f28 * (lbl_1_bss_234[i].x - lbl_1_bss_264[i].x));
        spC.y = lbl_1_bss_264[i].y + (var_f28 * (lbl_1_bss_234[i].y - lbl_1_bss_264[i].y));
        spC.z = lbl_1_bss_264[i].z + (var_f28 * (lbl_1_bss_234[i].z - lbl_1_bss_264[i].z));
        Hu3DCameraPosSetV(1 << i, &sp18, arg0, &spC);
    }
    if (1.0f <= var_f27) {
        return 1;
    }
    lbl_1_bss_224 = 1;
    return 0;
}

float fn_1_70B0(float var_f29, float arg1, float arg2)
{
    float var_f31;
    float var_f30;

    var_f31 = fmod(arg1 - var_f29, 360.0);
    if (0.0f > var_f31) {
        var_f31 += 360.0f;
    }
    if (180.0f < var_f31) {
        var_f31 -= 360.0f;
    }
    var_f30 = fmod(var_f29 + (var_f31 * arg2), 360.0);
    if (0.0f > var_f30) {
        var_f30 += 360.0f;
    }
    return var_f30;
}

void fn_1_71B4(s32 arg0)
{
    if (lbl_1_bss_228 >= 0) {
        if (arg0 < 0) {
            arg0 = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_228, arg0);
    }
    lbl_1_bss_228 = -1;
}

void fn_1_7220(s16 arg0, char *arg1, Vec *arg2)
{
    Mtx sp10;

    Hu3DModelObjMtxGet(arg0, arg1, sp10);
    arg2->x = sp10[0][3];
    arg2->y = sp10[1][3];
    arg2->z = sp10[2][3];
}

u32 fn_1_7278(u32 arg0, u32 arg1)
{
    return arg0 + frandmod(arg1 - arg0);
}

s32 fn_1_72B4(Vec *arg0, Vec *arg1, float arg2, float arg3)
{
    if ((((arg1->x - arg0->x) * (arg1->x - arg0->x)) + ((arg1->z - arg0->z) * (arg1->z - arg0->z))) < ((arg2 + arg3) * (arg2 + arg3))) {
        return 1;
    }
    return 0;
}

s32 fn_1_7314(Vec *arg0, s32 arg1, s32 arg2)
{
    Vec sp10;
    s32 var_r31;

    Hu3D3Dto2D(arg0, 1, &sp10);
    var_r31 = arg1 + ((sp10.x / 576.0f) * (arg2 - arg1));
    return var_r31;
}

s32 fn_1_73D8(Vec *arg0, s32 arg1, s32 arg2)
{
    Vec sp10;
    s32 var_r31;

    Hu3D3Dto2D(arg0, 1, &sp10);
    var_r31 = arg1 + ((sp10.y / 480.0f) * (arg2 - arg1));
    return var_r31;
}


#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"

#undef CharFXPlayPan
#undef CharModelVoicePanSet
s32 CharFXPlayPan(int charNo, s16 seId, s16 pan);
void CharModelVoicePanSet(s16 charNo, int pan);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Per-player work, allocated 0xD0 bytes in each player object's data
typedef struct M529Work_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ f32 unk68;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ Vec unk84;
    /* 0x90 */ Vec unk90;
    /* 0x9C */ f32 unk9C;
    /* 0xA0 */ f32 unkA0;
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ Vec unkAC;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ s32 unkC0;
    /* 0xC4 */ s32 unkC4;
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ s32 unkCC;
} M529Work;

// HUD work, allocated 0x1C bytes in fn_1_5204
typedef struct M529Hud_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ MGSCORE *unk4;
    /* 0x08 */ MGSCORE *unk8;
    /* 0x0C */ MGSCORE *unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 unk18;
} M529Hud;

typedef struct M529ModelCache_s {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ s16 unk4;
} M529ModelCache;

typedef struct M529Node_s {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ struct M529Node_s *unk4;
    /* 0x8 */ struct M529Node_s *unk8;
} M529Node;


void fn_1_5E0(OMOBJ *obj);
void fn_1_B98(OMOBJ *obj);
void fn_1_1780(OMOBJ *obj);
void fn_1_187C(OMOBJ *obj);
void fn_1_1C8C(OMOBJ *obj);
void fn_1_2714(OMOBJ *obj);
void fn_1_2B70(OMOBJ *obj);
void fn_1_2BEC(OMOBJ *obj);
void fn_1_3CE0(void);
void fn_1_4048(void);
void fn_1_4290(OMOBJ *obj);
void fn_1_4370(OMOBJ *obj);
s32 fn_1_444C(OMOBJ *obj);
s32 fn_1_4488(OMOBJ *obj);
void fn_1_44C4(OMOBJ *obj);
void fn_1_4780(OMOBJ *obj);
u16 fn_1_4F10(OMOBJ *obj);
u16 fn_1_500C(OMOBJ *obj);
u16 fn_1_5084(OMOBJ *obj);
u16 fn_1_5170(OMOBJ *obj);
s32 fn_1_51B4(s32 arg0, s32 arg1);
void fn_1_5204(OMOBJ *obj);
void fn_1_553C(OMOBJ *obj);
void fn_1_5680(s16 arg0);
void fn_1_57BC(void);
s32 fn_1_5960(s32 arg0);
s32 fn_1_59BC(s32 arg0);
void fn_1_5A84(Vec *arg0, Vec *arg1);
s32 fn_1_6334(s32 arg0);
void fn_1_63E4(void);
void ObjectSetup(void);


s32 lbl_1_data_0 = -1;
GXColor lbl_1_data_4 = { 0xFF, 0xFF, 0xFF, 0xFF };
u32 lbl_1_data_8[8] = {
    0x8C0000,
    0x8C0001,
    0x8C0002,
    0x870043,
    0x8C0006,
    0x8C0007,
    0x8C0038,
    0x8C003A,
};
Vec lbl_1_data_28[4] = {
    { -470.0f, 0.0f, 300.0f },
    { -145.0f, 0.0f, 300.0f },
    { 145.0f, 0.0f, 300.0f },
    { 470.0f, 0.0f, 300.0f },
};
Vec lbl_1_data_58[4] = {
    { -265.0f, 0.0f, 500.0f },
    { -115.0f, 0.0f, 500.0f },
    { 115.0f, 0.0f, 500.0f },
    { 265.0f, 0.0f, 500.0f },
};
Vec lbl_1_data_88[4] = {
    { -470.0f, 250.0f, 300.0f },
    { -145.0f, 0.0f, 300.0f },
    { 145.0f, 250.0f, 300.0f },
    { 470.0f, 0.0f, 300.0f },
};
Vec lbl_1_data_B8[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 270.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 270.0f, 0.0f },
};
Vec lbl_1_data_E8[2] = { { -470.0f, 0.0f, 300.0f }, { 145.0f, 0.0f, 300.0f } };
Vec lbl_1_data_100 = { 0.0f, 4.0f, 200.0f };
Vec lbl_1_data_10C = { -1300.0f, -350.0f, -2500.0f };
Vec lbl_1_data_118 = { 0.0f, 30.0f, 0.0f };
Vec lbl_1_data_124[4] = {
    { -600.0f, 600.0f, 600.0f },
    { 0.0f, 600.0f, 600.0f },
    { 0.0f, 0.0f, 600.0f },
    { -600.0f, 0.0f, 600.0f },
};
Vec lbl_1_data_154[4] = {
    { 0.0f, 600.0f, 600.0f },
    { 600.0f, 600.0f, 600.0f },
    { 600.0f, 0.0f, 600.0f },
    { 0.0f, 0.0f, 600.0f },
};
Vec lbl_1_data_184[4] = {
    { -350.0f, 200.0f, 600.0f },
    { 0.0f, 200.0f, 600.0f },
    { 0.0f, 50.0f, 600.0f },
    { -350.0f, 50.0f, 600.0f },
};
Vec lbl_1_data_1B4[4] = {
    { 0.0f, -135.0f, 0.0f },
    { 0.0f, 135.0f, 0.0f },
    { 0.0f, 45.0f, 0.0f },
    { 0.0f, -45.0f, 0.0f },
};
Vec lbl_1_data_1E4[4] = {
    { 0.0f, 200.0f, 600.0f },
    { 350.0f, 200.0f, 600.0f },
    { 350.0f, 50.0f, 600.0f },
    { 0.0f, 50.0f, 600.0f },
};
Vec lbl_1_data_214[4] = {
    { 0.0f, -135.0f, 0.0f },
    { 0.0f, 135.0f, 0.0f },
    { 0.0f, 45.0f, 0.0f },
    { 0.0f, -45.0f, 0.0f },
};
s32 lbl_1_data_244[14] = {
    0x570000,
    0x570001,
    0x570003,
    0x570002,
    0x570004,
    0x570005,
    0x57000A,
    0x570006,
    0x570007,
    0x570008,
    0x570009,
    0x57000E,
    0x57000E,
    0x57000C,
};
// camera position + up, followed by target
Vec lbl_1_data_27C[2] = { { 0.0f, 10.0f, -100.0f }, { 0.0f, 1.0f, 0.0f } };
Vec lbl_1_data_294 = { -210.0f, 120.0f, -500.0f };
Vec lbl_1_data_2A0[2] = { { 0.0f, 500.0f, 1720.0f }, { 0.0f, 1.0f, 0.0f } };
Vec lbl_1_data_2B8 = { 0.0f, 200.0f, -500.0f };
Vec lbl_1_data_2C4[2] = { { 1618.0f, 1121.0f, 2276.0f }, { 0.0f, 1.0f, 0.0f } };
Vec lbl_1_data_2DC = { -100.0f, 200.0f, 300.0f };
Vec lbl_1_data_2E8[2] = { { 0.0f, 919.0f, 2529.0f }, { 0.0f, 1.0f, 0.0f } };
Vec lbl_1_data_300 = { 0.0f, 50.0f, -100.0f };
OMCAMERAVIEW lbl_1_data_30C = { { -150.0f, 120.0f, -500.0f }, { 0.0f, 11.4f, 0.0f }, 465.0f };
OMCAMERAVIEW lbl_1_data_328 = { { 0.0f, 200.0f, -500.0f }, { -7.7f, -0.0f, 0.0f }, 2240.2f };
OMCAMERAVIEW lbl_1_data_344 = { { -100.0f, 200.0f, 300.0f }, { -19.4f, 41.0f, 0.0f }, 2775.7f };
OMCAMERAVIEW lbl_1_data_360 = { { 0.0f, 50.0f, -100.0f }, { -18.3f, -0.0f, 0.0f }, 2768.9f };
Vec lbl_1_data_37C = { 0.0f, 4000.0f, 6000.0f };
struct {
    Vec v;
    s32 unk;
} lbl_1_data_388 = { { 0.0f, 0.0f, 0.0f }, -1 };
Vec lbl_1_data_398 = { 0.0f, 4000.0f, 300.0f };
Vec lbl_1_data_3A4 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_3B0 = { 0.0f, 0.0f, 0.0f };

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_C;
s32 lbl_1_bss_10;
MGTIMER *lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20[2];
s32 lbl_1_bss_28;
s32 lbl_1_bss_2C;
s16 lbl_1_bss_30;
s16 lbl_1_bss_32;
s16 lbl_1_bss_34;
f32 lbl_1_bss_38;
f32 lbl_1_bss_3C;
s16 lbl_1_bss_40;
f32 lbl_1_bss_44[4];
Vec lbl_1_bss_54[4];
s16 lbl_1_bss_84[4];
f32 lbl_1_bss_8C[4];
Vec lbl_1_bss_9C[4];
s16 lbl_1_bss_CC[4];
s32 lbl_1_bss_D4;
s16 lbl_1_bss_D8;
s32 lbl_1_bss_DC;
s32 lbl_1_bss_E0;
s32 lbl_1_bss_E4;
s32 lbl_1_bss_E8;
s16 lbl_1_bss_EC[14];
f32 lbl_1_bss_108;
OMOBJ *lbl_1_bss_10C;
OMOBJ *lbl_1_bss_110;
OMOBJ *lbl_1_bss_114;
OMOBJ *lbl_1_bss_118;
OMOBJ **lbl_1_bss_11C;
M529ModelCache lbl_1_bss_120[32];
f32 lbl_1_bss_220;
s32 lbl_1_bss_224;
s32 lbl_1_bss_228;
s16 lbl_1_bss_22C;
s16 lbl_1_bss_22E;
s32 lbl_1_bss_230;
Vec lbl_1_bss_234[4];
Vec lbl_1_bss_264[4];
Vec lbl_1_bss_294[4];
Vec lbl_1_bss_2C4[4];
Vec lbl_1_bss_2F4;
Vec lbl_1_bss_300;
Vec lbl_1_bss_30C;
Vec lbl_1_bss_318;
HUPROCESS *lbl_1_bss_324;
M529Node lbl_1_bss_328;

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
    int i;
    OMOBJ *obj;

    lbl_1_bss_22E = -1;
    lbl_1_bss_22C = -1;
    lbl_1_bss_228 = -1;
    lbl_1_bss_20[0] = 0;
    lbl_1_bss_20[1] = 0;
    lbl_1_bss_1C = -1;
    lbl_1_bss_DC = 0;
    OSReport("******* M529 ObjectSetup *********\n");
    lbl_1_bss_324 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_324);
    lbl_1_bss_230 = 0;
    lbl_1_bss_18 = GWMgRecordGet(6);
    lbl_1_bss_220 = -1.0f;
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
    omCameraViewSet(&lbl_1_data_30C);
    lbl_1_bss_10C = omAddObjEx(lbl_1_bss_324, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_10C->work[0] = 1;
    lbl_1_bss_28 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_28, &lbl_1_data_37C, &lbl_1_data_388.v);
    Hu3DGLightStaticSet(lbl_1_bss_28, 1);
    Hu3DGLightColorSet(lbl_1_bss_28, lbl_1_data_4.r, lbl_1_data_4.g, lbl_1_data_4.b, lbl_1_data_4.a);
    Hu3DGLightInfinitytSet(lbl_1_bss_28);
    Hu3DShadowCreate(20.0f, 20.0f, 30000.0f);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DShadowTPLvlSet(0.8f);
    Hu3DShadowPosSet(&lbl_1_data_398, &lbl_1_data_3A4, &lbl_1_data_3B0);
    omMakeGroupEx(lbl_1_bss_324, 0, 4);
    lbl_1_bss_11C = omGetGroupMemberListEx(lbl_1_bss_324, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_324, 0x64, 1, 8, 0, fn_1_5E0);
        lbl_1_bss_11C[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xD0, 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_118 = omAddObjEx(lbl_1_bss_324, 0x65, 14, 0, -1, fn_1_1C8C);
    lbl_1_bss_118->work[0] = 1000;
    lbl_1_bss_114 = omAddObjEx(lbl_1_bss_324, 0x67, 8, 0, -1, fn_1_2714);
    lbl_1_bss_114->work[0] = 0;
    lbl_1_bss_114->work[1] = 0;
    lbl_1_bss_108 = 0.0f;
    lbl_1_bss_110 = omAddObjEx(lbl_1_bss_324, 0x66, 0, 0, -1, fn_1_5204);
    lbl_1_bss_14 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_14, 0x708, 0, 0);
    lbl_1_bss_10 = -1;
    lbl_1_bss_C = -1;
    lbl_1_bss_8 = -1;
}

void fn_1_5E0(OMOBJ *obj)
{
    M529Work *work;
    int i;

    work = obj->data;
    work->unk14 = obj->work[0];
    work->unk28 = GwPlayerConf[work->unk14].charNo;
    work->unk18 = work->unk24 = GwPlayerConf[work->unk14].grp;
    work->unk2C = GwPlayerConf[work->unk14].padNo;
    work->unk8 = 0x7D0;
    work->unkC = 0;
    work->unk4 = 0;
    work->unk10 = 0;
    work->unk38 = 0;
    work->unk3C = 0;
    work->unk40 = 0;
    work->unk44 = 0;
    work->unk48 = 0;
    work->unk4C = 0;
    work->unk50 = 30;
    work->unk54 = 0;
    work->unk58 = 0;
    work->unk5C = 0;
    work->unk60 = 0;
    work->unk64 = 0;
    work->unk68 = 0.0f;
    work->unk7C = -1;
    work->unk80 = 0;
    work->unkAC.x = work->unkAC.y = work->unkAC.z = 0.0f;
    work->unk90.x = work->unk90.y = work->unk90.z = 0.0f;
    work->unk74 = 60;
    work->unk70 = 60;
    work->unk78 = 0;
    work->unk6C = 0;
    if (work->unk18 == 0) {
        work->unk0 = 0xBB8;
        work->unk20 = 1;
    }
    else if (work->unk18 == 1) {
        work->unk0 = 0xBB9;
        work->unk20 = 0;
    }
    else if (work->unk18 == 2) {
        work->unk0 = 0xBBA;
        work->unk20 = 3;
    }
    else if (work->unk18 == 3) {
        work->unk0 = 0xBBB;
        work->unk20 = 2;
    }
    for (i = 0; i < 4; i++) {
        if (i != work->unk14 && work->unk20 == GwPlayerConf[i].grp) {
            work->unk1C = i;
            break;
        }
    }
    work->unkB8 = GwPlayerConf[work->unk14].dif;
    work->unkC4 = 0;
    switch (work->unkB8) {
        case 0:
            work->unkC8 = 35;
            work->unkCC = 55;
            work->unkC4 = work->unkC8;
            work->unkC0 = 10;
            work->unkBC = 10;
            break;
        case 1:
            work->unkC8 = 20;
            work->unkCC = 50;
            work->unkC4 = work->unkC8;
            work->unkC0 = 20;
            work->unkBC = 5;
            break;
        case 2:
            work->unkC8 = 8;
            work->unkCC = 40;
            work->unkC4 = work->unkC8;
            work->unkC0 = 15;
            work->unkBC = 40;
            break;
        case 3:
            work->unkC8 = 1;
            work->unkCC = 25;
            work->unkC4 = work->unkC8;
            work->unkC0 = 50;
            work->unkBC = 50;
            break;
    }
    obj->mdlId[0] = CharModelCreate(work->unk28, 2);
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharModelStepFxSet(work->unk28, 0);
    for (i = 0; i < 8; i++) {
        obj->mtnId[i] = CharMotionCreate(work->unk28, lbl_1_data_8[i]);
        CharMotionSet(work->unk28, obj->mtnId[i]);
    }
    CharModelAttrSet(work->unk28, 1);
    CharModelAttrSet(work->unk28, 0x40000001);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    CharMotionSet(work->unk28, obj->mtnId[0]);
    CharEffectLayerSet(2);
    if (work->unk0 == 0xBB8 || work->unk0 == 0xBBA) {
        work->unkA4 = 0.0f;
    }
    else {
        work->unkA4 = 270.0f;
        CharMotionSet(work->unk28, obj->mtnId[6]);
        CharMotionSpeedSet(work->unk28, 0.0f);
        CharMotionTimeSet(work->unk28, 0.0f);
    }
    work->unkA8 = 0.0f;
    work->unk84.x = 0.0f;
    work->unk84.y = 0.0f;
    work->unk84.z = 0.0f;
    work->unk9C = 0.0f;
    obj->trans.x = work->unk84.x = lbl_1_data_28[work->unk18].x;
    obj->trans.y = work->unk84.y = lbl_1_data_28[work->unk18].y;
    obj->trans.z = work->unk84.z = lbl_1_data_28[work->unk18].z;
    omSetTra(obj, work->unk84.x, work->unk84.y, work->unk84.z);
    omSetRot(obj, 0.0f, work->unkA4, 0.0f);
    CharModelAttrReset(work->unk28, 1);
    CharMotionDataClose(work->unk28);
    obj->objFunc = fn_1_B98;
}

// NONMATCHING: temp register choice (r3 vs r0) and CharModelVoicePanSet pan extsh differ
void fn_1_B98(OMOBJ *obj)
{
    M529Work *work;
    int mot;

    work = obj->data;
    switch (work->unk8) {
        case 0x7D0:
            if (lbl_1_bss_118->work[0] >= 0x3EC) {
                work->unk8++;
            }
            break;
        case 0x7D1:
            if (lbl_1_bss_118->work[0] == 0x3EC) {
                if (work->unk0 == 0xBB8 || work->unk0 == 0xBBA) {
                    if (GwPlayerConf[work->unk14].type != 0) {
                        work->unk30 = fn_1_500C(obj);
                        work->unk34 = fn_1_4F10(obj);
                    }
                    else {
                        work->unk30 = HuPadBtn[work->unk2C];
                        work->unk34 = HuPadBtnDown[work->unk2C];
                    }
                    fn_1_187C(obj);
                }
                else {
                    if (GwPlayerConf[work->unk14].type != 0) {
                        work->unk34 = 0;
                        work->unk34 = fn_1_5084(obj);
                    }
                    else {
                        work->unk34 = 0;
                        work->unk34 = HuPadBtnDown[work->unk2C];
                    }
                    if ((((work->unk34 & 0x40) == 0) || ((work->unk34 & 0x20) == 0)) && work->unk34 != 0) {
                        if ((work->unk34 & 0x40) != 0) {
                            if (work->unk7C == 1 || work->unk7C == -1) {
                                work->unk74 = lbl_1_bss_E8 - work->unk78;
                                work->unk78 = lbl_1_bss_E8;
                                work->unk7C = 0;
                                fn_1_1780(obj);
                            }
                        }
                        else if ((work->unk34 & 0x20) != 0 && (work->unk7C == 0 || work->unk7C == -1)) {
                            work->unk74 = lbl_1_bss_E8 - work->unk78;
                            work->unk78 = lbl_1_bss_E8;
                            work->unk7C = 1;
                            fn_1_1780(obj);
                        }
                    }
                    if (lbl_1_bss_E8 - work->unk78 >= 0x3D) {
                        work->unk80 = 1;
                    }
                    fn_1_4780(obj);
                }
            }
            if (lbl_1_bss_118->work[0] >= 0x3ED) {
                work->unk8 = 0x7D2;
            }
            break;
        case 0x7D2:
            if (work->unk0 == 0xBB8 || work->unk0 == 0xBBA) {
                CharModelAttrReset(work->unk28, 1);
                if (fn_1_444C(obj) != 0) {
                    fn_1_44C4(obj);
                }
                mot = 0;
                if (work->unk4 != mot) {
                    work->unk4 = mot;
                    CharMotionShiftSet(work->unk28, obj->mtnId[work->unk4], 0.0f, 8.0f, 0x40000001);
                }
            }
            else if (fn_1_4488(obj) != 0) {
                fn_1_4780(obj);
            }
            else if (work->unk0 == 0xBB9) {
                if (lbl_1_bss_10 != -1) {
                    HuAudFXStop(lbl_1_bss_10);
                    lbl_1_bss_10 = -1;
                }
            }
            else if (lbl_1_bss_C != -1) {
                HuAudFXStop(lbl_1_bss_C);
                lbl_1_bss_C = -1;
            }
            if (lbl_1_bss_118->work[0] >= 0x3EE) {
                work->unk8 = 0x7D3;
                work->unk4 = 0;
                CharMotionShiftSet(work->unk28, obj->mtnId[0], 0.0f, 8.0f, 0x40000001);
            }
            break;
        case 0x7D3:
            work->unkA4 = fn_1_70B0(work->unkA4, 0.0f, 0.5f);
            if (lbl_1_bss_118->work[0] >= 0x3EF) {
                work->unk8 = 0x7D4;
            }
            break;
        case 0x7D4:
            mot = 2;
            if (work->unk4 != mot) {
                work->unk4 = mot;
                CharMotionShiftSet(work->unk28, obj->mtnId[work->unk4], 0.0f, 8.0f, 0x40000001);
            }
            if (lbl_1_bss_118->work[0] == 0x3F0) {
                work->unk8 = 0x7D5;
                work->unk4 = 0;
                CharMotionShiftSet(work->unk28, obj->mtnId[0], 0.0f, 8.0f, 0x40000001);
            }
            else if (lbl_1_bss_118->work[0] == 0x3F1) {
                work->unk8 = 0x7D6;
                work->unk4 = 0;
                CharMotionShiftSet(work->unk28, obj->mtnId[0], 0.0f, 8.0f, 0x40000001);
            }
            else {
                work->unkAC.x = (lbl_1_data_58[work->unk18].x - lbl_1_data_28[work->unk18].x) / 80.0f;
                work->unkAC.y = (lbl_1_data_58[work->unk18].y - lbl_1_data_28[work->unk18].y) / 80.0f;
                work->unkAC.z = (lbl_1_data_58[work->unk18].z - lbl_1_data_28[work->unk18].z) / 80.0f;
                work->unk84.x += work->unkAC.x;
                work->unk84.y += work->unkAC.y;
                work->unk84.z += work->unkAC.z;
            }
            break;
        case 0x7D5:
            if (lbl_1_bss_118->work[0] == 0x3F1) {
                work->unk8 = 0x7D6;
            }
            break;
        case 0x7D6:
            if (lbl_1_bss_118->work[0] >= 0x3F1) {
                work->unk8 = 0x7D7;
                if (work->unk0 == 0xBB9 || work->unk0 == 0xBB8) {
                    if (lbl_1_bss_1C == 0) {
                        work->unk4 = 4;
                        if (lbl_1_bss_4 == -1) {
                            lbl_1_bss_4 = HuAudFXPlay(0x794);
                        }
                    }
                    else {
                        work->unk4 = 5;
                        if (lbl_1_bss_1C == 2 && work->unk14 == 0) {
                            CharFXPlayPan(work->unk28, 0x200, fn_1_7314(&work->unk84, 32, 96));
                        }
                    }
                    CharMotionShiftSet(work->unk28, obj->mtnId[work->unk4], 0.0f, 8.0f, 0);
                }
                else {
                    if (lbl_1_bss_1C == 1) {
                        work->unk4 = 4;
                        if (lbl_1_bss_0 == -1) {
                            lbl_1_bss_0 = HuAudFXPlay(0x795);
                        }
                    }
                    else {
                        work->unk4 = 5;
                        if (lbl_1_bss_1C == 2) {
                            CharFXPlayPan(work->unk28, 0x200, fn_1_7314(&work->unk84, 32, 96));
                        }
                    }
                    CharMotionShiftSet(work->unk28, obj->mtnId[work->unk4], 0.0f, 8.0f, 0);
                }
            }
            break;
        case 0x7D7:
            work->unkA4 = fn_1_70B0(work->unkA4, 0.0f, 0.4f);
            break;
        case 0x7D8:
            break;
        default:
            OSReport("*** player mode error(%d)!!\n", work->unk8);
            break;
    }
    if (work->unk8 > 0x7D2) {
        CharModelVoicePanSet(work->unk28, fn_1_7314(&work->unk84, 32, 96));
    }
    omSetTra(obj, work->unk84.x, work->unk84.y, work->unk84.z);
    omSetRot(obj, 0.0f, work->unkA4, 0.0f);
}

void fn_1_1780(OMOBJ *obj)
{
    M529Work *work;

    work = obj->data;
    if (work->unk74 >= 1 && work->unk74 <= 7) {
        work->unk80 = 5;
        work->unk54 = 1;
    }
    else if (work->unk74 >= 8 && work->unk74 <= 20) {
        work->unk80 = 4;
        work->unk54 = 1;
    }
    else if (work->unk74 >= 21 && work->unk74 <= 40) {
        work->unk80 = 3;
        work->unk54 = 1;
    }
    else if (work->unk74 >= 41 && work->unk74 <= 59) {
        work->unk80 = 2;
        work->unk54 = 1;
    }
    else {
        work->unk80 = 1;
        work->unk54 = 0;
    }
    if (work->unk80 != 1 && work->unk64 >= work->unk70) {
        work->unk60 = 0;
    }
}

void fn_1_187C(OMOBJ *obj)
{
    M529Work *work;
    int mot;

    work = obj->data;
    if (work->unkC == 0 || work->unkC == 2) {
        if (work->unkC == 2) {
            work->unk10++;
            if (work->unk10 > 120) {
                work->unkC = 0;
                work->unk10 = 0;
            }
        }
        if ((work->unk34 & 0x100) != 0 && work->unk40 == 0) {
            work->unk3C = 1;
        }
        fn_1_44C4(obj);
    }
    else if (work->unkC == 1) {
        mot = 7;
        if (work->unk4 != mot) {
            work->unk4 = mot;
            CharMotionShiftSet(work->unk28, obj->mtnId[work->unk4], 0.0f, 8.0f, 0x40000001);
            if (work->unk0 == 0xBB8) {
                Hu3DMotionTimeSet(lbl_1_bss_EC[11], 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_EC[11], 1.0f);
                HuAudFXPlay(0x792);
                CharFXPlayPan(work->unk28, 0x1FD, fn_1_7314(&work->unk84, 32, 96));
            }
            else {
                Hu3DMotionTimeSet(lbl_1_bss_EC[12], 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_EC[12], 1.0f);
                HuAudFXPlay(0x793);
                CharFXPlayPan(work->unk28, 0x1FD, fn_1_7314(&work->unk84, 32, 96));
            }
            omVibrate(work->unk14, 12, 12, 0);
        }
        work->unk10++;
        if (work->unk10 > 30) {
            work->unkC = 2;
            work->unk10 = 0;
            mot = 0;
            if (work->unk4 != mot) {
                work->unk4 = mot;
                CharMotionShiftSet(work->unk28, obj->mtnId[work->unk4], 0.0f, 8.0f, 0x40000001);
            }
        }
    }
    if (work->unkC == 1 || work->unkC == 2) {
        work->unk4C++;
        if ((work->unk4C & 1) == 0) {
            CharModelAttrSet(work->unk28, 1);
        }
        else {
            CharModelAttrReset(work->unk28, 1);
        }
        if (work->unk0 == 0xBB8) {
            if (Hu3DMotionEndCheck(11) != 0) {
                Hu3DMotionSpeedSet(lbl_1_bss_EC[11], 0.0f);
                Hu3DMotionTimeSet(lbl_1_bss_EC[11], 0.0f);
            }
        }
        else if (Hu3DMotionEndCheck(12) != 0) {
            Hu3DMotionSpeedSet(lbl_1_bss_EC[12], 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_EC[12], 0.0f);
        }
    }
    else {
        work->unk4C = 0;
        CharModelAttrReset(work->unk28, 1);
    }
}

void fn_1_1C8C(OMOBJ *obj)
{
    s32 i;

    lbl_1_bss_EC[5] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[5], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_EC[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_EC[5], 0x40000001);
    Hu3DModelPosSet(lbl_1_bss_EC[5], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_EC[5], 0.0f, 0.0f, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_EC[5], 0.02f);
    lbl_1_bss_EC[6] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[6], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_EC[6], 1);
    Hu3DModelAttrSet(lbl_1_bss_EC[6], 0x40000001);
    Hu3DModelRotSet(lbl_1_bss_EC[6], lbl_1_data_118.x, lbl_1_data_118.y, lbl_1_data_118.z);
    Hu3DModelPosSet(lbl_1_bss_EC[6], lbl_1_data_10C.x, lbl_1_data_10C.y, lbl_1_data_10C.z);
    lbl_1_bss_EC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[0], 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_EC[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_EC[0], 0);
    Hu3DMotionSpeedSet(lbl_1_bss_EC[0], 0.0f);
    Hu3DMotionTimeSet(lbl_1_bss_EC[0], 0.0f);
    Hu3DModelShadowMapSet(lbl_1_bss_EC[0]);
    Hu3DModelPosSet(lbl_1_bss_EC[0], lbl_1_data_100.x, lbl_1_data_100.y, lbl_1_data_100.z);
    Hu3DModelRotSet(lbl_1_bss_EC[0], 0.0f, 0.0f, 0.0f);
    lbl_1_bss_2C = Hu3DMotionMaxTimeGet(lbl_1_bss_EC[0]);
    lbl_1_bss_E4 = 0;
    lbl_1_bss_E0 = lbl_1_bss_2C;
    lbl_1_bss_D8 = Hu3DJointMotion(lbl_1_bss_EC[0], HuDataSelHeapReadNum(0x57000B, 0x10000000, HEAP_MODEL));
    lbl_1_bss_D4 = 0;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_EC[i + 7] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[i + 7], 0x10000000, HEAP_MODEL));
        Hu3DModelShadowMapSet(lbl_1_bss_EC[i + 7]);
        Hu3DModelAttrSet(lbl_1_bss_EC[i + 7], 1);
        Hu3DModelLayerSet(lbl_1_bss_EC[i + 7], 1);
        Hu3DModelPosSet(lbl_1_bss_EC[i + 7], lbl_1_data_E8[i].x, lbl_1_data_E8[i].y, lbl_1_data_E8[i].z);
        Hu3DModelRotSet(lbl_1_bss_EC[i + 7], 0.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_EC[i + 11] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[i + 11], 0x10000000, HEAP_MODEL));
        Hu3DModelShadowMapSet(lbl_1_bss_EC[i + 11]);
        Hu3DModelAttrSet(lbl_1_bss_EC[i + 11], 1);
        Hu3DModelLayerSet(lbl_1_bss_EC[i + 11], 2);
        Hu3DModelPosSet(lbl_1_bss_EC[i + 11], lbl_1_data_E8[i].x, lbl_1_data_E8[i].y, lbl_1_data_E8[i].z);
        Hu3DModelRotSet(lbl_1_bss_EC[i + 11], 0.0f, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_EC[i + 11], 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_EC[i + 11], 0.0f);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_EC[i + 1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[i + 1], 0x10000000, HEAP_MODEL));
        Hu3DModelShadowSet(lbl_1_bss_EC[i + 1]);
        Hu3DModelAttrSet(lbl_1_bss_EC[i + 1], 1);
        Hu3DModelAttrSet(lbl_1_bss_EC[i + 1], 0x40000001);
        Hu3DModelLayerSet(lbl_1_bss_EC[i + 1], 4);
        Hu3DMotionSpeedSet(lbl_1_bss_EC[i + 1], 0.0f);
        Hu3DModelPosSet(lbl_1_bss_EC[i + 1], lbl_1_data_88[i].x, lbl_1_data_88[i].y, lbl_1_data_88[i].z);
        Hu3DModelRotSet(lbl_1_bss_EC[i + 1], lbl_1_data_B8[i].x, lbl_1_data_B8[i].y, lbl_1_data_B8[i].z);
        Hu3DMotionSpeedSet(lbl_1_bss_EC[i + 1], 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_EC[i + 1], 0.0f);
    }
    Hu3DModelAttrReset(lbl_1_bss_EC[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_EC[6], 1);
    Hu3DModelAttrReset(lbl_1_bss_EC[0], 1);
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_EC[i + 7], 1);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_EC[i + 11], 1);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_EC[i + 1], 1);
    }
    lbl_1_bss_38 = 90.0f;
    lbl_1_bss_3C = 0.0f;
    lbl_1_bss_40 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[13], 0x10000000, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_40, 0.0f, lbl_1_bss_3C + 470.0 * sin(M_PI * lbl_1_bss_38 / 180.0), 0.0f);
    Hu3DModelRotSet(lbl_1_bss_40, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_40, 0x40000001);
    Hu3DModelShadowSet(lbl_1_bss_40);
    lbl_1_bss_E8 = 0;
    WipeCreate(1, 5, 60);
    obj->objFunc = fn_1_2BEC;
}

void fn_1_2714(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_CC[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[9], 0x10000000, HEAP_MODEL));
        Hu3DModelShadowSet(lbl_1_bss_CC[i]);
        Hu3DModelAttrSet(lbl_1_bss_CC[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_CC[i], 0x40000001);
        lbl_1_bss_9C[i].x = lbl_1_data_124[i].x;
        lbl_1_bss_9C[i].y = lbl_1_data_124[i].y;
        lbl_1_bss_9C[i].z = lbl_1_data_124[i].z;
        Hu3DModelPosSet(lbl_1_bss_84[i], lbl_1_bss_9C[i].x, lbl_1_bss_9C[i].y, lbl_1_bss_9C[i].z);
        Hu3DModelRotSet(lbl_1_bss_CC[i], lbl_1_data_1B4[i].x, lbl_1_data_1B4[i].y, lbl_1_data_1B4[i].z);
        lbl_1_bss_8C[i] = 0.5f * i;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_84[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_244[10], 0x10000000, HEAP_MODEL));
        Hu3DModelShadowSet(lbl_1_bss_84[i]);
        Hu3DModelAttrSet(lbl_1_bss_84[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_84[i], 0x40000001);
        lbl_1_bss_54[i].x = lbl_1_data_154[i].x;
        lbl_1_bss_54[i].y = lbl_1_data_154[i].y;
        lbl_1_bss_54[i].z = lbl_1_data_154[i].z;
        Hu3DModelPosSet(lbl_1_bss_84[i], lbl_1_bss_54[i].x, lbl_1_bss_54[i].y, lbl_1_bss_54[i].z);
        Hu3DModelRotSet(lbl_1_bss_84[i], lbl_1_data_214[i].x, lbl_1_data_214[i].y, lbl_1_data_214[i].z);
        lbl_1_bss_44[i] = 0.5f * i;
    }
    lbl_1_bss_4 = -1;
    lbl_1_bss_0 = -1;
    obj->objFunc = fn_1_2B70;
}

void fn_1_2B70(OMOBJ *obj)
{
    switch (obj->work[0]) {
        case 0:
            break;
        case 1:
            if (obj->work[1] > 60) {
                obj->work[0] = 2;
                obj->work[1] = 0;
            }
            else {
                fn_1_3CE0();
                obj->work[1]++;
            }
            break;
        case 2:
            break;
    }
    fn_1_4048();
}

// NONMATCHING: register allocation (original keeps extra register temps r17-r21; coin-bonus inline temps and players[] base differ)
void fn_1_2BEC(OMOBJ *obj)
{
    volatile s16 sp18;
    volatile s16 sp16;
    volatile s16 sp12;
    M529Work *players[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_11C[i]->data;
    }
    if (omSysExitReq != 0) {
        WipeCreate(2, 6, 60);
        HuAudSeqAllFadeOut(1000);
        HuAudSStreamAllFadeOut(1000);
        fn_1_63E4();
        obj->objFunc = fn_1_4370;
    }
    switch (obj->work[0]) {
        case 0x3E8:
            lbl_1_bss_108 += 1.0f;
            if (15.0f <= lbl_1_bss_108) {
                obj->work[0]++;
                lbl_1_bss_108 = 0.0f;
                lbl_1_bss_30C = lbl_1_data_2A0[0];
                lbl_1_bss_2F4 = lbl_1_data_2B8;
                Hu3DMotionSpeedSet(lbl_1_bss_EC[0], 1.0f);
                lbl_1_data_0 = HuAudFXPlay(0x797);
            }
            break;
        case 0x3E9:
            if (lbl_1_bss_108 == 0.0f) {
                omCameraViewMoveSimple(&lbl_1_data_328, 60);
            }
            lbl_1_bss_108 += 1.0f;
            if (60.0f <= lbl_1_bss_108) {
                obj->work[0]++;
                lbl_1_bss_108 = 0.0f;
                lbl_1_bss_30C = lbl_1_data_2C4[0];
                lbl_1_bss_2F4 = lbl_1_data_2DC;
            }
            break;
        case 0x3EA:
            if (lbl_1_bss_108 == 0.0f) {
                omCameraViewMoveSimple(&lbl_1_data_344, 80);
            }
            lbl_1_bss_108 += 1.0f;
            if (80.0f <= lbl_1_bss_108) {
                obj->work[0]++;
                lbl_1_bss_108 = 0.0f;
            }
            if (lbl_1_bss_108 > 40.0f) {
                lbl_1_bss_38 -= 0.85f;
                if (lbl_1_bss_38 < 0.0f) {
                    lbl_1_bss_38 = 0.0f;
                }
            }
            break;
        case 0x3EB:
            lbl_1_bss_38 -= 0.85f;
            if (lbl_1_bss_38 < 0.0f) {
                lbl_1_bss_38 = 0.0f;
            }
            if (lbl_1_bss_22E < 0) {
                lbl_1_bss_22E = GameMesCreate(2, 0);
                if (lbl_1_bss_228 < 0) {
                    lbl_1_bss_228 = HuAudSStreamPlay(0x3C);
                }
            }
            else if (GameMesStatGet(lbl_1_bss_22E) == 0) {
                obj->work[0]++;
                lbl_1_bss_22E = -1;
                MgTimerModeOnSet(lbl_1_bss_14, 1);
            }
            break;
        case 0x3EC:
            lbl_1_bss_E8++;
            if (MgTimerDoneCheck(lbl_1_bss_14) != 0) {
                obj->work[0] = 0x3ED;
                lbl_1_bss_108 = 0.0f;
                if (lbl_1_bss_20[0] > lbl_1_bss_20[1]) {
                    lbl_1_bss_1C = 0;
                }
                else if (lbl_1_bss_20[0] < lbl_1_bss_20[1]) {
                    lbl_1_bss_1C = 1;
                }
                else {
                    lbl_1_bss_1C = 2;
                }
            }
            break;
        case 0x3ED:
            if (lbl_1_bss_22E < 0) {
                lbl_1_bss_22E = GameMesCreate(2, 1);
                HuAudSStreamFadeOut(lbl_1_bss_228, 100);
                lbl_80288A28 = lbl_1_bss_230;
            }
            else if (GameMesStatGet(lbl_1_bss_22E) == 0) {
                obj->work[0] = 0x3EE;
                lbl_1_bss_22E = -1;
                lbl_1_bss_108 = 0.0f;
            }
            break;
        case 0x3EE:
            lbl_1_bss_108 += 1.0f;
            if (30.0f <= lbl_1_bss_108) {
                obj->work[0] = 0x3EF;
                lbl_1_bss_108 = 0.0f;
                lbl_1_bss_30C = lbl_1_data_2E8[0];
                lbl_1_bss_2F4 = lbl_1_data_300;
            }
            break;
        case 0x3EF:
            lbl_1_bss_38 += 1.0f;
            if (lbl_1_bss_38 > 90.0f) {
                lbl_1_bss_38 = 90.0f;
            }
            if (lbl_1_bss_108 == 0.0f) {
                omCameraViewMoveSimple(&lbl_1_data_360, 80);
            }
            lbl_1_bss_108 += 1.0f;
            if (80.0f <= lbl_1_bss_108) {
                if (lbl_1_bss_1C == 2) {
                    if (lbl_1_bss_20[0] > lbl_1_bss_18) {
                        if (GwPlayerConf[players[0]->unk14].type != 0 && GwPlayerConf[players[1]->unk14].type != 0) {
                            obj->work[0] = 0x3F1;
                        }
                        else {
                            GWMgRecordSet(6, lbl_1_bss_20[0]);
                            lbl_1_bss_18 = lbl_1_bss_20[0];
                            obj->work[0] = 0x3F0;
                        }
                    }
                    else {
                        obj->work[0] = 0x3F1;
                    }
                }
                else if (lbl_1_bss_20[lbl_1_bss_1C] > lbl_1_bss_18) {
                    if (lbl_1_bss_1C == 0) {
                        if (GwPlayerConf[fn_1_59BC(0)].type != 0 && GwPlayerConf[fn_1_59BC(1)].type != 0) {
                            obj->work[0] = 0x3F1;
                        }
                        else {
                            GWMgRecordSet(6, lbl_1_bss_20[lbl_1_bss_1C]);
                            lbl_1_bss_18 = lbl_1_bss_20[lbl_1_bss_1C];
                            obj->work[0] = 0x3F0;
                        }
                    }
                    else if (GwPlayerConf[fn_1_59BC(2)].type != 0 && GwPlayerConf[fn_1_59BC(3)].type != 0) {
                        obj->work[0] = 0x3F1;
                    }
                    else {
                        GWMgRecordSet(6, lbl_1_bss_20[lbl_1_bss_1C]);
                        lbl_1_bss_18 = lbl_1_bss_20[lbl_1_bss_1C];
                        obj->work[0] = 0x3F0;
                    }
                }
                else {
                    obj->work[0] = 0x3F1;
                }
                lbl_1_bss_108 = 0.0f;
            }
            break;
        case 0x3F0:
            if (lbl_1_bss_22E < 0) {
                lbl_1_bss_DC = 1;
                lbl_1_bss_22E = GameMesCreate(14, lbl_1_bss_18);
                if (_CheckFlag(0x1000F) == 0) {
                    HuAudJinglePlay(0x86);
                }
            }
            else if (GameMesStatGet(lbl_1_bss_22E) == 0) {
                obj->work[0] = 0x3F1;
                lbl_1_bss_108 = 0.0f;
                lbl_1_bss_22E = -1;
            }
            break;
        case 0x3F1:
            if (lbl_1_bss_108 > 210.0f) {
                obj->work[0] = 0x3F2;
                lbl_1_bss_108 = 0.0f;
                lbl_1_bss_22E = -1;
            }
            else {
                if (lbl_1_bss_108 == 0.0f) {
                    if (lbl_1_bss_1C != 2) {
                        if (lbl_1_bss_1C == 0) {
                            sp16 = fn_1_5960(0);
                            sp18 = fn_1_5960(1);
                            GWMgCoinBonusSet(fn_1_59BC(0), GWMgCoinBonusGet(fn_1_59BC(0)) + 10);
                            sp12 = GWMgCoinBonusGet(fn_1_59BC(1));
                            GWMgCoinBonusSet(fn_1_59BC(1), sp12 + 10);
                        }
                        else {
                            sp16 = fn_1_5960(2);
                            sp18 = fn_1_5960(3);
                            GWMgCoinBonusSet(fn_1_59BC(2), GWMgCoinBonusGet(fn_1_59BC(2)) + 10);
                            GWMgCoinBonusSet(fn_1_59BC(3), GWMgCoinBonusGet(fn_1_59BC(3)) + 10);
                        }
                        lbl_1_bss_22E = GameMesCreate(4, 3, sp16, sp18, -1, -1);
                        HuAudJinglePlay(0x79);
                        lbl_1_bss_E0 = lbl_1_bss_2C;
                    }
                    else {
                        lbl_1_bss_22E = GameMesCreate(2, 2);
                        HuAudJinglePlay(0x7B);
                    }
                }
                if (lbl_1_bss_108 == 60.0f) {
                    lbl_1_bss_114->work[0] = 1;
                }
                lbl_1_bss_108 += 1.0f;
            }
            break;
        case 0x3F2:
            lbl_1_bss_108 += 1.0f;
            if (1.0f < lbl_1_bss_108) {
                HuAudSeqAllFadeOut(1000);
                HuAudSStreamAllFadeOut(1000);
                fn_1_63E4();
                lbl_1_bss_22E = -1;
                WipeCreate(2, 6, 60);
                obj->objFunc = fn_1_4290;
            }
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", obj->work[0]);
            break;
    }
    Hu3DModelPosSet(lbl_1_bss_40, 0.0f, lbl_1_bss_3C + 470.0 * sin(M_PI * lbl_1_bss_38 / 180.0), 0.0f);
    fn_1_5680(obj->work[0]);
    if (obj->work[0] >= 0x3F1 && lbl_1_bss_1C != 2 && (lbl_1_bss_20[0] > 49 || lbl_1_bss_20[1] > 49)) {
        if (lbl_1_bss_1C == 0) {
            if (GwPlayerConf[players[0]->unk14].type == 0 || GwPlayerConf[players[1]->unk14].type == 0) {
                fn_1_57BC();
            }
        }
        else if (GwPlayerConf[players[2]->unk14].type == 0 || GwPlayerConf[players[3]->unk14].type == 0) {
            fn_1_57BC();
        }
    }
}

void fn_1_3CE0(void)
{
    s32 i;

    if (lbl_1_bss_1C == 0) {
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrReset(lbl_1_bss_CC[i], 1);
            lbl_1_bss_9C[i].x += (lbl_1_data_184[i].x - lbl_1_data_124[i].x) / 60.0f;
            lbl_1_bss_9C[i].y += (lbl_1_data_184[i].y - lbl_1_data_124[i].y) / 60.0f;
            lbl_1_bss_9C[i].z += (lbl_1_data_184[i].z - lbl_1_data_124[i].z) / 60.0f;
            Hu3DModelPosSet(lbl_1_bss_CC[i], lbl_1_bss_9C[i].x, lbl_1_bss_9C[i].y, lbl_1_bss_9C[i].z);
        }
    }
    else if (lbl_1_bss_1C == 1) {
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrReset(lbl_1_bss_84[i], 1);
            lbl_1_bss_54[i].x += (lbl_1_data_1E4[i].x - lbl_1_data_154[i].x) / 60.0f;
            lbl_1_bss_54[i].y += (lbl_1_data_1E4[i].y - lbl_1_data_154[i].y) / 60.0f;
            lbl_1_bss_54[i].z += (lbl_1_data_1E4[i].z - lbl_1_data_154[i].z) / 60.0f;
            Hu3DModelPosSet(lbl_1_bss_84[i], lbl_1_bss_54[i].x, lbl_1_bss_54[i].y, lbl_1_bss_54[i].z);
        }
    }
}

void fn_1_4048(void)
{
    f32 temp_f31;
    s32 i;

    if (lbl_1_bss_1C == 0) {
        for (i = 0; i < 4; i++) {
            temp_f31 = sin(M_PI * (180.0f * lbl_1_bss_8C[i]) / 180.0);
            temp_f31 = temp_f31 * temp_f31;
            Hu3DModelPosSet(lbl_1_bss_CC[i], lbl_1_bss_9C[i].x, 25.0f * temp_f31 + lbl_1_bss_9C[i].y, lbl_1_bss_9C[i].z);
            lbl_1_bss_8C[i] += 0.011111111f;
        }
    }
    else if (lbl_1_bss_1C == 1) {
        for (i = 0; i < 4; i++) {
            temp_f31 = sin(M_PI * (180.0f * lbl_1_bss_44[i]) / 180.0);
            temp_f31 = temp_f31 * temp_f31;
            Hu3DModelPosSet(lbl_1_bss_84[i], lbl_1_bss_54[i].x, 25.0f * temp_f31 + lbl_1_bss_54[i].y, lbl_1_bss_54[i].z);
            lbl_1_bss_44[i] += 0.011111111f;
        }
    }
}

void fn_1_4290(OMOBJ *obj)
{
    s32 i;
    M529Work *work;

    if (WipeCheckEnd() == 0) {
        if (lbl_1_bss_22E >= 0) {
            GameMesKill(lbl_1_bss_22E);
        }
        if (lbl_1_bss_22C >= 0) {
            GameMesKill(lbl_1_bss_22C);
        }
        GameMesClose();
        HuAudAllStop();
        for (i = 0; i < 4; i++) {
            work = lbl_1_bss_11C[i]->data;
            CharModelKill(work->unk28);
        }
        MgTimerKill(lbl_1_bss_14);
        omOvlReturnEx(1, 1);
    }
}

void fn_1_4370(OMOBJ *obj)
{
    s32 i;
    M529Work *work;

    if (WipeCheckEnd() == 0) {
        if (lbl_1_bss_22E >= 0) {
            GameMesKill(lbl_1_bss_22E);
        }
        if (lbl_1_bss_22C >= 0) {
            GameMesKill(lbl_1_bss_22C);
        }
        GameMesClose();
        for (i = 0; i < 4; i++) {
            work = lbl_1_bss_11C[i]->data;
            CharModelKill(work->unk28);
        }
        MgTimerKill(lbl_1_bss_14);
        omOvlReturnEx(1, 1);
    }
}

s32 fn_1_444C(OMOBJ *obj)
{
    M529Work *work;

    work = obj->data;
    if (work->unk40 == 0 && work->unk3C != 0) {
        return 0;
    }
    return 1;
}

s32 fn_1_4488(OMOBJ *obj)
{
    M529Work *work;

    work = obj->data;
    if (work->unk58 == 0 && work->unk54 != 0) {
        return 0;
    }
    return 1;
}

void fn_1_44C4(OMOBJ *obj)
{
    Vec sp14;
    M529Work *work;

    work = obj->data;
    if (work->unk40 == 0 && work->unk3C != 0) {
        work->unk44 = 0;
        work->unk40 = 1;
        work->unk3C = 0;
        work->unk38 = 0;
        work->unk90.y = 1300.0f;
        work->unk4 = 3;
        CharMotionShiftSet(work->unk28, obj->mtnId[3], 0.0f, 4.0f, 0);
        CharFXPlayPan(work->unk28, 0x9E, fn_1_7314(&work->unk84, 32, 96));
    }
    if (work->unk40 != 0) {
        if (work->unk44 == 6) {
            if ((work->unk30 & 0x100) != 0) {
                work->unk38 = 1;
            }
            else {
                work->unk38 = 0;
            }
        }
        if (work->unk38 == 1) {
            work->unk90.y += -36.00000251332922;
        }
        else {
            work->unk90.y += -146.25001021039995;
        }
        work->unk84.y += 1.35f * (0.016666668f * work->unk90.y);
        work->unk44++;
        if (work->unk84.y <= 0.0f) {
            work->unk40 = 0;
            work->unk84.y = 0.0f;
            work->unk38 = 0;
            sp14.x = work->unk84.x;
            sp14.y = work->unk84.y;
            sp14.z = work->unk84.z;
            CharModelLandDustCreate(work->unk28, &sp14);
        }
        if (work->unk9C > work->unk84.y) {
            if (work->unk84.y <= 65.0f && work->unk4 != 0) {
                work->unk4 = 0;
                CharMotionShiftSet(work->unk28, obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            }
        }
        work->unk9C = work->unk84.y;
    }
}

void fn_1_4780(OMOBJ *obj)
{
    s16 var_r28;
    s16 var_r29;
    M529Work *work;
    M529Work *partner;

    work = obj->data;
    partner = lbl_1_bss_11C[work->unk1C]->data;
    if (work->unk0 == 0xBB9) {
        var_r29 = 1;
        var_r28 = 2;
    }
    else {
        var_r29 = 3;
        var_r28 = 4;
    }
    if (work->unk60 != 0) {
        work->unk54 = 1;
    }
    switch (work->unk80) {
        case 5:
            work->unk68 = 2.0f;
            break;
        case 4:
            work->unk68 = 1.5f;
            break;
        case 3:
            work->unk68 = 1.2f;
            break;
        case 2:
            work->unk68 = 1.0f;
            break;
        case 1:
            work->unk68 = 1.0f;
            break;
        case 0:
            work->unk68 = 0.0f;
            work->unk60 = 0;
            break;
    }
    if (GwPlayerConf[work->unk14].type != 0 && work->unk6C == 0) {
        work->unk68 = 1.0f;
    }
    if (work->unk0 == 0xBB9) {
        if (lbl_1_bss_10 != -1) {
            HuAudFXPitchSet(lbl_1_bss_10, fn_1_6334(work->unk14));
        }
    }
    else if (lbl_1_bss_C != -1) {
        HuAudFXPitchSet(lbl_1_bss_C, fn_1_6334(work->unk14));
    }
    if (work->unk58 == 0 && work->unk54 != 0) {
        work->unk6C++;
        work->unk48 = 1;
        if (work->unk68 < 1.0f) {
            work->unk68 = 1.0f;
        }
        if (work->unk68 >= 2.0f) {
            work->unk68 = 2.0f;
        }
        work->unk70 = (1.0f + Hu3DMotionMaxTimeGet(lbl_1_bss_EC[var_r29])) / work->unk68;
        work->unk50 = work->unk70 / 2 - 1;
        work->unk64 = 0;
        work->unk58 = 1;
        work->unk54 = 0;
        Hu3DMotionSpeedSet(lbl_1_bss_EC[var_r29], work->unk68);
        Hu3DMotionSpeedSet(lbl_1_bss_EC[var_r28], work->unk68);
        CharMotionSpeedSet(work->unk28, work->unk68);
        Hu3DMotionTimeSet(lbl_1_bss_EC[var_r29], 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_EC[var_r28], 0.0f);
        CharMotionTimeSet(work->unk28, 0.0f);
    }
    if (work->unk58 != 0) {
        work->unk64++;
        if (work->unk50 + 1 == work->unk64) {
            work->unk5C = 1;
        }
        else {
            work->unk5C = 0;
        }
        if (work->unk64 >= work->unk70) {
            work->unk58 = 0;
            if (work->unk60 != 0) {
                Hu3DMotionSpeedSet(lbl_1_bss_EC[var_r29], work->unk68);
                Hu3DMotionSpeedSet(lbl_1_bss_EC[var_r28], work->unk68);
                Hu3DMotionSpeedSet(obj->mdlId[0], work->unk68);
            }
            else {
                Hu3DMotionSpeedSet(lbl_1_bss_EC[var_r29], 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_EC[var_r28], 0.0f);
                Hu3DMotionSpeedSet(obj->mdlId[0], 0.0f);
            }
            Hu3DMotionTimeSet(lbl_1_bss_EC[var_r29], 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_EC[var_r28], 0.0f);
            CharMotionTimeSet(work->unk28, 0.0f);
            work->unk64 = 0;
        }
    }
    if (work->unk5C != 0 && (partner->unkC == 0 || partner->unkC == 2)) {
        if (partner->unk40 != 0) {
            if (work->unk8 == 0x7D1) {
                if (work->unk48 != 0) {
                    if (work->unk0 == 0xBB9) {
                        lbl_1_bss_20[0]++;
                    }
                    else {
                        lbl_1_bss_20[1]++;
                    }
                }
                work->unk48 = 0;
            }
        }
        else if (partner->unkC == 0) {
            partner->unkC = 1;
        }
    }
    if (work->unk0 == 0xBB9) {
        if (work->unk58 == 0 && work->unk54 == 0) {
            if (lbl_1_bss_10 != -1) {
                HuAudFXStop(lbl_1_bss_10);
                lbl_1_bss_10 = -1;
            }
        }
        else if (lbl_1_bss_10 == -1) {
            lbl_1_bss_10 = HuAudFXPlay(0x790);
        }
    }
    else if (work->unk58 == 0 && work->unk54 == 0) {
        if (lbl_1_bss_C != -1) {
            HuAudFXStop(lbl_1_bss_C);
            lbl_1_bss_C = -1;
        }
    }
    else if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudFXPlay(0x791);
    }
}

s32 fn_1_4E48(f32 farg0, f32 farg1, f32 farg2)
{
    if (farg0 <= farg1) {
        if (farg1 <= farg2) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_4E70(M529Work *work)
{
    if ((work->unk34 & 0x40) != 0 && (work->unk34 & 0x20) != 0) {
        return 0;
    }
    if ((work->unk34 & 0x40) != 0 && (work->unk7C == 1 || work->unk7C == -1)) {
        work->unk7C = 0;
        return 1;
    }
    if ((work->unk34 & 0x20) != 0 && (work->unk7C == 0 || work->unk7C == -1)) {
        work->unk7C = 1;
        return 1;
    }
    return 0;
}

u16 fn_1_4F10(OMOBJ *obj)
{
    u16 var_r30;
    M529Work *work;
    M529Work *partner;

    work = obj->data;
    partner = lbl_1_bss_11C[work->unk1C]->data;
    var_r30 = 0;
    switch (work->unkB8) {
        case 0:
            if (work->unk40 == 0) {
                if (--work->unkC4 < 0) {
                    var_r30 = 0x100;
                    work->unkC4 = frandmod(30) + 30;
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            if (work->unk40 == 0) {
                if (frandmod(work->unkBC) != 0) {
                    if (partner->unk64 == partner->unk50) {
                        var_r30 = 0x100;
                    }
                }
                else {
                    var_r30 = 0;
                }
            }
            break;
        default:
            var_r30 = 0;
            break;
    }
    return var_r30;
}

u16 fn_1_500C(OMOBJ *obj)
{
    M529Work *work;
    u16 var_r30;
    M529Work *partner;

    work = obj->data;
    partner = lbl_1_bss_11C[work->unk1C]->data;
    var_r30 = 0;
    switch (work->unkB8) {
        case 0:
            var_r30 = 0x100;
            break;
        case 1:
        case 2:
        case 3:
            var_r30 = 0;
            break;
        default:
            var_r30 = 0;
            break;
    }
    return var_r30;
}

u16 fn_1_5084(OMOBJ *obj)
{
    u16 var_r30;
    M529Work *work;
    M529Work *partner;

    work = obj->data;
    partner = lbl_1_bss_11C[work->unk1C]->data;
    var_r30 = 0;
    switch (work->unkB8) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (work->unkCC == -1) {
                work->unkC4 = 0;
            }
            if (--work->unkC4 < 0) {
                if (work->unk7C == -1) {
                    var_r30 = 0x40;
                }
                else if (frandmod(work->unkC0) != 0) {
                    var_r30 = fn_1_5170(obj);
                }
                else {
                    var_r30 = 0;
                }
                work->unkC4 = fn_1_51B4(work->unkC8, work->unkCC);
            }
            break;
    }
    return var_r30;
}

u16 fn_1_5170(OMOBJ *obj)
{
    M529Work *work;

    work = obj->data;
    if (work->unk7C == -1) {
        return 0x40;
    }
    if (work->unk7C == 0) {
        return 0x20;
    }
    return 0x40;
}

s32 fn_1_51B4(s32 arg0, s32 arg1)
{
    if (arg0 > arg1) {
        return 0;
    }
    return arg0 + frandmod(arg1 - arg0);
}

void fn_1_5204(OMOBJ *obj)
{
    M529Hud *hud;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x1C, 0x10000000);
    hud = obj->data;
    lbl_1_bss_34 = MgScoreWinCreate(0x40, 0x28);
    MgScoreWinColorSet(lbl_1_bss_34, 250, 0, 30);
    MgScoreWinTPLvlSet(lbl_1_bss_34, 0.7f);
    MgScoreWinPosSet(lbl_1_bss_34, 48.0f, 60.0f);
    hud->unk8 = MgScoreCreate(0x960031, -1, 1);
    MgScoreValueSet(hud->unk8, lbl_1_bss_20[0]);
    MgScorePosSet(hud->unk8, 38.0f, 60.0f);
    MgScoreMaxDigitSet(hud->unk8, 2);
    MgScoreDispOff(hud->unk8);
    lbl_1_bss_32 = MgScoreWinCreate(0x40, 0x28);
    MgScoreWinColorSet(lbl_1_bss_32, 0, 50, 250);
    MgScoreWinTPLvlSet(lbl_1_bss_32, 0.7f);
    MgScoreWinPosSet(lbl_1_bss_32, 528.0f, 60.0f);
    hud->unkC = MgScoreCreate(0x960031, -1, 1);
    MgScoreValueSet(hud->unkC, lbl_1_bss_20[1]);
    MgScorePosSet(hud->unkC, 518.0f, 60.0f);
    MgScoreMaxDigitSet(hud->unkC, 2);
    MgScoreDispOff(hud->unkC);
    lbl_1_bss_30 = MgScoreWinCreate(0x48, 0x30);
    MgScoreWinTPLvlSet(lbl_1_bss_30, 0.7f);
    MgScoreWinPosSet(lbl_1_bss_30, 288.0f, 416.0f);
    hud->unk12 = espEntry(0x960045, 10, 0);
    espDispOff(hud->unk12);
    espDrawNoSet(hud->unk12, 0);
    espPosSet(hud->unk12, 269.0f, 416.0f);
    hud->unk4 = MgScoreCreate(0x960030, -1, 1);
    MgScoreValueSet(hud->unk4, lbl_1_bss_18);
    MgScorePosSet(hud->unk4, 290.0f, 416.0f);
    MgScoreMaxDigitSet(hud->unk4, 2);
    MgScoreDispOff(hud->unk4);
    MgScoreColorSet(hud->unk4, 0x42, 0xFF, 0x7A);
    hud->unk14 = 0;
    hud->unk18 = 1.0f;
    obj->objFunc = fn_1_553C;
}

void fn_1_553C(OMOBJ *obj)
{
    M529Hud *hud;

    hud = lbl_1_bss_110->data;
    MgScoreValueSet(hud->unk4, lbl_1_bss_18);
    if (lbl_1_bss_DC != 0) {
        if (hud->unk14 == 0) {
            if ((hud->unk18 += 0.02f) >= 1.2f) {
                hud->unk18 = 1.2f;
                hud->unk14 = 1;
            }
        }
        else {
            if ((hud->unk18 -= 0.04f) <= 1.0f) {
                hud->unk18 = 1.0f;
                hud->unk14 = 0;
            }
        }
        MgScoreDigitScaleSet(hud->unk4, hud->unk18, hud->unk18);
        espScaleSet(hud->unk12, hud->unk18, hud->unk18);
    }
    MgScoreValueSet(hud->unk8, lbl_1_bss_20[0]);
    MgScoreValueSet(hud->unkC, lbl_1_bss_20[1]);
}

void fn_1_5680(s16 arg0)
{
    s32 j;
    M529Hud *hud;
    s32 i;

    hud = lbl_1_bss_110->data;
    if (arg0 >= 0x3EC) {
        for (i = 0; i < 2; i++) {
            MgScoreWinDispSet(lbl_1_bss_34, 1);
            MgScoreWinDispSet(lbl_1_bss_32, 1);
            for (j = 0; j < 2; j++) {
                MgScoreDispOn((&hud->unk8)[j]);
            }
        }
    }
    else {
        for (i = 0; i < 2; i++) {
            MgScoreWinDispSet(lbl_1_bss_34, 0);
            MgScoreWinDispSet(lbl_1_bss_32, 0);
            for (j = 0; j < 2; j++) {
                MgScoreDispOff((&hud->unk8)[j]);
            }
        }
    }
    MgScoreWinDispSet(lbl_1_bss_30, 1);
    espDispOn(hud->unk12);
    MgScoreDispOn(hud->unk4);
}

void fn_1_57BC(void)
{
    if (lbl_1_bss_8 == -1) {
        lbl_1_bss_8 = HuAudFXPlay(0x796);
    }
    if (lbl_1_bss_D4 == 0) {
        Hu3DMotionSet(lbl_1_bss_EC[0], lbl_1_bss_D8);
        lbl_1_bss_D4 == 1;
    }
    Hu3DMotionTimeSet(lbl_1_bss_EC[0], lbl_1_bss_E0);
    Hu3DMotionSpeedSet(lbl_1_bss_EC[0], 1.5f);
    if (lbl_1_bss_E4 != 0) {
        lbl_1_bss_E0++;
        if (lbl_1_bss_2C < lbl_1_bss_E0) {
            lbl_1_bss_E4 = 0;
        }
    }
    else {
        lbl_1_bss_E0--;
        if (lbl_1_bss_2C - 40 > lbl_1_bss_E0) {
            lbl_1_bss_E4 = 1;
        }
    }
}

void fn_1_595C(void)
{
}

s32 fn_1_5960(s32 arg0)
{
    M529Work *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_11C[i]->data;
        if (work->unk24 == arg0) {
            return work->unk28;
        }
    }
    return arg0;
}

s32 fn_1_59BC(s32 arg0)
{
    M529Work *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_11C[i]->data;
        if (work->unk24 == arg0) {
            return work->unk14;
        }
    }
    return arg0;
}

void fn_1_5A18(void)
{
    fn_1_5A84(lbl_1_data_27C, &lbl_1_data_294);
    fn_1_5A84(lbl_1_data_2A0, &lbl_1_data_2B8);
    fn_1_5A84(lbl_1_data_2C4, &lbl_1_data_2DC);
    fn_1_5A84(lbl_1_data_2E8, &lbl_1_data_300);
}

// NONMATCHING: float register locals / stack layout of debug camera print differ
void fn_1_5A84(Vec *arg0, Vec *arg1)
{
    volatile f32 sp10;
    volatile f32 spC;
    f32 mtx[4][4];
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f27;
    f32 temp_f25;
    f32 temp_f24;
    f32 var_f23;
    f32 temp_f22;
    f32 temp_f21;
    f32 temp_f20;
    f32 temp_f19;
    f32 temp_f18;
    s32 i;
    s32 j;

    temp_f31 = arg0->x - arg1->x;
    temp_f29 = arg0->y - arg1->y;
    temp_f30 = arg0->z - arg1->z;
    temp_f19 = arg1->x;
    temp_f18 = arg1->y;
    spC = arg1->z;
    var_f23 = sqrtf(temp_f30 * temp_f30 + (temp_f31 * temp_f31 + temp_f29 * temp_f29));
    temp_f27 = 180.0 * (atan2(temp_f30, temp_f31) / M_PI);
    temp_f21 = -(temp_f27 - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M_PI * -temp_f27 / 180.0);
    mtx[2][0] = -sin(M_PI * -temp_f27 / 180.0);
    mtx[0][2] = sin(M_PI * -temp_f27 / 180.0);
    mtx[1][1] = mtx[3][3] = 1.0f;
    temp_f25 = temp_f30 * mtx[2][0] + (temp_f31 * mtx[0][0] + temp_f29 * mtx[1][0]);
    temp_f24 = temp_f30 * mtx[2][1] + (temp_f31 * mtx[0][1] + temp_f29 * mtx[1][1]);
    sp10 = temp_f30 * mtx[2][3] + (temp_f31 * mtx[0][3] + temp_f29 * mtx[1][3]);
    temp_f22 = -(180.0 * (atan2(temp_f24, temp_f25) / M_PI));
    temp_f20 = 0.0f;
    OSReport("static OBJ_CAMINFO CamK = {\n");
    OSReport("\t{ %.01ff, %.01ff, %.01ff },\t/* center */\n", temp_f19, temp_f18, spC);
    OSReport("\t{ %.01ff, %.01ff, %.01ff },\t/* rot */\n", temp_f22, temp_f21, temp_f20);
    OSReport("\t%.01ff,\t/* zoom */\n", var_f23);
    OSReport("};\n");
    OSReport("\n");
}

void fn_1_5F74(void)
{
    u8 spB;
    u8 spA;
    u8 sp9;
    u8 sp8;

    sp8 = 0;
    sp9 = 0;
    spA = 0x90;
    spB = 0xC0;
    CZoom += HuPadTrigL[0] / 5;
    CZoom -= HuPadTrigR[0] / 5;
    Center.x += 10.0f * (HuPadSubStkX[0] / 59.0f);
    Center.z -= 10.0f * (HuPadSubStkY[0] / 59.0f);
    CRot.x += 5.0f * (HuPadSubStkY[1] / 59.0f);
    CRot.y -= 5.0f * (HuPadSubStkX[1] / 59.0f);
#ifdef TARGET_PC
    {
        GXColor color = { sp8, sp9, spA, spB };
        printWin(0x10, 0x28, 0x180, 0x24, &color);
    }
#else
    printWin(0x10, 0x28, 0x180, 0x24, (GXColor *)&sp8);
#endif
    fontcolor = 0xE;
    print8(0x10, 0x28, 1.5f, "Center X:%.02f Y:%.02f Z:%.02f", Center.x, Center.y, Center.z);
    print8(0x10, 0x34, 1.5f, "CRot X:%.02f Y:%.02f Z:%.02f", CRot.x, CRot.y, CRot.z);
    print8(0x10, 0x40, 1.5f, "CZoom:%.02f", CZoom);
    if ((HuPadBtnDown[0] & 0x400) != 0) {
        omCameraViewSet(&lbl_1_data_30C);
    }
}

s32 fn_1_6334(s32 arg0)
{
    M529Work *work;

    work = lbl_1_bss_11C[arg0]->data;
    if (work->unk68 == 2.0f) {
        return 0x2000;
    }
    if (work->unk68 == 1.5f) {
        return 0x1000;
    }
    if (work->unk68 == 1.2f) {
        return 0x6A4;
    }
    if (work->unk68 == 1.0f) {
        return 0;
    }
    return 0;
}

void fn_1_63E4(void)
{
    if (HuAudFXStatusGet(lbl_1_data_0) != 0) {
        HuAudFXFadeOut(lbl_1_data_0, 1000);
    }
    if (lbl_1_bss_10 != -1) {
        HuAudFXFadeOut(lbl_1_bss_10, 1000);
    }
    if (lbl_1_bss_C != -1) {
        HuAudFXFadeOut(lbl_1_bss_C, 1000);
    }
    if (lbl_1_bss_8 != -1) {
        HuAudFXFadeOut(lbl_1_bss_8, 1000);
    }
    if (lbl_1_bss_4 != -1) {
        HuAudFXFadeOut(lbl_1_bss_4, 1000);
    }
    if (lbl_1_bss_0 != -1) {
        HuAudFXFadeOut(lbl_1_bss_0, 1000);
    }
}

void fn_1_64F4(void)
{
    lbl_1_bss_328.unk4 = 0;
    lbl_1_bss_328.unk8 = 0;
}

void fn_1_6518(u16 arg0, s16 arg1)
{
    M529Node *node;
    M529Node *head;
    M529Node *next;

    node = HuMemDirectMallocNum(HEAP_HEAP, 0xC, 0x10000000);
    node->unk0 = arg0;
    node->unk2 = arg1;
    head = &lbl_1_bss_328;
    next = head->unk8;
    head->unk8 = node;
    if (NULL != next) {
        next->unk4 = node;
    }
    node->unk4 = head;
    node->unk8 = next;
}

s16 fn_1_65A0(s16 arg0)
{
    M529Node *node;
    M529Node *prev;
    M529Node *next;
    s16 val;

    node = lbl_1_bss_328.unk8;
    while (NULL != node) {
        if (arg0 == node->unk0) {
            val = node->unk2;
            prev = node->unk4;
            next = node->unk8;
            prev->unk8 = next;
            if (NULL != next) {
                next->unk4 = prev;
            }
            HuMemDirectFree(node);
            return val;
        }
        node = node->unk8;
    }
    return -1;
}

void fn_1_6644(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_120[i].unk0 = 0;
        lbl_1_bss_120[i].unk4 = -1;
    }
}

s16 fn_1_669C(u32 arg0)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (arg0 == lbl_1_bss_120[i].unk0) {
            return Hu3DModelLink(lbl_1_bss_120[i].unk4);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_120[i].unk0 == 0) {
            lbl_1_bss_120[i].unk0 = arg0;
            lbl_1_bss_120[i].unk4 = Hu3DModelCreate(HuDataSelHeapReadNum(arg0, 0x10000000, HEAP_MODEL));
            return lbl_1_bss_120[i].unk4;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(arg0, 0x10000000, HEAP_MODEL));
}

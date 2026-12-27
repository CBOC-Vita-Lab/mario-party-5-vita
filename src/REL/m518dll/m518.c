#define HU_ORIG_frandmod_noproto // ORIGINAL BUG: frandmod(Hu3DMotionMaxTimeGet()) passes a float with no prototype
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "humath.h"
#include "math.h"

#include "REL/m518dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_184(void);
void fn_1_1F4(void);
void fn_1_728(s16 mode, s16 frame);
void fn_1_1C3C(void);
void fn_1_1CD8(s16 mode, s16 frame);
void fn_1_1D54(s16 mode, s16 frame);
void fn_1_1E28(s16 mode, s16 frame);
void fn_1_1EFC(s16 mode, s16 frame);
void fn_1_2C6C(s16 mode, s16 frame);
void fn_1_2CFC(void);
M518Player *fn_1_2D24(s16 playerNo, s16 slot, s16 kind);
void fn_1_31F0(void);
M518Map *fn_1_9860(void);
M518Tile *fn_1_C9F4(s16 idx, s16 type);
M518Hud *fn_1_A9A4(s16 playerNo);
M518Dec *fn_1_BC28(void);
void fn_1_BF54(M518Dec *dec);
M518Eff *fn_1_BFAC(s16 idx, s16 type);
M518Part *fn_1_DD40(void);
void fn_1_3554(M518Player *p, M518Pos pos);
void fn_1_3230(M518Player *p, Vec pos);
void fn_1_88B4(M518Player *p, s16 a, s16 b);
void fn_1_BB00(M518Hud *h, Vec v);
void fn_1_BB60(M518Hud *h, Vec v);
void fn_1_D958(M518Tile *t, M518Pos pos);
void fn_1_DA7C(M518Tile *t, Vec v);
void fn_1_DADC(M518Tile *t, Vec v);
void fn_1_D578(M518Tile *t, s16 a, s16 b);
void fn_1_C298(M518Eff *e, Vec v);
void fn_1_C2F8(M518Eff *e, Vec v);
void fn_1_C358(M518Eff *e, Vec v);
void fn_1_B7A0(M518Hud *h);
void fn_1_9D30(M518Map *m);
void fn_1_8E20(M518Player *p);
void fn_1_CCC0(M518Tile *t, s16 a, s16 b);
void fn_1_BBF4(M518Hud *h);
void fn_1_4728(M518Player *p);
void fn_1_468C(M518Player *p);
void fn_1_9014(M518Player *p);
void fn_1_9E70(M518Map *m);
void fn_1_CBDC(M518Tile *t);
void fn_1_C454(M518Eff *e, Vec v, s16 a, s16 b);
void fn_1_C264(M518Eff *e);
void fn_1_BDC8(M518Dec *d, Vec v);
void fn_1_BEFC(M518Dec *d);
void fn_1_BBC0(M518Hud *h);
void fn_1_B600(M518Hud *h);
void fn_1_AB7C(M518Hud *h, Vec v, s16 a, s16 b);
void fn_1_B6AC(M518Hud *h);
M518Queue *fn_1_DC14(s32 cap);
void fn_1_4698(M518Player *p);
void fn_1_4B80(M518Player *p);
void fn_1_83FC(M518Player *p);
void fn_1_8E2C(M518Player *p);
void fn_1_88C8(M518Player *p);
void fn_1_32C8(M518Player *p, Vec rot);
void fn_1_3440(M518Player *p, Vec scale);
void fn_1_34D8(M518Player *p, f32 tpLvl);
void fn_1_37D0(M518Player *p, M518Pos pos, u16 flags);
u16 fn_1_A268(M518Map *m, M518Pos pos);
void fn_1_A200(M518Map *m, M518Pos pos, u16 val);
void fn_1_CE54(M518Tile *t, f32 d, s16 a, s16 b, s16 c);
void fn_1_3904(M518Player *p);
u32 fn_1_4674(M518Player *p);
void fn_1_4734(f32 *a, f32 *b);
void fn_1_4760(Vec *rot, Vec *vel);
void fn_1_9C4C(M518Map *m, M518Pos pos, u16 val);
void fn_1_6E08(M518Player *p);
void fn_1_7908(M518Player *p);
s32 fn_1_E7B4(s32 id, Vec pos);
void fn_1_CE78(M518Tile *t, f32 d, s16 a, s16 b);
s32 fn_1_E508(Vec pos, f32 size);
s16 fn_1_9080(M518Player *p, M518Pos start);
s32 fn_1_9258(M518Player *p, M518Queue *q, M518Pos pos, s16 depth, s32 dir, s16 acc);
void fn_1_DCF8(M518Queue *q);
s32 fn_1_DCBC(M518Queue *q, s32 *out);
s32 fn_1_DC84(M518Queue *q, s32 val);
u16 fn_1_9CBC(M518Map *m, M518Pos pos);
void fn_1_9BB0(void);
void fn_1_9ED8(M518Map *m);
void fn_1_A2D8(M518Map *m, M518Pos pos, s16 depth);
void fn_1_A480(M518Map *m, M518Pos pos, s16 depth);
void fn_1_AB3C(void);
void fn_1_B60C(M518Hud *h);
void fn_1_B6B8(M518Hud *h);
void fn_1_B7AC(M518Hud *h);
void fn_1_ACAC(M518Hud *h);
float fn_1_ABA8(float start, float end, float t);
s16 fn_1_E6B8(Vec pos);
s16 fn_1_E5BC(Vec pos);
void fn_1_BD88(void);
void fn_1_BE6C(M518Dec *d);
void fn_1_C224(void);
void fn_1_C3C4(M518Eff *e);
void fn_1_C480(M518Eff *e);
void fn_1_CB9C(void);
void fn_1_CBE8(M518Tile *t);
void fn_1_CEA0(M518Tile *t);
void fn_1_D218(M518Tile *t);
void fn_1_D58C(M518Tile *t);
void fn_1_CCD4(M518Tile *t);
void fn_1_D204(M518Tile *t, s16 a, s16 b);
void fn_1_DE2C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_DE8C(M518Part *part);
void fn_1_DEF0(M518Part *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_DEF4(M518Part *part);
void fn_1_E2A0(M518Part *part, HU3DMODEL *modelP, HU3DPARTICLE *pp, Mtx mtx);
void fn_1_9BF0(M518Map *m);
s32 fn_1_DD0C(M518Queue *q);
void fn_1_9D98(M518Map *m);
void fn_1_9E04(M518Map *m);
void fn_1_83E8(M518Player *p, s16 a, s16 b);
void fn_1_6CFC(M518Player *p);
void fn_1_6D84(M518Player *p);
/*PROTOS-END*/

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

s32 lbl_1_bss_0;
s16 lbl_1_bss_4[10];
s16 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
s32 lbl_1_bss_28;
s32 lbl_1_bss_2C;
s16 lbl_1_bss_30;
OMCAMERAVIEW lbl_1_bss_34;
M518Part *lbl_1_bss_50[0x40];
M518Tile *lbl_1_bss_150[0x90];
M518Dec *lbl_1_bss_390[3];
M518Hud *lbl_1_bss_39C[4];
M518Eff *lbl_1_bss_3AC[0x4C];
M518Map *lbl_1_bss_4DC;
M518Player *lbl_1_bss_4E0[4];
OMOBJ *lbl_1_bss_4F0;

const M518Light lbl_1_rodata_10 = { { -4000.0f, 10000.0f, 4000.0f }, { 0.0f, 0.0f, -2000.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } };
const Vec lbl_1_rodata_2C[3] = { { -2500.0f, 6500.0f, 2500.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
const s32 lbl_1_rodata_50[4] = { 1, 0, 3, 2 };
const s8 lbl_1_rodata_60[5][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { 0, 0 } };
const s8 lbl_1_rodata_6A[0x3FA] = {
    7, 7, 7, 7, 7, 9, 9, 7, 7, 7, 7, 7, 7, 7, 7, 7, 9, 9, 9, 9, 7, 7, 7, 7,
    5, 7, 9, 1, 9, 9, 9, 9, 1, 9, 7, 5, 5, 5, 1, 0, 1, 9, 9, 1, 0, 1, 5, 5,
    5, 9, 9, 0, 1, 1, 1, 1, 0, 9, 9, 5, 9, 9, 9, 0, 1, 9, 9, 1, 0, 9, 9, 9,
    9, 9, 9, 0, 0, 9, 9, 0, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    5, 9, 9, 9, 0, 0, 0, 0, 9, 9, 9, 5, 5, 5, 5, 0, 0, 0, 0, 0, 0, 5, 5, 5,
    5, 1, 1, 1, 0, 0, 0, 0, 0, 5, 5, 5, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 5, 5,
    3, 3, 3, 3, 3, 5, 5, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 5, 5, 5, 3, 3, 3, 3,
    3, 3, 3, 0, 0, 5, 5, 5, 5, 3, 3, 3, 3, 3, 3, 0, 0, 0, 5, 5, 5, 3, 3, 3,
    3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 5, 5, 0, 0, 0, 0, 3, 3,
    3, 0, 0, 5, 5, 5, 5, 0, 0, 0, 0, 3, 3, 0, 0, 5, 5, 5, 5, 0, 0, 5, 5, 3,
    3, 0, 0, 5, 5, 5, 5, 0, 5, 5, 5, 3, 3, 0, 0, 0, 5, 5, 0, 0, 5, 5, 5, 3,
    3, 3, 0, 0, 0, 0, 0, 5, 5, 5, 3, 3, 3, 3, 3, 0, 0, 0, 0, 5, 5, 3, 3, 3,
    3, 3, 3, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 0, 0, 3, 3,
    3, 0, 2, 0, 2, 2, 2, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 3, 3,
    0, 1, 0, 1, 0, 2, 0, 0, 0, 2, 4, 4, 0, 1, 0, 1, 0, 2, 2, 2, 2, 2, 4, 4,
    0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 4, 3, 4, 4, 2, 2, 2, 2, 2, 2, 2, 4, 4,
    3, 1, 1, 4, 2, 2, 2, 2, 2, 3, 4, 4, 3, 4, 4, 0, 0, 0, 0, 2, 2, 3, 3, 3,
    3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 7, 2, 2, 2, 7, 7, 7, 7,
    7, 0, 0, 2, 2, 2, 2, 2, 2, 7, 7, 7, 7, 2, 2, 2, 0, 1, 0, 9, 9, 7, 7, 7,
    7, 2, 0, 0, 9, 0, 0, 9, 0, 9, 7, 7, 7, 2, 2, 9, 9, 9, 0, 0, 9, 9, 7, 7,
    7, 7, 2, 2, 0, 0, 0, 0, 9, 7, 7, 7, 7, 7, 2, 2, 3, 2, 2, 3, 2, 2, 2, 7,
    7, 7, 7, 3, 2, 2, 3, 2, 2, 2, 2, 7, 7, 7, 7, 4, 2, 2, 4, 2, 2, 0, 0, 7,
    7, 7, 7, 3, 3, 3, 3, 3, 3, 0, 0, 7, 7, 7, 3, 3, 3, 3, 3, 3, 3, 3, 7, 7,
    3, 3, 4, 3, 3, 3, 3, 3, 3, 4, 3, 3, 3, 4, 8, 4, 3, 3, 3, 3, 4, 8, 4, 3,
    4, 8, 8, 8, 4, 3, 3, 4, 8, 8, 8, 4, 4, 8, 8, 8, 8, 4, 4, 8, 8, 8, 8, 4,
    4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4,
    3, 4, 8, 8, 8, 8, 8, 8, 8, 8, 4, 3, 3, 4, 8, 8, 8, 8, 8, 8, 8, 8, 4, 3,
    3, 3, 4, 8, 8, 8, 8, 8, 8, 4, 3, 3, 3, 3, 3, 4, 8, 8, 8, 8, 4, 3, 3, 3,
    3, 3, 3, 3, 4, 8, 8, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 3, 3, 3, 3, 3,
    6, 6, 6, 7, 7, 3, 3, 7, 7, 6, 6, 6, 6, 6, 7, 3, 4, 4, 4, 4, 3, 7, 6, 6,
    6, 7, 3, 4, 1, 4, 4, 1, 4, 3, 7, 6, 6, 7, 3, 4, 1, 4, 4, 1, 4, 3, 7, 6,
    6, 6, 7, 3, 4, 4, 4, 4, 3, 7, 6, 6, 6, 6, 7, 7, 3, 3, 3, 3, 7, 7, 6, 6,
    6, 6, 6, 6, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 6, 6, 6, 6, 6,
    6, 5, 6, 6, 6, 6, 5, 6, 6, 6, 5, 6, 6, 6, 5, 5, 6, 5, 6, 6, 5, 5, 6, 6,
    6, 6, 6, 5, 5, 5, 6, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 2, 0, 0, 2, 7, 7, 7, 7, 7, 7, 2, 2, 0, 0, 0, 0, 2, 2, 7, 7,
    7, 2, 2, 2, 0, 0, 0, 0, 2, 2, 2, 7, 2, 0, 2, 2, 2, 0, 0, 2, 2, 2, 0, 2,
    0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0,
    0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 2, 0, 2, 2, 2, 2, 2, 2, 2, 2, 0, 2,
    7, 2, 2, 0, 0, 0, 0, 0, 0, 2, 2, 7, 7, 7, 0, 0, 1, 0, 0, 1, 0, 0, 7, 7,
    7, 7, 0, 0, 1, 0, 0, 1, 0, 0, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7,
    0, 0, 0, 1, 0, 1, 0, 1, 0, 0,
};

// Wait CNT frames; leaves the calling state function when the state was changed meanwhile.
#define M518_WAIT(T, CNT)                                                         \
    {                                                                             \
        s32 _i;                                                                   \
        s16 _cur;                                                                 \
        s16 _prev;                                                                \
        s32 _n = (CNT);                                                           \
        for (_i = 0; _i < _n; _i++) {                                             \
            HuPrcVSleep();                                                        \
            _cur = ((T *)HuPrcCurrentGet()->property)->state;                     \
            _prev = ((T *)HuPrcCurrentGet()->property)->prevState;                \
            ((T *)HuPrcCurrentGet()->property)->prevState = _cur;                 \
            if (_cur != _prev) {                                                  \
                return;                                                           \
            }                                                                     \
        }                                                                         \
    }

void ObjectSetup(void)
{
    OMOBJMAN *objman;
    MGSEQ_PARAM param;

    objman = omInitObjMan(1, 0x2000);
    lbl_1_bss_4F0 = omAddObjEx(objman, 0x1000, 0, 0, 0, omOutView);
    omGameSysInit(objman);
    param.maxTime = 30;
    param.timerPos = 0;
    param.initHook = (MGSEQ_FUNC)fn_1_1F4;
    param.fadeInHook = fn_1_728;
    param.startHook = fn_1_1CD8;
    param.mainHook = fn_1_1D54;
    param.finishHook = fn_1_1E28;
    param.preWinnerHook = fn_1_1EFC;
    param.winnerHook = fn_1_2C6C;
    param.fadeOutHook = 0;
    param.closeHook = 0;
    MgSeqCreate(&param);
}

void fn_1_184(void)
{
    while (omSysExitReq == 0) {
        HuPrcVSleep();
    }
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_1F4(void)
{
    s16 map;
    s16 grp[4];
    s32 i;
    s32 count;
    s16 variant;

    for (i = 0; i < 4; i++) {
        grp[i] = GwPlayerConf[i].grp;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (grp[i] == 0) {
            count++;
        }
    }
    if (count == 1) {
        for (i = 0; i < 4; i++) {
            if (grp[i] != 0) {
                grp[i] = 1;
            }
        }
    }
    else {
        grp[0] = 0;
        grp[1] = 1;
        grp[2] = 1;
        grp[3] = 1;
    }
    lbl_1_bss_4DC = fn_1_9860();
    map = frandmod(10);
    variant = frandmod(7);
    for (i = 0; i < 0x90; i++) {
        lbl_1_bss_150[i] = fn_1_C9F4(i, *(lbl_1_rodata_6A + variant * 0x90 + i));
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (grp[i] == 0) {
            lbl_1_bss_4E0[count] = fn_1_2D24(i, count, 0);
            lbl_1_bss_39C[count] = fn_1_A9A4(i);
            count++;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (grp[i] == 1) {
            lbl_1_bss_4E0[count] = fn_1_2D24(i, count, 1);
            lbl_1_bss_39C[count] = fn_1_A9A4(i);
            count++;
        }
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_390[i] = fn_1_BC28();
        fn_1_BF54(lbl_1_bss_390[i]);
    }
    for (i = 0; i < 0x4C; i++) {
        lbl_1_bss_3AC[i] = fn_1_BFAC(i, frandmod(2));
    }
    for (i = 0; i < 0x40; i++) {
        lbl_1_bss_50[i] = fn_1_DD40();
    }
    lbl_1_bss_30 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_30, (HuVecF *)&lbl_1_rodata_10.pos, (HuVecF *)&lbl_1_rodata_10.aim);
    Hu3DGLightColorSet(lbl_1_bss_30, lbl_1_rodata_10.color.r, lbl_1_rodata_10.color.g, lbl_1_rodata_10.color.b, lbl_1_rodata_10.color.a);
    Hu3DGLightStaticSet(lbl_1_bss_30, 1);
    Hu3DShadowMultiCreate(40.0f, 10.0f, 20000.0f, 1);
    Hu3DShadowMultiTPLvlSet(0.5f, 1);
    Hu3DShadowMultiPosSet((HuVecF *)&lbl_1_rodata_2C[0], (HuVecF *)&lbl_1_rodata_2C[1], (HuVecF *)&lbl_1_rodata_2C[2], 1);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 40.0f, 100.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    lbl_1_bss_2C = 0;
    lbl_1_bss_20 = 1;
    lbl_1_bss_1C = 0;
    MgSeqModeNext();
}

const M518Pos lbl_1_rodata_490[4] = { { 0, 0 }, { 10, 0 }, { 0, 10 }, { 10, 10 } };
const M518PosRot lbl_1_rodata_498[4] = {
    { { -1325.0f, 0.0f, -1100.0f }, { 0.0f, 90.0f, 0.0f } },
    { { 3000.0f, 0.0f, 3000.0f }, { 0.0f, -90.0f, 0.0f } },
    { { 3000.0f, 0.0f, 3000.0f }, { 0.0f, -90.0f, 0.0f } },
    { { 3000.0f, 0.0f, 3000.0f }, { 0.0f, -90.0f, 0.0f } },
};

void fn_1_728(s16 mode, s16 frame)
{
    Vec v;
    Vec rot;
    Vec scale;
    M518Pos p;
    f32 ang;
    s32 i;
    s32 j;
    s32 idx;

    switch (frame) {
        case 0:
            MgSeqModeChangeOff();
            for (j = 0; j < 4; j++) {
                fn_1_3554(lbl_1_bss_4E0[j], lbl_1_rodata_490[j]);
                v = lbl_1_bss_4E0[j]->pos;
                v.y += 8500.0f;
                fn_1_3230(lbl_1_bss_4E0[j], v);
                fn_1_88B4(lbl_1_bss_4E0[j], 90, 90);
            }
            for (j = 0; j < 4; j++) {
                fn_1_BB00(lbl_1_bss_39C[j], lbl_1_rodata_498[j].pos);
                fn_1_BB60(lbl_1_bss_39C[j], lbl_1_rodata_498[j].rot);
            }
            idx = 0;
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 12; j++, idx++) {
                    p.x = j;
                    p.y = i;
                    fn_1_D958(lbl_1_bss_150[idx], p);
                    v = lbl_1_bss_150[idx]->pos;
                    v.y += 4500.0f + (f32)frandmod(3000);
                    fn_1_DA7C(lbl_1_bss_150[idx], v);
                    rot.x = 90.0f * (f32)frandmod(3);
                    rot.y = 90.0f * (f32)frandmod(3);
                    rot.z = 90.0f * (f32)frandmod(3);
                    fn_1_DADC(lbl_1_bss_150[idx], rot);
                    fn_1_D578(lbl_1_bss_150[idx], frandmod(90) + 60, 0);
                }
            }
            idx = 0;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < i + 0x12; j++) {
                    ang = 180.0f * ((1.0f / (f32)(i + 0x12)) * (f32)j);
                    if (ang >= 60.0f && ang < 120.0f) {
                        v.x = (3000.0f + 260.0f * (f32)i) * HuCos(ang);
                        v.z = -(1900.0f + 260.0f * (f32)i) * HuSin(ang);
                        v.y = -200.0f;
                        fn_1_C298(lbl_1_bss_3AC[idx], v);
                        rot.y = 180.0 + HuAtan(v.x, v.z);
                        rot.x = 0.0f;
                        rot.z = 0.0f;
                        fn_1_C2F8(lbl_1_bss_3AC[idx], rot);
                        scale.x = 1.0f - (0.02f * (f32)i);
                        scale.y = 1.0f - (0.02f * (f32)i);
                        scale.z = 1.0f - (0.02f * (f32)i);
                        fn_1_C358(lbl_1_bss_3AC[idx], scale);
                        idx++;
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < i + 0x12; j++) {
                    ang = 180.0f * ((1.0f / (f32)(i + 0x12)) * (f32)j);
                    if (ang >= 60.0f && ang < 120.0f) {
                        v.x = (3000.0f + 260.0f * (f32)i) * HuCos(180.0f + ang);
                        v.z = -(1900.0f + 260.0f * (f32)i) * HuSin(180.0f + ang);
                        v.y = -200.0f;
                        fn_1_C298(lbl_1_bss_3AC[idx], v);
                        rot.y = 180.0 + HuAtan(v.x, v.z);
                        rot.x = 0.0f;
                        rot.z = 0.0f;
                        fn_1_C2F8(lbl_1_bss_3AC[idx], rot);
                        scale.x = 1.0f - (0.02f * (f32)i);
                        scale.y = 1.0f - (0.02f * (f32)i);
                        scale.z = 1.0f - (0.02f * (f32)i);
                        fn_1_C358(lbl_1_bss_3AC[idx], scale);
                        idx++;
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < i + 0x12; j++) {
                    ang = 180.0f * ((1.0f / (f32)(i + 0x12)) * (f32)j);
                    if (ang >= 60.0f && ang < 120.0f) {
                        v.x = (1900.0f + 260.0f * (f32)i) * HuCos(90.0f + ang);
                        v.z = -(3000.0f + 260.0f * (f32)i) * HuSin(90.0f + ang);
                        v.y = -200.0f;
                        fn_1_C298(lbl_1_bss_3AC[idx], v);
                        rot.y = 180.0 + HuAtan(v.x, v.z);
                        rot.x = 0.0f;
                        rot.z = 0.0f;
                        fn_1_C2F8(lbl_1_bss_3AC[idx], rot);
                        scale.x = 1.0f - (0.02f * (f32)i);
                        scale.y = 1.0f - (0.02f * (f32)i);
                        scale.z = 1.0f - (0.02f * (f32)i);
                        fn_1_C358(lbl_1_bss_3AC[idx], scale);
                        idx++;
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < i + 0x12; j++) {
                    ang = 180.0f * ((1.0f / (f32)(i + 0x12)) * (f32)j);
                    if (ang >= 60.0f && ang < 120.0f) {
                        v.x = (1900.0f + 260.0f * (f32)i) * HuCos(-90.0f + ang);
                        v.z = -(3000.0f + 260.0f * (f32)i) * HuSin(-90.0f + ang);
                        v.y = -200.0f;
                        fn_1_C298(lbl_1_bss_3AC[idx], v);
                        rot.y = 180.0 + HuAtan(v.x, v.z);
                        rot.x = 0.0f;
                        rot.z = 0.0f;
                        fn_1_C2F8(lbl_1_bss_3AC[idx], rot);
                        scale.x = 1.0f - (0.02f * (f32)i);
                        scale.y = 1.0f - (0.02f * (f32)i);
                        scale.z = 1.0f - (0.02f * (f32)i);
                        fn_1_C358(lbl_1_bss_3AC[idx], scale);
                        idx++;
                    }
                }
            }
            lbl_1_bss_34.center.x = 0.0f;
            lbl_1_bss_34.center.y = 0.0f;
            lbl_1_bss_34.center.z = 0.0f;
            lbl_1_bss_34.rot.x = -80.0f;
            lbl_1_bss_34.rot.y = 0.0f;
            lbl_1_bss_34.rot.z = 0.0f;
            lbl_1_bss_34.zoom = 5500.0f;
            omCameraViewSet(&lbl_1_bss_34);
            lbl_1_bss_34.center.z = 100.0f;
            lbl_1_bss_34.rot.x = -60.0f;
            lbl_1_bss_34.zoom = 3800.0f;
            omCameraViewMove(&lbl_1_bss_34, 150, 3);
            break;
        case 0xB8:
            HuAudFXPlay(0x705);
            HuAudFXPlay(0x704);
            fn_1_1C3C();
            fn_1_B7A0(lbl_1_bss_39C[0]);
            break;
        case 0xD4:
            fn_1_9D30(lbl_1_bss_4DC);
            fn_1_8E20(lbl_1_bss_4E0[0]);
            break;
        case 0xF2:
            HuAudFXPlay(0x706);
            break;
        case 0x110:
            HuAudFXPlay(0x706);
            break;
        case 0x118:
            MgSeqModeChangeOn();
            break;
    }
}

void fn_1_1C3C(void)
{
    M518Tile *tile;
    s32 j;
    s32 i;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            tile = lbl_1_bss_150[j + i * 12];
            if (tile->state != 1) {
                fn_1_CCC0(tile, 10, (j + i) * 2);
            }
        }
    }
}

void fn_1_1CD8(s16 mode, s16 frame)
{
    s32 i;

    switch (frame) {
        case 0:
            lbl_1_bss_18 = HuAudSStreamPlay(0x32);
            for (i = 0; i < 4; i++) {
                fn_1_BBF4(lbl_1_bss_39C[i]);
            }
            break;
    }
}

void fn_1_1D54(s16 mode, s16 frame)
{
    s32 i;

    switch (frame) {
        case 0:
            lbl_1_bss_2C = 1;
            for (i = 0; i < 4; i++) {
                fn_1_4728(lbl_1_bss_4E0[i]);
            }
            lbl_1_bss_28 = 0;
            lbl_1_bss_24 = 0;
            break;
        default:
            if (lbl_1_bss_24 != 0) {
                lbl_1_bss_2C = 0;
            }
            if (lbl_1_bss_28 != 0) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_1E28(s16 mode, s16 frame)
{
    switch (frame) {
        case 0:
            lbl_1_bss_2C = 0;
            HuAudSStreamFadeOut(lbl_1_bss_18, 100);
            break;
        case 40:
            if (lbl_1_bss_20 != 0) {
                MgSeqWinnerSet(lbl_1_bss_39C[0]->charNo, -1, -1, -1);
            }
            else {
                MgSeqWinnerSet(lbl_1_bss_39C[1]->charNo, lbl_1_bss_39C[2]->charNo, lbl_1_bss_39C[3]->charNo, -1);
            }
            break;
    }
}

char lbl_1_data_0[0x20] = "------------------------> %d\n";

void fn_1_1EFC(s16 mode, s16 frame)
{
    Vec v;
    Vec v2;
    Vec v3;
    f32 ang;
    s32 j;
    s32 idx;
    s32 i;

    switch (frame) {
        case 0:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 30);
            break;
        case 30:
            Hu3DFogSet(4800.0f, 8000.0f, 255, 255, 255);
            for (j = 0; j < 4; j++) {
                fn_1_468C(lbl_1_bss_4E0[j]);
                fn_1_9014(lbl_1_bss_4E0[j]);
            }
            fn_1_9E70(lbl_1_bss_4DC);
            idx = 0;
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 12; j++, idx++) {
                    fn_1_CBDC(lbl_1_bss_150[idx]);
                    v = lbl_1_bss_150[idx]->pos;
                    v.y = -100.0f;
                    fn_1_DA7C(lbl_1_bss_150[idx], v);
                }
            }
            idx = 0;
            for (i = 0; i < 20; i++) {
                for (j = 0; j < 20; j++) {
                    ang = 180.0f * ((1.0f / (f32)(i + 20)) * (f32)j);
                    if (ang >= 80.0f && ang < 100.0f) {
                        v.x = 2000.0 + (800.0f + 260.0f * (f32)i) * HuCos(-90.0f + ang);
                        v.z = -2500.0 - (1500.0f + 260.0f * (f32)i) * HuSin(-90.0f + ang);
                        v.y = -200.0f;
                        fn_1_C298(lbl_1_bss_3AC[idx], v);
                        v3.x = 0.9f;
                        v3.y = 0.9f;
                        v3.z = 0.9f;
                        fn_1_C358(lbl_1_bss_3AC[idx], v3);
                        v.x = -2500.0f;
                        fn_1_C454(lbl_1_bss_3AC[idx], v, 380, i * 10 + frandmod(6) + 60);
                        idx++;
                    }
                }
            }
            OSReport(lbl_1_data_0, idx);
            for (; idx < 0x4C; idx++) {
                fn_1_C264(lbl_1_bss_3AC[idx]);
            }
            OSReport(lbl_1_data_0, idx);
            if (lbl_1_bss_20 != 0) {
                GwPlayer[lbl_1_bss_4E0[0]->playerNo].mgCoin = 10;
                lbl_1_bss_34.center.x = 0.0f;
                lbl_1_bss_34.center.y = 239.16f;
                lbl_1_bss_34.center.z = 100.09f;
                lbl_1_bss_34.rot.x = -18.8f;
                lbl_1_bss_34.rot.y = 0.0f;
                lbl_1_bss_34.rot.z = 0.0f;
                lbl_1_bss_34.zoom = 1186.0f;
                omCameraViewSet(&lbl_1_bss_34);
                lbl_1_bss_34.zoom = 710.89f;
                omCameraViewMove(&lbl_1_bss_34, 600, 0);
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 0.0f;
                fn_1_BDC8(lbl_1_bss_390[0], v);
                fn_1_BEFC(lbl_1_bss_390[0]);
                v.x = 0.0f;
                v.y = 200.0f;
                v.z = 0.0f;
                fn_1_BB00(lbl_1_bss_39C[0], v);
                v2.x = 0.0f;
                v2.y = 0.0f;
                v2.z = 0.0f;
                fn_1_BB60(lbl_1_bss_39C[0], v2);
                fn_1_BBC0(lbl_1_bss_39C[0]);
                fn_1_B600(lbl_1_bss_39C[0]);
                for (j = 0; j < 3; j++) {
                    fn_1_BBC0(lbl_1_bss_39C[j + 1]);
                    v.x = 2000.0f + 200.0f * (f32)j;
                    v.y = -200.0f;
                    v.z = -2400.0f - 100.0f * (f32)j;
                    fn_1_BB00(lbl_1_bss_39C[j + 1], v);
                    v.x = v.x - 3600.0f;
                    fn_1_AB7C(lbl_1_bss_39C[j + 1], v, 240, 0);
                }
            }
            else {
                GwPlayer[lbl_1_bss_4E0[1]->playerNo].mgCoin = 10;
                GwPlayer[lbl_1_bss_4E0[2]->playerNo].mgCoin = 10;
                GwPlayer[lbl_1_bss_4E0[3]->playerNo].mgCoin = 10;
                lbl_1_bss_34.center.x = 0.0f;
                lbl_1_bss_34.center.y = 334.32f;
                lbl_1_bss_34.center.z = 100.09f;
                lbl_1_bss_34.rot.x = -18.8f;
                lbl_1_bss_34.rot.y = 0.0f;
                lbl_1_bss_34.rot.z = 0.0f;
                lbl_1_bss_34.zoom = 1600.0f;
                omCameraViewSet(&lbl_1_bss_34);
                lbl_1_bss_34.zoom = 1124.0f;
                omCameraViewMove(&lbl_1_bss_34, 600, 0);
                for (j = 0; j < 3; j++) {
                    v.x = -400.0f + 400.0f * (f32)j;
                    v.y = 0.0f;
                    v.z = 0.0f;
                    fn_1_BDC8(lbl_1_bss_390[j], v);
                    fn_1_BEFC(lbl_1_bss_390[j]);
                    v.x = -400.0f + 400.0f * (f32)j;
                    v.y = 200.0f;
                    v.z = 0.0f;
                    fn_1_BB00(lbl_1_bss_39C[j + 1], v);
                    v2.x = 0.0f;
                    v2.y = 0.0f;
                    v2.z = 0.0f;
                    fn_1_BB60(lbl_1_bss_39C[j + 1], v2);
                    fn_1_BBC0(lbl_1_bss_39C[j + 1]);
                    fn_1_B600(lbl_1_bss_39C[j + 1]);
                }
                fn_1_BBC0(lbl_1_bss_39C[0]);
                v.x = 2000.0f;
                v.y = -200.0f;
                v.z = -2500.0f;
                fn_1_BB00(lbl_1_bss_39C[0], v);
                v.x = v.x - 3600.0f;
                fn_1_AB7C(lbl_1_bss_39C[0], v, 240, 0);
            }
            break;
        case 40:
            WipeColorSet(255, 255, 255);
            WipeCreate(1, 0, 30);
            break;
        case 80:
            MgSeqModeNext();
            break;
    }
}

void fn_1_2C6C(s16 mode, s16 frame)
{
    s32 i;

    switch (frame) {
        case 0:
            if (lbl_1_bss_20 != 0) {
                fn_1_B6AC(lbl_1_bss_39C[0]);
                return;
            }
            for (i = 0; i < 3; i++) {
                fn_1_B6AC(lbl_1_bss_39C[i + 1]);
            }
            break;
    }
}

void fn_1_2CFC(void)
{
    omOvlReturnEx(0, 1);
}

const M518ModelPair lbl_1_rodata_5BC[13] = {
    { { 0x4C0014, 0x4C0022 } },
    { { 0x4C0015, 0x4C0022 } },
    { { 0x4C0016, 0x4C0022 } },
    { { 0x4C0017, 0x4C0022 } },
    { { 0x4C0018, 0x4C0022 } },
    { { 0x4C0019, 0x4C0022 } },
    { { 0x4C001A, 0x4C0022 } },
    { { 0x4C001B, 0x4C0022 } },
    { { 0x4C001C, 0x4C0022 } },
    { { 0x4C001D, 0x4C0022 } },
    { { 0x4C001E, 0x4C0022 } },
    { { 0x4C001F, 0x4C0022 } },
    { { 0x4C0020, 0x4C0022 } },
};
const M518ModelPair lbl_1_rodata_624[13] = {
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
    { { 0x4C0021, -1 } },
};
const M518Size lbl_1_rodata_68C[2] = { { 0, 1, 8, 1 }, { 1, 2, 40, 20 } };

M518Player *fn_1_2D24(s16 playerNo, s16 slot, s16 kind)
{
    M518Player *p;
    s32 i;

    p = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Player), HU_MEMNUM_OVL);
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->rot.x = 0.0f;
    p->rot.y = 0.0f;
    p->rot.z = 0.0f;
    p->scale.x = 1.0f;
    p->scale.y = 1.0f;
    p->scale.z = 1.0f;
    p->unk74.x = 0.0f;
    p->unk74.y = 0.0f;
    p->unk74.z = 0.0f;
    p->unk80.x = 0.0f;
    p->unk80.y = 0.0f;
    p->unk80.z = 0.0f;
    p->unk8C.x = 1.0f;
    p->unk8C.y = 1.0f;
    p->unk8C.z = 1.0f;
    p->prevGrid.x = 0;
    p->prevGrid.y = 0;
    p->slot = slot;
    p->playerNo = playerNo;
    p->padNo = GwPlayerConf[playerNo].padNo;
    p->unkD0 = 0;
    p->unkD2 = 0;
    p->unkD4 = 0;
    p->kind = kind;
    p->charNo = GwPlayerConf[playerNo].charNo;
    p->unkB4 = GwPlayerConf[playerNo].type;
    p->unkC0 = GwPlayerConf[playerNo].dif;
    p->unk12 = lbl_1_rodata_68C[kind].a;
    p->unkA0 = lbl_1_rodata_68C[kind].b;
    p->unk1A = lbl_1_rodata_68C[kind].c;
    p->unk1C = lbl_1_rodata_68C[kind].d;
    p->unk18 = 0;
    p->unkA4 = 0;
    p->unkBC = 0;
    p->unkCA = 0;
    p->unkC6 = 0;
    p->unkAC = 0;
    p->unkD8 = fn_1_DC14(40);
    for (i = 0; i < 4; i++) {
        p->unkDC[i] = fn_1_DC14(40);
    }
    switch (p->kind) {
        case 0:
            for (i = 0; i < 2; i++) {
                p->mdl[i] = -1;
                if (lbl_1_rodata_5BC[p->charNo].id[i] != -1) {
                    p->mdl[i] = Hu3DModelCreateData(lbl_1_rodata_5BC[p->charNo].id[i]);
                }
            }
            Hu3DModelAttrSet(p->mdl[0], 0x40000002);
            Hu3DModelAttrSet(p->mdl[1], 1);
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                p->mdl[i] = -1;
                if (lbl_1_rodata_624[p->charNo].id[i] != -1) {
                    p->mdl[i] = Hu3DModelCreateData(lbl_1_rodata_624[p->charNo].id[i]);
                }
            }
            Hu3DModelAttrSet(p->mdl[0], 0x40000002);
            Hu3DMotionTimeSet(p->mdl[0], p->charNo);
            break;
    }
    Hu3DModelShadowSet(p->mdl[0]);
    p->state = 0;
    p->prevState = 0;
    p->proc = HuPrcChildCreate(fn_1_31F0, slot + 0x1000, 0x3000, 0, HuPrcCurrentGet());
    p->proc->property = p;
    return p;
}

void (*lbl_1_data_20[5])(M518Player *) = { fn_1_4698, fn_1_4B80, fn_1_83FC, fn_1_8E2C, fn_1_88C8 };

void fn_1_31F0(void)
{
    M518Player *p = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_20[p->state](p);
    }
}

void fn_1_3230(M518Player *p, Vec pos)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            Hu3DModelPosSet(p->mdl[i], pos.x, pos.y, pos.z);
        }
    }
    p->pos = pos;
}

void fn_1_32C8(M518Player *p, Vec rot)
{
    Mtx m;
    Mtx *mtx;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            mtx = &Hu3DData[p->mdl[i]].mtx;
            PSMTXIdentity(*mtx);
            PSMTXIdentity(m);
            PSMTXRotRad(m, 'x', 0.017453292f * rot.x);
            PSMTXConcat(*mtx, m, *mtx);
            PSMTXRotRad(m, 'y', 0.017453292f * rot.y);
            PSMTXConcat(*mtx, m, *mtx);
            PSMTXRotRad(m, 'z', 0.017453292f * rot.z);
            PSMTXConcat(*mtx, m, *mtx);
            Hu3DModelRotSet(p->mdl[i], 0.0f, 0.0f, 0.0f);
        }
    }
    p->rot = rot;
}

void fn_1_3440(M518Player *p, Vec scale)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            Hu3DModelScaleSet(p->mdl[i], scale.x, scale.y, scale.z);
        }
    }
    p->scale = scale;
}

void fn_1_34D8(M518Player *p, f32 tpLvl)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            Hu3DModelTPLvlSet(p->mdl[i], tpLvl);
        }
    }
    p->tpLvl = tpLvl;
}

void fn_1_3554(M518Player *p, M518Pos pos)
{
    Vec v;
    Vec w;
    s32 i;

    if ((s8)p->grid.x != (s8)pos.x || (s8)p->grid.y != (s8)pos.y) {
        p->prevGrid.x = pos.x;
        p->prevGrid.y = pos.y;
    }
    p->grid.x = pos.x;
    p->grid.y = pos.y;
    v.x = 200.0f * (f32)((s8)p->grid.x - 6) + 200.0f * (f32)p->unkA0 * 0.5f;
    v.z = 200.0f * (f32)((s8)p->grid.y - 6) + 200.0f * (f32)p->unkA0 * 0.5f;
    v.y = -30.0f + 200.0f * (f32)p->unkA0 * 0.5f;
    w = v;
    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            Hu3DModelPosSet(p->mdl[i], w.x, w.y, w.z);
        }
    }
    p->pos = w;
}

void fn_1_37D0(M518Player *p, M518Pos pos, u16 flags)
{
    M518Tile *tile;
    u16 v;
    s16 owner;

    v = fn_1_A268(lbl_1_bss_4DC, pos);
    if ((v & 0x40) == 0 || (owner = v & 0xF, owner == p->slot)) {
        fn_1_A200(lbl_1_bss_4DC, pos, flags);
        // ORIGINAL BUG: fn_1_A200 ignores positions outside the 12x12 grid, but the tile lookup
        // below is not range checked (out-of-bounds read of lbl_1_bss_150, then a deref of it).
#ifdef TARGET_PC
        if ((s8)pos.x < 0 || (s8)pos.x >= 12 || (s8)pos.y < 0 || (s8)pos.y >= 12) {
            return;
        }
#endif
        tile = lbl_1_bss_150[(s8)pos.x + (s8)pos.y * 12];
        if ((flags & 0x40) != 0 && (tile->state == 2 || tile->state == 0)) {
            fn_1_CE54(tile, 30.0f, 10, p->unk1A - p->unk18, p->slot);
        }
    }
}

static inline void M518ClearCell(M518Player *p, M518Pos pos)
{
    u16 v;
    s16 owner;

    v = fn_1_A268(lbl_1_bss_4DC, pos);
    if ((v & 0x40) == 0 || (owner = v & 0xF, owner == p->slot)) {
        fn_1_A200(lbl_1_bss_4DC, pos, 0);
    }
}

const u8 lbl_1_rodata_6A8[10] = { 1, 0, 1, 1, 1, 1, 1, 1, 0, 1 };
const u8 lbl_1_rodata_6B2[0x16] = { 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0 };

void fn_1_3904(M518Player *p)
{
    s32 unused;
    f32 dist;
    f32 a;
    f32 b;
    f32 c;
    const u8 *shape;
    M518Pos pos;
    u16 flags;
    s32 level;
    s32 j;
    s32 i;

    if (p->rot.y - p->unk80.y < 0.0f) {
        a = -(p->rot.y - p->unk80.y);
    }
    else {
        a = p->rot.y - p->unk80.y;
    }
    if (p->rot.x - p->unk80.x < 0.0f) {
        b = -(p->rot.x - p->unk80.x);
    }
    else {
        b = p->rot.x - p->unk80.x;
    }
    if (p->rot.z - p->unk80.z < 0.0f) {
        c = -(p->rot.z - p->unk80.z);
    }
    else {
        c = p->rot.z - p->unk80.z;
    }
    dist = c + (b + a);
    if (dist == 0.0f) {
        level = 0;
    }
    else if (dist > 0.0f && dist < 28.0f) {
        level = 1;
    }
    else if (dist >= 28.0f && dist < 62.0f) {
        level = 2;
    }
    else if (dist >= 62.0f && dist < 90.0f) {
        level = 3;
    }
    else {
        level = 4;
    }
    switch (p->unkA0) {
        case 1:
            shape = &lbl_1_rodata_6A8[level * 2];
            break;
        case 2:
            shape = &lbl_1_rodata_6B2[level * 4];
            break;
    }
    flags = p->slot | 0x40;
    unused = 0;
    switch (p->unk14) {
        case 0:
            for (i = 0; i < p->unkA0; i++) {
                for (j = 0; j < p->unkA0 * 2; j++) {
                    pos.x = p->unkA0 + (p->ugrid.x - j) - 1;
                    pos.y = p->ugrid.y + i;
                    if (shape[j] != 0) {
                        fn_1_37D0(p, pos, flags);
                    }
                    else {
                        fn_1_37D0(p, pos, 0);
                    }
                }
            }
            return;
        case 1:
            for (i = 0; i < p->unkA0; i++) {
                for (j = 0; j < p->unkA0 * 2; j++) {
                    pos.x = p->ugrid.x + j;
                    pos.y = p->ugrid.y + i;
                    if (shape[j] != 0) {
                        fn_1_37D0(p, pos, flags);
                    }
                    else {
                        fn_1_37D0(p, pos, 0);
                    }
                }
            }
            return;
        case 2:
            for (i = 0; i < p->unkA0 * 2; i++) {
                for (j = 0; j < p->unkA0; j++) {
                    pos.x = p->ugrid.x + j;
                    pos.y = p->unkA0 + (p->ugrid.y - i) - 1;
                    if (shape[i] != 0) {
                        fn_1_37D0(p, pos, flags);
                    }
                    else {
                        fn_1_37D0(p, pos, 0);
                    }
                }
            }
            return;
        case 3:
            for (i = 0; i < p->unkA0 * 2; i++) {
                for (j = 0; j < p->unkA0; j++) {
                    pos.x = p->ugrid.x + j;
                    pos.y = p->ugrid.y + i;
                    if (shape[i] != 0) {
                        fn_1_37D0(p, pos, flags);
                    }
                    else {
                        fn_1_37D0(p, pos, 0);
                    }
                }
            }
            return;
        case 4:
            for (i = 0; i < p->unkA0; i++) {
                for (j = 0; j < p->unkA0; j++) {
                    pos.x = p->ugrid.x + j;
                    pos.y = p->ugrid.y + i;
                    fn_1_37D0(p, pos, flags);
                }
            }
    }
}

// NONMATCHING: original packs with rlwimi (bitfield-style insert); same value
// NONMATCHING: original packs the two u8 bytes with rlwimi (insert) instead of slwi+or; same value (disjoint byte fields)
u32 fn_1_4674(M518Player *p)
{
    return (p->ugrid.x << 24) | (p->ugrid.y << 16);
}

void fn_1_468C(M518Player *p)
{
    p->state = 0;
}

void fn_1_4698(M518Player *p)
{
    s32 i;
    s16 cur;
    s16 prev;
    s32 n;

    while (1) {
        n = 1;
        for (i = 0; i < n; i++) {
            HuPrcVSleep();
            cur = ((M518Player *)HuPrcCurrentGet()->property)->state;
            prev = ((M518Player *)HuPrcCurrentGet()->property)->prevState;
            ((M518Player *)HuPrcCurrentGet()->property)->prevState = cur;
            if (cur != prev) {
                return;
            }
        }
    }
}

void fn_1_4728(M518Player *p)
{
    p->state = 1;
}

void fn_1_4734(f32 *a, f32 *b)
{
    f32 tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

void fn_1_4760(Vec *rot, Vec *vel)
{
    Vec r;

    r.x = fmod(rot->x, 360.0);
    r.y = fmod(rot->y, 360.0);
    r.z = fmod(rot->z, 360.0);
    if (r.x == 90.0f || r.x == -270.0f) {
        f32 t = vel->z;
        vel->z = vel->y;
        vel->y = t;
    }
    if (r.x == -90.0f || r.x == 270.0f) {
        f32 t = vel->z;
        vel->z = vel->y;
        vel->y = t;
        vel->y *= -1.0f;
    }
    if (r.y == 90.0f || r.y == -270.0f) {
        f32 t = vel->z;
        vel->z = vel->x;
        vel->x = t;
    }
    if (r.y == -90.0f || r.y == 270.0f) {
        f32 t = vel->z;
        vel->z = vel->x;
        vel->x = t;
        vel->x *= -1.0f;
    }
    if (r.x == -180.0f || r.x == 180.0f) {
        vel->z *= -1.0f;
    }
    if (r.y == -180.0f || r.y == 180.0f) {
        vel->z *= -1.0f;
    }
    if ((r.x == -270.0f && r.y == -90.0f) || (r.x == 270.0f && r.y == -90.0f) || (r.x == -90.0f && r.y == 270.0f) || (r.x == 90.0f && r.y == 270.0f)
        || (r.x == -90.0f && r.y == -90.0f) || (r.x == 90.0f && r.y == -90.0f) || (r.x == -270.0f && r.y == 270.0f) || (r.x == 270.0f && r.y == 270.0f)) {
        vel->z *= -1.0f;
    }
}

const Vec lbl_1_rodata_6E8[4] = { { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 1.0f } };
const Vec lbl_1_rodata_718[4] = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };

char lbl_1_data_34[0x2C] = "[ CRUSH DATA ] T:%.2f  A1:%.2f  A2:%.2f\n";

#define M518_ABS(x) (((x) < 0.0f) ? -(x) : (x))

// NONMATCHING: logic follows the asm (move/crush loop); locals/temp copies of M518Pos and register allocation differ
void fn_1_4B80(M518Player *p)
{
    Vec sv;
    Vec np;
    Vec nr;
    Vec ev;
    Vec rv;
    Mtx rm;
    MtxPtr mtx;
    M518Pos cur;
    M518Pos q;
    M518Player *o;
    M518Player *hit;
    f32 t;
    f32 a1;
    f32 a2;
    f32 hitA1;
    f32 hitA2;
    f32 fx;
    f32 u;
    s32 step;
    s32 k;
    s32 i;
    s32 j;
    s32 blocked;
    s32 hitFlag;
    u16 cell;

    p->unkC4 = 4;
    p->unkC2 = 0;
    p->unkC6 = 0;
    p->unkB8 = 0;
    while (1) {
        cur = p->grid;
        p->unkB0 = 0;
        while (1) {
            if (lbl_1_bss_2C != 0) {
                cur = p->grid;
                fn_1_3554(p, cur);
                if (p->unkB4 != 0) {
                    fn_1_6D84(p);
                } else {
                    fn_1_6CFC(p);
                }
                p->unk14 = 4;
                if (p->unkD0 >= 0x14) {
                    p->unk14 = 1;
                }
                if (p->unkD0 <= -0x14) {
                    p->unk14 = 0;
                }
                if (p->unkD2 >= 0x14) {
                    p->unk14 = 2;
                }
                if (p->unkD2 <= -0x14) {
                    p->unk14 = 3;
                }
                if (p->unk14 == 4) {
                    fn_1_3904(p);
                    M518_WAIT(M518Player, 1);
                    continue;
                }
                switch (p->kind) {
                case 0:
                    switch (p->unk14) {
                        case 0:
                            sv.x = 50.0f + (p->pos.x - (200.0f * (f32)p->unkA0 * 0.5f));
                            sv.z = p->pos.z;
                            break;
                        case 1:
                            sv.x = (p->pos.x + (200.0f * (f32)p->unkA0 * 0.5f)) - 50.0f;
                            sv.z = p->pos.z;
                            break;
                        case 2:
                            sv.x = p->pos.x;
                            sv.z = 50.0f + (p->pos.z - (200.0f * (f32)p->unkA0 * 0.5f));
                            break;
                        case 3:
                            sv.x = p->pos.x;
                            sv.z = (p->pos.z + (200.0f * (f32)p->unkA0 * 0.5f)) - 50.0f;
                            break;
                    }
                    sv.y = 0.0f;
                    CharEffectSmokeCreate(1, (HuVecF *)&sv);
                    break;
                }
                cur = p->grid;
                step = 0;
                while (1) {
                    p->unk74 = p->pos;
                    p->unk80 = p->rot;
                    p->unk5C = lbl_1_rodata_6E8[p->unk14];
                    p->unk68 = lbl_1_rodata_718[p->unk14];
                    rv = p->unk80;
                    fn_1_4760(&rv, &p->unk68);
                    while (step < p->unk1A) {
                        if (step == 1 && p->kind == 0) {
                            if (p->unkAC % 2 == 0) {
                                fn_1_E7B4(0x6F9, p->pos);
                            } else {
                                fn_1_E7B4(0x6FA, p->pos);
                            }
                        }
                        fn_1_9D98(lbl_1_bss_4DC);
                        fn_1_9E70(lbl_1_bss_4DC);
                        for (i = 0; i < 4; i++) {
                            if (lbl_1_bss_4E0[i] != p) {
                                fn_1_3904(lbl_1_bss_4E0[i]);
                            }
                        }
                        p->unk18 = step + 1;
                        t = 1.0 - HuCos(90.0f * ((1.0f / (f32)p->unk1A) * (f32)(step + 1)));
                        hitFlag = 0;
                        blocked = 0;
                        for (k = 0; k < p->unkA0; k++) {
                            switch (p->unk14) {
                                case 0:
                                    if (t < 1.0f) {
                                        fx = 1.0f + ((f32)p->unkA0 * t);
                                    } else {
                                        fx = (f32)p->unkA0;
                                    }
                                    q.x = p->grid.x - (s32)fx;
                                    q.y = p->grid.y + k;
                                    break;
                                case 1:
                                    if (t < 1.0f) {
                                        fx = (f32)p->unkA0 + ((f32)p->unkA0 * t);
                                    } else {
                                        fx = (f32)p->unkA0;
                                    }
                                    q.x = p->grid.x + (s32)fx;
                                    q.y = p->grid.y + k;
                                    break;
                                case 2:
                                    q.x = p->grid.x + k;
                                    if (t < 1.0f) {
                                        fx = 1.0f + ((f32)p->unkA0 * t);
                                    } else {
                                        fx = (f32)p->unkA0;
                                    }
                                    q.y = p->grid.y - (s32)fx;
                                    break;
                                case 3:
                                    q.x = p->grid.x + k;
                                    if (t < 1.0f) {
                                        fx = (f32)p->unkA0 + ((f32)p->unkA0 * t);
                                    } else {
                                        fx = (f32)p->unkA0;
                                    }
                                    q.y = p->grid.y + (s32)fx;
                                    break;
                            }
                            cell = fn_1_A268(lbl_1_bss_4DC, q);
                            if ((cell & 0x80) != 0) {
                                blocked = 1;
                            } else if ((cell & 0x40) != 0 && (cell & 0xF) != p->slot) {
                                o = lbl_1_bss_4E0[cell & 0xF];
                                a1 = M518_ABS(p->rot.z - p->unk80.z) + (M518_ABS(p->rot.x - p->unk80.x) + M518_ABS(p->rot.y - p->unk80.y));
                                a2 = M518_ABS(o->rot.z - o->unk80.z) + (M518_ABS(o->rot.x - o->unk80.x) + M518_ABS(o->rot.y - o->unk80.y));
                                if ((p->unk12 == 0 && o->unk12 == 1) || (p->unk12 == 1 && o->unk12 == 1)) {
                                    if (a2 == 0.0f) {
                                        blocked = 1;
                                    } else if (o->unk14 == lbl_1_rodata_50[p->unk14] && o->unk12 == p->unk12) {
                                        if (a1 + a2 >= 62.0f && a1 < a2) {
                                            blocked = 1;
                                        }
                                    } else if (o->unk14 == p->unk14 && o->unkA0 == p->unkA0) {
                                        if (a2 < 6.0f) {
                                            blocked = 1;
                                        }
                                    } else {
                                        blocked = 1;
                                    }
                                } else if (p->unk12 == 1 && o->unk12 == 0 && o->state != 2) {
                                    hitA1 = a1;
                                    hitA2 = a2;
                                    hit = o;
                                    hitFlag = 1;
                                } else if (o->state == 2) {
                                    blocked = 1;
                                }
                            }
                        }
                        if (hitFlag != 0 && blocked == 0 && lbl_1_bss_24 == 0 && p->unkA4 == 0) {
                            o = hit;
                            a1 = hitA1;
                            a2 = hitA2;
                            if (o->unk14 == 4
                                || ((o->unk14 == p->unk14 || o->unk14 == lbl_1_rodata_50[p->unk14]) && t < 0.5f && a1 >= 0.0f && a2 < 45.0f)
                                || (t >= 0.5f && a1 >= 45.0f && a2 < 45.0f)
                                || ((o->unk14 != p->unk14 || o->unk14 != lbl_1_rodata_50[p->unk14]) && t < 0.5f && a1 >= 0.0f && a2 > 28.0f && a2 < 62.0f)
                                || (t >= 0.5f && a1 >= 45.0f && a2 > 28.0f && a2 < 62.0f)) {
                                OSReport(lbl_1_data_34, t, a1, a2);
                                omVibrate(p->playerNo, 0x28, 0xC, 0);
                                omVibrate(o->playerNo, 0x28, 0xC, 0);
                                fn_1_83E8(o, p->unk1A - step, 0);
                                lbl_1_bss_24 = 1;
                                lbl_1_bss_1C = 1;
                                lbl_1_bss_20 = 0;
                                p->unkA4 = 1;
                            }
                        }
                        fn_1_9E04(lbl_1_bss_4DC);
                        if (p->unk12 == 0 && step > 0) {
                            blocked = 0;
                        }
                        if (blocked != 0 && p->unkA4 == 0) {
                            break;
                        }
                        np.x = p->unk74.x + (t * (200.0f * (p->unk5C.x * (f32)p->unkA0)));
                        np.z = p->unk74.z + (t * (200.0f * (p->unk5C.z * (f32)p->unkA0)));
                        np.y = p->unk74.y + (0.17319999635219574 * ((200.0f * (f32)p->unkA0) * HuSin(180.0f * t)));
                        nr.x = p->unk80.x + (p->unk68.x * (90.0f * t));
                        nr.z = p->unk80.z + (p->unk68.z * (90.0f * t));
                        nr.y = p->unk80.y + (p->unk68.y * (90.0f * t));
                        for (i = 0; i < 2; i++) {
                            if (p->mdl[i] != -1) {
                                Hu3DModelPosSet(p->mdl[i], np.x, np.y, np.z);
                            }
                        }
                        p->pos = np;
                        for (i = 0; i < 2; i++) {
                            if (p->mdl[i] != -1) {
                                mtx = Hu3DData[p->mdl[i]].mtx;
                                PSMTXIdentity(mtx);
                                PSMTXIdentity(rm);
                                PSMTXRotRad(rm, 'x', 0.017453292f * nr.x);
                                PSMTXConcat(mtx, rm, mtx);
                                PSMTXRotRad(rm, 'y', 0.017453292f * nr.y);
                                PSMTXConcat(mtx, rm, mtx);
                                PSMTXRotRad(rm, 'z', 0.017453292f * nr.z);
                                PSMTXConcat(mtx, rm, mtx);
                                Hu3DModelRotSet(p->mdl[i], 0.0f, 0.0f, 0.0f);
                            }
                        }
                        p->rot = nr;
                        fn_1_3904(p);
                        M518_WAIT(M518Player, 1);
                        step++;
                    }
                    if (step > 0 && step < p->unk1A && p->unkB0 == 0) {
                        p->unkB0 = 1;
                        if (p->kind == 1) {
                            fn_1_E7B4(0x6FE, p->pos);
                        }
                        p->rot.x = p->unk80.x + 90.0f * p->unk68.x;
                        p->rot.z = p->unk80.z + 90.0f * p->unk68.z;
                        p->rot.y = p->unk80.y + 90.0f * p->unk68.y;
                        cur.x += p->unkA0 * (s32)p->unk5C.x;
                        cur.y += p->unkA0 * (s32)p->unk5C.z;
                        fn_1_3554(p, cur);
                        p->unk14 = lbl_1_rodata_50[p->unk14];
                        fn_1_3904(p);
                        for (j = 0; j < p->unk1A; j++) {
                            u = (1.0f / (f32)p->unk1A) * (f32)(j + 1);
                            if (1.0 - HuCos(90.0f * u) >= (1.0f - t)) {
                                step = j;
                                break;
                            }
                        }
                        continue;
                    }
                    break;
                }
                p->unk14 = 4;
                p->unk74 = p->pos;
                p->unk80 = p->rot;
                if (step == 0) {
                    M518_WAIT(M518Player, 1);
                } else {
                    if (p->kind == 1) {
                        switch (p->slot) {
                            case 1:
                                fn_1_E7B4(0x6FC, p->pos);
                                break;
                            case 2:
                                fn_1_E7B4(0x6FB, p->pos);
                                break;
                            case 3:
                                fn_1_E7B4(0x6FD, p->pos);
                                break;
                        }
                    }
                    cur.x += p->unkA0 * (s32)p->unk5C.x;
                    cur.y += p->unkA0 * (s32)p->unk5C.z;
                    fn_1_3554(p, cur);
                    switch (p->kind) {
                    case 1:
                        ev.x = p->pos.x;
                        ev.z = p->pos.z;
                        ev.y = 0.0f;
                        fn_1_E508(ev, 200.0f);
                        break;
                    }
                    M518_WAIT(M518Player, p->unk1C);
                }
                p->unkAC++;
                break;
            } else {
                p->state = 0;
                while (1) {
                    M518_WAIT(M518Player, 1);
                }
            }
        }
    }
}

const u16 lbl_1_rodata_768[5][0x144] = {
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        3, 14, 224, 128, 256, 1280, 4095, 4095, 4095, 4095, 128, 224, 14, 3, 0, 0, 0, 0,
        3, 14, 224, 128, 256, 1280, 4095, 4095, 4095, 4095, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 4095, 4095, 4095, 4095, 1280, 256, 128, 224, 14, 3,
        0, 0, 0, 0, 3, 14, 224, 128, 4095, 4095, 4095, 4095, 1280, 256, 128, 224, 14, 3,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 1280, 4095, 4095, 1280, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 1280, 4095, 4095, 1280, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 256, 4095, 4095, 256, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 4095, 4095, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 1280, 4095, 4095, 1280, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 1280, 4095, 4095, 1280, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 256, 4095, 4095, 256, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 4095, 4095, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 1280, 4095, 4095, 1280, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 3, 14, 224, 128, 256, 1280, 4095, 4095, 1280, 256, 128, 224, 14, 3, 0, 0,
        0, 0, 0, 3, 14, 224, 128, 256, 1280, 1280, 256, 128, 224, 14, 3, 0, 0, 0,
        0, 0, 0, 0, 3, 14, 224, 128, 256, 256, 128, 224, 14, 3, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 14, 224, 128, 128, 224, 14, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 3, 14, 224, 224, 14, 3, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 3, 14, 14, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};

void fn_1_6C0C(M518Player *p)
{
    M518Pos pos;
    s32 j;
    s32 i;

    if (p->kind == 1) {
        for (i = 0; i < 0x12; i++) {
            for (j = 0; j < 0x12; j++) {
                pos.x = p->grid.x + j - 8;
                pos.y = p->grid.y + i - 8;
                fn_1_9C4C(lbl_1_bss_4DC, pos, lbl_1_rodata_768[p->unk14][j + i * 0x12]);
            }
        }
    }
}

void fn_1_6CFC(M518Player *p)
{
    p->unkD4 = 0;
    p->unkD0 = 0;
    p->unkD2 = 0;
    if (lbl_1_bss_2C != 0) {
        p->unkD4 = HuPadBtnDown[p->padNo];
        p->unkD0 = HuPadStkX[p->padNo];
        p->unkD2 = HuPadStkY[p->padNo];
    }
}

void fn_1_6D84(M518Player *p)
{
    p->unkD4 = 0;
    p->unkD0 = 0;
    p->unkD2 = 0;
    if (lbl_1_bss_2C != 0) {
        switch (p->unk12) {
            case 0:
                fn_1_6E08(p);
                return;
            case 1:
                fn_1_7908(p);
                break;
        }
    }
}

const s16 lbl_1_rodata_1410[4] = { 8, 8, 9, 10 };
const s16 lbl_1_rodata_1418[4] = { 120, 90, 60, 30 };

// NONMATCHING: CPU AI (cursor/piece), logic verified against draft; register allocation and arg-temp spills differ
void fn_1_6E08(M518Player *p)
{
    M518Player *o;
    M518Pos tgt;
    M518Pos mn;
    M518Pos mx;
    M518Pos q;
    s16 score[4];
    s16 len[4];
    s32 idx;
    s32 bestDir2;
    u16 minv;
    u16 bestLen;
    s32 moved;
    s32 sum;
    s32 bestDir;
    u16 here;
    s32 i;
    s32 x;
    s32 y;
    s32 d;
    s32 k;
    u16 v;
    s32 rnd;

    fn_1_9BF0(lbl_1_bss_4DC);
    for (i = 1; i < 4; i++) {
        o = lbl_1_bss_4E0[i];
        if (o->kind == 1) {
            for (y = 0; y < 0x12; y++) {
                for (x = 0; x < 0x12; x++) {
                    q.x = o->ugrid.x + x - 8;
                    q.y = o->ugrid.y + y - 8;
                    fn_1_9C4C(lbl_1_bss_4DC, q, lbl_1_rodata_768[o->unk14][x + y * 0x12]);
                }
            }
        }
    }
    if (fn_1_DD0C(p->unkD8) != 0) {
        fn_1_A2D8(lbl_1_bss_4DC, p->grid, 0xA);
        here = fn_1_9CBC(lbl_1_bss_4DC, p->grid);
        moved = 0;
        mn.x = 12;
        mn.y = 12;
        mx.x = 0;
        mx.y = 0;
        for (i = 1; i < 4; i++) {
            o = lbl_1_bss_4E0[i];
            if (mn.x > o->ugrid.x) {
                mn.x = o->ugrid.x;
            }
            if (mn.y > o->ugrid.y) {
                mn.y = o->ugrid.y;
            }
            if (mx.x < o->ugrid.x + 1) {
                mx.x = o->ugrid.x + 1;
            }
            if (mx.y < o->ugrid.y + 1) {
                mx.y = o->ugrid.y + 1;
            }
        }
        if (here == 0) {
            if (frandmod(lbl_1_rodata_1418[p->unkC0]) == 0) {
                for (i = 0; i < 0x3C; i++) {
                    tgt.x = p->grid.x + frandmod(7) - 3;
                    tgt.y = p->grid.y + frandmod(7) - 3;
                    if (fn_1_9CBC(lbl_1_bss_4DC, tgt) == 0) {
                        moved = 1;
                    }
                }
            }
        } else {
            for (d = 0; d < 4; d++) {
                sum = 0;
                score[d] = -1;
                len[d] = 0;
                if (p->unkC4 != lbl_1_rodata_50[d] || (p->unkC0 != 1 && p->unkC0 != 2 && p->unkC0 != 3)) {
                    for (k = 1; k < lbl_1_rodata_1410[p->unkC0]; k++) {
                        tgt.x = p->grid.x + k * lbl_1_rodata_60[d][0];
                        tgt.y = p->grid.y + k * lbl_1_rodata_60[d][1];
                        v = fn_1_9CBC(lbl_1_bss_4DC, tgt);
                        if (v >= 0x500) {
                            if (v >= 0xFFF && v < 0xFFFF) {
                                sum += 0x200;
                            }
                            break;
                        }
                        sum += v;
                    }
                    score[d] = sum;
                    len[d] = k - 1;
                }
            }
            switch (p->unkC0) {
                case 2:
                case 3: {
                    if (mn.y - 2 < p->grid.y && mx.y + 2 >= p->grid.y) {
                        if (mn.x >= 2 && p->grid.x >= 2 && mn.x > p->grid.x) {
                            len[2] = 0;
                            len[3] = 0;
                            len[1] = len[1] / 2;
                        }
                        if (mx.x < 10 && p->grid.x < 10 && mx.x < p->grid.x) {
                            len[2] = 0;
                            len[3] = 0;
                            len[0] = len[0] / 2;
                        }
                    }
                    if (mn.x - 2 < p->grid.x && mx.x + 2 >= p->grid.x) {
                        if (mn.y >= 2 && p->grid.y >= 2 && mn.y > p->grid.y) {
                            len[0] = 0;
                            len[1] = 0;
                            len[3] = len[3] / 2;
                        }
                        if (mx.y < 10 && p->grid.y < 10 && mx.y < p->grid.y) {
                            len[0] = 0;
                            len[1] = 0;
                            len[2] = len[2] / 2;
                        }
                    }
                    break;
                }
            }
            rnd = frandmod(4);
            for (d = 0; d < 4; d++) {
                bestDir = 4;
                bestLen = 0;
                for (k = 0; k < 4; k++) {
                    idx = (rnd + k) % 4;
                    if (bestLen < len[idx]) {
                        bestLen = len[idx];
                        bestDir = idx;
                    }
                }
                // ORIGINAL BUG: when bestDir is 4 (all lengths 0) the check is skipped and the
                // stores below write score[4] and len[4], past the arrays
                if (bestDir < 4 && score[bestDir] < 0xFFF) {
                    moved = 1;
                    break;
                }
#ifdef TARGET_PC
                if (bestDir >= 4) {
                    continue;
                }
#endif
                score[bestDir] = -1;
                len[bestDir] = 0;
            }
            if (moved != 0) {
                tgt.x = p->grid.x + bestLen * lbl_1_rodata_60[bestDir][0];
                tgt.y = p->grid.y + bestLen * lbl_1_rodata_60[bestDir][1];
            } else {
                fn_1_9CBC(lbl_1_bss_4DC, p->grid);
                for (d = 0; d < 4; d++) {
                    idx = (rnd + d) % 4;
                    score[d] = -1;
                    score[d] = 0;
                    for (k = 1; k < 3; k++) {
                        tgt.x = p->grid.x + k * lbl_1_rodata_60[idx][0];
                        tgt.y = p->grid.y + k * lbl_1_rodata_60[idx][1];
                        score[d] += fn_1_9CBC(lbl_1_bss_4DC, tgt);
                    }
                }
                minv = 0xFFFF;
                bestDir2 = 4;
                for (d = 0; d < 4; d++) {
                    idx = (rnd + d) % 4;
                    if (minv > score[idx]) {
                        minv = score[idx];
                        bestDir2 = idx;
                    }
                }
                if (bestDir2 < 4) {
                    tgt.x = p->grid.x + lbl_1_rodata_60[bestDir2][0];
                    tgt.y = p->grid.y + lbl_1_rodata_60[bestDir2][1];
                    moved = 1;
                }
            }
        }
        if (moved != 0) {
            fn_1_9080(p, tgt);
            p->unkC6 = 4;
        }
    } else if (p->unkC6 == 0) {
        if (fn_1_9CBC(lbl_1_bss_4DC, p->grid) >= 0xE0) {
            fn_1_DCF8(p->unkD8);
        }
    }
    if (p->unkC6 > 0) {
        p->unkC6--;
    }
    idx = 4;
    fn_1_DCBC(p->unkD8, &idx);
    if (idx != 4) {
        p->unkC4 = idx;
    }
    if (idx < 4) {
        p->unkD0 = lbl_1_rodata_60[idx][0] * 0x14;
        p->unkD2 = -lbl_1_rodata_60[idx][1] * 0x14;
    }
}

const s32 lbl_1_rodata_1420[4] = { 30, 20, 10, 5 };
const s16 lbl_1_rodata_1430[4] = { 30, 40, 70, 99 };
const s16 lbl_1_rodata_1438[4] = { 30, 20, 20, 10 };
const s16 lbl_1_rodata_1440[4] = { 30, 20, 10, 10 };
const s16 lbl_1_rodata_1448[4] = { 1, 1, 1, 1 };

// NONMATCHING: CPU AI (cursor/piece), logic verified against draft; expression shapes (s8 /2 etc.) and registers differ
void fn_1_7908(M518Player *p)
{
    s32 d;
    M518Player *o;
    M518Pos mn;
    M518Pos mx;
    s32 dir;
    s32 horiz;
    s32 i;
    s32 clash;
    s32 n;
    s32 dy;
    s32 found;
    M518Player *tg;
    s32 k;
    s32 dx;

    tg = lbl_1_bss_4E0[0];
    if (p->unkC6 == 0) {
        switch (p->unkC0) {
        case 0:
        case 1:
            if (frandmod(100) > 100 - lbl_1_rodata_1440[p->unkC0]) {
                p->target.x = p->ugrid.x;
                p->target.y = p->ugrid.y;
                p->unkC6 = frandmod(lbl_1_rodata_1420[p->unkC0]);
            } else if (frandmod(100) > 100 - lbl_1_rodata_1438[p->unkC0]) {
                p->target.x = ((p->grid.x / 2) + frandmod(5) - 2) * 2;
                p->target.y = ((p->grid.y / 2) + frandmod(5) - 2) * 2;
                p->unkC8 = frandmod(2);
                p->unkC6 = frandmod(4) + 1;
            } else {
                p->target.x = (tg->grid.x / 2) * 2;
                p->target.y = (tg->grid.y / 2) * 2;
                p->unkC8 = frandmod(2);
                p->unkC6 = frandmod(4) + 1;
            }
            break;
        case 2:
        case 3:
            if (frandmod(100) > 100 - lbl_1_rodata_1440[p->unkC0]) {
                p->target.x = p->ugrid.x;
                p->target.y = p->ugrid.y;
                p->unkC6 = frandmod(lbl_1_rodata_1420[p->unkC0]);
            } else {
                mn.x = 12;
                mn.y = 12;
                mx.x = 0;
                mx.y = 0;
                for (i = 1; i < 4; i++) {
                    o = lbl_1_bss_4E0[i];
                    if (mn.x > o->grid.x) {
                        mn.x = o->ugrid.x;
                    }
                    if (mn.y > o->grid.y) {
                        mn.y = o->ugrid.y;
                    }
                    if (mx.x < o->grid.x + 1) {
                        mx.x = o->ugrid.x + 1;
                    }
                    if (mx.y < o->grid.y + 1) {
                        mx.y = o->ugrid.y + 1;
                    }
                }
                if (tg->grid.x >= mn.x && tg->grid.y >= mn.y && tg->grid.x < mx.x && tg->grid.y < mx.y) {
                    p->target.x = (tg->grid.x / 2) * 2;
                    p->target.y = (tg->grid.y / 2) * 2;
                    p->unkC8 = frandmod(2);
                    p->unkC6 = 2;
                } else if (frandmod(100) > 100 - lbl_1_rodata_1438[p->unkC0]) {
                    p->target.x = ((p->grid.x / 2) + frandmod(5) - 2) * 2;
                    p->target.y = ((p->grid.y / 2) + frandmod(5) - 2) * 2;
                    p->unkC8 = frandmod(2);
                    p->unkC6 = 2;
                } else if (frandmod(2) == 0) {
                    p->target.x = (tg->grid.x / 2) * 2;
                    p->target.y = (tg->grid.y / 2) * 2;
                    p->unkC8 = frandmod(2);
                    p->unkC6 = 1;
                } else {
                    n = 1;
                    for (i = 0; i < 100; i++) {
                        p->target.x = ((tg->grid.x / 2) - n + frandmod(n * 2 + 1)) * 2;
                        if (p->target.x < 0) {
                            p->target.x = 0;
                        }
                        if (p->target.x > 10) {
                            p->target.x = 10;
                        }
                        p->target.y = ((tg->grid.y / 2) - n + frandmod(n * 2 + 1)) * 2;
                        if (p->target.y < 0) {
                            p->target.y = 0;
                        }
                        if (p->target.y > 10) {
                            p->target.y = 10;
                        }
                        p->unkC8 = frandmod(3);
                        p->unkC6 = frandmod(3) + 1;
                        clash = 0;
                        for (k = 1; k < 4; k++) {
                            o = lbl_1_bss_4E0[k];
                            if (o != p && o->unkC6 > 0 && (o->target.x == p->target.x || o->target.y == p->target.y)) {
                                clash = 1;
                            }
                        }
                        if (clash == 0) {
                            break;
                        }
                    }
                }
            }
            break;
        }
    }
    if (frandmod(100) > 100 - lbl_1_rodata_1430[p->unkC0]) {
        found = 0;
        for (d = 0; d < 4 && found == 0; d++) {
            for (k = 0; k < lbl_1_rodata_1448[p->unkC0]; k++) {
                if (tg->grid.x / 2 == (p->grid.x + lbl_1_rodata_60[d][0] * (k * 2)) / 2
                    && tg->grid.y / 2 == (p->grid.y + lbl_1_rodata_60[d][1] * (k * 2)) / 2) {
                    p->target.x = tg->grid.x + lbl_1_rodata_60[d][0] * 2;
                    p->target.y = tg->grid.y + lbl_1_rodata_60[d][1] * 2;
                    p->unkC6 = 0;
                    found = 1;
                    break;
                }
            }
        }
    }
    dir = 4;
    if (p->grid.x != p->target.x || p->grid.y != p->target.y) {
        dx = (p->target.x / 2) * 2 - p->grid.x;
        dy = (p->target.y / 2) * 2 - p->grid.y;
        switch (p->unkC8) {
            case 0: {
                s32 ay0;
                s32 ax0;
                s32 h0;
                if (dy < 0.0f) {
                    ay0 = -dy;
                } else {
                    ay0 = dy;
                }
                if (dx < 0.0f) {
                    ax0 = -dx;
                } else {
                    ax0 = dx;
                }
                if (ax0 > ay0) {
                    h0 = 1;
                } else {
                    h0 = 0;
                }
                horiz = h0;
                break;
            }
            case 1: {
                s32 ay1;
                s32 ax1;
                if (dy < 0.0f) {
                    ay1 = -dy;
                } else {
                    ay1 = dy;
                }
                if (dx < 0.0f) {
                    ax1 = -dx;
                } else {
                    ax1 = dx;
                }
                horiz = (ax1 < ay1) ? 1 : 0;
                break;
            }
            case 2:
                horiz = (frandmod(2) == 0) ? 1 : 0;
                break;
        }
        if (horiz != 0) {
            if (dx < 0) {
                dir = 0;
            }
            if (dx > 0) {
                dir = 1;
            }
        } else {
            if (dy < 0) {
                dir = 2;
            }
            if (dy > 0) {
                dir = 3;
            }
        }
    } else {
        p->unkC6 = 0;
    }
    if (p->unkC6 > 0) {
        p->unkC6--;
    }
    if (dir < 4) {
        p->unkD0 = lbl_1_rodata_60[dir][0] * 0x14;
        p->unkD2 = -lbl_1_rodata_60[dir][1] * 0x14;
    }
}

void fn_1_83E8(M518Player *p, s16 a, s16 b)
{
    p->unkA8 = a;
    p->unkAA = b;
    p->state = 2;
}

void fn_1_83FC(M518Player *p)
{
    Vec v;
    Vec a;
    Vec b;
    Vec c;
    Vec w;
    M518Pos pos;
    u8 val;
    s32 k;
    s32 j;
    s32 i;
    s32 m;
    s32 t;

    v = p->pos;
    fn_1_E7B4(0x6FF, v);
    fn_1_9E70(lbl_1_bss_4DC);
    fn_1_3904(p);
    for (i = 0; i < p->unkA0 * 2 + 1; i++) {
        for (j = 0; j < p->unkA0 * 2 + 1; j++) {
            pos.x = j + (p->ugrid.x - p->unkA0);
            pos.y = i + (p->ugrid.y - p->unkA0);
            val = fn_1_A268(lbl_1_bss_4DC, pos);
            // ORIGINAL BUG: val is a u8, so (val >> 8) is always 0
            if ((val & 0x40) != 0 && (val >> 8) == p->slot) {
                fn_1_CE78(lbl_1_bss_150[(s8)pos.x + (s8)pos.y * 12], 200.0f * (f32)p->unkA0 - 1.0f, p->unkA8, p->unkAA);
            }
        }
    }
    M518_WAIT(M518Player, p->unkAA);
    Hu3DModelShadowReset(p->mdl[0]);
    a = p->pos;
    b = p->pos;
    b.y = 200.0f * (f32)-p->unkA0;
    c = p->pos;
    for (k = 0; k < p->unkA8; k++) {
        c.y = a.y + (b.y - a.y) * (1.0 - HuCos(90.0f * ((1.0f / (f32)p->unkA8) * (f32)(k + 1))));
        w = c;
        for (m = 0; m < 2; m++) {
            if (p->mdl[m] != -1) {
                Hu3DModelPosSet(p->mdl[m], w.x, w.y, w.z);
            }
        }
        p->pos = w;
        M518_WAIT(M518Player, 1);
    }
    lbl_1_bss_28 = 1;
    while (1) {
        M518_WAIT(M518Player, 1);
    }
}

void fn_1_88B4(M518Player *p, s16 a, s16 b)
{
    p->unkA8 = a;
    p->unkAA = b;
    p->state = 4;
}

void fn_1_88C8(M518Player *p)
{
    Vec a;
    Vec d;
    Vec c;
    Vec f;
    Vec b;
    Vec e;
    Vec w;
    s32 k;
    s32 j;
    s32 i;
    s32 m;
    s32 skip;
    M518Tile *cell;

    M518_WAIT(M518Player, p->unkAA);
    a = p->pos;
    b = p->pos;
    b.y = -30.0f + 200.0f * (f32)p->unkA0 * 0.5f;
    c = p->pos;
    skip = 0;
    for (k = 0; k < p->unkA8; k++) {
        c.y = a.y + (b.y - a.y) * (1.0 - HuCos(90.0f * ((1.0f / (f32)p->unkA8) * (f32)(k + 1))));
        w = c;
        for (m = 0; m < 2; m++) {
            if (p->mdl[m] != -1) {
                Hu3DModelPosSet(p->mdl[m], w.x, w.y, w.z);
            }
        }
        p->pos = w;
        M518_WAIT(M518Player, 1);
        if (skip == 0 && c.y >= 0.0f) {
            for (i = 0; i < p->unkA0; i++) {
                for (j = 0; j < p->unkA0; j++) {
                    cell = lbl_1_bss_150[p->grid.y + (i * 12 + p->grid.x + j)];
                    fn_1_CE78(cell, 30.0f, 8, 0);
                }
            }
        }
    }
    omVibrate(p->playerNo, 40, 12, 0);
    c.x = p->pos.x;
    c.z = p->pos.z;
    c.y = 0.0f;
    d = c;
    fn_1_E508(d, 100.0f * (f32)p->unkA0);
    e = c;
    fn_1_E508(e, 50.0f + 100.0f * (f32)p->unkA0);
    f = c;
    fn_1_E508(f, 100.0f + 100.0f * (f32)p->unkA0);
    p->state = 0;
    while (1) {
        M518_WAIT(M518Player, 1);
    }
}

void fn_1_8E20(M518Player *p)
{
    p->state = 3;
}

void fn_1_8E2C(M518Player *p)
{
    Vec v;

    omVibrate(p->playerNo, 70, 12, 0);
    v = p->pos;
    fn_1_E7B4(0x6F7, v);
    Hu3DModelAttrReset(p->mdl[1], 1);
    Hu3DMotionTimeSet(p->mdl[1], 0.0f);
    while (Hu3DMotionEndCheck(p->mdl[1]) == 0) {
        M518_WAIT(M518Player, 1);
    }
    Hu3DModelAttrSet(p->mdl[1], 1);
    Hu3DModelAttrReset(p->mdl[0], 0x40000002);
    Hu3DMotionTimeSet(p->mdl[0], 0.0f);
    p->state = 0;
    while (1) {
        M518_WAIT(M518Player, 1);
    }
}

void fn_1_8FA8(M518Player *p)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            Hu3DModelAttrReset(p->mdl[i], 1);
        }
    }
}

void fn_1_9014(M518Player *p)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->mdl[i] != -1) {
            Hu3DModelAttrSet(p->mdl[i], 1);
        }
    }
}

s16 fn_1_9080(M518Player *p, M518Pos start)
{
    s32 dist[4];
    s32 dir;
    M518Pos d;
    M518Queue *best;
    s32 bestLen;
    s32 i;
    s16 sum;
    u16 cell;

    cell = fn_1_A268(lbl_1_bss_4DC, start);
    for (i = 0; i < 4; i++) {
        best = p->unkDC[i];
        fn_1_DCF8(best);
        dist[i] = fn_1_9258(p, best, start, (s16)(cell >> 8), i, 0);
    }
    bestLen = 99;
    for (i = 0; i < 4; i++) {
        if (bestLen >= dist[i] && bestLen > 0) {
            bestLen = dist[i];
            best = p->unkDC[i];
        }
    }
    fn_1_DCF8(p->unkD8);
    sum = 0;
    while (fn_1_DCBC(best, &dir) != 0) {
        fn_1_DC84(p->unkD8, dir);
        d.x = p->grid.x + lbl_1_rodata_60[dir][0];
        d.y = p->grid.y + lbl_1_rodata_60[dir][1];
        sum += fn_1_9CBC(lbl_1_bss_4DC, d);
    }
    fn_1_DC84(p->unkD8, 4);
    return sum;
}

s32 fn_1_9258(M518Player *p, M518Queue *q, M518Pos pos, s16 depth, s32 dir, s16 acc)
{
    M518Pos n;
    s16 unused;
    u16 cell;

    if ((s8)p->grid.x != (s8)pos.x || (s8)p->grid.y != (s8)pos.y) {
        depth--;
        switch (dir) {
            case 0:
                n.x = pos.x - 1;
                n.y = pos.y;
                cell = fn_1_A268(lbl_1_bss_4DC, n);
                unused = fn_1_9CBC(lbl_1_bss_4DC, n);
                if ((cell >> 8) == depth) {
                    acc = fn_1_9258(p, q, n, depth, 0, acc);
                    fn_1_DC84(q, 1);
                    return acc;
                }
                break;
            case 1:
                n.x = pos.x + 1;
                n.y = pos.y;
                if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
                    acc = fn_1_9258(p, q, n, depth, 1, acc);
                    fn_1_DC84(q, 0);
                    return acc;
                }
                break;
            case 2:
                n.x = pos.x;
                n.y = pos.y - 1;
                if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
                    acc = fn_1_9258(p, q, n, depth, 2, acc);
                    fn_1_DC84(q, 3);
                    return acc;
                }
                break;
            case 3:
                n.x = pos.x;
                n.y = pos.y + 1;
                if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
                    acc = fn_1_9258(p, q, n, depth, 3, acc);
                    fn_1_DC84(q, 2);
                    return acc;
                }
                break;
        }
        n.x = pos.x;
        n.y = pos.y - 1;
        if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
            acc = fn_1_9258(p, q, n, depth, 2, acc);
            fn_1_DC84(q, 3);
            return acc + 1;
        }
        n.x = pos.x;
        n.y = pos.y + 1;
        if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
            acc = fn_1_9258(p, q, n, depth, 3, acc);
            fn_1_DC84(q, 2);
            return acc + 1;
        }
        n.x = pos.x - 1;
        n.y = pos.y;
        if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
            acc = fn_1_9258(p, q, n, depth, 0, acc);
            fn_1_DC84(q, 1);
            return acc + 1;
        }
        n.x = pos.x + 1;
        n.y = pos.y;
        if ((fn_1_A268(lbl_1_bss_4DC, n) >> 8) == depth) {
            acc = fn_1_9258(p, q, n, depth, 1, acc);
            fn_1_DC84(q, 0);
            return acc + 1;
        }
    }
    return acc;
}

const s32 lbl_1_rodata_1450[20] = {
    0x4C0000, 0x4C0002, 0x4C0001, 0x4C0001, 0x4C0001, 0x4C0013, 0x4C0013, 0x4C0013, 0x4C0012, 0x4C0012,
    0x4C0012, 0x4C0012, 0x4C0012, 0x4C0011, 0x4C0011, 0x4C0011, 0x4C0011, 0x4C0011, 0x4C0011, 0x4C0011,
};

M518Map *fn_1_9860(void)
{
    M518Map *m;
    s32 i;

    m = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Map), HU_MEMNUM_OVL);
    fn_1_9E70(m);
    for (i = 0; i < 20; i++) {
        m->mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_1450[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(m->mdl[i], 0x4000);
    }
    for (i = 5; i <= 19; i++) {
        Hu3DModelAttrSet(m->mdl[i], 0x40000001);
    }
    Hu3DMotionSpeedSet(m->mdl[5], 0.03f);
    Hu3DMotionSpeedSet(m->mdl[6], 0.035f);
    Hu3DMotionSpeedSet(m->mdl[7], 0.04f);
    Hu3DMotionSpeedSet(m->mdl[8], 0.02f);
    Hu3DMotionSpeedSet(m->mdl[9], 0.024f);
    Hu3DMotionSpeedSet(m->mdl[10], 0.028f);
    Hu3DMotionSpeedSet(m->mdl[11], 0.03f);
    Hu3DMotionSpeedSet(m->mdl[12], 0.032f);
    Hu3DMotionSpeedSet(m->mdl[13], 0.01f);
    Hu3DMotionSpeedSet(m->mdl[14], 0.012f);
    Hu3DMotionSpeedSet(m->mdl[15], 0.014f);
    Hu3DMotionSpeedSet(m->mdl[16], 0.016f);
    Hu3DMotionSpeedSet(m->mdl[17], 0.018f);
    Hu3DMotionSpeedSet(m->mdl[18], 0.02f);
    Hu3DMotionSpeedSet(m->mdl[19], 0.022f);
    Hu3DModelShadowMapSet(m->mdl[0]);
    Hu3DModelShadowSet(m->mdl[1]);
    Hu3DModelShadowSet(m->mdl[2]);
    Hu3DModelShadowSet(m->mdl[3]);
    Hu3DModelShadowSet(m->mdl[4]);
    Hu3DModelAttrSet(m->mdl[1], 0x40000002);
    Hu3DModelAttrSet(m->mdl[2], 0x40000002);
    Hu3DModelAttrSet(m->mdl[3], 0x40000002);
    Hu3DModelAttrSet(m->mdl[4], 0x40000002);
    Hu3DModelRotSet(m->mdl[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(m->mdl[2], 0.0f, 90.0f, 0.0f);
    Hu3DModelRotSet(m->mdl[3], 0.0f, 180.0f, 0.0f);
    Hu3DModelRotSet(m->mdl[4], 0.0f, 270.0f, 0.0f);
    m->state = 0;
    m->prevState = 0;
    m->proc = HuPrcChildCreate(fn_1_9BB0, 0x1000, 0x3000, 0, HuPrcCurrentGet());
    m->proc->property = m;
    return m;
}

void (*lbl_1_data_60[1])(M518Map *) = { fn_1_9ED8 };

void fn_1_9BB0(void)
{
    M518Map *m = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_60[m->state](m);
    }
}

void fn_1_9BF0(M518Map *m)
{
    s32 j;
    s32 i;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            m->cellC[j + i * 12] = 0;
        }
    }
}

void fn_1_9C4C(M518Map *m, M518Pos pos, u16 val)
{
    if (pos.x >= 0 && pos.x < 12 && pos.y >= 0 && pos.y < 12) {
        m->cellC[pos.x + pos.y * 12] += val;
    }
}

u16 fn_1_9CBC(M518Map *m, M518Pos pos)
{
    if (pos.x >= 0 && pos.x < 12 && pos.y >= 0 && pos.y < 12) {
        return m->cellC[pos.x + pos.y * 12];
    }
    return 0xFFFF;
}

void fn_1_9D30(M518Map *m)
{
    Hu3DModelAttrReset(m->mdl[1], 0x40000002);
    Hu3DModelAttrReset(m->mdl[2], 0x40000002);
    Hu3DModelAttrReset(m->mdl[3], 0x40000002);
    Hu3DModelAttrReset(m->mdl[4], 0x40000002);
}

void fn_1_9D98(M518Map *m)
{
    s32 j;
    s32 i;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            m->cellB[j + i * 12] = m->cellA[j + i * 12];
        }
    }
}

void fn_1_9E04(M518Map *m)
{
    s32 j;
    s32 i;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            m->cellA[j + i * 12] = m->cellB[j + i * 12];
        }
    }
}

void fn_1_9E70(M518Map *m)
{
    s32 j;
    s32 i;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            m->cellA[j + i * 12] = 0;
        }
    }
}

void fn_1_9ECC(M518Map *m)
{
    m->state = 0;
}

void fn_1_9ED8(M518Map *m)
{
    f32 x[15];
    s32 i;

    x[0] = 1800.0f;
    x[1] = 0.0f;
    x[2] = -1800.0f;
    x[3] = 3000.0f;
    x[4] = 1500.0f;
    x[5] = 0.0f;
    x[6] = -1500.0f;
    x[7] = 3000.0f;
    x[8] = 3000.0f;
    x[9] = 2000.0f;
    x[10] = 1000.0f;
    x[11] = 0.0f;
    x[12] = -1000.0f;
    x[13] = -2000.0f;
    x[14] = -3000.0f;
    while (1) {
        x[0] += 2.0f;
        x[1] += 2.0f;
        x[2] += 2.0f;
        x[3] += 0.6f;
        x[4] += 0.6f;
        x[5] += 0.6f;
        x[6] += 0.6f;
        x[7] += 0.6f;
        x[8] += 0.3f;
        x[9] += 0.3f;
        x[10] += 0.3f;
        x[11] += 0.3f;
        x[12] += 0.3f;
        x[13] += 0.3f;
        x[14] += 0.3f;
        for (i = 0; i < 15; i++) {
            Hu3DModelPosSet(m->mdl[i + 5], x[i], 0.0f, 0.0f);
        }
        M518_WAIT(M518Map, 1);
    }
}

void fn_1_A200(M518Map *m, M518Pos pos, u16 val)
{
    if (pos.x >= 0 && pos.x < 12 && pos.y >= 0 && pos.y < 12) {
        m->cellA[pos.x + pos.y * 12] = val;
    }
}

u16 fn_1_A268(M518Map *m, M518Pos pos)
{
    if (pos.x >= 0 && pos.x < 12 && pos.y >= 0 && pos.y < 12) {
        return m->cellA[pos.x + pos.y * 12];
    }
    return 0x80;
}

void fn_1_A2D8(M518Map *m, M518Pos pos, s16 depth)
{
    s32 x;
    s32 y;
    M518Pos q;
    u16 v;

    for (y = 0; y < 12; y++) {
        for (x = 0; x < 12; x++) {
            q.x = x;
            q.y = y;
            v = fn_1_A268(m, q);
            v = (u8)v;
            v = v & ~0x20;
            fn_1_A200(m, q, v);
        }
    }
    m->unk3B0 = 0;
    m->unk3B2 = depth;
    fn_1_A480(m, pos, 0);
}

const s16 lbl_1_rodata_14F8[4][2] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };

static inline s32 M518CellF4(u16 v, s16 d)
{
    s32 r = 1;
    s32 a = 0;
    s32 b = 0;
    s32 c;

    if ((v & 0x80) == 0 && (v & 0x20) == 0) {
        b = 1;
    }
    if (b != 0 && ((v & 0xF) > 0) == 0) {
        a = 1;
    }
    if (a == 0) {
        c = 0;
        if ((v & 0x20) != 0 && (v >> 8) > d) {
            c = 1;
        }
        if (c == 0) {
            r = 0;
        }
    }
    return r;
}

static inline s32 M518CellCanFill(u16 v, s16 d)
{
    s32 r;

    if (M518CellF4(v, d) != 0) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

// NONMATCHING: flood fill; original keeps the inlined cell-test temporaries in registers (r17-r22).
// Verified 19 Dec: call order identical (A268, A200, A268, A480); the orig only inlines fn_1_A268/A200 at the first sites
// (inline budget) and calls them in the inner ones. Logic equal.
void fn_1_A480(M518Map *m, M518Pos pos, s16 depth)
{
    M518Pos n;
    M518Pos n2;
    M518Pos n3;
    u16 cell;
    u16 val;
    s32 i;
    s32 j;

    cell = fn_1_A268(m, pos);
    cell |= 0x20;
    cell = (u8)cell | (depth << 8);
    fn_1_A200(m, pos, cell);
    if (depth < m->unk3B2) {
        for (i = 0; i < 4; i++) {
            n.x = pos.x + lbl_1_rodata_14F8[i][0];
            n.y = pos.y + lbl_1_rodata_14F8[i][1];
            cell = fn_1_A268(m, n);
            if (M518CellCanFill(cell, depth) != 0) {
                n2.x = n.x;
                n2.y = n.y;
                val = fn_1_A268(m, n);
                val |= 0x20;
                val = (u8)val | ((s16)(depth + 1) << 8);
                fn_1_A200(m, n2, val);
                if ((s16)(depth + 1) < m->unk3B2) {
                    for (j = 0; j < 4; j++) {
                        n3.x = n2.x + lbl_1_rodata_14F8[j][0];
                        n3.y = n2.y + lbl_1_rodata_14F8[j][1];
                        cell = fn_1_A268(m, n3);
                        if (M518CellCanFill(cell, (s16)(depth + 1)) != 0) {
                            fn_1_A480(m, n3, (s16)((s16)(depth + 1) + 1));
                        }
                    }
                }
            }
        }
    }
}

const s32 lbl_1_rodata_1508[13][7] = {
    0x8C0000, 0x8C0003, 0x8C0004, 0x8C002F, 0x8C0002, 0x8C0014, 0x8C0013,
    0x330000, 0x330003, 0x330004, 0x33002F, 0x330002, 0x330014, 0x330013,
    0xB70000, 0xB70003, 0xB70004, 0xB7002F, 0xB70002, 0xB70014, 0xB70013,
    0xED0000, 0xED0003, 0xED0004, 0xED002F, 0xED0002, 0xED0014, 0xED0013,
    0xE60000, 0xE60003, 0xE60004, 0xE6002F, 0xE60002, 0xE60014, 0xE60013,
    0x170000, 0x170003, 0x170004, 0x17002F, 0x170002, 0x170014, 0x170013,
    0xE00000, 0xE00003, 0xE00004, 0xE0002F, 0xE00002, 0xE00014, 0xE00013,
    0x2D0000, 0x2D0003, 0x2D0004, 0x2D002F, 0x2D0002, 0x2D0014, 0x2D0013,
    0xC90000, 0xC90003, 0xC90004, 0xC9002F, 0xC90002, 0xC90014, 0xC90013,
    0xB00000, 0xB00003, 0xB00004, 0xB0002F, 0xB00002, 0xB00014, 0xB00013,
    0xB00000, 0xB00003, 0xB00004, 0xB0002F, 0xB00002, 0xB00014, 0xB00013,
    0xB00000, 0xB00003, 0xB00004, 0xB0002F, 0xB00002, 0xB00014, 0xB00013,
    0xB00000, 0xB00003, 0xB00004, 0xB0002F, 0xB00002, 0xB00014, 0xB00013,
};

M518Hud *fn_1_A9A4(s16 playerNo)
{
    M518Hud *h;
    s32 i;

    h = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Hud), HU_MEMNUM_OVL);
    h->playerNo = playerNo;
    h->pos.x = 0.0f;
    h->pos.y = 0.0f;
    h->pos.z = 0.0f;
    h->unk3C = GwPlayerConf[playerNo].type;
    h->unk40 = GwPlayerConf[playerNo].dif;
    h->charNo = GwPlayerConf[playerNo].charNo;
    h->mdl = CharModelCreate(h->charNo, 2);
    for (i = 0; i < 7; i++) {
        h->mot[i] = CharMotionCreate(h->charNo, lbl_1_rodata_1508[h->charNo][i]);
    }
    CharMotionDataClose(h->charNo);
    Hu3DModelShadowSet(h->mdl);
    h->state = 0;
    h->prevState = 0;
    Hu3DMotionSet(h->mdl, h->mot[0]);
    Hu3DModelAttrSet(h->mdl, 0x40000001);
    h->proc = HuPrcChildCreate(fn_1_AB3C, 0x1100, 0x1800, 0, HuPrcCurrentGet());
    h->proc->property = h;
    return h;
}

void (*lbl_1_data_64[4])(M518Hud *) = { fn_1_B60C, fn_1_B6B8, fn_1_B7AC, fn_1_ACAC };

void fn_1_AB3C(void)
{
    M518Hud *h = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_64[h->state](h);
    }
}

void fn_1_AB7C(M518Hud *h, Vec v, s16 a, s16 b)
{
    h->unk30 = v;
    h->unk44 = a;
    h->unk46 = b;
    h->state = 3;
}

float fn_1_ABA8(float start, float end, float t)
{
    float angleDiff;
    float result;

    angleDiff = fmod(end - start, 360);
    if (angleDiff < 0) {
        angleDiff += 360;
    }
    if (angleDiff > 180) {
        angleDiff -= 360;
    }
    result = fmod(start + (angleDiff * t), 360);
    if (result < 0) {
        result += 360;
    }
    return result;
}

void fn_1_ACAC(M518Hud *h)
{
    Vec a;
    Vec b;
    Vec p;
    Vec r;
    Vec d;
    f32 t;
    s32 i;

    M518_WAIT(M518Hud, h->unk46);
    Hu3DMotionSet(h->mdl, h->mot[4]);
    Hu3DModelAttrSet(h->mdl, 0x40000001);
    CharModelStepFxSet(h->charNo, 2);
    a = h->pos;
    b = h->unk30;
    for (i = 0; i < h->unk44 - 0x3C; i++) {
        t = (1.0f / (f32)h->unk44) * (f32)(i + 1);
        p.x = a.x + t * (b.x - a.x);
        p.z = a.z + t * (b.z - a.z);
        p.y = a.y + t * (b.y - a.y);
        d.x = p.x - h->pos.x;
        d.z = p.z - h->pos.z;
        r.y = fn_1_ABA8(h->rot.y, HuAtan(d.x, d.z), 0.4f);
        r.x = 0.0f;
        r.z = 0.0f;
        fn_1_BB00(h, p);
        fn_1_BB60(h, r);
        CharModelVoicePanSet(h->charNo, fn_1_E6B8(h->pos));
        CharModelVoiceVolSet(h->charNo, fn_1_E5BC(h->pos));
        M518_WAIT(M518Hud, 1);
    }
    Hu3DMotionShiftSet(h->mdl, h->mot[6], 0.0f, 8.0f, 0);
    a = h->pos;
    b = h->pos;
    b.x -= 400.0f;
    for (i = 0; i < 0x3C; i++) {
        t = HuSin(90.0f * (0.016666668f * (f32)(i + 1)));
        p.x = a.x + t * (b.x - a.x);
        p.z = a.z + t * (b.z - a.z);
        p.y = a.y + t * (b.y - a.y);
        d.x = p.x - h->pos.x;
        d.z = p.z - h->pos.z;
        r.y = fn_1_ABA8(h->rot.y, HuAtan(d.x, d.z), 0.4f);
        r.x = 0.0f;
        r.z = 0.0f;
        fn_1_BB00(h, p);
        fn_1_BB60(h, r);
        if (i == 0x18) {
            CharEffectDustCreate(1, 4.0f, (HuVecF *)&p);
        }
        CharModelVoicePanSet(h->charNo, fn_1_E6B8(h->pos));
        CharModelVoiceVolSet(h->charNo, fn_1_E5BC(h->pos));
        M518_WAIT(M518Hud, 1);
    }
    M518_WAIT(M518Hud, 0xF);
    Hu3DMotionShiftSet(h->mdl, h->mot[5], 0.0f, 8.0f, 0);
    Hu3DMotionShiftSpeedSet(h->mdl, 0.3f);
    while (1) {
        M518_WAIT(M518Hud, 1);
    }
}

void fn_1_B600(M518Hud *h)
{
    h->state = 0;
}

void fn_1_B60C(M518Hud *h)
{
    Hu3DMotionSet(h->mdl, h->mot[0]);
    Hu3DModelAttrSet(h->mdl, 0x40000001);
    while (1) {
        M518_WAIT(M518Hud, 1);
    }
}

void fn_1_B6AC(M518Hud *h)
{
    h->state = 1;
}

void fn_1_B6B8(M518Hud *h)
{
    CharModelVoicePanSet(h->charNo, fn_1_E6B8(h->pos));
    CharModelVoiceVolSet(h->charNo, 0x7F);
    Hu3DMotionShiftSet(h->mdl, h->mot[3], 0.0f, 8.0f, 0);
    while (1) {
        M518_WAIT(M518Hud, 1);
    }
}

void fn_1_B7A0(M518Hud *h)
{
    h->state = 2;
}

const f32 lbl_1_rodata_1688[13] = {
    225.0f, 225.0f, 225.0f, 225.0f, 225.0f, 225.0f, 225.0f, 225.0f, 225.0f, 250.0f, 250.0f, 250.0f, 250.0f,
};

void fn_1_B7AC(M518Hud *h)
{
    Vec a;
    Vec b;
    Vec p;
    f32 t;
    f32 s;
    s32 i;

    Hu3DMotionShiftSet(h->mdl, h->mot[1], 0.0f, 8.0f, 0);
    Hu3DModelAttrReset(h->mdl, 0x40000001);
    a = h->pos;
    a.y = 0.0f;
    b = h->pos;
    b.x += lbl_1_rodata_1688[h->charNo];
    b.y += 200.0f;
    for (i = 0; i < 0x28; i++) {
        t = 0.025f * (f32)(i + 1);
        s = HuSin(180.0f * t);
        p.x = a.x + t * (b.x - a.x);
        p.y = a.y + s * (b.y - a.y);
        p.z = b.z;
        if (i < 0x14 && p.y < h->pos.y) {
            p.y = h->pos.y;
        }
        fn_1_BB00(h, p);
        CharModelVoicePanSet(h->charNo, fn_1_E6B8(h->pos));
        CharModelVoiceVolSet(h->charNo, fn_1_E5BC(h->pos));
        M518_WAIT(M518Hud, 1);
        if (i == 0x24) {
            Hu3DMotionShiftSet(h->mdl, h->mot[2], 0.0f, 8.0f, 0);
            Hu3DModelAttrReset(h->mdl, 0x40000001);
        }
    }
    while (1) {
        M518_WAIT(M518Hud, 1);
    }
}

void fn_1_BB00(M518Hud *h, Vec v)
{
    Hu3DModelPosSet(h->mdl, v.x, v.y, v.z);
    h->pos = v;
}

void fn_1_BB60(M518Hud *h, Vec v)
{
    Hu3DModelRotSet(h->mdl, v.x, v.y, v.z);
    h->rot = v;
}

void fn_1_BBC0(M518Hud *h)
{
    Hu3DModelAttrReset(h->mdl, 1);
}

void fn_1_BBF4(M518Hud *h)
{
    Hu3DModelAttrSet(h->mdl, 1);
}

const s32 lbl_1_rodata_16C0[3] = { 0x4C000F, 0x4C0003, 0x4C0010 };

M518Dec *fn_1_BC28(void)
{
    M518Dec *d;
    s32 i;

    d = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Dec), HU_MEMNUM_OVL);
    d->pos.x = 0.0f;
    d->pos.y = 0.0f;
    d->pos.z = 0.0f;
    for (i = 0; i < 3; i++) {
        d->mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_16C0[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(d->mdl[i], 0x4000);
        Hu3DModelAttrSet(d->mdl[i], 0x40000001);
    }
    Hu3DMotionTimeSet(d->mdl[2], (f32)frandmod(Hu3DMotionMaxTimeGet(d->mdl[2])));
    Hu3DModelShadowSet(d->mdl[0]);
    d->state = 0;
    d->prevState = 0;
    d->proc = HuPrcChildCreate(fn_1_BD88, 0x1300, 0x1000, 0, HuPrcCurrentGet());
    d->proc->property = d;
    return d;
}

void (*lbl_1_data_74[1])(M518Dec *) = { fn_1_BE6C };

void fn_1_BD88(void)
{
    M518Dec *d = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_74[d->state](d);
    }
}

void fn_1_BDC8(M518Dec *d, Vec v)
{
    Hu3DModelPosSet(d->mdl[0], v.x, v.y, v.z);
    Hu3DModelPosSet(d->mdl[2], v.x, v.y, v.z);
    Hu3DModelPosSet(d->mdl[1], v.x, 201.0f + v.y, v.z);
    d->pos = v;
}

void fn_1_BE60(M518Dec *d)
{
    d->state = 0;
}

void fn_1_BE6C(M518Dec *d)
{
    while (1) {
        M518_WAIT(M518Dec, 1);
    }
}

void fn_1_BEFC(M518Dec *d)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrReset(d->mdl[i], 1);
    }
}

void fn_1_BF54(M518Dec *d)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(d->mdl[i], 1);
    }
}

const s32 lbl_1_rodata_16D0[1] = { 0x4C0023 };
const s32 lbl_1_rodata_16D4[2] = { 0x4C0024, 0x4C0025 };

M518Eff *fn_1_BFAC(s16 idx, s16 type)
{
    M518Eff *e;
    s32 i;

    e = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Eff), HU_MEMNUM_OVL);
    e->type = type;
    e->idx = idx;
    e->pos.x = 0.0f;
    e->pos.y = 0.0f;
    e->pos.z = 0.0f;
    e->rot.x = 0.0f;
    e->rot.y = 0.0f;
    e->rot.z = 0.0f;
    e->scale.x = 1.0f;
    e->scale.y = 1.0f;
    e->scale.z = 1.0f;
    if (idx == 0) {
        for (i = 0; i < 1; i++) {
            e->mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_16D0[i], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(e->mdl[i], 0x4000);
        }
    } else {
        for (i = 0; i < 1; i++) {
            e->mdl[i] = Hu3DModelLink(lbl_1_bss_3AC[0]->mdl[i]);
            Hu3DModelAttrSet(e->mdl[i], 0x4000);
        }
    }
    e->mot = Hu3DJointMotion(e->mdl[0], HuDataSelHeapReadNum(lbl_1_rodata_16D4[type], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(e->mdl[0], e->mot);
    Hu3DModelAttrSet(e->mdl[0], 0x40000001);
    Hu3DMotionTimeSet(e->mdl[0], (f32)frandmod(Hu3DMotionMaxTimeGet(e->mdl[0])));
    Hu3DModelShadowSet(e->mdl[0]);
    e->state = 0;
    e->prevState = 0;
    e->proc = HuPrcChildCreate(fn_1_C224, 0x1500, 0x1000, 0, HuPrcCurrentGet());
    e->proc->property = e;
    return e;
}

void (*lbl_1_data_78[2])(M518Eff *) = { fn_1_C3C4, fn_1_C480 };

void fn_1_C224(void)
{
    M518Eff *e = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_78[e->state](e);
    }
}

void fn_1_C264(M518Eff *e)
{
    Hu3DModelAttrSet(e->mdl[0], 1);
}

void fn_1_C298(M518Eff *e, Vec v)
{
    Hu3DModelPosSet(e->mdl[0], v.x, v.y, v.z);
    e->pos = v;
}

void fn_1_C2F8(M518Eff *e, Vec v)
{
    Hu3DModelRotSet(e->mdl[0], v.x, v.y, v.z);
    e->rot = v;
}

void fn_1_C358(M518Eff *e, Vec v)
{
    Hu3DModelScaleSet(e->mdl[0], v.x, v.y, v.z);
    e->scale = v;
}

void fn_1_C3B8(M518Eff *e)
{
    e->state = 0;
}

void fn_1_C3C4(M518Eff *e)
{
    while (1) {
        M518_WAIT(M518Eff, 1);
    }
}

void fn_1_C454(M518Eff *e, Vec v, s16 a, s16 b)
{
    e->target = v;
    e->unk3C = a;
    e->unk3E = b;
    e->state = 1;
}

void fn_1_C480(M518Eff *e)
{
    Vec a;
    Vec b;
    Vec p;
    Vec r;
    Vec d;
    f32 t;
    s32 handle;
    s32 i;

    handle = -1;
    M518_WAIT(M518Eff, e->unk3E);
    if (e->idx == 0) {
        handle = fn_1_E7B4(0x707, e->pos);
    }
    a = e->pos;
    b = e->target;
    for (i = 0; i < e->unk3C; i++) {
        t = (1.0f / (f32)e->unk3C) * (f32)(i + 1);
        p.x = a.x + t * (b.x - a.x);
        p.z = a.z + t * (b.z - a.z);
        p.y = a.y + t * (b.y - a.y);
        d.x = p.x - e->pos.x;
        d.z = p.z - e->pos.z;
        r.y = fn_1_ABA8(e->rot.y, HuAtan(d.x, d.z), 0.4f);
        r.x = 0.0f;
        r.z = 0.0f;
        fn_1_C298(e, p);
        fn_1_C2F8(e, r);
        M518_WAIT(M518Eff, 1);
        if (handle != -1) {
            HuAudFXPanning(handle, fn_1_E6B8(e->pos));
        }
        if (i % 10 == 0) {
            switch (frandmod(2)) {
                case 0:
                    p.x += 100.0f;
                    CharEffectSmokeCreate(1, (HuVecF *)&p);
                    break;
                case 1:
                    p.y -= 100.0f;
                    fn_1_E508(p, 200.0f);
                    break;
            }
        }
    }
    e->state = 0;
    while (1) {
        M518_WAIT(M518Eff, 1);
    }
}

const s32 lbl_1_rodata_16DC[10] = {
    0x4C0005, 0x4C0006, 0x4C0007, 0x4C0008, 0x4C0009, 0x4C000A, 0x4C000B, 0x4C000C, 0x4C000D, 0x4C000E,
};

M518Tile *fn_1_C9F4(s16 idx, s16 type)
{
    M518Tile *t;
    s32 i;

    t = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Tile), HU_MEMNUM_OVL);
    t->pos.x = 0.0f;
    t->pos.y = 0.0f;
    t->pos.z = 0.0f;
    t->idx = idx;
    t->type = type;
    if (lbl_1_bss_0 == 0) {
        for (i = 0; i < 10; i++) {
            lbl_1_bss_4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_16DC[i], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(lbl_1_bss_4[i], 1);
        }
        lbl_1_bss_0 = 1;
    }
    t->mdl = Hu3DModelLink(lbl_1_bss_4[type]);
    Hu3DModelAttrReset(t->mdl, 1);
    Hu3DModelAttrSet(t->mdl, 0x4000);
    Hu3DModelAttrSet(t->mdl, 0x40000002);
    Hu3DModelShadowMapSet(t->mdl);
    t->state = 0;
    t->prevState = 0;
    t->proc = HuPrcChildCreate(fn_1_CB9C, 0x2000, 0x1400, 0, HuPrcCurrentGet());
    t->proc->property = t;
    return t;
}

void (*lbl_1_data_80[5])(M518Tile *) = { fn_1_CBE8, fn_1_CEA0, fn_1_D218, fn_1_D58C, fn_1_CCD4 };

void fn_1_CB9C(void)
{
    M518Tile *t = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_80[t->state](t);
    }
}

void fn_1_CBDC(M518Tile *t)
{
    t->state = 0;
}

void fn_1_CBE8(M518Tile *t)
{
    Hu3DModelShadowMapSet(t->mdl);
    Hu3DModelShadowReset(t->mdl);
    Hu3DMotionStartEndSet(t->mdl, 0.0f, 1.0f);
    Hu3DModelAttrSet(t->mdl, 0x40000002);
    Hu3DMotionTimeSet(t->mdl, 0.0f);
    while (1) {
        M518_WAIT(M518Tile, 1);
    }
}

void fn_1_CCC0(M518Tile *t, s16 a, s16 b)
{
    t->unkA = a;
    t->unkC = b;
    t->state = 4;
}

void fn_1_CCD4(M518Tile *t)
{
    Hu3DModelShadowMapSet(t->mdl);
    Hu3DModelShadowReset(t->mdl);
    M518_WAIT(M518Tile, t->unkC);
    Hu3DMotionStartEndSet(t->mdl, 0.0f, 10.0f);
    Hu3DModelAttrReset(t->mdl, 0x40000002);
    Hu3DMotionTimeSet(t->mdl, 0.0f);
    M518_WAIT(M518Tile, t->unkA);
    t->state = 0;
    while (1) {
        M518_WAIT(M518Tile, 1);
    }
}

void fn_1_CE54(M518Tile *t, f32 d, s16 a, s16 b, s16 c)
{
    t->unkA = a;
    t->unkC = b;
    t->unk2C = d;
    t->unkE = c;
    t->state = 1;
    t->prevState = 2;
}

void fn_1_CE78(M518Tile *t, f32 d, s16 a, s16 b)
{
    t->unkA = a;
    t->unkC = b;
    t->unk2C = d;
    t->unkE = -1;
    t->state = 1;
    t->prevState = 2;
}

void fn_1_CEA0(M518Tile *t)
{
    Vec a;
    Vec b;
    Vec c;
    u16 cell;
    s32 i;

    Hu3DModelShadowMapSet(t->mdl);
    Hu3DModelShadowReset(t->mdl);
    M518_WAIT(M518Tile, t->unkC);
    a = t->pos;
    b = t->pos;
    b.y = -100.0f - t->unk2C;
    c = t->pos;
    Hu3DMotionStartEndSet(t->mdl, 0.0f, 5.0f);
    Hu3DModelAttrReset(t->mdl, 0x40000002);
    Hu3DMotionTimeSet(t->mdl, 0.0f);
    Hu3DMotionSpeedSet(t->mdl, 0.5f);
    for (i = 0; i < t->unkA; i++) {
        c.y = a.y + (b.y - a.y) * ((1.0f / (f32)t->unkA) * (f32)(i + 1));
        fn_1_DA7C(t, c);
        M518_WAIT(M518Tile, 1);
    }
    while (1) {
        cell = fn_1_A268(lbl_1_bss_4DC, t->grid);
        if ((cell & 0x40) == 0) {
            fn_1_D204(t, 0x14, 0);
        }
        M518_WAIT(M518Tile, 1);
    }
}

void fn_1_D204(M518Tile *t, s16 a, s16 b)
{
    t->unkA = a;
    t->unkC = b;
    t->state = 2;
}

void fn_1_D218(M518Tile *t)
{
    Vec a;
    Vec b;
    Vec c;
    s32 i;

    Hu3DModelShadowMapSet(t->mdl);
    Hu3DModelShadowReset(t->mdl);
    M518_WAIT(M518Tile, t->unkC);
    a = t->pos;
    b = t->pos;
    b.y = -100.0f;
    c = t->pos;
    Hu3DMotionStartEndSet(t->mdl, 5.0f, 10.0f);
    Hu3DModelAttrReset(t->mdl, 0x40000002);
    Hu3DMotionTimeSet(t->mdl, 0.0f);
    Hu3DMotionSpeedSet(t->mdl, 0.5f);
    switch (t->unkE) {
        case 1:
            fn_1_E7B4(0x701, t->pos);
            break;
        case 2:
            fn_1_E7B4(0x700, t->pos);
            break;
        case 3:
            fn_1_E7B4(0x702, t->pos);
            break;
    }
    for (i = 0; i < t->unkA; i++) {
        c.y = a.y + (b.y - a.y) * ((1.0f / (f32)t->unkA) * (f32)(i + 1));
        fn_1_DA7C(t, c);
        M518_WAIT(M518Tile, 1);
    }
    t->state = 0;
    while (1) {
        M518_WAIT(M518Tile, 1);
    }
}

void fn_1_D578(M518Tile *t, s16 a, s16 b)
{
    t->unkA = a;
    t->unkC = b;
    t->state = 3;
}

void fn_1_D58C(M518Tile *t)
{
    Vec a;
    Vec b;
    Vec c;
    s32 i;

    Hu3DModelShadowSet(t->mdl);
    Hu3DModelShadowMapObjReset(t->mdl);
    M518_WAIT(M518Tile, t->unkC);
    if (t->unkC > 5) {
        fn_1_E7B4(0x703, t->pos);
    }
    a = t->pos;
    b = t->pos;
    b.y = -100.0f;
    c = t->pos;
    Hu3DMotionStartEndSet(t->mdl, 0.0f, 5.0f);
    Hu3DModelAttrReset(t->mdl, 0x40000002);
    Hu3DMotionTimeSet(t->mdl, 0.0f);
    Hu3DMotionSpeedSet(t->mdl, 0.5f);
    for (i = 0; i < t->unkA; i++) {
        c.y = a.y + (b.y - a.y) * (1.0 - HuCos(90.0f * ((1.0f / (f32)t->unkA) * (f32)(i + 1))));
        fn_1_DA7C(t, c);
        M518_WAIT(M518Tile, 1);
    }
    c.x = t->pos.x;
    c.z = t->pos.z;
    c.y = 4.0f;
    CharEffectDustCreate(1, 8.0f + (f32)frandmod(4), (HuVecF *)&c);
    HuAudFXPlay(0x704);
    t->unkA = 10;
    t->unkC = 0;
    t->unk2C = 60.0f;
    t->unkE = -1;
    t->state = 1;
    t->prevState = 2;
    while (1) {
        M518_WAIT(M518Tile, 1);
    }
}

void fn_1_D958(M518Tile *t, M518Pos pos)
{
    Vec v;

    v.x = -1100.0f + 200.0f * (f32)pos.x;
    v.y = -100.0f;
    v.z = -1100.0f + 200.0f * (f32)pos.y;
    fn_1_DA7C(t, v);
    t->grid = pos;
}

void fn_1_DA7C(M518Tile *t, Vec v)
{
    Hu3DModelPosSet(t->mdl, v.x, v.y, v.z);
    t->pos = v;
}

void fn_1_DADC(M518Tile *t, Vec v)
{
    MtxPtr mtx;
    Mtx rm;

    mtx = Hu3DData[t->mdl].mtx;
    PSMTXIdentity(mtx);
    PSMTXIdentity(rm);
    PSMTXRotRad(rm, 'x', 0.017453292f * v.x);
    PSMTXConcat(mtx, rm, mtx);
    PSMTXRotRad(rm, 'y', 0.017453292f * v.y);
    PSMTXConcat(mtx, rm, mtx);
    PSMTXRotRad(rm, 'z', 0.017453292f * v.z);
    PSMTXConcat(mtx, rm, mtx);
    Hu3DModelRotSet(t->mdl, 0.0f, 0.0f, 0.0f);
    t->rot = v;
}

M518Queue *fn_1_DC14(s32 cap)
{
    M518Queue *q;

    q = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Queue), HU_MEMNUM_OVL);
    q->buf = HuMemDirectMallocNum(HEAP_HEAP, cap * 4, HU_MEMNUM_OVL);
    q->cap = cap;
    q->tail = 0;
    q->head = 0;
    return q;
}

s32 fn_1_DC84(M518Queue *q, s32 val)
{
    if (q->tail == q->cap) {
        return 0;
    }
    q->buf[q->tail++] = val;
    return 1;
}

s32 fn_1_DCBC(M518Queue *q, s32 *out)
{
    if (q->tail == q->head) {
        return 0;
    }
    *out = q->buf[q->head++];
    return 1;
}

void fn_1_DCF8(M518Queue *q)
{
    q->tail = 0;
    q->head = 0;
}

s32 fn_1_DD0C(M518Queue *q)
{
    s32 r;

    if (q->tail == q->head) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

M518Part *fn_1_DD40(void)
{
    M518Part *part;
    HU3DMODEL *m;
    HU3DPARTICLE *pp;

    part = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M518Part), HU_MEMNUM_OVL);
    part->active = 0;
    part->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x210002, HU_MEMNUM_OVL, HEAP_MODEL));
    part->mdl = Hu3DParticleCreate(part->anim, 0x20);
    Hu3DParticleBlendModeSet(part->mdl, 0);
    Hu3DModelScaleSet(part->mdl, 1.0f, 1.0f, 1.0f);
    m = &Hu3DData[part->mdl];
    pp = m->hookData;
    pp->work = part;
    Hu3DParticleHookSet(part->mdl, fn_1_DE2C);
#ifdef TARGET_PC
    {
        extern void Hu3DQuietHookAdd(const void *hook);
        Hu3DQuietHookAdd((const void *)fn_1_DE2C); // writes its own particles and hides its own model
    }
#endif
    fn_1_DE8C(part);
    return part;
}

void (*lbl_1_data_94[2])(M518Part *, HU3DMODEL *, HU3DPARTICLE *, Mtx) = { fn_1_DEF0, fn_1_E2A0 };

void fn_1_DE2C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    lbl_1_data_94[particleP->dataCnt](particleP->work, modelP, particleP, mtx);
}

void fn_1_DE8C(M518Part *part)
{
    HU3DPARTICLE *pp;
    HU3DMODEL *m;

    Hu3DModelAttrSet(part->mdl, 1);
    m = &Hu3DData[part->mdl];
    pp = m->hookData;
    pp->dataCnt = 0;
}

void fn_1_DEF0(M518Part *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
}

void fn_1_DEF4(M518Part *part)
{
    HU3DMODEL *m;
    HU3DPARTICLE *pp;
    HU3DPARTICLEDATA *d;
    f32 ang;
    f32 rad;
    s32 i;

    Hu3DModelAttrReset(part->mdl, 1);
    Hu3DModelPosSet(part->mdl, part->pos.x, part->pos.y, part->pos.z);
    Hu3DModelLayerSet(part->mdl, 3);
    Hu3DModelScaleSet(part->mdl, 1.0f, 1.0f, 1.0f);
    Hu3DParticleColSet(part->mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleScaleSet(part->mdl, 0.0f);
    m = &Hu3DData[part->mdl];
    pp = m->hookData;
    d = pp->data;
    pp->emitCnt = 0;
    for (i = 0, d = pp->data; i < pp->maxCnt; i++, d++) {
        d->accel.x = 0.0f;
        d->scale = 0.0f;
        ang = (360.0f / (f32)pp->maxCnt) * (f32)i;
        rad = part->size + (f32)frandmod((u32)(s32)(part->size * 0.25f));
        d->pos.x = rad * HuSin(ang);
        d->pos.z = rad * HuCos(ang);
        d->pos.y = (f32)frandmod(0x19);
        d->vel.x = 5.0 * HuSin(ang);
        d->vel.y = 9.0f + (f32)frandmod(2);
        d->vel.z = 5.0 * HuCos(ang);
        d->accel.x = 30.0f;
        d->accel.y = 15.0f;
        d->accel.z = 17.0f;
        d->scale = 80.0f + (f32)frandmod(0x14);
        d->color.a = 200;
    }
    pp->dataCnt = 1;
}

void fn_1_E2A0(M518Part *part, HU3DMODEL *modelP, HU3DPARTICLE *pp, Mtx mtx)
{
    HU3DPARTICLEDATA *d;
    HU3DMODEL *m;
    HU3DPARTICLE *pp2;
    s32 i;
    s32 a;

    d = pp->data;
    for (i = 0; i < pp->maxCnt; i++, d++) {
        if (d->accel.x != 0.0f) {
            d->pos.x += d->vel.x;
            d->pos.y += d->vel.y;
            d->pos.z += d->vel.z;
            d->vel.x *= 0.95f;
            d->vel.z *= 0.95f;
            if (d->vel.y > 0.1f) {
                d->vel.y -= 0.2f;
            }
            if (d->vel.y < 0.0f) {
                d->vel.y = 0.0f;
            }
            d->scale += d->accel.y;
            if (d->accel.y > 2.0f) {
                d->accel.y -= 1.5f;
            }
            a = d->color.a;
            a = (s32)((f32)a - d->accel.z);
            if (d->accel.z > 3.0f) {
                d->accel.z -= 1.0f;
            }
            if (a < 0) {
                a = 0;
                d->accel.x = 0.0f;
            }
            d->color.a = a;
            if (d->accel.x == 0.0f) {
                d->scale = 0.0f;
            }
        }
    }
    if (pp->emitCnt++ > 0x3C) {
        part->active = 0;
        Hu3DModelAttrSet(part->mdl, 1);
        m = &Hu3DData[part->mdl];
        pp2 = m->hookData;
        pp2->dataCnt = 0;
    }
}

s32 fn_1_E508(Vec pos, f32 size)
{
    M518Part *part;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        part = lbl_1_bss_50[i];
        if (part->active == 0) {
            break;
        }
    }
    if (i == 0x40) {
        return 0;
    }
    part->active = 1;
    part->pos = pos;
    part->size = size;
    fn_1_DEF4(part);
    return 1;
}

f32 lbl_1_data_9C = 1800.0f;
f32 lbl_1_data_A0 = 1200.0f;

s16 fn_1_E5BC(Vec pos)
{
    f32 z;
    f32 az;
    s32 vol;
    s32 r;
    s16 res;

    z = pos.z;
    if (z < 0.0f) {
        az = -z;
    } else {
        az = z;
    }
    if (az < lbl_1_data_9C) {
        vol = (s16)((15.0f / lbl_1_data_9C) * z) + 0x6E;
    } else {
        if (z > 0.0f) {
            r = 0x7F;
        } else {
            r = 0x60;
        }
        vol = r;
    }
    res = vol;
    if (res > 0x7F) {
        res = 0x7F;
    }
    if (res < 0x60) {
        res = 0x60;
    }
    return res;
}

s16 fn_1_E6B8(Vec pos)
{
    f32 x;
    f32 ax;
    s32 pan;
    s32 r;
    s16 res;

    x = pos.x;
    if (x < 0.0f) {
        ax = -x;
    } else {
        ax = x;
    }
    if (ax < lbl_1_data_A0) {
        pan = (s16)((32.0f / lbl_1_data_A0) * x) + 0x40;
    } else {
        if (x > 0.0f) {
            r = 0x60;
        } else {
            r = 0x20;
        }
        pan = r;
    }
    res = pan;
    if (res > 0x60) {
        res = 0x60;
    }
    if (res < 0x20) {
        res = 0x20;
    }
    return res;
}

s32 fn_1_E7B4(s32 id, Vec pos)
{
    return HuAudFXPlayVolPan(id, fn_1_E5BC(pos), fn_1_E6B8(pos));
}

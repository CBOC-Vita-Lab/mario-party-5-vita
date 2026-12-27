#define HU_ORIG_frandmod_noproto // ORIGINAL BUG: fn_1_4E18 passes a float to frandmod
#ifdef TARGET_PC
#include "port/ws_overrides.h"
#endif
#include <math.h>
#include "game/printfunc.h"
#include "game/pad.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/frand.h"
#include "game/charman.h"
#include "game/init.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/armem.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/object.h"
#include "game/main.h"
#include "game/process.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "REL/m519dll.h"

#define M519_ABS(x) (((x) < 0.0f) ? -(x) : (x))

// wait N frames; leave the calling state function as soon as its state changes
#define M519_WAIT(T, N) \
    { \
        s32 _j; \
        s16 _state; \
        s16 _prev; \
        s32 _n; \
        _n = (N); \
        for (_j = 0; _j < _n; _j++) { \
            HuPrcVSleep(); \
            _state = ((T *)HuPrcCurrentGet()->property)->state; \
            _prev = ((T *)HuPrcCurrentGet()->property)->prevState; \
            ((T *)HuPrcCurrentGet()->property)->prevState = _state; \
            if (_state != _prev) { \
                return; \
            } \
        } \
    }

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];
void ObjectSetup(void);
void fn_1_21C(void);
void fn_1_28C(s16 mode, s16 frameNo);
void fn_1_9F4(s16 mode, s16 frameNo);
void fn_1_D64(void);
void fn_1_143C(s16 mode, s16 frameNo);
void fn_1_14E8(s16 mode, s16 frameNo);
void fn_1_1628(s16 mode, s16 frameNo);
void fn_1_19C4(s16 mode, s16 frameNo);
void fn_1_1FC0(s16 mode, s16 frameNo);
M519STAGE *fn_1_2298(void);
void fn_1_2654(void);
void fn_1_2730(M519STAGE *stage);
void fn_1_2790(M519STAGE *stage);
M519PLAYER *fn_1_297C(s16 type, s16 playerNo);
M519INFO *fn_1_A204(s16 group, s16 playerNo);
void fn_1_3518(M519PLAYER *player, M519INFO *info);
void fn_1_3138(M519PLAYER *player, Vec *pos);
void fn_1_3290(M519PLAYER *player, Vec *rot);
void fn_1_9B9C(M519PLAYER *player);
M519ENEMY *fn_1_AB40(s16 type);
M519PANEL *fn_1_D0BC(s16 type, s16 no);
void fn_1_D65C(M519PANEL *panel, M519VEC2 *pos);
void fn_1_D7B0(M519PANEL *panel);
void fn_1_3658(M519PLAYER *player);
s32 fn_1_A1D4(M519PLAYER *player);
void fn_1_8E40(M519PLAYER *player);
void fn_1_F2DC(M519PANEL *panel);
void fn_1_F7F0(M519PANEL *panel);
void fn_1_2900(M519STAGE *stage);
void fn_1_A628(M519INFO *info);
void fn_1_35B0(M519PLAYER *player);
void fn_1_A44C(M519INFO *info, Vec *pos);
void fn_1_A4EC(M519INFO *info, Vec *rot);
void fn_1_AE24(M519ENEMY *enemy, Vec *pos);
void fn_1_AEC4(M519ENEMY *enemy, Vec *rot);
void fn_1_B0B0(M519ENEMY *enemy);
void fn_1_A6B8(M519INFO *info);
void fn_1_A770(M519INFO *info);
void fn_1_27FC(M519STAGE *stage);

// local prototypes (functions defined before use, inlined by the compiler)
void fn_1_2270(void);
void fn_1_2694(M519STAGE *stage);
void fn_1_2890(M519STAGE *stage);
void fn_1_3098(M519PLAYER *player);
void fn_1_3274(Vec *out, M519PLAYER *player);
void fn_1_34FC(Vec *out, M519PLAYER *player);
void fn_1_3580(M519PLAYER *player);
f32 fn_1_7EB8(M519PLAYER *player, Vec *target);
f32 fn_1_7FFC(M519PLAYER *player, Vec *target);
s32 fn_1_8DD0(M519PLAYER *player);
void fn_1_A4D0(Vec *out, M519INFO *info);
void fn_1_A570(Vec *out, M519INFO *info);
void fn_1_A58C(M519INFO *info);
void fn_1_AEA8(Vec *out, M519ENEMY *enemy);
void fn_1_AF48(Vec *out, M519ENEMY *enemy);
void fn_1_AF64(M519ENEMY *enemy);
void fn_1_C30C(Vec *out, M519DECOR *decor);
void fn_1_C3AC(Vec *out, M519DECOR *decor);
void fn_1_C464(M519DECOR *decor);
void fn_1_CD70(Vec *out, M519PART *part);
void fn_1_CD8C(M519PART *part);
M519VEC2 fn_1_D708(M519PANEL *panel);
void fn_1_D714(M519PANEL *panel);

// .data tables (state functions); the functions are defined further down
void fn_1_26A0(M519STAGE *stage);
void fn_1_35BC(M519PLAYER *player);
void fn_1_3664(M519PLAYER *player);
void fn_1_8188(M519PLAYER *player);
void fn_1_98AC(M519PLAYER *player);
void fn_1_9BA8(M519PLAYER *player);
void fn_1_5EDC(M519PLAYER *player);
void fn_1_A068(M519PLAYER *player);
void fn_1_A598(M519INFO *info);
void fn_1_A634(M519INFO *info);
void fn_1_A6C4(M519INFO *info);
void fn_1_A77C(M519INFO *info);
void fn_1_A834(M519INFO *info);
void fn_1_B004(M519ENEMY *enemy);
void fn_1_B0BC(M519ENEMY *enemy);
void fn_1_C3D4(M519DECOR *decor);
void fn_1_C570(M519DECOR *decor);
void fn_1_C798(M519DECOR *decor);
void fn_1_C470(M519DECOR *decor);
void fn_1_CDF0(M519PART *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_CEE4(M519PART *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_D720(M519PANEL *panel);
void fn_1_D7BC(M519PANEL *panel);
void fn_1_E174(M519PANEL *panel);
void fn_1_F2E8(M519PANEL *panel);
void fn_1_DD08(M519PANEL *panel);
void fn_1_ED78(M519PANEL *panel);
void fn_1_F568(M519PANEL *panel);
void fn_1_68E4(M519PLAYER *player);
void fn_1_69BC(M519PLAYER *player);
void fn_1_7998(M519PLAYER *player);
void fn_1_8D40(M519PLAYER *player);

char lbl_1_data_0[] = "itemhook_c";
char lbl_1_data_B[] = "itemfook";
char *lbl_1_data_14[2] = { lbl_1_data_0, lbl_1_data_B };
void (*lbl_1_data_1C[1])(M519STAGE *) = { fn_1_26A0 };
void (*lbl_1_data_20[2][5])(M519PLAYER *) = {
    { fn_1_35BC, fn_1_3664, fn_1_8188, fn_1_98AC, fn_1_9BA8 },
    { fn_1_35BC, fn_1_5EDC, fn_1_8188, fn_1_98AC, fn_1_A068 },
};
void (*lbl_1_data_48[5])(M519INFO *) = { fn_1_A598, fn_1_A634, fn_1_A6C4, fn_1_A77C, fn_1_A834 };
void (*lbl_1_data_5C[2])(M519ENEMY *) = { fn_1_B004, fn_1_B0BC };
void (*lbl_1_data_64[4])(M519DECOR *) = { fn_1_C3D4, fn_1_C570, fn_1_C798, fn_1_C470 };
void (*lbl_1_data_74[2])(M519PART *, HU3DMODEL *, HU3DPARTICLE *, Mtx) = { fn_1_CDF0, fn_1_CEE4 };
void (*lbl_1_data_7C[4][4])(M519PANEL *) = {
    { fn_1_D720, fn_1_D7BC, fn_1_E174, fn_1_F2E8 },
    { fn_1_D720, fn_1_DD08, fn_1_ED78, fn_1_F568 },
    { fn_1_D720, fn_1_DD08, fn_1_ED78, fn_1_F568 },
    { fn_1_D720, fn_1_DD08, fn_1_ED78, fn_1_F568 },
};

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

static s32 lbl_1_bss_0;
static s32 lbl_1_bss_4;
static s32 lbl_1_bss_8;
static s16 lbl_1_bss_C;
static s32 lbl_1_bss_10;
static s32 lbl_1_bss_14;
static s16 lbl_1_bss_18[4];
static M519PANEL *lbl_1_bss_20[4];
static s16 lbl_1_bss_30;
static s16 lbl_1_bss_32;
static M519ENEMY *lbl_1_bss_38[0x2C];
static M519INFO *lbl_1_bss_E8[4];
static M519PLAYER *lbl_1_bss_F8[4];
static OMCAMERAVIEW lbl_1_bss_108[4];
static M519STAGE *lbl_1_bss_178;
static OMOBJ *lbl_1_bss_17C;

static const u16 lbl_1_rodata_10[4] = { 1, 2, 4, 8 };
static const s16 lbl_1_rodata_18[2] = { 0x20, 0x60 };
static const s16 lbl_1_rodata_1C[2] = { 0x30, 0x50 };
static const M519POLAR lbl_1_rodata_20[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 1800.0f, 180.0f, 180.0f },
    { 1800.0f, 45.0f, 45.0f },
    { 1800.0f, 315.0f, 315.0f },
};
// unreferenced light tables
static const M519LIGHT lbl_1_rodata_50[3] = {
    { { 0.0f, 1200.0f, 5.0f }, { 0.0f, 0.0f, -5.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { { 0.0f, 1200.0f, 5.0f }, { 0.0f, 0.0f, -5.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { { 0.0f, 1200.0f, 5.0f }, { 0.0f, 0.0f, -5.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
};
static const M519LIGHT lbl_1_rodata_A4[3] = {
    { { 0.0f, 1500.0f, 1500.0f }, { 0.0f, 0.0f, -1500.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { { 0.0f, 1500.0f, 1500.0f }, { 0.0f, 0.0f, -1500.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { { 0.0f, 1500.0f, 1500.0f }, { 0.0f, 0.0f, -1500.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
};
static const f32 lbl_1_rodata_F8[3][9] = {
    { 0.0f, 5000.0f, 100.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 5000.0f, 100.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 5000.0f, 100.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
static const s32 lbl_1_rodata_164[13] = {
    0x1F9, 0x1E5, 0x25D, 0x2AD, 0x285, 0x1BD, 0x299, 0x1D1, 0x271, 0x235, 0x249, 0x221, 0x20D,
};
static const M519CAM lbl_1_rodata_198[4] = {
    { 50.0f, 10.0f, 24000.0f, 1.2f, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, 0.0f, 0.0f, 640.0f, 480.0f },
    { 50.0f, 10.0f, 24000.0f, 1.7625275f, 596.0f, 0.0f, 364.0f, 213.33f, 0.0f, 1.0f, 640.0f, 0.0f, 320.0f, 173.33f },
    { 50.0f, 10.0f, 24000.0f, 2.1692724f, 596.0f, 153.33f, 364.0f, 153.33f, 0.0f, 1.0f, 640.0f, 173.33f, 320.0f, 133.33f },
    { 50.0f, 10.0f, 24000.0f, 1.7625275f, 596.0f, 286.66f, 276.0f, 193.33f, 0.0f, 1.0f, 640.0f, 306.66f, 320.0f, 173.33f },
};
static const u32 lbl_1_rodata_278[3] = { 0x4D0047, 0x4D0048, 0x4D0048 };
static const M519SPAWN lbl_1_rodata_284[4] = {
    { 0, { 128.0f, 520.0f } },
    { 1, { 640.0f, 87.0f } },
    { 2, { 640.0f, 240.5f } },
    { 3, { 640.0f, 394.0f } },
};

void ObjectSetup(void)
{
    HUPROCESS *process;
    MGSEQ_PARAM param;

    process = omInitObjMan(1, 0x2000);
    lbl_1_bss_17C = omAddObjEx(process, 0x1000, 0, 0, 0, omOutViewMulti);
    lbl_1_bss_17C->work[0] = 4;
    omGameSysInit(process);
    Hu3DNoSyncSet(1);
    param.maxTime = 60;
    param.timerPos = 0;
    param.initHook = fn_1_28C;
    param.fadeInHook = fn_1_9F4;
    param.startHook = fn_1_143C;
    param.mainHook = fn_1_14E8;
    param.finishHook = fn_1_1628;
    param.preWinnerHook = fn_1_19C4;
    param.winnerHook = fn_1_1FC0;
    param.fadeOutHook = NULL;
    param.closeHook = NULL;
    MgSeqCreate(&param);
    if (GWSubGameNoGet() == -1) {
        lbl_1_bss_30 = (s32)GlobalCounter % 3;
    } else {
        lbl_1_bss_30 = GWSubGameNoGet();
    }
}

void fn_1_21C(void)
{
    while (omSysExitReq == 0) {
        HuPrcVSleep();
    }
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_28C(s16 mode, s16 frameNo)
{
    s16 grp[4];
    M519VEC2 pos;
    s32 i;
    s32 enemyNo;
    s32 j;
    M519VEC2 *posP;

    switch (frameNo) {
        case 0:
            lbl_1_bss_178 = fn_1_2298();
            for (i = 0; i < 4; i++) {
                switch (i) {
                    case 0:
                        lbl_1_bss_F8[i] = fn_1_297C(0, i);
                        break;
                    case 1:
                    case 2:
                    case 3:
                        lbl_1_bss_F8[i] = fn_1_297C(1, i);
                        break;
                }
            }
            for (i = 0; i < 4; i++) {
                grp[i] = GwPlayerConf[i].grp;
            }
            j = 0;
            for (i = 0; i < 4; i++) {
                if (grp[i] == 0) {
                    j++;
                }
            }
            if (j == 1) {
                for (i = 0; i < 4; i++) {
                    if (grp[i] != 0) {
                        grp[i] = 1;
                    }
                }
            } else {
                grp[0] = 0;
                grp[1] = 1;
                grp[2] = 1;
                grp[3] = 1;
            }
            for (i = 0; i < 4; i++) {
                lbl_1_bss_E8[i] = fn_1_A204(grp[i], i);
            }
            for (i = 0; i < 4; i++) {
                if (grp[i] == 0) {
                    fn_1_3518(lbl_1_bss_F8[0], lbl_1_bss_E8[i]);
                    break;
                }
            }
            j = 1;
            for (i = 0; i < 4; i++) {
                if (grp[i] != 0) {
                    fn_1_3518(lbl_1_bss_F8[j++], lbl_1_bss_E8[i]);
                }
            }
            enemyNo = 0;
            for (i = 0; i < 1; i++, enemyNo++) {
                lbl_1_bss_38[enemyNo] = fn_1_AB40(3);
            }
            for (i = 0; i < 2; i++, enemyNo++) {
                lbl_1_bss_38[enemyNo] = fn_1_AB40(2);
            }
            for (i = 0; i < 1; i++, enemyNo++) {
                lbl_1_bss_38[enemyNo] = fn_1_AB40(1);
            }
            for (i = 0; i < 8; i++, enemyNo++) {
                lbl_1_bss_38[enemyNo] = fn_1_AB40(0);
            }
            for (i = 0; i < 0x20; i++, enemyNo++) {
                lbl_1_bss_38[enemyNo] = fn_1_AB40(4);
            }
            for (i = 0; i < 4; i++) {
                lbl_1_bss_20[i] = fn_1_D0BC(lbl_1_rodata_284[i].type, i);
                pos = lbl_1_rodata_284[i].pos;
                posP = &pos;
                fn_1_D65C(lbl_1_bss_20[i], posP);
            }
            for (i = 0; i < 3; i++) {
                lbl_1_bss_18[i] = espEntry(lbl_1_rodata_278[i], 0, 0);
                espPriSet(lbl_1_bss_18[i], 0x1F4);
#ifdef TARGET_PC
                espWsSet(lbl_1_bss_18[i], PORT_WSA_FILL);   /* 16:9: the lines between the views: placed and sized from the viewports */
#endif
            }
            lbl_1_bss_32 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
            Hu3DGLightPosAimSetV(lbl_1_bss_32, (HuVecF *)&lbl_1_rodata_A4[lbl_1_bss_30].pos, (HuVecF *)&lbl_1_rodata_A4[lbl_1_bss_30].aim);
            Hu3DGLightColorSet(lbl_1_bss_32, lbl_1_rodata_A4[lbl_1_bss_30].color[0], lbl_1_rodata_A4[lbl_1_bss_30].color[1],
                lbl_1_rodata_A4[lbl_1_bss_30].color[2], lbl_1_rodata_A4[lbl_1_bss_30].color[3]);
            Hu3DGLightStaticSet(lbl_1_bss_32, 0);
            Hu3DCameraCreate(0xF);
            for (i = 0; i < 4; i++) {
                s16 camBit = lbl_1_rodata_10[i];
                Hu3DCameraPerspectiveSet(camBit, lbl_1_rodata_198[i].fov, lbl_1_rodata_198[i].near, lbl_1_rodata_198[i].far,
                    lbl_1_rodata_198[i].aspect);
                Hu3DCameraViewportSet(camBit, lbl_1_rodata_198[i].vpX, lbl_1_rodata_198[i].vpY, lbl_1_rodata_198[i].vpW,
                    lbl_1_rodata_198[i].vpH, lbl_1_rodata_198[i].vpNear, lbl_1_rodata_198[i].vpFar);
                Hu3DCameraScissorSet(camBit, lbl_1_rodata_198[i].scX, lbl_1_rodata_198[i].scY, lbl_1_rodata_198[i].scW,
                    lbl_1_rodata_198[i].scH);
            }
            break;
    }
    MgSeqModeNext();
}

void fn_1_9F4(s16 mode, s16 frameNo)
{
    Vec tmpPos;
    Vec tmpRot;
    Vec pos;
    Vec rot;
    Vec *posP;
    Vec *rotP;
    f32 radius;
    f32 angle;
    f32 yaw;
    s32 i;

    switch (frameNo) {
        case 0:
            lbl_1_bss_10 = HuAudFXPlay(0x708);
            for (i = 0; i < 4; i++) {
                radius = lbl_1_rodata_20[i].radius;
                angle = lbl_1_rodata_20[i].angle;
                yaw = lbl_1_rodata_20[i].rot;
                tmpPos.x = radius * sin(M_PI * angle / 180.0);
                tmpPos.z = radius * cos(M_PI * angle / 180.0);
                tmpPos.y = 0.0f;
                tmpRot.x = 0.0f;
                tmpRot.z = 0.0f;
                tmpRot.y = yaw;
                pos = tmpPos;
                posP = &pos;
                fn_1_3138(lbl_1_bss_F8[i], posP);
                rot = tmpRot;
                rotP = &rot;
                fn_1_3290(lbl_1_bss_F8[i], rotP);
                fn_1_9B9C(lbl_1_bss_F8[i]);
            }
            for (i = 0; i < 4; i++) {
                lbl_1_bss_108[i].center.x = 0.0f;
                lbl_1_bss_108[i].center.y = 0.0f;
                lbl_1_bss_108[i].center.z = 0.0f;
                lbl_1_bss_108[i].rot.x = -10.0f;
                lbl_1_bss_108[i].rot.y = 0.0f;
                lbl_1_bss_108[i].rot.z = 0.0f;
                lbl_1_bss_108[i].zoom = 1000.0f;
                omCameraViewSetMulti(lbl_1_rodata_10[i], &lbl_1_bss_108[i]);
            }
            break;
        case 0x78:
            HuAudFXStop(lbl_1_bss_10);
            break;
        case 0xB4:
            fn_1_2730(lbl_1_bss_178);
            fn_1_D64();
            fn_1_2790(lbl_1_bss_178);
            MgSeqModeNext();
            break;
    }
}

static const M519CAM lbl_1_rodata_2D0[2][4] = {
    {
        { 50.0f, 100.0f, 24000.0f, 1.2f, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, 0.0f, 0.0f, 640.0f, 480.0f },
        { 50.0f, 100.0f, 24000.0f, 1.7625275f, 596.0f, 0.0f, 364.0f, 213.33f, 0.0f, 1.0f, 640.0f, 0.0f, 320.0f, 173.33f },
        { 50.0f, 100.0f, 24000.0f, 2.1692724f, 596.0f, 153.33f, 364.0f, 153.33f, 0.0f, 1.0f, 640.0f, 173.33f, 320.0f, 133.33f },
        { 50.0f, 100.0f, 24000.0f, 1.7625275f, 596.0f, 286.66f, 276.0f, 193.33f, 0.0f, 1.0f, 640.0f, 306.66f, 320.0f, 173.33f },
    },
    {
        { 50.0f, 100.0f, 24000.0f, 0.6f, 0.0f, 0.0f, 320.0f, 480.0f, 0.0f, 1.0f, 0.0f, 0.0f, 320.0f, 480.0f },
        { 50.0f, 100.0f, 24000.0f, 1.7625275f, 276.0f, 0.0f, 364.0f, 213.33f, 0.0f, 1.0f, 320.0f, 0.0f, 320.0f, 173.33f },
        { 50.0f, 100.0f, 24000.0f, 1.7625275f, 276.0f, 153.33f, 364.0f, 193.33f, 0.0f, 1.0f, 320.0f, 173.33f, 320.0f, 133.33f },
        { 50.0f, 100.0f, 24000.0f, 1.7625275f, 276.0f, 286.66f, 364.0f, 193.33f, 0.0f, 1.0f, 320.0f, 306.66f, 320.0f, 173.33f },
    },
};

void fn_1_D64(void)
{
    f32 t;
    f32 d;
    f32 a;
    f32 b;
    f32 c;
    f32 e;
    f32 f;
    f32 g;
    f32 h;
    s16 camBit;
    s32 frame;
    s32 i;

#define CAM0 lbl_1_rodata_2D0[0][i]
#define CAM1 lbl_1_rodata_2D0[1][i]
    for (frame = 1; frame <= 60; frame++) {
        for (i = 0; i < 4; i++) {
            camBit = lbl_1_rodata_10[i];
            t = sin(M_PI * (90.0f * (0.016666668f * frame)) / 180.0);
            g = CAM0.fov + t * (CAM1.fov - CAM0.fov);
            e = CAM0.near + t * (CAM1.near - CAM0.near);
            f = CAM0.far + t * (CAM1.far - CAM0.far);
            h = CAM0.aspect + t * (CAM1.aspect - CAM0.aspect);
            Hu3DCameraPerspectiveSet(camBit, g, e, f, h);
            a = CAM0.vpX + t * (CAM1.vpX - CAM0.vpX);
            b = CAM0.vpY + t * (CAM1.vpY - CAM0.vpY);
            c = CAM0.vpW + t * (CAM1.vpW - CAM0.vpW);
            d = CAM0.vpH + t * (CAM1.vpH - CAM0.vpH);
            e = CAM0.vpNear + t * (CAM1.vpNear - CAM0.vpNear);
            f = CAM0.vpFar + t * (CAM1.vpFar - CAM0.vpFar);
            Hu3DCameraViewportSet(camBit, a, b, c, d, e, f);
            a = CAM0.scX + t * (CAM1.scX - CAM0.scX);
            b = CAM0.scY + t * (CAM1.scY - CAM0.scY);
            c = CAM0.scW + t * (CAM1.scW - CAM0.scW);
            d = CAM0.scH + t * (CAM1.scH - CAM0.scH);
            Hu3DCameraScissorSet(camBit, a, b, c, d);
            switch (i) {
                case 0:
                    espPosSet(lbl_1_bss_18[0], 0.9f * c, 239.0f);
                    break;
                case 1:
                    espPosSet(lbl_1_bss_18[1], 16.0f + 0.9f * (160.0f + a), (b + d) - 1.0f);
                    break;
                case 2:
                    espPosSet(lbl_1_bss_18[2], 16.0f + 0.9f * (160.0f + a), (b + d) - 1.0f);
                    break;
            }
        }
        HuPrcVSleep();
    }
#undef CAM0
#undef CAM1
}

void fn_1_143C(s16 mode, s16 frameNo)
{
    s32 i;
    s32 j;

    switch (frameNo) {
        case 0:
            lbl_1_bss_14 = HuAudSStreamPlay(0x3E);
            for (i = 0; i < 4; i++) {
                fn_1_D7B0(lbl_1_bss_20[i]);
                for (j = 0; j < 12; j++) {
                    HuPrcVSleep();
                }
            }
            break;
        case 0x78:
            MgSeqModeNext();
            break;
    }
}

void fn_1_14E8(s16 mode, s16 frameNo)
{
    s32 i;

    switch (frameNo) {
        case 0:
            for (i = 0; i < 4; i++) {
                fn_1_3658(lbl_1_bss_F8[i]);
                lbl_1_bss_F8[i]->unk44 = 1;
            }
            break;
        default:
            if (fn_1_A1D4(lbl_1_bss_F8[0]) != 0) {
                lbl_1_bss_0 = 1;
            }
            if (fn_1_A1D4(lbl_1_bss_F8[1]) != 0 && fn_1_A1D4(lbl_1_bss_F8[2]) != 0 && fn_1_A1D4(lbl_1_bss_F8[3]) != 0) {
                lbl_1_bss_4 = 1;
            }
            if (lbl_1_bss_0 != 0 || lbl_1_bss_4 != 0) {
                MgSeqModeNext();
            }
            if ((u32)MgSeqTimerValueGet() == 0) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_1628(s16 mode, s16 frameNo)
{
    s32 i;
    M519PLAYER *player;
    s32 playerNo1;
    s32 playerNo2;
    s32 playerNo3;
    s32 playerNo0;

    switch (frameNo) {
        case 0:
            lbl_1_bss_8 = 1;
            HuAudSStreamFadeOut(lbl_1_bss_14, 1000);
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_F8[i];
                player->unk44 = 0;
                player->unk36 = 0;
                player->unk38 = 0;
                fn_1_8E40(player);
            }
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_F8[i];
                if (fn_1_A1D4(player) == 0) {
                    fn_1_F2DC(lbl_1_bss_20[player->playerNo]);
                }
            }
            break;
        case 30:
            if ((lbl_1_bss_0 == 0 && lbl_1_bss_4 == 0) || (lbl_1_bss_0 != 0 && lbl_1_bss_4 != 0)) {
                MgSeqDrawSet();
            } else if (lbl_1_bss_0 != 0) {
                MgSeqWinnerSet(lbl_1_bss_E8[lbl_1_bss_F8[1]->partner]->charNo, lbl_1_bss_E8[lbl_1_bss_F8[2]->partner]->charNo,
                    lbl_1_bss_E8[lbl_1_bss_F8[3]->partner]->charNo, -1);
                playerNo1 = lbl_1_bss_E8[lbl_1_bss_F8[1]->partner]->playerNo;
                GWMgCoinBonusSet(playerNo1, 10);
                playerNo2 = lbl_1_bss_E8[lbl_1_bss_F8[2]->partner]->playerNo;
                GWMgCoinBonusSet(playerNo2, 10);
                playerNo3 = lbl_1_bss_E8[lbl_1_bss_F8[3]->partner]->playerNo;
                GWMgCoinBonusSet(playerNo3, 10);
            } else if (lbl_1_bss_4 != 0) {
                MgSeqWinnerSet(lbl_1_bss_E8[lbl_1_bss_F8[0]->partner]->charNo, -1, -1, -1);
                playerNo0 = lbl_1_bss_E8[lbl_1_bss_F8[0]->partner]->playerNo;
                GWMgCoinBonusSet(playerNo0, 10);
            }
            break;
    }
}

static const f32 lbl_1_rodata_4B8[4] = { -320.0f, -60.0f, 130.0f, 320.0f };
static const s16 lbl_1_rodata_4C8[4] = { 0x28, 0x38, 0x48, 0x58 };

void fn_1_19C4(s16 mode, s16 frameNo)
{
    Vec spawn;
    Vec zero;
    Vec tmp;
    Vec pos;
    Vec rot;
    Vec *tmpP;
    Vec *posP;
    Vec *rotP;
    M519PLAYER *player;
    OMCAMERAVIEW *view;
    s16 camBit;
    s32 i;

    switch (frameNo) {
        case 0x3C:
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreate(2, 0, 0x1E);
            HuAudFadeOut(0x1E);
            break;
        case 0x5A:
            for (i = 0; i < 4; i++) {
                fn_1_F7F0(lbl_1_bss_20[i]);
            }
            fn_1_2900(lbl_1_bss_178);
            spawn.x = 0.0f;
            spawn.y = -5000.0f;
            spawn.z = 0.0f;
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_F8[i];
                fn_1_A628(lbl_1_bss_E8[player->partner]);
                fn_1_35B0(player);
                tmp = spawn;
                tmpP = &tmp;
                fn_1_3138(player, tmpP);
                player->unk4C = 0;
            }
            for (i = 0; i < 4; i++) {
                camBit = lbl_1_rodata_10[i];
                player = lbl_1_bss_F8[i];
                switch (i) {
                    case 0:
                        Hu3DCameraPerspectiveSet(camBit, 50.0f, 10.0f, 24000.0f, 1.2f);
                        Hu3DCameraViewportSet(camBit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
                        Hu3DCameraScissorSet(camBit, 0, 0, 0x280, 0x1E0);
                        view = &lbl_1_bss_108[player->playerNo];
                        view->center.x = 0.0 * sin(0.0);
                        view->center.z = 0.0 * cos(0.0);
                        view->center.y = 150.0f;
                        view->zoom = 600.0f;
                        view->rot.y = 0.0f;
                        view->rot.x = -15.0f;
                        view->rot.z = 0.0f;
                        omCameraViewMoveMulti(lbl_1_rodata_10[0], view, 1, 1);
                        break;
                    case 1:
                    case 2:
                    case 3:
                        break;
                }
            }
            Hu3DCameraKill(0xE);
            lbl_1_bss_17C->work[0] = 1;
            for (i = 0; i < 3; i++) {
                espDispOff(lbl_1_bss_18[i]);
            }
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_F8[i];
                spawn.x = lbl_1_rodata_4B8[i];
                spawn.y = 0.0f;
                spawn.z = 0.0f;
                pos = spawn;
                posP = &pos;
                fn_1_A44C(lbl_1_bss_E8[player->partner], posP);
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                rot = zero;
                rotP = &rot;
                fn_1_A4EC(lbl_1_bss_E8[player->partner], rotP);
                CharModelVoicePanSet(lbl_1_bss_E8[player->partner]->charNo, lbl_1_rodata_4C8[i]);
            }
            break;
        case 0x78:
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreate(1, 0, 0x1E);
            player = lbl_1_bss_F8[0];
            view = &lbl_1_bss_108[player->playerNo];
            view->center.x = 0.0 * sin(0.0);
            view->center.z = 0.0 * cos(0.0);
            view->center.y = 150.0f;
            view->zoom = 1500.0f;
            view->rot.y = 0.0f;
            view->rot.x = -15.0f;
            view->rot.z = 0.0f;
            omCameraViewMoveMulti(lbl_1_rodata_10[0], view, 0x190, 2);
            break;
        case 0xB4:
            MgSeqModeNext();
            break;
    }
}

void fn_1_1FC0(s16 mode, s16 frameNo)
{
    s32 i;
    M519PLAYER *player;

    switch (frameNo) {
        case 0:
            if ((lbl_1_bss_0 == 0 && lbl_1_bss_4 == 0) || (lbl_1_bss_0 != 0 && lbl_1_bss_4 != 0)) {
                CharLoseVoicePlay(lbl_1_bss_E8[lbl_1_bss_F8[0]->partner]->charNo, lbl_1_bss_E8[lbl_1_bss_F8[1]->partner]->charNo,
                    lbl_1_bss_E8[lbl_1_bss_F8[2]->partner]->charNo, lbl_1_bss_E8[lbl_1_bss_F8[3]->partner]->charNo);
                for (i = 0; i < 4; i++) {
                    player = lbl_1_bss_F8[i];
                    fn_1_A770(lbl_1_bss_E8[player->partner]);
                }
            } else if (lbl_1_bss_0 != 0) {
                for (i = 0; i < 4; i++) {
                    player = lbl_1_bss_F8[i];
                    if (i == 0) {
                        fn_1_A770(lbl_1_bss_E8[player->partner]);
                    } else {
                        fn_1_A6B8(lbl_1_bss_E8[player->partner]);
                    }
                }
            } else if (lbl_1_bss_4 != 0) {
                for (i = 0; i < 4; i++) {
                    player = lbl_1_bss_F8[i];
                    if (i == 0) {
                        fn_1_A6B8(lbl_1_bss_E8[player->partner]);
                    } else {
                        fn_1_A770(lbl_1_bss_E8[player->partner]);
                    }
                }
            }
            fn_1_27FC(lbl_1_bss_178);
            break;
        case 0xB3:
            HuAudFXStop(lbl_1_bss_10);
            break;
    }
}

void fn_1_2270(void)
{
    omOvlReturnEx(0, 1);
}

static const s32 lbl_1_rodata_508[3][7] = {
    { 0x4D0000, 0x4D0003, 0x4D0001, 0x4D0002, 0x4D0004, 0x4D0005, 0x4D0006 },
    { 0x4D0000, 0x4D000D, 0x4D0001, 0x4D0002, -1, -1, -1 },
    { 0x4D0000, 0x4D0017, 0x4D0001, 0x4D0002, 0x4D0018, 0x4D0019, -1 },
};
static const u8 lbl_1_rodata_55C[3][4] = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0x64, 0x6E, 0x78, 0 },
};
static const M519DECORDEF lbl_1_rodata_568[3][12] = {
    {
        { 0, { 800.0f, 0.0f, -800.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { 800.0f, 0.0f, 800.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -800.0f, 0.0f, -800.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -800.0f, 0.0f, 800.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { -1500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 1500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { -600.0f, 0.0f, -1500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { -600.0f, 0.0f, 1500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 600.0f, 0.0f, -1500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 600.0f, 0.0f, 1500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    },
    {
        { 0, { 0.0f, 0.0f, 1000.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { 600.0f, 0.0f, -1000.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -600.0f, 0.0f, -1000.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { -600.0f, 0.0f, 500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { -850.0f, 0.0f, 500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { -1100.0f, 0.0f, 500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 600.0f, 0.0f, 500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 850.0f, 0.0f, 500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 1100.0f, 0.0f, 500.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 0.0f, 0.0f, -1000.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    },
    {
        { 1, { -450.0f, 0.0f, -450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { -450.0f, 0.0f, 450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 450.0f, 0.0f, -450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 1, { 450.0f, 0.0f, 450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -1350.0f, 0.0f, -450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -1350.0f, 0.0f, 450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { 1350.0f, 0.0f, -450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { 1350.0f, 0.0f, 450.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -450.0f, 0.0f, -1350.0f }, { 0.0f, 0.0f, 0.0f } },
        { 0, { -450.0f, 0.0f, 1350.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 450.0f, 0.0f, -1350.0f }, { 0.0f, 0.0f, 0.0f } },
        { 2, { 450.0f, 0.0f, 1350.0f }, { 0.0f, 0.0f, 0.0f } },
    },
};

M519DECOR *fn_1_C058(s16 type);
void fn_1_C288(M519DECOR *decor, Vec *pos);
void fn_1_C328(M519DECOR *decor, Vec *rot);
void fn_1_C3C8(M519DECOR *decor);
void fn_1_C544(M519DECOR *decor);
void fn_1_C788(M519DECOR *decor, s32 arg);
void fn_1_CBEC(M519DECOR *decor);

M519STAGE *fn_1_2298(void)
{
    M519STAGE *stage;
    Vec pos;
    Vec rot;
    s32 i;
    s16 type;
    Vec *posP;
    Vec *rotP;

    stage = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519STAGE), HU_MEMNUM_OVL);
    stage->state = 0;
    stage->prevState = 0;
    for (i = 0; i < 7; i++) {
        if (lbl_1_rodata_508[lbl_1_bss_30][i] != -1) {
            stage->model[i] = Hu3DModelCreateData(lbl_1_rodata_508[lbl_1_bss_30][i]);
            Hu3DModelAttrSet(stage->model[i], 0x4000);
        } else {
            stage->model[i] = -1;
        }
    }
    Hu3DModelCameraSet(stage->model[2], 1);
    Hu3DModelCameraSet(stage->model[3], 1);
    Hu3DModelAttrSet(stage->model[1], 0x40000001);
    if (stage->model[4] != -1) {
        Hu3DModelAttrSet(stage->model[4], 0x40000001);
    }
    if (stage->model[5] != -1) {
        Hu3DModelAttrSet(stage->model[5], 0x40000001);
    }
    if (stage->model[6] != -1) {
        Hu3DModelAttrSet(stage->model[6], 0x40000001);
    }
    Hu3DModelLayerSet(stage->model[0], 1);
    Hu3DModelLayerSet(stage->model[1], 0);
    Hu3DModelLayerSet(stage->model[2], 1);
    Hu3DModelLayerSet(stage->model[3], 2);
    if (stage->model[4] != -1) {
        Hu3DModelLayerSet(stage->model[4], 0);
    }
    if (stage->model[5] != -1) {
        Hu3DModelLayerSet(stage->model[5], 0);
    }
    if (stage->model[6] != -1) {
        Hu3DModelLayerSet(stage->model[6], 0);
    }
    Hu3DBGColorSet(lbl_1_rodata_55C[lbl_1_bss_30][0], lbl_1_rodata_55C[lbl_1_bss_30][1], lbl_1_rodata_55C[lbl_1_bss_30][2]);
    stage->process = HuPrcChildCreate(fn_1_2654, 0x1000, 0x1000, 0, HuPrcCurrentGet());
    stage->process->property = stage;
    for (i = 0; i < 12; i++) {
        type = lbl_1_rodata_568[lbl_1_bss_30][i].type;
        if (type != 2) {
            stage->decor[i] = fn_1_C058(type);
            pos = lbl_1_rodata_568[lbl_1_bss_30][i].pos;
            posP = &pos;
            fn_1_C288(stage->decor[i], posP);
            rot = lbl_1_rodata_568[lbl_1_bss_30][i].rot;
            rotP = &rot;
            fn_1_C328(stage->decor[i], rotP);
            fn_1_C3C8(stage->decor[i]);
        } else {
            stage->decor[i] = NULL;
        }
    }
    return stage;
}

void fn_1_2654(void)
{
    M519STAGE *stage = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_1C[stage->state](stage);
    }
}

void fn_1_2694(M519STAGE *stage)
{
    stage->state = 0;
}

void fn_1_26A0(M519STAGE *stage)
{
    s32 i;
    s16 state;
    s16 prev;
    s32 n;

    while (1) {
        n = 1;
        for (i = 0; i < n; i++) {
            HuPrcVSleep();
            state = ((M519STAGE *)HuPrcCurrentGet()->property)->state;
            prev = ((M519STAGE *)HuPrcCurrentGet()->property)->prevState;
            ((M519STAGE *)HuPrcCurrentGet()->property)->prevState = state;
            if (state != prev) {
                return;
            }
        }
    }
}

void fn_1_2730(M519STAGE *stage)
{
    Hu3DModelAttrSet(stage->model[2], 1);
    Hu3DModelAttrSet(stage->model[3], 1);
    Hu3DModelAttrSet(stage->model[2], 0x40000002);
    Hu3DModelAttrSet(stage->model[3], 0x40000002);
}

void fn_1_2790(M519STAGE *stage)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (stage->decor[i] != NULL) {
            fn_1_C544(stage->decor[i]);
        }
    }
}

void fn_1_27FC(M519STAGE *stage)
{
    Hu3DModelAttrReset(stage->model[2], 0x40000002);
    Hu3DModelAttrReset(stage->model[2], 1);
    Hu3DMotionStartEndSet(stage->model[2], 0.0f, Hu3DMotionMaxTimeGet(stage->model[2]));
    Hu3DMotionTimeSet(stage->model[2], Hu3DMotionMaxTimeGet(stage->model[2]));
    Hu3DModelAttrSet(stage->model[2], 0x40000004);
    Hu3DModelAttrReset(stage->model[2], 0x40000001);
}

void fn_1_2890(M519STAGE *stage)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (stage->decor[i] != NULL) {
            fn_1_C788(stage->decor[i], 0);
        }
    }
}

void fn_1_2900(M519STAGE *stage)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (stage->decor[i] != NULL) {
            fn_1_C3C8(stage->decor[i]);
            fn_1_CBEC(stage->decor[i]);
        }
    }
}

typedef struct M519PlayerDef_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
} M519PLAYERDEF;

typedef struct M519MotShift_s {
    f32 start;
    f32 end;
    u32 attr;
} M519MOTSHIFT;

static const s32 lbl_1_rodata_958[2][9] = {
        { 0x4D0021, 0x4D0034, 0x4D0037, 0x4D0032, 0x4D0033, 0x4D003F, 0x4D0022, 0x4D0023, 0x4D0040 },
        { 0x4D002B, 0x4D003A, 0x4D0041, 0x4D0031, 0x4D0042, 0x4D0043, 0x4D0044, -1, -1 },
};
static const s32 lbl_1_rodata_9A0[2][7] = {
        { 0x4D0024, 0x4D0025, 0x4D0026, 0x4D0028, 0x4D0027, 0x4D0029, 0x4D002A },
        { 0x4D002C, 0x4D002D, 0x4D002E, 0x4D002D, 0x4D002E, 0x4D002F, 0x4D002F },
};
static const M519PLAYERDEF lbl_1_rodata_9D8[2] = {
    { 0.17857143f, 0.029761905f, 140.0f, 0x50 },
    { 0.5952381f, 0.05952381f, 80.0f, 0x28 },
};
static const M519MOTSHIFT lbl_1_rodata_9F8[2][7] = {
    {
        { 0.0f, 16.0f, 0x40000001 },
        { 0.0f, 16.0f, 0x40000001 },
        { 0.0f, 16.0f, 0x40000001 },
        { 0.0f, 16.0f, 0x40000001 },
        { 0.0f, 16.0f, 0x40000001 },
        { 0.0f, 16.0f, 0 },
        { 0.0f, 0.0f, 0 },
    },
    {
        { 0.0f, 16.0f, 0x40000001 },
        { 0.0f, 16.0f, 0 },
        { 0.0f, 16.0f, 0 },
        { 0.0f, 16.0f, 0 },
        { 0.0f, 16.0f, 0 },
        { 0.0f, 16.0f, 0 },
        { 0.0f, 16.0f, 0 },
    },
};

M519PART *fn_1_CC44(void);
void fn_1_CCF4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_CDF4(M519PART *part);
void fn_1_2F54(void);
static void fn_1_2FA0(M519PLAYER *player, s16 motNo, f32 speed);

M519PLAYER *fn_1_297C(s16 type, s16 playerNo)
{
    M519PLAYER *player;
    s32 i;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519PLAYER), HU_MEMNUM_OVL);
    player->type = type;
    player->unk3C = -1;
    player->partner = 0;
    player->playerNo = playerNo;
    player->unk2E = 0;
    player->unk3A = 0;
    player->unk50 = 0.0f;
    player->unk54 = 0.0f;
    player->unk58 = 0.0f;
    player->unk5C = 0.0f;
    player->unk64 = lbl_1_rodata_9D8[type].unk0;
    player->unk60 = lbl_1_rodata_9D8[type].unk4;
    player->motNo = 1;
    player->prevMotNo = 0;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->unk36 = 0;
    player->unk38 = 0;
    player->unk44 = 0;
    player->unk48 = 0;
    player->unk4C = 1;
    player->unk74 = 0.0f;
    player->unk70 = lbl_1_rodata_9D8[type].unk8;
    player->unk34 = lbl_1_rodata_9D8[type].unkC;
    player->unk30 = player->unk34;
    player->unk32 = player->unk34;
    player->part[0] = NULL;
    player->part[1] = NULL;
    player->unk68 = 0.0f;
    player->unk6C = 0.0f;
    player->unkD4 = 0;
    player->unkEE = 0;
    player->unk3E = 0;
    player->unkE6 = 0;
    player->unkC4 = 0;
    player->unkF0 = -1;
    player->unkC0 = 0;
    player->state = 0;
    player->prevState = 0;
    for (i = 0; i < 9; i++) {
        if (lbl_1_rodata_958[type][i] != -1) {
            player->model[i] = Hu3DModelCreateData(lbl_1_rodata_958[type][i]);
            Hu3DModelAttrSet(player->model[i], 0x4000);
        } else {
            player->model[i] = -1;
        }
    }
    switch (type) {
        case 0:
            Hu3DModelAttrSet(player->model[6], 2);
            Hu3DModelAttrSet(player->model[6], 0x40000002);
            Hu3DModelAttrSet(player->model[7], 0x40000002);
            Hu3DModelAttrSet(player->model[8], 0x40000002);
            Hu3DModelAttrSet(player->model[0], 2);
            Hu3DModelAttrSet(player->model[1], 1);
            Hu3DModelAttrSet(player->model[2], 1);
            Hu3DModelAttrSet(player->model[3], 1);
            Hu3DModelAttrSet(player->model[4], 1);
            Hu3DModelAttrSet(player->model[7], 1);
            Hu3DModelAttrSet(player->model[8], 1);
            Hu3DModelLayerSet(player->model[0], 2);
            Hu3DModelLayerSet(player->model[1], 2);
            Hu3DModelLayerSet(player->model[2], 2);
            Hu3DModelLayerSet(player->model[3], 2);
            Hu3DModelLayerSet(player->model[4], 2);
            Hu3DModelLayerSet(player->model[5], 2);
            Hu3DModelLayerSet(player->model[6], 2);
            Hu3DModelLayerSet(player->model[7], 2);
            Hu3DModelLayerSet(player->model[8], 2);
            break;
        case 1:
            Hu3DModelAttrSet(player->model[2], 0x40000001);
            Hu3DModelAttrSet(player->model[0], 2);
            Hu3DModelAttrSet(player->model[3], 0x400000);
            Hu3DModelAttrSet(player->model[1], 1);
            Hu3DModelAttrSet(player->model[4], 0x40000002);
            Hu3DModelAttrSet(player->model[4], 1);
            Hu3DModelAttrSet(player->model[5], 1);
            Hu3DModelAttrSet(player->model[6], 1);
            Hu3DModelLayerSet(player->model[0], 2);
            Hu3DModelLayerSet(player->model[1], 2);
            Hu3DModelLayerSet(player->model[2], 2);
            Hu3DModelLayerSet(player->model[4], 2);
            Hu3DModelLayerSet(player->model[5], 2);
            Hu3DModelLayerSet(player->model[6], 2);
            Hu3DModelLayerSet(player->model[3], 7);
            Hu3DModelCameraSet(player->model[3], lbl_1_rodata_10[playerNo]);
            break;
    }
    for (i = 0; i < 7; i++) {
        player->motion[i] = Hu3DJointMotionData(player->model[0], lbl_1_rodata_9A0[type][i]);
    }
    fn_1_2FA0(player, 0, 1.0f);
    switch (type) {
        case 0:
            break;
        case 1:
            player->part[0] = fn_1_CC44();
            fn_1_CDF4(player->part[0]);
            player->part[1] = fn_1_CC44();
            fn_1_CDF4(player->part[1]);
            break;
    }
    player->process = HuPrcChildCreate(fn_1_2F54, 0x800, 0x2800, 0, HuPrcCurrentGet());
    player->process->property = player;
    return player;
}


void fn_1_2F54(void)
{
    M519PLAYER *player = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_20[player->type][player->state](player);
    }
}

static void fn_1_2FA0(M519PLAYER *player, s16 motNo, f32 speed)
{
    if (player->prevMotNo != player->motNo) {
        Hu3DMotionShiftSet(player->model[0], player->motion[motNo], lbl_1_rodata_9F8[player->type][motNo].start,
            lbl_1_rodata_9F8[player->type][motNo].end, lbl_1_rodata_9F8[player->type][motNo].attr);
        player->prevMotNo = player->motNo;
        player->unkF8 = 0.0f;
    }
    player->motNo = motNo;
    Hu3DMotionSpeedSet(player->model[0], speed);
}

void fn_1_3098(M519PLAYER *player)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (player->model[i] != -1) {
            Hu3DModelTPLvlSet(player->model[i], 0.0f);
            Hu3DModelAttrSet(player->model[i], 0x40000002);
            Hu3DModelAttrSet(player->model[i], 1);
        }
    }
}

void fn_1_3138(M519PLAYER *player, Vec *pos)
{
    s32 i;

    player->prevPos = player->pos;
    player->pos = *pos;
    for (i = 0; i < 9; i++) {
        if (player->model[i] != -1) {
            Hu3DModelPosSet(player->model[i], pos->x, pos->y, pos->z);
        }
    }
    switch (player->type) {
        case 0:
            Hu3DModelPosSet(player->model[5], pos->x, 8.0f + pos->y, pos->z);
            break;
        case 1:
            Hu3DModelPosSet(player->model[2], pos->x, 8.0f + pos->y, pos->z);
            Hu3DModelPosSet(player->model[3], pos->x, 180.0f + pos->y, pos->z);
            break;
    }
}

void fn_1_3274(Vec *out, M519PLAYER *player)
{
    *out = player->pos;
}

void fn_1_3290(M519PLAYER *player, Vec *rot)
{
    f32 angle;
    f64 absAngle;
    f32 *mtx;
    s32 i;

    player->prevRot = player->rot;
    player->rot = *rot;
    for (i = 0; i < 9; i++) {
        if ((player->type != 1 || i != 2) && (player->type != 0 || i != 5) && player->model[i] != -1) {
            mtx = Hu3DData[player->model[i]].mtx[0];
            PSMTXIdentity((f32(*)[4])mtx);
            PSMTXRotRad((f32(*)[4])mtx, 'z', 0.017453292f * rot->z);
            Hu3DModelRotSet(player->model[i], rot->x, rot->y, 0.0f);
        }
    }
    switch (player->type) {
        case 0:
            break;
        case 1:
            mtx = Hu3DData[player->model[3]].mtx[0];
            PSMTXIdentity((f32(*)[4])mtx);
            if (fmod(player->rot.y - player->unk74, 360.0) < 0.0f) {
                absAngle = -fmod(player->rot.y - player->unk74, 360.0);
            } else {
                absAngle = fmod(player->rot.y - player->unk74, 360.0);
            }
            angle = absAngle;
            if (angle > 180.0f) {
                angle = 180.0f - (angle - 180.0f);
            }
            Hu3DModelRotSet(player->model[3], -45.0f + 0.5f * angle, player->unk74, 0.0f);
            break;
    }
}

void fn_1_34FC(Vec *out, M519PLAYER *player)
{
    *out = player->rot;
}

void fn_1_3518(M519PLAYER *player, M519INFO *info)
{
    Hu3DModelHookSet(player->model[0], lbl_1_data_14[player->type], info->model[1]);
    player->partner = info->playerNo;
    info->partner = player->playerNo;
}

void fn_1_3580(M519PLAYER *player)
{
    Hu3DModelHookReset(player->model[0]);
}

void fn_1_35B0(M519PLAYER *player)
{
    player->state = 0;
}

void fn_1_95B0(M519PLAYER *player);
void fn_1_9700(M519PLAYER *player);
void fn_1_8450(M519PLAYER *player);

void fn_1_35BC(M519PLAYER *player)
{
    s32 i;
    s16 state;
    s16 prev;
    s32 n;

    while (1) {
        fn_1_95B0(player);
        fn_1_9700(player);
        fn_1_8450(player);
        n = 1;
        for (i = 0; i < n; i++) {
            HuPrcVSleep();
            state = ((M519PLAYER *)HuPrcCurrentGet()->property)->state;
            prev = ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState;
            ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState = state;
            if (state != prev) {
                return;
            }
        }
    }
}

void fn_1_3658(M519PLAYER *player)
{
    player->state = 1;
}

void fn_1_4D40(M519PLAYER *player);
void fn_1_4E18(M519PLAYER *player);
void fn_1_817C(M519PLAYER *player);
void fn_1_FD7C(s16 arg0, s16 arg1, s16 arg2);
void fn_1_82E4(M519PLAYER *player);

// VARS OK: float locals only permuted (f22/f25, f23/f26) and the inlined sqrt result goes via a stack temp in ours; same variables
// type 0 character, state 1: movement
void fn_1_3664(M519PLAYER *player)
{
    f32 dz;
    f32 x;
    f32 prevYaw;
    f32 ang;
    f32 len;
    f32 dx;
    s32 started = 0;
    f32 turnStep = 0.2f;
    f32 fwdStep = 0.2f;
    f32 turn;
    f32 fwd;
    f32 y;
    s32 i;
    s16 state;
    s16 prev;
    s32 n;

    while (1) {
        player->stickX = 0;
        player->stickY = 0;
        player->trigL = 0;
        player->trigR = 0;
        player->btn = 0;
        player->btnDown = 0;
        if (player->unk30 > 0) {
            if (player->unk44 != 0) {
                if (lbl_1_bss_E8[player->partner]->type != 0) {
                    fn_1_4E18(player);
                } else {
                    fn_1_4D40(player);
                }
            }
        } else if (started == 0) {
            HuAudFXPlayPan(lbl_1_rodata_164[lbl_1_bss_E8[player->partner]->charNo], lbl_1_rodata_1C[player->type]);
            HuAudFXPlay(0x71E);
            Hu3DModelAttrReset(player->model[8], 1);
            Hu3DModelAttrReset(player->model[8], 0x40000002);
            Hu3DModelAttrSet(player->model[8], 0x40000001);
            Hu3DMotionTimeSet(player->model[8], 0.0f);
            fn_1_FD7C(player->partner, 2, 0x3C);
            started = 1;
        } else if (player->unk50 <= 0.0f) {
            fn_1_817C(player);
            return;
        }
        if (player->trigR >= 0x96 || player->trigL >= 0x96) {
            if (player->unk48 == 0) {
                player->unk48 = 1;
                player->unk50 = 0.0f;
                player->unk54 = 0.0f;
            }
            fwd = player->unk50;
            x = (f32)player->stickX * -player->unk64;
            y = (f32)player->stickY * player->unk64;
            ang = 180.0 * (atan2(x, y) / M_PI);
            len = sqrtf(x * x + y * y);
            fwd = len;
            dx = fwd * sin(M_PI * (ang + player->rot.y) / 180.0);
            dz = fwd * cos(M_PI * (ang + player->rot.y) / 180.0);
            player->unk50 = fwd;
            turn = 0.0f;
            if (y > 0.0f && M519_ABS(y) > M519_ABS(x)) {
                fn_1_2FA0(player, 1, 1.0f + M519_ABS(0.5f * y));
            } else if (y < 0.0f && M519_ABS(y) > M519_ABS(x)) {
                fn_1_2FA0(player, 2, 1.0f + M519_ABS(0.5f * y));
            } else if (x < 0.0f) {
                fn_1_2FA0(player, 3, 1.0f + M519_ABS(0.5f * x));
            } else if (x > 0.0f) {
                fn_1_2FA0(player, 4, 1.0f + M519_ABS(0.5f * x));
            } else {
                fn_1_2FA0(player, 0, 1.0f);
            }
            if (y != 0.0f && M519_ABS(y) > M519_ABS(x)) {
                if (player->unkF8 >= 0.0f && player->unkF8 < M519_ABS(0.5f * y)) {
                    HuAudFXPlayPan(0x70B, lbl_1_rodata_18[player->type]);
                }
                player->unkF8 = player->unkF8 + (1.0f + M519_ABS(0.5f * y));
            } else if (x != 0.0f) {
                if (player->unkF8 >= 0.0f && player->unkF8 < M519_ABS(0.5f * x)) {
                    HuAudFXPlayPan(0x70B, lbl_1_rodata_18[player->type]);
                }
                player->unkF8 = player->unkF8 + (1.0f + M519_ABS(0.5f * x));
            }
            if (player->unkF8 >= 80.0f) {
                player->unkF8 = 0.0f;
            }
        } else {
            if (player->unk48 != 0) {
                player->unk48 = 0;
                player->unk50 = 0.0f;
            }
            turn = player->unk54;
            fwd = player->unk50;
            player->unk5C = (f32)player->stickX * -player->unk60;
            player->unk58 = (f32)player->stickY * player->unk64;
            if (turn < player->unk5C) {
                turn += turnStep;
                if (turn > player->unk5C) {
                    turn = player->unk5C;
                }
            }
            if (turn > player->unk5C) {
                turn -= turnStep;
                if (turn < player->unk5C) {
                    turn = player->unk5C;
                }
            }
            if (fwd < player->unk58) {
                fwd += fwdStep;
                if (fwd > player->unk58) {
                    fwd = player->unk58;
                }
            }
            if (fwd > player->unk58) {
                fwd -= fwdStep;
                if (fwd < player->unk58) {
                    fwd = player->unk58;
                }
            }
            dx = fwd * sin(M_PI * player->rot.y / 180.0);
            dz = fwd * cos(M_PI * player->rot.y / 180.0);
            player->unk54 = turn;
            player->unk50 = fwd;
            if (fwd > 0.0f) {
                fn_1_2FA0(player, 1, 1.0f + M519_ABS(0.5f * fwd));
            } else if (fwd < 0.0f) {
                fn_1_2FA0(player, 2, 1.0f + M519_ABS(0.5f * fwd));
            } else if (turn != 0.0f) {
                fn_1_2FA0(player, 1, 1.0f + M519_ABS(0.5f * turn));
            } else {
                fn_1_2FA0(player, 0, 1.0f);
            }
            if (fwd != 0.0f) {
                if ((player->unkF8 >= 0.0f && player->unkF8 < M519_ABS(0.5f * fwd))
                    || (player->unkF8 >= 39.0f && player->unkF8 < 39.0f + M519_ABS(0.5f * fwd))) {
                    HuAudFXPlayPan(0x70A, lbl_1_rodata_18[player->type]);
                }
                player->unkF8 = player->unkF8 + (1.0f + M519_ABS(0.5f * fwd));
            }
            if (turn != 0.0f) {
                if ((player->unkF8 >= 0.0f && player->unkF8 < M519_ABS(0.5f * turn))
                    || (player->unkF8 >= 39.0f && player->unkF8 < 39.0f + M519_ABS(0.5f * turn))) {
                    HuAudFXPlayPan(0x70A, lbl_1_rodata_18[player->type]);
                }
                player->unkF8 = player->unkF8 + (1.0f + M519_ABS(0.5f * turn));
            }
            if (player->unkF8 >= 80.0f) {
                player->unkF8 = 0.0f;
            }
        }
        player->pos.x = player->pos.x + dx;
        player->pos.z = player->pos.z + dz;
        prevYaw = player->rot.y;
        player->rot.y = prevYaw + turn;
        fn_1_82E4(player);
        fn_1_95B0(player);
        fn_1_9700(player);
        fn_1_8450(player);
        fn_1_8E40(player);
        n = 1;
        for (i = 0; i < n; i++) {
            HuPrcVSleep();
            state = ((M519PLAYER *)HuPrcCurrentGet()->property)->state;
            prev = ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState;
            ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState = state;
            if (state != prev) {
                return;
            }
        }
    }
}

void fn_1_4D40(M519PLAYER *player)
{
    s16 padNo;

    padNo = lbl_1_bss_E8[player->partner]->padNo;
    player->stickX = HuPadStkX[padNo];
    player->stickY = HuPadStkY[padNo];
    player->trigL = HuPadTrigL[padNo];
    player->trigR = HuPadTrigR[padNo];
    player->btn = HuPadBtn[padNo];
    player->btnDown = HuPadBtnDown[padNo];
}

static const s32 lbl_1_rodata_AE0[4] = { 180, 170, 150, 160 };
static const f32 lbl_1_rodata_AF0[4] = { 15.0f, 16.0f, 17.0f, 18.0f };
static const s16 lbl_1_rodata_B00[4] = { 30, 25, 20, 20 };
static const s32 lbl_1_rodata_B08[4] = { 640, 660, 680, 700 };
static const s32 lbl_1_rodata_B18[4] = { 1300, 1200, 1100, 1000 };
static const s16 lbl_1_rodata_B28[4] = { 35, 25, 20, 15 };
static const s32 lbl_1_rodata_B30[4] = { 600, 610, 620, 630 };
static const s16 lbl_1_rodata_B40[4] = { 6, 4, 2, 0 };
static const f32 lbl_1_rodata_B48[4] = { 35.0f, 34.0f, 33.0f, 32.0f };

// CPU AI: picks a target, then writes stickX/stickY and button presses
void fn_1_4E18(M519PLAYER *player)
{
    f32 speed, myZ, myX;
    f32 dx, dz, ang, sy, dist, turn, minDist, sum, minAng;
    s16 dif, best, count;
    s32 near;
    s32 i;
    M519PLAYER *other;

    dif = lbl_1_bss_E8[player->partner]->dif;
    myX = player->pos.x;
    myZ = player->pos.z;
    speed = player->unk70;
#ifdef TARGET_PC /* not chosen yet at first */
    other = (player->aiTargetNo >= 0 && player->aiTargetNo < 4) ? lbl_1_bss_F8[player->aiTargetNo] : NULL;
#else
    other = lbl_1_bss_F8[player->aiTargetNo];
#endif
    switch (player->unkEE) {
        case 0:
            if (player->unkD4 == 0) {
                dist = frandmod(2390.0f - player->unk70);
                ang = (s32)frand() % 360;
                player->aiTarget.x = dist * sin(M_PI * ang / 180.0);
                player->aiTarget.z = dist * cos(M_PI * ang / 180.0);
                player->aiTarget.y = 0.0f;
                player->unkE8 = 0;
                player->unkEC = (s32)frand() % 20 + 50;
                player->unkD4 = 1;
            }
            dx = player->aiTarget.x - player->pos.x;
            dz = player->aiTarget.z - player->pos.z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < 300.0f || player->unkE8++ > lbl_1_rodata_AE0[dif]) {
                player->unkEC = 0;
                player->unkEE = 1;
                player->unkE8 = 0;
                player->unkD4 = 0;
                player->aiTargetNo = (s16)frandmod(3) + 1;
            } else {
                player->btnDown |= 0x100;
            }
            break;
        case 1:
            best = 0;
            minDist = 4780.0f;
            minAng = 360.0f;
            near = 0;
            count = 0;
            sum = 0.0f;
            if (player->unkE8 > 0) {
                player->unkE8--;
            }
            for (i = 0; i < 3; i++) {
                other = lbl_1_bss_F8[i + 1];
                if (fn_1_A1D4(other) == 0) {
                    count++;
                    dx = other->pos.x - player->pos.x;
                    dz = other->pos.z - player->pos.z;
                    dist = sqrtf(dx * dx + dz * dz);
                    sum += dist;
                    ang = 180.0 + 180.0 * (atan2(player->pos.x - other->pos.x, player->pos.z - other->pos.z) / M_PI) - player->rot.y;
                    if (ang < 0.0f) {
                        ang = 360.0f + ang;
                    }
                    if (ang >= 360.0f) {
                        ang -= 360.0f;
                    }
                    if (ang >= 180.0f) {
                        ang -= 360.0f;
                    }
                    ang = -ang;
                    if (minAng > M519_ABS(ang)) {
                        minAng = M519_ABS(ang);
                        if (dist < 2000.0f) {
                            best = i + 1;
                        }
                    }
                    if (minDist > dist) {
                        minDist = dist;
                    }
                    if (M519_ABS(ang) < lbl_1_rodata_AF0[dif]) {
                        near = 1;
                    }
                }
            }
            if (count != 0) {
                if (player->unkE8 == 0) {
                    if (best > 0) {
                        player->aiTargetNo = best;
                    }
                    if (fn_1_A1D4(lbl_1_bss_F8[player->aiTargetNo]) == 0) {
                        player->unkE8 = lbl_1_rodata_B00[dif];
                    } else {
                        player->aiTargetNo = (s16)frandmod(3) + 1;
                    }
                }
                other = lbl_1_bss_F8[player->aiTargetNo];
                player->aiTarget = other->pos;
                dx = player->aiTarget.x - player->pos.x;
                dz = player->aiTarget.z - player->pos.z;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist > 500.0f) {
                    player->unkEC = -(s16)(0.015 * dist);
                }
                if (dist < 2000.0f) {
                    player->unkEC = 0;
                } else {
                    player->unkEC = (s16)(s32)(0.015 * dist);
                }
                switch (player->unk3E) {
                    case 0:
                        if (near != 0) {
                            player->btnDown |= 0x100;
                            player->unkEA = 0;
                            if (minDist < lbl_1_rodata_B08[dif]) {
                                player->unk3E = 2;
                            }
                        } else if (player->unkEA++ > lbl_1_rodata_B28[dif]) {
                            if (sum / count > lbl_1_rodata_B18[dif]) {
                                player->unk3E = 1;
                            } else {
                                player->unk3E = 3;
                            }
                        }
                        break;
                    case 1:
                        if (near != 0 && player->unk36 > 0x5A) {
                            player->unk3E = 0;
                        } else {
                            player->btn |= 0x100;
                        }
                        break;
                    case 2:
                        player->btnDown |= 0x200;
                        if (minDist > lbl_1_rodata_B30[dif]) {
                            player->unk3E = 0;
                        }
                        break;
                    case 3:
                        if (player->unk38 > 0x5A) {
                            player->unk3E = 0;
                        } else {
                            player->btn |= 0x200;
                        }
                        break;
                }
            }
            break;
        case 2:
            break;
    }
    if (player->unkE6 > 0) {
        player->unkE6--;
        player->btnDown &= ~0x100;
    } else if (player->btnDown & 0x100) {
        player->unkE6 = lbl_1_rodata_B40[dif] + 8;
    }
    turn = 0.0f;
    if (player->aiTarget.x != player->pos.x || player->aiTarget.z != player->pos.z) {
        turn = 180.0 + 180.0 * (atan2(player->pos.x - player->aiTarget.x, player->pos.z - player->aiTarget.z) / M_PI) - player->rot.y;
        if (turn < 0.0f) {
            turn = 360.0f + turn;
        }
        if (turn >= 360.0f) {
            turn -= 360.0f;
        }
        if (turn >= 180.0f) {
            turn -= 360.0f;
        }
        turn = -turn;
    }
    ang = turn;
    ang = ((ang > 60.0f) ? 60.0f : ang);
    ang = ((ang < -60.0f) ? -60.0f : ang);
    dx = ang * (f32)(s16)(68.0f / lbl_1_rodata_B48[dif]);
    sy = player->unkEC;
    dist = sqrt(dx * dx + sy * sy);
    ang = 180.0 * (atan2(dx, sy) / M_PI);
    dx = dist * sin(M_PI * ang / 180.0);
    sy = dist * cos(M_PI * ang / 180.0);
    player->stickX = dx;
    player->stickY = sy;
}

// type 1 character, state 1: movement
void fn_1_5EDC(M519PLAYER *player)
{
    s32 started = 0;
    f32 turnStep = 0.18f;
    f32 speedStep = 0.36f;
    s16 padNo;
    s16 playerNo;
    f32 turnSpd;
    f32 spd;
    f32 dx;
    f32 dz;
    s32 i;
    s16 state;
    s16 prev;
    s32 n;

    padNo = lbl_1_bss_E8[player->partner]->padNo;
    playerNo = lbl_1_bss_E8[player->partner]->playerNo;
    while (1) {
        turnSpd = player->unk54;
        spd = player->unk50;
        player->stickX = 0;
        player->stickY = 0;
        player->trigL = 0;
        player->trigR = 0;
        player->btn = 0;
        player->btnDown = 0;
        if (player->unk30 > 0) {
            if (player->unk44 != 0) {
                if (lbl_1_bss_E8[player->partner]->type != 0) {
                    fn_1_69BC(player);
                } else {
                    fn_1_68E4(player);
                }
            }
        } else if (started == 0) {
            HuAudFXPlay(lbl_1_rodata_164[lbl_1_bss_E8[player->partner]->charNo]);
            HuAudFXPlay(0x71F);
            Hu3DModelAttrReset(player->model[4], 1);
            Hu3DModelAttrReset(player->model[4], 0x40000002);
            Hu3DModelAttrSet(player->model[4], 0x40000001);
            Hu3DMotionTimeSet(player->model[4], 0.0f);
            fn_1_FD7C(player->partner, 2, 0x3C);
            started = 1;
        } else if (player->unk50 <= 0.0f) {
            fn_1_817C(player);
            return;
        }
        player->unk5C = (f32)player->stickX * -player->unk60;
        player->unk58 = (f32)player->stickY * player->unk64;
        if (player->btn & 0x200) {
            if (player->unk38++ == 0) {
                if (player->unkF0 != -1) {
                    HuAudFXStop(player->unkF0);
                }
                player->unkF0 = HuAudFXPlay(0x721);
                Hu3DModelAttrReset(player->model[5], 1);
                Hu3DMotionStartEndSet(player->model[5], 0.0f, 60.0f);
                Hu3DMotionTimeSet(player->model[5], 0.0f);
                Hu3DModelAttrSet(player->model[5], 0x40000001);
            } else if (player->unk38 == 0x28) {
                Hu3DMotionStartEndSet(player->model[5], 40.0f, 60.0f);
                Hu3DMotionTimeSet(player->model[5], 0.0f);
                Hu3DModelAttrSet(player->model[5], 0x40000001);
            }
            if (player->unk38 >= 0x28 && player->unk38 % 5 == 0) {
                fn_1_FD7C(player->partner, 1, 3);
            }
        } else if (player->unk38 > 0) {
            Hu3DModelAttrSet(player->model[5], 1);
            if (player->unkF0 != -1) {
                HuAudFXStop(player->unkF0);
                player->unkF0 = -1;
            }
            if (player->unk38 >= 0x5A) {
                HuAudFXPlayPan(0x71D, lbl_1_rodata_18[player->type]);
                Hu3DMotionStartEndSet(player->model[6], 0.0f, 60.0f);
                Hu3DMotionTimeSet(player->model[6], 0.0f);
                Hu3DModelAttrReset(player->model[6], 1);
                player->unk58 = 100.0f * player->unk64;
                spd = 100.0f * player->unk64;
            }
            player->unk38 = 0;
        }
        if (turnSpd < player->unk5C) {
            turnSpd += turnStep;
            if (turnSpd > player->unk5C) {
                turnSpd = player->unk5C;
            }
        }
        if (turnSpd > player->unk5C) {
            turnSpd -= turnStep;
            if (turnSpd < player->unk5C) {
                turnSpd = player->unk5C;
            }
        }
        if (spd < player->unk58) {
            spd += speedStep;
            if (spd > player->unk58) {
                spd = player->unk58;
            }
        }
        if (spd > player->unk58) {
            spd -= speedStep;
            if (spd < player->unk58) {
                spd = player->unk58;
            }
        }
        player->rot.y = player->rot.y + turnSpd;
        player->rot.z = turnSpd * -M519_ABS(0.2f * spd);
        dx = spd * sin(M_PI * player->rot.y / 180.0);
        dz = spd * cos(M_PI * player->rot.y / 180.0);
        player->pos.x = player->pos.x + dx;
        player->pos.z = player->pos.z + dz;
        player->unk54 = turnSpd;
        player->unk50 = spd;
        if (spd > 0.0f) {
            fn_1_2FA0(player, 1, 1.0f);
        } else if (spd < 0.0f) {
            fn_1_2FA0(player, 2, 1.0f);
        } else if (turnSpd != 0.0f) {
            fn_1_2FA0(player, 1, 1.0f);
        } else if (Hu3DMotionEndCheck(player->model[0]) != 0) {
            fn_1_2FA0(player, 0, 1.0f);
        }
        if (M519_ABS(spd) > 16.0f) {
            fn_1_7998(player);
        }
        fn_1_82E4(player);
        fn_1_95B0(player);
        fn_1_9700(player);
        fn_1_8450(player);
        fn_1_8D40(player);
        if (M519_ABS(spd) < 72.0f) {
            fn_1_8E40(player);
        }
        n = 1;
        for (i = 0; i < n; i++) {
            HuPrcVSleep();
            state = ((M519PLAYER *)HuPrcCurrentGet()->property)->state;
            prev = ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState;
            ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState = state;
            if (state != prev) {
                return;
            }
        }
    }
}

// pad input for a human player
void fn_1_68E4(M519PLAYER *player)
{
    s16 padNo;

    padNo = lbl_1_bss_E8[player->partner]->padNo;
    player->stickX = HuPadStkX[padNo];
    player->stickY = HuPadStkY[padNo];
    player->trigL = HuPadTrigL[padNo];
    player->trigR = HuPadTrigR[padNo];
    player->btn = HuPadBtn[padNo];
    player->btnDown = HuPadBtnDown[padNo];
}

static const s16 lbl_1_rodata_B98[4] = { 5, 0, 2, 0 };
static const s32 lbl_1_rodata_BA0[4] = { 2000, 2100, 2200, 2300 };
static const s32 lbl_1_rodata_BB0[4] = { 40, 30, 20, 10 };
static const s32 lbl_1_rodata_BC0[4] = { 180, 170, 150, 160 };
static const s32 lbl_1_rodata_BD0[4] = { 550, 540, 530, 520 };
static const s32 lbl_1_rodata_BE0[4] = { 10, 15, 20, 25 };
static const s16 lbl_1_rodata_BF0[4] = { 4, 3, 2, 0 };

s32 fn_1_FA6C(M519CIRCLE *a, M519CIRCLE *b, s32 arg);
s32 fn_1_F860(M519CIRCLE *a, M519CIRCLE *b, s32 arg);

// CPU AI for the type 1 character
void fn_1_69BC(M519PLAYER *player)
{
    M519CIRCLE me;
    M519CIRCLE goal;
    M519CIRCLE arena;
    f32 dx;
    f32 dz;
    f32 ang;
    f32 sy;
    f32 turn2;
    f32 turn;
    f32 step;
    f32 dist;
    s16 dif;
    M519PLAYER *captain;

    dif = lbl_1_bss_E8[player->partner]->dif;
    captain = lbl_1_bss_F8[0];
    me.x = player->pos.x;
    me.z = player->pos.z;
    me.r = player->unk70;
    switch (player->unkEE) {
        case 0:
            if (player->unkD4 == 0) {
                dist = (s32)frand() % (s32)(2390.0f - 2.0f * player->unk70);
                ang = (s32)frand() % 360;
                player->aiTarget.x = dist * sin(M_PI * ang / 180.0);
                player->aiTarget.z = dist * cos(M_PI * ang / 180.0);
                player->aiTarget.y = 0.0f;
                player->unkE8 = 0;
                player->unkEC = (s32)frand() % 20 + 50;
                player->unkD4 = 1;
            }
            dx = player->aiTarget.x - player->pos.x;
            dz = player->aiTarget.z - player->pos.z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist > 300.0f && dist < lbl_1_rodata_BA0[dif]) {
                player->unkEE = 1;
                player->unkE8 = 0;
                if (player->unkC4 == 0 && (s32)frand() % lbl_1_rodata_BB0[dif] == 0) {
                    player->unkC4 = 1;
                }
            } else if (dist < 250.0f || player->unkE8++ > lbl_1_rodata_BC0[dif]) {
                player->unkD4 = 0;
                player->unkE8 = 0;
            }
            break;
        case 1:
            player->aiTarget.x = captain->pos.x;
            player->aiTarget.z = captain->pos.z;
            player->aiTarget.y = 0.0f;
            dx = player->aiTarget.x - player->pos.x;
            dz = player->aiTarget.z - player->pos.z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < lbl_1_rodata_BD0[dif] || player->unk68 > 0.0f) {
                player->unkEE = 2;
                player->unkD4 = 0;
                player->unkE8 = 0;
            } else {
                ang = 180.0 + 180.0 * (atan2(player->pos.x - player->aiTarget.x, player->pos.z - player->aiTarget.z) / M_PI) - player->rot.y;
                if (ang < 0.0f) {
                    ang = 360.0f + ang;
                }
                if (ang >= 360.0f) {
                    ang -= 360.0f;
                }
                if (ang >= 180.0f) {
                    ang -= 360.0f;
                }
                ang = -ang;
                player->unkEC = 20.0f + dist / 120.0f;
                if (M519_ABS(ang) < lbl_1_rodata_BE0[dif]) {
                    player->btnDown = 0x100;
                }
            }
            break;
        case 2:
            if (player->unkD4 == 0) {
                dist = 2300.0f + (s32)frand() % 1700;
                ang = (s32)frand() % 360;
                arena.x = 0.0f;
                arena.z = 0.0f;
                arena.r = 2390.0f;
                step = 0.0f;
                while (1) {
                    goal.x = dist * sin(M_PI * (ang + step) / 180.0) - player->aiTarget.x;
                    goal.z = dist * cos(M_PI * (ang + step) / 180.0) - player->aiTarget.z;
                    goal.r = player->unk70;
                    if (fn_1_FA6C(&arena, &goal, 0) != 0) {
                        turn2 = 180.0 + 180.0 * (atan2(player->pos.x - goal.x, player->pos.z - goal.z) / M_PI) - player->rot.y;
                        if (turn2 < 0.0f) {
                            turn2 = 360.0f + turn2;
                        }
                        if (turn2 >= 360.0f) {
                            turn2 -= 360.0f;
                        }
                        if (turn2 >= 180.0f) {
                            turn2 -= 360.0f;
                        }
                        turn2 = -turn2;
                        if (M519_ABS(turn2) > 30.0f) {
                            break;
                        }
                    }
                    step += 30.0f;
                    if (step >= 360.0f) {
                        step = 0.0f;
                        dist -= 250.0f;
                    }
                }
                player->aiTarget.x = goal.x;
                player->aiTarget.z = goal.z;
                player->aiTarget.y = 0.0f;
                player->unkD4 = 1;
                player->unkE8 = 0;
                player->unkEC = (s32)frand() % 10 + 60;
            }
            if (player->unk38 >= 0x5A) {
                player->unkC4 = 0;
            }
            goal.x = player->aiTarget.x;
            goal.z = player->aiTarget.z;
            goal.r = 300.0f;
            if (fn_1_F860(&me, &goal, 0) != 0 || player->unkE8++ > 0x78) {
                player->unkEE = 0;
                player->unkD4 = 0;
            }
            break;
    }
    if (player->unkC4 != 0) {
        player->btn |= 0x200;
    }
    if (player->unkE6 > 0) {
        player->unkE6--;
        if (player->btnDown & 0x100) {
            player->btnDown &= ~0x100;
        }
    } else if (player->btnDown & 0x100) {
        player->unkE6 = lbl_1_rodata_BF0[dif] + 8;
    }
    if (player->unkC0 != 0) {
        player->aiTarget.x = player->pos.x;
        player->aiTarget.z = player->pos.z;
    }
    turn = 0.0f;
    if (player->aiTarget.x != player->pos.x || player->aiTarget.z != player->pos.z) {
        turn = 180.0 + 180.0 * (atan2(player->pos.x - player->aiTarget.x, player->pos.z - player->aiTarget.z) / M_PI) - player->rot.y;
        if (turn < 0.0f) {
            turn = 360.0f + turn;
        }
        if (turn >= 360.0f) {
            turn -= 360.0f;
        }
        if (turn >= 180.0f) {
            turn -= 360.0f;
        }
        turn = -turn;
    }
    dx = ((turn > 60.0f) ? 60.0f : turn);
    dx = ((dx < -60.0f) ? -60.0f : dx);
    sy = player->unkEC;
    dist = sqrtf(dx * dx + sy * sy);
    ang = 180.0 * (atan2(dx, sy) / M_PI);
    dx = dist * sin(M_PI * ang / 180.0);
    sy = dist * cos(M_PI * ang / 180.0);
    player->stickX = dx;
    player->stickY = sy;
}

void fn_1_CD54(M519PART *part, Vec *pos);
s32 fn_1_CFE8(M519PART *part);

// update the two rope parts that trail behind the character
void fn_1_7998(M519PLAYER *player)
{
    Vec from;
    Vec to;
    Vec mid;
    Vec tmp;
    Vec tmp2;
    Vec *p;
    Vec *p2;
    f32 len;
    f32 t;
    s32 i;

    len = 80.0f - 2.0f * player->rot.z;
    from.x = player->prevPos.x + len * sin(M_PI * (120.0f + player->prevRot.y) / 180.0);
    from.z = player->prevPos.z + len * cos(M_PI * (120.0f + player->prevRot.y) / 180.0);
    from.y = 100.0f + player->prevPos.y + player->prevRot.z;
    to.x = player->pos.x + len * sin(M_PI * (120.0f + player->rot.y) / 180.0);
    to.z = player->pos.z + len * cos(M_PI * (120.0f + player->rot.y) / 180.0);
    to.y = 100.0f + player->pos.y + player->rot.z;
    for (i = 0; i < 3; i++) {
        t = 0.33333334f * i;
        mid.x = from.x + t * (to.x - from.x);
        mid.y = from.y + t * (to.y - from.y);
        mid.z = from.z + t * (to.z - from.z);
        tmp = mid;
        p = &tmp;
        fn_1_CD54(player->part[0], p);
        fn_1_CFE8(player->part[0]);
    }
    len = 80.0f + 2.0f * player->rot.z;
    from.x = player->prevPos.x + len * sin(M_PI * (240.0f + player->prevRot.y) / 180.0);
    from.z = player->prevPos.z + len * cos(M_PI * (240.0f + player->prevRot.y) / 180.0);
    from.y = 100.0f + player->prevPos.y - player->prevRot.z;
    to.x = player->pos.x + len * sin(M_PI * (240.0f + player->rot.y) / 180.0);
    to.z = player->pos.z + len * cos(M_PI * (240.0f + player->rot.y) / 180.0);
    to.y = 100.0f + player->pos.y - player->rot.z;
    for (i = 0; i < 3; i++) {
        t = 0.33333334f * i;
        mid.x = from.x + t * (to.x - from.x);
        mid.y = from.y + t * (to.y - from.y);
        mid.z = from.z + t * (to.z - from.z);
        tmp2 = mid;
        p2 = &tmp2;
        fn_1_CD54(player->part[1], p2);
        fn_1_CFE8(player->part[1]);
    }
}

// signed angle (degrees) from the character's heading to a point on the ground
f32 fn_1_7EB8(M519PLAYER *player, Vec *target)
{
    f32 turn;

    turn = 0.0f;
    if (target->x != player->pos.x || target->z != player->pos.z) {
        turn = 180.0 + 180.0 * (atan2(player->pos.x - target->x, player->pos.z - target->z) / M_PI) - player->rot.y;
        if (turn < 0.0f) {
            turn = 360.0f + turn;
        }
        if (turn >= 360.0f) {
            turn -= 360.0f;
        }
        if (turn >= 180.0f) {
            turn -= 360.0f;
        }
        turn = -turn;
    }
    return turn;
}

// ground distance from the character to a point
f32 fn_1_7FFC(M519PLAYER *player, Vec *target)
{
    f32 dx;
    f32 dz;
    f32 dist;

    dx = target->x - player->pos.x;
    dz = target->z - player->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    return dist;
}

void fn_1_817C(M519PLAYER *player)
{
    player->state = 2;
}

void fn_1_A828(M519INFO *info);
void fn_1_98A0(M519PLAYER *player);

// state 2: celebration/finish, then hand over to the next state
void fn_1_8188(M519PLAYER *player)
{
    s32 i;
    s16 state;
    s16 prev;
    s32 n;

    fn_1_2FA0(player, 5, 1.0f);
    n = 0x32;
    for (i = 0; i < n; i++) {
        HuPrcVSleep();
        state = ((M519PLAYER *)HuPrcCurrentGet()->property)->state;
        prev = ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState;
        ((M519PLAYER *)HuPrcCurrentGet()->property)->prevState = state;
        if (state != prev) {
            return;
        }
    }
    fn_1_A828(lbl_1_bss_E8[player->partner]);
    fn_1_F2DC(lbl_1_bss_20[player->playerNo]);
    fn_1_98A0(player);
}

// knock-back slide after a hit
void fn_1_82E4(M519PLAYER *player)
{
    f32 dx;
    f32 dz;
    s16 step;

    if (!(player->unk68 <= 0.0f)) {
        fn_1_FD7C(player->partner, 2, 2);
        dx = player->unk68 * sin(M_PI * player->unk6C / 180.0);
        dz = player->unk68 * cos(M_PI * player->unk6C / 180.0);
        player->pos.x = player->pos.x + dx;
        player->pos.z = player->pos.z + dz;
        step = (s16)(player->unk68 / 4.0f);
        player->unk68 = player->unk68 - step;
        if (step == 0) {
            player->unk68 = 0.0f;
        }
    }
}

// sync camera, models and hook parts with the character state
void fn_1_8450(M519PLAYER *player)
{
    Mtx mtx;
    Vec hook;
    Vec rot;
    Vec pos;
    s32 fx;
    OMCAMERAVIEW *view;
    s16 playerNo;

    playerNo = player->playerNo;
    if (player->unk4C != 0) {
        view = &lbl_1_bss_108[playerNo];
        switch (playerNo) {
            case 0:
                view->center.x = player->pos.x + 740.0 * sin(M_PI * player->rot.y / 180.0);
                view->center.z = player->pos.z + 740.0 * cos(M_PI * player->rot.y / 180.0);
                view->center.y = 0.0f;
                view->zoom = 1600.0f;
                view->rot.y = 180.0f + player->rot.y;
                view->rot.x = -26.0f;
                view->rot.z = 0.0f;
                break;
            case 1:
            case 2:
            case 3:
                view->center.x = player->pos.x + 500.0 * sin(M_PI * player->rot.y / 180.0);
                view->center.z = player->pos.z + 500.0 * cos(M_PI * player->rot.y / 180.0);
                view->center.y = 0.0f;
                view->zoom = 1200.0f;
                view->rot.y = 180.0f + player->rot.y;
                view->rot.x = -22.5f;
                view->rot.z = 0.0f;
                break;
        }
        omCameraViewSetMulti(lbl_1_rodata_10[playerNo], view);
    }
    rot = player->rot;
    fn_1_3290(player, &rot);
    pos = player->pos;
    fn_1_3138(player, &pos);
    switch (player->type) {
        case 0:
            Hu3DModelObjMtxGet(player->model[0], lbl_1_data_14[0], mtx);
            hook.x = mtx[0][3];
            hook.y = mtx[1][3];
            hook.z = mtx[2][3];
            Hu3DModelPosSet(player->model[6], hook.x, hook.y, hook.z);
            Hu3DModelPosSet(player->model[7], hook.x, hook.y, hook.z);
            Hu3DModelPosSet(player->model[8], hook.x, hook.y, hook.z);
            if ((player->unk34 / 5) * (4 - player->unk3A) > player->unk30) {
                fx = HuAudFXPlayPan(0x710, lbl_1_rodata_18[player->type]);
                Hu3DMotionStartEndSet(player->model[6], 40.0f * player->unk3A, 40.0f + 40.0f * player->unk3A);
                Hu3DMotionStartEndSet(player->model[7], 40.0f * player->unk3A, 40.0f + 40.0f * player->unk3A);
                Hu3DMotionTimeSet(player->model[6], 40.0f * player->unk3A);
                Hu3DModelAttrReset(player->model[6], 0x40000001);
                Hu3DModelAttrReset(player->model[6], 0x40000002);
                Hu3DMotionTimeSet(player->model[7], 40.0f * player->unk3A);
                Hu3DModelAttrReset(player->model[7], 0x40000001);
                Hu3DModelAttrReset(player->model[7], 0x40000002);
                player->unk3A++;
            }
            break;
        case 1:
            Hu3DModelObjMtxGet(player->model[0], lbl_1_data_14[1], mtx);
            hook.x = mtx[0][3];
            hook.y = mtx[1][3];
            hook.z = mtx[2][3];
            Hu3DModelPosSet(player->model[4], hook.x, hook.y, hook.z);
            if (player->state == 1) {
                Hu3DModelAttrReset(player->model[3], 1);
                return;
            }
            Hu3DModelAttrSet(player->model[3], 1);
            break;
    }
}

// remember the direction to the captain
void fn_1_8D40(M519PLAYER *player)
{
    M519PLAYER *captain = lbl_1_bss_F8[0];

    player->unk74 = 180.0 + 180.0 * (atan2(player->pos.x - captain->pos.x, player->pos.z - captain->pos.z) / M_PI);
}

// 0: idle, 1: charging, 2: charged
s32 fn_1_8DD0(M519PLAYER *player)
{
    if (player->unk38 > 0) {
        if (player->unk38 >= 0x5A) {
            return 2;
        }
        if (player->unk38 > 0x28) {
            return 1;
        }
    } else if (player->unk36 > 0) {
        if (player->unk36 >= 0x5A) {
            return 2;
        }
        if (player->unk36 > 0x28) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_A9F0(s16 type, Vec *pos, Vec *rot, s16 playerNo);

// check the buttons and launch the character's attacks
void fn_1_8E40(M519PLAYER *player)
{
    Vec pos;
    Vec rot;
    Vec posA;
    Vec rotA;
    Vec posB;
    Vec rotB;
    Vec posC;
    Vec rotC;
    Vec posD;
    Vec rotD;
    Vec posE;
    Vec rotE;
    Vec *pRotA;
    Vec *pPosA;
    Vec *pRotB;
    Vec *pPosB;
    Vec *pRotC;
    Vec *pPosC;
    Vec *pRotD;
    Vec *pPosD;
    Vec *pRotE;
    Vec *pPosE;
    s16 charge;

    if (player->unk2E <= 0 || --player->unk2E <= 0) {
        switch (player->type) {
            case 0:
                pos = player->pos;
                rot = player->rot;
                if ((player->btnDown & 0x100) && !(player->btn & 0x200)) {
                    Hu3DModelAttrReset(player->model[1], 1);
                    Hu3DMotionTimeSet(player->model[1], 0.0f);
                    pos.y += 170.0f;
                    rotA = rot;
                    pRotA = &rotA;
                    posA = pos;
                    pPosA = &posA;
                    fn_1_A9F0(0, pPosA, pRotA, player->playerNo);
                    player->unk2E = 8;
                    player->unk36 = 0;
                    player->unk38 = 0;
                    fn_1_FD7C(player->partner, 0, 3);
                    goto second;
                }
                if ((player->btn & 0x100) && !(player->btn & 0x200)) {
                    player->unk38 = 0;
                    if (player->unk36++ == 0) {
                        if (player->unkF0 != -1) {
                            HuAudFXStop(player->unkF0);
                        }
                        player->unkF0 = HuAudFXPlayPan(0x70D, lbl_1_rodata_18[player->type]);
                        Hu3DModelAttrReset(player->model[3], 1);
                        Hu3DMotionShapeStartEndSet(player->model[3], 0.0f, 60.0f);
                        Hu3DMotionTimeSet(player->model[3], 0.0f);
                        Hu3DModelAttrSet(player->model[3], 0x40000001);
                    } else if (player->unk36 == 0x28) {
                        Hu3DMotionShapeStartEndSet(player->model[3], 40.0f, 60.0f);
                        Hu3DMotionTimeSet(player->model[3], 0.0f);
                        Hu3DModelAttrSet(player->model[3], 0x40000001);
                    }
                    if (player->unk36 >= 0x28 && player->unk36 % 5 == 0) {
                        fn_1_FD7C(player->partner, 1, 3);
                    }
                    goto second;
                }
                if (player->unk36 > 0) {
                    HuAudFXStop(player->unkF0);
                    player->unkF0 = -1;
                    Hu3DModelAttrSet(player->model[3], 1);
                    charge = player->unk36;
                    player->unk36 = 0;
                    if (charge >= 0x5A) {
                        Hu3DModelAttrReset(player->model[2], 1);
                        Hu3DMotionTimeSet(player->model[2], 0.0f);
                        pos.y += 170.0f;
                        rotB = rot;
                        pRotB = &rotB;
                        posB = pos;
                        pPosB = &posB;
                        fn_1_A9F0(1, pPosB, pRotB, player->playerNo);
                        player->unk2E = 8;
                        fn_1_FD7C(player->partner, 2, 0x1E);
                        goto second;
                    }
                } else {
second:
                    pos = player->pos;
                    rot = player->rot;
                    if ((player->btnDown & 0x200) && !(player->btn & 0x100)) {
                        rotC = rot;
                        pRotC = &rotC;
                        posC = pos;
                        pPosC = &posC;
                        fn_1_A9F0(2, pPosC, pRotC, player->playerNo);
                        player->unk2E = 0x20;
                        player->unk38 = 0;
                        player->unk36 = 0;
                        fn_1_FD7C(player->partner, 0, 3);
                        return;
                    }
                    if ((player->btn & 0x200) && !(player->btn & 0x100)) {
                        player->unk36 = 0;
                        if (player->unk38++ == 0) {
                            if (player->unkF0 != -1) {
                                HuAudFXStop(player->unkF0);
                            }
                            player->unkF0 = HuAudFXPlayPan(0x70D, lbl_1_rodata_18[player->type]);
                            Hu3DModelAttrReset(player->model[4], 1);
                            Hu3DMotionStartEndSet(player->model[4], 0.0f, 60.0f);
                            Hu3DMotionTimeSet(player->model[4], 0.0f);
                            Hu3DModelAttrSet(player->model[4], 0x40000001);
                        } else if (player->unk38 == 0x1E) {
                            Hu3DMotionStartEndSet(player->model[4], 30.0f, 60.0f);
                            Hu3DMotionTimeSet(player->model[4], 0.0f);
                            Hu3DModelAttrSet(player->model[4], 0x40000001);
                        }
                        if (player->unk38 >= 0x1E && player->unk38 % 5 == 0) {
                            fn_1_FD7C(player->partner, 1, 3);
                            return;
                        }
                    } else if (player->unk38 > 0) {
                        HuAudFXStop(player->unkF0);
                        player->unkF0 = -1;
                        Hu3DModelAttrSet(player->model[4], 1);
                        charge = player->unk38;
                        player->unk38 = 0;
                        if (charge >= 0x5A) {
                            rotD = rot;
                            pRotD = &rotD;
                            posD = pos;
                            pPosD = &posD;
                            fn_1_A9F0(3, pPosD, pRotD, player->playerNo);
                            player->unk2E = 8;
                            fn_1_FD7C(player->partner, 2, 0x1E);
                            return;
                        }
                    }
                }
                break;
            case 1:
                pos = player->pos;
                rot = player->rot;
                if (player->btnDown & 0x100) {
                    Hu3DModelAttrReset(player->model[1], 1);
                    Hu3DMotionTimeSet(player->model[1], 0.0f);
                    pos.y += 170.0f;
                    rotE = rot;
                    pRotE = &rotE;
                    posE = pos;
                    pPosE = &posE;
                    fn_1_A9F0(4, pPosE, pRotE, player->playerNo);
                    player->unk2E = 8;
                    fn_1_FD7C(player->partner, 0, 3);
                }
                break;
        }
    }
}

s32 fn_1_F860(M519CIRCLE *a, M519CIRCLE *b, s32 arg);
s32 fn_1_FA6C(M519CIRCLE *a, M519CIRCLE *b, s32 arg);
f32 fn_1_FC78(f32 start, f32 end, f32 t);

// push the character out of the other characters
void fn_1_95B0(M519PLAYER *player)
{
    M519CIRCLE me;
    M519CIRCLE other;
    M519PLAYER *target;
    s32 i;

    me.x = player->pos.x;
    me.z = player->pos.z;
    me.r = player->unk70;
    player->unkC0 = 0;
    for (i = 0; i < 4; i++) {
        target = lbl_1_bss_F8[i];
        if (target != player && target->state != 3) {
            other.x = target->pos.x;
            other.z = target->pos.z;
            other.r = target->unk70;
            if (fn_1_F860(&me, &other, 1) != 0) {
                player->rot.y = fn_1_FC78(player->rot.y, 180.0 * (atan2(me.x - player->pos.x, me.z - player->pos.z) / M_PI), 0.0009f * player->unk50);
                player->pos.x = me.x;
                player->pos.z = me.z;
                if (player->type == target->type) {
                    player->unkC0 = 1;
                }
            }
        }
    }
}

// push the character out of the decorations and the arena wall
void fn_1_9700(M519PLAYER *player)
{
    M519CIRCLE me;
    M519CIRCLE other;
    f32 prevYaw;
    M519DECOR *decor;
    s32 i;

    me.x = player->pos.x;
    me.z = player->pos.z;
    me.r = player->unk70;
    for (i = 0; i < 12; i++) {
        decor = lbl_1_bss_178->decor[i];
        if (decor != NULL && (decor->state == 3 || decor->state == 1)) {
            other.x = decor->pos.x;
            other.z = decor->pos.z;
            other.r = decor->radius;
            if (fn_1_F860(&me, &other, 1) != 0) {
                prevYaw = player->rot.y;
                player->rot.y = fn_1_FC78(player->rot.y, 180.0 * (atan2(me.x - player->pos.x, me.z - player->pos.z) / M_PI), 0.0009f * player->unk50);
                player->pos.x = me.x;
                player->pos.z = me.z;
            }
        }
    }
    other.x = 0.0f;
    other.z = 0.0f;
    other.r = 2390.0f;
    if (fn_1_FA6C(&me, &other, 1) != 0) {
        player->pos.x = me.x;
        player->pos.z = me.z;
    }
}

void fn_1_98A0(M519PLAYER *player)
{
    player->state = 3;
}

static const s32 lbl_1_rodata_C48[2] = { 0x711, 0x713 };

// state 3: fade out when the round is over
void fn_1_98AC(M519PLAYER *player)
{
    f32 t;
    s32 k;
    s32 i;

    HuAudFXPlayPan(lbl_1_rodata_C48[player->type], lbl_1_rodata_18[player->type]);
    fn_1_FD7C(player->partner, 1, 0x5A);
    switch (player->type) {
        case 0:
            Hu3DModelAttrSet(player->model[1], 1);
            Hu3DModelAttrSet(player->model[2], 1);
            Hu3DModelAttrSet(player->model[3], 1);
            Hu3DModelAttrSet(player->model[4], 1);
            Hu3DModelAttrSet(player->model[6], 1);
            Hu3DModelAttrSet(player->model[7], 1);
            Hu3DModelAttrSet(player->model[8], 1);
            Hu3DModelAttrSet(player->model[5], 1);
            break;
        case 1:
            Hu3DModelAttrSet(player->model[1], 1);
            Hu3DModelAttrSet(player->model[2], 1);
            Hu3DModelAttrSet(player->model[3], 1);
            Hu3DModelAttrSet(player->model[4], 1);
            break;
    }
    Hu3DModelAttrReset(player->model[0], 0x4000);
    Hu3DModelAttrSet(player->model[0], 2);
    for (i = 1; i <= 0x3C; i++) {
        t = 0.016666668f * i;
        Hu3DModelTPLvlSet(player->model[0], 1.0f - t);
        if (player->type == 0) {
            Hu3DModelTPLvlSet(player->model[5], 1.0f - t);
        }
        fn_1_8450(player);
        M519_WAIT(M519PLAYER, 1);
    }
    for (k = 0; k < 4; k++) {
        if (player->model[k] != -1) {
            Hu3DModelTPLvlSet(player->model[k], 0.0f);
            Hu3DModelAttrSet(player->model[k], 0x40000002);
            Hu3DModelAttrSet(player->model[k], 1);
        }
    }
    while (1) {
        M519_WAIT(M519PLAYER, 1);
    }
}

void fn_1_9B9C(M519PLAYER *player)
{
    player->state = 4;
}

// state 4 (type 0): drop in from above
void fn_1_9BA8(M519PLAYER *player)
{
    Vec pos;
    Vec tmp;
    f32 t;
    f32 c;
    s32 i;
    s32 j;
    s32 n;

    pos = player->pos;
    Hu3DModelAttrReset(player->model[0], 1);
    Hu3DModelAttrReset(player->model[5], 1);
    Hu3DModelAttrReset(player->model[6], 1);
    Hu3DModelAttrReset(player->model[7], 1);
    Hu3DModelAttrReset(player->model[0], 0x4000);
    Hu3DModelAttrSet(player->model[0], 2);
    HuAudFXPlay(0x709);
    for (i = 1; i <= 0x64; i++) {
        t = 0.01f * (i + 1);
        c = cos(M_PI * (90.0f * t) / 180.0);
        Hu3DModelTPLvlSet(player->model[0], t);
        Hu3DModelTPLvlSet(player->model[5], t);
        pos.y = 1000.0f * c;
        tmp = pos;
        fn_1_3138(player, &tmp);
        fn_1_8450(player);
        M519_WAIT(M519PLAYER, 1);
    }
    Hu3DModelTPLvlSet(player->model[0], 1.0f);
    Hu3DModelTPLvlSet(player->model[5], 1.0f);
    Hu3DModelAttrSet(player->model[0], 0x4000);
    Hu3DModelAttrReset(player->model[0], 2);
    HuAudFXPlay(0x720);
    fn_1_2FA0(player, 6, 1.0f);
    fn_1_FD7C(player->partner, 2, 0x1E);
    M519_WAIT(M519PLAYER, 0x5A);
    fn_1_2FA0(player, 0, 1.0f);
    player->state = 0;
}

// state 4 (type 1): fade in
void fn_1_A068(M519PLAYER *player)
{
    f32 t;
    s32 i;

    Hu3DModelAttrReset(player->model[0], 1);
    Hu3DModelAttrReset(player->model[2], 1);
    Hu3DModelAttrReset(player->model[0], 0x4000);
    Hu3DModelAttrSet(player->model[0], 2);
    for (i = 0; i < 0x5A; i++) {
        t = 0.011111111111111112 * i;
        Hu3DModelTPLvlSet(player->model[0], t);
        Hu3DModelTPLvlSet(player->model[2], t);
        M519_WAIT(M519PLAYER, 1);
    }
    Hu3DModelTPLvlSet(player->model[0], 1.0f);
    Hu3DModelTPLvlSet(player->model[2], 1.0f);
    Hu3DModelAttrSet(player->model[0], 0x4000);
    Hu3DModelAttrReset(player->model[0], 2);
    player->state = 0;
}

s32 fn_1_A1D4(M519PLAYER *player)
{
    s32 result;

    if (player->unk30 == 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

static const s32 lbl_1_rodata_C60[13][6] = {
    { 0x8C0000, 0x8C0003, 0x8C0004, 0x8C0001, 0x8C0006, 0x8C0007 },
    { 0x330000, 0x330003, 0x330004, 0x330001, 0x330006, 0x330007 },
    { 0xB70000, 0xB70003, 0xB70004, 0xB70001, 0xB70006, 0xB70007 },
    { 0xED0000, 0xED0003, 0xED0004, 0xED0001, 0xED0006, 0xED0007 },
    { 0xE60000, 0xE60003, 0xE60004, 0xE60001, 0xE60006, 0xE60007 },
    { 0x170000, 0x170003, 0x170004, 0x170001, 0x170006, 0x170007 },
    { 0xE00000, 0xE00003, 0xE00004, 0xE00001, 0xE00006, 0xE00007 },
    { 0x2D0000, 0x2D0003, 0x2D0004, 0x2D0001, 0x2D0006, 0x2D0007 },
    { 0xC90000, 0xC90003, 0xC90004, 0xC90001, 0xC90006, 0xC90007 },
    { 0xB00000, 0xB00003, 0xB00004, 0xB00001, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00003, 0xB00004, 0xB00001, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00003, 0xB00004, 0xB00001, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00003, 0xB00004, 0xB00001, 0xB00006, 0xB00007 },
};
static const s32 lbl_1_rodata_D98[13] = {
    0x4D005D, 0x4D005E, 0x4D005F, 0x4D0060, 0x4D0061, 0x4D0062, 0x4D0063,
    0x4D0064, 0x4D0065, 0x4D0066, 0x4D0067, 0x4D0068, 0x4D0069,
};

void fn_1_A40C(void);

// player conf wrapper: shows the character model and its hook
M519INFO *fn_1_A204(s16 group, s16 playerNo)
{
    M519INFO *info;
    s32 i;

    info = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519INFO), HU_MEMNUM_OVL);
    info->group = group;
    info->playerNo = playerNo;
    info->type = GwPlayerConf[playerNo].type;
    info->charNo = GwPlayerConf[playerNo].charNo;
    info->dif = GwPlayerConf[playerNo].dif;
    info->padNo = GwPlayerConf[playerNo].padNo;
    info->state = 0;
    info->prevState = 0;
    info->model[0] = CharModelCreate(info->charNo, 2);
    info->model[1] = Hu3DModelCreateData(lbl_1_rodata_D98[info->charNo]);
    Hu3DModelAttrSet(info->model[1], 0x4000);
    Hu3DModelAttrSet(info->model[0], 0x4000);
    Hu3DModelAttrSet(info->model[1], 2);
    Hu3DModelAttrSet(info->model[0], 2);
    Hu3DModelAttrSet(info->model[0], 1);
    Hu3DModelLayerSet(info->model[0], 2);
    Hu3DModelLayerSet(info->model[1], 2);
    for (i = 0; i < 6; i++) {
        info->motion[i] = CharMotionCreate(info->charNo, lbl_1_rodata_C60[info->charNo][i]);
    }
    CharMotionDataClose(info->charNo);
    Hu3DMotionSet(info->model[0], info->motion[0]);
    Hu3DModelAttrSet(info->model[0], 0x40000002);
    info->process = HuPrcChildCreate(fn_1_A40C, 0x1000, 0x1000, 0, HuPrcCurrentGet());
    info->process->property = info;
    return info;
}

void fn_1_A40C(void)
{
    M519INFO *info = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_48[info->state](info);
    }
}

void fn_1_A44C(M519INFO *info, Vec *pos)
{
    s32 i;

    info->pos = *pos;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(info->model[i], pos->x, pos->y, pos->z);
    }
}

void fn_1_A4D0(Vec *out, M519INFO *info)
{
    *out = info->pos;
}

void fn_1_A4EC(M519INFO *info, Vec *rot)
{
    s32 i;

    info->rot = *rot;
    for (i = 0; i < 2; i++) {
        Hu3DModelRotSet(info->model[i], rot->x, rot->y, rot->z);
    }
}

void fn_1_A570(Vec *out, M519INFO *info)
{
    *out = info->rot;
}

void fn_1_A58C(M519INFO *info)
{
    info->state = 0;
}

// state 0: idle
void fn_1_A598(M519INFO *info)
{
    while (1) {
        M519_WAIT(M519INFO, 1);
    }
}

void fn_1_A628(M519INFO *info)
{
    info->state = 1;
}

// state 1: hide the hook and go idle
void fn_1_A634(M519INFO *info)
{
    M519PLAYER *player;

    Hu3DModelAttrSet(info->model[1], 1);
    Hu3DModelAttrReset(info->model[0], 1);
    Hu3DModelTPLvlSet(info->model[0], 1.0f);
    player = lbl_1_bss_F8[info->partner];
    Hu3DModelHookReset(player->model[0]);
    info->state = 0;
}

void fn_1_A6B8(M519INFO *info)
{
    info->state = 2;
}

// state 2: motion 2, then wait
void fn_1_A6C4(M519INFO *info)
{
    Hu3DMotionShiftSet(info->model[0], info->motion[4], 0.0f, 8.0f, 0);
    while (1) {
        M519_WAIT(M519INFO, 1);
    }
}

void fn_1_A770(M519INFO *info)
{
    info->state = 3;
}

// state 3: motion 3, then wait
void fn_1_A77C(M519INFO *info)
{
    Hu3DMotionShiftSet(info->model[0], info->motion[5], 0.0f, 8.0f, 0);
    while (1) {
        M519_WAIT(M519INFO, 1);
    }
}

void fn_1_A828(M519INFO *info)
{
    info->state = 4;
}

// state 4: fade out
void fn_1_A834(M519INFO *info)
{
    f32 t;
    s32 i;
    s32 j;

    Hu3DModelAttrReset(info->model[1], 0x4000);
    Hu3DModelAttrReset(info->model[0], 0x4000);
    Hu3DModelAttrSet(info->model[1], 2);
    Hu3DModelAttrSet(info->model[0], 2);
    for (i = 0; i < 0x5A; i++) {
        t = 0.011111111111111112 * i;
        for (j = 0; j < 2; j++) {
            Hu3DModelTPLvlSet(info->model[j], 1.0f - t);
        }
        M519_WAIT(M519INFO, 1);
    }
    for (j = 0; j < 2; j++) {
        Hu3DModelAttrSet(info->model[j], 1);
    }
    while (1) {
        M519_WAIT(M519INFO, 1);
    }
}

// attack setup: pick a free enemy object of the requested type and launch it
s32 fn_1_A9F0(s16 type, Vec *pos, Vec *rot, s16 playerNo)
{
    Vec posCopy;
    Vec rotCopy;
    Vec *pPos;
    Vec *pRot;
    M519ENEMY *enemy;
    s32 i;

    for (i = 0; i < 0x2C; i++) {
        enemy = lbl_1_bss_38[i];
        if (enemy != NULL && enemy->state == 0 && enemy->prevState == 0 && enemy->type == type) {
            enemy->owner = playerNo;
            enemy->id = lbl_1_bss_C++ % 32000;
            posCopy = *pos;
            pPos = &posCopy;
            fn_1_AE24(enemy, pPos);
            rotCopy = *rot;
            pRot = &rotCopy;
            fn_1_AEC4(enemy, pRot);
            fn_1_B0B0(enemy);
            return 1;
        }
    }
    return 0;
}

typedef struct M519EnemyDef_s {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 life;
    /* 0x0E */ s16 rampTime;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s32 unk14;
} M519ENEMYDEF;

static const s32 lbl_1_rodata_DD4[5][2] = {
    { 0x4D0035, 0x4D0036 },
    { 0x4D0038, 0x4D0039 },
    { 0x4D003D, 0x4D0039 },
    { 0x4D003E, 0x4D0039 },
    { 0x4D003B, 0x4D003C },
};
static const M519ENEMYDEF lbl_1_rodata_DFC[5] = {
    { 73.333336f, 12.0f, 12.0f, 0x28, 1, 3, 0x1E, 1 },
    { 76.666664f, 80.0f, 80.0f, 0x78, 1, 0xF, 0xC8, 0 },
    { 0.0f, 500.0f, 200.0f, 0xF, 0xF, 1, 0xC8, 0 },
    { 0.0f, 1000.0f, 200.0f, 0x1E, 0x1E, 3, 0xC8, 0 },
    { 73.333336f, 12.0f, 12.0f, 0x19, 1, 1, 0xA, 1 },
};

void fn_1_ADE4(void);

// create an enemy / hazard object
M519ENEMY *fn_1_AB40(s16 type)
{
    M519ENEMY *enemy;
    s32 i;

    enemy = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519ENEMY), HU_MEMNUM_OVL);
    enemy->id = 0;
    enemy->type = type;
    enemy->active = 0;
    enemy->owner = -1;
    enemy->scale = 1.0f;
    enemy->unk10 = lbl_1_rodata_DFC[type].unk10;
    enemy->unk12 = lbl_1_rodata_DFC[type].unk12;
    enemy->unk40 = lbl_1_rodata_DFC[type].unk4;
    enemy->unk3C = lbl_1_rodata_DFC[type].unk8;
    enemy->life = lbl_1_rodata_DFC[type].life;
    enemy->rampTime = lbl_1_rodata_DFC[type].rampTime;
    enemy->speed = lbl_1_rodata_DFC[type].speed;
    enemy->unk8 = lbl_1_rodata_DFC[type].unk14;
    enemy->curSpeed = 0.0f;
    enemy->pos.x = 0.0f;
    enemy->pos.y = 0.0f;
    enemy->pos.z = 0.0f;
    enemy->rot.x = 0.0f;
    enemy->rot.y = 0.0f;
    enemy->rot.z = 0.0f;
    enemy->state = 0;
    enemy->prevState = 0;
    for (i = 0; i < 2; i++) {
        enemy->model[i] = Hu3DModelCreateData(lbl_1_rodata_DD4[type][i]);
        Hu3DModelAttrSet(enemy->model[i], 0x4000);
        Hu3DModelAttrSet(enemy->model[i], 1);
        Hu3DModelLayerSet(enemy->model[i], 2);
    }
    enemy->process = HuPrcChildCreate(fn_1_ADE4, 0x900, 0x2000, 0, HuPrcCurrentGet());
    enemy->process->property = enemy;
    return enemy;
}

void fn_1_ADE4(void)
{
    M519ENEMY *enemy = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_5C[enemy->state](enemy);
    }
}

void fn_1_AE24(M519ENEMY *enemy, Vec *pos)
{
    s32 i;

    enemy->pos = *pos;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(enemy->model[i], pos->x, pos->y, pos->z);
    }
}

void fn_1_AEA8(Vec *out, M519ENEMY *enemy)
{
    *out = enemy->pos;
}

void fn_1_AEC4(M519ENEMY *enemy, Vec *rot)
{
    s32 i;

    enemy->rot = *rot;
    for (i = 0; i < 2; i++) {
        Hu3DModelRotSet(enemy->model[i], rot->x, rot->y, rot->z);
    }
}

void fn_1_AF48(Vec *out, M519ENEMY *enemy)
{
    *out = enemy->rot;
}

static const Vec lbl_1_rodata_E74 = { 0.0f, 0.0f, 0.0f };

// park the enemy at the origin and go idle
void fn_1_AF64(M519ENEMY *enemy)
{
    Vec pos;

    pos = lbl_1_rodata_E74;
    fn_1_AE24(enemy, &pos);
    enemy->state = 0;
}

// state 0: hidden, waiting
void fn_1_B004(M519ENEMY *enemy)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DModelAttrSet(enemy->model[i], 1);
    }
    while (1) {
        M519_WAIT(M519ENEMY, 1);
    }
}

void fn_1_B0B0(M519ENEMY *enemy)
{
    enemy->state = 1;
}

static const s32 lbl_1_rodata_E80[5] = { 0x70C, 0x70E, 0x70F, 0x70F, 0x712 };

s32 fn_1_BECC(M519ENEMY *enemy);
s32 fn_1_B9BC(M519ENEMY *enemy);
s32 fn_1_B70C(M519ENEMY *enemy);
s32 fn_1_BAC8(M519ENEMY *enemy);

// VARS OK: original keeps the clamped ramp step in an s16 local (extsh at assignment); ours casts (s16)cl at the use, same value
// state 1: the attack object flies forward until it hits something
void fn_1_B0BC(M519ENEMY *enemy)
{
    Vec pos;
    Vec copy;
    f32 scale;
    f32 dx;
    f32 dz;
    s32 hit;
    s32 t;
    s32 cl;
    s32 n;

    HuAudFXPlayPan(lbl_1_rodata_E80[enemy->type], lbl_1_rodata_18[lbl_1_bss_F8[enemy->owner]->type]);
    Hu3DModelAttrReset(enemy->model[0], 1);
    switch (enemy->type) {
        case 1:
            Hu3DModelAttrSet(enemy->model[0], 0x40000001);
            break;
        case 2:
        case 4:
        case 0:
            Hu3DModelAttrReset(enemy->model[0], 0x40000001);
            break;
    }
    Hu3DMotionShapeStartEndSet(enemy->model[0], 0.0f, Hu3DMotionMaxTimeGet(enemy->model[0]));
    Hu3DMotionTimeSet(enemy->model[0], 0.0f);
    enemy->active = 1;
    hit = 0;
    scale = 0.0f;
    for (t = 0; t < enemy->life; t++) {
        if (t < 0xA) {
            scale += 0.1f;
        }
        if (t > enemy->life - 0xA) {
            scale -= 0.1f;
        }
        enemy->curSpeed = enemy->speed;
        dx = enemy->curSpeed * sin(M_PI * enemy->rot.y / 180.0);
        dz = enemy->curSpeed * cos(M_PI * enemy->rot.y / 180.0);
        if (enemy->type != 3 && enemy->type != 2) {
            Hu3DModelScaleSet(enemy->model[0], 1.0f, 1.0f, scale);
        }
        pos = enemy->pos;
        pos.x += dx;
        pos.z += dz;
        copy = pos;
        fn_1_AE24(enemy, &copy);
        if (t >= enemy->rampTime) {
            cl = enemy->rampTime;
        } else {
            cl = t;
        }
        enemy->scale = enemy->unk3C + (enemy->unk40 - enemy->unk3C) * sin(M_PI * (90.0f * (1.0f / enemy->rampTime) * (s16)cl) / 180.0);
        if (enemy->type == 0 || enemy->type == 1 || enemy->type == 4) {
            if (fn_1_BECC(enemy) != 0) {
                hit = 1;
            }
            if (fn_1_B9BC(enemy) != 0) {
                hit = 1;
            }
            if (fn_1_B70C(enemy) != 0 && enemy->type != 1) {
                hit = 1;
            }
            if (fn_1_BAC8(enemy) != 0 && enemy->type != 1) {
                hit = 1;
            }
        } else {
            fn_1_BECC(enemy);
            fn_1_B70C(enemy);
            fn_1_BAC8(enemy);
        }
        if (hit != 0) {
            break;
        }
        M519_WAIT(M519ENEMY, 1);
    }
    enemy->active = 0;
    if (enemy->type == 3 || enemy->type == 2) {
        M519_WAIT(M519ENEMY, 0x14);
    }
    if (hit != 0) {
        Hu3DModelAttrSet(enemy->model[0], 1);
        Hu3DModelAttrReset(enemy->model[1], 1);
        Hu3DMotionTimeSet(enemy->model[1], 0.0f);
        n = Hu3DMotionMaxTimeGet(enemy->model[1]);
        M519_WAIT(M519ENEMY, n);
        Hu3DModelAttrReset(enemy->model[1], 1);
    }
    fn_1_AF64(enemy);
}

static const s32 lbl_1_rodata_E98[2] = { 0x714, 0x715 };

// enemy hit test against the characters (1 = hit)
s32 fn_1_B70C(M519ENEMY *enemy)
{
    M519CIRCLE shot;
    M519CIRCLE other;
    Vec tmp;
    f32 dx;
    f32 dz;
    M519PLAYER *owner;
    M519PLAYER *target;
    s32 k;
    s32 i;

    if (enemy->owner == -1) {
        return 0;
    }
    owner = lbl_1_bss_F8[enemy->owner];
    shot.x = enemy->pos.x;
    shot.z = enemy->pos.z;
    shot.r = enemy->scale;
    for (i = 0; i < 4; i++) {
        target = lbl_1_bss_F8[i];
        if (target != owner && target->state != 3) {
            other.x = target->pos.x;
            other.z = target->pos.z;
            other.r = target->unk70;
            if (fn_1_F860(&shot, &other, 1) != 0) {
                HuAudFXPlay(lbl_1_rodata_E98[target->type]);
                if (target->type != owner->type && target->unk3C != enemy->id && lbl_1_bss_8 == 0) {
                    if ((target->unk30 -= enemy->unk10) < 0) {
                        target->unk30 = 0;
                    }
                }
                target->unk3C = enemy->id;
                if (enemy->unk8 != 0) {
                    enemy->pos.x = shot.x;
                    enemy->pos.z = shot.z;
                    tmp = enemy->pos;
                    fn_1_AE24(enemy, &tmp);
                }
                if (target->state == 1) {
                    if (enemy->curSpeed == 0.0f) {
                        dx = target->pos.x - enemy->pos.x;
                        dz = target->pos.z - enemy->pos.z;
                        enemy->rot.y = 180.0 * (atan2(dx, dz) / M_PI);
                    }
                    target->unk68 = enemy->unk12;
                    target->unk6C = enemy->rot.y;
                }
                return 1;
            }
        }
    }
    return 0;
}

// enemy hit test against the arena wall
s32 fn_1_B9BC(M519ENEMY *enemy)
{
    M519CIRCLE shot;
    M519CIRCLE arena;
    Vec tmp;
    s32 k;

    shot.x = enemy->pos.x;
    shot.z = enemy->pos.z;
    shot.r = enemy->scale;
    arena.x = 0.0f;
    arena.z = 0.0f;
    arena.r = 2390.0f;
    if (fn_1_FA6C(&shot, &arena, 1) != 0) {
        enemy->pos.x = shot.x;
        enemy->pos.z = shot.z;
        tmp = enemy->pos;
        fn_1_AE24(enemy, &tmp);
        return 1;
    }
    return 0;
}

static const s32 lbl_1_rodata_EA0[5][2] = {
    { 1, 1 },
    { 1, 1 },
    { 1, 1 },
    { 1, 1 },
    { 0, 1 },
};
static const s32 lbl_1_rodata_EC8[2] = { 0x71B, 0x71C };

s16 fn_1_10244(u16 camMask, Vec *pos);
s16 fn_1_FE20(u16 camMask, Vec *pos);

// enemy hit test against the decorations
s32 fn_1_BAC8(M519ENEMY *enemy)
{
    M519CIRCLE shot;
    M519CIRCLE other;
    Vec decorPos;
    Vec posB;
    Vec posA;
    Vec posD;
    Vec posC;
    Vec *pA;
    Vec *pB;
    Vec *pC;
    Vec *pD;
    Vec tmp;
    f32 turn;
    M519DECOR *decor;
    M519PLAYER *owner;
    s32 i;

    shot.x = enemy->pos.x;
    shot.z = enemy->pos.z;
    shot.r = enemy->scale;
    for (i = 0; i < 0xC; i++) {
        decor = lbl_1_bss_178->decor[i];
        if (decor != NULL && decor->state == 3 && decor->unkC > 0 && decor->unkE != enemy->id) {
            other.x = decor->pos.x;
            other.z = decor->pos.z;
            other.r = decor->radius;
            if (fn_1_F860(&shot, &other, 1) != 0) {
                owner = lbl_1_bss_F8[enemy->owner];
                decorPos = decor->pos;
                turn = fn_1_7EB8(owner, &decorPos);
                posA = enemy->pos;
                pA = &posA;
                posB = enemy->pos;
                pB = &posB;
                HuAudFXPlayVolPan(lbl_1_rodata_EC8[0], fn_1_FE20(1, pB), fn_1_10244(1, pA));
                posC = enemy->pos;
                pC = &posC;
                posD = enemy->pos;
                pD = &posD;
                HuAudFXPlayVolPan(lbl_1_rodata_EC8[1], fn_1_FE20(0xE, pD), fn_1_10244(0xE, pC));
                if (lbl_1_rodata_EA0[enemy->type][decor->type] != 0 && decor->unkE != enemy->id) {
                    if ((decor->unkC -= enemy->unk10) < 0) {
                        decor->unkC = 0;
                    }
                }
                decor->unkE = enemy->id;
                decor->unk10 = enemy->owner;
                if (enemy->unk8 != 0) {
                    enemy->pos.x = shot.x;
                    enemy->pos.z = shot.z;
                    tmp = enemy->pos;
                    fn_1_AE24(enemy, &tmp);
                }
                return 1;
            }
        }
    }
    return 0;
}

// enemy hit test against other attack objects
s32 fn_1_BECC(M519ENEMY *enemy)
{
    M519CIRCLE shot;
    M519CIRCLE other;
    Vec tmp;
    M519ENEMY *target;
    s32 i;

    if (enemy->type == 1) {
        return 0;
    }
    shot.x = enemy->pos.x;
    shot.z = enemy->pos.z;
    shot.r = enemy->scale;
    for (i = 0; i < 0x2C; i++) {
        target = lbl_1_bss_38[i];
        if (target != NULL && enemy->state == 1 && target->active != 0 && target->owner != enemy->owner && target != enemy) {
            other.x = target->pos.x;
            other.z = target->pos.z;
            other.r = target->scale;
            if (fn_1_F860(&shot, &other, 1) != 0) {
                if (enemy->unk8 != 0) {
                    enemy->pos.x = shot.x;
                    enemy->pos.z = shot.z;
                    tmp = enemy->pos;
                    fn_1_AE24(enemy, &tmp);
                }
                return 1;
            }
        }
    }
    return 0;
}

static const s32 lbl_1_rodata_ED0[3][6] = {
    { 0x4D0007, 0x4D0008, 0x4D0009, 0x4D000A, 0x4D000B, 0x4D000C },
    { 0x4D0011, 0x4D0012, 0x4D0013, 0x4D0014, 0x4D0015, 0x4D0016 },
    { 0x4D001B, 0x4D001C, 0x4D001D, 0x4D001E, 0x4D001F, 0x4D0020 },
};
static const s16 lbl_1_rodata_F18[2] = { 140, 100 };
static const s16 lbl_1_rodata_F1C[2] = { 15, 10 };

void fn_1_C248(void);

M519DECOR *fn_1_C058(s16 type)
{
    M519DECOR *decor;
    s32 i;

    decor = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519DECOR), HU_MEMNUM_OVL);
    decor->type = type;
    decor->unkE = -1;
    decor->radius = lbl_1_rodata_F18[type];
    decor->unkC = 1;
    decor->pos.x = 0.0f;
    decor->pos.y = 0.0f;
    decor->pos.z = 0.0f;
    decor->rot.x = 0.0f;
    decor->rot.y = 0.0f;
    decor->rot.z = 0.0f;
    decor->unk30 = 0;
    decor->unk10 = -1;
    decor->state = 0;
    decor->prevState = 0;
    for (i = 0; i < 3; i++) {
        decor->model[i] = Hu3DModelCreateData(lbl_1_rodata_ED0[lbl_1_bss_30][type * 3 + i]);
        Hu3DModelAttrSet(decor->model[i], 1);
        Hu3DModelAttrSet(decor->model[i], 0x4000);
        Hu3DModelLayerSet(decor->model[i], 2);
    }
    decor->process = HuPrcChildCreate(fn_1_C248, 0x900, 0x2000, 0, HuPrcCurrentGet());
    decor->process->property = decor;
    return decor;
}

void fn_1_C248(void)
{
    M519DECOR *decor = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_64[decor->state](decor);
    }
}

void fn_1_C288(M519DECOR *decor, Vec *pos)
{
    s32 i;

    decor->pos = *pos;
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(decor->model[i], pos->x, pos->y, pos->z);
    }
}

void fn_1_C30C(Vec *out, M519DECOR *decor)
{
    *out = decor->pos;
}

void fn_1_C328(M519DECOR *decor, Vec *rot)
{
    s32 i;

    decor->rot = *rot;
    for (i = 0; i < 3; i++) {
        Hu3DModelRotSet(decor->model[i], rot->x, rot->y, rot->z);
    }
}

void fn_1_C3AC(Vec *out, M519DECOR *decor)
{
    *out = decor->rot;
}

void fn_1_C3C8(M519DECOR *decor)
{
    decor->state = 0;
}

void fn_1_C3D4(M519DECOR *decor)
{
    while (1) {
        M519_WAIT(M519DECOR, 1);
    }
}

void fn_1_C464(M519DECOR *decor)
{
    decor->state = 3;
}

void fn_1_C788(M519DECOR *decor, s32 arg);

void fn_1_C470(M519DECOR *decor)
{
    Hu3DModelAttrReset(decor->model[0], 1);
    Hu3DMotionTimeSet(decor->model[0], 0.0f);
    Hu3DModelAttrSet(decor->model[1], 1);
    Hu3DModelAttrSet(decor->model[2], 1);
    while (1) {
        if (decor->unkC <= 0) {
            fn_1_C788(decor, 1);
        }
        M519_WAIT(M519DECOR, 1);
    }
}

void fn_1_C544(M519DECOR *decor)
{
    decor->unkC = lbl_1_rodata_F1C[decor->type];
    decor->state = 1;
}

static const s32 lbl_1_rodata_F20[2] = { 0x719, 0x71A };

void fn_1_C570(M519DECOR *decor)
{
    Vec posB;
    Vec posA;
    Vec posD;
    Vec posC;
    s32 i;
    s16 state;
    s16 prev;
    s32 maxTime;
    Vec *pA;
    Vec *pB;
    Vec *pC;
    Vec *pD;
    M519PLAYER *player;

    if (decor->unk10 != -1) {
        player = lbl_1_bss_F8[decor->unk10];
        posA = decor->pos;
        pA = &posA;
        posB = decor->pos;
        pB = &posB;
        HuAudFXPlayVolPan(lbl_1_rodata_F20[0], fn_1_FE20(1, pB), fn_1_10244(1, pA));
        posC = decor->pos;
        pC = &posC;
        posD = decor->pos;
        pD = &posD;
        HuAudFXPlayVolPan(lbl_1_rodata_F20[1], fn_1_FE20(0xE, pD), fn_1_10244(0xE, pC));
    }
    decor->unk10 = -1;
    Hu3DModelAttrReset(decor->model[1], 0x40000002);
    Hu3DModelAttrReset(decor->model[1], 1);
    Hu3DMotionTimeSet(decor->model[1], 0.0f);
    Hu3DModelAttrSet(decor->model[0], 1);
    Hu3DModelAttrSet(decor->model[2], 1);
    Hu3DModelAttrSet(decor->model[0], 0x40000002);
    Hu3DModelAttrSet(decor->model[2], 0x40000002);
    maxTime = Hu3DMotionMaxTimeGet(decor->model[1]);
    for (i = 0; i < maxTime; i++) {
        HuPrcVSleep();
        state = ((M519DECOR *)HuPrcCurrentGet()->property)->state;
        prev = ((M519DECOR *)HuPrcCurrentGet()->property)->prevState;
        ((M519DECOR *)HuPrcCurrentGet()->property)->prevState = state;
        if (state != prev) {
            return;
        }
    }
    Hu3DModelAttrReset(decor->model[1], 0x40000002);
    decor->state = 3;
}

void fn_1_C788(M519DECOR *decor, s32 arg)
{
    decor->unk30 = arg;
    decor->state = 2;
}

static const s32 lbl_1_rodata_F28[2] = { 0x717, 0x718 };
static const s32 lbl_1_rodata_F30[2] = { 300, 300 };

void fn_1_C798(M519DECOR *decor)
{
    M519CIRCLE shot;
    M519CIRCLE other;
    Vec posB;
    Vec posA;
    Vec posD;
    Vec posC;
    s32 count;
    s16 prev;
    M519PLAYER *player;
    s32 i;
    s32 k;
    s16 state;
    s32 maxTime;
    Vec *pA;
    Vec *pB;
    Vec *pC;
    Vec *pD;

    if (decor->unk10 != -1) {
        player = lbl_1_bss_F8[decor->unk10];
        posA = decor->pos;
        pA = &posA;
        posB = decor->pos;
        pB = &posB;
        HuAudFXPlayVolPan(lbl_1_rodata_F28[0], fn_1_FE20(1, pB), fn_1_10244(1, pA));
        posC = decor->pos;
        pC = &posC;
        posD = decor->pos;
        pD = &posD;
        HuAudFXPlayVolPan(lbl_1_rodata_F28[1], fn_1_FE20(0xE, pD), fn_1_10244(0xE, pC));
    }
    Hu3DModelAttrReset(decor->model[2], 1);
    Hu3DModelAttrReset(decor->model[2], 0x40000002);
    Hu3DMotionTimeSet(decor->model[2], 0.0f);
    Hu3DModelAttrSet(decor->model[0], 1);
    Hu3DModelAttrSet(decor->model[1], 1);
    Hu3DModelAttrSet(decor->model[0], 0x40000002);
    Hu3DModelAttrSet(decor->model[1], 0x40000002);
    maxTime = Hu3DMotionMaxTimeGet(decor->model[1]);
    for (k = 0; k < maxTime; k++) {
        HuPrcVSleep();
        state = ((M519DECOR *)HuPrcCurrentGet()->property)->state;
        prev = ((M519DECOR *)HuPrcCurrentGet()->property)->prevState;
        ((M519DECOR *)HuPrcCurrentGet()->property)->prevState = state;
        if (state != prev) {
            return;
        }
    }
    Hu3DModelAttrSet(decor->model[2], 1);
    Hu3DModelAttrSet(decor->model[2], 0x40000002);
    count = lbl_1_rodata_F30[decor->type];
    for (i = 0; i < count; i++) {
        M519_WAIT(M519DECOR, 1);
    }
    shot.x = decor->pos.x;
    shot.z = decor->pos.z;
    shot.r = 100.0f + decor->radius;
    if (decor->unk30 != 0) {
        while (1) {
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_F8[i];
                if (player != NULL) {
                    other.x = player->pos.x;
                    other.z = player->pos.z;
                    other.r = player->unk70;
                    if (fn_1_F860(&shot, &other, 0) != 0 && lbl_1_bss_0 == 0 && lbl_1_bss_4 == 0) {
                        break;
                    }
                }
            }
            if (i != 4) {
                M519_WAIT(M519DECOR, 1);
            } else {
                decor->unkC = lbl_1_rodata_F1C[decor->type];
                decor->state = 1;
                break;
            }
        }
    } else {
        while (1) {
            M519_WAIT(M519DECOR, 1);
        }
    }
}

void fn_1_CBEC(M519DECOR *decor)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(decor->model[i], 1);
    }
}

M519PART *fn_1_CC44(void)
{
    M519PART *part;
    HU3DMODEL *mdl;
    HU3DPARTICLE *particle;

    part = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519PART), HU_MEMNUM_OVL);
    part->anim = HuSprAnimDataRead(0x4D0045);
    part->model = Hu3DParticleCreate(part->anim, 0x2A);
    Hu3DParticleBlendModeSet(part->model, 1);
    mdl = &Hu3DData[part->model];
    particle = mdl->hookData;
    particle->work = part;
    Hu3DParticleHookSet(part->model, fn_1_CCF4);
    return part;
}

void fn_1_CCF4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    lbl_1_data_74[particleP->dataCnt](particleP->work, modelP, particleP, mtx);
}

void fn_1_CD54(M519PART *part, Vec *pos)
{
    part->pos = *pos;
}

void fn_1_CD70(Vec *out, M519PART *part)
{
    *out = part->pos;
}

void fn_1_CD8C(M519PART *part)
{
    HU3DMODEL *mdl;
    HU3DPARTICLE *particle;

    Hu3DModelAttrSet(part->model, 1);
    mdl = &Hu3DData[part->model];
    particle = mdl->hookData;
    particle->dataCnt = 0;
}

void fn_1_CDF0(M519PART *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
}

void fn_1_CDF4(M519PART *part)
{
    HU3DMODEL *mdl;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    s32 i;

    Hu3DModelAttrReset(part->model, 1);
    mdl = &Hu3DData[part->model];
    particle = mdl->hookData;
    data = particle->data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 0;
        data->parManId = 0;
        data->pos.x = 0.0f;
        data->pos.y = -100.0f;
        data->pos.z = 0.0f;
        data->color.r = 0xFF;
        data->color.g = 0xFF;
        data->color.b = 0xFF;
        data->color.a = 0xFF;
        data->scale = 1.0f;
    }
    particle->dataCnt = 1;
}

void fn_1_CEE4(M519PART *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    for (i = 0, data = particleP->data; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->pos.x = 0.0f;
                data->pos.y = -100.0f;
                data->pos.z = 0.0f;
                break;
            case 1:
                data->color.a = 0x40 - (s32)(4.0f * data->parManId);
                if (data->parManId++ > 0x10) {
                    data->color.a = 0;
                    data->time = 0;
                }
                break;
        }
    }
}

s32 fn_1_CFE8(M519PART *part)
{
    HU3DMODEL *mdl;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    s32 i;

    mdl = &Hu3DData[part->model];
    particle = mdl->hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time = 1;
            data->parManId = 0;
            data->pos.x = part->pos.x;
            data->pos.y = part->pos.y;
            data->pos.z = part->pos.z;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
            data->scale = 5.0f;
            return 1;
        }
    }
    return 0;
}

static const s32 lbl_1_rodata_F44[4][0x12] = {
    { 0x4D004C, 0x4D0049, 0x4D004B, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D0050, 0x4D0051, 0x4D0052, 0x4D0053, 0x4D0054, 0x4D0055, 0x4D0056, 0x4D0057, 0x4D0058, 0x4D0059, 0x4D005A },
    { 0x4D004D, 0x4D0049, 0x4D004B, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D0050, 0x4D0051, 0x4D0052, 0x4D0053, 0x4D0054, 0x4D0055, 0x4D0056, 0x4D0057, 0x4D0058, 0x4D005B, 0x4D005C },
    { 0x4D004E, 0x4D0049, 0x4D004B, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D0050, 0x4D0051, 0x4D0052, 0x4D0053, 0x4D0054, 0x4D0055, 0x4D0056, 0x4D0057, 0x4D0058, 0x4D005B, 0x4D005C },
    { 0x4D004F, 0x4D0049, 0x4D004B, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D004A, 0x4D0050, 0x4D0051, 0x4D0052, 0x4D0053, 0x4D0054, 0x4D0055, 0x4D0056, 0x4D0057, 0x4D0058, 0x4D005B, 0x4D005C },
};

static const M519VEC2 lbl_1_rodata_1064[4][0x12] = {
    {
        { 0.0f, 0.0f }, { -84.0f, -16.0f }, { -32.0f, 0.0f },
        { -84.0f, -16.0f }, { -84.0f, -16.0f }, { -84.0f, -16.0f },
        { -84.0f, -16.0f }, { 111.0f, -3.0f }, { 111.0f, -3.0f },
        { 111.0f, -3.0f }, { 129.0f, -22.0f }, { 129.0f, -22.0f },
        { 129.0f, -22.0f }, { 148.5f, -41.5f }, { 148.5f, -41.5f },
        { 148.5f, -41.5f }, { 24.0f, -28.0f }, { 24.0f, -28.0f },
    },
    {
        { 0.0f, 0.0f }, { -88.0f, -40.0f }, { -14.0f, 78.0f },
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 0.0f, 0.0f }, { -24.0f, -15.0f }, { -24.0f, -15.0f },
        { -24.0f, -15.0f }, { -4.0f, -35.0f }, { -4.0f, -35.0f },
        { -4.0f, -35.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 0.0f, 0.0f }, { 8.0f, -31.0f }, { 8.0f, -31.0f },
    },
    {
        { 0.0f, 0.0f }, { -88.0f, -40.0f }, { -14.0f, 61.0f },
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 0.0f, 0.0f }, { -24.0f, -33.0f }, { -24.0f, -33.0f },
        { -24.0f, -33.0f }, { -4.0f, -52.0f }, { -4.0f, -52.0f },
        { -4.0f, -52.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 0.0f, 0.0f }, { 8.0f, -48.0f }, { 8.0f, -48.0f },
    },
    {
        { 0.0f, 0.0f }, { -88.0f, -40.0f }, { -14.0f, 42.0f },
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 0.0f, 0.0f }, { -24.0f, -49.5f }, { -24.0f, -49.5f },
        { -24.0f, -49.5f }, { -4.0f, -69.0f }, { -4.0f, -69.0f },
        { -4.0f, -69.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 0.0f, 0.0f }, { 8.0f, -64.0f }, { 8.0f, -64.0f },
    },
};

void fn_1_D610(void);

M519PANEL *fn_1_D0BC(s16 type, s16 no)
{
    M519PANEL *panel;
    s32 i;

    panel = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M519PANEL), HU_MEMNUM_OVL);
    panel->type = type;
    panel->unk6 = 0;
    panel->playerNo = no;
    panel->state = 0;
    panel->prevState = 0;
    for (i = 0; i < 0x12; i++) {
        if (lbl_1_rodata_F44[type][i] != -1) {
            panel->spr[i] = espEntry(lbl_1_rodata_F44[type][i], 0, 0);
            espDispOff(panel->spr[i]);
#ifdef TARGET_PC
            if (type == 0) {
                espWsSet(panel->spr[i], PORT_WSA_LEFT);   /* 16:9: the lone player's panel is cut by the left edge of the picture, as in 4:3 */
            }
#endif
        } else {
            panel->spr[i] = -1;
        }
    }
    switch (panel->type) {
        case 0:
            espPriSet(panel->spr[0], 0x3E8);
            espPriSet(panel->spr[1], 0x384);
            espPriSet(panel->spr[2], 0x384);
            espPriSet(panel->spr[3], 0x3B6);
            espPriSet(panel->spr[4], 0x3C0);
            espPriSet(panel->spr[5], 0x3CA);
            espPriSet(panel->spr[6], 0x3D4);
            espPriSet(panel->spr[7], 0x384);
            espPriSet(panel->spr[8], 0x38E);
            espPriSet(panel->spr[9], 0x398);
            espPriSet(panel->spr[10], 0x384);
            espPriSet(panel->spr[11], 0x38E);
            espPriSet(panel->spr[12], 0x398);
            espPriSet(panel->spr[13], 0x384);
            espPriSet(panel->spr[14], 0x38E);
            espPriSet(panel->spr[15], 0x398);
            espPriSet(panel->spr[16], 0x384);
            espPriSet(panel->spr[17], 0x384);
            espScaleSet(panel->spr[7], 0.6f, 0.6f);
            espScaleSet(panel->spr[8], 0.6f, 0.6f);
            espScaleSet(panel->spr[9], 0.6f, 0.6f);
            espScaleSet(panel->spr[10], 0.6f, 0.6f);
            espScaleSet(panel->spr[11], 0.6f, 0.6f);
            espScaleSet(panel->spr[12], 0.6f, 0.6f);
            espScaleSet(panel->spr[13], 0.6f, 0.6f);
            espScaleSet(panel->spr[14], 0.6f, 0.6f);
            espScaleSet(panel->spr[15], 0.6f, 0.6f);
            break;
        case 1:
        case 2:
        case 3:
            espPriSet(panel->spr[0], 0x3E8);
            espPriSet(panel->spr[1], 0x384);
            espPriSet(panel->spr[2], 0x384);
            espPriSet(panel->spr[3], 0x3B6);
            espPriSet(panel->spr[4], 0x3C0);
            espPriSet(panel->spr[5], 0x3CA);
            espPriSet(panel->spr[6], 0x3D4);
            espPriSet(panel->spr[7], 0x384);
            espPriSet(panel->spr[8], 0x38E);
            espPriSet(panel->spr[9], 0x398);
            espPriSet(panel->spr[10], 0x384);
            espPriSet(panel->spr[11], 0x38E);
            espPriSet(panel->spr[12], 0x398);
            espPriSet(panel->spr[16], 0x384);
            espPriSet(panel->spr[17], 0x384);
            espScaleSet(panel->spr[7], 0.6f, 0.6f);
            espScaleSet(panel->spr[8], 0.6f, 0.6f);
            espScaleSet(panel->spr[9], 0.6f, 0.6f);
            espScaleSet(panel->spr[10], 0.35f, 0.35f);
            espScaleSet(panel->spr[11], 0.35f, 0.35f);
            espScaleSet(panel->spr[12], 0.35f, 0.35f);
            espScaleSet(panel->spr[16], 0.58f, 0.58f);
            espScaleSet(panel->spr[17], 0.68f, 0.68f);
            break;
    }
    for (i = 0; i < 0x12; i++) {
        panel->offs[i] = lbl_1_rodata_1064[type][i];
    }
    panel->process = HuPrcChildCreate(fn_1_D610, 0x1000, 0x1800, 0, HuPrcCurrentGet());
    panel->process->property = panel;
    return panel;
}

void fn_1_D610(void)
{
    M519PANEL *panel = HuPrcCurrentGet()->property;

    while (1) {
        lbl_1_data_7C[panel->type][panel->state](panel);
    }
}

void fn_1_D65C(M519PANEL *panel, M519VEC2 *pos)
{
    s32 i;

    panel->pos = *pos;
    for (i = 0; i < 0x12; i++) {
        if (panel->spr[i] != -1) {
            espPosSet(panel->spr[i], pos->x + panel->offs[i].x, pos->y + panel->offs[i].y);
        }
    }
}

M519VEC2 fn_1_D708(M519PANEL *panel)
{
    return panel->pos;
}

void fn_1_D714(M519PANEL *panel)
{
    panel->state = 0;
}

void fn_1_D720(M519PANEL *panel)
{
    while (1) {
        M519_WAIT(M519PANEL, 1);
    }
}

void fn_1_D7B0(M519PANEL *panel)
{
    panel->state = 1;
}

void fn_1_E168(M519PANEL *panel);
void fn_1_E298(M519PANEL *panel);
void fn_1_E2D4(M519PANEL *panel);
void fn_1_E714(M519PANEL *panel);
void fn_1_EA10(M519PANEL *panel);
void fn_1_EE8C(M519PANEL *panel);
void fn_1_F104(M519PANEL *panel);

void fn_1_D7BC(M519PANEL *panel)
{
    M519VEC2 base;
    M519VEC2 cur;
    M519VEC2 tmp;
    M519VEC2 tmp2;
    M519PLAYER *player;
    f32 ang;
    f32 s;
    s32 t;
    s32 t2;

    player = lbl_1_bss_F8[panel->playerNo];
    base = panel->pos;
    espDispOn(panel->spr[0]);
    for (t = 1; t <= 0x3C; t++) {
        ang = 0.016666668f * t;
        cur.x = base.x;
        cur.y = base.y - 100.0 * sin(M_PI * (90.0f * ang) / 180.0);
        tmp = cur;
        fn_1_D65C(panel, &tmp);
        M519_WAIT(M519PANEL, 1);
    }
    base.y -= 100.0f;
    tmp2 = base;
    fn_1_D65C(panel, &tmp2);
    espDispOn(panel->spr[2]);
    espDispOn(panel->spr[1]);
    espDispOn(panel->spr[3]);
    espDispOn(panel->spr[4]);
    espDispOn(panel->spr[5]);
    espDispOn(panel->spr[6]);
    espDispOn(panel->spr[7]);
    espDispOn(panel->spr[8]);
    espDispOn(panel->spr[9]);
    espDispOn(panel->spr[10]);
    espDispOn(panel->spr[11]);
    espDispOn(panel->spr[12]);
    espDispOn(panel->spr[13]);
    espDispOn(panel->spr[14]);
    espDispOn(panel->spr[15]);
    espDispOn(panel->spr[16]);
    fn_1_E298(panel);
    fn_1_E2D4(panel);
    fn_1_E714(panel);
    for (t2 = 1; t2 <= 0x64; t2++) {
        ang = 0.01f * t2;
        s = sin(M_PI * (90.0f * ang) / 180.0);
        espScaleSet(panel->spr[2], 108.0f * s, 0.8f);
        espTPLvlSet(panel->spr[2], 0.8f * s);
        espTPLvlSet(panel->spr[7], s);
        espTPLvlSet(panel->spr[8], 0.0f);
        espTPLvlSet(panel->spr[9], 0.0f);
        espTPLvlSet(panel->spr[10], s);
        espTPLvlSet(panel->spr[11], 0.0f);
        espTPLvlSet(panel->spr[12], 0.0f);
        espTPLvlSet(panel->spr[13], s);
        espTPLvlSet(panel->spr[14], 0.0f);
        espTPLvlSet(panel->spr[15], 0.0f);
        espTPLvlSet(panel->spr[16], 0.2f * s);
        espZRotSet(panel->spr[1], 720.0f * s);
        espTPLvlSet(panel->spr[1], 0.5f * s);
        for (t = 0; t < 4; t++) {
            espTPLvlSet(panel->spr[3 + t], s);
        }
        M519_WAIT(M519PANEL, 1);
    }
    fn_1_E168(panel);
}

void fn_1_DD08(M519PANEL *panel)
{
    M519VEC2 base;
    M519VEC2 cur;
    M519VEC2 tmp;
    M519VEC2 tmp2;
    M519PLAYER *player;
    f32 ang;
    f32 s;
    s32 t;

    player = lbl_1_bss_F8[panel->playerNo];
    base = panel->pos;
    espDispOn(panel->spr[0]);
    for (t = 1; t <= 0x3C; t++) {
        ang = 0.016666668f * t;
        cur.x = base.x - 96.0 * sin(M_PI * (90.0f * ang) / 180.0);
        cur.y = base.y;
        tmp = cur;
        fn_1_D65C(panel, &tmp);
        M519_WAIT(M519PANEL, 1);
    }
    base.x -= 96.0f;
    tmp2 = base;
    fn_1_D65C(panel, &tmp2);
    espDispOn(panel->spr[7]);
    espDispOn(panel->spr[8]);
    espDispOn(panel->spr[9]);
    espDispOn(panel->spr[2]);
    espDispOn(panel->spr[16]);
    for (t = 1; t <= 0x64; t++) {
        ang = 0.01f * t;
        s = sin(M_PI * (90.0f * ang) / 180.0);
        espTPLvlSet(panel->spr[7], s);
        espTPLvlSet(panel->spr[8], 0.0f);
        espTPLvlSet(panel->spr[9], 0.0f);
        espTPLvlSet(panel->spr[10], s);
        espTPLvlSet(panel->spr[11], 0.0f);
        espTPLvlSet(panel->spr[12], 0.0f);
        espTPLvlSet(panel->spr[16], 0.2f * s);
        espZRotSet(panel->spr[2], -90.0f);
        espScaleSet(panel->spr[2], 72.0f * s, 0.8f);
        espTPLvlSet(panel->spr[2], 0.8f * s);
        M519_WAIT(M519PANEL, 1);
    }
    fn_1_E168(panel);
}

void fn_1_E168(M519PANEL *panel)
{
    panel->state = 2;
}

void fn_1_E174(M519PANEL *panel)
{
    M519VEC2 pos;

    while (1) {
        fn_1_E298(panel);
        fn_1_E2D4(panel);
        fn_1_E714(panel);
        fn_1_EA10(panel);
        pos = panel->pos;
        fn_1_D65C(panel, &pos);
        M519_WAIT(M519PANEL, 1);
    }
}

void fn_1_E298(M519PANEL *panel)
{
    espZRotSet(panel->spr[1], 0.0f);
}

void fn_1_E2D4(M519PANEL *panel)
{
    M519CIRCLE a;
    M519CIRCLE b;
    Vec rotMe;
    Vec rotOther;
    Vec posMe;
    Vec posOther;
    M519VEC2 off;
    M519VEC2 delta;
    f32 ang;
    f32 dist;
    s32 i;
    s16 spr;
    s32 idx;
    M519PLAYER *p1;
    M519PLAYER *p2;
    M519PLAYER *p3;
    M519PLAYER *p4;
    M519PLAYER *p5;
    s32 hidden;

    a.x = 0.0f;
    a.z = 0.0f;
    a.r = 30.0f;
    p1 = lbl_1_bss_F8[panel->playerNo];
    posMe = p1->pos;
    p2 = lbl_1_bss_F8[panel->playerNo];
    rotMe = p2->rot;
    for (i = 0; i < 4; i++) {
        if (i != panel->playerNo) {
            p3 = lbl_1_bss_F8[i];
            posOther = p3->pos;
            p4 = lbl_1_bss_F8[i];
            rotOther = p4->rot;
            delta.x = posOther.x - posMe.x;
            delta.y = posOther.z - posMe.z;
            ang = 180.0 + 180.0 * (atan2(delta.x, delta.y) / M_PI);
            dist = sqrtf(delta.x * delta.x + delta.y * delta.y);
            off.x = 0.015f * dist * sin(M_PI * (ang - rotMe.y) / 180.0);
            off.y = 0.015f * dist * cos(M_PI * (ang - rotMe.y) / 180.0);
            b.x = off.x;
            b.z = -off.y;
            b.r = 4.0f;
            off.x -= 84.0f;
            off.y -= 16.0f;
            idx = i + 3;
            panel->offs[idx] = off;
            spr = panel->spr[idx];
            p5 = lbl_1_bss_F8[i];
            if (p5->unk30 == 0) {
                hidden = 1;
            } else {
                hidden = 0;
            }
            if (hidden == 0 && fn_1_F860(&a, &b, 0) != 0) {
                espZRotSet(spr, rotMe.y - rotOther.y);
                espDispOn(spr);
            } else {
                espDispOff(spr);
            }
        }
    }
}

void fn_1_E714(M519PANEL *panel)
{
    M519PLAYER *player;
    f32 scale;
    f32 absSpeed;
    f32 limit;
    s16 lvl;

    player = lbl_1_bss_F8[panel->playerNo];
    espScaleSet(panel->spr[2], 108.0f * ((1.0f / player->unk34) * player->unk32), 0.8f);
    if (player->unk32 > player->unk30) {
        player->unk32--;
    } else if (player->unk32 < player->unk30) {
        player->unk32++;
    }
    if (player->unk64 < 0.0f) {
        absSpeed = -player->unk64;
    } else {
        absSpeed = player->unk64;
    }
    scale = 56.0f * absSpeed;
    espTPLvlSet(panel->spr[14], (1.0f / scale) * player->unk50);
    espTPLvlSet(panel->spr[15], (1.0f / scale) * player->unk50);
    espTPLvlSet(panel->spr[8], 0.125f * player->unk2E);
    espTPLvlSet(panel->spr[9], 0.125f * player->unk2E);
    if (player->unk68 > 10.0f) {
        limit = 10.0f;
    } else {
        limit = player->unk68;
    }
    lvl = limit;
    espTPLvlSet(panel->spr[11], 0.1f * lvl);
    espTPLvlSet(panel->spr[12], 0.1f * lvl);
}

void fn_1_EA10(M519PANEL *panel)
{
    M519PLAYER *player;
    s16 mode;
    s16 mode2;

    player = lbl_1_bss_F8[panel->playerNo];
    espDispOff(panel->spr[16]);
    espDispOff(panel->spr[17]);
    if (player->unk38 > 0) {
        do {
            if (player->unk38 > 0) {
                if (player->unk38 >= 0x5A) {
                    mode = 2;
                    break;
                } else if (player->unk38 > 0x28) {
                    mode = 1;
                    break;
                }
            } else if (player->unk36 > 0) {
                if (player->unk36 >= 0x5A) {
                    mode = 2;
                    break;
                } else if (player->unk36 > 0x28) {
                    mode = 1;
                    break;
                }
            }
            mode = 0;
        } while (0);
        switch (mode) {
            case 0:
                espDispOn(panel->spr[17]);
                espTPLvlSet(panel->spr[17], 0.2f + 0.008888889f * player->unk38);
                break;
            case 1:
                if ((player->unk38 / 4) % 2 == 0) {
                    espDispOn(panel->spr[17]);
                    espTPLvlSet(panel->spr[17], 1.0f);
                }
                break;
            case 2:
                if ((player->unk38 / 2) % 2 == 0) {
                    espDispOn(panel->spr[17]);
                    espTPLvlSet(panel->spr[17], 1.0f);
                }
                break;
        }
    } else {
        do {
            if (player->unk38 > 0) {
                if (player->unk38 >= 0x5A) {
                    mode2 = 2;
                    break;
                } else if (player->unk38 > 0x28) {
                    mode2 = 1;
                    break;
                }
            } else if (player->unk36 > 0) {
                if (player->unk36 >= 0x5A) {
                    mode2 = 2;
                    break;
                } else if (player->unk36 > 0x28) {
                    mode2 = 1;
                    break;
                }
            }
            mode2 = 0;
        } while (0);
        switch (mode2) {
            case 0:
                espDispOn(panel->spr[16]);
                espTPLvlSet(panel->spr[16], 0.2f + 0.008888889f * player->unk36);
                break;
            case 1:
                if ((player->unk36 / 4) % 2 == 0) {
                    espDispOn(panel->spr[16]);
                    espTPLvlSet(panel->spr[16], 1.0f);
                }
                break;
            case 2:
                if ((player->unk36 / 2) % 2 == 0) {
                    espDispOn(panel->spr[16]);
                    espTPLvlSet(panel->spr[16], 1.0f);
                }
                break;
        }
    }
}

void fn_1_ED78(M519PANEL *panel)
{
    M519VEC2 pos;

    while (1) {
        fn_1_EE8C(panel);
        fn_1_F104(panel);
        pos = panel->pos;
        fn_1_D65C(panel, &pos);
        M519_WAIT(M519PANEL, 1);
    }
}

void fn_1_EE8C(M519PANEL *panel)
{
    M519PLAYER *player;
    f32 limit;
    s16 lvl;

    player = lbl_1_bss_F8[panel->playerNo];
    espZRotSet(panel->spr[2], -90.0f);
    espScaleSet(panel->spr[2], 72.0f * ((1.0f / player->unk34) * player->unk32), 0.8f);
    if (player->unk32 > player->unk30) {
        player->unk32--;
    } else if (player->unk32 < player->unk30) {
        player->unk32++;
    }
    espTPLvlSet(panel->spr[8], 0.125f * player->unk2E);
    espTPLvlSet(panel->spr[9], 0.125f * player->unk2E);
    if (player->unk68 > 10.0f) {
        limit = 10.0f;
    } else {
        limit = player->unk68;
    }
    lvl = limit;
    espTPLvlSet(panel->spr[11], 0.1f * lvl);
    espTPLvlSet(panel->spr[12], 0.1f * lvl);
}

void fn_1_F104(M519PANEL *panel)
{
    M519PLAYER *player;
    s16 mode;

    player = lbl_1_bss_F8[panel->playerNo];
    espDispOff(panel->spr[16]);
    espDispOff(panel->spr[17]);
    do {
        if (player->unk38 > 0) {
            if (player->unk38 >= 0x5A) {
                mode = 2;
                break;
            } else if (player->unk38 > 0x28) {
                mode = 1;
                break;
            }
        } else if (player->unk36 > 0) {
            if (player->unk36 >= 0x5A) {
                mode = 2;
                break;
            } else if (player->unk36 > 0x28) {
                mode = 1;
                break;
            }
        }
        mode = 0;
    } while (0);
    switch (mode) {
        case 0:
            espDispOn(panel->spr[16]);
            espTPLvlSet(panel->spr[16], 0.2f + 0.008888889f * player->unk38);
            break;
        case 1:
            if ((player->unk38 / 4) % 2 == 0) {
                espDispOn(panel->spr[16]);
                espTPLvlSet(panel->spr[16], 1.0f);
            }
            break;
        case 2:
            if ((player->unk38 / 2) % 2 == 0) {
                espDispOn(panel->spr[17]);
                espTPLvlSet(panel->spr[17], 1.0f);
            }
            break;
    }
}

void fn_1_F2DC(M519PANEL *panel)
{
    panel->state = 3;
}

void fn_1_F2E8(M519PANEL *panel)
{
    M519VEC2 base;
    M519VEC2 cur;
    M519VEC2 tmp;
    M519VEC2 tmp2;
    M519PLAYER *player;
    f32 ang;
    s32 t;

    player = lbl_1_bss_F8[panel->playerNo];
    base = panel->pos;
    for (t = 1; t <= 0x78; t++) {
        ang = 0.008333334f * t;
        cur.x = base.x;
        cur.y = base.y + 100.0 * sin(M_PI * (90.0f * ang) / 180.0);
        tmp = cur;
        fn_1_D65C(panel, &tmp);
        M519_WAIT(M519PANEL, 1);
    }
    base.y += 104.0f;
    tmp2 = base;
    fn_1_D65C(panel, &tmp2);
    panel->state = 0;
}

void fn_1_F568(M519PANEL *panel)
{
    M519VEC2 base;
    M519VEC2 cur;
    M519VEC2 tmp;
    M519VEC2 tmp2;
    M519PLAYER *player;
    f32 ang;
    s32 t;

    player = lbl_1_bss_F8[panel->playerNo];
    base = panel->pos;
    espDispOn(panel->spr[0]);
    for (t = 1; t <= 0x78; t++) {
        ang = 0.008333334f * t;
        cur.x = base.x + 96.0 * sin(M_PI * (90.0f * ang) / 180.0);
        cur.y = base.y;
        tmp = cur;
        fn_1_D65C(panel, &tmp);
        M519_WAIT(M519PANEL, 1);
    }
    base.x += 96.0f;
    tmp2 = base;
    fn_1_D65C(panel, &tmp2);
    panel->state = 0;
}

void fn_1_F7F0(M519PANEL *panel)
{
    s32 i;

    for (i = 0; i < 0x12; i++) {
        if (panel->spr[i] != -1) {
            espDispOff(panel->spr[i]);
        }
    }
    panel->state = 0;
}

// circle test: push circle a out of circle b
s32 fn_1_F860(M519CIRCLE *a, M519CIRCLE *b, s32 push)
{
    f32 dx;
    f32 dz;
    f32 sum;
    f32 dist;

    dx = a->x - b->x;
    dz = a->z - b->z;
    sum = a->r + b->r;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist < sum) {
        if (dist == 0.0f) {
            dx = 0.0f;
            dz = -1.0f;
        } else {
            dx = dx / dist;
            dz = dz / dist;
        }
        if (push != 0) {
            a->x = b->x + dx * sum;
            a->z = b->z + dz * sum;
        }
        return 1;
    }
    return 0;
}

// circle test: keep circle a inside circle b
s32 fn_1_FA6C(M519CIRCLE *a, M519CIRCLE *b, s32 push)
{
    f32 dx;
    f32 dz;
    f32 sum;
    f32 dist;

    dx = a->x - b->x;
    dz = a->z - b->z;
    sum = b->r - a->r;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > sum) {
        if (dist == 0.0f) {
            dx = 0.0f;
            dz = -1.0f;
        } else {
            dx = dx / dist;
            dz = dz / dist;
        }
        if (push != 0) {
            a->x = b->x + dx * sum;
            a->z = b->z + dz * sum;
        }
        return 1;
    }
    return 0;
}

f32 fn_1_FC78(f32 start, f32 end, f32 t)
{
    f32 diff;
    f32 result;

    diff = fmod(end - start, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    result = fmod(start + diff * t, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

// rumble: mode 0 = short, 1 = light, 2 = strong
void fn_1_FD7C(s16 playerNo, s16 mode, s16 time)
{
    switch (mode) {
        case 0:
            omVibrate(playerNo, time, 6, 6);
            break;
        case 1:
            omVibrate(playerNo, time, 4, 2);
            break;
        case 2:
            omVibrate(playerNo, time, 0xC, 0);
            break;
    }
}

// sound volume for a source at pos, as seen from the cameras selected by camMask
s16 fn_1_FE20(u16 camMask, Vec *pos)
{
    OMCAMERAVIEW *view;
    HU3DCAMERA *camera;
    f32 ang;
    f32 dx;
    f32 dz;
    f32 absAng;
    s16 best;
    s16 vol;
    s32 i;

    best = 0;
    for (i = 0; i < 4; i++) {
        if ((camMask & lbl_1_rodata_10[i]) != 0) {
            view = &lbl_1_bss_108[i];
            camera = &Hu3DCamera[i];
            ang = (180.0 + 180.0 * (atan2(camera->pos.x - pos->x, camera->pos.z - pos->z) / M_PI)) - (180.0f + view->rot.y);
            if (ang < 0.0f) {
                ang = 360.0f + ang;
            }
            if (ang >= 360.0f) {
                ang -= 360.0f;
            }
            if (ang >= 180.0f) {
                ang -= 360.0f;
            }
            ang = -ang;
            if (ang < 0.0f) {
                absAng = -ang;
            } else {
                absAng = ang;
            }
            if (absAng < 30.0f) {
                dx = M519_ABS(camera->pos.x - pos->x);
                dz = M519_ABS(camera->pos.z - pos->z);
                vol = 127.0f - 0.016666668f * (4800.0f - sqrtf(dx * dx + dz * dz));
                if (best < vol) {
                    best = vol;
                }
            }
        }
    }
    if (best < 0) {
        best = 0;
    }
    if (best > 0x7F) {
        best = 0x7F;
    }
    return best;
}

// stereo pan for a source at pos, as seen from the cameras selected by camMask
s16 fn_1_10244(u16 camMask, Vec *pos)
{
    OMCAMERAVIEW *view;
    HU3DCAMERA *camera;
    f32 ang;
    f32 dx;
    f32 dz;
    s16 sum;
    s32 i;
    s32 count;
    s32 cond;
    s32 avg;

    sum = 0;
    count = 0;
    for (i = 0; i < 4; i++) {
        if ((camMask & lbl_1_rodata_10[i]) != 0) {
            view = &lbl_1_bss_108[i];
            camera = &Hu3DCamera[i];
            ang = (180.0 + 180.0 * (atan2(camera->pos.x - pos->x, camera->pos.z - pos->z) / M_PI)) - (180.0f + view->rot.y);
            if (ang < 0.0f) {
                ang = 360.0f + ang;
            }
            if (ang >= 360.0f) {
                ang -= 360.0f;
            }
            if (ang >= 180.0f) {
                ang -= 360.0f;
            }
            ang = -ang;
            // ORIGINAL BUG: the abs is applied to the comparison result, not to the angle
            if ((ang < 30.0f) < 0.0f) {
                cond = -(ang < 30.0f);
            } else {
                cond = (ang < 30.0f);
            }
            if (cond != 0) {
                dx = M519_ABS(camera->pos.x - pos->x);
                dz = M519_ABS(camera->pos.z - pos->z);
                if (i == 0) {
                    sum = sum + (32.0f + 0.53333336f * (30.0f + ang));
                } else {
                    sum = sum + (96.0f - 0.53333336f * (30.0f + ang));
                }
                count++;
            }
        }
    }
    if (count > 0) {
        avg = sum / count;
    } else {
        avg = 0x40;
    }
    sum = avg;
    if (sum < 0x20) {
        sum = 0x20;
    }
    if (sum > 0x60) {
        sum = 0x60;
    }
    return sum;
}

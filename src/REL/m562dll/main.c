#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "math.h"
#include "string.h"

#include "REL/m562dll.h"
#include "REL/m562dll/main.h"

// Views of sub-objects that belong to other units (TODO(shared header): m562dll.h)
typedef struct M562MainBack_s {
    /* 0x00 */ char unk0[0xC];
    /* 0x0C */ s16 mdl0C;
    /* 0x0E */ s16 mdl0E;
    /* 0x10 */ s16 mdl10;
    /* 0x12 */ s16 mdl12;
    /* 0x14 */ s16 mdl14;
    /* 0x16 */ char unk16[4];
    /* 0x1A */ s16 mdl1A;
    /* 0x1C */ s16 mdl1C;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s16 mdl20;
} M562MainBack;

typedef struct M562MainFireObj_s {
    /* 0x00 */ char unk0[0x10];
    /* 0x10 */ u16 state;
    /* 0x12 */ char unk12[0x6A];
} M562MainFireObj; // size 0x7C

typedef struct M562MainFire_s {
    /* 0x0000 */ char unk0[4];
    /* 0x0004 */ s32 unk4;
    /* 0x0008 */ s32 unk8;
    /* 0x000C */ M562MainFireObj obj[0x23];
    /* 0x1100 */ s16 life;
} M562MainFire;

typedef struct M562MainFirering_s {
    /* 0x00 */ char unk0[4];
    /* 0x04 */ u16 state;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ char unkA[6];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[0x20];
    /* 0x38 */ float ring0Y;
    /* 0x3C */ char unk3C[0x30];
    /* 0x6C */ float ring1Y;
    /* 0x70 */ char unk70[0x30];
    /* 0xA0 */ float ring2Y;
    /* 0xA4 */ char unkA4[0x28];
    /* 0xCC */ s32 sndId;
} M562MainFirering;

typedef struct M562MainMecha_s {
    /* 0x00 */ char unk0[4];
    /* 0x04 */ s32 unk4;
} M562MainMecha;

typedef struct M562MainKoopa_s {
    /* 0x00 */ char unk0[4];
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 step;
    /* 0x08 */ char unk8[0xC];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ char unk20[0x2A];
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s32 unk4C;
} M562MainKoopa;

typedef struct M562MainBossObj_s {
    /* 0x00 */ char unk0[4];
    /* 0x04 */ u16 state;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ char unkA[6];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char unk14[0x60];
} M562MainBossObj; // size 0x74, starts 4 bytes into a 0x78 element

typedef struct M562MainBossElem_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ M562MainBossObj sub;
} M562MainBossElem; // size 0x78

typedef struct M562MainBoss_s {
    /* 0x000 */ char unk0[0x10];
    /* 0x010 */ s32 unk10;
    /* 0x014 */ char unk14[4];
    /* 0x018 */ s16 life;
    /* 0x01A */ char unk1A[2];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ char unk20[0x104];
    /* 0x124 */ s16 unk124;
    /* 0x126 */ s16 unk126;
    /* 0x128 */ char unk128[0xE];
    /* 0x136 */ s16 mdl136;
    /* 0x138 */ char unk138[0x14];
    /* 0x14C */ M562MainBossElem elem[5];
    /* 0x3A4 */ char unk3A4[0x50];
    /* 0x3F4 */ s32 sndId;
} M562MainBoss;

typedef struct M562MainFade_s {
    /* 0x0 */ M562Work *work;
    /* 0x4 */ s16 mdl4;
    /* 0x6 */ s16 mot6;
    /* 0x8 */ s16 mdl8;
    /* 0xA */ char unkA[2];
} M562MainFade; // size 0xC

#define M562_W32(w, off) (*(s32 *)((char *)(w) + (off)))
#define M562_BOSS_AREA(w) ((char *)(w) + 0x3C4)

// TODO(shared header): prototypes of other units of this module
void fn_1_22690(M562Light *light);
void fn_1_3808(void *back, M562Work *work);
void fn_1_41B4(void *back);
void fn_1_427C(void *back);
void fn_1_5688(M562Stage *stage, M562Work *work);
void fn_1_5BE4(M562Stage *stage);
void fn_1_5CAC(M562Stage *stage);
void fn_1_508C(s16 layerNo);
void fn_1_6B28(M562Player *player, s16 playerNo, M562Work *work);
void fn_1_6FBC(M562Player *player);
void fn_1_7174(M562Player *player);
void fn_1_B2E0(void *koopa, M562Work *work);
void fn_1_B4F8(void *koopa);
void fn_1_B578(void *koopa);
void fn_1_F784(void *boss, M562Work *work);
void fn_1_10018(void *boss);
void fn_1_11054(void *boss);
void fn_1_13CFC(void *fire, M562Work *work);
void fn_1_140E4(void *fire);
void fn_1_14190(void *fire);
void fn_1_162A0(void *fireObj);
void fn_1_177EC(void *mecha, M562Work *work);
void fn_1_17984(void *mecha);
void fn_1_17A28(void *mecha);
void fn_1_18E88(void *firering, M562Work *work);
void fn_1_18F5C(void *firering);
void fn_1_18FC8(void *firering);
void fn_1_23ECC(M562Gauge *gauge, s32 arg1, s32 arg2, s32 arg3, M562Work *work);
void fn_1_24178(M562Gauge *gauge);
void fn_1_241EC(M562Gauge *gauge);
s32 fn_1_2446C(M562Work *work);
s32 fn_1_252B4(M562Work *work);
s32 fn_1_260B8(M562Work *work);
s32 fn_1_27950(M562Work *work);
s32 fn_1_280C8(M562Work *work);
s32 fn_1_29DF8(M562Work *work);
void fn_1_2DB24(void);
void fn_1_2DB74(void);
void fn_1_2EB08(void);
void fn_1_83C(s32 seNo);
void fn_1_864(s32 seNo, s32 speed);
void fn_1_8C4(Vec *pos, Vec *heading, float sndDist, float sndSpeed);

void fn_1_10A4(M562MainFade *fade, M562Work *work);
void fn_1_12E0(M562MainFade *fade);
s32 fn_1_14A4(M562Work *work);

Vec lbl_1_data_30 = { 0.0f, 3000.0f, 100.0f };
Vec lbl_1_data_3C = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_48 = { 0.0f, 0.0f, 0.0f };

u16 lbl_1_bss_8;
u16 lbl_1_bss_A;
u16 lbl_1_bss_C;
GXColor lbl_1_bss_E[0x100];
GXColor lbl_1_bss_40E[0x100];
GXColor lbl_1_bss_80E[0x100];
// lbl_1_bss_C10: triangles, lbl_1_bss_3C10: crosses, lbl_1_bss_6010: lines
typedef struct M562DbgQuad_s {
    Vec p[4];
} M562DbgQuad; // size 0x30

typedef struct M562DbgTri_s {
    Vec p[3];
} M562DbgTri; // size 0x24

typedef struct M562DbgLine_s {
    Vec p[2];
} M562DbgLine; // size 0x18

M562DbgQuad lbl_1_bss_C10[0x100];
M562DbgTri lbl_1_bss_3C10[0x100];
M562DbgLine lbl_1_bss_6010[0x100];

void fn_1_AC4(M562Work *work, OMOBJMAN *objman)
{
    HuVec2f size;
    Vec v48c;

    memset(work, 0, 0x28B4);
    work->objman = objman;
    work->unk14 = 0x5DC;
    work->unk28A0 = -1;
    work->bgmStream = -1;
    work->unk28AC = -1;
    work->dif = (GwPlayerConf[0].dif == 3) ? 0 : ((GwPlayerConf[0].dif == 2) ? 1 : ((GwPlayerConf[0].dif == 1) ? 2 : 3));
    fn_1_2253C(&work->light, work);
    fn_1_20CE0(&work->camera[1], 1, 1, work);
    work->camera[1].pos = (Vec){ 0.0f, 2250.0f, -500.0f };
    work->camera[1].posGoal = work->camera[1].pos;
    work->camera[1].look = (Vec){ 0.0f, 2277.0f, -1100.0f };
    work->camera[1].lookGoal = work->camera[1].look;
    fn_1_20CE0(&work->camera[0], 2, 1, work);
    work->camera[0].pos = (Vec){ 0.0f, 1000.0f, 1400.0f };
    work->camera[0].posGoal = work->camera[0].pos;
    work->camera[0].look = (Vec){ 0.0f, 100.0f, -200.0f };
    work->camera[0].lookGoal = work->camera[0].look;
    v48c = (Vec){ 0.0f, 0.0f, -1.0f };
    fn_1_8C4(&work->camera[0].pos, &v48c, 30000.0f, 1000.0f);
    work->camera[0].step = 0;
    work->camera[0].mode = 2;
    fn_1_6B28(&work->player, 0, work);
    CharEffectLayerSet(4);
    fn_1_3808(&work->back, work);
    fn_1_5688(&work->stageTiles, work);
    Hu3DShadowCreate(45.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowSizeSet(240);
    Hu3DShadowPosSet(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48);
    fn_1_13CFC(work->fire, work);
    ((M562MainFire *)work->fire)->unk4 = 1;
    fn_1_B2E0(&work->koopa, work);
    fn_1_18E88(work->firering, work);
    ((M562MainFirering *)work->firering)->unk10 = 0;
    Hu3DLayerHookSet(0xF, fn_1_508C);
    work->texBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, 4, 0, 0), HU_MEMNUM_OVL);
    work->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x75006D, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_177EC(work->mecha, work);
    ((M562MainMecha *)work->mecha)->unk4 = 0;
    fn_1_23ECC(&work->gauge[0], work->player.unk18, work->player.unk8C, 0, work);
    fn_1_23ECC(&work->gauge[1], 0xF, ((M562MainBoss *)M562_BOSS_AREA(work))->life, 1, work);
    work->gauge[0].show = 1;
    work->gauge[1].show = 0;
    HuWinInit(1);
    HuWinMesMaxSizeBetGet(&size, 0x110000, 0x110001);
    work->winId = HuWinExCreate(-10000.0f, 350.0f, size.x, size.y, -1);
    fn_1_10A4((M562MainFade *)work->unk2858, work);
    fn_1_2DB24();
    fn_1_2EB08();
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    Hu3DNoSyncSet(1);
    fn_1_1330(work, 0);
    m562CtrlNo = 1;
}

void fn_1_FB0(M562Work *work)
{
    fn_1_2DB74();
    fn_1_12E0((M562MainFade *)work->unk2858);
    HuWinExClose(*(s16 *)&work->winId);
    HuWinExKill(*(s16 *)&work->winId);
    fn_1_24178(&work->gauge[0]);
    fn_1_17984(work->mecha);
    if (M562_W32(work, 0x289C) == 0) {
        fn_1_140E4(work->fire);
        fn_1_B4F8(&work->koopa);
        fn_1_18F5C(work->firering);
        HuMemDirectFree(work->texBuf);
        work->texBuf = NULL;
    }
    else {
        fn_1_10018(M562_BOSS_AREA(work));
    }
    fn_1_6FBC(&work->player);
    fn_1_5BE4(&work->stageTiles);
    fn_1_41B4(&work->back);
    fn_1_2102C(&work->camera[1]);
    fn_1_2102C(&work->camera[0]);
    fn_1_22620(&work->light);
    if (work->unk28A0 >= 0) {
        GameMesKill(work->unk28A0);
    }
    GameMesClose();
    memset(work, 0, 0x28B4);
    HuAudAllStop();
}

void fn_1_10A4(M562MainFade *fade, M562Work *work)
{
    s16 mdl;
    M562Work *w;
    M562Camera *camera;

    w = work;
    camera = &w->camera[0];
    memset(fade, 0, sizeof(M562MainFade));
    fade->work = work;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x750021, HU_MEMNUM_OVL, HEAP_MODEL));
    fade->mdl4 = mdl;
    Hu3DModelScaleSet(mdl, 15.0f, 15.0f, 15.0f);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    fade->mot6 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750056, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(mdl, 9.16f);
    Hu3DMotionSet(mdl, fade->mot6);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x750027, HU_MEMNUM_OVL, HEAP_MODEL));
    fade->mdl8 = mdl;
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
}

void fn_1_12E0(M562MainFade *fade)
{
    Hu3DModelKill(fade->mdl8);
    Hu3DMotionKill(fade->mot6);
    Hu3DModelKill(fade->mdl4);
    memset(fade, 0, sizeof(M562MainFade));
}

s32 fn_1_1330(M562Work *work, s32 arg)
{
    s32 ret = 0;

    ret = fn_1_14A4(work);
    if (ret != 0 && *(u16 *)&work->mode == 4) {
        work->unk22 = 0;
    }
    fn_1_22690(&work->light);
    fn_1_2105C(&work->camera[0]);
    fn_1_2105C(&work->camera[1]);
    fn_1_427C(&work->back);
    fn_1_5CAC(&work->stageTiles);
    if (M562_W32(work, 0x289C) == 0) {
        fn_1_14190(work->fire);
        fn_1_B578(&work->koopa);
        fn_1_18FC8(work->firering);
    }
    else {
        fn_1_11054(M562_BOSS_AREA(work));
    }
    fn_1_17A28(work->mecha);
    fn_1_7174(&work->player);
    work->gauge[0].target = work->player.unk8C;
    work->gauge[1].target = ((M562MainBoss *)M562_BOSS_AREA(work))->life;
    fn_1_241EC(&work->gauge[0]);
    fn_1_241EC(&work->gauge[1]);
    if (work->player.unk8C <= 0) {
        if (work->timer) {
            M562_TIMER_KILL(work);
        }
        work->unk22 = 1;
        ret = 1;
    }
    if (MgSeqModeGet() == 5 && work->unk14 != 0) {
        work->unk14--;
    }
    work->frameCnt++;
    return ret;
}

typedef struct M562MainRing_s {
    /* 0x00 */ char unk0[0x20];
    /* 0x20 */ float y;
    /* 0x24 */ char unk24[0x10];
} M562MainRing; // size 0x34

s32 fn_1_14A4(M562Work *work)
{
    M562MainFire *fire;
    M562MainFirering *firering;
    M562MainRing *ring0;
    M562MainRing *ring1;
    M562MainRing *ring2;
    M562MainKoopa *koopa;
    M562MainBoss *boss;
    s32 ret;
    float t;

    fire = (M562MainFire *)work->fire;
    firering = (M562MainFirering *)work->firering;
    ring0 = (M562MainRing *)((char *)firering + 0x18);
    ring1 = (M562MainRing *)((char *)firering + 0x4C);
    ring2 = (M562MainRing *)((char *)firering + 0x80);
    koopa = (M562MainKoopa *)&work->koopa;
    boss = (M562MainBoss *)M562_BOSS_AREA(work);
    ret = 0;
    switch (work->stage) {
        case 0:
            break;
        case 5:
            break;
        case 1:
            if (fire->life <= 0) {
                ret = 1;
            }
            break;
        case 2:
            if (firering->state >= 2 && !work->timer) {
                work->timer = MgTimerCreate(0);
                MgTimerParamSet(work->timer, 0x708, 0, 0);
                MgTimerPosSet(work->timer, 525.0f, 64.0f);
            }
            if (firering->state == 4) {
                if (work->timer) {
                    M562_TIMER_KILL(work);
                }
                if (firering->unk8 < 60) {
                    if (firering->unk8 == 0 && firering->sndId >= 0) {
                        fn_1_864(firering->sndId, 1000);
                    }
                    t = (float)firering->unk8 / 60.0f;
                    ring0->y = ring1->y = ring2->y = 40.0f + (1000.0f * t);
                    firering->unk8++;
                }
                else if (firering->sndId >= 0) {
                    fn_1_83C(firering->sndId);
                    firering->sndId = -1;
                }
                ret = 1;
            }
            break;
        case 3:
            if (koopa->state == 3 && koopa->step >= 7) {
                ret = 1;
            }
            break;
        case 4:
            if (boss->life <= 0) {
                ret = 1;
            }
            break;
    }
    return ret;
}

void fn_1_16F0(M562Work *work, s16 mode)
{
    M562MainBack *back;
    M562MainKoopa *koopa;
    M562MainFire *fire;
    M562MainBoss *boss;
    M562Camera *camera;
    M562MainFirering *firering;
    M562MainMecha *mecha;
    M562Player *player;

    fire = (M562MainFire *)work->fire;
    firering = (M562MainFirering *)work->firering;
    mecha = (M562MainMecha *)work->mecha;
    koopa = (M562MainKoopa *)&work->koopa;
    boss = (M562MainBoss *)M562_BOSS_AREA(work);
    camera = &work->camera[0];
    player = &work->player;
    back = (M562MainBack *)&work->back;
    if (M562_W32(work, 0x289C) == 0 && mode == 3) {
        fn_1_140E4(work->fire);
        fn_1_B4F8(&work->koopa);
        fn_1_18F5C(work->firering);
        HuMemDirectFree(work->texBuf);
        work->texBuf = NULL;
        fn_1_F784(M562_BOSS_AREA(work), work);
        M562_W32(work, 0x289C) = 1;
    }
    else if (M562_W32(work, 0x289C) != 0 && mode != 3) {
        fn_1_10018(M562_BOSS_AREA(work));
        fn_1_13CFC(work->fire, work);
        ((M562MainFire *)work->fire)->unk4 = 1;
        fn_1_B2E0(&work->koopa, work);
        fn_1_18E88(work->firering, work);
        ((M562MainFirering *)work->firering)->unk10 = 0;
        Hu3DLayerHookSet(0xF, fn_1_508C);
        work->texBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, 4, 0, 0), HU_MEMNUM_OVL);
        work->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x75006D, HU_MEMNUM_OVL, HEAP_MODEL));
        M562_W32(work, 0x289C) = 0;
    }
    switch (mode) {
        case 0:
            m562CtrlNo = 1;
            fire->unk4 = 1;
            fire->unk8 = 0;
            firering->unk10 = 0;
            firering->unk14 = 0;
            mecha->unk4 = 0;
            koopa->unk14 = 1;
            koopa->state = 1;
            koopa->step = 0;
            koopa->unk1C = 0;
            boss->unk10 = 0;
            boss->unk1C = 0;
            camera->step = 0;
            camera->mode = 2;
            work->gauge[0].show = 1;
            work->gauge[1].show = 0;
            Hu3DModelAttrReset(back->mdl0C, 1);
            Hu3DModelAttrReset(back->mdl0E, 1);
            Hu3DModelAttrSet(back->mdl10, 1);
            Hu3DModelAttrSet(back->mdl12, 1);
            Hu3DModelAttrSet(back->mdl14, 1);
            Hu3DModelAttrReset(back->mdl1A, 1);
            Hu3DModelAttrReset(back->mdl1C, 1);
            Hu3DModelAttrSet(back->mdl20, 1);
            MgSeqMaxTimeSet(60);
            break;
        case 1:
            m562CtrlNo = 2;
            fire->unk4 = 0;
            fire->unk8 = 0;
            firering->unk14 = 0;
            mecha->unk4 = 0;
            koopa->unk14 = 1;
            koopa->state = 2;
            koopa->step = 0;
            koopa->unk1C = 0;
            boss->unk10 = 0;
            boss->unk1C = 0;
            camera->step = 0;
            camera->mode = 2;
            work->gauge[0].show = 1;
            work->gauge[1].show = 0;
            if (work->timer) {
                M562_TIMER_KILL(work);
            }
            Hu3DModelAttrReset(back->mdl0C, 1);
            Hu3DModelAttrReset(back->mdl0E, 1);
            Hu3DModelAttrSet(back->mdl10, 1);
            Hu3DModelAttrSet(back->mdl12, 1);
            Hu3DModelAttrSet(back->mdl14, 1);
            Hu3DModelAttrReset(back->mdl1A, 1);
            Hu3DModelAttrReset(back->mdl1C, 1);
            Hu3DModelAttrSet(back->mdl20, 1);
            MgSeqMaxTimeSet(0);
            break;
        case 2:
            m562CtrlNo = 3;
            fire->unk4 = 0;
            fire->unk8 = 0;
            firering->unk10 = 0;
            firering->unk14 = 0;
            mecha->unk4 = 1;
            koopa->unk14 = 1;
            koopa->state = 3;
            koopa->step = 0;
            koopa->unk1C = 0;
            boss->unk10 = 0;
            boss->unk1C = 0;
            camera->step = 0;
            camera->mode = 2;
            work->gauge[0].show = 1;
            work->gauge[1].show = 0;
            Hu3DModelAttrReset(back->mdl0C, 1);
            Hu3DModelAttrReset(back->mdl0E, 1);
            Hu3DModelAttrSet(back->mdl10, 1);
            Hu3DModelAttrSet(back->mdl12, 1);
            Hu3DModelAttrSet(back->mdl14, 1);
            Hu3DModelAttrReset(back->mdl1A, 1);
            Hu3DModelAttrReset(back->mdl1C, 1);
            MgSeqMaxTimeSet(300);
            if (work->timer) {
                M562_TIMER_KILL(work);
            }
            break;
        case 3:
            m562CtrlNo = 4;
            fire->unk4 = 0;
            fire->unk8 = 0;
            firering->unk10 = 0;
            firering->unk14 = 0;
            mecha->unk4 = 1;
            koopa->unk14 = 0;
            koopa->unk1C = 0;
            boss->unk10 = 1;
            boss->unk1C = 0;
            camera->step = 0;
            camera->mode = 3;
            work->gauge[0].show = 1;
            work->gauge[1].show = 1;
            Hu3DModelAttrSet(back->mdl0C, 1);
            Hu3DModelAttrSet(back->mdl0E, 1);
            Hu3DModelAttrReset(back->mdl10, 1);
            Hu3DModelAttrReset(back->mdl12, 1);
            Hu3DModelAttrReset(back->mdl14, 1);
            Hu3DModelAttrSet(back->mdl1A, 1);
            Hu3DModelAttrSet(back->mdl1C, 1);
            Hu3DModelAttrSet(back->mdl20, 1);
            MgSeqMaxTimeSet(300);
            break;
    }
}

void fn_1_1CB0(M562Work *work, s16 mode, s32 arg)
{
    M562MainFire *fire;
    M562MainFirering *firering;
    M562MainMecha *mecha;
    M562MainKoopa *koopa;
    M562MainBoss *boss;
    M562Player *player;

    fire = (M562MainFire *)work->fire;
    firering = (M562MainFirering *)work->firering;
    mecha = (M562MainMecha *)work->mecha;
    koopa = (M562MainKoopa *)&work->koopa;
    boss = (M562MainBoss *)M562_BOSS_AREA(work);
    player = &work->player;
    switch (mode) {
        case 0:
            fire->unk8 = arg;
            firering->unk14 = 0;
            koopa->unk1C = arg;
            boss->unk1C = 0;
            break;
        case 1:
            fire->unk8 = 0;
            firering->unk14 = arg;
            koopa->unk1C = arg;
            boss->unk1C = 0;
            break;
        case 2:
            fire->unk8 = 0;
            firering->unk14 = 0;
            koopa->unk1C = arg;
            boss->unk1C = 0;
            break;
        case 3:
            fire->unk8 = 0;
            firering->unk14 = 0;
            koopa->unk1C = 0;
            boss->unk1C = arg;
            break;
    }
}

void fn_1_1D9C(M562Work *work)
{
    M562MainFire *fire;
    M562MainFirering *firering;
    M562MainMecha *mecha;
    M562MainKoopa *koopa;
    M562MainBoss *boss;
    M562MainBossElem *elem;
    M562Camera *camera;
    M562Player *player;
    s32 i;
    M562MainFireObj *fireObj;
    M562MainBossObj *bossObj;

    fire = (M562MainFire *)work->fire;
    firering = (M562MainFirering *)work->firering;
    mecha = (M562MainMecha *)work->mecha;
    koopa = (M562MainKoopa *)&work->koopa;
    boss = (M562MainBoss *)M562_BOSS_AREA(work);
    elem = boss->elem;
    camera = &work->camera[0];
    player = &work->player;
    switch (work->stage) {
        case 1:
            for (i = 0; i < 0x23; i++) {
                fireObj = &fire->obj[i];
                if (fireObj->state < 6) {
                    fn_1_162A0(fireObj);
                }
            }
            break;
        case 2:
            firering->state = 4;
            break;
        case 3:
            koopa->step = 1;
            koopa->unk4A = 0;
            koopa->unk4C = 1;
            break;
        case 4:
            Hu3DModelAttrSet(boss->mdl136, 1);
            if (boss->unk124 != 1 && boss->unk124 == 2) {
                boss->unk126 = 0;
                boss->unk124 = 5;
            }
            for (i = 0; i < 5; i++) {
                bossObj = &elem[i].sub;
                if (bossObj->unk10 != 0 && bossObj->state < 4) {
                    bossObj->unk8 = 0;
                    bossObj->state = 8;
                }
                else if (bossObj->unk10 != 0 && bossObj->state >= 4 && bossObj->state < 8) {
                    bossObj->unk8 = 0;
                    bossObj->state = 9;
                }
            }
            if (boss->sndId >= 0) {
                fn_1_83C(boss->sndId);
                boss->sndId = -1;
            }
            break;
    }
}

s32 fn_1_1F54(M562Work *work)
{
    s32 ret;

    ret = 1;
    switch (*(u16 *)((char *)work + 0x12)) {
        case 0:
            ret = fn_1_2446C(work);
            break;
        case 1:
            ret = fn_1_252B4(work);
            break;
        case 2:
            ret = fn_1_260B8(work);
            break;
        case 3:
            ret = fn_1_27950(work);
            break;
        case 4:
            ret = fn_1_280C8(work);
            break;
        case 5:
            ret = fn_1_29DF8(work);
            break;
    }
    if (ret != 0) {
        (*(u16 *)((char *)work + 0x12))++;
    }
    return ret;
}

s32 fn_1_21DC(void)
{
    return 1;
}

s32 fn_1_2034(M562Work *work)
{
    M562Player *player;
    void *koopa;

    player = &work->player;
    koopa = &work->koopa;
    player->unk88 = 1;
    player->unk4 = 1;
    switch (work->stage) {
        case 1: {
            M562MainBoss *boss;
            M562MainKoopa *koopaP;
            M562MainFirering *firering;
            M562MainFire *fire;
            M562MainMecha *mecha;
            M562Player *playerP;

            fire = (M562MainFire *)work->fire;
            firering = (M562MainFirering *)work->firering;
            mecha = (M562MainMecha *)work->mecha;
            koopaP = (M562MainKoopa *)&work->koopa;
            boss = (M562MainBoss *)M562_BOSS_AREA(work);
            playerP = &work->player;
            fire->unk8 = 1;
            firering->unk14 = 0;
            koopaP->unk1C = 1;
            boss->unk1C = 0;
            break;
        }
        case 2: {
            M562MainBoss *boss;
            M562MainKoopa *koopaP;
            M562MainFirering *firering;
            M562MainFire *fire;
            M562MainMecha *mecha;
            M562Player *playerP;

            fire = (M562MainFire *)work->fire;
            firering = (M562MainFirering *)work->firering;
            mecha = (M562MainMecha *)work->mecha;
            koopaP = (M562MainKoopa *)&work->koopa;
            boss = (M562MainBoss *)M562_BOSS_AREA(work);
            playerP = &work->player;
            fire->unk8 = 0;
            firering->unk14 = 1;
            koopaP->unk1C = 1;
            boss->unk1C = 0;
            break;
        }
        case 3: {
            M562MainBoss *boss;
            M562MainKoopa *koopaP;
            M562MainFirering *firering;
            M562MainFire *fire;
            M562MainMecha *mecha;
            M562Player *playerP;

            fire = (M562MainFire *)work->fire;
            firering = (M562MainFirering *)work->firering;
            mecha = (M562MainMecha *)work->mecha;
            koopaP = (M562MainKoopa *)&work->koopa;
            boss = (M562MainBoss *)M562_BOSS_AREA(work);
            playerP = &work->player;
            fire->unk8 = 0;
            firering->unk14 = 0;
            koopaP->unk1C = 1;
            boss->unk1C = 0;
            break;
        }
        case 4: {
            M562MainBoss *boss;
            M562MainKoopa *koopaP;
            M562MainFirering *firering;
            M562MainFire *fire;
            M562MainMecha *mecha;
            M562Player *playerP;

            fire = (M562MainFire *)work->fire;
            firering = (M562MainFirering *)work->firering;
            mecha = (M562MainMecha *)work->mecha;
            koopaP = (M562MainKoopa *)&work->koopa;
            boss = (M562MainBoss *)M562_BOSS_AREA(work);
            playerP = &work->player;
            fire->unk8 = 0;
            firering->unk14 = 0;
            koopaP->unk1C = 0;
            boss->unk1C = 1;
            break;
        }
    }
    work->unk22 = 2;
    return 1;
}

float fn_1_36EC(float cur, float target, float rate)
{
    float diff;
    float tmp1;
    float tmp2;

    tmp1 = fmod(target - cur, 360.0);
    diff = tmp1;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    tmp2 = fmod(cur + (rate * diff), 360.0);
    diff = tmp2;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    return diff;
}

void fn_1_21E4(HU3DMODEL *modelP, Mtx mtx)
{
    s32 i;

    GXLoadPosMtxImm(mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);
    for (i = 0; i < lbl_1_bss_8; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
        GXPosition3f32(lbl_1_bss_6010[i].p[0].x, lbl_1_bss_6010[i].p[0].y, lbl_1_bss_6010[i].p[0].z);
        GXColor4u8(lbl_1_bss_80E[i].r, lbl_1_bss_80E[i].g, lbl_1_bss_80E[i].b, lbl_1_bss_80E[i].a);
        GXPosition3f32(lbl_1_bss_6010[i].p[1].x, lbl_1_bss_6010[i].p[1].y, lbl_1_bss_6010[i].p[1].z);
        GXColor4u8(lbl_1_bss_80E[i].r, lbl_1_bss_80E[i].g, lbl_1_bss_80E[i].b, lbl_1_bss_80E[i].a);
    }
    for (i = 0; i < lbl_1_bss_A; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
        GXPosition3f32(lbl_1_bss_3C10[i].p[0].x, lbl_1_bss_3C10[i].p[0].y, lbl_1_bss_3C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[1].x, lbl_1_bss_3C10[i].p[1].y, lbl_1_bss_3C10[i].p[1].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[2].x, lbl_1_bss_3C10[i].p[2].y, lbl_1_bss_3C10[i].p[2].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[0].x, lbl_1_bss_3C10[i].p[0].y, lbl_1_bss_3C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
    }
    for (i = 0; i < lbl_1_bss_C; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
        GXPosition3f32(lbl_1_bss_C10[i].p[0].x, lbl_1_bss_C10[i].p[0].y, lbl_1_bss_C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[1].x, lbl_1_bss_C10[i].p[1].y, lbl_1_bss_C10[i].p[1].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[2].x, lbl_1_bss_C10[i].p[2].y, lbl_1_bss_C10[i].p[2].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[3].x, lbl_1_bss_C10[i].p[3].y, lbl_1_bss_C10[i].p[3].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[0].x, lbl_1_bss_C10[i].p[0].y, lbl_1_bss_C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
    }
    lbl_1_bss_8 = lbl_1_bss_A = lbl_1_bss_C = 0;
}

void fn_1_2FF4(Vec *a, Vec *b, GXColor *color)
{
    GXColor *dst;

    if (lbl_1_bss_8 < 0x100) {
        lbl_1_bss_6010[lbl_1_bss_8].p[0] = *a;
        lbl_1_bss_6010[lbl_1_bss_8].p[1] = *b;
        dst = &lbl_1_bss_80E[lbl_1_bss_8];
        dst->r = color->r;
        dst->g = color->g;
        dst->b = color->b;
        dst->a = color->a;
        lbl_1_bss_8++;
    }
}

void fn_1_30CC(Vec *center, GXColor *color, float radius)
{
    Vec p0;
    Vec p1;
    Vec p2;
    GXColor *dst;

    if (lbl_1_bss_A < 0x100) {
        p0.x = center->x;
        p0.y = center->y;
        p0.z = center->z - radius;
        p1.x = center->x + radius;
        p1.y = center->y;
        p1.z = center->z + radius;
        p2.x = center->x - radius;
        p2.y = center->y;
        p2.z = center->z + radius;
        lbl_1_bss_3C10[lbl_1_bss_A].p[0] = p0;
        lbl_1_bss_3C10[lbl_1_bss_A].p[1] = p1;
        lbl_1_bss_3C10[lbl_1_bss_A].p[2] = p2;
        dst = &lbl_1_bss_40E[lbl_1_bss_A];
        dst->r = color->r;
        dst->g = color->g;
        dst->b = color->b;
        dst->a = color->a;
        lbl_1_bss_A++;
    }
}

void fn_1_323C(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color)
{
    GXColor *dst;

    if (lbl_1_bss_C < 0x100) {
        lbl_1_bss_C10[lbl_1_bss_C].p[0] = *a;
        lbl_1_bss_C10[lbl_1_bss_C].p[1] = *b;
        lbl_1_bss_C10[lbl_1_bss_C].p[2] = *c;
        lbl_1_bss_C10[lbl_1_bss_C].p[3] = *d;
        dst = &lbl_1_bss_E[lbl_1_bss_C];
        dst->r = color->r;
        dst->g = color->g;
        dst->b = color->b;
        dst->a = color->a;
        lbl_1_bss_C++;
    }
}

void fn_1_337C(Quaternion *out, Vec *a, Vec *b)
{
    Quaternion q;
    Vec cross;
    float dot;
    float s;

    VECCrossProduct(a, b, &cross);
    dot = VECDotProduct(a, b);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        s = sqrtf(2.0f * (1.0f + dot));
        q.x = cross.x / s;
        q.y = cross.y / s;
        q.z = cross.z / s;
        q.w = s * 0.5f;
    }
    else if (dot < 0.0f) {
        q.x = 0.0f;
        q.y = 1.0f;
        q.z = 0.0f;
        q.w = 0.0f;
    }
    else {
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
    }
    out->x = q.x;
    out->y = q.y;
    out->z = q.z;
    out->w = q.w;
}

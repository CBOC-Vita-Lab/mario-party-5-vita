#include "REL/m541Dll.h"
#include "REL/m541Dll/m541.h"
#include "game/mg/colman.h"
#include "string.h"
#include "math.h"

// lbl_1_bss_45C accessed by byte offset where the layout is not worked out yet (TODO: name the fields)
#define F45C(T, off) (*(T *)((u8 *)&lbl_1_bss_45C + (off)))

// Hu3DModel* helpers on the model table
#define WORK lbl_1_bss_3730
#define MDL(i) (WORK->mdl[(i)])
#define MDLID(i) (MDL(i).id)
#define MDL_B(i) MDL(lbl_1_bss_36A4[(i)].base)
#define MDL_A(i) MDL(lbl_1_bss_36A4[(i)].anim)
#define MDL_S(i) MDL(lbl_1_bss_36A4[(i)].shadow)

extern M541CamInit lbl_1_data_1F8[]; // m541.c

typedef struct M541ModelSet_s {
    s16 base;
    s16 anim;
    s16 shadow;
} M541ModelSet;

s32 fn_1_5E48(void);
s32 fn_1_6728(void);
void fn_1_6EA8(void);
void fn_1_72D8(void);
void fn_1_758C(void);
s32 fn_1_7850(s16 arg0);
s16 fn_1_7DE8(s16 arg0);
s16 fn_1_832C(s16 arg0);
s16 fn_1_92FC(s16 arg0);
void fn_1_A884(void);
s16 fn_1_A9B8(s16 arg0, s16 arg1, f32 arg2, f32 arg3);
s16 fn_1_B4E0(s16 arg0);
s32 fn_1_DDCC(void);
s32 fn_1_E0A4(void);
s32 fn_1_E900(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_E91C(MGACTOR *actor, int param);
void fn_1_E930(void);
void fn_1_11710(s16 arg0);
void fn_1_11B7C(void);
s32 fn_1_11BF8(s16 arg0);
s32 fn_1_11DE8(s16 arg0);
s32 fn_1_12008(s16 arg0);
s32 fn_1_12830(void);
void fn_1_12F40(void);
s32 fn_1_14714(s16 arg0);
s32 fn_1_14EB0(s16 arg0);
s32 fn_1_187F8(void);
void fn_1_194B4(void);
s16 fn_1_19738(s16 arg0, f32 arg1, f32 arg2);

// data (order follows the asm)
f32 lbl_1_data_368[8][4] = {
    { 230.0f, -554.0f, 554.0f, -230.0f },
    { 554.0f, -230.0f, 554.0f, 230.0f },
    { 554.0f, 230.0f, 230.0f, 554.0f },
    { 230.0f, 554.0f, -230.0f, 554.0f },
    { -230.0f, 554.0f, -554.0f, 230.0f },
    { -554.0f, 230.0f, -554.0f, -230.0f },
    { -554.0f, -230.0f, -230.0f, -554.0f },
    { -230.0f, -554.0f, 230.0f, -554.0f },
};

f32 lbl_1_data_3E8[8][3] = {
    { -1.0f, 1.0f, 784.0f },
    { 1.0f, 0.0f, -554.0f },
    { 1.0f, 1.0f, -784.0f },
    { 0.0f, 1.0f, -554.0f },
    { -1.0f, 1.0f, -784.0f },
    { 1.0f, 0.0f, 554.0f },
    { 1.0f, 1.0f, 784.0f },
    { 0.0f, 1.0f, 554.0f },
};

f32 lbl_1_data_48C[25] = {
    0.0f, 0.0f, 0.0f, 0.0f, 913.0f, 0.0f, -1177.0f, 993.0f, 0.0f, -1038.0f, 550.0f, 1000.0f, -3250.0f,
    593.0f, 312.0f, -1119.0f, -462.0f, 330.0f, -1100.0f, -1000.0f, 40.0f, -2100.0f, -2500.0f, 0.0f, -3900.0f,
};

s32 lbl_1_bss_36A0;
M541ModelSet lbl_1_bss_36A4[23];
M541Work *lbl_1_bss_3730;

// NONMATCHING: structdiff STRUCT OK~ (55%): register allocation of float/int temporaries only.
void fn_1_2AD4(M541Work *arg0)
{
    M541Work *work;
    f32 angle[8];
    s16 dataIdx[3];
    MGACTOR_PARAM param;
    s16 i;
    s16 j;
    f32 f29;
    f32 f30;
    f32 f31;

    work = arg0;
    memset(&lbl_1_bss_2734, 0, 0x8C);
    memset(&lbl_1_bss_2614, 0, 0x120);
    memset(&lbl_1_bss_45C, 0, 0x21B8);
    memset(&lbl_1_bss_2F0, 0, 0x16C);
#ifdef TARGET_PC
    memset(&lbl_1_bss_20, 0, sizeof(lbl_1_bss_20));
#else
    memset(&lbl_1_bss_20, 0, 0x2D0);
#endif
    memset(&lbl_1_bss_0, 0, 0x14);
    lbl_1_bss_3730 = work;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_2734.sndState[i] = -1;
    }
    lbl_1_bss_2614[0].alpha = 255.0f;
    lbl_1_bss_2614[1].alpha = 255.0f;
    for (i = 0; i < 23; i++) {
        lbl_1_bss_36A4[i].base = i * 3 + 0x24;
        lbl_1_bss_36A4[i].anim = i * 3 + 0x25;
        lbl_1_bss_36A4[i].shadow = i * 3 + 0x26;
    }
    lbl_1_bss_2F0.speed = 4.0f;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_45C.unk2052[i] = frandmod(180) + 240;
        lbl_1_bss_45C.unk203E[i] = frandmod(8);
    }
    for (i = 15, j = 0; i < 23; i++, j++) {
        lbl_1_bss_45C.pos[i].x = lbl_1_data_368[j][0];
        lbl_1_bss_45C.pos[i].y = 0.0f;
        lbl_1_bss_45C.pos[i].z = lbl_1_data_368[j][1];
    }
    for (i = 0; i < 15; i++) {
        lbl_1_bss_45C.spawn[i].x = 10.0f * frandmod(36);
        lbl_1_bss_45C.spawn[i].y = 50.0f + 10.0f * frandmod(45);
        lbl_1_bss_45C.spawn[i].z = frandmod(360);
    }
    for (i = 0; i < 6; i++) {
        MDLID(i) = Hu3DModelCreateData(WORK->dataNum[i]);
        Hu3DModelAttrSet(MDLID(i), 1);
        Hu3DModelCameraSet(MDLID(i), 1);
        if (i == 3 || i == 4) {
            Hu3DModelLayerSet(MDLID(i), 4);
        } else {
            Hu3DModelLayerSet(MDLID(i), 1);
        }
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        if (i == 0) {
            Hu3DModelShadowMapSet(MDLID(i));
        } else {
            if (i == 4) {
                Hu3DMotionSpeedSet(MDLID(i), 0.5f);
            } else {
                Hu3DMotionSpeedSet(MDLID(i), 1.0f);
            }
            Hu3DMotionTimeSet(MDLID(i), 0.0f);
            Hu3DModelAttrSet(MDLID(i), HU3D_MOTATTR_LOOP);
        }
        Hu3DModelAttrReset(MDLID(i), 1);
    }
    MDLID(105) = Hu3DModelCreateData(WORK->dataNum[11]);
    Hu3DModelAttrSet(MDLID(105), 1);
    Hu3DModelCameraSet(MDLID(105), 1);
    MDL(105).pos.x = 0.0f;
    MDL(105).pos.y = 0.0f;
    MDL(105).pos.z = 0.0f;
    MDL(105).rot.x = 0.0f;
    MDL(105).rot.y = 0.0f;
    MDL(105).rot.z = 0.0f;
    dataIdx[0] = 6;
    dataIdx[1] = 7;
    dataIdx[2] = 10;
    for (i = 0; i < 23; i++) {
        MDLID(lbl_1_bss_36A4[i].base) = Hu3DModelCreateData(WORK->dataNum[dataIdx[0]]);
        Hu3DModelAttrSet(MDLID(lbl_1_bss_36A4[i].base), 1);
        Hu3DModelCameraSet(MDLID(lbl_1_bss_36A4[i].base), 1);
        Hu3DModelLayerSet(MDLID(lbl_1_bss_36A4[i].base), 4);
        MDL_B(i).pos.x = 0.0f;
        MDL_B(i).pos.y = 200.0f;
        MDL_B(i).pos.z = 0.0f;
        MDL_B(i).rot.x = 0.0f;
        MDL_B(i).rot.y = 0.0f;
        MDL_B(i).rot.z = 0.0f;
        if (i < 15) {
            Hu3DModelScaleSet(MDLID(lbl_1_bss_36A4[i].base), 0.6f, 0.6f, 0.6f);
        } else {
            Hu3DModelScaleSet(MDLID(lbl_1_bss_36A4[i].base), 0.8f, 0.8f, 0.8f);
        }
        MDLID(lbl_1_bss_36A4[i].anim) = Hu3DModelCreateData(WORK->dataNum[dataIdx[1]]);
        Hu3DModelAttrSet(MDLID(lbl_1_bss_36A4[i].anim), 1);
        Hu3DModelCameraSet(MDLID(lbl_1_bss_36A4[i].anim), 1);
        Hu3DModelLayerSet(MDLID(lbl_1_bss_36A4[i].anim), 4);
        MDL_A(i).pos.x = 0.0f;
        MDL_A(i).pos.y = 200.0f;
        MDL_A(i).pos.z = 0.0f;
        MDL_A(i).rot.x = 0.0f;
        MDL_A(i).rot.y = 0.0f;
        MDL_A(i).rot.z = 0.0f;
        if (i < 15) {
            Hu3DModelScaleSet(MDLID(lbl_1_bss_36A4[i].anim), 0.6f, 0.6f, 0.6f);
        } else {
            Hu3DModelScaleSet(MDLID(lbl_1_bss_36A4[i].anim), 0.8f, 0.8f, 0.8f);
        }
        MDLID(lbl_1_bss_36A4[i].shadow) = Hu3DModelCreateData(WORK->dataNum[dataIdx[2]]);
        Hu3DModelAttrSet(MDLID(lbl_1_bss_36A4[i].shadow), 9);
        Hu3DModelCameraSet(MDLID(lbl_1_bss_36A4[i].shadow), 1);
        Hu3DModelLayerSet(MDLID(lbl_1_bss_36A4[i].shadow), 3);
        Hu3DModelShadowSet(MDLID(lbl_1_bss_36A4[i].shadow));
        Hu3DModelShadowDispOff(MDLID(lbl_1_bss_36A4[i].shadow));
        Hu3DModelTPLvlSet(MDLID(lbl_1_bss_36A4[i].shadow), 1.0f);
        MDL_S(i).pos.x = 0.0f;
        MDL_S(i).pos.y = 0.0f;
        MDL_S(i).pos.z = 0.0f;
        MDL_S(i).rot.x = 0.0f;
        MDL_S(i).rot.y = 0.0f;
        MDL_S(i).rot.z = 0.0f;
        Hu3DModelAttrReset(MDLID(lbl_1_bss_36A4[i].shadow), 1);
        if (i < 15) {
            Hu3DModelScaleSet(MDLID(lbl_1_bss_36A4[i].shadow), 0.6f, 0.6f, 0.6f);
        } else {
            Hu3DModelScaleSet(MDLID(lbl_1_bss_36A4[i].shadow), 0.8f, 0.8f, 0.8f);
        }
    }
    for (i = 0; i < 1; i++) {
        lbl_1_bss_20[i].unk0 = 1;
        lbl_1_bss_20[i].ang = frandmod(360);
        lbl_1_bss_20[0].ang = 90.0f;
        lbl_1_bss_20[i].vel.x = lbl_1_bss_2F0.speed * cos(M541_DEG2RAD(lbl_1_bss_20[i].ang));
        lbl_1_bss_20[i].vel.y = 0.0f;
        lbl_1_bss_20[i].vel.z = lbl_1_bss_2F0.speed * sin(M541_DEG2RAD(lbl_1_bss_20[i].ang));
        f30 = frandmod(360);
        f29 = frandmod(360);
        f31 = frandmod(300);
        MDL_B(i).pos.x = f31 * cos(M541_DEG2RAD(f30));
        MDL_B(i).pos.y = 200.0f;
        MDL_B(i).pos.z = f31 * sin(M541_DEG2RAD(f29));
        // ORIGINAL BUG: the random position above is overwritten for model set 0
        MDL(lbl_1_bss_36A4[0].base).pos.x = 0.0f;
        MDL(lbl_1_bss_36A4[0].base).pos.y = 200.0f;
        MDL(lbl_1_bss_36A4[0].base).pos.z = 0.0f;
        MDL_A(i).pos = MDL_B(i).pos;
        MDL_S(i).pos = MDL_B(i).pos;
        Hu3DModelAttrReset(MDLID(lbl_1_bss_36A4[i].base), 1);
        Hu3DModelAttrReset(MDLID(lbl_1_bss_36A4[i].anim), 1);
        Hu3DModelAttrSet(MDLID(lbl_1_bss_36A4[i].anim), HU3D_MOTATTR_LOOP);
        Hu3DModelShadowDispOn(MDLID(lbl_1_bss_36A4[i].shadow));
        dataIdx[0] = frandmod(90);
        Hu3DMotionTimeSet(MDLID(lbl_1_bss_36A4[i].anim), dataIdx[0]);
        Hu3DMotionSpeedSet(MDLID(lbl_1_bss_36A4[i].anim), 2.0f);
        lbl_1_bss_20[i].unkC = 1.0f;
        lbl_1_bss_20[i].unk2 = 1;
        lbl_1_bss_2F0.objNum++;
    }
    angle[0] = 292.0f;
    angle[1] = 337.0f;
    angle[2] = 22.0f;
    angle[3] = 67.0f;
    angle[4] = 112.0f;
    angle[5] = 157.0f;
    angle[6] = 202.0f;
    angle[7] = 247.0f;
    for (i = 15, j = 0; i < 23; i++, j++) {
        MDL_B(i).pos.x = lbl_1_data_368[j][0];
        MDL_B(i).pos.y = 200.0f;
        MDL_B(i).pos.z = lbl_1_data_368[j][1];
        MDL_A(i).pos.x = lbl_1_data_368[j][0];
        MDL_A(i).pos.y = 200.0f;
        MDL_A(i).pos.z = lbl_1_data_368[j][1];
        MDL_S(i).pos.x = lbl_1_data_368[j][0];
        MDL_S(i).pos.y = 200.0f;
        MDL_S(i).pos.z = lbl_1_data_368[j][1];
        MDL_B(i).rot.x = -20.0f;
        MDL_B(i).rot.y = 270.0f + -angle[j];
        MDL_B(i).rot.z = 0.0f;
        Hu3DModelAttrReset(MDLID(lbl_1_bss_36A4[i].base), 1);
        Hu3DModelAttrReset(MDLID(lbl_1_bss_36A4[i].anim), 1);
        Hu3DModelAttrSet(MDLID(lbl_1_bss_36A4[i].anim), HU3D_MOTATTR_LOOP);
        Hu3DModelShadowDispOn(MDLID(lbl_1_bss_36A4[i].shadow));
        dataIdx[0] = frandmod(90);
        Hu3DMotionTimeSet(MDLID(lbl_1_bss_36A4[i].anim), dataIdx[0]);
        Hu3DMotionSpeedSet(MDLID(lbl_1_bss_36A4[i].anim), 2.0f);
    }
    for (i = 6, j = 0; i <= 15; i++, j++) {
        MDLID(i) = Hu3DModelCreateData(WORK->dataNum[8]);
        Hu3DModelAttrSet(MDLID(i), 1);
        Hu3DModelCameraSet(MDLID(i), 1);
        Hu3DModelLayerSet(MDLID(i), 3);
        Hu3DModelScaleSet(MDLID(i), 0.66f, 0.66f, 0.66f);
        Hu3DMotionTimeSet(MDLID(i), 0.0f);
        Hu3DMotionSpeedSet(MDLID(i), 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 200.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        lbl_1_bss_2F0.scaleB[j].x = 0.5f;
        lbl_1_bss_2F0.scaleB[j].y = 1.0f;
        lbl_1_bss_2F0.scaleB[j].z = 1.0f;
    }
    for (i = 16, j = 0; i <= 25; i++, j++) {
        MDLID(i) = Hu3DModelCreateData(WORK->dataNum[9]);
        Hu3DModelAttrSet(MDLID(i), 1);
        Hu3DModelCameraSet(MDLID(i), 1);
        Hu3DModelLayerSet(MDLID(i), 3);
        Hu3DMotionTimeSet(MDLID(i), 0.0f);
        Hu3DMotionSpeedSet(MDLID(i), 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 200.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        lbl_1_bss_2F0.scaleA[j].x = 1.0f;
        lbl_1_bss_2F0.scaleA[j].y = 1.0f;
        lbl_1_bss_2F0.scaleA[j].z = 1.0f;
    }
    for (i = 26, j = 0; i <= 27; i++, j++) {
        MDLID(i) = Hu3DModelCreateData(WORK->dataNum[8]);
        Hu3DModelAttrSet(MDLID(i), 1);
        Hu3DModelCameraSet(MDLID(i), 1);
        Hu3DModelLayerSet(MDLID(i), 3);
        Hu3DMotionTimeSet(MDLID(i), 0.0f);
        Hu3DMotionSpeedSet(MDLID(i), 0.0f);
        MDL(i).pos.x = 0.0f;
        MDL(i).pos.y = 0.0f;
        MDL(i).pos.z = 0.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
        lbl_1_bss_2F0.scaleB[j].x = 1.0f;
        lbl_1_bss_2F0.scaleB[j].y = 1.0f;
        lbl_1_bss_2F0.scaleB[j].z = 1.0f;
    }
    for (i = 28, j = 0; i <= 35; i++, j++) {
        MDLID(i) = Hu3DModelCreateData(WORK->dataNum[9]);
        Hu3DModelAttrSet(MDLID(i), 1);
        Hu3DModelCameraSet(MDLID(i), 1);
        Hu3DModelLayerSet(MDLID(i), 3);
        Hu3DModelScaleSet(MDLID(i), 0.5f, 1.0f, 0.46f);
        Hu3DModelAttrReset(MDLID(i), 1);
        Hu3DModelAttrSet(MDLID(i), HU3D_MOTATTR_LOOP);
        dataIdx[0] = frandmod(90);
        Hu3DMotionTimeSet(MDLID(i), dataIdx[0]);
        Hu3DMotionSpeedSet(MDLID(i), 3.0f);
        MDL(i).pos.x = lbl_1_data_368[j][0];
        MDL(i).pos.y = 199.0f;
        MDL(i).pos.z = lbl_1_data_368[j][1] - 1.0f;
        MDL(i).rot.x = 0.0f;
        MDL(i).rot.y = 0.0f;
        MDL(i).rot.z = 0.0f;
    }
    MDL(28).rot.x = 0.0f;
    MDL(28).rot.y = 45.0f;
    MDL(28).rot.z = 0.0f;
    MDL(29).rot.x = 0.0f;
    MDL(29).rot.y = 0.0f;
    MDL(29).rot.z = 0.0f;
    MDL(30).rot.x = 0.0f;
    MDL(30).rot.y = 315.0f;
    MDL(30).rot.z = 0.0f;
    MDL(31).rot.x = 0.0f;
    MDL(31).rot.y = 270.0f;
    MDL(31).rot.z = 0.0f;
    MDL(32).rot.x = 0.0f;
    MDL(32).rot.y = 225.0f;
    MDL(32).rot.z = 0.0f;
    MDL(33).rot.x = 0.0f;
    MDL(33).rot.y = 180.0f;
    MDL(33).rot.z = 0.0f;
    MDL(34).rot.x = 0.0f;
    MDL(34).rot.y = 135.0f;
    MDL(34).rot.z = 0.0f;
    MDL(35).rot.x = 0.0f;
    MDL(35).rot.y = 90.0f;
    MDL(35).rot.z = 0.0f;
    lbl_1_bss_0.colMdl = MDLID(105);
    MgActorColMapInit(&lbl_1_bss_0.colMdl, 1, 10);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0x8000;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_E900;
    param.correctHookParam = 0;
    param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_E91C;
    lbl_1_bss_0.player[0] = MgPlayerCreate(WORK->ply[0].playerNo, &param, 1, 1, -0x3F, NULL);
    lbl_1_bss_0.player[0]->actor->pos.x = -300.0f;
    lbl_1_bss_0.player[0]->actor->pos.y = 140.0f;
    lbl_1_bss_0.player[0]->actor->pos.z = -300.0f;
    lbl_1_bss_0.player[0]->actor->rotY = 45.0f;
    Hu3DModelShadowSet(lbl_1_bss_0.player[0]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.player[0]->actor->mdlId);
    MDLID(106) = lbl_1_bss_0.player[0]->actor->mdlId;
    param.param = 1;
    lbl_1_bss_0.player[1] = MgPlayerCreate(WORK->ply[1].playerNo, &param, 1, 1, -0x3F, NULL);
    lbl_1_bss_0.player[1]->actor->pos.x = 300.0f;
    lbl_1_bss_0.player[1]->actor->pos.y = 140.0f;
    lbl_1_bss_0.player[1]->actor->pos.z = 300.0f;
    lbl_1_bss_0.player[1]->actor->rotY = -135.0f;
    Hu3DModelShadowSet(lbl_1_bss_0.player[1]->actor->mdlId);
    Hu3DModelShadowDispOn(lbl_1_bss_0.player[1]->actor->mdlId);
    MDLID(107) = lbl_1_bss_0.player[1]->actor->mdlId;
    Hu3DModelLayerSet(lbl_1_bss_0.player[1]->actor->mdlId, 2);
    Hu3DModelLayerSet(lbl_1_bss_0.player[0]->actor->mdlId, 2);
    CharModelStepFxSet(WORK->ply[0].charNo, 0);
    CharModelStepFxSet(WORK->ply[1].charNo, 0);
    CharEffectLayerSet(5);
    fn_1_11710(0);
    fn_1_11710(1);
    lbl_1_bss_2614[0].hook = CharModelItemHookGet(lbl_1_bss_0.player[0]->charNo, 1, 4);
    lbl_1_bss_2614[1].hook = CharModelItemHookGet(lbl_1_bss_0.player[1]->charNo, 1, 4);
    fn_1_1A16C();
    fn_1_2280(0);
    fn_1_2280(1);
    fn_1_758C();
    lbl_1_bss_2734.timer = fn_1_1970(0, 60, 0, 292.0f, 64.0f);
}

s32 fn_1_5C98(M541Work *arg0)
{
    HU3DMODEL *model;
    s32 ret;

    ret = 1;
    fn_1_2AD4(arg0);
    MgPlayerPadSet(lbl_1_bss_0.player[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.player[1], 0, 0, 0, 0);
    MgActorExec();
    model = &Hu3DData[MDLID(106)];
    lbl_1_bss_2614[0].pos = model->pos;
    model = &Hu3DData[MDLID(107)];
    lbl_1_bss_2614[1].pos = model->pos;
    return ret;
}

s32 fn_1_5DA4(void)
{
    s32 ret;

    ret = 0;
    fn_1_DDCC();
    fn_1_758C();
    return ret;
}

s32 fn_1_5DD8(void)
{
    s32 ret;

    ret = 0;
    lbl_1_bss_2734.phase = 0;
    lbl_1_bss_2734.unk2 = 0;
    lbl_1_bss_2734.unk4 = 0;
    lbl_1_bss_2734.unk6 = 0;
    fn_1_758C();
    return ret;
}

// NONMATCHING: structdiff STRUCT OK~ (96%): `ok = ok * fn_1_7850()` extsh pattern and an r3/r4 temp swap near Hu3DModelRotSet.
s32 fn_1_5E48(void)
{
    HU3DMODEL *model0;
    HU3DMODEL *model1;
    s32 done;
    s16 i;
    s16 ok;
    s16 timeUp;
    s32 playerNo;
    HuVecF pos;

    model0 = &Hu3DData[MDLID(106)];
    model1 = &Hu3DData[MDLID(107)];
    done = 0;
    ok = 1;
    lbl_1_bss_45C.unk2++;
    switch (lbl_1_bss_2734.phase) {
        case 0:
            fn_1_19E4(lbl_1_bss_2734.timer);
            lbl_1_bss_2734.phase++;
            // fallthrough
        case 1:
            timeUp = fn_1_1A10(lbl_1_bss_2734.timer);
            fn_1_11B7C();
            if (lbl_1_bss_2734.winner == 0 && timeUp == 0) {
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_2614[i].active != 0) {
                        fn_1_11BF8(i);
                    }
                }
            }
            ok = ok * fn_1_7850(0);
            ok = ok * fn_1_7850(1);
            if (lbl_1_bss_2734.winner != 0 || timeUp != 0) {
                lbl_1_bss_2614[0].lock = 1;
                lbl_1_bss_2614[1].lock = 1;
                ok = 1;
            }
            if (ok != 0 || (timeUp != 0 && lbl_1_bss_2614[0].state == 0 && lbl_1_bss_2614[1].state == 0)) {
                if (lbl_1_bss_2734.winner == 0) {
                    fn_1_2644(1, 100);
                }
                lbl_1_bss_2734.phase++;
            }
            break;
        case 2:
            if (lbl_1_bss_2734.winner == 0) {
                fn_1_1A38(lbl_1_bss_2734.timer);
            }
            if (lbl_1_bss_2734.winner != 0) {
                MgSeqWinnerSet(WORK->ply[lbl_1_bss_2734.winner & 1].charNo, -1, -1, -1);
                playerNo = WORK->ply[lbl_1_bss_2734.winner & 1].playerNo;
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer[playerNo].mgCoinBonus = 10;
                }
            } else {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            done = 1;
            break;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2614[i].active != 0) {
            MgPlayerPadSet(lbl_1_bss_0.player[i], lbl_1_bss_2614[i].stkX, lbl_1_bss_2614[i].stkY, lbl_1_bss_2614[i].btnDown, lbl_1_bss_2614[i].btn);
        }
        if (lbl_1_bss_2614[i].lock != 0) {
            MgPlayerPadSet(lbl_1_bss_0.player[i], 0, 0, 0, 0);
        }
    }
    fn_1_A884();
    fn_1_92FC(1);
    MgActorPosGet(lbl_1_bss_0.player[0]->actor, &pos);
    lbl_1_bss_2614[0].oldPos.x = pos.x;
    lbl_1_bss_2614[0].oldPos.y = pos.y;
    lbl_1_bss_2614[0].oldPos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.player[1]->actor, &pos);
    lbl_1_bss_2614[1].oldPos.x = pos.x;
    lbl_1_bss_2614[1].oldPos.y = pos.y;
    lbl_1_bss_2614[1].oldPos.z = pos.z;
    lbl_1_bss_2614[0].rotY = model0->rot.y;
    lbl_1_bss_2614[1].rotY = model1->rot.y;
    MgActorExec();
    MgActorPosGet(lbl_1_bss_0.player[0]->actor, &pos);
    lbl_1_bss_2614[0].pos.x = pos.x;
    lbl_1_bss_2614[0].pos.y = pos.y;
    lbl_1_bss_2614[0].pos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.player[1]->actor, &pos);
    lbl_1_bss_2614[1].pos.x = pos.x;
    lbl_1_bss_2614[1].pos.y = pos.y;
    lbl_1_bss_2614[1].pos.z = pos.z;
    fn_1_E930();
    for (i = 0; i < 2; i++) {
        if ((s32)lbl_1_bss_2614[i].pos.x > 700 || (s32)lbl_1_bss_2614[i].pos.x < -700 || (s32)lbl_1_bss_2614[i].pos.z > 700
            || (s32)lbl_1_bss_2614[i].pos.z < -700) {
            lbl_1_bss_2614[0].pos = lbl_1_bss_2614[0].oldPos;
            lbl_1_bss_2614[1].pos = lbl_1_bss_2614[1].oldPos;
            Hu3DModelPosSet(MDLID(106), lbl_1_bss_2614[0].pos.x, lbl_1_bss_2614[0].pos.y, lbl_1_bss_2614[0].pos.z);
            Hu3DModelPosSet(MDLID(107), lbl_1_bss_2614[1].pos.x, lbl_1_bss_2614[1].pos.y, lbl_1_bss_2614[1].pos.z);
            Hu3DModelRotSet(MDLID(106), 0.0f, lbl_1_bss_2614[0].rotY, 0.0f);
            Hu3DModelRotSet(MDLID(107), 0.0f, lbl_1_bss_2614[1].rotY, 0.0f);
            lbl_1_bss_0.player[0]->actor->rotY = lbl_1_bss_2614[0].rotY;
            lbl_1_bss_0.player[1]->actor->rotY = lbl_1_bss_2614[1].rotY;
            lbl_1_bss_2614[0].target.x = 0.0f;
            lbl_1_bss_2614[0].target.z = 0.0f;
            lbl_1_bss_2614[1].target.x = 0.0f;
            lbl_1_bss_2614[1].target.z = 0.0f;
        }
    }
    pos.x = lbl_1_bss_2614[0].pos.x;
    pos.y = lbl_1_bss_2614[0].pos.y;
    pos.z = lbl_1_bss_2614[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.player[0]->actor, &pos);
    pos.x = lbl_1_bss_2614[1].pos.x;
    pos.y = lbl_1_bss_2614[1].pos.y;
    pos.z = lbl_1_bss_2614[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.player[1]->actor, &pos);
    if (lbl_1_bss_2734.winner == 0) {
        fn_1_6EA8();
    }
    fn_1_758C();
    return done;
}

s32 fn_1_6728(void)
{
    HU3DMODEL *model0;
    HU3DMODEL *model1;
    s32 i;
    s32 ret;
    HuVecF pos;

    model0 = &Hu3DData[MDLID(106)];
    model1 = &Hu3DData[MDLID(107)];
    ret = 0;
    lbl_1_bss_2734.phase = 0;
    lbl_1_bss_2734.unk2 = 0;
    lbl_1_bss_2734.unk4 = 0;
    lbl_1_bss_2734.unk6 = 0;
    fn_1_7850(0);
    fn_1_7850(1);
    MgPlayerPadSet(lbl_1_bss_0.player[0], 0, 0, 0, 0);
    MgPlayerPadSet(lbl_1_bss_0.player[1], 0, 0, 0, 0);
    MgActorPosGet(lbl_1_bss_0.player[0]->actor, &pos);
    lbl_1_bss_2614[0].oldPos.x = pos.x;
    lbl_1_bss_2614[0].oldPos.y = pos.y;
    lbl_1_bss_2614[0].oldPos.z = pos.z;
    MgActorPosGet(lbl_1_bss_0.player[1]->actor, &pos);
    lbl_1_bss_2614[1].oldPos.x = pos.x;
    lbl_1_bss_2614[1].oldPos.y = pos.y;
    lbl_1_bss_2614[1].oldPos.z = pos.z;
    lbl_1_bss_2614[0].rotY = model0->rot.y;
    lbl_1_bss_2614[1].rotY = model1->rot.y;
    MgActorExec();
    for (i = 0; i < 2; i++) {
        if ((s32)lbl_1_bss_2614[i].pos.x > 700 || (s32)lbl_1_bss_2614[i].pos.x < -700 || (s32)lbl_1_bss_2614[i].pos.z > 700
            || (s32)lbl_1_bss_2614[i].pos.z < -700) {
            lbl_1_bss_2614[0].pos = lbl_1_bss_2614[0].oldPos;
            lbl_1_bss_2614[1].pos = lbl_1_bss_2614[1].oldPos;
            Hu3DModelPosSet(MDLID(106), lbl_1_bss_2614[0].pos.x, lbl_1_bss_2614[0].pos.y, lbl_1_bss_2614[0].pos.z);
            Hu3DModelPosSet(MDLID(107), lbl_1_bss_2614[1].pos.x, lbl_1_bss_2614[1].pos.y, lbl_1_bss_2614[1].pos.z);
            Hu3DModelRotSet(MDLID(106), 0.0f, lbl_1_bss_2614[0].rotY, 0.0f);
            Hu3DModelRotSet(MDLID(107), 0.0f, lbl_1_bss_2614[1].rotY, 0.0f);
            lbl_1_bss_0.player[0]->actor->rotY = lbl_1_bss_2614[0].rotY;
            lbl_1_bss_0.player[1]->actor->rotY = lbl_1_bss_2614[1].rotY;
            lbl_1_bss_2614[0].target.x = 0.0f;
            lbl_1_bss_2614[0].target.z = 0.0f;
        }
    }
    pos.x = lbl_1_bss_2614[0].pos.x;
    pos.y = lbl_1_bss_2614[0].pos.y;
    pos.z = lbl_1_bss_2614[0].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.player[0]->actor, &pos);
    pos.x = lbl_1_bss_2614[1].pos.x;
    pos.y = lbl_1_bss_2614[1].pos.y;
    pos.z = lbl_1_bss_2614[1].pos.z;
    MgActorPosUpdate(lbl_1_bss_0.player[1]->actor, &pos);
    fn_1_758C();
    return ret;
}

s16 fn_1_6BF0(void)
{
    s16 ret;

    ret = 0;
    fn_1_7850(0);
    fn_1_7850(1);
    ret = fn_1_E0A4();
    fn_1_758C();
    return ret;
}

s32 fn_1_6C38(void)
{
    M541MotState *mot;
    s32 ret = 0;

    if (WORK->unk178 == 0) {
        if (lbl_1_bss_2734.winner != 0) {
            mot = &WORK->mot[lbl_1_bss_2734.winner & 1];
            mot->motNo = 6;
            mot->speed = 1.0f;
            mot->time = 0.0f;
            mot->attrSet = 0;
            mot->attrReset = HU3D_MOTATTR_LOOP;
        } else {
            mot = &WORK->mot[0];
            mot->motNo = 7;
            mot->speed = 1.0f;
            mot->time = 0.0f;
            mot->attrSet = 0;
            mot->attrReset = HU3D_MOTATTR_LOOP;
            mot = &WORK->mot[1];
            mot->motNo = 7;
            mot->speed = 1.0f;
            mot->time = 0.0f;
            mot->attrSet = 0;
            mot->attrReset = HU3D_MOTATTR_LOOP;
            CharLoseVoicePlay(WORK->ply[0].charNo, WORK->ply[1].charNo, -1, -1);
        }
        WORK->unk178 = 1;
    }
    fn_1_758C();
    if (lbl_1_bss_2734.winner != 0) {
        CharModelVoicePanSet(WORK->ply[lbl_1_bss_2734.winner & 1].charNo, 64);
    }
    return ret;
}

s32 fn_1_6E20(void)
{
    s32 ret;

    ret = 1;
    fn_1_758C();
    return ret;
}

s32 fn_1_6E50(void)
{
    s32 ret;

    ret = 1;
    fn_1_2AB4();
    MgActorKill(lbl_1_bss_0.player[0]->actor);
    MgActorKill(lbl_1_bss_0.player[1]->actor);
    return ret;
}

void fn_1_6EA8(void)
{
    s16 i;

    for (i = 0; i < 15; i++) {
        if (lbl_1_bss_20[i].unk0 != 0) {
            if (lbl_1_bss_2F0.speed <= 10.0f) {
                lbl_1_bss_20[i].vel.x = lbl_1_bss_2F0.speed * cos(M541_DEG2RAD(lbl_1_bss_20[i].ang));
                lbl_1_bss_20[i].vel.y = 0.0f;
                lbl_1_bss_20[i].vel.z = lbl_1_bss_2F0.speed * sin(M541_DEG2RAD(lbl_1_bss_20[i].ang));
            }
            if (lbl_1_bss_20[i].unk10 != 0) {
                lbl_1_bss_20[i].vel.x = 0.0f;
                lbl_1_bss_20[i].vel.z = 0.0f;
            }
            MDL(lbl_1_bss_36A4[i].base).pos.x += lbl_1_bss_20[i].vel.x;
            MDL(lbl_1_bss_36A4[i].base).pos.z += lbl_1_bss_20[i].vel.z;
            MDL(lbl_1_bss_36A4[i].anim).pos = MDL(lbl_1_bss_36A4[i].base).pos;
            MDL(lbl_1_bss_36A4[i].shadow).pos = MDL(lbl_1_bss_36A4[i].base).pos;
            MDL(lbl_1_bss_36A4[i].base).rot.y = 90.0f + -lbl_1_bss_20[i].ang;
        }
    }
    if ((lbl_1_bss_2F0.speed += 0.002f) > 10.0f) {
        lbl_1_bss_2F0.speed = 10.0f;
    }
}

void fn_1_72D8(void)
{
    HU3DMODEL *model0;
    HU3DMODEL *model1;
    s16 i;
    s16 j;
    f32 f;
    s16 pan;

    model0 = &Hu3DData[MDLID(106)];
    model1 = &Hu3DData[MDLID(107)];
    for (i = 0; i < 106; i++) {
        Hu3DModelPosSet(MDLID(i), MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDLID(i), MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    for (i = 16, j = 0; i <= 25; i++, j++) {
        Hu3DModelScaleSet(MDLID(i), lbl_1_bss_2F0.scaleA[j].x, lbl_1_bss_2F0.scaleA[j].y, lbl_1_bss_2F0.scaleA[j].z);
    }
    f = 0.055652175f * model0->pos.x;
    pan = (s16)(64.0f + f);
    CharModelVoicePanSet(WORK->ply[0].charNo, pan);
    f = 0.055652175f * model1->pos.x;
    pan = (s16)(64.0f + f);
    CharModelVoicePanSet(WORK->ply[1].charNo, pan);
}

void fn_1_758C(void)
{
    HU3DMODEL *model1;
    HU3DMODEL *model0;
    s16 i;
    s16 j;
    f32 f;
    s16 pan;

    model0 = &Hu3DData[MDLID(106)];
    model1 = &Hu3DData[MDLID(107)];
    for (i = 0; i < 106; i++) {
        Hu3DModelPosSet(MDLID(i), MDL(i).pos.x, MDL(i).pos.y, MDL(i).pos.z);
        Hu3DModelRotSet(MDLID(i), MDL(i).rot.x, MDL(i).rot.y, MDL(i).rot.z);
    }
    for (i = 16, j = 0; i <= 25; i++, j++) {
        Hu3DModelScaleSet(MDLID(i), lbl_1_bss_2F0.scaleA[j].x, lbl_1_bss_2F0.scaleA[j].y, lbl_1_bss_2F0.scaleA[j].z);
    }
    f = 0.055652175f * model0->pos.x;
    pan = (s16)(64.0f + f);
    CharModelVoicePanSet(WORK->ply[0].charNo, pan);
    f = 0.055652175f * model1->pos.x;
    pan = (s16)(64.0f + f);
    CharModelVoicePanSet(WORK->ply[1].charNo, pan);
    fn_1_91C(0);
    fn_1_10C4();
    fn_1_14C4();
}

// NONMATCHING: structdiff STRUCT OK~ (86%): register/stack allocation of the mot pointer only.
s32 fn_1_7850(s16 arg0)
{
    M541MotState *mot;
    s32 ret;

    mot = WORK->mot + arg0;
    ret = 0;
    switch (lbl_1_bss_2614[arg0].state) {
        case 0:
            if (lbl_1_bss_2614[arg0].input != 0 && lbl_1_bss_2734.winner == 0) {
                if (lbl_1_bss_2614[arg0].input == 2) {
                    fn_1_1A38(lbl_1_bss_2734.timer);
                    lbl_1_bss_2734.winner = (arg0 ^ 1) | (arg0 * 2);
                }
                lbl_1_bss_2614[arg0].lock = 1;
                lbl_1_bss_2614[arg0].state++;
            } else if (lbl_1_bss_2734.winner != 0) {
                lbl_1_bss_2614[arg0].state = 6;
            }
            break;
        case 1:
            if (lbl_1_bss_0.player[arg0]->mode == 0) {
                lbl_1_bss_2614[arg0].state++;
            }
            break;
        case 2:
            MgPlayerPauseOn(lbl_1_bss_0.player[arg0]);
            lbl_1_bss_2614[arg0].state++;
            break;
        case 3:
            if (lbl_1_bss_2614[arg0].input == 1) {
                if (fn_1_7DE8(arg0) != 0) {
                    lbl_1_bss_2614[arg0].state++;
                }
            } else {
                if (lbl_1_bss_2614[arg0].sub == 1) {
                    lbl_1_bss_2614[arg0].sub = 0;
                    lbl_1_bss_2614[arg0].hitType = 1;
                    if (lbl_1_bss_2734.winner == 0) {
                        omVibrate(WORK->ply[arg0].playerNo, 30, 12, 0);
                    }
                } else if (lbl_1_bss_2614[arg0].sub == 2) {
                    mot->time = 12.0f;
                    lbl_1_bss_2614[arg0].sub = 0;
                    lbl_1_bss_2614[arg0].hitType = 2;
                    if (lbl_1_bss_2734.winner == 0) {
                        omVibrate(WORK->ply[arg0].playerNo, 30, 12, 0);
                    }
                } else if (lbl_1_bss_2614[arg0].sub == 3 || lbl_1_bss_2614[arg0].sub == 3) {
                    mot->motNo = -1;
                    lbl_1_bss_2614[arg0].sub = 0;
                    lbl_1_bss_2614[arg0].hitType = 0;
                }
                if (fn_1_832C(arg0) != 0) {
                    lbl_1_bss_2614[arg0].state++;
                }
                if (lbl_1_bss_2614[arg0].input == 2) {
                    lbl_1_bss_2734.winner = (arg0 ^ 1) | (arg0 * 2);
                }
            }
            break;
        case 4:
            MgPlayerPauseOff(lbl_1_bss_0.player[arg0], &lbl_1_bss_2614[arg0].pos);
            lbl_1_bss_2614[arg0].state++;
            break;
        case 5:
            if (lbl_1_bss_2734.winner != 0) {
                lbl_1_bss_2614[arg0].state++;
            } else {
                lbl_1_bss_2614[arg0].lock = 0;
                lbl_1_bss_2614[arg0].input = 0;
                lbl_1_bss_2614[arg0].state = 0;
            }
            break;
        case 6:
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_7DE8(s16 arg0)
{
    M541MotState *mot;
    f32 off;
    s16 ret;
    HuVecF pos;

    mot = &WORK->mot[arg0];
    off = -30.0f;
    ret = 0;
    switch (lbl_1_bss_2614[arg0].sub) {
        case 0:
            if (lbl_1_bss_2734.winner == 0) {
                omVibrate(WORK->ply[arg0].playerNo, 30, 6, 6);
            }
            mot->motNo = 5;
            mot->speed = 1.0f;
            mot->time = 0.0f;
            mot->attrSet = 0;
            mot->attrReset = HU3D_MOTATTR_LOOP;
            lbl_1_bss_2614[arg0].sub++;
            break;
        case 1:
            if (mot->time > 10.0f) {
                Hu3DModelAttrReset(MDLID(arg0 + 0x1A), 1);
                Hu3DModelAttrSet(MDLID(arg0 + 0x1A), HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(MDLID(arg0 + 0x1A), 0.0f);
                Hu3DMotionSpeedSet(MDLID(arg0 + 0x1A), 4.0f);
                Hu3DModelObjPosGet(MDLID(arg0 + 0x6A), lbl_1_bss_2614[arg0].hook, &pos);
                MDL(arg0 + 0x1A).pos.x = pos.x;
                MDL(arg0 + 0x1A).pos.y = pos.y;
                MDL(arg0 + 0x1A).pos.z = pos.z + off;
                lbl_1_bss_2614[arg0].sub++;
            }
            break;
        case 2:
            Hu3DModelObjPosGet(MDLID(arg0 + 0x6A), lbl_1_bss_2614[arg0].hook, &pos);
            MDL(arg0 + 0x1A).pos.x = pos.x;
            MDL(arg0 + 0x1A).pos.y = pos.y;
            MDL(arg0 + 0x1A).pos.z = pos.z + off;
            if (mot->time >= 80.0f) {
                Hu3DModelAttrReset(MDLID(arg0 + 0x1A), HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(MDLID(arg0 + 0x1A), 1);
                Hu3DMotionTimeSet(MDLID(arg0 + 0x1A), 0.0f);
                Hu3DMotionSpeedSet(MDLID(arg0 + 0x1A), 0.0f);
                lbl_1_bss_2614[arg0].sub++;
            }
            break;
        case 3:
            if (mot->endFlag != 0) {
                lbl_1_bss_2614[arg0].sub++;
            }
            break;
        case 4:
            mot->motNo = 0;
            mot->speed = 1.0f;
            mot->time = 0.0f;
            mot->attrSet = HU3D_MOTATTR_LOOP;
            mot->attrReset = 0;
            lbl_1_bss_2614[arg0].sub = 0;
            ret = 1;
            break;
    }
    return ret;
}

// NONMATCHING: structdiff STRUCT OK~ (96%): original keeps dx/dz on the stack with vf/pf in FPRs and passes vol/pan to
// fn_1_27C8 without extsh (header prototype takes s16,s16,s16).
s16 fn_1_832C(s16 arg0)
{
    HuVecF pos;
    HU3DMODEL *model;
    M541MotState *mot;
    f32 off;
    f32 dx;
    f32 dz;
    s16 i;
    s16 ret;
    s32 pan;
    s32 vol;

    model = &Hu3DData[MDLID(arg0 + 0x6A)];
    mot = &WORK->mot[arg0];
    off = -30.0f;
    i = 0;
    ret = 0;
    switch (lbl_1_bss_2614[arg0].hitType) {
        case 0:
            omVibrate(WORK->ply[arg0].playerNo, 30, 12, 0);
            dx = 0.026956521f * model->pos.z;
            dz = 0.055652175f * model->pos.x;
            vol = 111.0f + dx;
            pan = 64.0f + dz;
            fn_1_2644(1, 100);
            fn_1_27C8(3, vol, pan);
            mot->motNo = 5;
            mot->speed = 1.0f;
            mot->time = 0.0f;
            mot->attrSet = 0;
            mot->attrReset = HU3D_MOTATTR_LOOP;
            lbl_1_bss_2614[arg0].hitType++;
            break;
        case 1:
            if (mot->time > 10.0f) {
                Hu3DModelAttrReset(MDLID(arg0 + 0x1A), 1);
                Hu3DModelAttrSet(MDLID(arg0 + 0x1A), HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(MDLID(arg0 + 0x1A), 0.0f);
                Hu3DMotionSpeedSet(MDLID(arg0 + 0x1A), 4.0f);
                Hu3DModelObjPosGet(MDLID(arg0 + 0x6A), lbl_1_bss_2614[arg0].hook, &pos);
                MDL(arg0 + 0x1A).pos.x = pos.x;
                MDL(arg0 + 0x1A).pos.y = pos.y;
                MDL(arg0 + 0x1A).pos.z = pos.z + off;
                lbl_1_bss_2614[arg0].unk8 = 0;
                lbl_1_bss_2614[arg0].unk12 = 0;
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 2:
            Hu3DModelObjPosGet(MDLID(arg0 + 0x6A), lbl_1_bss_2614[arg0].hook, &pos);
            MDL(arg0 + 0x1A).pos.x = pos.x;
            MDL(arg0 + 0x1A).pos.y = pos.y;
            MDL(arg0 + 0x1A).pos.z = pos.z + off;
            if (lbl_1_bss_2614[arg0].unk8++ == 0) {
                fn_1_2378(arg0, 0.25f);
            } else if (lbl_1_bss_2614[arg0].unk8 > 3) {
                if (lbl_1_bss_2614[arg0].unk8 <= 6) {
                    fn_1_24E8(arg0);
                } else {
                    lbl_1_bss_2614[arg0].unk12 = 0;
                    lbl_1_bss_2614[arg0].unk8 = 0;
                }
            }
            if (mot->time >= 86.0f) {
                fn_1_24E8(arg0);
                fn_1_2378(arg0, 0.25f);
                mot->shiftState = 1;
                mot->shiftMotNo = 2;
                mot->shiftTime0 = 0.0f;
                mot->shiftTime1 = 10.0f;
                mot->shiftAttr = 0;
                mot->attrReset = HU3D_MOTATTR_LOOP;
                Hu3DModelAttrReset(MDLID(arg0 + 0x1A), HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(MDLID(arg0 + 0x1A), 1);
                Hu3DMotionTimeSet(MDLID(arg0 + 0x1A), 0.0f);
                Hu3DMotionSpeedSet(MDLID(arg0 + 0x1A), 0.0f);
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 3:
            if (mot->shiftState == 3) {
                i = fn_1_B4E0(arg0);
                if (i == 0) {
                    mot->shiftState = 1;
                    mot->shiftMotNo = 3;
                    mot->shiftTime0 = 0.0f;
                    mot->shiftTime1 = 8.0f;
                    mot->shiftAttr = HU3D_MOTATTR_LOOP;
                    mot->attrReset = 0;
                    lbl_1_bss_2614[arg0].hitType = 9;
                } else {
                    dx = lbl_1_bss_2734.p0.x - lbl_1_bss_2614[arg0].pos.x;
                    dz = lbl_1_bss_2734.p0.z - lbl_1_bss_2614[arg0].pos.z;
                    lbl_1_bss_2734.v0.x = dx / 20.0f;
                    lbl_1_bss_2734.v0.y = 10.0f;
                    lbl_1_bss_2734.v0.z = dz / 20.0f;
                    lbl_1_bss_2734.grav = 1.0f;
                    dx = lbl_1_bss_2734.p1.x - lbl_1_bss_2734.p0.x;
                    dz = lbl_1_bss_2734.p1.z - lbl_1_bss_2734.p0.z;
                    lbl_1_bss_2734.v1.x = dx * 0.0625f;
                    lbl_1_bss_2734.v1.y = 8.0f;
                    lbl_1_bss_2734.v1.z = dz * 0.0625f;
                    lbl_1_bss_2734.cnt = 0;
                    lbl_1_bss_2614[arg0].hitType++;
                }
            }
            break;
        case 4:
            lbl_1_bss_2614[arg0].pos.x += lbl_1_bss_2734.v0.x;
            lbl_1_bss_2614[arg0].pos.y += lbl_1_bss_2734.v0.y;
            lbl_1_bss_2614[arg0].pos.z += lbl_1_bss_2734.v0.z;
            lbl_1_bss_2734.v0.y -= lbl_1_bss_2734.grav;
            model->pos = lbl_1_bss_2614[arg0].pos;
            MgActorPosUpdate(lbl_1_bss_0.player[arg0]->actor, &lbl_1_bss_2614[arg0].pos);
            if (++lbl_1_bss_2734.cnt >= 10) {
                lbl_1_bss_2734.v0.y = 0.0f;
                lbl_1_bss_2734.cnt = 0;
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 5:
            lbl_1_bss_2614[arg0].pos.x += lbl_1_bss_2734.v0.x;
            lbl_1_bss_2614[arg0].pos.y += lbl_1_bss_2734.v0.y;
            lbl_1_bss_2614[arg0].pos.z += lbl_1_bss_2734.v0.z;
            lbl_1_bss_2734.v0.y -= lbl_1_bss_2734.grav;
            model->pos = lbl_1_bss_2614[arg0].pos;
            MgActorPosUpdate(lbl_1_bss_0.player[arg0]->actor, &lbl_1_bss_2614[arg0].pos);
            if (++lbl_1_bss_2734.cnt >= 10) {
                mot->shiftState = 1;
                mot->shiftMotNo = 2;
                mot->shiftTime0 = 0.0f;
                mot->shiftTime1 = 10.0f;
                mot->shiftAttr = 0;
                mot->attrReset = HU3D_MOTATTR_LOOP;
                lbl_1_bss_2734.cnt = 0;
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 6:
            lbl_1_bss_2614[arg0].pos.x += lbl_1_bss_2734.v1.x;
            lbl_1_bss_2614[arg0].pos.y += lbl_1_bss_2734.v1.y;
            lbl_1_bss_2614[arg0].pos.z += lbl_1_bss_2734.v1.z;
            lbl_1_bss_2734.v1.y -= lbl_1_bss_2734.grav;
            model->pos = lbl_1_bss_2614[arg0].pos;
            MgActorPosUpdate(lbl_1_bss_0.player[arg0]->actor, &lbl_1_bss_2614[arg0].pos);
            if (++lbl_1_bss_2734.cnt >= 8) {
                lbl_1_bss_2734.v1.y = 0.0f;
                lbl_1_bss_2734.cnt = 0;
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 7:
            lbl_1_bss_2614[arg0].pos.x += lbl_1_bss_2734.v1.x;
            lbl_1_bss_2614[arg0].pos.y += lbl_1_bss_2734.v1.y;
            lbl_1_bss_2614[arg0].pos.z += lbl_1_bss_2734.v1.z;
            lbl_1_bss_2734.v1.y -= lbl_1_bss_2734.grav;
            model->pos = lbl_1_bss_2614[arg0].pos;
            MgActorPosUpdate(lbl_1_bss_0.player[arg0]->actor, &lbl_1_bss_2614[arg0].pos);
            if (++lbl_1_bss_2734.cnt >= 8) {
                mot->shiftState = 1;
                mot->shiftMotNo = 2;
                mot->shiftTime0 = 0.0f;
                mot->shiftTime1 = 10.0f;
                mot->shiftAttr = 0;
                mot->attrReset = HU3D_MOTATTR_LOOP;
                lbl_1_bss_2614[arg0].pos.y = 100.0f;
                model->pos.y = 100.0f;
                lbl_1_bss_2734.cnt = 0;
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 8:
            if (mot->shiftState == 3) {
                mot->shiftState = 1;
                mot->shiftMotNo = 3;
                mot->shiftTime0 = 0.0f;
                mot->shiftTime1 = 8.0f;
                mot->shiftAttr = HU3D_MOTATTR_LOOP;
                mot->attrReset = 0;
                lbl_1_bss_2614[arg0].hitType++;
            }
            break;
        case 9:
            lbl_1_bss_2614[arg0].hitType = 0;
            ret = 1;
            break;
    }
    return ret;
}

// NONMATCHING: structdiff STRUCT OK~ (65%): original uses 7 callee-saved FPRs (we use 8) and a 0xF0 frame (ours 0x100).
s16 fn_1_92FC(s16 arg0)
{
    s16 ret = 0;
    f32 range[11][2] = {
        { 0.0f, 0.0f },
        { 400.0f, 650.0f },
        { 350.0f, 600.0f },
        { 300.0f, 550.0f },
        { 250.0f, 500.0f },
        { 200.0f, 450.0f },
        { 150.0f, 400.0f },
        { 100.0f, 350.0f },
        { 50.0f, 300.0f },
        { 0.0f, 250.0f },
        { 0.0f, 200.0f },
    };
    s16 i;
    s16 n;
    s16 k;
    s16 flag;
    s16 first;
#ifdef TARGET_PC
    s16 guard = 0;
#endif
    f32 dx;
    f32 dz;
    f32 dist;
    f32 ang;

    switch (lbl_1_bss_2F0.unk0) {
        case 0:
            if (arg0 != 0) {
                lbl_1_bss_2F0.unk6 = lbl_1_bss_45C.unk2052[lbl_1_bss_2F0.unk8];
            } else {
                lbl_1_bss_2F0.unk6 = 120;
            }
            lbl_1_bss_2F0.unk8++;
            lbl_1_bss_2F0.unk0++;
            break;
        case 1:
            if (lbl_1_bss_2F0.unk6-- < 0) {
                lbl_1_bss_2F0.unk6 = 0;
                lbl_1_bss_2F0.unk0++;
            }
            if (arg0 != 0) {
                lbl_1_bss_45C.unk217E++;
            }
            break;
        case 2:
            if (arg0 != 0) {
                lbl_1_bss_45C.unk217C++;
            }
            for (i = 0; i < 10; i++) {
                lbl_1_bss_2F0.idx[i] = -1;
            }
            if (arg0 != 0) {
                first = lbl_1_bss_45C.unk203E[lbl_1_bss_2F0.unk8];
            } else {
                first = frandmod(8);
            }
            lbl_1_bss_2F0.idx[0] = first + 15;
            for (n = 1; n <= lbl_1_bss_2F0.unk8; n++) {
                for (i = 0; i < 15; i++) {
                    for (k = 0, flag = 0; k < 10; k++) {
                        if (lbl_1_bss_2F0.idx[k] == i) {
                            flag = 1;
                        }
                    }
                    if (flag == 0 && lbl_1_bss_20[i].unk0 != 0) {
                        dx = MDL(lbl_1_bss_36A4[i].base).pos.x - MDL(lbl_1_bss_36A4[lbl_1_bss_2F0.idx[n - 1]].base).pos.x;
                        dz = MDL(lbl_1_bss_36A4[i].base).pos.z - MDL(lbl_1_bss_36A4[lbl_1_bss_2F0.idx[n - 1]].base).pos.z;
                        dist = sqrt(dx * dx + dz * dz);
                        if (range[lbl_1_bss_2F0.unk8][0] < dist && range[lbl_1_bss_2F0.unk8][1] > dist) {
                            lbl_1_bss_2F0.idx[n] = i;
                            lbl_1_bss_2F0.dist[n - 1] = dist;
                            ang = M541_RAD2DEG(acos(dx / (0.1f + dist)));
                            if ((f32)M541_RAD2DEG(asin(dz / (0.1f + dist))) < 0.0f) {
                                ang = 360.0f - ang;
                            }
                            lbl_1_bss_2F0.angle[n - 1] = ang;
                            break;
                        }
                    }
                }
                if (lbl_1_bss_2F0.idx[n] == -1) {
                    flag = 1;
                    break;
                }
            }
            if (flag == 0) {
                for (i = 15; i < 23; i++) {
                    if (arg0 == 0) {
                        // ORIGINAL BUG: i is reset every pass, so a failed range check loops forever
#ifdef TARGET_PC
                        if (++guard > 8) {
                            break;
                        }
#endif
                        i = (s16)((lbl_1_bss_2F0.idx[0] - 11) % 8) + 15;
                    }
                    if (lbl_1_bss_2F0.idx[0] != i) {
                        dx = MDL(lbl_1_bss_36A4[i].base).pos.x - MDL(lbl_1_bss_36A4[lbl_1_bss_2F0.idx[lbl_1_bss_2F0.unk8]].base).pos.x;
                        dz = MDL(lbl_1_bss_36A4[i].base).pos.z - MDL(lbl_1_bss_36A4[lbl_1_bss_2F0.idx[lbl_1_bss_2F0.unk8]].base).pos.z;
                        dist = sqrt(dx * dx + dz * dz);
                        if (range[lbl_1_bss_2F0.unk8][0] < dist && range[lbl_1_bss_2F0.unk8][1] > dist) {
                            lbl_1_bss_2F0.idx[lbl_1_bss_2F0.unk8 + 1] = i;
                            lbl_1_bss_2F0.dist[lbl_1_bss_2F0.unk8] = dist;
                            ang = M541_RAD2DEG(acos(dx / (0.1f + dist)));
                            if ((f32)M541_RAD2DEG(asin(dz / (0.1f + dist))) < 0.0f) {
                                ang = 360.0f - ang;
                            }
                            lbl_1_bss_2F0.angle[lbl_1_bss_2F0.unk8] = ang;
                            break;
                        }
                    }
                }
                for (i = 0; i <= lbl_1_bss_2F0.unk8 + 1; i++) {
                    if (lbl_1_bss_2F0.idx[i] == -1) {
                        i = 99;
                        for (n = 0; n < 10; n++) {
                            lbl_1_bss_2F0.idx[n] = -1;
                        }
                    }
                }
                if (lbl_1_bss_2F0.idx[0] != -1) {
                    lbl_1_bss_2F0.unk0++;
                }
            }
            break;
        case 3:
            for (i = 0; i < lbl_1_bss_2F0.unk8 + 2; i++) {
                MDL(i + 6).pos = MDL(lbl_1_bss_36A4[lbl_1_bss_2F0.idx[i]].base).pos;
                MDL(i + 6).pos.z -= 1.0f;
                Hu3DModelAttrReset(MDLID(i + 6), 1);
                Hu3DModelAttrSet(MDLID(i + 6), HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(MDLID(i + 6), 0.0f);
                Hu3DMotionSpeedSet(MDLID(i + 6), 4.0f);
            }
            for (i = 1; i < lbl_1_bss_2F0.unk8 + 1; i++) {
                lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].unk10 = 1;
                lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].saveVel = lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].vel;
                lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].vel.x = 0.0f;
                lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].vel.y = 0.0f;
                lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].vel.z = 0.0f;
            }
            if (arg0 != 0) {
                lbl_1_bss_2F0.unk6 = 60;
            } else {
                lbl_1_bss_2F0.unk6 = 120;
            }
            if (lbl_1_bss_2734.winner == 0) {
                omVibrate(WORK->ply[0].playerNo, lbl_1_bss_2F0.unk6 / 2, 6, 6);
                omVibrate(WORK->ply[1].playerNo, lbl_1_bss_2F0.unk6 / 2, 6, 6);
            }
            fn_1_270C(0);
            lbl_1_bss_2F0.unk0++;
            break;
        case 4:
            if (lbl_1_bss_2F0.unk6-- < 0) {
                for (i = 0; i < lbl_1_bss_2F0.unk8 + 1; i++) {
                    MDL(i + 0x10).pos = MDL(lbl_1_bss_36A4[lbl_1_bss_2F0.idx[i]].base).pos;
                    MDL(i + 0x10).pos.y -= 1.0f;
                    MDL(i + 0x10).pos.z -= 1.0f;
                    Hu3DModelAttrReset(MDLID(i + 0x10), 1);
                    Hu3DModelAttrSet(MDLID(i + 0x10), HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(MDLID(i + 0x10), 0.0f);
                    Hu3DMotionSpeedSet(MDLID(i + 0x10), 3.0f);
                    MDL(i + 0x10).rot.y = 90.0f + -lbl_1_bss_2F0.angle[i];
                    lbl_1_bss_2F0.scaleA[i].x = 0.7f;
                    lbl_1_bss_2F0.scaleA[i].z = lbl_1_bss_2F0.dist[i] / 1000.0f;
                }
                lbl_1_bss_2F0.unk4 = 1;
                if (arg0 != 0) {
                    lbl_1_bss_2F0.unk6 = 120;
                } else {
                    lbl_1_bss_2F0.unk6 = 120;
                }
                if (lbl_1_bss_2734.winner == 0) {
                    omVibrate(WORK->ply[0].playerNo, lbl_1_bss_2F0.unk6 / 2, 12, 0);
                    omVibrate(WORK->ply[1].playerNo, lbl_1_bss_2F0.unk6 / 2, 12, 0);
                }
                fn_1_29EC(0);
                fn_1_270C(2);
                lbl_1_bss_2F0.unk0++;
            }
            break;
        case 5:
            if (lbl_1_bss_2F0.unk6-- < 0) {
                for (i = 6; i <= 0x19; i++) {
                    Hu3DModelAttrSet(MDLID(i), 1);
                    Hu3DMotionTimeSet(MDLID(i), 0.0f);
                    Hu3DMotionSpeedSet(MDLID(i), 0.0f);
                }
                for (i = 1; i < lbl_1_bss_2F0.unk8 + 1; i++) {
                    lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].unk10 = 0;
                    lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].vel = lbl_1_bss_20[lbl_1_bss_2F0.idx[i]].saveVel;
                }
                fn_1_29EC(2);
                lbl_1_bss_2F0.unk4 = 0;
                lbl_1_bss_2F0.unk0 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

void fn_1_A884(void)
{
    s16 i = 0;

    switch (lbl_1_bss_2F0.unk164) {
        case 0:
            if (lbl_1_bss_2F0.unk166 >= 600 && lbl_1_bss_2F0.unk166 % 300 == 0 && lbl_1_bss_2F0.objNum < 15) {
                lbl_1_bss_2F0.unk164++;
            }
            break;
        case 1:
            i = fn_1_A9B8(lbl_1_bss_2F0.objNum, 1, 0.0f, 0.0f);
            if (i != 0) {
                lbl_1_bss_2F0.objNum++;
                lbl_1_bss_2F0.unk164 = 0;
            }
            break;
    }
    lbl_1_bss_2F0.unk166++;
}

// NONMATCHING: structdiff STRUCT OK~ (70%): stack temp layout / re-extension only.
s16 fn_1_A9B8(s16 arg0, s16 arg1, f32 arg2, f32 arg3)
{
    M541Mdl *base;
    M541Mdl *anim;
    M541Mdl *shadow;
    s16 ret;
    s16 tries;
    s16 bad;
    s16 sum;
    s16 i;
    f32 sq;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 ang;
    f32 rad;

    base = &MDL(lbl_1_bss_36A4[arg0].base);
    anim = &MDL(lbl_1_bss_36A4[arg0].anim);
    shadow = &MDL(lbl_1_bss_36A4[arg0].shadow);
    ret = 0;
    tries = 0;
    sum = 0;
    switch (lbl_1_bss_20[arg0].unk4) {
        case 0:
            if (arg1 == 0) {
                {
                    ang = 10.0f * frandmod(36);
                    rad = 10.0f * (1.0f + frandmod(8));
                    ang = frandmod(360);
                    lbl_1_bss_20[arg0].ang = ang;
                    base->pos.x = arg2 + rad * cos(M541_DEG2RAD(ang));
                    base->pos.y = 0.0f;
                    base->pos.z = arg3 + rad * sin(M541_DEG2RAD(ang));
                }
            } else if (arg1 == 1) {
                {
                    ang = lbl_1_bss_45C.spawn[arg0].x;
                    rad = lbl_1_bss_45C.spawn[arg0].y;
                    lbl_1_bss_20[arg0].ang = lbl_1_bss_45C.spawn[arg0].z;
                    base->pos.x = arg2 + rad * cos(M541_DEG2RAD(ang));
                    base->pos.y = 0.0f;
                    base->pos.z = arg3 + rad * sin(M541_DEG2RAD(ang));
                }
            } else if (arg1 == 2) {
                {
                    lbl_1_bss_20[arg0].ang = frandmod(360);
                    do {
                        ang = frandmod(360);
                        rad = 61.0f + frandmod(120);
                        base->pos.x = rad * cos(M541_DEG2RAD(ang));
                        base->pos.y = 0.0f;
                        base->pos.z = rad * sin(M541_DEG2RAD(ang));
                        tries++;
                        bad = 0;
                        for (i = 0; i < 15; i++) {
                            if (lbl_1_bss_20[i].unk2 != 0) {
                                dx = base->pos.x - MDL(lbl_1_bss_36A4[i].base).pos.x;
                                dz = base->pos.z - MDL(lbl_1_bss_36A4[i].base).pos.z;
                                sq = dx * dx + dz * dz;
                                dist = sqrt(sq);
                                if (dist < 61.0f && tries < 10000) {
                                    bad = 1;
                                    break;
                                }
                            }
                        }
                    } while (bad != 0);
                }
            }
            anim->pos = base->pos;
            shadow->pos = base->pos;
            Hu3DModelAttrReset(base->id, 1);
            Hu3DModelAttrReset(anim->id, 1);
            Hu3DModelAttrSet(anim->id, HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(anim->id, frandmod(90));
            Hu3DMotionSpeedSet(anim->id, 2.0f);
            MDL(lbl_1_bss_36A4[arg0].base).rot.y = 90.0f + -lbl_1_bss_20[arg0].ang;
            Hu3DModelTPLvlSet(base->id, lbl_1_bss_20[arg0].unkC);
            Hu3DModelTPLvlSet(shadow->id, lbl_1_bss_20[arg0].unkC);
            Hu3DModelShadowDispOn(shadow->id);
            lbl_1_bss_20[arg0].unk2 = 1;
            lbl_1_bss_20[arg0].unk4++;
            break;
        case 1:
            sum = sum + fn_1_1850(&base->pos.y, 90.0f, 0.0f, 200.0f);
            sum = sum + fn_1_1850(&anim->pos.y, 90.0f, 0.0f, 200.0f);
            sum = sum + fn_1_1850(&shadow->pos.y, 90.0f, 0.0f, 200.0f);
            if ((lbl_1_bss_20[arg0].unkC += 0.012f) >= 1.0f) {
                lbl_1_bss_20[arg0].unkC = 1.0f;
            } else {
                sum = 1;
            }
            Hu3DModelTPLvlSet(base->id, lbl_1_bss_20[arg0].unkC);
            Hu3DModelTPLvlSet(shadow->id, lbl_1_bss_20[arg0].unkC);
            if (sum == 0) {
                lbl_1_bss_20[arg0].vel.x = lbl_1_bss_2F0.speed * cos(M541_DEG2RAD(lbl_1_bss_20[arg0].ang));
                lbl_1_bss_20[arg0].vel.y = 0.0f;
                lbl_1_bss_20[arg0].vel.z = lbl_1_bss_2F0.speed * sin(M541_DEG2RAD(lbl_1_bss_20[arg0].ang));
                lbl_1_bss_20[arg0].unk0 = 1;
                lbl_1_bss_20[arg0].unk4 = 1;
                ret = 1;
            }
            break;
    }
    return ret;
}

// CPU: pick an approach angle towards the other player. Casts 20 probes (10 deg apart, +-100 deg around the
// direction to the other player), shortens them against the arena wall path and the objects, then checks the
// best probe is inside the arena. Writes the two points lbl_1_bss_2734.p0 / p1 (x,z), returns 1 on success.
s16 fn_1_B4E0(s16 arg0)
{
    HU3DMODEL *other;
    HU3DMODEL *me;
    f32 cx, cz;
    f32 boxMinX, boxMaxX, boxMinZ, boxMaxZ;
    f32 baseAng;
    f32 ang;
    f32 ang2;
    f32 px, pz;
    f32 dx, dz;
    f32 a, b;
    f32 c;
    f32 wx, wz;
    f32 hx, hz;
    f32 t;
    f32 xlo, xhi, zlo, zhi;
    f32 flagX, flagZ;
    f32 cosv;
    f32 len;
    f32 qx, qz;
    f32 d0, d1;
    f32 ok;
    f32 hit[20][3];
    f32 minHit[20];
    f32 minObj[20];
    s16 order[20];
    s16 order2[20];
    s16 i, j, k;
    s16 ret;

    other = &Hu3DData[MDLID((arg0 ^ 1) + 0x6A)];
    me = &Hu3DData[MDLID(arg0 + 0x6A)];
    ret = 0;
    boxMinX = other->pos.x - 150.0f;
    boxMaxX = 150.0f + other->pos.x;
    boxMinZ = other->pos.z - 110.0f;
    boxMaxZ = 300.0f + other->pos.z;
    if (me->pos.x >= boxMinX && me->pos.x <= boxMaxX && me->pos.z >= boxMinZ && me->pos.z <= boxMaxZ) {
        dx = me->pos.x - other->pos.x;
        dz = me->pos.z - other->pos.z;
        len = sqrt(dx * dx + dz * dz);
        baseAng = M541_RAD2DEG(acos(dx / (0.1f + len)));
        if ((f32)M541_RAD2DEG(asin(dz / (0.1f + len))) < 0.0f) {
            baseAng = 360.0f - baseAng;
        }
        for (i = 0; i < 20; i++) {
            minHit[i] = 2000.0f;
            minObj[i] = 2000.0f;
            order[i] = i;
            order2[i] = i;
        }
        cx = me->pos.x;
        cz = me->pos.z;
        i = 15;
        ang = baseAng - 100.0f;
        for (k = 0; ang < 100.0f + baseAng; ang += 10.0f, k++) {
            px = cx + 10.0 * cos(M541_DEG2RAD(ang));
            pz = cz + 10.0 * sin(M541_DEG2RAD(ang));
            dz = pz - cz;
            dx = cx - px;
            c = -dz * cx - dx * cz;
            // probe against the wall path segments
            for (j = 0; j < lbl_1_bss_45C.nodeCnt[i] - 1; j++) {
                if (lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j]].x < lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j + 1]].x) {
                    xlo = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j]].x;
                    xhi = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j + 1]].x;
                } else {
                    xlo = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j + 1]].x;
                    xhi = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j]].x;
                }
                if (lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j]].z < lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j + 1]].z) {
                    zlo = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j]].z;
                    zhi = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j + 1]].z;
                } else {
                    zlo = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j + 1]].z;
                    zhi = lbl_1_bss_45C.trail[i][lbl_1_bss_45C.nodeList[i][j]].z;
                }
#ifdef TARGET_PC
                if (j >= 8) { // ORIGINAL BUG: lbl_1_data_3E8 has 8 entries but nodeCnt[15] - 1 may be larger
                    break;
                }
#endif
                a = lbl_1_data_3E8[j][0];
                b = lbl_1_data_3E8[j][1];
                t = lbl_1_data_3E8[j][2];
                flagX =sqrt(dz * dz + dx * dx) * sqrt(a * a + b * b);
                if (flagX != 0.0f) {
                    cosv = (dz * a + dx * b) / flagX;
                } else {
                    cosv = 0.0f;
                }
                if (cosv != 0.0f) {
#ifdef TARGET_PC
                    wx = 0.0f; // ORIGINAL BUG: wx/wz are uninitialised when no axis case below matches
                    wz = 0.0f;
#endif
                    if (dz != 0.0f && dx != 0.0f && a != 0.0f && b != 0.0f) {
                        d0 = a * (-dx / dz);
                        d1 = -1.0f * (a * (-c / dz));
                        d0 += b;
                        d1 -= t;
                        if (d0 != 0.0f) {
                            wz = d1 / d0;
                        } else {
                            wz = 0.0f;
                        }
                        wx = (-b * wz - t) / a;
                    } else if (dz == 0.0f && dx != 0.0f && a != 0.0f && b != 0.0f) {
                        wz = -c / dx;
                        wx = (-b * wz - t) / a;
                    } else if (dz != 0.0f && dx == 0.0f && a != 0.0f && b != 0.0f) {
                        wx = -c / dz;
                        wz = (-a * wx - t) / b;
                    } else if (dz != 0.0f && dx != 0.0f && a == 0.0f && b != 0.0f) {
                        wz = -t / b;
                        wx = (-dx * wz - c) / dz;
                    } else if (dz != 0.0f && dx != 0.0f && a != 0.0f && b == 0.0f) {
                        wx = -t / a;
                        wz = (-dz * wx - c) / dx;
                    } else if (dz == 0.0f && dx != 0.0f && a != 0.0f && b == 0.0f) {
                        wz = -c / dx;
                        wx = -t / a;
                    } else if (dz != 0.0f && dx == 0.0f && a == 0.0f && b != 0.0f) {
                        wx = -c / dz;
                        wz = -t / b;
                    }
                    if (wx >= xlo && wx <= xhi && wz >= zlo && wz <= zhi) {
                        hx = wx - cx;
                        hz = wz - cz;
                        flagX = 0.0f;
                        flagZ = 0.0f;
                        ang2 = ang;
                        if (ang < 0.0f) {
                            ang2 = 360.0f + ang;
                        }
                        if ((ang2 >= 0.0f && ang2 < 90.0f) || (ang2 > 270.0f && ang2 <= 360.0f)) {
                            if (hx > 0.0f) {
                                flagX = 1.0f;
                            }
                        } else if (ang2 == 90.0f || ang2 == 270.0f) {
                            flagX = 1.0f;
                        } else if (hx < 0.0f) {
                            flagX = 1.0f;
                        }
                        if (ang2 > 0.0f && ang2 < 180.0f) {
                            if (hz > 0.0f) {
                                flagZ = 1.0f;
                            }
                        } else if (ang2 == 0.0f || ang2 == 180.0f || ang2 == 360.0f) {
                            flagZ = 1.0f;
                        } else if (hz < 0.0f) {
                            flagZ = 1.0f;
                        }
                        if (flagX != 0.0f && flagZ != 0.0f) {
                            len = sqrt(hx * hx + hz * hz);
                            if (len < minHit[k]) {
                                minHit[k] = len;
                                hit[k][0] = wx;
                                hit[k][2] = wz;
                            }
                        }
                    }
                } else {
                    minHit[k] = 0.0f;
                }
            }
            // probe against the objects
            for (j = 0; j < lbl_1_bss_2F0.objNum; j++) {
                wx = px - cx;
                wz = pz - cz;
                d0 = wx * wx + wz * wz;
                t = -1.0f * (wx * (px - MDL_B(j).pos.x) + wz * (pz - MDL_B(j).pos.z));
                if (d0 != 0.0f) {
                    d1 = t / d0;
                } else {
                    d1 = 0.0f;
                }
                qx = px + wx * d1;
                qz = pz + wz * d1;
                hx = qx - cx;
                hz = qz - cz;
                flagX = 0.0f;
                flagZ = 0.0f;
                ang2 = ang;
                if (ang < 0.0f) {
                    ang2 = 360.0f + ang;
                }
                if ((ang2 >= 0.0f && ang2 < 90.0f) || (ang2 > 270.0f && ang2 <= 360.0f)) {
                    if (hx > 0.0f) {
                        flagX = 1.0f;
                    }
                } else if (ang2 == 90.0f || ang2 == 270.0f) {
                    flagX = 1.0f;
                } else if (hx < 0.0f) {
                    flagX = 1.0f;
                }
                if (ang2 > 0.0f && ang2 < 180.0f) {
                    if (hz > 0.0f) {
                        flagZ = 1.0f;
                    }
                } else if (ang2 == 0.0f || ang2 == 180.0f || ang2 == 360.0f) {
                    flagZ = 1.0f;
                } else if (hz < 0.0f) {
                    flagZ = 1.0f;
                }
                if (flagX != 0.0f && flagZ != 0.0f) {
                    wx = MDL_B(j).pos.x - qx;
                    wz = MDL_B(j).pos.z - qz;
                    len = sqrt(wx * wx + wz * wz);
                    if (len < 70.0f) {
                        len = sqrt(hx * hx + hz * hz);
                        if (len <= minObj[k]) {
                            minObj[k] = len;
                        }
                    }
                }
            }
        }
        // sort the probes (best first by minHit)
        for (i = 0; i < 20; i++) {
            for (j = i; j < 20; j++) {
                if (minHit[i] <= minHit[j] && minHit[j] != 2000.0f) {
                    t = minHit[i];
                    minHit[i] = minHit[j];
                    minHit[j] = t;
                    k = order[i];
                    order[i] = order[j];
                    order[j] = k;
                }
            }
        }
        // pass 1: first probe (in order) whose obstacle distance is >= 150, inside the arena and the box
        ok = 0.0f;
        for (i = 0; i < 20; i++) {
            if (!(minObj[order[i]] >= 150.0f)) {
                continue;
            }
            ang = (baseAng - 100.0f) + 10.0f * (f32)order[i];
            px = me->pos.x + 150.0 * cos(M541_DEG2RAD(ang));
            pz = me->pos.z + 150.0 * sin(M541_DEG2RAD(ang));
            if (!(-px + pz > -784.0f) || !(px < 554.0f) || !(px + pz < 784.0f) || !(pz < 554.0f)
                || !(-px + pz < 784.0f) || !(px > -554.0f) || !(px + pz > -784.0f) || !(pz > -554.0f)) {
                continue;
            }
            if (px >= boxMinX && px <= boxMaxX && pz >= boxMinZ && pz <= boxMaxZ) {
                continue;
            }
            break;
        }
        if (i >= 20) {
            ok = 1.0f;
        }
        // pass 2: same without the obstacle test
        if (ok == 1.0f) {
            for (i = 0; i < 20; i++) {
                ang = (baseAng - 100.0f) + 10.0f * (f32)order[i];
                px = me->pos.x + 150.0 * cos(M541_DEG2RAD(ang));
                pz = me->pos.z + 150.0 * sin(M541_DEG2RAD(ang));
                if (!(-px + pz > -784.0f) || !(px < 554.0f) || !(px + pz < 784.0f) || !(pz < 554.0f)
                    || !(-px + pz < 784.0f) || !(px > -554.0f) || !(px + pz > -784.0f) || !(pz > -554.0f)) {
                    continue;
                }
                if (px >= boxMinX && px <= boxMaxX && pz >= boxMinZ && pz <= boxMaxZ) {
                    continue;
                }
                break;
            }
            ok = 0.0f;
            if (i >= 20) {
                ok = 1.0f;
            }
        }
        // pass 3: only the arena test
        if (ok == 1.0f) {
            for (i = 0; i < 20; i++) {
                ang = (baseAng - 100.0f) + 10.0f * (f32)order[i];
                px = me->pos.x + 150.0 * cos(M541_DEG2RAD(ang));
                pz = me->pos.z + 150.0 * sin(M541_DEG2RAD(ang));
                if (!(-px + pz > -784.0f) || !(px < 554.0f) || !(px + pz < 784.0f) || !(pz < 554.0f)
                    || !(-px + pz < 784.0f) || !(px > -554.0f) || !(px + pz > -784.0f) || !(pz > -554.0f)) {
                    continue;
                }
                break;
            }
            ok = 0.0f;
            if (i >= 20) {
                ok = 1.0f;
            }
        }
        if (ok != 1.0f) {
            lbl_1_bss_2734.p0.x = me->pos.x + 100.0 * cos(M541_DEG2RAD(ang));
            lbl_1_bss_2734.p0.z = me->pos.z + 100.0 * sin(M541_DEG2RAD(ang));
            lbl_1_bss_2734.p1.x = lbl_1_bss_2734.p0.x + 50.0 * cos(M541_DEG2RAD(ang));
            lbl_1_bss_2734.p1.z = lbl_1_bss_2734.p0.z + 50.0 * sin(M541_DEG2RAD(ang));
            ret = 1;
        } else {
            lbl_1_bss_2734.p0.x = 0.0f;
            lbl_1_bss_2734.p0.z = 0.0f;
            lbl_1_bss_2734.p1.x = 0.0f;
            lbl_1_bss_2734.p1.z = 0.0f;
            ret = 0;
        }
        for (i = 0; i < 2; i++) {
            if ((s32)lbl_1_bss_2734.p0.x > 700 || (s32)lbl_1_bss_2734.p0.x < -700 || (s32)lbl_1_bss_2734.p0.z > 700
                || (s32)lbl_1_bss_2734.p0.z < -700 || (s32)lbl_1_bss_2734.p1.x > 700 || (s32)lbl_1_bss_2734.p1.x < -700
                || (s32)lbl_1_bss_2734.p1.z > 700 || (s32)lbl_1_bss_2734.p1.z < -700) {
                lbl_1_bss_2734.p0.x = 0.0f;
                lbl_1_bss_2734.p0.z = 0.0f;
                lbl_1_bss_2734.p1.x = 0.0f;
                lbl_1_bss_2734.p1.z = 0.0f;
                ret = 0;
            }
        }
    } else {
        ret = 0;
    }
    return ret;
}

s32 fn_1_DDCC(void)
{
    M541MotState *mot0 = &WORK->mot[0];
    M541MotState *mot1 = &WORK->mot[1];
    s32 ret = 0;
    s16 ok = 1;
    s16 i;
    f32 unused[32] = { 0.0f, -200.0f, 200.0f, -120.0f, -200.0f, 100.0f, 0.0f, 220.0f, 300.0f, 0.0f, -300.0f, 0.0f, 0.0f, -300.0f };

    switch (lbl_1_bss_2734.phase) {
        case 4:
            break;
        case 0:
            fn_1_2614();
            fn_1_270C(1);
            lbl_1_bss_2734.phase++;
            break;
        case 1:
            fn_1_92FC(0);
            if (lbl_1_bss_2F0.unk0 == 5) {
                mot0->motNo = 4;
                mot0->speed = 1.0f;
                mot0->time = 0.0f;
                mot0->attrSet = 0;
                mot0->attrReset = HU3D_MOTATTR_LOOP;
                mot1->motNo = 4;
                mot1->speed = 1.0f;
                mot1->time = 0.0f;
                mot1->attrSet = 0;
                mot1->attrReset = HU3D_MOTATTR_LOOP;
                mot0->chainOn = 1;
                mot0->chainMotNo = 0;
                mot0->chainTime = 1.0f;
                mot0->chainAttrSet = HU3D_MOTATTR_LOOP;
                mot0->chainAttrReset = 0;
                mot1->chainOn = 1;
                mot1->chainMotNo = 0;
                mot1->chainTime = 1.0f;
                mot1->chainAttrSet = HU3D_MOTATTR_LOOP;
                mot1->chainAttrReset = 0;
                lbl_1_bss_2734.phase++;
            }
            break;
        case 2:
            if (fn_1_92FC(0) != 0) {
                lbl_1_bss_2F0.unk8 = 0;
                lbl_1_bss_2734.phase++;
            }
            break;
        case 3:
            for (i = 0; i < 7; i++) {
                ok = ok * fn_1_A9B8(lbl_1_bss_2F0.objNum + i, 2, 0.0f, 0.0f);
            }
            if (ok != 0) {
                lbl_1_bss_2F0.objNum += 7;
                lbl_1_bss_2734.phase++;
            }
            break;
    }
    return ret;
}

s32 fn_1_E0A4(void)
{
    HU3DMODEL *model;
    M541MotState *mot;
    M541Mdl *m0;
    M541Mdl *m1;
    M541Mdl *m2;
    s32 ret;
    s32 sum;
    s16 i;
    s16 cnt;
    f32 speed;

    model = &Hu3DData[MDLID((lbl_1_bss_2734.winner & 1) + 0x6A)];
    mot = &WORK->mot[lbl_1_bss_2734.winner & 1];
    ret = 0;
    sum = 0;
    switch (lbl_1_bss_2734.phase) {
        case 0:
            for (i = 6; i <= 0x23; i++) {
                Hu3DModelAttrSet(MDLID(i), 1);
            }
            for (i = 15; i < 23; i++) {
                lbl_1_bss_20[i].unkC = 1.0f;
                lbl_1_bss_20[i].unk2 = 1;
            }
            for (i = 0; i < 23; i++) {
                if (lbl_1_bss_20[i].unk2 != 0) {
                    m0 = &MDL(lbl_1_bss_36A4[i].base);
                    lbl_1_bss_20[i].vel.y = 200.0f;
                    lbl_1_bss_20[i].unkC = 1.0f;
                }
            }
            fn_1_29EC(0);
            fn_1_29EC(1);
            fn_1_29EC(2);
            lbl_1_bss_2734.phase++;
            break;
        case 1:
            for (i = 0, cnt = 0; i < 23; i++) {
                if (lbl_1_bss_20[i].unk2 != 0) {
                    cnt++;
                    m0 = &MDL(lbl_1_bss_36A4[i].base);
                    m1 = &MDL(lbl_1_bss_36A4[i].anim);
                    m2 = &MDL(lbl_1_bss_36A4[i].shadow);
                    speed = 60.0f;
                    sum = sum + fn_1_1850(&m0->pos.y, speed, lbl_1_bss_20[i].vel.y, 0.0f);
                    sum = sum + fn_1_1850(&m1->pos.y, speed, lbl_1_bss_20[i].vel.y, 0.0f);
                    sum = sum + fn_1_1850(&m2->pos.y, speed, lbl_1_bss_20[i].vel.y, 0.0f);
                    if ((lbl_1_bss_20[i].unkC -= 0.02f) <= 0.0f) {
                        lbl_1_bss_20[i].unkC = 0.0f;
                    } else {
                        sum = 1;
                    }
                    Hu3DModelTPLvlSet(m0->id, lbl_1_bss_20[i].unkC);
                    Hu3DModelTPLvlSet(m1->id, lbl_1_bss_20[i].unkC);
                    Hu3DModelTPLvlSet(m2->id, lbl_1_bss_20[i].unkC);
                    if ((s16)sum == 0) {
                        lbl_1_bss_20[i].unk0 = 0;
                        lbl_1_bss_20[i].unk2 = 0;
                        Hu3DModelAttrSet(m0->id, 1);
                        Hu3DModelAttrSet(m1->id, 1);
                        Hu3DModelAttrSet(m2->id, 1);
                    }
                }
            }
            if (cnt == 0 || lbl_1_bss_36A0++ > 80) {
                for (i = 6; i <= 0x68; i++) {
                    Hu3DModelAttrSet(MDLID(i), 1);
                }
                lbl_1_bss_2734.phase++;
            }
            break;
        case 2:
            if (lbl_1_bss_2734.winner != 0) {
                if (model->rot.y <= 1.0f && model->rot.y >= -1.0f) {
                    lbl_1_bss_2734.phase = 4;
                } else {
                    lbl_1_bss_2734.unk8 = model->rot.y;
                    mot->shiftState = 1;
                    mot->shiftMotNo = 1;
                    mot->shiftTime0 = 0.0f;
                    mot->shiftTime1 = 4.0f;
                    mot->shiftAttr = 0;
                    mot->attrReset = HU3D_MOTATTR_LOOP;
                    lbl_1_bss_2734.phase = 3;
                }
            } else {
                lbl_1_bss_2734.phase = 5;
            }
            break;
        case 3:
            speed = 30.0f;
            sum = sum + fn_1_1850(&model->rot.y, speed, lbl_1_bss_2734.unk8, 0.0f);
            if ((s16)sum == 0) {
                mot->shiftState = 1;
                mot->shiftMotNo = 0;
                mot->shiftTime0 = 0.0f;
                mot->shiftTime1 = 4.0f;
                mot->shiftAttr = 0;
                mot->attrReset = HU3D_MOTATTR_LOOP;
                lbl_1_bss_2734.phase++;
            }
            break;
        case 4:
            speed = 30.0f;
            sum = sum + fn_1_1850(&lbl_1_bss_1C->center.x, speed, lbl_1_data_1F8[1].target.x, model->pos.x);
            sum = sum + fn_1_1850(&lbl_1_bss_1C->center.y, speed, lbl_1_data_1F8[1].target.y, 70.0f + model->pos.y);
            sum = sum + fn_1_1850(&lbl_1_bss_1C->center.z, speed, lbl_1_data_1F8[1].target.z, model->pos.z);
            sum = sum + fn_1_1850(&lbl_1_bss_1C->rot.x, speed, lbl_1_data_1F8[1].rot.x, -18.0f);
            sum = sum + fn_1_1850(&lbl_1_bss_1C->zoom, speed, lbl_1_data_1F8[1].zoom, 500.0f);
            if ((s16)sum == 0) {
                lbl_1_bss_2734.phase++;
            }
            break;
        case 5:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_E900(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
    }
    return 0;
}

void fn_1_E91C(MGACTOR *actor, int param)
{
    s32 tmp;

    tmp = actor->param;
}

// Collision resolution: objects vs objects (bounce, keep speed), objects vs the 8 arena walls (reflect the
// heading), players vs objects / the chain / the walls (sets hud.input = 2 = hit).
// NONMATCHING: structure and values identical; the original keeps the wall-distance numerator (-1.0f * (...)) in a callee-saved
// FPR (one more FP local) where this spills it to the stack, which only shifts one branch target by the spill/reload pair.
void fn_1_E930(void)
{
    s16 u0 = 0;
    s16 u1 = 0;
    s16 u2 = 0;
    f32 r0 = 30.0f;
    f32 r1 = 30.000002f;
    f32 r2 = 10.0f;
    f32 tbl[8] = { 90.0f, 180.0f, -90.0f, 0.0f, 90.0f, -180.0f, -90.0f, 0.0f };
    f32 t;
    f32 d;
    f32 dx, dz;
    f32 nx, nz;
    f32 ux, uz;
    f32 va, vb, vc, vd;
    f32 len0, len1;
    f32 s0, s1;
    f32 ang;
    f32 foot_x, fz;
    f32 sc, pr;
    f32 lo_x, hi_x, lo_z;
    f32 side;
    s16 i, j;
    s16 a;

    for (i = 0; i < 15; i++) {
        if (lbl_1_bss_20[i].unk0 != 0 && lbl_1_bss_20[i].unk10 == 0) {
            for (j = 0; j < 15; j++) {
                if (lbl_1_bss_20[j].unk0 != 0 && i != j) {
                    dx = MDL_B(j).pos.x - MDL_B(i).pos.x;
                    dz = MDL_B(j).pos.z - MDL_B(i).pos.z;
                    d = sqrt(dx * dx + dz * dz);
                    if (d < r0 + r1) {
                        if (d <= 1.0f) {
                            d = 1.0f;
                        }
                        sc = (10.0f + (r0 + r1)) / d;
                        dx *= sc;
                        dz *= sc;
                        MDL_B(i).pos.x = MDL_B(j).pos.x - dx;
                        MDL_B(i).pos.z = MDL_B(j).pos.z - dz;
                        d = sqrt((MDL_B(j).pos.x - MDL_B(i).pos.x) * (MDL_B(j).pos.x - MDL_B(i).pos.x)
                                 + (MDL_B(j).pos.z - MDL_B(i).pos.z) * (MDL_B(j).pos.z - MDL_B(i).pos.z));
                        if (d <= 1.0f) {
                            d = 1.0f;
                        }
                        uz = ux = 0.0f;
                        uz = (MDL_B(j).pos.z - MDL_B(i).pos.z) / d;
                        ux = (MDL_B(j).pos.x - MDL_B(i).pos.x) / d;
                        if (uz == 0.0f && ux == 0.0f) {
                            uz = 1.0f;
                            ux = 0.0f;
                        }
                        va = ux * lbl_1_bss_20[j].vel.x + uz * lbl_1_bss_20[j].vel.z;
                        vb = uz * -lbl_1_bss_20[i].vel.x + ux * lbl_1_bss_20[i].vel.z;
                        vc = ux * lbl_1_bss_20[i].vel.x + uz * lbl_1_bss_20[i].vel.z;
                        vd = uz * -lbl_1_bss_20[j].vel.x + ux * lbl_1_bss_20[j].vel.z;
                        fz = vd;
                        lbl_1_bss_20[i].vel.x = va * ux - vb * uz;
                        lbl_1_bss_20[i].vel.z = vb * ux + va * uz;
                        lbl_1_bss_20[j].vel.x = vc * ux - vd * uz;
                        lbl_1_bss_20[j].vel.z = fz * ux + vc * uz;
                        len0 = sqrt(lbl_1_bss_20[i].vel.x * lbl_1_bss_20[i].vel.x + lbl_1_bss_20[i].vel.z * lbl_1_bss_20[i].vel.z);
                        len1 = sqrt(lbl_1_bss_20[j].vel.x * lbl_1_bss_20[j].vel.x + lbl_1_bss_20[j].vel.z * lbl_1_bss_20[j].vel.z);
                        if (len0 != 0.0f) {
                            s0 = lbl_1_bss_2F0.speed / len0;
                        } else {
                            s0 = 0.0f;
                        }
                        if (len1 != 0.0f) {
                            s1 = lbl_1_bss_2F0.speed / len1;
                        } else {
                            s1 = 0.0f;
                        }
                        lbl_1_bss_20[i].vel.x *= s0;
                        lbl_1_bss_20[i].vel.z *= s0;
                        lbl_1_bss_20[j].vel.x *= s1;
                        lbl_1_bss_20[j].vel.z *= s1;
                        ang = M541_RAD2DEG(acos(lbl_1_bss_20[i].vel.x / (0.1f + lbl_1_bss_2F0.speed)));
                        if ((f32)M541_RAD2DEG(asin(lbl_1_bss_20[i].vel.z / (0.1f + lbl_1_bss_2F0.speed))) < 0.0f) {
                            ang = 360.0f - ang;
                        }
                        lbl_1_bss_20[i].ang = ang;
                        lbl_1_bss_20[i].vel.x = lbl_1_bss_2F0.speed * cos(M541_DEG2RAD(lbl_1_bss_20[i].ang));
                        lbl_1_bss_20[i].vel.y = 0.0f;
                        lbl_1_bss_20[i].vel.z = lbl_1_bss_2F0.speed * sin(M541_DEG2RAD(lbl_1_bss_20[i].ang));
                        if (lbl_1_bss_20[j].unk10 == 0) {
                            ang = M541_RAD2DEG(acos(lbl_1_bss_20[j].vel.x / (0.1f + lbl_1_bss_2F0.speed)));
                            if ((f32)M541_RAD2DEG(asin(lbl_1_bss_20[j].vel.z / (0.1f + lbl_1_bss_2F0.speed))) < 0.0f) {
                                ang = 360.0f - ang;
                            }
                            lbl_1_bss_20[j].ang = ang;
                            lbl_1_bss_20[j].vel.x = lbl_1_bss_2F0.speed * cos(M541_DEG2RAD(lbl_1_bss_20[j].ang));
                            lbl_1_bss_20[j].vel.y = 0.0f;
                            lbl_1_bss_20[j].vel.z = lbl_1_bss_2F0.speed * sin(M541_DEG2RAD(lbl_1_bss_20[j].ang));
                        }
                    }
                }
            }
            dx = MDL_B(i).pos.x;
            dz = MDL_B(i).pos.z;
            for (j = 0; j < 8; j++) {
                dx = lbl_1_data_368[j][0] - lbl_1_data_368[j][2];
                dz = lbl_1_data_368[j][1] - lbl_1_data_368[j][3];
                d = dx * dx + dz * dz;
                if (d != 0.0f) {
                    pr = (-1.0f * (dx * (lbl_1_data_368[j][0] - MDL_B(i).pos.x) + dz * (lbl_1_data_368[j][1] - MDL_B(i).pos.z))) / d;
                } else {
                    pr = 0.0f;
                }
                foot_x = dx * pr + lbl_1_data_368[j][0];
                fz = dz * pr + lbl_1_data_368[j][1];
                nx = MDL_B(i).pos.x - foot_x;
                nz = MDL_B(i).pos.z - fz;
                d = sqrt(nx * nx + nz * nz);
                if (d < r1) {
                    if (d <= 1.0f) {
                        d = 1.0f;
                    }
                    sc = r1 / d;
                    MDL_B(i).pos.x = foot_x + nx * sc;
                    MDL_B(i).pos.z = fz + nz * sc;
                    lbl_1_bss_20[i].ang = 360.0f - lbl_1_bss_20[i].ang;
                    lbl_1_bss_20[i].ang += tbl[j];
                    if (lbl_1_bss_20[i].ang >= 360.0f) {
                        lbl_1_bss_20[i].ang -= 360.0f;
                    }
                    lbl_1_bss_20[i].vel.x = lbl_1_bss_2F0.speed * cos(M541_DEG2RAD(lbl_1_bss_20[i].ang));
                    lbl_1_bss_20[i].vel.y = 0.0f;
                    lbl_1_bss_20[i].vel.z = lbl_1_bss_2F0.speed * sin(M541_DEG2RAD(lbl_1_bss_20[i].ang));
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2614[i].input != 2) {
            for (j = 0; j < 15; j++) {
                if (lbl_1_bss_20[j].unk0 != 0) {
                    dx = MDL_B(j).pos.x - lbl_1_bss_2614[i].pos.x;
                    dz = MDL_B(j).pos.z - lbl_1_bss_2614[i].pos.z;
                    d = sqrt(dx * dx + dz * dz);
                    if (d < r0 + r1) {
                        if (d <= 1.0f) {
                            d = 1.0f;
                        }
                        sc = (r0 + r1) / d;
                        dx *= sc;
                        dz *= sc;
                        lbl_1_bss_2614[i].input = 2;
                    }
                }
            }
            if (lbl_1_bss_2F0.unk4 != 0) {
                for (j = 0; j < lbl_1_bss_2F0.unk8 + 1; j++) {
                    if (MDL_B(lbl_1_bss_2F0.idx[j]).pos.x < MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.x) {
                        lo_x = MDL_B(lbl_1_bss_2F0.idx[j]).pos.x;
                        hi_x = MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.x;
                    } else {
                        lo_x = MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.x;
                        hi_x = MDL_B(lbl_1_bss_2F0.idx[j]).pos.x;
                    }
                    if (MDL_B(lbl_1_bss_2F0.idx[j]).pos.z < MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.z) {
                        lo_z = MDL_B(lbl_1_bss_2F0.idx[j]).pos.z;
                        fz = MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.z;
                    } else {
                        lo_z = MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.z;
                        fz = MDL_B(lbl_1_bss_2F0.idx[j]).pos.z;
                    }
                    if (r0 + lbl_1_bss_2614[i].pos.x >= lo_x && lbl_1_bss_2614[i].pos.x - r0 <= hi_x
                        && r0 + lbl_1_bss_2614[i].pos.z >= lo_z && lbl_1_bss_2614[i].pos.z - r0 <= fz) {
                        dx = MDL_B(lbl_1_bss_2F0.idx[j]).pos.x - MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.x;
                        dz = MDL_B(lbl_1_bss_2F0.idx[j]).pos.z - MDL_B(lbl_1_bss_2F0.idx[j + 1]).pos.z;
                        d = dx * dx + dz * dz;
                        ux = -1.0f * (dx * (MDL_B(lbl_1_bss_2F0.idx[j]).pos.x - lbl_1_bss_2614[i].pos.x)
                                      + dz * (MDL_B(lbl_1_bss_2F0.idx[j]).pos.z - lbl_1_bss_2614[i].pos.z));
                        if (d != 0.0f) {
                            pr = ux / d;
                        } else {
                            pr = 0.0f;
                        }
                        fz = dz * pr + MDL_B(lbl_1_bss_2F0.idx[j]).pos.z;
                        nx = lbl_1_bss_2614[i].pos.x - (dx * pr + MDL_B(lbl_1_bss_2F0.idx[j]).pos.x);
                        nz = lbl_1_bss_2614[i].pos.z - fz;
                        d = sqrt(nx * nx + nz * nz);
                        if (d < r0 + r2) {
                            lbl_1_bss_2614[i].input = 2;
                        }
                    }
                }
            }
            nx = lbl_1_bss_2614[i].pos.x;
            nz = lbl_1_bss_2614[i].pos.z;
            side = -1.0f;
            if (-nx + nz > -784.0f && nx < 554.0f && nx + nz < 784.0f && nz < 554.0f && -nx + nz < 784.0f && nx > -554.0f
                && nx + nz > -784.0f && nz > -554.0f) {
                side = 1.0f;
            }
            for (j = 0; j < 8; j++) {
                dx = lbl_1_data_368[j][0] - lbl_1_data_368[j][2];
                dz = lbl_1_data_368[j][1] - lbl_1_data_368[j][3];
                d = dx * dx + dz * dz;
                if (d != 0.0f) {
                    pr = (-1.0f * (dx * (lbl_1_data_368[j][0] - lbl_1_bss_2614[i].pos.x) + dz * (lbl_1_data_368[j][1] - lbl_1_bss_2614[i].pos.z))) / d;
                } else {
                    pr = 0.0f;
                }
                foot_x = dx * pr + lbl_1_data_368[j][0];
                fz = dz * pr + lbl_1_data_368[j][1];
                va = lbl_1_bss_2614[i].pos.x - foot_x;
                vb = lbl_1_bss_2614[i].pos.z - fz;
                d = sqrt(va * va + vb * vb);
                if (d < r0) {
                    if (d <= 1.0f) {
                        d = 1.0f;
                    }
                    sc = (20.0f + r0) / d;
                    lbl_1_bss_2614[i].pos.x = foot_x + side * (va * sc);
                    lbl_1_bss_2614[i].pos.z = fz + side * (vb * sc);
                    lbl_1_bss_2614[i].input = 2;
                }
            }
        }
    }
    if (lbl_1_bss_2734.winner == 0 && lbl_1_bss_2614[0].input == 2 && lbl_1_bss_2614[1].input == 2) {
        a = frandmod(2);
        lbl_1_bss_2614[a].input = 2;
        lbl_1_bss_2614[a ^ 1].input = 0;
    }
}

void fn_1_11710(s16 arg0)
{
    f32 tblA[4] = { 7.2f, 8.0f, 9.0f, 10.285714f };
    s16 tblB[4][2] = { { 120, 60 }, { 540, 180 }, { 1500, 300 }, { 3600, 60 } };
    s16 tblC[4][2] = { { 7, 7 }, { 6, 6 }, { 2, 2 }, { 1, 1 } };
    s16 i;
    s16 j;

    if (WORK->ply[arg0].dif != 0) {
        lbl_1_bss_2614[arg0].active = 1;
        lbl_1_bss_2614[arg0].level = WORK->ply[arg0].dif - 1;
        lbl_1_bss_2614[arg0].unk64 = tblA[lbl_1_bss_2614[arg0].level];
        lbl_1_bss_2614[arg0].radius = 11.0f;
        j = tblB[lbl_1_bss_2614[arg0].level][0] + frandmod(tblB[lbl_1_bss_2614[arg0].level][1]);
        lbl_1_bss_2614[arg0].unk68 = j;
        lbl_1_bss_2614[arg0].unk6A = 10;
        j = tblC[lbl_1_bss_2614[arg0].level][1] + frandmod(tblC[lbl_1_bss_2614[arg0].level][1]);
        lbl_1_bss_2614[arg0].unk6C = j;
    }
    i = 0;
    lbl_1_bss_45C.nodeCnt[15] = 0;
    for (; i < 8; i++) {
        lbl_1_bss_45C.trail[15][lbl_1_bss_45C.nodeCnt[15]].x = lbl_1_data_368[i][0];
        lbl_1_bss_45C.trail[15][lbl_1_bss_45C.nodeCnt[15]].y = 0.0f;
        lbl_1_bss_45C.trail[15][lbl_1_bss_45C.nodeCnt[15]].z = lbl_1_data_368[i][1];
        lbl_1_bss_45C.nodeList[15][i] = i;
        lbl_1_bss_45C.nodeCnt[15]++;
    }
    lbl_1_bss_45C.trail[15][lbl_1_bss_45C.nodeCnt[15]].x = lbl_1_data_368[0][0];
    lbl_1_bss_45C.trail[15][lbl_1_bss_45C.nodeCnt[15]].y = 0.0f;
    lbl_1_bss_45C.trail[15][lbl_1_bss_45C.nodeCnt[15]].z = lbl_1_data_368[0][1];
    lbl_1_bss_45C.nodeList[15][i] = i;
    lbl_1_bss_45C.nodeCnt[15]++;
}

void fn_1_11B7C(void)
{
    switch (lbl_1_bss_45C.unk4) {
        case 0:
            fn_1_12008(0x1D);
            lbl_1_bss_45C.unk4++;
            // fallthrough
        case 1:
            lbl_1_bss_45C.unk0++;
            fn_1_12830();
    }
}

s32 fn_1_11BF8(s16 arg0)
{
    s32 ret = 0;

    lbl_1_bss_2614[arg0].stkX = 0;
    lbl_1_bss_2614[arg0].stkY = 0;
    lbl_1_bss_2614[arg0].btnDown = 0;
    lbl_1_bss_2614[arg0].btn = 0;
    switch (lbl_1_bss_2614[arg0].aiState) {
        case 0:
            lbl_1_bss_2614[arg0].aiState++;
            lbl_1_bss_2614[arg0].unk46 = arg0 * 5;
            // fallthrough
        case 1:
            if (lbl_1_bss_2614[arg0].unk46++ >= lbl_1_bss_2614[arg0].unk6A) {
                fn_1_14EB0(arg0);
                lbl_1_bss_2614[arg0].unk46 = 0;
                if (lbl_1_bss_45C.unk0 > lbl_1_bss_2614[arg0].unk68) {
                    lbl_1_bss_2614[arg0].unk6A += lbl_1_bss_2614[arg0].unk6C;
                }
            }
            fn_1_11DE8(arg0);
            break;
    }
    return ret;
}

s32 fn_1_11DE8(s16 arg0)
{
    s32 ret;
    s16 i;

    ret = 0;
    i = 0;
    switch (lbl_1_bss_2614[arg0].chase) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_0.player[arg0]);
            lbl_1_bss_2614[arg0].chase++;
            break;
        case 1:
            if ((s32)lbl_1_bss_2614[arg0].target.x > 700 || (s32)lbl_1_bss_2614[arg0].target.x < -700
                || (s32)lbl_1_bss_2614[arg0].target.z > 700 || (s32)lbl_1_bss_2614[arg0].target.z < -700) {
                return 0;
            }
            i = MgPlayerVecChase(lbl_1_bss_0.player[arg0], &lbl_1_bss_2614[arg0].target, lbl_1_bss_2614[arg0].velZ, lbl_1_bss_2614[arg0].radius);
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_0.player[arg0]);
            lbl_1_bss_2614[arg0].chase = 0;
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_12008(s16 arg0)
{
    s16 i;
    s16 j;
    s32 ret = 0;

    i = 0;
    lbl_1_bss_45C.unk6 = 0;
    for (; i < 15; i++) {
        if (lbl_1_bss_20[i].unk0 != 0) {
            lbl_1_bss_45C.pos[i] = MDL_B(i).pos;
            lbl_1_bss_45C.vel[i] = lbl_1_bss_20[i].vel;
            lbl_1_bss_45C.ang[i] = lbl_1_bss_20[i].ang;
            lbl_1_bss_45C.unk6++;
        }
        lbl_1_bss_45C.nodeCnt[i] = 0;
    }
    lbl_1_bss_45C.unk8 = lbl_1_bss_2F0.speed;
    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        lbl_1_bss_45C.trail[i][0] = lbl_1_bss_45C.pos[i];
        lbl_1_bss_45C.nodeList[i][lbl_1_bss_45C.nodeCnt[i]] = 0;
        lbl_1_bss_45C.nodeCnt[i]++;
    }
    for (i = 0; i < arg0; i++) {
        fn_1_194B4();
        fn_1_187F8();
        for (j = 0; j < lbl_1_bss_45C.unk6; j++) {
            lbl_1_bss_45C.unk1C6C[j] = 0;
        }
        fn_1_12F40();
        for (j = 0; j < lbl_1_bss_45C.unk6; j++) {
            if (lbl_1_bss_45C.unk8 <= 10.0f) {
                lbl_1_bss_45C.vel[j].x = lbl_1_bss_45C.unk8 * cos(M541_DEG2RAD(lbl_1_bss_45C.ang[j]));
                lbl_1_bss_45C.vel[j].y = 0.0f;
                lbl_1_bss_45C.vel[j].z = lbl_1_bss_45C.unk8 * sin(M541_DEG2RAD(lbl_1_bss_45C.ang[j]));
            }
            if (lbl_1_bss_45C.hold[j] != 0) {
                lbl_1_bss_45C.vel[j].x = 0.0f;
                lbl_1_bss_45C.vel[j].y = 0.0f;
                lbl_1_bss_45C.vel[j].z = 0.0f;
            }
            lbl_1_bss_45C.pos[j].x += lbl_1_bss_45C.vel[j].x;
            lbl_1_bss_45C.pos[j].y += lbl_1_bss_45C.vel[j].y;
            lbl_1_bss_45C.pos[j].z += lbl_1_bss_45C.vel[j].z;
            lbl_1_bss_45C.trail[j][i] = lbl_1_bss_45C.pos[j];
            if (lbl_1_bss_45C.unk1C6C[j] != 0 && i != 0) {
                lbl_1_bss_45C.nodeList[j][lbl_1_bss_45C.nodeCnt[j]] = i;
                lbl_1_bss_45C.nodeCnt[j]++;
            }
        }
        if ((lbl_1_bss_45C.unk8 += 0.002f) > 10.0f) {
            lbl_1_bss_45C.unk8 = 10.0f;
        }
    }
    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        if (lbl_1_bss_45C.unk1C6C[i] != 0) {
            lbl_1_bss_45C.unk1C4E[i] = 1;
        } else {
            lbl_1_bss_45C.nodeList[i][lbl_1_bss_45C.nodeCnt[i]] = arg0 - 1;
            lbl_1_bss_45C.nodeCnt[i]++;
            lbl_1_bss_45C.unk1C4E[i] = 0;
        }
    }
    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        lbl_1_bss_45C.unk1C12[i] = arg0;
        if (lbl_1_bss_45C.unk1C12[i] >= 30) {
            lbl_1_bss_45C.unk1C12[i] = 0;
        }
        lbl_1_bss_45C.unk1C30[i] = lbl_1_bss_45C.unk1C12[i] + 1;
        if (lbl_1_bss_45C.unk1C30[i] >= 30) {
            lbl_1_bss_45C.unk1C30[i] = 0;
        }
    }
    return ret;
}

s32 fn_1_12830(void)
{
    s16 i;
    s16 j;
    s32 ret = 0;

    fn_1_194B4();
    fn_1_187F8();
    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        lbl_1_bss_45C.unk1C6C[i] = 0;
    }
    fn_1_12F40();
    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        if (lbl_1_bss_45C.unk8 <= 10.0f) {
            lbl_1_bss_45C.vel[i].x = lbl_1_bss_45C.unk8 * cos(M541_DEG2RAD(lbl_1_bss_45C.ang[i]));
            lbl_1_bss_45C.vel[i].y = 0.0f;
            lbl_1_bss_45C.vel[i].z = lbl_1_bss_45C.unk8 * sin(M541_DEG2RAD(lbl_1_bss_45C.ang[i]));
        }
        if (lbl_1_bss_45C.hold[i] != 0) {
            lbl_1_bss_45C.vel[i].x = 0.0f;
            lbl_1_bss_45C.vel[i].y = 0.0f;
            lbl_1_bss_45C.vel[i].z = 0.0f;
        }
        lbl_1_bss_45C.pos[i].x += lbl_1_bss_45C.vel[i].x;
        lbl_1_bss_45C.pos[i].y += lbl_1_bss_45C.vel[i].y;
        lbl_1_bss_45C.pos[i].z += lbl_1_bss_45C.vel[i].z;
        lbl_1_bss_45C.trail[i][lbl_1_bss_45C.unk1C12[i]] = lbl_1_bss_45C.pos[i];
        if (lbl_1_bss_45C.unk1C6C[i] != 0) {
            if (lbl_1_bss_45C.unk1C4E[i] != 0) {
                lbl_1_bss_45C.nodeCnt[i]++;
            }
            lbl_1_bss_45C.nodeList[i][lbl_1_bss_45C.nodeCnt[i] - 1] = lbl_1_bss_45C.unk1C12[i];
            lbl_1_bss_45C.unk1C4E[i] = 1;
        } else {
            if (lbl_1_bss_45C.unk1C4E[i] != 0) {
                lbl_1_bss_45C.nodeCnt[i]++;
            }
            lbl_1_bss_45C.nodeList[i][lbl_1_bss_45C.nodeCnt[i] - 1] = lbl_1_bss_45C.unk1C12[i];
            lbl_1_bss_45C.unk1C4E[i] = 0;
        }
    }
    if ((lbl_1_bss_45C.unk8 += 0.002f) > 10.0f) {
        lbl_1_bss_45C.unk8 = 10.0f;
    }
    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        lbl_1_bss_45C.nodeList[i][0] = lbl_1_bss_45C.unk1C30[i];
        if (lbl_1_bss_45C.nodeList[i][0] == lbl_1_bss_45C.nodeList[i][1]) {
            for (j = 1; j < lbl_1_bss_45C.nodeCnt[i]; j++) {
                lbl_1_bss_45C.nodeList[i][j - 1] = lbl_1_bss_45C.nodeList[i][j];
            }
            lbl_1_bss_45C.nodeCnt[i]--;
        }
        if (++lbl_1_bss_45C.unk1C12[i] >= 30) {
            lbl_1_bss_45C.unk1C12[i] = 0;
        }
        lbl_1_bss_45C.unk1C30[i] = lbl_1_bss_45C.unk1C12[i] + 1;
        if (lbl_1_bss_45C.unk1C30[i] >= 30) {
            lbl_1_bss_45C.unk1C30[i] = 0;
        }
    }
    return ret;
}

// VARS OK: the flagged i/j (r31/r30) roles are identical in the aligned listing; the instruction stream only shifts because the
// original keeps ~20 float temporaries in callee-saved FPRs where this version spills them to the stack (same values).
void fn_1_12F40(void)
{
    f32 r0 = 30.0f;
    f32 r1 = 30.000002f;
    f32 rot[8] = { 90.0f, 180.0f, -90.0f, 0.0f, 90.0f, -180.0f, -90.0f, 0.0f };
    f32 scale;
    f32 t;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 nx;
    f32 nz;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 len0;
    f32 len1;
    f32 k0;
    f32 k1;
    f32 ang;
    f32 ex;
    f32 ez;
    f32 px;
    f32 pz;
    f32 den;
    s16 i;
    s16 j;

    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        if (lbl_1_bss_45C.hold[i] != 0) {
            continue;
        }
        for (j = 0; j < lbl_1_bss_45C.unk6; j++) {
            if (i == j) {
                continue;
            }
            dx = lbl_1_bss_45C.pos[j].x - lbl_1_bss_45C.pos[i].x;
            dz = lbl_1_bss_45C.pos[j].z - lbl_1_bss_45C.pos[i].z;
            dist = sqrt(dx * dx + dz * dz);
            if (dist < r0 + r1) {
                if (dist <= 1.0f) {
                    dist = 1.0f;
                }
                scale = (10.0f + (r0 + r1)) / dist;
                lbl_1_bss_45C.pos[i].x = lbl_1_bss_45C.pos[j].x - dx * scale;
                lbl_1_bss_45C.pos[i].z = lbl_1_bss_45C.pos[j].z - dz * scale;
                dist = sqrt((lbl_1_bss_45C.pos[j].x - lbl_1_bss_45C.pos[i].x) * (lbl_1_bss_45C.pos[j].x - lbl_1_bss_45C.pos[i].x)
                            + (lbl_1_bss_45C.pos[j].z - lbl_1_bss_45C.pos[i].z) * (lbl_1_bss_45C.pos[j].z - lbl_1_bss_45C.pos[i].z));
                if (dist <= 1.0f) {
                    dist = 1.0f;
                }
                nz = nx = 0.0f;
                nz = (lbl_1_bss_45C.pos[j].z - lbl_1_bss_45C.pos[i].z) / dist;
                nx = (lbl_1_bss_45C.pos[j].x - lbl_1_bss_45C.pos[i].x) / dist;
                if (nz == 0.0f && nx == 0.0f) {
                    nz = 1.0f;
                    nx = 0.0f;
                }
                a = lbl_1_bss_45C.vel[j].x * nx + lbl_1_bss_45C.vel[j].z * nz;
                b = -lbl_1_bss_45C.vel[i].x * nz + lbl_1_bss_45C.vel[i].z * nx;
                c = lbl_1_bss_45C.vel[i].x * nx + lbl_1_bss_45C.vel[i].z * nz;
                d = -lbl_1_bss_45C.vel[j].x * nz + lbl_1_bss_45C.vel[j].z * nx;
                t = d;
                lbl_1_bss_45C.vel[i].x = a * nx - b * nz;
                lbl_1_bss_45C.vel[i].z = b * nx + a * nz;
                lbl_1_bss_45C.vel[j].x = c * nx - t * nz;
                lbl_1_bss_45C.vel[j].z = d * nx + c * nz;
                len0 = sqrt(lbl_1_bss_45C.vel[i].x * lbl_1_bss_45C.vel[i].x + lbl_1_bss_45C.vel[i].z * lbl_1_bss_45C.vel[i].z);
                len1 = sqrt(lbl_1_bss_45C.vel[j].x * lbl_1_bss_45C.vel[j].x + lbl_1_bss_45C.vel[j].z * lbl_1_bss_45C.vel[j].z);
                if (len0 != 0.0f) {
                    k0 = lbl_1_bss_45C.unk8 / len0;
                } else {
                    k0 = 0.0f;
                }
                if (len1 != 0.0f) {
                    k1 = lbl_1_bss_45C.unk8 / len1;
                } else {
                    k1 = 0.0f;
                }
                lbl_1_bss_45C.vel[i].x *= k0;
                lbl_1_bss_45C.vel[i].z *= k0;
                lbl_1_bss_45C.vel[j].x *= k1;
                lbl_1_bss_45C.vel[j].z *= k1;
                ang = M541_RAD2DEG(acos(lbl_1_bss_45C.vel[i].x / (0.1f + lbl_1_bss_45C.unk8)));
                if ((f32)M541_RAD2DEG(asin(lbl_1_bss_45C.vel[i].z / (0.1f + lbl_1_bss_45C.unk8))) < 0.0f) {
                    ang = 360.0f - ang;
                }
                lbl_1_bss_45C.ang[i] = ang;
                lbl_1_bss_45C.vel[i].x = lbl_1_bss_45C.unk8 * cos(M541_DEG2RAD(lbl_1_bss_45C.ang[i]));
                lbl_1_bss_45C.vel[i].y = 0.0f;
                lbl_1_bss_45C.vel[i].z = lbl_1_bss_45C.unk8 * sin(M541_DEG2RAD(lbl_1_bss_45C.ang[i]));
                if (lbl_1_bss_45C.hold[j] == 0) {
                    ang = M541_RAD2DEG(acos(lbl_1_bss_45C.vel[j].x / (0.1f + lbl_1_bss_45C.unk8)));
                    if ((f32)M541_RAD2DEG(asin(lbl_1_bss_45C.vel[j].z / (0.1f + lbl_1_bss_45C.unk8))) < 0.0f) {
                        ang = 360.0f - ang;
                    }
                    lbl_1_bss_45C.ang[j] = ang;
                    lbl_1_bss_45C.vel[j].x = lbl_1_bss_45C.unk8 * cos(M541_DEG2RAD(lbl_1_bss_45C.ang[j]));
                    lbl_1_bss_45C.vel[j].y = 0.0f;
                    lbl_1_bss_45C.vel[j].z = lbl_1_bss_45C.unk8 * sin(M541_DEG2RAD(lbl_1_bss_45C.ang[j]));
                    lbl_1_bss_45C.unk1C6C[j] = 1;
                }
                lbl_1_bss_45C.unk1C6C[i] = 1;
            }
        }
        dx = lbl_1_bss_45C.pos[i].x;
        dz = lbl_1_bss_45C.pos[i].z;
        for (j = 0; j < 8; j++) {
            dx = lbl_1_data_368[j][0] - lbl_1_data_368[j][2];
            dz = lbl_1_data_368[j][1] - lbl_1_data_368[j][3];
            den = dx * dx + dz * dz;
            if (den != 0.0f) {
                t = (-1.0f * (dx * (lbl_1_data_368[j][0] - lbl_1_bss_45C.pos[i].x) + dz * (lbl_1_data_368[j][1] - lbl_1_bss_45C.pos[i].z))) / den;
            } else {
                t = 0.0f;
            }
            px = dx * t + lbl_1_data_368[j][0];
            pz = dz * t + lbl_1_data_368[j][1];
            ex = lbl_1_bss_45C.pos[i].x - px;
            ez = lbl_1_bss_45C.pos[i].z - pz;
            dist = sqrt(ex * ex + ez * ez);
            if (dist < r1) {
                if (dist <= 1.0f) {
                    dist = 1.0f;
                }
                scale = r1 / dist;
                lbl_1_bss_45C.pos[i].x = px + ex * scale;
                lbl_1_bss_45C.pos[i].z = pz + ez * scale;
                lbl_1_bss_45C.ang[i] = 360.0f - lbl_1_bss_45C.ang[i];
                lbl_1_bss_45C.ang[i] += rot[j];
                if (lbl_1_bss_45C.ang[i] >= 360.0f) {
                    lbl_1_bss_45C.ang[i] -= 360.0f;
                }
                lbl_1_bss_45C.vel[i].x = lbl_1_bss_45C.unk8 * cos(M541_DEG2RAD(lbl_1_bss_45C.ang[i]));
                lbl_1_bss_45C.vel[i].y = 0.0f;
                lbl_1_bss_45C.vel[i].z = lbl_1_bss_45C.unk8 * sin(M541_DEG2RAD(lbl_1_bss_45C.ang[i]));
                lbl_1_bss_45C.unk1C6C[i] = 1;
            }
        }
    }
}

s32 fn_1_14714(s16 arg0)
{
    f32 r0 = 30.0f;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 dx;
    f32 dz;
    f32 den;
    f32 ex;
    f32 ez;
    f32 dist;
    f32 r1 = 30.000002f;
    s32 ret = 0;
    s16 i;
    s16 j;

    for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
        for (j = 0; j < lbl_1_bss_45C.nodeCnt[i] - 1; j++) {
            if (lbl_1_bss_45C.trail[i][j].x < lbl_1_bss_45C.trail[i][j + 1].x) {
                minX = lbl_1_bss_45C.trail[i][j].x;
                maxX = lbl_1_bss_45C.trail[i][j + 1].x;
            } else {
                minX = lbl_1_bss_45C.trail[i][j + 1].x;
                maxX = lbl_1_bss_45C.trail[i][j].x;
            }
            if (lbl_1_bss_45C.trail[i][j].z < lbl_1_bss_45C.trail[i][j + 1].z) {
                minZ = lbl_1_bss_45C.trail[i][j].z;
                maxZ = lbl_1_bss_45C.trail[i][j + 1].z;
            } else {
                minZ = lbl_1_bss_45C.trail[i][j + 1].z;
                maxZ = lbl_1_bss_45C.trail[i][j].z;
            }
            if (r0 + lbl_1_bss_2614[arg0].pos.x >= minX && lbl_1_bss_2614[arg0].pos.x - r0 <= maxX && r0 + lbl_1_bss_2614[arg0].pos.z >= minZ
                && lbl_1_bss_2614[arg0].pos.z - r0 <= maxZ) {
                dx = lbl_1_bss_45C.trail[i][j].x - lbl_1_bss_45C.trail[i][j + 1].x;
                dz = lbl_1_bss_45C.trail[i][j].z - lbl_1_bss_45C.trail[i][j + 1].z;
                den = dx * dx + dz * dz;
                if (den == 0.0f) {
                    den = 1.0f;
                }
                ex = -1.0f * (dx * (lbl_1_bss_45C.trail[i][j].x - lbl_1_bss_2614[arg0].pos.x) + dz * (lbl_1_bss_45C.trail[i][j].z - lbl_1_bss_2614[arg0].pos.z));
                ez = ex / den;
                minX = lbl_1_bss_45C.trail[i][j].x + dx * ez;
                minZ = lbl_1_bss_45C.trail[i][j].z + dz * ez;
                dx = lbl_1_bss_2614[arg0].pos.x - minX;
                dz = lbl_1_bss_2614[arg0].pos.z - minZ;
                dist = sqrt(dx * dx + dz * dz);
                if (dist < r0 + r1) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

#define M541_P(m, j, c) (lbl_1_bss_45C.trail[(m)][lbl_1_bss_45C.nodeList[(m)][(j)]].c)
#define M541_DIRX(ang, posCond, negCond, out) \
    do { \
        if (((ang) >= 0.0f && (ang) < 90.0f) || ((ang) > 270.0f && (ang) <= 360.0f)) { \
            if (posCond) { \
                (out) = 1.0f; \
            } \
        } else if ((ang) == 90.0f || (ang) == 270.0f) { \
            (out) = 1.0f; \
        } else if (negCond) { \
            (out) = 1.0f; \
        } \
    } while (0)
#define M541_DIRZ(ang, posCond, negCond, out) \
    do { \
        if ((ang) > 0.0f && (ang) < 180.0f) { \
            if (posCond) { \
                (out) = 1.0f; \
            } \
        } else if ((ang) == 0.0f || (ang) == 180.0f || (ang) == 360.0f) { \
            (out) = 1.0f; \
        } else if (negCond) { \
            (out) = 1.0f; \
        } \
    } while (0)

typedef struct M541RayInfo_s {
    s16 obj;
    s16 seg;
} M541RayInfo;

// NONMATCHING: structdiff STRUCT OK (49%): float temporaries spilled vs kept in FPRs; a+b/a*b commutation only.
s32 fn_1_14EB0(s16 arg0)
{
    f32 dist[36][2];
    HuVecF pts[36];
    M541RayInfo info[36];
    s16 hitList[36];
    s16 hitObj[36];
    s16 cand[36];
    f32 px;
    f32 pz;
    f32 ang;
    f32 lineA;
    f32 lineB;
    f32 z0;
    f32 x0;
    f32 dx;
    f32 dz;
    f32 d;
    f32 fx;
    f32 fz;
    f32 b2;
    f32 a2;
    f32 step;
    f32 ex;
    f32 ez;
    f32 dirX;
    f32 dirZ;
    f32 lineC;
    f32 c2;
    f32 maxX;
    f32 maxZ;
    f32 sixty = 60.0f;
    f32 r0 = 30.0f;
    f32 r1 = 30.000002f;
    f32 reach = 90.0f;
    f32 off;
    f32 lineLen;
    f32 rayLen;
    f32 len1;
    f32 sxA;
    f32 sxB;
    f32 sxC;
    s16 nr;
    s16 m;
    s16 j;
    s16 nc;
    s16 hit;
    s16 near;
    s16 cnt;
    s32 ret;

    ret = 0;
    cnt = 0;
    for (m = 0; m < 36; m++) {
        dist[m][0] = 2000.0f;
        dist[m][1] = 2000.0f;
        hitList[m] = 0;
        hitObj[m] = 0;
    }
    px = lbl_1_bss_2614[arg0].pos.x;
    pz = lbl_1_bss_2614[arg0].pos.z;
    ang = 0.0f;
    nr = 0;
    step = 10.0f;
    while (ang < 360.0f) {
        ex = px + 10.0 * cos(M541_DEG2RAD(ang));
        ez = pz + 10.0 * sin(M541_DEG2RAD(ang));
        dirX = cos(M541_DEG2RAD(ang));
        dirZ = sin(M541_DEG2RAD(ang));
        lineA = ez - pz;
        lineB = px - ex;
        lineC = (-lineA * px) - (lineB * pz);
        lineLen = sqrt(lineA * lineA + lineB * lineB);
        x0 = px - ex;
        z0 = pz - ez;
        rayLen = sqrt(x0 * x0 + z0 * z0);
        for (m = 0; m < 17; m++) {
            off = 0.0f;
            if (m == lbl_1_bss_45C.unk6) {
                m = 15;
            } else if (m == 16) {
                if (lbl_1_bss_45C.unk200A == 0 && lbl_1_bss_2F0.unk4 == 0) {
                    break;
                }
                off = 1.0f;
            }
            for (j = 0; j < lbl_1_bss_45C.nodeCnt[m] - 1; j++) {
                hit = 0;
                near = 0;
                if (m != 15) {
                    x0 = M541_P(m, j, x);
                    z0 = M541_P(m, j, z);
                    fx = 0.0f;
                    fz = 0.0f;
                    dx = x0 - px;
                    dz = z0 - pz;
                    M541_DIRX(ang, dx + reach > 0.0f, dx - reach < 0.0f, fx);
                    M541_DIRZ(ang, dz + reach > 0.0f, dz - reach < 0.0f, fz);
                    d = sqrt(dx * dx + dz * dz);
                    if (d <= reach) {
                        cnt++;
                        near = 1;
                    }
                    if (fx != 0.0f && fz != 0.0f && d > reach) {
                        if (lineC + (lineA * x0 + lineB * z0) > 0.0f) {
                            sxA = lineC + (lineA * x0 + lineB * z0);
                        } else {
                            sxA = -1.0f * (lineC + (lineA * x0 + lineB * z0));
                        }
                        d = sxA;
                        if (lineLen != 0.0f) {
                            d = d / lineLen;
                        } else {
                            d = 0.0f;
                        }
                        if (reach >= d) {
                            d = sqrt((x0 - px) * (x0 - px) + (z0 - pz) * (z0 - pz));
                            if (d < dist[nr][0]) {
                                dist[nr][0] = d;
                                if (rayLen != 0.0f) {
                                    d = d / rayLen;
                                } else {
                                    d = 0.0f;
                                }
                                pts[nr].x = x0;
                                pts[nr].z = z0;
                                info[nr].obj = m;
                                info[nr].seg = j;
                                hit = 1;
                            }
                        }
                    }
                    x0 = M541_P(m, j + 1, x);
                    z0 = M541_P(m, j + 1, z);
                    fx = 0.0f;
                    fz = 0.0f;
                    dx = x0 - px;
                    dz = z0 - pz;
                    M541_DIRX(ang, dx + reach > 0.0f, dx - reach < 0.0f, fx);
                    M541_DIRZ(ang, dz + reach > 0.0f, dz - reach < 0.0f, fz);
                    d = sqrt(dx * dx + dz * dz);
                    if (d <= reach) {
                        cnt++;
                        near = 1;
                    }
                    if (fx != 0.0f && fz != 0.0f && d > reach) {
                        if (lineC + (lineA * x0 + lineB * z0) > 0.0f) {
                            sxB = lineC + (lineA * x0 + lineB * z0);
                        } else {
                            sxB = -1.0f * (lineC + (lineA * x0 + lineB * z0));
                        }
                        d = sxB;
                        if (lineLen != 0.0f) {
                            d = d / lineLen;
                        } else {
                            d = 0.0f;
                        }
                        if (reach >= d) {
                            d = sqrt((x0 - px) * (x0 - px) + (z0 - pz) * (z0 - pz));
                            if (d < dist[nr][0]) {
                                dist[nr][0] = d;
                                if (rayLen != 0.0f) {
                                    d = d / rayLen;
                                } else {
                                    d = 0.0f;
                                }
                                pts[nr].x = x0;
                                pts[nr].z = z0;
                                info[nr].obj = m;
                                info[nr].seg = j;
                                hit += 1;
                            }
                        }
                    }
                    if (near != 0) {
                        x0 = ((M541_P(m, j + 1, x) - M541_P(m, j, x)) * 0.5f) + M541_P(m, j, x);
                        z0 = ((M541_P(m, j + 1, z) - M541_P(m, j, z)) * 0.5f) + M541_P(m, j, z);
                        fx = 0.0f;
                        fz = 0.0f;
                        dx = x0 - px;
                        dz = z0 - pz;
                        M541_DIRX(ang, dx + reach > 0.0f, dx - reach < 0.0f, fx);
                        M541_DIRZ(ang, dz + reach > 0.0f, dz - reach < 0.0f, fz);
                        d = sqrt(dx * dx + dz * dz);
                        if (fx != 0.0f && fz != 0.0f && d > reach) {
                            if (lineC + (lineA * x0 + lineB * z0) > 0.0f) {
                                sxC = lineC + (lineA * x0 + lineB * z0);
                            } else {
                                sxC = -1.0f * (lineC + (lineA * x0 + lineB * z0));
                            }
                            d = sxC;
                            if (lineLen != 0.0f) {
                                d = d / lineLen;
                            } else {
                                d = 0.0f;
                            }
                            dx = sqrt((x0 - px) * (x0 - px) + (z0 - pz) * (z0 - pz));
                            if ((dx - 0.5f) >= d && dx < dist[nr][0]) {
                                d = dx;
                                dist[nr][0] = d;
                                if (rayLen != 0.0f) {
                                    d = d / rayLen;
                                } else {
                                    d = 0.0f;
                                }
                                pts[nr].x = x0;
                                pts[nr].z = z0;
                                info[nr].obj = m;
                                info[nr].seg = j;
                            }
                        }
                    }
                }
                if (hit != 0 || near != 0) {
                    hitObj[m] = 1;
                }
                if (M541_P(m, j, x) < M541_P(m, j + 1, x)) {
                    fx = M541_P(m, j, x);
                    maxX = M541_P(m, j + 1, x);
                } else {
                    fx = M541_P(m, j + 1, x);
                    maxX = M541_P(m, j, x);
                }
                if (M541_P(m, j, z) < M541_P(m, j + 1, z)) {
                    fz = M541_P(m, j, z);
                    maxZ = M541_P(m, j + 1, z);
                } else {
                    fz = M541_P(m, j + 1, z);
                    maxZ = M541_P(m, j, z);
                }
                if (m != 15) {
                    x0 = M541_P(m, j, x);
                    z0 = M541_P(m, j, z);
                    dx = M541_P(m, j + 1, x) + off;
                    dz = M541_P(m, j + 1, z);
                    a2 = dz - z0;
                    b2 = x0 - dx;
                    c2 = (-a2 * x0) - (b2 * z0);
                } else {
#ifdef TARGET_PC
                    if (j >= 8) { // ORIGINAL BUG: lbl_1_data_3E8 has 8 entries but nodeCnt[15] - 1 may be larger
                        break;
                    }
#endif
                    a2 = lbl_1_data_3E8[j][0];
                    b2 = lbl_1_data_3E8[j][1];
                    c2 = lbl_1_data_3E8[j][2];
                }
                len1 = sqrt(lineA * lineA + lineB * lineB) * sqrt(a2 * a2 + b2 * b2);
                if (len1 != 0.0f) {
                    off = (lineA * a2 + lineB * b2) / len1;
                } else {
                    off = 0.0f;
                }
                if (off < 0.984f && off > -0.984f) {
#ifdef TARGET_PC
                    x0 = 1.0e9f; // ORIGINAL BUG: x0/z0 (intersection point) are stale when no axis case below matches; make the bounds test fail
                    z0 = 1.0e9f;
#endif
                    if (lineA != 0.0f && lineB != 0.0f && a2 != 0.0f && b2 != 0.0f) {
                        dx = a2 * (-lineB / lineA);
                        dz = -1.0f * (a2 * (-lineC / lineA));
                        dx += b2;
                        dz -= c2;
                        if (dx != 0.0f) {
                            z0 = dz / dx;
                        } else {
                            z0 = 0.0f;
                        }
                        x0 = ((-b2 * z0) - c2) / a2;
                    } else if (lineA == 0.0f && lineB != 0.0f && a2 != 0.0f && b2 != 0.0f) {
                        z0 = -lineC / lineB;
                        x0 = ((-b2 * z0) - c2) / a2;
                    } else if (lineA != 0.0f && lineB == 0.0f && a2 != 0.0f && b2 != 0.0f) {
                        x0 = -lineC / lineA;
                        z0 = ((-a2 * x0) - c2) / b2;
                    } else if (lineA != 0.0f && lineB != 0.0f && a2 == 0.0f && b2 != 0.0f) {
                        z0 = -c2 / b2;
                        x0 = ((-lineB * z0) - lineC) / lineA;
                    } else if (lineA != 0.0f && lineB != 0.0f && a2 != 0.0f && b2 == 0.0f) {
                        x0 = -c2 / a2;
                        z0 = ((-lineA * x0) - lineC) / lineB;
                    } else if (lineA == 0.0f && lineB != 0.0f && a2 != 0.0f && b2 == 0.0f) {
                        z0 = -lineC / lineB;
                        x0 = -c2 / a2;
                    } else if (lineA != 0.0f && lineB == 0.0f && a2 == 0.0f && b2 != 0.0f) {
                        x0 = -lineC / lineA;
                        z0 = -c2 / b2;
                    }
                    if (x0 >= fx && x0 <= maxX && z0 >= fz && z0 <= maxZ) {
                        fx = 0.0f;
                        fz = 0.0f;
                        dx = x0 - px;
                        dz = z0 - pz;
                        M541_DIRX(ang, dx > 0.0f, dx < 0.0f, fx);
                        M541_DIRZ(ang, dz > 0.0f, dz < 0.0f, fz);
                        if (fx != 0.0f && fz != 0.0f) {
                            d = sqrt(dx * dx + dz * dz);
                            if (d < dist[nr][0]) {
                                dist[nr][0] = d;
                                pts[nr].x = x0;
                                pts[nr].z = z0;
                                info[nr].obj = m;
                                info[nr].seg = j;
                            }
                        }
                    }
                }
            }
        }
        ang += step;
        nr++;
    }
    m = 0;
    j = 0;
    hit = 0;
    nc = 0;
    fx = dist[0][0];
    maxX = dist[0][0];
    for (; m < nr; m++) {
        if ((s32)pts[m].x < 700 && (s32)pts[m].x > -700 && (s32)pts[m].z < 700 && (s32)pts[m].z > -700
            && dist[m][0] != 2000.0f) {
            if (fx <= dist[m][0]) {
                fx = dist[m][0];
                j = m;
            }
            if (maxX >= dist[m][0]) {
                maxX = dist[m][0];
            }
            if (dist[m][0] >= 600.0f) {
                cand[nc] = m;
                nc++;
            }
        } else {
            dist[m][0] = -1.0f;
            hit++;
            return 0;
        }
    }
    if (nc != 0) {
        m = frandmod(nc);
        j = cand[m];
    }
    if (dist[lbl_1_bss_2614[arg0].rayIdx][0] >= 350.0f) {
        j = lbl_1_bss_2614[arg0].rayIdx;
    }
    lbl_1_bss_2614[arg0].rayIdx = j;
    lbl_1_bss_2614[arg0].rayX = pts[j].x;
    lbl_1_bss_2614[arg0].rayZ = pts[j].z;
    lbl_1_bss_2614[arg0].rayDist = fx;
    lbl_1_bss_2614[arg0].rayObj = info[j].obj;
    px -= lbl_1_bss_2614[arg0].rayX;
    pz -= lbl_1_bss_2614[arg0].rayZ;
    if (lbl_1_bss_2614[arg0].rayDist != 0.0f) {
        ex = sixty / lbl_1_bss_2614[arg0].rayDist;
    } else {
        ex = 0.0f;
    }
    px *= ex;
    pz *= ex;
    if ((s32)(px + lbl_1_bss_2614[arg0].rayX) > 700 || (s32)(px + lbl_1_bss_2614[arg0].rayX) < -700
        || (s32)(pz + lbl_1_bss_2614[arg0].rayZ) > 700 || (s32)(pz + lbl_1_bss_2614[arg0].rayZ) < -700) {
        return 0;
    }
    lbl_1_bss_2614[arg0].target.x = px + lbl_1_bss_2614[arg0].rayX;
    lbl_1_bss_2614[arg0].target.y = 200.0f;
    lbl_1_bss_2614[arg0].target.z = pz + lbl_1_bss_2614[arg0].rayZ;
    if (maxX >= 300.0f) {
        lbl_1_bss_2614[arg0].velZ = 0.01f;
    } else {
        lbl_1_bss_2614[arg0].velZ = lbl_1_bss_2614[arg0].unk64;
    }
    return ret;
}

s32 fn_1_187F8(void)
{
    s16 i;
    s16 n;
    s16 k;
    s16 fail;
    s16 t;
    s32 ret = 0;
    f32 range[11][2] = {
        { 0.0f, 0.0f },
        { 400.0f, 650.0f },
        { 350.0f, 600.0f },
        { 300.0f, 550.0f },
        { 250.0f, 500.0f },
        { 200.0f, 450.0f },
        { 150.0f, 400.0f },
        { 100.0f, 350.0f },
        { 50.0f, 300.0f },
        { 0.0f, 250.0f },
        { 0.0f, 200.0f },
    };
    f32 dx;
    f32 dz;
    f32 dist;

    switch (lbl_1_bss_45C.unk2004) {
        case 0:
            lbl_1_bss_45C.unk2006 = lbl_1_bss_45C.unk2052[lbl_1_bss_45C.unk2008];
            lbl_1_bss_45C.unk2008++;
            lbl_1_bss_45C.unk2004++;
            break;
        case 1:
            if (lbl_1_bss_45C.unk2006-- < 0) {
                lbl_1_bss_45C.unk2006 = 0;
                lbl_1_bss_45C.unk2004++;
            }
            lbl_1_bss_45C.unk2180++;
            break;
        case 2:
            lbl_1_bss_45C.unk217A++;
            for (i = 0; i < 10; i++) {
                lbl_1_bss_45C.unk202A[i] = -1;
            }
            t = lbl_1_bss_45C.unk203E[lbl_1_bss_45C.unk2008];
            lbl_1_bss_45C.unk202A[0] = t + 15;
            for (n = 1; n <= lbl_1_bss_45C.unk2008; n++) {
                for (i = 0; i < lbl_1_bss_45C.unk6; i++) {
                    for (k = 0, fail = 0; k < 10; k++) {
                        if (lbl_1_bss_45C.unk202A[k] == i) {
                            fail = 1;
                        }
                    }
                    if (fail == 0) {
                        dx = lbl_1_bss_45C.pos[i].x - lbl_1_bss_45C.pos[lbl_1_bss_45C.unk202A[n - 1]].x;
                        dz = lbl_1_bss_45C.pos[i].z - lbl_1_bss_45C.pos[lbl_1_bss_45C.unk202A[n - 1]].z;
                        dist = sqrt(dx * dx + dz * dz);
                        if (range[lbl_1_bss_45C.unk2008][0] < dist && range[lbl_1_bss_45C.unk2008][1] > dist) {
                            lbl_1_bss_45C.unk202A[n] = i;
                            break;
                        }
                    }
                }
                if (lbl_1_bss_45C.unk202A[n] == -1) {
                    fail = 1;
                    break;
                }
            }
            if (fail == 0) {
                for (i = 15; i < 23; i++) {
                    if (lbl_1_bss_45C.unk202A[0] != i) {
                        dx = lbl_1_bss_45C.pos[i].x - lbl_1_bss_45C.pos[lbl_1_bss_45C.unk202A[lbl_1_bss_45C.unk2008]].x;
                        dz = lbl_1_bss_45C.pos[i].z - lbl_1_bss_45C.pos[lbl_1_bss_45C.unk202A[lbl_1_bss_45C.unk2008]].z;
                        dist = sqrt(dx * dx + dz * dz);
                        if (range[lbl_1_bss_45C.unk2008][0] < dist && range[lbl_1_bss_45C.unk2008][1] > dist) {
                            lbl_1_bss_45C.unk202A[lbl_1_bss_45C.unk2008 + 1] = i;
                            break;
                        }
                    }
                }
                for (i = 0; i <= lbl_1_bss_45C.unk2008 + 1; i++) {
                    if (lbl_1_bss_45C.unk202A[i] == -1) {
                        i = 99;
                        for (n = 0; n < 10; n++) {
                            lbl_1_bss_45C.unk202A[n] = -1;
                        }
                    }
                }
                if (lbl_1_bss_45C.unk202A[0] != -1) {
                    lbl_1_bss_45C.unk2004++;
                }
            }
            break;
        case 3:
            for (i = 1; i < lbl_1_bss_45C.unk2008 + 1; i++) {
                lbl_1_bss_45C.hold[lbl_1_bss_45C.unk202A[i]] = 1;
                lbl_1_bss_45C.saveVel[lbl_1_bss_45C.unk202A[i]] = lbl_1_bss_45C.vel[lbl_1_bss_45C.unk202A[i]];
                lbl_1_bss_45C.vel[lbl_1_bss_45C.unk202A[i]].x = 0.0f;
                lbl_1_bss_45C.vel[lbl_1_bss_45C.unk202A[i]].y = 0.0f;
                lbl_1_bss_45C.vel[lbl_1_bss_45C.unk202A[i]].z = 0.0f;
            }
            lbl_1_bss_45C.unk2006 = 60;
            lbl_1_bss_45C.unk2004++;
            break;
        case 4:
            if (lbl_1_bss_45C.unk2006-- < 0) {
                for (i = 0; i <= lbl_1_bss_45C.unk2008 + 1; i++) {
                    lbl_1_bss_45C.trail[16][i] = lbl_1_bss_45C.pos[lbl_1_bss_45C.unk202A[i]];
                    lbl_1_bss_45C.nodeList[16][i] = i;
                }
                lbl_1_bss_45C.nodeCnt[16] = lbl_1_bss_45C.unk2008 + 2;
                lbl_1_bss_45C.unk200A = 1;
                lbl_1_bss_45C.unk2006 = 120;
                lbl_1_bss_45C.unk2004++;
            }
            break;
        case 5:
            if (lbl_1_bss_45C.unk2006-- < 0) {
                for (i = 1; i < lbl_1_bss_45C.unk2008 + 1; i++) {
                    lbl_1_bss_45C.hold[lbl_1_bss_45C.unk202A[i]] = 0;
                    lbl_1_bss_45C.vel[lbl_1_bss_45C.unk202A[i]] = lbl_1_bss_45C.saveVel[lbl_1_bss_45C.unk202A[i]];
                }
                lbl_1_bss_45C.unk200A = 0;
                lbl_1_bss_45C.unk2004 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

void fn_1_194B4(void)
{
    s16 i;
    s16 j = 0;

    switch (lbl_1_bss_45C.unk2178) {
        case 0:
            if (lbl_1_bss_45C.unk2176 >= 600 && (lbl_1_bss_45C.unk2176 % 300) == 0 && lbl_1_bss_45C.unk6 < 15) {
                lbl_1_bss_45C.unk2178++;
            }
            break;
        case 1:
            j = fn_1_19738(lbl_1_bss_45C.unk6, 0.0f, 0.0f);
            if (j != 0) {
                for (i = 0; i < 30; i++) {
                    lbl_1_bss_45C.trail[lbl_1_bss_45C.unk6][i] = lbl_1_bss_45C.pos[lbl_1_bss_45C.unk6];
                }
                lbl_1_bss_45C.nodeList[lbl_1_bss_45C.unk6][0] = 0;
                lbl_1_bss_45C.nodeList[lbl_1_bss_45C.unk6][1] = 29;
                lbl_1_bss_45C.nodeCnt[lbl_1_bss_45C.unk6] = 2;
                lbl_1_bss_45C.unk1C4E[lbl_1_bss_45C.unk6] = 0;
                lbl_1_bss_45C.unk1C12[lbl_1_bss_45C.unk6] = 29;
                lbl_1_bss_45C.unk1C30[lbl_1_bss_45C.unk6] = 0;
                lbl_1_bss_45C.unk6++;
                lbl_1_bss_45C.unk2178 = 0;
            }
            break;
    }
    lbl_1_bss_45C.unk2176++;
}

s16 fn_1_19738(s16 arg0, f32 arg1, f32 arg2)
{
    f32 ang;
    f32 rad;
    s16 ret = 0;

    switch (lbl_1_bss_45C.spawnState[arg0]) {
        case 0:
            lbl_1_bss_45C.spawnFlag[arg0] = 1;
            ang = lbl_1_bss_45C.spawn[arg0].x;
            rad = lbl_1_bss_45C.spawn[arg0].y;
            lbl_1_bss_45C.pos[arg0].x = arg1 + rad * cos(M541_DEG2RAD(ang));
            lbl_1_bss_45C.pos[arg0].y = 0.0f;
            lbl_1_bss_45C.pos[arg0].z = arg2 + rad * sin(M541_DEG2RAD(ang));
            lbl_1_bss_45C.spawnTimer[arg0] = 0;
            lbl_1_bss_45C.spawnState[arg0]++;
            break;
        case 1:
            lbl_1_bss_45C.spawnTimer[arg0]++;
            if (lbl_1_bss_45C.spawnTimer[arg0] >= 90) {
                lbl_1_bss_45C.ang[arg0] = lbl_1_bss_45C.spawn[arg0].z;
                lbl_1_bss_45C.vel[arg0].x = lbl_1_bss_45C.unk8 * cos(M541_DEG2RAD(lbl_1_bss_45C.ang[arg0]));
                lbl_1_bss_45C.vel[arg0].y = 0.0f;
                lbl_1_bss_45C.vel[arg0].z = lbl_1_bss_45C.unk8 * sin(M541_DEG2RAD(lbl_1_bss_45C.ang[arg0]));
                lbl_1_bss_45C.spawnFlag[arg0] = 0;
                lbl_1_bss_45C.spawnState[arg0] = 1;
                ret = 1;
            }
            break;
    }
    return ret;
}

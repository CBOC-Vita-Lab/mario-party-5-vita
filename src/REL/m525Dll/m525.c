// The unit instantiates its own C sqrtf/fabs (at the end), so math.h is replaced by plain declarations.
#define _MATH_H
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double fabs(double x);
float sqrtf(float x);

#include "REL/m525Dll.h"

#include "game/audio.h"
#include "game/esprite.h"
#include "string.h"



int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

s32 lbl_1_data_0[13] = { 0x890000, 0x300000, 0xB40000, 0xEA0000, 0xE30000, 0x140000, 0xDD0000, 0x2A0000, 0xC60000, 0xAD0000, 0, 0, 0 };
s32 lbl_1_data_34[2][10] = {
    { 0x8C0000, 0x870095, 0x8C0003, 0x8C0004, 0x870096, 0x8C0006, 0, 0, 0, 0 },
    { 0x8C0000, 0x870093, 0x8C0003, 0x8C0004, 0x8C002B, 0x8C0006, 0x8C0031, 0x870094, 0x8C0019, 0x8C000E },
};
u8 lbl_1_data_84[2][10] = {
    { 0, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 0, 0, 1, 1, 0, 1, 1, 0, 0, 1 }, // 19 Dec data sweep: row 1 was wrong
};
u8 lbl_1_data_98[2][10] = {
    { 8, 15, 0, 3, 2, 8, 0, 0, 0, 0 },
    { 8, 0, 0, 8, 0, 8, 8, 0, 0xF, 4 }, // 19 Dec data sweep: row 1 was wrong
};
s32 lbl_1_data_AC[2][10] = {
    { 0, 0, 0, 8, 2, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 5, 0, 0, 0, 0, 0, 0x3C },
};
s32 lbl_1_data_FC = -1;
s32 lbl_1_data_100 = -1;
s32 lbl_1_data_104 = 1;
f32 lbl_1_data_108[11] = { -500.0f, 500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
f32 lbl_1_data_134[11] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
f32 lbl_1_data_160[4][4] = { { 0.0f, 700.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, { -310.0f, 0.0f, 0.0f, 0.0f }, { 310.0f, 0.0f, 0.0f, 0.0f } };
f32 lbl_1_data_1A0 = 1.0f; // trailing float of the 0x44-byte lbl_1_data_160 object
s32 lbl_1_data_1A4[5] = { 0, 0, 0, 0, 0 };
char lbl_1_data_1B8[] = "*** main mode error(%d)!!\n";

f32 lbl_1_bss_0;
s32 lbl_1_bss_4[2];
s32 lbl_1_bss_C;
s32 lbl_1_bss_10[2];
s32 lbl_1_bss_18[2];
f32 lbl_1_bss_20;
f32 lbl_1_bss_24;
f32 lbl_1_bss_28;
f32 lbl_1_bss_2C;
f32 lbl_1_bss_30;
Vec lbl_1_bss_34;
Vec lbl_1_bss_40;
Vec lbl_1_bss_4C;
s32 lbl_1_bss_58;
f32 lbl_1_bss_5C[6];
s32 lbl_1_bss_74;
s16 lbl_1_bss_78;
s16 lbl_1_bss_7A;
OMOBJMAN *lbl_1_bss_7C;
s32 lbl_1_bss_80;
OMOBJ *lbl_1_bss_84;
OMOBJ *lbl_1_bss_88;
OMOBJ *lbl_1_bss_8C[4];
OMOBJ *lbl_1_bss_9C;
OMOBJ *lbl_1_bss_A0;
M525PanQueue lbl_1_bss_A4[10];
M525Particle lbl_1_bss_16C[256];
M525Ball lbl_1_bss_316C[20];
M525Ring lbl_1_bss_339C;

// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
typedef struct M525Esprite_s {
    s16 memberNo;
    s16 animNo;
} M525ESPRITE;
typedef struct M525Espanim_s {
    u32 dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M525ESPANIM;
extern M525ESPRITE esprite[];
extern M525ESPANIM espanim[];

#define SGN(x) ((x) < 0 ? -1 : ((x) > 0 ? 1 : 0))

void fn_1_A0(void);
void fn_1_654(OMOBJ *obj);
void fn_1_A0(void);
void fn_1_654(OMOBJ *obj);
f32 fn_1_5930(f32 a, f32 b, f32 c, f32 d);
void fn_1_5AF4(OMOBJ *obj);
void fn_1_7698(HU3DMODEL *model, Mtx mtx);
void fn_1_7C60(HU3DMODEL *model, Mtx mtx);
void fn_1_8394(HU3DMODEL *model, Mtx mtx);
void fn_1_889C(OMOBJ *obj);
void fn_1_A690(OMOBJ *obj);
void fn_1_B930(OMOBJ *obj);
void fn_1_BDB4(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_C51C(OMOBJ *obj);
void fn_1_C574(OMOBJ *obj);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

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

void fn_1_A0(void)
{
    s32 i;
    f32 rotX, rotY, rotZ;
    HuVecF pos, target, up;

    for (i = 0; i < 2; i++) {
        CenterM[i].x += 25.0 * (((HuPadBtn[0] & 2) != 0) - ((HuPadBtn[0] & 1) != 0));
        CenterM[i].y += 25.0 * (((HuPadBtn[0] & 8) != 0) - ((HuPadBtn[0] & 4) != 0));
        CZoomM[i] += 25.0 * (((HuPadBtn[0] & 0x400) != 0) - ((HuPadBtn[0] & 0x800) != 0));
        CRotM[i].y += HuPadSubStkX[0] / 32.0;
        CRotM[i].x += HuPadSubStkY[0] / -32.0;
        rotX = CRotM[i].x;
        rotY = CRotM[i].y;
        rotZ = CRotM[i].z;
        pos.x = CenterM[i].x + CZoomM[i] * (sin((3.141592653589793 * rotY) / 180.0) * cos((3.141592653589793 * rotX) / 180.0));
        pos.y = CenterM[i].y + CZoomM[i] * -sin((3.141592653589793 * rotX) / 180.0);
        pos.z = CenterM[i].z + CZoomM[i] * (cos((3.141592653589793 * rotY) / 180.0) * cos((3.141592653589793 * rotX) / 180.0));
        target.x = CenterM[i].x;
        target.y = CenterM[i].y;
        target.z = CenterM[i].z;
        up.x = sin((3.141592653589793 * rotY) / 180.0) * sin((3.141592653589793 * rotX) / 180.0);
        up.y = cos((3.141592653589793 * rotX) / 180.0);
        up.z = cos((3.141592653589793 * rotY) / 180.0) * sin((3.141592653589793 * rotX) / 180.0);
    }
}

// NONMATCHING: stack frame 0x580 vs 0x5c0, float/GPR register allocation order differs
void fn_1_654(OMOBJ *obj)
{
    // NONMATCHING: logic verified 19 Dec (verify_13): case order 3,7,0/1,2,5/6; SGN order; 70.0f == bss_0 (was >=); stkLen reuse; double 0.5; dead 0.875*unkA0. Remaining = frame/reg layout, switch range check, Hu3DData temp ptr, dead local init
    M525Work *works[4];
    Mtx mtxHook;
    Mtx mtxBall;
    f32 stickX;
    f32 stickY;
    f32 btnA;
    f32 jumpA;
    f32 jumpB;
    s16 mot;
    f32 floorY;
    int row;
    f32 fade;
    f32 prevVel;
    f32 bestWidth;
    f32 bestTarget;
    f32 bestOther;
    f32 lo;
    f32 hi;
    f32 simAng;
    f32 simVel;
    f32 simY;
    f32 simVy;
    f32 xMin;
    f32 xMax;
    f32 blend;
    f32 sx;
    f32 sy;
    f32 stkLen;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 amb;
    f32 t;
    f32 hitAng;
    f32 gap;
    f32 pushW;
    f32 val;
    int i;
    int j;
    int k;
    int n;
    int ballId;
    int motIdx;
    u32 attr;
    HU3DMODEL *model;
    M525Work *w;
    int tmp;

    w = obj->data;
    stickX = 0.0f;
    stickY = 0.0f;
    btnA = 0.0f;
    jumpA = 0.0f;
    jumpB = 0.0f;
    mot = -1;
    floorY = 0.0f;
    row = w->idx != 0;
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_8C[i]->data;
    }
    lbl_1_data_AC[1][8] = (w->idx * 60) % 120;
    if (w->motNo != 2) {
        w->unkA8 = 0.0f;
        w->unkA0 = 0.0f;
    }
    w->unk2C++;
    w->unk34++;
    if (w->idx == 0) {
        fade = (w->unk58 <= 0) ? 1.0f : ((w->unk58 <= 450) ? 1.0f - (w->unk58 / 450.0f) : 0.0f);
        w->unk60++;
        prevVel = lbl_1_bss_339C.vel;
        lbl_1_bss_339C.ang += lbl_1_bss_339C.vel;
        lbl_1_bss_339C.vel += (lbl_1_bss_80 >= 0x3EB) * (lbl_1_bss_339C.acc * (lbl_1_bss_339C.ang < 0.0f ? 1 : -1));
        if (SGN(prevVel) != SGN(lbl_1_bss_339C.vel)) {
            w->unk34 = 0;
            w->unk60 = 0;
            w->unk5C = (rand8() % (w->dif == 2 ? 8 : 4)) == 0;
            if (w->padNo == -1 && w->state == 2) {
                bestWidth = 10000.0f;
                bestTarget = 0.0f;
                bestOther = 0.0f;
                for (i = 0; i < 3; i++) {
                    lo = -500.0f;
                    hi = 500.0f;
                    for (j = 1; j < 3; j++) {
                        lo = (lbl_1_bss_8C[i + 1]->trans.x > lbl_1_bss_8C[((i + j) % 3) + 1]->trans.x && lo < lbl_1_bss_8C[((i + j) % 3) + 1]->trans.x) ? lbl_1_bss_8C[((i + j) % 3) + 1]->trans.x : lo;
                        hi = (lbl_1_bss_8C[i + 1]->trans.x < lbl_1_bss_8C[((i + j) % 3) + 1]->trans.x && hi > lbl_1_bss_8C[((i + j) % 3) + 1]->trans.x) ? lbl_1_bss_8C[((i + j) % 3) + 1]->trans.x : hi;
                    }
                    if (hi - lo < bestWidth && works[i + 1]->unk30 == 0) {
                        bestWidth = hi - lo;
                        bestTarget = i + 1;
                        bestOther = (fabs(lbl_1_bss_8C[i + 1]->trans.x - lbl_1_bss_8C[((i + 1) % 3) + 1]->trans.x) < fabs(lbl_1_bss_8C[i + 1]->trans.x - lbl_1_bss_8C[((i + 2) % 3) + 1]->trans.x)) ? i + 1 : i + 2;
                    }
                }
                w->unkB8 = -1;
                if (w->dif == 4) {
                    w->unkB8 = (rand8() % 12) + 15;
                }
                w->unkB0 = bestTarget;
                w->unkB4 = 150.0f * (rand8() / 255.0f) - 75.0f;
            }
        }
        Hu3DModelRotSet(lbl_1_bss_88->mdlId[2], 0.0f, 0.0f, lbl_1_bss_339C.ang * fade);
        Hu3DModelRotSet(lbl_1_bss_88->mdlId[3], 0.0f, 0.0f, lbl_1_bss_339C.ang * fade);
        w->unk40++;
        switch (w->state) {
            case 1:
                mot = (w->unk40 == 0 || w->unk40 >= 30) ? 1 : 4;
                break;
            case 2:
                if (lbl_1_bss_80 == 0x3EB) {
                    if (lbl_1_bss_0 < 120.0f && lbl_1_bss_339C.vel > 0.0f && w->unk40 >= 11 && obj->trans.x > 120.0f && obj->trans.x < 220.0f) {
                        jumpA = 1.0f;
                    }
                    if (lbl_1_bss_0 < 120.0f && lbl_1_bss_339C.vel > 0.0f && w->unk40 >= 11 && obj->trans.x > -180.0f && obj->trans.x < -80.0f) {
                        jumpA = 1.0f;
                    }
                } else if (lbl_1_bss_80 == 0x3ED) {
                    if (w->padNo != -1) {
                        jumpA = (HuPadBtnDown[w->padNo] & 0x100) > 0;
                        jumpB = (HuPadBtnDown[w->padNo] & 0x200) > 0;
                    } else {
                        int aiWait[4] = { 17, 14, 12, 12 };
                        int aiRand[4] = { 4, 4, 2, 2 };
                        int dirRing;
                        dirRing = lbl_1_bss_339C.vel < 0.0f ? -1 : 1;
                        if (w->unkB8 == -1 && w->dif >= 4) {
                            w->unkB8 = 0;
                        } else if (w->unkB8 == -1) {
                            simAng = lbl_1_bss_339C.ang;
                            simVel = lbl_1_bss_339C.vel;
                            for (i = 0; i < ((f32)((aiWait[w->dif] + aiRand[w->dif] / 2) * 4) * 0.5f); i++) {
                                simAng += simVel;
                                simVel += lbl_1_bss_339C.acc * (simAng < 0.0f ? 1 : -1);
                            }
                            if ((f32)dirRing * ((f32)w->unkB4 + lbl_1_bss_8C[w->unkB0]->trans.x) < dirRing * (800.0 * sin(3.141592653589793 * simAng / 180.0))) {
                                w->unkB8 = 0;
                            }
                        }
                        for (i = 0; i < 5; i++) {
                            if (lbl_1_data_1A4[i] == 1) {
                                jumpA = 1.0f;
                            }
                            lbl_1_data_1A4[i] -= lbl_1_data_1A4[i] > 0;
                        }
                        if (w->unkB8 == 0) {
                            if (w->dif >= 4) {
                                if (lbl_1_bss_339C.vel < 0.0f && w->unk38 < 5) {
                                    jumpB = 1.0f;
                                    lbl_1_data_1A4[w->unk38] = ((0x50 - w->unk60) * 2) + (rand8() % 7) + 7;
                                }
                            } else if (w->dif >= 2) {
                                jumpB = w->unk5C;
                                jumpA = !(jumpB != 0.0f);
                            } else {
                                jumpA = 1.0f;
                            }
                            w->unkB8 = aiWait[w->dif] + (rand8() % aiRand[w->dif]);
                        }
                        w->unkB8 -= w->unkB8 > 0;
                    }
                }
                if (w->unk44 == 0 && lbl_1_bss_339C.vel * lbl_1_bss_339C.ang > 0.0f && fabs(lbl_1_bss_339C.vel) < 10.0f * lbl_1_bss_339C.acc && lbl_1_data_FC != 1 && lbl_1_bss_80 == 0x3EE) {
                    if (lbl_1_bss_0 >= 60.0f && lbl_1_data_FC == 0) {
                        w->unk44 = 1;
                        w->unk48 = (lbl_1_bss_80 == 0x3EE && lbl_1_bss_0 >= 60.0f && lbl_1_data_FC == 0) ? 1 : 0;
                        w->unk4C = obj->trans.x;
                        w->unk50 = obj->trans.y - 75.0f;
                        Hu3DModelHookReset(*obj->mdlId);
                        if (w->unk38 < 5) {
                            Hu3DModelAttrSet(lbl_1_bss_88->mdlId[w->unk38 + (w->unk3C * 5) + 0x17], 1);
                        }
                    }
                }
                if (w->unk44 == -1) {
                    ballId = w->unk38 + (w->unk3C * 5) + 0x17;
                    if (w->unk38 < 5) {
                        Hu3DModelAttrReset(lbl_1_bss_88->mdlId[ballId], 1);
                    }
                    w->unk44 = 0;
                }
                if (w->unk44 > 0) {
                    blend = (w->unk44 <= 23) ? w->unk44 / 23.0f : ((w->unk44 <= 27) ? 1.0f : 1.0f - ((w->unk44 - 27) / 23.0f));
                    obj->trans.x = ((1.0f - blend) * w->unk4C) + (blend * ((lbl_1_bss_339C.ang < 0.0f ? -1 : 1) * ((w->unk48 * 75) + 650)));
                    obj->trans.y = 125.0 * (1.0 - (((blend - 0.5) * (blend - 0.5)) / 0.25));
                    obj->trans.y += (800.0f * blend) + ((1.0f - blend) * w->unk50);
                    obj->rot.y = (w->unk44 <= 27 ? 1 : -1) * ((lbl_1_bss_339C.ang < 0.0f ? -1 : 1) * 90);
                    obj->rot.z = 0.0f;
                    mot = (blend != 1.0f) ? 2 : 3;
                    w->unk44++;
                    if (w->unk44 == 50) {
                        ballId = w->unk38 + (w->unk3C * 5) + 0x17;
                        if (w->unk38 < 5) {
                            Hu3DModelPosSet(lbl_1_bss_88->mdlId[ballId], 0.0f, 0.0f, 0.0f);
                            Hu3DModelScaleSet(lbl_1_bss_88->mdlId[ballId], 1.0833334f, 1.0833334f, 1.0833334f);
                            Hu3DModelHookSet(*obj->mdlId, CharModelItemHookGet(w->charNo, 2, 0), lbl_1_bss_88->mdlId[ballId]);
                            Hu3DModelAttrSet(lbl_1_bss_88->mdlId[ballId], 1);
                        }
                    }
                    if (w->unk44 == 26 && w->unk48 != 0 && lbl_1_bss_80 == 0x3EE) {
                        w->state = 4;
                        w->unk2C = 0;
                        w->unk58 = 1;
                    } else if (w->unk44 >= 50) {
                        w->unk44 = -1;
                    }
                } else {
                    w->unk54 = 1;
                    obj->trans.x = 800.0 * sin(3.141592653589793 * (lbl_1_bss_339C.ang * fade) / 180.0);
                    obj->trans.y = lbl_1_bss_339C.y - (800.0 * cos(3.141592653589793 * (lbl_1_bss_339C.ang * fade) / 180.0));
                    obj->rot.y = (w->unk54 != 0) ? 0 : 180;
                    obj->rot.z = lbl_1_bss_339C.ang * fade;
                    if (w->unk40 >= 11 && (jumpA != 0.0f || jumpB != 0.0f) && w->unk38 < 5) {
                        n = w->unk38 + (w->unk3C * 5);
                        Hu3DModelObjMtxGet(*obj->mdlId, CharModelItemHookGet(w->charNo, 2, 0), mtxBall);
                        w->unk40 = 0;
                        lbl_1_bss_316C[n].x = mtxBall[0][3];
                        lbl_1_bss_316C[n].y = mtxBall[1][3];
                        lbl_1_bss_316C[n].x = 0.9375f * obj->trans.x;
                        lbl_1_bss_316C[n].y = (0.9375f * obj->trans.y) + (lbl_1_bss_339C.y * 0.0625f);
                        lbl_1_bss_316C[n].vx = 0.0f;
                        lbl_1_bss_316C[n].vy = (jumpA != 0.0f) ? 0.0 : 5.860805860805861;
                        lbl_1_bss_316C[n].time = 1;
                        lbl_1_bss_316C[n].hit = 0;
                        Hu3DModelHookReset(*obj->mdlId);
                        w->unk38++;
                        w->unk38 = w->unk38 % 5;
                        w->unk3C += (w->unk38 == 0);
                        w->unk3C = w->unk3C % 4;
                        if (lbl_1_bss_A4[(jumpA != 0.0f) ? 5 : 4].count < 3) {
                            lbl_1_bss_A4[(jumpA != 0.0f) ? 5 : 4].pan[lbl_1_bss_A4[(jumpA != 0.0f) ? 5 : 4].count] = 0.25f * (obj->trans.x / 500.0f);
                            lbl_1_bss_A4[(jumpA != 0.0f) ? 5 : 4].count++;
                        }
                    }
                    mot = (w->unk40 == 0 || w->unk40 >= 30) ? 1 : 4;
                    if (w->unk40 == 20) {
                        ballId = w->unk38 + (w->unk3C * 5) + 0x17;
                        if (w->unk38 < 5) {
                            Hu3DModelAttrSet(lbl_1_bss_88->mdlId[ballId], 1);
                            Hu3DModelPosSet(lbl_1_bss_88->mdlId[ballId], 0.0f, 0.0f, 0.0f);
                            Hu3DModelScaleSet(lbl_1_bss_88->mdlId[ballId], 1.0833334f, 1.0833334f, 1.0833334f);
                            Hu3DModelHookSet(*obj->mdlId, CharModelItemHookGet(w->charNo, 2, 0), lbl_1_bss_88->mdlId[ballId]);
                        }
                    }
                }
                break;
            case 4:
                w->unk58++;
                if (w->unk2C >= 3) {
                    obj->rot.y *= 0.7f;
                    mot = 0;
                }
                break;
            case 6:
                w->unk58++;
                obj->rot.y = (0.3 * obj->rot.y) + (0.7 * (16.0f * (lbl_1_bss_8C[0]->trans.x < 0.0f ? -1 : 1)));
                if (lbl_1_bss_80 == 0x3EF) {
                    w->forceMot = 5;
                }
                break;
        }
        for (i = 0; i < 20; i++) {
            ballId = i + 0x17;
            Hu3DLLightColorSet(lbl_1_bss_88->mdlId[ballId], lbl_1_bss_316C[i].lightId, 255, 255, 255, 255);
            Hu3DModelAmbSet(lbl_1_bss_88->mdlId[ballId], 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrSet(lbl_1_bss_88->mdlId[ballId + 20], 1);
            if (lbl_1_bss_316C[i].time == 0) {
                if (lbl_1_bss_80 == 0x3EB) {
                    model = &Hu3DData[lbl_1_bss_88->mdlId[ballId]];
                    if ((model->attr & 0x8000) != 0) {
                        Hu3DModelObjMtxGet(*obj->mdlId, CharModelItemHookGet(w->charNo, 2, 0), mtxHook);
                        Hu3DModelAttrSet(lbl_1_bss_88->mdlId[ballId + 20], 1);
                        Hu3DModelPosSet(lbl_1_bss_88->mdlId[ballId + 20], mtxHook[0][3], mtxHook[1][3], mtxHook[2][3]);
                        Hu3DModelScaleSet(lbl_1_bss_88->mdlId[ballId + 20], 1.0833334f, 1.0833334f, 1.0833334f);
                    }
                }
            } else {
                lbl_1_bss_316C[i].vy += -0.1188118811881188;
                lbl_1_bss_316C[i].x += lbl_1_bss_316C[i].vx;
                lbl_1_bss_316C[i].y += lbl_1_bss_316C[i].vy;
                lbl_1_bss_316C[i].time++;
                Hu3DModelAttrReset(lbl_1_bss_88->mdlId[ballId], 1);
                Hu3DModelPosSet(lbl_1_bss_88->mdlId[ballId], lbl_1_bss_316C[i].x, lbl_1_bss_316C[i].y, 0.0f);
                Hu3DModelScaleSet(lbl_1_bss_88->mdlId[ballId], 1.0833334f, 1.0833334f, 1.0833334f);
                if (lbl_1_bss_80 == 0x3EB) {
                    Hu3DModelAttrReset(lbl_1_bss_88->mdlId[ballId + 20], 1);
                    Hu3DModelPosSet(lbl_1_bss_88->mdlId[ballId + 20], lbl_1_bss_316C[i].x, lbl_1_bss_316C[i].y, 0.0f);
                    Hu3DModelScaleSet(lbl_1_bss_88->mdlId[ballId + 20], 1.0833334f, 1.0833334f, 1.0833334f);
                }
                if (lbl_1_bss_316C[i].y <= -500.0f) {
                    lbl_1_bss_316C[i].time = 0;
                    Hu3DModelAttrSet(lbl_1_bss_88->mdlId[ballId], 1);
                } else if (lbl_1_bss_316C[i].hit != 0) {
                    if (lbl_1_bss_316C[i].time % 2 != 0) {
                        Hu3DModelAttrReset(lbl_1_bss_88->mdlId[ballId], 1);
                    } else {
                        Hu3DModelAttrSet(lbl_1_bss_88->mdlId[ballId], 1);
                    }
                }
                if (lbl_1_bss_80 == 0x3EB) {
                    dx = lbl_1_bss_316C[i].x - obj->trans.x;
                    dy = lbl_1_bss_316C[i].y - obj->trans.y;
                    dist = sqrtf((dx * dx) + (dy * dy));
                    amb = (1.0 - 0.55) + (0.55 * (dist < 175.0f ? 1.0f : ((dist < 225.0f) ? 1.0f - ((dist - 175.0f) / 50.0f) : 0.0f)));
                    tmp = 255.0f * amb;
                    if (sqrtf((dx * dx) + (dy * dy)) >= 100.0f) {
                        Hu3DLLightColorSet(lbl_1_bss_88->mdlId[ballId], lbl_1_bss_316C[i].lightId, tmp, tmp, tmp, 255);
                        Hu3DModelAmbSet(lbl_1_bss_88->mdlId[ballId], amb, amb, amb);
                    }
                }
            }
        }
    } else {
        switch (w->state) {
            case 3:
                if (obj->trans.y > -3000.0f) {
                    obj->trans.y += w->unkA4;
                    obj->trans.z -= 4.0f;
                    obj->rot.x = 45.0f;
                    obj->rot.y = 0.0f;
                    w->unkA4 += -0.60833335f;
                }
                mot = 4;
                break;
            case 2:
                switch (lbl_1_bss_80) {
                    case 0x3EE:
                        break;
                    case 0x3ED:
                        if (w->padNo != -1) {
                            stickX = HuPadStkX[w->padNo];
                            stickY = 0.0f;
                            btnA = (HuPadBtn[w->padNo] & 0x100) > 0;
                            jumpA = (HuPadBtnDown[w->padNo] & (w->motNo == 2 ? 0x140 : 0x100)) > 0;
                        } else {
                            switch (w->unkAC) {
                                case 0:
                                case 1: {
                                    int rngLink2[30][2] = { { -1, -1 } };
                                    int rngHead = 0;
                                    int rngCount = 1;
                                    f32 rngRange2[30][2] = { { -442.0f, 442.0f } }; // 19 Dec data sweep: was +-443 (original rodata_150 = +-442)
                                    for (i = 0; i < 22; i++) {
                                        if (i < 20) {
                                            int minAge[4] = { 30, 30, 10, 2 };
                                            int reach[4] = { 450, 450, 650, 1500 };
                                            if (lbl_1_bss_316C[i].time != 0 && lbl_1_bss_316C[i].hit == 0 && lbl_1_bss_316C[i].time >= minAge[w->dif]
                                                && !(lbl_1_bss_316C[i].y > obj->trans.y + reach[w->dif]) && !(lbl_1_bss_316C[i].vy > 0.0f)
                                                && (obj->trans.y - 10.0f) < lbl_1_bss_316C[i].y) {
                                                xMin = (lbl_1_bss_316C[i].x - 70.0f) - 5.0f;
                                                xMax = 5.0f + (70.0f + lbl_1_bss_316C[i].x);
                                                simY = lbl_1_bss_316C[i].y;
                                                simVy = lbl_1_bss_316C[i].vy;
                                                for (k = 0; (f32)k < 60.0f; k++) {
                                                    simVy = simVy + -0.1188118811881188;
                                                    simY += simVy;
                                                }
                                                if ((155.0f + obj->trans.y) >= simY) {
                                                    if (lbl_1_bss_316C[i].x < obj->trans.x) {
                                                        xMin = -492.0f;
                                                    } else {
                                                        xMax = 492.0f;
                                                    }
                                                }
                                            } else {
                                                continue;
                                            }
                                        } else {
                                            n = (((i + w->idx) - 20) % 3) + 1;
                                            if (works[n]->onGround != 0) {
                                                if (lbl_1_bss_8C[n]->trans.x < obj->trans.x) {
                                                    xMin = -482.0f;
                                                    xMax = 40.0f + (40.0f + lbl_1_bss_8C[n]->trans.x);
                                                } else {
                                                    xMin = (lbl_1_bss_8C[n]->trans.x - 40.0f) - 40.0f;
                                                    xMax = 482.0f;
                                                }
                                            } else {
                                                continue;
                                            }
                                        }
                                        j = rngHead;
                                        while (j != -1) {
                                            if (rngRange2[j][0] < xMin && xMin < rngRange2[j][1] && rngRange2[j][0] < xMax && xMax < rngRange2[j][1]) {
                                                rngLink2[rngCount][1] = rngLink2[j][1];
                                                rngLink2[j][1] = rngCount;
                                                rngLink2[rngCount][0] = j;
                                                rngRange2[rngCount][1] = rngRange2[j][1];
                                                rngRange2[rngCount][0] = xMax;
                                                rngRange2[j][1] = xMin;
                                                rngCount++;
                                                break;
                                            }
                                            if (xMin <= rngRange2[j][0] && rngRange2[j][0] <= xMax && xMin <= rngRange2[j][1] && rngRange2[j][1] <= xMax) {
                                                rngHead = (rngHead == j) ? rngLink2[j][1] : rngHead;
                                                if (rngLink2[j][0] != -1) {
                                                    rngLink2[rngLink2[j][0]][1] = rngLink2[j][1];
                                                }
                                                if (rngLink2[j][1] != -1) {
                                                    rngLink2[rngLink2[j][1]][0] = rngLink2[j][0];
                                                }
                                            } else if (rngRange2[j][0] < xMin && xMin < rngRange2[j][1]) {
                                                rngRange2[j][1] = xMin;
                                            } else if (rngRange2[j][0] < xMax && xMax < rngRange2[j][1]) {
                                                rngRange2[j][0] = xMax;
                                            }
                                            j = rngLink2[j][1];
                                        }
                                    }
                                    j = rngHead;
                                    w->unkBC = 10000.0f;
                                    while (j != -1) {
                                        if (j == rngHead || fabs(w->unkBC - obj->trans.x) > fabs(rngRange2[j][0] - obj->trans.x)
                                            || fabs(w->unkBC - obj->trans.x) > fabs(rngRange2[j][1] - obj->trans.x)) {
                                            w->unkBC = (fabs(rngRange2[j][0] - obj->trans.x) < fabs(rngRange2[j][1] - obj->trans.x)) ? rngRange2[j][0] : rngRange2[j][1];
                                        }
                                        if (rngRange2[j][0] <= obj->trans.x && obj->trans.x <= rngRange2[j][1]) {
                                            w->unkBC = obj->trans.x;
                                            break;
                                        }
                                        j = rngLink2[j][1];
                                    }
                                    if (w->unkBC == 10000.0f) {
                                        w->unkBC = obj->trans.x;
                                    }
                                    stickX = (w->unkBC - obj->trans.x) / 0.25f;
                                    if (w->dif == 0) {
                                        if (stickX != 0.0f && w->unk98 == 0 && w->unk94 == 0) {
                                            if (rand8() % 2 == 0) {
                                                w->unk98 = (rand8() % 4) + 13;
                                            }
                                            w->unk94 = (rand8() % 25) + 40;
                                        }
                                        stickX = (w->unk98 != 0) ? -stickX : stickX;
                                        w->unk94 -= w->unk94 > 0;
                                        w->unk98 -= w->unk98 > 0;
                                    }
                                    break;
                                }
                            }
                        }
                        break;
                }
                break;
            case 4:
                blend = (w->unk44 <= 45) ? w->unk44 / 45.0f : 1.0f;
                obj->trans.x = (200.0f * w->unk8C * blend) + ((1.0f - blend) * w->unk4C);
                obj->trans.z = blend * (50.0 + (-1500.0 + (-100.0 * fabs(w->unk8C))));
                obj->trans.y = 400.0 * (1.0 - (((blend - 0.5) * (blend - 0.5)) / 0.25));
                obj->trans.y += (400.0f * blend) + ((1.0f - blend) * w->unk50);
                obj->rot.y = (w->unk44 <= 55) ? 180.0f : ((w->unk44 <= 115) ? 180.0f + (180.0f * ((w->unk44 - 55) / 60.0f) * ((w->unk8C == 0.5 || w->unk8C == 0.0f) ? -1 : 1)) : 0.0f);
                lbl_1_data_AC[1][9] = (w->unk8C == 0.5 || w->unk8C == 0.0f) ? 0 : 60;
                obj->rot.z = 0.0f;
                mot = (w->unk44 <= 45) ? 2 : ((w->unk44 <= 55) ? 3 : ((w->unk44 <= 109) ? 9 : 0));
                w->unk44++;
                if (lbl_1_bss_80 == 0x3EF) {
                    w->state = 6;
                }
                break;
            case 6:
                obj->rot.y = obj->rot.y * 0.7;
                if (lbl_1_bss_80 == 0x3EF) {
                    w->forceMot = 5;
                }
                break;
        }
        if (w->state == 2) {
            switch (w->motNo) {
                case 3:
                    if (Hu3DMotionTimeGet(*obj->mdlId) >= 0.0f) {
                        mot = 7;
                        HuAudFXPanning(CharFXPlay(w->charNo, 0x1FF), 0.5 + (64.0f + (63.0f * (0.35f * (obj->trans.x / 500.0f)))));
                    }
                    break;
                case 7:
                    w->unk90 = 6;
                    if (Hu3DMotionTimeGet(*obj->mdlId) >= 28.0f) {
                        mot = 0;
                    }
                    break;
                case 0:
                case 1:
                    sx = 0.25 * stickX;
                    sy = 0.25 * -stickY;
                    stkLen = sqrtf((sx * sx) + (sy * sy));
                    if (stkLen >= 0.5f) {
                        if (stkLen < 2.5f) {
                            w->unkA0 = sx;
                            w->unkA8 += sy;
                        } else {
                            sx = sx / stkLen;
                            sy = sy / stkLen;
                            stkLen = 2.5f;
                            if (w->motNo != 2) {
                                w->unkA0 = sx * stkLen;
                                w->unkA8 = sy * stkLen;
                            } else {
                                w->unkA0 = (0.875 * w->unkA0) + (0.125 * (sx * stkLen));
                                w->unkA8 = (0.875 * w->unkA8) + (0.125 * (sy * stkLen));
                            }
                        }
                        w->unk9C = stkLen;
                        mot = 1;
                    } else if (w->motNo != 3) {
                        mot = 0;
                    }
                    w->unkA4 = 0.0f;
                    if (lbl_1_bss_80 == 0x3EE && lbl_1_data_FC == 1 - (w->idx / 2) && 70.0f == lbl_1_bss_0) {
                        w->state = 5;
                    } else if (jumpA != 0.0f) {
                        w->onGround = 0;
                        w->unk20 = 1;
                        w->unkA4 = 15.816668f;
                        mot = 2;
                    }
                    break;
                case 2:
                    sx = 0.25 * stickX;
                    sy = 0.25 * -stickY;
                    stkLen = sqrtf((sx * sx) + (sy * sy));
                    if (stkLen >= 0.5f) {
                        if (stkLen < 3.7f) {
                            w->unkA0 = sx;
                            w->unkA8 = sy;
                        } else {
                            sx = sx / stkLen;
                            sy = sy / stkLen;
                            stkLen = 3.7f;
                            if (w->motNo != 2) {
                                w->unkA0 = sx * stkLen;
                                w->unkA8 = sy * stkLen;
                            } else {
                                w->unkA0 = (0.875 * w->unkA0) + (0.125 * (sx * stkLen));
                                w->unkA8 = (0.875 * w->unkA8) + (0.125 * (sy * stkLen));
                            }
                        }
                        w->unk9C = stkLen;
                        obj->rot.y = 180.0 * (atan2(w->unkA0, w->unkA8) / 3.141592653589793);
                    } else {
                        0.875 * w->unkA0; // dead expression in the original (result unused)
                        0.875 * w->unkA8;
                    }
                    if (w->unk20 != 0) {
                        if (btnA != 0.0f) {
                            if (++w->unk20 > 4) {
                                w->unk20 = 0;
                            } else {
                                w->unkA4 += 2.4333334f;
                            }
                        } else {
                            w->unk20 = 0;
                        }
                    }
                    w->unkA4 += -1.2166667f;
                    if (w->onGround != 0) {
                        w->unkA4 = 0.0f;
                        mot = 3;
                        if (lbl_1_bss_A4[9].count < 3) {
                            lbl_1_bss_A4[9].pan[lbl_1_bss_A4[9].count] = 0.25f * (obj->trans.x / 500.0f);
                            lbl_1_bss_A4[9].count++;
                        }
                    }
                    break;
                case 5:
                case 6:
                    obj->rot.y = 2.4f + (0.8f * obj->rot.y);
                    break;
            }
        }
        if (w->state == 2) {
            if (w->unkA0 != 0.0f && w->unk80 != SGN(w->unkA0)) {
                w->unk84 = w->unk80;
                w->unk80 = SGN(w->unkA0);
                w->unk88 = 0;
            } else {
                w->unk88++;
            }
            if (w->unk88 < 10) {
                t = w->unk88 / 10.0f;
                obj->rot.y = ((1.0f - t) * (w->unk84 * 90)) + (90.0f * (t * w->unk80));
            } else {
                obj->trans.x += w->unkA0;
                obj->rot.y = w->unk80 * 90;
            }
            if (w->onGround == 0) {
                obj->trans.y += w->unkA4;
            }
            obj->trans.z += w->unkA8;
            obj->trans.x = (obj->trans.x < -442.0f) ? -442.0f : ((obj->trans.x > 442.0f) ? 442.0f : obj->trans.x);
            for (i = 0; i < 2; i++) {
                n = ((w->idx + i) % 3) + 1;
                gap = lbl_1_bss_8C[n]->trans.x - obj->trans.x;
                dy = fabs(lbl_1_bss_8C[n]->trans.y - obj->trans.y);
                if (works[n]->unk30 == 0) {
                    pushW = (dy > 130.0f) ? 0.0f : ((dy > 60.0f) ? 50.0f * (1.0f - ((dy - 60.0f) / 70.0f)) : 50.0f);
                    if (pushW != 0.0f && fabs(gap) < (50.0f + pushW)) {
                        obj->trans.x = lbl_1_bss_8C[n]->trans.x - ((50.0f + pushW) * ((lbl_1_bss_8C[n]->trans.x >= 482.0f) ? -1 : ((lbl_1_bss_8C[n]->trans.x <= -482.0f) ? 1 : (gap < 0.0f ? -1 : 1))));
                    }
                }
            }
            if (w->state != 5) {
                for (i = 0; i < 2; i++) {
                    n = (((w->idx + i) - 1) % 3) + 1;
                    if (works[n]->unk30 == 0) {
                        lbl_1_bss_8C[n]->trans.x = (lbl_1_bss_8C[n]->trans.x < -442.0f) ? -442.0f : ((lbl_1_bss_8C[n]->trans.x > 442.0f) ? 442.0f : lbl_1_bss_8C[n]->trans.x);
                    }
                }
                for (i = 0; i < 2; i++) {
                    n = ((w->idx + i) % 3) + 1;
                    gap = lbl_1_bss_8C[n]->trans.x - obj->trans.x;
                    dy = fabs(lbl_1_bss_8C[n]->trans.y - obj->trans.y);
                    if (works[n]->unk30 == 0) {
                        pushW = (dy > 130.0f) ? 0.0f : ((dy > 60.0f) ? 50.0f * (1.0f - ((dy - 60.0f) / 70.0f)) : 50.0f);
                        if (pushW != 0.0f && fabs(gap) < (50.0f + pushW)) {
                            lbl_1_bss_8C[n]->trans.x = obj->trans.x + ((50.0f + pushW) * ((obj->trans.x >= 482.0f) ? -1 : ((obj->trans.x <= -482.0f) ? 1 : (gap < 0.0f ? -1 : 1))));
                        }
                    }
                }
            }
            i = 0;
            while (lbl_1_data_108[i] < 500.0f) {
                if (lbl_1_data_108[i] <= obj->trans.x && obj->trans.x <= lbl_1_data_108[i + 1]) {
                    t = (obj->trans.x - lbl_1_data_108[i]) / (lbl_1_data_108[i + 1] - lbl_1_data_108[i]);
                    val = ((1.0f - t) * lbl_1_data_134[i]) + (t * lbl_1_data_134[i + 1]);
                    if (floorY > val) {
                        floorY = val;
                    }
                    break;
                }
                i++;
            }
            if (obj->trans.y < floorY) {
                obj->trans.y = floorY;
                if (w->unkA4 < 0.0f) {
                    if (w->onGround == 0) {
                        w->unk7C++;
                        w->unk7C = w->unk7C % 3;
                    }
                    w->onGround = 1;
                }
            }
            if (lbl_1_bss_80 == 0x3EB && lbl_1_bss_0 == 125.0f) {
                omVibrate(w->playerNo, 12, 4, 2);
            }
            if (lbl_1_bss_80 == 0x3EB) {
                if (lbl_1_bss_0 >= 125.0f && lbl_1_bss_0 < 185.0f) {
                    mot = 7;
                }
            }
            if (lbl_1_bss_80 == 0x3EB && lbl_1_bss_0 == 125.0f) {
                HuAudFXPanning(CharFXPlay(w->charNo, 0x1FF), 0.5 + (64.0f + (63.0f * (0.35f * (obj->trans.x / 500.0f)))));
            }
            if (lbl_1_bss_80 == 0x3EB && lbl_1_bss_0 < 110.0f) {
                mot = 8;
            }
            if (lbl_1_bss_80 == 0x3EA && lbl_1_bss_0 > 30.0f) {
                mot = 8;
            }
            for (i = 0; i < 20; i++) {
                if (lbl_1_bss_316C[i].time != 0 && lbl_1_bss_316C[i].hit == 0 && (obj->trans.x - 70.0f) < lbl_1_bss_316C[i].x && lbl_1_bss_316C[i].x < (70.0f + obj->trans.x)
                    && (obj->trans.y - 10.0f) < lbl_1_bss_316C[i].y && lbl_1_bss_316C[i].y < (155.0f + obj->trans.y)) {
                    lbl_1_bss_316C[i].hit = 1;
                    hitAng = 180.0 * (atan2(lbl_1_bss_316C[i].x - obj->trans.x, lbl_1_bss_316C[i].y - (70.0f + obj->trans.y)) / 3.141592653589793);
                    lbl_1_bss_316C[i].vx = 9.0 * sin(3.141592653589793 * hitAng / 180.0);
                    lbl_1_bss_316C[i].vy = 9.0 * -cos(3.141592653589793 * hitAng / 180.0);
                    w->unk30 = 1;
                    w->state = 3;
                    w->unkA4 = 10.0f;
                    omVibrate(w->playerNo, 12, 12, 0);
                    if (lbl_1_bss_80 == 0x3ED && works[1]->unk30 != 0 && works[2]->unk30 != 0 && works[3]->unk30 != 0) {
                        lbl_1_data_FC = 0;
                    }
                    if (lbl_1_bss_A4[6].count < 3) {
                        lbl_1_bss_A4[6].pan[lbl_1_bss_A4[6].count] = 0.25f * (obj->trans.x / 500.0f);
                        lbl_1_bss_A4[6].count++;
                    }
                    if (lbl_1_bss_A4[7].count < 3) {
                        lbl_1_bss_A4[7].pan[lbl_1_bss_A4[7].count] = 0.25f * (obj->trans.x / 500.0f);
                        lbl_1_bss_A4[7].count++;
                    }
                    lbl_1_bss_C = 1;
                    lbl_1_bss_5C[0] = 0.25f * (obj->trans.x / 500.0f);
                }
            }
        }
    }
    if (w->idx != 0) {
        for (i = 0; i < 3; i++) {
            if (w->onGround != 0 && w->unk30 == 0 && w->state < 4 && i == w->unk7C) {
                w->unk64[i] = obj->trans.x;
                w->unk70[i] = ((0.6f * (1.0f + w->unk70[i])) - 0.1f) - 1.0f;
                w->unk70[i] = (w->unk70[i] > 0.0f) ? 0.0f : ((w->unk70[i] < -1.0f) ? -1.0f : w->unk70[i]);
            } else {
                w->unk70[i] = 0.1f + (0.4f * w->unk70[i]);
                w->unk70[i] = (w->unk70[i] > 0.0f) ? 0.0f : ((w->unk70[i] < -1.0f) ? -1.0f : w->unk70[i]);
            }
        }
    }
    if (w->forceMot >= 0) {
        mot = w->forceMot;
    }
    if (lbl_1_bss_80 == 0x3EE && lbl_1_bss_0 == 2.0f && w->motNo == 0) {
        mot = 0;
        w->motNo = 8;
    }
    if (mot >= 0 && mot != w->motNo) {
        motIdx = mot;
        if (motIdx == 0 && (lbl_1_bss_80 == 0x3EC || lbl_1_bss_80 == 0x3ED)) {
            motIdx = 8;
        }
        attr = (lbl_1_data_84[row][motIdx] != 0) ? 0 : 0x40000001;
        Hu3DMotionShiftSet(*obj->mdlId, obj->mtnId[motIdx], lbl_1_data_AC[row][motIdx], lbl_1_data_98[row][motIdx], attr);
        w->motNo = mot;
    }
    if (w->idx == 0) {
        model = &Hu3DData[*obj->mdlId];
        t = w->unk34 / 80.0f;
        val = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
        blend = (lbl_1_bss_339C.vel < 0.0f) ? 1.0f - val : val;
        if (model->motIdShift == obj->mtnId[1]) {
            model->motShiftWork.time = blend * Hu3DMotionMotionMaxTimeGet(obj->mtnId[1]);
        }
        if (model->motId == obj->mtnId[1]) {
            model->motWork.time = blend * Hu3DMotionMotionMaxTimeGet(obj->mtnId[1]);
        }
    }
    obj->rot.y *= 1.0f - (w->unk90 / 6.0f);
    w->unk90 -= w->unk90 > 0;
    if (lbl_1_bss_80 == 0x3EF && lbl_1_data_FC != 1) {
        CharModelVoicePanSet(w->charNo, 0x40);
        return;
    }
    CharModelVoicePanSet(w->charNo, 0.5 + (64.0f + (63.0f * (0.35f * (obj->trans.x / 500.0f)))));
}

// idiom: `x / 2.0f` compiles to a var-first fmuls by 0.5 (`x * 0.5f` gives const-first fmuls)
f32 fn_1_5930(f32 a, f32 b, f32 c, f32 d)
{
    f32 total;
    f32 r1;
    f32 r2;
    f32 r3;

    total = (d / 2.0f) + ((b / 2.0f) + c);
    if (a < b) {
        r1 = (((1.0f + a) / 2.0f * a) / b) / total;
    } else {
        if (a < b + c) {
            r2 = ((((1.0f + b) / 2.0f * b) / b) / total) + ((a - b) / total);
        } else {
            if (a < ((d + (b + c)) - 1.0f)) {
                r3 = 1.0f - ((((1.0f + (((d + (b + c)) - a) - 1.0f)) / 2.0f *((((d + (b + c)) - 1.0f) - a) - 1.0f)) / (d - 1.0f)) / total);
            } else {
                r3 = 1.0f;
            }
            r2 = r3;
        }
        r1 = r2;
    }
    return r1;
}

// NONMATCHING: cror compare form and prevY stack slot differ; register order
void fn_1_5AF4(OMOBJ *obj)
{
    // NONMATCHING: logic verified 19 Dec (verify_13): 1.0f - keep locals now match; remaining = frame layout, inline fabs via stack, depth hoisted before `prevX < x` compare (pure), dead f25 init
    M525Work *works[4];
    f32 curX;
    f32 curY;
    f32 prevX;
    f32 prevY;
    f32 x;
    f32 lineY;
    f32 ratio;
    f32 depth;
    f32 t;
    f32 amt;
    f32 inv;
    f64 zero;
    int i;
    int k;
    int n;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_8C[i]->data;
    }
    curX = 0.0f;
    prevX = -500.0f;
    prevY = 0.0f;
    n = 0;
    lbl_1_data_108[0] = -500.0f;
    lbl_1_data_134[0] = 0.0f;
    while (curX < 500.0f) {
        curX = 500.0f;
        curY = 0.0f;
        for (k = 0; k < 9; k++) {
            x = works[(k / 3) + 1]->unk64[k % 3];
            if (prevX < x) {
                ratio = __fabs(x) / 1000.0;
                depth = (33.0f * works[(k / 3) + 1]->unk70[k % 3]) * (1.0 - ((0.875 * ratio) + (0.125 * (ratio * ratio))));
                t = (x - prevX) / (curX - prevX);
                lineY = (prevY * (1.0f - t)) + (curY * t);
                if (lineY > depth) {
                    curX = x;
                    curY = depth;
                }
            }
        }
        n++;
        lbl_1_data_108[n] = curX;
        lbl_1_data_134[n] = curY;
        prevX = curX;
        prevY = curY;
    }
    for (i = 0; i < 3; i++) {
        if (works[i + 1]->unk30 == 0 && works[i + 1]->state < 4 && works[i + 1]->onGround != 0) {
            x = works[i + 1]->unk64[works[i + 1]->unk7C];
            depth = 33.0f * works[i + 1]->unk70[works[i + 1]->unk7C];
            ratio = __fabs(x) / 1000.0;
            depth = depth * (1.0 - ((0.875 * ratio) + (0.125 * (ratio * ratio))));
            lbl_1_bss_8C[i + 1]->trans.y = depth;
        }
    }
    if (lbl_1_bss_80 <= 0x3E9) {
        for (i = 0; i < 2; i++) {
            CZoomM[i] = 1700.0f;
            CenterM[i].y = 115.0f;
            CRotM[i].x = 5.0f;
        }
    }
    if (lbl_1_bss_80 == 0x3EB) {
        for (i = 0; i < 2; i++) {
            f32 keepA = 0.96f;
            f32 tA = 1.0f - keepA;
            CZoomM[i] = (2400.0f * tA) + (keepA * CZoomM[i]);
            CenterM[i].y = (390.0f * tA) + (keepA * CenterM[i].y);
            CRotM[i].x = (18.0f * tA) + (keepA * CRotM[i].x);
        }
    }
    if (lbl_1_bss_80 == 0x3EC) {
        for (i = 0; i < 2; i++) {
            f32 keepB = 0.96f;
            f32 tB = 1.0f - keepB;
            CZoomM[i] = (2900.0f * tB) + (keepB * CZoomM[i]);
            CenterM[i].y = (390.0f * tB) + (keepB * CenterM[i].y);
            CRotM[i].x = keepB * CRotM[i].x;
        }
    }
    if (lbl_1_bss_80 == 0x3EE && lbl_1_data_FC == 1) {
        if (lbl_1_bss_0 >= 61.0f) {
            x = lbl_1_bss_0 - 61.0f;
            amt = fn_1_5930(x, 10.0f, 30.0f, 30.0f);
            inv = 1.0f - amt;
            if (lbl_1_bss_0 == 61.0f) {
                lbl_1_bss_30 = CZoomM[0];
                lbl_1_bss_2C = CenterM[0].x;
                lbl_1_bss_28 = CenterM[0].y;
                lbl_1_bss_24 = CenterM[0].z;
                lbl_1_bss_20 = CRotM[0].x;
            }
            if (lbl_1_bss_0 == 81.0f) {
                Hu3DModelShadowDispOff(*lbl_1_bss_8C[0]->mdlId);
                Hu3DModelShadowSet(*lbl_1_bss_8C[1]->mdlId);
                Hu3DModelShadowSet(*lbl_1_bss_8C[2]->mdlId);
                Hu3DModelShadowSet(*lbl_1_bss_8C[3]->mdlId);
                lbl_1_bss_4C.x = 0.0f;
                lbl_1_bss_4C.y = 2000.0f;
                lbl_1_bss_4C.z = -1500.0f;
                lbl_1_bss_40.x = 0.0f;
                lbl_1_bss_40.y = 0.0f;
                lbl_1_bss_40.z = -1.0f;
                lbl_1_bss_34.x = 0.0f;
                lbl_1_bss_34.y = 0.0f;
                lbl_1_bss_34.z = -1500.0f;
                Hu3DShadowMultiPosSet(&lbl_1_bss_4C, &lbl_1_bss_40, &lbl_1_bss_34, -1);
            }
            for (i = 0; i < 2; i++) {
                CZoomM[i] = (1300.0f * amt) + (lbl_1_bss_30 * inv);
                CenterM[i].x = lbl_1_bss_2C * inv;
                CenterM[i].y = (461.0f * amt) + (lbl_1_bss_28 * inv);
                CenterM[i].z = (-1500.0f * amt) + (lbl_1_bss_24 * inv);
                CRotM[i].x = (-4.0f * amt) + (lbl_1_bss_20 * inv);
            }
        }
    }
    if (lbl_1_bss_80 == 0x3EF) {
        if (lbl_1_data_FC == 0) {
            Hu3DModelPosSet(obj->mdlId[0x40], lbl_1_bss_8C[0]->trans.x, 100.0f + lbl_1_bss_8C[0]->trans.y, lbl_1_bss_8C[0]->trans.z);
            Hu3DModelAttrReset(obj->mdlId[0x14], 1);
            Hu3DModelPosSet(obj->mdlId[0x14], lbl_1_bss_8C[0]->trans.x, lbl_1_bss_8C[0]->trans.y, lbl_1_bss_8C[0]->trans.z);
            for (i = 0; i < 2; i++) {
                f32 keepC = 0.96f;
                t = 1.0f - keepC;
                CZoomM[i] = (1000.0f * t) + (keepC * CZoomM[i]);
                CenterM[i].x = (keepC * CenterM[i].x) + (t * lbl_1_bss_8C[0]->trans.x);
                CenterM[i].y = (keepC * CenterM[i].y) + (t * (100.0f + lbl_1_bss_8C[0]->trans.y));
                CenterM[i].z = (keepC * CenterM[i].z) + (t * lbl_1_bss_8C[0]->trans.z);
                CRotM[i].x = (-8.0f * t) + (keepC * CRotM[i].x);
                CRotM[i].y = (keepC * CRotM[i].y) + (16.0f * t * (lbl_1_bss_8C[0]->trans.x < 0.0f ? -1 : 1));
            }
            lbl_1_bss_4C.x = lbl_1_bss_8C[0]->trans.x;
            lbl_1_bss_4C.y = 2000.0f + lbl_1_bss_8C[0]->trans.y;
            lbl_1_bss_4C.z = lbl_1_bss_8C[0]->trans.z;
            lbl_1_bss_40.x = 0.0f;
            lbl_1_bss_40.y = 0.0f;
            lbl_1_bss_40.z = -1.0f;
            lbl_1_bss_34.x = lbl_1_bss_8C[0]->trans.x;
            lbl_1_bss_34.y = lbl_1_bss_8C[0]->trans.y;
            lbl_1_bss_34.z = lbl_1_bss_8C[0]->trans.z;
            Hu3DShadowMultiPosSet(&lbl_1_bss_4C, &lbl_1_bss_40, &lbl_1_bss_34, -1);
        } else {
            Hu3DModelPosSet(obj->mdlId[0x40], 0.0f, 461.0f, -1500.0f);
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrReset(obj->mdlId[i + 0x14], 1);
                Hu3DModelPosSet(obj->mdlId[i + 0x14], lbl_1_bss_8C[i + 1]->trans.x, lbl_1_bss_8C[i + 1]->trans.y, lbl_1_bss_8C[i + 1]->trans.z);
            }
            // ORIGINAL BUG: loop bound is -2, so this camera pull never runs
            for (i = 0; i < -2; i++) {
                f32 keepD = 0.9f;
                t = 1.0f - keepD;
                n = (works[1]->unk30 == 0) ? 1 : ((works[2]->unk30 == 0) ? 2 : 3);
                CZoomM[i] = (1300.0f * t) + (keepD * CZoomM[i]);
                CenterM[i].x = keepD * CenterM[i].x;
                CenterM[i].y = (461.0f * t) + (keepD * CenterM[i].y);
                CenterM[i].z = (-1500.0f * t) + (keepD * CenterM[i].z);
                CRotM[i].x = (-4.0f * t) + (keepD * CRotM[i].x);
            }
        }
    }
    if (lbl_1_data_FC != -1 && lbl_1_bss_80 >= 0x3EF) {
        if (lbl_1_data_FC == 1 || (lbl_1_bss_80 == 0x3EF && lbl_1_bss_0 > 7.0f)) {
            Hu3DModelAttrReset(lbl_1_bss_88->mdlId[0x40], 1);
        }
        for (i = 0; i < 256; i++) {
            if (lbl_1_bss_16C[i].time >= 256) {
                lbl_1_bss_16C[i].x = 900.0 * ((rand8() / 255.0f) - 0.5);
                lbl_1_bss_16C[i].y = 320.0f;
                lbl_1_bss_16C[i].z = 0.0f;
                lbl_1_bss_16C[i].vx = 400.0 * ((rand8() / 255.0f) - 0.5) * 0.00390625;
                lbl_1_bss_16C[i].vy = (-900.0f + (-100.0f * (rand8() / 255.0f))) * 0.00390625f;
                lbl_1_bss_16C[i].vz = 0.0f;
                lbl_1_bss_16C[i].axisX = 4.0 * ((rand8() / 255.0f) - 0.5);
                lbl_1_bss_16C[i].axisY = (rand8() / 255.0f) - 0.5;
                lbl_1_bss_16C[i].axisZ = 0.5 * ((rand8() / 255.0f) - 0.5);
                lbl_1_bss_16C[i].rate = 1.0f / (45.0f + (30.0f * (rand8() / 255.0f)));
                if (lbl_1_bss_16C[i].axisX == 0.0f && lbl_1_bss_16C[i].axisY == 0.0f && lbl_1_bss_16C[i].axisZ == 0.0f) {
                    lbl_1_bss_16C[i].axisX = 1.0f;
                }
                lbl_1_bss_16C[i].time = 0;
                lbl_1_bss_16C[i].unk4 = rand8() % 4;
            }
            lbl_1_bss_16C[i].x += lbl_1_bss_16C[i].vx;
            lbl_1_bss_16C[i].y += lbl_1_bss_16C[i].vy;
            lbl_1_bss_16C[i].z += lbl_1_bss_16C[i].vz;
            lbl_1_bss_16C[i].time++;
        }
    }
    if (lbl_1_bss_C != 0) {
        if (lbl_1_bss_18[0] > 1 && lbl_1_bss_A4[1].unk10 != -1) {
            HuAudFXStop(lbl_1_bss_A4[1].unk10);
            lbl_1_bss_A4[1].unk10 = -1;
        }
        if (lbl_1_bss_A4[1].count < 3) {
            lbl_1_bss_A4[1].pan[lbl_1_bss_A4[1].count] = lbl_1_bss_5C[0];
            lbl_1_bss_A4[1].count++;
        }
        lbl_1_bss_18[0] = 0x78;
        lbl_1_bss_C = 0;
    }
    lbl_1_bss_18[0] -= lbl_1_bss_18[0] > 0;
    if (lbl_1_bss_18[0] == 1 && lbl_1_bss_A4[1].unk10 != -1) {
        HuAudFXStop(lbl_1_bss_A4[1].unk10);
        lbl_1_bss_A4[1].unk10 = -1;
    }
    lbl_1_bss_4C.x = 0.0f;
    sin(1.5707963267948966);
    zero = 0.0;
    lbl_1_bss_4C.y = zero;
    lbl_1_bss_4C.z = 10000.0f;
    lbl_1_bss_40.x = 0.0f;
    lbl_1_bss_40.y = 1.0f;
    lbl_1_bss_40.z = 0.0f;
    lbl_1_bss_34.x = lbl_1_bss_8C[0]->trans.x;
    lbl_1_bss_34.y = lbl_1_bss_8C[0]->trans.y;
    lbl_1_bss_34.z = lbl_1_bss_8C[0]->trans.z;
    Hu3DModelPosSet(obj->mdlId[0xD], lbl_1_bss_8C[0]->trans.x, lbl_1_bss_8C[0]->trans.y, lbl_1_bss_8C[0]->trans.z);
}

void fn_1_7698(HU3DMODEL *model, Mtx mtx)
{
    M525Work *works[4];
    f32 zero3;
    f32 zero2;
    f32 zero1;
    f32 zero0;
    int lvl;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_8C[i]->data;
    }
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_58].animNo].anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    zero3 = 0.0f;
    zero2 = 0.0f;
    zero1 = -500.0f;
    zero0 = 0.0f;
    lvl = (lbl_1_bss_80 == 0x3EA || lbl_1_bss_80 == 0x3EB) ? 95.625 : 255.0;
    for (i = 0; lbl_1_data_108[i] < 500.0f; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 8);
        for (j = 0; j < 4; j++) {
            f32 offs[4] = { 2.0f, -2.0f, -8.0f, -12.0f };
            int alpha[4] = { 0, 255, 255, 0 };
            GXPosition3f32(lbl_1_data_108[i], lbl_1_data_134[i] + offs[j], 0.0f);
            GXColor4u8(lvl, lvl, lvl, alpha[j]);
            GXTexCoord2f32(50.0f * (lbl_1_data_108[i] / 500.0f), offs[j] / -10.0f);
            GXPosition3f32(lbl_1_data_108[i + 1], lbl_1_data_134[i + 1] + offs[j], 0.0f);
            GXColor4u8(lvl, lvl, lvl, alpha[j]);
            GXTexCoord2f32(50.0f * (lbl_1_data_108[i + 1] / 500.0f), offs[j] / -10.0f);
        }
    }
    GXPixModeSync();
}

void fn_1_7C60(HU3DMODEL *model, Mtx mtx)
{
    Vec quadRot[5];
    Vec quad[5] = { { -1.0f, -1.0f, 0.0f }, { 1.0f, -1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { -1.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    Mtx rotMtx;
    M525Work *works[4];
    Vec lightDir = { 0.0f, 1.0f, -1.0f };
    f32 dot;
    f32 level;
    int i;
    int j;
    int k;
    int idx;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_8C[i]->data;
    }
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    PSVECNormalize(&lightDir, &lightDir);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 256; i++) {
        int colors[5][3] = { { 255, 96, 96 }, { 96, 255, 104 }, { 96, 180, 255 }, { 255, 255, 90 }, { 232, 232, 232 } };
        Vec unusedAxis = { 1.0f, 0.0f, 0.0f };
        PSMTXRotAxisRad(rotMtx, (Vec *)&lbl_1_bss_16C[i].axisX, 0.017453292f * (360.0f * (lbl_1_bss_16C[i].time * lbl_1_bss_16C[i].rate)));
        PSMTXMultVecArray(rotMtx, quad, quadRot, 5);
        dot = PSVECDotProduct(&quadRot[4], &lightDir);
        GXBegin(GX_QUADS, GX_VTXFMT0, 8);
        for (j = 0; j < 2; j++) {
            level = (j == 0) ? dot : -dot;
            level = (level < 0.0f) ? 0.5f : 0.5f + (0.6f * level);
            level = (level > 1.0f) ? 1.0f : level;
            for (k = 0; k < 4; k++) {
                idx = (j == 0) ? k : 3 - k;
                GXPosition3f32((10.0f * quadRot[idx].x) + lbl_1_bss_16C[i].x, (10.0f * quadRot[idx].y) + lbl_1_bss_16C[i].y, (10.0f * quadRot[idx].z) + lbl_1_bss_16C[i].z);
                GXColor4u8(level * colors[lbl_1_bss_16C[i].unk4][0], level * colors[lbl_1_bss_16C[i].unk4][1], level * colors[lbl_1_bss_16C[i].unk4][2], 255);
            }
        }
    }
}

void fn_1_8394(HU3DMODEL *model, Mtx mtx)
{
    Mtx ident;
#ifdef TARGET_PC
    Mtx44 proj; /* C_MTXOrtho/Perspective write 4x4 (the decomp's Mtx overflows the stack frame on the host) */
#else
    Mtx proj;
#endif
    int lvl;

    C_MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    if (model->pos.x > 1.0f) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ONE, GX_LO_NOOP);
        lvl = 255.0f * (model->pos.x - 1.0f);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ZERO, GX_LO_NOOP);
        lvl = 255.0f * model->pos.x;
    }
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(lvl, lvl, lvl, 255);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor4u8(lvl, lvl, lvl, 255);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXColor4u8(lvl, lvl, lvl, 255);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor4u8(lvl, lvl, lvl, 255);
    GXTexCoord2f32(0.0f, 1.0f);
}

// NONMATCHING: register/stack allocation differs; jumptable not emitted
void fn_1_889C(OMOBJ *obj)
{
    // NONMATCHING: harmless - bool-to-int temporaries (explicit if/else flag setting in orig, stack temps for && chains) and 0x3ED/0x3EE inc expression; logic equal

    M525Work *works[4];
    int i;
    int j;
    int fx;
    int inc;
    int cnt;
    int carry;
    int tmp;
    int winner1;
    f32 t;
    f32 inv;
    f32 lvl;

    lbl_1_bss_4[0] += 1;
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_8C[i]->data;
    }
    for (i = 0; i < 10; i++) {
        int sndIds[10] = { 0x39C, 0x39C, 0x39B, 0x768, 0x769, 0x76A, 0x76B, 0x76C, 0x76D, 0x21 };
        if (lbl_1_bss_A4[i].count > 3) {
            lbl_1_bss_A4[i].count = 3;
        }
        if (lbl_1_bss_A4[i].count > 0 && sndIds[i] != -1) {
            fx = HuAudFXPlay(sndIds[i]);
            lbl_1_bss_A4[i].unk10 = fx;
            HuAudFXPanning(fx, 0.5 + (64.0f + (63.0f * lbl_1_bss_A4[i].pan[lbl_1_bss_A4[i].count - 1])));
            lbl_1_bss_A4[i].count--;
        }
    }
    if (omSysExitReq != 0 && WipeCheckEnd() == 0 && lbl_1_bss_10[0] == 0) {
        HuAudFadeOut(1000);
        lbl_1_data_104 = 1;
        lbl_1_bss_10[0] = 1;
    }
    switch (lbl_1_bss_80) {
        case 0x3E8:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f && lbl_1_bss_A4[2].count < 3) {
                lbl_1_bss_A4[2].pan[lbl_1_bss_A4[2].count] = 0.0f;
                lbl_1_bss_A4[2].count++;
            }
            if (lbl_1_bss_0 == 5.0f) {
                lbl_1_data_100 = HuAudSStreamPlay(0x59);
            }
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_80++;
                lbl_1_bss_0 = 0.0f;
                for (i = 0; i < 4; i++) {
                    works[i]->state = 2;
                }
            }
            break;
        case 0x3E9:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 > 30.0f) {
                lbl_1_bss_80++;
                lbl_1_bss_0 = 0.0f;
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[0x11], 1);
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[0x12], 1);
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[0x13], 1);
                Hu3DShadowMultiTPLvlSet(0.625f, -1);
                Hu3DModelAttrReset(lbl_1_bss_88->mdlId[0xE], 1);
                Hu3DModelAttrReset(lbl_1_bss_88->mdlId[0xF], 1);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[2], 7);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[4], 7);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[6], 7);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0x10], 1);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[0x10], 3);
                Hu3DMotionTimeSet(lbl_1_bss_88->mdlId[0x10], 0.0f);
                for (i = 1; i < 4; i++) {
                    Hu3DModelAmbSet(*lbl_1_bss_8C[i]->mdlId, 0.375f, 0.375f, 0.375f);
                    Hu3DLLightColorSet(*lbl_1_bss_8C[i]->mdlId, works[i]->lightId, 0x1F, 0x1F, 0x1F, 0xFF);
                    Hu3DLLightPosSet(*lbl_1_bss_8C[i]->mdlId, works[i]->lightId, 0.0f, 0.0f, 500.0f, 0.0f, -1.0f, -3.0f);
                }
                if (lbl_1_bss_A4[3].count < 3) {
                    lbl_1_bss_A4[3].pan[lbl_1_bss_A4[3].count] = 0.0f;
                    lbl_1_bss_A4[3].count++;
                }
            }
            break;
        case 0x3EA:
            lbl_1_bss_0 += 1.0f;
            inc = (lbl_1_bss_0 == 20.0f);
            if (lbl_1_bss_0 > 60.0f) {
                lbl_1_bss_80++;
                lbl_1_bss_0 = 0.0f;
            }
            break;
        case 0x3EB:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 > 180.0f) {
                lbl_1_bss_80++;
                lbl_1_bss_0 = 0.0f;
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[1], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[2], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[4], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[6], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0xA], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0xB], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0xC], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0x10], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0x3F], 1);
                Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0xE], 2);
                for (i = 1; i < 4; i++) {
                    Hu3DModelAmbSet(*lbl_1_bss_8C[i]->mdlId, 1.0f, 1.0f, 1.0f);
                }
                for (i = 0; i < 4; i++) {
                    Hu3DModelLayerSet(lbl_1_bss_88->mdlId[i + 0x17], 2);
                }
                for (i = 0; i < 20; i++) {
                    Hu3DModelCameraSet(lbl_1_bss_88->mdlId[i + 0x17], 1);
                    Hu3DModelLayerSet(lbl_1_bss_88->mdlId[i + 0x17], 4);
                    Hu3DModelShadowDispOff(lbl_1_bss_88->mdlId[i + 0x17]);
                }
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[0xF], 1);
                Hu3DModelPosSet(lbl_1_bss_88->mdlId[0xE], 0.45f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[0xD], 1);
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[3], 1);
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[5], 1);
                Hu3DModelAttrSet(lbl_1_bss_88->mdlId[7], 1);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[2], 0);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[4], 0);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[6], 0);
                Hu3DModelLayerSet(lbl_1_bss_88->mdlId[0x10], 0);
                Hu3DModelShadowMapObjReset(lbl_1_bss_88->mdlId[0]);
                Hu3DModelShadowMapObjReset(lbl_1_bss_88->mdlId[1]);
                Hu3DModelShadowMapObjReset(lbl_1_bss_88->mdlId[2]);
                Hu3DModelShadowMapObjReset(lbl_1_bss_88->mdlId[0xC]);
                Hu3DModelShadowMapObjReset(lbl_1_bss_88->mdlId[6]);
                Hu3DModelShadowMapObjReset(lbl_1_bss_88->mdlId[0xB]);
                lbl_1_bss_4C.x = 0.0f;
                lbl_1_bss_4C.y = 10000.0f;
                lbl_1_bss_4C.z = 0.0f;
                lbl_1_bss_40.x = 0.0f;
                lbl_1_bss_40.y = 0.0f;
                lbl_1_bss_40.z = -1.0f;
                lbl_1_bss_34.x = 0.0f;
                lbl_1_bss_34.y = 0.0f;
                lbl_1_bss_34.z = 0.0f;
                Hu3DShadowMultiPosSet(&lbl_1_bss_4C, &lbl_1_bss_40, &lbl_1_bss_34, -1);
            }
            break;
        case 0x3EC:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 1.0f && lbl_1_bss_A4[2].unk10 != -1) {
                HuAudFXFadeOut(lbl_1_bss_A4[2].unk10, 0x7D0);
                lbl_1_bss_A4[2].unk10 = -1;
            }
            if (lbl_1_bss_0 == 21.0f) {
                Hu3DModelAttrReset(lbl_1_bss_88->mdlId[0x10], 0x40000002);
            }
            if (!(lbl_1_bss_0 < 20.0f)) {
                if (lbl_1_bss_0 < 80.0f) {
                    Hu3DModelPosSet(lbl_1_bss_88->mdlId[0xE], (1.0 - 0.55) + (0.55 * ((lbl_1_bss_0 - 20.0f) / 60.0f)), 0.0f, 0.0f);
                } else if (lbl_1_bss_0 == 80.0f) {
                    Hu3DModelAttrSet(lbl_1_bss_88->mdlId[0xE], 1);
                }
            }
            if (lbl_1_bss_0 > 20.0f) {
                if (lbl_1_bss_0 <= 80.0f) {
                    t = (lbl_1_bss_0 - 20.0f) / 60.0f;
                    inv = 1.0f - t;
                    lvl = 255.0 * (t + (0.2777777777777778 * inv));
                    for (i = 1; i < 4; i++) {
                        Hu3DLLightColorSet(*lbl_1_bss_8C[i]->mdlId, works[i]->lightId, (s32)lvl, (s32)lvl, (s32)lvl, 0xFF);
                        Hu3DLLightPosSet(*lbl_1_bss_8C[i]->mdlId, works[i]->lightId, 0.0f, 500.0f * t, 500.0f * inv, 0.0f, (-3.0f * t) + (-2.0f * inv), (-1.0f * t) + (-2.0f * inv));
                    }
                }
            }
            if (lbl_1_bss_0 == 5.0f && lbl_1_bss_7A < 0) {
                lbl_1_bss_7A = GameMesMgStartCreate();
            }
            if (lbl_1_bss_0 >= 5.0f && GameMesStatGet(lbl_1_bss_7A) == 0 && lbl_1_bss_7A >= 0) {
                lbl_1_bss_80++;
                lbl_1_bss_74 = 0x708;
                lbl_1_bss_7A = -1;
                lbl_1_bss_0 = 0.0f;
                for (i = 0; i < 4; i++) {
                    Hu3DModelCameraSet(*lbl_1_bss_8C[i]->mdlId, 1);
                    Hu3DModelCameraSet(lbl_1_bss_88->mdlId[0x10], 1);
                }
            }
            break;
        case 0x3ED:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_74 == 0x708) {
                lbl_1_bss_78 = GameMesTimerCreate(lbl_1_bss_74 / 60);
                GameMesPosSet(lbl_1_bss_78, 288.0f, 64.0f);
            }
            if (lbl_1_bss_74 <= 0xE10) {
                GameMesDispSet(lbl_1_bss_78, 1, (lbl_1_bss_74 + 0x3A) / 60);
            }
            lbl_1_bss_74--;
            if (lbl_1_bss_74 <= 0 || lbl_1_data_FC != -1) {
                lbl_1_bss_80 = 0x3EE;
                lbl_1_bss_0 = 0.0f;
                lbl_1_data_FC = (lbl_1_data_FC != -1) ? lbl_1_data_FC : 1;
                if (lbl_1_data_FC == 1) {
                    for (i = 0; i < 20; i++) {
                        lbl_1_bss_316C[i].hit = 1;
                    }
                }
            }
            break;
        case 0x3EE:
            if (lbl_1_bss_7A < 0 && lbl_1_bss_0 == 0.0f) {
                GameMesDispSet(lbl_1_bss_78, 2, -1);
                lbl_1_bss_7A = GameMesMgFinishCreate();
                if (lbl_1_data_100 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_100, 0x64);
                }
            } else if (GameMesStatGet(lbl_1_bss_7A) == 0) {
                if (lbl_1_bss_0 >= 180.0f) {
                    lbl_1_bss_80++;
                    lbl_1_bss_0 = 0.0f;
                    if (lbl_1_bss_A4[1].unk10 != -1) {
                        HuAudFXStop(lbl_1_bss_A4[1].unk10);
                        lbl_1_bss_A4[1].unk10 = -1;
                    }
                    if (lbl_1_bss_A4[0].count < 3) {
                        lbl_1_bss_A4[0].pan[lbl_1_bss_A4[0].count] = 0.0f;
                        lbl_1_bss_A4[0].count++;
                    }
                    if (lbl_1_data_FC != 4) {
                        winner1 = works[lbl_1_data_FC]->playerNo;
                        if (_CheckFlag(0x1000F) == 0) {
                            GwPlayer[winner1].mgCoinBonus = 10;
                        }
                        if (lbl_1_data_FC != 0) {
                            winner1 = works[2]->playerNo;
                            if (_CheckFlag(0x1000F) == 0) {
                                GwPlayer[winner1].mgCoinBonus = 10;
                            }
                            winner1 = works[3]->playerNo;
                            if (_CheckFlag(0x1000F) == 0) {
                                GwPlayer[winner1].mgCoinBonus = 10;
                            }
                        }
                        lbl_1_bss_7A = GameMesMgWinnerCreate(works[lbl_1_data_FC]->charNo, (lbl_1_data_FC == 0) ? -1 : works[2]->charNo, (lbl_1_data_FC == 0) ? -1 : works[3]->charNo, -1);
                        HuAudSStreamPlay(0x79);
                    } else {
                        lbl_1_bss_7A = GameMesMgDrawCreate();
                        HuAudSStreamPlay(0x7B);
                    }
                }
            }
            if (lbl_1_data_FC == 0) {
                inc = (lbl_1_bss_0 < 175.0f || works[0]->state == 4);
            } else {
                inc = !(lbl_1_bss_0 == 60.0f && !((works[1]->unk30 != 0 || works[1]->motNo == 0) && (works[2]->unk30 != 0 || works[2]->motNo == 0) && (works[3]->unk30 != 0 || works[3]->motNo == 0)));
            }
            lbl_1_bss_0 += inc;
            if (lbl_1_data_FC == 1 && lbl_1_bss_0 == 61.0f) {
                int order[3] = { -2, -2, -2 };
                cnt = 0;
                for (i = 0; i < 3; i++) {
                    carry = -1;
                    if (works[i + 1]->unk30 == 0) {
                        cnt++;
                        for (j = 0; j < 3; j++) {
                            if (carry == -1) {
                                if (order[j] == -2 || lbl_1_bss_8C[order[j] + 1]->trans.x > lbl_1_bss_8C[i + 1]->trans.x) {
                                    carry = order[j];
                                    order[j] = i;
                                }
                            } else {
                                tmp = order[j];
                                order[j] = carry;
                                carry = tmp;
                            }
                        }
                    }
                }
                for (j = 0; j < 3; j++) {
                    if (order[j] >= 0) {
                        works[order[j] + 1]->unk8C = (f32)j - ((f32)(cnt - 1) * 0.5f);
                    }
                }
                for (i = 1; i < 4; i++) {
                    if (works[i]->unk30 == 0) {
                        works[i]->state = 4;
                        works[i]->unk4C = lbl_1_bss_8C[i]->trans.x;
                        works[i]->unk50 = lbl_1_bss_8C[i]->trans.y;
                        works[i]->unk44 = 0;
                    }
                }
                if (lbl_1_bss_A4[8].count < 3) {
                    lbl_1_bss_A4[8].pan[lbl_1_bss_A4[8].count] = 0.0f;
                    lbl_1_bss_A4[8].count++;
                }
                for (i = 0; i < 20; i++) {
                    if (lbl_1_bss_316C[i].time != 0) {
                        lbl_1_bss_316C[i].time = 0;
                        Hu3DModelAttrSet(lbl_1_bss_88->mdlId[i + 0x17], 1);
                    }
                }
            }
            break;
        case 0x3EF:
            lbl_1_bss_0 += 1.0f;
            for (i = 0; i < 4; i++) {
                if (lbl_1_data_FC == 4 || lbl_1_data_FC == i / 2) {
                    works[i]->state = (works[i]->state == 4) ? 6 : works[i]->state;
                }
            }
            if (lbl_1_bss_0 > 210.0f && lbl_1_bss_10[0] == 0) {
                if (lbl_1_bss_A4[0].unk10 != -1) {
                    HuAudFXFadeOut(lbl_1_bss_A4[0].unk10, 0x3E8);
                    lbl_1_bss_A4[0].unk10 = -1;
                }
                lbl_1_bss_7A = -1;
                lbl_1_bss_10[0] = 1;
            }
            break;
        default:
            OSReport(lbl_1_data_1B8, lbl_1_bss_80);
            break;
    }
}

// jumptable_1_data_1D4 (fn_1_889C switch) precedes this string in .data
char lbl_1_data_1F4[] = "******* M525 ObjectSetup *********\n";

// NONMATCHING: one fewer saved GPR (ternary temps); register order
void fn_1_A690(OMOBJ *obj)
{
    M525Ring ringCopy;
    s16 light;
    int i;
    int id;

    id = 0;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x530006, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 0);
    Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
    light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, -500.0f, 500.0f, 0.0f, 1.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(obj->mdlId[id], light);
    Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    Hu3DModelShadowMapSet(obj->mdlId[id]);
    id = 1;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x530007, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 0);
    Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
    light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, -500.0f, 500.0f, 0.0f, 1.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(obj->mdlId[id], light);
    Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    Hu3DModelShadowMapSet(obj->mdlId[id]);
    id = 2;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x530000, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 0);
    Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
    light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, 500.0f, 500.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(obj->mdlId[id], light);
    Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
    // ORIGINAL BUG: clears a local copy of the ring state, not lbl_1_bss_339C itself
    ringCopy = lbl_1_bss_339C;
    memset(&ringCopy, 0, 0x14);
    lbl_1_bss_339C.y = 1400.0f;
    lbl_1_bss_339C.ang = -35.0f;
    lbl_1_bss_339C.vel = 0.0f;
    lbl_1_bss_339C.acc = 40.0f;
    lbl_1_bss_339C.acc = __fabs(lbl_1_bss_339C.ang /((1.0f + lbl_1_bss_339C.acc) * (lbl_1_bss_339C.acc / 2.0f)));
    Hu3DModelPosSet(obj->mdlId[id], 0.0f, lbl_1_bss_339C.y, 0.0f);
    Hu3DModelRotSet(obj->mdlId[id], 0.0f, 0.0f, lbl_1_bss_339C.ang);
    Hu3DModelCameraSet(obj->mdlId[id], 1);
    Hu3DModelShadowMapSet(obj->mdlId[id]);
    obj->mdlId[id + 1] = Hu3DModelLink(obj->mdlId[id]);
    Hu3DModelPosSet(obj->mdlId[id + 1], 0.0f, lbl_1_bss_339C.y, 0.0f);
    Hu3DModelCameraSet(obj->mdlId[id + 1], 2);
    Hu3DModelShadowSet(obj->mdlId[id + 1]);
    Hu3DModelAttrSet(obj->mdlId[id + 1], 8);
    for (i = 0; i < 2; i++) {
        id = (i * 2) + 4;
        obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum((i == 0) ? 0x530001 : 0x530002, 0x10000000, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[id], 0);
        Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
        light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, 500.0f, 500.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
        Hu3DLLightInfinitytSet(obj->mdlId[id], light);
        Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
        Hu3DModelCameraSet(obj->mdlId[id], 1);
        Hu3DModelShadowMapSet(obj->mdlId[id]);
        obj->mdlId[id + 1] = Hu3DModelLink(obj->mdlId[id]);
        Hu3DModelCameraSet(obj->mdlId[id + 1], 2);
        Hu3DModelShadowSet(obj->mdlId[id + 1]);
        Hu3DModelAttrSet(obj->mdlId[id + 1], 8);
    }
    id = 8;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x530003, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 0);
    Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
    light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, 500.0f, 500.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(obj->mdlId[id], light);
    Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
    Hu3DModelCameraSet(obj->mdlId[id], 1);
    for (i = 0; i < 2; i++) {
        id = i + 0xA;
        obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum((i == 0) ? 0x530004 : 0x530005, 0x10000000, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[id], 0);
        Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
        light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, 500.0f, 500.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
        Hu3DLLightInfinitytSet(obj->mdlId[id], light);
        Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
        Hu3DModelCameraSet(obj->mdlId[id], 2);
        Hu3DModelShadowMapSet(obj->mdlId[id]);
    }
    id = 0xC;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x530008, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 0);
    Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
    light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, -500.0f, 500.0f, 0.0f, 1.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(obj->mdlId[id], light);
    Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    Hu3DModelShadowMapSet(obj->mdlId[id]);
    id = 0x10;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x530009, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 7);
    Hu3DMotionTimeSet(obj->mdlId[id], 10.0f);
    Hu3DMotionSpeedSet(obj->mdlId[id], 0.25f);
    Hu3DModelAttrSet(obj->mdlId[id], 0x40000002);
    light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, -500.0f, 500.0f, 0.0f, 1.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(obj->mdlId[id], light);
    Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    memset(&lbl_1_bss_316C, 0, 0x230);
    for (i = 0; i < 20; i++) {
        int balls[5] = { 0x53000D, 0x53000E, 0x53000F, 0x530010, 0x530011 };
        id = i + 0x17;
        if (i < 5) {
            obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(balls[i], 0x10000000, HEAP_MODEL));
        } else {
            obj->mdlId[id] = Hu3DModelLink(obj->mdlId[(i % 5) + 0x17]);
        }
        Hu3DModelLayerSet(obj->mdlId[id], 0);
        Hu3DModelAttrSet(obj->mdlId[id], 0x40000001);
        Hu3DModelAttrSet(obj->mdlId[id], 0x400001);
        Hu3DModelCameraSet(obj->mdlId[id], 2);
        light = Hu3DLLightCreate(obj->mdlId[id], 0.0f, 500.0f, 500.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
        Hu3DLLightInfinitytSet(obj->mdlId[id], light);
        Hu3DLLightStaticSet(obj->mdlId[id], light, 1);
        lbl_1_bss_316C[i].lightId = light;
        obj->mdlId[id + 0x14] = Hu3DModelLink(obj->mdlId[id]);
        Hu3DModelCameraSet(obj->mdlId[id + 0x14], 2);
        Hu3DModelShadowSet(obj->mdlId[id + 0x14]);
        Hu3DModelAttrSet(obj->mdlId[id + 0x14], 8);
    }
    for (i = 0; i < 3; i++) {
        id = i + 0x11;
        if (i == 0) {
            obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x53000A, 0x10000000, HEAP_MODEL));
        } else {
            obj->mdlId[id] = Hu3DModelLink(obj->mdlId[0x11]);
        }
        Hu3DModelLayerSet(obj->mdlId[id], 3);
        Hu3DModelPosSet(obj->mdlId[id], lbl_1_data_160[i + 1][0], lbl_1_data_160[i + 1][1], lbl_1_data_160[i + 1][2]);
        Hu3DModelCameraSet(obj->mdlId[id], 2);
    }
    for (i = 0; i < 3; i++) {
        id = i + 0x14;
        if (i == 0) {
            obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x53000B, 0x10000000, HEAP_MODEL));
        } else {
            obj->mdlId[id] = Hu3DModelLink(obj->mdlId[0x14]);
        }
        Hu3DModelLayerSet(obj->mdlId[id], 7);
        Hu3DModelCameraSet(obj->mdlId[id], 1);
        Hu3DModelAttrSet(obj->mdlId[id], 1);
    }
    id = 0xD;
    obj->mdlId[id] = Hu3DModelCreate(HuDataSelHeapReadNum(0x53000C, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[id], 0);
    Hu3DModelAttrSet(obj->mdlId[id], 8);
    Hu3DModelCameraSet(obj->mdlId[id], 3);
    Hu3DModelShadowSet(obj->mdlId[id]);
    Hu3DModelScaleSet(obj->mdlId[id], 2.0f, 2.0f, 2.0f);
    espDispOff(lbl_1_bss_58 = espEntry(0x530012, 0, 0));
    id = 0x3F;
    obj->mdlId[id] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_7698);
    Hu3DModelLayerSet(obj->mdlId[id], 3);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    id = 0xE;
    obj->mdlId[id] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_8394);
    Hu3DModelLayerSet(obj->mdlId[id], 6);
    Hu3DModelCameraSet(obj->mdlId[id], 1);
    Hu3DModelPosSet(obj->mdlId[id], 0.375f, 0.0f, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[id], 1);
    id = 0xF;
    obj->mdlId[id] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_8394);
    Hu3DModelLayerSet(obj->mdlId[id], 6);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    Hu3DModelPosSet(obj->mdlId[id], 1.2f, 0.0f, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[id], 1);
    memset(&lbl_1_bss_16C, 0, 0x3000);
    id = 0x40;
    obj->mdlId[id] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_7C60);
    Hu3DModelLayerSet(obj->mdlId[id], 7);
    Hu3DModelCameraSet(obj->mdlId[id], 2);
    Hu3DModelAttrSet(obj->mdlId[id], 1);
    for (i = 0; i < 256; i++) {
        lbl_1_bss_16C[i].time = i;
        lbl_1_bss_16C[i].y = -1000.0f;
    }
    obj->objFunc = fn_1_5AF4;
}

void fn_1_B930(OMOBJ *obj)
{
    int order[4] = { 0, 1, 2, 3 };
    int n;
    int row;
    int i;
    int j;
    M525Work *w;

    n = 0;
    row = obj->work[0] != 0;
    w = obj->data;
    memset(w, 0, 0xC4);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grp) {
                order[n] = j;
                n++;
            }
        }
    }
    w->idx = obj->work[0];
    w->playerNo = order[w->idx];
    if (w->playerNo == 4) {
        w->playerNo = w->idx;
    }
    w->charNo = GwPlayerConf[w->playerNo].charNo;
    w->unk8 = (w->charNo >= 9) ? 9 : w->charNo;
    w->padNo = (GwPlayerConf[w->playerNo].type != 0) ? -1 : GwPlayerConf[w->playerNo].padNo;
    w->dif = (w->padNo != -1) ? 0 : GwPlayerConf[w->playerNo].dif;
    w->onGround = 1;
    w->state = 2;
    w->unkAC = 0;
    if (w->idx == 0) {
        w->unk40 = 0xFF;
    }
    *obj->mdlId = CharModelCreate(w->charNo, (w->idx == 0) ? 2 : 2);
    Hu3DModelLayerSet(*obj->mdlId, 2);
    Hu3DModelCameraSet(*obj->mdlId, 2);
    Hu3DModelAttrReset(*obj->mdlId, 0x40000002);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    if (w->idx == 0) {
        Hu3DModelShadowSet(*obj->mdlId);
    }
    CharEffectLayerSet(3);
    w->lightId = Hu3DLLightCreate(*obj->mdlId, 0.0f, 500.0f, 0.0f, 0.0f, -3.0f, -1.0f, 255, 255, 255);
    Hu3DLLightInfinitytSet(*obj->mdlId, w->lightId);
    Hu3DLLightStaticSet(*obj->mdlId, w->lightId, 1);
    Hu3DModelAmbSet(*obj->mdlId, 1.0f, 1.0f, 1.0f);
    w->motNo = (w->idx == 0) ? 1 : 0;
    w->forceMot = -1;
    for (i = 0; i < ((row == 0) ? 6 : 10); i++) {
        obj->mtnId[i] = CharMotionCreate(w->charNo, lbl_1_data_34[row][i]);
    }
    Hu3DMotionSet(*obj->mdlId, obj->mtnId[w->motNo]);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    obj->trans.x = lbl_1_data_160[w->idx][0];
    obj->trans.y = lbl_1_data_160[w->idx][1];
    obj->trans.z = lbl_1_data_160[w->idx][2];
    obj->rot.y = lbl_1_data_160[w->idx][3];
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->objFunc = fn_1_654;
}

void fn_1_BDB4(OMOBJ *obj)
{
    lbl_1_bss_80 = 0x3E8;
    WipeCreate(1, 5, 0x3C);
    obj->objFunc = fn_1_889C;
}

// Exact. The light locals (dead) and slotX/used live in nested blocks; that is what gives the original frame layout.
void ObjectSetup(void)
{
    int i;
    int r;
    int k;
    int vx;
    int vy;
    int vh;
    OMOBJ *obj;
    int vw;

    OSReport(lbl_1_data_1F4);
    lbl_1_bss_7C = omInitObjMan(0x258, 0x2000);
    omGameSysInit(lbl_1_bss_7C);
    Hu3DCameraCreate(3);
    for (i = 0; i < 2; i++) {
        vw = 640;
        vh = (vw * 3) / 4;
        vx = (640 - vw) / 2;
        vy = (480 - vh) / 2;
        Hu3DCameraPerspectiveSet((i == 0) ? 1 : 2, 25.0f, 40.0f, 20000.0f, 1.2f);
        Hu3DCameraViewportSet((i == 0) ? 1 : 2, vx, vy, vw, vh, 0.0f, 1.0f);
        Hu3DCameraScissorSet((i == 0) ? 1 : 2, vx, vy, vw, vh);
    }
    for (i = 0; i < 2; i++) {
        CZoomM[i] = 2800.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 390.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = 0.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
    }
    Hu3DLighInit();
    {
    Vec lightPos = { 0.0f, 5000.0f, 0.0f };
    Vec lightDir = { 0.75f, -1.0f, -0.5f };
    GXColor lightColor = { 0, 0, 0, 0 };
    lbl_1_bss_4C.x = -300.0f;
    lbl_1_bss_4C.y = -400.0f;
    lbl_1_bss_4C.z = 3000.0f;
    lbl_1_bss_40.x = 0.0f;
    lbl_1_bss_40.y = 1.0f;
    lbl_1_bss_40.z = 0.0f;
    lbl_1_bss_34.x = -50.0f;
    lbl_1_bss_34.y = 260.0f;
    lbl_1_bss_34.z = -20.0f;
    Hu3DShadowMultiCreate(32.0f, 200.0f, 20000.0f, 3);
    Hu3DShadowMultiPosSet(&lbl_1_bss_4C, &lbl_1_bss_40, &lbl_1_bss_34, -1);
    Hu3DShadowMultiTPLvlSet(0.0f, -1);
    Hu3DShadowMultiColSet(0, 0, 0, -1);
    lbl_1_bss_7A = -1;
    lbl_1_data_FC = -1;
    lbl_1_bss_88 = omAddObjEx(lbl_1_bss_7C, 0x65, 0x41, 0, 1, fn_1_A690);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_8C[i] = omAddObjEx(lbl_1_bss_7C, 0x64, 2, 0xA, 0, fn_1_B930);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xC4, 0x10000000);
        obj->work[0] = i;
    }
    {
    f32 slotX[3];
    int used[3] = { 0, 0, 0 };
    slotX[0] = lbl_1_data_160[1][0];
    slotX[1] = lbl_1_data_160[2][0];
    slotX[2] = lbl_1_data_160[3][0];
    for (i = 0; i < 3; i++) {
        do {
            do {
                r = rand8();
            } while ((r % 4) == 3);
        } while (used[r % 3] == 1);
        r = r % 3;
        used[r] = 1;
        lbl_1_data_160[i + 1][0] = slotX[r];
    }
    }
    }
    lbl_1_bss_9C = omAddObjEx(lbl_1_bss_7C, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_9C->work[0] = 2;
    lbl_1_bss_A0 = omAddObjEx(lbl_1_bss_7C, 0x66, 0, 0, -1, fn_1_BDB4);
    lbl_1_bss_84 = omAddObjEx(lbl_1_bss_7C, 0x67, 1, 0, -1, fn_1_C51C);
}

void fn_1_C51C(OMOBJ *obj)
{
    if (lbl_1_bss_10[0] != 0) {
        WipeCreate(2, 6, 0x3C);
        obj->objFunc = fn_1_C574;
    }
}

void fn_1_C574(OMOBJ *obj)
{
    int i;
    M525Work *w;

    if (WipeCheckEnd() == 0) {
        for (i = 0; i < 4; i++) {
            w = lbl_1_bss_8C[i]->data;
            CharModelKill(w->charNo);
        }
        if (lbl_1_bss_7A >= 0) {
            GameMesKill(lbl_1_bss_7A);
        }
        GameMesClose();
        HuAudAllStop();
        omOvlReturnEx(lbl_1_data_104, 1);
    }
}

float sqrtf(float x)
{
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

double fabs(double x)
{
    return __fabs(x);
}

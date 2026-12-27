#include <humath.h>
#include "REL/m527Dll.h"

#include <math.h>
#include "string.h"
// Needed so sqrtf is inlined into the very large functions below (as in the original).
#pragma inline_max_total_size(200000)

void fn_1_A0(void);
void fn_1_5B4(OMOBJ *obj);
void fn_1_4F98(OMOBJ *obj);
void fn_1_7E5C(HU3DMODEL *model, Mtx *mtx);
void fn_1_87F4(HU3DMODEL *model, Mtx *mtx);
void fn_1_94F4(HU3DMODEL *model, Mtx *mtx);
void fn_1_9FE8(HU3DDRAWOBJ *drawObj, HSFMATERIAL *mat);
void fn_1_A0D0(OMOBJ *obj);
void fn_1_B8C4(OMOBJ *obj);
void fn_1_C408(OMOBJ *obj);
void fn_1_CB68(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_D198(OMOBJ *obj);
void fn_1_D1F0(OMOBJ *obj);

int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

typedef struct {
    HuVecF pos;
    f32 rotY;
} M527Start;

typedef struct {
    s32 count;
    f32 val[3];
    s32 seId;
} M527Evt;

#define M527_EVT_PUSH(k) \
    if (lbl_1_bss_D0[k].count < 3) { \
        lbl_1_bss_D0[k].val[lbl_1_bss_D0[k].count] = 0.0f; \
        lbl_1_bss_D0[k].count += 1; \
    }

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

u32 lbl_1_data_0[20] = {
    0x550015, 0x550015, 0x550015, 0x550015, 0x550015, 0x550016, 0x550016, 0x550016, 0x550016, 0x550016,
    0x550014, 0x550014, 0x550014, 0x550014, 0x550014, 0x550016, 0x550016, 0x550016, 0x550016, 0x550016,
};
s32 lbl_1_data_50[33] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x890000, 0x300000, 0xB40000, 0xEA0000, 0xE30000, 0x140000, 0xDD0000, 0x2A0000, 0xC60000, 0xAD0000, 0, 0, 0,
};
u32 lbl_1_data_D4[13] = {
    0x8C0000, 0x8C0001, 0x8C0002, 0x8C0003, 0x8C0004, 0x8C0008, 0x8C000A, 0x8C0009, 0x8C001A, 0x8C000E, 0x8C0006, 0x8C0031, 0x8C002B,
};
u8 lbl_1_data_108[13] = { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 };
u8 lbl_1_data_115[15] = { 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0 };
s32 lbl_1_data_124[13] = { 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0 };
s32 lbl_1_data_158[2] = { -1, 0x708 };
s32 lbl_1_data_160 = -1;
s32 lbl_1_data_164 = 1;
s32 lbl_1_data_168[2] = { 0, 0 };
u32 lbl_1_data_170[2] = { 0, 0 };
s32 lbl_1_data_178[4] = { 0, 0, 0, 0 };
u32 lbl_1_data_188[2] = { 0x3C, 0x3C };
s32 lbl_1_data_190[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_1A0[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_1B0[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_1C0[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_1D0[2] = { -1, -1 };
struct {
    M527Start start[4];
    f32 unk40;
} lbl_1_data_1D8 = {
    { { { -200.0f, 0.0f, 0.0f }, 170.0f },
      { { 200.0f, 0.0f, 0.0f }, -170.0f },
      { { -200.0f, 0.0f, 0.0f }, 170.0f },
      { { 200.0f, 0.0f, 0.0f }, -170.0f } },
    1.0f,
};

f32 lbl_1_bss_0;
s32 lbl_1_bss_8;
s32 lbl_1_bss_10;
f32 lbl_1_bss_14[25];
s16 lbl_1_bss_78[2];
f32 lbl_1_bss_7C[2];
f32 lbl_1_bss_84[2];
s32 lbl_1_bss_8C[4];
s32 lbl_1_bss_9C;
s32 lbl_1_bss_A0;
s16 lbl_1_bss_A4;
s16 lbl_1_bss_A6;
HUPROCESS *lbl_1_bss_A8;
s32 lbl_1_bss_AC;
OMOBJ *lbl_1_bss_B0;
OMOBJ *lbl_1_bss_B4;
OMOBJ *lbl_1_bss_B8[4];
OMOBJ *lbl_1_bss_C8;
OMOBJ *lbl_1_bss_CC;
M527Evt lbl_1_bss_D0[16];
s32 lbl_1_bss_210;
int _prolog(void) {
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void fn_1_A0(void) {
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    s32 i;

    for (i = 0; i < 2; i++) {
        CenterM[i].y += 20.0 * ((HuPadTrigL[0] - HuPadTrigR[0]) / 128.0);
        CZoomM[i] += 25.0 * (f64)(((HuPadBtn[0] & 0x400) != 0) - ((HuPadBtn[0] & 0x800) != 0));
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

#define M527_TILE(v) ((s32)((350.0f + (v)->trans.x) / 233.33333f) + ((s32)((350.0f + (v)->trans.z) / 233.33333f) * 3))

// NONMATCHING: float register allocation differs (original uses f17-f31, 15 callee-saved; mine uses 14) and some locals spill; too many named float locals vs. original
// NONMATCHING: structdiff shows identical instruction stream apart from two ternary joins; the original copies the
// clamp/ternary results through extra named float locals on the stack (more than the 14 FPR locals), ours keeps them in
// FPRs. Same values and branches; no behavioural difference.
void fn_1_5B4(OMOBJ *obj) {
    s32 partner[4] = { 1, 0, 3, 2 };
    OMOBJ *pobj;
    M527Work *work;
    M527Work *pwork;
    f32 len;
    f32 inX;
    f32 inZ;
    f32 btn[2];
    s16 newState;
    f32 floorY;
    f32 vx;
    f32 vz;
    f32 dxf;
    f32 dzf;
    f64 dyd;
    f32 ytmp;
    f32 dist;
    f32 tm;
    f32 tmInv;
    f32 panX;
    f32 volZ;

    pobj = lbl_1_bss_B8[partner[obj->work[0]]];
    work = obj->data;
    pwork = lbl_1_bss_B8[partner[obj->work[0]]]->data;
    len = 0.0f;
    inX = 0.0f;
    inZ = 0.0f;
    btn[1] = 0.0f;
    btn[0] = 0.0f;
    newState = -1;
    floorY = 0.0f;
    lbl_1_data_124[9] = (work->idx % 2) * 60;
    if (work->state != 3) {
        work->unk40 = work->unk48 = 0.0f;
    }
    work->timer++;
    switch (work->mode) {
        case 0:
            break;
        case 3:
            break;
        case 1:
            if (lbl_1_bss_AC == 0x3E9) {
                newState = 0;
                if (lbl_1_bss_0 >= 40.0f && lbl_1_bss_0 < 85.0f && work->idx < 2) {
                    newState = 8;
                }
            } else if (lbl_1_bss_AC == 0x3EA) {
                f32 step = 2.9833333f;
                f32 sgn;
                sgn = (obj->rot.y < 0.0f) ? -1 : ((obj->rot.y > 0.0f) ? 1 : 0);
                obj->rot.y += -sgn * step;
                obj->rot.y = (sgn != ((obj->rot.y < 0.0f) ? -1 : ((obj->rot.y > 0.0f) ? 1 : 0))) ? 0.0f : obj->rot.y;
                newState = 9;
            } else if (lbl_1_bss_AC == 0x3EB) {
                newState = 0;
                if (lbl_1_bss_0 == 2.0f) {
                    work->state = 9;
                }
            }
            break;
        case 2:
            if (work->padNo != -1) {
                Mtx rotMtx;
                inX = HuPadStkX[work->padNo];
                inZ = HuPadStkY[work->padNo];
                btn[1] = (HuPadBtn[work->padNo] & 0x100) > 0;
                btn[0] = (HuPadBtnDown[work->padNo] & ((work->state == 3) ? 0x140 : 0x100)) > 0;
                {
                    HuVecF stick = { 0.0f, 0.0f, 0.0f };
                    stick.x = inX;
                    stick.z = -inZ;
                    PSMTXRotRad(rotMtx, 'y', 0.017453292f * CRotM[0].y);
                    PSMTXMultVec(rotMtx, &stick, &stick);
                    inX = stick.x;
                    inZ = -stick.z;
                }
            } else {
                s32 map[2][9] = { { 1, 2, 3, 4, 5, 6, 7, 8, 9 }, { 9, 3, 2, 6, 5, 4, 8, 7, 1 } };
                if (lbl_1_data_188[work->idx / 2] == 0x1D
                    || (work->aiState == 2 && work->unk50 != M527_TILE(obj) && work->unk64 == 0)) {
                    struct { s32 base; s32 range; } rnd[4] = { { 0xB4, 0x3C }, { 0x78, 0x3C }, { 0x5A, 0x3C }, { 0x1E, 0x3C } };
                    s32 isOdd;
                    s32 other;
                    work->aiState = 1;
                    work->unk5C = rnd[work->dif].base + rand8() % rnd[work->dif].range;
                    isOdd = (work->idx % 2) == 1;
                    if (work->unk64 > 0 && map[1][work->unk50] == map[0][work->unk50]) {
                        work->unk64 = 0;
                    }
                    work->unk50 = lbl_1_data_178[isOdd + (work->idx & 2)];
                    other = lbl_1_data_178[(isOdd == 0) + (work->idx & 2)];
                    if (pwork->padNo == -1 && work->dif <= 1) {
                        other == M527_TILE(obj);
                    }
                    if (work->dif <= 1) {
                        if (work->unk64 > 0) {
                            if (other == map[work->unk64 > 0][work->unk50] - 1) {
                                work->unk64 = 0;
                            } else if (M527_TILE(pobj) == map[work->unk64 > 0][work->unk50] - 1) {
                                work->unk64 = 0;
                            }
                        }
                    }
                }
                if (work->aiState == 3) {
                    if (work->unk5C == 0) {
                        f32 dx = work->unk54 - obj->trans.x;
                        f32 dz = work->unk58 - obj->trans.z;
                        inX = dx / 0.25;
                        inZ = -dz / 0.25;
                        if (dx * dx + dz * dz < 900.0f) {
                            work->aiState = 0;
                            work->unk5C = 0;
                        } else if (work->unk60 > 0x78) {
                            work->aiState = 0;
                            work->unk5C = 0;
                        }
                    } else {
                        work->unk5C--;
                    }
                } else if (work->aiState == 1) {
                    if (work->unk5C == 0) {
                        f32 dx = work->unk54 - obj->trans.x;
                        f32 dz = work->unk58 - obj->trans.z;
                        inX = dx / 0.25;
                        inZ = -dz / 0.25;
                        if (dx * dx + dz * dz < 2704.0f) {
                            work->aiState = 2;
                            work->unk5C = 0;
                        } else if (work->unk60 > work->idx * 5 + 0x78) {
                            work->unk60 = 0;
                            work->unk64 = 0;
                            work->unk50 = (work->unk50 == lbl_1_data_178[(work->idx & 2) + ((work->idx % 2) == 1)])
                                ? lbl_1_data_178[(work->idx & 2) + ((work->idx % 2) == 0)]
                                : lbl_1_data_178[(work->idx & 2) + ((work->idx % 2) == 1)];
                            work->unk54 = (700.0f * (f32)((map[work->unk64 > 0][work->unk50] - 1) % 3 - 1)) / 3.0f;
                            work->unk58 = (700.0f * (f32)((map[work->unk64 > 0][work->unk50] - 1) / 3 - 1)) / 3.0f;
                        }
                    } else {
                        work->unk5C--;
                        if (work->unk5C == 0) {
                            if (pwork->padNo != -1 && work->unk50 == M527_TILE(lbl_1_bss_B8[work->idx ^ 1])) {
                                work->unk50 = (work->unk50 == lbl_1_data_178[work->idx & 2])
                                    ? lbl_1_data_178[(work->idx & 2) + 1]
                                    : lbl_1_data_178[work->idx & 2];
                            }
                            if (work->dif <= 1 && work->unk64 > 0
                                && M527_TILE(pobj) == map[work->unk64 > 0][work->unk50] - 1) {
                                work->unk64 = 0;
                            }
                            work->unk54 = (700.0f * (f32)((map[work->unk64 > 0][work->unk50] - 1) % 3 - 1)) / 3.0f;
                            work->unk58 = (700.0f * (f32)((map[work->unk64 > 0][work->unk50] - 1) / 3 - 1)) / 3.0f;
                        }
                    }
                } else if (work->aiState == 2) {
                    switch (work->unk5C % 75) {
                        case 1:
                            if (pwork->padNo == -1 || work->dif <= 1 || pwork->state == 3 || pwork->state == 5
                                || (work->aiState == 2 && work->unk5C == 0)) {
                                work->unk5C++;
                                if (pwork->state == 5) {
                                    btn[1] = btn[0] = 1.0f;
                                    work->unk5C = 0xF;
                                }
                            }
                            break;
                        case 8:
                            btn[1] = btn[0] = 1.0f;
                            work->unk5C++;
                            break;
                        case 0x11:
                            btn[1] = 0.0f;
                            work->unk5C++;
                            break;
                        case 0x12:
                            btn[1] = btn[0] = 1.0f;
                            work->unk5C++;
                            break;
                        case 0x36:
                            if (work->unk64 == 1
                                || ((pwork->state == 0 || work->unk5C > 0xC8)
                                    && work->unk50 == M527_TILE(lbl_1_bss_B8[work->idx ^ 1]))) {
                                s32 odd = (work->idx % 2) == 1;
                                s32 tgt;
                                work->unk50 = lbl_1_data_178[odd + (work->idx & 2)];
                                tgt = lbl_1_data_178[(odd == 0) + (work->idx & 2)];
                                work->aiState = 1;
                                work->unk5C = ((work->unk64 != 0) ? 0x3C : 0) + 0x14;
                                work->unk64 += (work->unk64 > 0) ? -1 : 0;
                            } else {
                                work->unk5C++;
                            }
                            break;
                        case 0x37:
                            if (work->padNo == -1 && pwork->padNo == -1) {
                                if (work->idx % 2 == 1) {
                                    work->unk5C += 0xE;
                                }
                            }
                        default:
                            btn[1] = (work->unk5C % 75) < 0xD;
                            work->unk5C++;
                            break;
                    }
                }
                {
                    HuVecF aiVec = { 0.0f, 0.0f, 0.0f };
                    Mtx aiMtx;
                    aiVec.x = inX;
                    aiVec.z = -inZ;
                    PSMTXRotRad(aiMtx, 'y', 0.01745329238474369 * (45.0 * sin(3.141592653589793 * (f64)(((work->unk60 * 3) % 360) + ((rand8() % 2) * 2 - 1)) / 180.0)));
                    PSMTXMultVec(aiMtx, &aiVec, &aiVec);
                    inX = aiVec.x;
                    inZ = -aiVec.z;
                }
            }
            break;
        case 4:
            if (lbl_1_bss_AC == 0x3ED) {
                if (lbl_1_data_158[0] == 1 - work->idx / 2 && work->state == 8) {
                    if (lbl_1_bss_0 >= 95.0f) {
                        floorY = obj->trans.y = -20.0f * (lbl_1_bss_0 - 95.0f);
                        Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                        if (lbl_1_bss_0 == 95.0f) {
                            CharFXPlay(work->charNo, 0x1F9);
                        }
                        if (lbl_1_bss_0 == 95.0f) {
                            if (work->idx % 2 == 0) {
                                M527_EVT_PUSH(work->idx / 2 + 0xD)
                            }
                        }
                    }
                }
            }
            if (lbl_1_bss_AC == 0x3ED) {
                if (lbl_1_data_158[0] == 1 - work->idx / 2) {
                    if (lbl_1_bss_0 >= 120.0f) {
                        Hu3DModelAttrSet(obj->mdlId[0], 1);
                    }
                }
            }
            if (lbl_1_bss_AC >= 0x3EE) {
                if (lbl_1_data_158[0] == 1 - work->idx / 2) {
                    newState = 0xC;
                    Hu3DMotionSpeedSet(obj->mdlId[0], 0.8f);
                    Hu3DModelLayerSet(obj->mdlId[0], 3);
                    Hu3DLLightPosSet(obj->mdlId[0], work->lightId, 0.0f, -500.0f, 500.0f, 0.0f, 1.0f, -1.0f);
                    Hu3DLLightColorSet(obj->mdlId[0], work->lightId, 0x80, 0x80, 0x80, 0xFF);
                    obj->trans.x = obj->trans.x - 0.75 * ((obj->trans.x > 0.0f ? 1 : -1) * 2);
                    obj->trans.z = obj->trans.z - 3.0;
                    obj->rot.x = obj->rot.x + 1.875;
                    if (lbl_1_bss_AC == 0x3EE && lbl_1_bss_0 <= 10.0f) {
                        Hu3DModelAttrSet(obj->mdlId[0], 1);
                    } else {
                        Hu3DModelAttrReset(obj->mdlId[0], 1);
                    }
                }
            }
            break;
        case 5:
            obj->rot.y = obj->rot.y * 0.3;
            if (lbl_1_bss_AC == 0x3EE && work->state == 0) {
                work->unk1C = (lbl_1_data_158[0] == work->idx / 2) ? 0xA : 0xB;
            }
            break;
    }
    if (lbl_1_bss_AC == 0x3ED) {
        if (lbl_1_data_158[0] == 1 - work->idx / 2) {
            if (lbl_1_bss_0 >= 50.0f && lbl_1_bss_0 <= 70.0f) {
                f32 col;
                col = (lbl_1_bss_0 < 50.0f) ? 0.0f : ((lbl_1_bss_0 > 70.0f) ? 1.0f : (lbl_1_bss_0 - 50.0f) / 20.0f);
                col = 1.0f - ((1.0f - col) * (1.0f - col));
                col = 0.3 + 0.7 * (1.0f - col);
                Hu3DLLightColorSet(obj->mdlId[0], work->lightId, (s32)((2.0f * (32.0f * col)) / 3.0f),
                    (s32)((2.0f * (255.0f * col)) / 3.0f), (s32)((2.0f * (200.0f * col)) / 3.0f), 0xFF);
            }
        }
    }
    if (work->mode >= 2) {
        {
            switch (work->state) {
                case 7:
                    if (Hu3DData[obj->mdlId[0]].motIdShift == -1 && CharMotionEndCheck(work->charNo) != 0) {
                        newState = 0;
                    }
                    break;
                case 4:
                    if (CharMotionEndCheck(work->charNo) != 0) {
                        newState = 0;
                    }
                case 0:
                case 1:
                case 2:
                    vx = 0.25 * inX;
                    vz = 0.25 * -inZ;
                    len = sqrtf(vx * vx + vz * vz);
                    if (len >= 0.5f) {
                        if (len < 10.0f) {
                            work->unk40 = vx;
                            work->unk48 = work->unk48 + vz;
                        } else {
                            vx = vx / len;
                            vz = vz / len;
                            len = 10.0f;
                            if (work->state != 3) {
                                work->unk40 = vx * len;
                                work->unk48 = vz * len;
                            } else {
                                work->unk40 = 0.875 * work->unk40 + 0.125 * (vx * len);
                                work->unk48 = 0.875 * work->unk48 + 0.125 * (vz * len);
                            }
                        }
                        work->unk3C = len;
                        obj->rot.y = 180.0 * (atan2(work->unk40, work->unk48) / 3.141592653589793);
                        if (work->unk3C >= 8.0f) {
                            newState = 2;
                        } else {
                            newState = 1;
                        }
                    } else if (work->state != 7 && work->state != 4 && work->state != 8) {
                        newState = 0;
                    }
                    work->unk44 = 0.0f;
                    if (lbl_1_bss_AC == 0x3ED && lbl_1_data_158[0] == 1 - work->idx / 2 && lbl_1_bss_0 == 70.0f) {
                        newState = 8;
                        work->mode = 4;
                    } else if (floorY != 0.0f && obj->trans.y > floorY) {
                        work->unk24 = 0;
                        work->unk20 = 1;
                        work->unk44 = 0.0f;
                        newState = 3;
                    } else if (btn[0] != 0.0f) {
                        work->unk24 = 0;
                        work->unk20 = 1;
                        work->unk44 = 26.766666f;
                        newState = 3;
                    }
                    break;
                case 3:
                    vx = 0.25 * inX;
                    vz = 0.25 * -inZ;
                    len = sqrtf(vx * vx + vz * vz);
                    if (len >= 0.5f) {
                        if (len < 10.0f) {
                            work->unk40 = vx;
                            work->unk48 = vz;
                        } else {
                            vx = vx / len;
                            vz = vz / len;
                            len = 10.0f;
                            if (work->state != 3) {
                                work->unk40 = vx * len;
                                work->unk48 = vz * len;
                            } else {
                                work->unk40 = 0.875 * work->unk40 + 0.125 * (vx * len);
                                work->unk48 = 0.875 * work->unk48 + 0.125 * (vz * len);
                            }
                        }
                        work->unk3C = len;
                        obj->rot.y = 180.0 * (atan2(work->unk40, work->unk48) / 3.141592653589793);
                    } else {
                        0.875 * work->unk40;
                        0.875 * work->unk48;
                    }
                    if (work->unk20 != 0) {
                        if (btn[1] != 0.0f) {
                            if (++work->unk20 > 4) {
                                work->unk20 = 0;
                            } else {
                                work->unk44 = work->unk44 + 4.866667f;
                            }
                        } else {
                            work->unk20 = 0;
                        }
                    }
                    work->unk44 = work->unk44 + -2.4333334f;
                    if (work->unk24 != 0) {
                        work->unk44 = 0.0f;
                        work->unk24 = 1;
                        newState = 4;
                    } else if (btn[0] != 0.0f) {
                        work->unk44 = 0.0f;
                        work->unk28 = 0;
                        newState = 5;
                        work->unk2C = 0;
                    }
                    break;
                case 5:
                    if (Hu3DData[obj->mdlId[0]].motIdShift == -1 && CharMotionEndCheck(work->charNo) != 0) {
                        f64 fac;
                        if (work->unk2C == 6) {
                            fac = 0.5;
                        } else {
                            fac = (work->unk2C >= 6) ? 1 : 0;
                        }
                        work->unk44 = -26.766666412353516 * fac;
                        work->unk2C = work->unk2C + 1;
                    } else {
                        work->unk44 = 0.0f;
                    }
                    if (work->unk44 <= 0.0f) {
                        if (obj->trans.y <= floorY) {
                            newState = 6;
                            work->unk28 = 1;
                            obj->trans.y = floorY;
                            work->unk44 = 0.0f;
                            if (work->padNo != -1) {
                                omVibrate(work->playerNo, 0xC, 6, 6);
                            }
                            if (work->mode == 2 && lbl_1_bss_AC == 0x3EC) {
                                s32 inGrid;
                                lbl_1_data_1A0[work->idx] = (obj->trans.x < -116.666664f) ? 0 : ((obj->trans.x < 116.666664f) ? 1 : 2);
                                lbl_1_data_1A0[work->idx] += ((obj->trans.z < -116.666664f) ? 0 : ((obj->trans.z < 116.666664f) ? 1 : 2)) * 3;
                                inGrid = 1;
                                if (lbl_1_data_1A0[work->idx] != lbl_1_data_178[work->idx & 2]
                                    && lbl_1_data_1A0[work->idx] != lbl_1_data_178[(work->idx & 2) + 1]) {
                                    inGrid = 0;
                                }
                                lbl_1_data_1C0[work->idx] = inGrid ? 1 : -1;
                                lbl_1_data_1B0[work->idx] = (lbl_1_data_1C0[work->idx] == 1) ? 0x1E : 0x14;
                                if (lbl_1_data_1C0[work->idx] == 1) {
                                    M527_EVT_PUSH(work->idx / 2 + 5)
                                }
                                if (lbl_1_data_1C0[work->idx] == -1) {
                                    M527_EVT_PUSH(work->idx / 2 + 0xB)
                                }
                            }
                        }
                    }
                    break;
                case 6:
                    newState = 6;
                    if (Hu3DData[obj->mdlId[0]].motIdShift == -1 && CharMotionEndCheck(work->charNo) != 0) {
                        work->unk44 = floorY;
                        work->unk28 = 0;
                        newState = 7;
                    }
                    break;
                case 10:
                case 11:
                    obj->rot.y = 2.4f + 0.8f * obj->rot.y;
                    break;
            }
        }
    }
    obj->trans.x += work->unk40;
    if (work->unk24 == 0) {
        obj->trans.y += work->unk44;
    }
    obj->trans.z += work->unk48;
    dxf = lbl_1_bss_B8[partner[work->idx]]->trans.x - obj->trans.x;
    dzf = lbl_1_bss_B8[partner[work->idx]]->trans.z - obj->trans.z;
    dyd = lbl_1_bss_B8[partner[work->idx]]->trans.y - obj->trans.y;
    ytmp = fabs(dyd);
    if (ytmp > 160.0f) {
        ytmp = 0.0f;
    } else {
        ytmp = (ytmp > 110.0f) ? 50.0f * (1.0f - ((ytmp - 110.0f) / 50.0f)) : 50.0f;
    }
    if (ytmp != 0.0f) {
        if (dxf == 0.0f && dzf == 0.0f) {
            dzf = -1.0f;
        }
        dist = sqrtf(dxf * dxf + dzf * dzf);
        if (dist < 50.0f + ytmp) {
            dxf = dxf * ((50.0f + ytmp) / dist);
            dzf = dzf * ((50.0f + ytmp) / dist);
            obj->trans.x = lbl_1_bss_B8[partner[work->idx]]->trans.x - dxf;
            obj->trans.z = lbl_1_bss_B8[partner[work->idx]]->trans.z - dzf;
            work->unk60++;
        } else {
            work->unk60 = 0;
        }
    } else {
        work->unk60 = 0;
    }
    if (work->mode != 4) {
        obj->trans.x = (obj->trans.x < -300.0f) ? -300.0f : ((obj->trans.x > 300.0f) ? 300.0f : obj->trans.x);
        obj->trans.z = (obj->trans.z < -300.0f) ? -300.0f : ((obj->trans.z > 300.0f) ? 300.0f : obj->trans.z);
        if (obj->trans.x == lbl_1_bss_B8[work->idx ^ 1]->trans.x && obj->trans.y == lbl_1_bss_B8[work->idx ^ 1]->trans.y
            && obj->trans.z == lbl_1_bss_B8[work->idx ^ 1]->trans.z) {
            f32 d2 = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
            obj->trans.x -= 2.0f * (50.0f * (obj->trans.x / d2));
            obj->trans.z -= 2.0f * (50.0f * (obj->trans.x / d2)); // ORIGINAL BUG?: uses trans.x again
        }
    }
    if (obj->trans.y < floorY) {
        obj->trans.y = floorY;
        work->unk24 = 1;
    }
    if (work->unk1C >= 0) {
        newState = work->unk1C;
    }
    if (newState >= 0 && newState != work->state) {
        s32 ns = newState;
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[ns], (f32)lbl_1_data_124[ns], (f32)lbl_1_data_115[ns],
            (lbl_1_data_108[ns] != 0) ? 0 : 0x40000001);
        work->state = ns;
    }
    lbl_1_data_1B0[work->idx] -= lbl_1_data_1B0[work->idx] > 0;
    if (lbl_1_bss_AC >= 0x3EC) {
        if (work->idx % 2 == 1) {
            s32 team = work->idx / 2;
            s32 a = team * 2;
            s32 b = a + 1;
            s32 prev = lbl_1_data_188[team];
            s32 k;
            s32 f1, f2, f3, f4;
            if (lbl_1_data_188[team] == 0x1E && lbl_1_bss_AC == 0x3ED && lbl_1_bss_0 == 30.0f) {
                lbl_1_data_188[team] = 0x1F;
                Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[a] + 2], Hu3DMotionMaxTimeGet(obj->mdlId[lbl_1_data_178[a] + 2]));
                Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[b] + 2], Hu3DMotionMaxTimeGet(obj->mdlId[lbl_1_data_178[b] + 2]));
            }
            lbl_1_data_170[team] += lbl_1_data_170[team] < -1U;
            f3 = 0;
            f2 = 0;
            f1 = 0;
            if (lbl_1_data_188[team] != 0x1E && lbl_1_data_188[team] < -1U) {
                f1 = 1;
            }
            if (f1 != 0) {
                f4 = 0;
                if (lbl_1_data_188[team] == 0x3B && lbl_1_data_158[0] != -1) {
                    f4 = 1;
                }
                if (f4 == 0) {
                    f2 = 1;
                }
            }
            if (f2 != 0) {
                s32 f5 = 1;
                if (lbl_1_data_188[team] == 0x1F) {
                    f32 limit = Hu3DMotionMaxTimeGet(obj->mdlId[lbl_1_data_178[work->idx] + 2]) - 1.0f;
                    if (!(Hu3DMotionTimeGet(obj->mdlId[lbl_1_data_178[work->idx] + 2]) >= limit)) {
                        f5 = 0;
                    }
                }
                if (f5 != 0) {
                    f3 = 1;
                }
            }
            lbl_1_data_188[team] += f3;
            if (lbl_1_data_188[team] >= 0x3C) {
                s32 oldA = lbl_1_data_178[a];
                s32 oldB = lbl_1_data_178[b];
                Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[a] + 2], 0.0f);
                Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[b] + 2], 0.0f);
                lbl_1_data_188[team] = 0;
                do {
                    lbl_1_data_178[b] = lbl_1_data_178[a] = rand8() % 9;
                    while (lbl_1_data_178[a] == lbl_1_data_178[b]) {
                        lbl_1_data_178[b] = rand8() % 9;
                    }
                } while (oldA == lbl_1_data_178[a] || oldB == lbl_1_data_178[b]);
                lbl_1_data_190[b] = lbl_1_data_190[a] = (rand8() % 3) - 1;
                while (lbl_1_data_190[a] == lbl_1_data_190[b]) {
                    lbl_1_data_190[b] = (rand8() % 3) - 1;
                }
            }
            for (k = 0; k < 2; k++) {
                if (Hu3DMotionTimeGet(obj->mdlId[lbl_1_data_178[work->idx - k] + 2]) >= 58.0f && lbl_1_data_188[team] == 0x1E) {
                    Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[work->idx - k] + 2], 0.0f);
                }
            }
            if (lbl_1_data_158[0] == -1 && lbl_1_data_1B0[a] != 0 && lbl_1_data_1B0[b] != 0 && lbl_1_data_188[team] == 0x1E
                && lbl_1_data_188[team] == 0x1E && lbl_1_data_1B0[a] > 0 && lbl_1_data_1C0[a] == 1 && lbl_1_data_1B0[b] > 0
                && lbl_1_data_1C0[b] == 1 && lbl_1_data_1A0[a] != lbl_1_data_1A0[b]) {
                s32 r1;
                s32 r2;
                lbl_1_data_188[team] = 0x1F;
                lbl_1_data_168[team] += 1;
                if (lbl_1_data_168[team] == 5) {
                    lbl_1_data_158[0] = team;
                }
                work->unk38 = 0x1E;
                work->aiState = 0;
                pwork->aiState = 0;
                if (work->dif == 0) {
                    r1 = (rand8() % 10) < 5;
                } else {
                    r1 = (work->dif == 1) ? ((rand8() % 10) < 3) : 0;
                }
                work->unk64 = r1;
                if (pwork->dif == 0) {
                    r2 = (rand8() % 10) < 5;
                } else {
                    r2 = (pwork->dif == 1) ? ((rand8() % 10) < 3) : 0;
                }
                pwork->unk64 = r2;
                if (work->padNo == -1 && pwork->padNo != -1) {
                    work->aiState = 3;
                    work->unk5C = 0x3C;
                    work->unk54 = 116.666664f * ((obj->trans.x < 0.0f) ? -1 : 1);
                    work->unk58 = 116.666664f * ((obj->trans.z < 0.0f) ? -1 : 1);
                }
                if (pwork->padNo == -1 && work->padNo != -1) {
                    pwork->aiState = 3;
                    pwork->unk5C = 0x3C;
                    pwork->unk54 = 116.666664f * ((pobj->trans.x < 0.0f) ? -1 : 1);
                    pwork->unk58 = 116.666664f * ((pobj->trans.z < 0.0f) ? -1 : 1);
                }
                Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[a] + 2], 60.0f);
                Hu3DMotionTimeSet(obj->mdlId[lbl_1_data_178[b] + 2], 60.0f);
                M527_EVT_PUSH(team + 7)
            }
            if (prev == 0 && lbl_1_data_188[team] == 1) {
                M527_EVT_PUSH(team + 1)
            }
            if (prev == 0x1F && lbl_1_data_188[team] == 0x1F) {
                f32 lim2 = Hu3DMotionMaxTimeGet(obj->mdlId[lbl_1_data_178[work->idx] + 2]) - 85.0f;
                if (Hu3DMotionTimeGet(obj->mdlId[lbl_1_data_178[work->idx] + 2]) == lim2) {
                    M527_EVT_PUSH(team + 9)
                }
            }
            if (prev == 0x20 && lbl_1_data_188[team] == 0x21) {
                M527_EVT_PUSH(team + 3)
            }
            for (k = 0; k < 9; k++) {
                Hu3DModelAttrSet(obj->mdlId[k + 2], 1);
            }
            if (lbl_1_data_188[team] <= 0x1E) {
                tm = (f32)lbl_1_data_188[team] / 30.0f;
            } else {
                tm = (lbl_1_data_188[team] <= 0x21) ? 1.0f : 1.0f - ((f32)(lbl_1_data_188[team] - 0x21) / 27.0f);
            }
            tmInv = 1.0f - tm;
            for (k = 0; k < 2; k++) {
                f64 mul;
                if (lbl_1_bss_AC <= 0x3ED) {
                    Hu3DModelAttrReset(obj->mdlId[lbl_1_data_178[a + k] + 2], 1);
                }
                mul = (lbl_1_data_190[a + k] == 0) ? 1.7 : 1.0;
                Hu3DModelPosSet(obj->mdlId[lbl_1_data_178[a + k] + 2],
                    (f64)(k * 2 - 1) * (222.0 + ((f64)tmInv * ((f64)tmInv * (500.0 * mul)))),
                    340.0f + (tmInv * (tmInv * (f32)(lbl_1_data_190[a + k] * 0x1F4))),
                    -850.0f - (100.0f * (1.0f - (tm * tm))));
            }
            if (work->unk38 > 0 && lbl_1_data_168[team] <= 5) {
                f32 u = 1.0 - (f64)(work->unk38 - 1) / 30.0;
                s32 spr = lbl_1_data_168[team] + team * 10 + 4;
                f32 v = 0.5 * u + 0.5 * (1.0f - ((1.0f - u) * (1.0f - u)));
                f32 q;
                f32 w;
                f64 w64;
                if (v < 0.75) {
                    w64 = v / 0.75;
                } else {
                    w64 = 1.0;
                }
                w = w64;
                q = 1.0f - ((1.0f - v) * (1.0f - v));
                w = 1.0f - ((1.0f - w) * (1.0f - w));
                if (work->unk38 == 0x1E) {
                    espDispOn((s16)lbl_1_data_50[spr]);
                    espDispOff((s16)lbl_1_data_50[(lbl_1_data_168[team] + team * 10) - 1]);
                }
                espTPLvlSet((s16)lbl_1_data_50[spr], w);
                espScaleSet((s16)lbl_1_data_50[spr], 4.0f - (3.0f * q), 4.0f - (3.0f * q));
                work->unk38--;
            }
        }
    }
    if (lbl_1_bss_AC == 0x3ED) {
        if (lbl_1_data_158[0] == 1 - work->idx / 2) {
            if (lbl_1_bss_0 <= 20.0f) {
                s32 fr = (s32)lbl_1_bss_0;
                if (fr % 2 == 0) {
                    Hu3DModelAttrSet(obj->mdlId[1], 1);
                } else {
                    Hu3DModelAttrReset(obj->mdlId[1], 1);
                }
            }
        }
    }
    Hu3DModelPosSet(obj->mdlId[1], obj->trans.x, 0.0f, obj->trans.z);
    panX = obj->trans.x / 350.0f;
    volZ = obj->trans.z / 350.0f;
    panX = (panX < -1.0f) ? -1.0f : ((panX > 1.0f) ? 1.0f : panX);
    volZ = (volZ < -1.0f) ? -1.0f : ((volZ > 1.0f) ? 1.0f : volZ);
    if (lbl_1_bss_AC > 0x3EA && lbl_1_bss_AC != 0x3EE) {
        panX = 0.5 * panX + 0.5 * ((work->idx < 2) ? -1 : 1);
    }
    CharModelVoicePanSet((s16)work->charNo, (s16)(64.0f + (16.0f * panX)));
    CharModelVoiceVolSet((s16)work->charNo, (s16)(127.0f + (15.0f * ((0.5f * volZ) - 0.5f))));
}

s32 lbl_1_data_24C = 0x8A;

// NONMATCHING: float register allocation / stack spill differences (same cause as fn_1_5B4)
void fn_1_4F98(OMOBJ *obj) {
    M527Work *works[4];
    s32 i;
    s32 j;
    s32 k;
    s32 c;
    f32 t;
    f32 cs;
    f32 sn;
    f32 pz;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_B8[i]->data;
    }
    if (lbl_1_bss_AC == 0x3E9) {
        t = lbl_1_bss_0 / 115.0f;
        t = (t > 1.0f) ? 1.0 : ((t >= 0.75) ? 0.66 + (0.34 * (((f64)t - 0.75) / 0.25)) : 0.66 * ((f64)t / 0.75));
        if (lbl_1_bss_0 <= 5.0f) {
            Hu3DMotionTimeSet(obj->mdlId[5], 0.0f);
        }
        Hu3DModelPosSet(obj->mdlId[5], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[5], 1.0f, 1.0f, 1.0f);
        Hu3DModelRotSet(obj->mdlId[5], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(obj->mdlId[5], 1);
        for (i = 0; i < 4; i++) {
            s32 lm[4] = { 1, 4, 2, 3 };
            cs = cos((3.141592653589793 * (148.5 * t)) / 180.0);
            sn = -sin((3.141592653589793 * (148.5 * t)) / 180.0);
            pz = -500.0 * cos((3.141592653589793 * (148.5 * t)) / 180.0);
            Hu3DLLightPosSet(obj->mdlId[lm[i]], lbl_1_bss_8C[i], 0.0f, -500.0 * -sin((3.141592653589793 * (148.5 * t)) / 180.0), pz,
                0.0f, sn, cs);
        }
    } else {
        Hu3DModelAttrSet(obj->mdlId[5], 1);
    }
    if (lbl_1_bss_AC == 0x3EA) {
        f32 prog;
        f32 ratio;
        f32 vpA;
        f32 vpB;
        f32 vpC;
        f32 half;
        f32 xl;
        f32 xr;
        f32 yl;
        f32 yr;
        prog = (lbl_1_bss_0 > 60.0f) ? 1.0f : lbl_1_bss_0 / 60.0f;
        ratio = sin((3.141592653589793 * (f64)(120.0f * prog)) / 180.0) / sin(2.0943951023931953);
        vpA = 320.0f - (160.0f * prog);
        vpB = 320.0f + (160.0f * prog);
        half = 320.0f - (160.0f * prog);
        xl = vpA - half;
        xr = vpA + half;
        yl = vpB - half;
        yr = vpB + half;
        Hu3DCameraPerspectiveSet(1, 40.0f, 20.0f, 10000.0f, (576.0f * ((2.0f * half) / 640.0f)) / 480.0f);
        Hu3DCameraViewportSet(1, xl, 0.0f, xr - xl, 480.0f, 0.0f, 1.0f);
        Hu3DCameraPerspectiveSet(2, 40.0f, 20.0f, 10000.0f, (576.0f * ((2.0f * half) / 640.0f)) / 480.0f);
        Hu3DCameraViewportSet(2, yl, 0.0f, yr - yl, 480.0f, 0.0f, 1.0f);
        yl = (xr > yl) ? xr : yl;
        xl = (xl < 0.0f) ? 0.0f : xl;
        yl = (yl < 0.0f) ? 0.0f : yl;
        xr = (xr > 640.0f) ? 640.0f : xr;
        Hu3DCameraScissorSet(1, xl, 0, xr - xl - 2.0f, 0x1E0);
        yr = (yr > 640.0f) ? 640.0f : yr;
        Hu3DCameraScissorSet(2, 2.0f + yl, 0, yr - yl - 2.0f, 0x1E0);
    }
    if (lbl_1_bss_AC == 0x3EB && lbl_1_bss_0 == 10.0f) {
        Hu3DMotionSet(obj->mdlId[5], obj->mtnId[0]);
        Hu3DModelAttrSet(obj->mdlId[5], 0x40000001);
    }
    if (lbl_1_bss_AC == 0x3ED && lbl_1_data_158[0] != 4 && lbl_1_bss_0 == 50.0f) {
        s32 swap;
        s32 pick;
        swap = (lbl_1_bss_B8[(1 - lbl_1_data_158[0]) * 2]->trans.z < lbl_1_bss_B8[((1 - lbl_1_data_158[0]) * 2) + 1]->trans.z) ? 0 : 1;
        for (i = 0; i < 2; i++) {
            pick = (swap == 0) ? i : 1 - i;
            lbl_1_bss_84[i] = lbl_1_bss_B8[((1 - lbl_1_data_158[0]) * 2) + pick]->trans.x;
            lbl_1_bss_7C[i] = lbl_1_bss_B8[((1 - lbl_1_data_158[0]) * 2) + ((swap == 0) ? i : 1 - i)]->trans.z;
            lbl_1_bss_84[i] = (lbl_1_bss_84[i] < -270.0f) ? -270.0f : ((lbl_1_bss_84[i] > 270.0f) ? 270.0f : lbl_1_bss_84[i]);
            lbl_1_bss_7C[i] = (lbl_1_bss_7C[i] < -270.0f) ? -270.0f : ((lbl_1_bss_7C[i] > 270.0f) ? 270.0f : lbl_1_bss_7C[i]);
        }
    }
    if (lbl_1_bss_AC == 0x3ED && lbl_1_data_158[0] != 4) {
        f32 scl;
        f32 amt;
        scl = 1.0f;
        amt = (lbl_1_bss_0 < 50.0f) ? 0.0f : ((lbl_1_bss_0 > 70.0f) ? 1.0f : (lbl_1_bss_0 - 50.0f) / 20.0f);
        scl *= 1.0f - ((1.0f - amt) * (1.0f - amt));
        for (i = 0; i < 2; i++) {
            f32 px = lbl_1_bss_84[i];
            f32 pzz = lbl_1_bss_7C[i];
            Hu3DModelPosSet(obj->mdlId[i + 0xA], px, 0.0f, pzz);
            Hu3DModelScaleSet(obj->mdlId[i + 0xA], 2.07 * scl, 1.0f, 2.07 * scl);
            Hu3DModelAttrReset(obj->mdlId[i + 0xA], 1);
            Hu3DModelCameraSet(obj->mdlId[i + 0xA], (lbl_1_data_158[0] == 1) ? 1 : 2);
            Hu3DModelCameraSet(obj->mdlId[i + 0xE], (lbl_1_data_158[0] == 1) ? 1 : 2);
            Hu3DModelAttrReset(obj->mdlId[i + 0xE], 1);
        }
    }
    if (lbl_1_bss_AC == 0x3ED && lbl_1_data_158[0] != 4) {
        f32 prog2;
        f32 inv;
        f32 xl2;
        f32 xr2;
        f32 yl2;
        f32 yr2;
        f32 half2;
        f32 vp1;
        f32 vp2;
        prog2 = (lbl_1_bss_0 < 110.0f) ? 0.0f : ((lbl_1_bss_0 > 170.0f) ? 1.0f : (lbl_1_bss_0 - 110.0f) / 60.0f);
        inv = 1.0f - prog2;
        vp1 = 320.0f - (160.0f * inv);
        vp2 = 320.0f + (160.0f * inv);
        half2 = 320.0f - (160.0f * inv);
        xl2 = vp1 - half2;
        xr2 = vp1 + half2;
        yl2 = vp2 - half2;
        yr2 = vp2 + half2;
        Hu3DCameraPerspectiveSet(1, 40.0f, 20.0f, 10000.0f, (576.0f * ((2.0f * half2) / 640.0f)) / 480.0f);
        Hu3DCameraViewportSet(1, xl2, 0.0f, xr2 - xl2, 480.0f, 0.0f, 1.0f);
        Hu3DCameraPerspectiveSet(2, 40.0f, 20.0f, 10000.0f, (576.0f * ((2.0f * half2) / 640.0f)) / 480.0f);
        Hu3DCameraViewportSet(2, yl2, 0.0f, yr2 - yl2, 480.0f, 0.0f, 1.0f);
        if (lbl_1_data_158[0] == 0) {
            yl2 = (xr2 > yl2) ? xr2 : yl2;
        } else {
            xr2 = (xr2 > yl2) ? yl2 : xr2;
        }
        xl2 = (xl2 < 0.0f) ? 0.0f : xl2;
        yl2 = (yl2 < 0.0f) ? 0.0f : yl2;
        xr2 = (xr2 > 640.0f) ? 640.0f : xr2;
        Hu3DCameraScissorSet(1, xl2, 0, xr2 - xl2 - 2.0f, 0x1E0);
        yr2 = (yr2 > 640.0f) ? 640.0f : yr2;
        Hu3DCameraScissorSet(2, 2.0f + yl2, 0, yr2 - yl2 - 2.0f, 0x1E0);
    }
    if (lbl_1_bss_AC >= 0x3EE && lbl_1_data_158[0] != 4) {
        f32 sc = 1.25f;
        f32 u;
        f32 yy;
        u = (lbl_1_bss_0 > 60.0f) ? 0.0f : 1.0f - (lbl_1_bss_0 / 60.0f);
        yy = u;
        yy = 270.0f - (500.0f * (u * yy));
        if (lbl_1_bss_B4->mdlId[5] == lbl_1_data_1D0[lbl_1_data_158[0]]) {
            lbl_1_data_24C += 1;
            lbl_1_data_24C -= (lbl_1_data_24C > 0x10C) ? 0xE : 0;
            Hu3DMotionTimeSet(lbl_1_data_1D0[lbl_1_data_158[0]], lbl_1_data_24C);
            if (lbl_1_bss_AC == 0x3EE && lbl_1_bss_0 == 70.0f) {
                M527_EVT_PUSH(0xF)
            }
        } else {
            lbl_1_data_24C += 1;
            lbl_1_data_24C -= ((lbl_1_data_24C - 0x8A) >= 0x8C) ? 0x30 : 0;
            Hu3DMotionTimeSet(lbl_1_data_1D0[lbl_1_data_158[0]], lbl_1_data_24C - 0x8A);
        }
        Hu3DModelPosSet(lbl_1_data_1D0[lbl_1_data_158[0]], 0.0f, yy, -1000.0f);
        Hu3DModelScaleSet(lbl_1_data_1D0[lbl_1_data_158[0]], sc, sc, sc);
        Hu3DModelRotSet(lbl_1_data_1D0[lbl_1_data_158[0]], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(lbl_1_data_1D0[lbl_1_data_158[0]], 1);
    } else if (lbl_1_bss_AC >= 0x3EE && lbl_1_data_158[0] == 4) {
        f32 sc2 = 0.75f;
        lbl_1_bss_10 += 1;
        lbl_1_bss_14[0] = lbl_1_bss_14[0] + (1.0 + (0.15000000596046448 * sin((3.141592653589793 * (f64)(lbl_1_bss_10 * 4)) / 180.0)));
        for (i = 0; i < 2; i++) {
            Hu3DMotionTimeSet(lbl_1_data_1D0[i], lbl_1_bss_10 % 60);
            Hu3DModelPosSet(lbl_1_data_1D0[i],
                (30.0 * sin((3.141592653589793 * (f64)((lbl_1_bss_10 * 3) % 360)) / 180.0))
                    + (15.0 * sin((3.141592653589793 * (9.75 * lbl_1_bss_14[0])) / 180.0)),
                770.0 + (-750.0 * ((f64)lbl_1_bss_10 / 180.0)), -1000.0f);
            Hu3DModelRotSet(lbl_1_data_1D0[i], 0.0f, 0.0f, 6.0f);
            Hu3DModelScaleSet(lbl_1_data_1D0[i], sc2, sc2, sc2);
            if (lbl_1_bss_10 < 0xF0) {
                Hu3DModelAttrReset(lbl_1_data_1D0[i], 1);
            } else {
                Hu3DModelAttrSet(lbl_1_data_1D0[i], 1);
            }
        }
    }
    if (lbl_1_bss_AC == 0x3EC || lbl_1_bss_AC == 0x3ED) {
        f32 grid[3][3][3] = { 0 };
        for (k = 0; k < 2; k++) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    grid[i][j][0] = 32.0f;
                    grid[i][j][1] = 255.0f;
                    grid[i][j][2] = 200.0f;
                }
            }
            for (j = 0; j < 2; j++) {
                s32 tile = lbl_1_data_1A0[j + k * 2];
                if (lbl_1_data_1C0[j + k * 2] != 0 && lbl_1_data_1B0[j + k * 2] > 0
                    && (lbl_1_data_1A0[(k * 2 + 1) - j] != lbl_1_data_1A0[j + k * 2] || lbl_1_data_1B0[(k * 2 + 1) - j] == 0
                        || ((0.5 * j) + lbl_1_data_1B0[j + k * 2]) > ((0.5 + lbl_1_data_1B0[(k * 2 + 1) - j]) - (0.5 * j)))) {
                    if (lbl_1_data_1C0[j + k * 2] == 1) {
                        f32 v;
                        f32 add;
                        s32 amt;
                        s32 inv;
                        v = (lbl_1_data_1B0[j + k * 2] >= 0x1D) ? 1.0f
                            : ((lbl_1_data_1B0[j + k * 2] == 0x1C) ? 0.0f : (f32)lbl_1_data_1B0[j + k * 2] / 27.0f);
                        add = ((0x1D - lbl_1_data_1B0[j + k * 2]) % 2 == 0) ? v : 0.0f;
                        amt = (s32)(255.0f * add);
                        inv = 0xFF - amt; // unused in the original too (dead value)
                        grid[tile % 3][tile / 3][0] += (f32)(amt / 2);
                        grid[tile % 3][tile / 3][1] += (f32)amt;
                        grid[tile % 3][tile / 3][2] += (f32)amt;
                        grid[tile % 3][tile / 3][0] = (grid[tile % 3][tile / 3][0] > 375.0f) ? 375.0f : grid[tile % 3][tile / 3][0];
                        grid[tile % 3][tile / 3][1] = (grid[tile % 3][tile / 3][1] > 375.0f) ? 375.0f : grid[tile % 3][tile / 3][1];
                        grid[tile % 3][tile / 3][2] = (grid[tile % 3][tile / 3][2] > 375.0f) ? 375.0f : grid[tile % 3][tile / 3][2];
                    } else {
                        f32 v2;
                        s32 amt2;
                        s32 inv2;
                        s32 amt3;
                        v2 = (lbl_1_data_1B0[j + k * 2] >= 0x13) ? 1.0f
                            : ((lbl_1_data_1B0[j + k * 2] == 0x12) ? 0.0f : (f32)lbl_1_data_1B0[j + k * 2] / 17.0f);
                        amt2 = (s32)(255.0f * v2);
                        inv2 = 0xFF - amt2;
                        amt3 = (amt2 < 0x80) ? amt2 : 0xFF - amt2;
                        grid[tile % 3][tile / 3][0] = (((f32)amt2 * (255.0f - grid[tile % 3][tile / 3][0])) / 255.0f)
                            + (((f32)inv2 * grid[tile % 3][tile / 3][0]) / 255.0f);
                        grid[tile % 3][tile / 3][1] = (((f32)amt2 * (255.0f - grid[tile % 3][tile / 3][1])) / 255.0f)
                            + (((f32)inv2 * grid[tile % 3][tile / 3][1]) / 255.0f);
                        grid[tile % 3][tile / 3][2] = (((f32)amt3 * (255.0f - grid[tile % 3][tile / 3][2])) / 255.0f)
                            + (((f32)inv2 * grid[tile % 3][tile / 3][2]) / 255.0f);
                    }
                }
            }
            for (c = 0; c < 2; c++) {
                f32 fx;
                f32 fz;
                f32 fxw;
                f32 fzw;
                s32 gx;
                s32 gz;
                s32 cols[2];
                s32 rows[2];
                f32 xw[2];
                f32 zw[2];
                f32 cb;
                f32 cg;
                f32 cr;
                fx = 0.5f + (lbl_1_bss_B8[c + k * 2]->trans.x / 933.3333f);
                fx = (fx < 0.0f) ? 0.0f : ((fx > 1.0f) ? 1.0f : fx);
                gx = (s32)(fx / 0.25f);
                gx = (gx >= 4) ? 3 : gx;
                fxw = (4.0f * fx) - (f32)(s32)(fx / 0.25f);
                fz = 0.5f + (lbl_1_bss_B8[c + k * 2]->trans.z / 933.3333f);
                fz = (fz < 0.0f) ? 0.0f : ((fz > 1.0f) ? 1.0f : fz);
                gz = (s32)(fz / 0.25f);
                gz = (gz >= 4) ? 3 : gz;
                fzw = (4.0f * fz) - (f32)(s32)(fz / 0.25f);
                cols[0] = (gx == 0) ? 0 : gx - 1;
                cols[1] = (gx == 3) ? 2 : gx;
                xw[0] = 1.0f - fxw;
                xw[1] = fxw;
                rows[0] = (gz == 0) ? 0 : gz - 1;
                rows[1] = (gz == 3) ? 2 : gz;
                zw[0] = 1.0f - fzw;
                zw[1] = fzw;
                cb = cg = cr = 0.0f;
                for (i = 0; i < 4; i++) {
                    cr += zw[i / 2] * (xw[i % 2] * grid[cols[i % 2]][rows[i / 2]][0]);
                    cg += zw[i / 2] * (xw[i % 2] * grid[cols[i % 2]][rows[i / 2]][1]);
                    cb += zw[i / 2] * (xw[i % 2] * grid[cols[i % 2]][rows[i / 2]][2]);
                }
                Hu3DLLightColorSet(lbl_1_bss_B8[c + k * 2]->mdlId[0], ((M527Work *)lbl_1_bss_B8[c + k * 2]->data)->lightId,
                    (s32)((2.0f * cr) / 3.0f), (s32)((2.0f * cg) / 3.0f), (s32)((2.0f * cb) / 3.0f), 0xFF);
            }
        }
    }
}

// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
typedef struct M527Esprite_s {
    s16 memberNo;
    s16 animNo;
} M527ESPRITE;
typedef struct M527Espanim_s {
    u32 dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M527ESPANIM;
extern M527ESPRITE esprite[];
extern M527ESPANIM espanim[];

void fn_1_7E5C(HU3DMODEL *model, Mtx *mtx) {
    f32 t;
    f32 k;
    s32 isOther;
    s32 side;
    s32 i;
    s32 j;
    Mtx ident;
#ifdef TARGET_PC
    Mtx44 proj;
#else
#ifdef TARGET_PC
    Mtx44 proj; /* C_MTXOrtho writes 4x4 (the decomp's Mtx overflows the stack frame on the host) */
#else
    Mtx proj; // ORIGINAL BUG: only 0x30 bytes but C_MTXOrtho writes a 4x4 (0x40); the tail lands in `ident`, which is written afterwards
#endif
#endif

    if (model == &Hu3DData[lbl_1_bss_B4->mdlId[6]]) {
        isOther = 0;
    } else {
        isOther = 1;
    }
    side = isOther;
    {
    f32 corner[4][3] = { { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f } };
    GXLoadPosMtxImm(*mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
    GXSetZMode(0, GX_ALWAYS, 0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(0);
    GXSetColorUpdate(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    if (lbl_1_bss_AC == 0x3ED && side == 1 - lbl_1_data_158[0]) {
        GXSetColorUpdate(0);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_AND, GX_GEQUAL, 0x80);
        GXSetZMode(1, GX_LEQUAL, 1);
        HuSprTexLoad(espanim[esprite[lbl_1_bss_210].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        for (i = 0; i < 2; i++) {
            k = 133.33333f;
            t = (lbl_1_bss_0 < 50.0f) ? 0.0f : ((lbl_1_bss_0 > 70.0f) ? 1.0f : ((lbl_1_bss_0 - 50.0f) / 20.0f));
            k *= 1.0f - ((1.0f - t) * (1.0f - t));
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 4; j++) {
                f32 bx = lbl_1_bss_84[i];
                f32 bz = lbl_1_bss_7C[i];
                f32 px;
                f32 pz;
                f32 tu;
                f32 tv;
                pz = bz + k * corner[j][2];
                px = bx + k * corner[j][0];
                GXPosition3f32(px, 1.5f, pz);
                GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
                tv = (1.0f + corner[j][2]) / 2.0f;
                tu = (1.0f + corner[j][0]) / 2.0f;
                GXTexCoord2f32(tu, tv);
            }
        }
        GXPixModeSync();
    }
    }
    GXSetColorUpdate(1);
    C_MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(0, GX_ALWAYS, 0);
    for (i = 0; i < 1; i++) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(1.0f, 0.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(1.0f, 1.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(0.0f, 1.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 1.0f);
    }
    GXSetColorUpdate(1);
    GXSetZCompLoc(1);
}

#define M527_WRAP360(a) ((a) < 0.0f ? 360 : (((a) >= 360.0f) ? -360 : 0))

// NONMATCHING: minor float temp register differences
void fn_1_87F4(HU3DMODEL *model, Mtx *mtx) {
    f32 dx;
    f32 dz;
    f32 ang;
    f32 half;
    f32 lo;
    f32 hi;
    f32 t;
    f32 k;
    f64 d;
    f32 bx;
    s32 isOther;
    f32 bz;
    s32 side;
    s32 i;
    s32 j;
    f32 asn;
    if (model == &Hu3DData[lbl_1_bss_B4->mdlId[0xE]]) {
        isOther = 0;
    } else {
        isOther = 1;
    }
    side = isOther;
    {
    f32 corner[4][3] = { { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f } };
    f32 pts[12][2] = {
        { 50.0f, 0.0f },
        { 43.3012695f, -25.0f },
        { 24.9999981f, -43.3012695f },
        { -1.99999999e-06f, -49.9999962f },
        { -25.0f, -43.3012657f },
        { -43.3012657f, -24.9999962f },
        { -49.9999924f, 9.99999997e-07f },
        { -43.3012619f, 24.9999981f },
        { -24.9999924f, 43.3012657f },
        { 4.99999987e-06f, 49.9999924f },
        { 25.0f, 43.3012619f },
        { 43.3012657f, 24.9999924f },
    };
    dx = lbl_1_bss_84[1 - side] - lbl_1_bss_84[side];
    dz = lbl_1_bss_7C[1 - side] - lbl_1_bss_7C[side];
    ang = HuAtan(dx, dz) - 90.0;
    ang += M527_WRAP360(ang);
    ang += M527_WRAP360(ang);
    half = HuMagPoint2D(dx, dz) / 200.0f;
    if (half > 1.0f) {
        d = -1.0;
    } else {
        asn = asin(half);
        d = 90.0 * (1.0 - (2.0 * (asn / 3.141592653589793)));
    }
    half = d;
    lo = ang - half;
    hi = ang + half;
    lo += M527_WRAP360(lo);
    lo += M527_WRAP360(lo);
    hi += M527_WRAP360(hi);
    hi += M527_WRAP360(hi);
    GXLoadPosMtxImm(*mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
    GXSetZMode(0, GX_ALWAYS, 0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(1, GX_LEQUAL, 1);
    if (half == -1.0f || (s32)((255.0f * lo) / 360.0f) == (s32)((255.0f * hi) / 360.0f)) {
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    } else if (lo < hi) {
        GXSetAlphaCompare(GX_LEQUAL, (255.0f * lo) / 360.0f, GX_AOP_OR, GX_GEQUAL, (255.0f * hi) / 360.0f);
    } else {
        GXSetAlphaCompare(GX_LEQUAL, (255.0f * lo) / 360.0f, GX_AOP_AND, GX_GEQUAL, (255.0f * hi) / 360.0f);
    }
    GXSetZCompLoc(0);
    GXSetColorUpdate(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    if (lbl_1_bss_AC == 0x3ED) {
        for (j = 0; j < 1; j++) {
            k = 2.07f;
            t = ((lbl_1_bss_0 - 1.0f) < 50.0f) ? 0.0f : (((lbl_1_bss_0 - 1.0f) > 70.0f) ? 1.0f : (((lbl_1_bss_0 - 1.0f) - 50.0f) / 20.0f));
            k *= 1.0f - ((1.0f - t) * (1.0f - t));
            bx = lbl_1_bss_84[side];
            bz = lbl_1_bss_7C[side];
            k = (k < 0.005f) ? 0.0f : k - 0.005f;
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x1A);
            for (i = 0; i < 0x1A; i++) {
                GXPosition3f32(bx + k * pts[(i / 2) % 12][0], (i % 2 == 1) ? -400.391602 : 0.0, bz + k * pts[(i / 2) % 12][1]);
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)((((i / 2)) * 0xFF) / 12));
                GXTexCoord2f32(0.0f, 0.0f);
            }
        }
        GXPixModeSync();
    }
    GXSetColorUpdate(1);
    GXSetZCompLoc(1);
    }
}

// NONMATCHING: minor float temp register differences
void fn_1_94F4(HU3DMODEL *model, Mtx *mtx) {
    f32 amt;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
    f32 w;
    f32 w2;
    s32 tile;
    s32 c;
    s32 ca;
    s32 cr;
    s32 cg;
    s32 cb;
    s32 isOther;
    s32 side;
    s32 i;

    if (model == &Hu3DData[lbl_1_bss_B4->mdlId[8]]) {
        isOther = 0;
    } else {
        isOther = 1;
    }
    side = isOther;
    {
    f32 corner[4][3] = { { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f } };
    GXLoadPosMtxImm(*mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_INVDSTCLR, GX_BL_SRCALPHA, GX_LO_NOOP);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 2; i++) {
        tile = lbl_1_data_1A0[i + (side * 2)];
        if (lbl_1_data_1C0[i + (side * 2)] != 0 && lbl_1_data_1B0[i + (side * 2)] > 0
            && (lbl_1_data_1A0[(side * 2 + 1) - i] != lbl_1_data_1A0[i + (side * 2)] || lbl_1_data_1B0[(side * 2 + 1) - i] == 0
                || (0.5 * i) + lbl_1_data_1B0[i + (side * 2)] > (0.5 + lbl_1_data_1B0[(side * 2 + 1) - i]) - (0.5 * i))) {
            x0 = 116.666664f * (f32)(((tile % 3) * 2) - 3);
            z0 = 116.666664f * (f32)(((tile / 3) * 2) - 3);
            x1 = 116.666664f * (f32)(((tile % 3) * 2) - 1);
            z1 = 116.666664f * (f32)(((tile / 3) * 2) - 1);
            if (lbl_1_data_1C0[i + (side * 2)] == 1) {
                if (lbl_1_data_1B0[i + (side * 2)] >= 0x1D) {
                    w = 1.0f;
                } else {
                    w = (lbl_1_data_1B0[i + (side * 2)] == 0x1C) ? 0.0f : ((f32)lbl_1_data_1B0[i + (side * 2)] / 27.0f);
                }
                amt = w;
                amt = ((0x1D - lbl_1_data_1B0[i + (side * 2)]) % 2 == 0) ? amt : 0.0f;
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
                c = (s32)(255.0f * amt);
                ca = 0xFF - c;
                cr = c / 2;
                cg = c;
                cb = c;
            } else {
                if (lbl_1_data_1B0[i + (side * 2)] >= 0x13) {
                    w2 = 1.0f;
                } else {
                    w2 = (lbl_1_data_1B0[i + (side * 2)] == 0x12) ? 0.0f : ((f32)lbl_1_data_1B0[i + (side * 2)] / 17.0f);
                }
                amt = w2;
                GXSetBlendMode(GX_BM_BLEND, GX_BL_INVDSTCLR, GX_BL_SRCALPHA, GX_LO_NOOP);
                c = (s32)(255.0f * amt);
                ca = 0xFF - c;
                cr = c;
                cg = c;
                cb = (c < 0x80) ? c : 0xFF - c;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(x0, 0.0f, z0);
            GXColor4u8(cr, cg, cb, ca);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(x1, 0.0f, z0);
            GXColor4u8(cr, cg, cb, ca);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(x1, 0.0f, z1);
            GXColor4u8(cr, cg, cb, ca);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(x0, 0.0f, z1);
            GXColor4u8(cr, cg, cb, ca);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
    GXSetColorUpdate(1);
    GXSetZCompLoc(1);
    }
}

void fn_1_9FE8(HU3DDRAWOBJ *drawObj, HSFMATERIAL *mat) {
    Hu3DMatLightSet(drawObj->model, 0, mat->hiliteScale);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
}

void fn_1_A0D0(OMOBJ *obj) {
    M527Work *works[4];
    s32 flag;
    s32 i;
    s32 amp;
    s32 amp3;
    s32 r;
    s32 se;
    s32 pl0;
    s32 pl1;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_B8[i]->data;
    }
    for (i = 0; i < 16; i++) {
        s32 seTbl[16] = { 0x776, 0x777, 0x778, 0x779, 0x77A, 0x77B, 0x77C, 0x77D, 0x77E, 0x77F, 0x780, 0x781, 0x782, 0x783, 0x784, 0x785 };
        if (lbl_1_bss_D0[i].count > 3) {
            lbl_1_bss_D0[i].count = 3;
        }
        if (lbl_1_bss_D0[i].count > 0) {
            se = HuAudFXPlay(seTbl[i]);
            lbl_1_bss_D0[i].seId = se;
            lbl_1_bss_D0[i].count -= 1;
        }
    }
    if (omSysExitReq != 0 && WipeCheckEnd() == 0 && lbl_1_bss_8 == 0) {
        HuAudFadeOut(0x3E8);
        lbl_1_data_164 = 1;
        lbl_1_bss_8 = 1;
    }
    switch (lbl_1_bss_AC) {
        case 0x3E8:
            lbl_1_bss_0 += 1.0f;
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_AC += 1;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3E9:
            if (lbl_1_bss_0 == 1.0f) {
                M527_EVT_PUSH(0)
            }
            lbl_1_bss_0 += 1.0f;
            if ((s32)lbl_1_bss_0 % 10 == 1) {
                amp = (s32)(lbl_1_bss_0 - 1.0f) / 10;
                amp = (amp > 5) ? 5 - (amp - 5) : amp;
                amp = (amp < 0) ? 0 : amp;
                for (i = 0; i < 4; i++) {
                    if (works[i]->padNo != -1) {
                        s32 vib[6][2] = { { 1, 9 }, { 2, 8 }, { 3, 7 }, { 4, 6 }, { 5, 5 }, { 6, 4 } };
                        omVibrate((s16)works[i]->playerNo, 10, (s16)vib[amp][0], (s16)vib[amp][1]);
                    }
                }
            }
            if (lbl_1_bss_0 >= 135.0f) {
                lbl_1_bss_AC += 1;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3EA:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 > 60.0f) {
                lbl_1_bss_AC += 1;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3EB:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f && lbl_1_bss_A6 < 0) {
                lbl_1_bss_A6 = GameMesCreate(2, 0);
            }
            if (lbl_1_bss_0 >= 5.0f && lbl_1_data_160 == -1) {
                lbl_1_data_160 = HuAudSStreamPlay(0x3C);
            }
            if (lbl_1_bss_0 >= 5.0f && GameMesStatGet(lbl_1_bss_A6) == 0 && lbl_1_bss_A6 >= 0) {
                lbl_1_bss_AC += 1;
                lbl_1_bss_A0 = 0xE10;
                lbl_1_bss_A6 = -1;
                lbl_1_bss_0 = 0.0f;
                for (i = 0; i < 4; i++) {
                    works[i]->mode = 2;
                }
                for (i = 0; i < 20; i++) {
                    if (i % 10 >= 0 && i % 10 <= 4) {
                        espDispOn((s16)lbl_1_data_50[i]);
                    }
                }
                MgScoreWinDispSet(lbl_1_bss_78[0], 1);
                MgScoreWinDispSet(lbl_1_bss_78[1], 1);
                return;
            }
            break;
        case 0x3EC:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_A0 == 0xE10) {
                lbl_1_bss_A4 = GameMesCreate(1, lbl_1_bss_A0 / 60, -1, -1);
                GameMesPosSet(lbl_1_bss_A4, 288.0f, 64.0f);
            }
            if (lbl_1_bss_A0 <= 0xE10) {
                GameMesDispSet(lbl_1_bss_A4, 1, (s16)((lbl_1_bss_A0 + 0x3A) / 60));
            }
            lbl_1_bss_A0 -= 1;
            if (lbl_1_bss_A0 <= 0 || lbl_1_data_158[0] != -1) {
                lbl_1_bss_AC = 0x3ED;
                lbl_1_bss_0 = 0.0f;
                lbl_1_data_158[0] = (lbl_1_data_158[0] != -1) ? lbl_1_data_158[0] : ((lbl_1_data_168[0] > lbl_1_data_168[1]) ? 0 : ((lbl_1_data_168[0] < lbl_1_data_168[1]) ? 1 : 4));
                for (i = 0; i < 4; i++) {
                    works[i]->mode = (works[i]->mode == 2) ? 3 : works[i]->mode;
                }
                if (lbl_1_data_158[0] != 4 && lbl_1_bss_A0 >= 0x925) {
                    lbl_1_data_1D0[0] = lbl_1_data_1D0[1] = lbl_1_bss_B4->mdlId[5];
                    return;
                }
                for (i = 0; i < 2; i++) {
                    do {
                        r = rand8() % 9;
                    } while (r == lbl_1_data_178[i * 2] || r == lbl_1_data_178[(i * 2) + 1]);
                    lbl_1_data_1D0[i] = lbl_1_bss_B8[(i * 2) + 1]->mdlId[r + 2];
                }
                return;
            }
            break;
        case 0x3ED:
            if (lbl_1_bss_A6 < 0 && lbl_1_bss_0 == 0.0f) {
                GameMesDispSet(lbl_1_bss_A4, 2, -1);
                lbl_1_bss_A6 = GameMesCreate(2, 1);
                if (lbl_1_data_160 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_160, 0x64);
                }
            } else if (GameMesStatGet(lbl_1_bss_A6) == 0) {
                if (lbl_1_bss_0 >= (f32)(((lbl_1_data_158[0] != 4) ? 0x1E : 0) + 0xB4)) {
                    lbl_1_bss_AC += 1;
                    lbl_1_bss_0 = 0.0f;
                    if (lbl_1_data_158[0] != 4) {
                        flag = lbl_1_bss_B8[(1 - lbl_1_data_158[0]) * 2]->trans.x > lbl_1_bss_B8[((1 - lbl_1_data_158[0]) * 2) + 1]->trans.x;
                        pl0 = works[lbl_1_data_158[0] * 2]->playerNo;
                        if (_CheckFlag(0x1000F) == 0) {
                            GwPlayer[pl0].mgCoinBonus = 10;
                        }
                        pl1 = works[(lbl_1_data_158[0] * 2) + 1]->playerNo;
                        if (_CheckFlag(0x1000F) == 0) {
                            GwPlayer[pl1].mgCoinBonus = 10;
                        }
                        lbl_1_bss_A6 = GameMesCreate(4, 3, works[lbl_1_data_158[0] * 2]->charNo, works[(lbl_1_data_158[0] * 2) + 1]->charNo, -1, -1);
                        HuAudSStreamPlay(0x79);
                        lbl_1_bss_B8[(1 - lbl_1_data_158[0]) * 2]->trans.x = ((flag * 2) - 1) * ((650.0 + (100.0 * (rand8() / 255.0))) - 50.0);
                        lbl_1_bss_B8[((1 - lbl_1_data_158[0]) * 2) + 1]->trans.x = ((flag * 2) - 1) * -((650.0 + (100.0 * (rand8() / 255.0))) - 50.0);
                        // ORIGINAL BUG: the two random x positions above are immediately overwritten by these fixed ones
                        lbl_1_bss_B8[(1 - lbl_1_data_158[0]) * 2]->trans.x = ((flag * 2) - 1) * 0x352;
                        lbl_1_bss_B8[((1 - lbl_1_data_158[0]) * 2) + 1]->trans.x = ((flag * 2) - 1) * -0x352;
                        for (i = 0; i < 2; i++) {
                            lbl_1_bss_B8[i + ((1 - lbl_1_data_158[0]) * 2)]->trans.y = 100.0f;
                            lbl_1_bss_B8[i + ((1 - lbl_1_data_158[0]) * 2)]->trans.z = -850.0f;
                            lbl_1_bss_B8[i + ((1 - lbl_1_data_158[0]) * 2)]->rot.y = lbl_1_bss_B8[i + ((1 - lbl_1_data_158[0]) * 2)]->rot.y = 0.0f;
                            lbl_1_bss_B8[i + ((1 - lbl_1_data_158[0]) * 2)]->rot.x = 360.0f * ((rand8() % 256) / 256.0f);
                            Hu3DModelCameraSet(lbl_1_bss_B8[i + ((1 - lbl_1_data_158[0]) * 2)]->mdlId[0], (lbl_1_data_158[0] == 0) ? 1 : 2);
                        }
                        Hu3DModelCameraSet(lbl_1_bss_B4->mdlId[0], (lbl_1_data_158[0] == 0) ? 1 : 2);
                        Hu3DModelCameraSet(lbl_1_bss_B4->mdlId[1], (lbl_1_data_158[0] == 0) ? 1 : 2);
                        Hu3DModelCameraSet(lbl_1_bss_B4->mdlId[4], (lbl_1_data_158[0] == 0) ? 1 : 2);
                        Hu3DModelCameraSet(lbl_1_bss_B4->mdlId[5], (lbl_1_data_158[0] == 0) ? 1 : 2);
                        Hu3DModelAttrSet(lbl_1_bss_B4->mdlId[3 - lbl_1_data_158[0]], 1);
                        Hu3DModelAttrSet(lbl_1_bss_B4->mdlId[9 - lbl_1_data_158[0]], 1);
                    } else {
                        lbl_1_bss_A6 = GameMesCreate(2, 2);
                        HuAudSStreamPlay(0x7B);
                        for (i = 0; i < 4; i++) {
                            CharFXPlay((s16)works[i]->charNo, 0x200);
                        }
                    }
                }
            }
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_data_158[0] != 4 && lbl_1_bss_0 == 40.0f
                && (works[(1 - lbl_1_data_158[0]) * 2]->state != 0 || works[((1 - lbl_1_data_158[0]) * 2) + 1]->state != 0)) {
                lbl_1_bss_0 -= 1.0f;
                return;
            }
            break;
        case 0x3EE:
            lbl_1_bss_0 += 1.0f;
            if ((s32)lbl_1_bss_0 % 10 == 1) {
                amp3 = (s32)(lbl_1_bss_0 - 1.0f) / 5;
                amp3 = (amp3 > 5) ? 5 - (amp3 - 5) : amp3;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_data_158[0] == i / 2 && works[i]->padNo != -1 && amp3 >= 0 && amp3 < 6) {
                        s32 vib[6][2] = { { 1, 9 }, { 2, 8 }, { 3, 7 }, { 4, 6 }, { 5, 5 }, { 6, 4 } };
                        omVibrate((s16)works[i]->playerNo, 10, (s16)vib[amp3][0], (s16)vib[amp3][1]);
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (lbl_1_data_158[0] == 4 || lbl_1_data_158[0] == i / 2) {
                    works[i]->mode = (works[i]->mode == 3) ? 5 : works[i]->mode;
                }
            }
            if (210.0f < lbl_1_bss_0 && lbl_1_bss_8 == 0) {
                lbl_1_bss_A6 = -1;
                lbl_1_bss_8 = 1;
                return;
            }
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", lbl_1_bss_AC);
            break;
    }
}

void fn_1_B8C4(OMOBJ *obj) {
    s32 i;
    s32 m;
    s16 light;
    s32 mod;

    m = 0;
    obj->mdlId[m] = Hu3DModelCreate(HuDataSelHeapReadNum(0x550000, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[m], 4);
    Hu3DModelCameraSet(obj->mdlId[m], 3);
    Hu3DModelAttrSet(obj->mdlId[m], 0x40000001);
    m = 1;
    obj->mdlId[m] = Hu3DModelCreate(HuDataSelHeapReadNum(0x550001, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[m], 5);
    Hu3DModelCameraSet(obj->mdlId[m], 3);
    Hu3DModelAttrSet(obj->mdlId[m], 0x40000001);
    light = Hu3DLLightCreate(obj->mdlId[m], 0.0f, 0.0f, 500.0f, 0.0f, 0.0f, 4.0f, 0xFF, 0xFF, 0xFF);
    lbl_1_bss_8C[0] = light;
    Hu3DLLightInfinitytSet(obj->mdlId[m], light);
    m = 4;
    obj->mdlId[m] = Hu3DModelCreate(HuDataSelHeapReadNum(0x550004, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[m], 5);
    Hu3DModelCameraSet(obj->mdlId[m], 3);
    Hu3DModelAttrSet(obj->mdlId[m], 0x40000001);
    Hu3DModelShadowMapSet(obj->mdlId[m]);
    light = Hu3DLLightCreate(obj->mdlId[m], 0.0f, 0.0f, 500.0f, 0.0f, 0.0f, 4.0f, 0xFF, 0xFF, 0xFF);
    lbl_1_bss_8C[1] = light;
    Hu3DLLightInfinitytSet(obj->mdlId[m], light);
    for (i = 0; i < 2; i++) {
        m = (i == 0) ? 2 : 3;
        obj->mdlId[m] = Hu3DModelCreate(HuDataSelHeapReadNum((i == 0) ? 0x550002 : 0x550003, 0x10000000, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[m], 4);
        Hu3DModelCameraSet(obj->mdlId[m], (i == 0) ? 1 : 2);
        Hu3DModelAttrSet(obj->mdlId[m], 0x40000001);
        light = Hu3DLLightCreate(obj->mdlId[m], 0.0f, 0.0f, 500.0f, 0.0f, 0.0f, 4.0f, 0xFF, 0xFF, 0xFF);
        lbl_1_bss_8C[i + 2] = light;
        Hu3DLLightInfinitytSet(obj->mdlId[m], light);
        m = (i == 0) ? 6 : 7;
        obj->mdlId[m] = Hu3DHookFuncCreate(fn_1_7E5C);
        Hu3DModelLayerSet(obj->mdlId[m], 3);
        Hu3DModelCameraSet(obj->mdlId[m], (i == 0) ? 1 : 2);
        m = (i == 0) ? 8 : 9;
        obj->mdlId[m] = Hu3DHookFuncCreate(fn_1_94F4);
        Hu3DModelLayerSet(obj->mdlId[m], 6);
        Hu3DModelCameraSet(obj->mdlId[m], (i == 0) ? 1 : 2);
        m = i + 0xA;
        if (i == 0) {
            obj->mdlId[m] = Hu3DModelCreate(HuDataSelHeapReadNum(0x550007, 0x10000000, HEAP_MODEL));
        } else {
            obj->mdlId[m] = Hu3DModelLink(obj->mdlId[m - 1]);
        }
        Hu3DModelLayerSet(obj->mdlId[m], 1);
        Hu3DModelCameraSet(obj->mdlId[m], 3);
        Hu3DModelAttrSet(obj->mdlId[m], 1);
        light = Hu3DLLightCreate(obj->mdlId[m], 0.0f, 0.0f, 500.0f, 0.0f, 1.0f, -4.0f, 0xFF, 0xFF, 0xFF);
        Hu3DLLightInfinitytSet(obj->mdlId[m], light);
        Hu3DModelMatHookSet(obj->mdlId[m], fn_1_9FE8);
        Hu3DModelAmbSet(obj->mdlId[m], 0.5f, 0.5f, 0.5f);
        m = i + 0xE;
        obj->mdlId[m] = Hu3DHookFuncCreate(fn_1_87F4);
        Hu3DModelLayerSet(obj->mdlId[m], 0);
        Hu3DModelAttrSet(obj->mdlId[m], 1);
    }
    m = 5;
    obj->mdlId[m] = Hu3DModelCreate(HuDataSelHeapReadNum(0x550008, 0x10000000, HEAP_MODEL));
    obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[m], HuDataSelHeapReadNum(0x550012, 0x10000000, HEAP_MODEL));
    obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[m], HuDataSelHeapReadNum(0x550013, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(obj->mdlId[m], obj->mtnId[1]);
    Hu3DModelLayerSet(obj->mdlId[m], 4);
    Hu3DModelCameraSet(obj->mdlId[m], 3);
    Hu3DModelAttrReset(obj->mdlId[m], 0x40000001);
    Hu3DModelAttrSet(obj->mdlId[m], 1);
    light = Hu3DLLightCreate(obj->mdlId[m], 0.0f, 500.0f, -500.0f, 0.0f, -1.0f, 1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DLLightInfinitytSet(obj->mdlId[m], light);
    Hu3DLLightStaticSet(obj->mdlId[m], light, 1);
    for (i = 0; i < 20; i++) {
        s32 baseX[2] = { 0x52, 0x1EE };
        s32 baseY[2] = { 0x36, 0x36 };
        s32 offX[20] = { -48, -24, 0, 24, 48 };
        s32 offY[20] = { 0, 0, 0, 0, 0 };
        lbl_1_data_50[i] = espEntry(lbl_1_data_0[i], 0, 0);
        espDispOff((s16)lbl_1_data_50[i]);
        espAttrSet((s16)lbl_1_data_50[i], 1);
        espBankSet((s16)lbl_1_data_50[i], 0);
        mod = i % 10;
        mod = (mod >= 5) ? mod - 5 : mod;
        espPosSet((s16)lbl_1_data_50[i], offX[mod] + baseX[(i < 10) ? 0 : 1], offY[mod] + baseY[(i < 10) ? 0 : 1]);
    }
    lbl_1_bss_78[0] = MgScoreWinCreate(0x88, 0x24);
    MgScoreWinColorSet(lbl_1_bss_78[0], 0xFA, 0, 0x1E);
    MgScoreWinPosSet(lbl_1_bss_78[0], 82.0f, 56.0f);
    MgScoreWinDispSet(lbl_1_bss_78[0], 0);
    lbl_1_bss_78[1] = MgScoreWinCreate(0x88, 0x24);
    MgScoreWinColorSet(lbl_1_bss_78[1], 0, 0x32, 0xFA);
    MgScoreWinPosSet(lbl_1_bss_78[1], 494.0f, 56.0f);
    MgScoreWinDispSet(lbl_1_bss_78[1], 0);
    lbl_1_bss_210 = espEntry(0x550006, 0, 0);
    espDispOff((s16)lbl_1_bss_210);
    obj->objFunc = fn_1_4F98;
}

void fn_1_C408(OMOBJ *obj) {
    s32 order[4] = { 0, 1, 2, 3 };
    s32 count;
    M527Work *work;
    s32 i;
    s32 j;
    s32 charKind;
    s32 padNo;
    s32 dif;
    s32 randWin;
    s32 randWin2;
    s32 camBit;
    s32 camBit2;
    s32 camBit3;
    s32 k;
    f32 amb;
    s16 light;

    count = 0;
    work = obj->data;
    memset(work, 0, 0x6C);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grp) {
                order[count] = j;
                count++;
            }
        }
    }
    work->idx = obj->work[0];
    work->playerNo = order[work->idx];
    if (work->playerNo == 4) {
        work->playerNo = work->idx;
    }
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    if (work->charNo >= 9) {
        charKind = 9;
    } else {
        charKind = work->charNo;
    }
    work->charKind = charKind;
    if (GwPlayerConf[work->playerNo].type != 0) {
        padNo = -1;
    } else {
        padNo = GwPlayerConf[work->playerNo].padNo;
    }
    work->padNo = padNo;
    if (work->padNo != -1) {
        dif = 0;
    } else {
        dif = GwPlayerConf[work->playerNo].dif;
    }
    work->dif = dif;
    work->mode = 1;
    work->aiState = 0;
    if (work->dif == 0) {
        randWin = (rand8() % 10) < 5;
    } else {
        if (work->dif == 1) {
            randWin2 = (rand8() % 10) < 3;
        } else {
            randWin2 = 0;
        }
        randWin = randWin2;
    }
    work->unk64 = randWin;
    obj->mdlId[0] = CharModelCreate(work->charNo, 2);
    Hu3DModelLayerSet(obj->mdlId[0], 2);
    if (work->idx < 2) {
        camBit = 1;
    } else {
        camBit = 2;
    }
    Hu3DModelCameraSet(obj->mdlId[0], camBit);
    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharEffectLayerSet(7);
    work->lightId = Hu3DLLightCreate(obj->mdlId[0], 0.0f, -500.0f, 0.0f, 0.0f, 3.0f, -1.0f, 0x15, 0xAA, 0x85);
    Hu3DLLightInfinitytSet(obj->mdlId[0], work->lightId);
    Hu3DLLightStaticSet(obj->mdlId[0], work->lightId, 1);
    amb = 0.75f;
    if (work->charKind == 5) {
        Hu3DModelAmbSet(obj->mdlId[0], (2.0f * amb) / 3.0f, (2.0f * amb) / 3.0f, (2.0f * amb) / 3.0f);
    } else {
        Hu3DModelAmbSet(obj->mdlId[0], amb, amb, amb);
    }
    work->state = 0;
    work->unk1C = -1;
    for (i = 0; i < 0xD; i++) {
        obj->mtnId[i] = CharMotionCreate(work->charNo, lbl_1_data_D4[i]);
    }
    CharMotionVoiceOnSet(work->charNo, (u16)lbl_1_data_D4[0xC], 0);
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    obj->trans.x = lbl_1_data_1D8.start[work->idx].pos.x;
    obj->trans.y = lbl_1_data_1D8.start[work->idx].pos.y;
    obj->trans.z = lbl_1_data_1D8.start[work->idx].pos.z;
    obj->rot.y = lbl_1_data_1D8.start[work->idx].rotY;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x550005, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[1], 6);
    if (work->idx / 2 == 0) {
        camBit2 = 1;
    } else {
        camBit2 = 2;
    }
    Hu3DModelCameraSet(obj->mdlId[1], camBit2);
    Hu3DModelAttrSet(obj->mdlId[1], 0x40000001);
    Hu3DModelPosSet(obj->mdlId[1], obj->trans.x, 0.0f, obj->trans.z);
    if (work->idx % 2 == 1) {
        for (i = 0; i < 9; i++) {
            k = i + 2;
            if (work->idx == 1) {
                obj->mdlId[k] = Hu3DModelCreate(HuDataSelHeapReadNum(i + 0x550009, 0x10000000, HEAP_MODEL));
            } else {
                obj->mdlId[k] = Hu3DModelLink(lbl_1_bss_B8[1]->mdlId[k]);
            }
            Hu3DModelLayerSet(obj->mdlId[k], 4);
            if (work->idx / 2 == 0) {
                camBit3 = 1;
            } else {
                camBit3 = 2;
            }
            Hu3DModelCameraSet(obj->mdlId[k], camBit3);
            Hu3DModelAttrSet(obj->mdlId[k], 1);
            light = Hu3DLLightCreate(obj->mdlId[k], 0.0f, 0.0f, 500.0f, 3.0f, -4.0f, -2.0f, 0xFF, 0xFF, 0xFF);
            Hu3DLLightInfinitytSet(obj->mdlId[k], light);
        }
    }
    obj->objFunc = fn_1_5B4;
}

void fn_1_CB68(OMOBJ *obj) {
    lbl_1_bss_AC = 0x3E8;
    WipeCreate(1, 5, 0x3C);
    obj->objFunc = fn_1_A0D0;
}

void ObjectSetup(void) {
    s32 i;
    OMOBJ *obj;

    OSReport("******* M527 ObjectSetup *********\n");
    lbl_1_bss_A8 = omInitObjMan(0x258, 0x2000);
    omGameSysInit(lbl_1_bss_A8);
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 40.0f, 20.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 0x280, 0x1E0);
    Hu3DCameraPerspectiveSet(2, 40.0f, 20.0f, 10000.0f, 0.6f);
    Hu3DCameraViewportSet(2, 322.0f, 0.0f, 318.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0x1E0);
    for (i = 0; i < 2; i++) {
        CZoomM[i] = 1775.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 340.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = -30.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
    }
    Hu3DLighInit();
    {
    HuVecF pos = { 0.0f, 5000.0f, 0.0f };
    HuVecF dir = { 0.75f, -1.0f, -0.5f };
    GXColor color = { 0, 0, 0, 0 };
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    lbl_1_bss_9C = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightStaticSet(lbl_1_bss_9C, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_9C);
    shadowPos.x = 345.0f;
    shadowPos.y = 10000.0 * sin(1.5707963267948966);
    shadowPos.z = 10000.0 * cos(1.5707963267948966);
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 346.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = 0.0f;
    Hu3DShadowMultiCreate(12.0f, 7000.0f, 12000.0f, 3);
    Hu3DShadowMultiTPLvlSet(0.5f, -1);
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, -1);
    }
    lbl_1_bss_A6 = -1;
    lbl_1_data_158[0] = -1;
    lbl_1_bss_B4 = omAddObjEx(lbl_1_bss_A8, 0x65, 0x10, 2, 1, fn_1_B8C4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_B8[i] = omAddObjEx(lbl_1_bss_A8, 0x64, 0xB, 0xD, 0, fn_1_C408);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x6C, 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_C8 = omAddObjEx(lbl_1_bss_A8, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_C8->work[0] = 2;
    lbl_1_bss_CC = omAddObjEx(lbl_1_bss_A8, 0x66, 0, 0, -1, fn_1_CB68);
    lbl_1_bss_B0 = omAddObjEx(lbl_1_bss_A8, 0x67, 1, 0, -1, fn_1_D198);
}

void fn_1_D198(OMOBJ *obj) {
    if (lbl_1_bss_8 != 0) {
        WipeCreate(2, 6, 0x3C);
        obj->objFunc = fn_1_D1F0;
    }
}

void fn_1_D1F0(OMOBJ *obj) {
    s32 i;
    M527Work *work;

    if (WipeCheckEnd() == 0) {
        for (i = 0; i < 4; i++) {
            work = lbl_1_bss_B8[i]->data;
            CharModelKill(work->charNo);
        }
        if (lbl_1_bss_A6 >= 0) {
            GameMesKill(lbl_1_bss_A6);
        }
        GameMesClose();
        HuAudAllStop();
        omOvlReturnEx(lbl_1_data_164, 1);
    }
}

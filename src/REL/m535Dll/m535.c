#include "REL/m535Dll.h"

#include <math.h>
#include "string.h"

int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

void fn_1_A0(void);
void fn_1_69C(OMOBJ *obj);
f32 fn_1_2D68(f32 t, f32 accel, f32 cruise, f32 decel);
void fn_1_2F2C(s32 level, s32 round);
void fn_1_39A8(OMOBJ *obj);
void fn_1_53F8(OMOBJ *obj);
void fn_1_88F0(void);
void fn_1_8FD8(HU3DMODEL *model, Mtx mtx);
void fn_1_97AC(HU3DMODEL *model, Mtx mtx);
void fn_1_9830(HU3DMODEL *model, Mtx mtx);
void fn_1_9F2C(HU3DMODEL *model, Mtx *mtx);
void fn_1_A3C4(OMOBJ *obj);
void fn_1_B31C(OMOBJ *obj);
void fn_1_B700(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_BDC8(OMOBJ *obj);
void fn_1_BE20(OMOBJ *obj);

// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

typedef struct M535Esprite_s {
    s16 memberNo;
    s16 animNo;
} M535ESPRITE;

typedef struct M535Espanim_s {
    u32 dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M535ESPANIM;

extern M535ESPRITE esprite[];
extern M535ESPANIM espanim[];

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Event slot (same layout as the other minigames' lbl_1_bss_D0): count of pending events and their values
typedef struct M535Evt_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 val[3];
    /* 0x10 */ s32 aux; // sound id for some slots
} M535Evt;

// 54 board tiles (lbl_1_bss_8374), size 0x38
typedef struct M535Tile_s {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 startX;
    /* 0x0C */ f32 startZ;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 vy;
    /* 0x18 */ s32 dur;
    /* 0x1C */ s32 sym[3]; // symbol (animation set index) per level
    /* 0x28 */ s32 val; // symbol group 0..11, 0 is the "safe" group
    /* 0x2C */ s32 timer;
    /* 0x30 */ s32 anim[2]; // Hu3DAnim ids (front/back)
} M535Tile;

// ---- data ----
s32 lbl_1_data_0[13] = { 0x890000, 0x300000, 0xB40000, 0xEA0000, 0xE30000, 0x140000, 0xDD0000, 0x2A0000, 0xC60000, 0xAD0000, 0, 0, 0 };
s32 lbl_1_data_34[4] = { 0x8C0000, 0x8700BC, 0x8C0006, 0x8C0031 };
u8 lbl_1_data_44[4] = { 0, 1, 1, 1 };
u8 lbl_1_data_48[4] = { 0x14, 0x26, 8, 8 };
s32 lbl_1_data_4C[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_5C = -1;
s32 lbl_1_data_60 = -1;
s32 lbl_1_data_64 = 1;
s32 lbl_1_data_68 = -1;
s32 lbl_1_data_6C = -1;
s32 lbl_1_data_70 = -1;
f32 lbl_1_data_74[4][4] = {
    { -175.0f, 0.0f, -150.0f, 45.0f },
    { 175.0f, 0.0f, -150.0f, -45.0f },
    { -225.0f, 0.0f, 0.0f, 90.0f },
    { 225.0f, 0.0f, 0.0f, -90.0f },
};

extern s32 lbl_1_data_C8[3][64][64];
extern s32 lbl_1_data_C0C8;
extern s32 lbl_1_data_C0CC[6][6];
extern s32 lbl_1_data_C15C[4];

// ---- bss ----
f32 lbl_1_bss_0;
s32 lbl_1_bss_4[2];
s32 lbl_1_bss_C;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
u32 lbl_1_bss_20;
s32 lbl_1_bss_24;
f32 lbl_1_bss_28[0x1A];
GXTexObj lbl_1_bss_90[2];
#ifdef TARGET_PC
f32 lbl_1_bss_D0[0x10];
#else
f32 lbl_1_bss_D0[0xC];
#endif
f32 lbl_1_bss_100[0x1C];
s32 lbl_1_bss_170[0x1000];
s32 lbl_1_bss_4170[0x1012];
s32 lbl_1_bss_81B8[3];
f32 lbl_1_bss_81C4;
f32 lbl_1_bss_81C8;
f32 lbl_1_bss_81CC;
u8 *lbl_1_bss_81D0;
u32 lbl_1_bss_81D4;
s32 lbl_1_bss_81D8;
s32 lbl_1_bss_81DC[0xD];
void *lbl_1_bss_8210[0x10];
s32 lbl_1_bss_8250;
s32 lbl_1_bss_8254;
s16 lbl_1_bss_8258;
s16 lbl_1_bss_825A;
HUPROCESS *lbl_1_bss_825C;
s32 lbl_1_bss_8260;
OMOBJ *lbl_1_bss_8264;
OMOBJ *lbl_1_bss_8268;
OMOBJ *lbl_1_bss_826C[4];
OMOBJ *lbl_1_bss_827C;
OMOBJ *lbl_1_bss_8280;
M535Evt lbl_1_bss_8284[12];
M535Tile lbl_1_bss_8374[0x36];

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
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    s16 i;

    for (i = 0; i < 2; i++) {
        CenterM[i].x += 5.0 * (f64)(((HuPadBtn[0] & 2) != 0) - ((HuPadBtn[0] & 1) != 0));
        CenterM[i].y += 5.0 * (f64)(((HuPadBtn[0] & 8) != 0) - ((HuPadBtn[0] & 4) != 0));
        CZoomM[i] += 5.0 * (f64)(((HuPadBtn[0] & 0x400) != 0) - ((HuPadBtn[0] & 0x800) != 0));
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

// NONMATCHING: register allocation (float temps f19-f31 and stack frame 0x10 bigger) not matched
void fn_1_69C(OMOBJ *obj)
{
    M535Work *work;
    M535Work *pl[4];
    Mtx mtx;
    HuVecF vec;
    HU3DMODEL *model;
    f32 stickX;
    f32 stickY;
    f32 btnA;
    f32 oldX;
    f32 oldZ;
    f32 blend;
    s32 i;
    s32 cpuNum;
    s32 cpuAlive;
    s32 move;
    s32 hit;
    s16 unused;

    work = obj->data;
    unused = -1;
    stickX = 0.0f;
    stickY = 0.0f;
    btnA = 0.0f;
    oldX = work->posX;
    oldZ = work->posZ;
    for (i = 0; i < 4; i++) {
        pl[i] = lbl_1_bss_826C[i]->data;
    }
    work->timer++;
    if (work->state == 2) {
        work->target = -1;
        if (lbl_1_bss_8260 == 0x3EF) {
            if (work->padNo != -1) {
                stickX = HuPadStkX[work->padNo];
                stickY = HuPadStkY[work->padNo];
                btnA = (HuPadBtnDown[work->padNo] & 0x100) != 0;
            } else {
                cpuNum = 0;
                cpuAlive = 0;
                for (i = 0; i < 4; i++) {
                    if (pl[i]->padNo != -1 && pl[i]->state != 4) {
                        cpuAlive++;
                    }
                    if (pl[i]->padNo != -1) {
                        cpuNum++;
                    }
                }
                move = 1;
                if (cpuNum != 0 && cpuAlive <= 0) {
                    move = 0;
                }
                if (lbl_1_bss_8260 == 0x3EF && lbl_1_bss_8254 == 600) {
                    f32 delay[8] = { 8.0f, 7.0f, 5.5f, 4.5f, 1.5f, 1.5f, 1.5f, 1.5f };
                    f32 unusedTbl[4] = { 20.0f, 1.0f, 0.0f, 0.0f };

                    work->aiTime = 600.0f - (f32)(move > 0) * (60.0f * (delay[work->dif] + (delay[work->dif + 4] * (f32)rand8()) / 255.0f));
                    work->aiTarget = lbl_1_bss_81B8[rand8() % (3 - lbl_1_bss_1C)];
                    if (lbl_1_bss_8254 >= work->aiTime) {
                        work->aiMode = 1;
                        work->aiWait = 30.0f + 150.0f * ((f32)rand8() / 255.0f);
                    } else {
                        work->aiMode = 0;
                    }
                    if (work->aiMode != 0) {
                        do {
                            work->aiTarget = rand8() % 54;
                        } while (lbl_1_bss_8374[work->aiTarget].val == 0);
                    }
                    work->aiState = 0;
                }
                if (lbl_1_bss_8254 < work->aiTime && work->aiMode != 0) {
                    work->aiMode = 2;
                }
                if ((pl[(work->idx + 1) % 4]->state == 5 && work->aiTarget == pl[(work->idx + 1) % 4]->target)
                    || (pl[(work->idx + 2) % 4]->state == 5 && work->aiTarget == pl[(work->idx + 2) % 4]->target)
                    || (pl[(work->idx + 3) % 4]->state == 5 && work->aiTarget == pl[(work->idx + 3) % 4]->target)
                    || work->aiMode == 2) {
                    f32 delay2[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 3.0f, 2.5f, 1.0f, 0.5f };

                    if (lbl_1_bss_8254 < work->aiTime) {
                        if (work->aiMode != 2) {
                            work->aiTime = (f32)lbl_1_bss_8254 - (f32)(move > 0) * (60.0f * (delay2[work->dif] + (delay2[work->dif + 4] * (f32)rand8()) / 255.0f));
                        }
                        for (i = 0; i < 0x20; i++) {
                            work->aiTarget = lbl_1_bss_81B8[rand8() % (3 - lbl_1_bss_1C)];
                            if ((pl[(work->idx + 1) % 4]->state == 5 && work->aiTarget == pl[(work->idx + 1) % 4]->target)
                                || (pl[(work->idx + 2) % 4]->state == 5 && work->aiTarget == pl[(work->idx + 2) % 4]->target)
                                || (pl[(work->idx + 3) % 4]->state == 5 && work->aiTarget == pl[(work->idx + 3) % 4]->target)) {
                                continue;
                            }
                            break;
                        }
                        if (i == 0x20) {
                            work->aiTime = -1;
                        }
                        work->aiMode = 0;
                    } else {
                        work->aiMode = 1;
                        work->aiWait = 30.0f + 30.0f * ((f32)rand8() / 255.0f);
                        if (work->aiMode != 0) {
                            do {
                                work->aiTarget = rand8() % 54;
                            } while (lbl_1_bss_8374[work->aiTarget].val == 0);
                        }
                    }
                    if (fabs(lbl_1_bss_8374[work->aiTarget].x) >= 37.5f
                        && (fabs(work->posX) < 37.5f || work->posX * lbl_1_bss_8374[work->aiTarget].x <= 0.0f)) {
                        work->aiState = 0;
                    } else {
                        work->aiState = 3;
                    }
                }
                work->aiWait -= work->aiWait > 0;
                if ((work->aiMode == 1 && work->aiWait == 0) || lbl_1_bss_8254 < work->aiTime) {
                    switch (work->aiState) {
                        case 0:
                            work->aiState++;
                        case 1:
                            if (work->posZ < -10.0f) {
                                stickY = -70.0f;
                                break;
                            }
                            work->aiState++;
                        case 2:
                            if (work->posZ < -10.0f) {
                                stickY = -70.0f;
                            }
                            if (fabs(lbl_1_bss_8374[work->aiTarget].x) >= 37.5f
                                && (fabs(work->posX) < 37.5f || work->posX * lbl_1_bss_8374[work->aiTarget].x <= 0.0f)) {
                                stickX = (lbl_1_bss_8374[work->aiTarget].x < 0.0f) ? -70 : 70;
                                break;
                            }
                            work->aiState++;
                        case 3:
                            stickX = lbl_1_bss_8374[work->aiTarget].x - work->posX;
                            stickY = -(lbl_1_bss_8374[work->aiTarget].z - work->posZ);
                            if (sqrtf(stickX * stickX + stickY * stickY) < (f32)(work->dif + 5)) {
                                if (work->aiMode != 0) {
                                    work->aiMode += (work->aiMode == 1);
                                    if (work->dif < 1) {
                                        btnA = (rand8() % 4) == 0;
                                    }
                                } else {
                                    btnA = 1.0f;
                                }
                            }
                            break;
                    }
                }
                vec.x = 0.0f;
                vec.y = 0.0f;
                vec.z = 0.0f;
                vec.x = stickX;
                vec.z = -stickY;
                PSMTXRotRad(mtx, 'y', 0.01745329238474369 * (45.0 * sin((3.141592653589793 * (f64)(((work->bumpTimer * 3) % 360) + (((rand8() % 2) * 2) - 1))) / 180.0)));
                PSMTXMultVec(mtx, &vec, &vec);
                stickX = vec.x * 4.0f;
                stickY = -vec.z * 4.0f;
            }
        }
        {
            f32 len;

            stickX /= 20.0f;
            stickY /= 20.0f;
            len = sqrtf(stickX * stickX + stickY * stickY);
            if (len > 1.0f) {
                stickX *= 1.0f / len;
                stickY *= 1.0f / len;
            }
        }
        work->posX += 1.25 * stickX;
        work->posZ -= 1.25 * stickY;
    } else if (work->state == 5) {
        f32 dx;
        f32 dz;
        f32 len;

        dx = work->posX - lbl_1_bss_8374[work->target].x;
        dz = work->posZ - lbl_1_bss_8374[work->target].z;
        len = sqrtf(dx * dx + dz * dz);
        if (len > 0.0f) {
            dx = (dx / len) * (len < 1.0f ? 0.0f : len - 1.0f);
            dz = (dz / len) * (len < 1.0f ? 0.0f : len - 1.0f);
            work->posX = dx + lbl_1_bss_8374[work->target].x;
            work->posZ = dz + lbl_1_bss_8374[work->target].z;
        }
        work->posY -= 0.2f;
        work->posY = (work->posY < 0.0f) ? 0.0f : work->posY;
        Hu3DModelPosSet(lbl_1_bss_8268->mdlId[work->idx + 0xD], work->posX, 61.0f + work->posY, work->posZ);
    } else if (work->state == 3) {
        work->target = -1;
        if (work->timer >= 0x2D) {
            work->state = 2;
            work->timer = 0;
        }
    }
    if (work->state == 2 || work->state == 3) {
        hit = 0;
        for (i = 0; i < 4; i++) {
            if (work->idx != i && pl[i]->state != 4) {
                f32 dx;
                f32 dz;
                f32 len;

                dx = pl[i]->posX - work->posX;
                dz = pl[i]->posZ - work->posZ;
                len = sqrtf(dx * dx + dz * dz);
                if (len < 15.0f) {
                    work->posX = pl[i]->posX - 15.0f * (dx / len);
                    work->posZ = pl[i]->posZ - 15.0f * (dz / len);
                    hit++;
                }
            }
        }
        work->bumpTimer = hit != 0 ? work->bumpTimer + 1 : 0;
        work->posX = (work->posX < -105.0f) ? -105.0f : ((work->posX > 105.0f) ? 105.0f : work->posX);
        work->posZ = (work->posZ < -80.0f) ? -80.0f : ((work->posZ > 80.0f) ? 80.0f : work->posZ);
        for (i = 0; i < 3; i++) {
            f32 cx;
            f32 cz;
            f32 r;
            f32 dx;
            f32 dz;
            f32 len;

            if (i == 0) {
                cx = 0.0f;
                cz = -60.0f;
                r = 22.5f;
            } else {
                cx = work->posX;
                cz = work->posZ;
                r = (i == 1) ? 10 : 2;
                if (i == 1) {
                    cx = (cx < -20.0f) ? -20.0f : ((cx > 20.0f) ? 20.0f : cx);
                    cz = (cz < -100.0f) ? -100.0f : ((cz > -57.0f) ? -57.0f : cz);
                } else {
                    cx = (cx < -37.0f) ? -37.0f : ((cx > 37.0f) ? 37.0f : cx);
                    cz = (cz < -100.0f) ? -100.0f : ((cz > -63.0f) ? -63.0f : cz);
                }
            }
            dx = cx - work->posX;
            dz = cz - work->posZ;
            len = sqrtf(dx * dx + dz * dz);
            if (len < 7.5f + r && len != 0.0f) {
                work->posX = cx - (7.5f + r) * (dx / len);
                work->posZ = cz - (7.5f + r) * (dz / len);
            }
        }
        if (lbl_1_bss_8260 >= 0x3EE || (lbl_1_bss_8260 == 0x3ED && lbl_1_bss_0 >= 60.0f)) {
            work->posY += 0.2f;
        }
        work->posY = (work->posY > 3.0f) ? 3.0f : work->posY;
        Hu3DModelPosSet(lbl_1_bss_8268->mdlId[work->idx + 0xD], work->posX, 61.0f + work->posY, work->posZ);
        if (work->state == 2 && btnA != 0.0f) {
            for (i = 0; i < 0x36; i++) {
                if (lbl_1_bss_8374[i].x - 12.5f <= work->posX && work->posX <= 12.5f + lbl_1_bss_8374[i].x
                    && lbl_1_bss_8374[i].z - 12.5f <= work->posZ && work->posZ <= 12.5f + lbl_1_bss_8374[i].z) {
                    break;
                }
            }
            work->target = i;
            work->shockTimer = 0;
        }
    }
    if (work->shockTimer >= 0) {
        if (work->shockTimer == 0) {
            Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[work->idx + 0x11], 1);
            Hu3DMotionTimeSet(lbl_1_bss_8268->mdlId[work->idx + 0x11], 0.0f);
        }
        Hu3DModelPosSet(lbl_1_bss_8268->mdlId[work->idx + 0x11], work->posX, 61.0f, work->posZ);
        if (work->shockTimer >= 0x1E) {
            work->shockTimer = -1;
            Hu3DModelAttrSet(lbl_1_bss_8268->mdlId[work->idx + 0x11], 1);
        } else {
            work->shockTimer++;
        }
    }
    {
        s32 a = 0;
        s32 b = 0;
        s32 c = 0;
        s32 d = 0;

        if (work->state == 2 && stickX != 0.0f) {
            d = 1;
        }
        if (d != 0 && stickY != 0.0f) {
            c = 1;
        }
        if (c != 0 && oldX != work->posX) {
            b = 1;
        }
        if (b != 0 && oldZ != work->posZ) {
            a = 1;
        }
        work->dustWait -= a;
    }
    if (work->dustWait <= 0) {
        for (i = 0; i < 0x1E; i++) {
            if (work->dustTime[i] < 0) {
                work->dustTime[i] = 0;
                work->dustX[i] = (work->posX + 6.0f * ((f32)rand8() / 255.0f)) - 3.0f;
                work->dustY[i] = 5.0f + (61.0f + 2.0f * ((f32)rand8() / 255.0f));
                work->dustZ[i] = (work->posZ + 6.0f * ((f32)rand8() / 255.0f)) - 3.0f;
                work->dustAlpha[i] = 0xFF;
                break;
            }
        }
        work->dustWait = (rand8() % 5) + 2;
    }
    for (i = 0; i < 0x1E; i++) {
        if (work->dustTime[i] >= 0) {
            f32 sc;

            if (work->dustTime[i] >= 0x28) {
                work->dustTime[i] = -1;
            } else {
                work->dustTime[i]++;
            }
            work->dustY[i] -= 0.125f;
            work->dustAlpha[i] = (work->dustY[i] < 3.0f) ? 192.0f * (work->dustY[i] / 3.0f) : 192.0f;
            if (work->dustTime[i] < 0x14) {
                sc = 1.0f;
            } else {
                sc = (f32)(0x28 - work->dustTime[i]) / 20.0f;
            }
            work->dustScale[i] = sc * (3.5 * (0.25 + 0.75 * ((f32)rand8() / 255.0f)));
        }
    }
    {
        f32 outerA[2][10] = {
            { 10.0f, 10.0f, 15.0f, 0.0f, 0.0f, 15.0f, 0.0f, 8.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 5.0f, -3.0f, 0.0f, 5.0f, 0.0f, 22.0f, 0.0f, 9.0f },
        };
        f32 outerB[2][10] = {
            { 0.0f, 0.0f, 0.0f, 0.0f, 15.0f, 0.0f, 15.0f, 10.0f, 0.0f, 10.0f },
            { 0.0f, 0.0f, 5.0f, -3.0f, 0.0f, 5.0f, 0.0f, -8.0f, 0.0f, 9.0f },
        };

        model = &Hu3DData[obj->mdlId[0]];
        if (model->motIdShift != -1) {
            blend = model->motShiftWork.time / model->motShiftWork.end;
            if (model->motId == obj->mtnId[1]) {
                blend = 1.0f - blend;
            }
            if (model->motId != obj->mtnId[1] && model->motIdShift != obj->mtnId[1]) {
                blend = 0.0f;
            }
        } else {
            blend = (model->motId == obj->mtnId[1]) ? 1 : 0;
        }
        obj->trans.x = lbl_1_data_74[work->idx][0] + ((f32)(((work->idx % 2) == 1) ? -1 : 1) * (blend * outerA[((work->idx / 2) == 1) ? 1 : 0][work->motion]));
        obj->trans.z = lbl_1_data_74[work->idx][2] + (blend * outerB[((work->idx / 2) == 1) ? 1 : 0][work->motion]);
    }
}

// NONMATCHING: compiler puts the 0.5f constant on the left of fmuls, original has it on the right
f32 fn_1_2D68(f32 t, f32 accel, f32 cruise, f32 decel)
{
    f32 total;
    f32 ret;
    f32 ret2;
    f32 ret3;

    total = (decel / 2.0f) + ((accel / 2.0f) + cruise);
    if (t < accel) {
        ret = (((1.0f + t) / 2.0f * t) / accel) / total;
    } else {
        if (t < accel + cruise) {
            ret2 = ((((1.0f + accel) / 2.0f * accel) / accel) / total) + ((t - accel) / total);
        } else {
            if (t < ((decel + (accel + cruise)) - 1.0f)) {
                ret3 = 1.0f - ((((1.0f + (((decel + (accel + cruise)) - t) - 1.0f)) / 2.0f * ((((decel + (accel + cruise)) - 1.0f) - t) - 1.0f)) / (decel - 1.0f)) / total);
            } else {
                ret3 = 1.0f;
            }
            ret2 = ret3;
        }
        ret = ret2;
    }
    return ret;
}

// NONMATCHING: local variable register assignment / frame size not matched
void fn_1_2F2C(s32 level, s32 round)
{
    s32 variant = rand8() % 3;
    s32 order[12] = { 0 };
    s32 used[12] = { 0 };
    s32 budget[3][3][12] = {
        { { 3, 3, 3, 3, 3, 6, 6, 6, 6, 5, 5, 5 }, { 3, 3, 3, 3, 3, 9, 8, 7, 5, 4, 4, 2 }, { 3, 3, 3, 3, 3, 12, 7, 6, 5, 4, 4, 1 } },
        { { 2, 2, 2, 2, 2, 2, 2, 8, 8, 8, 8, 8 }, { 2, 2, 2, 2, 2, 2, 2, 12, 11, 8, 5, 4 }, { 2, 2, 2, 2, 2, 2, 2, 10, 9, 8, 7, 6 } },
        { { 1, 1, 1, 1, 1, 1, 1, 1, 12, 12, 11, 11 }, { 1, 1, 1, 1, 1, 1, 1, 1, 20, 15, 8, 3 }, { 1, 1, 1, 1, 1, 1, 1, 1, 15, 15, 10, 6 } },
    };
    s32 colCnt[9] = { 0 };
    s32 cell[9][6] = { 0 };
    s32 grid[11][9] = { 0 };
    s32 i;
    s32 idx;
    s32 j;
    s32 k;
    s32 v;
    s32 sub;
    s32 gx;
    s32 gz;
    s32 gx2;
    s32 gz2;
    s32 t;
    s32 swapTmp;

    for (i = 0; i < 0xB; i++) {
        for (j = 0; j < 9; j++) {
            grid[i][j] = -1;
        }
    }
    for (i = 0; i < 0xC; i++) {
        do {
            j = rand8();
        } while (j >= 0xFC || used[j % 12] != 0 || (i == 0 && j % 12 == lbl_1_data_6C));
        j = j % 12;
        order[i] = j;
        used[j] = 1;
    }
    lbl_1_data_6C = order[0];
    for (i = 0, v = 0; i < 0x36; i++) {
        do {
            j = rand8();
        } while (j >= 0xFC || colCnt[j % 9] >= 6);
        j = j % 9;
        do {
            sub = rand8();
        } while (sub >= 0xFC || cell[j][sub % 6] >= 1);
        sub = sub % 6;
        idx = sub + j * 6;
        colCnt[j]++;
        cell[j][sub]++;
        lbl_1_bss_8374[idx].val = v;
        grid[(s32)(1.0f + (4.0f + (lbl_1_bss_8374[idx].x / 25.0f)))][(s32)(1.0f + (3.0f + (lbl_1_bss_8374[idx].z / 25.0f)))] = v;
        budget[level][variant][v]--;
        if (v == 0) {
            lbl_1_bss_81B8[budget[level][variant][v]] = idx;
        }
        v += budget[level][variant][v] <= 0;
    }
    for (i = 0; i < 3 - level; i++) {
        t = lbl_1_bss_81B8[i];
        gx = (s32)(1.0f + (4.0f + (lbl_1_bss_8374[t].x / 25.0f)));
        gz = (s32)(1.0f + (3.0f + (lbl_1_bss_8374[t].z / 25.0f)));
        if (lbl_1_bss_8374[t].val == grid[gx - 1][gz] || lbl_1_bss_8374[t].val == grid[gx + 1][gz]
            || lbl_1_bss_8374[t].val == grid[gx][gz - 1] || lbl_1_bss_8374[t].val == grid[gx][gz + 1]) {
            do {
                do {
                    k = rand8();
                } while (k == t || k >= 0xD8);
                k = k % 54;
            } while (lbl_1_bss_8374[k].val == lbl_1_bss_8374[t].val);
            k = k % 54;
            gx2 = (s32)(1.0f + (4.0f + (lbl_1_bss_8374[k].x / 25.0f)));
            gz2 = (s32)(1.0f + (3.0f + (lbl_1_bss_8374[k].z / 25.0f)));
            swapTmp = lbl_1_bss_8374[k].val;
            lbl_1_bss_8374[k].val = lbl_1_bss_8374[t].val;
            lbl_1_bss_8374[t].val = swapTmp;
            lbl_1_bss_81B8[i] = k;
            swapTmp = grid[gx2][gz2];
            grid[gx2][gz2] = grid[gx][gz];
            grid[gx][gz] = swapTmp;
            i = 0;
        }
    }
    for (i = 0; i < 0x36; i++) {
        lbl_1_bss_8374[i].sym[level] = order[lbl_1_bss_8374[i].val];
        if (lbl_1_bss_8374[i].anim[round % 2] != -1) {
            Hu3DAnimKill(lbl_1_bss_8374[i].anim[round % 2]);
        }
        lbl_1_bss_8374[i].anim[round % 2] = Hu3DAnimCreate(lbl_1_bss_8210[order[lbl_1_bss_8374[i].val]], lbl_1_bss_8268->mdlId[i + 0x15], (round % 2 == 0) ? "m535_omote" : "m535_ura");
    }
}

s32 lbl_1_data_C8[3][64][64] = { 0 };
s32 lbl_1_data_C0C8 = -1;
s32 lbl_1_data_C0CC[6][6] = { 0 };
s32 lbl_1_data_C15C[4] = { 0, 0, 0, 0 };

// VARS OK: j/k roles are identical to the original (row j, column k); the flagged pair comes from the four neighbour
// loads of the wave update being issued in a different order (original: [j+1],[k+1],[j-1],[k-1]; same sum tree).
// NONMATCHING: the original frame is 0x10 bytes larger (two extra double/int-to-float temp slots below the block-local const arrays), so every
// stack offset above 0x80 is shifted; the f17 temp for the MotionTime compare now matches (compare is written without a maxTime local)
void fn_1_39A8(OMOBJ *obj)
{
    M535Work *pl[4];
    s32 i;
    s32 j;
    s32 k;
    s32 cur;
    s32 prev;
    s32 prev2;
    s32 total;
    s32 flip;
    s32 sub;
    s32 m;
    s32 gx;
    s32 gz;
    s32 limit;
    s32 tmp;

#ifdef TARGET_PC
    total = 0; // ORIGINAL BUG: total is read below even when the water-update block did not run (uninitialised)
#endif
    for (i = 0; i < 4; i++) {
        pl[i] = lbl_1_bss_826C[i]->data;
    }
    if (Hu3DMotionTimeGet(lbl_1_bss_8268->mdlId[7]) >= Hu3DMotionMaxTimeGet(lbl_1_bss_8268->mdlId[7])) {
        Hu3DModelAttrSet(lbl_1_bss_8268->mdlId[7], 1);
        Hu3DModelAttrSet(lbl_1_bss_8268->mdlId[4], 0x40000002);
        Hu3DMotionTimeSet(lbl_1_bss_8268->mdlId[7], 0.0f);
    }
    if (lbl_1_data_70 == 1 || lbl_1_data_70 == -1) {
        s32 sum;

        sum = 0;
        if (lbl_1_data_70 == -1) {
            lbl_1_data_70 = 0;
        }
        if (lbl_1_data_C0C8 == -1) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 0x40; j++) {
                    for (k = 0; k < 0x40; k++) {
                        lbl_1_data_C8[i][j][k] = (k == 0 || j == 0 || k == 0x3F || j == 0x3F) ? 0 : 1;
                    }
                }
            }
            for (j = 0; j < 6; j++) {
                for (k = 0; k < 6; k++) {
                    f32 half = 2.5f;
                    f32 dx = k - half;
                    f32 dz = j - half;
                    f32 len = sqrtf(dx * dx + dz * dz);
                    f64 v;

                    if (len < half) {
                        v = 256.0 * (64.0 * ((1.0 + cos((3.141592653589793 * (f64)(180.0f * (len / half))) / 180.0)) / 2.0));
                    } else {
                        v = 0.0;
                    }
                    lbl_1_data_C0CC[j][k] = (s32)v;
                }
            }
            for (i = 0; i < 0x1000; i++) {
                gx = i % 64;
                gz = i / 64;
                lbl_1_bss_4170[i] = (i % 4) + (((i / 16) * 4) % 64);
                lbl_1_bss_170[i] = ((i / 4) % 4) + ((((i / 16) * 4) / 64) * 4);
            }
        }
        lbl_1_data_C0C8++;
        lbl_1_data_C0C8 %= 3;
        prev = (lbl_1_data_C0C8 + 2) % 3;
        prev2 = (lbl_1_data_C0C8 + 1) % 3;
        for (j = 1; j < 0x3F; j++) {
            for (k = 1; k < 0x3F; k++) {
                if (lbl_1_data_C8[lbl_1_data_C0C8][j][k] > 0) {
                    s32 v = ((lbl_1_data_C8[prev][j - 1][k] + (lbl_1_data_C8[prev][j][k - 1] + lbl_1_data_C8[prev][j][k + 1] + lbl_1_data_C8[prev][j + 1][k])) / 2) - lbl_1_data_C8[prev2][j][k];

                    lbl_1_data_C8[lbl_1_data_C0C8][j][k] = (v < 1) ? 1 : ((v > 0xFFFF) ? 0xFFFF : v);
                }
                sum += lbl_1_data_C8[lbl_1_data_C0C8][j][k] >> 8;
            }
        }
        for (i = -lbl_1_bss_18; i < ((lbl_1_bss_8260 == 0x3EF && lbl_1_bss_8254 == 600) ? 0xF : ((lbl_1_bss_8260 == 0x3EF) ? 1 : 0)); i++) {
            s32 px;
            s32 pz;
            f32 fpx;
            f32 fpz;
            f32 amp;
            f64 scale;
            f32 range;

            if (i == -1) {
                fpx = 64.0f * lbl_1_bss_81CC;
            } else {
                fpx = rand8() % 64;
            }
            px = fpx;
            if (i == -1) {
                fpz = 64.0f * lbl_1_bss_81C8;
            } else {
                fpz = rand8() % 64;
            }
            pz = fpz;
            {
                f32 rangeTbl[3] = { 4.0f, 5.0f, 6.0f };

                range = (600.0f * rangeTbl[lbl_1_bss_1C]) / 10.0f;
            }
            amp = (i == -1) ? lbl_1_bss_81C4 : (((f32)lbl_1_bss_8254 > (600.0f - range)) ? (3.0f * ((f32)lbl_1_bss_8254 - (600.0f - range))) / range : 0.0f);
            if (amp > 2.5) {
                scale = 3.0;
            } else if (amp > 1.75) {
                scale = 1.0 + (2.0 * (((f64)amp - 1.75) / 0.75));
            } else {
                scale = (f64)amp / 1.75;
            }
            amp = scale;
            for (j = 0; j < 6; j++) {
                for (k = 0; k < 6; k++) {
                    gx = k + (px - 3);
                    gz = j + (pz - 3);
                    if (gx > 0 && gx < 0x3F && gz > 0 && gz < 0x3F && lbl_1_data_C8[lbl_1_data_C0C8][gz][gx] > 0) {
                        tmp = (s32)((f32)lbl_1_data_C8[lbl_1_data_C0C8][gz][gx] + (amp * (f32)lbl_1_data_C0CC[j][k]));
                        lbl_1_data_C8[lbl_1_data_C0C8][gz][gx] = (tmp < 1) ? 1 : ((tmp > 0xFFFF) ? 0xFFFF : tmp);
                    }
                }
            }
        }
        if (lbl_1_bss_8260 >= 0x3EF) {
            lbl_1_bss_14 = (lbl_1_bss_14 < 4) ? 0 : lbl_1_bss_14 - 4;
        }
        total = sum;
        lbl_1_bss_28[0] = (f32)(u32)sum / 64.0f / 64.0f;
        sum = (u32)sum / 3 / 64 / 64 - 3;
        for (i = 0; i < 0x1000; i++) {
            lbl_1_bss_81D0[i * 2] = 0x80 - ((lbl_1_data_C8[lbl_1_data_C0C8][lbl_1_bss_170[i]][lbl_1_bss_4170[i]] >> 8) >> 2);
            lbl_1_bss_81D0[i * 2 + 1] = 0x80 - ((u32)((lbl_1_data_C8[lbl_1_data_C0C8][lbl_1_bss_170[i]][lbl_1_bss_4170[i]] >> 8) >> 2) >> 2);
        }
    }
    if (lbl_1_bss_8284[8].aux != -1) {
        limit = (lbl_1_bss_8260 == 0x3EF) ? 0x12C0 : 0x1770;
        if (total < limit || lbl_1_data_70 != 1) {
            if (lbl_1_bss_8284[8].aux != -1) {
                HuAudFXStop(lbl_1_bss_8284[8].aux);
                lbl_1_bss_8284[8].aux = -1;
            }
            if (lbl_1_bss_8284[9].count < 3) {
                lbl_1_bss_8284[9].val[lbl_1_bss_8284[9].count] = 0.0f;
                lbl_1_bss_8284[9].count++;
            }
        }
    }
    if (lbl_1_data_70 != 0) {
        Hu3DModelAttrSet(*lbl_1_bss_826C[2]->mdlId, 1);
        Hu3DModelAttrSet(*lbl_1_bss_826C[3]->mdlId, 1);
    } else {
        Hu3DModelAttrReset(*lbl_1_bss_826C[2]->mdlId, 1);
        Hu3DModelAttrReset(*lbl_1_bss_826C[3]->mdlId, 1);
    }
    flip = rand8() % 2;
    sub = rand8() % 2;
    for (i = 0; i < 4; i++) {
        m = sub + (flip * 2);
        flip = ((i % 2) == 1) ? 1 - flip : flip;
        sub = 1 - sub;
        if (pl[m]->target != -1 && pl[m]->state == 2) {
            for (j = 1; j < 4; j++) {
                if (pl[m]->target != pl[(m + j) % 4]->target || pl[(m + j) % 4]->state == 2) {
                    continue;
                }
                break;
            }
            Hu3DModelAttrReset(obj->mdlId[m + 0xD], 0x40000002);
            if (j < 4 || pl[m]->target == 0x36 || lbl_1_bss_8374[pl[m]->target].val != 0) {
                pl[m]->state = 3;
                Hu3DMotionSet(obj->mdlId[m + 0xD], obj->mtnId[1]);
                omVibrate(pl[m]->playerNo, 0xC, 4, 2);
                if (lbl_1_bss_8284[5].count < 3) {
                    lbl_1_bss_8284[5].val[lbl_1_bss_8284[5].count] = pl[m]->posX / 110.0f;
                    lbl_1_bss_8284[5].count++;
                }
            } else {
                pl[m]->state = 5;
                Hu3DMotionSet(obj->mdlId[m + 0xD], obj->mtnId[0]);
                omVibrate(pl[m]->playerNo, 0xC, 6, 6);
                if (lbl_1_bss_8284[4].count < 3) {
                    lbl_1_bss_8284[4].val[lbl_1_bss_8284[4].count] = pl[m]->posX / 110.0f;
                    lbl_1_bss_8284[4].count++;
                }
            }
            pl[m]->timer = 0;
        }
    }
    lbl_1_bss_18 = 0;
    if (lbl_1_data_68 != -1) {
        f32 zoomTbl[3] = { 500.0f, 1100.0f, 210.0f };
        f32 centerYTbl[3] = { 70.0f, 115.0f, 140.0f };
        f32 rotXTbl[3] = { -66.0f, -11.5f, -50.0f };
        s32 camTbl[3][2] = { { 1, 2 }, { 2, 0 }, { 0, 1 } };
        s32 timeTbl[3][3] = { { 35, 35, 50 }, { 15, 2, 40 }, { 10, 30, 50 } };
        f32 accel;
        f32 cruise;
        f32 decel;
        f32 t;
        f32 ease;
        f32 inv;

        lbl_1_bss_10++;
        decel = timeTbl[lbl_1_data_68][2];
        cruise = timeTbl[lbl_1_data_68][1];
        accel = timeTbl[lbl_1_data_68][0];
        t = lbl_1_bss_10;
        ease = fn_1_2D68(t, accel, cruise, decel);
        inv = 1.0f - ease;
        for (i = 0; i < 2; i++) {
            CZoomM[i] = (inv * zoomTbl[camTbl[lbl_1_data_68][0]]) + (ease * zoomTbl[camTbl[lbl_1_data_68][1]]);
            CenterM[i].y = (inv * centerYTbl[camTbl[lbl_1_data_68][0]]) + (ease * centerYTbl[camTbl[lbl_1_data_68][1]]);
            CRotM[i].x = (inv * rotXTbl[camTbl[lbl_1_data_68][0]]) + (ease * rotXTbl[camTbl[lbl_1_data_68][1]]);
        }
        if (lbl_1_bss_10 >= (s32)(timeTbl[lbl_1_data_68][0] + (timeTbl[lbl_1_data_68][1] + timeTbl[lbl_1_data_68][2]))) {
            lbl_1_data_68 = -1;
            lbl_1_bss_10 = 0;
        }
    }
    DCFlushRange(lbl_1_bss_81D0, lbl_1_bss_81D4);
}

#define M535_EVT_PUSH(k, v) \
    if (lbl_1_bss_8284[k].count < 3) { \
        lbl_1_bss_8284[k].val[lbl_1_bss_8284[k].count] = (v); \
        lbl_1_bss_8284[k].count++; \
    }

// NONMATCHING: register allocation (loop var in r31, f17-f31 saved) not matched; also struct-stride (slwi 3 vs slwi 1+2) and mod-2 idiom (srwi/xor/subf) in case 0x3F1, and 2 branch targets near the end of case 0x3F0 differ. Logic equal.
void fn_1_53F8(OMOBJ *obj)
{
    M535Work *pl[4];
    s32 i;
    s32 j;
    s32 cnt;
    s32 k;
    s32 m;
    s32 id;

    lbl_1_bss_4[0]++;
    for (i = 0; i < 4; i++) {
        pl[i] = lbl_1_bss_826C[i]->data;
    }
    for (i = 0; i < 0xC; i++) {
        s32 seTbl[12] = { 1987, 1988, 1989, 1990, 1991, 1992, 1993, 1994, 1995, 1996, 1997, 1998 };

        if (lbl_1_bss_8284[i].count > 3) {
            lbl_1_bss_8284[i].count = 3;
        }
        if (lbl_1_bss_8284[i].count > 0 && seTbl[i] != -1) {
            id = HuAudFXPlay(seTbl[i]);
            lbl_1_bss_8284[i].aux = id;
            HuAudFXPanning(id,(s16)(0.5 + (f64)(64.0f + (32.0f * lbl_1_bss_8284[i].val[lbl_1_bss_8284[i].count - 1]))));
            lbl_1_bss_8284[i].count--;
        }
    }
    if (omSysExitReq != 0 && WipeCheckEnd() == 0 && lbl_1_bss_C == 0) {
        HuAudFadeOut(1000);
        lbl_1_data_64 = 1;
        lbl_1_bss_C = 1;
    }
    switch (lbl_1_bss_8260) {
        case 0x3E8:
            lbl_1_bss_0 += 1.0f;
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_8260++;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            return;
        case 0x3E9:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 20.0f) {
                for (j = 0; j < 4; j++) {
                    Hu3DMotionShiftSet(*lbl_1_bss_826C[j]->mdlId, lbl_1_bss_826C[j]->mtnId[1], (f32)lbl_1_data_4C[1], (f32)lbl_1_data_48[1], (lbl_1_data_44[1] != 0) ? 0 : 0x40000001);
                }
                lbl_1_data_68 = 0;
            }
            if (lbl_1_bss_0 >= 70.0f) {
                lbl_1_bss_8260++;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3EA:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 1.0f) {
                Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[4], 1);
                Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[4], 0x40000002);
                Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[5], 0x40000002);
                M535_EVT_PUSH(0, 0.0f);
                M535_EVT_PUSH(10, 0.0f);
                for (j = 0; j < 0x36; j++) {
                    lbl_1_bss_8374[j].y = 70.0f;
                }
            }
            if (lbl_1_bss_0 >= 106.0f) {
                lbl_1_bss_8260++;
                lbl_1_bss_0 = 0.0f;
                lbl_1_data_70 = 1;
                return;
            }
            break;
        case 0x3EB:
            if (lbl_1_bss_0 == 15.0f) {
                lbl_1_data_68 = 1;
                for (j = 0; j < 4; j++) {
                    m = 0;
                    Hu3DMotionShiftSet(*lbl_1_bss_826C[j]->mdlId, lbl_1_bss_826C[j]->mtnId[m], (f32)lbl_1_data_4C[m], (f32)lbl_1_data_48[m], (lbl_1_data_44[m] != 0) ? 0 : 0x40000001);
                }
            }
            cnt = 0;
            if ((s32)lbl_1_bss_0 < 0x36) {
                f32 y;
                f32 vy;

                k = 0x35 - (s32)lbl_1_bss_0;
                if (k == 0x35) {
                    M535_EVT_PUSH(1, 0.0f);
                }
                Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[k + 0x15], 1);
                Hu3DModelShadowMapObjReset(lbl_1_bss_8268->mdlId[k + 0x15]);
                Hu3DModelShadowDispOn(lbl_1_bss_8268->mdlId[k + 0x15]);
                lbl_1_bss_8374[k].timer = 1;
                y = lbl_1_bss_8374[k].y;
                lbl_1_bss_8374[k].vy = vy = 10.0f;
                lbl_1_bss_8374[k].dur = 0;
                while (y > 61.0f || vy > 0.0f) {
                    y += vy;
                    vy -= 0.5f;
                    lbl_1_bss_8374[k].dur++;
                }
                lbl_1_bss_18 = 1;
                lbl_1_bss_81C4 = 0.6f;
                lbl_1_bss_81CC = 0.5 + (0.125 * (f64)((2.0f * ((f32)rand8() / 255.0f)) - 1.0f));
                lbl_1_bss_81C8 = 0.5 + (0.125 * (f64)((2.0f * ((f32)rand8() / 255.0f)) - 1.0f));
                lbl_1_bss_8374[k].startX = 18.0 * (((f64)lbl_1_bss_81CC - 0.5) / 0.5);
                lbl_1_bss_8374[k].startZ = -60.0 + (18.0 * (((f64)lbl_1_bss_81C8 - 0.5) / 0.5));
            }
            lbl_1_bss_0 += 1.0f;
            for (j = 0; j < 0x36; j++) {
                if (lbl_1_bss_8374[j].timer > 0) {
                    f32 t = (f32)lbl_1_bss_8374[j].timer / (f32)lbl_1_bss_8374[j].dur;
                    f32 inv = 1.0f - t;

                    if (t <= 1.0f) {
                        f32 sc;

                        lbl_1_bss_8374[j].y += lbl_1_bss_8374[j].vy;
                        if (t == 1.0f) {
                            lbl_1_bss_8374[j].y = 61.0f;
                            Hu3DModelShadowDispOff(lbl_1_bss_8268->mdlId[j + 0x15]);
                            Hu3DModelShadowMapSet(lbl_1_bss_8268->mdlId[j + 0x15]);
                            if (j == 0x35) {
                                M535_EVT_PUSH(2, 0.0f);
                            }
                            if (j == 0 && lbl_1_bss_8284[10].aux != -1) {
                                HuAudFXStop(lbl_1_bss_8284[10].aux);
                                lbl_1_bss_8284[10].aux = -1;
                            }
                        }
                        lbl_1_bss_8374[j].vy -= 0.5f;
                        Hu3DModelPosSet(lbl_1_bss_8268->mdlId[j + 0x15], (t * lbl_1_bss_8374[j].x) + (inv * lbl_1_bss_8374[j].startX), lbl_1_bss_8374[j].y,
                                        (t * lbl_1_bss_8374[j].z) + (inv * lbl_1_bss_8374[j].startZ));
                        sc = 0.25 + (0.75 * (f64)t);
                        Hu3DModelScaleSet(lbl_1_bss_8268->mdlId[j + 0x15], sc, sc, sc);
                        lbl_1_bss_8374[j].timer++;
                        cnt++;
                    }
                }
            }
            if (cnt == 0) {
                lbl_1_bss_8260++;
                lbl_1_bss_0 = 0.0f;
                for (j = 0; j < 4; j++) {
                    pl[j]->state = 2;
                }
                return;
            }
            break;
        case 0x3EC:
            cnt = 0;
            if (((s32)lbl_1_bss_0 % 10) == 2 && ((s32)lbl_1_bss_0 / 10) < 4) {
                f32 y;
                f32 vy;

                do {
                    k = rand8() % 4;
                } while (lbl_1_data_C15C[k] == 1);
                lbl_1_data_C15C[k] = 1;
                pl[k]->jumpTime = 1;
                y = pl[k]->jumpY;
                pl[k]->jumpVy = vy = 14.400001f;
                pl[k]->jumpDur = 0;
                while (y > 61.0f || vy >= 0.0f) {
                    y += vy;
                    vy -= 0.90000004f;
                    pl[k]->jumpDur++;
                }
                Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[k + 0xD], 1);
                lbl_1_bss_18 = 1;
                lbl_1_bss_81C4 = 1.75f;
                lbl_1_bss_81CC = 0.5f;
                lbl_1_bss_81C8 = 0.5f;
            }
            lbl_1_bss_0 += 1.0f;
            for (j = 0; j < 4; j++) {
                if (pl[j]->jumpTime > 0) {
                    f32 t = (f32)pl[j]->jumpTime / (f32)pl[j]->jumpDur;
                    f32 inv = 1.0f - t;

                    if (t <= 1.0f) {
                        f32 amp;
                        f32 px;

                        amp = (t < 0.45) ? (t / 0.45f) : 1.0f;
                        pl[j]->jumpY += pl[j]->jumpVy;
                        if (pl[j]->jumpTime == 3 && (lbl_1_data_C15C[0] + (lbl_1_data_C15C[1] + lbl_1_data_C15C[2] + lbl_1_data_C15C[3])) == 1) {
                            M535_EVT_PUSH(3, 0.0f);
                        }
                        if (pl[j]->jumpTime == pl[j]->jumpDur - 1) {
                            M535_EVT_PUSH(11, 0.0f);
                        }
                        if (t == 1.0f) {
                            pl[j]->jumpY = 61.0f;
                            omVibrate(pl[j]->playerNo, 0xC, 6, 6);
                        }
                        pl[j]->jumpVy -= 0.90000004f;
                        px = (-68.0f * inv) + (t * pl[j]->posZ) - ((f64)amp * (10.0 * sin((3.141592653589793 * (f64)(-600.0f * inv)) / 180.0)));
                        Hu3DModelPosSet(lbl_1_bss_8268->mdlId[j + 0xD], t * pl[j]->posX,
                                        (10.0f * amp) + ((f64)pl[j]->jumpY - ((f64)amp * (10.0 * cos((3.141592653589793 * (f64)(-600.0f * inv)) / 180.0)))), px);
                        Hu3DModelRotSet(lbl_1_bss_8268->mdlId[j + 0xD], -600.0f * inv, 0.0f, 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_8268->mdlId[j + 0xD], amp, amp, amp);
                        pl[j]->jumpTime++;
                        cnt++;
                    }
                }
            }
            if (cnt == 0 && ((s32)lbl_1_bss_0 / 10) >= 4) {
                lbl_1_bss_8260++;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3ED:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f && lbl_1_bss_825A < 0) {
                lbl_1_bss_825A = GameMesMgStartCreate();
            }
            if (lbl_1_bss_0 >= 5.0f && lbl_1_data_60 == -1) {
                lbl_1_data_60 = HuAudSStreamPlay(0x34);
            }
            if (lbl_1_bss_0 >= 30.0f && lbl_1_bss_0 <= 90.0f) {
                lbl_1_bss_14 = 255.0f * ((lbl_1_bss_0 - 30.0f) / 60.0f);
            }
            if (lbl_1_bss_0 >= 5.0f && GameMesStatGet(lbl_1_bss_825A) == 0 && lbl_1_bss_825A >= 0) {
                lbl_1_bss_8260++;
                lbl_1_bss_8254 = 0;
                lbl_1_bss_825A = -1;
                lbl_1_bss_0 = 0.0f;
                Hu3DModelAttrSet(lbl_1_bss_8268->mdlId[4], 1);
                return;
            }
            break;
        case 0x3EE:
            lbl_1_bss_0 += 1.0f;
            lbl_1_bss_8260++;
            lbl_1_bss_8254 = 0x258;
            lbl_1_bss_0 = 0.0f;
            lbl_1_bss_8258 = GameMesTimerCreate(lbl_1_bss_8254 / 60);
            GameMesPosSet(lbl_1_bss_8258, 288.0f, 64.0f);
            lbl_1_bss_24 = lbl_1_data_6C;
            Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[7], 0x40000002);
            Hu3DModelAttrReset(lbl_1_bss_8268->mdlId[7], 1);
            Hu3DMotionTimeSet(lbl_1_bss_8268->mdlId[7], 0.0f);
            if (lbl_1_bss_8284[8].count < 3) {
                lbl_1_bss_8284[8].val[lbl_1_bss_8284[8].count] = 0.0f;
                lbl_1_bss_8284[8].count++;
                return;
            }
            break;
        case 0x3EF:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_8258 != -1) {
                GameMesDispSet(lbl_1_bss_8258, 1, (lbl_1_bss_8254 + 0x3A) / 60);
            }
            lbl_1_bss_8254 -= lbl_1_bss_8254 > 0;
            cnt = (pl[0]->state == 5) + ((pl[1]->state == 5) + (pl[2]->state == 5) + (pl[3]->state == 5));
            if (lbl_1_bss_8254 <= 0 || cnt >= 3 - lbl_1_bss_1C) {
                lbl_1_bss_8260 = 0x3F0;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3F0:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 1.0f) {
                s32 n5;

                GameMesDispSet(lbl_1_bss_8258, 2, -1);
                for (j = 0; j < 4; j++) {
                    if (pl[j]->state != 5 && pl[j]->rank == 0) {
                        pl[j]->rank = 3 - lbl_1_bss_1C;
                    }
                }
                n5 = (pl[0]->state == 5) + ((pl[1]->state == 5) + (pl[2]->state == 5) + (pl[3]->state == 5));
                if (n5 <= 1) {
                    lbl_1_bss_825A = GameMesMgFinishCreate();
                    if (lbl_1_data_60 != -1) {
                        HuAudSStreamFadeOut(lbl_1_data_60, 0x64);
                    }
                    lbl_1_data_5C = 4;
                    for (j = 0; j < 4; j++) {
                        if (pl[j]->state == 5) {
                            lbl_1_data_5C = j;
                            break;
                        }
                    }
                } else {
                    lbl_1_bss_1C = 4 - n5;
                    lbl_1_bss_20++;
                }
            }
            if (lbl_1_bss_0 >= 30.0f && lbl_1_bss_0 <= 150.0f) {
                cnt = 0;
                for (j = 0; j < 4; j++) {
                    if (pl[j]->state != 5 && pl[j]->state != 4) {
                        f32 p = (lbl_1_bss_0 - 30.0f) / 90.0f;
                        f32 q = 1.0f - p;
                        f32 sq = (pl[j]->posX * pl[j]->posX) + ((-60.0f - pl[j]->posZ) * (-60.0f - pl[j]->posZ));
                        f32 len;
                        f32 nx;
                        f32 nz;
                        f32 dist;

                        len = sqrtf(sq);
                        nx = pl[j]->posX / len;
                        nz = (-60.0f - pl[j]->posZ) / len;
                        dist = len - (300.0f * ((lbl_1_bss_0 - 30.0f) / 120.0f));
                        if (lbl_1_bss_0 == 30.0f) {
                            omVibrate(pl[j]->playerNo, 0x14, 1, 0);
                            M535_EVT_PUSH(6, pl[j]->posX / 110.0f);
                        }
                        if (dist >= 0.0f) {
                            f32 d2 = (dist < 0.0f) ? 0.0f : dist;
                            f64 s1;
                            f64 s2;

                            p = 1.0f - (d2 / len);
                            q = 1.0f - p;
                            if (p < 0.5) {
                                s1 = sin((3.141592653589793 * (90.0 * ((f64)p / 0.5))) / 180.0);
                            } else {
                                s1 = 1.0;
                            }
                            Hu3DModelPosSet(lbl_1_bss_8268->mdlId[j + 0xD], q * pl[j]->posX, 61.0 + (30.0 * s1), (-60.0f * p) + (q * pl[j]->posZ));
                            if (p < 0.5) {
                                s2 =sin((3.141592653589793 * (90.0 * ((f64)p / 0.5))) / 180.0);
                            } else {
                                s2 = 1.0;
                            }
                            Hu3DModelRotSet(lbl_1_bss_8268->mdlId[j + 0xD], 10.0 + (10.0 * s2), -(180.0 * (atan2((f64)nx, (f64)nz) / 3.141592653589793)), 0.0f);
                            Hu3DModelScaleSet(lbl_1_bss_8268->mdlId[j + 0xD], 1.0f, 1.0f, 1.0f);
                            pl[j]->timerF = 0.0f;
                        } else {
                            pl[j]->timerF += 1.0f;
                            if (pl[j]->timerF == 20.0f) {
                                lbl_1_bss_18 = 1;
                                lbl_1_bss_81CC = lbl_1_bss_81C8 = 0.5f;
                                lbl_1_bss_81C4 = 1.5f;
                            }
                            if (pl[j]->timerF < 25.0f) {
                                p = pl[j]->timerF / 25.0f;
                                q = 1.0f - p;
                                Hu3DModelPosSet(lbl_1_bss_8268->mdlId[j + 0xD], 0.0f, 91.0f + (-30.0f * p), -60.0f);
                                Hu3DModelScaleSet(lbl_1_bss_8268->mdlId[j + 0xD], q, q, q);
                                Hu3DModelRotSet(lbl_1_bss_8268->mdlId[j + 0xD], 20.0f, (f64)(380.0f * p) +-(180.0 * (atan2((f64)nx, (f64)nz) / 3.141592653589793)), 0.0f);
                            } else {
                                Hu3DModelAttrSet(lbl_1_bss_8268->mdlId[j + 0xD], 1);
                                cnt++;
                            }
                        }
                    } else {
                        cnt++;
                    }
                }
                if (cnt >= 4) {
                    lbl_1_bss_0 = 150.0f;
                }
            }
            if (lbl_1_data_5C == -1 || GameMesStatGet(lbl_1_bss_825A) == 0) {
                if (lbl_1_bss_0 > (f32)(((lbl_1_data_5C == -1) ? 0xF : 0) + 0x96)) {
                    if (lbl_1_data_5C == -1) {
                        lbl_1_bss_8260++;
                        lbl_1_bss_0 = 0.0f;
                    } else {
                        s32 place;
                        s32 found;

                        lbl_1_bss_8260 = 0x3F2;
                        lbl_1_bss_0 = 0.0f;
                        lbl_1_data_68 = 2;
                        place = 0;
                        {
                            s32 rankNo[4] = { 0, 0, 0, 0 };

                            for (j = 0; j < 4; j++) {
                                found = 0;
                                for (k = 0; k < 4; k++) {
                                    if (j == pl[k]->rank) {
                                        rankNo[k] = place;
                                        found = 1;
                                    }
                                }
                                place += found;
                            }
                            for (j = 0; j < 4; j++) {
                                if (rankNo[0] == rankNo[1] && rankNo[0] == rankNo[2] && rankNo[0] == rankNo[3]) {
                                    GWMgCoinBonusSet(pl[j]->playerNo, 3);
                                } else {
                                    GWMgCoinBonusSet(pl[j]->playerNo, rankNo[j]);
                                }
                            }
                        }
                    }
                }
            }
            if (lbl_1_data_5C == -1 && lbl_1_bss_0 > 150.0f) {
                if (lbl_1_bss_0 <= 165.0f) {
                    for (j = 0; j < 4; j++) {
                        if (pl[j]->state == 5) {
                            Hu3DModelAttrSet(lbl_1_bss_8268->mdlId[j + 0xD], 0x40000002);
                            Hu3DMotionTimeSet(lbl_1_bss_8268->mdlId[j + 0xD], 15.0f - ((lbl_1_bss_0 - 30.0f) - 120.0f));
                        }
                    }
                    return;
                }
            }
            break;
        case 0x3F1: {
            f32 spots[4][2] = { { -25.0f, -38.0f }, { -10.0f, -27.0f }, { 10.0f, -27.0f }, { 25.0f, -38.0f } };
            s32 maxT;
            s32 curT;
            f32 tf;

            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 1.0f) {
                fn_1_2F2C(lbl_1_bss_1C, lbl_1_bss_20);
                M535_EVT_PUSH(7, 0.0f);
            }
            // ORIGINAL QUIRK: i is still 0xC from the first loop, so this reads model 0x21
            maxT = Hu3DMotionMaxTimeGet(lbl_1_bss_8268->mdlId[i + 0x15]);
            tf = (lbl_1_bss_0 >= 0.0f && lbl_1_bss_0 <= (f32)maxT) ? lbl_1_bss_0 : (f32)maxT;
            curT = tf;
            for (j = 0; j < 4; j++) {
                if (pl[j]->state == 5) {
                    f32 u = (f32)curT / (f32)maxT;
                    f32 inv = 1.0f - u;
                    f32 h = 1.0f - ((((u - 0.5f) * (u - 0.5f)) / 0.5f) / 0.5f);

                    Hu3DModelPosSet(lbl_1_bss_8268->mdlId[j + 0xD], (inv * pl[j]->posX) + (u * spots[j][0]), 61.0f + (70.0f * h),
                                    (inv * pl[j]->posZ) + (u * spots[j][1]));
                }
            }
            lbl_1_bss_14 = (255.0f * lbl_1_bss_0) / (f32)maxT;
            lbl_1_bss_14 = (lbl_1_bss_14 < 0) ? 0 : ((lbl_1_bss_14 > 0xFF) ? 0xFF : lbl_1_bss_14);
            k = (((s32)lbl_1_bss_20 % 2) == 0) ? maxT - curT : curT;
            for (j = 0; j < 0x36; j++) {
                Hu3DMotionTimeSet(lbl_1_bss_8268->mdlId[j + 0x15], (f32)k);
                if (lbl_1_bss_0 == 1.0f) {
                    Hu3DModelShadowMapObjReset(lbl_1_bss_8268->mdlId[j + 0x15]);
                    Hu3DModelShadowDispOn(lbl_1_bss_8268->mdlId[j + 0x15]);
                } else if (lbl_1_bss_0 == (f32)(maxT - 1)) {
                    Hu3DModelShadowDispOff(lbl_1_bss_8268->mdlId[j + 0x15]);
                    Hu3DModelShadowMapSet(lbl_1_bss_8268->mdlId[j + 0x15]);
                }
            }
            if (lbl_1_bss_0 == (f32)(maxT + 0x1E)) {
                lbl_1_bss_8260 = 0x3EE;
                lbl_1_bss_8254 = 0;
                lbl_1_bss_825A = -1;
                lbl_1_bss_0 = 0.0f;
                for (j = 0; j < 4; j++) {
                    if (pl[j]->state == 5) {
                        pl[j]->state = 2;
                        pl[j]->posX = spots[j][0];
                        pl[j]->posZ = spots[j][1];
                    } else {
                        pl[j]->state = 4;
                    }
                    pl[j]->timer = 0;
                }
                return;
            }
            break;
        }
        case 0x3F2:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f) {
                lbl_1_data_70 = 0;
            }
            if (lbl_1_bss_0 == 76.0f) {
                for (j = 0; j < 4; j++) {
                    s32 m = (lbl_1_data_5C == j) ? 2 : 3;

                    Hu3DMotionShiftSet(*lbl_1_bss_826C[j]->mdlId, lbl_1_bss_826C[j]->mtnId[m], (f32)lbl_1_data_4C[m], (f32)lbl_1_data_48[m], (lbl_1_data_44[m] != 0) ? 0 : 0x40000001);
                    if (lbl_1_data_5C == 4) {
                        CharFXPlay(pl[j]->charNo, 0x200);
                    }
                }
                if (lbl_1_data_5C != 4) {
                    HuAudSStreamPlay(0x79);
                } else {
                    HuAudSStreamPlay(0x7B);
                }
            }
            if (lbl_1_bss_0 >= 76.0f) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_data_5C == j || pl[j]->motion != 6 || pl[j]->idx < 2) {
                        lbl_1_bss_826C[j]->rot.y *= 0.8f;
                    }
                }
            }
            for (j = 0; j < 4; j++) {
                if (lbl_1_data_5C == 4 || lbl_1_data_5C == j / 2) {
                    pl[j]->state = (pl[j]->state == 7) ? 9 : pl[j]->state;
                }
            }
            if (286.0f < lbl_1_bss_0 && lbl_1_bss_C == 0) {
                lbl_1_bss_825A = -1;
                lbl_1_bss_C = 1;
                return;
            }
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", lbl_1_bss_8260);
            break;
    }
}

// NONMATCHING: constant load order of 0.015625f differs inside the colour gradient loop
void fn_1_88F0(void)
{
    GXColor clearColor = { 0, 0, 0, 0 };
    s32 i;
    s32 b;
    s32 g;

    // ORIGINAL BUG: C_MTXOrtho writes a full 4x4 matrix into the 3x4 sized lbl_1_bss_D0 (overlaps lbl_1_bss_100, which is rewritten right after)
    C_MTXOrtho((void *)lbl_1_bss_D0, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection((void *)lbl_1_bss_D0, GX_ORTHOGRAPHIC);
    PSMTXIdentity((void *)lbl_1_bss_100);
    GXLoadPosMtxImm((void *)lbl_1_bss_100, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x82);
    for (i = 0; i < 0x40; i++) {
        b = 128.0 + (127.0 * cos((3.141592653589793 * (f64)(360.0f * ((f32)i / 64.0f))) / 180.0));
        g = 128.0 + (127.0 * cos((3.141592653589793 * (f64)(2.0f * (360.0f * ((f32)i / 64.0f)))) / 180.0));
        GXPosition3f32(0.0f, (f32)i / 480.0f, 0.0f);
        GXColor4u8(0, (u8)g, (u8)b, 0xFF);
        GXPosition3f32(0.1f, (f32)i / 480.0f, 0.0f);
        GXColor4u8(0, (u8)g, (u8)b, 0xFF);
    }
    GXPosition3f32(0.0f, (f32)i / 480.0f, 0.0f);
    GXColor4u8(0, (u8)g, (u8)b, 0xFF);
    GXPosition3f32(0.1f, (f32)i / 480.0f, 0.0f);
    GXColor4u8(0, (u8)g, (u8)b, 0xFF);
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    GXSetTexCopySrc(0, 0, 0x40, 0x40);
    GXSetTexCopyDst(0x40, 0x40, GX_CTF_GB8, GX_FALSE);
    GXSetCopyClear(clearColor, 0xFFFFFF);
    GXCopyTex(lbl_1_bss_81D0, GX_TRUE);
    DCFlushRange(lbl_1_bss_81D0, lbl_1_bss_81D4);
    GXPixModeSync();
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
}

// VARS OK: the flagged f26 is the first texcoord s value; the diff is only where the 0.5f constants are loaded (the
// original loads each one right before its multiply), no variable is swapped.
// NONMATCHING: constant load order in the texcoord expressions differs
void fn_1_8FD8(HU3DMODEL *model, Mtx mtx)
{
    f32 unusedA = 1.0f;
    f32 unusedB = 1.0f;
    f32 unusedC = 1.0f;
    f32 unusedD = 1.0f;
    f32 period = 60.0f;
    f32 phase = (f32)(lbl_1_bss_4[0] % (s32)period) / period;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    s32 i;
    s32 idx;
    s32 vtx;

    GXLoadPosMtxImm(mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ONE, GX_CC_A0, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    color.a = lbl_1_bss_14;
    GXSetTevColor(GX_TEVREG0, color);
    if (lbl_1_bss_8260 < 0x3EE) {
        idx = 0xC;
    } else {
        idx = lbl_1_bss_24;
    }
    HuSprTexLoad(espanim[esprite[lbl_1_bss_81DC[idx]].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXInitTexObj(&lbl_1_bss_90[1], lbl_1_bss_81D0, 0x40, 0x40, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXLoadTexObj(&lbl_1_bss_90[1], GX_TEXMAP1);
    GXInitTexObjLOD(&lbl_1_bss_90[1], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    {
    f32 indMtx[2][3] = { { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexMtx(GX_ITM_0, indMtx, 0);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    {
    f32 scl = -0.4f;
    f32 off = -0.05f;
    f32 fan[14][2] = {
        { 0.0f, 0.0f }, { 20.0f, 0.0f }, { 17.320507f, -10.0f }, { 9.999999f, -17.320509f }, { -0.000001f, -20.0f }, { -10.0f, -17.320509f }, { -17.320507f, -10.0f },
        { -19.999998f, 0.0f }, { -17.320505f, 10.0f }, { -9.999998f, 17.320509f }, { 0.000001f, 19.999998f }, { 10.0f, 17.320503f }, { 17.320507f, 10.0f }, { 20.0f, 0.0f },
    };
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 0xE);
    for (i = 0; i < 0xE; i++) {
        vtx = (i == 0) ? 0 : 0xD - (i - 1);
        GXPosition3f32(fan[vtx][0], 0.0f, fan[vtx][1]);
        GXTexCoord2f32(0.5f + ((fan[vtx][0] / 20.0f) / 2.0f) + (scl * ((lbl_1_bss_28[0] / 128.0f) + off) / 4.0f),
                       0.5f + ((fan[vtx][1] / 20.0f) / 2.0f) + (scl * ((lbl_1_bss_28[0] / 128.0f) + off)));
        GXTexCoord2f32(0.5f + ((fan[vtx][0] / 20.0f) / 2.0f) + (scl * ((lbl_1_bss_28[0] / 128.0f) + off) / 4.0f),
                       0.5f + ((fan[vtx][1] / 20.0f) / 2.0f) + (scl * ((lbl_1_bss_28[0] / 128.0f) + off)));
    }
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    }
    }
}

void fn_1_97AC(HU3DMODEL *model, Mtx mtx)
{
    Mtx m;

    Hu3DModelObjDrawInit();
    PSMTXTrans(m, 0.0f, 400.0f, 0.0f);
    PSMTXConcat(mtx, m, m);
    Hu3DModelObjDraw(lbl_1_bss_8268->mdlId[0x15], "test4-omote", m);
}

void fn_1_9830(HU3DMODEL *model, Mtx mtx)
{
    Mtx view;
    Mtx viewT;
    HuVecF corner[4] = { { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } };
    HuVecF out[4];
    HU3DCAMERA *cam;
    M535Work *work;
    s32 i;
    s32 n;

    for (i = 0; i < 0x10; i++) {
        if ((model->cameraBit & (1 << i)) != 0) {
            break;
        }
    }
    cam = &Hu3DCamera[i];
    C_MTXLookAt(view, &cam->pos, &cam->up, &cam->target);
    PSMTXTranspose(view, viewT);
    PSMTXMultVecArray(viewT, corner, out, 4);
    GXLoadPosMtxImm(mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_81D8].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_826C[i]->data;
        for (n = 0; n < 0x1E; n++) {
            HuVecF pos = { 0.0f, 0.0f, 0.0f };

            if (work->dustTime[n] >= 0) {
                s32 alpha;
                f32 sc;

                pos.x = work->dustX[n];
                pos.y = work->dustY[n];
                pos.z = work->dustZ[n];
                alpha = work->dustAlpha[n];
                sc = work->dustScale[n];
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(pos.x + (out[0].x * sc), pos.y + (out[0].y * sc), pos.z + (out[0].z * sc));
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)alpha);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(pos.x + (out[1].x * sc), pos.y + (out[1].y * sc), pos.z + (out[1].z * sc));
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)alpha);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(pos.x + (out[2].x * sc), pos.y + (out[2].y * sc), pos.z + (out[2].z * sc));
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)alpha);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(pos.x + (out[3].x * sc), pos.y + (out[3].y * sc), pos.z + (out[3].z * sc));
                GXColor4u8(0xFF, 0xFF, 0xFF, (u8)alpha);
                GXTexCoord2f32(0.0f, 1.0f);
                GXPixModeSync();
            }
        }
    }
}

void fn_1_9F2C(HU3DMODEL *model, Mtx *mtx)
{
    Mtx ident;
#ifdef TARGET_PC
    Mtx44 proj; /* C_MTXOrtho writes 4x4 (the decomp's Mtx overflows the stack frame on the host) */
#else
    Mtx proj; // ORIGINAL BUG: only a 3x4 buffer, C_MTXOrtho writes 4x4 (overwrites into ident's slot, ident is initialised right after)
#endif
    u8 r, g, bl;

    C_MTXOrtho((void *)proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection((void *)proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, 0);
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
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ZERO, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    r = 0xE3;
    g = 0xE0;
    bl = 0xDC;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(r, g, bl, 0xFF);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor4u8(r, g, bl, 0xFF);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXColor4u8(r, g, bl, 0xFF);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor4u8(r, g, bl, 0xFF);
    GXTexCoord2f32(0.0f, 1.0f);
}

// NONMATCHING: scratch register choice and 2 extra saved GPRs in the original not matched
void fn_1_A3C4(OMOBJ *obj)
{
    s32 order[4];
    s32 i;
    s32 t;
    s32 r;
    s32 r2;
    s32 x;
    s32 z;
    s32 y;
    s32 y2;
    s32 mdl;
    M535Work *work;

    i = 0;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0000, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 3);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000001);
    Hu3DModelCameraSet(obj->mdlId[i], 1);
    i = 1;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0001, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 3);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000001);
    Hu3DModelCameraSet(obj->mdlId[i], 1);
    Hu3DModelShadowMapSet(obj->mdlId[i]);
    i = 2;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0002, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 3);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000001);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    Hu3DModelShadowMapSet(obj->mdlId[i]);
    i = 3;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0003, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 3);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 0.0f, -60.0f);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    Hu3DModelShadowMapSet(obj->mdlId[i]);
    i = 4;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0004, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 3);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 0.0f, -60.0f);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000002);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    Hu3DModelAttrSet(obj->mdlId[i], 1);
    i = 5;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0005, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 3);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000002);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 0.0f, -60.0f);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    Hu3DModelShadowSet(obj->mdlId[i]);
    i = 6;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0006, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 5);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000001);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 69.0f, -60.0f);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    i = 7;
    obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0007, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[i], 5);
    Hu3DModelAttrSet(obj->mdlId[i], 0x40000002);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 0.0f, -60.0f);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    memset(lbl_1_bss_8374, 0, 0xBD0);
    {
    s32 cnt[9] = { 0 };
    s32 cell[9][6] = { 0 };
    for (i = 0; i < 0x36; i++) {
        do {
            r = rand8();
        } while (r >= 0xFC || cnt[r % 9] >= 6);
        r = r % 9;
        do {
            r2 = rand8();
        } while (r2 >= 0xFC || cell[r][r2 % 6] >= 1);
        r2 = r2 % 6;
        t = r2 + r * 6;
        cnt[r]++;
        cell[r][r2]++;
        if (t < 0x15) {
            x = ((t / 7) * 0x19) - 0x64;
        } else {
            if (t < 0x21) {
                y = (((t - 0x15) / 4) * 0x19) - 0x19;
            } else {
                y = (((t - 0x21) / 7) * 0x19) + 0x32;
            }
            x = y;
        }
        lbl_1_bss_8374[i].x = x;
        if (t < 0x15) {
            z = ((t % 7) * 0x19) - 0x4B;
        } else {
            if (t < 0x21) {
                y2 = ((t - 0x15) % 4) * 0x19;
            } else {
                y2 = (((t - 0x21) % 7) * 0x19) - 0x4B;
            }
            z = y2;
        }
        lbl_1_bss_8374[i].z = z;
        lbl_1_bss_8374[i].y = 70.0f + (0.125f * (f32)i);
        lbl_1_bss_8374[i].timer = 0;
        lbl_1_bss_8374[i].anim[0] = lbl_1_bss_8374[i].anim[1] = -1;
        mdl = i + 0x15;
        if (i == 0) {
            obj->mdlId[mdl] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0008, 0x10000000, HEAP_MODEL));
        } else {
            obj->mdlId[mdl] = Hu3DModelLink(obj->mdlId[0x15]);
        }
        Hu3DModelAttrSet(obj->mdlId[mdl], 0x40000002);
        Hu3DModelPosSet(obj->mdlId[mdl], 0.0f, lbl_1_bss_8374[i].y, -60.0f);
        Hu3DModelLayerSet(obj->mdlId[mdl], 3);
        Hu3DModelCameraSet(obj->mdlId[mdl], 2);
        Hu3DModelShadowSet(obj->mdlId[mdl]);
        Hu3DModelShadowDispOff(obj->mdlId[mdl]);
        Hu3DModelShadowMapSet(obj->mdlId[mdl]);
        Hu3DModelAttrSet(obj->mdlId[mdl], 1);
    }
    }
    i = 9;
    obj->mdlId[i] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_8FD8);
    Hu3DModelLayerSet(obj->mdlId[i], 4);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 69.0f, -60.0f);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    i = 0xB;
    obj->mdlId[i] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_9830);
    Hu3DModelLayerSet(obj->mdlId[i], 6);
    Hu3DModelCameraSet(obj->mdlId[i], 2);
    i = 0xC;
    obj->mdlId[i] = Hu3DHookFuncCreate(fn_1_9F2C);
    Hu3DModelLayerSet(obj->mdlId[i], 2);
    Hu3DModelCameraSet(obj->mdlId[i], 1);
    for (i = 0; i < 0xD; i++) {
        s32 dataNum[26] = {
            0x5D0019, 0x5D001A, 0x5D001B, 0x5D001C, 0x5D001D, 0x5D001E, 0x5D001F, 0x5D0020, 0x5D0021, 0x5D0022, 0x5D0023, 0x5D0024, 0,
            0x5D0025, 0x5D0026, 0x5D0027, 0x5D0028, 0x5D0029, 0x5D002A, 0x5D002B, 0x5D002C, 0x5D002D, 0x5D002E, 0x5D002F, 0x5D0030, 0x5D0031,
        };

        lbl_1_bss_8210[i] = HuDataSelHeapReadNum(dataNum[i], 0x10000000, HEAP_MODEL);
        lbl_1_bss_81DC[i] = espEntry(dataNum[i + 13], 0, 0);
        espDispOff(lbl_1_bss_81DC[i]);
    }
    lbl_1_bss_81D8 = espEntry(0x210001, 0, 0);
    espDispOff(lbl_1_bss_81D8);
    fn_1_2F2C(0, 0);
    for (i = 0; i < 0x36; i++) {
        Hu3DAnimCreate(lbl_1_bss_8210[rand8() % 12], lbl_1_bss_8268->mdlId[i + 0x15], "m535_ura");
    }
    {
        s32 used[4] = { 0 };

        for (i = 0; i < 4; i++) {
            s32 charMdl[13] = { 0x5D0009, 0x5D000A, 0x5D000B, 0x5D000C, 0x5D000D, 0x5D000E, 0x5D000F, 0x5D0010, 0x5D0011, 0x5D0012, 0x5D0013, 0x5D0014, 0x5D0015 };
            f32 startPos[4][2] = { { -25.0f, -38.0f }, { -10.0f, -27.0f }, { 10.0f, -27.0f }, { 25.0f, -38.0f } };

            work = lbl_1_bss_826C[i]->data;
            do {
                r = rand8() % 4;
            } while (used[r] == 1);
            used[r] = 1;
            mdl = i + 0xD;
            obj->mdlId[mdl] = Hu3DModelCreate(HuDataSelHeapReadNum(charMdl[work->charNo], 0x10000000, HEAP_MODEL));
            Hu3DModelLayerSet(obj->mdlId[mdl], 3);
            work->posX = startPos[i][0];
            work->posZ = startPos[i][1];
            Hu3DModelPosSet(obj->mdlId[mdl], work->posX, 61.0f, work->posZ);
            Hu3DModelCameraSet(obj->mdlId[mdl], 2);
            Hu3DModelAttrSet(obj->mdlId[mdl], 1);
            Hu3DModelShadowSet(obj->mdlId[mdl]);
            mdl = i + 0x11;
            obj->mdlId[mdl] = Hu3DModelCreate(HuDataSelHeapReadNum(0x5D0016, 0x10000000, HEAP_MODEL));
            Hu3DModelLayerSet(obj->mdlId[mdl], 6);
            Hu3DModelAttrSet(obj->mdlId[mdl], 1);
            Hu3DModelCameraSet(obj->mdlId[mdl], 2);
        }
    }
    obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[0xD], HuDataSelHeapReadNum(0x5D0017, 0x10000000, HEAP_MODEL));
    obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[0xD], HuDataSelHeapReadNum(0x5D0018, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        Hu3DMotionSet(obj->mdlId[i + 0xD], obj->mtnId[1]);
    }
    for (i = 0; i < 0xC; i++) {
        lbl_1_bss_8284[i].aux = -1;
    }
    obj->objFunc = fn_1_39A8;
}

// NONMATCHING: only rodata label for the order[] initializer differs
void fn_1_B31C(OMOBJ *obj)
{
    s32 order[4] = { 0, 1, 2, 3 };
    s32 n = 0;
    M535Work *work = obj->data;
    s32 g;
    s32 c;

    memset(work, 0, 0x340);
    for (g = 0; g < 4; g++) {
        for (c = 0; c < 4; c++) {
            if (g == GwPlayerConf[c].grp) {
                order[n] = c;
                n++;
            }
        }
    }
    work->idx = obj->work[0];
    work->playerNo = order[work->idx];
    if (work->playerNo == 4) {
        work->playerNo = work->idx;
    }
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->motion = (work->charNo >= 9) ? 9 : work->charNo;
    work->padNo = (GwPlayerConf[work->playerNo].type != 0) ? -1 : GwPlayerConf[work->playerNo].padNo;
    work->dif = (work->padNo != -1) ? 0 : GwPlayerConf[work->playerNo].dif;
    work->state = 2;
    work->shockTimer = -1;
    work->dustWait = 0;
    work->rank = 0;
    for (g = 0; g < 0x1E; g++) {
        work->dustTime[g] = -1;
    }
    *obj->mdlId = CharModelCreate(work->charNo, 2);
    Hu3DModelLayerSet(*obj->mdlId, 1);
    Hu3DModelAttrReset(*obj->mdlId, 0x40000002);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    Hu3DModelCameraSet(*obj->mdlId, 1);
    Hu3DModelShadowSet(*obj->mdlId);
    CharEffectLayerSet(6);
    Hu3DModelAmbSet(*obj->mdlId, 1.1f, 1.1f, 1.1f);
    work->unk18 = 0;
    work->unk1C = -1;
    for (g = 0; g < 4; g++) {
        obj->mtnId[g] = CharMotionCreate(work->charNo, lbl_1_data_34[g]);
    }
    Hu3DMotionSet(*obj->mdlId, obj->mtnId[work->unk18]);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    obj->trans.x = lbl_1_data_74[work->idx][0];
    obj->trans.y = lbl_1_data_74[work->idx][1];
    obj->trans.z = lbl_1_data_74[work->idx][2];
    obj->rot.y = lbl_1_data_74[work->idx][3];
    obj->rot.x = obj->rot.z = 0.0f;
    CharModelVoicePanSet(work->charNo, 64.0f + (32.0f * (obj->trans.x / 250.0f)));
    obj->objFunc = fn_1_69C;
}

void fn_1_B700(OMOBJ *obj)
{
    lbl_1_bss_8260 = 0x3E8;
    WipeCreate(1, 5, 0x3C);
    obj->objFunc = fn_1_53F8;
}

// NONMATCHING: only rodata labels for the GXColor constants differ
void ObjectSetup(void)
{
    s32 i;
    OMOBJ *o;

    OSReport("******* M535 ObjectSetup *********\n");
    lbl_1_bss_825C = omInitObjMan(0x258, 0x2000);
    omGameSysInit(lbl_1_bss_825C);
    Hu3DCameraCreate(3);
    for (i = 0; i < 2; i++) {
        s32 camNo = (i == 0) ? 1 : 2;
        s32 w = 0x280;
        s32 h = (w * 3) / 4;
        s32 x = (0x280 - w) / 2;
        s32 y = (0x1E0 - h) / 2;

        Hu3DCameraPerspectiveSet(camNo, 25.0f, 20.0f, 10000.0f, 1.2f);
        Hu3DCameraViewportSet(camNo, x, y, w, h, 0.0f, 1.0f);
        Hu3DCameraScissorSet(camNo, x, y, w, h);
        CZoomM[i] = 1100.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 115.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = -11.5f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
    }
    Hu3DLighInit();
    {
        HuVecF pos = { 0.0f, 5000.0f, 0.0f };
        HuVecF dir = { 0.0f, -1.0f, -0.5f };
        GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
        HuVecF shadowPos;
        HuVecF shadowUp;
        HuVecF shadowTarget;

        lbl_1_bss_8250 = Hu3DGLightCreateV(&pos, &dir, &color);
        Hu3DGLightStaticSet(lbl_1_bss_8250, 1);
        Hu3DGLightInfinitytSet(lbl_1_bss_8250);
        shadowPos.x = 0.0f;
        shadowPos.y = 12000.0f;
        shadowPos.z = -500.0f;
        shadowUp.x = 0.0f;
        shadowUp.y = 0.0f;
        shadowUp.z = -1.0f;
        shadowTarget.x = 0.0f;
        shadowTarget.y = 60.0f;
        shadowTarget.z = 0.0f;
        Hu3DShadowMultiCreate(3.0f, 200.0f, 20000.0f, 3);
        Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 1);
        shadowPos.y = 4500.0f;
        shadowPos.z = -500.0f;
        shadowTarget.z = 0.0f;
        Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 2);
        Hu3DShadowMultiTPLvlSet(0.3f, 1);
        Hu3DShadowMultiTPLvlSet(0.4f, 2);
    }
    lbl_1_bss_825A = -1;
    lbl_1_data_5C = -1;
    lbl_1_bss_8268 = omAddObjEx(lbl_1_bss_825C, 0x65, 0x4B, 2, 1, fn_1_A3C4);
    for (i = 0; i < 4; i++) {
        o = lbl_1_bss_826C[i] = omAddObjEx(lbl_1_bss_825C, 0x64, 1, 4, 0, fn_1_B31C);
        o->data = HuMemDirectMallocNum(HEAP_HEAP, 0x340, 0x10000000);
        o->work[0] = i;
    }
    lbl_1_bss_827C = omAddObjEx(lbl_1_bss_825C, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_827C->work[0] = 2;
    lbl_1_bss_8280 = omAddObjEx(lbl_1_bss_825C, 0x66, 0, 0, -1, fn_1_B700);
    lbl_1_bss_8264 = omAddObjEx(lbl_1_bss_825C, 0x67, 1, 0, -1, fn_1_BDC8);
    lbl_1_bss_81D4 = GXGetTexBufferSize(0x40, 0x40, 3, 0, 0);
    lbl_1_bss_81D0 = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_81D4, 0x10000000);
    memset(lbl_1_bss_81D0, 0, lbl_1_bss_81D4);
}

void fn_1_BDC8(OMOBJ *obj)
{
    if (lbl_1_bss_C != 0) {
        WipeCreate(2, 6, 0x3C);
        obj->objFunc = fn_1_BE20;
    }
}

void fn_1_BE20(OMOBJ *obj)
{
    s32 i;

    if (WipeCheckEnd() == 0) {
        for (i = 0; i < 4; i++) {
            M535Work *work = lbl_1_bss_826C[i]->data;

            CharModelKill(work->charNo);
        }
        if (lbl_1_bss_825A >= 0) {
            GameMesKill(lbl_1_bss_825A);
        }
        GameMesClose();
        HuAudAllStop();
        omOvlReturnEx(lbl_1_data_64, 1);
    }
}

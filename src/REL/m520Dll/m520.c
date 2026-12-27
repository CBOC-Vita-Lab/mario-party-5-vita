#include <math.h>
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif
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
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "string.h"
#include "REL/m520Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

// TODO(shared header): include/game/mg/actman.h, include/game/hu3d.h
extern void MgActorPosGet(MGACTOR *actor, Vec *pos);
extern int rand8(void);
// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
typedef struct M520Esprite_s {
    s16 memberNo;
    s16 animNo;
} M520ESPRITE;
typedef struct M520Espanim_s {
    u32 dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M520ESPANIM;
extern M520ESPRITE esprite[];
extern M520ESPANIM espanim[];

void fn_1_9CE0(s16 mode, s16 frameNo);
void fn_1_5F48(s16 mode, s16 frameNo);
void fn_1_5F4C(s16 mode, s16 frameNo);
void fn_1_5F50(s16 mode, s16 frameNo);
void fn_1_5F54(s16 mode, s16 frameNo);
void fn_1_5F58(s16 mode, s16 frameNo);
void fn_1_5F5C(s16 mode, s16 frameNo);
void fn_1_5F60(s16 mode, s16 frameNo);
void fn_1_9E18(s16 mode, s16 frameNo);
void fn_1_A0(void);
void fn_1_698(MGPLAYER *player);
void fn_1_90C(MGPLAYER *player);
void fn_1_A08(MGPLAYER *player);
void fn_1_A94(MGPLAYER *player);
void fn_1_B04(MGPLAYER *player);
void fn_1_B70(OMOBJ *obj);
f32 fn_1_41F8(f32 t, f32 a, f32 b, f32 c);
void fn_1_43BC(OMOBJ *obj);
void fn_1_5F90(OMOBJ *obj);
void fn_1_6640(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_7014(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_7830(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_7ED8(OMOBJ *obj);
void *fn_1_8918(s16 charNo, u32 dataNum);
void fn_1_8A98(OMOBJ *obj);
void fn_1_9860(OMOBJ *obj);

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

// unreferenced data before the first symbol (0x9C bytes)
static u32 lbl_1_data_0[0x27] = {
    0x00890000, 0x00300000, 0x00B40000, 0x00EA0000, 0x00E30000, 0x00140000, 0x00DD0000, 0x002A0000,
    0x00C60000, 0x00AD0000, 0x00000000, 0x00000000, 0x00000000, 0x008C0000, 0x008C0001, 0x008C0002,
    0x008C000F, 0x008C004B, 0x00870069, 0x008C0016, 0x008C004F, 0x008C001F, 0x008C0031, 0x00000001,
    0x00010000, 0x00010808, 0x08000808, 0x08080808, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x0000001C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xFFFF0000,
};



// obj->data of the four player objects (0x54 bytes)
typedef struct M520Work_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 padNo;
    /* 0x14 */ s32 aiLevel;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20[5];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ s32 aiMode;
    /* 0x3C */ s32 aiTimer;
    /* 0x40 */ s32 aiWait;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
} M520Work;

typedef struct M520State_s {
    /* 0x000 */ f32 unk0;
    /* 0x004 */ f32 unk4;
    /* 0x008 */ f32 rot;
    /* 0x00C */ f32 speed;
    /* 0x010 */ s32 frame;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ f32 histRot[60];
    /* 0x10C */ f32 histSpeed[60];
    /* 0x1FC */ s32 histIdx;
} M520State;

typedef struct M520Sfx_s {
    s32 count;
    f32 timer[3];
    s32 seNo;
} M520Sfx;

typedef struct M520Cell_s {
    s32 unk0;
    s32 unk4;
} M520Cell;

typedef struct M520Particle_s {
    f32 x, y, z;
    f32 velX, velY, velZ;
    s32 time;
} M520Particle;


s32 lbl_1_data_9C = -1;
s32 lbl_1_data_A0 = -1;
s32 lbl_1_data_A4 = 1;

static MGSEQ_PARAM lbl_1_data_A8 = {
    0x1E,
    2,
    fn_1_9CE0,
    fn_1_5F48,
    fn_1_5F4C,
    fn_1_5F50,
    fn_1_5F54,
    fn_1_5F58,
    fn_1_5F5C,
    fn_1_5F60,
    fn_1_9E18,
};

static u8 lbl_1_data_D0[13] = { 0x0D, 0x00, 0x17, 0x69, 0x0D, 0x1D, 0x14, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D };

static s32 lbl_1_bss_0;
static s32 lbl_1_bss_4[2];
static f32 lbl_1_bss_C;
static s32 lbl_1_bss_10;
static s32 lbl_1_bss_14;
#ifdef TARGET_PC
static Mtx44 lbl_1_bss_18;
#else
static Mtx lbl_1_bss_18; // ORIGINAL BUG: C_MTXOrtho writes 0x40 bytes here (buffer is 0x30), spilling into lbl_1_bss_48
#endif
static f32 lbl_1_bss_48[28];
#ifdef TARGET_PC
static Mtx44 lbl_1_bss_B8;
#else
static Mtx lbl_1_bss_B8; // ORIGINAL BUG: C_MTXOrtho writes 4x4 (0x40 bytes) into this 0x30 buffer, spilling into lbl_1_bss_E8 (overwritten right after)
#endif
static Mtx lbl_1_bss_E8;
static GXTexObj lbl_1_bss_118[2];
static void (*lbl_1_bss_158)(MGPLAYER *);
static void (*lbl_1_bss_15C)(MGPLAYER *);
static void *lbl_1_bss_160;
static u32 lbl_1_bss_164;
static void *lbl_1_bss_168;
static u32 lbl_1_bss_16C[4];
static s32 lbl_1_bss_17C[5];
static s32 lbl_1_bss_190[2];
static s16 lbl_1_bss_198;
static HUPROCESS *lbl_1_bss_19C;
static s32 lbl_1_bss_1A0;
static MGPLAYER *lbl_1_bss_1A4[4];
static OMOBJ *lbl_1_bss_1B4;
static OMOBJ *lbl_1_bss_1B8[4];
static OMOBJ *lbl_1_bss_1C8;
static OMOBJ *lbl_1_bss_1CC;
static M520Sfx lbl_1_bss_1D0[8];
static M520Cell lbl_1_bss_270[2];
static M520Particle lbl_1_bss_280[30];
static M520State lbl_1_bss_5C8;

void fn_1_A0(void) {
    Vec pos;
    Vec target;
    Vec up;
    f32 rotX;
    f32 rotY;
    f32 rotZ;

    Center.x += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
    Center.y += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - ((HuPadBtn[0] & PAD_BUTTON_Y) != 0));
    CRot.y += HuPadSubStkX[0] / 32.0;
    CRot.x = CRot.x + HuPadSubStkY[0] / -32.0;
    fontcolor = 0xF;
    print8(0x40, 0x188, 2.0f, "%f,%f,%f", Center.x, Center.y, Center.z);
    print8(0x40, 0x198, 2.0f, "%f,%f,%f", CRot.x, CRot.y, CRot.z);
    print8(0x40, 0x1A8, 2.0f, "%f", CZoom);
    rotX = CRot.x;
    rotY = CRot.y;
    rotZ = CRot.z;
    pos.x = Center.x + CZoom * (HuSin(rotY) * HuCos(rotX));
    pos.y = Center.y + CZoom * -HuSin(rotX);
    pos.z = Center.z + CZoom * (HuCos(rotY) * HuCos(rotX));
    target.x = Center.x;
    target.y = Center.y;
    target.z = Center.z;
    up.x = HuSin(rotY) * HuSin(rotX);
    up.y = HuCos(rotX);
    up.z = HuCos(rotY) * HuSin(rotX);
}

static f32 lbl_1_data_EC[5] = { 32.0f, 32.0f, 32.0f, 32.0f, 60.0f };
s32 lbl_1_data_100 = 6;

void fn_1_698(MGPLAYER *player) {
    HU3DMODEL *model;

    if ((player->actor->colGroundAttr & 0x407F) != 0) {
        if (MgPlayerAttrCheck(player, 1) == 0 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) != 0
            && (player->actionFlag & 2) != 0) {
            MgPlayerModeSet(player, 1);
        }
    } else if (fabsf(player->actor->velY) > 2000.0f) {
        MgPlayerModeSet(player, 2);
    }
    if (player->motNo != 0xB) {
        if (lbl_1_data_100 == 0) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 10.0f + (10.0f * lbl_1_bss_5C8.speed), 12.0f, 0x40000002);
            player->motNo = 0xB;
        }
        lbl_1_data_100 -= lbl_1_data_100 > 0;
    }
    if (player->motNo == 0xB) {
        model = &Hu3DData[lbl_1_bss_1B8[0]->mdlId[0]];
        if (model->motIdShift != -1) {
            model->motShiftWork.time = 10.0f + (10.0f * lbl_1_bss_5C8.speed);
            return;
        }
        Hu3DMotionTimeSet(player->actor->mdlId, 10.0f + (10.0f * lbl_1_bss_5C8.speed));
    }
}

void fn_1_90C(MGPLAYER *player) {
    s32 oldSubMode;

    oldSubMode = player->subMode;
    lbl_1_bss_158(player);
    if (oldSubMode == 2 && player->subMode == 3 && lbl_1_bss_5C8.unk14 == 0) {
        lbl_1_bss_5C8.unk14 = 1;
        if (lbl_1_bss_5C8.unk18 == 0) {
            lbl_1_bss_5C8.unk18 = 1;
            if (lbl_1_bss_1D0[5].count < 3) {
                lbl_1_bss_1D0[5].timer[lbl_1_bss_1D0[5].count] = 0.0f;
                lbl_1_bss_1D0[5].count++;
            }
        }
    }
}

void fn_1_A08(MGPLAYER *player) {
    if (player->motNo != 0xA) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 0.0f, 5.0f, 0);
        player->motNo = 0xA;
    }
    player->actor->rotY *= 0.7;
}

void fn_1_A94(MGPLAYER *player) {
    if (player->motNo != 0xB) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 0.0f, 1.0f, 0x40000001);
        player->motNo = 0xB;
    }
}

void fn_1_B04(MGPLAYER *player) {
    if (player->motNo != 0xC) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[12], 0.0f, 1.0f, 0);
        player->motNo = 0xC;
    }
}

// Per-player controller object (player 0 runs the treadmill/AI "jump rope" driver, 1-3 are rotators)
// NONMATCHING: 68 structdiff diffs left (extra li/frsp for chained button inits, camera-speed double constants, switch dispatch near the end); logic believed equal
void fn_1_B70(OMOBJ *obj)
{
    M520Work *work;
    MGPLAYER *player;
    M520Work *works[4];
    Vec pos;
    Vec otherPos[3];
    f32 otherAng[3];
    f32 otherDiff[3];
    f32 otherDist[3];
    f32 unused;
    s32 padBtn;
    s32 padBtnDown;
    u16 btn;
    u16 btnDown;
    s8 stkX;
    s8 stkY;
    s32 i;
    s32 k;
    HU3DMODEL *model;

    work = obj->data;
    player = lbl_1_bss_1A4[work->playerNo];
    unused = 0.0f;
    stkX = 0;
    stkY = 0;
    btn = 0;
    btnDown = 0;
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_1B8[i]->data;
    }
    MgActorPosGet(player->actor, &pos);
    if (work->playerNo <= 0 || work->state != 3) {
        obj->trans.x = pos.x;
        obj->trans.y = pos.y;
        obj->trans.z = pos.z;
        obj->rot.y = player->actor->rotY;
    }
    lbl_1_bss_1A0 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    padBtn = HuPadBtn[player->padNo] & 0xFFFFFEFF;
    padBtnDown = HuPadBtnDown[player->padNo] & 0xFFFFFEFF;
    if (lbl_1_bss_1A0 != 5) {
        MgPlayerPadSet(player, 0, 0, 0, 0);
        HuPadTrigR[player->padNo] = 0;
        HuPadTrigL[player->padNo] = 0;
    } else if (work->padNo != -1) {
        stkX = HuPadStkX[work->padNo];
        stkY = HuPadStkY[work->padNo];
        btn = HuPadBtn[work->padNo];
        btnDown = HuPadBtnDown[work->padNo];
    }
    if (work->playerNo == 0) {
        f32 target;
        f32 deadSpeed;
        f32 accel;
        f32 curSpeed;
        s32 bestIdx;
        f32 bestScore;
        f32 score;

        model = &Hu3DData[obj->mdlId[0]];
        target = 0.0f;
        deadSpeed = lbl_1_bss_5C8.speed; // NONMATCHING-HACK: unused local present in the original (dead store at the start of the block)
        accel = 15.0f;
        Hu3DModelAttrReset(obj->mdlId[0], 1);
        Hu3DModelAttrSet(obj->mdlId[1], 1);
        if (lbl_1_bss_1A0 == 2) {
            if (lbl_1_bss_0 == 0x44) {
                btnDown = 0x100;
                btn = 0x100;
            } else if (lbl_1_bss_0 > 0x44 && lbl_1_bss_0 <= 0x47) {
                btn = 0x100;
            } else if (lbl_1_bss_0 == 0x4E) {
                btnDown = 0x100;
                btn = 0x100;
            }
        } else if (lbl_1_bss_1A0 == 5 && work->padNo != -1) {
            target = (f32)(((HuPadBtn[work->padNo] & 0x20) > 0) * 0x60 - ((HuPadBtn[work->padNo] & 0x40) > 0) * 0x60) / 96.0f;
        } else if (lbl_1_bss_1A0 == 5) {
            f32 rot;

            bestIdx = -1;
            bestScore = -1.0f;
            rot = lbl_1_bss_5C8.rot;
            for (i = 0; i < 3; i++) {
                MgActorPosGet(lbl_1_bss_1A4[i + 1]->actor, &otherPos[i]);
                otherAng[i] = 180.0 * (atan2(otherPos[i].x, otherPos[i].z) / M_PI);
                otherDiff[i] = 360.0f;
                otherDist[i] = sqrtf(otherPos[i].x * otherPos[i].x + otherPos[i].z * otherPos[i].z);
                for (k = 0; k < 3; k++) {
                    f32 d1;
                    f32 d2;
                    f32 d3;

                    d1 = otherAng[i] - (rot + (f32)(k * 0x78));
                    d2 = d1 + (f32)((d1 < -180.0f) ? 0xB4 : ((d1 > 180.0f) ? -0xB4 : 0));
                    d3 = d2 + (f32)((d2 < -180.0f) ? 0xB4 : ((d2 > 180.0f) ? -0xB4 : 0));
                    if ((f32)fabs(otherDiff[i]) > (f32)fabs(d3)) {
                        otherDiff[i] = d3;
                    }
                }
                score = (60.0 - fabs(otherDiff[i])) + (f64)(10.0f * ((otherDist[i] < 300.0f) ? 0.0f : (otherDist[i] - 300.0f) / 400.0f));
                if (bestIdx == -1 || bestScore < score) {
                    bestIdx = i;
                    bestScore = score;
                }
            }
            switch (work->aiMode) {
                case 0:
                    target = lbl_1_bss_5C8.speed;
                    if (work->aiTimer == 0) {
                        s32 aiTbl0[8] = { 30, 10, 10, 0, 30, 20, 10, 5 };

                        work->aiWait = aiTbl0[work->aiLevel] + rand8() % aiTbl0[work->aiLevel + 4];
                    }
                    work->aiTimer++;
                    if (work->aiTimer >= work->aiWait) {
                        s32 aiTbl1[4] = { 20, 50, 70, 90 };
                        s32 aiTbl2[4] = { 0, 10, 30, 50 };
                        s32 aiTbl3[8] = { 120, 60, 20, 20, 60, 30, 90, 60 };

                        if (lbl_1_bss_5C8.unk18 == 0 && aiTbl1[work->aiLevel] > 100.0f * ((f32)rand8() / 255.0f)) {
                            work->aiMode = 3;
                            work->aiTimer = 0;
                        } else {
                            s32 flag;
                            f64 amount;

                            work->aiWait = aiTbl3[work->aiLevel] + rand8() % aiTbl3[work->aiLevel + 4];
                            if (work->aiLevel == 3) {
                                work->aiMode = (lbl_1_bss_5C8.speed * otherDiff[bestIdx] < 0.0f) ? 1 : 2;
                            } else {
                                work->aiMode = (aiTbl2[work->aiLevel] > 100.0f * ((f32)rand8() / 255.0f)) ? 2 : 1;
                            }
                            work->aiMode = (work->aiMode == 1) ? 1 : ((work->unk44 == 1) ? (rand8() % 2 + 1) : ((work->unk44 >= 2) ? 1 : work->aiMode));
                            work->aiTimer = 0;
                            if (work->aiMode == 2) {
                                work->aiWait = 0;
                                work->unk44++;
                            } else {
                                work->unk44 = 0;
                            }
                            flag = 1;
                            if (work->aiMode != 1 && work->unk44 <= 0) {
                                flag = 0;
                            }
                            if (flag != 0) {
                                amount = 1.0;
                            } else if (rand8() % 3 != 0) {
                                amount = 0.01;
                            } else if (rand8() % 3 != 0) {
                                amount = 0.5;
                            } else {
                                amount = 1.0;
                            }
                            work->unk48 = (f64)((work->unk48 < 0.0f) ? 1 : -1) * amount;
                        }
                    }
                    break;
                case 1:
                case 2:
                case 4:
                case 5:
                    target = work->unk48;
                    if (lbl_1_bss_5C8.speed == work->unk48) {
                        work->aiTimer++;
                        if (work->aiMode != 4 && work->aiTimer > work->aiWait
                            && (work->aiLevel != 3 || work->unk48 * otherDiff[bestIdx] >= 0.0f || fabs(otherDiff[bestIdx]) >= 30.0
                                || work->aiTimer >= work->aiWait + 0x5A)) {
                            work->aiMode = 0;
                            work->aiWait = 1;
                            work->aiTimer = 1;
                        } else if (work->aiTimer > work->aiWait && work->aiMode == 4) {
                            work->aiMode = 5;
                            work->aiTimer = 0;
                            work->aiWait = rand8() % 40 + 0x64;
                            work->unk48 = (work->unk48 < 0.0f) ? 1 : -1;
                        }
                    }
                    break;
                case 3: {
                    s32 aiTbl4[8] = { 15, 15, 10, 7, 20, 20, 15, 10 };

                    work->aiTimer++;
                    if (work->aiTimer == 1) {
                        btnDown = 0x100;
                        btn = 0x100;
                    } else if (work->aiTimer < aiTbl4[work->aiLevel]) {
                        btn = 0x100;
                    } else if (work->aiTimer == aiTbl4[work->aiLevel + 4]) {
                        btnDown = 0x100;
                        btn = 0x100;
                    }
                    if (work->aiTimer > aiTbl4[work->aiLevel + 4] && player->mode == 0) {
                        work->aiTimer = 0;
                        switch (work->aiLevel) {
                            case 0:
                                work->aiMode = 4;
                                work->unk48 = 0.01 * (f64)((rand8() % 2) * 2 - 1);
                                work->aiWait = 0x78;
                                break;
                            case 1:
                                work->aiMode = 5;
                                work->unk48 = (f32)((rand8() % 2) * 2 - 1);
                                work->aiWait = 0x78;
                                break;
                            case 2:
                                work->aiMode = rand8() % 2 + 4;
                                work->unk48 = (f32)((rand8() % 2) * 2 - 1);
                                if (work->aiMode == 4) {
                                    work->aiWait = rand8() % 30;
                                } else {
                                    work->aiWait = rand8() % 40 + 0x28;
                                }
                                break;
                            case 3:
                                work->aiMode = (rand8() % 4 == 0) + 4;
                                work->unk48 = ((rand8() % 2 != 0) ? 1.0 : 0.01) * (f64)((rand8() % 2) * 2 - 1);
                                if (work->aiMode == 4) {
                                    work->aiWait = rand8() % 25 + 0xF;
                                } else {
                                    work->aiWait = rand8() % 65 + 0x23;
                                }
                                break;
                        }
                    }
                    break;
                }
            }
        }
        if (player->mode != 0 || model->motIdShift != -1) {
            target = 0.0f;
        }
        curSpeed = lbl_1_bss_5C8.speed;
        lbl_1_bss_5C8.speed += (f32)((curSpeed < target) ? 1 : -1) * ((fabs(target) < fabs(curSpeed)) ? (1.0f / accel) : (1.5f / accel));
        if ((curSpeed <= target && lbl_1_bss_5C8.speed > target) || (curSpeed >= target && lbl_1_bss_5C8.speed < target)) {
            lbl_1_bss_5C8.speed = target;
        }
        lbl_1_bss_5C8.histRot[lbl_1_bss_5C8.histIdx] = lbl_1_bss_5C8.rot;
        lbl_1_bss_5C8.histSpeed[lbl_1_bss_5C8.histIdx] = lbl_1_bss_5C8.speed;
        lbl_1_bss_5C8.histIdx++;
        lbl_1_bss_5C8.histIdx %= 60;
        lbl_1_bss_5C8.rot += (360.0f * lbl_1_bss_5C8.speed) / 360.0f;
        lbl_1_bss_5C8.rot += (lbl_1_bss_5C8.rot < -180.0f) ? 360 : ((lbl_1_bss_5C8.rot >= 180.0f) ? -360 : 0);
        Hu3DModelRotSet(lbl_1_bss_1B4->mdlId[6], 0.0f, lbl_1_bss_5C8.rot, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1B4->mdlId[8], 0.0f, lbl_1_bss_5C8.rot, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_1B4->mdlId[7], 20.0f + (20.0f * lbl_1_bss_5C8.speed));
        if (lbl_1_bss_10 == 0
            && ((target < 0.0f && lbl_1_bss_C >= 0.0f) || (target > 0.0f && lbl_1_bss_C <= 0.0f))) {
            if (lbl_1_bss_1D0[7].count < 3) {
                lbl_1_bss_1D0[7].timer[lbl_1_bss_1D0[7].count] = 0.0f;
                lbl_1_bss_1D0[7].count++;
            }
            lbl_1_bss_10 = 6;
        }
        lbl_1_bss_10 -= lbl_1_bss_10 > 0;
        lbl_1_bss_C = target;
        stkX = 0;
        stkY = 0;
    } else {
        s32 prevState;
        s32 onAir;
        f32 dist;

        prevState = work->state;
        onAir = (player->actor->colGroundAttr & 0x407F) == 0;
        dist = sqrtf(pos.x * pos.x + pos.z * pos.z);
        if (lbl_1_bss_1A0 == 2 || lbl_1_bss_1A0 == 3) {
            if (lbl_1_bss_1A0 == 2) {
                if (lbl_1_bss_0 < 0xD7) {
                    player->actor->pos.x = (f64)(((work->playerNo != 1) ? 0 : 0) + 0x21C) * sin(M_PI * (0.5 * (f64)(work->playerNo == 1) + (f64)(work->playerNo * 0x78 + 0x3C)) / 180.0);
                    player->actor->pos.z = ((f64)(((work->playerNo != 1) ? 0 : 0) + 0x21C) * cos(M_PI * (0.5 * (f64)(work->playerNo == 1) + (f64)(work->playerNo * 0x78 + 0x3C)) / 180.0)) - 25.0;
                }
                if (lbl_1_bss_0 == 0xE1) {
                    btnDown = 0x100;
                    btn = 0x100;
                } else if (lbl_1_bss_0 > 0xE1 && lbl_1_bss_0 <= 0xF0) {
                    btn = 0x100;
                }
            }
            if (lbl_1_bss_1A0 == 2 && ((lbl_1_bss_0 >= 0xDC && lbl_1_bss_0 <= 0xE1) || onAir != 0)) {
                stkX = (s8)(55.0f * (-pos.x / dist));
                stkY = (s8)(-55.0f * (-pos.z / dist));
            }
        } else if (lbl_1_bss_1A0 == 5 && work->state == 2 && work->padNo == -1) {
            s32 delayTbl[8] = { 23, 18, 12, 10, 15, 5, 4, 4 };
            s32 phase;
            s32 histNo;
            f32 histRot;
            f32 histSpeed;
            f32 angle;
            f32 dist2;
            f32 diff;
            f32 radius;

            phase = 0;
            if (lbl_1_bss_5C8.unk18 > 0 && lbl_1_bss_5C8.unk18 < 0xBE) {
                phase = 1;
            }
            histNo = ((lbl_1_bss_5C8.histIdx - delayTbl[phase * 4 + work->aiLevel]) + 60) % 60;
            histRot = lbl_1_bss_5C8.histRot[histNo];
            histSpeed = lbl_1_bss_5C8.histSpeed[histNo];
            angle = 180.0 * (atan2(pos.x, pos.z) / M_PI);
            dist2 = sqrtf(pos.x * pos.x + pos.z * pos.z);
            diff = 10000.0f;
            for (k = -6; k <= 6; k++) {
                f32 d;

                d = fabs(angle - (histRot + (f32)(k * 0x78)));
                if ((f32)fabs(diff) > (f32)d) {
                    diff = angle - (histRot + (f32)(k * 0x78));
                }
            }
            if (lbl_1_bss_5C8.unk18 == 0) {
                radius = 360.0f;
            } else if (lbl_1_bss_5C8.unk18 < 0x46) {
                radius = 360.0f + (80.0f * ((f32)lbl_1_bss_5C8.unk18 / 70.0f));
            } else if (lbl_1_bss_5C8.unk18 < 0x64) {
                radius = 440.0f;
            } else if (lbl_1_bss_5C8.unk18 < 0xA0) {
                radius = 210.0f;
            } else if (lbl_1_bss_5C8.unk18 < 0xBE) {
                radius = 210.0f + (150.0f * ((f32)(lbl_1_bss_5C8.unk18 - 0xA0) / 30.0f));
            } else {
                radius = 360.0f;
            }
            if (lbl_1_bss_5C8.unk18 == 0x66) {
                btnDown = 0x100;
            } else {
                btnDown = 0;
            }
            phase = 0;
            if (lbl_1_bss_5C8.unk18 >= 0x66 && lbl_1_bss_5C8.unk18 <= 0x6E) {
                phase = 1;
            }
            if (phase != 0) {
                btn = 0x100;
            } else {
                btn = 0;
            }
            work->aiTimer++;
            switch (work->aiMode) {
                case 0:
                    work->unk4C = angle;
                    if ((fabs(histSpeed) > 0.3 && diff * histSpeed > 0.0f && fabs(diff) < 45.0)
                        || (fabs(diff) < 35.0 && (diff * histSpeed > 0.0f || fabs(histSpeed) < 0.5))) {
                        work->aiMode = (diff < 0.0f) ? -1 : 1;
                        work->aiTimer = 0;
                    }
                    break;
                case -1:
                case 1:
                    if (work->aiTimer >= work->aiWait
                        && ((fabs(histSpeed) < 0.3 && fabs(diff) > 45.0) || (diff * (f32)work->aiMode < 0.0f && fabs(diff) < 35.0))) {
                        work->aiMode = 0;
                        work->aiTimer = 0;
                    } else {
                        work->unk4C = angle + (f32)(work->aiMode * 5);
                    }
                    if (work->aiTimer >= work->aiWait) {
                        switch (work->aiLevel) {
                            case 0:
                                work->aiWait = (rand8() % 3) * 5 + 5;
                                break;
                            case 1: {
                                s32 waitTbl[5] = { 0, 2, 6, 8, 10 };

                                work->aiWait = waitTbl[rand8() % 5];
                                break;
                            }
                            case 2: {
                                s32 waitTbl[5] = { 0, 0, 0, 5, 10 };

                                work->aiWait = waitTbl[rand8() % 5];
                                break;
                            }
                            case 3: {
                                s32 waitTbl[10] = { 0, 0, 1, 2, 7, 0, 0, 1, 2, 10 };
                                s32 ph;

                                ph = 0;
                                if (lbl_1_bss_5C8.unk18 > 0 && lbl_1_bss_5C8.unk18 < 0xBE) {
                                    ph = 1;
                                }
                                work->aiWait = waitTbl[ph * 5 + rand8() % 5];
                                break;
                            }
                        }
                        work->aiTimer = 0;
                    }
                    break;
            }
            if (lbl_1_bss_5C8.unk18 == 0 && lbl_1_bss_5C8.unk18 < 0xBE) {
                work->unk50 = radius; // redundant in the original (stored again below)
            }
            work->unk50 = radius;
            {
                f32 tx;
                f32 tz;
                f32 len;
                f32 len5;
                f32 scaleX;
                f32 scaleZ;
                f32 outX;
                f32 outZ;

                tx = (f32)((f64)work->unk50 * sin(M_PI * (f64)work->unk4C / 180.0) - (f64)pos.x);
                tz = (f32)((f64)work->unk50 * cos(M_PI * (f64)work->unk4C / 180.0) - (f64)pos.z);
                len = sqrtf(tx * tx + tz * tz);
                len5 = 5.6f * len;
                if (len5 < 120.0f) {
                    scaleX = 1.0f;
                } else {
                    scaleX = 64.0f * (1.0f / len5);
                }
                outX = 5.6f * tx * scaleX;
                if (len5 < 120.0f) {
                    scaleZ = 1.0f;
                } else {
                    scaleZ = 64.0f * (1.0f / len5);
                }
                outZ = -5.6f * tz * scaleZ;
                stkX = (s8)outX;
                stkY = (s8)outZ;
            }
            (void)dist2;
        }
        if ((lbl_1_bss_1A0 == 5 || lbl_1_bss_1A0 == 6) && work->state == 2) {
            if (dist > 700.0f && (onAir == 0 || pos.y < 0.0f)) {
                work->state = 3;
            } else if (lbl_1_bss_1A0 == 5 && lbl_1_bss_5C8.unk18 >= 0x28 && lbl_1_bss_5C8.unk18 < 0xC8
                       && (player->actor->colGroundAttr & 0x407F) != 0) {
                s32 tblA[20] = { 40, 40, 74, 75, 108, 161, 186, 229, 278, 333, 374, 431, 470, 521, 565, 613, 643, 700, 700, 700 };
                s32 tblB[20] = { 104, 120, 126, 155, 188, 227, 266, 309, 358, 413, 462, 511, 550, 601, 645, 697, 750, 800, 800, 800 };
                f32 lo;
                f32 hi;

                lo = ((1.0f - ((f32)((lbl_1_bss_5C8.unk18 - 0x1E) % 10) / 10.0f)) * (f32)tblA[(lbl_1_bss_5C8.unk18 - 0x1E) / 10])
                    + (((f32)((lbl_1_bss_5C8.unk18 - 0x1E) % 10) / 10.0f) * (f32)tblA[(lbl_1_bss_5C8.unk18 - 0x1E) / 10 + 1]);
                hi = ((1.0f - ((f32)((lbl_1_bss_5C8.unk18 - 0x1E) % 10) / 10.0f)) * (f32)tblB[(lbl_1_bss_5C8.unk18 - 0x1E) / 10])
                    + (((f32)((lbl_1_bss_5C8.unk18 - 0x1E) % 10) / 10.0f) * (f32)tblB[(lbl_1_bss_5C8.unk18 - 0x1E) / 10 + 1]);
                if (lo - 30.0f <= dist && dist <= 30.0f + hi) {
                    work->state = 3;
                }
            }
            if (lbl_1_bss_1A0 == 5) {
                for (i = 0; i < 0x1E; i++) {
                    if (lbl_1_bss_280[i].time != 0) {
                        Vec d;

                        d.x = pos.x - lbl_1_bss_280[i].x;
                        d.y = pos.y - lbl_1_bss_280[i].y;
                        d.z = pos.z - lbl_1_bss_280[i].z;
                        if (d.x * d.x + d.z * d.z < 9025.0f) {
                            work->state = 3;
                        }
                    }
                }
            }
        }
        if (work->state == 3) {
            f32 len;
            f32 dirX;
            f32 dirZ;

            btnDown = 0;
            btn = 0;
            stkY = 0;
            stkX = 0;
            if (prevState == 2) {
                MgPlayerModeSet(player, 0xB);
                MgPlayerPauseOn(player);
                omVibrate(work->unk4, 0x30, 1, 0);
                CharFXPlay(work->charNo, 0x1F9);
                work->unk34 = 1.0f;
            } else {
                pos.x = obj->trans.x;
                pos.y = obj->trans.y;
                pos.z = obj->trans.z;
            }
            len = sqrtf(pos.x * pos.x + pos.z * pos.z);
            if (len > 1800.0f) {
                Hu3DModelAttrSet(obj->mdlId[0], 1);
            }
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 1.0f, 0.0f, 0x40000001);
            if (len == 0.0f) {
                dirZ = 0.0f;
                dirX = 0.0f;
            } else {
                dirX = pos.x / len;
                dirZ = pos.z / len;
            }
            pos.x += 16.0f * dirX;
            pos.z += 16.0f * dirZ;
            pos.y += 50.0f * work->unk34;
            work->unk34 = work->unk34 - 0.04f;
            obj->rot.y = 180.0 * (atan2(dirX, dirZ) / M_PI);
            omSetTra(obj, pos.x, pos.y, pos.z);
        }
    }
    if ((lbl_1_bss_1A0 == 8 || lbl_1_bss_1A0 == 9) && lbl_1_data_9C == 0 && work->playerNo == 0) {
        HU3DMODEL *model2;
        s32 zoff;

        model2 = &Hu3DData[obj->mdlId[1]];
        Hu3DModelAttrSet(obj->mdlId[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_1B8[1]->mdlId[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_1B8[2]->mdlId[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_1B8[3]->mdlId[0], 1);
        Hu3DModelAttrReset(obj->mdlId[1], 1);
        if (work->unk8 == 3) {
            zoff = -0x1E;
        } else if (work->unk8 == 4) {
            zoff = -0x1E;
        } else {
            zoff = 0;
        }
        Hu3DModelPosSet(obj->mdlId[1], obj->trans.x, obj->trans.y, obj->trans.z + (f32)zoff);
        if (model2->motId != obj->mtnId[2]) {
            Hu3DMotionSet(obj->mdlId[1], obj->mtnId[2]);
            Hu3DModelAttrReset(obj->mdlId[1], 0x40000002);
        } else if ((s32)model2->motWork.time - 1 == lbl_1_data_D0[work->charNo]) {
            CharFXPlay(work->charNo, 0x1FA);
        }
    } else if (lbl_1_bss_1A0 == 8 && lbl_1_data_9C > 0 && work->playerNo > 0) {
        MgPlayerModeSet(player, 0xA);
    } else if (lbl_1_bss_1A0 == 8 && lbl_1_data_9C == 1 && work->playerNo == 0) {
        MgPlayerModeSet(player, 0xC);
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown | padBtnDown, btn | padBtn);
    HuPadBtnRep[player->padNo] &= 0x1010;
    HuPadBtnRep[player->padNo] |= btnDown | padBtnDown;
    if (work->playerNo == 0) {
        s32 zTbl[3][10] = {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
            { 0, 0, -15, -30, 0, -15, -30, -10, 0, -20 },
            { 0, 0, 0, -30, 0, 0, 0, 0, 0, 0 },
        };
        s32 motKind[2];
        f32 zOff;
        f32 ratio;

        zOff = 0.0f;
        model = &Hu3DData[obj->mdlId[0]];
        if (lbl_1_bss_1A0 == 2 && lbl_1_bss_0 <= 0x44) {
            zOff = (f32)zTbl[0][work->unk8];
        } else {
            for (i = 0; i < 2; i++) {
                s16 motId;

                if (i == 0) {
                    motId = model->motId;
                } else {
                    motId = model->motIdShift;
                }
                if (motId == -1) {
                    motKind[i] = -1;
                } else if (motId == player->omObj->mtnId[11]) {
                    motKind[i] = 0;
                } else if (motId == player->omObj->mtnId[10] || motId == player->omObj->mtnId[12]) {
                    motKind[i] = 2;
                } else {
                    motKind[i] = 1;
                }
            }
            zOff = (f32)zTbl[motKind[0]][work->unk8];
            if (motKind[1] != -1) {
                ratio = model->motOvlWork.start / model->motOvlWork.end;
                zOff = (zOff * (1.0f - ratio)) + (ratio * (f32)zTbl[motKind[1]][work->unk8]);
            }
        }
        player->actor->pos.z = zOff;
    }
}

// Smooth ease: accelerate over `a` frames, constant for `b`, decelerate over `c`; returns 0..1
f32 fn_1_41F8(f32 t, f32 a, f32 b, f32 c)
{
    f32 total;
    f32 result;
    f32 mid;
    f32 tail;

    total = (c / 2.0f) + ((a / 2.0f) + b);
    if (t < a) {
        result = (((1.0f + t) / 2.0f * t) / a) / total;
    } else {
        if (t < a + b) {
            mid = ((((1.0f + a) / 2.0f * a) / a) / total) + ((t - a) / total);
        } else {
            if (t < ((c + (a + b)) - 1.0f)) {
                tail = 1.0f - ((((1.0f + (((c + (a + b)) - t) - 1.0f)) / 2.0f * ((((c + (a + b)) - 1.0f) - t) - 1.0f)) / (c - 1.0f)) / total);
            } else {
                tail = 1.0f;
            }
            mid = tail;
        }
        result = mid;
    }
    return result;
}

// Stage object: camera moves, rotator visuals, hazard particles
void fn_1_43BC(OMOBJ *obj)
{
    M520Work *works[4];
    COL_ATTRPARAM attrParam;
    f32 camBlend;
    f32 inv;
    // ORIGINAL BUG: never assigned when the sequence mode is above 5 (the original reads it uninitialized)
#ifdef TARGET_PC
    static f32 itemY; /* the last value stays */
#else
    f32 itemY;
#endif
    f32 t;
    s32 i;
    s32 slot;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_1B8[i]->data;
    }
    lbl_1_bss_1A0 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    lbl_1_bss_4[0]++;
    if (lbl_1_bss_164 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_1B4->mdlId[21], 1);
    }
    if ((lbl_1_bss_1A0 == 2 && lbl_1_bss_0 >= 0x82) || lbl_1_bss_1A0 == 3) {
        lbl_1_bss_14++;
        t = lbl_1_bss_14;
        camBlend = fn_1_41F8(t, 16.0f, 32.0f, 16.0f);
        inv = 1.0f - camBlend;
        CZoom = (1425.0f * inv) + (4575.0f * camBlend);
        Center.y = (505.0f * inv) + (-120.0f * camBlend);
        CRot.x = (-35.0f * inv) + (-70.0f * camBlend);
    }
    if (lbl_1_bss_1A0 == 3 && lbl_1_bss_0 > 0x2F) {
        f32 shake;

        shake = (f32)(0x3E - lbl_1_bss_0);
        if (shake >= 0.0f) {
            shake = shake * ((f32)-(((s32)shake % 2) * 2 - 1) / 15.0f) MUL_SHAKE;
            Center.y = -120.0 + ((f64)(6.0f * shake) * cos(1.2217304763960306));
            Center.z = (f64)(6.0f * shake) * -sin(1.2217304763960306);
        }
    }
    if (lbl_1_bss_1A0 == 8 && lbl_1_data_9C == 0) {
        f32 rate = 0.9f;
        f32 blend = 1.0f - rate;
        s32 zoomTbl[10] = { 0x43F00000, 0x44048000, 0x44048000, 0x43F00000, 0x43F00000, 0x44048000, 0x44098000, 0x43DC0000, 0x43F00000, 0x43F00000 };
        s32 rotTbl[10] = { 0xC2200000, 0xC2080000, 0xC1D80000, 0xC2200000, 0xC2180000, 0xC1D80000, 0xC2200000, 0xC2200000, 0xC1F00000, 0xC2200000 };

        CZoom *= rate;
        CZoom += 900.0f * blend;
        Center.y *= rate;
        Center.y += blend * (((f32 *)zoomTbl)[works[0]->unk8] - 140.0f);
        CRot.x *= rate;
        CRot.x += blend * ((f32 *)rotTbl)[works[0]->unk8];
    }
    if (lbl_1_bss_1A0 == 8 && lbl_1_data_9C == 1) {
        f32 rate;
        f32 blend;

        rate = 0.9f;
        blend = 1.0f - rate;
        CZoom *= rate;
        CZoom += 3825.0f * blend;
        Center.y *= rate;
        Center.y += -95.0f * blend;
        CRot.x *= rate;
        CRot.x += -51.0f * blend;
    }
    MgActorColAttrParamGet(&attrParam, 2);
    attrParam.yDeviate = (lbl_1_bss_1A0 == 5) ? 0.6666667f : 0.0f;
    MgActorColAttrParamSet(&attrParam, 2);
    lbl_1_bss_5C8.frame++;
    lbl_1_bss_5C8.unk18 += lbl_1_bss_5C8.unk18 > 0;
    if (lbl_1_bss_5C8.unk18 >= 0x1E0 && lbl_1_bss_1A0 == 5 && lbl_1_bss_1D0[4].count < 3) {
        lbl_1_bss_1D0[4].timer[lbl_1_bss_1D0[4].count] = 0.0f;
        lbl_1_bss_1D0[4].count++;
    }
    if (lbl_1_bss_5C8.unk18 == 2 && lbl_1_bss_1D0[4].seNo != -1) {
        HuAudFXStop(lbl_1_bss_1D0[4].seNo);
    }
    lbl_1_bss_5C8.unk18 = (lbl_1_bss_5C8.unk18 >= 0x1E0) ? 0 : lbl_1_bss_5C8.unk18;
    lbl_1_bss_5C8.unk14 += lbl_1_bss_5C8.unk14 > 0;
    lbl_1_bss_5C8.unk14 = (lbl_1_bss_5C8.unk14 >= 0x78) ? 0 : lbl_1_bss_5C8.unk14;
    if (lbl_1_bss_1A0 > 5) {
        lbl_1_bss_5C8.unk0 -= 1.5f;
        lbl_1_bss_5C8.unk0 = (lbl_1_bss_5C8.unk0 < -190.0f) ? -190.0f : lbl_1_bss_5C8.unk0;
    } else {
        f32 b;
        s32 amp;
        f32 ease;

        lbl_1_bss_5C8.unk0 = (lbl_1_bss_5C8.unk14 > 0x78) ? 0.0f : (f32)lbl_1_bss_5C8.unk14 / 120.0f;
        if (lbl_1_bss_5C8.unk14 == lbl_1_bss_5C8.unk18) {
            amp = -0x4B;
        } else {
            amp = -0x3C;
        }
        lbl_1_bss_5C8.unk0 = -50.0 + ((f64)amp * sin(M_PI * (180.0 * ((0.5 * (f64)lbl_1_bss_5C8.unk0) + (0.5 * (f64)(1.0f - ((1.0f - lbl_1_bss_5C8.unk0) * (1.0f - lbl_1_bss_5C8.unk0)))))) / 180.0));
        if (lbl_1_bss_5C8.unk14 == lbl_1_bss_5C8.unk18) {
            ease = 1.0f;
        } else {
            ease = 0.6666667f;
        }
        b = 135.0f - ((lbl_1_bss_5C8.unk0 - -50.0f) * ease);
        b = b +(-90.0f * ((lbl_1_bss_5C8.unk18 <= 0x50) ? 0.0f
                : ((lbl_1_bss_5C8.unk18 <= 0x78) ? (f32)(lbl_1_bss_5C8.unk18 - 0x50) / 40.0f
                : ((lbl_1_bss_5C8.unk18 <= 0xF0) ? 1.0f
                : ((lbl_1_bss_5C8.unk18 <= 0x1E0) ? 1.0f - ((f32)(lbl_1_bss_5C8.unk18 - 0xF0) / 240.0f)
                : 0.0f))))) + 45.0f;
        if (b > 180.0f) {
            itemY = 180.0f;
        } else {
            itemY = b;
        }
    }
    Hu3DModelPosSet(lbl_1_bss_1B4->mdlId[6], 0.0f, 500.0f + lbl_1_bss_5C8.unk0, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_1B4->mdlId[8], 0.0f, 500.0f + lbl_1_bss_5C8.unk0, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_1B4->mdlId[7], 0.0f, 500.0f + lbl_1_bss_5C8.unk0, 0.0f);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(lbl_1_bss_1B4->mdlId[i + 0xB], 1);
        Hu3DModelPosSet(lbl_1_bss_1B4->mdlId[i + 0xB], 0.0f, itemY, 0.0f);
    }
    if (lbl_1_bss_5C8.unk18 == 0) {
        Hu3DModelAttrReset(lbl_1_bss_1B4->mdlId[11], 1);
    } else if (lbl_1_bss_5C8.unk18 <= 0xB4) {
        Hu3DMotionTimeSet(lbl_1_bss_1B4->mdlId[12], (f32)lbl_1_bss_5C8.unk18);
        Hu3DModelAttrReset(lbl_1_bss_1B4->mdlId[12], 1);
    } else if (lbl_1_bss_5C8.unk18 <= 0x1E0) {
        Hu3DMotionTimeSet(lbl_1_bss_1B4->mdlId[11], 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_1B4->mdlId[13], (f32)(lbl_1_bss_5C8.unk18 - 0xB4));
        Hu3DModelAttrReset(lbl_1_bss_1B4->mdlId[13], 1);
    }
    if (lbl_1_bss_5C8.unk18 == 0x1E && lbl_1_bss_1D0[0].count < 3) {
        lbl_1_bss_1D0[0].timer[lbl_1_bss_1D0[0].count] = 0.0f;
        lbl_1_bss_1D0[0].count++;
    }
    if (lbl_1_bss_5C8.unk18 == 5) {
        Hu3DModelAttrReset(lbl_1_bss_1B4->mdlId[10], 1);
        Hu3DMotionTimeSet(lbl_1_bss_1B4->mdlId[10], 0.0f);
    }
    if (lbl_1_bss_5C8.unk18 == 0x55) {
        Hu3DModelAttrSet(lbl_1_bss_1B4->mdlId[10], 1);
    }
    if (lbl_1_bss_5C8.unk18 == 0x1E) {
        Hu3DModelAttrReset(lbl_1_bss_1B4->mdlId[9], 1);
        Hu3DMotionTimeSet(lbl_1_bss_1B4->mdlId[9], 0.0f);
    }
    if (lbl_1_bss_5C8.unk18 == 0xD2) {
        Hu3DModelAttrSet(lbl_1_bss_1B4->mdlId[9], 1);
    }
    if (lbl_1_bss_1A0 > 5) {
        HU3DMODEL *model;

        model = &Hu3DData[lbl_1_bss_1B4->mdlId[9]];
        model->pos.y -= 20.0f;
        // ORIGINAL BUG: the original indexes this object's own mdlId table with the model id (obj->mdlId[bss_1B4->mdlId[9]]),
        // an out-of-range read; the Vita build uses the evident intent (bss_1B4->mdlId[9]).
#ifdef TARGET_PC
        Hu3DModelAttrSet(lbl_1_bss_1B4->mdlId[9], 0x40000002);
#else
        Hu3DModelAttrSet(obj->mdlId[lbl_1_bss_1B4->mdlId[9]], 0x40000002);
#endif
    }
    if (lbl_1_bss_1A0 == 3 && lbl_1_bss_0 == 0x2E) {
        if (lbl_1_bss_1D0[1].count < 3) {
            lbl_1_bss_1D0[1].timer[lbl_1_bss_1D0[1].count] = 0.0f;
            lbl_1_bss_1D0[1].count++;
        }
        if (lbl_1_bss_1D0[6].count < 3) {
            lbl_1_bss_1D0[6].timer[lbl_1_bss_1D0[6].count] = 0.0f;
            lbl_1_bss_1D0[6].count++;
        }
    }
    if ((lbl_1_bss_1A0 == 5 || (lbl_1_bss_1A0 == 3 && lbl_1_bss_0 > 0x2D))
        && (lbl_1_bss_5C8.frame % 32 == 1 || lbl_1_bss_5C8.frame % 32 == 7 || lbl_1_bss_5C8.frame % 32 == 0xB
            || lbl_1_bss_5C8.frame % 32 == 0x11 || lbl_1_bss_5C8.frame % 32 == 0x15 || lbl_1_bss_5C8.frame % 32 == 0x1B)) {
        for (i = 0; i < 3; i++) {
            f32 ang;

            ang = lbl_1_bss_5C8.rot + (f32)((i * 0x168) / 3);
            for (slot = 0; slot < 0x1E; slot++) {
                if (lbl_1_bss_280[slot].time == 0) {
                    break;
                }
            }
            if (slot == 0x1E) {
                break;
            }
            lbl_1_bss_280[slot].time = 1;
            lbl_1_bss_280[slot].x = 175.0 * sin(M_PI * (f64)ang / 180.0);
            lbl_1_bss_280[slot].y = 400.0f + lbl_1_bss_5C8.unk0;
            lbl_1_bss_280[slot].z = 200.0 * cos(M_PI * (f64)ang / 180.0);
            lbl_1_bss_280[slot].velX = 575.0 * sin(M_PI * (f64)ang / 180.0) * 0.03125;
            lbl_1_bss_280[slot].velY = -4.285714f;
            lbl_1_bss_280[slot].velZ = 575.0 * cos(M_PI * (f64)ang / 180.0) * 0.03125;
        }
    }
    for (i = 0; i < 0x1E; i++) {
        if (lbl_1_bss_280[i].time != 0) {
            lbl_1_bss_280[i].time++;
            lbl_1_bss_280[i].x += lbl_1_bss_280[i].velX;
            lbl_1_bss_280[i].y += lbl_1_bss_280[i].velY;
            lbl_1_bss_280[i].z += lbl_1_bss_280[i].velZ;
            if (lbl_1_bss_280[i].time == 0x21) {
                lbl_1_bss_280[i].time = 0;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_270[i].unk0 == 0) {
            lbl_1_bss_270[i].unk4--;
            if (lbl_1_bss_270[i].unk4 <= 0) {
                lbl_1_bss_270[i].unk0 = 1;
                lbl_1_bss_270[i].unk4 = 0;
                Hu3DMotionTimeSet(obj->mdlId[i + 0xE], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i + 0xE], 1);
                Hu3DMotionTimeSet(obj->mdlId[i + 0x10], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i + 0x10], 1);
                if (lbl_1_bss_1D0[(i == 0) ? 3 : 2].count < 3) {
                    lbl_1_bss_1D0[(i == 0) ? 3 : 2].timer[lbl_1_bss_1D0[(i == 0) ? 3 : 2].count] = 0.0f;
                    lbl_1_bss_1D0[(i == 0) ? 3 : 2].count++;
                }
            }
        } else {
            lbl_1_bss_270[i].unk4++;
            if ((f32)lbl_1_bss_270[i].unk4 >= Hu3DMotionMaxTimeGet(obj->mdlId[i + 0xE])) {
                lbl_1_bss_270[i].unk0 = 0;
                lbl_1_bss_270[i].unk4 = 60.0f * ((f32)rand8() / 255.0f);
                Hu3DModelAttrSet(obj->mdlId[i + 0xE], 1);
                Hu3DModelAttrSet(obj->mdlId[i + 0x10], 1);
            }
        }
    }
}

void fn_1_5F48(s16 mode, s16 frameNo)
{
}

void fn_1_5F4C(s16 mode, s16 frameNo)
{
}

void fn_1_5F50(s16 mode, s16 frameNo)
{
}

void fn_1_5F54(s16 mode, s16 frameNo)
{
}

void fn_1_5F58(s16 mode, s16 frameNo)
{
}

void fn_1_5F5C(s16 mode, s16 frameNo)
{
}

void fn_1_5F60(s16 mode, s16 frameNo)
{
    if (frameNo >= 0x3C) {
        MgSeqModeNext();
    }
}

// Main per-frame update of the minigame (sequence manager hook)
void fn_1_5F90(OMOBJ *obj)
{
    M520Work *works[4];
    Vec pos;
    s32 frame;
    s32 i;

    frame = MgSeqFrameNoGet();
    lbl_1_bss_1A0 = MgSeqModeGet();
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_1B8[i]->data;
    }
    MgActorExec();
    for (i = 0; i < 4; i++) {
        MgActorPosGet(lbl_1_bss_1A4[i]->actor, &pos);
        if (i <= 0 || works[i]->state != 3) {
            lbl_1_bss_1B8[i]->trans.x = pos.x;
            lbl_1_bss_1B8[i]->trans.y = pos.y;
            lbl_1_bss_1B8[i]->trans.z = pos.z;
            lbl_1_bss_1B8[i]->rot.y = lbl_1_bss_1A4[i]->actor->rotY;
        }
        if (i == 0) {
            if (lbl_1_bss_1A0 == 2 && frame == 6) {
                Hu3DMotionShiftSet(lbl_1_bss_1B8[0]->mdlId[1], lbl_1_bss_1B8[0]->mtnId[1], 10.0f + (10.0f * lbl_1_bss_5C8.speed), 12.0f, 0x40000002);
            }
            if (lbl_1_bss_1A0 == 2 && frame <= 0x44) {
                Hu3DModelPosSet(lbl_1_bss_1B8[0]->mdlId[1], lbl_1_bss_1B8[0]->trans.x, lbl_1_bss_1B8[0]->trans.y, lbl_1_bss_1B8[0]->trans.z);
                Hu3DModelAttrReset(lbl_1_bss_1B8[0]->mdlId[1], 1);
                Hu3DModelAttrSet(lbl_1_bss_1B8[0]->mdlId[0], 1);
                Hu3DModelAttrSet(lbl_1_bss_1B8[2]->mdlId[0], 1);
                Hu3DModelAttrSet(lbl_1_bss_1B8[3]->mdlId[0], 1);
            } else if (lbl_1_bss_1A0 == 2) {
                Hu3DModelAttrSet(lbl_1_bss_1B8[0]->mdlId[1], 1);
                Hu3DModelAttrReset(lbl_1_bss_1B8[0]->mdlId[0], 1);
                Hu3DModelAttrReset(lbl_1_bss_1B8[2]->mdlId[0], 1);
                Hu3DModelAttrReset(lbl_1_bss_1B8[3]->mdlId[0], 1);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        s32 sfxTbl[8] = { 0x722, 0x723, 0x724, 0x725, 0x726, 0x727, 0x728, 0x729 };
        s32 seNo;

        if (lbl_1_bss_1D0[i].count > 3) {
            lbl_1_bss_1D0[i].count = 3;
        }
        if (lbl_1_bss_1D0[i].count > 0) {
            seNo = HuAudFXPlay(sfxTbl[i]);
            lbl_1_bss_1D0[i].seNo = seNo;
            lbl_1_bss_1D0[i].count--;
        }
    }
    switch (lbl_1_bss_1A0) {
        case 0:
            break;
        case 1:
            if (WipeCheckEnd() == 0) {
                MgSeqModeNext();
            }
            break;
        case 2:
            if (frame == 0xA) {
                lbl_1_data_A0 = HuAudSStreamPlay(0x50);
            }
            break;
        case 5:
            if (works[1]->state == 3 && works[2]->state == 3 && works[3]->state == 3) {
                lbl_1_data_9C = 0;
                MgSeqModeNext();
            }
            break;
        case 6:
            if (frame == 1) {
                if (lbl_1_bss_1D0[1].seNo != -1) {
                    HuAudFXStop(lbl_1_bss_1D0[1].seNo);
                }
                if (lbl_1_data_A0 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_A0, 0x64);
                }
            }
            if (works[1]->state == 3 && works[2]->state == 3 && works[3]->state == 3) {
                lbl_1_data_9C = 0;
                MgSeqWinnerSet(works[0]->charNo, -1, -1, -1);
            } else {
                lbl_1_data_9C = 1;
                MgSeqWinnerSet(works[1]->charNo, works[2]->charNo, works[3]->charNo, -1);
            }
            break;
        case 7:
            if (frame == 0xA) {
                s32 no;

                no = works[lbl_1_data_9C]->unk4;
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer[no].mgCoinBonus = 10;
                }
                if (lbl_1_data_9C == 1) {
                    s32 no2 = works[2]->unk4;
                    s32 no3;
                    if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                        GwPlayer[no2].mgCoinBonus = 10;
                    }
                    no3 = works[3]->unk4;
                    if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                        GwPlayer[no3].mgCoinBonus = 10;
                    }
                }
            }
            if (frame >= 0x46) {
                MgSeqModeNext();
            }
            break;
        case 11:
            break;
    }
}

// Draws the hazard particles as camera-facing quads
s32 lbl_1_data_134 = 8;
static unsigned int lbl_1_data_138[0x11] = {
    0x870075, 0x8C0001, 0x8C0002, 0x8C0003, 0x8C0004, 0x8C0005, 0x8C0050, 0x8C0008, 0x8C000A,
    0x8C0009, 0x8C000F, 0x8C0010, 0x8C0012, 0x8C0013, 0x8C0017, 0x8C0018, 0,
};

void fn_1_6640(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx viewMtx;
    Mtx invMtx;
    Vec quad[4] = {
        { -150.0f, 150.0f, 0.0f },
        { 150.0f, 150.0f, 0.0f },
        { 150.0f, -150.0f, 0.0f },
        { -150.0f, -150.0f, 0.0f },
    };
    Vec world[4];
    HU3DCAMERA *camera = Hu3DCamera;
    s32 i;
    s32 frame;
    s32 alpha;
    f32 s0;
    f32 t0;
    f32 s1;
    f32 t1;


    C_MTXLookAt(viewMtx, &camera->pos, &camera->up, &camera->target);
    PSMTXTranspose(viewMtx, invMtx);
    PSMTXMultVecArray(invMtx, quad, world, 4);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_17C[0]].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    for (i = 0; i < 0x1E; i++) {
        if (lbl_1_bss_280[i].time == 0) {
            continue;
        }
        frame = (lbl_1_bss_280[i].time < 3) ? 0
              : (lbl_1_bss_280[i].time < 6) ? 1
              : (lbl_1_bss_280[i].time < 9) ? 2
              : (lbl_1_bss_280[i].time < 0xC) ? 3
              : (lbl_1_bss_280[i].time < 0xF) ? 4
              : (lbl_1_bss_280[i].time < 0x13) ? 5
              : (lbl_1_bss_280[i].time < 0x17) ? 6
              : (lbl_1_bss_280[i].time < 0x1B) ? 7
              : 8;
        frame = (frame > 8) ? 8 : frame;
        s0 = (f32)(frame % 5) / 5.0f;
        t0 = (f32)(frame / 5) / 2.0f;
        s1 = 0.2f + s0;
        t1 = 0.5f + t0;
        s0 += 0.003125f;
        t0 += 0.0078125f;
        s1 -= 0.003125f;
        t1 -= 0.0078125f;
        alpha = 0xF0;
        alpha = (lbl_1_bss_280[i].time < 4) ? (alpha * lbl_1_bss_280[i].time) / 4
              : (lbl_1_bss_280[i].time < 0x1B) ? alpha
              : (lbl_1_bss_280[i].time < 0x20) ? alpha - ((alpha * (lbl_1_bss_280[i].time - 0x1B)) / 5)
              : 0;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(world[0].x + lbl_1_bss_280[i].x, world[0].y + lbl_1_bss_280[i].y, world[0].z + lbl_1_bss_280[i].z);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(s0, t0);
        GXPosition3f32(world[1].x + lbl_1_bss_280[i].x, world[1].y + lbl_1_bss_280[i].y, world[1].z + lbl_1_bss_280[i].z);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(s1, t0);
        GXPosition3f32(world[2].x + lbl_1_bss_280[i].x, world[2].y + lbl_1_bss_280[i].y, world[2].z + lbl_1_bss_280[i].z);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(s1, t1);
        GXPosition3f32(world[3].x + lbl_1_bss_280[i].x, world[3].y + lbl_1_bss_280[i].y, world[3].z + lbl_1_bss_280[i].z);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(s0, t1);
    }
    GXPixModeSync();
}

// Heat-haze effect: copies the frame to a texture and draws it back with an indirect warp
void fn_1_7014(HU3DMODEL *modelP, Mtx *mtx)
{
    f32 scaleA;
    f32 scaleB;
    f32 scaleC;
    f32 scaleD;
    f32 period;
    f32 scroll;
    f32 dead0;
    f32 dead1;
    s32 deadI0, deadI1, deadI2, deadI3, deadI4, deadI5;

    scaleA = lbl_1_data_EC[0] / 32.0f;
    scaleB = lbl_1_data_EC[1] / 32.0f;
    scaleC = lbl_1_data_EC[2] / 32.0f;
    scaleD = lbl_1_data_EC[3] / 32.0f;
    period = lbl_1_data_EC[4];
    scroll = (f32)(lbl_1_bss_4[0] % (s32)period) / period;
    C_MTXOrtho(lbl_1_bss_B8, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(lbl_1_bss_B8, GX_ORTHOGRAPHIC);
    PSMTXIdentity(lbl_1_bss_E8);
    GXLoadPosMtxImm(lbl_1_bss_E8, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(lbl_1_bss_168, GX_FALSE);
    DCFlushRange(lbl_1_bss_168, lbl_1_bss_16C[0]);
    GXPixModeSync();
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
    GXInitTexObj(&lbl_1_bss_118[0], lbl_1_bss_168, 640, 480, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXLoadTexObj(&lbl_1_bss_118[0], GX_TEXMAP0);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXInitTexObj(&lbl_1_bss_118[1], lbl_1_bss_160, 32, 32, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXLoadTexObj(&lbl_1_bss_118[1], GX_TEXMAP1);
    {
        f32 indMtx[2][3] = { { 0.0f, 0.0026666667f, 0.0f }, { 0.004f, 0.0f, 0.0f } };

    indMtx[0][1] *= scaleB;
    indMtx[1][0] *= scaleA;
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexMtx(GX_ITM_0, indMtx, 0);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXTexCoord2f32(0.0f / scaleD, (0.0f / scaleC) + scroll);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXTexCoord2f32(1.0f / scaleD, (0.0f / scaleC) + scroll);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXTexCoord2f32(1.0f / scaleD, (12.0f / scaleC) + scroll);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXTexCoord2f32(0.0f / scaleD, (12.0f / scaleC) + scroll);
#ifdef TARGET_PC
    GXEnd();
#endif
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    // NONMATCHING-HACK: dead references that reproduce the original register allocation
    if (0) {
        dead0 = dead0 + dead0 * dead0 - dead0 + dead0;
        dead1 = dead1 + dead1;
        deadI0 = deadI1 + deadI2;
        deadI3 = deadI4 + deadI5;
        deadI1 = deadI0 + deadI3;
        deadI2 = deadI1 + deadI4;
        deadI5 = deadI2 + deadI0;
        deadI4 = deadI3 + deadI5;
    }
}

// Builds the 32x32 texture used by the heat-haze warp (only on the first call)
void fn_1_7830(HU3DMODEL *modelP, Mtx *mtx)
{
    s32 b;
    s32 g;
    s32 i;

    if (lbl_1_bss_164 != 0) {
        C_MTXOrtho(lbl_1_bss_18, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
        GXSetProjection(lbl_1_bss_18, GX_ORTHOGRAPHIC);
        PSMTXIdentity((float (*)[4])lbl_1_bss_48);
        GXLoadPosMtxImm((float (*)[4])lbl_1_bss_48, GX_PNMTX0);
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
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x42);
        for (i = 0; i < 0x20; i++) {
            b = 128.0 + (127.0 * cos(M_PI * (f64)(360.0f * ((f32)i / 32.0f)) / 180.0));
            g = 128.0 + (127.0 * cos(M_PI * (f64)(2.0f * (360.0f * ((f32)i / 32.0f))) / 180.0));
            GXPosition3f32(0.0f, (f32)i / 480.0f, 0.0f);
            GXColor4u8(0, g, b, 0xFF);
            GXPosition3f32(0.05f, (f32)i / 480.0f, 0.0f);
            GXColor4u8(0, g, b, 0xFF);
        }
        GXPosition3f32(0.0f, (f32)i / 480.0f, 0.0f);
        GXColor4u8(0, g, b, 0xFF);
        GXPosition3f32(0.05f, (f32)i / 480.0f, 0.0f);
        GXColor4u8(0, g, b, 0xFF);
#ifdef TARGET_PC
        GXEnd();
#endif
        GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
        GXSetTexCopySrc(0, 0, 32, 32);
        GXSetTexCopyDst(32, 32, GX_CTF_GB8, GX_FALSE);
        GXCopyTex(lbl_1_bss_160, GX_FALSE);
        DCFlushRange(lbl_1_bss_160, lbl_1_bss_164);
        GXPixModeSync();
        GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
        lbl_1_bss_164 = 0;
    }
}

// Stage setup: creates the stage models, hook functions and effect state
void fn_1_7ED8(OMOBJ *obj)
{
    M520Work *works[4];
    s16 colMdl[3];
    s32 i;
    s32 idx;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_1B8[i]->data;
    }
    idx = 0;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0000, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelShadowMapSet(obj->mdlId[idx]);
    colMdl[0] = obj->mdlId[idx];
    idx = 5;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0005, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(obj->mdlId[idx], 1);
    colMdl[1] = obj->mdlId[idx];
    idx = 8;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E000C, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(obj->mdlId[idx], 0.0f, 450.0f, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[idx], 1);
    colMdl[2] = obj->mdlId[idx];
    MgActorColMapInit(colMdl, 3, 0x80);
    idx = 1;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0001, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(obj->mdlId[idx], 0.25f);
    idx = 2;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0002, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 3;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0003, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 4;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0004, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 14;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0006, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 2);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 15;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0007, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 2);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 16;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0008, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 2);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 17;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E0009, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 2);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    idx = 7;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E000A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSet(obj->mdlId[idx], 0.0f, 450.0f, 0.0f);
    Hu3DModelShadowMapSet(obj->mdlId[idx]);
    idx = 6;
    obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(0x4E000B, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[idx], 1);
    Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(obj->mdlId[idx], 0.0f, 450.0f, 0.0f);
    for (i = 0; i < 5; i++) {
        s32 modelTbl[5] = { 0x4E000D, 0x4E000E, 0x4E000F, 0x4E0010, 0x4E0011 };

        idx = i + 9;
        obj->mdlId[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(modelTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[idx], 1);
        if (i < 2) {
            Hu3DModelAttrSet(obj->mdlId[idx], 1);
            Hu3DMotionTimeSet(obj->mdlId[idx], 540.0f);
        }
        if (i == 2) {
            Hu3DModelAttrSet(obj->mdlId[idx], HU3D_MOTATTR_LOOP);
        }
    }
    idx = 19;
    obj->mdlId[idx] = Hu3DHookFuncCreate(fn_1_6640);
    Hu3DModelLayerSet(obj->mdlId[idx], 4);
    idx = 20;
    obj->mdlId[idx] = Hu3DHookFuncCreate(fn_1_7014);
    Hu3DModelLayerSet(obj->mdlId[idx], 5);
    idx = 21;
    obj->mdlId[idx] = Hu3DHookFuncCreate(fn_1_7830);
    Hu3DModelLayerSet(obj->mdlId[idx], 0);
    lbl_1_bss_17C[0] = espEntry(0x4E0012, 0, 0);
    espDispOff(lbl_1_bss_17C[0]);
    memset(&lbl_1_bss_5C8, 0, sizeof(lbl_1_bss_5C8));
    lbl_1_bss_5C8.unk0 = -50.0f;
    lbl_1_bss_5C8.frame = 0;
    lbl_1_bss_5C8.rot = 0.0f;
    Hu3DModelRotSet(lbl_1_bss_1B4->mdlId[6], 0.0f, lbl_1_bss_5C8.rot, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_1B4->mdlId[8], 0.0f, lbl_1_bss_5C8.rot, 0.0f);
    memset(lbl_1_bss_280, 0, sizeof(lbl_1_bss_280));
    for (i = 0; i < 2; i++) {
        f32 maxTime;

        lbl_1_bss_270[i].unk0 = 1;
        maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[i + 0xE]);
        lbl_1_bss_270[i].unk4 = ((f32)rand8() / 255.0f) * maxTime;
        Hu3DMotionTimeSet(obj->mdlId[i + 0xE], (f32)lbl_1_bss_270[i].unk4);
        Hu3DMotionTimeSet(obj->mdlId[i + 0x10], (f32)lbl_1_bss_270[i].unk4);
        Hu3DModelAttrSet(obj->mdlId[i + 0xE], 1);
        Hu3DModelAttrSet(obj->mdlId[i + 0x10], 1);
    }
    {
        COL_ATTRPARAM attrParam;

        MgActorColAttrParamGet(&attrParam, 1);
        attrParam.yDeviate = 0.0f;
        MgActorColAttrParamSet(&attrParam, 1);
        MgActorColAttrParamGet(&attrParam, 2);
        attrParam.yDeviate = 0.0f;
        MgActorColAttrParamSet(&attrParam, 2);
    }
    memset(lbl_1_bss_1D0, 0, sizeof(lbl_1_bss_1D0));
    for (i = 0; i < 8; i++) {
        lbl_1_bss_1D0[i].seNo = -1;
    }
    obj->objFunc = fn_1_43BC;
}

// Reads a character data file (from ARAM when it is preloaded there)
void *fn_1_8918(s16 charNo, u32 dataNum)
{
    s16 i;
    u32 dir;
    void *data;

    dir = dataNum & 0xFFFF0000;
    for (i = 0; i < CHARNO_MAX; i++) {
        if (dir == charDataDirTbl[i][4]) {
            break;
        }
    }
    if (i != CHARNO_MAX || dir == 0) {
        dataNum = FILENUM(dataNum);
        data = HuAR_ARAMtoMRAMFileRead(DATANUM(charDataDirTbl[charNo][4], dataNum), HU_MEMNUM_OVL, HEAP_MODEL);
        if (!data) {
            data = HuDataSelHeapReadNum(DATANUM(charDataDirTbl[charNo][4], dataNum), HU_MEMNUM_OVL, HEAP_MODEL);
        }
    } else {
        for (i = 0; i < CHARNO_MAX; i++) {
            if (dir == charDataDirTbl[i][5]) {
                break;
            }
        }
        if (i != CHARNO_MAX) {
            dataNum = DATANUM(charDataDirTbl[charNo][5], dataNum & 0xFFFF);
            data = HuDataReadNumHeapShortForce(dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        } else {
            data = HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        }
    }
    return data;
}

// Per-player setup: creates the minigame player and its extra models/motions
void fn_1_8A98(OMOBJ *obj)
{
    M520Work *work;
    MGACTOR_PARAM actorParam;
    MGACTOR_COLMAP_POLY poly;
    s32 order[4] = { 0, 1, 2, 3 };
    Vec endPos;
    s32 count;
    s32 i;
    s32 j;

    count = 0;
    work = obj->data;
    memset(work, 0, 0x54);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grp) {
                order[count] = j;
                count++;
            }
        }
    }
    work->playerNo = obj->work[0];
    work->unk4 = order[work->playerNo];
    if (work->unk4 == 4) {
        work->unk4 = work->playerNo;
    }
    work->charNo = GwPlayerConf[work->unk4].charNo;
    work->unk8 = (work->charNo >= 9) ? 9 : work->charNo;
    work->padNo = (GwPlayerConf[work->unk4].type != 0) ? -1 : GwPlayerConf[work->unk4].padNo;
    work->aiLevel = (work->padNo != -1) ? 0 : GwPlayerConf[work->unk4].dif;
    work->state = 2;
    work->unk34 = 1.0f;
    actorParam.height = 150.0f;
    actorParam.radius = 40.0f;
    actorParam.param = work->playerNo;
    actorParam.type = 0;
    actorParam.attr = 0;
    actorParam.correctHookParam = 0;
    actorParam.narrowHook = NULL;
    actorParam.correctHook = NULL;
    lbl_1_bss_1A4[work->playerNo] = MgPlayerCreate(work->unk4, &actorParam, (work->playerNo == 0) ? 4 : 4, 1, 0x13, (work->playerNo == -1) ? lbl_1_data_138 : NULL);
    obj->mdlId[0] = lbl_1_bss_1A4[work->playerNo]->actor->mdlId;
    CharEffectLayerSet(3);
    if (work->playerNo == 0) {
        lbl_1_bss_1A4[work->playerNo]->actor->pos.x = 0.0f;
        lbl_1_bss_1A4[work->playerNo]->actor->pos.y = 600.0f;
        lbl_1_bss_1A4[work->playerNo]->actor->pos.z = 0.0f;
    } else {
        lbl_1_bss_1A4[work->playerNo]->actor->pos.x = (f64)(((work->playerNo != 1) ? 0 : 0) + 0x21C) * sin(M_PI * (f64)(work->playerNo * 0x78 + 0x3C) / 180.0);
        lbl_1_bss_1A4[work->playerNo]->actor->pos.y = 400.0f;
        lbl_1_bss_1A4[work->playerNo]->actor->pos.z = ((f64)(((work->playerNo != 1) ? 0 : 0) + 0x21C) * cos(M_PI * (f64)(work->playerNo * 0x78 + 0x3C) / 180.0)) - 25.0;
    }
    MgPlayerVibrateCreate(lbl_1_bss_1A4[work->playerNo]);
    endPos = lbl_1_bss_1A4[work->playerNo]->actor->pos;
    endPos.y = -500.0f;
    if (MgActorColMapPolyGet(&lbl_1_bss_1A4[work->playerNo]->actor->pos, &endPos, 0xFFFF, &poly) != 0) {
        poly.pos.y += 75.0f;
        // ORIGINAL BUG: the original passes the MGPLAYER itself, not its actor (matches the object code)
        MgActorPosUpdate((MGACTOR *)lbl_1_bss_1A4[work->playerNo], &poly.pos);
        lbl_1_bss_1A4[work->playerNo]->actor->pos.y = poly.pos.y;
    }
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelShadowSet(obj->mdlId[0]);
    Hu3DModelAmbSet(obj->mdlId[0], 1.0f, 0.5f, 0.5f);
    if (work->playerNo == 0) {
        s32 dataNum;

        dataNum = charDataDirTbl[work->charNo][0];
        obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[1], 1);
        Hu3DModelShadowSet(obj->mdlId[1]);
        Hu3DModelAmbSet(obj->mdlId[1], 1.0f, 0.5f, 0.5f);
    }
    lbl_1_bss_1A4[work->playerNo]->modeFunc[0xA] = fn_1_A08;
    if (work->playerNo == 0) {
        s32 deadNum; // NONMATCHING-HACK: unused local with a dead store present in the original

        deadNum = 0x8C002F;
        obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[1], fn_1_8918(work->charNo, 0x8C0000));
        obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[1], fn_1_8918(work->charNo, 0x870075));
        obj->mtnId[2] = Hu3DJointMotion(obj->mdlId[1], fn_1_8918(work->charNo, 0x8C002F));
        Hu3DMotionSet(obj->mdlId[1], obj->mtnId[0]);
    } else {
        lbl_1_bss_1A4[work->playerNo]->omObj->mtnId[10] = CharMotionCreate(work->charNo, (work->playerNo == 0) ? 0x8C002F : 0x8C0006);
    }
    lbl_1_bss_1A4[work->playerNo]->omObj->mtnId[11] = CharMotionCreate(work->charNo, (work->playerNo == 0) ? 0x870075 : 0x8C0015);
    if (work->playerNo == 0) {
        lbl_1_bss_1A4[work->playerNo]->omObj->mtnId[12] = CharMotionCreate(work->charNo, 0x8C0031);
        lbl_1_bss_15C = lbl_1_bss_1A4[work->playerNo]->modeFunc[0];
        lbl_1_bss_1A4[work->playerNo]->modeFunc[0] = fn_1_698;
        lbl_1_bss_158 = lbl_1_bss_1A4[work->playerNo]->modeFunc[5];
        lbl_1_bss_1A4[work->playerNo]->modeFunc[5] = fn_1_90C;
        lbl_1_bss_1A4[work->playerNo]->modeFunc[0xC] = fn_1_B04;
    }
    obj->objFunc = fn_1_B70;
}

void fn_1_9860(OMOBJ *obj)
{
    obj->objFunc = fn_1_5F90;
}

void ObjectSetup(void)
{
    OSReport("******* M520 ObjectSetup *********\n");
    lbl_1_bss_19C = MgActorObjectSetup();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    CZoom = 5000.0f;
    Center.x = 0.0f;
    Center.y = 30.0f;
    Center.z = 0.0f;
    CRot.x = -70.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 1425.0f;
    Center.x = 0.0f;
    Center.y = 505.0f;
    Center.z = 0.0f;
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Hu3DLighInit();
    {
        Vec lightPos = { 0.0f, 5000.0f, 0.0f };
        Vec lightDir = { 0.0f, -1.0f, -0.5f };
        GXColor lightColor = { 0xFF, 0xFF, 0xFF, 0xFF };

        lbl_1_bss_190[0] = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    }
    Hu3DGLightStaticSet(lbl_1_bss_190[0], 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_190[0]);
    {
        Vec shadowPos;
        Vec shadowUp;
        Vec shadowTarget;

        shadowPos.x = 0.0f;
        shadowPos.y = 10000.0f;
        shadowPos.z = 0.0f;
        shadowUp.x = 0.0f;
        shadowUp.y = 1.0f;
        shadowUp.z = 0.0f;
        shadowTarget.x = 0.0f;
        shadowTarget.y = 0.0f;
        shadowTarget.z = -0.1f;
        Hu3DShadowCreate(8.5f, 5000.0f, 13000.0f);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    }
    lbl_1_bss_198 = -1;
    lbl_1_data_9C = -1;
    lbl_1_bss_16C[0] = GXGetTexBufferSize(640, 480, GX_TF_RGBA8, GX_FALSE, 0);
    lbl_1_bss_168 = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_16C[0], HU_MEMNUM_OVL);
    lbl_1_bss_164 = GXGetTexBufferSize(32, 32, GX_TF_IA8, GX_FALSE, 0);
    lbl_1_bss_160 = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_164, HU_MEMNUM_OVL);
    MgSeqCreate(&lbl_1_data_A8);
}

void fn_1_9CE0(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_1B4 = omAddObjEx(lbl_1_bss_19C, 0x64, 0x16, 2, 1, fn_1_7ED8);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_1B8[i] = omAddObjEx(lbl_1_bss_19C, 0x66, 2, 3, 0, fn_1_8A98);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x54, HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_1C8 = omAddObjEx(lbl_1_bss_19C, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_1CC = omAddObjEx(lbl_1_bss_19C, 0x67, 0, 0, -1, fn_1_9860);
    MgSeqModeNext();
}

void fn_1_9E18(s16 mode, s16 frameNo)
{
    M520Work *work;
    s32 i;

    MgSeqModeNext();
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_1B8[i]->data;
    }
    if (lbl_1_bss_198 >= 0) {
        GameMesKill(lbl_1_bss_198);
    }
    GameMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_A4, 1);
}

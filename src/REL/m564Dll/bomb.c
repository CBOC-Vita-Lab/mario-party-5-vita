#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/frand.h"
#include "game/memory.h"
#include "game/data.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "math.h"
#include "string.h"

#include "REL/m564Dll.h"

typedef struct M564Launcher_s {
    s16 mdl;     //0x00
    s16 state;   //0x02
    Point3d pos; //0x04
    s16 bombNo;  //0x10
    s16 timer;   //0x12
} M564Launcher;

void MgActorColMaskSet(MGACTOR *actorP, u32 mask); // TODO(shared header): game/mg/actman.h
void MgActorPosGet(MGACTOR *actorP, HuVecF *pos); // TODO(shared header): game/mg/actman.h

void fn_1_5EA8(s16 no, Point3d *out);
void fn_1_5F08(s16 no);
s16 fn_1_5FDC(Point3d *pos);

void fn_1_60E8(void);
s32 fn_1_6404(void);
void fn_1_64B8(s16 layerNo);
void fn_1_653C(void);
void fn_1_6858(void);
void fn_1_6990(M564Bomb *bomb);
void fn_1_6A14(M564Bomb *bomb);
void fn_1_6A78(M564Bomb *bomb);
void fn_1_6B04(M564Bomb *bomb);
void fn_1_6BA0(M564Bomb *bomb);
void fn_1_6CA8(M564Bomb *bomb);
void fn_1_6EB4(M564Bomb *bomb);
void fn_1_7154(M564Bomb *bomb);
void fn_1_7210(M564Bomb *bomb, s32 explode);
void fn_1_7430(M564Bomb *bomb);
void fn_1_74C4(M564Bomb *bomb, s16 motNo);
int fn_1_75A4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_7674(MGACTOR *actor, int param);
void fn_1_76D8(OMOBJ *obj);
s16 fn_1_8340(Point3d *pos, f32 rotY);
s32 fn_1_84E8(Point3d *a, Point3d *b, f32 radius);
s32 fn_1_8558(Point3d *pos, f32 radius, f32 height);
void fn_1_86D8(s16 bombNo, s16 playerNo);
void fn_1_87B4(s16 bombNo, s16 playerNo);
void fn_1_89EC(s16 bombNo);
s32 fn_1_8D60(s16 no);
void fn_1_8DEC(void);
s32 fn_1_8EC8(void);
void fn_1_8F6C(void);
s32 fn_1_902C(Point3d *pos, Point3d *out);
void fn_1_91FC(s32 no, Point3d *out);
void fn_1_9344(OMOBJ *obj);
void fn_1_95D4(void);
s16 fn_1_9810(void);
void fn_1_98AC(s16 launcherNo, s16 bombNo);

static MGACTOR_PARAM lbl_1_data_200 = { 30.0f, 30.0f, 4, 5, fn_1_75A4, 0, 0, fn_1_7674 };
static s32 lbl_1_data_220[3] = { 0x770011, 0x770012, 0x770013 };
static Point3d lbl_1_data_22C = { 0.0f, -10.0f, 0.0f };

static s16 lbl_1_bss_118;
static M564Launcher lbl_1_bss_11C[10];
static s16 lbl_1_bss_1E4;
static s16 lbl_1_bss_1E6;
M564Bomb *lbl_1_bss_1E8[15];

#define M564_RAD(x) ((3.141592653589793 * (f64) (x)) / 180.0)

void fn_1_60E8(void) {
    OMOBJ *obj;
    s32 i;
    s32 j;
    M564Bomb *bomb;
    s16 mot;

    lbl_1_bss_118 = Hu3DModelCreate(HuDataSelHeapReadNum(0x770015, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_118, 1U);
    Hu3DModelAttrSet(lbl_1_bss_118, 0x40000002U);
    for (i = 0; i < 0xF; i++) {
        obj = omAddObjEx(lbl_1_bss_F8, (s16) (i + 0x1100), 0U, 0U, -1, fn_1_76D8);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x5C, 0x10000000U);
        bomb = obj->data;
        lbl_1_bss_1E8[i] = bomb;
        memset(bomb, 0, 0x5C);
        bomb->idx = i;
        bomb->unk4 = Hu3DModelCreate(HuDataSelHeapReadNum(0x770010, 0x10000000, HEAP_MODEL));
        for (j = 0; j < 3; j++) {
            mot = Hu3DJointMotion(bomb->unk4, HuDataSelHeapReadNum(lbl_1_data_220[j], 0x10000000, HEAP_MODEL));
            bomb->mot[j] = mot;
        }
        bomb->unkE = -1;
        fn_1_74C4(bomb, 0);
        Hu3DModelLayerSet(bomb->unk4, 2);
        Hu3DModelAttrSet(bomb->unk4, 0x40000001U);
        Hu3DModelAttrSet(bomb->unk4, 1U);
        Hu3DModelScaleSet(bomb->unk4, 0.55f, 0.55f, 0.55f);
        bomb->unk6 = Hu3DModelLink(lbl_1_bss_118);
        Hu3DModelLayerSet(bomb->unk6, 1);
        Hu3DModelScaleSet(bomb->unk6, 0.55f, 0.55f, 0.55f);
        Hu3DModelAttrSet(bomb->unk6, 0x40000002U);
        Hu3DModelAttrSet(bomb->unk6, 1U);
        bomb->actor = MgActorCreate(&lbl_1_data_200, bomb->unk4);
        MgActorPauseOn(bomb->actor);
        lbl_1_data_200.param += 1;
        MgActorColAttrSet(bomb->actor, 0x40U);
        bomb->unk20 = 0;
        bomb->unk58 = 0;
        bomb->unk1A = -1;
    }
    lbl_1_bss_1E4 = 0;
    lbl_1_bss_1E6 = Hu3DModelCreate(HuDataSelHeapReadNum(0x770014, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1E6, 1U);
    Hu3DModelAttrSet(lbl_1_bss_1E6, 0x40000002U);
    Hu3DModelLayerSet(lbl_1_bss_1E6, 5);
    fn_1_95D4();
    Hu3DLayerHookSet(1, fn_1_64B8);
}

s32 fn_1_6404(void) {
    s32 max;
    u32 time;

    time = MgSeqTimerValueGet();
    if (time < 0x708U) {
        max = 0xF;
    } else if (time < 0x834U) {
        max = 0xD;
    } else if (time < 0x960U) {
        max = 0xC;
    } else if (time < 0xA8CU) {
        max = 0xB;
    } else if (time < 0xBB8U) {
        max = 0xA;
    } else if (time < 0xCE4U) {
        max = 8;
    } else {
        max = 6;
    }
    return max <= lbl_1_bss_1E4;
}

void fn_1_64B8(s16 layerNo) {
    s32 i;
    M564Bomb *bomb;

    for (i = 0; i < 0xF; i++) {
        bomb = lbl_1_bss_1E8[i];
        if (bomb->unk20 != 0) {
            fn_1_6A14(bomb);
            Hu3DModelPosSet(bomb->unk6, bomb->pos.x, 0.1f, bomb->pos.z);
        }
    }
}

void fn_1_653C(void) {
    M564Bomb *bomb;
    s32 max;
    u32 time;
    s32 i;

    time = MgSeqTimerValueGet();
    if (time < 0x708U) {
        max = 0xF;
    } else if (time < 0x834U) {
        max = 0xD;
    } else if (time < 0x960U) {
        max = 0xC;
    } else if (time < 0xA8CU) {
        max = 0xB;
    } else if (time < 0xBB8U) {
        max = 0xA;
    } else if (time < 0xCE4U) {
        max = 8;
    } else {
        max = 6;
    }
    if (lbl_1_bss_1E4 < max) {
        bomb = NULL;
        for (i = 0; i < 0xF; i++) {
            if (lbl_1_bss_1E8[i]->unk20 == 0) {
                bomb = lbl_1_bss_1E8[i];
                break;
            }
        }
        if (bomb != NULL) {
            bomb->unk18 = fn_1_9810();
            if (bomb->unk18 != -1) {
                fn_1_98AC(bomb->unk18, bomb->idx);
                MgActorPosUpdate(bomb->actor, &bomb->pos);
                Hu3DModelAttrReset(bomb->unk4, 1U);
                Hu3DModelAttrReset(bomb->unk6, 1U);
                MgActorPauseOff(bomb->actor, &bomb->pos);
                MgActorColMaskSet(bomb->actor, 2);
                bomb->actor->gravity = 130.0f;
                bomb->actor->velY = 0.0f;
                fn_1_7430(bomb);
                bomb->dest.x = 0.0f;
                bomb->dest.z = 0.0f;
                bomb->unk20 = 1;
                bomb->unkE = -1;
                fn_1_74C4(bomb, 1);
                bomb->unk22 = (s16) (frandmod(0xB4U) + 0x1A4);
                bomb->unk12 = -1;
                bomb->unk2C = 0;
                bomb->unk1A = -1;
                bomb->unk58 = 0;
                if (((s32) frandmod(0x64U) < 0x14) && (MgSeqTimerValueGet() < 0x28U)) {
                    if ((s32) frandmod(0x64U) < 0x32) {
                        bomb->type = 1;
                    } else {
                        bomb->type = 2;
                    }
                    bomb->unk28 = 2.4f + ((f32) (s32) frandmod(0x3BU) / 100.0f);
                } else {
                    bomb->type = 0;
                    bomb->unk28 = 1.0f + ((f32) (s32) frandmod(0xC8U) / 100.0f);
                }
                lbl_1_bss_1E4 += 1;
            }
        }
    }
}

void fn_1_6858(void) {
    M564Bomb *bomb;

    bomb = lbl_1_bss_1E8[0];
    bomb->pos.x = -195.0f;
    bomb->pos.y = 0.0f;
    bomb->pos.z = -195.0f;
    MgActorPosUpdate(bomb->actor, &bomb->pos);
    Hu3DModelAttrReset(bomb->unk4, 1U);
    Hu3DModelAttrReset(bomb->unk6, 1U);
    MgActorPauseOff(bomb->actor, &bomb->pos);
    MgActorColMaskSet(bomb->actor, 3);
    bomb->actor->gravity = 130.0f;
    bomb->actor->velY = 0.0f;
    bomb->actor->rotY = 45.0f;
    bomb->unk24 = 0x3E7;
    bomb->unk20 = 3;
    bomb->unkE = -1;
    fn_1_74C4(bomb, 0);
    bomb->unk22 = 0x3E7;
    bomb->unk12 = -1;
    bomb->unk2C = 0;
    bomb->unk1A = -1;
    lbl_1_bss_1E4 += 1;
}

void fn_1_6990(M564Bomb *bomb) {
    Hu3DModelAttrSet(bomb->unk4, 1U);
    Hu3DModelAttrSet(bomb->unk6, 1U);
    MgActorPauseOn(bomb->actor);
    bomb->unk20 = 0;
    bomb->pos.x = bomb->pos.y = bomb->pos.z = 0.0f;
    lbl_1_bss_1E4 -= 1;
}

void fn_1_6A14(M564Bomb *bomb) {
    if (bomb->unk20 == 5) {
        fn_1_5EA8(bomb->unk1A, &bomb->pos);
        PSVECAdd(&bomb->pos, &lbl_1_data_22C, &bomb->pos);
        return;
    }
    MgActorPosGet(bomb->actor, &bomb->pos);
}

void fn_1_6A78(M564Bomb *bomb) {
    if (bomb->unkE == 2) {
        bomb->unk20 = 3;
        bomb->unk24 = 0x3E7;
        return;
    }
    bomb->unk20 = 2;
    fn_1_74C4(bomb, 1);
    MgActorColMaskSet(bomb->actor, 3);
    if (bomb->type == 0) {
        fn_1_7430(bomb);
        return;
    }
    bomb->unk16 = fn_1_5FDC(&bomb->pos);
}

void fn_1_6B04(M564Bomb *bomb) {
    if ((lbl_1_bss_24 != 3) && (bomb->unk22 > 0)) {
        bomb->unk22--;
        if (bomb->unk22 == 0x78) {
            if (bomb->unk20 == 2) {
                bomb->unk20 = 3;
            }
            bomb->unk24 = 0x3E7;
            fn_1_74C4(bomb, 2);
        }
        if (bomb->unk22 == 0) {
            fn_1_7404(bomb);
        }
    }
}

void fn_1_6BA0(M564Bomb *bomb) {
    Vec vec;
    f32 dist;

    dist = fn_1_13F0(&bomb->pos, &bomb->dest, &vec);
    bomb->actor->rotY = 180.0 * (atan2(vec.x, vec.z) / 3.141592653589793);
    bomb->actor->vel.z = bomb->unk28;
    if (dist < 440.0f) {
        fn_1_6A78(bomb);
    }
}

void fn_1_6CA8(M564Bomb *bomb) {
    Vec vec;
    f32 dist;
    f32 len;

    switch (bomb->type) {
        case 0:
            break;
        case 2:
            bomb->unk16 = fn_1_5FDC(&bomb->pos);
        case 1:
            if (fn_1_5E5C(bomb->unk16) != 0) {
                fn_1_6A78(bomb);
            } else {
                MgActorPosGet(lbl_1_bss_100[bomb->unk16]->player->actor, &bomb->dest);
            }
            break;
    }
    dist = fn_1_13F0(&bomb->pos, &bomb->dest, &vec);
    if (dist == 0.0f) {
        len = 0.0f;
    } else {
        PSVECNormalize(&vec, &vec);
        PSVECScale(&vec, &vec, bomb->unk28);
        len = PSVECMag(&vec);
    }
    if (len >= dist) {
        bomb->unk20 = 3;
        bomb->unk24 = (s16) (frandmod(0x78U) + 0x3C);
        fn_1_74C4(bomb, 0);
        return;
    }
    bomb->actor->rotY = fn_1_38D0(bomb->actor->rotY, 180.0 * (atan2(vec.x, vec.z) / 3.141592653589793), 5.0f);
    bomb->actor->vel.z = bomb->unk28;
}

void fn_1_6EB4(M564Bomb *bomb) {
    Vec goal;
    Vec cur;
    Vec tmp;
    f32 ang;
    f32 rot;
    f32 diff;

    if (fn_1_5E5C(bomb->unk1A) != 0) {
        bomb->unk1A = -1;
        fn_1_6A78(bomb);
        return;
    }
    rot = bomb->actor->rotY;
    ang = lbl_1_bss_100[bomb->unk1A]->player->actor->rotY;
    diff = fn_1_1338(rot, ang);
    if (fabs(diff) > 90.0f) {
        ang += 180.0f;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
    }
    bomb->actor->rotY = fn_1_38D0(rot, ang, 5.0f);
    MgActorPosGet(lbl_1_bss_100[bomb->unk1A]->player->actor, &goal);
    MgActorPosGet(bomb->actor, &cur);
    ang = lbl_1_bss_100[bomb->unk1A]->player->actor->rotY;
    goal.x = goal.x + (50.0 * sin(M564_RAD(ang)));
    goal.z = goal.z + (50.0 * cos(M564_RAD(ang)));
    goal.y = cur.y;
    fn_1_37AC(&cur, &goal, &tmp, 15.0f);
    MgActorPosSet(bomb->actor, &cur);
}

void fn_1_7154(M564Bomb *bomb) {
    f32 speed;

    if (bomb->unk58 != 0) {
        speed = 5.0f;
    } else {
        speed = 20.0f;
    }
    if (bomb->unk1C == 0.0f) {
        bomb->actor->vel.z = speed;
    } else {
        bomb->actor->vel.z = -speed;
    }
    bomb->unk2C++;
    if ((bomb->unk58 != 0) && (bomb->unk2C == 0xA)) {
        fn_1_7404(bomb);
    }
}

void fn_1_7210(M564Bomb *bomb, s32 explode) {
    Vec pos;
    f32 dist;
    s32 i;

    if (bomb->unk20 != 7) {
        if (bomb->unk20 == 5) {
            fn_1_5F08(bomb->unk1A);
        }
        Hu3DModelAttrSet(bomb->unk4, 1U);
        Hu3DModelAttrSet(bomb->unk6, 1U);
        MgActorPauseOn(bomb->actor);
        bomb->unk12 = Hu3DModelLink(lbl_1_bss_1E6);
        Hu3DModelAttrReset(bomb->unk12, 1U);
        Hu3DModelAttrReset(bomb->unk12, 0x40000002U);
        Hu3DModelLayerSet(bomb->unk12, 5);
        Hu3DModelPosSetV(bomb->unk12, &bomb->pos);
        Hu3DModelScaleSet(bomb->unk12, 0.55f, 0.55f, 0.55f);
        bomb->explPos = bomb->pos;
        bomb->unk20 = 7;
        bomb->unk26 = 0;
        bomb->unk22 = 0;
        bomb->unk1A = -1;
        if (explode != 0) {
            fn_1_14D0(&bomb->pos, 0x8D8);
        }
        for (i = 0; i < 4; i++) {
            if (fn_1_5E5C(i) == 0) {
                MgActorPosGet(lbl_1_bss_100[i]->player->actor, &pos);
                dist = fn_1_13A4(&bomb->explPos, &pos);
                if (dist < 200.0f) {
                    omVibrate(i, 0x14, 4, 2);
                } else if (dist < 400.0f) {
                    omVibrate(i, 0xC, 6, 6);
                }
            }
        }
    }
}

void fn_1_7404(M564Bomb *bomb) {
    fn_1_7210(bomb, 1);
}

void fn_1_7430(M564Bomb *bomb) {
    s32 i;

    for (i = 0; i < 0xA; i++) {
        fn_1_118C(&lbl_1_data_D8, 50.0f, 440.0f, &bomb->dest);
        bomb->dest.y = bomb->pos.y;
        if (fn_1_13A4(&bomb->dest, &bomb->pos) > 200.0f) {
            break;
        }
    }
}

void fn_1_74C4(M564Bomb *bomb, s16 motNo) {
    if ((bomb->unkE != motNo) && ((bomb->unkE != 2) || (motNo != 0))) {
        bomb->unkE = motNo;
        Hu3DModelAttrReset(bomb->unk4, 0x40000002U);
        Hu3DModelAttrSet(bomb->unk4, 0x40000001U);
        Hu3DMotionSet(bomb->unk4, bomb->mot[motNo]);
        if (motNo == 0) {
            Hu3DMotionTimeSet(bomb->unk4, (f32) (s32) (frandmod(0x32U) + 0xA));
        }
    }
}

int fn_1_75A4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b) {
    M564Bomb *bomb;

    bomb = lbl_1_bss_1E8[a->paramB - 4];
    if ((bomb->unk1A != -1) && (bomb->unk1A == b->paramB)) {
        return 0;
    }
    if (bomb->unk20 == 6) {
        if (b->paramB < 4) {
            MgPlayerAttrSet(lbl_1_bss_100[b->paramB]->player, 0x300U);
        }
        fn_1_7210(bomb, 1);
        return 0;
    }
    return 1;
}

void fn_1_7674(MGACTOR *actor, int param) {
    M564Bomb *bomb;

    bomb = lbl_1_bss_1E8[actor->param - 4];
    if (bomb->unk20 == 6) {
        fn_1_7210(bomb, 1);
    }
}

void fn_1_76D8(OMOBJ *obj) {
    M564Bomb *bomb;

    bomb = obj->data;
    if (bomb->unk20 != 0) {
        fn_1_6A14(bomb);
        fn_1_6B04(bomb);
        switch (bomb->unk20) {
            case 1:
                fn_1_6BA0(bomb);
                break;
            case 2:
                fn_1_6CA8(bomb);
                break;
            case 3:
                if (bomb->unk24-- == 0) {
                    fn_1_6A78(bomb);
                }
                break;
            case 4:
                fn_1_6EB4(bomb);
                break;
            case 6:
                fn_1_7154(bomb);
                break;
            case 7:
                bomb->unk26++;
                if (Hu3DMotionEndCheck(bomb->unk12) != 0) {
                    fn_1_6990(bomb);
                    Hu3DModelKill(bomb->unk12);
                    bomb->unk12 = -1;
                }
                break;
            case 8:
                bomb->actor->rotY = fn_1_38D0(bomb->actor->rotY, 0.0f, 15.0f);
                if (fabs(bomb->actor->rotY) < 0.1f) {
                    fn_1_74C4(bomb, 0);
                }
                break;
        }
    }
}

s16 fn_1_8340(Point3d *pos, f32 rotY) {
    Vec vec;
    f32 ang;
    f32 dist;
    f32 minDist;
    s32 found;
    s32 i;

    minDist = 9999.0f;
    found = -1;
    for (i = 0; i < 0xF; i++) {
        if ((lbl_1_bss_1E8[i]->unk20 != 0) && (lbl_1_bss_1E8[i]->unk20 <= 3)) {
            dist = fn_1_13F0(pos, &lbl_1_bss_1E8[i]->pos, &vec);
            if (!(dist > 120.0f)) {
                ang = 180.0 * (atan2(vec.x, vec.z) / 3.141592653589793);
                ang = fabs(fn_1_1338(rotY, ang));
                if (ang < 40.0f && dist < minDist) {
                    minDist = dist;
                    found = i;
                }
            }
        }
    }
    return found;
}

s32 fn_1_84E8(Point3d *a, Point3d *b, f32 radius) {
    f32 dist;

    dist = fn_1_13A4(b, a);
    if (dist < (70.0f + radius)) {
        return 1;
    }
    return 0;
}

s32 fn_1_8558(Point3d *pos, f32 radius, f32 height) {
    s32 i;

    for (i = 0; i < 0xF; i++) {
        if ((lbl_1_bss_1E8[i]->unk20 == 7) && (lbl_1_bss_1E8[i]->unk26 <= 0x14) && !(lbl_1_bss_1E8[i]->explPos.y > (70.0f + (pos->y + height))) && !(lbl_1_bss_1E8[i]->explPos.y < (pos->y - 70.0f))) {
            if (fn_1_84E8(&lbl_1_bss_1E8[i]->explPos, pos, radius) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

void fn_1_86D8(s16 bombNo, s16 playerNo) {
    M564Bomb *bomb;

    bomb = lbl_1_bss_1E8[bombNo];
    bomb->unk20 = 4;
    bomb->unk1A = playerNo;
    fn_1_74C4(bomb, 0);
}

void fn_1_87B4(s16 bombNo, s16 playerNo) {
    M564Bomb *bomb;
    f32 diff;
    f32 rotA;
    f32 rotB;

    bomb = lbl_1_bss_1E8[bombNo];
    MgActorPauseOn(bomb->actor);
    bomb->unk20 = 5;
    bomb->unk1A = playerNo;
    Hu3DModelPosSetV(bomb->unk4, &lbl_1_data_22C);
    rotA = lbl_1_bss_100[playerNo]->player->actor->rotY;
    rotB = bomb->actor->rotY;
    diff = rotA - rotB;
    diff = fabs(fn_1_1338(rotA, rotB));
    if (diff <= 90.0f) {
        bomb->unk1C = 0.0f;
        Hu3DModelRotSet(bomb->unk4, 0.0f, 0.0f, 0.0f);
    } else {
        bomb->unk1C = 180.0f;
        Hu3DModelRotSet(bomb->unk4, 0.0f, 180.0f, 0.0f);
    }
    fn_1_74C4(bomb, 0);
}

void fn_1_89EC(s16 bombNo) {
    Point3d pos;
    f32 ang;
    M564Bomb *bomb;

    bomb = lbl_1_bss_1E8[bombNo];
    bomb->unk20 = 6;
    if (bomb->unk58 != 0) {
        bomb->actor->velY = 20.0f + (20.0f * ((-1.0f + sqrtf(200001.0f)) / 2.0f));
    } else {
        bomb->actor->velY = 130.0f + (130.0f * ((-1.0f + sqrtf(124.07692f)) / 2.0f));
    }
    ang = lbl_1_bss_100[bomb->unk1A]->player->actor->rotY;
    bomb->unk30 = ang;
    ang = ang + bomb->unk1C;
    if (ang > 180.0f) {
        ang -= 360.0f;
    }
    bomb->actor->rotY = ang;
    fn_1_5EA8(bomb->unk1A, &pos);
    PSVECAdd(&pos, &lbl_1_data_22C, &pos);
    MgActorPauseOff(bomb->actor, &pos);
    MgActorColMaskSet(bomb->actor, 6);
}

s32 fn_1_8D60(s16 no) {
    if (lbl_1_bss_1E8[no]->unk20 == 2) {
        return 1;
    }
    if (lbl_1_bss_1E8[no]->unk20 == 3) {
        return 1;
    }
    if (lbl_1_bss_1E8[no]->unk20 == 1) {
        return 1;
    }
    return 0;
}

void fn_1_8DEC(void) {
    s32 i;

    for (i = 0; i < 0xF; i++) {
        if (fn_1_8D60(i) != 0) {
            lbl_1_bss_1E8[i]->unk20 = 8;
        }
    }
}

s32 fn_1_8EC8(void) {
    s32 i;

    for (i = 0; i < 0xF; i++) {
        if (lbl_1_bss_1E8[i]->unk20 == 6) {
            return 0;
        }
        if (lbl_1_bss_1E8[i]->unk20 == 7) {
            return 0;
        }
        if (lbl_1_bss_1E8[i]->unk20 == 4) {
            return 0;
        }
    }
    return 1;
}

void fn_1_8F6C(void) {
    s32 i;

    for (i = 0; i < 0xF; i++) {
        if (lbl_1_bss_1E8[i]->unk20 == 8) {
            fn_1_74C4(lbl_1_bss_1E8[i], 2);
        }
    }
}

s32 fn_1_902C(Point3d *pos, Point3d *out) {
    Point3d diff;
    Point3d sum;
    s32 i;

    sum.x = sum.y = sum.z = 0.0f;
    for (i = 0; i < 0xF; i++) {
        if ((lbl_1_bss_1E8[i]->unk20 != 0) && (lbl_1_bss_1E8[i]->unk20 != 5) && (lbl_1_bss_1E8[i]->unk22 <= 0x78)) {
            if (fn_1_84E8(&lbl_1_bss_1E8[i]->pos, pos, 100.0f)) {
                PSVECSubtract(pos, &lbl_1_bss_1E8[i]->pos, &diff);
                diff.y = 0.0f;
                PSVECAdd(&sum, &diff, &sum);
            }
        }
    }
    if (PSVECMag(&sum) < 1.0f) {
        return 0;
    }
    PSVECNormalize(&sum, &sum);
    PSVECScale(&sum, &sum, 100.0f);
    PSVECAdd(pos, &sum, out);
    return 1;
}

void fn_1_91FC(s32 no, Point3d *out) {
    out->x = 550.0 * sin(M564_RAD(18.0f + (36.0f * (f32) no)));
    out->z = 550.0 * -cos(M564_RAD(18.0f + (36.0f * (f32) no)));
    out->y = 0.0f;
}

void fn_1_9344(OMOBJ *obj) {
    Point3d pos;
    M564Launcher *launcher;
    s32 i;

    for (i = 0; i < 0xA; i++) {
        launcher = &lbl_1_bss_11C[i];
        switch (launcher->state) {
            case 0:
                break;
            case 1:
                if (Hu3DMotionEndCheck(launcher->mdl) != 0) {
                    launcher->state = 2;
                }
                break;
            case 2:
                if ((lbl_1_bss_1E8[launcher->bombNo]->unk20 == 2) || (lbl_1_bss_1E8[launcher->bombNo]->unk20 == 5)) {
                    pos.x = 550.0 * sin(M564_RAD(18.0f + (36.0f * (f32) i)));
                    pos.z = 550.0 * -cos(M564_RAD(18.0f + (36.0f * (f32) i)));
                    pos.y = 0.0f;
                    fn_1_14D0(&pos, 0x8D7);
                    launcher->state = 3;
                    Hu3DMotionTimeSet(launcher->mdl, 19.0f);
                    Hu3DMotionStartEndSet(launcher->mdl, 19.0f, Hu3DMotionMaxTimeGet(launcher->mdl));
                }
                break;
            case 3:
                if (Hu3DMotionEndCheck(launcher->mdl) != 0) {
                    launcher->timer = 0;
                    launcher->bombNo = -1;
                    launcher->state = 4;
                }
                break;
            case 4:
                if (launcher->timer++ == 0x2D) {
                    launcher->state = 0;
                }
                break;
        }
    }
}

void fn_1_95D4(void) {
    s32 i;

    for (i = 0; i < 0xA; i++) {
        lbl_1_bss_11C[i].mdl = lbl_1_bss_8C[i + 6];
        lbl_1_bss_11C[i].state = 0;
        lbl_1_bss_11C[i].bombNo = -1;
        lbl_1_bss_11C[i].pos.x = 650.0 * sin(M564_RAD(18.0f + (36.0f * (f32) i)));
        lbl_1_bss_11C[i].pos.z = 650.0 * -cos(M564_RAD(18.0f + (36.0f * (f32) i)));
        lbl_1_bss_11C[i].pos.y = 0.0f;
        lbl_1_bss_11C[i].timer = 0;
        Hu3DMotionSpeedSet(lbl_1_bss_11C[i].mdl, 0.5f);
    }
    omAddObjEx(lbl_1_bss_F8, 0x1200, 0U, 0U, -1, fn_1_9344);
}

s16 fn_1_9810(void) {
    s32 free[10];
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 0xA; i++) {
        if (lbl_1_bss_11C[i].state == 0) {
            free[count++] = i;
        }
    }
    if (count == 0) {
        return -1;
    }
    return free[frandmod(count)];
}

void fn_1_98AC(s16 launcherNo, s16 bombNo) {
    Point3d pos;
    M564Launcher *launcher;

    launcher = &lbl_1_bss_11C[launcherNo];
    if (launcher->bombNo == -1) {
        lbl_1_bss_1E8[bombNo]->pos = launcher->pos;
        launcher->bombNo = bombNo;
        Hu3DModelAttrReset(launcher->mdl, 0x40000001U);
        Hu3DModelAttrReset(launcher->mdl, 0x40000002U);
        Hu3DMotionTimeSet(launcher->mdl, 0.0f);
        Hu3DMotionStartEndSet(launcher->mdl, 0.0f, 19.0f);
        launcher->state = 1;
        pos.x = 550.0 * sin(M564_RAD(18.0f + (36.0f * (f32) launcherNo)));
        pos.z = 550.0 * -cos(M564_RAD(18.0f + (36.0f * (f32) launcherNo)));
        pos.y = 0.0f;
        fn_1_14D0(&pos, 0x8D6);
    }
}

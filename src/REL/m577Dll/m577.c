#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/frand.h"
#include "game/esprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/mg/actman.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/process.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "game/charman.h"
#include "math.h"

#include "REL/m577Dll.h"

#undef NULL
#define NULL 0

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Large boat/cart object (0x64 bytes, two of them at work+0x990)
typedef struct M577Boat_s {
    /* 0x00 */ float unk0;
    /* 0x04 */ s16 id[15];
    /* 0x22 */ s16 sub[11];
    /* 0x38 */ s16 id2[2];
    /* 0x3C */ s16 sub2[11];
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 id56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
} M577Boat;

// Effect/particle emitter state (0x4EC bytes, three at work+0xC04)
typedef struct M577Eff_s {
    /* 0x000 */ Vec p0[32];
    /* 0x180 */ Vec p1[32];
    /* 0x300 */ Vec p2[32];
    /* 0x480 */ Vec anchorA;
    /* 0x48C */ Vec anchorB;
    /* 0x498 */ float unk498;
    /* 0x49C */ float unk49C;
    /* 0x4A0 */ float unk4A0;
    /* 0x4A4 */ float unk4A4;
    /* 0x4A8 */ s32 count;
    /* 0x4AC */ s16 id[32];
} M577Eff;

// Split-screen state
typedef struct M577Split_s {
    /* 0x00 */ float x;
    /* 0x04 */ float unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} M577Split;

// Main work of the minigame (0x1BA4 bytes)
typedef struct M577Work_s {
    /* 0x0000 */ M577Player *player[4];
    /* 0x0010 */ M577Team team[2];
    /* 0x00A8 */ M577Pool pool;
    /* 0x00B0 */ M577PoolNode nodes[0x6C];
    /* 0x0920 */ M577Cam cam[2];
    /* 0x0990 */ M577Boat boat[2];
    /* 0x0A58 */ M577Split split;
    /* 0x0A64 */ M577Ent ent[4];
    /* 0x0C04 */ M577Eff eff[3];
    /* 0x1AC8 */ M577Path path;
    /* 0x1AD4 */ M577Sub sub;
    /* 0x1B04 */ M577EffectWork effect[5];
    /* 0x1B54 */ float unk1B54;
    /* 0x1B58 */ s16 esp[3];
    /* 0x1B5E */ s16 winner;
    /* 0x1B60 */ s16 state;
    /* 0x1B62 */ s16 timer;
    /* 0x1B64 */ s16 unk1B64;
    /* 0x1B66 */ s16 unk1B66;
    /* 0x1B68 */ s16 ids[25];
    /* 0x1B9A */ s16 ids2[4];
    /* 0x1BA2 */ u8 pad1BA2[2];
} M577Work;

void ObjectSetup(void);
void fn_1_1F4(s16 mode, s16 frameNo);
void fn_1_314(s16 mode, s16 frameNo);
void fn_1_798(s16 mode, s16 frameNo);
void fn_1_7EC(s16 mode, s16 frameNo);
void fn_1_B0C(s16 mode, s16 frameNo);
void fn_1_BF8(s16 mode, s16 frameNo);
void fn_1_1600(s16 mode, s16 frameNo);
void fn_1_1790(s16 mode, s16 frameNo);
void fn_1_17CC(s16 mode, s16 frameNo);
void fn_1_1870(OMOBJ *obj);
void fn_1_1B40(OMOBJ *obj);
void fn_1_1BC4(void);
void fn_1_1BC8(OMOBJ *obj);
void fn_1_1C4C(OMOBJ *obj);
void fn_1_1CF0(void);
void fn_1_1CF4(M577Work *work);
void fn_1_1D50();
void fn_1_1DD8(M577Work *work);
void fn_1_1FEC(M577Split *split);
void fn_1_2044(M577Split *split);
void fn_1_225C();
void fn_1_2260(void);
void fn_1_2364(M577Cam *cam, s16 camNo);
void fn_1_23CC(M577Cam *cam);
void fn_1_263C(M577Pool *pool, M577PoolNode *nodes, s32 count);
M577PoolNode *fn_1_26C0(M577Pool *pool, M577PoolFunc func, void *data);
void fn_1_2714(M577PoolNode *node);
void fn_1_278C(M577Pool *pool);
void fn_1_286C(M577Work *work);
void fn_1_2B60(M577Eff *eff, s32 count);
void fn_1_3494(M577Team *team, s16 teamNo);
void fn_1_2E08(M577Eff *eff);
void fn_1_3AB8(M577Work *work);
void fn_1_3E10(M577Ent *ent, M577Player *player, s32 teamNo);
void fn_1_45AC(M577Boat *boat, u16 camNo);
void fn_1_579C(M577Boat *boat);
void fn_1_64BC(M577Player *player);
void fn_1_674C(M577Player *player);
void fn_1_6ACC(M577Player *player);
void fn_1_6D0C(M577Player *player);
void fn_1_703C();
void fn_1_72D0(M577Team *team);
void fn_1_7D24(M577Team *team);
void fn_1_85F4(M577Team *team);
void fn_1_8BB8(M577Team *team);
void fn_1_9380(M577Team *team);
void fn_1_9C08(M577Team *team);
void fn_1_A36C(M577Team *team);
void fn_1_A5CC(M577Team *team);
void fn_1_A754(M577Line *line, M577Vec2 *p1, M577Vec2 *p2);
float fn_1_A8D4(M577Line *line, M577Vec2 *pt);
float fn_1_A9D0(M577Line *line, float y);
void fn_1_AA4C(M577Work *work);
s32 fn_1_AB34(M577PoolNode *node);
s32 fn_1_AF68(M577PoolNode *node);
void fn_1_B134(M577Work *work);
void fn_1_B26C(M577Work *work);
s32 fn_1_B318(M577PoolNode *node);
s32 fn_1_B3CC(M577PoolNode *node);

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    0,
    fn_1_1F4,
    fn_1_314,
    fn_1_798,
    fn_1_7EC,
    fn_1_B0C,
    fn_1_BF8,
    fn_1_1600,
    fn_1_1790,
    fn_1_17CC,
};

s32 lbl_1_data_28[13][9] = {
    { 0x008C0000, 0x00870076, 0x00870075, 0x008C000A, 0x008C0009, 0x00870074, 0x008C0030, 0x008C0031, 0x008C0001 },
    { 0x00330000, 0x002E0076, 0x002E0075, 0x0033000A, 0x00330009, 0x002E0074, 0x00330030, 0x00330031, 0x00330001 },
    { 0x00B70000, 0x00B20076, 0x00B20075, 0x00B7000A, 0x00B70009, 0x00B20074, 0x00B70030, 0x00B70031, 0x00B70001 },
    { 0x00ED0000, 0x00E80076, 0x00E80075, 0x00ED000A, 0x00ED0009, 0x00E80074, 0x00ED0030, 0x00ED0031, 0x00ED0001 },
    { 0x00E60000, 0x00E10076, 0x00E10075, 0x00E6000A, 0x00E60009, 0x00E10074, 0x00E60030, 0x00E60031, 0x00E60001 },
    { 0x00170000, 0x00120076, 0x00120075, 0x0017000A, 0x00170009, 0x00120074, 0x00170030, 0x00170031, 0x00170001 },
    { 0x00E00000, 0x00DB0076, 0x00DB0075, 0x00E0000A, 0x00E00009, 0x00DB0074, 0x00E00030, 0x00E00031, 0x00E00001 },
    { 0x002D0000, 0x00280076, 0x00280075, 0x002D000A, 0x002D0009, 0x00280074, 0x002D0030, 0x002D0031, 0x002D0001 },
    { 0x00C90000, 0x00C40076, 0x00C40075, 0x00C9000A, 0x00C90009, 0x00C40074, 0x00C90030, 0x00C90031, 0x00C90001 },
    { 0x00B00000, 0x009C0076, 0x009C0075, 0x00B0000A, 0x00B00009, 0x009C0074, 0x00B00030, 0x00B00031, 0x00B00001 },
    { 0x00B00000, 0x009C0076, 0x009C0075, 0x00B0000A, 0x00B00009, 0x009C0074, 0x00B00030, 0x00B00031, 0x00B00001 },
    { 0x00B00000, 0x009C0076, 0x009C0075, 0x00B0000A, 0x00B00009, 0x009C0074, 0x00B00030, 0x00B00031, 0x00B00001 },
    { 0x00B00000, 0x009C0076, 0x009C0075, 0x00B0000A, 0x00B00009, 0x009C0074, 0x00B00030, 0x00B00031, 0x00B00001 },
};

s32 lbl_1_data_1FC[25] = {
    0x840000, 0x840001, 0x840002, 0x840003, 0x840004, 0x840005, 0x840006, 0x840007, 0x840008, 0x840009,
    0x84000A, 0x84000B, 0x84000C, 0x840011, 0x84000D, 0x84000E, 0x84000F, 0x840010, 0x840012, 0x840013,
    0x840014, 0x840015, 0x840016, 0x840017, 0x840018,
};

s32 lbl_1_data_260[4] = { 0x840019, 0x84001A, 0x84001B, 0x84001C };

typedef struct M577CamInit_s {
    Vec target;
    float rotX;
    float rotY;
    float dist;
} M577CamInit;

M577CamInit lbl_1_data_270[2] = {
    { { 0.0f, 0.0f, -974.0f }, 90.0f, 21.0f, 7840.0f },
    { { 0.0f, 0.0f, 1118.0f }, 270.0f, 20.0f, 5010.0f },
};

s32 lbl_1_data_2A0[2] = { 0, 0 };

s32 lbl_1_data_2A8[13] = { 0x1FD, 0x1E9, 0x261, 0x2B1, 0x289, 0x1C1, 0x29D, 0x1D5, 0x275, 0x239, 0x24D, 0x225, 0x211 };

s32 lbl_1_bss_0[2];
s32 lbl_1_bss_8;
OMOBJ *lbl_1_bss_C;
HUPROCESS *lbl_1_bss_10;

const u16 lbl_1_rodata_10[4] = { 1, 2, 4, 8 };

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (*ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (*dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    OMOBJ *obj;
    M577Work *work;
    s32 i;

    lbl_1_bss_10 = omInitObjMan(10, 0x2000);
    omGameSysInit(lbl_1_bss_10);
    obj = omAddObjEx(lbl_1_bss_10, 0x65, 0, 0, -1, fn_1_1BC8);
    lbl_1_bss_C = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x1BA4, HU_MEMNUM_OVL);
    work = obj->data;
    work->unk1B66 = 0;
    fn_1_1DD8(work);
    fn_1_1D50(work);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_10, 0x64, 1, 9, 0, fn_1_1870);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x54, HU_MEMNUM_OVL);
        obj->work[0] = i;
        work->player[i] = obj->data;
    }
    fn_1_1CF4(work);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1F4(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;

    work->unk1B66 = 0;
    work->state = 0;
    fn_1_286C(work);
    fn_1_3AB8(work);
    fn_1_1FEC(&work->split);
    work->cam[0].rotX = lbl_1_data_270[0].rotX;
    work->cam[0].rotY = lbl_1_data_270[0].rotY;
    work->cam[0].dist = lbl_1_data_270[0].dist;
    work->cam[0].target.x = lbl_1_data_270[0].target.x;
    work->cam[0].target.y = lbl_1_data_270[0].target.y;
    work->cam[0].target.z = lbl_1_data_270[0].target.z;
    work->cam[1].rotX = lbl_1_data_270[0].rotX;
    work->cam[1].rotY = lbl_1_data_270[0].rotY;
    work->cam[1].dist = lbl_1_data_270[0].dist;
    work->cam[1].target.x = lbl_1_data_270[0].target.x;
    work->cam[1].target.y = lbl_1_data_270[0].target.y;
    work->cam[1].target.z = lbl_1_data_270[0].target.z;
    MgSeqModeNext();
}

void fn_1_314(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;
    M577Ent *ent;
    float t;
    float rotX;
    float y;
    float z;

    switch (work->state) {
        case 0:
            MgSeqModeChangeOff();
            work->unk1B64 = 0;
            work->timer = 0;
            ent = work->team[0].member[0]->ent;
            ent->pos.y -= -30.0f;
            ent->sub->pos.y -= 30.0f;
            Hu3DModelPosSetV(ent->id5C, &ent->pos);
            Hu3DModelPosSetV(ent->id60, &ent->pos);
            Hu3DModelPosSetV(ent->sub->id28, &ent->sub->pos);
            Hu3DModelPosSetV(ent->sub->id2C, &ent->sub->pos);
            HuAudFXPlay(0x940);
            work->state++;
        case 1:
            work->timer++;
            if (work->timer == 150) {
                work->state++;
            }
            t = (float)work->timer / 150.0f;
            rotX = -20.0 * (1.0 - sin(M_PI * (90.0f * t) / 180.0));
            z = 16000.0 * -sin(M_PI * rotX / 180.0);
            y = 16000.0 * cos(M_PI * rotX / 180.0) - 16000.0;
            work->cam[0].target.y = y + lbl_1_data_270[0].target.y;
            work->cam[0].target.z = z + lbl_1_data_270[0].target.z;
            work->cam[0].rotY = rotX + lbl_1_data_270[0].rotY;
            if (work->timer > 60 && work->timer <= 90) {
                ent = work->team[0].member[0]->ent;
                ent->pos.y += -1.0f;
                ent->sub->pos.y += 1.0f;
                Hu3DModelPosSetV(ent->id5C, &ent->pos);
                Hu3DModelPosSetV(ent->id60, &ent->pos);
                Hu3DModelPosSetV(ent->sub->id28, &ent->sub->pos);
                Hu3DModelPosSetV(ent->sub->id2C, &ent->sub->pos);
            }
            break;
        case 2:
            work->timer = 0;
            work->state++;
        case 3:
            work->timer++;
            if (work->timer == 30) {
                work->state++;
            }
            t = (float)work->timer / 30.0f;
            work->split.x = 640.0f * (1.0f - t) + 320.0f * t;
            break;
        case 4:
            espAttrReset(work->esp[0], 4);
            espAttrReset(work->esp[1], 4);
            espAttrReset(work->esp[2], 4);
            work->timer = 0;
            work->state++;
        case 5:
            work->timer++;
            if (work->timer == 30) {
                work->state++;
            }
            break;
        case 6:
            lbl_1_bss_8 = HuAudBGMPlay(0x34);
            Hu3DModelAttrSet(work->boat[0].id[4], 1);
            Hu3DModelAttrSet(work->boat[1].id[4], 1);
            MgSeqModeNext();
            break;
    }
    fn_1_2044(&work->split);
}

void fn_1_798(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;

    switch (work->unk1B64) {
        case 0:
            work->state = 0;
            work->unk1B64++;
        case 1:
            break;
    }
}

void fn_1_7EC(s16 mode, s16 frameNo)
{
    float prog1;
    float prog0;
    M577Work *work = lbl_1_bss_C->data;
    M577Team *team;

    switch (work->state) {
        case 0:
            Hu3DModelAttrReset(work->boat[0].id[6], 0x40000002);
            Hu3DModelAttrReset(work->boat[1].id[6], 0x40000002);
            HuAudFXPlayPan(0x941, 0x30);
            fn_1_26C0(&work->pool, fn_1_B3CC, &work->boat[1].unk58);
            work->boat[1].unk58 = 0;
            work->team[0].func = fn_1_72D0;
            work->team[1].func = fn_1_7D24;
            work->unk1B64 = 0;
            work->unk1B66 = 1;
            work->state++;
        case 1:
            team = &work->team[0];
            prog0 = team->progress / team->ref->lastY;
            team = &work->team[1];
            prog1 = team->progress / team->ref->lastY;
            if (prog0 >= 1.0f || prog1 >= 1.0f) {
                if (prog0 >= 1.0f && prog1 >= 1.0f) {
                    Hu3DModelAttrReset(work->boat[0].id[7], 0x40000002);
                    Hu3DModelAttrReset(work->boat[1].id[7], 0x40000002);
                    HuAudFXPlayPan(0x941, 0x30);
                    fn_1_26C0(&work->pool, fn_1_B3CC, &work->boat[1].unk5A);
                    work->boat[1].unk5A = 0;
                    if (prog0 > prog1) {
                        work->winner = 0;
                        work->team[work->winner ^ 1].unk4A = 1;
                    }
                    // ORIGINAL BUG: second comparison repeats the first (prog1 > prog0 was probably intended)
                    else if (prog1 < prog0) {
                        work->winner = 1;
                        work->team[work->winner ^ 1].unk4A = 1;
                    }
                    else {
                        work->winner = -1;
                        work->team[0].func = fn_1_9380;
                        work->team[1].func = fn_1_9C08;
                        work->team[0].unk4A = 1;
                        work->team[1].unk4A = 1;
                    }
                }
                else {
                    if (prog0 >= 1.0f) {
                        work->winner = 0;
                        Hu3DModelAttrReset(work->boat[0].id[7], 0x40000002);
                        Hu3DModelAttrReset(work->boat[0].id56, 0x40000002);
                        Hu3DModelAttrReset(work->boat[0].id56, 1);
                        HuAudFXPlayPan(0x941, 0x30);
                    }
                    else {
                        work->winner = 1;
                        Hu3DModelAttrReset(work->boat[1].id[7], 0x40000002);
                        Hu3DModelAttrReset(work->boat[1].id56, 0x40000002);
                        Hu3DModelAttrReset(work->boat[1].id56, 1);
                        fn_1_26C0(&work->pool, fn_1_B3CC, &work->boat[1].unk5A);
                        work->boat[1].unk5A = 0;
                    }
                    work->team[work->winner ^ 1].unk4A = 1;
                }
                work->unk1B66 = 0;
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_B0C(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;

    switch (work->unk1B64) {
        case 0:
            work->unk1B66 = 0;
            if (work->winner < 0) {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            else if (work->winner == 0) {
                MgSeqWinnerSet(work->team[0].member[0]->charNo, -1, -1, -1);
            }
            else {
                MgSeqWinnerSet(work->team[1].member[0]->charNo, work->team[1].member[1]->charNo, work->team[1].member[2]->charNo, -1);
            }
            HuAudSStreamFadeOut(lbl_1_bss_8, 1000);
            work->state = 0;
            work->unk1B64++;
        case 1:
            break;
    }
}

void fn_1_BF8(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;
    M577Team *team;
    M577Player *player;
    float t;
    s32 i;

    switch (work->state) {
        case 0:
            MgSeqModeChangeOff();
            work->unk1B64 = 0;
            if (work->winner < 0) {
                work->state = 1;
                work->team[0].unk4A = 1;
                work->team[1].unk4A = 1;
                break;
            }
            work->state = 4;
            break;
        case 1:
            if (work->team[0].func == fn_1_703C && work->team[1].func == fn_1_703C) {
                for (i = 0; i < 4; i++) {
                    player = work->player[i];
                    player->state = 1;
                    CharMotionShiftSet(player->charNo, player->obj->mtnId[8], 0.0f, 5.0f, 0x40000001);
                }
                work->timer = 0;
                work->state++;
                break;
            }
            break;
        case 2:
            work->timer++;
            if (work->timer == 60) {
                work->state++;
            }
            t = (float)work->timer / 60.0f;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                player->rot.y = 180.0f * t;
                Hu3DModelRotSetV(player->modelId, &player->rot);
                omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            }
            break;
        case 3:
            MgSeqModeNext();
            break;
        case 4:
            if (work->team[work->winner ^ 1].func == fn_1_703C) {
                if (work->winner == 0) {
                    if (work->team[0].func == fn_1_9380) {
                        work->state++;
                        break;
                    }
                }
                else if (work->team[1].func == fn_1_9C08) {
                    work->state++;
                    break;
                }
            }
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                work->player[i]->state = 1;
            }
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreate(2, 0, 60);
            work->unk1B64 = 0;
            work->state++;
        case 6:
            if (WipeCheckEnd() == 0) {
                work->state++;
                break;
            }
            break;
        case 7:
            team = &work->team[work->winner ^ 1];
            for (i = 0; i < team->entCount; i++) {
                Hu3DModelAttrSet(team->ent[i]->id5C, 1);
                Hu3DModelAttrSet(team->ent[i]->id60, 1);
            }
            if (work->winner == 1) {
                Hu3DModelAttrSet(team->ent[0]->sub->id28, 1);
                Hu3DModelAttrSet(team->ent[0]->sub->id2C, 1);
            }
            Hu3DModelAttrSet(team->boat->id[0], 1);
            Hu3DModelAttrSet(team->boat->id[1], 1);
            Hu3DModelAttrSet(team->boat->id[2], 1);
            Hu3DModelAttrSet(team->boat->id[3], 1);
            Hu3DModelAttrSet(team->boat->id[4], 1);
            Hu3DModelAttrSet(team->boat->id[5], 1);
            Hu3DModelAttrSet(team->boat->id[6], 1);
            Hu3DModelAttrSet(team->boat->id[7], 1);
            Hu3DModelAttrSet(team->boat->id[8], 1);
            Hu3DModelAttrSet(team->boat->id[9], 1);
            Hu3DModelAttrSet(team->boat->id[10], 1);
            Hu3DModelAttrSet(team->boat->id[11], 1);
            Hu3DModelAttrSet(team->boat->id[12], 1);
            Hu3DModelAttrSet(team->boat->id[13], 1);
            Hu3DModelAttrSet(team->boat->id[14], 1);
            Hu3DModelAttrSet(team->boat->id2[0], 1);
            Hu3DModelAttrSet(team->boat->id2[1], 1);
            for (i = 0; i < 11; i++) {
                Hu3DModelAttrSet(team->boat->sub[i], 1);
            }
            team = &work->team[work->winner];
            Hu3DModelAttrSet(team->boat->id[0], 1);
            Hu3DModelAttrSet(team->boat->id[1], 1);
            Hu3DModelAttrSet(team->boat->id[2], 1);
            Hu3DModelAttrSet(team->boat->id[3], 1);
            Hu3DModelAttrSet(team->boat->id[4], 1);
            Hu3DModelAttrSet(team->boat->id[5], 1);
            Hu3DModelAttrSet(team->boat->id[6], 1);
            Hu3DModelAttrSet(team->boat->id[7], 1);
            Hu3DModelAttrSet(team->boat->id[8], 1);
            Hu3DModelAttrSet(team->boat->id[9], 1);
            Hu3DModelAttrSet(team->boat->id[10], 1);
            Hu3DModelAttrSet(team->boat->id[11], 1);
            Hu3DModelAttrSet(team->boat->id[12], 1);
            Hu3DModelAttrSet(team->boat->id[13], 1);
            Hu3DModelAttrSet(team->boat->id[14], 1);
            Hu3DModelAttrSet(team->boat->id2[0], 1);
            Hu3DModelAttrSet(team->boat->id2[1], 1);
            for (i = 0; i < 11; i++) {
                Hu3DModelAttrSet(team->boat->sub[i], 1);
            }
            espAttrSet(work->esp[0], 4);
            espAttrSet(work->esp[1], 4);
            espAttrSet(work->esp[2], 4);
            Hu3DModelAttrReset(work->ids[13], 1);
            Hu3DModelRotSet(work->ids[11], 0.0f, 180.0f, 0.0f);
            if (work->winner == 0) {
                work->split.x = 640.0f;
                team->func = fn_1_A36C;
                team->member[0]->ent->pos.x = 0.0f;
                team->member[0]->ent->sub->pos.x = 100.0f;
                Hu3DModelPosSetV(team->ent[0]->id5C, &team->ent[0]->pos);
                Hu3DModelPosSetV(team->ent[0]->sub->id28, &team->ent[0]->sub->pos);
                fn_1_AA4C(work);
                fn_1_2E08(&work->eff[0]);
            }
            else {
                work->split.x = 0.0f;
                team->func = fn_1_A5CC;
                team->member[0]->ent->pos.x = 250.0f;
                team->member[1]->ent->pos.x = 0.0f;
                team->member[2]->ent->pos.x = -250.0f;
                Hu3DModelPosSetV(team->ent[0]->id5C, &team->ent[0]->pos);
                Hu3DModelPosSetV(team->ent[1]->id5C, &team->ent[1]->pos);
                Hu3DModelPosSetV(team->ent[2]->id5C, &team->ent[2]->pos);
                fn_1_AA4C(work);
                for (i = 0; i < 120; i++) {
                    fn_1_2E08(&work->eff[1]);
                    fn_1_2E08(&work->eff[2]);
                }
            }
            Hu3DCameraPerspectiveSet(lbl_1_rodata_10[work->winner], 15.0f, 20.0f, 40000.0f, 1.2f);
            Hu3DCameraViewportSet(lbl_1_rodata_10[work->winner], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_10[work->winner], 0, 0, 640, 480);
            fn_1_2044(&work->split);
            team->cam->rotX = lbl_1_data_270[1].rotX;
            team->cam->rotY = lbl_1_data_270[1].rotY;
            team->cam->dist = lbl_1_data_270[1].dist;
            team->cam->target.x = lbl_1_data_270[1].target.x;
            team->cam->target.y = lbl_1_data_270[1].target.y;
            team->cam->target.z = lbl_1_data_270[1].target.z;
            for (i = 0; i < team->entCount; i++) {
                if (team->member[i]->charNo == 3) {
                    team->member[i]->pos.z -= 100.0f;
                    Hu3DModelPosSetV(team->member[i]->modelId, &team->member[i]->pos);
                    omSetTra(team->member[i]->obj, team->member[i]->pos.x, team->member[i]->pos.y, team->member[i]->pos.z);
                }
            }
            WipeCreate(1, 0, 60);
            work->state++;
        case 8:
            fn_1_B26C(work);
            if (WipeCheckEnd() == 0) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_1600(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;
    M577Player *player;
    s32 playerNo;
    s32 count;
    s32 i;

    fn_1_B26C(work);
    switch (work->unk1B64) {
        case 0:
            if (work->winner < 0) {
                for (i = 0; i < 4; i++) {
                    player = work->player[i];
                    CharMotionShiftSet(player->charNo, player->obj->mtnId[7], 0.0f, 5.0f, 0);
                }
                CharLoseVoicePlay(work->player[0]->charNo, work->player[1]->charNo, work->player[2]->charNo, work->player[3]->charNo);
            }
            else {
                if (work->winner == 0) {
                    count = 1;
                }
                else {
                    count = 3;
                }
                for (i = 0; i < count; i++) {
                    player = work->team[work->winner].member[i];
                    playerNo = player->playerNo;
                    if (_CheckFlag(0x1000F) == 0) {
                        GwPlayer[playerNo].mgCoinBonus = 10;
                    }
                    CharMotionShiftSet(player->charNo, player->obj->mtnId[6], 0.0f, 5.0f, 0);
                }
            }
            work->unk1B64++;
        case 1:
            break;
    }
}

void fn_1_1790(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;

    fn_1_B26C(work);
}

void fn_1_17CC(s16 mode, s16 frameNo)
{
    M577Work *work = lbl_1_bss_C->data;
    s32 i;

    fn_1_225C(&work->split);
    if (work->esp[0] >= 0) {
        espKill(work->esp[0]);
    }
    if (work->esp[1] >= 0) {
        espKill(work->esp[1]);
    }
    if (work->esp[2] >= 0) {
        espKill(work->esp[2]);
    }
    for (i = 0; i < 5; i++) {
        fn_1_B71C(&work->effect[i]);
    }
}

void fn_1_1870(OMOBJ *obj)
{
    M577Player *player = obj->data;
    M577Work *work = lbl_1_bss_C->data;
    s32 i;

    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->grp = GwPlayerConf[player->playerNo].grp;
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->type = GwPlayerConf[player->playerNo].type;
    player->dif = GwPlayerConf[player->playerNo].dif;
    player->obj = obj;
    work->player[player->playerNo] = player;
    obj->mdlId[0] = CharModelCreate(player->charNo, 8);
    player->modelId = obj->mdlId[0];
    for (i = 0; i < 9; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_28[player->charNo][i]);
    }
    CharMotionSet(player->charNo, obj->mtnId[2]);
    CharModelAttrSet(player->charNo, 0x40000002);
    player->unk28 = CharMotionMaxTimeGet(player->charNo);
    player->unk2C = 0.5f;
    CharMotionTimeSet(player->charNo, player->unk28 * player->unk2C);
    CharMotionUpdateSet(player->charNo, 0x8C000A, 0);
    CharMotionUpdateSet(player->charNo, 0x8C0001, 0);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    CharEffectLayerSet(4);
    CharMotionDataClose(player->charNo);
    player->func = NULL;
    player->ent = NULL;
    player->unk4A = 0;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    Hu3DModelPosSetV(player->modelId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->modelId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    player->unk50 = 0;
    player->state = 0;
    obj->objFunc = fn_1_1B40;
}

void fn_1_1B40(OMOBJ *obj)
{
    M577Player *player = obj->data;
    M577Work *work = lbl_1_bss_C->data;

    if (work->unk1B66 != 0 && player->team->mode != 2 && player->func != NULL) {
        player->func(player);
    }
}

void fn_1_1BC4(void) { }

void fn_1_1BC8(OMOBJ *obj)
{
    M577Work *work = lbl_1_bss_C->data;

    fn_1_263C(&work->pool, work->nodes, 0x6C);
    work->winner = -1;
    fn_1_B498(&work->path);
    work->team[0].func = fn_1_703C;
    work->team[1].func = fn_1_703C;
    obj->objFunc = fn_1_1C4C;
}

void fn_1_1C4C(OMOBJ *obj)
{
    M577Work *work = lbl_1_bss_C->data;

    work->team[0].func(&work->team[0]);
    work->team[1].func(&work->team[1]);
    fn_1_579C(&work->boat[0]);
    fn_1_579C(&work->boat[1]);
    fn_1_AA4C(work);
    fn_1_2E08(&work->eff[0]);
    fn_1_2E08(&work->eff[1]);
    fn_1_2E08(&work->eff[2]);
    fn_1_23CC(&work->cam[0]);
    fn_1_23CC(&work->cam[1]);
    fn_1_B134(work);
    fn_1_278C(&work->pool);
}

void fn_1_1CF0(void) { }

void fn_1_1CF4(M577Work *work)
{
    s32 i;

    for (i = 0; i < 25; i++) {
        work->ids[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        work->ids2[i] = -1;
    }
}

void fn_1_1D50()
{
    HU3DLIGHTID light;

    light = Hu3DGLightCreate(0.0f, 4000.0f, 0.0f, 0.0f, -1.0f, -1.0f, 0x7F, 0x7F, 0x7F);
    Hu3DGLightInfinitytSet(light);
}

void fn_1_1DD8(M577Work *work)
{
    float sp8;
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DCameraCreate(lbl_1_rodata_10[i]);
        Hu3DCameraPerspectiveSet(lbl_1_rodata_10[i], 15.0f, 20.0f, 40000.0f, 0.6f);
        sp8 = 0.0f;
        Hu3DCameraPosSet(lbl_1_rodata_10[i], 0.0f, 300.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 150.0f, sp8);
        fn_1_2364(&work->cam[i], lbl_1_rodata_10[i]);
        work->cam[i].rotX = lbl_1_data_270[i].rotX;
        work->cam[i].rotY = lbl_1_data_270[i].rotY;
        work->cam[i].dist = lbl_1_data_270[i].dist;
        work->cam[i].target.x = lbl_1_data_270[i].target.x;
        work->cam[i].target.y = lbl_1_data_270[i].target.y;
        work->cam[i].target.z = lbl_1_data_270[i].target.z;
    }
}

void fn_1_1FEC(M577Split *split)
{
    split->x = 640.0f;
    split->unk4 = 0.0f;
    split->unkA = 0;
    fn_1_2044(split);
}

void fn_1_2044(M577Split *split)
{
    float fov;
    s32 i;

    i = 0;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], 0.0f, 0.0f, split->x, 480.0f, 0.0f, 1.0f);
    i++;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], split->x, 0.0f, 640.0f - split->x, 480.0f, 0.0f, 1.0f);
    i = 0;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], 0, 0, (u32)split->x, 480);
    i++;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], (u32)split->x, 0, (u32)(640.0f - split->x), 480);
    i = 0;
    fov = (0.9f * split->x) / 480.0f;
    if (fov < 0.0f) {
        fov = 0.0f;
    }
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[i], 15.0f, 20.0f, 40000.0f, fov);
    i++;
}

void fn_1_225C() { }

void fn_1_2260(void)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 8000.0f, 0.0f };
    Vec pos = { 0.1f, 0.0f, 0.0f };
    s16 bits;

    bits = lbl_1_rodata_10[0] | lbl_1_rodata_10[1];
    Hu3DShadowMultiCreate(15.0f, 20.0f, 40000.0f, bits);
    Hu3DShadowMultiPosSet(&target, &up, &pos, bits);
    Hu3DShadowMultiSizeSet(0x30, bits);
    Hu3DShadowMultiColSet(0xFF, 0, 0, bits);
}

void fn_1_2364(M577Cam *cam, s16 camNo)
{
    cam->target.x = 0.0f;
    cam->target.y = 0.0f;
    cam->target.z = 0.0f;
    cam->rotX = 0.0f;
    cam->rotY = 0.0f;
    cam->dist = 3000.0f;
    cam->camNo = camNo;
}

// NONMATCHING: float register allocation (original keeps only one double live across the calls)
void fn_1_23CC(M577Cam *cam)
{
    Vec pos;
    double d;

    while (cam->rotX > 360.0f) {
        cam->rotX -= 360.0f;
    }
    while (cam->rotX < 0.0f) {
        cam->rotX += 360.0f;
    }
    while (cam->rotY > 360.0f) {
        cam->rotY -= 360.0f;
    }
    while (cam->rotY < 0.0f) {
        cam->rotY += 360.0f;
    }
    d = cos(M_PI * cam->rotX / 180.0);
    pos.x = cam->target.x + (cam->dist * cos(M_PI * cam->rotY / 180.0) * d);
    pos.y = cam->target.y + (cam->dist * sin(M_PI * cam->rotY / 180.0));
    d = sin(M_PI * cam->rotX / 180.0);
    pos.z = cam->target.z + (cam->dist * cos(M_PI * cam->rotY / 180.0) * d);
    Hu3DCameraPosSet(cam->camNo, pos.x, pos.y, pos.z, 0.0f, 1.0f, 0.0f, cam->target.x, cam->target.y, cam->target.z);
}

void fn_1_263C(M577Pool *pool, M577PoolNode *nodes, s32 count)
{
    s32 i;

    pool->used = NULL;
    pool->free = nodes;
    for (i = 0; i < count - 1; i++, nodes++) {
        nodes->prev = NULL;
        nodes->next = nodes + 1;
        nodes->func = NULL;
        nodes->data = NULL;
        nodes->pool = pool;
    }
    nodes->prev = NULL;
    nodes->next = NULL;
    nodes->func = NULL;
    nodes->data = NULL;
    nodes->pool = pool;
}

M577PoolNode *fn_1_26C0(M577Pool *pool, M577PoolFunc func, void *data)
{
    M577PoolNode *node = pool->free;

    if (node != NULL) {
        pool->free = node->next;
        node->func = func;
        node->data = data;
        node->next = pool->used;
        if (node->next != NULL) {
            node->next->prev = node;
        }
        pool->used = node;
    }
    return node;
}

void fn_1_2714(M577PoolNode *node)
{
    M577Pool *pool;

    if (node != NULL) {
        pool = node->pool;
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        else {
            pool->used = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        node->prev = NULL;
        node->next = pool->free;
        node->func = NULL;
        pool->free = node;
    }
}

void fn_1_278C(M577Pool *pool)
{
    M577PoolNode *node;
    M577PoolNode *next;
    M577Pool *owner;

    node = pool->used;
    while (node != NULL) {
        next = node->next;
        if (node->func != NULL && node->func(node) != 0 && node != NULL) {
            owner = node->pool;
            if (node->prev != NULL) {
                node->prev->next = node->next;
            }
            else {
                owner->used = node->next;
            }
            if (node->next != NULL) {
                node->next->prev = node->prev;
            }
            node->prev = NULL;
            node->next = owner->free;
            node->func = NULL;
            owner->free = node;
        }
        node = next;
    }
}

void fn_1_286C(M577Work *work)
{
    s16 model;
    s16 id;

    work->unk1B54 = 800.0f;
    id = espEntry(0x84001D, 0xB, 0);
    work->esp[0] = id;
    espDrawNoSet(id, 0);
    espPosSet(id, 288.0f, 240.0f);
    espAttrSet(id, 1);
    espAttrSet(id, 4);
    id = espEntry(0x84001E, 0xA, 0);
    work->esp[1] = id;
    espDrawNoSet(id, 0);
    espPosSet(id, 288.0f, 240.0f);
    espAttrSet(id, 1);
    espAttrSet(id, 4);
    id = espEntry(0x84001E, 0xA, 0);
    work->esp[2] = id;
    espDrawNoSet(id, 0);
    espPosSet(id, 288.0f, 240.0f);
    espAttrSet(id, 1);
    espAttrSet(id, 4);
    if (work->ids[11] < 0) {
        id = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[11], HU_MEMNUM_OVL, HEAP_MODEL));
        work->ids[11] = id;
        model = id;
    }
    else {
        model = Hu3DModelLink(work->ids[11]);
    }
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[13] < 0) {
        id = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[13], HU_MEMNUM_OVL, HEAP_MODEL));
        work->ids[13] = id;
        model = id;
    }
    else {
        model = Hu3DModelLink(work->ids[13]);
    }
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
}

void fn_1_2B60(M577Eff *eff, s32 count)
{
    M577Work *work;
    s32 i;
    s16 model;
    s16 id;

    work = lbl_1_bss_C->data;
    for (i = 0; i < count; i++) {
        if (work->ids[0] < 0) {
            id = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[0], HU_MEMNUM_OVL, HEAP_MODEL));
            work->ids[0] = id;
            model = id;
        }
        else {
            model = Hu3DModelLink(work->ids[0]);
        }
        eff->id[i] = model;
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelLayerSet(model, 3);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(model, 1);
        eff->p0[i].x = 0.0f;
        eff->p0[i].y = 0.0f;
        eff->p0[i].z = 0.0f;
        eff->p1[i].x = 0.0f;
        eff->p1[i].y = 0.0f;
        eff->p1[i].z = 0.0f;
        eff->p2[i].x = 0.0f;
        eff->p2[i].y = 0.0f;
        eff->p2[i].z = 0.0f;
    }
    eff->count = count;
    eff->anchorA.x = 0.0f;
    eff->anchorA.y = 0.0f;
    eff->anchorA.z = 0.0f;
    eff->anchorB.x = 0.0f;
    eff->anchorB.y = 0.0f;
    eff->anchorB.z = 0.0f;
    eff->unk498 = 0.05f;
    eff->unk49C = 0.99f;
    eff->unk4A0 = 400.0f;
    eff->unk4A4 = 0.5f;
}

void fn_1_2E08(M577Eff *eff)
{
    Vec d;
    float len;
    float t;
    s32 n;
    s32 i;

    d.x = eff->anchorA.x - eff->anchorB.x;
    d.y = eff->anchorA.y - eff->anchorB.y;
    d.z = eff->anchorA.z - eff->anchorB.z;
    len = sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    t = len / eff->unk4A0;
    if (t > 1.0f) {
        t = 1.0f;
    }
    n = eff->count;
    for (i = 0; i < n; i++) {
        eff->p0[i].y -= 0.98f * (1.0f - t);
        eff->p0[i].x += eff->p1[i].x;
        eff->p0[i].y += eff->p1[i].y;
        eff->p0[i].z += eff->p1[i].z;
    }
    n = eff->count - 1;
    eff->p0[0] = eff->anchorA;
    eff->p2[0] = eff->p0[0];
    eff->p2[n] = eff->p0[n] = eff->anchorB;
    for (i = 0; i < n; i++) {
        d.x = eff->p0[i + 1].x - eff->p0[i].x;
        d.y = eff->p0[i + 1].y - eff->p0[i].y;
        d.z = eff->p0[i + 1].z - eff->p0[i].z;
        len = sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
        t = eff->unk4A4 * (eff->unk498 - len);
        eff->p0[i].x -= t * (d.x / len);
        eff->p0[i].y -= t * (d.y / len);
        eff->p0[i].z -= t * (d.z / len);
        eff->p0[i + 1].x += t * (d.x / len);
        eff->p0[i + 1].y += t * (d.y / len);
        eff->p0[i + 1].z += t * (d.z / len);
    }
    n = eff->count;
    for (i = 0; i < n; i++) {
        if (eff->p0[i].y < 40.0f) {
            eff->p0[i].y = 40.0f - 0.8f * eff->p1[i].y;
        }
        eff->p1[i].x = eff->unk49C * (eff->p0[i].x - eff->p2[i].x);
        eff->p1[i].y = eff->unk49C * (eff->p0[i].y - eff->p2[i].y);
        eff->p1[i].z = eff->unk49C * (eff->p0[i].z - eff->p2[i].z);
        eff->p2[i] = eff->p0[i];
        Hu3DModelPosSetV(eff->id[i], &eff->p0[i]);
    }
}

void fn_1_3494(M577Team *team, s16 teamNo)
{
    s16 sp12[3] = { 25, 60, 100 };
    s16 sp8[3] = { 35, 70, 100 };
    M577Work *work;
    M577Player *player;
    s32 count;
    s16 roll;
    s32 i;
    s32 j;
    s32 num1;
    s32 num2;
    float t;

    work = lbl_1_bss_C->data;
    team->teamNo = teamNo;
    if (teamNo != 0) {
        num1 = 3;
    }
    else {
        num1 = 1;
    }
    team->entCount = num1;
    fn_1_45AC(team->boat, team->cam->camNo);
    team->boat->unk60 = teamNo;
    team->unk4A = 0;
    count = team->entCount;
    for (i = 0; i < count; i++) {
        player = team->member[i];
        Hu3DModelCameraSet(player->modelId, team->cam->camNo);
        if (teamNo != 0) {
            if (player->type != 0) {
                player->func = fn_1_6D0C;
                roll = frandmod(100);
                for (j = 0; j < 3; j++) {
                    if (roll < sp8[j]) {
                        break;
                    }
                }
                player->unk30 = fn_1_B460(i, player->dif, j);
            }
            else {
                player->func = fn_1_674C;
                player->unk30 = 0;
            }
        }
        else if (player->type != 0) {
            player->func = fn_1_6ACC;
            roll = frandmod(100);
            for (j = 0; j < 3; j++) {
                if (roll < sp12[j]) {
                    break;
                }
            }
            player->unk30 = fn_1_B430(player->dif, j);
        }
        else {
            player->func = fn_1_64BC;
            player->unk30 = 0;
        }
        team->ent[i]->team = team;
        fn_1_3E10(team->ent[i], player, teamNo);
        team->ent[i]->pos.z = 400.0f * (float)i;
        team->ent[i]->pt.x = 0.0f;
        team->ent[i]->pt.y = -400.0f * (float)i;
        t = (400.0f * (float)i) / work->path.lastY;
        team->ent[i]->unk54 = 30.0 + ((16000.0 * cos(M_PI * (90.0f * t) / 180.0)) - 16000.0);
        team->ent[i]->pos.y = team->ent[i]->unk54;
        team->ent[i]->rot.x = 90.0f * t;
        Hu3DModelPosSetV(team->ent[i]->id5C, &team->ent[i]->pos);
        Hu3DModelPosSet(team->ent[i]->id60, team->ent[i]->pos.x, team->ent[i]->pos.y, team->ent[i]->pos.z);
        Hu3DModelRotSetV(team->ent[i]->id5C, &team->ent[i]->rot);
        Hu3DModelCameraSet(team->ent[i]->id5C, team->cam->camNo);
        Hu3DModelCameraSet(team->ent[i]->id60, team->cam->camNo);
    }
    if (teamNo == 0) {
        team->ent[0]->anchorA = &team->eff[0]->anchorA;
        team->ent[0]->sub->anchor = &team->eff[0]->anchorB;
        Hu3DModelCameraSet(team->ent[0]->sub->id28, team->cam->camNo);
        Hu3DModelCameraSet(team->ent[0]->sub->id2C, team->cam->camNo);
    }
    else {
        team->ent[0]->anchorA = &team->eff[0]->anchorA;
        team->ent[1]->anchorB = &team->eff[0]->anchorB;
        team->ent[1]->anchorA = &team->eff[1]->anchorA;
        team->ent[2]->anchorB = &team->eff[1]->anchorB;
    }
    if (teamNo != 0) {
        num2 = 2;
    }
    else {
        num2 = 1;
    }
    count = num2;
    for (j = 0; j < count; j++) {
        for (i = 0; i < team->eff[j]->count; i++) {
            Hu3DModelCameraSet(team->eff[j]->id[i], team->cam->camNo);
        }
    }
    team->unk34 = team->ref->lastY / 1680.0f;
    team->unk38 = 0.5f * team->unk34;
    team->unk30 = 0.0f;
    team->progress = 0.0f;
    team->mode = 0;
}

void fn_1_3AB8(M577Work *work)
{
    s16 spE[4] = { 3, 2, 1, 1 };
    s16 sp8[3] = { 0, 1, 2 };
    s32 n;
    s32 i;
    s16 tmp;
    s16 r1;
    s16 r2;

    for (i = 0; i < 3; i++) {
        r1 = frandmod(3);
        r2 = frandmod(3);
        tmp = sp8[r1];
        sp8[r1] = sp8[r2];
        sp8[r2] = tmp;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (work->player[i]->grp == 0) {
            work->team[0].member[0] = work->player[i];
            work->player[i]->team = &work->team[0];
        }
        else {
            work->team[1].member[sp8[n]] = work->player[i];
            work->player[i]->team = &work->team[1];
            work->player[i]->unk48 = sp8[n];
            n++;
        }
    }
    work->team[0].ent[0] = &work->ent[0];
    work->team[1].ent[0] = &work->ent[1];
    work->team[1].ent[1] = &work->ent[2];
    work->team[1].ent[2] = &work->ent[3];
    work->team[0].eff[0] = &work->eff[0];
    work->team[1].eff[0] = &work->eff[1];
    work->team[1].eff[1] = &work->eff[2];
    work->team[0].ref = &work->path;
    work->team[1].ref = &work->path;
    work->team[0].boat = &work->boat[0];
    work->team[1].boat = &work->boat[1];
    work->team[0].cam = &work->cam[0];
    work->team[1].cam = &work->cam[1];
    work->team[0].boat = &work->boat[0];
    work->team[1].boat = &work->boat[1];
    work->team[0].ent[0]->sub = &work->sub;
    fn_1_2B60(work->team[0].eff[0], 8);
    work->team[0].eff[0]->unk4A0 = 100.0f;
    fn_1_2B60(work->team[1].eff[0], 0x20);
    fn_1_2B60(work->team[1].eff[1], 0x20);
    fn_1_3494(&work->team[0], 0);
    fn_1_3494(&work->team[1], 1);
    work->team[0].member[0]->ent->effect = &work->effect[0];
    work->team[1].member[0]->ent->effect = &work->effect[1];
    work->team[1].member[1]->ent->effect = &work->effect[2];
    work->team[1].member[2]->ent->effect = &work->effect[3];
    work->team[0].member[0]->ent->sub->effect = &work->effect[4];
    fn_1_B5D4(&work->effect[0], lbl_1_rodata_10[0], &work->team[0].member[0]->ent->pos);
    fn_1_B5D4(&work->effect[1], lbl_1_rodata_10[1], &work->team[1].member[0]->ent->pos);
    fn_1_B5D4(&work->effect[2], lbl_1_rodata_10[1], &work->team[1].member[1]->ent->pos);
    fn_1_B5D4(&work->effect[3], lbl_1_rodata_10[1], &work->team[1].member[2]->ent->pos);
    fn_1_B5D4(&work->effect[4], lbl_1_rodata_10[0], (HuVecF *)work->team[0].member[0]->ent->sub);
}

#define M577_MODEL_GET(var, idIdx, dataIdx) \
    if (work->ids[idIdx] < 0) { \
        var = work->ids[idIdx] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[dataIdx], HU_MEMNUM_OVL, HEAP_MODEL)); \
    } \
    else { \
        var = Hu3DModelLink(work->ids[idIdx]); \
    }

void fn_1_3E10(M577Ent *ent, M577Player *player, s32 teamNo)
{
    M577Vec2 v14;
    M577Vec2 v0C;
    float t;
    s16 model;
    M577Work *work;
    M577Vec2 *pts;

    work = lbl_1_bss_C->data;
    ent->player = player;
    ent->pos.x = 0.0f;
    ent->pos.y = 0.0f;
    ent->pos.z = 0.0f;
    ent->rot.x = 0.0f;
    ent->rot.y = 0.0f;
    ent->rot.z = 0.0f;
    ent->unk48 = 0.0f;
    ent->unk62 = 0;
    ent->unk64 = 0;
    ent->unk58 = 0.0f;
    M577_MODEL_GET(model, 5, 5)
    ent->id5C = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 3);
    Hu3DModelPosSetV(model, &ent->pos);
    Hu3DModelRotSetV(model, &ent->rot);
    Hu3DModelAttrReset(model, 1);
    Hu3DMotionTimeSet(model, 10.0f);
    M577_MODEL_GET(model, 6, 6)
    ent->id5E = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 3);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model, 1);
    M577_MODEL_GET(model, 8, 8)
    ent->id60 = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 1);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model, 1);
    if (teamNo == 0) {
        ent->sub->pos.x = 0.0f;
        t = -400.0f / work->path.lastY;
        ent->sub->pos.y = 30.0 + ((16000.0 * cos(M_PI * (90.0f * t) / 180.0)) - 16000.0);
        ent->sub->pos.z = 400.0f;
        ent->sub->unk14 = 0.0f;
        ent->sub->unk18 = 0.0f;
        ent->sub->unk20 = ent->sub->pos.y;
        M577_MODEL_GET(model, 7, 7)
        ent->sub->id28 = model;
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelLayerSet(model, 3);
        Hu3DModelPosSetV(model, &ent->sub->pos);
        Hu3DModelRotSet(model, 90.0f * t, 0.0f, 0.0f);
        Hu3DModelAttrReset(model, 1);
        M577_MODEL_GET(model, 6, 6)
        ent->sub->id2A = model;
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelLayerSet(model, 3);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(model, 1);
        Hu3DModelHookSet(ent->sub->id28, "mark03", ent->sub->id2A);
        M577_MODEL_GET(model, 8, 8)
        ent->sub->id2C = model;
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelLayerSet(model, 1);
        Hu3DModelPosSet(model, ent->sub->pos.x, ent->sub->pos.y, ent->sub->pos.z);
        Hu3DModelRotSet(model, 90.0f * t, 0.0f, 0.0f);
        Hu3DModelAttrReset(model, 1);
        Hu3DModelScaleSet(model, 0.6f, 1.0f, 0.6f);
        ent->sub->unk24 = 0.0f;
    }
    Hu3DModelHookSet(ent->id5C, "mark03", ent->id5E);
    Hu3DModelHookSet(ent->id5C, "mark00", player->modelId);
    player->ent = ent;
    pts = ent->team->ref->points;
    v14.x = (pts[0].x + pts[1].x) / 2.0f;
    v14.y = (pts[0].y + pts[1].y) / 2.0f;
    v0C.x = (pts[2].x + pts[3].x) / 2.0f;
    v0C.y = (pts[2].y + pts[3].y) / 2.0f;
    fn_1_A754(&ent->line, &v14, &v0C);
}

M577Vec2 lbl_1_data_32C[11] = {
    { -8.1268f, -449.323f },
    { -11.295f, 158.7648f },
    { -16.807f, -784.302f },
    { -21.9995f, 398.8714f },
    { -27.733f, -281.36f },
    { -36.1195f, 449.9174f },
    { -51.451f, 42.53f },
    { -58.605f, 17.1205f },
    { -67.79f, 122.0516f },
    { -71.5715f, -360.486f },
    { -79.356f, 265.9656f },
};

void fn_1_45AC(M577Boat *boat, u16 camNo)
{
    M577Work *work;
    s16 model;
    s16 motion;
    s32 i;

    work = lbl_1_bss_C->data;
    boat->unk0 = 0.0f;
    if (work->ids[1] < 0) {
        model = work->ids[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[1], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[1]);
    }
    boat->id[0] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[2] < 0) {
        model = work->ids[2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[2], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[2]);
    }
    boat->id[1] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[3] < 0) {
        model = work->ids[3] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[3], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[3]);
    }
    boat->id[2] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[4] < 0) {
        model = work->ids[4] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[4], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[4]);
    }
    boat->id[3] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0 - 22.5f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[9] < 0) {
        model = work->ids[9] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[9], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[9]);
    }
    boat->id[4] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[10] < 0) {
        model = work->ids[10] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[10], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[10]);
    }
    boat->id[5] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[12] < 0) {
        model = work->ids[12] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[12], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[12]);
    }
    if (work->ids2[3] < 0) {
        motion = work->ids2[3] = Hu3DJointMotion(model, HuDataSelHeapReadNum(lbl_1_data_260[3], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        motion = work->ids2[3];
    }
    boat->id[6] = model;
    Hu3DMotionSet(model, motion);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[12] < 0) {
        model = work->ids[12] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[12], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[12]);
    }
    if (work->ids2[3] < 0) {
        motion = work->ids2[3] = Hu3DJointMotion(model, HuDataSelHeapReadNum(lbl_1_data_260[3], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        motion = work->ids2[3];
    }
    boat->id[7] = model;
    Hu3DMotionSet(model, motion);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[14] < 0) {
        model = work->ids[14] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[14], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[14]);
    }
    boat->id[8] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[15] < 0) {
        model = work->ids[15] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[15], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[15]);
    }
    boat->id[9] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    if (work->ids[16] < 0) {
        model = work->ids[16] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[16], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[16]);
    }
    boat->id[10] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[17] < 0) {
        model = work->ids[17] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[17], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[17]);
    }
    boat->id[11] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[18] < 0) {
        model = work->ids[18] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[18], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[18]);
    }
    boat->id[12] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000001);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[19] < 0) {
        model = work->ids[19] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[19], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[19]);
    }
    boat->id[13] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000001);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[20] < 0) {
        model = work->ids[20] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[20], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[20]);
    }
    boat->id[14] = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000001);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    if (work->ids[22] < 0) {
        model = work->ids[22] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[22], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[22]);
    }
    if (work->ids2[1] < 0) {
        motion = work->ids2[1] = Hu3DJointMotion(model, HuDataSelHeapReadNum(lbl_1_data_260[1], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        motion = work->ids2[1];
    }
    boat->id2[0] = model;
    Hu3DMotionSet(model, motion);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    Hu3DModelAttrReset(model, 1);
    boat->unk52 = 0;
    if (work->ids[23] < 0) {
        model = work->ids[23] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[23], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[23]);
    }
    if (work->ids2[2] < 0) {
        motion = work->ids2[2] = Hu3DJointMotion(model, HuDataSelHeapReadNum(lbl_1_data_260[2], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        motion = work->ids2[2];
    }
    boat->id2[1] = model;
    Hu3DMotionSet(model, motion);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, boat->unk0, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
    boat->unk54 = 0;
    for (i = 0; i < 11; i++) {
        if (work->ids[21] < 0) {
            model = work->ids[21] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[21], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            model = Hu3DModelLink(work->ids[21]);
        }
        if (work->ids2[0] < 0) {
            motion = work->ids2[0] = Hu3DJointMotion(model, HuDataSelHeapReadNum(lbl_1_data_260[0], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            motion = work->ids2[0];
        }
        boat->sub[i] = model;
        Hu3DMotionSet(model, motion);
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelPosSet(model, lbl_1_data_32C[i].y, -16000.0f, 0.0f);
        Hu3DModelRotSet(model, boat->unk0 + lbl_1_data_32C[i].x, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, camNo);
        if (i < 6) {
            Hu3DModelAttrReset(model, 1);
        }
        boat->sub2[i] = 0;
    }
    if (work->ids[24] < 0) {
        model = work->ids[24] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1FC[24], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        model = Hu3DModelLink(work->ids[24]);
    }
    boat->id56 = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelPosSet(model, 0.0f, -16000.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camNo);
}

void fn_1_579C(M577Boat *boat)
{
    M577Work *work;
    s32 i;

    work = lbl_1_bss_C->data;
    Hu3DModelRotSet(boat->id[0], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[1], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[2], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[3], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[4], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[5], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[6], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[7], boat->unk0 - 90.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[8], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[9], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[10], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[11], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[12], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[13], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id[14], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id2[0], boat->unk0, 0.0f, 0.0f);
    Hu3DModelRotSet(boat->id2[1], boat->unk0, 0.0f, 0.0f);
    for (i = 0; i < 11; i++) {
        Hu3DModelRotSet(boat->sub[i], boat->unk0 + lbl_1_data_32C[i].x, 0.0f, 0.0f);
    }
    if (work->unk1B66 != 0) {
        if (boat->unk0 > 10.0f && (Hu3DModelAttrGet(boat->id[6]) & 1) == 0) {
            Hu3DModelAttrSet(boat->id[6], 1);
        }
        if (boat->unk0 > 55.0f && (Hu3DModelAttrGet(boat->id[7]) & 1) != 0) {
            Hu3DModelAttrReset(boat->id[5], 1);
            Hu3DModelAttrReset(boat->id[7], 1);
        }
        if (boat->unk0 > 30.0f && (Hu3DModelAttrGet(boat->id[8]) & 1) == 0) {
            Hu3DModelAttrSet(boat->id[8], 1);
            Hu3DModelAttrSet(boat->id[0], 1);
            Hu3DModelAttrSet(boat->id2[0], 1);
            Hu3DModelAttrSet(boat->sub[0], 1);
            Hu3DModelAttrSet(boat->sub[1], 1);
            Hu3DModelAttrSet(boat->sub[2], 1);
            Hu3DModelAttrSet(boat->sub[3], 1);
        }
        if (boat->unk0 > 55.0f && (Hu3DModelAttrGet(boat->id[9]) & 1) == 0) {
            Hu3DModelAttrSet(boat->id[9], 1);
            Hu3DModelAttrSet(boat->id[1], 1);
            Hu3DModelAttrSet(boat->sub[4], 1);
            Hu3DModelAttrSet(boat->sub[5], 1);
        }
        if (boat->unk0 > 15.0f && (Hu3DModelAttrGet(boat->id[10]) & 1) != 0) {
            Hu3DModelAttrReset(boat->id[10], 1);
            Hu3DModelAttrReset(boat->id[2], 1);
            Hu3DModelAttrReset(boat->id[12], 1);
            Hu3DModelAttrReset(boat->id[13], 1);
            Hu3DModelAttrReset(boat->id2[1], 1);
            Hu3DModelAttrReset(boat->sub[6], 1);
            Hu3DModelAttrReset(boat->sub[7], 1);
        }
        if (boat->unk0 > 80.0f && (Hu3DModelAttrGet(boat->id[10]) & 1) == 0) {
            Hu3DModelAttrSet(boat->id[10], 1);
            Hu3DModelAttrSet(boat->id[2], 1);
            Hu3DModelAttrSet(boat->id[12], 1);
            Hu3DModelAttrSet(boat->id[13], 1);
            Hu3DModelAttrSet(boat->id2[1], 1);
            Hu3DModelAttrSet(boat->sub[6], 1);
            Hu3DModelAttrSet(boat->sub[7], 1);
        }
        if (boat->unk0 > 40.0f && (Hu3DModelAttrGet(boat->id[11]) & 1) != 0) {
            Hu3DModelAttrReset(boat->id[11], 1);
            Hu3DModelAttrReset(boat->id[3], 1);
            Hu3DModelAttrReset(boat->id[14], 1);
            Hu3DModelAttrReset(boat->sub[8], 1);
            Hu3DModelAttrReset(boat->sub[9], 1);
            Hu3DModelAttrReset(boat->sub[10], 1);
        }
        if (boat->unk52 == 0) {
            if (boat->unk0 - 16.25f >= 0.0f) {
                boat->unk52 = 1;
                Hu3DModelAttrReset(boat->id2[0], 0x40000002);
                if (boat->unk60 != 0) {
                    fn_1_26C0(&work->pool, fn_1_B3CC, &boat->unk5C);
                    boat->unk5C = 0;
                }
                else {
                    HuAudFXPlayPan(0x941, 0x30);
                }
            }
        }
        if (boat->unk54 == 0) {
            if (boat->unk0 - 57.38f >= 0.0f) {
                boat->unk54 = 1;
                Hu3DModelAttrReset(boat->id2[1], 0x40000002);
                if (boat->unk60 != 0) {
                    fn_1_26C0(&work->pool, fn_1_B3CC, &boat->unk5E);
                    boat->unk5E = 0;
                }
                else {
                    HuAudFXPlayPan(0x941, 0x30);
                }
            }
        }
        for (i = 0; i < 11; i++) {
            if (boat->sub2[i] == 0) {
                if (boat->unk0 + lbl_1_data_32C[i].x >= 0.0f) {
                    boat->sub2[i] = 1;
                    Hu3DModelAttrReset(boat->sub[i], 0x40000002);
                }
            }
        }
    }
}

void fn_1_5F7C(M577Player *player)
{
    M577Ent *ent;

    ent = player->ent;
    if (player->unk50 < 0) {
        ent->unk48 = ent->unk48 - 0.3f;
        if (ent->unk48 < -10.0f) {
            ent->unk48 = -10.0f;
        }
        player->unk2C += 0.05f;
        if (player->unk2C > 1.0f) {
            player->unk2C = 1.0f;
        }
    }
    else if (player->unk50 > 0) {
        ent->unk48 += 0.3f;
        if (ent->unk48 > 10.0f) {
            ent->unk48 = 10.0f;
        }
        player->unk2C = player->unk2C - 0.05f;
        if (player->unk2C < 0.0f) {
            player->unk2C = 0.0f;
        }
    }
    else {
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    }
}

void fn_1_61A4(M577Player *player)
{
    M577Ent *ent;

    ent = player->ent;
    if (player->unk50 < 0) {
        ent->unk48 = ent->unk48 - 0.5f;
        if (ent->unk48 < -9.0f) {
            ent->unk48 = -8.5f;
        }
        player->unk2C += 0.05f;
        if (player->unk2C > 1.0f) {
            player->unk2C = 1.0f;
        }
    }
    else if (player->unk50 > 0) {
        ent->unk48 += 0.5f;
        if (ent->unk48 > 9.0f) {
            ent->unk48 = 8.5f;
        }
        player->unk2C = player->unk2C - 0.05f;
        if (player->unk2C < 0.0f) {
            player->unk2C = 0.0f;
        }
    }
    else {
        ent->unk48 = (ent->unk48 > 0.0f) ? ((ent->unk48 - 0.5f < 0.0f) ? 0.0f : ent->unk48 - 0.5f)
                                         : ((0.5f + ent->unk48 > 0.0f) ? 0.0f : 0.5f + ent->unk48);
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    }
}

void fn_1_64BC(M577Player *player)
{
    M577Ent *ent;
    M577Ent *sp;

    sp = player->ent;
    if (HuPadStkX[player->padNo] < -0x20) {
        player->unk50 = -1;
    }
    else if (HuPadStkX[player->padNo] > 0x20) {
        player->unk50 = 1;
    }
    else {
        player->unk50 = 0;
    }
    ent = player->ent;
    if (player->unk50 < 0) {
        ent->unk48 = ent->unk48 - 0.3f;
        if (ent->unk48 < -10.0f) {
            ent->unk48 = -10.0f;
        }
        player->unk2C += 0.05f;
        if (player->unk2C > 1.0f) {
            player->unk2C = 1.0f;
        }
    }
    else if (player->unk50 > 0) {
        ent->unk48 += 0.3f;
        if (ent->unk48 > 10.0f) {
            ent->unk48 = 10.0f;
        }
        player->unk2C = player->unk2C - 0.05f;
        if (player->unk2C < 0.0f) {
            player->unk2C = 0.0f;
        }
    }
    else {
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    }
}

void fn_1_674C(M577Player *player)
{
    M577Ent *ent;
    M577Ent *sp;

    sp = player->ent;
    if (HuPadStkX[player->padNo] < -0x20) {
        player->unk50 = -1;
    }
    else if (HuPadStkX[player->padNo] > 0x20) {
        player->unk50 = 1;
    }
    else {
        player->unk50 = 0;
    }
    ent = player->ent;
    if (player->unk50 < 0) {
        ent->unk48 = ent->unk48 - 0.5f;
        if (ent->unk48 < -9.0f) {
            ent->unk48 = -8.5f;
        }
        player->unk2C += 0.05f;
        if (player->unk2C > 1.0f) {
            player->unk2C = 1.0f;
        }
    }
    else if (player->unk50 > 0) {
        ent->unk48 += 0.5f;
        if (ent->unk48 > 9.0f) {
            ent->unk48 = 8.5f;
        }
        player->unk2C = player->unk2C - 0.05f;
        if (player->unk2C < 0.0f) {
            player->unk2C = 0.0f;
        }
    }
    else {
        ent->unk48 = (ent->unk48 > 0.0f) ? ((ent->unk48 - 0.5f < 0.0f) ? 0.0f : ent->unk48 - 0.5f)
                                         : ((0.5f + ent->unk48 > 0.0f) ? 0.0f : 0.5f + ent->unk48);
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    }
}

void fn_1_6ACC(M577Player *player)
{
    M577Ent *ent;

    player->unk50 = *player->unk30;
    player->unk30++;
    ent = player->ent;
    if (player->unk50 < 0) {
        ent->unk48 = ent->unk48 - 0.3f;
        if (ent->unk48 < -10.0f) {
            ent->unk48 = -10.0f;
        }
        player->unk2C += 0.05f;
        if (player->unk2C > 1.0f) {
            player->unk2C = 1.0f;
        }
    }
    else if (player->unk50 > 0) {
        ent->unk48 += 0.3f;
        if (ent->unk48 > 10.0f) {
            ent->unk48 = 10.0f;
        }
        player->unk2C = player->unk2C - 0.05f;
        if (player->unk2C < 0.0f) {
            player->unk2C = 0.0f;
        }
    }
    else {
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    }
}

void fn_1_6D0C(M577Player *player)
{
    M577Ent *ent;

    player->unk50 = *player->unk30;
    player->unk30++;
    ent = player->ent;
    if (player->unk50 < 0) {
        ent->unk48 = ent->unk48 - 0.5f;
        if (ent->unk48 < -9.0f) {
            ent->unk48 = -8.5f;
        }
        player->unk2C += 0.05f;
        if (player->unk2C > 1.0f) {
            player->unk2C = 1.0f;
        }
    }
    else if (player->unk50 > 0) {
        ent->unk48 += 0.5f;
        if (ent->unk48 > 9.0f) {
            ent->unk48 = 8.5f;
        }
        player->unk2C = player->unk2C - 0.05f;
        if (player->unk2C < 0.0f) {
            player->unk2C = 0.0f;
        }
    }
    else {
        ent->unk48 = (ent->unk48 > 0.0f) ? ((ent->unk48 - 0.5f < 0.0f) ? 0.0f : ent->unk48 - 0.5f)
                                         : ((0.5f + ent->unk48 > 0.0f) ? 0.0f : 0.5f + ent->unk48);
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    }
}

void fn_1_703C() { }

void fn_1_7040(M577Team *team)
{
    M577Player *player;
    M577Ent *ent;
    float time;
    s32 i;
    s32 count;

    switch (team->state) {
        case 0:
            if (lbl_1_data_2A0[team->teamNo] != 0) {
                lbl_1_data_2A0[team->teamNo] = 0;
                HuAudFXStop(lbl_1_bss_0[team->teamNo]);
            }
            team->timer = 0;
            team->state++;
        case 1:
            count = team->entCount;
            for (i = 0; i < count; i++) {
                player = team->member[i];
                ent = player->ent;
                player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.1f < 0.5f) ? 0.5f : player->unk2C - 0.1f)
                                                       : ((0.1f + player->unk2C > 0.5f) ? 0.5f : 0.1f + player->unk2C);
                time = player->unk28 * player->unk2C;
                CharMotionTimeSet(player->charNo, time);
                Hu3DMotionTimeSet(ent->id5C, time);
                fn_1_B720(ent->effect, 0);
            }
            if (team->teamNo == 0) {
                fn_1_B720(ent->sub->effect, 0);
            }
            team->timer++;
            if (team->timer == 5) {
                team->state++;
            }
            break;
        case 2:
            team->func = fn_1_703C;
            break;
    }
}

void fn_1_72A8(M577Team *team)
{
    M577Work *work;

    work = lbl_1_bss_C->data;
    team->unk30 = team->unk34;
}

void fn_1_72D0(M577Team *team)
{
    M577Vec2 a;
    M577Vec2 b;
    M577Vec2 pt;
    M577Work *work;
    M577Player *player;
    M577Ent *ent;
    M577Sub *sub;
    M577Vec2 *q;
    float d;
    float dist;
    float dist2;
    float k;
    float time;
    float pan;
    float pitch;
    s32 n;
    s32 i;

    work = lbl_1_bss_C->data;
    player = team->member[0];
    ent = player->ent;
    if (team->unk4A == 0) {
        fn_1_72A8(team);
        fn_1_B720(ent->effect, 1);
        fn_1_B720(ent->sub->effect, 1);
    }
    else {
        team->unk30 = team->unk30 - 0.2f;
        if (team->unk30 < 0.0f) {
            team->unk30 = 0.0f;
            team->func = fn_1_7040;
            team->state = 0;
        }
        if (team->unk30 < team->unk34 / 4.0f) {
            fn_1_B720(ent->effect, 0);
            fn_1_B720(ent->sub->effect, 0);
        }
    }
    ent->pos.x += ent->unk48;
    if (ent->unk48 > -0.3f && ent->unk48 < 0.3f) {
        ent->unk48 = 0.0f;
    }
    sub = ent->sub;
    sub->pos.x += sub->unk18;
    d = sub->pos.x - ent->pos.x;
    dist = fabsf(d);
    if (dist > 100.0f) {
        k = 0.2f * (100.0f - dist);
        ent->pos.x = ent->pos.x - k * (d / dist);
        sub->pos.x += k * (d / dist);
    }
    sub->unk18 = 0.9f * (sub->pos.x - sub->unk14);
    sub->unk14 = sub->pos.x;
    ent->pt.x = ent->pos.x;
    ent->pt.y += team->unk30;
    n = team->ref->count / 2 - 1;
    q = team->ref->points;
    for (i = 0; i < n; i++, q += 2) {
        if (fn_1_B4D0(&ent->pt, q) != 0) {
            break;
        }
    }
    if (i == n) {
        if (player->state == 0) {
            team->mode = 2;
            team->state = 0;
            team->func = fn_1_85F4;
            player->unk4A = 1;
            player->state = 1;
        }
        else {
            q = team->ref->points;
            pt.y = ent->pt.y;
            for (i = 0; i < n; i++, q += 2) {
                a.x = (q[0].x + q[1].x) / 2.0f;
                a.y = (q[0].y + q[1].y) / 2.0f;
                b.x = (q[2].x + q[3].x) / 2.0f;
                b.y = (q[2].y + q[3].y) / 2.0f;
                fn_1_A754(&ent->line, &a, &b);
                pt.x = fn_1_A9D0(&ent->line, pt.y);
                if (fn_1_B4D0(&pt, q) != 0) {
                    break;
                }
            }
            if (pt.x > ent->pt.x) {
                a = q[0];
                b = q[2];
            }
            else {
                a = q[1];
                b = q[3];
            }
            fn_1_A754(&ent->line, &a, &b);
            ent->pos.x = fn_1_A9D0(&ent->line, pt.y);
            if (work->winner == 0 && ent->pt.y > team->ref->lastY) {
                team->func = fn_1_9380;
            }
        }
    }
    else {
        a.x = (q[0].x + q[1].x) / 2.0f;
        a.y = (q[0].y + q[1].y) / 2.0f;
        b.x = (q[2].x + q[3].x) / 2.0f;
        b.y = (q[2].y + q[3].y) / 2.0f;
        fn_1_A754(&ent->line, &a, &b);
        dist2 = fn_1_A8D4(&ent->line, &ent->pt);
        if (dist2 > 75.0f) {
            team->mode = 0;
        }
        else {
            team->mode = 0;
        }
        if (work->winner == 0 && ent->pt.y > team->ref->lastY) {
            team->func = fn_1_9380;
        }
    }
    ent->unk48 *= 0.97f;
    team->progress += team->unk30;
    team->boat->unk0 = (90.0f * team->progress) / team->ref->lastY;
    team->cam->target.x = 0.5f * ent->pos.x;
    Hu3DModelPosSetV(ent->id5C, &ent->pos);
    Hu3DModelPosSet(ent->id60, ent->pos.x, ent->pos.y, ent->pos.z);
    ent->unk58 = ent->unk58 - (360.0f * team->unk30) / 273.94686980565;
    while (ent->unk58 > 180.0f) {
        ent->unk58 -= 360.0f;
    }
    while (ent->unk58 < -180.0f) {
        ent->unk58 += 360.0f;
    }
    Hu3DModelRotSet(ent->id5E, ent->unk58, 0.0f, 0.0f);
    Hu3DModelPosSetV(ent->sub->id28, &ent->sub->pos);
    Hu3DModelPosSet(ent->sub->id2C, ent->sub->pos.x, ent->sub->pos.y, ent->sub->pos.z);
    ent->sub->unk24 -= (360.0f * team->unk30) / 273.94686980565;
    while (ent->sub->unk24 > 180.0f) {
        ent->sub->unk24 -= 360.0f;
    }
    while (ent->sub->unk24 < -180.0f) {
        ent->sub->unk24 += 360.0f;
    }
    Hu3DModelRotSet(ent->sub->id2A, ent->sub->unk24, 0.0f, 0.0f);
    time = player->unk28 * player->unk2C;
    CharMotionTimeSet(player->charNo, time);
    Hu3DMotionTimeSet(ent->id5C, time);
    if (team->unk30 < team->unk34 / 4.0f) {
        if (lbl_1_data_2A0[0] != 0) {
            lbl_1_data_2A0[0] = 0;
            HuAudFXStop(lbl_1_bss_0[0]);
        }
    }
    else {
        pan = ent->pos.x / 700.0f;
        if (pan > 1.0f) {
            pan = 1.0f;
        }
        if (pan < -1.0f) {
            pan = -1.0f;
        }
        pan = 48.0f + 16.0f * pan;
        if (team->unk4A != 0) {
            pitch = team->unk30 / team->unk34;
            pitch = 8191.0f * pitch - 8191.0f;
        }
        else {
            pitch = fabsf(ent->unk48) / 10.0f;
            if (pitch > 1.0f) {
                pitch = 1.0f;
            }
            pitch = 8191.0f * pitch;
        }
        if (lbl_1_data_2A0[0] == 0) {
            lbl_1_bss_0[0] = HuAudFXPlay(0x93C);
            lbl_1_data_2A0[0] = 1;
        }
        HuAudFXPanning(lbl_1_bss_0[0], (s16)pan);
        HuAudFXPitchSet(lbl_1_bss_0[0], (s16)pitch);
    }
}

void fn_1_7D24(M577Team *team)
{
    M577Vec2 a;
    M577Vec2 b;
    M577Vec2 pt;
    M577Work *work;
    M577Player *player;
    M577Ent *ent;
    M577Vec2 *q;
    float speed;
    float pan;
    float maxX;
    float minX;
    float time;
    float dist;
    s32 n;
    s32 i;
    s32 j;
    s32 score;

    work = lbl_1_bss_C->data;
    if (team->unk4A == 0) {
        fn_1_72A8(team);
        for (i = 0; i < 3; i++) {
            player = team->member[i];
            ent = player->ent;
            fn_1_B720(ent->effect, 1);
        }
    }
    else {
        team->unk30 = team->unk30 - 0.2f;
        if (team->unk30 < 0.0f) {
            team->unk30 = 0.0f;
            team->func = fn_1_7040;
            team->state = 0;
        }
        if (team->unk30 < team->unk34 / 4.0f) {
            for (i = 0; i < 3; i++) {
                player = team->member[i];
                ent = player->ent;
                fn_1_B720(ent->effect, 0);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        player = team->member[i];
        ent = player->ent;
        ent->pos.x += ent->unk48;
    }
    score = 0;
    for (j = 0; j < 3; j++) {
        player = team->member[j];
        ent = player->ent;
        ent->pt.x = ent->pos.x;
        ent->pt.y += team->unk30;
        n = team->ref->count / 2 - 1;
        q = team->ref->points;
        for (i = 0; i < n; i++, q += 2) {
            if (fn_1_B4D0(&ent->pt, q) != 0) {
                break;
            }
        }
        if (i == n) {
            if (player->state == 0) {
                score -= 3;
                player->unk4A = 1;
            }
            else {
                q = team->ref->points;
                pt.y = ent->pt.y;
                for (i = 0; i < n; i++, q += 2) {
                    a.x = (q[0].x + q[1].x) / 2.0f;
                    a.y = (q[0].y + q[1].y) / 2.0f;
                    b.x = (q[2].x + q[3].x) / 2.0f;
                    b.y = (q[2].y + q[3].y) / 2.0f;
                    fn_1_A754(&ent->line, &a, &b);
                    pt.x = fn_1_A9D0(&ent->line, pt.y);
                    if (fn_1_B4D0(&pt, q) != 0) {
                        break;
                    }
                }
                if (pt.x > ent->pt.x) {
                    a = q[0];
                    b = q[2];
                }
                else {
                    a = q[1];
                    b = q[3];
                }
                fn_1_A754(&ent->line, &a, &b);
                ent->pos.x = fn_1_A9D0(&ent->line, pt.y);
            }
        }
        else {
            a.x = (q[0].x + q[1].x) / 2.0f;
            a.y = (q[0].y + q[1].y) / 2.0f;
            b.x = (q[2].x + q[3].x) / 2.0f;
            b.y = (q[2].y + q[3].y) / 2.0f;
            fn_1_A754(&ent->line, &a, &b);
            dist = fn_1_A8D4(&ent->line, &ent->pt);
            if (dist > 75.0f) {
                score += 1;
            }
        }
    }
    if (score < 0) {
        team->mode = 2;
        team->state = 0;
        team->func = fn_1_8BB8;
    }
    else {
        if (score == 0) {
            team->mode = 0;
        }
        else {
            team->mode = 0;
        }
        player = team->member[0];
        ent = player->ent;
        if (work->winner == 1 && ent->pt.y > team->ref->lastY) {
            team->func = fn_1_9C08;
        }
    }
    team->progress += team->unk30;
    team->boat->unk0 = (90.0f * team->progress) / team->ref->lastY;
    speed = 0.0f;
    maxX = -20000.0f;
    minX = 20000.0f;
    for (i = 0; i < 3; i++) {
        player = team->member[i];
        ent = player->ent;
        time = player->unk28 * player->unk2C;
        CharMotionTimeSet(player->charNo, time);
        Hu3DMotionTimeSet(ent->id5C, time);
        Hu3DModelPosSetV(ent->id5C, &ent->pos);
        Hu3DModelPosSet(ent->id60, ent->pos.x, ent->pos.y, ent->pos.z);
        ent->unk58 = ent->unk58 - (360.0f * team->unk30) / 273.94686980565;
        while (ent->unk58 > 180.0f) {
            ent->unk58 -= 360.0f;
        }
        while (ent->unk58 < -180.0f) {
            ent->unk58 += 360.0f;
        }
        Hu3DModelRotSet(ent->id5E, ent->unk58, 0.0f, 0.0f);
        if (ent->pos.x > maxX) {
            maxX = ent->pos.x;
        }
        if (ent->pos.x < minX) {
            minX = ent->pos.x;
        }
        speed += fabsf(ent->unk48);
    }
    team->cam->target.x = 0.5f * (maxX + minX);
    if (team->unk30 < team->unk34 / 4.0f) {
        if (lbl_1_data_2A0[1] != 0) {
            lbl_1_data_2A0[1] = 0;
            HuAudFXStop(lbl_1_bss_0[1]);
        }
    }
    else {
        pan = (maxX + minX) / 700.0f;
        if (pan > 1.0f) {
            pan = 1.0f;
        }
        if (pan < -1.0f) {
            pan = -1.0f;
        }
        pan = 80.0f + 16.0f * pan;
        if (team->unk4A != 0) {
            speed = team->unk30 / team->unk34;
            speed = 8191.0f * speed - 8191.0f;
        }
        else {
            speed = speed / 3.0f;
            speed = speed / 9.0f;
            if (speed > 1.0f) {
                speed = 1.0f;
            }
            speed = 8191.0f * speed;
        }
        if (lbl_1_data_2A0[1] == 0) {
            lbl_1_bss_0[1] = HuAudFXPlay(0x93D);
            lbl_1_data_2A0[1] = 1;
        }
        HuAudFXPanning(lbl_1_bss_0[1], (s16)pan);
        HuAudFXPitchSet(lbl_1_bss_0[1], (s16)speed);
    }
}

#define M577_POOL_ADD(n_, pool_, fn_, data_) \
    do { \
        (n_) = (pool_)->free; \
        if ((n_) != NULL) { \
            (pool_)->free = (n_)->next; \
            (n_)->func = (fn_); \
            (n_)->data = (data_); \
            (n_)->next = (pool_)->used; \
            if ((n_)->next != NULL) { \
                (n_)->next->prev = (n_); \
            } \
            (pool_)->used = (n_); \
        } \
    } while (0)

void fn_1_85F4(M577Team *team)
{
    Vec a;
    Vec b;
    M577Vec2 pt;
    M577Work *work;
    M577Player *player;
    M577Ent *ent;
    M577Vec2 *q;
    float pan;
    float t;
    s32 n;
    s32 i;
    M577PoolNode *node1;
    M577PoolNode *node2;

    work = lbl_1_bss_C->data;
    player = team->member[0];
    ent = player->ent;
    switch (team->state) {
        case 0:
            if (lbl_1_data_2A0[0] != 0) {
                lbl_1_data_2A0[0] = 0;
                HuAudFXStop(lbl_1_bss_0[0]);
            }
            pan = ent->pos.x / 700.0f;
            if (pan > 1.0f) {
                pan = 1.0f;
            }
            if (pan < -1.0f) {
                pan = -1.0f;
            }
            pan = 48.0f + 16.0f * pan;
            HuAudFXPlayPan(0x93E, (s16)pan);
            HuAudFXPlayPan(lbl_1_data_2A8[player->charNo], (s16)pan);
            n = team->ref->count / 2 - 1;
            q = team->ref->points;
            pt.y = ent->pt.y;
            for (i = 0; i < n; i++, q += 2) {
                a.x = (q[0].x + q[1].x) / 2.0f;
                a.y = (q[0].y + q[1].y) / 2.0f;
                b.x = (q[2].x + q[3].x) / 2.0f;
                b.y = (q[2].y + q[3].y) / 2.0f;
                fn_1_A754(&ent->line, (M577Vec2 *)&a, (M577Vec2 *)&b);
                pt.x = fn_1_A9D0(&ent->line, pt.y);
                if (fn_1_B4D0(&pt, q) != 0) {
                    ent->unk4C = pt.x;
                    break;
                }
            }
            ent->unk50 = ent->pt.x;
            ent->unk48 = 0.0f;
            ent->sub->unk14 = ent->sub->pos.x;
            ent->sub->unk18 = 0.0f;
            ent->sub->unk1C = ent->unk4C;
            player->unk50 = 0;
            fn_1_B720(ent->effect, 0);
            fn_1_B720(ent->sub->effect, 0);
            M577_POOL_ADD(node1, &work->pool, fn_1_AB34, player);
            player->unk4C = 0;
            team->state++;
            break;
        case 1:
            if (player->unk4A != 1) {
                team->state++;
                team->timer = 0;
            }
            break;
        case 2:
            team->timer++;
            n = team->eff[0]->count;
            if ((team->timer & 1) != 0) {
                Hu3DModelAttrSet(ent->id5C, 1);
                Hu3DModelAttrSet(ent->id60, 1);
                Hu3DModelAttrSet(ent->sub->id28, 1);
                Hu3DModelAttrSet(ent->sub->id2C, 1);
                for (i = 0; i < n; i++) {
                    Hu3DModelAttrSet(team->eff[0]->id[i], 1);
                }
            }
            else {
                Hu3DModelAttrReset(ent->id5C, 1);
                Hu3DModelAttrReset(ent->id60, 1);
                Hu3DModelAttrReset(ent->sub->id28, 1);
                Hu3DModelAttrReset(ent->sub->id2C, 1);
                for (i = 0; i < n; i++) {
                    Hu3DModelAttrReset(team->eff[0]->id[i], 1);
                }
            }
            t = (float)team->timer / 30.0f;
            ent->pos.x = ent->unk50 * (1.0f - t) + ent->unk4C * t;
            ent->sub->pos.x = ent->sub->unk14 * (1.0f - t) + ent->sub->unk1C * t;
            team->cam->target.x = 0.5f * ent->pos.x;
            if (team->timer == 30) {
                Hu3DModelAttrReset(ent->id5C, 1);
                ent->sub->unk14 = ent->pos.x;
                team->mode = 0;
                team->func = fn_1_72D0;
                player->unk4A = 0;
                M577_POOL_ADD(node2, &work->pool, fn_1_B318, player);
                player->state = 90;
            }
            break;
    }
    Hu3DModelPosSetV(ent->id5C, &ent->pos);
    Hu3DModelPosSetV(ent->sub->id28, &ent->sub->pos);
    Hu3DModelPosSetV(ent->id60, &ent->pos);
    Hu3DModelPosSetV(ent->sub->id2C, &ent->sub->pos);
}

void fn_1_8BB8(M577Team *team)
{
    Vec a;
    float maxX2;
    M577Vec2 pt;
    M577PoolNode *node3;
    M577Player *player;
    float minX2;
    M577Vec2 *q;
    M577PoolNode *node1;
    M577Work *work;
    M577PoolNode *node2;
    float maxX;
    s32 i;
    float pan;
    Vec b;
    M577Ent *ent;
    float t;
    s32 n;
    float minX;
    s32 j;

    work = lbl_1_bss_C->data;
    switch (team->state) {
        case 0:
            if (lbl_1_data_2A0[1] != 0) {
                lbl_1_data_2A0[1] = 0;
                HuAudFXStop(lbl_1_bss_0[1]);
            }
            maxX = -10000.0f;
            minX = 10000.0f;
            n = team->ref->count / 2 - 1;
            for (i = 0; i < 3; i++) {
                player = team->member[i];
                ent = player->ent;
                if (ent->pos.x > maxX) {
                    maxX = ent->pos.x;
                }
                if (ent->pos.x < minX) {
                    minX = ent->pos.x;
                }
                fn_1_B720(ent->effect, 0);
                if (player->unk4A != 0) {
                    M577_POOL_ADD(node1, &work->pool, fn_1_AB34, player);
                    player->unk4C = 0;
                }
                else {
                    M577_POOL_ADD(node2, &work->pool, fn_1_AF68, player);
                    player->unk4C = 0;
                }
                if (player->unk4A != 0) {
                    q = team->ref->points;
                    pt.y = ent->pt.y;
                    for (j = 0; j < n; j++, q += 2) {
                        a.x = (q[0].x + q[1].x) / 2.0f;
                        a.y = (q[0].y + q[1].y) / 2.0f;
                        b.x = (q[2].x + q[3].x) / 2.0f;
                        b.y = (q[2].y + q[3].y) / 2.0f;
                        fn_1_A754(&ent->line, (M577Vec2 *)&a, (M577Vec2 *)&b);
                        pt.x = fn_1_A9D0(&ent->line, pt.y);
                        if (fn_1_B4D0(&pt, q) != 0) {
                            ent->unk4C = pt.x;
                            break;
                        }
                    }
                    ent->unk50 = ent->pt.x;
                    ent->unk48 = 0.0f;
                    player->unk50 = 0;
                }
            }
            pan = (maxX + minX) / 700.0f;
            if (pan > 1.0f) {
                pan = 1.0f;
            }
            if (pan < -1.0f) {
                pan = -1.0f;
            }
            pan = 80.0f + 16.0f * pan;
            HuAudFXPlayPan(0x93F, (s16)pan);
            for (i = 0; i < 3; i++) {
                player = team->member[i];
                if (player->unk4A != 0) {
                    HuAudFXPlayPan(lbl_1_data_2A8[player->charNo], (s16)pan);
                }
            }
            team->state++;
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                if (team->member[i]->unk4A == 1) {
                    break;
                }
            }
            if (i == 3) {
                team->state++;
                team->timer = 0;
            }
            break;
        case 2:
            team->timer++;
            if (team->timer == 30) {
                Hu3DModelAttrReset(team->ent[0]->id5C, 1);
                Hu3DModelAttrReset(team->ent[1]->id5C, 1);
                Hu3DModelAttrReset(team->ent[2]->id5C, 1);
                team->mode = 0;
                team->func = fn_1_7D24;
                for (i = 0; i < 3; i++) {
                    player = team->member[i];
                    M577_POOL_ADD(node3, &work->pool, fn_1_B318, player);
                    player->state = 90;
                    if (player->unk4A == 2) {
                        player->unk4A = 0;
                    }
                }
            }
            n = team->eff[0]->count;
            if ((team->timer & 1) != 0) {
                for (i = 0; i < 3; i++) {
                    ent = team->ent[i];
                    Hu3DModelAttrSet(ent->id5C, 1);
                    Hu3DModelAttrSet(ent->id60, 1);
                }
                for (i = 0; i < n; i++) {
                    Hu3DModelAttrSet(team->eff[0]->id[i], 1);
                    Hu3DModelAttrSet(team->eff[1]->id[i], 1);
                }
            }
            else {
                for (i = 0; i < 3; i++) {
                    ent = team->ent[i];
                    Hu3DModelAttrReset(ent->id5C, 1);
                    Hu3DModelAttrReset(ent->id60, 1);
                }
                for (i = 0; i < n; i++) {
                    Hu3DModelAttrReset(team->eff[0]->id[i], 1);
                    Hu3DModelAttrReset(team->eff[1]->id[i], 1);
                }
            }
            t = (float)team->timer / 30.0f;
            for (i = 0; i < 3; i++) {
                player = team->member[i];
                ent = player->ent;
                if (player->unk4A == 2) {
                    ent->pos.x = ent->unk50 * (1.0f - t) + ent->unk4C * t;
                }
            }
            maxX2 = -20000.0f;
            minX2 = 20000.0f;
            for (i = 0; i < 3; i++) {
                ent = team->ent[i];
                if (ent->pos.x > maxX2) {
                    maxX2 = ent->pos.x;
                }
                if (ent->pos.x < minX2) {
                    minX2 = ent->pos.x;
                }
            }
            team->cam->target.x = 0.5f * (maxX2 + minX2);
            break;
    }
    Hu3DModelPosSetV(team->ent[0]->id5C, &team->ent[0]->pos);
    Hu3DModelPosSetV(team->ent[1]->id5C, &team->ent[1]->pos);
    Hu3DModelPosSetV(team->ent[2]->id5C, &team->ent[2]->pos);
    Hu3DModelPosSetV(team->ent[0]->id60, &team->ent[0]->pos);
    Hu3DModelPosSetV(team->ent[1]->id60, &team->ent[1]->pos);
    Hu3DModelPosSetV(team->ent[2]->id60, &team->ent[2]->pos);
}

void fn_1_9380(M577Team *team)
{
    M577Work *work;
    M577Player *player;
    M577Ent *ent;
    M577Sub *sub;
    float d;
    float dist;
    float k;
    float time;
    float pan;
    float pitch;

    player = team->member[0];
    ent = player->ent;
    if (team->unk4A == 0) {
        work = lbl_1_bss_C->data;
        team->unk30 = team->unk34;
        fn_1_B720(ent->effect, 1);
        fn_1_B720(ent->sub->effect, 1);
    }
    else {
        team->unk30 = team->unk30 - 0.05f;
        if (team->unk30 < 0.0f) {
            team->unk30 = 0.0f;
            team->func = fn_1_7040;
            team->state = 0;
        }
        if (team->unk30 < team->unk34 / 4.0f) {
            fn_1_B720(ent->effect, 0);
            fn_1_B720(ent->sub->effect, 0);
        }
    }
    ent->pos.x = (ent->pos.x > 0.0f) ? ((ent->pos.x - 1.5f < 0.0f) ? 0.0f : ent->pos.x - 1.5f)
                                     : ((1.5f + ent->pos.x > 0.0f) ? 0.0f : 1.5f + ent->pos.x);
    ent->unk48 = 0.0f;
    sub = ent->sub;
    sub->pos.x += sub->unk18;
    d = sub->pos.x - ent->pos.x;
    dist = fabsf(d);
    if (dist > 100.0f) {
        k = 0.2f * (100.0f - dist);
        ent->pos.x = ent->pos.x - k * (d / dist);
        sub->pos.x += k * (d / dist);
    }
    sub->unk18 = 0.9f * (sub->pos.x - sub->unk14);
    sub->unk14 = sub->pos.x;
    team->progress += team->unk30;
    team->boat->unk0 = (90.0f * team->progress) / team->ref->lastY;
    team->cam->target.x = 0.5f * ent->pos.x;
    Hu3DModelPosSetV(ent->id5C, &ent->pos);
    Hu3DModelPosSet(ent->id60, ent->pos.x, ent->pos.y, ent->pos.z);
    ent->unk58 = ent->unk58 - (360.0f * team->unk30) / 273.94686980565;
    while (ent->unk58 > 180.0f) {
        ent->unk58 -= 360.0f;
    }
    while (ent->unk58 < -180.0f) {
        ent->unk58 += 360.0f;
    }
    Hu3DModelRotSet(ent->id5E, ent->unk58, 0.0f, 0.0f);
    Hu3DModelPosSetV(ent->sub->id28, &ent->sub->pos);
    Hu3DModelPosSet(ent->sub->id2C, ent->sub->pos.x, ent->sub->pos.y, ent->sub->pos.z);
    ent->sub->unk24 -= (360.0f * team->unk30) / 273.94686980565;
    while (ent->sub->unk24 > 180.0f) {
        ent->sub->unk24 -= 360.0f;
    }
    while (ent->sub->unk24 < -180.0f) {
        ent->sub->unk24 += 360.0f;
    }
    Hu3DModelRotSet(ent->sub->id2A, ent->sub->unk24, 0.0f, 0.0f);
    player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                           : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
    time = player->unk28 * player->unk2C;
    CharMotionTimeSet(player->charNo, time);
    Hu3DMotionTimeSet(ent->id5C, time);
    if (team->unk30 < team->unk34 / 4.0f) {
        if (lbl_1_data_2A0[0] != 0) {
            lbl_1_data_2A0[0] = 0;
            HuAudFXStop(lbl_1_bss_0[0]);
        }
    }
    else {
        pan = ent->pos.x / 700.0f;
        if (pan > 1.0f) {
            pan = 1.0f;
        }
        if (pan < -1.0f) {
            pan = -1.0f;
        }
        pan = 48.0f + 16.0f * pan;
        if (team->unk4A != 0) {
            pitch = team->unk30 / team->unk34;
            pitch = 8191.0f * pitch - 8191.0f;
        }
        else {
            pitch = fabsf(ent->unk48) / 10.0f;
            if (pitch > 1.0f) {
                pitch = 1.0f;
            }
            pitch = 8191.0f * pitch;
        }
        if (lbl_1_data_2A0[0] == 0) {
            lbl_1_bss_0[0] = HuAudFXPlay(0x93C);
            lbl_1_data_2A0[0] = 1;
        }
        HuAudFXPanning(lbl_1_bss_0[0], (s16)pan);
        HuAudFXPitchSet(lbl_1_bss_0[0], (s16)pitch);
    }
}

void fn_1_9C08(M577Team *team)
{
    M577Work *work;
    M577Player *player;
    M577Ent *ent;
    float speed;
    float maxX;
    float minX;
    float time;
    float pan;
    s32 i;

    if (team->unk4A == 0) {
        work = lbl_1_bss_C->data;
        team->unk30 = team->unk34;
        for (i = 0; i < 3; i++) {
            player = team->member[i];
            ent = player->ent;
            fn_1_B720(ent->effect, 1);
        }
    }
    else {
        team->unk30 = team->unk30 - 0.05f;
        if (team->unk30 < 0.0f) {
            team->unk30 = 0.0f;
            team->func = fn_1_7040;
            team->state = 0;
        }
        if (team->unk30 < team->unk34 / 4.0f) {
            for (i = 0; i < 3; i++) {
                player = team->member[i];
                ent = player->ent;
                fn_1_B720(ent->effect, 0);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        player = team->member[i];
        ent = player->ent;
        ent->pos.x = (ent->pos.x > 0.0f) ? ((ent->pos.x - 1.5f < 0.0f) ? 0.0f : ent->pos.x - 1.5f)
                                         : ((1.5f + ent->pos.x > 0.0f) ? 0.0f : 1.5f + ent->pos.x);
        ent->unk48 = 0.0f;
    }
    team->progress += team->unk30;
    team->boat->unk0 = (90.0f * team->progress) / team->ref->lastY;
    speed = 0.0f;
    maxX = -20000.0f;
    minX = 20000.0f;
    for (i = 0; i < 3; i++) {
        player = team->member[i];
        ent = player->ent;
        player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                               : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
        time = player->unk28 * player->unk2C;
        CharMotionTimeSet(player->charNo, time);
        Hu3DMotionTimeSet(ent->id5C, time);
        Hu3DModelPosSetV(ent->id5C, &ent->pos);
        Hu3DModelPosSet(ent->id60, ent->pos.x, ent->pos.y, ent->pos.z);
        ent->unk58 = ent->unk58 - (360.0f * team->unk30) / 273.94686980565;
        while (ent->unk58 > 180.0f) {
            ent->unk58 -= 360.0f;
        }
        while (ent->unk58 < -180.0f) {
            ent->unk58 += 360.0f;
        }
        Hu3DModelRotSet(ent->id5E, ent->unk58, 0.0f, 0.0f);
        if (ent->pos.x > maxX) {
            maxX = ent->pos.x;
        }
        if (ent->pos.x < minX) {
            minX = ent->pos.x;
        }
        speed += fabsf(ent->unk48);
    }
    team->cam->target.x = 0.5f * (maxX + minX);
    if (team->unk30 < team->unk34 / 4.0f) {
        if (lbl_1_data_2A0[1] != 0) {
            lbl_1_data_2A0[1] = 0;
            HuAudFXStop(lbl_1_bss_0[1]);
        }
    }
    else {
        pan = (maxX + minX) / 700.0f;
        if (pan > 1.0f) {
            pan = 1.0f;
        }
        if (pan < -1.0f) {
            pan = -1.0f;
        }
        pan = 80.0f + 16.0f * pan;
        if (team->unk4A != 0) {
            speed = team->unk30 / team->unk34;
            speed = 8191.0f * speed - 8191.0f;
        }
        else {
            speed = speed / 3.0f;
            speed = speed / 9.0f;
            if (speed > 1.0f) {
                speed = 1.0f;
            }
            speed = 8191.0f * speed;
        }
        if (lbl_1_data_2A0[1] == 0) {
            lbl_1_bss_0[1] = HuAudFXPlay(0x93D);
            lbl_1_data_2A0[1] = 1;
        }
        HuAudFXPanning(lbl_1_bss_0[1], (s16)pan);
        HuAudFXPitchSet(lbl_1_bss_0[1], (s16)speed);
    }
}

void fn_1_A36C(M577Team *team)
{
    M577Player *player;
    M577Ent *ent;

    player = team->member[0];
    ent = player->ent;
    Hu3DModelPosSetV(ent->id5C, &ent->pos);
    Hu3DModelPosSet(ent->id60, ent->pos.x, ent->pos.y, ent->pos.z);
    ent->unk58 = ent->unk58 - 19.7118514397737;
    while (ent->unk58 > 180.0f) {
        ent->unk58 -= 360.0f;
    }
    while (ent->unk58 < -180.0f) {
        ent->unk58 += 360.0f;
    }
    Hu3DModelRotSet(ent->id5E, ent->unk58, 0.0f, 0.0f);
    Hu3DModelPosSetV(ent->sub->id28, &ent->sub->pos);
    Hu3DModelPosSet(ent->sub->id2C, ent->sub->pos.x, ent->sub->pos.y, ent->sub->pos.z);
    ent->sub->unk24 -= 19.7118514397737;
    while (ent->sub->unk24 > 180.0f) {
        ent->sub->unk24 -= 360.0f;
    }
    while (ent->sub->unk24 < -180.0f) {
        ent->sub->unk24 += 360.0f;
    }
    Hu3DModelRotSet(ent->sub->id2A, ent->sub->unk24, 0.0f, 0.0f);
    if (lbl_1_data_2A0[0] == 0) {
        lbl_1_bss_0[0] = HuAudFXPlay(0x93C);
        lbl_1_data_2A0[0] = 1;
    }
    HuAudFXPanning(lbl_1_bss_0[0], 0x40);
    HuAudFXPitchSet(lbl_1_bss_0[0], 0);
}

void fn_1_A5CC(M577Team *team)
{
    M577Player *player;
    M577Ent *ent;
    s32 i;

    for (i = 0; i < 3; i++) {
        player = team->member[i];
        ent = player->ent;
        Hu3DModelPosSetV(ent->id5C, &ent->pos);
        Hu3DModelPosSet(ent->id60, ent->pos.x, ent->pos.y, ent->pos.z);
        ent->unk58 = ent->unk58 - 19.7118514397737;
        while (ent->unk58 > 180.0f) {
            ent->unk58 -= 360.0f;
        }
        while (ent->unk58 < -180.0f) {
            ent->unk58 += 360.0f;
        }
        Hu3DModelRotSet(ent->id5E, ent->unk58, 0.0f, 0.0f);
    }
    if (lbl_1_data_2A0[1] == 0) {
        lbl_1_bss_0[1] = HuAudFXPlay(0x93D);
        lbl_1_data_2A0[1] = 1;
    }
    HuAudFXPanning(lbl_1_bss_0[1], 0x40);
    HuAudFXPitchSet(lbl_1_bss_0[1], 0);
}

void fn_1_A754(M577Line *line, M577Vec2 *p1, M577Vec2 *p2)
{
    line->vert = (p1->x == p2->x);
    if (line->vert) {
        line->b = p1->x;
    }
    else {
        line->slope = (p2->y - p1->y) / (p2->x - p1->x);
        line->b = p1->y + (-line->slope * p1->x);
        line->norm = sqrtf(1.0f + line->slope * line->slope);
    }
}

float fn_1_A8D4(M577Line *line, M577Vec2 *pt)
{
    float ret;

    if (line->vert) {
        ret = fabsf(line->b - pt->x);
    }
    else {
        ret = fabsf(line->b + (line->slope * pt->x - pt->y)) / line->norm;
    }
    return ret;
}

float fn_1_A9D0(M577Line *line, float y)
{
    float ret;
    float denom;

    if (line->vert) {
        ret = line->b;
    }
    else {
        if (0.0f == line->slope) {
            denom = 0.000001f;
        }
        else {
            denom = line->slope;
        }
        ret = (y - line->b) / denom;
    }
    return ret;
}

void fn_1_AA4C(M577Work *work)
{
    M577Team *team;

    team = &work->team[0];
    Hu3DModelObjPosGet(team->ent[0]->id5C, "mark02", team->ent[0]->anchorA);
    Hu3DModelObjPosGet(team->ent[0]->sub->id28, "mark01", team->ent[0]->sub->anchor);
    team = &work->team[1];
    Hu3DModelObjPosGet(team->ent[0]->id5C, "mark02", team->ent[0]->anchorA);
    Hu3DModelObjPosGet(team->ent[1]->id5C, "mark01", team->ent[1]->anchorB);
    Hu3DModelObjPosGet(team->ent[1]->id5C, "mark02", team->ent[1]->anchorA);
    Hu3DModelObjPosGet(team->ent[2]->id5C, "mark01", team->ent[2]->anchorB);
}

s32 fn_1_AB34(M577PoolNode *node)
{
    M577Player *player;
    float t;
    float time;
    s32 done;

    done = 0;
    player = node->data;
    switch (player->unk4C) {
        case 0:
            CharMotionShiftSet(player->charNo, player->obj->mtnId[3], 0.0f, 5.0f, 0x40000001);
            omVibrate(player->playerNo, 60, 12, 0);
            player->unk4E = 0;
            player->unk4C++;
        case 1:
            player->unk4E++;
            if (player->unk4E == 60) {
                player->unk4C++;
            }
            t = (float)player->unk4E / 60.0f;
            player->ent->pos.y = player->ent->unk54
                + (15.0f * (1.0f - t)) * (1.0 - cos(M_PI * (72.0f * (float)player->unk4E) / 180.0));
            player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                                   : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
            time = player->unk28 * player->unk2C;
            Hu3DMotionTimeSet(player->ent->id5C, time);
            break;
        case 2:
            player->ent->pos.y = player->ent->unk54;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[4], 0.0f, 5.0f, 0);
            player->unk4C++;
        case 3:
            if (player->obj->mtnId[4] == Hu3DMotionIDGet(player->modelId)) {
                player->unk4C++;
            }
            break;
        case 4:
            if (Hu3DMotionEndCheck(player->modelId) != 0) {
                CharMotionSet(player->charNo, player->obj->mtnId[5]);
                player->unk4C++;
            }
            break;
        case 5:
            if (Hu3DMotionEndCheck(player->modelId) != 0) {
                CharMotionSet(player->charNo, player->obj->mtnId[2]);
                CharModelAttrSet(player->charNo, 0x40000002);
                player->unk2C = 0.5f;
                time = player->unk28 * player->unk2C;
                CharMotionTimeSet(player->charNo, time);
                Hu3DMotionTimeSet(player->ent->id5C, time);
                player->unk4A = 2;
                done = 1;
            }
            break;
    }
    return done;
}

s32 fn_1_AF68(M577PoolNode *node)
{
    M577Player *player;
    float time;
    s32 done;

    done = 0;
    player = node->data;
    switch (player->unk4C) {
        case 0:
            omVibrate(player->playerNo, 60, 4, 2);
            player->unk4E = 0;
            player->unk4C++;
        case 1:
            player->unk4E++;
            if (player->unk4E == 60) {
                done = 1;
            }
            player->unk2C = (player->unk2C > 0.5f) ? ((player->unk2C - 0.05f < 0.5f) ? 0.5f : player->unk2C - 0.05f)
                                                   : ((0.05f + player->unk2C > 0.5f) ? 0.5f : 0.05f + player->unk2C);
            time = player->unk28 * player->unk2C;
            CharMotionTimeSet(player->charNo, time);
            Hu3DMotionTimeSet(player->ent->id5C, time);
            break;
    }
    return done;
}

void fn_1_B134(M577Work *work)
{
    float p;
    float y;

    p = work->team[0].progress / work->path.lastY;
    if (p > 1.0f) {
        p = 1.0f;
    }
    y = 400.0f * (1.0f - p) + 120.0f * p;
    espPosSet(work->esp[1], 276.0f, y);
    p = work->team[1].progress / work->path.lastY;
    if (p > 1.0f) {
        p = 1.0f;
    }
    y = 400.0f * (1.0f - p) + 120.0f * p;
    espPosSet(work->esp[2], 300.0f, y);
}

void fn_1_B26C(M577Work *work)
{
    s16 model;
    float rot;
    float t;

    model = work->ids[13];
    work->unk1B54 += 10.0f;
    t = work->unk1B54 / work->path.lastY;
    rot = 90.0f * t;
    Hu3DModelRotSet(model, rot, 0.0f, 0.0f);
}

s32 fn_1_B318(M577PoolNode *node)
{
    M577Player *player;
    s32 done;

    done = 0;
    player = node->data;
    player->state--;
    if (player->state == 0) {
        done = 1;
    }
    if ((player->state & 1) != 0) {
        Hu3DModelAttrSet(player->ent->id5C, 1);
        Hu3DModelAttrSet(player->ent->id60, 1);
    }
    else {
        Hu3DModelAttrReset(player->ent->id5C, 1);
        Hu3DModelAttrReset(player->ent->id60, 1);
    }
    return done;
}

s32 fn_1_B3CC(M577PoolNode *node)
{
    s16 *p;

    p = node->data;
    if (*p == 1) {
        HuAudFXPlayPan(0x942, 0x50);
        return 1;
    }
    (*p)++;
    return 0;
}

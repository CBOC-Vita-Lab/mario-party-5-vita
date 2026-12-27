#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/mg/seqman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/frand.h"
#include "game/flag.h"
#include "datanum/char.h"

#include "REL/m538Dll.h"

#include <math.h>

static inline float M538Angle(float x, float y)
{
    if (y == 0.0f) {
        if (x >= 0.0f) {
            return M_PI / 2;
        } else {
            return -(M_PI / 2);
        }
    } else {
        return atan2f(x, y);
    }
}

// Used only by the unreferenced fn_1_69C4
typedef struct M538Unused_s {
    u8 pad_00[0x48];
    s16 mdl;
} M538Unused;

typedef void (*M538VoidFunc)(void);
extern M538VoidFunc _ctors[];
extern M538VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_1FC(s16 mode, s16 frameNo);
void fn_1_264(s16 mode, s16 frameNo);
void fn_1_4A4(s16 mode, s16 frameNo);
void fn_1_4F8(s16 mode, s16 frameNo);
void fn_1_614(s16 mode, s16 frameNo);
void fn_1_848(s16 mode, s16 frameNo);
void fn_1_BB4(s16 mode, s16 frameNo);
void fn_1_CC0(s16 mode, s16 frameNo);
void fn_1_CFC(s16 mode, s16 frameNo);
void fn_1_D1C(OMOBJ *obj);
void fn_1_FD0(OMOBJ *obj);
void fn_1_1194(void);
void fn_1_1198(OMOBJ *obj);
void fn_1_12F0(OMOBJ *obj);
void fn_1_1378(void);
void fn_1_137C(M538Work *work);
void fn_1_13D8(M538Work *work);
void fn_1_1488(M538Work *work);
void fn_1_1574(M538Work *work);
void fn_1_1650(M538Cam *cam);
void fn_1_16BC(M538Cam *cam);
void fn_1_1958(M538Work *work);
s32 fn_1_1B94(M538Player *player);
s32 fn_1_1DC8(M538Player *player);
s32 fn_1_2988(M538Player *player);
s32 fn_1_29F8(M538Player *player);
s32 fn_1_2CB8(M538Player *player);
s32 fn_1_32C4(M538Player *player);
s32 fn_1_39DC(M538Player *player);
s32 fn_1_3B2C(M538Player *player);
s32 fn_1_3CD4(M538Player *player);
s32 fn_1_3E7C(M538Player *player);
s32 fn_1_3F60(M538Player *player);
s32 fn_1_4428(M538Player *player);
s32 fn_1_44AC(M538Blink *blink);
void fn_1_4534(M538Player *player);
void fn_1_4714(M538Work *work);
void fn_1_4968(M538Work *work);
void fn_1_4C38(M538Work *work);
void fn_1_4F74(M538Work *work);
s32 fn_1_55C8(M538Player *player, f32 *x, f32 *z);
void fn_1_56A4(M538Work *work);
void fn_1_5FC4(M538Marker *marker, s16 type);
s32 fn_1_61F8(M538Marker *marker);
s32 fn_1_62B4(M538Marker *marker);
s32 fn_1_6400(M538Marker *marker);
s32 fn_1_6558(M538Marker *marker);
s32 fn_1_66A4(M538Marker *marker);
s32 fn_1_6918(M538Marker *marker);
void fn_1_69C4(M538Unused *unused);
void fn_1_6AE4(M538Player *player);
void fn_1_6C24(M538Player *player);
void fn_1_6CD4(M538Work *work);
M538Task *fn_1_6D98(M538Work *work, s32 (*func)(M538Task *), void *data);
void fn_1_6DEC(M538Work *work, M538Task *task);
void fn_1_6E50(M538Work *work);
s32 fn_1_6F24(M538Task *task);
void fn_1_72CC(M538Intro *intro);
void fn_1_765C(M538Intro *intro);
void fn_1_77A4(M538Intro *intro);
s32 fn_1_788C(M538Cam *cam);
s32 fn_1_7AA0(M538Cam *cam);
s32 fn_1_7CB0(M538Cam *cam);
s32 fn_1_7F04(M538Player *player);
s32 fn_1_7FAC(M538Player *player);
s32 fn_1_8554(M538Player *player);
void fn_1_87E4(M538Pool *pool, M538Fx *fx, s32 count);
M538Fx *fn_1_8858(M538Pool *pool, s32 (*func)(M538Fx *));
void fn_1_88A8(M538Fx *fx);
void fn_1_8920(M538Pool *pool);
void fn_1_8A00(M538Work *work);
void fn_1_8B6C(M538Work *work);
s32 fn_1_8CD8(M538Fx *fx);
s32 fn_1_8F58(M538Fx *fx);
s32 fn_1_9024(M538Task *task);
s32 fn_1_91D8(Vec *pos);
void fn_1_93C4(M538Work *work);
s32 fn_1_94DC(M538Fx *fx);
s32 fn_1_9C04(M538Fx *fx);
void fn_1_A2A4(M538Work *work);
void fn_1_A368(M538Work *work);
s32 fn_1_A424(M538Tick *tick);
void fn_1_A6F8(M538Work *work);
void fn_1_A8A0(M538Orbs *orbs);
s32 fn_1_AB54(M538Task *task);
s32 fn_1_B0D0(M538Task *task);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_1FC,
    fn_1_264,
    fn_1_4A4,
    fn_1_4F8,
    fn_1_614,
    fn_1_848,
    fn_1_BB4,
    fn_1_CC0,
    fn_1_CFC,
};

// Character motion data ids (11 per character)
u32 lbl_1_data_28[13][11] = {
    { 0x0087007A, 0x0087007C, 0x0087007D, 0x008C005C, 0x008C005D, 0x0087007E, 0x008C002B, 0x008C0001, 0x008C0006, 0x008C0017, 0x008C0000 },
    { 0x002E007A, 0x002E007C, 0x002E007D, 0x0033005C, 0x0033005D, 0x002E007E, 0x0033002B, 0x00330001, 0x00330006, 0x00330017, 0x00330000 },
    { 0x00B2007A, 0x00B2007C, 0x00B2007D, 0x00B7005C, 0x00B7005D, 0x00B2007E, 0x00B7002B, 0x00B70001, 0x00B70006, 0x00B70017, 0x00B70000 },
    { 0x00E8007A, 0x00E8007C, 0x00E8007D, 0x00ED005C, 0x00ED005D, 0x00E8007E, 0x00ED002B, 0x00ED0001, 0x00ED0006, 0x00ED0017, 0x00ED0000 },
    { 0x00E1007A, 0x00E1007C, 0x00E1007D, 0x00E6005C, 0x00E6005D, 0x00E1007E, 0x00E6002B, 0x00E60001, 0x00E60006, 0x00E60017, 0x00E60000 },
    { 0x0012007A, 0x0012007C, 0x0012007D, 0x0017005C, 0x0017005D, 0x0012007E, 0x0017002B, 0x00170001, 0x00170006, 0x00170017, 0x00170000 },
    { 0x00DB007A, 0x00DB007C, 0x00DB007D, 0x00E0005C, 0x00E0005D, 0x00DB007E, 0x00E0002B, 0x00E00001, 0x00E00006, 0x00E00017, 0x00E00000 },
    { 0x0028007A, 0x0028007C, 0x0028007D, 0x002D005C, 0x002D005D, 0x0028007E, 0x002D002B, 0x002D0001, 0x002D0006, 0x002D0017, 0x002D0000 },
    { 0x00C4007A, 0x00C4007C, 0x00C4007D, 0x00C9005C, 0x00C9005D, 0x00C4007E, 0x00C9002B, 0x00C90001, 0x00C90006, 0x00C90017, 0x00C90000 },
    { 0x009C007A, 0x009C007C, 0x009C007D, 0x00B0005C, 0x00B0005D, 0x009C007E, 0x00B0002B, 0x00B00001, 0x00B00006, 0x00B00017, 0x00B00000 },
    { 0x009C007A, 0x009C007C, 0x009C007D, 0x00B0005C, 0x00B0005D, 0x009C007E, 0x00B0002B, 0x00B00001, 0x00B00006, 0x00B00017, 0x00B00000 },
    { 0x009C007A, 0x009C007C, 0x009C007D, 0x00B0005C, 0x00B0005D, 0x009C007E, 0x00B0002B, 0x00B00001, 0x00B00006, 0x00B00017, 0x00B00000 },
    { 0x009C007A, 0x009C007C, 0x009C007D, 0x00B0005C, 0x00B0005D, 0x009C007E, 0x00B0002B, 0x00B00001, 0x00B00006, 0x00B00017, 0x00B00000 },
};

s32 lbl_1_data_264[0x1D] = {
    0x00600009, 0x00600000, 0x00600001, 0x00600002,
    0x00600003, 0x00600004, 0x00600005, 0x00600006,
    0x00600007, 0x00600008, 0x0060000A, 0x0060000B,
    0x0060000C, 0x0060000D, 0x0060000E, 0x0060000F,
    0x00600010, 0x00600011, 0x00600013, 0x00600015,
    0x00600016, 0x00600017, 0x00600019, 0x0060001A,
    0x0060001B, 0x0060001C, 0x0060001D, 0x0060001E,
    0x0060001F
};
s32 lbl_1_data_2D8[3] = { 0x00600012, 0x00600014, 0x00600018 };
f32 lbl_1_data_2E4[44] = {
    0.0f, 190.0f, -44.0f, 90.0f, 7.0f, 3900.0f,
    0.0f, 0.0f, -44.0f, 90.0f, 60.0f, 6700.0f,
    0.0f, 0.0f, -44.0f, 90.0f, 60.0f, 3000.0f,
    177.0f, 0.0f, 177.0f, 0.0f, 177.0f, 0.0f,
    177.0f, 0.0f, 177.0f, 0.0f, 177.0f, 0.0f,
    177.0f, 0.0f, 177.0f, 0.0f, 177.0f, 0.0f,
    177.0f, 0.0f, 177.0f, 0.0f, 177.0f, 0.0f,
    177.0f, 0.0f
};
s32 lbl_1_data_394[13] = {
    0x000001F9, 0x000001E5, 0x0000025D, 0x000002AD,
    0x00000285, 0x000001BD, 0x00000299, 0x000001D1,
    0x00000271, 0x00000235, 0x00000249, 0x00000221,
    0x0000020D
};
s32 lbl_1_data_3C8[13] = {
    0x000001FD, 0x000001E9, 0x00000261, 0x000002B1,
    0x00000289, 0x000001C1, 0x0000029D, 0x000001D5,
    0x00000275, 0x00000239, 0x0000024D, 0x00000225,
    0x00000211
};

char lbl_1_data_418[0xC] = "m538_tsumu";

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
OMOBJ *lbl_1_bss_C;
OMOBJMAN *lbl_1_bss_10;

int _prolog(void)
{
    M538VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    M538VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    OMOBJ *obj;
    M538Work *work;
    s32 i;

    lbl_1_bss_10 = omInitObjMan(10, 0x2000);
    omGameSysInit(lbl_1_bss_10);
    obj = omAddObjEx(lbl_1_bss_10, 0x65, 0, 0, -1, fn_1_1198);
    lbl_1_bss_C = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x1920, 0x10000000);
    work = obj->data;
    work->started = 0;
    fn_1_1488(work);
    fn_1_13D8(work);
    fn_1_1574(work);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_10, 0x64, 1, 11, 0, fn_1_D1C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x104, 0x10000000);
        obj->work[0] = i;
        work->players[i] = obj->data;
    }
    fn_1_137C(work);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1FC(s16 mode, s16 frameNo)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    fn_1_1958(work);
    work->started = 0;
    work->step = 0;
    work->subStep = 0;
    work->rankCnt = 0;
    work->endFlag = 0;
    MgSeqModeNext();
}

void fn_1_264(s16 mode, s16 frameNo)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    switch (work->step) {
        case 0:
            MgSeqModeChangeOff();
            work->stepTimer = 0;
            work->step++;
        case 1:
            work->stepTimer++;
            if (work->stepTimer == 60) {
                work->stepTimer = 0;
                work->step++;
            }
            break;
        case 2:
            HuAudFXPlay(0x7DD);
            work->intro.state = 0;
            work->step++;
        case 3:
            work->stepTimer++;
            fn_1_765C(&work->intro);
            if (work->stepTimer == 180) {
                work->stepTimer = 0;
                work->step++;
            }
            break;
        case 4:
            work->marker[0].func = fn_1_61F8;
            work->marker[0].state = 0;
            work->marker[1].func = fn_1_61F8;
            work->marker[1].state = 0;
            work->marker[2].func = fn_1_61F8;
            work->marker[2].state = 0;
            work->tick.state = 0;
            work->tick.func = fn_1_A424;
            work->cam.state = 0;
            HuAudFXPlay(0x7DE);
            lbl_1_bss_4 = HuAudFXPlay(0x7DF);
            lbl_1_bss_0 = HuAudFXPlay(0x7E1);
            work->step++;
        case 5:
            fn_1_765C(&work->intro);
            if (fn_1_788C(&work->cam) != 0) {
                Hu3DModelAttrSet(work->mdl[13], 1);
                Hu3DModelAttrSet(work->mdl[14], 1);
                Hu3DModelAttrSet(work->mdl[15], 1);
                work->cam.state = 0;
                work->step++;
            }
            break;
        case 6:
            fn_1_765C(&work->intro);
            lbl_1_bss_8 = HuAudBGMPlay(0x37);
            work->stepTimer = 0;
            work->step = 0;
            MgSeqModeNext();
            break;
    }
    fn_1_6918(&work->marker[0]);
    if (work->tick.func != 0 && work->tick.func(&work->tick) != 0) {
        work->tick.func = NULL;
    }
}

void fn_1_4A4(s16 mode, s16 frameNo)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    fn_1_765C(&work->intro);
    fn_1_6918(&work->marker[0]);
    work->step = 0;
    work->subStep = 0;
}

void fn_1_4F8(s16 mode, s16 frameNo)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    switch (work->subStep) {
        case 1:
            break;
        case 0:
            work->started = 1;
            work->subStep++;
            work->step = 0;
            if (work->tick.func != 0) {
                work->tick.func = NULL;
            }
            work->marker[0].state++;
            work->marker[1].state++;
            work->marker[2].state++;
            break;
    }
    fn_1_7AA0(&work->cam);
    if (work->rankCnt >= 3) {
        MgSeqModeNext();
        work->started = 0;
        work->marker[0].active = 0;
        work->marker[1].active = 0;
        work->marker[2].active = 0;
    } else if (fn_1_6918(&work->marker[0]) != 0) {
        MgSeqModeNext();
        work->started = 0;
        work->marker[0].active = 0;
        work->marker[1].active = 0;
        work->marker[2].active = 0;
    }
    fn_1_A8A0(&work->orbs);
}

void fn_1_614(s16 mode, s16 frameNo)
{
    M538Work *work;
    s32 i;
    M538Player *player;
    s16 rank[4];
    s16 sum;
    s16 cnt;
    s16 slot;
    s32 playerIdx;
    s16 playerRank;

    work = lbl_1_bss_C->data;
    switch (work->step) {
        case 1:
            break;
        case 0:
            sum = 0;
            for (i = 0; i < 4; i++) {
                player = work->players[i];
                sum += player->rank;
            }
            if (sum == 0) {
                for (i = 0; i < 4; i++) {
                    player = work->players[i];
                    rank[i] = 3;
                }
                work->noContest = 1;
            } else {
                cnt = 0;
                sum = 3;
                while (cnt < 4) {
                    slot = cnt;
                    for (i = 0; i < 4; i++) {
                        player = work->players[i];
                        if (player->rank == sum) {
                            rank[i] = slot;
                            cnt++;
                        }
                    }
                    sum--;
                }
                work->noContest = 0;
            }
            for (i = 0; i < 4; i++) {
                player = work->players[i];
                playerRank = rank[i];
                playerIdx = player->idx;
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer[playerIdx].mgCoinBonus = playerRank;
                }
                if (player->alive != 0) {
                    player->func = fn_1_7FAC;
                    player->state = 0;
                }
            }
            work->step++;
            work->subStep = 0;
            work->marker[0].func = fn_1_66A4;
            work->marker[0].state = 0;
            work->marker[1].func = fn_1_66A4;
            work->marker[1].state = 0;
            work->marker[2].func = fn_1_66A4;
            work->marker[2].state = 0;
            HuAudSStreamFadeOut(lbl_1_bss_8, 1000);
            HuAudFXStop(lbl_1_bss_4);
            HuAudFXStop(lbl_1_bss_0);
            HuAudFXPlay(0x7E0);
            break;
    }
    fn_1_6918(&work->marker[0]);
}

void fn_1_848(s16 mode, s16 frameNo)
{
    M538Work *work;
    M538Player *player;
    s32 i;
    s32 cnt;

    work = lbl_1_bss_C->data;
    switch (work->subStep) {
        case 0:
            MgSeqModeChangeOff();
            work->stepTimer = 0;
            work->step = 0;
            work->tick.func = fn_1_A424;
            work->tick.state = 2;
            if (fn_1_6D98(work, fn_1_B0D0, &work->tick.scale) != 0) {
                work->tick.scale.mdl = work->mdl[0x18];
                work->tick.scale.state = 0;
            }
            work->subStep++;
            work->cam.state = 0;
        case 1:
            for (i = 0; i < 4; i++) {
                player = work->players[i];
                if (player->alive != 0) {
                    if (player->func != fn_1_7F04) {
                        break;
                    }
                } else if (player->func != fn_1_4428) {
                    break;
                }
            }
            if (i == 4) {
                Hu3DModelAttrReset(work->mdl[13], 1);
                Hu3DModelAttrReset(work->mdl[14], 1);
                Hu3DModelAttrReset(work->mdl[15], 1);
                Hu3DModelAttrReset(work->mdl[0x18 + 4], 1);
                work->intro.state = 0;
                work->subStep++;
            }
            break;
        case 2:
            work->stepTimer++;
            fn_1_77A4(&work->intro);
            fn_1_7CB0(&work->cam);
            if (work->stepTimer == 120) {
                work->stepTimer = 0;
                work->subStep++;
            }
            break;
        case 3:
            fn_1_A368(work);
            fn_1_77A4(&work->intro);
            if (fn_1_7CB0(&work->cam) != 0) {
                work->subStep++;
            }
            break;
        case 4:
            fn_1_A368(work);
            fn_1_77A4(&work->intro);
            for (i = 0; i < 4; i++) {
                player = work->players[i];
                if (player->alive == 0) {
                    player->func = fn_1_8554;
                    player->state = 0;
                    player->unk102 = player->rank * 20 + 30;
                }
            }
            Hu3DModelAttrReset(work->mdl[13], 0x40000002);
            Hu3DModelAttrReset(work->mdl[14], 0x40000002);
            Hu3DModelAttrReset(work->mdl[16], 0x40000002);
            Hu3DMotionSpeedSet(work->mdl[13], 0.5f);
            Hu3DMotionSpeedSet(work->mdl[14], 0.5f);
            Hu3DMotionSpeedSet(work->mdl[16], 0.5f);
            work->subStep++;
        case 5:
            fn_1_A368(work);
            fn_1_77A4(&work->intro);
            cnt = 0;
            for (i = 0; i < 4; i++) {
                if (work->players[i]->func == NULL) {
                    cnt++;
                }
            }
            if (cnt >= 3) {
                work->step = 0;
                work->subStep = 0;
                MgSeqModeNext();
            }
            break;
    }
    fn_1_6918(&work->marker[0]);
    if (work->tick.func != 0 && work->tick.func(&work->tick) != 0) {
        work->tick.func = NULL;
    }
}

void fn_1_BB4(s16 mode, s16 frameNo)
{
    M538Work *work;
    M538Player *player;
    s32 i;

    work = lbl_1_bss_C->data;
    switch (work->step) {
        case 0:
            work->endFlag = 1;
            for (i = 0; i < 4; i++) {
                player = work->players[i];
                if (player->alive != 0) {
                    player->state++;
                }
                CharModelVoicePanSet(player->charNo, 0x40);
                CharModelVoiceVolSet(player->charNo, 0x73);
            }
            if (work->noContest != 0) {
                HuAudJinglePlay(0x7B);
                CharLoseVoicePlay(work->players[0]->charNo, work->players[1]->charNo, work->players[2]->charNo, work->players[3]->charNo);
            } else {
                HuAudJinglePlay(0x79);
            }
            work->step++;
        case 1:
            fn_1_A368(work);
            return;
    }
}

void fn_1_CC0(s16 mode, s16 frameNo)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    fn_1_A368(work);
}

void fn_1_CFC(s16 mode, s16 frameNo)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
}

void fn_1_D1C(OMOBJ *obj)
{
    M538Player *player;
    M538Work *work;
    s32 i;

    player = obj->data;
    work = lbl_1_bss_C->data;
    player->idx = obj->work[0];
    player->charNo = GwPlayerConf[player->idx].charNo;
    player->grp = GwPlayerConf[player->idx].grp;
    player->padNo = GwPlayerConf[player->idx].padNo;
    player->type = GwPlayerConf[player->idx].type;
    player->dif = GwPlayerConf[player->idx].dif;
    player->obj = obj;
    work->players[player->idx] = player;
    player->push.x = 0.0f;
    player->push.y = 0.0f;
    player->push.z = 0.0f;
    fn_1_4534(player);
    player->func = fn_1_2CB8;
    player->state = 0;
    player->swing = 0;
    player->falling = 0;
    player->alive = 1;
    player->turnSpeed = 30.0f;
    obj->mdlId[0] = CharModelCreate(player->charNo, 8);
    player->mdl = obj->mdlId[0];
    player->blink.func = NULL;
    player->blink.mdl = player->mdl;
    player->blink.timer = 0;
    player->rank = 3;
    for (i = 0; i < 11; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_28[player->charNo][i]);
    }
    CharMotionSet(player->charNo, obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DModelLayerSet(obj->mdlId[0], 2);
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharEffectLayerSet(4);
    CharMotionDataClose(player->charNo);
    fn_1_6AE4(player);
    player->poolHit = &work->pool[0];
    player->poolFall = &work->pool[1];
    player->ai.state = 0;
    player->ai.flag = 0;
    player->ai.target = NULL;
    CharMotionVoiceOnSet(player->charNo, 0x2B, 0);
    CharMotionVoiceOnSet(player->charNo, 0x5C, 0);
    CharMotionVoiceOnSet(player->charNo, 0x5D, 0);
    obj->objFunc = fn_1_FD0;
}

void fn_1_FD0(OMOBJ *obj)
{
    M538Work *work;
    M538Player *player;
    f32 radius;
    f32 pan;
    f32 vol;

    work = lbl_1_bss_C->data;
    player = obj->data;
    radius = work->marker[1].radius;
    if (work->endFlag == 0) {
        pan = 64.0f + 32.0f * (player->pos.x / radius);
        vol = 115.5f + 11.5f * (player->pos.z / radius);
        player->pan = pan;
        player->vol = vol;
        if (player->pan < 0x20) {
            player->pan = 0x20;
        }
        if (player->pan > 0x60) {
            player->pan = 0x60;
        }
        if (player->vol < 0x68) {
            player->vol = 0x68;
        }
        if (player->vol > 0x7F) {
            player->vol = 0x7F;
        }
        CharModelVoicePanSet(player->charNo, player->pan);
        CharModelVoiceVolSet(player->charNo, player->vol);
    }
    fn_1_4534(player);
    if (player->func != 0 && player->func(player) != 0) {
        player->func = NULL;
    }
    if (player->blink.func != 0 && player->blink.func(&player->blink) != 0) {
        player->blink.func = NULL;
    }
}

void fn_1_1194(void)
{
}

void fn_1_1198(OMOBJ *obj)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    fn_1_56A4(work);
    fn_1_5FC4(&work->marker[0], 0);
    fn_1_5FC4(&work->marker[1], 1);
    fn_1_5FC4(&work->marker[2], 2);
    fn_1_1650(&work->cam);
    fn_1_72CC(&work->intro);
    work->cam.pos.x = lbl_1_data_2E4[0];
    work->cam.pos.y = lbl_1_data_2E4[1];
    work->cam.pos.z = lbl_1_data_2E4[2];
    work->cam.rotX = lbl_1_data_2E4[3];
    work->cam.rotY = lbl_1_data_2E4[4];
    work->cam.dist = lbl_1_data_2E4[5];
    fn_1_6CD4(work);
    fn_1_8A00(work);
    fn_1_8B6C(work);
    fn_1_93C4(work);
    fn_1_87E4(&work->pool[0], work->fx0, 16);
    fn_1_87E4(&work->pool[1], work->fx1, 16);
    fn_1_87E4(&work->pool[2], work->fx2, 64);
    work->fxCnt = 0;
    work->tick.state = 0;
    work->tick.func = NULL;
    fn_1_A6F8(work);
    obj->objFunc = fn_1_12F0;
}

void fn_1_12F0(OMOBJ *obj)
{
    M538Work *work;

    work = lbl_1_bss_C->data;
    fn_1_16BC(&work->cam);
    fn_1_4C38(work);
    fn_1_4F74(work);
    if (work->marker[1].active != 0) {
        fn_1_4968(work);
    }
    fn_1_4714(work);
    fn_1_6E50(work);
    fn_1_8920(&work->pool[0]);
    fn_1_8920(&work->pool[1]);
    fn_1_8920(&work->pool[2]);
}

void fn_1_1378(void)
{
}

void fn_1_137C(M538Work *work)
{
    s32 i;

    for (i = 0; i < 0x1D; i++) {
        work->mdl[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        work->mot[i] = -1;
    }
}

void fn_1_13D8(M538Work *work)
{
    s16 light;

    light = Hu3DGLightCreate(0.0f, 4800.0f, 3600.0f, 0.0f, -1.0f, -1.0f, 0x7F, 0x7F, 0x7F);
    Hu3DGLightInfinitytSet(light);
    work->light = light;
    Hu3DGLightColorSet(work->light, 0x7F, 0x7F, 0x7F, 0);
}

const u16 lbl_1_rodata_10[4] = { 1, 2, 4, 8 };

void fn_1_1488(M538Work *work)
{
    Hu3DCameraCreate(lbl_1_rodata_10[0]);
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[0], 15.0f, 20.0f, 20000.0f, 1.2f);
    Hu3DCameraPosSet(lbl_1_rodata_10[0], 0.0f, 300.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 150.0f, 0.0f);
}

void fn_1_1574(M538Work *work)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec pos = { 0.0f, 4800.0f, 751.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };

    Hu3DShadowCreate(15.0f, 20.0f, 20000.0f);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowSizeSet(0x80);
    Hu3DShadowColSet(0xF, 0xF, 0xF);
}

void fn_1_1650(M538Cam *cam)
{
    cam->rotX = 0.0f;
    cam->rotY = 0.0f;
    cam->dist = 1000.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->state = 0;
}

void fn_1_16BC(M538Cam *cam)
{
    f32 x;
    f32 y;
    f32 z;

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
    x = cam->pos.x + cam->dist * cos(M_PI * cam->rotY / 180.0) * cos(M_PI * cam->rotX / 180.0);
    y = cam->pos.y + cam->dist * sin(M_PI * cam->rotY / 180.0);
    z = cam->pos.z + cam->dist * cos(M_PI * cam->rotY / 180.0) * sin(M_PI * cam->rotX / 180.0);
    Hu3DCameraPosSet(lbl_1_rodata_10[0], x, y, z, 0.0f, 1.0f, 0.0f, cam->pos.x, cam->pos.y, cam->pos.z);
}

void fn_1_1958(M538Work *work)
{
    M538Player *player;
    s32 i;
    s32 col;
    s32 row;
    f32 deg;
    f32 nx;
    f32 nz;

    for (i = 0; i < 4; i++) {
        player = work->players[i];
        col = i % 2;
        row = i / 2;
        player->pos.x = 300.0f * col - 150.0f;
        player->pos.y = 0.0f;
        player->pos.z = 300.0f * row - 150.0f;
        nz = -player->pos.z;
        nx = -player->pos.x;
        deg = 180.0f * M538Angle(nx, nz) / M_PI;
        player->tgtAng = deg;
        player->rot.x = 0.0f;
        player->rot.y = deg;
        player->rot.z = 0.0f;
        omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
        omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    }
}

s32 fn_1_1B94(M538Player *player)
{
    f32 x;
    f32 y;
    f32 ay;
    f32 ax;
    f32 sum;
    s32 ret;
    M538Work *work;

    ret = 0;
    work = lbl_1_bss_C->data;
    if (work->started == 0) {
        return 0;
    }
    x = HuPadStkX[player->padNo];
    y = -HuPadStkY[player->padNo];
    if (y < 0.0f) {
        ay = -y;
    } else {
        ay = y;
    }
    if (x < 0.0f) {
        ax = -x;
    } else {
        ax = x;
    }
    sum = ax + ay;
    if (sum > 32.0f) {
        player->tgtAng = 180.0f * M538Angle(x, y) / M_PI;
        ret = 1;
    }
    return ret;
}

// NONMATCHING: float register allocation (angle temporaries)
s32 fn_1_1DC8(M538Player *player)
{
    s32 ret = 0;
    s16 tblA[4] = { 0x50, 0x5A, 0x5F, 0 };
    s16 tblB[4] = { 0x14, 0x32, 0x3C, 0x50 };
    s16 tblC[4] = { 0x3C, 0x28, 0x0A, 0 };
    s16 tblD[4] = { 0, 0, 0x1E, 0x32 };
    M538Work *work;
    M538Ai *ai;
    M538Player *near;
    f32 dist2;
    f32 nearDist;
    f32 limit;
    f32 d;
    f32 dx;
    f32 dz;
    s32 i;
    s32 cnt;
    s32 pick;
    s32 n;

    work = lbl_1_bss_C->data;
    if (work->started == 0) {
        return 0;
    }
    ai = &player->ai;
    switch (ai->state) {
        case 0:
            ai->target = 0;
            ai->flag = 0;
            ai->state++;
        case 1:
            dist2 = player->pos.x * player->pos.x + player->pos.z * player->pos.z;
            limit = (work->radius - 200.0f) * (work->radius - 200.0f);
            if (dist2 > limit && (s32)frandmod(100) < tblA[player->dif]) {
                player->tgtAng = 180.0f * M538Angle(-player->pos.x, -player->pos.z) / M_PI + 20.0f * ((f32)(s32)frandmod(10001) / 10000.0f - 0.5f);
                ai->timer = 0;
                ai->time = frandmod(10) + 10;
                ai->state = 2;
                ret = 1;
            } else {
                nearDist = 2250000.0f;
                near = 0;
                for (i = 0; i < 4; i++) {
                    if (i != player->idx && work->players[i]->alive != 0 && work->players[i]->falling == 0) {
                        dx = player->pos.x - work->players[i]->pos.x;
                        dz = player->pos.z - work->players[i]->pos.z;
                        d = dx * dx + dz * dz;
                        if (d < nearDist) {
                            nearDist = d;
                            near = work->players[i];
                        }
                    }
                }
                if (nearDist < 160000.0f && near != 0) {
                    if ((s32)frandmod(100) < tblB[player->dif]) {
                        ai->flag = 1;
                        ai->target = near;
                        player->tgtAng = 180.0f * M538Angle(near->pos.x - player->pos.x, near->pos.z - player->pos.z) / M_PI;
                        ai->timer = 0;
                        ai->time = frandmod(10) + 10;
                        ai->state = 3;
                        ret = 1;
                    } else {
                        ai->target = near;
                        player->tgtAng = 180.0f * M538Angle(player->pos.x - near->pos.x, player->pos.z - near->pos.z) / M_PI
                            + 180.0f * M538Angle(-player->pos.x, -player->pos.z) / M_PI;
                        ai->timer = 0;
                        ai->time = frandmod(10) + 10;
                        ai->state = 2;
                        ret = 1;
                    }
                } else if ((s32)frandmod(100) < tblD[player->dif]) {
                    if (dist2 > 40000.0f) {
                        player->tgtAng = 180.0f * M538Angle(-player->pos.x, -player->pos.z) / M_PI + 20.0f * ((f32)(s32)frandmod(10001) / 10000.0f - 0.5f);
                        ai->timer = 0;
                        ai->time = frandmod(10) + 10;
                        ai->state = 5;
                        ret = 1;
                    } else if (near != 0) {
                        ai->flag = 1;
                        ai->target = near;
                        ai->timer = 0;
                        ai->time = frandmod(3) + 3;
                        ai->state = 3;
                    } else {
                        ai->timer = 0;
                        ai->time = frandmod(3) + 3;
                        ai->state = 4;
                    }
                } else if ((s32)frandmod(100) < tblC[player->dif]) {
                    ai->timer = 0;
                    ai->time = frandmod(10) + 10;
                    ai->state = 4;
                } else {
                    cnt = 0;
                    for (i = 0; i < 4; i++) {
                        if (i != player->idx && work->players[i]->alive != 0) {
                            cnt++;
                        }
                    }
                    if (cnt > 1) {
                        pick = frandmod(cnt);
                    } else {
                        pick = 0;
                    }
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        if (i != player->idx && work->players[i]->alive != 0) {
                            if (pick == n) {
                                near = work->players[i];
                                break;
                            }
                            n++;
                        }
                    }
                    ai->flag = 1;
                    ai->target = near;
                    player->tgtAng = 180.0f * M538Angle(near->pos.x - player->pos.x, near->pos.z - player->pos.z) / M_PI;
                    ai->timer = 0;
                    ai->time = frandmod(10) + 10;
                    ai->state = 3;
                    ret = 1;
                }
            }
            break;
        case 2:
            ai->timer++;
            if (ai->timer == ai->time) {
                ai->state = 0;
            }
            ret = 1;
            break;
        case 3:
            ai->timer++;
            if (ai->timer == ai->time || ai->flag == 0) {
                ai->state = 0;
            }
            ret = 1;
            break;
        case 4:
            ai->timer++;
            if (ai->timer == ai->time) {
                ai->state = 0;
            }
            break;
        case 5:
            dist2 = player->pos.x * player->pos.x + player->pos.z * player->pos.z;
            ai->timer++;
            if (ai->timer == ai->time || dist2 < 40000.0f) {
                ai->state = 0;
            }
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_2988(M538Player *player)
{
    s32 ret;
    M538Work *work;

    ret = 0;
    work = lbl_1_bss_C->data;
    if (work->started == 0) {
        return 0;
    }
    if ((HuPadBtnDown[player->padNo] & 0x100) != 0) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_29F8(M538Player *player)
{
    s32 ret = 0;
    M538Work *work;
    M538Ai *ai;
    f32 tblE[4] = { 26244.0f, 24964.0f, 23716.0f, 22500.0f };
    s32 tblF[4] = { 50, 70, 90, 100 };
    f32 dx;
    f32 dz;
    f32 dist;
    f32 diff;

    work = lbl_1_bss_C->data;
    if (work->started == 0) {
        return 0;
    }
    ai = &player->ai;
    if (ai->flag != 0 && ai->target != 0) {
        dx = ai->target->pos.x - player->pos.x;
        dz = ai->target->pos.z - player->pos.z;
        dist = dx * dx + dz * dz;
        if (dist < tblE[player->dif]) {
            diff = 180.0f * M538Angle(dx, dz) / M_PI - player->tgtAng;
            while (diff > 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            if (fabsf(diff) < 90.0f && (s32)frandmod(100) < tblF[player->dif]) {
                ai->flag = 0;
                ret = 1;
            }
        }
    }
    return ret;
}

s32 fn_1_2CB8(M538Player *player)
{
    s32 res;

    switch (player->state) {
        case 0:
            player->falling = 0;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            player->state++;
        case 1:
            if (player->type != 0) {
                res = fn_1_29F8(player);
            } else {
                res = fn_1_2988(player);
            }
            if (res != 0) {
                player->func = fn_1_39DC;
                player->state = 0;
            } else {
                if (player->type != 0) {
                    res = fn_1_1DC8(player);
                } else {
                    res = fn_1_1B94(player);
                }
                if (res != 0) {
                    player->func = fn_1_32C4;
                    player->state = 0;
                }
            }
            break;
    }
    return 0;
}

s32 fn_1_32C4(M538Player *player)
{
    s32 res;
    M538Fx *fx;
    f32 time;

    switch (player->state) {
        case 0:
            player->falling = 0;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[1], 0.0f, 5.0f, 0x40000001);
            player->state++;
        case 1:
            if (player->type != 0) {
                res = fn_1_29F8(player);
            } else {
                res = fn_1_2988(player);
            }
            if (res != 0) {
                player->func = fn_1_39DC;
                player->state = 0;
            } else {
                if (player->type != 0) {
                    res = fn_1_1DC8(player);
                } else {
                    res = fn_1_1B94(player);
                }
                if (res != 0) {
                    player->vel.x = player->vel.x + 7.5 * sin(M_PI * player->tgtAng / 180.0);
                    player->vel.z = player->vel.z + 7.5 * cos(M_PI * player->tgtAng / 180.0);
                    time = Hu3DMotionTimeGet(player->mdl);
                    if (time == 15.0f || time == 30.0f) {
                        fx = fn_1_8858(player->poolHit, fn_1_8CD8);
                        if (fx != 0) {
                            fx->pos = player->pos;
                            fx->state = 0;
                        }
                    }
                } else {
                    player->func = fn_1_2CB8;
                    player->state = 0;
                }
            }
            break;
    }
    return 0;
}

s32 fn_1_39DC(M538Player *player)
{
    switch (player->state) {
        case 0:
            player->falling = 0;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[2], 0.0f, 5.0f, 0);
            HuAudFXPlayVolPan(0x7E2, player->vol, player->pan);
            player->swingTimer = 0;
            player->state++;
        case 1:
            if (player->obj->mtnId[2] == Hu3DMotionIDGet(player->mdl)) {
                CharMotionSpeedSet(player->charNo, 1.2f);
                player->state++;
            }
            break;
        case 2:
            player->swingTimer++;
            if (player->swingTimer >= 9 && player->swing <= 5) {
                player->swing++;
            }
            if (Hu3DMotionEndCheck(player->mdl) != 0) {
                player->func = fn_1_2CB8;
                player->state = 0;
                player->swing = 0;
            }
            break;
    }
    return 0;
}

s32 fn_1_3B2C(M538Player *player)
{
    M538Fx *fx;

    switch (player->state) {
        case 0:
            player->ai.state = 0;
            player->swing = 0;
            player->falling = 1;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[3], 0.0f, 5.0f, 0);
            fx = fn_1_8858(player->poolFall, fn_1_8F58);
            if (fx != 0) {
                fx->pos = player->pos;
                fx->state = 0;
            }
            HuAudFXPlayVolPan(0x7E3, player->vol, player->pan);
            HuAudFXPlayVolPan(lbl_1_data_3C8[player->charNo], player->vol, player->pan);
            player->state++;
        case 1:
            player->vel.x = player->push.x;
            player->vel.z = player->push.z;
            if (player->obj->mtnId[3] == Hu3DMotionIDGet(player->mdl)) {
                CharMotionSpeedSet(player->charNo, 2.0f);
                player->state++;
            }
            break;
        case 2:
            player->vel.x = player->push.x;
            player->vel.z = player->push.z;
            if (Hu3DMotionEndCheck(player->mdl) != 0) {
                player->func = fn_1_3E7C;
                player->state = 0;
            }
            break;
    }
    return 0;
}

s32 fn_1_3CD4(M538Player *player)
{
    M538Fx *fx;

    switch (player->state) {
        case 0:
            player->ai.state = 0;
            player->swing = 0;
            player->falling = 1;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[4], 0.0f, 5.0f, 0);
            fx = fn_1_8858(player->poolFall, fn_1_8F58);
            if (fx != 0) {
                fx->pos = player->pos;
                fx->state = 0;
            }
            HuAudFXPlayVolPan(0x7E3, player->vol, player->pan);
            HuAudFXPlayVolPan(lbl_1_data_3C8[player->charNo], player->vol, player->pan);
            player->state++;
        case 1:
            player->vel.x = player->push.x;
            player->vel.z = player->push.z;
            if (player->obj->mtnId[4] == Hu3DMotionIDGet(player->mdl)) {
                CharMotionSpeedSet(player->charNo, 2.0f);
                player->state++;
            }
            break;
        case 2:
            player->vel.x = player->push.x;
            player->vel.z = player->push.z;
            if (Hu3DMotionEndCheck(player->mdl) != 0) {
                player->func = fn_1_3E7C;
                player->state = 0;
            }
            break;
    }
    return 0;
}

s32 fn_1_3E7C(M538Player *player)
{
    M538Fx *fx;

    switch (player->state) {
        case 0:
            player->ai.state = 0;
            CharMotionSet(player->charNo, player->obj->mtnId[5]);
            fx = fn_1_8858(player->poolHit, fn_1_8CD8);
            if (fx != 0) {
                fx->pos = player->pos;
                fx->state = 0;
            }
            player->state++;
        case 1:
            if (Hu3DMotionEndCheck(player->mdl) != 0) {
                player->blink.func = fn_1_44AC;
                player->func = fn_1_32C4;
                player->state = 0;
            }
            break;
    }
    return 0;
}

// NONMATCHING: float register allocation around the inlined angle helper / sqrtf
s32 fn_1_3F60(M538Player *player)
{
    M538Work *work;
    f32 x;
    f32 z;
    f32 d2;
    f32 rad;
    f32 sx;
    f32 cz;

    work = lbl_1_bss_C->data;
    switch (player->state) {
        case 0:
            fn_1_6C24(player);
            CharMotionShiftSet(player->charNo, player->obj->mtnId[6], 0.0f, 5.0f, 0x40000001);
            z = player->pos.z;
            x = player->pos.x;
            player->spinAng = 180.0f * M538Angle(x, z) / M_PI;
            d2 = player->pos.x * player->pos.x + player->pos.z * player->pos.z;
            rad = sqrtf(d2);
            player->spinRad = rad;
            player->rot.y = player->tgtAng;
            if (fn_1_6D98(work, fn_1_6F24, &player->fall) != 0) {
                player->fall.pos = player->hookPos;
                player->fall.rot = player->hookRot;
                player->fall.mdl = player->itemMdl;
                player->fall.state = 0;
            }
            player->unk100 = 0;
            omVibrate(player->idx, 30, 12, 0);
            player->sndHandle = HuAudFXPlay(lbl_1_data_394[player->charNo]);
            player->state++;
        case 1:
            HuAudFXPanning(player->sndHandle, player->pan);
            HuAudFXVolSet(player->sndHandle, player->vol);
            player->spinAng -= 6.3f;
            player->vel.y = 2.0f;
            player->spinRad += 4.3f;
            sx = player->spinRad * sin(M_PI * player->spinAng / 180.0);
            cz = player->spinRad * cos(M_PI * player->spinAng / 180.0);
            player->pos.x = sx;
            player->pos.z = cz;
            player->tgtAng += 1.0f;
            while (player->tgtAng > 180.0f) {
                player->tgtAng -= 360.0f;
            }
            player->rot.y += 3.0f;
            while (player->rot.y > 180.0f) {
                player->rot.y -= 360.0f;
            }
            player->unk100++;
            if (player->unk100 == 180) {
                player->func = fn_1_4428;
                player->state = 0;
            }
            break;
    }
    return 0;
}

s32 fn_1_4428(M538Player *player)
{
    switch (player->state) {
        case 1:
            break;
        case 0:
            CharMotionSet(player->charNo, player->obj->mtnId[10]);
            CharModelAttrSet(player->charNo, 1);
            CharModelAttrSet(player->charNo, 0x40000002);
            player->state++;
            break;
    }
    return 0;
}

s32 fn_1_44AC(M538Blink *blink)
{
    s32 ret;

    ret = 0;
    blink->timer++;
    if (blink->timer == 60) {
        blink->timer = 0;
        ret = 1;
    }
    if ((blink->timer & 1) != 0) {
        Hu3DModelAttrSet(blink->mdl, 1);
    } else {
        Hu3DModelAttrReset(blink->mdl, 1);
    }
    return ret;
}

void fn_1_4534(M538Player *player)
{
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->push.x = player->push.x * 0.9f;
    player->push.y = player->push.y * 0.9f;
    player->push.z = player->push.z * 0.9f;
    if (fabsf(player->push.x) < 0.01f) {
        player->push.x = 0.0f;
    }
    if (fabsf(player->push.y) < 0.01f) {
        player->push.y = 0.0f;
    }
    if (fabsf(player->push.z) < 0.01f) {
        player->push.z = 0.0f;
    }
}

void fn_1_4714(M538Work *work)
{
    M538Player *player;
    s32 i;
    f32 target;

    for (i = 0; i < 4; i++) {
        player = work->players[i];
        player->pos.x += player->vel.x;
        player->pos.y += player->vel.y;
        player->pos.z += player->vel.z;
        target = player->tgtAng;
        if (fabsf(player->rot.y - player->tgtAng) > 180.0f) {
            if (player->rot.y < player->tgtAng) {
                target = player->tgtAng - 360.0f;
            } else if (player->rot.y > player->tgtAng) {
                target = 360.0f + player->tgtAng;
            }
        }
        if (player->rot.y < target) {
            player->rot.y += player->turnSpeed;
            if (player->rot.y > target) {
                player->rot.y = target;
            }
        } else if (player->rot.y > target) {
            player->rot.y -= player->turnSpeed;
            if (player->rot.y < target) {
                player->rot.y = target;
            }
        }
        while (player->rot.y > 180.0f) {
            player->rot.y -= 360.0f;
        }
        while (player->rot.y < -180.0f) {
            player->rot.y += 360.0f;
        }
        Hu3DModelPosSetV(player->mdl, &player->pos);
        omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSetV(player->mdl, &player->rot);
        omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    }
}

void fn_1_4968(M538Work *work)
{
    M538Player *player;
    f32 radius;
    f32 d2;
    s32 cnt;
    s32 i;

    radius = work->marker[1].radius;
    work->radius = radius;
    cnt = 0;
    for (i = 0; i < 4; i++) {
        player = work->players[i];
        if (player->func != fn_1_3F60 && player->func != fn_1_4428 && player->alive != 0) {
            d2 = player->pos.x * player->pos.x + player->pos.z * player->pos.z;
            if (d2 > radius * radius) {
                player->vel.x = 0.0f;
                player->vel.y = 0.0f;
                player->vel.z = 0.0f;
                player->push.x *= 0.9f;
                player->push.y *= 0.9f;
                player->push.z *= 0.9f;
                if (fabsf(player->push.x) < 0.01f) {
                    player->push.x = 0.0f;
                }
                if (fabsf(player->push.y) < 0.01f) {
                    player->push.y = 0.0f;
                }
                if (fabsf(player->push.z) < 0.01f) {
                    player->push.z = 0.0f;
                }
                player->func = fn_1_3F60;
                player->state = 0;
                player->alive = 0;
                player->rank = work->rankCnt;
                cnt++;
            }
        }
    }
    work->rankCnt = work->rankCnt + cnt;
}

void fn_1_4C38(M538Work *work)
{
    M538Player *a;
    M538Player *b;
    f32 dx;
    f32 dz;
    f32 deg;
    f32 d2;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        a = work->players[i];
        if (a->func != fn_1_3F60 && a->func != fn_1_4428 && a->alive != 0) {
            for (j = i + 1; j < 4; j++) {
                b = work->players[j];
                if (b->func != fn_1_3F60 && b->func != fn_1_4428 && b->alive != 0) {
                    dx = a->pos.x - b->pos.x;
                    dz = a->pos.z - b->pos.z;
                    d2 = dx * dx + dz * dz;
                    if (d2 < 12100.0f) {
                        deg = 180.0f * M538Angle(dx, dz) / M_PI;
                        a->vel.x = 0.5f * a->vel.x + 3.75 * sin(M_PI * deg / 180.0);
                        a->vel.z = 0.5f * a->vel.z + 3.75 * cos(M_PI * deg / 180.0);
                        b->vel.x = 0.5f * b->vel.x - 3.75 * sin(M_PI * deg / 180.0);
                        b->vel.z = 0.5f * b->vel.z - 3.75 * cos(M_PI * deg / 180.0);
                    }
                }
            }
        }
    }
}

void fn_1_4F74(M538Work *work)
{
    f32 boxX[4] = { -100.0f, -100.0f, 100.0f, 100.0f };
    f32 boxZ[4] = { 0.0f, 150.0f, 150.0f, 0.0f };
    f32 cx[4];
    f32 cz[4];
    M538Player *player;
    M538Player *other;
    f32 push;
    f32 ang;
    f32 diff;
    f32 dx;
    f32 dz;
    f32 sn;
    f32 cs;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        player = work->players[i];
        if (player->swing != 0) {
            ang = (player->rot.y - 60.0f) + 120.0f * (f32)player->swing / 5.0f;
            while (ang > 180.0f) {
                ang -= 360.0f;
            }
            while (ang < -180.0f) {
                ang += 360.0f;
            }
            sn = sin(M_PI * ang / 180.0);
            cs = cos(M_PI * ang / 180.0);
            for (j = 0; j < 4; j++) {
                cx[j] = player->pos.x + (cs * boxX[j] + sn * boxZ[j]);
                cz[j] = player->pos.z + (sn * -boxX[j] + cs * boxZ[j]);
            }
            for (j = 0; j < 4; j++) {
                if (i != j) {
                    other = work->players[j];
                    if (other->falling == 0 && other->blink.func == 0 && fn_1_55C8(other, cx, cz) != 0) {
                        omVibrate(player->idx, 12, 6, 6);
                        omVibrate(other->idx, 12, 12, 0);
                        dx = player->pos.x - other->pos.x;
                        dz = player->pos.z - other->pos.z;
                        push = 180.0 + 180.0f * M538Angle(dx, dz) / M_PI;
                        while (push > 180.0f) {
                            push -= 360.0f;
                        }
                        while (push < -180.0f) {
                            push += 360.0f;
                        }
                        other->push.x = 35.0 * sin(M_PI * push / 180.0);
                        other->push.z = 35.0 * cos(M_PI * push / 180.0);
                        diff = other->rot.y - push;
                        while (diff > 180.0f) {
                            diff -= 360.0f;
                        }
                        while (diff < -180.0f) {
                            diff += 360.0f;
                        }
                        if (fabsf(diff) < 90.0f) {
                            other->tgtAng = push;
                            while (other->tgtAng > 180.0f) {
                                other->tgtAng -= 360.0f;
                            }
                            while (other->tgtAng < -180.0f) {
                                other->tgtAng += 360.0f;
                            }
                            other->func = fn_1_3B2C;
                        } else {
                            other->tgtAng = 180.0f + push;
                            while (other->tgtAng > 180.0f) {
                                other->tgtAng -= 360.0f;
                            }
                            while (other->tgtAng < -180.0f) {
                                other->tgtAng += 360.0f;
                            }
                            other->func = fn_1_3CD4;
                        }
                        other->state = 0;
                    }
                }
            }
        }
    }
}

s32 fn_1_55C8(M538Player *player, f32 *x, f32 *z)
{
    f32 cross;
    s32 i;

    for (i = 0; i < 4; i++) {
        cross = (player->pos.x - x[i]) * (z[(i + 1) % 4] - z[i]) - (player->pos.z - z[i]) * (x[(i + 1) % 4] - x[i]);
        if (cross < 0.0f) {
            return 0;
        }
    }
    return 1;
}

void fn_1_56A4(M538Work *work)
{
    s16 mdl;
    s16 mot;
    s32 i;
    f32 rad;
    f32 px;
    f32 pz;

    if (work->mdl[0xB] < 0) {
        mdl = work->mdl[0xB] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0xB], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0xB]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    if (work->mdl[0xC] < 0) {
        mdl = work->mdl[0xC] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0xC], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0xC]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    if (work->mdl[0xD] < 0) {
        mdl = work->mdl[0xD] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0xD], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0xD]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    if (work->mdl[0xE] < 0) {
        mdl = work->mdl[0xE] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0xE], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0xE]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    if (work->mdl[0xF] < 0) {
        mdl = work->mdl[0xF] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0xF], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0xF]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    if (work->mdl[0x10] < 0) {
        mdl = work->mdl[0x10] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x10], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0x10]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    if (work->mdl[0x18] < 0) {
        mdl = work->mdl[0x18] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x18], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0x18]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    if (work->mdl[0x1C] < 0) {
        mdl = work->mdl[0x1C] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x1C], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0x1C]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 0x18; i++) {
        if (work->mdl[0x11] < 0) {
            mdl = work->mdl[0x11] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x11], 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(work->mdl[0x11]);
        }
        if (work->mot[0] < 0) {
            mot = work->mot[0] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_2D8[0], 0x10000000, HEAP_MODEL));
        } else {
            mot = work->mot[0];
        }
        Hu3DMotionSet(mdl, mot);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 1);
        rad = M_PI * (15.0f * i) / 180.0;
        px = 750.0 * sin(rad);
        pz = 750.0 * cos(rad);
        Hu3DModelPosSet(mdl, px, 0.0f, pz);
        Hu3DModelRotSet(mdl, 0.0f, 15.0f * i, 0.0f);
        Hu3DModelShadowMapSet(mdl);
        Hu3DMotionSpeedSet(mdl, 0.0f);
        Hu3DMotionTimeSet(mdl, (s32)frandmod(16));
        Hu3DModelAttrReset(mdl, 1);
    }
}

void fn_1_5FC4(M538Marker *marker, s16 type)
{
    s16 base[3] = { 1, 4, 7 };
    f32 yOff;
    M538Work *work;
    s16 mdl;
    s32 i;

    if (type == 1) {
        yOff = 50.0f;
    } else {
        yOff = 0.0f;
    }
    work = lbl_1_bss_C->data;
    for (i = 0; i < 3; i++) {
        if (work->mdl[i + base[type]] < 0) {
            mdl = work->mdl[i + base[type]] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[i + base[type]], 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(work->mdl[i + base[type]]);
        }
        marker->mdl[i] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        if (type == 1) {
            Hu3DModelLayerSet(mdl, 7);
        } else {
            Hu3DModelLayerSet(mdl, 6);
        }
        Hu3DModelPosSet(mdl, 0.0f, yOff, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    }
    marker->radius = 750.0f;
    marker->state = 0;
    marker->timer = 0;
    marker->active = 1;
    marker->func = 0;
    marker->type = type;
}

s32 fn_1_61F8(M538Marker *marker)
{
    s32 (*funcs[3])(M538Marker *) = { fn_1_62B4, fn_1_6400, fn_1_6558 };

    switch (marker->state) {
        case 0:
            Hu3DModelAttrReset(marker->mdl[0], 1);
            Hu3DModelAttrReset(marker->mdl[0], 0x40000002);
            marker->state++;
        case 1:
            if (Hu3DMotionEndCheck(marker->mdl[0]) != 0) {
                marker->func = funcs[marker->type];
                marker->state = 0;
            }
            break;
    }
    return 0;
}

s32 fn_1_62B4(M538Marker *marker)
{
    f32 y;
    s32 ret;

    ret = 0;
    switch (marker->state) {
        case 1:
            break;
        case 0:
            Hu3DModelAttrReset(marker->mdl[1], 1);
            Hu3DModelAttrReset(marker->mdl[1], 0x40000002);
            Hu3DModelAttrSet(marker->mdl[1], 0x40000001);
            Hu3DModelAttrSet(marker->mdl[0], 1);
            marker->state++;
            break;
        case 2:
            marker->timer++;
            if (marker->timer == 1800) {
                marker->state++;
                ret = 1;
            }
            y = 630.0f * (f32)marker->timer / 1800.0f;
            Hu3DModelPosSet(marker->mdl[1], 0.0f, y, 0.0f);
            break;
    }
    return ret;
}

s32 fn_1_6400(M538Marker *marker)
{
    f32 scale;
    s32 ret;

    ret = 0;
    switch (marker->state) {
        case 1:
            break;
        case 0:
            Hu3DModelAttrReset(marker->mdl[1], 1);
            Hu3DModelAttrReset(marker->mdl[1], 0x40000002);
            Hu3DModelAttrSet(marker->mdl[1], 0x40000001);
            Hu3DModelAttrSet(marker->mdl[0], 1);
            marker->state++;
            break;
        case 2:
            marker->timer++;
            if (marker->timer == 1800) {
                marker->state++;
                ret = 1;
            }
            scale = 1.0f - (f32)marker->timer / 1800.0f;
            marker->radius = 750.0f * scale;
            Hu3DModelScaleSet(marker->mdl[1], scale, 1.0f, scale);
            break;
    }
    return ret;
}

s32 fn_1_6558(M538Marker *marker)
{
    f32 y;
    s32 ret;

    ret = 0;
    switch (marker->state) {
        case 1:
            break;
        case 0:
            Hu3DModelAttrReset(marker->mdl[1], 1);
            Hu3DModelAttrReset(marker->mdl[1], 0x40000002);
            Hu3DModelAttrSet(marker->mdl[1], 0x40000001);
            Hu3DModelAttrSet(marker->mdl[0], 1);
            marker->state++;
            break;
        case 2:
            marker->timer++;
            if (marker->timer == 1800) {
                marker->state++;
                ret = 1;
            }
            y = 270.0f * (f32)marker->timer / 1800.0f;
            Hu3DModelPosSet(marker->mdl[1], 0.0f, y, 0.0f);
            break;
    }
    return ret;
}

s32 fn_1_66A4(M538Marker *marker)
{
    f32 y;
    f32 scale;

    switch (marker->state) {
        case 0:
            Hu3DModelAttrReset(marker->mdl[1], 0x40000001);
            marker->state++;
        case 1:
            if (Hu3DMotionEndCheck(marker->mdl[1]) != 0) {
                marker->state++;
            }
            break;
        case 2:
            Hu3DModelAttrReset(marker->mdl[2], 1);
            Hu3DModelAttrReset(marker->mdl[2], 0x40000002);
            Hu3DModelAttrSet(marker->mdl[1], 1);
            if (marker->type == 0) {
                y = 630.0f * (f32)marker->timer / 1800.0f;
                Hu3DModelPosSet(marker->mdl[2], 0.0f, y, 0.0f);
            }
            if (marker->type == 1) {
                scale = 1.0f - (f32)marker->timer / 1800.0f;
                Hu3DModelScaleSet(marker->mdl[2], scale, 1.0f, scale);
            }
            if (marker->type == 2) {
                y = 270.0f * (f32)marker->timer / 1800.0f;
                Hu3DModelPosSet(marker->mdl[2], 0.0f, y, 0.0f);
            }
            marker->state++;
        case 3:
            if (Hu3DMotionEndCheck(marker->mdl[2]) != 0) {
                Hu3DModelAttrSet(marker->mdl[2], 1);
                marker->func = 0;
                marker->state = 0;
            }
            break;
    }
    return 0;
}

s32 fn_1_6918(M538Marker *marker)
{
    s32 ret;
    M538Work *work;

    ret = 0;
    work = lbl_1_bss_C->data;
    if (work->marker[0].func != 0) {
        work->marker[0].func(&work->marker[0]);
    }
    if (work->marker[1].func != 0) {
        ret = work->marker[1].func(&work->marker[1]);
    }
    if (work->marker[2].func != 0) {
        work->marker[2].func(&work->marker[2]);
        fn_1_A2A4(work);
    }
    ret &= work->marker[1].active;
    return ret;
}

void fn_1_69C4(M538Unused *unused)
{
    s16 mdl;
    M538Work *work;

    work = lbl_1_bss_C->data;
    if (work->mdl[0] < 0) {
        mdl = work->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0]);
    }
    unused->mdl = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowSet(mdl);
    Hu3DModelAttrReset(mdl, 1);
}

void fn_1_6AE4(M538Player *player)
{
    s16 mdl;
    M538Work *work;

    work = lbl_1_bss_C->data;
    if (work->mdl[0] < 0) {
        mdl = work->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0]);
    }
    player->itemMdl = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowSet(mdl);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelHookSet(player->mdl, CharModelItemHookGet(player->charNo, 8, 0), player->itemMdl);
}

void fn_1_6C24(M538Player *player)
{
    Vec pos;
    Vec rot;
    Mtx mtx;

    Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 8, 0), mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelHookReset(player->mdl);
    player->hookPos = pos;
    player->hookRot = rot;
    Hu3DModelPosSetV(player->itemMdl, &pos);
    Hu3DModelRotSetV(player->itemMdl, &rot);
}

void fn_1_6CD4(M538Work *work)
{
    s32 i;

    for (i = 0; i < 0x1F; i++) {
        work->tasks[i].prev = 0;
        work->tasks[i].next = &work->tasks[i + 1];
        work->tasks[i].func = 0;
        work->tasks[i].data = 0;
    }
    work->tasks[i].prev = 0;
    work->tasks[i].next = 0;
    work->tasks[i].func = 0;
    work->tasks[i].data = 0;
    work->taskHead = 0;
    work->taskFree = &work->tasks[0];
}

M538Task *fn_1_6D98(M538Work *work, s32 (*func)(M538Task *), void *data)
{
    M538Task *task;

    task = work->taskFree;
    if (task != 0) {
        work->taskFree = task->next;
        task->func = func;
        task->data = data;
        task->next = work->taskHead;
        if (task->next != 0) {
            task->next->prev = task;
        }
        work->taskHead = task;
    }
    return task;
}

void fn_1_6DEC(M538Work *work, M538Task *task)
{
    if (task != 0) {
        if (task->prev != 0) {
            task->prev->next = task->next;
        } else {
            work->taskHead = task->next;
        }
        if (task->next != 0) {
            task->next->prev = task->prev;
        }
        task->prev = 0;
        task->next = work->taskFree;
        task->func = 0;
        work->taskFree = task;
    }
}

void fn_1_6E50(M538Work *work)
{
    M538Task *task;
    M538Task *next;

    task = work->taskHead;
    while (task != 0) {
        next = task->next;
        if (task->func != 0 && task->func(task) != 0) {
            fn_1_6DEC(work, task);
        }
        task = next;
    }
}

// NONMATCHING: float register allocation around the inlined angle helper / sqrtf
s32 fn_1_6F24(M538Task *task)
{
    M538Prop *prop;
    s32 ret;
    f32 x;
    f32 z;
    f32 d2;
    f32 rad;

    ret = 0;
    prop = task->data;
    switch (prop->state) {
        case 0:
            z = prop->pos.z;
            x = prop->pos.x;
            prop->ang = 180.0f * M538Angle(x, z) / M_PI;
            d2 = prop->pos.x * prop->pos.x + prop->pos.z * prop->pos.z;
            rad = sqrtf(d2);
            prop->rad = rad;
            prop->timer = 0;
            prop->state++;
        case 1:
            prop->timer++;
            if (prop->timer == 240) {
                Hu3DModelAttrSet(prop->mdl, 1);
                ret = 1;
            }
            prop->ang -= 6.1f;
            prop->rad += 4.1f;
            prop->pos.x = prop->rad * sin(M_PI * prop->ang / 180.0);
            prop->pos.z = prop->rad * cos(M_PI * prop->ang / 180.0);
            prop->rot.y += 4.0f;
            while (prop->rot.y > 180.0f) {
                prop->rot.y -= 360.0f;
            }
            while (prop->rot.y < -180.0f) {
                prop->rot.y += 360.0f;
            }
            Hu3DModelPosSetV(prop->mdl, &prop->pos);
            Hu3DModelRotSetV(prop->mdl, &prop->rot);
            break;
    }
    return ret;
}

void fn_1_72CC(M538Intro *intro)
{
    s16 mdl;
    M538Work *work;

    work = lbl_1_bss_C->data;
    if (work->mdl[0xA] < 0) {
        mdl = work->mdl[0xA] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0xA], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0xA]);
    }
    intro->mdl[0] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 7);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    if (work->mdl[0x13] < 0) {
        mdl = work->mdl[0x13] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x13], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0x13]);
    }
    intro->mdl[1] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    if (work->mdl[0x14] < 0) {
        mdl = work->mdl[0x14] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x14], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0x14]);
    }
    intro->mdl[2] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    if (work->mdl[0x17] < 0) {
        mdl = work->mdl[0x17] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x17], 0x10000000, HEAP_MODEL));
    } else {
        mdl = Hu3DModelLink(work->mdl[0x17]);
    }
    intro->mdl[3] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 7);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    intro->unk18 = 0.0f;
    intro->unk20 = 150.0f;
    intro->unk1C = 0.0f;
    intro->state = 0;
}

void fn_1_765C(M538Intro *intro)
{
    switch (intro->state) {
        case 0:
            intro->timer = 0;
            intro->unk18 = 30.0f;
            Hu3DModelAttrReset(intro->mdl[0], 1);
            Hu3DModelAttrReset(intro->mdl[1], 1);
            Hu3DModelAttrReset(intro->mdl[1], 0x40000002);
            Hu3DModelAttrReset(intro->mdl[3], 1);
            Hu3DModelAttrReset(intro->mdl[3], 0x40000002);
            Hu3DMotionSpeedSet(intro->mdl[3], 0.6f);
            Hu3DModelHookSet(intro->mdl[1], lbl_1_data_418, intro->mdl[0]);
            intro->state++;
        case 1:
            if (Hu3DMotionEndCheck(intro->mdl[1]) != 0) {
                Hu3DModelHookReset(intro->mdl[1]);
                Hu3DModelAttrSet(intro->mdl[0], 1);
                Hu3DModelAttrSet(intro->mdl[1], 1);
                intro->state++;
                return;
            }
            break;
        case 2:
            if (Hu3DMotionEndCheck(intro->mdl[3]) != 0) {
                Hu3DModelAttrSet(intro->mdl[3], 1);
                intro->state++;
            }
            break;
        case 3:
            break;
    }
}

void fn_1_77A4(M538Intro *intro)
{
    switch (intro->state) {
        case 0:
            intro->timer = 0;
            intro->state++;
            intro->unk18 = 30.0f;
            Hu3DModelAttrReset(intro->mdl[0], 1);
            Hu3DModelAttrReset(intro->mdl[2], 1);
            Hu3DModelAttrReset(intro->mdl[2], 0x40000002);
            Hu3DModelHookSet(intro->mdl[2], lbl_1_data_418, intro->mdl[0]);
        case 1:
            if (Hu3DMotionEndCheck(intro->mdl[2]) != 0) {
                Hu3DModelHookReset(intro->mdl[2]);
                Hu3DModelAttrSet(intro->mdl[0], 1);
                Hu3DModelAttrSet(intro->mdl[2], 1);
                intro->state++;
            }
            break;
        case 2:
            break;
    }
}

s32 fn_1_788C(M538Cam *cam)
{
    f32 inv;
    f32 t;
    s32 ret;

    ret = 0;
    switch (cam->state) {
        case 0:
            cam->timer = 0;
            cam->state++;
        case 1:
            cam->timer++;
            if (cam->timer == 180) {
                ret = 1;
            }
            t = sin(M_PI * (90.0f * (f32)cam->timer / 180.0f) / 180.0);
            inv = 1.0f - t;
            cam->rotX = lbl_1_data_2E4[3] * inv + lbl_1_data_2E4[9] * t;
            cam->rotY = lbl_1_data_2E4[4] * inv + lbl_1_data_2E4[10] * t;
            cam->dist = lbl_1_data_2E4[5] * inv + lbl_1_data_2E4[11] * t;
            cam->pos.x = lbl_1_data_2E4[0] * inv + lbl_1_data_2E4[6] * t;
            cam->pos.y = lbl_1_data_2E4[1] * inv + lbl_1_data_2E4[7] * t;
            cam->pos.z = lbl_1_data_2E4[2] * inv + lbl_1_data_2E4[8] * t;
            break;
    }
    return ret;
}

s32 fn_1_7AA0(M538Cam *cam)
{
    f32 inv;
    f32 t;
    s32 ret;

    ret = 0;
    switch (cam->state) {
        case 0:
            cam->timer = 0;
            cam->state++;
        case 1:
            if (cam->timer < 1800) {
                cam->timer++;
            }
            t = sin(M_PI * (90.0f * (f32)cam->timer / 1800.0f) / 180.0);
            inv = 1.0f - t;
            cam->rotX = lbl_1_data_2E4[9] * inv + lbl_1_data_2E4[15] * t;
            cam->rotY = lbl_1_data_2E4[10] * inv + lbl_1_data_2E4[16] * t;
            cam->dist = lbl_1_data_2E4[11] * inv + lbl_1_data_2E4[17] * t;
            cam->pos.x = lbl_1_data_2E4[6] * inv + lbl_1_data_2E4[12] * t;
            cam->pos.y = lbl_1_data_2E4[7] * inv + lbl_1_data_2E4[13] * t;
            cam->pos.z = lbl_1_data_2E4[8] * inv + lbl_1_data_2E4[14] * t;
            break;
    }
    return ret;
}

s32 fn_1_7CB0(M538Cam *cam)
{
    f32 t;
    s32 ret;

    ret = 0;
    switch (cam->state) {
        case 0:
            cam->timer = 0;
            cam->to.x = cam->rotX;
            cam->to.y = cam->rotY;
            cam->to.z = cam->dist;
            cam->from.x = cam->pos.x;
            cam->from.y = cam->pos.y;
            cam->from.z = cam->pos.z;
            cam->state++;
        case 1:
            cam->timer++;
            if (cam->timer == 150) {
                ret = 1;
            }
            t = sin(M_PI * (90.0f * (f32)cam->timer / 150.0f) / 180.0);
            cam->rotX = cam->to.x * (1.0f - t) + lbl_1_data_2E4[3] * t;
            cam->rotY = cam->to.y * (1.0f - t) + lbl_1_data_2E4[4] * t;
            cam->dist = cam->to.z * (1.0f - t) + lbl_1_data_2E4[5] * t;
            cam->pos.x = cam->from.x * (1.0f - t) + lbl_1_data_2E4[0] * t;
            cam->pos.y = cam->from.y * (1.0f - t) + lbl_1_data_2E4[1] * t;
            cam->pos.z = cam->from.z * (1.0f - t) + lbl_1_data_2E4[2] * t;
            break;
    }
    return ret;
}

s32 fn_1_7F04(M538Player *player)
{
    s32 ret;

    ret = 0;
    switch (player->state) {
        case 0:
            player->state++;
            break;
        case 1:
            break;
        case 2:
            CharMotionShiftSet(player->charNo, player->obj->mtnId[8], 0.0f, 5.0f, 0);
            player->state++;
            break;
        case 3:
            break;
    }
    return ret;
}

s32 fn_1_7FAC(M538Player *player)
{
    Vec rot;
    Vec pos;
    Mtx mtx;
    M538Fx *fx;
    f32 time;
    M538Work *work;
    s32 ret;

    ret = 0;
    work = lbl_1_bss_C->data;
    switch (player->state) {
        case 0:
            player->tgtAng = 180.0f * M538Angle(-player->pos.x, -player->pos.z) / M_PI;
            CharMotionShiftSet(player->charNo, player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            player->state++;
        case 1:
            if (player->obj->mtnId[0] == Hu3DMotionIDGet(player->mdl) && Hu3DMotionShiftIDGet(player->mdl) == -1) {
                player->state++;
            }
            break;
        case 2:
            CharMotionSet(player->charNo, player->obj->mtnId[1]);
            player->state++;
        case 3:
            if (player->pos.x * player->pos.x + player->pos.z * player->pos.z < 225.0f) {
                player->state++;
            } else {
                player->vel.x = 7.5 * sin(M_PI * player->tgtAng / 180.0);
                player->vel.z = 7.5 * cos(M_PI * player->tgtAng / 180.0);
                time = Hu3DMotionTimeGet(player->mdl);
                if (time == 15.0f || time == 30.0f) {
                    fx = fn_1_8858(player->poolHit, fn_1_8CD8);
                    if (fx != 0) {
                        fx->pos = player->pos;
                        fx->state = 0;
                    }
                }
            }
            break;
        case 4:
            player->tgtAng = 0.0f;
            player->turnSpeed = 5.0f;
            player->state++;
        case 5:
            time = Hu3DMotionTimeGet(player->mdl);
            if (time == 15.0f || time == 30.0f) {
                fx = fn_1_8858(player->poolHit, fn_1_8CD8);
                if (fx != 0) {
                    fx->pos = player->pos;
                    fx->state = 0;
                }
            }
            if (fabsf(player->rot.y) < 1.0f) {
                player->state++;
            }
            break;
        case 6:
            Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 8, 0), mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelHookReset(player->mdl);
            player->hookPos = pos;
            player->hookRot = rot;
            Hu3DModelPosSetV(player->itemMdl, &pos);
            Hu3DModelRotSetV(player->itemMdl, &rot);
            if (fn_1_6D98(work, fn_1_9024, &player->fall) != 0) {
                player->fall.pos = player->hookPos;
                player->fall.rot = player->hookRot;
                player->fall.mdl = player->itemMdl;
                player->fall.state = 0;
            }
            CharMotionShiftSet(player->charNo, player->obj->mtnId[10], 0.0f, 5.0f, 0x40000001);
            player->state++;
        case 7:
            player->func = fn_1_7F04;
            player->state = 0;
            break;
    }
    return ret;
}

s32 fn_1_8554(M538Player *player)
{
    M538Fx *fx;
    s32 ret = 0;
    f32 xs[4] = { -400.0f, -200.0f, 200.0f, 400.0f };

    switch (player->state) {
        case 0:
            Hu3DModelShadowReset(player->obj->mdlId[0]);
            player->unk100 = 0;
            player->state++;
        case 1:
            player->unk100++;
            if (player->unk100 == player->unk102) {
                player->unk100 = 0;
                player->unk102 = 0;
                player->state++;
            }
            break;
        case 2:
            CharModelAttrReset(player->charNo, 1);
            CharMotionSet(player->charNo, player->obj->mtnId[9]);
            CharModelAttrSet(player->charNo, 0x40000001);
            CharModelAttrReset(player->charNo, 0x40000002);
            player->pos.x = xs[player->idx];
            player->pos.y = 800.0f;
            player->pos.z = 0.0f;
            player->state++;
        case 3:
            if (player->pos.y < 600.0f) {
                Hu3DModelShadowSet(player->obj->mdlId[0]);
                player->state++;
            }
        case 4:
            player->unk100++;
            player->pos.y = player->pos.y - 1.3f * (f32)player->unk100;
            if (player->pos.y <= 10.0f) {
                fx = fn_1_8858(player->poolHit, fn_1_8CD8);
                if (fx != 0) {
                    fx->pos = player->pos;
                    fx->state = 0;
                }
                player->pos.y = 0.0f;
                player->state++;
            }
            break;
        case 5:
            player->func = 0;
            player->state = 0;
            break;
    }
    return ret;
}

void fn_1_87E4(M538Pool *pool, M538Fx *fx, s32 count)
{
    s32 i;

    pool->head = 0;
    pool->free = fx;
    for (i = 0; i < count - 1; i++, fx++) {
        fx->prev = 0;
        fx->next = fx + 1;
        fx->func = 0;
        fx->pool = pool;
    }
    fx->prev = 0;
    fx->next = 0;
    fx->func = 0;
    fx->pool = pool;
}

M538Fx *fn_1_8858(M538Pool *pool, s32 (*func)(M538Fx *))
{
    M538Fx *fx;

    fx = pool->free;
    if (fx != 0) {
        pool->free = fx->next;
        fx->func = func;
        fx->next = pool->head;
        if (fx->next != 0) {
            fx->next->prev = fx;
        }
        pool->head = fx;
    }
    return fx;
}

void fn_1_88A8(M538Fx *fx)
{
    M538Pool *pool;

    if (fx != 0) {
        pool = fx->pool;
        if (fx->prev != 0) {
            fx->prev->next = fx->next;
        } else {
            pool->head = fx->next;
        }
        if (fx->next != 0) {
            fx->next->prev = fx->prev;
        }
        fx->prev = 0;
        fx->next = pool->free;
        fx->func = 0;
        pool->free = fx;
    }
}

void fn_1_8920(M538Pool *pool)
{
    M538Fx *fx;
    M538Fx *next;

    fx = pool->head;
    while (fx != 0) {
        next = fx->next;
        if (fx->func != 0 && fx->func(fx) != 0) {
            fn_1_88A8(fx);
        }
        fx = next;
    }
}

void fn_1_8A00(M538Work *work)
{
    s16 mdl;
    s32 i;
    s16 mot;

    for (i = 0; i < 0x10; i++) {
        if (work->mdl[0x15] < 0) {
            mdl = work->mdl[0x15] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x15], 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(work->mdl[0x15]);
        }
        if (work->mot[2] < 0) {
            mot = work->mot[2] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_2D8[2], 0x10000000, HEAP_MODEL));
        } else {
            mot = work->mot[2];
        }
        Hu3DMotionSet(mdl, mot);
        work->fx0[i].mdl = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_8B6C(M538Work *work)
{
    s16 mdl;
    s32 i;
    s16 mot;

    for (i = 0; i < 0x10; i++) {
        if (work->mdl[0x12] < 0) {
            mdl = work->mdl[0x12] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x12], 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(work->mdl[0x12]);
        }
        if (work->mot[1] < 0) {
            mot = work->mot[1] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_2D8[1], 0x10000000, HEAP_MODEL));
        } else {
            mot = work->mot[1];
        }
        Hu3DMotionSet(mdl, mot);
        work->fx1[i].mdl = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    }
}

// NONMATCHING: color table index arithmetic is folded differently (identical result)
s32 fn_1_8CD8(M538Fx *fx)
{
    s32 ret = 0;
    u8 colors[24] = { 0xD9, 0x99, 0x52, 0xB3, 0xCC, 0x00, 0xE0, 0x99, 0x52, 0xE6, 0x66, 0x33,
                      0x99, 0x66, 0x99, 0xBF, 0x33, 0x99, 0xFF, 0xB3, 0xCC, 0xE6, 0x7F, 0x99 };
    HSFMATERIAL *mat;
    s32 c;

    switch (fx->state) {
        case 0:
            Hu3DModelAttrReset(fx->mdl, 1);
            Hu3DModelAttrReset(fx->mdl, 0x40000002);
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DMotionTimeSet(fx->mdl, 0.0f);
            mat = Hu3DData[fx->mdl].hsf->material;
            c = fn_1_91D8(&fx->pos) * 2;
            mat->color[0] = colors[c * 3];
            mat->color[1] = colors[c * 3 + 1];
            mat->color[2] = colors[c * 3 + 2];
            mat++;
            mat->color[0] = colors[c * 3];
            mat->color[1] = colors[c * 3 + 1];
            mat->color[2] = colors[c * 3 + 2];
            mat++;
            c++;
            mat->color[0] = colors[c * 3];
            mat->color[1] = colors[c * 3 + 1];
            mat->color[2] = colors[c * 3 + 2];
            fx->state++;
        case 1:
            if (Hu3DMotionEndCheck(fx->mdl) != 0) {
                Hu3DModelAttrSet(fx->mdl, 1);
                Hu3DModelAttrSet(fx->mdl, 0x40000002);
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_8F58(M538Fx *fx)
{
    s32 ret;

    ret = 0;
    switch (fx->state) {
        case 0:
            Hu3DModelAttrReset(fx->mdl, 1);
            Hu3DModelAttrReset(fx->mdl, 0x40000002);
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DMotionTimeSet(fx->mdl, 0.0f);
            fx->state++;
        case 1:
            if (Hu3DMotionEndCheck(fx->mdl) != 0) {
                Hu3DModelAttrSet(fx->mdl, 1);
                Hu3DModelAttrSet(fx->mdl, 0x40000002);
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_9024(M538Task *task)
{
    M538Prop *prop;
    f32 s;
    s32 ret;

    ret = 0;
    prop = task->data;
    switch (prop->state) {
        case 0:
            prop->timer = 0;
            prop->rad = prop->rot.y;
            prop->ang = prop->rot.z;
            prop->rot.x = 0.0f;
            prop->rot.y = 0.0f;
            prop->rot.z = 0.0f;
            prop->state++;
        case 1:
            prop->rot.x -= 40.0f;
            prop->pos.y += 3.0f;
            prop->pos.z -= 6.0f;
            prop->timer++;
            if (prop->timer == 60) {
                ret = 1;
            }
            s = 1.0f - (f32)prop->timer / 60.0f;
            prop->rot.y = prop->rad * s;
            prop->rot.z = prop->ang * s;
            Hu3DModelScaleSet(prop->mdl, s, s, s);
            Hu3DModelPosSetV(prop->mdl, &prop->pos);
            Hu3DModelRotSetV(prop->mdl, &prop->rot);
            break;
    }
    return ret;
}

// NONMATCHING: float register allocation around the inlined angle helper
s32 fn_1_91D8(Vec *pos)
{
    f32 d2;
    f32 ang;
    f32 a;
    s32 zone = -1;

    d2 = pos->x * pos->x + pos->z * pos->z;
    if (d2 < 62500.0f) {
        zone = 0;
    } else if (d2 < 250000.0f) {
        ang = M538Angle(pos->x, pos->z);
        a = fabsf(180.0f * ang / M_PI);
        if (a >= 45.0f && a < 135.0f) {
            zone = 2;
        } else {
            zone = 1;
        }
    } else {
        zone = 3;
    }
    return zone;
}

void fn_1_93C4(M538Work *work)
{
    s16 mdl;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (work->mdl[0x16] < 0) {
            mdl = work->mdl[0x16] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[0x16], 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(work->mdl[0x16]);
        }
        work->fx2[i].mdl = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    }
}

// NONMATCHING: float reg allocation (inlined fn_1_91D8) and color table index folding
s32 fn_1_94DC(M538Fx *fx)
{
    s32 ret = 0;
    u8 colors[48] = { 0xFF, 0xB3, 0x00, 0xE5, 0xFF, 0x66, 0xFF, 0xE5, 0x4D, 0xCC, 0xB3, 0x00,
                      0xCC, 0x66, 0x33, 0xFF, 0xE5, 0x4D, 0xFF, 0xA6, 0x4D, 0x7F, 0x33, 0x00,
                      0xB3, 0x4D, 0xB3, 0xE5, 0xB3, 0xE5, 0xCC, 0x7F, 0xE5, 0x7F, 0x33, 0x7F,
                      0xCC, 0x66, 0x7F, 0xFF, 0xBF, 0xCC, 0xFF, 0x7F, 0x99, 0xA6, 0x4D, 0x7F };
    HSFMATERIAL *mat;
    f32 s;
    s32 zone;
    s32 idx;
    s32 i;

    switch (fx->state) {
        case 0:
            fx->unk2C = 360.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->pos.x = fx->unk28 * sin(M_PI * fx->unk2C / 180.0);
            fx->pos.y = 0.0f;
            fx->pos.z = fx->unk28 * cos(M_PI * fx->unk2C / 180.0);
            fx->rot.x = 50.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.y = 360.0f + ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            Hu3DModelAttrReset(fx->mdl, 1);
            mat = Hu3DData[fx->mdl].hsf->material;
            zone = fn_1_91D8(&fx->pos);
            idx = zone * 4;
            for (i = 0; i < 4; i++, mat++, idx++) {
                mat->color[0] = *(colors + idx * 3);
                mat->color[1] = *(colors + (idx * 3 + 1));
                mat->color[2] = *(colors + (idx * 3 + 2));
            }
            fx->timer = 0;
            fx->state++;
        case 1:
            fx->timer++;
            if (fx->timer == 180) {
                Hu3DModelAttrSet(fx->mdl, 1);
                ret = 1;
            }
            s = 1.0f + (f32)fx->timer / 240.0f;
            fx->unk2C -= 5.3f;
            fx->unk28 += 1.1f;
            fx->pos.x = fx->unk28 * sin(M_PI * fx->unk2C / 180.0);
            fx->pos.y += 4.1f;
            fx->pos.z = fx->unk28 * cos(M_PI * fx->unk2C / 180.0);
            fx->rot.y -= 1.1f;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            Hu3DModelScaleSet(fx->mdl, s, s, s);
            break;
    }
    return ret;
}

// NONMATCHING: color table index folding and one float reg (identical result)
s32 fn_1_9C04(M538Fx *fx)
{
    s32 ret = 0;
    u8 colors[48] = { 0xFF, 0xB3, 0x00, 0xE5, 0xFF, 0x66, 0xFF, 0xE5, 0x4D, 0xCC, 0xB3, 0x00,
                      0xCC, 0x66, 0x33, 0xFF, 0xE5, 0x4D, 0xFF, 0xA6, 0x4D, 0x7F, 0x33, 0x00,
                      0xB3, 0x4D, 0xB3, 0xE5, 0xB3, 0xE5, 0xCC, 0x7F, 0xE5, 0x7F, 0x33, 0x7F,
                      0xCC, 0x66, 0x7F, 0xFF, 0xBF, 0xCC, 0xFF, 0x7F, 0x99, 0xA6, 0x4D, 0x7F };
    HSFMATERIAL *mat;
    f32 ang;
    f32 rad;
    f32 sn;
    s32 idx;
    s32 i;
    M538Work *work;

    work = lbl_1_bss_C->data;
    switch (fx->state) {
        case 0:
            ang = 180.0f * ((f32)(s32)frandmod(10001) / 10000.0f) - 90.0f;
            rad = 500.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->pos.x = rad * sin(M_PI * ang / 180.0);
            fx->pos.y = 700.0f;
            fx->pos.z = rad * cos(M_PI * ang / 180.0);
            fx->unk28 = 2.0f * (2.0f + (f32)(s32)frandmod(10001) / 10000.0f);
            fx->unk2C = 0.0f;
            fx->rot.x = 50.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.y = 360.0f + ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            Hu3DModelAttrReset(fx->mdl, 1);
            Hu3DModelScaleSet(fx->mdl, 1.0f, 1.0f, 1.0f);
            mat = Hu3DData[fx->mdl].hsf->material;
            if (work->radius < 250.0f) {
                idx = frandmod(4) * 4;
            } else if (work->radius < 500.0f) {
                idx = (frandmod(3) + 1) * 4;
            } else {
                idx = 0xC;
            }
            for (i = 0; i < 4; i++, mat++, idx++) {
                mat->color[0] = *(colors + idx * 3);
                mat->color[1] = *(colors + (idx * 3 + 1));
                mat->color[2] = *(colors + (idx * 3 + 2));
            }
            fx->timer = 0;
            fx->state++;
        case 1:
            fx->unk2C += 15.0f;
            if (fx->unk2C > 180.0f) {
                fx->unk2C -= 360.0f;
            }
            sn = sin(M_PI * fx->unk2C / 180.0);
            fx->pos.y = fx->pos.y - (fx->unk28 + 0.3f * sin(M_PI * fx->unk2C / 180.0));
            fx->pos.x += 0.5f * fx->unk28 * sn;
            fx->rot.y -= 2.0f * fx->unk28;
            if (fx->pos.y < 0.0f) {
                Hu3DModelAttrSet(fx->mdl, 1);
                ret = 1;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

void fn_1_A2A4(M538Work *work)
{
    M538Fx *fx;

    work->fxCnt++;
    work->fxCnt = work->fxCnt % 6;
    if (work->fxCnt == 0) {
        fx = fn_1_8858(&work->pool[2], fn_1_94DC);
        if (fx != 0) {
            fx->unk28 = work->radius;
            fx->state = 0;
        }
    }
}

void fn_1_A368(M538Work *work)
{
    M538Fx *fx;

    work->fxCnt++;
    work->fxCnt = work->fxCnt % 3;
    if (work->fxCnt == 0) {
        fx = fn_1_8858(&work->pool[2], fn_1_9C04);
        if (fx != 0) {
            fx->state = 0;
        }
    }
}

s32 fn_1_A424(M538Tick *tick)
{
    f32 spd;
    s32 ret;
    s32 i;
    M538Work *work;

    ret = 0;
    work = lbl_1_bss_C->data;
    switch (tick->state) {
        case 0:
            for (i = 0; i < 0x18; i++) {
                Hu3DModelAttrReset(work->mdl[0x11] + i, 0x40000002);
                Hu3DModelAttrSet(work->mdl[0x11] + i, 0x40000001);
            }
            Hu3DModelAttrReset(work->mdl[0xB], 0x40000002);
            Hu3DModelAttrSet(work->mdl[0xB], 0x40000001);
            Hu3DModelAttrReset(work->mdl[0xC], 0x40000002);
            Hu3DModelAttrSet(work->mdl[0xC], 0x40000001);
            Hu3DModelAttrReset(work->mdl[0x18], 0x40000002);
            Hu3DModelAttrSet(work->mdl[0x18], 0x40000001);
            tick->timer = 0;
            tick->state++;
        case 1:
            tick->timer++;
            spd = 1.5f * (f32)tick->timer / 120.0f;
            for (i = 0; i < 0x18; i++) {
                Hu3DMotionSpeedSet(work->mdl[0x11] + i, spd);
            }
            Hu3DMotionSpeedSet(work->mdl[0xB], spd);
            Hu3DMotionSpeedSet(work->mdl[0xC], spd);
            Hu3DMotionSpeedSet(work->mdl[0x18], spd);
            if (tick->timer == 0x78) {
                ret = 1;
            }
            break;
        case 2:
            tick->timer = 0;
            tick->state++;
        case 3:
            tick->timer++;
            spd = 1.5f * (1.0f - (f32)tick->timer / 180.0f);
            for (i = 0; i < 0x18; i++) {
                Hu3DMotionSpeedSet(work->mdl[0x11] + i, spd);
            }
            Hu3DMotionSpeedSet(work->mdl[0xB], spd);
            Hu3DMotionSpeedSet(work->mdl[0xC], spd);
            Hu3DMotionSpeedSet(work->mdl[0x18], spd);
            if (tick->timer == 0xB4) {
                ret = 1;
            }
            break;
    }
    return ret;
}

void fn_1_A6F8(M538Work *work)
{
    s32 tbl[4] = { 0x1A, 0x1A, 0x19, 0x1B };
    s16 mdl;
    s32 i;

    work->orbs.state = 0;
    for (i = 0; i < 4; i++) {
        if (work->mdl[tbl[i]] < 0) {
            mdl = work->mdl[tbl[i]] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_264[tbl[i]], 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(work->mdl[tbl[i]]);
        }
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 2);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        work->orbs.orb[i].mdl = mdl;
        work->orbs.orb[i].state = 0;
    }
}

// NONMATCHING: inlined fn_1_6D98 leaves extra register copies in the original build
void fn_1_A8A0(M538Orbs *orbs)
{
    M538Work *work;
    M538Prop *orb;
    M538Task *t1;
    M538Task *t2;
    M538Task *t3;
    M538Task *t4;

    work = lbl_1_bss_C->data;
    switch (orbs->state) {
        case 0:
            orbs->timer = 0;
            orbs->state++;
        case 1:
            orbs->timer++;
            if (orbs->timer == 0x168) {
                orb = &orbs->orb[0];
                t1 = fn_1_6D98(work, fn_1_AB54, orb);
                if (t1 != 0) {
                    orb->rad = work->radius;
                    orb->state = 0;
                }
                orbs->state++;
                return;
            }
            return;
        case 2:
            orbs->timer++;
            if (orbs->timer == 0x2D0) {
                orb = &orbs->orb[1];
                t2 = fn_1_6D98(work, fn_1_AB54, orb);
                if (t2 != 0) {
                    orb->rad = work->radius;
                    orb->state = 0;
                }
                orbs->state++;
                return;
            }
            break;
        case 3:
            orbs->timer++;
            if (orbs->timer == 0x438) {
                orb = &orbs->orb[2];
                t3 = fn_1_6D98(work, fn_1_AB54, orb);
                if (t3 != 0) {
                    orb->rad = work->radius;
                    orb->state = 0;
                }
                orbs->state++;
                return;
            }
            break;
        case 4:
            orbs->timer++;
            if (orbs->timer == 0x5A0) {
                orb = &orbs->orb[3];
                t4 = fn_1_6D98(work, fn_1_AB54, orb);
                if (t4 != 0) {
                    orb->rad = 250.0f + work->radius;
                    orb->state = 0;
                }
                orbs->state++;
            }
            break;
        case 5:
            break;
    }
}

s32 fn_1_AB54(M538Task *task)
{
    M538Prop *orb;
    f32 r;
    f32 s;
    s32 ret;

    ret = 0;
    orb = task->data;
    switch (orb->state) {
        case 0:
            Hu3DModelAttrReset(orb->mdl, 1);
            orb->timer = 0;
            orb->rot.x = 0.0f;
            orb->rot.y = 0.0f;
            orb->rot.z = 0.0f;
            orb->ang = 360.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            orb->pos.x = orb->rad * sin(M_PI * orb->ang / 180.0);
            orb->pos.y = 300.0f;
            orb->pos.z = orb->rad * cos(M_PI * orb->ang / 180.0);
            orb->state++;
        case 1:
            orb->timer++;
            if (orb->timer == 0x3C) {
                orb->state++;
            }
            orb->ang -= 4.9f;
            orb->rot.x += 5.0f;
            orb->rot.y += 5.0f;
            s = 1.0f - (f32)orb->timer / 60.0f;
            r = orb->rad + orb->rad * (0.5f * s * s);
            orb->pos.x = r * sin(M_PI * orb->ang / 180.0);
            orb->pos.z = r * cos(M_PI * orb->ang / 180.0);
            Hu3DModelPosSetV(orb->mdl, &orb->pos);
            Hu3DModelRotSetV(orb->mdl, &orb->rot);
            break;
        case 2:
            orb->timer = 0;
            orb->state++;
        case 3:
            orb->timer++;
            if (orb->timer == 0x3C) {
                orb->state++;
            }
            orb->ang -= 4.9f;
            orb->rot.x += 5.0f;
            orb->rot.y += 5.0f;
            orb->pos.x = orb->rad * sin(M_PI * orb->ang / 180.0);
            orb->pos.z = orb->rad * cos(M_PI * orb->ang / 180.0);
            Hu3DModelPosSetV(orb->mdl, &orb->pos);
            Hu3DModelRotSetV(orb->mdl, &orb->rot);
            break;
        case 4:
            orb->ang -= 90.0f;
            orb->rad = M_PI * (2.0f * orb->rad) / 72.0;
            orb->timer = 0;
            orb->state++;
        case 5:
            orb->pos.x = orb->pos.x + orb->rad * sin(M_PI * orb->ang / 180.0);
            orb->pos.z = orb->pos.z + orb->rad * cos(M_PI * orb->ang / 180.0);
            orb->rot.x += 5.0f;
            orb->rot.y += 5.0f;
            Hu3DModelPosSetV(orb->mdl, &orb->pos);
            Hu3DModelRotSetV(orb->mdl, &orb->rot);
            orb->timer++;
            if (orb->timer == 0x3C) {
                Hu3DModelAttrSet(orb->mdl, 1);
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_B0D0(M538Task *task)
{
    M538Scale *scale;
    f32 s;
    s32 ret;

    ret = 0;
    scale = task->data;
    switch (scale->state) {
        case 0:
            scale->timer = 0;
            scale->state++;
        case 1:
            scale->timer++;
            if (scale->timer == 0x3C) {
                ret = 1;
            }
            s = 1.0f + 3.0f * (f32)scale->timer / 60.0f;
            Hu3DModelScaleSet(scale->mdl, s, 1.0f, s);
            break;
    }
    return ret;
}

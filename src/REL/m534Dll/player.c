#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "math.h"

#include "string.h"
#include "REL/m534Dll.h"

// TODO(shared header): provided by stage.c
void fn_1_4114(s32 side);
void fn_1_43D4(s32 side);
void fn_1_449C(s32 side);
f32 fn_1_4848(void);

void fn_1_245C(OMOBJ *obj);
void fn_1_2768(OMOBJ *obj);
void fn_1_2968(OMOBJ *obj);
void fn_1_2C50(OMOBJ *obj);
void fn_1_2CB4(OMOBJ *obj);
void fn_1_2CB8(OMOBJ *obj);
void fn_1_2E4C(OMOBJ *obj);
void fn_1_2EB8(OMOBJ *obj);
void fn_1_2F88(OMOBJ *obj, u32 motNo);
s32 fn_1_3118(OMOBJ *obj);
s32 fn_1_318C(OMOBJ *obj, u32 motNo);

u32 lbl_1_data_100[4] = { 0x8C0000, 0x8C0006, 0x8C0044, 0x8C0045 };

// Motion table: motion index, shift time, start, end, attribute
typedef struct M534Motion_s {
    u16 motIdx;
    f32 shiftTime;
    f32 start;
    f32 end;
    u32 attr;
} M534Motion;

M534Motion lbl_1_data_110[4] = {
    { 0, 0.2f, 0.0f, -1.0f, 0x40000001 },
    { 1, 0.2f, 0.0f, -1.0f, 0 },
    { 2, 0.2f, 0.0f, -1.0f, 0x40000001 },
    { 3, 0.1f, 0.0f, -1.0f, 0 },
};

Vec lbl_1_data_160[4] = {
    { -257.24f, 0.0f, -40.0f },
    { -109.67f, 0.0f, -40.0f },
    { 109.67f, 0.0f, -40.0f },
    { 257.24f, 0.0f, -40.0f },
};

s16 lbl_1_bss_30;
OMOBJ *lbl_1_bss_34[5];

// NONMATCHING: register allocation (g/obj swapped in r29/r30)
void fn_1_2290(OMOBJMAN *objman)
{
    s32 grp[4];
    s32 cnt[2] = { 0, 0 };
    u32 slot[2] = { 0, 2 };
    s32 bad;
    s32 i;
    OMOBJ *obj;
    s32 g;

    bad = 0;
    for (i = 0; i < 4; i++) {
        g = GwPlayerConf[i].grp;
        grp[i] = g;
        if (g >= 2) {
            bad = 1;
        }
        else {
            cnt[g]++;
        }
    }
    if (cnt[0] != 2 || cnt[1] != 2) {
        bad = 1;
    }
    if (bad != 0) {
        for (i = 0; i < 4; i++) {
            grp[i] = i >> 1;
        }
    }
    omMakeGroupEx(objman, 0, 4);
    lbl_1_bss_30 = -1;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_34[i] = omAddObjEx(objman, 0x1E, 1, 4, 0, fn_1_245C);
        obj->work[0] = i;
        g = grp[i];
        obj->work[1] = g;
        obj->work[2] = slot[g];
        slot[g]++;
    }
}

void fn_1_2438(void)
{
    CharModelKill(-1);
}

void fn_1_245C(OMOBJ *obj)
{
    s16 hookMdl;
    s32 i;
    u32 playerNo;
    s32 charNo;
    s32 motId;
    f32 comWait[4] = { 6.5f, 5.8f, 4.8f, 4.0f };
    char *hook;
    M534Player *player;
    u32 slot;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x60, 0x10000000);
    player = obj->data;
    memset(player, 0, 0x60);
    obj->stat |= 0x100;
    playerNo = obj->work[0];
    player->playerNo = playerNo;
    player->side = obj->work[1];
    slot = obj->work[2];
    player->slot = slot;
    charNo = GwPlayerConf[playerNo].charNo;
    player->charNo = charNo;
    fn_1_1800(playerNo, player->side, player->charNo);
    player->comWait = comWait[GwPlayerConf[playerNo].dif & 3];
    player->type = GwPlayerConf[playerNo].type;
    player->comTimer = 2.0f + (f32)(s32)(frand() & 3);
    obj->mdlId[0] = CharModelCreate(charNo, 2);
    Hu3DModelLayerSet(obj->mdlId[0], 4);
    Hu3DModelShadowSet(obj->mdlId[0]);
    for (i = 0; i < 4; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_100[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_2F88(obj, 2);
    if (lbl_1_bss_30 < 0) {
        hookMdl = lbl_1_bss_30 = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C0009, 0x10000000, HEAP_MODEL));
    }
    else {
        hookMdl = Hu3DModelLink(lbl_1_bss_30);
    }
    hook = CharModelItemHookGet(charNo, 2, 0);
    Hu3DModelHookSet(obj->mdlId[0], hook, hookMdl);
    obj->trans.x = player->pos.x = lbl_1_data_160[slot].x;
    obj->trans.y = player->pos.y = lbl_1_data_160[slot].y;
    obj->trans.z = player->pos.z = lbl_1_data_160[slot].z;
    player->rotY = 0.0f;
    player->scaleY = player->scaleXZ = 1.0f;
    player->flag58 = 0;
    player->flag5C = 0;
    player->flag34 = 0;
    player->motSpeed = 1.0f;
    player->state = 0;
    obj->objFunc = fn_1_2768;
}

void fn_1_2768(OMOBJ *obj)
{
    M534Player *player;
    char *hook;
    s32 playerNo;

    player = obj->data;
    player->btnDown = 0;
    player->btn = 0;
    switch (player->state) {
        case 0:
            if (fn_1_16AC() != 2) {
                break;
            }
            player->btnDown = 0x100;
            player->state++;
        case 1:
            if (fn_1_16C4() != 2) {
                break;
            }
            player->state++;
            player->tapTimer = 0;
        case 2:
            if (fn_1_16C4() != 2) {
                player->state++;
                player->timer = 0x14;
            }
            else if (player->type != 0) {
                fn_1_2EB8(obj);
            }
            else {
                playerNo = player->playerNo;
                player->btn = HuPadBtn[GwPlayerConf[playerNo].padNo];
                player->btnDown = HuPadBtnDown[GwPlayerConf[playerNo].padNo];
            }
            break;
        case 3:
            if (--player->timer != 0) {
                break;
            }
            player->state++;
            hook = CharModelItemHookGet(player->charNo, 2, 0);
            CharModelHookDustCreate(player->charNo, hook);
            fn_1_2F88(obj, 0);
        case 4:
            if (fn_1_16C4() == 3 && fn_1_17C8() != 0) {
                player->state = 0;
                obj->objFunc = fn_1_2968;
            }
            break;
    }
    fn_1_2CB8(obj);
    fn_1_2CB4(obj);
    fn_1_2C50(obj);
    fn_1_2E4C(obj);
}

void fn_1_2968(OMOBJ *obj)
{
    M534Player *player;
    f32 t;
    f32 limit;

    player = obj->data;
    player->btnDown = 0;
    player->btn = 0;
    switch (player->state) {
        case 0:
            fn_1_173C(player->playerNo);
            player->state++;
            break;
        case 1:
            if (fn_1_16DC() != 0) {
                if (fn_1_170C(player->playerNo) < 0) {
                    player->state = 4;
                    player->timer = 8;
                }
                else {
                    player->state++;
                }
            }
            break;
        case 2:
            if (fn_1_16DC() == 4) {
                fn_1_2F88(obj, 1);
                player->state++;
            }
            break;
        case 3:
            if (fn_1_3118(obj) != 0) {
                fn_1_176C(player->playerNo);
            }
            break;
        case 4:
            t = fn_1_4848();
            limit = 0.75f;
            if (t >= limit) {
                t = (1.0 - t) * (1.0 / (1.0 - limit));
                if (player->flag5C == 0) {
                    CharFXPlayPan(player->charNo, 0x202, fn_1_189C(&player->pos));
                    player->flag5C = 1;
                }
                if (t < 0.1 && player->flag58 == 0) {
                    t = 0.1f;
                    player->flag58 = 1;
                    omVibrate(player->playerNo, 0x28, 0xC, 0);
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                    fn_1_176C(player->playerNo);
                }
                if (t < player->scaleY) {
                    player->scaleY = t;
                }
                if (player->scaleY <= 0.1) {
                    if (--player->timer < 0) {
                        player->scaleXZ *= 0.8;
                    }
                }
                if (player->scaleXZ < 0.1) {
                    Hu3DModelAttrSet(obj->mdlId[0], 1);
                }
                else {
                    t = player->scaleY;
                    limit = player->scaleXZ;
                    Hu3DModelScaleSet(obj->mdlId[0], limit, t, limit);
                }
            }
            break;
    }
    fn_1_2CB8(obj);
    fn_1_2CB4(obj);
    fn_1_2C50(obj);
    fn_1_2E4C(obj);
}

void fn_1_2C50(OMOBJ *obj)
{
    M534Player *player;

    player = obj->data;
    player->counter30++;
    player->tapTimer++;
    CharModelVoicePanSet(player->charNo, fn_1_189C(&player->pos));
}

void fn_1_2CB4(OMOBJ *obj) { }

void fn_1_2CB8(OMOBJ *obj)
{
    M534Player *player;
    f32 speed;

    player = obj->data;
    if ((player->btnDown & 0x100) != 0) {
        fn_1_449C(player->side);
        speed = 0.016666668f * player->tapTimer;
        if (speed == 0.0f) {
            speed = 1.0f;
        }
        player->tapTimer = 0;
        speed = 0.1666666753590107 / speed;
        if (speed < 1.0) {
            speed = 1.0f;
        }
        player->motSpeed = speed;
        player->motNo = -1;
        fn_1_2F88(obj, 3);
        player->flag34 = 0;
    }
    if (player->motNo == 3) {
        if (fn_1_3118(obj) != 0) {
            fn_1_2F88(obj, 2);
            return;
        }
        CharMotionSpeedSet(player->charNo, player->motSpeed);
        if (player->flag34 == 0) {
            if (CharMotionTimeGet(player->charNo) >= 4.0) {
                player->flag34 = 1;
                fn_1_43D4(player->slot);
                fn_1_4114(player->slot);
            }
        }
    }
}

void fn_1_2E4C(OMOBJ *obj)
{
    M534Player *player;

    player = obj->data;
    Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, player->rotY, 0.0f);
}

void fn_1_2EB8(OMOBJ *obj)
{
    M534Player *player;

    player = obj->data;
    if ((player->comTimer -= 1.0) <= 0.0f) {
        player->btnDown |= 0x100;
        player->comTimer = player->comWait + (2.5 * (1.52587890625e-05 * (f32)(s32)(u16)frand()));
    }
}

void fn_1_2F88(OMOBJ *obj, u32 motNo)
{
    M534Player *player;
    f32 start;

    player = obj->data;
    if (player->motNo != motNo && motNo < 4) {
        if (player->motNo < 0) {
            start = 0.0f;
        }
        else {
            start = 60.0f * lbl_1_data_110[motNo].shiftTime;
        }
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[lbl_1_data_110[motNo].motIdx], 60.0f * lbl_1_data_110[motNo].start, start, lbl_1_data_110[motNo].attr);
        if (lbl_1_data_110[motNo].end >= 0.0f) {
            Hu3DMotionShiftStartEndSet(obj->mdlId[0], 60.0f * lbl_1_data_110[motNo].start, 60.0f * lbl_1_data_110[motNo].end);
        }
    }
}

s32 fn_1_3118(OMOBJ *obj)
{
    M534Player *player;
    s32 done;

    player = obj->data;
    done = 0;
    if (CharMotionEndCheck(player->charNo) != 0 && CharMotionShiftIDGet(player->charNo) < 0) {
        done = 1;
    }
    return done;
}

s32 fn_1_318C(OMOBJ *obj, u32 motNo)
{
    M534Player *player;
    s32 result;

    result = 0;
    if (fn_1_3118(obj)) {
        fn_1_2F88(obj, motNo);
        result = 1;
    }
    return result;
}

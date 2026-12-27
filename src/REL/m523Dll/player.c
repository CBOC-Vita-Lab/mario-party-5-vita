#include "REL/m523Dll.h"
#include "math.h"
#include "string.h"

typedef struct M523Motion_s {
    s16 mot;
    s16 motNpc;
    f32 end;
    u32 attr;
} M523Motion;

// m523.c
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern OMOBJMAN *lbl_1_bss_E4;
extern Vec lbl_1_data_1E4[3];
f32 fn_1_C88(Vec *a, Vec *b);
f32 fn_1_CEC(f32 a, f32 b);
f32 fn_1_D58(Vec *p, Vec *a, Vec *b, Vec *out);
void fn_1_E58(Vec *pos, s16 *vol, s16 *pan);
s32 fn_1_F34(Vec *pos, s16 fx);
void fn_1_3178(M523Player *player, s16 no);
s32 fn_1_3244(Vec *pos, Vec *target, Vec *rot, f32 speed);
f32 fn_1_3368(f32 from, f32 to, f32 step);
s32 fn_1_34D8(Vec *a, Vec *b, Vec *c, f32 radius);

OMOBJ *fn_1_3914(s16 grp);
void fn_1_39DC(void);
void fn_1_3F68(OMOBJ *obj, s16 motNo);
void fn_1_405C(void);
void fn_1_40BC(OMOBJ *obj);
void fn_1_4110(M523Player *player);
void fn_1_41F8(Vec *vec, f32 radius);
void fn_1_427C(M523Player *player);
f32 fn_1_43A4(M523Player *player);
void fn_1_4534(OMOBJ *obj);
void fn_1_4590(Vec *pos);
void fn_1_4654(OMOBJ *obj);
void fn_1_4700(M523Player *player);
void fn_1_4858(void);
void fn_1_4900(OMOBJ *obj);
void fn_1_4CCC(OMOBJ *obj);
void fn_1_4ED4(OMOBJ *obj);
void fn_1_54A8(OMOBJ *obj);
void fn_1_58A8(OMOBJ *obj);
void fn_1_595C(M523Player *player);
void fn_1_59F0(void);
void fn_1_5AFC(M523Player *player);
void fn_1_5CB8(OMOBJ *obj);
void fn_1_61E0(M523Player *player);
M523Fx *fn_1_9798(Vec *pos);
void fn_1_8874(M523Player *player);
void fn_1_8A80(M523Player *player, s16 target);
void fn_1_8B60(M523Player *player, s32 flag, f32 step);
s16 fn_1_8D14(M523Player *player);
s16 fn_1_9218(void);
void fn_1_92F4(M523Player *player);
void fn_1_9440(M523Player *player);
void fn_1_962C(OMOBJ *obj);
void fn_1_98E8(M523Fx *fx);
void fn_1_992C(void);
void fn_1_9978(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_6294(OMOBJ *obj);
void fn_1_6800(OMOBJ *obj);
void fn_1_6DA4(OMOBJ *obj);
void fn_1_7198(M523Player *player);
s32 fn_1_7358(M523Player *player);
s32 fn_1_73D4(M523Player *player);
void fn_1_7488(void);
void fn_1_7654(void);
void fn_1_76E4(OMOBJ *obj);
void fn_1_7898(OMOBJ *obj);
void fn_1_7C84(OMOBJ *obj);
f32 fn_1_85A8(M523Player *player);
f32 fn_1_8DF0(M523Player *player);
s32 fn_1_90EC(M523Player *player);
void fn_1_9574(void);

const s16 lbl_1_rodata_F0[14] = { 1, 1, 0, 1, 1, 0, 0, 2, 2, 2, 2, 2, 2, 0 };
const s32 lbl_1_rodata_10C[3] = { 0x510006, 0x510007, 0x510008 };
const s32 lbl_1_rodata_118[3] = { 0x510009, 0x51000A, 0x51000B };
const s32 lbl_1_rodata_124[3] = { 0x51000C, 0x51000D, 0x51000E };
const s32 lbl_1_rodata_130[3] = { 0x51000F, 0x510010, 0x510011 };
const s32 lbl_1_rodata_13C[3] = { 0x510015, 0x510016, 0x510017 };

unsigned int lbl_1_data_208[9] = {
    0x8C0000, 0x8C0001, 0x8C0002, 0x8C001B, 0x8C0019, 0x8C002B, 0x8C0051, 0x8C0006, 0,
};

unsigned int lbl_1_data_22C[7] = { 0x8C004D, 0x8C0017, 0x8C002F, 0x8C0000, 0x8C003F, 0, 0x80005 };

Vec lbl_1_data_248[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -300.0f },
    { -350.0f, 0.0f, 200.0f },
    { 350.0f, 0.0f, 200.0f },
};

Vec lbl_1_data_278[4] = {
    { 0.0f, 0.0f, 150.0f },
    { -350.0f, 0.0f, -300.0f },
    { 0.0f, 0.0f, -300.0f },
    { 350.0f, 0.0f, -300.0f },
};

Vec lbl_1_data_2A8[3] = {
    { 0.0f, 0.0f, 200.0f },
    { -350.0f, 0.0f, -250.0f },
    { 350.0f, 0.0f, -250.0f },
};

M523Motion lbl_1_data_2CC[11] = {
    { 0, 0, 10.0f, 0x40000001 }, // 19 Dec data sweep: motNpc is 0 in the original (was -1 = mtnId[-1] out of bounds)
    { 1, -1, 10.0f, 0x40000001 },
    { 2, -1, 10.0f, 0x40000001 },
    { 3, -1, 10.0f, 0 },
    { 4, -1, 10.0f, 0x40000001 },
    { 5, -1, 10.0f, 0x40000001 },
    { 6, -1, 10.0f, 0x40000001 },
    { -1, 1, 10.0f, 0x40000001 },
    { 7, 2, 10.0f, 0 },
    { -1, 3, 10.0f, 0x40000001 },
    { -1, 4, 10.0f, 0 },
};

char lbl_1_data_350[] = "itemhook_ufo";
char lbl_1_data_394[] = "cyl10";

M523Fx lbl_1_bss_E8;
M523Fx lbl_1_bss_10C;
s32 lbl_1_bss_130[3];
M523Player *lbl_1_bss_13C;
M523Player *lbl_1_bss_140[4];
Vec lbl_1_bss_150[10];

OMOBJ *fn_1_3914(s16 grp)
{
    OMOBJ *obj;

    if (grp == 0) {
        obj = omAddObjEx(lbl_1_bss_E4, grp + 0x1000, 3, 5, -1, fn_1_4900);
    } else {
        obj = omAddObjEx(lbl_1_bss_E4, grp + 0x1000, 3, 8, -1, fn_1_5CB8);
    }
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M523Player), 0x10000000);
    memset(obj->data, 0, sizeof(M523Player));
    return obj;
}

void fn_1_39DC(void)
{
    OMOBJ *obj;
    M523Player *player;
    HU3DMODELID mdl;
    s16 hookIdx;
    s16 slot;
    s32 i;

    slot = 1;
    for (i = 0; i < 4; i++) {
        obj = fn_1_3914(GwPlayerConf[i].grp);
        player = obj->data;
        lbl_1_bss_140[i] = player;
        fn_1_3178(player, i);
        player->obj = obj;
        player->unk58 = -1;
        player->unk8C = NULL;
        player->unk80 = 0;
        player->unk82 = 0;
        player->unk84 = 0;
        player->seId = -1;
        player->unk54 = 0;
        player->unk9C = 0;
        player->prevVel.x = player->prevVel.y = player->prevVel.z = 0.0f;
        player->vel.x = player->vel.y = player->vel.z = 0.0f;
        player->unkA4.x = player->unkA4.y = player->unkA4.z = 0.0f;
        if (player->grp == 0) {
            lbl_1_bss_13C = player;
            player->slot = 0;
            player->radius = 50.0f;
            player->pos = lbl_1_data_248[1];
            player->state = 14;
            player->unkA2 = 0;
            player->unk9C = 0;
            mdl = CharModelMotListCreate(player->charNo, 2, lbl_1_data_208, obj->mtnId);
            obj->mdlId[0] = mdl;
            CharMotionSet(player->charNo, obj->mtnId[0]);
            Hu3DModelLayerSet(mdl, 4);
            Hu3DModelShadowSet(mdl);
        } else {
            omSetStatBit(obj, 0x100);
            player->slot = slot;
            slot++;
            player->radius = 150.0f;
            fn_1_5AFC(player);
            player->homePos = player->pos;
            player->state = 19;
            player->unkA2 = 0;
            player->unk9C = 30;
            mdl = CharModelMotListCreate(player->charNo, 2, lbl_1_data_22C, obj->mtnId);
            obj->mdlId[0] = mdl;
            CharMotionSet(player->charNo, obj->mtnId[0]);
            Hu3DModelLayerSet(mdl, 4);
            Hu3DModelShadowSet(mdl);
            CharMotionVoiceOnSet(player->charNo, lbl_1_data_22C[4], 0);
            hookIdx = lbl_1_rodata_F0[player->charNo];
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_10C[hookIdx], 0x10000000, HEAP_MODEL));
            Hu3DModelAttrSet(mdl, 0x40000001);
            obj->mdlId[1] = mdl;
            Hu3DModelLayerSet(mdl, 4);
            Hu3DModelShadowSet(mdl);
            Hu3DModelHookSet(mdl, lbl_1_data_350, obj->mdlId[0]);
            player->hookMdl = mdl;
            player->hookMot = Hu3DMotionIDGet(mdl);
            player->hookMot94 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_118[hookIdx], 0x10000000, HEAP_MODEL));
            player->hookMot96 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_124[hookIdx], 0x10000000, HEAP_MODEL));
            player->hookMot98 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_130[hookIdx], 0x10000000, HEAP_MODEL));
            Hu3DModelPosSetV(obj->mdlId[1], &player->pos);
            Hu3DModelRotSetV(obj->mdlId[1], &player->rot);
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x510012, 0x10000000, HEAP_MODEL));
            Hu3DModelAttrSet(mdl, 0x40000002);
            obj->mdlId[2] = mdl;
            Hu3DModelLayerSet(mdl, 4);
            Hu3DModelPosSetV(obj->mdlId[2], &player->pos);
            Hu3DModelRotSetV(obj->mdlId[2], &player->rot);
        }
        player->motNo = -1;
        fn_1_3F68(obj, 0);
    }
    CharEffectLayerSet(5);
    fn_1_9574();
    for (i = 0; i < 3; i++) {
        lbl_1_bss_130[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        lbl_1_bss_150[i].x = 0.0f;
        lbl_1_bss_150[i].y = 0.0f;
        lbl_1_bss_150[i].z = 0.0f;
    }
}

void fn_1_3F68(OMOBJ *obj, s16 motNo)
{
    M523Player *player;
    s16 mot;

    player = obj->data;
    if (player->motNo != motNo) {
        if (player->slot == 0) {
            mot = lbl_1_data_2CC[motNo].mot;
        } else {
            mot = lbl_1_data_2CC[motNo].motNpc;
        }
        CharMotionShiftSet(player->charNo, obj->mtnId[mot], 0.0f, lbl_1_data_2CC[motNo].end, lbl_1_data_2CC[motNo].attr);
        player->motNo = motNo;
    }
}

void fn_1_405C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_140[i]->state = 1;
        lbl_1_bss_140[i]->unk54 = 0;
    }
}

void fn_1_40BC(OMOBJ *obj)
{
    M523Player *player = obj->data;

    if (player->slot == 0) {
        fn_1_4CCC(obj);
        return;
    }
    fn_1_6294(obj);
}

void fn_1_4110(M523Player *player)
{
    Vec limit;
    f32 radius;

    if (player->slot == 0) {
        radius = player->radius;
    } else {
        radius = player->radius - 50.0f;
    }
    PSVECAdd(&player->pos, &player->vel, &limit);
    limit.y = 0.0f;
    if (PSVECMag(&limit) > (800.0f - radius)) {
        PSVECNormalize(&limit, &limit);
        PSVECScale(&limit, &limit, 800.0f - radius);
        PSVECSubtract(&limit, &player->pos, &player->vel);
        player->vel.y = 0.0f;
    }
}

void fn_1_41F8(Vec *vec, f32 radius)
{
    if (PSVECMag(vec) > (800.0f - radius)) {
        PSVECNormalize(vec, vec);
        PSVECScale(vec, vec, 800.0f - radius);
    }
}

void fn_1_427C(M523Player *player)
{
    Vec diff;
    M523Player *other;
    s32 i;

    PSVECSubtract(&player->prevPos, &player->pos, &diff);
    if (!(PSVECMag(&diff) < 0.01f)) {
        for (i = 0; i < 4; i++) {
            other = lbl_1_bss_140[i];
            if (player != other && other != lbl_1_bss_13C && other->state != 6) {
                PSVECSubtract(&player->pos, &other->pos, &diff);
                if (!(PSVECMag(&diff) >= (player->radius + other->radius))) {
                    PSVECNormalize(&diff, &diff);
                    PSVECScale(&diff, &diff, player->radius + other->radius);
                    PSVECAdd(&other->pos, &diff, &player->pos);
                    player->pos.y = 0.0f;
                }
            }
        }
    }
}

f32 fn_1_43A4(M523Player *player)
{
    f32 sq;
    f32 len;

    player->stkX = HuPadStkX[player->padNo];
    player->stkY = -HuPadStkY[player->padNo];
    sq = (player->stkX * player->stkX) + (player->stkY * player->stkY);
    len = sqrtf(sq);
    return len;
}

void fn_1_4534(OMOBJ *obj)
{
    if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_E4, obj);
    }
}

void fn_1_4590(Vec *pos)
{
    OMOBJ *obj;
    HU3DMODELID mdl;

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x510014, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(mdl, 5);
    obj = omAddObjEx(lbl_1_bss_E4, 0x1400, 1, 0, -1, fn_1_4534);
    obj->mdlId[0] = mdl;
    pos->y = 530.0f;
    omSetTra(obj, pos->x, pos->y, pos->z);
    fn_1_F34(pos, 0x74D);
}

void fn_1_4654(OMOBJ *obj)
{
    M523Player *player;

    if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
        lbl_1_bss_130[obj->work[1]] = 0;
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_E4, obj);
    }
    player = lbl_1_bss_140[obj->work[0]];
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_4700(M523Player *player)
{
    s16 list[3];
    OMOBJ *obj;
    HU3DMODELID mdl;
    s16 n;
    s16 i;

    n = 0;
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_130[i] == 0) {
            list[n++] = i;
        }
    }
    if (n == 0) {
        i = 0;
    } else {
        i = list[frandmod(n)];
    }
    lbl_1_bss_130[i] = 1;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_13C[i], 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(mdl, 5);
    obj = omAddObjEx(lbl_1_bss_E4, 0x1400, 1, 0, -1, fn_1_4654);
    obj->mdlId[0] = mdl;
    obj->work[0] = player->no;
    obj->work[1] = i;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_4858(void)
{
    s32 i;

    if (lbl_1_bss_1C == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_140[i]->target = lbl_1_data_278[lbl_1_bss_140[i]->slot];
        }
        return;
    }
    fn_1_7488();
}

void fn_1_4900(OMOBJ *obj)
{
    Vec dir;
    M523Player *player;

    player = obj->data;
    switch (player->state) {
        case 14:
            obj->work[0]++;
            if (lbl_1_bss_14 == 1) {
                fn_1_3F68(obj, 4);
                player->state = 15;
            }
            break;
        case 15:
            CharMotionSpeedSet(player->charNo, 3.0f);
            if (lbl_1_bss_14 == 2) {
                fn_1_3F68(obj, 3);
                player->state = 16;
                obj->work[0] = 0;
            }
            break;
        case 16:
            if (obj->work[0]++ >= 25) {
                obj->work[0] == 1;
                fn_1_3F68(obj, 2);
                player->target = lbl_1_data_248[player->slot];
                player->state = 17;
                lbl_1_bss_14 = 3;
            }
            break;
        case 17:
            PSVECSubtract(&player->target, &player->pos, &dir);
            if (PSVECMag(&dir) < 15.0f) {
                player->pos = player->target;
                player->state = 18;
                fn_1_3F68(obj, 6);
                obj->objFunc = fn_1_4CCC;
            } else {
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 15.0f);
                PSVECAdd(&player->pos, &dir, &player->pos);
            }
            break;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_4CCC(OMOBJ *obj)
{
    M523Player *player;
    s16 vol;
    s16 pan;
    Vec target;
    Vec rotDummy;

    player = obj->data;
    fn_1_E58(&player->pos, &vol, &pan);
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
    player->vel.x = player->vel.z = 0.0f;
    switch (player->state) {
        case 1:
            if (lbl_1_bss_18 == 2) {
                fn_1_3F68(obj, 2);
                obj->objFunc = fn_1_54A8;
                return;
            }
            fn_1_4ED4(obj);
            break;
        case 2:
            target = lbl_1_bss_140[player->unk58]->pos;
            target.y = 200.0f;
            player->rot.y += 4.0f;
            if (fn_1_3244(&player->pos, &target, &rotDummy, 3.0f) != 0) {
                player->unk54 = 1;
                player->state = 7;
                obj->objFunc = fn_1_58A8;
            }
            break;
    }
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_4ED4(OMOBJ *obj)
{
    Vec limit;
    M523Player *player;
    f32 mag;
    f32 speed;
    f32 radius;
    f32 sq;
    f32 len;
    s32 i;

    player = obj->data;
    if (player->type != 0) {
        mag = fn_1_85A8(player);
    } else {
        player->stkX = HuPadStkX[player->padNo];
        player->stkY = -HuPadStkY[player->padNo];
        sq = (player->stkX * player->stkX) + (player->stkY * player->stkY);
        len = sqrtf(sq);
        mag = len;
    }
    if (mag >= 10.0f) {
        player->vel.x = 0.26785713f * player->stkX;
        player->vel.z = 0.26785713f * player->stkY;
    }
    speed = PSVECMag(&player->vel);
    if (speed < 0.1f) {
        fn_1_3F68(obj, 4);
    } else if (speed < 7.5f) {
        fn_1_3F68(obj, 1);
    } else {
        fn_1_3F68(obj, 2);
    }
    if (speed >= 0.1f) {
        player->rot.y = M523_RAD2DEG(atan2(player->vel.x, player->vel.z));
        fn_1_595C(player);
        if (player->slot == 0) {
            radius = player->radius;
        } else {
            radius = player->radius - 50.0f;
        }
        PSVECAdd(&player->pos, &player->vel, &limit);
        limit.y = 0.0f;
        if (PSVECMag(&limit) > (800.0f - radius)) {
            PSVECNormalize(&limit, &limit);
            PSVECScale(&limit, &limit, 800.0f - radius);
            PSVECSubtract(&limit, &player->pos, &player->vel);
            player->vel.y = 0.0f;
        }
        PSVECAdd(&player->pos, &player->vel, &player->pos);
    }
    for (i = 1; i < 10; i++) {
        lbl_1_bss_150[i - 1] = lbl_1_bss_150[i];
    }
    lbl_1_bss_150[9] = player->vel;
}

void fn_1_54A8(OMOBJ *obj)
{
    Vec dir;
    Vec limit;
    M523Player *player;
    f32 radius;
    f32 mag;

    player = obj->data;
    player->vel.x = player->vel.y = player->vel.z = 0.0f;
    switch (player->state) {
        case 1:
            PSVECSubtract(&lbl_1_data_278[0], &player->pos, &dir);
            dir.y = 0.0f;
            mag = PSVECMag(&dir);
            if (mag < 15.0f) {
                fn_1_3F68(obj, 0);
                player->state = 4;
                player->vel = dir;
            } else {
                PSVECNormalize(&dir, &dir);
                player->vel.x = 15.0f * dir.x;
                player->vel.z = 15.0f * dir.z;
            }
            player->rot.y = M523_RAD2DEG(atan2(player->vel.x, player->vel.z));
            fn_1_595C(player);
            if (player->slot == 0) {
            radius = player->radius;
        } else {
            radius = player->radius - 50.0f;
        }
        PSVECAdd(&player->pos, &player->vel, &limit);
        limit.y = 0.0f;
        if (PSVECMag(&limit) > (800.0f - radius)) {
            PSVECNormalize(&limit, &limit);
            PSVECScale(&limit, &limit, 800.0f - radius);
            PSVECSubtract(&limit, &player->pos, &player->vel);
            player->vel.y = 0.0f;
        }
            PSVECAdd(&player->pos, &player->vel, &player->pos);
            break;
        case 4:
            player->rot.y = fn_1_3368(player->rot.y, 0.0f, 15.0f);
            if (fabs(player->rot.y) <= 1.0) {
                player->unk54 = 1;
                player->state = 5;
            }
            break;
        case 5:
            if (lbl_1_bss_18 == 4) {
                player->state = 6;
                fn_1_3F68(obj, 8);
            }
            break;
    }
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_58A8(OMOBJ *obj)
{
    M523Player *player;

    player = obj->data;
    player->pos = lbl_1_bss_140[player->unk58]->pos;
    player->pos.y = 200.0f;
    player->rot.y += 4.0f;
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_595C(M523Player *player)
{
    Vec next;
    s32 i;

    for (i = 0; i < 3; i++) {
        PSVECAdd(&player->pos, &player->vel, &next);
        fn_1_34D8(&player->pos, &next, &lbl_1_data_1E4[i], 50.0f + player->radius);
        PSVECSubtract(&next, &player->pos, &player->vel);
    }
}

void fn_1_59F0(void)
{
    omVibrate(lbl_1_bss_13C->no, 60, 12, 0);
    fn_1_3F68(lbl_1_bss_13C->obj, 5);
    lbl_1_bss_13C->state = 2;
    fn_1_F34(&lbl_1_bss_13C->pos, 0x74E);
}

void fn_1_5AFC(M523Player *player)
{
    Vec v;
    f32 step;

    v.x = lbl_1_data_248[1].x + (300.0 * sin(2.9670597283903604));
    v.z = lbl_1_data_248[1].z + (300.0 * cos(2.9670597283903604));
    player->target.x = v.x;
    player->target.z = v.z;
    player->target.y = 0.0f;
    step = 628.31854f;
    v.x = v.x + ((1500.0f + (step * (f32)(player->slot - 1))) * sin(4.537856055185257));
    v.z = v.z + ((1500.0f + (step * (f32)(player->slot - 1))) * cos(4.537856055185257));
    player->pos.x = v.x;
    player->pos.z = v.z;
    player->pos.y = 0.0f;
}

void fn_1_5CB8(OMOBJ *obj)
{
    Vec dir;
    M523Player *player;
    f32 dist;
    f32 rotStep;

    player = obj->data;
    switch (player->state) {
        case 19:
            PSVECSubtract(&player->target, &player->pos, &dir);
            if (PSVECMag(&dir) < 30.0f) {
                obj->work[0] = 300;
                obj->work[1] = 0;
                player->pos = player->target;
                player->state = 20;
                player->rot.y = 170.0f;
                lbl_1_bss_14 = 1;
            } else {
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 30.0f);
                PSVECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 20:
            rotStep = 5.729578f;
            player->rot.y -= rotStep;
            player->rot.x += rotStep;
            if (player->rot.x >= (495.0f - (65.0f * (f32)(player->slot - 2)))) {
                if (player->slot >= 2) {
                    player->state = 21;
                } else if (obj->work[0] > 5) {
                    obj->work[0] -= 5;
                    if (obj->work[0] < 110 && obj->work[1] == 0) {
                        lbl_1_bss_14 = 2;
                        obj->work[1] = 1;
                    }
                } else {
                    obj->work[0] = 0;
                    player->state = 22;
                }
            }
            dist = obj->work[0];
            if (dist == 0.0f) {
                dist = 0.0f;
            }
            player->pos.x = lbl_1_data_248[1].x + (dist * sin(M523_DEG2RAD(player->rot.y)));
            player->pos.z = lbl_1_data_248[1].z + (dist * cos(M523_DEG2RAD(player->rot.y)));
            break;
        case 21:
            PSVECSubtract(&lbl_1_data_248[player->slot], &player->pos, &dir);
            if (PSVECMag(&dir) < 30.0f) {
                player->pos = lbl_1_data_248[player->slot];
                player->state = 25;
            } else {
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 30.0f);
                PSVECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 22:
            if (obj->work[0] == 0) {
                omVibrate(player->no, 90, 6, 6);
                Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
                player->seId = fn_1_F34(&player->pos, 0x74C);
            } else if (obj->work[0] == 14) {
                fn_1_9798(&player->pos);
                Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
            } else if (obj->work[0] == 74) {
                Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
            } else if (obj->work[0] == 89) {
                player->state = 25;
                Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
                Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
                HuAudFXStop(player->seId);
            }
            obj->work[0]++;
            break;
        case 25:
            obj->objFunc = fn_1_6294;
            player->rot.x = player->rot.y = 0.0f;
            Hu3DModelRotSetV(player->obj->mdlId[1], &player->rot);
            Hu3DModelRotSetV(player->obj->mdlId[2], &player->rot);
            break;
    }
    Hu3DModelPosSetV(player->obj->mdlId[1], &player->pos);
    Hu3DModelPosSetV(player->obj->mdlId[2], &player->pos);
}

void fn_1_61E0(M523Player *player)
{
    Hu3DMotionTimeSet(player->obj->mdlId[2], 0.0f);
    Hu3DModelAttrSet(player->obj->mdlId[2], 0x40000002);
    player->unk84 = 0;
    player->unk82 = 0;
    if (player->seId != -1) {
        HuAudFXStop(player->seId);
        player->seId = -1;
    }
    HuPadRumbleStop(player->padNo);
    if (player->unk8C != NULL) {
        player->unk8C->doneF = 1;
        player->unk8C = NULL;
    }
}

void fn_1_6294(OMOBJ *obj)
{
    M523Player *player;
    s16 vol;
    s16 pan;

    player = obj->data;
    fn_1_E58(&player->pos, &vol, &pan);
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
    player->prevVel = player->vel;
    player->vel.x = player->vel.y = player->vel.z = 0.0f;
    if (lbl_1_bss_18 == 2 && player->unk84 != 0 && player->state != 2) {
        Hu3DMotionTimeSet(player->obj->mdlId[2], 0.0f);
        Hu3DModelAttrSet(player->obj->mdlId[2], 0x40000002);
        player->unk84 = 0;
        player->unk82 = 0;
        if (player->seId != -1) {
            HuAudFXStop(player->seId);
            player->seId = -1;
        }
        HuPadRumbleStop(player->padNo);
        if (player->unk8C != NULL) {
            player->unk8C->doneF = 1;
            player->unk8C = NULL;
        }
        player->state = 3;
        obj->objFunc = fn_1_6800;
        return;
    }
    switch (player->state) {
        case 1:
            if (lbl_1_bss_18 == 2) {
                player->state = 3;
                obj->objFunc = fn_1_6800;
                return;
            }
            fn_1_6DA4(obj);
            break;
        case 2:
            if (lbl_1_bss_18 == 2) {
                if (lbl_1_bss_13C->state == 7) {
                    player->state = 3;
                    obj->objFunc = fn_1_6800;
                }
                return;
            }
            break;
        case 8:
            omVibrate(player->no, 90, 6, 6);
            Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
            Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
            player->state = 9;
            player->unk84 = 1;
            player->seId = fn_1_F34(&player->pos, 0x74C);
            break;
        case 9:
            if (Hu3DMotionTimeGet(obj->mdlId[2]) >= 14.0f) {
                Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
                player->unk8C = fn_1_9798(&player->pos);
                player->state = 10;
                player->unk82 = 0;
            }
            break;
        case 10:
            player->unk82++;
            if (player->unk82 == 60) {
                player->unk8C = NULL;
                Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
                player->state = 11;
            }
            if (fn_1_73D4(player) != 0) {
                player->unk82 = 0;
                omVibrate(lbl_1_bss_13C->no, 60, 12, 0);
                fn_1_3F68(lbl_1_bss_13C->obj, 5);
                lbl_1_bss_13C->state = 2;
                fn_1_F34(&lbl_1_bss_13C->pos, 0x74E);
                player->state = 2;
                lbl_1_bss_13C->unk58 = player->no;
            }
            break;
        case 11:
            if (Hu3DMotionEndCheck(obj->mdlId[2]) != 0) {
                player->state = 1;
                Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
                Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
                player->unk82 = 0;
                HuPadRumbleStop(player->padNo);
                player->unk84 = 0;
                if (player->seId != -1) {
                    HuAudFXStop(player->seId);
                    player->seId = -1;
                }
            }
            break;
        case 12:
            if (player->unk84 != 0 && lbl_1_bss_13C->unk58 == -1) {
                Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
                Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
                player->unk82 = 0;
                player->unk84 = 0;
                if (player->seId != -1) {
                    HuAudFXStop(player->seId);
                    player->seId = -1;
                }
            }
            player->unk80--;
            if (player->unk80 == 0) {
                player->state = 1;
                Hu3DMotionSet(player->hookMdl, player->hookMot);
            }
            break;
    }
    PSVECScale(&player->vel, &player->vel, 0.2f);
    PSVECScale(&player->prevVel, &player->prevVel, 0.8f);
    PSVECAdd(&player->vel, &player->prevVel, &player->vel);
}

void fn_1_6800(OMOBJ *obj)
{
    Vec dir;
    Vec limit;
    Vec diff;
    f32 mag;
    f32 sq;
    f32 len;
    f32 radius;
    M523Player *player;
    s32 i;

    player = obj->data;
    player->stkX = player->stkY = 0;
    player->vel.x = player->vel.y = player->vel.z = 0.0f;
    if (player->unk54 != 0) {
        player->state = 5;
        if (lbl_1_bss_1C == 0) {
            obj->work[0] = (3 - player->slot) * 20;
            obj->objFunc = fn_1_7898;
        } else {
            obj->objFunc = fn_1_76E4;
        }
        return;
    }
    PSVECSubtract(&player->target, &player->pos, &dir);
    dir.y = 0.0f;
    if (PSVECMag(&dir) < 15.0f) {
        player->unk54 = 1;
        player->vel = dir;
    } else {
        PSVECNormalize(&dir, &dir);
        player->stkX = 56.0f * dir.x;
        player->stkY = 56.0f * dir.z;
        sq = (player->stkX * player->stkX) + (player->stkY * player->stkY);
        len = sqrtf(sq);
        mag = len;
        player->vel.x = 0.26785713f * player->stkX;
        player->vel.z = 0.26785713f * player->stkY;
        player->vel.y = 0.0f;
    }
    if (player->slot == 0) {
        radius = player->radius;
    } else {
        radius = player->radius - 50.0f;
    }
    PSVECAdd(&player->pos, &player->vel, &limit);
    limit.y = 0.0f;
    if (PSVECMag(&limit) > (800.0f - radius)) {
        PSVECNormalize(&limit, &limit);
        PSVECScale(&limit, &limit, 800.0f - radius);
        PSVECSubtract(&limit, &player->pos, &player->vel);
        player->vel.y = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_140[i]->prevPos = lbl_1_bss_140[i]->pos;
    }
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_427C(player);
    Hu3DModelPosSetV(player->obj->mdlId[1], &player->pos);
    Hu3DModelRotSetV(player->obj->mdlId[1], &player->rot);
    Hu3DModelPosSetV(player->obj->mdlId[2], &player->pos);
    Hu3DModelRotSetV(player->obj->mdlId[2], &player->rot);
}

void fn_1_6DA4(OMOBJ *obj)
{
    M523Player *player;
    f32 mag;

    player = obj->data;
    if (fn_1_7358(player) != 0) {
        player->unk82 = 0;
        player->state = 8;
        return;
    }
    if (player->type != 0) {
        mag = fn_1_8DF0(player);
    } else {
        mag = fn_1_43A4(player);
    }
    if (mag > 30.0f) {
        player->stkX = (f32)(player->stkX * 30) / mag;
        player->stkY = (f32)(player->stkY * 30) / mag;
        mag = 30.0f;
    }
    if (mag >= 15.0f) {
        player->vel.x = 1.6666666f * player->stkX;
        player->vel.z = 1.6666666f * player->stkY;
        return;
    }
    if (mag > 0.0f) {
        player->vel.x = 0.16666667f * player->stkX;
        player->vel.z = 0.16666667f * player->stkY;
    }
}

void fn_1_7198(M523Player *player)
{
    player->unk80 = 40;
    Hu3DMotionSet(player->hookMdl, player->hookMot98);
    omVibrate(player->no, 12, 12, 0);
    player->unkA2 = 0;
    if (player->state != 12) {
        player->state = 12;
        if (player->unk8C != NULL) {
            player->unk8C->doneF = 1;
            player->unk8C = NULL;
        }
        fn_1_4700(player);
    }
}

s32 fn_1_7358(M523Player *player)
{
    s32 result;

    result = 0;
    if (player->type != 0) {
        result = fn_1_90EC(player);
    } else if (HuPadBtnDown[player->padNo] & 0x100) {
        result = 1;
    }
    return result;
}

s32 fn_1_73D4(M523Player *player)
{
    Vec diff;

    if (lbl_1_bss_13C->state != 1) {
        return 0;
    }
    if (lbl_1_bss_18 == 2) {
        return 0;
    }
    PSVECSubtract(&lbl_1_bss_13C->pos, &player->pos, &diff);
    diff.y = 0.0f;
    if (PSVECMag(&diff) < 100.0f) {
        return 1;
    }
    return 0;
}

void fn_1_7488(void)
{
    Vec d0;
    Vec d1;
    s16 order[3];
    M523Player *others[2];
    f32 mag;
    s16 n;
    s32 i;

    for (i = 0; i < 3; i++) {
        order[i] = -1;
    }
    order[0] = lbl_1_bss_13C->unk58;
    n = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_140[i]->slot != 0 && i != lbl_1_bss_13C->unk58) {
            others[n++] = lbl_1_bss_140[i];
        }
    }
    PSVECSubtract(&others[0]->pos, &lbl_1_data_2A8[1], &d0);
    PSVECSubtract(&others[1]->pos, &lbl_1_data_2A8[1], &d1);
    mag = PSVECMag(&d1);
    if (PSVECMag(&d0) < mag) {
        order[1] = others[0]->no;
        order[2] = others[1]->no;
    } else {
        order[1] = others[1]->no;
        order[2] = others[0]->no;
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_140[order[i]]->target = lbl_1_data_2A8[i];
    }
}

void fn_1_7654(void)
{
    M523Player *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_140[i];
        if (player->slot != 0) {
            lbl_1_bss_140[i]->target = lbl_1_data_278[player->slot];
        }
    }
}

void fn_1_76E4(OMOBJ *obj)
{
    M523Player *player;

    player = obj->data;
    if (lbl_1_bss_18 == 4) {
        switch (player->state) {
            case 5:
                fn_1_3F68(obj, 9);
                Hu3DMotionSet(player->hookMdl, player->hookMot96);
                Hu3DModelAttrReset(player->hookMdl, 0x40000001);
                player->state = 6;
                fn_1_F34(&player->pos, 0x74F);
                return;
            case 6:
                if (Hu3DMotionEndCheck(player->hookMdl) != 0) {
                    fn_1_3F68(obj, 8);
                    player->state = 0;
                }
                break;
            case 0:
                break;
        }
    }
}

void fn_1_7898(OMOBJ *obj)
{
    Vec next;
    M523Player *player;

    player = obj->data;
    if (lbl_1_bss_18 == 4 && (obj->work[0] == 0 || (obj->work[0]--, obj->work[0] == 0))) {
        switch (player->state) {
            case 0:
                break;
            case 5:
                fn_1_3F68(obj, 9);
                Hu3DMotionSet(player->hookMdl, player->hookMot94);
                Hu3DModelAttrReset(player->hookMdl, 0x40000001);
                player->state = 13;
                omVibrate(player->no, 60, 12, 0);
                fn_1_F34(&player->pos, 0x750);
                obj->work[1] = 0;
                return;
            case 13:
                if (Hu3DMotionTimeGet(player->hookMdl) >= 49.0f) {
                    Hu3DModelObjPosGet(player->hookMdl, lbl_1_data_350, &player->pos);
                    omResetStatBit(obj, 0x100);
                    Hu3DModelHookReset(player->hookMdl);
                    player->state = 6;
                    player->vel.x = player->vel.y = player->vel.z = 0.0f;
                    fn_1_3F68(obj, 10);
                    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
                    obj->work[1] = 0;
                    return;
                }
                break;
            case 6:
                obj->work[1]++;
                player->vel.y = 1000.0 * sin(M523_DEG2RAD(2.8f * (f32)obj->work[1]));
                player->vel.z += 3.5f;
                PSVECAdd(&player->pos, &player->vel, &next);
                if (next.y < 0.0f) {
                    fn_1_3F68(obj, 7);
                    player->vel.x = player->vel.y = player->vel.z = 0.0f;
                    next.y = 0.0f;
                    player->state = 0;
                }
                omSetTra(obj, next.x, next.y, next.z);
                break;
        }
    }
}

void fn_1_7C84(OMOBJ *obj)
{
    s32 hit[4][4];
    Vec diff;
    Vec relVel;
    Vec limit;
    M523Player *player;
    M523Player *other;
    f32 radius;
    f32 dist;
    f32 dot;
    s32 i;
    s32 j;

    if (lbl_1_bss_18 == 2) {
        omDelObjEx(lbl_1_bss_E4, obj);
        return;
    }
    if (lbl_1_bss_13C->state != 2) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                hit[i][j] = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_140[i];
            if (player != lbl_1_bss_13C) {
                if (player->slot == 0) {
                    radius = player->radius;
                } else {
                    radius = player->radius - 50.0f;
                }
                PSVECAdd(&player->pos, &player->vel, &limit);
                limit.y = 0.0f;
                if (PSVECMag(&limit) > (800.0f - radius)) {
                    PSVECNormalize(&limit, &limit);
                    PSVECScale(&limit, &limit, 800.0f - radius);
                    PSVECSubtract(&limit, &player->pos, &player->vel);
                    player->vel.y = 0.0f;
                }
                PSVECAdd(&player->pos, &player->vel, &player->pos);
                for (j = 0; j < 4; j++) {
                    other = lbl_1_bss_140[j];
                    if (player != other && other != lbl_1_bss_13C) {
                        PSVECSubtract(&player->pos, &other->pos, &diff);
                        dist = PSVECMag(&diff);
                        if (!(dist > (player->radius + other->radius))) {
                            PSVECSubtract(&player->vel, &other->vel, &relVel);
                            PSVECNormalize(&diff, &diff);
                            dot = PSVECDotProduct(&relVel, &diff);
                            player->vel.x = player->vel.x + (-1.800000011920929 * (f64)(diff.x * dot) * 0.5);
                            player->vel.y = player->vel.y + (-1.800000011920929 * (f64)(diff.y * dot) * 0.5);
                            player->vel.z = player->vel.z + (-1.800000011920929 * (f64)(diff.z * dot) * 0.5);
                            other->vel.x = other->vel.x + (1.800000011920929 * (f64)(diff.x * dot) * 0.5);
                            other->vel.y = other->vel.y + (1.800000011920929 * (f64)(diff.y * dot) * 0.5);
                            other->vel.z = other->vel.z + (1.800000011920929 * (f64)(diff.z * dot) * 0.5);
                            hit[i][j] = 1;
                            fn_1_7198(lbl_1_bss_140[i]);
                            fn_1_7198(lbl_1_bss_140[j]);
                            PSVECScale(&diff, &diff, 1.0f + (player->radius + other->radius));
                            PSVECAdd(&other->pos, &diff, &player->pos);
                        }
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_140[i]->slot != 0) {
                player = lbl_1_bss_140[i];
                Hu3DModelPosSetV(player->obj->mdlId[1], &player->pos);
                Hu3DModelRotSetV(player->obj->mdlId[1], &player->rot);
                Hu3DModelPosSetV(player->obj->mdlId[2], &player->pos);
                Hu3DModelRotSetV(player->obj->mdlId[2], &player->rot);
            }
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (hit[i][j] == 1) {
                    PSVECAdd(&lbl_1_bss_140[i]->pos, &lbl_1_bss_140[j]->pos, &diff);
                    PSVECScale(&diff, &diff, 0.5f);
                    fn_1_4590(&diff);
                }
            }
        }
    }
}

f32 fn_1_85A8(M523Player *player)
{
    s32 chance[4] = { 0, 0, 35, 25 };
    Vec diff;
    f32 sq;
    f32 len;
    s16 target;

    player->stkX = player->stkY = 0;
    PSVECSubtract(&player->unkA4, &player->pos, &diff);
    diff.y = 0.0f;
    if (PSVECMag(&diff) < 15.0f) {
        player->unkA2 = 0;
    }
    switch (player->unkA2) {
        case 0:
            fn_1_8874(player);
            player->unkA2 = 1;
            player->unk9C = 100;
        case 1:
            if (player->dif >= 2 && (target = fn_1_8D14(player)) != -1 && (s32)frandmod(100) <= chance[player->dif]) {
                if (player->dif <= 2) {
                    player->unkA2 = 0;
                } else {
                    fn_1_8A80(player, target);
                }
            } else {
                player->unk9C--;
                if (player->unk9C == 0) {
                    player->unkA2 = 0;
                }
                fn_1_8B60(player, 1, 15.0f);
            }
            break;
    }
    sq = (player->stkX * player->stkX) + (player->stkY * player->stkY);
    len = sqrtf(sq);
    return len;
}

void fn_1_8874(M523Player *player)
{
    Vec diff;
    f32 r;
    f32 ang;
    s32 i;
    s32 bad;
    s32 n;

    n = 0;
    do {
        bad = 0;
        n++;
        if (player->dif == 0) {
            r = 800.0f - player->radius;
        } else {
            r = (s32)frandmod((s32)(800.0f - player->radius));
        }
        ang = (s32)frandmod(360);
        player->unkA4.x = r * cos(M523_DEG2RAD(ang));
        player->unkA4.z = r * sin(M523_DEG2RAD(ang));
        player->unkA4.y = 0.0f;
        for (i = 0; i < 3; i++) {
            PSVECSubtract(&player->unkA4, &lbl_1_data_1E4[i], &diff);
            if (PSVECMag(&diff) < (50.0f + player->radius)) {
                bad = 1;
            }
        }
        PSVECSubtract(&player->pos, &player->unkA4, &diff);
        if (PSVECMag(&diff) < 300.0f && n <= 10) {
            bad = 1;
        }
    } while (bad != 0);
}

void fn_1_8A80(M523Player *player, s16 target)
{
    Vec diff;
    M523Player *other;

    other = lbl_1_bss_140[target];
    PSVECSubtract(&player->pos, &other->pos, &diff);
    PSVECScale(&diff, &diff, 200.0f);
    PSVECAdd(&player->pos, &diff, &player->unkA4);
    fn_1_41F8(&player->unkA4, player->radius);
}

void fn_1_8B60(M523Player *player, s32 flag, f32 step)
{
    Vec dir;
    f32 ang;
    f32 target;
    f32 delta;

    if (flag != 0) {
        ang = player->rot.y;
        target = fn_1_C88(&player->pos, &player->unkA4);
        delta = fn_1_CEC(ang, target);
        if (fabs(delta) < 15.0) {
            ang = ang + delta;
        } else if (delta < 0.0f) {
            ang = ang - 15.0f;
        } else {
            ang += 15.0f;
        }
        dir.x = sin(M523_DEG2RAD(ang));
        dir.z = cos(M523_DEG2RAD(ang));
        dir.y = 0.0f;
    } else {
        PSVECNormalize(&dir, &dir);
    }
    player->stkX = 56.0f * dir.x;
    player->stkY = 56.0f * dir.z;
}

s16 fn_1_8D14(M523Player *player)
{
    Vec closest;
    M523Player *other;
    f32 dist;
    s16 found;
    s32 i;

    found = -1;
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_140[i];
        if (other != player && other->unk84 != 0) {
            dist = fn_1_D58(&other->pos, &player->pos, &player->unkA4, &closest);
            if (dist < 0.0f) {
                continue;
            }
            if (dist < 100.0f) {
                found = i;
                break;
            }
        }
    }
    return found;
}

f32 fn_1_8DF0(M523Player *player)
{
    Vec diff;
    f32 sq;
    f32 len;

    switch (player->unkA2) {
        case 1:
            if (player->no == fn_1_9218()) {
                fn_1_9440(player);
                player->unkA2 = 2;
            }
            break;
        case 2:
            fn_1_9440(player);
            break;
        case 0:
            if (player->unk9C == 0) {
                fn_1_92F4(player);
                player->unkA2 = 1;
                break;
            }
            player->unk9C--;
            return 0.0f;
    }
    PSVECSubtract(&player->unkA4, &player->pos, &diff);
    diff.y = 0.0f;
    if (PSVECMag(&diff) < 50.0f) {
        player->unkA2 = 0;
        if (player->dif == 0) {
            player->unk9C = frandmod(30) + 45;
        } else if (player->dif == 1) {
            player->unk9C = frandmod(30) + 15;
        } else {
            player->unk9C = 0;
        }
        return 0.0f;
    }
    PSVECNormalize(&diff, &diff);
    player->stkX = 56.0f * diff.x;
    player->stkY = 56.0f * diff.z;
    sq = (player->stkX * player->stkX) + (player->stkY * player->stkY);
    len = sqrtf(sq);
    return len;
}

s32 fn_1_90EC(M523Player *player)
{
    Vec diff;
    s32 chance[4] = { 10, 15, 20, 20 };

    PSVECSubtract(&lbl_1_bss_13C->pos, &player->pos, &diff);
    diff.y = 0.0f;
    if (PSVECMag(&diff) < 100.0f) {
        if ((s32)frandmod(100) < chance[player->dif]) {
            if (player->dif <= 2) {
                return 1;
            }
            PSVECSubtract(&player->unkA4, &player->pos, &diff);
            if (PSVECMag(&diff) < 50.0f) {
                return 1;
            }
        } else if ((s32)frandmod(100) < chance[player->dif]) {
            return 1;
        }
    }
    return 0;
}

s16 fn_1_9218(void)
{
    Vec diff;
    f32 best;
    s16 idx;
    s32 i;

    best = 9999.9f;
    idx = -1;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_140[i] != lbl_1_bss_13C) {
            PSVECSubtract(&lbl_1_bss_13C->pos, &lbl_1_bss_140[i]->pos, &diff);
            if (PSVECMag(&diff) < best) {
                best = PSVECMag(&diff);
                idx = i;
            }
        }
    }
    return idx;
}

void fn_1_92F4(M523Player *player)
{
    Vec diff;
    f32 ang;
    f32 r;
    s32 bad;

    do {
        bad = 0;
        r = (800.0f - player->radius) - 5.0f;
        ang = (s32)frandmod(360);
        player->unkA4.x = r * cos(M523_DEG2RAD(ang));
        player->unkA4.z = r * sin(M523_DEG2RAD(ang));
        player->unkA4.y = 0.0f;
        PSVECSubtract(&player->pos, &player->unkA4, &diff);
        if (PSVECMag(&diff) < 200.0f) {
            bad = 1;
        }
    } while (bad != 0);
}

void fn_1_9440(M523Player *player)
{
    Vec sum;
    f32 radius;
    s32 i;

    if (player->dif < 2) {
        player->unkA4 = lbl_1_bss_13C->pos;
    } else {
        sum.x = sum.y = sum.z = 0.0f;
        for (i = 0; i < 10; i++) {
            PSVECAdd(&sum, &lbl_1_bss_150[i], &sum);
        }
        PSVECAdd(&sum, &lbl_1_bss_13C->pos, &player->unkA4);
    }
    radius = player->radius - 50.0f;
    if (PSVECMag(&player->unkA4) > (800.0f - radius)) {
        PSVECNormalize(&player->unkA4, &player->unkA4);
        PSVECScale(&player->unkA4, &player->unkA4, 800.0f - radius);
    }
}

void fn_1_9574(void)
{
    HU3DMODELID mdl;

    lbl_1_bss_10C.next = &lbl_1_bss_E8;
    lbl_1_bss_10C.prev = NULL;
    lbl_1_bss_10C.index = 0;
    lbl_1_bss_10C.mdlId = -1;
    lbl_1_bss_E8.next = NULL;
    lbl_1_bss_E8.prev = &lbl_1_bss_10C;
    lbl_1_bss_E8.mdlId = -1;
    mdl = Hu3DHookFuncCreate(fn_1_9978);
    Hu3DModelLayerSet(mdl, 1);
}

void fn_1_962C(OMOBJ *obj)
{
    M523Fx *fx;

    fx = obj->data;
    switch (fx->state) {
        case 0:
            if (fx->doneF != 0 || Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
                Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                fx->state = 1;
                fx->timer = 180;
                return;
            }
            return;
        case 1:
            fx->timer--;
            if (fx->timer <= 0) {
                fx->state = 2;
                return;
            }
            break;
        case 2:
            fx->timer++;
            Hu3DModelTPLvlSet(obj->mdlId[0], 1.0f - (0.02f * fx->timer));
            if (fx->timer >= 50) {
                fx->state = 3;
                return;
            }
            break;
        case 3:
            fn_1_98E8(fx);
            Hu3DModelKill(obj->mdlId[0]);
            omDelObjEx(lbl_1_bss_E4, obj);
            break;
    }
}

M523Fx *fn_1_9798(Vec *pos)
{
    M523Fx *fx;
    M523Fx *list;
    OMOBJ *obj;
    HU3DMODELID mdl;

    obj = omAddObjEx(lbl_1_bss_E4, 0x1200, 1, 0, -1, fn_1_962C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M523Fx), 0x10000000);
    fx = obj->data;
    fx->state = 0;
    fx->doneF = 0;
    list = &lbl_1_bss_E8;
    list->prev->next = fx;
    fx->prev = list->prev;
    fx->next = list;
    list->prev = fx;
    fx->index = fx->prev->index + 1;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x510013, 0x10000000, HEAP_MODEL));
    fx->mdlId = mdl;
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x400000);
    omSetTra(obj, 5000.0f, 0.0f, 0.0f);
    fx->pos = *pos;
    fx->pos.y = 0.0f;
    return fx;
}

void fn_1_98E8(M523Fx *fx)
{
    fx->next->prev = fx->prev;
    fx->prev->next = fx->next;
    fn_1_992C();
}

void fn_1_992C(void)
{
    M523Fx *node;
    s16 i;

    i = 0;
    node = &lbl_1_bss_10C;
    while (node->next != NULL) {
        node->index = i++;
        node = node->next;
    }
}

void fn_1_9978(HU3DMODEL *modelP, Mtx *mtx)
{
    HU3DMODEL *model;
    Mtx tmp;
    M523Fx *node;

    Hu3DModelObjDrawInit();
    node = &lbl_1_bss_10C;
    while (node->next != NULL) {
        if (node->mdlId != -1) {
            model = &Hu3DData[node->mdlId];
            PSMTXTrans(tmp, node->pos.x, node->pos.y, node->pos.z);
            PSMTXConcat(*mtx, tmp, tmp);
            Hu3DModelObjDraw(node->mdlId, lbl_1_data_394, tmp);
        }
        node = node->next;
    }
}

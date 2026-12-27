#include "REL/m530Dll.h"
#include "math.h"

s32 lbl_1_data_390[3] = { 3, 4, 5 };

void fn_1_8848(void);
void fn_1_88FC(OMOBJ *obj);
void fn_1_8958(OMOBJ *obj);
void fn_1_8C30(OMOBJ *obj);
s32 fn_1_8E2C(M530Player *player, Vec *pos);
s32 fn_1_8ED8(Vec *vec);
void fn_1_8F64(OMOBJ *obj);
void fn_1_916C(OMOBJ *obj);
void fn_1_91F8(OMOBJ *obj);
void fn_1_92E8(OMOBJ *obj);
void fn_1_9384(OMOBJ *obj);
void fn_1_9388(OMOBJ *obj);
void fn_1_9460(OMOBJ *obj);
void fn_1_95B0(OMOBJ *obj);
void fn_1_96B0(OMOBJ *obj);
s32 fn_1_96F8(OMOBJ *obj);

void fn_1_8848(void)
{
    OMOBJ *obj;
    s16 mdl;

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x580007, 0x10000000, HEAP_MODEL));
    obj = omAddObjEx(lbl_1_bss_B8, 0x3000, 1, 0, -1, fn_1_88FC);
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 1);
    omSetTra(obj, 0.0f, 100.0f, lbl_1_data_348[0].z);
}

void fn_1_88FC(OMOBJ *obj)
{
    if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_B8, obj);
    }
}

void fn_1_8958(OMOBJ *obj)
{
    M530Player *player;
    s16 vol;
    s16 pan;

    player = obj->data;
    fn_1_1A50(&player->pos, &vol, &pan);
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
    if (MgSeqModeGet() == 6) {
        CharModelAttrReset(player->charNo, 1);
        player->timer = 0;
        player->state = 3;
        obj->objFunc = fn_1_916C;
        return;
    }
    if (MgSeqModeGet() == 5) {
        switch (player->state) {
            case 1:
                if (player->timer == 0) {
                    omVibrate(player->no, 12, 12, 0);
                    fn_1_10E8(obj, 8);
                }
                player->timer++;
                if (CharMotionEndCheck(player->charNo) != 0) {
                    player->timer = 0;
                    fn_1_10E8(obj, 3);
                    player->state = 0;
                }
                break;
            case 2:
                if (player->timer == 0) {
                    fn_1_10E8(obj, 3);
                }
                player->timer++;
                if ((player->timer % 2) != 0) {
                    CharModelAttrSet(player->charNo, 1);
                } else {
                    CharModelAttrReset(player->charNo, 1);
                }
                if (player->timer == 30) {
                    player->timer = 0;
                    player->state = 0;
                }
                break;
        }
        player->move.x = 0.0f;
        player->move.y = 0.0f;
        player->move.z = 0.0f;
        if (player->type != 0) {
            fn_1_9388(obj);
        } else if (fn_1_342C(player->padNo) >= 10.0f) {
            player->move.x = 0.26785713f * HuPadStkX[player->padNo];
            player->move.z = 0.26785713f * -HuPadStkY[player->padNo];
        }
        fn_1_8C30(obj);
        omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
        omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    }
}

void fn_1_8C30(OMOBJ *obj)
{
    M530Player *player;
    Vec next;
    s32 motion;

    player = obj->data;
    if (player->state != 1) {
        if (fabs(player->move.x) > 7.5 || fabs(player->move.z) > 7.5) {
            motion = 2;
        } else if (PSVECMag(&player->move) == 0.0f) {
            motion = 0;
        } else {
            motion = 1;
        }
        if (motion != player->moveState) {
            fn_1_10E8(obj, lbl_1_data_390[motion]);
        }
        if (PSVECMag(&player->move) != 0.0f) {
            player->angle = M530_RAD2DEG(atan2(player->move.x, player->move.z));
            PSVECAdd(&player->pos, &player->move, &next);
            fn_1_8E2C(player, &next);
            fn_1_8ED8(&next);
            player->pos = next;
        }
        if (player->state != 2) {
            fn_1_8F64(obj);
        }
        player->rot.y = fn_1_3FF4(player->rot.y, player->angle, 30.0f);
    }
}

s32 fn_1_8E2C(M530Player *player, Vec *pos)
{
    s32 i;
    M530Player *other;

    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_40[i]->data;
        if (player != other && other->side != 0 && fn_1_4164(&player->pos, pos, &other->pos, 120.0f) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_8ED8(Vec *vec)
{
    register f32 mag;

    mag = PSVECMag(vec);
    if (mag <= 550.0f) {
        return 0;
    }
    PSVECNormalize(vec, vec);
    PSVECScale(vec, vec, 550.0f);
    return 1;
}

void fn_1_8F64(OMOBJ *obj)
{
    M530Player *player;
    Vec pos;
    s32 idx;

    player = obj->data;
    idx = fn_1_65D4(&player->pos, 100.0f);
    if (idx != -1 && lbl_1_bss_DC[idx].state == 5) {
        if (lbl_1_bss_DC[idx].sub == 4) {
            if (lbl_1_bss_DC[idx].type == 0) {
                fn_1_1B78(&player->pos, 0x79D);
                lbl_1_bss_4C[player->team].score += 1;
            } else {
                fn_1_1B78(&player->pos, 0x79E);
                lbl_1_bss_4C[player->team].score += 3;
            }
            omVibrate(player->no, 12, 6, 6);
            Hu3DModelObjPosGet(obj->mdlId[0], player->hookName, &pos);
            CharEffectCoinGlowCreate(lbl_1_data_6C.no, &pos);
            fn_1_1648(player->team);
            fn_1_694C(idx);
            return;
        } else if (lbl_1_bss_DC[idx].sub == 6) {
            fn_1_1B78(&player->pos, 0x79F);
            player->state = 1;
            player->timer = 0;
            fn_1_694C(idx);
            return;
        }
    }
    idx = fn_1_645C(&player->pos, 60.0f);
    if (idx != -1 && lbl_1_bss_DC[idx].state == 7) {
        fn_1_1B78(&player->pos, 0x79F);
        player->state = 1;
        player->timer = 0;
        fn_1_6980(idx);
        return;
    }
}

void fn_1_916C(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->timer == 0) {
        CharModelHookDustCreate(player->charNo, player->hookName);
        fn_1_10E8(obj, 0);
    }
    player->timer++;
    if (player->timer == 60) {
        player->timer = 0;
        player->state = 4;
        obj->objFunc = fn_1_91F8;
    }
}

void fn_1_91F8(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->timer++ == 0) {
        fn_1_10E8(obj, 2);
        player->slide = 1;
        player->slideTarget = lbl_1_data_360[player->team];
        player->slideSpeed = 7.5f;
        return;
    }
    if (fn_1_96F8(obj) != 0) {
        player->timer = 0;
        player->state = 5;
        obj->objFunc = fn_1_92E8;
    }
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_92E8(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    player->rot.y = fn_1_3FF4(player->rot.y, 0.0f, 30.0f);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    if ((s32)player->rot.y == 0) {
        fn_1_10E8(obj, 0);
        obj->objFunc = fn_1_9384;
    }
}

void fn_1_9384(OMOBJ *obj)
{
}

void fn_1_9388(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->target != -1) {
        if (lbl_1_bss_DC[player->target].state < 2) {
            player->aiMode = 0;
        }
        if (lbl_1_bss_DC[player->target].state >= 6) {
            player->aiMode = 0;
        }
    }
    switch (player->aiMode) {
        case 0:
            fn_1_9460(obj);
            break;
        case 1:
            fn_1_95B0(obj);
            break;
        case 2:
            fn_1_96B0(obj);
            break;
    }
}

void fn_1_9460(OMOBJ *obj)
{
    M530Player *player = obj->data;
    Vec diff;
    s32 delay[4] = { 120, 60, 40, 30 };
    s32 idx;
    s32 partner;
    M530Player *other;

    if (player->aiTimer++ > delay[player->dif]
        && (partner = lbl_1_bss_4C[player->team ^ 1].member1, other = lbl_1_bss_40[partner]->data,
            idx = fn_1_6C50(player->dif, other->target), idx != -1)) {
        {
            player->aiTimer = 0;
            player->target = idx;
            player->targetPos = lbl_1_bss_DC[idx].pos;
            player->targetPos.y = 0.0f;
            PSVECSubtract(&player->targetPos, &player->pos, &diff);
            if ((s32)PSVECMag(&diff) == 0) {
                player->aiMode = 2;
                return;
            }
            player->aiMode = 1;
        }
    }
}

void fn_1_95B0(OMOBJ *obj)
{
    M530Player *player;
    Vec dir;
    f32 dist;

    player = obj->data;
    PSVECSubtract(&player->targetPos, &player->pos, &dir);
    dist = PSVECMag(&dir);
    if ((s32)dist == 0) {
        player->aiMode = 2;
        return;
    }
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, 15.0f);
    if (PSVECMag(&dir) > dist) {
        player->move.x = 0.0f;
        player->move.y = 0.0f;
        player->move.z = 0.0f;
        return;
    }
    player->move = dir;
}

void fn_1_96B0(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (lbl_1_bss_DC[player->target].state == 0) {
        player->target = -1;
        player->aiMode = 0;
    }
}

s32 fn_1_96F8(OMOBJ *obj)
{
    M530Player *player;
    M530Player *other;
    Vec next;
    Vec diff;
    f32 dist;
    s32 i;

    player = obj->data;
    PSVECSubtract(&player->slideTarget, &player->pos, &diff);
    dist = PSVECMag(&diff);
    if (dist == 0.0f) {
        return 1;
    }
    PSVECNormalize(&diff, &diff);
    PSVECScale(&diff, &diff, player->slideSpeed);
    if (PSVECMag(&diff) > dist) {
        player->pos = player->slideTarget;
        player->slide = 0;
        return 1;
    }
    PSVECAdd(&player->pos, &diff, &next);
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_40[i]->data;
        if (player == other || other->side == 0 || fn_1_4164(&player->pos, &next, &other->pos, 120.0f) == 0) {
            continue;
        }
        break;
    }
    player->pos = next;
    player->rot.y = M530_RAD2DEG(atan2(diff.x, diff.z));
    return 0;
}

#ifdef TARGET_PC
#include "port/ws_overrides.h"
#endif
#include "REL/m530Dll.h"
#include "math.h"

void fn_1_6D7C(OMOBJ *obj);
void fn_1_6F90(OMOBJ *obj);
void fn_1_6FFC(OMOBJ *obj);
void fn_1_7224(OMOBJ *obj);
void fn_1_7304(OMOBJ *obj);
void fn_1_74B0(OMOBJ *obj);
void fn_1_7674(OMOBJ *obj);
void fn_1_7748(OMOBJ *obj);
void fn_1_7900(OMOBJ *obj);
void fn_1_79D8(OMOBJ *obj);
void fn_1_7AFC(OMOBJ *obj);
void fn_1_7BEC(OMOBJ *obj);
void fn_1_7DD0(OMOBJ *obj);
void fn_1_7FF4(OMOBJ *obj);
s32 fn_1_80C4(Vec *a, Vec *b);
s32 fn_1_81DC(Vec *pos);
void fn_1_825C(OMOBJ *obj);
void fn_1_8398(Vec *cursor, Vec *out);
void fn_1_8434(OMOBJ *obj);
void fn_1_85D4(OMOBJ *obj);
void fn_1_86DC(OMOBJ *obj);
void fn_1_87FC(OMOBJ *obj);

Vec lbl_1_data_2E8[2] = {
    { -450.0f, 0.0f, 550.0f },
    { 450.0f, 0.0f, 550.0f },
};
Vec lbl_1_data_300 = { 0.0f, 570.0f, -100.0f };
u32 lbl_1_data_30C[2] = { 0x58000D, 0x58000E };
Vec lbl_1_data_314[2] = {
    { 243.0f, 143.0f, 0.0f },
    { 333.0f, 143.0f, 0.0f },
};
s32 lbl_1_data_32C[2] = { 0x58000A, 0x58000B };
char lbl_1_data_334[12] = "itemhook_b";
s32 lbl_1_data_340[2] = { 0x580008, 0x580009 };
Vec lbl_1_data_348[2] = {
    { -1700.0f, 0.0f, 245.0f },
    { 1700.0f, 0.0f, 245.0f },
};
Vec lbl_1_data_360[2] = {
    { -200.0f, 0.0f, 245.0f },
    { 200.0f, 0.0f, 245.0f },
};
Vec lbl_1_data_378[2] = {
    { 0.0f, 90.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
};

Vec lbl_1_bss_D0;
M530Fruit lbl_1_bss_DC[21];

void fn_1_6D7C(OMOBJ *obj)
{
    M530Player *player;
    s16 team;
    s16 mdl;
    s16 hookMdl;

    player = obj->data;
    team = player->team;
    mdl = CharModelMotListCreate(player->charNo, 2, lbl_1_data_C0, obj->mtnId);
    obj->mdlId[0] = mdl;
    player->pos = lbl_1_data_2E8[team];
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelShadowSet(mdl);
    CharMotionSet(player->charNo, obj->mtnId[10]);
    CharMotionSpeedSet(player->charNo, 2.4444444f);
    Hu3DSubMotionSet(mdl, obj->mtnId[9], 0.0f);
    Hu3DMotionShiftSpeedSet(mdl, 2.4444444f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x58000C, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = mdl;
    player->hookName = CharModelItemHookGet(player->charNo, 2, 1);
    Hu3DModelHookSet(obj->mdlId[0], player->hookName, mdl);
    Hu3DMotionSpeedSet(mdl, 2.4444444f);
    player->cursor = lbl_1_data_314[team];
    hookMdl = espEntry(lbl_1_data_30C[team], 0x100, 0);
    espDrawNoSet(hookMdl, 0);
    espPosSet(hookMdl, player->cursor.x, player->cursor.y);
    espDispOff(hookMdl);
#ifdef TARGET_PC
    espWsSet(hookMdl, PORT_WSA_CENTRE);   /* 16:9: the aiming cursor belongs to a 3D point (Hu3D2Dto3D) and moves over the picture: never anchored to an edge */
#endif
    player->espId = hookMdl;
    fn_1_8398(&player->cursor, &player->cursorPos);
    fn_1_825C(obj);
    fn_1_7304(obj);
    player->target = -1;
    player->aiMode = 0;
    player->aiTimer = 0;
    obj->objFunc = fn_1_6F90;
}

void fn_1_6F90(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->state == 1) {
        fn_1_74B0(obj);
        player->timer = 0;
        player->state = 2;
        obj->objFunc = fn_1_6FFC;
    }
    fn_1_7224(obj);
}

void fn_1_6FFC(OMOBJ *obj)
{
    M530Player *player;
    s16 vol;
    s16 pan;
    s32 no;

    player = obj->data;
    no = player->no;
    fn_1_1A50(&player->pos, &vol, &pan);
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
    fn_1_8398(&player->cursor, &player->cursorPos);
    if (MgSeqModeGet() == 6) {
        player->timer = 0;
        obj->objFunc = fn_1_7674;
        return;
    }
    fn_1_7224(obj);
    if (MgSeqModeGet() == 5) {
        if (player->type != 0) {
            fn_1_7900(obj);
        } else {
            player->cursor.x += 0.125f * HuPadStkX[player->padNo];
            player->cursor.y -= 0.125f * HuPadStkY[player->padNo];
        }
        if (player->cursor.x < 90.0f) {
            player->cursor.x = 90.0f;
        }
        if (player->cursor.x > 490.0f) {
            player->cursor.x = 490.0f;
        }
        if (player->cursor.y < 50.0f) {
            player->cursor.y = 50.0f;
        }
        if (player->cursor.y > 214.0f) {
            player->cursor.y = 214.0f;
        }
        espPosSet(player->espId, player->cursor.x, player->cursor.y);
        fn_1_825C(obj);
    }
}

void fn_1_7224(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    switch (player->state) {
        case 0:
            if (CharMotionEndCheck(player->charNo) != 0) {
                player->state = 1;
            }
            break;
        case 1:
            if (player->type == 0 && MgSeqModeGet() == 5 && (HuPadBtnDown[player->padNo] & 0x100) != 0) {
                fn_1_74B0(obj);
            }
            break;
        case 2:
            if (CharMotionEndCheck(player->charNo) != 0) {
                fn_1_7304(obj);
                player->state = 0;
            }
            break;
    }
}

void fn_1_7304(OMOBJ *obj)
{
    M530Player *player;
    M530Shot *shot;
    OMOBJ *shotObj;
    s16 mdl;

    player = obj->data;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_32C[player->team], 0x10000000, HEAP_MODEL));
    shotObj = omAddObjEx(lbl_1_bss_B8, 0x2000, 1, 0, -1, fn_1_7DD0);
    shotObj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M530Shot), 0x10000000);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelHookSet(obj->mdlId[2], lbl_1_data_334, mdl);
    shotObj->mdlId[0] = mdl;
    shot = shotObj->data;
    shot->no = player->no;
    shot->hit = -1;
    shot->held = 1;
    shot->mdlId = mdl;
    player->shot = shot;
    CharMotionTimeSet(player->charNo, 0.0f);
    CharMotionStartEndSet(player->charNo, 0.0f, 59.0f);
    Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
    Hu3DMotionStartEndSet(obj->mdlId[2], 0.0f, 59.0f);
    Hu3DMotionShiftStartEndSet(obj->mdlId[0], 0.0f, 59.0f);
    Hu3DMotionShiftTimeSet(obj->mdlId[0], 0.0f);
}

void fn_1_74B0(OMOBJ *obj)
{
    M530Player *player;
    M530Shot *shot;
    Vec dir;

    player = obj->data;
    shot = player->shot;
    shot->held = 0;
    shot->timer = 0;
    CharMotionTimeSet(player->charNo, 60.0f);
    CharMotionStartEndSet(player->charNo, 60.0f, 109.0f);
    Hu3DMotionTimeSet(obj->mdlId[2], 60.0f);
    Hu3DMotionStartEndSet(obj->mdlId[2], 60.0f, 109.0f);
    Hu3DMotionShiftStartEndSet(obj->mdlId[0], 60.0f, 109.0f);
    Hu3DMotionShiftTimeSet(obj->mdlId[0], 60.0f);
    Hu3DMotionCalc(obj->mdlId[0]);
    Hu3DMotionCalc(obj->mdlId[2]);
    Hu3DModelObjPosGet(obj->mdlId[0], lbl_1_data_334, &shot->pos);
    Hu3DModelHookObjReset(obj->mdlId[2], lbl_1_data_334);
    PSVECSubtract(&player->cursorPos, &shot->pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &shot->vel, 30.0f);
    Hu3DModelPosSetV(shot->mdlId, &shot->pos);
    omVibrate(player->no, 12, 6, 6);
    player->timer = 0;
    player->state = 2;
    if (player->team == 0) {
        HuAudFXPlay(0x798);
    } else {
        HuAudFXPlay(0x799);
    }
}

void fn_1_7674(OMOBJ *obj)
{
    M530Player *player;
    Vec pos;

    player = obj->data;
    if (player->timer == 0) {
        Hu3DModelObjPosGet(obj->mdlId[0], player->hookName, &pos);
        CharEffectSmokeCreate(lbl_1_data_6C.no, &pos);
        Hu3DModelAttrSet(obj->mdlId[2], 1);
        Hu3DSubMotionReset(obj->mdlId[0]);
        CharMotionSpeedSet(player->charNo, 1.0f);
        fn_1_10E8(obj, 0);
    }
    player->timer++;
    if (player->timer == 60) {
        player->timer = 0;
        obj->objFunc = fn_1_7748;
    }
}

void fn_1_7748(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->timer++ == 0) {
        CharModelAttrReset(player->charNo, 0x40000002);
        CharModelAttrReset(player->charNo, 0x40000001);
        CharMotionSet(player->charNo, obj->mtnId[11]);
        if (player->team == 0) {
            CharMotionTimeSet(player->charNo, 0.0f);
            CharMotionStartEndSet(player->charNo, 0.0f, 59.0f);
        } else {
            CharMotionTimeSet(player->charNo, 60.0f);
            CharMotionStartEndSet(player->charNo, 60.0f, 119.0f);
        }
        return;
    }
    if (player->rot.y != 0.0f) {
        if (player->team == 0) {
            player->rot.y -= 3.0f;
            if (player->rot.y <= 0.0f) {
                player->rot.y = 0.0f;
            }
        } else {
            player->rot.y += 3.0f;
            if (player->rot.y >= 360.0f) {
                player->rot.y = 0.0f;
            }
        }
        omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    }
}

void fn_1_7900(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->target != -1) {
        if (lbl_1_bss_DC[player->target].sub != 4) {
            player->aiMode = 0;
        }
        if (lbl_1_bss_DC[player->target].state != 2) {
            player->aiMode = 0;
        }
    }
    switch (player->aiMode) {
        case 0:
            fn_1_79D8(obj);
            break;
        case 1:
            fn_1_7AFC(obj);
            break;
        case 2:
            fn_1_7BEC(obj);
            break;
    }
}

void fn_1_79D8(OMOBJ *obj)
{
    M530Player *player = obj->data;
    Vec diff;
    s32 delay[4] = { 80, 60, 30, 0 };
    s32 idx;

    if (player->aiTimer++ > delay[player->dif] && (idx = fn_1_6B80(&player->cursorPos, player->dif), idx != -1)) {
        player->aiTimer = 0;
        player->target = idx;
        player->targetPos = lbl_1_bss_DC[idx].pos2d;
        PSVECSubtract(&player->targetPos, &player->cursor, &diff);
        diff.z = 0.0f;
        if ((s32)PSVECMag(&diff) == 0) {
            player->aiMode = 2;
            return;
        }
        player->aiMode = 1;
    }
}

void fn_1_7AFC(OMOBJ *obj)
{
    M530Player *player;
    Vec dir;
    f32 dist;

    player = obj->data;
    PSVECSubtract(&player->targetPos, &player->cursor, &dir);
    dir.z = 0.0f;
    dist = PSVECMag(&dir);
    if ((s32)dist == 0) {
        player->aiMode = 2;
        return;
    }
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, 7.0f);
    if (PSVECMag(&dir) > dist) {
        player->cursor = player->targetPos;
        return;
    }
    PSVECAdd(&player->cursor, &dir, &player->cursor);
}

void fn_1_7BEC(OMOBJ *obj)
{
    M530Player *player;

    player = obj->data;
    if (player->state == 1) {
        fn_1_74B0(obj);
        player->aiMode = 0;
    }
}

void fn_1_7DD0(OMOBJ *obj)
{
    M530Shot *shot;
    Vec prev;
    f32 scale;
    s32 idx;

    shot = obj->data;
    if (shot->held == 0) {
        shot->timer++;
        if (shot->timer == 100) {
            Hu3DModelKill(obj->mdlId[0]);
            omDelObjEx(lbl_1_bss_B8, obj);
            return;
        }
        if (shot->timer > 60) {
            scale = (f32)(100 - shot->timer) / 40.0f;
            omSetSca(obj, scale, scale, scale);
            if (scale <= 0.6f) {
                Hu3DModelKill(obj->mdlId[0]);
                omDelObjEx(lbl_1_bss_B8, obj);
                return;
            }
        }
        prev = shot->pos;
        PSVECAdd(&shot->pos, &shot->vel, &shot->pos);
        omSetTra(obj, shot->pos.x, shot->pos.y, shot->pos.z);
        idx = fn_1_6518(&shot->pos, 110.0f);
        if (idx != -1) {
            fn_1_1B78(&shot->pos, 0x79A);
            shot->hit = idx;
            fn_1_66D8(idx);
            shot->timer = 0;
            obj->objFunc = fn_1_7FF4;
            return;
        }
        if (fn_1_80C4(&prev, &shot->pos) != 0) {
            shot->timer = 0;
            fn_1_1B78(&shot->pos, 0x79B);
            obj->objFunc = fn_1_7FF4;
            return;
        }
        if (fn_1_81DC(&shot->pos) != 0) {
            shot->timer = 0;
            fn_1_1B78(&shot->pos, 0x79B);
            obj->objFunc = fn_1_7FF4;
            return;
        }
    }
}

void fn_1_7FF4(OMOBJ *obj)
{
    M530Shot *shot;

    shot = obj->data;
    obj->work[0]++;
    if (obj->work[0] < 3) {
        PSVECAdd(&shot->pos, &shot->vel, &shot->pos);
        omSetTra(obj, shot->pos.x, shot->pos.y, shot->pos.z);
    }
    if (shot->timer++ == 0) {
        Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
        return;
    }
    if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_B8, obj);
    }
}

s32 fn_1_80C4(Vec *a, Vec *b)
{
    Vec hit;
    Vec diff;

    if (fn_1_4458(&lbl_1_bss_D0, &lbl_1_bss_DC[0].pos, a, b, &hit) == 0) {
        return 0;
    }
    if (fn_1_4414(&lbl_1_bss_D0, &lbl_1_bss_DC[0].pos, a) < 0.0f) {
        return 0;
    }
    if (fn_1_4414(&lbl_1_bss_D0, &lbl_1_bss_DC[0].pos, b) > 0.0f) {
        return 0;
    }
    PSVECSubtract(&hit, &lbl_1_data_300, &diff);
    if (PSVECMag(&diff) <= 940.0f) {
        return 1;
    }
    return 0;
}

s32 fn_1_81DC(Vec *pos)
{
    if (pos->z > -600.0f) {
        return 0;
    }
    if (pos->y > 500.0f) {
        return 0;
    }
    if (pos->x < -150.0f || pos->x > 150.0f) {
        return 0;
    }
    return 1;
}

// NONMATCHING: register allocation / instruction order
void fn_1_825C(OMOBJ *obj)
{
    M530Player *player;
    register f32 angle;
    register f32 dx;
    register f32 depth;
    register f32 dz;

    player = obj->data;
    // ORIGINAL BUG: the z delta uses cursor.z (0x60) instead of cursorPos.z
    dx = player->cursorPos.x - player->pos.x;
    depth = 1000.0f + player->pos.z;
    dz = player->cursor.z - depth;
    angle = M530_RAD2DEG(atan2(dx, dz));
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    player->rot.y = angle;
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    Hu3DSubMotionTimeSet(obj->mdlId[0], (214.0f - player->cursor.y) / 164.0f);
}

void fn_1_8398(Vec *cursor, Vec *out)
{
    Vec pt;
    Vec scr;

    pt = *cursor;
    pt.z = 3000.0f;
    Hu3D2Dto3D(&pt, lbl_1_data_6C.no, &scr);
    fn_1_4458(&lbl_1_bss_D0, &lbl_1_bss_DC[0].pos, &lbl_1_data_6C.pos, &scr, out);
}

void fn_1_8434(OMOBJ *obj)
{
    M530Player *player;
    s16 mdl;

    player = obj->data;
    mdl = CharModelMotListCreate(player->charNo, 2, lbl_1_data_C0, obj->mtnId);
    obj->mdlId[0] = mdl;
    player->pos = lbl_1_data_348[player->team];
    player->rot = lbl_1_data_378[player->team];
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    player->angle = player->rot.y;
    player->slide = 0;
    player->target = -1;
    player->aiMode = 0;
    player->moveState = 0;
    player->aiTimer = 0;
    Hu3DModelShadowSet(mdl);
    CharModelAttrSet(player->charNo, 0x40000001);
    CharMotionSet(player->charNo, obj->mtnId[5]);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_340[player->team], 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    player->hookName = CharModelItemHookGet(player->charNo, 2, 0);
    Hu3DModelHookSet(obj->mdlId[0], player->hookName, mdl);
    obj->objFunc = fn_1_85D4;
}

void fn_1_85D4(OMOBJ *obj)
{
    M530Player *player;
    Vec next;

    player = obj->data;
    next = player->pos;
    if (player->team == 0) {
        next.x += 12.0f;
    } else {
        next.x -= 12.0f;
    }
    if (fn_1_8E2C(player, &next) != 0) {
        HuAudFXPlay(0x7A0);
        fn_1_10E8(obj, 6);
        fn_1_8848();
        omVibrate(player->no, 12, 12, 0);
        obj->objFunc = fn_1_86DC;
    } else {
        player->pos = next;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_86DC(OMOBJ *obj)
{
    M530Player *player;
    s32 done;

    player = obj->data;
    done = 0;
    if (player->team == 0) {
        player->pos.x -= 5.0f;
        if (player->pos.x < lbl_1_data_360[player->team].x) {
            done = 1;
        }
    } else {
        player->pos.x += 5.0f;
        if (player->pos.x > lbl_1_data_360[player->team].x) {
            done = 1;
        }
    }
    if (done != 0) {
        player->pos.x = lbl_1_data_360[player->team].x;
        fn_1_10E8(obj, 7);
        obj->objFunc = fn_1_87FC;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

void fn_1_87FC(OMOBJ *obj)
{
    if (MgSeqModeGet() == 3) {
        fn_1_10E8(obj, 3);
        obj->objFunc = fn_1_8958;
    }
}

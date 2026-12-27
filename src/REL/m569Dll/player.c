#include "REL/m569Dll.h"
#include "game/armem.h"
#include "math.h"
#include "string.h"

unsigned int lbl_1_data_170[9] = {
    0x8C0000,
    0x8C0001,
    0x8C0002,
    0x8C000B,
    0x8C0030,
    0x8C0031,
    0x8C002D,
    0x8C002E,
    0,
};

float lbl_1_data_194[4] = { -600.0f, 600.0f, 750.0f, 900.0f };

HuVecF lbl_1_data_1A4[4] = {
    { -400.0f, 0.0f, 0.0f },
    { 400.0f, 0.0f, 0.0f },
    { 400.0f, 0.0f, 0.0f },
    { 400.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_1D4[4] = {
    { -400.0f, 0.0f, -300.0f },
    { 260.0f, 0.0f, -450.0f },
    { 330.0f, 0.0f, -300.0f },
    { 400.0f, 0.0f, -150.0f },
};

HuVecF lbl_1_data_204[4] = {
    { -300.0f, 0.0f, -50.0f },
    { -100.0f, 0.0f, -50.0f },
    { 100.0f, 0.0f, -50.0f },
    { 300.0f, 0.0f, -50.0f },
};

void fn_1_3A48(void)
{
    M569Player *player;
    OMOBJ *obj;
    s32 i;
    s16 mdl;
    s32 j;
    u32 dirNum;
    u32 num;
    void *data;

    omMakeGroupEx(lbl_1_bss_D4, 0, 4);
    lbl_1_bss_F8 = omGetGroupMemberListEx(lbl_1_bss_D4, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 2, 8, 0, fn_1_3F50);
        lbl_1_bss_F8[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x70, 0x10000000);
        player = obj->data;
        fn_1_32AC(player, i);
        player->moveState = 0;
        player->state = 0;
        player->voice = 1;
        mdl = CharModelMotListCreate(player->charNo, 4, lbl_1_data_170, obj->mtnId);
        obj->mdlId[0] = mdl;
        Hu3DModelShadowSet(mdl);
        CharModelAttrSet(player->charNo, 0x40000001);
        player->motNo = -1;
        dirNum = charDataDirTbl[player->charNo][3];
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(dirNum, 0x10000000, HEAP_MODEL));
        HuDataDirClose(dirNum);
        for (j = 0; j < 8; j++) {
            num = (u16)lbl_1_data_170[j] | charDataDirTbl[player->charNo][4];
            data = HuAR_ARAMtoMRAMFileRead(num, 0x10000000, HEAP_MODEL);
            player->motId2[j] = Hu3DJointMotion(mdl, data);
        }
        Hu3DModelScaleSet(mdl, 1.0f, -1.0f, 1.0f);
        Hu3DModelAttrSet(mdl, 0x800000);
        Hu3DMotionSet(mdl, player->motId2[0]);
        obj->mdlId[1] = mdl;
        fn_1_4B8C(obj, 0);
    }
    CharEffectLayerSet(3);
    fn_1_4D74();
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_F8[i]->data;
        player->pos.x = lbl_1_data_194[player->slot];
        player->pos.z = 0.0f;
        omSetTra(lbl_1_bss_F8[i], player->pos.x, player->pos.y, player->pos.z);
        if (player->slot == 0) {
            player->col = 0;
            player->comTarget = frandmod(3);
            player->comWait = 0;
        } else {
            player->col = player->slot - 1;
            player->comTarget = player->col;
            player->comWait = frandmod(0x5A) + 0x1E;
        }
    }
}

s32 fn_1_3D68(OMOBJ *obj)
{
    M569Player *player = obj->data;
    HuVecF newPos;
    HuVecF rotOut;
    M569Player *other;
    s32 arrived;
    s32 i;

    newPos = player->pos;
    arrived = fn_1_3378(&newPos, &player->target, &rotOut, 10.0f);
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_F8[i]->data;
        if (player != other && fn_1_360C(&player->pos, &newPos, &other->pos, 100.0f) != 0) {
            arrived = 0;
        }
    }
    player->rot.y = fn_1_349C(player->rot.y, rotOut.y, 15.0f);
    player->pos = newPos;
    return arrived;
}

void fn_1_3E68(OMOBJ *obj)
{
    M569Player *player = obj->data;

    switch (obj->work[0]) {
        case 0:
            obj->work[0] = 1;
            player->target = lbl_1_data_1A4[player->slot];
            CharModelAttrSet(player->charNo, 0x40000001);
            fn_1_4B8C(obj, 2);
            return;
        case 1:
            if (fn_1_3378(&player->pos, &player->target, &player->rot, 10.0f) != 0) {
                if (player->slot == 0) {
                    fn_1_5138(player->no);
                    return;
                }
                fn_1_4F14(player->no);
            }
    }
}

void fn_1_3F50(OMOBJ *obj)
{
    M569Player *player = obj->data;

    CharModelVoicePanSet(player->charNo, fn_1_1014(&player->pos));
    switch (player->state) {
        case 0:
            break;
        case 1:
            fn_1_3E68(obj);
            break;
        case 2:
            fn_1_454C(obj);
            break;
        case 3:
            if (fn_1_3D68(obj)) {
                fn_1_4B8C(obj, 0);
                player->state = 0;
            }
            break;
        case 4:
            if (fn_1_3D68(obj)) {
                fn_1_4B8C(obj, 0);
                player->state = 5;
            }
            break;
        case 5:
            player->rot.y = fn_1_349C(player->rot.y, player->rotOut.y, 15.0f);
            if (fabs(player->rot.y - player->rotOut.y) <= 0.1f) {
                player->rot.y = player->rotOut.y;
                player->state = 0;
            }
            break;
    }
    Hu3DModelPosSetV(obj->mdlId[1], &player->pos);
    Hu3DModelRotSetV(obj->mdlId[1], &player->rot);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
}

s32 fn_1_433C(M569Player *player)
{
    if (player->moveState != 0) {
        return 0;
    }
    if (fn_1_848C(player->col) != 1) {
        return 0;
    }
    if (player->isCom != 0) {
        if (player->comWait == 0) {
            if (player->col == player->comTarget) {
                return 1;
            }
        } else {
            player->comWait--;
        }
    } else if ((HuPadBtnDown[player->padNo] & 0x100) != 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_4404(M569Player *player)
{
    if (player->isCom != 0) {
        if (player->moveState > 1) {
            return 0;
        }
        if (player->comTarget == -1) {
            return 0;
        }
        if (player->col < player->comTarget) {
            player->moveState = 5;
            return 1;
        }
        if (player->col > player->comTarget) {
            player->moveState = 4;
            return 1;
        }
        return 0;
    }
    if (player->team != 0) {
        return 0;
    }
    if ((HuPadDStk[player->padNo] & 2) != 0 && (player->moveState <= 1 || player->moveState == 4) && player->col != 2) {
        player->moveState = 5;
        return 1;
    }
    if ((HuPadDStk[player->padNo] & 1) != 0 && (player->moveState <= 1 || player->moveState == 5) && player->col != 0) {
        player->moveState = 4;
        return 1;
    }
    return 0;
}

void fn_1_454C(OMOBJ *obj)
{
    M569Player *player = obj->data;
    s32 allDone;
    s32 motNo;

    allDone = fn_1_85C0();
    if (allDone != 0 && player->moveState == 0) {
        player->state = 0;
        player->comTarget = -1;
        player->moveState = 0;
        fn_1_4B8C(obj, 0);
        player->coin = fn_1_86C4();
        return;
    }
    if (player->moveState == 2) {
        if (fn_1_848C(player->col) == 1 && (s16)CharModelTimingHookNoGet(player->charNo) != 0) {
            omVibrate(player->no, 0xC, 0xC, 0);
            fn_1_839C(player->col);
            if (player->slot == 0) {
                player->comTarget = fn_1_84A8();
            } else {
                player->comTarget = -1;
            }
        }
        if (CharMotionEndCheck(player->charNo) != 0) {
            fn_1_4B8C(obj, 0);
            player->moveState = 0;
        }
        return;
    }
    if (fn_1_433C(player) != 0) {
        fn_1_4B8C(obj, 3);
        player->moveState = 2;
        return;
    }
    motNo = -1;
    if ((player->moveState == 4 || player->moveState == 5) && fn_1_3378(&player->pos, &player->target, &player->rotOut, 10.0f) != 0) {
        player->moveState = 1;
        motNo = 0;
    }
    if (fn_1_4404(player) != 0 && allDone == 0) {
        if (player->moveState == 5) {
            player->col++;
        } else {
            player->col--;
        }
        player->target = player->pos;
        player->target.x = lbl_1_data_32C[player->col].x;
        motNo = 2;
    }
    if (motNo != -1) {
        fn_1_4B8C(obj, motNo);
    }
    if (player->moveState == 1) {
        player->rotOut.y = 0.0f;
        if (fabs(player->rot.y - player->rotOut.y) <= 0.1f) {
            player->rot.y = player->rotOut.y;
            player->moveState = 0;
        }
    }
    player->rot.y = fn_1_349C(player->rot.y, player->rotOut.y, 30.0f);
}

void fn_1_49DC(OMOBJ *obj)
{
    M569Player *player;
    s16 endTime;
    s16 seId;
    s16 pan;

    player = lbl_1_bss_F8[obj->work[0]]->data;
    switch (player->motNo) {
        case 4:
            seId = 0x1F8;
            endTime = CharMotionTotalTimeGet(player->charNo, lbl_1_data_170[player->motNo]);
            break;
        case 6:
            seId = 0x1FB;
            endTime = CharMotionTotalTimeGet(player->charNo, lbl_1_data_170[player->motNo]);
            break;
        case 5:
        case 7:
            seId = 0x200;
            endTime = CharMotionExtraTimeGet(player->charNo, lbl_1_data_170[player->motNo]);
            break;
    }
    pan = fn_1_1014(&player->pos);
    if (Hu3DMotionTimeGet(lbl_1_bss_F8[obj->work[0]]->mdlId[0]) >= endTime && Hu3DMotionShiftIDGet(lbl_1_bss_F8[obj->work[0]]->mdlId[0]) < 0) {
        CharFXPlayPan(player->charNo, seId, pan);
        omDelObjEx(lbl_1_bss_D4, obj);
    }
}

void fn_1_4B8C(OMOBJ *obj, s32 no)
{
    M569Player *player = obj->data;
    s16 charNo = player->charNo;
    float blend = 0.0f;
    float speed = 10.0f;
    u32 attr = 0x40000001;
    OMOBJ *newObj;

    if (player->motNo != no) {
        player->motNo = no;
        switch (no) {
            case 0:
            case 1:
                break;
            case 3:
                attr = 0;
                speed = 0.0f;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                CharMotionVoiceOnSet(player->charNo, lbl_1_data_170[no], 0);
                attr = 0;
                speed = 0.0f;
                if (player->voice != 0) {
                    newObj = omAddObjEx(lbl_1_bss_D4, 0x2000, 0, 0, -1, fn_1_49DC);
                    newObj->work[0] = player->no;
                }
                break;
        }
        if (0.0f != speed) {
            CharMotionShiftSet(charNo, obj->mtnId[no], blend, speed, attr);
            Hu3DMotionShiftSet(obj->mdlId[1], player->motId2[no], blend, speed, attr);
            return;
        }
        CharModelAttrReset(charNo, 0x40000003);
        CharMotionSet(charNo, obj->mtnId[no]);
        Hu3DModelAttrReset(obj->mdlId[1], 0x40000003);
        Hu3DMotionSet(obj->mdlId[1], player->motId2[no]);
    }
}

void fn_1_4D74(void)
{
    s32 i;
    s32 j;
    M569Player *player;
    u32 r;
    s16 team;

    for (i = 0; i < 2; i++) {
        memset(&lbl_1_bss_D8[i], 0, 0x10);
        for (j = 0; j < 3; j++) {
            lbl_1_bss_D8[i].player[j] = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_F8[i]->data;
        team = player->team;
        if (team == 0) {
            lbl_1_bss_D8[0].player[0] = player->no;
            player->slot = 0;
            player->col = 0;
        } else {
            do {
                r = frandmod(3);
            } while (lbl_1_bss_D8[1].player[r] != -1);
            lbl_1_bss_D8[1].player[r] = player->no;
            player->slot = r + 1;
            player->col = r;
        }
    }
}

void fn_1_4EB4(s32 no, s32 state)
{
    M569Player *player = lbl_1_bss_F8[no]->data;

    player->state = state;
}

s32 fn_1_4EE4(s32 no)
{
    M569Player *player = lbl_1_bss_F8[no]->data;

    return player->state;
}

void fn_1_4F14(s32 no)
{
    M569Player *player = lbl_1_bss_F8[no]->data;

    player->target = lbl_1_data_1D4[player->slot];
    player->rotOut.x = 0.0f;
    player->rotOut.y = 180.0 * (atan2(lbl_1_bss_34.pos.x - player->target.x, lbl_1_bss_34.pos.z - player->target.z) / 3.141592653589793);
    if (player->rotOut.y < 0.0f) {
        player->rotOut.y += 360.0f;
    }
    player->rotOut.z = 0.0f;
    player->state = 4;
    fn_1_4B8C(lbl_1_bss_F8[no], 2);
}

void fn_1_5138(s32 no)
{
    M569Player *player = lbl_1_bss_F8[no]->data;

    player->target = lbl_1_data_32C[player->col];
    player->target.y = 0.0f;
    player->rotOut.x = 0.0f;
    player->rotOut.y = 0.0f;
    player->rotOut.z = 0.0f;
    player->state = 4;
    fn_1_4B8C(lbl_1_bss_F8[no], 2);
}

void fn_1_52F8(s32 no)
{
    M569Player *player = lbl_1_bss_F8[no]->data;

    player->target = lbl_1_data_204[player->slot];
    player->rotOut.x = 0.0f;
    player->rotOut.y = 0.0f;
    player->rotOut.z = 0.0f;
    player->state = 4;
    fn_1_4B8C(lbl_1_bss_F8[no], 2);
}

void fn_1_54A8(s32 team)
{
    s32 count;
    s32 i;
    s32 no;
    M569Player *player;

    count = lbl_1_bss_D8[team].count;
    for (i = 0; i < 3; i++) {
        no = lbl_1_bss_D8[team].player[i];
        if (no != -1) {
            if (count > 0) {
                fn_1_4B8C(lbl_1_bss_F8[no], 6);
            } else {
                player = lbl_1_bss_F8[no]->data;
                fn_1_4B8C(lbl_1_bss_F8[no], 7);
            }
        }
    }
}

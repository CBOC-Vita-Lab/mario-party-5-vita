#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/memory.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "math.h"

#include "REL/m564Dll.h"

typedef struct M564MotionParam_s {
    u16 mot;      // 0x00 (index into the character's motion table)
    s16 overlay;  // 0x02 (overlay motion, -1 = none)
    u32 attr;     // 0x04
} M564MotionParam;

void MgActorColMaskSet(MGACTOR *actorP, u32 mask); // TODO(shared header): game/mg/actman.h
void MgActorPosGet(MGACTOR *actorP, HuVecF *pos); // TODO(shared header): game/mg/actman.h

void fn_1_3E7C(void);
void fn_1_411C(OMOBJ *obj);
void fn_1_4204(MGPLAYER *player, s16 motNo);
void fn_1_43E0(MGPLAYER *player, s16 mode);
s32 fn_1_4428(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_44A0(MGPLAYER *player);
void fn_1_4D2C(MGPLAYER *player);
void fn_1_4E84(MGPLAYER *player);
void fn_1_4FA4(MGPLAYER *player);
void fn_1_50CC(MGPLAYER *player);
void fn_1_52AC(MGPLAYER *player);
s32 fn_1_5600(M564Player *work);
void fn_1_57C4(M564Player *work);
s32 fn_1_5930(M564Player *work);
void fn_1_5D5C(MGPLAYER *player, s16 bombNo);
void fn_1_5DF4(MGPLAYER *player);
s32 fn_1_5E5C(s16 no);
void fn_1_5EA8(s16 no, Point3d *out);
void fn_1_5F08(s16 no);
s16 fn_1_5FDC(Point3d *pos);

static unsigned int lbl_1_data_118[0xB] = {
    0x8C0000,
    0x8C0001,
    0x8C0002,
    0x8C0028,
    0x8C0059,
    0x8C002F,
    0x8C003F,
    0x8C005B,
    0x8C0026,
    0x8C0027,
    0,
};
static M564MotionParam lbl_1_data_144[0xB] = {
    { 0, -1, 0x40000001 },
    { 1, -1, 0x40000001 },
    { 2, -1, 0x40000001 },
    { 3, -1, 0 },
    { 4, -1, 0 },
    { 5, -1, 0 },
    { 6, -1, 0x40000001 },
    { 7, -1, 0 },
    { 0, 8, 0x40000001 },
    { 1, 8, 0x40000001 },
    { 2, 9, 0x40000001 },
};
#ifdef TARGET_PC /* MgPlayerModeFuncSet takes MGPLAYER_MODE_MAX of them: the numbers behind the six became mode functions */
static MGPLAYER_MODE_FUNC lbl_1_data_19C[MGPLAYER_MODE_MAX] =
#else
static MGPLAYER_MODE_FUNC lbl_1_data_19C[6] =
#endif
    { fn_1_44A0, fn_1_4D2C, fn_1_4E84, fn_1_4FA4, fn_1_50CC, fn_1_52AC };
static Point3d lbl_1_data_1B4[4] = {
    { -250.0f, 0.0f, -250.0f },
    { 250.0f, 0.0f, -250.0f },
    { -250.0f, 0.0f, 250.0f },
    { 250.0f, 0.0f, 250.0f },
};
static f32 lbl_1_data_1E4[4] = { 45.0f, -45.0f, 135.0f, -135.0f };
static char lbl_1_data_1F4[0xC] = "root_motion";
static OMOBJ **lbl_1_bss_110;

void fn_1_3E7C(void) {
    MGACTOR_PARAM param = { 150.0f, 50.0f, 0, 0, (COL_NARROW_HOOK) fn_1_4428, 0, 0, NULL };
    OMOBJ *obj;
    M564Player *work;
    s16 mdl;
    s32 i;

    omMakeGroupEx(lbl_1_bss_F8, 0U, 4U);
    lbl_1_bss_110 = omGetGroupMemberListEx(lbl_1_bss_F8, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_F8, i + 0x1000, 0U, 0U, 0, fn_1_411C);
        lbl_1_bss_110[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x74, 0x10000000U);
        work = obj->data;
        lbl_1_bss_100[i] = work;
        fn_1_36E0(work, i);
        work->player = MgPlayerCreate(i, &param, 2, lbl_1_bss_44.camNo, -1U, lbl_1_data_118);
        MgPlayerModeFuncSet(work->player, lbl_1_data_19C);
        MgActorColMaskSet(work->player->actor, 3);
        param.param++;
        mdl = work->player->actor->mdlId;
        Hu3DModelShadowSet(mdl);
        Hu3DModelLayerSet(mdl, 2);
        MgPlayerPadSet(work->player, 0, 0, 0, 0);
        work->unk28 = 0;
        work->hasBomb = 0;
        work->bombNo = -1;
        work->unk70 = 0;
        work->unk3C = 0;
        fn_1_9AC0(work);
        work->pos = lbl_1_data_1B4[work->no];
        work->player->actor->rotY = lbl_1_data_1E4[work->no];
        MgActorPosUpdate(work->player->actor, &lbl_1_data_1B4[work->no]);
        work->hookName = CharModelItemHookGet(work->charNo, 2, 0);
    }
    CharEffectLayerSet(3);
}

void fn_1_411C(OMOBJ *obj) {
    M564Player *work;

    work = obj->data;
    MgActorPosGet(work->player->actor, &work->pos);
    CharModelVoicePanSet(work->charNo, fn_1_1448(&work->pos));
    if (lbl_1_bss_24 != 2) {
        work->btnDown = 0;
        if (work->unk28 == 1) {
            work->unk28 = 0;
            work->btnDown = 0x100;
        }
        MgPlayerPadSet(work->player, 0, 0, work->btnDown, 0);
        return;
    }
    if (work->type != 0) {
        work->stkX = work->stkY = work->btnDown = 0;
        fn_1_9ADC(work);
        MgPlayerPadSet(work->player, work->stkX, work->stkY, work->btnDown, 0);
    }
}

void fn_1_4204(MGPLAYER *player, s16 motNo) {
    u32 attr;
    u32 charAttr;
    s16 overlay;
    s16 mdl;

    if (player->motNo != motNo) {
        player->motNo = motNo;
        mdl = player->actor->mdlId;
        attr = lbl_1_data_144[motNo].attr;
        Hu3DModelAttrReset(mdl, 0x40000201U);
        overlay = lbl_1_data_144[motNo].overlay;
        if (overlay >= 0) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[lbl_1_data_144[motNo].mot], 0.0f, 12.0f, attr);
            Hu3DMotionOverlaySet(mdl, player->omObj->mtnId[overlay]);
            charAttr = 0;
            if ((attr & 0x40000001) != 0) {
                charAttr |= 0x40000200;
            }
            CharModelAttrSet(player->charNo, charAttr);
            return;
        }
        Hu3DMotionOverlayReset(mdl);
        if (motNo == 4 || motNo == 6) {
            CharMotionSet(player->charNo, player->omObj->mtnId[lbl_1_data_144[motNo].mot]);
            return;
        }
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[lbl_1_data_144[motNo].mot], 0.0f, 12.0f, attr);
    }
}

void fn_1_43E0(MGPLAYER *player, s16 mode) {
    player->work[0] = 0;
    player->work[1] = 0;
    MgPlayerModeSet(player, mode);
}

s32 fn_1_4428(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b) {
    M564Player *work;
    s16 idx;

    work = lbl_1_bss_100[a->paramB];
    idx = b->paramB - 4;
    if (idx >= 0 && a->paramB == lbl_1_bss_1E8[idx]->unk1A) {
        return 0;
    }
    return 1;
}

void fn_1_44A0(MGPLAYER *player) {
    M564Player *work;
    f32 speed;

    work = lbl_1_bss_100[player->playerNo];
    if (fn_1_5930(work) == 0) {
        if ((HuPadBtnDown[player->padNo] & 0x100) != 0) {
            if (work->hasBomb != 0) {
                fn_1_57C4(work);
                return;
            }
            if (fn_1_5600(work) != 0) {
                return;
            }
        }
        speed = (player->actor->vel.x * player->actor->vel.x) + (player->actor->vel.z * player->actor->vel.z);
        if (work->hasBomb != 0) {
            if (speed > 25.0f) {
                fn_1_4204(player, 0xA);
            } else if (speed > 0.001f) {
                fn_1_4204(player, 9);
            } else {
                fn_1_4204(player, 8);
            }
        } else if (speed > 25.0f) {
            fn_1_4204(player, 2);
        } else if (speed > 0.001f) {
            fn_1_4204(player, 1);
        } else {
            fn_1_4204(player, 0);
        }
    }
}

void fn_1_4D2C(MGPLAYER *player) {
    M564Player *work;
    s16 charNo;

    work = lbl_1_bss_100[player->playerNo];
    if (fn_1_5930(work) == 0) {
        if (work->bombNo == -1) {
            fn_1_43E0(player, 0);
            MgPlayerAttrReset(player, 0x300U);
            return;
        }
        charNo = player->charNo;
        switch (player->work[0]) {
            case 0:
                if (player->work[1]++ == 0xF) {
                    fn_1_14D0(&lbl_1_bss_1E8[work->bombNo]->pos, 0x8D4);
                    fn_1_5D5C(player, work->bombNo);
                    player->work[0] = 1;
                    return;
                }
                break;
            case 1:
                if (CharMotionEndCheck(charNo) != 0 && CharMotionShiftIDGet(charNo) < 0) {
                    fn_1_43E0(player, 0);
                    MgPlayerAttrReset(player, 0x300U);
                }
                break;
        }
    }
}

void fn_1_4E84(MGPLAYER *player) {
    M564Player *work;
    s16 charNo;

    work = lbl_1_bss_100[player->playerNo];
    if (fn_1_5930(work) == 0) {
        charNo = player->charNo;
        switch (player->work[0]) {
            case 0:
                if (Hu3DMotionTimeGet(player->actor->mdlId) >= 19.0f) {
                    fn_1_14D0(&lbl_1_bss_1E8[work->bombNo]->pos, 0x8D5);
                    fn_1_89EC(work->bombNo);
                    fn_1_5DF4(player);
                    player->work[0] = 1;
                    return;
                }
                break;
            case 1:
                if (CharMotionEndCheck(charNo) != 0) {
                    fn_1_43E0(player, 0);
                    MgPlayerAttrReset(player, 0x300U);
                }
                break;
        }
    }
}

void fn_1_4FA4(MGPLAYER *player) {
    M564Player *work;
    f32 ang;
    f32 mod;
    f32 val;

    work = lbl_1_bss_100[player->playerNo];
    work->unk3A++;
    if (work->unk3A >= 0x46) {
        MgActorPauseOn(player->actor);
        return;
    }
    ang = 5.0f * work->unk3A;
    mod = fmod(ang, 360.0);
    val = mod;
    work->rot.x = -val;
    work->rot.y = player->actor->rotY;
    work->rot.z = 0.0f;
    player->actor->vel.z = -20.0f;
}

void fn_1_50CC(MGPLAYER *player) {
    M564Player *work;
    s16 charNo;

    work = lbl_1_bss_100[player->playerNo];
    charNo = player->charNo;
    switch (player->work[0]) {
        case 0:
            fn_1_4204(work->player, 7);
            player->work[0] = 1;
            return;
        case 1:
            if (CharMotionEndCheck(charNo) != 0 && CharMotionShiftIDGet(charNo) < 0) {
                fn_1_43E0(player, 0);
            }
            break;
    }
}

void fn_1_52AC(MGPLAYER *player) {
    if (fabs(player->actor->rotY) > 0.1f) {
        fn_1_4204(player, 1);
        player->actor->rotY = fn_1_38D0(player->actor->rotY, 0.0f, 10.0f);
        if (fabs(player->actor->rotY) < 0.1f) {
            fn_1_4204(player, 0);
        }
    }
}

s32 fn_1_5600(M564Player *work) {
    work->bombNo = fn_1_8340(&work->pos, work->player->actor->rotY);
    if (work->bombNo == -1) {
        return 0;
    }
    fn_1_86D8(work->bombNo, work->no);
    fn_1_43E0(work->player, 1);
    MgPlayerAttrSet(work->player, 0x300U);
    fn_1_4204(work->player, 3);
    return 1;
}

void fn_1_57C4(M564Player *work) {
    fn_1_43E0(work->player, 2);
    MgPlayerAttrSet(work->player, 0x300U);
    fn_1_4204(work->player, 4);
}

s32 fn_1_5930(M564Player *work) {
    Point3d diff;
    Point3d pos;
    s16 mdl;

    if (fn_1_5E5C(work->no) != 0) {
        return 1;
    }
    if (fn_1_8558(&work->pos, 50.0f, 150.0f) == 0 && work->unk3C == 0) {
        return 0;
    }
    if (work->hasBomb != 0) {
        fn_1_7404(lbl_1_bss_1E8[work->bombNo]);
    }
    work->bombNo = -1;
    omVibrate(work->no, 0x3C, 0xC, 0);
    work->rot.x = 0.0f;
    work->rot.y = work->player->actor->rotY;
    work->rot.z = 0.0f;
    work->unk3A = 0;
    fn_1_43E0(work->player, 3);
    fn_1_4204(work->player, 6);
    work->player->actor->velY = 100.0f + (100.0f * ((-1.0f + sqrtf(12001.0f)) / 2.0f));
    MgActorColMaskSet(work->player->actor, 0);
    MgPlayerAttrSet(work->player, 0x300U);
    mdl = work->player->actor->mdlId;
    Hu3DModelObjPosGet(mdl, lbl_1_data_1F4, &pos);
    PSVECSubtract(&work->pos, &pos, &diff);
    PSMTXTrans(Hu3DData[mdl].mtx, 0.0f, diff.y, 0.0f);
    work->pos.y = pos.y;
    MgActorPosSet(work->player->actor, &work->pos);
    fn_1_14D0(&work->pos, 0x8D9);
    work->unk70++;
    return 1;
}

void fn_1_5D5C(MGPLAYER *player, s16 bombNo) {
    M564Player *work;

    work = lbl_1_bss_100[player->playerNo];
    Hu3DModelHookSet(player->actor->mdlId, work->hookName, lbl_1_bss_1E8[bombNo]->unk4);
    work->hasBomb = 1;
    fn_1_87B4(bombNo, work->no);
}

void fn_1_5DF4(MGPLAYER *player) {
    M564Player *work;

    work = lbl_1_bss_100[player->playerNo];
    Hu3DModelHookReset(player->actor->mdlId);
    work->hasBomb = 0;
    work->bombNo = -1;
}

s32 fn_1_5E5C(s16 no) {
    if (no == -1) {
        return 1;
    }
    if (lbl_1_bss_100[no]->player->mode == 3) {
        return 1;
    }
    return 0;
}

void fn_1_5EA8(s16 no, Point3d *out) {
    M564Player *work;

    work = lbl_1_bss_100[no];
    Hu3DModelObjPosGet(work->player->actor->mdlId, work->hookName, out);
}

void fn_1_5F08(s16 no) {
    M564Player *work;

    work = lbl_1_bss_100[no];
    if (work->hasBomb != 0) {
        fn_1_5DF4(work->player);
        fn_1_43E0(work->player, 0);
        MgPlayerAttrSet(work->player, 0x300U);
        work->unk3C = 1;
    }
}

s16 fn_1_5FDC(Point3d *pos) {
    f32 dist;
    f32 best;
    s16 bestNo;
    s32 i;
    M564Player *work;

    best = 9999.9f;
    bestNo = -1;
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_100[i];
        if (fn_1_5E5C(i) == 0) {
            dist = fn_1_13A4(pos, &work->pos);
            if (dist < best) {
                best = dist;
                bestNo = i;
            }
        }
    }
    return bestNo;
}

#define HU_ORIG_CharFXPlay
#include "REL/m562dll.h"
#include "REL/m562dll/fire.h"
#include "REL/m562dll/koopa.h"
#include "REL/m562dll/koopaboss.h"
#include "REL/m562dll/player.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "humath.h"
#include "math.h"
#include "string.h"

// Player (character) controller for the Bowser boss minigame

extern float fn_1_36EC(float cur, float target, float rate);

static void fn_1_7938(M562PlayerObj *player);
PORT_GLOBAL void fn_1_7D58(M562PlayerObj *player);
static s32 fn_1_89B0(M562PlayerObj *player);
static s32 fn_1_8ACC(Vec *a, Vec *b, float angle);
static void fn_1_8C50(M562PlayerObj *player, float t);
static void fn_1_8DF8(M562PlayerObj *player);
static void fn_1_99F4(M562PlayerObj *player);
static void fn_1_9AEC(M562PlayerObj *player);
static s32 fn_1_9C3C(M562PlayerObj *player);
static s32 fn_1_A02C(M562PlayerObj *player);
static s32 fn_1_A48C(M562PlayerObj *player);
static s32 fn_1_A87C(M562PlayerObj *player);
static void fn_1_B07C(M562PlayerInput *in, s32 idx, M562PlayerObj *player);
static void fn_1_B0E0(M562PlayerInput *in);
static void fn_1_B110(M562PlayerInput *in);

#define M562_ANG(x, z) (180.0 * (atan2((x), (z)) / 3.141592653589793))
#define M562_ANGW(x, z) \
    (M562_ANG(x, z) > 180.0 ? M562_ANG(x, z) - 360.0 \
                            : (M562_ANG(x, z) <= -180.0 ? 360.0 + M562_ANG(x, z) : M562_ANG(x, z)))
#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))
#define M562_CLAMP(x, lo, hi) (((x) > (hi)) ? (hi) : (((x) < (lo)) ? (lo) : (x)))


u32 lbl_1_data_190[13][31] = {
    {
        0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C0028,
        0x008C0026, 0x008C0026, 0x008C0027, 0x008C0026, 0x008C0026, 0x008C0059,
        0x008C002B, 0x008C0015, 0x008C0017, 0x008C0018, 0x008C0016, 0x008C0024,
        0x008C003F, 0x008C0010, 0x008C0011, 0x008C0013, 0x008C0014, 0x008C001A,
        0x008C0006, 0x008C0031, 0x008C0019, 0x008C002C, 0x008C0083, 0x008C0084,
        0x008700BD,
    },
    {
        0x00330000, 0x00330001, 0x00330002, 0x00330003, 0x00330004, 0x00330028,
        0x00330026, 0x00330026, 0x00330027, 0x00330026, 0x00330026, 0x00330059,
        0x0033002B, 0x00330015, 0x00330017, 0x00330018, 0x00330016, 0x00330024,
        0x0033003F, 0x00330010, 0x00330011, 0x00330013, 0x00330014, 0x0033001A,
        0x00330006, 0x00330031, 0x00330019, 0x0033002C, 0x00330083, 0x00330084,
        0x002E00BD,
    },
    {
        0x00B70000, 0x00B70001, 0x00B70002, 0x00B70003, 0x00B70004, 0x00B70028,
        0x00B70026, 0x00B70026, 0x00B70027, 0x00B70026, 0x00B70026, 0x00B70059,
        0x00B7002B, 0x00B70015, 0x00B70017, 0x00B70018, 0x00B70016, 0x00B70024,
        0x00B7003F, 0x00B70010, 0x00B70011, 0x00B70013, 0x00B70014, 0x00B7001A,
        0x00B70006, 0x00B70031, 0x00B70019, 0x00B7002C, 0x00B70083, 0x00B70084,
        0x00B200BD,
    },
    {
        0x00ED0000, 0x00ED0001, 0x00ED0002, 0x00ED0003, 0x00ED0004, 0x00ED0028,
        0x00ED0026, 0x00ED0026, 0x00ED0027, 0x00ED0026, 0x00ED0026, 0x00ED0059,
        0x00ED002B, 0x00ED0015, 0x00ED0017, 0x00ED0018, 0x00ED0016, 0x00ED0024,
        0x00ED003F, 0x00ED0010, 0x00ED0011, 0x00ED0013, 0x00ED0014, 0x00ED001A,
        0x00ED0006, 0x00ED0031, 0x00ED0019, 0x00ED002C, 0x00ED0083, 0x00ED0084,
        0x00E800BD,
    },
    {
        0x00E60000, 0x00E60001, 0x00E60002, 0x00E60003, 0x00E60004, 0x00E60028,
        0x00E60026, 0x00E60026, 0x00E60027, 0x00E60026, 0x00E60026, 0x00E60059,
        0x00E6002B, 0x00E60015, 0x00E60017, 0x00E60018, 0x00E60016, 0x00E60024,
        0x00E6003F, 0x00E60010, 0x00E60011, 0x00E60013, 0x00E60014, 0x00E6001A,
        0x00E60006, 0x00E60031, 0x00E60019, 0x00E6002C, 0x00E60083, 0x00E60084,
        0x00E100BD,
    },
    {
        0x00170000, 0x00170001, 0x00170002, 0x00170003, 0x00170004, 0x00170028,
        0x00170026, 0x00170026, 0x00170027, 0x00170026, 0x00170026, 0x00170059,
        0x0017002B, 0x00170015, 0x00170017, 0x00170018, 0x00170016, 0x00170024,
        0x0017003F, 0x00170010, 0x00170011, 0x00170013, 0x00170014, 0x0017001A,
        0x00170006, 0x00170031, 0x00170019, 0x0017002C, 0x00170083, 0x00170084,
        0x001200BD,
    },
    {
        0x00E00000, 0x00E00001, 0x00E00002, 0x00E00003, 0x00E00004, 0x00E00028,
        0x00E00026, 0x00E00026, 0x00E00027, 0x00E00026, 0x00E00026, 0x00E00059,
        0x00E0002B, 0x00E00015, 0x00E00017, 0x00E00018, 0x00E00016, 0x00E00024,
        0x00E0003F, 0x00E00010, 0x00E00011, 0x00E00013, 0x00E00014, 0x00E0001A,
        0x00E00006, 0x00E00031, 0x00E00019, 0x00E0002C, 0x00E00083, 0x00E00084,
        0x00DB00BD,
    },
    {
        0x002D0000, 0x002D0001, 0x002D0002, 0x002D0003, 0x002D0004, 0x002D0028,
        0x002D0026, 0x002D0026, 0x002D0027, 0x002D0026, 0x002D0026, 0x002D0059,
        0x002D002B, 0x002D0015, 0x002D0017, 0x002D0018, 0x002D0016, 0x002D0024,
        0x002D003F, 0x002D0010, 0x002D0011, 0x002D0013, 0x002D0014, 0x002D001A,
        0x002D0006, 0x002D0031, 0x002D0019, 0x002D002C, 0x002D0083, 0x002D0084,
        0x002800BD,
    },
    {
        0x00C90000, 0x00C90001, 0x00C90002, 0x00C90003, 0x00C90004, 0x00C90028,
        0x00C90026, 0x00C90026, 0x00C90027, 0x00C90026, 0x00C90026, 0x00C90059,
        0x00C9002B, 0x00C90015, 0x00C90017, 0x00C90018, 0x00C90016, 0x00C90024,
        0x00C9003F, 0x00C90010, 0x00C90011, 0x00C90013, 0x00C90014, 0x00C9001A,
        0x00C90006, 0x00C90031, 0x00C90019, 0x00C9002C, 0x00C90083, 0x00C90084,
        0x00C400BD,
    },
    {
        0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x00B00028,
        0x00B00026, 0x00B00026, 0x00B00027, 0x00B00026, 0x00B00026, 0x00B00059,
        0x00B0002B, 0x00B00015, 0x00B00017, 0x00B00018, 0x00B00016, 0x00B00024,
        0x00B0003F, 0x00B00010, 0x00B00011, 0x00B00013, 0x00B00014, 0x00B0001A,
        0x00B00006, 0x00B00031, 0x00B00019, 0x00B0002C, 0x00B00083, 0x00B00084,
        0x009C00BD,
    },
    {
        0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C0028,
        0x008C0026, 0x008C0026, 0x008C0027, 0x008C0026, 0x008C0026, 0x008C0059,
        0x008C002B, 0x008C0015, 0x008C0017, 0x008C0018, 0x008C0016, 0x008C0024,
        0x008C003F, 0x008C0010, 0x008C0011, 0x008C0013, 0x008C0014, 0x008C001A,
        0x008C0006, 0x008C0031, 0x008C0019, 0x008C002C, 0x008C0083, 0x008C0084,
        0x008700BD,
    },
    {
        0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C0028,
        0x008C0026, 0x008C0026, 0x008C0027, 0x008C0026, 0x008C0026, 0x008C0059,
        0x008C002B, 0x008C0015, 0x008C0017, 0x008C0018, 0x008C0016, 0x008C0024,
        0x008C003F, 0x008C0010, 0x008C0011, 0x008C0013, 0x008C0014, 0x008C001A,
        0x008C0006, 0x008C0031, 0x008C0019, 0x008C002C, 0x008C0083, 0x008C0084,
        0x008700BD,
    },
    {
        0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C0028,
        0x008C0026, 0x008C0026, 0x008C0027, 0x008C0026, 0x008C0026, 0x008C0059,
        0x008C002B, 0x008C0015, 0x008C0017, 0x008C0018, 0x008C0016, 0x008C0024,
        0x008C003F, 0x008C0010, 0x008C0011, 0x008C0013, 0x008C0014, 0x008C001A,
        0x008C0006, 0x008C0031, 0x008C0019, 0x008C002C, 0x008C0083, 0x008C0084,
        0x008700BD,
    },
};

void fn_1_6B28(M562PlayerObj *player, s16 idx, M562Work *work)
{
    M562Work *w = work;
    M562Camera *cam = &w->camera[0];
    OMOBJ *obj;
    s16 mdl;
    u16 i = 0;

    memset(player, 0, 0x138);
    player->work = work;
    player->padNo = idx;
    player->grp = GwPlayerConf[player->padNo].grp;
    player->charNo = GwPlayerConf[player->padNo].charNo;
    obj = omAddObjEx(w->objman, 0x64, 1, 0x1F, -1, NULL);
    player->obj = obj;
    player->unk88 = 0;
    player->height = CharModelHeightGet(player->charNo);
    player->visible = 1;
    mdl = CharModelCreate(player->charNo, 2);
    player->mdl = mdl;
    *obj->mdlId = mdl;
    Hu3DModelShadowSet(mdl);
    CharModelStepFxSet(player->charNo, 0);
    CharEffectLayerSet(4);
    for (i = 0; i < 0x1F; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_190[player->charNo][i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DMotionSet(mdl, obj->mtnId[0]);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DMotionShiftSet(mdl, player->obj->mtnId[0], 0.0f, 4.0f, 0);
    player->unk9A = player->unk98 = 0;
    player->unk9C = 1;
    player->modelPos = &Hu3DData[mdl].pos;
    player->modelRot = &Hu3DData[mdl].rot;
    if (w->dif == 0) {
        player->hp = 6;
    } else if (w->dif == 1) {
        player->hp = 8;
    } else if (w->dif == 2) {
        player->hp = 10;
    } else {
        player->hp = 10;
    }
    {
        Vec v0 = { 0.0f, 0.0f, 0.0f };
        Vec *p0 = &v0;
        player->pos = *p0;
    }
    {
        Vec v1 = { 0.0f, 0.0f, 0.0f };
        Vec *p1 = &v1;
        player->unkAC = *p1;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x750020, 0x10000000, HEAP_MODEL));
    player->mdl64 = mdl;
    Hu3DModelScaleSet(mdl, 0.5f, 0.5f, 0.5f);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)cam->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    player->mot66 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x750055, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, player->mot66);
    Hu3DMotionSpeedSet(mdl, 9.08f);
    Hu3DModelAttrSet(mdl, 0x40000001);
    fn_1_B07C(&player->input, idx, player);
}

void fn_1_6FBC(M562PlayerObj *player)
{
    M562Work *work = player->work;

    fn_1_B0E0(&player->input);
    Hu3DMotionKill(player->mot66);
    Hu3DModelKill(player->mdl64);
    if (player->obj) {
        CharModelKill(player->charNo);
        omDelObjEx(work->objman, player->obj);
        player->obj = NULL;
    }
    memset(player, 0, 0x138);
}

Mtx *fn_1_7044(M562PlayerObj *player)
{
    if (player->hookRValid == 0) {
        Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 2, 0), player->hookR);
        player->hookRValid = 1;
    }
    return &player->hookR;
}

Mtx *fn_1_70A8(M562PlayerObj *player)
{
    if (player->hookLValid == 0) {
        Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 2, 1), player->hookL);
        player->hookLValid = 1;
    }
    return &player->hookL;
}

void fn_1_710C(M562PlayerObj *player)
{
    if (player->pos.y > 0.0f) {
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        return;
    }
    player->jumpSpd = 0.0f;
    player->pos.y = 0.0f;
}

s32 fn_1_7174(M562PlayerObj *player)
{
    M562PlayerInput *in = &player->input;
    M562Work *w = player->work;
    s16 mdl;
    float t;
    float scale;
    float y;

    if (player->blink != 0) {
        if ((player->blink & 1) != 0) {
            Hu3DModelAttrSet(player->mdl, 1);
        } else {
            Hu3DModelAttrReset(player->mdl, 1);
        }
        player->blink--;
    } else {
        Hu3DModelAttrReset(player->mdl, 1);
    }
    if (player->visible == 0) {
        Hu3DModelAttrSet(player->mdl, 1);
    }
    if (player->invuln != 0) {
        if (player->invuln > 0x14) {
            t = (float)(player->invuln - 0x87) / 5.0f;
            t = 1.0f - M562_CLAMP01(t);
            scale = 1.0f + 0.5f * t;
            y = 0.05f + 0.95f * (1.0f - t);
            Hu3DModelScaleSet(player->mdl, scale, y, scale);
        } else {
            t = (float)player->invuln / 20.0f;
            t = M562_CLAMP01(t);
            scale = 1.0f + 0.5f * t;
            y = 0.05f + 0.95f * (1.0f - t);
            Hu3DModelScaleSet(player->mdl, scale, y, scale);
        }
        player->invuln--;
    } else {
        Hu3DModelScaleSet(player->mdl, 1.0f, 1.0f, 1.0f);
    }
    if (w->mode >= 7) {
        player->blink = player->invuln = 0;
        player->state = 0;
    }
    in->btn = in->btnDown = in->stkX = in->stkY = 0;
    if (player->unk88 != 0) {
        fn_1_B110(in);
    }
    if (w->stage != 1 && w->stage != 4 && player->state == 2) {
        player->state = 1;
        player->mode = 0;
    }
    switch (player->state) {
    case 0:
        break;
    case 1:
        fn_1_7D58(player);
        break;
    case 2:
        fn_1_8DF8(player);
        break;
    case 3:
        if (fn_1_9C3C(player) != 0) {
            player->sub = 0;
            player->state = 1;
        }
        break;
    case 4:
        if (fn_1_A02C(player) != 0) {
            player->sub = 0;
            player->state = 1;
        }
        break;
    case 5:
        if (fn_1_A48C(player) != 0) {
            player->sub = 0;
            player->state = 1;
        }
        break;
    case 6:
        if (fn_1_A87C(player) != 0) {
            player->sub = 0;
            player->state = 1;
        }
        break;
    }
    mdl = player->mdl;
    if (player->unk98 != player->unk9A) {
        if (Hu3DMotionShiftIDGet(mdl) < 0) {
            if (player->unk98 == 6 || player->unk98 == 7 || player->unk98 == 8 || player->unk98 == 9 || player->unk98 == 10) {
                Hu3DModelAttrReset(mdl, 0x40000200);
                Hu3DMotionOverlayReset(mdl);
            }
            fn_1_7938(player);
        }
    } else if (player->unk98 == 0x1C) {
        if (Hu3DMotionTimeGet(mdl) >= Hu3DMotionMaxTimeGet(mdl)) {
            Hu3DMotionTimeSet(mdl, 75.0f);
        }
    }
    if (w->stage < 4) {
        player->pos.x = M562_CLAMP(player->pos.x, -575.0f, 575.0f);
        player->pos.z = M562_CLAMP(player->pos.z, -450.0f, 450.0f);
    } else {
        player->pos.x = M562_CLAMP(player->pos.x, -1075.0f, 1075.0f);
        player->pos.z = M562_CLAMP(player->pos.z, -350.0f, 550.0f);
    }
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(player->obj, player->unkAC.x, player->unkAC.y, player->unkAC.z);
    player->hookRValid = 0;
    player->hookLValid = 0;
    return 0;
}

static void fn_1_7938(M562PlayerObj *player)
{
    s16 mdl = player->mdl;
    float rate;

    if (player->unk9A == 6 || player->unk9A == 7 || player->unk9A == 8 || player->unk9A == 9 || player->unk9A == 10) {
        player->unk98 = player->unk9A;
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DModelAttrReset(mdl, 0x40000200);
        switch (player->unk9A) {
        case 6: {
            u32 attr;
            if (player->unk9C != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, player->obj->mtnId[0], 0.0f, 4.0f, attr);
            Hu3DMotionOverlaySet(mdl, player->obj->mtnId[player->unk98]);
            if (player->unk9C != 0) {
                Hu3DModelAttrSet(mdl, 0x40000200);
                return;
            }
            break;
        }
        case 7: {
            u32 attr;
            if (player->unk9C != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, player->obj->mtnId[1], 0.0f, 4.0f, attr);
            Hu3DMotionOverlaySet(mdl, player->obj->mtnId[player->unk98]);
            if (player->unk9C != 0) {
                Hu3DModelAttrSet(mdl, 0x40000200);
                return;
            }
            break;
        }
        case 8: {
            u32 attr;
            if (player->unk9C != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, player->obj->mtnId[2], 0.0f, 4.0f, attr);
            Hu3DMotionOverlaySet(mdl, player->obj->mtnId[player->unk98]);
            if (player->unk9C != 0) {
                Hu3DModelAttrSet(mdl, 0x40000200);
                return;
            }
            break;
        }
        case 9: {
            u32 attr;
            if (player->unk9C != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, player->obj->mtnId[3], 0.0f, 4.0f, attr);
            Hu3DMotionOverlaySet(mdl, player->obj->mtnId[player->unk98]);
            if (player->unk9C != 0) {
                Hu3DModelAttrSet(mdl, 0x40000200);
                return;
            }
            break;
        }
        case 10: {
            u32 attr;
            if (player->unk9C != 0) {
                attr = 0x40000001;
            } else {
                attr = 0;
            }
            Hu3DMotionShiftSet(mdl, player->obj->mtnId[0], 0.0f, 4.0f, attr);
            Hu3DMotionOverlaySet(mdl, player->obj->mtnId[player->unk98]);
            if (player->unk9C != 0) {
                Hu3DModelAttrSet(mdl, 0x40000200);
                return;
            }
            break;
        }
        }
    } else {
        u32 attr;
        rate = (player->unk98 == 0x1C) ? 15.0f : 4.0f;
        player->unk98 = player->unk9A;
        Hu3DModelAttrReset(mdl, 0x40000001);
        if (player->unk9C != 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(mdl, player->obj->mtnId[player->unk98], 0.0f, rate, attr);
    }
}

PORT_GLOBAL void fn_1_7D58(M562PlayerObj *player)
{
    M562Work *w = player->work;
    M562PlayerInput *in = &player->input;
    float sq;
    float ang;
    float mul;
    float t;
    Vec move;
    M562FireObj *fire;
    M562BossBomb *bomb;

    sq = (float)in->stkX * (float)in->stkX + (float)in->stkY * (float)in->stkY;
    player->unkC0 = 10.0f * (sqrtf(sq) / 56.0f);
    ang = 0.0f;
    if (player->unkC0 >= 0.001f && player->mode != 4) {
        ang = M562_ANGW(in->stkX, -in->stkY);
    }
    switch (player->mode) {
    case 0:
        player->unk9A = 0;
        player->unk9C = 1;
        if (player->unkC0 >= 0.001f) {
            if (player->unkC0 > 6.0f) {
                player->unk9A = 2;
                player->unk9C = 1;
            } else {
                player->unk9A = 1;
                player->unk9C = 1;
            }
            player->unk94 = ang;
        }
        fn_1_710C(player);
        if ((in->btnDown & 0x100) != 0) {
            player->unk9A = 3;
            player->unk9C = 0;
            player->jumpSpd = sqrtf(600.0f);
            player->mode = 1;
        } else if ((in->btnDown & 0x200) != 0 && (w->stage == 1 || w->stage == 4)) {
            player->unk9A = 5;
            player->unk9C = 0;
            fn_1_89B0(player);
            if (w->stage == 1) {
                fire = player->holdFire;
                if (fire) {
                    if (fire->state < 5) {
                        player->timerA = 0;
                        player->mode = 4;
                        player->unk94 = player->rotY;
                    } else {
                        player->holdFire = NULL;
                    }
                }
            } else if (w->stage == 4 && (bomb = player->holdBomb)) {
                player->timerA = 0;
                player->mode = 4;
                player->unk94 = player->rotY;
            }
            if (!player->holdFire && !player->holdBomb) {
                player->mode = 5;
            }
        }
        break;
    case 1:
        if ((in->btn & 0x100) == 0 && player->jumpSpd > 0.0f) {
            player->jumpSpd *= 0.5f;
        }
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
            player->pos.y = 0.0f;
            player->jumpSpd = 0.0f;
            player->unk9A = 4;
            player->unk9C = 0;
            player->mode = 2;
        }
        if (player->unkC0 >= 0.001f) {
            player->unk94 = ang;
        }
        break;
    case 2:
        if (player->unk98 == 4) {
            player->unk9A = 0;
            player->unk9C = 1;
            player->mode = 0;
        }
        if (player->unkC0 >= 0.001f) {
            player->unk94 = ang;
        }
        break;
    case 3:
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
            player->pos.y = 0.0f;
            player->jumpSpd = 0.0f;
            player->unk9A = 4;
            player->unk9C = 0;
            player->mode = 2;
        }
        if (player->unkC0 >= 0.001f) {
            player->unk94 = ang;
        }
        break;
    case 4:
        player->unkC0 = 0.0f;
        t = (float)player->timerA / 30.0f;
        fn_1_8C50(player, t);
        if (++player->timerA >= 0x1E) {
            fn_1_8C50(player, 1.0f);
            player->unk9A = 6;
            player->unk9C = 1;
            player->timerA = 0;
            player->state = 2;
            player->mode = 0;
        }
        break;
    case 5:
        player->unkC0 = 0.0f;
        if (player->unk98 == 5) {
            if (Hu3DMotionTimeGet(player->mdl) >= Hu3DMotionMaxTimeGet(player->mdl)) {
                player->unk9A = 0;
                player->unk9C = 1;
                player->mode = 0;
            }
        }
        break;
    }
    player->rotY = fn_1_36EC(player->unk94, player->rotY, 0.4f);
    mul = (player->invuln != 0) ? 0.5f : 1.0f;
    move.x = mul * (player->unkC0 * sin(3.141592653589793 * player->rotY / 180.0));
    move.z = mul * (player->unkC0 * cos(3.141592653589793 * player->rotY / 180.0));
    player->pos.x += move.x;
    player->pos.z += move.z;
    player->unkAC.y = player->rotY;
}

static s32 fn_1_89B0(M562PlayerObj *player)
{
    M562Work *w = player->work;
    M562FireMain *fm = (M562FireMain *)((char *)w + 0x88C);
    M562BossObj *boss = M562_BOSSOBJ(w);
    M562BossBombMgr *mgr = &boss->bombs;
    s32 i;

    player->holdFire = NULL;
    player->holdBomb = NULL;
    if (w->stage == 1) {
        for (i = 0; i < 0x23; i++) {
            M562FireObj *fire = &fm->obj[i];
            if (fire->state != 7 && fn_1_8ACC(&player->pos, &fire->pos, player->rotY) != 0) {
                player->holdFire = fire;
                return 1;
            }
        }
    } else if (w->stage == 4) {
        for (i = 0; i < 5; i++) {
            M562BossBomb *bomb = &mgr->bomb[i];
            if (fn_1_8ACC(&player->pos, &bomb->pos, player->rotY) != 0 && bomb->state >= 5 && bomb->state < 9) {
                player->holdBomb = bomb;
                return 1;
            }
        }
    }
    return 0;
}

static s32 fn_1_8ACC(Vec *a, Vec *b, float angle)
{
    Vec diff;
    Vec dir;
    Vec look;
    float mag;
    float dot;

    PSVECSubtract(b, a, &diff);
    diff.y = 0.0f;
    mag = PSVECMag(&diff);
    if (mag < 150.0f) {
        if (!diff.x && !diff.z) {
            diff.z = 1.0f;
        }
        PSVECNormalize(&diff, &dir);
        look.x = sin(3.141592653589793 * angle / 180.0);
        look.y = 0.0f;
        look.z = cos(3.141592653589793 * angle / 180.0);
        dot = PSVECDotProduct(&dir, &look);
        if (dot >= cos(1.0471975511965976)) {
            return 1;
        }
    }
    return 0;
}

static void fn_1_8C50(M562PlayerObj *player, float t)
{
    M562Work *w = player->work;
    M562FireObj *fire = player->holdFire;
    M562BossBomb *bomb = player->holdBomb;
    Vec pos;
    Vec diff;
    Mtx *hook;

    hook = fn_1_7044(player);
    Hu3DMtxTransGet(*hook, &pos);
    if (w->stage == 1) {
        PSVECSubtract(&pos, &fire->pos, &diff);
        PSVECScale(&diff, &diff, t);
        PSVECAdd(&fire->pos, &diff, &fire->pos);
        fire->angle = fn_1_36EC(player->rotY, fire->angle, 1.0f - t);
        fire->rot.y = fire->angle;
        fire->state = 4;
        fire->subState = 0;
        fire->timer = 0;
        if (fire->fxStep >= 3 && (player->state == 1 || player->state == 2) && player->blink == 0) {
            player->timerA = 0;
            player->mode = 0;
            player->sub = 0;
            player->state = 4;
            return;
        }
        return;
    }
    if (w->stage == 4) {
        PSVECSubtract(&pos, &bomb->pos, &diff);
        PSVECScale(&diff, &diff, t);
        PSVECAdd(&bomb->pos, &diff, &bomb->pos);
    }
}

static void fn_1_8DF8(M562PlayerObj *player)
{
    M562Work *w = player->work;
    M562PlayerInput *in = &player->input;
    float sq;
    float ang;
    float mul;
    Vec move;

    fn_1_99F4(player);
    sq = (float)in->stkX * (float)in->stkX + (float)in->stkY * (float)in->stkY;
    player->unkC0 = 10.0f * (sqrtf(sq) / 56.0f);
    ang = 0.0f;
    if (player->unkC0 >= 0.001f) {
        ang = M562_ANGW(in->stkX, -in->stkY);
    }
    if (w->stage == 4) {
        player->unkC0 *= 0.6f;
    }
    switch (player->mode) {
    case 0:
        player->unk9A = 6;
        player->unk9C = 1;
        if (player->unkC0 >= 0.001f) {
            if (w->stage == 4) {
                player->unk9A = 7;
                player->unk9C = 1;
            } else if (player->unkC0 > 6.0f) {
                player->unk9A = 8;
                player->unk9C = 1;
            } else {
                player->unk9A = 7;
                player->unk9C = 1;
            }
            player->unk94 = ang;
        }
        fn_1_710C(player);
        if ((in->btnDown & 0x100) != 0) {
            player->unk9A = 9;
            player->unk9C = 0;
            player->jumpSpd = sqrtf(600.0f);
            player->mode = 1;
        } else if ((in->btnDown & 0x200) != 0 || w->mode > 4) {
            player->unk9A = 0xB;
            player->unk9C = 0;
            player->mode = 4;
        }
        break;
    case 1:
        if ((in->btn & 0x100) == 0 && player->jumpSpd > 0.0f) {
            player->jumpSpd *= 0.5f;
        }
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        if ((in->btnDown & 0x200) != 0 || w->mode > 4) {
            player->unk9A = 0xB;
            player->unk9C = 0;
            player->mode = 5;
        } else {
            if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
                player->pos.y = 0.0f;
                player->jumpSpd = 0.0f;
                player->unk9A = 0xA;
                player->unk9C = 0;
                player->mode = 2;
                CharModelLandDustCreate(player->charNo, &player->pos);
                CharFXPlay(player->charNo, 0x96);
            }
            if (player->unkC0 >= 0.001f) {
                player->unk94 = ang;
            }
        }
        break;
    case 2:
        if (player->unk98 == 0xA) {
            player->unk9A = 6;
            player->unk9C = 1;
            player->mode = 0;
        }
        if (player->unkC0 >= 0.001f) {
            player->unk94 = ang;
        }
        break;
    case 3:
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        if ((in->btnDown & 0x200) != 0 || w->mode > 4) {
            player->unk9A = 0xB;
            player->unk9C = 0;
            player->mode = 5;
        } else {
            if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
                player->pos.y = 0.0f;
                player->jumpSpd = 0.0f;
                player->unk9A = 0xA;
                player->unk9C = 0;
                player->mode = 2;
                CharModelLandDustCreate(player->charNo, &player->pos);
                CharFXPlay(player->charNo, 0x96);
            }
            if (player->unkC0 >= 0.001f) {
                player->unk94 = ang;
            }
        }
        break;
    case 4:
        if (player->unk98 == 0xB) {
            fn_1_9AEC(player);
            player->unk9A = 0;
            player->unk9C = 1;
            player->state = 1;
            player->mode = 0;
        }
        break;
    case 5:
        if (player->unk98 == 0xB) {
            fn_1_9AEC(player);
            player->unk9A = 3;
            player->unk9C = 0;
            player->state = 1;
            player->mode = 1;
        }
        break;
    }
    player->rotY = fn_1_36EC(player->unk94, player->rotY, 0.4f);
    mul = (player->invuln != 0) ? 0.5f : 1.0f;
    move.x = mul * (player->unkC0 * sin(3.141592653589793 * player->rotY / 180.0));
    move.z = mul * (player->unkC0 * cos(3.141592653589793 * player->rotY / 180.0));
    player->pos.x += move.x;
    player->pos.z += move.z;
    player->unkAC.y = player->rotY;
}

static void fn_1_99F4(M562PlayerObj *player)
{
    M562Work *w = player->work;
    M562FireObj *fire = player->holdFire;
    M562BossBomb *bomb = player->holdBomb;
    Vec pos;
    Mtx *hook;

    hook = fn_1_7044(player);
    Hu3DMtxTransGet(*hook, &pos);
    if (w->stage == 1) {
        if (fire) {
            fire->pos = pos;
            fire->angle = fire->angleGoal = player->rotY;
            fire->rot.y = fire->angle;
            return;
        }
    }
    else if (w->stage == 4) {
        if (bomb) {
            bomb->pos = pos;
        }
    }
}

static void fn_1_9AEC(M562PlayerObj *player)
{
    M562Work *w = player->work;
    M562FireObj *fire = player->holdFire;
    M562BossBomb *bomb = player->holdBomb;

    if (w->stage == 1) {
        if (fire) {
            fire->state = 5;
            fire->subState = 0;
            fire->timer = 0;
        }
    } else if (w->stage == 4 && bomb) {
        bomb->velX = 0.8f * (10.0 * sin(3.141592653589793 * player->rotY / 180.0));
        bomb->velZ = 0.8f * (10.0 * cos(3.141592653589793 * player->rotY / 180.0));
        bomb->velY = 20.0f;
    }
    player->holdFire = NULL;
    player->holdBomb = NULL;
}

static s32 fn_1_9C3C(M562PlayerObj *player)
{
    s32 done = 0;

    switch (player->mode) {
    case 0:
        player->hp--;
        omVibrate(player->padNo, 0x1E, 4, 2);
        if (player->holdFire || player->holdBomb) {
            fn_1_9AEC(player);
        }
        player->unk9A = 0xC;
        player->unk9C = 1;
        player->jumpSpd = sqrtf(1200.0f);
        player->mode = 1;
    case 1:
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
            player->pos.y = 0.0f;
            player->jumpSpd = 0.0f;
            player->unk9A = 0xE;
            player->unk9C = 1;
            player->timerA = 0x3C;
            player->mode = 2;
        }
        break;
    case 2:
        if (player->timerA-- <= 0) {
            player->unk9A = 0xF;
            player->unk9C = 0;
            player->timerA = 0x3C;
            player->mode = 3;
        }
        break;
    case 3:
        if (player->unk98 == 0xF) {
            if (Hu3DMotionTimeGet(player->mdl) >= Hu3DMotionMaxTimeGet(player->mdl)) {
                player->timerA = 0;
                player->mode = 0;
                player->blink = 0x5A;
                done = 1;
            }
        }
        break;
    }
    return done;
}

static s32 fn_1_A02C(M562PlayerObj *player)
{
    s32 done = 0;

    switch (player->mode) {
    case 0:
        player->hp--;
        omVibrate(player->padNo, 0x1E, 4, 2);
        CharFXPlay(player->charNo, 0x1F9);
        if (player->holdFire || player->holdBomb) {
            fn_1_9AEC(player);
        }
        player->unk9A = 0xD;
        player->unk9C = 1;
        player->jumpSpd = sqrtf(1200.0f);
        player->mode = 1;
    case 1:
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
            player->pos.y = 0.0f;
            player->jumpSpd = 0.0f;
            player->unk9A = 0xE;
            player->unk9C = 1;
            player->timerA = 0x3C;
            player->mode = 2;
        }
        break;
    case 2:
        if (player->pos.y > 0.0f) {
            player->jumpSpd -= 1.5f;
            player->pos.y += player->jumpSpd;
        } else {
            player->jumpSpd = 0.0f;
            player->pos.y = 0.0f;
        }
        if (player->timerA-- <= 0) {
            player->unk9A = 0xF;
            player->unk9C = 0;
            player->timerA = 0x3C;
            player->mode = 3;
        }
        break;
    case 3:
        if (player->unk98 == 0xF) {
            if (Hu3DMotionTimeGet(player->mdl) >= Hu3DMotionMaxTimeGet(player->mdl)) {
                player->timerA = 0;
                player->mode = 0;
                player->blink = 0x5A;
                done = 1;
            }
        }
        break;
    }
    return done;
}

static s32 fn_1_A48C(M562PlayerObj *player)
{
    s32 done = 0;
    float ph;
    float maxT;

    switch (player->mode) {
    case 0:
        player->hp--;
        omVibrate(player->padNo, 0x1E, 4, 2);
        if (player->holdFire || player->holdBomb) {
            fn_1_9AEC(player);
        }
        player->unk94 = player->rotY = 0.0f;
        player->unkAC.y = player->rotY;
        Hu3DModelPosSet(player->mdl64, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelAttrReset(player->mdl64, 1);
        player->unk9A = 0x11;
        player->unk9C = 0;
        player->timerA = 0;
        player->mode = 1;
    case 1:
        ph = (float)player->timerA / 93.0f;
        Hu3DModelPosSet(player->mdl64, player->pos.x,
                        player->pos.y + 200.0 * sin(3.141592653589793 * (180.0f * ph) / 180.0), player->pos.z);
        if (++player->timerA >= 0x5D) {
            Hu3DModelAttrSet(player->mdl64, 1);
            player->unk9A = 0xE;
            player->unk9C = 1;
            player->timerA = 0x3C;
            player->mode = 2;
        }
        break;
    case 2:
        if (player->pos.y > 0.0f) {
            player->jumpSpd -= 1.5f;
            player->pos.y += player->jumpSpd;
        } else {
            player->jumpSpd = 0.0f;
            player->pos.y = 0.0f;
        }
        if (player->timerA-- <= 0) {
            player->unk9A = 0xF;
            player->unk9C = 0;
            player->timerA = 0x3C;
            player->mode = 3;
        }
        break;
    case 3:
        if (player->unk98 == 0xF) {
            maxT = Hu3DMotionMaxTimeGet(player->mdl);
            if (Hu3DMotionTimeGet(player->mdl) >= maxT) {
                player->timerA = 0;
                player->mode = 0;
                player->blink = 0x5A;
                done = 1;
            }
        }
        break;
    }
    return done;
}

static s32 fn_1_A87C(M562PlayerObj *player)
{
    M562KoopaObj *koopa = M562_KOOPA(player->work);
    s32 done = 0;

    switch (player->mode) {
    case 0:
        player->hp--;
        omVibrate(player->padNo, 0x1E, 4, 2);
        if (player->holdFire || player->holdBomb) {
            fn_1_9AEC(player);
        }
        player->unk9A = 0xC;
        player->unk9C = 1;
        player->jumpSpd = sqrtf(1200.0f);
        player->mode = 1;
    case 1:
        player->jumpSpd -= 1.5f;
        player->pos.y += player->jumpSpd;
        player->pos.x += 10.0 * sin(3.141592653589793 * koopa->rotY / 180.0);
        player->pos.z += 10.0 * cos(3.141592653589793 * koopa->rotY / 180.0);
        if (player->jumpSpd < 0.0f && player->pos.y <= 0.0f) {
            player->pos.y = 0.0f;
            player->jumpSpd = 0.0f;
            player->unk9A = 0xE;
            player->unk9C = 1;
            player->timerA = 0x3C;
            player->mode = 2;
        }
        break;
    case 2:
        if (player->pos.y > 0.0f) {
            player->jumpSpd -= 1.5f;
            player->pos.y += player->jumpSpd;
        } else {
            player->jumpSpd = 0.0f;
            player->pos.y = 0.0f;
        }
        if (player->timerA-- <= 0) {
            player->unk9A = 0xF;
            player->unk9C = 0;
            player->timerA = 0x3C;
            player->mode = 3;
        }
        break;
    case 3:
        if (player->unk98 == 0xF) {
            if (Hu3DMotionTimeGet(player->mdl) >= Hu3DMotionMaxTimeGet(player->mdl)) {
                player->timerA = 0;
                player->mode = 0;
                player->blink = 0x5A;
                done = 1;
            }
        }
        break;
    }
    return done;
}

void fn_1_AD68(M562PlayerObj *player)
{
    if (player->state == 2) {
        if (player->mode < 3) {
            player->mode = 3;
        }
    } else {
        player->mode = 3;
    }
}

s32 fn_1_AD98(M562PlayerObj *player, Vec *dir, float rate)
{
    s32 done = 0;
    Vec look;
    Vec want;
    float angle;
    float diff;
    float goal;
    float goal2;
    float absAng;
    float dp;
    float ac;

    look.x = sin(3.141592653589793 * player->rotY / 180.0);
    look.y = 0.0f;
    look.z = cos(3.141592653589793 * player->rotY / 180.0);
    want.x = dir->x;
    want.y = 0.0f;
    want.z = dir->z;
    if (want.x || want.z) {
        PSVECNormalize(&want, &want);
    } else {
        want.z = 1.0f;
    }
    dp = PSVECDotProduct(&look, &want);
    ac = acos(dp);
    angle = 180.0 * (ac / 3.141592653589793);
    diff = 180.0 * (atan2(want.x, want.z) / 3.141592653589793);
    if (diff > 180.0f) {
        goal = diff - 360.0f;
    } else {
        if (diff <= -180.0f) {
            goal2 = 360.0f + diff;
        } else {
            goal2 = diff;
        }
        goal = goal2;
    }
    if (angle >= 0.0f) {
        absAng = angle;
    } else {
        absAng = -angle;
    }
    if (absAng > 3.0f) {
        player->unk9A = 1;
        player->unk9C = 1;
        player->rotY = fn_1_36EC(goal, player->rotY, rate);
        player->unkAC.y = player->rotY;
    } else {
        player->unk9A = 0;
        player->unk9C = 1;
        done = 1;
    }
    return done;
}

static void fn_1_B07C(M562PlayerInput *in, s32 idx, M562PlayerObj *player)
{
    memset(in, 0, 0x1C);
    in->player = player;
    in->padNo = GwPlayerConf[idx].padNo;
}

static void fn_1_B0E0(M562PlayerInput *in)
{
    memset(in, 0, 0x1C);
}

static void fn_1_B110(M562PlayerInput *in)
{
    s32 ax;
    s32 vx;
    s32 ay;
    s32 vy;

    in->btn = HuPadBtn[in->padNo];
    in->btnDown = HuPadBtnDown[in->padNo];
    in->btnRep = HuPadBtnRep[in->padNo];
    in->stkX = HuPadStkX[in->padNo];
    if (in->stkX >= 0) {
        ax = in->stkX;
    } else {
        ax = -in->stkX;
    }
    if (ax < 10) {
        vx = 0;
    } else {
        vx = in->stkX;
    }
    in->stkX = vx;
    in->stkY = HuPadStkY[in->padNo];
    if (in->stkY >= 0) {
        ay = in->stkY;
    } else {
        ay = -in->stkY;
    }
    if (ay < 10) {
        vy = 0;
    } else {
        vy = in->stkY;
    }
    in->stkY = vy;
    in->subStkX = HuPadSubStkX[in->padNo];
    in->subStkY = HuPadSubStkY[in->padNo];
    in->trigL = HuPadTrigL[in->padNo];
    in->trigR = HuPadTrigR[in->padNo];
    in->dStk = HuPadDStk[in->padNo];
    in->dStkRep = HuPadDStkRep[in->padNo];
}

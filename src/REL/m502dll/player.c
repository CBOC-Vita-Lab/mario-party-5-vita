#define HU_ORIG_CharFXPlay
#include "REL/m502dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "string.h"

s32 fn_1_198(s32 id);
void fn_1_218(s32 id, s16 pan);
void fn_1_2E08(void *stage, float a);
void fn_1_3298(void *stage);
void fn_1_6CFC(s16 layer, s16 row, s16 col, Vec *pos);
void fn_1_6E1C(Vec *pos, s16 *layer, s16 *row, s16 *col);
s32 fn_1_70B0(void *field, s16 layer, s16 row, s16 col, s16 hit);

void fn_1_38E0(M502Player *player, s32 idx, M502Slot *slot);
void fn_1_3B88(M502Player *player);
s32 fn_1_3BF4(M502Player *player);
static s32 fn_1_3D50(M502Player *player);
static s32 fn_1_3FA0(M502Player *player);
static s32 fn_1_402C(M502Player *player);
static void fn_1_40D8(M502Player *player);
static void fn_1_44B8(M502Player *player);
static void fn_1_46CC(M502Player *player);
static void fn_1_4874(M502Player *player);
static void fn_1_4A1C(M502Player *player);
static s32 fn_1_4E70(M502Player *player);
static void fn_1_5384(M502Player *player);
static void fn_1_5510(M502Player *player);
static void fn_1_561C(M502Player *player, s16 *layer, s16 *row, s16 *col);
void fn_1_57B4(M502Ai *ai, s32 idx, M502Input *input);
void fn_1_5818(M502Ai *ai);
void fn_1_5848(M502Ai *ai);

extern s32 lbl_1_data_B60[8]; // camera.c

extern M502Game *lbl_1_data_0; // m502.c

s16 lbl_1_data_C38[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0 };

u32 lbl_1_data_C54[13][11] = {
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x00870055, 0x008C0008, 0x008C0009, 0x008C000A, 0x008C001D, 0x008C0007 },
    { 0x00330000, 0x00330001, 0x00330002, 0x00330003, 0x00330004, 0x002E0055, 0x00330008, 0x00330009, 0x0033000A, 0x0033001D, 0x00330007 },
    { 0x00B70000, 0x00B70001, 0x00B70002, 0x00B70003, 0x00B70004, 0x00B20055, 0x00B70008, 0x00B70009, 0x00B7000A, 0x00B7001D, 0x00B70007 },
    { 0x00ED0000, 0x00ED0001, 0x00ED0002, 0x00ED0003, 0x00ED0004, 0x00E80055, 0x00ED0008, 0x00ED0009, 0x00ED000A, 0x00ED001D, 0x00ED0007 },
    { 0x00E60000, 0x00E60001, 0x00E60002, 0x00E60003, 0x00E60004, 0x00E10055, 0x00E60008, 0x00E60009, 0x00E6000A, 0x00E6001D, 0x00E60007 },
    { 0x00170000, 0x00170001, 0x00170002, 0x00170003, 0x00170004, 0x00120055, 0x00170008, 0x00170009, 0x0017000A, 0x0017001D, 0x00170007 },
    { 0x00E00000, 0x00E00001, 0x00E00002, 0x00E00003, 0x00E00004, 0x00DB0055, 0x00E00008, 0x00E00009, 0x00E0000A, 0x00E0001D, 0x00E00007 },
    { 0x002D0000, 0x002D0001, 0x002D0002, 0x002D0003, 0x002D0004, 0x00280055, 0x002D0008, 0x002D0009, 0x002D000A, 0x002D001D, 0x002D0007 },
    { 0x00C90000, 0x00C90001, 0x00C90002, 0x00C90003, 0x00C90004, 0x00C40055, 0x00C90008, 0x00C90009, 0x00C9000A, 0x00C9001D, 0x00C90007 },
    { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x009C0055, 0x00B00008, 0x00B00009, 0x00B0000A, 0x00B0001D, 0x00B00007 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x00870055, 0x008C0008, 0x008C0009, 0x008C000A, 0x008C001D, 0x008C0007 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x00870055, 0x008C0008, 0x008C0009, 0x008C000A, 0x008C001D, 0x008C0007 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x00870055, 0x008C0008, 0x008C0009, 0x008C000A, 0x008C001D, 0x008C0007 },
};

float lbl_1_data_E90 = -9300.0f;
float lbl_1_data_E94 = -8850.0f;

void fn_1_38E0(M502Player *player, s32 idx, M502Slot *slot)
{
    M502Game *game;
    OMOBJ *obj;
    u16 i;
    void *field;

    game = slot->game;
    field = &slot->field;
    obj = NULL;
    memset(player, 0, sizeof(M502Player));
    player->slot = slot;
    player->idx = idx;
    player->grp = GwPlayerConf[player->idx].grp;
    player->charNo = GwPlayerConf[player->idx].charNo;
    obj = omAddObjEx(game->process, 100, 1, 11, -1, NULL);
    player->obj = obj;
    player->active = 0;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    CharModelStepFxSet(player->charNo, 0);
    CharEffectLayerSet(4);
    for (i = 0; i < 11; i++) {
        s16 motId = CharMotionCreate(player->charNo, lbl_1_data_C54[player->charNo][i]);
        obj->mtnId[i] = motId;
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelCameraSet(obj->mdlId[0], lbl_1_data_B60[idx]);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
    fn_1_6400(&player->input, idx, player);
    player->col = 1;
    CharMotionUpdateSet(player->charNo, lbl_1_data_C54[0][4], 0);
    CharMotionUpdateSet(player->charNo, lbl_1_data_C54[0][3], 0);
}

void fn_1_3B88(M502Player *player)
{
    fn_1_6478(&player->input);
    if (player->obj != 0) {
        CharModelKill(player->charNo);
        omDelObjEx(HuPrcCurrentGet(), player->obj);
        player->obj = 0;
    }
    memset(player, 0, sizeof(M502Player));
}

s32 fn_1_3BF4(M502Player *player)
{
    M502Game *game;
    s32 ret;
    s32 pan;
    s32 pan2;
    s32 pan3;

    game = player->slot->game;
    if (game->state == 7) {
        player->active = 0;
    }
    ret = 0;
    if (player->active != 0) {
        fn_1_64B8(&player->input);
    } else {
        player->input.btn = player->input.btnDown = player->input.stkX = 0;
    }
    switch (player->state) {
        case 0:
            CharModelVoicePanSet(player->charNo, 0x40);
            if (game->state >= 2 && game->state != 8) {
                player->active = 1;
                player->state = 1;
            }
            break;
        case 1:
            if (player->idx == 0) {
                pan = 0x28;
            } else {
                if (player->idx == 1) {
                    pan2 = 0x38;
                } else {
                    if (player->idx == 2) {
                        pan3 = 0x48;
                    } else {
                        pan3 = 0x58;
                    }
                    pan2 = pan3;
                }
                pan = pan2;
            }
            CharModelVoicePanSet(player->charNo, pan);
            if (fn_1_3D50(player) != 0) {
                ret = 1;
            }
            break;
        case 2:
            fn_1_3D50(player);
            break;
    }
    return ret;
}

static s32 fn_1_3D50(M502Player *player)
{
    M502Game *game;
    s16 layer, row, col;
    s32 ret;
    s32 pan;
    s32 pan2;
    s32 pan3;
    void *stage;

    game = player->slot->game;
    stage = &player->slot->stage;
    ret = 0;
    fn_1_561C(player, &layer, &row, &col);
    switch (player->mode) {
        case 4:
            break;
        case 0:
            if (fn_1_402C(player) != 0 && row > 0) {
                player->mode = 1;
            }
            break;
        case 1:
            if (fn_1_3FA0(player) != 0 && row <= 0) {
                player->mode = 0;
            }
            break;
        case 2:
            fn_1_40D8(player);
            break;
        case 3:
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[10], 0.0f, 4.0f, 0);
            player->mode = 4;
            break;
    }
    if (player->mode < 2 && player->obj->trans.y < -9420.0f) {
        if (player->idx == 0) {
            pan = 0x28;
        } else {
            if (player->idx == 1) {
                pan2 = 0x38;
            } else {
                if (player->idx == 2) {
                    pan3 = 0x48;
                } else {
                    pan3 = 0x58;
                }
                pan2 = pan3;
            }
            pan = pan2;
        }
        fn_1_218(fn_1_198(0x630), pan);
        fn_1_3298(stage);
        player->mode = 2;
        player->phase = 0;
        player->timer = 0;
        player->fallVel = -36.5f;
        player->flag74 = 0;
        ret = 1;
        if (game->unk5008 == 0) {
            game->frame = 0;
            game->unk5008 = 1;
        }
    }
    if (player->mode < 2) {
        switch (game->state) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
            case 11:
            case 12:
                fn_1_5510(player);
                break;
        }
    }
    return ret;
}

static s32 fn_1_3FA0(M502Player *player)
{
    s32 ret;

    ret = 0;
    switch (player->state2) {
        case 0:
            fn_1_44B8(player);
            break;
        case 3:
            fn_1_4A1C(player);
            break;
        case 4:
            if (fn_1_4E70(player) != 0) {
                ret = 1;
            }
            break;
    }
    return ret;
}

static s32 fn_1_402C(M502Player *player)
{
    s32 ret;

    ret = 0;
    switch (player->state2) {
        case 0:
            fn_1_44B8(player);
            break;
        case 1:
            fn_1_46CC(player);
            break;
        case 2:
            fn_1_4874(player);
            break;
        case 3:
            fn_1_4A1C(player);
            break;
        case 4:
            if (fn_1_4E70(player) != 0) {
                ret = 1;
            }
            break;
    }
    return ret;
}

#define M502_ABS(x) (((x) >= 0.0f) ? (x) : -(x))

static void fn_1_40D8(M502Player *player)
{
    M502Slot *slot;
    M502Game *game;
    void *stage;
    float dist;
    float t;
    s32 pan;
    s32 pan2;
    s32 pan3;

    slot = player->slot;
    game = slot->game;
    stage = &slot->stage;
    switch (player->phase) {
        case 0:
            if (lbl_1_data_E90 - player->obj->trans.y >= 0.0f) {
                dist = lbl_1_data_E90 - player->obj->trans.y;
            } else {
                dist = -(lbl_1_data_E90 - player->obj->trans.y);
            }
            t = dist / 150.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            if (player->obj->trans.y < lbl_1_data_E90) {
                player->fallVel -= -2.4333334f * t;
                player->fallVel *= 0.9f;
            } else {
                player->fallVel += -4.866667f * t;
                player->fallVel *= 0.8f;
            }
            player->fallVel -= -0.24333334f * t;
            player->obj->trans.y += player->fallVel;
            if (player->fallVel > 0.0f && player->flag74 == 0) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[9], 0.0f, 4.0f, 0x40000001);
                player->flag74 = 1;
            }
            if (lbl_1_data_0->multi == 0) {
                if (player->timer++ > 180) {
                    player->obj->trans.y = lbl_1_data_E90;
                    player->timer = 0;
                    player->phase++;
                    if (player->idx == 0) {
                        pan = 0x28;
                    } else {
                        if (player->idx == 1) {
                            pan2 = 0x38;
                        } else {
                            if (player->idx == 2) {
                                pan3 = 0x48;
                            } else {
                                pan3 = 0x58;
                            }
                            pan2 = pan3;
                        }
                        pan = pan2;
                    }
                    fn_1_218(fn_1_198(0x632), pan);
                }
            }
            break;
        case 1:
            player->timer++;
            t = 0.8f * ((float)player->timer / 60.0f);
            fn_1_2E08(stage, t);
            player->obj->trans.y += 280.0f * t;
            if (player->timer > 60) {
                player->timer = 0;
                player->phase++;
            }
            break;
        case 2:
            break;
    }
}

static void fn_1_44B8(M502Player *player)
{
    Hu3DMotionSpeedSet(player->obj->mdlId[0], 1.0f);
    if (player->mode == 0) {
        if ((s8)player->input.stkX < 0 && player->col > 0) {
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 4.0f, 0x40000001);
            player->col--;
            player->state2 = 1;
        } else if ((s8)player->input.stkX > 0 && player->col < 2) {
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 4.0f, 0x40000001);
            player->col++;
            player->state2 = 2;
        }
    }
    if ((player->input.btnDown & 0x100) != 0) {
        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[3], 0.0f, 2.0f, 0);
        player->velY = 1300.0f;
        player->timer = 0;
        player->state2 = 3;
        player->holdFlag = 0;
        player->landed = 0;
    }
    if (player->obj->rot.y < 0.0f) {
        player->obj->rot.y += 15.0f;
    }
    if (player->obj->rot.y > 0.0f) {
        player->obj->rot.y -= 15.0f;
    }
}

static void fn_1_46CC(M502Player *player)
{
    float y;

    player->obj->trans.x -= 10.0f;
    player->obj->rot.y -= 15.0f;
    if (player->obj->rot.y < -90.0f) {
        y = -90.0f;
    } else {
        y = player->obj->rot.y;
    }
    player->obj->rot.y = y;
    if ((s8)player->input.stkX > 0 && player->col < 2) {
        player->col++;
        player->state2 = 2;
        return;
    }
    if (player->obj->trans.x < -300.0f + 300.0f * (float)player->col) {
        if ((s8)player->input.stkX < 0 && player->col > 0) {
            player->col--;
            return;
        }
        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 4.0f, 0x40000001);
        player->state2 = 0;
    }
}

static void fn_1_4874(M502Player *player)
{
    float y;

    player->obj->trans.x += 10.0f;
    player->obj->rot.y += 15.0f;
    if (player->obj->rot.y > 90.0f) {
        y = 90.0f;
    } else {
        y = player->obj->rot.y;
    }
    player->obj->rot.y = y;
    if ((s8)player->input.stkX < 0 && player->col > 0) {
        player->col--;
        player->state2 = 1;
        return;
    }
    if (player->obj->trans.x > -300.0f + 300.0f * (float)player->col) {
        if ((s8)player->input.stkX > 0 && player->col < 2) {
            player->col++;
            return;
        }
        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 4.0f, 0x40000001);
        player->state2 = 0;
    }
}

static void fn_1_4A1C(M502Player *player)
{
    float y;

    if (player->timer == 6) {
        if ((player->input.btn & 0x100) != 0) {
            player->holdFlag = 1;
        } else {
            player->holdFlag = 0;
        }
    }
    if (player->holdFlag != 0) {
        player->velY += -1600.0 * 0.016666668f;
    } else {
        player->velY += -7200.0 * 0.016666668f;
    }
    if (player->velY < -750.0f) {
        y = -750.0f;
    } else {
        y = player->velY;
    }
    player->velY = y;
    player->obj->trans.y += 1.35f * (0.016666668f * player->velY);
    fn_1_5384(player);
    if (player->timer >= 1 && (player->input.btnDown & 0x140) != 0 && player->obj->trans.y > player->floorY) {
        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[6], 0.0f, 8.0f, 0);
        player->timer = 0;
        player->state2 = 4;
        player->phase = 0;
        player->peakY = player->obj->trans.y;
    }
    if (player->landed != 0) {
        if (player->obj->trans.y <= player->floorY) {
            player->obj->trans.y = player->floorY;
            if ((s8)player->input.stkX < 0 && player->col > 0 && player->mode == 0) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 4.0f, 0x40000001);
                player->col--;
                player->landed = 0;
                player->state2 = 1;
            } else if ((s8)player->input.stkX > 0 && player->col < 2 && player->mode == 0) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 4.0f, 0x40000001);
                player->col++;
                player->landed = 0;
                player->state2 = 2;
            } else if (player->obj->trans.y <= player->floorY) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 4.0f, 0x40000001);
                {
                    Vec dustCopy;
                    Vec dust = { 0.0f, 0.0f, 0.0f };
                    Vec *p;

                    dust.x = player->obj->trans.x;
                    dust.y = player->obj->trans.y - 10.0f;
                    dust.z = player->obj->trans.z;
                    p = &dust;
                    dustCopy = *p;
                    CharModelLandDustCreate(player->charNo, &dustCopy);
                }
                CharFXPlay(player->charNo, 0x96);
                player->landed = 0;
                player->state2 = 0;
            }
        }
    }
    if (player->obj->rot.y < 0.0f) {
        player->obj->rot.y += 15.0f;
    }
    if (player->obj->rot.y > 0.0f) {
        player->obj->rot.y -= 15.0f;
    }
    player->timer++;
}

static s32 fn_1_4E70(M502Player *player)
{
    s16 layer, row, col;
    s16 hit16;
    s32 ret;
    s32 hit;
    s32 hit2;
    float dist2;
    float dist;

    ret = 0;
    switch (player->phase) {
        case 0:
            if (++player->timer >= 15 && Hu3DMotionEndCheck(player->obj->mdlId[0]) != 0) {
                player->phase = 1;
            }
            break;
        case 1:
            if (player->delay != 0) {
                player->delay--;
            } else {
                player->obj->trans.y += -36.5f;
            }
            fn_1_5384(player);
            if (player->landed != 0) {
                if (player->obj->trans.y <= player->floorY) {
                    player->obj->trans.y = player->floorY;
                    player->phase = 2;
                    fn_1_561C(player, &layer, &row, &col);
                    if (player->peakY - player->obj->trans.y >= 0.0f) {
                        dist = player->peakY - player->obj->trans.y;
                    } else {
                        dist = -(player->peakY - player->obj->trans.y);
                    }
                    dist2 = dist;
                    if (dist2 > 220.0f) {
                        hit = 3;
                    } else {
                        if (dist2 > 145.0f) {
                            hit2 = 2;
                        } else {
                            hit2 = 1;
                        }
                        hit = hit2;
                    }
                    hit16 = hit;
                    player->hitRow = hit16;
                    if (fn_1_70B0(&player->slot->field, layer, row, col, hit16) != 0) {
                        player->landed = 0;
                        player->phase = 3;
                    } else {
                        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[8], 0.0f, 0.0f, 0);
                    }
                }
            }
            break;
        case 2:
            if (Hu3DMotionEndCheck(player->obj->mdlId[0]) != 0) {
                if ((s8)player->input.stkX < 0 && player->col > 0 && player->mode == 0) {
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 4.0f, 0x40000001);
                    player->col--;
                    player->landed = 0;
                    player->state2 = 1;
                } else if ((s8)player->input.stkX > 0 && player->col < 2 && player->mode == 0) {
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 4.0f, 0x40000001);
                    player->col++;
                    player->landed = 0;
                    player->state2 = 2;
                } else if (player->obj->trans.y <= player->floorY) {
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 4.0f, 0x40000001);
                    player->landed = 0;
                    player->state2 = 0;
                }
            }
            break;
        case 3:
            if (player->delay != 0) {
                player->delay--;
            } else {
                player->obj->trans.y += -36.5f;
            }
            fn_1_5384(player);
            if (player->landed != 0) {
                if (player->obj->trans.y <= player->floorY) {
                    player->obj->trans.y = player->floorY;
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[8], 0.0f, 0.0f, 0);
                    ret = 1;
                    player->phase = 2;
                }
            }
            break;
    }
    if (player->obj->rot.y < 0.0f) {
        player->obj->rot.y += 15.0f;
    }
    if (player->obj->rot.y > 0.0f) {
        player->obj->rot.y -= 15.0f;
    }
    player->timer++;
    return ret;
}

static void fn_1_5384(M502Player *player)
{
    Vec cellPos;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec *p;
    M502Field *field;
    M502Cell *cell;
    s16 layer, row, col;

    p = &pos;
    cellPos = *p;
    field = &player->slot->field;
    if (player->landed == 0) {
        fn_1_561C(player, &layer, &row, &col);
        if (layer < 3) {
            cell = &field->cells[layer][col + row * 3];
            if (cell->state != 0 && cell->timerA >= 10000) {
                fn_1_6CFC(layer, row, col, &cellPos);
                player->landed = 1;
                player->floorY = cellPos.y;
            }
        } else if (layer == 7) {
            player->landed = 1;
            player->floorY = 300.0f * (float)(s16)(player->obj->trans.y / 300.0f);
        }
    }
}

static void fn_1_5510(M502Player *player)
{
    player->slot->camera.pos.x = player->slot->camera.target.x = player->slot->camera.posGoal.x = player->slot->camera.targetGoal.x = player->obj->trans.x;
    if (player->obj->trans.y > lbl_1_data_E94) {
        player->slot->camera.targetGoal.y = player->obj->trans.y - 70.0f;
        player->slot->camera.posGoal.y = 300.0f + player->obj->trans.y;
    } else {
        player->slot->camera.targetGoal.y = lbl_1_data_E94 - 70.0f;
        player->slot->camera.posGoal.y = 300.0f + lbl_1_data_E94;
    }
    if (player->mode == 0) {
        player->slot->camera.posGoal.z = 4550.0f;
        return;
    }
    player->slot->camera.posGoal.z = 3500.0f;
}

static void fn_1_561C(M502Player *player, s16 *layer, s16 *row, s16 *col)
{
    Vec pos;

    pos.x = player->obj->trans.x;
    pos.y = player->obj->trans.y;
    pos.z = player->obj->trans.z;
    pos.y -= 150.0f;
    pos.x = 300.0f * (s16)(pos.x / 300.0f);
    pos.y = 300.0f * (s16)(pos.y / 300.0f);
    pos.z = 300.0f * (s16)(pos.z / 300.0f);
    fn_1_6E1C(&pos, layer, row, col);
}

void fn_1_57B4(M502Ai *ai, s32 idx, M502Input *input)
{
    memset(ai, 0, sizeof(M502Ai));
    ai->input = input;
    ai->enable = GwPlayerConf[idx].type;
}

void fn_1_5818(M502Ai *ai)
{
    memset(ai, 0, sizeof(M502Ai));
}

void fn_1_5848(M502Ai *ai)
{
    M502Input *input;
    M502Player *player;

    input = ai->input;
    player = input->player;
    if (ai->enable != 0 && player->state == 1) {
        input->btn = input->btnDown = input->stkX = 0;
        if (ai->kind == 0) {
            fn_1_58E0(ai);
        } else if (ai->kind == 1) {
            fn_1_5EB8(ai);
        }
    }
}

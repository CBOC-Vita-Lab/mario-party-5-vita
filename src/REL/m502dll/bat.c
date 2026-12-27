#define HU_ORIG_Hu3D_NOPROTO
#include "REL/m502dll.h"

#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "humath.h"
#include "math.h"
#include "string.h"

extern s32 lbl_1_data_B60[8]; // camera.c
s32 fn_1_198(s32 id);
void fn_1_218(s32 id, s16 pan);
void fn_1_6CFC(s16 layer, s16 row, s16 col, Vec *pos);
void fn_1_6E1C(Vec *pos, s16 *layer, s16 *row, s16 *col);

static void fn_1_CB10(M502Bat *bat, u16 idx, M502BatGroup *group);
static void fn_1_CE54(M502Bat *bat);
static void fn_1_CEBC(M502Bat *bat);
static s32 fn_1_DE94(Vec *pos);

s16 lbl_1_bss_5090;

void fn_1_C468(M502BatGroup *group, M502Slot *slot)
{
    s32 i;

    memset(group, 0, sizeof(M502BatGroup));
    group->slot = slot;
    for (i = 0; i < 8; i++) {
        fn_1_CB10(&group->bats[i], i, group);
    }
    lbl_1_bss_5090 = 0;
}

void fn_1_C4F0(M502BatGroup *group)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        fn_1_CE54(&group->bats[i]);
    }
    memset(group, 0, sizeof(M502BatGroup));
}

void fn_1_C554(M502BatGroup *group)
{
    M502Player *player = &group->slot->player;
    Vec pos;
    float spread = 0.0f;
    s32 i;
    M502Bat *bat;

    switch (group->state) {
        case 0:
            fn_1_6CFC(0, 4, 1, &pos);
            if (player->obj->trans.y < pos.y) {
                for (i = 0; i < 8; i++) {
                    bat = &group->bats[i];
                    if (i % 4 == 0) {
                        spread = -300.0f + 600.0f * ((float)(rand8() % 256) / 255.0f);
                    }
                    if (i < 5) {
                        fn_1_6CFC(0, 8, 1, &pos);
                        pos.x = (spread + 30.0f * (float)(i % 4) + 20.0f * ((float)(rand8() % 256) / 255.0f)) - 30.0f;
                        pos.y -= 305.0f;
                        pos.z = -240.0f;
                        bat->pos = pos;
                        {
                            Vec init = { 0.0f, 0.0f, 180.0f };
                            Vec *p = &init;
                            bat->rot = *p;
                        }
                        bat->state = 0;
                        bat->offset.y = 0.0f;
                        Hu3DMotionSet(bat->model, bat->motion[0]);
                        Hu3DModelAttrReset(bat->model, 0x40000001);
                    } else {
                        bat->state = 3;
                    }
                }
                group->state++;
            }
            break;
        case 1:
            fn_1_6CFC(1, 4, 1, &pos);
            if (player->obj->trans.y < pos.y) {
                for (i = 0; i < 8; i++) {
                    bat = &group->bats[i];
                    if (i % 4 == 0) {
                        spread = -300.0f + 600.0f * ((float)(rand8() % 256) / 255.0f);
                    }
                    fn_1_6CFC(1, 8, 1, &pos);
                    pos.x = (spread + 30.0f * (float)(i % 4) + 20.0f * ((float)(rand8() % 256) / 255.0f)) - 30.0f;
                    pos.y -= 305.0f;
                    pos.z = -240.0f;
                    bat->pos = pos;
                    {
                        Vec init = { 0.0f, 0.0f, 180.0f };
                        Vec *p = &init;
                        bat->rot = *p;
                    }
                    bat->state = 0;
                    bat->offset.y = 0.0f;
                    Hu3DMotionSet(bat->model, bat->motion[0]);
                    Hu3DModelAttrReset(bat->model, 0x40000001);
                }
                group->state++;
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 8; i++) {
        fn_1_CEBC(&group->bats[i]);
    }
}

void fn_1_CAC8(M502BatGroup *group)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        group->bats[i].visible = 0;
        group->bats[i].state = 3;
    }
}

static void fn_1_CB10(M502Bat *bat, u16 idx, M502BatGroup *group)
{
    Vec pos;
    s16 model;

    memset(bat, 0, sizeof(M502Bat));
    bat->group = group;
    model = Hu3DModelCreateData(0x3C0085);
    bat->model = model;
    bat->motion[0] = Hu3DJointMotionData(model, 0x3C0086);
    bat->motion[1] = Hu3DJointMotionData(model, 0x3C0087);
    bat->motion[2] = Hu3DJointMotionData(model, 0x3C0088);
    Hu3DModelCameraSet(model, lbl_1_data_B60[group->slot->idx]);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelAttrSet(model, 1);
    bat->visible = 0;
    Hu3DModelScaleSet(model, 1.3f, 1.3f, 1.3f);
    {
        Vec init = { 0.0f, 0.0f, 0.0f };
        Vec *p = &init;
        pos = *p;
    }
    if (idx < 8) {
        fn_1_6CFC(0, 8, 1, &pos);
        pos.x = -390.0f + 780.0f * ((float)(rand8() % 256) / 255.0f);
    } else {
        fn_1_6CFC(1, 8, 1, &pos);
        pos.x = -390.0f + 780.0f * ((float)(rand8() % 256) / 255.0f);
    }
    pos.y -= 300.0f;
    pos.z = -300.0f;
    bat->pos = pos;
    {
        Vec init = { 0.0f, 0.0f, 180.0f };
        Vec *p = &init;
        bat->rot = *p;
    }
    Hu3DModelPosSet(model, bat->pos.x, bat->pos.y, bat->pos.z);
    Hu3DModelRotSet(model, bat->rot.x, bat->rot.y, bat->rot.z);
}

static void fn_1_CE54(M502Bat *bat)
{
    Hu3DModelAttrSet(bat->model, 0x40000002);
    Hu3DMotionKill(bat->motion[2]);
    Hu3DMotionKill(bat->motion[1]);
    Hu3DMotionKill(bat->motion[0]);
    Hu3DModelKill(bat->model);
    memset(bat, 0, sizeof(M502Bat));
}

// NONMATCHING: same logic as the original (structdiff STRUCT OK~); the original keeps one fewer float temp on the
// stack (nested clamp ternaries), so the frame offsets of the Vec locals differ by 4.
static void fn_1_CEBC(M502Bat *bat)
{
    M502Slot *slot = bat->group->slot;
    M502Player *player = &slot->player;
    M502Field *field = &slot->field;
    Vec check;
    Vec bot;
    Vec top;
    Vec scrBot;
    Vec scrTop;
    s16 layer;
    s16 row;
    s16 col;
    s32 onScreen;
    M502Cell *cell;
    float ratio;
    float clamped;

    {
        Vec init = { 0.0f, 0.0f, 0.0f };
        Vec *p = &init;
        scrTop = *p;
    }
    scrBot = scrTop;
    if (bat->state >= 3) {
        onScreen = 0;
    } else {
        top = bat->pos;
        bot = top;
        bot.y += 300.0f;
        top.y -= 300.0f;
        Hu3D3Dto2D(&bot, bat->group->slot->camera.mask1, &scrBot);
        Hu3D3Dto2D(&top, bat->group->slot->camera.mask1, &scrTop);
        {
            s32 vis = 1;
            if (fn_1_DE94(&scrBot) == 0 && fn_1_DE94(&scrTop) == 0) {
                vis = 0;
            }
            onScreen = vis;
        }
    }
    if (bat->visible != 0 && onScreen == 0) {
        Hu3DModelAttrSet(bat->model, 1);
        bat->visible = 0;
    } else if (bat->visible == 0 && onScreen != 0) {
        Hu3DModelAttrReset(bat->model, 1);
        bat->visible = 1;
    }
    switch (bat->state) {
        case 0:
            check = bat->pos;
            check.x += 150.0f;
            check.y += 300.0f;
            fn_1_6E1C(&check, &layer, &row, &col);
            cell = &field->cells[layer][col + row * 3];
            if (layer < 6 && cell->state == 0) {
                bat->state++;
            } else if (player->obj->trans.y < bat->pos.y && player->obj->trans.x > bat->pos.x - 150.0f
                && player->obj->trans.x < 150.0f + bat->pos.x) {
                bat->state++;
            }
            break;
        case 1:
            if (lbl_1_bss_5090++ < 4) {
                fn_1_218(fn_1_198(0x62F), player->idx == 0 ? 0x28 : (player->idx == 1 ? 0x38 : (player->idx == 2 ? 0x48 : 0x58)));
            }
            bat->dirLeft = rand8() % 100 < 50 ? 1 : 0;
            bat->power = rand8() % 100;
            bat->timer = 0;
            bat->timerB = (rand8() % 180) + 180;
            bat->wave = ((rand8() % 100) / 10) + 10;
            bat->state++;
            break;
        case 2:
            if (bat->timer == 3) {
                Hu3DMotionSet(bat->model, bat->motion[1]);
                Hu3DMotionSpeedSet(bat->model, 10.0f);
                Hu3DModelAttrReset(bat->model, 0x40000001);
            } else if (bat->timer == 8) {
                Hu3DMotionSet(bat->model, bat->motion[2]);
                Hu3DMotionSpeedSet(bat->model, 6.0f);
                Hu3DModelAttrSet(bat->model, 0x40000001);
            }
            if (bat->timer >= 12) {
                ratio = (float)(bat->timer - 16) / 12.0f;
                clamped = ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio);
                if (bat->timer < 24) {
                    bat->pos.y += (1.0f - clamped) * (5.0f + 0.05f * bat->power);
                }
                if (bat->dirLeft != 0) {
                    bat->pos.x -= ((100.0f + bat->power) / 10.0f) * (0.5f + 0.5f * clamped);
                    bat->pos.z -= 0.05f * bat->power * (0.5f + 0.5f * clamped);
                } else {
                    bat->pos.x += ((100.0f + bat->power) / 10.0f) * (0.5f + 0.5f * clamped);
                    bat->pos.z -= 0.05f * bat->power * (0.5f + 0.5f * clamped);
                }
            } else {
                ratio = (float)bat->timer / 12.0f;
                ratio = 1.0f - (ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio));
                bat->pos.y -= ratio * (10.0f + 0.3f * bat->power);
                if (bat->dirLeft != 0) {
                    bat->pos.x -= ((100.0f + bat->power) / 10.0f) * (0.1f + 0.1f * ratio);
                } else {
                    bat->pos.x += ((100.0f + bat->power) / 10.0f) * (0.1f + 0.1f * ratio);
                }
            }
            if (bat->dirLeft != 0) {
                bat->rot.z = (bat->rot.z - (3.0f + 0.03f * bat->power)) > 180.0f
                    ? 180.0f
                    : ((bat->rot.z - (3.0f + 0.03f * bat->power)) < (75.0f - 0.2f * bat->power)
                              ? 75.0f - 0.2f * bat->power
                              : bat->rot.z - (3.0f + 0.03f * bat->power));
                bat->rot.y = (bat->rot.y - (2.0f + 0.03f * bat->power)) > 0.0f
                    ? 0.0f
                    : ((bat->rot.y - (2.0f + 0.03f * bat->power)) < -45.0f
                              ? -45.0f
                              : bat->rot.y - (2.0f + 0.03f * bat->power));
            } else {
                bat->rot.z = (bat->rot.z + (3.0f + 0.03f * bat->power)) > (285.0f + 0.2f * bat->power)
                    ? 285.0f + 0.2f * bat->power
                    : ((bat->rot.z + (3.0f + 0.03f * bat->power)) < 180.0f
                              ? 180.0f
                              : bat->rot.z + (3.0f + 0.03f * bat->power));
                bat->rot.y = (bat->rot.y + (2.0f + 0.03f * bat->power)) > 45.0f
                    ? 45.0f
                    : ((bat->rot.y + (2.0f + 0.03f * bat->power)) < 0.0f
                              ? 0.0f
                              : bat->rot.y + (2.0f + 0.03f * bat->power));
            }
            ratio = ((float)bat->timerB / 180.0f) > 1.0f
                ? 1.0f
                : (((float)bat->timerB / 180.0f) < 0.0f ? 0.0f : (float)bat->timerB / 180.0f);
            ratio = 12.0f + 18.0f * (1.0f - ratio);
            bat->offset.y = bat->offset.y + ratio * sin(3.141592653589793 * (float)(((bat->timerB * bat->wave) % 360) + 180) / 180.0);
            if (bat->pos.x < -750.0f || bat->pos.x > 750.0f) {
                if (lbl_1_bss_5090 != 0) {
                    lbl_1_bss_5090--;
                }
                bat->state++;
            }
            bat->timer++;
            bat->timerB++;
            break;
        case 3:
            break;
    }
    Hu3DModelPosSet(bat->model, bat->pos.x + bat->offset.x, bat->pos.y + bat->offset.y, bat->pos.z + bat->offset.z);
    Hu3DModelRotSet(bat->model, bat->rot.x, bat->rot.y, bat->rot.z);
}

static s32 fn_1_DE94(Vec *pos)
{
    if (pos->y < 0.0f || pos->y >= 480.0f) {
        return 0;
    }
    return 1;
}

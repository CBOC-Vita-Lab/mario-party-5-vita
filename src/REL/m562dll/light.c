#define _MATH_H
#include "REL/m562dll.h"

#include "game/hu3d.h"
#include "string.h"

// Light settings per stage (0..3), blended by fn_1_22694: ambient, position, direction, colour
Vec lbl_1_data_B10 = { 0.8f, 0.8f, 0.8f };
Vec lbl_1_data_B1C = { 2000.0f, 10000.0f, 0.0f };
Vec lbl_1_data_B28 = { -1.0f, -1.0f, 0.0f };
GXColor lbl_1_data_B34 = { 0xFF, 0xFF, 0xFF, 0xFF };
Vec lbl_1_data_B38 = { 0.6f, 0.6f, 0.7f };
Vec lbl_1_data_B44 = { 2000.0f, 10000.0f, 0.0f };
Vec lbl_1_data_B50 = { -1.0f, -1.0f, 0.0f };
GXColor lbl_1_data_B5C = { 0xB2, 0x99, 0x7F, 0xFF };
Vec lbl_1_data_B60 = { 0.1f, 0.1f, 0.4f };
Vec lbl_1_data_B6C = { 2000.0f, 10000.0f, 0.0f };
Vec lbl_1_data_B78 = { -1.0f, -1.0f, 0.0f };
GXColor lbl_1_data_B84 = { 0x99, 0x7F, 0x4C, 0xFF };
Vec lbl_1_data_B88 = { 0.5f, 0.5f, 0.5f };
Vec lbl_1_data_B94 = { 0.0f, -2200.0f, 2300.0f };
Vec lbl_1_data_BA0 = { 0.0f, 0.5f, -1.0f };
GXColor lbl_1_data_BAC = { 0xE5, 0xB2, 0xB2, 0xFF };
// spot light (stage 0..2 pos/dir/colour, then stage 3 variant)
Vec lbl_1_data_BB0 = { 0.0f, 800.0f, 1000.0f };
Vec lbl_1_data_BBC = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_BC8 = { 0x60, 0x50, 0x60, 0xFF };
Vec lbl_1_data_BCC = { 0.0f, 1500.0f, 0.0f };
Vec lbl_1_data_BD8 = { 0.0f, -1.0f, 0.02f };
GXColor lbl_1_data_BE4 = { 0x80, 0x60, 0x80, 0xFF };
GXColor lbl_1_data_BE8[2] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };

void fn_1_2253C(M562Light *light, M562Work *work)
{
    memset(light, 0, sizeof(M562Light));
    light->work = work;
    Hu3DAmbColorSet(1.0f, 1.0f, 1.0f);
    light->gLightA = Hu3DGLightCreateV(&lbl_1_data_B1C, &lbl_1_data_B28, &lbl_1_data_B34);
    Hu3DGLightStaticSet(light->gLightA, 1);
    Hu3DGLightInfinitytSet(light->gLightA);
    light->gLightB = Hu3DGLightCreateV(&lbl_1_data_BB0, &lbl_1_data_BBC, &lbl_1_data_BC8);
    Hu3DGLightSpotSet(light->gLightB, GX_SP_COS, 30.0f);
    Hu3DGLightStaticSet(light->gLightB, 1);
}

void fn_1_22620(M562Light *light)
{
    if (light->gLightB >= 0) {
        Hu3DGLightKill(light->gLightB);
        light->gLightB = -1;
    }
    if (light->gLightA != 0) {
        Hu3DGLightKill(light->gLightA);
        light->gLightA = -1;
    }
    memset(light, 0, sizeof(M562Light));
}

void fn_1_22690(void)
{
}

void fn_1_22694(M562Light *light, s16 stage, float t)
{
    Vec amb;
    Vec pos;
    Vec dir;
    M562Back *back;
    GXColor color;
    M562Work *work = light->work;
    M562Stage *tiles;

    back = &work->back;
    tiles = &work->stageTiles;
    if (stage == 3) {
        if (light->spotOnModel == 0) {
            Hu3DGLightKill(light->gLightB);
            light->gLightB = Hu3DLLightCreateV(tiles->mdl5AE, &lbl_1_data_BCC, &lbl_1_data_BD8, &lbl_1_data_BE4);
            Hu3DLLightSpotSet(tiles->mdl5AE, light->gLightB, GX_SP_COS, 30.0f);
            Hu3DLLightStaticSet(tiles->mdl5AE, light->gLightB, 1);
            light->spotOnModel = 1;
        }
    } else if (light->spotOnModel != 0) {
        Hu3DGLightKill(light->gLightB);
        light->gLightB = Hu3DGLightCreateV(&lbl_1_data_BB0, &lbl_1_data_BBC, &lbl_1_data_BC8);
        Hu3DGLightSpotSet(light->gLightB, GX_SP_COS, 30.0f);
        Hu3DGLightStaticSet(light->gLightB, 1);
        light->spotOnModel = 0;
    }
    switch (stage) {
        case 0:
        amb.x = lbl_1_data_B10.x * t + lbl_1_data_B88.x * (1.0f - t);
        amb.y = lbl_1_data_B10.y * t + lbl_1_data_B88.y * (1.0f - t);
        amb.z = lbl_1_data_B10.z * t + lbl_1_data_B88.z * (1.0f - t);
        fn_1_23CB8(work, &amb);
        pos.x = lbl_1_data_B1C.x * t + lbl_1_data_B94.x * (1.0f - t);
        pos.y = lbl_1_data_B1C.y * t + lbl_1_data_B94.y * (1.0f - t);
        pos.z = lbl_1_data_B1C.z * t + lbl_1_data_B94.z * (1.0f - t);
        dir.x = lbl_1_data_B28.x * t + lbl_1_data_BA0.x * (1.0f - t);
        dir.y = lbl_1_data_B28.y * t + lbl_1_data_BA0.y * (1.0f - t);
        dir.z = lbl_1_data_B28.z * t + lbl_1_data_BA0.z * (1.0f - t);
        Hu3DGLightPosSetV(light->gLightA, &pos, &dir);
        color.r = lbl_1_data_B34.r * t + lbl_1_data_BAC.r * (1.0f - t);
        color.g = lbl_1_data_B34.g * t + lbl_1_data_BAC.g * (1.0f - t);
        color.b = lbl_1_data_B34.b * t + lbl_1_data_BAC.b * (1.0f - t);
        color.a = lbl_1_data_B34.a * t + lbl_1_data_BAC.a * (1.0f - t);
        Hu3DGLightColorSet(light->gLightA, color.r, color.g, color.b, color.a);
            Hu3DGLightColorSet(light->gLightB, 0, 0, 0, 0);
            return;
        case 1:
        amb.x = lbl_1_data_B38.x * t + lbl_1_data_B10.x * (1.0f - t);
        amb.y = lbl_1_data_B38.y * t + lbl_1_data_B10.y * (1.0f - t);
        amb.z = lbl_1_data_B38.z * t + lbl_1_data_B10.z * (1.0f - t);
        fn_1_23CB8(work, &amb);
        pos.x = lbl_1_data_B44.x * t + lbl_1_data_B1C.x * (1.0f - t);
        pos.y = lbl_1_data_B44.y * t + lbl_1_data_B1C.y * (1.0f - t);
        pos.z = lbl_1_data_B44.z * t + lbl_1_data_B1C.z * (1.0f - t);
        dir.x = lbl_1_data_B50.x * t + lbl_1_data_B28.x * (1.0f - t);
        dir.y = lbl_1_data_B50.y * t + lbl_1_data_B28.y * (1.0f - t);
        dir.z = lbl_1_data_B50.z * t + lbl_1_data_B28.z * (1.0f - t);
        Hu3DGLightPosSetV(light->gLightA, &pos, &dir);
        color.r = lbl_1_data_B5C.r * t + lbl_1_data_B34.r * (1.0f - t);
        color.g = lbl_1_data_B5C.g * t + lbl_1_data_B34.g * (1.0f - t);
        color.b = lbl_1_data_B5C.b * t + lbl_1_data_B34.b * (1.0f - t);
        color.a = lbl_1_data_B5C.a * t + lbl_1_data_B34.a * (1.0f - t);
        Hu3DGLightColorSet(light->gLightA, color.r, color.g, color.b, color.a);
            Hu3DGLightColorSet(light->gLightB, 0, 0, 0, 0);
            return;
        case 2:
        amb.x = lbl_1_data_B60.x * t + lbl_1_data_B38.x * (1.0f - t);
        amb.y = lbl_1_data_B60.y * t + lbl_1_data_B38.y * (1.0f - t);
        amb.z = lbl_1_data_B60.z * t + lbl_1_data_B38.z * (1.0f - t);
        fn_1_23CB8(work, &amb);
        pos.x = lbl_1_data_B6C.x * t + lbl_1_data_B44.x * (1.0f - t);
        pos.y = lbl_1_data_B6C.y * t + lbl_1_data_B44.y * (1.0f - t);
        pos.z = lbl_1_data_B6C.z * t + lbl_1_data_B44.z * (1.0f - t);
        dir.x = lbl_1_data_B78.x * t + lbl_1_data_B50.x * (1.0f - t);
        dir.y = lbl_1_data_B78.y * t + lbl_1_data_B50.y * (1.0f - t);
        dir.z = lbl_1_data_B78.z * t + lbl_1_data_B50.z * (1.0f - t);
        Hu3DGLightPosSetV(light->gLightA, &pos, &dir);
        color.r = lbl_1_data_B84.r * t + lbl_1_data_B5C.r * (1.0f - t);
        color.g = lbl_1_data_B84.g * t + lbl_1_data_B5C.g * (1.0f - t);
        color.b = lbl_1_data_B84.b * t + lbl_1_data_B5C.b * (1.0f - t);
        color.a = lbl_1_data_B84.a * t + lbl_1_data_B5C.a * (1.0f - t);
        Hu3DGLightColorSet(light->gLightA, color.r, color.g, color.b, color.a);
            pos.x = lbl_1_data_BB0.x * t + lbl_1_data_BCC.x * (1.0f - t);
            pos.y = lbl_1_data_BB0.y * t + lbl_1_data_BCC.y * (1.0f - t);
            pos.z = lbl_1_data_BB0.z * t + lbl_1_data_BCC.z * (1.0f - t);
            dir.x = lbl_1_data_BBC.x * t + lbl_1_data_BD8.x * (1.0f - t);
            dir.y = lbl_1_data_BBC.y * t + lbl_1_data_BD8.y * (1.0f - t);
            dir.z = lbl_1_data_BBC.z * t + lbl_1_data_BD8.z * (1.0f - t);
            Hu3DGLightPosSetV(light->gLightB, &pos, &dir);
            color.r = lbl_1_data_BC8.r * t + lbl_1_data_BE8[0].r * (1.0f - t);
            color.g = lbl_1_data_BC8.g * t + lbl_1_data_BE8[0].g * (1.0f - t);
            color.b = lbl_1_data_BC8.b * t + lbl_1_data_BE8[0].b * (1.0f - t);
            color.a = lbl_1_data_BC8.a * t + lbl_1_data_BE8[0].a * (1.0f - t);
            Hu3DGLightColorSet(light->gLightB, color.r, color.g, color.b, color.a);
            return;
        case 3:
        amb.x = lbl_1_data_B88.x * t + lbl_1_data_B60.x * (1.0f - t);
        amb.y = lbl_1_data_B88.y * t + lbl_1_data_B60.y * (1.0f - t);
        amb.z = lbl_1_data_B88.z * t + lbl_1_data_B60.z * (1.0f - t);
        fn_1_23CB8(work, &amb);
        pos.x = lbl_1_data_B94.x * t + lbl_1_data_B6C.x * (1.0f - t);
        pos.y = lbl_1_data_B94.y * t + lbl_1_data_B6C.y * (1.0f - t);
        pos.z = lbl_1_data_B94.z * t + lbl_1_data_B6C.z * (1.0f - t);
        dir.x = lbl_1_data_BA0.x * t + lbl_1_data_B78.x * (1.0f - t);
        dir.y = lbl_1_data_BA0.y * t + lbl_1_data_B78.y * (1.0f - t);
        dir.z = lbl_1_data_BA0.z * t + lbl_1_data_B78.z * (1.0f - t);
        Hu3DGLightPosSetV(light->gLightA, &pos, &dir);
        color.r = lbl_1_data_BAC.r * t + lbl_1_data_B84.r * (1.0f - t);
        color.g = lbl_1_data_BAC.g * t + lbl_1_data_B84.g * (1.0f - t);
        color.b = lbl_1_data_BAC.b * t + lbl_1_data_B84.b * (1.0f - t);
        color.a = lbl_1_data_BAC.a * t + lbl_1_data_B84.a * (1.0f - t);
        Hu3DGLightColorSet(light->gLightA, color.r, color.g, color.b, color.a);
            return;
    }
}

void fn_1_23CB8(M562Work *work, Vec *amb)
{
    M562Light *light = &work->light;
    M562Back *back = &work->back;
    M562Koopa *koopa = &work->koopa;
    M562KoopaPart *part = &work->koopa.part;
    M562Player *player = &work->player;
    M562Stage *stage = &work->stageTiles;
    s32 i;
    M562Tile *tile;

    Hu3DModelAmbSet(back->mdlC, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(back->mdlE, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(back->mdl10, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(back->mdl1A, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(back->mdl1C, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(back->mdl20, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(part->mdl20, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(player->unk24, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5A8, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5AA, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5AC, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5AE, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5B0, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5B6, amb->x, amb->y, amb->z);
    Hu3DModelAmbSet(stage->mdl5C0, amb->x, amb->y, amb->z);
    for (i = 0; i < 20; i++) {
        tile = &stage->tile[i];
        Hu3DModelAmbSet(tile->mdl, amb->x, amb->y, amb->z);
    }
    if (koopa->unk4 == 3) {
        Hu3DModelAmbSet(koopa->mdl20, amb->x, amb->y, amb->z);
    } else {
        Hu3DModelAmbSet(koopa->mdl20, 0.8f, 0.8f, 0.8f);
    }
    light->amb = *amb;
}

#include "game/hu3d.h"
#include "string.h"

#include "REL/m575dll.h"

static HuVecF lbl_1_data_2C0 = { 7000.0f, 7000.0f, 7000.0f };
static HuVecF lbl_1_data_2CC = { -1.0f, -1.0f, -1.0f };
static GXColor lbl_1_data_2D8 = { 0xFF, 0xFF, 0xFF, 0xFF };

void fn_1_9250(M575Light *light, volatile s32 arg1)
{
    memset(light, 0, 8);
    light->unk0 = arg1;
    light->lightId = Hu3DGLightCreateV(&lbl_1_data_2C0, &lbl_1_data_2CC, &lbl_1_data_2D8);
    Hu3DGLightStaticSet(light->lightId, 1);
    Hu3DGLightInfinitytSet(light->lightId);
}

void fn_1_92C8(M575Light *light)
{
    if (light->lightId != 0) {
        Hu3DGLightKill(light->lightId);
        light->lightId = 0;
    }
    memset(light, 0, 8);
}

void fn_1_931C(M575Light *light)
{
}

#include "game/hu3d.h"
#include "string.h"

#include "REL/m504dll.h"

static HuVecF lbl_1_data_45F0 = { 0.0f, 2000.0f, 500.0f };
static HuVecF lbl_1_data_45FC = { -1.0f, -1.0f, -1.0f };
static GXColor lbl_1_data_4608 = { 0xFF, 0xFF, 0xFF, 0xFF };

void fn_1_D03C(M504Light *light, volatile s32 arg1)
{
    memset(light, 0, 8);
    light->unk0 = arg1;
    light->lightId = Hu3DGLightCreateV(&lbl_1_data_45F0, &lbl_1_data_45FC, &lbl_1_data_4608);
    Hu3DGLightStaticSet(light->lightId, 1);
    Hu3DGLightInfinitytSet(light->lightId);
}

void fn_1_D0B4(M504Light *light)
{
    if (light->lightId != 0) {
        Hu3DGLightKill(light->lightId);
        light->lightId = 0;
    }
    memset(light, 0, 8);
}

void fn_1_D108(void)
{
}

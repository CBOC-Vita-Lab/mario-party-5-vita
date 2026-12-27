#include "game/hu3d.h"
#include "string.h"

#include "REL/m565dll.h"

static HuVecF lbl_1_data_C40 = { 7000.0f, 7000.0f, 7000.0f };
static HuVecF lbl_1_data_C4C = { -1.0f, -1.0f, -1.0f };
static GXColor lbl_1_data_C58 = { 0xFF, 0xFF, 0xFF, 0xFF };

void fn_1_FCBC(M565Light *light, volatile s32 arg1)
{
    memset(light, 0, 8);
    light->game = (M565Game *)arg1;
    light->lightId = Hu3DGLightCreateV(&lbl_1_data_C40, &lbl_1_data_C4C, &lbl_1_data_C58);
    Hu3DGLightStaticSet(light->lightId, 1);
    Hu3DGLightInfinitytSet(light->lightId);
}

void fn_1_FD34(M565Light *light)
{
    if (light->lightId != 0) {
        Hu3DGLightKill(light->lightId);
        light->lightId = 0;
    }
    memset(light, 0, 8);
}

void fn_1_FD88(void)
{
}

#include "game/hu3d.h"
#include "string.h"

#include "REL/m510dll.h"

static Point3d lbl_1_data_400 = { 7000.0f, 7000.0f, 7000.0f };
static Point3d lbl_1_data_40C = { -1.0f, -1.0f, -1.0f };
static GXColor lbl_1_data_418 = { 0xFF, 0xFF, 0xFF, 0xFF };

void fn_1_959C(M510Light *light, M510Game *game)
{
    memset(light, 0, 8);
    light->game = game;
    light->lightId = Hu3DGLightCreateV(&lbl_1_data_400, &lbl_1_data_40C, &lbl_1_data_418);
    Hu3DGLightStaticSet(light->lightId, 1);
    Hu3DGLightInfinitytSet(light->lightId);
}

void fn_1_9614(M510Light *light)
{
    if (light->lightId != 0) {
        Hu3DGLightKill(light->lightId);
        light->lightId = 0;
    }
    memset(light, 0, 8);
}

void fn_1_9668(M510Light *light)
{
}

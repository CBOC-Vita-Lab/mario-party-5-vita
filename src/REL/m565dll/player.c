#include "game/charman.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/gamework.h"
#include "game/mg/actman.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m565dll.h"

// other units of this module (TODO(shared header): m565dll.h)
void fn_1_9EAC(M565Com *com, M565Player *player);
void fn_1_9FF4(M565Com *com);
void fn_1_A050(M565Com *com);
void fn_1_8024(M565Player *player);
void fn_1_8984(M565Player *player, s32 arg1);
void fn_1_89D4(M565Player *player, s32 arg1, float angle);

// character motion data numbers: 7 motions per character
u32 lbl_1_data_9B8[13][7] = {
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C001A, 0x008C002B, 0x008C0030, 0x008C0031 },
    { 0x00330000, 0x00330001, 0x00330002, 0x0033001A, 0x0033002B, 0x00330030, 0x00330031 },
    { 0x00B70000, 0x00B70001, 0x00B70002, 0x00B7001A, 0x00B7002B, 0x00B70030, 0x00B70031 },
    { 0x00ED0000, 0x00ED0001, 0x00ED0002, 0x00ED001A, 0x00ED002B, 0x00ED0030, 0x00ED0031 },
    { 0x00E60000, 0x00E60001, 0x00E60002, 0x00E6001A, 0x00E6002B, 0x00E60030, 0x00E60031 },
    { 0x00170000, 0x00170001, 0x00170002, 0x0017001A, 0x0017002B, 0x00170030, 0x00170031 },
    { 0x00E00000, 0x00E00001, 0x00E00002, 0x00E0001A, 0x00E0002B, 0x00E00030, 0x00E00031 },
    { 0x002D0000, 0x002D0001, 0x002D0002, 0x002D001A, 0x002D002B, 0x002D0030, 0x002D0031 },
    { 0x00C90000, 0x00C90001, 0x00C90002, 0x00C9001A, 0x00C9002B, 0x00C90030, 0x00C90031 },
    { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B0001A, 0x00B0002B, 0x00B00030, 0x00B00031 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C001A, 0x008C002B, 0x008C0030, 0x008C0031 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C001A, 0x008C002B, 0x008C0030, 0x008C0031 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C001A, 0x008C002B, 0x008C0030, 0x008C0031 },
};

MGPLAYER *lbl_1_bss_7820[4];

void fn_1_78BC(M565Player *player, s32 no, M565Game *volatile game)
{
    MGACTOR_PARAM param;
    s16 mdl;
    s32 i;

    memset(player, 0, 0xAC);
    player->game = game;
    player->no = no;
    player->charNo = GwPlayerConf[player->no].charNo;
    player->fallen = 0;
    player->ctrlOn = 0;
    fn_1_9EAC(&player->com, player);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    param.correctHookParam = 0;
    player->mgPlayer = lbl_1_bss_7820[no] = MgPlayerCreate(no, &param, 8, 1, -0x11, NULL);
    player->mdlId = player->mgPlayer->actor->mdlId;
    player->pos = &Hu3DData[player->mdlId].pos;
    player->rot = &Hu3DData[player->mdlId].rot;
    for (i = 0; i < 7; i++) {
        player->motion[i] = CharMotionCreate(player->charNo, lbl_1_data_9B8[player->charNo][i]);
    }
    Hu3DModelShadowSet(player->mdlId);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780073, 0x10000000, HEAP_MODEL));
    player->effMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 2.0f, 2.0f, 2.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    player->effMotion = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x78007D, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, player->effMotion);
    Hu3DModelAttrReset(mdl, 0x40000001);
    MgPlayerVibrateCreate(player->mgPlayer);
}

void fn_1_7B8C(M565Player *player)
{
    Hu3DMotionKill(player->effMotion);
    Hu3DModelKill(player->effMdl);
    fn_1_9FF4(&player->com);
    memset(player, 0, 0xAC);
}

s32 fn_1_7BDC(M565Player *player)
{
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    M565Work *work = game->work;
    M565Com *com = &player->com;
    M565Cell *cell;
    M565Player *near;
    M565Player *other;
    Vec diff;
    float vol;
    float pan;
    float nearDist;
    float d;
    float dd;
    float maxTime;
    s32 i;

    fn_1_8024(player);
    if (player->pos->y < -300.0f && player->fallen == 0) {
        fn_1_8984(player, 0);
        Hu3DMotionShiftSet(player->mdlId, player->motion[4], 0.0f, 4.0f, 0x40000001);
        player->fallVel = player->mgPlayer->actor->velY / 100.0f;
        player->fallVel = (player->fallVel > 0.0f) ? 0.0f : player->fallVel;
        Hu3DModelShadowReset(player->mdlId);
        player->fallen = 1;
    }
    if (player->fallen != 0) {
        player->fallVel -= 1.5f;
        if (player->fallVel < -225.0f) {
            player->fallVel = -225.0f;
        }
        player->pos->y += player->fallVel;
        cell = &stage->cell[player->gridZ][player->gridX];
        if (cell->state == 0x66 && cell->unk24 > player->pos->y) {
            cell->unk24 += 0.2f * (player->pos->y - cell->unk24);
        }
        if (player->pos->y < -9999.99f) {
            player->mgPlayer->actor->pos.y = player->pos->y = -9999.99f;
        }
    }
    if (com->active != 0 && player->fallen == 0) {
        fn_1_A050(com);
        MgPlayerPadSet(player->mgPlayer, com->stkX, com->stkY, com->btnDown, com->btn);
    }
    if (player->ctrlOn == 0 || player->fallen != 0) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
    }
    if (player->effActive != 0) {
        maxTime = Hu3DMotionMaxTimeGet(player->effMdl);
        if (Hu3DMotionTimeGet(player->effMdl) >= maxTime) {
            Hu3DModelAttrSet(player->effMdl, 1);
            player->effActive = 0;
        }
    }
    near = NULL;
    nearDist = 1e9f;
    for (i = 0; i < 4; i++) {
        other = &game->player[i];
        if (other != player && other->fallen == 0 && player->fallen == 0) {
            VECSubtract(other->pos, player->pos, &diff);
            diff.y = 0.0f;
            d = VECMag(&diff);
            dd = (d < 0.0f) ? 0.0f : d;
            if (dd < nearDist) {
                nearDist = dd;
                near = other;
            }
        }
    }
    player->unk80 = near;
    player->unk84 = (near != 0) ? nearDist : 0.0f;
    fn_1_A10(player->pos, &vol, &pan);
    if (work->unk3870 != 0) {
        CharModelVoiceVolSet(player->charNo, vol);
    }
    CharModelVoicePanSet(player->charNo, pan);
    return 0;
}

void fn_1_8024(M565Player *player)
{
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    float dist[9];
    s16 gx[9];
    s16 gz[9];
    Vec cur;
    Vec c;
    s32 best;
    float bestDist;
    s32 i;
    float d;

    cur.x = player->pos->x;
    cur.y = 0.0f;
    cur.z = player->pos->z;
    dist[0] = dist[1] = dist[2] = dist[3] = dist[4] = dist[5] = dist[6] = dist[7] = dist[8] = -9999.99f;
    if (player->gridX >= 0 && player->gridX < 10 && player->gridZ >= 0 && player->gridZ < 10) {
        gx[0] = player->gridX;
        gz[0] = player->gridZ;
        c = stage->cell[player->gridZ][player->gridX].pos;
        dist[0] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX >= 0 && player->gridX < 10 && player->gridZ - 1 >= 0 && player->gridZ - 1 < 10) {
        gx[1] = player->gridX;
        gz[1] = player->gridZ - 1;
        c = stage->cell[player->gridZ - 1][player->gridX].pos;
        dist[1] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX + 1 >= 0 && player->gridX + 1 < 10 && player->gridZ - 1 >= 0 && player->gridZ - 1 < 10) {
        gx[2] = player->gridX + 1;
        gz[2] = player->gridZ - 1;
        c = stage->cell[player->gridZ - 1][player->gridX + 1].pos;
        dist[2] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX + 1 >= 0 && player->gridX + 1 < 10 && player->gridZ >= 0 && player->gridZ < 10) {
        gx[3] = player->gridX + 1;
        gz[3] = player->gridZ;
        c = stage->cell[player->gridZ][player->gridX + 1].pos;
        dist[3] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX + 1 >= 0 && player->gridX + 1 < 10 && player->gridZ + 1 >= 0 && player->gridZ + 1 < 10) {
        gx[4] = player->gridX + 1;
        gz[4] = player->gridZ + 1;
        c = stage->cell[player->gridZ + 1][player->gridX + 1].pos;
        dist[4] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX >= 0 && player->gridX < 10 && player->gridZ + 1 >= 0 && player->gridZ + 1 < 10) {
        gx[5] = player->gridX;
        gz[5] = player->gridZ + 1;
        c = stage->cell[player->gridZ + 1][player->gridX].pos;
        dist[5] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX - 1 >= 0 && player->gridX - 1 < 10 && player->gridZ + 1 >= 0 && player->gridZ + 1 < 10) {
        gx[6] = player->gridX - 1;
        gz[6] = player->gridZ + 1;
        c = stage->cell[player->gridZ + 1][player->gridX - 1].pos;
        dist[6] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX - 1 >= 0 && player->gridX - 1 < 10 && player->gridZ >= 0 && player->gridZ < 10) {
        gx[7] = player->gridX - 1;
        gz[7] = player->gridZ;
        c = stage->cell[player->gridZ][player->gridX - 1].pos;
        dist[7] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    if (player->gridX - 1 >= 0 && player->gridX - 1 < 10 && player->gridZ - 1 >= 0 && player->gridZ - 1 < 10) {
        gx[8] = player->gridX - 1;
        gz[8] = player->gridZ - 1;
        c = stage->cell[player->gridZ - 1][player->gridX - 1].pos;
        dist[8] = ((cur.x - c.x) * (cur.x - c.x)) + ((cur.z - c.z) * (cur.z - c.z));
    }
    best = 0;
    bestDist = 1e10f;
    for (i = 0; i < 9; i++) {
        if (dist[i] >= 0.0f && dist[i] < bestDist) {
            best = i;
            bestDist = dist[i];
        }
    }
    player->gridX = gx[best];
    player->gridZ = gz[best];
    d = dist[best];
    player->unk8C = sqrtf(d);
}

void fn_1_8984(M565Player *player, s32 arg1)
{
    &arg1;
    if (arg1 != 0) {
        MgPlayerPauseOff(player->mgPlayer, player->pos);
        return;
    }
    MgPlayerPauseOn(player->mgPlayer);
}

void fn_1_89D4(M565Player *player, s32 arg1, float angle)
{
    s16 mdl;

    &arg1;
    if (arg1 != 0) {
        MgPlayerStunSet(player->mgPlayer, 2, angle, -1);
    }
    else {
        MgPlayerStunSet(player->mgPlayer, 1, angle, -1);
    }
    if (player->effActive == 0) {
        mdl = player->effMdl;
        Hu3DModelPosSet(mdl, player->pos->x, player->pos->y, player->pos->z);
        Hu3DModelRotSet(mdl, 45.0f, angle, 0.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelAttrReset(mdl, 1);
        player->effActive = 1;
    }
}

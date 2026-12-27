#include "game/audio.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "humath.h"
#include "string.h"

#include "REL/m565dll.h"

// TODO(shared header): include/game/mg/colman.h

// other units of this module (TODO(shared header): m565dll.h)
void fn_1_4554(M565Stage *stage, M565Game *game);
void fn_1_4AE0(M565Stage *stage);
void fn_1_4BCC(M565Stage *stage);
void fn_1_5EB0(M565Stage *stage, Vec *pos, s32 arg2, M565Cell **out);
void fn_1_FCBC(M565Light *light, M565Game *game);
void fn_1_FD34(M565Light *light);

M565PukuItem *fn_1_3020(M565Game *game, M565Cell *cell, s32 arg2);
void fn_1_C98(s32 seNo, s32 pan);
void fn_1_CC8(s32 seNo, s32 vol);

static s32 lbl_1_bss_7810;

void fn_1_25B4(M565Game *game, M565Work *volatile work)
{
    s16 mdl;
    s32 n;
    s32 i;
    M565Cell *cell;
    M565Node *node;
    M565Player *player;
    M565Stage *stage = &game->stage;
    Vec pos;
    HU3DMODELID colMdl[104];

    memset(game, 0, 0x3858);
    game->work = work;
    fn_1_FCBC(&game->light, game);
    fn_1_3690(&game->back, game);
    fn_1_4554(&game->stage, game);
    fn_1_8AD0(&game->puku, game);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x78006A, 0x10000000, HEAP_MODEL));
    game->mdlId = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelShadowMapSet(mdl);
    game->motId = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780078, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrReset(mdl, 0x40000001);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    Hu3DMotionSet(mdl, game->motId);
    n = 0;
    for (node = game->stage.list0.head; node != 0; node = node->next) {
        cell = node->data;
        colMdl[n] = cell->mdl2;
        n++;
    }
    ColKill();
    MgActorColMapInit(colMdl, n, 0x28);
    for (i = 0; i < 4; i++) {
        fn_1_78BC(&game->player[i], i, game);
    }
    player = &game->player[0];
    player->gridX = 3;
    player->gridZ = 4;
    pos = stage->cell[player->gridZ][player->gridX].pos;
    pos.y = 0.0f;
    player->mgPlayer->actor->pos.x = player->pos->x = pos.x;
    player->mgPlayer->actor->pos.y = player->pos->y = pos.y;
    player->mgPlayer->actor->pos.z = player->pos->z = pos.z;
    player = &game->player[1];
    player->gridX = 6;
    player->gridZ = 4;
    pos = stage->cell[player->gridZ][player->gridX].pos;
    pos.y = 0.0f;
    player->mgPlayer->actor->pos.x = player->pos->x = pos.x;
    player->mgPlayer->actor->pos.y = player->pos->y = pos.y;
    player->mgPlayer->actor->pos.z = player->pos->z = pos.z;
    player = &game->player[2];
    player->gridX = 3;
    player->gridZ = 7;
    pos = stage->cell[player->gridZ][player->gridX].pos;
    pos.y = 0.0f;
    player->mgPlayer->actor->pos.x = player->pos->x = pos.x;
    player->mgPlayer->actor->pos.y = player->pos->y = pos.y;
    player->mgPlayer->actor->pos.z = player->pos->z = pos.z;
    player = &game->player[3];
    player->gridX = 6;
    player->gridZ = 7;
    pos = stage->cell[player->gridZ][player->gridX].pos;
    pos.y = 0.0f;
    player->mgPlayer->actor->pos.x = player->pos->x = pos.x;
    player->mgPlayer->actor->pos.y = player->pos->y = pos.y;
    player->mgPlayer->actor->pos.z = player->pos->z = pos.z;
    MgActorExec();
    game->unk3824 = 1;
    game->unk3828 = 1;
    CharEffectLayerSet(4);
    game->shake = (Vec){ 0.0f, 0.0f, 0.0f };
    game->center = Center;
}

void fn_1_2A94(M565Game *game)
{
    s32 i;

    Hu3DMotionKill(game->motId);
    Hu3DModelKill(game->mdlId);
    fn_1_8B44(&game->puku);
    for (i = 0; i < 4; i++) {
        fn_1_7B8C(&game->player[i]);
    }
    fn_1_4AE0(&game->stage);
    fn_1_3E54(&game->back);
    memset(game, 0, 0x3858);
}

s32 fn_1_2B20(M565Game *game)
{
    M565Stage *stage = &game->stage;
    M565PukuItem *item;
    s32 sel;
    s32 i;
    M565Work *work = game->work;
    s32 alive;
    M565Player *player;
    s32 done = 0;
    s32 se0;
    s32 se1;
    s32 se2;
    s32 se3;
    s16 limit;
    float vol0;
    float pan0;
    float vol1;
    float pan1;
    float vol2;
    float pan2;
    float vol3;
    float pan3;
    float shk;
    float maxTime;

    fn_1_8BA8(&game->puku);
    alive = 0;
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        fn_1_7BDC(player);
        if (player->fallen == 0) {
            alive++;
        }
    }
    if (alive <= 1) {
        done = 1;
    }
    fn_1_4BCC(&game->stage);
    fn_1_3F14(&game->back);
    limit = work->timer / 60 + 30;
    if (lbl_1_bss_7810++ >= limit) {
        if (MgSeqModeGet() == 5) {
            if (stage->pick[0] != 0 && stage->pick[1] != 0) {
                sel = 1;
                if (game->puku.unk1D2 >= 2) {
                    sel = 0;
                }
                item = fn_1_3020(game, stage->pick[0], sel);
                if (item != 0) {
                    fn_1_A10(&item->pos, &vol0, &pan0);
                    se0 = fn_1_C18(0x8DE);
                    fn_1_CC8(se0, (s32)vol0);
                    fn_1_C98(se0, (s32)pan0);
                }
                item = fn_1_3020(game, stage->pick[1], sel);
                if (item != 0) {
                    fn_1_A10(&item->pos, &vol1, &pan1);
                    se1 = fn_1_C18(0x8DE);
                    fn_1_CC8(se1, (s32)vol1);
                    fn_1_C98(se1, (s32)pan1);
                }
                stage->pick[0] = 0;
                stage->pick[1] = 0;
            }
            else if (stage->pick[0] != 0) {
                sel = (float)(frand() % 10000) / 10000.0f < 5.0f / (50.0f + (float)(work->timer / 60));
                if (game->puku.unk1D2 >= 2) {
                    sel = 0;
                }
                item = fn_1_3020(game, stage->pick[0], sel);
                stage->pick[0] = 0;
                if (sel != 0) {
                    if (item != 0) {
                        fn_1_A10(&item->pos, &vol2, &pan2);
                        se2 = fn_1_C18(0x8DE);
                        fn_1_CC8(se2, (s32)vol2);
                        fn_1_C98(se2, (s32)pan2);
                    }
                }
                else if (item != 0) {
                    fn_1_A10(&item->pos, &vol3, &pan3);
                    se3 = fn_1_C18(0x8DD);
                    fn_1_CC8(se3, (s32)vol3);
                    fn_1_C98(se3, (s32)pan3);
                }
            }
        }
        lbl_1_bss_7810 = 0;
    }
    if (game->unk3828 != 0) {
        maxTime = Hu3DMotionMaxTimeGet(game->mdlId);
        if (Hu3DMotionTimeGet(game->mdlId) >= maxTime) {
            Hu3DModelAttrSet(game->mdlId, 1);
            game->unk3828 = 0;
        }
    }
    if (game->shakeTime != 0) {
        shk = game->shakeAmp * HuSin(game->shakePhase);
        game->shakePhase += game->shakeStep;
        game->shakeAmp *= game->shakeDecay;
        if (--game->shakeTime == 0) {
            game->shakeAmp = game->shakeDecay = game->shakeStep = game->shakePhase = 0.0f;
        }
        game->shake.x = shk MUL_SHAKE;
    }
    Center.x = game->center.x + game->shake.x;
    Center.y = game->center.y + game->shake.y;
    Center.z = game->center.z + game->shake.z;
    return done;
}

M565PukuItem *fn_1_3020(M565Game *game, M565Cell *cell, s32 arg2)
{
    M565Stage *stage = &game->stage;
    M565PukuItem *item = 0;
    M565Cell *cells[4];
    Vec dir;
    Vec out;
    Vec p;
    Vec q;
    float len;
    float mag;

    len = arg2 ? 1300.0f : 1200.0f;
    dir.x = cell->pos.x;
    dir.y = 0.0f;
    dir.z = cell->pos.z;
    mag = VECMag(&dir);
    VECNormalize(&dir, &dir);
    if (len < 200.0f + mag) {
        len = 200.0f + mag;
    }
    VECScale(&dir, &out, len);
    p = out;
    p.y = -800.0f;
    q = cell->pos;
    q.y = -1000.0f;
    item = fn_1_8C70(&game->puku, &p, &q, arg2, 500.0f);
    if (item == 0) {
        return 0;
    }
    if (arg2 != 0) {
        item->unk30 = 0x3C;
    }
    item->unk34 = cell;
    fn_1_5EB0(stage, &q, arg2, cells);
    if (arg2 != 0) {
        if (cells[0] != 0) {
            cells[0]->unk34 = 1;
            cells[0]->unk38 = item;
        }
        if (cells[1] != 0) {
            cells[1]->unk34 = 1;
            cells[1]->unk38 = item;
        }
        if (cells[2] != 0) {
            cells[2]->unk34 = 1;
            cells[2]->unk38 = item;
        }
        if (cells[3] != 0) {
            cells[3]->unk34 = 1;
            cells[3]->unk38 = item;
        }
    }
    else if (cells[0] != 0) {
        cells[0]->unk34 = 1;
        cells[0]->unk38 = item;
    }
    return item;
}

M565PukuItem *fn_1_3284(M565Game *game, s32 arg1, float angle, volatile float scale)
{
    M565Stage *stage = &game->stage;
    M565PukuItem *item = 0;
    Vec dir;
    Vec out;
    Vec p;
    Vec q;
    M565Cell *cells[4];
    float dist;

    dist = arg1 ? 1300.0f : 1200.0f;
    dir.x = HuSin(angle);
    dir.y = 0.0f;
    dir.z = HuCos(angle);
    VECScale(&dir, &out, dist);
    p = out;
    p.y = -800.0f;
    VECScale(&dir, &out, dist * scale);
    q = out;
    q.y = -1000.0f;
    item = fn_1_8C70(&game->puku, &p, &q, arg1, 500.0f);
    if (item == 0) {
        return 0;
    }
    if (arg1 != 0) {
        item->unk30 = 0x3C;
    }
    item->unk34 = 0;
    fn_1_5EB0(stage, &q, arg1, cells);
    if (arg1 != 0) {
        if (cells[0] != 0) {
            cells[0]->unk34 = 1;
            cells[0]->unk38 = item;
        }
        if (cells[1] != 0) {
            cells[1]->unk34 = 1;
            cells[1]->unk38 = item;
        }
        if (cells[2] != 0) {
            cells[2]->unk34 = 1;
            cells[2]->unk38 = item;
        }
        if (cells[3] != 0) {
            cells[3]->unk34 = 1;
            cells[3]->unk38 = item;
        }
    }
    else if (cells[0] != 0) {
        cells[0]->unk34 = 1;
        cells[0]->unk38 = item;
    }
    return item;
}

void fn_1_351C(M565Game *game)
{
    M565Stage *stage = &game->stage;
    M565Cell *cell;
    s32 z;
    s32 x;
    s16 mdl;

    Hu3DModelAttrReset(game->mdlId, 1);
    Hu3DMotionTimeSet(game->mdlId, 0.0f);
    Hu3DMotionSpeedSet(game->mdlId, 0.0f);
    game->unk3824 = 1;
    for (z = 0; z < 10; z++) {
        for (x = 0; x < 10; x++) {
            cell = &stage->cell[z][x];
            if (cell->state != 0x64 && cell->state != 0) {
                Hu3DModelPosSet(cell->mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(cell->mdl, 1);
                if (cell->state == 1) {
                    fn_1_A0(&stage->list, &cell->node, cell);
                }
                cell->state = 0x64;
                mdl = cell->mdl2;
                Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}

void fn_1_366C(M565Game *game, s32 time, float amp, float decay, float step)
{
    game->shakeTime = time;
    game->shakeAmp = amp;
    game->shakeDecay = decay;
    game->shakeStep = step;
    game->shakePhase = 90.0f;
}

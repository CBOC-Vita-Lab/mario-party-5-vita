#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/object.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"

#include "REL/m565dll.h"

#define M565_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))


s32 fn_1_E740(M565Work *work)
{
    M565Game *game = &work->game;
    s32 ret = 0;
    s32 i;
    s16 ok;
    M565Player *player;
    M565PukuItem *item;
    Vec face;
    Vec dir;
    float rad;
    double radD;
    float tgt;
    float angDiff;
    float maxTime;

    switch (work->mode) {
        case 0:
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                fn_1_8984(player, 0);
                Hu3DModelRotSet(player->mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelPosSet(player->mdlId, player->pos->x, 0.0f, player->pos->z);
                Hu3DMotionSet(player->mdlId, player->motion[0]);
                Hu3DModelAttrSet(player->mdlId, 0x40000001);
            }
            work->mode++;
            break;
        case 1:
            if (WipeCheckEnd() == 0) {
                work->mode++;
            }
            break;
        case 2:
            item = fn_1_3284(game, 1, 72.0f, 0.6f);
            if (item != 0) {
                item->unk30 = 10;
            }
            item = fn_1_3284(game, 1, 144.0f, 0.6f);
            if (item != 0) {
                item->unk30 = 10;
            }
            item = fn_1_3284(game, 1, 216.0f, 0.6f);
            if (item != 0) {
                item->unk30 = 10;
            }
            item = fn_1_3284(game, 1, 288.0f, 0.6f);
            if (item != 0) {
                item->unk30 = 10;
            }
            item = fn_1_3284(game, 1, 360.0f, 0.6f);
            if (item != 0) {
                item->unk30 = 10;
            }
            fn_1_C18(0x8DE);
            work->mode++;
            break;
        case 3:
            if (work->game.unk3824 == 0) {
                fn_1_C18(0x8DF);
                omVibrate(0, 0x1E, 0xC, 0);
                omVibrate(1, 0x1E, 0xC, 0);
                omVibrate(2, 0x1E, 0xC, 0);
                omVibrate(3, 0x1E, 0xC, 0);
                for (i = 0; i < 4; i++) {
                    player = &game->player[i];
                    Hu3DMotionSet(player->mdlId, player->motion[3]);
                    Hu3DModelAttrReset(player->mdlId, 0x40000001);
                }
                fn_1_366C(game, 0x3C, 25.0f, 0.95f, 90.0f);
                work->mode++;
            }
            break;
        case 4:
            player = &game->player[0];
            maxTime = Hu3DMotionMaxTimeGet(player->mdlId);
            if (!(Hu3DMotionTimeGet(player->mdlId) < maxTime)) {
                work->unk14 = 0;
                work->mode++;
            }
            break;
        case 5:
            if (work->unk14++ >= 0x3C) {
                for (i = 0; i < 4; i++) {
                    player = &game->player[i];
                    Hu3DMotionShiftSet(player->mdlId, player->motion[1], 0.0f, 4.0f, 0x40000001);
                }
                work->mode++;
            }
            break;
        case 6:
            ok = 0;
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                face.x = HuSin(player->angle);
                face.y = 0.0f;
                face.z = HuCos(player->angle);
                dir.x = -player->pos->x;
                dir.y = 0.0f;
                dir.z = -player->pos->z;
                VECNormalize(&dir, &dir);
                radD = acos(VECDotProduct(&face, &dir));
                rad = radD;
                angDiff = 180.0 * (rad / M_PI);
                tgt = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                tgt = M565_WRAP(tgt);
                if (((angDiff >= 0.0f) ? angDiff : -angDiff) > 3.0f) {
                    player->angle = fn_1_8F4(tgt, player->angle, 0.9f);
                }
                else {
                    Hu3DMotionShiftSet(player->mdlId, player->motion[0], 0.0f, 4.0f, 0x40000001);
                    player->mgPlayer->actor->rotY = tgt;
                    player->angle = tgt;
                    ok++;
                }
                Hu3DModelRotSet(player->mdlId, 0.0f, player->angle, 0.0f);
            }
            if (ok >= 4) {
                work->mode++;
            }
            break;
        case 7:
            if (work->game.puku.unk1D0 == 0 && work->game.unk3828 == 0) {
                work->mode++;
            }
            break;
        case 8:
            work->mode = 0;
            ret = 1;
            break;
    }
    return ret;
}

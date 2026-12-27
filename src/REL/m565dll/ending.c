#include "game/charman.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "humath.h"
#include "math.h"

#include "REL/m565dll.h"

#define M565_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))

static s32 lbl_1_bss_7890;
static float lbl_1_bss_7894;
static float lbl_1_bss_7898;
static Vec lbl_1_bss_789C;

s32 fn_1_EE4C(M565Work *work)
{
    M565Game *game = &work->game;
    M565Stage *stage = &game->stage;
    M565Puku *puku = &game->puku;
    M565Back *back = &game->back;
    s32 ret = 0;
    s32 i;
    s32 j;
    s32 flag;
    s32 count;
    s16 ok;
    s16 charNo[4];
    s32 playerNo;
    M565Player *player;
    M565Player *player2;
    Vec diff;
    Vec face;
    Vec ref;

    switch (work->mode) {
        case 0:
            if (stage->unk30D0 == 0 && puku->unk1D0 == 0) {
                flag = 0;
                for (i = 0; i < 4; i++) {
                    player = &game->player[i];
                    if (player->pos->y < -300.0f) {
                        if (player->pos->y > -9499.99f) {
                            flag = 1;
                        }
                    }
                    else {
                        if (((player->mgPlayer->actor->velY >= 0.0f) ? player->mgPlayer->actor->velY : -player->mgPlayer->actor->velY) > 0.0f) {
                            flag = 1;
                        }
                    }
                    MgPlayerVibrateKill(player->mgPlayer);
                }
                if (flag == 0) {
                    work->unk14 = 0;
                    work->mode++;
                }
            }
            break;
        case 1:
            count = 0;
            lbl_1_bss_789C = (Vec){ 0.0f, 0.0f, 0.0f };
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                fn_1_8984(player, 0);
                Hu3DMotionSet(player->mdlId, player->motion[0]);
                Hu3DModelAttrSet(player->mdlId, 0x40000001);
                Hu3DModelAttrReset(player->mdlId, 1);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                if (player->pos->y > -300.0f && player->fallen == 0) {
                    player->unk98 = 1;
                    VECAdd(&lbl_1_bss_789C, player->pos, &lbl_1_bss_789C);
                    count++;
                }
                CharModelVoiceVolSet(player->charNo, 0x7F);
            }
            if (count == 0) {
                work->mode = 0xA;
            }
            else {
                lbl_1_bss_789C.x /= (float)count;
                lbl_1_bss_789C.y = 150.0f;
                lbl_1_bss_789C.z /= (float)count;
                lbl_1_bss_7894 = 0.0f;
                for (i = 0; i < 4; i++) {
                    float angDiff;
                    float dist;
                    player = &game->player[i];
                    face.x = HuSin(player->rot->y);
                    face.y = 0.0f;
                    face.z = HuCos(player->rot->y);
                    ref.x = 0.0f;
                    ref.y = 0.0f;
                    ref.z = 1.0f;
                    VECNormalize(&ref, &ref);
                    angDiff = 180.0 * ((float)acos(VECDotProduct(&face, &ref)) / M_PI);
                    if (((angDiff >= 0.0f) ? angDiff : -angDiff) > 5.0f && player->unk98 != 0) {
                        Hu3DMotionShiftSet(player->mdlId, player->motion[1], 0.0f, 4.0f, 0x40000001);
                    }
                    player->angle = M565_WRAP(Hu3DData[player->mdlId].rot.y);
                    if (player->unk98 != 0) {
                        VECSubtract(player->pos, &lbl_1_bss_789C, &diff);
                        diff.y = 0.0f;
                        dist = VECMag(&diff);
                        if (lbl_1_bss_7894 < dist) {
                            lbl_1_bss_7894 = dist;
                        }
                    }
                }
                Hu3DModelAttrReset(back->mdl1C, 1);
                Hu3DModelAttrReset(back->mdl1E, 1);
                Hu3DModelAttrReset(back->mdl22, 1);
                game->shake = (Vec){ 0.0f, 0.0f, 0.0f };
                lbl_1_bss_7898 = CZoom;
                lbl_1_bss_7890 = 0;
                work->unk14 = 0;
                work->mode++;
            }
            break;
        case 2:
            if (lbl_1_bss_7890 == 0) {
                ok = 0;
                for (i = 0; i < 4; i++) {
                    float angDiff;
                    float tgt;
                    player = &game->player[i];
                    face.x = HuSin(player->angle);
                    face.y = 0.0f;
                    face.z = HuCos(player->angle);
                    ref.x = 0.0f;
                    ref.y = 0.0f;
                    ref.z = 1.0f;
                    VECNormalize(&ref, &ref);
                    angDiff = 180.0 * ((float)acos(VECDotProduct(&face, &ref)) / M_PI);
                    tgt = 180.0 * (atan2(ref.x, ref.z) / M_PI);
                    tgt = M565_WRAP(tgt);
                    if (((angDiff >= 0.0f) ? angDiff : -angDiff) > 3.0f) {
                        player->angle = fn_1_8F4(tgt, player->angle, 0.9f);
                    }
                    else {
                        Hu3DMotionShiftSet(player->mdlId, player->motion[0], 0.0f, 8.0f, 0x40000001);
                        player->mgPlayer->actor->rotY = tgt;
                        player->angle = tgt;
                        ok++;
                    }
                    Hu3DModelRotSet(player->mdlId, 0.0f, player->angle, 0.0f);
                }
                if (ok >= 4) {
                    lbl_1_bss_7890 = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    player = &game->player[i];
                    player2 = &game->player[j];
                    if (i != j && player->unk98 != 0 && player2->unk98 != 0) {
                        VECSubtract(player->pos, player2->pos, &diff);
                        diff.y = 0.0f;
                        if (VECMag(&diff) < 100.0f) {
                            VECScale(&diff, &diff, 0.1f);
                            VECAdd(player->pos, &diff, player->pos);
                            VECScale(&diff, &diff, -1.0f);
                            VECAdd(player2->pos, &diff, player2->pos);
                        }
                    }
                }
            }
            VECSubtract(&lbl_1_bss_789C, &game->center, &diff);
            game->center.x += 0.04f * diff.x;
            game->center.y += 0.04f * diff.y;
            game->center.z += 0.04f * diff.z;
            CZoom += 0.04f * ((lbl_1_bss_7898 - (1000.0f - lbl_1_bss_7894)) - CZoom);
            CRot.x += 0.04f * -CRot.x;
            if (work->unk14++ >= 0x3C) {
                Hu3DModelAttrReset(back->mdl20, 1);
                Hu3DMotionShapeTimeSet(back->mdl20, 0.0f);
                Hu3DModelPosSet(back->mdl20, game->center.x, 0.0f, game->center.z - 900.0f);
                work->mode++;
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                charNo[i] = -1;
                player = &game->player[i];
                if (player->unk98 != 0) {
                    charNo[i] = player->charNo;
                    Hu3DMotionShiftSet(player->mdlId, player->motion[5], 0.0f, 8.0f, 0);
                    Hu3DModelAttrReset(player->mdlId, 0x40000001);
                    playerNo = player->no;
                    if (_CheckFlag(0x1000F) == 0) {
                        GwPlayer[playerNo].mgCoinBonus = 10;
                    }
                }
            }
            work->mesId = GameMesCreate(4, 3, charNo[0], charNo[1], charNo[2], charNo[3]);
            work->unk14 = 0;
            work->mode++;
            break;
        case 4:
            if (work->bgmStream < 0) {
                work->bgmStream = fn_1_DF0(0x79);
            }
            if (++work->unk14 >= 0xD1) {
                work->mesId = -1;
                work->unk14 = 0;
                work->mode = 0xC;
            }
            break;
        case 10:
            work->mesId = GameMesCreate(2, 2);
            work->unk14 = 0;
            work->mode++;
            break;
        case 11:
            if (work->bgmStream < 0) {
                work->bgmStream = fn_1_DF0(0x7B);
            }
            if (work->unk14 == 0) {
                CharLoseVoicePlay(-1, -1, -1, -1);
            }
            if (++work->unk14 >= 0xD1) {
                work->mesId = -1;
                work->unk14 = 0;
                work->mode++;
            }
            break;
        case 12:
            work->unk14 = 0;
            ret = 1;
            break;
    }
    return ret;
}

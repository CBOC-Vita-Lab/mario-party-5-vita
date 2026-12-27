#define _MATH_H
#include "REL/m504dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/wipe.h"
#include "dolphin/mtx.h"

extern double sin(double x);
extern int rand8(void);

// other units of this module (TODO(shared header): move into include/REL/m504dll.h)
extern s32 lbl_1_data_45E0[4];
void fn_1_10CEC(M504Game *game, float x, float y);
void fn_1_63C(s32 seNo, s32 speed);
s32 fn_1_794(s16 streamId);

Vec lbl_1_data_48C8 = { 0.0f, 0.0f, 3750.0f };
Vec lbl_1_data_48D4 = { 0.0f, 0.0f, 3600.0f };
Vec lbl_1_data_48E0 = { 0.0f, 850.0f, 5300.0f };
Vec lbl_1_data_48EC = { 0.0f, 150.0f, 3800.0f };
Vec lbl_1_data_48F8 = { 0.0f, 8000.0f, 1500.0f };
Vec lbl_1_data_4904 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_4910 = { 0.0f, 0.0f, 0.0f };
Vec lbl_1_data_491C[10] = {
    { -150.0f, 50.0f, 3500.0f },
    { -250.0f, 200.0f, 3700.0f },
    { 250.0f, 150.0f, 3500.0f },
    { -250.0f, 100.0f, 3400.0f },
    { -100.0f, 50.0f, 4000.0f },
    { -150.0f, 100.0f, 4100.0f },
    { 100.0f, 100.0f, 4100.0f },
    { 350.0f, 50.0f, 3900.0f },
    { 450.0f, 150.0f, 3500.0f },
    { 100.0f, 150.0f, 3300.0f },
};
Vec lbl_1_data_4994[10] = {
    { 30.0f, 10.0f, 0.0f },
    { 30.0f, 5.0f, 0.0f },
    { 30.0f, -10.0f, 0.0f },
    { 30.0f, 5.0f, 0.0f },
    { 30.0f, 10.0f, 0.0f },
    { 30.0f, 10.0f, 0.0f },
    { 30.0f, -10.0f, 0.0f },
    { 30.0f, -10.0f, 0.0f },
    { 30.0f, -5.0f, 0.0f },
    { 30.0f, -5.0f, 0.0f },
};
Vec lbl_1_data_4A0C[10] = {
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
};

s16 lbl_1_bss_7A08[10];
float lbl_1_bss_7A1C;
float lbl_1_bss_7A20;

// NONMATCHING: two locals swap registers (r25/r26)
s32 fn_1_118E8(M504Game *game)
{
    M504Char *chr = &game->slot[game->winner].chr;
    M504Wanwan *ww = &game->slot[game->winner].wanwan;
    M504Camera *cam = &game->slot[game->winner].cam;
    s16 *mdl = game->mdl;
    s32 ret = 0;
    s32 i;
    s16 id;
    float time;
    float maxTime;
    float f;

    switch (game->step) {
        case 0:
            lbl_1_bss_7A20 = 320.0f;
            lbl_1_bss_7A1C = 240.0f;
            fn_1_10CEC(game, lbl_1_bss_7A20, lbl_1_bss_7A1C);
            WipeCreate(2, 0, 60);
            WipeColorSet(255, 255, 255);
            for (i = 0; i < 4; i++) {
                if (game->slot[i].stage.sfxId >= 0) {
                    fn_1_63C(game->slot[i].stage.sfxId, 1000);
                    game->slot[i].stage.sfxId = -1;
                }
            }
            game->timer = 0;
            game->step++;
            break;
        case 1:
            if (++game->timer >= 60) {
                game->timer = 60;
            }
            if (game->winner == 0) {
                lbl_1_bss_7A20 = 320.0f + (325.0f * game->timer) / 60.0f;
                lbl_1_bss_7A1C = 240.0f + (245.0f * game->timer) / 60.0f;
            } else if (game->winner == 1) {
                lbl_1_bss_7A20 = 320.0f - (325.0f * game->timer) / 60.0f;
                lbl_1_bss_7A1C = 240.0f + (245.0f * game->timer) / 60.0f;
            } else if (game->winner == 2) {
                lbl_1_bss_7A20 = 320.0f + (325.0f * game->timer) / 60.0f;
                lbl_1_bss_7A1C = 240.0f - (245.0f * game->timer) / 60.0f;
            } else {
                lbl_1_bss_7A20 = 320.0f - (325.0f * game->timer) / 60.0f;
                lbl_1_bss_7A1C = 240.0f - (245.0f * game->timer) / 60.0f;
            }
            fn_1_10CEC(game, lbl_1_bss_7A20, lbl_1_bss_7A1C);
            if (WipeCheckEnd() == 0 && game->timer >= 60) {
                game->timer = 0;
                game->step++;
            }
            break;
        case 2:
            Hu3DModelAttrSet(chr->mdlHook, 1);
            Hu3DModelAttrSet(*game->slot[0].chr.obj->mdlId, 1);
            Hu3DModelAttrSet(*game->slot[1].chr.obj->mdlId, 1);
            Hu3DModelAttrSet(*game->slot[2].chr.obj->mdlId, 1);
            Hu3DModelAttrSet(*game->slot[3].chr.obj->mdlId, 1);
            Hu3DModelAttrReset(*game->slot[game->winner].chr.obj->mdlId, 1);
            Hu3DModelAttrReset(game->slot[game->winner].stage.mdl6, 1);
            Hu3DModelAttrReset(game->slot[game->winner].stage.mdl1C, 1);
            Hu3DModelAttrReset(game->slot[game->winner].stage.mdl1E, 1);
            Hu3DModelAttrReset(game->slot[game->winner].stage.mdl20, 1);
            game->endFlag = 1;
            CharModelVoicePanSet(chr->charNo, 64);
            cam->look = lbl_1_data_48EC;
            cam->lookGoal = cam->look;
            cam->pos = lbl_1_data_48E0;
            cam->posGoal = cam->pos;
            chr->obj->trans.x = lbl_1_data_48C8.x;
            chr->obj->trans.y = lbl_1_data_48C8.y;
            chr->obj->trans.z = lbl_1_data_48C8.z;
            chr->obj->rot.y = 0.0f;
            Hu3DModelPosSetV(ww->mdl, &lbl_1_data_48D4);
            Hu3DModelRotSet(ww->mdl, 0.0f, 0.0f, 0.0f);
            Hu3DMotionSet(ww->mdl, ww->mtn[0]);
            Hu3DMotionSpeedSet(ww->mdl, 1.0f);
            Hu3DMotionTimeSet(ww->mdl, 0.0f);
            Hu3DModelAttrSet(ww->mdl, 0x40000001);
            for (i = 0; i < 4; i++) {
                Hu3DMotionSet(*game->slot[i].chr.obj->mdlId, *game->slot[i].chr.obj->mtnId);
            }
            Hu3DMotionSpeedSet(*chr->obj->mdlId, 1.0f);
            Hu3DMotionTimeSet(*chr->obj->mdlId, 0.0f);
            Hu3DModelAttrSet(*chr->obj->mdlId, 0x40000001);
            lbl_1_data_48F8.z = 1200.0f + chr->obj->trans.z;
            lbl_1_data_4910.z = chr->obj->trans.z;
            Hu3DShadowMultiPosSet(&lbl_1_data_48F8, &lbl_1_data_4904, &lbl_1_data_4910, lbl_1_data_45E0[game->winner]);
            for (i = 0; i < 10; i++) {
                if (i % 3 == 0) {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001F, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7A08[i] = id;
                } else if (i % 3 == 1) {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0020, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7A08[i] = id;
                } else {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0021, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7A08[i] = id;
                }
                Hu3DModelAttrReset(lbl_1_bss_7A08[i], 1);
                Hu3DModelAttrSet(lbl_1_bss_7A08[i], 0x40000001);
                Hu3DModelPosSetV(lbl_1_bss_7A08[i], &lbl_1_data_491C[i]);
                Hu3DModelRotSetV(lbl_1_bss_7A08[i], &lbl_1_data_4994[i]);
                Hu3DModelScaleSet(lbl_1_bss_7A08[i], 0.3f, 0.3f, 0.3f);
                Hu3DModelCameraSet(lbl_1_bss_7A08[i], lbl_1_data_45E0[game->winner]);
                Hu3DMotionSpeedSet(lbl_1_bss_7A08[i], 4.0f);
                Hu3DMotionTimeSet(lbl_1_bss_7A08[i], 10.0f * i);
                Hu3DModelShadowSet(lbl_1_bss_7A08[i]);
            }
            WipeCreate(1, 0, 60);
            game->step++;
            break;
        case 3:
            if (WipeCheckEnd() == 0) {
                game->mesId = GameMesCreate(4, 3, chr->charNo, -1, -1, -1);
                Hu3DMotionShiftSet(*chr->obj->mdlId, chr->obj->mtnId[9], 0.0f, 10.0f, 0);
                Hu3DMotionShiftSet(ww->mdl, ww->mtn[8], 0.0f, 10.0f, 0x40000001);
                game->timer = 0;
                game->step++;
            }
            break;
        case 4:
            if (game->jingleId < 0) {
                game->jingleId = fn_1_794(0x79);
            }
            if (++game->timer >= 0xD1) {
                game->mesId = -1;
                game->timer = 0;
                game->step++;
            }
            break;
        default:
            game->timer = 0;
            ret = 1;
            break;
    }
    maxTime = Hu3DMotionMaxTimeGet(*lbl_1_bss_7A08);
    for (i = 0; i < 10; i++) {
        time = Hu3DMotionTimeGet(lbl_1_bss_7A08[i]);
        if (time < 1.0f) {
            if (lbl_1_data_491C[i].x < 0.0f) {
                lbl_1_data_4A0C[i].x = 4.0f * ((rand8() % 6) - 3);
            } else {
                lbl_1_data_4A0C[i].x = 4.0f * ((rand8() % 6) - 4);
            }
            if (lbl_1_data_491C[i].y < 150.0f) {
                lbl_1_data_4A0C[i].y = 2.0f * ((rand8() % 6) - 3);
            } else {
                lbl_1_data_4A0C[i].y = 2.0f * ((rand8() % 6) - 4);
            }
            PSVECScale(&lbl_1_data_4A0C[i], &lbl_1_data_4A0C[i], 2.0f / maxTime);
        }
        PSVECAdd(&lbl_1_data_491C[i], &lbl_1_data_4A0C[i], &lbl_1_data_491C[i]);
        f = 10.0 * sin(3.141592653589793 * (180.0f + (180.0f * time) / maxTime) / 180.0);
        if (lbl_1_data_491C[i].y < 20.0f) {
            lbl_1_data_491C[i].y = 20.0f;
        }
        Hu3DModelPosSet(lbl_1_bss_7A08[i], lbl_1_data_491C[i].x, f + lbl_1_data_491C[i].y, lbl_1_data_491C[i].z);
    }
    return ret;
}

void fn_1_128E0(M504Game *game)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(lbl_1_bss_7A08[i], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_7A08[i], 1);
        Hu3DModelKill(lbl_1_bss_7A08[i]);
    }
}

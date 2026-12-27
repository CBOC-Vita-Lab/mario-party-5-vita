#define _MATH_H
#include "REL/m562dll.h"

#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/wipe.h"

extern double sin(double x);

s32 fn_1_27950(M562Work *work);

Vec lbl_1_data_D98 = { 0.0f, 1000.0f, 1400.0f };
Vec lbl_1_data_DA4 = { 0.0f, 100.0f, -200.0f };

M562Tile *lbl_1_bss_7960;
s16 lbl_1_bss_7964[20];
s16 lbl_1_bss_798C;

// Floor-fall event: tiles collapse in a random order, then the player falls
s32 fn_1_27950(M562Work *work)
{
    void *hud = &work->unk2858;
    M562Camera *camera = &work->camera[0];
    M562Stage *stage = &work->stageTiles;
    M562Player *player = &work->player;
    void *playerSub = (char *)player + 0x6C;
    M562Koopa *koopa = &work->koopa;
    M562KoopaPart *part = &work->koopa.part;
    M562Back *back = &work->back;
    void *fire = &work->fire;
    s32 ret = 0;
    s32 i;
    s16 a;
    s16 b;
    s32 xi;
    s32 zi;
    s16 tmp;
    s32 sub;
    float t;
    float v;
    float w;

    switch (work->unk10) {
        case 0:
            back->unk24 = 0;
            back->unk28 = 0;
            sub = GwSystem.subGameNo;
            if (sub >= 3) {
                work->unk1C = 0;
                work->unk10 = 4;
                break;
            }
            xi = 0.99f * (125.0f + (player->pos.x - -500.0f)) / 250.0f;
            zi = 0.99f * (125.0f + (player->pos.z - -375.0f)) / 250.0f;
            lbl_1_bss_7960 = &stage->tile[(s16)xi + (s16)zi * 5];
            for (i = 0; i < 20; i++) {
                lbl_1_bss_7964[i] = i;
            }
            for (i = 0; i < 20; i++) {
                a = frand() % 20;
                b = frand() % 20;
                tmp = lbl_1_bss_7964[a];
                lbl_1_bss_7964[a] = lbl_1_bss_7964[b];
                lbl_1_bss_7964[b] = tmp;
            }
            camera->mode = 1;
            camera->posGoal = lbl_1_data_D98;
            camera->lookGoal = lbl_1_data_DA4;
            camera->modeOld = 0;
            camera->rate = 0.04f;
            camera->slerpRate = 0.04f;
            player->unk4 = 0;
            player->unk9A = 26;
            player->unk9C = 1;
            Hu3DMotionSpeedSet(player->unk24, 3.0f);
            lbl_1_bss_798C = 0;
            work->unk1C = 0;
            work->unk10++;
            // fallthrough
        case 1:
            if (work->unk28AC < 0) {
                work->unk28AC = fn_1_814(0x8B5);
            }
            t = work->unk1C / 120.0f;
            if (t > 1.0f) {
                v = 1.0f;
            } else {
                if (t < 0.0f) {
                    w = 0.0f;
                } else {
                    w = t;
                }
                v = w;
            }
            t = v;
            Hu3DMotionSpeedSet(back->mdl40, 0.25 + 2.0 * sin(3.141592653589793 * (180.0f * t) / 180.0));
            Hu3DMotionSpeedSet(player->unk24, 3.0f);
            work->unk1C++;
            if (work->unk1C % 10 == 0) {
                fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
                omVibrate(player->unk14, 20, 12, 0);
            }
            if (work->unk1C % 5 == 0) {
                if (lbl_1_bss_798C < 20) {
                    M562Tile *tile = &stage->tile[lbl_1_bss_7964[lbl_1_bss_798C]];

                    if (tile != lbl_1_bss_7960 && tile != koopa->tile) {
                        fn_1_814(0x8C3);
                        tile->state = 10;
                    }
                    lbl_1_bss_798C++;
                } else {
                    Hu3DMotionSpeedSet(player->unk24, 1.0f);
                    work->unk1C = 0;
                    work->unk10++;
                }
            }
            break;
        case 2:
            fn_1_814(0x8C3);
            lbl_1_bss_7960->state = 10;
            player->unkC4 = 0.0f;
            player->unk4 = 0;
            player->unk9A = 23;
            player->unk9C = 0;
            Hu3DMotionSpeedSet(player->unk24, 1.0f);
            work->unk1C = 0;
            work->unk10++;
            break;
        case 3:
            work->unk1C++;
            if (work->unk1C == 28) {
                player->unk9A = 0;
                player->unk9C = 0;
            }
            if (work->unk1C >= 30) {
                player->unkC4 -= 1.5f;
                player->pos.y += player->unkC4;
                if (player->pos.y < -2000.0f) {
                    work->unk1C = 0;
                    work->unk10++;
                }
            }
            break;
        case 4:
            if (++work->unk1C >= 30) {
                WipeCreate(2, 0, 60);
                WipeColorSet(0, 0, 0);
                player->unk4 = player->unk6 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 5:
            work->unk1C++;
            if (WipeCheckEnd() == 0) {
                work->unk1C = 0;
                work->unk10 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

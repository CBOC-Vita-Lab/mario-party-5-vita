#define _MATH_H
#include "REL/m562dll.h"

#include "game/charman.h"
#include "game/hu3d.h"
#include "game/wipe.h"

extern double sin(double x);
extern double cos(double x);
extern double atan2(double y, double x);

extern s32 fn_1_1D9C(M562Work *work);
extern float fn_1_36EC(float a, float b, float c);
extern s32 fn_1_AD98(M562Player *player, Vec *dir, float f);

s32 fn_1_2C118(M562Work *work);
s32 fn_1_2C648(M562Work *work);
s32 fn_1_2CB80(Vec *a, Vec *p0, Vec *p1, float *dist);

Vec lbl_1_data_F88 = { 0.0f, 0.0f, 0.0f };
Vec lbl_1_data_F94 = { 0.0f, 0.0f, 0.0f };

#define M562_ANG(x, z) (180.0 * (atan2((x), (z)) / 3.141592653589793))

// Winner / ending sequence of each stage
s32 fn_1_2C118(M562Work *work)
{
    M562Camera *camera = &work->camera[0];
    M562Player *player = &work->player;
    M562Koopa *koopa = &work->koopa;
    void *playerSub = (char *)player + 0x6C;
    s32 ret = 0;
    Vec dir;
    s32 ok;
    float t;
    float dist;
    float v;
    float w;

    switch (work->unk10) {
        case 0:
            if (work->bgmStream >= 0) {
                fn_1_9F4(work->bgmStream, 100);
                work->bgmStream = -1;
            }
            if (lbl_1_bss_0->unk28B0 >= 0) {
                fn_1_864(lbl_1_bss_0->unk28B0, 1000);
            }
            fn_1_1D9C(work);
            work->unk1C = 0;
            work->unk10++;
            // fallthrough
        case 1:
            lbl_1_data_F88 = camera->pos;
            lbl_1_data_F94 = camera->look;
            camera->mode = 0;
            camera->rate = 0.2f;
            work->unk1C = 0;
            work->unk10++;
            break;
        case 2:
            t = work->unk1C / 60.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            camera->lookGoal.x = lbl_1_data_F94.x + t * (player->pos.x - lbl_1_data_F94.x);
            camera->lookGoal.y = lbl_1_data_F94.y + t * (player->pos.y - lbl_1_data_F94.y);
            camera->lookGoal.z = lbl_1_data_F94.z + t * (player->pos.z - lbl_1_data_F94.z);
            PSVECSubtract(&camera->lookGoal, &camera->posGoal, &dir);
            dist = PSVECMag(&dir);
            if (dist > 1000.0f) {
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 0.04f * (dist - 1000.0f));
                PSVECAdd(&camera->posGoal, &dir, &camera->posGoal);
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            if (fn_1_AD98(player, &dir, 0.9f) != 0) {
                player->unk9A = 0;
                player->unk9C = 1;
            }
            ok = 1;
            if (work->stage == 3) {
                ok = fn_1_2C648(work);
            }
            work->unk1C++;
            if ((work->unk1C >= 60 && ok != 0) || work->unk1C >= 180) {
                fn_1_A6C(0x7A);
                if (work->unk22 == 2) {
                    CharLoseVoicePlay(player->unk18, -1, -1, -1);
                    player->unk9A = 25;
                    player->unk9C = 0;
                    work->unk1C = 0;
                    work->unk10 = 10;
                } else {
                    work->unk1C = 0;
                    work->unk10++;
                }
            }
            break;
        case 3:
            work->unk1C = 0;
            work->unk10++;
            break;
        case 4:
            player->unk9A = 29;
            player->unk9C = 0;
            if (++work->unk1C >= 120) {
                WipeCreate(2, 0x89, 60);
                fn_1_814(0x8B6);
                work->unk1C = 0;
                work->unk10 = 20;
            }
            break;
        case 10:
            player->unk9A = 25;
            player->unk9C = 0;
            if (++work->unk1C >= 180) {
                WipeCreate(2, 0x89, 60);
                fn_1_814(0x8B6);
                work->unk1C = 0;
                work->unk10 = 20;
            }
            break;
        case 20:
            if (WipeCheckEnd() == 0) {
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 21:
            if (++work->unk1C >= 90) {
                work->unk1C = 0;
                work->unk10 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_2C648(M562Work *work)
{
    Vec playerPos;
    Vec koopaPos;
    Vec camPos;
    Vec toKoopa;
    Vec toPlayer;
    Vec camToKoopa;
    float closest;
    float camToPlayerLen;
    float camToKoopaLen;
    float t;
    M562Koopa *koopa = &work->koopa;
    M562Player *player = &work->player;
    M562Camera *camera = &work->camera[0];
    s32 ret = 1;

    playerPos = player->pos;
    koopaPos = koopa->pos;
    camPos = camera->posGoal;
    playerPos.y = camPos.y = koopaPos.y = 0.0f;
    PSVECSubtract(&camPos, &playerPos, &toPlayer);
    camToPlayerLen = PSVECMag(&toPlayer);
    PSVECSubtract(&camPos, &koopaPos, &camToKoopa);
    camToKoopaLen = PSVECMag(&camToKoopa);
    koopa->unk4A = 0;
    koopa->unk4C = 1;
    if (camToKoopaLen < 150.0f + camToPlayerLen) {
        closest = 0.0f;
        fn_1_2CB80(&koopaPos, &camPos, &playerPos, &closest);
        if (closest < 200.0f) {
            koopa->unk4A = 1;
            koopa->unk4C = 1;
            PSVECSubtract(&koopaPos, &playerPos, &toKoopa);
            if (toKoopa.x || toKoopa.z) {
                PSVECNormalize(&toKoopa, &toKoopa);
            } else {
                toKoopa.z = 1.0f;
            }
            koopa->rotGoal = (M562_ANG(toKoopa.x, toKoopa.z) > 180.0)
                ? M562_ANG(toKoopa.x, toKoopa.z) - 360.0
                : ((M562_ANG(toKoopa.x, toKoopa.z) <= -180.0) ? 360.0 + M562_ANG(toKoopa.x, toKoopa.z) : M562_ANG(toKoopa.x, toKoopa.z));
            if (koopa->pos.z <= -400.0f || koopa->pos.z >= 400.0f) {
                koopa->rotGoal = (koopaPos.x > 0.0f) ? -90.0f : 90.0f;
            }
            koopa->speed = 8.5f;
            t = (koopa->speed - 4.5f) / 4.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            Hu3DMotionSpeedSet(koopa->mdl20, 1.0 + t);
            koopa->rotY = fn_1_36EC(koopa->rotGoal, koopa->rotY, 0.95f);
            toKoopa.x = koopa->speed * sin(3.141592653589793 * koopa->rotY / 180.0);
            toKoopa.z = koopa->speed * cos(3.141592653589793 * koopa->rotY / 180.0);
            koopa->pos.x += toKoopa.x;
            koopa->pos.z += toKoopa.z;
            koopa->unk64 = koopa->rotY;
            ret = 0;
        }
    }
    return ret;
}

s32 fn_1_2CB80(Vec *a, Vec *p0, Vec *p1, float *dist)
{
    Vec dir;
    Vec pt;
    Vec diff;
    float dotP0;
    float dotA;
    float t;
    float v;
    float w;
    s32 ok;

    PSVECSubtract(p1, p0, &dir);
    dotP0 = PSVECDotProduct(p0, &dir);
    dotA = PSVECDotProduct(a, &dir);
    t = (-dotP0 + dotA) / (dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
    ok = 0;
    if (t >= 0.0f) {
        if (t <= 1.0f) {
            ok = 1;
        }
    }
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
    pt.x = p0->x + t * dir.x;
    pt.y = p0->y + t * dir.y;
    pt.z = p0->z + t * dir.z;
    PSVECSubtract(&pt, a, &diff);
    *dist = PSVECMag(&diff);
    return ok;
}

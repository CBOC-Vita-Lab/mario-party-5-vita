#include "REL/m504dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/wipe.h"
#include "dolphin/mtx.h"
#include "math.h"
#include "string.h"

#define M504_ABSF(x) ((x) >= 0.0f ? (x) : -(x))

extern int rand8(void);

// opening effect/work block (bss 0x7870, size 0x18C)
typedef struct M504OpenWork_s {
    /* 0x00 */ s32 cnt;
    /* 0x04 */ s32 sub;
    /* 0x08 */ s32 flag;
    /* 0x0C */ s32 state;
    /* 0x10 */ s16 mdl[10];
    /* 0x24 */ s16 fx[20];
    /* 0x4C */ s32 active[20];
    /* 0x9C */ Vec vel[20];
} M504OpenWork;

// other units of this module (TODO(shared header): move into include/REL/m504dll.h)
extern s32 lbl_1_data_45E0[4];
s32 fn_1_5EC(s32 seNo);
s32 fn_1_76C(s16 streamId);
void fn_1_C99C(M504Camera *cam, u16 axis, s32 time, float amp, float decay, float speed);
void fn_1_CC3C(M504Camera *cam, Vec *pos, Vec *up, Vec *look);
void fn_1_CC88(M504Camera *cam, Vec *pos, Vec *up, Vec *look);
s32 fn_1_CCEC(M504Camera *cam, volatile float speed, Vec *up);

void fn_1_10CEC(M504Game *game, float x, float y);
void fn_1_11088(void);
void fn_1_11198(Vec pos, Vec vel);
void fn_1_11360(Vec pos, Vec vel);
void fn_1_11548(Mtx m, Vec *out);

Vec lbl_1_data_4648 = { 0.0f, 0.0f, 100.0f };
Vec lbl_1_data_4654 = { 0.0f, 180.0f, 0.0f };
Vec lbl_1_data_4660 = { 220.0f, 0.0f, 250.0f };
Vec lbl_1_data_466C = { 0.0f, -120.0f, 0.0f };
Vec lbl_1_data_4678 = { 0.0f, 0.0f, -600.0f };
Vec lbl_1_data_4684 = { 0.0f, 0.0f, -100.0f };
Vec lbl_1_data_4690 = { 0.0f, 0.0f, 100.0f };
Vec lbl_1_data_469C = { 0.0f, 0.0f, 0.0f };
Vec lbl_1_data_46A8 = { 0.0f, 0.0f, 0.0f };
Vec lbl_1_data_46B4 = { 0.0f, 18.0f, 200.0f };
Vec lbl_1_data_46C0 = { 90.0f, 0.0f, 0.0f };
Vec lbl_1_data_46CC[10] = {
    { -150.0f, 50.0f, -500.0f },
    { 50.0f, 200.0f, -700.0f },
    { 230.0f, 150.0f, -500.0f },
    { -400.0f, 100.0f, -600.0f },
    { -250.0f, 200.0f, -700.0f },
    { -200.0f, 150.0f, -500.0f },
    { 250.0f, 50.0f, -500.0f },
    { 300.0f, 200.0f, -700.0f },
    { 350.0f, 150.0f, -500.0f },
    { 200.0f, 300.0f, -700.0f },
};
Vec lbl_1_data_4744[10] = {
    { 30.0f, 15.0f, 0.0f },
    { 30.0f, -5.0f, 0.0f },
    { 30.0f, -15.0f, 0.0f },
    { 30.0f, 15.0f, 0.0f },
    { 30.0f, 10.0f, 0.0f },
    { 30.0f, 5.0f, 0.0f },
    { 30.0f, -5.0f, 0.0f },
    { 30.0f, -10.0f, 0.0f },
    { 30.0f, -15.0f, 0.0f },
    { 30.0f, -10.0f, 0.0f },
};
Vec lbl_1_data_47BC[10] = {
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
Vec lbl_1_data_4834 = { 0.0f, 432.0f, 522.0f };
Vec lbl_1_data_4840 = { 0.0f, 332.0f, 1481.0f };
Vec lbl_1_data_484C = { 0.0f, 1800.0f, 1250.0f };
Vec lbl_1_data_4858[2] = { { 0.0f, 100.0f, -600.0f }, { 0.0f, 0.0f, 300.0f } };
Vec lbl_1_data_4870 = { 0.0f, 200.0f, 250.0f };
Vec lbl_1_data_487C = { 0.0f, 8000.0f, 1500.0f };
Vec lbl_1_data_4888 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_4894 = { 0.0f, 0.0f, 0.0f };

float lbl_1_bss_7848[10];
M504OpenWork lbl_1_bss_7870;
float lbl_1_bss_79FC;
float lbl_1_bss_7A00;

// NONMATCHING: by-value Vec arg temps and spilled/register float locals differ
s32 fn_1_E14C(M504Game *game)
{
    M504Char *chr = &game->slot[0].chr;
    M504Stage *stage = &game->slot[0].stage;
    M504Wanwan *ww = &game->slot[0].wanwan;
    M504Camera *cam = &game->slot[0].cam;
    s16 *mdl = game->mdl;
    s32 ret = 0;
    s32 i;
    s16 id;
    s32 n;
    float t;
    float maxTime;
    float time;
    Mtx mtx;
    Vec tmpv;
    M504OpenWork work;
    M504OpenWork *wp;

    fn_1_11088();
    switch (game->step) {
        case 0:
            // ORIGINAL BUG: clears a stack copy, so lbl_1_bss_7870 itself is never cleared (harmless: REL bss
            // starts zeroed and the struct is only written later). Memory-safe, so kept as-is, no TARGET_PC guard.
            work = lbl_1_bss_7870;
            wp = &work;
            memset(wp, 0, sizeof(work));
            game->jingleId = fn_1_76C(0x4D);
            ww->ofs.z = 0.0f;
            game->endFlag = 1;
            for (i = 0; i < 10; i++) {
                if (i % 3 == 0) {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001F, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7870.mdl[i] = id;
                } else if (i % 3 == 1) {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0020, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7870.mdl[i] = id;
                } else {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0021, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7870.mdl[i] = id;
                }
                Hu3DModelAttrReset(lbl_1_bss_7870.mdl[i], 1);
                Hu3DModelAttrSet(lbl_1_bss_7870.mdl[i], 0x40000001);
                Hu3DModelPosSetV(lbl_1_bss_7870.mdl[i], &lbl_1_data_46CC[i]);
                Hu3DModelRotSetV(lbl_1_bss_7870.mdl[i], &lbl_1_data_4744[i]);
                Hu3DModelScaleSet(lbl_1_bss_7870.mdl[i], 0.3f, 0.3f, 0.3f);
                Hu3DModelCameraSet(lbl_1_bss_7870.mdl[i], lbl_1_data_45E0[0]);
                Hu3DMotionSpeedSet(lbl_1_bss_7870.mdl[i], 4.0f);
                Hu3DMotionTimeSet(lbl_1_bss_7870.mdl[i], 10.0f * i);
                Hu3DModelShadowSet(lbl_1_bss_7870.mdl[i]);
            }
            for (i = 0; i < 20; i++) {
                lbl_1_bss_7870.active[i / 2] = 0;
                if (i < 10) {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0022, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7870.fx[i] = id;
                } else {
                    id = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0023, 0x10000000, HEAP_MODEL));
                    lbl_1_bss_7870.fx[i] = id;
                }
                Hu3DModelAttrSet(lbl_1_bss_7870.fx[i], 1);
                Hu3DModelAttrSet(lbl_1_bss_7870.fx[i], 0x40000002);
                Hu3DModelPosSet(lbl_1_bss_7870.fx[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(lbl_1_bss_7870.fx[i], lbl_1_data_45E0[0]);
                Hu3DMotionSpeedSet(lbl_1_bss_7870.fx[i], 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_7870.fx[i], 0.0f);
            }
            for (i = 0; i < 4; i++) {
                omSetTra(game->slot[i].chr.obj, lbl_1_data_4660.x, lbl_1_data_4660.y, lbl_1_data_4660.z);
                omSetRot(game->slot[i].chr.obj, lbl_1_data_466C.x, lbl_1_data_466C.y, lbl_1_data_466C.z);
                Hu3DModelPosSetV(game->slot[i].wanwan.mdl, &lbl_1_data_4690);
                game->slot[i].cam.lookGoal = game->slot[i].cam.look = lbl_1_data_4870;
                game->slot[i].cam.posGoal = game->slot[i].cam.pos = lbl_1_data_484C;
                lbl_1_data_487C.z = 700.0f + game->slot[i].chr.obj->trans.z;
                lbl_1_data_4894.z = game->slot[i].chr.obj->trans.z;
                Hu3DModelAttrSet(*game->slot[i].chr.obj->mdlId, 1);
                Hu3DShadowMultiPosSet(&lbl_1_data_487C, &lbl_1_data_4888, &lbl_1_data_4894, lbl_1_data_45E0[i]);
                Hu3DModelAttrSet(game->slot[i].stage.mdl14, 1);
                Hu3DModelAttrSet(game->slot[i].stage.mdl14, 0x40000001);
                Hu3DModelPosSetV(game->slot[i].stage.mdl14, &lbl_1_data_46B4);
                Hu3DModelRotSetV(game->slot[i].stage.mdl14, &lbl_1_data_46C0);
            }
            Hu3DModelAttrReset(*chr->obj->mdlId, 1);
            cam->up = (Vec){ 0.0f, 1.0f, 0.0f };
            cam->lookGoal = cam->look = lbl_1_data_4858[0];
            cam->posGoal = cam->pos = lbl_1_data_4834;
            ww->pos = lbl_1_data_4678;
            ww->rot = (Vec){ 0.0f, 45.0f, 0.0f };
            omSetTra(chr->obj, lbl_1_data_4648.x, lbl_1_data_4648.y, lbl_1_data_4648.z);
            omSetRot(chr->obj, lbl_1_data_4654.x, lbl_1_data_4654.y, lbl_1_data_4654.z);
            Hu3DMotionSet(ww->mdl, ww->mtn[8]);
            Hu3DModelAttrSet(ww->mdl, 0x40000001);
            Hu3DMotionSpeedSet(ww->mdl, 1.0f);
            Hu3DMotionTimeSet(ww->mdl, 0.0f);
            Hu3DModelAttrSet(ww->mdl, 0x40000001);
            Hu3DModelPosSetV(stage->mdl14, &lbl_1_data_469C);
            Hu3DModelRotSetV(stage->mdl14, &lbl_1_data_46A8);
            Hu3DModelAttrReset(stage->mdl14, 1);
            Hu3DModelShadowSet(stage->mdl14);
            lbl_1_bss_7A00 = 640.0f;
            lbl_1_bss_79FC = 480.0f;
            fn_1_10CEC(game, lbl_1_bss_7A00, lbl_1_bss_79FC);
            fn_1_CC3C(cam, &cam->pos, &cam->up, &cam->look);
            fn_1_CC88(cam, &lbl_1_data_4840, &cam->up, &cam->look);
            Hu3DMotionShiftSet(*chr->obj->mdlId, chr->obj->mtnId[7], 0.0f, 10.0f, 0);
            game->timer = 0;
            game->step++;
            break;
        case 1:
            lbl_1_bss_7870.cnt++;
            if (Hu3DMotionEndCheck(*chr->obj->mdlId) != 0) {
                Hu3DMotionShiftSet(*chr->obj->mdlId, chr->obj->mtnId[8], 0.0f, 10.0f, 0);
            }
            if (fn_1_CCEC(cam, 60.0f, &cam->up) != 0) {
                Hu3DModelPosSet(chr->mdl, 0.0f, 80.0f, 0.0f);
                Hu3DModelRotSet(chr->mdl, 20.0f, 0.0f, 0.0f);
                Hu3DMotionTimeSet(chr->mdl, 0.0f);
                Hu3DMotionSpeedSet(chr->mdl, 2.0f);
                Hu3DModelAttrReset(chr->mdl, 1);
                fn_1_5EC(0x65B);
                lbl_1_bss_7870.sub = 0;
                lbl_1_bss_7870.sub = 0;
                game->step++;
            }
            break;
        case 2:
            lbl_1_bss_7870.cnt++;
            if (++lbl_1_bss_7870.sub >= 10) {
                Hu3DMotionShiftSet(ww->mdl, ww->mtn[9], 0.0f, 10.0f, 0);
                PSVECSubtract(&cam->look, &cam->pos, &tmpv);
                PSVECScale(&tmpv, &tmpv, 0.6f);
                PSVECAdd(&cam->pos, &tmpv, &cam->look);
                cam->lookGoal = cam->look;
                ww->pos.x = ww->pos.y = 0.0f;
                lbl_1_bss_7870.cnt = lbl_1_bss_7870.sub = 0;
                fn_1_11198(ww->pos, (Vec){ 0.0f, 0.0f, 0.0f });
                fn_1_11360(ww->pos, (Vec){ 0.0f, 0.0f, 0.0f });
                for (i = 0; i < 10; i++) {
                    lbl_1_bss_7848[i] = 0.01f * lbl_1_data_46CC[i].x;
                }
                game->step++;
            }
            if (lbl_1_bss_7870.sub == 4) {
                Hu3DModelAttrReset(chr->mdlHook, 1);
                omVibrate(0, 15, 6, 6);
                omVibrate(1, 15, 6, 6);
                omVibrate(2, 15, 6, 6);
                omVibrate(3, 15, 6, 6);
            }
            break;
        case 3:
            if (Hu3DMotionEndCheck(chr->mdl) != 0) {
                Hu3DModelAttrSet(chr->mdl, 1);
                game->step++;
            }
            break;
        case 4:
            if (++lbl_1_bss_7870.cnt >= 15) {
                lbl_1_bss_7870.cnt = 0;
                game->step++;
            }
            break;
        case 5:
            ww->rot.y += 10.0f;
            if (ww->rot.y > 0.0f) {
                Hu3DMotionShiftSet(ww->mdl, ww->mtn[1], 0.0f, 10.0f, 0x40000001);
                fn_1_CC3C(cam, &cam->pos, &cam->up, &cam->look);
                fn_1_CC88(cam, &lbl_1_data_484C, &cam->up, &lbl_1_data_4870);
                ww->unk68 = 20.0f;
                ww->unk6C = 0.0f;
                ww->timer = 30;
                ww->rot.y = 0.0f;
                lbl_1_bss_7870.cnt = 0;
                fn_1_5EC(0x2D8);
                game->step++;
            }
            break;
        case 6:
            ww->unk6C += 10.0f;
            if (ww->unk6C > 90.0f) {
                ww->unk6C = 0.0f;
            }
            t = cos(3.141592653589793 * ww->unk6C / 180.0);
            ww->rot.x = ww->unk68 * t;
            ww->ofs.z = (50.0f * t) * cos(3.141592653589793 * ww->rot.y / 180.0);
            if (ww->timer != 0) {
                ww->timer--;
            }
            if (ww->timer == 0) {
                ww->rot.x = ww->ofs.z = 0.0f;
                ww->timer = 0;
                lbl_1_bss_7870.cnt = 0;
                game->step++;
            }
            break;
        case 7:
            lbl_1_bss_7870.cnt++;
            n = lbl_1_bss_7870.cnt - 25;
            if (n < 0) {
                n = 0;
            }
            if (n > 30) {
                n = 30;
            }
            if (lbl_1_bss_7870.flag == 0) {
                if (n == 1) {
                    Hu3DMotionShiftSet(*chr->obj->mdlId, chr->obj->mtnId[11], 0.0f, 10.0f, 0x40000001);
                    Hu3DModelAttrSet(chr->mdlHook, 1);
                }
                if (n != 0) {
                    chr->obj->rot.y -= 15.0f;
                    if (chr->obj->rot.y < 60.0f) {
                        chr->obj->rot.y = 60.0f;
                    }
                }
                if (n == 30) {
                    for (i = 0; i < 4; i++) {
                        Hu3DMotionShiftSet(*game->slot[i].chr.obj->mdlId, *game->slot[i].chr.obj->mtnId, 0.0f, 10.0f, 0x40000001);
                    }
                    lbl_1_bss_7870.flag = 1;
                }
                chr->obj->trans.x = lbl_1_data_4648.x + (n * (lbl_1_data_4660.x - lbl_1_data_4648.x)) / 30.0f;
                chr->obj->trans.z = lbl_1_data_4648.z + (n * (lbl_1_data_4660.z - lbl_1_data_4648.z)) / 30.0f;
            } else {
                chr->obj->rot.y += 10.0f;
                if (chr->obj->rot.y > 240.0f) {
                    chr->obj->rot.y = 240.0f;
                }
            }
            n = lbl_1_bss_7870.cnt;
            if (n > 35) {
                n = 35;
            }
            if (lbl_1_bss_7870.state == 0) {
                if (n >= 5 && (n - 5) % 3 == 0) {
                    fn_1_11198((Vec){ 70.0f + ww->pos.x, ww->pos.y, ww->pos.z }, (Vec){ 0.0f, 0.0f, 0.2f * (n - 5) });
                    fn_1_11360((Vec){ ww->pos.x - 70.0f, ww->pos.y, ww->pos.z }, (Vec){ 0.0f, 0.0f, 0.2f * (n - 5) });
                }
                if (n == 1) {
                    fn_1_C99C(cam, 0, 60, 1.0f, 1.08f, 35.0f);
                }
                if (n == 20) {
                    Hu3DMotionShiftSet(ww->mdl, ww->mtn[2], 0.0f, 10.0f, 0);
                }
                if (n == 35) {
                    omVibrate(0, 30, 6, 6);
                    omVibrate(1, 30, 6, 6);
                    omVibrate(2, 30, 6, 6);
                    omVibrate(3, 30, 6, 6);
                    fn_1_C99C(cam, 0, 60, 25.0f, 0.95f, 90.0f);
                    Hu3DMotionShiftSet(ww->mdl, ww->mtn[7], 0.0f, 10.0f, 0);
                    // the original builds this position and never uses it
                    tmpv = ww->pos;
                    tmpv.y = 100.0f;
                    tmpv.x = 0.0f;
                    tmpv.z = 200.0f;
                    fn_1_5EC(0x648);
                    Hu3DModelPosSet(ww->effMdlA, ww->pos.x, 150.0f + ww->pos.y, 150.0f + ww->pos.z);
                    Hu3DMotionTimeSet(ww->effMdlA, 0.0f);
                    Hu3DModelAttrReset(ww->effMdlA, 1);
                    lbl_1_bss_7870.state = 1;
                }
            } else if (lbl_1_bss_7870.state == 1 && Hu3DMotionEndCheck(ww->mdl) != 0) {
                for (i = 0; i < 4; i++) {
                    Hu3DMotionShiftSet(game->slot[i].wanwan.mdl, game->slot[i].wanwan.mtn[6], 0.0f, 10.0f, 0x40000001);
                }
                lbl_1_bss_7870.state = 2;
            }
            if (lbl_1_bss_7870.state == 0) {
                ww->pos.z = lbl_1_data_4678.z + (lbl_1_data_4684.z - lbl_1_data_4678.z) * (1.0 - cos(3.141592653589793 * (90.0f * (n / 35.0f)) / 180.0));
            } else {
                n = lbl_1_bss_7870.cnt - 35;
                if (n > 30) {
                    n = 30;
                }
                if (n < 25 && n % 3 == 0) {
                    fn_1_11198((Vec){ 70.0f + ww->pos.x, ww->pos.y, ww->pos.z }, (Vec){ 0.0f, 0.0f, 6.0f });
                    fn_1_11360((Vec){ ww->pos.x - 70.0f, ww->pos.y, ww->pos.z }, (Vec){ 0.0f, 0.0f, 6.0f });
                }
                Hu3DModelPosSet(ww->effMdlA, ww->pos.x, 200.0f + ww->pos.y, (150.0f + ww->pos.z) - (5.0f * n));
                if (Hu3DMotionEndCheck(ww->effMdlA) != 0) {
                    Hu3DModelAttrSet(ww->effMdlA, 1);
                }
                ww->pos.z = lbl_1_data_4684.z + (lbl_1_data_4690.z - lbl_1_data_4684.z) * sin(3.141592653589793 * (90.0f * (n / 30.0f)) / 180.0);
            }
            if (lbl_1_bss_7870.cnt >= 35) {
                n = lbl_1_bss_7870.cnt - 35;
                if (n > 30) {
                    n = 30;
                }
                Hu3DData[stage->mdl14].pos.z = 200.0 * sin(3.141592653589793 * (90.0f * (n / 30.0f)) / 180.0);
                if (n > 15) {
                    n = 15;
                }
                if (n == 14) {
                    Hu3DModelShadowDispOff(stage->mdl14);
                }
                Hu3DData[stage->mdl14].pos.y = 1.2f * n + 80.0 * sin(3.141592653589793 * (180.0f * (n / 15.0f)) / 180.0);
                Hu3DData[stage->mdl14].rot.x += 7.5f;
                if (Hu3DData[stage->mdl14].rot.x > 90.0f) {
                    Hu3DData[stage->mdl14].rot.x = 90.0f;
                }
            }
            if (lbl_1_bss_7870.cnt >= 65) {
                n = lbl_1_bss_7870.cnt - 65;
                if (n % 2 != 0) {
                    Hu3DModelAttrSet(stage->mdl14, 1);
                } else {
                    Hu3DModelAttrReset(stage->mdl14, 1);
                }
                if (n >= 30) {
                    Hu3DModelAttrSet(stage->mdl14, 1);
                }
            }
            if (fn_1_CCEC(cam, 90.0f, &cam->up) != 0) {
                for (i = 0; i < 10; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_7870.mdl[i], 0x40000002);
                    Hu3DModelAttrSet(lbl_1_bss_7870.mdl[i], 1);
                    Hu3DModelKill(lbl_1_bss_7870.mdl[i]);
                }
                Hu3DModelAttrReset(*game->slot[0].chr.obj->mdlId, 1);
                Hu3DModelAttrReset(*game->slot[1].chr.obj->mdlId, 1);
                Hu3DModelAttrReset(*game->slot[2].chr.obj->mdlId, 1);
                Hu3DModelAttrReset(*game->slot[3].chr.obj->mdlId, 1);
                game->timer = 0;
                lbl_1_bss_7870.cnt = 0;
                for (i = 1; i < 4; i++) {
                    game->slot[i].wanwan.pos = game->slot[0].wanwan.pos;
                    game->slot[i].wanwan.rot = game->slot[0].wanwan.rot;
                    // unk68/unk6C/unk70 are three consecutive floats (Vec-sized copy)
                    *(Vec *)&game->slot[i].wanwan.unk68 = *(Vec *)&game->slot[0].wanwan.unk68;
                }
                game->step++;
            }
            if (lbl_1_bss_7870.cnt == 45) {
                cam->up = (Vec){ 0.0f, 0.0f, -1.0f };
            }
            break;
        case 8:
            game->timer++;
            if (game->timer >= 45) {
                for (i = 0; i < 20; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_7870.fx[i], 1);
                }
                game->step++;
                game->timer = 45;
            }
            lbl_1_bss_7A00 = 640.0f - (320.0f * game->timer) / 45.0f;
            lbl_1_bss_79FC = 480.0f - (240.0f * game->timer) / 45.0f;
            fn_1_10CEC(game, lbl_1_bss_7A00, lbl_1_bss_79FC);
            break;
        case 9:
            game->mesId = -1;
            game->endFlag = 0;
            game->step++;
            break;
        default:
            game->step = game->timer = 0;
            ret = 1;
            break;
    }
    if (game->step < 8 && ret == 0) {
        maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_7870.mdl[0]);
        for (i = 0; i < 10; i++) {
            time = Hu3DMotionTimeGet(lbl_1_bss_7870.mdl[i]);
            if (time < 1.0f) {
                if (lbl_1_data_46CC[i].x < 0.0f) {
                    lbl_1_data_47BC[i].x = 4.0f * ((rand8() % 6) - 3);
                } else {
                    lbl_1_data_47BC[i].x = 4.0f * ((rand8() % 6) - 4);
                }
                if (lbl_1_data_46CC[i].y < 150.0f) {
                    lbl_1_data_47BC[i].y = 2.0f * ((rand8() % 6) - 3);
                } else {
                    lbl_1_data_47BC[i].y = 2.0f * ((rand8() % 6) - 4);
                }
                PSVECScale(&lbl_1_data_47BC[i], &lbl_1_data_47BC[i], 2.0f / maxTime);
            }
            PSVECAdd(&lbl_1_data_46CC[i], &lbl_1_data_47BC[i], &lbl_1_data_46CC[i]);
            if (game->step >= 3) {
                lbl_1_data_46CC[i].x += lbl_1_bss_7848[i];
                lbl_1_data_46CC[i].z -= 1.0f;
                lbl_1_data_46CC[i].y += 1.0f;
            }
            t = 10.0 * sin(3.141592653589793 * (180.0f + (180.0f * time) / maxTime) / 180.0);
            if (lbl_1_data_46CC[i].y < 20.0f) {
                lbl_1_data_46CC[i].y = 20.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_7870.mdl[i], lbl_1_data_46CC[i].x, t + lbl_1_data_46CC[i].y, lbl_1_data_46CC[i].z);
        }
    }
    if ((game->step == 7 && lbl_1_bss_7870.state >= 2) || game->step >= 8) {
        for (i = 0; i < 4; i++) {
            M504Wanwan *w = &game->slot[i].wanwan;
            Hu3DModelAttrReset(w->mdl, 0x40000001);
            Hu3DModelAttrSet(w->mdl, 0x40000004);
            w->unk6C += 8.0f;
            w->unk68 = 10.0 * sin(3.141592653589793 * w->unk6C / 180.0);
            w->unk70 = 10.0 * cos(3.141592653589793 * w->unk6C / 180.0);
            mtxRot(mtx, 0.0f, 360.0f - w->dir, w->unk70);
            mtxRotCat(mtx, w->unk68, 0.0f, 0.0f);
            fn_1_11548(mtx, &w->rot);
            w->pos.y = 0.0f;
        }
    }
    if (game->step >= 1 && game->step <= 2) {
        ww->rot.y = 100.0 * sin(3.141592653589793 * (360.0f * ((lbl_1_bss_7870.cnt + 36) % 144 / 144.0f)) / 180.0);
        ww->pos.x = 100.0 * sin(3.141592653589793 * (360.0f * ((lbl_1_bss_7870.cnt % 144) / 144.0f)) / 180.0);
        if (lbl_1_bss_7870.cnt % 10 == 0) {
            if (lbl_1_bss_7870.cnt % 144 >= 36 && lbl_1_bss_7870.cnt % 144 < 108) {
                fn_1_11198((Vec){ ww->pos.x - 15.0f, ww->pos.y, ww->pos.z }, (Vec){ 0.0f, 0.0f, 0.0f });
            } else {
                fn_1_11360((Vec){ 15.0f + ww->pos.x, ww->pos.y, ww->pos.z }, (Vec){ 0.0f, 0.0f, 0.0f });
            }
        }
    }
    for (i = 0; i < 4; i++) {
        M504Wanwan *w = &game->slot[i].wanwan;
        Hu3DModelPosSet(w->mdl, w->pos.x, w->pos.y, w->pos.z + w->ofs.z);
        Hu3DModelRotSetV(w->mdl, &w->rot);
    }
    return ret;
}

void fn_1_10CEC(M504Game *game, float x, float y)
{
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, x - 1.0f, 20.0f + (y - 1.0f), 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, x - 1.0f, y - 1.0f);
    Hu3DCameraViewportSet(2, 2.0f + x, 0.0f, 640.0f - x, 20.0f + (y - 1.0f), 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 2.0f + x, 0, 640.0f - x, y - 1.0f);
    Hu3DCameraViewportSet(4, 0.0f, -20.0f + (2.0f + y), x - 1.0f, 20.0f + (480.0f - y), 0.0f, 1.0f);
    Hu3DCameraScissorSet(4, 0, 2.0f + y, x - 1.0f, 480.0f - y);
    Hu3DCameraViewportSet(8, 2.0f + x, -20.0f + (2.0f + y), 640.0f - x, 20.0f + (480.0f - y), 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 2.0f + x, 2.0f + y, 640.0f - x, 480.0f - y);
}

void fn_1_11088(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_7870.active[i] != 0) {
            PSVECAdd(&Hu3DData[lbl_1_bss_7870.fx[i]].pos, &lbl_1_bss_7870.vel[i], &Hu3DData[lbl_1_bss_7870.fx[i]].pos);
            if (Hu3DMotionEndCheck(lbl_1_bss_7870.fx[i]) != 0) {
                lbl_1_bss_7870.active[i] = 0;
                Hu3DModelAttrSet(lbl_1_bss_7870.fx[i], 1);
            }
        }
    }
}

void fn_1_11198(Vec pos, Vec vel)
{
    s32 i;
    s32 r;

    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_7870.active[i] == 0) {
            lbl_1_bss_7870.active[i] = 1;
            lbl_1_bss_7870.vel[i] = vel;
            r = rand8() % 30;
            Hu3DModelAttrReset(lbl_1_bss_7870.fx[i], 1);
            Hu3DModelAttrReset(lbl_1_bss_7870.fx[i], 0x40000002);
            Hu3DModelPosSet(lbl_1_bss_7870.fx[i], 10.0f + pos.x + r, 0.0f, pos.z);
            Hu3DMotionSpeedSet(lbl_1_bss_7870.fx[i], 1.0f);
            Hu3DMotionTimeSet(lbl_1_bss_7870.fx[i], 0.0f);
            return;
        }
    }
}

void fn_1_11360(Vec pos, Vec vel)
{
    s32 i;
    s32 r;

    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_7870.active[i + 10] == 0) {
            lbl_1_bss_7870.active[i + 10] = 1;
            lbl_1_bss_7870.vel[i + 10] = vel;
            r = rand8() % 30;
            Hu3DModelAttrReset(lbl_1_bss_7870.fx[i + 10], 1);
            Hu3DModelAttrReset(lbl_1_bss_7870.fx[i + 10], 0x40000002);
            Hu3DModelPosSet(lbl_1_bss_7870.fx[i + 10], (pos.x - 10.0f) - r, 0.0f, pos.z);
            Hu3DMotionTimeSet(lbl_1_bss_7870.fx[i + 10], 0.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_7870.fx[i + 10], 1.0f);
            return;
        }
    }
}

void fn_1_11548(Mtx m, Vec *out)
{
    float a;
    float c;

    out->x = 180.0 * (atan2(m[1][2], m[2][2]) / 3.141592653589793);
    if (out->x < 0.0f) {
        out->x += 360.0f;
    }
    out->z = 180.0 * (atan2(m[0][1], m[0][0]) / 3.141592653589793);
    if (out->z < 0.0f) {
        out->z += 360.0f;
    }
    a = -m[0][2];
    c = sqrtf(M504_ABSF(1.0 - a * a));
    if (out->x > 90.0f && out->x < 270.0f && out->z > 90.0f && out->z < 270.0f) {
        out->x = fmod(180.0f + out->x, 360.0);
        out->z = fmod(180.0f + out->z, 360.0);
        c = -c;
    }
    out->y = 180.0 * (atan2(a, c) / 3.141592653589793);
    if (out->y < 0.0f) {
        out->y += 360.0f;
    }
}

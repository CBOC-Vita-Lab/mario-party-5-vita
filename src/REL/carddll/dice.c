#include "REL/carddll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/pad.h"

// unit functions
s32 fn_1_325F4(CARDWORK *work);
s32 fn_1_32D70(CARDWORK *work);
static s32 fn_1_33234(s32 arg0);
static s32 fn_1_337C8(CARDWORK *work);
static s32 fn_1_33C94(CARDWORK *work);
s32 fn_1_345B4(CARDWORK *work);
void fn_1_34CC8(CARDWORK *work);
static s32 fn_1_34DA4(CARDWORK *work);
static s32 fn_1_34E24(CARDWORK *work);
static void fn_1_351C4(s32 arg0);
void fn_1_352D0(CARDWORK *work);
void fn_1_358F8(CARDWORK *work);
void fn_1_3678C(CARDWORK *work);
PORT_GLOBAL void fn_1_36828(void);
PORT_GLOBAL s16 fn_1_36A60(void);
PORT_GLOBAL void fn_1_36A70(Vec *arg0);
PORT_GLOBAL void fn_1_36B10(s32 arg0);
PORT_GLOBAL void fn_1_36B78(void);

// externs from other units
extern void fn_1_2FFAC(CARDWORK *work);
extern void fn_1_305B4(CARDWORK *work, u8 arg1);
extern s32 fn_1_393C4(CARDWORK *work);
#ifdef TARGET_PC
extern s32 fn_1_3ED3C(s32, Vec); /* kr_audit */
#define fn_1_3ED3C(a0, a1) (fn_1_3ED3C)(a0, (*(a1)))
#else
extern s32 fn_1_3ED3C(s32 arg0, Vec *arg1);
#endif
extern void fn_1_3F278(s32 arg0, s16 arg1);
extern void fn_1_3F380(s32 arg0, s16 arg1, s32 arg2);
#ifdef TARGET_PC
extern void fn_1_3F3D8(s32, s32, Vec); /* kr_audit */
#define fn_1_3F3D8(a0, a1, a2) (fn_1_3F3D8)(a0, a1, (*(a2)))
#else
extern void fn_1_3F3D8(s32 arg0, s16 arg1, Vec *arg2);
#endif
extern void fn_1_3F594(s32 arg0, s32 arg1, f32 arg2);
extern void fn_1_3F658(s32 arg0, s16 arg1, s32 arg2);
#ifdef TARGET_PC
extern void fn_1_3F6B0(s32, s32, Vec); /* kr_audit */
#define fn_1_3F6B0(a0, a1, a2) (fn_1_3F6B0)(a0, a1, (*(a2)))
#else
extern void fn_1_3F6B0(s32 arg0, s16 arg1, Vec *arg2);
#endif
extern s32 fn_1_3F714(s32 arg0, s32 arg1);
extern void fn_1_4FBC8(CARDWORK *work, s32 arg1);
extern void fn_1_8D04(s32 arg0, s16 arg1, s32 arg2);
extern void fn_1_9C74(Vec *out, s32 x, s32 y, s32 sx, s32 sy);
extern void fn_1_9DA8(Vec *out, CARDWORK *work);

extern s32 lbl_1_bss_20[2];
extern u8 lbl_1_bss_5E;
extern s32 lbl_1_bss_C48[2];
extern s32 lbl_1_bss_12A8[21];
extern u32 lbl_1_data_B0[122];
extern u32 lbl_1_data_2B4[36];
extern f32 lbl_1_data_548[4][2];
extern f32 lbl_1_data_568[4][2];
extern f32 lbl_1_data_588[4][2];

s16 lbl_1_bss_11B8;
s16 lbl_1_bss_11BA[2];
s16 lbl_1_bss_11BE;
s16 lbl_1_bss_11C0[5];
f32 lbl_1_bss_11CC[3];
s32 lbl_1_bss_11D8;
s32 lbl_1_bss_11DC;
s16 lbl_1_bss_11E0;
s16 lbl_1_bss_11E2;
s16 lbl_1_bss_11E4;
s16 lbl_1_bss_11E6;
s16 lbl_1_bss_11E8;
s32 lbl_1_bss_11EC;
s32 lbl_1_bss_11F0;
s16 lbl_1_bss_11F4;
f32 lbl_1_bss_11F8[10];
s32 lbl_1_bss_1220[10];
f32 lbl_1_bss_1248[10];
s32 lbl_1_bss_1270[10];
s32 lbl_1_bss_1298[4];

s32 fn_1_325F4(CARDWORK *work)
{
    Vec sp58;
    Vec dir;
    Vec scr;
    Vec p34;
    Vec p28;
    Vec p1C;
    Vec p10;
    Vec *pa;
    Vec *pb;
    Vec *pc;
    Vec *pd;
    s32 kind;
    s32 done;
    CARDPLAYER *player;

    done = 0;
    player = &work->player[work->g.idx[work->g.curPlayer]];
    kind = (lbl_1_bss_8C4[player->row][player->col] & 0x100)
        ? 0
        : ((lbl_1_bss_8C4[player->row][player->col] & 0x200)
            ? 1
            : ((lbl_1_bss_8C4[player->row][player->col] & 0x400) ? 2 : -1));
    if (kind == -1) {
        return 1;
    }
    switch (lbl_1_bss_1298[0]) {
        case 0:
            if (kind == 2) {
                lbl_1_bss_1220[0] = 0;
                lbl_1_bss_11F8[9] = 600.0f;
                PSVECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &dir);
                dir.y = 0.0f;
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, 100.0f);
                fn_1_9C74(&sp58, player->row, player->col, 1, 1);
                sp58.x += -50.0f;
                sp58.y += lbl_1_bss_11F8[9];
                PSVECAdd(&dir, &sp58, &sp58);
                lbl_1_bss_11F0 = (kind == 0) ? 0x13 : ((kind == 1) ? 0x14 : 0x15);
                p34 = sp58;
                pa = &p34;
                lbl_1_bss_11F4 = fn_1_3ED3C(lbl_1_bss_11F0, pa);
                fn_1_3F594(lbl_1_bss_11F0, 0, 4.0f);
                lbl_1_bss_1298[0] = 1;
            } else {
                fn_1_9C74(&sp58, player->row, player->col, 1, 1);
                sp58.x += -50.0f;
                lbl_1_bss_11EC = (kind == 0) ? 0x16 : ((kind == 1) ? 0x17 : 0x18);
                p28 = sp58;
                pb = &p28;
                fn_1_3ED3C(lbl_1_bss_11EC, pb);
                fn_1_3F594(lbl_1_bss_11EC, 0, 2.0f);
                lbl_1_bss_1298[0] = 2;
                fn_1_8D04(0x441, lbl_1_bss_478[player->row][player->col], 1);
            }
            break;
        case 1:
            if (lbl_1_bss_1220[0] < 0x32) {
                lbl_1_bss_1220[0] += 1;
                lbl_1_bss_11F8[9] = 600.0f - (4.0f * (3.0f * (f32)lbl_1_bss_1220[0]));
            }
            PSVECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &dir);
            dir.y = 0.0f;
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, 100.0f);
            fn_1_9C74(&sp58, player->row, player->col, 1, 1);
            sp58.x += -50.0f;
            sp58.y += lbl_1_bss_11F8[9];
            PSVECAdd(&dir, &sp58, &sp58);
            p1C = sp58;
            pc = &p1C;
            fn_1_3F3D8(lbl_1_bss_11F0, lbl_1_bss_11F4, pc);
            Hu3D3Dto2D(&sp58, 1, &scr);
            if (lbl_1_bss_20[0] == 0) {
                if (scr.y >= 0.0f) {
                    fn_1_8D04(0x3FE, lbl_1_bss_478[player->row][player->col], 1);
                    lbl_1_bss_20[0] = 1;
                }
            }
            if (lbl_1_bss_1220[0] == 0x32) {
                fn_1_9C74(&sp58, player->row, player->col, 1, 1);
                sp58.x += -50.0f;
                lbl_1_bss_11EC = (kind == 0) ? 0x16 : ((kind == 1) ? 0x17 : 0x18);
                p10 = sp58;
                pd = &p10;
                fn_1_3ED3C(lbl_1_bss_11EC, pd);
                fn_1_3F594(lbl_1_bss_11EC, 0, 3.0f);
                lbl_1_bss_1220[0] += 1;
                fn_1_8D04(0x441, lbl_1_bss_478[player->row][player->col], 1);
            }
            if (fn_1_3F714(lbl_1_bss_11F0, 0) != 0) {
                fn_1_3F278(lbl_1_bss_11F0, lbl_1_bss_11F4);
                lbl_1_bss_1298[0] += 1;
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 2:
            if (fn_1_3F714(lbl_1_bss_11EC, 0) != 0) {
                lbl_1_bss_1298[0] = 0;
                done = 1;
            }
            break;
    }
    return done;
}

s32 fn_1_32D70(CARDWORK *work)
{
    s32 sel;
    s32 i;
    s32 done;
    CARDPLAYER *player;

    done = 0;
    player = &work->player[work->g.idx[work->g.curPlayer]];
    {
    Vec vec = { 288.0f, 240.0f, 1500.0f };
    switch (lbl_1_bss_1298[0]) {
        case 0:
            lbl_1_bss_12A8[2] = GwPlayerConf[work->g.idx[work->g.curPlayer]].charNo;
            fn_1_4FBC8(work, 0x36);
            fn_1_36B10(0);
            sel = (player->unk3C != -1) ? frandmod(3) : frandmod(4);
            if (sel == 0) {
                player->flags |= 0x800;
            } else if (sel == 1) {
                player->flags |= 0x1000;
            } else if (sel == 2) {
                player->flags |= 0x2000;
            } else {
                player->flags |= 0x4000;
            }
            lbl_1_bss_1298[0] += 1;
            break;
        case 1:
            sel = (player->flags & 0x800) ? 0 : ((player->flags & 0x1000) ? 2 : ((player->flags & 0x2000) ? 3 : 1));
            if (fn_1_33234(sel) != 0) {
                fn_1_36B10(1);
                if (sel == 0) {
                    fn_1_4FBC8(work, 0x37);
                } else if (sel == 2) {
                    fn_1_4FBC8(work, 0x39);
                } else if (sel == 3) {
                    fn_1_4FBC8(work, 0x3A);
                } else {
                    fn_1_4FBC8(work, 0x38);
                }
                lbl_1_bss_1298[0] = 0xA;
                fn_1_36B10(0);
                lbl_1_bss_1248[8] = 0.0f;
                lbl_1_bss_1248[9] = 0.0f;
            }
            break;
        case 2:
            if (player->flags & 0x800) {
                if (fn_1_337C8(work) != 0) {
                    lbl_1_bss_1298[0] += 1;
                }
            } else if (player->flags & 0x1000) {
                if (fn_1_33C94(work) != 0) {
                    lbl_1_bss_1298[0] += 1;
                }
            } else if (player->flags & 0x2000) {
                if (fn_1_34DA4(work) != 0) {
                    player->flags &= ~0x2000;
                    lbl_1_bss_1298[0] += 1;
                }
            } else if ((player->flags & 0x4000) && fn_1_34E24(work) != 0) {
                player->flags &= ~0x4000;
                lbl_1_bss_1298[0] += 1;
            }
            break;
        case 3:
            lbl_1_bss_1298[0] = 0;
            done = 1;
            work->g.unk188 = 0xC8;
            for (i = 0; i < 4; i++) {
                work->player[i].flags |= 0x8000;
            }
            break;
        case 10:
            lbl_1_bss_1248[8] += 10.0f;
            vec.y = vec.y - lbl_1_bss_1248[8];
            fn_1_36A70(&vec);
            lbl_1_bss_1248[9] += 15.0f;
            Hu3DModelRotSet(fn_1_36A60(), 0.0f, lbl_1_bss_1248[9], 0.0f);
            if (lbl_1_bss_1248[8] >= 400.0f) {
                fn_1_36B78();
                lbl_1_bss_1298[0] = 2;
            }
            break;
    }
    }
    return done;
}

static s32 fn_1_33234(s32 arg0)
{
    s32 done;

    done = 0;
    switch (lbl_1_bss_1298[1]) {
        case 0:
            lbl_1_bss_11E8 = espEntry(lbl_1_data_2B4[arg0 + 0x15], 0, 0);
            espDrawNoSet(lbl_1_bss_11E8, 0);
            espPosSet(lbl_1_bss_11E8, 210.0f, 100.0f);
            lbl_1_bss_1248[0] = 5.0f;
            espScaleSet(lbl_1_bss_11E8, 1.0f + lbl_1_bss_1248[0], 1.0f + lbl_1_bss_1248[0]);
            lbl_1_bss_1248[1] = 0.0f;
            espTPLvlSet(lbl_1_bss_11E8, lbl_1_bss_1248[1]);
            lbl_1_bss_1298[1] += 1;
            break;
        case 1:
            lbl_1_bss_1248[0] -= 0.1f;
            if (lbl_1_bss_1248[0] < 0.0f) {
                lbl_1_bss_1248[0] = 0.0f;
            }
            if (lbl_1_bss_20[0] == 0 && lbl_1_bss_1248[0] == 0.0f) {
                HuAudFXPlay(0x42B);
                lbl_1_bss_20[0] = 1;
            }
            espScaleSet(lbl_1_bss_11E8, 1.0f + lbl_1_bss_1248[0], 1.0f + lbl_1_bss_1248[0]);
            lbl_1_bss_1248[1] += 0.015f;
            if (lbl_1_bss_1248[1] > 1.0f) {
                lbl_1_bss_1248[1] = 1.0f;
            }
            espTPLvlSet(lbl_1_bss_11E8, lbl_1_bss_1248[1]);
            if (lbl_1_bss_1248[0] == 0.0f && lbl_1_bss_1248[1] == 1.0f) {
                lbl_1_bss_1270[0] = 0x1E;
                lbl_1_bss_1298[1] += 1;
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 2:
            lbl_1_bss_1270[0] -= 1;
            if (lbl_1_bss_1270[0] == 0) {
                lbl_1_bss_1248[0] = 1.0f;
                lbl_1_bss_1248[1] = 0.0f;
                lbl_1_bss_1248[2] = 1.0f;
                lbl_1_bss_1298[1] += 1;
            }
            break;
        case 3:
            lbl_1_bss_1248[0] = lbl_1_bss_1248[0] - 0.02;
            if (lbl_1_bss_1248[0] < 0.0f) {
                lbl_1_bss_1248[0] = 0.0f;
            }
            espScaleSet(lbl_1_bss_11E8, lbl_1_bss_1248[0], lbl_1_bss_1248[0]);
            lbl_1_bss_1248[1] += 10.0f;
            if (lbl_1_bss_1248[1] > 350.0f) {
                lbl_1_bss_1248[1] = 0.0f;
            }
            espZRotSet(lbl_1_bss_11E8, lbl_1_bss_1248[1]);
            lbl_1_bss_1248[2] -= 0.02;
            if (lbl_1_bss_1248[2] < 0.0f) {
                lbl_1_bss_1248[2] = 0.0f;
                espKill(lbl_1_bss_11E8);
                lbl_1_bss_1298[1] = 0;
                done = 1;
            }
            if (done == 0) {
                espTPLvlSet(lbl_1_bss_11E8, lbl_1_bss_1248[2]);
            }
            break;
    }
    return done;
}

static s32 fn_1_337C8(CARDWORK *work)
{
    Vec target;
    Vec dir;
    CARDPLAYER *player;
    s32 done;

    done = 0;
    player = &work->player[work->g.idx[work->g.curPlayer]];
    fn_1_9DA8(&target, work);
    switch (lbl_1_bss_1298[1]) {
        case 0:
            lbl_1_bss_11E2 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[57], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_11E2, 1);
            Hu3DModelPosSet(lbl_1_bss_11E2, -50.0f + target.x, 300.0f + target.y, target.z);
            Hu3DModelRotSet(lbl_1_bss_11E2, 0.0f, 45.0f, 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_11E2, 0.4f, 0.4f, 0.4f);
            Hu3DModelAttrSet(lbl_1_bss_11E2, 1);
            Hu3DMotionSpeedSet(lbl_1_bss_11E2, 0.0f);
            lbl_1_bss_1270[0] = 0;
            target.x += -50.0f;
            target.y += 300.0f;
            {
            s32 effect;
            Vec *pa;
            Vec *pb;
            Vec c = { 1.2f, 1.2f, 1.2f };
            Vec p18;
            Vec p0C;
            PSVECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, 100.0f);
            PSVECAdd(&dir, &target, &target);
            p18 = target;
            pa = &p18;
            effect = (s16)fn_1_3ED3C(1, pa);
            p0C = c;
            pb = &p0C;
            fn_1_3F6B0(1, effect, pb);
            }
            lbl_1_bss_1298[1] += 1;
            break;
        case 1:
            lbl_1_bss_1270[0] += 1;
            if (lbl_1_bss_1270[0] == 0xC) {
                Hu3DModelAttrReset(lbl_1_bss_11E2, 1);
            }
            if (lbl_1_bss_1270[0] == 0x3C) {
                lbl_1_bss_1270[0] = 0;
                lbl_1_bss_1248[0] = 0.4f;
                lbl_1_bss_1298[1] += 1;
                fn_1_8D04(0x31A, lbl_1_bss_11E2, 1);
            }
            break;
        case 2:
            lbl_1_bss_1270[0] += 0xA;
            lbl_1_bss_1248[0] -= 0.02f;
            if (lbl_1_bss_1248[0] < 0.0f) {
                lbl_1_bss_1248[0] = 0.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_11E2, -50.0f + target.x, (300.0f + target.y) - (f32)lbl_1_bss_1270[0], target.z);
            Hu3DModelScaleSet(lbl_1_bss_11E2, lbl_1_bss_1248[0], lbl_1_bss_1248[0], lbl_1_bss_1248[0]);
            if (lbl_1_bss_1270[0] == 0x12C) {
                Hu3DModelKill(lbl_1_bss_11E2);
                lbl_1_bss_1298[1] = 0;
                done = 1;
            }
            break;
    }
    return done;
}

static s32 fn_1_33C94(CARDWORK *work)
{
    Vec pos;
    s32 i;
    s32 x;
    s32 y;
    s32 done;
    s16 var;
    s32 v5e;
    s16 var4;
    s32 sx;
    s32 sy;

    done = 0;
    switch (lbl_1_bss_1298[1]) {
        case 0:
            fn_1_351C4(work->g.idx[work->g.curPlayer]);
            if (fn_1_393C4(work) != 0) {
                work->g.unk1BC = work->g.unk184;
                work->g.unk184 = 0;
                lbl_1_bss_C48[0] = 0;
                lbl_1_bss_C48[1] = 0;
                lbl_1_bss_1298[1] += 1;
            }
            break;
        case 1:
            lbl_1_bss_11E6 = espEntry(lbl_1_data_2B4[25], 0, 0);
            espDrawNoSet(lbl_1_bss_11E6, 0);
            espPriSet(lbl_1_bss_11E6, 0xF0);
            lbl_1_bss_1270[0] = 0xC8;
            espPosSet(lbl_1_bss_11E6, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            lbl_1_bss_11E4 = espEntry(lbl_1_data_2B4[26], 0, 0);
            espDrawNoSet(lbl_1_bss_11E4, 0);
            espPriSet(lbl_1_bss_11E4, 0xE0);
            espBankSet(lbl_1_bss_11E4, work->g.unk1BC - 1);
            lbl_1_bss_11E0 = espEntry(lbl_1_data_2B4[35], 0, 0);
            espDrawNoSet(lbl_1_bss_11E0, 0);
            espPriSet(lbl_1_bss_11E0, 0xF0);
            espPosSet(lbl_1_bss_11E0, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            espPosSet(lbl_1_bss_11E4, 102.0f, 79.0f);
            lbl_1_bss_1248[0] = 0.0f;
            espScaleSet(lbl_1_bss_11E4, lbl_1_bss_1248[0], 1.0f);
            for (i = 0; i < 4; i++) {
                if (i != work->g.idx[work->g.curPlayer]) {
                    work->player[i].unk58 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[118], 0x10000000, HEAP_MODEL));
                    Hu3DModelCameraSet(work->player[i].unk58, 1);
                    Hu3DModelLayerSet(work->player[i].unk58, 2);
                    x = work->player[i].row;
                    y = work->player[i].col;
                    sx = work->player[i].subRow;
                    sy = work->player[i].subCol;
                    if (work->player[i].unk0 == 1) {
                        x -= 1;
                    } else if (work->player[i].unk0 == 2) {
                        x += 1;
                    } else if (work->player[i].unk0 == 3) {
                        y -= 1;
                    } else if (work->player[i].unk0 == 4) {
                        y += 1;
                    }
                    fn_1_9C74(&pos, x, y, sx, sy);
                    Hu3DModelPosSet(work->player[i].unk58, -50.0f + pos.x, pos.y, pos.z);
                    Hu3DModelScaleSet(work->player[i].unk58, 1.0f, 0.0f, 1.0f);
                }
            }
            lbl_1_bss_5E = 0;
            lbl_1_bss_1248[1] = 0.0f;
            lbl_1_bss_1298[1] += 1;
            HuAudFXPlay(0x432);
            break;
        case 2:
            lbl_1_bss_1270[0] -= 5;
            if (lbl_1_bss_1270[0] < 0) {
                lbl_1_bss_1270[0] = 0;
            }
            if (work->g.unk1BC != 1) {
                var = lbl_1_bss_11E6;
            } else {
                var = lbl_1_bss_11E0;
            }
            espPosSet(var, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            lbl_1_bss_1248[1] += 0.06666667f;
            if (lbl_1_bss_1248[1] > 1.0f) {
                lbl_1_bss_1248[1] = 1.0f;
            }
            for (i = 0; i < 4; i++) {
                if (i != work->g.idx[work->g.curPlayer] && (work->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(work->player[i].unk58, 1.0f, lbl_1_bss_1248[1], 1.0f);
                }
            }
            if (lbl_1_bss_1270[0] == 0) {
                if (lbl_1_bss_1248[0] == 0.0f) {
                    HuAudFXPlay(0x433);
                }
                lbl_1_bss_1248[0] += 0.05f;
                if (lbl_1_bss_1248[0] > 1.0f) {
                    lbl_1_bss_1248[0] = 1.0f;
                    lbl_1_bss_1270[0] = 0x3C;
                    lbl_1_bss_1298[1] += 1;
                }
                espScaleSet(lbl_1_bss_11E4, lbl_1_bss_1248[0], 1.0f);
            }
            if (lbl_1_bss_5E <= 0x8C) {
                v5e = lbl_1_bss_5E + 0xA;
            } else {
                v5e = 0x96;
            }
            lbl_1_bss_5E = v5e;
            fn_1_305B4(work, lbl_1_bss_5E);
            break;
        case 3:
            lbl_1_bss_1270[0] -= 1;
            if (lbl_1_bss_1270[0] == 0) {
                lbl_1_bss_1270[0] = 0;
                lbl_1_bss_1298[1] += 1;
            }
            break;
        case 4:
            lbl_1_bss_1270[0] += 5;
            if (lbl_1_bss_1270[0] > 0xC8) {
                lbl_1_bss_1270[0] = 0xC8;
                lbl_1_bss_1298[1] = 0;
                done = 1;
            }
            if (work->g.unk1BC != 1) {
                var4 = lbl_1_bss_11E6;
            } else {
                var4 = lbl_1_bss_11E0;
            }
            espPosSet(var4, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            espPosSet(lbl_1_bss_11E4, 102.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            break;
    }
    return done;
}

s32 fn_1_345B4(CARDWORK *work)
{
    s32 i;
    s32 done;
    CARDPLAYER *player;
    s16 var1;
    s16 var2;
    s16 var3;
    s32 v5e;

    done = 0;
    player = &work->player[work->g.idx[work->g.curPlayer]];
    switch (lbl_1_bss_1298[1]) {
        case 0:
            work->g.unk1BC -= 1;
            if (work->g.unk1BC > 0) {
                lbl_1_bss_1270[0] = 0xC8;
                if (work->g.unk1BC != 1) {
                    var1 = lbl_1_bss_11E6;
                } else {
                    var1 = lbl_1_bss_11E0;
                }
                espPosSet(var1, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
                espPosSet(lbl_1_bss_11E4, 102.0f, 79.0f);
                espBankSet(lbl_1_bss_11E4, work->g.unk1BC - 1);
                lbl_1_bss_1248[0] = 0.0f;
                espScaleSet(lbl_1_bss_11E4, lbl_1_bss_1248[0], 1.0f);
                lbl_1_bss_1298[1] += 1;
            } else {
                lbl_1_bss_5E = 0x96;
                lbl_1_bss_1248[0] = 1.0f;
                lbl_1_bss_1298[1] = 4;
                HuAudFXPlay(0x434);
            }
            break;
        case 1:
            lbl_1_bss_1270[0] -= 5;
            if (lbl_1_bss_1270[0] < 0) {
                lbl_1_bss_1270[0] = 0;
            }
            if (work->g.unk1BC != 1) {
                var2 = lbl_1_bss_11E6;
            } else {
                var2 = lbl_1_bss_11E0;
            }
            espPosSet(var2, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            if (lbl_1_bss_1270[0] == 0) {
                if (lbl_1_bss_1248[0] == 0.0f) {
                    HuAudFXPlay(0x433);
                }
                lbl_1_bss_1248[0] += 0.05f;
                if (lbl_1_bss_1248[0] > 1.0f) {
                    lbl_1_bss_1248[0] = 1.0f;
                    lbl_1_bss_1270[0] = 0x3C;
                    lbl_1_bss_1298[1] += 1;
                }
                espScaleSet(lbl_1_bss_11E4, lbl_1_bss_1248[0], 1.0f);
            }
            break;
        case 2:
            lbl_1_bss_1270[0] -= 1;
            if (lbl_1_bss_1270[0] == 0) {
                lbl_1_bss_1270[0] = 0;
                lbl_1_bss_1298[1] += 1;
            }
            break;
        case 3:
            lbl_1_bss_1270[0] += 5;
            if (lbl_1_bss_1270[0] > 0xC8) {
                lbl_1_bss_1270[0] = 0xC8;
                lbl_1_bss_1298[1] = 0;
                done = -1;
            }
            if (work->g.unk1BC != 1) {
                var3 = lbl_1_bss_11E6;
            } else {
                var3 = lbl_1_bss_11E0;
            }
            espPosSet(var3, 210.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            espPosSet(lbl_1_bss_11E4, 102.0f, 79.0f - (f32)lbl_1_bss_1270[0]);
            break;
        case 4:
            if (lbl_1_bss_5E >= 0xA) {
                v5e = lbl_1_bss_5E - 0xA;
            } else {
                v5e = 0;
            }
            lbl_1_bss_5E = v5e;
            fn_1_305B4(work, lbl_1_bss_5E);
            lbl_1_bss_1248[0] -= 0.06666667f;
            if (lbl_1_bss_1248[0] < 0.0f) {
                lbl_1_bss_1248[0] = 0.0f;
            }
            for (i = 0; i < 4; i++) {
                if (i != work->g.idx[work->g.curPlayer] && (work->player[i].flags & 0x200) == 0) {
                    Hu3DModelScaleSet(work->player[i].unk58, 1.0f, lbl_1_bss_1248[0], 1.0f);
                }
            }
            if (lbl_1_bss_5E == 0) {
                player->flags &= ~0x1000;
                espKill(lbl_1_bss_11E6);
                espKill(lbl_1_bss_11E4);
                espKill(lbl_1_bss_11E0);
                for (i = 0; i < 4; i++) {
                    if (i != work->g.idx[work->g.curPlayer]) {
                        Hu3DModelKill(work->player[i].unk58);
                        work->player[i].unk58 = -1;
                    }
                }
                lbl_1_bss_1298[1] = 0;
                done = 1;
            }
            break;
    }
    return done;
}

void fn_1_34CC8(CARDWORK *work)
{
    s32 i;
    CARDPLAYER *player;

    player = &work->player[work->g.idx[work->g.curPlayer]];
    if (player->flags & 0x1000) {
        espKill(lbl_1_bss_11E6);
        espKill(lbl_1_bss_11E4);
        espKill(lbl_1_bss_11E0);
        for (i = 0; i < 4; i++) {
            if (i != work->g.idx[work->g.curPlayer]) {
                Hu3DModelKill(work->player[i].unk58);
                work->player[i].unk58 = -1;
            }
        }
    }
}

static s32 fn_1_34DA4(CARDWORK *work)
{
    s32 done;

    done = 0;
    fn_1_351C4(work->g.idx[work->g.curPlayer]);
    if (fn_1_393C4(work) != 0) {
        lbl_1_bss_C48[0] = 0;
        lbl_1_bss_C48[1] = 0;
        done = 1;
    }
    return done;
}

static s32 fn_1_34E24(CARDWORK *work)
{
    CARDPLAYER *player;
    s32 done;
    s32 n;
    s32 effect;
    Vec *pa;
    Vec *pb;
    s32 r;

    done = 0;
    player = &work->player[work->g.idx[work->g.curPlayer]];
    {
    Vec p38;
    Vec p2C;
    Vec c = { 0.35f, 0.35f, 0.35f };
    Vec p14;
    Vec p8;
    n = 0;
    if (player->unk34 != -1) {
        n += 1;
        if (player->unk38 != -1) {
            n += 1;
            if (player->unk3C != -1) {
                n += 1;
            }
        }
    }
    Hu3DCamera[1] = Hu3DCamera[0];
    Hu3DZClearLayerSet(0xF);
    switch (lbl_1_bss_1298[1]) {
        case 0:
            if (n == 0) {
                p38.x = lbl_1_data_548[work->g.curPlayer][0];
                p38.y = lbl_1_data_548[work->g.curPlayer][1];
            } else if (n == 1) {
                p38.x = lbl_1_data_568[work->g.curPlayer][0];
                p38.y = lbl_1_data_568[work->g.curPlayer][1];
            } else {
                p38.x = lbl_1_data_588[work->g.curPlayer][0];
                p38.y = lbl_1_data_588[work->g.curPlayer][1];
            }
            p38.z = 1000.0f;
            Hu3D2Dto3D(&p38, 1, &p2C);
            p2C.x -= 3.0f;
            p14 = p2C;
            pa = &p14;
            effect = (s16)fn_1_3ED3C(1, pa);
            p8 = c;
            pb = &p8;
            fn_1_3F6B0(1, effect, pb);
            fn_1_3F658(1, effect, 7);
            fn_1_3F380(1, effect, 2);
            lbl_1_bss_1270[0] = 0;
            lbl_1_bss_1298[1] += 1;
            break;
        case 1:
            lbl_1_bss_1270[0] += 1;
            if (lbl_1_bss_1270[0] == 0xC) {
                r = frandmod(100);
                player->slot[n] = (r < 0x32) ? 0 : ((r < 0x50) ? 1 : 2);
                fn_1_2FFAC(work);
                lbl_1_bss_1270[0] = 0;
                lbl_1_bss_1298[1] += 1;
            }
            break;
        case 2:
            lbl_1_bss_1270[0] += 1;
            if (lbl_1_bss_1270[0] == 0x28) {
                lbl_1_bss_1298[1] = 0;
                if (n == 3) {
                    done = 1;
                }
            }
            break;
    }
    Hu3DLayerHookSet(0xF, NULL);
    return done;
    }
}

static void fn_1_351C4(s32 arg0)
{
    if (GwPlayerConf[arg0].type != 0) {
        HuPadBtnDown[arg0] = 0;
        HuPadDStkRep[arg0] = 0;
        lbl_1_bss_C48[0] += 1;
        lbl_1_bss_C48[0] %= 0x15E;
        if ((u32)lbl_1_bss_C48[0] > frandmod(0x12C) + 0x1F) {
            HuPadBtnDown[arg0] = 0x100;
            lbl_1_bss_C48[0] = 0;
        }
    }
}

// NONMATCHING: original keeps idx on the stack; register order differs
void fn_1_352D0(CARDWORK *work)
{
    s32 y;
    s32 x;
    s32 adj;
    s32 count;
    s32 list[30];
    s32 v[3];
    Vec pos;

    count = 0;
    adj = 0;
    if (work->g.unk1D0 <= 2) {
        v[0] = 0;
        for (x = 0; x < work->g.boardEnd; x++) {
            for (y = 0; y < work->g.boardEnd; y++) {
                if ((lbl_1_bss_8C4[x][y] & 0x10) == 0 && (lbl_1_bss_8C4[x][y] & 0xF00) == 0
                    && (work->player[0].unk8 != x || work->player[0].unkC != y)
                    && (work->player[1].unk8 != x || work->player[1].unkC != y)
                    && (work->player[2].unk8 != x || work->player[2].unkC != y)
                    && (work->player[3].unk8 != x || work->player[3].unkC != y)) {
                    adj = 0;
                    if (x == 0) {
                        if (lbl_1_bss_8C4[x + 1][y] & 0x400) {
                            adj = 1;
                        }
                    } else if (lbl_1_bss_8C4[x - 1][y] & 0x400) {
                        adj = 1;
                    }
                    if (x == work->g.boardEnd - 1) {
                        if (lbl_1_bss_8C4[x - 1][y] & 0x400) {
                            adj = 1;
                        }
                    } else if (lbl_1_bss_8C4[x + 1][y] & 0x400) {
                        adj = 1;
                    }
                    if (y == 0) {
                        if (lbl_1_bss_8C4[x][y + 1] & 0x400) {
                            adj = 1;
                        }
                    } else if (lbl_1_bss_8C4[x][y - 1] & 0x400) {
                        adj = 1;
                    }
                    if (y == work->g.boardEnd - 1) {
                        if (lbl_1_bss_8C4[x][y - 1] & 0x400) {
                            adj = 1;
                        }
                    } else if (lbl_1_bss_8C4[x][y + 1] & 0x400) {
                        adj = 1;
                    }
                    if (adj != 0 && count < 0x1E) {
                        list[count] = v[0];
                        count += 1;
                    }
                    v[0] += 1;
                }
            }
        }
        if (v[0] != 0) {
            v[1] = frandmod(v[0]);
            if (count > 0 && frandmod(2) != 0) {
                v[1] = list[frandmod(count)];
            }
            v[2] = 0;
            for (x = 0; x < work->g.boardEnd; x++) {
                for (y = 0; y < work->g.boardEnd; y++) {
                    if ((lbl_1_bss_8C4[x][y] & 0x10) == 0 && (lbl_1_bss_8C4[x][y] & 0xF00) == 0
                        && (work->player[0].unk8 != x || work->player[0].unkC != y)
                        && (work->player[1].unk8 != x || work->player[1].unkC != y)
                        && (work->player[2].unk8 != x || work->player[2].unkC != y)
                        && (work->player[3].unk8 != x || work->player[3].unkC != y)) {
                        if (v[1] == v[2]) {
                            lbl_1_bss_8C4[x][y] |= 0x800;
                            Hu3DModelShadowMapObjReset(lbl_1_bss_478[x][y]);
                            Hu3DModelKill(lbl_1_bss_478[x][y]);
                            lbl_1_bss_478[x][y] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[31], 0x10000000, HEAP_MODEL));
                            Hu3DModelCameraSet(lbl_1_bss_478[x][y], 1);
                            fn_1_9C74(&pos, x, y, 1, 1);
                            Hu3DModelPosSet(lbl_1_bss_478[x][y], -50.0f + pos.x, pos.y, pos.z);
                            Hu3DModelRotSet(lbl_1_bss_478[x][y], 0.0f, 0.0f, 180.0f);
                            Hu3DModelLayerSet(lbl_1_bss_478[x][y], 2);
                            Hu3DModelShadowMapSet(lbl_1_bss_478[x][y]);
                            work->g.unk1D4 = 1;
                            y = work->g.boardEnd;
                            x = y;
                        } else {
                            v[2] += 1;
                        }
                    }
                }
            }
            return;
        }
        work->g.unk1D4 = -1;
    }
}

void fn_1_358F8(CARDWORK *work)
{
    f32 x;
    f32 y;
    Vec vec = { 485.0f, 405.0f, 1000.0f };

    switch (lbl_1_bss_11DC) {
        case 0:
            if (work->g.unk188 == 0xCA || work->g.unk188 == 0xCC || work->g.unk188 == 0xCD) {
                lbl_1_bss_11D8 = work->g.unk188;
                lbl_1_bss_11DC += 1;
            }
            break;
        case 1:
            lbl_1_bss_11C0[0] = espEntry(lbl_1_data_2B4[34], 0, 0);
            espDrawNoSet(lbl_1_bss_11C0[0], 0x40);
            lbl_1_bss_11CC[0] = 128.0f;
            x = 480.0f;
            y = 360.4f;
            espPosSet(lbl_1_bss_11C0[0], x, y + lbl_1_bss_11CC[0]);
            lbl_1_bss_11CC[1] = 0.0f;
            espTPLvlSet(lbl_1_bss_11C0[0], lbl_1_bss_11CC[1]);
            espPriSet(lbl_1_bss_11C0[0], 0x1F0);
            lbl_1_bss_11C0[1] = espEntry(lbl_1_data_2B4[7], 0, 0);
            espDrawNoSet(lbl_1_bss_11C0[1], 0x40);
            espPriSet(lbl_1_bss_11C0[1], 0x1E0);
            if (work->g.boardEnd == 0xA) {
                espBankSet(lbl_1_bss_11C0[1], work->g.unk1D0 / 10 + 3);
                x = 484.0f;
                y = 336.0f;
                if (work->g.unk1D0 / 10 == 0) {
                    espDispOff(lbl_1_bss_11C0[1]);
                }
            } else {
                espBankSet(lbl_1_bss_11C0[1], work->g.unk1D0 + 3);
                x = 492.0f;
                y = 336.0f;
            }
            espPosSet(lbl_1_bss_11C0[1], x, y + lbl_1_bss_11CC[0]);
            espTPLvlSet(lbl_1_bss_11C0[1], lbl_1_bss_11CC[1]);
            lbl_1_bss_11C0[2] = espEntry(lbl_1_data_2B4[7], 0, 0);
            espDrawNoSet(lbl_1_bss_11C0[2], 0x40);
            espPriSet(lbl_1_bss_11C0[2], 0x1E0);
            if (work->g.boardEnd == 0xA) {
                espBankSet(lbl_1_bss_11C0[2], work->g.unk1D0 % 10 + 3);
                if (work->g.unk1D0 / 10 == 0) {
                    x = 492.0f;
                    y = 336.0f;
                } else {
                    x = 500.0f;
                    y = 336.0f;
                }
            } else {
                espBankSet(lbl_1_bss_11C0[2], work->g.boardEnd + 3);
                x = 516.0f;
                y = 362.0f;
            }
            espPosSet(lbl_1_bss_11C0[2], x, y + lbl_1_bss_11CC[0]);
            espTPLvlSet(lbl_1_bss_11C0[2], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                lbl_1_bss_11C0[3] = espEntry(lbl_1_data_2B4[7], 0, 0);
                espDrawNoSet(lbl_1_bss_11C0[3], 0x40);
                espBankSet(lbl_1_bss_11C0[3], 4);
                espPriSet(lbl_1_bss_11C0[3], 0x1E0);
                x = 512.0f;
                y = 362.0f;
                espPosSet(lbl_1_bss_11C0[3], x, y + lbl_1_bss_11CC[0]);
                espTPLvlSet(lbl_1_bss_11C0[3], lbl_1_bss_11CC[1]);
                lbl_1_bss_11C0[4] = espEntry(lbl_1_data_2B4[7], 0, 0);
                espDrawNoSet(lbl_1_bss_11C0[4], 0x40);
                espBankSet(lbl_1_bss_11C0[4], 3);
                espPriSet(lbl_1_bss_11C0[4], 0x1E0);
                x = 528.0f;
                y = 362.0f;
                espPosSet(lbl_1_bss_11C0[4], x, y + lbl_1_bss_11CC[0]);
                espTPLvlSet(lbl_1_bss_11C0[4], lbl_1_bss_11CC[1]);
            }
            fn_1_36828();
            lbl_1_bss_11CC[2] = 128.0f;
            vec.y += lbl_1_bss_11CC[2];
            fn_1_36A70(&vec);
            Hu3DModelScaleSet(fn_1_36A60(), 0.45f, 0.45f, 0.45f);
            Hu3DModelRotSet(fn_1_36A60(), 0.0f, -10.0f, 0.0f);
            lbl_1_bss_11DC += 1;
            return;
        case 2:
            lbl_1_bss_11CC[0] -= 8.0f;
            if (lbl_1_bss_11CC[0] < 0.0f) {
                lbl_1_bss_11CC[0] = 0.0f;
            }
            x = 480.0f;
            y = 360.4f;
            espPosSet(lbl_1_bss_11C0[0], x, y + lbl_1_bss_11CC[0]);
            lbl_1_bss_11CC[1] += 0.0625f;
            if (lbl_1_bss_11CC[1] > 1.0f) {
                lbl_1_bss_11CC[1] = 1.0f;
            }
            espTPLvlSet(lbl_1_bss_11C0[0], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                x = 484.0f;
                y = 336.0f;
            } else {
                x = 492.0f;
                y = 336.0f;
            }
            espPosSet(lbl_1_bss_11C0[1], x, y + lbl_1_bss_11CC[0]);
            espTPLvlSet(lbl_1_bss_11C0[1], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                if (work->g.unk1D0 / 10 == 0) {
                    x = 492.0f;
                    y = 336.0f;
                } else {
                    x = 500.0f;
                    y = 336.0f;
                }
            } else {
                x = 516.0f;
                y = 362.0f;
            }
            espPosSet(lbl_1_bss_11C0[2], x, y + lbl_1_bss_11CC[0]);
            espTPLvlSet(lbl_1_bss_11C0[2], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                x = 512.0f;
                y = 362.0f;
                espPosSet(lbl_1_bss_11C0[3], x, y + lbl_1_bss_11CC[0]);
                espTPLvlSet(lbl_1_bss_11C0[3], lbl_1_bss_11CC[1]);
                x = 528.0f;
                y = 362.0f;
                espPosSet(lbl_1_bss_11C0[4], x, y + lbl_1_bss_11CC[0]);
                espTPLvlSet(lbl_1_bss_11C0[4], lbl_1_bss_11CC[1]);
            }
            lbl_1_bss_11CC[2] -= 8.0f;
            vec.y += lbl_1_bss_11CC[2];
            fn_1_36A70(&vec);
            if (lbl_1_bss_11CC[0] == 0.0f && lbl_1_bss_11CC[1] == 1.0f) {
                lbl_1_bss_11DC += 1;
                return;
            }
            break;
        case 3:
            if (work->g.unk188 != lbl_1_bss_11D8) {
                lbl_1_bss_11DC += 1;
                return;
            }
            break;
        case 4:
            lbl_1_bss_11CC[0] += 8.0f;
            if (lbl_1_bss_11CC[0] > 128.0f) {
                lbl_1_bss_11CC[0] = 128.0f;
            }
            espPosSet(lbl_1_bss_11C0[0], 480.0f, 360.0f + lbl_1_bss_11CC[0]);
            lbl_1_bss_11CC[1] -= 0.0625f;
            if (lbl_1_bss_11CC[1] < 0.0f) {
                lbl_1_bss_11CC[1] = 0.0f;
            }
            espTPLvlSet(lbl_1_bss_11C0[0], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                x = 484.0f;
                y = 336.0f;
            } else {
                x = 492.0f;
                y = 336.0f;
            }
            espPosSet(lbl_1_bss_11C0[1], x, y + lbl_1_bss_11CC[0]);
            espTPLvlSet(lbl_1_bss_11C0[1], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                if (work->g.unk1D0 / 10 == 0) {
                    x = 492.0f;
                    y = 336.0f;
                } else {
                    x = 500.0f;
                    y = 336.0f;
                }
            } else {
                x = 516.0f;
                y = 362.0f;
            }
            espPosSet(lbl_1_bss_11C0[2], x, y + lbl_1_bss_11CC[0]);
            espTPLvlSet(lbl_1_bss_11C0[2], lbl_1_bss_11CC[1]);
            if (work->g.boardEnd == 0xA) {
                x = 512.0f;
                y = 362.0f;
                espPosSet(lbl_1_bss_11C0[3], x, y + lbl_1_bss_11CC[0]);
                espTPLvlSet(lbl_1_bss_11C0[3], lbl_1_bss_11CC[1]);
                x = 528.0f;
                y = 362.0f;
                espPosSet(lbl_1_bss_11C0[4], x, y + lbl_1_bss_11CC[0]);
                espTPLvlSet(lbl_1_bss_11C0[4], lbl_1_bss_11CC[1]);
            }
            lbl_1_bss_11CC[2] += 8.0f;
            vec.y += lbl_1_bss_11CC[2];
            fn_1_36A70(&vec);
            if (lbl_1_bss_11CC[0] == 128.0f && lbl_1_bss_11CC[1] == 0.0f) {
                espKill(lbl_1_bss_11C0[0]);
                espKill(lbl_1_bss_11C0[1]);
                espKill(lbl_1_bss_11C0[2]);
                if (work->g.boardEnd == 0xA) {
                    espKill(lbl_1_bss_11C0[3]);
                    espKill(lbl_1_bss_11C0[4]);
                }
                fn_1_36B78();
                lbl_1_bss_11DC = 0;
            }
            break;
    }
}

void fn_1_3678C(CARDWORK *work)
{
    if (lbl_1_bss_11DC == 3) {
        espKill(lbl_1_bss_11C0[0]);
        espKill(lbl_1_bss_11C0[1]);
        espKill(lbl_1_bss_11C0[2]);
        if (work->g.boardEnd == 0xA) {
            espKill(lbl_1_bss_11C0[3]);
            espKill(lbl_1_bss_11C0[4]);
        }
        fn_1_36B78();
    }
}

PORT_GLOBAL void fn_1_36828(void)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, -100.0f };

    Hu3DZClearLayerSet(0xF);
    lbl_1_bss_11BE = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[119], 0x10000000, HEAP_MODEL));
    lbl_1_bss_11BA[0] = Hu3DJointMotion(lbl_1_bss_11BE, HuDataSelHeapReadNum(lbl_1_data_B0[120], 0x10000000, HEAP_MODEL));
    lbl_1_bss_11BA[1] = Hu3DJointMotion(lbl_1_bss_11BE, HuDataSelHeapReadNum(lbl_1_data_B0[121], 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_11BE, lbl_1_bss_11BA[0]);
    Hu3DModelCameraSet(lbl_1_bss_11BE, 2);
    Hu3DCameraPosSetV(2, &pos, &up, &target);
    Hu3DModelLayerSet(lbl_1_bss_11BE, 7);
    Hu3DModelAttrSet(lbl_1_bss_11BE, 0x40000001);
    lbl_1_bss_11B8 = Hu3DLLightCreate(lbl_1_bss_11BE, 0.0f, 0.0f, 100.0f, 0.0f, 0.0f, -1.0f, 0x30, 0x30, 0x30);
    Hu3DLLightStaticSet(lbl_1_bss_11BE, lbl_1_bss_11B8, 1);
    Hu3DLLightInfinitytSet(lbl_1_bss_11BE, lbl_1_bss_11B8);
}

PORT_GLOBAL s16 fn_1_36A60(void)
{
    return lbl_1_bss_11BE;
}

PORT_GLOBAL void fn_1_36A70(Vec *arg0)
{
    Vec pos;

    Hu3D2Dto3D(arg0, 2, &pos);
    Hu3DModelPosSetV(lbl_1_bss_11BE, &pos);
    Hu3DLLightPosSet(lbl_1_bss_11BE, lbl_1_bss_11B8, pos.x, pos.y, 100.0f + pos.z, 0.0f, 0.0f, -1.0f);
}

PORT_GLOBAL void fn_1_36B10(s32 arg0)
{
    Hu3DMotionShiftSet(lbl_1_bss_11BE, lbl_1_bss_11BA[arg0], 0.0f, 10.0f, 0x40000001);
}

PORT_GLOBAL void fn_1_36B78(void)
{
    Hu3DLLightKill(lbl_1_bss_11BE, lbl_1_bss_11B8);
    Hu3DMotionSet(lbl_1_bss_11BE, -1);
    Hu3DMotionKill(lbl_1_bss_11BA[0]);
    Hu3DMotionKill(lbl_1_bss_11BA[1]);
    Hu3DModelKill(lbl_1_bss_11BE);
    Hu3DLayerHookSet(0xF, NULL);
}

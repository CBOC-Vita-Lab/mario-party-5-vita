#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "math.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif

int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

#include "REL/m515Dll.h"

// pieceMdl[row][k] with the row's offset folded into the load (matches the original addressing: add + lha off(r))
#define M515_PMDL(p, row, k) (((s16 *)((char *)(p) + 0x5EA + (row) * 50))[k])

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_1FC(s16 mode, s16 frameNo);
void fn_1_26C(s16 mode, s16 frameNo);
void fn_1_928(s16 mode, s16 frameNo);
void fn_1_968(s16 mode, s16 frameNo);
void fn_1_B08(s16 mode, s16 frameNo);
void fn_1_D30(s16 mode, s16 frameNo);
void fn_1_1B58(s16 mode, s16 frameNo);
void fn_1_1D20(s16 mode, s16 frameNo);
void fn_1_1D24(s16 mode, s16 frameNo);
void fn_1_1D60(OMOBJ *obj);
void fn_1_2684(OMOBJ *obj);
void fn_1_29CC(void);
void fn_1_29D0(OMOBJ *obj);
void fn_1_2AC0(OMOBJ *obj);
void fn_1_2B68(void);
void fn_1_2B6C(M515Work *work);
void fn_1_2EB4(M515Work *work);
void fn_1_2F3C(M515Work *work);
void fn_1_32C4(M515Work *work);
void fn_1_5C40(M515Work *work);
M515Effect *fn_1_5CE4(M515Work *work);
void fn_1_5D48(M515Work *work, M515Effect *eff);
void fn_1_5DB0(M515Work *work);
void fn_1_5E88(s16 mdl, Vec pos, Vec rot, s16 layer, u16 camBit);
void fn_1_5F2C(s16 mdl, Vec pos, Vec rot, s16 layer, u16 camBit);
s32 fn_1_5FD0(M515Player *player);
void fn_1_60E8(M515Player *player, M515Cell *cell);
s32 fn_1_611C(M515Player *player);
void fn_1_62FC(M515Player *player, s16 dir);
void fn_1_6318(M515Player *player);
s32 fn_1_6324(M515Player *player, M515Work *work);
s16 fn_1_66D0(M515Player *player);
void fn_1_6980(M515Player *player);
void fn_1_69B8(M515Player *player, M515Work *work);
void fn_1_6FE8(M515Player *player);
void fn_1_72E4(M515Player *player);
void fn_1_73B0(M515Player *player, s32 layer);
void fn_1_7768(M515Player *player, s32 layer);
void fn_1_77F0(M515Player *player, s32 layer);
s16 fn_1_7878(M515Player *player);
u16 fn_1_7924(M515Player *player);
void fn_1_7BE8(M515Block *block, M515Work *work);
void fn_1_7E5C(M515Camera *cam, s16 playerNo);
void fn_1_7EE0(M515Camera *cam);
void fn_1_81A8(M515Camera *cam, M515Player *player);
s32 fn_1_83E8(M515Camera *cam);
s32 fn_1_86F4(M515Camera *cam);
s32 fn_1_8964(M515Camera *cam);
s32 fn_1_8BD4(M515Camera *cam);
s32 fn_1_8E44(M515Camera *cam);
s32 fn_1_90B4(M515Camera *cam);
s32 fn_1_9324(M515Camera *cam);
s32 fn_1_9594(M515Camera *cam);
void fn_1_9804(M515Hud *hud, M515Camera *cam, s32 playerNo);
void fn_1_9828(M515Screen *screen);
void fn_1_9920(M515Screen *screen);
void fn_1_9958(M515Screen *screen);
s32 fn_1_9DF8(M515Hud *hud, M515Player *player);
s32 fn_1_B0B8(M515Hud *hud, M515Player *player);
s32 fn_1_B5D8(M515Hud *hud, M515Player *player);
s32 fn_1_BA64(M515Hud *hud, M515Player *player);
float fn_1_BD10(s16 mdl, s32 side, float t);
void fn_1_BE78(M515Work *work, s16 mdl, s16 arg);
void fn_1_BF24(M515Work *work, s16 mdl, s16 arg);
s32 fn_1_BFD0(M515Effect *eff);
s32 fn_1_C0D0(M515Effect *eff);
s32 fn_1_C150(M515Effect *eff);
s32 fn_1_C26C(M515Effect *eff);
void fn_1_C2B0(M515Player *player);
void fn_1_C83C(void);
void fn_1_C958(s32 playerNo, Vec *pos, s32 arg);
void fn_1_CAF0(M515Work *work, s32 arg);
void fn_1_CB60(M515Work *work, s32 arg);
void fn_1_CC20(s16 layerNo);
void fn_1_CE98(M515Work *work);
void fn_1_D0D8(M515Work *work);
void fn_1_D384(M515Player *player);
s32 fn_1_D928(M515Hud *hud, M515Player *player);
u16 fn_1_DD18(M515Player *player);
void fn_1_E274(M515Ai *ai, s16 type, s16 dif);
void fn_1_E548(M515Player *player);

extern u16 *lbl_1_data_1094[10];
extern u16 *lbl_1_data_10BC[10];
extern u16 *lbl_1_data_10E4[10];
extern M515PieceDef *lbl_1_data_110C[10];
extern M515PieceDef *lbl_1_data_1134[10];
extern M515PieceDef *lbl_1_data_115C[10];
extern u16 *lbl_1_data_39B8[60];
extern u16 *lbl_1_data_3AA8[60];
extern u16 *lbl_1_data_3B98[120];

OMOBJMAN *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
s32 lbl_1_bss_0;

const u16 lbl_1_rodata_10[4] = { 1, 2, 4, 8 };

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    0,
    fn_1_1FC,
    fn_1_26C,
    fn_1_928,
    fn_1_968,
    fn_1_B08,
    fn_1_D30,
    fn_1_1B58,
    fn_1_1D20,
    fn_1_1D24,
};

M515CamPose lbl_1_data_28[10] = {
    { 270.0f, 10.0f, 4240.0f, { 0.0f, 108.0f, 204.0f } },
    { 420.0f, 40.0f, 6000.0f, { 25.0f, 25.0f, 75.0f } },
    { 420.0f, 40.0f, 6000.0f, { 25.0f, 25.0f, -900.0f } },
    { 240.0f, 40.0f, 6000.0f, { -25.0f, 425.0f, -675.0f } },
    { 240.0f, 40.0f, 6000.0f, { -25.0f, 425.0f, -75.0f } },
    { 240.0f, 40.0f, 6000.0f, { -25.0f, 425.0f, 900.0f } },
    { 60.0f, 40.0f, 6000.0f, { 25.0f, 825.0f, 675.0f } },
    { 60.0f, 40.0f, 6000.0f, { 25.0f, 825.0f, 75.0f } },
    { 90.0f, 15.0f, 1900.0f, { 0.0f, 1000.0f, -225.0f } },
    { 90.0f, 4.0f, 1970.0f, { 0.0f, 150.0f, -225.0f } },
};
s32 lbl_1_data_118[13][8] = {
    { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0005, 0x8C0006, 0x8C0007, 0x8C000D, 0x8C000E },
    { 0x330000, 0x330001, 0x330002, 0x330005, 0x330006, 0x330007, 0x33000D, 0x33000E },
    { 0xB70000, 0xB70001, 0xB70002, 0xB70005, 0xB70006, 0xB70007, 0xB7000D, 0xB7000E },
    { 0xED0000, 0xED0001, 0xED0002, 0xED0005, 0xED0006, 0xED0007, 0xED000D, 0xED000E },
    { 0xE60000, 0xE60001, 0xE60002, 0xE60005, 0xE60006, 0xE60031, 0xE6000D, 0xE6000E },
    { 0x170000, 0x170001, 0x170002, 0x170005, 0x170006, 0x170007, 0x17000D, 0x17000E },
    { 0xE00000, 0xE00001, 0xE00002, 0xE00005, 0xE00006, 0xE00007, 0xE0000D, 0xE0000E },
    { 0x2D0000, 0x2D0001, 0x2D0002, 0x2D0005, 0x2D0006, 0x2D0007, 0x2D000D, 0x2D000E },
    { 0xC90000, 0xC90001, 0xC90002, 0xC90005, 0xC90006, 0xC90007, 0xC9000D, 0xC9000E },
    { 0xB00000, 0xB00001, 0xB00002, 0xB00005, 0xB00006, 0xB00007, 0xB0000D, 0xB0000E },
    { 0xB00000, 0xB00001, 0xB00002, 0xB00005, 0xB00006, 0xB00007, 0xB0000D, 0xB0000E },
    { 0xB00000, 0xB00001, 0xB00002, 0xB00005, 0xB00006, 0xB00007, 0xB0000D, 0xB0000E },
    { 0xB00000, 0xB00001, 0xB00002, 0xB00005, 0xB00006, 0xB00007, 0xB0000D, 0xB0000E },
};
s32 lbl_1_data_2B8[26] = {
    0x490000, 0x490002, 0x490004, 0x490005, 0x490007, 0x490009, 0x49000B, 0x49000D, 0x49000F, 0x490010, 0x490012, 0x490026, 0x490027, 0x490013, 0x490014, 0x490016, 0x490018, 0x490019, 0x49001D, 0x490020, 0x490021, 0x490022, 0x49001B, 0x490023, 0x490024, 0x490025
};
s32 lbl_1_data_320[17] = {
    0x490028, 0x490029, 0x49002A, 0x49002B, 0x49002C, 0x49002D, 0x49002E, 0x49002F, 0x490030, 0x490031, 0x490032, 0x490033, 0x490034, 0x490035, 0x490036, 0x490037, 0x490038
};
s32 lbl_1_data_364[17] = {
    0x490039, 0x49003A, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0
};
s32 lbl_1_data_3A8[8] = {
    0x49003B, 0x49003C, 0x49003D, 0x49003E, 0x49003F, 0x490040, 0x490041, 0x490042
};
s32 lbl_1_data_3C8[14] = {
    0x490001, 0x490003, 0x490006, 0x490008, 0x49000A, 0x49000C, 0x49000E, 0x490011, 0x490015, 0x490017, 0x49001C, 0x49001A, 0x49001E, 0x49001F
};

int _prolog(void) {
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void) {
    OMOBJ *obj;
    M515Work *work;
    s32 i;

    lbl_1_bss_8 = omInitObjMan(500, 0x2000);
    omGameSysInit(lbl_1_bss_8);
    obj = omAddObjEx(lbl_1_bss_8, 0x65, 0, 0, -1, fn_1_29D0);
    lbl_1_bss_4 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M515Work), HU_MEMNUM_OVL);
    work = obj->data;
    fn_1_2B6C(work);
    fn_1_2EB4(work);
    fn_1_C83C();
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_8, 0x64, 1, 8, 0, fn_1_1D60);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M515Player), HU_MEMNUM_OVL);
        obj->work[0] = i;
        work->player[i] = obj->data;
    }
    fn_1_2F3C(work);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    MgSeqCreate(&lbl_1_data_0);
    work->unkCAC = 0;
}

void fn_1_1FC(s16 mode, s16 frameNo) {
    M515Work *work = lbl_1_bss_4->data;

    work->step = 0;
    work->phase = 0;
    work->timer = 0;
    work->winner = -1;
    work->unk1F4 = 0;
    fn_1_32C4(work);
    fn_1_CE98(work);
    MgSeqModeNext();
}

void fn_1_26C(s16 mode, s16 frameNo) {
    Vec posTbl[3] = {
        { -150.0f, 25.0f, 1000.0f },
        { 0.0f, 25.0f, 1000.0f },
        { 0.0f, 25.0f, 450.0f },
    };
    float spf[4] = { 160.0f, 180.0f, 195.0f, 200.0f };
    float t;
    float t2;
    M515Work *work;
    M515Player *player;
    s32 i;

    work = lbl_1_bss_4->data;
    player = work->player[0];
    switch (work->phase) {
        case 0:
            HuAudFXPlay(0x6E8);
            MgSeqModeChangeOff();
            work->timer = 0;
            work->phase++;
        case 1:
            fn_1_D0D8(work);
            work->timer++;
            t = (float)work->timer / 40.0f;
            player->pos.x = (posTbl[0].x * (1.0f - t)) + (posTbl[1].x * t);
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            if (work->timer >= 40) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0);
                work->timer = 0;
                work->phase++;
                return;
            }
            break;
        case 2:
            fn_1_D0D8(work);
            work->timer++;
            if (work->timer >= 30) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[6], 60.0f, 5.0f, 0);
                work->timer = 0;
                work->phase++;
                return;
            }
            break;
        case 3:
            fn_1_D0D8(work);
            work->timer++;
            if (work->timer == 55) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            }
            t = (float)work->timer / 60.0f;
            player->rot.y = (90.0f * (1.0f - t)) + (180.0f * t);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            if (work->timer >= 60) {
                HuAudFXPlay(0x6DF);
                Hu3DModelAttrReset(work->mdlA6[0], 0x40000002);
                work->timer = 0;
                work->phase++;
                work->counter[0].state++;
                work->counter[1].state++;
                work->counter[2].state++;
                work->counter[3].state++;
                return;
            }
            break;
        case 4:
            fn_1_D0D8(work);
            work->timer++;
            if (work->timer >= 80) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[1], 0.0f, 5.0f, 0x40000001);
                work->timer = 0;
                work->phase++;
                return;
            }
            break;
        case 5:
            fn_1_D0D8(work);
            work->timer++;
            t = (float)work->timer / 120.0f;
            if (t > 1.0f) {
                t = 1.0f;
                if ((player->obj->mtnId[0] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[0] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                }
            }
            player->pos.z = (posTbl[1].z * (1.0f - t)) + (posTbl[2].z * t);
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            if (work->timer == 60) {
                Hu3DModelAttrSet(work->mdlA6[0], 0x40000004);
            }
            if (work->timer == 45) {
                Hu3DModelAttrReset(work->mdl1E[0], 1);
            }
            if (work->timer > 20) {
                if (fn_1_83E8(&work->cam[0]) != 0) {
                    for (i = 0; i < 4; i++) {
                        Hu3DModelAttrSet(work->counter[i].mdl, 1);
                    }
                    work->phase++;
                }
                t2 = (float)work->cam[0].timer / 120.0f;
                work->screen.splitX = (640.0f * (1.0f - t2)) + (320.0f * t2);
                work->screen.splitY = (480.0f * (1.0f - t2)) + (240.0f * t2);
                fn_1_9958(&work->screen);
                return;
            }
            break;
        case 6:
            lbl_1_bss_0 = HuAudBGMPlay(0x37);
            MgSeqModeNext();
            break;
    }
}

void fn_1_928(s16 mode, s16 frameNo) {
    M515Work *work = lbl_1_bss_4->data;

    Hu3DModelAttrSet(work->mdlC, 1);
}

void fn_1_968(s16 mode, s16 frameNo) {
    s32 sp8[4];
    s32 cnt;
    s32 i;
    M515Work *work;
    M515Player *player;

    work = lbl_1_bss_4->data;
    cnt = 0;
    for (i = 0; i < 4; i++) {
        player = work->player[i];
        sp8[cnt] = -1;
        if (player->state == 5) {
            sp8[cnt] = i;
            cnt++;
        }
    }
    if (cnt != 0) {
        work->unkCAC = 1;
        if (cnt == 1) {
            work->winner = sp8[0];
        } else {
            work->winner = sp8[rand8() / ((0xFF / cnt) + 1)];
        }
        MgSeqModeNext();
        for (i = 0; i < 4; i++) {
            player = work->player[i];
            if (player->func != fn_1_9DF8) {
                if (i == work->winner) {
                    player->func = fn_1_B5D8;
                } else {
                    player->func = fn_1_B0B8;
                    if (player->state == 5) {
                        player->posTo = player->posFrom;
                        player->moveT = 0;
                    }
                }
                player->hud->mode = 0;
            }
            player->input = 0;
            player->inputBuf = 0;
        }
        return;
    }
    work->running = 1;
}

void fn_1_B08(s16 mode, s16 frameNo) {
    M515Work *work;
    M515Player *player;
    s32 i;

    work = lbl_1_bss_4->data;
    work->running = 0;
    switch (work->step) {
        case 1:
            break;
        case 0:
            HuAudSStreamFadeOut(lbl_1_bss_0, 1000);
            work->unkCAC = 1;
            if (work->winner >= 0) {
                player = work->player[work->winner];
                MgSeqWinnerSet(player->charNo, -1, -1, -1);
            } else {
                for (i = 0; i < 4; i++) {
                    player = work->player[i];
                    if (player->func != fn_1_9DF8) {
                        player->func = fn_1_B0B8;
                        player->hud->mode = 0;
                    }
                    player->input = 0;
                    player->inputBuf = 0;
                }
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            work->phase = 0;
            work->step++;
            break;
    }
    for (i = 0; i < 4; i++) {
        player = work->player[i];
        if (player->func != 0) {
            if ((player->func(player->hud, player) != 0) && (player->func == fn_1_9DF8)) {
                player->func = fn_1_B0B8;
                player->hud->mode = 0;
            }
            if (player->func == fn_1_9DF8) {
                fn_1_5FD0(player);
                fn_1_611C(player);
                omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
                omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            }
            if (player->func == fn_1_D928) {
                player->func = fn_1_B0B8;
                player->hud->mode = 0;
            }
        }
    }
}

void fn_1_D30(s16 mode, s16 frameNo) {
    float t;
    M515Work *work;
    M515Player *player;
    s32 cnt;
    s32 i;
    s32 j;

    work = lbl_1_bss_4->data;
    switch (work->phase) {
        case 0:
            MgSeqModeChangeOff();
            work->timer = 0;
            work->step = 0;
            work->phase++;
        case 1:
            cnt = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if ((player->func == fn_1_B0B8) || (player->func == fn_1_B5D8)) {
                    cnt++;
                }
            }
            if (cnt >= 4) {
                if (work->winner < 0) {
                    work->step = 3;
                    MgSeqModeNext();
                } else {
                    player = work->player[work->winner];
                    player->func = fn_1_BA64;
                    work->phase++;
                }
            }
            break;
        case 2:
            work->timer++;
            if (work->timer == 20) {
                WipeColorSet(0xFF, 0xFF, 0xFF);
                WipeCreate(2, 0, 60);
                work->phase++;
            }
            t = (float)work->timer / 60.0f;
            switch (work->winner) {
                case -1:
                    break;
                case 0:
                    work->screen.splitX = (320.0f * (1.0f - t)) + (640.0f * t);
                    work->screen.splitY = (240.0f * (1.0f - t)) + (480.0f * t);
                    break;
                case 1:
                    work->screen.splitX = 320.0f * (1.0f - t);
                    work->screen.splitY = (240.0f * (1.0f - t)) + (480.0f * t);
                    break;
                case 2:
                    work->screen.splitX = (320.0f * (1.0f - t)) + (640.0f * t);
                    work->screen.splitY = 240.0f * (1.0f - t);
                    break;
                case 3:
                    work->screen.splitX = 320.0f * (1.0f - t);
                    work->screen.splitY = 240.0f * (1.0f - t);
                    break;
            }
            fn_1_9958(&work->screen);
            break;
        case 3:
            work->timer++;
            if (work->timer > 60) {
                work->timer = 60;
            }
            t = (float)work->timer / 60.0f;
            switch (work->winner) {
                case -1:
                    break;
                case 0:
                    work->screen.splitX = (320.0f * (1.0f - t)) + (640.0f * t);
                    work->screen.splitY = (240.0f * (1.0f - t)) + (480.0f * t);
                    break;
                case 1:
                    work->screen.splitX = 320.0f * (1.0f - t);
                    work->screen.splitY = (240.0f * (1.0f - t)) + (480.0f * t);
                    break;
                case 2:
                    work->screen.splitX = (320.0f * (1.0f - t)) + (640.0f * t);
                    work->screen.splitY = 240.0f * (1.0f - t);
                    break;
                case 3:
                    work->screen.splitX = 320.0f * (1.0f - t);
                    work->screen.splitY = 240.0f * (1.0f - t);
                    break;
            }
            fn_1_9958(&work->screen);
            if (WipeCheckEnd() == 0) {
                work->phase++;
            }
            break;
        case 4:
            HuAudFXPlay(0x39E);
            WipeCreate(1, 0, 60);
            player = work->player[work->winner];
            player->pos.x = 0.0f;
            player->pos.y = 25.0f;
            player->pos.z = 100.0f;
            player->rot.x = 0.0f;
            player->rot.y = 180.0f;
            player->rot.z = 0.0f;
            player->func = NULL;
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            Hu3DShadowMultiSizeSet(240, lbl_1_rodata_10[player->playerNo]);
            Hu3DShadowMultiColSet(25, 0, 0, lbl_1_rodata_10[player->playerNo]);
            CharMotionSet(player->charNo, player->obj->mtnId[1]);
            Hu3DCameraPerspectiveSet(lbl_1_rodata_10[player->playerNo], 45.0f, 20.0f, 12000.0f, 1.2f);
            work->cam[player->playerNo].pose.rotX = lbl_1_data_28[9].rotX;
            work->cam[player->playerNo].pose.rotY = lbl_1_data_28[9].rotY;
            work->cam[player->playerNo].pose.dist = lbl_1_data_28[9].dist;
            work->cam[player->playerNo].pose.center.x = lbl_1_data_28[9].center.x;
            work->cam[player->playerNo].pose.center.y = lbl_1_data_28[9].center.y;
            work->cam[player->playerNo].pose.center.z = lbl_1_data_28[9].center.z;
            work->unk1F4 = 1;
            Hu3DModelAttrReset(work->mdlD6, 1);
            Hu3DModelAttrReset(work->mdlD6, 0x40000002);
            Hu3DModelAttrSet(work->mdlD6, 0x40000001);
            Hu3DModelAttrReset(work->mdlD8, 1);
            Hu3DModelAttrReset(work->mdlDA, 1);
            fn_1_BF24(work, work->mdl8, 0);
            fn_1_BF24(work, work->mdlA, 0);
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrSet(work->mdlE[i], 1);
                Hu3DModelAttrSet(work->mdl16[i], 1);
                Hu3DModelAttrSet(work->mdl1E[i], 1);
                Hu3DModelAttrSet(work->mdl26[i], 1);
                Hu3DModelAttrSet(work->mdl2E[i], 1);
                Hu3DModelAttrSet(work->mdl36[i], 1);
                Hu3DModelAttrSet(work->mdl3E[i], 1);
                Hu3DModelAttrSet(work->mdl46[i], 1);
                Hu3DModelAttrSet(work->mdl4E[i], 1);
                Hu3DModelAttrSet(work->mdl56[i], 1);
                Hu3DModelAttrSet(work->mdl5E[i][0], 1);
                Hu3DModelAttrSet(work->mdl5E[i][1], 1);
                Hu3DModelAttrSet(work->mdl6E[i], 1);
                Hu3DModelAttrSet(work->mdl76[i][0], 1);
                Hu3DModelAttrSet(work->mdl76[i][1], 1);
                Hu3DModelAttrSet(work->mdl76[i][2], 1);
                Hu3DModelAttrSet(work->mdl76[i][3], 1);
                Hu3DModelAttrSet(work->mdl96[i][0], 1);
                Hu3DModelAttrSet(work->mdl96[i][1], 1);
                Hu3DModelAttrSet(work->mdlA6[i], 1);
                Hu3DModelAttrSet(work->mdlAE[i], 1);
                Hu3DModelAttrSet(work->mdlB6[i][0], 1);
                Hu3DModelAttrSet(work->mdlB6[i][1], 1);
                Hu3DModelAttrSet(work->mdlB6[i][2], 1);
                player = work->player[i];
                for (j = 0; j < player->blockNum; j++) {
                    Hu3DModelAttrSet(player->block[j].mdl, 1);
                    Hu3DModelAttrSet(player->block[j].mdlShadow, 1);
                }
                for (j = 0; j < 25; j++) {
                    if (player->pieceMdl[0][j] >= 0) {
                        Hu3DModelAttrSet(player->pieceMdl[0][j], 1);
                    }
                    if (player->pieceMdl[1][j] >= 0) {
                        Hu3DModelAttrSet(player->pieceMdl[1][j], 1);
                    }
                    if (player->pieceMdl[2][j] >= 0) {
                        Hu3DModelAttrSet(player->pieceMdl[2][j], 1);
                    }
                }
            }
            work->timer = 0;
            work->phase++;
            break;
        case 5:
            work->timer++;
            t = (float)work->timer / 120.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            player = work->player[work->winner];
            player->pos.z = (100.0f * (1.0f - t)) - (200.0f * t);
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            if (WipeCheckEnd() == 0) {
                work->phase++;
                work->timer = 0;
                player = work->player[work->winner];
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[7], 0.0f, 5.0f, 0);
            }
            break;
        case 6:
            player = work->player[work->winner];
            work->timer++;
            if (work->timer == 54) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0);
            }
            if (work->timer >= 60) {
                work->phase++;
            }
            t = (float)work->timer / 60.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            player->rot.y = 180.0f * (1.0f - t);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            break;
        case 7:
            work->step = 0;
            MgSeqModeNext();
            break;
    }
    for (i = 0; i < 4; i++) {
        player = work->player[i];
        if (player->func != 0) {
            if ((player->func(player->hud, player) != 0) && (player->func == fn_1_9DF8)) {
                player->func = fn_1_B0B8;
                player->hud->mode = 0;
            }
            if (player->func == fn_1_9DF8) {
                fn_1_5FD0(player);
                fn_1_611C(player);
                omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
                omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            }
            if (player->func == fn_1_D928) {
                player->func = fn_1_B0B8;
                player->hud->mode = 0;
            }
        }
    }
}

void fn_1_1B58(s16 mode, s16 frameNo) {
    s32 charNo;
    s32 i;
    M515Work *work;
    M515Player *player;

    work = lbl_1_bss_4->data;
    switch (work->step) {
        case 0:
            player = work->player[work->winner];
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[4], 0.0f, 5.0f, 0);
            charNo = player->playerNo;
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[charNo].mgCoinBonus = 10;
            }
            work->timer = 0;
            work->step++;
        case 1:
            player = work->player[work->winner];
            Hu3DModelAttrReset(player->obj->mdlId[0], 0x40000001);
            work->step++;
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[5], 0.0f, 5.0f, 0);
            }
            CharLoseVoicePlay(work->player[0]->charNo, work->player[1]->charNo, work->player[2]->charNo, work->player[3]->charNo);
            work->step++;
        case 2:
        case 4:
            break;
    }
}

void fn_1_1D20(s16 mode, s16 frameNo) {
}

void fn_1_1D24(s16 mode, s16 frameNo) {
    M515Work *work = lbl_1_bss_4->data;

    fn_1_9920(&work->screen);
}

void fn_1_1D60(OMOBJ *obj) {
    Vec startPos = { -150.0f, 25.0f, 1000.0f };
    float rotTbl[4] = { 180.0f, 90.0f, 270.0f, 0.0f };
    s16 pan[4] = { 48, 80, 48, 80 };
    M515Work *work;
    M515Player *player;
    u16 *shape;
    s32 i;
    s32 j;

    player = obj->data;
    work = lbl_1_bss_4->data;
    player->side = 0;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->comType = GwPlayerConf[player->playerNo].type;
    player->dif = GwPlayerConf[player->playerNo].dif;
    obj->mdlId[0] = CharModelCreate(player->charNo, 8);
    for (i = 0; i < 8; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_118[player->charNo][i]);
    }
    CharMotionSet(player->charNo, obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    Hu3DModelCameraSet(obj->mdlId[0], lbl_1_rodata_10[player->playerNo]);
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharEffectLayerSet(4);
    CharModelStepFxSet(player->charNo, 1);
    CharMotionDataClose(player->charNo);
    shape = lbl_1_data_1094[work->rnd[player->side]];
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            player->cell[i][j].type = *shape++;
            player->cell[i][j].pos.x = (150.0f * (float)j) - 300.0f;
            player->cell[i][j].pos.y = 0.0f;
            player->cell[i][j].pos.z = (150.0f * (float)i) - 300.0f;
        }
    }
    for (i = 0; i < 5; i++) {
        player->cell[0][i].up = NULL;
        player->cell[0][i].down = &player->cell[1][i];
    }
    for (i = 0; i < 5; i++) {
        player->cell[4][i].down = NULL;
        player->cell[4][i].up = &player->cell[3][i];
    }
    for (i = 0; i < 5; i++) {
        player->cell[i][0].left = NULL;
        player->cell[i][0].right = &player->cell[i][1];
    }
    for (i = 0; i < 5; i++) {
        player->cell[i][4].right = NULL;
        player->cell[i][4].left = &player->cell[i][3];
    }
    for (i = 1; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            player->cell[i][j].up = &player->cell[i - 1][j];
            player->cell[i][j].down = &player->cell[i + 1][j];
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 1; j < 4; j++) {
            player->cell[i][j].left = &player->cell[i][j - 1];
            player->cell[i][j].right = &player->cell[i][j + 1];
        }
    }
    player->cell[0][2].up = &player->goalCell;
    player->cell[4][2].down = &player->startCell;
    player->startCell.up = &player->cell[4][2];
    player->startCell.right = NULL;
    player->startCell.left = NULL;
    player->startCell.down = NULL;
    player->startCell.type = 3;
    player->startCell.pos.x = 0.0f;
    player->startCell.pos.y = 25.0f;
    player->startCell.pos.z = 450.0f;
    player->goalCell.up = NULL;
    player->goalCell.right = NULL;
    player->goalCell.left = NULL;
    player->goalCell.down = &player->cell[0][2];
    player->goalCell.type = 4;
    player->goalCell.pos.x = 0.0f;
    player->goalCell.pos.y = 25.0f;
    player->goalCell.pos.z = -450.0f;
    player->cur = &player->startCell;
    if (player->playerNo == 0) {
        player->pos = startPos;
        player->rot.x = 0.0f;
        player->rot.y = 90.0f;
        player->rot.z = 0.0f;
        CharMotionSet(player->charNo, obj->mtnId[1]);
    } else {
        player->pos = player->cur->pos;
        player->rot.x = 0.0f;
        player->rot.y = 180.0f;
        player->rot.z = 0.0f;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    player->state = 0;
    player->moveT = 15;
    player->rotT = 5;
    player->moveTimer = 0;
    player->dirFrom = 0;
    player->dirTo = 0;
    player->posFrom = player->cur->pos;
    player->posTo = player->cur->pos;
    player->input = 0;
    player->inputBuf = 0;
    player->hud = &work->hud[player->playerNo];
    player->func = NULL;
    fn_1_73B0(player, 0);
    fn_1_73B0(player, 1);
    fn_1_73B0(player, 2);
    fn_1_7768(player, 0);
    fn_1_77F0(player, 1);
    fn_1_77F0(player, 2);
    fn_1_69B8(player, work);
    fn_1_6FE8(player);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (player->cell[i][j].type == 2) {
                player->cell[i][j].block->dir = (rand8() / 86) + 1;
                Hu3DModelRotSet(player->cell[i][j].block->mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(player->cell[i][j].block->mdl, 0.0f, rotTbl[player->cell[i][j].block->dir], 0.0f);
            }
        }
    }
    player->obj = obj;
    fn_1_E274(&player->ai, 0, player->dif);
    CharModelVoicePanSet(player->charNo, pan[player->playerNo]);
    obj->objFunc = fn_1_2684;
}

void fn_1_2684(OMOBJ *obj) {
    M515Work *work;
    M515Player *player;
    s32 moved;
    s32 rotated;
    s32 i;

    work = lbl_1_bss_4->data;
    player = obj->data;
    fn_1_E548(player);
    if (work->running != 0) {
        if (player->state == 4) {
            player->inputBuf = 0;
            if (fn_1_7878(player) != 0) {
                player->state = 0;
            }
            fn_1_5FD0(player);
            fn_1_611C(player);
        } else if (player->state == 3) {
            if (fn_1_6324(player, work) != 0) {
                player->state = 0;
            }
        } else {
            if (player->comType != 0) {
                player->input = fn_1_DD18(player);
            } else {
                player->input = fn_1_7924(player);
            }
            if (player->input == 0x20) {
                player->inputBuf = 0;
                player->state = 4;
                player->func = fn_1_D928;
                return;
            }
            moved = fn_1_5FD0(player);
            rotated = fn_1_611C(player);
            fn_1_6980(player);
            if (moved != 0 && rotated != 0) {
                player->state = fn_1_66D0(player);
                if ((player->state == 0 || player->state == 2) && player->inputBuf > 0) {
                    player->state = 3;
                    fn_1_6318(player);
                    player->inputBuf = 0;
                }
            }
            switch (player->state) {
                case 0:
                    if ((obj->mtnId[0] != Hu3DMotionIDGet(obj->mdlId[0])) && (obj->mtnId[0] != Hu3DMotionShiftIDGet(obj->mdlId[0]))) {
                        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                    }
                    break;
                case 1:
                case 2:
                    if ((obj->mtnId[2] != Hu3DMotionIDGet(obj->mdlId[0])) && (obj->mtnId[2] != Hu3DMotionShiftIDGet(obj->mdlId[0]))) {
                        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 5.0f, 0x40000001);
                    }
                    break;
                case 3:
                    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[3], 0.0f, 5.0f, 0x40000001);
                    break;
            }
            fn_1_81A8(player->hud->cam, player);
        }
        if (player->state != 5) {
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
        }
        for (i = 0; i < player->blockNum; i++) {
            fn_1_7BE8(&player->block[i], work);
        }
    }
}

void fn_1_29CC(void) {
}

void fn_1_29D0(OMOBJ *obj) {
    M515Work *work;
    s32 i;
    s32 j;

    work = obj->data;
    for (i = 0; i < 4; i++) {
        fn_1_7E5C(&work->cam[i], i);
        fn_1_9804(&work->hud[i], &work->cam[i], i);
    }
    fn_1_5C40(work);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            work->unk1DC[i][j] = 0;
        }
    }
    Hu3DLayerHookSet(1, fn_1_CC20);
    obj->objFunc = fn_1_2AC0;
}

void fn_1_2AC0(OMOBJ *obj) {
    Vec pos;
    Vec *p;
    M515Work *work;
    s32 i;

    work = obj->data;
    fn_1_5DB0(work);
    for (i = 0; i < 4; i++) {
        fn_1_7EE0(&work->cam[i]);
        pos = work->player[i]->pos;
        p = &pos;
        fn_1_C958(i, p, work->unk1F4);
    }
}

void fn_1_2B68(void) {
}

void fn_1_2B6C(M515Work *work) {
    s32 spA;
    s32 spB;
    s32 i;

    work->unk0 = 0;
    for (i = 0; i < 4; i++) {
        spA = i / 2;
        spB = i % 2;
        Hu3DCameraCreate(lbl_1_rodata_10[i]);
        Hu3DCameraPerspectiveSet(lbl_1_rodata_10[i], 15.0f, 20.0f, 12000.0f, 1.17f);
        Hu3DCameraPosSet(lbl_1_rodata_10[i], 0.0f, 300.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 150.0f, 0.0f);
    }
    Hu3DCameraViewportSet(lbl_1_rodata_10[0], 8.0f, 20.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraViewportSet(lbl_1_rodata_10[1], 312.0f, 20.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraViewportSet(lbl_1_rodata_10[2], 8.0f, 220.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraViewportSet(lbl_1_rodata_10[3], 312.0f, 220.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_10[0], 0, 0, 319, 239);
    Hu3DCameraScissorSet(lbl_1_rodata_10[1], 321, 0, 319, 239);
    Hu3DCameraScissorSet(lbl_1_rodata_10[2], 0, 241, 319, 239);
    Hu3DCameraScissorSet(lbl_1_rodata_10[3], 321, 241, 319, 239);
    fn_1_9828(&work->screen);
    fn_1_9958(&work->screen);
}

void fn_1_2EB4(M515Work *work) {
    s16 light;

    light = Hu3DGLightCreate(0.0f, 4800.0f, 3600.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(light);
}

void fn_1_2F3C(M515Work *work) {
    s32 i;
    s16 a;
    s16 b;
    s16 tmp;

    for (i = 0; i < 3; i++) {
        work->rnd[i] = rand8() / 26;
    }
    work->unk1D8 = 0;
    work->mdlDC = -1;
    work->mdlDE = -1;
    for (i = 0; i < 17; i++) {
        work->pieceMdl[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        work->mot[i] = -1;
    }
    work->shufN1 = 0;
    work->shufN2 = 0;
    work->shufN3 = 0;
    for (i = 0; i < 3; i++) {
        work->shuf1[i] = (s16)i;
        work->shuf2[i] = (s16)i;
        work->shuf3[i] = (s16)i;
    }
    for (; i < 6; i++) {
        work->shuf1[i] = 0;
        work->shuf2[i] = 0;
        work->shuf3[i] = (s16)i;
    }
    for (i = 2; i < 2; i++) {
        a = rand8() / 86;
        b = rand8() / 86;
        tmp = work->shuf1[a];
        work->shuf1[a] = work->shuf1[b];
        work->shuf1[b] = tmp;
        a = rand8() / 86;
        b = rand8() / 86;
        tmp = work->shuf2[a];
        work->shuf2[a] = work->shuf2[b];
        work->shuf2[b] = tmp;
        a = rand8() / 43;
        b = rand8() / 43;
        tmp = work->shuf3[a];
        work->shuf3[a] = work->shuf3[b];
        work->shuf3[b] = tmp;
    }
    a = rand8() / 43;
    b = rand8() / 43;
    tmp = work->shuf3[a];
    work->shuf3[a] = work->shuf3[b];
    work->shuf3[b] = tmp;
    work->running = 0;
}


void fn_1_32C4(M515Work *work) {
    Vec v0 = { 0.0f, 0.0f, 0.0f };
    Vec v1 = { 0.0f, 0.0f, 0.0f };
    Vec v2 = { 0.0f, 180.0f, 0.0f };
    Vec v3 = { 0.0f, 400.0f, 0.0f };
    Vec v4 = { 0.0f, 800.0f, 0.0f };
    Vec v5 = { 0.0f, 0.0f, 0.0f };
    s32 i;

    work->mdl8 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[10], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl8, v0, v1, 0, lbl_1_rodata_10[3] | (lbl_1_rodata_10[2] | (lbl_1_rodata_10[0] | lbl_1_rodata_10[1])));
    Hu3DModelAttrReset(work->mdl8, 1);
    Hu3DModelShadowMapSet(work->mdl8);
    work->mdlA = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[11], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlA, v0, v1, 0, lbl_1_rodata_10[3] | (lbl_1_rodata_10[2] | (lbl_1_rodata_10[0] | lbl_1_rodata_10[1])));
    Hu3DModelAttrReset(work->mdlA, 1);
    work->mdlC = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[12], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlC, v5, v1, 0, lbl_1_rodata_10[0]);
    Hu3DModelAttrReset(work->mdlC, 0x40000002);
    Hu3DModelAttrReset(work->mdlC, 1);
    Hu3DMotionSpeedSet(work->mdlC, 0.7f);
    work->mdlD6 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[19], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlD6, v0, v1, 0, lbl_1_rodata_10[3] | (lbl_1_rodata_10[2] | (lbl_1_rodata_10[0] | lbl_1_rodata_10[1])));
    work->mdlD8 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[20], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlD8, v0, v1, 0, lbl_1_rodata_10[3] | (lbl_1_rodata_10[2] | (lbl_1_rodata_10[0] | lbl_1_rodata_10[1])));
    Hu3DModelShadowMapSet(work->mdlD8);
    work->mdlDA = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[21], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlDA, v0, v1, 0, lbl_1_rodata_10[3] | (lbl_1_rodata_10[2] | (lbl_1_rodata_10[0] | lbl_1_rodata_10[1])));
    Hu3DModelShadowSet(work->mdlDA);
    i = 0;
    work->mdlE[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[0], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlE[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[0] = Hu3DJointMotion(work->mdlE[i], HuDataSelHeapReadNum(lbl_1_data_3C8[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdlE[i], work->jmot[0]);
    work->mdl16[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[1], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl16[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[1] = Hu3DJointMotion(work->mdl16[i], HuDataSelHeapReadNum(lbl_1_data_3C8[1], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl16[i], work->jmot[1]);
    work->mdl1E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[2], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl1E[i], v0, v1, 2, lbl_1_rodata_10[i]);
    work->mdl26[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[3], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl26[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[2] = Hu3DJointMotion(work->mdl26[i], HuDataSelHeapReadNum(lbl_1_data_3C8[2], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl26[i], work->jmot[2]);
    work->mdl2E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[4], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl2E[i], v0, v2, 6, lbl_1_rodata_10[i]);
    work->jmot[3] = Hu3DJointMotion(work->mdl2E[i], HuDataSelHeapReadNum(lbl_1_data_3C8[3], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl2E[i], work->jmot[3]);
    work->mdl36[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[5], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl36[i], v0, v2, 6, lbl_1_rodata_10[i]);
    work->jmot[4] = Hu3DJointMotion(work->mdl36[i], HuDataSelHeapReadNum(lbl_1_data_3C8[4], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl36[i], work->jmot[4]);
    work->mdl3E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[6], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl3E[i], v0, v2, 6, lbl_1_rodata_10[i]);
    work->jmot[5] = Hu3DJointMotion(work->mdl3E[i], HuDataSelHeapReadNum(lbl_1_data_3C8[5], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl3E[i], work->jmot[5]);
    work->mdl46[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[7], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl46[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[6] = Hu3DJointMotion(work->mdl46[i], HuDataSelHeapReadNum(lbl_1_data_3C8[6], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl46[i], work->jmot[6]);
    work->mdl4E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[8], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl4E[i], v0, v1, 2, lbl_1_rodata_10[i]);
    work->mdl56[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[9], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl56[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[7] = Hu3DJointMotion(work->mdl56[i], HuDataSelHeapReadNum(lbl_1_data_3C8[7], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl56[i], work->jmot[7]);
    work->mdl5E[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[13], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl5E[i][0], v0, v2, 2, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl5E[i][0]);
    work->mdl5E[i][1] = Hu3DModelLink(work->mdl5E[0][0]);
    fn_1_5E88(work->mdl5E[i][1], v3, v1, 2, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl5E[i][1]);
    work->mdl6E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[14], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl6E[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[8] = Hu3DJointMotion(work->mdl6E[i], HuDataSelHeapReadNum(lbl_1_data_3C8[8], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl6E[i], work->jmot[8]);
    work->mdl76[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[15], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl76[i][0], v0, v1, 5, lbl_1_rodata_10[i]);
    work->jmot[9] = Hu3DJointMotion(work->mdl76[i][0], HuDataSelHeapReadNum(lbl_1_data_3C8[9], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdl76[i][0], work->jmot[9]);
    work->mdl76[i][1] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][1], v3, v1, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][1], work->jmot[9]);
    work->mdl76[i][2] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][2], v3, v2, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][2], work->jmot[9]);
    work->mdl76[i][3] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][3], v4, v2, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][3], work->jmot[9]);
    work->mdl96[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[16], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdl96[i][0], v0, v1, 3, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl96[i][0]);
    work->mdl96[i][1] = Hu3DModelLink(work->mdl96[0][0]);
    fn_1_5E88(work->mdl96[i][1], v3, v2, 3, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl96[i][1]);
    work->mdlA6[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[17], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlA6[i], v0, v1, 2, lbl_1_rodata_10[i]);
    work->jmot[10] = Hu3DJointMotion(work->mdlA6[i], HuDataSelHeapReadNum(lbl_1_data_3C8[11], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdlA6[i], work->jmot[10]);
    work->mdlAE[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[18], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlAE[i], v0, v1, 6, lbl_1_rodata_10[i]);
    work->jmot[11] = Hu3DJointMotion(work->mdlAE[i], HuDataSelHeapReadNum(lbl_1_data_3C8[12], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdlAE[i], work->jmot[11]);
    work->jmot[12] = Hu3DJointMotion(work->mdlAE[i], HuDataSelHeapReadNum(lbl_1_data_3C8[13], HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlB6[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[23], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlB6[i][0], v0, v1, 1, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdlB6[i][0]);
    work->mdlB6[i][1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[24], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlB6[i][1], v3, v2, 1, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdlB6[i][1]);
    work->mdlB6[i][2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[25], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5E88(work->mdlB6[i][2], v4, v1, 1, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdlB6[i][2]);
    work->mdlCE[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[22], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5F2C(work->mdlCE[i], v0, v1, 7, lbl_1_rodata_10[i]);
    work->jmot[13] = Hu3DJointMotion(work->mdlCE[i], HuDataSelHeapReadNum(lbl_1_data_3C8[10], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionShapeSet(work->mdlCE[i], work->jmot[13]);
    i++;
    for (; i < 4; i++) {
    work->mdlE[i] = Hu3DModelLink(work->mdlE[0]);
    fn_1_5E88(work->mdlE[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdlE[i], work->jmot[0]);
    work->mdl16[i] = Hu3DModelLink(work->mdl16[0]);
    fn_1_5E88(work->mdl16[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl16[i], work->jmot[1]);
    work->mdl1E[i] = Hu3DModelLink(work->mdl1E[0]);
    fn_1_5E88(work->mdl1E[i], v0, v1, 2, lbl_1_rodata_10[i]);
    work->mdl26[i] = Hu3DModelLink(work->mdl26[0]);
    fn_1_5E88(work->mdl26[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl26[i], work->jmot[2]);
    work->mdl2E[i] = Hu3DModelLink(work->mdl2E[0]);
    fn_1_5E88(work->mdl2E[i], v0, v2, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl2E[i], work->jmot[3]);
    work->mdl36[i] = Hu3DModelLink(work->mdl36[0]);
    fn_1_5E88(work->mdl36[i], v0, v2, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl36[i], work->jmot[4]);
    work->mdl3E[i] = Hu3DModelLink(work->mdl3E[0]);
    fn_1_5E88(work->mdl3E[i], v0, v2, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl3E[i], work->jmot[5]);
    work->mdl46[i] = Hu3DModelLink(work->mdl46[0]);
    fn_1_5E88(work->mdl46[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl46[i], work->jmot[6]);
    work->mdl4E[i] = Hu3DModelLink(work->mdl4E[0]);
    fn_1_5E88(work->mdl4E[i], v0, v1, 2, lbl_1_rodata_10[i]);
    work->mdl56[i] = Hu3DModelLink(work->mdl56[0]);
    fn_1_5E88(work->mdl56[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl56[i], work->jmot[7]);
    work->mdl5E[i][0] = Hu3DModelLink(work->mdl5E[0][0]);
    fn_1_5E88(work->mdl5E[i][0], v0, v2, 2, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl5E[i][0]);
    work->mdl5E[i][1] = Hu3DModelLink(work->mdl5E[0][0]);
    fn_1_5E88(work->mdl5E[i][1], v3, v1, 2, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl5E[i][1]);
    work->mdl6E[i] = Hu3DModelLink(work->mdl6E[0]);
    fn_1_5E88(work->mdl6E[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl6E[i], work->jmot[8]);
    work->mdl76[i][0] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][0], v0, v1, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][0], work->jmot[9]);
    work->mdl76[i][1] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][1], v3, v1, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][1], work->jmot[9]);
    work->mdl76[i][2] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][2], v3, v2, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][2], work->jmot[9]);
    work->mdl76[i][3] = Hu3DModelLink(work->mdl76[0][0]);
    fn_1_5E88(work->mdl76[i][3], v4, v2, 5, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdl76[i][3], work->jmot[9]);
    work->mdl96[i][0] = Hu3DModelLink(work->mdl96[0][0]);
    fn_1_5E88(work->mdl96[i][0], v0, v1, 3, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl96[i][0]);
    work->mdl96[i][1] = Hu3DModelLink(work->mdl96[0][0]);
    fn_1_5E88(work->mdl96[i][1], v3, v2, 3, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdl96[i][1]);
    work->mdlA6[i] = Hu3DModelLink(work->mdlA6[0]);
    fn_1_5E88(work->mdlA6[i], v0, v1, 2, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdlA6[i], work->jmot[10]);
    work->mdlAE[i] = Hu3DModelLink(work->mdlAE[0]);
    fn_1_5E88(work->mdlAE[i], v0, v1, 6, lbl_1_rodata_10[i]);
    Hu3DMotionSet(work->mdlAE[i], work->jmot[11]);
    Hu3DMotionSet(work->mdlAE[i], work->jmot[12]);
    work->mdlCE[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[22], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_5F2C(work->mdlCE[i], v0, v1, 7, lbl_1_rodata_10[i]);
    Hu3DMotionShapeSet(work->mdlCE[i], work->jmot[13]);
    work->mdlB6[i][0] = Hu3DModelLink(work->mdlB6[0][0]);
    fn_1_5E88(work->mdlB6[i][0], v0, v1, 1, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdlB6[i][0]);
    work->mdlB6[i][1] = Hu3DModelLink(work->mdlB6[0][1]);
    fn_1_5E88(work->mdlB6[i][1], v3, v2, 1, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdlB6[i][1]);
    work->mdlB6[i][2] = Hu3DModelLink(work->mdlB6[0][2]);
    fn_1_5E88(work->mdlB6[i][2], v4, v1, 1, lbl_1_rodata_10[i]);
    Hu3DModelShadowMapSet(work->mdlB6[i][2]);
    }
    fn_1_CAF0(work, 0);
    fn_1_CB60(work, 1);
    fn_1_CB60(work, 2);
    fn_1_CB60(work, 3);
}

void fn_1_5C40(M515Work *work) {
    s32 i;

    for (i = 0; i < 0x77; i++) {
        work->eff[i].prev = NULL;
        work->eff[i].next = &work->eff[i + 1];
        work->eff[i].func = NULL;
    }
    work->eff[i].prev = NULL;
    work->eff[i].next = NULL;
    work->eff[i].func = NULL;
    work->effActive = NULL;
    work->effFree = &work->eff[0];
}

M515Effect *fn_1_5CE4(M515Work *work) {
    M515Effect *eff = work->effFree;

    if (eff != 0) {
        work->effFree = eff->next;
        eff->mdl = -1;
        eff->mot = -1;
        eff->state = 0;
        eff->next = work->effActive;
        if (eff->next != 0) {
            eff->next->prev = eff;
        }
        work->effActive = eff;
    }
    return eff;
}

void fn_1_5D48(M515Work *work, M515Effect *eff) {
    if (eff != 0) {
        if (eff->prev != 0) {
            eff->prev->next = eff->next;
        } else {
            work->effActive = eff->next;
        }
        if (eff->next != 0) {
            eff->next->prev = eff->prev;
        }
        eff->prev = NULL;
        eff->next = work->effFree;
        eff->func = NULL;
        work->effFree = eff;
        eff = NULL;
    }
}

void fn_1_5DB0(M515Work *work) {
    M515Effect *eff;
    M515Effect *next;
    M515Effect *cur;

    eff = work->effActive;
    while (eff != 0) {
        next = eff->next;
        if (eff->func(eff) != 0) {
            cur = eff;
            if (cur != 0) {
                if (cur->prev != 0) {
                    cur->prev->next = cur->next;
                } else {
                    work->effActive = cur->next;
                }
                if (cur->next != 0) {
                    cur->next->prev = cur->prev;
                }
                cur->prev = NULL;
                cur->next = work->effFree;
                cur->func = NULL;
                work->effFree = cur;
                cur = NULL;
            }
        }
        eff = next;
    }
}

void fn_1_5E88(s16 mdl, Vec pos, Vec rot, s16 layer, u16 camBit) {
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, layer);
    Hu3DModelCameraSet(mdl, camBit);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
}

void fn_1_5F2C(s16 mdl, Vec pos, Vec rot, s16 layer, u16 camBit) {
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000080);
    Hu3DModelLayerSet(mdl, layer);
    Hu3DModelCameraSet(mdl, camBit);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
}

s32 fn_1_5FD0(M515Player *player) {
    float t;
    s32 done = 0;

    player->moveT++;
    if (player->moveT >= 15) {
        player->moveT = 15;
        player->posFrom = player->posTo;
        done = 1;
    }
    t = (float)player->moveT / 15.0f;
    player->pos.x = ((1.0f - t) * player->posFrom.x) + (t * player->posTo.x);
    player->pos.y = ((1.0f - t) * player->posFrom.y) + (t * player->posTo.y);
    player->pos.z = ((1.0f - t) * player->posFrom.z) + (t * player->posTo.z);
    return done;
}

void fn_1_60E8(M515Player *player, M515Cell *cell) {
    if (player->moveT == 15) {
        player->posTo = cell->pos;
        player->cur = cell;
        player->moveT = 0;
    }
}

s32 fn_1_611C(M515Player *player) {
    s32 done = 0;
    float rotTbl[4] = { 180.0f, 90.0f, 270.0f, 0.0f };
    float t;

    player->rotT++;
    if (player->rotT >= 5) {
        player->rotT = 5;
        player->dirFrom = player->dirTo;
        done = 1;
    }
    if (((player->dirFrom == 2) && (player->dirTo == 3)) || ((player->dirFrom == 3) && (player->dirTo == 2))) {
        rotTbl[3] += 360.0f;
    }
    if (player->side == 1) {
        if (((player->dirFrom == 0) && (player->dirTo == 3)) || ((player->dirFrom == 3) && (player->dirTo == 0))) {
            rotTbl[3] += 360.0f;
        }
    } else if (((player->dirFrom == 2) && (player->dirTo == 1)) || ((player->dirFrom == 1) && (player->dirTo == 2))) {
        rotTbl[1] += 360.0f;
    }
    t = (float)player->rotT / 5.0f;
    player->rot.y = ((1.0f - t) * rotTbl[player->dirFrom]) + (t * rotTbl[player->dirTo]);
    return done;
}

void fn_1_62FC(M515Player *player, s16 dir) {
    if (player->rotT == 5) {
        player->dirTo = dir;
        player->rotT = 0;
    }
}

void fn_1_6318(M515Player *player) {
    player->moveTimer = 0;
}

s32 fn_1_6324(M515Player *player, M515Work *work) {
    s32 done = 0;
    s16 dirTbl[4] = { 3, 2, 1, 0 };
    s16 dirTbl2[4][4] = { { 0, 2, 1, 3 }, { 1, 0, 3, 2 }, { 2, 3, 0, 1 }, { 3, 1, 2, 0 } };
    s16 pan[4] = { 48, 80, 48, 80 };
    M515Cell *target;
    M515Cell *beyond;
    M515Block *block;

    target = NULL;
    beyond = NULL;
    player->moveTimer++;
    if (player->moveTimer == 10) {
        switch (player->dirFrom) {
            case 0:
                target = player->cur->up;
                if ((target != 0) && (target->up != 0)) {
                    beyond = target->up;
                }
                break;
            case 1:
                target = player->cur->right;
                if ((target != 0) && (target->right != 0)) {
                    beyond = target->right;
                }
                break;
            case 2:
                target = player->cur->left;
                if ((target != 0) && (target->left != 0)) {
                    beyond = target->left;
                }
                break;
            case 3:
                target = player->cur->down;
                if ((target != 0) && (target->down != 0)) {
                    beyond = target->down;
                }
                break;
        }
        if ((target != 0) && (target->type == 2)) {
            if ((player->playerNo & 1) != 0) {
                HuAudFXPlayPan(0x6E2, pan[player->playerNo]);
            } else {
                HuAudFXPlayPan(0x6E1, pan[player->playerNo]);
            }
            omVibrate(player->playerNo, 12, 4, 2);
            CharModelHitCreate(player->charNo);
            block = target->block;
            if ((beyond != 0) && (beyond->type == 0)) {
                if (block != 0) {
                    block->from = target->pos;
                    block->to = beyond->pos;
                }
                beyond->type = target->type;
                target->type = 0;
                beyond->block = target->block;
                target->block = NULL;
            } else if (block != 0) {
                block->from = target->pos;
                block->to = target->pos;
            }
            if (block != 0) {
                block->mode = 1;
                block->mot = work->mot[dirTbl[dirTbl2[player->dirFrom][block->dir]]];
            }
        }
    }
    if (player->moveTimer == 25) {
        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
    }
    if (player->moveTimer > 29) {
        done = 1;
    }
    return done;
}

s16 fn_1_66D0(M515Player *player) {
    s32 result = 0;
    M515Cell *next;

    switch (player->input & 0xF) {
        case 0:
        case 3:
        case 5:
        case 6:
        case 7:
            break;
        case 1:
            result = 2;
            next = player->cur->up;
            if ((next != 0) && ((next->type == 0) || (next->type == 4))) {
                fn_1_60E8(player, next);
                if (next->type == 4) {
                    if (player->side == 2) {
                        result = 5;
                    } else {
                        player->func = fn_1_9DF8;
                        result = 4;
                    }
                } else {
                    result = 1;
                }
            }
            fn_1_62FC(player, 0);
            break;
        case 2:
            result = 2;
            next = player->cur->right;
            if ((next != 0) && ((next->type == 0) || (next->type == 4))) {
                fn_1_60E8(player, next);
                result = 1;
            }
            fn_1_62FC(player, 1);
            break;
        case 4:
            result = 2;
            next = player->cur->left;
            if ((next != 0) && ((next->type == 0) || (next->type == 4))) {
                fn_1_60E8(player, next);
                result = 1;
            }
            fn_1_62FC(player, 2);
            break;
        case 8:
            result = 2;
            next = player->cur->down;
            if ((next != 0) && ((next->type == 0) || (next->type == 4))) {
                fn_1_60E8(player, next);
                if (next->type == 4) {
                    if (player->side == 2) {
                        result = 5;
                    } else {
                        player->func = fn_1_9DF8;
                        result = 4;
                    }
                } else {
                    result = 1;
                }
            }
            fn_1_62FC(player, 3);
            break;
    }
    return result;
}

// NONMATCHING: branch layout of final if differs (beq/b vs bne)
void fn_1_6980(M515Player *player) {
    if (player->inputBuf > 0) {
        player->inputBuf--;
    }
    if ((player->input & 0x10) == 0x10) {
        player->inputBuf = 5;
    }
}

void fn_1_69B8(M515Player *player, M515Work *work) {
    float scale = 1.1f;
    s32 i;
    s32 j;

    i = 0;
    if (work->mdlDC < 0) {
        work->mdlDC = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_364[1], HU_MEMNUM_OVL, HEAP_MODEL));
        player->block[i].mdl = work->mdlDC;
        for (j = 0; j < 8; j++) {
            work->mot[j] = Hu3DJointMotion(work->mdlDC, HuDataSelHeapReadNum(lbl_1_data_3A8[j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DMotionSet(work->mdlDC, work->mot[4]);
    } else {
        player->block[i].mdl = Hu3DModelLink(work->mdlDC);
    }
    Hu3DModelAttrSet(player->block[i].mdl, 1);
    Hu3DModelAttrSet(player->block[i].mdl, 0x40000002);
    Hu3DModelLayerSet(player->block[i].mdl, 3);
    Hu3DModelPosSet(player->block[i].mdl, 0.0f, 1.0f, 0.0f);
    Hu3DModelRotSet(player->block[i].mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(player->block[i].mdl, lbl_1_rodata_10[player->playerNo]);
    Hu3DModelScaleSet(player->block[i].mdl, scale, scale, scale);
    player->block[i].mode = 0;
    player->block[i].phase = 45.0f * (float)(rand8() / 32);
    for (i++; i < 8; i++) {
        player->block[i].mdl = Hu3DModelLink(work->mdlDC);
        Hu3DModelAttrSet(player->block[i].mdl, 1);
        Hu3DModelAttrSet(player->block[i].mdl, 0x40000002);
        Hu3DModelLayerSet(player->block[i].mdl, 3);
        Hu3DModelPosSet(player->block[i].mdl, 0.0f, 1.0f, 0.0f);
        Hu3DModelRotSet(player->block[i].mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(player->block[i].mdl, lbl_1_rodata_10[player->playerNo]);
        Hu3DModelScaleSet(player->block[i].mdl, scale, scale, scale);
        player->block[i].mode = 0;
        player->block[i].phase = 45.0f * (float)(rand8() / 32);
    }
    i = 0;
    if (work->mdlDE < 0) {
        work->mdlDE = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_364[0], HU_MEMNUM_OVL, HEAP_MODEL));
        player->block[i].mdlShadow = work->mdlDE;
    } else {
        player->block[i].mdlShadow = Hu3DModelLink(work->mdlDE);
    }
    Hu3DModelAttrSet(player->block[i].mdlShadow, 1);
    Hu3DModelAttrSet(player->block[i].mdlShadow, 0x40000002);
    Hu3DModelLayerSet(player->block[i].mdlShadow, 2);
    Hu3DModelPosSet(player->block[i].mdlShadow, 0.0f, 0.5f, 0.0f);
    Hu3DModelRotSet(player->block[i].mdlShadow, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(player->block[i].mdlShadow, lbl_1_rodata_10[player->playerNo]);
    // ORIGINAL BUG: scales block[i].mdl instead of block[i].mdlShadow
    Hu3DModelScaleSet(player->block[i].mdl, scale, scale, scale);
    for (i++; i < 8; i++) {
        player->block[i].mdlShadow = Hu3DModelLink(work->mdlDE);
        Hu3DModelAttrSet(player->block[i].mdlShadow, 1);
        Hu3DModelAttrSet(player->block[i].mdlShadow, 0x40000002);
        Hu3DModelLayerSet(player->block[i].mdlShadow, 2);
        Hu3DModelPosSet(player->block[i].mdlShadow, 0.0f, 0.5f, 0.0f);
        Hu3DModelRotSet(player->block[i].mdlShadow, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(player->block[i].mdlShadow, lbl_1_rodata_10[player->playerNo]);
        Hu3DModelScaleSet(player->block[i].mdlShadow, scale, scale, scale);
    }
}

void fn_1_6FE8(M515Player *player) {
    float rotTbl[4] = { 180.0f, 90.0f, 270.0f, 0.0f };
    s32 i;
    s32 j;
    s32 k;

    player->blockNum = 0;
    for (i = 0, k = 0; i < 5; i++) {
        for (j = 0; j < 5; j++, k++) {
            if (player->cell[i][j].type == 2) {
                player->cell[i][j].block = &player->block[player->blockNum];
                player->blockNum++;
                player->cell[i][j].block->from = player->cell[i][j].pos;
                player->cell[i][j].block->to = player->cell[i][j].pos;
                player->cell[i][j].block->dir = rand8() / 64;
                Hu3DModelAttrReset(player->cell[i][j].block->mdl, 1);
                Hu3DModelPosSet(player->cell[i][j].block->mdl, player->cell[i][j].pos.x, 1.0f + player->cell[i][j].pos.y, player->cell[i][j].pos.z);
                Hu3DModelRotSet(player->cell[i][j].block->mdl, 0.0f, rotTbl[player->cell[i][j].block->dir], 0.0f);
                Hu3DModelAttrReset(player->cell[i][j].block->mdlShadow, 1);
                Hu3DModelPosSet(player->cell[i][j].block->mdlShadow, player->cell[i][j].pos.x, 0.5f + player->cell[i][j].pos.y, player->cell[i][j].pos.z);
            }
        }
    }
}

void fn_1_72E4(M515Player *player) {
    M515Work *work;
    s32 i;

    work = lbl_1_bss_4->data;
    for (i = 0; i < 8; i++) {
        Hu3DModelAttrSet(player->block[i].mdl, 1);
        Hu3DMotionSet(player->block[i].mdl, work->mot[4]);
        Hu3DMotionTimeSet(player->block[i].mdl, 0.0f);
        Hu3DModelAttrSet(player->block[i].mdl, 0x40000002);
        Hu3DModelAttrSet(player->block[i].mdlShadow, 1);
    }
}

void fn_1_73B0(M515Player *player, s32 layer) {
    M515Work *work;
    M515PieceDef *def;
    float rotOff;
    s32 pos;
    s32 idx;
    s32 i;
    s32 z;
    s32 x;

    work = lbl_1_bss_4->data;
    if (layer == 0) {
        def = lbl_1_data_110C[work->rnd[layer]];
        rotOff = 0.0f;
    } else if (layer == 1) {
        def = lbl_1_data_1134[work->rnd[layer]];
        rotOff = 180.0f;
    } else {
        def = lbl_1_data_115C[work->rnd[layer]];
        rotOff = 0.0f;
    }
    for (i = 0; i < 25; i++, def++) {
        if (def->id < 0) {
            break;
        }
        idx = def->id - 1;
        if (work->pieceMdl[idx] < 0) {
            work->pieceMdl[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_320[idx], HU_MEMNUM_OVL, HEAP_MODEL));
            player->pieceMdl[layer][i] = work->pieceMdl[idx];
        } else {
            player->pieceMdl[layer][i] = Hu3DModelLink(work->pieceMdl[idx]);
        }
        if (layer == 1) {
            pos = 24 - def->pos;
        } else {
            pos = def->pos;
        }
        z = pos / 5;
        x = pos % 5;
        Hu3DModelAttrSet(player->pieceMdl[layer][i], 1);
        Hu3DModelAttrSet(player->pieceMdl[layer][i], 0x40000002);
        Hu3DModelLayerSet(player->pieceMdl[layer][i], 1);
        Hu3DModelPosSet(player->pieceMdl[layer][i], (150.0f * (float)x) - 300.0f, 400.0f * (float)layer, (150.0f * (float)z) - 300.0f);
        Hu3DModelRotSet(player->pieceMdl[layer][i], 0.0f, def->rot + rotOff, 0.0f);
        Hu3DModelCameraSet(player->pieceMdl[layer][i], lbl_1_rodata_10[player->playerNo]);
    }
    for (; i < 25; i++) {
        player->pieceMdl[layer][i] = -1;
    }
}

void fn_1_7768(M515Player *player, s32 layer) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (player->pieceMdl[layer][i] >= 0) {
            Hu3DModelAttrReset(player->pieceMdl[layer][i], 1);
        }
    }
}

void fn_1_77F0(M515Player *player, s32 layer) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (player->pieceMdl[layer][i] >= 0) {
            Hu3DModelAttrSet(player->pieceMdl[layer][i], 1);
        }
    }
}

s16 fn_1_7878(M515Player *player) {
    s16 done = 0;
    M515Work *work = lbl_1_bss_4->data;

    if ((player->func != 0) && (player->func(player->hud, player) != 0)) {
        if (work->unkCAC == 0) {
            player->func = NULL;
            done = 1;
        } else {
            player->func = fn_1_B0B8;
            player->hud->mode = 0;
        }
    }
    return done;
}

u16 fn_1_7924(M515Player *player) {
    float x;
    float y;
    float ang;
    float ay;
    float ax;
    float sum;
    u16 r = 0;

    x = (float)HuPadStkX[player->padNo];
    y = (float)HuPadStkY[player->padNo];
    if (player->side == 1) {
        x *= -1.0f;
        y *= -1.0f;
    }
    ang = (float)(180.0 * (atan2(x, y) / 3.141592653589793));
    if (y < 0.0f) {
        ay = -y;
    } else {
        ay = y;
    }
    if (x < 0.0f) {
        ax = -x;
    } else {
        ax = x;
    }
    sum = ax + ay;
    if (sum > 32.0f) {
        if ((ang >= -30.0f) && (ang < 60.0f)) {
            r = 1;
        } else if ((ang >= 60.0) && (ang < 150.0f)) {
            r = 2;
        } else if ((ang >= -120.0f) && (ang < -30.0f)) {
            r = 4;
        } else {
            r = 8;
        }
    }
    if ((HuPadBtnDown[player->padNo] & 0x800) != 0) {
        player->inputBuf = 0;
        r = 0x20;
    } else if ((HuPadBtnDown[player->padNo] & 0x200) != 0) {
        r |= 0x10;
    }
    return r;
}

// NONMATCHING: float temp in case 3 (constant load order)
void fn_1_7BE8(M515Block *block, M515Work *work) {
    Vec pos;
    float t;

    switch (block->mode) {
        case 0:
            break;
        case 1:
            block->timer = 0;
            Hu3DMotionSet(block->mdl, block->mot);
            Hu3DModelAttrSet(block->mdl, 0x40000001);
            Hu3DModelAttrReset(block->mdl, 0x40000002);
            block->mode++;
        case 2:
            block->timer++;
            if (block->timer >= 2) {
                block->mode++;
            }
            break;
        case 3:
            block->timer++;
            if (block->timer >= 10) {
                block->mode++;
            }
            t = (float)block->timer - 2.0f;
            t *= 0.125f;
            pos.x = ((1.0f - t) * block->from.x) + (t * block->to.x);
            pos.y = 1.0f + block->to.y;
            pos.z = ((1.0f - t) * block->from.z) + (t * block->to.z);
            Hu3DModelPosSet(block->mdl, pos.x, pos.y, pos.z);
            pos.y = 0.5f + block->to.y;
            Hu3DModelPosSet(block->mdlShadow, pos.x, pos.y, pos.z);
            return;
        case 4:
            block->timer++;
            if (block->timer >= 20) {
                Hu3DMotionShiftSet(block->mdl, work->mot[7], 0.0f, 3.0f, 0x40000001);
                block->mode++;
                return;
            }
            break;
        case 5:
            block->timer++;
            if (block->timer >= 100) {
                Hu3DModelAttrSet(block->mdl, 0x40000002);
            }
            break;
    }
}

void fn_1_7E5C(M515Camera *cam, s16 playerNo) {
    M515CamPose *pose;

    if (playerNo == 0) {
        pose = &lbl_1_data_28[0];
    } else {
        pose = &lbl_1_data_28[1];
    }
    cam->pose.rotX = pose->rotX;
    cam->pose.rotY = pose->rotY;
    cam->pose.dist = pose->dist;
    cam->pose.center.x = pose->center.x;
    cam->pose.center.y = pose->center.y;
    cam->pose.center.z = pose->center.z;
    cam->mode = 0;
    cam->timer = 0;
    cam->playerNo = playerNo;
    cam->unk2C = 0;
}

void fn_1_7EE0(M515Camera *cam) {
    float x;
    float y;
    float z;

    if (cam->pose.rotX > 360.0f) {
        cam->pose.rotX -= 360.0f;
    }
    if (cam->pose.rotX < 0.0f) {
        cam->pose.rotX += 360.0f;
    }
    if (cam->pose.rotY > 360.0f) {
        cam->pose.rotY -= 360.0f;
    }
    if (cam->pose.rotY < 0.0f) {
        cam->pose.rotY += 360.0f;
    }
    x = cam->pose.center.x + ((0.5f * cam->pose.dist) * cos((3.141592653589793 * cam->pose.rotY) / 180.0) * cos((3.141592653589793 * cam->pose.rotX) / 180.0));
    y = cam->pose.center.y + ((0.5f * cam->pose.dist) * sin((3.141592653589793 * cam->pose.rotY) / 180.0));
    z = cam->pose.center.z + ((0.5f * cam->pose.dist) * cos((3.141592653589793 * cam->pose.rotY) / 180.0) * sin((3.141592653589793 * cam->pose.rotX) / 180.0));
    Hu3DCameraPosSet(lbl_1_rodata_10[cam->playerNo], x, y, z, 0.0f, 1.0f, 0.0f, cam->pose.center.x, cam->pose.center.y, cam->pose.center.z);
#ifdef TARGET_PC
    if (cam->pose.dist > 4000.0f) {
        /* 16:9: the opening looks at the door from the front and saw past both ends of that wall: a little closer there, back to 15 degrees on the way up (40) */
        float k = cam->pose.rotY < 40.0f ? (40.0f - cam->pose.rotY) / 30.0f : 0.0f;
        Hu3DCameraPerspectiveSet(lbl_1_rodata_10[cam->playerNo], PortWsActive() ? 15.0f / (1.0f + 0.14f * k) : 15.0f, 20.0f, 12000.0f, 1.17f);
    }
#endif
}

void fn_1_81A8(M515Camera *cam, M515Player *player) {
    float x;

    if (player->side == 1) {
        if (player->pos.x > 150.0f) {
            x = player->pos.x - 150.0f;
        } else if (player->pos.x < -150.0f) {
            x = 0.5f * (150.0f + player->pos.x);
        } else {
            x = 0.0f;
        }
    } else if (player->pos.x > 150.0f) {
        x = 0.5f * (player->pos.x - 150.0f);
    } else if (player->pos.x < -150.0f) {
        x = 150.0f + player->pos.x;
    } else {
        x = 0.0f;
    }
    if (player->side == 1) {
        cam->pose.center.x = x - 25.0f;
    } else {
        cam->pose.center.x = 25.0f + x;
    }
    if (player->pos.z > 150.0f) {
        x = player->pos.z - 150.0f;
    } else if (player->pos.z < -150.0f) {
        x = 150.0f + player->pos.z;
    } else {
        x = 0.0f;
    }
    if (x > 150.0f) {
        x = 150.0f;
    }
    if (x < -150.0f) {
        x = -150.0f;
    }
    if (player->side == 1) {
        cam->pose.center.z = 75.0f + x;
        return;
    }
    cam->pose.center.z = x - 75.0f;
}

s32 fn_1_83E8(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer == 55) {
                fn_1_BE78(work, work->mdl16[cam->playerNo], 0);
                fn_1_BF24(work, work->mdl26[cam->playerNo], 1);
            }
            if (cam->timer >= 120) {
                fn_1_BE78(work, work->mdl96[cam->playerNo][0], 0);
                fn_1_BE78(work, work->mdl76[cam->playerNo][0], 0);
                fn_1_BE78(work, work->mdl76[cam->playerNo][1], 0);
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 120.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[0].rotX * t2) + (lbl_1_data_28[1].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[0].rotY * t2) + (lbl_1_data_28[1].rotY * t);
            cam->pose.dist = (lbl_1_data_28[0].dist * t2) + (lbl_1_data_28[1].dist * t);
            cam->pose.center.x = (lbl_1_data_28[0].center.x * t2) + (lbl_1_data_28[1].center.x * t);
            cam->pose.center.y = (lbl_1_data_28[0].center.y * t2) + (lbl_1_data_28[1].center.y * t);
            cam->pose.center.z = (lbl_1_data_28[0].center.z * t2) + (lbl_1_data_28[1].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_86F4(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->save = cam->pose.center;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 70) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 70.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[1].rotX * t2) + (lbl_1_data_28[2].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[1].rotY * t2) + (lbl_1_data_28[2].rotY * t);
            cam->pose.dist = (lbl_1_data_28[1].dist * t2) + (lbl_1_data_28[2].dist * t);
            cam->pose.center.x = (cam->save.x * t2) + (lbl_1_data_28[2].center.x * t);
            cam->pose.center.y = (cam->save.y * t2) + (lbl_1_data_28[2].center.y * t);
            cam->pose.center.z = (cam->save.z * t2) + (lbl_1_data_28[2].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_8964(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 100) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 100.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[2].rotX * t2) + (lbl_1_data_28[3].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[2].rotY * t2) + (lbl_1_data_28[3].rotY * t);
            cam->pose.dist = (lbl_1_data_28[2].dist * t2) + (lbl_1_data_28[3].dist * t);
            cam->pose.center.x = (lbl_1_data_28[2].center.x * t2) + (lbl_1_data_28[3].center.x * t);
            cam->pose.center.y = (lbl_1_data_28[2].center.y * t2) + (lbl_1_data_28[3].center.y * t);
            cam->pose.center.z = (lbl_1_data_28[2].center.z * t2) + (lbl_1_data_28[3].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_8BD4(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 45) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 45.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[3].rotX * t2) + (lbl_1_data_28[4].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[3].rotY * t2) + (lbl_1_data_28[4].rotY * t);
            cam->pose.dist = (lbl_1_data_28[3].dist * t2) + (lbl_1_data_28[4].dist * t);
            cam->pose.center.x = (lbl_1_data_28[3].center.x * t2) + (lbl_1_data_28[4].center.x * t);
            cam->pose.center.y = (lbl_1_data_28[3].center.y * t2) + (lbl_1_data_28[4].center.y * t);
            cam->pose.center.z = (lbl_1_data_28[3].center.z * t2) + (lbl_1_data_28[4].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_8E44(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->save = cam->pose.center;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 70) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 70.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[4].rotX * t2) + (lbl_1_data_28[5].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[4].rotY * t2) + (lbl_1_data_28[5].rotY * t);
            cam->pose.dist = (lbl_1_data_28[4].dist * t2) + (lbl_1_data_28[5].dist * t);
            cam->pose.center.x = (cam->save.x * t2) + (lbl_1_data_28[5].center.x * t);
            cam->pose.center.y = (cam->save.y * t2) + (lbl_1_data_28[5].center.y * t);
            cam->pose.center.z = (cam->save.z * t2) + (lbl_1_data_28[5].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_90B4(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 100) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 100.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[5].rotX * t2) + (lbl_1_data_28[6].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[5].rotY * t2) + (lbl_1_data_28[6].rotY * t);
            cam->pose.dist = (lbl_1_data_28[5].dist * t2) + (lbl_1_data_28[6].dist * t);
            cam->pose.center.x = (lbl_1_data_28[5].center.x * t2) + (lbl_1_data_28[6].center.x * t);
            cam->pose.center.y = (lbl_1_data_28[5].center.y * t2) + (lbl_1_data_28[6].center.y * t);
            cam->pose.center.z = (lbl_1_data_28[5].center.z * t2) + (lbl_1_data_28[6].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_9324(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 45) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 45.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[6].rotX * t2) + (lbl_1_data_28[7].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[6].rotY * t2) + (lbl_1_data_28[7].rotY * t);
            cam->pose.dist = (lbl_1_data_28[6].dist * t2) + (lbl_1_data_28[7].dist * t);
            cam->pose.center.x = (lbl_1_data_28[6].center.x * t2) + (lbl_1_data_28[7].center.x * t);
            cam->pose.center.y = (lbl_1_data_28[6].center.y * t2) + (lbl_1_data_28[7].center.y * t);
            cam->pose.center.z = (lbl_1_data_28[6].center.z * t2) + (lbl_1_data_28[7].center.z * t);
            break;
    }
    return done;
}

s32 fn_1_9594(M515Camera *cam) {
    M515Work *work;
    float t;
    float t2;
    float frac;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    switch (cam->mode) {
        case 0:
            cam->timer = 0;
            cam->save = cam->pose.center;
            cam->mode++;
        case 1:
            cam->timer++;
            if (cam->timer >= 80) {
                cam->mode = 0;
                done = 1;
            }
            frac = (float)cam->timer / 80.0f;
            t = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * frac)) / 180.0)));
            t2 = 1.0f - t;
            cam->pose.rotX = (lbl_1_data_28[7].rotX * t2) + (lbl_1_data_28[8].rotX * t);
            cam->pose.rotY = (lbl_1_data_28[7].rotY * t2) + (lbl_1_data_28[8].rotY * t);
            cam->pose.dist = (lbl_1_data_28[7].dist * t2) + (lbl_1_data_28[8].dist * t);
            cam->pose.center.x = (cam->save.x * t2) + (lbl_1_data_28[8].center.x * t);
            cam->pose.center.y = (cam->save.y * t2) + (lbl_1_data_28[8].center.y * t);
            cam->pose.center.z = (cam->save.z * t2) + (lbl_1_data_28[8].center.z * t);
            break;
    }
    return done;
}

void fn_1_9804(M515Hud *hud, M515Camera *cam, s32 playerNo) {
    hud->timer = 0;
    hud->mode = 0;
    hud->cam = cam;
    hud->playerNo = playerNo;
    hud->camFunc = NULL;
}

void fn_1_9828(M515Screen *screen) {
    screen->spr0 = espEntry(0x490043, 10, 0);
    espDrawNoSet(screen->spr0, 0);
    espPosSet(screen->spr0, 576.0f, 240.0f);
    espAttrSet(screen->spr0, 1);
    screen->spr1 = espEntry(0x490044, 10, 0);
    espDrawNoSet(screen->spr1, 0);
    espPosSet(screen->spr1, 576.0f, 240.0f);
    espAttrSet(screen->spr1, 1);
    screen->splitX = 640.0f;
    screen->splitY = 480.0f;
    screen->unkC = 0.0f;
}

void fn_1_9920(M515Screen *screen) {
    espKill(screen->spr0);
    espKill(screen->spr1);
}

void fn_1_9958(M515Screen *screen) {
    float tbl1[4] = { 8.0f, -8.0f, 8.0f, -8.0f };
    float tbl2[4] = { 20.0f, 20.0f, -20.0f, -20.0f };
    float sx = screen->splitX;
    float sy = screen->splitY;
    s32 spA = 8;
    s32 spB = 20;
    float spC = 8.0f;
    float spD = 20.0f;
    s32 i;

    i = 0;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], 0.0f, 0.0f, 16.0f + sx, 40.0f + sy, 0.0f, 1.0f);
    i++;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], sx - 16.0f, 0.0f, 16.0f + (640.0f - sx), 40.0f + sy, 0.0f, 1.0f);
    i++;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], 0.0f, sy - 40.0f, 16.0f + sx, 40.0f + (480.0f - sy), 0.0f, 1.0f);
    i++;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], sx - 16.0f, sy - 40.0f, 16.0f + (640.0f - sx), 40.0f + (480.0f - sy), 0.0f, 1.0f);
    i = 0;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], 0, 0, sx, sy);
    i++;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], sx, 0, 640.0f - sx, sy);
    i++;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], 0, sy, sx, 480.0f - sy);
    i++;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], sx, sy, 640.0f - sx, 480.0f - sy);
    espPosSet(screen->spr0, 576.0f * (sx / 640.0f), 240.0f);
    espPosSet(screen->spr1, 288.0f, 480.0f * (sy / 480.0f));
}

// NONMATCHING: scratch register allocation differs (logic identical)
s32 fn_1_9DF8(M515Hud *hud, M515Player *player) {
    s32 done = 0;
    float tbl[4] = { -450.0f, -600.0f, -750.0f, -900.0f };
    s16 pan[4] = { 48, 80, 48, 80 };
    M515Work *work;
    M515Work *work2;
    float f;
    float t;
    s32 i;
    s32 j;
    s32 k;

    work = lbl_1_bss_4->data;
    player->input = 0;
    switch (hud->mode) {
        case 0:
            hud->timer = 0;
            player->rotT = 0;
            if (player->side == 0) {
                player->dirTo = 0;
                hud->camFunc = fn_1_86F4;
                player->posTo.z = tbl[0];
                player->posTo.y = 25.0f;
                fn_1_BF24(work, work->mdl16[player->playerNo], 1);
            } else {
                player->dirTo = 3;
                hud->camFunc = fn_1_8E44;
                player->posTo.z = -tbl[0];
                player->posTo.y = 425.0f;
                fn_1_BF24(work, work->mdl36[player->playerNo], 1);
                fn_1_BE78(work, work->mdl26[player->playerNo], 0);
                fn_1_BE78(work, work->mdl76[player->playerNo][3], 0);
                fn_1_BE78(work, work->mdl96[player->playerNo][0], 0);
            }
            player->moveT = 0;
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 5.0f, 0x40000001);
            hud->mode++;
        case 1:
            hud->timer++;
            if (hud->timer >= 15) {
                hud->mode++;
            }
            break;
        case 2:
            if (player->side == 0) {
                player->posTo.z = tbl[1];
            } else {
                player->posTo.z = -tbl[1];
            }
            player->moveT = 0;
            hud->timer = 0;
            hud->mode++;
        case 3:
            hud->timer++;
            if (hud->timer >= 15) {
                hud->mode++;
            }
            break;
        case 4:
            if (player->side == 0) {
                Hu3DModelAttrReset(work->mdl76[player->playerNo][0], 0x40000002);
                player->posTo.z = tbl[2];
            } else {
                Hu3DModelAttrReset(work->mdl76[player->playerNo][2], 0x40000002);
                player->posTo.z = -tbl[2];
            }
            if ((player->playerNo & 1) != 0) {
                HuAudFXPlayPan(0x6E6, pan[player->playerNo]);
            } else {
                HuAudFXPlayPan(0x6E5, pan[player->playerNo]);
            }
            player->moveT = 0;
            hud->timer = 0;
            hud->mode++;
        case 5:
            hud->timer++;
            if (hud->timer >= 15) {
                if (player->side == 0) {
                    fn_1_BE78(work, work->mdlE[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl3E[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl46[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl4E[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl56[player->playerNo], 1);
                    fn_1_BE78(work, work->mdlAE[player->playerNo], 0);
                    Hu3DModelAttrReset(work->mdl76[player->playerNo][0], 0x40000002);
                } else {
                    fn_1_BE78(work, work->mdlE[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl2E[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl56[player->playerNo], 1);
                    fn_1_BE78(work, work->mdl6E[player->playerNo], 1);
                    Hu3DModelAttrReset(work->mdl76[player->playerNo][2], 0x40000002);
                }
                hud->mode++;
            }
            break;
        case 6:
            if (player->side == 0) {
                player->posTo.z = tbl[3];
            } else {
                player->posTo.z = -tbl[3];
            }
            player->moveT = 0;
            hud->timer = 0;
            hud->mode++;
        case 7:
            hud->timer++;
            if (hud->timer >= 15) {
                if (player->side == 0) {
                    fn_1_BE78(work, work->mdl16[player->playerNo], 1);
                    Hu3DModelAttrSet(work->mdl76[player->playerNo][0], 0x40000004);
                    Hu3DModelAttrReset(work->mdl76[player->playerNo][0], 0x40000002);
                    for (i = 0; i < 25; i++) {
                        if (player->pieceMdl[0][i] >= 0) {
                            Hu3DModelAttrSet(player->pieceMdl[0][i], 1);
                        }
                    }
                } else {
                    fn_1_BE78(work, work->mdl36[player->playerNo], 1);
                    Hu3DModelAttrSet(work->mdl76[player->playerNo][2], 0x40000004);
                    Hu3DModelAttrReset(work->mdl76[player->playerNo][2], 0x40000002);
                    for (j = 0; j < 25; j++) {
                        if (M515_PMDL(player, 1, j) >= 0) {
                            Hu3DModelAttrSet(M515_PMDL(player, 1, j), 1);
                        }
                    }
                }
                work2 = lbl_1_bss_4->data;
                for (k = 0; k < 8; k++) {
                    Hu3DModelAttrSet(player->block[k].mdl, 1);
                    Hu3DMotionSet(player->block[k].mdl, work2->mot[4]);
                    Hu3DMotionTimeSet(player->block[k].mdl, 0.0f);
                    Hu3DModelAttrSet(player->block[k].mdl, 0x40000002);
                    Hu3DModelAttrSet(player->block[k].mdlShadow, 1);
                }
                hud->mode++;
            }
            break;
        case 8:
            player->rotT = 0;
            hud->timer = 0;
            if (player->side == 0) {
                player->dirTo = 1;
            } else {
                player->dirTo = 2;
            }
            hud->mode++;
        case 9:
            if (player->side == 0) {
                if ((player->dirFrom == 1) && (player->rotT == 5)) {
                    if ((player->obj->mtnId[0] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[0] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                    }
                    player->dirTo = 3;
                    player->rotT = 0;
                }
            } else if ((player->dirFrom == 2) && (player->rotT == 5)) {
                if ((player->obj->mtnId[0] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[0] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                }
                player->dirTo = 0;
                player->rotT = 0;
            }
            hud->timer++;
            if (hud->timer >= 10) {
                hud->mode++;
            }
            break;
        case 10:
            if (hud->camFunc == (void *)0) {
                hud->timer = 0;
                hud->mode++;
                if (player->side == 0) {
                    hud->camFunc = fn_1_8964;
                } else {
                    hud->camFunc = fn_1_90B4;
                }
                if ((player->playerNo & 1) != 0) {
                    HuAudFXPlayPan(0x6E4, pan[player->playerNo]);
                } else {
                    HuAudFXPlayPan(0x6E3, pan[player->playerNo]);
                }
                omVibrate(player->playerNo, 15, 6, 6);
            }
            break;
        case 11:
            hud->timer++;
            if (hud->timer == 5) {
                if (player->side == 0) {
                    fn_1_BE78(work, work->mdl26[player->playerNo], 0);
                    fn_1_BE78(work, work->mdl2E[player->playerNo], 0);
                    fn_1_BE78(work, work->mdl36[player->playerNo], 0);
                    fn_1_BE78(work, work->mdlB6[player->playerNo][1], 0);
                    fn_1_BE78(work, work->mdl5E[player->playerNo][0], 0);
                    fn_1_BE78(work, work->mdl76[player->playerNo][2], 0);
                    fn_1_BE78(work, work->mdl76[player->playerNo][3], 0);
                    fn_1_BE78(work, work->mdl96[player->playerNo][1], 0);
                    fn_1_BF24(work, work->mdlB6[player->playerNo][0], 0);
                    Hu3DModelLayerSet(work->mdl3E[player->playerNo], 2);
                } else {
                    fn_1_BE78(work, work->mdl46[player->playerNo], 0);
                    fn_1_BE78(work, work->mdl4E[player->playerNo], 0);
                    fn_1_BE78(work, work->mdlB6[player->playerNo][2], 0);
                    fn_1_BE78(work, work->mdl5E[player->playerNo][1], 0);
                    fn_1_BF24(work, work->mdlB6[player->playerNo][1], 0);
                }
            }
            if (hud->timer == 85) {
                omVibrate(player->playerNo, 15, 6, 6);
            }
            if (hud->timer >= 100) {
                if (player->side == 1) {
                    fn_1_BF24(work, work->mdl5E[player->playerNo][0], 0);
                    fn_1_BF24(work, work->mdl96[player->playerNo][0], 0);
                    fn_1_BF24(work, work->mdlA6[player->playerNo], 0);
                }
                hud->mode = 18;
            }
            t = (float)hud->timer / 100.0f;
            f = fn_1_BD10(work->mdl96[player->playerNo][player->side], player->side, t);
            player->posFrom.y = 25.0f + f;
            player->posTo.y = 25.0f + f;
            break;
        case 12:
            player->side++;
            if (player->side == 1) {
                hud->camFunc = fn_1_8BD4;
                player->posTo.z = tbl[2];
                player->posTo.y = 425.0f;
            } else {
                hud->camFunc = fn_1_9324;
                player->posTo.z = -tbl[2];
                player->posTo.y = 825.0f;
            }
            fn_1_C2B0(player);
            player->moveT = 0;
            hud->timer = 0;
            if ((player->obj->mtnId[2] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[2] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 5.0f, 0x40000001);
            }
            hud->mode++;
        case 13:
            hud->timer++;
            if (hud->timer == 10) {
                if (player->side == 1) {
                    fn_1_BF24(work, work->mdlE[player->playerNo], 0);
                    fn_1_BF24(work, work->mdl26[player->playerNo], 0);
                    fn_1_BF24(work, work->mdl2E[player->playerNo], 1);
                    fn_1_BF24(work, work->mdl46[player->playerNo], 0);
                    fn_1_BF24(work, work->mdl4E[player->playerNo], 1);
                    fn_1_BF24(work, work->mdl56[player->playerNo], 1);
                    fn_1_BF24(work, work->mdl76[player->playerNo][3], 0);
                    Hu3DMotionSet(work->mdlAE[player->playerNo], work->jmot[12]);
                    fn_1_BF24(work, work->mdlAE[player->playerNo], 1);
                } else {
                    fn_1_BF24(work, work->mdl16[player->playerNo], 0);
                    fn_1_BF24(work, work->mdl46[player->playerNo], 1);
                    fn_1_BF24(work, work->mdl76[player->playerNo][1], 0);
                    fn_1_BE78(work, work->mdlAE[player->playerNo], 0);
                }
            }
            if (hud->timer >= 15) {
                if (player->side == 1) {
                    Hu3DModelAttrSet(work->mdl76[player->playerNo][1], 0x40000004);
                    Hu3DModelAttrReset(work->mdl76[player->playerNo][1], 0x40000002);
                } else {
                    Hu3DModelAttrSet(work->mdl76[player->playerNo][3], 0x40000004);
                    Hu3DModelAttrReset(work->mdl76[player->playerNo][3], 0x40000002);
                }
                hud->mode++;
            }
            break;
        case 14:
            if (player->side == 1) {
                player->posTo.z = tbl[1];
            } else {
                player->posTo.z = -tbl[1];
            }
            player->moveT = 0;
            hud->timer = 0;
            hud->mode++;
        case 15:
            hud->timer++;
            if ((hud->timer == 5) && (player->side == 2)) {
                fn_1_BF24(work, work->mdl6E[player->playerNo], 1);
                Hu3DModelLayerSet(work->mdl3E[player->playerNo], 6);
            }
            if (hud->timer >= 15) {
                hud->mode++;
            }
            break;
        case 16:
            if (player->side == 1) {
                player->posTo.z = tbl[0];
            } else {
                player->posTo.z = -tbl[0];
            }
            player->moveT = 0;
            hud->timer = 0;
            hud->mode++;
        case 17:
            hud->timer++;
            if (hud->timer >= 15) {
                if (player->side == 1) {
                    fn_1_BF24(work, work->mdl76[player->playerNo][0], 0);
                } else {
                    fn_1_BF24(work, work->mdl1E[player->playerNo], 0);
                    fn_1_BF24(work, work->mdl2E[player->playerNo], 0);
                    fn_1_BF24(work, work->mdl76[player->playerNo][2], 0);
                    fn_1_BF24(work, work->mdl26[player->playerNo], 0);
                }
                hud->mode = 0;
                done = 1;
            }
            break;
        case 18:
            if (player->side == 0) {
                Hu3DModelAttrReset(work->mdl76[player->playerNo][1], 0x40000002);
            } else {
                Hu3DModelAttrReset(work->mdl76[player->playerNo][3], 0x40000002);
            }
            if ((player->playerNo & 1) != 0) {
                HuAudFXPlayPan(0x6E6, pan[player->playerNo]);
            } else {
                HuAudFXPlayPan(0x6E5, pan[player->playerNo]);
            }
            hud->timer = 0;
            hud->mode++;
        case 19:
            hud->timer++;
            if (hud->timer >= 10) {
                hud->mode = 12;
            }
            break;
    }
    if ((hud->camFunc != 0) && (hud->camFunc(hud->cam) != 0)) {
        hud->camFunc = NULL;
    }
    return done;
}

s32 fn_1_B0B8(M515Hud *hud, M515Player *player) {
    s32 done = 0;
    M515Work *work;
    HU3DMODEL *model;
    s32 i;

    work = lbl_1_bss_4->data;
    switch (hud->mode) {
        case 0:
            if (player->state == 3) {
                if (fn_1_6324(player, work) != 0) {
                    hud->mode++;
                }
            } else {
                s32 moved = fn_1_5FD0(player);
                s32 rotated = fn_1_611C(player);

                if ((moved != 0) && (rotated != 0)) {
                    hud->mode++;
                }
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            }
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            break;
        case 1:
            if ((player->obj->mtnId[0] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[0] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            }
            break;
    }
    if ((Hu3DModelAttrGet(work->mdlCE[player->playerNo]) & 1) == 0) {
        model = &Hu3DData[work->mdlCE[player->playerNo]];
        if (model->motShapeWork.time >= model->motShapeWork.end) {
            model->motShapeWork.time = model->motShapeWork.end;
            Hu3DModelAttrSet(work->mdlCE[player->playerNo], 1);
        }
    }
    for (i = 0; i < player->blockNum; i++) {
        fn_1_7BE8(&player->block[i], work);
    }
    return done;
}

s32 fn_1_B5D8(M515Hud *hud, M515Player *player) {
    s32 done = 0;
    M515Work *work;
    s32 i;

    work = lbl_1_bss_4->data;
    switch (hud->mode) {
        case 0:
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[2], 0.0f, 5.0f, 0x40000001);
            hud->mode++;
        case 1: {
            s32 moved = fn_1_5FD0(player);
            s32 rotated = fn_1_611C(player);

            if ((moved != 0) && (rotated != 0)) {
                if ((player->obj->mtnId[0] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[0] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                    Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                }
                hud->mode++;
            }
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            break;
        }
        case 2:
            break;
    }
    for (i = 0; i < player->blockNum; i++) {
        fn_1_7BE8(&player->block[i], work);
    }
    return done;
}

s32 fn_1_BA64(M515Hud *hud, M515Player *player) {
    float t;
    M515Work *work;
    s32 i;

    work = lbl_1_bss_4->data;
    switch (hud->mode) {
        case 2:
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[1], 0.0f, 5.0f, 0x40000001);
            player->posTo.z = -900.0f;
            hud->camFunc = fn_1_9594;
            hud->timer = 0;
            hud->mode++;
        case 3:
            hud->timer++;
            if (hud->timer >= 135) {
                hud->mode++;
            }
            if (hud->timer == 50) {
                Hu3DMotionSet(work->mdlAE[player->playerNo], work->jmot[11]);
                Hu3DMotionTimeSet(work->mdlAE[player->playerNo], 0.0f);
                Hu3DModelAttrReset(work->mdlAE[player->playerNo], 0x40000002);
            }
            t = (float)hud->timer / 135.0f;
            player->pos.x = ((1.0f - t) * player->posFrom.x) + (t * player->posTo.x);
            player->pos.y = ((1.0f - t) * player->posFrom.y) + (t * player->posTo.y);
            player->pos.z = ((1.0f - t) * player->posFrom.z) + (t * player->posTo.z);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            break;
        case 4:
            break;
    }
    for (i = 0; i < player->blockNum; i++) {
        fn_1_7BE8(&player->block[i], work);
    }
    if ((hud->camFunc != 0) && (hud->camFunc(hud->cam) != 0)) {
        hud->camFunc = NULL;
    }
    return 0;
}

float fn_1_BD10(s16 mdl, s32 side, float t) {
    float tbl1[2] = { 0.0f, 400.0f };
    float tbl2[2] = { 400.0f, 800.0f };
    float f;
    float y;

    f = 1.0 - (0.5 + (0.5 * cos((3.141592653589793 * (180.0f * t)) / 180.0)));
    if (f > 1.0f) {
        f = 1.0f;
    }
    y = ((1.0f - f) * tbl1[side]) + (f * tbl2[side]);
    Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
    return y;
}

void fn_1_BE78(M515Work *work, s16 mdl, s16 arg) {
    M515Effect *eff;

    eff = fn_1_5CE4(work);
    if (eff != 0) {
        if (arg != 0) {
            eff->func = fn_1_BFD0;
        } else {
            eff->func = fn_1_C0D0;
        }
        eff->mdl = mdl;
    }
}

void fn_1_BF24(M515Work *work, s16 mdl, s16 arg) {
    M515Effect *eff;

    eff = fn_1_5CE4(work);
    if (eff != 0) {
        if (arg != 0) {
            eff->func = fn_1_C150;
        } else {
            eff->func = fn_1_C26C;
        }
        eff->mdl = mdl;
    }
}

s32 fn_1_BFD0(M515Effect *eff) {
    s32 done = 0;

    switch (eff->state) {
        case 0:
            if (eff->mdl >= 0) {
                Hu3DModelAttrReset(eff->mdl, 1);
                eff->mot = Hu3DMotionIDGet(eff->mdl);
                if (eff->mot >= 0) {
                    Hu3DMotionTimeSet(eff->mdl, Hu3DMotionMaxTimeGet(eff->mdl) - 1.0f);
                    Hu3DModelAttrSet(eff->mdl, 0x40000004);
                    Hu3DModelAttrReset(eff->mdl, 0x40000002);
                    eff->state++;
                } else {
                    done = 1;
                }
            } else {
                done = 1;
            }
            break;
        case 1:
            if (Hu3DMotionEndCheck(eff->mdl) != 0) {
                done = fn_1_C0D0(eff);
            }
            break;
    }
    return done;
}

s32 fn_1_C0D0(M515Effect *eff) {
    if (eff->mdl >= 0) {
        Hu3DModelAttrReset(eff->mdl, 1);
        eff->mot = Hu3DMotionIDGet(eff->mdl);
        if (eff->mot >= 0) {
            Hu3DMotionTimeSet(eff->mdl, 0.0f);
            Hu3DModelAttrSet(eff->mdl, 0x40000002);
        }
    }
    return 1;
}

s32 fn_1_C150(M515Effect *eff) {
    s32 done = 0;

    switch (eff->state) {
        case 0:
            if (eff->mdl >= 0) {
                eff->mot = Hu3DMotionIDGet(eff->mdl);
                if (eff->mot >= 0) {
                    Hu3DMotionTimeSet(eff->mdl, 0.0f);
                    Hu3DModelAttrReset(eff->mdl, 0x40000004);
                    Hu3DModelAttrReset(eff->mdl, 0x40000002);
                    eff->state++;
                } else {
                    Hu3DModelAttrSet(eff->mdl, 1);
                    done = 1;
                }
            } else {
                done = 1;
            }
            break;
        case 1:
            if (Hu3DMotionEndCheck(eff->mdl) != 0) {
                eff->state++;
            }
            break;
        case 2:
            Hu3DModelAttrSet(eff->mdl, 1);
            done = fn_1_C26C(eff);
            break;
    }
    return done;
}

s32 fn_1_C26C(M515Effect *eff) {
    if (eff->mdl >= 0) {
        Hu3DModelAttrSet(eff->mdl, 1);
    }
    return 1;
}

// NONMATCHING: pieceMdl[1][k] / pieceMdl[2][l] addressing mode differs (add+lha vs addi+lhax)
void fn_1_C2B0(M515Player *player) {
    M515Work *work;
    u16 *shape;
    float y;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    work = lbl_1_bss_4->data;
    if (player->side == 1) {
        shape = lbl_1_data_10BC[work->rnd[player->side]];
        y = 400.0f * (float)player->side;
        for (i = 4; i >= 0; i--) {
            for (j = 4; j >= 0; j--) {
                player->cell[i][j].type = *shape++;
                player->cell[i][j].pos.y = y;
            }
        }
        player->cur = &player->goalCell;
        player->startCell.type = 4;
        player->startCell.pos.y = 25.0f + y;
        player->goalCell.type = 3;
        player->goalCell.pos.y = 25.0f + y;
        for (k = 0; k < 25; k++) {
            if (M515_PMDL(player, 1, k) >= 0) {
                Hu3DModelAttrReset(M515_PMDL(player, 1, k), 1);
            }
        }
    } else {
        shape = lbl_1_data_10E4[work->rnd[player->side]];
        y = 400.0f * (float)player->side;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                player->cell[i][j].type = *shape++;
                player->cell[i][j].pos.y = y;
            }
        }
        player->cur = &player->startCell;
        player->startCell.type = 3;
        player->startCell.pos.y = 25.0f + y;
        player->goalCell.type = 4;
        player->goalCell.pos.y = 25.0f + y;
        for (l = 0; l < 25; l++) {
            if (M515_PMDL(player, 2, l) >= 0) {
                Hu3DModelAttrReset(M515_PMDL(player, 2, l), 1);
            }
        }
    }
    fn_1_6FE8(player);
    fn_1_E274(&player->ai, player->side, player->dif);
}

void fn_1_C83C(void) {
    Hu3DShadowMultiCreate(15.0f, 20.0f, 12000.0f, lbl_1_rodata_10[0] | lbl_1_rodata_10[1] | lbl_1_rodata_10[2] | lbl_1_rodata_10[3]);
    Hu3DShadowMultiTPLvlSet(0.3f, lbl_1_rodata_10[0] | lbl_1_rodata_10[1] | lbl_1_rodata_10[2] | lbl_1_rodata_10[3]);
    Hu3DShadowMultiSizeSet(24, lbl_1_rodata_10[0] | lbl_1_rodata_10[1] | lbl_1_rodata_10[2] | lbl_1_rodata_10[3]);
}

void fn_1_C958(s32 playerNo, Vec *pos, s32 flag) {
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target;
    Vec eye;
    Vec side;
    Vec up2;
    Vec dir;

    target = *pos;
    if (flag != 0) {
        eye.x = pos->x;
        eye.y = 800.0f + pos->y;
        eye.z = pos->z - 2400.0f;
    } else {
        eye.x = pos->x;
        eye.y = 1200.0f + pos->y;
        eye.z = pos->z;
    }
    PSVECSubtract(&target, &eye, &dir);
    PSVECNormalize(&dir, &dir);
    if ((dir.x == 0.0f) && (dir.z == 0.0f)) {
        dir.z = 0.0001f;
    }
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &up2);
    PSVECNormalize(&up2, &up2);
    Hu3DShadowMultiPosSet(&eye, &up2, &target, lbl_1_rodata_10[playerNo]);
}

void fn_1_CAF0(M515Work *work, s32 no) {
    Hu3DModelAttrReset(work->mdlB6[no][0], 1);
    Hu3DModelAttrReset(work->mdl26[no], 1);
    Hu3DModelAttrReset(work->mdlA6[no], 1);
}

void fn_1_CB60(M515Work *work, s32 no) {
    Hu3DModelAttrReset(work->mdlB6[no][0], 1);
    Hu3DModelAttrReset(work->mdl16[no], 1);
    Hu3DModelAttrReset(work->mdl1E[no], 1);
    Hu3DModelAttrReset(work->mdl96[no][0], 1);
    Hu3DModelAttrReset(work->mdl76[no][0], 1);
    Hu3DModelAttrReset(work->mdl76[no][1], 1);
    Hu3DModelAttrReset(work->mdlA6[no], 1);
}

void fn_1_CC20(s16 layerNo) {
    M515Work *work;
    M515Player *player;
    s32 i;
    s32 j;
    s32 k;

    work = lbl_1_bss_4->data;
    if ((omUPauseFlag + omPauseChk()) != 0) {
        if (work->unk1D8 == 0) {
            work->unk1D8 = 1;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                for (j = 0; j < 3; j++) {
                    if ((Hu3DModelAttrGet(work->mdlB6[i][j]) & 1) == 0) {
                        work->unk1DC[i][j] = 1;
                        for (k = 0; k < 25; k++) {
                            if (player->pieceMdl[j][k] >= 0) {
                                Hu3DModelAttrSet(player->pieceMdl[j][k], 1);
                            }
                        }
                    }
                }
                for (j = 0; j < player->blockNum; j++) {
                    Hu3DModelAttrSet(player->block[j].mdl, 1);
                    Hu3DModelAttrSet(player->block[j].mdlShadow, 1);
                }
            }
        }
    } else if (work->unk1D8 != 0) {
        work->unk1D8 = 0;
        for (i = 0; i < 4; i++) {
            player = work->player[i];
            for (j = 0; j < 3; j++) {
                if (work->unk1DC[i][j] != 0) {
                    work->unk1DC[i][j] = 0;
                    for (k = 0; k < 25; k++) {
                        if (player->pieceMdl[j][k] >= 0) {
                            Hu3DModelAttrReset(player->pieceMdl[j][k], 1);
                        }
                    }
                }
            }
            for (j = 0; j < player->blockNum; j++) {
                Hu3DModelAttrReset(player->block[j].mdl, 1);
                Hu3DModelAttrReset(player->block[j].mdlShadow, 1);
            }
        }
    }
}

void fn_1_CE98(M515Work *work) {
    Vec posTbl[4] = {
        { 130.0f, 110.0f, -800.0f },
        { 30.0f, 100.0f, -780.0f },
        { -40.0f, 120.0f, -810.0f },
        { -120.0f, 110.0f, -800.0f },
    };
    float spinTbl[4] = { 3.9f, 5.7f, 9.3f, 7.5f };
    s32 durTbl[4] = { 15, 18, 16, 14 };
    M515Player *player;
    s32 i;

    player = work->player[0];
    for (i = 0; i < 4; i++) {
        work->counter[i].mdl = player->block[i + 2].mdl;
        Hu3DModelAttrReset(work->counter[i].mdl, 1);
        Hu3DModelPosSet(work->counter[i].mdl, posTbl[i].x, posTbl[i].y, posTbl[i].z);
        Hu3DModelRotSet(work->counter[i].mdl, 0.0f, 0.0f, 0.0f);
        work->counter[i].angle = 0.0f;
        work->counter[i].spin = spinTbl[i];
        work->counter[i].state = 0;
        work->counter[i].duration = durTbl[i];
        work->counter[i].timer = 0;
        work->counter[i].pos = posTbl[i];
    }
}

void fn_1_D0D8(M515Work *work) {
    float rotY;
    float t;
    float posY;
    s32 i;

    for (i = 0; i < 4; i++) {
        switch (work->counter[i].state) {
            case 0:
                break;
            case 1:
                work->counter[i].timer++;
                if (work->counter[i].timer >= work->counter[i].duration) {
                    work->counter[i].state++;
                }
                t = (float)work->counter[i].timer / (float)work->counter[i].duration;
                if (i < 2) {
                    rotY = 180.0 * t;
                } else {
                    rotY = -180.0f * t;
                }
                Hu3DModelRotSet(work->counter[i].mdl, 0.0f, rotY, 0.0f);
                break;
            case 2:
                work->counter[i].pos.z -= 6.0f;
                break;
        }
        work->counter[i].angle += work->counter[i].spin;
        if (work->counter[i].angle > 360.0f) {
            work->counter[i].angle -= 360.0f;
        }
        posY = work->counter[i].pos.y + (3.0 * sin((3.141592653589793 * work->counter[i].angle) / 180.0));
        Hu3DModelPosSet(work->counter[i].mdl, work->counter[i].pos.x, posY, work->counter[i].pos.z);
    }
}

void fn_1_D384(M515Player *player) {
    u16 *shape;
    M515Work *work;
    float rotY;
    s16 dir;
    s32 i;
    s32 j;

    work = lbl_1_bss_4->data;
    if (player->side == 1) {
        shape = lbl_1_data_10BC[work->rnd[player->side]];
        for (i = 4; i >= 0; i--) {
            for (j = 4; j >= 0; j--) {
                player->cell[i][j].type = *shape++;
            }
        }
        player->cur = &player->goalCell;
        rotY = 0.0f;
        dir = 3;
    } else {
        if (player->side == 0) {
            shape = lbl_1_data_1094[work->rnd[player->side]];
        } else {
            shape = lbl_1_data_10E4[work->rnd[player->side]];
        }
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                player->cell[i][j].type = *shape++;
            }
        }
        player->cur = &player->startCell;
        rotY = 180.0f;
        dir = 0;
    }
    player->pos = player->cur->pos;
    player->rot.x = 0.0f;
    player->rot.y = rotY;
    player->rot.z = 0.0f;
    player->moveT = 15;
    player->rotT = 5;
    player->moveTimer = 0;
    player->dirFrom = dir;
    player->dirTo = dir;
    player->posFrom = player->cur->pos;
    player->posTo = player->cur->pos;
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    fn_1_72E4(player);
    fn_1_6FE8(player);
}

s32 fn_1_D928(M515Hud *hud, M515Player *player) {
    M515Work *work;
    M515Camera *cam;
    float x;
    float y;
    float z;
    s32 done = 0;

    work = lbl_1_bss_4->data;
    player->input = 0;
    cam = hud->cam;
    switch (hud->mode) {
        case 0:
            Hu3DModelAttrReset(work->mdlCE[player->playerNo], 1);
            Hu3DModelAttrReset(work->mdlCE[player->playerNo], 0x40000080);
            Hu3DMotionShapeTimeSet(work->mdlCE[player->playerNo], 0.0f);
            if ((player->obj->mtnId[0] != Hu3DMotionIDGet(player->obj->mdlId[0])) && (player->obj->mtnId[0] != Hu3DMotionShiftIDGet(player->obj->mdlId[0]))) {
                Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            }
            hud->timer = 0;
            hud->mode++;
            break;
        case 1:
            hud->timer++;
            if (hud->timer == 45) {
                fn_1_D384(player);
                fn_1_81A8(hud->cam, player);
            }
            if (hud->timer >= 90) {
                fn_1_E274(&player->ai, player->side, player->dif);
                Hu3DModelAttrSet(work->mdlCE[player->playerNo], 1);
                hud->mode = 0;
                hud->timer = 0;
                done = 1;
            }
            break;
    }
    x = cam->pose.center.x + ((0.39f * cam->pose.dist) * cos((3.141592653589793 * cam->pose.rotY) / 180.0) * cos((3.141592653589793 * cam->pose.rotX) / 180.0));
    y = cam->pose.center.y + ((0.39f * cam->pose.dist) * sin((3.141592653589793 * cam->pose.rotY) / 180.0));
    z = cam->pose.center.z + ((0.39f * cam->pose.dist) * cos((3.141592653589793 * cam->pose.rotY) / 180.0) * sin((3.141592653589793 * cam->pose.rotX) / 180.0));
    if (player->playerNo < 2) {
        y += 8.0f;
    } else {
        y -= 8.0f;
    }
    Hu3DModelPosSet(work->mdlCE[player->playerNo], x, y, z);
    Hu3DModelRotSet(work->mdlCE[player->playerNo], -cam->pose.rotY, 90.0f - cam->pose.rotX, 0.0f);
    return done;
}

u16 fn_1_DD18(M515Player *player) {
    u16 r = 0;
    s16 tbl1[4] = { 120, 60, 45, 30 };
    s16 tbl2[4] = { 60, 30, 15, 0 };
    s16 tbl3[4] = { 120, 60, 45, 30 };
    s16 tbl4[4] = { 120, 90, 60, 45 };
    s16 tbl5[4] = { 30, 0, 0, 0 };
    s16 tbl6[4] = { 60, 45, 30, 15 };
    M515Ai *ai;

    ai = &player->ai;
    switch (ai->state) {
        case 0:
            ai->timer = 0;
            ai->step = 0;
            ai->wait = rand8() / ((0xFF / tbl6[player->dif]) + 1);
            ai->state++;
            break;
        case 1:
            ai->timer++;
            if (ai->timer > (ai->wait + tbl1[player->dif])) {
                ai->wait = rand8() / ((0xFF / tbl6[player->dif]) + 1);
                ai->timer = 0;
                ai->state++;
            }
            break;
        case 2:
            if (ai->pattern[ai->step] == 0x10) {
                ai->state = 10;
            } else if (ai->pattern[ai->step] == 0x20) {
                ai->state = 20;
            } else {
                ai->state = 30;
            }
            break;
        case 10:
            ai->timer++;
            if (ai->timer >= (ai->wait + tbl2[player->dif])) {
                ai->wait = rand8() / ((0xFF / tbl6[player->dif]) + 1);
                ai->state = 11;
        case 11:
                r = ai->pattern[ai->step];
                ai->state = 12;
                ai->timer = 0;
            }
            break;
        case 12:
            ai->timer++;
            if (ai->timer >= (ai->wait + tbl3[player->dif])) {
                ai->wait = rand8() / ((0xFF / tbl6[player->dif]) + 1);
                ai->step++;
                if (ai->pattern[ai->step] == 0x10) {
                    ai->state = 10;
                } else if (ai->pattern[ai->step] == 0x20) {
                    ai->state = 20;
                } else {
                    ai->state = 30;
                }
                ai->timer = 0;
            }
            break;
        case 20:
            ai->timer++;
            if (ai->timer >= (ai->wait + tbl4[player->dif])) {
                ai->wait = rand8() / ((0xFF / tbl6[player->dif]) + 1);
                r = ai->pattern[ai->step];
                ai->state = 21;
            }
            break;
        case 30:
            r = ai->pattern[ai->step];
            ai->timer++;
            if (ai->timer >= 15) {
                ai->step++;
                if (ai->pattern[ai->step] == 0x10) {
                    ai->state = 10;
                } else if (ai->pattern[ai->step] == 0x20) {
                    ai->state = 20;
                } else if (r == ai->pattern[ai->step]) {
                    ai->state = 30;
                } else if (player->dif >= 2) {
                    ai->state = 30;
                } else {
                    ai->state = 31;
                }
                ai->timer = 0;
            }
            break;
        case 31:
            ai->timer++;
            if (ai->timer >= (ai->wait + 15)) {
                ai->wait = rand8() / ((0xFF / tbl6[player->dif]) + 1);
                ai->state = 30;
                ai->timer = 0;
            }
            break;
    }
    return r;
}

u16 lbl_1_data_530[25] = { 1, 1, 0, 0, 1, 1, 1, 0, 2, 0, 1, 1, 1, 0, 0, 1, 1, 0, 2, 0, 1, 1, 0, 1, 0 };
u16 lbl_1_data_562[25] = { 1, 1, 0, 0, 0, 1, 1, 0, 2, 0, 1, 1, 1, 0, 2, 1, 1, 0, 1, 0, 1, 1, 0, 0, 0 };
u16 lbl_1_data_594[25] = { 1, 1, 0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 1, 1, 2, 2, 0, 1, 1, 0, 1, 1 };
u16 lbl_1_data_5C6[25] = { 0, 0, 0, 1, 1, 2, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 2, 0, 1, 1 };
u16 lbl_1_data_5F8[25] = { 1, 1, 0, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 2, 1, 1, 1, 1, 0, 0, 1, 1 };
u16 lbl_1_data_62A[25] = { 1, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 2, 1, 1, 0, 0, 0 };
u16 lbl_1_data_65C[25] = { 1, 1, 0, 0, 1, 1, 1, 0, 2, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 1, 0, 2, 0 };
u16 lbl_1_data_68E[25] = { 0, 0, 0, 1, 1, 2, 2, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1 };
u16 lbl_1_data_6C0[25] = { 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 2, 2, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
u16 lbl_1_data_6F2[25] = { 1, 1, 0, 0, 0, 1, 1, 1, 0, 2, 1, 1, 0, 1, 0, 1, 1, 2, 0, 0, 1, 1, 0, 1, 1 };
u16 lbl_1_data_724[25] = { 0, 0, 0, 2, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 2, 1, 1, 2, 1, 0, 0, 0, 0, 0 };
u16 lbl_1_data_756[25] = { 0, 2, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 2, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 };
u16 lbl_1_data_788[25] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 2, 1, 1, 2, 1, 0, 1, 1, 0, 0, 0 };
u16 lbl_1_data_7BA[25] = { 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 2, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 2, 0 };
u16 lbl_1_data_7EC[25] = { 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 2, 1, 2, 1, 1, 0, 0, 0, 0 };
u16 lbl_1_data_81E[25] = { 1, 0, 0, 0, 1, 1, 0, 2, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1 };
u16 lbl_1_data_850[25] = { 1, 0, 0, 1, 1, 1, 2, 2, 0, 1, 1, 0, 0, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1 };
u16 lbl_1_data_882[25] = { 1, 0, 2, 0, 0, 1, 1, 0, 2, 2, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1 };
u16 lbl_1_data_8B4[25] = { 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 2, 0, 2, 0, 1, 0, 2, 0, 1 };
u16 lbl_1_data_8E6[25] = { 1, 0, 2, 0, 1, 0, 2, 0, 1, 1, 1, 0, 2, 0, 1, 1, 0, 0, 1, 1, 1, 1, 0, 1, 1 };
u16 lbl_1_data_918[25] = { 0, 2, 0, 2, 0, 1, 0, 2, 0, 1, 0, 2, 0, 2, 0, 1, 0, 2, 0, 1, 0, 2, 0, 2, 0 };
u16 lbl_1_data_94A[25] = { 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0 };
u16 lbl_1_data_97C[25] = { 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 1, 0, 0, 0, 1, 0, 2, 2, 2, 0, 0, 0, 0, 0, 0 };
u16 lbl_1_data_9AE[25] = { 0, 0, 0, 0, 0, 1, 2, 2, 2, 1, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0 };
u16 lbl_1_data_9E0[25] = { 1, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 2, 1, 0, 2, 2, 2, 0, 0, 1, 0, 0, 0 };
u16 lbl_1_data_A12[25] = { 0, 0, 2, 0, 0, 0, 1, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 1, 0, 0, 0, 2, 0, 0 };
u16 lbl_1_data_A44[25] = { 1, 0, 2, 0, 0, 0, 1, 0, 2, 0, 2, 0, 2, 0, 0, 0, 1, 1, 1, 2, 0, 0, 0, 0, 0 };
u16 lbl_1_data_A76[25] = { 1, 0, 2, 0, 1, 0, 0, 0, 0, 0, 2, 2, 0, 2, 2, 0, 2, 2, 2, 0, 1, 0, 0, 0, 1 };
u16 lbl_1_data_AA8[25] = { 1, 0, 2, 0, 1, 1, 2, 0, 2, 0, 0, 2, 0, 0, 0, 0, 1, 1, 1, 2, 0, 0, 0, 0, 0 };
u16 lbl_1_data_ADA[25] = { 0, 2, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 1, 0, 1, 1, 0, 1, 2, 1, 1, 0, 0, 0, 1 };
M515PieceDef lbl_1_data_B0C[5] = { { 16, 0, 0.0f }, { 6, 12, 0.0f }, { 1, 23, 0.0f }, { 4, 4, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_B34[4] = { { 16, 0, 0.0f }, { 6, 12, 180.0f }, { 4, 18, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_B54[7] = { { 16, 0, 0.0f }, { 8, 4, 0.0f }, { 7, 7, 0.0f }, { 3, 9, 270.0f }, { 6, 23, 0.0f }, { 1, 24, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_B8C[6] = { { 6, 7, 180.0f }, { 4, 11, 0.0f }, { 7, 12, 0.0f }, { 6, 17, 0.0f }, { 16, 24, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_BBC[8] = { { 8, 0, 0.0f }, { 4, 1, 0.0f }, { 3, 10, 90.0f }, { 6, 15, 0.0f }, { 7, 17, 0.0f }, { 1, 20, 0.0f }, { 16, 24, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_BFC[7] = { { 16, 0, 0.0f }, { 8, 3, 0.0f }, { 2, 4, 0.0f }, { 6, 8, 0.0f }, { 7, 17, 0.0f }, { 4, 18, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_C34[6] = { { 16, 0, 0.0f }, { 2, 4, 0.0f }, { 7, 12, 0.0f }, { 4, 13, 0.0f }, { 6, 17, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_C64[6] = { { 4, 11, 0.0f }, { 6, 12, 180.0f }, { 7, 17, 0.0f }, { 1, 20, 0.0f }, { 16, 24, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_C94[6] = { { 8, 0, 0.0f }, { 2, 1, 0.0f }, { 6, 16, 0.0f }, { 7, 17, 0.0f }, { 16, 24, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_CC4[6] = { { 16, 0, 0.0f }, { 7, 7, 0.0f }, { 4, 13, 0.0f }, { 6, 23, 0.0f }, { 1, 24, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_CF4[4] = { { 11, 6, 0.0f }, { 12, 16, 0.0f }, { 10, 19, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_D14[6] = { { 11, 6, 0.0f }, { 12, 8, 270.0f }, { 12, 16, 90.0f }, { 9, 12, 0.0f }, { 11, 18, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_D44[6] = { { 10, 10, 0.0f }, { 11, 11, 270.0f }, { 12, 13, 270.0f }, { 12, 20, 90.0f }, { 9, 21, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_D74[5] = { { 2, 4, 0.0f }, { 10, 10, 0.0f }, { 11, 12, 270.0f }, { 9, 13, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_D9C[5] = { { 10, 7, 0.0f }, { 12, 12, 270.0f }, { 9, 19, 0.0f }, { 9, 20, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_DC4[9] = { { 12, 0, 270.0f }, { 11, 4, 270.0f }, { 11, 10, 0.0f }, { 12, 13, 270.0f }, { 10, 14, 0.0f }, { 11, 19, 270.0f }, { 14, 21, 90.0f }, { 9, 23, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_E0C[9] = { { 11, 0, 270.0f }, { 12, 3, 0.0f }, { 11, 9, 270.0f }, { 2, 10, 90.0f }, { 9, 15, 0.0f }, { 12, 16, 270.0f }, { 15, 18, 270.0f }, { 10, 20, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_E54[9] = { { 9, 0, 0.0f }, { 9, 5, 0.0f }, { 11, 6, 270.0f }, { 10, 10, 0.0f }, { 12, 18, 270.0f }, { 9, 19, 0.0f }, { 14, 21, 90.0f }, { 10, 24, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_E9C[8] = { { 12, 3, 270.0f }, { 10, 4, 0.0f }, { 14, 6, 90.0f }, { 11, 9, 270.0f }, { 10, 10, 0.0f }, { 9, 20, 0.0f }, { 10, 24, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_EDC[8] = { { 10, 0, 0.0f }, { 10, 4, 0.0f }, { 12, 9, 180.0f }, { 11, 10, 270.0f }, { 9, 14, 0.0f }, { 15, 18, 270.0f }, { 12, 21, 180.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_F1C[5] = { { 13, 5, 90.0f }, { 4, 9, 0.0f }, { 4, 15, 0.0f }, { 17, 19, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_F44[7] = { { 17, 0, 0.0f }, { 13, 1, 0.0f }, { 13, 3, 0.0f }, { 17, 4, 0.0f }, { 4, 16, 0.0f }, { 4, 18, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_F7C[3] = { { 13, 10, 90.0f }, { 17, 14, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_F94[3] = { { 13, 5, 90.0f }, { 17, 9, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_FAC[5] = { { 17, 0, 0.0f }, { 17, 14, 0.0f }, { 13, 21, 90.0f }, { 13, 3, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_FD4[3] = { { 13, 6, 90.0f }, { 4, 18, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_FEC[5] = { { 13, 0, 90.0f }, { 17, 6, 0.0f }, { 4, 16, 0.0f }, { 5, 17, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_1014[5] = { { 17, 0, 0.0f }, { 13, 4, 90.0f }, { 13, 20, 90.0f }, { 17, 24, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_103C[5] = { { 13, 4, 0.0f }, { 3, 5, 90.0f }, { 4, 16, 0.0f }, { 5, 17, 0.0f }, { -1, 0, 0.0f } };
M515PieceDef lbl_1_data_1064[6] = { { 13, 12, 0.0f }, { 17, 14, 0.0f }, { 4, 17, 0.0f }, { 5, 19, 270.0f }, { 3, 20, 90.0f }, { -1, 0, 0.0f } };
u16 *lbl_1_data_1094[10] = {
    lbl_1_data_530, lbl_1_data_562, lbl_1_data_594, lbl_1_data_5C6, lbl_1_data_5F8, lbl_1_data_62A, lbl_1_data_65C, lbl_1_data_68E, lbl_1_data_6C0, lbl_1_data_6F2
};
u16 *lbl_1_data_10BC[10] = {
    lbl_1_data_724, lbl_1_data_756, lbl_1_data_788, lbl_1_data_7BA, lbl_1_data_7EC, lbl_1_data_81E, lbl_1_data_850, lbl_1_data_882, lbl_1_data_8B4, lbl_1_data_8E6
};
u16 *lbl_1_data_10E4[10] = {
    lbl_1_data_918, lbl_1_data_94A, lbl_1_data_97C, lbl_1_data_9AE, lbl_1_data_9E0, lbl_1_data_A12, lbl_1_data_A44, lbl_1_data_A76, lbl_1_data_AA8, lbl_1_data_ADA
};
M515PieceDef *lbl_1_data_110C[10] = {
    lbl_1_data_B0C, lbl_1_data_B34, lbl_1_data_B54, lbl_1_data_B8C, lbl_1_data_BBC, lbl_1_data_BFC, lbl_1_data_C34, lbl_1_data_C64, lbl_1_data_C94, lbl_1_data_CC4
};
M515PieceDef *lbl_1_data_1134[10] = {
    lbl_1_data_CF4, lbl_1_data_D14, lbl_1_data_D44, lbl_1_data_D74, lbl_1_data_D9C, lbl_1_data_DC4, lbl_1_data_E0C, lbl_1_data_E54, lbl_1_data_E9C, lbl_1_data_EDC
};
M515PieceDef *lbl_1_data_115C[10] = {
    lbl_1_data_F1C, lbl_1_data_F44, lbl_1_data_F7C, lbl_1_data_F94, lbl_1_data_FAC, lbl_1_data_FD4, lbl_1_data_FEC, lbl_1_data_1014, lbl_1_data_103C, lbl_1_data_1064
};
u16 lbl_1_data_1184[11] = { 1, 1, 2, 16, 2, 1, 16, 1, 4, 1, 1 };
u16 lbl_1_data_119A[14] = { 1, 1, 2, 16, 2, 1, 2, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_11B6[20] = { 8, 2, 2, 8, 16, 8, 16, 8, 4, 4, 4, 8, 4, 8, 2, 16, 2, 16, 2, 8 };
u16 lbl_1_data_11DE[16] = { 8, 4, 8, 16, 8, 16, 8, 4, 8, 8, 2, 16, 2, 16, 2, 8 };
u16 lbl_1_data_11FE[18] = { 1, 4, 16, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_1222[14] = { 1, 16, 1, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 32 };
u16 lbl_1_data_123E[13] = { 1, 2, 2, 1, 16, 1, 4, 1, 16, 1, 4, 1, 1 };
u16 lbl_1_data_1258[13] = { 8, 2, 2, 8, 8, 8, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_1272[19] = { 1, 1, 16, 8, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_1298[14] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_12B4[23] = { 8, 4, 4, 8, 16, 8, 16, 1, 1, 2, 2, 2, 2, 8, 8, 8, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_12E2[6] = { 1, 1, 16, 1, 16, 32 };
u16 lbl_1_data_12EE[11] = { 1, 16, 1, 2, 16, 2, 1, 1, 1, 4, 1 };
u16 lbl_1_data_1304[12] = { 8, 4, 4, 8, 16, 8, 16, 8, 2, 2, 8, 8 };
u16 lbl_1_data_131C[17] = { 1, 16, 1, 4, 16, 4, 1, 16, 2, 16, 2, 1, 16, 1, 2, 16, 32 };
u16 lbl_1_data_133E[11] = { 1, 16, 1, 2, 16, 2, 1, 1, 1, 4, 1 };
u16 lbl_1_data_1354[13] = { 8, 16, 8, 16, 8, 16, 8, 2, 8, 4, 16, 4, 8 };
u16 lbl_1_data_136E[23] = { 1, 16, 1, 4, 16, 4, 1, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_139C[13] = { 1, 4, 16, 4, 1, 4, 1, 16, 1, 2, 1, 2, 1 };
u16 lbl_1_data_13B6[12] = { 8, 4, 16, 4, 8, 4, 8, 8, 2, 2, 8, 8 };
u16 lbl_1_data_13CE[33] = { 1, 4, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 2, 1, 4, 1, 16, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_1410[15] = { 1, 4, 16, 4, 1, 4, 2, 4, 1, 16, 1, 2, 1, 2, 1 };
u16 lbl_1_data_142E[10] = { 8, 2, 8, 16, 8, 16, 8, 4, 8, 8 };
u16 lbl_1_data_1442[24] = { 1, 2, 1, 16, 1, 8, 4, 4, 4, 1, 16, 2, 1, 16, 1, 2, 16, 2, 1, 16, 1, 2, 1, 32 };
u16 lbl_1_data_1472[11] = { 1, 4, 1, 16, 1, 16, 1, 2, 1, 1, 1 };
u16 lbl_1_data_1488[12] = { 8, 2, 8, 16, 8, 2, 8, 8, 8, 4, 4, 8 };
u16 lbl_1_data_14A0[17] = { 1, 16, 1, 4, 16, 4, 1, 16, 1, 16, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_14C2[13] = { 1, 4, 1, 16, 1, 16, 1, 2, 4, 2, 1, 1, 1 };
u16 lbl_1_data_14DC[16] = { 8, 4, 8, 16, 8, 16, 8, 4, 8, 8, 2, 16, 2, 16, 2, 8 };
u16 lbl_1_data_14FC[30] = { 1, 16, 2, 2, 1, 4, 8, 4, 4, 1, 2, 16, 2, 1, 16, 1, 4, 16, 8, 4, 16, 4, 1, 16, 1, 2, 16, 1, 16, 32 };
u16 lbl_1_data_1538[13] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 4, 1, 1, 1 };
u16 lbl_1_data_1552[11] = { 8, 8, 8, 16, 8, 2, 8, 4, 16, 4, 8 };
u16 lbl_1_data_1568[21] = { 16, 1, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_1592[16] = { 1, 2, 2, 8, 2, 1, 16, 1, 16, 1, 2, 4, 4, 1, 1, 1 };
u16 lbl_1_data_15B2[12] = { 8, 8, 8, 16, 8, 4, 8, 16, 2, 16, 2, 8 };
u16 lbl_1_data_15CA[15] = { 16, 1, 2, 2, 1, 16, 1, 4, 1, 16, 1, 4, 1, 16, 32 };
u16 lbl_1_data_15E8[14] = { 1, 2, 16, 2, 1, 2, 1, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_1604[12] = { 8, 8, 8, 2, 8, 16, 8, 4, 16, 4, 8, 8 };
u16 lbl_1_data_161C[19] = { 1, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_1642[15] = { 1, 2, 16, 2, 1, 2, 1, 1, 16, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_1660[12] = { 8, 8, 8, 2, 8, 16, 4, 8, 16, 8, 16, 32 };
u16 lbl_1_data_1678[20] = { 1, 16, 2, 2, 1, 16, 1, 16, 1, 4, 1, 16, 4, 16, 4, 1, 2, 8, 2, 32 };
u16 lbl_1_data_16A0[13] = { 1, 4, 1, 4, 1, 16, 1, 2, 16, 2, 1, 2, 1 };
u16 lbl_1_data_16BA[16] = { 8, 8, 8, 4, 4, 8, 16, 8, 2, 16, 2, 8, 2, 16, 2, 8 };
u16 lbl_1_data_16DA[28] = { 1, 16, 1, 4, 16, 4, 1, 16, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_1712[15] = { 1, 4, 1, 4, 1, 16, 1, 2, 16, 8, 1, 2, 1, 2, 1 };
u16 lbl_1_data_1730[10] = { 8, 8, 8, 4, 8, 16, 8, 2, 1, 32 };
u16 lbl_1_data_1744[29] = { 1, 4, 2, 2, 4, 1, 16, 1, 16, 1, 8, 4, 16, 4, 1, 16, 1, 16, 1, 2, 16, 2, 16, 2, 1, 4, 8, 4, 32 };
u16 lbl_1_data_177E[13] = { 1, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 1, 1 };
u16 lbl_1_data_1798[14] = { 16, 8, 16, 8, 4, 16, 4, 8, 2, 16, 2, 8, 8, 8 };
u16 lbl_1_data_17B4[21] = { 1, 4, 4, 1, 1, 2, 16, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_17DE[15] = { 1, 4, 1, 4, 1, 16, 1, 2, 16, 2, 16, 1, 2, 1, 1 };
u16 lbl_1_data_17FC[21] = { 16, 8, 4, 8, 16, 8, 2, 16, 1, 2, 2, 8, 16, 8, 4, 16, 4, 8, 8, 8, 8 };
u16 lbl_1_data_1826[16] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 1, 16, 1, 4, 16, 1, 32 };
u16 lbl_1_data_1846[12] = { 1, 16, 1, 2, 2, 1, 16, 1, 4, 1, 4, 1 };
u16 lbl_1_data_185E[16] = { 8, 8, 2, 8, 4, 16, 4, 8, 2, 16, 2, 8, 4, 16, 4, 8 };
u16 lbl_1_data_187E[16] = { 1, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_189E[15] = { 1, 16, 1, 2, 2, 1, 4, 2, 1, 16, 1, 4, 1, 4, 1 };
u16 lbl_1_data_18BC[11] = { 8, 8, 2, 8, 16, 8, 4, 1, 16, 1, 32 };
u16 lbl_1_data_18D2[16] = { 1, 2, 1, 16, 1, 16, 1, 16, 1, 4, 16, 4, 16, 1, 1, 1 };
u16 lbl_1_data_18F2[14] = { 1, 1, 2, 16, 2, 1, 2, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_190E[15] = { 8, 4, 8, 16, 8, 16, 8, 2, 2, 2, 8, 8, 4, 4, 8 };
u16 lbl_1_data_192C[23] = { 1, 4, 16, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 2, 16, 2, 8, 1, 1, 2, 16, 1, 1 };
u16 lbl_1_data_195A[18] = { 1, 1, 2, 16, 2, 1, 2, 8, 16, 1, 4, 16, 4, 1, 4, 8, 16, 1 };
u16 lbl_1_data_197E[33] = { 8, 4, 8, 2, 2, 2, 8, 16, 8, 16, 8, 16, 8, 1, 1, 1, 4, 4, 4, 8, 16, 8, 16, 8, 4, 8, 8, 2, 16, 2, 16, 2, 8 };
u16 lbl_1_data_19C0[19] = { 1, 16, 1, 2, 1, 16, 4, 4, 1, 16, 1, 2, 16, 2, 1, 16, 1, 8, 32 };
u16 lbl_1_data_19E6[16] = { 1, 2, 2, 1, 16, 1, 4, 1, 16, 1, 2, 4, 1, 2, 16, 1 };
u16 lbl_1_data_1A06[23] = { 8, 4, 4, 8, 16, 8, 16, 1, 1, 2, 2, 2, 2, 8, 8, 8, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_1A34[20] = { 1, 1, 16, 8, 2, 2, 1, 16, 1, 4, 16, 4, 1, 4, 16, 4, 16, 1, 1, 1 };
u16 lbl_1_data_1A5C[23] = { 1, 1, 8, 2, 2, 1, 16, 1, 16, 1, 4, 8, 4, 1, 16, 2, 1, 4, 4, 1, 8, 1, 1 };
u16 lbl_1_data_1A8A[29] = { 8, 2, 4, 4, 4, 8, 16, 8, 16, 8, 1, 1, 1, 2, 2, 2, 2, 8, 8, 8, 8, 4, 16, 4, 16, 2, 4, 4, 8 };
u16 lbl_1_data_1AC4[21] = { 1, 1, 16, 8, 4, 4, 1, 16, 1, 2, 8, 8, 2, 2, 1, 1, 4, 16, 1, 16, 32 };
u16 lbl_1_data_1AEE[15] = { 1, 16, 1, 2, 16, 2, 1, 1, 1, 8, 8, 1, 1, 4, 1 };
u16 lbl_1_data_1B0C[15] = { 8, 16, 8, 1, 4, 4, 8, 16, 8, 16, 8, 2, 2, 8, 8 };
u16 lbl_1_data_1B2A[29] = { 1, 4, 1, 16, 2, 2, 1, 16, 4, 4, 1, 2, 16, 2, 16, 1, 16, 1, 4, 16, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_1B64[22] = { 1, 16, 1, 2, 1, 16, 2, 16, 2, 1, 1, 1, 8, 8, 8, 2, 16, 1, 1, 1, 4, 1 };
u16 lbl_1_data_1B90[22] = { 8, 16, 4, 4, 8, 16, 8, 1, 1, 2, 2, 8, 16, 8, 16, 8, 2, 8, 4, 16, 4, 8 };
u16 lbl_1_data_1BBC[26] = { 1, 16, 1, 2, 16, 2, 1, 4, 16, 4, 1, 16, 2, 1, 16, 1, 4, 16, 4, 1, 2, 4, 2, 8, 2, 32 };
u16 lbl_1_data_1BF0[17] = { 1, 4, 16, 4, 1, 4, 1, 16, 1, 2, 4, 8, 1, 2, 1, 2, 1 };
u16 lbl_1_data_1C12[15] = { 8, 2, 8, 16, 1, 4, 16, 2, 8, 8, 16, 8, 4, 8, 8 };
u16 lbl_1_data_1C30[37] = { 1, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 4, 16, 2, 16, 2, 1, 16, 4, 4, 1, 16, 8, 16, 1, 2, 16, 2, 1, 4, 16, 2, 16, 1, 1 };
u16 lbl_1_data_1C7A[27] = { 1, 4, 16, 4, 1, 4, 2, 8, 2, 4, 1, 4, 1, 16, 1, 2, 4, 8, 8, 2, 4, 1, 1, 2, 1, 2, 1 };
u16 lbl_1_data_1CB0[32] = { 8, 2, 2, 8, 4, 8, 16, 8, 1, 1, 4, 16, 4, 16, 8, 4, 2, 1, 2, 2, 8, 8, 16, 8, 2, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_1CF0[31] = { 1, 4, 4, 1, 16, 2, 1, 16, 2, 2, 2, 1, 16, 4, 4, 1, 16, 2, 2, 1, 4, 16, 4, 1, 16, 1, 8, 8, 1, 1, 32 };
u16 lbl_1_data_1D2E[17] = { 1, 4, 1, 16, 1, 16, 1, 2, 4, 8, 8, 1, 1, 2, 1, 1, 1 };
u16 lbl_1_data_1D50[19] = { 8, 2, 4, 4, 8, 16, 8, 16, 8, 4, 8, 8, 2, 16, 2, 16, 2, 16, 8 };
u16 lbl_1_data_1D76[23] = { 1, 16, 1, 4, 16, 2, 16, 4, 1, 16, 1, 2, 16, 1, 16, 1, 2, 16, 2, 16, 1, 1, 1 };
u16 lbl_1_data_1DA4[25] = { 1, 4, 2, 4, 1, 16, 1, 8, 1, 16, 1, 2, 1, 8, 4, 8, 8, 1, 1, 2, 1, 4, 16, 1, 1 };
u16 lbl_1_data_1DD6[40] = { 8, 4, 4, 2, 2, 2, 8, 16, 8, 16, 8, 16, 1, 1, 4, 4, 8, 16, 8, 16, 8, 4, 8, 8, 1, 1, 2, 1, 1, 2, 2, 8, 8, 8, 2, 8, 4, 16, 4, 32 };
u16 lbl_1_data_1E26[27] = { 1, 16, 1, 2, 16, 2, 1, 16, 1, 8, 4, 16, 4, 1, 16, 1, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 32 };
u16 lbl_1_data_1E5C[17] = { 1, 2, 2, 4, 4, 2, 2, 1, 16, 1, 16, 1, 4, 4, 1, 1, 1 };
u16 lbl_1_data_1E7E[13] = { 8, 8, 8, 16, 8, 2, 8, 1, 8, 4, 16, 4, 8 };
u16 lbl_1_data_1E98[27] = { 16, 1, 4, 4, 1, 16, 1, 16, 1, 8, 2, 16, 2, 8, 16, 1, 2, 16, 2, 4, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_1ECE[24] = { 1, 2, 2, 1, 4, 4, 2, 2, 1, 16, 1, 8, 1, 16, 1, 4, 2, 8, 1, 4, 4, 1, 1, 1 };
u16 lbl_1_data_1EFE[27] = { 8, 8, 8, 1, 1, 8, 8, 16, 8, 4, 8, 1, 2, 1, 1, 1, 8, 8, 8, 2, 4, 4, 8, 2, 16, 2, 8 };
u16 lbl_1_data_1F34[35] = { 16, 1, 4, 1, 16, 2, 2, 2, 1, 16, 1, 4, 2, 1, 16, 4, 2, 1, 4, 16, 4, 1, 2, 4, 8, 8, 1, 1, 4, 16, 4, 2, 4, 1, 1 };
u16 lbl_1_data_1F7A[16] = { 1, 2, 16, 2, 1, 8, 1, 2, 1, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_1F9A[20] = { 8, 8, 8, 4, 8, 1, 2, 2, 8, 16, 8, 1, 4, 4, 8, 2, 16, 2, 8, 8 };
u16 lbl_1_data_1FC2[25] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 16, 2, 1, 16, 4, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_1FF4[23] = { 1, 2, 16, 2, 4, 2, 1, 2, 1, 1, 8, 8, 16, 4, 2, 1, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_2022[30] = { 8, 8, 8, 2, 4, 4, 2, 1, 1, 8, 8, 2, 8, 16, 8, 1, 4, 4, 2, 8, 16, 4, 8, 2, 4, 1, 2, 8, 1, 32 };
u16 lbl_1_data_205E[16] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 16, 1, 16, 4, 1, 2, 32 };
u16 lbl_1_data_207E[17] = { 1, 4, 1, 8, 1, 4, 1, 16, 1, 8, 1, 2, 16, 2, 1, 2, 1 };
u16 lbl_1_data_20A0[22] = { 8, 8, 8, 4, 4, 2, 2, 4, 4, 8, 16, 2, 2, 8, 4, 16, 4, 8, 2, 16, 2, 8 };
u16 lbl_1_data_20CC[36] = { 1, 4, 2, 2, 4, 1, 16, 1, 2, 16, 2, 1, 16, 4, 2, 1, 8, 4, 16, 4, 1, 16, 1, 2, 16, 2, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_2114[24] = { 1, 8, 4, 2, 4, 1, 4, 1, 16, 1, 8, 8, 2, 4, 1, 1, 2, 16, 8, 1, 2, 1, 2, 1 };
u16 lbl_1_data_2144[24] = { 8, 8, 8, 4, 4, 2, 2, 1, 8, 8, 1, 4, 4, 2, 2, 4, 4, 8, 16, 2, 8, 16, 8, 32 };
u16 lbl_1_data_2174[20] = { 1, 2, 1, 4, 1, 16, 1, 4, 16, 4, 1, 16, 1, 16, 1, 2, 2, 4, 4, 32 };
u16 lbl_1_data_219C[17] = { 1, 4, 4, 1, 8, 1, 16, 8, 1, 1, 2, 16, 2, 1, 2, 1, 1 };
u16 lbl_1_data_21BE[22] = { 16, 8, 4, 2, 2, 4, 4, 8, 16, 2, 2, 8, 16, 8, 2, 4, 16, 4, 8, 8, 8, 8 };
u16 lbl_1_data_21EA[26] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 4, 16, 1, 2, 4, 2, 8, 2, 1, 16, 1, 4, 2, 8, 4, 1, 32 };
u16 lbl_1_data_221E[26] = { 1, 4, 4, 1, 1, 2, 16, 2, 16, 2, 1, 2, 16, 8, 2, 16, 2, 1, 1, 4, 16, 8, 4, 1, 1, 1 };
u16 lbl_1_data_2252[25] = { 1, 4, 4, 2, 2, 4, 4, 1, 16, 8, 1, 1, 8, 1, 2, 16, 2, 4, 1, 16, 2, 1, 2, 1, 1 };
u16 lbl_1_data_2284[15] = { 16, 8, 16, 8, 16, 2, 16, 2, 8, 4, 4, 2, 8, 16, 32 };
u16 lbl_1_data_22A2[21] = { 1, 16, 1, 8, 1, 2, 2, 1, 8, 4, 4, 1, 2, 2, 1, 16, 1, 4, 1, 4, 1 };
u16 lbl_1_data_22CC[25] = { 8, 8, 2, 8, 1, 4, 2, 8, 4, 16, 4, 8, 1, 2, 8, 4, 8, 2, 16, 2, 8, 4, 16, 4, 8 };
u16 lbl_1_data_22FE[28] = { 1, 4, 1, 8, 2, 2, 1, 16, 1, 16, 1, 8, 8, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 16, 2, 1, 1 };
u16 lbl_1_data_2336[32] = { 1, 8, 4, 1, 2, 1, 16, 1, 2, 2, 4, 2, 4, 4, 2, 2, 1, 16, 8, 4, 4, 1, 16, 2, 2, 1, 1, 16, 4, 1, 4, 1 };
u16 lbl_1_data_2376[18] = { 8, 8, 2, 8, 1, 4, 2, 8, 16, 4, 16, 4, 8, 2, 2, 4, 4, 32 };
u16 lbl_1_data_239A[31] = { 1, 2, 1, 16, 1, 16, 1, 16, 8, 8, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 4, 8, 8, 2, 8, 8, 2, 2, 1, 1, 32 };
u16 lbl_1_data_23D8[14] = { 1, 1, 2, 16, 2, 1, 16, 1, 4, 2, 1, 4, 1, 1 };
u16 lbl_1_data_23F4[16] = { 8, 4, 8, 16, 8, 16, 8, 2, 2, 1, 2, 8, 8, 4, 4, 8 };
u16 lbl_1_data_2414[21] = { 1, 4, 16, 4, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 2, 4, 1, 1 };
u16 lbl_1_data_243E[21] = { 1, 1, 16, 2, 16, 2, 1, 2, 1, 4, 8, 4, 1, 2, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_2468[17] = { 8, 4, 8, 16, 8, 16, 8, 4, 8, 2, 8, 2, 16, 2, 16, 2, 8 };
u16 lbl_1_data_248A[15] = { 1, 16, 4, 1, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 32 };
u16 lbl_1_data_24A8[14] = { 1, 2, 2, 1, 16, 1, 4, 16, 1, 16, 1, 4, 1, 1 };
u16 lbl_1_data_24C4[16] = { 4, 8, 4, 2, 2, 2, 8, 8, 8, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_24E4[21] = { 1, 1, 16, 8, 2, 2, 1, 16, 1, 2, 4, 16, 4, 1, 2, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_250E[17] = { 1, 1, 8, 2, 2, 1, 16, 1, 16, 1, 4, 16, 4, 1, 2, 4, 1 };
u16 lbl_1_data_2530[27] = { 8, 4, 4, 8, 16, 8, 16, 1, 1, 2, 2, 2, 2, 8, 8, 8, 8, 4, 8, 4, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_2566[31] = { 1, 1, 16, 1, 4, 8, 8, 2, 2, 1, 16, 8, 4, 4, 4, 1, 4, 1, 16, 1, 2, 16, 2, 1, 4, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_25A4[12] = { 1, 16, 1, 16, 2, 16, 2, 1, 1, 1, 4, 1 };
u16 lbl_1_data_25BC[17] = { 2, 8, 4, 4, 1, 4, 8, 16, 8, 4, 8, 16, 8, 2, 2, 8, 8 };
u16 lbl_1_data_25DE[29] = { 1, 4, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 1, 2, 1, 16, 1, 4, 8, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_2618[14] = { 2, 1, 16, 1, 2, 16, 2, 1, 4, 1, 4, 1, 4, 1 };
u16 lbl_1_data_2634[17] = { 8, 16, 8, 2, 8, 16, 8, 4, 8, 16, 8, 4, 8, 2, 16, 2, 8 };
u16 lbl_1_data_2656[29] = { 1, 4, 1, 16, 1, 8, 2, 2, 1, 16, 1, 4, 16, 4, 1, 16, 1, 4, 2, 4, 16, 4, 1, 2, 16, 2, 16, 1, 1 };
u16 lbl_1_data_2690[17] = { 1, 8, 1, 4, 16, 4, 1, 4, 1, 2, 1, 16, 1, 2, 1, 2, 1 };
u16 lbl_1_data_26B2[14] = { 8, 4, 16, 4, 8, 4, 8, 8, 2, 2, 2, 4, 8, 8 };
u16 lbl_1_data_26CE[38] = { 4, 1, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 4, 16, 2, 16, 2, 1, 16, 1, 4, 8, 8, 4, 1, 4, 1, 16, 1, 4, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_271A[16] = { 1, 8, 4, 16, 4, 16, 1, 4, 1, 16, 1, 2, 1, 4, 2, 1 };
u16 lbl_1_data_273A[18] = { 8, 4, 16, 2, 8, 16, 8, 16, 2, 8, 2, 8, 4, 16, 4, 16, 4, 8 };
u16 lbl_1_data_275E[31] = { 1, 4, 4, 1, 16, 2, 2, 2, 2, 1, 16, 4, 1, 16, 4, 1, 4, 1, 16, 1, 2, 16, 2, 1, 16, 1, 4, 8, 2, 16, 32 };
u16 lbl_1_data_279C[14] = { 1, 2, 4, 1, 16, 1, 2, 1, 16, 1, 2, 1, 1, 1 };
u16 lbl_1_data_27B8[14] = { 8, 2, 4, 2, 8, 16, 8, 2, 8, 8, 8, 4, 4, 8 };
u16 lbl_1_data_27D4[20] = { 1, 16, 1, 2, 16, 4, 16, 4, 1, 16, 1, 16, 1, 2, 16, 2, 16, 1, 1, 1 };
u16 lbl_1_data_27FC[19] = { 1, 4, 1, 4, 16, 1, 16, 1, 2, 1, 16, 1, 16, 2, 4, 2, 1, 1, 1 };
u16 lbl_1_data_2822[25] = { 8, 4, 8, 16, 8, 16, 8, 16, 4, 8, 8, 2, 16, 2, 1, 16, 1, 4, 2, 8, 2, 16, 2, 16, 8 };
u16 lbl_1_data_2854[33] = { 1, 16, 1, 2, 16, 4, 16, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 16, 1, 2, 16, 2, 4, 16, 8, 1, 4, 1, 2, 16, 32 };
u16 lbl_1_data_2896[17] = { 1, 2, 8, 2, 1, 16, 1, 16, 1, 2, 16, 4, 4, 1, 1, 2, 1 };
u16 lbl_1_data_28B8[13] = { 8, 8, 8, 16, 8, 4, 8, 1, 8, 2, 16, 2, 8 };
u16 lbl_1_data_28D2[24] = { 16, 1, 2, 2, 1, 16, 1, 4, 16, 4, 2, 2, 1, 16, 1, 4, 16, 4, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_2902[19] = { 1, 4, 1, 2, 2, 8, 1, 16, 1, 16, 1, 16, 4, 2, 4, 4, 1, 1, 1 };
u16 lbl_1_data_2928[17] = { 8, 8, 4, 8, 4, 8, 16, 8, 16, 2, 8, 4, 16, 4, 1, 8, 8 };
u16 lbl_1_data_294A[31] = { 16, 1, 4, 1, 16, 1, 4, 1, 16, 1, 16, 8, 8, 2, 1, 8, 2, 2, 2, 1, 16, 1, 4, 1, 16, 1, 4, 1, 2, 8, 32 };
u16 lbl_1_data_2988[20] = { 1, 2, 16, 2, 8, 1, 2, 1, 1, 2, 8, 8, 1, 1, 4, 16, 4, 1, 4, 1 };
u16 lbl_1_data_29B0[16] = { 8, 8, 8, 2, 4, 2, 8, 16, 8, 4, 16, 4, 1, 8, 8, 8 };
u16 lbl_1_data_29D0[24] = { 1, 4, 2, 4, 4, 1, 16, 1, 4, 2, 16, 2, 16, 1, 2, 16, 2, 1, 2, 4, 16, 4, 1, 1 };
u16 lbl_1_data_2A00[23] = { 1, 8, 2, 16, 2, 1, 2, 4, 2, 1, 1, 4, 8, 1, 4, 16, 1, 4, 1, 4, 2, 4, 1 };
u16 lbl_1_data_2A2E[17] = { 8, 8, 8, 16, 2, 4, 2, 8, 16, 8, 4, 4, 2, 2, 1, 4, 32 };
u16 lbl_1_data_2A50[41] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 16, 4, 1, 2, 16, 8, 2, 2, 8, 8, 4, 4, 4, 4, 1, 16, 1, 2, 16, 2, 16, 2, 16, 2, 1, 16, 1, 2, 4, 1, 2, 32 };
u16 lbl_1_data_2AA2[16] = { 1, 2, 4, 1, 4, 1, 8, 1, 16, 1, 2, 16, 2, 1, 2, 1 };
u16 lbl_1_data_2AC2[21] = { 8, 8, 8, 4, 2, 8, 4, 1, 4, 4, 8, 16, 8, 2, 16, 2, 8, 2, 16, 2, 8 };
u16 lbl_1_data_2AEC[38] = { 1, 2, 1, 4, 2, 4, 1, 16, 1, 2, 16, 4, 16, 4, 2, 1, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 2, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_2B38[21] = { 1, 4, 1, 2, 8, 1, 4, 1, 8, 2, 4, 1, 16, 4, 1, 2, 16, 2, 1, 2, 1 };
u16 lbl_1_data_2B62[12] = { 8, 8, 8, 4, 8, 16, 4, 8, 16, 8, 2, 32 };
u16 lbl_1_data_2B7A[25] = { 1, 16, 1, 4, 16, 1, 16, 4, 1, 2, 4, 1, 16, 1, 16, 1, 2, 16, 2, 16, 2, 1, 8, 4, 32 };
u16 lbl_1_data_2BAC[20] = { 4, 1, 4, 4, 1, 16, 1, 2, 8, 1, 2, 16, 2, 1, 2, 1, 4, 8, 1, 1 };
u16 lbl_1_data_2BD4[18] = { 16, 8, 16, 4, 2, 8, 2, 16, 4, 16, 4, 8, 2, 16, 2, 8, 8, 8 };
u16 lbl_1_data_2BF8[24] = { 1, 2, 4, 4, 4, 1, 1, 2, 16, 2, 16, 2, 16, 8, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_2C28[19] = { 1, 4, 4, 1, 16, 1, 8, 8, 2, 4, 1, 1, 2, 16, 2, 1, 2, 1, 1 };
u16 lbl_1_data_2C4E[18] = { 16, 8, 16, 2, 4, 4, 8, 16, 8, 2, 16, 1, 2, 8, 8, 4, 16, 32 };
u16 lbl_1_data_2C72[31] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 4, 16, 4, 2, 1, 4, 8, 4, 1, 16, 2, 2, 2, 1, 4, 4, 1, 2, 16, 1, 16, 32 };
u16 lbl_1_data_2CB0[18] = { 1, 4, 2, 1, 16, 1, 2, 2, 8, 1, 16, 1, 4, 1, 4, 2, 4, 1 };
u16 lbl_1_data_2CD4[21] = { 8, 8, 2, 8, 4, 16, 4, 8, 1, 8, 2, 16, 8, 2, 1, 8, 8, 4, 16, 4, 8 };
u16 lbl_1_data_2CFE[22] = { 1, 2, 1, 16, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 8, 16, 2, 16, 2, 1, 1 };
u16 lbl_1_data_2D2A[22] = { 1, 2, 4, 1, 16, 1, 16, 2, 4, 2, 2, 8, 4, 2, 1, 16, 1, 4, 1, 4, 8, 1 };
u16 lbl_1_data_2D56[18] = { 8, 8, 2, 8, 4, 16, 4, 1, 8, 2, 8, 16, 8, 16, 4, 8, 16, 32 };
u16 lbl_1_data_2D7A[32] = { 1, 2, 1, 16, 1, 16, 1, 16, 8, 8, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 8, 8, 2, 1, 16, 1, 2, 16, 2, 16, 2, 32 };
u16 lbl_1_data_2DBA[21] = { 1, 2, 16, 2, 1, 4, 16, 4, 1, 2, 16, 4, 16, 4, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_2DE4[23] = { 1, 4, 16, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 2, 16, 2, 1, 2, 16, 2, 4, 1, 1 };
u16 lbl_1_data_2E12[29] = { 1, 2, 16, 4, 16, 4, 2, 2, 1, 4, 16, 4, 1, 2, 16, 4, 16, 4, 1, 2, 16, 2, 1, 4, 16, 2, 16, 1, 1 };
u16 lbl_1_data_2E4C[16] = { 1, 4, 16, 4, 1, 2, 16, 1, 16, 1, 2, 16, 2, 1, 8, 32 };
u16 lbl_1_data_2E6C[8] = { 1, 16, 1, 4, 2, 2, 4, 32 };
u16 lbl_1_data_2E7C[13] = { 1, 2, 16, 2, 1, 4, 16, 4, 1, 16, 1, 4, 32 };
u16 lbl_1_data_2E96[23] = { 1, 1, 16, 1, 2, 16, 8, 8, 2, 2, 1, 16, 1, 4, 16, 4, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_2EC4[25] = { 1, 1, 8, 4, 4, 1, 16, 1, 8, 8, 2, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_2EF6[26] = { 1, 1, 16, 8, 2, 2, 1, 16, 8, 4, 4, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_2F2A[17] = { 1, 1, 16, 1, 8, 8, 2, 2, 1, 16, 8, 4, 4, 1, 1, 16, 32 };
u16 lbl_1_data_2F4C[31] = { 1, 4, 4, 1, 16, 8, 2, 2, 1, 16, 1, 4, 16, 8, 8, 2, 2, 1, 16, 1, 4, 16, 4, 16, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_2F8A[21] = { 1, 4, 4, 1, 8, 2, 2, 1, 16, 1, 16, 1, 2, 2, 8, 16, 8, 16, 8, 1, 32 };
u16 lbl_1_data_2FB4[30] = { 1, 2, 1, 16, 1, 4, 16, 8, 4, 4, 1, 16, 2, 2, 1, 4, 16, 4, 1, 16, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_2FF0[26] = { 1, 2, 1, 16, 4, 4, 1, 16, 1, 2, 16, 2, 1, 16, 1, 2, 16, 4, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3024[28] = { 1, 4, 1, 16, 1, 2, 16, 8, 2, 1, 16, 1, 2, 16, 2, 1, 16, 1, 2, 1, 4, 16, 4, 16, 4, 16, 1, 1 };
u16 lbl_1_data_305C[18] = { 1, 16, 1, 2, 16, 2, 1, 16, 1, 2, 1, 4, 16, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3080[19] = { 1, 2, 1, 16, 1, 2, 1, 4, 8, 4, 1, 16, 1, 8, 4, 1, 16, 1, 32 };
u16 lbl_1_data_30A6[26] = { 1, 16, 1, 4, 16, 4, 1, 2, 16, 8, 2, 16, 1, 16, 1, 2, 16, 4, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_30DA[29] = { 1, 2, 2, 1, 16, 4, 4, 1, 16, 1, 2, 16, 2, 1, 16, 4, 16, 4, 16, 4, 1, 16, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_3114[34] = { 1, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 4, 16, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 2, 4, 16, 1, 1 };
u16 lbl_1_data_3158[23] = { 1, 2, 1, 16, 1, 4, 16, 8, 4, 4, 1, 16, 1, 2, 16, 2, 1, 16, 4, 16, 2, 16, 32 };
u16 lbl_1_data_3186[34] = { 1, 2, 1, 16, 1, 4, 16, 8, 4, 4, 1, 16, 1, 2, 16, 2, 1, 4, 16, 4, 1, 16, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_31CA[26] = { 1, 4, 4, 1, 16, 2, 2, 4, 1, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 1, 16, 2, 1, 16, 1, 32 };
u16 lbl_1_data_31FE[37] = { 1, 2, 2, 1, 16, 4, 2, 1, 4, 16, 8, 4, 4, 4, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 2, 16, 1, 16, 8, 2, 16, 1, 4, 1, 32 };
u16 lbl_1_data_3248[26] = { 1, 16, 1, 8, 1, 4, 16, 4, 1, 16, 1, 4, 1, 2, 16, 8, 2, 1, 16, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_327C[23] = { 1, 16, 1, 2, 16, 2, 4, 16, 4, 1, 16, 1, 16, 1, 2, 16, 2, 16, 2, 4, 1, 1, 1 };
u16 lbl_1_data_32AA[29] = { 1, 2, 2, 4, 4, 1, 16, 1, 4, 16, 4, 1, 16, 1, 4, 8, 16, 1, 8, 2, 1, 16, 1, 2, 16, 2, 1, 1, 1 };
u16 lbl_1_data_32E4[25] = { 1, 16, 1, 2, 16, 2, 1, 16, 1, 8, 4, 16, 4, 1, 16, 1, 2, 16, 2, 1, 4, 1, 16, 1, 32 };
u16 lbl_1_data_3316[29] = { 1, 16, 1, 4, 16, 4, 1, 16, 1, 8, 1, 8, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 16, 1, 4, 16, 4, 1, 32 };
u16 lbl_1_data_3350[38] = { 1, 2, 2, 4, 4, 1, 16, 1, 2, 16, 2, 1, 16, 4, 16, 2, 4, 4, 1, 16, 8, 2, 1, 2, 1, 4, 16, 4, 16, 4, 1, 16, 1, 8, 2, 1, 16, 32 };
u16 lbl_1_data_339C[21] = { 16, 1, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 16, 1, 1 };
u16 lbl_1_data_33C6[26] = { 16, 1, 2, 2, 1, 8, 4, 4, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_33FA[18] = { 16, 1, 2, 2, 1, 16, 1, 16, 1, 4, 16, 4, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_341E[36] = { 16, 1, 4, 4, 2, 2, 2, 2, 1, 8, 4, 4, 4, 1, 16, 1, 8, 2, 2, 2, 1, 16, 1, 16, 1, 4, 16, 4, 1, 2, 16, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3466[27] = { 16, 1, 4, 1, 16, 1, 4, 1, 16, 1, 16, 1, 8, 8, 8, 2, 2, 2, 2, 1, 16, 1, 4, 1, 16, 1, 32 };
u16 lbl_1_data_349C[35] = { 16, 1, 4, 1, 16, 1, 2, 16, 4, 1, 16, 1, 16, 1, 8, 8, 8, 2, 2, 2, 2, 1, 16, 1, 16, 1, 4, 16, 4, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_34E2[24] = { 1, 2, 2, 4, 4, 4, 4, 1, 16, 1, 2, 16, 2, 1, 16, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3512[31] = { 1, 4, 4, 1, 8, 1, 16, 8, 2, 2, 2, 2, 1, 16, 1, 16, 1, 16, 4, 16, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3550[25] = { 1, 2, 2, 1, 16, 4, 4, 4, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3582[24] = { 1, 4, 4, 1, 8, 2, 2, 2, 2, 1, 16, 1, 16, 1, 4, 16, 2, 1, 16, 4, 1, 16, 4, 32 };
u16 lbl_1_data_35B2[15] = { 1, 4, 4, 1, 16, 1, 2, 16, 2, 16, 2, 1, 16, 1, 32 };
u16 lbl_1_data_35D0[35] = { 1, 4, 4, 1, 16, 1, 2, 4, 8, 8, 2, 2, 2, 2, 1, 16, 1, 16, 1, 16, 1, 8, 4, 16, 2, 1, 4, 16, 4, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3616[36] = { 1, 4, 2, 2, 1, 16, 4, 1, 16, 1, 2, 16, 2, 1, 16, 1, 8, 4, 16, 4, 1, 16, 1, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_365E[31] = { 1, 16, 1, 4, 16, 2, 16, 4, 1, 16, 2, 2, 1, 16, 1, 4, 16, 4, 1, 16, 4, 16, 2, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_369C[17] = { 1, 16, 1, 16, 2, 16, 2, 1, 16, 4, 16, 4, 1, 16, 1, 16, 32 };
u16 lbl_1_data_36BE[34] = { 1, 16, 1, 4, 16, 4, 1, 16, 1, 8, 2, 8, 2, 4, 1, 2, 16, 2, 1, 16, 1, 4, 16, 4, 1, 4, 16, 4, 1, 2, 16, 2, 1, 1 };
u16 lbl_1_data_3702[27] = { 1, 4, 2, 2, 4, 1, 16, 1, 2, 4, 16, 2, 1, 16, 1, 8, 4, 1, 16, 1, 16, 1, 2, 16, 2, 1, 32 };
u16 lbl_1_data_3738[32] = { 1, 2, 4, 4, 2, 1, 16, 1, 4, 16, 4, 1, 16, 1, 2, 16, 8, 2, 1, 16, 1, 4, 1, 16, 1, 2, 16, 2, 16, 2, 1, 32 };
u16 lbl_1_data_3778[15] = { 1, 2, 2, 1, 16, 1, 16, 1, 4, 4, 16, 1, 8, 1, 32 };
u16 lbl_1_data_3796[28] = { 1, 4, 2, 2, 4, 4, 4, 1, 1, 2, 16, 2, 1, 8, 2, 16, 2, 1, 16, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_37CE[28] = { 1, 2, 2, 1, 16, 1, 8, 4, 4, 4, 4, 1, 1, 2, 16, 2, 16, 2, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3806[25] = { 1, 4, 4, 1, 1, 2, 16, 2, 16, 2, 16, 2, 4, 2, 4, 1, 2, 16, 2, 1, 4, 16, 4, 1, 1 };
u16 lbl_1_data_3838[18] = { 1, 2, 4, 4, 4, 1, 1, 2, 16, 2, 1, 16, 1, 2, 16, 2, 1, 32 };
u16 lbl_1_data_385C[28] = { 1, 4, 4, 2, 2, 2, 2, 1, 16, 1, 16, 1, 4, 4, 16, 1, 8, 2, 1, 16, 4, 4, 1, 16, 1, 2, 8, 32 };
u16 lbl_1_data_3894[19] = { 1, 4, 1, 8, 2, 2, 1, 16, 1, 16, 1, 16, 1, 4, 16, 4, 1, 1, 1 };
u16 lbl_1_data_38BA[19] = { 1, 2, 4, 4, 2, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 16, 2, 1, 1 };
u16 lbl_1_data_38E0[23] = { 1, 4, 2, 2, 1, 16, 1, 8, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 16, 2, 1, 1 };
u16 lbl_1_data_390E[23] = { 1, 4, 2, 2, 4, 4, 1, 16, 8, 2, 2, 1, 16, 1, 16, 1, 16, 1, 2, 1, 4, 16, 32 };
u16 lbl_1_data_393C[30] = { 1, 4, 1, 8, 2, 2, 1, 16, 1, 16, 1, 16, 8, 8, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 8, 16, 8, 1, 32 };
u16 lbl_1_data_3978[32] = { 1, 4, 2, 2, 1, 16, 4, 4, 1, 16, 1, 4, 1, 1, 2, 16, 2, 8, 16, 8, 2, 16, 2, 16, 2, 1, 4, 16, 4, 1, 1, 0 };
u16 *lbl_1_data_39B8[60] = {
    lbl_1_data_1184, lbl_1_data_18F2, lbl_1_data_23D8, lbl_1_data_119A, lbl_1_data_195A, lbl_1_data_243E, lbl_1_data_123E, lbl_1_data_19E6, lbl_1_data_24A8, lbl_1_data_1298, lbl_1_data_1A5C, lbl_1_data_250E, lbl_1_data_12EE, lbl_1_data_1AEE, lbl_1_data_25A4, lbl_1_data_133E, lbl_1_data_1B64, lbl_1_data_2618, lbl_1_data_139C, lbl_1_data_1BF0, lbl_1_data_2690, lbl_1_data_1410, lbl_1_data_1C7A, lbl_1_data_271A, lbl_1_data_1472, lbl_1_data_1D2E, lbl_1_data_279C, lbl_1_data_14C2, lbl_1_data_1DA4, lbl_1_data_27FC, lbl_1_data_1538, lbl_1_data_1E5C, lbl_1_data_2896, lbl_1_data_1592, lbl_1_data_1ECE, lbl_1_data_2902, lbl_1_data_15E8, lbl_1_data_1F7A, lbl_1_data_2988, lbl_1_data_1642, lbl_1_data_1FF4, lbl_1_data_2A00, lbl_1_data_16A0, lbl_1_data_207E, lbl_1_data_2AA2, lbl_1_data_1712, lbl_1_data_2114, lbl_1_data_2B38, lbl_1_data_177E, lbl_1_data_219C, lbl_1_data_2BAC, lbl_1_data_17DE, lbl_1_data_2252, lbl_1_data_2C28, lbl_1_data_1846, lbl_1_data_22A2, lbl_1_data_2CB0, lbl_1_data_189E, lbl_1_data_2336, lbl_1_data_2D2A
};
u16 *lbl_1_data_3AA8[60] = {
    lbl_1_data_11B6, lbl_1_data_190E, lbl_1_data_23F4, lbl_1_data_11DE, lbl_1_data_197E, lbl_1_data_2468, lbl_1_data_1258, lbl_1_data_1A06, lbl_1_data_24C4, lbl_1_data_12B4, lbl_1_data_1A8A, lbl_1_data_2530, lbl_1_data_1304, lbl_1_data_1B0C, lbl_1_data_25BC, lbl_1_data_1354, lbl_1_data_1B90, lbl_1_data_2634, lbl_1_data_13B6, lbl_1_data_1C12, lbl_1_data_26B2, lbl_1_data_142E, lbl_1_data_1CB0, lbl_1_data_273A, lbl_1_data_1488, lbl_1_data_1D50, lbl_1_data_27B8, lbl_1_data_14DC, lbl_1_data_1DD6, lbl_1_data_2822, lbl_1_data_1552, lbl_1_data_1E7E, lbl_1_data_28B8, lbl_1_data_15B2, lbl_1_data_1EFE, lbl_1_data_2928, lbl_1_data_1604, lbl_1_data_1F9A, lbl_1_data_29B0, lbl_1_data_1660, lbl_1_data_2022, lbl_1_data_2A2E, lbl_1_data_16BA, lbl_1_data_20A0, lbl_1_data_2AC2, lbl_1_data_1730, lbl_1_data_2144, lbl_1_data_2B62, lbl_1_data_1798, lbl_1_data_21BE, lbl_1_data_2BD4, lbl_1_data_17FC, lbl_1_data_2284, lbl_1_data_2C4E, lbl_1_data_185E, lbl_1_data_22CC, lbl_1_data_2CD4, lbl_1_data_18BC, lbl_1_data_2376, lbl_1_data_2D56
};
u16 *lbl_1_data_3B98[120] = {
    lbl_1_data_11FE, lbl_1_data_192C, lbl_1_data_2414, lbl_1_data_2DBA, lbl_1_data_2DE4, lbl_1_data_2E12, lbl_1_data_1222, lbl_1_data_19C0, lbl_1_data_248A, lbl_1_data_2E4C, lbl_1_data_2E6C, lbl_1_data_2E7C, lbl_1_data_1272, lbl_1_data_1A34, lbl_1_data_24E4, lbl_1_data_2E96, lbl_1_data_2EC4, lbl_1_data_2EF6, lbl_1_data_12E2, lbl_1_data_1AC4, lbl_1_data_2566, lbl_1_data_2F2A, lbl_1_data_2F4C, lbl_1_data_2F8A, lbl_1_data_136E, lbl_1_data_1B2A, lbl_1_data_25DE, lbl_1_data_2FB4, lbl_1_data_2FF0, lbl_1_data_305C, lbl_1_data_131C, lbl_1_data_1BBC, lbl_1_data_2656, lbl_1_data_3024, lbl_1_data_3080, lbl_1_data_30A6, lbl_1_data_13CE, lbl_1_data_1C30, lbl_1_data_26CE, lbl_1_data_30DA, lbl_1_data_3114, lbl_1_data_3186, lbl_1_data_1442, lbl_1_data_1CF0, lbl_1_data_275E, lbl_1_data_3158, lbl_1_data_31CA, lbl_1_data_31FE, lbl_1_data_14A0, lbl_1_data_1D76, lbl_1_data_27D4, lbl_1_data_3248, lbl_1_data_327C, lbl_1_data_32AA, lbl_1_data_14FC, lbl_1_data_1E26, lbl_1_data_2854, lbl_1_data_32E4, lbl_1_data_3316, lbl_1_data_3350, lbl_1_data_1568, lbl_1_data_1E98, lbl_1_data_28D2, lbl_1_data_339C, lbl_1_data_33C6, lbl_1_data_33FA, lbl_1_data_15CA, lbl_1_data_1F34, lbl_1_data_294A, lbl_1_data_341E, lbl_1_data_3466, lbl_1_data_349C, lbl_1_data_161C, lbl_1_data_1FC2, lbl_1_data_29D0, lbl_1_data_34E2, lbl_1_data_3512, lbl_1_data_3550, lbl_1_data_1678, lbl_1_data_205E, lbl_1_data_2A50, lbl_1_data_3582, lbl_1_data_35B2, lbl_1_data_35D0, lbl_1_data_16DA, lbl_1_data_20CC, lbl_1_data_2AEC, lbl_1_data_3616, lbl_1_data_365E, lbl_1_data_36BE, lbl_1_data_1744, lbl_1_data_2174, lbl_1_data_2B7A, lbl_1_data_369C, lbl_1_data_3702, lbl_1_data_3738, lbl_1_data_17B4, lbl_1_data_221E, lbl_1_data_2BF8, lbl_1_data_3796, lbl_1_data_37CE, lbl_1_data_3806, lbl_1_data_1826, lbl_1_data_21EA, lbl_1_data_2C72, lbl_1_data_3778, lbl_1_data_3838, lbl_1_data_385C, lbl_1_data_187E, lbl_1_data_22FE, lbl_1_data_2CFE, lbl_1_data_3894, lbl_1_data_38BA, lbl_1_data_38E0, lbl_1_data_18D2, lbl_1_data_239A, lbl_1_data_2D7A, lbl_1_data_390E, lbl_1_data_393C, lbl_1_data_3978
};


void fn_1_E274(M515Ai *ai, s16 type, s16 dif) {
    s16 tbl[4] = { 3, 4, 6, 9 };
    s16 r;
    s16 idx;
    M515Work *work;

    work = lbl_1_bss_4->data;
    ai->state = 0;
    ai->dif = dif;
    switch (type) {
        case 0:
            if ((rand8() / ((0xFF / tbl[dif]) + 1)) == 0) {
                r = 3;
            } else {
                r = 0;
            }
            if (work->shufN1 < 3) {
                idx = work->shuf1[work->shufN1] + r;
                work->shufN1++;
            } else {
                idx = r + (rand8() / 86);
            }
            ai->pattern = lbl_1_data_39B8[idx + (work->rnd[0] * 6)];
            return;
        case 1:
            if ((rand8() / ((0xFF / tbl[dif]) + 1)) == 0) {
                r = 3;
            } else {
                r = 0;
            }
            if (work->shufN2 < 3) {
                idx = work->shuf2[work->shufN2] + r;
                work->shufN2++;
            } else {
                idx = r + (rand8() / 86);
            }
            ai->pattern = lbl_1_data_3AA8[idx + (work->rnd[1] * 6)];
            return;
        case 2:
            if ((rand8() / ((0xFF / tbl[dif]) + 1)) == 0) {
                r = 6;
            } else {
                r = 0;
            }
            if (work->shufN3 < 6) {
                idx = work->shuf3[work->shufN3] + r;
                work->shufN3++;
            } else {
                idx = r + (rand8() / 43);
            }
            ai->pattern = lbl_1_data_3B98[idx + (work->rnd[2] * 12)];
            break;
    }
}

void fn_1_E548(M515Player *player) {
    float f;
    s32 i;

    for (i = 0; i < player->blockNum; i++) {
        player->block[i].phase += 2.0f;
        if (player->block[i].phase > 360.0f) {
            player->block[i].phase -= 360.0f;
        }
        f = 0.05f * sin((3.141592653589793 * player->block[i].phase) / 180.0);
        Hu3DModelScaleSet(player->block[i].mdl, 1.1f, 1.05f + f, 1.1f);
        Hu3DModelScaleSet(player->block[i].mdlShadow, 1.1f - f, 1.1f, 1.1f - f);
    }
}

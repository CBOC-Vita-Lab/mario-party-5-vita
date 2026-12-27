#define _MATH_H
#include "REL/m502dll.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/frand.h"
#include "game/mg/timer.h"
#include "string.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// other units of this module
void fn_1_1830(M502Camera *camera, s32 arg1, s32 arg2);
void fn_1_1A60(M502Camera *camera);
void fn_1_1A90(M502Camera *camera);
void fn_1_21B8(M502Stage *stage, s32 idx, M502Slot *slot);
void fn_1_2704(M502Stage *stage);
void fn_1_27A8(M502Stage *stage);
void fn_1_27AC(s16 layerNo);
void fn_1_38E0(M502Player *player, s32 idx, M502Slot *slot);
void fn_1_3B88(M502Player *player);
s32 fn_1_3BF4(M502Player *player);
void fn_1_6664(M502Field *field, s32 idx, M502Slot *slot);
void fn_1_6778(M502Field *field);
void fn_1_6808(M502Field *field);
void fn_1_7290(M502Field *dst, M502Field *src);
void fn_1_735C(M502Field *field);
void fn_1_8F04(M502Field *field);
void fn_1_9468(M502Opening *opening, M502Game *game);
void fn_1_95B4(M502Opening *opening);
void fn_1_9604(M502Opening *opening);
s32 fn_1_9644(M502Game *game);
s32 fn_1_A914(M502Game *game);
void fn_1_C468(M502BatGroup *group, M502Slot *slot);
void fn_1_C4F0(M502BatGroup *group);
void fn_1_C554(M502BatGroup *group);
void fn_1_CAC8(M502BatGroup *group);

void ObjectSetup(void);
void fn_1_134(OMOBJ *obj);
s32 fn_1_198(s32 id);
void fn_1_1C0(s32 id);
void fn_1_1E8(s32 id, s32 time);
void fn_1_218(s32 id, s16 pan);
void fn_1_248(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_2A0(s16 streamId);
void fn_1_2C8(s32 streamNo, s32 speed);
void fn_1_2F8(void);
s32 fn_1_318(s16 streamId);
s32 fn_1_340(s16 streamId);
s32 fn_1_368(s16 streamId, s16 chanNo);
void fn_1_398(M502Game *game, HUPROCESS *process, OMOBJ *obj);
void fn_1_504(M502Game *game);
s32 fn_1_5DC(M502Game *game);
void fn_1_FD8(M502Game *game);
void fn_1_1018(M502Game *game);
void fn_1_1104(M502Game *game);
void fn_1_1350(M502Game *game);
void fn_1_13A0(M502Game *game);
void fn_1_13F0(M502Res *res);
void fn_1_147C(M502Res *res);
void fn_1_14C0(M502Res *res);
void fn_1_1564(M502Res *res);
#ifdef TARGET_PC
void fn_1_15C0(M502Light *light, s32 arg1);
#else
void fn_1_15C0(); // K&R: the original call passes only the light (arg1 is not set by the caller)
#endif
void fn_1_1638(M502Light *light);
void fn_1_168C(void);
void fn_1_1690(M502Slot *slot, s32 idx, M502Game *game);
void fn_1_1740(M502Slot *slot);
s32 fn_1_17C4(M502Slot *slot);

extern s32 lbl_1_bss_5030;
extern s16 lbl_1_bss_502C;
extern s32 lbl_1_bss_5028;
extern M502Game lbl_1_bss_0;

s32 _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

M502Game *lbl_1_data_0 = &lbl_1_bss_0;

s32 lbl_1_bss_5030;
s16 lbl_1_bss_502C;
s32 lbl_1_bss_5028;
M502Game lbl_1_bss_0;

void ObjectSetup(void)
{
    M502Game *game = &lbl_1_bss_0;
    OMOBJMAN *objman;
    OMOBJ *obj;

    objman = omInitObjMan(0x200, 0x2000);
    omGameSysInit(objman);
    obj = omAddObjEx(objman, 0x64, 0, 0, -1, fn_1_134);
    obj->data = game;
    fn_1_398(game, objman, obj);
    Hu3DNoSyncSet(1);
}

void fn_1_134(OMOBJ *obj)
{
    M502Game *game = obj->data;

    if (fn_1_5DC(game) != 0) {
        fn_1_504(game);
        omDelObjEx(HuPrcCurrentGet(), obj);
        omOvlReturnEx(1, 1);
    }
}

#pragma dont_inline on
s32 fn_1_198(s32 id)
{
    return HuAudFXPlay(id);
}

void fn_1_1C0(s32 id)
{
    HuAudFXStop(id);
}

void fn_1_1E8(s32 id, s32 time)
{
    HuAudFXFadeOut(id, time);
}

void fn_1_218(s32 id, s16 pan)
{
    HuAudFXPanning(id, pan);
}

void fn_1_248(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_2A0(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_2C8(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_2F8(void)
{
    HuAudAllStop();
}

s32 fn_1_318(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_340(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_368(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}

#pragma dont_inline reset

void fn_1_398(M502Game *game, HUPROCESS *process, OMOBJ *obj)
{
    u16 i;

    memset(game, 0, sizeof(M502Game));
    game->process = process;
    game->obj = obj;
    game->unk5008 = 0;
    game->multi = _CheckFlag(0x30002);
    game->mesId = -1;
    game->jingleId = -1;
    game->seId = -1;
    game->unk5020 = -1;
    fn_1_1350(game);
#ifdef TARGET_PC
    // ORIGINAL BUG: arg1 (stored in light->unk0, never read) is left unset by the original call (stale r4)
    fn_1_15C0(&game->light, 0);
#else
    fn_1_15C0(&game->light);
#endif
    for (i = 0; i < 4; i++) {
        fn_1_1690(&game->slots[i], i, game);
    }
    Hu3DLayerHookSet(0xC, fn_1_27AC);
    fn_1_735C(&game->slots[0].field);
    fn_1_7290(&game->slots[1].field, &game->slots[0].field);
    fn_1_7290(&game->slots[2].field, &game->slots[0].field);
    fn_1_7290(&game->slots[3].field, &game->slots[0].field);
    fn_1_9468(&game->opening, game);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(1, 5, 0x3C);
    game->timeLeft = 0x4650;
    game->timerP = NULL;
    lbl_1_bss_5028 = 0;
    lbl_1_bss_502C = 0;
}

void fn_1_504(M502Game *game)
{
    u16 i;

    fn_1_95B4(&game->opening);
    for (i = 0; i < 4; i++) {
        fn_1_1740(&game->slots[i]);
    }
    fn_1_1638(&game->light);
    fn_1_13A0(game);
    if (game->mesId >= 0) {
        GameMesKill(game->mesId);
    }
    GameMesClose();
    if (lbl_1_data_0->multi == 0 && game->timerP != 0) {
        MgTimerKill(game->timerP);
        game->timerP = NULL;
    }
    memset(game, 0, sizeof(M502Game));
    fn_1_2F8();
}

s32 fn_1_5DC(M502Game *game)
{
    u16 i;
    u16 j;
    s32 flag;
    s16 mdl;
    M502Slot *slot;

    if (omSysExitReq != 0 && game->state < 7 && lbl_1_bss_5028 == 0) {
        WipeCreate(2, 6, 0x3C);
        HuAudFadeOut(0x3E8);
        if (game->state == 1) {
            game->state = 8;
            lbl_1_bss_5030 = 1;
        } else {
            lbl_1_bss_5028 = 1;
            lbl_1_bss_502C = 0;
        }
    }
    if (lbl_1_bss_5028 != 0) {
        if (++lbl_1_bss_502C >= 0x3C && WipeCheckEnd() == 0) {
            game->state = 7;
        }
    }
    switch (game->state) {
        case 0:
            game->state = 1;
        case 1:
            if (fn_1_9644(game) != 0) {
                game->state = 2;
            }
            break;
        case 2:
            if (omUPauseFlag + omPauseChk() == 0) {
                if (lbl_1_data_0->multi == 0) {
                    if (game->timerP != 0) {
                        if (MgTimerDoneCheck(game->timerP) != 0) {
                            fn_1_FD8(game);
                            game->state = 9;
                        }
                    } else if (game->timeLeft <= 0x708) {
                        game->timerP = MgTimerCreate(0);
                        MgTimerParamSet(game->timerP, 0x708, 0, 0);
                        MgTimerModeOnSet(game->timerP, 1);
                    }
                } else if (game->timerP == 0) {
                    for (i = 0; i < 4; i++) {
                        slot = &game->slots[i];
                        MgTimerParamSet(slot->timer, 0, 0x1518, 0);
                        MgTimerModeOnSet(slot->timer, 2);
                    }
                    game->timerP = (MGTIMER *)-1;
                }
                if (game->timeLeft != 0) {
                    game->timeLeft--;
                }
            }
            break;
        case 3:
            if (game->mesId < 0) {
                game->mesId = GameMesCreate(2, 1);
            } else {
                if (game->jingleId >= 0 && (GameMesStatGet(game->mesId) & 0x10) != 0) {
                    fn_1_2C8(game->jingleId, 0x64);
                    game->jingleId = -1;
                }
                if (GameMesStatGet(game->mesId) == 0) {
                    game->mesId = -1;
                    game->timer = 0;
                    game->state = 4;
                }
            }
            break;
        case 4:
            if (game->timer++ > 0x78) {
                WipeCreate(2, 0, 0x3C);
                WipeColorSet(0xFF, 0xFF, 0xFF);
                game->timer = 0;
                game->state = 5;
            }
            break;
        case 5:
            if (WipeCheckEnd() == 0) {
                WipeCreate(1, 0, 0x3C);
                for (i = 0; i < 4; i++) {
                    fn_1_8F04(&game->slots[i].field);
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        mdl = game->slots[i].stage.model[j];
                        Hu3DModelAttrSet(mdl, 1);
                    }
                    fn_1_CAC8(&game->slots[i].bat);
                }
                game->state = 6;
            }
            break;
        case 6:
            if (fn_1_A914(game) != 0) {
                GWMgCoinBonusSet(game->winner, 10);
                game->state = 7;
            }
            break;
        case 9:
            if (game->mesId < 0) {
                game->mesId = GameMesCreate(2, 1);
            } else {
                if (game->jingleId >= 0 && (GameMesStatGet(game->mesId) & 0x10) != 0) {
                    fn_1_2C8(game->jingleId, 0x64);
                    game->jingleId = -1;
                }
                if (GameMesStatGet(game->mesId) == 0) {
                    game->mesId = -1;
                    flag = 0;
                    for (i = 0; i < 4; i++) {
                        if (game->slots[i].player.mode == 2) {
                            flag = 1;
                            break;
                        }
                    }
                    if (flag != 0) {
                        fn_1_1018(game);
                        game->timer = 0;
                        game->state = 4;
                    } else {
                        for (i = 0; i < 4; i++) {
                            game->slots[i].player.mode = 3;
                        }
                        game->state = 10;
                    }
                }
            }
            break;
        case 10:
            if (game->mesId < 0) {
                game->mesId = GameMesCreate(2, 2);
                game->timer = 0;
            } else {
                if (game->jingleId < 0) {
                    game->jingleId = fn_1_340(0x7B);
                }
                if (game->timer == 0) {
                    CharLoseVoicePlay(game->slots[0].player.charNo, game->slots[1].player.charNo, game->slots[2].player.charNo, game->slots[3].player.charNo);
                }
                if (++game->timer >= 0xD2) {
                    game->mesId = -1;
                    WipeCreate(2, 6, 0x3C);
                    game->state = 7;
                }
            }
            break;
        case 11:
            if (game->mesId < 0) {
                game->mesId = GameMesCreate(2, 1);
            } else {
                if (game->jingleId >= 0 && (GameMesStatGet(game->mesId) & 0x10) != 0) {
                    fn_1_2C8(game->jingleId, 0x64);
                    game->jingleId = -1;
                }
                if (GameMesStatGet(game->mesId) == 0) {
                    game->mesId = -1;
                    game->timer = 0;
                    game->state = 12;
                }
            }
            break;
        case 12:
            WipeCreate(2, 6, 0x3C);
            game->timer = 0;
            game->state = 7;
            for (i = 0; i < 4; i++) {
                s32 time;
                slot = &game->slots[i];
                time = MgTimerValueGet(slot->timer);
                if (slot->player.mode == 2) {
                    GWMgScoreSet(slot->player.idx, time);
                } else {
                    GWMgScoreSet(slot->player.idx, 0);
                }
            }
            break;
        case 7:
            if (WipeCheckEnd() == 0) {
                for (i = 0; i < 4; i++) {
                    fn_1_8F04(&game->slots[i].field);
                }
                return 1;
            }
            break;
        case 8:
            if (lbl_1_bss_5030 != 0 && fn_1_9644(game) != 0) {
                lbl_1_bss_5030 = 0;
            }
            if (WipeCheckEnd() == 0) {
                return 1;
            }
            break;
    }
    flag = 0;
    for (i = 0; i < 4; i++) {
        if (fn_1_17C4(&game->slots[i]) != 0) {
            flag = 1;
            if (lbl_1_data_0->multi != 0 && MgTimerModeGet(game->slots[i].timer) != 2 && game->slots[i].timer->stopF == 0) {
                game->slots[i].timer->stopF = 1;
                game->slots[i].timer->mode = 1;
            }
        }
    }
    if (lbl_1_data_0->multi == 0) {
        if (flag != 0 && game->state == 2) {
            game->state = 3;
            game->timer = 0;
            if (game->timerP != 0) {
                MgTimerModeOffSet(game->timerP);
                MgTimerDispOff(game->timerP);
            }
            fn_1_FD8(game);
            fn_1_1018(game);
        }
    } else {
        flag = 1;
        for (i = 0; i < 4; i++) {
            if (game->timerP != 0) {
                if (MgTimerModeGet(game->slots[i].timer) != 0) {
                    flag = 0;
                }
            } else {
                flag = 0;
            }
        }
        if (flag != 0 && game->state == 2) {
            fn_1_FD8(game);
            game->state = 0xB;
            game->timer = 0;
        }
    }
    if (lbl_1_data_0->multi == 0 && game->unk5008 != 0 && game->state <= 5) {
        if (game->seId < 0) {
            game->seId = fn_1_198(0x631);
        }
        fn_1_1104(game);
    }
    fn_1_9604(&game->opening);
    return 0;
}

void fn_1_FD8(M502Game *game)
{
    u16 i;

    for (i = 0; i < 4; i++) {
        game->slots[i].player.active = 0;
    }
}

void fn_1_1018(M502Game *game)
{
    s16 candidates[4] = { 0, 0, 0, 0 };
    s16 count;
    u16 i;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (game->slots[i].player.mode == 2) {
            candidates[count++] = (s16)i;
        }
    }
    if (count > 1) {
        game->winner = candidates[rand8() % count];
        return;
    }
    game->winner = candidates[0];
}

void fn_1_1104(M502Game *game)
{
    float shake;
    u16 level;
    u16 i;
    M502Player *player;

    level = game->frame < 0x1E ? 0 : (game->frame < 0x96 ? 1 : 2);
    shake = level == 0 ? 0.0f : (level == 1 ? 4.0f : 8.0f) MUL_SHAKE;
    for (i = 0; i < 4; i++) {
        player = &game->slots[i].player;
        if (player->mode == 2) {
            if (level == 1 && game->frame % 6 == 0) {
                omVibrate(i, 2, 6, 6);
            }
            if (level == 2 && game->frame % 6 == 0) {
                omVibrate(i, 4, 4, 2);
            }
            if (((game->frame / 2) & 1) != 0) {
                player->slot->camera.targetGoal.y += shake;
                player->slot->camera.posGoal.y += shake;
                player->slot->camera.target.y += shake;
                player->slot->camera.pos.y += shake;
            } else {
                player->slot->camera.targetGoal.y -= shake;
                player->slot->camera.posGoal.y -= shake;
                player->slot->camera.target.y -= shake;
                player->slot->camera.pos.y -= shake;
            }
        }
    }
    game->frame++;
}

void fn_1_1350(M502Game *game)
{
    M502Res *res = &game->res;

    memset(res, 0, sizeof(M502Res));
    fn_1_13F0(res);
    fn_1_14C0(res);
}

void fn_1_13A0(M502Game *game)
{
    M502Res *res = &game->res;

    fn_1_147C(res);
    fn_1_1564(res);
    memset(res, 0, sizeof(M502Res));
}

void fn_1_13F0(M502Res *res)
{
    res->buf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(0x140, 0xF0, 4, 0, 0), 0x10000000);
    res->anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x21000A, 0x10000000, HEAP_MODEL));
    res->anim2 = HuSprAnimRead(HuDataSelHeapReadNum(0x21000C, 0x10000000, HEAP_MODEL));
}

void fn_1_147C(M502Res *res)
{
    if (res->buf != 0) {
        HuMemDirectFree(res->buf);
        res->buf = NULL;
    }
}

s32 lbl_1_data_3C[0x8D] = {
    0x3C0000, 0x3C0001, 0x3C0002, 0x3C0003, 0x3C0004, 0x3C0005,
    0x3C0006, 0x3C0007, 0x3C0008, 0x3C0009, 0x3C000A, 0x3C000B,
    0x3C000C, 0x3C000D, 0x3C000E, 0x3C000F, 0x3C0010, 0x3C0011,
    0x3C0012, 0x3C0013, 0x3C0014, 0x3C0015, 0x3C0016, 0x3C0017,
    0x3C0018, 0x3C0019, 0x3C001A, 0x3C001B, 0x3C001C, 0x3C001D,
    0x3C001E, 0x3C001F, 0x3C0020, 0x3C0021, 0x3C0022, 0x3C0023,
    0x3C0024, 0x3C0025, 0x3C0026, 0x3C0027, 0x3C0028, 0x3C0029,
    0x3C002A, 0x3C002B, 0x3C002C, 0x3C002D, 0x3C002E, 0x3C002F,
    0x3C0030, 0x3C0031, 0x3C0032, 0x3C0033, 0x3C0034, 0x3C0035,
    0x3C0036, 0x3C0037, 0x3C0038, 0x3C0039, 0x3C003A, 0x3C003B,
    0x3C003C, 0x3C003D, 0x3C003E, 0x3C003F, 0x3C0040, 0x3C0041,
    0x3C0042, 0x3C0043, 0x3C0044, 0x3C0045, 0x3C0046, 0x3C0047,
    0x3C0048, 0x3C0049, 0x3C004A, 0x3C004B, 0x3C004C, 0x3C004D,
    0x3C004E, 0x3C004F, 0x3C0050, 0x3C0051, 0x3C0052, 0x3C0053,
    0x3C0054, 0x3C0055, 0x3C0056, 0x3C0057, 0x3C0058, 0x3C0059,
    0x3C005A, 0x3C005B, 0x3C005C, 0x3C005D, 0x3C005E, 0x3C005F,
    0x3C0060, 0x3C0061, 0x3C0062, 0x3C0063, 0x3C0064, 0x3C0065,
    0x3C0066, 0x3C0067, 0x3C0068, 0x3C0069, 0x3C006A, 0x3C006B,
    0x3C006C, 0x3C006D, 0x3C006E, 0x3C006F, 0x3C0070, 0x3C0071,
    0x3C0072, 0x3C0073, 0x3C0074, 0x3C0075, 0x3C0075, 0x3C0076,
    0x3C0077, 0x3C0078, 0x3C0078, 0x3C0078, 0x3C0078, 0x3C0078,
    0x3C0078, 0x3C0078, 0x3C0078, 0x3C0079, 0x3C007A, 0x3C007B,
    0x3C007C, 0x3C007D, 0x3C007E, 0x3C007F, 0x3C0080, 0x3C0081,
    0x3C0082, 0x3C0083, 0x3C0084,
};

char *lbl_1_data_8B8[0xA2] = {
    "model-sky", "model-tenzyou", "model-dokan",
    "model-kabe03", "model-hasira", "model-kabe00",
    "model-kabe01", "model-kabe02", "model-kabe04",
    "model-yuka00", "model-yuka01", "model-yuka02",
    "layer1-b100", "layer1-b101", "layer1-b110",
    "layer1-b111", "layer1-b120", "layer1-b121",
    "layer1-b130", "layer1-b131", "layer1-b132",
    "layer1-b133", "layer1-b134", "layer1-b135",
    "layer1-b140", "layer1-b141", "layer1-b142",
    "layer1-b143", "layer1-b144", "layer1-b145",
    "layer2-b200", "layer2-b201", "layer2-b210",
    "layer2-b211", "layer2-b220", "layer2-b221",
    "layer2-b230", "layer2-b231", "layer2-b232",
    "layer2-b233", "layer2-b234", "layer2-b235",
    "layer2-b240", "layer2-b241", "layer2-b242",
    "layer2-b243", "layer2-b244", "layer2-b245",
    "layer3-b300", "layer3-b301", "layer3-b310",
    "layer3-b311", "layer3-b320", "layer3-b321",
    "layer3-b330", "layer3-b331", "layer3-b332",
    "layer3-b333", "layer3-b334", "layer3-b335",
    "layer3-b340", "layer3-b341", "layer3-b342",
    "layer3-b343", "layer3-b344", "layer3-b345",
    "m502te00-00", "m502te00-01", "m502te00-02",
    "m502te00-03", "m502te00-04", "m502te00-05",
    "m502te00-06", "m502te00-07", "m502te10-00",
    "m502te10-01", "m502te10-02", "m502te10-03",
    "m502te10-04", "m502te10-05", "m502te10-06",
    "m502te10-07", "m502te20-00", "m502te20-01",
    "m502te20-02", "m502te20-03", "m502te20-04",
    "m502te20-05", "m502te20-06", "m502te20-07",
    "m502ie00-00", "m502ie00-01", "m502ie00-02",
    "m502ie00-03", "m502ie00-04", "m502ie00-05",
    "m502ie00-06", "m502ie00-07", "m502ie10-00",
    "m502ie10-01", "m502ie10-02", "m502ie10-03",
    "m502ie10-04", "m502ie10-05", "m502ie10-06",
    "m502ie10-07", "m502ie20-00", "m502ie20-01",
    "m502ie20-02", "m502ie20-03", "m502ie20-04",
    "m502ie20-05", "m502ie20-06", "m502ie20-07",
    "m502we00_2-cyl3_1", "m502we15-cyl2_1_2_2_2", "m502we00_2-cyl3_1",
    "m502we02_3-cube1", "m502we02_3-cube1", "m502dbg-obj5",
    "m502bg-obj6", "m502ke00-poly1_1", "m502ke00-poly1_1",
    "m502ke00-poly1_1", "m502ke00-poly1_1", "m502ke00-poly1_1",
    "m502ke00-poly1_1", "m502ke00-poly1_1", "m502ke00-poly1_1",
    "layer1-b451", "layer1-b452", "layer1-b453",
    "layer1-b454", "layer1-b455", "m502we06-m502we06",
    "m502we07-m502we07", "m502we08-m502we08", "m502we12-m502we06",
    "m502we12-m502we06", "m502we12-m502we06", "m502we12-m502we06",
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};

Vec lbl_1_data_B40 = { 0.0f, 4000.0f, 500.0f };
Vec lbl_1_data_B4C = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_B58 = { 0xFF, 0xFF, 0xFF, 0xFF };

void fn_1_14C0(M502Res *res)
{
    s32 i;
    s16 mdl;

    for (i = 0; i < 0x8D; i++) {
        res->model[i] = mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C[i], 0x10000000, HEAP_MODEL));
        res->name[i] = lbl_1_data_8B8[i];
        Hu3DModelAttrSet(res->model[i], 1);
    }
}

void fn_1_1564(M502Res *res)
{
    s32 i;

    for (i = 0; i < 0x8D; i++) {
        Hu3DModelKill(res->model[i]);
        res->model[i] = 0;
    }
}

void fn_1_15C0(M502Light *light, s32 arg1)
{
    memset(light, 0, sizeof(M502Light));
    light->unk0 = arg1;
    light->id = Hu3DGLightCreateV(&lbl_1_data_B40, &lbl_1_data_B4C, &lbl_1_data_B58);
    Hu3DGLightStaticSet(light->id, 1);
    Hu3DGLightInfinitytSet(light->id);
}

void fn_1_1638(M502Light *light)
{
    if (light->id != 0) {
        Hu3DGLightKill(light->id);
        light->id = 0;
    }
    memset(light, 0, sizeof(M502Light));
}

void fn_1_168C(void)
{
}

void fn_1_1690(M502Slot *slot, s32 idx, M502Game *game)
{
    M502Game *g = game;

    memset(slot, 0, sizeof(M502Slot));
    slot->game = g;
    slot->idx = idx;
    fn_1_38E0(&slot->player, idx, slot);
    fn_1_21B8(&slot->stage, idx, slot);
    fn_1_6664(&slot->field, idx, slot);
    fn_1_1830(&slot->camera, idx, (s32)slot);
    fn_1_C468(&slot->bat, slot);
    slot->timer = NULL;
}

void fn_1_1740(M502Slot *slot)
{
    if (slot->game->multi != 0 && slot->timer != 0) {
        MgTimerKill(slot->timer);
    }
    fn_1_C4F0(&slot->bat);
    fn_1_1A60(&slot->camera);
    fn_1_2704(&slot->stage);
    fn_1_3B88(&slot->player);
    fn_1_6778(&slot->field);
    memset(slot, 0, sizeof(M502Slot));
}

s32 fn_1_17C4(M502Slot *slot)
{
    s32 result;

    fn_1_6808(&slot->field);
    result = 0;
    if (fn_1_3BF4(&slot->player) != 0) {
        result = 1;
    }
    fn_1_C554(&slot->bat);
    fn_1_27A8(&slot->stage);
    fn_1_1A90(&slot->camera);
    return result;
}

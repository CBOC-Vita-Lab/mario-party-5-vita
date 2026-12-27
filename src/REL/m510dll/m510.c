#include "dolphin.h"
#include "math.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/wipe.h"
#include "string.h"

#include "REL/m510dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// other units of this module (TODO(shared header): move into include/REL/m510dll.h)
void fn_1_295C(M510Stage *stage, M510Game *game);
void fn_1_2F8C(M510Stage *stage);
void fn_1_3020(M510Stage *stage);
void fn_1_3A64(M510Player *player, s16 idx, M510Game *game);
void fn_1_3CCC(M510Player *player);
s32 fn_1_3D34(M510Player *player);
void fn_1_89B8(M510Camera *camera, M510Game *game);
void fn_1_8BEC(M510Camera *camera);
void fn_1_8C1C(M510Camera *camera);
void fn_1_959C(M510Light *light, M510Game *game);
void fn_1_9614(M510Light *light);
void fn_1_9668(M510Light *light);
s32 fn_1_966C(M510Game *game);
void fn_1_9B0C(M510Game *game);
void fn_1_A454(M510Game *game);
s32 fn_1_A4F4(M510Game *game);
void fn_1_C70C(Vec *out, M510Path *path, s32 time, float tension);
void fn_1_CE04(M510Score *score, u16 type, s16 slot);
void fn_1_D1AC(M510Score *score);
void fn_1_D234(M510Score *score);
void fn_1_D354(M510Score *score, s32 show);

void ObjectSetup(void);
void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_164(s16 mode, s16 frameNo);
void fn_1_1C0(s16 mode, s16 frameNo);
void fn_1_21C(s16 mode, s16 frameNo);
void fn_1_260(s16 mode, s16 frameNo);
void fn_1_2BC(s16 mode, s16 frameNo);
void fn_1_30C(s16 mode, s16 frameNo);
void fn_1_404(s16 mode, s16 frameNo);
void fn_1_494(s16 mode, s16 frameNo);
void fn_1_568(s16 mode, s16 frameNo);
void fn_1_6E4(s32 streamNo, s32 speed);
void fn_1_7B4(M510Game *game, OMOBJMAN *objman);
void fn_1_9B8(M510Game *game, s16 type);
s32 fn_1_C6C(M510Game *game, s16 idx, s16 type);
void fn_1_D84(M510Game *game);
s32 fn_1_E54(M510Game *game, s32 arg);
s32 fn_1_1274(M510Game *game);
s32 fn_1_129C(M510Game *game);
s32 fn_1_1308(M510Game *game);
s32 fn_1_1310(M510Game *game);
void fn_1_2148(Vec *a, Vec *b, GXColor *color);
void fn_1_2220(Vec *pos, float size, GXColor *color);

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

static s32 lbl_1_data_0 = 1;
static MGSEQ_PARAM lbl_1_data_4 = {
    0,
    0,
    fn_1_E8,
    fn_1_1C0,
    fn_1_21C,
    fn_1_2BC,
    fn_1_30C,
    fn_1_404,
    fn_1_494,
    fn_1_568,
    fn_1_164,
};
static Point3d lbl_1_data_30 = { 380.0f, 80000.0f, 750.0f };
static Point3d lbl_1_data_3C = { 0.0f, 1.0f, 0.0f };
static Point3d lbl_1_data_48 = { 380.0f, 0.0f, 950.0f };
static s16 lbl_1_data_54[4] = { 2, 5, 0xF, 8 };

M510Game *lbl_1_bss_0;
static OMOBJMAN *lbl_1_bss_4;
u16 lbl_1_bss_8;
u16 lbl_1_bss_A;
u16 lbl_1_bss_C;
GXColor lbl_1_bss_E[0x100];
GXColor lbl_1_bss_40E[0x100];
GXColor lbl_1_bss_80E[0x100];
// lbl_1_bss_C10: quads, lbl_1_bss_3C10: triangles, lbl_1_bss_6010: lines
typedef struct M510DbgQuad_s {
    Vec p[4];
} M510DbgQuad; // size 0x30

typedef struct M510DbgTri_s {
    Vec p[3];
} M510DbgTri; // size 0x24

typedef struct M510DbgLine_s {
    Vec p[2];
} M510DbgLine; // size 0x18

M510DbgQuad lbl_1_bss_C10[0x100];
M510DbgTri lbl_1_bss_3C10[0x100];
M510DbgLine lbl_1_bss_6010[0x100];

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_260);
}

void fn_1_E8(s16 mode, s16 frameNo)
{
    M510Game *game;

    game = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M510Game), 0x10000000);
    memset(lbl_1_bss_0, 0, sizeof(M510Game));
    fn_1_7B4(game, lbl_1_bss_4);
    game->mode = 0;
    MgSeqModeNext();
}

void fn_1_164(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    fn_1_D84(game);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (fn_1_1274(game) != 0) {
        MgSeqModeNext();
    }
    game->mode = 1;
    fn_1_E54(game, 0);
}

void fn_1_21C(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    game->mode = 2;
    fn_1_E54(game, 0);
}

void fn_1_260(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    fn_1_129C(game);
    game->mode = 3;
    fn_1_E54(game, 0);
    lbl_1_data_0 = 1;
}

void fn_1_2BC(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    game->mode = 4;
    if (fn_1_E54(game, 1) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_30C(s16 mode, s16 frameNo)
{
    M510Game *game;
    s16 mesId;
    s32 i;

    game = lbl_1_bss_0;
    mesId = MgSeqGameMesIdGet();
    if (game->jingleId >= 0 && (GameMesStatGet(mesId) & 0x10) != 0) {
        fn_1_6E4(game->jingleId, 0x64);
        game->jingleId = -1;
    }
    if (lbl_1_data_0 != 0) {
        for (i = 0; i < 4; i++) {
            M510Player *player = &game->player[i];
            M510PlayerModel *model = &player->model;
            player->model.enable = 0;
        }
        lbl_1_data_0 = 0;
        game->unkE = 0;
    }
    game->mode = 5;
    fn_1_E54(game, 0);
}

void fn_1_404(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    MgSeqModeChangeOff();
    MgSeqModeChangeOff();
    if (lbl_1_bss_0->isCom != 0) {
        WipeCreate(2, 6, 0x3C);
        MgSeqModeNext();
    } else if (fn_1_1308(game) != 0) {
        MgSeqModeNext();
    }
    game->mode = 6;
    fn_1_E54(game, 0);
}

void fn_1_494(s16 mode, s16 frameNo)
{
    M510Game *game;
    s32 i;
    M510Player *player;
    s32 slot;
    s32 score;

    game = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (lbl_1_bss_0->isCom != 0) {
        if (WipeCheckEnd() == 0) {
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                score = player->score.value;
                slot = player->model.slot;
                GwPlayer[slot].mgScore = score;
            }
            MgSeqModeSet(0xA);
            return;
        }
    } else if (fn_1_1310(game) != 0) {
        MgSeqModeNext();
    }
    game->mode = 7;
    fn_1_E54(game, 0);
}

void fn_1_568(s16 mode, s16 frameNo)
{
    M510Game *game = lbl_1_bss_0;

    fn_1_1310(game);
    game->mode = 8;
    fn_1_E54(game, 0);
}

// the original does not inline these small wrappers into their callers
#pragma dont_inline on
s32 fn_1_5B4(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_5DC(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_604(s32 seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_634(s32 seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_664(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_6BC(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_6E4(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_714(void)
{
    HuAudAllStop();
}

s32 fn_1_734(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_75C(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_784(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}
#pragma dont_inline reset

void fn_1_7B4(M510Game *game, OMOBJMAN *objman)
{
    s32 i;
    M510Player *player;


    memset(game, 0, sizeof(M510Game));
    game->objman = objman;
    game->timer = 0x5DC;
    game->unk2530 = -1;
    game->jingleId = -1;
    game->sfxId = -1;
    game->isCom = _CheckFlag(0x30002);
    fn_1_959C(&game->light, game);
    fn_1_89B8(&game->camera, game);
    game->remain = 0x1E;
    fn_1_295C(&game->stage, game);
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        fn_1_3A64(player, i, game);
    }
    game->record = GWMgRecordGet(1);
    if (lbl_1_bss_0->isCom == 0) {
        fn_1_CE04(&game->score, 1, 0);
        game->score.value = game->record;
        fn_1_D354(&game->score, 1);
    }
    Hu3DShadowCreate(2.0f, 400.0f, 100000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowSizeSet(0xF0);
    Hu3DShadowPosSet(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48);
    fn_1_9B0C(game);
    for (i = 0; i < 0x1E; i++) {
        game->sched[i] = 2;
    }
    fn_1_9B8(game, 0);
    fn_1_9B8(game, 1);
    fn_1_9B8(game, 3);
    game->schedIdx = 0;
#ifdef TARGET_PC
    /* WS5: the stadium backdrop and floor end short of the widened edges; a pale teal clear colour instead of black wedges */
    Hu3DBGColorSet(0xA0, 0xD6, 0xBE);
#else
    Hu3DBGColorSet(0, 0, 0);
#endif
    WipeCreate(1, 5, 0x3C);
    Hu3DNoSyncSet(1);
}

void fn_1_9B8(M510Game *game, s16 type)
{
    s16 count;
    s16 a;
    s16 b;
    s16 c;
    s32 r;

    count = lbl_1_data_54[type];
    do {
        a = frand() % 10;
        b = (frand() % 10) + 10;
        c = (frand() % 10) + 20;
        r = frand() % 10000;
        switch (type) {
        case 2:
            break;
        case 0:
            if ((count & 1) != 0) {
                if (fn_1_C6C(game, a, 0) != 0) {
                    game->sched[a] = 0;
                    count--;
                }
            } else if (fn_1_C6C(game, c, 0) != 0) {
                game->sched[c] = 0;
                count--;
            }
            break;
        case 1:
            if (r < 0x3E8) {
                if (fn_1_C6C(game, a, 1) != 0) {
                    game->sched[a] = 1;
                    count--;
                }
            } else if (r < 0xFA0) {
                if (fn_1_C6C(game, b, 1) != 0) {
                    game->sched[b] = 1;
                    count--;
                }
            } else if (fn_1_C6C(game, c, 1) != 0) {
                game->sched[c] = 1;
                count--;
            }
            break;
        case 3:
            if (r < 0x3E8) {
                if (fn_1_C6C(game, a, 3) != 0) {
                    game->sched[a] = 3;
                    count--;
                }
            } else if (r < 0xFA0) {
                if (fn_1_C6C(game, b, 3) != 0) {
                    game->sched[b] = 3;
                    count--;
                }
            } else if (fn_1_C6C(game, c, 3) != 0) {
                game->sched[c] = 3;
                count--;
            }
            break;
        }
    } while (count > 0);
}

s32 fn_1_C6C(M510Game *game, s16 idx, s16 type)
{
    if (idx <= 0) {
        if (type != 2) {
            return 0;
        }
        if (game->sched[idx] != 2) {
            return 0;
        }
        if (game->sched[idx + 1] == (u8)type) {
            return 0;
        }
    } else if (idx >= 0x1D) {
        if (game->sched[idx] != 2) {
            return 0;
        }
        if (game->sched[idx - 1] == (u8)type) {
            return 0;
        }
    } else {
        if (game->sched[idx] != 2) {
            return 0;
        }
        if (game->sched[idx - 1] == (u8)type) {
            return 0;
        }
        if (game->sched[idx + 1] == (u8)type) {
            return 0;
        }
    }
    return 1;
}

void fn_1_D84(M510Game *game)
{
    s32 i;
    M510Player *player;

    fn_1_A454(game);
    if (lbl_1_bss_0->isCom == 0) {
        fn_1_D1AC(&game->score);
    }
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        fn_1_3CCC(player);
    }
    fn_1_2F8C(&game->stage);
    fn_1_8BEC(&game->camera);
    fn_1_9614(&game->light);
    if (game->unk2530 >= 0) {
        GameMesKill(game->unk2530);
    }
    GameMesClose();
    memset(game, 0, sizeof(M510Game));
    HuAudAllStop();
}

s32 fn_1_E54(M510Game *game, s32 arg)
{
    u16 i;
    M510Player *player;
    M510Pitch *pitch;
    s32 ret;
    s32 idle;
    s16 val;

    ret = 0;
    fn_1_9668(&game->light);
    fn_1_8C1C(&game->camera);
    fn_1_3020(&game->stage);
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        fn_1_3D34(player);
    }
    if (game->mode == 4) {
        idle = 1;
        for (i = 0; i < 4; i++) {
            player = &game->player[i];
            pitch = &player->pitch;
            if (pitch->state != 0) {
                idle = 0;
                break;
            }
        }
        if (game->remain <= 0) {
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                if (player->ball.count != 0) {
                    break;
                }
            }
            if (i == 4) {
                ret = 1;
            }
        } else {
            if (idle != 0) {
                val = game->sched[game->schedIdx++];
                for (i = 0; i < 4; i++) {
                    player = &game->player[i];
                    pitch = &player->pitch;
                    pitch->type = val;
                    pitch->request = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                pitch = &player->pitch;
                if (pitch->state == 3) {
                    if (game->remain != 0) {
                        game->remain--;
                    }
                    break;
                }
            }
        }
    }
    if (lbl_1_bss_0->isCom == 0) {
        fn_1_D234(&game->score);
    }
    if (MgSeqModeGet() == 5 && game->timer != 0) {
        game->timer--;
    }
    game->frame++;
    return ret;
}

void fn_1_1074(M510Game *game)
{
    GXColor red = { 0xFF, 0x00, 0x00, 0xFF };
    Vec v;
    s32 step;
    Vec p0;
    GXColor blue = { 0x00, 0x00, 0xFF, 0xFF };
    Vec p1;
    M510Player *player;
    M510BallItem *item;
    M510Path *path;
    GXColor green = { 0x00, 0xFF, 0x00, 0xFF };
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        item = &player->ball.item[0];
        if (item->active == 0 || item->path.count == 0) {
            item = &player->ball.item[1];
        }
        if (item->active != 0) {
            path = &item->path;
            if (path->count != 0) {
                step = path->cum[path->count - 1] / 50;
                for (j = 0; j < 50; j++) {
                    fn_1_C70C(&p0, path, step * j, 0.5f);
                    fn_1_C70C(&p1, path, step * (j + 1), 0.5f);
                    fn_1_2148(&p0, &p1, &red);
                }
                for (j = 0; j < path->count; j++) {
                    v = path->pts[j];
                    fn_1_2220(&v, 10.0f, &blue);
                }
            }
            fn_1_2220(&item->pos, 20.0f, &green);
        }
    }
}

s32 fn_1_1274(M510Game *game)
{
    return fn_1_966C(game);
}

s32 fn_1_129C(M510Game *game)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        M510Player *player = &game->player[i];
        fn_1_D354(&player->score, 1);
        player->model.enable = 1;
    }
    return 1;
}

s32 fn_1_1308(M510Game *game)
{
    return 1;
}

s32 fn_1_1310(M510Game *game)
{
    return fn_1_A4F4(game);
}

void fn_1_1338(HU3DMODEL *modelP, Mtx mtx)
{
    s32 i;

    GXLoadPosMtxImm(mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);
    for (i = 0; i < lbl_1_bss_8; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
        GXPosition3f32(lbl_1_bss_6010[i].p[0].x, lbl_1_bss_6010[i].p[0].y, lbl_1_bss_6010[i].p[0].z);
        GXColor4u8(lbl_1_bss_80E[i].r, lbl_1_bss_80E[i].g, lbl_1_bss_80E[i].b, lbl_1_bss_80E[i].a);
        GXPosition3f32(lbl_1_bss_6010[i].p[1].x, lbl_1_bss_6010[i].p[1].y, lbl_1_bss_6010[i].p[1].z);
        GXColor4u8(lbl_1_bss_80E[i].r, lbl_1_bss_80E[i].g, lbl_1_bss_80E[i].b, lbl_1_bss_80E[i].a);
    }
    for (i = 0; i < lbl_1_bss_A; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
        GXPosition3f32(lbl_1_bss_3C10[i].p[0].x, lbl_1_bss_3C10[i].p[0].y, lbl_1_bss_3C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[1].x, lbl_1_bss_3C10[i].p[1].y, lbl_1_bss_3C10[i].p[1].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[2].x, lbl_1_bss_3C10[i].p[2].y, lbl_1_bss_3C10[i].p[2].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[0].x, lbl_1_bss_3C10[i].p[0].y, lbl_1_bss_3C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
    }
    for (i = 0; i < lbl_1_bss_C; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
        GXPosition3f32(lbl_1_bss_C10[i].p[0].x, lbl_1_bss_C10[i].p[0].y, lbl_1_bss_C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[1].x, lbl_1_bss_C10[i].p[1].y, lbl_1_bss_C10[i].p[1].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[2].x, lbl_1_bss_C10[i].p[2].y, lbl_1_bss_C10[i].p[2].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[3].x, lbl_1_bss_C10[i].p[3].y, lbl_1_bss_C10[i].p[3].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[0].x, lbl_1_bss_C10[i].p[0].y, lbl_1_bss_C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
    }
    lbl_1_bss_8 = lbl_1_bss_A = lbl_1_bss_C = 0;
}

void fn_1_2148(Vec *a, Vec *b, GXColor *color)
{
    if (lbl_1_bss_8 < 0x100) {
        lbl_1_bss_6010[lbl_1_bss_8].p[0] = *a;
        lbl_1_bss_6010[lbl_1_bss_8].p[1] = *b;
        lbl_1_bss_80E[lbl_1_bss_8] = *color;
        lbl_1_bss_8++;
    }
}

void fn_1_2220(Vec *pos, float size, GXColor *color)
{
    Vec p0;
    Vec p1;
    Vec p2;

    if (lbl_1_bss_A < 0x100) {
        p0.x = pos->x;
        p0.y = pos->y;
        p0.z = pos->z - size;
        p1.x = pos->x + size;
        p1.y = pos->y;
        p1.z = pos->z + size;
        p2.x = pos->x - size;
        p2.y = pos->y;
        p2.z = pos->z + size;
        lbl_1_bss_3C10[lbl_1_bss_A].p[0] = p0;
        lbl_1_bss_3C10[lbl_1_bss_A].p[1] = p1;
        lbl_1_bss_3C10[lbl_1_bss_A].p[2] = p2;
        lbl_1_bss_40E[lbl_1_bss_A] = *color;
        lbl_1_bss_A++;
    }
}

void fn_1_2390(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color)
{
    if (lbl_1_bss_C < 0x100) {
        lbl_1_bss_C10[lbl_1_bss_C].p[0] = *a;
        lbl_1_bss_C10[lbl_1_bss_C].p[1] = *b;
        lbl_1_bss_C10[lbl_1_bss_C].p[2] = *c;
        lbl_1_bss_C10[lbl_1_bss_C].p[3] = *d;
        lbl_1_bss_E[lbl_1_bss_C] = *color;
        lbl_1_bss_C++;
    }
}

// NONMATCHING: one fmuls operand order (inline sqrtf), 99.5%
void fn_1_24D0(Quaternion *out, Vec *a, Vec *b)
{
    Quaternion q;
    Vec cross;
    float dot;
    float s;

    VECCrossProduct(a, b, &cross);
    dot = VECDotProduct(a, b);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        s = sqrtf(2.0f * (1.0f + dot));
        q.x = cross.x / s;
        q.y = cross.y / s;
        q.z = cross.z / s;
        q.w = s * 0.5f;
    }
    else if (dot < 0.0f) {
        q.x = 0.0f;
        q.y = 1.0f;
        q.z = 0.0f;
        q.w = 0.0f;
    }
    else {
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
    }
    *out = q;
}

float fn_1_2840(float start, float end, float time)
{
    float result = fmodf(end - start, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    result = fmodf(start + (time * result), 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

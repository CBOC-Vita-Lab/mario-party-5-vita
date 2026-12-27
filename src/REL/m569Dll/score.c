#ifdef TARGET_PC
#include "port/ws_overrides.h"
#endif
#include "REL/m569Dll.h"

#define _MATH_H
double sin(double x);
double cos(double x);

typedef struct M569Color_s {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} M569Color;

// Score roulette work (size 0x14)
typedef struct M569ScoreDisp_s {
    /* 0x00 */ MGSCORE *score;
    /* 0x04 */ s32 no;
    /* 0x08 */ s32 value;
    /* 0x0C */ s32 state;
    /* 0x10 */ s32 timer;
} M569ScoreDisp;

// Coin block that drops in over a player (size 0x1C)
typedef struct M569ScoreBlock_s {
    /* 0x00 */ s16 mdlId;
    /* 0x02 */ s16 parManId;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ s32 state;
    /* 0x14 */ s32 coin;
    /* 0x18 */ s16 playerNo;
} M569ScoreBlock;

// Confetti piece (size 0x3C)
typedef struct M569Confetti_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 landed;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ HuVecF rot;
    /* 0x2C */ HuVecF rotVel;
    /* 0x38 */ M569Color color;
} M569Confetti;

// Confetti manager (size 0xC)
typedef struct M569ConfettiMan_s {
    /* 0x00 */ s16 mdlId;
    /* 0x02 */ s16 hookId;
    /* 0x04 */ float floorY;
    /* 0x08 */ s32 count;
} M569ConfettiMan;

// Falling coin (size 0x44)
typedef struct M569Coin_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 first;
    /* 0x08 */ s32 hold;
    /* 0x0C */ HuVecF pos;
    /* 0x18 */ HuVecF vel;
    /* 0x24 */ HuVecF rot;
    /* 0x30 */ HuVecF rotVel;
    /* 0x3C */ float floorY;
    /* 0x40 */ s32 delay;
} M569Coin;

HuVecF lbl_1_data_3C0[4] = {
    { -300.0f, 350.0f, -50.0f },
    { -100.0f, 350.0f, -50.0f },
    { 100.0f, 350.0f, -50.0f },
    { 300.0f, 350.0f, -50.0f },
};

M569Color lbl_1_data_3F0[4] = {
    { 0xFF, 0xC0, 0xCC, 0xFF },
    { 0xFF, 0xFF, 0x99, 0xFF },
    { 0xB2, 0xFF, 0xFF, 0xFF },
    { 0x99, 0xFF, 0xC0, 0xFF },
};

HU3DPARMANPARAM lbl_1_data_400 = {
    0x32,
    0,
    20.0f,
    100.0f,
    0.0f,
    { 0.0f, 0.0f, 0.0f },
    1.0f,
    0.0f,
    100.0f,
    0.97f,
    1,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0xFF, 0xFF, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

s32 lbl_1_bss_16C;
s16 lbl_1_bss_170;
s32 lbl_1_bss_174;
s16 lbl_1_bss_178;
M569Coin lbl_1_bss_17C[0x90];
M569ConfettiMan lbl_1_bss_27BC;
M569Confetti lbl_1_bss_27C8[0xC8];
M569ScoreDisp *lbl_1_bss_56A8[2];
M569ScoreBlock *lbl_1_bss_56B0[4];

void fn_1_87D4(void)
{
    HuVecF pos;
    MGSCORE *score;
    OMOBJ *obj;
    s32 i;

    for (i = 0; i < 2; i++) {
        score = MgScoreCreate(0x960034, -1, 1);
        MgScoreMaxDigitSet(score, 2);
        Hu3D3Dto2D(&lbl_1_data_D8[i + 2], (s16)lbl_1_bss_34.no, &pos);
        MgScorePosSet(score, pos.x - 15.0f, pos.y);
        MgScoreColorSet(score, 0xFF, 0xFF, 0xFF);
        HuSprGrpDrawNoSet(score->grpId, 0x40);
#ifdef TARGET_PC
        HuSprGrpWsSet(score->grpId, PORT_WSA_CENTRE);   /* 16:9: placed on a 3D point (Hu3D3Dto2D) */
#endif
        obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 0, 0, -1, fn_1_8978);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x14, 0x10000000);
        lbl_1_bss_56A8[i] = obj->data;
        lbl_1_bss_56A8[i]->no = i;
        lbl_1_bss_56A8[i]->score = score;
        lbl_1_bss_56A8[i]->value = 0;
        lbl_1_bss_56A8[i]->state = 0;
    }
    HuSprExecLayerSet(0x40, 2);
}

void fn_1_8978(OMOBJ *obj)
{
    M569ScoreDisp *work = obj->data;

    switch (work->state) {
        case 0:
            break;
        case 1:
            MgScoreDispOn(work->score);
            work->state = 2;
            work->timer = 0x5A;
            lbl_1_bss_16C = HuAudFXPlay(0x1D);
            break;
        case 2:
            MgScoreValueSet(work->score, frandmod(0x64));
            work->timer--;
            if (work->timer == 0) {
                MgScoreValueSet(work->score, work->value);
                work->state = 3;
                HuAudFXStop(lbl_1_bss_16C);
                if (work->no == 0) {
                    HuAudFXPlay(0x90D);
                } else {
                    HuAudFXPlay(0x90E);
                }
            }
            break;
        case 3:
            break;
    }
}

void fn_1_8A74(s32 no, s32 value)
{
    lbl_1_bss_56A8[no]->value = value;
    lbl_1_bss_56A8[no]->state = 1;
}

s32 fn_1_8AAC(s32 no)
{
    if (lbl_1_bss_56A8[no]->state == 3) {
        return 1;
    }
    return 0;
}

void fn_1_8ADC(void)
{
    OMOBJ *obj;
    s16 mdl;
    s32 i;
    M569Player *player;

    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 1, 0, -1, fn_1_8D78);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x1C, 0x10000000);
        lbl_1_bss_56B0[i] = obj->data;
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C0012, 0x10000000, HEAP_MODEL));
        obj->mdlId[0] = mdl;
        player = lbl_1_bss_F8[i]->data;
        lbl_1_bss_56B0[i]->pos = lbl_1_data_3C0[player->slot];
        lbl_1_bss_56B0[i]->pos.y = 700.0f;
        omSetTra(obj, lbl_1_bss_56B0[i]->pos.x, lbl_1_bss_56B0[i]->pos.y, lbl_1_bss_56B0[i]->pos.z);
        Hu3DModelPosSetV(mdl, &lbl_1_bss_56B0[i]->pos);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 2);
        lbl_1_bss_56B0[i]->playerNo = player->no;
        lbl_1_bss_56B0[i]->mdlId = mdl;
        lbl_1_bss_56B0[i]->parManId = -1;
        lbl_1_bss_56B0[i]->state = 0;
        lbl_1_bss_56B0[i]->coin = player->coin;
        GWMgCoinSet(player->no, player->coin);
    }
    fn_1_9290();
    obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 0, 0, -1, fn_1_8F14);
}

void fn_1_8D78(OMOBJ *obj)
{
    M569ScoreBlock *work = obj->data;
    M569Player *player;

    switch (work->state) {
        case 0:
            obj->work[0] = 0;
            work->pos.y -= 8.0f;
            if (work->pos.y <= 350.0f) {
                work->pos.y = 350.0f;
                work->state = 1;
                HuAudFXPlay(0x90F);
            }
            break;
        case 1:
            if (obj->work[0]++ == 10) {
                Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
                if (work->parManId == -1) {
                    work->parManId = fn_1_8F38(&work->pos);
                }
                if (work->coin != 0) {
                    fn_1_9384(&work->pos, 0x32);
                    player = lbl_1_bss_F8[work->playerNo]->data;
                    fn_1_9C38(&work->pos, player);
                }
                work->state = 2;
                obj->work[0] = 0;
            }
        case 2:
            obj->work[0]++;
            if (obj->work[0] == 0x32 && work->parManId != -1) {
                Hu3DParManKill(work->parManId);
                work->parManId = -1;
            }
            break;
        case 3:
            break;
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

void fn_1_8F14(OMOBJ *obj)
{
    fn_1_91A0();
    fn_1_9A20();
}

s16 fn_1_8F38(HuVecF *pos)
{
    void *data;
    ANIMDATA *anim;
    s16 parMan;

    data = HuDataSelHeapReadNum(0x210002, 0x10000000, HEAP_MODEL);
    anim = HuSprAnimRead(data);
    parMan = Hu3DParManCreate(anim, 0x14, &lbl_1_data_400);
    Hu3DParManRotSet(parMan, 0.0f, 0.0f, 0.0f);
    Hu3DParManPosSet(parMan, pos->x, pos->y, pos->z);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parMan), 5);
    Hu3DParManTimeLimitSet(parMan, 0x32);
    return parMan;
}

void fn_1_9014(HU3DMODEL *model, Mtx *mtx)
{
    Mtx rot;
    Mtx tmp;
    HU3DMODEL *mdl;
    HSFMATERIAL *mat;
    M569Confetti *piece;
    s32 i;
    s32 j;
    HSFDATA *hsf;

    Hu3DModelObjDrawInit();
    mdl = &Hu3DData[lbl_1_bss_27BC.mdlId];
    hsf = mdl->hsf;
    for (i = 0; i < 0xC8; i++) {
        piece = &lbl_1_bss_27C8[i];
        if (piece->active != 0) {
            MTXRotRad(tmp, 'z', 0.017453292f * piece->rot.z);
            MTXRotRad(rot, 'x', 0.017453292f * piece->rot.x);
            MTXConcat(tmp, rot, rot);
            MTXRotRad(tmp, 'y', 0.017453292f * piece->rot.y);
            MTXConcat(tmp, rot, rot);
            MTXTrans(tmp, piece->pos.x, piece->pos.y, piece->pos.z);
            MTXConcat(tmp, rot, rot);
            MTXConcat(*mtx, rot, rot);
            Hu3DModelObjDraw(lbl_1_bss_27BC.mdlId, "m569_ef2", rot);
            for (j = 0, mat = hsf->material; j < hsf->materialNum; j++, mat++) {
                mat->color[0] = piece->color.r;
                mat->color[1] = piece->color.g;
                mat->color[2] = piece->color.b;
            }
        }
    }
}

void fn_1_91A0(void)
{
    s32 i;
    M569Confetti *piece;

    if (lbl_1_bss_27BC.count != 0) {
        for (i = 0; i < 0xC8; i++) {
            piece = &lbl_1_bss_27C8[i];
            if (piece->active != 0 && piece->landed == 0) {
                PSVECAdd(&piece->pos, &piece->vel, &piece->pos);
                PSVECAdd(&piece->rot, &piece->rotVel, &piece->rot);
                if (piece->pos.y <= lbl_1_bss_27BC.floorY) {
                    piece->pos.y = lbl_1_bss_27BC.floorY;
                    piece->rot.x = -90.0f;
                    piece->rot.z = 0.0f;
                    piece->landed = 1;
                }
            }
        }
    }
}

void fn_1_9290(void)
{
    s32 i;

    lbl_1_bss_27BC.mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C0013, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_27BC.mdlId, 1);
    lbl_1_bss_27BC.hookId = Hu3DHookFuncCreate(fn_1_9014);
    Hu3DModelLayerSet(lbl_1_bss_27BC.hookId, 4);
    lbl_1_bss_27BC.floorY = 0.1f;
    lbl_1_bss_27BC.count = 0;
    for (i = 0; i < 0xC8; i++) {
        lbl_1_bss_27C8[i].active = 0;
        lbl_1_bss_27C8[i].landed = 0;
    }
}

void fn_1_9384(HuVecF *pos, s32 count)
{
    M569Confetti *piece;
    float angY;
    s32 i;
    float dist;
    s32 n;
    float angX;

    n = 0;
    for (i = 0; i < 0xC8; i++) {
        if (n == count) {
            break;
        }
        piece = &lbl_1_bss_27C8[i];
        if (piece->active == 0) {
            piece->active = 1;
            n++;
            lbl_1_bss_27BC.count++;
            dist = (s32)frandmod(0x12C0) / 100.0f;
            angY = (s32)frandmod(0x168);
            angX = (s32)frandmod(0x168);
            piece->pos.x = pos->x + (dist * (sin((3.141592653589793 * angX) / 180.0) * cos((3.141592653589793 * angY) / 180.0)));
            piece->pos.y = pos->y + (dist * -sin((3.141592653589793 * angY) / 180.0));
            piece->pos.z = pos->z + (dist * (cos((3.141592653589793 * angX) / 180.0) * cos((3.141592653589793 * angY) / 180.0)));
            piece->vel.x = 0.8f * ((s32)(frandmod(0xC9) - 0x64) / 100.0f);
            piece->vel.y = -6.5f * ((s32)frandmod(0x64) / 100.0f);
            if (piece->vel.y > -2.6000001f) {
                piece->vel.y = -2.6000001f;
            }
            piece->vel.z = 0.5f * ((s32)(frandmod(0xC9) - 0x64) / 100.0f);
            piece->rot.x = piece->rot.y = piece->rot.z = 0.0f;
            piece->rotVel.x = 14.0f * ((s32)(frandmod(0xC9) - 0x64) / 100.0f);
            piece->rotVel.y = 14.0f * ((s32)(frandmod(0xC9) - 0x64) / 100.0f);
            piece->rotVel.z = 14.0f * ((s32)(frandmod(0xC9) - 0x64) / 100.0f);
            piece->color = lbl_1_data_3F0[frandmod(4)];
        }
    }
}

void fn_1_986C(HU3DMODEL *model, Mtx *mtx)
{
    HSFDATA *hsf;
    Mtx rot;
    Mtx tmp;
    M569Coin *coin;
    s32 i;
    HU3DMODEL *mdl;

    Hu3DModelObjDrawInit();
    mdl = &Hu3DData[lbl_1_bss_178];
    hsf = mdl->hsf;
    for (i = 0; i < 0x90; i++) {
        coin = &lbl_1_bss_17C[i];
        if (coin->active != 0 && (coin->delay == 0 || coin->first != 0)) {
            MTXRotRad(tmp, 'z', 0.017453292f * coin->rot.z);
            MTXRotRad(rot, 'x', 0.017453292f * coin->rot.x);
            MTXConcat(tmp, rot, rot);
            MTXRotRad(tmp, 'y', 0.017453292f * coin->rot.y);
            MTXConcat(tmp, rot, rot);
            MTXScale(tmp, 0.5f, 0.5f, 0.5f);
            MTXConcat(tmp, rot, rot);
            MTXTrans(tmp, coin->pos.x, coin->pos.y, coin->pos.z);
            MTXConcat(tmp, rot, rot);
            MTXConcat(*mtx, rot, rot);
            Hu3DModelObjDraw(lbl_1_bss_178, "coin-coin_1", rot);
        }
    }
}

void fn_1_9A20(void)
{
    s32 i;
    M569Coin *coin;

    if (lbl_1_bss_174 != 0) {
        for (i = 0; i < 0x90; i++) {
            coin = &lbl_1_bss_17C[i];
            if (coin->active != 0 && coin->hold == 0) {
                if (coin->delay == 0) {
                    coin->vel.y -= 1.96f;
                    PSVECAdd(&coin->pos, &coin->vel, &coin->pos);
                    PSVECAdd(&coin->rot, &coin->rotVel, &coin->rot);
                    if (coin->pos.y <= coin->floorY) {
                        HuAudFXPlay(7);
                        CharEffectCoinGlowCreate((s16)lbl_1_bss_34.no, &coin->pos);
                        coin->active = 0;
                    }
                } else {
                    coin->delay--;
                }
            }
        }
    }
}

void fn_1_9B2C(void)
{
    s32 i;

    lbl_1_bss_178 = Hu3DModelCreate(HuDataSelHeapReadNum(0x990000, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_178, 1);
    Hu3DModelScaleSet(lbl_1_bss_178, 0.5f, 0.5f, 0.5f);
    lbl_1_bss_170 = Hu3DHookFuncCreate(fn_1_986C);
    Hu3DModelLayerSet(lbl_1_bss_170, 4);
    lbl_1_bss_174 = 0;
    for (i = 0; i < 0x90; i++) {
        lbl_1_bss_17C[i].active = 0;
        lbl_1_bss_17C[i].hold = 0;
    }
}

void fn_1_9C38(HuVecF *pos, M569Player *player)
{
    M569Coin *coin;
    s32 n;
    s32 i;
    float height;

    height = CharModelHeightGet(player->charNo);
    n = 0;
    for (i = 0; i < 0x90; i++) {
        if (n == player->coin) {
            break;
        }
        coin = &lbl_1_bss_17C[i];
        if (coin->active == 0) {
            coin->active = 1;
            coin->delay = (n * 4) + 0xF;
            if (n == 0) {
                coin->first = 1;
            } else {
                coin->first = 0;
            }
            n++;
            lbl_1_bss_174++;
            coin->pos = *pos;
            coin->vel.x = 0.0f;
            coin->vel.y = 0.0f;
            coin->vel.z = 0.0f;
            coin->rot.x = coin->rot.y = coin->rot.z = 0.0f;
            coin->rot.y = (s32)frandmod(0x168);
            coin->rotVel.x = coin->rotVel.y = coin->rotVel.z = 0.0f;
            coin->rotVel.y = 15.0f;
            coin->floorY = height;
        }
    }
}

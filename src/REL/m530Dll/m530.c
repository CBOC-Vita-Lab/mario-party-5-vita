#include "REL/m530Dll.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_120(void);
void fn_1_1DC(s16 mode, s16 frameNo);
void fn_1_C00(s16 mode, s16 frameNo);
void fn_1_C58(s16 mode, s16 frameNo);
void fn_1_CE0(s16 mode, s16 frameNo);
void fn_1_D00(s16 mode, s16 frameNo);
void fn_1_DAC(s16 mode, s16 frameNo);
void fn_1_DDC(s16 mode, s16 frameNo);
void fn_1_F48(s16 mode, s16 frameNo);
void fn_1_F4C(OMOBJ *obj);
void fn_1_FB0(OMOBJ *obj);
void fn_1_10E8(OMOBJ *obj, s32 motNo);
void fn_1_11DC(void);
void fn_1_1524(void);
void fn_1_15C8(void);
void fn_1_1648(s32 team);
void fn_1_16D8(OMOBJ *obj);
void fn_1_1768(void);

void fn_1_1A50(Vec *pos, s16 *vol, s16 *pan);
void fn_1_1B78(Vec *pos, s16 seId);
void fn_1_1CA0(void);
M530Camera *fn_1_1CF4(M530Camera *src);
void fn_1_1DE0(M530Camera *camera);
s16 fn_1_1E30(M530Light *light);
void fn_1_1E8C(OMOBJ *obj);
void fn_1_2304(M530Camera *camera);
void fn_1_23B0(M530Camera *camera);
void fn_1_23E0(M530Camera *camera);
void fn_1_2AA4(M530Camera *camera);
void fn_1_2EA8(OMOBJ *obj);
OMOBJ *MgCameraMoveEntry(M530Camera *camera, M530Camera *dest, f32 time);
s32 fn_1_31C0(OMOBJ *obj);
void fn_1_31F4(OMOBJ *obj);
void fn_1_3228(OMOBJ *obj);
void fn_1_3370(M530Camera *camera, u32 time, u32 amp);
f32 fn_1_342C(s16 pad);
f32 fn_1_35B0(s16 pad);
void fn_1_36C0(OMOBJ *obj);
void fn_1_3770(OMOBJ *obj);
OMOBJ *fn_1_37A8(void (**funcTbl)(OMOBJ *));
void MgFlowSet(OMOBJ *obj, s32 step);
void MgFlowNext(OMOBJ *obj);
s32 fn_1_3948(OMOBJ *obj);
s32 fn_1_3964(OMOBJ *obj, s32 step);
void fn_1_39B0(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record);
s32 fn_1_39E4(OMOBJ *obj);
void fn_1_3A20(OMOBJ *obj);
void fn_1_3A60(void);
void fn_1_3A64(OMOBJ *obj);
void fn_1_3ADC(OMOBJ *obj);
void fn_1_3B40(OMOBJ *obj, s16 type, s16 sub);
void fn_1_3BFC(OMOBJ *obj);
void fn_1_3CB0(OMOBJ *obj);
void fn_1_3D64(OMOBJ *obj);
void fn_1_3E04(M530Player *player, s16 no);
s32 fn_1_3ED0(Vec *pos, Vec *target, Vec *rot, f32 speed);
f32 fn_1_3FF4(f32 from, f32 to, f32 step);
s32 fn_1_4164(Vec *a, Vec *b, Vec *c, f32 radius);
void fn_1_439C(Vec *a, Vec *b, Vec *c, Vec *out);
f32 fn_1_4414(Vec *normal, Vec *origin, Vec *point);
s32 fn_1_4458(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out);

// player.c
void fn_1_6D7C(OMOBJ *obj);
void fn_1_6740(void);
void fn_1_6868(void);
void fn_1_69B4(void);
void fn_1_8434(OMOBJ *obj);
// kinomi.c
void fn_1_45A0(void);

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (*ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (*dtors)();
        dtors++;
    }
}

char lbl_1_data_0[] = "MgCameraMoveEntry : Camera Number Different\n";
char lbl_1_data_2D[] = "MgFlowSet : Value is Max Over\n";
char lbl_1_data_4C[] = "MgFlowNext : Value is Max Over\n";

M530Camera lbl_1_data_6C = {
    1, 1, 0.0f, 0.0f, 0.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    0.0f, 0.0f, 0.0f, 0.0f,
};

Vec lbl_1_data_B4 = { 0.0f, 0.0f, 0.0f };

unsigned int lbl_1_data_C0[15] = {
    0x8C0000, 0x8C0001, 0x8C0002, 0x8C0040, 0x8C0021, 0x8C0041, 0x870058, 0x8C004A,
    0x8C004B, 0x870056, 0x870057, 0x8C000E, 0x8C0006, 0x8C0007, 0,
};

s32 lbl_1_data_FC[4] = { 0x46, 0x3C, 0x1F6, 0x3C };

MGSEQ_PARAM lbl_1_data_10C = {
    0x1E,
    0,
    fn_1_1DC,
    fn_1_C00,
    NULL,
    fn_1_CE0,
    fn_1_D00,
    fn_1_DAC,
    fn_1_DDC,
    NULL,
    fn_1_F48,
};

s32 lbl_1_bss_0;
M530Light lbl_1_bss_4;
s16 lbl_1_bss_20[2];
MGSCORE *lbl_1_bss_24[2];
s16 lbl_1_bss_2C[2];
s16 lbl_1_bss_30[2];
f32 lbl_1_bss_34[2];
s16 lbl_1_bss_3C;
OMOBJ **lbl_1_bss_40;
s16 lbl_1_bss_44[4];
M530Team lbl_1_bss_4C[2];
M530Camera lbl_1_bss_6C;
s16 lbl_1_bss_B4;
OMOBJMAN *lbl_1_bss_B8;

void ObjectSetup(void)
{
    lbl_1_bss_B8 = omInitObjMan(200, 0x1000);
    lbl_1_bss_B4 = -1;
    omGameSysInit(lbl_1_bss_B8);
    MgSeqCreate(&lbl_1_data_10C);
    MgSeqModeHookAdd(4, fn_1_C58);
    lbl_1_bss_3C = -1;
}

void fn_1_120(void)
{
    M530Player *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_40[i]->data;
        player->side = player->team & 1;
        (&lbl_1_bss_4C[player->team / 2].member0)[player->side] = i;
        player->team /= 2;
    }
    lbl_1_bss_4C[0].score = 0;
    lbl_1_bss_4C[1].score = 0;
}

// NONMATCHING: register allocation of locals / frame size
void fn_1_1DC(s16 mode, s16 frameNo)
{
    static const s32 lbl_1_rodata_8C[3] = { 0x580000, 0x580003, 0x580004 };
    M530Player *player;
    OMOBJ *obj;
    register f32 sq;
    register f32 dz;
    register f32 dx;
    register f32 dy;
    register f32 ang;
    f32 mtx[4][4];
    register f32 xv;
    register f32 yv;
    f32 zv;
    s16 lightId;
    s32 i;
    s16 n;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++) {
        lbl_1_bss_44[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_8C[i], 0x10000000, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_44[i], 0);
        Hu3DModelAttrSet(lbl_1_bss_44[i], 1);
        Hu3DModelPosSet(lbl_1_bss_44[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_44[i], 0.0f, 0.0f, 0.0f);
        if (i == 0) {
            Hu3DModelAttrSet(lbl_1_bss_44[0], 0x40000002);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_44[i], 0x40000001);
        }
        Hu3DModelAttrReset(lbl_1_bss_44[i], 1);
    }
    Hu3DMotionCalc(lbl_1_bss_44[0]);
    PSMTXTrans(Hu3DData[lbl_1_bss_44[1]].mtx, 0.0f, 2000.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_44[1], 0.0f, -2000.0f, 0.0f);
    Hu3DCameraCreate(lbl_1_data_6C.no);
    Hu3DCameraViewportSet(lbl_1_data_6C.no, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DModelCameraInfoSet(lbl_1_bss_44[0], lbl_1_data_6C.no);
    Hu3DCameraPosGet(lbl_1_data_6C.no, &lbl_1_data_6C.pos, &lbl_1_data_6C.up, &lbl_1_data_6C.target);
    Hu3DCameraPerspectiveGet(lbl_1_data_6C.no, &lbl_1_data_6C.fov, &lbl_1_data_6C.near, &lbl_1_data_6C.far);
    dx = lbl_1_data_6C.pos.x - lbl_1_data_6C.target.x;
    dy = lbl_1_data_6C.pos.y - lbl_1_data_6C.target.y;
    dz = lbl_1_data_6C.pos.z - lbl_1_data_6C.target.z;
    sq = (dz * dz) + ((dx * dx) + (dy * dy));
    lbl_1_data_6C.dist = sqrtf(sq);
    ang = M530_RAD2DEG(atan2(dz, dx));
    lbl_1_data_6C.rotY = -(ang - 90.0f);
    for (j = 0; j < 4; j++) {
        for (k = 0; k < 4; k++) {
            mtx[j][k] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M530_DEG2RAD(-ang));
    mtx[2][0] = -sin(M530_DEG2RAD(-ang));
    mtx[0][2] = sin(M530_DEG2RAD(-ang));
    mtx[1][1] = mtx[3][3] = 1.0f;
    xv = (dz * mtx[2][0]) + ((dx * mtx[0][0]) + (dy * mtx[1][0]));
    yv = (dz * mtx[2][1]) + ((dx * mtx[0][1]) + (dy * mtx[1][1]));
    zv = (dz * mtx[2][3]) + ((dx * mtx[0][3]) + (dy * mtx[1][3]));
    lbl_1_data_6C.rotX = -M530_RAD2DEG(atan2(yv, xv));
    lbl_1_data_6C.rotZ = 0.0f;
    fn_1_1DE0(&lbl_1_data_6C);
    Hu3DModelLightInfoSet(lbl_1_bss_44[0], 1);
    lightId = Hu3DModelLightIdGet(lbl_1_bss_44[0], "light1");
    Hu3DGLightParamGet(lightId, &lbl_1_bss_4.pos, &lbl_1_bss_4.dir, &lbl_1_bss_4.color);
    Hu3DShadowCreate(lbl_1_data_6C.fov, lbl_1_data_6C.near, lbl_1_data_6C.far);
    Hu3DShadowTPLvlSet(0.35f);
    Hu3DShadowPosSet(&lbl_1_bss_4.pos, &lbl_1_data_6C.up, &lbl_1_data_B4);
    Hu3DModelShadowMapObjSet(lbl_1_bss_44[0], "planet");
    Hu3DModelShadowMapSet(lbl_1_bss_44[2]);
    omMakeGroupEx(lbl_1_bss_B8, 0, 4);
    lbl_1_bss_40 = omGetGroupMemberListEx(lbl_1_bss_B8, 0);
    for (n = 0; n < 4; n++) {
        obj = omAddObjEx(lbl_1_bss_B8, 0x2000, 3, 14, 0, fn_1_F4C);
        lbl_1_bss_40[n] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M530Player), 0x10000000);
        player = obj->data;
        player->no = n;
        player->charNo = GwPlayerConf[n].charNo;
        player->padNo = GwPlayerConf[n].padNo;
        player->team = GwPlayerConf[n].grp;
        player->type = GwPlayerConf[n].type;
        player->dif = GwPlayerConf[n].dif;
        player->state = 0;
        player->pos.x = player->pos.y = player->pos.z = 0.0f;
        player->rot.x = player->rot.y = player->rot.z = 0.0f;
        player->win = 0;
        player->espId = -1;
    }
    CharEffectLayerSet(1);
    fn_1_120();
    fn_1_45A0();
    lbl_1_bss_34[0] = 0.0f;
    omAddObjEx(lbl_1_bss_B8, 0x2000, 0, 0, -1, fn_1_16D8)->work[0] = 0;
    fn_1_11DC();
    MgSeqModeNext();
}

void fn_1_C00(s16 mode, s16 frameNo)
{
    if (WipeCheckEnd() == 0 && lbl_1_bss_3C == -1) {
        lbl_1_bss_3C = HuAudSStreamPlay(0x4D);
    }
}

void fn_1_C58(s16 mode, s16 frameNo)
{
    s32 i;
    M530Player *player;

    Hu3DModelAttrReset(lbl_1_bss_44[0], 0x40000002);
    fn_1_1524();
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_40[i]->data;
        if (player->espId != -1) {
            espDispOn(player->espId);
        }
    }
}

void fn_1_CE0(s16 mode, s16 frameNo)
{
    fn_1_6740();
}

void fn_1_D00(s16 mode, s16 frameNo)
{
    s32 i;
    M530Player *player;

    if (frameNo == 0) {
        if (lbl_1_bss_3C != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_3C, 100);
        }
        fn_1_69B4();
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_40[i]->data;
            if (player->espId != -1) {
                espKill(player->espId);
            }
        }
        fn_1_1768();
    }
}

void fn_1_DAC(s16 mode, s16 frameNo)
{
    if (frameNo == 120) {
        MgSeqModeNext();
    }
}

void fn_1_DDC(s16 mode, s16 frameNo)
{
    M530Player *player;
    OMOBJ *obj;
    s32 i;

    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_40[i]->data;
            CharModelAttrReset(player->charNo, 0x40000001);
            CharModelAttrReset(player->charNo, 0x40000002);
            if (player->win != 0) {
                CharMotionSet(player->charNo, lbl_1_bss_40[i]->mtnId[12]);
            } else {
                CharMotionSet(player->charNo, lbl_1_bss_40[i]->mtnId[13]);
                if (lbl_1_bss_0 == 0) {
                    obj = omAddObjEx(lbl_1_bss_B8, 0x2000, 0, 0, -1, fn_1_FB0);
                    obj->work[0] = player->no;
                    obj->work[1] = 13;
                }
            }
        }
    }
    if (lbl_1_bss_0 != 0) {
        if (frameNo == 0) {
            HuAudFXPlay(0x7A1);
        }
        fn_1_6868();
    }
}

void fn_1_F48(s16 mode, s16 frameNo)
{
}

void fn_1_F4C(OMOBJ *obj)
{
    M530Player *player = obj->data;

    switch (player->side) {
        case 0:
            fn_1_6D7C(obj);
            break;
        case 1:
            fn_1_8434(obj);
            break;
    }
}

void fn_1_FB0(OMOBJ *obj)
{
    M530Player *player;
    s16 vol;
    s16 pan;
    s16 extra;
    s16 mdl;
    s16 seId;

    player = lbl_1_bss_40[obj->work[0]]->data;
    seId = 0x200;
    extra = CharMotionExtraTimeGet(player->charNo, lbl_1_data_C0[obj->work[1]]);
    mdl = *lbl_1_bss_40[obj->work[0]]->mdlId;
    OSReport("%d : %f\n", player->no, Hu3DMotionTimeGet(mdl));
    if (Hu3DMotionTimeGet(mdl) >= (f32)extra && Hu3DMotionShiftIDGet(mdl) < 0) {
        fn_1_1A50(&player->pos, &vol, &pan);
        CharFXPlayVolPan(player->charNo, seId, vol, pan);
        omDelObjEx(lbl_1_bss_B8, obj);
    }
}

void fn_1_10E8(OMOBJ *obj, s32 motNo)
{
    register M530Player *player;
    register u32 attr;
    register s16 charNo;
    register f32 start;
    register f32 end;

    player = obj->data;
    charNo = player->charNo;
    start = 0.0f;
    end = 10.0f;
    attr = 0x40000001;
    switch (motNo) {
        case 6:
        case 8:
            attr = 0;
            break;
        case 3:
            player->moveState = 0;
            break;
        case 4:
            player->moveState = 1;
            break;
        case 5:
            player->moveState = 2;
            break;
    }
    CharMotionShiftSet(charNo, obj->mtnId[motNo], start, end, attr);
}

void fn_1_11DC(void)
{
    MGSCORE *score;
    s16 spr;
    ANIMDATA *anim;
    f32 x;
    f32 y;
    s32 i;

    for (i = 0; i < 2; i++) {
        x = lbl_1_data_FC[i * 2];
        y = lbl_1_data_FC[i * 2 + 1];
        lbl_1_bss_30[i] = MgScoreWinCreate(112, 40);
        MgScoreWinPosSet(lbl_1_bss_30[i], x, y);
        MgScoreWinDispSet(lbl_1_bss_30[i], 0);
        score = MgScoreCreate(0x960031, -1, 1);
        MgScoreColorSet(score, 255, 216, 21);
        MgScoreMaxDigitSet(score, 2);
        MgScoreValueSet(score, 0);
        MgScorePosSet(score, 14.0f + x, y);
        MgScoreDispOff(score);
        lbl_1_bss_24[i] = score;
        anim = score->digitAnim;
        score = MgScoreCreate(0x960030, -1, 1);
        anim = score->digitAnim;
        MgScoreDispOff(score);
        spr = HuSprCreate(anim, 16, 15);
        lbl_1_bss_20[i] = HuSprGrpCreate(1);
        HuSprGrpMemberSet(lbl_1_bss_20[i], 0, spr);
        HuSprAttrSet(lbl_1_bss_20[i], 0, 4);
        HuSprColorSet(lbl_1_bss_20[i], 0, 255, 255, 255);
        HuSprPosSet(lbl_1_bss_20[i], 0, -8.0f + x, y);
        spr = espEntry(0x58000F, 16, 0);
        espDrawNoSet(spr, 0);
        espPosSet(spr, -32.0f + x, y);
        espDispOff(spr);
        lbl_1_bss_2C[i] = spr;
    }
    MgScoreWinColorSet(lbl_1_bss_30[0], 250, 0, 30);
    MgScoreWinColorSet(lbl_1_bss_30[1], 0, 50, 250);
}

void fn_1_1524(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        MgScoreWinDispSet(lbl_1_bss_30[i], 1);
        espDispOn(lbl_1_bss_2C[i]);
        HuSprAttrReset(lbl_1_bss_20[i], 0, 4);
        MgScoreDispOn(lbl_1_bss_24[i]);
    }
}

void fn_1_15C8(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        espKill(lbl_1_bss_2C[i]);
        HuSprGrpKill(lbl_1_bss_20[i]);
        MgScoreKill(lbl_1_bss_24[i]);
    }
}

void fn_1_1648(s32 team)
{
    if (lbl_1_bss_4C[team].score <= 99) {
        MgScoreValueSet(lbl_1_bss_24[team], lbl_1_bss_4C[team].score);
    } else {
        MgScoreValueSet(lbl_1_bss_24[team], 99);
    }
}

void fn_1_16D8(OMOBJ *obj)
{
    obj->work[0]++;
    lbl_1_bss_34[0] -= 0.09615385f;
    Hu3DModelRotSet(lbl_1_bss_44[1], 0.0f, 0.0f, lbl_1_bss_34[0]);
}

void fn_1_1768(void)
{
    M530Player *player;
    s16 winner[4];
    s16 no;
    s32 i;

    for (i = 0; i < 4; i++) {
        winner[i] = -1;
    }
    if (lbl_1_bss_4C[0].score > lbl_1_bss_4C[1].score) {
        no = lbl_1_bss_4C[0].member0;
        player = lbl_1_bss_40[no]->data;
        player->win = 1;
        winner[no] = player->charNo;
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[no].mgCoinBonus = 10;
        }
        no = lbl_1_bss_4C[0].member1;
        player = lbl_1_bss_40[no]->data;
        player->win = 1;
        winner[no] = player->charNo;
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[no].mgCoinBonus = 10;
        }
    } else if (lbl_1_bss_4C[0].score < lbl_1_bss_4C[1].score) {
        no = lbl_1_bss_4C[1].member0;
        player = lbl_1_bss_40[no]->data;
        player->win = 1;
        winner[no] = player->charNo;
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[no].mgCoinBonus = 10;
        }
        no = lbl_1_bss_4C[1].member1;
        player = lbl_1_bss_40[no]->data;
        player->win = 1;
        winner[no] = player->charNo;
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[no].mgCoinBonus = 10;
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
    lbl_1_bss_0 = 0;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_40[i]->data;
        if (player->win != 0) {
            lbl_1_bss_0 = 1;
        }
    }
}

void fn_1_1A50(Vec *pos, s16 *vol, s16 *pan)
{
    Vec scr;
    register f32 depth;

    Hu3D3Dto2D(pos, lbl_1_data_6C.no, &scr);
    *pan = 32.0f + (64.0f * (scr.x / 576.0f));
    depth = 550.0f + pos->z;
    *vol = 96.0f + (31.0f * (2.0f * (depth / 550.0f)));
    if (*vol > 127) {
        *vol = 127;
    }
}

void fn_1_1B78(Vec *pos, s16 seId)
{
    Vec scr;
    register s16 vol;
    register s16 pan;
    register f32 depth;

    Hu3D3Dto2D(pos, lbl_1_data_6C.no, &scr);
    pan = 32.0f + (64.0f * (scr.x / 576.0f));
    depth = 550.0f + pos->z;
    vol = 96.0f + (31.0f * (2.0f * (depth / 550.0f)));
    if (vol > 127) {
        vol = 127;
    }
    HuAudFXPlayVolPan(seId, vol, pan);
}

void fn_1_1CA0(void)
{
    lbl_1_bss_B8 = omInitObjMan(200, 0x1000);
    lbl_1_bss_B4 = -1;
    omGameSysInit(lbl_1_bss_B8);
}

M530Camera *fn_1_1CF4(M530Camera *src)
{
    M530Camera *camera;

    camera = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M530Camera), 0x10000000);
    *camera = *src;
    Hu3DCameraCreate(src->no);
    Hu3DCameraViewportSet(src->no, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(src->no, src->fov, src->near, src->far, 1.2f);
    fn_1_1DE0(src);
    return camera;
}

void fn_1_1DE0(M530Camera *camera)
{
    if (camera->mode == 1) {
        fn_1_23E0(camera);
    }
    Hu3DCameraPosSetV(camera->no, &camera->pos, &camera->up, &camera->target);
}

s16 fn_1_1E30(M530Light *light)
{
    s16 id;

    id = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightStaticSet(id, 1);
    Hu3DGLightInfinitytSet(id);
    return id;
}

void fn_1_1E8C(OMOBJ *obj)
{
    M530Camera *camera;

    camera = (M530Camera *)obj->work[0];
    if (HuPadBtn[0] & 0x800) {
        if (HuPadBtnDown[0] & 0x1000) {
            *camera = lbl_1_bss_6C;
        }
        if (HuPadBtnDown[0] & 0x200) {
            obj->work[1]++;
            if (obj->work[1] == 2) {
                obj->work[1] = 0;
            }
        }
        switch (obj->work[1]) {
            case 0:
                camera->pos.z -= 0.1f * HuPadTrigL[0];
                camera->pos.z += 0.1f * HuPadTrigR[0];
                camera->pos.x += 0.1f * HuPadStkX[0];
                camera->pos.y += 0.1f * HuPadStkY[0];
                fn_1_2AA4(camera);
                break;
            case 1:
                camera->rotX -= 0.1f * HuPadStkY[0];
                camera->rotY += 0.1f * HuPadStkX[0];
                camera->dist -= 0.1f * HuPadTrigL[0];
                camera->dist += 0.1f * HuPadTrigR[0];
                fn_1_23E0(camera);
                break;
        }
        if (HuPadBtn[0] & 0x400) {
            camera->target.z -= 0.1f * HuPadSubStkY[0];
        } else {
            camera->target.x += 0.1f * HuPadSubStkX[0];
            camera->target.y += 0.1f * HuPadSubStkY[0];
        }
        Hu3DCameraPosSetV(camera->no, &camera->pos, &camera->up, &camera->target);
    }
}

void fn_1_2304(M530Camera *camera)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_B8, 0x4000, 0, 0, -1, fn_1_1E8C);
    obj->work[0] = (u32)camera;
    if (camera->mode == 0) {
        obj->work[1] = 0;
    } else {
        obj->work[1] = 1;
    }
    lbl_1_bss_6C = *camera;
}

void fn_1_23B0(M530Camera *camera)
{
    lbl_1_bss_6C = *camera;
}

void fn_1_23E0(M530Camera *camera)
{
    Vec axis;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 f28;
    f32 f27;
    f32 f26;

    rotX = camera->rotX;
    rotY = camera->rotY;
    rotZ = camera->rotZ;
    camera->pos.x = camera->target.x + (camera->dist * (sin(M530_DEG2RAD(rotY)) * cos(M530_DEG2RAD(rotX))));
    camera->pos.y = camera->target.y + (camera->dist * -sin(M530_DEG2RAD(rotX)));
    camera->pos.z = camera->target.z + (camera->dist * (cos(M530_DEG2RAD(rotY)) * cos(M530_DEG2RAD(rotX))));
    PSVECSubtract(&camera->pos, &camera->target, &axis);
    PSVECNormalize(&axis, &axis);
    f28 = sin(M530_DEG2RAD(rotY)) * sin(M530_DEG2RAD(rotX));
    f27 = cos(M530_DEG2RAD(rotX));
    f26 = cos(M530_DEG2RAD(rotY)) * sin(M530_DEG2RAD(rotX));
    camera->up.x = (f28 * ((axis.x * axis.x) + ((1.0f - (axis.x * axis.x)) * cos(M530_DEG2RAD(rotZ)))))
        + (f27 * (((axis.x * axis.y) * (1.0 - cos(M530_DEG2RAD(rotZ)))) - (axis.z * sin(M530_DEG2RAD(rotZ)))))
        + (f26 * (((axis.x * axis.z) * (1.0 - cos(M530_DEG2RAD(rotZ)))) + (axis.y * sin(M530_DEG2RAD(rotZ)))));
    camera->up.y = (f27 * ((axis.y * axis.y) + ((1.0f - (axis.y * axis.y)) * cos(M530_DEG2RAD(rotZ)))))
        + (f28 * (((axis.x * axis.y) * (1.0 - cos(M530_DEG2RAD(rotZ)))) + (axis.z * sin(M530_DEG2RAD(rotZ)))))
        + (f26 * (((axis.y * axis.z) * (1.0 - cos(M530_DEG2RAD(rotZ)))) - (axis.x * sin(M530_DEG2RAD(rotZ)))));
    camera->up.z = (f26 * ((axis.z * axis.z) + ((1.0f - (axis.z * axis.z)) * cos(M530_DEG2RAD(rotZ)))))
        + ((f28 * (((axis.x * axis.z) * (1.0 - cos(M530_DEG2RAD(rotZ)))) - (axis.y * sin(M530_DEG2RAD(rotZ)))))
           + (f27 * (((axis.y * axis.z) * (1.0 - cos(M530_DEG2RAD(rotZ)))) + (axis.x * sin(M530_DEG2RAD(rotZ))))));
    PSVECNormalize(&camera->up, &camera->up);
}

void fn_1_2AA4(M530Camera *camera)
{
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ang;
    s32 i;
    s32 j;
    f32 mtx[4][4];
    f32 zcol;
    f32 xv;
    f32 yv;

    dx = camera->pos.x - camera->target.x;
    dy = camera->pos.y - camera->target.y;
    dz = camera->pos.z - camera->target.z;
    camera->dist = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
    ang = M530_RAD2DEG(atan2(dz, dx));
    camera->rotY = -(ang - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M530_DEG2RAD(-ang));
    mtx[2][0] = -sin(M530_DEG2RAD(-ang));
    mtx[0][2] = sin(M530_DEG2RAD(-ang));
    mtx[1][1] = mtx[3][3] = 1.0f;
    xv = (dz * mtx[2][0]) + ((dx * mtx[0][0]) + (dy * mtx[1][0]));
    yv = (dz * mtx[2][1]) + ((dx * mtx[0][1]) + (dy * mtx[1][1]));
    zcol = (dz * mtx[2][3]) + ((dx * mtx[0][3]) + (dy * mtx[1][3]));
    camera->rotX = -M530_RAD2DEG(atan2(yv, xv));
    camera->rotZ = 0.0f;
}

void fn_1_2EA8(OMOBJ *obj)
{
    M530CamMove *move;
    M530Camera *camera;
    M530Camera *start;
    M530Camera *end;
    f32 t;

    move = obj->data;
    if (move->flag & 2) {
        camera = move->camera;
        start = &move->start;
        end = &move->end;
        move->time += 1.0f;
        t = move->time / move->maxTime;
        if (camera->mode == 0) {
            camera->pos.x = start->pos.x + (t * (end->pos.x - start->pos.x));
            camera->pos.y = start->pos.y + (t * (end->pos.y - start->pos.y));
            camera->pos.z = start->pos.z + (t * (end->pos.z - start->pos.z));
        } else {
            camera->dist = start->dist + (t * (end->dist - start->dist));
            camera->rotX = start->rotX + (t * (end->rotX - start->rotX));
            camera->rotY = start->rotY + (t * (end->rotY - start->rotY));
        }
        camera->target.x = start->target.x + (t * (end->target.x - start->target.x));
        camera->target.y = start->target.y + (t * (end->target.y - start->target.y));
        camera->target.z = start->target.z + (t * (end->target.z - start->target.z));
        if (move->time >= move->maxTime) {
            *camera = *end;
            move->flag &= ~2;
        }
        fn_1_1DE0(camera);
    }
}

OMOBJ *MgCameraMoveEntry(M530Camera *camera, M530Camera *dest, f32 time)
{
    OMOBJ *obj;
    M530CamMove *move;

    if (camera->no != dest->no) {
        OSReport(lbl_1_data_0);
        return;
    }
    obj = omAddObjEx(lbl_1_bss_B8, 0x2000, 0, 0, -1, fn_1_2EA8);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M530CamMove), 0x10000000);
    move = obj->data;
    move->maxTime = time;
    move->time = 0.0f;
    move->camera = camera;
    move->start = *camera;
    move->end = *dest;
    move->flag = 3;
    if (camera->mode == 1) {
        fn_1_23E0(&move->start);
        fn_1_23E0(&move->end);
    }
    return obj;
}

s32 fn_1_31C0(OMOBJ *obj)
{
    M530CamMove *move = obj->data;

    if (move->flag & 2) {
        return 1;
    }
    return 0;
}

void fn_1_31F4(OMOBJ *obj)
{
    omDelObjEx(lbl_1_bss_B8, obj);
}

void fn_1_3228(OMOBJ *obj)
{
    M530Camera *camera;
    s32 amp;

    camera = obj->data;
    amp = obj->work[1];
    if (obj->work[0] == 0) {
        fn_1_1DE0((M530Camera *)obj->work[2]);
        omDelObjEx(lbl_1_bss_B8, obj);
        return;
    }
    camera->target.x = (((M530Camera *)obj->work[2])->target.x + (s32)frandmod(amp * 2)) - amp;
    camera->target.y = (((M530Camera *)obj->work[2])->target.y + (s32)frandmod(amp * 2)) - amp;
    fn_1_1DE0(camera);
    obj->work[0]--;
}

void fn_1_3370(M530Camera *camera, u32 time, u32 amp)
{
    OMOBJ *obj;
    M530Camera *dst;

    obj = omAddObjEx(lbl_1_bss_B8, 0x2000, 0, 0, -1, fn_1_3228);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M530Camera), 0x10000000);
    dst = obj->data;
    obj->work[0] = time;
    obj->work[1] = amp;
    *dst = *camera;
    obj->work[2] = (u32)camera;
}

f32 fn_1_342C(s16 pad)
{
    f32 sq;

    sq = (HuPadStkX[pad] * HuPadStkX[pad]) + (HuPadStkY[pad] * HuPadStkY[pad]);
    return sqrtf(sq);
}

f32 fn_1_35B0(s16 pad)
{
    f32 ang;

    ang = M530_RAD2DEG(atan2((f32)HuPadStkY[pad], (f32)HuPadStkX[pad])) - 90.0;
    if (ang < 0.0f) {
        ang += 360.0f;
    }
    return ang;
}

void fn_1_36C0(OMOBJ *obj)
{
    M530Flow *flow;

    flow = obj->data;
    if (omSysExitReq != 0) {
        if (lbl_1_bss_B4 != -1) {
            HuAudFadeOut(1000);
            lbl_1_bss_B4 = -1;
        }
        obj->objFunc = fn_1_3770;
        WipeCreate(2, 6, 60);
        return;
    }
    flow->funcTbl[flow->step](obj);
}

void fn_1_3770(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

OMOBJ *fn_1_37A8(void (**funcTbl)(OMOBJ *))
{
    OMOBJ *obj;
    M530Flow *flow;
    s32 i;
    s32 count;

    for (count = 0; funcTbl[count] != NULL; count++) { }
    obj = omAddObjEx(lbl_1_bss_B8, 0x2000, 0, 0, -1, fn_1_36C0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M530Flow), 0x10000000);
    flow = obj->data;
    flow->stepMax = count;
    flow->funcTbl = funcTbl;
    flow->step = 0;
    flow->mesId = -1;
    for (i = 0; i < 16; i++) {
        flow->work[i] = 0;
    }
    return obj;
}

void MgFlowSet(OMOBJ *obj, s32 step)
{
    M530Flow *flow;

    flow = obj->data;
    if (step >= flow->stepMax) {
        OSReport(lbl_1_data_2D);
        return;
    }
    flow->step = step;
}

void MgFlowNext(OMOBJ *obj)
{
    M530Flow *flow;

    flow = obj->data;
    if (flow->step == flow->stepMax - 1) {
        OSReport(lbl_1_data_4C);
        return;
    }
    flow->step++;
}

s32 fn_1_3948(OMOBJ *obj)
{
    M530Flow *flow;

    flow = obj->data;
    return flow->step;
}

s32 fn_1_3964(OMOBJ *obj, s32 step)
{
    M530Flow *flow;

    flow = obj->data;
    if (step == fn_1_3948(obj)) {
        return 1;
    }
    return 0;
}

void fn_1_39B0(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record)
{
    M530Flow *flow;

    flow = obj->data;
    flow->timerType = type;
    flow->timerMax = max * 60;
    flow->timerEnd = end * 60;
    flow->timerRecord = record * 60;
}

s32 fn_1_39E4(OMOBJ *obj)
{
    M530Flow *flow;

    flow = obj->data;
    return MgTimerDoneCheck(flow->timer);
}

void fn_1_3A20(OMOBJ *obj)
{
    M530Flow *flow;

    flow = obj->data;
    if (flow->timer->stopF == 0) {
        flow->timer->stopF = 1;
        flow->timer->mode = 1;
    }
}

void fn_1_3A60(void)
{
}

void fn_1_3A64(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        MgFlowNext(obj);
    }
}

void fn_1_3ADC(OMOBJ *obj)
{
    if (lbl_1_bss_B4 != -1) {
        HuAudFadeOut(1000);
        lbl_1_bss_B4 = -1;
    }
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_3B40(OMOBJ *obj, s16 type, s16 sub)
{
    M530Flow *flow;

    flow = obj->data;
    if (flow->mesId == -1) {
        flow->mesId = GameMesCreate(type, sub);
        return;
    }
    if (GameMesStatGet(flow->mesId) == 0) {
        flow->mesId = -1;
        MgFlowNext(obj);
    }
}

void fn_1_3BFC(OMOBJ *obj)
{
    fn_1_3B40(obj, 2, 0);
}

void fn_1_3CB0(OMOBJ *obj)
{
    fn_1_3B40(obj, 2, 1);
}

void fn_1_3D64(OMOBJ *obj)
{
    M530Flow *flow;

    flow = obj->data;
    flow->timer = MgTimerCreate(flow->timerType);
    MgTimerParamSet(flow->timer, flow->timerMax, flow->timerEnd, flow->timerRecord);
    MgTimerModeOnSet(flow->timer, 1);
    MgFlowNext(obj);
}

void fn_1_3E04(M530Player *player, s16 no)
{
    player->no = no;
    player->charNo = GwPlayerConf[no].charNo;
    player->padNo = GwPlayerConf[no].padNo;
    player->team = GwPlayerConf[no].grp;
    player->type = GwPlayerConf[no].type;
    player->dif = GwPlayerConf[no].dif;
    player->state = 0;
    player->pos.x = player->pos.y = player->pos.z = 0.0f;
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
}

s32 fn_1_3ED0(Vec *pos, Vec *target, Vec *rot, f32 speed)
{
    Vec dir;
    f32 dist;

    PSVECSubtract(target, pos, &dir);
    dist = PSVECMag(&dir);
    if (dist == 0.0f) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, speed);
    if (PSVECMag(&dir) >= dist) {
        *pos = *target;
        return 1;
    }
    PSVECAdd(pos, &dir, pos);
    rot->y = M530_RAD2DEG(atan2(dir.x, dir.z));
    return 0;
}

f32 fn_1_3FF4(f32 from, f32 to, f32 step)
{
    f32 diff;
    f32 res;

    diff = fmodf(to - from, 360.0f);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    if (fabs(diff) > step) {
        if (diff < 0.0f) {
            diff = -step;
        } else {
            diff = step;
        }
    }
    res = fmodf(from + diff, 360.0f);
    if (res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

s32 fn_1_4164(Vec *a, Vec *b, Vec *c, f32 radius)
{
    Vec delta;
    Vec diff;
    Vec orig;
    f32 mag;
    f32 ang;

    orig = *b;
    while (1) {
        PSVECSubtract(b, a, &delta);
        if (PSVECMag(&delta) == 0.0f) {
            return 0;
        }
        PSVECSubtract(b, c, &diff);
        mag = PSVECMag(&diff);
        if (mag < radius) {
            if (mag != 0.0f) {
                PSVECNormalize(&diff, &diff);
                PSVECScale(&diff, &diff, radius);
                PSVECAdd(c, &diff, b);
            } else {
                *b = *a;
            }
            PSVECSubtract(b, a, &diff);
            if (PSVECMag(&diff) < 0.001f) {
                mag = PSVECMag(&delta);
                ang = M530_RAD2DEG(atan2(diff.z, diff.x));
                ang += 30.0f;
                delta.x = mag * sin(M530_DEG2RAD(ang));
                delta.z = mag * cos(M530_DEG2RAD(ang));
                PSVECAdd(a, &delta, b);
                continue;
            }
            return 1;
        }
        return 0;
    }
}

void fn_1_439C(Vec *a, Vec *b, Vec *c, Vec *out)
{
    Vec v1;
    Vec v2;

    PSVECSubtract(c, b, &v1);
    PSVECSubtract(b, a, &v2);
    PSVECCrossProduct(&v1, &v2, out);
    PSVECNormalize(out, out);
}

f32 fn_1_4414(Vec *normal, Vec *origin, Vec *point)
{
    Vec diff;

    PSVECSubtract(point, origin, &diff);
    return PSVECDotProduct(normal, &diff);
}

s32 fn_1_4458(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out)
{
    Vec dir;
    f32 d1;
    f32 d2;

    PSVECSubtract(b, a, &dir);
    d1 = fn_1_4414(normal, origin, a);
    d2 = fn_1_4414(normal, b, a);
    if (d2 == 0.0f) {
        return 0;
    }
    PSVECScale(&dir, &dir, d1 / d2);
    PSVECAdd(a, &dir, out);
    return 1;
}

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/frand.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/process.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/charman.h"
#include "game/flag.h"
#include "math.h"
#include "string.h"

#include "REL/m576Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_32CC(OMOBJ *obj);
void fn_1_48A0(s16 mode, s16 frameNo);
void fn_1_4920(s16 mode, s16 frameNo);
void fn_1_5288(s16 mode, s16 frameNo);
void fn_1_55C8(s16 mode, s16 frameNo);
void fn_1_5C04(s16 mode, s16 frameNo);
void fn_1_5EAC(s16 mode, s16 frameNo);
void fn_1_6730(s16 mode, s16 frameNo);
void fn_1_6734(s16 mode, s16 frameNo);
void fn_1_6764(s16 mode, s16 frameNo);

// TODO(shared header): stage.c function, called with and without a third argument
void fn_1_BAF4(s32 id, s16 val);
void fn_1_C16C(s16 mdl);
M576AiWork *fn_1_C1EC(MGPLAYER *player);
void fn_1_C31C(M576AiWork *ai);

static MGSEQ_PARAM lbl_1_data_0 = {
    0x2D,
    0,
    fn_1_48A0,
    fn_1_4920,
    fn_1_5288,
    fn_1_55C8,
    fn_1_5C04,
    fn_1_5EAC,
    fn_1_6730,
    fn_1_6734,
    fn_1_6764,
};

static Vec lbl_1_data_28[4] = {
    { -300.0f, 1400.0f, 400.0f },
    { 300.0f, 1400.0f, 400.0f },
    { -300.0f, 1400.0f, 600.0f },
    { 300.0f, 1400.0f, 600.0f },
};

static Vec lbl_1_data_58[4] = {
    { -350.0f, 1400.0f, -280.0f },
    { 450.0f, 1400.0f, -400.0f },
    { 320.0f, 1400.0f, 400.0f },
    { -500.0f, 1400.0f, 500.0f },
};

static Vec lbl_1_data_88[5] = {
    { 0.0f, 620.0f, -700.0f },
    { -700.0f, 820.0f, -700.0f },
    { 700.0f, 720.0f, -100.0f },
    { -700.0f, 420.0f, 700.0f },
    { 700.0f, 420.0f, 700.0f },
};

static Vec lbl_1_data_C4[2] = {
    { -700.0f, 300.0f, 450.0f },
    { 300.0f, 500.0f, -650.0f },
};

static Vec lbl_1_data_DC[14] = {
    { 0.0f, 520.0f, -650.0f },
    { -500.0f, 0.0f, 550.0f },
    { 250.0f, 0.0f, 700.0f },
    { 580.0f, 200.0f, -580.0f },
    { -500.0f, 300.0f, -400.0f },
    { -730.0f, 300.0f, 300.0f },
    { -670.0f, 300.0f, 700.0f },
    { 140.0f, 500.0f, -650.0f },
    { 700.0f, 550.0f, -100.0f },
    { -700.0f, 300.0f, 450.0f },
    { 480.0f, 500.0f, -650.0f },
    { 600.7f, 500.0f, -470.0f },
    { -300.0f, 300.0f, 750.0f },
    { 200.0f, 500.0f, -100.0f },
};

static Vec lbl_1_data_184[4] = {
    { -625.0f, 300.0f, 675.0f },
    { -710.0f, 300.0f, 740.0f },
    { 725.0f, 600.0f, -175.0f },
    { 625.0f, 600.0f, -25.0f },
};

static HU3DPARMANPARAM lbl_1_data_1B4 = {
    40,
    0,
    0.3f,
    30.0f,
    10.0f,
    { 0.0f, -0.2f, 0.0f },
    2.0f,
    1.0f,
    70.0f,
    0.98f,
    2,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0xFF, 0xFF, 0 }, { 0xFF, 0xFF, 0xFF, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

static GXColor lbl_1_data_204[5][4] = {
    { { 0xFF, 0x80, 0x80, 0xFF }, { 0xFF, 0x40, 0x40, 0xFF }, { 0xFF, 0x00, 0x00, 0x00 }, { 0x80, 0x40, 0x40, 0x00 } },
    { { 0xA0, 0xA0, 0xFF, 0xFF }, { 0x80, 0x80, 0xFF, 0xFF }, { 0x40, 0x40, 0xFF, 0x00 }, { 0x80, 0x80, 0xFF, 0x00 } },
    { { 0x80, 0xFF, 0x80, 0xFF }, { 0x40, 0xFF, 0x40, 0xFF }, { 0x00, 0xFF, 0x00, 0x00 }, { 0x40, 0xFF, 0x40, 0x00 } },
    { { 0xFF, 0xFF, 0x80, 0xFF }, { 0xFF, 0xFF, 0x40, 0xFF }, { 0xA0, 0xA0, 0x00, 0x00 }, { 0xA0, 0xA0, 0x40, 0x00 } },
    { { 0xC0, 0xC0, 0xFF, 0xFF }, { 0xA0, 0xA0, 0xFF, 0xFF }, { 0x40, 0x40, 0x80, 0x00 }, { 0xA0, 0xA0, 0xFF, 0x00 } },
};

static s32 lbl_1_data_254[10] = { 0x200, 0x1EC, 0x264, 0x2B4, 0x28C, 0x1C4, 0x2A0, 0x1D8, 0x278, 0x23C };

static Vec lbl_1_data_27C[4] = {
    { -300.0f, 0.0f, 400.0f },
    { -100.0f, 0.0f, 400.0f },
    { 100.0f, 0.0f, 400.0f },
    { 300.0f, 0.0f, 400.0f },
};


static char lbl_1_data_2AC[] = "m576 : \223\301\216\352\217\210\227\235 %d \202\314\203|\203W\203V\203\207\203\223\202\314\220\335\222\350\202\252\202\250\202\251\202\265\202\242\201@(Map No : %d, Attr : %x)\n";
static char lbl_1_data_2F7[] = "m576 : \223\301\216\352\217\210\227\235 %d \202\314\203|\203W\203V\203\207\203\223\202\252\214\251\202\302\202\251\202\347\202\310\202\242\n";
static char lbl_1_data_326[] = "m576 : \223\301\216\352\226\332\225W\203Z\203\213 %d \202\314\203|\203\212\203S\203\223\202\252\203q\203b\203g\202\265\202\310\202\242\201@(Map No : %d, Attr : %x)\n";
static char lbl_1_data_371[] = "m576 : \223\301\216\352\226\332\225W\203Z\203\213 %d \202\314\203|\203\212\203S\203\223\202\252\214\251\202\302\202\251\202\347\202\310\202\242\n";
static char lbl_1_data_3A2[] = "%d\n";
static char lbl_1_data_3A6[] = "\224\273\222\350\n";

static OMOBJ *lbl_1_bss_0;
static HUPROCESS *lbl_1_bss_4;
static s32 lbl_1_bss_8;
static s32 lbl_1_bss_C;
static s32 lbl_1_bss_10;
static s32 lbl_1_bss_14;
static s32 lbl_1_bss_18;
static s32 lbl_1_bss_1C;
static s32 lbl_1_bss_20;
static s32 lbl_1_bss_24;
static s32 lbl_1_bss_28[5];
static s8 lbl_1_bss_3C[4];
static s32 lbl_1_bss_40[5];
static s32 lbl_1_bss_54;
static Vec lbl_1_bss_58[3];
static HU3DPARMANPARAM lbl_1_bss_7C[5];
static Vec lbl_1_bss_20C[4];
static Vec lbl_1_bss_23C[2];
static s32 lbl_1_bss_254[14];
static s32 lbl_1_bss_28C[5];
static s32 lbl_1_bss_2A0[5];
static s32 lbl_1_bss_2B4[4];
static s8 lbl_1_bss_2C4[4];
static MGACTOR *lbl_1_bss_2C8[4];
static MGACTOR *lbl_1_bss_2D8[5];
static M576AiWork *lbl_1_bss_2EC[4];
static MGPLAYER *lbl_1_bss_2FC[5];

int _prolog(void)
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

float fn_1_A0(float angle, float deadzone)
{
    float ret;
    float rem;

    rem = fmod(angle, 180.0);
    ret = rem;
    if (fabsf(ret) < deadzone) {
        return 0.0f;
    }
    if (ret > 0.0f) {
        ret = ret - deadzone;
    } else {
        ret = ret + deadzone;
    }
    return ret;
}

s32 fn_1_174(s32 idx, Vec *out)
{
    if (out) {
        *out = lbl_1_data_DC[idx];
    }
    return lbl_1_bss_254[idx];
}

s32 fn_1_1BC(Vec *out)
{
    *out = lbl_1_bss_23C[0];
    return lbl_1_bss_C <= 71.42857f;
}

s32 fn_1_234(Vec *out)
{
    *out = lbl_1_bss_23C[1];
    return lbl_1_bss_10 <= 100.0f;
}

void fn_1_2AC(Vec *pos, s32 range)
{
    pos->x += frandmod(range * 20) / 10.0f - range;
    pos->y += frandmod(range * 20) / 10.0f - range;
    pos->z += frandmod(range * 20) / 10.0f - range;
}

s32 fn_1_424(s32 playerNo)
{
    return lbl_1_bss_2FC[playerNo]->stunType;
}

s32 fn_1_444(Vec *src, Vec *dst)
{
    float y;
    s32 ret;

    if (PSVECSquareMag(src) < 0.000001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        if (frandmod(2) != 0) {
            y = 0.01f;
        } else {
            y = -0.01f;
        }
        dst->y = y;
        PSVECNormalize(dst, dst);
        ret = 0;
    } else {
        PSVECNormalize(src, dst);
        ret = 1;
    }
    return ret;
}

s32 fn_1_59C(void)
{
    s32 cnt;
    s32 i;

    cnt = 0;
    i = 5;
    while (i-- != 0) {
        if (lbl_1_bss_2A0[i] == -1) {
            cnt++;
        }
    }
    return cnt;
}

s32 fn_1_5F4(s32 id, Vec *pos)
{
    if (pos) {
        MgActorPosGet(lbl_1_bss_2D8[id - 8], pos);
    }
    return lbl_1_bss_2A0[id - 8];
}

s32 fn_1_668(MGPLAYER **player, Vec *outPos, float *outDist)
{
    Vec diff;
    float dist;
    float minDist;
    s32 best;
    s32 i;

    minDist = 1e10f;
    best = -1;
    i = 5;
    while (i-- != 0) {
        if (lbl_1_bss_2A0[i] == -1) {
            PSVECSubtract(&(*player)->actor->pos, &lbl_1_bss_2D8[i]->pos, &diff);
            dist = PSVECSquareMag(&diff);
            if (minDist > dist) {
                best = i + 8;
                minDist = dist;
            }
        }
    }
    if (best >= 0) {
        if (outPos) {
            *outPos = lbl_1_bss_2D8[best - 8]->pos;
        }
        if (outDist) {
            *outDist = minDist;
        }
    }
    return best;
}

s32 fn_1_798(MGPLAYER **player)
{
    s32 cnt;
    s32 i;

    cnt = 0;
    i = 5;
    while (i-- != 0) {
        if ((*player)->actor->param == lbl_1_bss_2A0[i]) {
            cnt++;
        }
    }
    return cnt;
}

s32 fn_1_7FC(s32 id)
{
    s32 cnt;
    s32 i;

    cnt = 0;
    i = 5;
    while (i-- != 0) {
        if (id == lbl_1_bss_2A0[i]) {
            cnt++;
        }
    }
    return cnt;
}

s32 fn_1_854(s32 id)
{
    s32 cnt;
    s32 i;

    cnt = 0;
    i = 5;
    while (i-- != 0) {
        if (id == lbl_1_bss_2A0[i]) {
            cnt++;
        }
    }
    return cnt;
}

s32 fn_1_8AC(s32 *outPlayer, Vec *pos)
{
    s32 best;
    s32 cnt;
    s32 bestCnt;
    s32 i;
    s32 j;

    bestCnt = 0;
    for (i = 0; i < 4; i++) {
        cnt = 0;
        for (j = 0; j < 5; j++) {
            if (i == lbl_1_bss_2A0[j]) {
                cnt++;
            }
        }
        if (frandmod(2) != 0) {
            if (bestCnt <= cnt) {
                best = i;
                bestCnt = cnt;
            }
        } else if (bestCnt < cnt) {
            best = i;
            bestCnt = cnt;
        }
    }
    if (bestCnt != 0) {
        if (outPlayer) {
            *outPlayer = best;
        }
        if (pos) {
            MgActorPosGet(lbl_1_bss_2FC[best]->actor, pos);
        }
    }
    return bestCnt;
}

void fn_1_9A4(s32 playerNo, Vec *pos)
{
    MgActorPosGet(lbl_1_bss_2FC[playerNo]->actor, pos);
}

s32 fn_1_9EC(s32 id)
{
    if (lbl_1_bss_2B4[0] == id || lbl_1_bss_2B4[1] == id) {
        return 1;
    }
    if (lbl_1_bss_2B4[2] == id || lbl_1_bss_2B4[3] == id) {
        return 2;
    }
    return 0;
}

u32 fn_1_A54(s32 id)
{
    switch (id) {
        case 0:
        case 1:
        case 2:
        case 3:
            return lbl_1_bss_2FC[id]->actor->colGroundAttr;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            return lbl_1_bss_2D8[id - 8]->colGroundAttr;
    }
    return 0;
}

void fn_1_AC4(void)
{
    MGPLAYER *player;
    s32 i;

    while (1) {
        player = lbl_1_bss_2FC[0];
        if (lbl_1_bss_14 == 2) {
            i = 4;
            while (i-- != 0) {
                CharModelVoicePanSet(player->charNo, 64.0f + 16.0f * (player->actor->pos.x / 300.0f));
                CharModelVoiceVolSet(player->charNo, 0x7F);
                player++; // ORIGINAL BUG: assumes the four MGPLAYERs are contiguous in memory
            }
        } else {
            i = 4;
            while (i-- != 0) {
                CharModelVoicePanSet(player->charNo, 64.0f + 16.0f * (player->actor->pos.x / 700.0f));
                CharModelVoiceVolSet(player->charNo, 111.0f + 16.0f * (player->actor->pos.z / 700.0f));
                player++; // ORIGINAL BUG: assumes the four MGPLAYERs are contiguous in memory
            }
        }
        HuPrcVSleep();
    }
}

void fn_1_C24(void)
{
    HuPrcChildCreate(fn_1_AC4, 0xC8, 0x1000, 0, HuPrcCurrentGet());
}

void ObjectSetup(void)
{
    Vec lightPos = { 0.0f, 8000.0f, 0.0f };
    Vec shadowUp = { 0.0f, 0.0f, 1.0f };
    Vec shadowTarget = { 0.0f, 0.0f, 0.0f };
    Vec lightDir = { 0.0f, -1.0f, 0.0f };
    s16 light;

    lbl_1_bss_4 = MgActorObjectSetup();
    CRot.x = 270.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 300.0f;
    Center.z = -50.0f;
    CZoom = 5000.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
#ifdef TARGET_PC
    /* 16:9: the ice cave ends short of the widened bottom corners; the cave's own dark blue instead of black wedges */
    Hu3DBGColorSet(0x08, 0x1A, 0x27);
#endif
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightStaticSet(light, 1);
    Hu3DGLightPosSetV(light, &lightPos, &lightDir);
    Hu3DShadowCreate(15.0f, 20.0f, 10000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&lightPos, &shadowUp, &shadowTarget);
    Hu3DShadowSizeSet(0xF0);
    lbl_1_bss_0 = omAddObjEx(lbl_1_bss_4, 0x10, 0x14, 0, -1, fn_1_32CC);
    lbl_1_bss_8 = 0;
    lbl_1_bss_C = 0;
    lbl_1_bss_10 = 0;
    lbl_1_bss_14 = 0;
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_FA0(MGACTOR *actor)
{
    Vec up;
    s16 face;
    s32 param;

    param = actor->param;
    if (param < 13 && (actor->colGroundAttr & 0x407F) != 0) {
        if (actor->colMesh == 0) {
            face = actor->colFace;
        } else {
            face = -1;
        }
        fn_1_BAF4(param, face);
        switch (param) {
            case 4:
            case 5:
            case 6:
            case 7:
                up.x = up.z = 0.0f;
                up.y = 1.0f;
                if (!(PSVECDotProduct(&actor->colNorm, &up) < 0.1)) {
                    MgActorColAttrSet(actor, 2);
                    actor->gravity = 0.0f;
                    memset(&actor->forceA, 0, sizeof(Vec));
                    actor->velY = 0.0f;
                    Hu3DModelAttrReset(actor->mdlId, 0x40000002);
                    HuAudFXStop(lbl_1_bss_40[param - 4]);
                    HuAudFXPlayVolPan(0x93B, 111.0f + 16.0f * (lbl_1_data_58[param - 4].z / 700.0f),
                        64.0f + 16.0f * (lbl_1_data_58[param - 4].x / 700.0f));
                }
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                break;
        }
    }
}

MGACTOR *fn_1_1194(s32 id, Vec pos)
{
    MGACTOR *ball;
    s32 i;

    ball = NULL;
    if (lbl_1_bss_18 != 0) {
        return NULL;
    }
    i = 5;
    while (i-- != 0) {
        if (id == lbl_1_bss_2A0[i]) {
            Hu3DParManAttrSet(lbl_1_bss_28C[i], 1);
            lbl_1_bss_2A0[i] = -1;
            ball = lbl_1_bss_2D8[i];
            break;
        }
    }
    if (!ball) {
        return NULL;
    }
    Hu3DModelAttrReset(ball->mdlId, 1);
    MgActorColAttrReset(ball, 2);
    MgActorColAttrSet(ball, 0x01000004);
    ball->gravity = 100.0f;
    MgActorPosSet(ball, &pos);
    ball->velY = 100.0f + 100.0f * ((-1.0f + sqrtf(3201.0f)) * 0.5f);
    ball->forceA.x = frandmod(200) / 10.0f - 10.0f;
    ball->forceA.y = 0.0f;
    ball->forceA.z = frandmod(200) / 10.0f - 10.0f;
    fn_1_EEF8(lbl_1_bss_2FC[id]->playerNo);
    HuAudFXPlayVolPan(0x939, 111.0f + 16.0f * (ball->pos.x / 700.0f), 64.0f + 16.0f * (ball->pos.x / 700.0f));
    return ball;
}

int fn_1_1550(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
        case 1: {
            MGPLAYER *player;
            MGACTOR *ball;
            Vec pos;

            player = lbl_1_bss_2FC[a->paramA];
            if (MgPlayerVibAttrCheck(player, 1)) {
                MgActorPosGet(player->actor, &pos);
                ball = fn_1_1194(a->paramA, pos);
            }
            break;
        }
        case 2: {
            MGPLAYER *player;
            MGACTOR *ball;
            Vec pos;

            player = lbl_1_bss_2FC[a->paramA];
            if (a->paramA == (u8)b->paramB) {
                return 0;
            }
            if (!MgPlayerVibAttrCheck(player, 0x40)) {
                return 0;
            }
            MgActorPosGet(player->actor, &pos);
            ball = fn_1_1194(a->paramA, pos);
            break;
        }
        case 3: {
            MGPLAYER *player;
            MGACTOR *ball;
            Vec pos;

            player = lbl_1_bss_2FC[a->paramA];
            if (a->paramA == (u8)b->paramB) {
                return 0;
            }
            if (!MgPlayerVibAttrCheck(player, 0x80)) {
                return 0;
            }
            MgActorPosGet(player->actor, &pos);
            ball = fn_1_1194(a->paramA, pos);
            break;
        }
        case 4: {
            MGPLAYER *player;
            MGACTOR *ball;
            Vec pos;

            player = lbl_1_bss_2FC[a->paramA];
            if (a->paramA == (u8)b->paramB) {
                return 0;
            }
            if (!MgPlayerVibAttrCheck(player, 0x100)) {
                return 0;
            }
            MgActorPosGet(player->actor, &pos);
            ball = fn_1_1194(a->paramA, pos);
            ball = fn_1_1194(a->paramA, pos);
            break;
        }
        case 6: {
            MGPLAYER *player;
            MGACTOR *ball;
            Vec dir;
            Vec pos;
            float ang;

            if (a->paramA >= 4) {
                return 1;
            }
            player = lbl_1_bss_2FC[a->paramA];
            PSVECSubtract(&a->point, &b->point, &dir);
            fn_1_444(&dir, &dir);
            if (dir.z > 1.0f) {
                dir.z = 1.0f;
            } else if (dir.z < -1.0f) {
                dir.z = -1.0f;
            }
            ang = acosf(dir.z);
            if (dir.x < 0.0f) {
                ang = -ang;
            }
            ang = 180.0f * ang / 3.141592653589793;
            if (!MgPlayerStunSet(player, 1, ang, -1)) {
                return 1;
            }
            MgActorPosGet(player->actor, &pos);
            ball = fn_1_1194(a->paramA, pos);
            return 1;
        }
        case 5: {
            MGPLAYER *player;
            MGACTOR *ball;
            Vec pos;
            s32 idx;
            s32 i;

            player = lbl_1_bss_2FC[a->paramA];
            if (lbl_1_bss_14 != 0) {
#ifdef TARGET_PC
                return 1; /* r3 still holds the nonzero param pointer on the console; colman treats the hook result as a flag */
#else
                return;
#endif
            }
            idx = b->paramB - 8;
            ball = lbl_1_bss_2D8[idx];
            if (lbl_1_bss_2A0[idx] != -1) {
#ifdef TARGET_PC
                return 1; /* r3 still holds the nonzero param pointer on the console; colman treats the hook result as a flag */
#else
                return;
#endif
            }
            fn_1_EEC0(player->playerNo);
            lbl_1_bss_2A0[idx] = a->paramB;
            fn_1_BAF4(b->paramB, -1);
            MgActorColAttrSet(ball, 6);
            Hu3DModelAttrSet(ball->mdlId, 1);
            MgActorPosGet(ball, &pos);
            pos.y += 115.0f;
            i = lbl_1_bss_8;
            while (i-- != 0) {
                if (a->paramB == lbl_1_bss_2EC[i]->player->actor->param) {
                    lbl_1_bss_2EC[i]->unk30 = 0;
                    break;
                }
            }
            Hu3DMotionTimeSet(lbl_1_bss_0->mdlId[idx + 0xF], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_0->mdlId[idx + 0xF], 1);
            Hu3DModelAttrReset(lbl_1_bss_0->mdlId[idx + 0xF], 0x40000002);
            Hu3DModelPosSet(lbl_1_bss_0->mdlId[idx + 0xF], pos.x, pos.y, pos.z);
            HuAudFXPlayVolPan(0x938, 111.0f + 16.0f * (pos.z / 700.0f), 64.0f + 16.0f * (pos.x / 700.0f));
            omVibrate(player->playerNo, 0xC, 4, 2);
            return 1;
        }
    }
    return 0;
}

void fn_1_32CC(OMOBJ *obj)
{
    MGACTOR_COLMAP_POLY poly;
    MGACTOR_PARAM param;
    COL_ATTRPARAM attrParam;
    Vec pos;
    s32 order[4];
    s16 colMdl[3];
    s32 i;
    s32 j;
    s32 mdl;
    s32 r;
    s32 isCom;

    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830001, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830003, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = colMdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830002, 0x10000000, HEAP_MODEL));
    obj->mdlId[3] = colMdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830004, 0x10000000, HEAP_MODEL));
    obj->mdlId[4] = colMdl[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830005, 0x10000000, HEAP_MODEL));
    obj->mdlId[5] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830000, 0x10000000, HEAP_MODEL));
    obj->mdlId[6] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830006, 0x10000000, HEAP_MODEL));
    obj->mdlId[7] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830006, 0x10000000, HEAP_MODEL));
    obj->mdlId[8] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830006, 0x10000000, HEAP_MODEL));
    obj->mdlId[9] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830006, 0x10000000, HEAP_MODEL));
    obj->mdlId[10] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830007, 0x10000000, HEAP_MODEL));
    obj->mdlId[11] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830008, 0x10000000, HEAP_MODEL));
    obj->mdlId[12] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830009, 0x10000000, HEAP_MODEL));
    obj->mdlId[13] = Hu3DModelCreate(HuDataSelHeapReadNum(0x83000A, 0x10000000, HEAP_MODEL));
    obj->mdlId[14] = Hu3DModelCreate(HuDataSelHeapReadNum(0x83000B, 0x10000000, HEAP_MODEL));
    obj->mdlId[15] = Hu3DModelCreate(HuDataSelHeapReadNum(0x83000C, 0x10000000, HEAP_MODEL));
    obj->mdlId[16] = Hu3DModelCreate(HuDataSelHeapReadNum(0x83000D, 0x10000000, HEAP_MODEL));
    obj->mdlId[17] = Hu3DModelCreate(HuDataSelHeapReadNum(0x83000E, 0x10000000, HEAP_MODEL));
    obj->mdlId[18] = Hu3DModelCreate(HuDataSelHeapReadNum(0x83000F, 0x10000000, HEAP_MODEL));
    obj->mdlId[19] = Hu3DModelCreate(HuDataSelHeapReadNum(0x830010, 0x10000000, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[0], 0);
    Hu3DModelLayerSet(obj->mdlId[1], 0);
    Hu3DModelLayerSet(obj->mdlId[3], 0);
    Hu3DModelLayerSet(obj->mdlId[4], 0);
    Hu3DModelLayerSet(obj->mdlId[5], 0);
    for (i = 6; i <= 9; i++) {
        Hu3DModelLayerSet(obj->mdlId[i], 1);
    }
    for (i = 10; i <= 14; i++) {
        Hu3DModelLayerSet(obj->mdlId[i], 2);
    }
    for (i = 15; i <= 19; i++) {
        Hu3DModelLayerSet(obj->mdlId[i], 2);
    }
    MgActorColMapInit(colMdl, 3, 0x28);
    MgActorColAttrParamGet(&attrParam, 1);
    attrParam.yDeviate = 1.0f;
    MgActorColAttrParamSet(&attrParam, 1);
    MgActorColAttrParamGet(&attrParam, 2);
    attrParam.yDeviate = 1.0f;
    MgActorColAttrParamSet(&attrParam, 2);
    MgActorColAttrParamGet(&attrParam, 0x80);
    attrParam.yDeviate = 1.0f;
    MgActorColAttrParamSet(&attrParam, 0x80);
    MgActorColAttrParamGet(&attrParam, 0x100);
    attrParam.yDeviate = 1.0f;
    MgActorColAttrParamSet(&attrParam, 0x100);
    Hu3DModelShadowMapSet(obj->mdlId[0]);
    Hu3DModelShadowSet(obj->mdlId[3]);
    Hu3DModelShadowSet(obj->mdlId[4]);
    Hu3DModelAttrSet(obj->mdlId[2], 1);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DModelAttrSet(obj->mdlId[5], 0x40000002);
    Hu3DModelPosSetV(obj->mdlId[3], &lbl_1_data_C4[0]);
    Hu3DModelPosSetV(obj->mdlId[4], &lbl_1_data_C4[1]);
    lbl_1_bss_40[4] = -1;
    Hu3DModelAttrSet(obj->mdlId[15], 1);
    Hu3DModelAttrSet(obj->mdlId[16], 1);
    Hu3DModelAttrSet(obj->mdlId[17], 1);
    Hu3DModelAttrSet(obj->mdlId[18], 1);
    Hu3DModelAttrSet(obj->mdlId[19], 1);
    Hu3DModelAttrSet(obj->mdlId[15], 0x40000002);
    Hu3DModelAttrSet(obj->mdlId[16], 0x40000002);
    Hu3DModelAttrSet(obj->mdlId[17], 0x40000002);
    Hu3DModelAttrSet(obj->mdlId[18], 0x40000002);
    Hu3DModelAttrSet(obj->mdlId[19], 0x40000002);
    i = 5;
    while (i-- != 0) {
        lbl_1_bss_2A0[i] = -1;
    }
    Hu3DModelCameraInfoSet(obj->mdlId[0], 1);
    i = 9;
    while (i-- != 0) {
        pos = lbl_1_data_DC[i];
        pos.y -= 50.0f;
        lbl_1_data_DC[i].y += 50.0f;
        if (MgActorColMapPolyGet(&lbl_1_data_DC[i], &pos, -1, &poly)) {
            if ((u32)poly.mdlNo == 0 && (poly.code & 0x407F) != 0) {
                lbl_1_bss_254[i] = poly.triNo;
                lbl_1_data_DC[i] = poly.pos;
            } else {
                OSReport(lbl_1_data_2AC, i, poly.mdlNo, poly.code);
            }
        } else {
            OSReport(lbl_1_data_2F7, i);
        }
    }
    lbl_1_bss_254[9] = -1;
    lbl_1_bss_254[10] = -1;
    lbl_1_bss_254[11] = -1;
    i = 4;
    while (i-- != 0) {
        pos = lbl_1_data_184[i];
        pos.y -= 50.0f;
        lbl_1_data_184[i].y += 50.0f;
        if (MgActorColMapPolyGet(&lbl_1_data_184[i], &pos, -1, &poly)) {
            if ((u32)poly.mdlNo == 0 && (poly.code & 0x407F) != 0) {
                lbl_1_bss_2B4[i] = poly.triNo;
                lbl_1_data_184[i] = poly.pos;
            } else {
                OSReport(lbl_1_data_326, i, poly.mdlNo, poly.code);
            }
        } else {
            OSReport(lbl_1_data_371, i);
        }
    }
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_1550;
    param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_FA0;
    for (i = 0; i < 4; i++) {
        isCom = GwPlayerConf[i].type != 0 ? 1 : 0;
        param.param = i;
        lbl_1_bss_2FC[i] = MgPlayerCreateJumpAlt(i, &param, 8, 1, -1, NULL, isCom);
        if (isCom == 0) {
            MgPlayerVibrateCreate(lbl_1_bss_2FC[i]);
        }
    }
    param.height = 100.0f;
    param.radius = 75.0f;
    param.param = 0;
    param.type = 6;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_FA0;
    i = 4;
    while (i-- != 0) {
        mdl = obj->mdlId[i + 6];
        lbl_1_bss_40[i] = -1;
        param.param = i + 4;
        lbl_1_bss_2C8[i] = MgActorCreate(&param, mdl);
        MgActorColAttrSet(lbl_1_bss_2C8[i], 0x24);
        Hu3DModelAttrSet(mdl, 0x40000002);
        lbl_1_bss_2C8[i]->gravity = 0.0f;
        MgActorPosSet(lbl_1_bss_2C8[i], &lbl_1_data_58[i]);
    }
    i = 4;
    while (i-- != 0) {
        order[i] = i;
    }
    i = 4;
    while (i-- != 0) {
        if (i != 0) {
            r = frandmod(i + 1);
        } else {
            r = 0;
        }
        lbl_1_bss_2C4[i] = order[r];
        for (j = 0; j <= i; j++) {
            if (j != r && j > r) {
                order[j - 1] = order[j];
            }
        }
    }
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = 0;
    param.type = 5;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_FA0;
    i = 5;
    while (i-- != 0) {
        mdl = obj->mdlId[i + 10];
        param.param = i + 8;
        lbl_1_bss_2D8[i] = MgActorCreate(&param, mdl);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 2);
        lbl_1_bss_2D8[i]->gravity = 0.0f;
        pos = lbl_1_data_88[i];
        pos.y = 1300.0f;
        MgActorPosSet(lbl_1_bss_2D8[i], &pos);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_2FC[i]->actor->gravity = 0.0f;
        MgActorPosSet(lbl_1_bss_2FC[i]->actor, &lbl_1_data_28[i]);
        if (GwPlayerConf[i].type == 0) {
            MgPlayerAttrSet(lbl_1_bss_2FC[i], 1);
            MgPlayerPadSet(lbl_1_bss_2FC[i], 0, 0, 0, 0);
        }
    }
    fn_1_C16C(obj->mdlId[2]);
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type != 0) {
            lbl_1_bss_2EC[lbl_1_bss_8] = fn_1_C1EC(lbl_1_bss_2FC[i]);
            lbl_1_bss_8++;
        }
    }
    HuPrcChildCreate(fn_1_AC4, 0xC8, 0x1000, 0, HuPrcCurrentGet());
    obj->objFunc = NULL;
}

void fn_1_4100(void)
{
    Mtx mtx;
    Vec pos;
    Vec offset;
    Vec rot;
    Vec diff;
    MGACTOR *actor;
    s32 owner;
    s32 i;

    for (i = 0; i <= 3; i++) {
        MgActorPosGet(lbl_1_bss_2FC[i]->actor, &lbl_1_bss_20C[i]);
    }
    MgActorExec();
    i = 5;
    while (i-- != 0) {
        if (lbl_1_bss_2A0[i] != -1) {
            owner = lbl_1_bss_2A0[i];
            actor = lbl_1_bss_2FC[owner]->actor;
            MgActorPosGet(actor, &pos);
            PSVECSubtract(&pos, &lbl_1_bss_20C[owner], &diff);
            if (PSVECSquareMag(&diff) < 1.0f) {
                Hu3DParManAttrSet(lbl_1_bss_28C[i], 1);
            } else {
                Hu3DParManAttrReset(lbl_1_bss_28C[i], 1);
                offset.x = 0.0f;
                offset.y = 80.0f;
                offset.z = -15.0f;
                rot.x = 45.0f;
                rot.y = -actor->rotY;
                rot.z = 0.0f;
                PSMTXRotRad(mtx, 'Y', MTXDegToRad(actor->rotY));
                PSMTXMultVec(mtx, &offset, &offset);
                PSMTXMultVec(mtx, &rot, &rot);
                PSVECAdd(&pos, &offset, &pos);
                Hu3DParManRotSet(lbl_1_bss_28C[i], rot.x, rot.y, rot.z);
                Hu3DParManPosSet(lbl_1_bss_28C[i], pos.x, pos.y, pos.z);
            }
        } else {
            if (lbl_1_bss_2D8[i]->velY <= 0.0f) {
                MgActorColAttrReset(lbl_1_bss_2D8[i], 4);
            }
        }
    }
}

void fn_1_43A8(s8 *a, s8 *b, s8 n)
{
    s32 i;
    s32 j;
    s8 tmpA;
    s8 tmpB;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (a[i] > a[j]) {
                tmpA = a[i];
                a[i] = a[j];
                a[j] = tmpA;
                if (b) {
                    tmpB = b[i];
                    b[i] = b[j];
                    b[j] = tmpB;
                }
            }
        }
    }
}

void fn_1_4448(void)
{
    s8 ids[4];
    s8 count[4];
    s32 i;
    s32 maxCnt;
    s32 k;
    s32 winnerNum = 0;
    s32 run;
    s32 rank;
    s32 j;
    s8 cnt;
    s8 cnt2;
    s32 prev;
    s32 first;
    s32 other;

    maxCnt = 0;
    for (i = 0; i <= 3; i++) {
        cnt = 0;
        j = 5;
        while (j-- != 0) {
            if (i == lbl_1_bss_2A0[j]) {
                cnt++;
            }
        }
        cnt2 = cnt;
        lbl_1_bss_3C[i] = (s8)cnt2;
        if (maxCnt < lbl_1_bss_3C[i]) {
            maxCnt = lbl_1_bss_3C[i];
        }
    }
    winnerNum = 0;
    if (lbl_1_bss_3C[0] != lbl_1_bss_3C[1] || lbl_1_bss_3C[1] != lbl_1_bss_3C[2] || lbl_1_bss_3C[2] != lbl_1_bss_3C[3]) {
        for (i = 0; i < 4; i++) {
            count[i] = lbl_1_bss_3C[i];
            ids[i] = i;
        }
        fn_1_43A8(count, ids, 4);
        run = 0;
        rank = 0;
        prev = count[3];
        i = 4;
        while (i-- != 0) {
            if (prev != count[i]) {
                rank += run;
                run = 1;
            } else {
                run++;
            }
            if (rank == 0) {
                first = ids[i];
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[first].mgCoinBonus = 10;
                }
            } else {
                other = ids[i];
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[other].mgCoinBonus = 0;
                }
            }
            prev = count[i];
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_3C[i] == maxCnt) {
                lbl_1_bss_3C[i] = 1;
                ids[winnerNum] = lbl_1_bss_2FC[i]->charNo;
                winnerNum++;
            } else {
                lbl_1_bss_3C[i] = 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_3C[i] = 0;
        }
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[0].mgCoinBonus = 0;
        }
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[1].mgCoinBonus = 0;
        }
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[2].mgCoinBonus = 0;
        }
        if (_CheckFlag(0x1000F) == 0) {
            GwPlayer[3].mgCoinBonus = 0;
        }
    }
    for (i = winnerNum; i < 4; i++) {
        ids[i] = -1;
    }
    MgSeqWinnerSet(ids[0], ids[1], ids[2], ids[3]);
}

void fn_1_48A0(s16 mode, s16 frameNo)
{
    s32 i;

    MgActorExec();
    for (i = 0; i < 4; i++) {
        MgPlayerPauseOn(lbl_1_bss_2FC[i]);
    }
    Hu3DCameraPosGet(1, &lbl_1_bss_58[0], &lbl_1_bss_58[1], &lbl_1_bss_58[2]);
    MgSeqModeNext();
}

void fn_1_4920(s16 mode, s16 frameNo)
{
    Vec cam[3];
    Vec pos;
    s32 i;
    s32 power;
    s32 target;

    MgActorExec();
    for (i = 0; i < 5; i++) {
        switch (i) {
            case 0:
                target = 0x2C;
                break;
            case 1:
                target = 0x32;
                break;
            case 2:
                target = 0x32;
                break;
            case 3:
                target = 0x36;
                break;
            case 4:
                target = 0x3A;
                break;
        }
        if (frameNo == target) {
            lbl_1_bss_2D8[i]->gravity = 100.0f;
            HuAudFXPlayVolPan(0x937, 111.0f + 16.0f * (lbl_1_bss_2D8[i]->pos.z / 700.0f),
                64.0f + 16.0f * (lbl_1_bss_2D8[i]->pos.x / 700.0f));
        } else if (frameNo < target) {
            lbl_1_bss_2D8[i]->velY = 100.0f;
        }
    }
    if (frameNo >= 0x1E) {
        if (frameNo < 0x77) {
            power = (frameNo - 0x1D) / 1.5;
            if (power == 0) {
                power = 1;
            }
            if (power >= 0x28) {
                power = 0x28;
            }
            if (lbl_1_bss_40[4] < 0) {
                lbl_1_bss_40[4] = HuAudFXPlay(0x3A1);
            }
            HuAudFXVolSet(lbl_1_bss_40[4], 63.0f + 64.0f * (power / 40.0f));
            if (frameNo % 10 == 0) {
                i = 4;
                while (i-- != 0) {
                    if (GwPlayerConf[i].type == 0) {
                        if (power < 0xF) {
                            omVibrate(lbl_1_bss_2FC[i]->playerNo, 0xC, 6, 6);
                        } else if (power < 0x1E) {
                            omVibrate(lbl_1_bss_2FC[i]->playerNo, 0xC, 4, 2);
                        } else {
                            omVibrate(lbl_1_bss_2FC[i]->playerNo, 0xC, 0xC, 0);
                        }
                    }
                }
            }
            cam[0] = lbl_1_bss_58[0];
            cam[1] = lbl_1_bss_58[1];
            cam[2] = lbl_1_bss_58[2];
            cam[0].x += frandmod(power * 20) / 10.0f - power;
            cam[0].y += frandmod(power * 20) / 10.0f - power;
            cam[0].z += frandmod(power * 20) / 10.0f - power;
            cam[2].x += frandmod(power * 20) / 10.0f - power;
            cam[2].y += frandmod(power * 20) / 10.0f - power;
            cam[2].z += frandmod(power * 20) / 10.0f - power;
            Hu3DCameraPosSetV(1, &cam[0], &cam[1], &cam[2]);
        } else if (frameNo == 0x77) {
            if (lbl_1_bss_40[4] >= 0) {
                HuAudFXStop(lbl_1_bss_40[4]);
                lbl_1_bss_40[4] = -1;
            }
            Hu3DCameraPosSetV(1, &lbl_1_bss_58[0], &lbl_1_bss_58[1], &lbl_1_bss_58[2]);
        } else if (frameNo == 0x78) {
            HuAudFXPlay(0x936);
            Hu3DMotionTimeSet(lbl_1_bss_0->mdlId[5], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_0->mdlId[5], 0x40000002);
        } else if (frameNo == 0xD2) {
            lbl_1_bss_1C = 1;
            for (i = 0; i < 4; i++) {
                Hu3DModelShadowSet(lbl_1_bss_2FC[i]->actor->mdlId);
                lbl_1_bss_2FC[i]->actor->gravity = 150.0f;
                MgActorColAttrSet(lbl_1_bss_2FC[i]->actor, 2);
                MgPlayerPauseOff(lbl_1_bss_2FC[i], &lbl_1_data_28[i]);
            }
        }
    }
    if (lbl_1_bss_1C == 1) {
        MgActorPosGet(lbl_1_bss_2FC[0]->actor, &pos);
        if (pos.y < 1000.0f) {
            lbl_1_bss_1C = 2;
            for (i = 0; i < 4; i++) {
                MgActorColAttrReset(lbl_1_bss_2FC[i]->actor, 2);
            }
        }
    }
    if (lbl_1_bss_20 == 0 && (lbl_1_bss_2FC[0]->actor->colGroundAttr & 0x407F) != 0) {
        lbl_1_bss_20 = 1;
        i = 4;
        while (i-- != 0) {
            if (GwPlayerConf[i].type == 0) {
                omVibrate(lbl_1_bss_2FC[i]->playerNo, 0xC, 0xC, 0);
            }
        }
    }
}

void fn_1_5288(s16 mode, s16 frameNo)
{
    Vec pos;
    ANIMDATA *anim;
    s32 i;

    if (lbl_1_bss_24 == 0) {
        MgActorPosGet(lbl_1_bss_2FC[0]->actor, &pos);
        if (pos.y < 1000.0f) {
            lbl_1_bss_24 = 1;
            for (i = 0; i < 4; i++) {
                MgActorColAttrReset(lbl_1_bss_2FC[i]->actor, 2);
            }
        }
    }
    if (lbl_1_bss_28[0] == 0 && (lbl_1_bss_2FC[0]->actor->colGroundAttr & 0x407F) != 0) {
        lbl_1_bss_28[0] = 1;
        i = 4;
        while (i-- != 0) {
            if (GwPlayerConf[i].type == 0) {
                omVibrate(lbl_1_bss_2FC[i]->playerNo, 0xC, 0xC, 0);
            }
        }
    }
    if (frameNo == 1) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x210001, 0x10000000, HEAP_MODEL));
        lbl_1_bss_54 = HuAudBGMPlay(0x35);
        Hu3DParManInit();
        for (i = 0; i < 5; i++) {
            lbl_1_data_1B4.colorStart[0] = lbl_1_data_204[i][0];
            lbl_1_data_1B4.colorStart[1] = lbl_1_data_204[i][1];
            lbl_1_data_1B4.colorEnd[0] = lbl_1_data_204[i][2];
            lbl_1_data_1B4.colorEnd[1] = lbl_1_data_204[i][3];
            lbl_1_bss_7C[i] = lbl_1_data_1B4;
            lbl_1_bss_28C[i] = Hu3DParManCreate(anim, 100, &lbl_1_bss_7C[i]);
            Hu3DParManAttrSet(lbl_1_bss_28C[i], 0x65);
            Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_28C[i]), 1);
        }
    }
    MgActorExec();
}

void fn_1_55C8(s16 mode, s16 frameNo)
{
    MGACTOR *actor;
    s32 i;

    switch (frameNo) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (GwPlayerConf[i].type == 0) {
                    MgPlayerAttrReset(lbl_1_bss_2FC[i], 1);
                }
            }
            for (i = 0; i <= 3; i++) {
                MgActorPosGet(lbl_1_bss_2FC[i]->actor, &lbl_1_bss_20C[i]);
            }
            fn_1_EA08(lbl_1_bss_4);
            break;
        case 0x1E0:
            i = 0;
            goto fall;
        case 0x3C0:
            i = 1;
            goto fall;
        case 0x5A0:
            i = 2;
            goto fall;
        case 0x780:
            i = 3;
        fall:
            actor = lbl_1_bss_2C8[lbl_1_bss_2C4[i]];
            OSReport(lbl_1_data_3A2, actor->param - 4);
            lbl_1_bss_40[actor->param - 4] = HuAudFXPlayVolPan(0x93A, 111.0f + 16.0f * (lbl_1_data_58[actor->param - 4].z / 700.0f),
                                                               64.0f + 16.0f * (lbl_1_data_58[actor->param - 4].x / 700.0f));
            actor->gravity = 160.0f;
            MgActorColAttrReset(actor, 4);
            break;
    }
    lbl_1_bss_C++;
    lbl_1_bss_10++;
    lbl_1_bss_23C[0] = lbl_1_data_C4[0];
    if (lbl_1_bss_C < 71.42857f) {
        lbl_1_bss_23C[0].y += 7.0f * lbl_1_bss_C;
    } else if (lbl_1_bss_C < 142.85715f) {
        lbl_1_bss_23C[0].y += 500.0f - 7.0f * (lbl_1_bss_C - 71.42857f);
    } else {
        lbl_1_bss_C = 0;
    }
    Hu3DModelPosSetV(lbl_1_bss_0->mdlId[3], &lbl_1_bss_23C[0]);
    lbl_1_bss_23C[1] = lbl_1_data_C4[1];
    if (lbl_1_bss_10 < 100.0f) {
        lbl_1_bss_23C[1].x += 3.0f * lbl_1_bss_10;
    } else if (lbl_1_bss_10 < 200.0f) {
        lbl_1_bss_23C[1].x += 300.0f - 3.0f * (lbl_1_bss_10 - 100.0f);
    } else {
        lbl_1_bss_10 = 0;
    }
    Hu3DModelPosSetV(lbl_1_bss_0->mdlId[4], &lbl_1_bss_23C[1]);
    for (i = 0; i < lbl_1_bss_8; i++) {
        fn_1_C31C(lbl_1_bss_2EC[i]);
    }
    fn_1_4100();
}

void fn_1_5C04(s16 mode, s16 frameNo)
{
    COL_ATTRPARAM attrParam;
    s32 i;

    lbl_1_bss_18 = 1;
    if (frameNo == 0) {
        lbl_1_bss_14 = 1;
        MgActorColAttrParamGet(&attrParam, 1);
        attrParam.yDeviate = 0.0f;
        MgActorColAttrParamSet(&attrParam, 1);
        MgActorColAttrParamGet(&attrParam, 2);
        attrParam.yDeviate = 0.0f;
        MgActorColAttrParamSet(&attrParam, 2);
        MgActorColAttrParamGet(&attrParam, 0x80);
        attrParam.yDeviate = 1.0f;
        MgActorColAttrParamSet(&attrParam, 0x80);
        MgActorColAttrParamGet(&attrParam, 0x100);
        attrParam.yDeviate = 1.0f;
        MgActorColAttrParamSet(&attrParam, 0x100);
        i = 4;
        while (i-- != 0) {
            if (GwPlayerConf[i].type == 0) {
                MgPlayerAttrSet(lbl_1_bss_2FC[i], 5);
                lbl_1_bss_2FC[i]->squishTime = 0.0f;
            }
        }
        MgSeqModeDelaySet(7, 0xB4);
        HuAudSStreamStop(lbl_1_bss_54);
    }
    fn_1_4100();
}

static void fn_1_5D88(MGPLAYER *player, s32 idx)
{
    if (lbl_1_bss_14 == 2) {
        HuAudFXPlayVolPan((&lbl_1_data_254[player->charNo])[idx], 0x7F, 64.0f + 16.0f * (player->actor->pos.x / 300.0f));
    } else {
        HuAudFXPlayVolPan((&lbl_1_data_254[player->charNo])[idx], 0x7F, 64.0f + 16.0f * (player->actor->pos.x / 700.0f));
    }
}

void fn_1_5EAC(s16 mode, s16 frameNo)
{
    Vec cam[3];
    s32 i;
    s32 allLost;
    HU3DMOTID mot;

    if (frameNo <= 0x3C) {
        fn_1_4100();
    }
    switch (frameNo) {
        case 0:
            WipeCreate(2, 6, 0x3C);
            break;
        case 0x3C:
            fn_1_4448();
            WipeCreate(1, 6, 0x3C);
            i = 4;
            while (i-- != 0) {
                Hu3DModelAttrReset(lbl_1_bss_2FC[i]->actor->mdlId, 1);
                Hu3DModelScaleSet(lbl_1_bss_2FC[i]->actor->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelRotSet(lbl_1_bss_2FC[i]->actor->mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelPosSetV(lbl_1_bss_2FC[i]->actor->mdlId, &lbl_1_data_27C[i]);
                if (lbl_1_bss_2FC[i]->motNo != 0) {
                    CharMotionShiftSet(lbl_1_bss_2FC[i]->charNo, lbl_1_bss_2FC[i]->omObj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                    lbl_1_bss_2FC[i]->motNo = 0;
                }
                lbl_1_bss_2FC[i]->actor->pos = lbl_1_data_27C[i];
            }
            i = 5;
            while (i-- != 0) {
                Hu3DModelAttrSet(lbl_1_bss_2D8[i]->mdlId, 1);
            }
            i = 4;
            while (i-- != 0) {
                Hu3DModelAttrSet(lbl_1_bss_2C8[i]->mdlId, 1);
            }
            i = 5;
            while (i-- != 0) {
                Hu3DParManAttrSet(lbl_1_bss_28C[i], 1);
            }
            Hu3DCameraPosGet(1, &cam[0], &cam[1], &cam[2]);
            cam[2].x = 0.0f;
            cam[2].y = 200.0f;
            cam[2].z = 0.0f;
            cam[0].x = 0.0f;
            cam[0].y = 450.0f;
            cam[0].z = 1400.0f;
            Hu3DCameraPerspectiveSet(1, 40.0f, 20.0f, 10000.0f, 1.2f);
            Hu3DCameraPosSetV(1, &cam[0], &cam[1], &cam[2]);
            fn_1_4448();
            lbl_1_bss_14 = 2;
            break;
        case 0x78:
            allLost = 1;
            OSReport(lbl_1_data_3A6);
            i = 4;
            while (i-- != 0) {
                if (lbl_1_bss_3C[i] != 0) {
                    mot = CharMotionCreate(lbl_1_bss_2FC[i]->charNo, 0x8C0030);
                    allLost = 0;
                } else {
                    mot = CharMotionCreate(lbl_1_bss_2FC[i]->charNo, 0x8C0031);
                }
                CharMotionShiftSet(lbl_1_bss_2FC[i]->charNo, mot, 0.0f, 5.0f, 0);
            }
            if (allLost != 0) {
                fn_1_5D88(lbl_1_bss_2FC[0], 0);
                fn_1_5D88(lbl_1_bss_2FC[1], 0);
                fn_1_5D88(lbl_1_bss_2FC[2], 0);
                fn_1_5D88(lbl_1_bss_2FC[3], 0);
            }
            MgSeqModeNext();
            break;
    }
}

void fn_1_6730(s16 mode, s16 frameNo)
{
}

void fn_1_6734(s16 mode, s16 frameNo)
{
    if (frameNo >= 0x3C) {
        MgSeqModeNext();
    }
}

void fn_1_6764(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

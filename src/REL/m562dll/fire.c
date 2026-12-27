#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "humath.h"
#include "math.h"
#include "string.h"
#include "dolphin.h"

#include "REL/m562dll.h"
#include "REL/m562dll/effect.h"
#include "REL/m562dll/fire.h"

// View of the player object (player.c) as far as the fireballs need it.
// TODO(shared header): m562dll.h M562Player lacks these fields.
typedef struct M562FirePlayer_s {
    /* 0x000 */ char unk0[4];
    /* 0x004 */ u16 state;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ s16 unk8;
    /* 0x00A */ s16 unkA;
    /* 0x00C */ char unkC[4];
    /* 0x010 */ s16 unk10;
    /* 0x012 */ char unk12[2];
    /* 0x014 */ s16 padNo;
    /* 0x016 */ char unk16[0x52];
    /* 0x068 */ float height;
    /* 0x06C */ char unk6C[0x24];
    /* 0x090 */ float rotY;
    /* 0x094 */ char unk94[0xC];
    /* 0x0A0 */ Vec pos;
    /* 0x0AC */ char unkAC[0x18];
    /* 0x0C4 */ float jumpSpd;
    /* 0x0C8 */ char unkC8[0x68];
    /* 0x130 */ M562FireObj *holding;
} M562FirePlayer;

#define M562_FIRE_PLAYER(work) ((M562FirePlayer *)((char *)(work) + 0x28))
#define M562_FIRE_CAM(work) ((M562Camera *)((char *)(work) + 0x1BC))

#define M562_ANG(x, z) (180.0 * (atan2((x), (z)) / 3.141592653589793))
#define M562_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))
#define M562_ANGW(x, z) \
    (M562_ANG(x, z) > 180.0 ? M562_ANG(x, z) - 360.0 \
                            : (M562_ANG(x, z) <= -180.0 ? 360.0 + M562_ANG(x, z) : M562_ANG(x, z)))

// TODO(shared header): player.c
void fn_1_AD68(M562FirePlayer *player);
float fn_1_36EC(float cur, float target, float rate);

static void fn_1_14390(M562ColObj *a, M562ColObj *b);
static void fn_1_14438(M562FireObj *a, M562FireObj *b);
static void fn_1_14B68(M562FirePlayer *player, M562FireObj *obj);
static void fn_1_152C8(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void fn_1_153A4(M562FireFx *fx, M562FireMain *main);
static void fn_1_154FC(M562FireFx *fx);
static void fn_1_15554(M562FireFx *fx);
static void fn_1_15B78(M562FireFx *fx);
static void fn_1_15D40(M562FireObj *obj, s16 no, M562FireMain *main);
static void fn_1_16218(M562FireObj *obj);
void fn_1_162A0(M562FireObj *obj);
M562FireFx *fn_1_15308(M562FireMain *main, M562FireObj *obj);
void fn_1_15390(M562FireMain *main, M562FireFx *fx);
static void fn_1_16350(M562FireObj *obj);
static void fn_1_16AC0(M562FireObj *obj);
static void fn_1_16CF4(M562FireObj *obj);
static void fn_1_16D08(M562FireObj *obj);
static void fn_1_170E0(M562FireObj *obj);
static s32 fn_1_174C0(M562FireObj *obj);
static s32 fn_1_1776C(M562FireObj *obj);

s32 lbl_1_data_998[8] = {
    0x750061, 0x750062, 0x750063, 0x750064, 0x750065, 0x750066, 0x750067, 0x750068,
};

Vec lbl_1_data_9B8[2] = {
    { 0.0f, 7000.0f, 0.0f },
    { 0.0f, -1.0f, 0.0200000f },
};

GXColor lbl_1_data_9D0 = { 0xA0, 0x10, 0x00, 0xFF };

void fn_1_13CFC(M562FireMain *fire, M562Work *work)
{
    M562FireObj *obj;
    float dist;
    float tmp;
    s32 i;
    M562Work *w;
    s16 life;
    s16 smoke;
    M562Camera *cam;

    w = work;
    cam = M562_FIRE_CAM(w);
    memset(fire, 0, sizeof(M562FireMain));
    fire->work = work;
    fire->running = 0;
    fire->active = 0;
    fire->flameAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x75006C, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 6; i++) {
        fn_1_153A4(&fire->fx[i], fire);
    }
    switch (w->dif) {
        case 0:
            life = 0x23;
            break;
        case 1:
            life = 0x1E;
            break;
        case 2:
            life = 0x19;
            break;
        case 3:
            life = 0x14;
            break;
    }
    fire->aliveCnt = life;
    smoke = Hu3DModelCreate(HuDataSelHeapReadNum(0x750014, 0x10000000, HEAP_MODEL));
    fire->smokeModelId = smoke;
    Hu3DModelAttrSet(smoke, 1);
    fire->smokeMotId = Hu3DJointMotion(smoke, HuDataSelHeapReadNum(0x750069, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(smoke, fire->smokeMotId);
    Hu3DModelAttrReset(smoke, 0x40000001);
    for (i = 0; i < 0x23; i++) {
        obj = &fire->obj[i];
        fn_1_15D40(obj, i, fire);
        if (i >= life) {
            obj->state = 7;
        } else {
            do {
                obj->pos.y = 0.0f;
                obj->pos.x = -625.0f + 1250.0f * ((float)(frand() % 10000) / 10000.0f);
                obj->pos.z = -500.0f + 1000.0f * ((float)(frand() % 10000) / 10000.0f);
                tmp = obj->pos.x * obj->pos.x + obj->pos.z * obj->pos.z;
                dist = sqrtf(tmp);
            } while (!(dist > 200.0f));
        }
        if (i < 5) {
            obj->isLeader = 1;
        }
    }
    fn_1_2CD6C((M562ColList *)((char *)w + 0x286C), 0x24);
    fn_1_2CE3C((M562ColList *)((char *)w + 0x286C), (M562ColCallback)fn_1_14390);
}

void fn_1_140E4(M562FireMain *fire)
{
    s32 i;
    M562Work *work;

    work = fire->work;
    fn_1_2CDE8((M562ColList *)((char *)work + 0x286C));
    for (i = 0; i < 0x23; i++) {
        fn_1_16218(&fire->obj[i]);
    }
    Hu3DMotionKill(fire->smokeMotId);
    Hu3DModelKill(fire->smokeModelId);
    for (i = 0; i < 6; i++) {
        fn_1_154FC(&fire->fx[i]);
    }
    memset(fire, 0, sizeof(M562FireMain));
}

void fn_1_14190(M562FireMain *fire)
{
    Vec pos;
    M562Work *work;
    M562FirePlayer *player;
    M562FireObj *obj;
    float rad;
    s32 i;

    work = fire->work;
    player = M562_FIRE_PLAYER(work);
    fire->aliveCnt = 0;
    for (i = 0; i < 0x23; i++) {
        obj = &fire->obj[i];
        obj->active = fire->running;
        fn_1_16350(obj);
        if (obj->state < 6) {
            fire->aliveCnt++;
        }
        if (obj->shown != 0 && player->holding != obj && obj->state != 4 && obj->state <= 5
            && (obj->state != 5 || !(obj->velY >= 0.0f))) {
            pos = obj->pos;
            pos.y += 60.0f;
            rad = 60.0f;
            if (obj->state == 5) {
                rad *= 1.3f;
            }
            fn_1_2CE8C((M562ColList *)((char *)work + 0x286C), 1, 0, &pos, rad, (s32)obj);
        }
    }
    if (fire->running != 0) {
        rad = 0.5f * player->height;
        pos = player->pos;
        pos.y += rad;
        fn_1_2CE8C((M562ColList *)((char *)work + 0x286C), 0, 0, &pos, rad, (s32)player);
        fn_1_2CE44((M562ColList *)((char *)work + 0x286C));
    }
    for (i = 0; i < 6; i++) {
        fire->fx[i].running = fire->running;
        fn_1_15554(&fire->fx[i]);
    }
}

static void fn_1_14390(M562ColObj *a, M562ColObj *b)
{
    if (*(u16 *)&a->id == 1 && *(u16 *)&b->id == 1) {
        fn_1_14438((M562FireObj *)a->user, (M562FireObj *)b->user);
        return;
    }
    if (*(u16 *)&a->id == 0) {
        if (*(u16 *)&b->id == 1) {
            fn_1_14B68((M562FirePlayer *)a->user, (M562FireObj *)b->user);
            return;
        }
    }
    if (*(u16 *)&a->id == 1 && *(u16 *)&b->id == 0) {
        fn_1_14B68((M562FirePlayer *)b->user, (M562FireObj *)a->user);
    }
}

// NONMATCHING: float local register allocation, and the original loads the 0.0f compare operand after the Vec field (operand order of an fcmpu); structdiff STRUCT OK~
static void fn_1_14438(M562FireObj *a, M562FireObj *b)
{
    Vec diff;
    float aLo, aHi, bLo, bHi;
    float dist;
    float midA, midB;
    float dA, dB, dMax, dMin, dMid, ratio;
    float ang;

    aLo = a->pos.y;
    aHi = 120.0f + aLo;
    bLo = b->pos.y;
    bHi = 120.0f + bLo;
    if (a->state != 4 && a->subState != 4 && a->state <= 5 && b->state <= 5) {
        if (a->state == 5) {
            fn_1_162A0(b);
        }
        if (b->state == 5) {
            fn_1_162A0(a);
        }
        if ((aLo >= bLo && aHi <= bHi) || (aLo <= bLo && aHi >= bHi) || (aHi >= bLo && aHi <= bHi)) {
            diff.x = a->pos.x - b->pos.x;
            diff.y = 0.0f;
            diff.z = a->pos.z - b->pos.z;
            dist = PSVECMag(&diff);
            if (dist < 100.0f) {
                if (diff.x != 0.0f || diff.z != 0.0f) {
                    PSVECNormalize(&diff, &diff);
                } else {
                    diff.x = 0.0f;
                    diff.z = 1.0f;
                }
                a->angleGoal = M562_ANGW(diff.x, diff.z);
                b->angleGoal = M562_ANGW(-diff.x, -diff.z);
                PSVECScale(&diff, &diff, 100.0f - dist);
                midA = 0.5f * (aLo + aHi);
                midB = 0.5f * (bLo + bHi);
                dA = (midA - aLo) >= 0.0f ? (midA - aLo) : -(midA - aLo);
                dB = (midB - bLo) >= 0.0f ? (midB - bLo) : -(midB - bLo);
                dMax = dA > dB ? dA : dB;
                dMin = dA > dB ? dB : dA;
                ang = dMin;
                dMid = (midA - midB) >= 0.0f ? (midA - midB) : -(midA - midB);
                ratio = dMid < dMax ? 1.0f : 1.0f - ((dMid - dMax) / ang);
                a->pos.x += 0.5f * diff.x * ratio;
                a->pos.z += 0.5f * diff.z * ratio;
                b->pos.x -= 0.5f * diff.x * ratio;
                b->pos.z -= 0.5f * diff.z * ratio;
            }
        }
    }
}

// NONMATCHING: float local register allocation, one extra stack temp for the inlined sqrtf result, 0.0f compare operand order; structdiff STRUCT OK~
static void fn_1_14B68(M562FirePlayer *player, M562FireObj *obj)
{
    Vec diff;
    float pLo, pHi, oLo, oHi;
    float dist;
    float midP, midO;
    float dP, dO, dMax, dMin, dMid, ratio;
    float jump;

    pLo = player->pos.y;
    pHi = pLo + player->height;
    oLo = obj->pos.y;
    oHi = 120.0f + oLo;
    if (obj->state <= 3
        && ((pHi == oHi && pLo == oLo) || (pHi <= oHi && pHi >= oLo) || (pLo <= oHi && pLo >= oLo)
            || (oHi <= pHi && oHi >= pLo) || (oLo <= pHi && oLo >= pLo))) {
        diff.x = player->pos.x - obj->pos.x;
        diff.y = 0.0f;
        diff.z = player->pos.z - obj->pos.z;
        dist = PSVECMag(&diff);
        if (dist < 110.0f) {
            if (diff.x != 0.0f || diff.z != 0.0f) {
                PSVECNormalize(&diff, &diff);
            } else {
                diff.x = 0.0f;
                diff.z = 1.0f;
            }
            obj->angleGoal = M562_ANGW(-diff.x, -diff.z);
            PSVECScale(&diff, &diff, 110.0f - dist);
            if (obj->fxStep >= 3 && (player->state == 1 || player->state == 2) && player->unk10 == 0) {
                player->unkA = 0;
                player->unk6 = 0;
                player->unk8 = 0;
                player->state = 4;
            }
            midP = 0.5f * (pLo + pHi);
            midO = 0.5f * (oLo + oHi);
            dP = (midP - pLo) >= 0.0f ? (midP - pLo) : -(midP - pLo);
            dO = (midO - oLo) >= 0.0f ? (midO - oLo) : -(midO - oLo);
            dMax = dP > dO ? dP : dO;
            dMin = dP > dO ? dO : dP;
            dMid = (midP - midO) >= 0.0f ? (midP - midO) : -(midP - midO);
            ratio = dMid < dMax ? 1.0f : 1.0f - ((dMid - dMax) / dMin);
            player->pos.x += 0.5f * diff.x * ratio;
            player->pos.z += 0.5f * diff.z * ratio;
            obj->pos.x -= 0.5f * diff.x * ratio;
            obj->pos.z -= 0.5f * diff.z * ratio;
            if (pLo > midO && dist < 88.0f) {
                if ((player->state == 1 || player->state == 2) && player->jumpSpd < 0.0f) {
                    player->jumpSpd = jump = sqrtf(600.0f);
                    fn_1_AD68(player);
                    omVibrate(player->padNo, 0xA, 4, 2);
                }
                fn_1_162A0(obj);
            }
        }
    }
}

static void fn_1_152C8(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;

    data = particleP->data;
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

M562FireFx *fn_1_15308(M562FireMain *main, M562FireObj *obj)
{
    M562FireFx *fx;
    s32 i;

    for (i = 0; i < 6; i++) {
        fx = &main->fx[i];
        if (fx->shown == 0 && fx->active == 0) {
            fx->active = 1;
            fx->pos = obj->pos;
            fx->angle = obj->angle;
            return fx;
        }
    }
    return NULL;
}

void fn_1_15390(M562FireMain *main, M562FireFx *fx)
{
    fx->active = 0;
    fx->owner = NULL;
}

static void fn_1_153A4(M562FireFx *fx, M562FireMain *main)
{
    HU3DPARTICLE *particle;
    s16 id;
    HU3DPARTICLEDATA *data;
    s32 i;
    M562FireMain *m;
    M562Camera *cam;
    M562Work *work;

    m = main;
    work = m->work;
    cam = M562_FIRE_CAM(work);
    memset(fx, 0, sizeof(M562FireFx));
    fx->main = main;
    fx->active = 0;
    fx->shown = 0;
    fx->running = 0;
    fx->emitting = 0;
    fx->unk48 = -1;
    fx->sndId = -1;
    id = Hu3DParticleCreate(m->flameAnim, 0xC);
    fx->particleId = id;
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, cam->camNo);
    Hu3DParticleHookSet(id, fn_1_152C8);
    Hu3DParticleBlendModeSet(id, 1);
    Hu3DParticleAnimModeSet(id, 0);
    particle = Hu3DData[id].hookData;
    particle->emitCnt = 0;
    particle->work = 0;
    particle->count = 1;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++) {
        fx->life[i] = 0;
        data->cameraBit = cam->camNo;
        data->scale = 0.0f;
        data++;
    }
}

static void fn_1_154FC(M562FireFx *fx)
{
    M562FireMain *main;
    M562Work *work;
    void *back;

    main = fx->main;
    work = main->work;
    back = (char *)work + 0x160;
    memset(fx, 0, sizeof(M562FireFx));
}

// NONMATCHING: the original keeps a few more dead/spilled locals (fx->main, work+0x160 pointer, particle id) so registers and stack offsets differ; fn_1_894's pan is passed as s32 by the original (extsh here); logic equals the asm
static void fn_1_15554(M562FireFx *fx)
{
    Vec scr;
    Vec pos;
    GXColor col;
    M562FireMain *main;
    M562Work *work;
    void *unused; // dead local of the original (work + 0x160)
    M562Camera *cam;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    float t;
    float pan;
    s16 liveCnt;
    s32 i;
    s32 j;
    s32 emitted;

    main = fx->main;
    work = main->work;
    unused = (char *)work + 0x160;
    cam = M562_FIRE_CAM(work);
    if (fx->running != 0 && fx->emitting == 0) {
        fx->emitting = 1;
    } else if (fx->running == 0 && fx->emitting != 0) {
        particle = Hu3DData[fx->particleId].hookData;
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++) {
            data->scale = 0.0f;
            data++;
        }
        fx->emitting = 0;
    }
    if (fx->emitting != 0 && fx->hold == 0) {
        if (fx->shown == 0) {
            if (fx->active != 0) {
                fx->shown = 1;
                if (fx->sndId < 0) {
                    fx->sndId = fn_1_814(0x8A0);
                }
            } else {
                if (fx->sndId >= 0) {
                    fn_1_83C(fx->sndId);
                    fx->sndId = -1;
                }
                return;
            }
        }
        if (fx->shown != 0 && fx->sndId >= 0) {
            Hu3D3Dto2D(&fx->pos, 2, &scr);
            pan = 2.0f * (scr.x / 576.0f - 0.5f);
            pan = 64.0f + 32.0f * pan;
            fn_1_894(fx->sndId, (s32)pan);
        }
        particle = Hu3DData[fx->particleId].hookData;
        data = particle->data;
        emitted = 0;
        liveCnt = 0;
        for (j = 0; j < particle->maxCnt; j++) {
            if (fx->life[j] != 0) {
                t = (float)fx->life[j] / 30.0f;
                pos.x = fx->pos.x + (30.0f + 100.0f * t) * HuSin(fx->angle);
                pos.y = 40.0f + fx->pos.y + 10.0f * ((1.0f - t) * (1.0f - t));
                pos.z = fx->pos.z + (30.0f + 100.0f * t) * HuCos(fx->angle);
                data->cameraBit = cam->camNo;
                data->scale = 20.0f + 60.0f * (t * t) + 10.0f * ((float)(frand() % 10000) / 10000.0f);
                data->color.r = 96.0f + 32.0f * (1.0f - t);
                data->color.g = 64.0f + 64.0f * (1.0f - t);
                data->color.b = 64.0f + 64.0f * (1.0f - t);
                data->color.a = 0xFF;
                data->pos.x = pos.x;
                data->pos.y = pos.y;
                data->pos.z = pos.z;
                if (fx->life[j]++ > 0x1E) {
                    fx->life[j] = 0;
                    data->scale = 0.0f;
                }
                liveCnt++;
            } else {
                if (fx->active != 0 && emitted == 0 && (fx->timer % 3) == 0) {
                    fx->life[j] = 1;
                    emitted = 1;
                }
                data->scale = 0.0f;
            }
            data++;
        }
        if (liveCnt != 0) {
            col = lbl_1_data_9D0;
            fn_1_15B78(fx);
        }
        if (liveCnt == 0 && fx->active == 0 && fx->shown != 0) {
            fx->shown = 0;
        }
        fx->timer++;
    }
}

static void fn_1_15B78(M562FireFx *fx)
{
    Vec diff;
    Vec dir;
    Vec fwd;
    M562FirePlayer *player;
    float mag;
    float dot;
    M562FireMain *main;
    M562Work *work;

    main = fx->main;
    work = main->work;
    player = M562_FIRE_PLAYER(work);
    if ((player->state == 1 || player->state == 2) && player->unk10 == 0) {
        PSVECSubtract(&player->pos, &fx->pos, &diff);
        mag = PSVECMag(&diff);
        if (mag < 170.0f) {
            if (diff.x == 0.0f && diff.z == 0.0f) {
                diff.z = 1.0f;
            }
            PSVECNormalize(&diff, &dir);
            fwd.x = HuSin(fx->angle);
            fwd.y = 0.0f;
            fwd.z = HuCos(fx->angle);
            dot = PSVECDotProduct(&dir, &fwd);
            if (dot >= cos(0.5235987755982988)) {
                player->unkA = 0;
                player->unk6 = 0;
                player->unk8 = 0;
                player->state = 4;
            }
        }
    }
}

static void fn_1_15D40(M562FireObj *obj, s16 no, M562FireMain *main)
{
    float t;
    s16 mdl;
    s16 shadow;
    s16 smoke;
    s32 i;
    M562FireMain *m;
    M562Work *work;
    M562Camera *cam;

    m = main;
    work = m->work;
    cam = M562_FIRE_CAM(work);
    memset(obj, 0, sizeof(M562FireObj));
    obj->main = main;
    obj->active = obj->shown = 0;
    obj->no = no;
    if (no == 0) {
        mdl =Hu3DModelCreate(HuDataSelHeapReadNum(0x750013, 0x10000000, HEAP_MODEL));
        obj->modelId = mdl;
        shadow = Hu3DModelCreate(HuDataSelHeapReadNum(0x750015, 0x10000000, HEAP_MODEL));
        obj->shadowId = shadow;
    } else {
        mdl = Hu3DModelLink(obj->main->obj[0].modelId);
        obj->modelId = mdl;
        shadow = Hu3DModelLink(obj->main->obj[0].shadowId);
        obj->shadowId = shadow;
    }
    t = (float)(frand() % 10000) / 10000.0f;
    obj->angleGoal = obj->angle = obj->rot.y = M562_WRAP(360.0f * (t - 0.5f));
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, obj->angle, 0.0f);
    Hu3DModelCameraSet(mdl, cam->camNo);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelPosSet(shadow, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(shadow, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(shadow, 0.8f, 0.8f, 0.8f);
    Hu3DModelCameraSet(shadow, cam->camNo);
    Hu3DModelLayerSet(shadow, 3);
    Hu3DModelAttrSet(shadow, 1);
    for (i = 0; i < 8; i++) {
        if (no == 0) {
            obj->motId[i] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_998[i], 0x10000000, HEAP_MODEL));
        } else {
            obj->motId[i] = obj->main->obj[0].motId[i];
        }
    }
    Hu3DMotionSet(mdl, obj->motId[0]);
    Hu3DModelAttrSet(mdl, 0x40000001);
    obj->motNo = obj->motNoGoal = 0;
    obj->motLoop = 1;
    smoke = Hu3DModelLink(m->smokeModelId);
    obj->smokeModelId = smoke;
    Hu3DModelRotSet(smoke, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(smoke, 0.5f, 0.5f, 0.5f);
    Hu3DModelCameraSet(smoke, cam->camNo);
    Hu3DModelLayerSet(smoke, 4);
    Hu3DModelAttrSet(smoke, 1);
    Hu3DMotionSet(smoke, m->smokeMotId);
    Hu3DModelAttrReset(smoke, 0x40000001);
}

static void fn_1_16218(M562FireObj *obj)
{
    s32 i;

    Hu3DModelKill(obj->smokeModelId);
    if (obj->no == 0) {
        for (i = 0; i < 8; i++) {
            Hu3DMotionKill(obj->motId[i]);
        }
    }
    Hu3DModelKill(obj->shadowId);
    Hu3DModelKill(obj->modelId);
    memset(obj, 0, sizeof(M562FireObj));
}

#define M562_FIRE_RELEASE_FX(obj)  \
    do {                           \
        M562FireFx *fx = (obj)->fx; \
        fx->active = 0;            \
        fx->owner = NULL;          \
        (obj)->fx = NULL;          \
        (obj)->fxTimer = 0;        \
        (obj)->fxStep = 0;         \
    } while (0)

void fn_1_162A0(M562FireObj *obj)
{
    M562FireMain *main;
    M562Work *work;

    main = obj->main;
    work = main->work;
    if (obj->state < 6) {
        if (obj->fx != 0) {
            M562_FIRE_RELEASE_FX(obj);
        }
        if (*(u16 *)&work->mode == 4) {
            fn_1_814(0x8A1);
        }
        obj->timer = 0xD;
        obj->state = 6;
    }
}

static void fn_1_16350(M562FireObj *obj)
{
    M562FireMain *main;
    M562FirePlayer *player;
    float maxTime;
    float x;
    float z;
    s16 mdl;
    s16 mdl2;
    u32 loop;

    main = obj->main;
    player = M562_FIRE_PLAYER(main->work);
    if (obj->active != 0 && obj->shown == 0) {
        Hu3DModelAttrReset(obj->modelId, 1);
        Hu3DModelAttrReset(obj->shadowId, 1);
        obj->shown = 1;
    } else if (obj->active == 0 && obj->shown != 0) {
        Hu3DModelAttrSet(obj->modelId, 1);
        Hu3DModelAttrSet(obj->shadowId, 1);
        obj->shown = 0;
    }
    if (obj->shown != 0) {
        if (main->active == 0) {
            if (obj->state < 4) {
                obj->state = 1;
                obj->timer = 1;
            }
            if (obj->fx != 0) {
                M562_FIRE_RELEASE_FX(obj);
            }
        }
        switch (obj->state) {
            case 0:
                if (obj->active != 0) {
                    Hu3DModelAttrReset(obj->modelId, 1);
                    Hu3DModelAttrReset(obj->shadowId, 1);
                }
                if (obj->isLeader != 0) {
                    obj->timer = (frand() % 60) + 0x3C;
                    obj->state = 3;
                    if (obj->fxWait > 0xB4 && (frand() % 10000) < 0x7D0U) {
                        if (obj->fxStep == 0) {
                            obj->fxStep = 1;
                            obj->timer = 0xB4;
                        }
                        obj->fxWait = 0;
                    }
                } else {
                    obj->timer = (frand() % 0x5A) + 0x5A;
                    if ((frand() & 1) != 0) {
                        obj->state = 1;
                        if (obj->fxWait > 0xB4 && (frand() % 10000) < 0x7D0U) {
                            if (obj->fxStep == 0) {
                                obj->fxStep = 1;
                                obj->timer = 0xB4;
                            }
                            obj->fxWait = 0;
                        }
                    } else {
                        obj->state = 2;
                    }
                }
                obj->subState = 0;
                obj->subTimer = 0;
                break;
            case 1:
                fn_1_16CF4(obj);
                if (--obj->timer <= 0) {
                    obj->timer = 0;
                    obj->state = 0;
                }
                break;
            case 2:
                fn_1_16D08(obj);
                if (--obj->timer <= 0) {
                    obj->timer = 0;
                    obj->state = 0;
                }
                break;
            case 3:
                fn_1_170E0(obj);
                if (--obj->timer <= 0) {
                    obj->timer = 0;
                    obj->state = 0;
                }
                break;
            case 4:
                fn_1_1776C(obj);
                break;
            case 5:
                if (fn_1_174C0(obj) != 0) {
                    M562FireMain *m2 = obj->main;
                    M562Work *w2 = m2->work;
                    if (obj->state >= 6) {
                        break;
                    }
                    if (obj->fx != 0) {
                        M562_FIRE_RELEASE_FX(obj);
                    }
                    if (*(u16 *)&w2->mode == 4) {
                        fn_1_814(0x8A1);
                    }
                    obj->timer = 0xD;
                    obj->state = 6;
                }
                break;
            case 6:
                obj->motNoGoal = 5;
                obj->motLoop = 0;
                if (obj->timer-- <= 0) {
                    Hu3DMotionTimeSet(obj->smokeModelId, 0.0f);
                    Hu3DModelPosSet(obj->smokeModelId, obj->pos.x, obj->pos.y, obj->pos.z - 10.0f);
                    Hu3DModelAttrReset(obj->smokeModelId, 1);
                    obj->smokeOn = 1;
                    Hu3DModelAttrSet(obj->modelId, 1);
                    Hu3DModelAttrSet(obj->shadowId, 1);
                    obj->timer = 0;
                    obj->state = 7;
                }
                break;
            case 7:
                Hu3DModelAttrSet(obj->modelId, 1);
                Hu3DModelAttrSet(obj->shadowId, 1);
                break;
        }
        fn_1_16AC0(obj);
        mdl = obj->modelId;
        if (obj->motNo != obj->motNoGoal && Hu3DMotionShiftIDGet(mdl) < 0) {
            obj->motNo = obj->motNoGoal;
            Hu3DModelAttrReset(mdl, 0x40000001);
            if (obj->motLoop != 0) {
                loop = 0x40000001;
            } else {
                loop = 0;
            }
            Hu3DMotionShiftSet(mdl, obj->motId[obj->motNo], 0.0f, 4.0f, loop);
        }
        if (obj != player->holding) {
            if (obj->state < 5) {
                obj->velY -= 1.5f;
                obj->pos.y += obj->velY;
                if (obj->pos.y <= 0.0f) {
                    obj->pos.y = 0.0f;
                    obj->velY = 0.0f;
                }
            }
            if (obj->pos.x > 625.0f) {
                x = 625.0f;
            } else {
                x = (obj->pos.x < -625.0f) ? -625.0f : obj->pos.x;
            }
            obj->pos.x = x;
            if (obj->pos.z > 500.0f) {
                z = 500.0f;
            } else {
                z = (obj->pos.z < -500.0f) ? -500.0f : obj->pos.z;
            }
            obj->pos.z = z;
        }
        Hu3DModelPosSet(mdl, obj->pos.x, obj->pos.y, obj->pos.z);
        Hu3DModelRotSet(mdl, obj->rot.x, obj->rot.y, obj->rot.z);
        if (obj->state == 4) {
            Hu3DModelPosSet(obj->shadowId, player->pos.x, 5.0f, player->pos.z);
        } else {
            Hu3DModelPosSet(obj->shadowId, obj->pos.x, 5.0f, obj->pos.z);
        }
        if (obj->smokeOn != 0) {
            mdl2 = obj->smokeModelId;
            maxTime = Hu3DMotionMaxTimeGet(mdl2);
            if (Hu3DMotionTimeGet(mdl2) >= maxTime) {
                Hu3DModelAttrSet(mdl2, 1);
                obj->smokeOn = 0;
            }
        }
    }
}

static void fn_1_16AC0(M562FireObj *obj)
{
    M562FireMain *main;
    s32 motNo2;
    s32 motNo;
    M562FireFx *fx;

    main = obj->main;
    switch (obj->fxStep) {
        case 0:
            break;
        case 1:
            fx = fn_1_15308(main, obj);
            if (fx == 0) {
                obj->fxTimer = 0;
                obj->fxStep = 0;
            } else {
                obj->fx = fx;
                obj->savedMotNo = obj->motNo;
                fx->owner = obj;
                fx->hold = 1;
                obj->fxTimer = 0x3C;
                obj->fxStep++;
        case 2:
                if (obj->state == 1) {
                    motNo = 3;
                } else {
                    motNo = 6;
                }
                obj->motNoGoal = motNo;
                obj->motLoop = 1;
                if (--obj->fxTimer <= 0) {
                    obj->fx->hold = 0;
                    obj->fxTimer = 0x5A;
                    obj->fxStep++;
                }
            }
            break;
        case 3:
            if (obj->fx != 0) {
                obj->fx->pos = obj->pos;
                obj->fx->angle = obj->angle;
            }
            if (obj->state == 1) {
                motNo2 = 4;
            } else {
                motNo2 = 7;
            }
            obj->motNoGoal = motNo2;
            obj->motLoop = 1;
            if (--obj->fxTimer <= 0) {
                obj->motNoGoal = obj->savedMotNo;
                obj->motLoop = 1;
                M562_FIRE_RELEASE_FX(obj);
            }
            break;
    }
    obj->fxWait++;
}

static void fn_1_16CF4(M562FireObj *obj)
{
    obj->motNoGoal = 0;
    obj->motLoop = 1;
}

static void fn_1_16D08(M562FireObj *obj)
{
    Vec step;
    float t;
    float base;
    u32 r;

    obj->motNoGoal = 2;
    obj->motLoop = 1;
    switch (obj->subState) {
        case 0:
            t = (float)(frand() % 10000) / 10000.0f;
            obj->angleGoal = M562_WRAP(obj->angle + 120.0f * (t - 0.5f));
            r = frand();
            obj->subTimer = (r % 0x5A) + 0x5A;
            obj->subState = 1;
            break;
        case 1:
            if (obj->pos.z <= -500.0f) {
                obj->angleGoal = 0.0f;
            } else if (obj->pos.z >= 500.0f) {
                obj->angleGoal = 180.0f;
            }
            if (obj->pos.x <= -625.0f) {
                obj->angleGoal = 90.0f;
            } else if (obj->pos.x >= 625.0f) {
                obj->angleGoal = -90.0f;
            }
            if (obj->subTimer-- <= 0) {
                obj->subTimer = 0;
                obj->subState = 0;
            }
            break;
    }
    obj->angle = fn_1_36EC(obj->angleGoal, obj->angle, 0.95f);
    step.x = 7.0 * HuSin(obj->angle);
    step.z = 7.0 * HuCos(obj->angle);
    obj->pos.x += step.x;
    obj->pos.z += step.z;
    obj->rot.y = obj->angle;
}

static void fn_1_170E0(M562FireObj *obj)
{
    Vec diff;
    float dist;
    float speed;
    M562FireMain *main;
    M562Work *work;
    M562FirePlayer *player;

    main = obj->main;
    work = main->work;
    player = M562_FIRE_PLAYER(work);
    speed = 7.0f;
    obj->motNoGoal = 2;
    obj->motLoop = 1;
    PSVECSubtract(&player->pos, &obj->pos, &diff);
    diff.y = 0.0f;
    dist = PSVECMag(&diff);
    if (diff.x != 0.0f || diff.z != 0.0f) {
        PSVECNormalize(&diff, &diff);
    }
    obj->angleGoal = M562_ANGW(diff.x, diff.z);
    if (obj->pos.z <= -500.0f) {
        obj->angleGoal = 0.0f;
    } else if (obj->pos.z >= 500.0f) {
        obj->angleGoal = 180.0f;
    }
    if (obj->pos.x <= -625.0f) {
        obj->angleGoal = 90.0f;
    } else if (obj->pos.x >= 625.0f) {
        obj->angleGoal = -90.0f;
    }
    if (dist < 300.0f) {
        obj->motNoGoal = 0;
        obj->motLoop = 1;
        speed = 0.0f;
    }
    obj->angle = fn_1_36EC(obj->angleGoal, obj->angle, 0.95f);
    diff.x = speed * HuSin(obj->angle);
    diff.z = speed * HuCos(obj->angle);
    obj->pos.x += diff.x;
    obj->pos.z += diff.z;
    obj->rot.y = obj->angle;
}

static s32 fn_1_174C0(M562FireObj *obj)
{
    Vec step;
    float sp;
    s32 done;
    M562FireMain *main;
    M562Work *work;
    M562FirePlayer *player;

    main = obj->main;
    work = main->work;
    player = M562_FIRE_PLAYER(work);
    done = 0;
    switch (obj->subState) {
        case 0:
            obj->motNoGoal = 0;
            obj->motLoop = 1;
            obj->velY = sqrtf(600.0f);
            obj->angleGoal = obj->angle = player->rotY;
            obj->subState = 1;
            break;
        case 1:
            obj->velY -= 1.5f;
            obj->pos.y += obj->velY;
            if (obj->velY < 0.0f && obj->pos.y <= 0.0f) {
                obj->rot.x = obj->rot.z = 0.0f;
                obj->pos.y = 0.0f;
                done = 1;
            }
            break;
    }
    step.x = 14.0 * HuSin(obj->angle);
    step.z = 14.0 * HuCos(obj->angle);
    obj->pos.x += step.x;
    obj->pos.z += step.z;
    obj->rot.y = obj->angle;
    return done;
}

static s32 fn_1_1776C(M562FireObj *obj)
{
    M562FireMain *main;
    M562Work *work;
    M562FirePlayer *player;

    main = obj->main;
    work = main->work;
    player = M562_FIRE_PLAYER(work);
    obj->motNoGoal = 0;
    obj->motLoop = 1;
    if (obj->fx != 0) {
        M562_FIRE_RELEASE_FX(obj);
    }
    return 0;
}

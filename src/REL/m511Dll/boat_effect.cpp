#include "REL/m511Dll.h"
extern "C" {
#include "game/frand.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h"
extern u32 GlobalCounter;
#endif
}
#include <dolphin/gx.h>
#include <dolphin/os.h>

extern "C" {
void fn_1_16E40(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);
void fn_1_1711C(m511::CBoatSplash *splash, HU3DPARTICLEDATA *data, int idx);
void fn_1_17544(m511::CBoatSplash *splash, HuVecF *pos, HuVecF *rot, float speed);
void fn_1_1757C(m511::CBoatSplash *splash, Mtx mtx);
void fn_1_17B94(HU3DMODEL *model, Mtx *mtx);
void fn_1_17D1C(m511::CBoatTrail *trail, HuVecF *pos, HuVecF *rot, float speed);
void fn_1_17E6C(m511::CBoatTrail *trail);
void fn_1_17EC8(m511::CBoatTrail *trail, Mtx mtx);
void fn_1_183C0(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);
void fn_1_18804(m511::CKibakoSplash *splash, HuVecF *pos);
void fn_1_1886C(m511::CKibakoSplash *splash, Mtx mtx);
}

static inline m511::CBoatSplash *GetSplash(HU3DPARTICLE *particle)
{
    return (m511::CBoatSplash *)particle->work;
}

static inline m511::CKibakoSplash *GetKSplash(HU3DPARTICLE *particle)
{
    return (m511::CKibakoSplash *)particle->work;
}

static const GXColor s_splashColor = { 0xEF, 0xFF, 0xFF, 0x00 };
static const GXColor s_trailColor = { 0xFF, 0xFF, 0xFF, 0x00 };
static const GXColor s_kibakoColor = { 0xEF, 0xFF, 0xFF, 0x00 };

extern "C" void fn_1_16E40(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    fn_1_1757C(GetSplash(particle), mtx);
}

m511::CBoatSplash::CBoatSplash()
    : m_emit(0)
{
    CEffect *effect = CEffect::GetSingletonPtr();
    int mdl = Hu3DParticleCreate(effect->GetAnim(1), 0x20);
    m_particle = (HU3DPARTICLE *)Hu3DData[(s16)mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_16E40);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_16E40); // writes its own particles only
#endif
    Hu3DParticleColSet(mdl, 0xEF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 0x400000);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0xF);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_speed = 0.0f;
    m_model = mdl;
    HU3DPARTICLEDATA *data = m_particle->data;
    for (int i = 0; i < m_particle->maxCnt; i++, data++) {
        fn_1_1711C(this, data, i);
    }
    m_particle->dataCnt = 0;
    m_speed = 0.0f;
}

m511::CBoatSplash::~CBoatSplash()
{
    Hu3DModelKill(m_model);
}

static inline void SplashSpawn(m511::CBoatSplash *splash, HU3DPARTICLEDATA *data, int idx)
{
    float spd;
    float dirAng;
    float ang;
    float vx;
    float vz;
    float side;
    float sideCopy;
    float sinA;
    float cosA;
    double z;
    double y;
    double x;
    data->time = 0;
    data->parManId = (frand() & 0xF) + 7;
    if ((idx & 1) == 0) {
        side = -1.0f;
    } else {
        side = 1.0f;
    }
    sideCopy = side;
    ang = (float)((3.141592653589793 * (double)(180.0f + splash->m_rot.y)) / 180.0);
    sinA = (float)sin((double)ang);
    cosA = (float)cos((double)ang);
    z = splash->m_pos.z + (100.0f * cosA);
    y = splash->m_pos.y;
    x = splash->m_pos.x + (100.0f * sinA);
    splash->m_spawn.x = x;
    splash->m_spawn.y = y;
    splash->m_spawn.z = z;
    if (sideCopy > -1.0f) {
        dirAng = (float)((3.141592653589793 * (double)(splash->m_rot.y - 90.0f)) / 180.0);
    } else {
        dirAng = (float)((3.141592653589793 * (double)(90.0f + splash->m_rot.y)) / 180.0);
    }
    spd = 7.0f * splash->m_speed;
    if (spd > 1.0f) {
        spd = 1.0f;
    }
    vx = (float)((double)spd * sin((double)dirAng));
    vz = (float)((double)spd * cos((double)dirAng));
    data->accel.x = vx;
    data->accel.y = spd;
    data->accel.z = vz;
    data->vel.y = 1.0896277f;
    data->pos.x = splash->m_spawn.x + (50.0f * vx);
    data->pos.y = splash->m_spawn.y;
    data->pos.z = splash->m_spawn.z + (50.0f * vz);
    data->scale = 100.0f * (0.4f + (0.2f * (0.000015258789f * (float)(int)(u16)CRandom::irandom())));
    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(int)(u16)CRandom::irandom()));
    data->color = s_splashColor;
}

extern "C" void fn_1_1711C(m511::CBoatSplash *splash, HU3DPARTICLEDATA *data, int idx)
{
    SplashSpawn(splash, data, idx);
}

extern "C" void fn_1_17544(m511::CBoatSplash *splash, HuVecF *pos, HuVecF *rot, float speed)
{
    splash->m_pos.x = pos->x;
    splash->m_pos.y = pos->y;
    splash->m_pos.z = pos->z;
    splash->m_rot.x = rot->x;
    splash->m_rot.y = rot->y;
    splash->m_rot.z = rot->z;
    splash->m_speed = speed;
}

extern "C" void fn_1_1757C(m511::CBoatSplash *splash, Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[splash->m_model];
    HU3DPARTICLE *particle = splash->m_particle;
    HU3DPARTICLEDATA *data = particle->data;
    int i;
    float prevVy;
    float floorY;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->color.a += 0x10;
                if (data->color.a < 0x80) {
                    goto move;
                }
                data->color.a = 0x80;
                data->time++;
            case 1:
                data->color.a -= data->parManId;
                if (data->color.a > 0x19) {
                    goto move;
                }
                data->color.a = 0;
                data->time++;
            case 2:
                if (splash->m_emit == 1) {
                    SplashSpawn(splash, data, i);
                }
                break;
            default:
            move:
                data->zRot += 0.017453292f;
                data->scale += 3.0f;
                if (data->scale > 100.0f) {
                    data->scale = 100.0f;
                }
                prevVy = data->vel.y;
                data->vel.y += -0.27240694444444447;
                prevVy = 0.5f * (prevVy + data->vel.y);
                data->pos.y += prevVy;
                floorY = (0.2f * data->scale) + splash->m_pos.y;
                if (data->pos.y < floorY) {
                    data->pos.y = floorY;
                }
                data->pos.x += data->accel.x;
                data->pos.z += data->accel.z;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3DPARTICLEDATA));
}

#ifdef TARGET_PC
extern "C" int PortCfgInt(const char *name, int def);
static bool cutsOn() // MP5_MG_CUTS=0: everything is sent as in the original
{
    static int on = -1;
    if (on < 0) {
        on = PortCfgInt("MP5_MG_CUTS", 1) != 0;
    }
    return on != 0;
}
// The boats' trails (16 of them: one quad, one colour, only the alpha differs) are drawn together when the first one that is seen comes up:
// blending one colour over itself gives the same in any order.
static m511::CBoatTrail *s_trail[32];
static u32 s_trailCounter;
static int s_trailCamera = -1;
static void trailAdd(m511::CBoatTrail *trail, bool add)
{
    for (int i = 0; i < 32; i++) {
        if (s_trail[i] == (add ? NULL : trail)) {
            s_trail[i] = add ? trail : NULL;
            return;
        }
    }
}
static bool trailSeen(const m511::CBoatTrail *trail)
{
    return trail->m_active && !Hu3DWorldBallOut(&trail->m_pos, 260.0f);
}
static int trailIdle(const HU3DMODEL *model)
{
    const m511::CBoatTrail *trail = (const m511::CBoatTrail *)model->hookData;
    if (!cutsOn()) {
        return !trail->m_active;
    }
    if (!trail->m_active || (s_trailCounter == GlobalCounter && s_trailCamera == Hu3DCameraNo) || !trailSeen(trail)) {
        return 1;
    }
    s_trailCounter = GlobalCounter;
    s_trailCamera = Hu3DCameraNo;
    return 0;
}
static void trailsDraw(Mtx mtx)
{
    const m511::CBoatTrail *seen[32];
    ANIMDATA *anim = NULL;
    int num = 0;
    for (int i = 0; i < 32; i++) {
        if (s_trail[i] && trailSeen(s_trail[i])) {
            seen[num++] = s_trail[i];
            anim = s_trail[i]->m_anim;
        }
    }
    if (num == 0) {
        return;
    }
    GXLoadPosMtxImm(mtx, 0);
    HuSprTexLoad(anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * num);
    for (int i = 0; i < num; i++) {
        const m511::CBoatTrail *t = seen[i];
        float spd = 7.0f * t->m_speed;
        if (spd > 1.0f) {
            spd = 1.0f;
        }
        const float half = 100.0f * (1.0f + (1.5f * t->m_time)) * spd;
        const u8 a = (u8)(2.0f * (255.0f * (0.5f - t->m_time)));
        for (int k = 0; k < 4; k++) {
            const bool right = (k == 1 || k == 2);
            GXPosition3f32(t->m_pos.x + (right ? half : -half), t->m_pos.y, t->m_pos.z + (k >= 2 ? half : -half));
            GXColor4u8(s_trailColor.r, s_trailColor.g, s_trailColor.b, a);
            GXTexCoord2f32(right ? 1.0f : 0.0f, k >= 2 ? 1.0f : 0.0f);
        }
    }
}
#endif

extern "C" void fn_1_17B94(HU3DMODEL *model, Mtx *mtx)
{
#ifdef TARGET_PC
    if (cutsOn()) {
        trailsDraw(*mtx);
        return;
    }
#endif
    m511::CBoatTrail *trail = (m511::CBoatTrail *)model->hookData;
    fn_1_17EC8(trail, *mtx);
}

m511::CBoatTrail::CBoatTrail()
    : m_active(0)
    , m_time(0.0f)
    , m_speed(0.0f)
{
    int mdl = Hu3DHookFuncCreate(fn_1_17B94);
#ifdef TARGET_PC
    trailAdd(this, true);
#endif
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_17B94); // draws only
    Hu3DHookIdleSet((const void *)fn_1_17B94, trailIdle);
#endif
    HU3DMODEL *hm = &Hu3DData[(s16)mdl];
    hm->hookData = this;
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelCameraSet(mdl, 0xF);
    m_model = mdl;
    CEffect *effect = CEffect::GetSingletonPtr();
    m_anim = effect->GetAnim(2);
}

m511::CBoatTrail::~CBoatTrail()
{
#ifdef TARGET_PC
    trailAdd(this, false);
#endif
    Hu3DModelKill(m_model);
}

extern "C" void fn_1_17D1C(m511::CBoatTrail *trail, HuVecF *pos, HuVecF *rot, float speed)
{
    float ang = (float)((3.141592653589793 * (double)(180.0f + rot->y)) / 180.0);
    float sinA = (float)sin((double)ang);
    float cosA = (float)cos((double)ang);
    double x;
    double y;
    double z;
    z = pos->z + (100.0f * cosA);
    y = pos->y;
    x = pos->x + (100.0f * sinA);
    trail->m_pos.x = x;
    trail->m_pos.y = y;
    trail->m_pos.z = z;
    trail->m_speed = speed;
    trail->m_active = 1;
}

extern "C" void fn_1_17E6C(m511::CBoatTrail *trail)
{
    if (trail->m_active) {
        trail->m_time += 0.016666666666666666;
        if (!(trail->m_time < 0.5f)) {
            trail->m_time = 0.0f;
            trail->m_active = 0;
        }
    }
}

extern "C" void fn_1_17EC8(m511::CBoatTrail *trail, Mtx mtx)
{
    Mtx transMtx;
    Mtx scaleMtx;
    float spd;
    float scale;
    float alpha;
    if (trail->m_active) {
        PSMTXTrans(transMtx, trail->m_pos.x, trail->m_pos.y, trail->m_pos.z);
        spd = 7.0f * trail->m_speed;
        if (spd > 1.0f) {
            spd = 1.0f;
        }
        scale = (1.0f + (1.5f * trail->m_time)) * spd;
        PSMTXScale(scaleMtx, scale, 1.0f, scale);
        PSMTXConcat(mtx, transMtx, mtx);
        PSMTXConcat(mtx, scaleMtx, scaleMtx);
        GXLoadPosMtxImm(scaleMtx, 0);
        HuSprTexLoad(trail->m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetZCompLoc(GX_TRUE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetNumChans(0);
        GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
        alpha = 2.0f * (255.0f * (0.5f - trail->m_time));
        GXColor color = s_trailColor;
        color.a = (u8)alpha;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-100.0f, 0.0f, -100.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(100.0f, 0.0f, -100.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(100.0f, 0.0f, 100.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-100.0f, 0.0f, 100.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

extern "C" void fn_1_183C0(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    fn_1_1886C(GetKSplash(particle), mtx);
}

m511::CKibakoSplash::CKibakoSplash()
    : m_done(0)
    , m_active(0)
{
    CEffect *effect = CEffect::GetSingletonPtr();
    int mdl = Hu3DParticleCreate(effect->GetAnim(1), 0x28);
    m_particle = (HU3DPARTICLE *)Hu3DData[(s16)mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_183C0);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_183C0); // writes its own particles and hides its own model
#endif
    Hu3DParticleColSet(mdl, 0xEF, 0xEF, 0xFF);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0xF);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdl, 1);
    m_model = mdl;
    HU3DPARTICLE *particle = m_particle;
    HU3DPARTICLEDATA *data = particle->data;
    for (int i = 0; i < m_particle->maxCnt; i++, data++) {
        data->vel.x = (float)sin((double)(0.017453292f * ((360.0f * (float)i) / (float)particle->maxCnt)));
        data->vel.y = (float)(0.27240694444444447 * CRandom::frandom(20.0f, 40.0f));
        data->vel.z = (float)cos((double)(0.017453292f * ((360.0f * (float)i) / (float)particle->maxCnt)));
        data->scale = 80.0f;
        data->pos.x = 0.5f * (100.0f * data->vel.x);
        data->pos.y = 0.0f;
        data->pos.z = 0.5f * (100.0f * data->vel.z);
        data->color = s_kibakoColor;
        data->time = 0;
        data->parManId = 0;
        data->zRot = 0.017453292f * CRandom::frandom(360.0f);
    }
}

m511::CKibakoSplash::~CKibakoSplash()
{
    Hu3DModelKill(m_model);
}

extern "C" void fn_1_18804(m511::CKibakoSplash *splash, HuVecF *pos)
{
    s16 mdl = splash->m_model;
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    splash->m_active = 1;
}

extern "C" void fn_1_1886C(m511::CKibakoSplash *splash, Mtx mtx)
{
    HU3DMODEL *model;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    int i;
    int alive;
    float prevVy;
    float halfY;
    if (splash->m_active && splash->m_done != 1) {
        model = &Hu3DData[splash->m_model];
        particle = splash->m_particle;
        data = particle->data;
        alive = 0;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time != 2) {
                if (data->time == 0) {
                    data->color.a += 0x10;
                    if (data->color.a >= 0xC8) {
                        data->color.a = 0xC8;
                        data->time++;
                    }
                } else if (data->color.a != 0) {
                    data->color.a -= 4;
                } else {
                    data->time++;
                }
                alive++;
                data->scale += 1.6666666666666667;
                prevVy = data->vel.y;
                data->vel.y += -0.27240694444444447;
                halfY = 0.5f * (prevVy + data->vel.y);
                data->pos.x += 0.016666666666666666 * (100.0f * (1.5f * data->vel.x));
                data->pos.y += halfY;
                data->pos.z += 0.016666666666666666 * (100.0f * (1.5f * data->vel.z));
            }
        }
        DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3DPARTICLEDATA));
        if (alive == 0) {
            Hu3DModelAttrSet(splash->m_model, 1);
            splash->m_done = 1;
        }
    }
}

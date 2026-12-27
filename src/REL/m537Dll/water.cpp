// The original water code sees Hu3DHookFuncCreate/Hu3DParticleCreate returning int (an s16 return makes
// the compiler narrow the result on assignment, which the original does not do; same trick as m511Dll.h).
#define Hu3DHookFuncCreate Hu3DHookFuncCreate_s16
#define Hu3DParticleCreate Hu3DParticleCreate_s16
#include "REL/m537Dll.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include "game/audio.h"
#include "game/data.h"
#ifdef TARGET_PC
#include "port/pass_reuse.h"
#endif
#undef Hu3DHookFuncCreate
#undef Hu3DParticleCreate
extern "C" {
int Hu3DHookFuncCreate(HU3DMODELHOOK hookFunc);
int Hu3DParticleCreate(ANIMDATA *anim, s16 maxCnt);
}

extern "C" {
double cos(double x);
double sin(double x);
}

// VARS OK (structdiff 2026-12-19): every function of this unit pairs with the original (39/39) and has no logic
// difference; the remaining differences are relocation symbol names (vtable, s_objectList, singleton labels) and these
// register/typing details:
// - CWaterSplash ctor (0x13294) and CWaterSpray ctor (0x12C80) / splash (0x14764): the original keeps the model id
//   as an int fed by `*this` / Hu3DData[(s16)mdl] without an extra extsh; we emit extsh in place (same value).
// - CWaterRing ctor (0x16A3C): the original copies m_pos with lwz/stw (struct copy), we use lfs/stfs; same value.

// The three waterfalls: where the mist is spawned and its rotation.
static const HuVecF lbl_1_rodata_670[3] = {
    { -1600.0f, 0.0f, 650.0f },
    { 0.0f, 0.0f, -1600.0f },
    { 1400.0f, 0.0f, 0.0f },
};
static const HuVecF lbl_1_rodata_694[3] = {
    { 0.0f, 120.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 90.0f, 0.0f },
};
static const char *lbl_1_data_6C4[3] = { "taki_a", "taki_b", "taki_c" };
static const f32 lbl_1_rodata_718[2][3] = { { 0.2f, 0.0f, 0.0f }, { 0.0f, 0.2f, 0.0f } };
static const f32 lbl_1_rodata_730[2][3] = { { 0.1f, 0.0f, 0.0f }, { 0.0f, 0.1f, 0.0f } };
static const GXColor lbl_1_rodata_754 = { 0xFF, 0xFF, 0xFF, 0x00 };

MG_SPEC m537::CWater *CSingleton<m537::CWater>::ms_pointer MG_SPEC_INIT;

static s32 lbl_1_bss_A98;
static s8 lbl_1_bss_A9C;

// Cell of the 32x32 grid that contains the world position x/z (clamped to the inside).
static inline int clampCell(int c)
{
    if (c < 1) {
        return 1;
    }
    if (c > 0x1E) {
        return 0x1E;
    }
    return c;
}
#define gridCell(v) clampCell((int)(16.0f + (float)(int)((v) / 200.0f)))

// 0x125AC
m537::CWaterMist::CWaterMist(const HuVecF &pos, const HuVecF &rot)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x5F0018, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    int mdl = Hu3DParticleCreate(m_anim, 0x20);
    Hu3DParticleHookSet(mdl, particleHook);
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
    m_model = mdl;
}

m537::CWaterMist::~CWaterMist()
{
    HuSprAnimKill(m_anim);
    Hu3DModelKill(m_model);
}

void m537::CWaterMist::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m537::CWaterMist::particleHook(HU3DMODEL *model, HU3DPARTICLE *part, Mtx mtx)
{
    HU3DPARTICLEDATA *d;
    int i;
    if (part->count == 0) {
        d = part->data;
        for (i = 0; i < part->maxCnt; i++, d++) {
            d->vel.x = sin(0.017453292f * ((360.0f * (float)i) / (float)part->maxCnt));
            d->vel.y = d->accel.y = 0.27240694f * CRandom::frandom(10.0f, 40.0f);
            d->vel.z = cos(0.017453292f * ((360.0f * (float)i) / (float)part->maxCnt));
            d->scale = 200.0f;
            d->pos.x = 100.0f * CRandom::frandom(-3.2f, 3.2f);
            d->pos.y = 0.0f;
            d->pos.z = 100.0f * CRandom::frandom(-0.32f, 0.32f);
            d->color.a = 0;
            d->time = 0;
            d->parManId = (CRandom::irandom() & 0xF) + 0xF;
            d->zRot = 0.017453292f * CRandom::frandom(360.0f);
        }
    }
    d = part->data;
    for (i = 0; i < part->maxCnt; i++, d++) {
        if (d->time == 0) {
            d->color.a += d->parManId;
            if (d->color.a >= 0xDC) {
                d->color.a = 0xDC;
                d->time += 1;
            }
        } else if (d->color.a > 0x20) {
            d->color.a -= (u8)(0.5f * (float)d->parManId);
        } else {
            d->pos.x = 100.0f * CRandom::frandom(-3.2f, 3.2f);
            d->pos.y = 0.0f;
            d->pos.z = 100.0f * CRandom::frandom(-0.32f, 0.32f);
            d->vel.y = d->accel.y;
            d->scale = 200.0f;
            d->color.a = 0;
            d->parManId = (CRandom::irandom() & 0xF) + 0xF;
            d->time = 0;
        }
        d->scale += 3.3333333333333335;
        float oldVelY = d->vel.y;
        d->vel.y += -0.27240694f;
        float dy = 0.5f * (oldVelY + d->vel.y);
        d->pos.x = d->pos.x + 0.016666666666666666 * (100.0f * (2.0f * d->vel.x));
        d->pos.y += dy;
        d->pos.z = d->pos.z + 0.016666666666666666 * (100.0f * (2.0f * d->vel.z));
    }
}

void m537::CWaterSpray::particleHook(HU3DMODEL *model, HU3DPARTICLE *part, Mtx mtx)
{
    CWaterSpray *obj = (CWaterSpray *)part->work;
    obj->updateParticles(mtx);
}

// 0x12C80
m537::CWaterSpray::CWaterSpray(const HuVecF &pos)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x5F0017, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    int mdl = Hu3DParticleCreate(m_anim, 0x20);
    m_part = (HU3DPARTICLE *)Hu3DData[(s16)mdl].hookData;
    m_part->work = this;
    Hu3DParticleHookSet(mdl, particleHook);
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_model = mdl;
}

m537::CWaterSpray::~CWaterSpray()
{
    HuSprAnimKill(m_anim);
    Hu3DModelKill(m_model);
}

void m537::CWaterSpray::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m537::CWaterSpray::updateParticles(Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[m_model];
    HU3DPARTICLE *p = m_part;
    HU3DPARTICLEDATA *d;
    int i;
    int alive;
    if (p->count == 0) {
        d = p->data;
        for (i = 0; i < p->maxCnt; i++, d++) {
            d->vel.x = sin(0.017453292f * ((360.0f * (float)i) / (float)p->maxCnt));
            d->vel.y = 0.27240694f * CRandom::frandom(20.0f, 80.0f);
            d->vel.z = cos(0.017453292f * ((360.0f * (float)i) / (float)p->maxCnt));
            d->scale = 200.0f;
            d->pos.x = 0.5f * (100.0f * d->vel.x);
            d->pos.y = 0.0f;
            d->pos.z = 0.5f * (100.0f * d->vel.z);
            d->color.a = 0;
            d->time = 0;
            d->parManId = 0;
            d->zRot = 0.017453292f * CRandom::frandom(360.0f);
        }
    }
    d = p->data;
    alive = 0;
    for (i = 0; i < p->maxCnt; i++, d++) {
        if (d->time != 2) {
            if (d->time == 0) {
                d->color.a += 0x10;
                if (d->color.a >= 0xC8) {
                    d->color.a = 0xC8;
                    d->time += 1;
                }
            } else if (d->color.a != 0) {
                d->color.a -= 4;
            } else {
                d->time += 1;
            }
            alive++;
            d->scale += 1.6666666666666667;
            float oldVelY = d->vel.y;
            d->vel.y += -0.27240694f;
            float dy = 0.5f * (oldVelY + d->vel.y);
            d->pos.x = d->pos.x + 0.016666666666666666 * (100.0f * (2.0f * d->vel.x));
            d->pos.y += dy;
            d->pos.z = d->pos.z + 0.016666666666666666 * (100.0f * (2.0f * d->vel.z));
        }
    }
    if (alive == 0) {
        delete (CGameObject *)this;
    }
}

// 0x13294
m537::CWaterSplash::CWaterSplash(const HuVecF &pos)
    : CModel((unsigned int)0x5F0013)
{
    HU3DMODELID mdl = *this;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelLightInfoSet(mdl, 0);
    Hu3DModelPosSet(mdl, pos.x, 0.0f, pos.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    HuAudFXPlay(0x7DB);
}

m537::CWaterSplash::~CWaterSplash()
{
}

// 0x13434
void m537::CWaterSplash::on_update()
{
    HU3DMODELID mdl = *this;
    if (Hu3DMotionEndCheck(mdl)) {
        delete (CGameObject *)this;
    }
}

void m537::CWaterSplash::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m537::CWater::drawHook(HU3DMODEL *model, Mtx *mtx)
{
    CWater &w = *CSingleton<CWater>::GetSingletonPtrRaw();
    w.draw(*mtx);
}

// 0x13524
m537::CWater::CWater(s16 lightId)
{
    m_lightId = (s16)(int)lightId;
    m_time = 0.0f;
    m_sound = HuAudFXPlay(0x7D8);
    int hook = Hu3DHookFuncCreate(drawHook);
    Hu3DModelLayerSet(hook, 3);
    Hu3DModelCameraSet(hook, HU3D_CAM0);
    m_anim[0] = HuSprAnimRead(HuDataSelHeapReadNum(0x5F0016, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[0]);
    m_anim[1] = HuSprAnimRead(HuDataSelHeapReadNum(0x5F0015, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[1]);
    m_anim[2] = HuSprAnimRead(HuDataSelHeapReadNum(0x5F0014, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[2]);
    m_fallModel = Hu3DModelCreate(HuDataSelHeapReadNum(0x5F0012, 0x10000000, HEAP_MODEL));
    m_scroll.x = 0.0f;
    m_scroll.y = 0.0f;
    m_scroll.z = 0.0f;
    bindFalls();
    for (int i = 0; i < 3; i++) {
        new CWaterMist(lbl_1_rodata_670[i], lbl_1_rodata_694[i]);
    }
    initGrid();
    initTexObjs();
}

// 0x1393C
m537::CWater::~CWater()
{
    HuSprAnimKill(m_anim[0]);
    HuSprAnimKill(m_anim[1]);
    HuSprAnimKill(m_anim[2]);
    Hu3DModelKill(m_fallModel);
    HuAudFXStop(m_sound);
}

// 0x13A44
void m537::CWater::bindFalls()
{
    for (int i = 0; i < 3; i++) {
        m_fall[i] = Hu3DModelObjPtrGet(m_fallModel, lbl_1_data_6C4[i]);
    }
    Hu3DModelAttrSet(m_fallModel, 1);
}

void m537::CWater::initGrid()
{
    int j;
    int i;
    for (i = 0; i < GRID; i++) {
        for (j = 0; j < GRID; j++) {
            HuVecF *pos = &m_pos[i][j];
            HuVecF *uv = &m_uv[i][j];
            u8 *col = m_col[i][j];
            pos->x = 200.0f * (float)j - 3200.0f;
            pos->y = 0.0f;
            pos->z = 200.0f * (float)i - 3200.0f;
            uv->x = 0.03125f * (float)j;
            uv->z = 0.03125f * (float)i;
            col[0] = col[1] = col[2] = col[3] = 0;
            ((float *)&m_vel[i][j])[0] = 0.0f;
            ((float *)&m_vel[i][j])[1] = 0.0f;
            ((float *)&m_vel[i][j])[2] = 0.0f;
        }
    }
}

// 0x13CFC: one step of the water simulation
void m537::CWater::simulate()
{
    int i;
    int j;
    HuVecF scaled[GRID][GRID];
    HuVecF acc;
    HuVecF d;
    HuVecF t;
    HuVecF step;
    HuVecF *src = &m_pos[0][0];
    for (i = 0; i < GRID; i++) {
        for (j = 0; j < GRID; j++) {
            scaled[i][j].x = src->x;
            scaled[i][j].y = src->y;
            scaled[i][j].z = src->z;
            PSVECScale(&scaled[i][j], &scaled[i][j], 0.005f);
            src++;
        }
    }
    for (i = 1; i < 0x1F; i++) {
        for (j = 1; j < 0x1F; j++) {
            acc.x = 0.0f;
            acc.y = 0.0f;
            acc.z = 0.0f;
            PSVECSubtract(&scaled[i][j], &scaled[i][j + 1], &d);
            float len = PSVECMag(&d);
            PSVECNormalize(&d, &d);
            PSVECScale(&d, &t, 1.0f - len);
            PSVECAdd(&acc, &t, &acc);
            PSVECSubtract(&scaled[i][j], &scaled[i][j - 1], &d);
            len = PSVECMag(&d);
            PSVECNormalize(&d, &d);
            PSVECScale(&d, &t, 1.0f - len);
            PSVECAdd(&acc, &t, &acc);
            PSVECSubtract(&scaled[i][j], &scaled[i + 1][j], &d);
            len = PSVECMag(&d);
            PSVECNormalize(&d, &d);
            PSVECScale(&d, &t, 1.0f - len);
            PSVECAdd(&acc, &t, &acc);
            PSVECSubtract(&scaled[i][j], &scaled[i - 1][j], &d);
            len = PSVECMag(&d);
            PSVECNormalize(&d, &d);
            PSVECScale(&d, &t, 1.0f - len);
            PSVECAdd(&acc, &t, &acc);
            PSVECScale(&acc, &acc, 5.0f);
            PSVECAdd(&m_vel[i][j], &acc, &m_vel[i][j]);
        }
    }
    for (i = 1; i < 0x1F; i++) {
        for (j = 1; j < 0x1F; j++) {
            PSVECScale(&m_vel[i][j], &step, 5.0f);
            PSVECAdd(&m_pos[i][j], &step, &m_pos[i][j]);
            if (m_pos[i][j].y > 30.000002f) {
                m_pos[i][j].y = 30.000002f;
                m_vel[i][j].y = 0.0f;
            }
            if (m_pos[i][j].y < -150.0f) {
                m_pos[i][j].y = -150.0f;
                m_vel[i][j].y = 0.0f;
            }
            float height = (150.0f + m_pos[i][j].y) / 180.0f;
            u8 shade = (u8)(160.0f * height);
            u8 alpha = 0x82;
            float dist = PSVECMag(&m_pos[i][j]);
            if (dist > 2400.0f) {
                shade = 0;
            } else if (dist >= 2000.0f) {
                shade = (u8)((float)shade * ((2400.0f - dist) / 400.0f));
            }
            if (dist > 3000.0f) {
                alpha = 0;
            } else if (dist >= 2000.0f) {
                alpha = (u8)((float)alpha * ((3000.0f - dist) / 1000.0f));
            }
            m_col[i][j][2] = shade;
            m_col[i][j][1] = shade;
            m_col[i][j][0] = shade;
            m_col[i][j][3] = alpha;
        }
    }
}

// 0x14414
void m537::CWater::addImpulse(HuVecF *pos, float amount)
{
    int rx = (int)(16.0f + (float)(int)(pos->x / 200.0f));
    int rz = (int)(16.0f + (float)(int)(pos->z / 200.0f));
    int cx = clampCell(rx);
    int cz = clampCell(rz);
    for (int dz = -1; dz <= 1; dz++) {
        for (int dx = -1; dx <= 1; dx++) {
            m_vel[cz + dz][cx + dx].y += amount;
        }
    }
}

// 0x145A0
float m537::CWater::getHeight(HuVecF *pos)
{
    int rx = (int)(16.0f + (float)(int)(pos->x / 200.0f));
    int rz = (int)(16.0f + (float)(int)(pos->z / 200.0f));
    int cx = clampCell(rx);
    int cz = clampCell(rz);
    float sum = 0.0f;
    for (int dz = -1; dz <= 1; dz++) {
        for (int dx = -1; dx <= 1; dx++) {
            sum += m_pos[cz + dz][cx + dx].y;
        }
    }
    return 15.000001f + sum / 9.0f;
}

void m537::CWater::splash(HuVecF *pos, float amount)
{
    addImpulse(pos, amount);
    new CWaterSpray(*pos);
    new CWaterSplash(*pos);
    new CWaterRing(*pos);
}

void m537::CWater::updateNormalMap()
{
    int unused = 0;
    int j;
    int i;
    for (i = 0; i < GRID; i++) {
        for (j = 0; j < GRID; j++) {
            int tx = (j << 5) / 32;
            int tz = (i << 5) / 32;
            HuVecF v;
            v.x = 200.0f * (float)tx - 3200.0f;
            v.z = 200.0f * (float)tz - 3200.0f;
            float dx = m_pos[tz][tx].x - v.x;
            float dz = m_pos[tz][tx].z - v.z;
            u8 nx = (u8)((s32)(127.0f * (dx / 84.0f)) + 0x80);
            u8 nz = (u8)((s32)(127.0f * (dz / 84.0f)) + 0x80);
            int idx = (((i >> 2) << 7) | (((i & 3) * 4) | ((j & 3) | ((j >> 2) * 0x10)))) * 2;
            m_normalMap[idx] = nx;
            m_normalMap[idx + 1] = nz;
        }
    }
    DCFlushRange(m_normalMap, 0x800);
}

void m537::CWater::drawFalls(Mtx mtx)
{
    for (int i = 0; i < 3; i++) {
        HSFOBJECT *obj = m_fall[i];
        drawFall(mtx, obj);
    }
}

// 0x14E20: draws one waterfall object from its HSF data with index arrays
void m537::CWater::drawFall(Mtx mtx, HSFOBJECT *obj)
{
    HSFBUFFER *face = obj->mesh.face;
    HSFBUFFER *vertex = obj->mesh.vertex;
    HSFBUFFER *st = obj->mesh.st;
    HSFBUFFER *color = obj->mesh.color;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetArray(GX_VA_POS, vertex->data, 0xC);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetArray(GX_VA_CLR0, color->data, 4);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetArray(GX_VA_TEX0, st->data, 8);
    HSFFACE *f = (HSFFACE *)face->data;
    for (int i = 0; i < face->count; i++, f++) {
        switch (f->type & HSF_FACE_MASK) {
            case HSF_FACE_TRI:
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
                GXPosition1x16(f->index[0].vertex);
                GXPosition1x16(f->index[0].color);
                GXPosition1x16(f->index[0].st);
                GXPosition1x16(f->index[2].vertex);
                GXPosition1x16(f->index[2].color);
                GXPosition1x16(f->index[2].st);
                GXPosition1x16(f->index[1].vertex);
                GXPosition1x16(f->index[1].color);
                GXPosition1x16(f->index[1].st);
                break;
            case HSF_FACE_QUAD:
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition1x16(f->index[0].vertex);
                GXPosition1x16(f->index[0].color);
                GXPosition1x16(f->index[0].st);
                GXPosition1x16(f->index[2].vertex);
                GXPosition1x16(f->index[2].color);
                GXPosition1x16(f->index[2].st);
                GXPosition1x16(f->index[3].vertex);
                GXPosition1x16(f->index[3].color);
                GXPosition1x16(f->index[3].st);
                GXPosition1x16(f->index[1].vertex);
                GXPosition1x16(f->index[1].color);
                GXPosition1x16(f->index[1].st);
                break;
            case HSF_FACE_TRISTRIP: {
                GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)(f->strip.count + 3));
                GXPosition1x16(f->strip.index[0].vertex);
                GXPosition1x16(f->strip.index[0].color);
                GXPosition1x16(f->strip.index[0].st);
                GXPosition1x16(f->strip.index[2].vertex);
                GXPosition1x16(f->strip.index[2].color);
                GXPosition1x16(f->strip.index[2].st);
                GXPosition1x16(f->strip.index[1].vertex);
                GXPosition1x16(f->strip.index[1].color);
                GXPosition1x16(f->strip.index[1].st);
                HSFFACEINDEX *idx = f->strip.data;
                for (u32 k = 0; k < f->strip.count; k++, idx++) {
                    GXPosition1x16(idx->vertex);
                    GXPosition1x16(idx->color);
                    GXPosition1x16(idx->st);
                }
                break;
            }
        }
    }
}

#ifdef TARGET_PC
static int s_copyReuse;
#endif

// 0x15300: copies the frame buffer and selects the textures
void m537::CWater::copyScreen()
{
#ifdef TARGET_PC
    if (!s_copyReuse)
#endif
    {
    GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
    GXSetTexCopyDst(0x280, 0x1E0, GX_TF_RGB565, 0);
    GXCopyTex(m_screenBuf, 0);
    }
    GXLoadTexObj(&m_texScreen, GX_TEXMAP0);
    GXLoadTexObj(&m_texNormal, GX_TEXMAP1);
    HuSprTexLoad(m_anim[0], 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(m_anim[1], 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(m_anim[2], 0, 4, GX_REPEAT, GX_REPEAT, GX_LINEAR);
}

// 0x153D4
void m537::CWater::initTexObjs()
{
    GXInitTexObj(&m_texScreen, m_screenBuf, 0x280, 0x1E0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&m_texScreen, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    GXInitTexObj(&m_texNormal, m_normalMap, 0x20, 0x20, GX_TF_IA8, GX_REPEAT, GX_REPEAT, 0);
    GXInitTexObjLOD(&m_texNormal, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
}

void m537::CWater::setupProjTexGen(Mtx mtx)
{
    Mtx cat;
    Mtx proj;
    HU3DCAMERA *cam = Hu3DCamera;
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
#ifdef TARGET_PC
    static PortPassKeep keep;
    static Mtx kept;
    PSMTXCopy(mtx, cat);
    s_copyReuse = PortCopyReuse(&keep, cat, kept);   /* every second picture: the copy of the last one, where it was seen then */
    PSMTXConcat(proj, cat, cat);
#else
    PSMTXConcat(proj, mtx, cat);
#endif
    GXLoadTexMtxImm(cat, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, 0, 0x7D);
}

void m537::CWater::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m537::CWater::on_update()
{
    m_time += 0.016666666666666666;
    m_scroll.y = 0.5f * -m_time;
    simulate();
    updateNormalMap();
    if (lbl_1_bss_A9C == 0) {
        lbl_1_bss_A98 = 0;
        lbl_1_bss_A9C = 1;
    }
    if (lbl_1_bss_A98 % 240 == 0) {
        for (int k = 0; k < 3; k++) {
            addImpulse((HuVecF *)&lbl_1_rodata_670[k], -0.5f);
        }
    }
    lbl_1_bss_A98 += 1;
}

// 0x15A48
void m537::CWater::draw(Mtx mtx)
{
    Mtx proj;
    Mtx cat;
    Mtx trans;
    Mtx scale;
    GXLoadPosMtxImm(mtx, 0);
    setupProjTexGen(mtx);
    copyScreen();
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(1);
    GXSetAlphaUpdate(1);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(3);
    PSMTXTrans(trans, m_scroll.x, 2.0f * m_scroll.y, m_scroll.z);
    PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(scale, trans, cat);
    GXLoadTexMtxImm(cat, GX_TEXMTX2, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, 0, 0x7D);
    GXSetNumTevStages(3);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP4, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetNumIndStages(1);
    PSMTXTrans(trans, m_scroll.x, m_scroll.y, m_scroll.z);
    PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(scale, trans, cat);
    GXLoadTexMtxImm(cat, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, 0, 0x7D);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, 1, 0, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, (f32 (*)[3])lbl_1_rodata_730, 0);
    drawFalls(mtx);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_RASA, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetNumTexGens(3);
    float angX = 0.017453292f * (10.0f * m_time);
    float angZ = 0.017453292f * (20.0f * m_time);
    float offX = 0.5 * sin(angX);
    float offZ = 0.5 * sin(angZ);
    PSMTXTrans(trans, offX, 0.0f, offZ);
    PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(scale, trans, cat);
    GXLoadTexMtxImm(cat, GX_TEXMTX3, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_TEXMTX3, 0, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, 1, 0, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, (f32 (*)[3])lbl_1_rodata_718, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZMode(1, GX_LEQUAL, 0);
    drawSurface();
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, 0, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, 0, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, 0, 0, 0);
}

// 0x162AC: the 31x31 quads of the water surface
void m537::CWater::drawSurface()
{
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    HuVecF (*pos)[1] = (HuVecF (*)[1]) & m_pos[0][0];
    HuVecF (*uv)[1] = (HuVecF (*)[1]) & m_uv[0][0];
    u8 (*col)[1][4] = (u8 (*)[1][4]) & m_col[0][0];
    GXBegin(GX_QUADS, GX_VTXFMT0, 0xF04);
    for (int i = 0; i < 0x1F; i++) {
        int rowA = i << 5;
        int rowB = (i + 1) << 5;
        for (int j = 0; j < 0x1F; j++) {
            int j0 = j;
            int j1 = j + 1;
            HuVecF *p00 = &pos[rowA][j0];
            HuVecF *p01 = &pos[rowA][j1];
            HuVecF *p11 = &pos[rowB][j1];
            HuVecF *p10 = &pos[rowB][j0];
            u8 *c00 = col[rowA][j0];
            u8 *c01 = col[rowA][j1];
            u8 *c11 = col[rowB][j1];
            u8 *c10 = col[rowB][j0];
            HuVecF *t00 = &uv[rowA][j0];
            HuVecF *t01 = &uv[rowA][j1];
            HuVecF *t11 = &uv[rowB][j1];
            HuVecF *t10 = &uv[rowB][j0];
            GXPosition3f32(p00->x, p00->y, p00->z);
            GXColor4u8(c00[0], c00[1], c00[2], c00[3]);
            GXTexCoord2f32(t00->x, t00->z);
            GXTexCoord2f32(8.0f * t00->x, 8.0f * t00->z);
            GXPosition3f32(p01->x, p01->y, p01->z);
            GXColor4u8(c01[0], c01[1], c01[2], c01[3]);
            GXTexCoord2f32(t01->x, t01->z);
            GXTexCoord2f32(8.0f * t01->x, 8.0f * t01->z);
            GXPosition3f32(p11->x, p11->y, p11->z);
            GXColor4u8(c11[0], c11[1], c11[2], c11[3]);
            GXTexCoord2f32(t11->x, t11->z);
            GXTexCoord2f32(8.0f * t11->x, 8.0f * t11->z);
            GXPosition3f32(p10->x, p10->y, p10->z);
            GXColor4u8(c10[0], c10[1], c10[2], c10[3]);
            GXTexCoord2f32(t10->x, t10->z);
            GXTexCoord2f32(8.0f * t10->x, 8.0f * t10->z);
        }
    }
}

// 0x169F8
void m537::CWaterRing::drawHook(HU3DMODEL *model, Mtx *mtx)
{
    CWaterRing *ring = (CWaterRing *)model->hookData;
    ring->draw(*mtx);
}

// 0x16A3C
m537::CWaterRing::CWaterRing(const HuVecF &pos)
{
    m_pos = pos;
    m_time = 0.0f;
    int hook = Hu3DHookFuncCreate(drawHook);
    HU3DMODEL *hm = &Hu3DData[(s16)hook];
    hm->hookData = this;
    Hu3DModelLayerSet(hook, 4);
    Hu3DModelCameraSet(hook, HU3D_CAM0);
    m_model = hook;
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x5F001D, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
}

m537::CWaterRing::~CWaterRing()
{
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim);
}

void m537::CWaterRing::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m537::CWaterRing::on_update()
{
    m_time = m_time + 0.016666666666666666;
    if (m_time > 1.0f) {
        m_time = 0.0f;
    }
    CWater *water = CSingleton<CWater>::GetSingletonPtr();
    m_pos.y = water->getHeight(&m_pos);
}

// 0x16E5C
void m537::CWaterRing::draw(Mtx mtx)
{
    Mtx trans;
    Mtx scale;
    PSMTXTrans(trans, m_pos.x, m_pos.y, m_pos.z);
    float s = 1.5f * m_time;
    PSMTXScale(scale, s, 1.0f, s);
    PSMTXConcat(mtx, trans, mtx);
    PSMTXConcat(mtx, scale, scale);
    GXLoadPosMtxImm(scale, 0);
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(1, GX_LEQUAL, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaUpdate(0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR_NULL, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
    float alpha = 255.0f * (1.0f - m_time);
    GXColor color = lbl_1_rodata_754;
    color.a = (u8)alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVREG1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVREG1);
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

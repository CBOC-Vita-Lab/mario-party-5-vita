// structdiff review 2026-12-19: fn_1_1379C, fn_1_13F7C, fn_1_140D0, fn_1_1415C, fn_1_147F0 differ only by cross-unit relocations
// (CSingleton<CPaperImages>::ms_pointer, CPaper / CGameObject vtables). VARS OK.
#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
extern "C" {
#include "game/frand.h"
#include "game/sprite.h"
}
#include "game/audio.h"
#include "game/gamework.h"
#include "dolphin/gx.h"
#include "REL/m517Dll/paper_eff.h"

extern "C" int fn_1_1B6EC(int seNo, HuVecF *pos); // TODO(shared header): audio unit

static inline float getVecMag(HuVecF *vec)
{
    return VECMag(vec);
}

template <>
MG_SPEC m517::CPaperImages *CSingleton<m517::CPaperImages>::ms_pointer MG_SPEC_INIT;

extern "C" void fn_1_13590(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    m517::CPaperSparkle *self = (m517::CPaperSparkle *)particle->work;
    self->update(mtx);
}

m517::CPaperSparkle::CPaperSparkle(HuVecF *pos)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0012, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    HU3DMODELID mdl = Hu3DParticleCreate(m_anim, 10);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_13590);
    Hu3DParticleColSet(mdl, 255, 255, 255);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_mdl = mdl;
}

m517::CPaperSparkle::~CPaperSparkle()
{
    m_particle->work = 0;
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CPaperSparkle::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CPaperSparkle::initParticle(HU3DPARTICLEDATA *p)
{
    p->time = 0;
    p->parManId = (frand() & 0xF) + 4;
    p->pos.x = m_pos.x + (50.0f * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f)));
    p->pos.y = m_pos.y;
    p->pos.z = m_pos.z + (50.0f * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f)));
    p->scale = 100.0f * (0.2f + (0.2f * (0.000015258789f * (float)(frand() & 0xFFFF))));
    p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
    u32 rnd = frand();
    p->color.r = rnd;
    p->color.g = (rnd >> 8) & 0xFF;
    p->color.b = (rnd >> 16) & 0xFF;
    p->color.a = 0;
}

void m517::CPaperSparkle::update(Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[m_mdl];
    HU3DPARTICLE *info = m_particle;
    HU3DPARTICLEDATA *p;
    int i;
    if(info->count == 0) {
        for(i = 0, p = info->data; i < info->maxCnt; i++, p++) {
            p->time = 0;
            p->parManId = (frand() & 0xF) + 4;
            p->pos.x = m_pos.x + (50.0f * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f)));
            p->pos.y = m_pos.y;
            p->pos.z = m_pos.z + (50.0f * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f)));
            p->scale = 100.0f * (0.2f + (0.2f * (0.000015258789f * (float)(frand() & 0xFFFF))));
            p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
            u32 rnd = frand();
            p->color.r = rnd;
            p->color.g = (rnd >> 8) & 0xFF;
            p->color.b = (rnd >> 16) & 0xFF;
            p->color.a = 0;
        }
    }
    for(i = 0, p = info->data; i < info->maxCnt; i++, p++) {
        if(p->time == 0) {
            p->color.a += 0x10;
            if(p->color.a > 0xEE) {
                p->color.a = 0xFF;
                p->time++;
            }
        } else {
            p->color.a -= p->parManId;
            if(p->color.a < 0x14) {
                p->time = 0;
                p->parManId = (frand() & 0xF) + 4;
                p->pos.x = m_pos.x + (50.0f * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f)));
                p->pos.y = m_pos.y;
                p->pos.z = m_pos.z + (50.0f * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f)));
                p->scale = 100.0f * (0.2f + (0.2f * (0.000015258789f * (float)(frand() & 0xFFFF))));
                p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
                u32 rnd = frand();
                p->color.r = rnd;
                p->color.g = (rnd >> 8) & 0xFF;
                p->color.b = (rnd >> 16) & 0xFF;
                p->color.a = 0;
            }
        }
        p->zRot += 0.017453292f;
    }
}

void m517::CPaperSparkle::setPos(HuVecF *pos)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
}

void m517::CPaperSparkle::setVel(HuVecF *vel)
{
    m_vel.x = vel->x;
    m_vel.y = vel->y;
    m_vel.z = vel->z;
}

static const s32 lbl_1_rodata_4C8[13] = {
    0x4B0014, 0x4B0016, 0x4B0018, 0x4B001A, 0x4B001C, 0x4B001E, 0x4B0020,
    0x4B0022, 0x4B0024, 0x4B0026, 0x4B0028, 0x4B002A, 0x4B002C
};
static const s32 lbl_1_rodata_4FC[13] = {
    0x4B0015, 0x4B0017, 0x4B0019, 0x4B001B, 0x4B001D, 0x4B001F, 0x4B0021,
    0x4B0023, 0x4B0025, 0x4B0027, 0x4B0029, 0x4B002B, 0x4B002D
};

m517::CPaperImages::CPaperImages()
{
    for(int i = 0; i < 4; i++) {
        int charNo = GwPlayerConf[i].charNo;
        if(GwPlayerConf[i].grp == 0) {
            m_front[i] = 0;
            m_back[i] = 0;
        } else {
            m_front[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_4C8[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
            HuSprAnimLock(m_front[i]);
            m_back[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_4FC[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
            HuSprAnimLock(m_back[i]);
        }
    }
}

m517::CPaperImages::~CPaperImages()
{
    for(int i = 0; i < 4; i++) {
        if(m_front[i] != 0 && m_back[i] != 0) {
            HuSprAnimKill(m_front[i]);
            HuSprAnimKill(m_back[i]);
        }
    }
}

ANIMDATA *m517::CPaperImages::getFront(int no)
{
    return m_front[no];
}

ANIMDATA *m517::CPaperImages::getBack(int no)
{
    return m_back[no];
}

static const GXColor lbl_1_rodata_560 = { 0xFF, 0xFF, 0xFF, 0x99 };

extern "C" void fn_1_14268(HU3DMODEL *model, Mtx *mtx)
{
    m517::CPaper *self = (m517::CPaper *)model->hookData;
    self->draw(mtx);
}

m517::CPaper::CPaper(HuVecF *pos, HuVecF *target, HuVecF *rot, int no)
    : m_time(0.0f), m_unk5C(0), m_state(0), m_sparkle(0)
{
    HU3DMODELID mdl = Hu3DHookFuncCreate(fn_1_14268);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DData[mdl].hookData = this;
    m_mdl = mdl;
    CPaperImages *images = CPaperImages::GetSingletonPtr();
    m_front = images->getFront(no);
    m_back = images->getBack(no);
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_target.x = target->x;
    m_target.y = target->y;
    m_target.z = target->z;
    m_rot.x = rot->x;
    m_rot.y = rot->y;
    m_rot.z = rot->z;
    ANIMBMP *bmp = m_front->bmp;
    m_width = 2.0f * ((float)bmp->sizeX * 0.00390625f);
    m_height = 2.0f * ((float)bmp->sizeY * 0.00390625f);
    m_zero.x = 0.0f;
    m_zero.y = 0.0f;
    m_zero.z = 0.0f;
    initGrid();
    m_sparkle = new CPaperSparkle(&m_pos);
    m_pos.y += 30.000002f;
    HuVecF sePos;
    sePos.x = m_pos.x;
    sePos.y = m_pos.y;
    sePos.z = m_pos.z;
    m_se = fn_1_1B6EC(0x6F3, &sePos);
}

m517::CPaper::~CPaper()
{
    m_sparkle = 0;
    HuAudFXStop(m_se);
    Hu3DModelKill(m_mdl);
}

void m517::CPaper::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CPaper::on_update()
{
    HuVecF diff;
    float dist;
    switch(m_state) {
        case 0:
            m_time += 1.0 / 60.0;
            m_pos.y += (-m_pos.y) / 60.0f;
            if(m_time < 1.0f) {
                break;
            }
            m_time = 0.0f;
            m_state++;
        case 1: {
            float speed = 120.0f;
            m_pos.x += (m_target.x - m_pos.x) / speed;
            m_pos.y += (m_target.y - m_pos.y) / speed;
            m_pos.z += (m_target.z - m_pos.z) / speed;
            VECSubtract(&m_pos, &m_target, &diff);
            dist = getVecMag(&diff);
            m_time += 1.0 / 60.0;
            if(dist > 200.0f) {
                break;
            }
            m_state++;
        }
        case 2:
            m_unk5C = 1;
            m_state++;
    }
    wave(m_state);
    // setPos() is inlined by the original compiler (and emitted standalone as well)
    CPaperSparkle *self = m_sparkle.get();
    self->m_pos.x = m_pos.x;
    self->m_pos.y = m_pos.y;
    self->m_pos.z = m_pos.z;
}

void m517::CPaper::draw(Mtx *camMtx)
{
    HuVecF pos = m_pos;
    Mtx posMtx;
    Mtx rotMtx;
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * m_rot.y);
    PSMTXTrans(posMtx, pos.x, pos.y, pos.z);
    PSMTXConcat(posMtx, rotMtx, posMtx);
    PSMTXConcat(*camMtx, posMtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    HuSprTexLoad(m_front, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(m_back, 0, 1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXColor color = lbl_1_rodata_560;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, (GXLightID)0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCullMode(GX_CULL_BACK);
    drawGrid(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_FRONT);
    drawGrid(1);
}

void m517::CPaper::initGrid()
{
    HuVecF *p = &m_grid[0][0];
    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++, p++) {
            p->x = m_width * (100.0f * ((0.125f * (float)j) - 0.5f));
            p->y = 0.0f;
            p->z = m_height * (100.0f * ((0.125f * (float)i) - 0.5f));
        }
    }
}

void m517::CPaper::wave(int state)
{
    if(state == 1) {
        HuVecF *p = &m_grid[0][0];
        float phase = 2.0f * m_time;
        float k = 1.0f;
        k = 1.0f - (m_pos.y / m_target.y);
        phase = phase * (5.0f * k);
        for(int i = 0; i < 9; i++) {
            for(int j = 0; j < 9; j++, p++) {
                float angle = phase + ((3.141592653589793 * (i * 20)) / 180.0);
                p->y = k * (50.0 * sin(angle));
            }
        }
    }
}

void m517::CPaper::drawGrid(u8 back)
{
    HuVecF *base = &m_grid[0][0];
    GXBegin(GX_QUADS, GX_VTXFMT0, 0x100);
    for(int i = 0; i < 8; i++) {
        int row0 = i * 9;
        int row1 = (i + 1) * 9;
        float v0;
        float v1;
        if(back == 0) {
            v0 = 0.125f * (float)i;
            v1 = 0.125f * (float)(i + 1);
        } else {
            v0 = 1.0f - (0.125f * (float)i);
            v1 = 1.0f - (0.125f * (float)(i + 1));
        }
        for(int j = 0; j < 8; j++) {
            int j1 = j + 1;
            float u0 = 0.125f * (float)j;
            float u1 = 0.125f * (float)(j + 1);
            HuVecF *a = &base[row0 + j];
            HuVecF *b = &base[row0 + j1];
            HuVecF *c = &base[row1 + j1];
            HuVecF *d = &base[row1 + j];
            GXPosition3f32(a->x, a->y, a->z);
            GXTexCoord2f32(u0, v0);
            GXPosition3f32(b->x, b->y, b->z);
            GXTexCoord2f32(u1, v0);
            GXPosition3f32(c->x, c->y, c->z);
            GXTexCoord2f32(u1, v1);
            GXPosition3f32(d->x, d->y, d->z);
            GXTexCoord2f32(u0, v1);
        }
    }
}

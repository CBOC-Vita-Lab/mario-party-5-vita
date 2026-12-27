#include "REL/m522Dll.h"
#include "REL/m501/m501_random.h"
#include <math.h>
#include <stdio.h>
#include "game/audio.h"
#include "game/gamework.h"
#include "game/mg/actman.h"

MG_SPEC m522::CStage *CSingleton<m522::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m522::CBubbleMan *CSingleton<m522::CBubbleMan>::ms_pointer MG_SPEC_INIT;

// TODO(shared header): libc decl missing
extern "C" void abort(void);
// TODO(shared header): include/dolphin/gx (GXSetVtxAttrFmtv is not declared)
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt fmt, const GXVtxAttrFmtList *list);

// Out-of-line vector helpers of the original (weak MSL template instantiations, emitted in this order).
// at()/erase() are used only through these wrappers.
typedef std::vector<HuVecF> HuVecFList;
typedef std::vector<unsigned int> HandleList;
// (weak MSL template members in the original; templates here so they are instantiated at the end of the TU)
template <class V, class E> E *vecAt(V *list, u32 index)
{
    if (index >= list->m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    E **pd = &list->m_data;
    return *pd + index;
}

template <class E> inline void destroyAt(E *p)
{
    E *q = p;
}

// non-POD variant: also computes the pointer to the destroyed last element
template <class V, class E> E *vecEraseNP(V *list, E *pos)
{
    E *end;
    E *last;
    E **pd = &list->m_data;
    E **pd2;
    u32 n;
    E *e0 = *pd + list->m_size;
    end = e0;
    n = (end - pos) - 1;
    if (n != 0) {
        E *dst = pos;
        E *src = pos + 1;
        while (src < end) {
            *dst = *src;
            src++;
            dst++;
        }
    }
    pd2 = &list->m_data;
    last = *pd2 + --list->m_size;
    destroyAt(last);
    return pos;
}

template <class V, class E> E *vecErase(V *list, E *pos)
{
    E *end;
    E **pd = &list->m_data;
    u32 n;
    E *e0 = *pd + list->m_size;
    end = e0;
    n = (end - pos) - 1;
    if (n != 0) {
        E *dst = pos;
        E *src = pos + 1;
        while (src < end) {
            *dst = *src;
            src++;
            dst++;
        }
    }
    list->m_size--;
    return pos;
}
template <> void std::__vector_imp<HuVecF, std::allocator<HuVecF>, 0>::insert(HuVecF *pos, unsigned long n, const HuVecF &val);
static inline HuVecF *refOf(HuVecF *p) { return p; }
static inline HuVecF *endOf(HuVecFList *l)
{
    HuVecF **pd = &l->m_data;
    return *pd + l->m_size;
}
static inline HuVecF *addrOf(HuVecF &r) { return &r; }
static inline HuVecF &atRef(HuVecFList *l, u32 i) { return *vecAt<HuVecFList, HuVecF>(l, i); }
static inline unsigned long *beginOf(HandleList *l)
{
    unsigned long **pd = &l->m_data;
    return *pd;
}static inline void normalizeVec(HuVecF *v)
{
    HuVecF *p = v;
    PSVECNormalize(p, p);
}
static inline void setVec(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

m522::CBubbleMan::CBubbleMan()
    : m_count(0)
{
    HuVecF pos;
    HuVecF **pd;
    HuVecF *end;
    double angle = 2.0943951023931953 * CRandom::randomMantissa();
    pos.y = 2500.0f;
    for (int i = 0; i < 3; i++, angle += 2.0943951023931953) {
        pos.x = (float)(200.0 * sin(angle));
        pos.z = (float)(200.0 * cos(angle));
        pd = &m_spawnPos.m_data;
        end = *pd + m_spawnPos.m_size;
        m_spawnPos.insert(end, 1, pos);
    }
}

m522::CBubbleMan::~CBubbleMan()
{
}

void m522::CBubbleMan::spawn()
{
    if (m_spawnPos.m_size != 0) {
        u32 idx = CRandom::irandom() % m_spawnPos.size();
        m522::CBubble *bubble = new m522::CBubble(atRef(&m_spawnPos, idx), m_count + 4);
        unsigned long handle = bubble->getHandle();
        unsigned long **pd = &m_handles.m_data;
        unsigned long *end = *pd + m_handles.m_size;
        m_handles.insert(end, 1, handle);
        HuVecF *epos = &atRef(&m_spawnPos, idx);
        vecEraseNP<HuVecFList, HuVecF>(&m_spawnPos, epos);
        m_count++;
    }
}

std::vector<unsigned int> &m522::CBubbleMan::getHandles()
{
    unsigned long *it, *end;
    for (it = beginOf(&m_handles), end = m_handles.end(); it != end; it++) {
        if (m522::CSunEffect::GetPtr(*it) == 0) {
            vecErase<HandleList, unsigned long>(&m_handles, it);
        }
    }
    return m_handles;
}

// ---------------------------------------------------------------------------------------------
// CBubble
// ---------------------------------------------------------------------------------------------

HuVecF *m522::CBubble::getPos(HuVecF *out)
{
    HuVecF pos;
    MgActorPosGet(m_actor, &pos);
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
    return out;
}

m522::CBubble::CBubble(const HuVecF &pos, int delay)
    : m_proc(&m522::CBubble::proc_move),
    m_light(Hu3DGLightCreate(pos.x, pos.y, pos.z, 0.0f, 0.0f, 1.0f, 0xFF, 0xA0, 0)),
    m_model(new CModel(0x50000C))
{
    m_dead = 0;
    m_hit = 1;
    m_scale = 1.0f;
    m_alpha = 0;
    m_wait = 0;
    m_count = 0;
    setLayer(6);
    Hu3DGLightStaticSet((s16)m_light, 1);
    Hu3DGLightPointSet((s16)m_light, 20.0f, 0.99f, GX_DA_STEEP);
    MGACTOR_PARAM param = { 40.0f, 20.0f, 0, 1, 0, 0, 0, 0 };
    param.param = delay;
    m_actor = MgActorCreate(&param, *m_model);
    MgActorColAttrSet(m_actor, 0x100);
    m_actor->gravity = 75.0f;
    m_model->setLayer(6);
    m_model->setAttr(0x40000001);
    setVec(&m_pos, pos.x, pos.y, pos.z);
    respawn();
    m_actor->rotY = 0.0f;
}

m522::CBubble::~CBubble()
{
    MgActorKill(m_actor);
    Hu3DGLightKill((s16)m_light);
}

void m522::CBubble::respawn()
{
    MgActorPosUpdate(m_actor, &m_pos);
    m_wait = (int)(600.0 * CRandom::randomMantissa());
}

void m522::CBubble::update()
{
    float rate;
    float t;
    float y;
    u32 hit;
    HuVecF pos2;
    HuVecF pos;
    (this->*m_proc)();
    if (m_dead) {
        delete this;
        return;
    }
    updateLight();
    y = m_actor->pos.y;
    t = (y - CStage::GetSingletonPtr()->getHeight()) / 1000.0f;
    if (t < 0.0f) {
        rate = 0.0f;
    } else if (t > 1.0f) {
        rate = 1.0f;
    } else {
        rate = t;
    }
    m_alpha = (u8)(255.0 * (1.0 - rate));
    hit = isHit();
    if (!m_hit && hit) {
        createPop(0x40);
        m_scale = 0.6f;
        MgActorPosGet(m_actor, &pos);
        pos2.x = pos.x;
        pos2.y = pos.y;
        pos2.z = pos.z;
        HuAudFXPlayPan(0x745, m522::CPlayer::GetPan(&pos2));
    }
    m_hit = hit;
    m_count++;
}

void m522::CBubble::proc_move()
{
    if (CStage::GetSingletonPtr()->getWaitCount() <= 0) {
        terminate();
    }
    if (isHit() && CStage::GetSingletonPtr()->isReady()) {
        MgActorColAttrReset(m_actor, 4);
    } else {
        MgActorColAttrSet(m_actor, 4);
    }
    HuVecF pos;
    MgActorPosGet(m_actor, &pos);
    if (pos.x > 1000.0f) {
        respawn();
    }
    if (m_scale < 1.0f) {
        m_scale += 0.02;
        Hu3DModelScaleSet(m_actor->mdlId, 1.0f, m_scale, 1.0f);
    }
}

void m522::CBubble::terminate()
{
    MgActorColAttrSet(m_actor, 4);
}

void m522::CBubble::updateLight()
{
    HuVecF pos;
    HuVecF lightPos;
    HuVecF camTarget;
    HuVecF camPos;
    HuVecF camUp;
    MgActorPosGet(m_actor, &pos);
    lightPos.x = pos.x;
    lightPos.y = pos.y;
    lightPos.z = pos.z;
    Hu3DCameraPosGet(1, &camPos, &camUp, &camTarget);
    PSVECSubtract(&camPos, &camTarget, &camTarget);
    HuVecF *dir = &camTarget;
    normalizeVec(dir);
    Hu3DGLightPosSetV((s16)m_light, &lightPos, &camTarget);
}

void m522::CBubble::proc_pop()
{
    HuVecF pos;
    if (isHit()) {
        Hu3DModelScaleSet(m_actor->mdlId, m_scale, m_scale, m_scale);
        MgActorPosGet(m_actor, &pos);
        if ((m_scale = m_scale - 0.016666666666666666) <= 0.0f || pos.x > 1000.0f) {
            m_dead = 1;
        }
    }
}

u8 m522::CBubble::isHit()
{
    return (m_actor->colGroundAttr & 0x407F) != 0;
}

void m522::CBubble::createPop(int frames)
{
    HuVecF *src = &m_actor->pos;
    HuVecF pos;
    pos.x = src->x;
    pos.y = src->y;
    pos.z = src->z;
    new m522::CSplash(pos, 200.0f, 2.0f, frames);
}

void m522::CBubble::draw(Mtx *mtx)
{
    if (m_scale <= 0.0f || m_alpha == 0) {
        return;
    }
    drawSetup(mtx);
    drawModel();
}

static const GXColor lbl_1_rodata_210 = { 0, 0, 0, 0 };

void m522::CBubble::drawSetup(Mtx *mtx)
{
    Mtx m;
    HuVecF pos;
    GXColor color;
    MgActorPosGet(m_actor, &pos);
    float scale = m_scale * (60.0 + 5.0 * sin((6.283185307179586 * m_count) / 48.0));
    PSMTXScale(m, scale, 1.0f, scale);
    PSMTXTransApply(m, m, pos.x, 0.5 + CStage::GetSingletonPtr()->getHeight(), pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    color = lbl_1_rodata_210;
    color.a = (u8)m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
}

// Vertex data of the bubble disc: a fan of 12 points around a centre point (s8 x/y/z, frac 6)
static const GXVtxDescList lbl_1_rodata_248[3] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_260[4] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S8, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 }, // 19 Dec data sweep: terminator cnt is 0 (was GX_POS_XYZ = 1)
    { GX_VA_PNMTXIDX, GX_POS_XY, GX_U8, 0 },
};

static const s8 lbl_1_rodata_2A0[0x40] = {
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x40,
    0x1F, 0x00, 0x37,
    0x37, 0x00, 0x20,
    0x40, 0x00, 0x00,
    0x37, 0x00, (s8)0xE1,
    0x1F, 0x00, (s8)0xC9,
    0x00, 0x00, (s8)0xC0,
    (s8)0xE1, 0x00, (s8)0xC9,
    (s8)0xC9, 0x00, (s8)0xE0,
    (s8)0xC0, 0x00, 0x00,
    (s8)0xC9, 0x00, 0x20,
    (s8)0xE0, 0x00, 0x37,
};

static const u16 lbl_1_rodata_2E0[0x10] = {
    0xFC0F, 0xF000,
};

static const u8 lbl_1_rodata_300[0x20] = {
    0xA0, 0x00, 0x0E,
    0x00, 0x00,
    0x01, 0x01,
    0x02, 0x01,
    0x03, 0x01,
    0x04, 0x01,
    0x05, 0x01,
    0x06, 0x01,
    0x07, 0x01,
    0x08, 0x01,
    0x09, 0x01,
    0x0A, 0x01,
    0x0B, 0x01,
    0x0C, 0x01,
    0x01, 0x01,
};

void m522::CBubble::drawModel()
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_248);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_260);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_2A0, 3);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_2E0, 2);
    GXCallDisplayList((void *)lbl_1_rodata_300, 0x20);
}

// NONMATCHING: fn_1_5E74 (0x3B8, ours 0x2D4). The original is the deeply inlined MSL __vector_pod<unsigned long>::insert; logic
// (length check, in-place shift or reallocate with doubling) is the shared std::__vector_insert algorithm.
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::insert(unsigned long *pos, unsigned long n, const unsigned long &val)
{
    std::__vector_insert<unsigned long>(m_cap, m_size, m_data, pos, n, val);
}

// NONMATCHING: fn_1_62EC (0x5B0, ours 0x3F8): MSL __vector_imp<Vec>::insert with the non-POD copy loops and the deleter calls
// (fn_1_412C) inlined; same algorithm as std::__vector_insert.
#pragma inline_max_size(1000)
template <> void std::__vector_imp<HuVecF, std::allocator<HuVecF>, 0>::insert(HuVecF *pos, unsigned long n, const HuVecF &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0xFFFFFFFFUL / sizeof(HuVecF);
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        HuVecF **pd = &m_data;
        HuVecF *end = *pd + m_size;
        long cnt = end - pos;
        const HuVecF *x = &val;
        if (n > (unsigned long)cnt) {
            HuVecF *p = end;
            while (n > (unsigned long)cnt) {
                new (p) HuVecF(*x);
                p++;
                n--;
                m_size++;
            }
            for (HuVecF *q = pos; q < end; q++, p++) {
                new (p) HuVecF(*q);
                m_size++;
            }
        }
        else {
            HuVecF *p = end;
            for (HuVecF *q = end - n; q < end; q++, p++) {
                new (p) HuVecF(*q);
                m_size++;
            }
            if (end - (cnt - n) <= x && x < end) {
                x += n;
            }
            HuVecF *src = pos + (cnt - n);
            HuVecF *dst = end;
            while (src > pos) {
                --src;
                --dst;
                *dst = *src;
            }
        }
        HuVecF *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
    }
    else {
        struct {
            unsigned long cap;
            unsigned long size;
            HuVecF *data;
        } tmp;
        tmp.cap = 0;
        tmp.size = 0;
        tmp.data = 0;
        unsigned long newSize = m_size + n;
        unsigned long newCap = m_cap ? m_cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            }
            else {
                newCap = max;
            }
        }
        HuVecF *nd = (HuVecF *)::operator new(newCap * sizeof(HuVecF));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        tmp.data = nd;
        tmp.cap = newCap;
        HuVecF *dst = nd;
        HuVecF **pd1 = &m_data;
        HuVecF *src = *pd1;
        HuVecF **pd2 = &m_data;
        HuVecF *endp = *pd2 + m_size;
        while (src < pos) {
            new (dst) HuVecF(*src);
            src++;
            dst++;
            tmp.size++;
        }
        while (n != 0) {
            new (dst) HuVecF(val);
            dst++;
            n--;
            tmp.size++;
        }
        while (src < endp) {
            new (dst) HuVecF(*src);
            src++;
            dst++;
            tmp.size++;
        }
        if ((void *)&tmp != (void *)this) {
            unsigned long t;
            t = tmp.cap; tmp.cap = m_cap; m_cap = t;
            HuVecF *td = tmp.data; tmp.data = m_data; m_data = td;
            t = tmp.size; tmp.size = m_size; m_size = t;
        }
        ((__vector_deleter<HuVecF, allocator<HuVecF> > *)&tmp)->clear();
        if (tmp.data) {
            ::operator delete(tmp.data);
        }
    }
}
#pragma inline_max_size reset

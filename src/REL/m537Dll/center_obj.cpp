#include "REL/m537Dll.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <stdio.h>

#ifndef TARGET_PC
inline void *operator new(unsigned long, void *p) { return p; }
#else
#include <new>
#endif
extern "C" void abort(void);
extern "C" double __fabs(double);
extern inline double fabs(double x)
{
    return __fabs(x);
}

// VARS OK: fn_1_101A4, fn_1_10230, fn_1_1030C, fn_1_10590, fn_1_10B20, fn_1_10DA8 (structdiff 2026-12-19): only
// relocation symbol names differ; fn_1_10B20 passes -1 instead of 0 as the flag to the inlined vector dtor
// (flag only controls `delete this`, never taken for a member; no logic difference).
// VARS OK: fn_1_111C0 (lerp takes a double t as in the original, so t*b is fmul), fn_1_FF4C, fn_1_108CC: remaining
// diffs are Vec/struct copies done with lwz/stw instead of lfs/stfs (same bits) and the unpaired vector<> template calls.
// NONMATCHING (sizes differ, so these show as missing; logic is complete): CCenterObj ctor 0xFF4C (4 bytes: the
// original copies m_pos to m_smooth through a 3-deep pointer-copy chain), CRope ctor 0x108CC, constrain 0x10C54,
// initNodes 0x111C0, ribbonEdge 0x116D0, drawStrip 0x11864, the vector fill/for_each template instances
// 0x11FBC..0x124A0 (emission order differs).

// The four corner points the ropes are tied to (0x528).
static const HuVecF lbl_1_rodata_528[4] = {
    { -250.0f, 1050.0f, -250.0f },
    { 250.0f, 1050.0f, -250.0f },
    { -250.0f, 1050.0f, 250.0f },
    { 250.0f, 1050.0f, 250.0f },
};

static const s32 lbl_1_rodata_57C[4] = { 0x5F000B, 0x5F000C, 0x5F000D, 0x5F000E };

// Global list of all ropes (constructed by the static initializer at 0x124FC).
static CLinkList<m537::CRope> lbl_1_bss_A5C;
// Default values used to fill the vectors.
static m537::CRopeNode lbl_1_bss_A64;
static HuVecF lbl_1_bss_A88;

// exponential smoothing of the displayed position (inlined in the original)
static inline float SmoothF(float cur, float target)
{
    return 0.9 * cur + 0.1 * target;
}

static inline void copyVecRaw(HuVecF *dst, const HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void copyVecTo(HuVecF *dst, const HuVecF &src)
{
    copyVecRaw(dst, &src);
}

namespace m537 {

static void fn_1_10860(CRope *rope);
static void fn_1_11FBC(CLinkList<CRope> *list, void (*func)(CRope *));
static void fn_1_123E4(CRope *begin, CLinkNodeBase *end, void (*func)(CRope *));

#pragma dont_inline on
template <class T>
void CRopeVecBase<T>::clear()
{
    T *last;
    T *first;
    T *p;
    T **pd;
    pd = &m_data;
    first = *pd;
    last = first + m_size;
    while (last > first) {
        last--;
        p = last;
        p->~T();
    }
    m_size = 0;
}

template <class T>
CRopeVecBase<T>::~CRopeVecBase()
{
    clear();
    T **pd = &m_data;
    if (*pd) {
        T **pd2 = &m_data;
        T *p = *pd2;
        ::operator delete(p);
    }
}

// 0x1201C / 0x1218C: vector(n, val) body
template <class T>
void CRopeVecImp<T>::fill(u32 n, const T &val)
{
    if (n != 0) {
        if (n > max_size()) {
            fprintf(&__files[2], "vector length error\n");
            abort();
        }
        T **pd = &this->m_data;
        T *mem = (T *)::operator new(n * sizeof(T));
        if (!mem) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        *pd = mem;
        setCap(n);
        T **pd1 = &this->m_data;
        T *end = *pd1 + n;
        T **pd2 = &this->m_data;
        T *first = *pd2;
        T *p = first;
        for (; p < end; p++) {
            new (p) T(val);
            this->m_size++;
        }
    }
}
#pragma dont_inline reset

// 0xFF4C
CCenterObj::CCenterObj()
    : CModel((unsigned int)0x5F000A)
    , m_falling(false)
{
    setLayer(5);
    setAttr(0x40000001);
    m_pos.x = 0.0f;
    m_pos.y = 1050.0f;
    m_pos.z = 0.0f;
    HuVecF *src = &m_pos;
    setSmoothFrom(src);
    setPos(m_smooth);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    for (int i = 0; i < 4; i++) {
        m_rope[i] = new CRope(i, lbl_1_rodata_528[i]);
    }
}

CCenterObj::~CCenterObj()
{
}

// 0x102E8
HuVecF *CCenterObj::getPos()
{
    return &m_smooth;
}

// 0x102F0
CRope *CCenterObj::getRope(int i)
{
    return m_rope[i].get();
}

// 0x10300
void CCenterObj::startFall()
{
    m_falling = true;
}

// 0x1030C: falls (or follows the players) and smooths the position
void CCenterObj::update()
{
    if (!m_falling) {
        CPlayer::fn_1_9F88(&m_pos);
    } else {
        PSVECAdd(&m_vel, &m_pos, &m_pos);
        m_vel.y = m_vel.y - 0.27240694f;
    }
    float oldY = m_smooth.y;
    m_smooth.x = SmoothF(m_smooth.x, m_pos.x);
    m_smooth.y = SmoothF(m_smooth.y, m_pos.y);
    m_smooth.z = SmoothF(m_smooth.z, m_pos.z);
    setPos(m_smooth);
    if (oldY > 0.0f && m_smooth.y <= 0.0f) {
        setLayer(2);
        // splash effects (CEffectMgr classes of effect.cpp)
        new CWaterSplash(m_smooth);
        new CWaterSpray(m_smooth);
    }
}

// 0x10590
void CCenterObj::UpdateAll()
{
    CSingleton<CCenterObj>::GetSingletonPtr()->update();
    fn_1_11FBC(&lbl_1_bss_A5C, fn_1_10860);
}

// 0x10860: for_each callback, updates one rope
static void fn_1_10860(CRope *rope)
{
    rope->update();
}

// 0x10888
void CRope::drawHook(HU3DMODEL *model, Mtx *mtx)
{
    CRope *rope = (CRope *)model->hookData;
    rope->draw(*mtx);
}

// 0x108CC (the three weak destructors 0x10A10/0x10A70/0x10AC8 follow it)
CRope::CRope(int idx, const HuVecF &anchor)
    : m_model(drawHook),
    m_count(16),
    m_len(24.0f),
    m_nodes(m_count, lbl_1_bss_A64)
{
    m_started = false;
    lbl_1_bss_A5C.InsertBack(this);
    m_model.setLayer(5);
    m_model.setHookData(this);
    loadSprite(idx);
    initNodes(anchor);
}

// 0x10B20
CRope::~CRope()
{
}

// 0x10BB0
void CRope::reset(const HuVecF &anchor)
{
    initNodes(anchor);
    m_started = false;
}

void CRope::loadSprite(int idx)
{
    int dataNum = lbl_1_rodata_57C[idx];
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
}

static inline void normalize(HuVecF *v)
{
    PSVECNormalize(v, v);
}

static inline float dotInl(const HuVecF *a, const HuVecF *b)
{
    return PSVECDotProduct(a, b);
}

// Keeps the angle between the segments a->b and b->c below maxAng, then puts c at distance len from b.
static inline void constrainAngleInl(const HuVecF *a, const HuVecF *b, HuVecF *c, float len, float maxAng)
{
    HuVecF axis;
    HuVecF d2;
    HuVecF d1;
    Mtx rot;
    HuVecF *p2;
    HuVecF *p1;
    float ang;
    double fa;
    float dot;
    PSVECSubtract(b, a, &d1);
    p1 = &d1;
    normalize(p1);
    PSVECSubtract(c, b, &d2);
    p2 = &d2;
    normalize(p2);
    dot = dotInl(&d1, &d2);
    ang = (float)acos(dot);
    fa = __fabs(ang);
    if (fa > maxAng) {
        PSVECCrossProduct(&d1, &d2, &axis);
        PSMTXRotAxisRad(rot, &axis, maxAng - ang);
        PSMTXMultVec(rot, &d2, &d2);
    }
    PSVECScale(&d2, &d2, len);
    PSVECAdd(b, &d2, c);
}

// 0x10C54: the same code once more as a real function (update inlines it)
static void constrainAngle(const HuVecF *a, const HuVecF *b, HuVecF *c, float len, float maxAng)
{
    constrainAngleInl(a, b, c, len, maxAng);
}

// defined after update (0x110A4, 0x11108, 0x11158): called, not inlined, by update/initNodes
static void nodeInit(CRopeNode *n, const HuVecF *p);
static void nodeStep(CRopeNode *n);
static void nodeFinish(CRopeNode *n);

// 0x10DA8
void CRope::update()
{
    if (!m_started) {
        m_started = true;
        return;
    }
    CCenterObj *center = CSingleton<CCenterObj>::GetSingletonPtr();
    HuVecF top = *center->getPos();
    nodeInit(m_nodes.begin(), &top);
    PSVECAdd(&m_dir, &top, &top);
    nodeInit(m_nodes.begin() + 1, &top);
    for (CRopeNode *n = m_nodes.begin() + 2; n != m_nodes.end(); n++) {
        nodeStep(n);
    }
    for (CRopeNode *n = m_nodes.begin(); n != m_nodes.end() - 2; n++) {
        float len = m_len;
        constrainAngleInl(&n[0].pos, &n[1].pos, &n[2].pos, len, 0.5235988f);
    }
    for (CRopeNode *n = m_nodes.begin() + 2; n != m_nodes.end(); n++) {
        nodeFinish(n);
    }
}

// 0x110A4
static void nodeInit(CRopeNode *n, const HuVecF *p)
{
    n->pos.x = p->x;
    n->pos.y = p->y;
    n->pos.z = p->z;
    n->prev.x = p->x;
    n->prev.y = p->y;
    n->prev.z = p->z;
    n->vel.x = 0.0f;
    n->vel.y = 0.0f;
    n->vel.z = 0.0f;
}

// 0x11108
static void nodeStep(CRopeNode *n)
{
    PSVECAdd(&n->vel, &n->pos, &n->pos);
    n->pos.y -= 0.8172208f;
}

// 0x11158
static void nodeFinish(CRopeNode *n)
{
    PSVECSubtract(&n->pos, &n->prev, &n->vel);
    PSVECScale(&n->vel, &n->vel, 0.8f);
    n->prev.x = n->pos.x;
    n->prev.y = n->pos.y;
    n->prev.z = n->pos.z;
}

static inline void vecScaleIn(HuVecF *v, float s)
{
    PSVECScale(v, v, s);
}

static inline void vecScale(HuVecF *v, float s)
{
    vecScaleIn(v, s);
}

static inline float lerp(double t, float a, float b)
{
    return (1.0 - t) * a + t * b;
}

// 0x111C0
void CRope::initNodes(const HuVecF &anchor)
{
    HuVecF start = *CSingleton<CCenterObj>::GetSingletonPtr()->getPos();
    PSVECSubtract(&anchor, &start, &m_dir);
    PSVECNormalize(&m_dir, &m_dir);
    vecScale(&m_dir, 30.0f);
    for (int i = 0; i < m_count; i++) {
        float t = (float)i / (float)(m_count - 1);
        HuVecF p;
        p.x = lerp(t, start.x, anchor.x);
        p.y = lerp(t, start.y, anchor.y);
        p.z = lerp(t, start.z, anchor.z);
        nodeInit(m_nodes.begin() + i, &p);
    }
}

void CRope::draw(Mtx mtx)
{
    setupGX(mtx);
    drawStrip();
}

// 0x11524
void CRope::setupGX(Mtx mtx)
{
    GXLoadPosMtxImm(mtx, 0);
    GXSetNumChans(0);
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetZCompLoc(0);
    GXSetZMode(1, GX_LESS, 1);
    GXSetAlphaCompare(GX_GEQUAL, 0xC0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA6, 0);
}

// 0x116D0: the two edge points of the ribbon at the middle node of tri[0..2]
static inline void ribbonEdgeInl(const HuVecF *camPos, const HuVecF *tri, HuVecF *out, float width)
{
    HuVecF d1;
    HuVecF d2;
    PSVECSubtract(&tri[1], &tri[0], &d1);
    PSVECSubtract(&tri[2], &tri[1], &d2);
    if (PSVECSquareMag(&d1) <= 0.0f) {
        d1 = d2;
    } else if (PSVECSquareMag(&d2) <= 0.0f) {
        d2 = d1;
    }
    PSVECNormalize(&d1, &d1);
    PSVECNormalize(&d2, &d2);
    PSVECAdd(&d2, &d1, &d1);
    PSVECSubtract(&tri[1], camPos, &d2);
    PSVECCrossProduct(&d2, &d1, &d1);
    PSVECNormalize(&d1, &d1);
    PSVECScale(&d1, &d1, width);
    PSVECAdd(&tri[1], &d1, &out[0]);
    PSVECSubtract(&tri[1], &d1, &out[1]);
}

// 0x116D0: the same code once more as a real function (drawStrip inlines it)
static void ribbonEdge(const HuVecF *camPos, const HuVecF *tri, HuVecF *out, float width)
{
    ribbonEdgeInl(camPos, tri, out, width);
}

static inline int clampIdx(int i, int max)
{
    if (i < 0) {
        return 0;
    }
    if (i > max) {
        return max;
    }
    return i;
}

// 0x11864: draws the rope as a camera facing ribbon
void CRope::drawStrip()
{
    CRopeVec<HuVecF> pts(m_count * 2, lbl_1_bss_A88);
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    Hu3DCameraPosGet(1, &camPos, &camUp, &camTarget);
    for (int i = 0; i < m_count; i++) {
        int i0 = clampIdx(i - 1, m_count - 1);
        int i1 = clampIdx(i, m_count - 1);
        int i2 = clampIdx(i + 1, m_count - 1);
        HuVecF tri[3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
        tri[0] = m_nodes.m_data[i0].pos;
        tri[1] = m_nodes.m_data[i1].pos;
        tri[2] = m_nodes.m_data[i2].pos;
        ribbonEdgeInl(&camPos, tri, &pts.m_data[i * 2], 9.0f);
    }
    for (int i = 0; i < m_count - 1; i++) {
        HuVecF *v0 = &pts.m_data[i * 2];
        HuVecF *v1 = &pts.m_data[i * 2 + 1];
        HuVecF *v2 = &pts.m_data[i * 2 + 2];
        HuVecF *v3 = &pts.m_data[i * 2 + 3];
        float s0;
        if (i == m_count - 2) {
            s0 = 0.6;
        } else {
            s0 = 0.2;
        }
        float s1 = 0.4 + s0;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
        GXPosition3f32(v0->x, v0->y, v0->z);
        GXTexCoord2f32(s0, 0.0f);
        GXPosition3f32(v1->x, v1->y, v1->z);
        GXTexCoord2f32(s0, 1.0f);
        GXPosition3f32(v2->x, v2->y, v2->z);
        GXTexCoord2f32(s1, 0.0f);
        GXPosition3f32(v3->x, v3->y, v3->z);
        GXTexCoord2f32(s1, 1.0f);
    }
}

// 0x11FBC: for_each over the whole rope list
static void fn_1_11FBC(CLinkList<CRope> *list, void (*func)(CRope *))
{
    fn_1_123E4(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

// 0x123E4: for_each over [begin, end)
static void fn_1_123E4(CRope *begin, CLinkNodeBase *end, void (*func)(CRope *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = (CRope *)((CLinkNodeBase *)begin)->getNextNode();
    }
}

}  // namespace m537

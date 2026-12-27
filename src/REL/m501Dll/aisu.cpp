#include "REL/m501/m501_math.h"
#include "REL/m501/aisu.h"
#include "REL/m501/stdvec.h"
#include "REL/m501/stage.h"
#include "REL/m501/particle.h"
#include "REL/m501/game_master.h"
#include "REL/mg_cpp/random.h"

#include "game/audio.h"
#include <stdio.h>

static CTickTimer lbl_1_bss_70(120);
static CTickTimer winnerMaxTime(210);
static CTickTimer lbl_1_bss_78(210);

CLinkList<m501::CAisu> g_aisuConeList;

CLinkList<m501::CAisu> g_aisuAllList;
CLinkList<m501::CAisu> g_aisuFallList;

CHandleMan *g_aisuHandleMan;

void m501::CAisu::Init(CHandleMan *handleMan)
{
    g_aisuHandleMan = handleMan;
    HU3DMODELID mdlId = Hu3DHookFuncCreate(DrawHook);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelCameraSet(mdlId, HU3D_CAM0);
}

m501::CAisu *m501::CAisu::GetPtr(CHandle handle)
{
    return (m501::CAisu *)g_aisuHandleMan->getPtr(handle);
}

void m501::CAisu::Close()
{
    while(!g_aisuConeList.IsEmpty()) {
        delete g_aisuConeList.Last();
    }
    while(!g_aisuAllList.IsEmpty()) {
        delete g_aisuAllList.Last();
    }
    while(!g_aisuFallList.IsEmpty()) {
        delete g_aisuFallList.Last();
    }
}

m501::CAisu::CAisu(int type, HuVecF *pos)
    : m_type(type),
    m_pos(*pos),
    m_joint()
{
    g_aisuAllList.InsertBack(this);
    setProc(&CAisu::proc_init);
    m_vel.x = 0;
    m_vel.y = 0;
    m_vel.z = 0;
    m_scale = 1;
    setObjName(0);
    m_handle = g_aisuHandleMan->createHandle(this);
    m_seNo = HuAudFXPlay(0x624);
}

#ifdef TARGET_PC
static m501::CAisu *s_aisuGone; /* the last one deleted: AisuUpdate's own may go in its callProc */
#endif

m501::CAisu::~CAisu()
{
#ifdef TARGET_PC
    s_aisuGone = this;
#endif
    g_aisuHandleMan->deleteHandle(m_handle);
}

static void execAisuList(CLinkList<m501::CAisu> &list, void (*func)(m501::CAisu *aisu));

void m501::CAisu::UpdateAll()
{
    execAisuList(g_aisuAllList, AisuUpdate);
    execAisuList(g_aisuFallList, AisuUpdate);
    execAisuList(g_aisuConeList, AisuUpdate);
}

void m501::CAisu::AisuUpdate(CAisu *aisu)
{
#ifdef TARGET_PC
    s_aisuGone = nullptr;
    aisu->callProc();
    if(s_aisuGone == aisu) {
        return; /* its block is free: the original still set its matrix */
    }
#else
    aisu->callProc();
#endif
    if(!aisu->isTake()) {
        aisu->updateMatrix();
        
    }
}

void m501::CAisu::setObjName(int id)
{
    static char *objType[8] = {
        "str",
        "mav",
        "mint",
        "choco",
        "melon",
        "lemon",
        "ore",
        "bani",
    };
    static char *objSuffix[3] = {
        "_A",
        "_B",
        "_C"
    };
    sprintf(m_objName, "%s%s", objType[m_type], objSuffix[id]);
}

void m501::CAisu::proc_init()
{
    m_drawShadow = true;
    m_takeStart = false;
    setProc(&CAisu::proc_fall);
    m_shadowScale = 0;
}

void m501::CAisu::proc_fall()
{
    HuVecF vel = m_vel;
    m_vel.y -= 0.27240695529513886;
    VECAdd(&m_vel, &vel, &vel);
    VECScale(&vel, &vel, 0.5f);
    VECAdd(&m_pos, &vel, &m_pos);
    float t = 5060.02f/m_pos.y;
    float s = t*t;
    m_shadowScale = s;
    if(m_pos.y <= 5060.02f) {
        playSound(0x626);
        m_pos.y = 5060.02f;
        setObjName(1);
        setProc(&CAisu::proc_wait);
        m_drawShadow = false;
        removeLink();
        g_aisuFallList.InsertBack(this);
        m501::CStage::GetSingletonPtrRaw()->setAisuMotion();
        m501::CParticle::createFallParticle(&m_pos, m_type);
        g_aisuHandleMan->deleteHandle(m_handle);
        m_handle = g_aisuHandleMan->createHandle(this);
    }
}

void m501::CAisu::proc_wait()
{
    m_scale -= 1.0/240.0;
    if(m_scale < 0.05f) {
        m_scale = 0.05f;
        setProc(&CAisu::proc_sink);
    }
}

void m501::CAisu::playSound(int seId)
{
    HuAudFXStop(m_seNo);
    m_seNo = HuAudFXPlay(seId);
    float x = m_pos.x-1578.489f;
    float z = m_pos.z-414.244f;
    x = (x*cos(0.9296085834503174))-(z*sin(0.9296085834503174));
    x /= 454.20001220703125;
    int pan = (x*16)+MSM_PAN_CENTER;
    HuAudFXPanning(m_seNo, pan);
}

void m501::CAisu::proc_sink()
{
    m_pos.y -= 1.0/30.0;
    if(m_pos.y <= 5058.02f) {
        delete this;
        return;
    }
}

void m501::CAisu::proc_take()
{
    
}

static void drawAisuList(const CLinkList<m501::CAisu> &list, m501::CAisu::DrawData &drawData);

void m501::CAisu::DrawHook(HU3DMODEL *modelP, Mtx *mtx)
{
    m501::CAisu::DrawData drawData;
    Hu3DModelObjDrawInit();
    MTXCopy(*mtx, drawData.mtx);
    drawData.mdlId = m501::CGameMaster::GetAisuModel();
    drawAisuList(g_aisuAllList, drawData);
    drawAisuList(g_aisuFallList, drawData);
    drawAisuList(g_aisuConeList, drawData);
}

void m501::CAisu::DrawAisu(m501::CAisu::DrawData &drawData, m501::CAisu *aisu)
{
    aisu->Draw(drawData);
}

m501::CJoint *m501::CAisu::doTake(m501::CJoint *super, BOOL randomOfs)
{
    playSound(0x625);
    setObjName(2);
    setProc(&CAisu::proc_take);
    m_drawShadow = false;
    m_takeStart = true;
    m_joint.setSuper(super);
    m_joint.lockMatrix();
    Mtx *local = m_joint.getLocalMatrix();
    if(randomOfs) {
        (*local)[2][3] = 60.0f;
        (*local)[0][3] = CRandom::frandom(-10.0f, 10.0f);
        (*local)[1][3] = CRandom::frandom(-10.0f, 10.0f);
    } else {
        (*local)[2][3] = 0;
        (*local)[0][3] = 0;
        (*local)[1][3] = 0;
    }
    Mtx rot;
    MTXRotDeg(rot, 'X', -90);
    MTXConcat(*local, rot, *local);
    removeLink();
    g_aisuConeList.InsertBack(this);
    g_aisuHandleMan->deleteHandle(m_handle);
    m_handle = g_aisuHandleMan->createHandle(this);
    Mtx *jointMtx = m_joint.getMatrix();
    m_pos.x = 0;
    m_pos.y = 0;
    m_pos.z = 0;
    MTXMultVec(*jointMtx, &m_pos, &m_pos);
    m501::CParticle::createTakeParticle(&m_pos, m_type);
    return &m_joint;
}

// NONMATCHING: std::vector::insert is a deeply inlined MSL template; this one is functionally equivalent
void m501::CAisu::GetHandleList(std::vector<unsigned int> &list)
{
    list.clear();
    m501::CAisu *begin;
    m501::CAisu *end;
    for(begin=g_aisuAllList.Begin(), end=g_aisuAllList.End(); begin != end; begin=begin->next()) {
        unsigned long **pd = &list.m_data;
        unsigned long *pos = *pd+list.m_size;
        list.insert(pos, 1, *(unsigned long *)&begin->m_handle);
    }
}

bool m501::CAisu::checkSlowMove(HuVecF *pos)
{
    m501::CAisu *begin;
    m501::CAisu *end;
    for(begin=g_aisuFallList.Begin(), end=g_aisuFallList.End(); begin != end; begin=begin->next()) {
        double dx = pos->x-begin->m_pos.x;
        double dz = pos->z-begin->m_pos.z;
        double r2 = (dx*dx)+(dz*dz);
        if(r2 < 1600) {
            return true;
        }
    }
    return false;
}

m501::CAisu *m501::CAisu::getTakeAisu(HuVecF *pos, float r)
{
    m501::CAisu *begin;
    m501::CAisu *end;
    for(begin=g_aisuAllList.Begin(), end=g_aisuAllList.End(); begin != end; begin=begin->next()) {
        HuVecF delta;
        VECSubtract(pos, &begin->m_pos, &delta);
        float mag = VECMag(&delta);
        if(mag <= (40+r)) {
            return begin;
        }
    }
    return nullptr;
}

//Must be u8 return to prevent automatic conversion problems
u8 m501::CAisu::isTake()
{
    return m_takeStart;
}

void m501::CAisu::GetXZPos(std::vector<HuVec2f> &list)
{
    m501::CAisu *begin;
    m501::CAisu *end;
    for(begin=g_aisuAllList.Begin(), end=g_aisuAllList.End(); begin != end; begin=begin->next()) {
        HuVec2f v = { 0, 0 };
        v.x = begin->m_pos.x;
        v.y = begin->m_pos.z;
        HuVec2f **pd = &list.m_data;
        HuVec2f *pos = *pd+list.m_size;
        list.insert(pos, 1, v);
    }
    for(begin=g_aisuFallList.Begin(), end=g_aisuFallList.End(); begin != end; begin=begin->next()) {
        HuVec2f v = { 0, 0 };
        v.x = begin->m_pos.x;
        v.y = begin->m_pos.z;
        HuVec2f **pd = &list.m_data;
        HuVec2f *pos = *pd+list.m_size;
        list.insert(pos, 1, v);
    }
}

void m501::CAisu::setPos(HuVecF *pos, float r)
{
    m_pos.x += (pos->x-m_pos.x)*r;
    m_pos.z += (pos->z-m_pos.z)*r;
}

static void drawAisuList(m501::CAisu *begin, m501::CAisu *end, m501::CAisu::DrawData &drawData);

static void drawAisuList(const CLinkList<m501::CAisu> &list, m501::CAisu::DrawData &drawData)
{
    drawAisuList(list.Begin(), list.End(), drawData);
}

static void drawAisuList(m501::CAisu *begin, m501::CAisu *end, m501::CAisu::DrawData &drawData)
{
    while(begin != end) {
        m501::CAisu::DrawAisu(drawData, begin);
        begin = begin->next();
    }
}

static void execAisuList(CLinkList<m501::CAisu> &list, void (*func)(m501::CAisu *aisu))
{
    if(list.IsEmpty()) {
        return;
    }
    CLinkList<m501::CAisu> temp;
    list.Copy(&temp);
    
    while(!temp.IsEmpty()) {
        m501::CAisu *aisu = temp.Begin();
        aisu->removeLink();
        list.InsertBack(aisu);
        func(aisu);
    }
}

static inline void ulong_copy_backward(unsigned long *first, unsigned long *last, unsigned long *dst)
{
    while (last > first) {
        --last;
        *(--dst) = *last;
    }
}

// VARS OK: original uses a separate inlined iterator temp for each copy loop (r20/r19/r18); ours reuses `dst`/`d`, always freshly assigned before each loop
// NONMATCHING: the original is a deeply inlined MSL template (iterator temps live on the stack); same algorithm
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::insert(unsigned long *pos, unsigned long n, const unsigned long &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0x3FFFFFFF;
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        unsigned long **pd = &m_data;
        unsigned long *end = *pd + m_size;
        unsigned long cnt = end - pos;
        const unsigned long *x = &val;
        if (end - (cnt - n) <= x && x < end) {
            x += n;
        }
        if (cnt != 0) {
            ulong_copy_backward(pos, end, end + n);
        }
        unsigned long *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
        m_size += n;
    } else {
        unsigned long **pd1 = &m_data;
        long idx = pos - *pd1;
        unsigned long **pd2 = &m_data;
        unsigned long *old = *pd2;
        unsigned long newSize = m_size + n;
        unsigned long newCap = m_cap ? m_cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        unsigned long *nd = (unsigned long *)::operator new(newCap * sizeof(unsigned long));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        unsigned long **pd3 = &m_data;
        *pd3 = nd;
        unsigned long **pd4 = &m_data;
        unsigned long *d = *pd4 + idx;
        for (unsigned long i = n; i != 0; i--) {
            *d = val;
            d++;
        }
        if (old) {
            unsigned long **pd5 = &m_data;
            unsigned long *dst = *pd5;
            for (unsigned long *src = old; src < old + idx; src++, dst++) {
                *dst = *src;
            }
            unsigned long **pd6 = &m_data;
            dst = *pd6 + idx + n;
            unsigned long *oend = old + m_size;
            for (unsigned long *src = old + idx; src < oend; src++, dst++) {
                *dst = *src;
            }
            ::operator delete(old);
        }
        m_size = newSize;
        m_cap = newCap;
    }
}

// MSL non-POD vector::insert, as the original inlined it (placement-new copies, size bumped per element,
// reallocation through a temporary __vector_deleter that is swapped in).
#ifndef TARGET_PC
inline void *operator new(unsigned long, void *p) { return p; }
#else
#include <new>
#endif

static inline void vec2f_copy_backward(HuVec2f_s *first, HuVec2f_s *last, HuVec2f_s *dst)
{
    while (last > first) {
        --last;
        *(--dst) = *last;
    }
}

template <> void std::__vector_imp<HuVec2f_s, std::allocator<HuVec2f_s>, 0>::insert(HuVec2f_s *pos, unsigned long n, const HuVec2f_s &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0x1FFFFFFF;
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        HuVec2f_s **pd = &m_data;
        HuVec2f_s *end = *pd + m_size;
        long cnt = end - pos;
        const HuVec2f_s *x = &val;
        if ((unsigned long)n > (unsigned long)cnt) {
            HuVec2f_s *p = end;
            while (n > (unsigned long)cnt) {
                new (p) HuVec2f_s(*x);
                p++;
                n--;
                m_size++;
            }
            for (HuVec2f_s *q = pos; q < end; q++, p++) {
                new (p) HuVec2f_s(*q);
                m_size++;
            }
        } else {
            HuVec2f_s *p = end;
            for (HuVec2f_s *q = end - n; q < end; q++, p++) {
                new (p) HuVec2f_s(*q);
                m_size++;
            }
            if (end - (cnt - n) <= x && x < end) {
                x += n;
            }
            vec2f_copy_backward(pos, pos + (cnt - n), end);
        }
        HuVec2f_s *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
    } else {
        __vector_deleter<HuVec2f_s, allocator<HuVec2f_s> > tmp;
        unsigned long newSize = m_size + n;
        unsigned long newCap = m_cap ? m_cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        HuVec2f_s *nd = (HuVec2f_s *)::operator new(newCap * sizeof(HuVec2f_s));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        tmp.m_data = nd;
        unsigned long *pc = &tmp.m_cap;
        *pc = newCap;
        HuVec2f_s *dst = tmp.m_data;
        HuVec2f_s **pd1 = &m_data;
        HuVec2f_s *src = *pd1;
        HuVec2f_s **pd2 = &m_data;
        HuVec2f_s *endp = *pd2 + m_size;
        while (src < pos) {
            new (dst) HuVec2f_s(*src);
            src++;
            dst++;
            tmp.m_size++;
        }
        while (n != 0) {
            new (dst) HuVec2f_s(val);
            dst++;
            n--;
            tmp.m_size++;
        }
        while (src < endp) {
            new (dst) HuVec2f_s(*src);
            src++;
            dst++;
            tmp.m_size++;
        }
        if (&tmp != this) {
            unsigned long t;
            t = tmp.m_cap; tmp.m_cap = m_cap; m_cap = t;
            HuVec2f_s *td = tmp.m_data; tmp.m_data = m_data; m_data = td;
            t = tmp.m_size; tmp.m_size = m_size; m_size = t;
        }
    }
}

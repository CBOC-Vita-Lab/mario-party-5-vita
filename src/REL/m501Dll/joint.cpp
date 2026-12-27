#include "REL/m501/m501_math.h"
#include "REL/m501/joint.h"
#include "REL/mg_cpp/assert.h"

#include "game/memory.h"
#include "dolphin/mtx.h"

m501::CJoint::CJoint()
{
    MTXIdentity(m_local);
    m_super = nullptr;
    m_next = this;
    m_prev = this;
    m_first = nullptr;
    m_lock = true;
}

m501::CJoint::~CJoint()
{
    resetSuperJoint();
    CJoint *child = m_first;
    if(child) {
        CJoint *start = child;
        do {
            CJoint *next = child->m_next;
            child->m_next = child;
            child->m_prev = child;
            child->m_super = nullptr;
            child = next;
        } while(child != start);
    }
}

Mtx *m501::CJoint::getMatrix()
{
    if(m_lock) {
        m_lock = false;
        if(!m_super || m_super == this) {
            MTXCopy(m_local, m_global);
        } else {
            Mtx *superMtx = m_super->getMatrix();
            MTXConcat(*superMtx, m_local, m_global);
        }
    }
    return &m_global;
}

void m501::CJoint::lockMatrixChain()
{
    lockMatrix();
    CJoint *child = m_first;
    if(child) {
        CJoint *start = child;
        do {
            child->lockMatrixChain();
            child = child->m_next;
        } while(child != start);
    }
}

// NONMATCHING: the original calls getMatrix() on the (NULL) argument in the detach branch,
// which would crash; this version uses m_super (the evident intent). 98.1% otherwise.
void m501::CJoint::setSuper(CJoint *super)
{
    if(!super) {
        ASSERT_LINE(m_super != NULL, 78);
#ifdef TARGET_PC
        // ORIGINAL BUG: the original calls getMatrix() on the (NULL) parameter instead of m_super
        Mtx *superMtx = m_super->getMatrix();
#else
        Mtx *superMtx = super->getMatrix();
#endif
        MTXConcat(*superMtx, m_local, m_local);
        resetSuperJoint();
        return;
    }
    Mtx inv;
    Mtx *superMtx = super->getMatrix();
    MTXInverse(*superMtx, inv);
    MTXConcat(inv, m_local, m_local);
    setSuperJoint(super);
}

void m501::CJoint::setSuperJoint(CJoint *super)
{
    ASSERT_LINE(m_super == NULL, 95);
    m_super = super;
    CJoint *first = super->m_first;
    if(first) {
        m_prev = first;
        m_next = first->m_next;
        first->m_next->m_prev = this;
        first->m_next = this;
        return;
    }
    super->m_first = this;
}

void m501::CJoint::resetSuperJoint()
{
    CJoint *next = nullptr;
    if(m_next != this) {
        next = m_next;
        m_next->m_prev = m_prev;
        m_prev->m_next = m_next;
        m_next = this;
        m_prev = this;
    }
    if(m_super) {
        m_super->m_first = next;
        m_super = nullptr;
    }
}

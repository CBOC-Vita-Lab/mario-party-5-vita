#include "REL/m539Dll.h"

extern "C" {
void abort(void);
void PSMTXRotRad(Mtx m, char axis, float rad);
}
#ifndef TARGET_PC
inline void *operator new(unsigned long, void *p) { return p; } // placement new (no <new> available)
extern "C" int fprintf(void *file, const char *s, ...);
extern "C" char __files[];
#else
#include <new>
#include <stdio.h>
#endif

// CModelCache singleton pointer (bss 0x9F0)
#ifndef TARGET_PC // GCC: one definition only (game_master.cpp has it)
MG_SPEC m539::CModelCache *CSingleton<m539::CModelCache>::ms_pointer MG_SPEC_INIT;
#endif

using namespace m539;

m539::CDrum::CDrum(CModel *parent, const char *objName, int camIdx)
    : m_model(fn_1_72E8(0x610005))
    , m_lampA(fn_1_72E8(0x610006))
    , m_lampB(fn_1_72E8(0x610007))
{
    HuVecF pos;
    Mtx mtx;
    HU3DMODELID drumId;
    m_flashTimer = 0;
    m_model->setCamera(1 << camIdx);
    m_lampA->setCamera(1 << camIdx);
    m_lampB->setCamera(1 << camIdx);
    m_lampB->resetAttr(0x40000001);
    m_lampA->resetAttr(0x40000001);
    m_model->setMotTime(10);
    m_lampB->setMotTime(0);
    m_lampA->setMotTime(0);
    m_model->setAttr(0x40000002);
    m_lampB->setAttr(0x40000002);
    m_lampA->setAttr(0x40000002);
    drumId = m_model->getMdlId(); // result unused by the original
    Hu3DModelObjMtxGet(parent->getMdlId(), objName, mtx);
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    m_model->setPos(pos);
    m_lampA->setPos(pos);
    m_lampB->setPos(pos);
    m_rot = (float)((int)CRandom::frandom(0.0f, 2.5f) * 120);
    m_state = 0;
}

// VARS OK (fn_1_6A24): states 3/4 do nothing; only the dead range-check constant of the switch differs (cmpwi 5 vs 4).
void m539::CDrum::update()
{
    if (m_model != 0) {
        switch (m_state) {
        case 0:
            break;
        case 1:
            m_rot = m_rot + m_speed;
            break;
        case 2:
            m_state = 3;
            break;
        case 3:
            break;
        }
        bool done = false;
        if (m_flashTimer > 0) {
            if (--m_flashTimer == 0) {
                done = true;
            }
        }
        if (done) {
            Hu3DMotionSpeedSet(m_model->getMdlId(), 0.3f);
            m_model->setAttr(0x40000004);
        }
        Mtx &mtx = m_model->getMatrix();
        PSMTXRotRad(mtx, 'X', 0.017453292f * m_rot);
    }
}

void m539::CDrum::start()
{
    m_speed = 48.0f;
    m_state = 1;
}

void m539::CDrum::stop()
{
    m_state = 2;
    m_rot = (float)((int)CRandom::frandom(0.0f, 2.5f) * 120);
    hitEffect();
}

void m539::CDrum::flash()
{
    if (m_model != 0) {
        m_flashTimer = 3;
        m_model->resetAttr(0x40000002);
        m_model->setMotTime(0);
    }
}

void m539::CDrum::hitEffect()
{
    if (m_model != 0) {
        Hu3DMotionSpeedSet(m_model->getMdlId(), 1.0f);
        m_lampA->resetAttr(0x40000002);
        m_lampA->setMotTime(0);
        if (m_state == 3) {
            m_lampB->resetAttr(0x40000002);
            m_lampB->setMotTime(0);
            m_model->resetAttr(0x40000002);
            m_model->resetAttr(0x40000004);
            m_model->setMotTime(0);
        }
    }
}

void m539::CDrum::killModel()
{
    m_model.reset(0);
}

bool m539::CDrum::isStopped()
{
    return m_state >= 2;
}

int m539::CDrum::getSymbol()
{
    if (m_model == 0) {
        return 3;
    }
    if (m_state < 2) {
        return 4;
    }
    if (m_rot < 120.0f) {
        return 1;
    }
    if (m_rot < 240.0f) {
        return 2;
    }
    return 0;
}

void m539::CPayout::reset()
{
    m_total = 0;
}

// ---------------------------------------------------------------------------------------
// CPayout

int m539::CPayout::add(int a, int b, int c)
{
    int pay = 0;
    if (a != c) {
        return 0;
    }
    if (a != b && b != 3) {
        return 0;
    }
    switch (a) {
    case 0:
        pay = 5;
        break;
    case 1:
        pay = 10;
        break;
    case 2:
        pay = 50;
        break;
    }
    m_total += pay;
    return pay;
}

// ---------------------------------------------------------------------------------------
// Model cache tree (the original is a Metrowerks std::map<u32, CModel *>)

m539::CModelTree::~CModelTree()
{
    if (m_root != 0) {
        erase(m_root);
    }
}

// NONMATCHING (fn_1_6ED0 ctor, 70E0 dtor, 72E8 get-or-copy, 751C subtree erase, 79BC unique insert, 7C78 rebalance): checked against
// the asm with structdiff; logic is equal, only the MSL std::map layering differs. The original goes through tiny out-of-line
// helpers (fn_1_7AD0 tree ctor, 797C/7980/79B4/79B8 empty iterator/allocator hooks, 79AC = &header, 7984 = node deallocate,
// 745C = find returning an iterator through a stack temp, .data true/false constants lbl_1_data_284/285) and keeps the address of
// m_root/header in stack temps; those layers are folded into the plain pointer code here, so sizes differ.
// ORIGINAL: the two bool arguments of the tree ctor are uninitialised stack bytes (only the first is read, then overwritten)
struct UninitBool {
    u8 v;
    UninitBool() {}
};

m539::CModelCache::CModelCache()
    : m_tree(UninitBool().v, UninitBool().v)
{
}

m539::CModelCache::~CModelCache()
{
}

// Free a whole subtree
void m539::CModelTree::erase(CModelNode *node)
{
    if (node->left != 0) {
        erase(node->left);
    }
    if (node->right != 0) {
        erase(node->right);
    }
    delete node;
}

CModel *m539::CModelCache::get(u32 fileId)
{
    u32 key = fileId;
    CModelNode *hdr = m_tree.header();
    CModelNode *found = m_tree.lowerBound(key);
    if (found == hdr) {
        CModel *model = new CModel(fileId);
        CModelPair pair;
        pair.key = fileId;
        pair.value = model;
        bool inserted;
        m_tree.insert(pair, &inserted);
        return model;
    }
    return new CModel(*found->value);
}

CModelNode *m539::CModelTree::lowerBound(const u32 &key)
{
    CModelNode *node = m_root;
    CModelNode *best = header();
    while (node != 0) {
        if (node->key >= key) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (best == header() || key < best->key) {
        return header();
    }
    return best;
}

CModelNode *m539::CModelTree::insert(const CModelPair &pair, bool *inserted)
{
    CModelNode *candidate = 0;
    CModelNode *parent = header();
    CModelNode *node = m_root;
    bool left = true;
    bool leftmost = true;
    while (node != 0) {
        parent = node;
        if (pair.key < node->key) {
            node = node->left;
            left = true;
        } else {
            candidate = parent;
            node = node->right;
            left = false;
            leftmost = false;
        }
    }
    if (candidate == 0 || candidate->key < pair.key) {
        *inserted = true;
        return insertNode(parent, left, leftmost, pair);
    }
    *inserted = false;
    return candidate;
}

m539::CModelTree::CModelTree(const u8 &a, const u8 &b)
{
    m_count = 0;
    m_root = 0;
    *(u8 *)&m_leftmost = a; // the original stores the allocator flag here first; the header link below overwrites it
    CModelNode **hdr = &m_root;
    CModelNode **lm = &m_leftmost;
    *lm = (CModelNode *)hdr;
}

CModelNode *m539::CModelTree::insertNode(CModelNode *parent, bool left, bool leftmost, const CModelPair &pair)
{
    u32 *count = &m_count;
    u32 maxSize = (u32)-1;
    if (*count > maxSize - 1) {
        fprintf(&__files[0xA0], "tree::insert length error\n");
        abort();
    }
    CModelNode **rootPtr = &m_root;
    CModelNode *node = (CModelNode *)operator new(sizeof(CModelNode));
    if (node == 0) {
        fprintf(&__files[0xA0], "Memory allocation failure");
        abort();
    }
    CModelNode *n = node;
    CModelPair *dst = (CModelPair *)&n->key;
    new (dst) CModelPair(pair);
    n->left = n->right = 0;
    n->parentColor = (u32)parent | (n->parentColor & 1);
    if (left) {
        parent->left = n;
    } else {
        parent->right = n;
    }
    count = &m_count;
    (*count)++;
    CModelNode **rp = &m_root;
    rebalance(n, *rp);
    if (leftmost) {
        CModelNode **lm = &m_leftmost;
        *lm = n;
    }
    return n;
}

#define NPARENT(n) ((CModelNode *)((n)->parentColor & ~1u))
#define NRED(n) (((n)->parentColor & 1) != 0)
#define SETRED(n) ((n)->parentColor |= 1)
#define SETBLACK(n) ((n)->parentColor &= ~1u)

static inline CModelNode *GetParent(CModelNode *n)
{
    return (CModelNode *)(n->parentColor & ~1u);
}

// same as GetParent, but through the address of the field (the original expands this form for the grandparent)
static inline CModelNode *GetParent2(CModelNode *n)
{
    u32 *pc = &n->parentColor;
    return (CModelNode *)(*pc & ~1u);
}

static inline u32 &PcRef(CModelNode *n)
{
    return n->parentColor;
}

// third form (address kept in a stack temporary)
static inline CModelNode *GetParent3(CModelNode *n)
{
    return (CModelNode *)(PcRef(n) & ~1u);
}

static inline bool IsRed(CModelNode *n)
{
    return (n->parentColor & 1) != 0;
}

static inline void SetRed(CModelNode *n)
{
    n->parentColor |= 1;
}

static inline void SetBlack(CModelNode *n)
{
    n->parentColor &= ~1u;
}

void m539::CModelTree::rebalance(CModelNode *node, CModelNode *root)
{
    // the root pointer is passed by value (original behaviour); rotations of the real root
    // update the header's left link through the parent pointer.
    node->setRed();
    while (node != root && node->parent()->isRed() == 1) {
        if (node->parent() == node->parent()->parent()->left) {
            CModelNode *uncle = node->parent()->parent()->right;
            if (uncle != 0 && uncle->isRed() == 1) {
                node->parent()->setBlack();
                uncle->setBlack();
                node = node->parent()->parent();
                node->setRed();
            } else {
                if (node == node->parent()->right) {
                    node = node->parent();
                    rotateLeft(node, &root);
                }
                node->parent()->setBlack();
                node->parent()->parent()->setRed();
                rotateRight(node->parent()->parent(), &root);
            }
        } else {
            CModelNode *uncle = node->parent()->parent()->left;
            if (uncle != 0 && uncle->isRed() == 1) {
                node->parent()->setBlack();
                uncle->setBlack();
                node = node->parent()->parent();
                node->setRed();
            } else {
                if (node == node->parent()->left) {
                    node = node->parent();
                    rotateRight(node, &root);
                }
                node->parent()->setBlack();
                node->parent()->parent()->setRed();
                rotateLeft(node->parent()->parent(), &root);
            }
        }
    }
    root->setBlack();
}

// right rotation about `node` (fn_1_80B8)
void m539::CModelTree::rotateRight(CModelNode *node, CModelNode **root)
{
    CModelNode *l = node->left;
    if (*root == node) {
        *root = l;
    }
    node->left = l->right;
    if (l->right != 0) {
        u32 *pc = &l->right->parentColor;
        *pc = (u32)node | (*pc & 1);
    }
    l->parentColor = (u32)NPARENT(node) | (l->parentColor & 1);
    CModelNode *p1 = NPARENT(node);
    if (node == p1->left) {
        CModelNode *p2 = NPARENT(node);
        p2->left = l;
    } else {
        CModelNode *p3 = NPARENT(node);
        p3->right = l;
    }
    l->right = node;
    node->parentColor = (u32)l | (node->parentColor & 1);
}

// left rotation about `node` (fn_1_8180)
void m539::CModelTree::rotateLeft(CModelNode *node, CModelNode **root)
{
    CModelNode *r = node->right;
    if (*root == node) {
        *root = r;
    }
    node->right = r->left;
    if (r->left != 0) {
        u32 *pc = &r->left->parentColor;
        *pc = (u32)node | (*pc & 1);
    }
    r->parentColor = (u32)NPARENT(node) | (r->parentColor & 1);
    CModelNode *p1 = NPARENT(node);
    if (node == p1->left) {
        CModelNode *p2 = NPARENT(node);
        p2->left = r;
    } else {
        CModelNode *p3 = NPARENT(node);
        p3->right = r;
    }
    r->left = node;
    node->parentColor = (u32)r | (node->parentColor & 1);
}

extern "C" CModel *fn_1_72E8(u32 fileId)
{
    return CModelCache::GetSingletonPtr()->get(fileId);
}

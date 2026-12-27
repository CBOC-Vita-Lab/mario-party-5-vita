#include "REL/m568Dll/nomath.h"
#include "game/audio.h"
#include "REL/m568Dll.h"

// structdiff review 2026-12-19 (m568r): fn_1_F7A0 (CMarker ctor) differs only in the original copying the CSphere Vec with lwz/stw
// (inline CSphere ctor temporaries) and in cross-unit symbol names (vtable, bss 9F4); fn_1_F990/FB30 are STRUCT OK~ (spill temporaries).

using namespace m568;

static const s32 lbl_1_rodata_3F0[2] = { 0x7B0004, 0x7B0005 };

CMarker::CMarker(int kind, HuVecF *pos)
    : m_sphere(pos, 100.0f)
    , m_model(lbl_1_rodata_3F0[kind])
{
    m_played = false;
    m_sfx = (kind == 0) ? 0x90A : 0x90B;
    CStageHit *stage = &static_cast<CStageHit &>(*CSingleton<CStage>::GetSingletonPtr());
    snapToGround(&m_sphere.m_pos);
    HuVecF *n = stage->getHitNormal();
    m_normal.x = n->x;
    m_normal.y = n->y;
    m_normal.z = n->z;
    CASet<CMarkerList>::GetPtr()->InsertBack(this);
    m_model.setPos(*pos);
    m_model.setAttr(0x40000080);
}

void CMarker::hit(CTube *tube)
{
    if (!m_played && tube->m_solo) {
        m_model.resetAttr(0x40000080);
        playSfxAt(&m_sphere.m_pos, HuAudFXPlay(m_sfx));
        m_played = true;
    }
}

void m568::fixOctTable(COctNode *nodes, int count)
{
    COctNode *n = nodes;
    COctNode *end = nodes + count;
    for (; n != end; n++) {
        for (int i = 0; i < 8; i++) {
            if ((u32)n->child[i] == 0xFFFFFFFF) {
                n->child[i] = NULL;
            } else {
                n->child[i] = nodes + (s32)n->child[i];
            }
        }
    }
}

bool CBox::contains(float x, float y, float z)
{
    if (min[0] > x) {
        return false;
    }
    if (min[1] > y) {
        return false;
    }
    if (min[2] > z) {
        return false;
    }
    if (max[0] < x) {
        return false;
    }
    if (max[1] < y) {
        return false;
    }
    if (max[2] < z) {
        return false;
    }
    return true;
}

COctNode *m568::findOctNode(COctNode *root, float x, float y, float z)
{
    COctNode *p = root;
    bool inside = p->box.contains(x, y, z);
    if (!inside) {
        return NULL;
    }
    while (p->child[0] != NULL) {
        COctNode *parent = p;
        for (int i = 0; i < 8; i++) {
            COctNode *c = p->child[i];
            if (c->box.contains(x, y, z)) {
                p = c;
                break;
            }
        }
        ASSERT_FILE(p != parent, "octtree.cpp", 0x56);
    }
    return p;
}

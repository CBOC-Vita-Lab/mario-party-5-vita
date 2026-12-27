#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/frand.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "game/memory.h"
#include "math.h"
#include "string.h"

#include "REL/m576Dll.h"
#ifdef TARGET_PC
extern void Hu3DGpuSkinCpu(HSFOBJECT *obj); /* port/hsfskin.h */
#endif

// Per-AI search state of one navigation node (0x14 bytes)
typedef struct NaviAi_s {
    /* 0x00 */ u8 flags; // bit0: reached, bit1: still in the open list
    /* 0x04 */ float unk4;
    /* 0x08 */ s8 edge;
    /* 0x0C */ float cost;
    /* 0x10 */ float heur;
} NaviAi;

// Navigation node: one walkable triangle of the stage mesh (0xA0 bytes)
typedef struct NaviNode_s {
    /* 0x00 */ HSFFACE *face;
    /* 0x04 */ s32 idx;
    /* 0x08 */ Vec center;
    /* 0x14 */ Vec mid[3];
    /* 0x38 */ float edgeLen[3];
    /* 0x44 */ struct NaviNode_s *link[3];
    /* 0x50 */ NaviAi ai[4];
} NaviNode;

// Open-list entry of the path search (0x14 bytes)
typedef struct NaviOpen_s {
    /* 0x00 */ struct NaviOpen_s *prev;
    /* 0x04 */ struct NaviOpen_s *next;
    /* 0x08 */ s8 used;
    /* 0x0A */ s16 idx;
    /* 0x0C */ float cost;
    /* 0x10 */ NaviNode *node;
} NaviOpen;

typedef struct M576Level_s {
    /* 0x00 */ s8 grid[0x1E];
    /* 0x1E */ s8 flags;
    /* 0x20 */ float unk20;
    /* 0x24 */ float unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ float unk2C;
} M576Level; // size 0x30

void fn_1_ABEC(M576AiWork *ai, NaviNode *goal, Vec *goalPos);
s32 fn_1_B328(M576AiWork *ai, NaviNode **goals, Vec *goalPos, s32 n);

static void fn_1_C6E4(M576AiWork *ai);
static void fn_1_C6E8(M576AiWork *ai);
static void fn_1_CB9C(M576AiWork *ai);
static void fn_1_D1D8(M576AiWork *ai);
static void fn_1_D54C(M576AiWork *ai);
static void fn_1_D8E0(M576AiWork *ai);
static void fn_1_DBE0(M576AiWork *ai);
static void fn_1_DF40(M576AiWork *ai);
static void fn_1_E494(M576AiWork *ai);

static void (*lbl_1_data_3B0[9])(M576AiWork *) = {
    fn_1_C6E4,
    fn_1_C6E8,
    fn_1_CB9C,
    fn_1_D1D8,
    fn_1_D54C,
    fn_1_D8E0,
    fn_1_DBE0,
    fn_1_DF40,
    fn_1_E494,
};

static M576Level lbl_1_data_3D4[4] = {
    { { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 0, 10.0f, 60.0f, 30.0f, 80.0f },
    { { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 3, 5.0f, 40.0f, 25.0f, 65.0f },
    { { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1 }, 15, 1.5f, 25.0f, 20.0f, 50.0f },
    { { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 }, 15, 1.0f, 0.0f, 0.0f, 30.0f },
};

s32 abs(s32 x);
void abort(void);

static char lbl_1_data_494[] = "ERROR!! | _NaviMapInit : \203I\203u\203W\203F\203N\203g\202\314\220\224\202\315\225K\202\270\210\352\202\302\202\311\202\265\202\304\202\255\202\276\202\263\202\242\201I\201I\n";

static char lbl_1_data_4DB[0x5D] = "ERROR!! | _NaviMapInit : \202`\202h\227p\202\240\202\275\202\350\224\273\222\350\203}\203b\203v\202\315\221S\202\304\202R\212p\214`\203|\203\212\203S\203\223\202\305\223\235\210\352\202\265\202\304\202\255\202\276\202\263\202\242\n";

static s32 lbl_1_bss_310;
static s32 lbl_1_bss_314;
static NaviOpen *lbl_1_bss_318;
static s32 lbl_1_bss_31C;
static NaviNode *lbl_1_bss_320;
static s32 lbl_1_bss_324[13];
static s8 lbl_1_bss_358;
static M576AiWork lbl_1_bss_35C[4];

s32 fn_1_6784(HSFOBJECT *obj, HSFFACE *face)
{
    return obj->mesh.material[face->mat & 0xFFF].flags & 0x70000;
}

void fn_1_67A4(s32 *out, HSFFACE *face, s32 n)
{
    switch (face->type) {
        case 2:
            out[0] = face->index[0].vertex;
            out[1] = face->index[1].vertex;
            out[2] = face->index[2].vertex;
            break;
        case 3:
            if ((n & 1) != 0) {
                out[0] = face->index[0].vertex;
                out[1] = face->index[1].vertex;
                out[2] = face->index[3].vertex;
            } else {
                out[0] = face->index[0].vertex;
                out[1] = face->index[3].vertex;
                out[2] = face->index[2].vertex;
            }
            break;
        case 4:
            out[0] = face->strip.data[n].vertex;
            out[1] = face->strip.data[n + 1].vertex;
            out[2] = face->strip.data[n + 2].vertex;
            break;
    }
}

s32 fn_1_6868(Vec *a, Vec *b)
{
    Vec d;

    PSVECSubtract(a, b, &d);
    if (fabsf(d.y) < 280.0f) {
        d.y = 0.0f;
    } else {
        return 0;
    }
    return PSVECSquareMag(&d) < 0.001;
}

s32 fn_1_693C(NaviNode *node, NaviNode *other, Vec *verts, s32 a, s32 b)
{
    Vec c2;
    Vec c1;
    Vec c0;
    Vec pb;
    Vec pa;
    s32 idx[3];
    HSFFACE *face = node->face;

    switch (face->type) {
        case 2:
            idx[0] = face->index[0].vertex;
            idx[1] = face->index[1].vertex;
            idx[2] = face->index[2].vertex;
            break;
        case 3:
            idx[0] = face->index[0].vertex;
            idx[1] = face->index[3].vertex;
            idx[2] = face->index[2].vertex;
            break;
        case 4:
            idx[0] = face->strip.data[0].vertex;
            idx[1] = face->strip.data[1].vertex;
            idx[2] = face->strip.data[2].vertex;
            break;
    }
    pa = verts[a];
    pb = verts[b];
    c0 = verts[idx[0]];
    c1 = verts[idx[1]];
    c2 = verts[idx[2]];
    if (fn_1_6868(&c0, &pa)) {
        if (fn_1_6868(&c1, &pb)) {
            node->link[0] = other;
            return 1;
        }
        if (fn_1_6868(&c2, &pb)) {
            node->link[2] = other;
            return 1;
        }
    } else if (fn_1_6868(&c1, &pa)) {
        if (fn_1_6868(&c0, &pb)) {
            node->link[0] = other;
            return 1;
        }
        if (fn_1_6868(&c2, &pb)) {
            node->link[1] = other;
            return 1;
        }
    } else if (fn_1_6868(&c2, &pa)) {
        if (fn_1_6868(&c0, &pb)) {
            node->link[2] = other;
            return 1;
        }
        if (fn_1_6868(&c1, &pb)) {
            node->link[1] = other;
            return 1;
        }
    }
    return 0;
}

void fn_1_70AC(NaviAi *ai)
{
    ai->flags &= ~3;
    ai->edge = 0;
    ai->heur = 0.0f;
    ai->cost = 0.0f;
}

void fn_1_70E8(M576AiWork *ai)
{
    NaviNode *node = lbl_1_bss_320;
    NaviOpen *open = lbl_1_bss_318;
    s32 i = lbl_1_bss_31C;
    NaviAi *rec;

    while (i-- != 0) {
        rec = &node->ai[ai->unk4];
        rec->flags &= ~3;
        rec->edge = 0;
        rec->heur = 0.0f;
        rec->cost = 0.0f;
        node++;
    }
    lbl_1_bss_310 = -1;
    i = lbl_1_bss_314;
    while (i-- != 0) {
        open->used = 0;
        open++;
    }
}

void fn_1_71D0(M576AiWork *ai)
{
    NaviNode *node = lbl_1_bss_320;
    s32 i = lbl_1_bss_31C;

    while (i-- != 0) {
        node->ai[ai->unk4].unk4 = 0.0f;
        node++;
    }
}

NaviNode *fn_1_7238(s32 idx)
{
    NaviNode *node = lbl_1_bss_320;
    s32 i = lbl_1_bss_31C;

    while (i-- != 0) {
        if (node->idx == idx) {
            return node;
        }
        node++;
    }
    return NULL;
}

s32 fn_1_7298(void)
{
    return ((u32)lbl_1_bss_310 >> 31) ^ 1;
}

float fn_1_72B0(NaviAi *ai)
{
    return ai->cost + ai->heur;
}

void fn_1_72C0(NaviOpen *entry)
{
    NaviOpen *cur = &lbl_1_bss_318[lbl_1_bss_310];
    NaviOpen *prev;

    while (1) {
        if (entry->cost < cur->cost) {
            prev = cur->prev;
            if (prev) {
                prev->next = entry;
            } else {
                lbl_1_bss_310 = entry->idx;
            }
            entry->prev = prev;
            entry->next = cur;
            cur->prev = entry;
            return;
        }
        if (!cur->next) {
            cur->next = entry;
            entry->prev = cur;
            entry->next = NULL;
            return;
        }
        cur = cur->next;
    }
}

s32 fn_1_7368(NaviNode *node, s32 aiIdx)
{
    NaviAi *ai = &node->ai[aiIdx];
    NaviOpen *entry;

    if (lbl_1_bss_310 < 0) {
        return 0;
    }
    entry = &lbl_1_bss_318[lbl_1_bss_310];
    while (1) {
        if (entry->node == node) {
            break;
        }
        entry = entry->next;
        if (!entry) {
            break;
        }
    }
    if (!entry) {
        return 0;
    }
    entry->cost = fn_1_72B0(ai);
    if (!entry->next && !entry->prev) {
        return 1;
    }
    if (entry->next) {
        entry->next->prev = entry->prev;
    }
    if (entry->prev) {
        entry->prev->next = entry->next;
    } else {
        lbl_1_bss_310 = entry->next->idx;
    }
    fn_1_72C0(entry);
    return 1;
}

void fn_1_751C(NaviNode *node, s32 aiIdx)
{
    NaviAi *ai = &node->ai[aiIdx];
    NaviOpen *entry = lbl_1_bss_318;
    s32 i = 0;
    NaviOpen *newList;
    s32 k;

    for (; i < lbl_1_bss_314; i++, entry++) {
        if (entry->used == 0) {
            break;
        }
    }
    if (i == lbl_1_bss_314) {
        lbl_1_bss_314 += lbl_1_bss_31C / 4;
        newList = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_314 * sizeof(NaviOpen), 0x10000000);
        memset(newList, 0, lbl_1_bss_314 * sizeof(NaviOpen));
        memcpy(newList, lbl_1_bss_318, i * sizeof(NaviOpen));
        HuMemDirectFree(lbl_1_bss_318);
        lbl_1_bss_318 = newList;
        entry = &lbl_1_bss_318[i];
        k = lbl_1_bss_31C;
        while (k-- != 0) {
            lbl_1_bss_318[k].idx = k;
        }
    }
    entry->cost = fn_1_72B0(ai);
    entry->node = node;
    entry->used = 1;
    if (lbl_1_bss_310 < 0) {
        lbl_1_bss_310 = i;
        entry->prev = NULL;
        entry->next = NULL;
        return;
    }
    fn_1_72C0(entry);
}

s32 fn_1_778C(void)
{
    NaviOpen *entry;
    NaviOpen *next;

    if (lbl_1_bss_310 < 0) {
        return 0;
    }
    entry = &lbl_1_bss_318[lbl_1_bss_310];
    next = entry->next;
    if (next) {
        next->prev = NULL;
        lbl_1_bss_310 = next->idx;
    } else {
        lbl_1_bss_310 = -1;
    }
    entry->used = 0;
    return (s32)entry->node;
}

void fn_1_7828(M576AiWork *ai, s32 *ids, s32 n, float amount, float radius)
{
    Vec pos;
    float dist;
    NaviNode *node;
    NaviNode *other;
    s32 i = n;
    s32 j;
    Vec d;

    while (i-- != 0) {
        node = fn_1_7238(ids[i]);
        if (node) {
            pos = node->center;
            other = lbl_1_bss_320;
            j = lbl_1_bss_31C;
            while (j-- != 0) {
                PSVECSubtract(&pos, &other->center, &d);
                dist = PSVECMag(&d);
                if (dist < radius) {
                    other->ai[ai->unk4].unk4 += amount * (1.0f - dist / radius);
                }
                other++;
            }
        }
    }
}

float fn_1_7994(NaviNode *node, Vec *pos)
{
    Vec d;

    PSVECSubtract(&node->center, pos, &d);
    return PSVECMag(&d);
}

s32 fn_1_79D4(NaviNode *node, NaviNode *from, Vec *start, s32 aiIdx, float newCost)
{
    NaviAi *ai = &node->ai[aiIdx];
    s32 changed = 0;

    if ((ai->flags & 1) == 0) {
        changed = 1;
        ai->flags |= 3;
        if (start) {
            ai->heur = ai->unk4 + fn_1_7994(node, start);
        } else {
            ai->heur = ai->unk4;
        }
        ai->cost = newCost;
        fn_1_751C(node, aiIdx);
    } else if ((ai->flags & 2) != 0 && newCost + ai->heur < ai->cost + ai->heur) {
        changed = 1;
        ai->cost = newCost;
        fn_1_7368(node, aiIdx);
    }
    if (changed) {
        if (from == node->link[0]) {
            ai->edge = 0;
        } else if (from == node->link[1]) {
            ai->edge = 1;
        } else if (from == node->link[2]) {
            ai->edge = 2;
        }
    }
    return changed;
}

void fn_1_7F44(NaviNode *node, s32 aiIdx, Vec *start)
{
    NaviAi *ai = &node->ai[aiIdx];
    s32 i;

    if ((ai->flags & 1) != 0) {
        ai->flags &= ~2;
        for (i = 0; i < 3; i++) {
            if (node->link[i]) {
                fn_1_79D4(node->link[i], node, start, aiIdx, ai->cost + node->edgeLen[abs(i - ai->edge)]);
            }
        }
    }
}

void _NaviMapInit(s32 mdlId)
{
    Vec up;
    Vec d;
    s32 idx[3];
    s32 idx2[3];
    NaviNode *node;
    HSFFACE *face;
    NaviNode *node2;
    HSFFACE *f2;
    Vec *verts;
    HSFOBJECT *obj;
    s32 i;
    NaviNode *other;
    HSFDATA *hsf;
    s32 count;
    Vec *verts2;
    s32 j;

    hsf = Hu3DData[mdlId].hsf;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    if (hsf->objectNum != 1) {
        OSReport(lbl_1_data_494);
    }
    obj = hsf->object;
    count = 0;
    face = obj->mesh.face->data;
    i = obj->mesh.face->count;
    while (i-- != 0) {
        if ((s32)(obj->mesh.material[face->mat & 0xFFF].flags & 0x70000) != 0) {
            if (!(PSVECDotProduct((Vec *)face->nbt, &up) < 0.0f)) {
                if (face->type != 2) {
                    OSReport(lbl_1_data_4DB);
                    abort();
                }
                count++;
            }
        }
        face++;
    }
    lbl_1_bss_31C = count;
    lbl_1_bss_320 = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_31C * sizeof(NaviNode), 0x10000000);
    lbl_1_bss_314 = lbl_1_bss_31C;
    lbl_1_bss_318 = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_314 * sizeof(NaviOpen), 0x10000000);
    i = lbl_1_bss_31C;
    while (i-- != 0) {
        lbl_1_bss_318[i].idx = i;
    }
    obj = hsf->object;
    node = lbl_1_bss_320;
    face = obj->mesh.face->data;
#ifdef TARGET_PC
    Hu3DGpuSkinCpu(obj);
#endif
    verts = obj->mesh.vertex->data;
    count = 0;
    i = 0;
    for (; i < obj->mesh.face->count; i++, face++) {
        if ((s32)(obj->mesh.material[face->mat & 0xFFF].flags & 0x70000) != 0 && !(PSVECDotProduct((Vec *)face->nbt, &up) < 0.0f)) {
            switch (face->type) {
                case 2:
                    idx[0] = face->index[0].vertex;
                    idx[1] = face->index[1].vertex;
                    idx[2] = face->index[2].vertex;
                    break;
                case 3:
                    idx[0] = face->index[0].vertex;
                    idx[1] = face->index[3].vertex;
                    idx[2] = face->index[2].vertex;
                    break;
                case 4:
                    idx[0] = face->strip.data[0].vertex;
                    idx[1] = face->strip.data[1].vertex;
                    idx[2] = face->strip.data[2].vertex;
                    break;
            }
            node->face = face;
            node->idx = i;
            node->center.x = (verts[idx[2]].x + (verts[idx[0]].x + verts[idx[1]].x)) / 3.0f;
            node->center.y = (verts[idx[2]].y + (verts[idx[0]].y + verts[idx[1]].y)) / 3.0f;
            node->center.z = (verts[idx[2]].z + (verts[idx[0]].z + verts[idx[1]].z)) / 3.0f;
            PSVECAdd(&verts[idx[0]], &verts[idx[1]], &node->mid[0]);
            PSVECScale(&node->mid[0], &node->mid[0], 0.5f);
            PSVECAdd(&verts[idx[1]], &verts[idx[2]], &node->mid[1]);
            PSVECScale(&node->mid[1], &node->mid[1], 0.5f);
            PSVECAdd(&verts[idx[2]], &verts[idx[0]], &node->mid[2]);
            PSVECScale(&node->mid[2], &node->mid[2], 0.5f);
            PSVECSubtract(&node->mid[0], &node->mid[1], &d);
            node->edgeLen[0] = PSVECMag(&d);
            PSVECSubtract(&node->mid[1], &node->mid[2], &d);
            node->edgeLen[1] = PSVECMag(&d);
            PSVECSubtract(&node->mid[2], &node->mid[0], &d);
            node->edgeLen[2] = PSVECMag(&d);
            node->link[0] = node->link[1] = node->link[2] = 0;
            node++;
        }
    }
    node2 = lbl_1_bss_320;
    verts2 = obj->mesh.vertex->data;
    i = lbl_1_bss_31C;
    while (i-- != 0) {
        f2 = node2->face;
        switch (f2->type) {
            case 2:
                idx2[0] = f2->index[0].vertex;
                idx2[1] = f2->index[1].vertex;
                idx2[2] = f2->index[2].vertex;
                break;
            case 3:
                idx2[0] = f2->index[0].vertex;
                idx2[1] = f2->index[3].vertex;
                idx2[2] = f2->index[2].vertex;
                break;
            case 4:
                idx2[0] = f2->strip.data[0].vertex;
                idx2[1] = f2->strip.data[1].vertex;
                idx2[2] = f2->strip.data[2].vertex;
                break;
        }
        other = lbl_1_bss_320;
        j = lbl_1_bss_31C;
        while (j-- != 0) {
            if (node2 != other) {
                if (!node2->link[0] && fn_1_693C(other, node2, verts2, idx2[0], idx2[1])) {
                    node2->link[0] = other;
                } else if (!node2->link[1] && fn_1_693C(other, node2, verts2, idx2[1], idx2[2])) {
                    node2->link[1] = other;
                } else if (!node2->link[2] && fn_1_693C(other, node2, verts2, idx2[2], idx2[0])) {
                    node2->link[2] = other;
                }
                if (!node2->link[0] || !node2->link[1] || !node2->link[2]) {
                    goto next;
                }
                break;
            } else {
            next:
                other++;
            }
        }
        node2++;
    }
}

s32 fn_1_869C(M576AiWork *ai)
{
    s32 timer;
    s32 ret;
    s32 mode;
    s32 flags;
    s32 hasItem;
    float dist;
    s32 which;
    Vec positions3[4];
    Vec positions1[5];
    NaviNode *nodes1[5];
    s32 players1[5];
    s32 states1[5];
    Vec tmp;
    s32 ids4[4];
    NaviNode *nodes3[4];
    s32 players3[4];
    s32 states3[4];
    s32 ids1[4];
    s32 ids2[3];

    timer = 1;
    ret = fn_1_9EC(lbl_1_bss_324[ai->player->actor->param]);
    if (ret == 0) {
        flags = fn_1_A54(ai->player->actor->param) & 0x407F;
        if ((flags & 4) != 0) {
            ret = 3;
        } else if ((flags & 8) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    mode = 0;
    hasItem = fn_1_59C();
    if (fn_1_798(&ai->player) >= 3) {
        mode = 4;
        if (hasItem != 0) {
            fn_1_668(&ai->player, NULL, &dist);
            if ((lbl_1_data_3D4[ai->unk38].flags & 8) == 0 || dist < 62500.0f) {
                mode = 1;
            }
        }
    } else if (hasItem != 0) {
        mode = 1;
    } else if (mode == 0) {
        which = fn_1_8AC(NULL, NULL);
        if (which >= 3) {
            mode = 2;
        } else {
            mode = 3;
        }
    }
    fn_1_71D0(ai);
    ai->unk3C = mode;
    switch (ai->unk3C) {
        case 4: {
            NaviNode *best;
            NaviNode *cand;
            s32 cnt;
            s32 i;

            cnt = 0;
            for (i = 0; i <= 3; i++) {
                if (i != ai->player->actor->param) {
                    ids4[cnt] = lbl_1_bss_324[i];
                    cnt++;
                }
            }
            fn_1_7828(ai, ids4, cnt, 10000.0f, 800.0f);
            if ((lbl_1_data_3D4[ai->unk38].flags & 1) != 0) {
                fn_1_7828(ai, &lbl_1_bss_324[4], 4, 10000000.0f, 100.0f);
            }
            best = fn_1_7238(fn_1_174(0, &ai->unk10));
            for (i = 1; i <= 4; i++) {
                cand = fn_1_7238(fn_1_174(i, &tmp));
                if (cand->ai[ai->unk4].unk4 < best->ai[ai->unk4].unk4) {
                    best = cand;
                    ai->unk10 = tmp;
                }
            }
            fn_1_ABEC(ai, best, &ai->unk10);
            ai->unk28 = 250.0f;
            ai->unk40 = 0;
            ai->unk2C = -1;
            ai->unk2E = -1;
            timer = 15;
            break;
        }
        case 3: {
            s32 res;
            s32 cnt;
            s32 target;
            s32 flagsA;
            s32 flagsB;
            s32 i;
            s32 n;

            n = 0;
            for (i = 0; i <= 3; i++) {
                if (i != ai->player->actor->param) {
                    cnt = fn_1_854(i);
                    states3[n] = fn_1_9EC(lbl_1_bss_324[i]);
                    switch (states3[n]) {
                        case 1:
                            target = fn_1_174(5, NULL);
                            break;
                        case 2:
                            target = fn_1_174(7, NULL);
                            break;
                        case 0:
                            flagsA = fn_1_A54(i) & 0x407F;
                            if ((flagsA & 4) != 0) {
                                target = fn_1_174(5, NULL);
                                states3[n] = 3;
                            } else if ((flagsA & 8) != 0) {
                                target = fn_1_174(7, NULL);
                                states3[n] = 4;
                            } else {
                                target = lbl_1_bss_324[i];
                            }
                            break;
                    }
                    if ((lbl_1_data_3D4[ai->unk38].flags & 8) != 0) {
                        fn_1_7828(ai, &target, 1, 8000.0f / (float)(cnt + 1), 400.0f / (float)(cnt + 1));
                    } else {
                        fn_1_7828(ai, &target, 1, 1333.3334f, 66.666664f);
                    }
                    if (cnt != 0) {
                        fn_1_9A4(i, &positions3[n]);
                        nodes3[n] = fn_1_7238(target);
                        if (nodes3[n]) {
                            players3[n] = i;
                            n++;
                        }
                    }
                }
            }
            if ((lbl_1_data_3D4[ai->unk38].flags & 1) != 0) {
                fn_1_7828(ai, &lbl_1_bss_324[4], 4, 10000000.0f, 100.0f);
            }
            if (n == 0) {
                n = 0;
                for (i = 0; i <= 3; i++) {
                    if (i != ai->player->actor->param) {
                        states3[n] = fn_1_9EC(lbl_1_bss_324[i]);
                        fn_1_9A4(i, &positions3[n]);
                        switch (states3[n]) {
                            case 1:
                                nodes3[n] = fn_1_7238(fn_1_174(5, NULL));
                                break;
                            case 2:
                                nodes3[n] = fn_1_7238(fn_1_174(7, NULL));
                                break;
                            case 0:
                                flagsB = fn_1_A54(i) & 0x407F;
                                if ((flagsB & 4) != 0) {
                                    nodes3[n] = fn_1_7238(fn_1_174(5, NULL));
                                    states3[n] = 3;
                                } else if ((flagsB & 8) != 0) {
                                    nodes3[n] = fn_1_7238(fn_1_174(7, NULL));
                                    states3[n] = 4;
                                } else {
                                    nodes3[n] = fn_1_7238(lbl_1_bss_324[i]);
                                }
                                break;
                        }
                        if (nodes3[n]) {
                            players3[n] = i;
                            n++;
                        }
                    }
                }
            }
            res = fn_1_B328(ai, nodes3, positions3, n);
            ai->unk28 = 200.0f;
            ai->unk2E = -1;
            if (res >= 0) {
                ai->unk2C = players3[res];
                ai->unk40 = states3[res];
            } else {
                ai->unk2C = -1;
                ai->unk40 = 0;
            }
            timer = 90;
            break;
        }
        case 1: {
            s32 res;
            s32 flagsC;
            s32 n;
            s32 i;

            n = 0;
            if ((lbl_1_data_3D4[ai->unk38].flags & 8) != 0) {
                for (i = 0; i <= 3; i++) {
                    if (i != ai->player->actor->param) {
                        ids1[n] = lbl_1_bss_324[i];
                        n++;
                    }
                }
                fn_1_7828(ai, ids1, n, 5000.0f, 400.0f);
            }
            if ((lbl_1_data_3D4[ai->unk38].flags & 1) != 0) {
                fn_1_7828(ai, &lbl_1_bss_324[4], 4, 10000000.0f, 100.0f);
            }
            n = 0;
            for (i = 8; i <= 12; i++) {
                if (fn_1_5F4(i, NULL) < 0) {
                    states1[n] = fn_1_9EC(lbl_1_bss_324[i]);
                    switch (states1[n]) {
                        case 1:
                            nodes1[n] = fn_1_7238(fn_1_174(5, &positions1[n]));
                            break;
                        case 2:
                            nodes1[n] = fn_1_7238(fn_1_174(7, &positions1[n]));
                            break;
                        case 0:
                            flagsC = fn_1_A54(i) & 0x407F;
                            if ((flagsC & 4) != 0) {
                                nodes1[n] = fn_1_7238(fn_1_174(5, &positions1[n]));
                                states1[n] = 3;
                            } else if ((flagsC & 8) != 0) {
                                nodes1[n] = fn_1_7238(fn_1_174(7, &positions1[n]));
                                states1[n] = 4;
                            } else {
                                nodes1[n] = fn_1_7238(lbl_1_bss_324[i]);
                                fn_1_5F4(i, &positions1[n]);
                            }
                            break;
                    }
                    players1[n] = i;
                    if (nodes1[n]) {
                        n++;
                    }
                }
            }
            res = fn_1_B328(ai, nodes1, positions1, n);
            ai->unk28 = 100.0f;
            ai->unk2C = -1;
            if (res >= 0) {
                ai->unk40 = states1[res];
                ai->unk2E = players1[res];
            } else {
                ai->unk40 = 0;
                ai->unk2E = -1;
            }
            timer = 30;
            break;
        }
        case 2: {
            s32 playerNo;
            s32 state;
            s32 flagsD;
            NaviNode *goal;
            s32 cnt;
            s32 i;

            fn_1_8AC(&playerNo, &ai->unk10);
            state = fn_1_9EC(lbl_1_bss_324[playerNo]);
            switch (state) {
                case 1:
                    goal = fn_1_7238(fn_1_174(5, &ai->unk10));
                    break;
                case 2:
                    goal = fn_1_7238(fn_1_174(7, &ai->unk10));
                    break;
                case 0:
                    flagsD = fn_1_A54(playerNo) & 0x407F;
                    if ((flagsD & 4) != 0) {
                        goal = fn_1_7238(fn_1_174(5, &ai->unk10));
                        state = 3;
                    } else if ((flagsD & 8) != 0) {
                        goal = fn_1_7238(fn_1_174(7, &ai->unk10));
                        state = 4;
                    } else {
                        goal = fn_1_7238(lbl_1_bss_324[playerNo]);
                    }
                    break;
            }
            cnt = 0;
            for (i = 0; i <= 3; i++) {
                if (i != ai->player->actor->param && i != playerNo) {
                    ids2[cnt] = lbl_1_bss_324[i];
                    cnt++;
                }
            }
            if (cnt != 0 && (lbl_1_data_3D4[ai->unk38].flags & 8) != 0) {
                fn_1_7828(ai, ids2, cnt, 2000.0f, 300.0f);
            }
            if ((lbl_1_data_3D4[ai->unk38].flags & 1) != 0) {
                fn_1_7828(ai, &lbl_1_bss_324[4], 4, 10000000.0f, 100.0f);
            }
            fn_1_ABEC(ai, goal, &ai->unk10);
            ai->unk28 = 300.0f;
            ai->unk2C = playerNo;
            ai->unk2E = -1;
            ai->unk40 = state;
            timer = 15;
            break;
        }
    }
    ai->unk30 = timer;
    ai->unk32 = timer;
    return 0;
}

void fn_1_AB24(M576AiWork *ai, Vec *pos)
{
    Vec *tmp;

    ai->unk8[ai->unkC] = *pos;
    ai->unkC++;
    if (ai->unkE == ai->unkC) {
        ai->unkE += 10;
        tmp = HuMemDirectMallocNum(HEAP_MODEL, ai->unkE * sizeof(Vec), 0x10000000);
        memcpy(tmp, ai->unk8, ai->unkC * sizeof(Vec));
        HuMemDirectFree(ai->unk8);
        ai->unk8 = tmp;
    }
}

void fn_1_ABEC(M576AiWork *ai, NaviNode *goal, Vec *goalPos)
{
    Vec pos;
    NaviNode *start;
    s32 edge;
    s32 i;
    NaviNode *cur;
    float best;
    float sq;

    fn_1_70E8(ai);
    start = fn_1_7238(lbl_1_bss_324[ai->player->actor->param]);
    if (start) {
        NaviNode *node;
        s32 done;

        start->ai[ai->unk4].flags |= 3;
        start->ai[ai->unk4].heur = 0.0f;
        start->ai[ai->unk4].cost = 0.0f;
        edge = -1;
        for (i = 0; i < 3; i++) {
            if (!start->link[i]) {
                edge = i;
                break;
            }
            MgActorPosGet((MGACTOR *)ai, &pos); // ORIGINAL BUG: passes the AI work instead of ai->player->actor
            PSVECSubtract(&start->mid[i], &pos, &pos);
            sq = PSVECSquareMag(&pos);
            if (edge < 0 || best > sq) {
                best = sq;
                edge = i;
            }
        }
        if (edge < 0) {
            edge = 0;
        }
        start->ai[ai->unk4].edge = edge;
        fn_1_751C(start, ai->unk4);
        done = 0;
        while (lbl_1_bss_310 >= 0 && done == 0) {
            node = (NaviNode *)fn_1_778C();
            if (node == goal) {
                done = 1;
            } else {
                fn_1_7F44(node, ai->unk4, goalPos);
            }
        }
        if (done != 0) {
            ai->unkC = 0;
            cur = goal;
            while (start != cur) {
                NaviAi *rec;
                s32 e;

                rec = &cur->ai[ai->unk4];
                e = rec->edge;
                fn_1_AB24(ai, &cur->mid[e]);
                cur = cur->link[e];
            }
            ai->unkC--;
        }
    }
}

s32 fn_1_B328(M576AiWork *ai, NaviNode **goals, Vec *goalPos, s32 n)
{
    Vec pos;
    NaviNode *found;
    s32 edge;
    s32 i;
    float best;
    float sq;
    s32 done;
    NaviNode *cur;
    NaviNode *node;
    NaviAi *rec;
    NaviNode *start;
    s32 e;

    fn_1_70E8(ai);
    start = fn_1_7238(lbl_1_bss_324[ai->player->actor->param]);
    if (!start) {
        return -1;
    }
    start->ai[ai->unk4].flags |= 3;
    start->ai[ai->unk4].heur = 0.0f;
    start->ai[ai->unk4].cost = 0.0f;
    edge = -1;
    for (i = 0; i < 3; i++) {
        if (!start->link[i]) {
            edge = i;
            break;
        }
        MgActorPosGet((MGACTOR *)ai, &pos); // ORIGINAL BUG: passes the AI work instead of ai->player->actor
        PSVECSubtract(&start->mid[i], &pos, &pos);
        sq = PSVECSquareMag(&pos);
        if (edge < 0 || best > sq) {
            best = sq;
            edge = i;
        }
    }
    if (edge < 0) {
        edge = 0;
    }
    start->ai[ai->unk4].edge = edge;
    fn_1_751C(start, ai->unk4);
    done = 0;
    edge = -1;
    while (lbl_1_bss_310 >= 0 && done == 0) {
        node = (NaviNode *)fn_1_778C();
        i = n;
        while (i-- != 0) {
            if (node == goals[i]) {
                ai->unk10 = goalPos[i];
                found = goals[i];
                done = 1;
                edge = i;
            }
        }
        if (done == 0) {
            fn_1_7F44(node, ai->unk4, NULL);
        }
    }
    if (done == 0) {
        return -1;
    }
    ai->unkC = 0;
    cur = found;
    while (start != cur) {
        rec = &cur->ai[ai->unk4];
        e = rec->edge;
        fn_1_AB24(ai, &cur->mid[e]);
        cur = cur->link[e];
    }
    ai->unkC--;
    return edge;
}

void fn_1_BAD8(M576AiWork *ai, s32 mode)
{
    ai->player->work[0] = (s16)mode;
    ai->player->work[1] = 0;
}

void fn_1_BAF4(s32 idx, s32 val)
{
    lbl_1_bss_324[idx] = val;
}

s32 fn_1_BB0C(M576AiWork *ai, s32 playerNo, float radSq)
{
    Vec target;
    Vec d;
    Vec pos;
    float sq;

    MgActorPosGet(ai->player->actor, &pos);
    fn_1_9A4(playerNo, &target);
    PSVECSubtract(&target, &pos, &d);
    if (fabsf(d.y) > 230.0f) {
        return 0;
    }
    d.y = 0.0f;
    sq = PSVECSquareMag(&d);
    if (sq < radSq) {
        ai->player->work[0] = 1;
        ai->player->work[1] = 0;
        fn_1_9A4(playerNo, &target);
        ai->unk10 = target;
        ai->unk2C = playerNo;
        ai->unk30 = 15;
        ai->unk32 = ai->unk30;
        return 1;
    }
    return 0;
}

s32 fn_1_BC74(M576AiWork *ai, Vec *pos, float radius)
{
    Vec d;
    float distSq;

    if (MgPlayerVecChase(ai->player, pos, 10.0f, radius)) {
        return 1;
    }
    if (ai->unk32 - ai->unk30 > 5) {
        PSVECSubtract(&ai->unk1C, &ai->player->actor->pos, &d);
        d.y = 0.0f;
        distSq = PSVECSquareMag(&d);
        if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && !MgPlayerModeAttrCheck(ai->player, 0x10)
            && ((ai->player->actor->colGroundAttr & 0xBF80) != 0 || distSq < 7.1111116f)) {
            MgPlayerModeLandSet(ai->player, 1);
        }
    }
    return 0;
}

s32 fn_1_BD94(M576AiWork *ai)
{
    Vec v;
    Vec pos;
    Vec d;
    Vec target;
    s32 ret;
    s32 flag;

    if ((&lbl_1_data_3D4[ai->unk38].grid[frandmod(10)])[10] != 0) {
        ret = 5;
        ai->unk30 = lbl_1_data_3D4[ai->unk38].unk28;
    } else {
        switch (fn_1_869C(ai)) {
            case 0:
                ai->unkC--;
                ret = 0;
                break;
            case 1:
                fn_1_174(12, &v);
                goto common;
            case 2:
                fn_1_174(13, &v);
                goto common;
            case 3:
                fn_1_174(12, &v);
                goto common;
            case 4:
                fn_1_174(13, &v);
            common:
                flag = 1;
                switch (ai->unk3C) {
                    case 1:
                        if (!MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                            if (ai->unk2E >= 0) {
                                if (lbl_1_bss_324[ai->unk2E] >= 0) {
                                    fn_1_5F4(ai->unk2E, &ai->unk10);
                                    flag = 0;
                                }
                            } else if (fn_1_668(&ai->player, &ai->unk10, NULL)) {
                                flag = 0;
                            }
                            ret = 0;
                            ai->unk40 = 0;
                            ai->unkC = -1;
                            ai->unk30 = 20;
                        }
                        break;
                    case 2:
                    case 3:
                        if (ai->unk2C >= 0) {
                            if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                                flag = 0;
                            }
                        }
                        break;
                }
                if (flag) {
                    ret = 0;
                    ai->unk40 = 0;
                    ai->unkC = -1;
                    ai->unk10 = v;
                    ai->unk30 = 10;
                }
                break;
        }
        ai->unk32 = (s16)((float)ai->unk32 * lbl_1_data_3D4[ai->unk38].unk20);
    }
    ai->unk32 = ai->unk30;
    return ret;
}

void fn_1_C16C(s32 mdlId)
{
    s32 i;

    _NaviMapInit(mdlId);
    lbl_1_bss_358 = 0;
    memset(lbl_1_bss_324, 0, sizeof(lbl_1_bss_324));
    i = 13;
    while (i-- != 0) {
        lbl_1_bss_324[i] = -1;
    }
}

M576AiWork *fn_1_C1EC(MGPLAYER *player)
{
    M576AiWork *ai;

    if (lbl_1_bss_358 >= 4) {
        return NULL;
    }
    ai = &lbl_1_bss_35C[lbl_1_bss_358];
    ai->player = player;
    MgPlayerAttrSet(ai->player, 1);
    ai->unk4 = lbl_1_bss_358;
    ai->unkC = 0;
    ai->unkE = 30;
    ai->unk8 = HuMemDirectMallocNum(HEAP_MODEL, ai->unkE * sizeof(Vec), 0x10000000);
    ai->unk3C = 1;
    ai->unk2E = -1;
    ai->unk2C = -1;
    ai->unk30 = 0;
    ai->unk32 = 0;
    ai->unk34 = 0;
    ai->unk36 = 0;
    ai->unk38 = GwPlayerConf[player->playerNo].dif;
    lbl_1_bss_358++;
    return ai;
}

void fn_1_C31C(M576AiWork *ai)
{
    Vec pos;
    Vec d;
    Vec target;
    float rad;
    s32 i;
    s32 n;

    if (ai->unk34 > 0) {
        ai->unk34--;
    } else {
        for (i = 0; i <= 3; i++) {
            if (i != ai->player->actor->param && fn_1_424(i) == 0) {
                n = fn_1_854(i);
                if (ai->unk3C == 4) {
                    rad = 160.0f;
                } else if (n >= 3) {
                    rad = 280.0f;
                } else {
                    rad = 100.0f + 60.0f * (float)n;
                }
                rad = rad * rad;
                if (fn_1_BB0C(ai, i, rad)) {
                    break;
                }
            }
        }
        ai->unk34 = lbl_1_data_3D4[ai->unk38].unk2C + (float)frandmod(20) - 10.0f;
    }
    if (ai->unk30 > 0) {
        ai->unk30--;
    } else {
        switch (fn_1_BD94(ai)) {
            case 0:
                ai->player->work[0] = 2;
                ai->player->work[1] = 0;
                break;
            case 3:
                ai->player->work[0] = 5;
                ai->player->work[1] = 0;
                break;
            case 4:
                ai->player->work[0] = 6;
                ai->player->work[1] = 0;
                break;
            case 5:
                ai->player->work[0] = 0;
                ai->player->work[1] = 0;
                break;
        }
    }
    lbl_1_data_3B0[ai->player->work[0]](ai);
    ai->unk1C = ai->player->actor->pos;
}

static void fn_1_C6E4(M576AiWork *ai)
{
}

static void fn_1_C6E8(M576AiWork *ai)
{
    Vec target;
    Vec d;
    Vec pos;
    Vec d2;
    float sq;
    float thr;
    float sq2;
    s32 ok;
    s32 flag;

    fn_1_9A4(ai->unk2C, &target);
    if (!MgPlayerVecChase(ai->player, &target, 10.0f, 150.0f) && ai->unk32 - ai->unk30 > 5) {
        PSVECSubtract(&ai->unk1C, &ai->player->actor->pos, &d2);
        d2.y = 0.0f;
        sq2 = PSVECSquareMag(&d2);
        if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && !MgPlayerModeAttrCheck(ai->player, 0x10)
            && ((ai->player->actor->colGroundAttr & 0xBF80) != 0 || sq2 < 7.1111116f)) {
            MgPlayerModeLandSet(ai->player, 1);
        }
    }
    if (ai->unk36 > 0) {
        ai->unk36--;
        return;
    }
    if (ai->unk3C != 2 && ai->unk3C != 3 && fn_1_424(ai->unk2C) != 0) {
        ai->unk30 = 0;
        return;
    }
    MgActorPosGet(ai->player->actor, &pos);
    PSVECSubtract(&target, &pos, &d);
    if (fabsf(d.y) > 230.0f) {
        ai->unk30 = 0;
        return;
    }
    flag = 0;
    if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && fabsf(d.y) > 150.0f) {
        flag = 1;
    }
    ok = !flag;
    if (ok) {
        thr = 150.0f;
    } else {
        thr = 10.0f;
    }
    d.y = 0.0f;
    sq = PSVECSquareMag(&d);
    if (ok && sq < 28900.0f) {
        if ((&lbl_1_data_3D4[ai->unk38].grid[frandmod(10)])[0] != 0) {
            MgPlayerVecChase(ai->player, &target, 0.0f, 0.01f);
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && !MgPlayerModeAttrCheck(ai->player, 0x10)) {
                MgPlayerModeLandSet(ai->player, 3);
            } else if (ai->player->actor->velY < ai->player->actor->gravity) {
                if ((lbl_1_data_3D4[ai->unk38].flags & 4) != 0 && (&lbl_1_data_3D4[ai->unk38].grid[frandmod(10)])[20] != 0 && sq < 14400.0f) {
                    MgPlayerModeLandSet(ai->player, 5);
                }
                if ((lbl_1_data_3D4[ai->unk38].flags & 2) != 0) {
                    MgPlayerModeLandSet(ai->player, 4);
                }
            }
        }
        ai->unk36 = lbl_1_data_3D4[ai->unk38].unk24;
    }
}

static void fn_1_CB9C(M576AiWork *ai)
{
    Vec t;
    Vec d;
    float rad;
    s32 mode;

    if (ai->unkC < 0) {
        t = ai->unk10;
    } else {
        t = ai->unk8[ai->unkC];
        PSVECSubtract(&t, &ai->player->actor->pos, &d);
        d.y = 0.0f;
        if (PSVECSquareMag(&d) < ai->unk28) {
            if (ai->unkC < 0) {
                t = ai->unk10;
            } else {
                ai->unkC--;
#ifdef TARGET_PC /* the last point of the way is done: the goal itself, as from the next step on (it was read in front of the block for one step) */
                if (ai->unkC < 0) {
                    t = ai->unk10;
                } else
#endif
                t = ai->unk8[ai->unkC];
            }
        }
    }
    switch (ai->unk40) {
        case 0:
            rad = 10.0f;
            if (ai->unkC < 2) {
                switch (ai->unk3C) {
                    case 2:
                    case 3:
                        rad = 150.0f;
                        break;
                }
            }
            if (fn_1_BC74(ai, &t, rad)) {
                ai->unkC--;
            }
            break;
        case 1:
            mode = 3;
            goto B34;
        case 2:
            mode = 4;
            goto B34;
        case 3:
            mode = 7;
            goto B34;
        case 4:
            mode = 8;
        B34:
            if (ai->unkC >= 0) {
                if (fn_1_BC74(ai, &t, 10.0f)) {
                    ai->unkC--;
                }
                break;
            }
            if (fn_1_BC74(ai, &t, 10.0f)) {
                ai->player->work[0] = mode;
                ai->player->work[1] = 0;
                ai->unk41 = 0;
                return;
            }
            break;
    }
    if (ai->unk2C >= 0 && ai->unkC < 2) {
        fn_1_BB0C(ai, ai->unk2C, 90000.0f);
    }
}

static void fn_1_D1D8(M576AiWork *ai)
{
    Vec d0;
    Vec v;
    Vec pos;
    Vec d;
    Vec target;
    s32 flag;

    flag = 0;
    switch (ai->unk3C) {
        case 2:
        case 3:
            if (ai->unk2C >= 0) {
                if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                    flag = 1;
                }
            }
            break;
        case 1:
            if (ai->unk2E >= 0 && fn_1_5F4(ai->unk2E, NULL) >= 0) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        ai->unk30 = 0;
        ai->unk41 = 0;
        return;
    }
    switch (ai->unk41) {
        case 0:
            fn_1_174(9, &ai->unk10);
            ai->unk41 = 1;
            PSVECSubtract(&ai->unk10, &ai->player->actor->pos, &d0);
            d0.y = 0.0f;
            if (PSVECSquareMag(&d0) < 100.0f) {
                ai->unk41 = 3;
                return;
            }
        case 1:
            ai->unk30 = 1;
            fn_1_1BC(&v);
            if (!(v.y > 500.0f) && (ai->player->mode == 1 || MgPlayerModeLandSet(ai->player, 1))) {
                ai->unk41 = 2;
                return;
            }
            break;
        case 2:
            ai->unk30 = 2;
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                ai->unk41 = 3;
                return;
            }
            break;
        case 3:
            ai->unk30 = 2;
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && ai->player->mode == 0) {
                ai->player->work[0] = 5;
                ai->player->work[1] = 0;
                ai->unk41 = 0;
            }
            break;
    }
}

static void fn_1_D54C(M576AiWork *ai)
{
    Vec d0;
    Vec v;
    Vec pos;
    Vec d;
    Vec target;
    s32 flag;

    flag = 0;
    switch (ai->unk3C) {
        case 2:
        case 3:
            if (ai->unk2C >= 0) {
                if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                    flag = 1;
                }
            }
            break;
        case 1:
            if (ai->unk2E >= 0 && fn_1_5F4(ai->unk2E, NULL) >= 0) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        ai->unk30 = 0;
        ai->unk41 = 0;
        return;
    }
    switch (ai->unk41) {
        case 0:
            fn_1_174(10, &ai->unk10);
            ai->unk41 = 1;
            PSVECSubtract(&ai->unk10, &ai->player->actor->pos, &d0);
            d0.y = 0.0f;
            if (PSVECSquareMag(&d0) < 100.0f) {
                ai->unk41 = 3;
                return;
            }
        case 1:
            ai->unk30 = 1;
            if (fn_1_234(&v) && !(v.x > 450.0f) && !(v.x < 380.0f) && (ai->player->mode == 1 || MgPlayerModeLandSet(ai->player, 1))) {
                ai->unk41 = 2;
                return;
            }
            break;
        case 2:
            ai->unk30 = 1;
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                ai->unk41 = 3;
                return;
            }
            break;
        case 3:
            ai->unk30 = 1;
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && ai->player->mode == 0) {
                ai->player->work[0] = 6;
                ai->player->work[1] = 0;
                ai->unk41 = 0;
            }
            break;
    }
}

static void fn_1_D8E0(M576AiWork *ai)
{
    Vec pos;
    Vec d;
    Vec target;
    s32 flag;

    flag = 0;
    switch (ai->unk3C) {
        case 2:
        case 3:
            if (ai->unk2C >= 0) {
                if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                    flag = 1;
                }
            }
            break;
        case 1:
            if (ai->unk2E >= 0 && fn_1_5F4(ai->unk2E, NULL) >= 0) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        ai->unk30 = 0;
        ai->unk41 = 0;
        return;
    }
    switch (ai->unk41) {
        case 0:
            if ((ai->player->actor->colGroundAttr & 4) == 0) {
                return;
            }
            fn_1_174(6, &ai->unk10);
            ai->unk41 = 1;
        case 1:
            if ((ai->player->actor->colGroundAttr & 4) == 0) {
                return;
            }
            if (ai->player->mode == 1 || MgPlayerModeLandSet(ai->player, 1)) {
                ai->unk41 = 2;
            }
            break;
        case 2:
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 100.0f)) {
                ai->unk41 = 3;
            }
            break;
        case 3:
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0) {
                ai->unk30 = 0;
                return;
            }
            break;
    }
    ai->unk30 = 1;
}

static void fn_1_DBE0(M576AiWork *ai)
{
    Vec pos;
    Vec d;
    Vec target;
    s32 flag;

    flag = 0;
    switch (ai->unk3C) {
        case 2:
        case 3:
            if (ai->unk2C >= 0) {
                if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                    flag = 1;
                }
            }
            break;
        case 1:
            if (ai->unk2E >= 0 && fn_1_5F4(ai->unk2E, NULL) >= 0) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        ai->unk30 = 0;
        ai->unk41 = 0;
        return;
    }
    switch (ai->unk41) {
        case 0:
            if ((ai->player->actor->colGroundAttr & 8) == 0) {
                return;
            }
            fn_1_174(11, &ai->unk10);
            ai->unk41 = 1;
        case 1:
            if ((ai->player->actor->colGroundAttr & 8) == 0) {
                return;
            }
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                fn_1_174(8, &ai->unk10);
                ai->unk41 = 2;
            }
            break;
        case 2:
            if ((ai->player->actor->colGroundAttr & 8) == 0) {
                return;
            }
            if (ai->player->mode == 1 || MgPlayerModeLandSet(ai->player, 1)) {
                ai->unk41 = 3;
            }
            break;
        case 3:
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 100.0f)) {
                ai->unk41 = 4;
            }
            break;
        case 4:
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0) {
                ai->unk30 = 0;
                return;
            }
            break;
    }
    ai->unk30 = 1;
}

static void fn_1_DF40(M576AiWork *ai)
{
    Vec d0;
    Vec v;
    s32 flag;

    flag = 0;
    switch (ai->unk3C) {
        case 2:
        case 3:
            if (ai->unk2C >= 0) {
                if (lbl_1_bss_324[ai->unk2C] != -1 || fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                    flag = 1;
                }
            }
            break;
        case 1:
            if (ai->unk2E >= 0 && fn_1_5F4(ai->unk2E, NULL) >= 0) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        ai->unk30 = 0;
        ai->unk41 = 0;
        return;
    }
    switch (ai->unk41) {
        case 0:
            fn_1_174(9, &ai->unk10);
            ai->unk41 = 1;
            PSVECSubtract(&ai->unk10, &ai->player->actor->pos, &d0);
            d0.y = 0.0f;
            if (PSVECSquareMag(&d0) < 100.0f) {
                ai->unk41 = 3;
                return;
            }
        case 1:
            ai->unk30 = 1;
            fn_1_1BC(&v);
            if (!(v.y > 500.0f) && (ai->player->mode == 1 || MgPlayerModeLandSet(ai->player, 1))) {
                ai->unk41 = 2;
                return;
            }
            break;
        case 2:
            ai->unk30 = 2;
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                ai->unk41 = 3;
                return;
            }
            break;
        case 3:
            ai->unk30 = 2;
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && ai->player->mode == 0) {
                ai->unk41 = 4;
                return;
            }
            break;
        case 4:
            ai->unk30 = 2;
            switch (ai->unk3C) {
                case 2:
                case 3:
                    if (ai->unk2C >= 0) {
                        fn_1_9A4(ai->unk2C, &ai->unk10);
                        if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                        }
                    }
                    break;
                case 1:
                    if (ai->unk2E >= 0) {
                        fn_1_5F4(ai->unk2E, &ai->unk10);
                    }
                    break;
            }
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                ai->player->work[0] = 5;
                ai->player->work[1] = 0;
                ai->unk41 = 0;
            }
            break;
    }
}

static void fn_1_E494(M576AiWork *ai)
{
    Vec d0;
    Vec v;
    s32 flag;

    flag = 0;
    switch (ai->unk3C) {
        case 2:
        case 3:
            if (ai->unk2C >= 0) {
                if (lbl_1_bss_324[ai->unk2C] != -1 || fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                    flag = 1;
                }
            }
            break;
        case 1:
            if (ai->unk2E >= 0 && fn_1_5F4(ai->unk2E, NULL) >= 0) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        ai->unk30 = 0;
        ai->unk41 = 0;
        return;
    }
    switch (ai->unk41) {
        case 0:
            fn_1_174(10, &ai->unk10);
            ai->unk41 = 1;
            PSVECSubtract(&ai->unk10, &ai->player->actor->pos, &d0);
            d0.y = 0.0f;
            if (PSVECSquareMag(&d0) < 100.0f) {
                ai->unk41 = 3;
                return;
            }
        case 1:
            ai->unk30 = 1;
            if (fn_1_234(&v) && !(v.x > 450.0f) && !(v.x < 380.0f) && (ai->player->mode == 1 || MgPlayerModeLandSet(ai->player, 1))) {
                ai->unk41 = 2;
                return;
            }
            break;
        case 2:
            ai->unk30 = 1;
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                ai->unk41 = 3;
                return;
            }
            break;
        case 3:
            ai->unk30 = 1;
            if ((ai->player->actor->colGroundAttr & 0x407F) != 0 && ai->player->mode == 0) {
                ai->unk41 = 4;
                return;
            }
            break;
        case 4:
            ai->unk30 = 2;
            switch (ai->unk3C) {
                case 2:
                case 3:
                    if (ai->unk2C >= 0) {
                        fn_1_9A4(ai->unk2C, &ai->unk10);
                        if (fn_1_BB0C(ai, ai->unk2C, 90000.0f)) {
                        }
                    }
                    break;
                case 1:
                    if (ai->unk2E >= 0) {
                        fn_1_5F4(ai->unk2E, &ai->unk10);
                    }
                    break;
            }
            if (MgPlayerVecChase(ai->player, &ai->unk10, 10.0f, 10.0f)) {
                ai->player->work[0] = 6;
                ai->player->work[1] = 0;
                ai->unk41 = 0;
            }
            break;
    }
}

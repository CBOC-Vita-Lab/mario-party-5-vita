/* SPDX-License-Identifier: GPL-3.0-or-later
 * Port: cheaper triangle lists for skinned meshes (MP5_MESH_LOD).
 *
 * A skinned mesh is new for the renderer in every picture: every vertex of every list is read, copied and shaded again, once more in the
 * shadow map.  The game's models are far finer than a 5 inch screen shows (a penguin 25 pixels high has 1324 triangles), and many of
 * them are stored as single triangles, three vertices each.  When such a model is loaded this file makes, from its own faces,
 *   level 0    the same triangles joined to long strips (nothing changes, about half the vertices of a triangle list),
 *   level 1..  fewer triangles: vertices are pulled into a neighbour while the surface (and the texture on it) moves less than a limit,
 *   shadow     the same without regard to texture and normals.
 * Meshes with shape or cluster animation (flags, water) get level 0 only: how far they move is not known here.
 * Vertices, normals, skinning and the original lists are not touched: a level is only another list of indices into the same arrays.
 * The work is done once for each different mesh, on a thread that only uses idle time (port/runtime/lod_thread.c), from copies of the
 * model's data; until a mesh is ready its own lists are drawn.  Results stay for later scenes with the same model.
 * At draw time a level is taken only where its error, seen at the model's distance, is under MP5_LOD_PX / 100 pixels (of 544 lines),
 * in the shadow map under MP5_LOD_SHADOW_PX / 100 texels.  Where the mesh is large in the picture (a face can be read) only a third of that.
 * MP5_MESH_LOD: 0 off, 1 strips only, 2 (default) levels, 3 levels for the shadow map only; MP5_LOD_LOG=1 one line a
 * mesh; MP5_LOD_THREAD=0 made in place while loading (default of the host build). */
#ifdef TARGET_PC
#include "game/hu3d.h"
#include "game/hsfformat.h"
#include "game/memory.h"
#include "port/skip_draw.h"
#include "port/hsflod.h"
#include "port/lod_thread.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <time.h>
#include <stddef.h>

extern void host_gx_notify_write_data(const void *p, size_t n); /* from any thread */
#ifdef __vita__
#define LOD_THREAD_DEFAULT 1
#else
#define LOD_THREAD_DEFAULT 0
#endif

#define LOD_MATS 64
#define LOD_HALF 0x380000
#define LOD_MESHES 512
#define LOD_JOBS 256

typedef struct { int v, n, c, t; } CORNER;
typedef struct { int c[3]; int mat; } TRI;              /* mat < 0: gone */

typedef struct {
    const HuVecF *pos; int vtxNum;
    const HuVecF *nrm; int nrmNum;
    const HuVec2f *st; int stNum;
    CORNER *cor; int corNum, corMax; int *hash; int hashMask;
    TRI *tri; int triNum, alive;
    int *weld;                                          /* vertex -> first vertex at the same place on the same bones */
    unsigned *bone, *nrmBone;                           /* which bones hold a vertex / a normal */
    int *nrmId, *stId;                                  /* the first normal / texture coordinate of the same value */
    float *err;                                         /* what a vertex has taken over so far */
    int *adjAt, *adj;                                   /* triangles round a vertex */
    int shadow;
    u8 matFmt[LOD_MATS];                                /* 1 texture coordinate, 2 colour, 4 the position index again at the end */
    float matAlpha[LOD_MATS];
} WORK;

static int s_mode = -1, s_log, s_thread = -1;
static float s_px, s_shadowPx;
static unsigned s_meshes, s_bytes;

static void Init(void)
{
    s_mode = PortCfgInt("MP5_MESH_LOD", 2);
    s_px = PortCfgInt("MP5_LOD_PX", 100) * 0.01f;
    s_shadowPx = PortCfgInt("MP5_LOD_SHADOW_PX", 100) * 0.01f;
    s_log = PortCfgInt("MP5_LOD_LOG", 0);
}

static int CornerId(WORK *w, int v, int n, int c, int t)
{
    unsigned h = (unsigned)v * 2654435761u ^ (unsigned)n * 40503u ^ (unsigned)c * 9176u ^ (unsigned)t * 69069u;
    int i;
    for(h = (h ^ (h >> 15)) & w->hashMask; (i = w->hash[h]) >= 0; h = (h + 1) & w->hashMask) {
        const CORNER *k = &w->cor[i];
        if(k->v == v && k->n == n && k->c == c && k->t == t) {
            return i;
        }
    }
    i = w->corNum++;
    w->cor[i].v = v; w->cor[i].n = n; w->cor[i].c = c; w->cor[i].t = t;
    w->hash[h] = i;
    return i;
}

/* a triangle as the game thread copies it: the indices of its corners */
typedef struct { HSFFACEINDEX i[3]; s16 mat; s16 pad; } RAWTRI;

typedef struct {
    RAWTRI *tri; int num;
    int vtxNum, nrmNum, stNum, colNum;
    u8 matFmt[LOD_MATS];
} RAW;

static BOOL AddTri(RAW *r, const HSFFACEINDEX *a, const HSFFACEINDEX *b, const HSFFACEINDEX *c, int mat)
{
    const int fmt = r->matFmt[mat];
    RAWTRI *t = &r->tri[r->num];
    int i;
    if(a->vertex == b->vertex || b->vertex == c->vertex || a->vertex == c->vertex) {
        return TRUE; /* nothing to see */
    }
    t->i[0] = *a; t->i[1] = *b; t->i[2] = *c;
    t->mat = mat; t->pad = 0;
    for(i=0; i<3; i++) {
        HSFFACEINDEX *f = &t->i[i];
        if(!(fmt & 1)) f->st = 0;
        if(!(fmt & 2)) f->color = 0;
        if((u32)(s32)f->vertex >= (u32)r->vtxNum || (u32)(s32)f->normal >= (u32)r->nrmNum || ((fmt & 1) && (u32)(s32)f->st >= (u32)r->stNum)
            || ((fmt & 2) && (u32)(s32)f->color >= (u32)r->colNum)) {
            return FALSE;
        }
    }
    r->num++;
    return TRUE;
}

/* the object's faces in the order the original lists draw them (MDFaceDraw: corners 0, 2, 1, then 3) */
static BOOL ReadFaces(RAW *r, const HSFBUFFER *faces)
{
    const HSFFACE *f = faces->data;
    s32 i, k;
    for(i=0; i<faces->count; i++, f++) {
        const int mat = f->mat & 0xFFF;
        switch(f->type & HSF_FACE_MASK) {
            case HSF_FACE_TRI:
                if(!AddTri(r, &f->index[0], &f->index[2], &f->index[1], mat)) return FALSE;
                break;
            case HSF_FACE_QUAD:
                if(!AddTri(r, &f->index[0], &f->index[2], &f->index[3], mat)) return FALSE;
                if(!AddTri(r, &f->index[0], &f->index[3], &f->index[1], mat)) return FALSE;
                break;
            case HSF_FACE_TRISTRIP: {
                const HSFFACEINDEX *a = &f->index[0], *b = &f->index[2], *c = &f->index[1];
                if(!AddTri(r, a, b, c, mat)) return FALSE;
                for(k=0; k<(s32)f->strip.count; k++) {
                    a = b; b = c; c = &f->strip.data[k];
                    if(!((k & 1) ? AddTri(r, a, b, c, mat) : AddTri(r, b, a, c, mat))) return FALSE;
                }
                break;
            }
            default:
                return FALSE;
        }
    }
    return TRUE;
}

/* which bones hold a vertex and a normal, as one number (0: none) */
static void ReadBones(const HSFOBJECT *obj, unsigned *bone, u32 vtxNum, unsigned *nrmBone, u32 nrmNum)
{
    u32 i, j, k, l;
    memset(bone, 0, vtxNum * sizeof(unsigned));
    memset(nrmBone, 0, nrmNum * sizeof(unsigned));
#define PUT(m, id) do { \
        for(l=(m)->pos; l<(u32)(m)->pos+(m)->posNum && l<vtxNum; l++) bone[l] = (id); \
        for(l=(m)->normal; l<(u32)(m)->normal+(m)->normalNum && l<nrmNum; l++) nrmBone[l] = (id); \
    } while(0)
    for(i=0; i<obj->mesh.cenvNum; i++) {
        const HSFCENV *c = &obj->mesh.cenv[i];
        for(j=0; j<c->singleCount; j++) {
            PUT(&c->singleData[j], 1 + c->singleData[j].target);
        }
        for(j=0; j<c->dualCount; j++) {
            const HSFCENVDUAL *d = &c->dualData[j];
            for(k=0; k<d->weightNum; k++) {
                PUT(&d->weight[k], 0x20000000u + (d->target1 << 20) + (d->target2 << 12) + (u32)(d->weight[k].weight * 1000.0f));
            }
        }
        for(j=0; j<c->multiCount; j++) {
            PUT(&c->multiData[j], 0x40000000u + (i << 20) + j);
        }
    }
#undef PUT
}

/* id[i] = the first of the entries with the same value (and the same bones) */
static const float *s_cmpVal;
static const unsigned *s_cmpBone;
static int s_cmpDim;
static int CmpVal(const void *a, const void *b)
{
    const int x = *(const int *)a, y = *(const int *)b;
    const float *p = &s_cmpVal[x * s_cmpDim], *q = &s_cmpVal[y * s_cmpDim];
    int i;
    for(i=0; i<s_cmpDim; i++) {
        if(p[i] != q[i]) return p[i] < q[i] ? -1 : 1;
    }
    if(s_cmpBone && s_cmpBone[x] != s_cmpBone[y]) return s_cmpBone[x] < s_cmpBone[y] ? -1 : 1;
    return 0;
}
static int CmpValIdx(const void *a, const void *b)
{
    const int r = CmpVal(a, b);
    return r ? r : *(const int *)a - *(const int *)b;
}

static void SameValue(const void *val, int dim, const unsigned *bone, int num, int *id, int *tmp)
{
    int i;
    for(i=0; i<num; i++) tmp[i] = i;
    s_cmpVal = val; s_cmpDim = dim; s_cmpBone = bone;
    qsort(tmp, num, sizeof(int), CmpValIdx);
    for(i=0; i<num; i++) {
        id[tmp[i]] = i && !CmpVal(&tmp[i-1], &tmp[i]) ? id[tmp[i-1]] : tmp[i];
    }
}

#define PID(w, corner) ((w)->weld[(w)->cor[corner].v])
#define SUB(o, a, b) ((o).x=(a).x-(b).x, (o).y=(a).y-(b).y, (o).z=(a).z-(b).z)
#define DOT(a, b) ((a).x*(b).x + (a).y*(b).y + (a).z*(b).z)
#define CROSS(o, a, b) ((o).x=(a).y*(b).z-(a).z*(b).y, (o).y=(a).z*(b).x-(a).x*(b).z, (o).z=(a).x*(b).y-(a).y*(b).x)

static void Adjacency(WORK *w)
{
    int i, k, n = 0;
    memset(w->adjAt, 0, (w->vtxNum + 2) * sizeof(int));
    for(i=0; i<w->triNum; i++) {
        if(w->tri[i].mat < 0) continue;
        for(k=0; k<3; k++) w->adjAt[PID(w, w->tri[i].c[k]) + 2]++;
    }
    for(i=2; i<w->vtxNum+2; i++) { n += w->adjAt[i]; w->adjAt[i] = n; }
    for(i=0; i<w->triNum; i++) {
        if(w->tri[i].mat < 0) continue;
        for(k=0; k<3; k++) w->adj[w->adjAt[PID(w, w->tri[i].c[k]) + 1]++] = i;
    }
}

/* squared distance of p to the triangle; bc: the nearest point */
static float PointTri(const HuVecF *p, const HuVecF *a, const HuVecF *b, const HuVecF *c, float *bc)
{
    HuVecF ab, ac, ap, bp, cp, d;
    float d1, d2, d3, d4, d5, d6, va, vb, vc, v, s;
    SUB(ab, *b, *a); SUB(ac, *c, *a); SUB(ap, *p, *a);
    d1 = DOT(ab, ap); d2 = DOT(ac, ap);
    v = s = 0.0f;
    if(!(d1 <= 0.0f && d2 <= 0.0f)) {
        SUB(bp, *p, *b); d3 = DOT(ab, bp); d4 = DOT(ac, bp);
        SUB(cp, *p, *c); d5 = DOT(ab, cp); d6 = DOT(ac, cp);
        vc = d1*d4 - d3*d2; vb = d5*d2 - d1*d6; va = d3*d6 - d5*d4;
        if(d3 >= 0.0f && d4 <= d3) { v = 1.0f; }
        else if(d6 >= 0.0f && d5 <= d6) { s = 1.0f; }
        else if(vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) { v = d1 / (d1 - d3); }
        else if(vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) { s = d2 / (d2 - d6); }
        else if(va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) { s = (d4 - d3) / ((d4 - d3) + (d5 - d6)); v = 1.0f - s; }
        else { const float q = va + vb + vc; if(q > 0.0f) { v = vb / q; s = vc / q; } }
    }
    d.x = ap.x - ab.x*v - ac.x*s; d.y = ap.y - ab.y*v - ac.y*s; d.z = ap.z - ab.z*v - ac.z*s;
    bc[0] = 1.0f - v - s; bc[1] = v; bc[2] = s;
    return DOT(d, d);
}

typedef struct { int u, v; float err; } MOVE;
static int CmpMove(const void *a, const void *b)
{
    const MOVE *x = a, *y = b;
    return x->err < y->err ? -1 : x->err > y->err ? 1 : x->u - y->u;
}

/* the corner at `v` that takes over from corner cu, -1: none (the texture is cut there) */
static int MapCorner(const WORK *w, int u, int v, int cu, int mat)
{
    int i, a, b, best = -1;
    for(i=w->adjAt[u]; i<w->adjAt[u+1]; i++) {
        const TRI *t = &w->tri[w->adj[i]];
        for(b=0; b<3 && PID(w, t->c[b]) != v; b++);
        if(b == 3) continue;
        for(a=0; a<3 && PID(w, t->c[a]) != u; a++);
        if(w->shadow) {
            if(w->matFmt[t->mat] == w->matFmt[mat]) return t->c[b];
            continue;
        }
        if(t->mat != mat || w->cor[t->c[a]].t != w->cor[cu].t || w->cor[t->c[a]].c != w->cor[cu].c) continue;
        if(w->cor[t->c[a]].n == w->cor[cu].n) return t->c[b];
        best = t->c[b];
    }
    return best;
}

/* error after moving u to v, < 0: not possible */
static float TryMove(const WORK *w, int u, int v)
{
    const HuVecF *pu = &w->pos[u], *pv = &w->pos[v];
    HuVecF e, e1, n0, n1;
    float best = 1e30f, slide = 0.0f, d;
    int i, k, kept = 0;
    for(i=w->adjAt[u]; i<w->adjAt[u+1]; i++) {
        const TRI *t = &w->tri[w->adj[i]];
        int id[3], at = 0;
        const HuVecF *p[3], *q[3];
        float bc[3], l0, l1;
        for(k=0; k<3; k++) {
            id[k] = PID(w, t->c[k]);
            p[k] = q[k] = &w->pos[id[k]];
            if(id[k] == u) at = k;
        }
        if(id[0] == v || id[1] == v || id[2] == v) continue;
        kept++;
        q[at] = pv;
        SUB(e, *p[1], *p[0]); SUB(e1, *p[2], *p[0]); CROSS(n0, e, e1);
        SUB(e, *q[1], *q[0]); SUB(e1, *q[2], *q[0]); CROSS(n1, e, e1);
        l0 = DOT(n0, n0); l1 = DOT(n1, n1); d = DOT(n0, n1);
        if(l1 <= 0.0f || d <= 0.0f || d*d < 0.2f*l0*l1) return -1.0f; /* turned by more than about 63 degrees */
        k = MapCorner(w, u, v, t->c[at], t->mat);
        if(k < 0) return -1.0f;
        d = PointTri(pu, q[0], q[1], q[2], bc);
        if(d < best) {
            best = d;
            slide = 0.0f;
            if(!w->shadow && (w->matFmt[t->mat] & 1)) {
                int c[3];
                HuVec2f got, was = w->st[w->cor[t->c[at]].t], to = w->st[w->cor[k].t];
                float uv, len;
                for(k=0; k<3; k++) c[k] = t->c[k];
                c[at] = MapCorner(w, u, v, t->c[at], t->mat);
                got.x = got.y = 0.0f;
                for(k=0; k<3; k++) { got.x += bc[k]*w->st[w->cor[c[k]].t].x; got.y += bc[k]*w->st[w->cor[c[k]].t].y; }
                got.x -= was.x; got.y -= was.y; to.x -= was.x; to.y -= was.y;
                uv = to.x*to.x + to.y*to.y;
                SUB(e, *pv, *pu); len = DOT(e, e);
                if(uv > 1e-12f) slide = 0.25f * (got.x*got.x + got.y*got.y) * len / uv;  /* half the way the texture slides */
            }
        }
    }
    if(!kept) return -1.0f; /* the last triangles of a piece stay */
    d = sqrtf(best + slide);
    if(w->bone[u] != w->bone[v]) {
        SUB(e, *pv, *pu);
        d += 0.1f * sqrtf(DOT(e, e)); /* parts that move differently */
    }
    return d + w->err[u];
}

/* squared distance of p to the line from a to b */
static float PointLine(const HuVecF *p, const HuVecF *a, const HuVecF *b)
{
    HuVecF ab, ap;
    float t, l;
    SUB(ab, *b, *a); SUB(ap, *p, *a);
    l = DOT(ab, ab); t = DOT(ab, ap);
    t = l > 0.0f ? t / l : 0.0f;
    if(t < 0.0f) t = 0.0f;
    if(t > 1.0f) t = 1.0f;
    ap.x -= ab.x*t; ap.y -= ab.y*t; ap.z -= ab.z*t;
    return DOT(ap, ap);
}

/* the edge from u to v, held by the triangles s and t: does the picture on it change there (another material, a cut in the texture)? */
static BOOL SeamF(const WORK *w, const TRI *s, const TRI *t, int u, int v)
{
    int i, k;
    if(s->mat != t->mat) return TRUE;
    for(i=0; i<2; i++) {
        const int id = i ? v : u;
        const CORNER *a = NULL, *b = NULL;
        for(k=0; k<3; k++) {
            if(PID(w, s->c[k]) == id) a = &w->cor[s->c[k]];
            if(PID(w, t->c[k]) == id) b = &w->cor[t->c[k]];
        }
        if(!a || !b || a->t != b->t || a->c != b->c) return TRUE;
    }
    return FALSE;
}

#define SEAM 100
/* the best neighbour to move u into (v < 0: none) */
static MOVE BestMove(const WORK *w, int u)
{
    MOVE m = { u, -1, 0.0f };
    int nb[64], cnt[64], n = 0, edge = 0, i, j, k, seam[2];
    const TRI *of[64];
    float bestD = 1e30f;
    for(i=w->adjAt[u]; i<w->adjAt[u+1]; i++) {
        const TRI *t = &w->tri[w->adj[i]];
        for(k=0; k<3; k++) {
            const int v = PID(w, t->c[k]);
            if(v == u) continue;
            for(j=0; j<n && nb[j] != v; j++);
            if(j == n) {
                if(n == 64) return m;
                nb[n] = v;
                of[n] = t;
                cnt[n++] = 0;
            }
            /* 1 an open edge, 2 inside a surface, SEAM, others: three sheets and more */
            if(++cnt[j] == 2 && !w->shadow && SeamF(w, of[j], t, u, v)) cnt[j] = SEAM;
        }
    }
    /* A seam is an edge of the picture: it must not slide over the surface, however flat that is.  Without this the skin round an eye
     * closed over it at no cost. */
    for(j=0; j<n; j++) {
        if(cnt[j] == 2) continue;
        if(edge < 2) seam[edge] = j;
        edge++;
    }
    if(!w->shadow && edge && edge != 2) return m; /* a corner, or the end of a cut */
    for(j=0; j<n; j++) {
        float worst, err;
        HuVecF d, e, e1, nn;
        if(edge && cnt[j] != 1 && cnt[j] != SEAM) continue; /* along an open edge or a seam only (never where three sheets meet) */
        SUB(d, w->pos[nb[j]], w->pos[u]);
        worst = 1e-4f * DOT(d, d);
        for(i=w->adjAt[u]; i<w->adjAt[u+1] && worst < bestD; i++) { /* how far the neighbour is from the planes round u */
            const TRI *t = &w->tri[w->adj[i]];
            const HuVecF *a = &w->pos[PID(w, t->c[0])], *b = &w->pos[PID(w, t->c[1])], *c = &w->pos[PID(w, t->c[2])];
            float l, h;
            SUB(e, *b, *a); SUB(e1, *c, *a); CROSS(nn, e, e1);
            l = DOT(nn, nn); h = DOT(nn, d);
            if(l > 0.0f) {
                h = h*h/l + 1e-4f * DOT(d, d);
                if(h > worst) worst = h;
            }
        }
        if(worst < bestD) {
            err = TryMove(w, u, nb[j]);
            if(err >= 0.0f && edge == 2 && !w->shadow) { /* how far the edge itself moves */
                const float l = sqrtf(PointLine(&w->pos[u], &w->pos[nb[j]], &w->pos[nb[seam[seam[0] == j]]])) + w->err[u];
                if(l > err) err = l;
            }
            if(err >= 0.0f) {
                bestD = worst;
                m.v = nb[j];
                m.err = err;
            }
        }
    }
    return m;
}

/* best, stale: one a vertex; stale: best is to be found again.  Both go on into the next level. */
static void Simplify(WORK *w, float limit, MOVE *best, u8 *stale, MOVE *mv, u8 *lock)
{
    int pass, i, j, k, u, num, done;
    for(pass=0; pass<40; pass++) {
        Adjacency(w);
        num = 0;
        for(u=0; u<w->vtxNum; u++) {
            if(w->adjAt[u] == w->adjAt[u+1]) continue;
            if(stale[u]) {
                stale[u] = 0;
                best[u] = BestMove(w, u);
            }
            if(best[u].v >= 0 && best[u].err <= limit) mv[num++] = best[u];
        }
        if(!num) return;
        qsort(mv, num, sizeof(MOVE), CmpMove);
        memset(lock, 0, w->vtxNum);
        done = 0;
        for(j=0; j<num; j++) {
            int map[64], v = mv[j].v, first, n, ok = 1;
            u = mv[j].u;
            first = w->adjAt[u];
            n = w->adjAt[u+1] - first;
            if(lock[u] || lock[v] || n > 64) continue;
            for(i=0; i<n; i++) {
                const TRI *t = &w->tri[w->adj[first+i]];
                for(k=0; k<2 && PID(w, t->c[k]) != u; k++);
                map[i] = MapCorner(w, u, v, t->c[k], t->mat);
                ok &= map[i] >= 0;
            }
            if(!ok) {
                stale[u] = 1;
                continue;
            }
            for(i=0; i<n; i++) {
                TRI *t = &w->tri[w->adj[first+i]];
                int at = 0, gone = 0;
                for(k=0; k<3; k++) {
                    const int id = PID(w, t->c[k]);
                    lock[id] = 1;
                    if(id == u) at = k;
                    if(id == v) gone = 1;
                }
                if(gone) {
                    t->mat = -1;
                    w->alive--;
                } else {
                    t->c[at] = map[i];
                }
            }
            /* the ring of v changed as well */
            for(i=w->adjAt[v]; i<w->adjAt[v+1]; i++) {
                const TRI *t = &w->tri[w->adj[i]];
                if(t->mat >= 0) {
                    for(k=0; k<3; k++) lock[PID(w, t->c[k])] = 1;
                }
            }
            if(mv[j].err > w->err[v]) w->err[v] = mv[j].err;
            done++;
        }
        for(u=0; u<w->vtxNum; u++) stale[u] |= lock[u];
        if(done * 50 < w->alive && pass > 8) return;
    }
}

/* corners that differ in their normal only become one where the normals are near: longer strips */
static void JoinNormals(WORK *w, int *first)
{
    const HuVecF *nrm = w->nrm;
    int i, k;
    memset(first, 0xFF, w->vtxNum * sizeof(int));
    for(i=0; i<w->triNum; i++) {
        if(w->tri[i].mat < 0) continue;
        for(k=0; k<3; k++) {
            const CORNER *c = &w->cor[w->tri[i].c[k]], *f;
            if(first[c->v] < 0) { first[c->v] = w->tri[i].c[k]; continue; }
            f = &w->cor[first[c->v]];
            if(f->c == c->c && f->t == c->t && DOT(nrm[f->n], nrm[c->n]) > 0.7f) w->tri[i].c[k] = first[c->v];
        }
    }
}

/* ---- strips ---- */
typedef struct { int mat; int first, num; } RUN;        /* one display list: the corners out[first .. first+num) are one strip */

/* neighbours: nb[t*3+k] = the triangle behind the edge k -> k+1 of t, -1: none.  Only edges whose two corners are the same in both. */
static void Neighbours(const WORK *w, const int *key, int *nb, int *next, int *head)
{
    const int mask = w->hashMask;
    int t, k, e;
#define EHASH(a, b) ((((unsigned)(a) * 73856093u) ^ ((unsigned)(b) * 19349663u)) & mask)
    memset(head, 0xFF, (mask + 1) * sizeof(int));
    for(t=w->triNum-1; t>=0; t--) {
        if(w->tri[t].mat < 0) continue;
        for(k=0; k<3; k++) {
            const unsigned h = EHASH(w->tri[t].c[k], w->tri[t].c[(k+1)%3]);
            next[t*3+k] = head[h];
            head[h] = t*3+k;
        }
    }
    for(t=0; t<w->triNum; t++) {
        if(w->tri[t].mat < 0) continue;
        for(k=0; k<3; k++) {
            const int x = w->tri[t].c[(k+1)%3], y = w->tri[t].c[k];
            nb[t*3+k] = -1;
            for(e=head[EHASH(x, y)]; e>=0; e=next[e]) {
                if(w->tri[e/3].c[e%3] == x && w->tri[e/3].c[(e%3+1)%3] == y && key[e/3] == key[t]) { nb[t*3+k] = e/3; break; }
            }
        }
    }
#undef EHASH
}

static inline int EdgeOf(const TRI *t, int a, int b)    /* the edge with these two corners, either way round */
{
    int k;
    for(k=0; k<3; k++) if((t->c[k] == a && t->c[(k+1)%3] == b) || (t->c[k] == b && t->c[(k+1)%3] == a)) return k;
    return -1;
}

/* walks from triangle t, first corner k; writes to out when it is given; returns the number of triangles, *cost: of corners */
static int Walk(const WORK *w, const int *nb, u8 *used, int t, int k, int *out, int *cost, int *path)
{
    int a = w->tri[t].c[k], b = w->tri[t].c[(k+1)%3], c = w->tri[t].c[(k+2)%3], n = 1, o = 0;
    path[0] = t;
    used[t] = 1;
    if(out) { out[0] = a; out[1] = b; }
    o = 2;
    /* invariant: a, b written last, c is t's third corner */
    for(;;) {
        const TRI *q = &w->tri[t];
        int e = EdgeOf(q, b, c), to = e >= 0 ? nb[t*3+e] : -1, d;
        if(to >= 0 && !used[to]) {
            if(out) out[o] = c;
            o++;
            a = b; b = c;
        } else {
            e = EdgeOf(q, a, c); to = e >= 0 ? nb[t*3+e] : -1;
            if(to < 0 || used[to]) {
                if(out) out[o] = c;
                o++;
                break;
            }
            if(out) { out[o] = a; out[o+1] = c; } /* a, b, a, c: goes on over the other edge */
            o += 2;
            b = c;
        }
        q = &w->tri[to];
        for(d=0; d<2 && (q->c[d] == a || q->c[d] == b); d++);
        c = q->c[d];
        t = to;
        used[t] = 1;
        path[n++] = t;
    }
    *cost = o;
    return n;
}

/* key[t]: the display list triangle t belongs to; returns the number of lists (one strip each, joined by empty triangles) */
static int Strips(const WORK *w, const int *key, int *out, int outMax, int *next, int *head, int *nb, int *path, int *stack, u8 *used, RUN *run, int runMax)
{
    int runNum = 0, o = 0, t, k, r, j;
    Neighbours(w, key, nb, next, head);
    memset(used, 0, w->triNum);
    for(t=0; t<w->triNum; t++) if(w->tri[t].mat < 0) used[t] = 1;
    for(r=0; r<w->triNum; r++) {
        int deg, count = 0, top = 0;
        if(used[r]) continue;
        if(runNum == runMax) return -1;
        run[runNum].mat = key[r];
        run[runNum].first = o;
        /* begin where the fewest neighbours are left; the stack holds candidates near the last strip */
        for(;;) {
            int best = -1, bestDeg = 4, bestK = 0, len, cost = 0, scan;
            float bestQ = 0.0f;
            while(top > 0 && best < 0) {
                t = stack[--top];
                if(!used[t] && key[t] == key[r]) best = t;
            }
            if(best < 0) {
                for(scan=r; scan<w->triNum; scan++) {
                    if(used[scan] || key[scan] != key[r]) continue;
                    for(k=deg=0; k<3; k++) deg += nb[scan*3+k] >= 0 && !used[nb[scan*3+k]];
                    if(deg < bestDeg) { bestDeg = deg; best = scan; if(deg <= 1) break; }
                }
            }
            if(best < 0) break;
            for(k=0; k<3; k++) {
                len = Walk(w, nb, used, best, k, NULL, &cost, path);
                for(j=0; j<len; j++) used[path[j]] = 0;
                if((float)len / (cost + 2) > bestQ) { bestQ = (float)len / (cost + 2); bestK = k; }
            }
            if(o + (w->triNum + 8) * 2 > outMax) return -1;
            if(count) {
                out[o] = out[o-1]; o++;
                /* the first triangle must begin at an even place */
                j = w->tri[best].c[bestK];
                out[o++] = j;
                if((o - run[runNum].first) & 1) out[o++] = j;
            }
            len = Walk(w, nb, used, best, bestK, &out[o], &cost, path);
            o += cost;
            count++;
            for(j=0; j<len; j++) {
                for(k=0; k<3; k++) {
                    const int m = nb[path[j]*3+k];
                    if(m < 0 || used[m]) continue;
                    for(t=deg=0; t<3; t++) deg += nb[m*3+t] >= 0 && !used[nb[m*3+t]];
                    if(deg <= 1 && top < w->triNum) stack[top++] = m;
                }
            }
        }
        run[runNum].num = o - run[runNum].first;
        runNum++;
    }
    return runNum;
}

/* ---- the store of finished lists ---- */
typedef struct {
    u64 hash;
    int ready;                          /* 1 when lod can be used */
    HSFLOD lod;
} ENTRY;

typedef struct {
    ENTRY *entry;
    unsigned gen;
    char name[24];
    int vtxNum, nrmNum, stNum, triNum, matNum;
    int stripsF;                        /* level 0 only */
    u8 matFmt[LOD_MATS];
    float matAlpha[LOD_MATS];
    HuVecF *pos, *nrm;
    HuVec2f *st;
    unsigned *bone, *nrmBone;
    RAWTRI *tri;
} JOB;                                  /* one block with everything behind it */

static ENTRY *s_entry;                  /* two halves of LOD_MESHES: at a scene change the older one is emptied when the other is nearly full */
static u8 *s_store;                     /* two halves of LOD_HALF bytes, in the game's memory (HEAP_SPACE, which the game never uses) */
static int s_entryNum;                  /* of the half in use; game thread only */
static unsigned s_gen;                  /* its lowest bit: the half */
static int s_full;                      /* the worker found no more room */
static JOB *s_job[LOD_JOBS];
static unsigned s_jobIn, s_jobOut;      /* game thread / worker */
static unsigned s_storeGen;             /* worker only, like the next */
static u32 s_storeUsed;

static void *StoreTake(u32 size)
{
    size = (size + 31) & ~31u;
    if(s_storeUsed + size > LOD_HALF) return NULL;
    s_storeUsed += size;
    return s_store + (s_storeGen & 1) * LOD_HALF + s_storeUsed - size;
}

static inline u8 *Put16(u8 *p, int v)
{
    p[0] = (u8)(v >> 8);
    p[1] = (u8)v;
    return p + 2;
}

typedef struct { int *key, *out, outMax, *next, *head, *nb, *path, *stack; u8 *used; } ROOM;

static BOOL Emit(WORK *w, HSFLODLEVEL *lv, float err, const ROOM *m)
{
    RUN run[LOD_MATS];
    u8 have[LOD_MATS];
    int i, k, j, bytes = 0, runNum, vtx = 0;
    HSFFACE *face;
    HSFDRAWDATA *draw;
    HSFBUFFER *buf;
    u8 *mem, *dl, *p;

    memset(have, 0, sizeof have);
    for(i=0; i<w->triNum; i++) {
        if(w->tri[i].mat >= 0) have[w->tri[i].mat] = 1;
    }
    for(i=0; i<w->triNum; i++) {
        const int mat = w->tri[i].mat;
        if(mat < 0) continue;
        m->key[i] = mat;
        for(k=0; w->shadow && k<mat; k++) { /* the shadow pass knows no colours and no textures: one list a vertex format */
            if(have[k] && w->matFmt[k] == w->matFmt[mat] && w->matAlpha[k] == w->matAlpha[mat]) {
                m->key[i] = k;
                break;
            }
        }
    }
    runNum = Strips(w, m->key, m->out, m->outMax, m->next, m->head, m->nb, m->path, m->stack, m->used, run, LOD_MATS);
    if(runNum <= 0) return FALSE;
    for(i=0; i<runNum; i++) {
        const int fmt = w->matFmt[run[i].mat];
        if(run[i].num > 0xFFFF) return FALSE;
        vtx += run[i].num;
        bytes += (run[i].num * (4 + ((fmt & 1) ? 2 : 0) + ((fmt & 2) ? 2 : 0) + ((fmt & 4) ? 2 : 0)) + 3 + 31) & ~31;
    }
    bytes += ((sizeof(HSFBUFFER) + 15) & ~15) + ((runNum * sizeof(HSFFACE) + 15) & ~15) + ((runNum * sizeof(HSFDRAWDATA) + 63) & ~31);
    mem = StoreTake(bytes);
    if(!mem) {
        s_full = 1;
        return FALSE;
    }
    memset(mem, 0, bytes);
    s_bytes += bytes;
    buf = (HSFBUFFER *)mem;
    face = (HSFFACE *)(mem + ((sizeof(HSFBUFFER) + 15) & ~15));
    draw = (HSFDRAWDATA *)((u8 *)face + ((runNum * sizeof(HSFFACE) + 15) & ~15));
    dl = (u8 *)(((size_t)(draw + runNum) + 31) & ~(size_t)31);
    buf->count = runNum;
    buf->data = face;
    for(i=0, p=dl; i<runNum; i++) {
        const int fmt = w->matFmt[run[i].mat];
        face[i].type = HSF_FACE_TRISTRIP;
        face[i].mat = run[i].mat;
        draw[i].dlOfs = p - dl;
        draw[i].polyCnt = 1;
        *p++ = 0x98; /* GX_TRIANGLESTRIP | GX_VTXFMT0 */
        p = Put16(p, run[i].num);
        for(j=run[i].first; j<run[i].first+run[i].num; j++) {
            const CORNER *c = &w->cor[m->out[j]];
            p = Put16(p, c->v);
            p = Put16(p, c->n);
            if(fmt & 2) p = Put16(p, c->c);
            if(fmt & 1) p = Put16(p, c->t);
            if(fmt & 4) p = Put16(p, c->v);
        }
        p = dl + ((p - dl + 31) & ~31); /* the rest is 0: GX_NOP */
        draw[i].dlSize = p - dl - draw[i].dlOfs;
    }
    host_gx_notify_write_data(mem, bytes);
    lv->draw = draw; lv->dl = dl; lv->tris = w->alive; lv->vtx = vtx; lv->err = err;
    lv->face = buf;
    return TRUE;
}

static void Build(JOB *q)
{
    /* of the radius; the last two: shadow */
    static const float limit[HSFLOD_LEVELS] = { 0.0f, 0.007f, 0.014f, 0.028f, 0.06f, 0.03f, 0.08f };
    const clock_t t0 = clock();
    static WORK w;
    HSFLOD *lod = &q->entry->lod;
    ROOM m;
    u8 *block, *p, *lock, *stale;
    int i, k, corMax, bits, valMax, total, *tmp;
    MOVE *mv, *best;
    TRI *triSave;
    HuVecF mn, mx;

    memset(&w, 0, sizeof w);
    w.pos = q->pos; w.vtxNum = q->vtxNum;
    w.nrm = q->nrm; w.nrmNum = q->nrmNum;
    w.st = q->st; w.stNum = q->stNum;
    w.bone = q->bone; w.nrmBone = q->nrmBone;
    w.triNum = w.alive = q->triNum;
    memcpy(w.matFmt, q->matFmt, sizeof w.matFmt);
    memcpy(w.matAlpha, q->matAlpha, sizeof w.matAlpha);
    corMax = w.triNum * 3;
    valMax = w.nrmNum > w.vtxNum ? w.nrmNum : w.vtxNum;
    if(w.stNum > valMax) valMax = w.stNum;
    for(bits=8; (1 << bits) < corMax*2; bits++);
    w.hashMask = (1 << bits) - 1;
    m.outMax = w.triNum*7 + 32;
    total = corMax*sizeof(CORNER) + (w.hashMask+1)*2*sizeof(int) + w.triNum*2*sizeof(TRI) + (w.vtxNum*3+2 + valMax + w.nrmNum + w.stNum)*sizeof(int)
        + (w.triNum*12 + m.outMax)*sizeof(int) + w.vtxNum*2*(sizeof(MOVE)+1) + w.triNum + 1024;
    block = p = malloc(total);
    if(!block) return;
#define TAKE(type, n) ((type *)p); p += (((n) * sizeof(type)) + 7) & ~7
    w.cor = TAKE(CORNER, corMax);
    w.hash = TAKE(int, w.hashMask+1);
    m.head = TAKE(int, w.hashMask+1);
    w.tri = TAKE(TRI, w.triNum);
    triSave = TAKE(TRI, w.triNum);
    w.weld = TAKE(int, w.vtxNum);
    w.err = TAKE(float, w.vtxNum);
    w.adjAt = TAKE(int, w.vtxNum+2);
    tmp = TAKE(int, valMax);
    w.nrmId = TAKE(int, w.nrmNum);
    w.stId = TAKE(int, w.stNum);
    w.adj = TAKE(int, w.triNum*3);
    m.next = TAKE(int, w.triNum*3);
    m.nb = TAKE(int, w.triNum*3);
    m.key = TAKE(int, w.triNum);
    m.path = TAKE(int, w.triNum);
    m.stack = TAKE(int, w.triNum);
    m.out = TAKE(int, m.outMax);
    mv = TAKE(MOVE, w.vtxNum);
    best = TAKE(MOVE, w.vtxNum);
    lock = TAKE(u8, w.vtxNum);
    stale = TAKE(u8, w.vtxNum);
    m.used = TAKE(u8, w.triNum);
#undef TAKE
    memset(w.hash, 0xFF, (w.hashMask+1) * sizeof(int));
    SameValue(w.pos, 3, w.bone, w.vtxNum, w.weld, tmp);
    SameValue(w.nrm, 3, w.nrmBone, w.nrmNum, w.nrmId, tmp);
    if(w.stNum) SameValue(w.st, 2, NULL, w.stNum, w.stId, tmp);
    mn = mx = w.pos[q->tri[0].i[0].vertex];
    for(i=0; i<w.triNum; i++) {
        const RAWTRI *t = &q->tri[i];
        for(k=0; k<3; k++) {
            const HuVecF *v = &w.pos[t->i[k].vertex];
            w.tri[i].c[k] = CornerId(&w, t->i[k].vertex, w.nrmId[t->i[k].normal], t->i[k].color, (w.matFmt[t->mat] & 1) ? w.stId[t->i[k].st] : 0);
            if(v->x < mn.x) { mn.x = v->x; }
            if(v->y < mn.y) { mn.y = v->y; }
            if(v->z < mn.z) { mn.z = v->z; }
            if(v->x > mx.x) { mx.x = v->x; }
            if(v->y > mx.y) { mx.y = v->y; }
            if(v->z > mx.z) { mx.z = v->z; }
        }
        w.tri[i].mat = t->mat;
    }
    SUB(mx, mx, mn);
    lod->radius = 0.5f * sqrtf(DOT(mx, mx));
    memcpy(triSave, w.tri, w.triNum * sizeof(TRI));
    memset(w.err, 0, w.vtxNum * sizeof(float));
    memset(stale, 1, w.vtxNum);
    for(i=0; i<HSFLOD_LEVELS; i++) {
        const float lim = limit[i] * lod->radius;
        if((s_mode == 1 || q->stripsF) && i > 0) break;
        if(s_mode == 3 && i > 0 && i < HSFLOD_SHADOW) continue;
        if(i == HSFLOD_SHADOW) {
            memcpy(w.tri, triSave, w.triNum * sizeof(TRI));
            w.alive = w.triNum;
            w.shadow = 1;
            memset(w.err, 0, w.vtxNum * sizeof(float));
            memset(stale, 1, w.vtxNum);
        }
        if(i > 0) {
            const int before = w.alive;
            Simplify(&w, lim, best, stale, mv, lock);
            if(i < HSFLOD_SHADOW) {
                if(w.alive * 10 > before * 9) continue; /* not worth a list: goes on into the next level */
                JoinNormals(&w, tmp);
            }
        }
        if(w.shadow) { /* any corner of the right format will do: one a place makes longer strips */
            memset(tmp, 0xFF, w.vtxNum * sizeof(int));
            for(k=0; k<w.triNum*3; k++) {
                int *c = &w.tri[k/3].c[k%3], id;
                if(w.tri[k/3].mat < 0) continue;
                id = PID(&w, *c);
                if(tmp[id] < 0) {
                    tmp[id] = *c;
                } else if((w.matFmt[w.tri[k/3].mat] & 3) == 0 || q->matNum == 1) {
                    *c = tmp[id];
                }
            }
        }
        if(!Emit(&w, &lod->lv[i], lim, &m)) break;
    }
    free(block);
    s_meshes++;
    if(s_log) {
        static clock_t sum;
        sum += clock() - t0;
        fprintf(stderr, "[lod] %s r %.0f vtx %d tris %d:", q->name, lod->radius, w.vtxNum, w.triNum);
        for(i=0; i<HSFLOD_LEVELS; i++) {
            if(lod->lv[i].face) fprintf(stderr, " %s%d %u/%u/%d", i >= HSFLOD_SHADOW ? "s" : "", i, lod->lv[i].tris, lod->lv[i].vtx, (int)lod->lv[i].face->count);
        }
        fprintf(stderr, " | %u meshes %u KB %.1f ms, sum %.0f ms\n", s_meshes, s_bytes >> 10, (clock() - t0) * 1e3 / CLOCKS_PER_SEC, sum * 1e3 / CLOCKS_PER_SEC);
    }
    if(lod->lv[0].face) __atomic_store_n(&q->entry->ready, 1, __ATOMIC_RELEASE);
}

/* the worker: everything in the queue */
static void Drain(void)
{
    for(;;) {
        const unsigned at = __atomic_load_n(&s_jobOut, __ATOMIC_RELAXED);
        JOB *q;
        if(at == __atomic_load_n(&s_jobIn, __ATOMIC_ACQUIRE)) return;
        q = s_job[at % LOD_JOBS];
        if(s_storeGen != q->gen) {
            s_storeGen = q->gen;
            s_storeUsed = 0;
        }
        if(!__atomic_load_n(&s_full, __ATOMIC_RELAXED)) Build(q);
        free(q);
        __atomic_store_n(&s_jobOut, at + 1, __ATOMIC_RELEASE);
    }
}

/* Hu3DAllKill: no model is left, so nothing points into the store */
void Hu3DLodSceneEnd(void)
{
    if(!s_entry || (!__atomic_load_n(&s_full, __ATOMIC_RELAXED) && s_entryNum < LOD_MESHES - 128)) return;
    if(s_jobIn != __atomic_load_n(&s_jobOut, __ATOMIC_ACQUIRE)) return; /* the worker is busy with this half: at the next scene */
    /* the renderer may still read the last pictures' lists: they are in the half that stays untouched until the next change */
    s_gen++;
    memset(s_entry + (s_gen & 1) * LOD_MESHES, 0, LOD_MESHES * sizeof(ENTRY));
    s_entryNum = 0;
    s_full = 0;
}

static u64 HashOf(u64 h, const void *data, u32 bytes)
{
    const u32 *p = data;
    u32 n = bytes >> 2;
    for(; n; n--, p++) h = (h ^ *p) * 0x100000001B3ull + (h >> 29);
    return h;
}

static BOOL ObjectFits(const HSFOBJECT *obj, const HSFCONSTDATA *info, int matNum, const u8 *matUsed)
{
    int i, k;
    if(!obj->mesh.vertex || !obj->mesh.normal || !obj->mesh.vertex->data || !obj->mesh.normal->data || obj->mesh.vertex->count > 32000 || info->triCnt < (info->bakeF ? 8 : 60)) return FALSE; /* (bakeF: a rig, which has no lists of its own) */
    if((obj->flags & (HSF_MATERIAL_MATHOOK|HSF_MATERIAL_REFLECTMODEL|HSF_MATERIAL_ADDCOL|HSF_MATERIAL_INVCOL|HSF_MATERIAL_BBOARD))
        || (info->attr & (HU3D_CONST_MATHOOK|HU3D_CONST_ALTBLEND|HU3D_CONST_REFLECTMODEL))) return FALSE;
    for(i=0; i<matNum; i++) {
        const HSFMATERIAL *m = &obj->mesh.material[i];
        if(!matUsed[i]) continue;
        for(k=0; k<(int)m->attrNum; k++) {
            if(obj->mesh.attribute[m->attr[k]].nbtTpLvl != 0.0f) return FALSE; /* bump mapping: other lists */
        }
        if(m->attrNum && !obj->mesh.st) return FALSE;
        if(m->vtxMode == 5 && !obj->mesh.color) return FALSE;
    }
    return TRUE;
}

/* for an object whose own lists were just built (hsfdraw.c MDObjMesh); NULL: it keeps them.  The model must have fresh data: skinning
 * overwrites the vertices later.  posIdxF: every vertex of the lists ends with its position index once more. */
struct HsfLod_s *Hu3DLodMake(const HSFDATA *hsf, const HSFOBJECT *obj, const HSFCONSTDATA *info, BOOL posIdxF)
{
    static JOB q; /* the counts; then copied to the front of the block */
    const HSFFACE *f;
    u8 matUsed[LOD_MATS], *block, *p;
    int i, triMax = 0, total;
    ENTRY *e;
    RAW r;
    JOB *job;
    u64 hash;

    if(s_mode < 0) Init();
    if(!s_mode || !obj->mesh.face || (obj->mesh.cenvNum == 0 && obj->mesh.shapeNum == 0 && obj->mesh.clusterNum == 0)) return NULL;
    memset(&q, 0, sizeof q);
    q.stripsF = obj->mesh.shapeNum != 0 || obj->mesh.clusterNum != 0;
    for(i=0, f=obj->mesh.face->data; i<obj->mesh.face->count; i++, f++) {
        const int t = f->type & HSF_FACE_MASK, mat = f->mat & 0xFFF;
        if(mat >= LOD_MATS) return NULL;
        for(; q.matNum <= mat; q.matNum++) matUsed[q.matNum] = 0;
        matUsed[mat] = 1;
        triMax += t == HSF_FACE_TRISTRIP ? 1 + (int)f->strip.count : t == HSF_FACE_QUAD ? 2 : 1;
    }
    if(!ObjectFits(obj, info, q.matNum, matUsed)) return NULL;
    for(i=0; i<q.matNum; i++) {
        const HSFMATERIAL *m = &obj->mesh.material[i];
        if(!matUsed[i]) continue;
        q.matFmt[i] = (m->attrNum ? 1 : 0) | (m->vtxMode == 5 ? 2 : 0) | (posIdxF ? 4 : 0);
        q.matAlpha[i] = m->invAlpha;
    }
    q.vtxNum = obj->mesh.vertex->count;
    q.nrmNum = obj->mesh.normal->count;
    q.stNum = obj->mesh.st && obj->mesh.st->data ? obj->mesh.st->count : 0;
    if(!s_entry) {
        s_entry = calloc(LOD_MESHES * 2, sizeof(ENTRY));
        s_store = HuRestMemGet(HEAP_SPACE) > LOD_HALF * 2 + 4096 ? HuMemDirectMalloc(HEAP_SPACE, LOD_HALF * 2) : NULL;
        if(!s_entry || !s_store) {
            s_mode = 0;
            return NULL;
        }
    }
    total = ((sizeof(JOB) + 15) & ~15) + q.vtxNum*(sizeof(HuVecF) + 4) + q.nrmNum*(sizeof(HuVecF) + 4) + q.stNum*sizeof(HuVec2f) + triMax*sizeof(RAWTRI) + 64;
    block = malloc(total);
    if(!block) return NULL;
    job = (JOB *)block;
    p = block + ((sizeof(JOB) + 15) & ~15);
    q.pos = (HuVecF *)p; p += q.vtxNum * sizeof(HuVecF);
    q.nrm = (HuVecF *)p; p += q.nrmNum * sizeof(HuVecF);
    q.st = (HuVec2f *)p; p += q.stNum * sizeof(HuVec2f);
    q.bone = (unsigned *)p; p += q.vtxNum * 4;
    q.nrmBone = (unsigned *)p; p += q.nrmNum * 4;
    q.tri = (RAWTRI *)p;
    memset(&r, 0, sizeof r);
    r.tri = q.tri; r.vtxNum = q.vtxNum; r.nrmNum = q.nrmNum; r.stNum = q.stNum;
    r.colNum = obj->mesh.color ? obj->mesh.color->count : 0;
    memcpy(r.matFmt, q.matFmt, sizeof r.matFmt);
    if(!ReadFaces(&r, obj->mesh.face) || !r.num) goto no;
    q.triNum = r.num;
    memcpy(q.pos, obj->mesh.vertex->data, q.vtxNum * sizeof(HuVecF));
    if(hsf->cenvNum != 0) {
        memcpy(q.nrm, obj->mesh.normal->data, q.nrmNum * sizeof(HuVecF));
    } else { /* E2VtxSet: three signed bytes */
        const s8 *n = obj->mesh.normal->data;
        for(i=0; i<q.nrmNum; i++, n+=3) {
            q.nrm[i].x = n[0];
            q.nrm[i].y = n[1];
            q.nrm[i].z = n[2];
        }
    }
    if(q.stNum) memcpy(q.st, obj->mesh.st->data, q.stNum * sizeof(HuVec2f));
    ReadBones(obj, q.bone, q.vtxNum, q.nrmBone, q.nrmNum);
    hash = HashOf(0xCBF29CE484222325ull ^ (u64)q.vtxNum << 40 ^ (u64)q.nrmNum << 20 ^ q.triNum, q.pos, (u8 *)(q.tri + q.triNum) - (u8 *)q.pos);
    hash += q.stripsF;
    hash = HashOf(HashOf(hash, q.matFmt, sizeof q.matFmt), q.matAlpha, sizeof q.matAlpha);
    for(i=0, e=s_entry + (s_gen & 1) * LOD_MESHES; i<s_entryNum; i++, e++) {
        if(e->hash == hash) {
            free(block);
            return &e->lod; /* made, or in the queue already */
        }
    }
    if(s_entryNum == LOD_MESHES || __atomic_load_n(&s_full, __ATOMIC_RELAXED)) goto no;
    if(s_jobIn - __atomic_load_n(&s_jobOut, __ATOMIC_ACQUIRE) >= LOD_JOBS) goto no;
    q.entry = e;
    q.gen = s_gen;
    strncpy(q.name, obj->name ? obj->name : "?", sizeof q.name - 1);
    *job = q;
    if(s_thread < 0) s_thread = PortCfgInt("MP5_LOD_THREAD", LOD_THREAD_DEFAULT) && LodThreadStart(Drain);
    e->hash = hash;
    s_entryNum++;
    s_job[s_jobIn % LOD_JOBS] = job;
    __atomic_store_n(&s_jobIn, s_jobIn + 1, __ATOMIC_RELEASE);
    if(s_thread) {
        LodThreadKick();
    } else {
        Drain();
    }
    return &e->lod;
no:
    free(block);
    return NULL;
}

/* are the lists there yet? */
BOOL Hu3DLodReady(const struct HsfLod_s *lod)
{
    return lod && __atomic_load_n(&((const ENTRY *)((const u8 *)lod - offsetof(ENTRY, lod)))->ready, __ATOMIC_ACQUIRE);
}

/* the level for this draw, NULL: the original lists.  at: a place of the mesh in its pose, in the space of drawObj->matrix; lines: pixels of the picture's height; th: tangent of half the field of view;
 * last: the level this object had the last time: a coarser one is taken a little later than it is given up, so that an object that
 * stands at the limit does not change all the time */
const HSFLODLEVEL *Hu3DLodPick(const struct HsfLod_s *lod, const HU3DDRAWOBJ *drawObj, const HuVecF *at, BOOL shadowF, float th, float lines, u8 *last)
{
    const ENTRY *e = (const ENTRY *)((const u8 *)lod - offsetof(ENTRY, lod));
    float scale, z, px;
    int i, best = 0;
    if(!__atomic_load_n(&e->ready, __ATOMIC_ACQUIRE)) return NULL;
    scale = drawObj->scale.x > drawObj->scale.y ? drawObj->scale.x : drawObj->scale.y;
    if(drawObj->scale.z > scale) scale = drawObj->scale.z;
    if(scale < 0.0f) scale = -scale;
    z = -(drawObj->matrix[2][0]*at->x + drawObj->matrix[2][1]*at->y + drawObj->matrix[2][2]*at->z + drawObj->matrix[2][3]) - 1.25f * scale * lod->radius; /* the near side */
    if(z > 1.0f && th > 0.0f && s_mode >= 2) {
        float lim = shadowF ? s_shadowPx : s_px;
        px = scale * lines / (2.0f * th * z);
        if(!shadowF) { /* from the size of a face you can read on, a pixel is too much: noses and mouths go flat */
            float part = 1.0f - (px * lod->radius - 16.0f) * (1.0f / 40.0f);
            lim *= part > 1.0f ? 1.0f : part < 0.35f ? 0.35f : part;
        }
        for(i=shadowF ? HSFLOD_SHADOW : 1; i<(shadowF ? HSFLOD_LEVELS : HSFLOD_SHADOW); i++) {
            const HSFLODLEVEL *lv = &lod->lv[i];
            if(lv->face && lv->err * px <= lim * (i > *last ? 0.85f : 1.0f)) best = i;
        }
    }
    *last = best;
    return &lod->lv[best];
}
#endif

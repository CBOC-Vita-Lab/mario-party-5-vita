/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Skinned HSF meshes on the GPU: see port/hsfskin.h.  The CPU's pass, which this replaces, is SetEnvelopFast in EnvelopeExec.c. */
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "string.h"

#ifdef TARGET_PC
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "game/EnvelopeExec.h"
#include "port/hsfskin.h"
#include "port/skin_thread.h"
#include "port/test_env.h"

extern void host_gx_notify_write_data(const void *p, size_t n);
extern int PortCfgInt(const char *key, int def);
extern void __PortGXSkinBone(uint32_t bone, const float *mtx12);

static int skinMode = -1;  /* bit 0: STILL and RIGID meshes, bit 1: PALETTE */
static int skinVerify;
static int skinFour;       /* MP5_GPU_SKIN_FOUR: percent of a mesh's vertices that may lose their third and fourth weight */

typedef struct {
    s16 b[4];   /* object number, -1 identity */
    float w[4];
    u8 n;
    u8 set;
} BIND;

static struct {
    u32 poses, meshes, sent, bones, handed, left;
    u32 verVerts, verMeshes;
    float verPos, verNrm;
} st;

static int SkinOn(void)
{
    if(skinMode < 0) {
        /* 1: all of it; 0: off; 2: only the meshes that need no new vertex program */
        int v = PortCfgInt("MP5_GPU_SKIN", 1);
        skinMode = v == 0 ? 0 : v == 2 ? 1 : 3;
        skinVerify = PortCfgInt("MP5_GPU_SKIN_VERIFY", 0);
        skinFour = PortCfgInt("MP5_GPU_SKIN_FOUR", 3);
    }
    return skinMode;
}

static void BindAdd(BIND *d, s32 b, float w)
{
    int i, lo = 0;
    if(!(w > 0.00001f)) {
        return;
    }
    for(i=0; i<d->n; i++) {
        if(d->b[i] == b) {
            d->w[i] += w;
            return;
        }
        if(d->w[i] < d->w[lo]) {
            lo = i;
        }
    }
    if(d->n < 4) {
        lo = d->n++;
    } else if(d->w[lo] >= w) {
        return; /* a fifth weight: the four largest stay */
    }
    d->b[lo] = b;
    d->w[lo] = w;
}

static void BindDone(BIND *d)
{
    float s = 0.0f;
    int i, j;
    for(i=0; i<d->n; i++) {
        s += d->w[i];
    }
    if(!(s > 0.0f)) {
        d->n = 1;
        d->b[0] = -1;
        d->w[0] = 1.0f;
        return;
    }
    for(i=0; i<d->n; i++) {
        d->w[i] /= s;
    }
    for(i=1; i<d->n; i++) { /* largest first */
        for(j=i; j>0 && d->w[j] > d->w[j-1]; j--) {
            float w = d->w[j];
            s16 b = d->b[j];
            d->w[j] = d->w[j-1]; d->b[j] = d->b[j-1];
            d->w[j-1] = w; d->b[j-1] = b;
        }
    }
    /* the packed form holds the 2nd..4th weight in 255ths: what rounds to nothing goes */
    while(d->n > 2 && d->w[d->n-1] < 0.5f/255.0f) {
        d->n--;
    }
}

static void BindRange(BIND *v, u8 *nrmSet, s32 vn, s32 nn, s32 pos, s32 posNum, s32 nrm, s32 nrmNum, const BIND *src)
{
    s32 i;
    for(i=pos; i<pos+posNum && i<vn; i++) {
        v[i] = *src;
        v[i].set = 1;
    }
    for(i=nrm; i<nrm+nrmNum && i<nn; i++) {
        nrmSet[i] = 1;
    }
}

/* what every position hangs on: SetEnvelopFast's loops */
static void BindRead(HSFOBJECT *obj, s32 objNum, BIND *v, u8 *nrmSet, s32 vn, s32 nn, BOOL *bad)
{
    HSFCENV *c = obj->mesh.cenv;
    u32 k;
    s32 i, j;
    BIND b;

    for(k=0; k<obj->mesh.cenvNum; k++, c++) {
        HSFCENVSINGLE *s = c->singleData;
        HSFCENVDUAL *d = c->dualData;
        HSFCENVMULTI *m = c->multiData;
        for(i=0; i<(s32)c->singleCount; i++, s++) {
            memset(&b, 0, sizeof b);
            BindAdd(&b, s->target, 1.0f);
            *bad |= s->target >= (u32)objNum;
            BindRange(v, nrmSet, vn, nn, s->pos, s->posNum, s->normal, s->posNum == 1 ? 1 : s->normalNum, &b);
        }
        for(i=0; i<(s32)c->dualCount; i++, d++) {
            HSFCENVDUALWEIGHT *w = d->weight;
            *bad |= d->target1 >= (u32)objNum || d->target2 >= (u32)objNum;
            for(j=0; j<(s32)d->weightNum; j++, w++) {
                memset(&b, 0, sizeof b);
                *bad |= !(w->weight >= -0.001f && w->weight <= 1.001f);
                BindAdd(&b, d->target1, w->weight);
                BindAdd(&b, d->target2, 1.0f-w->weight);
                BindDone(&b);
                BindRange(v, nrmSet, vn, nn, w->pos, w->posNum, w->normal, w->normalNum, &b);
            }
        }
        for(i=0; i<(s32)c->multiCount; i++, m++) {
            HSFCENVMULTIWEIGHT *w = m->weight;
            float rest = 1.0f;
            memset(&b, 0, sizeof b);
            for(j=0; j<(s32)m->weightNum; j++, w++) {
                *bad |= w->target >= (u32)objNum || !(w->value >= -0.001f && w->value <= 1.001f);
                BindAdd(&b, w->target, w->value);
                rest -= w->value;
            }
            *bad |= rest < -0.01f;
            if(rest > 0.002f) {
                BindAdd(&b, -1, rest); /* the pass leaves that share of the vertex where it is */
            }
            BindDone(&b);
            BindRange(v, nrmSet, vn, nn, m->pos, 1, m->normal, 1, &b);
        }
        for(i=c->vtxCount; i<(s32)(c->vtxCount+c->copyCount) && i<vn; i++) {
            memset(&v[i], 0, sizeof v[i]);
        }
    }
}

/* one set of lists again, each vertex with one more u16 at its end: TEX7's index, the position's own */
static void *ListsWiden(HSFOBJECT *obj, const void *dlBuf, HSFDRAWDATA *draw, HSFFACE *faces, int faceNum, u32 mallocNo)
{
    int pass, i, d;
    u8 *out = NULL, *q = NULL;
    u32 size = 0;

    for(pass=0; pass<2; pass++) {
        size = 0;
        for(i=d=0; i<faceNum; d++) {
            HSFFACE *f = &faces[i];
            const HSFMATERIAL *mat = &obj->mesh.material[f->mat & 0xFFF];
            const u8 *src = (const u8 *)dlBuf+draw[d].dlOfs, *p = src+3;
            u32 step = 4+(mat->vtxMode == 5 ? 2 : 0)+(mat->attrNum != 0 ? 2 : 0);
            u32 n = (src[1] << 8) | src[2], len = (3+n*(step+2)+31) & ~31u, k;
            if(pass == 0) {
                /* one primitive and nothing after it but padding, or this is not a list as MDFaceDraw makes them */
                if((draw[d].flags & 2) || (src[0] & 0x80) == 0 || (src[0] & 7) != 0 || 3+n*step > (u32)draw[d].dlSize) {
                    return NULL;
                }
                for(k=3+n*step; k<(u32)draw[d].dlSize; k++) {
                    if(src[k]) {
                        return NULL;
                    }
                }
            } else {
                u8 *e = q+len;
                draw[d].dlOfs = q-out;
                draw[d].dlSize = len;
                *q++ = src[0]; *q++ = src[1]; *q++ = src[2];
                for(k=0; k<n; k++, p+=step) {
                    memcpy(q, p, step);
                    q[step] = p[0];
                    q[step+1] = p[1];
                    q += step+2;
                }
                memset(q, 0, e-q);
                q = e;
            }
            size += len;
            i += (f->type & HSF_FACE_MASK) == HSF_FACE_TRISTRIP ? 1 : draw[d].polyCnt;
        }
        if(pass == 0) {
            q = out = HuMemDirectMallocNum(HEAP_MODEL, size, mallocNo);
            if(!out) {
                return NULL;
            }
        }
    }
    host_gx_notify_write_data(out, size);
    return out;
}

void Hu3DGpuSkinMake(HSFDATA *hsf, HSFOBJECT *obj, HSFCONSTDATA *cd, u32 mallocNo)
{
    HSFBUFFER *vb = obj->mesh.vertex, *nb = obj->mesh.normal;
    HSFSKIN tmp, *s;
    BIND *v;
    u8 *nrmSet;
    s32 i, j, k, vn, nn;
    u16 meshNo = 0;
    s16 boneNum = 0;
    s32 over = 0;
    const char *why = "no memory";
    BOOL bad = FALSE, four = FALSE, tight = TRUE;
    s16 *local;
    HuVecF *lo, *hi;

    cd->skin = NULL;
    if(!SkinOn() || hsf->objectNum > 512 || !hsf->cenvNum || !hsf->matrix || !hsf->matrix->data || !vb || !nb || !vb->data || !nb->data || vb->count <= 0
        || !obj->mesh.vtxtop || !obj->mesh.normtop || obj->mesh.shapeNum || obj->mesh.clusterNum || !obj->mesh.cenvNum
        || (void *)obj->mesh.vtxtop == vb->data || (void *)obj->mesh.normtop == nb->data) {
        return;
    }
    vn = vb->count;
    nn = nb->count;
    for(i=0; &hsf->object[i] != obj; i++) {
        if(i >= hsf->objectNum) {
            return;
        }
        meshNo += hsf->object[i].type == HSF_OBJ_MESH;
    }
    v = calloc(vn, sizeof(BIND));
    nrmSet = calloc(nn+1, 1);
    local = malloc((hsf->objectNum+1)*sizeof(s16));
    lo = malloc(2*HSFSKIN_BONES*sizeof(HuVecF));
    if(!v || !nrmSet || !local || !lo) {
        goto end;
    }
    hi = lo+HSFSKIN_BONES;
    BindRead(obj, hsf->objectNum, v, nrmSet, vn, nn, &bad);
    if(bad) {
        why = "bones or weights out of range";
        goto end;
    }
    memset(&tmp, 0, sizeof tmp);
    tmp.meshNo = meshNo;
    tmp.objNo = i;
    tmp.dirty = 1;
    tmp.mtxP = hsf->matrix;
    tmp.vtx = obj->mesh.vtxtop;
    tmp.nrm = obj->mesh.normtop;
    PSMTXIdentity(tmp.inv);
    for(i=0; i<=hsf->objectNum; i++) {
        local[i] = -1;
    }
    local++; /* [-1] is the identity */
    for(i=0; i<vn; i++) {
        BIND *b = &v[i];
        if(b->n == 0) {
            b->n = 1;
            b->b[0] = -1;
            b->w[0] = 1.0f;
        }
        if(b->n > 2) {
            over++;
        }
    }
    /* a joint or two with a third weight (nearly every player model has some) must not cost all its vertices the longer program: the two
     * largest weights then stand for all */
    four = over*100 > vn*skinFour;
    for(i=0; i<vn; i++) {
        BIND *b = &v[i];
        if(b->n > 2 && !four) {
            b->n = 2;
            BindDone(b);
        }
        for(j=0; j<b->n; j++) {
            s16 l = local[b->b[j]];
            const HuVecF *p = &tmp.vtx[i];
            if(l < 0) {
                if(boneNum == HSFSKIN_BONES) {
                    why = "too many bones";
                    local--;
                    goto end;
                }
                l = local[b->b[j]] = boneNum;
                tmp.bone[boneNum++] = b->b[j];
                lo[l] = hi[l] = *p;
            }
            if(p->x < lo[l].x) lo[l].x = p->x;
            if(p->y < lo[l].y) lo[l].y = p->y;
            if(p->z < lo[l].z) lo[l].z = p->z;
            if(p->x > hi[l].x) hi[l].x = p->x;
            if(p->y > hi[l].y) hi[l].y = p->y;
            if(p->z > hi[l].z) hi[l].z = p->z;
        }
    }
    local--;
    tmp.boneNum = boneNum;
    tmp.four = four;
    if(boneNum == 1 && tmp.bone[0] < 0) {
        /* nothing hangs on a bone: what the pass would leave in the buffer, once and for all */
        for(i=0; i<nn; i++) {
            tight &= !nrmSet[i];
        }
        if(!tight) {
            why = "normals turn, vertices do not"; /* (not on the disc) */
            goto end;
        }
        for(k=0; k<(s32)obj->mesh.cenvNum; k++) {
            const HSFCENV *c = &obj->mesh.cenv[k];
            for(i=c->vtxCount; i<(s32)(c->vtxCount+c->copyCount) && i<vn; i++) {
                ((HuVecF *)vb->data)[i] = tmp.vtx[i];
            }
        }
        host_gx_notify_write_data(vb->data, vn*sizeof(HuVecF));
        tmp.kind = HSFSKIN_STILL;
    } else {
        /* what the pass never writes keeps its place in the buffers: carried over into the bind pose, where the pass never reads it */
        for(i=0; i<vn; i++) {
            BOOL copied = v[i].set;
            for(k=0; k<(s32)obj->mesh.cenvNum && !copied; k++) {
                const HSFCENV *c = &obj->mesh.cenv[k];
                copied = i >= (s32)c->vtxCount && i < (s32)(c->vtxCount+c->copyCount);
            }
            if(!copied) {
                tmp.vtx[i] = ((HuVecF *)vb->data)[i];
            }
        }
        for(i=0; i<nn; i++) {
            if(!nrmSet[i]) {
                tmp.nrm[i] = ((HuVecF *)nb->data)[i];
            }
        }
        if(boneNum == 1) {
            tmp.kind = HSFSKIN_RIGID;
        } else if((skinMode & 2) && !(cd->attr & HU3D_CONST_KCOLOR_XLU)) {
            tmp.kind = HSFSKIN_PALETTE;
        } else {
            why = (skinMode & 2) ? "bump mapping" : "several bones (MP5_GPU_SKIN=2)";
            goto end;
        }
    }
    s = HuMemDirectMallocNum(HEAP_MODEL, sizeof *s, mallocNo);
    if(!s) {
        goto end;
    }
    *s = tmp;
    if(s->kind != HSFSKIN_STILL) {
        s->pal = HuMemDirectMallocNum(HEAP_MODEL, boneNum*(sizeof(Mtx)+4*sizeof(float)), mallocNo);
        if(!s->pal) {
            goto end;
        }
        s->ball = (float (*)[4])(s->pal+boneNum);
        for(i=0; i<boneNum; i++) {
            float x = 0.5f*(hi[i].x-lo[i].x), y = 0.5f*(hi[i].y-lo[i].y), z = 0.5f*(hi[i].z-lo[i].z);
            s->ball[i][0] = lo[i].x+x;
            s->ball[i][1] = lo[i].y+y;
            s->ball[i][2] = lo[i].z+z;
            s->ball[i][3] = sqrtf(x*x+y*y+z*z);
        }
    }
    if(s->kind == HSFSKIN_PALETTE) {
        void *dl;
        float *f = s->bind = HuMemDirectMallocNum(HEAP_MODEL, vn*2*sizeof(float), mallocNo);
        if(!f) {
            goto end;
        }
        local++;
        for(i=0; i<vn; i++, f+=2) {
            /* (exact in a float: 24 bits at most) */
            const BIND *b = &v[i];
            s32 l[4] = { 0, 0, 0, 0 };
            for(j=0; j<b->n; j++) {
                l[j] = local[b->b[j]];
            }
            if(!four) {
                f[0] = l[0]*3+256*(l[1]*3);
                f[1] = b->n > 1 ? b->w[1] : 0.0f;
            } else {
                f[0] = l[0]+(l[1] << 6)+(l[2] << 12)+(l[3] << 18);
                f[1] = (b->n > 1 ? (s32)(b->w[1]*255.0f+0.5f) : 0)+256*(b->n > 2 ? (s32)(b->w[2]*255.0f+0.5f) : 0)
                    +65536*(b->n > 3 ? (s32)(b->w[3]*255.0f+0.5f) : 0);
            }
        }
        local--;
        host_gx_notify_write_data(s->bind, vn*2*sizeof(float));
        dl = ListsWiden(obj, cd->dlBuf, cd->drawData, obj->mesh.face->data, obj->mesh.face->count, mallocNo);
        if(!dl) {
            why = "lists of an unknown form";
            goto end; /* (the blocks above go with the model) */
        }
        HuMemDirectFree(cd->dlBuf);
        cd->dlBuf = dl;
    }
    if(s->kind != HSFSKIN_STILL) {
        host_gx_notify_write_data(s->vtx, vn*sizeof(HuVecF));
        host_gx_notify_write_data(s->nrm, nn*sizeof(HuVecF));
    }
    cd->skin = s;
end:
    if(!cd->skin) {
        static u32 lines;
        if(++lines <= 40) {
            char line[160];
            snprintf(line, sizeof line, "[gpuskin] %s (%d vertices) stays with the CPU: %s", obj->name ? obj->name : "?", (int)vn, why);
            SettleThreadLog(line);
        }
    }
    free(v);
    free(nrmSet);
    free(local);
    free(lo);
}

static void PaletteMake(HSFSKIN *s)
{
    Mtx *top = s->mtxP->data, *world = top+s->mtxP->base_idx, *rev = world+s->mtxP->count+s->mtxP->count*s->meshNo;
    s32 i;

    PSMTXInverse(world[s->objNo], s->inv); /* (a singular one leaves the last) */
    for(i=0; i<s->boneNum; i++) {
        s32 b = s->bone[i];
        if(b < 0) {
            PSMTXIdentity(s->pal[i]);
        } else {
            Mtx t;
            PSMTXConcat(world[b], rev[b], t);
            PSMTXConcat(s->inv, t, s->pal[i]);
        }
    }
    s->dirty = 0;
    Hu3DGpuSkinPosed(s);
}

void Hu3DGpuSkinPosed(HSFSKIN *s)
{
    static u32 pose;
    s->pose = ++pose ? pose : ++pose;
}

HSFSKIN *Hu3DGpuSkinDraw(const HSFOBJECT *obj)
{
    HSFSKIN *s = ((HSFCONSTDATA *)obj->constData)->skin;
    if(!s || s->cpu || s->kind < HSFSKIN_RIGID) {
        return NULL;
    }
    if(s->dirty) {
        PaletteMake(s);
    }
    return s;
}

int Hu3DGpuSkinInside(const HSFSKIN *s, const Mtx mtx, float tw, float th, float nearZ, float farZ)
{
    const float kw = sqrtf(1.0f+tw*tw), kh = sqrtf(1.0f+th*th);
    u32 all = 0x3F, out;
    s32 i, j;

    for(i=0; i<s->boneNum; i++) {
        Mtx m;
        float x, y, d, r, w, h, c = 0.0f;
        const float *b = s->ball[i];
        PSMTXConcat((MtxPtr)mtx, s->pal[i], m);
        for(j=0; j<3; j++) {
            float n = m[0][j]*m[0][j]+m[1][j]*m[1][j]+m[2][j]*m[2][j];
            if(n > c) {
                c = n;
            }
        }
        r = b[3]*sqrtf(c)*1.15f+0.5f; /* (a sheared matrix may stretch a little more than its longest column) */
        x = m[0][0]*b[0]+m[0][1]*b[1]+m[0][2]*b[2]+m[0][3];
        y = m[1][0]*b[0]+m[1][1]*b[1]+m[1][2]*b[2]+m[1][3];
        d = -(m[2][0]*b[0]+m[2][1]*b[1]+m[2][2]*b[2]+m[2][3]);
        w = tw*d+r*kw;
        h = th*d+r*kh;
        out = (x > w) | ((x < -w) << 1) | ((y > h) << 2) | ((y < -h) << 3) | ((d+r < nearZ) << 4) | ((d-r > farZ) << 5);
        all &= out;
        if(!all) {
            return TRUE;
        }
    }
    return FALSE;
}

u32 Hu3DGpuSkinMode(const HSFSKIN *s)
{
    return s && s->kind == HSFSKIN_PALETTE ? 0x10u | (s->four ? 4u : 0u) | ((u32)s->boneNum << 8) : 0;
}

void Hu3DGpuSkinSend(const HSFSKIN *s)
{
    s32 i;
    for(i=0; i<s->boneNum; i++) {
        __PortGXSkinBone(i, &s->pal[i][0][0]);
    }
    st.sent++;
    st.bones += s->boneNum;
}

static void HandedLog(const HSFOBJECT *obj, const char *why)
{
    if(++st.handed <= 40) {
        char line[160];
        snprintf(line, sizeof line, "[gpuskin] %s (%d vertices) goes back to the CPU: %s", obj->name ? obj->name : "?", (int)obj->mesh.vertex->count, why);
        SettleThreadLog(line);
    }
}

void Hu3DGpuSkinCpu(HSFOBJECT *obj)
{
    HSFSKIN *s = obj->constData ? ((HSFCONSTDATA *)obj->constData)->skin : NULL;
    if(!s || s->cpu || s->kind < HSFSKIN_RIGID) {
        return;
    }
    Hu3DSkinJoin();
    s->cpu = 1;
    HandedLog(obj, "read by game code");
    Hu3DSkinCpuPass(s, obj, NULL, NULL);
}

/* the vertex program's arithmetic, against the CPU's pass */
static void Verify(HSFOBJECT *obj, HSFSKIN *s)
{
    s32 vn = obj->mesh.vertex->count, nn = obj->mesh.normal->count, i, j, k, r;
    HuVecF *buf = malloc((vn+nn)*sizeof(HuVecF)), *vtx = buf, *nrm = buf+vn;
    u8 *nb = calloc(nn+1, 1);
    HSFFACE *f = obj->mesh.face->data;

    if(s->dirty) {
        PaletteMake(s);
    }
    Hu3DSkinCpuPass(s, obj, vtx, nrm);
    for(i=0; i<obj->mesh.face->count; i++, f++) {
        s32 type = f->type & HSF_FACE_MASK, num = type == HSF_FACE_TRI ? 3 : type == HSF_FACE_QUAD ? 4 : 3+(s32)f->strip.count;
        for(k=0; k<num; k++) {
            const HSFFACEINDEX *x = type == HSF_FACE_TRISTRIP && k >= 3 ? &f->strip.data[k-3] : &f->index[k];
            s32 l[4] = { 0, 0, 0, 0 };
            float w[4] = { 1.0f, 0.0f, 0.0f, 0.0f }, R[3][4], p[3], n[3], e, m = 0.0f, a = 0.0f;
            const HuVecF *q = &s->vtx[x->vertex], *u = &s->nrm[x->normal];
            if(s->kind == HSFSKIN_PALETTE) {
                float b = s->bind[x->vertex*2], y = s->bind[x->vertex*2+1];
                if(s->four) {
                    for(j=0; j<4; j++) {
                        float h = floorf(b/64.0f);
                        l[j] = (s32)(b-h*64.0f);
                        b = h;
                    }
                    for(j=1; j<4; j++) {
                        float h = floorf(y/256.0f);
                        w[j] = (y-h*256.0f)/255.0f;
                        y = h;
                    }
                    w[0] = 1.0f-w[1]-w[2]-w[3];
                } else {
                    float h = floorf(b/256.0f);
                    l[1] = (s32)h/3;
                    l[0] = (s32)(b-h*256.0f)/3;
                    w[1] = y;
                    w[0] = 1.0f-y;
                }
            }
            for(r=0; r<3; r++) {
                for(j=0; j<4; j++) {
                    R[r][j] = s->pal[l[0]][r][j]*w[0]+s->pal[l[1]][r][j]*w[1]+s->pal[l[2]][r][j]*w[2]+s->pal[l[3]][r][j]*w[3];
                }
                p[r] = R[r][0]*q->x+R[r][1]*q->y+R[r][2]*q->z+R[r][3];
                n[r] = R[r][0]*u->x+R[r][1]*u->y+R[r][2]*u->z;
                m += n[r]*n[r];
            }
            q = &vtx[x->vertex];
            u = &nrm[x->normal];
            e = fabsf(p[0]-q->x)+fabsf(p[1]-q->y)+fabsf(p[2]-q->z);
            if(!(e <= st.verPos)) {
                st.verPos = e;
            }
            a = u->x*u->x+u->y*u->y+u->z*u->z;
            if(m > 1e-12f && a > 1e-12f) {
                e = 1.0f-(n[0]*u->x+n[1]*u->y+n[2]*u->z)/sqrtf(m*a);
                if(!(e <= st.verNrm)) {
                    st.verNrm = e;
                }
            }
            st.verVerts++;
        }
    }
    st.verMeshes++;
    free(buf);
    free(nb);
}

int Hu3DGpuSkinPose(HSFDATA *hsf)
{
    HSFOBJECT *obj = hsf->object;
    int left = 0;
    s32 i;

    for(i=0; i<hsf->objectNum; i++, obj++) {
        HSFSKIN *s;
        if(obj->type != HSF_OBJ_MESH) {
            continue;
        }
        s = obj->constData ? ((HSFCONSTDATA *)obj->constData)->skin : NULL;
        if(s && !s->cpu && obj->mesh.writeNum != 0) {
            s->cpu = 1; /* a cluster or shape motion bends it first: the CPU's from now on */
            HandedLog(obj, "bent by a cluster or shape motion");
        }
        if(!s || s->cpu) {
            left++;
            st.left += obj->mesh.vertex->count;
            continue;
        }
        s->dirty = 1;
        st.meshes++;
        if(skinVerify && s->kind >= HSFSKIN_RIGID) {
            Verify(obj, s);
        }
    }
    if(++st.poses >= 6000 || (skinVerify && st.poses >= 600)) {
        char line[260];
        snprintf(line, sizeof line, "[gpuskin] %u poses: %u meshes left to the GPU, %u draws with %u bones sent, %u handed to the CPU since the start; the CPU skinned %u vertices",
            (unsigned)st.poses, (unsigned)st.meshes, (unsigned)st.sent, (unsigned)st.bones, (unsigned)st.handed, (unsigned)st.left);
        SettleThreadLog(line);
        if(skinVerify) {
            snprintf(line, sizeof line, "[gpuskin] verify: %u meshes, %u vertices, position off by at most %g, normal by 1-cos %g",
                (unsigned)st.verMeshes, (unsigned)st.verVerts, st.verPos, st.verNrm);
            SettleThreadLog(line);
            st.verPos = st.verNrm = 0.0f;
            st.verVerts = st.verMeshes = 0;
        }
        st.poses = st.meshes = st.sent = st.bones = st.left = 0;
    }
    return left;
}
#endif

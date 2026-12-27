/* Skinning check: src/game/EnvelopeExec.c with random skeletons, meshes and poses. Compares the port's fast path (Hu3DDrawOpt 0x10)
 * with the original SetEnvelop, the direct TRS composition with the original concat sequence, and checks the pose cache (static pose,
 * changed pose, shape/cluster writes, linked models, reload). Build and run: port/tests/envelope_test.sh (x86 scalar and ARM NEON). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "../../src/game/EnvelopeExec.c"
#include "../../src/game/hsfskin.c"

u32 Hu3DDrawOpt = 0x10;
u32 Hu3DE2Stats[8];
void host_gx_notify_write(void *a, u32 n) { (void)a; (void)n; }
void DCStoreRange(void *a, u32 n) { (void)a; (void)n; }
void DCStoreRangeNoSync(void *a, u32 n) { (void)a; (void)n; }
void C_MTXCopy(const Mtx s, Mtx d) { if (s != d) memcpy(d, s, sizeof(Mtx)); }

void host_gx_notify_write_data(const void *a, size_t n) { (void)a; (void)n; }
static void (*fenceWait)(int);
static int fenceSlot = -1;
void gxglue_set_skin_fence_wait(void (*wait)(int)) { fenceWait = wait; }
void gxglue_skin_fence(int slot) { fenceSlot = slot; }
int Hu3DLazyOn;
void Hu3DSettle(int r) { (void)r; }
int gxglue_fe_behind_frame_end(void) { return 0; }
static int gpuVerify;
void *HuMemDirectMallocNum(HEAPID heap, s32 size, u32 num) { return calloc(1, size); }
void HuMemDirectFree(void *p) { free(p); }
static float sentBone[HSFSKIN_BONES][12];
void __PortGXSkinBone(uint32_t bone, const float *m) { memcpy(sentBone[bone], m, 48); }
int PortCfgInt(const char *key, int def) { if (!strcmp(key, "MP5_GPU_SKIN_VERIFY")) return gpuVerify; if (!strcmp(key, "MP5_GPU_SKIN_FOUR")) return 0; return strcmp(key, "MP5_SKIN_WORKER") ? def : 1; }

static int fails;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL: " __VA_ARGS__); printf("\n"); fails++; } } while (0)

static u32 rng = 12345;
static u32 rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }
static float frnd(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() & 0xFFFFFF) / (float)0xFFFFFF; }

#define NOBJ 48
#define NMESH 3
#define NVTX 1000

typedef struct {
    HSFDATA hsf;
    HSFOBJECT obj[NOBJ];
    HSFOBJECT *child[NOBJ][NOBJ];
    HSFMATRIX matrix;
    Mtx mtx[NMESH + NOBJ + NOBJ * NMESH];
    HSFCENV cenv[NMESH];
    HSFBUFFER vb[NMESH], nb[NMESH];
    Vec vtop[NMESH][NVTX], ntop[NMESH][NVTX], venv[NMESH][NVTX], nenv[NMESH][NVTX];
    HSFCENVSINGLE single[NMESH][8];
    HSFCENVDUAL dual[NMESH][4];
    HSFCENVDUALWEIGHT dualW[NMESH][4][12];
    HSFCENVMULTI multi[NMESH][40];
    HSFCENVMULTIWEIGHT multiW[NMESH][40][4];
    char name[NOBJ][8];
} Model;

static void randTransform(HSFTRANSFORM *t, int scaled)
{
    t->pos.x = frnd(-40, 40);
    t->pos.y = frnd(-40, 40);
    t->pos.z = frnd(-40, 40);
    t->rot.x = (rnd() % 4) ? frnd(-180, 180) : 0.0f;
    t->rot.y = (rnd() % 4) ? frnd(-180, 180) : 0.0f;
    t->rot.z = (rnd() % 4) ? frnd(-180, 180) : 0.0f;
    t->scale.x = t->scale.y = t->scale.z = 1.0f;
    if (scaled && !(rnd() % 3)) {
        t->scale.x = frnd(0.3f, 2.0f);
        t->scale.y = frnd(0.3f, 2.0f);
        t->scale.z = frnd(0.3f, 2.0f);
    }
}

static void randVec(Vec *v, float r) { v->x = frnd(-r, r); v->y = frnd(-r, r); v->z = frnd(-r, r); }

/* mesh objects are 1..NMESH; every other object is a bone under a random earlier object */
static void build(Model *m, int scaled)
{
    int i, j, k, me, v;
    memset(m, 0, sizeof(*m));
    m->hsf.object = m->obj;
    m->hsf.objectNum = NOBJ;
    m->hsf.root = &m->obj[0];
    m->hsf.matrix = &m->matrix;
    m->hsf.cenv = m->cenv;
    m->hsf.cenvNum = NMESH;
    m->matrix.base_idx = NMESH;
    m->matrix.count = NOBJ;
    m->matrix.data = m->mtx;
    for (i = 0; i < NOBJ; i++) {
        HSFOBJECT *o = &m->obj[i];
        sprintf(m->name[i], "o%d", i);
        o->name = m->name[i];
        o->type = (i >= 1 && i <= NMESH) ? 2 : 0;
        o->mesh.child = m->child[i];
        randTransform(&o->mesh.base, scaled && i > NMESH);
        o->mesh.curr = o->mesh.base;
        if (i > 0) {
            int p = (i <= NMESH + 1) ? 0 : (int)(rnd() % i);
            m->child[p][m->obj[p].mesh.childNum++] = o;
        }
    }
    for (me = 0; me < NMESH; me++) {
        HSFOBJECT *o = &m->obj[1 + me];
        HSFCENV *c = &m->cenv[me];
        int nsingle = 8, ndual = 4, nmulti = 40, ncopy = 17;
        m->vb[me].data = m->venv[me];
        m->vb[me].count = NVTX;
        m->nb[me].data = m->nenv[me];
        m->nb[me].count = NVTX;
        o->mesh.vertex = &m->vb[me];
        o->mesh.normal = &m->nb[me];
        o->mesh.vtxtop = m->vtop[me];
        o->mesh.normtop = m->ntop[me];
        o->mesh.cenv = c;
        o->mesh.cenvNum = 1;
        for (i = 0; i < NVTX; i++) {
            randVec(&m->vtop[me][i], 60);
            randVec(&m->ntop[me][i], 1);
        }
        c->singleData = m->single[me];
        c->dualData = m->dual[me];
        c->multiData = m->multi[me];
        c->singleCount = nsingle;
        c->dualCount = ndual;
        c->multiCount = nmulti;
        v = 0;
        for (i = 0; i < nsingle; i++) {
            HSFCENVSINGLE *s = &m->single[me][i];
            int n = 1 + (int)(rnd() % 40);
            s->target = NMESH + 1 + rnd() % (NOBJ - NMESH - 1);
            s->pos = s->normal = (u16)v;
            s->posNum = s->normalNum = (u16)n;
            v += n;
        }
        for (i = 0; i < ndual; i++) {
            HSFCENVDUAL *d = &m->dual[me][i];
            d->target1 = NMESH + 1 + rnd() % (NOBJ - NMESH - 1);
            d->target2 = NMESH + 1 + rnd() % (NOBJ - NMESH - 1);
            d->weightNum = 12;
            d->weight = m->dualW[me][i];
            for (j = 0; j < 12; j++) {
                HSFCENVDUALWEIGHT *w = &m->dualW[me][i][j];
                int n = 1 + (int)(rnd() % 9);
                w->weight = frnd(0, 1);
                w->pos = w->normal = (u16)v;
                w->posNum = w->normalNum = (u16)n;
                v += n;
            }
        }
        for (i = 0; i < nmulti; i++) {
            HSFCENVMULTI *mu = &m->multi[me][i];
            float rest = 1.0f;
            mu->weightNum = 2 + rnd() % 3;
            mu->weight = m->multiW[me][i];
            mu->pos = mu->normal = (u16)v;
            mu->posNum = mu->normalNum = 1;
            v++;
            for (k = 0; k < (int)mu->weightNum; k++) {
                m->multiW[me][i][k].target = NMESH + 1 + rnd() % (NOBJ - NMESH - 1);
                m->multiW[me][i][k].value = (k + 1 == (int)mu->weightNum && !(rnd() % 3)) ? rest : frnd(0, rest);
                rest -= m->multiW[me][i][k].value;
            }
        }
        c->vtxCount = (u32)v;
        c->copyCount = ncopy;
        CHECK(v + ncopy <= NVTX, "vertex budget %d", v);
    }
    InitEnvelope(&m->hsf);
}

static void randPose(Model *m, int scaled)
{
    int i;
    for (i = 0; i < NOBJ; i++) {
        randTransform(&m->obj[i].mesh.curr, scaled && i > NMESH);
    }
}

typedef struct { Vec v[NMESH][NVTX], n[NMESH][NVTX]; } Skin;

static void grab(const Model *m, Skin *s)
{
    memcpy(s->v, m->venv, sizeof(s->v));
    memcpy(s->n, m->nenv, sizeof(s->n));
}

/* largest difference: positions relative to the mesh extent, normals relative to their own length */
static void diff(const Skin *a, const Skin *b, float *pos, float *nrm)
{
    int me, i, k;
    for (me = 0; me < NMESH; me++) {
        for (i = 0; i < NVTX; i++) {
            const float *x = &a->v[me][i].x, *y = &b->v[me][i].x, *p = &a->n[me][i].x, *q = &b->n[me][i].x;
            float len = sqrtf(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]) + 1.0f;
            for (k = 0; k < 3; k++) {
                float dv = fabsf(x[k] - y[k]) / (fabsf(x[k]) + 100.0f), dn = fabsf(p[k] - q[k]) / len;
                if (dv > *pos || dv != dv) *pos = dv;
                if (dn > *nrm || dn != dn) *nrm = dn;
            }
        }
    }
}

/* the original SetEnvelopMtx sequence */
static void refMtx(HSFOBJECT *top, HSFOBJECT *o, Mtx parent, Mtx *out, float *worst)
{
    Mtx t, m, r;
    int i, j;
    PSMTXTrans(t, o->mesh.curr.pos.x, o->mesh.curr.pos.y, o->mesh.curr.pos.z);
    PSMTXConcat(parent, t, m);
    if (o->mesh.curr.rot.z) { PSMTXRotRad(r, 'z', MTXDegToRad(o->mesh.curr.rot.z)); PSMTXConcat(m, r, m); }
    if (o->mesh.curr.rot.y) { PSMTXRotRad(r, 'y', MTXDegToRad(o->mesh.curr.rot.y)); PSMTXConcat(m, r, m); }
    if (o->mesh.curr.rot.x) { PSMTXRotRad(r, 'x', MTXDegToRad(o->mesh.curr.rot.x)); PSMTXConcat(m, r, m); }
    for (i = 0; i < 3; i++) {
        m[i][0] *= o->mesh.curr.scale.x;
        m[i][1] *= o->mesh.curr.scale.y;
        m[i][2] *= o->mesh.curr.scale.z;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            float a = m[i][j], b = out[o - top][i][j], d = fabsf(a - b) / (fabsf(a) + 10.0f);
            if (d > *worst) *worst = d;
        }
    }
    for (i = 0; i < (int)o->mesh.childNum; i++) {
        refMtx(top, o->mesh.child[i], m, out, worst);
    }
}

static void reference(Model *m, Skin *s)
{
    u32 keep = Hu3DDrawOpt;
    Hu3DDrawOpt = 0;
    EnvelopeProc(&m->hsf);
    grab(m, s);
    Hu3DDrawOpt = keep;
}

static void same(Model *m, const Skin *ref, const char *what, int round)
{
    static Skin got;
    float p = 0, n = 0;
    grab(m, &got);
    diff(ref, &got, &p, &n);
    CHECK(p < 1e-4f && n < 1e-3f, "%s (round %d): position %g normal %g", what, round, p, n);
}

static Model A, B;
static Skin refA, refB, got;

/* 3. the skinning helper: several models queued per step, read after their fences (the front end) and after the join (the game).
 * Every byte of the vertex buffers and matrices must equal the in-place pass. */
#define NASYNC 6
static Model M[NASYNC];
static Vec wantV[NASYNC][NMESH][NVTX], wantN[NASYNC][NMESH][NVTX];
static Mtx wantM[NASYNC][NMESH + NOBJ + NOBJ * NMESH];

static void asyncTest(void)
{
    int round, k, i, bad = 0;

    for (round = 0; round < 1500; round++) {
        if (round % 100 == 0) {
            for (k = 0; k < NASYNC; k++) build(&M[k], k & 1);
        }
        for (k = 0; k < NASYNC; k++) {
            randPose(&M[k], k & 1);
            memset(M[k].venv, 0, sizeof(M[k].venv));
            memset(M[k].nenv, 0, sizeof(M[k].nenv));
            InitEnvelope(&M[k].hsf);
            EnvelopeProc(&M[k].hsf);
            memcpy(wantV[k], M[k].venv, sizeof(wantV[k]));
            memcpy(wantN[k], M[k].nenv, sizeof(wantN[k]));
            memcpy(wantM[k], M[k].mtx, sizeof(wantM[k]));
            memset(M[k].venv, 0, sizeof(M[k].venv));
            memset(M[k].nenv, 0, sizeof(M[k].nenv));
            InitEnvelope(&M[k].hsf);
        }
        for (k = 0; k < NASYNC; k++) {
            Hu3DSkinAsync = 1;
            EnvelopeProc(&M[k].hsf);
            Hu3DSkinAsync = 0;
            CHECK(Hu3DSkinPending(&M[k].hsf), "submitted model not pending");
        }
        for (k = 0; k < (round & 3); k++) { /* the front end at a fence: that model's buffers are complete */
            fenceWait(fenceSlot - (NASYNC - 1) + k);
            if (memcmp(wantV[k], M[k].venv, sizeof(wantV[k])) || memcmp(wantN[k], M[k].nenv, sizeof(wantN[k]))) bad++;
        }
        if (round % 7 == 3) {
            Hu3DSkinAsync = 1;
            EnvelopeProc(&M[0].hsf); /* the same model again in one step (a second camera): joins first, then the pose test skips it */
            Hu3DSkinAsync = 0;
            CHECK(!Hu3DSkinPending(&M[0].hsf), "unchanged pose queued again");
        }
        if (round & 8) {
            for (i = 0; i < 20000; i++) __asm__ volatile("" ::: "memory"); /* let the worker get ahead sometimes */
        }
        Hu3DSkinFrameEnd();
        for (k = 0; k < NASYNC; k++) {
            CHECK(!Hu3DSkinPending(&M[k].hsf), "pending after join");
            if (memcmp(wantV[k], M[k].venv, sizeof(wantV[k])) || memcmp(wantN[k], M[k].nenv, sizeof(wantN[k]))
                || memcmp(wantM[k], M[k].mtx, sizeof(wantM[k]))) bad++;
        }
        if (bad || fails > 20) break;
    }
    CHECK(bad == 0, "helper output differs from the in-place pass (round %d)", round);
    CHECK(fenceSlot >= 0, "no job reached the helper");
    printf("skinning helper: %d steps of %d models, byte comparison %s\n", round, NASYNC, bad ? "DIFFERS" : "identical");
}

/* 4. GPU skinning (hsfskin.c): the tables made from the envelope and the vertex program's arithmetic, against the CPU's pass */
static void gpuTest(void)
{
    static Model M;
    static HSFFACE face[NMESH][NVTX / 3];
    static HSFBUFFER fb[NMESH];
    static HSFCONSTDATA cd[NMESH];
    static HSFDRAWDATA dd[NMESH][2];
    static HSFMATERIAL mat[2];
    int round, me, i, k, form;
    float worst[3] = { 0 }, worstN[3] = { 0 };

    skinMode = -1;
    gpuVerify = 1;
    for (form = 0; form < 3; form++) { /* 0: up to two bones, 1: up to four, 2: every vertex on one */
        for (round = 0; round < 60; round++) {
            build(&M, round & 1);
            M.hsf.material = mat;
            mat[1].vtxMode = 5;
            mat[1].attrNum = 1;
            for (me = 0; me < NMESH; me++) {
                HSFOBJECT *o = &M.obj[1 + me];
                HSFCENV *c = &M.cenv[me];
                u8 *dl = calloc(1, 0x10000), *q = dl;
                if (form != 1) c->multiCount = 0;
                if (form == 2) {
                    c->dualCount = 0;
                    c->singleCount = 1;
                    M.single[me][0].posNum = M.single[me][0].normalNum = NVTX;
                    c->copyCount = 0;
                }
                for (i = 0; i < (int)c->multiCount; i++) {
                    HSFCENVMULTIWEIGHT *w = M.multiW[me][i];
                    float rest = 1.0f;
                    if (c->multiData[i].weightNum < 4) continue;
                    for (k = 0; k < 3; k++) rest -= w[k].value;
                    w[3].value = rest;
                }
                memcpy(M.venv[me], M.vtop[me], sizeof(M.venv[me]));
                memcpy(M.nenv[me], M.ntop[me], sizeof(M.nenv[me]));
                o->constData = &cd[me];
                o->mesh.material = mat;
                fb[me].data = face[me];
                fb[me].count = NVTX / 3;
                o->mesh.face = &fb[me];
                memset(dd[me], 0, sizeof(dd[me]));
                for (i = 0; i < NVTX / 3; i++) {
                    HSFFACE *f = &face[me][i];
                    f->type = 2;
                    f->mat = i >= 100;
                    for (k = 0; k < 3; k++) f->index[k].vertex = f->index[k].normal = i * 3 + k;
                }
                for (k = 0; k < 2; k++) { /* 100 triangles of the first material, the rest of the second, as MDFaceDraw records them */
                    int a = k ? 300 : 0, e = k ? NVTX / 3 * 3 : 300, v;
                    dd[me][k].dlOfs = q - dl;
                    dd[me][k].polyCnt = (e - a) / 3;
                    *q++ = 0x90; *q++ = (e - a) >> 8; *q++ = (u8)(e - a);
                    for (v = a; v < e; v++) {
                        for (i = 0; i < (k ? 4 : 2); i++) { *q++ = (v + i * 7) >> 8; *q++ = (u8)(v + i * 7); }
                    }
                    q = dl + ((q - dl + 31) & ~31);
                    dd[me][k].dlSize = q - dl - dd[me][k].dlOfs;
                }
                cd[me].attr = 0;
                cd[me].dlBuf = dl;
                cd[me].drawData = dd[me];
                Hu3DGpuSkinMake(&M.hsf, o, &cd[me], 1);
                CHECK(cd[me].skin && cd[me].skin->kind == (form == 2 ? HSFSKIN_RIGID : HSFSKIN_PALETTE), "gpu: mesh not taken (form %d)", form);
                if (!cd[me].skin) return;
                CHECK(cd[me].skin->four == (form == 1), "gpu: weights");
                if (form != 2) {
                    const u8 *p = (u8 *)cd[me].dlBuf + dd[me][1].dlOfs;
                    CHECK(p[0] == 0x90 && p[3 + 10 * 5 + 8] * 256 + p[3 + 10 * 5 + 9] == 305 && p[3 + 10 * 5 + 7] == (u8)(305 + 21), "gpu: widened list");
                }
            }
            randPose(&M, round & 1);
            st.verPos = st.verNrm = 0.0f;
            EnvelopeProc(&M.hsf);
            CHECK(!memcmp(M.venv, M.vtop, sizeof(M.venv)), "gpu: the CPU's pass ran");
            if (st.verPos > worst[form]) worst[form] = st.verPos;
            if (!(round & 1) && st.verNrm > worstN[form]) worstN[form] = st.verNrm;
            for (me = 0; me < NMESH; me++) { /* the balls hold every skinned vertex */
                HSFSKIN *s = cd[me].skin;
                Mtx id;
                PSMTXIdentity(id);
                id[2][3] = -5000.0f;
                Hu3DSkinCpuPass(s, &M.obj[1 + me], M.venv[me], M.nenv[me]);
                for (i = 0; i < NVTX; i++) {
                    float d = 5000.0f - M.venv[me][i].z; /* a thin slab round the vertex must meet a ball */
                    CHECK(Hu3DGpuSkinInside(s, id, 1000.0f, 1000.0f, d - 0.01f, d + 0.01f) || form == 1, "gpu: ball");
                }
                CHECK(!Hu3DGpuSkinInside(s, id, 1.0f, 1.0f, 100000.0f, 200000.0f), "gpu: never outside");
            }
            Hu3DGpuSkinCpu(&M.obj[1]);
            CHECK(memcmp(M.venv[0], M.vtop[0], sizeof(M.venv[0])) && Hu3DGpuSkinDraw(&M.obj[1]) == NULL, "gpu: not handed back");
        }
        printf("gpu skin, %s: position off by at most %g, normal (even scales) by 1-cos %g\n", form == 0 ? "two bones" : form == 1 ? "four bones" : "one bone", worst[form], worstN[form]);
    }
    CHECK(worst[0] < 0.01f && worst[2] < 0.01f, "gpu position");
    CHECK(worst[1] < 6.0f, "gpu position, 8 bit weights");
}

int main(void)
{
    int round;
    float worstP = 0, worstN = 0, worstM = 0;

    /* 1. fast path and matrices against the original code, random poses, with and without bone scales */
    for (round = 0; round < 400; round++) {
        int scaled = round & 1, inplace = (round % 5) == 4, i;
        Mtx id;
        build(&A, scaled);
        randPose(&A, scaled);
        if (inplace) { /* shape + envelope: the shape pass wrote the vertex buffer, skinning works on it in place */
            for (i = 0; i < NMESH; i++) {
                memcpy(A.venv[i], A.vtop[i], sizeof(A.venv[i]));
                A.obj[1 + i].mesh.writeNum = 1;
            }
        }
        else {
            for (i = 0; i < NMESH; i++) memset(A.venv[i], 0, sizeof(A.venv[i]));
        }
        B = A;
        reference(&A, &refA);
        memcpy(A.venv, B.venv, sizeof(A.venv));
        memcpy(A.nenv, B.nenv, sizeof(A.nenv));
        Hu3DDrawOpt = 0x10;
        EnvelopeProc(&A.hsf);
        grab(&A, &got);
        diff(&refA, &got, &worstP, &worstN);
        PSMTXIdentity(id);
        refMtx(A.obj, &A.obj[0], id, &A.mtx[NMESH], &worstM);
    }
    printf("fast path vs original over 400 random poses: position %g, normal %g, bone matrix %g (relative)\n", worstP, worstN, worstM);
    CHECK(worstP < 1e-4f, "position difference");
    CHECK(worstN < 1e-3f, "normal difference");
    CHECK(worstM < 1e-4f, "matrix difference");

    /* 2. pose cache */
    for (round = 0; round < 100; round++) {
        HSFDATA linked;
        static HSFOBJECT lobj[NOBJ];
        static HSFOBJECT *lchild[NOBJ][NOBJ];
        static HSFTRANSFORM poseA[NOBJ], poseB[NOBJ];
        int i, j;
        build(&A, 1);
        randPose(&A, 1);
        for (i = 0; i < NOBJ; i++) poseA[i] = A.obj[i].mesh.curr;
        EnvelopeProc(&A.hsf);
        reference(&A, &refA);
        EnvelopeProc(&A.hsf); /* reference() wrote the buffers without the cache; both are the same pose */
        same(&A, &refA, "static pose", round);
        randPose(&A, 1);
        EnvelopeProc(&A.hsf);
        grab(&A, &got);
        reference(&A, &refA);
        same(&A, &refA, "changed pose", round);

        /* shape/cluster write: must not be skipped, neither during nor after */
        for (i = 0; i < NMESH; i++) {
            for (j = 0; j < NVTX; j++) randVec(&A.venv[i][j], 60);
            A.obj[1 + i].mesh.writeNum = 1;
        }
        B = A;
        EnvelopeProc(&A.hsf);
        grab(&A, &got);
        memcpy(A.venv, B.venv, sizeof(A.venv));
        reference(&A, &refA);
        {
            float p = 0, n = 0;
            diff(&refA, &got, &p, &n);
            CHECK(p < 1e-4f && n < 1e-3f, "shape + envelope (round %d): position %g normal %g", round, p, n);
        }
        for (i = 0; i < NMESH; i++) A.obj[1 + i].mesh.writeNum = 0;
        EnvelopeProc(&A.hsf);
        grab(&A, &got);
        reference(&A, &refA);
        {
            float p = 0, n = 0;
            diff(&refA, &got, &p, &n);
            CHECK(p < 1e-4f && n < 1e-3f, "after shape (round %d): position %g normal %g", round, p, n);
        }

        /* linked model (Hu3DModelLink): own HSFDATA and objects, shared matrices and vertex buffers */
        for (i = 0; i < NOBJ; i++) A.obj[i].mesh.curr = poseA[i];
        linked = A.hsf;
        memcpy(lobj, A.obj, sizeof(lobj));
        for (i = 0; i < NOBJ; i++) {
            lobj[i].mesh.child = lchild[i];
            for (j = 0; j < (int)A.obj[i].mesh.childNum; j++) lchild[i][j] = &lobj[A.obj[i].mesh.child[j] - A.obj];
        }
        linked.object = lobj;
        linked.root = &lobj[0];
        for (i = 0; i < NOBJ; i++) randTransform(&lobj[i].mesh.curr, 0);
        for (i = 0; i < NOBJ; i++) poseB[i] = lobj[i].mesh.curr;
        EnvelopeProc(&A.hsf);
        grab(&A, &refA);
        EnvelopeProc(&linked);
        grab(&A, &refB);
        EnvelopeProc(&A.hsf);
        same(&A, &refA, "linked: original after link", round);
        EnvelopeProc(&linked);
        same(&A, &refB, "linked: link after original", round);
        for (i = 0; i < NOBJ; i++) lobj[i].mesh.curr = poseB[i];

        /* reload at the same address */
        for (i = 0; i < NMESH; i++) for (j = 0; j < NVTX; j++) randVec(&A.vtop[i][j], 60);
        InitEnvelope(&A.hsf);
        for (i = 0; i < NOBJ; i++) A.obj[i].mesh.curr = poseA[i];
        EnvelopeProc(&A.hsf);
        grab(&A, &got);
        reference(&A, &refA);
        {
            float p = 0, n = 0;
            diff(&refA, &got, &p, &n);
            CHECK(p < 1e-4f && n < 1e-3f, "reload (round %d): position %g normal %g", round, p, n);
        }
        if (fails > 20) break;
    }
    asyncTest();
    gpuTest();
    printf("%s (%d failure%s)\n", fails ? "FAILED" : "PASSED", fails, fails == 1 ? "" : "s");
    return fails ? 1 : 0;
}

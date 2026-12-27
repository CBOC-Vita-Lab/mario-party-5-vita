/* Rigs (port, included by hsfdraw.c; MP5_RIG, default 1): a small moving model made of rigid parts (a monkey of m503: 13 meshes, 26 lists) is
 * drawn as one mesh a vertex format, its parts being the bones of the GPU skinning (hsfskin.h, PALETTE with one bone a vertex).
 *
 * The parts' vertices are brought into the model's space once, in the pose of the file; at each draw the matrices of the tree are worked out as
 * objCall does and sent as the palette.  Linked models share the mesh.  The lists are those of hsflod.c, so a small one also gets fewer
 * triangles; until they are ready, and whenever a part is not as it was at the start (translucent, a hooked model, materials that no longer
 * agree), the model is drawn the old way in that picture; when that lasts the rig is made again.  A part the game hides gets a matrix of
 * zeros.  Parts that cannot be taken (really translucent ones, for example) are drawn by the usual walk after the rig.
 * Hu3DModelTPLvlSet marks every mesh as translucent for good, also when the level is 1 again: such a mesh counts as solid while its materials are.
 * Not taken: models with skin, shapes, clusters, projections, replicas, more than RIG_TRIS triangles; the shadow pass.
 * MP5_RIG=0 off; MP5_RIG_LOG=1 one line a rig; MP5_RIG_WORTH=n: only groups with at least n parts for each material (default 8 with
 * MP5_HSF_DIRECT, whose packets make single parts cheap, else 0). */
extern void host_gx_notify_write_data(const void *p, size_t n);

#define RIG_BONES 60
#define RIG_NODES 192
#define RIG_TRIS 4000
#define RIG_TRIS_MOVED 1200 /* larger ones only once a part has moved */
#define RIG_GROUPS 10
#define RIG_PAIRS 32

typedef struct RigNode_s {
    s16 obj;                /* number in hsf->object */
    s16 parent;             /* number in node[], -1: the model */
    s8 group, bone;         /* meshes only, else -1 */
    u32 attr, flags;
} RIGNODE;

typedef struct RigGroup_s {
    s16 first;              /* number of its first mesh: material table, highlight map */
    s16 pairNum;
    s16 parts;              /* bones of one copy */
    BOOL off;               /* could not be made: its parts are left for the usual walk */
    struct { u16 a, b; } pair[RIG_PAIRS]; /* materials drawn as one */
    void *mem;
    HSFSKIN skin;
    HSFCONSTDATA cd;
    HSFOBJECT obj;
    HSFBUFFER buf[5];
    Mtx pal[RIG_BONES];
    float ball[RIG_BONES][4];
    Mtx inv[RIG_BONES];     /* model space of the file's pose -> the part's own */
} RIGGROUP;

typedef struct Rig_s {
    struct Rig_s *next;
    const void *key;        /* the first mesh's vertices: linked models have the same */
    s32 refs;
    BOOL dead;
    s32 tris;
    s32 copies;             /* hsfcrowd.inc: the mesh holds the model so many times, each with bones of its own; 0: once */
    BOOL restF;             /* some meshes are left for the usual walk */
    u32 miss, tries, retryAt;
    s32 nodeNum, groupNum, objNum;
    u8 *has;                /* one byte an object of the hsf: drawn by the rig */
    RIGNODE node[RIG_NODES];
    RIGGROUP *group[RIG_GROUPS];
} RIG;

static RIG *rigList;
static struct { HSFDATA *hsf; RIG *rig; u32 pose; u8 moved; } rigOf[HU3D_MODEL_MAX];
static s32 rigOn = -1, rigLog, rigWorth; /* rigWorth: parts a material that a group must have */

static const u8 *rigCur;    /* RIG.has of the model whose other meshes are being walked */

static void RigEmpty(RIG *r)
{
    s32 i;
    for(i=0; i<r->groupNum; i++) {
        BakeFree(r->group[i]->mem);
        free(r->group[i]);
        r->group[i] = NULL;
    }
    free(r->has);
    r->has = NULL;
    r->groupNum = r->nodeNum = 0;
    r->miss = 0;
    r->restF = FALSE;
    r->dead = TRUE;
}

static void RigFree(RIG *r)
{
    RIG **p;
    for(p=&rigList; *p; p=&(*p)->next) {
        if(*p == r) {
            *p = r->next;
            break;
        }
    }
    RigEmpty(r);
    free(r);
}

static void CrowdKill(HU3DMODELID modelId);
void Hu3DRigKill(HU3DMODELID modelId)
{
    RIG *r = rigOf[modelId].rig;
    rigOf[modelId].rig = NULL;
    rigOf[modelId].hsf = NULL;
    CrowdKill(modelId);
    if(r && --r->refs == 0) {
        RigFree(r);
    }
}

#define RIG_CONST_NO (BAKE_CONST_NO|HU3D_CONST_SHADOW_MAP|HU3D_CONST_FORCE_POSX|HU3D_CONST_FORCE_POSY|HU3D_CONST_FORCE_POSZ \
    |HU3D_CONST_FORCE_ROTX|HU3D_CONST_FORCE_ROTY|HU3D_CONST_FORCE_ROTZ)

/* the attributes that count: hidden or not is looked at per draw, "translucent" only when it is true */
static u32 RigAttr(const HU3DMODEL *modelP, const HSFOBJECT *o)
{
    u32 attr = ((const HSFCONSTDATA *)o->constData)->attr & ~HU3D_CONST_DISPOFF;
    const HSFFACE *f;
    s32 i, last = -1;
    if((attr & HU3D_CONST_XLU) && (modelP->attr & HU3D_ATTR_TPLVL_SET)) {
        for(i=0, f=o->mesh.face->data; i<o->mesh.face->count; i++, f++) {
            const s32 mat = f->mat & 0xFFF;
            if(mat != last && (o->mesh.material[mat].invAlpha != 0.0f || (o->mesh.material[mat].pass & 0xF))) {
                return attr;
            }
            last = mat;
        }
        attr &= ~HU3D_CONST_XLU;
    }
    return attr;
}

#define RIG_DECAL 16
/* a few translucent triangles that are solid as a whole (painted eyebrows): hsfcrowd.inc draws them after everything solid */
static BOOL RigDecal(const HSFOBJECT *o, u32 attr)
{
    const HSFFACE *f;
    s32 i, tris = 0;
    if(!(attr & HU3D_CONST_XLU) || o->mesh.face->count > RIG_DECAL) {
        return FALSE;
    }
    for(i=0, f=o->mesh.face->data; i<o->mesh.face->count; i++, f++) {
        const HSFMATERIAL *m = &o->mesh.material[f->mat & 0xFFF];
        tris += BakeFaceTris(f);
        if(m->invAlpha != 0.0f || ((m->flags|o->flags) & (HSF_MATERIAL_ADDCOL|HSF_MATERIAL_INVCOL))) {
            return FALSE;
        }
    }
    return tris <= RIG_DECAL;
}

/* can the rig draw this mesh? */
static BOOL RigMeshCan(const HU3DMODEL *modelP, HSFOBJECT *o, BOOL decalF)
{
    u32 attr;
    const HSFMESH *m = &o->mesh;
    const HSFFACE *f;
    s32 i, k;
    if(!o->constData || !m->face || !m->face->data || !m->vertex || !m->normal || !m->material || !m->vertex->data || !m->normal->data) {
        return FALSE;
    }
    attr = RigAttr(modelP, o);
    if(decalF && RigDecal(o, attr)) {
        attr &= ~HU3D_CONST_XLU;
    }
    if((attr & RIG_CONST_NO) || ((HSFCONSTDATA *)o->constData)->hookMdlId != HU3D_MODELID_NONE
        || ((o->flags & HSF_MATERIAL_BBOARD) && !decalF) /* (hsfcrowd.inc turns them to the view) */
        || m->cenvNum || m->shapeNum || m->clusterNum) {
        return FALSE;
    }
    for(i=0, f=m->face->data; i<m->face->count; i++, f++) {
        const HSFMATERIAL *a = &m->material[f->mat & 0xFFF];
        if((f->mat & 0xFFF) >= 64 || (a->attrNum && !m->st) || (a->vtxMode == 5 && !m->color)) {
            return FALSE;
        }
        for(k=0; k<(s32)a->attrNum; k++) {
            if(m->attribute[a->attr[k]].nbtTpLvl != 0.0f) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* objCall's walk; FALSE: not a model for this */
static BOOL RigWalk(RIG *r, HU3DMODEL *modelP, HSFOBJECT *o, s32 parent, s32 *tris)
{
    RIGNODE *n;
    s32 i, at = r->nodeNum;

    switch(o->type) {
        case HSF_OBJ_CAMERA:
        case HSF_OBJ_LIGHT:
            return TRUE; /* not walked either */
        case HSF_OBJ_NULL2:
            if(o->name[0] == 'e') {
                return TRUE;
            }
            break;
        case HSF_OBJ_MESH:
        case HSF_OBJ_JOINT:
        case HSF_OBJ_NULL1:
        case HSF_OBJ_NULL3:
        case HSF_OBJ_ROOT:
            break;
        default:
            return FALSE;
    }
    if(at == RIG_NODES) {
        return FALSE;
    }
    r->nodeNum++;
    n = &r->node[at];
    n->obj = o - modelP->hsf->object;
    n->parent = parent;
    n->group = n->bone = -1;
    n->flags = o->flags;
    if(o->type == HSF_OBJ_MESH) {
        const HSFFACE *f;
        if(!RigMeshCan(modelP, o, r->copies > 1)) {
            r->restF = TRUE;
        } else {
            n->group = 0; /* RigFill gives the number */
            n->attr = RigAttr(modelP, o);
            for(i=0, f=o->mesh.face->data; i<o->mesh.face->count; i++, f++) {
                *tris += BakeFaceTris(f);
            }
        }
    }
    for(i=0; i<(s32)o->mesh.childNum; i++) {
        if(!RigWalk(r, modelP, o->mesh.child[i], at, tris)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* triangle k of a face: its three corners in the order MDFaceDraw draws them */
static void RigCorners(const HSFFACE *f, s32 k, HSFFACEINDEX out[3])
{
    if((f->type & 7) == 4 && k > 0) {
        const s32 j = k-1; /* strip: corners 0, 2, 1, then data */
        const HSFFACEINDEX *v[3];
        s32 i;
        for(i=0; i<3; i++) {
            const s32 c = k+i;
            v[i] = c == 1 ? &f->index[2] : c == 2 ? &f->index[1] : &f->strip.data[c-3];
        }
        out[0] = *v[(j & 1) ? 0 : 1];
        out[1] = *v[(j & 1) ? 1 : 0];
        out[2] = *v[2];
    } else if((f->type & 7) == 3) {
        out[0] = f->index[0];
        out[1] = f->index[k ? 3 : 2];
        out[2] = f->index[k ? 1 : 3];
    } else {
        out[0] = f->index[0];
        out[1] = f->index[2];
        out[2] = f->index[1];
    }
}

static BOOL RigGroupBuild(RIG *r, HSFDATA *hsf, s32 g, const Mtx *world, u32 attr)
{
    RIGGROUP *q = r->group[g];
    HSFCENVSINGLE bone[RIG_BONES];
    HSFCENV cenv;
    HSFDATA fake;
    HSFBUFFER faceBuf;
    HSFFACE *face, *f;
    HuVecF *pos, *nrm;
    HuVec2f *st;
    GXColor *clr;
    float *bind;
    u8 *mem;
    s16 rep[64];
    s32 i, j, k, t, c, vn = 0, nn = 0, sn = 0, cn = 0, tris = 0, bones = 0;
    const s32 copies = r->copies > 1 ? r->copies : 1;
    HSFOBJECT *first = &hsf->object[q->first];

    for(i=0; i<r->nodeNum; i++) {
        const HSFOBJECT *o = &hsf->object[r->node[i].obj];
        if(r->node[i].group != g) {
            continue;
        }
        vn += o->mesh.vertex->count;
        nn += o->mesh.normal->count;
        sn += o->mesh.st ? o->mesh.st->count : 0;
        cn += o->mesh.color ? o->mesh.color->count : 0;
        for(j=0, f=o->mesh.face->data; j<o->mesh.face->count; j++, f++) {
            tris += BakeFaceTris(f);
        }
    }
    vn *= copies; nn *= copies; sn *= copies; cn *= copies; tris *= copies;
    if(vn > 32000 || nn > 32000 || sn > 32000 || cn > 32000 || !tris) {
        return FALSE;
    }
    face = calloc(tris, sizeof *face);
    mem = BakeAlloc(vn*(sizeof(HuVecF)+2*sizeof(float)) + nn*sizeof(HuVecF) + sn*sizeof(HuVec2f) + cn*sizeof(GXColor) + 64);
    if(!face || !mem) {
        free(face);
        BakeFree(mem);
        return FALSE;
    }
    q->mem = mem;
    pos = (HuVecF *)mem;
    nrm = pos+vn;
    bind = (float *)(nrm+nn);
    st = (HuVec2f *)(bind+2*vn);
    clr = (GXColor *)(st+sn);
    vn = nn = sn = cn = tris = 0;
    memset(bone, 0, sizeof bone);
    for(i=0; i<64; i++) {
        rep[i] = -1;
    }
    for(c=0; c<copies; c++)
    for(i=0; i<r->nodeNum; i++) {
        const HSFOBJECT *o = &hsf->object[r->node[i].obj];
        const HuVecF *v;
        const s8 *s;
        HuVecF lo = { 1e30f, 1e30f, 1e30f }, hi = { -1e30f, -1e30f, -1e30f };
        Mtx m;
        float it[3][3];

        if(r->node[i].group != g) {
            continue;
        }
        PSMTXCopy((MtxPtr)world[i], m);
        if(!PSMTXInverse(m, q->inv[bones])) {
            goto bad;
        }
        for(j=0; j<3; j++) {
            for(k=0; k<3; k++) {
                it[j][k] = q->inv[bones][k][j]; /* normals: the inverse, transposed */
            }
        }
        for(j=0, v=o->mesh.vertex->data; j<o->mesh.vertex->count; j++, v++) {
            HuVecF *d = &pos[vn+j];
            PSMTXMultVec(m, (HuVecF *)v, d);
            if(d->x < lo.x) lo.x = d->x;
            if(d->y < lo.y) lo.y = d->y;
            if(d->z < lo.z) lo.z = d->z;
            if(d->x > hi.x) hi.x = d->x;
            if(d->y > hi.y) hi.y = d->y;
            if(d->z > hi.z) hi.z = d->z;
            bind[(vn+j)*2] = (float)(bones*3); /* hsfskin.c, two weights: row of the first bone + 256 * the second's */
            bind[(vn+j)*2+1] = 0.0f;
        }
        for(j=0, s=o->mesh.normal->data; j<o->mesh.normal->count; j++, s+=3) {
            HuVecF *d = &nrm[nn+j];
            float l;
            d->x = it[0][0]*s[0] + it[0][1]*s[1] + it[0][2]*s[2];
            d->y = it[1][0]*s[0] + it[1][1]*s[1] + it[1][2]*s[2];
            d->z = it[2][0]*s[0] + it[2][1]*s[1] + it[2][2]*s[2];
            l = sqrtf(d->x*d->x + d->y*d->y + d->z*d->z);
            l = l > 1e-20f ? 1.0f/l : 0.0f;
            d->x *= l; d->y *= l; d->z *= l;
        }
        if(o->mesh.st) {
            memcpy(&st[sn], o->mesh.st->data, o->mesh.st->count*sizeof(HuVec2f));
        }
        if(o->mesh.color) {
            memcpy(&clr[cn], o->mesh.color->data, o->mesh.color->count*sizeof(GXColor));
        }
        for(j=0, f=o->mesh.face->data; j<o->mesh.face->count; j++, f++) {
            const s32 num = BakeFaceTris(f), mat = f->mat & 0xFFF;
            if(rep[mat] < 0) { /* materials that look the same become one list */
                for(k=0; k<64; k++) {
                    if(rep[k] == k && BakeMatEq(&first->mesh.material[k], first->mesh.attribute, &first->mesh.material[mat], first->mesh.attribute)) {
                        break;
                    }
                }
                if(k < 64 && q->pairNum < RIG_PAIRS) {
                    q->pair[q->pairNum].a = k;
                    q->pair[q->pairNum++].b = mat;
                    rep[mat] = k;
                } else {
                    rep[mat] = mat;
                }
            }
            for(t=0; t<num; t++) {
                HSFFACEINDEX v3[3];
                HSFFACE *d = &face[tris++];
                RigCorners(f, t, v3);
                for(k=0; k<3; k++) {
                    v3[k].vertex += vn;
                    v3[k].normal += nn;
                    v3[k].st += sn;
                    v3[k].color += cn;
                }
                d->type = HSF_FACE_TRI;
                d->mat = rep[mat];
                d->index[0] = v3[0];
                d->index[2] = v3[1];
                d->index[1] = v3[2];
            }
        }
        bone[bones].target = bones;
        bone[bones].pos = vn;
        bone[bones].posNum = o->mesh.vertex->count;
        bone[bones].normal = nn;
        bone[bones].normalNum = o->mesh.normal->count;
        q->ball[bones][0] = 0.5f*(lo.x+hi.x);
        q->ball[bones][1] = 0.5f*(lo.y+hi.y);
        q->ball[bones][2] = 0.5f*(lo.z+hi.z);
        q->ball[bones][3] = 0.5f*sqrtf((hi.x-lo.x)*(hi.x-lo.x) + (hi.y-lo.y)*(hi.y-lo.y) + (hi.z-lo.z)*(hi.z-lo.z));
        vn += o->mesh.vertex->count;
        nn += o->mesh.normal->count;
        sn += o->mesh.st ? o->mesh.st->count : 0;
        cn += o->mesh.color ? o->mesh.color->count : 0;
        bones++;
    }
    host_gx_notify_write_data(mem, (u8 *)(clr+cn) - mem);

    for(i=k=0; i<64; i++) {
        k += rep[i] == i;
    }
    if(copies == 1 && bones < rigWorth*k) { /* hsfdirect.inc draws the single parts for less */
        goto bad;
    }
    q->skin.kind = HSFSKIN_PALETTE;
    q->skin.boneNum = bones;
    q->skin.vtx = pos;
    q->skin.nrm = nrm;
    q->skin.bind = bind;
    q->skin.pal = q->pal;
    q->skin.ball = q->ball;
    q->cd = *(HSFCONSTDATA *)first->constData;
    q->cd.attr = attr;
    q->cd.bakeF = BakeSerial(); /* float normals */
    q->cd.triCnt = tris;
    q->cd.e2BoundsOk = q->cd.e2RunOk = 0;
    q->cd.e2RunNum = 0;
    q->cd.e2RunBox = NULL;
    q->cd.skin = &q->skin;
    q->cd.lod = NULL;
    q->cd.lodLast[0] = q->cd.lodLast[1] = 0;
    q->obj.name = "rig";
    q->obj.type = HSF_OBJ_MESH;
    q->obj.constData = &q->cd;
    q->obj.flags = first->flags & ~(HSF_MATERIAL_DISPOFF|HSF_MATERIAL_BBOARD);
    q->obj.mesh = first->mesh;
    q->obj.mesh.childNum = 0;
    q->buf[1].count = vn; q->buf[1].data = pos; q->obj.mesh.vertex = &q->buf[1];
    q->buf[2].count = nn; q->buf[2].data = nrm; q->obj.mesh.normal = &q->buf[2];
    q->buf[3].count = sn; q->buf[3].data = st;  q->obj.mesh.st = sn ? &q->buf[3] : NULL;
    q->buf[4].count = cn; q->buf[4].data = clr; q->obj.mesh.color = cn ? &q->buf[4] : NULL;
    /* the lists: hsflod.c reads faces and bones now, by copy */
    memset(&cenv, 0, sizeof cenv);
    cenv.singleData = bone;
    cenv.singleCount = bones;
    memset(&fake, 0, sizeof fake);
    fake.cenvNum = 1;
    faceBuf.name = NULL;
    faceBuf.count = tris;
    faceBuf.data = face;
    q->obj.mesh.face = &faceBuf;
    q->obj.mesh.cenvNum = 1;
    q->obj.mesh.cenv = &cenv;
    q->cd.lod = Hu3DLodMake(&fake, &q->obj, &q->cd, TRUE);
    q->obj.mesh.cenv = NULL;
    q->obj.mesh.cenvNum = 0;
    q->buf[0].count = 0;
    q->buf[0].data = q->buf; /* never drawn from: hsflod.c's lists are */
    q->obj.mesh.face = &q->buf[0];
    free(face);
    if(rigLog) {
        fprintf(stderr, "[rig] %s: %d copies, %d parts, %d triangles, %d vertices, %d materials joined%s\n", first->name ? first->name : "?", (int)copies, (int)bones, (int)tris, (int)vn,
            (int)q->pairNum, q->cd.lod ? "" : ": no lists");
    }
    return q->cd.lod != NULL;
bad:
    free(face);
    return FALSE;
}

static void RigFill(RIG *r, HU3DMODEL *modelP)
{
    HSFDATA *hsf = modelP->hsf;
    Mtx *world;
    u32 attr[RIG_GROUPS];
    s32 i, k, tris = 0, meshes = 0;

    RigEmpty(r);
    r->tries++;
    r->retryAt = GlobalCounter + 120;
    if(!RigWalk(r, modelP, hsf->root, -1, &tris) || tris > RIG_TRIS) {
        r->tries = 100; /* that will not change */
        return;
    }
    r->tris = tris;
    r->has = calloc(hsf->objectNum, 1);
    if(!r->has) {
        return;
    }
    for(i=0; i<r->nodeNum; i++) { /* parts that are set up alike go together */
        RIGNODE *n = &r->node[i];
        HSFOBJECT *o = &hsf->object[n->obj];
        if(n->group < 0) {
            continue;
        }
        for(k=0; k<r->groupNum; k++) {
            const HSFOBJECT *f = &hsf->object[r->group[k]->first];
            if(attr[k] == n->attr && !((f->flags ^ n->flags) & ~HSF_MATERIAL_DISPOFF) && f->mesh.material == o->mesh.material
                && f->mesh.attribute == o->mesh.attribute && r->group[k]->skin.boneNum < RIG_BONES
                && ((const HSFCONSTDATA *)f->constData)->hiliteMap == ((const HSFCONSTDATA *)o->constData)->hiliteMap) {
                break;
            }
        }
        if(k == r->groupNum) {
            if(k == RIG_GROUPS || !(r->group[k] = calloc(1, sizeof(RIGGROUP)))) {
                n->group = -1;
                r->restF = TRUE;
                continue;
            }
            r->group[k]->first = n->obj;
            attr[k] = n->attr;
            r->groupNum++;
        }
        meshes++;
        n->group = k;
        n->bone = r->group[k]->skin.boneNum++;
        r->has[n->obj] = 1;
    }
    for(k=i=0; k<r->groupNum; k++) {
        r->group[k]->parts = r->group[k]->skin.boneNum;
        i = r->group[k]->parts > i ? r->group[k]->parts : i;
    }
    if(r->copies > 1) {
        r->copies = i == 0 ? 0 : r->copies*i > RIG_BONES ? RIG_BONES/i : r->copies;
        r->copies = r->copies*tris > RIG_TRIS ? RIG_TRIS/tris : r->copies;
        if(r->copies < 2) {
            return;
        }
    } else if(meshes < 4 || meshes - r->groupNum < 3) {
        return; /* nothing to gain now */
    }
    world = malloc(r->nodeNum*sizeof(Mtx));
    if(!world) {
        return;
    }
    for(i=0; i<r->nodeNum; i++) {
        Mtx id;
        PSMTXIdentity(id);
        E2ApplyTrsMtx(world[i], r->node[i].parent < 0 ? id : world[r->node[i].parent], &hsf->object[r->node[i].obj].mesh.base);
    }
    for(k=0; k<r->groupNum; k++) {
        if((r->copies > 1 || r->group[k]->skin.boneNum > 1) && RigGroupBuild(r, hsf, k, (const Mtx *)world, attr[k])) {
            r->dead = FALSE;
            continue;
        }
        r->group[k]->off = TRUE;
        r->restF = TRUE;
        for(i=0; i<r->nodeNum; i++) {
            if(r->node[i].group == k) {
                r->node[i].group = -1;
                r->has[r->node[i].obj] = 0;
            }
        }
    }
    free(world);
}

/* the parts drawn by the rig: the walk leaves them out */
static BOOL RigHas(HSFOBJECT *objPtr, HU3DMODEL *modelP)
{
    return rigCur && hookIdx == HU3D_MODELID_NONE && rigCur[objPtr - modelP->hsf->object];
}

/* Hu3DDraw: TRUE when the model has been drawn */
static BOOL RigDraw(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale)
{
    static Mtx world[RIG_NODES];
    static HU3DDRAWOBJ drawObj;
    const s32 id = modelP - Hu3DData;
    HSFDATA *hsf = modelP->hsf;
    RIG *r;
    Mtx one;
    s32 i, k;

    if(rigOn <= 0) {
        if(rigOn == 0) {
            return FALSE;
        }
        rigOn = PortCfgInt("MP5_RIG", 1) != 0 && PortCfgInt("MP5_GPU_SKIN", 1) == 1;
        rigLog = PortCfgInt("MP5_RIG_LOG", 0);
        rigWorth = PortCfgInt("MP5_RIG_WORTH", PortCfgInt("MP5_HSF_DIRECT", 1) ? 8 : 0);
        if(!rigOn) {
            return FALSE;
        }
    }
    if(modelP->motId == HU3D_MOTID_NONE || hsf->cenvNum != 0 || modelP->projBit != 0 || modelP->matHook || modelP->motIdShape != HU3D_MOTID_NONE
        || (modelP->attr & (BAKE_MODEL_NO|HU3D_ATTR_CLUSTER_ON|HU3D_ATTR_REFLECT_MODEL))) {
        return FALSE;
    }
    if(rigOf[id].hsf != hsf) {
        const void *key = NULL;
        if(rigOf[id].rig && --rigOf[id].rig->refs == 0) {
            RigFree(rigOf[id].rig);
        }
        rigOf[id].rig = NULL;
        rigOf[id].hsf = hsf;
        for(i=0; i<hsf->objectNum && !key; i++) {
            if(hsf->object[i].type == HSF_OBJ_MESH && hsf->object[i].mesh.vertex) {
                key = hsf->object[i].mesh.vertex->data;
            }
        }
        if(!key) {
            return FALSE;
        }
        for(r=rigList; r && (r->key != key || r->objNum != hsf->objectNum); r=r->next);
        if(!r) {
            r = calloc(1, sizeof *r);
            if(!r) {
                return FALSE;
            }
            r->key = key;
            r->objNum = hsf->objectNum;
            r->next = rigList;
            rigList = r;
            RigFill(r, modelP);
        }
        r->refs++;
        rigOf[id].rig = r;
        rigOf[id].moved = 0;
        rigOf[id].pose = 0;
    }
    r = rigOf[id].rig;
    if(!r) {
        return FALSE;
    }
    if((r->dead || r->miss > 120) && r->tries < 8 && (s32)(GlobalCounter - r->retryAt) >= 0) {
        RigFill(r, modelP);
    }
    if(r->dead) {
        return FALSE;
    }
    if(r->tris > RIG_TRIS_MOVED && !rigOf[id].moved) { /* a large one that has a motion but stands still is for hsfbake.inc */
        u32 h = 1;
        for(i=0; i<r->nodeNum; i++) {
            const u32 *t = (const u32 *)&hsf->object[r->node[i].obj].mesh.curr;
            for(k=0; k<(s32)(sizeof(HSFTRANSFORM)/4); k++) {
                h = (h ^ t[k]) * 0x01000193u;
            }
        }
        h |= 1;
        if(rigOf[id].pose == 0 || rigOf[id].pose == h) {
            rigOf[id].pose = h;
            return FALSE;
        }
        rigOf[id].moved = 1;
    }
    for(k=0; k<r->groupNum; k++) {
        const RIGGROUP *q = r->group[k];
        const HSFOBJECT *f = &hsf->object[q->first];
        if(q->off) {
            continue;
        }
        if(!Hu3DLodReady(q->cd.lod)) {
            return FALSE;
        }
        for(i=0; i<q->pairNum; i++) {
            if(!BakeMatEq(&f->mesh.material[q->pair[i].a], f->mesh.attribute, &f->mesh.material[q->pair[i].b], f->mesh.attribute)) {
                r->miss++;
                return FALSE;
            }
        }
    }
    for(i=0; i<r->nodeNum; i++) {
        const RIGNODE *n = &r->node[i];
        const HSFOBJECT *o = &hsf->object[n->obj];
        if(n->group >= 0) {
            const HSFCONSTDATA *cd = o->constData;
            if(RigAttr(modelP, o) != n->attr || ((o->flags ^ n->flags) & ~HSF_MATERIAL_DISPOFF) || cd->hookMdlId != HU3D_MODELID_NONE) {
                r->miss++;
                return FALSE;
            }
        }
    }
    r->miss = 0;
    PSMTXIdentity(one);
    for(i=0; i<r->nodeNum; i++) {
        const RIGNODE *n = &r->node[i];
        HSFOBJECT *o = &hsf->object[n->obj];
        E2ApplyTrsMtx(world[i], n->parent < 0 ? one : world[n->parent], &o->mesh.curr);
        if(n->group >= 0) {
            RIGGROUP *q = r->group[n->group];
            if((o->flags & HSF_MATERIAL_DISPOFF) || (((const HSFCONSTDATA *)o->constData)->attr & HU3D_CONST_DISPOFF)) {
                memset(q->pal[n->bone], 0, sizeof(Mtx));
            } else {
                PSMTXConcat(world[i], q->inv[n->bone], q->pal[n->bone]);
            }
        }
    }
    for(k=0; k<r->groupNum; k++) {
        RIGGROUP *q = r->group[k];
        const HSFOBJECT *f = &hsf->object[q->first];
        if(q->off || !Hu3DGpuSkinInside(&q->skin, mtx, e2OffTw, e2OffTh, e2OffNear, e2OffFar)) {
            continue;
        }
        Hu3DGpuSkinPosed(&q->skin);
        drawObj.model = modelP;
        drawObj.object = &q->obj;
        drawObj.scale = *scale;
        PSMTXCopy(mtx, drawObj.matrix);
        q->obj.mesh.material = f->mesh.material;
        q->obj.mesh.attribute = f->mesh.attribute;
        q->cd.hiliteMap = ((const HSFCONSTDATA *)f->constData)->hiliteMap;
        ObjDraw(&drawObj);
    }
    if(r->restF) {
        rigCur = r->has;
        objCall(modelP, hsf->root);
        rigCur = NULL;
    }
    return TRUE;
}

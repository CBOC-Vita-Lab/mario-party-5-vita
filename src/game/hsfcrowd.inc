/* Crowds (port, included by hsfdraw.c after hsfrig.inc; MP5_CROWD, default 1): many copies of one small model in a view (the 38 buoys of m511, the
 * 112 bob-ombs of m526, the spectators of m580) are drawn together: one mesh that holds the model several times, each copy with bones of its
 * own, so a draw takes up to 60 parts instead of one.
 *
 * Copies are models made by Hu3DModelLink or loaded again from the same file (compared by content).  While a layer's models are walked a copy
 * only works out its matrices (view included) and is queued; at the end of the layer the queue is drawn, nearest first.  Only solid parts are
 * taken (the rules of hsfrig.inc), so the order does not matter; translucent parts are left to the usual walk.  A copy that is not like the
 * others in that picture (material, attributes, light) is drawn the old way.  The shadow pass is as before.
 * Copies that show the same moment of the same motion share its matrices, and the motion is run for the first of them only; on undrawn steps
 * for none (MP5_CROWD_POSE=0: for all, as before).  When the game asks for the place of a part (Hu3DModelObjMtxGet) the motion that was left out
 * is run there and then, with the time it had.  A model whose parts the game holds pointers to (Hu3DModelObjPtrGet) is never taken.
 * MP5_CROWD=1 only in the minigames that need it and whose code was read for this (crowdOvl); 2 everywhere (tests); 0 off.
 * MP5_CROWD_FINE=n: levels of the lists are chosen as if the crowd were n % of its size (default 600: hardly any difference to the full lists; 100: up to a pixel, fewer triangles).
 * MP5_CROWD_CHECK=1 compares every part with where the usual walk puts it, and what is left out with the view ("[crowd] WRONG"; slow).
 * MP5_CROWD_LOG=1 counts on stderr. */
extern int gPortDrawSkip; /* skip_draw.h */
#define CROWD_KINDS 32
#define CROWD_MIN 3         /* fewer in a view: the old way */
#define CROWD_QUEUE 160
#define CROWD_POOL 1536
#define CROWD_MATS 24
#define CROWD_POSES 32
#define CROWD_CHECK 8       /* steps between two full comparisons of a copy that nobody reported as changed */
#define CROWD_MODEL_NO (BAKE_MODEL_NO|HU3D_ATTR_CLUSTER_ON|HU3D_ATTR_REFLECT_MODEL|HU3D_ATTR_HILITE|HU3D_ATTR_ZWRITE_OFF|HU3D_ATTR_LLIGHT|HU3D_ATTR_TOON_MAP \
    |HU3D_ATTR_COLOR_NOUPDATE)
/* attributes that change how a model is drawn */
#define CROWD_MODEL_SAME (HU3D_ATTR_SHADOW|HU3D_ATTR_TEX_NEAR|HU3D_ATTR_CULL_FRONT)

typedef struct CrowdKind_s {
    u32 shallow;            /* 0: free */
    u64 deep;
    const void *deepVtx;    /* the first mesh's vertices of the model the sum was made of */
    s32 members;
    s32 tries;
    u32 retryAt;
    RIG *rig[2];            /* many copies, few */
    s32 parts;              /* bones a copy */
    s32 matNum;
    u8 mat[CROWD_MATS];
    s16 rep;                /* the model whose materials are used */
    s32 miss;
    s16 missModel;
    u32 gen;                /* counts up when a member's look may have changed */
    u8 hold[HU3D_CAM_MAX];  /* pictures until this view counts again how many it sees */
    u8 lodLast[HU3D_CAM_MAX][4];
    s32 num, seen;
    BOOL triedF;
    struct { u16 pal; float z, scale; } q[CROWD_QUEUE];
    Mtx *poseMtx;           /* CROWD_POSES times: the parts in the model's space, a hidden one all zero */
    HuVecF *posePos;        /* the same number: where a part that always faces the camera is */
    u8 *board;              /* one byte a part: it faces the camera */
    s32 poseNum;
    u32 poseCounter;
    struct { u64 mot; float time; u32 kept; BOOL doneF; float ball[4]; } pose[CROWD_POSES];
} CROWDKIND;

static CROWDKIND crowdKind[CROWD_KINDS];
static struct {
    HSFDATA *hsf;
    const HSFDATA *motHsf;  /* the motion that motSum was made of */
    u32 checked, gen;       /* when its materials and parts were compared in full */
    u32 kept;               /* CrowdKept, 0: not known */
    const HSFDATA *motRun;  /* the motion that was run last: what it sets for good is set */
    u64 motSum;             /* 0: one that moves more than parts */
    u32 poseCounter;        /* the step that `pose` belongs to */
    s8 kind;
    s8 pose;                /* number in the kind's list, -1: none */
    u8 same;
    BOOL staleF;            /* its motion was left out in the last step: this one, at this time */
    HU3DMOTID staleMot;
    const HSFDATA *staleHsf;
    float staleTime;
    BOOL readF;             /* the game has pointers to its parts */
    const void *vtx;        /* its first mesh's vertices */
    BOOL drawnF;            /* drawn in a crowd the last time */
} crowdOf[HU3D_MODEL_MAX]; /* same: 0 not compared yet, 1 yes, 2 no */
static Mtx crowdPal[CROWD_POOL];
static s32 crowdPalNum, crowdOn = -1, crowdLog, crowdPoseOn, crowdCheck;
static float crowdFine = 6.0f; /* levels of the lists (hsflod.c) as for something so many times nearer */
static u32 crowdStat[5]; /* pictures, models, draws, motions left out, motions run */

static u64 CrowdSum(u64 h, const void *data, u32 bytes)
{
    const u32 *p = data;
    u32 n;
    for(n=bytes >> 2; n; n--, p++) {
        h = (h ^ *p) * 0x100000001B3ull + (h >> 29);
    }
    return h;
}

static HSFOBJECT *CrowdFirst(HSFDATA *hsf)
{
    s32 i;
    for(i=0; i<hsf->objectNum; i++) {
        if(hsf->object[i].type == HSF_OBJ_MESH && hsf->object[i].mesh.vertex && hsf->object[i].mesh.vertex->data) {
            return &hsf->object[i];
        }
    }
    return NULL;
}

/* counts only; 0: not a model for this */
static u32 CrowdShallow(HSFDATA *hsf)
{
    u64 h = 1;
    s32 i, tris = 0;
    if(hsf->cenvNum != 0 || hsf->objectNum > RIG_NODES || !CrowdFirst(hsf)) {
        return 0;
    }
    for(i=0; i<hsf->objectNum; i++) {
        const HSFOBJECT *o = &hsf->object[i];
        u32 v[4] = { o->type, o->flags, 0, 0 };
        if(o->type == HSF_OBJ_MESH) {
            if(!o->mesh.vertex || !o->mesh.face || o->mesh.shapeNum || o->mesh.clusterNum) {
                return 0;
            }
            v[1] &= ~HSF_MATERIAL_DISPOFF;
            v[2] = o->mesh.vertex->count;
            v[3] = o->mesh.face->count;
            tris += o->mesh.face->count;
        }
        h = CrowdSum(h, v, sizeof v);
    }
    if(tris > RIG_TRIS/2) {
        return 0;
    }
    return (u32)(h ^ (h >> 32)) | 1;
}

/* everything the mesh is made of */
static u64 CrowdDeep(HSFDATA *hsf)
{
    u64 h = 1;
    s32 i, k;
    for(i=0; i<hsf->objectNum; i++) {
        const HSFOBJECT *o = &hsf->object[i];
        const HSFMESH *m = &o->mesh;
        if(o->type != HSF_OBJ_MESH && o->type != HSF_OBJ_JOINT && o->type != HSF_OBJ_NULL1 && o->type != HSF_OBJ_NULL2 && o->type != HSF_OBJ_NULL3
            && o->type != HSF_OBJ_ROOT) {
            continue;
        }
        h = CrowdSum(h, &m->base, sizeof m->base);
        h = CrowdSum(h, &m->childNum, sizeof m->childNum);
        if(o->type != HSF_OBJ_MESH) {
            continue;
        }
        h = CrowdSum(h, m->vertex->data, m->vertex->count*sizeof(HuVecF));
        if(m->normal) h = CrowdSum(h, m->normal->data, m->normal->count*3);
        if(m->st) h = CrowdSum(h, m->st->data, m->st->count*sizeof(HuVec2f));
        if(m->color) h = CrowdSum(h, m->color->data, m->color->count*sizeof(GXColor));
        for(k=0; k<m->face->count; k++) {
            const HSFFACE *f = &((const HSFFACE *)m->face->data)[k];
            u32 v[2] = { (u32)(u16)f->type << 16 | (u16)f->mat, 0 };
            h = CrowdSum(h, v, 4);
            h = CrowdSum(h, f->index, ((f->type & 7) == HSF_FACE_QUAD ? 4 : 3)*sizeof f->index[0]);
            if((f->type & 7) == HSF_FACE_TRISTRIP) {
                h = CrowdSum(h, f->strip.data, f->strip.count*sizeof f->index[0]);
            }
        }
    }
    for(i=0; i<hsf->bitmapNum; i++) {
        const HSFBITMAP *b = &hsf->bitmap[i];
        u32 v[3] = { (u32)b->dataFmt << 8 | b->pixSize, (u32)(u16)b->sizeX << 16 | (u16)b->sizeY, (u16)b->palSize };
        h = CrowdSum(h, v, sizeof v);
        if(b->data) h = CrowdSum(h, b->data, (u32)b->sizeX*b->sizeY*b->pixSize/8);
        if(b->palData) h = CrowdSum(h, b->palData, (u32)b->palSize*2);
    }
    return h;
}

static void CrowdKindEmpty(CROWDKIND *c)
{
    s32 i;
    for(i=0; i<2; i++) {
        if(c->rig[i]) {
            RigEmpty(c->rig[i]);
            free(c->rig[i]);
        }
    }
    free(c->poseMtx);
    free(c->posePos);
    free(c->board);
    memset(c, 0, sizeof *c);
}

static void CrowdMotForget(const HSFDATA *hsf);
static void CrowdKill(HU3DMODELID modelId)
{
    CrowdMotForget(Hu3DData[modelId].hsf);
    crowdOf[modelId].readF = crowdOf[modelId].staleF = crowdOf[modelId].drawnF = FALSE;
    if(crowdOf[modelId].hsf) {
        const s32 k = crowdOf[modelId].kind;
        crowdOf[modelId].hsf = NULL;
        if(k >= 0) {
            if(crowdKind[k].rep == modelId) {
                crowdKind[k].rep = -1;
            }
            if(crowdOf[modelId].vtx == crowdKind[k].deepVtx) { /* another file may be loaded to this address */
                crowdKind[k].deepVtx = crowdKind;
            }
            if(--crowdKind[k].members == 0) {
                CrowdKindEmpty(&crowdKind[k]);
            }
        }
    }
}

static void CrowdJoin(HU3DMODELID id, HSFDATA *hsf)
{
    const u32 sum = CrowdShallow(hsf);
    s32 i, at = -1;
    CrowdKill(id);
    crowdOf[id].hsf = hsf;
    crowdOf[id].motHsf = crowdOf[id].motRun = NULL;
    crowdOf[id].motSum = 0;
    crowdOf[id].checked = GlobalCounter-CROWD_CHECK;
    crowdOf[id].kept = 0;
    crowdOf[id].poseCounter = GlobalCounter-1;
    crowdOf[id].kind = crowdOf[id].pose = -1;
    crowdOf[id].vtx = NULL;
    crowdOf[id].same = 0;
    crowdOf[id].staleF = crowdOf[id].drawnF = FALSE;
    if(!sum) {
        return;
    }
    for(i=0; i<CROWD_KINDS; i++) {
        if(crowdKind[i].shallow == sum) {
            at = i;
            break;
        }
        if(at < 0 && !crowdKind[i].shallow) {
            at = i;
        }
    }
    if(at < 0) {
        return;
    }
    if(!crowdKind[at].shallow) {
        crowdKind[at].shallow = sum;
        crowdKind[at].rep = -1;
    }
    crowdKind[at].members++;
    crowdOf[id].kind = at;
}

static RIG *CrowdRig(HU3DMODEL *modelP, s32 copies)
{
    RIG *r = calloc(1, sizeof *r);
    if(r) {
        r->copies = copies;
        RigFill(r, modelP);
        if(r->dead) {
            RigEmpty(r);
            free(r);
            r = NULL;
        }
    }
    return r;
}

static void CrowdRigsDrop(CROWDKIND *c)
{
    s32 i;
    for(i=0; i<2; i++) {
        if(c->rig[i]) {
            RigEmpty(c->rig[i]);
            free(c->rig[i]);
            c->rig[i] = NULL;
        }
    }
}

static void CrowdBuild(CROWDKIND *c, HU3DMODEL *modelP)
{
    HSFDATA *hsf = modelP->hsf;
    s32 i, k;
    c->tries++;
    c->retryAt = GlobalCounter+240;
    c->rig[0] = CrowdRig(modelP, RIG_BONES);
    if(!c->rig[0]) {
        return;
    }
    if(c->rig[0]->copies >= 6) {
        c->rig[1] = CrowdRig(modelP, c->rig[0]->copies/3);
        if(c->rig[1] && (c->rig[1]->groupNum != c->rig[0]->groupNum || c->rig[1]->nodeNum != c->rig[0]->nodeNum
            || memcmp(c->rig[1]->node, c->rig[0]->node, c->rig[0]->nodeNum*sizeof(RIGNODE)) != 0)) {
            RigEmpty(c->rig[1]);
            free(c->rig[1]);
            c->rig[1] = NULL;
        }
    }
    for(c->parts=k=0; k<c->rig[0]->groupNum; k++) {
        c->parts += c->rig[0]->group[k]->parts;
    }
    free(c->poseMtx);
    c->poseMtx = malloc(CROWD_POSES*c->parts*sizeof(Mtx));
    free(c->posePos);
    c->posePos = malloc(CROWD_POSES*c->parts*sizeof(HuVecF));
    free(c->board);
    c->board = calloc(c->parts, 1);
    if(!c->poseMtx || !c->posePos || !c->board) {
        CrowdRigsDrop(c);
        return;
    }
    for(i=k=0; k<c->rig[0]->groupNum; i+=c->rig[0]->group[k]->parts, k++) {
        s32 j;
        for(j=0; j<c->rig[0]->nodeNum; j++) {
            const RIGNODE *n = &c->rig[0]->node[j];
            if(n->group == k && (n->flags & HSF_MATERIAL_BBOARD)) {
                c->board[i+n->bone] = 1;
            }
        }
    }
    c->poseNum = 0;
    c->matNum = 0;
    for(i=0; i<c->rig[0]->nodeNum; i++) { /* the materials its parts use */
        const RIGNODE *n = &c->rig[0]->node[i];
        if(n->group >= 0) {
            const HSFBUFFER *face = hsf->object[n->obj].mesh.face;
            for(k=0; k<face->count; k++) {
                const s32 mat = ((const HSFFACE *)face->data)[k].mat & 0xFFF;
                s32 j;
                for(j=0; j<c->matNum && c->mat[j] != mat; j++);
                if(j == c->matNum) {
                    if(j == CROWD_MATS) {
                        CrowdRigsDrop(c);
                        c->tries = 100;
                        return;
                    }
                    c->mat[c->matNum++] = mat;
                }
            }
        }
    }
    c->rep = modelP - Hu3DData;
}

static BOOL CrowdRigReady(const RIG *r)
{
    s32 k;
    for(k=0; r && k<r->groupNum; k++) {
        if(!r->group[k]->off && !Hu3DLodReady(r->group[k]->cd.lod)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* the same as BakeAttrEq, but the bitmaps may be copies (CrowdDeep looked into them) */
static BOOL CrowdAttrEq(const HSFATTRIBUTE *a, const HSFATTRIBUTE *b)
{
    return a == b || (!a->animWorkP && !b->animWorkP && a->kColor == b->kColor && a->unk20 == b->unk20 && a->unk8[2] == b->unk8[2]
        && a->nbtTpLvl == b->nbtTpLvl && a->scale.x == b->scale.x && a->scale.y == b->scale.y && a->trans.x == b->trans.x && a->trans.y == b->trans.y
        && a->wrapS == b->wrapS && a->wrapT == b->wrapT && a->maxLod == b->maxLod && a->flag == b->flag
        && (a->bitmap == b->bitmap || (a->bitmap && b->bitmap && a->bitmap->dataFmt == b->bitmap->dataFmt && a->bitmap->sizeX == b->bitmap->sizeX
            && a->bitmap->sizeY == b->bitmap->sizeY && a->bitmap->palSize == b->bitmap->palSize && a->bitmap->maxLod == b->bitmap->maxLod
            && memcmp(&a->bitmap->tint, &b->bitmap->tint, sizeof(GXColor)) == 0)));
}

static BOOL CrowdMatEq(const HSFMATERIAL *a, const HSFATTRIBUTE *aa, const HSFMATERIAL *b, const HSFATTRIBUTE *ba)
{
    s32 i;
    if(a == b && aa == ba) {
        return TRUE;
    }
    if(a->pass != b->pass || a->vtxMode != b->vtxMode || memcmp(a->litColor, b->litColor, 6) != 0 || a->hiliteScale != b->hiliteScale
        || a->invAlpha != b->invAlpha || a->refAlpha != b->refAlpha || a->flags != b->flags || a->attrNum != b->attrNum) {
        return FALSE;
    }
    for(i=0; i<(s32)a->attrNum; i++) {
        if(!CrowdAttrEq(&aa[a->attr[i]], &ba[b->attr[i]])) {
            return FALSE;
        }
    }
    return TRUE;
}

static BOOL CrowdModelLike(const HU3DMODEL *m, const HU3DMODEL *rep)
{
    return !((m->attr ^ rep->attr) & CROWD_MODEL_SAME) && m->ambR == rep->ambR && m->ambG == rep->ambG && m->ambB == rep->ambB
        && m->reflectType == rep->reflectType && m->camInfoBit == rep->camInfoBit;
}

/* may this model be drawn with the representative's materials? */
static BOOL CrowdLike(const CROWDKIND *c, const HU3DMODEL *m, const HU3DMODEL *rep)
{
    const RIG *r = c->rig[0];
    const HSFOBJECT *mo = &m->hsf->object[r->group[0]->first], *ro = &rep->hsf->object[r->group[0]->first];
    s32 i;
    if(m == rep) {
        return TRUE;
    }
    for(i=0; i<c->matNum; i++) {
        if(!CrowdMatEq(&mo->mesh.material[c->mat[i]], mo->mesh.attribute, &ro->mesh.material[c->mat[i]], ro->mesh.attribute)) {
            return FALSE;
        }
    }
    for(i=0; i<r->groupNum; i++) {
        if(((const HSFCONSTDATA *)m->hsf->object[r->group[i]->first].constData)->hiliteMap
            != ((const HSFCONSTDATA *)rep->hsf->object[r->group[i]->first].constData)->hiliteMap) {
            return FALSE;
        }
    }
    return TRUE;
}

/* what a motion does, 0 if it does more than move parts */
static u64 CrowdMotSum(const HSFDATA *hsf)
{
    const HSFMOTION *mot = hsf->motion;
    BOOL hideF = FALSE;     /* bit 1 of the result: parts come and go */
    u64 h = 1;
    s32 i;
    if(!mot) {
        return 0;
    }
    for(i=0; i<mot->numTracks; i++) {
        const HSFTRACK *t = &mot->track[i];
        u32 v[5] = { (u32)t->type << 16 | t->target, (u32)t->index << 16 | t->channel, (u32)t->curveType << 16 | t->numKeyframes, 0, 0 };
        if(t->type != HSF_TRACK_TRANSFORM || t->channel == HSF_CHANNEL_MORPH
            || (t->channel == HSF_CHANNEL_LOCK && t->curveType != HSF_CURVE_CONST)) { /* (a constant lock stays as the first run left it: motRun) */
            if(crowdLog) {
                fprintf(stderr, "[crowd] a motion is always run: track %d of %d has type %d, channel %d, curve %d\n", (int)i, (int)mot->numTracks, (int)t->type,
                    (int)t->channel, (int)t->curveType);
            }
            return 0;
        }
        if(t->curveType == HSF_CURVE_CONST) {
            memcpy(&v[3], &t->value, 4);
        } else if(t->curveType == HSF_CURVE_LINEAR || t->curveType == HSF_CURVE_STEP || t->curveType == HSF_CURVE_BEZIER) {
            h = CrowdSum(h, t->data, t->numKeyframes*(t->curveType == HSF_CURVE_BEZIER ? 16 : 8));
        } else {
            return 0;
        }
        h = CrowdSum(h, v, sizeof v);
        hideF |= t->channel == HSF_CHANNEL_DISPOFF && t->curveType != HSF_CURVE_CONST;
    }
    return (h & ~2ull) | 1 | (hideF ? 2 : 0);
}

static void CrowdFresh(HU3DMODELID id)
{
    if(crowdOf[id].staleF) {
        crowdOf[id].staleF = FALSE;
        if(crowdOf[id].hsf == Hu3DData[id].hsf && Hu3DMotion[crowdOf[id].staleMot].hsf == crowdOf[id].staleHsf) {
            Hu3DMotionExec(id, crowdOf[id].staleMot, crowdOf[id].staleTime, FALSE);
        }
    }
}

/* the game asks where a part of this model is */
void Hu3DCrowdRead(HU3DMODELID id)
{
    CrowdFresh(id);
}

/* the game gets a pointer to a part of this model: it may read or write it at any time from now on */
void Hu3DCrowdHeld(HU3DMODELID id)
{
    CrowdFresh(id);
    crowdOf[id].readF = TRUE;
}

/* a file is freed: another one may come to its address */
static void CrowdMotForget(const HSFDATA *hsf)
{
    s32 i;
    for(i=0; i<HU3D_MODEL_MAX; i++) {
        if(crowdOf[i].motHsf == hsf) {
            crowdOf[i].motHsf = NULL;
        }
        if(crowdOf[i].motRun == hsf) {
            crowdOf[i].motRun = NULL;
        }
    }
}

/* before a motion is freed */
void Hu3DCrowdMotionKill(HU3DMOTID motId)
{
    s32 i;
    for(i=0; i<HU3D_MODEL_MAX; i++) {
        if(crowdOf[i].staleF && crowdOf[i].staleMot == motId) {
            CrowdFresh(i);
        }
    }
    CrowdMotForget(Hu3DMotion[motId].hsf);
}

/* a material, an attribute or a hook of this model was changed by hsfman.c */
void Hu3DCrowdDirty(HU3DMODELID id)
{
    if(crowdOf[id].hsf && crowdOf[id].kind >= 0) {
        crowdOf[id].checked = GlobalCounter-CROWD_CHECK;
        crowdOf[id].kept = 0;
        if(crowdKind[crowdOf[id].kind].rep == id) {
            crowdKind[crowdOf[id].kind].gen++;
        }
    }
}

static BOOL CrowdLeaveOut(HU3DMODELID id)
{
    crowdStat[3]++;
    crowdOf[id].staleF = TRUE;
    crowdOf[id].staleMot = Hu3DData[id].motId;
    crowdOf[id].staleHsf = crowdOf[id].motHsf;
    crowdOf[id].staleTime = Hu3DData[id].motWork.time;
    return TRUE;
}

/* what a pose keeps from before its motion is run (hidden parts); 0: more than that */
static u32 CrowdKept(const RIG *r, const HSFDATA *hsf)
{
    u32 h = 1;
    s32 i;
    for(i=0; i<r->nodeNum; i++) {
        const HSFOBJECT *o = &hsf->object[r->node[i].obj];
        const HSFCONSTDATA *cd = o->constData;
        if(cd && (cd->attr & (0x3F*HU3D_CONST_FORCE_POSX))) { /* any of POSX .. ROTZ */
            return 0;
        }
        if(r->node[i].group >= 0) {
            h = h*31 + ((o->flags & HSF_MATERIAL_DISPOFF) != 0) + 2*((cd->attr & HU3D_CONST_DISPOFF) != 0);
        }
    }
    return h ? h : 1;
}

static BOOL CrowdMotion2(HU3DMODELID id)
{
    const HU3DMODEL *m = &Hu3DData[id];
    CROWDKIND *c;
    u32 kept;
    s32 i;
    crowdOf[id].staleF = FALSE;
    if(crowdOn <= 0 || !crowdPoseOn || crowdOf[id].hsf != m->hsf || !crowdOf[id].drawnF || crowdOf[id].readF || m->motIdShift != HU3D_MOTID_NONE
        || m->motIdOvl != HU3D_MOTID_NONE || m->motIdShape != HU3D_MOTID_NONE || m->timingHook
        || (m->attr & (HU3D_ATTR_CLUSTER_ON|HU3D_ATTR_CAMERA_MOTON|HU3D_ATTR_SHADOW|HU3D_ATTR_MOTION_OFF)) || (Hu3DMotion[m->motId].attr & HU3D_ATTR_MOT_RESET_LOCK)) {
        return FALSE;
    }
    if(crowdOf[id].motHsf != Hu3DMotion[m->motId].hsf) {
        crowdOf[id].motHsf = Hu3DMotion[m->motId].hsf;
        crowdOf[id].motSum = CrowdMotSum(crowdOf[id].motHsf);
    }
    if(!crowdOf[id].motSum || crowdOf[id].motRun != crowdOf[id].motHsf) {
        return FALSE;
    }
    if(gPortDrawSkip) {
        return CrowdLeaveOut(id);
    }
    c = &crowdKind[crowdOf[id].kind];
    if(!c->poseMtx || !c->rig[0]) {
        return FALSE;
    }
    kept = crowdOf[id].kept;
    if(kept == 0 || (crowdOf[id].motSum & 2)) {
        kept = crowdOf[id].kept = CrowdKept(c->rig[0], m->hsf);
        if(kept == 0) {
            return FALSE;
        }
    }
    if(c->poseCounter != GlobalCounter) {
        c->poseCounter = GlobalCounter;
        c->poseNum = 0;
    }
    for(i=0; i<c->poseNum; i++) {
        if(c->pose[i].mot == crowdOf[id].motSum && c->pose[i].time == m->motWork.time && c->pose[i].kept == kept) {
            break;
        }
    }
    if(i == CROWD_POSES) {
        return FALSE;
    }
    crowdOf[id].pose = i;
    crowdOf[id].poseCounter = GlobalCounter;
    if(i < c->poseNum) {
        if(!c->pose[i].doneF) { /* the first one has not been drawn: this one makes the matrices */
            return FALSE;
        }
        return CrowdLeaveOut(id);
    }
    crowdStat[4]++;
    c->pose[i].mot = crowdOf[id].motSum;
    c->pose[i].time = m->motWork.time;
    c->pose[i].kept = kept;
    c->pose[i].doneF = FALSE;
    c->poseNum++;
    return FALSE;
}

/* Hu3DExec, before the model's motion is run: TRUE when that can be left out */
BOOL Hu3DCrowdMotion(HU3DMODELID id)
{
    if(CrowdMotion2(id)) {
        return TRUE;
    }
    if(crowdOf[id].motRun != Hu3DMotion[Hu3DData[id].motId].hsf) {
        crowdOf[id].motRun = Hu3DMotion[Hu3DData[id].motId].hsf;
        crowdOf[id].kept = 0;
    }
    return FALSE;
}

/* the parts' matrices in the model's space.  One that faces the camera (objMesh, HSF_MATERIAL_BBOARD) is drawn unturned, with the scales down the tree
 * only, where its node is: out gets the scales, pos the place */
static void CrowdLocal(const RIG *r, HU3DMODEL *modelP, Mtx *out, HuVecF *pos)
{
    static Mtx world[RIG_NODES];
    static HuVecF size[RIG_NODES];
    HSFDATA *hsf = modelP->hsf;
    Mtx one;
    s32 base[RIG_GROUPS];
    s32 i, k;
    PSMTXIdentity(one);
    for(k=i=0; k<r->groupNum; k++) {
        base[k] = i;
        i += r->group[k]->parts;
    }
    for(i=0; i<r->nodeNum; i++) {
        const RIGNODE *n = &r->node[i];
        HSFOBJECT *o = &hsf->object[n->obj];
        const HSFTRANSFORM *t = attachMotionF ? &o->mesh.curr : &o->mesh.base;
        E2ApplyTrsMtx(world[i], n->parent < 0 ? one : world[n->parent], (HSFTRANSFORM *)t);
        size[i] = t->scale;
        if(n->parent >= 0) {
            size[i].x *= size[n->parent].x;
            size[i].y *= size[n->parent].y;
            size[i].z *= size[n->parent].z;
        }
        if(n->group >= 0) {
            const RIGGROUP *q = r->group[n->group];
            MtxPtr m = out[base[n->group]+n->bone];
            HuVecF *at = &pos[base[n->group]+n->bone];
            at->x = world[i][0][3];
            at->y = world[i][1][3];
            at->z = world[i][2][3];
            if((o->flags & HSF_MATERIAL_DISPOFF) || (((const HSFCONSTDATA *)o->constData)->attr & HU3D_CONST_DISPOFF)) {
                memset(m, 0, sizeof(Mtx));
            } else if(n->flags & HSF_MATERIAL_BBOARD) {
                for(k=0; k<4; k++) {
                    m[0][k] = size[i].x*q->inv[n->bone][0][k];
                    m[1][k] = size[i].y*q->inv[n->bone][1][k];
                    m[2][k] = size[i].z*q->inv[n->bone][2][k];
                }
            } else {
                PSMTXConcat(world[i], (MtxPtr)q->inv[n->bone], m);
            }
        }
    }
}

/* a ball round all parts of a pose, model space; radius < 0: nothing to see */
static void CrowdBall(const RIG *r, Mtx *local, const HuVecF *pos, const u8 *board, float out[4])
{
    HuVecF lo = { 1e30f, 1e30f, 1e30f }, hi = { -1e30f, -1e30f, -1e30f };
    float at[RIG_GROUPS*RIG_BONES][4];
    s32 g, k, i, j, num = 0;
    for(i=g=0; g<r->groupNum; g++) {
        const RIGGROUP *q = r->group[g];
        if(q->off) { /* could not be made: nothing of it is placed or drawn */
            i += q->parts;
            continue;
        }
        for(k=0; k<q->parts; k++, i++) {
            const float *b = q->ball[k];
            MtxPtr m = local[i];
            float *a = at[num], smax = 0.0f;
            for(j=0; j<3; j++) {
                const float l = m[0][j]*m[0][j]+m[1][j]*m[1][j]+m[2][j]*m[2][j];
                smax = l > smax ? l : smax;
            }
            if(smax == 0.0f) {
                continue;
            }
            for(j=0; j<3; j++) {
                a[j] = m[j][0]*b[0]+m[j][1]*b[1]+m[j][2]*b[2]+m[j][3];
            }
            a[3] = b[3]*sqrtf(smax)*1.15f;
            if(board[i]) { /* turns about its place */
                a[3] += sqrtf(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]);
                a[0] = pos[i].x;
                a[1] = pos[i].y;
                a[2] = pos[i].z;
            }
            if(a[0]-a[3] < lo.x) lo.x = a[0]-a[3];
            if(a[1]-a[3] < lo.y) lo.y = a[1]-a[3];
            if(a[2]-a[3] < lo.z) lo.z = a[2]-a[3];
            if(a[0]+a[3] > hi.x) hi.x = a[0]+a[3];
            if(a[1]+a[3] > hi.y) hi.y = a[1]+a[3];
            if(a[2]+a[3] > hi.z) hi.z = a[2]+a[3];
            num++;
        }
    }
    out[0] = 0.5f*(lo.x+hi.x);
    out[1] = 0.5f*(lo.y+hi.y);
    out[2] = 0.5f*(lo.z+hi.z);
    out[3] = -1.0f;
    for(i=0; i<num; i++) {
        const float x = at[i][0]-out[0], y = at[i][1]-out[1], z = at[i][2]-out[2];
        const float d = sqrtf(x*x+y*y+z*z)+at[i][3];
        out[3] = d > out[3] ? d : out[3];
    }
}

/* are its materials the representative's and its parts as they were when the mesh was made?  Looked at when something was reported, and every
 * few steps in any case; at each draw when a motion works on materials */
static BOOL CrowdSame(CROWDKIND *c, HU3DMODEL *modelP, const HU3DMODEL *rep)
{
    const s32 id = modelP - Hu3DData;
    const RIG *r = c->rig[0];
    const HSFDATA *hsf = modelP->hsf;
    const u32 age = GlobalCounter-crowdOf[id].checked;
    s32 i;
    if(age < CROWD_CHECK && crowdOf[id].gen == c->gen && (modelP->motId == HU3D_MOTID_NONE || crowdOf[id].motSum)
        && (rep->motId == HU3D_MOTID_NONE || crowdOf[c->rep].motSum)) {
        return TRUE;
    }
    if(!CrowdLike(c, modelP, rep)) {
        c->miss++;
        c->missModel = id;
        return FALSE;
    }
    for(i=0; i<r->nodeNum; i++) {
        const RIGNODE *n = &r->node[i];
        if(n->group >= 0) {
            const HSFOBJECT *o = &hsf->object[n->obj];
            const HSFCONSTDATA *cd = o->constData;
            if(RigAttr(modelP, o) != n->attr || ((o->flags ^ n->flags) & ~HSF_MATERIAL_DISPOFF) || cd->hookMdlId != HU3D_MODELID_NONE) {
                return FALSE;
            }
        }
    }
    crowdOf[id].gen = c->gen;
    crowdOf[id].checked = GlobalCounter-(GlobalCounter+id) % CROWD_CHECK; /* (not all in the same step) */
    crowdOf[id].kept = 0;
    return TRUE;
}

/* MP5_CROWD_CHECK=1: the matrices the usual walk gives this copy's parts (its own motion run for them) against the queued ones */
static void CrowdVerify(const RIG *r, HU3DMODEL *modelP, Mtx *pal, BOOL shownF)
{
    static u32 parts, wrong, copies, out;
    const HSFDATA *hsf = modelP->hsf;
    s32 base[RIG_GROUPS];
    s32 i, j, k;
    CrowdFresh(modelP - Hu3DData);
    rigCur = r->has;
    objCall(modelP, hsf->root);
    rigCur = NULL;
    for(k=i=0; k<r->groupNum; k++) {
        base[k] = i;
        i += r->group[k]->parts;
    }
    for(i=0; i<r->nodeNum; i++) {
        const RIGNODE *n = &r->node[i];
        const HSFOBJECT *o = &hsf->object[n->obj];
        const HSFCONSTDATA *cd = o->constData;
        const RIGGROUP *q;
        const HuVecF *v;
        Mtx bind;
        float worst = 0.0f, size = 0.0f;
        if(n->group < 0 || (cd->attr & HU3D_CONST_DISPOFF) || (o->flags & HSF_MATERIAL_DISPOFF)) {
            continue;
        }
        q = r->group[n->group];
        PSMTXInverse((MtxPtr)q->inv[n->bone], bind);
        for(j=0, v=o->mesh.vertex->data; j<o->mesh.vertex->count; j++, v++) {
            HuVecF a, b;
            float x, y;
            PSMTXMultVec((MtxPtr)cd->matrix, (HuVecF *)v, &a);
            if(shownF) {
                PSMTXMultVec(bind, (HuVecF *)v, &b);
                PSMTXMultVec(pal[base[n->group]+n->bone], &b, &b);
                worst = fmaxf(worst, fmaxf(fabsf(a.x-b.x), fmaxf(fabsf(a.y-b.y), fabsf(a.z-b.z))));
            } else { /* left out: it must be outside the view */
                x = fabsf(a.x)/(-a.z*e2OffTw);
                y = fabsf(a.y)/(-a.z*e2OffTh);
                if(-a.z > e2OffNear && -a.z < e2OffFar && x < 1.0f && y < 1.0f) {
                    worst = 1e9f;
                }
            }
            size = fmaxf(size, -a.z);
        }
        parts++;
        if(worst > 0.01f+0.00002f*size) {
            if(wrong++ < 20) {
                fprintf(stderr, "[crowd] WRONG: model %d part %s: off by %g at distance %g%s\n", (int)(modelP-Hu3DData), o->name, worst, size, shownF ? "" : " (left out but in the view)");
            }
        }
    }
    copies++;
    out += !shownF;
    if(copies % 5000 == 0) {
        fprintf(stderr, "[crowd] checked: %u copies (%u outside the view), %u parts, %u wrong\n", copies, out, parts, wrong);
    }
}

static BOOL CrowdDraw2(HU3DMODEL *modelP, Mtx mtx);
static BOOL CrowdDraw(HU3DMODEL *modelP, Mtx mtx)
{
    const s32 id = modelP - Hu3DData;
    const BOOL r = CrowdDraw2(modelP, mtx);
    crowdOf[id].drawnF = r;
    if(!r) {
        CrowdFresh(id); /* it is drawn from its parts after all */
    }
    return r;
}

/* the minigames this is on for: m511 (boats), m526 (bob-ombs), m580 (ice hockey).  None of them writes to a model's data */
static BOOL crowdOvl(void)
{
    return crowdOn > 1 || omcurovl == DLL_m511dll || omcurovl == DLL_m526dll || omcurovl == DLL_m580dll;
}

/* Hu3DDraw: TRUE when the model has been queued (and its other parts drawn), or is outside the view */
static BOOL CrowdDraw2(HU3DMODEL *modelP, Mtx mtx)
{
    static Mtx own[RIG_GROUPS*RIG_BONES];
    static HuVecF ownPos[RIG_GROUPS*RIG_BONES];
    HuVecF *pos;
    BOOL shownF = FALSE;
    Mtx *local;
    float ownBall[4], *ball;
    const s32 id = modelP - Hu3DData, cam = Hu3DCameraNo;
    HSFDATA *hsf = modelP->hsf;
    CROWDKIND *c;
    RIG *r;
    HU3DMODEL *rep;
    s32 i;
    float s0, s1, s2;

    if(crowdOn <= 0) {
        if(crowdOn == 0) {
            return FALSE;
        }
        crowdOn = PortCfgInt("MP5_GPU_SKIN", 1) == 1 ? PortCfgInt("MP5_CROWD", 1) : 0;
        crowdLog = PortCfgInt("MP5_CROWD_LOG", 0);
        crowdPoseOn = PortCfgInt("MP5_CROWD_POSE", 1);
        crowdCheck = PortCfgInt("MP5_CROWD_CHECK", 0);
        crowdFine = 0.01f*PortCfgInt("MP5_CROWD_FINE", 600);
        rigLog = PortCfgInt("MP5_RIG_LOG", 0);
        if(!crowdOn) {
            return FALSE;
        }
    }
    if(crowdOf[id].readF || !crowdOvl()) {
        return FALSE;
    }
    if(crowdOf[id].hsf != hsf) {
        CrowdJoin(id, hsf);
    }
    if(crowdOf[id].kind < 0 || crowdOf[id].same == 2) {
        return FALSE;
    }
    c = &crowdKind[crowdOf[id].kind];
    if(c->members < CROWD_MIN || (modelP->attr & CROWD_MODEL_NO) || modelP->projBit != 0 || modelP->matHook || modelP->motIdShape != HU3D_MOTID_NONE
        || c->hold[cam]) {
        return FALSE;
    }
    if(crowdOf[id].same == 0) {
        const void *vtx = crowdOf[id].vtx = CrowdFirst(hsf)->mesh.vertex->data;
        if(!c->deepVtx) {
            c->deepVtx = vtx;
            c->deep = CrowdDeep(hsf);
        }
        crowdOf[id].same = vtx == c->deepVtx || CrowdDeep(hsf) == c->deep ? 1 : 2;
        if(crowdOf[id].same == 2) {
            return FALSE;
        }
    }
    if(!c->rig[0]) {
        if(c->tries < 4 && (s32)(GlobalCounter-c->retryAt) >= 0) {
            CrowdBuild(c, modelP);
        }
        return FALSE;
    }
    r = c->rig[0];
    if(!CrowdRigReady(r) || !CrowdRigReady(c->rig[1])) {
        return FALSE;
    }
    if(c->rep < 0) {
        c->rep = id;
        c->gen++;
    }
    rep = &Hu3DData[c->rep];
    if(!CrowdModelLike(modelP, rep)) {
        c->miss++;
        c->missModel = id;
        return FALSE;
    }
    if(!CrowdSame(c, modelP, rep)) {
        return FALSE;
    }
    c->triedF = TRUE;
    /* sheared or stretched: the normals would be wrong */
    s0 = mtx[0][0]*mtx[0][0]+mtx[1][0]*mtx[1][0]+mtx[2][0]*mtx[2][0];
    s1 = mtx[0][1]*mtx[0][1]+mtx[1][1]*mtx[1][1]+mtx[2][1]*mtx[2][1];
    s2 = mtx[0][2]*mtx[0][2]+mtx[1][2]*mtx[1][2]+mtx[2][2]*mtx[2][2];
    if(fabsf(s0-s1) > 0.02f*s0 || fabsf(s0-s2) > 0.02f*s0 || s0 < 1e-12f) {
        return FALSE;
    }
    if(c->num == CROWD_QUEUE || crowdPalNum+c->parts > CROWD_POOL) {
        return FALSE;
    }
    if(crowdOf[id].poseCounter == GlobalCounter && crowdOf[id].pose >= 0 && c->poseMtx && c->poseCounter == GlobalCounter) {
        const s32 p = crowdOf[id].pose;
        local = &c->poseMtx[p*c->parts];
        pos = &c->posePos[p*c->parts];
        ball = c->pose[p].ball;
        if(!c->pose[p].doneF) {
            CrowdLocal(r, modelP, local, pos);
            CrowdBall(r, local, pos, c->board, ball);
            c->pose[p].doneF = TRUE;
        }
    } else {
        local = own;
        pos = ownPos;
        ball = ownBall;
        CrowdLocal(r, modelP, local, pos);
        CrowdBall(r, local, pos, c->board, ball);
    }
    if(ball[3] >= 0.0f) { /* the ball round the model against the view */
        const float size = sqrtf(s0 > s1 ? s0 > s2 ? s0 : s2 : s1 > s2 ? s1 : s2);
        const float rad = ball[3]*size+0.5f;
        const float x = mtx[0][0]*ball[0]+mtx[0][1]*ball[1]+mtx[0][2]*ball[2]+mtx[0][3];
        const float y = mtx[1][0]*ball[0]+mtx[1][1]*ball[1]+mtx[1][2]*ball[2]+mtx[1][3];
        const float d = -(mtx[2][0]*ball[0]+mtx[2][1]*ball[1]+mtx[2][2]*ball[2]+mtx[2][3]);
        const float w = e2OffTw*d+rad*sqrtf(1.0f+e2OffTw*e2OffTw);
        const float h = e2OffTh*d+rad*sqrtf(1.0f+e2OffTh*e2OffTh);
        if(x <= w && x >= -w && y <= h && y >= -h && d+rad >= e2OffNear && d-rad <= e2OffFar) {
            for(i=0; i<c->parts; i++) {
                MtxPtr m = crowdPal[crowdPalNum+i];
                if(c->board[i]) {
                    s32 k;
                    for(k=0; k<4; k++) {
                        m[0][k] = modelP->scale.x*local[i][0][k];
                        m[1][k] = modelP->scale.y*local[i][1][k];
                        m[2][k] = modelP->scale.z*local[i][2][k];
                    }
                    for(k=0; k<3; k++) {
                        m[k][3] += mtx[k][0]*pos[i].x + mtx[k][1]*pos[i].y + mtx[k][2]*pos[i].z + mtx[k][3];
                    }
                } else {
                    PSMTXConcat(mtx, local[i], m); /* (a hidden part has a matrix of zeros and becomes a point) */
                }
            }
            c->q[c->num].pal = crowdPalNum;
            c->q[c->num].z = -mtx[2][3];
            c->q[c->num].scale = sqrtf(s0);
            c->num++;
            c->seen++;
            shownF = TRUE;
        }
    }
    if(crowdCheck) {
        CrowdVerify(r, modelP, &crowdPal[crowdPalNum], shownF);
    }
    crowdPalNum += shownF ? c->parts : 0;
    if(r->restF) {
        CrowdFresh(id);
        rigCur = r->has;
        objCall(modelP, hsf->root);
        rigCur = NULL;
    }
    return TRUE;
}

static void CrowdSend(CROWDKIND *c, RIG *r, s32 first, s32 num, s32 chunk, BOOL decalF)
{
    static HU3DDRAWOBJ drawObj;
    HU3DMODEL *rep = &Hu3DData[c->rep];
    s32 g, i, at = 0;
    for(g=0; g<r->groupNum; at+=r->group[g]->parts, g++) {
        RIGGROUP *q = r->group[g];
        const HSFOBJECT *f = &rep->hsf->object[q->first];
        u8 *last = &c->lodLast[Hu3DCameraNo][chunk & 3];
        if(q->off || ((q->cd.attr & HU3D_CONST_XLU) != 0) != decalF) {
            continue;
        }
        for(i=0; i<r->copies; i++) {
            if(i < num) {
                memcpy(q->pal[i*q->parts], crowdPal[c->q[first+i].pal+at], q->parts*sizeof(Mtx));
            } else {
                const float (*at0)[4] = crowdPal[c->q[first].pal+at];
                s32 k;
                memset(q->pal[i*q->parts], 0, q->parts*sizeof(Mtx));
                for(k=0; k<q->parts; k++) { /* unused copies are one point in the view */
                    MtxPtr m = q->pal[i*q->parts+k];
                    m[0][3] = at0[0][3];
                    m[1][3] = at0[1][3];
                    m[2][3] = at0[2][3];
                }
            }
        }
        Hu3DGpuSkinPosed(&q->skin);
        q->skin.scale = c->q[first].scale*crowdFine;
        drawObj.model = rep;
        drawObj.object = &q->obj;
        drawObj.scale.x = drawObj.scale.y = drawObj.scale.z = 1.0f;
        PSMTXIdentity(drawObj.matrix);
        q->obj.mesh.material = f->mesh.material;
        q->obj.mesh.attribute = f->mesh.attribute;
        q->cd.hiliteMap = ((const HSFCONSTDATA *)f->constData)->hiliteMap;
        q->cd.lodLast[0] = *last;
        ObjDraw(&drawObj);
        *last = q->cd.lodLast[0];
        crowdStat[2]++;
    }
}

/* Hu3DExec, when the models of a layer have been walked */
void Hu3DCrowdFlush(void)
{
    s32 k, i, j, chunk, pass;
    s32 had[CROWD_KINDS];
    if(crowdOn <= 0) {
        return;
    }
    memset(had, 0, sizeof had);
    for(pass=0; pass<2; pass++)
    for(k=0; k<CROWD_KINDS; k++) {
        CROWDKIND *c = &crowdKind[k];
        if(!c->shallow || !c->rig[0] || c->rep < 0) {
            continue;
        }
        if(!pass) {
            had[k] = c->num;
        }
        if(!c->num) {
            continue;
        }
        if(pass) {
            for(i=0; i<c->rig[0]->groupNum && !(c->rig[0]->group[i]->cd.attr & HU3D_CONST_XLU); i++);
            if(i == c->rig[0]->groupNum) {
                c->num = 0;
                continue;
            }
        } else {
            crowdStat[1] += c->num;
        }
        if(!e2VtxCacheValid || e2ShadowDrawBak != shadowModelDrawF) {
            E2StateCacheReset();
            e2VtxCacheValid = TRUE;
            e2ShadowDrawBak = shadowModelDrawF;
            GXSetCullMode(GX_CULL_BACK);
        }
        hookIdx = HU3D_MODELID_NONE;
        cancelTRXF = FALSE;
        shadingBak = -1;
        matHookCallF = FALSE;
        for(i=1; i<c->num; i++) { /* nearest first */
            const __typeof__(c->q[0]) t = c->q[i];
            for(j=i; j>0 && c->q[j-1].z > t.z; j--) {
                c->q[j] = c->q[j-1];
            }
            c->q[j] = t;
        }
        for(i=chunk=0; i<c->num; chunk++) {
            RIG *r = c->rig[1] && c->num-i <= c->rig[1]->copies ? c->rig[1] : c->rig[0];
            const s32 n = c->num-i < r->copies ? c->num-i : r->copies;
            CrowdSend(c, r, i, n, chunk, pass);
            i += n;
        }
        if(pass) {
            c->num = 0;
        }
        E2SkinModeSet(0);
        oneceF = TRUE;
    }
    for(k=0; k<CROWD_KINDS; k++) { /* only now: the copies sent above were gathered as like the old one */
        CROWDKIND *c = &crowdKind[k];
        if(!c->shallow || !c->rig[0] || c->rep < 0) {
            continue;
        }
        if(c->miss > had[k]) { /* more like that one than like the one we have */
            c->rep = c->missModel;
            c->gen++;
        }
        c->miss = 0;
    }
    crowdPalNum = 0;
}

/* once a view: how many there were (whether it is worth it in the next picture) */
void Hu3DCrowdView(void)
{
    static u32 frame, logged;
    s32 k;
    if(crowdOn <= 0) {
        return;
    }
    for(k=0; k<CROWD_KINDS; k++) {
        CROWDKIND *c = &crowdKind[k];
        if(c->shallow) {
            if(c->hold[Hu3DCameraNo]) {
                c->hold[Hu3DCameraNo]--;
            } else if(c->triedF && c->seen < CROWD_MIN) {
                c->hold[Hu3DCameraNo] = 30;
            }
            c->seen = 0;
            c->triedF = FALSE;
        }
    }
    crowdPalNum = 0;
    if(crowdLog && frame != GlobalCounter) {
        frame = GlobalCounter;
        crowdStat[0]++;
        if(GlobalCounter-logged >= 300) {
            logged = GlobalCounter;
            fprintf(stderr, "[crowd] a picture over %u: %.1f models in %.1f draws; motions left out %.1f, run once for several %.1f\n", crowdStat[0], (double)crowdStat[1]/crowdStat[0],
                (double)crowdStat[2]/crowdStat[0], (double)crowdStat[3]/crowdStat[0], (double)crowdStat[4]/crowdStat[0]);
            memset(crowdStat, 0, sizeof crowdStat);
        }
    }
}

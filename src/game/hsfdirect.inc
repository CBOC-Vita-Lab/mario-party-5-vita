/* hsfdirect (MP5_HSF_DIRECT): plain HSF objects without the GX register traffic.  Included by hsfdraw.c.
 *
 * The first pictures of an object go the old way.  When everything its material set-up reads was the same in two pictures, its next draw is
 * followed, behind each group of display lists that share a material, by a packet that makes the front end keep the state those lists were just
 * drawn with (shaders, render state, textures, TEV constants) as a template, and the lists themselves as one static buffer.  From then on
 * the game thread sends one packet a group: template, buffer, model-view and normal matrix, plus the texture matrices that moved (shadow map,
 * reflection, highlight, scrolling).  No register is written, no list is called, and neither the SDK's register shadow nor the front end's register
 * file changes, so what the old path draws in between is not disturbed.
 *
 * The key (HdKey) holds what FaceDraw / Hu3DTevStage*Set / LoadTexture read: model attributes and colours, the whole material, its attributes and
 * bitmaps, the object's flags, the shadow map, the arrays' addresses.  A key that changes sends the object back to the old path until it rests.
 * The arrays' and lists' contents are watched through the write reports the front end's own caches rest on.
 * Lists the game found outside the picture (E2RunCull) are left out of a packet by a mask.
 * Meshes skinned by the vertex shader: the bones go in a packet of their own, once a pose, and the draws name the bank they are in.
 * An object that has been drawn directly is looked at closely only in every MP5_HSF_LAZY-th picture (4; 1: every one); in between only what fades and
 * colour changes of whole models touch is compared.
 * The two colours of a material (its own and what it takes of the ambient light) are no part of the key: a motion that recolours a material every
 * picture sends 24 bytes a group (MP5_HSF_COLOR=0: such objects go back to the old path, as before).
 * Not taken: meshes skinned by the CPU, material hooks, projections, bump maps, animated bitmaps, undrawn steps.
 *   MP5_HSF_DIRECT=0 off (default), 1 on, 2 verify: everything is drawn the old way and every packet that would have been sent is compared with it. */
#include "../../port/gx/sdk-gx/include/hsd_native.h"

extern int PortCfgInt(const char *name, int def);
extern int gPortDrawSkip;
extern u32 host_gx_write_generation(const void *p, size_t n);
extern u32 gxglue_write_epoch(void);
extern u32 Hu3DLightSerial;
extern volatile int vgx_hsdn_bad;
extern volatile unsigned vgx_hsdn_verified, vgx_hsdn_differ;
extern volatile u8 vgx_hsdn_mat_ok[4096], vgx_hsdn_buf_ok[4096];

#define HD_TABLE 4096        /* slots (a power of two), at most three quarters used */
#define HD_MTX_MAX 5
#define HD_ATTRS (HU3D_ATTR_ZWRITE_OFF|HU3D_ATTR_TEX_NEAR|HU3D_ATTR_TOON_MAP|HU3D_ATTR_LLIGHT|HU3D_ATTR_HILITE|HU3D_ATTR_ZCMP_OFF \
    |HU3D_ATTR_CULL_FRONT|HU3D_ATTR_REFLECT_MODEL|HU3D_ATTR_COLOR_NOUPDATE)

enum { HDM_SHADOW = 1, HDM_REFLECT = 2, HDM_HILITE = 4 };
enum { HD_RAW, HD_WAIT, HD_READY };
enum { HDR_DRAWN, HDR_SKIN, HDR_HOOK, HDR_PROJ, HDR_ANIM, HDR_BUMP, HDR_REST, HDR_CHANGED, HDR_SETTLING, HDR_GEOM, HDR_FULL, HDR_NUM };

typedef struct HdGroup_s {
    u16 mat, first, num;
    u16 face;                /* index of its first face (HdSettle) */
    u8 cull, dyn, light, nScroll;
    u8 serial, bufSerial;
    u8 hidden;               /* alpha 0: its lists are not called and nothing is sent */
    u8 scrollMtx[2];
    s16 scroll[2];
    float pow, hilite;
    u32 matCol, ambCol;      /* what the front end has (HdColSend) */
    u32 buf, mobj;
    float (*sent)[12];       /* the texture matrices the front end has, in the order HdMtxSend walks them */
} HdGroup;

typedef struct HdObj_s {
    HSFDRAWDATA *draw;       /* key of the table, with model and pass */
    HU3DMODEL *model;
    HSFOBJECT *obj;
    HSFFACE *faces;
    void *dl;                /* where its lists are: a baked batch is made again under the same record */
    HdGroup *grp;
    u8 *key;
    u32 keyLen, keyCap;
    u32 seen, changed, rest, win;
    u32 epoch, genDl, genArr, dlLen;
    u16 nGrp;
    u8 pass, state, nChange, nGeom;
    u8 bake;
    u32 quick[16];           /* HdQuick as it was at the last close look */
} HdObj;

static s32 hdLazy = 4;
static s32 hdColor = 1;
static HdObj *hdTab[HD_TABLE];
static u32 hdUsed;
static s32 hdMode = -1;
static HdObj *hdAfter;       /* the object being drawn the old way whose groups are captured (or, verify mode, compared) */
static u16 hdAfterG;
static BOOL hdAfterFail;
static u32 hdAfterCalls;     /* hdCalls at the last group kept */
static HU3DDRAWOBJ hdLast;   /* the last object drawn directly in the main pass (HdSettle) */
static HSFFACE *hdLastFace;
static BOOL hdLastOk;
static u32 hdStat[HDR_NUM], hdPackets, hdPatches, hdColors, hdCaptures, hdStatStep, hdSettles;
static u32 hdMatHandles, hdBufHandles, hdBones;

static void HdCount(s32 why)
{
    hdStat[why]++;
}

static void HdLog(void)
{
    char line[480];
    u32 n = GlobalCounter-hdStatStep;

    if(n < 600) {
        return;
    }
    snprintf(line, sizeof line, "hsfdirect: per step over %u: %.1f objects direct (%.1f packets, %.1f matrix patches, %.1f colours, %.1f poses, %.2f settles); old path: %.1f skinned, %.1f hook, %.1f projection, %.1f animated, "
        "%.1f bump, %.1f resting, %.1f changed, %.1f settling, %.1f geometry; %u captures, %u objects known, %u materials, %u buffers; verified %u, differ %u, bad %d",
        n, (double)hdStat[HDR_DRAWN]/n, (double)hdPackets/n, (double)hdPatches/n, (double)hdColors/n, (double)hdBones/n, (double)hdSettles/n, (double)hdStat[HDR_SKIN]/n, (double)hdStat[HDR_HOOK]/n, (double)hdStat[HDR_PROJ]/n,
        (double)hdStat[HDR_ANIM]/n, (double)hdStat[HDR_BUMP]/n, (double)hdStat[HDR_REST]/n, (double)hdStat[HDR_CHANGED]/n, (double)hdStat[HDR_SETTLING]/n, (double)hdStat[HDR_GEOM]/n,
        hdCaptures, hdUsed, hdMatHandles, hdBufHandles, vgx_hsdn_verified, vgx_hsdn_differ, vgx_hsdn_bad);
    fprintf(stderr, "%s\n", line);
    memset(hdStat, 0, sizeof hdStat);
    hdPackets = hdPatches = hdColors = hdCaptures = hdSettles = hdBones = 0;
    hdStatStep = GlobalCounter;
}

static void *HdPacket(u8 tag, u32 bytes, u8 flags, u32 *tok)
{
    HsdNativePktHdr *p = __PortGXHsdnAlloc(bytes, tok);
    if(p) {
        p->tag = tag;
        p->flags = flags;
        p->bytes = (u16)bytes;
    }
    return p;
}

static BOOL HdFreeBuf(HdGroup *g)
{
    HsdNativeBufFreePkt *p;
    u32 tok;

    if(g->buf) {
        p = HdPacket(HSDN_BUF_FREE, sizeof *p, 0, &tok);
        if(!p) {
            return FALSE;
        }
        p->buf_handle = g->buf;
        __PortGXHsdnEmit(tok);
        vgx_hsdn_buf_ok[g->buf] = 0;
        __PortGXHsdnFreeBufHandle(g->buf);
        g->buf = 0;
        hdBufHandles--;
    }
    return TRUE;
}

static BOOL HdFreeMobj(HdGroup *g)
{
    HsdNativeMobjFreePkt *p;
    u32 tok;

    if(g->mobj) {
        p = HdPacket(HSDN_MOBJ_FREE, sizeof *p, 0, &tok);
        if(!p) {
            return FALSE;
        }
        p->mobj_handle = g->mobj;
        __PortGXHsdnEmit(tok);
        vgx_hsdn_mat_ok[g->mobj] = 0;
        __PortGXHsdnFreeMobjHandle(g->mobj);
        g->mobj = 0;
        hdMatHandles--;
    }
    return TRUE;
}

static BOOL HdFreeGroups(HdObj *o)
{
    s32 i;

    for(i=0; i<o->nGrp; i++) {
        if(!HdFreeBuf(&o->grp[i]) || !HdFreeMobj(&o->grp[i])) {
            return FALSE;
        }
        free(o->grp[i].sent);
        o->grp[i].sent = NULL;
    }
    free(o->grp);
    o->grp = NULL;
    o->nGrp = 0;
    return TRUE;
}

static inline u32 HdSlot(HSFDRAWDATA *draw, HU3DMODEL *model, u8 pass)
{
    return ((((u32)(uintptr_t)draw >> 2) ^ ((u32)(uintptr_t)model << 3) ^ pass)*2654435761u) >> 20 & (HD_TABLE-1);
}

/* objects not drawn for ten seconds give their buffers back */
static void HdSweep(void)
{
    static u32 at, last;
    u32 n, i, j;
    HdObj *o;

    if(GlobalCounter == last) {
        return;
    }
    last = GlobalCounter;
    for(n=0; n<16; n++, at = (at+1) & (HD_TABLE-1)) {
        o = hdTab[at];
        if(!o || GlobalCounter-o->seen < 600) {
            continue;
        }
        if(!HdFreeGroups(o)) {
            return;
        }
        free(o->key);
        free(o);
        hdTab[at] = NULL;
        hdUsed--;
        /* close the gap (linear probing) */
        for(i=at, j=(at+1) & (HD_TABLE-1); hdTab[j]; j=(j+1) & (HD_TABLE-1)) {
            u32 h = HdSlot(hdTab[j]->draw, hdTab[j]->model, hdTab[j]->pass);
            if(((j-h) & (HD_TABLE-1)) >= ((j-i) & (HD_TABLE-1))) {
                hdTab[i] = hdTab[j];
                hdTab[j] = NULL;
                i = j;
            }
        }
    }
}

static HdObj *HdFind(HSFDRAWDATA *draw, HU3DMODEL *model, u8 pass)
{
    u32 i = HdSlot(draw, model, pass);
    HdObj *o;

    for(; (o = hdTab[i]) != NULL; i = (i+1) & (HD_TABLE-1)) {
        if(o->draw == draw && o->model == model && o->pass == pass) {
            return o;
        }
    }
    if(hdUsed >= HD_TABLE*3/4 || !(o = calloc(1, sizeof *o))) {
        return NULL;
    }
    o->draw = draw;
    o->model = model;
    o->pass = pass;
    o->epoch = gxglue_write_epoch()-1;
    o->win = o->changed = GlobalCounter;
    hdTab[i] = o;
    hdUsed++;
    return o;
}

/* the display lists that follow one another in the buffer with one material: a group */
static BOOL HdGroups(HdObj *o, HU3DDRAWOBJ *d, HSFBUFFER *faceBuf)
{
    HSFFACE *face = faceBuf->data;
    HdGroup *g = NULL;
    s32 i, n, draws, max = 0;

    if(!HdFreeGroups(o)) {
        return FALSE;
    }
    for(n=0; n<2; n++) {
        face = faceBuf->data;
        g = NULL;
        o->nGrp = 0;
        for(i=draws=0; i<faceBuf->count; draws++) {
            HSFDRAWDATA *dd = &DrawData[draws];
            s32 mat = face->mat & 0xFFF;
            if(dd->flags & 2) {
                return FALSE;
            }
            if(n == 0) {
                max++;
            } else {
                if(!g || g->mat != mat || g->num >= 4096 || dd[-1].dlOfs+dd[-1].dlSize != dd->dlOfs) {
                    g = &o->grp[o->nGrp++];
                    g->mat = mat;
                    g->first = draws;
                    g->face = face-(HSFFACE *)faceBuf->data;
                }
                g->num = draws+1-g->first;
                o->dlLen = dd->dlOfs+dd->dlSize;
            }
            if(face->type == 4 && !(dd->flags & DL_JOINED)) {
                i++;
                face++;
            } else {
                if(dd->polyCnt == 0) {
                    return FALSE;
                }
                i += dd->polyCnt;
                face += dd->polyCnt;
            }
        }
        if(n == 0) {
            if(max == 0 || max > 0x7FFF || !(o->grp = calloc(max, sizeof(HdGroup)))) {
                return FALSE;
            }
        }
    }
    {
        HdGroup *less = realloc(o->grp, o->nGrp*sizeof(HdGroup));
        if(less) {
            o->grp = less;
        }
    }
    o->obj = d->object;
    o->faces = faceBuf->data;
    o->dl = DLBufStartP;
    o->bake = Hu3DObjInfoP->bakeF;
    return TRUE;
}

/* ---- the key: written over the last picture's; TRUE when something in it differs */
static HdObj *hdKeyO;
static u32 hdKeyAt;
static BOOL hdKeyDiff;

static void HdPutSlow(const void *p, u32 n)
{
    HdObj *o = hdKeyO;

    if(hdKeyAt+n > o->keyCap) {
        u32 cap = (hdKeyAt+n)*3/2+64;
        u8 *k = realloc(o->key, cap);
        if(!k) {
            hdKeyDiff = TRUE;
            hdKeyAt += n;
            return;
        }
        o->key = k;
        o->keyCap = cap;
    }
    hdKeyDiff = TRUE;
    memcpy(o->key+hdKeyAt, p, n);
    hdKeyAt += n;
}

static inline void HdPut(const void *p, u32 n)
{
    if(hdKeyAt+n <= hdKeyO->keyLen && memcmp(hdKeyO->key+hdKeyAt, p, n) == 0) {
        hdKeyAt += n;
        return;
    }
    HdPutSlow(p, n);
}
#define HD_PUT(v) HdPut(&(v), sizeof(v))

/* the lights of a model without lights of its own stay loaded from object to object */
static u32 HdLight(HU3DMODEL *modelP, float pow)
{
    static float powBak;
    static u32 mask, serial;

    if(hdLightOk && serial == Hu3DLightSerial && pow == powBak && !(modelP->attr & HU3D_ATTR_LLIGHT)) {
        return mask;
    }
    mask = (u16)Hu3DLightSet(modelP, Hu3DCameraMtx, Hu3DCameraMtxXPose, pow);
    serial = Hu3DLightSerial;
    powBak = pow;
    hdLightOk = !(modelP->attr & HU3D_ATTR_LLIGHT);
    return mask;
}

/* the toon map's colour is a TEV register: it stays in the key */
static inline BOOL HdColorF(HU3DMODEL *modelP)
{
    return hdColor && !(modelP->attr & HU3D_ATTR_TOON_MAP);
}

/* what changes when a model fades, is lit or coloured anew or changes its attributes: compared in every picture */
static BOOL HdQuick(HdObj *o, HU3DDRAWOBJ *d, BOOL setF)
{
    HU3DMODEL *modelP = d->model;
    HSFMATERIAL *matP = &d->object->mesh.material[o->grp[0].mat];
    u32 q[16];
    u32 diff = 0;
    s32 i;

    q[0] = modelP->attr & HD_ATTRS;
    q[1] = d->object->flags;
    q[2] = Hu3DObjInfoP->attr & ~(HU3D_CONST_LOCK|HU3D_CONST_DISPOFF);
    q[3] = (Hu3DShadowF && shadowNum) | (u32)Hu3DObjInfoP->bakeF<<8;
    memcpy(&q[4], &matP->invAlpha, 4);
    q[5] = q[6] = 0;
    if(!HdColorF(modelP)) {
        memcpy(&q[5], &matP->litColor, 3);
        memcpy(&q[6], &matP->color, 3);
    }
    q[7] = matP->flags;
    if(o->pass || HdColorF(modelP)) {
        if(o->pass) {
            q[3] = Hu3DShadow->color.a | (u32)Hu3DObjInfoP->bakeF<<8;
        }
        q[8] = q[9] = q[10] = q[11] = q[12] = q[13] = 0;
    } else {
        memcpy(&q[8], &modelP->ambR, 4); memcpy(&q[9], &modelP->ambG, 4); memcpy(&q[10], &modelP->ambB, 4);
        memcpy(&q[11], &Hu3DAmbColR, 4); memcpy(&q[12], &Hu3DAmbColG, 4); memcpy(&q[13], &Hu3DAmbColB, 4);
    }
    q[14] = 0;
    if(!o->pass && (q[3] & 1)) { /* (no shadow map: Hu3DShadow may be NULL) */
        memcpy(&q[14], &Hu3DShadow->color, 4);
    }
    q[15] = (u32)(uintptr_t)Hu3DObjInfoP->hiliteMap;
    if(setF) {
        memcpy(o->quick, q, sizeof q);
        return TRUE;
    }
    for(i=0; i<16; i++) {
        diff |= q[i] ^ o->quick[i];
    }
    return diff == 0;
}

/* ---- bones: the renderer has room for 64 poses */
#define HD_BANKS 64
static struct { HSFSKIN *skin; u32 pose, used; } hdBank[HD_BANKS];

static BOOL HdBones(HSFSKIN *skin)
{
    HsdNativeBonesPkt *p;
    u32 b = skin->bank & (HD_BANKS-1), i, tok;

    if(hdBank[b].skin != skin) {
        for(i=b=0; i<HD_BANKS; i++) {
            if(GlobalCounter-hdBank[i].used > GlobalCounter-hdBank[b].used) {
                b = i;
            }
        }
        hdBank[b].skin = skin;
        hdBank[b].pose = 0;
        skin->bank = b;
    }
    hdBank[b].used = GlobalCounter;
    if(skin->pose != 0 && hdBank[b].pose == skin->pose) { /* (0: whoever fills pal[] gives no numbers) */
        return TRUE;
    }
    p = HdPacket(HSDN_BONES, sizeof *p + skin->boneNum*sizeof(Mtx), 0, &tok);
    if(!p) {
        return FALSE;
    }
    p->bank = b;
    p->n_bones = skin->boneNum;
    memcpy(p+1, skin->pal, skin->boneNum*sizeof(Mtx));
    __PortGXHsdnEmit(tok);
    hdBank[b].pose = skin->pose;
    hdBones++;
    return TRUE;
}

/* what the material block of FaceDraw reads for the materials of the object's groups; why: a reason to stay on the old path */
static BOOL HdKey(HdObj *o, HU3DDRAWOBJ *d, s32 *why)
{
    HU3DMODEL *modelP = d->model;
    HSFOBJECT *objPtr = d->object;
    HSFCONSTDATA *constP = Hu3DObjInfoP;
    HdGroup *g;
    BOOL shadowMapF = FALSE;
    u32 w[16];
    s32 i, j, shading, shadingOld = -1;

    hdKeyO = o;
    hdKeyAt = 0;
    hdKeyDiff = FALSE;
    w[0] = modelP->attr & HD_ATTRS;
    w[1] = objPtr->flags;
    w[2] = constP->attr & ~(HU3D_CONST_LOCK|HU3D_CONST_DISPOFF);
    w[3] = (u32)(uintptr_t)objPtr->mesh.material;
    w[4] = (u32)(uintptr_t)objPtr->mesh.attribute;
    w[5] = E2NrmF32(modelP) | (constP->skin && !constP->skin->cpu ? Hu3DGpuSkinMode(constP->skin) : 0)<<1;
    if(o->pass) {
        w[6] = Hu3DShadow->color.a;
        HdPut(w, 7*sizeof(u32));
        for(i=0, g=o->grp; i<o->nGrp; i++, g++) {
            HSFMATERIAL *matP = &objPtr->mesh.material[g->mat];
            w[0] = matP->attrNum;
            w[1] = matP->vtxMode;
            memcpy(&w[2], &matP->invAlpha, 4);
            HdPut(w, 3*sizeof(u32));
            g->cull = GX_CULL_BACK;
            g->hidden = 0;
        }
    } else {
        shadowMapF = Hu3DShadowF && shadowNum && (constP->attr & HU3D_CONST_SHADOW_MAP);
        w[6] = shadowMapF;
        w[7] = (u32)(uintptr_t)constP->hiliteMap;
        w[8] = (u8)modelP->reflectType | (u32)(u16)reflectMapNo<<16;
        w[9] = objPtr->mesh.matPass;
        HdPut(w, 10*sizeof(u32));
        if(!HdColorF(modelP)) {
            float f[6];
            f[0] = modelP->ambR; f[1] = modelP->ambG; f[2] = modelP->ambB;
            f[3] = Hu3DAmbColR; f[4] = Hu3DAmbColG; f[5] = Hu3DAmbColB;
            HD_PUT(f);
        }
        if(shadowMapF) {
            HD_PUT(Hu3DShadow->buf);
            HD_PUT(Hu3DShadow->size);
            HD_PUT(Hu3DShadow->color);
        }
        if(modelP->attr & HU3D_ATTR_TOON_MAP) {
            HD_PUT(toonAnim);
        }
        for(i=0, g=o->grp; i<o->nGrp; i++, g++) {
            HSFMATERIAL *matP = &objPtr->mesh.material[g->mat];
            u32 flags = objPtr->flags | matP->flags;
            BOOL hiliteMapF = (modelP->attr & HU3D_ATTR_HILITE) || (flags & HSF_MATERIAL_HILITE);
            BOOL specF = matP->vtxMode == 2 || matP->vtxMode == 3;
            s32 nth = 0;

            if((flags & HSF_MATERIAL_MATHOOK) && modelP->matHook) {
                *why = HDR_HOOK;
                return TRUE;
            }
            if(HdColorF(modelP)) {
                HSFMATERIAL m = *matP;
                memset(m.litColor, 0, sizeof m.litColor);
                memset(m.color, 0, sizeof m.color);
                HdPut(&m.unk4, sizeof(HSFMATERIAL)-offsetof(HSFMATERIAL, unk4));
            } else {
                HdPut(&matP->unk4, sizeof(HSFMATERIAL)-offsetof(HSFMATERIAL, unk4));
            }
            g->dyn = (shadowMapF ? HDM_SHADOW : 0) | (matP->refAlpha != 0.0f ? HDM_REFLECT : 0) | (specF && hiliteMapF ? HDM_HILITE : 0);
            g->cull = (flags & HSF_MATERIAL_NOCULL) ? GX_CULL_NONE : (modelP->attr & HU3D_ATTR_CULL_FRONT) ? GX_CULL_FRONT : GX_CULL_BACK;
            g->hilite = 6.0f*(matP->hiliteScale/300.0f);
            if(g->hilite < 0.1) {
                g->hilite = 0.1f;
            }
            shading = (specF && !hiliteMapF) ? 2 : matP->vtxMode;
            g->light = shading != shadingOld; /* as FaceDraw does it: the lights are loaded when the kind of shading changes */
            g->pow = (specF && !hiliteMapF) ? matP->hiliteScale : 0.0f;
            shadingOld = shading;
            g->nScroll = 0;
            g->hidden = E2MatHidden(modelP, matP, flags);
            if(matP->refAlpha != 0.0f) {
                HD_PUT(reflectAnim[modelP->reflectType != HU3D_REFLECT_TYPE_NONE ? modelP->reflectType : reflectMapNo]);
            }
            if(hiliteMapF && !constP->hiliteMap) {
                HD_PUT(hiliteAnim[((matP->flags ? matP->pass : objPtr->mesh.matPass) >> 4) & 0xF]);
            }
            for(j=0; j<matP->attrNum; j++) {
                HSFATTRIBUTE *attrP = &objPtr->mesh.attribute[matP->attr[j]];
                HSFBITMAP *bmpP = attrP->bitmap;
                HU3DATTRANIM *animP = attrP->animWorkP;

                if(attrP->nbtTpLvl != 0.0f) {
                    *why = HDR_BUMP;
                    return TRUE;
                }
                if(!bmpP) {
                    *why = HDR_GEOM;
                    return TRUE;
                }
                HdPut(&attrP->animWorkP, sizeof(HSFATTRIBUTE)-offsetof(HSFATTRIBUTE, animWorkP));
                HdPut(&bmpP->maxLod, sizeof(HSFBITMAP)-offsetof(HSFBITMAP, maxLod));
                if(animP) {
                    if(animP->attr & (HU3D_ATTRANIM_ATTR_ANIM2D|HU3D_ATTRANIM_ATTR_BMPANIM)) {
                        *why = HDR_ANIM;
                        return TRUE;
                    }
                    if((animP->attr & HU3D_ATTRANIM_ATTR_TEXMTX) && attrP->unk20 == 1.0f) {
                        if(g->nScroll == 2) {
                            *why = HDR_ANIM;
                            return TRUE;
                        }
                        g->scroll[g->nScroll] = animP->texScrId;
                        g->scrollMtx[g->nScroll++] = texMtxTbl[matP->attrNum == 1 ? 0 : nth];
                        w[0] = animP->attr;
                        w[1] = animP->texScrId;
                        HdPut(w, 2*sizeof(u32));
                    } else {
                        HD_PUT(*animP);
                    }
                }
                if(attrP->unk20 == 1.0f) {
                    nth++;
                }
            }
        }
        w[0] = HdLight(modelP, o->grp[0].pow);
        HdPut(w, sizeof(u32));
    }
    if(hdKeyAt != o->keyLen) {
        hdKeyDiff = TRUE;
        o->keyLen = hdKeyAt <= o->keyCap ? hdKeyAt : 0;
    }
    return hdKeyDiff;
}

/* the arrays the lists index: the bind pose for a mesh the GPU moves (E2VtxSet) */
static inline HuVecF *HdVtx(HSFOBJECT *obj)
{
    HSFSKIN *skin = Hu3DObjInfoP->skin;
    return skin && !skin->cpu && skin->kind >= HSFSKIN_RIGID ? skin->vtx : obj->mesh.vertex->data;
}

static inline void *HdNormals(HSFOBJECT *obj)
{
    HSFSKIN *skin = Hu3DObjInfoP->skin;
    return skin && !skin->cpu && skin->kind >= HSFSKIN_RIGID ? (void *)skin->nrm : obj->mesh.normal ? obj->mesh.normal->data : NULL;
}

/* the record of a mesh whose vertices the shader blends, else NULL */
static inline HSFSKIN *HdPalette(void)
{
    HSFSKIN *skin = Hu3DObjInfoP->skin;
    return skin && !skin->cpu && skin->kind == HSFSKIN_PALETTE ? skin : NULL;
}

static u32 HdArrayGen(HdObj *o, HU3DDRAWOBJ *d)
{
    HSFOBJECT *obj = d->object;
    HSFBUFFER *b;
    const void *p = HdVtx(obj);
    u32 h = (u32)(uintptr_t)p;

    h = h*31 + host_gx_write_generation(p, obj->mesh.vertex->count*sizeof(HuVecF));
    b = obj->mesh.normal;
    p = HdNormals(obj);
    if(p) {
        h = h*31 + (u32)(uintptr_t)p;
        h = h*31 + host_gx_write_generation(p, b->count*(E2NrmF32(d->model) ? sizeof(HuVecF) : 3));
    }
    if(HdPalette()) {
        p = HdPalette()->bind;
        h = h*31 + (u32)(uintptr_t)p;
        h = h*31 + host_gx_write_generation(p, obj->mesh.vertex->count*2*sizeof(float));
    }
    b = obj->mesh.st;
    if(b && b->data) {
        h = h*31 + (u32)(uintptr_t)b->data;
        h = h*31 + host_gx_write_generation(b->data, b->count*sizeof(HuVec2f));
    }
    b = obj->mesh.color;
    if(b && b->data) {
        h = h*31 + (u32)(uintptr_t)b->data;
        h = h*31 + host_gx_write_generation(b->data, b->count*sizeof(GXColor));
    }
    return h;
}

/* ---- matrices */
static BOOL hdMShadowOk, hdMReflectOk, hdMHiliteOk;
static Mtx hdMShadow, hdMReflect;

static void HdMtxOne(HdGroup *g, HU3DDRAWOBJ *d, s32 bit, Mtx out)
{
    if(bit == HDM_SHADOW) {
        if(!hdMShadowOk) {
            Mtx inv E2_NOINIT;
            Mtx world E2_NOINIT;
            E2InvCamera(inv);
            PSMTXConcat(inv, d->matrix, world);
            E2EnsureShadowVP();
            PSMTXConcat(e2ShadowVP, world, hdMShadow);
            hdMShadowOk = TRUE;
        }
        memcpy(out, hdMShadow, sizeof(Mtx));
    } else if(bit == HDM_REFLECT) {
        if(!hdMReflectOk) {
            ReflectTexMtx(d, hdMReflect);
            hdMReflectOk = TRUE;
        }
        memcpy(out, hdMReflect, sizeof(Mtx));
    } else {
        if(!hdMHiliteOk) {
            SetHiliteTexMtx(d);
            hdMHiliteOk = TRUE;
        }
        memcpy(out, hiliteMtx, sizeof(Mtx));
        mtxScaleCat(out, g->hilite, g->hilite, g->hilite);
    }
}

/* the group's texture matrices as they are now: ids and values; returns how many */
static s32 HdMtxNow(HdGroup *g, HU3DDRAWOBJ *d, u8 *id, Mtx *m)
{
    s32 n = 0, i;

    if(g->dyn & HDM_SHADOW) {
        id[n] = GX_TEXMTX9;
        HdMtxOne(g, d, HDM_SHADOW, m[n++]);
    }
    if(g->dyn & HDM_REFLECT) {
        id[n] = GX_TEXMTX8;
        HdMtxOne(g, d, HDM_REFLECT, m[n++]);
    }
    if(g->dyn & HDM_HILITE) {
        id[n] = GX_TEXMTX7;
        HdMtxOne(g, d, HDM_HILITE, m[n++]);
    }
    for(i=0; i<g->nScroll; i++) {
        id[n] = g->scrollMtx[i];
        memcpy(m[n++], Hu3DTexScrData[g->scroll[i]].texMtx, sizeof(Mtx));
    }
    for(i=(g->dyn & HDM_SHADOW) != 0; i<n; i++) { /* loaded as 2x4: nobody reads the third row */
        m[i][2][0] = m[i][2][1] = m[i][2][3] = 0.0f;
        m[i][2][2] = 1.0f;
    }
    return n;
}

static BOOL HdMtxSend(HdGroup *g, HU3DDRAWOBJ *d)
{
    Mtx m[HD_MTX_MAX] E2_NOINIT;
    u8 id[HD_MTX_MAX];
    s32 n = HdMtxNow(g, d, id, m), i, k = 0;
    HsdNativeMobjPatchPkt *p;
    HsdNativeMobjPatchTexMtx *t;
    u32 tok;

    for(i=0; i<n; i++) {
        k += memcmp(g->sent[i], m[i], sizeof(Mtx)) != 0;
    }
    if(!k) {
        return TRUE;
    }
    p = HdPacket(HSDN_MOBJ_PATCH, sizeof *p + k*sizeof *t, HSDN_PATCH_TEXMTX, &tok);
    if(!p) {
        return FALSE;
    }
    p->mobj_handle = g->mobj;
    p->mat_rgba = p->amb_rgba = 0;
    p->ref0 = p->ref1 = p->dst_alpha = 0;
    p->n_texmtx = k;
    t = (HsdNativeMobjPatchTexMtx *)(p+1);
    for(i=0; i<n; i++) {
        if(memcmp(g->sent[i], m[i], sizeof(Mtx)) != 0) {
            memcpy(g->sent[i], m[i], sizeof(Mtx));
            t->slot = 0;
            t->mtx_id = id[i];
            t->is_post = 0;
            t->pad = 0;
            memcpy(t->mtx, m[i], sizeof(Mtx));
            t++;
        }
    }
    __PortGXHsdnEmit(tok);
    hdPatches++;
    return TRUE;
}

/* the group's colours as FaceDraw works them out */
static void HdColNow(HdGroup *g, HU3DDRAWOBJ *d, u32 *mat, u32 *amb)
{
    HU3DMODEL *modelP = d->model;
    HSFMATERIAL *matP = &d->object->mesh.material[g->mat];
    u8 r = matP->litColor[0]*(modelP->ambR * Hu3DAmbColR);
    u8 gr = matP->litColor[1]*(modelP->ambG * Hu3DAmbColG);
    u8 b = matP->litColor[2]*(modelP->ambB * Hu3DAmbColB);

    *amb = (u32)r<<24 | (u32)gr<<16 | (u32)b<<8 | 255;
    *mat = (u32)matP->color[0]<<24 | (u32)matP->color[1]<<16 | (u32)matP->color[2]<<8 | 255;
}

static BOOL HdColSend(HdGroup *g, HU3DDRAWOBJ *d)
{
    HsdNativeMobjPatchPkt *p;
    u32 mat, amb, tok;

    HdColNow(g, d, &mat, &amb);
    if(mat == g->matCol && amb == g->ambCol) {
        return TRUE;
    }
    p = HdPacket(HSDN_MOBJ_PATCH, sizeof *p, HSDN_PATCH_MAT_COL|HSDN_PATCH_AMB_COL, &tok);
    if(!p) {
        return FALSE;
    }
    p->mobj_handle = g->mobj;
    p->mat_rgba = g->matCol = mat;
    p->amb_rgba = g->ambCol = amb;
    p->ref0 = p->ref1 = p->dst_alpha = 0;
    p->n_texmtx = 0;
    __PortGXHsdnEmit(tok);
    hdColors++;
    return TRUE;
}

/* the normal matrix as E2LoadNrmMtx loads it */
static void HdNrm(Mtx src, float out[9])
{
    Mtx nrm E2_NOINIT;
    s32 i, k;

    switch(E2NrmMtx(src, nrm)) {
        case 0:
            for(i=k=0; i<3; i++) {
                out[k++] = src[i][0]; out[k++] = src[i][1]; out[k++] = src[i][2];
            }
            break;
        default:
            for(i=k=0; i<3; i++) {
                out[k++] = nrm[i][0]; out[k++] = nrm[i][1]; out[k++] = nrm[i][2];
            }
            break;
    }
}

/* runOut: one byte a list of the object, not 0 = outside the picture; NULL = draw them all */
static BOOL HdSend(HdGroup *g, HU3DDRAWOBJ *d, const float *nrm, u8 tag, const u8 *runOut)
{
    HSFSKIN *skin = HdPalette();
    HsdNativeDrawPobjPkt *p;
    u32 tok, words = 0, *mask;
    s32 i, k;

    if(runOut) {
        runOut += g->first;
        for(i=k=0; i<g->num; i++) {
            k += runOut[i] != 0;
        }
        if(k == g->num) {
            return TRUE;
        }
        if(k) {
            words = (g->num+31) >> 5;
        }
    }

    if(g->hidden) {
        return TRUE;
    }
    if((g->dyn || g->nScroll) && !HdMtxSend(g, d)) {
        return FALSE;
    }
    if(shadowModelDrawF == FALSE && HdColorF(d->model) && !HdColSend(g, d)) {
        return FALSE;
    }
    p = HdPacket(tag, sizeof *p + (12+9)*sizeof(float) + words*sizeof(u32), HSDN_DRAW_FLAG_HAS_NRM | (words ? HSDN_DRAW_FLAG_HAS_MASK : 0) | (skin ? HSDN_DRAW_FLAG_HAS_BONES : 0), &tok);
    if(!p) {
        return FALSE;
    }
    p->mobj_handle = g->mobj;
    p->buf_handle = g->buf;
    p->cull = g->cull;
    p->mtx_mode = HSDN_MTX_RIGID;
    p->pal_count = 1;
    p->pad = skin ? skin->bank : 0;
    memcpy(p+1, d->matrix, sizeof(Mtx));
    memcpy((float *)(p+1)+12, nrm, 9*sizeof(float));
    if(words) {
        mask = (u32 *)(p+1)+21;
        memset(mask, 0, words*sizeof(u32));
        for(i=0; i<g->num; i++) {
            if(!runOut[i]) {
                mask[i >> 5] |= 1u << (i & 31);
            }
        }
    }
    __PortGXHsdnEmit(tok);
    hdPackets++;
    return TRUE;
}

static void HdAttr(HsdNativeAttrDesc *a, u8 attr, const void *data, u8 cnt, u8 type, u8 stride)
{
    memset(a, 0, sizeof *a);
    a->data_ptr = (uintptr_t)data;
    a->attr = attr;
    a->attr_type = 3; /* GX_INDEX16 */
    a->comp_cnt = cnt;
    a->comp_type = type;
    a->stride = stride;
    a->is_le = 1;
}

/* behind the last list of a group that was drawn the old way: keep it */
static BOOL HdCapture(HdObj *o, HdGroup *g, HU3DDRAWOBJ *d)
{
    HSFOBJECT *obj = d->object;
    HSFMATERIAL *matP = &obj->mesh.material[g->mat];
    HsdNativeMobjCapturePkt *c;
    Mtx m[HD_MTX_MAX] E2_NOINIT;
    u8 id[HD_MTX_MAX];
    s32 n;
    u32 tok;
    HSFSKIN *skin = HdPalette();
    BOOL colorF = matP->attrNum == 0 && o->pass && !skin ? obj->mesh.color != NULL : matP->vtxMode == 5; /* as E2VtxSet */

    if(!g->mobj) {
        g->mobj = __PortGXHsdnAllocMobjHandle();
        if(g->mobj >= 4096) {
            __PortGXHsdnFreeMobjHandle(g->mobj);
            g->mobj = 0;
            return FALSE;
        }
        hdMatHandles++;
    }
    if(++g->serial == 0) {
        g->serial = 1;
    }
    c = HdPacket(HSDN_MOBJ_CAPTURE, sizeof *c, g->serial, &tok);
    if(!c) {
        return FALSE;
    }
    c->mobj_handle = g->mobj;
    __PortGXHsdnEmit(tok);
    HdColNow(g, d, &g->matCol, &g->ambCol);
    free(g->sent);
    g->sent = NULL;
    n = HdMtxNow(g, d, id, m);
    if(n) {
        g->sent = malloc(n*sizeof *g->sent);
        if(!g->sent) {
            return FALSE;
        }
        memcpy(g->sent, m, n*sizeof *g->sent);
    }
    if(!g->buf) {
        HsdNativeBufUploadPkt *p;
        HsdNativeAttrDesc *a;
        s32 na = 2 + (colorF ? 1 : 0) + (matP->attrNum ? 1 : 0) + (skin ? 1 : 0);
        HSFDRAWDATA *end = &DrawData[g->first+g->num-1];

        if(!HdNormals(obj) || (colorF && !obj->mesh.color) || (matP->attrNum && !obj->mesh.st)) {
            return FALSE;
        }
        g->buf = __PortGXHsdnAllocBufHandle();
        if(g->buf >= 4096) {
            __PortGXHsdnFreeBufHandle(g->buf);
            g->buf = 0;
            return FALSE;
        }
        hdBufHandles++;
        if(++g->bufSerial == 0) {
            g->bufSerial = 1;
        }
        p = HdPacket(HSDN_BUF_UPLOAD, sizeof *p + na*sizeof *a + g->num*sizeof(u32), g->bufSerial, &tok);
        if(!p) {
            return FALSE;
        }
        p->buf_handle = g->buf;
        p->dl_ptr = (uintptr_t)((u8 *)DLBufStartP+DrawData[g->first].dlOfs);
        p->dl_bytes = end->dlOfs+end->dlSize-DrawData[g->first].dlOfs;
        p->vcd_mtx_mask = 0;
        p->n_attrs = na;
        p->max_mtx_row = 0;
        p->has_nbt = 0;
        p->has_nrm = 1;
        p->n_parts = g->num;
        a = (HsdNativeAttrDesc *)(p+1);
        HdAttr(a++, GX_VA_POS, HdVtx(obj), GX_POS_XYZ, GX_F32, sizeof(HuVecF));
        if(!E2NrmF32(d->model)) {
            HdAttr(a++, GX_VA_NRM, HdNormals(obj), GX_NRM_XYZ, GX_S8, 3);
        } else {
            HdAttr(a++, GX_VA_NRM, HdNormals(obj), GX_NRM_XYZ, GX_F32, sizeof(HuVecF));
        }
        if(colorF) {
            HdAttr(a++, GX_VA_CLR0, obj->mesh.color->data, GX_CLR_RGBA, GX_RGBA8, sizeof(GXColor));
        }
        if(matP->attrNum) {
            HdAttr(a++, GX_VA_TEX0, obj->mesh.st->data, GX_TEX_ST, GX_F32, sizeof(HuVec2f));
        }
        if(skin) {
            HdAttr(a++, GX_VA_TEX7, skin->bind, GX_TEX_ST, GX_F32, 2*sizeof(float));
        }
        for(n=0; n<g->num; n++) {
            HSFDRAWDATA *dd = &DrawData[g->first+n];
            ((u32 *)a)[n] = dd->dlOfs+dd->dlSize-DrawData[g->first].dlOfs;
        }
        __PortGXHsdnEmit(tok);
    }
    hdCaptures++;
    return TRUE;
}

/* after every list the old path called for hdAfter */
static void HdAfterList(HU3DDRAWOBJ *d, s32 draw)
{
    HdObj *o = hdAfter;
    HdGroup *g;

    if(!o || hdAfterG >= o->nGrp) {
        return;
    }
    g = &o->grp[hdAfterG];
    if(draw != g->first+g->num-1) {
        return;
    }
    hdAfterG++;
    if(g->hidden) {
        return;
    }
    if(hdCalls == hdAfterCalls) { /* the old path left the list out for a reason this file does not know: there is nothing to keep */
        hdAfterFail = TRUE;
        return;
    }
    hdAfterCalls = hdCalls;
    if(o->state == HD_READY) {
        float nrm[9];
        HdNrm(d->matrix, nrm);
        HdSend(g, d, nrm, HSDN_VERIFY_POBJ, NULL);
    } else if(!hdAfterFail && !HdCapture(o, g, d)) {
        hdAfterFail = TRUE;
    }
}

static void HdAfterObj(void)
{
    HdObj *o = hdAfter;

    if(!o) {
        return;
    }
    hdAfter = NULL;
    if(o->state != HD_READY) {
        if(!hdAfterFail && hdAfterG == o->nGrp) {
            o->state = HD_WAIT;
        } else {
            o->rest = GlobalCounter+300;
        }
    }
}

static BOOL HdArrived(HdObj *o)
{
    HdGroup *g = o->grp;
    s32 i;

    for(i=0; i<o->nGrp; i++, g++) {
        if(g->hidden) {
            continue;
        }
        if(vgx_hsdn_mat_ok[g->mobj] != g->serial || vgx_hsdn_buf_ok[g->buf] != g->bufSerial) {
            return FALSE;
        }
    }
    __atomic_thread_fence(__ATOMIC_ACQUIRE);
    return TRUE;
}

/* a drawn template whose static buffer the back end could not keep (out of memory): it has to go the old way again */
static BOOL HdBufsKept(const HdObj *o)
{
    const HdGroup *g = o->grp;
    s32 i;

    for(i=0; i<o->nGrp; i++, g++) {
        if(!g->hidden && vgx_hsdn_buf_ok[g->buf] != g->bufSerial) {
            return FALSE;
        }
    }
    return TRUE;
}

static void HdInit(void)
{
    hdMode = PortCfgInt("MP5_HSF_DIRECT", 1);
    if(hdMode && __PortGXHsdnMode() != 2) {
        hdMode = 0;
    }
    hdColor = PortCfgInt("MP5_HSF_COLOR", 1);
    hdLazy = PortCfgInt("MP5_HSF_LAZY", 4);
    if(hdLazy < 1) {
        hdLazy = 1;
    }
    hdStatStep = GlobalCounter;
    fprintf(stderr, "hsfdirect: MP5_HSF_DIRECT=%d\n", (int)hdMode);
}

/* TRUE: the object is drawn (or has nothing to draw in this pass) */
static BOOL HdDraw(HU3DDRAWOBJ *d, HSFBUFFER *faceBuf, const u8 *runOut)
{
    HSFOBJECT *objPtr = d->object;
    HU3DMODEL *modelP = d->model;
    HdObj *o;
    HdGroup *g;
    float nrm[9];
    s32 why = HDR_CHANGED, i;
    u32 now = GlobalCounter, epoch, gen, seen;
    u8 pass = shadowModelDrawF != FALSE;

    hdAfter = NULL;
    if(hdMode <= 0) {
        if(hdMode == 0) {
            return FALSE;
        }
        HdInit();
        if(!hdMode) {
            return FALSE;
        }
    }
    if(hdStateOnly || gPortDrawSkip || !__PortGXHsdnReady()) {
        return FALSE;
    }
    if(vgx_hsdn_bad) {
        fprintf(stderr, "hsfdirect: switched off (see above)\n");
        hdMode = 0;
        return FALSE;
    }
    HdLog();
    HdSweep();
    if(pass && !(Hu3DObjInfoP->attr & HU3D_CONST_SHADOW)) {
        return hdMode == 1; /* FaceDrawShadow leaves every list of it out */
    }
    if(!pass) {
        hdLastOk = FALSE;
    }
    if(objPtr->mesh.cenvNum != 0 && (!Hu3DObjInfoP->skin || Hu3DObjInfoP->skin->cpu
        || Hu3DObjInfoP->skin->kind < HSFSKIN_STILL)) {
        HdCount(HDR_SKIN);
        return FALSE;
    }
    if(!pass && modelP->projBit) {
        HdCount(HDR_PROJ);
        return FALSE;
    }
    o = HdFind(DrawData, modelP, pass);
    if(!o) {
        HdCount(HDR_FULL);
        return FALSE;
    }
    seen = o->seen;
    o->seen = now;
    if(o->state == HD_READY && !HdBufsKept(o)) {
        o->state = HD_WAIT;
        o->changed = now;
    }
    if((s32)(now-o->rest) < 0) {
        HdCount(HDR_REST);
        return FALSE;
    }
    if(o->state == HD_READY && hdMode == 1 && now-seen <= 1 && (now+((u32)(uintptr_t)o >> 6))%hdLazy != 0 && o->obj == objPtr && o->faces == faceBuf->data
        && o->dl == DLBufStartP && HdQuick(o, d, FALSE)) {
        if(!pass) {
            matKeepValid = FALSE;
            e2TevKey = 0;
            HdLight(modelP, o->grp[0].pow);
        }
        hdMShadowOk = hdMReflectOk = hdMHiliteOk = FALSE;
        goto draw;
    }
    if(now-o->win > 300) {
        o->win = now;
        o->nChange = o->nGeom = 0;
    }
    epoch = gxglue_write_epoch();
    if(epoch != o->epoch || o->bake != Hu3DObjInfoP->bakeF || o->obj != objPtr || o->faces != faceBuf->data || o->dl != DLBufStartP) {
        BOOL newF = !o->grp || o->bake != Hu3DObjInfoP->bakeF || o->obj != objPtr || o->faces != faceBuf->data || o->dl != DLBufStartP;

        gen = newF ? 0 : host_gx_write_generation(DLBufStartP, o->dlLen);
        if(newF || gen != o->genDl) {
            if(!HdGroups(o, d, faceBuf)) {
                HdFreeGroups(o);
                o->rest = now+600;
                HdCount(HDR_GEOM);
                return FALSE;
            }
            o->genDl = host_gx_write_generation(DLBufStartP, o->dlLen);
            o->genArr = HdArrayGen(o, d);
            o->state = HD_RAW;
            o->changed = now;
        } else {
            gen = HdArrayGen(o, d);
            if(gen != o->genArr) {
                o->genArr = gen;
                o->state = HD_RAW;
                o->changed = now;
                if(++o->nGeom >= 4) {
                    /* a mesh that moves: a door swings for 15 to 20 steps and then hangs still for a hundred, and the old path costs more than twice as much; one that is
                     * found moving again and again is left alone for longer (from MP4: m414 there had 60 such parts) */
                    o->rest = now+(o->nGeom >= 10 ? 300 : 24);
                }
                for(i=0; i<o->nGrp; i++) {
                    if(!HdFreeBuf(&o->grp[i])) {
                        return FALSE;
                    }
                }
                HdCount(HDR_GEOM);
                return FALSE;
            }
        }
        o->epoch = epoch;
    }
    if(!pass) {
        matKeepValid = FALSE; /* HdKey may load lights */
        e2TevKey = 0;
    }
    if(HdKey(o, d, &why)) {
        HdCount(why);
        o->state = HD_RAW;
        o->changed = now;
        if(why != HDR_CHANGED) {
            o->keyLen = 0;
            o->rest = now+(why == HDR_HOOK ? 60 : 300);
        } else if(++o->nChange >= 12) {
            o->rest = now+300; /* fades, colour cycles: the old path sends only what changed */
        }
        return FALSE;
    }
    hdMShadowOk = hdMReflectOk = hdMHiliteOk = FALSE;
    if(o->state != HD_READY) {
        if(o->state == HD_WAIT) {
            if(HdArrived(o)) {
                o->state = HD_READY;
            } else if(now-o->changed > 120) {
                static s32 said;
                if(said < 12) {
                    said++;
                    fprintf(stderr, "hsfdirect: the front end did not take \"%s\" (pass %d, %d groups, envelopes %d, skin %d%s)\n", objPtr->name, (int)pass, (int)o->nGrp,
                        (int)objPtr->mesh.cenvNum, Hu3DObjInfoP->skin ? (int)Hu3DObjInfoP->skin->kind : -1, Hu3DObjInfoP->skin && Hu3DObjInfoP->skin->cpu ? " by the CPU" : "");
                }
                o->rest = now+600;
                o->state = HD_RAW;
            }
        } else if(now != o->changed) {
            hdAfter = o;
            hdAfterG = 0;
            hdAfterFail = FALSE;
            hdAfterCalls = hdCalls;
            o->changed = now;
        }
        if(o->state != HD_READY) {
            HdCount(HDR_SETTLING);
            return FALSE;
        }
    }
    if(hdMode == 2) {
        hdAfter = o;
        hdAfterG = 0;
        hdAfterCalls = hdCalls;
        return FALSE;
    }
    HdQuick(o, d, TRUE);
draw:
    if(HdPalette() && !HdBones(HdPalette())) {
        return FALSE;
    }
    HdNrm(d->matrix, nrm);
    for(i=0, g=o->grp; i<o->nGrp; i++, g++) {
        if(i && g->light && !pass) {
            HdLight(modelP, g->pow);
        }
        if(!HdSend(g, d, nrm, HSDN_DRAW_POBJ, runOut)) {
            if(i == 0) {
                return FALSE;
            }
            break; /* (out of packet memory in the middle of an object: cannot happen, a full segment is handed over) */
        }
    }
    totalPolyCnt += Hu3DObjInfoP->triCnt;
    HdCount(HDR_DRAWN);
    if(!pass) {
        g = &o->grp[o->nGrp-1];
        hdLast = *d;
        hdLastFace = (HSFFACE *)faceBuf->data+g->face;
        hdLastDraw = g->first;
        hdLastDl = DLBufStartP;
        hdLastData = DrawData;
        hdLastOk = TRUE;
    }
    return TRUE;
}

/* Game code that draws by itself may lean on registers the last model left behind: set them as the old path would have. */
static void HdSettle(void)
{
    if(!hdLastOk || shadowModelDrawF != FALSE) {
        return;
    }
    hdLastOk = FALSE;
    hdStateOnly = hdLastFace;
    ObjDraw(&hdLast);
    hdStateOnly = NULL;
    hdSettles++;
}

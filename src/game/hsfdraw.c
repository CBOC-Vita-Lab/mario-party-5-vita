#include "game/hu3d.h"

#include "game/hsfload.h"
#include "game/sprite.h"
#include "game/disp.h"

#include "humath.h"
#include "string.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h"
extern s32 Hu3DDrawLessBits;
s32 Hu3DDrawLessGet(void);
#define DRAWLESS(bit) ((Hu3DDrawLessBits < 0 ? Hu3DDrawLessGet() : Hu3DDrawLessBits) & (bit))
#include <stdlib.h>
#include "port/test_env.h"
#include "port/pose_math.h"
#include "port/boxcull.h"
#include "port/hsfskin.h"
#include "port/pass_reuse.h"
#include "port/hsflod.h"
#include "game/object.h"
#include <time.h>
#include <stdio.h>
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif
#endif

#define DRAW_OBJ_MAX 512

#define PTR_INVALID ((void *)-1)

#define HSF_TEXID_TL32 0x8000

#define MTXBUF_MAX 96

/* The console build zero-fills every local (-ftrivial-auto-var-init=zero), here a memset call per temporary matrix and object.
 * E2_NOINIT marks matrices that are wholly written before anything reads them; E2_ZERO keeps the zero where a singular input would
 * leave one unwritten. */
#if defined(TARGET_PC) && defined(__GNUC__) && __GNUC__ >= 12
#define E2_NOINIT __attribute__((uninitialized))
#define E2_ZERO(m) memset((m), 0, sizeof(m));
#else
#define E2_NOINIT
#define E2_ZERO(m)
#endif

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

static void objCall(HU3DMODEL *modelP, HSFOBJECT *objPtr);
#ifdef TARGET_PC
typedef struct BakeModel_s BAKEMODEL;
static BAKEMODEL *bakeCur;
static BOOL BakeBegin(HU3DMODEL *modelP);
static void BakeModelDraw(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale);
static BOOL e2CullArmed;
static BOOL BakeSkips(HSFOBJECT *objPtr);
static BOOL BakeHas(HSFOBJECT *objPtr);
static BOOL RigDraw(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale);
static BOOL CrowdDraw(HU3DMODEL *modelP, Mtx mtx);
static BOOL RigHas(HSFOBJECT *objPtr, HU3DMODEL *modelP);
static BOOL E2CullTest(HU3DMODEL *modelP, HSFOBJECT *objPtr, Mtx mtx);
static BOOL E2ShadowPartUseless(HU3DMODEL *modelP, HSFOBJECT *objPtr, Mtx mtx);
static void E2VtxSetupShadow(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP);
#endif
static void objMesh(HU3DMODEL *modelP, HSFOBJECT *objPtr);
static void FaceDraw(HU3DDRAWOBJ *modelP, HSFFACE *face);

static GXTevKColorSel SetKColor(GXTevStageID tevStage, u8 color);
static GXTevKColorSel SetKColorRGB(GXTevStageID tevStage, GXColor *color);
static void FlushKColor(void);
static void SetReflect(HU3DDRAWOBJ *drawObj, s16 tevStage, s16 texCoord, u8 color);
static void SetReflectTexMtx(HU3DDRAWOBJ *drawObj);
static void SetProjection(HU3DDRAWOBJ *drawObj, s16 tevStage, s16 projNo, s16 texCoord, GXTexMapID texMap, u32 texMtx);
static void SetShadowTex(void);
static void SetShadow(HU3DDRAWOBJ *drawObj, s16 tevStage, s16 texCoord);
static void FaceDrawShadow(HU3DDRAWOBJ *modelP, HSFFACE *face);
static void LoadTexture(HU3DMODEL *modelP, HSFBITMAP *bmpPtr, HSFATTRIBUTE *attrP, s16 texId);
static void objNull(HU3DMODEL *modelP, HSFOBJECT *objPtr);
static void objRoot(HU3DMODEL *modelP, HSFOBJECT *objPtr);
static void objJoint(HU3DMODEL *modelP, HSFOBJECT *objPtr);
static void objMap(HU3DMODEL *modelP, HSFOBJECT *objPtr);
static void objReplica(HU3DMODEL *modelP, HSFOBJECT *objPtr);
static void ObjDraw(HU3DDRAWOBJ *arg0);
static void MDObjCall(HSFDATA *hsf, HSFOBJECT *objPtr);
static void MDObjMesh(HSFDATA *hsf, HSFOBJECT *objPtr);
static void MDFaceDraw(HSFOBJECT *objPtr, HSFFACE *face);
static s32 MakeCalcNBT(HSFOBJECT *objPtr, HSFFACE *face, s16 endVtx, s16 startVtx);
static s32 MakeNBT(HSFOBJECT *objPtr, HSFFACE *face, s16 endVtx, s16 startVtx);
static void MDFaceCnt(HSFOBJECT *objPtr, HSFFACE *face);

void GXResetWriteGatherPipe(void);


static HU3DDRAWOBJ DrawObjData[DRAW_OBJ_MAX];
static HSFATTRIBUTE *BmpPtrBak[8];
static Mtx MTXBuf[MTXBUF_MAX];
static HuVecF scaleBuf[MTXBUF_MAX];
static GXColor texCol[16];
static Mtx hiliteMtx;
static s16 DrawObjNum[DRAW_OBJ_MAX];
static HuVecF NBTB;
static HuVecF NBTT;
HuVecF PGMaxPos;
HuVecF PGMinPos;

s16 MTXIdx;
static HSFMATERIAL *materialBak;
static u8 polyTypeBak;
static s32 shadingBak;
static void *DLBufP;
static void *DLBufStartP;
static HSFDRAWDATA *DrawData;
static s32 drawCnt;
static s16 lightBit;
static s16 DrawObjIdx;
static HSFCONSTDATA *Hu3DObjInfoP;
static s16 reflectionMapNo;
static s16 hiliteMapNo;
#ifndef TARGET_PC
static s16 vtxModeBak;
#endif
static s32 attachMotionF;
static s16 shadowMapNo;
static s16 toonMapNo;
static s16 projectionMapNo;
static GXColor kColor;
static s32 kColorIdx;
static HU3DMODELID hookIdx;
u32 totalPolyCnt;
u32 totalPolyCnted;
u32 totalMatCnt;
u32 totalMatCnted;
u32 totalTexCnt;
u32 totalTexCnted;
u32 totalTexCacheCnt;
u32 totalTexCacheCnted;
s16 modelMeshNum;
s16 modelObjNum;
static BOOL DLFirstF;
static u16 matChgCnt;
static u16 triCnt;
static u16 quadCnt;
static u16 faceCnt;
static u16 *faceNumBuf;
static s32 DLTotalNum;
static u32 totalSize;
static u32 mallocNo;
static s32 curModelID;
static s16 polySize;
static BOOL PGFinishF;
static char *PGName;
static BOOL matHookCallF;
static BOOL TL32F;
static BOOL cancelTRXF;

#ifdef TARGET_PC
/* E2 draw-path options (bit set = on). Host: env MP5_E2=<hex> (default all), MP5_E2_VERIFY=1 re-runs every skipped GX state block
 * and compares the SDK's register shadow before/after (counts mismatches in Hu3DE2Stats). Vita: set Hu3DDrawOpt from the settings. */
#define E2_BLEND  0x1  /* skip GXSetBlendMode when the mode did not change inside an object */
#define E2_MATKEEP 0x2 /* keep the material state between consecutive plain objects of one model */
#define E2_TEXOBJ 0x4  /* cache GXTexObj/GXTlutObj per HSFATTRIBUTE (Party Board OPTIMIZED_TEXTURE_LOADING, as a side table) */
#define E2_CULL   0x8  /* per-object frustum culling of rigid meshes */
#define E2_VERIFY 0x100
#define E2_TEVKEY 0x200  /* the TEV / channel set-up of a plain material is not sent again when the last one was the same */
#define E2_TRSFAST 0x400 /* node matrices written out instead of multiplied together */
u32 Hu3DDrawOpt = 0x67F; /* all options except E2_VERIFY (0x100). E2_CULL also has its own switch: MP5_CULL3D=0 */
/* MP5_DRAWLESS (bits, default all): draws that change nothing on the screen are not issued.
 *   1  neighbouring strips of one material are one display list call (their lists are neighbours in memory; same triangles, same order);
 *      in a mesh whose lists are tested one by one (MP5_FACECULL) only while they lie close together: MP5_FACECHUNK, percent of the mesh
 *   2  an object that covers less than about 2 pixels of the 960x544 picture is left out (main view only, never the shadow pass)
 *   4  shadow pass: an object that casts no shadow writes no state either
 *   8  board spaces: off-screen ones left out exactly, the others one draw (board/masu.c)
 *  16  sprites that are fully transparent, have no size or lie outside their scissor box (sprput.c)
 *  32  materials with alpha 0 (invAlpha 1) and no reflection or highlight */
s32 Hu3DDrawLessBits = -1;
s32 Hu3DDrawLessGet(void)
{
    if(Hu3DDrawLessBits < 0) {
        const char *e = getenv("MP5_DRAWLESS");
        Hu3DDrawLessBits = (e && *e) ? (s32)(strtol(e, NULL, 0) & 0xFF) : 0xFF;
    }
    return Hu3DDrawLessBits;
}
#define DL_JOINED 4 /* HSFDRAWDATA.flags: the entry covers polyCnt FACES (else polyCnt counts polygons, and a strip is one face) */
u32 Hu3DE2Stats[8]; /* 0 blend skipped, 1 material block skipped, 2 texobj hit, 3 texobj miss, 4 culled, 5 verify mismatches, 6 objects, 7 cull candidates */
static BOOL e2Init;
static s32 blendBak = -1;
static BOOL matKeepValid;
static HU3DMODEL *matKeepModel;
static u32 matKeepObjFlags;
static u32 matKeepConstAttr;
static BOOL matPlain;
static u64 e2TevKey;      /* E2_TEVKEY: what the TEV and channel registers were last set to, 0 = not known */
extern void *gx;

static void E2Init(void)
{
    const char *e;

    e2Init = TRUE;
    e = MP5_TEST_ENV("MP5_E2");
    if(e && *e) {
        Hu3DDrawOpt = (u32)strtoul(e, NULL, 16);
    }
    e = MP5_TEST_ENV("MP5_E2_VERIFY");
    if(e && *e == '1') {
        Hu3DDrawOpt |= E2_VERIFY;
    }
}

/* verify aid: the first few differing words (byte offset in the SDK's gx struct, before -> after) of a skipped-but-verified block */
static u32 e2GxSnap[0x4F0/4];
static void E2ReportDiff(void)
{
    static s32 reported;
    const u32 *p = (const u32 *)gx;
    s32 i;

    for(i=1; i<0x4F0/4 && reported<16; i++) {
        if(p[i] != e2GxSnap[i]) {
            fprintf(stderr, "[e2verify] gx+0x%X: %08X -> %08X\n", i*4, e2GxSnap[i], p[i]);
            reported++;
        }
    }
}

/* hash of the SDK's register shadow (everything before dirtyState) */
u32 Hu3DE2GxHash(void);
static u32 E2GxHash(void)
{
    const u32 *p = (const u32 *)gx;
    u32 h = 2166136261u;
    s32 i;

    for(i=1; i<0x4F0/4; i++) { /* word 0: only whether the last write was a BP or an XF one */
        h = (h ^ p[i]) * 16777619u;
    }
    return h;
}

u32 Hu3DE2GxHash(void)
{
    return E2GxHash();
}

#define E2_OPT(m) (Hu3DDrawOpt & (m))
extern int PortCfgInt(const char *key, int def);
extern u32 host_gx_write_generation(const void *p, size_t n);
extern void gxglue_list_break(void);
static const u8 *E2RunCull(HU3DDRAWOBJ *drawObj, BOOL armedF);
static u8 e2RunAll[1]; /* E2RunCull: the whole object is off screen */
static BOOL e2CullArmed;
static BOOL e2PostArmed;
static s32 e2RunMode;
#define E2_INVALIDATE() do { matKeepValid = FALSE; blendBak = -1; } while(0)
#ifdef TARGET_PC
/* E2: the inverse of the camera matrix is needed per drawn object (shadow / projection texture matrices); the camera does not change
 * between objects, so keep the last one (bit-identical: same input -> same output). */
static Mtx e2InvCamIn;
static Mtx e2InvCamOut;
static BOOL e2InvCamOK;
static void E2InvCamera(Mtx out)
{
    if(!e2InvCamOK || memcmp(e2InvCamIn, Hu3DCameraMtx, sizeof(Mtx)) != 0) {
        memcpy(e2InvCamIn, Hu3DCameraMtx, sizeof(Mtx));
        PSMTXInverse(Hu3DCameraMtx, e2InvCamOut);
        e2InvCamOK = TRUE;
    }
    memcpy(out, e2InvCamOut, sizeof(Mtx));
}

static inline void E2BuildTrsMtx(Mtx out, Vec *pos, Vec *rot, Vec *scale)
{
    if(rot->x == 0.0f && rot->y == 0.0f && rot->z == 0.0f) {
        out[0][0] = scale->x; out[0][1] = 0.0f;     out[0][2] = 0.0f;     out[0][3] = pos->x;
        out[1][0] = 0.0f;     out[1][1] = scale->y; out[1][2] = 0.0f;     out[1][3] = pos->y;
        out[2][0] = 0.0f;     out[2][1] = 0.0f;     out[2][2] = scale->z; out[2][3] = pos->z;
    } else {
        PSMTXScale(out, scale->x, scale->y, scale->z);
        mtxRotCat(out, rot->x, rot->y, rot->z);
        mtxTransCat(out, pos->x, pos->y, pos->z);
    }
}

/* what E2BuildTrsMtx makes (z * y * x rotation * scale, then the position), written out: one matrix instead of up to three products.
 * Rounding differs in the last bits; only the draw walk uses it, never a position the game asks for (MP5_E2 bit 0x400 off = the old way) */
void E2BuildTrsFast(Mtx out, const HSFTRANSFORM *t)
{
    PoseTrs(out, &t->pos.x, &t->rot.x, &t->scale.x);
}

static inline void E2ApplyTrsMtx(Mtx dst, Mtx parent, HSFTRANSFORM *t)
{
    if(t->rot.x == 0.0f && t->rot.y == 0.0f && t->rot.z == 0.0f
        && t->pos.x == 0.0f && t->pos.y == 0.0f && t->pos.z == 0.0f
        && t->scale.x == 1.0f && t->scale.y == 1.0f && t->scale.z == 1.0f) {
        PSMTXCopy(parent, dst);
    } else {
        Mtx mtx E2_NOINIT;
        if(E2_OPT(E2_TRSFAST)) {
            E2BuildTrsFast(mtx, t);
        } else {
            E2BuildTrsMtx(mtx, &t->pos, &t->rot, &t->scale);
        }
        PSMTXConcat(parent, mtx, dst);
    }
}

/* the normal matrix of a model-view matrix: 0 = the matrix itself, 1 = nrm */
static inline s32 E2NrmMtx(Mtx src, Mtx nrm)
{
    float r0, r1, r2, d01, d02, d12;
    float tol;

    r0 = src[0][0] * src[0][0] + src[0][1] * src[0][1] + src[0][2] * src[0][2];
    r1 = src[1][0] * src[1][0] + src[1][1] * src[1][1] + src[1][2] * src[1][2];
    r2 = src[2][0] * src[2][0] + src[2][1] * src[2][1] + src[2][2] * src[2][2];
    d01 = src[0][0] * src[1][0] + src[0][1] * src[1][1] + src[0][2] * src[1][2];
    d02 = src[0][0] * src[2][0] + src[0][1] * src[2][1] + src[0][2] * src[2][2];
    d12 = src[1][0] * src[2][0] + src[1][1] * src[2][1] + src[1][2] * src[2][2];
    if(fabsf(r0 - 1.0f) < 1e-5f && fabsf(r1 - 1.0f) < 1e-5f && fabsf(r2 - 1.0f) < 1e-5f
        && fabsf(d01) < 1e-5f && fabsf(d02) < 1e-5f && fabsf(d12) < 1e-5f) {
        return 0;
    }
    tol = r0 * 1e-5f;
    if(r0 > 1e-12f && fabsf(r1 - r0) < tol && fabsf(r2 - r0) < tol
        && fabsf(d01) < tol && fabsf(d02) < tol && fabsf(d12) < tol) {
        float inv = 1.0f / r0;
        nrm[0][0] = src[0][0] * inv; nrm[0][1] = src[0][1] * inv; nrm[0][2] = src[0][2] * inv; nrm[0][3] = 0.0f;
        nrm[1][0] = src[1][0] * inv; nrm[1][1] = src[1][1] * inv; nrm[1][2] = src[1][2] * inv; nrm[1][3] = 0.0f;
        nrm[2][0] = src[2][0] * inv; nrm[2][1] = src[2][1] * inv; nrm[2][2] = src[2][2] * inv; nrm[2][3] = 0.0f;
        return 1;
    }
    E2_ZERO(nrm[0])
    E2_ZERO(nrm[1])
    E2_ZERO(nrm[2])
    PSMTXInvXpose(src, nrm);
    return 1;
}

static inline void E2LoadNrmMtx(Mtx src)
{
    Mtx nrm E2_NOINIT;

    if(shadowModelDrawF != FALSE) {
        return;
    }
    GXLoadNrmMtxImm(E2NrmMtx(src, nrm) ? nrm : src, 0);
}

static s16 e2VtxDescBak = -1;
static const void *e2ArrPtr[5];
static u8 e2ArrNrmStride;
static BOOL e2VtxCacheValid;
static BOOL e2ShadowDrawBak;
static u8 e2BmpNearBak[8];
static HU3DMODEL *e2VtxInvModel;
static BOOL e2ShadowVPOk;
static HU3DSHADOW *e2ShadowVPPtr;
static Mtx e2ShadowVP;
static BOOL e2ProjVPOk[HU3D_PROJ_MAX];
static Mtx e2ProjVP[HU3D_PROJ_MAX];
static BOOL e2CullTrigOk;
static float e2CullFov;
static float e2CullAspect;
static float e2CullTh;
static float e2CullTw;

static void E2VtxCacheReset(void)
{
    e2VtxDescBak = -1;
    e2ArrPtr[0] = NULL;
    e2ArrPtr[1] = NULL;
    e2ArrPtr[2] = NULL;
    e2ArrPtr[3] = NULL;
    e2ArrPtr[4] = NULL;
    e2ArrNrmStride = 0;
    e2VtxCacheValid = FALSE;
}

static BOOL e2ShadowStateOk; /* shadow pass: FaceDrawShadow's fixed state is set (MP5_SHADOW_TRIM bit 1) */
static u8 e2ShadowAlphaBak;

/* GPU skinning (hsfskin.c).  The mode word is 0 whenever anything but an ObjDraw of a skinned mesh can draw. */
extern void __PortGXSkinMode(uint32_t n);
static u32 e2SkinMode;

static void E2SkinModeSet(u32 mode)
{
    if(mode != e2SkinMode) {
        e2SkinMode = mode;
        __PortGXSkinMode(mode);
    }
}

/* before the object's matrix is loaded: a mesh on one bone gets that bone's matrix, one on several their palette */
/* before anything looks at the matrix: a mesh that hangs on one bone moves with it */
static void E2SkinPose(HU3DDRAWOBJ *drawObj)
{
    HSFSKIN *skin = Hu3DGpuSkinDraw(drawObj->object);
    if(skin && skin->kind == HSFSKIN_RIGID) {
        Mtx m;
        PSMTXConcat(drawObj->matrix, skin->pal[0], m);
        PSMTXCopy(m, drawObj->matrix); /* (nothing reads the record after its draw) */
    }
}

/* the bones and the mode word, for lists that are called */
static void E2SkinSend(HU3DDRAWOBJ *drawObj)
{
    HSFSKIN *skin = Hu3DGpuSkinDraw(drawObj->object);
    if(skin && skin->kind == HSFSKIN_PALETTE) {
        Hu3DGpuSkinSend(skin);
    }
    E2SkinModeSet(Hu3DGpuSkinMode(skin));
}

static BOOL hdLightOk;
static void E2StateCacheReset(void)
{
    hdLightOk = FALSE; /* (the camera may move between passes) */
    s16 i;

    e2ShadowStateOk = FALSE;

    for(i = 0; i < 8; i++) {
        BmpPtrBak[i] = PTR_INVALID;
        e2BmpNearBak[i] = 0;
    }
    materialBak = PTR_INVALID;
    shadingBak = -1;
    e2TevKey = 0;
    E2_INVALIDATE();
    E2VtxCacheReset();
}

static void E2VPReset(void)
{
    s16 i;

    e2ShadowVPOk = FALSE;
    e2ShadowVPPtr = NULL;
    for(i = 0; i < HU3D_PROJ_MAX; i++) {
        e2ProjVPOk[i] = FALSE;
    }
}

static inline void E2EnsureShadowVP(void)
{
    if(!e2ShadowVPOk || e2ShadowVPPtr != Hu3DShadow) {
        PSMTXConcat(Hu3DShadow->projMtx, Hu3DShadow->lookAtMtx, e2ShadowVP);
        e2ShadowVPPtr = Hu3DShadow;
        e2ShadowVPOk = TRUE;
    }
}

static inline void E2EnsureProjVP(s16 idx)
{
    if(!e2ProjVPOk[idx]) {
        PSMTXConcat(Hu3DProjection[idx].projMtx, Hu3DProjection[idx].lookAtMtx, e2ProjVP[idx]);
        e2ProjVPOk[idx] = TRUE;
    }
}
#endif


typedef struct E2TexEnt_s {
    HSFATTRIBUTE *attr;
    HSFBITMAP *bmp;
    void *data;
    void *pal;
    u32 wrapS, wrapT, flag, maxLod, bmpMaxLod;
    s16 sizeX, sizeY, texId, palSize;
    u8 fmt, pixSize, nearF;
    u8 hasTlut;
    GXTexObj tex;
    GXTlutObj tlut;
} E2TexEnt;
static E2TexEnt e2TexCache[1024];
#endif

u8 texMtxTbl[] = {
    GX_TEXMTX0, GX_TEXMTX1,
    GX_TEXMTX2, GX_TEXMTX3,
    GX_TEXMTX4, GX_TEXMTX5,
    GX_TEXMTX6, GX_TEXMTX7,
    GX_TEXMTX8, GX_TEXMTX9
};

static s16 oneceF = TRUE;
static GXColor firstTev = { 255, 255, 0, 0 };
static GXColor secondTev = { 0, 0, 255, 255 };

void Hu3DDrawPreInit(void)
{
    DrawObjIdx = 0;
#ifdef TARGET_PC
    E2StateCacheReset();
    E2VPReset();
    e2VtxInvModel = NULL;
    GXSetCullMode(GX_CULL_BACK);
#endif
}

#ifdef TARGET_PC
static void Hu3DDrawImpl(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale);
static void Hu3DDrawPostImpl(void);
/* E2 measurement (host): MP5_E2_TIME=1 sums the game thread's CPU time inside Hu3DDraw / Hu3DDrawPost (outermost calls) and the
 * thread's total, printed at exit as ms per Hu3DDrawPost call (= per frame). */
extern u32 GlobalCounter;
static s32 e2TimeOn = -1, e2Depth;
static double e2DrawNs, e2T0;
static double E2Now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    return ts.tv_sec*1e9 + ts.tv_nsec;
}
static void E2TimeFin(void)
{
    double n = (double)GlobalCounter;
    if(n > 0) {
        fprintf(stderr, "[e2time] draw path %.4f ms/frame, game thread total %.4f ms/frame over %.0f frames\n",
            e2DrawNs/n/1e6, (E2Now()-e2T0)/n/1e6, n);
        fprintf(stderr, "[e2stats] blendSkip=%u matSkip=%u texHit=%u texMiss=%u culled=%u verifyMismatch=%u objs=%u cullCand=%u\n",
            Hu3DE2Stats[0], Hu3DE2Stats[1], Hu3DE2Stats[2], Hu3DE2Stats[3], Hu3DE2Stats[4], Hu3DE2Stats[5], Hu3DE2Stats[6], Hu3DE2Stats[7]);
    }
}
static void E2TimeBegin(double *t)
{
    if(e2TimeOn < 0) {
        const char *e = MP5_TEST_ENV("MP5_E2_TIME");
        e2TimeOn = (e && *e == '1');
        if(e2TimeOn) {
            e2T0 = E2Now();
            atexit(E2TimeFin);
        }
    }
    if(e2TimeOn && e2Depth++ == 0) {
        *t = E2Now();
    }
}
static void E2TimeEnd(double t)
{
    if(e2TimeOn && --e2Depth == 0) {
        e2DrawNs += E2Now() - t;
    }
}
void Hu3DDraw(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale)
{
    double t = 0;
    E2TimeBegin(&t);
    Hu3DDrawImpl(modelP, mtx, scale);
    E2TimeEnd(t);
}
void Hu3DDrawPost(void)
{
    double t = 0;
    E2TimeBegin(&t);
    Hu3DDrawPostImpl();
    E2TimeEnd(t);
}
extern s32 Hu3DParticleStep(HU3DMODEL *modelP, Mtx *mtx, BOOL viewF);
extern BOOL Hu3DPartBatchAdd(HU3DMODEL *modelP, const Mtx m);
extern s32 Hu3DPartBatchNum(void);
extern void Hu3DPartBatchDraw(void);
void Hu3DPartBatchOut(void);
static void Hu3DDrawImpl(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale)
#else
void Hu3DDraw(HU3DMODEL *modelP, Mtx mtx, HuVecF *scale)
#endif
{
    HU3DDRAWOBJ *drawObj;
    HSFDATA *hsf;
    float z;
    HuVecF pos;
    s16 i;

    hsf = modelP->hsf;
    if(modelP->attr & HU3D_ATTR_HOOKFUNC) {
        drawObj = &DrawObjData[DrawObjIdx];
        PSMTXCopy(mtx, drawObj->matrix);
        pos.x = drawObj->matrix[0][3];
        pos.y = drawObj->matrix[1][3];
        pos.z = drawObj->matrix[2][3];
        z = VECMag(&pos);
        drawObj->z = z;
        drawObj->model = modelP;
        DrawObjIdx++;
        return;
    }
    modelMeshNum = 0;
    modelObjNum = 0;
#ifdef TARGET_PC
    if(!e2VtxCacheValid || e2ShadowDrawBak != shadowModelDrawF) {
        E2StateCacheReset();
        e2VtxCacheValid = TRUE;
        e2ShadowDrawBak = shadowModelDrawF;
        GXSetCullMode(GX_CULL_BACK);
    }
    (void)i;
#else
    GXSetCullMode(GX_CULL_BACK);
    for(i=0; i<8; i++) {
        BmpPtrBak[i] = PTR_INVALID;
    }
    vtxModeBak = -1;
    materialBak = PTR_INVALID;
#endif
    PSMTXCopy(mtx, MTXBuf[0]);
    scaleBuf[0] = *scale;
    MTXIdx = 1;
    cancelTRXF = FALSE;
    hookIdx = HU3D_MODELID_NONE;
    shadingBak = -1;
    matHookCallF = FALSE;
    if(modelP->motId != HU3D_MOTID_NONE) {
        attachMotionF = TRUE;
    } else {
        attachMotionF = FALSE;
    }
#ifdef TARGET_PC
    if(e2CullArmed && shadowModelDrawF == FALSE && (CrowdDraw(modelP, mtx) || RigDraw(modelP, mtx, scale))) {
        ;
    } else if(e2CullArmed && shadowModelDrawF == FALSE && BakeBegin(modelP)) {
        BakeModelDraw(modelP, mtx, scale);
    } else {
        objCall(modelP, hsf->root);
    }
#else
    objCall(modelP, hsf->root);
#endif
#ifdef TARGET_PC
    E2SkinModeSet(0);
#endif
#ifndef TARGET_PC
    GXSetNumTevStages(1);
#endif
    oneceF = TRUE;
}

#ifdef TARGET_PC
/* the walk jumps between objects of 300 bytes: fetch the next one (head and transforms) while this one is worked on */
#define E2_FETCH_CHILD(objPtr, i) \
    if((u32)(i) + 1 < (objPtr)->mesh.childNum) { \
        const u8 *next_ = (const u8 *)(objPtr)->mesh.child[(i) + 1]; \
        __builtin_prefetch(next_); \
        __builtin_prefetch(next_ + 32); \
        __builtin_prefetch(next_ + 64); \
    }
#else
#define E2_FETCH_CHILD(objPtr, i)
#endif

static void objCall(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
#ifdef TARGET_PC
    if(BakeSkips(objPtr)) {
        return;
    }
#endif
    modelObjNum++;
    switch (objPtr->type) {
        case HSF_OBJ_MESH:
            objMesh(modelP, objPtr);
            modelMeshNum++;
            break;
            
        case HSF_OBJ_JOINT:
            objJoint(modelP, objPtr);
            break;
            
        case HSF_OBJ_NULL2:
            if(objPtr->name[0] != 'e') {
                objNull(modelP, objPtr);
            }
            break;
            
        case HSF_OBJ_NULL1:
            objNull(modelP, objPtr);
            break;
            
        case HSF_OBJ_REPLICA:
            objReplica(modelP, objPtr);
            break;
            
        case HSF_OBJ_ROOT:
            objRoot(modelP, objPtr);
            break;
            
        case HSF_OBJ_NULL3:
            objNull(modelP, objPtr);
            break;
            
        case HSF_OBJ_MAP:
            objMap(modelP, objPtr);
            break;
    }
}

static void objMesh(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
    HU3DDRAWOBJ *drawObj;
    HSFCONSTDATA *constData;
    HSFTRANSFORM *transformP;
    HSFDATA *hsf;
    HU3DMODEL *hookMdlP;
    Mtx mtx E2_NOINIT;
    HuVecF pos;
    HuVecF *prevScale;
    HuVecF *scale;
    HSFFACE *faceData;
    HU3DMODELID hookIdxOld;
    s16 i;
    s16 applyF;
    s16 dispF;
    float z;
    HSFBUFFER *faceBuf;

    faceBuf = objPtr->mesh.face;
    faceData = faceBuf->data;
    drawObj = &DrawObjData[DrawObjIdx];
    hsf = modelP->hsf;
    if(attachMotionF == FALSE) {
        transformP = &objPtr->mesh.base;
    } else {
        transformP = &objPtr->mesh.curr;
    }
    constData = objPtr->constData;
    if(!(constData->attr & HU3D_CONST_LOCK)) {
        if(cancelTRXF == FALSE) {
            if(objPtr->mesh.cenvNum != 0 && hookIdx == HU3D_MODELID_NONE) {
                i = objPtr - hsf->object;
                PSMTXConcat(MTXBuf[0], hsf->matrix->data[i+hsf->matrix->base_idx], MTXBuf[MTXIdx]);
            } else {
#ifdef TARGET_PC
                E2ApplyTrsMtx(MTXBuf[MTXIdx], MTXBuf[MTXIdx-1], transformP);
#else
                PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
                mtxRotCat(mtx, transformP->rot.x, transformP->rot.y, transformP->rot.z);
                mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
                PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
#endif
            }
            scale = &scaleBuf[MTXIdx];
            prevScale = scale-1;
            scale->x = prevScale->x * transformP->scale.x;
            scale->y = prevScale->y * transformP->scale.y;
            scale->z = prevScale->z * transformP->scale.z;
            drawObj->scale = *scale;
            if(objPtr->flags & HSF_MATERIAL_BBOARD) {
                E2_ZERO(mtx)
                PSMTXInverse(MTXBuf[MTXIdx], mtx);
                mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
                PSMTXConcat(MTXBuf[MTXIdx], mtx, drawObj->matrix);
                mtxScaleCat(drawObj->matrix, scale->x, scale->y, scale->z);
            } else {
                PSMTXCopy(MTXBuf[MTXIdx], drawObj->matrix);
            }
            MTXIdx++;
            applyF = TRUE;
        } else {
            if(objPtr->flags & HSF_MATERIAL_BBOARD) {
                E2_ZERO(mtx)
                PSMTXInverse(MTXBuf[MTXIdx-1], mtx);
                mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
                PSMTXConcat(MTXBuf[MTXIdx-1], mtx, drawObj->matrix);
                mtxScaleCat(drawObj->matrix, scaleBuf[MTXIdx-1].x, scaleBuf[MTXIdx-1].y, scaleBuf[MTXIdx-1].z);
            } else {
                PSMTXCopy(MTXBuf[MTXIdx-1], drawObj->matrix);
            }
            drawObj->scale = scaleBuf[MTXIdx-1];
            cancelTRXF = FALSE;
            applyF = FALSE;
        }
        PSMTXCopy(drawObj->matrix, constData->matrix);
        if(constData->hookMdlId != HU3D_MODELID_NONE) {
            hookMdlP = &Hu3DData[constData->hookMdlId];
            if(!(hookMdlP->attr & HU3D_ATTR_DISPOFF)) {
                i = attachMotionF;
                if(hookMdlP->motId != HU3D_MOTID_NONE) {
                    attachMotionF = 1;
                } else {
                    attachMotionF = 0;
                }
                hookIdxOld = hookIdx;
                hookIdx = constData->hookMdlId;
#ifdef TARGET_PC
                E2BuildTrsMtx(mtx, &hookMdlP->pos, &hookMdlP->rot, &hookMdlP->scale);
#else
                PSMTXScale(mtx, hookMdlP->scale.x, hookMdlP->scale.y, hookMdlP->scale.z);
                mtxRotCat(mtx, hookMdlP->rot.x, hookMdlP->rot.y, hookMdlP->rot.z);
                mtxTransCat(mtx, hookMdlP->pos.x, hookMdlP->pos.y, hookMdlP->pos.z);
#endif
                PSMTXConcat(mtx, hookMdlP->mtx, mtx);
                PSMTXConcat(drawObj->matrix, mtx, MTXBuf[MTXIdx]);
                scale = &scaleBuf[MTXIdx];
                prevScale = scale-1;
                scale->x = prevScale->x*hookMdlP->scale.x;
                scale->y = prevScale->y*hookMdlP->scale.y;
                scale->z = prevScale->z*hookMdlP->scale.z;
                MTXIdx++;
                objCall(hookMdlP, hookMdlP->hsf->root);
                MTXIdx--;
                hookIdx = hookIdxOld;
                attachMotionF = i;
            }
        } else {
#ifdef TARGET_PC
            if(BakeHas(objPtr) || RigHas(objPtr, modelP)) {
                dispF = FALSE;
            } else
#endif
#ifdef TARGET_PC
            if((modelP->attr & HU3D_ATTR_NOCULL) && e2CullArmed && !shadowModelDrawF && constData->e2RunOk == 1 && e2RunMode > 0
                && !(constData->attr & (HU3D_CONST_NEAR|HU3D_CONST_ALTBLEND|HU3D_CONST_XLU|HU3D_CONST_REFLECTMODEL))
                && !(modelP->attr & HU3D_ATTR_ZCMP_OFF)) {
                dispF = TRUE; /* E2RunCull asks the same of its box, more closely */
            } else
#endif
            if(modelP->attr & HU3D_ATTR_NOCULL) {
                dispF = ObjCullCheck(modelP->hsf, objPtr, drawObj->matrix);
            } else {
#ifdef TARGET_PC
                dispF = E2CullTest(modelP, objPtr, drawObj->matrix);
#else
                dispF = TRUE;
#endif
            }
            if((constData->attr & HU3D_CONST_DISPOFF) || (objPtr->flags & HSF_MATERIAL_DISPOFF)) {
                dispF = FALSE;
            }
#ifdef TARGET_PC
            if(shadowModelDrawF != FALSE && dispF != FALSE && E2ShadowPartUseless(modelP, objPtr, drawObj->matrix)) {
                dispF = FALSE;
            }
#endif
            if(dispF != FALSE && (transformP->scale.x != 0.0f || transformP->scale.y != 0.0f || transformP->scale.z != 0.0f)) {
                drawObj->model = modelP;
                drawObj->object = objPtr;
                if(!(constData->attr & HU3D_CONST_REFLECTMODEL)
                    && (constData->attr & (HU3D_CONST_NEAR|HU3D_CONST_ALTBLEND|HU3D_CONST_XLU) && shadowModelDrawF == FALSE)) {
                    pos.x = drawObj->matrix[0][3];
                    pos.y = drawObj->matrix[1][3];
                    pos.z = drawObj->matrix[2][3];
                    z = VECMag(&pos);
                    if(constData->attr & HU3D_CONST_NEAR) {
                        drawObj->z = -(900000.0f - z);
                    } else {
                        drawObj->z = -(1000000.0f - z);
                    }
                    DrawObjIdx++;
                    if(DrawObjIdx > DRAW_OBJ_MAX) {
                        OSReport("Error: DrawObjIdx Over\n");
                        DrawObjIdx--;
                    }
                } else if(modelP->attr & HU3D_ATTR_ZCMP_OFF) {
                    drawObj->z = -1000000.0f;
                    DrawObjIdx++;
                    if(DrawObjIdx > DRAW_OBJ_MAX) {
                        OSReport("Error: DrawObjIdx Over\n");
                        DrawObjIdx--;
                    }
                } else {
#ifdef TARGET_PC
#else
                    materialBak = PTR_INVALID;
#endif
                    ObjDraw(drawObj);
                }
            }
        }
        for(i=0; i<objPtr->mesh.childNum; i++) {
            E2_FETCH_CHILD(objPtr, i)
            objCall(modelP, objPtr->mesh.child[i]);
        }
        if(applyF) {
            MTXIdx--;
        }
    }
}

#ifdef TARGET_PC
/* E2: off-screen test of one mesh. The frustum is the one of the pass being walked: Hu3DExec arms it (Hu3DCullBegin) around its own
 * Hu3DDraw calls, where the projection is known; anything else (reflect model, a module calling Hu3DDraw itself) draws everything.
 * Returns FALSE only when EVERY vertex of the object's position buffer is outside one and the same frustum plane, so no triangle of it can
 * reach the screen. It reads the vertices the GPU would read (after skinning, shape and cluster deformation and any change a module made),
 * so it needs no bounding box. A visible object leaves the loop after a few vertices; an off-screen one costs one pass over its vertices,
 * much less than drawing it.
 * MP5_DRAWLESS bit 2: also FALSE when every vertex lies within one pixel (of 960x544) of the first one: the object is at most two pixels
 * wide and high. */
static float e2OffTh, e2OffTw, e2OffNear, e2OffFar;
static float e2TinyK; /* E2_TINY_PX of the 960x544 picture as a slope (x / depth); 0: the test is off */
#define E2_TINY_PX 1.0f
static s32 e2CullEnv = -1;

void Hu3DCullBegin(float fov, float aspect, float nearZ, float farZ)
{
    if(e2CullEnv < 0) {
        const char *e = getenv("MP5_CULL3D");
        e2CullEnv = (e && *e == '0') ? 0 : 1;
    }
    e2CullArmed = FALSE;
    if(!e2CullEnv || !(fov > 0.0f && fov < 170.0f) || !(aspect > 0.0f) || !(farZ > nearZ)) {
        return;
    }
    {
        static float lastFov, lastTh;
        if(fov != lastFov) {
            lastFov = fov;
            lastTh = (float)(HuSin(fov * 0.5) / HuCos(fov * 0.5)) * 1.001f; /* a hair wider than the projection: float rounding */
        }
        e2OffTh = lastTh;
    }
    e2OffTw = e2OffTh * aspect;
    e2OffNear = nearZ * 0.999f;
    e2OffFar = farZ * 1.001f;
    e2TinyK = DRAWLESS(2) ? e2OffTh * (E2_TINY_PX / 272.0f) : 0.0f;
    e2CullArmed = TRUE;
}

void Hu3DCullEnd(void)
{
    e2CullArmed = FALSE;
}

/* the same frustum for the Hu3DDrawPost call that follows */
void Hu3DCullPost(float fov, float aspect, float nearZ, float farZ)
{
    Hu3DCullBegin(fov, aspect, nearZ, farZ);
    e2PostArmed = e2CullArmed;
    e2CullArmed = FALSE;
}

/* a box (centre, half sides; `mtx` takes it to the view) grown by `extra` all round, against the frustum of the last Hu3DCullBegin / Hu3DCullPost:
 * TRUE = wholly outside one plane */
BOOL Hu3DBoxOut(Mtx mtx, const HuVecF *pos, const HuVecF *half, float extra)
{
    const float x = mtx[0][0]*pos->x + mtx[0][1]*pos->y + mtx[0][2]*pos->z + mtx[0][3];
    const float y = mtx[1][0]*pos->x + mtx[1][1]*pos->y + mtx[1][2]*pos->z + mtx[1][3];
    const float d = -(mtx[2][0]*pos->x + mtx[2][1]*pos->y + mtx[2][2]*pos->z + mtx[2][3]);
    const float rx = fabsf(mtx[0][0])*half->x + fabsf(mtx[0][1])*half->y + fabsf(mtx[0][2])*half->z + extra;
    const float ry = fabsf(mtx[1][0])*half->x + fabsf(mtx[1][1])*half->y + fabsf(mtx[1][2])*half->z + extra;
    const float rz = fabsf(mtx[2][0])*half->x + fabsf(mtx[2][1])*half->y + fabsf(mtx[2][2])*half->z + extra;
    return fabsf(x) - e2OffTw*d > rx + e2OffTw*rz || fabsf(y) - e2OffTh*d > ry + e2OffTh*rz || d + rz < e2OffNear || d - rz > e2OffFar;
}

int Hu3DWorldBallOut(const HuVecF *pos, float radius)
{
    static const HuVecF zero = { 0.0f, 0.0f, 0.0f };
    HU3DCAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    BOOL outF;
    if(shadowModelDrawF) {
        return FALSE;
    }
    Hu3DCullBegin(cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
    outF = e2CullArmed && Hu3DBoxOut(Hu3DCameraMtx, pos, &zero, radius);
    e2CullArmed = FALSE;
    return outF;
}

/* E2: off-screen test of the single display lists of one mesh (MP5_FACECULL, default 1).  A board is a few large objects that are nearly
 * always partly visible, but more than half of their lists lie outside the picture.  Each list has a box round the vertices it uses, in the
 * object's space, made at the first draw and again when a write to the vertex buffer was reported (the front end's cached lists rest on
 * the same reports).  A list whose box lies wholly outside one frustum plane is left out; nothing it would have set is needed by the next
 * list, because the material state caches describe what was really sent.
 * Meshes that change every picture (skin, shape, cluster) and models with a material hook are not tested.
 * MP5_FACECULL=2 checks every list left out against its vertices, 3 also prints counts. */
#define E2RUN_MAX 1024
static u8 e2RunOut[E2RUN_MAX];
static s32 e2RunMode = -1;
static u32 e2RunStat[6]; /* objects, whole objects out, lists of the tested objects, lists out, box rebuilds, wrong */

static void E2BoxOf(float *box, const HuVecF *mn, const HuVecF *mx)
{
    box[0] = (mn->x + mx->x) * 0.5f;
    box[1] = (mn->y + mx->y) * 0.5f;
    box[2] = (mn->z + mx->z) * 0.5f;
    /* a little more than half: the centre is rounded */
    box[3] = (mx->x - mn->x) * 0.50001f + fabsf(box[0]) * 1e-6f;
    box[4] = (mx->y - mn->y) * 0.50001f + fabsf(box[1]) * 1e-6f;
    box[5] = (mx->z - mn->z) * 0.50001f + fabsf(box[2]) * 1e-6f;
}

static inline void E2BoxAdd(HuVecF *mn, HuVecF *mx, const HuVecF *v)
{
    if(v->x < mn->x) mn->x = v->x;
    if(v->y < mn->y) mn->y = v->y;
    if(v->z < mn->z) mn->z = v->z;
    if(v->x > mx->x) mx->x = v->x;
    if(v->y > mx->y) mx->y = v->y;
    if(v->z > mx->z) mx->z = v->z;
}

/* faces of a list's entry (HSFDRAWDATA): a joined one says so, a strip is one face */
static inline s32 E2RunFaces(const HSFFACE *face, const HSFDRAWDATA *draw)
{
    return ((draw->flags & DL_JOINED) || (face->type & 7) != HSF_FACE_TRISTRIP) ? draw->polyCnt : 1;
}

/* the vertices of one entry, whose first face is `face`: grows the box; returns the next entry's first face, NULL if something is odd */
static HSFFACE *E2RunVerts(HSFOBJECT *objPtr, HSFFACE *face, const HSFDRAWDATA *draw, HuVecF *mn, HuVecF *mx)
{
    const HuVecF *vtx = objPtr->mesh.vertex->data;
    const s32 vtxNum = objPtr->mesh.vertex->count;
    const s32 faces = E2RunFaces(face, draw);
    s32 i, j, n;

    if(faces <= 0) {
        return NULL;
    }
    for(i=0; i<faces; i++, face++) {
        const s32 type = face->type & 7;
        n = (type == HSF_FACE_TRI || type == HSF_FACE_TRISTRIP) ? 3 : type == HSF_FACE_QUAD ? 4 : 0;
        if(!n) {
            return NULL;
        }
        for(j=0; j<n; j++) {
            if((u32)(s32)face->index[j].vertex >= (u32)vtxNum) return NULL;
            E2BoxAdd(mn, mx, &vtx[face->index[j].vertex]);
        }
        if(type == HSF_FACE_TRISTRIP) {
            const HSFFACEINDEX *idx = face->strip.data;
            for(j=0; j<(s32)face->strip.count; j++, idx++) {
                if((u32)(s32)idx->vertex >= (u32)vtxNum) return NULL;
                E2BoxAdd(mn, mx, &vtx[idx->vertex]);
            }
        }
    }
    return face;
}

static BOOL E2RunBoxMake(HSFOBJECT *objPtr, HSFCONSTDATA *info)
{
    HSFFACE *face = objPtr->mesh.face->data;
    HuVecF mnAll = { 1e30f, 1e30f, 1e30f }, mxAll = { -1e30f, -1e30f, -1e30f };
    float *box = info->e2RunBox;
    s32 r;

    e2RunStat[4]++;
    for(r=0; r<info->e2RunNum; r++, box+=6) {
        HuVecF mn = { 1e30f, 1e30f, 1e30f }, mx = { -1e30f, -1e30f, -1e30f };
        face = E2RunVerts(objPtr, face, &info->drawData[r], &mn, &mx);
        if(!face || !(mn.x <= mx.x) || !(mn.y <= mx.y) || !(mn.z <= mx.z)) {
            return FALSE;
        }
        E2BoxOf(box, &mn, &mx);
        E2BoxAdd(&mnAll, &mxAll, &mn);
        E2BoxAdd(&mnAll, &mxAll, &mx);
    }
    E2BoxOf(box, &mnAll, &mxAll);
    return TRUE;
}

/* MP5_FACECULL >= 2: every vertex of the list must be outside one and the same plane of the exact frustum */
static void E2RunVerify(HU3DDRAWOBJ *drawObj, HSFCONSTDATA *info, const u8 *out)
{
    HSFOBJECT *objPtr = drawObj->object;
    HSFFACE *face = objPtr->mesh.face->data;
    MtxPtr m = drawObj->matrix;
    const HuVecF *vtx = objPtr->mesh.vertex->data;
    const float th = e2OffTh / 1.001f, tw = e2OffTw / 1.001f, nz = e2OffNear / 0.999f, fz = e2OffFar / 1.001f;
    s32 r;

    for(r=0; r<info->e2RunNum; r++) {
        const HSFDRAWDATA *draw = &info->drawData[r];
        s32 polys = E2RunFaces(face, draw), i, k;
        u32 all = 0x3F;
        for(i=0; i<polys; i++, face++) {
            s32 n = (face->type & 7) == HSF_FACE_QUAD ? 4 : 3;
            s32 total = n + ((face->type & 7) == HSF_FACE_TRISTRIP ? (s32)face->strip.count : 0);
            if(!out[r] && out != e2RunAll) {
                continue;
            }
            for(k=0; k<total; k++) {
                const HuVecF *v = &vtx[k < n ? face->index[k].vertex : face->strip.data[k-n].vertex];
                double x = (double)m[0][0]*v->x + (double)m[0][1]*v->y + (double)m[0][2]*v->z + m[0][3];
                double y = (double)m[1][0]*v->x + (double)m[1][1]*v->y + (double)m[1][2]*v->z + m[1][3];
                double d = -((double)m[2][0]*v->x + (double)m[2][1]*v->y + (double)m[2][2]*v->z + m[2][3]);
                all &= (x > tw*d) | ((x < -tw*d) << 1) | ((y > th*d) << 2) | ((y < -th*d) << 3) | ((d < nz) << 4) | ((d > fz) << 5);
            }
        }
        if((out == e2RunAll || out[r]) && !all) {
            if(e2RunStat[5]++ < 20) {
                fprintf(stderr, "[facecull] WRONG: %s list %d\n", objPtr->name, (int)r);
            }
        }
    }
}

/* NULL: draw every list.  e2RunAll: draw none.  Else one byte a list, nonzero = off screen. */
static const u8 *E2RunCull(HU3DDRAWOBJ *drawObj, BOOL armedF)
{
    HSFOBJECT *objPtr = drawObj->object;
    HU3DMODEL *modelP = drawObj->model;
    HSFCONSTDATA *info = objPtr->constData;
    HSFBUFFER *vtxBuf = objPtr->mesh.vertex;
    MtxPtr m = drawObj->matrix;
    BOXVIEW view E2_NOINIT;
    const u8 *res;
    u32 gen;
    s32 r, num;

    if(!armedF || shadowModelDrawF) {
        return NULL;
    }
    if(info->e2RunNum == 1 && !(modelP->attr & HU3D_ATTR_NOCULL)) {
        return NULL; /* E2CullTest has just looked at the same vertices */
    }
    if(e2RunMode < 0) {
        e2RunMode = PortCfgInt("MP5_FACECULL", 1);
    }
    if(!e2RunMode || !info->e2RunBox || !vtxBuf || !vtxBuf->data || modelP->matHook || modelP->hsf->cenvNum != 0
        || modelP->motIdShape != HU3D_MOTID_NONE || (modelP->attr & (HU3D_ATTR_CLUSTER_ON|HU3D_ATTR_HOOKFUNC|HU3D_ATTR_REFLECT_MODEL))) {
        return NULL;
    }
    gen = host_gx_write_generation(vtxBuf->data, vtxBuf->count * sizeof(HuVecF));
    if(info->e2RunGen != gen || info->e2RunVtx != vtxBuf->data) {
        info->e2RunGen = gen;
        info->e2RunVtx = vtxBuf->data;
        info->e2RunOk = 0;
        if(info->e2RunChurn < 200) {
            info->e2RunChurn += 20;
        }
    } else if(info->e2RunChurn) {
        info->e2RunChurn--;
    }
    if(info->e2RunOk == 2) {
        return NULL; /* no boxes for these faces */
    }
    if(!info->e2RunOk) {
        if(info->e2RunChurn > 100) {
            return NULL; /* rewritten again and again */
        }
        if(!E2RunBoxMake(objPtr, info)) {
            info->e2RunOk = 2;
            return NULL;
        }
        info->e2RunOk = 1;
    }
    num = info->e2RunNum;
    __builtin_prefetch(&info->e2RunBox[num * 6]);
    BoxViewMake(&view, (const float (*)[4])m, e2OffTw, e2OffTh, e2OffNear, e2OffFar);
    e2RunStat[0]++;
    e2RunStat[2] += num;
    r = BoxInView(&view, &info->e2RunBox[num * 6]); /* the whole object */
    if(r == 2) {
        e2RunStat[1]++;
        e2RunStat[3] += num;
        res = e2RunAll;
    } else if(r == 0 || num == 1) {
        return NULL;
    } else {
        BoxesOutOfView(&view, info->e2RunBox, num, e2RunOut);
        res = e2RunOut;
        if(e2RunMode >= 2) {
            for(r=0; r<num; r++) {
                e2RunStat[3] += e2RunOut[r] != 0;
            }
        }
    }
    if(e2RunMode >= 2) {
        E2RunVerify(drawObj, info, res);
    }
    return res;
}

static void E2RunReport(void)
{
    static u32 frame, last;
    if(e2RunMode >= 3 && frame != GlobalCounter) {
        frame = GlobalCounter;
        if(frame - last >= 300) {
            fprintf(stderr, "[facecull] frame %u, %u steps: objects tested %u, whole out %u; lists %u, out %u; boxes made %u; wrong %u\n", frame, frame - last,
                e2RunStat[0], e2RunStat[1], e2RunStat[2], e2RunStat[3], e2RunStat[4], e2RunStat[5]);
            e2RunStat[0] = e2RunStat[1] = e2RunStat[2] = e2RunStat[3] = e2RunStat[4] = 0;
            last = frame;
        }
    }
}

static BOOL E2CullTest(HU3DMODEL *modelP, HSFOBJECT *objPtr, Mtx mtx)
{
    HSFBUFFER *vtxBuf;
    const HuVecF *v;
    float x, y, d, w, h;
    float x0, y0, d0, k; /* the first vertex; no object is "small" once a vertex is more than E2_TINY_PX away from it */
    u32 out, all;
    s32 n;
    BOOL big;

    if(!E2_OPT(E2_CULL) || !e2CullArmed) {
        return TRUE;
    }
    /* a material hook may draw something else than these vertices with this matrix, or keep state of its own */
    if(modelP->matHook || (modelP->attr & (HU3D_ATTR_HOOKFUNC|HU3D_ATTR_HOOK)) || (objPtr->flags & HSF_MATERIAL_DISPOFF)) {
        return TRUE;
    }
    vtxBuf = objPtr->mesh.vertex;
    if(!vtxBuf || !vtxBuf->data || vtxBuf->count <= 0) {
        return TRUE;
    }
    {
        const HSFSKIN *skin = Hu3DGpuSkinDraw(objPtr);
        if(skin) { /* its vertices are the GPU's: balls round each bone's */
            Hu3DE2Stats[7]++;
            if(Hu3DGpuSkinInside(skin, mtx, e2OffTw, e2OffTh, e2OffNear, e2OffFar)) {
                return TRUE;
            }
            Hu3DE2Stats[4]++;
            return FALSE;
        }
    }
    /* still on the skinning helper: draw it rather than wait (Hu3DSkinPending does not depend on the worker's progress) */
    if(objPtr->mesh.cenvNum != 0 && !Hu3DGpuSkinSkips(objPtr) && Hu3DSkinPending(modelP->hsf)) {
        return TRUE;
    }
    Hu3DE2Stats[7]++;
    v = vtxBuf->data;
    all = 0x3F;
    big = (e2TinyK == 0.0f || shadowModelDrawF != FALSE);
    x0 = y0 = d0 = k = 0.0f;
    for(n=vtxBuf->count; n>0; n--, v++) {
        x = mtx[0][0]*v->x + mtx[0][1]*v->y + mtx[0][2]*v->z + mtx[0][3];
        y = mtx[1][0]*v->x + mtx[1][1]*v->y + mtx[1][2]*v->z + mtx[1][3];
        d = -(mtx[2][0]*v->x + mtx[2][1]*v->y + mtx[2][2]*v->z + mtx[2][3]);
        w = e2OffTw * d;
        h = e2OffTh * d;
        out = (x > w) | ((x < -w) << 1) | ((y > h) << 2) | ((y < -h) << 3) | ((d < e2OffNear) << 4) | ((d > e2OffFar) << 5);
        all &= out;
        if(!big) {
            if(d < e2OffNear) {
                big = TRUE;
            } else if(d0 == 0.0f) {
                x0 = x;
                y0 = y;
                d0 = d;
            } else {
                float dx = x * d0 - x0 * d;
                float dy = y * d0 - y0 * d;
                k = e2TinyK * d * d0;
                if(dx > k || dx < -k || dy > k || dy < -k) {
                    big = TRUE;
                }
            }
        }
        if(!all && big) {
            return TRUE;
        }
    }
    Hu3DE2Stats[4]++;
    return FALSE;
}
#endif

#ifdef TARGET_PC
/* Shadow pass: parts that cannot be seen in the picture (MP5_SHADOW_TRIM).
 * bit 2: a part smaller than a texel or so of the map (eyes, buttons: they lie inside the body's shadow anyway);
 * bit 4: a part whose shadow, from the part along the light to twice the distance of the lit place, is outside one side of the view. */
static Mtx e2ShadowToView;
static float e2ShadowTexel, e2ShadowEndZ, e2ShadowViewTw, e2ShadowViewTh;
static BOOL e2ShadowViewOk;

void Hu3DShadowTrimBegin(void)
{
    HU3DCAMERA *cameraP = &Hu3DCamera[0], *view = NULL;
    Mtx inv, look;
    Vec d;
    s16 i, n;
    float t = (float)(HuSin(Hu3DShadow->fov*0.5)/HuCos(Hu3DShadow->fov*0.5));

    e2ShadowTexel = (PortShadowTrim() & 2) && t > 0.0f && Hu3DShadow->size ? 2.0f*t/Hu3DShadow->size : 0.0f; /* times the distance */
    e2ShadowViewOk = FALSE;
    if(!(PortShadowTrim() & 4)) {
        return;
    }
    for(i=n=0; i<HU3D_CAM_MAX; i++, cameraP++) {
        if(cameraP->fov != -1 && (Hu3DShadowCamBit == HU3D_CAM0 || i == Hu3DCameraNo)) {
            view = cameraP;
            n++;
        }
    }
    if(n != 1 || !(view->fov > 0.0f && view->fov < 150.0f) || !PSMTXInverse(Hu3DCameraMtx, inv)) {
        return;
    }
    MTXLookAt(look, &view->pos, &view->up, &view->target);
    PSMTXConcat(look, inv, e2ShadowToView);
    /* wider than the picture: 16:9, and the camera may still move in this step */
    e2ShadowViewTh = (float)(HuSin(view->fov*0.5)/HuCos(view->fov*0.5))*1.15f;
    e2ShadowViewTw = e2ShadowViewTh*view->aspect*1.35f;
    HuSubVecF(&d, &Hu3DShadow->camTarget, &Hu3DShadow->camPos);
    e2ShadowEndZ = 2.0f*VECMag(&d);
    e2ShadowViewOk = TRUE;
}

static BOOL E2ShadowPartUseless(HU3DMODEL *modelP, HSFOBJECT *objPtr, Mtx mtx)
{
    HuVecF *min = &objPtr->mesh.mesh.min, *max = &objPtr->mesh.mesh.max;
    HSFBUFFER *vtxBuf = objPtr->mesh.vertex;
    float cx, cy, cz, px, py, pz, r, s, k;
    u32 out;
    s32 i;

    if((e2ShadowTexel == 0.0f && !e2ShadowViewOk) || modelP->matHook || (modelP->attr & (HU3D_ATTR_HOOKFUNC|HU3D_ATTR_HOOK))) {
        return FALSE;
    }
    cx = (max->x-min->x)*0.5f;
    cy = (max->y-min->y)*0.5f;
    cz = (max->z-min->z)*0.5f;
    r = cx*cx+cy*cy+cz*cz;
    s = mtx[0][0]*mtx[0][0]+mtx[1][0]*mtx[1][0]+mtx[2][0]*mtx[2][0];
    k = mtx[0][1]*mtx[0][1]+mtx[1][1]*mtx[1][1]+mtx[2][1]*mtx[2][1];
    if(k > s) s = k;
    k = mtx[0][2]*mtx[0][2]+mtx[1][2]*mtx[1][2]+mtx[2][2]*mtx[2][2];
    if(k > s) s = k;
    r = sqrtf(r*s);
    if(!(r > 0.0f)) {
        return FALSE;
    }
    if(objPtr->mesh.cenvNum != 0) {
        /* bent by its bones: around any vertex of it, twice the size */
        if(!vtxBuf || !vtxBuf->data || vtxBuf->count <= 0) {
            return FALSE;
        }
        const HSFSKIN *skin = Hu3DGpuSkinDraw(objPtr);
        if(skin) {
            const float *b = skin->ball[0];
            const float (*p)[4] = (const float (*)[4])skin->pal[0];
            cx = p[0][0]*b[0]+p[0][1]*b[1]+p[0][2]*b[2]+p[0][3];
            cy = p[1][0]*b[0]+p[1][1]*b[1]+p[1][2]*b[2]+p[1][3];
            cz = p[2][0]*b[0]+p[2][1]*b[1]+p[2][2]*b[2]+p[2][3];
        } else {
        cx = ((HuVecF *)vtxBuf->data)->x;
        cy = ((HuVecF *)vtxBuf->data)->y;
        cz = ((HuVecF *)vtxBuf->data)->z;
        }
    } else {
        cx += min->x;
        cy += min->y;
        cz += min->z;
    }
    pz = mtx[2][0]*cx + mtx[2][1]*cy + mtx[2][2]*cz + mtx[2][3];
    if(!(-pz > 1.0f)) {
        return FALSE;
    }
    if(r < 0.8f*e2ShadowTexel*-pz) {
        Hu3DE2Stats[4]++;
        return TRUE;
    }
    if(!e2ShadowViewOk) {
        return FALSE;
    }
    if(objPtr->mesh.cenvNum != 0) {
        r *= 2.4f;
    }
    px = mtx[0][0]*cx + mtx[0][1]*cy + mtx[0][2]*cz + mtx[0][3];
    py = mtx[1][0]*cx + mtx[1][1]*cy + mtx[1][2]*cz + mtx[1][3];
    out = 0x1F;
    for(i=0; i<2; i++) {
        Mtx *m = &e2ShadowToView;
        float x = (*m)[0][0]*px + (*m)[0][1]*py + (*m)[0][2]*pz + (*m)[0][3];
        float y = (*m)[1][0]*px + (*m)[1][1]*py + (*m)[1][2]*pz + (*m)[1][3];
        float d = -((*m)[2][0]*px + (*m)[2][1]*py + (*m)[2][2]*pz + (*m)[2][3]);
        float w = e2ShadowViewTw*d, wr = r*(1.0f+e2ShadowViewTw);  /* (1+t >= sqrt(1+t*t)) */
        float h = e2ShadowViewTh*d, hr = r*(1.0f+e2ShadowViewTh);
        out &= (x-w > wr) | ((-x-w > wr) << 1) | ((y-h > hr) << 2) | ((-y-h > hr) << 3) | ((d < -r) << 4);
        if(!out) {
            return FALSE;
        }
        k = e2ShadowEndZ/-pz;
        if(k <= 1.0f) {
            break;
        }
        px *= k; py *= k; pz *= k; r *= k;
    }
    Hu3DE2Stats[4]++;
    return TRUE;
}
#endif

BOOL ObjCullCheck(HSFDATA *hsf, HSFOBJECT *objPtr, Mtx mtx)
{
    HuVecF *min;
    HU3DCAMERA *cameraP;
    HuVecF *max;
    float centerX;
    float centerY;
    float centerZ;
    float cameraW;
    float cameraH;
    float scale;
    float scaleX;
    float scaleY;
    float scaleZ;
    float radius;
    float x;
    float y;
    float z;
    float fovTan;
    float fov;
    float near;
    float far;
    float aspect;
#ifdef TARGET_PC
    HSFCONSTDATA *constData;
    HuVecF center;
    float baseRadius;
#else
    Mtx cullMtx;
#endif
    
    if(shadowModelDrawF == FALSE) {
        cameraP = &Hu3DCamera[Hu3DCameraNo];
        fov = cameraP->fov;
        far = cameraP->far;
        near = cameraP->near;
        aspect = cameraP->aspect;
    } else {
        fov = Hu3DShadow->fov;
        far = Hu3DShadow->far;
        near = Hu3DShadow->near;
        aspect = 1.0f;
    }
    min = &objPtr->mesh.mesh.min;
    max = &objPtr->mesh.mesh.max;
    scaleX = scaleBuf[MTXIdx-1].x;
    scaleY = scaleBuf[MTXIdx-1].y;
    scaleZ = scaleBuf[MTXIdx-1].z;
    if(scaleX > scaleY) {
        if(scaleX > scaleZ) {
            scale = scaleX;
        } else if(scaleY > scaleZ) {
            scale = scaleY;
        } else {
            scale = scaleZ;
        }
    } else if(scaleY > scaleZ) {
        scale = scaleY;
    } else if(scaleX > scaleZ) {
        scale = scaleX;
    } else {
        scale = scaleZ;
    }
#ifdef TARGET_PC
    constData = objPtr->constData;
    if(constData && constData->e2BoundsOk) {
        center = constData->e2Center;
        baseRadius = constData->e2Radius;
    } else {
        centerX = (max->x-min->x)*0.5f;
        centerY = (max->y-min->y)*0.5f;
        centerZ = (max->z-min->z)*0.5f;
        center.x = centerX+min->x;
        center.y = centerY+min->y;
        center.z = centerZ+min->z;
        baseRadius = HuMagPoint3D(centerX, centerY, centerZ);
        if(constData) {
            constData->e2Center = center;
            constData->e2Radius = baseRadius;
            constData->e2BoundsOk = 1;
        }
    }
    radius = scale * baseRadius;
    x = mtx[0][0]*center.x + mtx[0][1]*center.y + mtx[0][2]*center.z + mtx[0][3];
    y = mtx[1][0]*center.x + mtx[1][1]*center.y + mtx[1][2]*center.z + mtx[1][3];
    z = -(mtx[2][0]*center.x + mtx[2][1]*center.y + mtx[2][2]*center.z + mtx[2][3]);
    if((z+radius) < near || (z-radius) > far) {
        return FALSE;
    }
    if(!e2CullTrigOk || fov != e2CullFov || aspect != e2CullAspect) {
        e2CullFov = fov;
        e2CullAspect = aspect;
        e2CullTh = (float)(HuSin(fov*0.5)/HuCos(fov*0.5));
        e2CullTw = e2CullTh * aspect;
        e2CullTrigOk = TRUE;
    }
    (void)fovTan;
    cameraH = e2CullTh * z;
    cameraW = e2CullTw * z;
    cameraW = radius + (cameraW < 0.0f ? -cameraW : cameraW);
    cameraH = radius + (cameraH < 0.0f ? -cameraH : cameraH);
    if((x < 0.0f ? -x : x) < cameraW && (y < 0.0f ? -y : y) < cameraH) {
        return TRUE;
    }
    return FALSE;
#else
    centerX = (max->x-min->x)*0.5;
    centerY = (max->y-min->y)*0.5;
    centerZ = (max->z-min->z)*0.5;
    MTXTrans(cullMtx, centerX+min->x, centerY+min->y, centerZ+min->z);
    MTXConcat(mtx, cullMtx, cullMtx);
    radius = scale*HuMagPoint3D(centerX, centerY, centerZ);
    x = cullMtx[0][3];
    y = cullMtx[1][3];
    z = -cullMtx[2][3];
    if((z+radius) < near || (z-radius) > far) {
        return FALSE;
    }
    fovTan = HuSin(fov*0.5)/HuCos(fov*0.5);
    cameraH = fovTan*z;
    cameraW = cameraH*aspect;
    cameraW = radius+HuAbs(cameraW);
    cameraH = radius+HuAbs(cameraH);
    if(HuAbs(x) < cameraW && HuAbs(y) < cameraH) {
        return TRUE;
    }
    return FALSE;
#endif
}

#ifdef TARGET_PC
/* The per-object part of FaceDraw's material block: vertex descriptors and arrays (the rest is kept by E2_MATKEEP).
 * Persists descriptor/format/ZCompLoc across objects via e2VtxDescBak and array pointers/stride via e2ArrPtr/e2ArrNrmStride. */
/* are the normals of the object being drawn (Hu3DObjInfoP) three floats?  Else three s8. */
static inline BOOL E2NrmF32(const HU3DMODEL *modelP)
{
    return modelP->hsf->cenvNum != 0 || Hu3DObjInfoP->bakeF;
}

static void E2VtxSet(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP, BOOL shadowF)
{
    HSFOBJECT *objPtr = drawObj->object;
    HU3DMODEL *modelP = drawObj->model;
    s16 vtxMode;
    s16 desc;
    const void *ptr;
    u8 nrmStride;
    const BOOL f32NrmF = E2NrmF32(modelP);
    const HSFSKIN *skin = Hu3DObjInfoP->skin;
    const BOOL skinF = skin && skin->kind == HSFSKIN_PALETTE; /* its lists have TEX7 whoever skins it */
    const BOOL bindF = skin && skin->kind >= HSFSKIN_RIGID && !skin->cpu;

    if(matP->attrNum == 0) {
        vtxMode = shadowF && !skinF ? ((objPtr->mesh.color) ? 4 : 0) : ((matP->vtxMode == 5) ? 4 : 0);
    } else {
        vtxMode = (matP->vtxMode == 5) ? 5 : 1;
        if(DrawData[drawCnt].flags & 2) {
            vtxMode |= 0x2;
        }
    }
    desc = vtxMode | (f32NrmF ? 8 : 0) | (shadowF ? 16 : 0) | (skinF ? 32 : 0);
    if(desc != e2VtxDescBak) {
        e2VtxDescBak = desc;
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        if(vtxMode & 2) {
            GXSetVtxDesc(GX_VA_NBT, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NBT, GX_NRM_NBT, GX_S16, 8);
        } else {
            GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
            if(!f32NrmF) {
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 0);
            } else {
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
            }
        }
        if(vtxMode & 1) {
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        }
        if(vtxMode & 4) {
            GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        }
        if(skinF) {
            GXSetVtxDesc(GX_VA_TEX7, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX7, GX_TEX_ST, GX_F32, 0);
        }
        if(!shadowF) {
            GXSetZCompLoc((vtxMode & 1) ? GX_FALSE : GX_TRUE);
        }
    }
    ptr = bindF ? (const void *)skin->vtx : objPtr->mesh.vertex->data;
    if(ptr != e2ArrPtr[0]) {
        e2ArrPtr[0] = ptr;
        GXSetArray(GX_VA_POS, ptr, sizeof(HuVecF));
    }
    if(!(vtxMode & 2)) {
        ptr = bindF ? (const void *)skin->nrm : objPtr->mesh.normal->data;
        nrmStride = !f32NrmF ? (u8)(3 * sizeof(s8)) : (u8)sizeof(HuVecF);
        if(ptr != e2ArrPtr[1] || nrmStride != e2ArrNrmStride) {
            e2ArrPtr[1] = ptr;
            e2ArrNrmStride = nrmStride;
            GXSetArray(GX_VA_NRM, ptr, nrmStride);
        }
    }
    if(vtxMode & 1) {
        ptr = objPtr->mesh.st->data;
        if(ptr != e2ArrPtr[2]) {
            e2ArrPtr[2] = ptr;
            GXSetArray(GX_VA_TEX0, ptr, sizeof(HuVec2f));
        }
    }
    if(vtxMode & 4) {
        ptr = objPtr->mesh.color->data;
        if(ptr != e2ArrPtr[3]) {
            e2ArrPtr[3] = ptr;
            GXSetArray(GX_VA_CLR0, ptr, sizeof(GXColor));
        }
    }
    if(skinF && skin->bind != e2ArrPtr[4]) {
        e2ArrPtr[4] = skin->bind;
        GXSetArray(GX_VA_TEX7, skin->bind, 2*sizeof(float));
    }
}

static void E2VtxSetup(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP)
{
    E2VtxSet(drawObj, matP, FALSE);
}

static void E2VtxSetupShadow(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP)
{
    E2VtxSet(drawObj, matP, TRUE);
}

static HSFFACE *hdStateOnly;
static u32 hdCalls; /* lists called by FaceDraw and FaceDrawShadow */
static u16 hdLastDraw;
static void *hdLastDl;
static HSFDRAWDATA *hdLastData;
static struct HdObj_s *hdAfter;
static BOOL HdDraw(HU3DDRAWOBJ *d, HSFBUFFER *faceBuf, const u8 *runOut);
static void HdAfterList(HU3DDRAWOBJ *d, s32 draw);
static void HdAfterObj(void);
static void HdSettle(void);
static BOOL e2Kept;          /* ObjDraw kept materialBak: the first face of this object skips the material block */
static BOOL e2VerifyPending;
static BOOL e2EndClean;
static u32 e2VerifyHash;
#endif

#ifdef TARGET_PC
#define HD_LIST(call) if(!hdStateOnly) { hdCalls++; call }

/* alpha 0 (faded out, or hidden by setting invAlpha to 1): the last stage multiplies by it and the alpha test wants 1 or more, so no
 * pixel passes.  A material hook or a projected texture may add stages of its own: those are drawn. */
static inline BOOL E2MatHidden(const HU3DMODEL *modelP, const HSFMATERIAL *matP, u32 flags)
{
    return matP->invAlpha > 0.9961f && matP->invAlpha <= 1.0f && modelP->projBit == 0 && !((flags & HSF_MATERIAL_MATHOOK) && modelP->matHook)
        && DRAWLESS(32);
}
#else
#define HD_LIST(call) call
#endif
static void FaceDraw(HU3DDRAWOBJ *drawObj, HSFFACE *face)
{
    s16 i;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    HSFOBJECT *objPtr;
    s16 j;
    HSFBITMAP *bitMapPtr;
    HSFATTRIBUTE *attrP;
    HU3DATTRANIM *animWorkP;
#ifndef TARGET_PC
    s16 vtxMode;
#endif
    s16 texNo;
    u32 flags;
    HSFCONSTDATA *constDataP;
    s16 tevStageNo;
    s16 hiliteAnimNo;
    s16 reflectAnimNo;
    GXColor color;
    void *list;
    HU3DTEXANIM *texAnimP;
    HU3DMATHOOK matHook;

    objPtr = drawObj->object;
    modelP = drawObj->model;
    constDataP = objPtr->constData;
    
    kColorIdx = 0;
#ifdef TARGET_PC
    kColor.r = kColor.g = kColor.b = 0; /* parts no stage reads: the same for every draw of a material */
#endif
    matP = &objPtr->mesh.material[face->mat & 0xFFF];
    flags = objPtr->flags | matP->flags;
#ifdef TARGET_PC
    if(E2MatHidden(modelP, matP, flags)) {
        materialBak = PTR_INVALID; /* the next list sets everything */
        e2Kept = FALSE;
        drawCnt++;
        return;
    }
    {
        s32 blendNow;
        u32 hBlend = 0;
        BOOL redundant;

        if(flags & (HSF_MATERIAL_ADDCOL|HSF_MATERIAL_INVCOL)) {
            blendNow = (flags & HSF_MATERIAL_ADDCOL) ? 1 : 2;
        } else {
            blendNow = 0;
        }
        redundant = (E2_OPT(E2_BLEND) && blendNow == blendBak);
        if(redundant && E2_OPT(E2_VERIFY)) {
            hBlend = E2GxHash();
            memcpy(e2GxSnap, gx, sizeof e2GxSnap);
        }
        if(!redundant || E2_OPT(E2_VERIFY)) {
            if(blendNow == 1) {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
            } else if(blendNow == 2) {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
            } else {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
            }
            if(redundant && E2GxHash() != hBlend) {
                Hu3DE2Stats[5]++;
                E2ReportDiff();
            }
        } else {
            Hu3DE2Stats[0]++;
        }
        blendBak = blendNow;
    }
    if(e2Kept && matP == materialBak) {
        e2Kept = FALSE;
        E2VtxSetup(drawObj, matP);
        if(E2_OPT(E2_VERIFY)) {
            e2VerifyHash = E2GxHash();
            e2VerifyPending = TRUE;
            materialBak = PTR_INVALID;
        } else {
            Hu3DE2Stats[1]++;
            list = (u8 *) DLBufStartP + DrawData[drawCnt].dlOfs;
            HD_LIST(GXCallDisplayList(list, DrawData[drawCnt].dlSize);)
            drawCnt++;
            return;
        }
    }
    e2Kept = FALSE;
#else
    if(flags & (HSF_MATERIAL_ADDCOL|HSF_MATERIAL_INVCOL)) {
        if(flags & HSF_MATERIAL_ADDCOL) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
        }
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
#endif
    if(matP != materialBak) {
        totalMatCnt++;
        materialBak = matP;
        color.r = matP->litColor[0]*(modelP->ambR * Hu3DAmbColR);
        color.g = matP->litColor[1]*(modelP->ambG * Hu3DAmbColG);
        color.b = matP->litColor[2]*(modelP->ambB * Hu3DAmbColB);
        color.a  = 255;
        GXSetChanAmbColor(GX_COLOR0A0, color);
        color.r = matP->color[0];
        color.g = matP->color[1];
        color.b = matP->color[2];
        color.a  = 255;
        GXSetChanMatColor(GX_COLOR0A0, color);
        if(modelP->attr & HU3D_ATTR_ZCMP_OFF) {
            i = FALSE;
        } else {
            i = TRUE;
        }
        if((modelP->attr & HU3D_ATTR_REFLECT_MODEL)
            || (flags & HSF_MATERIAL_REFLECTMODEL)
            || ((matP->invAlpha != 0.0f || (matP->pass & 0xF) || (constDataP->attr & HU3D_CONST_ALTBLEND))
            && !((modelP->attr & HU3D_ATTR_ZWRITE_OFF) | (flags & (HSF_MATERIAL_DISABLE_ZWRITE|HSF_MATERIAL_NEAR))))) {
            GXSetZMode(i, GX_LEQUAL, GX_FALSE);
        } else {
            GXSetZMode(i, GX_LEQUAL, GX_TRUE);
        }
        if(modelP->attr & HU3D_ATTR_COLOR_NOUPDATE) {
            GXSetColorUpdate(GX_FALSE);
        } else {
            GXSetColorUpdate(GX_TRUE);
        }
        if(flags & (HSF_MATERIAL_DISABLE_ZWRITE|HSF_MATERIAL_NEAR)) {
            GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_GEQUAL, 128);
        } else {
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        }
        if(flags & HSF_MATERIAL_NOCULL) {
            GXSetCullMode(GX_CULL_NONE);
        } else if(modelP->attr & HU3D_ATTR_CULL_FRONT) {
            GXSetCullMode(GX_CULL_FRONT);
        } else {
            GXSetCullMode(GX_CULL_BACK);
        }
        if(TL32F) {
            for(i=GX_TEVSTAGE0; i<GX_MAX_TEVSTAGE; i++) {
                GXSetTevSwapMode(i, GX_TEV_SWAP0, GX_TEV_SWAP0);
            }
            TL32F = FALSE;
        }
        if(matHookCallF) {
            GXSetNumIndStages(0);
            for(tevStageNo=0; tevStageNo<GX_MAX_TEXCOORD; tevStageNo++) {
                GXSetTevDirect(tevStageNo);
                GXSetTexCoordScaleManually(tevStageNo, 0, 0, 0);
            }
            for(; tevStageNo<GX_MAX_TEVSTAGE; tevStageNo++) {
                GXSetTevDirect(tevStageNo);
            }
        }
#ifdef TARGET_PC
        {
            const u32 *tevKsel = ((const u32 *)gx) + (0x1B0 / 4);
            for(i=GX_TEVSTAGE0; i<8; i++) {
                if(((tevKsel[i >> 1] >> ((i & 1) ? 19 : 9)) & 0x1F) != GX_TEV_KASEL_1) {
                    GXSetTevKAlphaSel(i, GX_TEV_KASEL_1);
                }
            }
        }
#else
        for(i=GX_TEVSTAGE0; i<8; i++) {
            GXSetTevKAlphaSel(i, GX_TEV_KASEL_1);
        }
#endif
        if(matP->attrNum == 0) {
#ifdef TARGET_PC
            E2VtxSetup(drawObj, matP);
#else
            vtxMode = (matP->vtxMode == 5) ? 4 : 0;
            if(vtxMode != vtxModeBak) {
                vtxModeBak = vtxMode;
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetArray(GX_VA_POS, objPtr->mesh.vertex->data, sizeof(HuVecF));
                GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
                if(modelP->hsf->cenvNum == 0) {
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 0);
                    GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, 3*sizeof(s8));
                } else {
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
                    GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, sizeof(HuVecF));
                }
                if(vtxMode & 4) {
                    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                    GXSetArray(GX_VA_CLR0, objPtr->mesh.color->data, sizeof(GXColor));
                }
                GXSetZCompLoc(GX_TRUE);
            }
#endif
            if(matP->refAlpha != 0.0f) {
                reflectionMapNo = 0;
                BmpPtrBak[0] = PTR_INVALID;
                if(modelP->reflectType != HU3D_REFLECT_TYPE_NONE) {
                    reflectAnimNo = modelP->reflectType;
                } else {
                    reflectAnimNo = reflectMapNo;
                }
                HuSprTexLoad(reflectAnim[reflectAnimNo], 0, reflectionMapNo, GX_REPEAT, GX_REPEAT, GX_LINEAR);
            }
            if(Hu3DShadowF && shadowNum && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
                shadowMapNo = 1;
                SetShadowTex();
                BmpPtrBak[1] = PTR_INVALID;
            }
            if(modelP->attr & HU3D_ATTR_TOON_MAP) {
                toonMapNo = 2;
                HuSprTexLoad(toonAnim, 0, toonMapNo, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                BmpPtrBak[2] = PTR_INVALID;
            }
            if(modelP->projBit) {
                projectionMapNo = 3;
                hiliteMapNo = projectionMapNo+1;
                for(i=0, j=1; i<HU3D_PROJ_MAX; i++, j <<= 1) {
                    if(j & modelP->projBit) {
                        HuSprTexLoad(Hu3DProjection[i].anim, 0, projectionMapNo+i, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                        BmpPtrBak[projectionMapNo+i] = PTR_INVALID;
                        hiliteMapNo++;
                    }
                }
            } else {
                hiliteMapNo = 3;
            }
            if((modelP->attr & HU3D_ATTR_HILITE) || (flags & HSF_MATERIAL_HILITE)) {
                if(!constDataP->hiliteMap) {
                    if(matP->flags) {
                        hiliteAnimNo = (matP->pass >> 4) & 0xF;
                    } else {
                        hiliteAnimNo = (objPtr->mesh.matPass >> 4) & 0xF;
                    }
                    HuSprTexLoad(hiliteAnim[hiliteAnimNo], 0, hiliteMapNo, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                } else {
                    HuSprTexLoad(constDataP->hiliteMap, 0, hiliteMapNo, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                }
                BmpPtrBak[hiliteMapNo] = PTR_INVALID;
            }
            if((flags & HSF_MATERIAL_MATHOOK) && modelP->matHook) {
                matHook = modelP->matHook;
#ifdef TARGET_PC
                Hu3DSettle(HU3D_SETTLE_MATHOOK);
                Hu3DSkinJoin(); /* game code may read any vertex buffer */
                {
                    const BOOL armedF = e2CullArmed;
                    u32 mode = e2SkinMode;
                    e2CullArmed = FALSE; /* whatever it draws is its own affair */
                    E2SkinModeSet(0);
                    e2TevKey = 0;
                    matHook(drawObj, matP);
                    e2TevKey = 0;
                    E2SkinModeSet(mode);
                    e2CullArmed = armedF;
                }
#else
                matHook(drawObj, matP);
#endif
                matHookCallF = TRUE;
                for(j=0; j<8; j++) {
                    BmpPtrBak[j] = PTR_INVALID;
                }
            } else {
                Hu3DTevStageNoTexSet(drawObj, matP);
            }
        } else {
#ifdef TARGET_PC
            E2VtxSetup(drawObj, matP);
#else
            vtxMode = (matP->vtxMode == 5) ? 5 : 1;
            if(DrawData[drawCnt].flags & 2) {
                vtxMode |= 0x2;
            }
            if(vtxMode != vtxModeBak) {
                vtxModeBak = vtxMode;
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetArray(GX_VA_POS, objPtr->mesh.vertex->data, sizeof(HuVecF));
                if(vtxMode & 2) {
                    GXSetVtxDesc(GX_VA_NBT, GX_DIRECT);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NBT, GX_NRM_NBT, GX_S16, 8);
                } else {
                    GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
                    if(modelP->hsf->cenvNum == 0) {
                        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 0);
                        GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, sizeof(s8)*3);
                    } else {
                        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
                        GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, sizeof(HuVecF));
                    }
                }
                GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
                GXSetArray(GX_VA_TEX0, objPtr->mesh.st->data, sizeof(HuVec2f));
                if(vtxMode & 4) {
                    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                    GXSetArray(GX_VA_CLR0, objPtr->mesh.color->data, sizeof(GXColor));
                }
                GXSetZCompLoc(GX_FALSE);
            }
#endif
            texNo = matP->attrNum;
            for(i=0; i<matP->attrNum; i++) {
                attrP = &objPtr->mesh.attribute[matP->attr[i]];
                bitMapPtr = attrP->bitmap;
                if(attrP->animWorkP) {
                    texCol[i].a = 0;
                    animWorkP = attrP->animWorkP;
#ifdef TARGET_PC /* animId was never set without ANIM2D */
                    texAnimP = (animWorkP->attr & HU3D_ATTRANIM_ATTR_ANIM2D) ? &Hu3DTexAnimData[animWorkP->animId] : NULL;
#else
                    texAnimP = &Hu3DTexAnimData[animWorkP->animId];
#endif
                    if((animWorkP->attr & HU3D_ATTRANIM_ATTR_ANIM2D) && !(texAnimP->attr & HU3D_ANIM_ATTR_NOUSE)) {
                        if(Hu3DAnimSet(drawObj->model, attrP, (s16)i)) {
                            BmpPtrBak[i] = PTR_INVALID;
                            totalTexCnt++;
                            continue;
                        }
                    } else if(animWorkP->attr & HU3D_ATTRANIM_ATTR_BMPANIM) {
                        bitMapPtr = animWorkP->bitMapPtr;
                        if(bitMapPtr->dataFmt != HSF_BMPFMT_CI_IA8) {
                            LoadTexture(drawObj->model, bitMapPtr, attrP, (s32)i);
                        } else {
                            LoadTexture(drawObj->model, animWorkP->bitMapPtr, attrP, (s32)i);
                            LoadTexture(drawObj->model, animWorkP->bitMapPtr, attrP, texNo|HSF_TEXID_TL32);
#ifdef TARGET_PC
                            if(texNo >= 0 && texNo < 8) {
                                BmpPtrBak[texNo] = PTR_INVALID;
                            }
#endif
                            texCol[i].r = (s16)texNo;
                            texCol[i].a = 2;
                            texNo++;
                        }
                        if(bitMapPtr->sizeX * bitMapPtr->sizeY * bitMapPtr->pixSize > 0x40000) {
                            for(j=0; j<8; j++) {
                                BmpPtrBak[j] = PTR_INVALID;
                            }
                        } else {
                            BmpPtrBak[i] = PTR_INVALID;
                        }
                        totalTexCnt++;
                        continue;
                    }
                }
#ifdef TARGET_PC
                {
                    u8 nearF = (modelP->attr & HU3D_ATTR_TEX_NEAR) ? 1 : 0;
                    if(BmpPtrBak[i] == attrP && e2BmpNearBak[i] == nearF && bitMapPtr->dataFmt != HSF_BMPFMT_CI_IA8) {
                        totalTexCacheCnt++;
                    } else if(BmpPtrBak[i] != PTR_INVALID && e2BmpNearBak[i] == nearF
                        && bitMapPtr->dataFmt != HSF_BMPFMT_CI_IA8
                        && BmpPtrBak[i]->bitmap == bitMapPtr && attrP->wrapS == BmpPtrBak[i]->wrapS
                        && attrP->wrapT == BmpPtrBak[i]->wrapT && attrP->flag == BmpPtrBak[i]->flag
                        && attrP->maxLod == BmpPtrBak[i]->maxLod) {
                        totalTexCacheCnt++;
                    } else {
                        texCol[i].a = 0;
                        if(bitMapPtr->dataFmt != HSF_BMPFMT_CI_IA8) {
                            LoadTexture(drawObj->model, bitMapPtr, attrP, (s32)i);
                        } else {
                            LoadTexture(drawObj->model, bitMapPtr, attrP, (s32)i);
                            LoadTexture(drawObj->model, bitMapPtr, attrP, texNo|HSF_TEXID_TL32);
                            if(texNo >= 0 && texNo < 8) {
                                BmpPtrBak[texNo] = PTR_INVALID;
                            }
                            texCol[i].r = (s16)texNo;
                            texCol[i].a = 2;
                            texNo++;
                        }
                        if(bitMapPtr->dataFmt == HSF_BMPFMT_CI_IA8 || bitMapPtr->sizeX * bitMapPtr->sizeY * bitMapPtr->pixSize > 0x40000) {
                            if(bitMapPtr->sizeX * bitMapPtr->sizeY * bitMapPtr->pixSize > 0x40000) {
                                for(j=0; j<8; j++) {
                                    BmpPtrBak[j] = PTR_INVALID;
                                }
                            } else {
                                BmpPtrBak[i] = PTR_INVALID;
                            }
                        } else {
                            BmpPtrBak[i] = attrP;
                            e2BmpNearBak[i] = nearF;
                        }
                        totalTexCnt++;
                    }
                }
#else
                if(BmpPtrBak[i] != attrP) {
                    if(BmpPtrBak[i] != PTR_INVALID && BmpPtrBak[i]->bitmap == bitMapPtr && attrP->wrapS == BmpPtrBak[i]->wrapS && attrP->wrapT == BmpPtrBak[i]->wrapT) {
                        if(bitMapPtr->dataFmt == HSF_BMPFMT_CI_IA8) {
                            TL32F = TRUE;
                        }
                        totalTexCacheCnt++;
                    } else {
                        texCol[i].a = 0;
                        if(bitMapPtr->dataFmt != HSF_BMPFMT_CI_IA8) {
                            LoadTexture(drawObj->model, bitMapPtr, attrP, (s32)i);
                        } else {
                            LoadTexture(drawObj->model, bitMapPtr, attrP, (s32)i);
                            LoadTexture(drawObj->model, bitMapPtr, attrP, texNo|HSF_TEXID_TL32);
                            if(texNo >= 0 && texNo < 8) {
                                BmpPtrBak[texNo] = PTR_INVALID;
                            }
                            texCol[i].r = (s16)texNo;
                            texCol[i].a = 2;
                            texNo++;
                        }
                        if(bitMapPtr->sizeX * bitMapPtr->sizeY * bitMapPtr->pixSize > 0x40000) {
                            for(j=0; j<8; j++) {
                                BmpPtrBak[j] = PTR_INVALID;
                            }
                        } else {
                            BmpPtrBak[i] = attrP;
                        }
                        totalTexCnt++;
                    }
                } else {
                    totalTexCacheCnt++;
                }
#endif
            }
            if(matP->refAlpha != 0.0f) {
                reflectionMapNo = (s16)texNo;
                shadowMapNo = reflectionMapNo+1;
                if(modelP->reflectType != HU3D_REFLECT_TYPE_NONE) {
                    reflectAnimNo = modelP->reflectType;
                } else {
                    reflectAnimNo = reflectMapNo;
                }
                HuSprTexLoad(reflectAnim[reflectAnimNo], 0, reflectionMapNo, GX_REPEAT, GX_REPEAT, GX_LINEAR);
                BmpPtrBak[reflectionMapNo] = PTR_INVALID;
            } else {
                shadowMapNo = (s16)texNo;
            }
            if(Hu3DShadowF && shadowNum && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
                toonMapNo = shadowMapNo+1;
                SetShadowTex();
                BmpPtrBak[shadowMapNo] = PTR_INVALID;
            } else {
                toonMapNo = shadowMapNo;
            }
            if(modelP->attr & HU3D_ATTR_TOON_MAP) {
                HuSprTexLoad(toonAnim, 0, toonMapNo, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                BmpPtrBak[toonMapNo] = PTR_INVALID;
                projectionMapNo = toonMapNo+1;
            } else {
                projectionMapNo = toonMapNo;
            }
            if(modelP->projBit) {
                for(i=0, j=1; i<HU3D_PROJ_MAX; i++, j <<= 1) {
                    if(j & modelP->projBit) {
                        HuSprTexLoad(Hu3DProjection[i].anim, 0, projectionMapNo+i, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                        BmpPtrBak[projectionMapNo+i] = PTR_INVALID;
                        hiliteMapNo = projectionMapNo+i+1;
                    }
                }
            } else {
                hiliteMapNo = projectionMapNo;
            }
            if((modelP->attr & HU3D_ATTR_HILITE) || (flags & HSF_MATERIAL_HILITE)) {
                if(!constDataP->hiliteMap) {
                    if(matP->flags) {
                        hiliteAnimNo = (matP->pass >> 4) & 0xF;
                    } else {
                        hiliteAnimNo = (objPtr->mesh.matPass >> 4) & 0xF;
                    }
                    HuSprTexLoad(hiliteAnim[hiliteAnimNo], 0, hiliteMapNo, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                } else {
                    HuSprTexLoad(constDataP->hiliteMap, 0, hiliteMapNo, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                }
                BmpPtrBak[toonMapNo] = PTR_INVALID;
#ifdef TARGET_PC
                if(hiliteMapNo >= 0 && hiliteMapNo < 8) {
                    BmpPtrBak[hiliteMapNo] = PTR_INVALID;
                }
#endif
            }
            if((flags & HSF_MATERIAL_MATHOOK) && modelP->matHook) {
                matHook = modelP->matHook;
#ifdef TARGET_PC
                Hu3DSettle(HU3D_SETTLE_MATHOOK);
                Hu3DSkinJoin(); /* game code may read any vertex buffer */
                {
                    const BOOL armedF = e2CullArmed;
                    u32 mode = e2SkinMode;
                    e2CullArmed = FALSE; /* whatever it draws is its own affair */
                    E2SkinModeSet(0);
                    e2TevKey = 0;
                    matHook(drawObj, matP);
                    e2TevKey = 0;
                    E2SkinModeSet(mode);
                    e2CullArmed = armedF;
                }
#else
                matHook(drawObj, matP);
#endif
                matHookCallF = TRUE;
                for(j=0; j<8; j++) {
                    BmpPtrBak[j] = PTR_INVALID;
                }
            } else {
                Hu3DTevStageTexSet(drawObj, matP);
            }
        }
#ifdef TARGET_PC
        if(e2VerifyPending) {
            e2VerifyPending = FALSE;
            if(E2GxHash() != e2VerifyHash) {
                Hu3DE2Stats[5]++;
            }
        }
        matPlain = TRUE;
        if(matHookCallF || matP->refAlpha != 0.0f || TL32F || modelP->projBit
            || (modelP->attr & (HU3D_ATTR_TOON_MAP|HU3D_ATTR_HILITE|HU3D_ATTR_COLOR_NOUPDATE|HU3D_ATTR_REFLECT_MODEL))
            || (flags & (HSF_MATERIAL_HILITE|HSF_MATERIAL_MATHOOK|HSF_MATERIAL_REFLECTMODEL))
            || (Hu3DObjInfoP->attr & (HU3D_CONST_HILITE|HU3D_CONST_SHADOW_MAP))
            || (Hu3DShadowF && shadowNum && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP))) {
            matPlain = FALSE;
        } else {
            for(i=0; i<matP->attrNum; i++) {
                if(objPtr->mesh.attribute[matP->attr[i]].animWorkP) {
                    matPlain = FALSE;
                    break;
                }
            }
        }
        if(matHookCallF) {
            blendBak = -1;
            E2VtxCacheReset();
        }
#endif
        list = (u8 *) DLBufStartP + DrawData[drawCnt].dlOfs;
        HD_LIST(GXCallDisplayList(list, DrawData[drawCnt].dlSize);)
        
    } else {
        list = (u8 *) DLBufStartP + DrawData[drawCnt].dlOfs;
#ifdef TARGET_PC
        if(Hu3DObjInfoP->e2RunNum && drawCnt && (DrawData[drawCnt].flags & DL_JOINED)) {
            /* kept apart on purpose: which of them are drawn changes with the camera, and the front end would make (and keep) a joined list
             * for every combination (GXV_DL_RUNJOIN) */
            gxglue_list_break();
        }
#endif
        HD_LIST(GXFastCallDisplayList(list, DrawData[drawCnt].dlSize);)
    }
    drawCnt++;
    
}

#ifdef TARGET_PC
/* E2_TEVKEY.  Most materials of a board or a character set the TEV stages, the coordinate generator and the light channels to the same
 * values as the material before; only colours and texture differ.  For the plain cases (at most one untransformed texture; no toon,
 * reflection, shadow map, projection, highlight map or texture animation) everything the two functions below send is a function of this
 * key.  0: not such a case. */
static u64 E2TevKeyMake(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP, BOOL texF)
{
    HU3DMODEL *modelP = drawObj->model;
    HSFOBJECT *objPtr = drawObj->object;
    BOOL hiliteF = (matP->vtxMode == 2 || matP->vtxMode == 3);
    s32 shading;
    u8 alpha;

    if(!E2_OPT(E2_TEVKEY) || matP->refAlpha != 0.0f || modelP->projBit != 0 || (modelP->attr & HU3D_ATTR_TOON_MAP)
        || (Hu3DShadowF && shadowNum && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) || kColorIdx != 0) {
        return 0;
    }
    if(hiliteF && ((modelP->attr & HU3D_ATTR_HILITE) || ((objPtr->flags | matP->flags) & HSF_MATERIAL_HILITE))) {
        return 0;
    }
    if(texF) {
        HSFATTRIBUTE *attrP;
        if(matP->attrNum != 1 || texCol[0].a != 0) {
            return 0;
        }
        attrP = &objPtr->mesh.attribute[matP->attr[0]];
        if(attrP->animWorkP || attrP->unk20 != 1.0f || attrP->unk8[2] == 0 || attrP->scale.x != 1.0f || attrP->scale.y != 1.0f
            || attrP->trans.x != 0.0f || attrP->trans.y != 0.0f) {
            return 0;
        }
        shading = matP->vtxMode;
    } else {
        shading = hiliteF ? 2 : matP->vtxMode;
    }
    if(shading != shadingBak) { /* as below, only earlier: the key needs the lights */
        shadingBak = shading;
        lightBit = Hu3DLightSet(modelP, Hu3DCameraMtx, Hu3DCameraMtxXPose, hiliteF ? matP->hiliteScale : 0.0f);
    }
    alpha = 255.0f * (1.0f - matP->invAlpha);
    return 1 | (texF ? 2 : 0) | (((Hu3DObjInfoP->attr & HU3D_CONST_XLUVERTEX) && matP->vtxMode == 5) ? 4 : 0) | (matP->invAlpha != 0.0f ? 8 : 0)
        | ((u32)matP->vtxMode & 0xFF) << 8 | (u32)alpha << 16 | (u64)(u16)lightBit << 32;
}

/* TRUE: nothing to send */
static BOOL E2TevKeySame(u64 key, u32 *hash)
{
    if(!key || key != e2TevKey) {
        e2TevKey = key;
        *hash = 0;
        return FALSE;
    }
    if(E2_OPT(E2_VERIFY)) {
        *hash = E2GxHash() | 1;
        memcpy(e2GxSnap, gx, sizeof e2GxSnap);
        return FALSE;
    }
    return TRUE;
}

static void E2TevKeyVerify(u32 hash)
{
    if(hash && (E2GxHash() | 1) != hash) {
        Hu3DE2Stats[5]++;
        E2ReportDiff();
    }
}
#endif

void Hu3DTevStageNoTexSet(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP)
{
    GXColor color = { 0, 0, 0, 0 }; /* only its alpha is set for some registers */
    HU3DMODEL *modelP;
    HSFOBJECT *objPtr;
    float hiliteScale;
    s16 j;
    s16 matHiliteF;
    s16 i;
    s16 texMap;
    s16 tevStage;
    s16 lightOnF;
    u32 shading;
    GXChannelID colorChan;
    GXTevAlphaArg alphaSrc;
    u32 alphaLightF;
    u32 flags;
    Mtx mtx E2_NOINIT;

#ifdef TARGET_PC
    u32 tevHash;
    if(E2TevKeySame(E2TevKeyMake(drawObj, matP, FALSE), &tevHash)) {
        return;
    }
#endif
    tevStage = 1;
    texMap = 0;
    objPtr = drawObj->object;
    modelP = drawObj->model;
    flags = objPtr->flags | matP->flags;
    if(matP->vtxMode == 2 || matP->vtxMode == 3) {
        matHiliteF = TRUE;
        lightOnF = TRUE;
    } else {
        matHiliteF = FALSE;
        if(matP->vtxMode == 0 || matP->vtxMode == 5) {
            lightOnF = FALSE;
        } else {
            lightOnF = TRUE;
        }
    }
    if((Hu3DObjInfoP->attr & HU3D_CONST_XLUVERTEX) && matP->vtxMode == 5) {
        colorChan = GX_COLOR0A0;
        alphaSrc = GX_CA_RASA;
        alphaLightF = TRUE;
    } else {
        colorChan = GX_COLOR0;
        alphaSrc = GX_CA_KONST;
        alphaLightF = FALSE;
    }
    color.a = 255.0f * (1.0f - matP->invAlpha);
    if(modelP->attr & HU3D_ATTR_TOON_MAP) {
        color.r = matP->color[0];
        color.g = matP->color[1];
        color.b = matP->color[2];
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTexCoordGen(texMap, GX_TG_SRTG, GX_TG_COLOR0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, texMap, toonMapNo, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        texMap++;
    } else {
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, colorChan);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alphaSrc);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    if(matP->refAlpha != 0.0f) {
        SetReflect(drawObj, tevStage, (s16) texMap, matP->refAlpha * 255.0f);
        tevStage++;
        texMap++;
    }
    if(Hu3DShadowF != 0 && shadowNum != 0 && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
        SetShadow(drawObj, tevStage, (s16) texMap);
        tevStage++;
        texMap++;
    }
    if(matHiliteF) {
        if((modelP->attr & HU3D_ATTR_HILITE) || (flags & HSF_MATERIAL_HILITE)) {
            GXSetTexCoordGen(texMap, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX7);
            GXSetTevOrder(tevStage, texMap, hiliteMapNo, GX_COLOR0A0);
            GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_ONE, GX_CC_TEXC, GX_CC_CPREV);
            GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
            GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            hiliteScale = 6.0f * (matP->hiliteScale / 300.0f);
            if(hiliteScale < 0.1) {
                hiliteScale = 0.1f;
            }
            PSMTXCopy(hiliteMtx, mtx);
            mtxScaleCat(mtx, hiliteScale, hiliteScale, hiliteScale);
            GXLoadTexMtxImm(mtx, GX_TEXMTX7, GX_MTX2x4);
            tevStage++;
            texMap++;
            lightOnF = TRUE;
            matHiliteF = FALSE;
        } else {
            GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR1A1);
            GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_ONE, GX_CC_RASC, GX_CC_ZERO);
            GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
            GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            tevStage++;
        }
    } else if(matP->invAlpha != 0.0f) {
        GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_ONE, GX_CC_CPREV, GX_CC_ZERO);
        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        tevStage++;
    }
    if(modelP->projBit != 0) {
        for(i = 0, j=1; i<HU3D_PROJ_MAX; i++, j<<=1) {
            if(j & modelP->projBit) {
                SetProjection(drawObj, tevStage, i, (GXTexMapID) texMap, projectionMapNo+i, texMtxTbl[i+3]);
                texMap++;
                tevStage += 2;
            }
        }
    }
    FlushKColor();
    GXSetNumTexGens(texMap);
    GXSetNumTevStages(tevStage);
    shading = (matHiliteF) ? 2 : matP->vtxMode;
    if(shading != shadingBak) {
        shadingBak = shading;
        lightBit = Hu3DLightSet(drawObj->model, Hu3DCameraMtx, Hu3DCameraMtxXPose, (matHiliteF) ? matP->hiliteScale : 0.0f);
    }
    if(matHiliteF) {
        GXSetNumChans(2);
        if(matP->vtxMode == 5) {
            GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_COLOR1, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_NONE, GX_AF_SPEC);
            if(alphaLightF) {
                GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
                GXSetChanCtrl(GX_ALPHA1, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPEC);
            } else {
                GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
                GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            }
        } else {
            GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_COLOR1, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_NONE, GX_AF_SPEC);
            GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
        }
    } else {
        GXSetNumChans(1);
        if(matP->vtxMode == 5) {
            GXSetChanCtrl(GX_COLOR0, lightOnF, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            if(alphaLightF) {
                GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            } else {
                GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            }
        } else {
            GXSetChanCtrl(GX_COLOR0, lightOnF, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
        }
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    }
#ifdef TARGET_PC
    E2TevKeyVerify(tevHash);
#endif
}

static Mtx refMtx = {
    { 0.25f,   0.0f,  0.0f, -0.5f },
    {  0.0f, -0.25f,  0.0f, -0.5f },
    {  0.0f,   0.0f, 0.25f, -0.5f }
};

void Hu3DTevStageTexSet(HU3DDRAWOBJ *drawObj, HSFMATERIAL *matP)
{
    GXColor color = { 0, 0, 0, 0 }; /* only its alpha is set for some registers */
    GXTexMapID bumpTexMap;
    GXTevStageID bumpTevStage;
    s32 texBlendF;
    u32 flags;
    GXChannelID colorChan;
    u32 alphaLightF;
    HSFATTRIBUTE *attrP;
    HSFOBJECT *objPtr;
    HU3DMODEL *modelP;
    HU3DATTRANIM *animWorkP;
    GXTevAlphaArg alphaSrc;
    float hiliteScale;
    u16 kColorId;
    u16 tevTexCoordId;
    u16 j;
    u16 texCoordId;
    u16 tevStage;
    u16 matHiliteF;
    u16 lightOnF;
    u16 i;
    s16 texMapId;
    Mtx mtx E2_NOINIT;

#ifdef TARGET_PC
    u32 tevHash;
    if(E2TevKeySame(E2TevKeyMake(drawObj, matP, TRUE), &tevHash)) {
        return;
    }
#endif
    kColorId = 0;
    texMapId = -1;
    objPtr = drawObj->object;
    modelP = drawObj->model;
    flags = objPtr->flags | matP->flags;
    if(matP->vtxMode == 2 || matP->vtxMode == 3) {
        matHiliteF = TRUE;
    } else {
        matHiliteF = FALSE;
        if(matP->vtxMode == 0 || matP->vtxMode == 5) {
            lightOnF = GX_FALSE;
        } else {
            lightOnF = GX_TRUE;
        }
    }
    if((Hu3DObjInfoP->attr & HU3D_CONST_XLUVERTEX) && matP->vtxMode == 5) {
        colorChan = GX_COLOR0A0;
        alphaSrc = GX_CA_RASA;
        alphaLightF = TRUE;
    } else {
        colorChan = GX_COLOR0;
        alphaSrc = GX_CA_KONST;
        alphaLightF = FALSE;
    }
    if(matP->attrNum == 1) {
        texCoordId = tevStage = 1;
        attrP = &objPtr->mesh.attribute[matP->attr[0]];
        if(attrP->scale.x != 1.0f || attrP->scale.y != 1.0f) {
            PSMTXScale(mtx, 1.0f / attrP->scale.x, 1.0f / attrP->scale.y, 1.0f);
            mtxTransCat(mtx, -attrP->trans.x, -attrP->trans.y, 0.0f);
            GXLoadTexMtxImm(mtx, texMtxTbl[texCoordId], GX_MTX2x4);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
        } else if(attrP->trans.x != 0.0f || attrP->trans.y != 0.0f) {
            PSMTXTrans(mtx, -attrP->trans.x, -attrP->trans.y, 0.0f);
            GXLoadTexMtxImm(mtx, texMtxTbl[texCoordId], GX_MTX2x4);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
        } else {
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        }
        if(attrP->unk20 == 1.0f) {
            if(attrP->animWorkP) {
                animWorkP = attrP->animWorkP;
                if(animWorkP->attr & HU3D_ATTRANIM_ATTR_TEXMTX) {
                    GXLoadTexMtxImm(Hu3DTexScrData[animWorkP->texScrId].texMtx, GX_TEXMTX0, GX_MTX2x4);
                    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
                } else if(animWorkP->attr & HU3D_ATTRANIM_ATTR_ANIM3D) {
                    PSMTXTrans(mtx, animWorkP->trans3D.x, animWorkP->trans3D.y, animWorkP->trans3D.z);
                    mtxRotCat(mtx, animWorkP->rot.x, animWorkP->rot.y, animWorkP->rot.z);
                    mtxScaleCat(mtx, animWorkP->scale3D.x, animWorkP->scale3D.y, animWorkP->scale3D.z);
                    MTXInverse(mtx, mtx);
                    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);
                    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
                } else if(animWorkP->attr & HU3D_ATTRANIM_ATTR_ANIM2D) {
                    PSMTXScale(mtx, animWorkP->scale.x, animWorkP->scale.y, 1.0f);
                    mtxTransCat(mtx, animWorkP->trans.x, animWorkP->trans.y, 0.0f);
                    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);
                    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
                }
            }
            if(attrP->unk8[2] == 0) {
                GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
                GXSetTevOrder(tevStage, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
                GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                tevStage++;
            } else {
                GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
                if(!(modelP->attr & HU3D_ATTR_TOON_MAP)) {
                    if(texCol[0].a == 1) {
                        color = texCol[0];
                        color.a = 255;
                        SetKColorRGB(GX_TEVSTAGE0, &color);
                        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
                        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, colorChan);
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
                        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, alphaSrc, GX_CA_ZERO);
                        GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        tevStage++;
                    } else if(texCol[0].a == 2) {
                        GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
                        GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
                        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
                        SetKColorRGB(GX_TEVSTAGE0, &firstTev);
                        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
                        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
                        GXSetTevSwapMode(tevStage, GX_TEV_SWAP0, GX_TEV_SWAP2);
                        SetKColorRGB(tevStage, &secondTev);
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
                        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        GXSetTevOrder(tevStage, GX_TEXCOORD0, texCol->r, GX_COLOR_NULL);
                        tevStage++;
                    } else {
                        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
                        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, alphaSrc, GX_CA_ZERO);
                        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    }
                } else {
                    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_ZERO);
                    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
                    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                }
            }
        } else {
            GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        }
        if(modelP->attr & HU3D_ATTR_TOON_MAP) {
            GXSetTexCoordGen(texCoordId, GX_TG_SRTG, GX_TG_COLOR0, GX_IDENTITY);
            GXSetTevOrder(tevStage, texCoordId, toonMapNo, GX_COLOR0A0);
            GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO);
            GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_KONST, GX_CA_APREV, GX_CA_ZERO);
            GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            texCoordId++;
            tevStage++;
        }
        color.a = 255.0f * (1.0f - matP->invAlpha);
        GXSetTevColor(GX_TEVREG0, color);
        if(matP->refAlpha != 0.0f) {
            SetReflect(drawObj, tevStage, (u16) texCoordId, 255.0f * matP->refAlpha);
            texCoordId++;
            tevStage++;
        }
        if(Hu3DShadowF != 0 && shadowNum != 0 && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
            SetShadow(drawObj, tevStage, (u16) texCoordId);
            texCoordId++;
            tevStage++;
        }
        if(matHiliteF) {
            if((modelP->attr & HU3D_ATTR_HILITE) || (flags & HSF_MATERIAL_HILITE)) {
                GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX7);
                GXSetTevOrder(tevStage, texCoordId, hiliteMapNo, GX_COLOR0A0);
                GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
                hiliteScale = 6.0f * (matP->hiliteScale / 300.0f);
                if(hiliteScale < 0.1) {
                    hiliteScale = 0.1f;
                }
                PSMTXCopy(hiliteMtx, mtx);
                mtxScaleCat(mtx, hiliteScale, hiliteScale, hiliteScale);
                GXLoadTexMtxImm(mtx, GX_TEXMTX7, GX_MTX2x4);
                tevStage++;
                texCoordId++;
                matHiliteF = FALSE;
                lightOnF = GX_TRUE;
            } else {
                if(attrP->unk20 == 1.0f) {
                    GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR1A1);
                    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_ONE, GX_CC_RASC, GX_CC_ZERO);
                } else {
                    GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                    GXSetTevOrder(tevStage, texCoordId, GX_TEXMAP0, GX_COLOR1A1);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_CPREV);
                    texCoordId++;
                }
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                tevStage++;
            }
        } else if(matP->invAlpha != 0.0f) {
            GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
            GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
            GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            tevStage++;
        }
        if(modelP->projBit != 0) {
            for(i=0, j=1; i<HU3D_PROJ_MAX; i++, j<<=1) {
                if(j & modelP->projBit) {
                    SetProjection(drawObj, tevStage, i, (u16) texCoordId, projectionMapNo + i, texMtxTbl[i + 3]);
                    texCoordId++;
                    tevStage += 2;
                }
            }
        }
    } else {
        texBlendF = FALSE;
        texCoordId = 0;
        bumpTexMap = -1;
        for(i = tevStage = 0; i < matP->attrNum; i++) {
            attrP = &objPtr->mesh.attribute[matP->attr[i]];
            if(attrP->nbtTpLvl != 0.0f) {
                GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_BUMP0, GX_TG_TEXCOORD0, GX_IDENTITY);
                SetKColor(tevStage, attrP->nbtTpLvl * 10.0f);
                GXSetTevOrder(tevStage, texCoordId, i, GX_COLOR0A0);
                GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_RASC);
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
                tevStage++;
                bumpTexMap = i;
                bumpTevStage = tevStage;
                GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A1, GX_CC_CPREV);
                GXSetTevColorOp(tevStage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
                texCoordId++;
                texBlendF = TRUE;
            } else if(attrP->unk20 != 1.0f) {
                texMapId = i;
                continue;
            } else {
                if(attrP->animWorkP) {
                    animWorkP = attrP->animWorkP;
                    if(animWorkP->attr & HU3D_ATTRANIM_ATTR_TEXMTX) {
                        GXLoadTexMtxImm(Hu3DTexScrData[animWorkP->texScrId].texMtx, texMtxTbl[texCoordId], GX_MTX2x4);
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
                        tevTexCoordId = (u16) texCoordId;
                        texCoordId++;
                    } else if(animWorkP->attr & HU3D_ATTRANIM_ATTR_ANIM3D) {
                        PSMTXTrans(mtx, animWorkP->trans3D.x, animWorkP->trans3D.y, animWorkP->trans3D.z);
                        mtxRotCat(mtx, animWorkP->rot.x, animWorkP->rot.y, animWorkP->rot.z);
                        mtxScaleCat(mtx, animWorkP->scale3D.x, animWorkP->scale3D.y, animWorkP->scale3D.z);
                        MTXInverse(mtx, mtx);
                        GXLoadTexMtxImm(mtx, texMtxTbl[texCoordId], GX_MTX2x4);
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
                        tevTexCoordId = (u16) texCoordId;
                        texCoordId++;
                    } else if(animWorkP->attr & HU3D_ATTRANIM_ATTR_ANIM2D) {
                        PSMTXScale(mtx, animWorkP->scale.x, animWorkP->scale.y, 1.0f);
                        mtxTransCat(mtx, animWorkP->trans.x, animWorkP->trans.y, 0.0f);
                        GXLoadTexMtxImm(mtx, texMtxTbl[texCoordId], GX_MTX2x4);
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
                        tevTexCoordId = (u16) texCoordId;
                        texCoordId++;
                    } else {
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                        tevTexCoordId = (u16) texCoordId;
                        texCoordId++;
                    }
                } else {
                    if(attrP->scale.x != 1.0f || attrP->scale.y != 1.0f) {
                        PSMTXScale(mtx, 1.0f / attrP->scale.x, 1.0f / attrP->scale.y, 1.0f);
                        mtxTransCat(mtx, -attrP->trans.x, -attrP->trans.y, 0.0f);
                        GXLoadTexMtxImm(mtx, texMtxTbl[texCoordId], GX_MTX2x4);
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
                    } else if(attrP->trans.x != 0.0f || attrP->trans.y != 0.0f) {
                        PSMTXTrans(mtx, -attrP->trans.x, -attrP->trans.y, 0.0f);
                        GXLoadTexMtxImm(mtx, texMtxTbl[texCoordId], GX_MTX2x4);
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, texMtxTbl[texCoordId]);
                    } else {
                        GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                    }
                    tevTexCoordId = (u16) texCoordId;
                    texCoordId++;
                }
                GXSetTevOrder(tevStage, tevTexCoordId, i, GX_COLOR0A0);
                if(i == 0) {
                    if(texCol[i].a == 1) {
                        color = texCol[i];
                        color.a = 255;
                        kColorId = SetKColorRGB(GX_TEVSTAGE0, &color);
                        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
                        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                        tevStage++;
                        GXSetTevKColorSel(tevStage, kColorId);
                        GXSetTevOrder(tevStage, tevTexCoordId, i, colorChan);
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
                    } else if(texCol[i].a == 2) {
                        GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
                        GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
                        GXSetTevSwapMode(tevStage, GX_TEV_SWAP0, GX_TEV_SWAP1);
                        SetKColorRGB(tevStage, &firstTev);
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG2);
                        GXSetTevOrder(tevStage, GX_TEXCOORD0, i, GX_COLOR_NULL);
                        tevStage++;
                        GXSetTevSwapMode(tevStage, GX_TEV_SWAP0, GX_TEV_SWAP2);
                        SetKColorRGB(tevStage, &secondTev);
                        GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_C2);
                        GXSetTevAlphaIn(tevStage, GX_CA_APREV, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
                        GXSetTevOrder(tevStage, GX_TEXCOORD0, texCol->r, GX_COLOR_NULL);
                    } else {
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_TEXA, alphaSrc, GX_CA_ZERO);
                    }
                } else if(texBlendF) {
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
                    texBlendF = FALSE;
                } else if(attrP->unk8[2] == 0) {
                    if(attrP->kColor != 1.0f) {
                        color.a = attrP->kColor * 255.0f;
                        SetKColorRGB(tevStage, &color);
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
                        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
                        GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                        tevStage++;
                        GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
                        GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_C2, GX_CC_A2, GX_CC_ZERO);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    } else {
                        GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
                        GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
                        GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                        tevStage++;
                        GXSetTevOrder(tevStage, tevTexCoordId, i, GX_COLOR0A0);
                        GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_C2, GX_CC_TEXA, GX_CC_ZERO);
                        GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    }
                } else if(texCol[i].a == 1) {
                    color = texCol[i];
                    color.a = 255;
                    SetKColorRGB(tevStage, &color);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_KONST, GX_CA_APREV, GX_CA_ZERO);
                    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                    tevStage++;
                    GXSetTevOrder(tevStage, tevTexCoordId, i, GX_COLOR0A0);
                    SetKColor(tevStage, attrP->kColor * 255.0f);
                    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_C2, GX_CC_KONST, GX_CC_ZERO);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
                } else if(texCol[i].a == 2) {
                    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
                    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
                    GXSetTevSwapMode(tevStage, GX_TEV_SWAP0, GX_TEV_SWAP1);
                    SetKColorRGB(tevStage, &firstTev);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG2);
                    GXSetTevOrder(tevStage, GX_TEXCOORD0, i, GX_COLOR_NULL);
                    tevStage++;
                    GXSetTevSwapMode(tevStage, GX_TEV_SWAP0, GX_TEV_SWAP2);
                    SetKColorRGB(tevStage, &secondTev);
                    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_C2);
                    GXSetTevAlphaIn(tevStage, GX_CA_APREV, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
                    GXSetTevOrder(tevStage, GX_TEXCOORD0, texCol->r, GX_COLOR_NULL);
                } else {
                    SetKColor(tevStage, attrP->kColor * 255.0f);
                    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
                }
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            }
            tevStage++;
        }
        if(modelP->attr & HU3D_ATTR_TOON_MAP) {
            GXSetTexCoordGen(texCoordId, GX_TG_SRTG, GX_TG_COLOR0, GX_IDENTITY);
            GXSetTevOrder(tevStage, texCoordId, toonMapNo, GX_COLOR0A0);
            GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO);
            GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_KONST, GX_CA_APREV, GX_CA_ZERO);
            GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            texCoordId++;
            tevStage++;
        }
        if(matP->refAlpha != 0.0f) {
            if(texMapId != -1) {
                SetKColor(tevStage, matP->refAlpha * 255.0f);
                GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                GXSetTevOrder(tevStage, texCoordId, texMapId, GX_COLOR0A0);
                GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG2);
                tevStage++;
                texCoordId++;
                GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX8);
                GXSetTevOrder(tevStage, texCoordId, reflectionMapNo, GX_COLOR0A0);
                GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            } else {
                SetKColor(tevStage, matP->refAlpha * 255.0f);
                GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX8);
                GXSetTevOrder(tevStage, texCoordId, reflectionMapNo, GX_COLOR0A0);
                GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            }
            SetReflectTexMtx(drawObj);
            tevStage++;
            texCoordId++;
        }
        if(Hu3DShadowF != 0 && shadowNum != 0 && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
            SetShadow(drawObj, tevStage, (u16) texCoordId);
            texCoordId++;
            tevStage++;
        }
        color.a = (1.0f - matP->invAlpha) * 255.0f;
        GXSetTevColor(GX_TEVREG0, color);
        if(matHiliteF) {
            if((modelP->attr & HU3D_ATTR_HILITE) || (flags & HSF_MATERIAL_HILITE)) {
                hiliteScale = (matP->hiliteScale / 300.0f) * 6.0f;
                if(hiliteScale < 0.1) {
                    hiliteScale = 0.1f;
                }
                PSMTXCopy(hiliteMtx, mtx);
                mtxScaleCat(mtx, hiliteScale, hiliteScale, hiliteScale);
                GXLoadTexMtxImm(mtx, 0x33, GX_MTX2x4);
                if(texMapId == -1) {
                    GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX7);
                    GXSetTevOrder(tevStage, texCoordId, hiliteMapNo, GX_COLOR0A0);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
                    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
                    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
                } else {
                    GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                    GXSetTevOrder(tevStage, texCoordId, texMapId, GX_COLOR0A0);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_ZERO);
                    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
                    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG0);
                    tevStage++;
                    texCoordId++;
                    GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX7);
                    GXSetTevOrder(tevStage, texCoordId, hiliteMapNo, GX_COLOR0A0);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_CPREV);
                    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
                }
                tevStage++;
                texCoordId++;
                matHiliteF = FALSE;
                lightOnF = GX_TRUE;
            } else {
                if(texMapId == -1) {
                    GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR1A1);
                    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_ONE, GX_CC_RASC, GX_CC_ZERO);
                } else {
                    GXSetTexCoordGen(texCoordId, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
                    GXSetTevOrder(tevStage, texCoordId, texMapId, GX_COLOR1A1);
                    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_CPREV);
                    texCoordId++;
                }
                GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
                GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                tevStage++;
            }
        } else if(matP->invAlpha != 0.0f) {
            GXSetTevOrder(tevStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
            GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
            GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            tevStage++;
        }
        if(modelP->projBit != 0) {
            for(i=0, j=1; i<HU3D_PROJ_MAX; i++, j<<=1) {
                if(j&modelP->projBit) {
                    SetProjection(drawObj, tevStage, i, (u16) texCoordId, projectionMapNo + i, texMtxTbl[i + 3]);
                    texCoordId++;
                    tevStage += 2;
                }
            }
        }
        if(bumpTexMap != -1) {
            GXSetTexCoordGen(texCoordId, GX_TG_BUMP0, GX_TG_TEXCOORD0, GX_IDENTITY);
            GXSetTevOrder(bumpTevStage, texCoordId, bumpTexMap, GX_COLOR0A0);
            texCoordId++;
        }
    }
    FlushKColor();
    GXSetNumTexGens(texCoordId);
    GXSetNumTevStages(tevStage);
    if(matP->vtxMode != shadingBak) {
        shadingBak = matP->vtxMode;
        lightBit = Hu3DLightSet(drawObj->model, Hu3DCameraMtx, Hu3DCameraMtxXPose, (matHiliteF) ? matP->hiliteScale : 0.0f);
    }
    if(matHiliteF) {
        GXSetNumChans(2);
        if(matP->vtxMode == 5) {
            GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_COLOR1, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_NONE, GX_AF_SPEC);
            if(alphaLightF) {
                GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
                GXSetChanCtrl(GX_ALPHA1, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPEC);
            } else {
                GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
                GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            }
        } else {
            GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_COLOR1, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_NONE, GX_AF_SPEC);
            GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
        }
    } else {
        GXSetNumChans(1);
        if(matP->vtxMode == 5) {
            GXSetChanCtrl(GX_COLOR0, lightOnF, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            if(alphaLightF) {
                GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            } else {
                GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            }
        } else {
            GXSetChanCtrl(GX_COLOR0, lightOnF, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
        }
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    }
#ifdef TARGET_PC
    E2TevKeyVerify(tevHash);
#endif
}

void Hu3DMatLightSet(HU3DMODEL *modelP, u32 flags, float hilitePower)
{
    BOOL enableF = (flags & 0x2) ? GX_FALSE : GX_TRUE;
    u16 lightBit;
#ifdef TARGET_PC
    e2TevKey = 0;
#endif
    shadingBak = 0;
    lightBit = Hu3DLightSet(modelP, Hu3DCameraMtx, Hu3DCameraMtxXPose, hilitePower);
    if(0.0f != hilitePower) {
        GXSetNumChans(2);
        if(flags & 0x1) {
            GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_COLOR1, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_NONE, GX_AF_SPEC);
            if(flags & 0x81) {
                GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
                GXSetChanCtrl(GX_ALPHA1, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPEC);
            } else {
                GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
                GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            }
        } else {
            GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_COLOR1, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_NONE, GX_AF_SPEC);
            GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
        }
    } else {
        GXSetNumChans(1);
        if(flags & 0x1) {
            GXSetChanCtrl(GX_COLOR0, enableF, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            if(flags & 0x81) {
                GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            } else {
                GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
            }
        } else {
            GXSetChanCtrl(GX_COLOR0, enableF, GX_SRC_REG, GX_SRC_REG, lightBit, GX_DF_CLAMP, GX_AF_SPOT);
            GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, lightBit, GX_DF_CLAMP, GX_AF_NONE);
        }
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    }
}

static GXTevKColorSel kColorSelTbl[] = {
    GX_TEV_KCSEL_K0_R,
	GX_TEV_KCSEL_K0_G,
	GX_TEV_KCSEL_K0_B,
    GX_TEV_KCSEL_K1_R,
	GX_TEV_KCSEL_K1_G,
	GX_TEV_KCSEL_K1_B,
    GX_TEV_KCSEL_K2_R,
	GX_TEV_KCSEL_K2_G,
	GX_TEV_KCSEL_K2_B,
    GX_TEV_KCSEL_K3_R,
	GX_TEV_KCSEL_K3_G,
	GX_TEV_KCSEL_K3_B
};

static GXTevKColorID kColorTbl[] = {
    GX_KCOLOR0,
    GX_KCOLOR1,
    GX_KCOLOR2,
    GX_KCOLOR3
};

static GXTevKColorSel kColorSelTbl2[] = {
	GX_TEV_KCSEL_K0,
	GX_TEV_KCSEL_K1,
	GX_TEV_KCSEL_K2,
	GX_TEV_KCSEL_K3
};

static GXTevKAlphaSel kColorSelATbl[] = {
	GX_TEV_KASEL_K0_A,
	GX_TEV_KASEL_K1_A,
	GX_TEV_KASEL_K2_A,
	GX_TEV_KASEL_K3_A
};

static GXTevKColorSel SetKColor(GXTevStageID tevStage, u8 color)
{
    GXTevKColorSel kColorSel;

    switch (kColorIdx % 3) {
        case 0:
            kColor.r = color;
            break;
        case 1:
            kColor.g = color;
            break;
        case 2:
            kColor.b = color;
            kColor.a = 255;
            GXSetTevKColor(kColorTbl[kColorIdx / 3], kColor);
            break;
    }
    kColorSel = kColorSelTbl[kColorIdx];
    GXSetTevKColorSel(tevStage, kColorSel);
    GXSetTevKAlphaSel(tevStage, kColorSelATbl[kColorIdx / 3]);
    kColorIdx++;
    if(kColorIdx > 12) {
        kColorIdx = 11;
    }
    return kColorSel;
}

static GXTevKColorSel SetKColorRGB(GXTevStageID tevStage, GXColor *color)
{
    GXTevKColorSel kColorSel;
    if(kColorIdx % 3) {
        GXSetTevKColor(kColorTbl[kColorIdx / 3], kColor);
        kColorIdx = ((kColorIdx / 3) + 1) * 3;
    }
    
    GXSetTevKColor(kColorTbl[kColorIdx / 3], *color);
    kColorSel = kColorSelTbl2[kColorIdx / 3];
    GXSetTevKColorSel(tevStage, kColorSel);
    GXSetTevKAlphaSel(tevStage, kColorSelATbl[kColorIdx / 3]);
    kColorIdx += 3;
    if(kColorIdx > 12) {
        kColorIdx = 11;
    }
    return kColorSel;
}

static void FlushKColor(void)
{
    kColor.a = 255;
    if(kColorIdx % 3 != 0) {
        GXSetTevKColor(kColorTbl[kColorIdx / 3], kColor);
    }
}

static void SetReflect(HU3DDRAWOBJ *drawObj, s16 tevStage, s16 texCoord, u8 color)
{
    GXTevKColorSel kColorSel;

    switch (kColorIdx % 3) {
        case 0:
            kColor.r = color;
            break;
        case 1:
            kColor.g = color;
            break;
        case 2:
            kColor.b = color;
            kColor.a = 255;
            GXSetTevKColor(kColorTbl[kColorIdx / 3], kColor);
            break;
    }
    kColorSel = kColorSelTbl[kColorIdx];
    GXSetTevKColorSel(tevStage, kColorSel);
    GXSetTevKAlphaSel(tevStage, kColorSelATbl[kColorIdx / 3]);
    kColorIdx++;
    if(kColorIdx > 12) {
        kColorIdx = 11;
    }
    GXSetTexCoordGen(texCoord, GX_TG_MTX2x4, GX_TG_NRM, GX_TEXMTX8);
    GXSetTevOrder(tevStage, texCoord, reflectionMapNo, GX_COLOR0A0);
    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    SetReflectTexMtx(drawObj);
}

static void SetHiliteTexMtx(HU3DDRAWOBJ *drawObj)
{
    HuVecF dir;
    HuVecF halfAngle;
    HuVecF cross;
    HuVecF axis = { 0, 0, -1 };
    Mtx scale E2_NOINIT;
    Mtx invXPose; /* a singular matrix leaves it: stays zeroed */
    Mtx mtx E2_NOINIT;

    HU3DLIGHT *lightP;
    float dot;
    s16 similar;
    
    lightP = &Hu3DGlobalLight[drawObj->model->hiliteIdx];
    dir = lightP->dir;
    if(lightP->type & 0x8000) {
        PSMTXMultVecSR(Hu3DCameraMtx, &dir, &dir);
    }
    dot = VECDotProduct(&dir, &axis);
    dot *= 10000.0f;
    OSf32tos16(&dot, &similar);
    if(similar == -10000) {
        PSMTXScale(hiliteMtx, 0.0f, 0.0f, 0.0f);
    } else {
        C_VECHalfAngle(&dir, &axis, &halfAngle);
        halfAngle.x = -halfAngle.x;
        halfAngle.y = -halfAngle.y;
        halfAngle.z = -halfAngle.z;
        PSMTXScale(scale, 1.0f / drawObj->scale.x, 1.0f / drawObj->scale.y, 1.0f / drawObj->scale.z);
        PSMTXConcat(drawObj->matrix, scale, mtx);
        mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
        PSMTXInvXpose(mtx, invXPose);
        if(similar == 10000) {
            PSMTXIdentity(mtx);
        } else {
            float cosDot;
            VECCrossProduct(&halfAngle, &axis, &cross);
            cosDot = acosf(VECDotProduct(&axis, &halfAngle));
            PSMTXRotAxisRad(mtx, &cross, cosDot);
        }
        PSMTXConcat(mtx, invXPose, scale);
        PSMTXTrans(mtx, 0.5f, 0.5f, 0.0f);
        PSMTXConcat(mtx, scale, hiliteMtx);
    }
}

static void ReflectTexMtx(HU3DDRAWOBJ *drawObj, Mtx final)
{
    Mtx scale E2_NOINIT;
    Mtx trans E2_NOINIT;
    PSMTXScale(final, 1.0f / drawObj->scale.x, 1.0f / drawObj->scale.y, 1.0f / drawObj->scale.z);
    PSMTXConcat(drawObj->matrix, final, scale);
    scale[0][3] = scale[1][3] = scale[2][3] = 0.0f;
    MTXTrans(trans, 0.5f, 0.5f, 0.0f);
    PSMTXConcat(trans, scale, final);
    mtxScaleCat(final, -0.2f, -0.2f, -0.2f);
}

static void SetReflectTexMtx(HU3DDRAWOBJ *drawObj)
{
    Mtx final E2_NOINIT;
    ReflectTexMtx(drawObj, final);
    GXLoadTexMtxImm(final, GX_TEXMTX8, GX_MTX2x4);
}

static void SetProjection(HU3DDRAWOBJ *drawObj, s16 tevStage, s16 projNo, s16 texCoord, GXTexMapID texMap, u32 texMtx)
{
    GXTevKColorSel kColorSel;
    u8 color;

    GXSetTexCoordGen(texCoord, GX_TG_MTX3x4, GX_TG_POS, texMtx);
    GXSetTevOrder(tevStage, texCoord, texMap, GX_COLOR0A0);
    color = Hu3DProjection[projNo].alpha;
    switch (kColorIdx % 3) {
        case 0:
            kColor.r = color;
            break;
        case 1:
            kColor.g = color;
            break;
        case 2:
            kColor.b = color;
            kColor.a = 255;
            GXSetTevKColor(kColorTbl[kColorIdx / 3], kColor);
            break;
    }
    kColorSel = kColorSelTbl[kColorIdx];
    GXSetTevKColorSel(tevStage, kColorSel);
    GXSetTevKAlphaSel(tevStage, kColorSelATbl[kColorIdx / 3]);
    kColorIdx++;
    if(kColorIdx > 12) {
        kColorIdx = 11;
    }
    GXSetTevColorIn(tevStage, GX_CC_ZERO, GX_CC_TEXA, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG2);
    tevStage++;
    GXSetTevOrder(tevStage, texCoord, texMap, GX_COLOR0A0);
    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

static void SetShadowTex(void)
{
    GXTexObj texObj;

    GXInitTexObj(&texObj, Hu3DShadow->buf, Hu3DShadow->size, Hu3DShadow->size, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, shadowMapNo);
}

static void SetShadow(HU3DDRAWOBJ *drawObj, s16 tevStage, s16 texCoord)
{
    GXSetTexCoordGen(texCoord, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX9);
    SetKColorRGB(tevStage, &Hu3DShadow->color);
    GXSetTevOrder(tevStage, texCoord, shadowMapNo, GX_COLOR0A0);
    GXSetTevColorIn(tevStage, GX_CC_CPREV, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

static void FaceDrawShadow(HU3DDRAWOBJ *drawObj, HSFFACE *face)
{
    HSFOBJECT *objPtr;
    HU3DMODEL *modelP;
    HSFCONSTDATA *constDataP;
    HSFMATERIAL *matP;
    void *list;
    GXColor color;
#ifndef TARGET_PC
    s16 vtxMode;
#endif

    objPtr = drawObj->object;
    modelP = drawObj->model;
    constDataP = objPtr->constData;
    matP = &objPtr->mesh.material[face->mat & 0xFFF];
    if(matP != materialBak) {
        if(!(constDataP->attr & HU3D_CONST_SHADOW)) {
            drawCnt++;
            return;
        }
        materialBak = matP;
#ifdef TARGET_PC
        e2TevKey = 0;
#endif
        color.a = 255.0f * (1.0f - matP->invAlpha);
#ifdef TARGET_PC
        if(e2ShadowStateOk) {
            /* everything below is the same for every caster of the pass but the alpha and the vertex layout */
            if(color.a != e2ShadowAlphaBak) {
                e2ShadowAlphaBak = color.a;
                GXSetTevColor(GX_TEVREG0, color);
            }
            E2VtxSetupShadow(drawObj, matP);
            list = (u8 *) DLBufStartP + DrawData[drawCnt].dlOfs;
            HD_LIST(GXCallDisplayList(list, DrawData[drawCnt].dlSize);)
            drawCnt++;
            return;
        }
        e2ShadowAlphaBak = color.a;
        e2ShadowStateOk = (PortShadowTrim() & 1) != 0;
#endif
        GXSetTevColor(GX_TEVREG0, color);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        if(matP->attrNum == 0) {
#ifdef TARGET_PC
            E2VtxSetupShadow(drawObj, matP);
#else
            vtxMode = (objPtr->mesh.color) ? 4 : 0;
            if(vtxMode != vtxModeBak) {
                vtxModeBak = vtxMode;
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetArray(GX_VA_POS, objPtr->mesh.vertex->data, sizeof(HuVecF));
                GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
                if(modelP->hsf->cenvNum == 0) {
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 0);
                    GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, 3*sizeof(s8));
                } else {
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
                    GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, sizeof(HuVecF));
                }
                if(vtxMode & 4) {
                    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                    GXSetArray(GX_VA_CLR0, objPtr->mesh.color->data, sizeof(GXColor));
                }
            }
#endif
            GXSetNumTexGens(0);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_A1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        } else {
#ifdef TARGET_PC
            E2VtxSetupShadow(drawObj, matP);
#else
            vtxMode = (matP->vtxMode == 5) ? 5 : 1;
            if(DrawData[drawCnt].flags & 2) {
                vtxMode |= 2;
            }
            if(vtxMode != vtxModeBak) {
                vtxModeBak = vtxMode;
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetArray(GX_VA_POS, objPtr->mesh.vertex->data, sizeof(HuVecF));
                if(vtxMode & 2) {
                    GXSetVtxDesc(GX_VA_NBT, GX_DIRECT);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NBT, GX_NRM_NBT, GX_S16, 8);
                } else {
                    GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
                    if(modelP->hsf->cenvNum == 0) {
                        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 0);
                        GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, 3*sizeof(s8));
                    } else {
                        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
                        GXSetArray(GX_VA_NRM, objPtr->mesh.normal->data, sizeof(HuVecF));
                    }
                }
                GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
                GXSetArray(GX_VA_TEX0, objPtr->mesh.st->data, sizeof(HuVec2f));
                if(vtxMode & 4) {
                    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                    GXSetArray(GX_VA_CLR0, objPtr->mesh.color->data, sizeof(GXColor));
                }
            }
#endif
            GXSetNumTexGens(0);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_A1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        list = (u8 *) DLBufStartP + DrawData[drawCnt].dlOfs;
        HD_LIST(GXCallDisplayList(list, DrawData[drawCnt].dlSize);)
    } else {
        if(!(constDataP->attr & HU3D_CONST_SHADOW)) {
            drawCnt++;
            return;
        }
        list = (u8 *) DLBufStartP + DrawData[drawCnt].dlOfs;
        HD_LIST(GXFastCallDisplayList(list, DrawData[drawCnt].dlSize);)
    }
    drawCnt++;
}

static void LoadTexture(HU3DMODEL *modelP, HSFBITMAP *bmpPtr, HSFATTRIBUTE *attrP, s16 texId)
{
    GXTexObj texObj E2_NOINIT;
    GXTlutObj tlutObj E2_NOINIT;
    s16 sizeX;
    s16 sizeY;
    s16 wrapX;
    s16 wrapY;
    BOOL mipmap;
    s16 texColId;

#ifdef TARGET_PC
    E2TexEnt *e2Ent = NULL;
    u8 e2Near;
    s16 e2Tid = texId;
#endif

    if(!bmpPtr) {
        OSReport("Error: No Texture\n");
        return;
    }
#ifdef TARGET_PC
    if(E2_OPT(E2_TEXOBJ)) {
        e2Near = ((modelP->attr & HU3D_ATTR_TEX_NEAR) || (attrP->flag & HSF_FLAG_NEAR)) ? 1 : 0;
        e2Ent = &e2TexCache[(((uintptr_t)attrP >> 4) ^ ((u32)(u16)texId * 0x9E3779B1u >> 22)) & 1023];
        if(e2Ent->attr == attrP && e2Ent->bmp == bmpPtr && e2Ent->data == bmpPtr->data && e2Ent->pal == (void *)bmpPtr->palData
            && e2Ent->palSize == bmpPtr->palSize && e2Ent->wrapS == attrP->wrapS && e2Ent->wrapT == attrP->wrapT
            && e2Ent->flag == attrP->flag && e2Ent->maxLod == attrP->maxLod && e2Ent->bmpMaxLod == bmpPtr->maxLod
            && e2Ent->sizeX == bmpPtr->sizeX && e2Ent->sizeY == bmpPtr->sizeY && e2Ent->texId == e2Tid
            && e2Ent->fmt == bmpPtr->dataFmt && e2Ent->pixSize == bmpPtr->pixSize && e2Ent->nearF == e2Near) {
            Hu3DE2Stats[2]++;
            if(bmpPtr->dataFmt >= HSF_BMPFMT_I4 && bmpPtr->dataFmt <= HSF_BMPFMT_IA8) {
                texColId = (s16) texId;
                texCol[texColId].r = bmpPtr->tint.r;
                texCol[texColId].g = bmpPtr->tint.g;
                texCol[texColId].b = bmpPtr->tint.b;
                texCol[texColId].a = 1;
            }
            if(e2Ent->hasTlut) {
                GXLoadTlut(&e2Ent->tlut, texId & 0x7FFF);
            }
            if(bmpPtr->dataFmt == HSF_BMPFMT_CI_IA8) {
                TL32F = 1;
            }
            GXLoadTexObj(&e2Ent->tex, texId & 0x7FFF);
            return;
        }
        Hu3DE2Stats[3]++;
    }
#endif
    sizeX = bmpPtr->sizeX;
    sizeY = bmpPtr->sizeY;
    wrapX = (attrP->wrapS == TRUE) ? GX_REPEAT : GX_CLAMP;
    wrapY = (attrP->wrapT == TRUE) ? GX_REPEAT : GX_CLAMP;
#ifdef TARGET_PC
    if(attrP->wrapS == HSF_WRAP_WS_MIRROR) {
        wrapX = GX_MIRROR;   /* 16:9: a backdrop that goes on mirrored beyond its ends (Hu3DWsBackdropWiden) */
    }
#endif
    mipmap = (attrP->flag & HSF_FLAG_MIPMAP) ? GX_TRUE : GX_FALSE;
    switch (bmpPtr->dataFmt) {
        case HSF_BMPFMT_RGBA8:
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_RGBA8, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_RGB565:
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_RGB565, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_RGB5A3:
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_RGB5A3, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_CI_RGB565:
            if(bmpPtr->pixSize < 8) {
                GXInitTlutObj(&tlutObj, bmpPtr->palData, GX_TL_RGB565, bmpPtr->palSize);
                GXLoadTlut(&tlutObj, texId);
                GXInitTexObjCI(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_C4, wrapX, wrapY, mipmap, texId);
            } else {
                GXInitTlutObj(&tlutObj, bmpPtr->palData, GX_TL_RGB565, bmpPtr->palSize);
                GXLoadTlut(&tlutObj, texId);
                GXInitTexObjCI(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_C8, wrapX, wrapY, mipmap, texId);
            }
            break;
            
        case HSF_BMPFMT_CI_RGB5A3:
            if(bmpPtr->pixSize < 8) {
                GXInitTlutObj(&tlutObj, bmpPtr->palData, GX_TL_RGB5A3, bmpPtr->palSize);
                GXLoadTlut(&tlutObj, texId);
                GXInitTexObjCI(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_C4, wrapX, wrapY, mipmap, texId);
            } else {
                GXInitTlutObj(&tlutObj, bmpPtr->palData, GX_TL_RGB5A3, bmpPtr->palSize);
                GXLoadTlut(&tlutObj, texId);
                GXInitTexObjCI(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_C8, wrapX, wrapY, mipmap, texId);
            }
            break;
            
        case HSF_BMPFMT_I4:
            texColId = (s16) texId;
            texCol[texColId].r = bmpPtr->tint.r;
            texCol[texColId].g = bmpPtr->tint.g;
            texCol[texColId].b = bmpPtr->tint.b;
            texCol[texColId].a = 1;
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_I4, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_I8:
            texColId = (s16) texId;
            texCol[texColId].r = bmpPtr->tint.r;
            texCol[texColId].g = bmpPtr->tint.g;
            texCol[texColId].b = bmpPtr->tint.b;
            texCol[texColId].a = 1;
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_I8, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_IA4:
            texColId = (s16) texId;
            texCol[texColId].r = bmpPtr->tint.r;
            texCol[texColId].g = bmpPtr->tint.g;
            texCol[texColId].b = bmpPtr->tint.b;
            texCol[texColId].a = 1;
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_IA4, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_IA8:
            texColId = (s16) texId;
            texCol[texColId].r = bmpPtr->tint.r;
            texCol[texColId].g = bmpPtr->tint.g;
            texCol[texColId].b = bmpPtr->tint.b;
            texCol[texColId].a = 1;
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_IA8, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_CMPR:
            GXInitTexObj(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_CMPR, wrapX, wrapY, mipmap);
            break;
            
        case HSF_BMPFMT_CI_IA8:
            if(texId & HSF_TEXID_TL32) {
                GXInitTlutObj(&tlutObj, &bmpPtr->palData[(bmpPtr->palSize + 0xF) & 0xFFF0], GX_TL_IA8, bmpPtr->palSize);
            } else {
                GXInitTlutObj(&tlutObj, bmpPtr->palData, GX_TL_IA8, bmpPtr->palSize);
            }
            texId &= 0x7FFF;
            if(bmpPtr->pixSize < 8) {
                GXLoadTlut(&tlutObj, texId);
                GXInitTexObjCI(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_C4, wrapX, wrapY, mipmap, texId);
            } else {
                GXLoadTlut(&tlutObj, texId);
                GXInitTexObjCI(&texObj, bmpPtr->data, sizeX, sizeY, GX_TF_C8, wrapX, wrapY, mipmap, texId);
            }
            TL32F = 1;
            break;
    }
    if((modelP->attr & HU3D_ATTR_TEX_NEAR) || (attrP->flag & HSF_FLAG_NEAR)) {
        GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    } else if(mipmap) {
        GXInitTexObjLOD(&texObj, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, attrP->maxLod, 0.0f, GX_FALSE, GX_TRUE, GX_ANISO_2);
    } else if(bmpPtr->maxLod == 0) {
        GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    } else {
        GXInitTexObjLOD(&texObj, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, bmpPtr->maxLod - 1, 0.0f, GX_TRUE, GX_TRUE, GX_ANISO_1);
    }
#ifdef TARGET_PC
    if(e2Ent) {
        e2Ent->attr = attrP;
        e2Ent->bmp = bmpPtr;
        e2Ent->data = bmpPtr->data;
        e2Ent->pal = (void *)bmpPtr->palData;
        e2Ent->palSize = bmpPtr->palSize;
        e2Ent->wrapS = attrP->wrapS;
        e2Ent->wrapT = attrP->wrapT;
        e2Ent->flag = attrP->flag;
        e2Ent->maxLod = attrP->maxLod;
        e2Ent->bmpMaxLod = bmpPtr->maxLod;
        e2Ent->sizeX = bmpPtr->sizeX;
        e2Ent->sizeY = bmpPtr->sizeY;
        e2Ent->texId = e2Tid;
        e2Ent->fmt = bmpPtr->dataFmt;
        e2Ent->pixSize = bmpPtr->pixSize;
        e2Ent->nearF = e2Near;
        e2Ent->hasTlut = (bmpPtr->dataFmt == HSF_BMPFMT_CI_RGB565 || bmpPtr->dataFmt == HSF_BMPFMT_CI_RGB5A3 || bmpPtr->dataFmt == HSF_BMPFMT_CI_IA8);
        e2Ent->tex = texObj;
        if(e2Ent->hasTlut) {
            e2Ent->tlut = tlutObj;
        }
    }
#endif
    GXLoadTexObj(&texObj, texId);
}

static void objNull(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
    HSFTRANSFORM *transformP;
    HuVecF *prevScale;
    HuVecF *scale;
    s16 applyF;
    s16 i;
#ifndef TARGET_PC
    Mtx mtx;
#endif

    if(cancelTRXF == FALSE) {
        if(attachMotionF == FALSE) {
            transformP = &objPtr->mesh.base;
        } else {
            transformP = &objPtr->mesh.curr;
        }
        if(modelP->hsf->cenvNum == 0 || hookIdx != HU3D_MODELID_NONE) {
#ifdef TARGET_PC
            E2ApplyTrsMtx(MTXBuf[MTXIdx], MTXBuf[MTXIdx-1], transformP);
#else
            PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
            mtxRotCat(mtx, transformP->rot.x, transformP->rot.y, transformP->rot.z);
            mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
            PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
#endif
        }
        scale = &scaleBuf[MTXIdx];
        prevScale = scale-1;
        scale->x = prevScale->x*transformP->scale.x;
        scale->y = prevScale->y*transformP->scale.y;
        scale->z = prevScale->z*transformP->scale.z;
        MTXIdx++;
        applyF = TRUE;
    } else {
        cancelTRXF = FALSE;
        applyF = FALSE;
    }
    for(i=0; i<objPtr->mesh.childNum; i++) {
        E2_FETCH_CHILD(objPtr, i)
        objCall(modelP, objPtr->mesh.child[i]);
    }
    if(applyF) {
        MTXIdx--;
    }
}

static void objRoot(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
    HSFTRANSFORM *transformP;
    HuVecF *prevScale;
    HuVecF *scale;
    s16 i;
    s16 applyF;
#ifndef TARGET_PC
    Mtx mtx;
#endif

    if(cancelTRXF == FALSE) {
        if(attachMotionF == FALSE) {
            transformP = &objPtr->mesh.base;
        } else {
            transformP = &objPtr->mesh.curr;
        }
        if(modelP->hsf->cenvNum == 0 || hookIdx != HU3D_MODELID_NONE) {
#ifdef TARGET_PC
            E2ApplyTrsMtx(MTXBuf[MTXIdx], MTXBuf[MTXIdx-1], transformP);
#else
            PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
            mtxRotCat(mtx, transformP->rot.x, transformP->rot.y, transformP->rot.z);
            mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
            PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
#endif
        }
        scale = &scaleBuf[MTXIdx];
        prevScale = scale-1;
        scale->x = prevScale->x*transformP->scale.x;
        scale->y = prevScale->y*transformP->scale.y;
        scale->z = prevScale->z*transformP->scale.z;
        MTXIdx++;
        applyF = TRUE;
    } else {
        cancelTRXF = FALSE;
        applyF = FALSE;
    }
    for(i=0; i<objPtr->mesh.childNum; i++) {
        E2_FETCH_CHILD(objPtr, i)
        objCall(modelP, objPtr->mesh.child[i]);
    }
    if(applyF) {
        MTXIdx--;
    }
}

static void objJoint(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
    HSFTRANSFORM *transformP;
    HuVecF *prevScale;
    HuVecF *scale;
    s16 applyF;
    s16 i;
#ifndef TARGET_PC
    Mtx mtx;
#endif

    if(cancelTRXF == FALSE) {
        if(attachMotionF == FALSE) {
            transformP = &objPtr->mesh.base;
        } else {
            transformP = &objPtr->mesh.curr;
        }
        if(modelP->hsf->cenvNum == 0 || hookIdx != HU3D_MODELID_NONE) {
#ifdef TARGET_PC
            E2ApplyTrsMtx(MTXBuf[MTXIdx], MTXBuf[MTXIdx-1], transformP);
#else
            PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
            mtxRotCat(mtx, transformP->rot.x, transformP->rot.y, transformP->rot.z);
            mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
            PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
#endif
        }
        scale = &scaleBuf[MTXIdx];
        prevScale = scale-1;
        scale->x = prevScale->x*transformP->scale.x;
        scale->y = prevScale->y*transformP->scale.y;
        scale->z = prevScale->z*transformP->scale.z;
        MTXIdx++;
        applyF = TRUE;
    } else {
        cancelTRXF = FALSE;
        applyF = FALSE;
    }
    for(i=0; i<objPtr->mesh.childNum; i++) {
        E2_FETCH_CHILD(objPtr, i)
        objCall(modelP, objPtr->mesh.child[i]);
    }
    if(applyF) {
        MTXIdx--;
    }
}

static void objMap(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
    HSFTRANSFORM *transformP;
    HuVecF *prevScale;
    HuVecF *scale;
    s16 i;
    s16 applyF;
#ifndef TARGET_PC
    Mtx mtx;
#endif

    if(cancelTRXF == FALSE) {
        if(attachMotionF == FALSE) {
            transformP = &objPtr->mesh.base;
        } else {
            transformP = &objPtr->mesh.curr;
        }
#ifdef TARGET_PC
        E2ApplyTrsMtx(MTXBuf[MTXIdx], MTXBuf[MTXIdx-1], transformP);
#else
        PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
        mtxRotCat(mtx, transformP->rot.x, transformP->rot.y, transformP->rot.z);
        mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
        PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
#endif
        scale = &scaleBuf[MTXIdx];
        prevScale = scale-1;
        scale->x = prevScale->x*transformP->scale.x;
        scale->y = prevScale->y*transformP->scale.y;
        scale->z = prevScale->z*transformP->scale.z;
        MTXIdx++;
        applyF = TRUE;
    } else {
        cancelTRXF = FALSE;
        applyF = FALSE;
    }
    for(i=0; i<objPtr->mesh.childNum; i++) {
        E2_FETCH_CHILD(objPtr, i)
        objCall(modelP, objPtr->mesh.child[i]);
    }
    if(applyF) {
        MTXIdx--;
    }
}

static void objReplica(HU3DMODEL *modelP, HSFOBJECT *objPtr)
{
    HSFTRANSFORM *transformP;
    Mtx mtx E2_NOINIT;
#ifndef TARGET_PC
    Mtx rot;
#endif

    if(attachMotionF == 0) {
        transformP = &objPtr->mesh.base;
    } else {
        transformP = &objPtr->mesh.curr;
    }
#ifdef TARGET_PC
    E2BuildTrsMtx(mtx, &transformP->pos, &transformP->rot, &transformP->scale);
#else
    mtxRot(rot, transformP->rot.x, transformP->rot.y, transformP->rot.z);
    PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
    PSMTXConcat(rot, mtx, mtx);
    mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
#endif
    PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
    scaleBuf[MTXIdx].x = transformP->scale.x*scaleBuf[MTXIdx-1].x;
    scaleBuf[MTXIdx].y = transformP->scale.y*scaleBuf[MTXIdx-1].y;
    scaleBuf[MTXIdx].z = transformP->scale.z*scaleBuf[MTXIdx-1].z;
    MTXIdx++;
    cancelTRXF = TRUE;
#ifdef TARGET_PC
    {
        /* the flags of the copied nodes are about their own place in the tree */
        BAKEMODEL *cur = bakeCur;
        if(hookIdx == HU3D_MODELID_NONE) {
            bakeCur = NULL;
        }
        objCall(modelP, objPtr->mesh.replica);
        bakeCur = cur;
    }
#else
    objCall(modelP, objPtr->mesh.replica);
#endif
    cancelTRXF = FALSE;
    MTXIdx--;
}

#ifdef TARGET_PC
/* the lists of this draw: the object's own or a cheaper level of them (hsflod.c) */
static HSFBUFFER *E2LodSelect(HU3DDRAWOBJ *drawObj, HSFBUFFER *faceBuf)
{
    static float fovBak = -1.0f, th;
    const HSFLODLEVEL *lv;
    const HSFSKIN *skin;
    HuVecF at;
    float fov, lines;

    if(!Hu3DObjInfoP->lod) {
        return faceBuf;
    }
    /* a place of the mesh as it is posed: bones may carry it far from the model's origin */
    skin = Hu3DGpuSkinDraw(drawObj->object);
    if(skin) {
        at.x = skin->ball[0][0];
        at.y = skin->ball[0][1];
        at.z = skin->ball[0][2];
        if(skin->kind == HSFSKIN_PALETTE) { /* (RIGID: E2SkinPose has put the bone into the matrix) */
            PSMTXMultVec(skin->pal[0], &at, &at);
            if(skin->scale > 0.0f) { /* a mesh of this size looks as one of size 1 does at this distance */
                at.x /= skin->scale;
                at.y /= skin->scale;
                at.z /= skin->scale;
            }
        }
    } else {
        at = *(const HuVecF *)drawObj->object->mesh.vertex->data;
    }
    if(shadowModelDrawF == FALSE) {
        fov = Hu3DCamera[Hu3DCameraNo].fov;
        lines = Hu3DCamera[Hu3DCameraNo].viewportH * (544.0f / 480.0f);
    } else {
        fov = Hu3DShadow->fov;
        lines = Hu3DShadow->size;
    }
    if(fov != fovBak) {
        fovBak = fov;
        th = (float)(HuSin(fov*0.5)/HuCos(fov*0.5));
    }
    lv = Hu3DLodPick(Hu3DObjInfoP->lod, drawObj, &at, shadowModelDrawF != FALSE, th, lines, &Hu3DObjInfoP->lodLast[shadowModelDrawF != FALSE]);
    if(!lv) {
        return faceBuf;
    }
    DLBufStartP = lv->dl;
    DrawData = lv->draw;
    return lv->face;
}
#endif

#ifdef TARGET_PC
static void Hu3DDrawPostImpl(void)
#else
void Hu3DDrawPost(void)
#endif
{
    GXColor color;
    HU3DMODELHOOK hookFunc;
    s16 spA;
    HSFBUFFER *faceBuf;
    HU3DDRAWOBJ *drawObj;
    s16 projBit;
    s16 temp;
    s16 invF;
    s16 drawObjNo;
    s16 drawObjNextNo;
    s16 j;
    s16 i;
    float z;
    HSFFACE *facePtr;
    Mtx shadowCam;
    Mtx mtx E2_NOINIT;
    Mtx invCamera E2_NOINIT;
#ifdef TARGET_PC
    const BOOL armedF = e2PostArmed;

    e2PostArmed = FALSE; /* not for what a draw hook draws */
    E2RunReport();
#endif

    spA = 0;
    if(DrawObjIdx != 0) {
        for(i=0; i<DrawObjIdx; i++) {
            DrawObjNum[i] = i;
        }
        if(shadowModelDrawF == 0) {
            drawObjNextNo = 1;
            while (drawObjNextNo <= DrawObjIdx) {
                drawObjNextNo = drawObjNextNo * 3 + 1;
            }
            while ((drawObjNextNo /= 3) >= 1) {
                for(i = drawObjNextNo; i < DrawObjIdx; i++) {
                    temp = DrawObjNum[i];
                    z = DrawObjData[DrawObjNum[i]].z;
                    for(j=i-drawObjNextNo; j>=0;) {
                        if(DrawObjData[DrawObjNum[j]].z < z) {
                            DrawObjNum[j + drawObjNextNo] = DrawObjNum[j];
                            j -= drawObjNextNo;
                        } else {
                            break;
                        }
                    }
                    DrawObjNum[j+drawObjNextNo] = temp;
                }
            }
            for(i=0; i<DrawObjIdx-1; i++) {
                for(j=i+1; j<DrawObjIdx; j++) {
                    if(DrawObjData[DrawObjNum[i]].z != DrawObjData[DrawObjNum[j]].z) {
                        break;
                    }
                    if(DrawObjNum[j] < DrawObjNum[i]) {
                        temp = DrawObjNum[i];
                        DrawObjNum[i] = DrawObjNum[j];
                        DrawObjNum[j] = temp;
                    }
                }
            }
        }
        GXInvalidateTexAll();
        GXInvalidateVtxCache();
#ifdef TARGET_PC
        E2StateCacheReset();
        e2VtxCacheValid = TRUE;
        e2ShadowDrawBak = shadowModelDrawF;
#else
        materialBak = PTR_INVALID;
        for(i=0; i<8; i++) {
            BmpPtrBak[i] = PTR_INVALID;
        }
#endif
        GXSetCullMode(GX_CULL_BACK);
        for(drawObjNo=0; drawObjNo<DrawObjIdx; drawObjNo++) {
            drawObj = &DrawObjData[DrawObjNum[drawObjNo]];
            if(drawObj->model->attr & HU3D_ATTR_HOOKFUNC) {
#ifdef TARGET_PC
                const s32 stepF = Hu3DParticleStep(drawObj->model, &drawObj->matrix, armedF && shadowModelDrawF == FALSE);
                if(stepF == 1) {
                    continue; /* nothing to draw: nothing sent, no state touched */
                }
                if(stepF == 2 && Hu3DPartBatchAdd(drawObj->model, drawObj->matrix)) {
                    continue; /* it goes out with its neighbours */
                }
                Hu3DPartBatchOut();
                HdSettle();
                GXSetNumTevStages(1);
#endif
                GXSetColorUpdate(GX_TRUE);
                hookFunc = drawObj->model->hookFunc;
#ifdef TARGET_PC
                E2SkinModeSet(0);
                if(!Hu3DQuietHook((const void *)hookFunc)) {
                    Hu3DSettleHookPtr = (const void *)hookFunc;
                    Hu3DSettle(HU3D_SETTLE_MODELHOOK);
                    Hu3DSkinJoin(); /* game code may read any vertex buffer */
                }
#endif
#ifdef TARGET_PC
                e2TevKey = 0;
#endif
                hookFunc(drawObj->model, &drawObj->matrix);
#ifdef TARGET_PC
                E2StateCacheReset();
                E2VPReset();
                e2VtxCacheValid = TRUE;
                e2ShadowDrawBak = shadowModelDrawF;
#else
                for(i=0; i<8; i++) {
                    BmpPtrBak[i] = PTR_INVALID;
                }
                materialBak = PTR_INVALID;
#endif
#ifdef TARGET_PC
                if(shadowModelDrawF == FALSE && stepF != 2 && !Hu3DHookPlain((const void *)hookFunc)) /* (those leave it as it is) */
#else
                if(shadowModelDrawF == FALSE)
#endif
                {
                    Hu3DCameraSet(Hu3DCameraNo, Hu3DCameraMtx);
                }
            } else {
#ifdef TARGET_PC
                const u8 *runOut = E2RunCull(drawObj, armedF);
                if(runOut == e2RunAll) {
                    continue; /* nothing sent, no state touched */
                }
                Hu3DPartBatchOut();
#endif
                Hu3DObjInfoP = drawObj->object->constData;
                DLBufStartP = Hu3DObjInfoP->dlBuf;
                DrawData = Hu3DObjInfoP->drawData;
#ifdef TARGET_PC
                E2SkinPose(drawObj);
                faceBuf = E2LodSelect(drawObj, drawObj->object->mesh.face);
                if(faceBuf != drawObj->object->mesh.face) {
                    runOut = NULL; /* it numbers the full mesh's lists */
                }
                if(HdDraw(drawObj, faceBuf, runOut)) {
                    continue;
                }
                if(hdAfter) {
                    runOut = NULL; /* a list that is kept has to be called */
                }
                E2SkinSend(drawObj);
#endif
                GXLoadPosMtxImm(drawObj->matrix, GX_PNMTX0);
#ifdef TARGET_PC
                if(shadowModelDrawF == FALSE) {
                    Mtx worldMtx E2_NOINIT;
                    E2LoadNrmMtx(drawObj->matrix);
                    if(Hu3DShadowF && shadowNum && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
                        E2InvCamera(invCamera);
                        PSMTXConcat(invCamera, drawObj->matrix, worldMtx);
                        E2EnsureShadowVP();
                        PSMTXConcat(e2ShadowVP, worldMtx, mtx);
                        GXLoadTexMtxImm(mtx, GX_TEXMTX9, GX_MTX3x4);
                        invF = TRUE;
                    } else {
                        invF = FALSE;
                    }
                    if(drawObj->model->projBit != 0) {
                        if(invF == FALSE) {
                            E2InvCamera(invCamera);
                            PSMTXConcat(invCamera, drawObj->matrix, worldMtx);
                        }
                        for(i=0, projBit=1; i<HU3D_PROJ_MAX; i++, projBit<<=1) {
                            if(projBit & drawObj->model->projBit) {
                                E2EnsureProjVP(i);
                                PSMTXConcat(e2ProjVP[i], worldMtx, mtx);
                                GXLoadTexMtxImm(mtx, texMtxTbl[i+3], GX_MTX3x4);
                            }
                        }
                    }
                    if((drawObj->model->attr & HU3D_ATTR_HILITE) || (Hu3DObjInfoP->attr & HU3D_CONST_HILITE)) {
                        SetHiliteTexMtx(drawObj);
                    }
                }
                (void)shadowCam;
#else
                PSMTXInvXpose(drawObj->matrix, mtx);
                GXLoadNrmMtxImm(mtx, 0);
                if(Hu3DShadowF && shadowNum && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
                    PSMTXInverse(Hu3DCameraMtx, invCamera);
                    PSMTXConcat(invCamera, drawObj->matrix, mtx);
                    PSMTXConcat(Hu3DShadow->projMtx, Hu3DShadow->lookAtMtx, shadowCam);
                    PSMTXConcat(shadowCam, mtx, mtx);
                    GXLoadTexMtxImm(mtx, GX_TEXMTX9, GX_MTX3x4);
                    invF = TRUE;
                } else {
                    invF = FALSE;
                }
                if(drawObj->model->projBit != 0) {
                    if(invF == FALSE) {
                        PSMTXInverse(Hu3DCameraMtx, invCamera);
                    }
                    for(i=0, projBit=1; i<HU3D_PROJ_MAX; i++, projBit<<=1) {
                        if(projBit & drawObj->model->projBit) {
                            PSMTXConcat(invCamera, drawObj->matrix, mtx);
                            PSMTXConcat(Hu3DProjection[i].projMtx, Hu3DProjection[i].lookAtMtx, shadowCam);
                            PSMTXConcat(shadowCam, mtx, mtx);
                            GXLoadTexMtxImm(mtx, texMtxTbl[i+3], GX_MTX3x4);
                        }
                    }
                }
                if((drawObj->model->attr & HU3D_ATTR_HILITE) || (Hu3DObjInfoP->attr & HU3D_CONST_HILITE)) {
                    SetHiliteTexMtx(drawObj);
                }
#endif
#ifndef TARGET_PC
                faceBuf = drawObj->object->mesh.face;
#endif
                facePtr = faceBuf->data;
                drawCnt = 0;
                shadingBak = -1;
                matHookCallF = FALSE;
#ifdef TARGET_PC
                if(!e2Init) {
                    E2Init();
                }
                if(!e2VtxCacheValid || e2ShadowDrawBak != shadowModelDrawF) {
                    E2StateCacheReset();
                    e2VtxCacheValid = TRUE;
                    e2ShadowDrawBak = shadowModelDrawF;
                }
                e2Kept = FALSE;
                if(E2_OPT(E2_MATKEEP) && matKeepValid && materialBak != PTR_INVALID && shadowModelDrawF == FALSE
                    && matKeepModel == drawObj->model && matKeepObjFlags == drawObj->object->flags
                    && matKeepConstAttr == Hu3DObjInfoP->attr) {
                    e2Kept = TRUE;
                } else {
                    materialBak = PTR_INVALID;
                }
#else
                materialBak = PTR_INVALID;
                vtxModeBak = -1;
#endif
                if(shadowModelDrawF == 0) {
                    for(i=0; i<faceBuf->count;) {
#ifdef TARGET_PC
                        if(runOut && runOut[drawCnt]) {
                            drawCnt++;
                        } else
#endif
                        FaceDraw(drawObj, facePtr);
#ifdef TARGET_PC
                        HdAfterList(drawObj, drawCnt-1);
                        if(facePtr->type == 4 && !(DrawData[drawCnt - 1].flags & DL_JOINED)) {
#else
                        if(facePtr->type == 4) {
#endif
                            i++;
                            facePtr++;
                        } else {
                            i += DrawData[drawCnt - 1].polyCnt;
                            facePtr += DrawData[drawCnt - 1].polyCnt;
                        }
                    }
                    totalPolyCnt += Hu3DObjInfoP->triCnt;
                } else {
#ifdef TARGET_PC
                    if(!e2ShadowStateOk)
#endif
                    {
                    color.a = 255;
                    GXSetChanAmbColor(GX_COLOR0A0, color);
                    GXSetChanMatColor(GX_COLOR0A0, color);
                    color.a = Hu3DShadow->color.a;
                    GXSetTevColor(GX_TEVREG1, color);
                    GXSetNumChans(1);
                    GXSetZCompLoc(GX_TRUE);
                    }
                    for(i=0; i<faceBuf->count;) {
                        FaceDrawShadow(drawObj, facePtr);
#ifdef TARGET_PC
                        HdAfterList(drawObj, drawCnt-1);
                        if(facePtr->type == 4 && !(DrawData[drawCnt - 1].flags & DL_JOINED)) {
#else
                        if(facePtr->type == 4) {
#endif
                            i++;
                            facePtr++;
                        } else {
                            i += DrawData[drawCnt - 1].polyCnt;
                            facePtr += DrawData[drawCnt - 1].polyCnt;
                        }
                    }
                    totalPolyCnt += Hu3DObjInfoP->triCnt;
                }
#ifdef TARGET_PC
                HdAfterObj();
                e2EndClean = (!TL32F && !matHookCallF);
#endif
                if(TL32F != 0) {
                    for(i=GX_TEVSTAGE0; i<GX_MAX_TEVSTAGE; i++) {
                        GXSetTevSwapMode(i, GX_TEV_SWAP0, GX_TEV_SWAP0);
                    }
                    TL32F = 0;
                }
                if(matHookCallF) {
                    s16 tevStageNo;
                    GXSetNumIndStages(0);
                    for(tevStageNo=0; tevStageNo<GX_MAX_TEXCOORD; tevStageNo++) {
                        GXSetTevDirect(tevStageNo);
                        GXSetTexCoordScaleManually(tevStageNo, 0, 0, 0);
                    }
                    for(; tevStageNo<GX_MAX_TEVSTAGE; tevStageNo++) {
                        GXSetTevDirect(tevStageNo);
                    }
#ifdef TARGET_PC
                    E2StateCacheReset();
                    e2VtxCacheValid = TRUE;
                    e2ShadowDrawBak = shadowModelDrawF;
#endif
                }
#ifdef TARGET_PC
                if(!e2ShadowStateOk)
#endif
                GXSetColorUpdate(GX_TRUE);
#ifdef TARGET_PC
                e2Kept = FALSE;
                matKeepValid = (shadowModelDrawF == FALSE && matPlain && materialBak != PTR_INVALID && e2EndClean
                    && !(drawObj->model->attr & HU3D_ATTR_COLOR_NOUPDATE));
                matKeepModel = drawObj->model;
                matKeepObjFlags = drawObj->object->flags;
                matKeepConstAttr = Hu3DObjInfoP->attr;
#endif
            }
        }
    }
#ifdef TARGET_PC
    Hu3DPartBatchOut();
    E2SkinModeSet(0);
    HdSettle();
    GXSetNumTevStages(1);
    E2StateCacheReset();
#endif
}

#ifdef TARGET_PC
/* the particle systems gathered since the last thing that was drawn (hsfanim.c, MP5_PART_BATCH) */
void Hu3DPartBatchOut(void)
{
    if(Hu3DPartBatchNum() == 0) {
        return;
    }
    HdSettle();
    GXSetColorUpdate(GX_TRUE);
    E2SkinModeSet(0);
    Hu3DPartBatchDraw();
    E2StateCacheReset();
    E2VPReset();
    e2VtxCacheValid = TRUE;
    e2ShadowDrawBak = shadowModelDrawF;
}
#endif

#ifdef TARGET_PC
#include "hsfbake.inc"
#include "hsfrig.inc"
#include "hsfcrowd.inc"
static void ObjDraw(HU3DDRAWOBJ *drawObj);
#include "hsfdirect.inc"
#endif

static void ObjDraw(HU3DDRAWOBJ *drawObj)
{
    GXColor color;
    HSFBUFFER *faceBuf;
    s16 invF;
    s16 projBit;
    s16 i;

    HSFDRAWDATA *draw;
    HSFFACE *facePtr;
    Mtx shadowCam;
    Mtx mtx E2_NOINIT;
    Mtx invCamera E2_NOINIT;
#ifdef TARGET_PC
    const u8 *runOut = hdStateOnly ? NULL : E2RunCull(drawObj, e2CullArmed);

    if(runOut == e2RunAll) {
        return; /* nothing sent, no state touched */
    }
#endif

    Hu3DObjInfoP = drawObj->object->constData;
#ifdef TARGET_PC
    if(shadowModelDrawF != FALSE && !(Hu3DObjInfoP->attr & HU3D_CONST_SHADOW) && DRAWLESS(4)) {
        return; /* FaceDrawShadow would leave out every list of it */
    }
#endif
    DLBufStartP = Hu3DObjInfoP->dlBuf;
    DrawData = Hu3DObjInfoP->drawData;
#ifdef TARGET_PC
    faceBuf = drawObj->object->mesh.face;
    if(hdStateOnly) {
        DLBufStartP = hdLastDl;
        DrawData = hdLastData;
    } else {
        E2SkinPose(drawObj);
        faceBuf = E2LodSelect(drawObj, faceBuf);
        if(faceBuf != drawObj->object->mesh.face) {
            runOut = NULL; /* it numbers the full mesh's lists */
        }
        if(HdDraw(drawObj, faceBuf, runOut)) {
            return;
        }
        if(hdAfter) {
            runOut = NULL; /* a list that is kept has to be called */
        }
        E2SkinSend(drawObj);
    }
#endif
    GXLoadPosMtxImm(drawObj->matrix, GX_PNMTX0);
#ifdef TARGET_PC
    if(shadowModelDrawF == FALSE) {
        Mtx worldMtx E2_NOINIT;
        E2LoadNrmMtx(drawObj->matrix);
        if(Hu3DShadowF != FALSE && shadowNum != 0 && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
            E2InvCamera(invCamera);
            PSMTXConcat(invCamera, drawObj->matrix, worldMtx);
            E2EnsureShadowVP();
            PSMTXConcat(e2ShadowVP, worldMtx, mtx);
            GXLoadTexMtxImm(mtx, GX_TEXMTX9, GX_MTX3x4);
            invF = TRUE;
        } else {
            invF = FALSE;
        }
        if(drawObj->model->projBit != 0) {
            if(invF == FALSE) {
                E2InvCamera(invCamera);
                PSMTXConcat(invCamera, drawObj->matrix, worldMtx);
            }
            for(i=0, projBit=1; i<HU3D_PROJ_MAX; i++, projBit<<=1) {
                if(projBit & drawObj->model->projBit) {
                    E2EnsureProjVP(i);
                    PSMTXConcat(e2ProjVP[i], worldMtx, mtx);
                    GXLoadTexMtxImm(mtx, texMtxTbl[i+3], GX_MTX3x4);
                }
            }
        }
        if((drawObj->model->attr & HU3D_ATTR_HILITE) || (Hu3DObjInfoP->attr & HU3D_CONST_HILITE)) {
            SetHiliteTexMtx(drawObj);
        }
    }
    (void)shadowCam;
#else
    PSMTXInvXpose(drawObj->matrix, mtx);
    GXLoadNrmMtxImm(mtx, 0);
    GXInvalidateVtxCache();
    if(Hu3DShadowF != FALSE && shadowNum != 0 && (Hu3DObjInfoP->attr & HU3D_CONST_SHADOW_MAP)) {
        PSMTXInverse(Hu3DCameraMtx, invCamera);
        PSMTXConcat(invCamera, drawObj->matrix, mtx);
        PSMTXConcat(Hu3DShadow->projMtx, Hu3DShadow->lookAtMtx, shadowCam);
        PSMTXConcat(shadowCam, mtx, mtx);
        GXLoadTexMtxImm(mtx, GX_TEXMTX9, GX_MTX3x4);
        invF = TRUE;
    } else {
        invF = FALSE;
    }
    if(drawObj->model->projBit != 0) {
        if(invF == FALSE) {
            PSMTXInverse(Hu3DCameraMtx, invCamera);
        }
        for(i=0, projBit=1; i<HU3D_PROJ_MAX; i++, projBit<<=1) {
            if(projBit & drawObj->model->projBit) {
                PSMTXConcat(invCamera, drawObj->matrix, mtx);
                PSMTXConcat(Hu3DProjection[i].projMtx, Hu3DProjection[i].lookAtMtx, shadowCam);
                PSMTXConcat(shadowCam, mtx, mtx);
                GXLoadTexMtxImm(mtx, texMtxTbl[i+3], GX_MTX3x4);
            }
        }
    }
    if((drawObj->model->attr & HU3D_ATTR_HILITE) || (Hu3DObjInfoP->attr & HU3D_CONST_HILITE)) {
        SetHiliteTexMtx(drawObj);
    }
#endif
#ifndef TARGET_PC
    faceBuf = drawObj->object->mesh.face;
#endif
    facePtr = faceBuf->data;
    drawCnt = 0;
    shadingBak = -1;
    matHookCallF = FALSE;
#ifdef TARGET_PC
    if(!e2Init) {
        E2Init();
    }
    if(!e2VtxCacheValid || e2ShadowDrawBak != shadowModelDrawF) {
        E2StateCacheReset();
        e2VtxCacheValid = TRUE;
        e2ShadowDrawBak = shadowModelDrawF;
    }
    Hu3DE2Stats[6]++;
    e2Kept = FALSE;
    if(E2_OPT(E2_MATKEEP) && matKeepValid && materialBak != PTR_INVALID && shadowModelDrawF == FALSE
        && matKeepModel == drawObj->model && matKeepObjFlags == drawObj->object->flags
        && matKeepConstAttr == Hu3DObjInfoP->attr) {
        e2Kept = TRUE;
    } else {
        materialBak = (HSFMATERIAL*) -1;
    }
#else
    vtxModeBak = -1;
    materialBak = (HSFMATERIAL*) -1;
#endif
#ifdef TARGET_PC
    if(hdStateOnly) {
        drawCnt = hdLastDraw;
        FaceDraw(drawObj, hdStateOnly);
    } else
#endif
    if(shadowModelDrawF == FALSE) {
        for(i = 0; i < faceBuf->count;) {
#ifdef TARGET_PC
            if(runOut && runOut[drawCnt]) {
                drawCnt++;
            } else
#endif
            FaceDraw(drawObj, facePtr);
#ifdef TARGET_PC
            HdAfterList(drawObj, drawCnt-1);
            if(facePtr->type == 4 && !(DrawData[drawCnt - 1].flags & DL_JOINED)) {
#else
            if(facePtr->type == 4) {
#endif
                i++;
                facePtr++;
            } else {
                draw = &DrawData[drawCnt - 1];
                i += draw->polyCnt;
                facePtr += draw->polyCnt;
            }
        }
        totalPolyCnt += Hu3DObjInfoP->triCnt;
    } else {
#ifdef TARGET_PC
        if(!e2ShadowStateOk)
#endif
        {
        color.a = 255;
        GXSetChanAmbColor(GX_COLOR0A0, color);
        GXSetChanMatColor(GX_COLOR0A0, color);
        color.a = Hu3DShadow->color.a;
        GXSetTevColor(GX_TEVREG1, color);
        GXSetNumChans(1);
        GXSetZCompLoc(GX_TRUE);
        }
        for(i=0; i<faceBuf->count;) {
            FaceDrawShadow(drawObj, facePtr);
#ifdef TARGET_PC
            HdAfterList(drawObj, drawCnt-1);
            if(facePtr->type == 4 && !(DrawData[drawCnt - 1].flags & DL_JOINED)) {
#else
            if(facePtr->type == 4) {
#endif
                i++;
                facePtr++;
            } else {
                i += DrawData[drawCnt - 1].polyCnt;
                facePtr += DrawData[drawCnt - 1].polyCnt;
            }
        }
        totalPolyCnt += Hu3DObjInfoP->triCnt;
    }
#ifdef TARGET_PC
    HdAfterObj();
    e2EndClean = (!TL32F && !matHookCallF);
#endif
    if(TL32F != 0) {
        for(i = GX_TEVSTAGE0; i < GX_MAX_TEVSTAGE; i++) {
            GXSetTevSwapMode(i, GX_TEV_SWAP0, GX_TEV_SWAP0);
        }
        TL32F = 0;
    }
    if(matHookCallF) {
        s16 tevStageNo;
        GXSetNumIndStages(0);
        for(tevStageNo=0; tevStageNo<GX_MAX_TEXCOORD; tevStageNo++) {
            GXSetTevDirect(tevStageNo);
            GXSetTexCoordScaleManually(tevStageNo, 0, 0, 0);
        }
        for(; tevStageNo<GX_MAX_TEVSTAGE; tevStageNo++) {
            GXSetTevDirect(tevStageNo);
        }
#ifdef TARGET_PC
        E2StateCacheReset();
        e2VtxCacheValid = TRUE;
        e2ShadowDrawBak = shadowModelDrawF;
#endif
    }
#ifdef TARGET_PC
    if(!e2ShadowStateOk)
#endif
    GXSetColorUpdate(GX_TRUE);
#ifdef TARGET_PC
    e2Kept = FALSE;
    matKeepValid = (shadowModelDrawF == FALSE && matPlain && materialBak != PTR_INVALID && e2EndClean
        && !(drawObj->model->attr & HU3D_ATTR_COLOR_NOUPDATE));
    matKeepModel = drawObj->model;
    matKeepObjFlags = drawObj->object->flags;
    matKeepConstAttr = Hu3DObjInfoP->attr;
#endif
}

void MakeDisplayList(HU3DMODELID modelId, u32 no)
{
    HSFDATA *hsf;
    HU3DMODEL *modelP;

    hsf = Hu3DData[modelId].hsf;
    modelP = &Hu3DData[modelId];
    curModelID = modelId;
    mallocNo = no;
    faceNumBuf = HuMemDirectMallocNum(HEAP_MODEL, 0x800 * sizeof(u16), mallocNo);
    MDObjCall(hsf, hsf->root);
    HuMemDirectFree(faceNumBuf);
    if(modelP->attr & HU3D_ATTR_SHADOW) {
        shadowNum++;
    }
}

static void MDObjCall(HSFDATA *hsf, HSFOBJECT *objPtr) {
    s16 i;

    switch (objPtr->type) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
            for(i=0; i<objPtr->mesh.childNum; i++) {
                MDObjCall(hsf, objPtr->mesh.child[i]);
            }
            break;
        case 2:
            MDObjMesh(hsf, objPtr);
            break;
    }
}

#ifdef TARGET_PC
/* Every triangle strip has a list of its own (a character: 40 to 60 calls a picture for 2 or 3 materials).  Entries that follow one
 * another with the same material are drawn with nothing but the list call between them, and their lists follow one another in dlBuf
 * (each padded to 32 bytes with GX no-ops): one entry and one call for all of them. */
static float MDBoxDiag2(const HuVecF *mn, const HuVecF *mx)
{
    float x = mx->x - mn->x, y = mx->y - mn->y, z = mx->z - mn->z;
    return x*x + y*y + z*z;
}

static void MDJoinLists(HSFOBJECT *objPtr)
{
    HSFFACE *facePtr = objPtr->mesh.face->data;
    HSFCONSTDATA *info = Hu3DObjInfoP;
    const BOOL boxF = info->e2RunBox != NULL; /* its lists are left out one entry at a time: a joined entry must stay small */
    HuVecF mnAll = { 1e30f, 1e30f, 1e30f }, mxAll = { -1e30f, -1e30f, -1e30f };
    HuVecF mn = mnAll, mx = mxAll;
    s32 left = objPtr->mesh.face->count;
    s32 num = drawCnt;
    s32 out = -1;
    s32 no;
    s32 mat = -1;
    float limit2 = 0.0f;

    if(boxF && (!objPtr->mesh.vertex || !objPtr->mesh.vertex->data || info->e2RunNum != num)) {
        return;
    }
    /* the entries must account for exactly the faces the draw loops walk; anything unexpected keeps the lists as they are */
    for(no=0; no<num && left>0; no++) {
        s32 faces = (facePtr->type == 4) ? 1 : DrawData[no].polyCnt;
        if(faces < 1 || faces > left || DrawData[no].dlSize <= 0) {
            return;
        }
        if(boxF && !E2RunVerts(objPtr, facePtr, &DrawData[no], &mnAll, &mxAll)) {
            return;
        }
        facePtr += faces;
        left -= faces;
    }
    if(no != num || left != 0) {
        return;
    }
    if(boxF) {
        float part = PortCfgInt("MP5_FACECHUNK", 15) * 0.01f;
        limit2 = MDBoxDiag2(&mnAll, &mxAll) * part * part;
    }
    facePtr = objPtr->mesh.face->data;
    for(no=0; no<num; no++) {
        HSFDRAWDATA d = DrawData[no];
        s32 faces = (facePtr->type == 4) ? 1 : d.polyCnt;
        s32 matNew = facePtr->mat & 0xFFF;
        HSFDRAWDATA *o = &DrawData[out < 0 ? 0 : out];
        HuVecF mnNew = { 1e30f, 1e30f, 1e30f }, mxNew = { -1e30f, -1e30f, -1e30f };
        BOOL joinF = out >= 0 && matNew == mat && o->dlOfs + o->dlSize == d.dlOfs && ((o->flags ^ d.flags) & ~DL_JOINED) == 0
            && o->polyCnt + faces <= 0xFFFF;

        if(boxF) {
            E2RunVerts(objPtr, facePtr, &d, &mnNew, &mxNew);
            if(joinF) {
                HuVecF mnSum = mn, mxSum = mx;
                E2BoxAdd(&mnSum, &mxSum, &mnNew);
                E2BoxAdd(&mnSum, &mxSum, &mxNew);
                joinF = MDBoxDiag2(&mnSum, &mxSum) <= limit2;
                if(joinF) {
                    mn = mnSum;
                    mx = mxSum;
                }
            }
        }
        if(joinF) {
            o->dlSize += d.dlSize;
            o->polyCnt += faces;
        } else {
            out++;
            d.flags |= DL_JOINED;
            d.polyCnt = faces;
            DrawData[out] = d;
            mat = matNew;
            mn = mnNew;
            mx = mxNew;
        }
        facePtr += faces;
    }
    if(boxF) {
        info->e2RunNum = out + 1; /* the boxes are made at the first draw, one an entry */
    }
}
#endif

static void MDObjMesh(HSFDATA *hsf, HSFOBJECT *objPtr)
{
    HSFBUFFER *faceBuf;
    HSFFACE *facePtr;
    s16 i;

    faceBuf = objPtr->mesh.face;
    DLFirstF = FALSE;
    drawCnt = matChgCnt = triCnt = quadCnt = 0;
    faceNumBuf[0] = 0;
    materialBak = PTR_INVALID;
#ifdef TARGET_PC
    E2_INVALIDATE();
#endif
    polyTypeBak = 255;
    DLTotalNum = 0;
    facePtr = faceBuf->data;
    for(i=0; i<faceBuf->count; i++, facePtr++) {
        MDFaceCnt(objPtr, facePtr);
    }
    DLTotalNum = (DLTotalNum + 0x40) & ~0x1F;
    Hu3DObjInfoP = ObjConstantMake(objPtr, mallocNo);
    Hu3DObjInfoP->triCnt = triCnt;
    Hu3DObjInfoP->drawData = DrawData = HuMemDirectMallocNum(HEAP_MODEL, matChgCnt * sizeof(HSFDRAWDATA), mallocNo);
    memset(DrawData, 0, matChgCnt * sizeof(HSFDRAWDATA));
#ifdef TARGET_PC
    if(hsf->cenvNum == 0 && matChgCnt != 0 && matChgCnt < E2RUN_MAX && PortCfgInt("MP5_FACECULL", 1)) {
        Hu3DObjInfoP->e2RunBox = HuMemDirectMallocNum(HEAP_MODEL, (matChgCnt + 1) * 6 * sizeof(float), mallocNo);
        Hu3DObjInfoP->e2RunNum = matChgCnt;
    }
#endif
    DLBufP = DLBufStartP = HuMemDirectMallocNum(HEAP_MODEL, DLTotalNum, mallocNo);
    DCInvalidateRange(DLBufStartP, DLTotalNum);
    DLFirstF = FALSE;
    materialBak = PTR_INVALID;
#ifdef TARGET_PC
    E2_INVALIDATE();
#endif
    polyTypeBak = 255;
    totalSize = drawCnt = 0;
    facePtr = faceBuf->data;
    if(objPtr->flags & HSF_MATERIAL_SHADOW) {
        Hu3DObjInfoP->attr |= HU3D_CONST_SHADOW;
        Hu3DModelAttrSet(curModelID, HU3D_ATTR_SHADOW);
    }
    if(objPtr->flags & HSF_MATERIAL_SHADOWMAP) {
        Hu3DObjInfoP->attr |= HU3D_CONST_SHADOW_MAP;
    }
    if(objPtr->flags & (HSF_MATERIAL_ADDCOL|HSF_MATERIAL_INVCOL)) {
        Hu3DObjInfoP->attr |= HU3D_CONST_ALTBLEND;
    }
    if(objPtr->flags & HSF_MATERIAL_HILITE) {
        Hu3DObjInfoP->attr |= HU3D_CONST_HILITE;
    }
    if(objPtr->flags & HSF_MATERIAL_MATHOOK) {
        Hu3DObjInfoP->attr |= HU3D_CONST_MATHOOK;
    }
    if(objPtr->flags & HSF_MATERIAL_REFLECTMODEL) {
        Hu3DObjInfoP->attr |= HU3D_CONST_REFLECTMODEL;
    }
    for(i=0; i<faceBuf->count; i++, facePtr++) {
        MDFaceDraw(objPtr, facePtr);
    }
    Hu3DObjInfoP->dlBuf = DLBufStartP;
    if(DLTotalNum < totalSize) {
        OSReport("DLBuf Over >>>>>>>>>>>>>");
        OSReport("%x:%x:%x\n", Hu3DObjInfoP->dlBuf, totalSize, DLTotalNum);
    }
#ifdef TARGET_PC
    Hu3DGpuSkinMake(hsf, objPtr, Hu3DObjInfoP, mallocNo);
    if(DRAWLESS(1)) { /* after the GPU skin, which rewrites the lists one primitive at a time */
        MDJoinLists(objPtr);
    }
    Hu3DObjInfoP->lod = Hu3DLodMake(hsf, objPtr, Hu3DObjInfoP, Hu3DGpuSkinWide(Hu3DObjInfoP));
#endif
    for(i = 0; i < objPtr->mesh.childNum; i++) {
        MDObjCall(hsf, objPtr->mesh.child[i]);
    }
}

HSFCONSTDATA *ObjConstantMake(HSFOBJECT *object, u32 no)
{
    HSFCONSTDATA *constDataP;

    constDataP = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HSFCONSTDATA), no);
    object->constData = constDataP;
    constDataP->attr = HU3D_CONST_NONE;
    constDataP->hookMdlId = HU3D_MODELID_NONE;
    constDataP->hiliteMap = NULL;
#ifdef TARGET_PC
    constDataP->e2BoundsOk = 0;
    constDataP->bakeF = 0;
    constDataP->e2RunOk = 0;
    constDataP->e2RunChurn = 0;
    constDataP->e2RunNum = 0;
    constDataP->e2RunGen = 0;
    constDataP->e2RunVtx = NULL;
    constDataP->e2RunBox = NULL;
    constDataP->skin = NULL;
    constDataP->lod = NULL;
    constDataP->lodLast[0] = constDataP->lodLast[1] = 0;
#endif
    return constDataP;
}

#define VTX_COLOR(obj, idx) (&((GXColor *) obj->mesh.color->data)[idx])
static void MDFaceDraw(HSFOBJECT *objPtr, HSFFACE *face)
{
    HSFMATERIAL *matP;
    HSFFACEINDEX *stripPtr;
    s16 nbtAttrIdx;
    s16 i;
    s16 nbtAttr;
    s32 colorIdx;
    u32 dlSize;
    BOOL stF;

    nbtAttrIdx = -1;
    matP = &objPtr->mesh.material[face->mat & 0xFFF];
    if(matP != materialBak || polyTypeBak != (face->type & 7) || (face->type & 7) == 4) {
        polyTypeBak = face->type & 7;
        materialBak = matP;
        DrawData[drawCnt].dlOfs = (u32) DLBufP - (u32) DLBufStartP;
        GXBeginDisplayList(DLBufP, 0x20000);
        GXResetWriteGatherPipe();
        if(matP->attrNum == 0) {
            stF = FALSE;
        } else {
            stF = TRUE;
            for(i=0; i<matP->attrNum; i++) {
                if(objPtr->mesh.attribute[matP->attr[i]].nbtTpLvl != 0.0) {
                    Hu3DObjInfoP->attr |= HU3D_CONST_KCOLOR_XLU;
                    DrawData[drawCnt].flags |= 2;
                    nbtAttrIdx = i;
                }
            }
            if(nbtAttrIdx != -1 && nbtAttrIdx != 0) {
                nbtAttr = matP->attr[nbtAttrIdx];
                for(i=matP->attrNum-2; i>=0; i--) {
                    if(i != nbtAttrIdx) {
                        matP->attr[i+1] = matP->attr[i];
                    }
                }
                matP->attr[0] = nbtAttr;
            }
        }
        if(matP->invAlpha != 0.0 || (matP->pass & 0xF)) {
            Hu3DObjInfoP->attr |= HU3D_CONST_XLU;
        }
        if(matP->flags & (HSF_MATERIAL_ADDCOL|HSF_MATERIAL_INVCOL)) {
            Hu3DObjInfoP->attr |= HU3D_CONST_ALTBLEND;
        }
        if(matP->flags & HSF_MATERIAL_MATHOOK) {
            Hu3DObjInfoP->attr |= HU3D_CONST_MATHOOK;
        }
        if(matP->refAlpha != 0.0) {
            Hu3DObjInfoP->attr |= HU3D_CONST_REFLECT;
        }
        if(matP->flags & HSF_MATERIAL_HILITE) {
            Hu3DObjInfoP->attr |= HU3D_CONST_HILITE;
        }
        if(matP->flags & HSF_MATERIAL_NEAR) {
            Hu3DObjInfoP->attr |= HU3D_CONST_NEAR;
        }
        if(matP->flags & HSF_MATERIAL_REFLECTMODEL) {
            Hu3DObjInfoP->attr |= HU3D_CONST_REFLECTMODEL;
        }
        faceCnt = 0;
        switch (face->type & HSF_FACE_MASK) {
            case 0:
            case 1:
                break;
            case HSF_FACE_TRI:
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, faceNumBuf[drawCnt]);
                for(i = 0; i < faceNumBuf[drawCnt] / 3; i++, face++) {
                    GXPosition1x16(face->index[0].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[0].normal);
                    } else {
                        MakeCalcNBT(objPtr, face, 0, 1);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[0].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(face->index[0].st);
                    }
                    GXPosition1x16(face->index[2].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[2].normal);
                    } else {
                        MakeNBT(objPtr, face, 2, 0);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[2].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(face->index[2].st);
                    }
                    GXPosition1x16(face->index[1].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[1].normal);
                    } else {
                        MakeNBT(objPtr, face, 1, 2);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[1].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(face->index[1].st);
                    }
                }
                faceCnt = faceNumBuf[drawCnt] / 3;
                break;
            case HSF_FACE_QUAD:
                GXBegin(GX_QUADS, GX_VTXFMT0, faceNumBuf[drawCnt]);
                for(i = 0; i < faceNumBuf[drawCnt] / 4; i++, face++) {
                    GXPosition1x16(face->index[0].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[0].normal);
                    } else {
                        MakeCalcNBT(objPtr, face, 0, 1);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[0].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(face->index[0].st);
                    }
                    GXPosition1x16(face->index[2].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[2].normal);
                    } else {
                        MakeNBT(objPtr, face, 2, 0);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[2].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(face->index[2].st);
                    }
                    GXPosition1x16(face->index[3].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[3].normal);
                    } else {
                        MakeNBT(objPtr, face, 3, 2);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[3].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXPosition1x16(face->index[3].st);
                    }
                    GXPosition1x16(face->index[1].vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(face->index[1].normal);
                    } else {
                        MakeNBT(objPtr, face, 1, 3);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = face->index[1].color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(face->index[1].st);
                    }
                }
                faceCnt = faceNumBuf[drawCnt] / 4;
                break;
            case HSF_FACE_TRISTRIP:
                GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, faceNumBuf[drawCnt]);
                GXPosition1x16(face->index[0].vertex);
                if(nbtAttrIdx == -1) {
                    GXNormal1x16(face->index[0].normal);
                } else {
                    MakeCalcNBT(objPtr, face, 0, 1);
                }
                if(matP->vtxMode == 5) {
                    colorIdx = face->index[0].color;
                    GXColor1x16(colorIdx);
                    if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                        Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                    }
                }
                if(stF) {
                    GXTexCoord1x16(face->index[0].st);
                }
                GXPosition1x16(face->index[2].vertex);
                if(nbtAttrIdx == -1) {
                    GXNormal1x16(face->index[2].normal);
                } else {
                    MakeNBT(objPtr, face, 2, 0);
                }
                if(matP->vtxMode == 5) {
                    colorIdx = face->index[2].color;
                    GXColor1x16(colorIdx);
                    if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                        Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                    }
                }
                if(stF) {
                    GXTexCoord1x16(face->index[2].st);
                }
                GXPosition1x16(face->index[1].vertex);
                if(nbtAttrIdx == -1) {
                    GXNormal1x16(face->index[1].normal);
                } else {
                    MakeNBT(objPtr, face, 1, 2);
                }
                if(matP->vtxMode == 5) {
                    colorIdx = face->index[1].color;
                    GXColor1x16(colorIdx);
                    if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                        Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                    }
                }
                if(stF) {
                    GXTexCoord1x16(face->index[1].st);
                }
                stripPtr = face->strip.data;
                for(i = 0; i < face->strip.count; i++, stripPtr++) {
                    GXPosition1x16(stripPtr->vertex);
                    if(nbtAttrIdx == -1) {
                        GXNormal1x16(stripPtr->normal);
                    } else {
                        MakeCalcNBT(objPtr, face, 0, 1);
                    }
                    if(matP->vtxMode == 5) {
                        colorIdx = stripPtr->color;
                        GXColor1x16(colorIdx);
                        if(VTX_COLOR(objPtr, colorIdx)->a != 255) {
                            Hu3DObjInfoP->attr |= HU3D_CONST_XLUVERTEX|HU3D_CONST_XLU;
                        }
                    }
                    if(stF) {
                        GXTexCoord1x16(stripPtr->st);
                    }
                }
                faceCnt = face->strip.count + 1;
                break;
        }
        dlSize = GXEndDisplayList();
        DrawData[drawCnt].dlSize = dlSize;
        DrawData[drawCnt].polyCnt = faceCnt;
        totalSize += dlSize;
        drawCnt++;
        DLBufP = (u8 *) DLBufP + dlSize;
    }
}

#undef VTX_COLOR

static s32 MakeCalcNBT(HSFOBJECT *objPtr, HSFFACE *face, s16 endVtx, s16 startVtx) {
    HuVecF NBT;
    HuVecF *vertex;
    HuVecF *normal;
    HSFS8VEC *s8Normal;
    s16 endVtxIdx;
    s16 startVtxIdx;
    s16 normalIdx;

#ifdef TARGET_PC
    if(objPtr->mesh.cenvNum != 0) {
        Hu3DSkinJoin(); /* reads skinned vertices and normals */
    }
#endif
    vertex = objPtr->mesh.vertex->data;
    normalIdx = face->index[endVtx].normal;
    endVtxIdx = face->index[endVtx].vertex;
    startVtxIdx = face->index[startVtx].vertex;
    if(objPtr->mesh.cenvNum != 0) {
        normal = objPtr->mesh.normal->data;
        NBT.x = normal[normalIdx].x;
        NBT.y = normal[normalIdx].y;
        NBT.z = normal[normalIdx].z;
    } else {
        s8Normal = objPtr->mesh.normal->data;
        NBT.x = s8Normal[normalIdx].x;
        NBT.y = s8Normal[normalIdx].y;
        NBT.z = s8Normal[normalIdx].z;
        VECNormalize(&NBT, &NBT);
    }
    NBTB.x = vertex[endVtxIdx].x - vertex[startVtxIdx].x;
    NBTB.y = vertex[endVtxIdx].y - vertex[startVtxIdx].y;
    NBTB.z = vertex[endVtxIdx].z - vertex[startVtxIdx].z;
    VECNormalize(&NBTB, &NBTB);
    VECCrossProduct(&NBTB, &NBT, &NBTT);
    GXPosition3s16(NBT.x * 256.0f, NBT.y * 256.0f, NBT.z * 256.0f);
    GXPosition3s16(NBTB.x * 256.0f, NBTB.y * 256.0f, NBTB.z * 256.0f);
    GXPosition3s16(NBTT.x * 256.0f, NBTT.y * 256.0f, NBTT.z * 256.0f);
}

static s32 MakeNBT(HSFOBJECT *objPtr, HSFFACE *face, s16 endVtx, s16 startVtx) {
    HuVecF NBT;
    HuVecF *vertex;
    HuVecF *normal;
    HSFS8VEC *s8Normal;
    s16 normalIdx;

#ifdef TARGET_PC
    if(objPtr->mesh.cenvNum != 0) {
        Hu3DSkinJoin();
    }
#endif
    vertex = objPtr->mesh.vertex->data;
    normalIdx = face->index[endVtx].normal;
    if(objPtr->mesh.cenvNum != 0) {
        normal = objPtr->mesh.normal->data;
        NBT.x = normal[normalIdx].x;
        NBT.y = normal[normalIdx].y;
        NBT.z = normal[normalIdx].z;
    } else {
        s8Normal = objPtr->mesh.normal->data;
        NBT.x = s8Normal[normalIdx].x;
        NBT.y = s8Normal[normalIdx].y;
        NBT.z = s8Normal[normalIdx].z;
        VECNormalize(&NBT, &NBT);
    }
    GXPosition3s16(NBT.x * 256.0f, NBT.y * 256.0f, NBT.z * 256.0f);
    GXPosition3s16(NBTB.x * 256.0f, NBTB.y * 256.0f, NBTB.z * 256.0f);
    GXPosition3s16(NBTT.x * 256.0f, NBTT.y * 256.0f, NBTT.z * 256.0f);
}

static void MDFaceCnt(HSFOBJECT *objPtr, HSFFACE *face) {
    HSFMATERIAL *matP;
    s16 i;

    matP = &objPtr->mesh.material[face->mat & 0xFFF];
    if(matP != materialBak || (polyTypeBak != face->type & 7) || (face->type & 7) == 4) {
        polySize = 4;
        polyTypeBak = face->type & 7;
        materialBak = matP;
        matChgCnt++;
        if(DLFirstF) {
            drawCnt++;
            faceNumBuf[drawCnt] = 0;
            DLTotalNum = ((DLTotalNum + 0x20) & ~0x1F) + 0x20;
        } else {
            DLFirstF = TRUE;
        }
        if(matP->attrNum != 0) {
            polySize += 2;
            for(i=0; i<matP->attrNum; i++) {
                if(objPtr->mesh.attribute[matP->attr[i]].nbtTpLvl != 0.0) {
                    polySize += 0x12;
                }
            }
        }
        if(matP->vtxMode == 5) {
            polySize += 2;
        }
    }
    switch (face->type & 7) {
        case 0:
            OSReport("Error\n");
            break;
        case 1:
            OSReport("Error\n");
            break;
        case 2:
            triCnt++;
            faceNumBuf[drawCnt] += 3;
            DLTotalNum += polySize * 3;
            break;
        case 3:
            triCnt += 2;
            quadCnt++;
            faceNumBuf[drawCnt] += 4;
            DLTotalNum += polySize * 4;
            break;
        case 4:
            triCnt += face->strip.count;
            faceNumBuf[drawCnt] += face->strip.count + 3;
            DLTotalNum += polySize * 3;
            DLTotalNum += polySize * face->strip.count;
            break;
        default:
            OSReport("Error\n");
            break;
    }
}

void mtxTransCat(Mtx mtx, float x, float y, float z)
{
    if(x != 0.0f || y != 0.0f || z != 0.0f) {
        mtx[0][3] += x;
        mtx[1][3] += y;
        mtx[2][3] += z;
    }
}

void mtxRotCat(Mtx mtx, float x, float y, float z)
{
    Mtx temp E2_NOINIT;

    if(x != 0.0f) {
        PSMTXRotRad(temp, 'X', MTXDegToRad(x));
        PSMTXConcat(temp, mtx, mtx);
    }
    if(y != 0.0f) {
        PSMTXRotRad(temp, 'Y', MTXDegToRad(y));
        PSMTXConcat(temp, mtx, mtx);
    }
    if(z != 0.0f) {
        PSMTXRotRad(temp, 'Z', MTXDegToRad(z));
        PSMTXConcat(temp, mtx, mtx);
    }
}

void mtxRot(Mtx mtx, float x, float y, float z)
{
    Mtx rotY E2_NOINIT;
    Mtx rotZ E2_NOINIT;

    if(x != 0.0f) {
        PSMTXRotRad(mtx, 'X', MTXDegToRad(x));
    } else {
        PSMTXIdentity(mtx);
    }
    if(y != 0.0f) {
        PSMTXRotRad(rotY, 'Y', MTXDegToRad(y));
        PSMTXConcat(rotY, mtx, mtx);
    }
    if(z != 0.0f) {
        PSMTXRotRad(rotZ, 'Z', MTXDegToRad(z));
        PSMTXConcat(rotZ, mtx, mtx);
    }
}

void mtxScaleCat(Mtx mtx, float x, float y, float z)
{
    mtx[0][0] *= x;
    mtx[1][0] *= x;
    mtx[2][0] *= x;
    mtx[0][1] *= y;
    mtx[1][1] *= y;
    mtx[2][1] *= y;
    mtx[0][2] *= z;
    mtx[1][2] *= z;
    mtx[2][2] *= z;
}

s16 HmfInverseMtxF3X3(Mtx src, Mtx dst)
{
    float detA;
    float detB;
    float detC;
    float det;

    detA = src[1][1] * src[2][2] - src[2][1] * src[1][2];
    detB = src[2][1] * src[0][2] - src[0][1] * src[2][2];
    detC = src[0][1] * src[1][2] - src[1][1] * src[0][2];
    det = src[0][0] * detA + src[1][0] * detB + src[2][0] * detC;
    if(det == 0.0f) {
        return FALSE;
    }
    det = 1.0f / det;
    dst[0][0] = detA * det;
    dst[0][1] = detB * det;
    dst[0][2] = detC * det;
    dst[1][0] = det * (src[2][0] * src[1][2] - src[1][0] * src[2][2]);
    dst[2][0] = det * (src[1][0] * src[2][1] - src[2][0] * src[1][1]);
    dst[1][1] = det * (src[0][0] * src[2][2] - src[2][0] * src[0][2]);
    dst[2][1] = det * (src[2][0] * src[0][1] - src[0][0] * src[2][1]);
    dst[1][2] = det * (src[1][0] * src[0][2] - src[0][0] * src[1][2]);
    dst[2][2] = det * (src[0][0] * src[1][1] - src[1][0] * src[0][1]);
    dst[0][3] = dst[1][3] = dst[2][3] = 0.0f;
    return TRUE;
}

static void SetDefLightColor(GXLightObj *lightObj, u8 colorR, u8 colorG, u8 colorB, u8 ambR, u8 ambG, u8 ambB, u8 matR, u8 matG, u8 matB)
{
    GXColor color;

    color.r = colorR;
    color.g = colorG;
    color.b = colorB;
    color.a = 255;
    GXInitLightColor(lightObj, color);
    GXLoadLightObjImm(lightObj, GX_LIGHT0);
    color.r = ambR;
    color.g = ambG;
    color.b = ambB;
    GXSetChanAmbColor(GX_COLOR0A0, color);
    color.r = matR;
    color.g = matG;
    color.b = matB;
    GXSetChanMatColor(GX_COLOR0A0, color);
}

void SetDefLight(HuVecF *pos, HuVecF *dir, u8 colorR, u8 colorG, u8 colorB, u8 ambR, u8 ambG, u8 ambB, u8 matR, u8 matG, u8 matB)
{
    GXLightObj lightObj;

    GXInitLightAttn(&lightObj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightSpot(&lightObj, 20.0f, GX_SP_COS);
    GXInitLightPos(&lightObj, pos->x, pos->y, pos->z);
    GXInitLightDir(&lightObj, dir->x, dir->y, dir->z);
    SetDefLightColor(&lightObj, colorR, colorG, colorB, ambR, ambG, ambB, matR, matG, matB);
}

void Hu3DModelObjPosGet(HU3DMODELID modelId, const char *objName, HuVecF *pos)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(modelId, objName, mtx);
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
    if(PGFinishF == 0) {
        OSReport("Error: Not Found %s for ObjPosGet\n", objName);
        pos->x = pos->y = pos->z = 0.0f;
    }
}

void Hu3DModelObjMtxGet(HU3DMODELID modelId, const char *objName, Mtx mtx)
{
    HU3DMODEL *modelP;
    HSFDATA *hsf;
    Mtx scale;
    Mtx rot;

#ifdef TARGET_PC
    Hu3DCrowdRead(modelId);
#endif
    modelP = &Hu3DData[modelId];
    hsf = modelP->hsf;
    mtxRot(rot, modelP->rot.x, modelP->rot.y, modelP->rot.z);
    PSMTXScale(scale, modelP->scale.x, modelP->scale.y, modelP->scale.z);
    PSMTXConcat(rot, scale, MTXBuf[0]);
    mtxTransCat(MTXBuf[0], modelP->pos.x, modelP->pos.y, modelP->pos.z);
    PGMaxPos.x = PGMaxPos.y = PGMaxPos.z = -1000000.0f;
    PGMinPos.x = PGMinPos.y = PGMinPos.z = 1000000.0f;
    MTXIdx = 1;
    cancelTRXF = FALSE;
    PGFinishF = FALSE;
    hookIdx = HU3D_MODELID_NONE;
    PGName = HuMemDirectMallocNum(HEAP_HEAP, 0x200, HU_MEMNUM_OVL);
    strcpy(PGName, MakeObjectName((char *)objName));
    if(modelP->motId != HU3D_MOTID_NONE) {
        attachMotionF = TRUE;
    } else {
        attachMotionF = FALSE;
    }
    PGObjCall(modelP, hsf->root);
    PSMTXCopy(MTXBuf[MTXIdx-1], mtx);
    if(PGFinishF == FALSE && *PGName != '\0') {
        OSReport("Error: Not Found %s for ObjPosGet\n", objName);
        PSMTXIdentity(MTXBuf[MTXIdx]);
    }
    HuMemDirectFree(PGName);
}

void PGObjCall(HU3DMODEL *model, HSFOBJECT *object)
{
    switch (object->type) {
        case HSF_OBJ_NULL1:
        case HSF_OBJ_MESH:
        case HSF_OBJ_ROOT:
        case HSF_OBJ_JOINT:
        case HSF_OBJ_NULL2:
        case HSF_OBJ_NULL3:
        case HSF_OBJ_MAP:
            PGObjCalc(model, object);
            break;
        case HSF_OBJ_REPLICA:
            PGObjReplica(model, object);
            break;
    }
}

void PGObjCalc(HU3DMODEL *model, HSFOBJECT *object)
{
    HuVecF pos;
    HU3DMODELID hookIdxOld;
    s16 applyF;
    s16 i;
    
    HSFCONSTDATA *constDataP;
    HSFTRANSFORM *transformP;
    HU3DMODEL *hookMdlP;
    Mtx mtx;
    Mtx rot;

    if(cancelTRXF == FALSE) {
        if(attachMotionF == FALSE) {
            transformP = &object->mesh.base;
        } else {
            transformP = &object->mesh.curr;
        }
        mtxRot(rot, transformP->rot.x, transformP->rot.y, transformP->rot.z);
        PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
        PSMTXConcat(rot, mtx, mtx);
        mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
        PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
        MTXIdx++;
        applyF = TRUE;
    } else {
        cancelTRXF = FALSE;
        applyF = FALSE;
    }
    if(strcmp(PGName, object->name) == 0) {
        PGFinishF = TRUE;
        return;
    }
    constDataP = object->constData;
    if(constDataP && constDataP->hookMdlId != HU3D_MODELID_NONE) {
        hookMdlP = &Hu3DData[constDataP->hookMdlId];
        if(!(hookMdlP->attr & HU3D_ATTR_DISPOFF)) {
            i = attachMotionF;
            if(hookMdlP->motId != HU3D_MOTID_NONE) {
                attachMotionF = TRUE;
            } else {
                attachMotionF = FALSE;
            }
            hookIdxOld = hookIdx;
            hookIdx = constDataP->hookMdlId;
            PSMTXScale(mtx, hookMdlP->scale.x, hookMdlP->scale.y, hookMdlP->scale.z);
            mtxRotCat(mtx, hookMdlP->rot.x, hookMdlP->rot.y, hookMdlP->rot.z);
            mtxTransCat(mtx, hookMdlP->pos.x, hookMdlP->pos.y, hookMdlP->pos.z);
            PSMTXConcat(mtx, hookMdlP->mtx, mtx);
            PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
            MTXIdx++;
            PGObjCall(hookMdlP, hookMdlP->hsf->root);
            MTXIdx--;
            hookIdx = hookIdxOld;
            attachMotionF = i;
        }
    }
    if(*PGName == 0 && object->type == HSF_OBJ_MESH) {
        HSFOBJECT *obj = object;
        PSMTXMultVec(MTXBuf[MTXIdx-1], &obj->mesh.mesh.min, &pos);
        if(pos.x < PGMinPos.x) {
            PGMinPos.x = pos.x;
        }
        if(pos.y < PGMinPos.y) {
            PGMinPos.y = pos.y;
        }
        if(pos.z < PGMinPos.z) {
            PGMinPos.z = pos.z;
        }
        if(pos.x > PGMaxPos.x) {
            PGMaxPos.x = pos.x;
        }
        if(pos.y > PGMaxPos.y) {
            PGMaxPos.y = pos.y;
        }
        if(pos.z > PGMaxPos.z) {
            PGMaxPos.z = pos.z;
        }
        PSMTXMultVec(MTXBuf[MTXIdx-1], &obj->mesh.mesh.max, &pos);
        if(pos.x < PGMinPos.x) {
            PGMinPos.x = pos.x;
        }
        if(pos.y < PGMinPos.y) {
            PGMinPos.y = pos.y;
        }
        if(pos.z < PGMinPos.z) {
            PGMinPos.z = pos.z;
        }
        if(pos.x > PGMaxPos.x) {
            PGMaxPos.x = pos.x;
        }
        if(pos.y > PGMaxPos.y) {
            PGMaxPos.y = pos.y;
        }
        if(pos.z > PGMaxPos.z) {
            PGMaxPos.z = pos.z;
        }
    }
    for(i=0; i<object->mesh.childNum; i++) {
        PGObjCall(model, object->mesh.child[i]);
        if(PGFinishF) {
            return;
        }
    }
    if(applyF) {
        MTXIdx--;
    }
}

void PGObjReplica(HU3DMODEL *model, HSFOBJECT *object)
{
    HSFTRANSFORM *transformP;
    Mtx mtx;
    Mtx rot;

    if(attachMotionF == FALSE) {
        transformP = &object->mesh.base;
    } else {
        transformP = &object->mesh.curr;
    }
    mtxRot(rot, transformP->rot.x, transformP->rot.y, transformP->rot.z);
    PSMTXScale(mtx, transformP->scale.x, transformP->scale.y, transformP->scale.z);
    PSMTXConcat(rot, mtx, mtx);
    mtxTransCat(mtx, transformP->pos.x, transformP->pos.y, transformP->pos.z);
    PSMTXConcat(MTXBuf[MTXIdx-1], mtx, MTXBuf[MTXIdx]);
    MTXIdx++;
    cancelTRXF = TRUE;
    PGObjCall(model, object->mesh.replica);
    if(PGFinishF == FALSE) {
        cancelTRXF = FALSE;
        MTXIdx--;
    }
}

HSFOBJECT *Hu3DObjDuplicate(HSFDATA *hsf, u32 mallocNo)
{
    HSFOBJECT *objBuf;
    HSFOBJECT *srcObj;
    HSFOBJECT *objPtr;
    s16 i;
    s16 j;

    objPtr = HuMemDirectMallocNum(HEAP_MODEL, hsf->objectNum * sizeof(HSFOBJECT), mallocNo);
    objBuf = objPtr;
    srcObj = hsf->object;
    memcpy(objBuf, srcObj, hsf->objectNum * sizeof(HSFOBJECT));
    for(i=0; i<hsf->objectNum; i++, objPtr++, srcObj++) {
        if(objPtr->type != HSF_OBJ_LIGHT && objPtr->type != HSF_OBJ_CAMERA) {
            if(objPtr->type == HSF_OBJ_REPLICA) {
                HSFOBJECT *objReplicaP = objPtr;
                objReplicaP->mesh.replica = (HSFOBJECT*) ((u8 *) objBuf + ((u32)objReplicaP->mesh.replica - (u32)hsf->object));
            }
            if(objPtr->mesh.parent) {
                objPtr->mesh.parent = (HSFOBJECT*) ((u8 *)objBuf + ((u32)srcObj->mesh.parent - (u32)hsf->object));
            }
            objPtr->mesh.child = HuMemDirectMallocNum(HEAP_MODEL, srcObj->mesh.childNum*sizeof(HSFOBJECT *), mallocNo);
            if(srcObj->constData) {
                objPtr->constData = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HSFCONSTDATA), mallocNo);
                memcpy(objPtr->constData, srcObj->constData, sizeof(HSFCONSTDATA));
            }
            for(j = 0; j < srcObj->mesh.childNum; j++) {
                objPtr->mesh.child[j] = (HSFOBJECT*) ((u8 *)objBuf + ((u32)srcObj->mesh.child[j] - (u32)hsf->object));
            }
        }
    }
    return objBuf;
}

HSFATTRIBUTE *Hu3DAttrDuplicate(HSFDATA *hsf, u32 mallocNo)
{
    HSFATTRIBUTE *attrBuf;
    HSFOBJECT *objPtr;
    HSFATTRIBUTE *attrPtr;
    s16 i;
    s16 j;

    attrPtr = HuMemDirectMallocNum(HEAP_MODEL, hsf->attributeNum * sizeof(HSFATTRIBUTE), mallocNo);
    attrBuf = attrPtr;
    
    memcpy(attrBuf, hsf->attribute, hsf->attributeNum * sizeof(HSFATTRIBUTE));
    for(i=0; i<hsf->attributeNum; i++, attrPtr++) {
        if(attrPtr->animWorkP) {
            HU3DATTRANIM *oldWorkP = attrPtr->animWorkP;
            attrPtr->animWorkP = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HU3DATTRANIM), mallocNo);
            memcpy(attrPtr->animWorkP, oldWorkP, sizeof(HU3DATTRANIM));
        }
    }
    objPtr = hsf->object;
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        if(objPtr->type == HSF_OBJ_MESH) {
            objPtr->mesh.attribute = (HSFATTRIBUTE *) (attrBuf + (objPtr->mesh.attribute - hsf->attribute));
        }
    }
    hsf->attribute = attrBuf;
    return attrBuf;
}

HSFMATERIAL *Hu3DMatDuplicate(HSFDATA *hsf, u32 mallocNo)
{
    HSFMATERIAL *matBuf;
    HSFOBJECT *objPtr;
    HSFMATERIAL *matPtr;
    s16 i;
    s16 j;

    matBuf = matPtr = HuMemDirectMallocNum(HEAP_MODEL, hsf->materialNum * sizeof(HSFMATERIAL), mallocNo);
    
    memcpy(matBuf, hsf->material, hsf->materialNum * sizeof(HSFMATERIAL));
    objPtr = hsf->object;
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        if(objPtr->type == HSF_OBJ_MESH) {
            objPtr->mesh.material = (HSFMATERIAL *) (matBuf + (objPtr->mesh.material - hsf->material));
        }
    }
    hsf->material = matBuf;
    return matBuf;
}

void Hu3DModelObjDrawInit(void) {
    s16 i;

    GXSetCullMode(GX_CULL_BACK);
#ifdef TARGET_PC
    (void)i;
    cancelTRXF = FALSE;
    hookIdx = HU3D_MODELID_NONE;
    matHookCallF = FALSE;
    E2StateCacheReset();
    E2VPReset();
    e2VtxInvModel = NULL;
#else
    for(i=0; i<8; i++) {
        BmpPtrBak[i] = PTR_INVALID;
    }
    cancelTRXF = FALSE;
    hookIdx = HU3D_MODELID_NONE;
    shadingBak = -1;
    vtxModeBak = -1;
    matHookCallF = FALSE;
    materialBak = PTR_INVALID;
#endif
    attachMotionF = FALSE;
}

void Hu3DModelObjDraw(HU3DMODELID modelId, const char *objName, Mtx mtx)
{
    HU3DDRAWOBJ drawObj;
    HSFCONSTDATA *constData;
    HSFOBJECT *objPtr;

    drawObj.model = &Hu3DData[modelId];
    drawObj.object = objPtr = Hu3DModelObjPtrGet(modelId, objName);
    constData = objPtr->constData;
    PSMTXCopy(mtx, drawObj.matrix);
    drawObj.scale.x = drawObj.scale.y = drawObj.scale.z = 1.0f;
#ifdef TARGET_PC
    if((drawObj.model->hsf->cenvNum != 0 || drawObj.model->hsf->clusterNum != 0 || drawObj.model->hsf->shapeNum != 0)
        && e2VtxInvModel != drawObj.model) {
        GXInvalidateVtxCache();
        e2VtxInvModel = drawObj.model;
    }
#endif
    ObjDraw(&drawObj);
#ifdef TARGET_PC
    E2SkinModeSet(0);
#endif
}

void Hu3DModelObjPtrDraw(HU3DMODELID modelId, HSFOBJECT *objPtr, Mtx mtx)
{
    HU3DDRAWOBJ drawObj;
    HSFCONSTDATA *constData;

    drawObj.model = &Hu3DData[modelId];
    drawObj.object = objPtr;
    constData = objPtr->constData;
    PSMTXCopy(mtx, drawObj.matrix);
    drawObj.scale.x = drawObj.scale.y = drawObj.scale.z = 1.0f;
#ifdef TARGET_PC
    if((drawObj.model->hsf->cenvNum != 0 || drawObj.model->hsf->clusterNum != 0 || drawObj.model->hsf->shapeNum != 0)
        && e2VtxInvModel != drawObj.model) {
        GXInvalidateVtxCache();
        e2VtxInvModel = drawObj.model;
    }
#endif
    ObjDraw(&drawObj);
#ifdef TARGET_PC
    E2SkinModeSet(0);
#endif
}

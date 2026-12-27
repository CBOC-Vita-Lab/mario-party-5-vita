#include "string.h"
#include "game/init.h"
#include "game/disp.h"

#include "game/hu3d.h"
#include "game/hsfload.h"

#include "game/sprite.h"
#include "game/perf.h"
#include "game/ClusterExec.h"
#include "game/EnvelopeExec.h"
#ifdef TARGET_PC
#include "port/hsflod.h"
#include <stdio.h>
#include <stdlib.h>
#include "port/test_env.h"
#include "port/skin_thread.h"
#endif
#include "game/ShapeExec.h"
#include "game/prof_hook.h"

#ifdef BYTESWAPPING
#include "port/byteswap.h"
#endif

#ifdef TARGET_PC
#include "game/object.h"
#include "port/widescreen.h"
#include "port/ws_overrides.h"
#include "port/skip_draw.h"
#include "port/pass_reuse.h"
/* undrawn step: a plain model's draw walk changes nothing.  Hook models (particle and effect logic) and models with a material hook
 * (some advance scroll counters) still go through it, their GX calls dropped by the front end. */
#define PORT_SKIP_MODEL(modelP) (PortDrawSkipping() && !((modelP)->attr & HU3D_ATTR_HOOKFUNC) && !(modelP)->matHook)
/* undrawn step: skinned models keep their last vertices (only drawing reads them; rebuilt from the base pose on the next drawn step) */
#define PORT_SKIP_SKIN(modelP) (gPortSkipSkin && (modelP)->hsf->cenvNum != 0)
#endif

#define HOOKFUNC_MALLOCNO 10000
#define OBJNAME_MAX_LEN 256

#define REFLECT_TEX_W 128
#define REFLECT_TEX_H 128

#define LIGHT_TYPE_SET(lightP, lightType) ((lightP)->type &= 0xFF00); \
    ((lightP)->type |= (lightType))

#define LIGHT_TYPE_GET(lightP) ((lightP)->type & 0xFF)


#ifdef TARGET_PC
#include "port/nindata.h"
NINDATA_BUF(refMapData0, 0x1240, 32);
NINDATA_BUF(refMapData1, 0x1100, 32);
NINDATA_BUF(refMapData2, 0x2080, 32);
NINDATA_BUF(refMapData3, 0x2080, 32);
NINDATA_BUF(refMapData4, 0x2080, 32);
NINDATA_BUF(toonMapData, 0x880, 4);
NINDATA_BUF(toonMapData2, 0x1080, 4);
NINDATA_BUF(hiliteData, 0x480, 32);
NINDATA_BUF(hiliteData2, 0x480, 32);
NINDATA_BUF(hiliteData3, 0x480, 32);
NINDATA_BUF(hiliteData4, 0x480, 32);
#else
#include "refMapData0.inc"
#include "refMapData1.inc"
#include "refMapData2.inc"
#include "refMapData3.inc"
#include "refMapData4.inc"
#include "toonMapData.inc"
#include "toonMapData2.inc"
#include "hiliteData.inc"
#include "hiliteData2.inc"
#include "hiliteData3.inc"
#include "hiliteData4.inc"
#endif

typedef struct FbCopyLayer_s {
    s16 layerNo;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    GXTexFmt texFmt;
    BOOL mipmap;
    void *buf;
} FBCOPYLAYER;

static FBCOPYLAYER FbCopyLayer[HU3D_LAYER_HOOK_MAX];
HU3DLIGHT Hu3DLocalLight[HU3D_LLIGHT_MAX];
HU3DLIGHT Hu3DGlobalLight[HU3D_GLIGHT_MAX];
Mtx Hu3DCameraMtxXPose;
Mtx Hu3DCameraMtx;
HSFSCENE FogData;
HU3DSHADOW Hu3DShadowBuf[HU3D_CAM_MAX];
HU3DPROJECTION Hu3DProjection[HU3D_PROJ_MAX];
ANIMDATA *hiliteAnim[4];
ANIMDATA *reflectAnim[5];
static HU3DLAYERHOOK layerHook[HU3D_LAYER_HOOK_MAX];
static s16 layerNum[HU3D_LAYER_MAX];
HU3DCAMERA Hu3DCamera[HU3D_CAM_MAX];
#ifdef PORT_ID_FRONT
HU3DMODEL Hu3DDataTbl[HU3D_MODEL_MAX+1];
#else
HU3DMODEL Hu3DData[HU3D_MODEL_MAX];
#endif

GXColor BGColor;
s16 reflectMapNo;
ANIMDATA *toonAnim;
s16 shadowNum;
s16 Hu3DShadowCamBit;
BOOL Hu3DShadowF;
BOOL shadowModelDrawF;
#ifdef TARGET_PC
/* E2 off-screen test (hsfdraw.c): armed only around the Hu3DDraw calls whose projection is known */
extern void Hu3DCullBegin(float fov, float aspect, float nearZ, float farZ);
extern void Hu3DCullEnd(void);
extern void Hu3DShadowTrimBegin(void);
extern void Hu3DCullPost(float fov, float aspect, float nearZ, float farZ);
#endif
HU3DSHADOW *Hu3DShadow;
s16 Hu3DProjectionNum;
s16 Hu3DCameraNo;
s16 Hu3DCameraBit;
u32 Hu3DMallocNo;
s16 Hu3DPauseF;
u16 Hu3DCameraExistF;
static u16 NoSyncF;
HU3DMODELID Hu3DReflectModelId;
ANIMDATA *Hu3DReflectModelAnim;
float Hu3DAmbColR;
float Hu3DAmbColG;
float Hu3DAmbColB;
#ifdef TARGET_PC
static u32 sE2LightGen = 1;
static BOOL sE2LightCacheValid;
static u32 sE2LightCacheGen;
static float sE2LightCacheHilite;
static float (*sE2LightCacheCamPtr)[4];
static float (*sE2LightCacheCamXPtr)[4];
static Mtx sE2LightCacheCamMtx;
static Mtx sE2LightCacheCamXMtx;
static s16 sE2LightCacheMask;

static inline void E2LightCacheBump(void)
{
    sE2LightCacheValid = FALSE;
    sE2LightGen++;
}

void Hu3DLightCacheInvalidate(void)
{
    E2LightCacheBump();
}

static inline BOOL E2IsIdentityMtx(const Mtx m)
{
    return m[0][0] == 1.0f && m[0][1] == 0.0f && m[0][2] == 0.0f && m[0][3] == 0.0f
        && m[1][0] == 0.0f && m[1][1] == 1.0f && m[1][2] == 0.0f && m[1][3] == 0.0f
        && m[2][0] == 0.0f && m[2][1] == 0.0f && m[2][2] == 1.0f && m[2][3] == 0.0f;
}

extern void E2BuildTrsFast(Mtx out, const HSFTRANSFORM *t);
extern u32 Hu3DDrawOpt;

static inline void E2BuildModelViewMtx(Mtx out, const HU3DMODEL *modelP)
{
    BOOL noRot = (modelP->rot.x == 0.0f && modelP->rot.y == 0.0f && modelP->rot.z == 0.0f);
    BOOL idMtx = E2IsIdentityMtx(modelP->mtx);

    if (noRot && modelP->pos.x == 0.0f && modelP->pos.y == 0.0f && modelP->pos.z == 0.0f
        && modelP->scale.x == 1.0f && modelP->scale.y == 1.0f && modelP->scale.z == 1.0f) {
        if (idMtx) {
            PSMTXCopy(Hu3DCameraMtx, out);
        } else {
            PSMTXConcat(Hu3DCameraMtx, modelP->mtx, out);
        }
    } else {
        Mtx temp;
        if (noRot) {
            temp[0][0] = modelP->scale.x; temp[0][1] = 0.0f;            temp[0][2] = 0.0f;            temp[0][3] = modelP->pos.x;
            temp[1][0] = 0.0f;            temp[1][1] = modelP->scale.y; temp[1][2] = 0.0f;            temp[1][3] = modelP->pos.y;
            temp[2][0] = 0.0f;            temp[2][1] = 0.0f;            temp[2][2] = modelP->scale.z; temp[2][3] = modelP->pos.z;
        } else if((Hu3DDrawOpt & 0x400) && !(modelP->attr & HU3D_ATTR_HOOKFUNC)) { /* (a hook is game code: it gets the exact matrix) */
            HSFTRANSFORM trs;
            trs.pos = modelP->pos;
            trs.rot = modelP->rot;
            trs.scale = modelP->scale;
            E2BuildTrsFast(temp, &trs);
        } else {
            mtxRot(temp, modelP->rot.x, modelP->rot.y, modelP->rot.z);
            mtxScaleCat(temp, modelP->scale.x, modelP->scale.y, modelP->scale.z);
            mtxTransCat(temp, modelP->pos.x, modelP->pos.y, modelP->pos.z);
        }
        PSMTXConcat(Hu3DCameraMtx, temp, out);
        if (!idMtx) {
            PSMTXConcat(out, modelP->mtx, out);
        }
    }
}

static s16 sModelHi = 0;

static inline void E2ModelHiGrow(s16 modelId)
{
    if (modelId + 1 > sModelHi) {
        sModelHi = (modelId + 1 <= HU3D_MODEL_MAX) ? (s16)(modelId + 1) : HU3D_MODEL_MAX;
    }
}

static inline void E2ModelHiShrink(void)
{
    while (sModelHi > 0 && !Hu3DData[sModelHi - 1].hsf) {
        sModelHi--;
    }
}

#define E2_MODEL_LIMIT sModelHi
#else
#define E2_MODEL_LIMIT HU3D_MODEL_MAX
#endif
#ifdef TARGET_PC /* was PORT_GX, which only the GX SDK files are built with: this code was never compiled in */
extern BOOL HuSysDeferDrawDoneEnabled(void);
extern void HuSysSettleDrawDone(void);
extern BOOL HuSysLateSettleEnabled(void);
static void FbCopyLayerHook(s16 layerNo);
/* A layer hook is game code and may read any vertex buffer, so the skinning helper is waited for first; the two that only copy the
 * picture or clear depth are not such code. */
#define E2_QUIET_MAX 96 /* every minigame that has been played leaves its own */
static const void *e2Quiet[E2_QUIET_MAX];

int Hu3DQuietHook(const void *hook)
{
    s32 i;
    for (i = 0; i < E2_QUIET_MAX && e2Quiet[i]; i++) {
        if (e2Quiet[i] == hook) {
            return 1;
        }
    }
    return 0;
}

void Hu3DQuietHookAdd(const void *hook)
{
    s32 i;
    for (i = 0; i < E2_QUIET_MAX && !Hu3DQuietHook(hook); i++) {
        if (!e2Quiet[i]) {
            e2Quiet[i] = hook;
        }
    }
}

#define E2_IDLE_MAX 64
static struct {
    const void *hook;
    HU3DHOOKIDLE idle;
} e2HookIdle[E2_IDLE_MAX];

void Hu3DHookIdleSet(const void *hook, HU3DHOOKIDLE idle)
{
    s32 i;
    for (i = 0; i < E2_IDLE_MAX; i++) {
        if (!e2HookIdle[i].hook || e2HookIdle[i].hook == hook) {
            e2HookIdle[i].hook = hook;
            e2HookIdle[i].idle = idle;
            return;
        }
    }
}

int Hu3DHookPlain(const void *hook)
{
    s32 i;
    for (i = 0; i < E2_IDLE_MAX && e2HookIdle[i].hook; i++) {
        if (e2HookIdle[i].hook == hook) {
            return 1;
        }
    }
    return 0;
}

int Hu3DHookIdle(const HU3DMODEL *modelP)
{
    static s32 on = -1;
    s32 i;
    if (on < 0) {
        on = PortCfgInt("MP5_HOOK_IDLE", 1) != 0;
    }
    for (i = 0; on && i < E2_IDLE_MAX && e2HookIdle[i].hook; i++) {
        if (e2HookIdle[i].hook == (const void *)modelP->hookFunc) {
            return PortDrawSkipping() || e2HookIdle[i].idle(modelP);
        }
    }
    return 0;
}

static s32 e2CamViews; /* views of this picture that the front end may still be reading */
void Hu3DCamSync(void);
static void E2SkinHookJoin(HU3DLAYERHOOK hook)
{
    if (hook != FbCopyLayerHook && hook != (HU3DLAYERHOOK)Hu3DZClear && !Hu3DQuietHook((const void *)hook)) {
        Hu3DSettleHookPtr = (const void *)hook;
        if(e2CamViews > 1) {
            Hu3DCamSync(); /* (the view just before it was never waited for here) */
        }
        Hu3DSettle(HU3D_SETTLE_LAYERHOOK); /* ... and it may write what the last picture still reads */
        Hu3DSkinJoin();
    }
}

int Hu3DLazyOn;
static int e2SettleArmed;
static int e2SettleLog = -1;
static u32 e2SettleCnt[HU3D_SETTLE_MAX], e2SettleUs[HU3D_SETTLE_MAX], e2SettleFrames;

const void *Hu3DSettleHookPtr;
static const void *e2SettleHook;

void Hu3DSettle(int reason)
{
    u32 t0;
    if(!e2SettleArmed) {
        return;
    }
    e2SettleArmed = 0;
    if(reason == HU3D_SETTLE_LAYERHOOK || reason == HU3D_SETTLE_MODELHOOK || reason == HU3D_SETTLE_PARTHOOK) {
        e2SettleHook = Hu3DSettleHookPtr;
    }
    t0 = SkinThreadUs();
    HuSysSettleDrawDone();
    e2SettleCnt[reason]++; /* the first reason of this picture */
    e2SettleUs[reason] += SkinThreadUs() - t0;
}

/* MP5_CAM_LAZY (default 1; 0: as before).  With several views the game waited for the front end after every view, and before the first
 * hook model of the next one: such a hook may rewrite vertices the view before it still needs.  The game and the front end then ran one
 * after the other (m511, four views: 8 ms a picture).  Now only a hook that is not known to leave such memory alone waits: hooks that only
 * draw (Hu3DHookIdleSet) do not, and a particle system takes fresh vertices for each view (hsfanim.c). */

int Hu3DCamLazy(void)
{
    static s32 on = -1;
    if(on < 0) {
        on = PortCfgInt("MP5_CAM_LAZY", 1) != 0 && HuSysDeferDrawDoneEnabled();
    }
    return on;
}

void Hu3DCamSync(void)
{
    if(e2CamViews) {
        e2CamViews = 0;
        Hu3DSettle(HU3D_SETTLE_DRAWDONE); /* before another draw-done is set */
        GXSetDrawDone();
        GXWaitDrawDone();
    }
}

/* start of Hu3DExec: settle now (MP5_LAZY_SETTLE=0, or no late settle) or arm */
static void E2SettleBegin(void)
{
    if(e2SettleLog < 0) {
        const char *e = MP5_TEST_ENV("MP5_LAZY_SETTLE");
        const char *p = MP5_TEST_ENV("MP5_PERF");
        Hu3DLazyOn = (!e || atoi(e) != 0) && HuSysLateSettleEnabled() && HuSysDeferDrawDoneEnabled();
        e2SettleLog = p && atoi(p) != 0;
    }
    if(Hu3DLazyOn) {
        e2SettleArmed = 1;
    } else {
        HuSysSettleDrawDone();
    }
}

extern BOOL Hu3DMotionShapeOnce(HU3DMODELID modelId);
extern int Hu3DParticleViews(const HU3DMODEL *modelP);
extern void Hu3DCrowdFlush(void); /* hsfcrowd.inc */
extern void Hu3DCrowdView(void);
extern BOOL Hu3DCrowdMotion(HU3DMODELID id);
extern void Hu3DCrowdHeld(HU3DMODELID id);
extern void Hu3DCrowdDirty(HU3DMODELID id);

static void E2SettleEnd(void)
{
    static const char *const name[HU3D_SETTLE_MAX] = {
        "shape", "cluster", "skin", "layerhook", "modelhook", "mathook", "timinghook", "sprfunc", "drawdone", "parthook", "end"
    };
    char line[400];
    s32 i, n;

    Hu3DSettle(HU3D_SETTLE_END);
    if(!e2SettleLog || ++e2SettleFrames < 600) {
        return;
    }
    n = snprintf(line, sizeof(line), "[settle] %u pictures, first reason=count/wait_us:", (unsigned)e2SettleFrames);
    for(i = 0; i < HU3D_SETTLE_MAX; i++) {
        if(e2SettleCnt[i] && n < (s32)sizeof(line)) {
            n += snprintf(line + n, sizeof(line) - n, " %s=%u/%u", name[i], (unsigned)e2SettleCnt[i], (unsigned)e2SettleUs[i]);
        }
        e2SettleCnt[i] = e2SettleUs[i] = 0;
    }
    if(n < (s32)sizeof(line)) {
        snprintf(line + n, sizeof(line) - n, " | frees queued=%u new=%u fullflush=%u roomflush=%u", (unsigned)HuMemDeferStats[0],
            (unsigned)HuMemDeferStats[1], (unsigned)HuMemDeferStats[2], (unsigned)HuMemDeferStats[3]);
    }
    memset(HuMemDeferStats, 0, sizeof(u32) * 4);
    SettleThreadLog(line);
    snprintf(line, sizeof(line), "[settle] last hook waited for first: %p (Hu3DSettle=%p)", e2SettleHook, (void *)Hu3DSettle);
    SettleThreadLog(line);
    e2SettleFrames = 0;
}
#endif
static BOOL modelKillAllF;
#ifdef BYTESWAPPING
/* HuSprAnimRead copies the (big endian) .inc tables, so the default reflect map is no longer refMapData0 */
static ANIMDATA *reflectAnimInit;
#endif

void Hu3DInit(void)
{
    s16 i;
    HU3DMODEL *modelP;
    HU3DCAMERA *cameraP;
    for(modelP = &Hu3DData[0], i=0; i<HU3D_MODEL_MAX; i++, modelP++) {
        modelP->hsf = NULL;
    }
#ifdef PORT_ID_FRONT /* the slot of an id of -1: no model, and nothing it leads to */
    modelP = &Hu3DData[-1];
    modelP->motId = modelP->motIdOvl = modelP->motIdShift = modelP->motIdShape = modelP->motIdSrc = HU3D_MOTID_NONE;
    modelP->linkMdlId = HU3D_MODELID_NONE;
    Hu3DMotion[-1].modelId = HU3D_MODELID_NONE;
#endif
#ifdef TARGET_PC
    sModelHi = 0;
#endif
    for(cameraP = &Hu3DCamera[0], i=0; i<HU3D_CAM_MAX; i++, cameraP++) {
        cameraP->fov = -1;
    }
    Hu3DMotionInit();
    Hu3DLighInit();
    BGColor.r = BGColor.g = BGColor.b = BGColor.a = 0;
    for(i=0; i<HU3D_LAYER_MAX; i++) {
        layerNum[i] = 0;
    }
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        layerHook[i] = NULL;
    }
#ifdef BYTESWAPPING
    /* the .inc sprite data is swapped in place by HuSprAnimRead: convert it only once */
    if(reflectAnimInit) {
        reflectAnim[0] = reflectAnimInit;
        reflectMapNo = 0;
    } else {
        reflectAnim[0] = HuSprAnimRead(refMapData0);
        reflectAnimInit = reflectAnim[0];
        reflectAnim[1] = HuSprAnimRead(refMapData1);
        reflectAnim[2] = HuSprAnimRead(refMapData2);
        reflectAnim[3] = HuSprAnimRead(refMapData3);
        reflectAnim[4] = HuSprAnimRead(refMapData4);
        reflectMapNo = 0;
        toonAnim = HuSprAnimRead(toonMapData);
        hiliteAnim[0] = HuSprAnimRead(hiliteData);
        hiliteAnim[1] = HuSprAnimRead(hiliteData2);
        hiliteAnim[2] = HuSprAnimRead(hiliteData3);
        hiliteAnim[3] = HuSprAnimRead(hiliteData4);
    }
#else
    reflectAnim[0] = HuSprAnimRead(refMapData0);
    reflectAnim[1] = HuSprAnimRead(refMapData1);
    reflectAnim[2] = HuSprAnimRead(refMapData2);
    reflectAnim[3] = HuSprAnimRead(refMapData3);
    reflectAnim[4] = HuSprAnimRead(refMapData4);
    reflectMapNo = 0;
    toonAnim = HuSprAnimRead(toonMapData);
    hiliteAnim[0] = HuSprAnimRead(hiliteData);
    hiliteAnim[1] = HuSprAnimRead(hiliteData2);
    hiliteAnim[2] = HuSprAnimRead(hiliteData3);
    hiliteAnim[3] = HuSprAnimRead(hiliteData4);
#endif
    Hu3DFogClear();
    Hu3DAnimInit();
    Hu3DParManInit();
    for(i=0; i<HU3D_PROJ_MAX; i++) {
        Hu3DProjection[i].anim = NULL;
    }
    shadowNum = 0;
    Hu3DShadowCamBit = 0;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        Hu3DShadowBuf[i].buf = NULL;
    }
    Hu3DShadowF = FALSE;
    Hu3DProjectionNum = 0;
    Hu3DCameraExistF = 0;
    modelKillAllF = FALSE;
    Hu3DPauseF = FALSE;
    Hu3DReflectModelId = HU3D_MODELID_NONE;
    Hu3DAmbColorSet(1, 1, 1);
    NoSyncF = FALSE;
}

void Hu3DPreProc(void)
{
    GXColor shadowClear = { 0, 0, 0, 255 };
    s16 i;
    HU3DMODEL *modelP;
#ifdef TARGET_PC /* was PORT_GX, which only the GX SDK files are built with: this code was never compiled in */
    if(!HuSysLateSettleEnabled()) {
        HuSysSettleDrawDone();
    }
#endif
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
    if(shadowNum && Hu3DShadowF) {
        GXSetCopyClear(shadowClear, GX_MAX_Z24);
    } else {
        GXSetCopyClear(BGColor, GX_MAX_Z24);
    }
    for(modelP = &Hu3DData[0], i=0; i<E2_MODEL_LIMIT; i++, modelP++) {
        if(modelP->hsf) {
            modelP->attr &= ~(HU3D_ATTR_MOTION_MODEL|HU3D_ATTR_MOT_EXEC);
        }
    }
    totalPolyCnted = totalPolyCnt;
    totalMatCnted = totalMatCnt;
    totalTexCnted = totalTexCnt;
    totalTexCacheCnted = totalTexCacheCnt;
    totalPolyCnt = totalMatCnt = totalTexCnt = totalTexCacheCnt = 0;
    GXSetAlphaUpdate(GX_TRUE);
}

static void Hu3DShadowExec(BOOL bgColorF);
#ifdef TARGET_PC
static void E2ShadowPass(s16 no, BOOL bgColorF);
#else
#define E2ShadowPass(no, bgColorF) Hu3DShadowExec(bgColorF)
#endif
static void Hu3DReflectModelExec(void);

#define HU3D_ATTR_CAMERA_UPDATE (HU3D_ATTR_CAMERA_MOTON|HU3D_ATTR_DISPOFF)
#define HU3D_ATTR_NOUPDATE_ALL (HU3D_ATTR_REFLECT_MODEL|HU3D_ATTR_MOTION_OFF|HU3D_ATTR_DISPOFF)

#ifdef TARGET_PC
/* A skinned model that is wholly off screen keeps the pose it was last seen in: no bone matrices, no skinning, no draw walk
 * (MP5_POSEHOLD, default 1; 0 = off, 3 = counts).  Its motion still runs (Hu3DMotionExec: the game reads positions of its parts, and its
 * timing hooks must fire); only what feeds the picture is left out, and it is made again in the step the model comes near the picture.
 * "Off screen" is a sphere round the model's origin, half again as large as the farthest bone was plus a hand's reach.
 * (three times that for a model that casts a shadow).
 * Only with one camera, and not for a model that hangs on another one or has a material hook. */
typedef struct {
    const HSFDATA *hsf;
    float reach;       /* distance of the farthest bone, in the model's own units */
    HU3DMOTID motId, motIdOvl, motIdShift;
    BOOL staleF;       /* held at least once since the pose was made */
} E2POSESEEN;
static E2POSESEEN e2PoseSeen[HU3D_MODEL_MAX];
static s32 e2PoseMode = -1;
static BOOL e2PoseOneCam;
static u32 e2PoseStat[4]; /* skinned models looked at, held, their walks left out, steps */

static void E2PoseBegin(void)
{
    s32 i, n;
    if(e2PoseMode < 0) {
        e2PoseMode = PortCfgInt("MP5_POSEHOLD", 1);
    }
    for(i=n=0; i<HU3D_CAM_MAX; i++) {
        n += Hu3DCamera[i].fov != -1;
    }
    e2PoseOneCam = e2PoseMode && n == 1 && Hu3DReflectModelId == HU3D_MODELID_NONE;
    if(e2PoseMode >= 3 && ++e2PoseStat[3] == 300) {
        fprintf(stderr, "[posehold] 300 steps: skinned models %u, held %u, walks left out %u\n", e2PoseStat[0], e2PoseStat[1], e2PoseStat[2]);
        memset(e2PoseStat, 0, sizeof(e2PoseStat));
    }
}

static void E2PoseSeenSet(s16 id, HU3DMODEL *modelP)
{
    E2POSESEEN *seenP = &e2PoseSeen[id];
    HSFDATA *hsf = modelP->hsf;
    const Mtx *m;
    float max = 0.0f;
    s32 i;
    seenP->staleF = FALSE;
    if(!e2PoseOneCam || !hsf->matrix) {
        seenP->hsf = NULL;
        return;
    }
    m = (const Mtx *)hsf->matrix->data + hsf->matrix->base_idx;
    for(i=0; i<hsf->objectNum; i++, m++) {
        const float d = (*m)[0][3]*(*m)[0][3] + (*m)[1][3]*(*m)[1][3] + (*m)[2][3]*(*m)[2][3];
        if(d > max) {
            max = d;
        }
    }
    seenP->reach = sqrtf(max);
    seenP->hsf = hsf;
    seenP->motId = modelP->motId;
    seenP->motIdOvl = modelP->motIdOvl;
    seenP->motIdShift = modelP->motIdShift;
}

/* TRUE: the motion has carried the root, or a joint just below it, farther from the model's origin than the whole kept pose reached: the sphere no longer
 * says where the model is.  (The motion writes these translations on every step, held or not.) */
static BOOL E2PoseTopMoved(const HSFDATA *hsf, float reach)
{
    const HSFOBJECT *rootP = hsf->root;
    float top, len;
    s32 i;
    if(!rootP || rootP->type == HSF_OBJ_CAMERA || rootP->type == HSF_OBJ_LIGHT) {
        return FALSE;
    }
    top = VECMag(&rootP->mesh.curr.pos);
    if(top > reach) {
        return TRUE;
    }
    for(i=0; i<rootP->mesh.childNum; i++) {
        const HSFOBJECT *childP = rootP->mesh.child[i];
        if(childP->type == HSF_OBJ_CAMERA || childP->type == HSF_OBJ_LIGHT) {
            continue;
        }
        len = VECMag(&childP->mesh.curr.pos);
        if(top+len > reach) {
            return TRUE;
        }
    }
    return FALSE;
}

/* a new or freed model slot: nothing of the pose seen in it before may count */
static void E2PoseForget(s16 id)
{
    memset(&e2PoseSeen[id], 0, sizeof(e2PoseSeen[id]));
}

/* mv = model to view */
static BOOL E2PoseHidden(s16 id, HU3DMODEL *modelP, const HU3DCAMERA *cameraP, const Mtx mv)
{
    const E2POSESEEN *seenP = &e2PoseSeen[id];
    float s, k, r, th, tw, x, y, d;
    if(!e2PoseOneCam || modelP->hsf->cenvNum == 0) {
        return FALSE;
    }
    e2PoseStat[0]++;
    if(seenP->hsf != modelP->hsf || seenP->motId != modelP->motId || seenP->motIdOvl != modelP->motIdOvl || seenP->motIdShift != modelP->motIdShift
        || modelP->matHook || modelP->motIdShape != HU3D_MOTID_NONE || (modelP->attr & (HU3D_ATTR_CLUSTER_ON|HU3D_ATTR_HOOK|HU3D_ATTR_HOOKFUNC|HU3D_ATTR_MOT_SLOW))
        || !(cameraP->fov > 0.0f && cameraP->fov < 150.0f) || E2PoseTopMoved(modelP->hsf, seenP->reach)) {
        return FALSE;
    }
    s = mv[0][0]*mv[0][0] + mv[1][0]*mv[1][0] + mv[2][0]*mv[2][0];
    k = mv[0][1]*mv[0][1] + mv[1][1]*mv[1][1] + mv[2][1]*mv[2][1];
    if(k > s) s = k;
    k = mv[0][2]*mv[0][2] + mv[1][2]*mv[1][2] + mv[2][2]*mv[2][2];
    if(k > s) s = k;
    r = sqrtf(s) * (seenP->reach*1.5f + 150.0f);
    if(shadowNum != 0 && Hu3DShadowF && (modelP->attr & HU3D_ATTR_SHADOW)) {
        r *= 3.0f; /* its shadow must be out of the picture too */
    }
    th = (float)(HuSin(cameraP->fov*0.5)/HuCos(cameraP->fov*0.5));
    tw = th*cameraP->aspect;
    x = fabsf(mv[0][3]);
    y = fabsf(mv[1][3]);
    d = -mv[2][3];
    /* (1+t >= sqrt(1+t*t): the sphere is outside the slanted plane) */
    return d < -r || x - tw*d > r*(1.0f+tw) || y - th*d > r*(1.0f+th) || d - r > cameraP->far;
}

static BOOL E2PoseHasHook(const HSFDATA *hsf)
{
    const HSFOBJECT *objP = hsf->object;
    s32 i;
    for(i=0; i<hsf->objectNum; i++, objP++) {
        if(objP->constData && ((const HSFCONSTDATA *)objP->constData)->hookMdlId != HU3D_MODELID_NONE) {
            return TRUE;
        }
    }
    return FALSE;
}
#endif

void Hu3DExec(void)
{
    GXColor clearColor = {};
    HU3DMODEL *modelP;
    s16 i;
    HU3DCAMERA *cameraP;
    s16 layer;
    HU3DPROJECTION *projP;
    s16 vtxInvalidateF;
    s16 syncF;
    HU3DLAYERHOOK hookFunc;
    s16 cameraBit;
    s16 layerMdlNum;
    s16 shadowCameraNo;

#ifdef TARGET_PC /* was PORT_GX, which only the GX SDK files are built with: this code was never compiled in */
    /* before anything here rewrites skinned vertices, matrices or display lists that the last picture still reads: now, or
     * (MP5_LAZY_SETTLE) at the first such place */
    E2SettleBegin();
    E2PoseBegin();
#endif
    HuPerfBegin(HUPERF_USR1);
#ifdef TARGET_PC
    {
        /* E3 widescreen: decide once per picture whether it is drawn 16:9 (see port/include/port/widescreen.h) */
        s16 blockedF = 0;
        for(cameraP = &Hu3DCamera[0], i=0; i<HU3D_CAM_MAX; i++, cameraP++) {
            if(cameraP->fov != -1 && PortWsViewportBlocksWide(cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH)) {
                blockedF = 1;
            }
        }
        PortWsFrameBegin((int)omcurovl, blockedF);
    }
#endif
    GXSetCurrentMtx(GX_PNMTX0);
    shadowModelDrawF = FALSE;
    HuSprBegin();
    syncF = FALSE;
    if(Hu3DReflectModelId != HU3D_MODELID_NONE) {
        PROF_BEGIN(PROF_SHADOW)
        Hu3DReflectModelExec();
        PROF_END(PROF_SHADOW)
    }
    if(shadowNum != 0 && Hu3DShadowF) {
        PROF_BEGIN(PROF_SHADOW)
        cameraP = &Hu3DCamera[0];
        GXInvalidateVtxCache();
        if(Hu3DShadowCamBit == HU3D_CAM0) {
            Hu3DShadow = &Hu3DShadowBuf[0];
            E2ShadowPass(0, TRUE);
        } else {
            for(cameraP = &Hu3DCamera[0], i=shadowCameraNo=0; i<HU3D_CAM_MAX; i++, cameraP++) {
                if(cameraP->fov == -1) {
                    continue;
                }
                if(Hu3DShadowCamBit & Hu3DCameraBit) {
                    shadowCameraNo = i;
                }
            }
            for(cameraP = &Hu3DCamera[0], Hu3DCameraNo=0; Hu3DCameraNo<HU3D_CAM_MAX; Hu3DCameraNo++, cameraP++) {
                if(cameraP->fov == -1) {
                    continue;
                }
                cameraBit = (1 << Hu3DCameraNo);
                Hu3DCameraBit = cameraBit;
                if(Hu3DShadowCamBit & Hu3DCameraBit) {
                    Hu3DShadow = &Hu3DShadowBuf[Hu3DCameraNo];
                    if(shadowCameraNo == Hu3DCameraNo) {
                        E2ShadowPass(Hu3DCameraNo, TRUE);
                    } else {
                        E2ShadowPass(Hu3DCameraNo, FALSE);
                    }
                }
            }
        }
        if(NoSyncF == FALSE) {
#ifdef TARGET_PC /* was PORT_GX, which only the GX SDK files are built with: this code was never compiled in */
            if(HuSysDeferDrawDoneEnabled() || PortDrawSkipping()) {
                GXFlush();
            } else {
                syncF = TRUE;
                GXSetDrawDone();
            }
#else
            syncF = TRUE;
            GXSetDrawDone();
#endif
        }
        PROF_END(PROF_SHADOW)
    }
    for(cameraP = &Hu3DCamera[0], Hu3DCameraNo=0; Hu3DCameraNo<HU3D_CAM_MAX; Hu3DCameraNo++, cameraP++) {
        if(cameraP->fov == -1) {
            continue;
        }
        GXInvalidateVtxCache();
        cameraBit = (1 << Hu3DCameraNo);
        Hu3DCameraBit = cameraBit;
        if(Hu3DShadowCamBit == HU3D_CAM0) {
            Hu3DShadow = &Hu3DShadowBuf[0];
        } else if(Hu3DShadowCamBit & Hu3DCameraBit) {
            Hu3DShadow = &Hu3DShadowBuf[Hu3DCameraNo];
        }
        for(projP=&Hu3DProjection[0], i=0; i<HU3D_PROJ_MAX; i++, projP++) {
            if(projP->anim) {
                MTXLookAt(projP->lookAtMtx, &projP->camPos, &projP->camUp, &projP->camTarget);
            }
        }
        if(Hu3DCameraNo == 0) {
            PROF_BEGIN(PROF_SPR)
            HuSprDispInit();
            HuSprExec(HUSPR_DRAWNO_BACK);
            PROF_END(PROF_SPR)
        }
#ifdef TARGET_PC
        PortWsCameraBegin(Hu3DCameraNo, cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH);
#endif
        if(FogData.fogType != GX_FOG_NONE) {
            GXSetFog(FogData.fogType, FogData.fogStart, FogData.fogEnd, cameraP->near, cameraP->far, FogData.fogColor);
        }
        for(layer=0; layer<HU3D_LAYER_MAX; layer++) {
            PROF_LAYER_BEGIN(layer)
            if(layerHook[layer]) {
                Hu3DCameraSet(Hu3DCameraNo, Hu3DCameraMtx);
                MTXInvXpose(Hu3DCameraMtx, Hu3DCameraMtxXPose);
                hookFunc = layerHook[layer];
                PROF_BEGIN(PROF_HOOK)
#ifdef TARGET_PC
                E2SkinHookJoin(hookFunc);
#endif
                hookFunc(layer);
                PROF_END(PROF_HOOK)
#ifdef TARGET_PC
                E2LightCacheBump();
#endif
            }
            if(layerNum[layer]) {
                Hu3DDrawPreInit();
                Hu3DCameraSet(Hu3DCameraNo, Hu3DCameraMtx);
                MTXInvXpose(Hu3DCameraMtx, Hu3DCameraMtxXPose);
                for(modelP=&Hu3DData[0], layerMdlNum=i=0; i<E2_MODEL_LIMIT; i++, modelP++) {
                    if(!modelP->hsf) {
                        continue;
                    }
                    if(modelP->attr & HU3D_ATTR_CAMERA) {
                        Hu3DCameraMotionExec(i);
                        continue;
                    }
                    if((modelP->attr & HU3D_ATTR_CAMERA_UPDATE) == HU3D_ATTR_CAMERA_UPDATE && modelP->motId != HU3D_MOTID_NONE) {
                        Hu3DMotionExec(i, modelP->motId, modelP->motWork.time, FALSE);
                    }
                    if(modelP->attr & HU3D_ATTR_NOUPDATE_ALL) {
                        continue;
                    }
                    if((modelP->cameraBit & cameraBit) == 0) {
                        continue;
                    }
                    if(modelP->layerNo != layer) {
                        continue;
                    }
#ifdef TARGET_PC
                    BOOL heldF = FALSE;
#endif
                    if(((modelP->attr & HU3D_ATTR_MOT_EXEC) == 0 && (modelP->attr & HU3D_ATTR_MOT_SLOW) == 0) ||
                        ((modelP->attr & HU3D_ATTR_MOT_SLOW) != 0 && (modelP->tick & 1) != 0)) {
                        PROF_BEGIN(PROF_MOTION)
                        vtxInvalidateF = FALSE;
                        modelP->motAttr &= ~HU3D_MOTATTR;
#ifdef TARGET_PC
                        const BOOL onceF = Hu3DMotionShapeOnce(i);
                        if(modelP->motId != HU3D_MOTID_NONE && !onceF && !Hu3DCrowdMotion(i)) {
#else
                        if(modelP->motId != HU3D_MOTID_NONE) {
#endif
                            Hu3DMotionExec(i, modelP->motId, modelP->motWork.time, FALSE);
                        }
                        if(modelP->motIdShift != HU3D_MOTID_NONE) {
                            Hu3DSubMotionExec(i);
                        }
                        if(modelP->motIdOvl != HU3D_MOTID_NONE) {
                            Hu3DMotionExec(i, modelP->motIdOvl, modelP->motOvlWork.time, TRUE);
                        }
                        if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
#ifdef TARGET_PC
                            if(!onceF)
#endif
                            ClusterMotionExec(modelP);
                            vtxInvalidateF = TRUE;
                        }
                        if(modelP->motIdShape != HU3D_MOTID_NONE) {
#ifdef TARGET_PC
                            if(onceF) {
                            } else
#endif
                            if(modelP->motId == HU3D_MOTID_NONE) {
                                Hu3DMotionExec(i, modelP->motIdShape, modelP->motShapeWork.time, FALSE);
                            } else {
                                Hu3DMotionExec(i, modelP->motIdShape, modelP->motShapeWork.time, TRUE);
                            }
                            vtxInvalidateF = TRUE;
                        }
#ifdef TARGET_PC
                        if ((modelP->attr & (HU3D_ATTR_ENVELOPE_OFF|HU3D_ATTR_HOOKFUNC)) == 0 || (modelP->attr & HU3D_ATTR_MOTION_MODEL)
                            || (e2PoseSeen[i].staleF && e2PoseSeen[i].hsf == modelP->hsf && !(modelP->attr & HU3D_ATTR_HOOKFUNC))) {
#else
                        if ((modelP->attr & (HU3D_ATTR_ENVELOPE_OFF|HU3D_ATTR_HOOKFUNC)) == 0 || (modelP->attr & HU3D_ATTR_MOTION_MODEL)) {
#endif
#ifdef TARGET_PC
                            if ((modelP->motIdShape != HU3D_MOTID_NONE || (modelP->attr & HU3D_ATTR_CLUSTER_ON) || modelP->hsf->cenvNum != 0)
                                && !PORT_SKIP_SKIN(modelP)) {
                            if(modelP->hsf->cenvNum != 0 && e2PoseOneCam) {
                                Mtx mv;
                                E2BuildModelViewMtx(mv, modelP);
                                heldF = E2PoseHidden(i, modelP, cameraP, mv);
                                e2PoseStat[1] += heldF;
                                if(heldF) {
                                    e2PoseSeen[i].staleF = TRUE;
                                }
                            }
                            if(!heldF) {
#endif
                            vtxInvalidateF = TRUE;
                            InitVtxParm(modelP->hsf);
                            if(modelP->motIdShape != HU3D_MOTID_NONE) {
                                ShapeProc(modelP->hsf);
                            }
                            if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
                                ClusterProc(modelP);
                            }
                            if(modelP->hsf->cenvNum) {
#ifdef TARGET_PC
                                Hu3DSkinAsync = 1; /* the vertex pass may go to the skinning helper */
                                EnvelopeProc(modelP->hsf);
                                Hu3DSkinAsync = 0;
                                E2PoseSeenSet(i, modelP);
#else
                                EnvelopeProc(modelP->hsf);
#endif
                            }
                            PPCSync();
#ifdef TARGET_PC
                            }
                            }
#endif
                        }
                        if(vtxInvalidateF) {
                            GXInvalidateVtxCache();
                        }
                        modelP->attr |= HU3D_ATTR_MOT_EXEC;
                        PROF_END(PROF_MOTION)
                    }
#ifdef TARGET_PC
                    if(e2CamViews && (modelP->attr & HU3D_ATTR_HOOKFUNC) && !Hu3DHookPlain((const void *)modelP->hookFunc)
                        && !Hu3DParticleViews(modelP)) {
                        Hu3DCamSync();
                    }
#endif
                    if(syncF && (modelP->attr & HU3D_ATTR_HOOKFUNC)) {
                        GXWaitDrawDone();
                        syncF = FALSE;
                    }
                    if ((modelP->attr & HU3D_ATTR_HOOK) == 0 &&
                        (0.0f != modelP->scale.x || 0.0f != modelP->scale.y || 0.0f != modelP->scale.z)) {
#ifdef TARGET_PC
                        Mtx final;
#else
                        Mtx temp;
                        Mtx final;
                        mtxRot(temp, modelP->rot.x, modelP->rot.y, modelP->rot.z);
                        mtxScaleCat(temp, modelP->scale.x, modelP->scale.y, modelP->scale.z);
                        mtxTransCat(temp, modelP->pos.x, modelP->pos.y, modelP->pos.z);
                        PSMTXConcat(Hu3DCameraMtx, temp, final);
                        PSMTXConcat(final, modelP->mtx, final);
#endif
#ifdef TARGET_PC
                        if(heldF && !E2PoseHasHook(modelP->hsf)) {
                            e2PoseStat[2]++;
                        } else if((modelP->attr & HU3D_ATTR_HOOKFUNC) && Hu3DHookIdle(modelP)) {
                            /* it would draw nothing and change nothing */
                        } else if(!PORT_SKIP_MODEL(modelP))
                        {
                        E2BuildModelViewMtx(final, modelP);
#endif
                        PROF_BEGIN(PROF_DRAW)
#ifdef TARGET_PC
                        if(!(modelP->attr & HU3D_ATTR_HOOKFUNC)) {
                            Hu3DCullBegin(cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far); /* the projection Hu3DCameraSet made */
                        }
#endif
                        Hu3DDraw(modelP, final, &modelP->scale);
#ifdef TARGET_PC
                        Hu3DCullEnd();
#endif
                        PROF_END(PROF_DRAW)
                        PROF_MODEL_DRAWN()
#ifdef TARGET_PC
                        }
#endif
                    }
                    modelP->tick++;
                    layerMdlNum++;
                    if(layerMdlNum >= layerNum[layer]) {
                        break;
                    }
                }
                PROF_BEGIN(PROF_POST)
#ifdef TARGET_PC
                Hu3DCrowdFlush();
                Hu3DCullPost(cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
#endif
                Hu3DDrawPost();
                PROF_END(PROF_POST)
            }
            if(layerHook[layer+HU3D_LAYER_HOOK_POST]) {
                Hu3DCameraSet(Hu3DCameraNo, Hu3DCameraMtx);
                MTXInvXpose(Hu3DCameraMtx, Hu3DCameraMtxXPose);
                hookFunc = layerHook[layer+HU3D_LAYER_HOOK_POST];
                PROF_BEGIN(PROF_HOOK)
#ifdef TARGET_PC
                E2SkinHookJoin(hookFunc);
#endif
                hookFunc(layer+HU3D_LAYER_HOOK_POST);
                PROF_END(PROF_HOOK)
#ifdef TARGET_PC
                E2LightCacheBump();
#endif
            }
            PROF_LAYER_END(layer)
        }
#ifdef TARGET_PC
        if(!PortDrawSkipping()) {
            Hu3DCrowdView();
        }
#endif
        if(!NoSyncF) {
#ifdef TARGET_PC /* was PORT_GX, which only the GX SDK files are built with: this code was never compiled in */
            if (PortDrawSkipping()) {
            } else if (HuSysDeferDrawDoneEnabled()) {
                s16 j;
                BOOL moreCams = FALSE;
                for (j = Hu3DCameraNo + 1; j < HU3D_CAM_MAX; j++) {
                    if (Hu3DCamera[j].fov != -1) {
                        moreCams = TRUE;
                        break;
                    }
                }
                if (moreCams && Hu3DCamLazy()) {
                    e2CamViews++;
                    GXFlush();
                } else if (moreCams) {
                    if (syncF) {
                        GXWaitDrawDone();
                    }
                    syncF = TRUE;
                    Hu3DSettle(HU3D_SETTLE_DRAWDONE); /* before another draw-done is set */
                    GXSetDrawDone();
                } else {
                    GXFlush();
                }
            } else {
                syncF = TRUE;
                GXSetDrawDone();
            }
#else
            syncF = TRUE;
            GXSetDrawDone();
#endif
        }
    }
#ifdef TARGET_PC /* was PORT_GX, which only the GX SDK files are built with: this code was never compiled in */
    if (syncF && HuSysDeferDrawDoneEnabled()) {
        GXWaitDrawDone();
        syncF = FALSE;
    }
    e2CamViews = 0; /* the next picture waits for this one as a whole */
#endif
#ifdef TARGET_PC
    PortWsCameraEnd();
#endif
    PROF_BEGIN(PROF_SPR)
    HuSprDispInit();
    HuSprExec(HUSPR_DRAWNO_FRONT);
    PROF_END(PROF_SPR)
    for(modelP=&Hu3DData[0], i=0; i<E2_MODEL_LIMIT; i++, modelP++) {
        if(!modelP->hsf) {
            continue;
        }
        if ((modelP->motId != HU3D_MOTID_NONE || (modelP->attr & HU3D_ATTR_CLUSTER_ON) != 0 || modelP->motIdShape != HU3D_MOTID_NONE) &&
            (Hu3DPauseF == 0 || (modelP->attr & HU3D_ATTR_NOPAUSE) != 0)) {
            Hu3DMotionNext(i);
        }
    }
    HuSprFinish();
    Hu3DAnimExec();
#ifdef TARGET_PC
    E2SettleEnd();      /* at the latest here */
    Hu3DSkinFrameEnd(); /* nothing of this picture's skinning is left when the game runs again */
    HuMemDeferClose();  /* the queued frees (MP5_DEFER_FREE): the last picture has been settled long ago */
#endif
    HuPerfEnd(HUPERF_USR1);
    (void)hookFunc;
}

void Hu3DAllKill(void)
{
    s16 i;
    Hu3DModelAllKill();
    Hu3DMotionAllKill();
    Hu3DCameraAllKill();
    Hu3DLightAllKill();
    Hu3DAnimAllKill();
#ifdef BYTESWAPPING
    /* the .inc data is swapped in place by HuSprAnimRead: never read it a second time */
    if(reflectAnim[0] != reflectAnimInit) {
        HuSprAnimKill(reflectAnim[0]);
    }
    reflectAnim[0] = reflectAnimInit;
#else
    if(reflectAnim[0] != (void *)refMapData0) {
        HuMemDirectFree(reflectAnim[0]);
    }
    reflectAnim[0] = HuSprAnimRead(refMapData0);
#endif
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if(Hu3DShadowBuf[i].buf) {
            HuMemDirectFree(Hu3DShadowBuf[i].buf);
            Hu3DShadowBuf[i].buf = NULL;
        }
    }
    shadowNum = 0;
    Hu3DShadowF = 0;
    Hu3DFogClear();
    for(i=0; i<HU3D_LAYER_MAX; i++) {
        layerNum[i] = 0;
    }
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        layerHook[i] = NULL;
    }
    for(i=0; i<HU3D_PROJ_MAX; i++) {
        if(Hu3DProjection[i].anim) {
            Hu3DProjectionKill(i);
        }
        Hu3DProjection[i].anim = NULL;
    }
    Hu3DAmbColorSet(1, 1, 1);
    Hu3DBGColorSet(0, 0, 0);
    NoSyncF = FALSE;
#ifdef TARGET_PC
    Hu3DLodSceneEnd();
#endif
}

void Hu3DBGColorSet(u8 r, u8 g, u8 b)
{
    BGColor.r = r;
    BGColor.g = g;
    BGColor.b = b;
}

void Hu3DLayerHookSet(s16 layerNo, HU3DLAYERHOOK hook)
{
    layerHook[layerNo] = hook;
}

void Hu3DLayerHookReset(s16 layerNo)
{
    layerHook[layerNo] = NULL;
}

void Hu3DPauseSet(BOOL pauseF)
{
    Hu3DPauseF = pauseF;
}

void Hu3DNoSyncSet(BOOL noSync)
{
    NoSyncF = noSync;
}

#ifdef TARGET_PC
typedef struct WsBackVtx_s {
    s16 vtx;
    s16 st;
    s16 vtxIn;      /* the neighbour towards the middle, on the same face */
    s16 stIn;
} WSBACKVTX;
#define WS_BACK_MAX 256

static void Hu3DWsBackdropBox(HSFOBJECT *objP)   /* the mesh's box takes in all its vertices */
{
    HuVecF *vtx = objP->mesh.vertex->data;
    int i;
    for(i=0; i<objP->mesh.vertex->count; i++) {
        HuVecF *p = &vtx[i], *lo = &objP->mesh.mesh.min, *hi = &objP->mesh.mesh.max;
        if(p->x < lo->x) lo->x = p->x;
        if(p->y < lo->y) lo->y = p->y;
        if(p->z < lo->z) lo->z = p->z;
        if(p->x > hi->x) hi->x = p->x;
        if(p->y > hi->y) hi->y = p->y;
        if(p->z > hi->z) hi->z = p->z;
    }
}

/* 16:9: extends one painted backdrop to both sides: the outer vertices of the mesh go on in the direction of the last strip, the texture goes on with them
 * (mirrored where it was clamped).  In the 4:3 part of the picture nothing changes, except for textures that cannot be mirrored: those are stretched. */
/* rows != 0 (PORT_WSB_EXTEND_ROWS, for slanted edges such as a floor that widens towards the back): the outer vertices are those at either end of their own
 * row (same material, height and depth), and they move 'ext' units along the row. */
static void Hu3DWsBackdropExtend(HSFDATA *hsf, HSFOBJECT *objP, float ext, int rows)
{
    static WSBACKVTX edge[WS_BACK_MAX];
    HSFFACE *faceP;
    HuVecF *vtx;
    HuVec2f *st;
    float uMin = 1.0e9f, uMax = -1.0e9f;
    BOOL uvF = TRUE;
    int num = 0;
    int f, i, j, k;
    if(!objP->mesh.face || !objP->mesh.vertex || objP->mesh.cenvNum) {
        return;
    }
    vtx = objP->mesh.vertex->data;
    if(!objP->mesh.st) {     /* a plain coloured board: wider about its middle */
        HuVecF *lo = &objP->mesh.mesh.min, *hi = &objP->mesh.mesh.max;
        float cx = 0.5f*(lo->x+hi->x);
        if(hi->x-lo->x < 500.0f) {
            return;
        }
        for(i=0; i<objP->mesh.vertex->count; i++) {
            vtx[i].x = cx+(vtx[i].x-cx)*(1.0f+2.0f*ext);
        }
        lo->x = cx+(lo->x-cx)*(1.0f+2.0f*ext);
        hi->x = cx+(hi->x-cx)*(1.0f+2.0f*ext);
        return;
    }
    if((objP->mesh.mesh.max.x-objP->mesh.mesh.min.x)*objP->mesh.base.scale.x < 500.0f) {
        return;     /* a small object that has a backdrop's name (m565: the star at the player is a "cyl1" too) */
    }
    st = objP->mesh.st->data;
    for(faceP=objP->mesh.face->data, f=0; f<objP->mesh.face->count; f++, faceP++) {
        int type = faceP->typeSrc & 7;
        if(type != 2 && type != 3) {
            return;     /* the listed boards are made of triangles and quads */
        }
        for(i=0; i<((type == 2) ? 3 : 4); i++) {
            float u;
            if(faceP->index[i].st < 0) {
                return;
            }
            u = st[faceP->index[i].st].x;
            if(u < uMin) uMin = u;
            if(u > uMax) uMax = u;
        }
        for(i=0; i<hsf->material[faceP->mat & 0xFFF].attrNum; i++) {
            HSFATTRIBUTE *attrP = &hsf->attribute[hsf->material[faceP->mat & 0xFFF].attr[i]];
            HSFBITMAP *bmpP = attrP->bitmap;
            if(attrP->wrapS == 0 && (!bmpP || (bmpP->sizeX & (bmpP->sizeX-1)) || (bmpP->sizeY & (bmpP->sizeY-1)))) {
                uvF = FALSE;
            }
        }
    }
    if(uMax-uMin < 0.01f) {
        return;
    }
    for(faceP=objP->mesh.face->data, f=0; f<objP->mesh.face->count; f++, faceP++) {
        int cnt = ((faceP->typeSrc & 7) == 2) ? 3 : 4;
        for(i=0; i<cnt; i++) {
            HuVec2f *a = &st[faceP->index[i].st];
            int best = -1;
            float bestDv = 1.0e9f;
            if(rows) {
                HuVecF *p = &vtx[faceP->index[i].vertex];
                HSFFACE *otherP = objP->mesh.face->data;
                int left = 0, right = 0, g;
                for(g=0; g<objP->mesh.face->count; g++, otherP++) {
                    if(otherP->mat != faceP->mat) {
                        continue;
                    }
                    for(j=0; j<(((otherP->typeSrc & 7) == 2) ? 3 : 4); j++) {
                        HuVecF *q = &vtx[otherP->index[j].vertex];
                        if(fabsf(q->y-p->y) < 1.0f && fabsf(q->z-p->z) < 1.0f) {
                            if(q->x < p->x-1.0f) left = 1;
                            if(q->x > p->x+1.0f) right = 1;
                        }
                    }
                }
                if(left && right) {
                    continue;
                }
                for(j=0; j<cnt; j++) {
                    HuVecF *q = &vtx[faceP->index[j].vertex];
                    if(fabsf(q->y-p->y) < 1.0f && fabsf(q->z-p->z) < 1.0f && fabsf(q->x-p->x) > 1.0f) {
                        best = j;
                    }
                }
            } else {
                if(a->x > uMin+0.002f && a->x < uMax-0.002f) {
                    continue;
                }
                for(j=0; j<cnt; j++) {
                    HuVec2f *b = &st[faceP->index[j].st];
                    float dv = fabsf(b->y-a->y);
                    if(fabsf(b->x-a->x) > 0.01f && dv < bestDv) {
                        best = j;
                        bestDv = dv;
                    }
                }
            }
            for(k=0; k<num; k++) {
                if(edge[k].vtx == faceP->index[i].vertex && edge[k].st == faceP->index[i].st) {
                    break;
                }
            }
            if(best < 0 || k < num) {
                continue;
            }
            if(num == WS_BACK_MAX) {
                return;
            }
            edge[num].vtx = faceP->index[i].vertex;
            edge[num].st = faceP->index[i].st;
            edge[num].vtxIn = faceP->index[best].vertex;
            edge[num].stIn = faceP->index[best].st;
            num++;
        }
    }
    /* the targets first, from untouched data; then the writes (a one-strip board has its outer vertices as each other's neighbours) */
    {
        static HuVecF newVtx[WS_BACK_MAX];
        static HuVec2f newSt[WS_BACK_MAX];
        for(k=0; k<num; k++) {
            HuVecF *p = &vtx[edge[k].vtx], *q = &vtx[edge[k].vtxIn];
            HuVec2f *a = &st[edge[k].st], *b = &st[edge[k].stIn];
            float t = rows ? ext/fabsf(p->x-q->x) : ext*(uMax-uMin)/fabsf(a->x-b->x);
            newVtx[k].x = p->x+(p->x-q->x)*t;
            newVtx[k].y = p->y+(p->y-q->y)*t;
            newVtx[k].z = p->z+(p->z-q->z)*t;
            newSt[k].x = uvF ? a->x+(a->x-b->x)*t : a->x;
            newSt[k].y = uvF ? a->y+(a->y-b->y)*t : a->y;
        }
        for(k=0; k<num; k++) {
            vtx[edge[k].vtx] = newVtx[k];
            st[edge[k].st] = newSt[k];
        }
    }
    Hu3DWsBackdropBox(objP);
    if(uvF) {
        for(faceP=objP->mesh.face->data, f=0; f<objP->mesh.face->count; f++, faceP++) {
            for(i=0; i<hsf->material[faceP->mat & 0xFFF].attrNum; i++) {
                HSFATTRIBUTE *attrP = &hsf->attribute[hsf->material[faceP->mat & 0xFFF].attr[i]];
                if(attrP->wrapS == 0) {
                    attrP->wrapS = HSF_WRAP_WS_MIRROR;
                }
            }
        }
    }
    if(MP5_TEST_ENV("MP5_WS_LOG")) {
        OSReport("[ws] backdrop %s: %d edge vertices, %s\n", objP->name, num, uvF ? "texture goes on" : "stretched");
    }
}

static void *wsBackMade[2];   /* the buffers of the last mirrored mesh of the model being loaded: a further row may work on the same mesh */

static int Hu3DWsMirrorTake(const HuVecF *vtx, const HSFFACEINDEX *const *idx, int num, const PortWsBackRow *row, int axis, float plane)
{
    BOOL nearF = FALSE, allF = TRUE, outF = row->part <= 0.0f;
    int i;
    for(i=0; i<num; i++) {
        const HuVecF *p = &vtx[idx[i]->vertex];
        if(fabsf((&p->x)[axis]-plane) < row->ext) nearF = TRUE; else allF = FALSE;
        if(fabsf(p->x) >= row->part) outF = TRUE;
    }
    return (row->mode == PORT_WSB_ACROSS_X ? allF : nearF) && outF;
}

/* 16:9: the outer strip of a mesh once more, mirrored at the mesh's end: for scenery whose texture does not end where the mesh ends.  Only faces and vertices are
 * added (they share normals, colours and texture coordinates with the originals), next to the faces of the same material, so there is no further material change. */
static void Hu3DWsBackdropMirror(HSFDATA *hsf, HSFOBJECT *objP, const PortWsBackRow *row)
{
    void **made = wsBackMade;
    int axis = (row->mode == PORT_WSB_MIRROR_Z) ? 2 : (row->mode == PORT_WSB_MIRROR_Y) ? 1 : 0;
    HSFBUFFER *vtxBuf = objP->mesh.vertex, *faceBuf = objP->mesh.face;
    HuVecF *vtx, *vtxNew;
    HSFFACE *face, *faceNew, *outP;
    float plane[2] = { 1.0e30f, -1.0e30f }, about[2];
    s16 *map;
    int faceMax = 0, vtxNum, f, i, j, sd, run, pass;
    if(!vtxBuf || !faceBuf || vtxBuf->count <= 0 || vtxBuf->count > 10000 || objP->mesh.cenvNum || objP->mesh.shapeNum || objP->mesh.clusterNum) {
        return;
    }
    vtx = vtxBuf->data;
    face = faceBuf->data;
    for(f=0; f<faceBuf->count; f++) {
        int type = face[f].typeSrc & HSF_FACE_MASK;
        int num = (type == HSF_FACE_TRISTRIP) ? 3+face[f].strip.count : (type == HSF_FACE_QUAD) ? 4 : 3;
        if(type < HSF_FACE_TRI || type > HSF_FACE_TRISTRIP) {
            return;
        }
        if(row->mat >= 0 && (face[f].mat & 0xFFF) != row->mat) {
            continue;
        }
        for(i=0; i<num; i++) {
            const HSFFACEINDEX *q = (i < 3 || type != HSF_FACE_TRISTRIP) ? &face[f].index[i] : &face[f].strip.data[i-3];
            float a = (&vtx[q->vertex].x)[axis];
            if(a < plane[0]) plane[0] = a;
            if(a > plane[1]) plane[1] = a;
        }
        faceMax += (type == HSF_FACE_TRISTRIP) ? 1+face[f].strip.count : 1;
    }
    if(faceMax == 0 || faceBuf->count+2*faceMax > 30000 || plane[1]-plane[0] < row->ext) {   /* narrower than the strip: another mesh of the same name */
        return;
    }
    for(sd=0; sd<2; sd++) {
        about[sd] = (row->mode == PORT_WSB_ACROSS_X) ? plane[0]+plane[1] : 2.0f*plane[sd];
    }
    vtxNew = HuMemDirectMallocNum(HEAP_MODEL, vtxBuf->count*3*sizeof(HuVecF), (u32)hsf);
    faceNew = HuMemDirectMallocNum(HEAP_MODEL, (faceBuf->count+2*faceMax)*sizeof(HSFFACE), (u32)hsf);
    map = HuMemDirectMallocNum(HEAP_MODEL, vtxBuf->count*2*sizeof(s16), (u32)hsf);
    if(!vtxNew || !faceNew || !map) {
        if(vtxNew) HuMemDirectFree(vtxNew);
        if(faceNew) HuMemDirectFree(faceNew);
        if(map) HuMemDirectFree(map);
        return;
    }
    memcpy(vtxNew, vtx, vtxBuf->count*sizeof(HuVecF));
    for(i=0; i<vtxBuf->count*2; i++) {
        map[i] = -1;
    }
    vtxNum = vtxBuf->count;
    outP = faceNew;
    for(run=0, f=0; f<faceBuf->count; f++) {
        *outP++ = face[f];
        if(f+1 < faceBuf->count && (face[f+1].mat & 0xFFF) == (face[f].mat & 0xFFF)) {
            continue;
        }
        if(row->mat >= 0 && (face[f].mat & 0xFFF) != row->mat) {
            run = f+1;
            continue;
        }
        for(pass=0; pass<2; pass++) {   /* the quads and the triangles apart: one list each */
            for(j=run; j<=f; j++) {
                int type = face[j].typeSrc & HSF_FACE_MASK;
                int part, partNum = (type == HSF_FACE_TRISTRIP) ? 1+face[j].strip.count : 1;
                int num = (type == HSF_FACE_QUAD) ? 4 : 3;
                if((type == HSF_FACE_QUAD) != (pass == 0)) {
                    continue;
                }
                for(part=0; part<partNum; part++) {
                    const HSFFACEINDEX *q[4];
                    if(part == 0) {
                        for(i=0; i<num; i++) {
                            q[i] = &face[j].index[i];
                        }
                    } else {   /* a strip goes on with corner 2, corner 1, then its list */
                        const HSFFACEINDEX *s = face[j].strip.data;
                        q[0] = (part == 1) ? &face[j].index[2] : (part == 2) ? &face[j].index[1] : &s[part-3];
                        q[1] = (part == 1) ? &face[j].index[1] : &s[part-2];
                        q[2] = &s[part-1];
                        if(!(part & 1)) {
                            const HSFFACEINDEX *t = q[0];
                            q[0] = q[1];
                            q[1] = t;
                        }
                    }
                    for(sd=0; sd<2; sd++) {
                        if(!(row->side & (1 << sd)) || !Hu3DWsMirrorTake(vtx, q, num, row, axis, plane[sd])) {
                            continue;
                        }
                        *outP = face[j];
                        outP->typeSrc = (face[j].typeSrc & ~HSF_FACE_MASK)|((num == 4) ? HSF_FACE_QUAD : HSF_FACE_TRI);
                        for(i=0; i<num; i++) {
                            HSFFACEINDEX *d = &outP->index[(i == 1) ? 2 : (i == 2) ? 1 : i];   /* the other way round, or it would be culled */
                            s16 *m = &map[q[i]->vertex*2+sd];
                            if(*m < 0) {
                                vtxNew[vtxNum] = vtx[q[i]->vertex];
                                (&vtxNew[vtxNum].x)[axis] = about[sd]-(&vtx[q[i]->vertex].x)[axis];
                                *m = vtxNum++;
                            }
                            *d = *q[i];
                            d->vertex = *m;
                        }
                        if(num == 3) {
                            outP->index[3] = outP->index[2];
                        }
                        outP++;
                    }
                }
            }
        }
        run = f+1;
    }
    HuMemDirectFree(map);
    if(MP5_TEST_ENV("MP5_WS_LOG")) {
        OSReport("[ws] backdrop %s: mirrored at %.0f %.0f, %d faces, %d vertices more\n", objP->name, plane[0], plane[1],
            (int)(outP-faceNew)-faceBuf->count, vtxNum-vtxBuf->count);
    }
    if(vtx == made[0]) HuMemDirectFree(vtx);
    if(face == made[1]) HuMemDirectFree(face);
    made[0] = vtxBuf->data = vtxNew;
    made[1] = faceBuf->data = faceNew;
    vtxBuf->count = vtxNum;
    faceBuf->count = outP-faceNew;
    Hu3DWsBackdropBox(objP);
}

/* 16:9: larger about its middle, or its upper part moved up */
static void Hu3DWsBackdropMove(HSFOBJECT *objP, const PortWsBackRow *row)
{
    HuVecF lo = { 1.0e30f, 1.0e30f, 1.0e30f }, hi = { -1.0e30f, -1.0e30f, -1.0e30f };
    HuVecF *vtx;
    int i;
    if(!objP->mesh.vertex || objP->mesh.cenvNum) {
        return;
    }
    vtx = objP->mesh.vertex->data;
    for(i=0; i<objP->mesh.vertex->count; i++) {
        if(vtx[i].x < lo.x) lo.x = vtx[i].x;
        if(vtx[i].x > hi.x) hi.x = vtx[i].x;
        if(vtx[i].y < lo.y) lo.y = vtx[i].y;
        if(vtx[i].y > hi.y) hi.y = vtx[i].y;
    }
    for(i=0; i<objP->mesh.vertex->count; i++) {
        if(row->mode == PORT_WSB_OUT_X) {
            if(vtx[i].x > row->part) vtx[i].x += row->ext;
            if(vtx[i].x < -row->part) vtx[i].x -= row->ext;
        } else if(row->mode == PORT_WSB_SCALE) {
            vtx[i].x += (vtx[i].x-0.5f*(lo.x+hi.x))*row->ext;
            vtx[i].y += (vtx[i].y-0.5f*(lo.y+hi.y))*row->ext;
        } else if(vtx[i].y >= lo.y+row->part*(hi.y-lo.y)) {
            vtx[i].y += row->ext;
        }
    }
    Hu3DWsBackdropBox(objP);
}

static void Hu3DWsBackdropWiden(HSFDATA *hsf)
{
    static int off = -1;
    const char *ovl = PortWsOvlName((int)omcurovl);
    const PortWsBackRow *rowP;
    int row, i;
    if(off < 0) {
        const char *e = MP5_TEST_ENV("MP5_WS_BACKDROP");   /* 0: as in the files, for before/after pictures */
        off = e && *e == '0';
    }
    if(off || !hsf || PortWsGetMode() == 0) {
        return;
    }
    wsBackMade[0] = wsBackMade[1] = NULL;
    if(MP5_TEST_ENV("MP5_WS_MESHLOG")) {   /* finding rows for kBackdrop: every mesh of every model loaded */
        for(i=0; i<hsf->objectNum; i++) {
            HSFOBJECT *o = &hsf->object[i];
            if(o->type == HSF_OBJ_MESH && o->name) {
                fprintf(stderr, "[wsmesh] %s %s min %.0f %.0f %.0f max %.0f %.0f %.0f pos %.0f %.0f %.0f scale %.2f faces %d\n", ovl ? ovl : "?", o->name,
                        o->mesh.mesh.min.x, o->mesh.mesh.min.y, o->mesh.mesh.min.z, o->mesh.mesh.max.x, o->mesh.mesh.max.y, o->mesh.mesh.max.z,
                        o->mesh.base.pos.x, o->mesh.base.pos.y, o->mesh.base.pos.z, o->mesh.base.scale.x, (int)o->mesh.face->count);
            }
        }
    }
    for(row=0; (rowP = PortWsBackdrop(ovl, row)) != NULL; row++) {
        for(i=0; i<hsf->objectNum; i++) {
            HSFOBJECT *objP = &hsf->object[i];
            if(objP->type != HSF_OBJ_MESH || !objP->name || strcmp(objP->name, rowP->obj) != 0) {
                continue;
            }
            if(rowP->mode == PORT_WSB_EXTEND && rowP->mat >= 0 && (!objP->mesh.face || objP->mesh.face->count != rowP->mat)) {
                continue;
            }
            if(rowP->mode == PORT_WSB_EXTEND || rowP->mode == PORT_WSB_EXTEND_ROWS) {
                Hu3DWsBackdropExtend(hsf, objP, rowP->ext, rowP->mode == PORT_WSB_EXTEND_ROWS);
            } else if(rowP->mode == PORT_WSB_SCALE || rowP->mode == PORT_WSB_UP || rowP->mode == PORT_WSB_OUT_X) {
                Hu3DWsBackdropMove(objP, rowP);
            } else {
                Hu3DWsBackdropMirror(hsf, objP, rowP);
            }
        }
    }
}
#endif

#ifdef TARGET_PC
extern void Hu3DMotionPlanForget(HU3DMODELID modelId);
#endif

HU3DMODELID Hu3DModelCreate(void *data)
{
    HU3DMODEL *modelP;
    s16 modelId;
    s16 i;
    for(modelP=&Hu3DData[0], modelId=0; modelId<HU3D_MODEL_MAX; modelId++, modelP++) {
        if(!modelP->hsf) {
            break;
        }
    }
    if(modelId == HU3D_MODEL_MAX) {
        OSReport("Error: Create Model Over!\n");
        return HU3D_MODELID_NONE;
    }
    modelP->hsf = LoadHSF(data);
#ifdef TARGET_PC
    Hu3DMotionPlanForget(modelId);
    E2PoseForget(modelId);
#endif
#ifdef TARGET_PC
    E2ModelHiGrow(modelId);
    Hu3DWsBackdropWiden(modelP->hsf);
#endif
    modelP->mallocNo = Hu3DMallocNo = (u32)modelP->hsf;
    modelP->attr = HU3D_ATTR_NONE;
    modelP->motAttr = HU3D_MOTATTR_NONE;
    modelP->projBit = 0;
    MakeDisplayList(modelId, modelP->mallocNo);
    modelP->motWork.speed = 1.0f;
    for(i=0; i<HU3D_CLUSTER_MAX; i++) {
        modelP->motIdCluster[i] = HU3D_MOTID_NONE;
    }
    modelP->motIdOvl = HU3D_MOTID_NONE;
    modelP->motIdShift = HU3D_MOTID_NONE;
    modelP->motIdShape = HU3D_MOTID_NONE;
    modelP->motWork.time = 0.0f;
    modelP->timingHook = NULL;
    modelP->matHook = NULL;
    if(modelP->hsf->motionNum) {
        modelP->attr |= HU3D_ATTR_MOTION_MODEL;
        modelP->motId = modelP->motIdSrc = Hu3DMotionModelCreate(modelId);
        if(modelP->hsf->cenvNum) {
            Hu3DMotionExec(modelId, modelP->motId, 0, FALSE);
            EnvelopeProc(modelP->hsf);
            PPCSync();
        }
        if(modelP->hsf->clusterNum) {
            Hu3DMotionClusterSet(modelId, modelP->motId);
        }
        if(modelP->hsf->shapeNum) {
            Hu3DMotionShapeSet(modelId, modelP->motId);
        }
        modelP->motWork.start = 0;
        modelP->motWork.end = Hu3DMotionMaxTimeGet(modelId);
    } else {
        modelP->motIdSrc = modelP->motId = HU3D_MOTID_NONE;
    }
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1;
    modelP->cameraBit = HU3D_CAM_ALL;
    modelP->layerNo = 0;
    modelP->hookData = NULL;
    modelP->lightNum = 0;
    modelP->hiliteIdx = 0;
    modelP->ambR = modelP->ambG = modelP->ambB = 1;
    modelP->reflectType = HU3D_REFLECT_TYPE_NONE;
    modelP->linkMdlId = HU3D_MODELID_NONE;
    for(i=0; i<HU3D_MODEL_LLIGHT_MAX; i++) {
        modelP->lLightId[i] = HU3D_LIGHTID_NONE;
    }
    modelP->camInfoBit = 0;
    modelP->tick = modelId;
    MTXIdentity(modelP->mtx);
    layerNum[0]++;
    if(modelP->hsf->sceneNum && (modelP->hsf->scene->fogStart || modelP->hsf->scene->fogEnd)) {
        Hu3DFogSet(modelP->hsf->scene->fogStart, modelP->hsf->scene->fogEnd, modelP->hsf->scene->fogColor.r, modelP->hsf->scene->fogColor.g, modelP->hsf->scene->fogColor.b);
    }
    return modelId;
}

HU3DMODELID Hu3DModelLink(HU3DMODELID linkMdlId)
{
    MDL_HSF_GUARD(linkMdlId, -1)
    HU3DMODEL *linkModelP = &Hu3DData[linkMdlId];
    HU3DMODEL *modelP;
    HSFOBJECT *objtop;
    s16 i;
    s16 modelId;
    for(modelP=&Hu3DData[0], modelId=0; modelId<HU3D_MODEL_MAX; modelId++, modelP++) {
        if(!modelP->hsf) {
            break;
        }
    }
    if(modelId == HU3D_MODEL_MAX) {
        return HU3D_MODELID_NONE;
    }
    modelP->hsfLink = linkModelP->hsf;
#ifdef TARGET_PC
    if(linkModelP->linkMdlId != HU3D_MODELID_NONE) {
        /* a link of a link (m525): the data they all share is the first model's.  The other link's own HSFDATA goes with that link, and killing this
         * one then freed it, and the first model's file that it names, a second time. */
        modelP->hsfLink = linkModelP->hsfLink;
    }
#endif
#ifdef TARGET_PC
    Hu3DMotionPlanForget(modelId);
    E2PoseForget(modelId);
#endif
    modelP->hsf = HuMemDirectMalloc(HEAP_MODEL, sizeof(HSFDATA));
#ifdef TARGET_PC
    E2ModelHiGrow(modelId);
#endif
    modelP->mallocNoLink = (u32)modelP->hsf;
    *modelP->hsf = *linkModelP->hsf;
    objtop = Hu3DObjDuplicate(modelP->hsf, modelP->mallocNoLink);
    modelP->hsf->root = (HSFOBJECT *)((char *)objtop+((u32)modelP->hsf->root-(u32)modelP->hsf->object));
    modelP->hsf->object = objtop;
    Hu3DAttrDuplicate(modelP->hsf, modelP->mallocNoLink);
    Hu3DMatDuplicate(modelP->hsf, modelP->mallocNoLink);
    modelP->mallocNo = linkModelP->mallocNo;
    modelP->attr = linkModelP->attr;
    if(linkModelP->attr & HU3D_ATTR_SHADOW) {
        shadowNum++;
    }
    linkModelP->attr |= HU3D_ATTR_LINK;
    modelP->motAttr = linkModelP->motAttr;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1;
    modelP->motId = linkModelP->motId;
    if(modelP->motId != HU3D_MOTID_NONE) {
        modelP->motWork.start = 0;
        modelP->motWork.end = Hu3DMotionMaxTimeGet(modelId);
    }
    modelP->motIdShift = modelP->motIdOvl = HU3D_MOTID_NONE;
    modelP->motIdShape = linkModelP->motIdShape;
    modelP->motShapeWork.time = 0;
    modelP->motShapeWork.speed = linkModelP->motShapeWork.speed;
    modelP->motShapeWork.start = linkModelP->motShapeWork.start;
    modelP->motShapeWork.end = linkModelP->motShapeWork.end;
    for(i=0; i<HU3D_CLUSTER_MAX; i++) {
        modelP->motIdCluster[i] = linkModelP->motIdCluster[i];
        if(modelP->motIdCluster[i] != HU3D_MOTID_NONE) {
            modelP->clusterTime[i] = 0;
            modelP->clusterSpeed[i] = linkModelP->clusterSpeed[i];
            modelP->clusterAttr[i] = linkModelP->clusterAttr[i];
            modelP->attr |= HU3D_ATTR_CLUSTER_ON;
            ClusterAdjustObject(modelP->hsf, Hu3DMotion[modelP->motIdCluster[i]].hsf);
        }
    }
    modelP->motWork.time = linkModelP->motWork.time;
    modelP->motWork.speed = linkModelP->motWork.speed;
    modelP->motIdSrc = HU3D_MOTID_NONE;
    modelP->cameraBit = HU3D_CAM_ALL;
    modelP->layerNo = 0;
    modelP->hookData = NULL;
    modelP->lightNum = 0;
    modelP->hiliteIdx = 0;
    modelP->projBit = 0;
    modelP->ambR = modelP->ambG = modelP->ambB = 1;
    modelP->reflectType = HU3D_REFLECT_TYPE_NONE;
    modelP->linkMdlId = linkMdlId;
    for(i=0; i<HU3D_MODEL_LLIGHT_MAX; i++) {
        modelP->lLightId[i] = HU3D_LIGHTID_NONE;
    }
    modelP->camInfoBit = 0;
    MTXIdentity(modelP->mtx);
    layerNum[0]++;
    return modelId;
}

HU3DMODELID Hu3DHookFuncCreate(HU3DMODELHOOK hookFunc)
{
    HU3DMODEL *modelP;
    s16 i;
    s16 modelId;
    for(modelP=&Hu3DData[0], modelId=0; modelId<HU3D_MODEL_MAX; modelId++, modelP++) {
        if(!modelP->hsf) {
            break;
        }
    }
    if(modelId == HU3D_MODEL_MAX) {
        return HU3D_MODELID_NONE;
    }
    modelP->hookFunc = hookFunc;
#ifdef TARGET_PC
    E2ModelHiGrow(modelId);
#endif
    modelP->mallocNo = modelId+HOOKFUNC_MALLOCNO;
    modelP->attr = HU3D_ATTR_HOOKFUNC;
    modelP->motAttr = HU3D_MOTATTR_NONE;
    modelP->pos.x = modelP->pos.y = modelP->pos.z = 0;
    modelP->rot.x = modelP->rot.y = modelP->rot.z = 0;
    modelP->scale.x = modelP->scale.y = modelP->scale.z = 1;
    modelP->motId = modelP->motIdShift = modelP->motIdOvl = modelP->motIdShape = HU3D_MOTID_NONE;
    for(i=0; i<HU3D_CLUSTER_MAX; i++) {
        modelP->motIdCluster[i] = HU3D_MOTID_NONE;
    }
    modelP->motWork.time = 0;
    modelP->motWork.speed = 1;
    modelP->motIdSrc = HU3D_MOTID_NONE;
    modelP->timingHook = NULL;
    modelP->matHook = NULL;
    modelP->cameraBit = HU3D_CAM_ALL;
    modelP->layerNo = 0;
    modelP->hookData = NULL;
    modelP->lightNum = 0;
    modelP->hiliteIdx = 0;
    modelP->linkMdlId = HU3D_MODELID_NONE;
    modelP->projBit = 0;
    modelP->reflectType = HU3D_REFLECT_TYPE_NONE;
    for(i=0; i<HU3D_MODEL_LLIGHT_MAX; i++) {
        modelP->lLightId[i] = HU3D_LIGHTID_NONE;
    }
    modelP->camInfoBit = 0;
    MTXIdentity(modelP->mtx);
    layerNum[0]++;
    return modelId;
}

void Hu3DModelKill(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HU3DMODEL *iterModelP;
    s16 i;
    s16 linkNum;
    if(!hsf) {
        return;
    }
#ifdef TARGET_PC
    Hu3DBakeKill(modelId);
    Hu3DRigKill(modelId);
    Hu3DMotionPlanForget(modelId);
    E2PoseForget(modelId);
#endif
    layerNum[modelP->layerNo]--;
    if(modelP->attr & HU3D_ATTR_HOOKFUNC) {
#ifdef TARGET_PC /* the particle block is one of those freed by number */
        if(modelP->attr & HU3D_ATTR_PARTICLE) {
            HU3DPARTICLE *particleP = modelP->hookData;
            HuSprAnimKill(particleP->anim);
        }
        HuMemDirectFreeNum(HEAP_MODEL, modelP->mallocNo);
#else
        HuMemDirectFreeNum(HEAP_MODEL, modelP->mallocNo);
        if(modelP->attr & HU3D_ATTR_PARTICLE) {
            HU3DPARTICLE *particleP = modelP->hookData;
            HuSprAnimKill(particleP->anim);
        }
#endif
        if(modelP->attr & HU3D_ATTR_SHADOW) {
            shadowNum--;
        }
        modelP->hookFunc = NULL;
#ifdef TARGET_PC
        E2ModelHiShrink();
#endif
        return;
    }
    if(modelP->attr & HU3D_ATTR_CAMERA) {
        if(modelP->motId != HU3D_MOTID_NONE) {
            Hu3DMotionKill(modelP->motId);
        }
        HuMemDirectFreeNum(HEAP_MODEL, modelP->mallocNo);
        if(modelP->attr & HU3D_ATTR_SHADOW) {
            shadowNum--;
        }
        modelP->hsf = NULL;
#ifdef TARGET_PC
        E2ModelHiShrink();
#endif
        return;
    }
    Hu3DAnimModelKill(modelId);
    if(modelP->linkMdlId != HU3D_MODELID_NONE) {
        HuMemDirectFree(modelP->hsf);
        HuMemDirectFreeNum(HEAP_MODEL, modelP->mallocNoLink);
        hsf = modelP->hsfLink;
        modelP->hsf = hsf;
    }
    for(iterModelP=&Hu3DData[0], linkNum=i=0; i<E2_MODEL_LIMIT; i++, iterModelP++) {
        if(!iterModelP->hsf) {
            continue;
        }
        if(iterModelP->hsf == hsf || (iterModelP->linkMdlId != HU3D_MODELID_NONE && iterModelP->hsfLink == hsf)) {
            linkNum++;
        }
    }
    if(linkNum > 1) {
        if(modelP->attr & HU3D_ATTR_SHADOW) {
            shadowNum--;
        }
        modelP->hsf = NULL;
#ifdef TARGET_PC
        E2ModelHiShrink();
#endif
        iterModelP=&Hu3DData[0];
        if(modelP->motIdSrc != HU3D_MOTID_NONE) {
            for(i=0; i<E2_MODEL_LIMIT; i++, iterModelP++) {
                if(iterModelP->hsf && iterModelP->linkMdlId != HU3D_MODELID_NONE && iterModelP->hsfLink == hsf) {
                    Hu3DMotion[modelP->motIdSrc].modelId = i;
                    
                    break;
                }
            }
        }
        return;
    }
    if(modelP->motIdSrc != HU3D_MOTID_NONE && Hu3DMotionKill(modelP->motIdSrc) == FALSE) {
        Hu3DMotion[modelP->motIdSrc].modelId = HU3D_MOTID_NONE;
#ifndef BYTESWAPPING /* here the motion's own tables are among these blocks, and another model still runs it: all of them go with the motion (KillHSF) */
        HuMemDirectFreeNum(HEAP_MODEL, modelP->mallocNo);
#endif
        if(modelP->attr & HU3D_ATTR_SHADOW) {
            shadowNum--;
        }
        modelP->hsf = NULL;
#ifdef TARGET_PC
        E2ModelHiShrink();
#endif
        return;
    }
#ifdef BYTESWAPPING
    KillHSF(modelP->hsf);
#else
    HuMemDirectFree(modelP->hsf);
#endif
    HuMemDirectFreeNum(HEAP_MODEL, modelP->mallocNo);
    for(i=0; i<modelP->lightNum; i++) {
        Hu3DGLightKill(modelP->lightId[i]);
    }
    for(i=0; i<HU3D_MODEL_LLIGHT_MAX; i++) {
        if(modelP->lLightId[i] != HU3D_LIGHTID_NONE) {
            Hu3DLLightKill(modelId, i);
        }
    }
    if(modelP->attr & HU3D_ATTR_SHADOW) {
        shadowNum--;
    }
    modelP->hsf = NULL;
#ifdef TARGET_PC
    E2ModelHiShrink();
#endif
    return;
}

void Hu3DModelAllKill(void)
{
    HU3DMODEL *modelP;
    s16 i;
    modelKillAllF = TRUE;
    for(modelP=&Hu3DData[0], i=0; i<E2_MODEL_LIMIT; i++, modelP++) {
        if(modelP->hsf) {
            Hu3DModelKill(i);
        }
    }
#ifdef TARGET_PC
    sModelHi = 0;
#endif
    modelKillAllF = FALSE;
    for(i=0; i<HU3D_LAYER_MAX; i++) {
        layerNum[i] = 0;
    }
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        layerHook[i] = NULL;
    }
    Hu3DParManAllKill();
#ifndef TARGET_PC
    HuMemDCFlush(HEAP_MODEL);
#endif
    Hu3DReflectModelId = HU3D_MODELID_NONE;
}

void Hu3DModelPosSet(HU3DMODELID modelId, float posX, float posY, float posZ)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->pos.x = posX;
    modelP->pos.y = posY;
    modelP->pos.z = posZ;
}

void Hu3DModelPosSetV(HU3DMODELID modelId, HuVecF *pos)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->pos = *pos;
}

void Hu3DModelRotSet(HU3DMODELID modelId, float rotX, float rotY, float rotZ)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->rot.x = rotX;
    modelP->rot.y = rotY;
    modelP->rot.z = rotZ;
}

void Hu3DModelRotSetV(HU3DMODELID modelId, HuVecF *rot)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->rot = *rot;
}

void Hu3DModelScaleSet(HU3DMODELID modelId, float scaleX, float scaleY, float scaleZ)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->scale.x = scaleX;
    modelP->scale.y = scaleY;
    modelP->scale.z = scaleZ;
}

void Hu3DModelScaleSetV(HU3DMODELID modelId, HuVecF *scale)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->scale = *scale;
}

void Hu3DModelAttrSet(HU3DMODELID modelId, u32 attr)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    if(attr & HU3D_MOTATTR) {
        modelP->motAttr |= attr & ~HU3D_MOTATTR;
        modelP->attr |= HU3D_ATTR_MOTION_MODEL;
    } else {
        modelP->attr |= attr;
    }
}

void Hu3DModelAttrReset(HU3DMODELID modelId, u32 attr)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    if(attr & HU3D_MOTATTR) {
        modelP->motAttr &= ~attr;
    } else {
        modelP->attr &= ~attr;
    }
}

u32 Hu3DModelAttrGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return modelP->attr;
}

u32 Hu3DModelMotionAttrGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return modelP->motAttr;
}

void Hu3DModelClusterAttrSet(HU3DMODELID modelId, s16 clusterNo, s32 clusterAttr)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->clusterAttr[clusterNo] |= clusterAttr;
}

void Hu3DModelClusterAttrReset(HU3DMODELID modelId, s16 clusterNo, s32 clusterAttr)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->clusterAttr[clusterNo] &= ~clusterAttr;
}

void Hu3DModelCameraSet(HU3DMODELID modelId, u16 cameraBit)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->cameraBit = cameraBit;
}

void Hu3DModelLayerSet(HU3DMODELID modelId, s16 layerNo)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    layerNum[modelP->layerNo]--;
    modelP->layerNo = layerNo;
    layerNum[layerNo]++;
}

HSFOBJECT *Hu3DModelObjPtrGet(HU3DMODELID modelId, const char *objName)
{
    MDL_HSF_GUARD(modelId, NULL)
    char name[OBJNAME_MAX_LEN];
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s16 i;
    HSFOBJECT *objPtr = hsf->object;
#ifdef TARGET_PC
    Hu3DCrowdHeld(modelId);
#endif
    strcpy(name, MakeObjectName((char *)objName));
    for(i=0; i<hsf->objectNum; objPtr++, i++) {
        HSFOBJECT *obj = objPtr;
        if(strcmp(name, obj->name) == 0) {
            return objPtr;
        }
    }
    if(i == hsf->objectNum) {
        OSReport("Error: OBJPtr Error! %s\n", objName);
    }
    return NULL;
}

void Hu3DModelTPLvlSet(HU3DMODELID modelId, float tpLvl)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFMATERIAL *matPtr;
    HSFOBJECT *objPtr;
    s16 i;
    for(matPtr = hsf->material, i=0; i<hsf->materialNum; i++, matPtr++) {
        matPtr->invAlpha = 1.0f-tpLvl;
        if(tpLvl != 1.0f) {
            HSF_MATERIAL_SETPASS(matPtr, 1);
        } else {
            HSF_MATERIAL_SETPASS(matPtr, 0);
        }
    }
    for(objPtr = hsf->object, i=0; i<hsf->objectNum; objPtr++, i++) {
        HSFOBJECT *obj = objPtr;
        if(obj->type == HSF_OBJ_MESH) {
            HSFCONSTDATA *constData = obj->constData;
            constData->attr |= HU3D_CONST_XLU;
        }
    }
    modelP->attr |= HU3D_ATTR_TPLVL_SET;
}

void Hu3DModelHiliteMapSet(HU3DMODELID modelId, ANIMDATA *hiliteMap)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    s16 i;
    HSFOBJECT *objPtr;
    
    for(objPtr = hsf->object, i=0; i<hsf->objectNum; objPtr++, i++) {
        HSFOBJECT *obj = objPtr;
        if(obj->type == HSF_OBJ_MESH) {
            HSFCONSTDATA *constData;
            obj->flags |= HSF_MATERIAL_HILITE;
            constData = obj->constData;
            constData->attr |= HU3D_CONST_HILITE;
            constData->hiliteMap = hiliteMap;
        }
    }
}

void Hu3DModelShadowSet(HU3DMODELID modelId)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    s16 i;
    HSFOBJECT *objPtr;
    if(!(modelP->attr & HU3D_ATTR_SHADOW)) {
        shadowNum++;
    }
    modelP->attr |= HU3D_ATTR_SHADOW;
    for(objPtr = hsf->object, i=0; i<hsf->objectNum;  i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData) {
            HSFCONSTDATA *constData;
            constData = obj->constData;
            constData->attr |= HU3D_CONST_SHADOW;
        }
    }
}

void Hu3DModelShadowReset(HU3DMODELID modelId)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    s16 i;
    HSFOBJECT *objPtr;
    if(modelP->attr & HU3D_ATTR_SHADOW) {
        shadowNum--;
    }
    modelP->attr &= ~HU3D_ATTR_SHADOW;
    for(objPtr = hsf->object, i=0; i<hsf->objectNum;  i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData) {
            HSFCONSTDATA *constData;
            constData = obj->constData;
            constData->attr &= ~HU3D_CONST_SHADOW;
        }
    }
}

void Hu3DModelShadowDispOn(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    Hu3DModelAttrSet(modelId, HU3D_ATTR_SHADOW);
}

void Hu3DModelShadowDispOff(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    Hu3DModelAttrReset(modelId, HU3D_ATTR_SHADOW);
}

void Hu3DModelShadowMapSet(HU3DMODELID modelId)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s16 i;
    HSFOBJECT *objPtr;

    for(objPtr = hsf->object, i=0; i<hsf->objectNum;  i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData) {
            HSFCONSTDATA *constData;
            constData = obj->constData;
            constData->attr |= HU3D_CONST_SHADOW_MAP;
        }
    }
}

void Hu3DModelShadowMapObjSet(HU3DMODELID modelId, const char *objName)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    char name[OBJNAME_MAX_LEN];
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s16 i;
    HSFOBJECT *objPtr = hsf->object;
    strcpy(name, MakeObjectName((char *)objName));
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData && !strcmp(name, obj->name)) {
            HSFCONSTDATA *constData;
            constData = obj->constData;
            constData->attr |= HU3D_CONST_SHADOW_MAP;
            break;
        }
    }
}

void Hu3DModelShadowMapObjReset(HU3DMODELID modelId)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s32 i;
    HSFOBJECT *objPtr = hsf->object;
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData) {
            HSFCONSTDATA *constData;
            constData = obj->constData;
            constData->attr &= ~HU3D_CONST_SHADOW_MAP;
        }
    }
}

void Hu3DModelAmbSet(HU3DMODELID modelId, float ambR, float ambG, float ambB)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->ambR = ambR;
    modelP->ambG = ambG;
    modelP->ambB = ambB;
}

void Hu3DModelHookSet(HU3DMODELID modelId, const char *objName, HU3DMODELID hookMdlId)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    char name[OBJNAME_MAX_LEN];
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s16 i;
    HSFOBJECT *objPtr;
    
    Hu3DMotionCalc(modelId);
    objPtr = hsf->object;
    strcpy(name, MakeObjectName((char *)objName));
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData && !strcmp(name, obj->name)) {
            HSFCONSTDATA *constData = obj->constData;
            constData->hookMdlId = hookMdlId;
            Hu3DModelAttrSet(hookMdlId, HU3D_ATTR_HOOK);
            return;
        }
    }
    OSReport( "Error: Not Found %s for HookSet\n", objName);
}

void Hu3DModelHookReset(HU3DMODELID modelId)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s16 i;
    HSFOBJECT *objPtr = hsf->object;
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData) {
            HSFCONSTDATA *constData = obj->constData;
            if(constData->hookMdlId != HU3D_MODELID_NONE) {
                Hu3DModelAttrReset(constData->hookMdlId, HU3D_ATTR_HOOK);
                constData->hookMdlId = HU3D_MODELID_NONE;
            }
        }
    }
}

void Hu3DModelHookObjReset(HU3DMODELID modelId, const char *objName)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    char name[OBJNAME_MAX_LEN];
    HSFDATA *hsf = Hu3DData[modelId].hsf;
    s16 i;
    HSFOBJECT *objPtr = hsf->object;
    strcpy(name, MakeObjectName((char *)objName));
    for(i=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->constData && !strcmp(name, obj->name)) {
            HSFCONSTDATA *constData = obj->constData;
            Hu3DModelAttrReset(constData->hookMdlId, HU3D_ATTR_HOOK);
            constData->hookMdlId = HU3D_MODELID_NONE;
            return;
        }
    }
    OSReport("Error: Not Found %s for HookReset\n", objName);
}

void Hu3DModelProjectionSet(HU3DMODELID modelId, HU3DPROJID projId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->projBit |= (1 << projId);
}

void Hu3DModelProjectionReset(HU3DMODELID modelId, HU3DPROJID projId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->projBit &= ~(1 << projId);
}

void Hu3DModelHiliteTypeSet(HU3DMODELID modelId, s16 hiliteType)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFMATERIAL *matPtr = hsf->material;
    s16 i;
    hiliteType = hiliteType << 4;
    hiliteType &= 0xF0;
    for(i=0; i<hsf->materialNum; i++, matPtr++) {
        HSF_MATERIAL_SETHILITETYPE(matPtr, hiliteType);
        matPtr->flags |= HSF_MATERIAL_HILITE;
    }
    Hu3DModelAttrSet(modelId, HU3D_ATTR_HILITE);
}

void Hu3DModelReflectTypeSet(HU3DMODELID modelId, s16 reflectType)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->reflectType = reflectType;
}

void Hu3DReflectModelSet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP;
    Hu3DReflectModelId = modelId;
    modelP = &Hu3DData[modelId];
    modelP->attr |= HU3D_ATTR_REFLECT_MODEL;
    Hu3DReflectModelAnim = HuSprAnimMake(REFLECT_TEX_W, REFLECT_TEX_H, ANIM_BMP_RGB5A3);
    Hu3DReflectModelAnim->bmp->data = HuMemDirectMalloc(HEAP_MODEL, REFLECT_TEX_W*REFLECT_TEX_H*2);
    Hu3DReflectMapSet(Hu3DReflectModelAnim);
}

void Hu3DModelMatHookSet(HU3DMODELID modelId, HU3DMATHOOK matHook)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].matHook = matHook;
}

HU3DCAMERA defCamera = {
    45.0f,
    20.0f,
    5000.0f,
    HU_DISP_ASPECT,
    0.0f,
    {0.0f, 0.0f, 100.0f},
    {0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    0, 0, HU_FB_WIDTH, HU_FB_HEIGHT,
    0.0f, 0.0f, HU_FB_WIDTH, HU_FB_HEIGHT,
    0.0f, 1.0f
};

void Hu3DCameraCreate(int cameraBit)
{
    s16 i;
    s16 bit;
    defCamera.viewportW = RenderMode->fbWidth;
    defCamera.viewportH = RenderMode->efbHeight;
    defCamera.scissorW = RenderMode->fbWidth;
    defCamera.scissorH = RenderMode->efbHeight;
    Hu3DCameraExistF |= cameraBit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            *cameraP = defCamera;
        }
    }
}

void Hu3DCameraPerspectiveSet(int cameraBit, float fov, float near, float far, float aspect)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            cameraP->fov = fov;
            cameraP->near = near;
            cameraP->far = far;
            cameraP->aspect = aspect;
#ifdef TARGET_PC
            cameraP->wideF = 0;
#endif
        }
    }
}

void Hu3DCameraViewportSet(int cameraBit, float vpX, float vpY, float vpW, float vpH, float vpNearZ, float vpFarZ)
{
    s16 i;
    s16 bit;
    if(RenderMode->xfbHeight == 240) {
        vpH *= 0.5f;
    }
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            cameraP->viewportX = vpX;
            cameraP->viewportY = vpY;
            cameraP->viewportW = vpW;
            cameraP->viewportH = vpH;
            cameraP->viewportNear = vpNearZ;
            cameraP->viewportFar = vpFarZ;
        }
    }
}

void Hu3DCameraScissorSet(int cameraBit, unsigned int scissorX, unsigned int scissorY, unsigned int scissorW, unsigned int scissorH)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            cameraP->scissorX = scissorX;
            cameraP->scissorY = scissorY;
            cameraP->scissorW = scissorW;
            cameraP->scissorH = scissorH;
        }
    }
}

void Hu3DCameraPosSet(int cameraBit, float posX, float posY, float posZ, float upX, float upY, float upZ, float targetX, float targetY, float targetZ)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            cameraP->pos.x = posX;
            cameraP->pos.y = posY;
            cameraP->pos.z = posZ;
            cameraP->up.x = upX;
            cameraP->up.y = upY;
            cameraP->up.z = upZ;
            cameraP->target.x = targetX;
            cameraP->target.y = targetY;
            cameraP->target.z = targetZ;
        }
    }
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DCameraPosSetV(int cameraBit, Vec *pos, Vec *up, Vec *target)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            cameraP->pos = *pos;
            cameraP->up = *up;
            cameraP->target = *target;
        }
    }
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DCameraPosGet(int cameraBit, Vec *pos, Vec *up, Vec *target)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            *pos = cameraP->pos;
            *up = cameraP->up;
            *target = cameraP->target;
            break;
        }
    }
}

void Hu3DCameraPerspectiveGet(int cameraBit, float *fov, float *near, float *far)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            *fov = cameraP->fov;
            *near = cameraP->near;
            *far = cameraP->far;
            break;
        }
    }
}

void Hu3DCameraKill(int cameraBit)
{
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
        if(cameraBit & bit) {
            HU3DCAMERA *cameraP = &Hu3DCamera[i];
            cameraP->fov = -1;
        }
    }
}

void Hu3DCameraAllKill(void)
{
    HU3DCAMERA *cameraP = &Hu3DCamera[0];
    s16 i;
    s16 bit;
    for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1, cameraP++) {
        if(-1 != cameraP->fov) {
            Hu3DCameraKill(bit);
        }
    }
    Hu3DCameraExistF = 0;
}

void Hu3DCameraSet(s32 cameraNo, Mtx modelView)
{
    Mtx44 proj;
    HU3DCAMERA *cameraP = &Hu3DCamera[cameraNo];
#ifdef TARGET_PC
    /* E3 widescreen: a full-frame camera of a wide picture gets the horizontal view widened (vertical fov unchanged).  `aspect` itself holds the
     * widened value while drawing (frustum culling, projective textures and the screen-space helpers read it), aspectBase the game's value. */
    if(PortWsActive() && PortWsViewportWidens(cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH)) {
        if(!cameraP->wideF) {
            cameraP->aspectBase = cameraP->aspect;
            cameraP->aspect = cameraP->aspectBase*PORT_WS_SCALE;
            cameraP->wideF = 1;
        }
    } else if(cameraP->wideF) {
        cameraP->aspect = cameraP->aspectBase;
        cameraP->wideF = 0;
    }
#endif
    MTXPerspective(proj, cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
    GXSetProjection(proj, GX_PERSPECTIVE);
#ifdef TARGET_PC
    if(PortWsViewportInset(cameraNo, cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH)) {
        /* 16:9: a view inside a frame of the 2D layout goes where the sprites of that layout go */
        float vx = cameraP->viewportX, vw = cameraP->viewportW, sx = cameraP->scissorX, sw = cameraP->scissorW;
        PortWsInsetX(&vx, &vw);
        PortWsInsetX(&sx, &sw);
        if(sx < 0.0f) {
            sw += sx;
            sx = 0.0f;
        }
        GXSetViewport(vx, cameraP->viewportY, vw, cameraP->viewportH, cameraP->viewportNear, cameraP->viewportFar);
        GXSetScissor((u32)(sx+0.5f), cameraP->scissorY, (u32)(sw+0.5f), cameraP->scissorH);
        MTXLookAt(modelView, &cameraP->pos, &cameraP->up, &cameraP->target);
        E2LightCacheBump();
        return;
    }
#endif
    if(RenderMode->field_rendering) {
        GXSetViewportJitter(cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH, cameraP->viewportNear, cameraP->viewportFar, VIGetNextField());
    } else {
        GXSetViewport(cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH, cameraP->viewportNear, cameraP->viewportFar);
    }
    GXSetScissor(cameraP->scissorX, cameraP->scissorY, cameraP->scissorW, cameraP->scissorH);
    MTXLookAt(modelView, &cameraP->pos, &cameraP->up, &cameraP->target);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

BOOL Hu3DModelCameraInfoSet(HU3DMODELID modelId, u16 cameraBit)
{
    MDL_HSF_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HU3DCAMERA *cameraP = &Hu3DCamera[cameraBit];
    HSFOBJECT *objPtr;
    s16 i;
    for(objPtr = hsf->object, i=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        float upRot;
        HuVecF upOfs;
        HuVecF up;
        
        if(obj->type != HSF_OBJ_CAMERA) {
            continue;
        }
        upRot = obj->camera.upRot;
        cameraP->upRot = upRot;
        HuSubVecF(&up, &obj->camera.pos, &obj->camera.target);
        upOfs.x = ((up.x * up.y * (1-HuCos(upRot))) - (up.z * HuSin(upRot)));
        upOfs.y = ((up.y * up.y) + (1-HuSquare(up.y)) * HuCos(upRot));
        upOfs.z = (((up.y * up.z) * (1-HuCos(upRot))) + (up.x * HuSin(upRot)));
        HuNormVecF(&upOfs, &up);
        Hu3DCameraPosSet(cameraBit, obj->camera.pos.x, obj->camera.pos.y, obj->camera.pos.z,
            up.x, up.y, up.z,
            obj->camera.target.x, obj->camera.target.y, obj->camera.target.z);
        Hu3DCameraPerspectiveSet(cameraBit, obj->camera.fov, obj->camera.near, obj->camera.far, HU_DISP_ASPECT);
        modelP->camInfoBit = cameraBit;
        Hu3DModelAttrSet(modelId, HU3D_ATTR_CAMERA_MOTON);
        return TRUE;
    }
    return FALSE;
}

s16 Hu3DModelCameraCreate(HU3DMOTID motId, u16 cameraBit)
{
    MOT_HSF_GUARD(motId, 0)
    HU3DMODELID modelId = Hu3DHookFuncCreate((HU3DMODELHOOK)-1);
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->attr &= ~HU3D_ATTR_HOOKFUNC;
    modelP->attr |= HU3D_ATTR_CAMERA | HU3D_ATTR_CAMERA_MOTON;
    modelP->motId = motId;
    modelP->camInfoBit = cameraBit;
    
    return modelId;
}

void Hu3DCameraMotionOn(HU3DMODELID modelId, u16 cameraBit)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->camInfoBit = cameraBit;
    Hu3DModelAttrSet(modelId, HU3D_ATTR_CAMERA_MOTON);
}

void Hu3DCameraMotionStart(HU3DMODELID modelId, u16 cameraBit)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    Hu3DCameraMotionOn(modelId, cameraBit);
    Hu3DModelAttrReset(modelId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionStartEndSet(modelId, 0,  Hu3DMotionMotionMaxTimeGet(modelP->motId));
    Hu3DMotionTimeSet(modelId, 0);
}

void Hu3DCameraMotionOff(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    Hu3DModelAttrReset(modelId, HU3D_ATTR_CAMERA_MOTON);
}

void Hu3DLighInit(void)
{
    HU3DLIGHT *lightP;
    s16 i;
    lightP = &Hu3DGlobalLight[0];
    for(i=0; i<HU3D_GLIGHT_MAX; i++, lightP++) {
        lightP->type = HU3D_LIGHT_TYPE_NONE;
    }
    lightP = &Hu3DLocalLight[0];
    for(i=0; i<HU3D_LLIGHT_MAX; i++, lightP++) {
        lightP->type = HU3D_LIGHT_TYPE_NONE;
    }
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

static void Hu3DLightCreate(HU3DLIGHT *lightP, HuVecF *pos, HuVecF *dir, GXColor *color)
{
    lightP->type = HU3D_LIGHT_TYPE_SPOT;
    lightP->pos = *pos;
    lightP->dir = *dir;
    lightP->offset.x = lightP->offset.y = lightP->offset.z = 0;
    lightP->cutoff = 30;
    lightP->func = GX_SP_COS;
    HuNormVecF(&lightP->dir, &lightP->dir);
    lightP->color = *color;
}

HU3DLIGHTID Hu3DGLightCreate(float posX, float posY, float posZ, float dirX, float dirY, float dirZ, u8 colorR, u8 colorG, u8 colorB)
{
    Vec pos;
    Vec dir;
    GXColor color;
    pos.x = posX;
    pos.y = posY;
    pos.z = posZ;
    dir.x = dirX;
    dir.y = dirY;
    dir.z = dirZ;
    color.r = colorR;
    color.g = colorG;
    color.b = colorB;
    color.a = 128;
    return Hu3DGLightCreateV(&pos, &dir, &color);
}

HU3DLIGHTID Hu3DGLightCreateV(HuVecF *pos, HuVecF *dir, GXColor *color)
{
    HU3DLIGHTID lightId;
    HU3DLIGHT *lightP;
    for(lightP=&Hu3DGlobalLight[0], lightId=0; lightId<HU3D_GLIGHT_MAX; lightId++, lightP++) {
        if(lightP->type == HU3D_LIGHT_TYPE_NONE) {
            break;
        }
    }
    if(lightId == HU3D_GLIGHT_MAX) {
        return HU3D_LIGHTID_NONE;
    }
    Hu3DLightCreate(lightP, pos, dir, color);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
    return lightId;
}

HU3DLLIGHTID Hu3DLLightCreate(HU3DMODELID modelId, float posX, float posY, float posZ, float dirX, float dirY, float dirZ, u8 colorR, u8 colorG, u8 colorB)
{
    MDL_GUARD(modelId, 0)
    Vec pos;
    Vec dir;
    GXColor color;
    pos.x = posX;
    pos.y = posY;
    pos.z = posZ;
    dir.x = dirX;
    dir.y = dirY;
    dir.z = dirZ;
    color.r = colorR;
    color.g = colorG;
    color.b = colorB;
    color.a = 255;
    return Hu3DLLightCreateV(modelId, &pos, &dir, &color);
}

HU3DLLIGHTID Hu3DLLightCreateV(HU3DMODELID modelId, HuVecF *pos, HuVecF *dir, GXColor *color)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHTID lightId;
    HU3DLLIGHTID lLightId;
    HU3DLIGHT *lightP;
    for(lightP=&Hu3DLocalLight[0], lightId=0; lightId<HU3D_LLIGHT_MAX; lightId++, lightP++) {
        if(lightP->type == HU3D_LIGHT_TYPE_NONE) {
            break;
        }
    }
    if(lightId == HU3D_LLIGHT_MAX) {
        return HU3D_LIGHTID_NONE;
    }
    Hu3DLightCreate(lightP, pos, dir, color);
    for(lLightId=0; lLightId<HU3D_MODEL_LLIGHT_MAX; lLightId++) {
        if(modelP->lLightId[lLightId] == HU3D_LIGHTID_NONE) {
            break;
        }
    }
    if(lLightId == HU3D_MODEL_LLIGHT_MAX) {
        return HU3D_LIGHTID_NONE;
    }
    modelP->lLightId[lLightId] = lightId;
    modelP->attr |= HU3D_ATTR_LLIGHT;  
    return lLightId;
}

static void Hu3DLightSpotSet(HU3DLIGHT *lightP, GXSpotFn spotFunc, float cutoff)
{
    LIGHT_TYPE_SET(lightP, HU3D_LIGHT_TYPE_SPOT);
    lightP->cutoff = cutoff;
    lightP->func = spotFunc;
}

void Hu3DGLightSpotSet(HU3DLIGHTID lightId, GXSpotFn spotFunc, float cutoff)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightSpotSet(lightP, spotFunc, cutoff);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightSpotSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, GXSpotFn spotFunc, float cutoff)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightSpotSet(lightP, spotFunc, cutoff);
}

static void Hu3DLightInfinitytSet(HU3DLIGHT *lightP)
{
    LIGHT_TYPE_SET(lightP, HU3D_LIGHT_TYPE_INFINITYT);
}

void Hu3DGLightInfinitytSet(HU3DLIGHTID lightId)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightInfinitytSet(lightP);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightInfinitytSet(HU3DMODELID modelId, HU3DLLIGHTID lightId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightInfinitytSet(lightP);
}

static void Hu3DLightPointSet(HU3DLIGHT *lightP, float refDistance, float refBrightness, GXDistAttnFn distFunc)
{
    LIGHT_TYPE_SET(lightP, HU3D_LIGHT_TYPE_POINT);
    lightP->cutoff = refDistance;
    lightP->brightness = refBrightness;
    lightP->func = distFunc;
}

void Hu3DGLightPointSet(HU3DLIGHTID lightId, float refDistance, float refBrightness, GXDistAttnFn distFunc)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightPointSet(lightP, refDistance, refBrightness, distFunc);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightPointSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, float refDistance, float refBrightness, GXDistAttnFn distFunc)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightPointSet(lightP, refDistance, refBrightness, distFunc);
}

void Hu3DGLightKill(HU3DLIGHTID lightId)
{
    Hu3DGlobalLight[lightId].type = HU3D_LIGHT_TYPE_NONE;
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightKill(HU3DMODELID modelId, HU3DLLIGHTID lightId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    s16 i;
    lightP->type = HU3D_LIGHT_TYPE_NONE;
    modelP->lLightId[lightId] = HU3D_LIGHTID_NONE;
    for(i=0; i<HU3D_MODEL_LLIGHT_MAX; i++) {
        if(modelP->lLightId[i] == HU3D_LIGHTID_NONE) {
            break;
        }
    }
    if(i == HU3D_MODEL_LLIGHT_MAX) {
        modelP->attr &= ~HU3D_ATTR_LLIGHT;
    }
}

void Hu3DLightAllKill(void)
{
    HU3DLIGHTID lightId;
    HU3DLIGHT *lightP;
    for(lightP=&Hu3DGlobalLight[0], lightId=0; lightId<HU3D_GLIGHT_MAX; lightId++, lightP++) {
        if(lightP->type != HU3D_LIGHT_TYPE_NONE) {
            Hu3DGLightKill(lightId);
        }
    }
}

static void Hu3DLightColSet(HU3DLIGHT *lightP, u8 r, u8 g, u8 b, u8 a)
{
    lightP->color.r = r;
    lightP->color.g = g;
    lightP->color.b = b;
    lightP->color.a = a;
}

void Hu3DGLightColorSet(HU3DLIGHTID lightId, u8 r, u8 g, u8 b, u8 a)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightColSet(lightP, r, g, b, a);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightColorSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, u8 r, u8 g, u8 b, u8 a)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightColSet(lightP, r, g, b, a);
}

static void Hu3DLightPSetV(HU3DLIGHT *lightP, HuVecF *pos, HuVecF *dir)
{
    lightP->pos = *pos;
    HuNormVecF(dir, &lightP->dir);
}

void Hu3DGLightPosSetV(HU3DLIGHTID lightId, HuVecF *pos, HuVecF *dir)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightPSetV(lightP, pos, dir);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightPosSetV(HU3DMODELID modelId, HU3DLLIGHTID lightId, HuVecF *pos, HuVecF *dir)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightPSetV(lightP, pos, dir);
}

static void Hu3DLightPSet(HU3DLIGHT *lightP, float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    lightP->pos.x = posX;
    lightP->pos.y = posY;
    lightP->pos.z = posZ;
    lightP->dir.x = dirX;
    lightP->dir.y = dirY;
    lightP->dir.z = dirZ;
    HuNormVecF(&lightP->dir, &lightP->dir);
}

void Hu3DGLightPosSet(HU3DLIGHTID lightId, float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightPSet(lightP, posX, posY, posZ, dirX, dirY, dirZ);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightPosSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightPSet(lightP, posX, posY, posZ, dirX, dirY, dirZ);
}

static void Hu3DLightPASet(HU3DLIGHT *lightP, float posX, float posY, float posZ, float angleX, float angleY)
{
    lightP->pos.x = posX;
    lightP->pos.y = posY;
    lightP->pos.z = posZ;
    lightP->dir.x = HuSin((float)(angleY-180.0))*HuCos(angleX);
    lightP->dir.y = -HuSin(angleX);
    lightP->dir.z = HuCos((float)(angleY-180.0))*HuCos(angleX);
    HuNormVecF(&lightP->dir, &lightP->dir);
}

void Hu3DGLightPosAngleSet(HU3DLIGHTID lightId, float posX, float posY, float posZ, float angleX, float angleY)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightPASet(lightP, posX, posY, posZ, angleX, angleY);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightPosAngleSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, float posX, float posY, float posZ, float angleX, float angleY)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightPASet(lightP, posX, posY, posZ, angleX, angleY);
}

static void Hu3DLightPAimSetV(HU3DLIGHT *lightP, HuVecF *pos, HuVecF *aim)
{
    lightP->pos = *pos;
    HuSubVecF(&lightP->dir, aim, pos);
    HuNormVecF(&lightP->dir, &lightP->dir);
}

void Hu3DGLightPosAimSetV(HU3DLIGHTID lightId, HuVecF *pos, HuVecF *aim)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightPAimSetV(lightP, pos, aim);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightPosAimSetV(HU3DMODELID modelId, HU3DLLIGHTID lightId, HuVecF *pos, HuVecF *aim)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightPAimSetV(lightP, pos, aim);
}

void Hu3DGLightPosAimSet(HU3DLIGHTID lightId, float posX, float posY, float posZ, float aimX, float aimY, float aimZ)
{
    Vec pos;
    Vec aim;
    pos.x = posX;
    pos.y = posY;
    pos.z = posZ;
    aim.x = aimX;
    aim.y = aimY;
    aim.z = aimZ;
    Hu3DGLightPosAimSetV(lightId, &pos, &aim);
}

void Hu3DLLightPosAimSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, float posX, float posY, float posZ, float aimX, float aimY, float aimZ)
{
    MDL_GUARD(modelId, )
    Vec pos;
    Vec aim;
    pos.x = posX;
    pos.y = posY;
    pos.z = posZ;
    aim.x = aimX;
    aim.y = aimY;
    aim.z = aimZ;
    Hu3DLLightPosAimSetV(modelId, lightId,  &pos, &aim);
}

static void Hu3DLightStatSet(HU3DLIGHT *lightP, BOOL staticF)
{
    if(staticF) {
        lightP->type |= HU3D_LIGHT_TYPE_STATIC;
    } else {
        lightP->type &= ~HU3D_LIGHT_TYPE_STATIC;
    }
}
void Hu3DGLightStaticSet(HU3DLIGHTID lightId, BOOL staticF)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[lightId];
    Hu3DLightStatSet(lightP, staticF);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
}

void Hu3DLLightStaticSet(HU3DMODELID modelId, HU3DLLIGHTID lightId, BOOL staticF)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DLIGHT *lightP = &Hu3DLocalLight[modelP->lLightId[lightId]];
    Hu3DLightStatSet(lightP, staticF);
}

s16 Hu3DLLightParamGet(HU3DLIGHTID lLightId, Vec *pos, Vec *dir, GXColor *color)
{
    HU3DLIGHT *lightP = &Hu3DLocalLight[lLightId];
    *pos = lightP->pos;
    *dir = lightP->dir;
    *color = lightP->color;
    return lightP->type;
}

s16 Hu3DGLightParamGet(HU3DLIGHTID gLightId, Vec *pos, Vec *dir, GXColor *color)
{
    HU3DLIGHT *lightP = &Hu3DGlobalLight[gLightId];
    *pos = lightP->pos;
    *dir = lightP->dir;
    *color = lightP->color;
    return lightP->type;
}

s32 Hu3DModelLightInfoSet(HU3DMODELID modelId, s16 staticF)
{
    MDL_HSF_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFOBJECT *objPtr;
    s16 lightNum;
    s16 i;
    if(modelP->lightNum) {
        return modelP->lightNum;
    }
    for(objPtr = hsf->object, i=lightNum=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        HU3DLIGHTID lightId;
        HU3DLIGHT *lightP;
        HuVecF lightDir;
        if(obj->type != HSF_OBJ_LIGHT) {
            continue;
        }
        lightDir.x = obj->light.target.x - obj->light.pos.x;
        lightDir.y = obj->light.target.y - obj->light.pos.y;
        lightDir.z = obj->light.target.z - obj->light.pos.z;
        lightId = Hu3DGLightCreate(obj->light.pos.x, obj->light.pos.y, obj->light.pos.z, lightDir.x, lightDir.y, lightDir.z, obj->light.r, obj->light.g, obj->light.b);
        modelP->lightId[lightNum] = lightId;
        lightP = &Hu3DGlobalLight[lightId];
        Hu3DGLightStaticSet(lightId, staticF);
        switch (obj->light.type) {
            case 0:
                Hu3DGLightSpotSet(lightId, GX_SP_COS, obj->light.cutoff);
                break;
            
            case 1:
                Hu3DGLightPointSet(lightId, obj->light.refBrightness-obj->light.refDistance, 1.0f, GX_DA_MEDIUM);
                Hu3DGLightPosSet(lightId, obj->light.pos.x, obj->light.pos.y, obj->light.pos.z, 0, 1, 0);
                break;
            
            case 2:
                Hu3DGLightInfinitytSet(lightId);
                break;
        }
        lightNum++;
        if(lightNum >= HU3D_GLIGHT_MAX) {
            break;
        }
    }
    modelP->lightNum = lightNum;
    return lightNum;
}

HU3DLIGHTID Hu3DModelLightIdGet(HU3DMODELID modelId, const char *objName)
{
    MDL_HSF_GUARD(modelId, 0)
    char name[OBJNAME_MAX_LEN];
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFOBJECT *objPtr;
    s16 i;
    s16 lightNo;
    strcpy(name, MakeObjectName((char *)objName));
    for(objPtr = hsf->object, i=lightNo=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->type != HSF_OBJ_LIGHT) {
            continue;
        }
        if(strcmp(name, obj->name) == 0) {
            return modelP->lightId[lightNo];
        }
        lightNo++;
    }
    OSReport("Error: Not Find Light Name.(%s)\n", objName);
    return HU3D_LIGHTID_NONE;
}

static void lightSet(HU3DLIGHT *lightP, s16 bit, Mtx cameraMtxXPose, Mtx cameraMtx, float hilitePower);

#ifdef TARGET_PC
u32 Hu3DLightSerial; /* moves when lights are loaded: whoever remembers it knows that the ones it loaded are still there */
#endif
s16 Hu3DLightSet(HU3DMODEL *modelP, Mtx cameraMtx, Mtx cameraMtxXPose, float hilitePower)
{
    s16 bit;
    HU3DLIGHT *lightP;
    s16 lightBit;
    s16 i;

#ifdef TARGET_PC
    if (!(modelP->attr & HU3D_ATTR_LLIGHT)) {
        if (sE2LightCacheValid
            && sE2LightCacheGen == sE2LightGen
            && sE2LightCacheHilite == hilitePower
            && sE2LightCacheCamPtr == cameraMtx
            && sE2LightCacheCamXPtr == cameraMtxXPose
            && memcmp(sE2LightCacheCamMtx, cameraMtx, sizeof(Mtx)) == 0
            && memcmp(sE2LightCacheCamXMtx, cameraMtxXPose, sizeof(Mtx)) == 0) {
            return sE2LightCacheMask;
        }
    } else {
        sE2LightCacheValid = FALSE;
    }
    Hu3DLightSerial++;
#endif
    lightBit = 0;
    bit = (1 << 0);
    for(lightP = &Hu3DGlobalLight[0], i=0; i<HU3D_GLIGHT_MAX; i++, lightP++) {
        if(lightP->type != HU3D_LIGHT_TYPE_NONE) {
            lightSet(lightP, bit, cameraMtxXPose, cameraMtx, hilitePower);
            lightBit |= bit;
            bit <<= 1;
        }
    }
    if(modelP->attr & HU3D_ATTR_LLIGHT) {
        for(i=0; i<HU3D_MODEL_LLIGHT_MAX; i++) {
            if(modelP->lLightId[i] != HU3D_LIGHTID_NONE) {
                lightP = &Hu3DLocalLight[modelP->lLightId[i]];
                lightSet(lightP, bit, cameraMtxXPose, cameraMtx, hilitePower);
                lightBit |= bit;
                bit <<= 1;
            }
        }
    }
#ifdef TARGET_PC
    else {
        sE2LightCacheValid = TRUE;
        sE2LightCacheGen = sE2LightGen;
        sE2LightCacheHilite = hilitePower;
        sE2LightCacheCamPtr = cameraMtx;
        sE2LightCacheCamXPtr = cameraMtxXPose;
        memcpy(sE2LightCacheCamMtx, cameraMtx, sizeof(Mtx));
        memcpy(sE2LightCacheCamXMtx, cameraMtxXPose, sizeof(Mtx));
        sE2LightCacheMask = lightBit;
    }
#endif
    return lightBit;
}

#ifdef TARGET_PC
void GXInitSpecularDir(GXLightObj *, f32, f32, f32); /* kr_audit */
#endif
static void lightSet(HU3DLIGHT *lightP, s16 lightBit, Mtx cameraMtx, Mtx cameraMtxXPose, float hilitePower)
{
    GXLightObj lightObj;
    HuVecF dir;
    HuVecF pos;
    switch(LIGHT_TYPE_GET(lightP)) {
        case HU3D_LIGHT_TYPE_SPOT:
            GXInitLightAttn(&lightObj, 1, 0, 0, 1, 0, 0);
            GXInitLightSpot(&lightObj, lightP->cutoff, lightP->func);
            break;
            
        case HU3D_LIGHT_TYPE_INFINITYT:
#ifdef TARGET_PC
            /* the original leaves the angle coefficients to whatever the stack holds (0, a million, NaN): the light went dark or burnt out.
             * 0 for the second one lets the renderer pick its shorter vertex shaders (no spot polynomial). MP5_LIGHT_EXACT=0: 1e-30, the same light
             * (1 + 1e-30 is 1) with the shaders of the pack made before 22 Dec. */
            {
                static float a1 = -1.0f;
                if (a1 < 0.0f) {
                    const char *e = MP5_TEST_ENV("MP5_LIGHT_EXACT");
                    a1 = (e && e[0] == '0') ? 1e-30f : 0.0f;
                }
                GXInitLightAttnA(&lightObj, 1, a1, 0);
            }
#endif
            GXInitLightAttnK(&lightObj, 1, 0, 0);
            GXInitLightDistAttn(&lightObj, 0, 1, GX_DA_OFF);
            HuScaleVecF(&lightP->dir, &lightP->pos, -1000000.0f);
            break;
        
        case HU3D_LIGHT_TYPE_POINT:
            GXInitLightAttn(&lightObj, 1, 0, 0, 0, 0, 0);
            GXInitLightDistAttn(&lightObj, lightP->cutoff, lightP->brightness, lightP->func);
            break;
    }
    if(lightP->type & HU3D_LIGHT_TYPE_STATIC) {
        MTXMultVec(cameraMtx, &lightP->dir, &dir);
        MTXMultVec(cameraMtxXPose, &lightP->pos, &pos);
        GXInitLightPos(&lightObj, pos.x, pos.y, pos.z);
    } else {
        GXInitLightPos(&lightObj, lightP->pos.x, lightP->pos.y, lightP->pos.z);
        dir = lightP->dir;
    }
    if(0.0f == hilitePower) {
        GXInitLightDir(&lightObj, dir.x, dir.y, dir.z);
    } else {
        GXInitSpecularDir(&lightObj, dir.x, dir.y, dir.z);
        GXInitLightAttn(&lightObj, 0, 0, 1, hilitePower/2, 0, 1-(hilitePower/2));
    }
    GXInitLightColor(&lightObj, lightP->color);
    GXLoadLightObjImm(&lightObj, lightBit);
}

void Hu3DReflectMapSet(ANIMDATA *anim)
{
#ifdef BYTESWAPPING
    if (reflectAnim[0] != reflectAnimInit) {
        HuSprAnimKill(reflectAnim[0]);
    }
#else
    if (reflectAnim[0] != (void *)refMapData0) {
        HuMemDirectFree(reflectAnim[0]);
    }
#endif
    reflectAnim[0] = HuSprAnimRead(anim);
    reflectMapNo = 0;
}

void Hu3DReflectNoSet(s16 no)
{
    reflectMapNo = no;
}

void Hu3DFogSet(float start, float end, u8 r, u8 g, u8 b)
{
    FogData.fogType = GX_FOG_PERSP_EXP;
    FogData.fogStart = start;
    FogData.fogEnd = end;
    FogData.fogColor.r = r;
    FogData.fogColor.g = g;
    FogData.fogColor.b = b;
    FogData.fogColor.a = 255;
}

void Hu3DFogClear(void)
{
    FogData.fogType = GX_FOG_NONE;
    GXSetFog(GX_FOG_NONE, 0, 0, 0, 0, BGColor);
}

void Hu3DAmbColorSet(float r, float g, float b)
{
    Hu3DAmbColR = r;
    Hu3DAmbColG = g;
    Hu3DAmbColB = b;
}

#define SHADOW_DEFAULT_SIZE 192

void Hu3DShadowMultiCreate(float fov, float near, float far, s16 cameraBit)
{
    s16 i;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if((1 << i) & cameraBit) {
            HU3DSHADOW *shadowP = &Hu3DShadowBuf[i];
            shadowP->size = SHADOW_DEFAULT_SIZE;
            if(!shadowP->buf) {
                shadowP->buf = HuMemDirectMalloc(HEAP_MODEL, SHADOW_DEFAULT_SIZE*SHADOW_DEFAULT_SIZE);
            }
            shadowP->fov = fov;
            shadowP->near = near;
            shadowP->far = far;
            shadowP->camPos.x = 300;
            shadowP->camPos.y = 300;
            shadowP->camPos.z = 0;
            shadowP->camTarget.x = shadowP->camTarget.y = shadowP->camTarget.z = 0;
            shadowP->camUp.x = -1;
            shadowP->camUp.y = 1;
            shadowP->camUp.z = 0;
            MTXLightPerspective(shadowP->projMtx, fov, HU_DISP_ASPECT, 0.5f, -0.5f, 0.5f, 0.5f);
            HuNormVecF(&shadowP->camUp, &shadowP->camUp);
            shadowP->color.r = shadowP->color.g = shadowP->color.b = 0;
            shadowP->color.a = 128;
        }
    }
    Hu3DShadowCamBit = cameraBit;
    Hu3DShadowF = TRUE;
}

void Hu3DShadowCreate(float fov, float near, float far)
{
    Hu3DShadowMultiCreate(fov, near, far, HU3D_CAM0);
}

void Hu3DShadowMultiPosSet(HuVecF *camPos, HuVecF *camUp, HuVecF *camTarget, s16 cameraBit)
{
    s16 i;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if((1 << i) & (cameraBit & Hu3DShadowCamBit)) {
            HU3DSHADOW *shadowP = &Hu3DShadowBuf[i];
            shadowP->camPos = *camPos;
            shadowP->camTarget = *camTarget;
            shadowP->camUp = *camUp;
        }
    }
}

void Hu3DShadowPosSet(HuVecF *camPos, HuVecF *camUp, HuVecF *camTarget)
{
    Hu3DShadowMultiPosSet(camPos, camUp, camTarget, HU3D_CAM0);
}

void Hu3DShadowMultiTPLvlSet(float tpLvl, s16 cameraBit)
{
    s16 i;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if((1 << i) & (cameraBit & Hu3DShadowCamBit)) {
            Hu3DShadowBuf[i].color.a = tpLvl*255.0f;
        }
    }
}

void Hu3DShadowTPLvlSet(float tpLvl)
{
    Hu3DShadowMultiTPLvlSet(tpLvl, HU3D_CAM0);
}

void Hu3DShadowMultiSizeSet(u16 size, s16 cameraBit)
{
    s16 i;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if((1 << i) & (cameraBit & Hu3DShadowCamBit)) {
            HU3DSHADOW *shadowP = &Hu3DShadowBuf[i];
            shadowP->size = size;
            if(shadowP->buf) {
                HuMemDirectFree(shadowP->buf);
            }
            shadowP->buf = HuMemDirectMalloc(HEAP_MODEL, size*size);
        }
    }
}

void Hu3DShadowSizeSet(u16 size)
{
    Hu3DShadowMultiSizeSet(size, HU3D_CAM0);
}

void Hu3DShadowMultiColSet(u8 r, u8 g, u8 b, s16 cameraBit)
{
    s16 i;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if((1 << i) & (cameraBit & Hu3DShadowCamBit)) {
            HU3DSHADOW *shadowP = &Hu3DShadowBuf[i];
            shadowP->color.r = r;
            shadowP->color.g = g;
            shadowP->color.b = b;
        }
    }
}

void Hu3DShadowColSet(u8 r, u8 g, u8 b)
{
    Hu3DShadowMultiColSet(r, g, b, HU3D_CAM0);
}

#ifdef TARGET_PC
static void E2ShadowBackground(BOOL bgColorF);
#endif
static void Hu3DShadowExec(BOOL bgColorF)
{
    Mtx temp;
    Mtx modelview;
    Mtx rot;
    Mtx44 proj;
    GXColor black = { 0, 0, 0, 255 };
    HU3DMODEL *modelP;
    s16 i;
    s32 dataSize;
    Hu3DDrawPreInit();
    GXSetCopyClear(black, GX_MAX_Z24);
    MTXPerspective(proj, Hu3DShadow->fov, HU_DISP_ASPECT, Hu3DShadow->near, Hu3DShadow->far);
    GXSetProjection(proj, GX_PERSPECTIVE);
    if(Hu3DShadow->size <= 240) {
        GXSetScissor(2, 2, (Hu3DShadow->size*2)-4, (Hu3DShadow->size*2)-4);
        GXSetViewport(0, 0, (Hu3DShadow->size*2), (Hu3DShadow->size*2), 0, 1);
        dataSize = (Hu3DShadow->size/2)*(Hu3DShadow->size/2);
    } else {
        GXSetScissor(1, 1, Hu3DShadow->size-2, Hu3DShadow->size-2);
        GXSetViewport(0, 0, Hu3DShadow->size, Hu3DShadow->size, 0, 1);
        dataSize = Hu3DShadow->size*Hu3DShadow->size;
    }
    MTXLookAt(Hu3DCameraMtx, &Hu3DShadow->camPos, &Hu3DShadow->camUp, &Hu3DShadow->camTarget);
#ifdef TARGET_PC
    if(!PortDrawSkipping()) /* no map is made: the receivers go on with the last one and its matrix */
#endif
    MTXCopy(Hu3DCameraMtx, Hu3DShadow->lookAtMtx);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
#ifdef TARGET_PC
    Hu3DShadowTrimBegin();
#endif
    modelP = &Hu3DData[0];
    shadowModelDrawF = TRUE;
    GXInvalidateTexAll();
    GXSetFog(GX_FOG_NONE, 0, 0, 0, 0, BGColor);
    for(i=0; i<E2_MODEL_LIMIT; i++, modelP++) {
        if(!modelP->hsf) {
            continue;
        }
        if((modelP->attr & HU3D_ATTR_SHADOW) && (modelP->attr & (HU3D_ATTR_DISPOFF|HU3D_ATTR_REFLECT_MODEL)) == 0 && (modelP->attr & HU3D_ATTR_HOOK) == 0) {
            if(Hu3DShadowCamBit == HU3D_CAM0 || (Hu3DCameraBit & modelP->cameraBit)) {
                BOOL vtxInvalidateF;
#ifdef TARGET_PC
                if(PORT_SKIP_MODEL(modelP) && !(modelP->attr & HU3D_ATTR_MOTION_OFF)) {
                    continue;
                }
#endif
                if(modelP->attr & HU3D_ATTR_MOTION_OFF) {
                    vtxInvalidateF = FALSE;
#ifdef TARGET_PC
                    const BOOL onceF = Hu3DMotionShapeOnce(i);
                    if(modelP->motId != HU3D_MOTID_NONE && !onceF) {
#else
                    if(modelP->motId != HU3D_MOTID_NONE) {
#endif
                        Hu3DMotionExec(i, modelP->motId, modelP->motWork.time, FALSE);
                    }
                    if(modelP->motIdShift != HU3D_MOTID_NONE) {
                        Hu3DSubMotionExec(i);
                    }
                    if(modelP->motIdOvl != HU3D_MOTID_NONE) {
                        Hu3DMotionExec(i, modelP->motIdOvl, modelP->motOvlWork.time, TRUE);
                    }
                    if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
#ifdef TARGET_PC
                        if(!onceF)
#endif
                        ClusterMotionExec(modelP);
                        vtxInvalidateF = TRUE;
                    }
                    if(modelP->motIdShape != HU3D_MOTID_NONE) {
#ifdef TARGET_PC
                        if(onceF) {
                        } else
#endif
                        if(modelP->motId == HU3D_MOTID_NONE) {
                            Hu3DMotionExec(i, modelP->motIdShape, modelP->motShapeWork.time, FALSE);
                        } else {
                            Hu3DMotionExec(i, modelP->motIdShape, modelP->motShapeWork.time, TRUE);
                        }
                    }
                    if ((modelP->attr & (HU3D_ATTR_ENVELOPE_OFF|HU3D_ATTR_HOOKFUNC)) == 0 || (modelP->attr & HU3D_ATTR_MOTION_MODEL)) {
#ifdef TARGET_PC
                        if ((modelP->motIdShape != HU3D_MOTID_NONE || (modelP->attr & HU3D_ATTR_CLUSTER_ON) || modelP->hsf->cenvNum != 0)
                            && !PORT_SKIP_SKIN(modelP)) {
#endif
                        vtxInvalidateF = TRUE;
                        InitVtxParm(modelP->hsf);
                        if(modelP->motIdShape != HU3D_MOTID_NONE) {
                            ShapeProc(modelP->hsf);
                        }
                        if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
                            ClusterProc(modelP);
                        }
                        if(modelP->hsf->cenvNum) {
                            EnvelopeProc(modelP->hsf);
                        }
                        PPCSync();
#ifdef TARGET_PC
                        }
#endif
                    }
#ifdef TARGET_PC
                    if(vtxInvalidateF) {
                        GXInvalidateVtxCache();
                    }
#endif
                    modelP->attr |= HU3D_ATTR_MOT_EXEC;
                }
#ifdef TARGET_PC
                if(!PORT_SKIP_MODEL(modelP)) {
                    E2BuildModelViewMtx(modelview, modelP);
                }
                (void)temp;
                (void)rot;
#else
                mtxRot(rot, modelP->rot.x, modelP->rot.y, modelP->rot.z);
                MTXScale(temp, modelP->scale.x, modelP->scale.y, modelP->scale.z);
                MTXConcat(rot, temp, temp);
                mtxTransCat(temp, modelP->pos.x, modelP->pos.y, modelP->pos.z);
                PSMTXConcat(Hu3DCameraMtx, temp, modelview);
                PSMTXConcat(modelview, modelP->mtx, modelview);
#endif
#ifdef TARGET_PC
                Hu3DCullBegin(Hu3DShadow->fov, HU_DISP_ASPECT, Hu3DShadow->near, Hu3DShadow->far); /* the shadow pass's projection */
                if(!PORT_SKIP_MODEL(modelP))
#endif
                Hu3DDraw(modelP, modelview, &modelP->scale);
#ifdef TARGET_PC
                Hu3DCullEnd();
#endif
            }
        }
    }
    Hu3DDrawPost();
    shadowModelDrawF = FALSE;
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
    if(Hu3DShadow->size <= 240) {
        GXSetTexCopySrc(0, 0, Hu3DShadow->size*2, Hu3DShadow->size*2);
        GXSetTexCopyDst(Hu3DShadow->size, Hu3DShadow->size, GX_CTF_R8, GX_TRUE);
    } else {
        GXSetTexCopySrc(0, 0, Hu3DShadow->size, Hu3DShadow->size);
        GXSetTexCopyDst(Hu3DShadow->size, Hu3DShadow->size, GX_CTF_R8, GX_FALSE);
    }
    GXCopyTex(Hu3DShadow->buf, GX_TRUE);
#ifdef TARGET_PC
    if(bgColorF != -1) {
        E2ShadowBackground(bgColorF);
    }
}

/* what the pass leaves behind: whole screen, the background colour over it (the frame buffer starts black in scenes with shadows) */
static void E2ShadowBackground(BOOL bgColorF)
{
    Mtx modelview;
    Mtx44 proj;
    GXColor black = { 0, 0, 0, 255 };
#endif
    GXSetViewport(0.0f, 0.0f, RenderMode->fbWidth, RenderMode->xfbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, RenderMode->fbWidth, RenderMode->efbHeight);
    MTXOrtho(proj, 0, 1, 0, 1, 0, 1);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U8, 0);
    if(bgColorF) {
        GXSetTevColor(GX_TEVREG0, BGColor);
    } else {
        GXSetTevColor(GX_TEVREG0, black);
    }
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(0);
    MTXIdentity(modelview);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3u8(0, 0, 0);
    GXPosition3u8(1, 0, 0);
    GXPosition3u8(1, 1, 0);
    GXPosition3u8(0, 1, 0);
    GXEnd();
}

#ifdef TARGET_PC
/* Shadow maps for every second picture (port/pass_reuse.h).  A map is used a second time when its casters are the same ones and none of
 * them moved more than a few pixels; the receivers then use the matrix it was made with (Hu3DShadow->lookAtMtx stays). */
#define E2_SHADOW_CASTERS 96
typedef struct {
    PortPassKeep keep;
    void *buf;
    float fov, near, far;
    HuVecF camPos, camTarget;
    u16 size;
    s16 casterNum;
    s16 id[E2_SHADOW_CASTERS];
    HuVecF pos[E2_SHADOW_CASTERS];
} E2SHADOWKEEP;
static E2SHADOWKEEP e2ShadowKeep[HU3D_CAM_MAX];

/* what one step of `d` world units at `pos` is on the screen, in lines of 544; the largest of the cameras that see this map */
static float E2ShadowScreenPx(const HuVecF *pos, float d)
{
    HU3DCAMERA *cameraP = &Hu3DCamera[0];
    float best = 0.0f;
    s16 i;
    for(i=0; i<HU3D_CAM_MAX; i++, cameraP++) {
        Vec dir, to;
        float z, px;
        if(cameraP->fov == -1 || (Hu3DShadowCamBit != HU3D_CAM0 && &Hu3DShadowBuf[i] != Hu3DShadow)) {
            continue;
        }
        HuSubVecF(&dir, &cameraP->target, &cameraP->pos);
        z = VECMag(&dir);
        if(z < 0.001f) {
            continue;
        }
        HuSubVecF(&to, pos, &cameraP->pos);
        z = (dir.x*to.x + dir.y*to.y + dir.z*to.z)/z;
        if(z < cameraP->near) {
            continue; /* behind the camera */
        }
        px = d*272.0f/(z*(float)(HuSin(cameraP->fov*0.5)/HuCos(cameraP->fov*0.5)));
        if(px > best) {
            best = px;
        }
    }
    return best;
}

static BOOL E2ShadowCaster(HU3DMODEL *modelP)
{
    return modelP->hsf && (modelP->attr & HU3D_ATTR_SHADOW) && !(modelP->attr & (HU3D_ATTR_DISPOFF|HU3D_ATTR_REFLECT_MODEL|HU3D_ATTR_HOOK))
        && (Hu3DShadowCamBit == HU3D_CAM0 || (Hu3DCameraBit & modelP->cameraBit));
}

/* compares with the kept map (`steps` old), or notes what the new one shows (steps 0) */
static BOOL E2ShadowSame(E2SHADOWKEEP *k, s32 steps)
{
    HU3DMODEL *modelP = &Hu3DData[0];
    float limit = PortShadowPx()*steps;
    s16 i, n;
    if(steps) {
        Vec d;
        float reach;
        if(k->buf != Hu3DShadow->buf || k->size != Hu3DShadow->size || k->fov != Hu3DShadow->fov || k->near != Hu3DShadow->near
            || k->far != Hu3DShadow->far) {
            return FALSE;
        }
        /* the lit region may drift, not jump */
        HuSubVecF(&d, &Hu3DShadow->camTarget, &Hu3DShadow->camPos);
        reach = VECMag(&d)*(float)(HuSin(k->fov*0.5)/HuCos(k->fov*0.5))*0.1f;
        HuSubVecF(&d, &k->camTarget, &Hu3DShadow->camTarget);
        if(VECMag(&d) > reach) {
            return FALSE;
        }
        HuSubVecF(&d, &k->camPos, &Hu3DShadow->camPos);
        if(VECMag(&d) > reach) {
            return FALSE;
        }
        if(limit > 14.0f) {
            limit = 14.0f;
        }
    }
    for(i=n=0; i<E2_MODEL_LIMIT; i++, modelP++) {
        HuVecF pos;
        if(!E2ShadowCaster(modelP)) {
            continue;
        }
        pos.x = modelP->pos.x + modelP->mtx[0][3];
        pos.y = modelP->pos.y + modelP->mtx[1][3];
        pos.z = modelP->pos.z + modelP->mtx[2][3];
        if(n >= E2_SHADOW_CASTERS) {
            if(!steps) {
                k->casterNum = -1; /* too many to watch: a new map every time */
            }
            return FALSE;
        }
        if(steps) {
            Vec d;
            float len;
            if(n >= k->casterNum || k->id[n] != i) {
                return FALSE;
            }
            HuSubVecF(&d, &pos, &k->pos[n]);
            len = VECMag(&d);
            if(len != 0.0f && E2ShadowScreenPx(&pos, len) > limit) {
                return FALSE;
            }
        } else {
            k->id[n] = i;
            k->pos[n] = pos;
        }
        n++;
    }
    if(steps) {
        return n == k->casterNum;
    }
    k->casterNum = n;
    k->buf = Hu3DShadow->buf;
    k->size = Hu3DShadow->size;
    k->fov = Hu3DShadow->fov;
    k->near = Hu3DShadow->near;
    k->far = Hu3DShadow->far;
    k->camPos = Hu3DShadow->camPos;
    k->camTarget = Hu3DShadow->camTarget;
    return TRUE;
}

extern void gxglue_set_skip_draws(int on);

static void E2ShadowPass(s16 no, BOOL bgColorF)
{
    E2SHADOWKEEP *k = &e2ShadowKeep[no];
    HU3DMODEL *modelP;
    BOOL undrawn = PortDrawSkipping();
    s32 steps;
    BOOL workF = FALSE;
    s16 i;
    if(!undrawn) {
        steps = PortPassAge(PORT_PASS_SHADOW, &k->keep);
        if(!steps || !E2ShadowSame(k, steps)) {
            Hu3DShadowExec(bgColorF);
            E2ShadowSame(k, 0);
            PortPassNote(PORT_PASS_SHADOW, &k->keep, FALSE);
            return;
        }
        PortPassNote(PORT_PASS_SHADOW, &k->keep, TRUE);
    }
    /* no map now: only what changes state runs, as on an undrawn step (hooks, casters whose motion nothing else advances) */
    for(modelP=&Hu3DData[0], i=0; i<E2_MODEL_LIMIT && !workF; i++, modelP++) {
        workF = E2ShadowCaster(modelP) && ((modelP->attr & (HU3D_ATTR_HOOKFUNC|HU3D_ATTR_MOTION_OFF)) || modelP->matHook);
    }
    if(!workF) {
        GXColor black = { 0, 0, 0, 255 };
        GXSetCopyClear(black, GX_MAX_Z24);
        GXSetFog(GX_FOG_NONE, 0, 0, 0, 0, BGColor);
        E2ShadowBackground(bgColorF);
        return;
    }
    if(!undrawn) {
        s32 skinOld = gPortSkipSkin;
        gPortDrawSkip = gPortSkipSkin = 1;
        gxglue_set_skip_draws(1);
        Hu3DShadowExec(-1);
        gxglue_set_skip_draws(0);
        gPortDrawSkip = 0;
        gPortSkipSkin = skinOld;
        E2ShadowBackground(bgColorF);
    } else {
        Hu3DShadowExec(bgColorF);
    }
}
#endif

static void Hu3DReflectModelExec(void)
{
    Mtx temp;
    Mtx modelview;
    Mtx44 proj;
    Vec pos;
    Vec target;
    HU3DCAMERA *cameraP = &Hu3DCamera[0];
    HU3DMODEL *modelP;
    GXColor clearColor = {};
    Hu3DDrawPreInit();
    GXSetCopyClear(clearColor, GX_MAX_Z24);
    MTXPerspective(proj, 50.0f, ((float)REFLECT_TEX_W/(float)REFLECT_TEX_H), 20.0f, 1000.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    GXSetScissor(0, 0, REFLECT_TEX_W, REFLECT_TEX_H);
    GXSetViewport(0, 0, REFLECT_TEX_W, REFLECT_TEX_H, 0, 1);
    HuSubVecF(&pos, &cameraP->pos, &cameraP->target);
    HuNormVecF(&pos, &pos);
    HuScaleVecF(&pos, &pos, -100);
    target.x = target.y = target.z = 0;
    MTXLookAt(Hu3DCameraMtx, &pos, &cameraP->up, &target);
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
    modelP = &Hu3DData[Hu3DReflectModelId];
    GXInvalidateTexAll();
    GXSetFog(GX_FOG_NONE, 0, 0, 0, 0, BGColor);
    if(!modelP->hsf) {
        return;
    }
    if((modelP->attr & HU3D_ATTR_DISPOFF) || (modelP->attr & HU3D_ATTR_HOOK)) {
        return;
    }
    if(modelP->motId != HU3D_MOTID_NONE) {
        Hu3DMotionExec(Hu3DReflectModelId, modelP->motId, modelP->motWork.time, FALSE);
    }
    if ((modelP->attr & (HU3D_ATTR_ENVELOPE_OFF|HU3D_ATTR_HOOKFUNC)) == 0 || (modelP->attr & HU3D_ATTR_MOTION_MODEL)) {
#ifdef TARGET_PC
        if ((modelP->motIdShape != HU3D_MOTID_NONE || (modelP->attr & HU3D_ATTR_CLUSTER_ON) || modelP->hsf->cenvNum != 0)
            && !PORT_SKIP_SKIN(modelP)) {
#endif
        InitVtxParm(modelP->hsf);
        if(modelP->motIdShape != HU3D_MOTID_NONE) {
            ShapeProc(modelP->hsf);
        }
        if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
            ClusterProc(modelP);
        }
        if(modelP->hsf->cenvNum) {
            EnvelopeProc(modelP->hsf);
        }
        PPCSync();
#ifdef TARGET_PC
        GXInvalidateVtxCache();
        }
#endif
    }
    MTXConcat(Hu3DCameraMtx, temp, modelview); //BUG: Use of uninitialized temporary matrix
    MTXConcat(Hu3DCameraMtx, modelP->mtx, modelview);
#ifdef TARGET_PC
    if(!PORT_SKIP_MODEL(modelP))
#endif
    Hu3DDraw(modelP, modelview, &modelP->scale);
    Hu3DDrawPost();
#ifdef TARGET_PC
    E2LightCacheBump();
#endif
    GXSetTexCopySrc(0, 0, REFLECT_TEX_W, REFLECT_TEX_H);
    GXSetTexCopyDst(REFLECT_TEX_W, REFLECT_TEX_H, GX_TF_RGB5A3, GX_FALSE);
    GXCopyTex(Hu3DReflectModelAnim->bmp->data, GX_TRUE);
    GXPixModeSync();
    GXSetViewport(0.0f, 0.0f, RenderMode->fbWidth, RenderMode->xfbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, RenderMode->fbWidth, RenderMode->efbHeight);
    MTXOrtho(proj, 0, 1, 0, 1, 0, 1);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetTevColor(GX_TEVREG0, BGColor);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(0);
    MTXIdentity(modelview);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0, 0, 0);
    GXPosition3f32(1, 0, 0);
    GXPosition3f32(1, 1, 0);
    GXPosition3f32(0, 1, 0);
    GXEnd();
}

HU3DPROJID Hu3DProjectionCreate(ANIMDATA *anim, float fov, float near, float far)
{
    HU3DPROJECTION *projP;
    HU3DPROJID projId;
    for(projP=&Hu3DProjection[0], projId=0; projId<HU3D_PROJ_MAX; projId++, projP++) {
        if(!projP->anim) {
            break;
        }
    }
    if(projId == HU3D_PROJ_MAX) {
        return HU3D_PROJID_NONE;
    }
    projP->anim = anim;
    projP->fov = fov;
    projP->near = near;
    projP->far = far;
    projP->camPos.x = 1000;
    projP->camPos.y = 1000;
    projP->camPos.z = 0;
    projP->camTarget.x = projP->camTarget.y = projP->camTarget.z = 0;
    projP->camUp.x = -1;
    projP->camUp.y = 1;
    projP->camUp.z = 0;
    MTXLightPerspective(projP->projMtx, fov, HU_DISP_ASPECT, 0.5f, -0.5f, 0.5f, 0.5f);
    HuNormVecF(&projP->camUp, &projP->camUp);
    projP->alpha = 128;
    Hu3DProjectionNum++;
    return projId;
}

void Hu3DProjectionKill(HU3DPROJID projId)
{
    HuSprAnimKill(Hu3DProjection[projId].anim);
    Hu3DProjection[projId].anim = NULL;
}

void Hu3DProjectionPosSet(HU3DPROJID projId, HuVecF *camPos, HuVecF *camUp, HuVecF *camTarget)
{
    Hu3DProjection[projId].camPos = *camPos;
    Hu3DProjection[projId].camTarget = *camTarget;
    Hu3DProjection[projId].camUp = *camUp;
}

void Hu3DProjectionTPLvlSet(HU3DPROJID projId, float tpLvl)
{
    Hu3DProjection[projId].alpha = tpLvl*255;
}

void Hu3DMipMapSet(void *animData, HU3DMODELID modelId, const char *bmpName)
{
    MDL_HSF_GUARD(modelId, )
#ifdef TARGET_PC
    Hu3DCrowdDirty(modelId);
#endif
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFATTRIBUTE *attrPtr;
    HSFBITMAP *bmp;
    ANIMBMP *animBmp;
    s16 i;
    ANIMDATA *anim;
    s32 dataSize;
    char *data;
    char *dataPtr;
    
    for(attrPtr=hsf->attribute, i=0; i<hsf->attributeNum; i++, attrPtr++) {
        if(!strcmp(bmpName, attrPtr->bitmap->name)) {
            break;
        }
    }
    if(i == hsf->attributeNum) {
        OSReport("Error: Not Found %s for MipMapSet\n", bmpName);
        return;
    }
    bmp = attrPtr->bitmap;
    anim = HuSprAnimRead(animData);
    animBmp = anim->bmp;
    for(dataSize=i=0; i<anim->bmpNum; i++, animBmp++) {
        dataSize += animBmp->dataSize;
    }
    data = HuMemDirectMallocNum(HEAP_MODEL, dataSize, modelP->mallocNo);
    dataPtr = data;
    animBmp = anim->bmp;
    bmp->data = dataPtr;
    bmp->sizeX = animBmp->sizeX;
    bmp->sizeY = animBmp->sizeY;
    bmp->palSize = animBmp->palNum;
    bmp->palData = animBmp->palData;
    bmp->maxLod = anim->bmpNum;
    switch (animBmp->dataFmt) { 
        case ANIM_BMP_RGBA8:
            bmp->dataFmt = HSF_BMPFMT_RGBA8;
            break;
        
        case ANIM_BMP_RGB5A3:
            bmp->dataFmt = HSF_BMPFMT_RGB5A3;
            break;
        
        case ANIM_BMP_C8:
            bmp->dataFmt = HSF_BMPFMT_CI_RGB5A3;
            bmp->pixSize = 8;
            break;
        
        case ANIM_BMP_C4:
            bmp->dataFmt = HSF_BMPFMT_CI_RGB5A3;
            bmp->pixSize = 4;
            break;
    }
    for(i=0; i<anim->bmpNum; i++, animBmp++) {
        memcpy(data, animBmp->data, animBmp->dataSize);
        data += animBmp->dataSize;
    }
    DCFlushRange(dataPtr, dataSize);
}

void Hu3DFbCopyExec(s16 x, s16 y, s16 w, s16 h, GXTexFmt texFmt, s16 mipmapF, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    if(mipmapF) {
        GXSetTexCopyDst(w/2, h/2, texFmt, mipmapF);
    } else {
        GXSetTexCopyDst(w, h, texFmt, mipmapF);
    }
    GXCopyTex(buf, GX_FALSE);
}

static void FbCopyLayerHook(s16 layerNo);

void Hu3DFbCopyLayerSet(s16 layerNo, s16 x, s16 y, s16 w, s16 h, GXTexFmt texFmt, s16 mipmapF, void *buf)
{
    FBCOPYLAYER *copyLayerP = &FbCopyLayer[layerNo];
    copyLayerP->layerNo = layerNo;
    copyLayerP->x = x;
    copyLayerP->y = y;
    copyLayerP->w = w;
    copyLayerP->h = h;
    copyLayerP->texFmt = texFmt;
    copyLayerP->mipmap = mipmapF;
    copyLayerP->buf = buf;
    layerHook[layerNo] = FbCopyLayerHook;
}

static void FbCopyLayerHook(s16 layerNo)
{
    FBCOPYLAYER *copyLayerP = &FbCopyLayer[layerNo];
    Hu3DFbCopyExec(copyLayerP->x, copyLayerP->y, copyLayerP->w, copyLayerP->h, copyLayerP->texFmt, copyLayerP->mipmap, copyLayerP->buf);
}

void Hu3DZClear(void)
{
    HU3DCAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx44 proj;
    Mtx modelview;
    Vec pos;
    Vec target;
    Vec up;
    float z;
    
    MTXPerspective(proj, cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
    GXSetProjection(proj, GX_PERSPECTIVE);
    GXSetViewport(cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH, cameraP->viewportNear, cameraP->viewportFar);
    GXSetScissor(cameraP->scissorX, cameraP->scissorY, cameraP->scissorW, cameraP->scissorH);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_GEQUAL, 0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetColorUpdate(GX_FALSE);
    pos.x = pos.y = pos.z = 0;
    target.x = target.y = 0;
    target.z = -100;
    up.x = up.z = 0;
    up.y = 1;
    MTXLookAt(modelview, &pos, &up, &target);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    z = cameraP->far-1;
    pos.x = pos.y = z*HuTan(cameraP->fov/2);
#ifdef TARGET_PC
    pos.x *= HU_DISP_ASPECT*PortWsScale();
#else
    pos.x *= HU_DISP_ASPECT;
#endif
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-pos.x, -pos.y, -z);
    GXPosition3f32(pos.x, -pos.y, -z);
    GXPosition3f32(pos.x, pos.y, -z);
    GXPosition3f32(-pos.x, pos.y, -z);
    GXSetColorUpdate(GX_TRUE);
}

void Hu3DZClearLayerSet(s16 layerNo)
{
    layerHook[layerNo] = (HU3DLAYERHOOK)Hu3DZClear;
}
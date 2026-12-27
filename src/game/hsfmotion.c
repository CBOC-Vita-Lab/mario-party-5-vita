#include "game/hu3d.h"
#include "game/hsfload.h"
#include "game/init.h"
#include "game/main.h"
#include "stddef.h"

#include "game/ClusterExec.h"
#include "game/EnvelopeExec.h"
#include "game/ShapeExec.h"

#define HU3D_MOTATTR_SHIFT_ALL (HU3D_MOTATTR_SHIFT_LOOP|HU3D_MOTATTR_SHIFT_PAUSE|HU3D_MOTATTR_SHIFT_REV)
#define HU3D_MOTATTR_NOSHIFT_ALL (HU3D_MOTATTR_LOOP|HU3D_MOTATTR_PAUSE|HU3D_MOTATTR_REV)
#define HU3D_MOTATTR_ALL (HU3D_MOTATTR_SHIFT_ALL|HU3D_MOTATTR_NOSHIFT_ALL)

#ifdef PORT_ID_FRONT
HU3DMOTION Hu3DMotionTbl[HU3D_MOTION_MAX+1];
#else
HU3DMOTION Hu3DMotion[HU3D_MOTION_MAX];
#endif

static HSFBITMAP *bitMapPtr;
#ifdef TARGET_PC
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static u32 e2MotGen[HU3D_MOTION_MAX];
static u32 e2ForceGen;
extern u32 GlobalCounter;
#endif


void Hu3DMotionInit(void)
{
    HU3DMOTION *motP;
    s16 i;
    for(motP = (HU3DMOTION *)Hu3DData, i=0; i<HU3D_MOTION_MAX; i++, motP++) {
        motP->hsf = NULL;
    }
}

HU3DMOTID Hu3DMotionCreate(void *data)
{
    HU3DMOTION *motP;
    HU3DMOTID motId;
    for(motP = Hu3DMotion, motId=0; motId<HU3D_MOTION_MAX; motId++, motP++) {
        if(!motP->hsf) {
            break;
        }
    }
    if(motId == HU3D_MOTION_MAX) {
        OSReport("Error: Create Motion Over!\n");
        return HU3D_MOTID_NONE;
    }
    motP->hsf = LoadHSF(data);
#ifdef TARGET_PC
    e2MotGen[motId]++;
#endif
    motP->attr = 0;
    motP->modelId = HU3D_MODELID_NONE;
    return motId;
}

HU3DMOTID Hu3DMotionModelCreate(HU3DMODELID modelId)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP;
    HU3DMOTID motId;
    for(motP = Hu3DMotion, motId=0; motId<HU3D_MOTION_MAX; motId++, motP++) {
        if(!motP->hsf) {
            break;
        }
    }
    if(motId == HU3D_MOTION_MAX) {
        OSReport("Error: Create Motion Over!\n");
        return HU3D_MOTID_NONE;
    }
    motP->hsf = modelP->hsf;
#ifdef TARGET_PC
    e2MotGen[motId]++;
#endif
    motP->attr = 0;
    motP->modelId = modelId;
    modelP->motIdSrc = motId;
    return motId;
}

#ifdef TARGET_PC
extern void Hu3DCrowdMotionKill(HU3DMOTID motId); /* hsfcrowd.inc */
#endif
BOOL Hu3DMotionKill(HU3DMOTID motId)
{
    MOT_GUARD(motId, 0)
    HU3DMOTION *motP = &Hu3DMotion[motId];
    HU3DMODEL *modelP;
    s16 i;
    if(!motP->hsf) {
        return FALSE;
    }
    for(modelP=&Hu3DData[0], i=0; i<HU3D_MODEL_MAX; i++, modelP++) {
        if(!modelP->hsf || motP->modelId == i) {
            continue;
        }
        if(modelP->motId == motId ||
            modelP->motIdShape == motId ||
            modelP->motIdOvl == motId ||
            modelP->motIdShift == motId ||
            modelP->motIdCluster[0] == motId ||
            modelP->motIdCluster[1] == motId ||
            modelP->motIdCluster[2] == motId ||
            modelP->motIdCluster[3] == motId) {
                break;
            }
    }
    if(i != HU3D_MODEL_MAX) {
        return FALSE;
    }
#ifdef TARGET_PC
    Hu3DCrowdMotionKill(motId);
#endif
    if(motP->modelId == HU3D_MODELID_NONE) {
#ifdef BYTESWAPPING
        KillHSF(motP->hsf);
#else
        HuMemDirectFree(motP->hsf);
#endif
    } else {
        Hu3DData[motP->modelId].motIdSrc = HU3D_MOTID_NONE;
    }
    motP->hsf = NULL;
    return TRUE;
}

void Hu3DMotionAllKill(void)
{
    HU3DMOTION *motP;
    HU3DMOTID motId;
    for(motP = Hu3DMotion, motId=0; motId<HU3D_MOTION_MAX; motId++, motP++) {
        if(motP->hsf) {
            Hu3DMotionKill(motId);
        }
    }
}

void Hu3DMotionSet(HU3DMODELID modelId, HU3DMOTID motId)
{
    MDL_GUARD(modelId, )
    if(motId == HU3D_MOTID_NONE) {
        HU3DMODEL *modelP = &Hu3DData[modelId];
        s16 i;
        if(modelP->motId == modelP->motIdSrc) {
            return;
        }
        modelP->motWork.speed = 1;
        for(i=0; i<HU3D_CLUSTER_MAX; i++) {
            modelP->motIdCluster[i] = HU3D_MOTID_NONE;
        }
        modelP->motIdOvl = HU3D_MOTID_NONE;
        modelP->motIdShift = HU3D_MOTID_NONE;
        modelP->motIdShape = HU3D_MOTID_NONE;
        modelP->motWork.time = 0;
        modelP->motId = HU3D_MOTID_NONE;
    } else {
        Hu3DData[modelId].motIdShift = HU3D_MOTID_NONE;
        Hu3DData[modelId].motId = motId;
        Hu3DData[modelId].motWork.time = 0;
        Hu3DData[modelId].motWork.start = 0;
        Hu3DData[modelId].motWork.end = Hu3DMotionMaxTimeGet(modelId);
    }
}

void Hu3DMotionOverlaySet(HU3DMODELID modelId, HU3DMOTID motId)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].motIdOvl = motId;
    Hu3DData[modelId].motOvlWork.time = 0;
    Hu3DData[modelId].motOvlWork.speed = 1;
}

void Hu3DMotionOverlayReset(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].motIdOvl = HU3D_MOTID_NONE;
}

float Hu3DMotionOverlayTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    return Hu3DData[modelId].motOvlWork.time;
}

float Hu3DMotionOverlayMaxTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return Hu3DMotionMotionMaxTimeGet(modelP->motIdOvl);
}

void Hu3DMotionOverlayTimeSet(HU3DMODELID modelId, float time)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].attr |= HU3D_ATTR_MOTION_MODEL;
    Hu3DData[modelId].motOvlWork.time = time;
}

void Hu3DMotionOverlaySpeedSet(HU3DMODELID modelId, float speed)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].motOvlWork.speed = speed;
}

BOOL Hu3DMotionOverlayEndCheck(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, TRUE)
    if(!(Hu3DData[modelId].motAttr  & HU3D_MOTATTR_OVL_REV)) {
        return Hu3DMotionOverlayMaxTimeGet(modelId) <= Hu3DMotionOverlayTimeGet(modelId)+0.0001;
    } else {
        return Hu3DMotionOverlayTimeGet(modelId) <= 0;
    }
}

void Hu3DMotionShiftSet(HU3DMODELID modelId, HU3DMOTID motId, float start, float end, u32 attr)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP = &Hu3DMotion[motId];
    u32 motAttr;
    attr &= ~HU3D_MOTATTR;
    motAttr = HU3D_MOTATTR_NONE;
    if(modelP->motIdShift != HU3D_MOTID_NONE) {
        modelP->motId = modelP->motIdShift;
        modelP->motWork.time = modelP->motShiftWork.time;
        modelP->motWork.speed = modelP->motShiftWork.speed;
        modelP->motWork.start = modelP->motShiftWork.start;
        modelP->motWork.end = modelP->motShiftWork.end;
        if(attr & HU3D_MOTATTR_SHIFT_LOOP) {
            motAttr |= HU3D_MOTATTR_LOOP;
        }
        if(attr & HU3D_MOTATTR_SHIFT_PAUSE) {
            motAttr |= HU3D_MOTATTR_PAUSE;
        }
        if(attr & HU3D_MOTATTR_SHIFT_REV) {
            motAttr |= HU3D_MOTATTR_REV;
        }
        modelP->motAttr &= ~HU3D_MOTATTR_ALL;
        modelP->motAttr |= motAttr;
        modelP->motAttr &= ~HU3D_MOTATTR;
    } else {
        modelP->motAttr &= ~HU3D_MOTATTR_SHIFT_ALL;
    }
    modelP->motIdShift = motId;
    modelP->motShiftWork.time = start;
    modelP->motShiftWork.speed = 1;
    modelP->motOvlWork.start = 0;
    modelP->motOvlWork.end = end;
    modelP->motShiftWork.start = 0;
    modelP->motShiftWork.end = Hu3DMotionShiftMaxTimeGet(modelId);
    if(attr & HU3D_MOTATTR_LOOP) {
        motAttr |= HU3D_MOTATTR_SHIFT_LOOP;
    }
    if(attr & HU3D_MOTATTR_PAUSE) {
        motAttr |= HU3D_MOTATTR_SHIFT_PAUSE;
    }
    if(attr & HU3D_MOTATTR_REV) {
        motAttr |= HU3D_MOTATTR_SHIFT_REV;
    }
    attr &= ~HU3D_MOTATTR_NOSHIFT_ALL;
    modelP->motAttr |= motAttr|attr;
    modelP->motAttr &= ~HU3D_MOTATTR;
}

void Hu3DMotionShapeSet(HU3DMODELID modelId, HU3DMOTID motId)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].motIdShape = motId;
    Hu3DData[modelId].motShapeWork.time = 0;
    Hu3DData[modelId].motShapeWork.speed = 1;
    Hu3DData[modelId].motShapeWork.start = 0;
    Hu3DData[modelId].motShapeWork.end = Hu3DMotionShapeMaxTimeGet(modelId);
}

HU3DMOTID Hu3DMotionShapeIDGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, -1)
    return Hu3DData[modelId].motIdShape;
}

void Hu3DMotionShapeSpeedSet(HU3DMODELID modelId, float speed)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motShapeWork.speed = speed;
}

void Hu3DMotionShapeTimeSet(HU3DMODELID modelId, float time)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].attr |= HU3D_ATTR_MOTION_MODEL;
    Hu3DData[modelId].motShapeWork.time = time;
}

float Hu3DMotionShapeMaxTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return Hu3DMotionMotionMaxTimeGet(modelP->motIdShape);
}

void Hu3DMotionShapeStartEndSet(HU3DMODELID modelId, float start, float end)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motShapeWork.start = start;
    modelP->motShapeWork.end = end;
}

s16 Hu3DMotionClusterSet(HU3DMODELID modelId, HU3DMOTID motId)
{
    MDL_GUARD(modelId, 0)
    MOT_HSF_GUARD(motId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    s16 i;
    for(i=0; i<HU3D_CLUSTER_MAX; i++) {
        if(modelP->motIdCluster[i] == HU3D_MOTID_NONE) {
            modelP->motIdCluster[i] = motId;
            modelP->clusterTime[i] = 0;
            modelP->clusterSpeed[i] = 1;
            modelP->clusterAttr[i] = HU3D_ATTR_NONE;
            modelP->attr |= HU3D_ATTR_CLUSTER_ON;
            ClusterAdjustObject(modelP->hsf, Hu3DMotion[motId].hsf);
            return i;
        }
    }
    OSReport("Error: Cluster Entry Over\n");
    return HU3D_CLUSTER_NONE;
}

s16 Hu3DMotionClusterNoSet(HU3DMODELID modelId, HU3DMOTID motId, s16 clusterNo)
{
    MDL_GUARD(modelId, 0)
    MOT_HSF_GUARD(motId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    Hu3DMotionClusterReset(modelId, clusterNo);
    modelP->motIdCluster[clusterNo] = motId;
    modelP->clusterTime[clusterNo] = 0;
    modelP->clusterSpeed[clusterNo] = 1;
    modelP->attr |= HU3D_ATTR_CLUSTER_ON;
    ClusterAdjustObject(modelP->hsf, Hu3DMotion[motId].hsf);
    return clusterNo;
}

void Hu3DMotionShapeReset(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    Hu3DData[modelId].motIdShape = HU3D_MOTID_NONE;
}

void Hu3DMotionClusterReset(HU3DMODELID modelId, s16 clusterNo)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    s16 i;
    if(clusterNo == HU3D_CLUSTER_NONE) {
        for(i=0; i<HU3D_CLUSTER_MAX; i++) {
            modelP->motIdCluster[i] = HU3D_MOTID_NONE;
        }
        modelP->attr &= ~HU3D_ATTR_CLUSTER_ON;
    } else {
        modelP->motIdCluster[clusterNo] = HU3D_MOTID_NONE;
        for(i=0; i<HU3D_CLUSTER_MAX; i++) {
            if(modelP->motIdCluster[i] != HU3D_MOTID_NONE) {
                return;
            }
        }
        modelP->attr &= ~HU3D_ATTR_CLUSTER_ON;
    }
}

void Hu3DMotionClusterSpeedSet(HU3DMODELID modelId, s16 clusterNo, float speed)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->clusterSpeed[clusterNo] = speed;
}

void Hu3DMotionClusterTimeSet(HU3DMODELID modelId, s16 clusterNo, float time)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->clusterTime[clusterNo] = time;
}


float Hu3DMotionClusterMaxTimeGet(HU3DMODELID modelId, s16 clusterNo)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return Hu3DMotionMotionMaxTimeGet(modelP->motIdCluster[clusterNo]);
}

HU3DMOTID Hu3DMotionIDGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, -1)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return modelP->motId;
}

HU3DMOTID Hu3DMotionShiftIDGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, -1)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return modelP->motIdShift;
}

void Hu3DMotionTimeSet(HU3DMODELID modelId, float time)
{
    MDL_HSF_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    if(Hu3DMotionMaxTimeGet(modelId) <= time) {
        time = Hu3DMotionMaxTimeGet(modelId);
    }
    if(time < 0) {
        time = 0;
    }
    modelP->motWork.time = time;
    if(modelP->hsf != ((void *)-1) && modelP->hsf->cenvNum != 0 && (modelP->motAttr & HU3D_MOTATTR_PAUSE)) {
        modelP->attr |= HU3D_ATTR_MOTION_MODEL;
    }
}

float Hu3DMotionTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return modelP->motWork.time;
}

float Hu3DMotionShiftTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    return modelP->motShiftWork.time;
}

float Hu3DMotionMaxTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP;
    HSFMOTION *hsfMotP;
    s16 maxTime;
    if(modelP->motId == HU3D_MOTID_NONE) {
        return 0;
    }
    MOT_HSF_GUARD(modelP->motId, 0)
    motP = &Hu3DMotion[modelP->motId];
    hsfMotP = motP->hsf->motion;
    maxTime = hsfMotP->maxTime+0.0001;
    return maxTime;
}

float Hu3DMotionShiftMaxTimeGet(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, 0)
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP;
    HSFMOTION *hsfMotP;
    s16 maxTime;
    if(modelP->motIdShift == HU3D_MOTID_NONE) {
        return 0;
    }
    MOT_HSF_GUARD(modelP->motIdShift, 0)
    motP = &Hu3DMotion[modelP->motIdShift];
    hsfMotP = motP->hsf->motion;
    maxTime = hsfMotP->maxTime+0.0001;
    return maxTime;
}

void Hu3DMotionShiftStartEndSet(HU3DMODELID modelId, float start, float end)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motShiftWork.start = start;
    modelP->motShiftWork.end = end;
}

float Hu3DMotionMotionMaxTimeGet(HU3DMOTID motId)
{
    MOT_GUARD(motId, 0)
    HU3DMOTION *motP = &Hu3DMotion[motId];
    HSFMOTION *hsfMotP;
    s16 maxTime;
    if(!motP->hsf) {
        return 0;
    }
    hsfMotP = motP->hsf->motion;
    maxTime = hsfMotP->maxTime+0.0001;
    return maxTime;
}

void Hu3DMotionStartEndSet(HU3DMODELID modelId, float start, float end)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motWork.start = start;
    modelP->motWork.end = end;
}

BOOL Hu3DMotionEndCheck(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, TRUE)
    if(!(Hu3DData[modelId].motAttr & HU3D_MOTATTR_REV)) {
        return Hu3DData[modelId].motWork.end <= Hu3DMotionTimeGet(modelId)+0.0001;
    } else {
        return Hu3DMotionTimeGet(modelId) <= Hu3DData[modelId].motWork.start;
    }
}

void Hu3DMotionSpeedSet(HU3DMODELID modelId, float speed)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motWork.speed = speed;
}

void Hu3DMotionShiftSpeedSet(HU3DMODELID modelId, float speed)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motShiftWork.speed = speed;
}

void Hu3DMotionNoMotSet(HU3DMODELID modelId, const char *objName, u32 forceAttr)
{
    MDL_HSF_GUARD(modelId, )
    HSFOBJECT *objP = Hu3DModelObjPtrGet(modelId, objName);
    HSFCONSTDATA *constData;
    if(!objP->constData) {
        constData = ObjConstantMake(objP, Hu3DData[modelId].mallocNo);
    } else {
        constData = objP->constData;
    }
#ifdef TARGET_PC
    if((constData->attr & forceAttr) != forceAttr) {
        e2ForceGen++;
    }
#endif
    constData->attr |= forceAttr;
    if(forceAttr & HU3D_CONST_FORCE_POSX) {
        objP->mesh.curr.pos.x = objP->mesh.base.pos.x;
    }
    if(forceAttr & HU3D_CONST_FORCE_POSY) {
        objP->mesh.curr.pos.y = objP->mesh.base.pos.y;
    }
    if(forceAttr & HU3D_CONST_FORCE_POSZ) {
        objP->mesh.curr.pos.z = objP->mesh.base.pos.z;
    }
    if(forceAttr & HU3D_CONST_FORCE_ROTX) {
        objP->mesh.curr.rot.x = objP->mesh.base.rot.x;
    }
    if(forceAttr & HU3D_CONST_FORCE_ROTY) {
        objP->mesh.curr.rot.y = objP->mesh.base.rot.y;
    }
    if(forceAttr & HU3D_CONST_FORCE_ROTZ) {
        objP->mesh.curr.rot.z = objP->mesh.base.rot.z;
    }
}

void Hu3DMotionNoMotReset(HU3DMODELID modelId, const char *objName, u32 forceAttr)
{
    MDL_HSF_GUARD(modelId, )
    HSFOBJECT *objP = Hu3DModelObjPtrGet(modelId, objName);
    HSFCONSTDATA *constData = objP->constData;
    constData->attr &= ~forceAttr;
#ifdef TARGET_PC
    e2ForceGen++;
#endif
}

void Hu3DMotionForceSet(HU3DMODELID modelId, const char *objName, u32 forceAttr, float value)
{
    MDL_HSF_GUARD(modelId, )
    HSFOBJECT *objP = Hu3DModelObjPtrGet(modelId, objName);
    HSFCONSTDATA *constData;
    if(!objP->constData) {
        constData = ObjConstantMake(objP, Hu3DData[modelId].mallocNo);
    } else {
        constData = objP->constData;
    }
#ifdef TARGET_PC
    if((constData->attr & forceAttr) != forceAttr) {
        e2ForceGen++;
    }
#endif
    constData->attr |= forceAttr;
    if(forceAttr & HU3D_CONST_FORCE_POSX) {
        objP->mesh.curr.pos.x = value;
    }
    if(forceAttr & HU3D_CONST_FORCE_POSY) {
        objP->mesh.curr.pos.y = value;
    }
    if(forceAttr & HU3D_CONST_FORCE_POSZ) {
        objP->mesh.curr.pos.z = value;
    }
    if(forceAttr & HU3D_CONST_FORCE_ROTX) {
        objP->mesh.curr.rot.x = value;
    }
    if(forceAttr & HU3D_CONST_FORCE_ROTY) {
        objP->mesh.curr.rot.y = value;
    }
    if(forceAttr & HU3D_CONST_FORCE_ROTZ) {
        objP->mesh.curr.rot.z = value;
    }
}

void Hu3DMotionTimingHookSet(HU3DMODELID modelId, HU3DTIMINGHOOK timingHook)
{
    MDL_HSF_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    s16 i;
    HSFOBJECT *objPtr;
    
    modelP->timingHook = timingHook;
    for(objPtr=hsf->object, i=0; i<hsf->objectNum; objPtr++, i++) {
        HSFOBJECT *obj = objPtr;
        char *name;
        for(name = obj->name; *name; name++) {
            if(name[0] == 'N' && name[1] == 'O' && name[2] == 'W') {
                modelP->timingHookObj = obj;
                return;
            }
        }
    }
}

void Hu3DMotionAttrSet(HU3DMOTID motId, u16 attr)
{
    MOT_GUARD(motId, )
    HU3DMOTION *motP = &Hu3DMotion[motId];
    motP->attr |= attr;
}

void Hu3DMotionAttrReset(HU3DMOTID motId, u16 attr)
{
    MOT_GUARD(motId, )
    HU3DMOTION *motP = &Hu3DMotion[motId];
    motP->attr &= ~attr;
}

void Hu3DMotionNext(HU3DMODELID modelId)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP = &Hu3DMotion[modelP->motId];
    u32 attr = modelP->motAttr;
    HSFMOTION *hsfMotP;
    
    if(modelP->motId != HU3D_MOTID_NONE) {
        hsfMotP = motP->hsf->motion;
        motP = &Hu3DMotion[modelP->motId];
        if(!(attr & HU3D_MOTATTR_PAUSE)) {
            modelP->attr |= HU3D_ATTR_MOTION_MODEL;
            if(!(attr & HU3D_MOTATTR_REV)) {
                modelP->motWork.time += modelP->motWork.speed*minimumVcountf;
            } else {
                modelP->motWork.time -= modelP->motWork.speed*minimumVcountf;
            }
            if(attr & HU3D_MOTATTR_LOOP) {
                if(modelP->motWork.time < modelP->motWork.start) {
                    modelP->motWork.time = modelP->motWork.end-(modelP->motWork.start-modelP->motWork.time);
                } else if(modelP->motWork.time >= modelP->motWork.end) {
                    modelP->motWork.time = modelP->motWork.start+(modelP->motWork.time-modelP->motWork.end);
                }
            } else if(modelP->motWork.time < 0.0f) {
                modelP->motWork.time = 0.0f;
            } else if(modelP->motWork.time >= modelP->motWork.end) {
                modelP->motWork.time = modelP->motWork.end;
            }
        }
    }
    if(modelP->motIdOvl != HU3D_MOTID_NONE) {
        motP = &Hu3DMotion[modelP->motIdOvl];
        hsfMotP = motP->hsf->motion;
        if(!(attr & HU3D_MOTATTR_OVL_PAUSE)) {
            modelP->attr |= HU3D_ATTR_MOTION_MODEL;
            if(!(attr & HU3D_MOTATTR_OVL_REV)) {
                modelP->motOvlWork.time += modelP->motOvlWork.speed*minimumVcountf;
            } else {
                modelP->motOvlWork.time -= modelP->motOvlWork.speed*minimumVcountf;
            }
            if(attr & HU3D_MOTATTR_OVL_LOOP) {
                if(modelP->motOvlWork.time < 0.0f) {
                    modelP->motOvlWork.time = hsfMotP->maxTime;
                } else if(modelP->motOvlWork.time >= hsfMotP->maxTime) {
                    modelP->motOvlWork.time = 0;
                }
            } else if(modelP->motOvlWork.time < 0.0f) {
                modelP->motOvlWork.time = 0.0f;
            } else if(modelP->motOvlWork.time >= hsfMotP->maxTime) {
                modelP->motOvlWork.time = hsfMotP->maxTime;
            }
        }
    }
    if(modelP->motIdShift != HU3D_MOTID_NONE) {
        modelP->attr |= HU3D_ATTR_MOTION_MODEL;
        if(!(attr & HU3D_MOTATTR_EXECSHIFT)) {
            modelP->motOvlWork.start += minimumVcountf;
            if(modelP->motOvlWork.start >= modelP->motOvlWork.end) {
                modelP->motId = modelP->motIdShift;
                modelP->motWork.time = modelP->motShiftWork.time;
                modelP->motWork.speed = modelP->motShiftWork.speed;
                modelP->motWork.start = modelP->motShiftWork.start;
                modelP->motWork.end = modelP->motShiftWork.end;
                modelP->motIdShift = HU3D_MOTID_NONE;
                attr = HU3D_MOTATTR_NONE;
                if(modelP->motAttr & HU3D_MOTATTR_SHIFT_LOOP) {
                    attr |= HU3D_MOTATTR_LOOP;
                }
                if(modelP->motAttr & HU3D_MOTATTR_SHIFT_PAUSE) {
                    attr |= HU3D_MOTATTR_PAUSE;
                }
                if(modelP->motAttr & HU3D_MOTATTR_SHIFT_REV) {
                    attr |= HU3D_MOTATTR_REV;
                }
                modelP->motAttr &= ~HU3D_MOTATTR_ALL;
                modelP->motAttr |= attr;
                modelP->motAttr &= ~HU3D_MOTATTR;
                goto end_shift;
            }
        }
        if(!(modelP->motAttr & HU3D_MOTATTR_SHIFT_PAUSE)) {
            motP = &Hu3DMotion[modelP->motIdShift];
            if(!(modelP->motAttr & HU3D_MOTATTR_SHIFT_REV)) {
                modelP->motShiftWork.time += modelP->motShiftWork.speed*minimumVcountf;
            } else {
                modelP->motShiftWork.time -= modelP->motShiftWork.speed*minimumVcountf;
            }
            if(modelP->motAttr & HU3D_MOTATTR_SHIFT_LOOP) {
                if(modelP->motShiftWork.time < modelP->motShiftWork.start) {
                    modelP->motShiftWork.time = modelP->motShiftWork.end;
                } else if(modelP->motShiftWork.time >= modelP->motShiftWork.end) {
                    modelP->motShiftWork.time = modelP->motShiftWork.start;
                }
            } else if(modelP->motShiftWork.time < modelP->motShiftWork.start) {
                modelP->motShiftWork.time = modelP->motShiftWork.start;
            } else if(modelP->motShiftWork.time >= modelP->motShiftWork.end) {
                modelP->motShiftWork.time = modelP->motShiftWork.end;
            }
        }
    }
    end_shift:
    if(modelP->motIdShape != HU3D_MOTID_NONE && !(attr & HU3D_MOTATTR_SHAPE_PAUSE)) {
        modelP->attr |= HU3D_ATTR_MOTION_MODEL;
        motP = &Hu3DMotion[modelP->motIdShape];
        hsfMotP = motP->hsf->motion;
        if(!(attr & HU3D_MOTATTR_SHAPE_REV)) {
            modelP->motShapeWork.time += modelP->motShapeWork.speed*minimumVcountf;
        } else {
            modelP->motShapeWork.time -= modelP->motShapeWork.speed*minimumVcountf;
        }
        if(attr & HU3D_MOTATTR_SHAPE_LOOP) {
            if(modelP->motShapeWork.time < modelP->motShapeWork.start) {
                modelP->motShapeWork.time = modelP->motShapeWork.end;
            } else if(modelP->motShapeWork.time >= modelP->motShapeWork.end) {
                modelP->motShapeWork.time = modelP->motShapeWork.start;
            }
        } else if(modelP->motShapeWork.time < modelP->motShapeWork.start) {
            modelP->motShapeWork.time = modelP->motShapeWork.start;
        } else if(modelP->motShapeWork.time >= modelP->motShapeWork.end) {
            modelP->motShapeWork.time = modelP->motShapeWork.end;
        }
    }
    if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
        s16 i;
        for(i=0; i<HU3D_CLUSTER_MAX; i++) {
            if(modelP->motIdCluster[i] == HU3D_MOTID_NONE) {
                continue;
            }
            if(modelP->clusterAttr[i] & HU3D_CLUSTER_ATTR_PAUSE) {
                continue;
            }
            modelP->attr |= HU3D_ATTR_MOTION_MODEL;
            motP = &Hu3DMotion[modelP->motIdCluster[i]];
            hsfMotP = motP->hsf->motion;
            if(!(modelP->clusterAttr[i] & HU3D_CLUSTER_ATTR_REV)) {
                modelP->clusterTime[i] += modelP->clusterSpeed[i]*minimumVcountf;
            } else {
                modelP->clusterTime[i] -= modelP->clusterSpeed[i]*minimumVcountf;
            }
            if(modelP->clusterAttr[i] & HU3D_CLUSTER_ATTR_LOOP) {
                if(modelP->clusterTime[i] < 0.0f) {
                    modelP->clusterTime[i] = hsfMotP->maxTime;
                } else if(modelP->clusterTime[i] >= hsfMotP->maxTime) {
                    modelP->clusterTime[i] = 0.0f;
                }
            } else if(modelP->clusterTime[i] < 0.0f) {
                modelP->clusterTime[i] = 0.0f;
            } else if(modelP->clusterTime[i] >= hsfMotP->maxTime) {
                modelP->clusterTime[i] = hsfMotP->maxTime;
            }
        }
    }
    
}

#define HU3D_CONST_FORCE_POS (HU3D_CONST_FORCE_POSX|HU3D_CONST_FORCE_POSY|HU3D_CONST_FORCE_POSZ)
#define HU3D_CONST_FORCE_ROT (HU3D_CONST_FORCE_ROTX|HU3D_CONST_FORCE_ROTY|HU3D_CONST_FORCE_ROTZ)

#define HU3D_CONST_FORCE_ANY (HU3D_CONST_FORCE_POS|HU3D_CONST_FORCE_ROT)

static BOOL MLoopCheck(HSFOBJECT *objPtr);
static BOOL TimingHookCheck(HU3DMODELID modelId, HU3DMOTID motId, HSFOBJECT *objP);

#define OBJ_TRX_NONE ((float *)-1)

float *GetObjTRXPtr(HSFOBJECT *arg0, u16 channel);

#ifdef TARGET_PC
/* GetObjTRXPtr's answers without its chain of compares, inlined into the two per-track loops (port/tests/trxptr_test.sh compares
 * every channel and force bit). The FORCE_POSX..ROTZ bits follow one another. */
static inline float *E2TrxPtr(HSFOBJECT *objPtr, u32 channel)
{
    HSFCONSTDATA *constData = objPtr->constData;
    float *p;
    u32 n;

    if ((n = channel - HSF_CHANNEL_ROTX) <= 2) {
        p = &objPtr->mesh.curr.rot.x + n;
        n += 3;
    } else if ((n = channel - HSF_CHANNEL_POSX) <= 2) {
        p = &objPtr->mesh.curr.pos.x + n;
    } else if ((n = channel - HSF_CHANNEL_SCALEX) <= 2) {
        return &objPtr->mesh.curr.scale.x + n;
    } else {
        return OBJ_TRX_NONE;
    }
    return (constData && (constData->attr & (HU3D_CONST_FORCE_POSX << n))) ? OBJ_TRX_NONE : p;
}
#define E2_TRX_PTR E2TrxPtr
#else
#define E2_TRX_PTR GetObjTRXPtr
#endif

#ifdef TARGET_PC
/* Most tracks of a motion hold one value for its whole length: of the 5500 a board runs per step some 5000 are such, and each cost a trip to
 * the track, the object and its record.  A plan sorts a model's motion once: the constant ones become a ready transform per object (and a
 * short list of material values), written in one pass in place of the copy of the base pose; only the others run as tracks, in their order.
 * What the model holds afterwards is the same, bit for bit (MP5_MOTPLAN=2 runs both ways and compares; 0 = off).
 * The original way is taken when that could differ: a joint or field held by Hu3DMotionForceSet / NoMotSet, two tracks for one
 * field, and the steps in which the model's timing hook fires (it may look at the half-made pose). */
typedef struct {
    float v[9];
    u32 mask;                /* which of them the motion holds constant; and what it holds of the object's switches: */
} E2MOTTRS;
#define E2MOT_LOCK (1u << 16)       /* a constant lock track ... */
#define E2MOT_LOCK_SET (1u << 17)   /* ... that sets the bit (else it clears it) */
#define E2MOT_DISP (1u << 18)       /* a constant display track */
#define E2MOT_DISP_SET (1u << 19)
typedef struct {
    void *p;
    float f;                 /* kind 1, 2 */
    u8 kind;                 /* 0: a colour byte, 1: float, 2: invAlpha (left alone while the game holds it) */
    u8 v;
} E2MOTMAT;
typedef struct {
    const HSFDATA *hsf;
    const HSFOBJECT *object;
    const HSFMATERIAL *material;
    const HSFTRACK *track;
    s32 objectNum, numTracks;
    HU3DMOTID motId;
    u32 motGen, forceGen;
    BOOL okF, forcedF;
    void *mem;
    u32 memSize;
    E2MOTTRS *trs;
    HSFTRACK **dyn;
    E2MOTMAT *mat;
    s32 dynNum, matNum;
    float *memo;             /* MP5_MOTMEMO: what the running tracks gave at memoTime: a motion that stands still is not read again */
    float memoTime;
    u32 memoAttr;            /* 0: nothing kept */
    BOOL plainF;             /* no running track moves a camera or a light */
    const HSFOBJECT *hookObj; /* the timing hook's object, whose lock track has to run, or NULL */
    u32 resetF;              /* the motion can move its own start: the lock tracks that do have to run */
} E2MOTPLAN;
static E2MOTPLAN e2MotPlan[HU3D_MODEL_MAX];
static u32 e2MotGen[HU3D_MOTION_MAX]; /* moves when a motion is loaded or its tracks are pointed at other objects */
static u32 e2ForceGen;                /* moves when a joint is held or let go */
static s32 e2MotMode = -1;
static u32 e2MotMem, e2MotStat[6];    /* runs, plans made, given up, tracks run, tracks a full run would take, differences */
#define E2MOT_MEM_MAX (768 << 10)

extern int PortCfgInt(const char *key, int def);

void Hu3DMotionPlanForget(HU3DMODELID modelId)
{
    E2MOTPLAN *planP = &e2MotPlan[modelId];
    planP->hsf = NULL;
    if(planP->mem) { /* give the block back, or a long session reaches E2MOT_MEM_MAX and no new model gets a plan */
        free(planP->mem);
        planP->mem = NULL;
        e2MotMem -= planP->memSize;
        planP->memSize = 0;
    }
}

static inline const HSFOBJECT *E2MotHookObj(const HU3DMODEL *modelP)
{
    return modelP->timingHook ? modelP->timingHookObj : NULL;
}

/* does SetObjAttrMotion know this channel? */
static BOOL E2MotAttrUsed(u32 channel)
{
    return channel - HSF_CHANNEL_POSX <= 2u || channel - HSF_CHANNEL_ROTX <= 5u || channel - HSF_CHANNEL_KCOLOR <= 2u || channel == HSF_CHANNEL_BITMAP;
}

static BOOL E2MotConst(const HSFTRACK *trackP, float *value)
{
    if(trackP->curveType == HSF_CURVE_CONST) {
        *value = trackP->value;
        return TRUE;
    }
    if((trackP->curveType == HSF_CURVE_LINEAR || trackP->curveType == HSF_CURVE_BEZIER || trackP->curveType == HSF_CURVE_STEP) && trackP->numKeyframes == 1) {
        *value = ((const float *)trackP->data)[1];
        return TRUE;
    }
    return FALSE;
}

static s32 E2MotField(u32 channel)
{
    if(channel - HSF_CHANNEL_POSX <= 2u) {
        return channel - HSF_CHANNEL_POSX;
    }
    if(channel - HSF_CHANNEL_ROTX <= 2u) {
        return 3 + channel - HSF_CHANNEL_ROTX;
    }
    if(channel - HSF_CHANNEL_SCALEX <= 2u) {
        return 6 + channel - HSF_CHANNEL_SCALEX;
    }
    return -1;
}

static s32 E2MotMatField(HSFMATERIAL *matP, u32 channel, E2MOTMAT *out, float value)
{
    float weight = value;
    s32 no;
    if(value > 1) {
        weight = 1;
    } else if(value < 0) {
        weight = 0;
    }
    out->kind = 0;
    out->f = weight;
    out->v = weight*255;
    switch(channel) {
        case HSF_CHANNEL_LITCOLOR_R: out->p = &matP->litColor[0]; no = 0; break;
        case HSF_CHANNEL_LITCOLOR_G: out->p = &matP->litColor[1]; no = 1; break;
        case HSF_CHANNEL_LITCOLOR_B: out->p = &matP->litColor[2]; no = 2; break;
        case HSF_CHANNEL_COLOR_R: out->p = &matP->color[0]; no = 3; break;
        case HSF_CHANNEL_COLOR_G: out->p = &matP->color[1]; no = 4; break;
        case HSF_CHANNEL_COLOR_B: out->p = &matP->color[2]; no = 5; break;
        case HSF_CHANNEL_SHADOWCOLOR_R: out->p = &matP->shadowColor[0]; no = 6; break;
        case HSF_CHANNEL_SHADOWCOLOR_G: out->p = &matP->shadowColor[1]; no = 7; break;
        case HSF_CHANNEL_SHADOWCOLOR_B: out->p = &matP->shadowColor[2]; no = 8; break;
        case HSF_CHANNEL_INVALPHA: out->p = &matP->invAlpha; out->kind = 2; no = 9; break;
        case HSF_CHANNEL_REFALPHA: out->p = &matP->refAlpha; out->kind = 1; no = 10; break;
        default: return -1;
    }
    return no;
}

static void E2MotPlanMake(E2MOTPLAN *planP, HSFDATA *hsf, HSFMOTION *hsfMotP, HU3DMOTID motId, const HSFOBJECT *hookObj, u32 resetF)
{
    static s32 flagsF = -1; /* MP5_MOTFLAGS (default 1; 0: as before): lock and display tracks in the plan, tracks without any effect left out */
    HSFTRACK *trackP = hsfMotP->track;
    const s32 objNum = hsf->objectNum, matNum = hsf->materialNum > 0 ? hsf->materialNum : 0;
    u32 matTracks = 0, size;
    u16 *seen, *matSeen;
    s32 i;

    planP->okF = FALSE;
    planP->hsf = hsf;
    planP->object = hsf->object;
    planP->material = hsf->material;
    planP->track = hsfMotP->track;
    planP->objectNum = objNum;
    planP->numTracks = hsfMotP->numTracks;
    planP->motId = motId;
    planP->motGen = e2MotGen[motId];
    planP->forceGen = e2ForceGen-1;
    planP->dynNum = planP->matNum = 0;
    planP->memoAttr = 0;
    planP->plainF = TRUE;
    planP->hookObj = hookObj;
    planP->resetF = resetF;
    if(flagsF < 0) {
        flagsF = PortCfgInt("MP5_MOTFLAGS", 1);
    }
    e2MotStat[1]++;
    for(i=0; i<hsfMotP->numTracks; i++) {
        matTracks += trackP[i].type == HSF_TRACK_MATERIAL;
    }
    /* the scratch bytes at the end are used only here */
    size = objNum*sizeof(E2MOTTRS) + hsfMotP->numTracks*sizeof(HSFTRACK *) + matTracks*sizeof(E2MOTMAT) + hsfMotP->numTracks*sizeof(float) + (objNum+matNum)*sizeof(u16);
    if(size > planP->memSize) {
        void *mem;
        if(e2MotMem - planP->memSize + size > E2MOT_MEM_MAX || !(mem = realloc(planP->mem, size))) {
            e2MotStat[2]++;
            return;
        }
        e2MotMem += size - planP->memSize;
        planP->mem = mem;
        planP->memSize = size;
    }
    memset(planP->mem, 0, size);
    planP->trs = planP->mem;
    planP->dyn = (HSFTRACK **)&planP->trs[objNum];
    planP->mat = (E2MOTMAT *)&planP->dyn[hsfMotP->numTracks];
    planP->memo = (float *)&planP->mat[matTracks];
    seen = (u16 *)&planP->memo[hsfMotP->numTracks];
    matSeen = &seen[objNum];
    for(i=0; i<hsfMotP->numTracks; i++, trackP++) {
        float value;
        const BOOL constF = E2MotConst(trackP, &value);
        if(trackP->type == HSF_TRACK_TRANSFORM) {
            HSFOBJECT *objP;
            s32 field;
            if(!(trackP->target < objNum && trackP->target != -1)) {
                continue; /* never does anything */
            }
            objP = &hsf->object[trackP->target];
            field = E2MotField(trackP->channel);
            if(objP->type == HSF_OBJ_CAMERA || objP->type == HSF_OBJ_LIGHT) {
                planP->plainF = FALSE;
            }
            if(objP->type != HSF_OBJ_CAMERA && objP->type != HSF_OBJ_LIGHT && field >= 0) {
                if(seen[trackP->target] & (1 << field)) {
                    e2MotStat[2]++;
                    return;
                }
                seen[trackP->target] |= 1 << field;
                if(constF) {
                    E2MOTTRS *trsP = &planP->trs[trackP->target];
                    trsP->v[field] = value;
                    trsP->mask |= 1u << field;
                    continue;
                }
            } else if(flagsF && objP->type != HSF_OBJ_CAMERA && objP->type != HSF_OBJ_LIGHT) {
                const BOOL lockF = trackP->channel == HSF_CHANNEL_LOCK;
                if(lockF || trackP->channel == HSF_CHANNEL_DISPOFF) {
                    const u16 bit = lockF ? 1 << 9 : 1 << 10;
                    if(seen[trackP->target] & bit) {
                        e2MotStat[2]++;
                        return;
                    }
                    seen[trackP->target] |= bit;
                    if(constF && !(lockF && (objP == hookObj || (resetF && value == 1.0f && MLoopCheck(objP))))) {
                        planP->trs[trackP->target].mask |= lockF ? (value == 1.0f ? E2MOT_LOCK : E2MOT_LOCK|E2MOT_LOCK_SET)
                            : (value == 1.0f ? E2MOT_DISP : E2MOT_DISP|E2MOT_DISP_SET);
                        continue;
                    }
                } else if(trackP->channel != HSF_CHANNEL_MORPH) {
                    continue; /* a channel the game has no use for (25, 27, 37..39): two to five of them on every joint */
                }
            }
        } else if(trackP->type == HSF_TRACK_MATERIAL && trackP->attrIdx >= 0 && trackP->attrIdx < matNum) {
            E2MOTMAT *matP = &planP->mat[planP->matNum];
            const s32 field = E2MotMatField(&hsf->material[trackP->attrIdx], trackP->channel, matP, constF ? value : 0.0f);
            if(field < 0) {
                continue;
            }
            if(matSeen[trackP->attrIdx] & (1 << field)) {
                e2MotStat[2]++;
                return;
            }
            matSeen[trackP->attrIdx] |= 1 << field;
            if(constF) {
                planP->matNum++;
                continue;
            }
        } else if(flagsF && trackP->type == HSF_TRACK_ATTRIBUTE && !E2MotAttrUsed(trackP->channel)) {
            continue;
        }
        planP->dyn[planP->dynNum++] = trackP;
    }
    planP->okF = TRUE;
}

static E2MOTPLAN *E2MotPlanGet(HU3DMODELID modelId, HU3DMOTID motId, float time)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFMOTION *hsfMotP = Hu3DMotion[motId].hsf->motion;
    E2MOTPLAN *planP = &e2MotPlan[modelId];
    const HSFOBJECT *hookObj = E2MotHookObj(modelP);
    const u32 resetF = Hu3DMotion[motId].attr & HU3D_ATTR_MOT_RESET_LOCK;
    s32 i;

    if(e2MotMode < 0) {
        e2MotMode = PortCfgInt("MP5_MOTPLAN", 1);
    }
    if(!e2MotMode) {
        return NULL;
    }
    if(planP->hsf != hsf || planP->motId != motId || planP->motGen != e2MotGen[motId] || planP->track != hsfMotP->track
        || planP->numTracks != hsfMotP->numTracks || planP->object != hsf->object || planP->objectNum != hsf->objectNum || planP->material != hsf->material
        || planP->hookObj != hookObj || planP->resetF != resetF) {
        E2MotPlanMake(planP, hsf, hsfMotP, motId, hookObj, resetF);
    }
    if(!planP->okF) {
        return NULL;
    }
    if(planP->forceGen != e2ForceGen) {
        planP->forceGen = e2ForceGen;
        planP->forcedF = FALSE;
        for(i=0; i<hsf->objectNum; i++) {
            const HSFCONSTDATA *constData = hsf->object[i].constData;
            if(constData && (constData->attr & HU3D_CONST_FORCE_ANY)) {
                planP->forcedF = TRUE;
                break;
            }
        }
    }
    if(planP->forcedF) {
        return NULL;
    }
    if(modelP->timingHook) {
        for(i=0; i<planP->dynNum; i++) {
            HSFTRACK *trackP = planP->dyn[i];
            if(trackP->type == HSF_TRACK_TRANSFORM && trackP->channel == HSF_CHANNEL_LOCK && &hsf->object[trackP->target] == modelP->timingHookObj
                && GetCurve(trackP, time) == 1.0f) {
                return NULL;
            }
        }
    }
    return planP;
}

static void E2MotPlanApply(const E2MOTPLAN *planP, HU3DMODEL *modelP)
{
    HSFOBJECT *objP = modelP->hsf->object;
    const E2MOTTRS *trsP = planP->trs;
    const E2MOTMAT *matP = planP->mat;
    s32 i;
    for(i=0; i<planP->objectNum; i++, objP++, trsP++) {
        float *curr = &objP->mesh.curr.pos.x;
        u32 mask = trsP->mask;
        __builtin_prefetch((const u8 *)&objP[3].mesh.base);
        __builtin_prefetch((const u8 *)&objP[3].mesh.curr, 1);
        __builtin_prefetch(trsP + 4);
        if(i + 2 < planP->objectNum) {
            __builtin_prefetch(objP[2].constData, 1);
        }
        if(mask >> 16) {
            HSFCONSTDATA *constData = objP->constData;
            if(constData) {
                if(mask & E2MOT_LOCK) {
                    constData->attr = (constData->attr & ~HU3D_CONST_LOCK) | ((mask & E2MOT_LOCK_SET) ? HU3D_CONST_LOCK : 0);
                }
                if(mask & E2MOT_DISP) {
                    constData->attr = (constData->attr & ~HU3D_CONST_DISPOFF) | ((mask & E2MOT_DISP_SET) ? HU3D_CONST_DISPOFF : 0);
                }
            }
            mask &= 0xFFFF;
        }
        if(mask == 0x1FF) {
            memcpy(curr, trsP->v, sizeof(trsP->v));
            continue;
        }
        objP->mesh.curr = objP->mesh.base;
        while(mask) {
            const s32 k = __builtin_ctz(mask);
            curr[k] = trsP->v[k];
            mask &= mask-1;
        }
    }
    if(!(modelP->attr & HU3D_ATTR_CURVE_MOTOFF)) {
        for(i=0; i<planP->matNum; i++, matP++) {
            if(matP->kind == 0) {
                *(u8 *)matP->p = matP->v;
            } else if(matP->kind == 1 || !(modelP->attr & HU3D_ATTR_TPLVL_SET)) {
                *(float *)matP->p = matP->f;
            }
        }
    }
}

/* MP5_MOTPLAN=2: what the plan left in the model against what the original way leaves */
static u8 *e2MotSnap;
static u32 e2MotSnapSize;
static u32 E2MotSnapSize(const HSFDATA *hsf)
{
    return hsf->objectNum*(sizeof(HSFTRANSFORM)+4) + hsf->materialNum*sizeof(HSFMATERIAL) + hsf->clusterNum*sizeof(float)*33;
}
static void E2MotSnapTake(const HSFDATA *hsf)
{
    const u32 size = E2MotSnapSize(hsf);
    u8 *p;
    s32 i;
    if(size > e2MotSnapSize) {
        e2MotSnap = realloc(e2MotSnap, size);
        e2MotSnapSize = size;
    }
    for(p=e2MotSnap, i=0; i<hsf->objectNum; i++, p+=sizeof(HSFTRANSFORM)+4) {
        const HSFCONSTDATA *constData = hsf->object[i].constData;
        const u32 attr = constData ? constData->attr : 0;
        memcpy(p, &hsf->object[i].mesh.curr, sizeof(HSFTRANSFORM));
        memcpy(p+sizeof(HSFTRANSFORM), &attr, 4);
    }
    memcpy(p, hsf->material, hsf->materialNum*sizeof(HSFMATERIAL));
    p += hsf->materialNum*sizeof(HSFMATERIAL);
    for(i=0; i<hsf->clusterNum; i++, p+=sizeof(float)*33) {
        memcpy(p, &hsf->cluster[i].index, sizeof(float)*33);
    }
}
static void E2MotSnapCheck(HU3DMODELID modelId, HU3DMOTID motId, const HSFDATA *hsf)
{
    static u8 *was;
    static u32 wasSize;
    const u32 size = E2MotSnapSize(hsf);
    if(size > wasSize) {
        was = realloc(was, size);
        wasSize = size;
    }
    memcpy(was, e2MotSnap, size);
    E2MotSnapTake(hsf);
    if(memcmp(was, e2MotSnap, size) != 0 && e2MotStat[5]++ < 20) {
        fprintf(stderr, "[motplan] WRONG: model %d motion %d\n", modelId, motId);
    }
}
static void E2MotReport(void)
{
    static u32 last;
    if(e2MotMode >= 2 && GlobalCounter - last >= 300) {
        fprintf(stderr, "[motplan] %u steps: runs %u, tracks %u of %u; plans made %u, given up %u, memory %u KB; wrong %u\n", GlobalCounter - last,
            e2MotStat[0], e2MotStat[3], e2MotStat[4], e2MotStat[1], e2MotStat[2], e2MotMem >> 10, e2MotStat[5]);
        e2MotStat[0] = e2MotStat[1] = e2MotStat[2] = e2MotStat[3] = e2MotStat[4] = 0;
        last = GlobalCounter;
    }
}
#endif

#ifdef TARGET_PC
static void E2MotionRun(HU3DMODELID modelId, HU3DMOTID motId, float time, BOOL copyXFormF, E2MOTPLAN *planP);

/* MP5_SHAPEONCE (default 1; 0: as before).  A model whose shape motion is the motion it already runs (m513's flowers and leaves) went through
 * all its tracks twice per step, and the second pass wrote every value of the first one again, for the shape's time.  Only the second one is
 * run, from the base pose; and the cluster motion between them (Hu3DModelCreate sets the same one) only if it writes anything else.  Not where
 * the first pass can be seen: a blended or overlaid motion, a timing hook, a motion that sets its own start, a camera or a light.
 * TRUE: motion, cluster motion and shape motion are done. */
BOOL Hu3DMotionShapeOnce(HU3DMODELID modelId)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    E2MOTPLAN *planP;
    static s32 on = -1;
    if(modelP->motIdShape == HU3D_MOTID_NONE || modelP->motIdShape != modelP->motId) {
        return FALSE;
    }
    if(on < 0) {
        on = PortCfgInt("MP5_SHAPEONCE", 1);
    }
    if(!on || modelP->motIdShift != HU3D_MOTID_NONE || modelP->motIdOvl != HU3D_MOTID_NONE || modelP->timingHook
        || (modelP->attr & HU3D_ATTR_CAMERA_MOTON) || (Hu3DMotion[modelP->motId].attr & HU3D_ATTR_MOT_RESET_LOCK)) {
        return FALSE;
    }
    planP = E2MotPlanGet(modelId, modelP->motId, modelP->motShapeWork.time);
    if(!planP || !planP->plainF) {
        return FALSE;
    }
    if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
        s32 i;
        for(i=0; i<HU3D_CLUSTER_MAX; i++) {
            const HU3DMOTID clusterId = modelP->motIdCluster[i];
            if(clusterId != HU3D_MOTID_NONE && (clusterId != modelP->motId || Hu3DMotion[clusterId].hsf->cluster != modelP->hsf->cluster
                || (modelP->attr & HU3D_ATTR_CURVE_MOTOFF))) {
                ClusterMotionExec(modelP);
                break;
            }
        }
    }
    E2MotionRun(modelId, modelP->motId, modelP->motShapeWork.time, FALSE, planP);
    if(e2MotMode >= 2) {
        e2MotStat[0]++;
        e2MotStat[3] += planP->dynNum;
        e2MotStat[4] += planP->numTracks*2;
        E2MotSnapTake(modelP->hsf);
        E2MotionRun(modelId, modelP->motId, modelP->motWork.time, FALSE, NULL);
        if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
            ClusterMotionExec(modelP);
        }
        E2MotionRun(modelId, modelP->motId, modelP->motShapeWork.time, TRUE, NULL);
        E2MotSnapCheck(modelId, modelP->motId, modelP->hsf);
        E2MotReport();
    }
    return TRUE;
}

void Hu3DMotionExec(HU3DMODELID modelId, HU3DMOTID motId, float time, BOOL copyXFormF)
{
    E2MOTPLAN *planP = copyXFormF ? NULL : E2MotPlanGet(modelId, motId, time);
    E2MotionRun(modelId, motId, time, copyXFormF, planP);
    if(planP && e2MotMode >= 2) {
        e2MotStat[0]++;
        e2MotStat[3] += planP->dynNum;
        e2MotStat[4] += planP->numTracks;
        E2MotSnapTake(Hu3DData[modelId].hsf);
        E2MotionRun(modelId, motId, time, FALSE, NULL);
        E2MotSnapCheck(modelId, motId, Hu3DData[modelId].hsf);
        E2MotReport();
    }
}

static void E2MotionRun(HU3DMODELID modelId, HU3DMOTID motId, float time, BOOL copyXFormF, E2MOTPLAN *planP)
#else
void Hu3DMotionExec(HU3DMODELID modelId, HU3DMOTID motId, float time, BOOL copyXFormF)
#endif
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP = &Hu3DMotion[motId];
    HSFDATA *hsf = modelP->hsf;
    HSFDATA *motHsf = motP->hsf;
    HSFMOTION *hsfMotP = motHsf->motion;
    HSFTRACK *trackP = hsfMotP->track;
    HSFOBJECT *objPtr = hsf->object;
    HSFOBJECT *objP;
    HSFCONSTDATA *constData;
    HSFTRACK *trackPEnd;
#ifdef TARGET_PC
    HSFTRACK *const *nextP = NULL;
    s32 left = hsfMotP->numTracks;
    float memoNone;
    float *memoP = &memoNone;   /* where this track's value is kept */
    s32 memoStep = 0;
    BOOL memoF = FALSE;         /* it is there already */
    if(planP) {
        static s32 memoOn = -1;
        E2MotPlanApply(planP, modelP);
        nextP = planP->dyn;
        left = planP->dynNum;
        if(memoOn < 0) {
            memoOn = PortCfgInt("MP5_MOTMEMO", 1);
        }
        if(memoOn) {
            const u32 attr = (modelP->attr & HU3D_ATTR_CURVE_MOTOFF)+1;
            memoF = planP->memoAttr == attr && planP->memoTime == time;
            planP->memoAttr = attr;
            planP->memoTime = time;
            memoP = planP->memo-1;
            memoStep = 1;
        }
    } else
#endif
    if(copyXFormF == FALSE) {
        s16 attr;
        s16 i;
        for(i=0; i<hsf->objectNum; objPtr++, i++) {
#ifdef TARGET_PC
            if(i + 2 < hsf->objectNum) { /* two objects ahead: head, base and curr; one ahead: what its head points to */
                __builtin_prefetch((const u8 *)&objPtr[2]);
                __builtin_prefetch((const u8 *)&objPtr[2] + 32);
                __builtin_prefetch((const u8 *)&objPtr[2] + 64, 1);
                __builtin_prefetch(objPtr[1].constData);
            }
#endif
            objP = objPtr;
            if(objP->constData) {
                constData = objP->constData;
                if(constData->attr & HU3D_CONST_FORCE_ANY) {
                    s16 forceAttr = constData->attr;
                    if(!(forceAttr & HU3D_CONST_FORCE_POSX)) {
                        objP->mesh.curr.pos.x = objP->mesh.base.pos.x;
                    }
                    if(!(forceAttr & HU3D_CONST_FORCE_POSY)) {
                        objP->mesh.curr.pos.y = objP->mesh.base.pos.y;
                    }
                    if(!(forceAttr & HU3D_CONST_FORCE_POSZ)) {
                        objP->mesh.curr.pos.z = objP->mesh.base.pos.z;
                    }
                    if(!(forceAttr & HU3D_CONST_FORCE_ROTX)) {
                        objP->mesh.curr.rot.x = objP->mesh.base.rot.x;
                    }
                    if(!(forceAttr & HU3D_CONST_FORCE_ROTY)) {
                        objP->mesh.curr.rot.y = objP->mesh.base.rot.y;
                    }
                    if(!(forceAttr & HU3D_CONST_FORCE_ROTZ)) {
                        objP->mesh.curr.rot.z = objP->mesh.base.rot.z;
                    }
                } else {
                    objP->mesh.curr = objP->mesh.base;
                }
            } else {
                objP->mesh.curr = objP->mesh.base;
            }
        }
    }
#ifdef TARGET_PC
    (void)trackPEnd;
#define E2_MEMO(call) (memoF ? *memoP : (*memoP = (call)))
    for(; left > 0; left--, trackP++) {
        /* each track has keys of its own: fetch the ones that are about to be read */
        const HSFTRACK *next = trackP + 4;
        memoP += memoStep;
        if(nextP) {
            trackP = *nextP++;
            next = left > 4 ? nextP[3] : trackP;
        } else {
            __builtin_prefetch((const u8 *)next + 64);
        }
        if(left > 4 && !memoF) {
            if(next->curveType == HSF_CURVE_BEZIER || next->curveType == HSF_CURVE_LINEAR) {
                __builtin_prefetch((const u8 *)next->data + ((next->start ? next->start - 1u : 0u) << (next->curveType == HSF_CURVE_BEZIER ? 4 : 3)));
            }
        }
#else
#define E2_MEMO(call) (call)
    for(trackPEnd = &trackP[hsfMotP->numTracks]; trackP < trackPEnd; trackP++) {
#endif
        switch(trackP->type) {
            HSFCLUSTER *clusterP;
            
            case HSF_TRACK_TRANSFORM:
                if(trackP->target < hsf->objectNum && trackP->target != -1) {
                    objP = &hsf->object[trackP->target];
                    if(trackP->channel == HSF_CHANNEL_MORPH) {
                        objP->mesh.mesh.baseMorph = E2_MEMO(GetCurve(trackP, time));
                    } else if(objP->type == HSF_OBJ_CAMERA) {
                        if(modelP->attr & HU3D_ATTR_CAMERA_MOTON) {
                            SetObjCameraMotion(modelId, trackP, GetCurve(trackP, time));
                        }
                    } else if(objP->type == HSF_OBJ_LIGHT) {
                        SetObjLightMotion(modelId, trackP, GetCurve(trackP, time));
                    } else if(trackP->channel == HSF_CHANNEL_LOCK) {
#ifdef TARGET_PC
                        float val = GetCurve(trackP, time);
                        if((motP->attr & HU3D_ATTR_MOT_RESET_LOCK) && 0.0 == modelP->motWork.start && val == 1.0f && MLoopCheck(objP)) { 
                            modelP->motWork.start = time;
                        }
                        if(!modelP->timingHook || objP != modelP->timingHookObj || val != 1.0f || !TimingHookCheck(modelId, motId, objP)) {
                            if(objP->constData) {
                                constData = objP->constData;
                                if(val == 1.0f) {
                                    constData->attr &= ~HU3D_CONST_LOCK;
                                } else {
                                    constData->attr |= HU3D_CONST_LOCK;
                                }
                            }
                        }
#else
                        if((motP->attr & HU3D_ATTR_MOT_RESET_LOCK) && 0.0 == modelP->motWork.start && GetCurve(trackP, time) == 1.0f && MLoopCheck(objP)) { 
                            modelP->motWork.start = time;
                        }
                        if(!modelP->timingHook || objP != modelP->timingHookObj || GetCurve(trackP, time) != 1.0f || !TimingHookCheck(modelId, motId, objP)) {
                            if(objP->constData) {
                                constData = objP->constData;
                                if(GetCurve(trackP, time) == 1.0f) {
                                    constData->attr &= ~HU3D_CONST_LOCK;
                                } else {
                                    constData->attr |= HU3D_CONST_LOCK;
                                }
                            }
                        }
#endif
                    } else if(trackP->channel == HSF_CHANNEL_DISPOFF) {
                        if(objP->constData) {
                            constData = objP->constData;
                            if(GetCurve(trackP, time) == 1.0f) {
                                constData->attr &= ~HU3D_CONST_DISPOFF;
                            } else {
                                constData->attr |= HU3D_CONST_DISPOFF;
                            }
                        }
                    } else {
                        float *trxP = E2_TRX_PTR(objP, trackP->channel);
                        if(trxP != OBJ_TRX_NONE) {
                            *trxP = E2_MEMO(GetCurve(trackP, time));
                        }
                    }
                }
                break;
            
            case HSF_TRACK_MORPH:
            {
                HSFTRACK *track = trackP;
                if(track->target < hsf->objectNum) {
                    objP = &hsf->object[track->target];
                    objP->mesh.mesh.morphWeight[track->morphWeight] = E2_MEMO(GetCurve(track, time));

                }
            }
                break;
            
            case HSF_TRACK_MATERIAL:
                if(!(modelP->attr & HU3D_ATTR_CURVE_MOTOFF) && trackP->attrIdx < hsf->materialNum) {
                    SetObjMatMotion(modelId, trackP, E2_MEMO(GetCurve(trackP, time)));
                }
                break;
            
            case HSF_TRACK_CLUSTER:
                if (!(modelP->attr & HU3D_ATTR_CURVE_MOTOFF)) {
                    clusterP = &hsf->cluster[trackP->cluster];
                    clusterP->index = E2_MEMO(GetClusterCurve(trackP, time));
                }
                break;
            
            case HSF_TRACK_CLUSTER_WEIGHT:
                if (!(modelP->attr & HU3D_ATTR_CURVE_MOTOFF)) {
                    HSFTRACK *track = trackP;
                    clusterP = &hsf->cluster[track->cluster];
                    clusterP->weight[track->clusterWeight] = E2_MEMO(GetClusterWeightCurve(track, time));
                }
                break;
            
            case HSF_TRACK_ATTRIBUTE:
            {
                HSFTRACK *track = trackP;
                if(track->cluster != -1 || !(modelP->attr & HU3D_ATTR_CURVE_MOTOFF)) {
                    if(track->attrIdx != -1 && track->attrIdx < hsf->attributeNum) {
                        SetObjAttrMotion(modelId, track, GetCurve(track, time));
                    }
                }
            }
                break;
        }
    }
}

static BOOL MLoopCheck(HSFOBJECT *objPtr)
{
    char *name;
    for(name = objPtr->name; *name; name++) {
        if(name[0] == 'M' && name[1] == 'L' && name[2] == 'O' && name[3] == 'O' && name[4] == 'P') {
            return TRUE;
        }
    }
    return FALSE;
}

static BOOL TimingHookCheck(HU3DMODELID modelId, HU3DMOTID motId, HSFOBJECT *objP)
{
    char *name;
    for(name = objP->name; *name; name++) {
        if(name[0] == 'N' && name[1] == 'O' && name[2] == 'W') {
            HU3DMODEL *modelP = &Hu3DData[modelId];
            HU3DTIMINGHOOK timingHook;
            BOOL lagF;
            if(GlobalCounter-modelP->endCounter == 1) {
                lagF = FALSE;
            } else {
                lagF = TRUE;
            }
            timingHook = modelP->timingHook;
#ifdef TARGET_PC
            Hu3DSettle(HU3D_SETTLE_TIMINGHOOK);
            Hu3DSkinJoin(); /* game code may read any vertex buffer (and sees the same on every console) */
#endif
            timingHook(modelId, motId, lagF);
            modelP->endCounter = GlobalCounter;
            return TRUE;
        }
    }
    return FALSE;
}

#ifdef TARGET_PC
/* MP5_CAMMOT (default 1; 0: every track is looked at): which tracks of a motion move the camera.  Hu3DExec asks once for every layer, and the motion of a
 * whole stage has thousands of tracks, only a few of them the camera's (m514's opening: a sixth of the game thread's work). */
#define E2MOTCAM_MAX 32
typedef struct {
    const HSFTRACK *track;   /* NULL: free */
    s32 numTracks;
    HU3DMOTID motId;
    u32 gen;                 /* e2MotGen: moves when a motion is loaded or its tracks are pointed elsewhere */
    s32 num;                 /* -1: too many, all are looked at */
    s32 no[E2MOTCAM_MAX];
} E2MOTCAM;

static const E2MOTCAM *E2MotCamGet(HU3DMOTID motId, const HSFMOTION *hsfMotP)
{
    static E2MOTCAM cam[4];
    static s32 on = -1, turn;
    const HSFTRACK *trackP = hsfMotP->track;
    E2MOTCAM *camP;
    s32 i;
    if(on < 0) {
        on = PortCfgInt("MP5_CAMMOT", 1);
    }
    if(!on) {
        return NULL;
    }
    for(i=0; i<4; i++) {
        camP = &cam[i];
        if(camP->track == trackP && camP->motId == motId && camP->gen == e2MotGen[motId] && camP->numTracks == hsfMotP->numTracks) {
            return camP->num >= 0 ? camP : NULL;
        }
    }
    camP = &cam[turn++ & 3];
    camP->track = trackP;
    camP->motId = motId;
    camP->gen = e2MotGen[motId];
    camP->numTracks = hsfMotP->numTracks;
    camP->num = 0;
    for(i=0; i<hsfMotP->numTracks; i++) {
        if(trackP[i].type == HSF_TRACK_TRANSFORM && trackP[i].index == HSF_OBJ_CAMERA) {
            if(camP->num == E2MOTCAM_MAX) {
                camP->num = -1;
                return NULL;
            }
            camP->no[camP->num++] = i;
        }
    }
    return camP;
}
#endif

void Hu3DCameraMotionExec(HU3DMODELID modelId)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP = &Hu3DMotion[modelP->motId];
    HSFDATA *hsf = motP->hsf;
    HSFMOTION *hsfMotP = hsf->motion;
    HSFTRACK *trackP = hsfMotP->track;
    if(modelP->attr & HU3D_ATTR_CAMERA_MOTON) {
        HSFTRACK *trackPEnd;
#ifdef TARGET_PC
        const E2MOTCAM *camP = E2MotCamGet(modelP->motId, hsfMotP);
        if(camP) {
            s32 i;
            for(i=0; i<camP->num; i++) {
                SetObjCameraMotion(modelId, &trackP[camP->no[i]], GetCurve(&trackP[camP->no[i]], modelP->motWork.time));
            }
            return;
        }
#endif
        for(trackPEnd = &trackP[hsfMotP->numTracks]; trackP < trackPEnd; trackP++) {
            if(trackP->type == HSF_TRACK_TRANSFORM && trackP->index == HSF_OBJ_CAMERA) {
                SetObjCameraMotion(modelId, trackP, GetCurve(trackP, modelP->motWork.time));
            }
        }
    }
}

void Hu3DSubMotionExec(HU3DMODELID modelId)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP = &Hu3DMotion[modelP->motIdShift];
    HSFDATA *hsf = modelP->hsf;
    HSFDATA *motHsf = motP->hsf;
    HSFMOTION *hsfMotP = motHsf->motion;
    HSFTRACK *trackP = hsfMotP->track;
    HSFOBJECT *objPtr = hsf->object;
    HSFOBJECT *obj;
    s16 i;
    float weight;
    float invWeight;
    if(modelP->motId == HU3D_MOTID_NONE) {
        for(i=0; i<hsf->objectNum; objPtr++, i++) {
            obj = objPtr;
            obj->mesh.curr = obj->mesh.base;
        }
    }
    if(modelP->motOvlWork.end) {
        weight = modelP->motOvlWork.start/modelP->motOvlWork.end;
    } else {
        weight = 1.0f;
    }
    invWeight = 1.0f-weight;
    for(i=0; i<hsfMotP->numTracks; i++, trackP++) {
        switch(trackP->type) {
            case HSF_TRACK_TRANSFORM:
                if (trackP->target < hsf->objectNum && trackP->target != -1) {
                    s16 channel;
                    float *trxP;
                    obj = &hsf->object[trackP->target];
                    channel = trackP->channel;
                    if(channel == HSF_CHANNEL_LOCK) {
                        if((motP->attr & HU3D_ATTR_MOT_RESET_LOCK) && 0.0 == modelP->motShiftWork.start && GetCurve(trackP, modelP->motShiftWork.time) == 1.0f && MLoopCheck(obj)) { 
                            modelP->motShiftWork.start = modelP->motShiftWork.time;
                        }
                        if(modelP->timingHook && obj == modelP->timingHookObj && GetCurve(trackP, modelP->motShiftWork.time) == 1.0f) {
                            TimingHookCheck(modelId, modelP->motIdShift, obj);
                        }
                    } else {
                        float *trxP = E2_TRX_PTR(obj, channel);
                        if(trxP != OBJ_TRX_NONE) {
                            if(channel == HSF_CHANNEL_ROTX || channel == HSF_CHANNEL_ROTY || channel == HSF_CHANNEL_ROTZ) {
                                float rot = GetCurve(trackP, modelP->motShiftWork.time);
                                if(rot < 0.0f) {
                                    rot += 360.0f;
                                }
                                if(*trxP < 0.0f) {
                                    *trxP += 360.0f;
                                }
                                if(rot < 180.0f) {
                                    if(*trxP > rot+180.0f) {
                                        *trxP -= 360.0f;
                                    }
                                } else {
                                    if(*trxP < rot-180.0f) {
                                        rot -= 360.0f;
                                    }
                                }
                                *trxP = (invWeight*(*trxP))+(weight*rot);
                            } else {
                                *trxP = (invWeight*(*trxP))+(weight*GetCurve(trackP, modelP->motShiftWork.time));
                            }
                        }
                    }

                }
                break;
        }
    }
}

#ifdef TARGET_PC
float *GetObjTRXPtr(HSFOBJECT *objPtr, u16 channel)
#else
__declspec(weak) float *GetObjTRXPtr(HSFOBJECT *objPtr, u16 channel)
#endif
{
    HSFCONSTDATA *constData = objPtr->constData;
    if(channel <= HSF_CHANNEL_POSZ) {
        if(channel == HSF_CHANNEL_POSX) {
            if(constData && (constData->attr & HU3D_CONST_FORCE_POSX)) {
                return OBJ_TRX_NONE;
            }
            return &objPtr->mesh.curr.pos.x;
        } else if(channel == HSF_CHANNEL_POSY) {
            if(constData && (constData->attr & HU3D_CONST_FORCE_POSY)) {
                return OBJ_TRX_NONE;
            }
            return &objPtr->mesh.curr.pos.y;
        } else if(channel == HSF_CHANNEL_POSZ) {
            if(constData && (constData->attr & HU3D_CONST_FORCE_POSZ)) {
                return OBJ_TRX_NONE;
            }
            return &objPtr->mesh.curr.pos.z;
        }
    } else if(channel <= HSF_CHANNEL_ROTZ) {
        if(channel == HSF_CHANNEL_ROTX) {
            if(constData && (constData->attr & HU3D_CONST_FORCE_ROTX)) {
                return OBJ_TRX_NONE;
            }
            return &objPtr->mesh.curr.rot.x;
        } else if(channel == HSF_CHANNEL_ROTY) {
            if(constData && (constData->attr & HU3D_CONST_FORCE_ROTY)) {
                return OBJ_TRX_NONE;
            }
            return &objPtr->mesh.curr.rot.y;
        } else if(channel == HSF_CHANNEL_ROTZ) {
            if(constData && (constData->attr & HU3D_CONST_FORCE_ROTZ)) {
                return OBJ_TRX_NONE;
            }
            return &objPtr->mesh.curr.rot.z;
        }
    } else if(channel >= HSF_CHANNEL_SCALEX && channel <= HSF_CHANNEL_SCALEZ) {
        //TODO: The naive way of &((float *)&objPtr->mesh.curr.scale)[channel-HSF_CHANNEL_SCALEX] doesn't match
        return (float *)(((char *)objPtr)+((channel-HSF_CHANNEL_SCALEX)*4)+(offsetof(HSFOBJECT, mesh.curr.scale)));
    }
    return OBJ_TRX_NONE;
}

void SetObjMatMotion(HU3DMODELID modelId, HSFTRACK *trackP, float value)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFMATERIAL *matP = &hsf->material[trackP->attrIdx];
    float weight = value;
    if(value > 1) {
        weight = 1;
    } else if(value < 0) {
        weight = 0;
    }
    switch(trackP->channel) {
        case HSF_CHANNEL_LITCOLOR_R:
            matP->litColor[0] = weight*255;
            break;
        
        case HSF_CHANNEL_LITCOLOR_G:
            matP->litColor[1] = weight*255;
            break;
        
        case HSF_CHANNEL_LITCOLOR_B:
            matP->litColor[2] = weight*255;
            break;
        
        case HSF_CHANNEL_COLOR_R:
            matP->color[0] = weight*255;
            break;
        
        case HSF_CHANNEL_COLOR_G:
            matP->color[1] = weight*255;
            break;
        
        case HSF_CHANNEL_COLOR_B:
            matP->color[2] = weight*255;
            break;
        
        case HSF_CHANNEL_SHADOWCOLOR_R:
            matP->shadowColor[0] = weight*255;
            break;
        
        case HSF_CHANNEL_SHADOWCOLOR_G:
            matP->shadowColor[1] = weight*255;
            break;
        
        case HSF_CHANNEL_SHADOWCOLOR_B:
            matP->shadowColor[2] = weight*255;
            break;
        
        case HSF_CHANNEL_INVALPHA:
            if(!(modelP->attr & HU3D_ATTR_TPLVL_SET)) {
                matP->invAlpha = weight;
            }
            break;
        
        case HSF_CHANNEL_REFALPHA:
            matP->refAlpha = weight;
            break;
    }
}

void SetObjAttrMotion(HU3DMODELID modelId, HSFTRACK *trackP, float value)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFATTRIBUTE *attrP = &hsf->attribute[trackP->attrIdx];
    float weight = value;
    HU3DATTRANIM *attrAnimP;
    if(value > 1) {
        weight = 1;
    } else if(value < 0) {
        weight = 0;
    }
    switch(trackP->channel) {
        case HSF_CHANNEL_POSX:
        case HSF_CHANNEL_POSY:
        case HSF_CHANNEL_POSZ:
        case HSF_CHANNEL_ROTX:
        case HSF_CHANNEL_ROTY:
        case HSF_CHANNEL_ROTZ:
        case HSF_CHANNEL_SCALEX:
        case HSF_CHANNEL_SCALEY:
        case HSF_CHANNEL_SCALEZ:
        case HSF_CHANNEL_BITMAP:
            if(!attrP->animWorkP) {
                attrAnimP = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HU3DATTRANIM), Hu3DData[modelId].mallocNo);
#ifdef TARGET_PC
                attrAnimP->animId = attrAnimP->texScrId = -1; /* compared by the kill functions whether it was set or not */
#endif
                attrP->animWorkP = attrAnimP;
                attrAnimP->attr = 0;
                attrAnimP->trans3D.x = attrAnimP->trans3D.y = attrAnimP->trans3D.z = 0;
                attrAnimP->rot.x = attrAnimP->rot.y = attrAnimP->rot.z = 0;
                attrAnimP->scale3D.x = attrAnimP->scale3D.y = attrAnimP->scale3D.z = 1;
            } else {
                attrAnimP = attrP->animWorkP;
            }
            if(trackP->channel != HSF_CHANNEL_BITMAP) {
                attrAnimP->attr |= 0x4;
            } else {
                attrAnimP->attr |= 0x8;
            }
            break;
    }
    switch(trackP->channel) {
        case HSF_CHANNEL_POSX:
            attrAnimP->trans3D.x = value;
            break;
        
        case HSF_CHANNEL_POSY:
            attrAnimP->trans3D.y = value;
            break;
        
        case HSF_CHANNEL_POSZ:
            attrAnimP->trans3D.z = value;
            break;
        
        case HSF_CHANNEL_ROTX:
            attrAnimP->rot.x = value;
            break;
        
        case HSF_CHANNEL_ROTY:
            attrAnimP->rot.y = value;
            break;
        
        case HSF_CHANNEL_ROTZ:
            attrAnimP->rot.z = value;
            break;
        
        case HSF_CHANNEL_SCALEX:
            attrAnimP->scale3D.x = value;
            break;
        
        case HSF_CHANNEL_SCALEY:
            attrAnimP->scale3D.y = value;
            break;
        
        case HSF_CHANNEL_SCALEZ:
            attrAnimP->scale3D.z = value;
            break;
            
        case HSF_CHANNEL_64:
            attrP->unk20 = weight;
            break;
        
        case HSF_CHANNEL_KCOLOR:
            attrP->kColor = weight;
            break;
        
        case HSF_CHANNEL_NBT_TPLVL:
            attrP->nbtTpLvl = value;
            break;
        
        case HSF_CHANNEL_BITMAP:
            attrAnimP->bitMapPtr = bitMapPtr;
            break;
    }
}

void SetObjCameraMotion(HU3DMODELID modelId, HSFTRACK *trackP, float value)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    s16 cameraBit = modelP->camInfoBit;
    s16 i;
    s16 bit;
    float newValue;
    float weight;
    if(cameraBit == HU3D_CAM_NONE) {
        return;
    }
    weight = value;
    if(value > 1) {
        weight = 1;
    } else if(value < 0) {
        weight = 0;
    }
    switch(trackP->channel) {
        case HSF_CHANNEL_POSX:
            newValue = modelP->scale.x*(value+modelP->pos.x);
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].pos.x = newValue;
                }
            }
            break;
        
        case HSF_CHANNEL_POSY:
            newValue = modelP->scale.y*(value+modelP->pos.y);
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].pos.y = newValue;
                }
            }
            break;
        
        case HSF_CHANNEL_POSZ:
            newValue = modelP->scale.z*(value+modelP->pos.z);
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].pos.z = newValue;
                }
            }
            break;
         
         case HSF_CHANNEL_TARGETX:
            newValue = modelP->scale.x*(value+modelP->pos.x);
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].target.x = newValue;
                }
            }
            break;
        
        case HSF_CHANNEL_TARGETY:
            newValue = modelP->scale.y*(value+modelP->pos.y);
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].target.y = newValue;
                }
            }
            break;
        
        case HSF_CHANNEL_TARGETZ:
            newValue = modelP->scale.z*(value+modelP->pos.z);
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].target.z = newValue;
                }
            }
            break;
        
        case HSF_CHANNEL_UPROT:
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    HuVecF upOfs;
                    HuVecF dir;
                    VECSubtract(&Hu3DCamera[i].pos, &Hu3DCamera[i].target, &dir);
                    HuNormVecF(&dir, &dir);
                    upOfs.x = ((dir.x * dir.y * (1-HuCos(value))) - (dir.z * HuSin(value)));
                    upOfs.y = ((dir.y * dir.y) + (1-HuSquare(dir.y)) * HuCos(value));
                    upOfs.z = (((dir.y * dir.z) * (1-HuCos(value))) + (dir.x * HuSin(value)));
                    HuNormVecF(&upOfs, &Hu3DCamera[i].up);
                    Hu3DCamera[i].upRot = value;
                }
            }
            break;
            
        case HSF_CHANNEL_FOV:
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].fov = value;
                }
            }
            break;
        
        case HSF_CHANNEL_NEAR:
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].near = value;
                }
            }
            break;
        
        case HSF_CHANNEL_FAR:
            for(i=0, bit=1; i<HU3D_CAM_MAX; i++, bit <<= 1) {
                if(bit & cameraBit) {
                    Hu3DCamera[i].far = value;
                }
            }
            break;
    }
}

#ifdef TARGET_PC
extern void Hu3DLightCacheInvalidate(void);
#endif

void SetObjLightMotion(HU3DMODELID modelId, HSFTRACK *trackP, float value)
{
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HSFDATA *hsf = modelP->hsf;
    HSFOBJECT *objPtr = hsf->object;
    HU3DLIGHT *lightP;
    float weight;
    s16 i;
    s16 lightId;
    for(i=lightId=0; i<hsf->objectNum; i++, objPtr++) {
        HSFOBJECT *obj = objPtr;
        if(obj->type == HSF_OBJ_LIGHT) {
            if(i == trackP->target) {
                break;
            }
            lightId++;
        }
    }
    if(i == hsf->objectNum) {
        return;
    }
    (void)lightId;
    lightP = &Hu3DGlobalLight[modelP->lightId[lightId]];
    weight = value;
    if(value > 1) {
        weight = 1;
    } else if(value < 0) {
        weight = 0;
    }
    switch(trackP->channel) {
        case HSF_CHANNEL_LIGHTCOLOR_R:
            lightP->color.r = 255.0f*weight;
#ifdef TARGET_PC
            Hu3DLightCacheInvalidate();
#endif
            break;
        
        case HSF_CHANNEL_LIGHTCOLOR_G:
            lightP->color.g = 255.0f*weight;
#ifdef TARGET_PC
            Hu3DLightCacheInvalidate();
#endif
            break;
        
        case HSF_CHANNEL_LIGHTCOLOR_B:
            lightP->color.b = 255.0f*weight;
#ifdef TARGET_PC
            Hu3DLightCacheInvalidate();
#endif
            break;
        
        case HSF_CHANNEL_POSX:
            lightP->pos.x = value;
#ifdef TARGET_PC
            Hu3DLightCacheInvalidate();
#endif
            break;
        
        case HSF_CHANNEL_POSY:
            lightP->pos.y = value;
#ifdef TARGET_PC
            Hu3DLightCacheInvalidate();
#endif
            break;
        
        case HSF_CHANNEL_POSZ:
            lightP->pos.z = value;
#ifdef TARGET_PC
            Hu3DLightCacheInvalidate();
#endif
            break;
        
        case HSF_CHANNEL_TARGETX:
            lightP->offset.x = value;
            Hu3DGLightPosAimSetV(modelP->lightId[lightId], &lightP->pos, &lightP->offset);
            break;
        
        case HSF_CHANNEL_TARGETY:
            lightP->offset.y = value;
            Hu3DGLightPosAimSetV(modelP->lightId[lightId], &lightP->pos, &lightP->offset);
            break;
        
        case HSF_CHANNEL_TARGETZ:
            lightP->offset.z = value;
            Hu3DGLightPosAimSetV(modelP->lightId[lightId], &lightP->pos, &lightP->offset);
            break;
    }
}

#ifdef TARGET_PC
static s32 FindStepOrLinearKey(HSFTRACK *trackP, float (*key)[2], s32 keyNum, float time)
{
    s32 i;
    s32 cache;
    if(keyNum <= 1 || time == 0.0f || time < key[0][0]) {
        trackP->start = 0;
        return 0;
    }
    i = trackP->start;
    if(i < 1 || i >= keyNum) {
        i = 1;
    }
    if(time < key[i-1][0]) {
        if(time < key[1][0]) {
            i = 1;
        } else {
            while(i > 1 && time < key[i-1][0]) {
                i--;
            }
        }
    }
    for(; i<keyNum; i++) {
        if(time < key[i][0]) {
            break;
        }
    }
    cache = (i >= keyNum) ? (keyNum - 1) : i;
    trackP->start = (u8)((cache > 255) ? 255 : cache);
    return i;
}

static float GetConstantCached(HSFTRACK *trackP, float time)
{
    s32 keyNum = trackP->numKeyframes;
    HSFCONSTANTKEY *key = trackP->data;
    s32 i;
    if(keyNum <= 0) {
        return 0.0f;
    }
    i = FindStepOrLinearKey(trackP, key, keyNum, time);
    if(i == 0) {
        return key[0][1];
    }
    return key[i-1][1];
}

static float GetLinearCached(HSFTRACK *trackP, float time)
{
    s32 keyNum = trackP->numKeyframes;
    HSFLINEARKEY *key = trackP->data;
    s32 i;
    float diff;
    if(keyNum <= 0) {
        return 0.0f;
    }
    i = FindStepOrLinearKey(trackP, key, keyNum, time);
    if(i == 0) {
        return key[0][1];
    }
    if(i >= keyNum) {
        return key[keyNum-1][1];
    }
    diff = key[i][0] - key[i-1][0];
    return key[i-1][1] + (time - key[i-1][0]) * ((key[i][1] - key[i-1][1]) / diff);
}
#endif

float GetCurve(HSFTRACK *trackP, float time)
{
    switch (trackP->curveType) {
        case HSF_CURVE_LINEAR:
#ifdef TARGET_PC
            return GetLinearCached(trackP, time);
#else
            return GetLinear(trackP->numKeyframes, trackP->data, time);
#endif
        
        case HSF_CURVE_BEZIER:
            return GetBezier(trackP->numKeyframes, trackP, time);
        
        case HSF_CURVE_BITMAP:
            bitMapPtr = GetBitMap(trackP->numKeyframes, trackP->data, time);
            break;
        case HSF_CURVE_CONST:
        {
            float *data = (float *)&trackP->data;
            return *data;
        }
        
        case HSF_CURVE_STEP:
#ifdef TARGET_PC
            return GetConstantCached(trackP, time);
#else
            return GetConstant(trackP->numKeyframes, trackP->data, time);
#endif
    }
    return 0;
}

float GetConstant(s32 keyNum, HSFCONSTANTKEY *key, float time)
{
    HSFCONSTANTKEY *data = key;
    s16 i;
    if(0.0f == time || keyNum == 1) {
        return key[0][1];
    }
    for(i=0; i<keyNum; i++, data++) {
        if(time < data[0][0]) {
            return data[0][-1];
        }
    }
    return data[0][-1];
}

float GetLinear(s32 keyNum, HSFLINEARKEY *key, float time)
{
    float ret;
    float diff;
    s16 i;
    if(0.0f == time || keyNum == 1) {
        return key[0][1];
    }
    for(i=0; i<keyNum; i++) {
        if(time < key[i][0]) {
            s16 prevIdx = i-1;
            diff = key[i][0]-key[prevIdx][0];
            ret = key[prevIdx][1] + (time - key[prevIdx][0]) * ((key[i][1] - key[prevIdx][1]) / diff);
            return ret;
        }
    }
    return key[keyNum-1][1];
}

#ifdef TARGET_PC
float GetBezier(s32 keyNum, HSFTRACK *trackP, float time)
{
    HSFBEZIERKEY *key = trackP->data;
    HSFBEZIERKEY *keyPrev;
    s32 startKey;
    float keyTime;
    float keyTimePrev;
    float t;
    float tt;
    float tt2;
    float tt3;
    float ttt;
    float ttt2;

    if (keyNum <= 0) {
        return 0.0f;
    }
    if (time == 0.0f || keyNum == 1 || time < key[0][0]) {
        trackP->start = 0;
        return key[0][1];
    }
    if (time >= key[keyNum - 1][0]) {
        s32 cache = keyNum - 1;
        trackP->start = (u8)((cache > 255) ? 255 : cache);
        return key[keyNum - 1][1];
    }

    startKey = trackP->start;
    if (startKey >= 1 && startKey < keyNum && time >= key[startKey - 1][0]) {
        if (time < key[startKey][0]) {
            /* Cached interval hit */
        } else if (startKey + 1 < keyNum && time < key[startKey + 1][0]) {
            startKey++;
        } else {
            startKey = -1;
        }
    } else {
        startKey = -1;
    }

    if (startKey == -1) {
        if (keyNum > 8) {
            s32 lo = 1;
            s32 hi = keyNum - 1;
            while (lo < hi) {
                s32 mid = (lo + hi) >> 1;
                if (time < key[mid][0]) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            startKey = lo;
        } else {
            for (startKey = 1; startKey < keyNum; startKey++) {
                if (time < key[startKey][0]) {
                    break;
                }
            }
        }
    }

    trackP->start = (u8)((startKey > 255) ? 255 : startKey);
    keyPrev = &key[startKey - 1];
    keyTimePrev = keyPrev[0][0];
    keyTime = keyPrev[1][0];
    t = (time - keyTimePrev) / (keyTime - keyTimePrev);
    tt = t * t;
    tt2 = 2.0f * tt;
    tt3 = 3.0f * tt;
    ttt = t * tt;
    ttt2 = t * tt2;
    return keyPrev[0][1] * (ttt2 - tt3 + 1.0f)
        + keyPrev[1][1] * (-ttt2 + tt3)
        + keyPrev[0][2] * (ttt - tt2 + t)
        + keyPrev[1][3] * (ttt - tt);
}
#else
__declspec(weak) float GetBezier(s32 keyNum, HSFTRACK *trackP, float time)
{
    HSFBEZIERKEY *key = trackP->data;
    HSFBEZIERKEY *keyPrev;
    s32 startKey;
    float keyTime;
    float keyTimePrev;
    float t;
    float tt;
    float tt2;
    float tt3;
    float ttt;
    float ttt2;
    
    
    

    
    if (time == 0.0f || keyNum == 1) {
        return key[0][1];
    }
    startKey = -1;
    if (trackP->start == 0 && time < key[0][0]) {
        startKey = 0;
    }
    if (startKey == -1) {
        key = (HSFBEZIERKEY *) trackP->data + trackP->start;
        keyPrev = key - 1;
        for (startKey=trackP->start; startKey<keyNum; startKey++, key++) {
            if (time >= keyPrev[0][0] && time < key[0][0]) {
                break;
            }
            keyPrev = key;
        }
        if (startKey >= keyNum) {
            key = trackP->data;
            for (startKey=0; startKey<keyNum; startKey++, key++) {
                if (time < key[0][0]) {
                    break;
                }
            }
        }
    }
    trackP->start = startKey;
    if (startKey == keyNum) {
        return key[-1][1];
    }
    keyTime = key[0][0];
    key--;
    keyTimePrev = key[0][0];
    t = (time - keyTimePrev) / (keyTime - keyTimePrev);
    tt = t * t;
    tt2 = 2.0f * tt;
    tt3 = 3.0f * tt;
    ttt = t * tt;
    ttt2 = t * tt2;
    return key[0][1] * (ttt2 - tt3 + 1.0f)
        + key[1][1] * (-ttt2 + tt3)
        + key[0][2] * (ttt - tt2 + t)
        + key[1][3] * (ttt - tt);
}
#endif

HSFBITMAP *GetBitMap(s32 keyNum, HSFBITMAPKEY *key, float time)
{
    s16 i;
    if(0.0f == time || keyNum == 1) {
        return key->data;
    }
    for(i=0; i<keyNum; i++, key++) {
        if(time < key->time*60.0f) {
            break;
        }
    }
    return key[-1].data;
}

HU3DMOTID Hu3DJointMotion(HU3DMODELID modelId, void *data)
{
    MDL_GUARD(modelId, -1)
    HU3DMOTID motId = Hu3DMotionCreate(data);
    JointModel_Motion(modelId, motId);
    return motId;
}

static s32 SearchObjectIndex(HSFDATA *hsf, u32 arg1);
static s32 SearchAttributeIndex(HSFDATA *hsf, u32 arg1);

#ifdef TARGET_PC
/* A motion's tracks name their object, up to nine tracks in a row the same one, and a character has some thousand of them: comparing each
 * name with every object's name took 0.6 million string compares for a board figure's motions in one step.  Same answer (the first object
 * with that name) from a hash of the names, and none at all for a repeated name. */
#define E2_JOINT_HASH_MAX 1024
static u32 e2JointHash[E2_JOINT_HASH_MAX];

static u32 E2NameHash(const char *name)
{
    u32 h = 2166136261u;
    while(*name) {
        h = (h ^ (u8)*name++) * 16777619u;
    }
    return h;
}

static s32 E2SearchObjectIndex(HSFDATA *hsf, u32 nameNo)
{
    HSFOBJECT *objPtr = hsf->object;
    char *name = SetName(&nameNo);
    const u32 hash = E2NameHash(name);
    s32 i;
    for(i=0; i<hsf->objectNum; i++) {
        if(e2JointHash[i] == hash && !strcmp(objPtr[i].name, name)) {
            return i;
        }
    }
    return -1;
}
#endif

void JointModel_Motion(HU3DMODELID modelId, HU3DMOTID motId)
{
    MDL_HSF_GUARD(modelId, )
    MOT_HSF_GUARD(motId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    HU3DMOTION *motP = &Hu3DMotion[motId];
    HSFDATA *hsf = modelP->hsf;
    HSFDATA *motHsf = motP->hsf;
    HSFMOTION *hsfMotP = motHsf->motion;
    HSFTRACK *trackP = hsfMotP->track;
    s32 i;
#ifdef TARGET_PC
    e2MotGen[motId]++;
    if(hsf->objectNum <= E2_JOINT_HASH_MAX) {
        u32 lastNo = 0;
        s32 last = -2; /* none yet */
        for(i=0; i<hsf->objectNum; i++) {
            e2JointHash[i] = E2NameHash(hsf->object[i].name);
        }
        for(i=0; i<hsfMotP->numTracks; i++, trackP++) {
            if(trackP->type == HSF_TRACK_TRANSFORM || trackP->type == HSF_TRACK_MORPH) {
                if(last == -2 || lastNo != trackP->target) {
                    lastNo = trackP->target;
                    last = E2SearchObjectIndex(hsf, lastNo);
                }
                trackP->target = last;
            } else if(trackP->type == HSF_TRACK_ATTRIBUTE && trackP->attrIdx == -1) {
                trackP->attrIdx = SearchAttributeIndex(hsf, trackP->cluster);
            }
        }
        return;
    }
#endif
    for(i=0; i<hsfMotP->numTracks; i++, trackP++) {
        switch (trackP->type) {
            case HSF_TRACK_TRANSFORM:
            {
                HSFTRACK *track = trackP;
                track->target = SearchObjectIndex(hsf, track->target);
            }
                break;
            
            case HSF_TRACK_MORPH:
            {
                HSFTRACK *track = trackP;
                track->target = SearchObjectIndex(hsf, track->target);
            }
                break;
            
            case HSF_TRACK_ATTRIBUTE:
            {
                HSFTRACK *track = trackP;
                if(track->attrIdx == -1) {
                    s32 attrIdx = SearchAttributeIndex(hsf, track->cluster);
                    if(attrIdx != -1) {
                        track->attrIdx = attrIdx;
                    } else {
                        track->attrIdx = -1;
                    }
                }
            }
                break;
        }
    }
}

void Hu3DMotionCalc(HU3DMODELID modelId)
{
    MDL_HSF_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
#ifdef TARGET_PC
    BOOL onceF;
#endif
    if ((modelP->attr & HU3D_ATTR_DISPOFF) || (modelP->attr & HU3D_ATTR_HOOK)) {
        return;
    }
#ifdef TARGET_PC
    onceF = Hu3DMotionShapeOnce(modelId);
    if(modelP->motId != HU3D_MOTID_NONE && !onceF) {
#else
    if(modelP->motId != HU3D_MOTID_NONE) {
#endif
        Hu3DMotionExec(modelId, modelP->motId, modelP->motWork.time, FALSE);
    }
    if(modelP->motIdShift != HU3D_MOTID_NONE) {
        Hu3DSubMotionExec(modelId);
    }
    if(modelP->motIdOvl != HU3D_MOTID_NONE) {
        Hu3DMotionExec(modelId, modelP->motIdOvl, modelP->motOvlWork.time, TRUE);
    }
#ifdef TARGET_PC
    if((modelP->attr & HU3D_ATTR_CLUSTER_ON) && !onceF) {
#else
    if(modelP->attr & HU3D_ATTR_CLUSTER_ON) {
#endif
        ClusterMotionExec(modelP);
    }
#ifdef TARGET_PC
    if(modelP->motIdShape != HU3D_MOTID_NONE && !onceF) {
#else
    if(modelP->motIdShape != HU3D_MOTID_NONE) {
#endif
        if(modelP->motId == HU3D_MOTID_NONE) {
            Hu3DMotionExec(modelId, modelP->motIdShape, modelP->motShapeWork.time, FALSE);
        } else {
            Hu3DMotionExec(modelId, modelP->motIdShape, modelP->motShapeWork.time, TRUE);
        }
    }
    if ((modelP->attr & (HU3D_ATTR_ENVELOPE_OFF|HU3D_ATTR_HOOKFUNC)) == 0) {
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
    }
    modelP->attr |= HU3D_ATTR_MOT_EXEC;
}

static s32 SearchObjectIndex(HSFDATA *hsf, u32 arg1)
{
    s32 i;
    HSFOBJECT *objPtr = hsf->object;
    char *name = SetName(&arg1);
    
    for (i=0; i<hsf->objectNum; i++, objPtr++) {
        if(!CmpObjectName(objPtr->name, name)) {
            return i;
        }
    }
    return -1;
}

static s32 SearchAttributeIndex(HSFDATA *hsf, u32 arg1)
{
    size_t nameLen;
    HSFATTRIBUTE *attrP = hsf->attribute;
    char *name = SetName(&arg1);
    s32 i;
    for (i=0; i<hsf->attributeNum; i++, attrP++) {
        if(attrP->name) {
            nameLen = strlen(attrP->name);
            if(!strncmp(attrP->name, name, nameLen)) {
                return i;
            }
        }
    }
    return -1;
}

void Hu3DSubMotionSet(HU3DMODELID modelId, HU3DMOTID motId, float time)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    
    modelP->motIdShift = motId;
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_EXECSHIFT);
    modelP->motOvlWork.start = 100.0*time;
    modelP->motOvlWork.end = 100;
    modelP->motShiftWork.speed = 1;
    modelP->motShiftWork.start = 0;
    modelP->motShiftWork.end = Hu3DMotionMotionMaxTimeGet(motId);
}

void Hu3DSubMotionReset(HU3DMODELID modelId)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motIdShift = HU3D_MOTID_NONE;
    Hu3DModelAttrReset(modelId, HU3D_MOTATTR_EXECSHIFT);
}

void Hu3DSubMotionTimeSet(HU3DMODELID modelId, float time)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motOvlWork.start = 100.0*time;
    modelP->motOvlWork.end = 100;
}

void Hu3DMotionShiftTimeSet(HU3DMODELID modelId, float time)
{
    MDL_GUARD(modelId, )
    HU3DMODEL *modelP = &Hu3DData[modelId];
    modelP->motShiftWork.time = time;
}

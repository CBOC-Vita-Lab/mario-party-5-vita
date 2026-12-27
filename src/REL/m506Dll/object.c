// The real math.h instantiates sqrtf's weak statics here, which the original link
// keeps only in m506.c, so use a minimal declaration set to keep this unit's rodata identical.
#define _MATH_H
#define M_PI 3.141592653589793
double cos(double x);
double sin(double x);

#include "REL/m506Dll.h"

#include "game/esprite.h"
#include "game/frand.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/sprite.h"
#include "game/flag.h"
#include "game/memory.h"
#include "game/mg/score.h"

#define M506_FLOW_PLAYER_MAX 4

typedef struct M506FlowStop_s {
    int mode; //0x00
    float target; //0x04
    float speed; //0x08
    float accel; //0x0C
    float decel; //0x10
} M506_FLOW_STOP;

typedef struct M506Move_s {
    HuVecF pos; //0x00
    HuVecF rot; //0x0C
    float speed; //0x18
    int mode; //0x1C
    int startF; //0x20
} M506_MOVE;

typedef struct M506Rocket_s {
    HuVecF pos; //0x00
    HuVecF rot; //0x0C
    float speed; //0x18
    int mode; //0x1C
    int startF; //0x20
    int camF; //0x24
    s16 unk28;
    s16 unk2A;
} M506_ROCKET;

typedef struct M506Flow_s {
    M506_WORK *work; //0x00
    M506_WORK *modelWork; //0x04
    OMOBJ *playerObj[M506_PLAYER_MAX]; //0x08
    M506_PLAYER_WORK *player[M506_PLAYER_MAX]; //0x18
    int mode; //0x28
    int unk2C;
    int subMode; //0x30
    float time; //0x34
    int winType; //0x38
    int winCount; //0x3C
    int recordScore; //0x40
    int bestScore; //0x44
    s8 score[M506_PLAYER_MAX]; //0x48
    s8 height[M506_PLAYER_MAX]; //0x4C
    s8 winChar[M506_PLAYER_MAX]; //0x50
    s8 winF[M506_PLAYER_MAX]; //0x54
    s8 winMotNo[M506_PLAYER_MAX]; //0x58
    s8 winMotF[M506_PLAYER_MAX]; //0x5C
    M506_FLOW_STOP stop[M506_PLAYER_MAX]; //0x60
    u8 unkB0[0x20]; //0xB0
    s8 scoreDispF[M506_PLAYER_MAX]; //0xD0
    u8 unkD4[8]; //0xD4
    s16 recordEspId; //0xDC
    u8 unkDE[8]; //0xDE
    s16 recordWinId; //0xE6
    MGSCORE *recordScoreId; //0xE8
    MGSCORE *scoreId[M506_PLAYER_MAX]; //0xEC
    float seedY; //0xFC
    float seedRot; //0x100
    float moundY; //0x104
    float vineY; //0x108
    float vineRot; //0x10C
    float vineScale; //0x110
    float mameRotX; //0x114
    float mameScale; //0x118
    float playerRotY; //0x11C
    float seedSpeed; //0x120
    int unk124;
    int shadowMode; //0x128
    int endF; //0x12C
    M506_ROCKET rocket; //0x130
    M506_MOVE starfighter[M506_PLAYER_MAX]; //0x15C
    HU3DTEXSCRID shadowScrId; //0x1EC
    float shadowScrollY; //0x1F0
    s16 particleId; //0x1F4
    GAMEMESID gameMesId; //0x1F6
    s16 unk1F8[M506_PLAYER_MAX]; //0x1F8
    s16 unk200;
    s16 unk202;
    HuVecF resultPos; //0x204
    int seedMode; //0x210
    HUPROCESS *seedProc; //0x214
} M506_FLOW;

#define M506_STATE_FLOW_END 0

static void M506FlowEndWatch(OMOBJ *obj);
static void M506MainUpdate(OMOBJ *obj);
static void M506ObjInit(M506_FLOW *flow);
static BOOL M506FlowModeStart(M506_FLOW *flow);
static void M506FlowModeStartSetup(M506_FLOW *flow);
static void M506FlowMameSetup(M506_FLOW *flow);
static BOOL M506ShadowScrollInit(M506_FLOW *flow);
static void M506FlowP1Update(M506_FLOW *flow);
static void M506FlowModeEnd(OMOBJ *obj);
static void M506FlowModeEndSetup(M506_FLOW *flow);
static void M506FlowWinStart(M506_FLOW *flow);
static BOOL M506FlowStopCheck(M506_FLOW *flow);
static BOOL M506FlowResult(M506_FLOW *flow);
static void M506ScoreCreate(M506_FLOW *flow);
static void M506ScoreDispUpdate(M506_FLOW *flow);
static void M506ScoreKill(M506_FLOW *flow);
static void M506MameShadowOff(M506_FLOW *flow);
static void M506MameShadowOn(M506_FLOW *flow);
static void M506MameShadowScrollOn(M506_FLOW *flow);
static void M506MameShadowScrollExec(M506_FLOW *flow);
static void M506ParticleCreate(M506_FLOW *flow);
static void M506ParticleUpdate(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void M506ParticleStart(M506_FLOW *flow);
static void M506ParticleKill(M506_FLOW *flow);
static void M506RocketInit(M506_FLOW *flow);
static BOOL M506RocketModelUpdate(M506_FLOW *flow);
static void M506RocketMove(M506_FLOW *flow);
static void M506StarfighterStart(M506_FLOW *flow);
static void M506StarfighterModelUpdate(M506_MOVE *move, HU3DMODELID mdlId);
static void M506RecordCreate(M506_FLOW *flow);
static void M506RecordSet(M506_FLOW *flow);
static void M506RecordKill(M506_FLOW *flow);
static void M506RecordBlink(M506_FLOW *flow);
static void M506RecordBlinkInit(M506_FLOW *flow);
void M506Debug(char *fmt, ...);
static void M506YCameraProjUpdate(void);
static void M506YCameraViewUpdate(void);
static void M506YCameraSplitCreate(void);
static void M506YCameraSplitKill(void);
static void M506YLightUpdate(void);
static void M506YShadowPosUpdate(void);
static void M506YCameraViewSet(int camNo, int viewNo);
static BOOL M506YCameraViewLerp(int camNo, int viewNo);
static BOOL M506PointLerp(float *value, float start, float target, float div);
static void M506MakeRotMtx(Mtx mtx, HuVecF *rot);
static void M506SeedUpdate(void);
void fn_1_9EC4(void);
void fn_1_9EC8(void);
void fn_1_9ECC(void);
void fn_1_A1C4(void);
void fn_1_AAE0(void);

typedef struct M506LookUpRot_s {
    float start;
    float end;
} M506_LOOKUP_ROT;

typedef struct M506CameraView_s {
    float time;
    float cur[6];
    float target[6];
} M506_CAMERA_VIEW;

typedef struct M506ScorePos_s {
    s16 x;
    s16 y;
} M506_SCORE_POS;

static u32 LookUpRotLockFlag[13] = {
    0x200, 0x200, 0x200, 0x200, 0x200, 0x200, 0x200,
    0x200, 0x200, 0x200, 0x200, 0x200, 0x200
};

static M506_LOOKUP_ROT LookUpRotTbl[13] = {
    { 180, 135 },
    { 180, 135 },
    { 100, 85 },
    { 88, 43 },
    { 84, 52 },
    { 100, 75 },
    { 72, 27 },
    { 180, 135 },
    { 180, 135 },
    { 180, 135 },
    { 180, 135 },
    { 180, 135 },
    { 180, 135 }
};

static M506_CAMERA_VIEW YCameraView[3] = {
    { 0, { 90, 12, 2150, 0, 300, 0 }, { 90, 12, 2150, 0, 300, 0 } },
    { 120, { 73, 0, 300, 0, 60, 0 }, { 90, 0, 1500, 0, 150, 0 } },
    { 120, { 90, 0, 1500, 0, 150, 0 }, { 90, 12, 2150, 0, 300, 0 } }
};

static M506_SCORE_POS ScorePos[16] = {
    { 0x3C, 0xA0 }, { 0x4C, 0xA0 }, { 0x5C, 0xA0 },
    { 0xC8, 0xA0 }, { 0xD8, 0xA0 }, { 0xE8, 0xA0 },
    { 0x158, 0xA0 }, { 0x168, 0xA0 }, { 0x178, 0xA0 },
    { 0x1E8, 0xA0 }, { 0x1F8, 0xA0 }, { 0x208, 0xA0 },
    { 0x78, 0xA0 }, { 0x104, 0xA0 }, { 0x194, 0xA0 }, { 0x224, 0xA0 }
};


s32 lbl_1_bss_18;
static float ScrollHeight;
static float ScrollAngle;
static BOOL MameShadowF;
s8 lbl_1_bss_28;
static s8 RecordInitF;
static BOOL SeedInitF;
static float LookUpCurrRot;
static BOOL StartFXFlag;
static float StartFXTime;
static float FlowTime;
M506_YSHADOW_WORK *M506YShadow;
M506_YLIGHT *M506YLight;
M506_YCAMERA_WORK *M506YCamera;
static s32 lbl_1_bss_4C;
static M506_FLOW M506Flow;

void M506MainCreate(OMOBJ *obj)
{
    M506_WORK *work = obj->data;
    
    M506Create(work);
    obj->objFunc = M506MainUpdate;
}

static void M506FlowEndWatch(OMOBJ *obj)
{
    M506_WORK *work = obj->data;
    BOOL flowEnd;
    
    if(!M506ExitCheck(obj)) {
        flowEnd = M506FlowUpdate(work);
        if(flowEnd) {
            obj->objFunc = M506FlowModeEnd;
        }
    }
}

void M506ObjShadowMapSet(int playerNo, int mameNo)
{
    M506_WORK *work;
    M506_WORK *temp;
    
    temp = M506MainObj->data;
    work = temp;
    Hu3DModelShadowMapSet(work->mameMdlId[playerNo][mameNo-1]);
}

void M506ObjShadowMapReset(int playerNo, int start, int end)
{
    int i;
    M506_WORK *work;
    M506_WORK *temp;
    
    temp = M506MainObj->data;
    work = temp;
    for(i=start; i<end; i++) {
        Hu3DModelShadowMapObjReset(work->mameMdlId[playerNo][i]);
    }
}

static void M506MainUpdate(OMOBJ *obj)
{
    BOOL flowEnd = FALSE;
    BOOL exitF = FALSE;
    M506_FLOW *flow = &M506Flow;
    int i;
    
    exitF = M506ExitCheck(obj);
    switch(obj->work[2]) {
        case 0:
#ifdef TARGET_PC
            /* WS5: the intro's sky board ends short of the widened right edge; sky-blue clear colour (the colour the game sets once play starts) instead of a black column */
            Hu3DBGColorSet(0x42, 0x84, 0xF7);
#else
            Hu3DBGColorSet(0, 0, 0);
#endif
            flow->work = obj->data;
            flow->modelWork = flow->work;
            for(i=0; i<M506_PLAYER_MAX; i++) {
                flow->playerObj[i] = M506PlayerObj[i];
                flow->player[i] = flow->playerObj[i]->data;
            }
            flow->seedMode = 0;
            flow->seedProc = HuPrcChildCreate(M506SeedUpdate, 100, 0x3000, 0, M506ObjMan);
            FlowTime = 0;
            M506ObjInit(flow);
            M506RecordCreate(flow);
            M506RecordSet(flow);
            M506ModelUpdate(flow->work);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 60);
            StartFXFlag = FALSE;
            StartFXTime = 0;
            flow->mode = 0;
            flow->unk2C = 0;
            flow->subMode = 0;
            flow->time = 0;
            obj->work[2] = 1;
            return;
        
        case 1:
            if(StartFXFlag == FALSE) {
                StartFXTime += 1;
                if(StartFXTime >= 50) {
                    HuAudFXPlay(0x66B);
                    StartFXFlag = TRUE;
                }
            }
            if(WipeCheckEnd() == 0) {
                flow->seedMode = 1;
                obj->work[2] = 2;
                return;
            }
            break;
        
        case 2:
            flowEnd = M506FlowModeStart(flow);
            M506FlowMameSetup(flow);
            M506ModelUpdate(flow->work);
            if(flowEnd) {
                obj->work[2] = 3;
                return;
            }
            break;
        
        case 3:
            if(exitF != TRUE) {
                M506ParticleKill(&M506Flow);
                obj->work[2] = 0;
                obj->objFunc = M506FlowEndWatch;
            }
            break;
    }
}

static void M506ObjInit(M506_FLOW *flow)
{
    int i;
    
    flow->mode = 0;
    flow->seedSpeed = 0;
    flow->winMotF[0] = 0;
    flow->shadowMode = 0;
    flow->endF = 0;
    flow->gameMesId = -1;
    M506YCamera->splitTime = 0;
    M506YCameraProjUpdate();
    if(lbl_1_bss_18 == 0) {
        for(i=0; i<M506_PLAYER_MAX; i++) {
            M506_YCAMERA *camera = &M506YCamera->camera[i];
            if(i == 0) {
                M506YCameraViewSet(i, 1);
            } else {
                M506YCameraViewSet(i, 0);
            }
        }
    }
    M506FlowModeStartSetup(flow);
    M506RocketInit(flow);
    flow->rocket.camF = 0;
    flow->rocket.unk28 = 0;
    M506StarfighterStart(flow);
    M506MameShadowOff(flow);
    M506ParticleCreate(flow);
    for(i=0; i<M506_PLAYER_MAX; i++) {
        flow->unk1F8[i] = 0;
    }
    flow->unk200 = 0;
}

static BOOL M506FlowModeStart(M506_FLOW *flow)
{
    BOOL scrollEnd = FALSE;
    int i;
    
    switch(flow->mode) {
        case 0:
            if(flow->seedMode == 3) {
                flow->subMode = 0;
                flow->time = 0;
                flow->mode = 1;
            }
            break;
        
        case 1:
            flow->time += 1;
            if(flow->time >= 30) {
                M506MameShadowOn(flow);
                LookUpCurrRot = LookUpRotTbl[flow->player[0]->charNo].start;
                Hu3DModelAttrReset(flow->modelWork->moundMdlId, HU3D_MOTATTR_PAUSE);
                flow->subMode = 0;
                flow->time = 0;
                flow->mode = 2;
            }
            break;
        
        case 2:
            M506YCameraViewLerp(0, 1);
            M506MameShadowScrollExec(flow);
            flow->vineRot += 3.0f;
            flow->vineScale += 0.008333334f;
            flow->vineY += 5.4166665f;
            LookUpCurrRot -= (LookUpRotTbl[flow->player[0]->charNo].start-LookUpRotTbl[flow->player[0]->charNo].end)/120.0f;
            if(flow->vineRot >= 360.0f) {
                flow->vineRot = 360.0f;
            }
            if(flow->vineScale >= 1.0f) {
                flow->vineScale = 1.0f;
            }
            if(flow->vineY >= 0.0f) {
                flow->vineY = 0.0f;
            }
            if(LookUpCurrRot <= LookUpRotTbl[flow->player[0]->charNo].end) {
                LookUpCurrRot = LookUpRotTbl[flow->player[0]->charNo].end;
            }
            if(flow->vineY >= -108.333374f) {
                M506ShadowScrollInit(flow);
            }
            if(flow->vineY == 0.0f) {
                flow->vineRot = 0;
                flow->vineScale = 1;
                flow->vineY = 0;
                LookUpCurrRot = LookUpRotTbl[flow->player[0]->charNo].end;
                flow->mode = 3;
            }
            if(flow->player[0]->charNo != 8) {
                Hu3DMotionForceSet(flow->playerObj[0]->mdlId[0], "ske_head", LookUpRotLockFlag[flow->player[0]->charNo], LookUpCurrRot);
            }
            break;
        
        case 3:
            scrollEnd = M506ShadowScrollInit(flow);
            flow->time += 1;
            if(flow->time >= 15) {
                M506YCameraViewSet(0, 2);
                flow->subMode = 0;
                flow->mameScale = 1;
                flow->mode = 4;
            }
            break;
        
        case 4:
            M506ShadowScrollInit(flow);
            M506FlowP1Update(flow);
            M506YCameraViewLerp(0, 2);
            M506YCamera->splitTime += 0.008333334f;
            if(M506YCamera->splitTime >= 1.0f) {
                M506YCamera->splitTime = 1;
            }
            M506YCameraProjUpdate();
            if(flow->player[0]->charNo != 8) {
                LookUpCurrRot += (LookUpRotTbl[flow->player[0]->charNo].start-LookUpRotTbl[flow->player[0]->charNo].end)/60.0f;
                if(LookUpCurrRot >= LookUpRotTbl[flow->player[0]->charNo].start) {
                    LookUpCurrRot = LookUpRotTbl[flow->player[0]->charNo].start;
                }
                Hu3DMotionForceSet(flow->playerObj[0]->mdlId[0], "ske_head", LookUpRotLockFlag[flow->player[0]->charNo], LookUpCurrRot);
            }
            if(M506YCamera->splitTime >= 1.0f) {
                for(i=0; i<3; i++) {
                    espDispOn(M506YCamera->splitSprId[i]);
                }
                Hu3DBGColorSet(0, 127, 255);
                if(flow->player[0]->charNo != 8) {
                    Hu3DMotionNoMotReset(flow->playerObj[0]->mdlId[0], "ske_head", LookUpRotLockFlag[flow->player[0]->charNo]);
                }
                Hu3DModelAttrSet(flow->modelWork->seedMdlId, 1);
                flow->mode = 5;
            }
            break;
        
        case 5:
            flow->mode = 0;
            return TRUE;
    }
    return FALSE;
}

static void M506FlowModeStartSetup(M506_FLOW *flow)
{
    int i;
    
    flow->seedY = 200;
    flow->seedRot = 0;
    flow->moundY = 10;
    flow->vineY = -650;
    flow->vineRot = 0;
    flow->vineScale = 0;
    flow->mameRotX = 0;
    flow->mameScale = 0;
    flow->playerRotY = 120;
    Hu3DModelAttrReset(flow->modelWork->seedMdlId, 1);
    Hu3DModelRotSet(flow->modelWork->moundMdlId, 0, 0, 0);
    Hu3DModelAttrReset(flow->modelWork->moundMdlId, 1);
    Hu3DModelAttrReset(flow->modelWork->moundMdlId, 0x40000001);
    Hu3DMotionSpeedSet(flow->modelWork->moundMdlId, 0.5f);
    Hu3DMotionTimeSet(flow->modelWork->moundMdlId, 0);
    Hu3DModelAttrSet(flow->modelWork->moundMdlId, 0x40000002);
    M506FlowMameSetup(flow);
    for(i=0; i<M506_PLAYER_MAX; i++) {
        omSetTra(flow->playerObj[i], -64.5f, 0, 179.5f);
        omSetRot(flow->playerObj[i], 0, 0, 0);
    }
    omSetRot(flow->playerObj[0], 0, flow->playerRotY, 0);
}

static void M506FlowMameSetup(M506_FLOW *flow)
{
    int i;
    
    Hu3DModelPosSet(flow->modelWork->seedMdlId, 0, flow->seedY, 0);
    Hu3DModelRotSet(flow->modelWork->seedMdlId, flow->seedRot, flow->seedRot, 0);
    Hu3DModelPosSet(flow->modelWork->moundMdlId, 0, flow->moundY, 0);
    for(i=0; i<2; i++) {
        Hu3DModelPosSet(flow->modelWork->mameVineMdlId[0][i], 0, flow->vineY-(600.0f*i), 0);
        Hu3DModelRotSet(flow->modelWork->mameVineMdlId[0][i], 0, flow->vineRot, 0);
        Hu3DModelScaleSet(flow->modelWork->mameVineMdlId[0][i], flow->vineScale, 1, flow->vineScale);
    }
    Hu3DModelRotSet(flow->modelWork->mameMdlId[0][0], flow->mameRotX, -20+(40.0f*flow->modelWork->mameSide[0][0]), 0);
    Hu3DModelScaleSet(flow->modelWork->mameMdlId[0][0], flow->mameScale, flow->mameScale, flow->mameScale);
}

static BOOL M506ShadowScrollInit(M506_FLOW *flow)
{
    switch(flow->shadowMode) {
        case 0:
            flow->mameScale += 0.06666667f;
            if(flow->mameScale >= 1.0f) {
                ScrollHeight = 2;
                ScrollAngle = 0;
                flow->mameScale = 1;
                flow->shadowMode++;
            }
            if(MameShadowF == FALSE) {
                M506MameShadowScrollOn(flow);
                MameShadowF = TRUE;
            }
            break;
        
        case 1:
            ScrollHeight -= 0.033333335f;
            if(ScrollHeight < 0.0f) {
                ScrollHeight = 0;
                flow->shadowMode++;
                MameShadowF = FALSE;
                return TRUE;
            }
            ScrollAngle += 16;
            flow->mameRotX = ScrollHeight*sin(M_PI*ScrollAngle/180.0);
            break;
    }
    return FALSE;
}

static void M506FlowP1Update(M506_FLOW *flow)
{
    OMOBJ *obj = M506PlayerObj[0];
    float time = 0;
    
    switch(flow->winMotF[0]) {
        case 0:
            if(flow->player[0]->charNo != 8) {
                Hu3DMotionTimeSet(obj->mdlId[0], 0);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1);
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[6], 0, 4, 0);
            }
            flow->winMotF[0]++;
            break;
        
        case 1:
            if(flow->player[0]->charNo != 8) {
                time = Hu3DMotionTimeGet(obj->mdlId[0]);
                if(time >= 58) {
                    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0, 4, 0x40000001);
                    flow->winMotF[0]++;
                }
            } else {
                flow->winMotF[0]++;
            }
            break;
    }
    flow->playerRotY -= 2;
    if(flow->playerRotY < 0) {
        flow->playerRotY = 0;
    }
    omSetRot(flow->playerObj[0], 0, flow->playerRotY, 0);
}

static void M506FlowModeEnd(OMOBJ *obj)
{
    BOOL flowEnd = FALSE;
    BOOL exitF = FALSE;
    M506_FLOW *flow = &M506Flow;
    int i;
    int score;
    
    exitF = M506ExitCheck(obj);
    switch(obj->work[2]) {
        case 0:
            flow->work = obj->data;
            flow->modelWork = flow->work;
            for(i=0; i<M506_PLAYER_MAX; i++) {
                flow->playerObj[i] = M506PlayerObj[i];
                flow->player[i] = flow->playerObj[i]->data;
            }
            flow->endF = 1;
            M506FlowModeEndSetup(flow);
            M506ModelUpdate(flow->work);
            M506ScoreCreate(flow);
            M506RecordBlinkInit(flow);
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            obj->work[2] = 1;
            return;
        
        case 1:
            M506ModelUpdate(flow->work);
            if(WipeCheckEnd() == 0) {
                HuAudFXPlay(0x1D);
                obj->work[2] = 2;
                return;
            }
            break;
        
        case 2:
            flowEnd = M506FlowStopCheck(flow);
            M506ModelUpdate(flow->work);
            if(flowEnd) {
                for(i=0; i<M506_PLAYER_MAX; i++) {
                    flow->scoreDispF[i] = 1;
                }
                flow->mode = 0;
                flow->subMode = 0;
                flow->time = 0;
                if(_CheckFlag(FLAG_INST_DECA)) {
                    obj->work[2] = 6;
                } else {
                    obj->work[2] = 3;
                }
            }
            M506ScoreDispUpdate(flow);
            return;
        
        case 3:
            M506ModelUpdate(flow->work);
            flow->time += 1;
            if(flow->time >= 30) {
                flow->subMode = 0;
                flow->time = 0;
                obj->work[2] = 4;
                return;
            }
            break;
        
        case 4:
            M506ModelUpdate(flow->work);
            flowEnd = M506FlowResult(flow);
            M506RecordBlink(flow);
            if(flowEnd) {
                obj->work[2] = 5;
                return;
            }
            break;
        
        case 5:
            M506RecordBlink(flow);
            if((FlowTime += 1) >= 210) {
                obj->work[2] = 6;
                return;
            }
            break;
        
        case 6:
            M506ModelUpdate(flow->work);
            if(_CheckFlag(FLAG_INST_DECA) == 0) {
                M506RecordBlink(flow);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 60);
                obj->work[2] = 7;
                return;
            }
            flow->time += 1;
            if(flow->time >= 60) {
                for(i=0; i<M506_PLAYER_MAX; i++) {
                    score = flow->score[i]*3;
                    GwPlayer[i].mgScore = score;
                }
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 60);
                flow->subMode = 0;
                flow->time = 0;
                obj->work[2] = 7;
                return;
            }
            break;
        
        case 7:
            M506ModelUpdate(flow->work);
            if(_CheckFlag(FLAG_INST_DECA) == 0) {
                M506RecordBlink(flow);
            }
            if(WipeCheckEnd() == 0) {
                obj->work[2] = 8;
                return;
            }
            break;
        
        case 8:
            if(exitF != TRUE) {
                obj->work[2] = 0;
                HuAudFadeOut(1000);
                obj->objFunc = M506Exit;
            }
            break;
    }
}

float lbl_1_data_2C8[2] = { -45, 45 };

static void M506FlowModeEndSetup(M506_FLOW *flow)
{
    s8 winTmp[M506_PLAYER_MAX];
    int charNo[M506_PLAYER_MAX];
    int i;
    int j;
    int maxScore;
    int maxHuman;
    M506_YCAMERA *camera;
    M506_FLOW_STOP *stop;
    float x, y;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        charNo[i] = flow->player[i]->charNo;
    }
    flow->recordScore = flow->work->recordVal/3;
    maxScore = 0;
    maxHuman = 0;
    flow->winCount = 0;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        flow->height[i] = flow->player[i]->height;
        flow->score[i] = flow->player[i]->newHeight;
        flow->winChar[i] = -1;
        winTmp[i] = -1;
    }
    maxScore = 0;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(flow->score[i] > maxScore) {
            maxScore = flow->score[i];
            flow->winCount = 1;
            winTmp[i] = 0;
            for(j=0; j<i; j++) {
                winTmp[j] = -1;
            }
        } else if(flow->score[i] == maxScore && maxScore != 0) {
            flow->winCount++;
            winTmp[i] = 0;
        }
    }
    for(i=0; i<M506_PLAYER_MAX; i++) {
        flow->winF[i] = winTmp[i];
    }
    maxHuman = 0;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(flow->score[i] > maxHuman && winTmp[i] == 0 && GwPlayerConf[flow->player[i]->no].type == 0) {
            maxHuman = flow->score[i];
        }
    }
    flow->bestScore = maxHuman;
    flow->winType = 0;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(winTmp[i] == 0 && GwPlayerConf[flow->player[i]->no].type == 0) {
            flow->winType = 1;
            break;
        }
    }
    for(i=0; i<M506_PLAYER_MAX; i++) {
        flow->winMotF[i] = 0;
        if(winTmp[i] == -1) {
            flow->winMotNo[i] = 5;
        } else if(winTmp[i] == 0) {
            flow->winMotNo[i] = 4;
        }
    }
    maxScore = 0;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(winTmp[i] != -1) {
            flow->winChar[maxScore] = charNo[i];
            maxScore++;
        }
    }
    for(i=0; i<M506_PLAYER_MAX; i++) {
        stop = &flow->stop[i];
        if(flow->score[i] < 1) {
            stop->target = 300;
        } else {
            stop->target = 100+(300.0f*flow->score[i]);
        }
        stop->mode = 0;
        stop->speed = 0;
        stop->accel = 0.4f;
        stop->decel = 0.01f;
    }
    M506YCamera->splitTime = 1;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        camera = &M506YCamera->camera[i];
        camera->hvr.x = 90;
        camera->hvr.y = 12;
        camera->hvr.z = 2150;
        camera->pos.x = 0;
        camera->pos.y = 300;
        camera->pos.z = 0;
    }
    M506YCameraUpdate();
    M506YCameraProjUpdate();
    {
    float posTbl[2] = { -64.5f, 64.5f };
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(flow->score[i] == 0) {
            x = posTbl[0];
        } else {
            x = posTbl[flow->modelWork->mameSide[i][flow->score[i]-1]];
        }
        if(flow->score[i] == 0) {
            y = 0;
        } else {
            y = 60;
        }
        flow->resultPos.x = x;
        flow->resultPos.y = (300.0f*flow->score[i])+y;
        flow->resultPos.z = 179.5f;
        omSetTra(flow->playerObj[i], flow->resultPos.x, flow->resultPos.y, flow->resultPos.z);
        omSetRot(flow->playerObj[i], 0, 0, 0);
    }
    }
    M506RocketInit(flow);
    for(i=0; i<M506_PLAYER_MAX; i++) {
        Hu3DModelAttrSet(flow->modelWork->starfighterMdlId[i], 1);
    }
    M506StarfighterStart(flow);
}

static void M506FlowWinStart(M506_FLOW *flow)
{
    int i;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        OMOBJ *obj = M506PlayerObj[i];
        switch(flow->winMotF[i]) {
            case 1:
                break;
            
            case 0:
                Hu3DMotionSpeedSet(obj->mdlId[0], 1);
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[flow->winMotNo[i]], 0, 4, 0);
                flow->winMotF[i]++;
                break;
        }
    }
}

static BOOL M506FlowStopCheck(M506_FLOW *flow)
{
    M506_FLOW_STOP *stop;
    int i;
    M506_YCAMERA *camera;
    int j;
    int stopNum;
    float dist;
    float vel;
    
    stopNum = 0;
    for(i=0; i<M506_PLAYER_MAX; i++) {
        camera = &M506YCamera->camera[i];
        stop = &flow->stop[i];
        if(camera->pos.y < stop->target) {
            if(stop->mode == 0) {
                stop->speed += stop->accel-(stop->speed*stop->decel);
                dist = 0;
                vel = stop->speed;
                for(j=0; j<32; j++) {
                    dist += vel;
                    vel *= 0.9f;
                }
                if(dist > stop->target-camera->pos.y) {
                    stop->mode = 1;
                }
            } else if(stop->mode == 1) {
                stop->speed *= 0.9f;
            }
            camera->pos.y += stop->speed;
            if(camera->pos.y > stop->target) {
                camera->pos.y = stop->target;
            }
        } else {
            if(flow->scoreDispF[i] == 0) {
                s16 panTbl[4] = { 0x28, 0x38, 0x48, 0x58 };
                HuAudFXPlayPan(0x21, panTbl[i]);
            }
            flow->scoreDispF[i] = 1;
            stopNum++;
        }
    }
    if(stopNum == 4) {
        HuAudFXPlay(0x1E);
        return TRUE;
    }
    return FALSE;
}

static BOOL M506FlowResult(M506_FLOW *flow)
{
    switch(flow->mode) {
        case 0:
            lbl_1_bss_28 = 0;
            flow->gameMesId = -1;
            if(flow->bestScore > flow->recordScore) {
                flow->gameMesId = GameMesCreate(GAMEMES_MES_MG_RECORD, flow->bestScore*3);
                flow->mode = 1;
                flow->work->recordVal = flow->bestScore*3;
                M506RecordSet(flow);
                GWMgRecordSet(0, flow->bestScore*3);
                if(_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    HuAudJinglePlay(0x86);
                }
            } else {
                flow->mode = 2;
            }
            break;
        
        case 1:
            if(GameMesStatGet(flow->gameMesId) == 0) {
                if(flow->gameMesId >= 0) {
                    GameMesKill(flow->gameMesId);
                }
                flow->mode = 2;
            }
            break;
        
        case 2:
        {
            int i;
            int j;
            OMOBJ *obj;
            for(i=0; i<M506_PLAYER_MAX; i++) {
                obj = M506PlayerObj[i];
                switch(flow->winMotF[i]) {
                    case 1:
                        break;
                    
                    case 0:
                        Hu3DMotionSpeedSet(obj->mdlId[0], 1);
                        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[flow->winMotNo[i]], 0, 4, 0);
                        flow->winMotF[i]++;
                        break;
                }
            }
            FlowTime += 1;
            flow->gameMesId = -1;
            if(flow->winCount == 0) {
                flow->gameMesId = GameMesCreate(GAMEMES_MES_MG, GAMEMES_MG_TYPE_DRAW);
                HuAudJinglePlay(0x7B);
                CharLoseVoicePlay(flow->player[0]->charNo, flow->player[1]->charNo, flow->player[2]->charNo, flow->player[3]->charNo);
            } else {
                flow->gameMesId = GameMesCreate(GAMEMES_MES_MG_WINNER, GAMEMES_MG_TYPE_WIN, flow->winChar[0], flow->winChar[1], flow->winChar[2], flow->winChar[3]);
                if(flow->winType == 0) {
                    HuAudJinglePlay(0x79);
                } else if(flow->winType == 1) {
                    HuAudJinglePlay(0x79);
                }
                for(j=0; j<M506_PLAYER_MAX; j++) {
                    if(flow->winF[j] == 0 && _CheckFlag(FLAG_MG_PRACTICE) == 0) {
                        GwPlayer[j].mgCoinBonus = 10;
                    }
                }
            }
            flow->mode = 3;
            break;
        }
        
        case 3:
        {
            OMOBJ *obj;
            int i;
            for(i=0; i<M506_PLAYER_MAX; i++) {
                obj = M506PlayerObj[i];
                switch(flow->winMotF[i]) {
                    case 1:
                        break;
                    
                    case 0:
                        Hu3DMotionSpeedSet(obj->mdlId[0], 1);
                        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[flow->winMotNo[i]], 0, 4, 0);
                        flow->winMotF[i]++;
                        break;
                }
            }
            FlowTime += 1;
            if(GameMesStatGet(flow->gameMesId) == 0) {
                flow->mode = 0;
                return TRUE;
            }
            break;
        }
    }
    return FALSE;
}

#define ScorePosRow ((M506_SCORE_POS (*)[3])ScorePos)

static void M506ScoreCreate(M506_FLOW *flow)
{
    int i;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        flow->scoreDispF[i] = 0;
        flow->scoreId[i] = MgScoreCreate(MGCONST_ANM_scoreBlue, MGCONST_ANM_unitBlueSmall, FALSE);
        MgScoreMaxDigitSet(flow->scoreId[i], 3);
        MgScoreScaleSet(flow->scoreId[i], 1, 1);
        MgScoreValueSet(flow->scoreId[i], 0);
        MgScorePosSet(flow->scoreId[i], (ScorePosRow[i][0].x-20.0f)-8.0f, 12.0f+ScorePosRow[i][0].y);
        MgScoreZRotSet(flow->scoreId[i], 0);
        MgScoreTPLvlSet(flow->scoreId[i], 1);
        MgScoreColorSet(flow->scoreId[i], 255, 255, 255);
        MgScoreDigitWidthSet(flow->scoreId[i], 18);
        MgScorePriSet(flow->scoreId[i], 0x100);
        MgScoreDispOff(flow->scoreId[i]);
        HuSprBankSet(flow->scoreId[i]->grpId, 5, 1);
    }
}

static void M506ScoreDispUpdate(M506_FLOW *flow)
{
    int i;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(flow->scoreDispF[i] == 0) {
            MgScoreDispOff(flow->scoreId[i]);
        } else if(flow->scoreDispF[i] == 1) {
            MgScoreValueSet(flow->scoreId[i], flow->score[i]*3);
            MgScoreDispOn(flow->scoreId[i]);
        }
    }
}

static void M506ScoreKill(M506_FLOW *flow)
{
    int i;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(flow->scoreId[i]) {
            MgScoreKill(flow->scoreId[i]);
        }
    }
}

static void M506MameShadowOff(M506_FLOW *flow)
{
    Hu3DModelAttrSet(flow->modelWork->mameShadowMdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(flow->modelWork->mameShadowMdlId[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(flow->modelWork->mameShadowMdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(flow->modelWork->mameShadowMdlId[0], 0);
    Hu3DMotionSpeedSet(flow->modelWork->mameShadowMdlId[0], 0.5f);
    flow->shadowScrollY = 0;
    flow->shadowScrId = Hu3DTexScrollCreate(flow->modelWork->mameShadowMdlId[0], "I8m506sdw01");
    Hu3DTexScrollPosSet(flow->shadowScrId, 0, flow->shadowScrollY, 0);
    Hu3DModelAttrSet(flow->modelWork->glowShadowMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(flow->modelWork->glowShadowMdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(flow->modelWork->glowShadowMdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(flow->modelWork->glowShadowMdlId, 0);
    Hu3DMotionSpeedSet(flow->modelWork->glowShadowMdlId, 1);
}

static void M506MameShadowOn(M506_FLOW *flow)
{
    Hu3DModelAttrReset(flow->modelWork->mameShadowMdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(flow->modelWork->mameShadowMdlId[0], HU3D_MOTATTR_PAUSE);
}

static void M506MameShadowScrollOn(M506_FLOW *flow)
{
    Hu3DModelAttrReset(flow->modelWork->glowShadowMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(flow->modelWork->glowShadowMdlId, HU3D_MOTATTR_PAUSE);
}

static void M506MameShadowScrollExec(M506_FLOW *flow)
{
    flow->shadowScrollY += 0.0033333334f;
    if(flow->shadowScrollY > 0.4f) {
        flow->shadowScrollY = 0.4f;
    }
    Hu3DTexScrollPosSet(flow->shadowScrId, 0, flow->shadowScrollY, 0);
}

static void M506ParticleCreate(M506_FLOW *flow)
{
    ANIMDATA *anim;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    int i;
    
    anim = HuSprAnimRead(HuDataSelHeapReadNum(M506_ANM_cloud, HU_MEMNUM_OVL, HEAP_MODEL));
    flow->particleId = Hu3DParticleCreate(anim, 32);
    particle = Hu3DData[flow->particleId].hookData;
    Hu3DParticleBlendModeSet(flow->particleId, 1);
    Hu3DParticleHookSet(flow->particleId, M506ParticleUpdate);
    Hu3DModelLayerSet(flow->particleId, 6);
    Hu3DModelPosSet(flow->particleId, 0, 0, 0);
    Hu3DParticleColSet(flow->particleId, 128, 64, 32);
    data = particle->data;
    for(i=0; i<particle->maxCnt; i++, data++) {
        data->time = 0;
        data->scale = 0;
        data->color.a = 0;
    }
}

static void M506ParticleUpdate(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    float speed;
    float angle;
    int i;
    
    data = particleP->data;
    speed = 0;
    angle = 0;
    for(i=0; i<particleP->maxCnt; i++, data++) {
        switch(data->time) {
            case 0:
                break;
            
            case 1:
                data->parManId = frandmod(16);
                data->accel.x = 0;
                data->color.a = 0;
                data->color.r = 224;
                data->color.g = 128;
                data->color.b = 64;
                data->scale = 0;
                data->zRot = 0;
                data->pos.x = (((s32)frandmod(300)+1)/100.0f)-(((s32)frandmod(300)+1)/100.0f);
                data->pos.y = 10;
                data->pos.z = (((s32)frandmod(300)+1)/100.0f)-(((s32)frandmod(300)+1)/100.0f);
                speed = 0.25f;
                data->vel.x = (speed*cos(M_PI*angle/180.0))+(((s32)frandmod(20)+1)/100.0f)-(((s32)frandmod(20)+1)/100.0f);
                data->vel.y = (0.3f+(((s32)frandmod(10)+1)/100.0f))-(((s32)frandmod(10)+1)/100.0f);
                data->vel.z = (speed*sin(M_PI*angle/180.0))+(((s32)frandmod(20)+1)/100.0f)-(((s32)frandmod(20)+1)/100.0f);
                angle += 360.0f/particleP->maxCnt;
                data->time++;
            
            case 2:
                if(--data->parManId < 0) {
                    data->time++;
                }
                break;
            
            case 3:
            case 4:
                data->scale += 0.3f;
                data->pos.x += data->vel.x;
                data->pos.y += data->vel.y;
                data->pos.z += data->vel.z;
                if(data->time == 3) {
                    data->accel.x += 0.125f;
                    if(data->accel.x >= 1.0f) {
                        data->time++;
                        data->accel.x = 1;
                    }
                } else if(data->time == 4) {
                    data->accel.x -= 0.010416667f;
                    if(data->accel.x <= 0.0f) {
                        data->accel.x = 0;
                    }
                }
                data->color.a = 64.0f*data->accel.x;
                if(data->time == 4) {
                    if(data->accel.x <= 0.0f) {
                        data->time = 0;
                    }
                }
                break;
        }
    }
}

static void M506ParticleStart(M506_FLOW *flow)
{
    HU3DPARTICLE *particle = Hu3DData[flow->particleId].hookData;
    HU3DPARTICLEDATA *data = particle->data;
    int i;
    
    for(i=0; i<particle->maxCnt; i++, data++) {
        data->time = 1;
    }
}

static void M506ParticleKill(M506_FLOW *flow)
{
    Hu3DModelKill(flow->particleId);
}

static void M506RocketInit(M506_FLOW *flow)
{
    M506_ROCKET *rocket = &flow->rocket;
    
    rocket->pos.x = 600;
    rocket->pos.y = 11100;
    rocket->pos.z = -2500;
    rocket->rot.x = 0;
    rocket->rot.y = 0;
    rocket->rot.z = 90;
    if(flow->endF == 0) {
        rocket->speed = 5;
    } else if(flow->endF == 1) {
        rocket->speed = 7.5f;
    }
    rocket->mode = 0;
    rocket->startF = 0;
}

void M506RocketUpdate(void)
{
    int updateEnd = 0;
    M506_FLOW *flow = &M506Flow;
    M506_ROCKET *rocket = &flow->rocket;
    int i;
    M506_YCAMERA *camera;
    
    if(flow->endF == 0 && flow->modelWork->rocketCamBit == 0) {
        for(i=0; i<M506_PLAYER_MAX; i++) {
            if(flow->player[i]->newHeight == 30) {
                flow->modelWork->rocketCamBit |= M506CameraBit[i];
            }
        }
    }
    if(rocket->startF == 0) {
        if(flow->endF == 0) {
            for(i=0; i<M506_PLAYER_MAX; i++) {
                if(flow->player[i]->newHeight == 35) {
                    rocket->startF = 1;
                    rocket->camF = 1;
                    break;
                }
            }
        } else if(flow->endF == 1 && rocket->camF == 1) {
            for(i=0; i<M506_PLAYER_MAX; i++) {
                camera = &M506YCamera->camera[i];
                if(camera->pos.y >= 9900.0f) {
                    rocket->startF = 1;
                    break;
                }
            }
        }
    }
    switch(rocket->mode) {
        case 0:
            if(rocket->startF != 0) {
                rocket->mode++;
            }
            break;
        
        case 1:
            updateEnd = M506RocketModelUpdate(flow);
            if(updateEnd) {
                rocket->mode++;
            }
            break;
        
        case 2:
            break;
    }
}

static BOOL M506RocketModelUpdate(M506_FLOW *flow)
{
    HuVecF vec;
    Mtx mtx;
    M506_ROCKET *rocket = &flow->rocket;
    
    M506RocketMove(flow);
    vec.x = 0;
    vec.y = rocket->speed;
    vec.z = 0;
    M506MakeRotMtx(mtx, &rocket->rot);
    PSMTXMultVec(mtx, &vec, &vec);
    rocket->pos.x += vec.x;
    rocket->pos.y += vec.y;
    rocket->pos.z += vec.z;
    Hu3DModelPosSet(flow->modelWork->rocketMdlId, rocket->pos.x, rocket->pos.y, rocket->pos.z);
    Hu3DModelRotSet(flow->modelWork->rocketMdlId, rocket->rot.x, rocket->rot.y, rocket->rot.z);
    return FALSE;
}

static void M506RocketMove(M506_FLOW *flow)
{
    static float rotTbl[6] = { 0, 90, 15, 30, 10, 45 };
    M506_ROCKET *rocket = &flow->rocket;
    
    if(flow->endF == 0) {
        rocket->rot.x += (rotTbl[2]-rotTbl[0])/200.0f;
        rocket->rot.z += (rotTbl[3]-rotTbl[1])/200.0f;
        return;
    }
    if(flow->endF == 1) {
        rocket->rot.x += (rotTbl[4]-rotTbl[0])/200.0f;
        rocket->rot.z += (rotTbl[5]-rotTbl[1])/200.0f;
    }
}

static void M506StarfighterStart(M506_FLOW *flow)
{
    int i;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        M506_MOVE *move = &flow->starfighter[i];
        move->pos.x = 700;
        move->pos.y = 15300;
        move->pos.z = -2500;
        move->rot.x = -45;
        move->rot.y = 0;
        move->rot.z = 135;
        move->speed = 16;
        move->mode = 0;
        move->startF = 0;
        M506StarfighterModelUpdate(move, flow->modelWork->starfighterMdlId[i]);
        Hu3DModelAttrSet(flow->modelWork->starfighterMdlId[i], HU3D_ATTR_DISPOFF);
    }
}

void M506StarfighterUpdate(void)
{
    M506_FLOW *flow = &M506Flow;
    int i;
    M506_MOVE *move;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        move = &flow->starfighter[i];
        if(move->startF == 0 && flow->player[i]->newHeight == 50 && flow->player[i]->upJumpF == 0) {
            Hu3DModelAttrReset(flow->modelWork->starfighterMdlId[i], HU3D_ATTR_DISPOFF);
            move->startF = 1;
        }
        switch(move->mode) {
            case 0:
                if(move->startF != 0) {
                    move->mode++;
                }
                break;
            
            case 1:
                M506StarfighterModelUpdate(move, flow->modelWork->starfighterMdlId[i]);
                break;
        }
    }
}

static void M506StarfighterModelUpdate(M506_MOVE *move, HU3DMODELID mdlId)
{
    HuVecF vec;
    Mtx mtx;
    
    vec.x = 0;
    vec.y = move->speed;
    vec.z = 0;
    M506MakeRotMtx(mtx, &move->rot);
    PSMTXMultVec(mtx, &vec, &vec);
    move->pos.x += vec.x;
    move->pos.y += vec.y;
    move->pos.z += vec.z;
    Hu3DModelPosSet(mdlId, move->pos.x, move->pos.y, move->pos.z);
    Hu3DModelRotSet(mdlId, move->rot.x, move->rot.y, move->rot.z);
}

static void M506RecordCreate(M506_FLOW *flow)
{
    if(_CheckFlag(FLAG_INST_DECA) == 0) {
        flow->recordEspId = espEntry(M506_ANM_crown, 0, 0);
        espDispOff(flow->recordEspId);
        espPriSet(flow->recordEspId, 16);
        espPosSet(flow->recordEspId, 236, 420);
        espScaleSet(flow->recordEspId, 1, 1);
        espAttrSet(flow->recordEspId, 1);
        espDispOn(flow->recordEspId);
        flow->recordScoreId = MgScoreCreate(MGCONST_ANM_scoreTime, MGCONST_ANM_unitSmall, FALSE);
        MgScoreMaxDigitSet(flow->recordScoreId, 3);
        MgScoreScaleSet(flow->recordScoreId, 1, 1);
        MgScoreValueSet(flow->recordScoreId, 0);
        MgScorePosSet(flow->recordScoreId, 258, 420);
        MgScoreZRotSet(flow->recordScoreId, 0);
        MgScoreTPLvlSet(flow->recordScoreId, 1);
        MgScoreColorSet(flow->recordScoreId, 66, 255, 122);
        MgScoreDigitWidthSet(flow->recordScoreId, 16);
        MgScoreDispOn(flow->recordScoreId);
        flow->recordWinId = MgScoreWinCreate(144, 40);
        MgScoreWinColorSet(flow->recordWinId, 0, 0, 0);
        MgScoreWinTPLvlSet(flow->recordWinId, 0.7f);
        MgScoreWinPosSet(flow->recordWinId, 288, 420);
        MgScoreWinDispSet(flow->recordWinId, TRUE);
    }
}

static void M506RecordSet(M506_FLOW *flow)
{
    if(_CheckFlag(FLAG_INST_DECA) == 0) {
        MgScoreValueSet(flow->recordScoreId, flow->work->recordVal);
    }
}

static void M506RecordKill(M506_FLOW *flow)
{
    if(_CheckFlag(FLAG_INST_DECA) == 0) {
        espKill(flow->recordEspId);
        if(flow->recordScoreId) {
            MgScoreKill(flow->recordScoreId);
        }
    }
}

static float recordScale = 1.0f;

static void M506RecordBlink(M506_FLOW *flow)
{
    if(_CheckFlag(FLAG_INST_DECA) == 0 && flow->bestScore > flow->recordScore) {
        if(RecordInitF == 0) {
            recordScale += 0.02f;
            if(recordScale >= 1.2f) {
                recordScale = 1.2f;
                RecordInitF = 1;
            }
        } else if(RecordInitF == 1) {
            recordScale -= 0.04f;
            if(recordScale <= 1.0f) {
                recordScale = 1.0f;
                RecordInitF = 0;
            }
        }
        espScaleSet(flow->recordEspId, recordScale, recordScale);
        MgScoreDigitScaleSet(flow->recordScoreId, recordScale, recordScale);
    }
}

static void M506RecordBlinkInit(M506_FLOW *flow)
{
    if(_CheckFlag(FLAG_INST_DECA) == 0) {
        RecordInitF = 0;
        recordScale = 1;
    }
}

void fn_1_9EC4(void)
{
}

void fn_1_9EC8(void)
{
}

void fn_1_9ECC(void)
{
}

void M506Debug(char *fmt, ...)
{
}


void M506YCameraInit(void)
{
    int i;
    M506_YCAMERA *camera;
    
    M506YCamera = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M506_YCAMERA_WORK), HU_MEMNUM_OVL);
    if(M506YCamera == NULL) {
        OSReport("M506YCameraInit Error...\n");
        return;
    }
    for(i=0; i<M506_PLAYER_MAX; i++) {
        camera = &M506YCamera->camera[i];
        camera->bit = M506CameraBit[i];
        Hu3DCameraCreate(camera->bit);
        camera->center.x = 0;
        camera->center.y = 0;
        camera->center.z = 0;
        camera->target.x = 0;
        camera->target.y = 0;
        camera->target.z = 0;
        camera->hvr.x = 90;
        camera->hvr.y = 0;
        camera->hvr.z = 2000;
        camera->unk4C = 0;
        camera->pos.x = 0;
        camera->pos.y = 300;
        camera->pos.z = 0;
        camera->fov = 30;
    }
    M506YCamera->splitTime = 1;
    M506YCamera->unk1D4 = FALSE;
    M506YCameraSplitCreate();
    M506YCameraUpdate();
    M506YCameraProjUpdate();
}

void M506YCameraClose(void)
{
    M506_FLOW *flow = &M506Flow;
    int i;
    
#ifndef TARGET_PC
    HuMemDirectFree(M506YCamera);
#endif
    for(i=0; i<M506_PLAYER_MAX; i++) {
        if(flow->scoreId[i]) {
            MgScoreKill(flow->scoreId[i]);
        }
    }
    M506YCameraSplitKill();
#ifdef TARGET_PC /* after its last use */
    HuMemDirectFree(M506YCamera);
#endif
    if(_CheckFlag(FLAG_INST_DECA) == 0) {
        espKill(flow->recordEspId);
        if(flow->recordScoreId) {
            MgScoreKill(flow->recordScoreId);
        }
    }
    Hu3DModelKill(flow->particleId);
    if(flow->gameMesId >= 0) {
        GameMesKill(flow->gameMesId);
    }
}

void fn_1_A1C4(void)
{
}

static HuVecF up_800 = { 0, 1, 0 };
static HuVecF forward_800 = { 0, 0, 1 };

void M506YCameraUpdate(void)
{
    int i;
    M506_YCAMERA *camera;
    float up;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        camera = &M506YCamera->camera[i];
        camera->target.x = camera->pos.x;
        camera->target.y = camera->pos.y;
        camera->target.z = camera->pos.z;
        camera->center.x = camera->target.x+(camera->hvr.z*cos(M_PI*camera->hvr.y/180.0)*cos(M_PI*camera->hvr.x/180.0));
        camera->center.y = camera->target.y+(camera->hvr.z*sin(M_PI*camera->hvr.y/180.0));
        camera->center.z = camera->target.z+(camera->hvr.z*cos(M_PI*camera->hvr.y/180.0)*sin(M_PI*camera->hvr.x/180.0));
        PSVECSubtract(&camera->target, &camera->center, &camera->dir);
        PSVECNormalize(&camera->dir, &camera->dir);
        PSVECCrossProduct(&up_800, &camera->dir, &camera->upDir);
        PSVECNormalize(&camera->upDir, &camera->upDir);
        PSVECCrossProduct(&camera->dir, &camera->upDir, &camera->up);
        PSVECNormalize(&camera->up, &camera->up);
        Hu3DCameraPosSet(camera->bit, camera->center.x, camera->center.y, camera->center.z, camera->up.x, camera->up.y, camera->up.z, camera->target.x, camera->target.y, camera->target.z);
    }
}

static void M506YCameraProjUpdate(void)
{
    int i;
    M506_YCAMERA *camera;
    
    M506YCameraViewUpdate();
    for(i=0; i<M506_PLAYER_MAX; i++) {
        camera = &M506YCamera->camera[i];
        Hu3DCameraPerspectiveSet(camera->bit, camera->fov, 20, 30000, camera->aspect);
        Hu3DCameraViewportSet(camera->bit, camera->viewportX, 0, camera->viewportW, 480, 0, 1);
        Hu3DCameraScissorSet(camera->bit, camera->scissorX, 0, camera->scissorW, 480);
    }
}

static void M506YCameraViewUpdate(void)
{
    float time;
    float tmp;
    M506_YCAMERA *camera;
    int scissorX;
    
    time = M506YCamera->splitTime;
    camera = &M506YCamera->camera[0];
    camera->aspect = (151.0f+(425.0f*(1.0f-time)))/480.0f;
    camera->viewportX = 0;
    camera->viewportW = 160.0f+(480.0f*(1.0f-time));
    if(time < 0.33333334f) {
        camera->scissorX = 0;
        camera->scissorW = (s32)camera->viewportW-2.0f;
    } else if(time < 1.0f) {
        camera->scissorX = 0;
        camera->scissorW = camera->viewportW-2.0f;
    } else {
        camera->scissorX = 0;
        camera->scissorW = camera->viewportW;
    }
    camera = &M506YCamera->camera[1];
    camera->aspect = 0.28541666f;
    camera->viewportX = 160;
    camera->viewportW = 160;
    if(time < 1.0f) {
        tmp = 160.0f*((time-0.6666667f)/0.33333334f);
        camera->scissorX = 160.0f+(160.0f-tmp);
        camera->scissorW = tmp;
    } else {
        camera->scissorX = 161;
        camera->scissorW = 158;
    }
    camera = &M506YCamera->camera[2];
    camera->aspect = 0.28541666f;
    camera->viewportX = 320;
    camera->viewportW = 160;
    if(time < 0.6666667f) {
        tmp = 160.0f*((time-0.33333334f)/0.33333334f);
        camera->scissorX = 320.0f+(160.0f-tmp);
        camera->scissorW = tmp;
    } else {
        camera->scissorX = 321;
        camera->scissorW = 158;
    }
    camera = &M506YCamera->camera[3];
    camera->aspect = 0.31458333f;
    camera->viewportX = 480;
    camera->viewportW = 160;
    if(time < 0.33333334f) {
        scissorX = 160.0f*(time/0.33333334f);
        camera->scissorX = 640-scissorX;
        camera->scissorW = 640.0f-camera->scissorX;
        return;
    }
    camera->scissorX = 481;
    camera->scissorW = 159;
}

static void M506YCameraSplitCreate(void)
{
    float posTbl[3] = { 144, 288, 432 };
    int i;
    
    for(i=0; i<3; i++) {
        M506YCamera->splitSprId[i] = espEntry(M506_ANM_split, 0, 0);
        espDispOff(M506YCamera->splitSprId[i]);
        espPriSet(M506YCamera->splitSprId[i], 258);
        espPosSet(M506YCamera->splitSprId[i], 0, 240);
        espPosSet(M506YCamera->splitSprId[i], posTbl[i], 240);
        espScaleSet(M506YCamera->splitSprId[i], 0.6f, 1);
        espAttrSet(M506YCamera->splitSprId[i], 1);
    }
}

static void M506YCameraSplitKill(void)
{
    int i;
    
    for(i=0; i<3; i++) {
        espKill(M506YCamera->splitSprId[i]);
    }
}

void fn_1_AAE0(void)
{
}

void M506YLightInit(void)
{
    Hu3DLighInit();
    M506YLight = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M506_YLIGHT), HU_MEMNUM_OVL);
    if(M506YLight == NULL) {
        OSReport("M506YLightInit Error...\n");
        return;
    }
    M506YLight->hvr.x = 60;
    M506YLight->hvr.y = 50;
    M506YLight->hvr.z = 1000;
    M506YLight->unk10.x = 0;
    M506YLight->unk10.y = 0;
    M506YLight->unk10.z = 0;
    M506YLight->color.r = 232;
    M506YLight->color.g = 232;
    M506YLight->color.b = 232;
    M506YLight->color.a = 255;
    M506YLight->target.x = 0;
    M506YLight->target.y = 20000;
    M506YLight->target.z = -1000;
    M506YLight->center.x = 0;
    M506YLight->center.y = 0;
    M506YLight->center.z = 0;
    M506YLight->pos = M506YLight->target;
    PSVECSubtract(&M506YLight->center, &M506YLight->target, &M506YLight->dir);
    M506YLight->lightId = Hu3DGLightCreateV(&M506YLight->pos, &M506YLight->dir, &M506YLight->color);
    M506YLightUpdate();
    Hu3DGLightStaticSet(M506YLight->lightId, TRUE);
    Hu3DGLightInfinitytSet(M506YLight->lightId);
}

void M506YLightClose(void)
{
    HuMemDirectFree(M506YLight);
}

static void M506YLightUpdate(void)
{
    M506YLight->center.x = M506YLight->unk10.x;
    M506YLight->center.y = M506YLight->unk10.y;
    M506YLight->center.z = M506YLight->unk10.z;
    M506YLight->target.x = M506YLight->center.x+(M506YLight->hvr.z*cos(M_PI*M506YLight->hvr.y/180.0)*cos(M_PI*M506YLight->hvr.x/180.0));
    M506YLight->target.y = M506YLight->center.y+(M506YLight->hvr.z*sin(M_PI*M506YLight->hvr.y/180.0));
    M506YLight->target.z = M506YLight->center.z+(M506YLight->hvr.z*cos(M_PI*M506YLight->hvr.y/180.0)*sin(M_PI*M506YLight->hvr.x/180.0));
    M506YLight->pos = M506YLight->target;
    PSVECSubtract(&M506YLight->center, &M506YLight->target, &M506YLight->dir);
    PSVECNormalize(&M506YLight->dir, &M506YLight->dir);
    Hu3DGLightPosSetV(M506YLight->lightId, &M506YLight->pos, &M506YLight->dir);
    Hu3DGLightColorSet(M506YLight->lightId, M506YLight->color.r, M506YLight->color.g, M506YLight->color.b, M506YLight->color.a);
}

void M506YShadowInit(void)
{
    int i;
    M506_YSHADOW *shadow;
    
    M506YShadow = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M506_YSHADOW_WORK), HU_MEMNUM_OVL);
    if(M506YShadow == NULL) {
        OSReport("M506YShadowInit Error...\n");
        return;
    }
    Hu3DShadowMultiCreate(30, 20, 30000, M506CameraBit[3]|(M506CameraBit[2]|(M506CameraBit[0]|M506CameraBit[1])));
    for(i=0; i<M506_PLAYER_MAX; i++) {
        shadow = &M506YShadow->shadow[i];
        shadow->bit = M506CameraBit[i];
        shadow->tpLvl = 0.3f;
        shadow->hvr.x = -70;
        shadow->hvr.y = 50;
        shadow->hvr.z = 2000;
        shadow->center.x = 0;
        shadow->center.y = 0;
        shadow->center.z = 0;
    }
    M506YShadowPosUpdate();
}

void M506YShadowClose(void)
{
    HuMemDirectFree(M506YShadow);
}

static HuVecF up_1000 = { 0, 1, 0 };
static HuVecF forward_1000 = { 0, 0, 1 };

static void M506YShadowPosUpdate(void)
{
    int i;
    M506_YSHADOW *shadow;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        shadow = &M506YShadow->shadow[i];
        shadow->target.x = shadow->center.x;
        shadow->target.y = shadow->center.y;
        shadow->target.z = shadow->center.z;
        shadow->pos.x = shadow->target.x+(shadow->hvr.z*cos(M_PI*shadow->hvr.y/180.0)*cos(M_PI*shadow->hvr.x/180.0));
        shadow->pos.y = shadow->target.y+(shadow->hvr.z*sin(M_PI*shadow->hvr.y/180.0));
        shadow->pos.z = shadow->target.z+(shadow->hvr.z*cos(M_PI*shadow->hvr.y/180.0)*sin(M_PI*shadow->hvr.x/180.0));
        PSVECSubtract(&shadow->target, &shadow->pos, &shadow->forward);
        PSVECNormalize(&shadow->forward, &shadow->forward);
        PSVECCrossProduct(&up_1000, &shadow->forward, &shadow->upDir);
        PSVECNormalize(&shadow->upDir, &shadow->upDir);
        PSVECCrossProduct(&shadow->forward, &shadow->upDir, &shadow->up);
        PSVECNormalize(&shadow->up, &shadow->up);
        Hu3DShadowMultiTPLvlSet(shadow->tpLvl, shadow->bit);
        Hu3DShadowMultiPosSet(&shadow->pos, &shadow->up, &shadow->target, shadow->bit);
    }
}

void M506YShadowUpdate(void)
{
    M506_YSHADOW *shadow;
    int i;
    M506_YSHADOW *shadowTmp;
    int j;
    
    for(i=0; i<M506_PLAYER_MAX; i++) {
        shadowTmp = &M506YShadow->shadow[i];
        shadowTmp->center.x = M506PlayerObj[i]->trans.x;
        shadowTmp->center.y = M506PlayerObj[i]->trans.y;
        shadowTmp->center.z = M506PlayerObj[i]->trans.z;
    }
    for(j=0; j<M506_PLAYER_MAX; j++) {
        shadow = &M506YShadow->shadow[j];
        shadow->target.x = shadow->center.x;
        shadow->target.y = shadow->center.y;
        shadow->target.z = shadow->center.z;
        shadow->pos.x = shadow->target.x+(shadow->hvr.z*cos(M_PI*shadow->hvr.y/180.0)*cos(M_PI*shadow->hvr.x/180.0));
        shadow->pos.y = shadow->target.y+(shadow->hvr.z*sin(M_PI*shadow->hvr.y/180.0));
        shadow->pos.z = shadow->target.z+(shadow->hvr.z*cos(M_PI*shadow->hvr.y/180.0)*sin(M_PI*shadow->hvr.x/180.0));
        PSVECSubtract(&shadow->target, &shadow->pos, &shadow->forward);
        PSVECNormalize(&shadow->forward, &shadow->forward);
        PSVECCrossProduct(&up_1000, &shadow->forward, &shadow->upDir);
        PSVECNormalize(&shadow->upDir, &shadow->upDir);
        PSVECCrossProduct(&shadow->forward, &shadow->upDir, &shadow->up);
        PSVECNormalize(&shadow->up, &shadow->up);
        Hu3DShadowMultiTPLvlSet(shadow->tpLvl, shadow->bit);
        Hu3DShadowMultiPosSet(&shadow->pos, &shadow->up, &shadow->target, shadow->bit);
    }
}

static void M506YCameraViewSet(int camNo, int viewNo)
{
    M506_CAMERA_VIEW *view = &YCameraView[viewNo];
    float *cur = view->cur;
    M506_YCAMERA *camera = &M506YCamera->camera[camNo];
    int i;
    M506_YCAMERA *loopCam;
    
    camera->hvr.x = cur[0];
    camera->hvr.y = cur[1];
    camera->hvr.z = cur[2];
    camera->pos.x = cur[3];
    camera->pos.y = cur[4];
    camera->pos.z = cur[5];
    for(i=0; i<M506_PLAYER_MAX; i++) {
        loopCam = &M506YCamera->camera[i];
        loopCam->target.x = loopCam->pos.x;
        loopCam->target.y = loopCam->pos.y;
        loopCam->target.z = loopCam->pos.z;
        loopCam->center.x = loopCam->target.x+(loopCam->hvr.z*cos(M_PI*loopCam->hvr.y/180.0)*cos(M_PI*loopCam->hvr.x/180.0));
        loopCam->center.y = loopCam->target.y+(loopCam->hvr.z*sin(M_PI*loopCam->hvr.y/180.0));
        loopCam->center.z = loopCam->target.z+(loopCam->hvr.z*cos(M_PI*loopCam->hvr.y/180.0)*sin(M_PI*loopCam->hvr.x/180.0));
        PSVECSubtract(&loopCam->target, &loopCam->center, &loopCam->dir);
        PSVECNormalize(&loopCam->dir, &loopCam->dir);
        PSVECCrossProduct(&up_800, &loopCam->dir, &loopCam->upDir);
        PSVECNormalize(&loopCam->upDir, &loopCam->upDir);
        PSVECCrossProduct(&loopCam->dir, &loopCam->upDir, &loopCam->up);
        PSVECNormalize(&loopCam->up, &loopCam->up);
        Hu3DCameraPosSet(loopCam->bit, loopCam->center.x, loopCam->center.y, loopCam->center.z, loopCam->up.x, loopCam->up.y, loopCam->up.z, loopCam->target.x, loopCam->target.y, loopCam->target.z);
    }
}

static BOOL M506YCameraViewLerp(int camNo, int viewNo)
{
    M506_CAMERA_VIEW *view = &YCameraView[viewNo];
    float *cur = view->cur;
    float *target = view->target;
    M506_YCAMERA *camera = &M506YCamera->camera[camNo];
    float time;
    BOOL moving = FALSE;
    int i;
    M506_YCAMERA *loopCam;
    
    time = view->time;
    moving += M506PointLerp(&camera->hvr.x, cur[0], target[0], time);
    moving += M506PointLerp(&camera->hvr.y, cur[1], target[1], time);
    moving += M506PointLerp(&camera->hvr.z, cur[2], target[2], time);
    moving += M506PointLerp(&camera->pos.x, cur[3], target[3], time);
    moving += M506PointLerp(&camera->pos.y, cur[4], target[4], time);
    moving += M506PointLerp(&camera->pos.z, cur[5], target[5], time);
    for(i=0; i<M506_PLAYER_MAX; i++) {
        loopCam = &M506YCamera->camera[i];
        loopCam->target.x = loopCam->pos.x;
        loopCam->target.y = loopCam->pos.y;
        loopCam->target.z = loopCam->pos.z;
        loopCam->center.x = loopCam->target.x+(loopCam->hvr.z*cos(M_PI*loopCam->hvr.y/180.0)*cos(M_PI*loopCam->hvr.x/180.0));
        loopCam->center.y = loopCam->target.y+(loopCam->hvr.z*sin(M_PI*loopCam->hvr.y/180.0));
        loopCam->center.z = loopCam->target.z+(loopCam->hvr.z*cos(M_PI*loopCam->hvr.y/180.0)*sin(M_PI*loopCam->hvr.x/180.0));
        PSVECSubtract(&loopCam->target, &loopCam->center, &loopCam->dir);
        PSVECNormalize(&loopCam->dir, &loopCam->dir);
        PSVECCrossProduct(&up_800, &loopCam->dir, &loopCam->upDir);
        PSVECNormalize(&loopCam->upDir, &loopCam->upDir);
        PSVECCrossProduct(&loopCam->dir, &loopCam->upDir, &loopCam->up);
        PSVECNormalize(&loopCam->up, &loopCam->up);
        Hu3DCameraPosSet(loopCam->bit, loopCam->center.x, loopCam->center.y, loopCam->center.z, loopCam->up.x, loopCam->up.y, loopCam->up.z, loopCam->target.x, loopCam->target.y, loopCam->target.z);
    }
    return moving;
}

static BOOL M506PointLerp(float *value, float start, float target, float div)
{
    if(*value != target) {
        *value += (target-start)/div;
        if((start > target && *value < target) || (start < target && *value > target)) {
            *value = target;
            return FALSE;
        }
    } else {
        return FALSE;
    }
    return TRUE;
}

static void M506MakeRotMtx(Mtx mtx, HuVecF *rot)
{
    Mtx mtxX, mtxY, mtxZ;
    
    PSMTXRotRad(mtxX, 'X', 0.017453292f*rot->x);
    PSMTXRotRad(mtxY, 'Y', 0.017453292f*rot->y);
    PSMTXRotRad(mtxZ, 'Z', 0.017453292f*rot->z);
    PSMTXConcat(mtxZ, mtxX, mtx);
    PSMTXConcat(mtx, mtxY, mtx);
}

static void M506SeedUpdate(void)
{
    M506_FLOW *flow = &M506Flow;
    float fall = 0;
    HU3DPARTICLEDATA *data;
    HU3DPARTICLE *particle;
    int i;
    
    while(1) {
        switch(flow->seedMode) {
            case 0:
                break;
            
            case 1:
                SeedInitF = FALSE;
                flow->seedMode = 2;
                break;
            
            case 2:
                flow->seedSpeed += 0.016666668f;
                fall = 3.0f*flow->seedSpeed;
                flow->seedY -= fall;
                flow->seedRot += 2.1f;
                if(SeedInitF == FALSE && flow->seedY < 93.5f) {
                    particle = Hu3DData[flow->particleId].hookData;
                    data = particle->data;
                    for(i=0; i<particle->maxCnt; i++, data++) {
                        data->time = 1;
                    }
                    SeedInitF = TRUE;
                }
                if(flow->seedY < 13.5f) {
                    flow->seedY = 13.5f;
                    SeedInitF = FALSE;
                    flow->seedMode = 3;
                }
                Hu3DModelPosSet(flow->modelWork->seedMdlId, 0, flow->seedY, 0);
                Hu3DModelRotSet(flow->modelWork->seedMdlId, flow->seedRot, flow->seedRot, 0);
                break;
            
            case 3:
                break;
        }
        HuPrcVSleep();
    }
}


// The real math.h instantiates sqrtf's weak statics here, which the original link
// keeps only in m506.c, so use a minimal declaration set to keep this unit's rodata identical.
#define _MATH_H
#define M_PI 3.141592653589793

// TODO(shared header): game/audio.h declares HuAudFXPanning as void (int, s16); the original
// code was compiled against int (int, int), so rename the header's declaration here.
#define HuAudFXPanning HuAudFXPanning_hdr
#include "REL/m506Dll.h"

#include "game/frand.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/pad.h"
#include "game/memory.h"
#undef HuAudFXPanning
int HuAudFXPanning(int seNo, int pan);

#define M506_MODE_JUMP 0
#define M506_MODE_JUMP_UP 1
#define M506_MODE_JUMP_SIDE 2
#define M506_MODE_FALL 3
#define M506_MODE_NONE 4

#define M506_PLAYER_MOT_MAX 7

typedef struct M506ComDelay_s {
    s16 delayMin; //0x00
    s16 delayMax; //0x02
    s16 moveChance; //0x04
    s16 chanceMin; //0x06
    s16 chanceMax; //0x08
} M506_COM_DELAY;

typedef struct M506MotShift_s {
    float mot; //0x00
    float start; //0x04
    float end; //0x08
} M506_MOT_SHIFT;

BOOL M506PlayerModeNormalJump(OMOBJ *obj);
BOOL M506PlayerModeUpJump(OMOBJ *obj);
BOOL M506PlayerModeSideJump(OMOBJ *obj);
BOOL M506PlayerModeFall(OMOBJ *obj);
BOOL M506PlayerInputRead(OMOBJ *obj);
s16 M506ComInputDelayGet(OMOBJ *obj);
s16 M506ComInputCheck(OMOBJ *obj);
void M506PlayerMotionSet(OMOBJ *obj, int motNo);

static s16 PlayerModeNoTbl[M506_PLAYER_MAX] = { 0, 0, 0, 0 };

static unsigned int PlayerMotionTbl[13][M506_PLAYER_MOT_MAX] = {
    { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C002B, 0x008C0006, 0x008C0007, 0x008C000D },
    { 0x00330000, 0x00330003, 0x00330004, 0x0033002B, 0x00330006, 0x00330007, 0x0033000D },
    { 0x00B70000, 0x00B70003, 0x00B70004, 0x00B7002B, 0x00B70006, 0x00B70031, 0x00B7000D },
    { 0x00ED0000, 0x00ED0003, 0x00ED0004, 0x00ED002B, 0x00ED0006, 0x00ED0007, 0x00ED000D },
    { 0x00E60000, 0x00E60003, 0x00E60004, 0x00E6002B, 0x00E60006, 0x00E60007, 0x00E6000D },
    { 0x00170000, 0x00170003, 0x00170004, 0x0017002B, 0x00170006, 0x00170007, 0x0017000D },
    { 0x00E00000, 0x00E00003, 0x00E00004, 0x00E0002B, 0x00E00006, 0x00E00007, 0x00E0000D },
    { 0x002D0000, 0x002D0003, 0x002D0004, 0x002D002B, 0x002D0006, 0x002D0007, 0x002D000D },
    { 0x00C90000, 0x00C90003, 0x00C90004, 0x00C9002B, 0x00C90006, 0x00C90007, 0x00C9000D },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B0002B, 0x00B00006, 0x00B00007, 0x00B0000D },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B0002B, 0x00B00006, 0x00B00007, 0x00B0000D },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B0002B, 0x00B00006, 0x00B00007, 0x00B0000D },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B0002B, 0x00B00006, 0x00B00007, 0x00B0000D }
};

static M506_COM_DELAY ComMaxDelayTbl[4] = {
    { 0x28, 0x34, 0x19, 8, 0x28 },
    { 0xF, 0x1C, 0x4B, 7, 0xF },
    { 6, 0xF, 0x55, 4, 7 },
    { 4, 9, 0x5A, 2, 6 }
};

static int FallStartFXTbl[M506_PLAYER_MAX] = { 0x66F, 0x670, 0x671, 0x672 };
static int FallEndFXTbl[M506_PLAYER_MAX] = { 0x673, 0x674, 0x675, 0x676 };

static int CharFallFXTbl[13] = {
    0x1F9, 0x1E5, 0x25D, 0x2AD, 0x285, 0x1BD, 0x299,
    0x1D1, 0x271, 0x235, 0x249, 0x221, 0x20D
};

static int PlayerPanTbl[M506_PLAYER_MAX] = { 0x28, 0x38, 0x48, 0x58 };

static BOOL (*PlayerModeTbl[4])(OMOBJ *obj) = {
    M506PlayerModeNormalJump,
    M506PlayerModeUpJump,
    M506PlayerModeSideJump,
    M506PlayerModeFall
};

#ifdef TARGET_PC
static float MotSpeedTbl[11] = { 1, 0.75f, 1, 1, 1, 1, 1, 1, 1, 1, 0 }; /* motion 10 is asked for too and found the 0 of the next table */
#else
static float MotSpeedTbl[10] = { 1, 0.75f, 1, 1, 1, 1, 1, 1, 1, 1 };
#endif

static M506_MOT_SHIFT MotShiftTbl[4] = {
    { 0, 0, 3 },
    { 3, 0, 5 },
    { 1, 0, 8 },
    { 2, 0, 12 }
};

static float JumpUpSpeedTbl[15] = {
    38, 36, 34, 32, 30, 28, 26, 24, 22, 20, 18, 16, 14, 12, 10
};

static float JumpDownSpeedTbl[8] = { 0, -2, -4, -6, -9, -11, -13, -15 };
static float BounceUpSpeedTbl[7] = { 20, 18, 16, 14, 12, 10, 8 };
static float BounceDownSpeedTbl[8] = { 0, -8, -10, -12, -14, -16, -18, -20 };

static int CharFallSeNo[M506_PLAYER_MAX];
static int FallEndSeNo[M506_PLAYER_MAX];
static int FallStartSeNo[M506_PLAYER_MAX];

void M506PlayerCreate(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    s16 i;
    
    player = obj->data;
    memset(player, 0, sizeof(M506_PLAYER_WORK));
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->playerType = GwPlayerConf[player->no].type;
    player->comDif = GwPlayerConf[player->no].dif;
    player->unkC = player->unk10 = 0;
    player->newHeight = player->height = 0;
    player->motId = 0;
    player->curDir = -1;
    player->upJumpF = 0;
    player->comMoveChance = 0;
    player->comMoveChanceMax = ComMaxDelayTbl[player->comDif].chanceMin+frandmod(ComMaxDelayTbl[player->comDif].chanceMax-ComMaxDelayTbl[player->comDif].chanceMin);
    player->comMoveChanceMax = player->comMoveChanceMax*45+15;
    player->pos.x = -64.5f;
    player->pos.y = 0;
    player->pos.z = 179;
    PlayerModeNoTbl[player->no] = M506_MODE_NONE;
    if(player->no == 0) {
        obj->mdlId[0] = CharModelCreate(player->charNo, 4);
    } else {
        obj->mdlId[0] = CharModelCreate(player->charNo, 8);
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharModelStepFxSet(player->charNo, 1);
    for(i=0; i<M506_PLAYER_MOT_MAX; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, PlayerMotionTbl[player->charNo][i]);
    }
    CharMotionUpdateSet(player->charNo, 0x8C0004, 0);
    CharMotionVoiceOnSet(player->charNo, 0x2B, 0);
    CharMotionSet(player->charNo, obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(obj->mdlId[0], 5);
    Hu3DModelCameraSet(obj->mdlId[0], M506CameraBit[player->no]);
    CharEffectLayerSet(6);
    CharMotionDataClose(player->charNo);
    CharModelVoicePanSet(player->charNo, PlayerPanTbl[player->no]);
    obj->objFunc = M506PlayerUpdate;
}

void M506PlayerUpdate(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    u32 *mode;
    
    player = obj->data;
    mode = &M506MainObj->work[3];
    switch(*mode) {
        case 2:
            if(PlayerModeNoTbl[player->no] == M506_MODE_NONE) {
                M506PlayerInputRead(obj);
                if(PlayerModeNoTbl[player->no] != M506_MODE_NONE) {
                    PlayerModeTbl[PlayerModeNoTbl[player->no]](obj);
                }
            } else {
                PlayerModeTbl[PlayerModeNoTbl[player->no]](obj);
            }
            break;
        
        case 0:
            break;
        
        case 1:
            break;
        
        case 5:
            break;
        
        case 3:
        case 4:
            if(PlayerModeNoTbl[player->no] != M506_MODE_NONE) {
                PlayerModeTbl[PlayerModeNoTbl[player->no]](obj);
            }
            break;
        
        default:
            break;
    }
}

void M506PlayerMotionSet(OMOBJ *obj, int motNo)
{
    M506_PLAYER_WORK *player = obj->data;
    u32 attr = HU3D_MOTATTR_NONE;
    
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(obj->mdlId[0], MotSpeedTbl[motNo]);
    player->motId = motNo;
    switch(motNo) {
        case 0:
        case 3:
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
        case 2:
        case 4:
        case 5:
            Hu3DMotionSet(obj->mdlId[0], obj->mtnId[motNo]);
            break;
        
        case 7:
            attr = HU3D_MOTATTR_NONE;
        case 8:
            M506ObjShadowMapReset(player->no, player->newHeight, player->height);
        case 9:
        case 10:
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[(int)MotShiftTbl[motNo-7].mot], MotShiftTbl[motNo-7].start, MotShiftTbl[motNo-7].end, attr);
            break;
    }
}

BOOL M506PlayerMotionEndCheck(OMOBJ *obj)
{
    M506_PLAYER_WORK *player = obj->data;
    BOOL ret = FALSE;
    
    if(player->motId < 7) {
        player->motTime = Hu3DMotionTimeGet(obj->mdlId[0]);
    } else {
        player->motTime = Hu3DMotionShiftTimeGet(obj->mdlId[0]);
    }
    if(player->motTime >= player->motMaxTime) {
        ret = TRUE;
    }
    return ret;
}

BOOL M506PlayerInputRead(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    M506_WORK *work;
    M506_WORK *temp;
    s16 inputF;
    s16 i;
    int ret;
    
    player = obj->data;
    temp = M506MainObj->data;
    ret = 0;
    inputF = FALSE;
    work = temp;
    if(player->newHeight < M506_JUMP_MAX) {
        if(player->playerType == 0) {
            if(HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
                player->curDir = -1;
                inputF = TRUE;
            }
            if(HuPadStkX[player->padNo] > 32 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
                player->curDir = 1;
                inputF = TRUE;
            }
            if(HuPadStkX[player->padNo] < -32 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
                player->curDir = 0;
                inputF = TRUE;
            }
        } else if(player->playerType == 1) {
            inputF = M506ComInputCheck(obj);
        }
    }
    if(inputF) {
        player->jumpTicks = 0;
        player->jumpF = 0;
        player->modeTimer = 0;
        if(player->newHeight == 0) {
            player->nextJumpF = 1;
        } else {
            player->nextJumpF = 0;
        }
        if(player->curDir != -1 && player->curDir != player->prevDir) {
            if(player->curDir == work->mameSide[player->no][player->newHeight]) {
                PlayerModeNoTbl[player->no] = M506_MODE_JUMP_SIDE;
                if(++player->newHeight > player->height) {
                    player->height++;
                    player->jumpF = 1;
                }
            } else {
                PlayerModeNoTbl[player->no] = M506_MODE_FALL;
                player->upJumpF = 1;
                if(player->newHeight != 0) {
                    player->fallLevel++;
                    i = player->newHeight;
                    while(1) {
                        if(work->mameSide[player->no][i-1] != player->curDir) {
                            player->fallLevel++;
                            i--;
                            if(i == 0) {
                                break;
                            }
                        } else {
                            break;
                        }
                    }
                    player->prevHeight = player->newHeight;
                    player->newHeight = i;
                } else {
                    player->fallLevel = 1;
                }
            }
            player->prevDir = player->curDir;
        } else if(work->mameSide[player->no][player->newHeight] == player->prevDir) {
            PlayerModeNoTbl[player->no] = M506_MODE_JUMP;
            if(++player->newHeight > player->height) {
                player->height++;
                player->jumpF = 1;
            }
        } else {
            PlayerModeNoTbl[player->no] = M506_MODE_JUMP_UP;
            player->upJumpF = 1;
        }
    }
    return ret;
}

BOOL M506PlayerModeNormalJump(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    BOOL ret;
    
    player = obj->data;
    ret = FALSE;
    player->jumpTicks++;
    player->modeTimer++;
    M506MameUpdate(player);
    M506YCamera->camera[player->no].pos.y += 10;
    switch(player->mode) {
        case 0:
            M506PlayerMotionSet(obj, 9);
            player->mode++;
            player->jumpTimer = 0;
            M506ObjShadowMapSet(player->no, player->newHeight);
        
        case 1:
            if(player->newHeight != 1) {
                player->pos.y += JumpUpSpeedTbl[player->jumpTimer];
            } else {
                player->pos.y += 4.8f+JumpUpSpeedTbl[player->jumpTimer];
            }
            player->jumpTimer++;
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            if(player->modeTimer > 14) {
                M506PlayerMotionSet(obj, 2);
                player->mode++;
                player->jumpTimer = 0;
            }
            break;
        
        case 2:
            M506MameModeEnter(player);
            if(player->jumpTimer < 8) {
                player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
                if(player->jumpTimer >= 7) {
                    CharModelLandDustCreate(player->charNo, &player->pos);
                    omVibrate(player->no, 12, 6, 6);
                }
            }
            player->jumpTimer++;
            if(player->modeTimer > 26) {
                M506PlayerMotionSet(obj, 7);
                player->mode++;
            }
            break;
        
        case 3:
            M506MameModeEnter(player);
            if(player->modeTimer > 29) {
                M506PlayerMotionSet(obj, 0);
                player->mode = 0;
                player->curDir = -1;
                PlayerModeNoTbl[player->no] = M506_MODE_NONE;
                ret = TRUE;
            }
            break;
    }
    M506MameModeJump(player);
    return ret;
}

BOOL M506PlayerModeUpJump(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    BOOL ret;
    
    player = obj->data;
    ret = FALSE;
    player->modeTimer++;
    switch(player->mode) {
        case 0:
            M506PlayerMotionSet(obj, 9);
            player->jumpTimer = 0;
            player->mode++;
        
        case 1:
            if(player->nextJumpF == 0) {
                player->pos.y += JumpUpSpeedTbl[player->jumpTimer];
            } else {
                player->pos.y += 4.8f+JumpUpSpeedTbl[player->jumpTimer];
            }
            player->jumpTimer++;
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            if(player->modeTimer > 14) {
                player->jumpTimer = 0;
                player->mode++;
            }
            break;
        
        case 2:
            if(player->jumpTimer < 8) {
                player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
            } else if(player->nextJumpF == 0) {
                player->pos.y -= 20;
            } else {
                player->pos.y -= 24.8f;
            }
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            player->jumpTimer++;
            if(player->modeTimer > 29) {
                M506PlayerMotionSet(obj, 2);
                player->jumpTimer = 0;
                player->mode++;
            }
            break;
        
        case 3:
            M506MameModeEnter(player);
            if(player->jumpTimer < 8) {
                if(player->nextJumpF == 0) {
                    player->pos.y -= 20;
                } else {
                    player->pos.y -= 24.8f;
                }
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
                if(player->jumpTimer >= 7) {
                    CharModelLandDustCreate(player->charNo, &player->pos);
                    omVibrate(player->no, 12, 6, 6);
                }
            }
            player->jumpTimer++;
            if(player->modeTimer > 41) {
                M506PlayerMotionSet(obj, 7);
                player->mode++;
            }
            break;
        
        case 4:
            M506MameModeEnter(player);
            if(player->modeTimer > 44) {
                M506PlayerMotionSet(obj, 0);
                player->mode = 0;
                player->curDir = -1;
                PlayerModeNoTbl[player->no] = M506_MODE_NONE;
                ret = TRUE;
            }
            break;
    }
    return ret;
}

BOOL M506PlayerModeSideJump(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    BOOL ret;
    
    player = obj->data;
    ret = FALSE;
    M506YCamera->camera[player->no].pos.y += 10;
    player->jumpTicks++;
    player->modeTimer++;
    M506MameUpdate(player);
    switch(player->mode) {
        case 0:
            M506PlayerMotionSet(obj, 9);
            player->jumpTimer = 0;
            player->mode++;
            M506ObjShadowMapSet(player->no, player->newHeight);
        
        case 1:
            if(player->curDir == 0) {
                player->pos.x -= 5.6f;
            } else {
                player->pos.x += 5.6f;
            }
            if(player->newHeight != 1) {
                player->pos.y += JumpUpSpeedTbl[player->jumpTimer];
            } else {
                player->pos.y += 4.8f+JumpUpSpeedTbl[player->jumpTimer];
            }
            player->jumpTimer++;
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            if(player->modeTimer > 14) {
                M506PlayerMotionSet(obj, 2);
                player->jumpTimer = 0;
                player->mode++;
            }
            break;
        
        case 2:
            M506MameModeEnter(player);
            if(player->jumpTimer < 8) {
                if(player->curDir == 0) {
                    player->pos.x -= 5.6f;
                } else {
                    player->pos.x += 5.6f;
                }
                player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
                if(player->jumpTimer >= 7) {
                    CharModelLandDustCreate(player->charNo, &player->pos);
                    omVibrate(player->no, 12, 6, 6);
                }
            }
            player->jumpTimer++;
            if(player->modeTimer > 26) {
                M506PlayerMotionSet(obj, 7);
                player->jumpTimer = 0;
                player->mode++;
            }
            break;
        
        case 3:
            M506MameModeEnter(player);
            if(player->modeTimer > 29) {
                M506PlayerMotionSet(obj, 0);
                player->mode = 0;
                player->curDir = -1;
                PlayerModeNoTbl[player->no] = M506_MODE_NONE;
                ret = TRUE;
            }
            break;
    }
    return ret;
}

BOOL M506PlayerModeFall(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    BOOL ret;
    
    player = obj->data;
    ret = FALSE;
    player->modeTimer++;
    switch(player->mode) {
        case 0:
            M506PlayerMotionSet(obj, 9);
            player->jumpTimer = 0;
            player->mode++;
        
        case 1:
            M506MameModeMiss(player);
            if(player->curDir == 0) {
                player->pos.x -= 5.6f;
            } else {
                player->pos.x += 5.6f;
            }
            if(player->nextJumpF == 0) {
                player->pos.y += JumpUpSpeedTbl[player->jumpTimer];
            } else {
                player->pos.y += 4.8f+JumpUpSpeedTbl[player->jumpTimer];
            }
            player->jumpTimer++;
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            if(player->modeTimer > 14) {
                if(player->nextJumpF == 0) {
                    M506PlayerMotionSet(obj, 8);
                    FallStartSeNo[player->no] = HuAudFXPlay(FallStartFXTbl[player->no]);
                    HuAudFXPanning(FallStartSeNo[player->no], PlayerPanTbl[player->no]);
                    CharFallSeNo[player->no] = HuAudFXPlay(CharFallFXTbl[player->charNo]);
                    HuAudFXPanning(CharFallSeNo[player->no], PlayerPanTbl[player->no]);
                    player->mode++;
                } else {
                    player->mode = 8;
                }
                player->fallTime = 0;
                player->jumpTimer = 0;
            }
            break;
        
        case 2:
            M506MameModeMiss(player);
            player->fallTime++;
            if(player->newHeight != 0) {
                if(player->jumpTimer < 8) {
                    player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
                } else {
                    player->pos.y -= 20;
                }
            } else if(player->jumpTimer < 8) {
                player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
            } else if(player->fallLevel*15-player->fallTime < 15) {
                player->pos.y -= 24.8f;
            } else {
                player->pos.y -= 20;
            }
            if(player->jumpTimer < 8) {
                if(player->curDir == 0) {
                    player->pos.x -= 5.6f;
                } else {
                    player->pos.x += 5.6f;
                }
            }
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            if(player->jumpTimer > 7 && player->fallTime <= (player->fallLevel-1)*15+8) {
                M506YCamera->camera[player->no].pos.y -= 20;
            }
            player->jumpTimer++;
            if(player->modeTimer > 19) {
                M506PlayerMotionSet(obj, 3);
                player->mode++;
            }
            break;
        
        case 3:
            if(player->modeTimer < 31) {
                M506MameModeMiss(player);
            }
            player->fallTime++;
            if(player->newHeight != 0) {
                if(player->jumpTimer < 8) {
                    player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
                } else {
                    player->pos.y -= 20;
                }
            } else if(player->jumpTimer < 8) {
                player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
            } else if(player->fallLevel*15-player->fallTime < 15) {
                player->pos.y -= 24.8f;
            } else {
                player->pos.y -= 20;
            }
            if(player->jumpTimer < 8) {
                if(player->curDir == 0) {
                    player->pos.x -= 5.6f;
                } else {
                    player->pos.x += 5.6f;
                }
            }
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            if(player->jumpTimer > 7 && player->fallTime <= (player->fallLevel-1)*15+8) {
                M506YCamera->camera[player->no].pos.y -= 20;
            }
            player->jumpTimer++;
            if(player->fallTime >= player->fallLevel*15) {
                player->jumpTimer = 0;
                player->prevFallTime = player->fallTime;
                player->mode++;
            }
            break;
        
        case 4:
            if(player->modeTimer < 31) {
                M506MameModeMiss(player);
            }
            if(player->jumpTimer < 8) {
                M506MameModeEnter(player);
                if(player->nextJumpF == 0) {
                    player->pos.y -= 20;
                } else {
                    player->pos.y -= 24.8f;
                }
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
                if(player->jumpTimer >= 7) {
                    CharModelLandDustCreate(player->charNo, &player->pos);
                    omVibrate(player->no, 12, 4, 2);
                }
            }
            player->jumpTimer++;
            player->fallTime++;
            if(player->fallTime <= (player->fallLevel-1)*15+8) {
                M506YCamera->camera[player->no].pos.y -= 20;
            }
            if(player->jumpTimer >= 9) {
                player->fallTime = 0;
                player->jumpTimer = 0;
                player->mode++;
                FallEndSeNo[player->no] = HuAudFXPlay(FallEndFXTbl[player->no]);
                HuAudFXPanning(FallEndSeNo[player->no], PlayerPanTbl[player->no]);
            }
            break;
        
        case 5:
            if(player->jumpTimer < 7) {
                M506MameModeEnter(player);
                player->pos.y += BounceUpSpeedTbl[player->jumpTimer];
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            }
            player->jumpTimer++;
            if(player->jumpTimer >= 7) {
                M506PlayerMotionSet(obj, 10);
                player->jumpTimer = 0;
                player->mode++;
            }
            break;
        
        case 6:
            if(player->jumpTimer < 8) {
                player->pos.y += BounceDownSpeedTbl[player->jumpTimer];
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            }
            player->jumpTimer++;
            if(player->jumpTimer >= 12) {
                M506PlayerMotionSet(obj, 2);
                Hu3DMotionTimeSet(obj->mdlId[0], Hu3DMotionMotionMaxTimeGet(obj->mdlId[0]));
                M506PlayerMotionSet(obj, 7);
                player->jumpTimer = 1;
                player->mode++;
            }
            break;
        
        case 7:
            player->jumpTimer++;
            if(player->jumpTimer > 3) {
                M506PlayerMotionSet(obj, 0);
                player->mode = 0;
                player->fallLevel = 0;
                player->curDir = -1;
                PlayerModeNoTbl[player->no] = M506_MODE_NONE;
                ret = TRUE;
            }
            break;
        
        case 8:
            M506MameModeMiss(player);
            if(player->jumpTimer < 8) {
                if(player->curDir == 0) {
                    player->pos.x -= 5.6f;
                } else {
                    player->pos.x += 5.6f;
                }
                player->pos.y += JumpDownSpeedTbl[player->jumpTimer];
            } else {
                player->pos.y -= 24.8f;
            }
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            player->jumpTimer++;
            if(player->modeTimer > 29) {
                M506PlayerMotionSet(obj, 2);
                player->jumpTimer = 0;
                player->mode++;
            }
            break;
        
        case 9:
            M506MameModeEnter(player);
            if(player->jumpTimer < 8) {
                player->pos.y -= 24.8f;
                omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
                if(player->jumpTimer >= 7) {
                    CharModelLandDustCreate(player->charNo, &player->pos);
                    omVibrate(player->no, 12, 6, 6);
                }
            }
            player->jumpTimer++;
            if(player->modeTimer > 41) {
                M506PlayerMotionSet(obj, 7);
                player->mode++;
            }
            break;
        
        case 10:
            M506MameModeEnter(player);
            if(player->modeTimer > 44) {
                M506PlayerMotionSet(obj, 0);
                player->mode = 0;
                player->fallLevel = 0;
                player->curDir = -1;
                PlayerModeNoTbl[player->no] = M506_MODE_NONE;
                ret = TRUE;
            }
            break;
    }
    return ret;
}

s16 M506ComInputDelayGet(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    M506_WORK *work;
    M506_WORK *temp;
    s16 side;
    s16 i;
    s16 delay;
    s16 unused;
    
    player = obj->data;
    temp = M506MainObj->data;
    delay = 0;
    unused = 0;
    work = temp;
    if(player->prevDir == work->mameSide[player->no][player->newHeight]) {
        if(player->prevDir == 1) {
            side = 0;
        } else {
            side = 1;
        }
        if(player->newHeight != 0) {
            delay++;
            i = player->newHeight;
            while(1) {
                if(work->mameSide[player->no][i-1] != side) {
                    delay++;
                    i--;
                    if(i == 0) {
                        break;
                    }
                } else {
                    break;
                }
            }
        } else {
            delay = 1;
        }
    } else {
        delay = 1;
    }
    if(delay >= 2) {
        delay = delay*45+15;
    } else {
        delay = delay*45;
    }
    return delay;
}

s16 M506ComInputCheck(OMOBJ *obj)
{
    M506_PLAYER_WORK *player;
    M506_WORK *work;
    M506_WORK *temp;
    u32 rand;
    s16 delay;
    s16 ret;
    s16 move;
    
    player = obj->data;
    temp = M506MainObj->data;
    rand = 0;
    ret = 0;
    move = -1;
    work = temp;
    switch(player->comMode) {
        case 0:
            player->comDelayMax = ComMaxDelayTbl[player->comDif].delayMin+frandmod(ComMaxDelayTbl[player->comDif].delayMax-ComMaxDelayTbl[player->comDif].delayMin);
            if(player->nextJumpF == 1) {
                player->comDelayMax /= 2;
            }
            if(player->jumpF == 0) {
                player->comDelayMax /= 2;
            } else if(player->comRecoverF != 0) {
                player->comDelayMax /= 2;
            }
            player->comMode++;
        
        case 1:
            if(player->comDelayMax <= ++player->comDelay) {
                rand = frandmod(100);
                if(rand <= ComMaxDelayTbl[player->comDif].moveChance) {
                    move = 1;
                } else {
                    delay = M506ComInputDelayGet(obj);
                    if(delay+player->comMoveChance > player->comMoveChanceMax) {
                        move = 1;
                    } else {
                        move = 0;
                        player->comMoveChance += delay;
                    }
                }
                if(player->nextJumpF == 1) {
                    move = 1;
                }
                if(player->jumpF == 0) {
                    move = 1;
                } else if(player->comRecoverF != 0) {
                    player->comRecoverF = 0;
                    move = 1;
                }
                player->comMode = 0;
                player->comDelayMax = 0;
                player->comDelay = 0;
            }
            break;
    }
    if(move == 1) {
        player->curDir = work->mameSide[player->no][player->newHeight];
        ret = 1;
    } else if(move == 0) {
        if(work->mameSide[player->no][player->newHeight] == 0) {
            player->curDir = 1;
        } else if(work->mameSide[player->no][player->newHeight] == 1) {
            player->curDir = 0;
        }
        player->comRecoverF = 1;
        ret = 1;
    }
    return ret;
}

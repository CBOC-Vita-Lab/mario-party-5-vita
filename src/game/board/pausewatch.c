#include "game/board/main.h"
#include "game/board/pause.h"
#include "game/armem.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "game/sprite.h"
#include "game/hu3d.h"

#ifdef TARGET_PC
#include "game/board/main.h"
#endif

static BOOL killF;
static BOOL killSendF;
#ifdef TARGET_PC
static BOOL boardEndF; // the board's object manager is gone (its pointer mbObjMan is not cleared)
#endif
static HUPROCESS *pauseWatch;

static void PauseWatchProc(void);
static void KillPauseWatchProc(void);

void MBPauseWatchProcCreate(void)
{
    pauseWatch = HuPrcCreate(PauseWatchProc, 8210, 8192, 0);
    HuPrcSetStat(pauseWatch, HU_PRC_STAT_PAUSE_ON|HU_PRC_STAT_UPAUSE_ON);
    HuPrcDestructorSet2(pauseWatch, KillPauseWatchProc);
    killF = FALSE;
    killSendF = FALSE;
#ifdef TARGET_PC
    boardEndF = FALSE;
#endif
}

#ifdef TARGET_PC
// The board ends. Usually the watch below ended it; but an overlay change from outside (a multiplayer rejoin, the end of a session) kills the board without
// the watch, which is nobody's child and would go on into the next overlay: START there made a pause without a parent process.
void MBPauseWatchBoardEnd(void)
{
    boardEndF = TRUE;
}
#endif

static void PauseWatchProc(void)
{
    while(!killSendF && !omSysExitReq) {
#ifdef TARGET_PC
        /* after a rejoin a board can start while the watch of the one before still runs: only the newest one watches */
        int playerNo;
        if(pauseWatch != HuPrcCurrentGet()) {
            HuPrcDestructorSet2(HuPrcCurrentGet(), NULL);
            HuPrcEnd();
        }
        if(boardEndF) {
            HuPrcEnd();
        }
        playerNo = MBPauseStartCheck();
#else
        int playerNo = MBPauseStartCheck();
#endif
        if(playerNo >= 0) {
            MBPauseProcCreate(playerNo);
        }
        HuPrcVSleep();
    }
    killF = TRUE;
    HuPrcVSleep();
    while(HuARDMACheck()) {
        HuPrcVSleep();
    }
    WipeWait();
#ifdef TARGET_PC
    if(!boardEndF)
#endif
    HuPrcKill(mbObjMan);
    HuPrcEnd();
}

static void KillPauseWatchProc(void)
{
    pauseWatch = NULL;
}

void MBPauseWatchProcStop(void)
{
    killSendF = TRUE;
    if(_CheckFlag(FLAG_BOARD_PAUSE)) {
        MBPauseFlagReset();
        omSysPauseCtrl(FALSE);
        HuPrcAllPause(FALSE);
        Hu3DPauseSet(FALSE);
        HuSprPauseSet(FALSE);
    }
}

BOOL MBKillCheck(void)
{
    return killF;
}

HUPROCESS *MBPauseWatchProcGet(void)
{
    return pauseWatch;
}
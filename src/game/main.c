#include "game/main.h"
#include "game/object.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/process.h"
#include "game/printfunc.h"
#include "game/perf.h"
#include "game/sprite.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/sreset.h"
#include "game/saveload.h"
#include "game/frand.h"
#include "game/prof_hook.h"

#ifdef TARGET_PC
#include "game/pad.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/dvd.h"
void msmMusFdoutEnd(void); /* not msm/msmmus.h: its prototypes conflict with include/msm.h */
#include "port/game_main.h"
#include "port/skip_draw.h"
#include "port/play_options.h"
BOOL MBComTurnCheck(void); // game/board/player.c
#include "game/memory.h"

// no prototypes in the decomp headers (MWCC accepts implicit declarations, a native compiler may not)
void omMasterInit(s32 watchPrio, OVLTBL *ovlTbl, OMOVL ovlMax, OMOVL ovlInit);
int rand8(void);
#ifdef __vita__
void port_audio_frame_kick(void);
void port_audio_frame_join(void);
#endif
#endif

extern OVLTBL _ovltbl[];

#ifdef TARGET_PC
/* A wipe that captures the screen, or its last steps (a load may follow: the picture left on the screen must be the finished one).
 * A plain colour fade only blends over the scene, and a cross fade, dissolve or view shift coming IN shows a picture taken before. */
static BOOL WipeNeedsPicture(void)
{
    s16 type = wipeData.type & WIPE_TYPE_MASK;
    if(wipeData.mode != WIPE_MODE_IN && wipeData.mode != WIPE_MODE_OUT) {
        return FALSE;
    }
    if(wipeData.time < 1 || wipeData.time + 2 >= wipeData.maxTime) {
        return TRUE;
    }
    if(type == WIPE_TYPE_NORMAL || type == WIPE_TYPE_PREVTYPE || type == WIPE_TYPE_WHITEFADE) {
        return FALSE;
    }
    return !(wipeData.mode == WIPE_MODE_IN && type >= WIPE_TYPE_CROSS && type <= WIPE_TYPE_VIEWSHIFT);
}

/* Undrawn steps (port/skip_draw.h): steps whose picture the game itself needs.  Some wipes capture the screen; m505 reads its
 * EFB copies on the CPU, the results screen reads one too, and the collection room takes pictures of the screen it keeps. */
static int PortStepNeedsPicture(void)
{
    if(WipeNeedsPicture()) {
        return TRUE;
    }
    if(minimumVcount != 1) {
        return TRUE;
    }
    if(omcurovl == DLL_m505dll) {
        static s32 photoOnly = -1; /* MP5_PHOTO_ONLY (default 1): only until the photos are taken (some 11 seconds); 0: the whole minigame */
        if(photoOnly < 0) {
            photoOnly = PortCfgInt("MP5_PHOTO_ONLY", 1);
        }
        return photoOnly ? (gPortPhotos ? PORT_FORCED_PHOTOS : FALSE) : TRUE;
    }
    return omcurovl == DLL_partyresultdll || omcurovl == DLL_sdroomdll;
}
#endif

u32 GlobalCounter;
BOOL HuDvdErrWait;
BOOL HuSRDisableF;
BOOL NintendoDispF;

#ifdef TARGET_PC
int game_main(void)
#else
void main(void)
#endif
{
    s16 i;
    s32 retrace;
    s16 temp = 0;
    
    HuSRDisableF = FALSE;
    HuDvdErrWait = 0;
    NintendoDispF = 0;
    HuSysInit(&GXNtsc480IntDf);
    HuPrcInit();
    HuPadInit();
    GWInit();
    pfInit();
    GlobalCounter = 0;
    HuDataInit();
    HuSprInit();
    Hu3DInit();
    SLSaveFlagSet(FALSE);
    HuPerfInit();
    HuPerfCreate("USR0", 0xFF, 0xFF, 0xFF, 0xFF);
    HuPerfCreate("USR1", 0, 0xFF, 0xFF, 0xFF);
    WipeInit(RenderMode);
    
    for(i=0; i<GW_PLAYER_MAX; i++) {
        GwPlayerConf[i].charNo = CHARNO_NONE;
    }
    
#ifdef TARGET_PC
    PortProfInit();
#endif
    omMasterInit(0, _ovltbl, DLL_MAX, DLL_bootdll);
    VIWaitForRetrace();
    
    if(VIGetNextField() == 0) {
        OSReport("VI_FIELD_BELOW\n");
        VIWaitForRetrace();
    }
    OSReport("%s USA Mode\n", "Sep 25 2003");
    SLSaveFlagSet(FALSE);
    while(1) {
#ifdef TARGET_PC
        PROF_BEGIN(PROF_PACE)
        if(!PortFrameBegin()) {
            break;
        }
        PROF_END(PROF_PACE)
        PortProfFrameBegin((int)omcurovl);
#endif
        retrace = VIGetRetraceCount();
        if (HuSoftResetButtonCheck() || HuDvdErrWait) {
            continue;
        }
        HuPerfZero();
        HuPerfBegin(2);
        PROF_BEGIN(PROF_PRE)
#ifdef TARGET_PC
        {
            extern BOOL HuSysLateSettleEnabled(void);
            if(HuSysLateSettleEnabled()) {
                HuMemDeferOpen(); /* the last picture is submitted and may still be read */
            }
        }
#endif
        HuSysBeforeRender();
        HuPerfBegin(0);
        Hu3DPreProc();
        HuPadRead();
        pfClsScr();
        PROF_END(PROF_PRE)
        PROF_BEGIN(PROF_LOGIC)
        HuPrcCall(1);
        PROF_END(PROF_LOGIC)
        PROF_BEGIN(PROF_GAMEMES)
        GameMesExec();
        PROF_END(PROF_GAMEMES)
        HuPerfBegin(1);
#ifdef TARGET_PC
        PortFastTurnsStep(minimumVcount == 1 && MBComTurnCheck()); // Settings > Computer Turns
        PortDrawStepDecide((int)omcurovl, PortStepNeedsPicture());
#endif
#ifdef __vita__
        port_audio_frame_kick();
#endif
        PROF_BEGIN(PROF_EXEC3D)
        Hu3DExec();
        PROF_END(PROF_EXEC3D)
        PROF_BEGIN(PROF_WIPE)
        HuDvdErrorWatch();
        WipeExecAlways();
        PROF_END(PROF_WIPE)
        HuPerfEnd(0);
        PROF_BEGIN(PROF_FONTS)
#ifdef TARGET_PC
        if(PortDrawSkipping()) {
            pfDrawFontsState();
        } else
#endif
        pfDrawFonts();
        PROF_END(PROF_FONTS)
        HuPerfEnd(1);
        PROF_BEGIN(PROF_AUDIO)
#ifdef __vita__
        port_audio_frame_join();
#endif
        msmMusFdoutEnd();
        PROF_END(PROF_AUDIO)
        PROF_BEGIN(PROF_GXSUB)
        HuSysDoneRender(retrace);
        PROF_END(PROF_GXSUB)
        frand();
        rand8();
        HuPerfEnd(2);
        GlobalCounter++;
#ifdef TARGET_PC
        PortProfFrameEnd();
        PROF_BEGIN(PROF_PACE)
        PortFrameEnd();
        PROF_END(PROF_PACE)
#endif
    }
#ifdef TARGET_PC
    return 0;
#endif
}

void HuSysVWaitSet(s16 vWait)
{
    minimumVcount = vWait;
    minimumVcountf = vWait;
}

s16 HuSysVWaitGet(s16 prev)
{
    return minimumVcount;
}

s32 rnd_seed = 0x0000D9ED;

int rand8(void)
{
#ifdef TARGET_PC
    // same arithmetic, without signed overflow (undefined in C)
    rnd_seed = (s32)(((u32)rnd_seed * 0x41C64E6Du) + 0x3039u);
    return (u8)((((u32)rnd_seed + 1u) >> 16) & 0xFF);
#else
    rnd_seed = (rnd_seed * 0x41C64E6D) + 0x3039;
    return (u8)(((rnd_seed + 1) >> 16) & 0xFF);
#endif
}
#ifndef _GAME_AUDIO_H
#define _GAME_AUDIO_H

#include "msm.h"
#include "msm_grp.h"
#include "msm_se.h"
#include "msm_stream.h"

typedef struct sndGrpTbl_s {
    s16 ovl;
    s16 grpSet;
    s32 auxANo;
    s32 auxBNo;
    s8 auxAVol;
    s8 auxBVol;
} SNDGRPTBL;

#ifdef __cplusplus
extern "C" {
#endif


void HuAudInit(void);
void HuAudAllStop(void);
void HuAudFadeOut(s32 speed);

int HuAudFXPlay(int seId);
int HuAudFXPlayVol(int seId, s16 vol);
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudFXPlayPan)
int HuAudFXPlayPan(int seId, int pan);
#else
int HuAudFXPlayPan(int seId, s16 pan);
#endif
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudFXPlayVolPan)
int HuAudFXPlayVolPan(int seId, int vol, int pan);
#else
int HuAudFXPlayVolPan(int seId, s16 vol, s16 pan);
#endif
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudFXStop)
int HuAudFXStop(int seNo);
#else
void HuAudFXStop(int seNo);
#endif
void HuAudFXAllStop(void);
void HuAudFXFadeOut(int seNo, s32 speed);
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudFXPanning)
void HuAudFXPanning(int seNo, int pan);
#else
void HuAudFXPanning(int seNo, s16 pan);
#endif
void HuAudFXListnerSet(Vec *pos, Vec *heading, float sndDist, float sndSpeed);
void HuAudFXListnerSetEX(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
void HuAudFXListnerUpdate(Vec *pos, Vec *heading);
int HuAudFXEmiterPlay(int seId, Vec *pos);
void HuAudFXEmiterUpDate(int seNo, Vec *pos);
void HuAudFXListnerKill(void);
void HuAudFXPauseAll(BOOL pauseF);
s32 HuAudFXStatusGet(int seNo);
s32 HuAudFXPitchSet(int seNo, s16 pitch);
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudFXVolSet)
s32 HuAudFXVolSet(int seNo, int vol);
#else
s32 HuAudFXVolSet(int seNo, s16 vol);
#endif

int HuAudSeqPlay(s16 musId);
void HuAudSeqStop(int musNo);
void HuAudSeqFadeOut(int musNo, s32 speed);
void HuAudSeqAllFadeOut(s32 speed);
void HuAudSeqAllStop(void);
void HuAudSeqPauseAll(BOOL pause);
s32 HuAudSeqMidiCtrlGet(int musNo, s8 channel, s8 ctrl);


int HuAudSStreamChanPlay(s16 streamId, s16 chanNo);
int HuAudSStreamPlay(s16 streamId);
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudBGMPlay)
int HuAudBGMPlay(int streamId);
#else
int HuAudBGMPlay(s16 streamId);
#endif
int HuAudJinglePlay(s16 streamId);
void HuAudSStreamStop(int streamNo);
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudSStreamFadeOut)
int HuAudSStreamFadeOut(int streamNo, s32 speed);
#else
void HuAudSStreamFadeOut(int streamNo, s32 speed);
#endif
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudSStreamAllFadeOut)
int HuAudSStreamAllFadeOut(s32 speed);
#else
void HuAudSStreamAllFadeOut(s32 speed);
#endif
#ifdef HU_ENGINE_SRC
void HuAudSStreamPause(s16 streamNo, BOOL pause);
#else
int HuAudSStreamPause(s16 streamNo, BOOL pause);
#endif
/* original: first parameter int (no extsh); define HU_ORIG_HuAudSStreamPauseFadeOut_intarg.
   Return value used (mr rX,r3): define HU_ORIG_HuAudSStreamPauseFadeOut_ret. Both may be combined. */
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudSStreamPauseFadeOut_ret)
#define HU_AUD_PFO_RET int
#else
#define HU_AUD_PFO_RET void
#endif
#if defined(__MWERKS__) && defined(HU_ORIG_HuAudSStreamPauseFadeOut_intarg)
HU_AUD_PFO_RET HuAudSStreamPauseFadeOut(int streamNo, BOOL pause, s32 speed);
#else
HU_AUD_PFO_RET HuAudSStreamPauseFadeOut(s16 streamNo, BOOL pause, s32 speed);
#endif
#undef HU_AUD_PFO_RET
void HuAudSStreamPauseAll(BOOL pause);
void HuAudSStreamAllStop(void);
s32 HuAudSStreamStatGet(int streamNo);
void HuAudSStreamVolSet(int streamNo, u8 vol, u32 speed);


void HuAudDllSndGrpSet(u16 ovl);
void HuAudSndGrpSetSet(s16 grpSet);
void HuAudSndGrpSet(s16 grp);
void HuAudAUXSet(s32 auxA, s32 auxB);
void HuAudAUXVolSet(s8 volA, s8 volB);

s32 PlayerFXPlay(s16 playerNo, s16 seId);
s32 PlayerFXPlayPos(s16 playerNo, s16 seId, Vec *pos);
void PlayerFXStop(s16 playerNo, s16 seId);

s32 CharFXPlayVolPan(s16 charNo, s16 seId, s16 vol, s16 pan);
#if defined(__MWERKS__) && defined(HU_ORIG_CharFXPlay)
s32 CharFXPlay(int charNo, s16 seId);
#else
s32 CharFXPlay(s16 charNo, s16 seId);
#endif
s32 CharFXPlayVol(s16 charNo, s16 seId, s16 vol);
s32 CharFXPlayPan(s16 charNo, s16 seId, s16 pan);
s32 CharFXPlayPos(s16 charNo, s16 seId, Vec *pos);
void CharFXStop(s16 charNo, s16 seId);

extern SNDGRPTBL sndGrpTable[];

extern float Snd3DBackSurDisOffset;
extern float Snd3DFrontSurDisOffset;
extern float Snd3DStartDisOffset;
extern float Snd3DSpeedOffset;
extern float Snd3DDistOffset;
extern BOOL musicOffF;
extern u8 fadeStat;

#ifdef __cplusplus
};
#endif


#endif

#ifndef MSMSTREAM_H
#define MSMSTREAM_H

#include "msm.h"
#include "msm/msmdata.h"

s32 msmStreamGetStatus(int streamNo);
void msmStreamSetMasterVolume(s32 arg0);
void msmStreamStopAll(s32 speed);
s32 msmStreamStop(int streamNo, s32 speed);
s32 msmStreamSetParam(int streamNo, MSM_STREAMPARAM* param);
s32 msmStreamPauseAll(BOOL pause, s32 speed);
int msmStreamPlay(int streamId, MSM_STREAMPARAM* streamParam);
void msmStreamPeriodicProc(void);
void msmStreamSetOutputMode(s32 arg0);
void msmStreamAmemFree(void);
s32 msmStreamAmemAlloc(void);
s32 msmStreamInit(char* arg0);


#endif

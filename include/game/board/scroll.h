#ifndef _BOARD_SCROLL_H
#define _BOARD_SCROLL_H

#include "game/board/main.h"

typedef void (*MAPVIEWHOOK)(BOOL enterF);

void MBScrollInit(unsigned int dataNum, float zoom, float posZ);
void MBScrollClose(void);
#ifdef HU_ENGINE_SRC
void MBScrollExec(int playerNo);
#else
int MBScrollExec(int playerNo);
#endif

void MBMapViewExec(int playerNo);

void MBStarScrollCreate(HuVecF *startPos, HuVecF *endPos, s16 maxTime);
void MBStarScrollStart(void);
BOOL MBStarScrollDoneCheck(void);
void MBStarScrollKill(void);

void MBMapViewCameraSet(const HuVecF *rot, const HuVecF *pos, float zoom);
void MBMapViewHookSet(MAPVIEWHOOK hook);

#endif
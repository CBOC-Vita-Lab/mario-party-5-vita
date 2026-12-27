#ifdef TARGET_PC
#ifndef _BOARD_MGCIRCUIT_H
#define _BOARD_MGCIRCUIT_H
#define MGCIRCUIT_H_BODY
#endif
#elif !defined(_BOARD_MGCALL_H)
#define _BOARD_MGCALL_H
#define MGCIRCUIT_H_BODY
#endif
#ifdef MGCIRCUIT_H_BODY

#include "game/board/main.h"

void MBCircuitExec(BOOL turnIntrF);
void MBCircuitReset(void);
void MBCircuitMgEndExec(int playerNo);
BOOL MBCircuitCarMoveExec(int playerNo);
int MBCircuitKettouSaiExec(int playerNo);
void MBCircuitCarInit(void);
int MBCircuitGoalDistGet(void);
BOOL MBCircuitGoalCheck(int playerNo);

#ifdef TARGET_PC
void MBCircuitKettouExec(int playerNo);
void MBCircuitKupaExec(int playerNo);
#endif

#undef MGCIRCUIT_H_BODY
#endif

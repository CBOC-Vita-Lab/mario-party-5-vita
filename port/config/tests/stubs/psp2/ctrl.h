#include <stdint.h>
typedef struct { uint64_t timeStamp; unsigned buttons; uint8_t lx,ly,rx,ry; uint8_t up,right,down,left,lt,rt,reserve[6]; } SceCtrlData;
typedef struct { uint8_t port[5]; } SceCtrlPortInfo;
typedef struct { uint8_t small, large; } SceCtrlActuator;
#define SCE_CTRL_SELECT 1u
#define SCE_CTRL_L3 2u
#define SCE_CTRL_R3 4u
#define SCE_CTRL_START 8u
#define SCE_CTRL_UP 0x10u
#define SCE_CTRL_RIGHT 0x20u
#define SCE_CTRL_DOWN 0x40u
#define SCE_CTRL_LEFT 0x80u
#define SCE_CTRL_L2 0x100u
#define SCE_CTRL_R2 0x200u
#define SCE_CTRL_L1 0x400u
#define SCE_CTRL_R1 0x800u
#define SCE_CTRL_TRIANGLE 0x1000u
#define SCE_CTRL_CIRCLE 0x2000u
#define SCE_CTRL_CROSS 0x4000u
#define SCE_CTRL_SQUARE 0x8000u
#define SCE_CTRL_MODE_ANALOG_WIDE 2
#define SCE_CTRL_TYPE_DS3 3
int sceCtrlSetSamplingMode(int); int sceCtrlSetSamplingModeExt(int); int sceCtrlGetControllerPortInfo(SceCtrlPortInfo*);
int sceCtrlPeekBufferPositive(int,SceCtrlData*,int); int sceCtrlPeekBufferPositiveExt2(int,SceCtrlData*,int); int sceCtrlSetActuator(int,const SceCtrlActuator*);

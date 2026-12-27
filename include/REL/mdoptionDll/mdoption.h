#ifndef _MDOPTIONDLL_MDOPTION_H
#define _MDOPTIONDLL_MDOPTION_H

#include "REL/mdoptionDll.h"
#include "messdir_enum.h"

// Extended view of the module's SYS work (0x510 bytes). The shared header only names part of it;
// these are the fields worked out while decompiling mdoption.c. Access through the osys macro.
typedef struct MdOptSys_s {
    int step; //0x00 sub step of the current flow mode
    int sel; //0x04 selection (menu index)
    int sel2; //0x08
    int sel3; //0x0C
    int sel4; //0x10
    int unk14; //0x14
    u32 optionMode; //0x18
    s32 unk1C; //0x1C
    s32 unk20; //0x20
    s32 unk24; //0x24
    s32 flowMode; //0x28
    s8 exitF; //0x2C
    s8 skipWipeF; //0x2D
    s8 unk2E; //0x2E
    s8 padLast; //0x2F index of the last connected pad in padList
    u8 unk30; //0x30
    u8 padNum; //0x31 number of connected pads
    u8 padConnect[4]; //0x32
    s8 padList[4]; //0x36 pad numbers of the connected pads, -1 = none
    s8 padUse[4]; //0x3A copy of padList without the unused slots
    u8 unk3E[9]; //0x3E
    u8 unk47[4]; //0x47
    u8 unk4B; //0x4B
    s16 loadState; //0x4C
    s16 loadAsyncStat; //0x4E
    unsigned int loadDir; //0x50
    OMOBJMAN *objman; //0x54
    HUPROCESS *mainProc; //0x58
    u8 unk5C[0xC]; //0x5C
    HUPROCESS *unk68; //0x68
    OMOBJ *obj[MDOPTION_OBJ_MAX]; //0x6C
    MDDEBUGFONT_WORK *debugFont; //0x84
    MDPAD_WORK *pad; //0x88
    MDCAMERA_WORK *camera; //0x8C
    MDLIGHT_WORK *light; //0x90
    MDSHADOW_WORK *shadow; //0x94
    MDMESS *mess; //0x98
    MDSPRITE_WORK *sprite; //0x9C
    MDMODEL_WORK *model; //0xA0
    s16 unkA4; //0xA4
    u8 unkA6[0x398-0xA6];
    s32 unk398; //0x398
    s32 unk39C; //0x39C
    u8 unk3A0[0x3D8-0x3A0];
    s32 unk3D8; //0x3D8
    u8 unk3DC[4];
    float unk3E0; //0x3E0 model scale
    s32 procInit; //0x3E4 set once the first call of the current proc has set up its data
    s32 unk3E8; //0x3E8
    s32 unk3EC; //0x3EC counter
    u8 unk3F0[8];
    float oscTime[4]; //0x3F8 MdMathOscillate time values
    float oscT[4]; //0x408 MdMathOscillate results
    s32 unk418; //0x418
    s32 unk41C; //0x41C
    float unk420[12]; //0x420 [0..3] oscillator times, [6..9] oscillator results (orbit transitions)
    s32 unk450; //0x450
    float unk454[4]; //0x454 [0],[1] oscillator time, [2],[3] oscillator result
    u8 unk464[0x4D0-0x464];
    s32 unk4D0; //0x4D0
    u8 unk4D4[8];
    HuVecF mdlPos[4]; //0x4DC
    s32 unk50C; //0x50C
} MDOPT_SYS;

#define osys ((MDOPT_SYS *)sys)

// model slot used as the moving focus of the screen transitions
#define MDOPT_MDL_FOCUS 131

#endif

#ifndef _MGFREEDLL_H
#define _MGFREEDLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/process.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/sprite.h"
#include "game/mgdata.h"

// One rotating icon of the minigame carousel (stride 0x30)
typedef struct MgFreeIcon_s {
    s32 mdlId; // 0x00
    s8 slot; // 0x04
    float unk8; // 0x08
    float angle; // 0x0C
    float y; // 0x10
    float scale; // 0x14
    float fromAngle; // 0x18
    float fromY; // 0x1C
    float fromScale; // 0x20
    float toAngle; // 0x24
    float toY; // 0x28
    float toScale; // 0x2C
} MGFREE_ICON;

// Work area of the free-play menu (lbl_1_bss_8, size 0x940)
typedef struct MgFreeWork_s {
    s16 logoMdl; // 0x00
    Vec logoPos; // 0x04
    MGFREE_ICON icon[8]; // 0x10
    OMOBJMAN *objman; // 0x190
    s32 mdl[14]; // 0x194 (13 models + camera motion model)
    u32 flags; // 0x1CC
    s16 sel; // 0x1D0
    u32 prcR; // 0x1D4
    u32 prcL; // 0x1D8
    u32 prcThp; // 0x1DC
    s16 thpState; // 0x1E0
    s32 bgm; // 0x1E4
    CAMMOTIONWORK camWork[31]; // 0x1E8
    s32 camNum; // 0x7B8
    s32 camCur; // 0x7BC
    s32 camNext; // 0x7C0
    ANIMDATA *instPic[90]; // 0x7C4
    ANIMDATA *instPic2[2]; // 0x92C
    ANIMDATA *noPic; // 0x934
    s16 anim; // 0x938
    s16 unk93A; // 0x93A
    s32 unk93C; // 0x93C
} MGFREE_WORK;

// Layout of mgModeWork as used by the free-play menu (first 0x3C bytes)
typedef struct MgFreeMode_s {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
    s32 unkC; // 0x0C
    s32 idx; // 0x10
    Vec camPos; // 0x14
    Vec camUp; // 0x20
    Vec camTarget; // 0x2C
    float camFov; // 0x38
} MGFREE_MODE;

// One entry of the minigame list in the decide work
typedef struct MgFreeEntry_s {
    s16 mgNo; // 0x00
    s8 unlocked; // 0x02
    s8 pad; // 0x03
} MGFREE_ENTRY;

typedef struct MgFreeVec2_s {
    float x;
    float y;
} MGFREE_VEC2;

// Work area of the minigame decide screen (lbl_1_bss_978, size 0x150)
typedef struct MgFreeDecide_s {
    s16 mode; // 0x00
    s16 step; // 0x02
    s32 win[26]; // 0x04
    s32 grpPlayer; // 0x6C
    s32 grpType; // 0x70
    s32 grpGroup; // 0x74
    s32 grpArrow; // 0x78
    s32 grpPick1; // 0x7C
    s32 grpPick2; // 0x80
    MGFREE_ENTRY entry[30]; // 0x84
    s32 count; // 0xFC
    s16 cursor; // 0x100
    s16 lastCursor; // 0x102
    s16 scroll; // 0x104
    s8 sel; // 0x106
    u8 sub; // 0x107
    s32 arrowTimer[4]; // 0x108
    u32 arrowPrc[4]; // 0x118
    MGFREE_VEC2 arrowPos[4]; // 0x128
    u8 unk148; // 0x148
    s8 order[4]; // 0x149
} MGFREE_DECIDE;

extern MGFREE_DECIDE *lbl_1_bss_974;

// functions of decide.c used by mgfree.c
void fn_1_4D20(s32 arg0);
u8 fn_1_4D4C(void);
s32 fn_1_4D60(s32 arg0);
void fn_1_6B80(s32 *arg0, s32 *arg1, s32 *arg2);
void fn_1_6BC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_1_A068(void);
void fn_1_A454(void);
s32 fn_1_A4DC(void);
s32 fn_1_A544(void);

#endif

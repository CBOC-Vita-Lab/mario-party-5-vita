#ifndef _M570DLL_H
#define _M570DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/hu3d.h"

// Per-character work of the m570 minigame (allocated 0x54 bytes by fn_1_4210 in player.c)
typedef struct M570PlayerWork_s {
    s16 unk0;       // 0x00 (player index)
    s16 unk2;       // 0x02 (charNo)
    s16 unk4;       // 0x04 (padNo)
    s16 unk6;       // 0x06 (grp)
    s16 unk8;       // 0x08 (dif)
    s32 unkC;       // 0x0C (type)
    Vec pos;        // 0x10
    Vec rot;        // 0x1C
    s32 unk28;      // 0x28 state
    OMOBJ *obj;     // 0x2C
    s32 unk30;      // 0x30
    s16 unk34;      // 0x34 (slot within the team)
    s16 unk36;      // 0x36 (current motion)
    Vec target;     // 0x38
    s32 unk44;      // 0x44 (frame counter)
    s32 unk48;      // 0x48 (flag)
    s16 unk4C;      // 0x4C (chosen item)
    s16 unk4E;      // 0x4E
    s32 unk50;      // 0x50
} M570PlayerWork; // size 0x54

// Defined in m570.c
extern s16 lbl_1_bss_52;
extern HUPROCESS *lbl_1_bss_108;

// Defined in player.c
extern M570PlayerWork *lbl_1_bss_1B4[3];
extern M570PlayerWork *lbl_1_bss_1C0;
extern M570PlayerWork *lbl_1_bss_1C4[4];

// player.c
void fn_1_4210(void);
s32 fn_1_4B64(M570PlayerWork *work);
void fn_1_4D2C(void);
void fn_1_4DC4(void);
void fn_1_4EF8(void);
void fn_1_5048(void);
void fn_1_51A8(void);
void fn_1_5354(void);
s32 fn_1_5538(void);
void fn_1_56A0(void);
void fn_1_5820(s16 arg0);
void fn_1_5A78(void);
void fn_1_5D74(void);
void fn_1_5DB8(void);
void fn_1_5E38(void);
void fn_1_5F24(s32 arg0);

// m570.c
s16 fn_1_16D4(Point3d *arg0);
s32 fn_1_17DC(Point3d *arg0);
void fn_1_1864(Point3d *arg0, s16 arg1);
void fn_1_3A74(M570PlayerWork *arg0, s16 arg1);
s32 fn_1_3B40(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0);
f32 fn_1_3C64(f32 farg0, f32 farg1, f32 farg2);

#endif

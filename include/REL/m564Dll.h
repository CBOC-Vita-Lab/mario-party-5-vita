#ifndef _M564DLL_H
#define _M564DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/hu3d.h"
#include "game/mg/timer.h"
#include "game/mg/actman.h"

typedef struct M564CamData_s {
    u8 pad_00[0x9C];
    s32 unk9C; //0x9C
} M564CamData;

typedef struct M564CamParam_s {
    s32 camNo;   //0x00
    s32 flag;    //0x04
    f32 unk08;   //0x08
    f32 unk0C;   //0x0C
    f32 unk10;   //0x10
    f32 unk14;   //0x14 (pos x)
    f32 unk18;   //0x18
    f32 unk1C;   //0x1C
    f32 unk20;   //0x20 (target x)
    f32 unk24;   //0x24
    f32 unk28;   //0x28
    f32 unk2C;   //0x2C (up x)
    f32 unk30;   //0x30
    f32 unk34;   //0x34
    f32 unk38;   //0x38
    f32 unk3C;   //0x3C
    f32 unk40;   //0x40
    f32 unk44;   //0x44
} M564CamParam;

typedef struct M564CamWork_s {
    M564CamParam *cam;  //0x00
    M564CamParam from;  //0x04
    M564CamParam to;    //0x4C
    f32 duration;       //0x94
    f32 elapsed;        //0x98
    s32 flags;          //0x9C (bit 1: active)
} M564CamWork; //size 0xA0

typedef struct M564Flow_s {
    s32 value;      //0x00
    u32 *table;     //0x04
    s32 count;      //0x08
    s16 unkC;       //0x0C
    MGTIMER *timer; //0x10
    s32 unk14;      //0x14
    s32 unk18;      //0x18
    s32 unk1C;      //0x1C
    s32 unk20;      //0x20
    s32 unk24;      //0x24
    s32 unk28[0x10]; //0x28
} M564Flow; //size 0x68

// Per-player work (size 0x74), allocated in fn_1_3E7C (player.c)
typedef struct M564Player_s {
    s16 no;            //0x00
    s16 charNo;        //0x02
    s16 padNo;         //0x04
    s16 grp;           //0x06
    s16 dif;           //0x08
    s32 type;          //0x0C (com flag)
    Vec pos;           //0x10
    Vec rot;           //0x1C
    s32 unk28;         //0x28
    MGPLAYER *player;  //0x2C
    char *hookName;    //0x30
    s32 hasBomb;       //0x34
    s16 bombNo;        //0x38
    s16 unk3A;         //0x3A
    s32 unk3C;         //0x3C
    Vec target;        //0x40 (com target position)
    u8 pad_4C[0xC];    //0x4C
    s16 aiState;       //0x58
    s16 unk5A;         //0x5A
    s16 aiBomb;        //0x5C (bomb being chased, -1 = none)
    s16 aiPlayer;      //0x5E (player being chased, -1 = none)
    s16 aiTimer;       //0x60
    s16 unk62;         //0x62
    s32 stkX;          //0x64
    s32 stkY;          //0x68
    s32 btnDown;       //0x6C
    s32 unk70;         //0x70
} M564Player;

// Bomb work (15 of them, lbl_1_bss_1E8)
typedef struct M564Bomb_s {
    MGACTOR *actor;    //0x00
    s16 unk4;          //0x04 (model id)
    s16 unk6;          //0x06 (shadow model id)
    s16 mot[3];        //0x08
    s16 unkE;          //0x0E (current motion)
    s16 idx;           //0x10
    s16 unk12;
    s16 type;          //0x14
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    f32 unk28;
    s16 unk2C;
    f32 unk30;
    Vec explPos;       //0x34
    Vec pos;           //0x40
    Vec dest;          //0x4C
    s32 unk58;
} M564Bomb;

extern Point3d lbl_1_data_D8;
extern M564Player *lbl_1_bss_100[4];
extern M564Bomb *lbl_1_bss_1E8[15];
extern s32 lbl_1_bss_24;
extern M564CamParam lbl_1_bss_44;
extern HUPROCESS *lbl_1_bss_F8;
extern s16 lbl_1_bss_8C[0x10];

// m564.c
void fn_1_118C(Point3d *center, f32 minR, f32 maxR, Point3d *out);
f32 fn_1_12D4(Point3d *a, Point3d *b);
f32 fn_1_1338(f32 from, f32 to);
f32 fn_1_13A4(Point3d *a, Point3d *b);
f32 fn_1_13F0(Point3d *a, Point3d *b, Point3d *out);
s16 fn_1_1448(Point3d *arg0);
void fn_1_14D0(Point3d *arg0, s16 arg1);
void fn_1_36E0(M564Player *arg0, s16 arg1);
s32 fn_1_37AC(Point3d *arg0, Point3d *arg1, Point3d *arg2, f32 farg0);
f32 fn_1_38D0(f32 farg0, f32 farg1, f32 farg2);

// com.c
void fn_1_9AC0(M564Player *player);
void fn_1_9ADC(M564Player *player);

// player.c
void fn_1_3E7C(void);
void fn_1_4204(MGPLAYER *player, s16 motNo);
void fn_1_43E0(MGPLAYER *player, s16 mode);
s32 fn_1_5E5C(s16 no);

// bomb.c
s16 fn_1_8340(Point3d *pos, f32 rotY);
s32 fn_1_8D60(s16 no);
s32 fn_1_902C(Point3d *pos, Point3d *out);
void fn_1_7404(M564Bomb *bomb);
s32 fn_1_8558(Point3d *pos, f32 radius, f32 height);
void fn_1_86D8(s16 bombNo, s16 playerNo);
void fn_1_87B4(s16 bombNo, s16 playerNo);
void fn_1_89EC(s16 bombNo);

#endif

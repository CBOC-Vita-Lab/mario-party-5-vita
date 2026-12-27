#ifndef _M514DLL_H
#define _M514DLL_H

#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"

// m514.c
extern s32 lbl_1_bss_4;
s16 fn_1_16DC(void);
s32 fn_1_16EC(s32 idx);
void fn_1_1824(s32 playerNo);
void fn_1_1838(s32 playerNo, s32 charNo, s32 other);
void fn_1_1870(s32 playerNo);
void fn_1_1890(s32 playerNo);
s32 fn_1_1904(float x);
s32 fn_1_1960(Vec *pos);
s32 fn_1_19F4(Vec *pos);
void fn_1_1A18(s32 sfxId, Vec *pos);
float fn_1_1BCC(float a, float b, float c);
float fn_1_1CE8(float a, float b);
void fn_1_1D9C(HUPROCESS *process);
void fn_1_1EA0(void);

// effect.c
void fn_1_5B04(HUPROCESS *process);
void fn_1_5B8C(void);
s32 fn_1_79F8(Vec *pos, float size);
void fn_1_7B14(s32 no);
void fn_1_7B8C(s32 no);
void fn_1_7C10(s32 no, Vec *pos);
void fn_1_80C0(Vec *pos, float size);
void fn_1_8228(s32 no);

// object.c
typedef struct M514MotDef_s {
    /* 0x0 */ s32 dataNum; // -1: none, -2: end
    /* 0x4 */ float speed;
    /* 0x8 */ u32 attr;
} M514MotDef; // size 0xC

typedef struct M514ObjDef_s {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 type2; // index into lbl_1_data_45C
    /* 0x08 */ s32 modelNum;
    /* 0x0C */ M514MotDef *mot;
    /* 0x10 */ Vec *pos;
    /* 0x14 */ float rotY;
    /* 0x18 */ OMOBJFUNC func;
} M514ObjDef; // size 0x1C

typedef struct M514Obj_s {
    /* 0x00 */ M514ObjDef *def;
    /* 0x04 */ u32 state;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 motNo;
    /* 0x14 */ s32 sfx0;
    /* 0x18 */ s32 sfx1;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec vel;
    /* 0x34 */ Vec rot;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48[4];
} M514Obj; // size 0x58

s32 fn_1_1814(void);
void fn_1_1AF4(s32 sfxId, Vec *pos);
extern OMOBJ *lbl_1_bss_208;
s32 fn_1_50E4(void);
void fn_1_4270(HUPROCESS *process);
void fn_1_4344(void);

// stage.c
extern Vec lbl_1_data_4C4;
void fn_1_510C(HUPROCESS *process);
void fn_1_51BC(void);

// player.c
s32 fn_1_1704(u32 charNo);
s32 fn_1_41C4(u32 grp);
float fn_1_4238(s32 playerNo);

// score.c
void fn_1_8268(HUPROCESS *process);
void fn_1_8300(void);
s32 fn_1_95BC(s32 playerNo);
float fn_1_9688(void);
s32 fn_1_9820(void);
void fn_1_98F4(void);
void fn_1_9334(void);
void fn_1_9570(s32 playerNo, float value);
void fn_1_8180(Vec *pos);
float fn_1_9794(void);
float fn_1_95F4(s32 playerNo);

#endif

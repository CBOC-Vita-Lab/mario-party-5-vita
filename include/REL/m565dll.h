#ifndef _M565DLL_H
#define _M565DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"

typedef struct M565Work_s M565Work;
typedef struct M565Game_s M565Game;
typedef struct M565PukuItem_s M565PukuItem;
typedef struct M565Puku_s M565Puku;
typedef struct M565Stage_s M565Stage;
typedef struct M565Player_s M565Player;

// com.c work (computer-player AI), size 0x54, at M565Player +0x20
typedef struct M565Com_s {
    /* 0x00 */ M565Player *player;
    /* 0x04 */ s32 active; // GwPlayerConf[].type (nonzero = computer controlled)
    /* 0x08 */ u16 dif; // 0 = hardest .. 3 = easiest
    /* 0x0A */ u16 pad0A;
    /* 0x0C */ M565Player *target;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 atkTimer;
    /* 0x14 */ u16 action;
    /* 0x16 */ u16 step;
    /* 0x18 */ u16 moveMode;
    /* 0x1A */ s16 pad1A;
    /* 0x1C */ s32 actTime;
    /* 0x20 */ s16 prio;
    /* 0x22 */ s16 goalCol;
    /* 0x24 */ s16 goalRow;
    /* 0x26 */ s16 stepCol;
    /* 0x28 */ s16 stepRow;
    /* 0x2A */ s16 pad2A;
    /* 0x2C */ s32 jumpSet;
    /* 0x30 */ s32 dbg30; // debug source line of the last step decision
    /* 0x34 */ s32 dbg34;
    /* 0x38 */ float velX;
    /* 0x3C */ float velZ;
    /* 0x40 */ s32 faceTarget;
    /* 0x44 */ s32 btnDown;
    /* 0x48 */ s32 stkX;
    /* 0x4C */ s32 stkY;
    /* 0x50 */ s32 btn;
} M565Com;

// light.c work (size 8) at M565Game +0x3640
typedef struct M565Light_s {
    /* 0x00 */ M565Game *game;
    /* 0x04 */ s16 lightId;
    /* 0x06 */ s16 unk6;
} M565Light;

// back.c work, size 0x2C at M565Game +0x2B8
typedef struct M565Back_s {
    /* 0x00 */ M565Game *game;
    /* 0x04 */ s32 frame;
    /* 0x08 */ s16 mdl8;
    /* 0x0A */ s16 mdlA;
    /* 0x0C */ s16 mdlC;
    /* 0x0E */ s16 mdlE;
    /* 0x10 */ s16 mdl10;
    /* 0x12 */ s16 mot12;
    /* 0x14 */ s16 mot14;
    /* 0x16 */ s16 mot16;
    /* 0x18 */ s16 mot18;
    /* 0x1A */ s16 mot1A;
    /* 0x1C */ s16 mdl1C;
    /* 0x1E */ s16 mdl1E;
    /* 0x20 */ s16 mdl20;
    /* 0x22 */ s16 mdl22;
    /* 0x24 */ s16 mot24;
    /* 0x26 */ s16 mot26;
    /* 0x28 */ s16 mot28;
    /* 0x2A */ s16 pad2A;
} M565Back;

// intrusive list used by m565.c (header 0xC, node 0x10)
typedef struct M565Node_s M565Node;
typedef struct M565List_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ M565Node *head;
    /* 0x08 */ M565Node *tail;
} M565List;
struct M565Node_s {
    /* 0x00 */ void *data;
    /* 0x04 */ M565Node *next;
    /* 0x08 */ M565Node *prev;
    /* 0x0C */ M565List *list;
};

// stage.c cell template (lbl_1_data_58), size 0x18
typedef struct M565CellInit_s {
    /* 0x00 */ u16 state; // 0x64 = solid, 0 = no cell
    /* 0x02 */ u16 unk2; // unknown use, always 0
    /* 0x04 */ s32 mdlNum; // data number of the tile model
    /* 0x08 */ s32 mdl2Num; // data number of the second model
    /* 0x0C */ u16 flag;
    /* 0x0E */ s16 pad0E;
    /* 0x10 */ float offX;
    /* 0x14 */ float offZ;
} M565CellInit;

// stage.c cell, size 0x7C
// state: 0x64 solid, 0x65 warning (timer counts down), 0x66 falling, 1 gone, 0 none
typedef struct M565Cell_s {
    /* 0x00 */ M565Stage *stage;
    /* 0x04 */ u16 state;
    /* 0x06 */ s16 flag;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 timer;
    /* 0x0E */ s16 col;
    /* 0x10 */ s16 row;
    /* 0x12 */ s16 mdl;
    /* 0x14 */ s16 mdl2;
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ Vec pos;
    /* 0x24 */ float unk24;
    /* 0x28 */ float unk28;
    /* 0x2C */ s16 nearCnt;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s32 mark;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ M565PukuItem *unk38;
    /* 0x3C */ M565Node nodeFall;
    /* 0x4C */ M565Node node4C;
    /* 0x5C */ M565Node node;
    /* 0x6C */ M565Node nodeGroup;
} M565Cell;

// stage.c effect slot, size 8 (stage +0x3074)
typedef struct M565StageFx_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s16 mdl;
    /* 0x06 */ s16 motion;
} M565StageFx;

// stage.c work, size 0x335C at M565Game +0x2E4
struct M565Stage_s {
    /* 0x0000 */ M565Game *game;
    /* 0x0004 */ M565Cell cell[10][10];
    /* 0x3074 */ M565StageFx fx[10];
    /* 0x30C4 */ M565Cell *pick[2];
    /* 0x30CC */ s32 changed;
    /* 0x30D0 */ s32 unk30D0;
    /* 0x30D4 */ M565List fallList;
    /* 0x30E0 */ M565List list0;
    /* 0x30EC */ M565List list;
    /* 0x30F8 */ M565List group[50];
    /* 0x3350 */ u16 groupCnt;
    /* 0x3352 */ u16 groupMax;
    /* 0x3354 */ s32 seId;
    /* 0x3358 */ s32 seTimer;
};

// puku2.c item, size 0x5C
struct M565PukuItem_s {
    /* 0x00 */ M565Puku *puku;
    /* 0x04 */ s32 active;
    /* 0x08 */ s16 mdl8; // type != 0 (large)
    /* 0x0A */ s16 mdlA; // type == 0 (small)
    /* 0x0C */ s16 motion;
    /* 0x0E */ s16 pad0E;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ s32 type;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ M565Cell *unk34;
    /* 0x38 */ Vec start;
    /* 0x44 */ Vec end;
    /* 0x50 */ float unk50;
    /* 0x54 */ s32 time;
    /* 0x58 */ s32 unk58;
};

// puku2.c work, size 0x1D8 at M565Game +0x3648
struct M565Puku_s {
    /* 0x000 */ M565Game *game;
    /* 0x004 */ M565PukuItem item[5];
    /* 0x1D0 */ s16 unk1D0;
    /* 0x1D2 */ s16 unk1D2;
    /* 0x1D4 */ s16 unk1D4;
    /* 0x1D6 */ s16 unk1D6;
};

// Per-player work, size 0xAC (player.c)
struct M565Player_s {
    /* 0x00 */ M565Game *game;
    /* 0x04 */ MGPLAYER *mgPlayer;
    /* 0x08 */ s16 no;
    /* 0x0A */ s16 pad0A;
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s16 mdlId;
    /* 0x12 */ s16 motion[7];
    /* 0x20 */ M565Com com;
    /* 0x74 */ Vec *pos;
    /* 0x78 */ Vec *rot;
    /* 0x7C */ float angle;
    /* 0x80 */ M565Player *unk80; // nearest other player
    /* 0x84 */ float unk84;
    /* 0x88 */ s16 gridX;
    /* 0x8A */ s16 gridZ;
    /* 0x8C */ float unk8C;
    /* 0x90 */ s32 fallen;
    /* 0x94 */ s32 ctrlOn;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ float fallVel;
    /* 0xA0 */ s16 effMdl;
    /* 0xA2 */ s16 effMotion;
    /* 0xA4 */ s32 effActive;
    /* 0xA8 */ s32 unkA8;
};

// Game state, size 0x3858 (object.c), at M565Work +0x18
struct M565Game_s {
    /* 0x0000 */ M565Work *work;
    /* 0x0004 */ s32 unk4;
    /* 0x0008 */ M565Player player[4];
    /* 0x02B8 */ M565Back back;
    /* 0x02E4 */ M565Stage stage;
    /* 0x3640 */ M565Light light;
    /* 0x3648 */ M565Puku puku;
    /* 0x3820 */ s16 mdlId;
    /* 0x3822 */ s16 motId;
    /* 0x3824 */ s32 unk3824;
    /* 0x3828 */ s32 unk3828;
    /* 0x382C */ Vec center;
    /* 0x3838 */ Vec shake;
    /* 0x3844 */ s32 shakeTime;
    /* 0x3848 */ float shakeAmp;
    /* 0x384C */ float shakeDecay;
    /* 0x3850 */ float shakeStep;
    /* 0x3854 */ float shakePhase;
};

// Top-level work, size 0x3880 (lbl_1_bss_0 in m565.c)
struct M565Work_s {
    /* 0x00 */ OMOBJMAN *objman;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 frame;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 mode;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ M565Game game;
    /* 0x3870 */ s32 unk3870;
    /* 0x3874 */ s32 mesId;
    /* 0x3878 */ s32 bgmStream;
    /* 0x387C */ s32 unk387C;
};

// main.c
void fn_1_E48(M565Work *work, OMOBJMAN *objman);
void fn_1_F48(M565Work *work);
s32 fn_1_FA8(M565Work *work, s32 arg1);
s32 fn_1_104C(M565Work *work);
s32 fn_1_1074(M565Work *work);
s32 fn_1_10E0(M565Work *work);

// m565.c
extern M565Work *lbl_1_bss_0;
void fn_1_0(M565List *list);
void fn_1_30(M565List *list);
void fn_1_A0(M565List *list, M565Node *node, void *data);
void fn_1_E4(M565List *list, M565Node *node);
float fn_1_8F4(float cur, float target, float rate);
void fn_1_A10(Vec *pos, float *vol, float *pan);
s32 fn_1_C18(s32 seNo);
void fn_1_C40(s32 seNo);
void fn_1_C68(s32 seNo, s32 speed);
void fn_1_CF8(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_D50(s16 streamId);
void fn_1_D78(s32 streamNo, s32 speed);
void fn_1_DA8(void);
s32 fn_1_DC8(s16 streamId);
s32 fn_1_DF0(s16 streamId);
s32 fn_1_E18(s16 streamId, s16 chanNo);

// back.c
void fn_1_3690(M565Back *back, M565Game *game);
void fn_1_3E54(M565Back *back);
void fn_1_3F14(M565Back *back);

// object.c
void fn_1_25B4(M565Game *game, M565Work *work);
void fn_1_2A94(M565Game *game);
s32 fn_1_2B20(M565Game *game);
M565PukuItem *fn_1_3284(M565Game *game, s32 arg1, float angle, float scale);
void fn_1_351C(M565Game *game);
void fn_1_366C(M565Game *game, s32 time, float amp, float decay, float step);

// player.c
void fn_1_78BC(M565Player *player, s32 no, M565Game *game);
void fn_1_7B8C(M565Player *player);
s32 fn_1_7BDC(M565Player *player);
void fn_1_8984(M565Player *player, s32 arg1);
void fn_1_89D4(M565Player *player, s32 arg1, float angle);

// opening.c / ending.c
s32 fn_1_E740(M565Work *work);
s32 fn_1_EE4C(M565Work *work);

// puku2.c
void fn_1_8AD0(M565Puku *puku, M565Game *game);
void fn_1_8B44(M565Puku *puku);
void fn_1_8BA8(M565Puku *puku);
M565PukuItem *fn_1_8C70(M565Puku *puku, Vec *start, Vec *end, s32 type, float arg);

#endif

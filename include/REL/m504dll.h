#ifndef _M504DLL_H
#define _M504DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"

// light.c work (size 8)
typedef struct M504Light_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 lightId;
    /* 0x06 */ s16 unk6;
} M504Light;

// camera.c work (size 0xB0)
typedef struct M504Camera_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 camNo;
    /* 0x08 */ char unk8[4];
    /* 0x0C */ Vec posGoal;
    /* 0x18 */ Vec lookGoal;
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec look;
    /* 0x3C */ Vec posOfs;
    /* 0x48 */ Vec lookOfs;
    /* 0x54 */ Vec up;
    /* 0x60 */ float rate;
    /* 0x64 */ u16 shakeAxis;
    /* 0x66 */ char unk66[2];
    /* 0x68 */ s32 shakeTime;
    /* 0x6C */ float shakeAmp;
    /* 0x70 */ float shakeDecay;
    /* 0x74 */ float shakeSpeed;
    /* 0x78 */ float shakePhase;
    /* 0x7C */ float t;
    /* 0x80 */ Vec pos0;
    /* 0x8C */ Vec look0;
    /* 0x98 */ Vec pos1;
    /* 0xA4 */ Vec look1;
} M504Camera;

typedef struct M504Node_s M504Node;
typedef struct M504Input_s M504Input;
typedef struct M504Char_s M504Char;
typedef struct M504Slot_s M504Slot;
typedef struct M504Game_s M504Game;
typedef struct M504Wanwan_s M504Wanwan;

// route segment (data table in input.c): count points follow
typedef struct M504Path_s {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 pad;
    /* 0x04 */ Vec pts[1]; // really [count]
} M504Path;

// route graph node (data table in input.c); numNext entries in next[]
struct M504Node_s {
    /* 0x00 */ M504Path *pathA;
    /* 0x04 */ M504Path *pathB;
    /* 0x08 */ u16 numNext;
    /* 0x0A */ u16 useCount;
    /* 0x0C */ M504Node *next[1]; // really [numNext]
};

// com.c work (size 0x24), at M504Input+4
typedef struct M504Com_s {
    /* 0x00 */ M504Input *input;
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 pathIdx;
    /* 0x08 */ M504Node *node;
    /* 0x0C */ s32 wait;
    /* 0x10 */ s32 isCom;
    /* 0x14 */ u16 level; // 0 hardest .. 3 easiest
    /* 0x16 */ char unk16[2];
    /* 0x18 */ Vec dir;
} M504Com;

// input.c work (size 0x40), at M504Char+0x20
struct M504Input_s {
    /* 0x00 */ M504Char *chr;
    /* 0x04 */ M504Com com;
    /* 0x28 */ s32 padNo;
    /* 0x2C */ s32 btn;
    /* 0x30 */ s32 btnDown;
    /* 0x34 */ s8 stkX;
    /* 0x35 */ s8 stkY;
    /* 0x36 */ u16 btnRep;
    /* 0x38 */ s8 subStkX;
    /* 0x39 */ s8 subStkY;
    /* 0x3A */ u8 trigL;
    /* 0x3B */ u8 trigR;
    /* 0x3C */ u8 dStk;
    /* 0x3D */ u8 dStkRep;
    /* 0x3E */ char unk3E[2];
};

// wanwan (Chain Chomp) work (wanwan.c), size 0x80, at M504Slot+0xDC
struct M504Wanwan_s {
    /* 0x00 */ M504Slot *slot;
    /* 0x04 */ u16 state;
    /* 0x06 */ u16 timer;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 level;
    /* 0x0C */ s16 mdl;
    /* 0x0E */ s16 mtn[10]; // 0x0E..0x20
    /* 0x22 */ char unk22[2];
    /* 0x24 */ s32 stopFlag;
    /* 0x28 */ s16 effMdlA;
    /* 0x2A */ s16 effMtnA;
    /* 0x2C */ s32 effActA;
    /* 0x30 */ s16 effMdlB;
    /* 0x32 */ s16 effMtnB;
    /* 0x34 */ s32 effActB;
    /* 0x38 */ Vec pos;
    /* 0x44 */ Vec rot;
    /* 0x50 */ Vec vel;
    /* 0x5C */ Vec ofs;
    /* 0x68 */ float unk68;
    /* 0x6C */ float unk6C;
    /* 0x70 */ float unk70;
    /* 0x74 */ float unk74;
    /* 0x78 */ float dir;
    /* 0x7C */ s32 soundOn;
};

// stage work (stage.c), size 0x260, at M504Slot+0x15C
typedef struct M504Stage_s M504Stage;

// collision wall / obstacle (size 0x30). kind 1: circle (p0 centre, p1.x radius); else box (p0/p1 = min/max corners, x/z used)
typedef struct M504StageWall_s {
    /* 0x00 */ M504Stage *stage;
    /* 0x04 */ s16 mdl;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s32 hidden;
    /* 0x0C */ s32 active;
    /* 0x10 */ u16 kind;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ Vec p0;
    /* 0x20 */ Vec p1;
    /* 0x2C */ s32 noCollide;
} M504StageWall;

struct M504Stage_s {
    /* 0x000 */ M504Slot *slot;
    /* 0x004 */ s16 mdl4;
    /* 0x006 */ s16 mdl6;
    /* 0x008 */ s16 mdl8;
    /* 0x00A */ char unkA[2];
    /* 0x00C */ s16 mdlC;
    /* 0x00E */ s16 mdlE;
    /* 0x010 */ s16 mdl10;
    /* 0x012 */ s16 mdl12;
    /* 0x014 */ s16 mdl14;
    /* 0x016 */ s16 mdl16;
    /* 0x018 */ s16 mdl18;
    /* 0x01A */ s16 mdl1A;
    /* 0x01C */ s16 mdl1C;
    /* 0x01E */ s16 mdl1E;
    /* 0x020 */ s16 mdl20;
    /* 0x022 */ s16 mdlBody;
    /* 0x024 */ s16 mtnBody[3];
    /* 0x02A */ u16 bodyState;
    /* 0x02C */ s16 bodyTimer;
    /* 0x02E */ s16 mdlA[3];
    /* 0x034 */ s16 mtnA[7];
    /* 0x042 */ u16 stateA[3];
    /* 0x048 */ char unk48[2];
    /* 0x04A */ s16 mdl4A;
    /* 0x04C */ s16 mdl4C;
    /* 0x04E */ s16 mdl4E;
    /* 0x050 */ s16 mdl50;
    /* 0x052 */ s16 mtn52;
    /* 0x054 */ s16 mtn54;
    /* 0x056 */ s16 mtn56;
    /* 0x058 */ s16 mtn58;
    /* 0x05A */ char unk5A[2];
    /* 0x05C */ s32 sfxId;
    /* 0x060 */ s16 mdl60;
    /* 0x062 */ s16 mdl62;
    /* 0x064 */ s16 mdl64;
    /* 0x066 */ s16 mtn66;
    /* 0x068 */ s16 mtn68;
    /* 0x06A */ s16 mtn6A;
    /* 0x06C */ u16 state6C;
    /* 0x06E */ u16 state6E;
    /* 0x070 */ char unk70[2];
    /* 0x072 */ s16 mdl72;
    /* 0x074 */ s16 mtn74;
    /* 0x076 */ s16 mtn76;
    /* 0x078 */ u16 state78;
    /* 0x07A */ char unk7A[2];
    /* 0x07C */ M504StageWall walls[10];
    /* 0x25C */ char unk25C[4];
};

// wall definition table entry (data in player.c), size 0x20
typedef struct M504WallDef_s {
    /* 0x00 */ s16 mdlIdx;
    /* 0x02 */ u16 kind;
    /* 0x04 */ Vec p0;
    /* 0x10 */ Vec p1;
    /* 0x1C */ s32 noCollide;
} M504WallDef;

typedef struct M504WallTable_s {
    /* 0x000 */ M504WallDef def[10];
    /* 0x140 */ s16 idxMap[14];
} M504WallTable;

// player character (player.c), size 0xD4, at M504Slot+8
struct M504Char_s {
    /* 0x00 */ M504Slot *slot;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 state;
    /* 0x08 */ u16 sub;
    /* 0x0A */ u16 timer;
    /* 0x0C */ s32 playerNo;
    /* 0x10 */ s32 charNo;
    /* 0x14 */ s32 grp;
    /* 0x18 */ OMOBJ *obj;
    /* 0x1C */ s32 loop;
    /* 0x20 */ M504Input input;
    /* 0x60 */ Vec pos;
    /* 0x6C */ Vec vel;
    /* 0x78 */ float speed;
    /* 0x7C */ float dir;
    /* 0x80 */ float rotY;
    /* 0x84 */ float dirTarget;
    /* 0x88 */ s16 mtnCur;
    /* 0x8A */ s16 mtnReq;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ u16 idleCnt;
    /* 0x92 */ char unk92[2];
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ u16 jumpPhase;
    /* 0x9E */ u16 jumpTime;
    /* 0xA0 */ Vec jumpStart;
    /* 0xAC */ Vec jumpMid;
    /* 0xB8 */ Vec jumpEnd;
    /* 0xC4 */ s32 stopFlag;
    /* 0xC8 */ s16 mdl;
    /* 0xCA */ s16 mtn;
    /* 0xCC */ s16 mdlHook;
    /* 0xCE */ char unkCE[2];
    /* 0xD0 */ s32 goal;
};

// per-player slot (stage.c fn_1_23DC), size 0x474, at M504Game+0x40+i*0x474
struct M504Slot_s {
    /* 0x000 */ M504Game *game;
    /* 0x004 */ s32 idx;
    /* 0x008 */ M504Char chr;
    /* 0x0DC */ M504Wanwan wanwan;
    /* 0x15C */ M504Stage stage;
    /* 0x3BC */ M504Camera cam;
    /* 0x46C */ s32 teamFlag;
    /* 0x470 */ MGTIMER *timer;
};

// game work (m504.c), size 0x1238
struct M504Game_s {
    /* 0x0000 */ OMOBJMAN *objman;
    /* 0x0004 */ char unk4[6];
    /* 0x000A */ u16 step;
    /* 0x000C */ s32 unkC;
    /* 0x0010 */ u16 timer;
    /* 0x0012 */ s16 mdl[19];
    /* 0x0038 */ M504Light light;
    /* 0x0040 */ M504Slot slot[4];
    /* 0x1210 */ s32 unk1210;
    /* 0x1214 */ s32 winner;
    /* 0x1218 */ s32 endFlag;
    /* 0x121C */ s16 esp1;
    /* 0x121E */ s16 esp2;
    /* 0x1220 */ s32 mesId;
    /* 0x1224 */ char unk1224[8];
    /* 0x122C */ s32 unk122C;
    /* 0x1230 */ s32 jingleId;
    /* 0x1234 */ s32 sfxId;
};

#endif

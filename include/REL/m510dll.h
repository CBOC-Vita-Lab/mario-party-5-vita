#ifndef _M510DLL_H
#define _M510DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/mg/score.h"

typedef struct M510Game_s M510Game;
typedef struct M510Player_s M510Player;
typedef struct M510PlayerModel_s M510PlayerModel;

// light.c work (size 8), at M510Game+0x24D8
typedef struct M510Light_s {
    /* 0x00 */ M510Game *game;
    /* 0x04 */ s16 lightId;
    /* 0x06 */ s16 unk6;
} M510Light;

// score.c work (size 0x28), at M510Game+0x24E0 and M510Player+0x850
typedef struct M510Score_s {
    /* 0x00 */ void *owner;
    /* 0x04 */ u16 type; // 0 player, 1 record/count, 2 other
    /* 0x06 */ s16 slot;
    /* 0x08 */ s16 winId;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ MGSCORE *mgScore;
    /* 0x10 */ s16 espA;
    /* 0x12 */ s16 espB;
    /* 0x14 */ s16 espC;
    /* 0x16 */ char unk16[2];
    /* 0x18 */ float scale;
    /* 0x1C */ s32 scaleDir;
    /* 0x20 */ s32 pulse;
    /* 0x24 */ s16 value;
    /* 0x26 */ char unk26[2];
} M510Score;

// camera.c work (size 0x64), at M510Game+0x2474
typedef struct M510Camera_s {
    /* 0x00 */ M510Game *game;
    /* 0x04 */ s32 camNo;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec posCur;
    /* 0x24 */ Vec at;
    /* 0x30 */ Vec atCur;
    /* 0x3C */ Vec shakePos;
    /* 0x48 */ Vec shakeAt;
    /* 0x54 */ Vec up;
    /* 0x60 */ float smooth;
} M510Camera;

// crowd member (stage.c), size 0x20, M510Stage+0x10 + i*0x20
typedef struct M510Fan_s {
    /* 0x00 */ struct M510Stage_s *stage;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ u16 type;
    /* 0x0A */ s16 mdlId;
    /* 0x0C */ s16 mtnIdle;
    /* 0x0E */ s16 mtnCheer;
    /* 0x10 */ s16 mtnShift;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ Vec pos;
} M510Fan;

// scoreboard digit (stage.c), size 0x24
typedef struct M510Digit_s {
    /* 0x00 */ struct M510Stage_s *stage;
    /* 0x04 */ char unk4[4];
    /* 0x08 */ s16 mdlId;
    /* 0x0A */ s16 mtnId[10];
    /* 0x1E */ s16 cur;
    /* 0x20 */ s16 target;
    /* 0x22 */ char unk22[2];
} M510Digit;

// stage.c work (size 0x258), at M510Game+0x221C
typedef struct M510Stage_s {
    /* 0x000 */ M510Game *game;
    /* 0x004 */ char unk4[4];
    /* 0x008 */ s16 mdlA;
    /* 0x00A */ s16 mdlB;
    /* 0x00C */ s16 mdlC;
    /* 0x00E */ s16 mtnC;
    /* 0x010 */ M510Fan fan[16];
    /* 0x210 */ M510Digit digit[2]; // ones, tens
} M510Stage;

// ball path (ball_path.c), size 0x1E4
typedef struct M510Path_s {
    /* 0x000 */ s16 count;
    /* 0x002 */ char unk2[2];
    /* 0x004 */ Vec pts[24];
    /* 0x124 */ s32 dur[24];
    /* 0x184 */ s32 cum[24];
} M510Path;

// one flying ball (ball.c), size 0x250
typedef struct M510BallItem_s {
    /* 0x000 */ struct M510Ball_s *ball;
    /* 0x004 */ u16 state;
    /* 0x006 */ s16 timer;
    /* 0x008 */ s16 idx;
    /* 0x00A */ char unkA[2];
    /* 0x00C */ s32 active;
    /* 0x010 */ Vec pos;
    /* 0x01C */ Vec prev;
    /* 0x028 */ char unk28[0x30];
    /* 0x058 */ s16 kind;
    /* 0x05A */ s16 mdlA;
    /* 0x05C */ s16 mdlB;
    /* 0x05E */ char unk5E[2];
    /* 0x060 */ M510Path path;
    /* 0x244 */ s16 step;
    /* 0x246 */ s16 t;
    /* 0x248 */ s16 hitFrame;
    /* 0x24A */ char unk24A[2];
    /* 0x24C */ M510Fan *target;
} M510BallItem;

// ball.c work (size 0x6FC), at M510Player+0x154
typedef struct M510Ball_s {
    /* 0x000 */ M510Player *player;
    /* 0x004 */ M510BallItem item[3];
    /* 0x6F4 */ s16 count;
    /* 0x6F6 */ s16 mdlA;
    /* 0x6F8 */ s16 mdlB;
    /* 0x6FA */ s16 mtnB;
    /* 0x6FC */ char end[0];
} M510Ball;

// com.c work (pad.c), size 0x68, at M510Input+4
typedef struct M510Com_s {
    /* 0x00 */ struct M510Input_s *input;
    /* 0x04 */ u16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s32 type; // GwPlayerConf.type, nonzero for COM
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u16 level; // 0 hardest .. 3 easiest
    /* 0x12 */ char unk12[0x1A];
    /* 0x2C */ s16 plan[30]; // 0 let it pass, 1 swing, 2 fake
} M510Com;

// pad input (pad.c), size 0x84, at M510PlayerModel+0x2C
typedef struct M510Input_s {
    /* 0x00 */ M510PlayerModel *model;
    /* 0x04 */ M510Com com;
    /* 0x6C */ s32 padNo;
    /* 0x70 */ s32 btn;
    /* 0x74 */ s32 btnDown;
    /* 0x78 */ s8 stkX;
    /* 0x79 */ s8 stkY;
    /* 0x7A */ u16 btnRep;
    /* 0x7C */ s8 subX;
    /* 0x7D */ s8 subY;
    /* 0x7E */ u8 trigL;
    /* 0x7F */ u8 trigR;
    /* 0x80 */ u8 dstk;
    /* 0x81 */ u8 dstkRep;
    /* 0x82 */ char unk82[2];
} M510Input;

// playermodel.c work (size 0x110), at M510Player+8
struct M510PlayerModel_s {
    /* 0x000 */ M510Player *player;
    /* 0x004 */ u16 state;
    /* 0x006 */ s16 timer;
    /* 0x008 */ s16 slot;
    /* 0x00A */ char unkA[2];
    /* 0x00C */ s32 charNo;
    /* 0x010 */ s32 grp;
    /* 0x014 */ OMOBJ *obj;
    /* 0x018 */ s16 mdlId;
    /* 0x01A */ char unk1A[0x12];
    /* 0x02C */ M510Input input;
    /* 0x0B0 */ s16 mtnCur;
    /* 0x0B2 */ s16 mtnNext;
    /* 0x0B4 */ s32 loop;
    /* 0x0B8 */ Vec pos;
    /* 0x0C4 */ Vec rot;
    /* 0x0D0 */ HuVecF *pPos;
    /* 0x0D4 */ HuVecF *pRot;
    /* 0x0D8 */ s16 batMdl;
    /* 0x0DA */ char unkDA[2];
    /* 0x0DC */ float angCur;
    /* 0x0E0 */ float angPrev;
    /* 0x0E4 */ char unkE4[0xC];
    /* 0x0F0 */ Vec hand;
    /* 0x0FC */ s32 enable;
    /* 0x100 */ s32 swingReq;
    /* 0x104 */ s32 winner; // ending.c: set for top scorers
    /* 0x108 */ s16 mdl2;
    /* 0x10A */ s16 mtn2;
    /* 0x10C */ s32 flag2;
};

// pitch.c work (size 0x3C), at M510Player+0x118
typedef struct M510Pitch_s {
    /* 0x00 */ M510Player *player;
    /* 0x04 */ u16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 mdlA;
    /* 0x0A */ s16 mtnA;
    /* 0x0C */ s16 mdlB;
    /* 0x0E */ char unkE[2];
    /* 0x10 */ Vec pos;
    /* 0x1C */ float rot;
    /* 0x20 */ s16 type;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ s32 request;
    /* 0x28 */ Vec hand;
    /* 0x34 */ float spread;
    /* 0x38 */ s32 sfxId;
} M510Pitch;

// player work (size 0x880), M510Game+0x1C + i*0x880
struct M510Player_s {
    /* 0x000 */ M510Game *game;
    /* 0x004 */ s16 idx;
    /* 0x006 */ char unk6[2];
    /* 0x008 */ M510PlayerModel model;
    /* 0x118 */ M510Pitch pitch;
    /* 0x154 */ M510Ball ball;
    /* 0x850 */ M510Score score;
    /* 0x878 */ s16 mdlId;
    /* 0x87A */ s16 mtnId;
    /* 0x87C */ s32 unk87C;
    /* 0x880 */ char end[0];
};

// ending.c: crowd member (stride 0x18), M510End.small[]
typedef struct M510EndSmall_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 timer;
    /* 0x04 */ s32 active;
    /* 0x08 */ s16 idx;
    /* 0x0A */ s16 mdlId;
    /* 0x0C */ Vec pos;
} M510EndSmall;

// ending.c: crowd member (stride 0x20), M510End.tile[]
typedef struct M510EndTile_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 timer;
    /* 0x04 */ s32 active;
    /* 0x08 */ s16 idx;
    /* 0x0A */ s16 mdlId;
    /* 0x0C */ Vec pos;
    /* 0x18 */ float dir;
    /* 0x1C */ float speed;
} M510EndTile;

// main work (size 0x2540)
struct M510Game_s {
    /* 0x0000 */ OMOBJMAN *objman;
    /* 0x0004 */ char unk4[4];
    /* 0x0008 */ s32 frame;
    /* 0x000C */ u16 mode;
    /* 0x000E */ u16 unkE;
    /* 0x0010 */ s32 timer;
    /* 0x0014 */ s32 step;
    /* 0x0018 */ s32 stepTotal;
    /* 0x001C */ M510Player player[4];
    /* 0x221C */ M510Stage stage;
    /* 0x2474 */ M510Camera camera;
    /* 0x24D8 */ M510Light light;
    /* 0x24E0 */ M510Score score;
    /* 0x2508 */ s16 remain;
    /* 0x250A */ u8 sched[30];
    /* 0x2528 */ s16 schedIdx;
    /* 0x252A */ char unk252A[2];
    /* 0x252C */ s32 record;
    /* 0x2530 */ s32 unk2530;
    /* 0x2534 */ s32 isCom;
    /* 0x2538 */ s32 jingleId;
    /* 0x253C */ s32 sfxId;
};


#define M510_CLAMP(x, lo, hi) (((x) > (hi)) ? (hi) : (((x) < (lo)) ? (lo) : (x)))
// wrap an angle in degrees into (-180, 180]
#define M510_ANGLE(x) (((x) > 180.0f) ? ((x) - 360.0f) : (((x) <= -180.0f) ? (360.0f + (x)) : (x)))

#endif

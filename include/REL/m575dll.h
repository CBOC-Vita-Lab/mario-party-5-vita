#ifndef _M575DLL_H
#define _M575DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"

typedef struct M575Player_s M575Player;
typedef struct M575Game_s M575Game;

// light.c work struct (size 0x8)
typedef struct M575Light_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 lightId;
} M575Light;

// score.c work struct (size 0x14)
typedef struct M575Score_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ s16 winId;
    /* 0x08 */ MGSCORE *mgScore;
    /* 0x0C */ s16 espA;
    /* 0x0E */ s16 espB;
    /* 0x10 */ s16 value;
} M575Score;

void fn_1_3A7C(M575Score *score, u16 arg1, s32 arg2);
void fn_1_3CD8(M575Score *score);
void fn_1_3D28(M575Score *score);
void fn_1_3D5C(M575Score *score, s32 arg1);

// tuboeff.c rigid body (size 0xEC)
typedef struct M575Rigid_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u16 type; // 0 = cylinder, else box
    /* 0x08 */ f32 mass;
    /* 0x0C */ Vec inertia;
    /* 0x18 */ Mtx invInertia;
    /* 0x48 */ Mtx rot;
    /* 0x78 */ Mtx rotInv;
    /* 0xA8 */ Vec pos;
    /* 0xB4 */ Vec angMom;
    /* 0xC0 */ Vec unkC0;
    /* 0xCC */ Vec force;
    /* 0xD8 */ Vec torque;
    /* 0xE4 */ f32 unkE4;
    /* 0xE8 */ f32 unkE8;
} M575Rigid;

void fn_1_9320(M575Rigid *rb, u16 type, f32 mass, f32 arg1, f32 arg2);
void fn_1_96F8(M575Rigid *rb);
void fn_1_9728(M575Rigid *rb);
void fn_1_9B58(M575Rigid *rb, Vec *arg1, Vec *arg2);

// ten.c work struct (size 0x118), embedded in M575Player at 0x1A0
typedef struct M575Ten_s {
    /* 0x00 */ M575Player *player;
    /* 0x04 */ s16 modelId;
    /* 0x06 */ s16 motionId;
    /* 0x08 */ Vec *modelPos;
    /* 0x0C */ MtxPtr modelMtx;
    /* 0x10 */ s16 modelId2;
    /* 0x14 */ Vec *model2Pos;
    /* 0x18 */ MtxPtr model2Mtx;
    /* 0x1C */ s16 unk1C;
    /* 0x20 */ f32 angle;
    /* 0x24 */ f32 prevAngle;
    /* 0x28 */ s16 soundTimer;
    /* 0x2C */ M575Rigid rigid;
} M575Ten;

// jugem.c (Lakitu) work struct (size 0x48), embedded in M575Player at 0x1298
typedef struct M575Jugem_s {
    /* 0x00 */ M575Player *player;
    /* 0x04 */ u16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 modelId;
    /* 0x0A */ s16 motIdA;
    /* 0x0C */ s16 motIdC;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec target;
    /* 0x28 */ struct M575Char_s *carried;
    /* 0x2C */ s32 carrying;
    /* 0x30 */ Vec swing;
    /* 0x3C */ Vec hookOfs;
    /* 0x48 */
} M575Jugem;

// coin.c: one coin (size 0x54), 8 of them at M575Coin + 4
typedef struct M575CoinItem_s {
    /* 0x00 */ struct M575Coin_s *coin;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ s16 frame;
    /* 0x08 */ u16 type;
    /* 0x0A */ s16 modelId;
    /* 0x0C */ Vec *pos;
    /* 0x10 */ MtxPtr mtx;
    /* 0x14 */ s32 active;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec goal;
    /* 0x30 */ Vec home;
    /* 0x3C */ f32 launch;
    /* 0x40 */ f32 peakY;
    /* 0x44 */ s32 landed;
    /* 0x48 */ Vec rel;
} M575CoinItem;

// com.c work struct (size 0x4C), embedded in M575Char at 0x2C
typedef struct M575Com_s {
    /* 0x00 */ struct M575Char_s *chara;
    /* 0x04 */ u16 mode;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s32 active;
    /* 0x0C */ s32 enable;
    /* 0x10 */ u16 level;
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ Vec goal;
    /* 0x20 */ Vec wander;
    /* 0x2C */ s32 dashReq;
    /* 0x30 */ s32 dashHold;
    /* 0x34 */ f32 smoothX;
    /* 0x38 */ f32 smoothY;
    /* 0x3C */ s32 btnDown;
    /* 0x40 */ s32 stkX;
    /* 0x44 */ s32 stkY;
    /* 0x48 */ s32 btn;
} M575Com;

// character block (size 0xCC), two per player block at +0x8 and +0xD4 (player.c)
typedef struct M575Char_s {
    /* 0x00 */ M575Player *player;
    /* 0x04 */ u16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ MGPLAYER *mgPlayer;
    /* 0x0C */ s16 side;
    /* 0x0E */ s16 slot;
    /* 0x10 */ s32 charNo;
    /* 0x14 */ s16 modelId;
    /* 0x16 */ s16 motIds[9];
    /* 0x28 */ f32 height;
    /* 0x2C */ M575Com com;
    /* 0x78 */ Vec *pos;
    /* 0x7C */ Vec *rot;
    /* 0x80 */ u8 pad80[4];
    /* 0x84 */ f32 fallVel;
    /* 0x88 */ Vec rel;
    /* 0x94 */ f32 dist;
    /* 0x98 */ M575CoinItem *target;
    /* 0x9C */ f32 targetDist;
    /* 0xA0 */ s32 frame;
    /* 0xA4 */ s32 padOn;
    /* 0xA8 */ s32 fallen;
    /* 0xAC */ s16 fallenTimer;
    /* 0xB0 */ s32 grabbed;
    /* 0xB4 */ s32 airborne;
    /* 0xB8 */ s32 landing;
    /* 0xBC */ f32 prevVelY;
    /* 0xC0 */ Vec push;
} M575Char;

// stage.c: one falling object (size 0x30)
typedef struct M575Stage_s M575Stage;
typedef struct M575StageItem_s {
    /* 0x00 */ M575Stage *stage;
    /* 0x04 */ u16 state;
    /* 0x06 */ s16 index;
    /* 0x08 */ s16 modelId;
    /* 0x0C */ Vec home;
    /* 0x18 */ Vec pos;
    /* 0x24 */ f32 velY;
    /* 0x28 */ f32 rotTarget;
    /* 0x2C */ f32 rot;
} M575StageItem;

// stage.c work struct (size 0xB68), embedded in M575Player at 0x2B8
struct M575Stage_s {
    /* 0x000 */ M575Player *player;
    /* 0x004 */ u8 pad4[4];
    /* 0x008 */ s16 modelId8;
    /* 0x00A */ s16 modelIdA;
    /* 0x00C */ s16 modelIdC;
    /* 0x00E */ s16 modelIdE;
    /* 0x010 */ s16 modelId10;
    /* 0x012 */ s16 modelId12;
    /* 0x014 */ s16 motId14;
    /* 0x016 */ s16 motId16;
    /* 0x018 */ s16 motId18;
    /* 0x01A */ s16 motId1A;
    /* 0x01C */ f32 motTime;
    /* 0x020 */ M575StageItem items[60];
    /* 0xB60 */ s32 itemsActive;
    /* 0xB64 */ u8 padB64[4];
};

void fn_1_3DE0(M575Stage *stage, M575Player *player);
void fn_1_4360(M575Stage *stage);
void fn_1_442C(M575Stage *stage);
s32 fn_1_E424(M575Game *game); // effect.c
void fn_1_E478(void);
void fn_1_E4C8(void);
void fn_1_E55C(s16 arg0, Vec *pos);
void fn_1_EBEC(void);

typedef struct M575CameraData_s {
    /* 0x00 */ M575Player *player;
    /* 0x04 */ s32 cameraBit;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ Vec pos;       // target camera position
    /* 0x18 */ Vec posCur;    // smoothed camera position
    /* 0x24 */ Vec at;        // target look-at
    /* 0x30 */ Vec atCur;     // smoothed look-at
    /* 0x3C */ Vec shakePos;
    /* 0x48 */ Vec shakeAt;
    /* 0x54 */ Vec up;
    /* 0x60 */ f32 smooth;
    /* 0x64 */ s32 shake;
} M575CameraData;

// tubo.c work struct (size 0x14C) and coin.c work struct (size 0x2A8): fields filled in by those units
typedef struct M575Tubo_s {
    /* 0x000 */ M575Player *player;
    /* 0x004 */ u16 state;
    /* 0x006 */ s16 timer;
    /* 0x008 */ s16 modelId;
    /* 0x00A */ u8 padA[2];
    /* 0x00C */ Vec *pos;
    /* 0x010 */ MtxPtr mtx;
    /* 0x014 */ s16 modelId2;
    /* 0x016 */ s16 motId;
    /* 0x018 */ Vec *pos2;
    /* 0x01C */ MtxPtr mtx2;
    /* 0x020 */ f32 bob;
    /* 0x024 */ f32 hop;
    /* 0x028 */ f32 maxTilt;
    /* 0x02C */ M575Rigid rigid;
    /* 0x118 */ Mtx spin;
    /* 0x148 */ s16 hitCount;
    /* 0x14A */ s16 hitIdx;
} M575Tubo;

typedef struct M575Coin_s {
    /* 0x000 */ M575Player *player;
    /* 0x004 */ M575CoinItem items[8];
    /* 0x2A4 */ s16 modelId;
    /* 0x2A6 */ s16 modelId2;
} M575Coin;

void fn_1_9BC8(M575Tubo *tubo, M575Player *player); // tubo.c
void fn_1_9E8C(M575Tubo *tubo);
void fn_1_9EE4(M575Tubo *tubo);

M575CoinItem *fn_1_B240(M575Coin *coin, volatile u16 type, Vec *volatile pos, Vec *volatile vel, volatile f32 launch);
void fn_1_AEF0(M575Coin *coin, M575Player *volatile player);
void fn_1_B074(M575Coin *coin);
void fn_1_B0E8(M575Coin *coin);

// Per-player block (size 0x12E0), created in m575.c
struct M575Player_s {
    /* 0x0000 */ M575Game *game;
    /* 0x0004 */ s16 index;
    /* 0x0006 */ u8 pad6[2];
    /* 0x0008 */ M575Char chara[2];
    /* 0x01A0 */ M575Ten ten;
    /* 0x02B8 */ M575Stage stage;
    /* 0x0E20 */ M575CameraData camera;    // camera.c
    /* 0x0E88 */ M575Light light;
    /* 0x0E90 */ M575Tubo tubo;            // tubo.c
    /* 0x0FDC */ M575Coin coin;            // coin.c
    /* 0x1284 */ M575Score score;
    /* 0x1298 */ M575Jugem jugem;
};

// Game state (m575.c), size 0x2614
struct M575Game_s {
    /* 0x0000 */ OMOBJMAN *objman;
    /* 0x0004 */ u8 pad4[4];
    /* 0x0008 */ s32 frameCnt;
    /* 0x000C */ u16 state;
    /* 0x000E */ u16 step;
    /* 0x0010 */ s32 timer;
    /* 0x0014 */ s16 stepTimer;
    /* 0x0016 */ u8 pad16[2];
    /* 0x0018 */ M575Player players[2];
    /* 0x25D8 */ s32 stopFlag;
    /* 0x25DC */ s32 mesId;
    /* 0x25E0 */ s16 meshOwner[16]; // indexed by collision mesh no
    /* 0x2600 */ s16 meshNum;
    /* 0x2602 */ s16 espId2602;
    /* 0x2604 */ s16 unk2604;
    /* 0x2606 */ s16 unk2606[2];
    /* 0x260A */ u8 pad260A[2];
    /* 0x260C */ s32 bgmId;
    /* 0x2610 */ s32 unk2610;
};

// m575.c: bezier path (size 0x194)
typedef struct M575Spline_s {
    /* 0x000 */ s16 count;
    /* 0x004 */ Vec pt[20];
    /* 0x0F4 */ s32 weight[20];
    /* 0x144 */ s32 cum[20];
} M575Spline;

f32 fn_1_30CC(f32 start, f32 end, f32 t);
void fn_1_31E8(M575Spline *spline);
void fn_1_3218(M575Spline *spline);
void fn_1_3248(M575Spline *spline, Vec pos, s32 weight);
void fn_1_33C4(Vec *out, M575Spline *spline, s32 t);

s32 fn_1_D00C(M575Game *game); // opening.c
s32 fn_1_530(s32 sfx); // m575.c
void fn_1_558(s32 sfx); // m575.c
void fn_1_2D5C(Quaternion *out, Vec *from, Vec *to); // m575.c

void fn_1_4BCC(M575Ten *ten, M575Player *player);
void fn_1_4E98(M575Ten *ten);
void fn_1_4EF0(M575Ten *ten);

extern M575Game *lbl_1_bss_0;
extern M575Char *lbl_1_bss_7810[4];

void fn_1_535C(M575Char *chara, s16 side, s16 slot, M575Player *player);
void fn_1_55EC(M575Char *chara);
void fn_1_5C88(M575Char *chara, s32 arg1);
void fn_1_C464(M575Jugem *jugem, M575Player *player);
void fn_1_C5E0(M575Jugem *jugem);
void fn_1_C630(M575Jugem *jugem);
s32 fn_1_562C(M575Char *chara);
void fn_1_6630(M575Com *com, M575Char *chara); // com.c
void fn_1_675C(volatile M575Com *com); // com.c
void fn_1_678C(M575Com *com); // com.c
void fn_1_CFE4(M575Jugem *jugem, M575Char *chara); // jugem.c

void fn_1_851C(M575CameraData *cam, s32 side, M575Player *player);
void fn_1_8778(M575CameraData *cam);
void fn_1_87A8(M575CameraData *cam);
void fn_1_89D8(M575CameraData *cam0, M575CameraData *cam1, f32 t);
void fn_1_8C68(M575CameraData *cam);

void fn_1_9250(M575Light *light, s32 arg1); // original param is volatile-like (spilled to stack)
void fn_1_92C8(M575Light *light);
void fn_1_931C(M575Light *light);

#endif

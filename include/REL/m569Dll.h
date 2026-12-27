#ifndef _M569DLL_H
#define _M569DLL_H

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/frand.h"
#include "game/flag.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/charman.h"
#include "game/process.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/hsfformat.h"
#include "game/hsfex.h"

// Question block work (size 0x30)
typedef struct M569Block_s {
    /* 0x00 */ u8 type;
    /* 0x04 */ s32 state;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ s16 rotY;
    /* 0x18 */ float scale;
    /* 0x1C */ float bobAngle;
    /* 0x20 */ u8 motTbl[6];
    /* 0x26 */ u8 motIdx;
    /* 0x27 */ u8 motTime;
    /* 0x28 */ s32 timer;
    /* 0x2C */ s16 parManId;
} M569Block;

// Player work (size 0x70)
typedef struct M569Player_s {
    /* 0x00 */ s16 no;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 team;
    /* 0x08 */ s16 dif;
    /* 0x0C */ s32 isCom;
    /* 0x10 */ HuVecF pos;
    /* 0x1C */ HuVecF rot;
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 slot;
    /* 0x30 */ s32 motNo;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 motId2[8];
    /* 0x46 */ s16 col;
    /* 0x48 */ s32 moveState;
    /* 0x4C */ s32 coin;
    /* 0x50 */ HuVecF target;
    /* 0x5C */ HuVecF rotOut;
    /* 0x68 */ s16 comTarget;
    /* 0x6A */ s16 comWait;
    /* 0x6C */ s32 voice;
} M569Player;

// Team table (size 0x10)
typedef struct M569Team_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 player[3];
} M569Team;

// Camera (size 0x48)
typedef struct M569Camera_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 mode; // 1 = angle/distance mode
    /* 0x08 */ float fov;
    /* 0x0C */ float near;
    /* 0x10 */ float far;
    /* 0x14 */ HuVecF pos;
    /* 0x20 */ HuVecF up;
    /* 0x2C */ HuVecF target;
    /* 0x38 */ float rotX;
    /* 0x3C */ float rotY;
    /* 0x40 */ float rotZ;
    /* 0x44 */ float dist;
} M569Camera;

// Camera move work (size 0xA0)
typedef struct M569CamMove_s {
    /* 0x00 */ M569Camera *camera;
    /* 0x04 */ M569Camera start;
    /* 0x4C */ M569Camera end;
    /* 0x94 */ float maxTime;
    /* 0x98 */ float time;
    /* 0x9C */ s32 flag;
} M569CamMove;

// Flow work (size 0x68)
typedef struct M569Flow_s {
    /* 0x00 */ s32 step;
    /* 0x04 */ void (**funcTbl)(OMOBJ *);
    /* 0x08 */ s32 stepMax;
    /* 0x0C */ s16 mesId;
    /* 0x10 */ MGTIMER *timer;
    /* 0x14 */ s32 timerType;
    /* 0x18 */ s32 timerMax;
    /* 0x1C */ s32 timerEnd;
    /* 0x20 */ s32 timerRecord;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 work[16];
} M569Flow;

typedef struct M569Light_s {
    HuVecF pos;
    HuVecF dir;
    GXColor color;
} M569Light;

#define M569_DEG2RAD(x) ((3.141592653589793 * (x)) / 180.0)
#define M569_RAD2DEG(x) (180.0 * ((x) / 3.141592653589793))

// Goomba (kuribo) work (size 0x40)
typedef struct M569Kuribo_s {
    /* 0x00 */ s32 mode;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF rot;
    /* 0x1C */ char unk1C[0x10];
    /* 0x2C */ s32 motState;
    /* 0x30 */ float prevTime;
    /* 0x34 */ s32 motId2[3];
} M569Kuribo;

// Cheering goomba (size 0x40)
typedef struct M569Cheer_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 axis;
    /* 0x0C */ HuVecF basePos;
    /* 0x18 */ float offX;
    /* 0x1C */ float offY;
    /* 0x20 */ float offZ;
    /* 0x24 */ char unk24[0x1C];
} M569Cheer;

void fn_1_109C(HuVecF *pos, s16 seId);
s32 fn_1_3378(HuVecF *pos, HuVecF *target, HuVecF *rot, float speed);
float fn_1_349C(float cur, float target, float speed);

extern OMOBJMAN *lbl_1_bss_D4;
extern s32 lbl_1_bss_14;
extern M569Cheer *lbl_1_bss_108[0x12];
extern M569Kuribo *lbl_1_bss_C;
extern M569Camera lbl_1_bss_34;
extern M569Camera lbl_1_bss_88;
extern HuVecF lbl_1_data_D8[5];
extern OMOBJ **lbl_1_bss_F8;
extern M569Team lbl_1_bss_D8[2];
extern HuVecF lbl_1_data_32C[3];
s16 fn_1_1014(HuVecF *pos);
void fn_1_32AC(M569Player *player, s16 no);
s32 fn_1_360C(HuVecF *pos, HuVecF *newPos, HuVecF *other, float radius);

// block.c
s16 fn_1_74E0(HuVecF *pos);
void fn_1_75F8(OMOBJ *obj);
void fn_1_77D8(OMOBJ *obj);
OMOBJ *fn_1_7DC0(u8 type, HuVecF *pos);
void fn_1_7F94(OMOBJ *obj);
void fn_1_80AC(void);
void fn_1_80FC(void);
void fn_1_833C(void);
void fn_1_839C(s32 no);
s32 fn_1_848C(s32 no);
s32 fn_1_84A8(void);
s32 fn_1_8544(void);
s32 fn_1_85C0(void);
void fn_1_8614(void);
s32 fn_1_86C4(void);

// score.c
void fn_1_87D4(void);
void fn_1_8978(OMOBJ *obj);
void fn_1_8A74(s32 no, s32 value);
s32 fn_1_8AAC(s32 no);
void fn_1_8ADC(void);
void fn_1_8D78(OMOBJ *obj);
void fn_1_8F14(OMOBJ *obj);
s16 fn_1_8F38(HuVecF *pos);
void fn_1_9014(HU3DMODEL *model, Mtx *mtx);
void fn_1_91A0(void);
void fn_1_9290(void);
void fn_1_9384(HuVecF *pos, s32 count);
void fn_1_986C(HU3DMODEL *model, Mtx *mtx);
void fn_1_9A20(void);
void fn_1_9B2C(void);
void fn_1_9C38(HuVecF *pos, M569Player *player);

// kuribo.c
M569Kuribo *fn_1_582C(void);
void fn_1_5A9C(OMOBJ *obj, s32 state);
void fn_1_5C54(OMOBJ *obj);
void fn_1_5D5C(OMOBJ *obj);
void fn_1_5F48(OMOBJ *obj);
void fn_1_60F0(OMOBJ *obj);
void fn_1_6418(OMOBJ *obj);
void fn_1_6A48(OMOBJ *obj);
void fn_1_6D9C(s32 *state);
void fn_1_6DB4(void);
void fn_1_702C(OMOBJ *obj);
void fn_1_735C(void);
void fn_1_741C(void);
void fn_1_74B0(void);

// player.c
void fn_1_3A48(void);
s32 fn_1_3D68(OMOBJ *obj);
void fn_1_3E68(OMOBJ *obj);
void fn_1_3F50(OMOBJ *obj);
s32 fn_1_433C(M569Player *player);
s32 fn_1_4404(M569Player *player);
void fn_1_454C(OMOBJ *obj);
void fn_1_49DC(OMOBJ *obj);
void fn_1_4B8C(OMOBJ *obj, s32 no);
void fn_1_4D74(void);
void fn_1_4EB4(s32 no, s32 state);
s32 fn_1_4EE4(s32 no);
void fn_1_4F14(s32 no);
void fn_1_5138(s32 no);
void fn_1_52F8(s32 no);
void fn_1_54A8(s32 team);

#endif

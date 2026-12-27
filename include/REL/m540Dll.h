#ifndef REL_M540DLL_H
#define REL_M540DLL_H

#include "game/process.h"
#include "game/hu3d.h"
#include "humath.h"

// m540: all actors share the object header (state machine) below.
// state functions get the object as their only argument; they loop on M540StateWait().

typedef void (*M540StateFunc)(void *obj);

#define M540_OBJ_HEADER \
    HUPROCESS *proc;        /* 0x00 */ \
    int state;              /* 0x04 current state */ \
    int prevState;          /* 0x08 previous state */ \
    int unkC;               /* 0x0C */ \
    M540StateFunc *funcs;   /* 0x10 state function table */ \
    int numFuncs            /* 0x14 */

typedef struct MathBBox_s {
    HuVec2f min;
    HuVec2f max;
} MathBBox;

typedef struct MathCircle_s {
    HuVec2f center;
    float radius;
} MathCircle;

typedef struct MathSphere_s {
    HuVecF center;
    float radius;
} MathSphere;

typedef struct MathPolygon_s {
    int pointNum;
    HuVec2f *point;
} MathPolygon;

// dust particle holder (0x1C bytes, fn_1_106C8)
typedef struct M540Part {
    int active;             // 0x00
    s16 mdl;                // 0x04
    ANIMDATA *anim;         // 0x08
    Vec pos;                // 0x0C
    float size;             // 0x18
} M540Part;

// plain state-machine object (fn_1_12F80), 0x158 bytes
typedef struct M540Base {
    M540_OBJ_HEADER;
    u8 ext[0x140];          // 0x18
} M540Base;

// sprites and item windows of the HUD sprite object (fn_1_D4A0, data of an M540Base)
typedef struct M540HudSprite {
    s16 spr[19];            // 0x00 espEntry ids
    struct M540Win *win[5]; // 0x28
} M540HudSprite;

// ---- class specific data (lives at 0x18 of M540Obj) ----

// background model (fn_1_6260)
typedef struct M540Bg {
    int type;               // 0x00
} M540Bg;

// HUD (fn_1_6524): player icons and the render-to-texture panel
typedef struct M540Hud {
    s16 *mdl;               // 0x00 0x12 models
    Vec *pos;               // 0x04 0x12 offsets
    int unk8;               // 0x08
    int mode;               // 0x0C
    s16 hookA;              // 0x10
    s16 hookB;              // 0x12
    int texW;               // 0x14
    int texH;               // 0x18
    int texSize;            // 0x1C
    int texReady;           // 0x20
    void *texBuf;           // 0x24
} M540Hud;

// selectable item objects (fn_1_7C40, lbl_1_bss_E0[5])
typedef struct M540Sel {
    struct M540Obj *unk0;   // 0x00 shadow/child object
    int unk4;               // 0x04
    int unk8;               // 0x08
    int unkC;               // 0x0C
    int unk10;              // 0x10
    Vec unk14;              // 0x14 start offset
    Vec unk20;              // 0x20
    int type;               // 0x2C index into the item tables
    float yOfs;             // 0x30
    Vec offs[4];            // 0x34
    s16 mdl[4];             // 0x64
    int owner;              // 0x6C player slot, 4 = none
    int unk70;              // 0x70
    int unk74;              // 0x74
    int unk78;              // 0x78
    int unk7C;              // 0x7C
    int unk80;              // 0x80 timers
    int unk84;              // 0x84
    int unk88;              // 0x88
    s16 unk8C;              // 0x8C
    s16 pad8E;
    int unk90;              // 0x90
    s16 unk94;              // 0x94
} M540Sel;

struct M540Obj;

// player data (fn_1_13A40 objects)
typedef struct M540PlrData {
    Vec target;             // 0x00 move target
    int frames;             // 0x0C
    int slot;               // 0x10
    Vec vel;                // 0x14
    struct M540Obj *item;   // 0x20 held item (M540Sel object)
} M540PlrData;

// decoration objects (fn_1_DDF8, fn_1_E124)
typedef struct M540Deco {
    int type;               // 0x00
    s16 mdl[2];             // 0x04 extra models (type 0 of fn_1_E124)
} M540Deco;

// object that holds the hook model (fn_1_E5F8)
typedef struct M540HookHolder {
    s16 mdl;                // 0x00
} M540HookHolder;

typedef union M540Ext {
    u8 raw[0x140];
    M540Deco deco;
    M540HookHolder holder;
    M540Bg bg;
    M540Hud hud;
    M540Sel sel;
    M540PlrData plr;
} M540Ext;

// model object (fn_1_13174), 0x1B8 bytes
typedef struct M540Obj {
    M540_OBJ_HEADER;
    M540Ext d;              // 0x18: class specific data
    int visible;            // 0x158
    int unk15C;
    HuVecF pos;             // 0x160
    HuVecF rot;             // 0x16C
    HuVecF scale;           // 0x178
    s16 model;              // 0x184
    int motion;             // 0x188 current motion index (-1: none)
    int numMotions;         // 0x18C
    s16 *motions;           // 0x190
    u8 unk194[0x1B0 - 0x194];
    float tpLvl;            // 0x1B0
    float speed;            // 0x1B4
} M540Obj;

// player model object (fn_1_13A40), 0x1CC bytes
typedef struct M540Player {
    M540Obj obj;
    int isCom;              // 0x1B8
    int charNo;             // 0x1BC
    int padNo;              // 0x1C0
    int dif;                // 0x1C4
    int playerNo;           // 0x1C8
} M540Player;

// camera object (fn_1_13E28), 0xB0 bytes
typedef struct M540CamView {
    HuVecF eye;             // 0x00
    HuVecF up;              // 0x0C
    HuVecF center;          // 0x18
    HuVecF rot;             // 0x24
    float zoom;             // 0x30
} M540CamView;

typedef struct M540Cam {
    int mode;               // 0x00
    int moveSpeed;          // 0x04
    s16 cameraBit;          // 0x08
    HUPROCESS *proc;        // 0x0C
    M540CamView view[3];    // 0x10
    int debug;              // 0xAC
} M540Cam;

// window object (fn_1_15548), 0x14 bytes
typedef struct M540Win {
    HUWINID win;            // 0x00
    float x;                // 0x04
    float y;                // 0x08
    int visible;            // 0x0C
    HUPROCESS *proc;        // 0x10
} M540Win;

#endif

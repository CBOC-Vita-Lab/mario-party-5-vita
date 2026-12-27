#ifndef _M567DLL_H
#define _M567DLL_H

#include "string.h"
#include "game/hsfex.h"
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
#include "game/printfunc.h"
#include "game/process.h"

#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// Pooled task-list node (size 0x14). fn_1_4680 builds the pool, fn_1_4704 takes a node, fn_1_4758 frees one.
typedef struct M567ListNode_s {
    /* 0x00 */ struct M567ListNode_s *prev;
    /* 0x04 */ struct M567ListNode_s *next;
    /* 0x08 */ struct M567List_s *owner;
    /* 0x0C */ s32 (*func)(struct M567ListNode_s *node);
    /* 0x10 */ void *data;
} M567ListNode;

// Head of a pooled list (size 8)
typedef struct M567List_s {
    /* 0x00 */ M567ListNode *used;
    /* 0x04 */ M567ListNode *free;
} M567List;

// Orbit camera (size 0x38)
typedef struct M567View_s {
    /* 0x00 */ HuVecF center;
    /* 0x0C */ float angleX;
    /* 0x10 */ float angleY;
    /* 0x14 */ float dist;
    /* 0x18 */ char unk18[0x1C];
    /* 0x34 */ s16 cameraBit;
    /* 0x36 */ char unk36[2];
} M567View;

// Split-screen divider (size 0x84? only the first 0xC bytes are used by the code read so far)
typedef struct M567Split_s {
    /* 0x00 */ float x;
    /* 0x04 */ float speed;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ s16 mode;
    /* 0x0C */ char unkC[0x78];
} M567Split;

struct M567Work_s;

// Sub-block at M567Side+0x80 (a model-with-position); only the fields identified so far are named
typedef struct M567SideFx_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ HuVecF rot;
    /* 0x18 */ char unk18[0x18];
    /* 0x30 */ s16 motMdl;
    /* 0x32 */ s16 mot[4];
    /* 0x3A */ s16 miniMdl[3];
    /* 0x40 */ s16 pumMdl[3];
    /* 0x46 */ s16 mdl;
} M567SideFx;

// Node data of fn_1_979C (motion-end watcher)
typedef struct M567MotWatch_s {
    /* 0x00 */ char unk0[0x30];
    /* 0x30 */ s16 mdl;
    /* 0x32 */ s16 nextMot;
    /* 0x34 */ s16 watchMot;
} M567MotWatch;

// Node data of fn_1_9828 (hide model once its motion ends)
typedef struct M567HideFx_s {
    /* 0x00 */ char unk0[0xE];
    /* 0x0E */ s16 mdl;
} M567HideFx;

// Node data of fn_1_98F0 (pulsing tint)
typedef struct M567PulseFx_s {
    /* 0x00 */ HSFMATERIAL *tint;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
} M567PulseFx;

// Control block pointed to by M567Player.ctrl (size 0x20): the per-player selector with its motion-time animation
typedef struct M567Ctrl_s {
    /* 0x00 */ HSFMATERIAL *mat;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 mdl;
    /* 0x0A */ s16 dCol;
    /* 0x0C */ s16 dRow;
    /* 0x0E */ s16 mdl2;
    /* 0x10 */ s16 miniMdl;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ s16 frame;
    /* 0x16 */ s16 frameMax;
    /* 0x18 */ s16 mode;
    /* 0x1A */ s16 target;
    /* 0x1C */ s16 step;
    /* 0x1E */ s16 idx;
} M567Ctrl;

// Pointer/HUD block inside M567Side (starts at side+0xCC, size 0xD6); fn_1_7DB4 builds it, fn_1_8330 updates it
#pragma pack(push, 2) // size 0xD6, not a multiple of 4
typedef struct M567Hud_s {
    /* 0x00 */ M567View *view;
    /* 0x04 */ M567PulseFx pulse[3];
    /* 0x1C */ HuVecF scr; // 2D anchor
    /* 0x28 */ HuVecF objPos[3];
    /* 0x4C */ HuVecF rot;
    /* 0x58 */ M567Ctrl ctrl[3];
    /* 0xB8 */ s16 idx;
    /* 0xBA */ s16 flag;
    /* 0xBC */ s16 mdl;
    /* 0xBE */ s16 mdlA[3];
    /* 0xC4 */ s16 mdlB[3];
    /* 0xCA */ s16 mdlC[3];
    /* 0xD0 */ s16 cur;
    /* 0xD2 */ s16 timer;
    /* 0xD4 */ s16 state;
} M567Hud;
#pragma pack(pop)

// Per-side (field) work, size 0x1B4. Side 0 has one player, side 1 has three. Only the fields identified so far are named.
typedef struct M567Side_s {
    /* 0x000 */ struct M567Player_s *players[3];
    /* 0x00C */ s16 grid[11][5]; // side 0 holds the generated layout, side 1 gets a copy; the copy loop covers 12 rows (row 11 runs into pos.x)
    /* 0x07A */ s16 lane[3]; // grid row 11 (cols 0-2 hold the lane choice of each slot)
    /* 0x080 */ HuVecF pos;
    /* 0x08C */ HuVecF rot;
    /* 0x098 */ float unk98;
    /* 0x09C */ char unk9C[4];
    /* 0x0A0 */ float unkA0;
    /* 0x0A4 */ float unkA4;
    /* 0x0A8 */ char unkA8[4];
    /* 0x0AC */ float unkAC;
    /* 0x0B0 */ s16 mdl;
    /* 0x0B2 */ s16 mot[4];
    /* 0x0BA */ s16 miniMdl[3];
    /* 0x0C0 */ s16 pumMdl[3];
    /* 0x0C6 */ s16 fxMdl;
    /* 0x0C8 */ M567View *view;
    /* 0x0CC */ M567Hud hud;
    /* 0x1A2 */ char unk1A2[2];
    /* 0x1A4 */ s16 unk1A4;
    /* 0x1A6 */ s16 unk1A6;
    /* 0x1A8 */ s16 unk1A8;
    /* 0x1AA */ s16 unk1AA;
    /* 0x1AC */ s16 unk1AC;
    /* 0x1AE */ s16 state;
    /* 0x1B0 */ s16 unk1B0;
    /* 0x1B2 */ s16 unk1B2;
} M567Side;

// Per-player work (OMOBJ.data of the four player objects), size 0x44. Only the fields identified so far are named.
struct M567Player_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ HuVecF rot;
    /* 0x18 */ OMOBJ *obj;
    /* 0x1C */ M567Ctrl *ctrl;
    /* 0x20 */ struct M567Side_s *side;
    /* 0x24 */ s16 mdl;
    /* 0x26 */ s16 no;
    /* 0x28 */ s16 charNo;
    /* 0x2A */ s16 grp;
    /* 0x2C */ s16 padNo;
    /* 0x2E */ char unk2E[4];
    /* 0x32 */ s16 type;
    /* 0x34 */ s16 dif;
    /* 0x36 */ s16 slot;
    /* 0x38 */ s16 motState;
    /* 0x3A */ s16 pumMdl;
    /* 0x3C */ s16 aiState;
    /* 0x3E */ s16 aiTimer;
    /* 0x40 */ s16 aiWait;
    /* 0x42 */ s16 aiDir;
};
typedef struct M567Player_s M567Player;

// Main work (OMOBJ.data of the manager object), size 0xD8C. Only the fields identified so far are named.
typedef struct M567Work_s {
    /* 0x000 */ M567Player *player[4];
    /* 0x010 */ M567Side side[2];
    /* 0x378 */ M567List list;
    /* 0x380 */ M567ListNode pool[100];
    /* 0xB50 */ M567View view[2];
    /* 0xBC0 */ M567Split split;
    /* 0xC44 */ s16 unkC44[32];
    /* 0xC84 */ s16 mdlA[8][3];
    /* 0xCB4 */ s16 mdlB[8][3];
    /* 0xCE4 */ s16 mdlC[3];
    /* 0xCEA */ s16 winSide;
    /* 0xCEC */ s16 unkCEC;
    /* 0xCEE */ s16 timer;
    /* 0xCF0 */ s16 step;
    /* 0xCF2 */ s16 unkCF2;
    /* 0xCF4 */ s16 unkCF4;
    /* 0xCF6 */ s16 unkCF6;
    /* 0xCF8 */ s16 unkCF8[0x41];
    /* 0xD7A */ s16 unkD7A[9];
    /* 0xD8C */ char end[0];
} M567Work;

#endif

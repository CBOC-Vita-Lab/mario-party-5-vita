#ifndef REL_CARDDLL_H
#define REL_CARDDLL_H

#include "game/gamework.h"

// Card Party (carddll) shared definitions. Header owner: the camera/dice/card worker.
// Field names of the form unkNN are offsets not yet understood; they will keep their
// names. Meaningful aliases are added as anonymous-union members only.

// One per-player work record (size 0x5C). Four of these live at the start of CARDWORK.
typedef struct CardPlayer_s {
    /* 0x00 */ s32 unk0; // 0 = on the board, 1..4 = standing off the board on that side (see fn_1_9DA8)
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 row; // board row (z)
    /* 0x14 */ s32 col; // board column (x)
    /* 0x18 */ f32 angle; // facing: 0, 90, 180, -90
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s32 subRow; // position inside the tile (z), 0..2
    /* 0x24 */ s32 subCol; // position inside the tile (x), 0..2
    /* 0x28 */ s32 pedestal; // GwCardCommon.pedestalF
    /* 0x2C */ s32 charNo; // GwPlayerConf[].charNo
    /* 0x30 */ s32 unk30;
    union {
        struct {
            /* 0x34 */ s32 unk34;
            /* 0x38 */ s32 unk38;
            /* 0x3C */ s32 unk3C;
        };
        /* 0x34 */ s32 slot[3]; // same three words as an array (-1 = empty)
    };
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 flags;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
} CARDPLAYER;

// The game-wide record that follows the four players (offset 0x170, size 0x68).
typedef struct CardGlobal_s {
    /* 0x170 */ s32 curPlayer;
    /* 0x174 */ s32 idx[4]; // GwPlayerConf index per slot
    /* 0x184 */ s32 unk184;
    /* 0x188 */ s32 unk188; // command/message id (0xC8..0xCD, ...)
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s32 boardEnd; // GwCardCommon.boardSize + 7
    /* 0x198 */ s32 unk198;
    /* 0x19C */ s32 cameraMode; // mode passed to fn_1_30FA4
    /* 0x1A0 */ s32 unk1A0;
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ s32 unk1A8;
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 unk1B4;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ s32 unk1C4;
    /* 0x1C8 */ s32 unk1C8;
    /* 0x1CC */ s32 unk1CC;
    /* 0x1D0 */ s32 unk1D0;
    /* 0x1D4 */ s32 unk1D4;
} CARDGLOBAL;

// Module work (lbl_1_bss_E4 in cardmain). Size 0x1D8.
typedef struct CardWork_s {
    /* 0x000 */ CARDPLAYER player[4];
    /* 0x170 */ CARDGLOBAL g;
} CARDWORK;

// Convenience accessors for the global record.
#define CARD_CUR(w) ((w)->player[(w)->g.idx[(w)->g.curPlayer]])

// card.c data shared with the other units
extern s16 lbl_1_bss_478[10][10]; // tile model ids [x][y]
extern s32 lbl_1_bss_8C4[10][10]; // tile flags [x][y]

// camera.c
void fn_1_30E08(void);
s32 fn_1_30FA4(s32 mode, void *work); // work: CARDWORK* for mode < 9, Vec* for mode >= 9
void fn_1_31710(Vec *pos);
void fn_1_31788(Vec *target);

// card.c (board geometry / pedestals)
void fn_1_8EC8(CARDWORK *work);
void fn_1_9C74(Vec *out, s32 x, s32 y, s32 sx, s32 sy);
void fn_1_9DA8(Vec *out, CARDWORK *work);

#endif

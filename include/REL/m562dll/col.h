#ifndef M562DLL_COL_H
#define M562DLL_COL_H

#include "dolphin.h"

// View of M562ColObj (effect.h) as koopa.c/koopaboss.c read it (id is unsigned: lhz)
// TODO(shared header): include/REL/m562dll/effect.h M562ColObj.id should be u16
typedef struct M562KoopaCol_s {
    /* 0x00 */ u16 id;
    /* 0x02 */ char unk2[2];
    /* 0x04 */ s32 flag;
    /* 0x08 */ s32 user;
    /* 0x0C */ Vec pos;
    /* 0x18 */ float radius;
} M562KoopaCol;

#endif

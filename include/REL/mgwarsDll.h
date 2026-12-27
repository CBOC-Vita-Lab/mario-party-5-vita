#ifndef _MGWARSDLL_H
#define _MGWARSDLL_H

#include "game/object.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
#include "game/process.h"

#include "game/mg/score.h"


#define MGWARS_TILE_MAX 19
#define MGWARS_MG_MAX 26

typedef struct MgwarsModeWork_s {
    s16 unk0; // 0x00
    s8 unk2; // 0x02
    u8 unk3; // 0x03 (flag bits)
    s8 unk4[26]; // 0x04
    s8 tileOwner[MGWARS_TILE_MAX]; // 0x1E
    u8 pad31;
} MGWARS_MODE; // size 0x32

typedef struct MgwarsMgEntry_s {
    u16 ovl; // 0x00
    s16 unk2; // 0x02
    s8 mgNo; // 0x04
    s8 isBattle; // 0x05
} MGWARS_MG_ENTRY;

typedef struct MgwarsPlayer_s {
    s16 mdl; // 0x00
    s16 motId[4]; // 0x02
    s16 playerNo; // 0x0A
    s16 charNo; // 0x0C
    s16 padNo; // 0x0E
    s8 unk10; // 0x10
    f32 unk14; // 0x14
    f32 unk18; // 0x18
} MGWARS_PLAYER; // size 0x1C

typedef struct MgwarsTileMdl_s {
    s16 mdl[5];
} MGWARS_TILE_MDL;

typedef struct MgwarsWork_s {
    OMOBJMAN *objman; // 0x00
    s16 unk4; // 0x04
    s16 winId; // 0x06
    u8 unk8; // 0x08
    u8 pad9;
    s16 unkA; // 0x0A
    u32 flags2; // 0x0C
    u32 flags; // 0x10
    s8 order[4]; // 0x14
    s8 unk18; // 0x18
    s8 unk19; // 0x19
    MGWARS_MG_ENTRY mgList[MGWARS_MG_MAX]; // 0x1A
    ANIMDATA *bgAnim[26]; // 0xB8
    s32 unk120; // 0x120
    s32 unk124; // 0x124
    MGWARS_PLAYER player[4]; // 0x128
    s16 unk198; // 0x198
    s16 unk19A; // 0x19A
    HuVecF posStart; // 0x19C
    HuVecF posCur; // 0x1A8
    f32 unk1B4; // 0x1B4
    s32 unk1B8; // 0x1B8
    HuVecF posTgt; // 0x1BC
    HuVecF posMid; // 0x1C8
    s32 unk1D4; // 0x1D4
    s16 mdl[0x4B]; // 0x1D8
    MGWARS_TILE_MDL tileMdl[MGWARS_TILE_MAX]; // 0x26E
    s16 tileState[MGWARS_TILE_MAX]; // 0x32C
    s16 unk352; // 0x352
    s32 unk354; // 0x354
    s16 unk358; // 0x358
    f32 unk35C; // 0x35C
    s16 unk360; // 0x360
    f32 unk364; // 0x364
    s16 unk368; // 0x368
    s16 unk36A; // 0x36A
    s16 unk36C; // 0x36C
    s32 unk370; // 0x370
    s32 unk374; // 0x374
    s32 unk378; // 0x378
    s32 unk37C; // 0x37C
    s32 unk380; // 0x380
    s32 unk384; // 0x384
    s32 unk388; // 0x388
    HUPROCESS *unk38C; // 0x38C
    ANIMDATA *unk390; // 0x390
    f32 unk394; // 0x394
    f32 unk398; // 0x398
    f32 unk39C; // 0x39C
    f32 unk3A0; // 0x3A0
    f32 unk3A4; // 0x3A4
    f32 unk3A8; // 0x3A8
    f32 unk3AC; // 0x3AC
    HuVecF camTarget[4]; // 0x3B0
    HuVecF camPos[4]; // 0x3E0
} MGWARS_WORK; // size 0x410

#endif

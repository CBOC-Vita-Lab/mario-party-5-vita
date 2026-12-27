#include "messnum/mpsystem.h"
#include "messnum/sdg.h"
#include "datanum/win.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/hu3d.h"
#include "game/wipe.h"

#include "game/window.h"
#include "game/saveload.h"
#ifdef TARGET_PC
#include "game/mgdata.h"
#include "game/board/masu.h"
#include "game/board/main.h"
#include "game/board/player.h"
#include "game/board/capsule.h"
#endif
#include "game/card.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/sprite.h"

#define SAVE_BOX_COMMON_OFS 0
#define SAVE_BOX_BOARD_SYSTEM_OFS (SAVE_SIZEOF(GWCOMMON))
#define SAVE_BOX_BOARD_PLAYER_OFS (SAVE_BOX_BOARD_SYSTEM_OFS+SAVE_SIZEOF(GWSYSTEM))
#define SAVE_BOX_STORY_SYSTEM_OFS (SAVE_BOX_BOARD_PLAYER_OFS+(GW_PLAYER_MAX*SAVE_SIZEOF(GWPLAYER)))
#define SAVE_BOX_STORY_PLAYER_OFS (SAVE_BOX_STORY_SYSTEM_OFS+SAVE_SIZEOF(GWSYSTEM))
#define SAVE_BOX_SDCOMMON_OFS (SAVE_BOX_STORY_PLAYER_OFS+(GW_PLAYER_MAX*SAVE_SIZEOF(GWPLAYER)))

#ifdef TARGET_PC
#include <string.h>
#define SL_GC_SIZEOF_GWDECASCORE 24
#define SL_GC_SIZEOF_GWSDMACHINE 22
#define SL_GC_SIZEOF_GWSDPICTURE 26

/* ---- GameCube save image <-> native structs (generated from an MWCC probe of include/game/gamework.h) ----
 * The card image is the MWCC memory image: big endian, bitfields MSB first. GCC lays bitfields out differently
 * and the host is little endian, so each struct is packed/unpacked member by member. Offsets are the MWCC ones. */

static void SLPut16(u8 *p, u16 v) { p[0] = v >> 8; p[1] = v; }
static void SLPut32(u8 *p, u32 v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void SLPut64(u8 *p, u64 v) { SLPut32(p, (u32)(v >> 32)); SLPut32(p + 4, (u32)v); }
static u16 SLGet16(const u8 *p) { return (u16)((p[0] << 8) | p[1]); }
static u32 SLGet32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static u64 SLGet64(const u8 *p) { return ((u64)SLGet32(p) << 32) | SLGet32(p + 4); }
static void SLPutBits(u8 *base, u32 start, u32 width, u32 value)
{
    u32 i;
    for(i=0; i<width; i++) {
        u32 bit = start+i;
        u8 mask = 0x80 >> (bit & 7);
        if(value & (1u << (width-1-i))) {
            base[bit >> 3] |= mask;
        } else {
            base[bit >> 3] &= ~mask;
        }
    }
}
static u32 SLGetBits(const u8 *base, u32 start, u32 width)
{
    u32 i, value = 0;
    for(i=0; i<width; i++) {
        u32 bit = start+i;
        value = (value << 1) | ((base[bit >> 3] >> (7-(bit & 7))) & 1);
    }
    return value;
}

static void SLPackGWSDMACHINE(u8 *dst, const GWSDMACHINE *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWSDMACHINE);
    memcpy(dst+0, &src->charNo, sizeof(src->charNo));
    memcpy(dst+1, &src->name, sizeof(src->name));
    memcpy(dst+18, &src->partNo, sizeof(src->partNo));
}

static void SLUnpackGWSDMACHINE(GWSDMACHINE *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWSDMACHINE));
    memcpy(&dst->charNo, src+0, sizeof(dst->charNo));
    memcpy(&dst->name, src+1, sizeof(dst->name));
    memcpy(&dst->partNo, src+18, sizeof(dst->partNo));
}

static void SLPackGWDECASCORE(u8 *dst, const GWDECASCORE *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWDECASCORE);
    memcpy(dst+0, &src->charNo, sizeof(src->charNo));
    for(i=0; i<sizeof(src->mgScore)/sizeof(u16); i++) SLPut16(dst+2+i*2, ((const u16 *)&src->mgScore)[i]);
    for(i=0; i<sizeof(src->finalScore)/sizeof(u16); i++) SLPut16(dst+22+i*2, ((const u16 *)&src->finalScore)[i]);
}

static void SLUnpackGWDECASCORE(GWDECASCORE *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWDECASCORE));
    memcpy(&dst->charNo, src+0, sizeof(dst->charNo));
    for(i=0; i<sizeof(dst->mgScore)/sizeof(u16); i++) (((u16 *)&dst->mgScore))[i] = SLGet16(src+2+i*2);
    for(i=0; i<sizeof(dst->finalScore)/sizeof(u16); i++) (((u16 *)&dst->finalScore))[i] = SLGet16(src+22+i*2);
}

static void SLPackGWSDPICTURE(u8 *dst, const GWSDPICTURE *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWSDPICTURE);
    for(i=0; i<sizeof(src->machine)/sizeof(GWSDMACHINE); i++) SLPackGWSDMACHINE(dst+0+i*SL_GC_SIZEOF_GWSDMACHINE, ((const GWSDMACHINE *)&src->machine)+i);
    memcpy(dst+22, &src->type, sizeof(src->type));
    memcpy(dst+23, &src->diff, sizeof(src->diff));
    for(i=0; i<sizeof(src->number)/sizeof(u16); i++) SLPut16(dst+24+i*2, ((const u16 *)&src->number)[i]);
}

static void SLUnpackGWSDPICTURE(GWSDPICTURE *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWSDPICTURE));
    for(i=0; i<sizeof(dst->machine)/sizeof(GWSDMACHINE); i++) SLUnpackGWSDMACHINE(((GWSDMACHINE *)&dst->machine)+i, src+0+i*SL_GC_SIZEOF_GWSDMACHINE);
    memcpy(&dst->type, src+22, sizeof(dst->type));
    memcpy(&dst->diff, src+23, sizeof(dst->diff));
    for(i=0; i<sizeof(dst->number)/sizeof(u16); i++) (((u16 *)&dst->number))[i] = SLGet16(src+24+i*2);
}

static void SLPackGWPLAYER(u8 *dst, const GWPLAYER *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWPLAYER);
    SLPutBits(dst, 0, 2, src->dif);
    SLPutBits(dst, 2, 1, src->comF);
    SLPutBits(dst, 3, 4, src->charNo);
    SLPutBits(dst, 7, 2, src->field3);
    SLPutBits(dst, 9, 1, src->deadF);
    SLPutBits(dst, 10, 6, src->saiMode);
    SLPutBits(dst, 16, 1, src->grp);
    SLPutBits(dst, 17, 1, src->storySkipEventF);
    SLPutBits(dst, 18, 2, src->playerNo);
    memcpy(dst+3, &src->handicap, sizeof(src->handicap));
    memcpy(dst+4, &src->padNo, sizeof(src->padNo));
    memcpy(dst+5, &src->capsule, sizeof(src->capsule));
    SLPutBits(dst, 64, 2, src->color);
    SLPutBits(dst, 66, 1, src->moveF);
    SLPutBits(dst, 67, 1, src->jumpF);
    SLPutBits(dst, 68, 1, src->dispLightF);
    SLPutBits(dst, 69, 2, src->orderNo);
    SLPutBits(dst, 71, 2, src->saiNum);
    SLPutBits(dst, 73, 2, src->rank);
    SLPutBits(dst, 75, 1, src->unk);
    SLPutBits(dst, 76, 1, src->grpBackup);
    memcpy(dst+10, &src->walkNum, sizeof(src->walkNum));
    for(i=0; i<sizeof(src->masuId)/sizeof(s16); i++) SLPut16(dst+12+i*2, ((const u16 *)&src->masuId)[i]);
    for(i=0; i<sizeof(src->masuIdPrev)/sizeof(s16); i++) SLPut16(dst+14+i*2, ((const u16 *)&src->masuIdPrev)[i]);
    for(i=0; i<sizeof(src->masuIdNext)/sizeof(s16); i++) SLPut16(dst+16+i*2, ((const u16 *)&src->masuIdNext)[i]);
    for(i=0; i<sizeof(src->capsuleUse)/sizeof(s16); i++) SLPut16(dst+18+i*2, ((const u16 *)&src->capsuleUse)[i]);
    memcpy(dst+20, &src->blueMasuNum, sizeof(src->blueMasuNum));
    memcpy(dst+21, &src->redMasuNum, sizeof(src->redMasuNum));
    memcpy(dst+22, &src->capsuleMasuNum, sizeof(src->capsuleMasuNum));
    memcpy(dst+23, &src->hatenaMasuNum, sizeof(src->hatenaMasuNum));
    memcpy(dst+24, &src->kupaMasuNum, sizeof(src->kupaMasuNum));
    memcpy(dst+25, &src->m444MasuNum, sizeof(src->m444MasuNum));
    memcpy(dst+26, &src->battleMasuNum, sizeof(src->battleMasuNum));
    memcpy(dst+27, &src->kinokoMasuNum, sizeof(src->kinokoMasuNum));
    memcpy(dst+28, &src->warpMasuNum, sizeof(src->warpMasuNum));
    memcpy(dst+29, &src->starMasuNum, sizeof(src->starMasuNum));
    memcpy(dst+30, &src->donkeyMasuNum, sizeof(src->donkeyMasuNum));
    for(i=0; i<sizeof(src->coin)/sizeof(s16); i++) SLPut16(dst+32+i*2, ((const u16 *)&src->coin)[i]);
    for(i=0; i<sizeof(src->coinTotalMg)/sizeof(s16); i++) SLPut16(dst+34+i*2, ((const u16 *)&src->coinTotalMg)[i]);
    for(i=0; i<sizeof(src->coinTotal)/sizeof(s16); i++) SLPut16(dst+36+i*2, ((const u16 *)&src->coinTotal)[i]);
    for(i=0; i<sizeof(src->coinMax)/sizeof(s16); i++) SLPut16(dst+38+i*2, ((const u16 *)&src->coinMax)[i]);
    for(i=0; i<sizeof(src->coinBattle)/sizeof(s16); i++) SLPut16(dst+40+i*2, ((const u16 *)&src->coinBattle)[i]);
    for(i=0; i<sizeof(src->mgCoin)/sizeof(s16); i++) SLPut16(dst+42+i*2, ((const u16 *)&src->mgCoin)[i]);
    for(i=0; i<sizeof(src->mgCoinBonus)/sizeof(s16); i++) SLPut16(dst+44+i*2, ((const u16 *)&src->mgCoinBonus)[i]);
    for(i=0; i<sizeof(src->mgScore)/sizeof(s32); i++) SLPut32(dst+48+i*4, ((const u32 *)&src->mgScore)[i]);
    for(i=0; i<sizeof(src->star)/sizeof(s16); i++) SLPut16(dst+52+i*2, ((const u16 *)&src->star)[i]);
    for(i=0; i<sizeof(src->starMax)/sizeof(s16); i++) SLPut16(dst+54+i*2, ((const u16 *)&src->starMax)[i]);
    for(i=0; i<sizeof(src->starStat)/sizeof(s16); i++) SLPut16(dst+56+i*2, ((const u16 *)&src->starStat)[i]);
    for(i=0; i<sizeof(src->coinStat)/sizeof(s16); i++) SLPut16(dst+160+i*2, ((const u16 *)&src->coinStat)[i]);
}

static void SLUnpackGWPLAYER(GWPLAYER *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWPLAYER));
    dst->dif = SLGetBits(src, 0, 2);
    dst->comF = SLGetBits(src, 2, 1);
    dst->charNo = SLGetBits(src, 3, 4);
    dst->field3 = SLGetBits(src, 7, 2);
    dst->deadF = SLGetBits(src, 9, 1);
    dst->saiMode = SLGetBits(src, 10, 6);
    dst->grp = SLGetBits(src, 16, 1);
    dst->storySkipEventF = SLGetBits(src, 17, 1);
    dst->playerNo = SLGetBits(src, 18, 2);
    memcpy(&dst->handicap, src+3, sizeof(dst->handicap));
    memcpy(&dst->padNo, src+4, sizeof(dst->padNo));
    memcpy(&dst->capsule, src+5, sizeof(dst->capsule));
    dst->color = SLGetBits(src, 64, 2);
    dst->moveF = SLGetBits(src, 66, 1);
    dst->jumpF = SLGetBits(src, 67, 1);
    dst->dispLightF = SLGetBits(src, 68, 1);
    dst->orderNo = SLGetBits(src, 69, 2);
    dst->saiNum = SLGetBits(src, 71, 2);
    dst->rank = SLGetBits(src, 73, 2);
    dst->unk = SLGetBits(src, 75, 1);
    dst->grpBackup = SLGetBits(src, 76, 1);
    memcpy(&dst->walkNum, src+10, sizeof(dst->walkNum));
    for(i=0; i<sizeof(dst->masuId)/sizeof(s16); i++) (((u16 *)&dst->masuId))[i] = SLGet16(src+12+i*2);
    for(i=0; i<sizeof(dst->masuIdPrev)/sizeof(s16); i++) (((u16 *)&dst->masuIdPrev))[i] = SLGet16(src+14+i*2);
    for(i=0; i<sizeof(dst->masuIdNext)/sizeof(s16); i++) (((u16 *)&dst->masuIdNext))[i] = SLGet16(src+16+i*2);
    for(i=0; i<sizeof(dst->capsuleUse)/sizeof(s16); i++) (((u16 *)&dst->capsuleUse))[i] = SLGet16(src+18+i*2);
    memcpy(&dst->blueMasuNum, src+20, sizeof(dst->blueMasuNum));
    memcpy(&dst->redMasuNum, src+21, sizeof(dst->redMasuNum));
    memcpy(&dst->capsuleMasuNum, src+22, sizeof(dst->capsuleMasuNum));
    memcpy(&dst->hatenaMasuNum, src+23, sizeof(dst->hatenaMasuNum));
    memcpy(&dst->kupaMasuNum, src+24, sizeof(dst->kupaMasuNum));
    memcpy(&dst->m444MasuNum, src+25, sizeof(dst->m444MasuNum));
    memcpy(&dst->battleMasuNum, src+26, sizeof(dst->battleMasuNum));
    memcpy(&dst->kinokoMasuNum, src+27, sizeof(dst->kinokoMasuNum));
    memcpy(&dst->warpMasuNum, src+28, sizeof(dst->warpMasuNum));
    memcpy(&dst->starMasuNum, src+29, sizeof(dst->starMasuNum));
    memcpy(&dst->donkeyMasuNum, src+30, sizeof(dst->donkeyMasuNum));
    for(i=0; i<sizeof(dst->coin)/sizeof(s16); i++) (((u16 *)&dst->coin))[i] = SLGet16(src+32+i*2);
    for(i=0; i<sizeof(dst->coinTotalMg)/sizeof(s16); i++) (((u16 *)&dst->coinTotalMg))[i] = SLGet16(src+34+i*2);
    for(i=0; i<sizeof(dst->coinTotal)/sizeof(s16); i++) (((u16 *)&dst->coinTotal))[i] = SLGet16(src+36+i*2);
    for(i=0; i<sizeof(dst->coinMax)/sizeof(s16); i++) (((u16 *)&dst->coinMax))[i] = SLGet16(src+38+i*2);
    for(i=0; i<sizeof(dst->coinBattle)/sizeof(s16); i++) (((u16 *)&dst->coinBattle))[i] = SLGet16(src+40+i*2);
    for(i=0; i<sizeof(dst->mgCoin)/sizeof(s16); i++) (((u16 *)&dst->mgCoin))[i] = SLGet16(src+42+i*2);
    for(i=0; i<sizeof(dst->mgCoinBonus)/sizeof(s16); i++) (((u16 *)&dst->mgCoinBonus))[i] = SLGet16(src+44+i*2);
    for(i=0; i<sizeof(dst->mgScore)/sizeof(s32); i++) (((u32 *)&dst->mgScore))[i] = SLGet32(src+48+i*4);
    for(i=0; i<sizeof(dst->star)/sizeof(s16); i++) (((u16 *)&dst->star))[i] = SLGet16(src+52+i*2);
    for(i=0; i<sizeof(dst->starMax)/sizeof(s16); i++) (((u16 *)&dst->starMax))[i] = SLGet16(src+54+i*2);
    for(i=0; i<sizeof(dst->starStat)/sizeof(s16); i++) (((u16 *)&dst->starStat))[i] = SLGet16(src+56+i*2);
    for(i=0; i<sizeof(dst->coinStat)/sizeof(s16); i++) (((u16 *)&dst->coinStat))[i] = SLGet16(src+160+i*2);
}

static void SLPackGWSYSTEM(u8 *dst, const GWSYSTEM *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWSYSTEM);
    SLPutBits(dst, 0, 1, src->partyF);
    SLPutBits(dst, 1, 1, src->teamF);
    memcpy(dst+1, &src->storyDif, sizeof(src->storyDif));
    SLPutBits(dst, 16, 1, src->bonusStarF);
    SLPutBits(dst, 17, 1, src->mgInstF);
    SLPutBits(dst, 18, 1, src->mgComF);
    SLPutBits(dst, 19, 3, src->mgPack);
    SLPutBits(dst, 22, 2, src->messSpeed);
    SLPutBits(dst, 24, 2, src->saveMode);
    memcpy(dst+4, &src->turnNo, sizeof(src->turnNo));
    memcpy(dst+5, &src->turnMax, sizeof(src->turnMax));
    memcpy(dst+6, &src->starFlag, sizeof(src->starFlag));
    memcpy(dst+7, &src->starTotal, sizeof(src->starTotal));
    SLPutBits(dst, 64, 3, src->starPos);
    SLPutBits(dst, 67, 5, src->boardNo);
    memcpy(dst+9, &src->last5Effect, sizeof(src->last5Effect));
    memcpy(dst+10, &src->turnPlayerNo, sizeof(src->turnPlayerNo));
    memcpy(dst+11, &src->unk, sizeof(src->unk));
    for(i=0; i<sizeof(src->saiMasuId)/sizeof(s16); i++) SLPut16(dst+14+i*2, ((const u16 *)&src->saiMasuId)[i]);
    for(i=0; i<sizeof(src->mbSaveWork)/sizeof(u32); i++) SLPut32(dst+16+i*4, ((const u32 *)&src->mbSaveWork)[i]);
    memcpy(dst+48, &src->messDelay, sizeof(src->messDelay));
    SLPutBits(dst, 392, 4, src->mgEvent);
    memcpy(dst+50, &src->playerMode, sizeof(src->playerMode));
    for(i=0; i<sizeof(src->mgNo)/sizeof(u16); i++) SLPut16(dst+52+i*2, ((const u16 *)&src->mgNo)[i]);
    for(i=0; i<sizeof(src->subGameNo)/sizeof(s16); i++) SLPut16(dst+54+i*2, ((const u16 *)&src->subGameNo)[i]);
    for(i=0; i<sizeof(src->bankCoin)/sizeof(u16); i++) SLPut16(dst+56+i*2, ((const u16 *)&src->bankCoin)[i]);
    for(i=0; i<sizeof(src->masuCapsule)/sizeof(s16); i++) SLPut16(dst+58+i*2, ((const u16 *)&src->masuCapsule)[i]);
    memcpy(dst+570, &src->flag, sizeof(src->flag));
}

static void SLUnpackGWSYSTEM(GWSYSTEM *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWSYSTEM));
    dst->partyF = SLGetBits(src, 0, 1);
    dst->teamF = SLGetBits(src, 1, 1);
    memcpy(&dst->storyDif, src+1, sizeof(dst->storyDif));
    dst->bonusStarF = SLGetBits(src, 16, 1);
    dst->mgInstF = SLGetBits(src, 17, 1);
    dst->mgComF = SLGetBits(src, 18, 1);
    dst->mgPack = SLGetBits(src, 19, 3);
    dst->messSpeed = SLGetBits(src, 22, 2);
    dst->saveMode = SLGetBits(src, 24, 2);
    memcpy(&dst->turnNo, src+4, sizeof(dst->turnNo));
    memcpy(&dst->turnMax, src+5, sizeof(dst->turnMax));
    memcpy(&dst->starFlag, src+6, sizeof(dst->starFlag));
    memcpy(&dst->starTotal, src+7, sizeof(dst->starTotal));
    dst->starPos = SLGetBits(src, 64, 3);
    dst->boardNo = SLGetBits(src, 67, 5);
    memcpy(&dst->last5Effect, src+9, sizeof(dst->last5Effect));
    memcpy(&dst->turnPlayerNo, src+10, sizeof(dst->turnPlayerNo));
    memcpy(&dst->unk, src+11, sizeof(dst->unk));
    for(i=0; i<sizeof(dst->saiMasuId)/sizeof(s16); i++) (((u16 *)&dst->saiMasuId))[i] = SLGet16(src+14+i*2);
    for(i=0; i<sizeof(dst->mbSaveWork)/sizeof(u32); i++) (((u32 *)&dst->mbSaveWork))[i] = SLGet32(src+16+i*4);
    memcpy(&dst->messDelay, src+48, sizeof(dst->messDelay));
    dst->mgEvent = SLGetBits(src, 392, 4);
    memcpy(&dst->playerMode, src+50, sizeof(dst->playerMode));
    for(i=0; i<sizeof(dst->mgNo)/sizeof(u16); i++) (((u16 *)&dst->mgNo))[i] = SLGet16(src+52+i*2);
    for(i=0; i<sizeof(dst->subGameNo)/sizeof(s16); i++) (((u16 *)&dst->subGameNo))[i] = SLGet16(src+54+i*2);
    for(i=0; i<sizeof(dst->bankCoin)/sizeof(u16); i++) (((u16 *)&dst->bankCoin))[i] = SLGet16(src+56+i*2);
    for(i=0; i<sizeof(dst->masuCapsule)/sizeof(s16); i++) (((u16 *)&dst->masuCapsule))[i] = SLGet16(src+58+i*2);
    memcpy(&dst->flag, src+570, sizeof(dst->flag));
}

static void SLPackGWCOMMON(u8 *dst, const GWCOMMON *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWCOMMON);
    memcpy(dst+0, &src->magic, sizeof(src->magic));
    for(i=0; i<sizeof(src->unk4)/sizeof(u16); i++) SLPut16(dst+4+i*2, ((const u16 *)&src->unk4)[i]);
    memcpy(dst+6, &src->languageNo, sizeof(src->languageNo));
    memcpy(dst+7, &src->soundOutputMode, sizeof(src->soundOutputMode));
    memcpy(dst+8, &src->rumbleF, sizeof(src->rumbleF));
    for(i=0; i<sizeof(src->totalStar)/sizeof(u16); i++) SLPut16(dst+10+i*2, ((const u16 *)&src->totalStar)[i]);
    for(i=0; i<sizeof(src->time)/sizeof(OSTime); i++) SLPut64(dst+16+i*8, ((const u64 *)&src->time)[i]);
    memcpy(dst+24, &src->name, sizeof(src->name));
    for(i=0; i<sizeof(src->mgUnlock)/sizeof(u32); i++) SLPut32(dst+44+i*4, ((const u32 *)&src->mgUnlock)[i]);
    for(i=0; i<sizeof(src->mgRecord)/sizeof(u32); i++) SLPut32(dst+60+i*4, ((const u32 *)&src->mgRecord)[i]);
    for(i=0; i<sizeof(src->charPlayNum)/sizeof(u16); i++) SLPut16(dst+108+i*2, ((const u16 *)&src->charPlayNum)[i]);
    for(i=0; i<sizeof(src->playNum)/sizeof(u16); i++) SLPut16(dst+308+i*2, ((const u16 *)&src->playNum)[i]);
    for(i=0; i<sizeof(src->boardMaxStar)/sizeof(u16); i++) SLPut16(dst+328+i*2, ((const u16 *)&src->boardMaxStar)[i]);
    for(i=0; i<sizeof(src->boardMaxCoin)/sizeof(u16); i++) SLPut16(dst+528+i*2, ((const u16 *)&src->boardMaxCoin)[i]);
    memcpy(dst+728, &src->storyBoardNo, sizeof(src->storyBoardNo));
    memcpy(dst+733, &src->storyNo, sizeof(src->storyNo));
    memcpy(dst+734, &src->storyRank, sizeof(src->storyRank));
    for(i=0; i<sizeof(src->storyPlayNum)/sizeof(u16); i++) SLPut16(dst+740+i*2, ((const u16 *)&src->storyPlayNum)[i]);
    for(i=0; i<sizeof(src->charStoryPlayNum)/sizeof(u16); i++) SLPut16(dst+760+i*2, ((const u16 *)&src->charStoryPlayNum)[i]);
    memcpy(dst+960, &src->charStoryRank, sizeof(src->charStoryRank));
    SLPutBits(dst, 8480, 1, src->storyContinue);
    SLPutBits(dst, 8481, 1, src->partyContinue);
    SLPutBits(dst, 8482, 1, src->w07Unlock);
    SLPutBits(dst, 8483, 1, src->veryHardUnlock);
    SLPutBits(dst, 8484, 1, src->m562VeryHardUnlock);
    SLPutBits(dst, 8485, 1, src->unk424_2);
    SLPutBits(dst, 8486, 1, src->unk424_3);
    SLPutBits(dst, 8487, 1, src->unk424_4);
    SLPutBits(dst, 8488, 1, src->unk425_1);
    SLPutBits(dst, 8489, 1, src->unk425_2);
    SLPutBits(dst, 8490, 1, src->storyMgInstF);
    SLPutBits(dst, 8491, 1, src->storyMgComF);
    SLPutBits(dst, 8492, 3, src->storyMgPack);
    SLPutBits(dst, 8496, 2, src->storyMessSpeed);
    SLPutBits(dst, 8498, 2, src->storySaveMode);
    SLPutBits(dst, 8500, 1, src->partyMgInstF);
    SLPutBits(dst, 8501, 1, src->partyMgComF);
    SLPutBits(dst, 8504, 3, src->partyMgPack);
    SLPutBits(dst, 8507, 2, src->partyMessSpeed);
    SLPutBits(dst, 8509, 2, src->partySaveMode);
    for(i=0; i<sizeof(src->sdPoint)/sizeof(u32); i++) SLPut32(dst+1064+i*4, ((const u32 *)&src->sdPoint)[i]);
    SLPutBits(dst, 8640, 1, src->unkSdFlag);
    SLPutBits(dst, 8641, 1, src->unkSdFlag2);
    for(i=0; i<sizeof(src->sdVsPlayCnt)/sizeof(u16); i++) SLPut16(dst+1082+i*2, ((const u16 *)&src->sdVsPlayCnt)[i]);
    for(i=0; i<sizeof(src->sdVsWinCnt)/sizeof(u16); i++) SLPut16(dst+1084+i*2, ((const u16 *)&src->sdVsWinCnt)[i]);
    for(i=0; i<sizeof(src->decaScore)/sizeof(GWDECASCORE); i++) SLPackGWDECASCORE(dst+1096+i*SL_GC_SIZEOF_GWDECASCORE, ((const GWDECASCORE *)&src->decaScore)+i);
    for(i=0; i<sizeof(src->decaHighScore)/sizeof(u16); i++) SLPut16(dst+1336+i*2, ((const u16 *)&src->decaHighScore)[i]);
    memcpy(dst+1356, &src->unk54C, sizeof(src->unk54C));
}

static void SLUnpackGWCOMMON(GWCOMMON *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWCOMMON));
    memcpy(&dst->magic, src+0, sizeof(dst->magic));
    for(i=0; i<sizeof(dst->unk4)/sizeof(u16); i++) (((u16 *)&dst->unk4))[i] = SLGet16(src+4+i*2);
    memcpy(&dst->languageNo, src+6, sizeof(dst->languageNo));
    memcpy(&dst->soundOutputMode, src+7, sizeof(dst->soundOutputMode));
    memcpy(&dst->rumbleF, src+8, sizeof(dst->rumbleF));
    for(i=0; i<sizeof(dst->totalStar)/sizeof(u16); i++) (((u16 *)&dst->totalStar))[i] = SLGet16(src+10+i*2);
    for(i=0; i<sizeof(dst->time)/sizeof(OSTime); i++) (((u64 *)&dst->time))[i] = SLGet64(src+16+i*8);
    memcpy(&dst->name, src+24, sizeof(dst->name));
    for(i=0; i<sizeof(dst->mgUnlock)/sizeof(u32); i++) (((u32 *)&dst->mgUnlock))[i] = SLGet32(src+44+i*4);
    for(i=0; i<sizeof(dst->mgRecord)/sizeof(u32); i++) (((u32 *)&dst->mgRecord))[i] = SLGet32(src+60+i*4);
    for(i=0; i<sizeof(dst->charPlayNum)/sizeof(u16); i++) (((u16 *)&dst->charPlayNum))[i] = SLGet16(src+108+i*2);
    for(i=0; i<sizeof(dst->playNum)/sizeof(u16); i++) (((u16 *)&dst->playNum))[i] = SLGet16(src+308+i*2);
    for(i=0; i<sizeof(dst->boardMaxStar)/sizeof(u16); i++) (((u16 *)&dst->boardMaxStar))[i] = SLGet16(src+328+i*2);
    for(i=0; i<sizeof(dst->boardMaxCoin)/sizeof(u16); i++) (((u16 *)&dst->boardMaxCoin))[i] = SLGet16(src+528+i*2);
    memcpy(&dst->storyBoardNo, src+728, sizeof(dst->storyBoardNo));
    memcpy(&dst->storyNo, src+733, sizeof(dst->storyNo));
    memcpy(&dst->storyRank, src+734, sizeof(dst->storyRank));
    for(i=0; i<sizeof(dst->storyPlayNum)/sizeof(u16); i++) (((u16 *)&dst->storyPlayNum))[i] = SLGet16(src+740+i*2);
    for(i=0; i<sizeof(dst->charStoryPlayNum)/sizeof(u16); i++) (((u16 *)&dst->charStoryPlayNum))[i] = SLGet16(src+760+i*2);
    memcpy(&dst->charStoryRank, src+960, sizeof(dst->charStoryRank));
    dst->storyContinue = SLGetBits(src, 8480, 1);
    dst->partyContinue = SLGetBits(src, 8481, 1);
    dst->w07Unlock = SLGetBits(src, 8482, 1);
    dst->veryHardUnlock = SLGetBits(src, 8483, 1);
    dst->m562VeryHardUnlock = SLGetBits(src, 8484, 1);
    dst->unk424_2 = SLGetBits(src, 8485, 1);
    dst->unk424_3 = SLGetBits(src, 8486, 1);
    dst->unk424_4 = SLGetBits(src, 8487, 1);
    dst->unk425_1 = SLGetBits(src, 8488, 1);
    dst->unk425_2 = SLGetBits(src, 8489, 1);
    dst->storyMgInstF = SLGetBits(src, 8490, 1);
    dst->storyMgComF = SLGetBits(src, 8491, 1);
    dst->storyMgPack = SLGetBits(src, 8492, 3);
    dst->storyMessSpeed = SLGetBits(src, 8496, 2);
    dst->storySaveMode = SLGetBits(src, 8498, 2);
    dst->partyMgInstF = SLGetBits(src, 8500, 1);
    dst->partyMgComF = SLGetBits(src, 8501, 1);
    dst->partyMgPack = SLGetBits(src, 8504, 3);
    dst->partyMessSpeed = SLGetBits(src, 8507, 2);
    dst->partySaveMode = SLGetBits(src, 8509, 2);
    for(i=0; i<sizeof(dst->sdPoint)/sizeof(u32); i++) (((u32 *)&dst->sdPoint))[i] = SLGet32(src+1064+i*4);
    dst->unkSdFlag = SLGetBits(src, 8640, 1);
    dst->unkSdFlag2 = SLGetBits(src, 8641, 1);
    for(i=0; i<sizeof(dst->sdVsPlayCnt)/sizeof(u16); i++) (((u16 *)&dst->sdVsPlayCnt))[i] = SLGet16(src+1082+i*2);
    for(i=0; i<sizeof(dst->sdVsWinCnt)/sizeof(u16); i++) (((u16 *)&dst->sdVsWinCnt))[i] = SLGet16(src+1084+i*2);
    for(i=0; i<sizeof(dst->decaScore)/sizeof(GWDECASCORE); i++) SLUnpackGWDECASCORE(((GWDECASCORE *)&dst->decaScore)+i, src+1096+i*SL_GC_SIZEOF_GWDECASCORE);
    for(i=0; i<sizeof(dst->decaHighScore)/sizeof(u16); i++) (((u16 *)&dst->decaHighScore))[i] = SLGet16(src+1336+i*2);
    memcpy(&dst->unk54C, src+1356, sizeof(dst->unk54C));
}

static void SLPackGWSDCOMMON(u8 *dst, const GWSDCOMMON *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, SL_GC_SIZEOF_GWSDCOMMON);
    memcpy(dst+0, &src->unk0, sizeof(src->unk0));
    memcpy(dst+1, &src->unk1, sizeof(src->unk1));
    memcpy(dst+2, &src->unk2, sizeof(src->unk2));
    for(i=0; i<sizeof(src->partFlag)/sizeof(u16); i++) SLPut16(dst+12+i*2, ((const u16 *)&src->partFlag)[i]);
    for(i=0; i<sizeof(src->picNo)/sizeof(u16); i++) SLPut16(dst+20+i*2, ((const u16 *)&src->picNo)[i]);
    for(i=0; i<sizeof(src->machine)/sizeof(GWSDMACHINE); i++) SLPackGWSDMACHINE(dst+22+i*SL_GC_SIZEOF_GWSDMACHINE, ((const GWSDMACHINE *)&src->machine)+i);
    for(i=0; i<sizeof(src->picture)/sizeof(GWSDPICTURE); i++) SLPackGWSDPICTURE(dst+66+i*SL_GC_SIZEOF_GWSDPICTURE, ((const GWSDPICTURE *)&src->picture)+i);
    SLPutBits(dst, 2608, 1, src->battleEasyWinF);
    SLPutBits(dst, 2609, 1, src->battleNormalWinF);
    SLPutBits(dst, 2610, 1, src->battleHardWinF);
    SLPutBits(dst, 2611, 1, src->flagEasyWinF);
    SLPutBits(dst, 2612, 1, src->flagNormalWinF);
    SLPutBits(dst, 2613, 1, src->flagHardWinF);
    SLPutBits(dst, 2614, 1, src->rabbitEasyWinF);
    SLPutBits(dst, 2615, 1, src->rabbitNormalWinF);
    SLPutBits(dst, 2616, 1, src->rabbitHardWinF);
    SLPutBits(dst, 2617, 1, src->extCharSelF);
    SLPutBits(dst, 2618, 1, src->unkFlag);
    SLPutBits(dst, 2619, 1, src->newPart1F);
    SLPutBits(dst, 2620, 1, src->newPart2F);
    SLPutBits(dst, 2621, 1, src->newPart3F);
    for(i=0; i<sizeof(src->prevPoint)/sizeof(u16); i++) SLPut16(dst+328+i*2, ((const u16 *)&src->prevPoint)[i]);
}

static void SLUnpackGWSDCOMMON(GWSDCOMMON *dst, const u8 *src)
{
    u32 i;
    (void)i;
    memset(dst, 0, sizeof(GWSDCOMMON));
    memcpy(&dst->unk0, src+0, sizeof(dst->unk0));
    memcpy(&dst->unk1, src+1, sizeof(dst->unk1));
    memcpy(&dst->unk2, src+2, sizeof(dst->unk2));
    for(i=0; i<sizeof(dst->partFlag)/sizeof(u16); i++) (((u16 *)&dst->partFlag))[i] = SLGet16(src+12+i*2);
    for(i=0; i<sizeof(dst->picNo)/sizeof(u16); i++) (((u16 *)&dst->picNo))[i] = SLGet16(src+20+i*2);
    for(i=0; i<sizeof(dst->machine)/sizeof(GWSDMACHINE); i++) SLUnpackGWSDMACHINE(((GWSDMACHINE *)&dst->machine)+i, src+22+i*SL_GC_SIZEOF_GWSDMACHINE);
    for(i=0; i<sizeof(dst->picture)/sizeof(GWSDPICTURE); i++) SLUnpackGWSDPICTURE(((GWSDPICTURE *)&dst->picture)+i, src+66+i*SL_GC_SIZEOF_GWSDPICTURE);
    dst->battleEasyWinF = SLGetBits(src, 2608, 1);
    dst->battleNormalWinF = SLGetBits(src, 2609, 1);
    dst->battleHardWinF = SLGetBits(src, 2610, 1);
    dst->flagEasyWinF = SLGetBits(src, 2611, 1);
    dst->flagNormalWinF = SLGetBits(src, 2612, 1);
    dst->flagHardWinF = SLGetBits(src, 2613, 1);
    dst->rabbitEasyWinF = SLGetBits(src, 2614, 1);
    dst->rabbitNormalWinF = SLGetBits(src, 2615, 1);
    dst->rabbitHardWinF = SLGetBits(src, 2616, 1);
    dst->extCharSelF = SLGetBits(src, 2617, 1);
    dst->unkFlag = SLGetBits(src, 2618, 1);
    dst->newPart1F = SLGetBits(src, 2619, 1);
    dst->newPart2F = SLGetBits(src, 2620, 1);
    dst->newPart3F = SLGetBits(src, 2621, 1);
    for(i=0; i<sizeof(dst->prevPoint)/sizeof(u16); i++) (((u16 *)&dst->prevPoint))[i] = SLGet16(src+328+i*2);
}

#endif

#define SL_CUR_SLOT_MESS (MESS_MPSYSTEM_CARD_SLOTA+curSlotNo)

#define SL_MESSID_NONE -1

#define SL_MESS_NOCARD 0
#define SL_MESS_FATAL_ERROR 1
#define SL_MESS_CARD_NOENT 2
#define SL_MESS_CARD_INSSPACE 3
#define SL_MESS_CARD_FULL 4
#define SL_MESS_FORMAT_CHOICE 5
#define SL_MESS_FORMAT_ERROR 6
#define SL_MESS_WRONGDEVICE 7
#define SL_MESS_CARD_INVALID 8
#define SL_MESS_SERIAL_INVALID 9
#define SL_MESS_NOSAVE_CHOICE 10
#define SL_MESS_CARD_REINSERT 11
#define SL_MESS_CARD_FORMAT_UNMOUNT 12

void SLCurBoxNoSet(s16 boxNo);

u64 SLSerialNo[2] = {};
static u32 boxDataOfs[SAVE_BOX_MAX*2] = {
    SAVE_BOX_OFS(0),
    SAVE_BOX_OFS(1),
    SAVE_BOX_OFS(2),
    SAVE_BOXBACKUP_OFS(0),
    SAVE_BOXBACKUP_OFS(1),
    SAVE_BOXBACKUP_OFS(2)
};

static u8 commentTbl[2][CARD_COMMENT_SIZE/2] = {
    "Mario Party 5",
    "00/00/0000"
};

BOOL SaveEnableF = TRUE;
static int SLCurWinId = HUWIN_NONE;
char SLSaveFileName[] = "MARIPA5";
char SLEraseStr[] = "ERASE";
HUWINID SLWinId = HUWIN_NONE;

u8 ATTRIBUTE_ALIGN(32) saveBuf[2][SAVE_BUF_SIZE];
CARDFileInfo curFileInfo;

BOOL saveExecF;
u8 curBoxNo;
s16 curSlotNo;

static HUWINID SLMessWinCreate(s32 mesNum, s32 insertMesNum1, s32 insertMesNum2, s16 posY);
static void SLMessWinKill(HUWINID winId);

void SLWinClose(void)
{
    SLWinId = HUWIN_NONE;
}

s32 SLFileOpen(char *fileName)
{
    s32 result;
    if(SaveEnableF == FALSE) {
        return CARD_RESULT_READY;
    }
    mount:
    result = SLCardMount(curSlotNo);
    if(result < 0) {
        return result;
    }
    result = HuCardOpen(curSlotNo, fileName, &curFileInfo);
    if(result == CARD_RESULT_NOFILE) {
        return CARD_RESULT_NOFILE;
    } else if(result == CARD_RESULT_WRONGDEVICE) {
        SLMessOut(SL_MESS_WRONGDEVICE);
        return CARD_RESULT_FATAL_ERROR;
    } else if(result == CARD_RESULT_FATAL_ERROR) {
        SLMessOut(SL_MESS_FATAL_ERROR);
        return CARD_RESULT_FATAL_ERROR;
    } else if(result == CARD_RESULT_NOCARD) {
        SLMessOut(SL_MESS_NOCARD);
        return CARD_RESULT_NOCARD;
    } else if(result == CARD_RESULT_BROKEN) {
        result = HuCardSectorSizeGet(curSlotNo);
        if(result > 0 && result != SAVE_SECTOR_SIZE) {
            SLMessOut(SL_MESS_CARD_INVALID);
            return CARD_RESULT_WRONGDEVICE;
        } else {
            UnMountCnt = 0;
            result = SLMessOut(SL_MESS_FORMAT_CHOICE);
            if(result == 0) {
                result = SLFormat(curSlotNo);
                if(result == CARD_RESULT_READY) {
                    goto mount;
                } else {
                    return result;
                }
            } else {
                return CARD_RESULT_NOFILE;
            }
        }
    }
    return CARD_RESULT_READY;
}

s32 SLFileCreate(char *fileName, u32 size, void *addr)
{
    s32 result;
    u32 byteNotUsed;
    u32 filesNotUsed;
    void *eraseBuf;
    int winId;
    if(SaveEnableF == FALSE) {
        return CARD_RESULT_READY;
    }
    result = SLCardMount(curSlotNo);
    if(result < 0) {
        return result;
    }
    result = HuCardSectorSizeGet(curSlotNo);
    if(result < 0 && result != SAVE_SECTOR_SIZE) {
        SLMessOut(SL_MESS_CARD_INVALID);
        return CARD_RESULT_FATAL_ERROR;
    }
    result = HuCardFreeSpaceGet(curSlotNo, &byteNotUsed, &filesNotUsed);
    if(filesNotUsed == 0 && size > byteNotUsed) {
        SLMessOut(SL_MESS_CARD_FULL);
        return CARD_RESULT_INSSPACE;
    }
    if(filesNotUsed == 0) {
        SLMessOut(SL_MESS_CARD_NOENT);
        return CARD_RESULT_INSSPACE;
    }
    if(size > byteNotUsed) {
        SLMessOut(SL_MESS_CARD_INSSPACE);
        return CARD_RESULT_INSSPACE;
    }
    winId = SLMessWinCreate(MESS_MPSYSTEM_CARD_CREATEFILE, SL_CUR_SLOT_MESS, SL_MESSID_NONE, 200);
    HuSRDisableF = TRUE;
    result = HuCardCreate(curSlotNo, fileName, size, &curFileInfo);
    if(result < 0) {
        SLMessWinKill(winId);
        HuSRDisableF = FALSE;
    }
    if(result == CARD_RESULT_NOCARD) {
        SLMessOut(SL_MESS_NOCARD);
        return CARD_RESULT_NOCARD;
    }
    if(result < 0) {
        SLMessOut(SL_MESS_FATAL_ERROR);
        return CARD_RESULT_FATAL_ERROR;
    }
    eraseBuf = HuMemDirectMalloc(HEAP_HEAP, size);
    memset(eraseBuf, size, 0);
    memcpy(eraseBuf, SLEraseStr, sizeof(SLEraseStr));
    result = HuCardWrite(&curFileInfo, eraseBuf, size, 0);
    if(result == CARD_RESULT_READY) {
        result = HuCardWrite(&curFileInfo, addr, size, 0);
    }
    HuMemDirectFree(eraseBuf);
    HuSRDisableF = FALSE;
    if(result < 0) {
        SLMessWinKill(winId);
    }
    if(result == CARD_RESULT_NOCARD) {
        SLMessOut(SL_MESS_NOCARD);
        return CARD_RESULT_NOCARD;
    }
    if(result < 0) {
        SLMessOut(SL_MESS_FATAL_ERROR);
        return CARD_RESULT_FATAL_ERROR;
    }
    result = SLStatSet(FALSE);
    SLMessWinKill(winId);
    if(result < 0) {
        return result;
    } else {
        return CARD_RESULT_READY;
    }
}

s32 SLFileWrite(s32 length, void *addr)
{
    int winId;
    s32 result;
    HuVec2f size;
    if(SaveEnableF == FALSE) {
        return CARD_RESULT_READY;
    }
    HuWinInit(1);
    HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
    HuWinMesMaxSizeGet(1, &size, MESS_MPSYSTEM_MES_CARD_WRITE);
    winId = HuWinExCreateFrame(-10000, 200, size.x, size.y, HUWIN_SPEAKER_NONE, 2);
    HuWinExOpen(winId);
    HuWinInsertMesSet(winId, SL_CUR_SLOT_MESS, 0);
    HuWinMesSet(winId, MESS_MPSYSTEM_MES_CARD_WRITE);
    HuWinMesWait(winId);
    HuPrcSleep(60);
    SLSerialNoGet();
    HuSRDisableF = TRUE;
    result = HuCardWrite(&curFileInfo, addr, length, 0);
    HuSRDisableF = FALSE;
    if(result == CARD_RESULT_READY) {
        result = SLStatSet(FALSE);
    }
    HuWinExClose(winId);
    HuWinExKill(winId);
    (void)winId;
    (void)winId;
    return result;
}

s32 SLFileRead(s32 length, void *addr)
{
    s32 result;
    if(SaveEnableF == FALSE) {
        return CARD_RESULT_READY;
    }
    SLSerialNoGet();
    result = HuCardRead(&curFileInfo, addr, length, 0);
    if(result == CARD_RESULT_NOCARD) {
        SLMessOut(SL_MESS_NOCARD);
    } else if(result < 0) {
        SLMessOut(SL_MESS_FATAL_ERROR);
    }
    return result;
}

s32 SLFileClose(void)
{
    s32 result;
    if(SaveEnableF == FALSE) {
        return CARD_RESULT_READY;
    }
    result = HuCardClose(&curFileInfo);
    return result;
}

void SLCurSlotNoSet(s16 slotNo)
{
    curSlotNo = slotNo;
}

s16 SLCurSlotNoGet(void)
{
    return curSlotNo;
}

void SLCurBoxNoSet(s16 boxNo)
{
    curBoxNo = boxNo;
}

s16 SLCurBoxNoGet(void)
{
    return curBoxNo;
}

void SLSaveFlagSet(BOOL saveFlag)
{
    if(saveFlag == FALSE) {
        GwCommon.partyContinue = 0;
        GwCommon.storyContinue = 0;
    }
    SaveEnableF = saveFlag;
}

BOOL SLSaveFlagGet(void)
{
    return SaveEnableF;
}

void SLSaveEmptyMark(s16 slotNo, s16 boxNo)
{
    memcpy(&saveBuf[slotNo][SLBoxDataOffsetGet(boxNo)], "EMPT", 4);
    memcpy(&saveBuf[slotNo][SLBoxDataOffsetGet(boxNo+SAVE_BOXNO_BACKUP)], "EMPT", 4);
}

void SLSaveDataSlotMake(s16 slotNo, BOOL eraseF, OSTime *saveTime)
{
    u8 *buf = &saveBuf[slotNo][0];
    ANIMDATA *anim;
    u16 checkSum;
    if(eraseF) {
        memset(buf, 0xFF, SAVE_BUF_SIZE);
    }
    memcpy(buf, &commentTbl[0][0], CARD_COMMENT_SIZE/2);
    memcpy(buf+SAVE_COMMENT_DATE_OFS, &commentTbl[1][0], CARD_COMMENT_SIZE/2);
    anim = HuSprAnimDataRead(WIN_ANM_saveBanner);
    memcpy(buf+SAVE_BANNER_OFS, anim->bmp->data, CARD_BANNER_WIDTH*CARD_BANNER_HEIGHT);
    memcpy(buf+SAVE_BANNER_TLUT_OFS, anim->bmp->palData, 512);
    anim = HuSprAnimDataRead(WIN_ANM_saveIcon1+frandmod(4));
    memcpy(buf+SAVE_ICON_OFS, anim->bmp->data, CARD_ICON_WIDTH*CARD_ICON_HEIGHT*4);
    memcpy(buf+SAVE_ICON_TLUT_OFS, anim->bmp->palData, 512);
    SLSaveDataInfoSet(slotNo, saveTime);
    checkSum = SLCheckSumSlotGet(slotNo, 0, SAVE_ICONBANNER_SIZE);
    saveBuf[slotNo][SAVE_ICONBANNER_CHECKSUM_OFS] = checkSum >> 8;
    saveBuf[slotNo][SAVE_ICONBANNER_CHECKSUM_OFS+1] = checkSum & 0xFF;
}

void SLSaveDataMake(BOOL eraseF, OSTime *saveTime)
{
    SLSaveDataSlotMake(curSlotNo, eraseF, saveTime);
}

void SLSaveDataInfoSet(s16 slotNo, OSTime *saveTime)
{
    OSCalendarTime calendarTime;
    s16 digit;
    u16 year;
    u16 checkSum;
    OSTicksToCalendarTime(*saveTime, &calendarTime);
    digit = (calendarTime.mon+1)/10;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS] = digit+'0';
    digit = (calendarTime.mon+1)%10;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+1] = digit+'0';
    digit = (calendarTime.mday)/10;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+3] = digit+'0';
    digit = (calendarTime.mday)%10;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+4] = digit+'0';
    year = calendarTime.year;
    digit = year/1000;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+6] = digit+'0';
    year -= digit*1000;
    digit = year/100;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+7] = digit+'0';
    year -= digit*100;
    digit = year/10;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+8] = digit+'0';
    year -= digit*10;
    saveBuf[slotNo][SAVE_COMMENT_DATE_OFS+9] = year+'0';
    checkSum = SLCheckSumGet(0, SAVE_ICONBANNER_SIZE);
    saveBuf[slotNo][SAVE_ICONBANNER_SIZE] = checkSum >> 8;
    saveBuf[slotNo][SAVE_ICONBANNER_SIZE+1] = checkSum & 0xFF;
}

void SLCommonSet(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    OSTime time = OSGetTime();
    GwCommon.time = time;
    memcpy(&GwCommon.magic[0], "SAVE", 4);
#ifdef TARGET_PC
    SLPackGWCOMMON(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_COMMON_OFS], &GwCommon);
#else
    memcpy(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_COMMON_OFS], &GwCommon, sizeof(GWCOMMON));
#endif
    SLSaveDataInfoSet(curSlotNo, &time);
}

void SLCommonSaveCopy(GWCOMMON *commonP, s16 slotNo, s16 boxNo)
{
    u32 boxOfs = boxDataOfs[boxNo];
#ifdef TARGET_PC
    SLPackGWCOMMON(&saveBuf[slotNo][boxOfs+SAVE_BOX_COMMON_OFS], commonP);
#else
    memcpy(&saveBuf[slotNo][boxOfs+SAVE_BOX_COMMON_OFS], commonP, sizeof(GWCOMMON));
#endif
}

void SLBoardSave(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    s16 i;
#ifdef TARGET_PC
    SLPackGWSYSTEM(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_SYSTEM_OFS], &GwSystem);
#else
    memcpy(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_SYSTEM_OFS], &GwSystem, sizeof(GWSYSTEM));
#endif
    for(i=0; i<GW_PLAYER_MAX; i++) {
#ifdef TARGET_PC
        SLPackGWPLAYER(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_PLAYER_OFS+(i*SAVE_SIZEOF(GWPLAYER))], &GwPlayer[i]);
#else
        memcpy(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_PLAYER_OFS+(i*sizeof(GWPLAYER))], &GwPlayer[i], sizeof(GWPLAYER));
#endif
    }
    (void)i;
    (void)i;
    (void)i;
}

void SLBoardSaveStory(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    s16 i;
#ifdef TARGET_PC
    SLPackGWSYSTEM(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_SYSTEM_OFS], &GwSystem);
#else
    memcpy(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_SYSTEM_OFS], &GwSystem, sizeof(GWSYSTEM));
#endif
    for(i=0; i<GW_PLAYER_MAX; i++) {
#ifdef TARGET_PC
        SLPackGWPLAYER(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_PLAYER_OFS+(i*SAVE_SIZEOF(GWPLAYER))], &GwPlayer[i]);
#else
        memcpy(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_PLAYER_OFS+(i*sizeof(GWPLAYER))], &GwPlayer[i], sizeof(GWPLAYER));
#endif
    }
    (void)i;
    (void)i;
    (void)i;
}

s32 SLSave(void)
{
    s32 result;
    SLCheckSumBoxAllSet();
    SLSaveBackup();
    repeat:
    result = SLFileOpen(SLSaveFileName);
    if(result == CARD_RESULT_NOFILE) {
        if(!SLSerialNoCheck()) {
            SLMessOut(SL_MESS_SERIAL_INVALID);
            goto savefail;
        } else {
            SLCurWinId = SLMessWinCreate(MESS_MPSYSTEM_MES_SAVE_SAVE, SL_CUR_SLOT_MESS, -1, 150);
            result = SLFileCreate(SLSaveFileName, SAVE_BUF_SIZE, &saveBuf[curSlotNo][0]);
            SLMessWinKill(SLCurWinId);
            SLCurWinId = HUWIN_NONE;
            if(result < 0) {
                goto savefail;
            }
            SLSerialNoGet();
        }
    } else if(result == CARD_RESULT_NOCARD) {
        result = SLMessOut(SL_MESS_NOSAVE_CHOICE);
        if(result != 0) {
            SLMessOut(SL_MESS_CARD_REINSERT);
            goto repeat;
        }
        SLSaveFlagSet(FALSE);
        goto unmount;
    } else if(result < 0) {
        goto savefail;
    } else {
        if(!SLSerialNoCheck()) {
            SLMessOut(SL_MESS_SERIAL_INVALID);
            goto savefail;
        }
        SLCurWinId = SLMessWinCreate(MESS_MPSYSTEM_MES_SAVE_SAVE, SL_CUR_SLOT_MESS, -1, 150);
        result = SLFileWrite(SAVE_BUF_SIZE, &saveBuf[curSlotNo][0]);
        SLMessWinKill(SLCurWinId);
        SLCurWinId = HUWIN_NONE;
        if(result == CARD_RESULT_NOCARD) {
            SLMessOut(SL_MESS_NOCARD);
        } else if(result == CARD_RESULT_WRONGDEVICE) {
            SLMessOut(SL_MESS_WRONGDEVICE);
        } else if(result == CARD_RESULT_BROKEN) {
            result = HuCardSectorSizeGet(curSlotNo);
            if(result > 0 && result != SAVE_SECTOR_SIZE) {
                SLMessOut(SL_MESS_CARD_INVALID);
                goto savefail;
            } else {
                UnMountCnt = 0;
                result = SLMessOut(SL_MESS_FORMAT_CHOICE);
                if(result == 0) {
                    result = SLFormat(curSlotNo);
                    if(result == CARD_RESULT_READY) {
                        goto repeat;
                    } else {
                        return result;
                    }
                } else {
                    result = CARD_RESULT_BROKEN;
                }
            }
        } else if(result < 0) {
            SLMessOut(SL_MESS_FATAL_ERROR);
        }
    }
    SLFileClose();
    if(result >= 0) {
        HuCardUnMount(curSlotNo);
        return TRUE;
    }
    savefail:
    result = SLMessOut(SL_MESS_NOSAVE_CHOICE);
    if(result != 0) {
        SLMessOut(SL_MESS_CARD_REINSERT);
        goto repeat;
    }
    SLSaveFlagSet(FALSE);
    unmount:
    HuCardUnMount(curSlotNo);
    return FALSE;
}

s32 SLLoad(void)
{
    s32 result = SLFileOpen(SLSaveFileName);
    if(result >= 0) {
        result = SLFileRead(SAVE_BUF_SIZE, &saveBuf[curSlotNo][0]);
        SLFileClose();
        if(result >= 0) {
#ifdef TARGET_PC
            u16 checkSumBuf = SLGet16(&saveBuf[curSlotNo][SAVE_BOX_SIZE]);
            u16 checkSum = SLCheckSumGet(0, SAVE_BOX_SIZE);
            checkSumBuf == checkSum;
#else
            u16 *checkSumBuf = ((u16 *)&saveBuf[curSlotNo][SAVE_BOX_SIZE]);
            u16 checkSum = SLCheckSumGet(0, SAVE_BOX_SIZE);
            *checkSumBuf == checkSum;
#endif
        }
    }
    HuCardUnMount(curSlotNo);
    return FALSE;
}

void SLCommonLoad(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
#ifdef TARGET_PC
    SLUnpackGWCOMMON(&GwCommon, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_COMMON_OFS]);
#else
    memcpy(&GwCommon, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_COMMON_OFS], sizeof(GWCOMMON));
#endif
}

void SLCommonLoadCopy(GWCOMMON *commonP, s16 slotNo, s16 boxNo)
{
    u32 boxOfs = boxDataOfs[boxNo];
#ifdef TARGET_PC
    SLUnpackGWCOMMON(commonP, &saveBuf[slotNo][boxOfs+SAVE_BOX_COMMON_OFS]);
#else
    memcpy(commonP, &saveBuf[slotNo][boxOfs+SAVE_BOX_COMMON_OFS], sizeof(GWCOMMON));
#endif
}

void SLBoardLoad(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    s16 i;
#ifdef TARGET_PC
    SLUnpackGWSYSTEM(&GwSystem, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_SYSTEM_OFS]);
#else
    memcpy(&GwSystem, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_SYSTEM_OFS], sizeof(GWSYSTEM));
#endif
    for(i=0; i<GW_PLAYER_MAX; i++) {
#ifdef TARGET_PC
        SLUnpackGWPLAYER(&GwPlayer[i], &saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_PLAYER_OFS+(i*SAVE_SIZEOF(GWPLAYER))]);
#else
        memcpy(&GwPlayer[i], &saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_PLAYER_OFS+(i*sizeof(GWPLAYER))], sizeof(GWPLAYER));
#endif
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo;
        GwPlayerConf[i].dif = GwPlayer[i].dif;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].grp = GwPlayer[i].grp;
    }
}

#ifdef TARGET_PC
/* mp5net turn-boundary resync (port/net/mp5net_game.c): the board part of the save (GwSystem + the four GwPlayer, GameCube card layout) as bytes.
 * Get = what SLBoardSave would write; Set = what SLBoardLoad would read.  The save buffer is only the carrier: nothing is written to a card. */
s32 SLBoardBlobGet(u8 *out, s32 cap)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    s32 len = SAVE_SIZEOF(GWSYSTEM) + GW_PLAYER_MAX*SAVE_SIZEOF(GWPLAYER);
    if(cap < len) {
        return -1;
    }
    SLBoardSave();
    memcpy(out, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_SYSTEM_OFS], len);
    return len;
}

/* The blob comes from another console: every field the game uses as a table index is checked before it is loaded. */
static BOOL SLIdxOk(s32 value, s32 min, s32 max)
{
    return value >= min && value <= max;
}

BOOL SLBoardBlobValid(const u8 *in)
{
    GWSYSTEM sys;
    GWPLAYER player;
    s32 i, j, mgNum;
    SLUnpackGWSYSTEM(&sys, in);
    for(mgNum=0; mgDataTbl[mgNum].ovl != (u16)DLL_NONE; mgNum++) {
    }
    if(sys.boardNo > 6 || sys.mgPack >= GW_MGPACK_MAX || sys.messSpeed >= GW_MESS_SPEED_MAX || (sys.mgNo >= mgNum && sys.mgNo != GW_MGNO_NONE)
        || !SLIdxOk(sys.turnNo, 1, GW_STAT_LEN-1) || !SLIdxOk(sys.turnMax, 1, GW_STAT_LEN-1) || !SLIdxOk(sys.turnPlayerNo, -1, GW_PLAYER_MAX-1)
        || !SLIdxOk(sys.saiMasuId, MASU_NULL, MASU_MAX-1)) {
        return FALSE;
    }
    if(sys.boardNo == MBNO_WORLD_2 && sys.mbSaveWork[0] > 3) { /* the wind of the windmill board (w02): 0 = not drawn yet, 1..3 index its tables */
        return FALSE;
    }
    for(i=0; i<MASU_MAX; i++) {
        const s16 v = sys.masuCapsule[i]; /* a Bob-omb lying there keeps its countdown (0-3) in the high byte */
        if(v != CAPSULE_NULL && (v < 0 || (v & 0xFF) >= CAPSULE_MAX || (v >> 8) > 3)) {
            return FALSE;
        }
    }
    for(i=0; i<GW_PLAYER_MAX; i++) {
        SLUnpackGWPLAYER(&player, in+SAVE_SIZEOF(GWSYSTEM)+(i*SAVE_SIZEOF(GWPLAYER)));
        if(player.charNo >= 10 || !SLIdxOk(player.padNo, 0, GW_PLAYER_MAX-1) || !SLIdxOk(player.masuId, MASU_NULL, MASU_MAX-1)
            || !SLIdxOk(player.masuIdPrev, MASU_NULL, MASU_MAX-1) || !SLIdxOk(player.masuIdNext, MASU_NULL, MASU_MAX-1)
            || !SLIdxOk(player.capsuleUse, CAPSULE_NULL, CAPSULE_MAX-1)) {
            return FALSE;
        }
        /* numbers that pick the pictures of the status window, the dice counter and the results (digits, dice marks) */
        if(player.saiMode > MB_SAIMODE_KILLER || !SLIdxOk(player.walkNum, -9, 99) || !SLIdxOk(player.star, 0, 999) || !SLIdxOk(player.starMax, 0, 999)
            || !SLIdxOk(player.coin, 0, 999) || !SLIdxOk(player.coinMax, 0, 999) || !SLIdxOk(player.handicap, 0, 99)) {
            return FALSE;
        }
        for(j=0; j<GW_STAT_LEN; j++) {
            if(player.starStat[j] > 999 || player.coinStat[j] > 999) {
                return FALSE;
            }
        }
        for(j=0; j<3; j++) {
            if(!SLIdxOk(player.capsule[j], CAPSULE_NULL, CAPSULE_MAX-1)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* the board a blob belongs to (a resync in the middle of a party must stay on its board) */
s32 SLBoardBlobBoardNo(const u8 *in)
{
    GWSYSTEM sys;
    SLUnpackGWSYSTEM(&sys, in);
    return sys.boardNo;
}

s32 SLBoardBlobSet(const u8 *in, s32 len)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    s32 need = SAVE_SIZEOF(GWSYSTEM) + GW_PLAYER_MAX*SAVE_SIZEOF(GWPLAYER);
    if(len != need || !SLBoardBlobValid(in)) {
        return -1;
    }
    memcpy(&saveBuf[curSlotNo][boxOfs+SAVE_BOX_BOARD_SYSTEM_OFS], in, len);
    SLBoardLoad();
    return len;
}
#endif

void SLBoardLoadStory(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    GWCOMMON *commonP = HuMemDirectMalloc(HEAP_HEAP, sizeof(GWCOMMON));
    s16 i;
#ifdef TARGET_PC
    SLUnpackGWCOMMON(commonP, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_COMMON_OFS]);
#else
    memcpy(commonP, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_COMMON_OFS], sizeof(GWCOMMON));
#endif
    for(i=0; i<5; i++) {
        GwCommon.storyBoardNo[i] = commonP->storyBoardNo[i];
        GwCommon.storyRank[i] = commonP->storyRank[i];
    }
    GwCommon.storyNo = commonP->storyNo;
    GwCommon.storyMgPack = commonP->storyMgPack;
    HuMemDirectFree(commonP);
#ifdef TARGET_PC
    SLUnpackGWSYSTEM(&GwSystem, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_SYSTEM_OFS]);
#else
    memcpy(&GwSystem, &saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_SYSTEM_OFS], sizeof(GWSYSTEM));
#endif
    for(i=0; i<GW_PLAYER_MAX; i++) {
#ifdef TARGET_PC
        SLUnpackGWPLAYER(&GwPlayer[i], &saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_PLAYER_OFS+(i*SAVE_SIZEOF(GWPLAYER))]);
#else
        memcpy(&GwPlayer[i], &saveBuf[curSlotNo][boxOfs+SAVE_BOX_STORY_PLAYER_OFS+(i*sizeof(GWPLAYER))], sizeof(GWPLAYER));
#endif
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo;
        GwPlayerConf[i].dif = GwPlayer[i].dif;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].grp = 0;
    }
}

void SLSdLoad(s16 slotNo, s16 boxNo, GWSDCOMMON *sdCommonP)
{
    u32 boxOfs = boxDataOfs[boxNo];
#ifdef TARGET_PC
    SLUnpackGWSDCOMMON(sdCommonP, &saveBuf[slotNo][boxOfs+SAVE_BOX_SDCOMMON_OFS]);
#else
    memcpy(sdCommonP, &saveBuf[slotNo][boxOfs+SAVE_BOX_SDCOMMON_OFS], sizeof(GWSDCOMMON));
#endif
}

void SLSdSave(s16 slotNo, s16 boxNo, GWSDCOMMON *sdCommonP)
{
    u32 boxOfs = boxDataOfs[boxNo];
#ifdef TARGET_PC
    SLPackGWSDCOMMON(&saveBuf[slotNo][boxOfs+SAVE_BOX_SDCOMMON_OFS], sdCommonP);
#else
    memcpy(&saveBuf[slotNo][boxOfs+SAVE_BOX_SDCOMMON_OFS], sdCommonP, sizeof(GWSDCOMMON));
#endif
}

s32 SLSerialNoGet(void)
{
    return CARDGetSerialNo(curSlotNo, &SLSerialNo[curSlotNo]);
}

BOOL SLSerialNoCheck(void)
{
    u64 serialNo;
    if(SLSerialNo[curSlotNo] == 0) {
        return TRUE;
    } else {
        s32 result = CARDGetSerialNo(curSlotNo, &serialNo);
        if(result < 0) {
            return TRUE;
        }
        if(SLSerialNo[curSlotNo] != serialNo) {
            return FALSE;
        } else {
            return TRUE;
        }
    }
}

BOOL SLCheckSumBoxSlotCheck(s16 slotNo, s16 boxNo)
{
    u32 boxOfs = boxDataOfs[boxNo];
#ifdef TARGET_PC
    u16 checkSumBuf = SLGet16(&saveBuf[slotNo][boxOfs+SAVE_BOX_SIZE-2]);
    u16 checkSum = SLCheckSumSlotGet(slotNo, boxOfs, SAVE_BOX_SIZE-2);
    if(checkSumBuf == checkSum) {
#else
    u16 *checkSumBuf = (u16 *)&saveBuf[slotNo][boxOfs+SAVE_BOX_SIZE-2];
    u16 checkSum = SLCheckSumSlotGet(slotNo, boxOfs, SAVE_BOX_SIZE-2);
    if(*checkSumBuf == checkSum) {
#endif
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL SLCheckSumCheck(void)
{
    return SLCheckSumBoxSlotCheck(curSlotNo, curBoxNo);
}

u16 SLCheckSumSlotGet(s16 slotNo, u32 ofs, u32 size)
{
    u32 value;
    u32 i;
    for(i=value=0; i<size; i++) {
        value = value+saveBuf[slotNo][ofs+i];
    }
    value = ~value;
    (void)value;
    (void)value;
    (void)value;
    (void)i;
    (void)i;
    return ((u16)value) & 0xFFFF;
}

u16 SLCheckSumGet(u32 ofs, u32 size)
{
    return SLCheckSumSlotGet(curSlotNo, ofs, size);
}

void SLCheckSumBoxSet(void)
{
    u32 boxOfs = boxDataOfs[curBoxNo];
    u16 checkSum = SLCheckSumGet(boxOfs, SAVE_BOX_SIZE-2);
    saveBuf[curSlotNo][boxOfs+SAVE_BOX_SIZE-2] = (checkSum >> 8) & 0xFF;
    saveBuf[curSlotNo][boxOfs+SAVE_BOX_SIZE-1] = checkSum & 0xFF;
}

void SLCheckSumBoxAllSet(void)
{
    s16 oldBoxNo = curBoxNo;
    for(curBoxNo=0; curBoxNo<SAVE_BOX_MAX; curBoxNo++) {
        SLCheckSumBoxSet();
    }
    curBoxNo = oldBoxNo;
}

void SLSaveBackup(void)
{
    memcpy(&saveBuf[curSlotNo][SAVE_BOXBACKUP_OFS(0)], &saveBuf[curSlotNo][SAVE_BOX_OFS(0)], SAVE_BOX_SIZE*SAVE_BOX_MAX);
}

void SLBoxBackupSlotLoad(s16 slotNo, s16 boxNo)
{
    memcpy(&saveBuf[slotNo][boxDataOfs[boxNo]], &saveBuf[slotNo][boxDataOfs[boxNo+SAVE_BOXNO_BACKUP]], SAVE_BOX_SIZE);
}

void SLBoxBackupLoad(s16 boxNo)
{
    SLBoxBackupSlotLoad(curSlotNo, boxNo);
}

u32 SLBoxDataOffsetGet(s16 boxNo)
{
    return boxDataOfs[boxNo];
}

s32 SLStatSet(BOOL errorOutF)
{
    CARDStat stat;
    s32 fileNo = curFileInfo.fileNo;
    s32 result = CARDGetStatus(curSlotNo, fileNo, &stat);
    if(result == CARD_RESULT_NOCARD) {
        if(errorOutF) {
            SLMessOut(SL_MESS_NOCARD);
        }
        return CARD_RESULT_NOCARD;
    } else if(result < 0) {
        if(errorOutF) {
            SLMessOut(SL_MESS_FATAL_ERROR);
        }
        return CARD_RESULT_FATAL_ERROR;
    }
    CARDSetCommentAddress(&stat, 0);
    CARDSetIconAddress(&stat, 64);
    CARDSetBannerFormat(&stat, CARD_STAT_BANNER_C8);
    CARDSetIconFormat(&stat, 0, CARD_STAT_ICON_C8);
    CARDSetIconFormat(&stat, 1, CARD_STAT_ICON_C8);
    CARDSetIconFormat(&stat, 2, CARD_STAT_ICON_C8);
    CARDSetIconFormat(&stat, 3, CARD_STAT_ICON_C8);
    CARDSetIconSpeed(&stat, 0, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&stat, 1, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&stat, 2, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&stat, 3, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&stat, 4, CARD_STAT_SPEED_END);
    CARDSetIconAnim(&stat, CARD_STAT_ANIM_LOOP);
    result = CARDSetStatus(curSlotNo, fileNo, &stat);
    if(result == CARD_RESULT_NOCARD) {
        if(errorOutF) {
            SLMessOut(SL_MESS_NOCARD);
        }
        return CARD_RESULT_NOCARD;
    } else if(result < 0) {
        if(errorOutF) {
            SLMessOut(SL_MESS_FATAL_ERROR);
        }
        return CARD_RESULT_FATAL_ERROR;
    }
    return result;
}

s32 SLCardMount(s16 slotNo)
{
    s32 result;
    mount:
    result = HuCardMount(curSlotNo);
    if(result == CARD_RESULT_WRONGDEVICE) {
        SLMessOut(SL_MESS_WRONGDEVICE);
        return result;
    } else if(result == CARD_RESULT_FATAL_ERROR) {
        SLMessOut(SL_MESS_FATAL_ERROR);
        return CARD_RESULT_FATAL_ERROR;
    } else if(result == CARD_RESULT_NOCARD) {
        SLMessOut(SL_MESS_NOCARD);
        return CARD_RESULT_NOCARD;
    } else if(result == CARD_RESULT_BROKEN) {
        result = HuCardSectorSizeGet(curSlotNo);
        if(result > 0 && result != SAVE_SECTOR_SIZE) {
            SLMessOut(SL_MESS_CARD_INVALID);
            return CARD_RESULT_WRONGDEVICE;
        } else {
            UnMountCnt = 0;
            result = SLMessOut(SL_MESS_FORMAT_CHOICE);
            if(result == 0) {
                result = SLFormat(curSlotNo);
                if(result == CARD_RESULT_READY) {
                    goto mount;
                } else {
                    return result;
                }
            } else {
                return CARD_RESULT_FATAL_ERROR;
            }
        }
    } else {
        result = HuCardSectorSizeGet(curSlotNo);
        if(result < 0) {
            SLMessOut(SL_MESS_FATAL_ERROR);
            return result;
        } else if(result != SAVE_SECTOR_SIZE) {
            SLMessOut(SL_MESS_CARD_INVALID);
            return CARD_RESULT_WRONGDEVICE;
        } else {
            return CARD_RESULT_READY;
        }
    }
}

s32 SLFormat(s16 slotNo)
{
    s16 result;
    if(UnMountCnt & (1 << curSlotNo)) {
        SLMessOut(SL_MESS_CARD_FORMAT_UNMOUNT);
        UnMountCnt = 0;
        return CARD_RESULT_READY;
    } else {
        HUWINID winId = SLMessWinCreate(MESS_MPSYSTEM_CARD_FORMAT_WARN, SL_CUR_SLOT_MESS, SL_MESSID_NONE, 200);
        HuPrcSleep(30);
        (void)winId;
        (void)winId;
        if(UnMountCnt & (1 << curSlotNo)) {
            SLMessWinKill(winId);
            SLMessOut(SL_MESS_CARD_FORMAT_UNMOUNT);
            UnMountCnt = 0;
            return CARD_RESULT_READY;
        } else {
            result = HuCardFormat(curSlotNo);
            SLSerialNo[curSlotNo] = 0;
            if(result < 0) {
                SLMessWinKill(winId);
            }
            if(result == CARD_RESULT_FATAL_ERROR) {
                SLMessOut(SL_MESS_FORMAT_ERROR);
                SLMessOut(SL_MESS_FATAL_ERROR);
                return CARD_RESULT_FATAL_ERROR;
            } else if(result == CARD_RESULT_NOCARD) {
                SLMessOut(SL_MESS_NOCARD);
                return CARD_RESULT_NOCARD;
            } else if(result == CARD_RESULT_WRONGDEVICE) {
                SLMessOut(SL_MESS_WRONGDEVICE);
                return result;
            } else {
                OSTime time;
                SLSerialNoGet();
                SLMessWinKill(winId);
                time = OSGetTime();
                SLSaveDataMake(FALSE, &time);
                SLCheckSumBoxAllSet();
                return result;
            }
        }
    }
    
    (void)result;
    (void)result;
}

void SLWinIdSet(HUWINID winId)
{
    SLWinId = winId;
}

static HUWINID SLMessWinCreate(s32 mesNum, s32 insertMesNum1, s32 insertMesNum2, s16 posY)
{
    HUWINID winId;
    HuVec2f size;
    if(SLWinId == HUWIN_NONE) {
        HuWinInit(1);
    }
    if(insertMesNum1 != SL_MESSID_NONE) {
        HuWinInsertMesSizeGet(insertMesNum1, 0);
    }
    if(insertMesNum2 != SL_MESSID_NONE) {
        HuWinInsertMesSizeGet(insertMesNum2, 1);
    }
    HuWinMesMaxSizeGet(1, &size, mesNum);
    if(SLWinId == HUWIN_NONE) {
        winId = HuWinExCreateFrame(-10000, posY, size.x, size.y, HUWIN_SPEAKER_NONE, 2);
        HuWinExOpen(winId);
    } else {
        winId = SLWinId;
    }
    if(insertMesNum1 != SL_MESSID_NONE) {
        HuWinInsertMesSet(winId, insertMesNum1, 0);
    }
    if(insertMesNum2 != SL_MESSID_NONE) {
        HuWinInsertMesSet(winId, insertMesNum2, 1);
    }
    HuWinMesSet(winId, mesNum);
    HuWinMesWait(winId);
    (void)winId;
    (void)insertMesNum1;
    (void)insertMesNum2;
    return winId;
}

static void SLMessWinKill(HUWINID winId)
{
    if(SLWinId == winId) {
        return;
    }
    if(winId < 0) {
        return;
    }
    HuWinExClose(winId);
    HuWinExKill(winId);
}

s16 SLMessOut(s16 messId)
{
    u32 mess;
    HUWINID winId;
    s16 choiceNo = -1;
    u32 insertMes = 0;
    BOOL choiceF = FALSE;

    HUWIN *winP;
    if(SLWinId == HUWIN_NONE) {
        HuWinInit(1);
    }
    SLMessWinKill(SLCurWinId);
    SLCurWinId = HUWIN_NONE;
    switch(messId) {
        case SL_MESS_NOCARD:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_NOCARD;
            break;
        
        case SL_MESS_FATAL_ERROR:
            mess = MESS_MPSYSTEM_CARD_FATAL_ERROR;
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            break;
        
        case SL_MESS_CARD_NOENT:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_NOENT;
            break;
        
        case SL_MESS_CARD_INSSPACE:
            mess = MESS_MPSYSTEM_CARD_INSSPACE;
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            break;
        
        case SL_MESS_CARD_FULL:
            mess = MESS_MPSYSTEM_CARD_FULL;
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            break;
        
        case SL_MESS_FORMAT_CHOICE:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_FORMAT_CHOICE;
            choiceF = TRUE;
            break;
        
        case SL_MESS_FORMAT_ERROR:
            mess = MESS_MPSYSTEM_CARD_FORMAT_ERROR;
            break;
        
        case SL_MESS_WRONGDEVICE:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_WRONGDEVICE;
            break;
        
        case SL_MESS_CARD_INVALID:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_INVALID;
            break;
        
        case SL_MESS_SERIAL_INVALID:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_SERIAL_INVALID;
            break;
        
        case SL_MESS_NOSAVE_CHOICE:
            mess = MESS_MPSYSTEM_NOSAVE_CHOICE;
            choiceF = TRUE;
            break;
        
        case SL_MESS_CARD_REINSERT:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_REINSERT;
            break;
        
        case SL_MESS_CARD_FORMAT_UNMOUNT:
            HuWinInsertMesSizeGet(SL_CUR_SLOT_MESS, 0);
            insertMes = SL_CUR_SLOT_MESS;
            mess = MESS_MPSYSTEM_CARD_FORMAT_UNMOUNT;
            break;
    }
    if(SLWinId == HUWIN_NONE) {
        HuVec2f size;
        size.x = 478;
        size.y = 94;
        winId = HuWinExCreateFrame(-10000, 200, size.x, size.y, HUWIN_SPEAKER_NONE, 2);
    } else {
        winId = SLWinId;
    }
    winP = &winData[winId];
    winP->padMask = HUWIN_PLAYER_1;
    if(insertMes) {
        HuWinInsertMesSet(winId, insertMes, 0);
    }
    HuWinAttrSet(winId, HUWIN_ATTR_NOCANCEL);
    HuWinExOpen(winId);
    HuWinMesSet(winId, mess);
    HuWinMesWait(winId);
    if(choiceF) {
        if(messId == SL_MESS_FORMAT_CHOICE) {
            HuWinInsertMesSet(winId, SL_CUR_SLOT_MESS, 0);
            HuWinMesSet(winId, MESS_MPSYSTEM_CARD_FORMAT);
            HuWinMesWait(winId);
        }
        choiceNo = HuWinChoiceGet(winId, -1);
    }
    if(messId == SL_MESS_CARD_REINSERT) {
        while(!(HuPadBtnDown[0] & PAD_BUTTON_A)) {
            HuPrcVSleep();
        }
        HuAudFXPlay(MSM_SE_CMN_02);
    }
    if(SLWinId == HUWIN_NONE) {
        HuWinExClose(winId);
        HuWinExKill(winId);
    }
    return choiceNo;
}

void SLSaveBoardTurnExec(void)
{
    s16 sprId;
    Hu3DAllKill();
    HuSprClose();
    HuSprInit();
    espInit();
    HuWinComKeyReset();
    if(!SaveEnableF || GWSaveModeGet() == GW_SAVEMODE_NONE) {
        return;
    }
    HuPrcVSleep();
    sprId = espEntry(WIN_ANM_saveBgBoard, 5000, 0);
    espPosSet(sprId, 288.0, 240.0);
    espAttrReset(sprId, HUSPR_ATTR_DISPOFF);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 20);
    WipeWait();
    if(GWSaveModeGet() == GW_SAVEMODE_TURN) {
        GWSaveModeSet(GW_SAVEMODE_NONE);
    }
    if(GWPartyFGet() == TRUE) {
        GwCommon.partyContinue = TRUE;
        SLBoardSave();
    } else {
        GwCommon.storyContinue = TRUE;
        SLBoardSaveStory();
    }
    SLCommonSet();
    if(SLSave()) {
        saveExecF = TRUE;
    } else {
        GWSaveModeSet(1);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 20);
    WipeWait();
}

void SLSaveBoardEndExec(void)
{
    s16 sprId;
    Hu3DAllKill();
    HuSprClose();
    HuSprInit();
    espInit();
    HuWinComKeyReset();
    if(!SaveEnableF) {
        return;
    }
    HuPrcVSleep();
    sprId = espEntry(WIN_ANM_saveBgBoard, 5000, 0);
    espPosSet(sprId, 288.0, 240.0);
    espAttrReset(sprId, HUSPR_ATTR_DISPOFF);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 20);
    WipeWait();

    if(GWPartyFGet() == TRUE) {
        GwCommon.partyContinue = FALSE;
        SLBoardSave();
    } else {
        GwCommon.storyContinue = FALSE;
        SLBoardSaveStory();
    }
    SLCommonSet();
    if(SLSave()) {
        saveExecF = TRUE;
    } else {
        GWSaveModeSet(1);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 20);
    WipeWait();
}

void SLSaveStoryExec(void)
{
    s16 sprId;
    Hu3DAllKill();
    HuSprClose();
    HuSprInit();
    espInit();
    HuWinComKeyReset();
    if(!SaveEnableF) {
        return;
    }
    HuPrcVSleep();
    sprId = espEntry(WIN_ANM_saveBgStory, 5000, 0);
    espPosSet(sprId, 288.0, 240.0);
    espAttrReset(sprId, HUSPR_ATTR_DISPOFF);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 20);
    WipeWait();
    GwCommon.storyContinue = TRUE;
    SLBoardSaveStory();
    SLCommonSet();
    if(SLSave()) {
        saveExecF = TRUE;
    } else {
        GWSaveModeSet(1);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 20);
    WipeWait();
}

void SLSaveStaffExec(void)
{
    s16 sprId;
    Hu3DAllKill();
    HuSprClose();
    HuSprInit();
    espInit();
    HuWinComKeyReset();
    if(!SaveEnableF) {
        return;
    }
    HuPrcVSleep();
    sprId = espEntry(WIN_ANM_saveBgStory, 5000, 0);
    espPosSet(sprId, 288.0, 240.0);
    espAttrReset(sprId, HUSPR_ATTR_DISPOFF);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 20);
    WipeWait();
    GwCommon.storyContinue = FALSE;
    if(GwPlayerConf[0].dif == GW_DIF_HARD) {
        GwCommon.veryHardUnlock = TRUE;
    }
    if(GwPlayerConf[0].dif == GW_DIF_VERYHARD) {
        GwCommon.m562VeryHardUnlock = TRUE;
    }
    GwCommon.w07Unlock = TRUE;
    SLCommonSet();
    if(SLSave()) {
        saveExecF = TRUE;
    } else {
        GWSaveModeSet(1);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 20);
    WipeWait();
}

void SLSaveModeExec(s16 sdModeF)
{
    s16 sprId;

    HuWinComKeyReset();
    if(!SaveEnableF) {
        return;
    }
    HuPrcVSleep();
    if(!sdModeF) {
        sprId = espEntry(WIN_ANM_saveBgMode, 5000, 0);
    } else {
        sprId = espEntry(WIN_ANM_saveBgSd, 5000, 0);
    }
    espPosSet(sprId, 288.0, 240.0);
    espAttrReset(sprId, HUSPR_ATTR_DISPOFF);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 20);
    WipeWait();
    SLCommonSet();
    if(SLSave()) {
        saveExecF = TRUE;
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 20);
    WipeWait();
    espKill(sprId);
    (void)sprId;
    (void)sprId;
    (void)sprId;
}

void SLSaveSdExec(void)
{
    if(!SaveEnableF) {
        return;
    } else {
        s16 slotNo = curSlotNo;
        int boxNo = curBoxNo;
        s16 sprId;
        HuWinComKeyReset();
        HuPrcVSleep();
        sprId = espEntry(WIN_ANM_saveBgSd, 5000, 0);
        espPosSet(sprId, 288.0, 240.0);
        espAttrReset(sprId, HUSPR_ATTR_DISPOFF);
        Hu3DBGColorSet(0, 0, 0);
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 20);
        WipeWait();
        SLCommonSet();
        SLSdSave(0, SLCurBoxNoGet(), &GwSdCommon);
        if(SLSave()) {
            saveExecF = TRUE;
        }
        if(SaveEnableF) {
            curSlotNo = 1;
            curBoxNo = 0;
            SLSaveSdBExec();
        }
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 20);
        WipeWait();
        espKill(sprId);
        curSlotNo = slotNo;
        curBoxNo = boxNo;
    }
}

s32 SLSaveSdBExec(void)
{
    s32 result;
    SLCheckSumBoxAllSet();
    SLSaveBackup();
    repeat:
    result = SLFileOpen(SLSaveFileName);
    if(result == CARD_RESULT_NOFILE) {
        if(!SLSerialNoCheck()) {
            SLMessOut(SL_MESS_SERIAL_INVALID);
            goto savefail;
        } else {
            SLCurWinId = SLMessWinCreate(MESS_MPSYSTEM_MES_SAVE_SAVE, SL_CUR_SLOT_MESS, -1, 150);
            result = SLFileCreate(SLSaveFileName, SAVE_BUF_SIZE, &saveBuf[curSlotNo][0]);
            SLMessWinKill(SLCurWinId);
            SLCurWinId = HUWIN_NONE;
            if(result < 0) {
                goto savefail;
            }
            SLSerialNoGet();
        }
    } else if(result == CARD_RESULT_NOCARD) {
        goto savefail;
    } else if(result < 0) {
        goto savefail;
    } else {
        if(!SLSerialNoCheck()) {
            SLMessOut(SL_MESS_SERIAL_INVALID);
            goto savefail;
        }
        SLCurWinId = SLMessWinCreate(MESS_MPSYSTEM_MES_SAVE_SAVE, SL_CUR_SLOT_MESS, -1, 150);
        result = SLFileWrite(SAVE_BUF_SIZE, &saveBuf[curSlotNo][0]);
        SLMessWinKill(SLCurWinId);
        SLCurWinId = HUWIN_NONE;
        if(result == CARD_RESULT_NOCARD) {
            SLMessOut(SL_MESS_NOCARD);
        } else if(result == CARD_RESULT_WRONGDEVICE) {
            SLMessOut(SL_MESS_WRONGDEVICE);
        } else if(result == CARD_RESULT_BROKEN) {
            result = HuCardSectorSizeGet(curSlotNo);
            if(result > 0 && result != SAVE_SECTOR_SIZE) {
                SLMessOut(SL_MESS_CARD_INVALID);
                goto savefail;
            } else {
                UnMountCnt = 0;
                result = SLMessOut(SL_MESS_FORMAT_CHOICE);
                if(result == 0) {
                    result = SLFormat(curSlotNo);
                    if(result == CARD_RESULT_READY) {
                        goto repeat;
                    } else {
                        return result;
                    }
                } else {
                    result = CARD_RESULT_BROKEN;
                }
            }
        } else if(result < 0) {
            SLMessOut(SL_MESS_FATAL_ERROR);
        }
    }
    SLFileClose();
    if(result >= 0) {
        HuCardUnMount(curSlotNo);
        return TRUE;
    }
    savefail:
    {
        int winId = HuWinExCreateFrame(-10000, 200, 478, 94, HUWIN_SPEAKER_NONE, 2);
        HUWIN *winP;
        HuWinAttrSet(winId, HUWIN_ATTR_NOCANCEL);
        winP = &winData[winId];
        winP->padMask = HUWIN_PLAYER_1;
        HuWinExOpen(winId);
        HuWinInsertMesSet(winId, SL_CUR_SLOT_MESS, 0);
        HuWinMesSet(winId, MESS_SDG_FILE_SAVEFAIL);
        HuWinMesWait(winId);
        result = HuWinChoiceGet(winId, -1);
        if(result != 0) {
            HuWinInsertMesSet(winId, SL_CUR_SLOT_MESS, 0);
            HuWinMesSet(winId, MESS_MPSYSTEM_CARD_REINSERT);
            HuWinMesWait(winId);
            while(!(HuPadBtnDown[0] & PAD_BUTTON_A)) {
                HuPrcVSleep();
            }
            HuAudFXPlay(MSM_SE_CMN_02);
            HuWinExClose(winId);
            goto repeat;
        } else {
            HuWinExClose(winId);
            HuCardUnMount(curSlotNo);
            return FALSE;
        }
    }
    
}

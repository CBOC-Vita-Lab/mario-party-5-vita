#include "REL/mdoptionDll.h"
#include "game/gamework.h"
#include "game/sprite.h"
#include "game/audio.h"

// Sound test list (Options -> sound test)

typedef struct MdRecordSound_s {
    s16 kind; //0x00 (0: BGM stream, 1: sound effect, 2: jingle, -1: end of list)
    s16 id; //0x02
    s32 mess; //0x04
} MDRECORD_SOUND;

typedef struct MdRecordList_s {
    s32 startPos; //0x00 (-1: end of table)
    s32 num; //0x04
    MDRECORD_SOUND *sound; //0x08
    u32 mess; //0x0C
    u32 insertMess; //0x10
    s32 enableF; //0x14
} MDRECORD_LIST; // size 0x18

typedef struct MdRecordWork_s {
    s32 listNo; //0x00
    s32 listTop; //0x04
    s32 cursor; //0x08
    s32 listNum; //0x0C
    s32 playKind; //0x10
    s32 fxId; //0x14
    s32 streamId; //0x18
} MDRECORD_WORK; // size 0x1C

void fn_1_1A278(void);
void fn_1_1A468(int mode);
void fn_1_1A7C0(void);
void fn_1_1AD88(void);
void fn_1_1B26C(void);
void fn_1_1B294(void);
void fn_1_1B418(void);

MDRECORD_SOUND lbl_1_data_2AD0[5] = {
    { 0, 0x2, 0x21001D },
    { 0, 0x45, 0x210020 },
    { 0, 0x3, 0x21001E },
    { 0, 0x4, 0x21001F },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2AF8[15] = {
    { 0, 0xD, 0x210029 },
    { 0, 0xC, 0x210028 },
    { 0, 0x5, 0x210021 },
    { 0, 0x6, 0x210022 },
    { 0, 0x7, 0x210023 },
    { 0, 0x8, 0x210024 },
    { 0, 0x9, 0x210025 },
    { 0, 0xA, 0x210026 },
    { 0, 0xB, 0x210027 },
    { 0, 0x15, 0x210031 },
    { 0, 0x46, 0x210032 },
    { 0, 0x47, 0x210033 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2B70[15] = {
    { 0, 0xE, 0x21002A },
    { 0, 0xF, 0x21002B },
    { 0, 0x10, 0x21002C },
    { 0, 0x11, 0x21002D },
    { 0, 0x12, 0x21002E },
    { 0, 0x13, 0x21002F },
    { 0, 0x4C, 0x210034 },
    { 0, 0x14, 0x210030 },
    { 2, 0x7F, 0x210036 },
    { 2, 0x80, 0x210037 },
    { 2, 0x84, 0x210038 },
    { 2, 0x8A, 0x210039 },
    { 2, 0x8B, 0x21003A },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2BE8[15] = {
    { 0, 0x1C, 0x210046 },
    { 0, 0x1D, 0x210042 },
    { 0, 0x18, 0x21003D },
    { 0, 0x19, 0x21003E },
    { 0, 0x1A, 0x21003F },
    { 2, 0x8C, 0x210045 },
    { 0, 0x1E, 0x210041 },
    { 0, 0x40, 0x21005B },
    { 0, 0x57, 0x210061 },
    { 0, 0x41, 0x21005C },
    { 2, 0x7C, 0x210065 },
    { 0, 0x1F, 0x210043 },
    { 0, 0x20, 0x210044 },
    { 0, 0x1B, 0x210040 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2C60[15] = {
    { 0, 0x30, 0x21004B },
    { 0, 0x31, 0x21004C },
    { 0, 0x32, 0x21004D },
    { 0, 0x33, 0x21004E },
    { 0, 0x34, 0x21004F },
    { 0, 0x35, 0x210050 },
    { 0, 0x36, 0x210051 },
    { 0, 0x37, 0x210052 },
    { 0, 0x3C, 0x210057 },
    { 0, 0x39, 0x210054 },
    { 0, 0x3A, 0x210055 },
    { 0, 0x3E, 0x210059 },
    { 2, 0x83, 0x210066 },
    { 0, 0x3B, 0x210056 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2CD8[15] = {
    { 0, 0x3F, 0x21005A },
    { 0, 0x3D, 0x210058 },
    { 0, 0x42, 0x21005D },
    { 0, 0x43, 0x21005E },
    { 0, 0x44, 0x21005F },
    { 0, 0x4B, 0x210060 },
    { 2, 0x79, 0x210062 },
    { 2, 0x7A, 0x210063 },
    { 2, 0x7B, 0x210064 },
    { 2, 0x86, 0x210068 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2D50[15] = {
    { 0, 0x23, 0x210069 },
    { 0, 0x24, 0x21006A },
    { 0, 0x25, 0x21006B },
    { 0, 0x26, 0x21006C },
    { 0, 0x48, 0x21006D },
    { 2, 0x81, 0x21006E },
    { 2, 0x87, 0x21006F },
    { 2, 0x88, 0x210070 },
    { 0, 0x27, 0x210071 },
    { 0, 0x28, 0x210072 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2DC8[15] = {
    { 0, 0x29, 0x210075 },
    { 2, 0x7E, 0x21007C },
    { 2, 0x85, 0x210067 },
    { 0, 0x2C, 0x210077 },
    { 0, 0x2D, 0x210078 },
    { 0, 0x2E, 0x210079 },
    { 2, 0x89, 0x21007B },
    { 0, 0x2B, 0x210076 },
    { 0, 0x4A, 0x21007A },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2E40[15] = {
    { 1, 0x1F6, 0x210083 },
    { 1, 0x1F7, 0x210084 },
    { 1, 0x1F8, 0x210085 },
    { 1, 0x1F9, 0x210086 },
    { 1, 0x1FA, 0x210087 },
    { 1, 0x1FB, 0x210088 },
    { 1, 0x1FC, 0x210089 },
    { 1, 0x1FD, 0x21008A },
    { 1, 0x1FF, 0x21008B },
    { 1, 0x200, 0x21008C },
    { 1, 0x201, 0x21008D },
    { 1, 0x202, 0x21008E },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2EB8[15] = {
    { 1, 0x2C9, 0x2100BB },
    { 1, 0x2CA, 0x2100BC },
    { 1, 0x2CB, 0x2100BD },
    { 1, 0x2CC, 0x2100BE },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2F30[15] = {
    { 1, 0x2DB, 0x210091 },
    { 1, 0x2DC, 0x210092 },
    { 1, 0x2DD, 0x210093 },
    { 1, 0x2CF, 0x210094 },
    { 1, 0x2D0, 0x210095 },
    { 1, 0x2D1, 0x210096 },
    { 1, 0x2D4, 0x210097 },
    { 1, 0x2D5, 0x210098 },
    { 1, 0x2D6, 0x210099 },
    { 1, 0x2C4, 0x21009A },
    { 1, 0x2C5, 0x21009B },
    { 1, 0x2C6, 0x21009C },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_2FA8[15] = {
    { 1, 0x2E4, 0x21009F },
    { 1, 0x2E5, 0x2100A0 },
    { 1, 0x2E6, 0x2100A1 },
    { 1, 0x2E7, 0x2100A2 },
    { 1, 0x2E8, 0x2100A3 },
    { 1, 0x2E9, 0x2100A4 },
    { 1, 0x2EA, 0x2100A5 },
    { 1, 0x2EB, 0x2100A6 },
    { 1, 0x2EC, 0x2100A7 },
    { 1, 0x2ED, 0x2100A8 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_3020[15] = {
    { 1, 0x2BF, 0x2100AD },
    { 1, 0x2C1, 0x2100AE },
    { 1, 0x2D7, 0x2100AF },
    { 1, 0x2D8, 0x2100B0 },
    { 1, 0x31F, 0x2100B1 },
    { 1, 0x307, 0x2100B2 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_SOUND lbl_1_data_3098[15] = {
    { 1, 0x19, 0x2100C9 },
    { 1, 0x1A, 0x2100CA },
    { 1, 0x1B, 0x2100CB },
    { 1, 0x1C, 0x2100CC },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 },
    { -1, -1, -1 }
};

MDRECORD_LIST lbl_1_data_3110[24] = {
    { 0, 0, lbl_1_data_2AD0, 0x210001, -1, 1 },
    { 0, 0, lbl_1_data_2AF8, 0x210002, 0x210007, 1 },
    { 0, 0, lbl_1_data_2B70, 0x210002, 0x210008, 1 },
    { 0, 0, lbl_1_data_2BE8, 0x210003, -1, 1 },
    { 0, 0, lbl_1_data_2C60, 0x210004, 0x210007, 1 },
    { 0, 0, lbl_1_data_2CD8, 0x210004, 0x210008, 1 },
    { 0, 0, lbl_1_data_2D50, 0x210004, 0x210009, 1 },
    { 0, 0, lbl_1_data_2DC8, 0x210005, -1, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x21000C, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x21000D, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x21000E, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x21000F, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x210010, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x210011, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x210012, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x210013, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x210014, 1 },
    { 0, 0, lbl_1_data_2E40, 0x210006, 0x210015, 1 },
    { 0, 0, lbl_1_data_2EB8, 0x210006, 0x210017, 1 },
    { 0, 0, lbl_1_data_2F30, 0x210006, 0x210018, 1 },
    { 0, 0, lbl_1_data_2FA8, 0x210006, 0x210019, 1 },
    { 0, 0, lbl_1_data_3020, 0x210006, 0x21001A, 1 },
    { 0, 0, lbl_1_data_3098, 0x210006, 0x21001B, 1 },
    { -1, 0, NULL, -1, -1, 0 },
};

s16 lbl_1_data_3350[10] = { 0x1F6, 0x1E2, 0x25A, 0x2AA, 0x282, 0x1BA, 0x296, 0x1CE, 0x26E, 0x232 };

MDRECORD_WORK *lbl_1_bss_7E8;
MDRECORD_WORK lbl_1_bss_7EC;

void fn_1_1A278(void)
{
    int i;
    int j;
    int playNum;
    MDRECORD_LIST *list;
    int storyPlayNum;
    int enable3;
    int enable1;
    int enable2;
    int enable7;
    memset(&lbl_1_bss_7EC, 0, sizeof(MDRECORD_WORK));
    lbl_1_bss_7E8 = &lbl_1_bss_7EC;
    for(i=0; lbl_1_data_3110[i].startPos != -1; i++) {
        list = &lbl_1_data_3110[i];
        for(j=0; list->sound[j].kind != -1; j++) {
        }
        list->num = j;
    }
    lbl_1_bss_7E8->listNum = i;
    i = storyPlayNum = 0;
    for(; i<7; i++) {
        storyPlayNum += GwCommon.storyPlayNum[i];
    }
    if(GW_UNLOCKED(storyPlayNum != 0)) {
        enable3 = 1;
    } else {
        enable3 = 0;
    }
    lbl_1_data_3110[3].enableF = enable3;
    playNum = 0;
    for(i=0; i<7; i++) {
        if(GwCommon.playNum[i] != 0) {
            playNum++;
        }
    }
    if(GW_UNLOCKED(playNum == 7)) {
        enable1 = 1;
    } else {
        enable1 = 0;
    }
    lbl_1_data_3110[1].enableF = enable1;
    if(GW_UNLOCKED(playNum == 7)) {
        enable2 = 1;
    } else {
        enable2 = 0;
    }
    lbl_1_data_3110[2].enableF = enable2;
    if(GW_UNLOCKED((GwSdCommon.battleEasyWinF + GwSdCommon.battleNormalWinF) != 0)) {
        enable7 = 1;
    } else {
        enable7 = 0;
    }
    lbl_1_data_3110[7].enableF = enable7;
    lbl_1_bss_7E8->fxId = lbl_1_bss_7E8->streamId = -1;
}

// NONMATCHING (harmless): same cases 0-5 with the same bodies; the original's compare tree for the switch is
// shaped differently (root pivot 2 instead of 3), the dispatch result is identical for every mode.
void fn_1_1A468(int mode)
{
    int prevCursor;
    MDRECORD_LIST *list;
    int num;
    int newNo;
    int newNo2;
    list = &lbl_1_data_3110[lbl_1_bss_7E8->listNo];
    num = list->num;
    prevCursor = lbl_1_bss_7E8->cursor;
    switch(mode) {
        case 0:
            if(lbl_1_bss_7E8->cursor >= 2) {
                lbl_1_bss_7E8->cursor -= 2;
            }
            break;
        
        case 1:
            if(lbl_1_bss_7E8->cursor < num-2) {
                lbl_1_bss_7E8->cursor += 2;
            }
            break;
        
        case 2:
            if(lbl_1_bss_7E8->cursor % 2 != 0) {
                lbl_1_bss_7E8->cursor--;
            }
            break;
        
        case 3:
            if(lbl_1_bss_7E8->cursor % 2 == 0 && lbl_1_bss_7E8->cursor < num-1) {
                lbl_1_bss_7E8->cursor++;
            }
            break;
        
        case 4:
            if(lbl_1_bss_7E8->listNo != 0) {
                newNo = lbl_1_bss_7E8->listNo-1;
            } else {
                newNo = lbl_1_bss_7E8->listNum-1;
            }
            lbl_1_bss_7E8->listNo = newNo;
            list = &lbl_1_data_3110[lbl_1_bss_7E8->listNo];
            lbl_1_bss_7E8->cursor = lbl_1_bss_7E8->listTop = list->startPos;
            break;
        
        case 5:
            if(lbl_1_bss_7E8->listNo < lbl_1_bss_7E8->listNum-1) {
                newNo2 = lbl_1_bss_7E8->listNo+1;
            } else {
                newNo2 = 0;
            }
            lbl_1_bss_7E8->listNo = newNo2;
            list = &lbl_1_data_3110[lbl_1_bss_7E8->listNo];
            lbl_1_bss_7E8->cursor = lbl_1_bss_7E8->listTop = list->startPos;
            break;
    }
    if(lbl_1_bss_7E8->cursor < lbl_1_bss_7E8->listTop) {
        lbl_1_bss_7E8->listTop -= 2;
    }
    if(lbl_1_bss_7E8->cursor > lbl_1_bss_7E8->listTop+13) {
        lbl_1_bss_7E8->listTop += 2;
    }
    if(mode >= 4) {
        fn_1_A930(8);
        return;
    }
    if(lbl_1_bss_7E8->cursor != prevCursor) {
        fn_1_A930(2);
    }
}

void fn_1_1A7C0(void)
{
    SYS *work = sysP;
    MDSPRITE_WORK *sprite = work->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    MDMESS *mess = work->mess;
    HuVec2f *grpPos = MdSpriteGrpPosGet(work->sprite, 0);
    HuVec2f *grpScale = MdSpriteGrpScaleGet(sysP->sprite, 0);
    MDRECORD_LIST *list = &lbl_1_data_3110[lbl_1_bss_7E8->listNo];
    u32 mesLeft[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    u32 mesRight[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    int i;
    int rel;
    MDRECORD_SOUND *sound;
    float baseX = -116;
    float baseY = -59;
    HuSprAttrReset(grpId, 3, 4);
    HuSprAttrReset(grpId, 4, 4);
    HuSprAttrSet(grpId, 5, 4);
    HuSprAttrSet(grpId, 6, 4);
    HuSprAttrSet(grpId, 7, 4);
    HuSprAttrSet(grpId, 8, 4);
    rel = lbl_1_bss_7E8->cursor-lbl_1_bss_7E8->listTop;
    HuSprAttrReset(grpId, 2, 4);
    HuSprScaleSet(grpId, 2, 1, 1);
    HuSprTPLvlSet(grpId, 2, 0.75f);
    HuSprPosSet(grpId, 2, baseX+(235*(float)(rel%2)), baseY+(26*(float)(rel/2)));
    MdMessWinAttrSet(mess, 2, 0x800);
    if(list->insertMess == -1) {
        MdMessWinMesSet(mess, 2, list->mess);
    } else {
        MdMessWinInsertMesSet(mess, 2, list->mess, list->insertMess);
    }
    for(i=0; i<14; i++) {
        sound = &list->sound[lbl_1_bss_7E8->listTop+i];
        if(sound->kind == -1) {
            break;
        }
        if(list->enableF != 0) {
            if(i%2 == 0) {
                mesLeft[i/2] = sound->mess;
            } else {
                mesRight[i/2] = sound->mess;
            }
        } else {
            if(i%2 == 0) {
                mesLeft[i/2] = 0x1F0050;
            } else {
                mesRight[i/2] = 0x1F0050;
            }
        }
    }
    MdMessWinClose(mess, 4);
    MdMessWinClose(mess, 5);
    MdMessHelpWinCreate(mess, 4, 0x1F003E, 58, 116, 260, 180, 0, 0);
    MdMessWinScaleSet(mess, 4, 0.85f*grpScale->x, grpScale->y);
    MdMessHelpWinCreate(mess, 5, 0x1F003E, 293, 116, 260, 180, 0, 0);
    MdMessWinScaleSet(mess, 5, 0.85f*grpScale->x, grpScale->y);
    MdMessWinInsertMultiMesSet(mess, 4, 0x1F003E, mesLeft);
    MdMessWinSpeedSet(mess, 4, 0);
    MdMessWinPosSet(mess, 4, (-230*grpScale->x)+grpPos->x, (-80*grpScale->y)+grpPos->y);
    MdMessWinInsertMultiMesSet(mess, 5, 0x1F003E, mesRight);
    MdMessWinSpeedSet(mess, 5, 0);
    MdMessWinPosSet(mess, 5, (5*grpScale->x)+grpPos->x, (-80*grpScale->y)+grpPos->y);
}

void fn_1_1AD88(void)
{
    SYS *work = sysP;
    MDSPRITE_WORK *sprite = work->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    MDMESS *mess = work->mess;
    HuVec2f *grpPos = MdSpriteGrpPosGet(work->sprite, 0);
    HuVec2f *grpScale = MdSpriteGrpScaleGet(sysP->sprite, 0);
    MDRECORD_LIST *list = &lbl_1_data_3110[lbl_1_bss_7E8->listNo];
    u32 mesLeft[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    u32 mesRight[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    int i;
    int rel;
    MDRECORD_SOUND *sound;
    float baseX = -116;
    float baseY = -59;
    HuSprAttrReset(grpId, 3, 4);
    HuSprAttrReset(grpId, 4, 4);
    HuSprAttrSet(grpId, 5, 4);
    HuSprAttrSet(grpId, 6, 4);
    HuSprAttrSet(grpId, 7, 4);
    HuSprAttrSet(grpId, 8, 4);
    rel = lbl_1_bss_7E8->cursor-lbl_1_bss_7E8->listTop;
    HuSprPosSet(grpId, 2, baseX+(235*(float)(rel%2)), baseY+(26*(float)(rel/2)));
    if(list->insertMess == -1) {
        MdMessWinMesSet(mess, 2, list->mess);
    } else {
        MdMessWinInsertMesSet(mess, 2, list->mess, list->insertMess);
    }
    for(i=0; i<14; i++) {
        sound = &list->sound[lbl_1_bss_7E8->listTop+i];
        if(sound->kind == -1) {
            break;
        }
        if(list->enableF != 0) {
            if(i%2 == 0) {
                mesLeft[i/2] = sound->mess;
            } else {
                mesRight[i/2] = sound->mess;
            }
        } else {
            if(i%2 == 0) {
                mesLeft[i/2] = 0x1F0050;
            } else {
                mesRight[i/2] = 0x1F0050;
            }
        }
    }
    MdMessWinHomeClear(mess, 4);
    MdMessWinInsertMultiMesSet(mess, 4, 0x1F003E, mesLeft);
    MdMessWinPosSet(mess, 4, (-230*grpScale->x)+grpPos->x, (-80*grpScale->y)+grpPos->y);
    MdMessWinSpeedSet(mess, 4, 0);
    MdMessWinHomeClear(mess, 5);
    MdMessWinInsertMultiMesSet(mess, 5, 0x1F003E, mesRight);
    MdMessWinPosSet(mess, 5, (5*grpScale->x)+grpPos->x, (-80*grpScale->y)+grpPos->y);
    MdMessWinSpeedSet(mess, 5, 0);
    MdMessWinScaleSet(mess, 4, 0.85f*grpScale->x, grpScale->y);
    MdMessWinScaleSet(mess, 5, 0.85f*grpScale->x, grpScale->y);
}

void fn_1_1B26C(void)
{
    fn_1_1B418();
    fn_1_A930(0);
}

void fn_1_1B294(void)
{
    MDRECORD_LIST *list = &lbl_1_data_3110[lbl_1_bss_7E8->listNo];
    MDRECORD_SOUND *sound = &list->sound[lbl_1_bss_7E8->cursor];
    s16 id;
    fn_1_1B418();
    if(list->enableF == 0) {
        HuAudFXPlay(4);
        return;
    }
    lbl_1_bss_7E8->playKind = sound->kind;
    if(sound->kind == 0) {
        lbl_1_bss_7E8->streamId = HuAudBGMPlay(sound->id);
    } else if(sound->kind == 1) {
        if(lbl_1_bss_7E8->listNo >= 8 && lbl_1_bss_7E8->listNo < 0x12) {
            id = sound->id+lbl_1_data_3350[lbl_1_bss_7E8->listNo-8]-0x1F6;
        } else {
            id = sound->id;
        }
        lbl_1_bss_7E8->fxId = HuAudFXPlay(id);
    } else if(sound->kind == 2) {
        lbl_1_bss_7E8->streamId = HuAudJinglePlay(sound->id);
    }
}

void fn_1_1B418(void)
{
    int i;
    if(lbl_1_bss_7E8->playKind == 0 || lbl_1_bss_7E8->playKind == 2) {
        i = 0;
        HuAudSStreamAllFadeOut(100);
        if(lbl_1_bss_7E8->streamId != -1) {
            while(HuAudSStreamStatGet(lbl_1_bss_7E8->streamId) != 0) {
                if(i >= 30) {
                    HuAudSStreamAllStop();
                    break;
                }
                i++;
                HuPrcVSleep();
            }
        }
    } else if(lbl_1_bss_7E8->playKind == 1) {
        HuAudFXFadeOut(lbl_1_bss_7E8->fxId, 100);
        for(i=0; i<7; i++) {
            HuPrcVSleep();
        }
    }
    HuPrcVSleep();
}

#include "REL/e3setupdll.h"

static unsigned int fontFileTbl[200] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4B),
    DATANUM(DATA_e3setup, 0x4C),
    DATANUM(DATA_e3setup, 0x4D),
    DATANUM(DATA_e3setup, 0x4E),
    DATANUM(DATA_e3setup, 0x4F),
    DATANUM(DATA_e3setup, 0x50),
    DATANUM(DATA_e3setup, 0x51),
    DATANUM(DATA_e3setup, 0x52),
    DATANUM(DATA_e3setup, 0x53),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x54),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x58),
    DATANUM(DATA_e3setup, 0x59),
    DATANUM(DATA_e3setup, 0x5A),
    DATANUM(DATA_e3setup, 0x5B),
    DATANUM(DATA_e3setup, 0x5C),
    DATANUM(DATA_e3setup, 0x5D),
    DATANUM(DATA_e3setup, 0x5E),
    DATANUM(DATA_e3setup, 0x5F),
    DATANUM(DATA_e3setup, 0x60),
    DATANUM(DATA_e3setup, 0x61),
    DATANUM(DATA_e3setup, 0x62),
    DATANUM(DATA_e3setup, 0x63),
    DATANUM(DATA_e3setup, 0x64),
    DATANUM(DATA_e3setup, 0x65),
    DATANUM(DATA_e3setup, 0x66),
    DATANUM(DATA_e3setup, 0x67),
    DATANUM(DATA_e3setup, 0x68),
    DATANUM(DATA_e3setup, 0x69),
    DATANUM(DATA_e3setup, 0x6A),
    DATANUM(DATA_e3setup, 0x6B),
    DATANUM(DATA_e3setup, 0x6C),
    DATANUM(DATA_e3setup, 0x6D),
    DATANUM(DATA_e3setup, 0x6E),
    DATANUM(DATA_e3setup, 0x6F),
    DATANUM(DATA_e3setup, 0x70),
    DATANUM(DATA_e3setup, 0x71),
    DATANUM(DATA_e3setup, 0x66),
    DATANUM(DATA_e3setup, 0x57),
    DATANUM(DATA_e3setup, 0x66),
    DATANUM(DATA_e3setup, 0x66),
    DATANUM(DATA_e3setup, 0x66),
    DATANUM(DATA_e3setup, 0x66),
    DATANUM(DATA_e3setup, 0x72),
    DATANUM(DATA_e3setup, 0x73),
    DATANUM(DATA_e3setup, 0x74),
    DATANUM(DATA_e3setup, 0x75),
    DATANUM(DATA_e3setup, 0x76),
    DATANUM(DATA_e3setup, 0x77),
    DATANUM(DATA_e3setup, 0x78),
    DATANUM(DATA_e3setup, 0x79),
    DATANUM(DATA_e3setup, 0x7A),
    DATANUM(DATA_e3setup, 0x7B),
    DATANUM(DATA_e3setup, 0x7C),
    DATANUM(DATA_e3setup, 0x7D),
    DATANUM(DATA_e3setup, 0x7E),
    DATANUM(DATA_e3setup, 0x7F),
    DATANUM(DATA_e3setup, 0x80),
    DATANUM(DATA_e3setup, 0x81),
    DATANUM(DATA_e3setup, 0x82),
    DATANUM(DATA_e3setup, 0x83),
    DATANUM(DATA_e3setup, 0x84),
    DATANUM(DATA_e3setup, 0x85),
    DATANUM(DATA_e3setup, 0x86),
    DATANUM(DATA_e3setup, 0x87),
    DATANUM(DATA_e3setup, 0x88),
    DATANUM(DATA_e3setup, 0x89),
    DATANUM(DATA_e3setup, 0x8A),
    DATANUM(DATA_e3setup, 0x8B),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x54),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x55),
    DATANUM(DATA_e3setup, 0x56),
    DATANUM(DATA_e3setup, 0x4A),
    DATANUM(DATA_e3setup, 0x4A),
    HU_DATANUM_NONE,
    0,
};

static ANIMDATA **mgNameAnim;

void MgNameInit(void)
{
    s16 i;
    s16 fileNum;
    for(fileNum=0; fontFileTbl[fileNum] != HU_DATANUM_NONE; fileNum++);
    mgNameAnim = HuMemDirectMallocNum(HEAP_HEAP, fileNum*sizeof(ANIMDATA *), HU_MEMNUM_OVL);
    for(i=0; i<fileNum; i++) {
        if(fontFileTbl[i] == 0) {
            mgNameAnim[i] = NULL;
        } else {
            mgNameAnim[i] = HuSprAnimRead(HuDataSelHeapReadNum(fontFileTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
            HuSprAnimLock(mgNameAnim[i]);
        }
    }
    HuDataDirClose(DATA_gamemes);
}

s16 MgNameCreate(u32 nameMes)
{
    u8 *mesP;
    s16 width;
    s16 *posY;
    s16 charNum;
    s16 i;
    int charNo;
    s16 *posX;
    ANIMDATA **animP;
    s16 grpId;
    HUSPRGRP *grpP;
    s16 sprId;
    animP = HuMemDirectMalloc(HEAP_HEAP, sizeof(ANIMDATA *)*100);
    posX = HuMemDirectMalloc(HEAP_HEAP, sizeof(s16)*100);
    posY = HuMemDirectMalloc(HEAP_HEAP, sizeof(s16)*100);
    mesP = (u8 *)HuWinMesPtrGet(nameMes);
    for(width=0, charNum=0; *mesP; mesP++) {
        if(*mesP == 0x20 || *mesP == 0x10) {
            width += 20;
        } else if(*mesP >= 0x30 && *mesP != 0x80 && *mesP != 0x81) {
            if(mesP[1] == 0x80) {
                if(*mesP >= 0x96 && *mesP <= 0xA4) {
                    charNo = *mesP+0x6A;
                } else if(*mesP >= 0xAA && *mesP <= 0xAE) {
                    charNo = *mesP+0x65;
                } else if(*mesP >= 0xD6 && *mesP <= 0xE4) {
                    charNo = *mesP+0x43;
                } else if(*mesP >= 0xEA && *mesP <= 0xEE) {
                    charNo = *mesP+0x3E;
                }
            } else if(mesP[1] == 0x81) {
                if(*mesP >= 0xAA && *mesP <= 0xAE) {
                    charNo = *mesP+0x6A;
                } else if(*mesP >= 0xEA && *mesP <= 0xEE) {
                    charNo = *mesP+0x43;
                }
            } else {
                charNo = *mesP;
            }
            animP[charNum] = mgNameAnim[charNo];
            posX[charNum] = width;
            if(*mesP >= 0x61 && *mesP <= 0x7A) {
                posY[charNum] = 2;
                width += 18;
            } else if(*mesP == 0xC2 || *mesP == 0xC3) {
                posY[charNum] = 0;
                width += 18;
            } else if(*mesP == 0x5C) {
                posY[charNum] = 0;
                width += 8;
            } else if(*mesP >= 0x87 && *mesP <= 0x8F) {
                posY[charNum] = 4;
                width += 24;
            } else if(*mesP >= 0xC7 && *mesP <= 0xCF) {
                posY[charNum] = 4;
                width += 24;
            } else {
                posY[charNum] = 0;
                width += 28;
            }
            charNum++;
        }
    }
    grpId = HuSprGrpCreate(charNum);
    grpP = &HuSprGrpData[grpId];
    grpP->work[0] = width;
    width = (width/2)-14;
    for(i=0; i<charNum; i++) {
        sprId = HuSprCreate(animP[i], 0, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprPosSet(grpId, i, posX[i]-width, posY[i]);
    }
    HuMemDirectFree(animP);
    HuMemDirectFree(posX);
    HuMemDirectFree(posY);
    return grpId;
}

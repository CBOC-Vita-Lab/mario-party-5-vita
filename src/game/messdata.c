#include "dolphin.h"

#ifdef BYTESWAPPING
#include <port/byteswap.h>
#endif

static void *MessData_MesDataGet(void *data, u32 id)
{
    s32 i;
    s32 bankMax;
    u16 *dirTbl;
    u16 dir;
    s32 *messData;
#ifdef BYTESWAPPING
    s32 ofs;
    u16 dirTmp;
#endif
    dir = id >> 16;
    messData = data;
    bankMax = *messData;
#ifdef BYTESWAPPING
    byteswap_s32(&bankMax);
#endif
    messData++;
#ifdef BYTESWAPPING
    ofs = *messData;
    byteswap_s32(&ofs);
    dirTbl = (u16 *)(((u8 *)data)+ofs);
#else
    dirTbl = (u16 *)(((u8 *)data)+(*messData));
#endif
    for(i=bankMax; i != 0; i--, dirTbl += 2) {
#ifdef BYTESWAPPING
        dirTmp = dirTbl[0];
        byteswap_u16(&dirTmp);
        if(dirTmp == dir) {
            break;
        }
#else
        if(dirTbl[0] == dir) {
            break;
        }
#endif
    }
    if(i == 0) {
        return NULL;
    } else {
#ifdef BYTESWAPPING
        dirTmp = dirTbl[1];
        byteswap_u16(&dirTmp);
        ofs = messData[dirTmp];
        byteswap_s32(&ofs);
        return (((u8 *)data)+ofs);
#else
        messData += dirTbl[1];
        return (((u8 *)data)+(*messData));
#endif
    }
}

static void *_MessData_MesPtrGet(void *data, u32 id)
{
    u16 num;
    s32 maxNum;
    s32 *messData;
#ifdef BYTESWAPPING
    s32 ofs;
#endif
    
    num = id & 0xFFFF;
    messData = data;
    maxNum = *messData;
#ifdef BYTESWAPPING
    byteswap_s32(&maxNum);
#endif
    messData++;
    if(maxNum <= num) {
        return NULL;
    } else {
#ifdef BYTESWAPPING
        ofs = messData[num];
        byteswap_s32(&ofs);
        return (((u8 *)data)+ofs);
#else
        messData += num;
        return (((u8 *)data)+(*messData));
#endif
    }
}

void *MessData_MesPtrGet(void *data, u32 messNum)
{
    void *bank = MessData_MesDataGet(data, messNum);
    if(bank) {
        return _MessData_MesPtrGet(bank, messNum);
    }
    return NULL;
}
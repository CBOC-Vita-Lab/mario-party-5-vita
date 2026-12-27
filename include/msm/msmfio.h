#ifndef MSMFIO_H
#define MSMFIO_H

#include "dolphin.h"
#include "dolphin/types.h"
#include "msm.h"
#include "msm/msmdata.h"

struct msmFio {
    MSM_OPEN open;
    MSM_READ read;
    MSM_CLOSE close;
};

BOOL msmFioClose(DVDFileInfo *fileInfo);
#ifdef TARGET_PC
s32 msmFioRead(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset);
#else
BOOL msmFioRead(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset);
#endif
BOOL msmFioOpen(s32 entrynum, DVDFileInfo *fileInfo);
void msmFioInit(MSM_OPEN open, MSM_READ read, MSM_CLOSE close);

#endif

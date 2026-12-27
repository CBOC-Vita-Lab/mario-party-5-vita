#define MSM_LIB_INTERNAL
#include "msm/msmfio.h"
#include "msm.h"
#include "msm/msmdata.h"

static struct msmFio fio;

BOOL msmFioClose(DVDFileInfo *fileInfo)
{
    return fio.close(fileInfo);
}

#ifdef TARGET_PC
s32 msmFioRead(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset)
#else
BOOL msmFioRead(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset)
#endif
{
    return fio.read(fileInfo, addr, length, offset, 2);
}

BOOL msmFioOpen(s32 entrynum, DVDFileInfo *fileInfo)
{
    return fio.open(entrynum, fileInfo);
}

void msmFioInit(MSM_OPEN open, MSM_READ read, MSM_CLOSE close)
{
    if (open) {
        fio.open = open;
    }
    else {
        fio.open = DVDFastOpen;
    }
    if (read) {
        fio.read = read;
    }
    else {
        fio.read = DVDReadPrio;
    }
    if (close) {
        fio.close = close;
    }
    else {
        fio.close = DVDClose;
    }
}

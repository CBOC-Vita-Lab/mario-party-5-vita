#pragma once
#include "types.h"
#define SCE_DISPLAY_PIXELFORMAT_A8B8G8R8 0x00000000U
#define SCE_DISPLAY_SETBUF_NEXTFRAME 1
typedef struct SceDisplayFrameBuf { SceUInt32 size; void* base; SceUInt32 pitch; SceUInt32 pixelformat; SceUInt32 width; SceUInt32 height; } SceDisplayFrameBuf;
int sceDisplayGetVcount(void);
int sceDisplaySetFrameBuf(const SceDisplayFrameBuf* pParam, int sync);
int sceDisplayWaitVblankStartMulti(unsigned int vcount);

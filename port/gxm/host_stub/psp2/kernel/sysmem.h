#pragma once
#include "../types.h"
typedef enum SceKernelMemBlockType { SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW = 0x09408060, SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE = 0x0C208060, SCE_KERNEL_MEMBLOCK_TYPE_USER_RW = 0x0C20D060 } SceKernelMemBlockType;
typedef struct SceKernelAllocMemBlockOpt SceKernelAllocMemBlockOpt;
SceUID sceKernelAllocMemBlock(const char* name, SceKernelMemBlockType type, int size, SceKernelAllocMemBlockOpt* opt);
int sceKernelFreeMemBlock(SceUID uid);
int sceKernelGetMemBlockBase(SceUID uid, void** base);
typedef struct SceKernelFreeMemorySizeInfo { int size; int size_user; int size_cdram; int size_phycont; } SceKernelFreeMemorySizeInfo;
int sceKernelGetFreeMemorySize(SceKernelFreeMemorySizeInfo* info);

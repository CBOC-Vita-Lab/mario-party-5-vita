/* host-test stub for <psp2/io/fcntl.h> */
#pragma once
#include <stdint.h>
#include <stddef.h>
typedef int SceUID; typedef int64_t SceOff; typedef unsigned SceSize;
#define SCE_O_RDONLY 1
#define SCE_O_WRONLY 2
#define SCE_O_CREAT 0x200
#define SCE_O_TRUNC 0x400
#define SCE_SEEK_SET 0
SceUID sceIoOpen(const char* path, int flags, int mode);
int sceIoClose(SceUID fd);
int sceIoPread(SceUID fd, void* data, SceSize size, SceOff offset);

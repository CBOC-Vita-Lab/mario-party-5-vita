#pragma once
#include "fcntl.h"
typedef struct SceIoStat { int64_t st_size; } SceIoStat;
int sceIoGetstat(const char* path, SceIoStat* st);

#pragma once
#include <stdint.h>
int sceKernelExitProcess(int code);
uint64_t sceKernelGetProcessTimeWide(void);

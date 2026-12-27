/* Host stand-ins for the psp2 calls vlink_vita.cpp links against (Nearby simulation). The Same Wi-Fi paths are never run in these tests: they answer "no". */
#include <stdio.h>
#include <stdlib.h>
#include "psp2_fake/sim_psp2.h"
#include <time.h>
#include <arpa/inet.h>
extern "C" {
int sceSysmoduleIsLoaded(int) { return SCE_SYSMODULE_LOADED; }
int sceSysmoduleLoadModule(int) { return 0; }
int sceNetInit(SceNetInitParam*) { return -1; }
int sceNetCtlInit(void) { return -1; }
int sceNetCtlInetGetState(int*) { return -1; }
int sceNetCtlInetGetInfo(int, SceNetCtlInfo*) { return -1; }
int sceNetSocket(const char*, int, int, int) { return -1; }
int sceNetSocketClose(int) { return 0; }
int sceNetSetsockopt(int, int, int, const void*, unsigned) { return -1; }
int sceNetGetsockopt(int, int, int, void*, unsigned*) { return -1; }
int sceNetBind(int, const SceNetSockaddr*, unsigned) { return -1; }
int sceNetGetsockname(int, SceNetSockaddr*, unsigned*) { return -1; }
int sceNetSendto(int, const void*, unsigned, int, const SceNetSockaddr*, unsigned) { return -1; }
int sceNetRecvfrom(int, void*, unsigned, int, SceNetSockaddr*, unsigned*) { return (int)SCE_NET_ERROR_EAGAIN; }
uint16_t sceNetHtons(uint16_t v) { return htons(v); }
uint16_t sceNetNtohs(uint16_t v) { return ntohs(v); }
uint64_t sceKernelGetProcessTimeWide(void) { timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000000ull + (uint64_t)ts.tv_nsec / 1000; }
int sceAppUtilSystemParamGetString(int, SceChar8* out, unsigned cap) { const char* n = getenv("MLH_LINK_NAME"); if (!n) return -1; snprintf((char*)out, cap, "%s", n); return 0; }
}

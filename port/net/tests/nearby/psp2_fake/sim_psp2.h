/* Host-only stand-ins for the few psp2 / vitasdk declarations that vendor/vlink/vlink_vita.cpp needs to COMPILE on a PC (the Nearby simulation, task M4-1).
 * Nothing here talks to a network: the Same Wi-Fi functions answer "not available" (the simulated Nearby rooms never use them), the ad hoc radio is
 * sim_radio.cpp. Not shipped; the Vita build uses the real vitasdk headers. */
#ifndef SIM_PSP2_H
#define SIM_PSP2_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
typedef unsigned char SceChar8;
typedef int SceUID;
#define SCE_NET_ADHOC_PDP_MFS 1444
#define SCE_SYSMODULE_NET 1
#define SCE_SYSMODULE_LOADED 0
#define SCE_NET_SOCK_DGRAM 2
#define SCE_NET_SOCK_STREAM 1
#define SCE_NET_SOCK_DGRAM_P2P 6
#define SCE_NET_AF_INET 2
#define SCE_NET_SOL_SOCKET 0xffff
#define SCE_NET_IPPROTO_UDP 17
#define SCE_NET_SO_BROADCAST 0x20
#define SCE_NET_SO_REUSEADDR 4
#define SCE_NET_SO_REUSEPORT 0x200
#define SCE_NET_SO_NBIO 0x1200
#define SCE_NET_SO_RCVBUF 0x1002
#define SCE_NET_MSG_DONTWAIT 0x80
#define SCE_NET_ERROR_EAGAIN 0x80410123
#define SCE_NET_ERROR_EBUSY 0x80410110
#define SCE_NET_ERROR_EACCES 0x8041010D
#define SCE_NETCTL_STATE_CONNECTED 3
#define SCE_NETCTL_INFO_GET_IP_ADDRESS 14
#define SCE_NETCTL_INFO_GET_NETMASK 15
#define SCE_NETCTL_INFO_GET_RSSI_PERCENTAGE 8
#define SCE_COMMON_DIALOG_RESULT_USER_CANCELED 1
#define SCE_SYSTEM_PARAM_USERNAME_MAXSIZE 17
#define SCE_SYSTEM_PARAM_ID_USERNAME 101
typedef struct { uint8_t sin_len, sin_family; uint16_t sin_port; struct { uint32_t s_addr; } sin_addr; uint16_t sin_vport; uint8_t sin_zero[6]; } SceNetSockaddrIn;
typedef struct { uint8_t sa_len, sa_family; char sa_data[14]; } SceNetSockaddr;
typedef struct { void* memory; int size; int flags; } SceNetInitParam;
typedef union { char ip_address[16]; char netmask[16]; int rssi_percentage; } SceNetCtlInfo;
#ifdef __cplusplus
extern "C" {
#endif
int sceSysmoduleIsLoaded(int); int sceSysmoduleLoadModule(int);
int sceNetInit(SceNetInitParam*); int sceNetCtlInit(void);
int sceNetCtlInetGetState(int*); int sceNetCtlInetGetInfo(int, SceNetCtlInfo*);
int sceNetSocket(const char*, int, int, int); int sceNetSocketClose(int);
int sceNetSetsockopt(int, int, int, const void*, unsigned); int sceNetGetsockopt(int, int, int, void*, unsigned*);
int sceNetBind(int, const SceNetSockaddr*, unsigned); int sceNetGetsockname(int, SceNetSockaddr*, unsigned*);
int sceNetSendto(int, const void*, unsigned, int, const SceNetSockaddr*, unsigned);
int sceNetRecvfrom(int, void*, unsigned, int, SceNetSockaddr*, unsigned*);
uint16_t sceNetHtons(uint16_t); uint16_t sceNetNtohs(uint16_t);
uint64_t sceKernelGetProcessTimeWide(void);
int sceAppUtilSystemParamGetString(int, SceChar8*, unsigned);
#ifdef __cplusplus
}
#endif
#endif

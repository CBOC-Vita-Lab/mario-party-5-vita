/* Nintendo-owned data blobs (OS font, error-screen pictures, sprite maps, the boot logo) are NOT compiled into the PC/Vita
 * build.  Each symbol is a plain zeroed buffer of the original size; NinDataLoad() (port/runtime/nindata.c) fills it from the
 * player's own disc before first use.  The GameCube build still #includes the dtk-generated .inc files. */
#ifndef PORT_NINDATA_H
#define PORT_NINDATA_H
#ifdef TARGET_PC
#ifdef __cplusplus
extern "C" {
#endif
#define NINDATA_BUF(name, size, align) unsigned char name[size] __attribute__((aligned(align)))
#define NINDATA_STATIC_BUF(name, size, align) static unsigned char name[size] __attribute__((aligned(align)))
/* reads every blob from the disc (sys/main.dol, files/dll/bootDll.rel); idempotent; 0 = all loaded, -1 = some missing (logged) */
int NinDataLoad(void);
#ifdef __cplusplus
}
#endif
#endif
#endif

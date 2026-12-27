/* MP5 host runtime: small stubs for services with no host implementation yet (listed in port/reports/p2-build.md). */
#include <stdio.h>
#include <string.h>
#include <dolphin.h>
#include "host.h"

/* ---- memory card: runtime/card_host.c ---- */

/* ---- audio interface: no DMA engine (MusyX runs silent, see audio_stub.c) ---- */

/* ---- locked cache: plain memory on the host ---- */
void LCEnable(void) {}
void LCDisable(void) {}

/* ---- THP movie decoder: port/thp (cmake/thp.cmake, target mp5_thp) ---- */

/* ---- MWCC math intrinsic wrappers the decomp's math.h defines (skipped on the host) ---- */
float fabsf2(float x) { return x < 0 ? -x : x; }

/* ---- static constructor / destructor tables the modules' _prolog/_epilog walk (never called by the port: empty) ---- */
void (*const _ctors[])(void) = { 0 };
void (*const _dtors[])(void) = { 0 };

/* GX: Y scale factor DEMO/HuSysInit passes to GXSetDispCopyYScale (the retail GXGetYScaleFactor rounds to the EFB line grid;
 * for the game's 480-line EFB -> 480-line XFB the result is 1.0) */
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight) { return (f32)xfbHeight / (f32)efbHeight; }

/* msm functions the game calls that src/msm does not define yet (not decompiled): weak, a real definition wins */
__attribute__((weak)) int msmSePause(int seNo, int pause, int speed) { return 0; }
__attribute__((weak)) void msmSysSetGroupLoadMode(signed char mode) {}

/* MWCC intrinsics used by decompiled modules (math.h macros) */
#include <math.h>
double __frsqrte(double x) { return 1.0 / sqrt(x); }
float __fabsf(float x) { return fabsf(x); }
double __fabs(double x) { return fabs(x); }

/* Vita Settings page (port/vita/src/ui/settings_page.*): no-op stubs for host builds without it.  NEVER on the Vita: a weak
 * definition here satisfies the reference, so the linker never pulls settings_page.c.obj out of libmp5_game.a and the real
 * page is silently left out (the 00.10-1220d test VPK had the 2-byte stubs: Y in Options did nothing, no hint line). */
#if !defined(TARGET_VITA) && !defined(MP5_HOST_REAL_SETTINGS)   /* cmake -DMP5_HOST_SETTINGS_PAGE=ON: the host exe links the real page (the stubs would win: runtime is first in the link group) */
__attribute__((weak)) void mp5_settings_page_run(void) {}
__attribute__((weak)) const unsigned char* mp5_pause_menu_mes(int lines) {
    static const char k[] = "\36\10\14\15Continue\0\12\14\17Restart\0\12\14\17Settings\0\12\14\17Quit";   /* codes as in settings_page.c */
    static char m[64];
    const char* s = k; int i;
    strcpy(m, s);
    for (i = 1; i <= 4; i <<= 1) { s += strlen(s) + 1; if (lines & i) strcat(m, s); }
    return (const unsigned char*) m;
}
__attribute__((weak)) const unsigned char* mp5_board_pause_mes(const unsigned char* orig) { return orig; }
__attribute__((weak)) void mp5_settings_apply_audio(void) {}
#endif

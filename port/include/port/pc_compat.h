/* Force-included (-include) into every TARGET_PC translation unit of the MP5 port.
 * The decomp's include/ tree shadows libc (math.h, stdlib.h, ...) with Metrowerks versions: here the system
 * headers are pulled in first and the decomp copies are neutralised through their include guards.
 * Also replaces the PPC-only paired-single helpers (OSFastCast.h). Not seen by the GameCube build. */
#ifndef PORT_PC_COMPAT_H
#define PORT_PC_COMPAT_H

#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* decomp copies of libc headers: skip them (guards copied from include/*.h) */
#define _MATH_H
#define _CTYPE_H
#define _FLOAT_H_
#define STDARG_H
#define _STDDEF_H_
#define _STDINT_H_
#define _STDIO_H_
#define _STDLIB_H
#define _STRING_H_

/* include/msm.h does #include "musyx/musyx.h", which resolves to the decomp's include/musyx/ (relative to the includer) before any -I
 * path. Pull AxioDL's musyx (port/audio's MP5_AUDIO_INCLUDE_DIRS, same include guards) in first so the decomp copy is skipped. */
#ifndef __cplusplus
#include <musyx/musyx.h>
#endif

/* decomp include/dolphin/os/OSFastCast.h (paired-single quantised casts): portable C replacements */
#define _DOLPHIN_OSFASTCAST
#define OS_GQR_F32 0x0000
#define OS_GQR_U8 0x0004
#define OS_GQR_U16 0x0005
#define OS_GQR_S8 0x0006
#define OS_GQR_S16 0x0007
#define OS_FASTCAST_U8 2
#define OS_FASTCAST_U16 3
#define OS_FASTCAST_S8 4
#define OS_FASTCAST_S16 5
static inline int __port_qclamp(float f, int lo, int hi) {
    if (!(f > (float)lo)) return lo;
    if (f > (float)hi) return hi;
    return (int)f;
}
static inline void OSInitFastCast(void) {}
static inline short __OSf32tos16(float f) { return (short)__port_qclamp(f, -32768, 32767); }
static inline void OSf32tos16(float *f, short *out) { *out = __OSf32tos16(*f); }
static inline unsigned char __OSf32tou8(float f) { return (unsigned char)__port_qclamp(f, 0, 255); }
static inline void OSf32tou8(float *f, unsigned char *out) { *out = __OSf32tou8(*f); }
static inline signed char __OSf32tos8(float f) { return (signed char)__port_qclamp(f, -128, 127); }
static inline void OSf32tos8(float *f, signed char *out) { *out = __OSf32tos8(*f); }
static inline unsigned short __OSf32tou16(float f) { return (unsigned short)__port_qclamp(f, 0, 65535); }
static inline void OSf32tou16(float *f, unsigned short *out) { *out = __OSf32tou16(*f); }
static inline float __OSs8tof32(const signed char *p) { return (float)*p; }
static inline void OSs8tof32(const signed char *in, float *out) { *out = (float)*in; }
static inline float __OSs16tof32(const short *p) { return (float)*p; }
static inline void OSs16tof32(const short *in, float *out) { *out = (float)*in; }
static inline float __OSu8tof32(const unsigned char *p) { return (float)*p; }
static inline void OSu8tof32(const unsigned char *in, float *out) { *out = (float)*in; }
static inline float __OSu16tof32(const unsigned short *p) { return (float)*p; }
static inline void OSu16tof32(const unsigned short *in, float *out) { *out = (float)*in; }

#endif

/* GX array registration (Party Board's GXSETARRAY: data byte order flag). port_GXSetArray* live in port/runtime/gx_glue_game.c */
#ifdef __cplusplus
extern "C" {
#endif
void port_GXSetArrayLE(int attr, const void *data, unsigned int size, unsigned char stride, int little_endian);
#ifdef __cplusplus
}
#endif
#ifndef GXSETARRAY
#define GXSETARRAY(attr, data, size, stride, le) port_GXSetArrayLE((int)(attr), (data), (size), (stride), (le))
#endif

#ifndef __declspec
#define __declspec(x) __attribute__((x))   /* MWCC __declspec(weak) */
#endif

/* P5-B: the decomp calls these without a prototype in scope (fine on PPC where floats go in FPRs; on x86 an implicit declaration
 * promotes float args to double and the callee reads garbage: window/sprite group positions were lost). Keep float-taking ones declared. */
/* C linkage in C++ units too (the C++ minigames include hu3d.h, which declares these inside extern "C"). */
#ifdef __cplusplus
extern "C" {
#endif
void mtxTransCat(float (*mtx)[4], float x, float y, float z);
void espPosSet(short espId, float posX, float posY);
void espScaleSet(short espId, float scaleX, float scaleY);
void espZRotSet(short espId, float zRot);
void espTPLvlSet(short espId, float tpLvl);
#if defined(TARGET_VITA)
/* MWCC's __fabs/__fabsf (the decomp's math.h and some C++ minigames call them; defined in runtime/misc_stub.c). glibc declares
 * them itself in <math.h> (with __THROW, so not again here); newlib (Vita) does not. */
double __fabs(double x);
float __fabsf(float x);
#endif
#ifdef __cplusplus
}
#endif

#define PORT_GLOBAL /* static functions called from other units of the same module (include/dolphin/types.h) */

/* C++ minigames (written for MWCC):
 * - static members of class templates are defined as `MG_SPEC T *CSingleton<T>::ms_pointer MG_SPEC_INIT;`. MWCC takes the plain form;
 *   GCC needs explicit-specialization syntax and an initializer to make it a definition. (include/dolphin/types.h defines both empty.)
 * - MSL's `&__files[2]` (stderr) in the vector/deque length-error paths. */
#ifdef __cplusplus
#ifndef MG_SPEC
#define MG_SPEC template<>
#define MG_SPEC_INIT = 0
#endif
#include <stdio.h>
struct PortMslFiles { FILE &operator[](int i) const { return *(i == 0 ? stdin : i == 1 ? stdout : stderr); } };
static const PortMslFiles port_msl_files_ = {};
#define __files port_msl_files_
#endif

#ifndef _STDLIB_H
#define _STDLIB_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__MWERKS__) && defined(HU_ORIG_abs_func)
/* some units (m505) call the abs() function, not the __abs intrinsic */
int abs(int x);
#else
#define abs(x) __abs(x)
#endif

void abort(void);

#ifdef __cplusplus
}
#endif

#endif

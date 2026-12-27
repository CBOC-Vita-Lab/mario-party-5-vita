// The platform headers the GXM back end uses. On the Vita (vitasdk) the real ones; on the host, port/gxm/host_stub (declarations only, for type checks).
#pragma once
#if defined(__vita__) && !defined(MP5_GXM_HOST_STUB)
#include <psp2/gxm.h>
#include <psp2/display.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/clib.h>
#include <vitashark.h>
#define MP5_GXM_ON_VITA 1
#else
#include "psp2/gxm.h"
#include "psp2/display.h"
#include "psp2/kernel/sysmem.h"
#include "psp2/kernel/threadmgr.h"
#include "psp2/kernel/clib.h"
#include "vitashark.h"
#define MP5_GXM_ON_VITA 0
#endif

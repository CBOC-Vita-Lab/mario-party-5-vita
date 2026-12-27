// Host type-check stub of <psp2/common_dialog.h> (what gxm_core.cpp uses). See psp2/types.h.
#pragma once
#include "types.h"
typedef struct SceCommonDialogRenderTargetInfo {
    void* depthSurfaceData; void* colorSurfaceData; int colorFormat; int surfaceType; uint32_t width; uint32_t height; uint32_t strideInPixels;
} SceCommonDialogRenderTargetInfo;
typedef struct SceCommonDialogUpdateParam { SceCommonDialogRenderTargetInfo renderTarget; struct SceGxmSyncObject* displaySyncObject; } SceCommonDialogUpdateParam;
#ifdef __cplusplus
extern "C" {
#endif
int sceCommonDialogUpdate(const SceCommonDialogUpdateParam* param);
#ifdef __cplusplus
}
#endif

// Host type-check stub of <psp2/gxm.h> (subset). See psp2/types.h.
#pragma once
#include "types.h"
#ifdef __cplusplus
extern "C" {
#endif
#define SCE_GXM_TILE_SIZEX 32
#define SCE_GXM_TILE_SIZEY 32
#define SCE_GXM_DEPTHSTENCIL_SURFACE_ALIGNMENT 0x400
#define SCE_GXM_MINIMUM_CONTEXT_HOST_MEM_SIZE 0x4C0
#define SCE_GXM_DEFAULT_VDM_RING_BUFFER_SIZE (128 * 1024)
#define SCE_GXM_DEFAULT_FRAGMENT_USSE_RING_BUFFER_SIZE (16 * 1024)
typedef enum SceGxmMemoryAttribFlags { SCE_GXM_MEMORY_ATTRIB_READ = 1, SCE_GXM_MEMORY_ATTRIB_WRITE = 2 } SceGxmMemoryAttribFlags;
typedef enum SceGxmMultisampleMode { SCE_GXM_MULTISAMPLE_NONE, SCE_GXM_MULTISAMPLE_2X, SCE_GXM_MULTISAMPLE_4X } SceGxmMultisampleMode;
typedef enum SceGxmWClampMode { SCE_GXM_WCLAMP_MODE_DISABLED } SceGxmWClampMode;
typedef struct SceGxmContext SceGxmContext;
typedef struct SceGxmRenderTarget SceGxmRenderTarget;
typedef struct SceGxmShaderPatcher SceGxmShaderPatcher;
typedef struct SceGxmSyncObject SceGxmSyncObject;
typedef struct SceGxmProgram SceGxmProgram;
typedef struct SceGxmProgramParameter SceGxmProgramParameter;
typedef struct SceGxmVertexProgram SceGxmVertexProgram;
typedef struct SceGxmFragmentProgram SceGxmFragmentProgram;
typedef struct SceGxmShaderPatcherId_ *SceGxmShaderPatcherId;
typedef struct SceGxmInitializeParams {
    SceUInt32 flags; SceUInt32 displayQueueMaxPendingCount; void (*displayQueueCallback)(const void* callbackData);
    SceUInt32 displayQueueCallbackDataSize; SceUInt32 parameterBufferSize;
} SceGxmInitializeParams;
typedef struct SceGxmContextParams {
    void* hostMem; SceUInt32 hostMemSize; void* vdmRingBufferMem; SceUInt32 vdmRingBufferMemSize; void* vertexRingBufferMem; SceUInt32 vertexRingBufferMemSize;
    void* fragmentRingBufferMem; SceUInt32 fragmentRingBufferMemSize; void* fragmentUsseRingBufferMem; SceUInt32 fragmentUsseRingBufferMemSize; SceUInt32 fragmentUsseRingBufferOffset;
} SceGxmContextParams;
typedef struct SceGxmRenderTargetParams {
    SceUInt32 flags; SceUInt16 width; SceUInt16 height; SceUInt16 scenesPerFrame; SceUInt32 multisampleMode; SceUInt32 multisampleLocations;
    SceUID driverMemBlock;
} SceGxmRenderTargetParams;
typedef struct SceGxmShaderPatcherParams {
    void* userData; void* (*hostAllocCallback)(void*, unsigned int); void (*hostFreeCallback)(void*, void*);
    void* bufferAllocCallback; void* bufferFreeCallback; void* bufferMem; SceUInt32 bufferMemSize;
    void* vertexUsseAllocCallback; void* vertexUsseFreeCallback; void* vertexUsseMem; SceUInt32 vertexUsseMemSize; SceUInt32 vertexUsseOffset;
    void* fragmentUsseAllocCallback; void* fragmentUsseFreeCallback; void* fragmentUsseMem; SceUInt32 fragmentUsseMemSize; SceUInt32 fragmentUsseOffset;
} SceGxmShaderPatcherParams;
typedef struct SceGxmNotification { volatile SceUInt32* address; SceUInt32 value; } SceGxmNotification;
typedef struct SceGxmColorSurface { SceUInt32 pad[12]; } SceGxmColorSurface;
typedef struct SceGxmDepthStencilSurface { SceUInt32 pad[12]; } SceGxmDepthStencilSurface;
typedef struct SceGxmTexture { SceUInt32 controlWords[4]; } SceGxmTexture;
typedef enum SceGxmColorFormat { SCE_GXM_COLOR_FORMAT_A8B8G8R8 } SceGxmColorFormat;
typedef enum SceGxmColorSurfaceType { SCE_GXM_COLOR_SURFACE_LINEAR } SceGxmColorSurfaceType;
typedef enum SceGxmColorSurfaceScaleMode { SCE_GXM_COLOR_SURFACE_SCALE_NONE, SCE_GXM_COLOR_SURFACE_SCALE_MSAA_DOWNSCALE } SceGxmColorSurfaceScaleMode;
typedef enum SceGxmOutputRegisterSize { SCE_GXM_OUTPUT_REGISTER_SIZE_32BIT } SceGxmOutputRegisterSize;
typedef enum SceGxmOutputRegisterFormat { SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4 } SceGxmOutputRegisterFormat;
typedef enum SceGxmDepthStencilFormat { SCE_GXM_DEPTH_STENCIL_FORMAT_DF32M } SceGxmDepthStencilFormat;
typedef enum SceGxmDepthStencilSurfaceType { SCE_GXM_DEPTH_STENCIL_SURFACE_LINEAR } SceGxmDepthStencilSurfaceType;
typedef enum SceGxmDepthStencilForceLoadMode { SCE_GXM_DEPTH_STENCIL_FORCE_LOAD_DISABLED, SCE_GXM_DEPTH_STENCIL_FORCE_LOAD_ENABLED } SceGxmDepthStencilForceLoadMode;
typedef enum SceGxmDepthStencilForceStoreMode { SCE_GXM_DEPTH_STENCIL_FORCE_STORE_DISABLED, SCE_GXM_DEPTH_STENCIL_FORCE_STORE_ENABLED } SceGxmDepthStencilForceStoreMode;
typedef enum SceGxmAttributeFormat { SCE_GXM_ATTRIBUTE_FORMAT_U8, SCE_GXM_ATTRIBUTE_FORMAT_S8, SCE_GXM_ATTRIBUTE_FORMAT_U8N, SCE_GXM_ATTRIBUTE_FORMAT_S16, SCE_GXM_ATTRIBUTE_FORMAT_F32 } SceGxmAttributeFormat;
typedef enum SceGxmIndexSource { SCE_GXM_INDEX_SOURCE_INDEX_16BIT } SceGxmIndexSource;
typedef enum SceGxmIndexFormat { SCE_GXM_INDEX_FORMAT_U16 } SceGxmIndexFormat;
typedef enum SceGxmPrimitiveType { SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_PRIMITIVE_LINES, SCE_GXM_PRIMITIVE_POINTS } SceGxmPrimitiveType;
typedef struct SceGxmVertexAttribute { SceUInt16 streamIndex; SceUInt16 offset; SceUInt8 format; SceUInt8 componentCount; SceUInt16 regIndex; } SceGxmVertexAttribute;
typedef struct SceGxmVertexStream { SceUInt16 stride; SceUInt16 indexSource; } SceGxmVertexStream;
typedef enum SceGxmBlendFunc { SCE_GXM_BLEND_FUNC_NONE, SCE_GXM_BLEND_FUNC_ADD, SCE_GXM_BLEND_FUNC_REVERSE_SUBTRACT } SceGxmBlendFunc;
typedef enum SceGxmBlendFactor { SCE_GXM_BLEND_FACTOR_ZERO, SCE_GXM_BLEND_FACTOR_ONE, SCE_GXM_BLEND_FACTOR_SRC_COLOR, SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_COLOR, SCE_GXM_BLEND_FACTOR_SRC_ALPHA, SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA, SCE_GXM_BLEND_FACTOR_DST_COLOR, SCE_GXM_BLEND_FACTOR_ONE_MINUS_DST_COLOR, SCE_GXM_BLEND_FACTOR_DST_ALPHA, SCE_GXM_BLEND_FACTOR_ONE_MINUS_DST_ALPHA } SceGxmBlendFactor;
typedef enum SceGxmColorMask { SCE_GXM_COLOR_MASK_R = 1, SCE_GXM_COLOR_MASK_G = 2, SCE_GXM_COLOR_MASK_B = 4, SCE_GXM_COLOR_MASK_A = 8 } SceGxmColorMask;
typedef struct SceGxmBlendInfo { SceUInt8 colorMask; SceUInt8 colorFunc : 4; SceUInt8 alphaFunc : 4; SceUInt8 colorSrc : 4; SceUInt8 colorDst : 4; SceUInt8 alphaSrc : 4; SceUInt8 alphaDst : 4; } SceGxmBlendInfo;
typedef enum SceGxmCullMode { SCE_GXM_CULL_NONE, SCE_GXM_CULL_CW, SCE_GXM_CULL_CCW } SceGxmCullMode;
typedef enum SceGxmDepthFunc { SCE_GXM_DEPTH_FUNC_NEVER, SCE_GXM_DEPTH_FUNC_LESS, SCE_GXM_DEPTH_FUNC_EQUAL, SCE_GXM_DEPTH_FUNC_LESS_EQUAL, SCE_GXM_DEPTH_FUNC_GREATER, SCE_GXM_DEPTH_FUNC_NOT_EQUAL, SCE_GXM_DEPTH_FUNC_GREATER_EQUAL, SCE_GXM_DEPTH_FUNC_ALWAYS } SceGxmDepthFunc;
typedef enum SceGxmDepthWriteMode { SCE_GXM_DEPTH_WRITE_DISABLED, SCE_GXM_DEPTH_WRITE_ENABLED } SceGxmDepthWriteMode;
typedef enum SceGxmStencilFunc { SCE_GXM_STENCIL_FUNC_NEVER, SCE_GXM_STENCIL_FUNC_ALWAYS } SceGxmStencilFunc;
typedef enum SceGxmStencilOp { SCE_GXM_STENCIL_OP_KEEP } SceGxmStencilOp;
typedef enum SceGxmRegionClipMode { SCE_GXM_REGION_CLIP_NONE, SCE_GXM_REGION_CLIP_OUTSIDE } SceGxmRegionClipMode;
typedef enum SceGxmViewportMode { SCE_GXM_VIEWPORT_DISABLED, SCE_GXM_VIEWPORT_ENABLED } SceGxmViewportMode;
typedef enum SceGxmParameterCategory { SCE_GXM_PARAMETER_CATEGORY_ATTRIBUTE, SCE_GXM_PARAMETER_CATEGORY_UNIFORM, SCE_GXM_PARAMETER_CATEGORY_SAMPLER } SceGxmParameterCategory;
typedef enum SceGxmParameterType { SCE_GXM_PARAMETER_TYPE_F32, SCE_GXM_PARAMETER_TYPE_F16 } SceGxmParameterType;
typedef enum SceGxmTextureFormat {
    SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, SCE_GXM_TEXTURE_FORMAT_U8_RRRR, SCE_GXM_TEXTURE_FORMAT_U5U6U5_RGB, SCE_GXM_TEXTURE_FORMAT_U5U5U5U1_RGBA,
    SCE_GXM_TEXTURE_FORMAT_U4U4U4U4_RGBA, SCE_GXM_TEXTURE_FORMAT_UBC1_ABGR, SCE_GXM_TEXTURE_FORMAT_UBC3_ABGR } SceGxmTextureFormat;
typedef enum SceGxmTextureAddrMode { SCE_GXM_TEXTURE_ADDR_REPEAT, SCE_GXM_TEXTURE_ADDR_MIRROR, SCE_GXM_TEXTURE_ADDR_CLAMP } SceGxmTextureAddrMode;
typedef enum SceGxmTextureFilter { SCE_GXM_TEXTURE_FILTER_POINT, SCE_GXM_TEXTURE_FILTER_LINEAR } SceGxmTextureFilter;
typedef enum SceGxmTextureMipFilter { SCE_GXM_TEXTURE_MIP_FILTER_DISABLED, SCE_GXM_TEXTURE_MIP_FILTER_ENABLED } SceGxmTextureMipFilter;

int sceGxmInitialize(const SceGxmInitializeParams* params);
int sceGxmTerminate(void);
int sceGxmMapMemory(void* base, SceUInt32 size, SceGxmMemoryAttribFlags attr);
int sceGxmUnmapMemory(void* base);
int sceGxmMapVertexUsseMemory(void* base, SceUInt32 size, SceUInt32* offset);
int sceGxmMapFragmentUsseMemory(void* base, SceUInt32 size, SceUInt32* offset);
int sceGxmCreateContext(const SceGxmContextParams* params, SceGxmContext** context);
int sceGxmDestroyContext(SceGxmContext* context);
void sceGxmSetWClampEnable(SceGxmContext* context, SceGxmWClampMode mode);
int sceGxmCreateRenderTarget(const SceGxmRenderTargetParams* params, SceGxmRenderTarget** renderTarget);
int sceGxmDestroyRenderTarget(SceGxmRenderTarget* renderTarget);
int sceGxmSyncObjectCreate(SceGxmSyncObject** syncObject);
int sceGxmSyncObjectDestroy(SceGxmSyncObject* syncObject);
int sceGxmColorSurfaceInit(SceGxmColorSurface* surface, SceGxmColorFormat format, SceGxmColorSurfaceType type, SceGxmColorSurfaceScaleMode scaleMode, SceGxmOutputRegisterSize outputRegisterSize, SceUInt32 width, SceUInt32 height, SceUInt32 strideInPixels, void* data);
int sceGxmDepthStencilSurfaceInit(SceGxmDepthStencilSurface* surface, SceGxmDepthStencilFormat format, SceGxmDepthStencilSurfaceType surfaceType, SceUInt32 strideInSamples, void* depthData, void* stencilData);
void sceGxmDepthStencilSurfaceSetForceLoadMode(SceGxmDepthStencilSurface* surface, SceGxmDepthStencilForceLoadMode forceLoad);
void sceGxmDepthStencilSurfaceSetForceStoreMode(SceGxmDepthStencilSurface* surface, SceGxmDepthStencilForceStoreMode forceStore);
int sceGxmBeginScene(SceGxmContext* context, SceUInt32 flags, const SceGxmRenderTarget* renderTarget, const void* validRegion, SceGxmSyncObject* vertexSyncObject, SceGxmSyncObject* fragmentSyncObject, const SceGxmColorSurface* colorSurface, const SceGxmDepthStencilSurface* depthStencil);
int sceGxmEndScene(SceGxmContext* context, const SceGxmNotification* vertexNotification, const SceGxmNotification* fragmentNotification);
int sceGxmFinish(SceGxmContext* context);
int sceGxmPadHeartbeat(const SceGxmColorSurface* displaySurface, SceGxmSyncObject* displayBufferSync);
int sceGxmDisplayQueueAddEntry(SceGxmSyncObject* oldBuffer, SceGxmSyncObject* newBuffer, const void* callbackData);
int sceGxmDisplayQueueFinish(void);
int sceGxmShaderPatcherCreate(const SceGxmShaderPatcherParams* params, SceGxmShaderPatcher** shaderPatcher);
int sceGxmShaderPatcherDestroy(SceGxmShaderPatcher* shaderPatcher);
int sceGxmShaderPatcherRegisterProgram(SceGxmShaderPatcher* shaderPatcher, const SceGxmProgram* programHeader, SceGxmShaderPatcherId* programId);
const SceGxmProgram* sceGxmShaderPatcherGetProgramFromId(SceGxmShaderPatcherId programId);
int sceGxmShaderPatcherCreateVertexProgram(SceGxmShaderPatcher* shaderPatcher, SceGxmShaderPatcherId programId, const SceGxmVertexAttribute* attributes, SceUInt32 attributeCount, const SceGxmVertexStream* streams, SceUInt32 streamCount, SceGxmVertexProgram** vertexProgram);
int sceGxmShaderPatcherCreateFragmentProgram(SceGxmShaderPatcher* shaderPatcher, SceGxmShaderPatcherId programId, SceGxmOutputRegisterFormat outputFormat, SceGxmMultisampleMode multisampleMode, const SceGxmBlendInfo* blendInfo, const SceGxmProgram* vertexProgram, SceGxmFragmentProgram** fragmentProgram);
int sceGxmProgramCheck(const SceGxmProgram* program);
SceUInt32 sceGxmProgramGetDefaultUniformBufferSize(const SceGxmProgram* program);
SceUInt32 sceGxmProgramGetParameterCount(const SceGxmProgram* program);
const SceGxmProgramParameter* sceGxmProgramGetParameter(const SceGxmProgram* program, SceUInt32 index);
const char* sceGxmProgramParameterGetName(const SceGxmProgramParameter* parameter);
SceGxmParameterCategory sceGxmProgramParameterGetCategory(const SceGxmProgramParameter* parameter);
SceGxmParameterType sceGxmProgramParameterGetType(const SceGxmProgramParameter* parameter);
SceUInt32 sceGxmProgramParameterGetResourceIndex(const SceGxmProgramParameter* parameter);
SceUInt32 sceGxmProgramParameterGetContainerIndex(const SceGxmProgramParameter* parameter);
SceUInt32 sceGxmProgramParameterGetArraySize(const SceGxmProgramParameter* parameter);
int sceGxmReserveVertexDefaultUniformBuffer(SceGxmContext* context, void** uniformBuffer);
int sceGxmReserveFragmentDefaultUniformBuffer(SceGxmContext* context, void** uniformBuffer);
void sceGxmSetVertexProgram(SceGxmContext* context, const SceGxmVertexProgram* vertexProgram);
void sceGxmSetFragmentProgram(SceGxmContext* context, const SceGxmFragmentProgram* fragmentProgram);
int sceGxmSetVertexStream(SceGxmContext* context, SceUInt32 streamIndex, const void* streamData);
int sceGxmSetFragmentTexture(SceGxmContext* context, SceUInt32 textureIndex, const SceGxmTexture* texture);
void sceGxmSetCullMode(SceGxmContext* context, SceGxmCullMode cull);
void sceGxmSetFrontDepthFunc(SceGxmContext* context, SceGxmDepthFunc depthFunc);
typedef enum SceGxmPolygonMode { SCE_GXM_POLYGON_MODE_TRIANGLE_FILL = 0x00000000u, SCE_GXM_POLYGON_MODE_LINE = 0x00008000u, SCE_GXM_POLYGON_MODE_POINT_01UV = 0x00020000u } SceGxmPolygonMode;
void sceGxmSetFrontPolygonMode(SceGxmContext* context, SceGxmPolygonMode mode);
void sceGxmSetBackPolygonMode(SceGxmContext* context, SceGxmPolygonMode mode);
void sceGxmSetFrontPointLineWidth(SceGxmContext* context, unsigned int width);
void sceGxmSetBackPointLineWidth(SceGxmContext* context, unsigned int width);
void sceGxmSetBackDepthFunc(SceGxmContext* context, SceGxmDepthFunc depthFunc);
void sceGxmSetFrontDepthWriteEnable(SceGxmContext* context, SceGxmDepthWriteMode enable);
void sceGxmSetBackDepthWriteEnable(SceGxmContext* context, SceGxmDepthWriteMode enable);
void sceGxmSetViewportEnable(SceGxmContext* context, SceGxmViewportMode enable);
void sceGxmSetViewport(SceGxmContext* context, float xOffset, float xScale, float yOffset, float yScale, float zOffset, float zScale);
void sceGxmSetRegionClip(SceGxmContext* context, SceGxmRegionClipMode mode, SceUInt32 xMin, SceUInt32 yMin, SceUInt32 xMax, SceUInt32 yMax);
void sceGxmSetFrontStencilFunc(SceGxmContext* context, SceGxmStencilFunc func, SceGxmStencilOp stencilFail, SceGxmStencilOp depthFail, SceGxmStencilOp depthPass, unsigned char compareMask, unsigned char writeMask);
void sceGxmSetBackStencilFunc(SceGxmContext* context, SceGxmStencilFunc func, SceGxmStencilOp stencilFail, SceGxmStencilOp depthFail, SceGxmStencilOp depthPass, unsigned char compareMask, unsigned char writeMask);
int sceGxmShaderPatcherCreateMaskUpdateFragmentProgram(SceGxmShaderPatcher* shaderPatcher, SceGxmFragmentProgram** fragmentProgram);
typedef struct SceGxmPrecomputedDraw { unsigned int data[11]; } SceGxmPrecomputedDraw;
unsigned int sceGxmGetPrecomputedDrawSize(const SceGxmVertexProgram* vertexProgram);
int sceGxmPrecomputedDrawInit(SceGxmPrecomputedDraw* precomputedDraw, const SceGxmVertexProgram* vertexProgram, void* memBlock);
int sceGxmPrecomputedDrawSetAllVertexStreams(SceGxmPrecomputedDraw* precomputedDraw, const void* const* streamDataArray);
void sceGxmPrecomputedDrawSetParams(SceGxmPrecomputedDraw* precomputedDraw, SceGxmPrimitiveType primType, SceGxmIndexFormat indexType, const void* indexData, unsigned int indexCount);
int sceGxmDrawPrecomputed(SceGxmContext* context, const SceGxmPrecomputedDraw* precomputedDraw);
int sceGxmDraw(SceGxmContext* context, SceGxmPrimitiveType primType, SceGxmIndexFormat indexType, const void* indexData, SceUInt32 indexCount);
int sceGxmTextureInitLinear(SceGxmTexture* texture, const void* data, SceGxmTextureFormat texFormat, SceUInt32 width, SceUInt32 height, SceUInt32 mipCount);
int sceGxmTextureInitSwizzled(SceGxmTexture* texture, const void* data, SceGxmTextureFormat texFormat, SceUInt32 width, SceUInt32 height, SceUInt32 mipCount);
int sceGxmTextureSetUAddrMode(SceGxmTexture* texture, SceGxmTextureAddrMode addrMode);
int sceGxmTextureSetVAddrMode(SceGxmTexture* texture, SceGxmTextureAddrMode addrMode);
int sceGxmTextureSetMinFilter(SceGxmTexture* texture, SceGxmTextureFilter minFilter);
int sceGxmTextureSetMagFilter(SceGxmTexture* texture, SceGxmTextureFilter magFilter);
int sceGxmTextureSetMipFilter(SceGxmTexture* texture, SceGxmTextureMipFilter mipFilter);
#ifdef __cplusplus
}
#endif

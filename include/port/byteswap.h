#ifndef PORT_BYTESWAP_H_
#define PORT_BYTESWAP_H_

/*
 * Byte-swapping library of the native (little-endian) Mario Party 5 port.
 * Adapted from Party Board's include/port/byteswap.h (Mario Party 4 PC port, CC0) to MP5's structs.
 * Implementation: port/runtime/byteswap.cpp
 *
 * Model: game data files (HSF models, ANM sprites, ...) are big endian and are converted once at
 * load time. Every "xxx32b" struct below is the 32-bit big-endian FILE layout of the matching game
 * struct (pointers are 32-bit offsets/indices). The byteswap_xxx(src, dest) functions swap the file
 * struct `src` and write the native struct `dest`; pointer fields of dest hold the (zero-extended)
 * file offset/index until the loader relocates them. This design is also correct on 64-bit hosts;
 * the Vita and the -m32 host test build are 32-bit, where sizeof(Xxx32b) == sizeof(XXX)
 * (checked by static_asserts in byteswap.cpp).
 *
 * The src structs are NOT modified (they are copied first), so converting the same file data twice
 * is harmless for the struct tables. Data arrays that are swapped in place in the file buffer
 * (vertex data, float key data, ...) must still only be swapped once.
 *
 * ---------------------------------------------------------------------------------------------
 * EXPORTED FUNCTIONS (all extern "C", all usable from C)
 *
 * Scalars / vectors, swapped in place:
 *   byteswap_clear_visited_ptrs()
 *   byteswap_u16 byteswap_s16 byteswap_u32 byteswap_s32 byteswap_s64 byteswap_u64 byteswap_float
 *   byteswap_vec(Vec*) byteswap_vec2f(HuVec2f*) byteswap_hsfvec3f(HuVecF*) byteswap_hsfvec2f(HuVec2f*)
 *   byteswap_u16_array(u16*, n) byteswap_s16_array(s16*, n) byteswap_u32_array(u32*, n)
 *   byteswap_s32_array(s32*, n) byteswap_float_array(float*, n)
 *
 * Sprites / ANM (sprman.c: HuSprAnimRead):
 *   byteswap_animdata(void *src, ANIMDATA *dest)   src = file AnimData32b
 *   byteswap_animbankdata(AnimBankData32b*, ANIMBANK*)  byteswap_animpatdata(AnimPatData32b*, ANIMPAT*)
 *   byteswap_animbmpdata(AnimBmpData32b*, ANIMBMP*)
 *   byteswap_animframedata(ANIMFRAME*)  byteswap_animlayerdata(ANIMLAYER*)   (in place)
 *
 * HSF models (hsfload.c):
 *   byteswap_hsfheader(HSFHEADER*) (in place)
 *   file32b -> native: byteswap_hsfcluster byteswap_hsfattribute byteswap_hsfmaterial byteswap_hsfbuffer
 *     byteswap_hsfmatrix byteswap_hsfmatrix_nodata byteswap_hsfpalette byteswap_hsfpart byteswap_hsfbitmap byteswap_hsfmapattr
 *     byteswap_hsfskeleton byteswap_hsfshape byteswap_hsfcenv byteswap_hsfcenv_dual
 *     byteswap_hsfcenv_multi byteswap_hsfobject byteswap_hsfbitmapkey byteswap_hsftrack
 *     byteswap_hsfmotion byteswap_hsfface              (each: (HsfXxx32b *src, HSFXXX *dest))
 *   in place: byteswap_hsfscene byteswap_hsfcenv_single byteswap_hsfcenv_dual_weight
 *     byteswap_hsfcenv_multi_weight
 *
 * Game work / save data (non-bitfield members only, see the warning at the declarations):
 *   byteswap_gwplayer(GWPLAYER*) byteswap_gwsystem(GWSYSTEM*) byteswap_gwcommon(GWCOMMON*)
 *   byteswap_gwdecascore(GWDECASCORE*) byteswap_gwsdmachine(GWSDMACHINE*) byteswap_gwsdpicture(GWSDPICTURE*)
 *   byteswap_gwsdcommon(GWSDCOMMON*) byteswap_gwsdbackup(GWSDBACKUP*) byteswap_gwsdbattle(GWSDBATTLE*)
 *   byteswap_gwcardcommon(GWCARDCOMMON*) byteswap_gwplayerconf(GWPLAYERCONF*)
 * ---------------------------------------------------------------------------------------------
 */

#include "dolphin.h"
#include "humath.h"
#include "game/animdata.h"
#include "game/hsfformat.h"
#include "game/gamework.h"

/* Party Board name for the 2-float vector (MP5 has HuVec2f only) */
#ifndef PORT_VEC2F_DEFINED
#define PORT_VEC2F_DEFINED
typedef HuVec2f Vec2f;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- ANM file structs (32-bit big-endian layout) ---- */

typedef struct AnimData32b {
    s16 bankNum;
    s16 patNum;
    s16 bmpNum;
    s16 useNum;

    u32 bank;
    u32 pat;
    u32 bmp;
} AnimData32b;

typedef struct AnimBankData32b {
    s16 timeNum;
    s16 unk;
    u32 frame;
} AnimBankData32b;

typedef struct AnimPatData32b {
    s16 layerNum;
    s16 centerX;
    s16 centerY;
    s16 sizeX;
    s16 sizeY;
    u32 layer;
} AnimPatData32b;

typedef struct AnimBmpData32b {
    u8 pixSize;
    u8 dataFmt;
    s16 palNum;
    s16 sizeX;
    s16 sizeY;
    u32 dataSize;
    u32 palData;
    u32 data;
} AnimBmpData32b;

/* ---- HSF file structs (32-bit big-endian layout) ---- */

typedef struct HsfCluster32b {
    u32 name[2];
    u32 targetName;
    u32 part;
    float index;
    float weight[32];
    u8 adjusted;
    u8 unk95;
    u16 type;
    u32 vertexNum;
    u32 vertex;
} HsfCluster32b;

typedef struct HsfAttribute32b {
    u32 name;
    u32 animWorkP;
    u8 unk8[4];
    float kColor;
    u8 unk10[4];
    float nbtTpLvl;
    u8 unk18[8];
    float unk20;
    u8 unk24[4];
    float scaleX;
    float scaleY;
    float transX;
    float transY;
    u8 unk38[44];
    u32 wrapS;
    u32 wrapT;
    u8 unk6C[12];
    u32 maxLod;
    u32 flag;
    u32 bitmap;
} HsfAttribute32b;

typedef struct HsfMaterial32b {
    u32 name;
    u8 unk4[4];
    u16 pass;
    u8 vtxMode;
    u8 litColor[3];
    u8 color[3];
    u8 shadowColor[3];
    float hiliteScale;
    float unk18;
    float invAlpha;
    float unk20[2];
    float refAlpha;
    float unk2C;
    u32 flags;
    u32 attrNum;
    u32 attr;
} HsfMaterial32b;

typedef struct HsfMapAttr32b {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    u32 data;
    u32 dataLen;
} HsfMapAttr32b;

typedef struct HsfBuffer32b {
    u32 name;
    s32 count;
    u32 data;
} HsfBuffer32b;

typedef struct HsfPalette32b {
    u32 name;
    s32 unk;
    u32 palSize;
    u32 data;
} HsfPalette32b;

typedef struct HsfBitmap32b {
    u32 name;
    u32 maxLod;
    u8 dataFmt;
    u8 pixSize;
    s16 sizeX;
    s16 sizeY;
    s16 palSize;
    GXColor tint;
    u32 palData;
    u32 unk;
    u32 data;
} HsfBitmap32b;

typedef struct HsfPart32b {
    u32 name;
    u32 num;
    u32 vertex;
} HsfPart32b;

typedef struct HsfSkeleton32b {
    u32 name;
    HSFTRANSFORM transform;
} HsfSkeleton32b;

typedef struct HsfShape32b {
    u32 name;
    union {
        u16 num16[2];
        u32 vertexNum;
    };
    u32 vertex;
} HsfShape32b;

typedef struct HsfCenvDual32b {
    u32 target1;
    u32 target2;
    u32 weightNum;
    u32 weight;
} HsfCenvDual32b;

typedef struct HsfCenvMulti32b {
    u32 weightNum;
    u16 pos;
    u16 posNum;
    u16 normal;
    u16 normalNum;
    u32 weight;
} HsfCenvMulti32b;

typedef struct HsfCenv32b {
    u32 name;
    u32 singleData;
    u32 dualData;
    u32 multiData;
    u32 singleCount;
    u32 dualCount;
    u32 multiCount;
    u32 vtxCount;
    u32 copyCount;
} HsfCenv32b;

typedef struct HsfObjectData32b {
    u32 parent;
    u32 childNum;
    u32 child;
    HSFTRANSFORM base;
    HSFTRANSFORM curr;
    union {
        struct {
            HuVecF min;
            HuVecF max;
            float baseMorph;
            float morphWeight[33];
        } mesh;
        u32 replica;
    };

    u32 face;
    u32 vertex;
    u32 normal;
    u32 color;
    u32 st;
    u32 material;
    u32 attribute;
    u8 writeNum;
    u8 unk121;
    u8 shapeType;
    u8 matPass;
    u32 shapeNum;
    u32 shape;
    u32 clusterNum;
    u32 cluster;
    u32 cenvNum;
    u32 cenv;
    u32 vtxtop;
    u32 normtop;
} HsfObjectData32b;

typedef struct HsfObject32b {
    u32 name;
    u32 type;
    u32 constData;
    u32 flags;
    union {
        HsfObjectData32b data;
        HSFCAMERA camera;
        HSFLIGHT light;
    };
} HsfObject32b;

typedef struct HsfTrack32b {
    u8 type;
    u8 start;
    union {
        u16 target;
        s16 cluster;
    };
    union {
        s32 clusterWeight;
        struct {
            union {
                s16 attrIdx;
                u16 index;
            };
            union {
                u16 channel;
                s16 morphWeight;
            };
        };
    };
    u16 curveType;
    u16 numKeyframes;
    union {
        float value;
        u32 data;
    };
} HsfTrack32b;

typedef struct HsfMotion32b {
    u32 name;
    s32 numTracks;
    u32 track;
    float maxTime;
} HsfMotion32b;

typedef struct HsfBitmapKey32b {
    float time;
    u32 data;
} HsfBitmapKey32b;

typedef struct HsfFace32b {
    union {
        s16 type;
        u16 typeSrc;
    };
    s16 mat;
    union {
        struct {
            HSFFACEINDEX index[3];
            u32 count;
            u32 data;
        } strip;
        HSFFACEINDEX index[4];
    };
    float nbt[3];
} HsfFace32b;

typedef struct HsfMatrix32b {
    u32 base_idx;
    u32 count;
    u32 data;
} HsfMatrix32b;

/* ---- scalars / vectors (in place) ---- */

void byteswap_clear_visited_ptrs(void);
void byteswap_u16(u16 *src);
void byteswap_s16(s16 *src);
void byteswap_u32(u32 *src);
void byteswap_s32(s32 *src);
void byteswap_u64(u64 *src);
void byteswap_s64(s64 *src);
void byteswap_float(float *src);
void byteswap_vec(Vec *src);
void byteswap_vec2f(HuVec2f *src);
void byteswap_hsfvec3f(HuVecF *src);
void byteswap_hsfvec2f(HuVec2f *src);
void byteswap_u16_array(u16 *src, s32 count);
void byteswap_s16_array(s16 *src, s32 count);
void byteswap_u32_array(u32 *src, s32 count);
void byteswap_s32_array(s32 *src, s32 count);
void byteswap_float_array(float *src, s32 count);

/* ---- sprites ---- */

void byteswap_animdata(void *src, ANIMDATA *dest);
void byteswap_animbankdata(AnimBankData32b *src, ANIMBANK *dest);
void byteswap_animpatdata(AnimPatData32b *src, ANIMPAT *dest);
void byteswap_animbmpdata(AnimBmpData32b *src, ANIMBMP *dest);
void byteswap_animframedata(ANIMFRAME *src);
void byteswap_animlayerdata(ANIMLAYER *src);

/* ---- HSF ---- */

void byteswap_hsfheader(HSFHEADER *src);
void byteswap_hsfcluster(HsfCluster32b *src, HSFCLUSTER *dest);
void byteswap_hsfattribute(HsfAttribute32b *src, HSFATTRIBUTE *dest);
void byteswap_hsfmaterial(HsfMaterial32b *src, HSFMATERIAL *dest);
void byteswap_hsfscene(HSFSCENE *src);
void byteswap_hsfbuffer(HsfBuffer32b *src, HSFBUFFER *dest);
void byteswap_hsfmatrix(HsfMatrix32b *src, HSFMATRIX *dest);
void byteswap_hsfmatrix_nodata(HsfMatrix32b *src, HSFMATRIX *dest); /* header only, data not swapped */
void byteswap_hsfpalette(HsfPalette32b *src, HSFPALETTE *dest);
void byteswap_hsfpart(HsfPart32b *src, HSFPART *dest);
void byteswap_hsfbitmap(HsfBitmap32b *src, HSFBITMAP *dest);
void byteswap_hsfmapattr(HsfMapAttr32b *src, HSFMAPATTR *dest);
void byteswap_hsfskeleton(HsfSkeleton32b *src, HSFSKELETON *dest);
void byteswap_hsfshape(HsfShape32b *src, HSFSHAPE *dest);
void byteswap_hsfcenv_single(HSFCENVSINGLE *src);
void byteswap_hsfcenv_dual_weight(HSFCENVDUALWEIGHT *src);
void byteswap_hsfcenv_dual(HsfCenvDual32b *src, HSFCENVDUAL *dest);
void byteswap_hsfcenv_multi_weight(HSFCENVMULTIWEIGHT *src);
void byteswap_hsfcenv_multi(HsfCenvMulti32b *src, HSFCENVMULTI *dest);
void byteswap_hsfcenv(HsfCenv32b *src, HSFCENV *dest);
void byteswap_hsfobject(HsfObject32b *src, HSFOBJECT *dest);
void byteswap_hsfbitmapkey(HsfBitmapKey32b *src, HSFBITMAPKEY *dest);
void byteswap_hsftrack(HsfTrack32b *src, HSFTRACK *dest);
void byteswap_hsfmotion(HsfMotion32b *src, HSFMOTION *dest);
void byteswap_hsfface(HsfFace32b *src, HSFFACE *dest);

/* ---- game work / save data ----
 * WARNING: only the plain multi-byte members are swapped. GWPLAYER, GWSYSTEM, GWCOMMON and
 * GWSDCOMMON contain bitfields; MWCC (big endian, MSB-first, whole-unit storage) and GCC
 * (little endian, LSB-first) lay them out differently, so a raw struct image from a GameCube save
 * cannot simply be swapped in place. The save/load code (saveload.c) must serialize the bitfields
 * explicitly (TODO: saveload worker). These functions are for the non-bitfield data. */

void byteswap_gwplayerconf(GWPLAYERCONF *src);
void byteswap_gwplayer(GWPLAYER *src);
void byteswap_gwsystem(GWSYSTEM *src);
void byteswap_gwcommon(GWCOMMON *src);
void byteswap_gwdecascore(GWDECASCORE *src);
void byteswap_gwsdmachine(GWSDMACHINE *src);
void byteswap_gwsdpicture(GWSDPICTURE *src);
void byteswap_gwsdcommon(GWSDCOMMON *src);
void byteswap_gwsdbackup(GWSDBACKUP *src);
void byteswap_gwsdbattle(GWSDBATTLE *src);
void byteswap_gwcardcommon(GWCARDCOMMON *src);

#ifdef __cplusplus
}
#endif

#endif

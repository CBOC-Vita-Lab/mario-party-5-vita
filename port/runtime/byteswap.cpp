/*
 * Byte-swapping library of the native (little-endian) Mario Party 5 port.
 * Adapted from Party Board's src/port/byteswap.cpp (Mario Party 4 PC port, CC0) to MP5's structs.
 * See include/port/byteswap.h for the model and the list of exported functions.
 */
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "port/byteswap.h"

/* On 32-bit targets (Vita, -m32 host build) the file structs must have the size of the game structs. */
#define CHECK_SIZE(a, b) static_assert(sizeof(void *) != 4 || sizeof(a) == sizeof(b), #a " size mismatch")
CHECK_SIZE(AnimBankData32b, ANIMBANK);
CHECK_SIZE(AnimPatData32b, ANIMPAT);
CHECK_SIZE(HsfCluster32b, HSFCLUSTER);
CHECK_SIZE(HsfAttribute32b, HSFATTRIBUTE);
CHECK_SIZE(HsfMaterial32b, HSFMATERIAL);
CHECK_SIZE(HsfMapAttr32b, HSFMAPATTR);
CHECK_SIZE(HsfBuffer32b, HSFBUFFER);
CHECK_SIZE(HsfPalette32b, HSFPALETTE);
CHECK_SIZE(HsfBitmap32b, HSFBITMAP);
CHECK_SIZE(HsfPart32b, HSFPART);
CHECK_SIZE(HsfSkeleton32b, HSFSKELETON);
CHECK_SIZE(HsfShape32b, HSFSHAPE);
CHECK_SIZE(HsfCenvDual32b, HSFCENVDUAL);
CHECK_SIZE(HsfCenvMulti32b, HSFCENVMULTI);
CHECK_SIZE(HsfCenv32b, HSFCENV);
CHECK_SIZE(HsfObjectData32b, HSFMESH);
CHECK_SIZE(HsfObject32b, HSFOBJECT);
/* HSFTRACK has an extra dataTop member under BYTESWAPPING, the file track is 16 bytes */
static_assert(sizeof(HsfTrack32b) == 16, "HsfTrack32b is 16 bytes in the file");
CHECK_SIZE(HsfMotion32b, HSFMOTION);
CHECK_SIZE(HsfBitmapKey32b, HSFBITMAPKEY);
CHECK_SIZE(HsfFace32b, HSFFACE);
CHECK_SIZE(HsfMatrix32b, HSFMATRIX);
static_assert(sizeof(AnimData32b) == 0x14, "AnimData32b is 0x14 bytes in the file");
static_assert(sizeof(AnimBmpData32b) == 0x14, "AnimBmpData32b is 0x14 bytes in the file");
static_assert(sizeof(HsfObjectData32b) + 16 == sizeof(HsfObject32b), "object header");

/* ------------------------------------------------------------------------------------------ */
/* primitives                                                                                  */
/* ------------------------------------------------------------------------------------------ */

static inline u16 bs16(u16 v)
{
    return (u16)((v << 8) | (v >> 8));
}

static inline u32 bs32(u32 v)
{
    return ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) | ((v & 0x00FF0000u) >> 8) | ((v & 0xFF000000u) >> 24);
}

static inline u64 bs64(u64 v)
{
    return ((u64)bs32((u32)v) << 32) | bs32((u32)(v >> 32));
}

static inline void sw(s16 &v) { v = (s16)bs16((u16)v); }
static inline void sw(u16 &v) { v = bs16(v); }
static inline void sw(s32 &v) { v = (s32)bs32((u32)v); }
static inline void sw(u32 &v) { v = bs32(v); }
static inline void sw(s64 &v) { v = (s64)bs64((u64)v); }
static inline void sw(u64 &v) { v = bs64(v); }
static inline void sw(float &v)
{
    u32 t;
    memcpy(&t, &v, sizeof(t));
    t = bs32(t);
    memcpy(&v, &t, sizeof(t));
}
static inline void sw(Vec &v)
{
    sw(v.x);
    sw(v.y);
    sw(v.z);
}
static inline void sw(HuVec2f &v)
{
    sw(v.x);
    sw(v.y);
}
static inline void sw(HSFTRANSFORM &t)
{
    sw(t.pos);
    sw(t.rot);
    sw(t.scale);
}
template <typename T> static inline void sw_array(T *v, int count)
{
    for (int i = 0; i < count; i++) {
        sw(v[i]);
    }
}

/* file offset / index (already swapped to host order) -> pointer-sized value stored in a pointer field */
template <typename T> static inline T *P(u32 v)
{
    return reinterpret_cast<T *>(static_cast<uintptr_t>(v));
}

/* ------------------------------------------------------------------------------------------ */
/* scalars                                                                                     */
/* ------------------------------------------------------------------------------------------ */

extern "C" {

void byteswap_clear_visited_ptrs(void)
{
    /* Party Board kept a set of already swapped pointers here; the MP5 loader guards its in-place
       swaps itself (see hsfload.c), so there is nothing to clear. Kept for API compatibility. */
}

void byteswap_u16(u16 *src) { sw(*src); }
void byteswap_s16(s16 *src) { sw(*src); }
void byteswap_u32(u32 *src) { sw(*src); }
void byteswap_s32(s32 *src) { sw(*src); }
void byteswap_u64(u64 *src) { sw(*src); }
void byteswap_s64(s64 *src) { sw(*src); }
void byteswap_float(float *src) { sw(*src); }
void byteswap_vec(Vec *src) { sw(*src); }
void byteswap_vec2f(HuVec2f *src) { sw(*src); }
void byteswap_hsfvec3f(HuVecF *src) { sw(*src); }
void byteswap_hsfvec2f(HuVec2f *src) { sw(*src); }
void byteswap_u16_array(u16 *src, s32 count) { sw_array(src, count); }
void byteswap_s16_array(s16 *src, s32 count) { sw_array(src, count); }
void byteswap_u32_array(u32 *src, s32 count) { sw_array(src, count); }
void byteswap_s32_array(s32 *src, s32 count) { sw_array(src, count); }
void byteswap_float_array(float *src, s32 count) { sw_array(src, count); }

/* ------------------------------------------------------------------------------------------ */
/* sprites (ANM)                                                                               */
/* ------------------------------------------------------------------------------------------ */

void byteswap_animdata(void *src, ANIMDATA *dest)
{
    AnimData32b o;
    memcpy(&o, src, sizeof(o));
    sw(o.bankNum);
    sw(o.patNum);
    sw(o.bmpNum);
    sw(o.useNum);
    sw(o.bank);
    sw(o.pat);
    sw(o.bmp);

    dest->bankNum = o.bankNum;
    dest->patNum = o.patNum;
    dest->bmpNum = o.bmpNum;
    dest->useNum = o.useNum;
    dest->bank = P<ANIMBANK>(o.bank);
    dest->pat = P<ANIMPAT>(o.pat);
    dest->bmp = P<ANIMBMP>(o.bmp);
}

void byteswap_animbankdata(AnimBankData32b *src, ANIMBANK *dest)
{
    AnimBankData32b o = *src;
    sw(o.timeNum);
    sw(o.unk);
    sw(o.frame);

    dest->timeNum = o.timeNum;
    dest->unk = o.unk;
    dest->frame = P<ANIMFRAME>(o.frame);
}

void byteswap_animpatdata(AnimPatData32b *src, ANIMPAT *dest)
{
    AnimPatData32b o = *src;
    sw(o.layerNum);
    sw(o.centerX);
    sw(o.centerY);
    sw(o.sizeX);
    sw(o.sizeY);
    sw(o.layer);

    dest->layerNum = o.layerNum;
    dest->centerX = o.centerX;
    dest->centerY = o.centerY;
    dest->sizeX = o.sizeX;
    dest->sizeY = o.sizeY;
    dest->layer = P<ANIMLAYER>(o.layer);
}

void byteswap_animbmpdata(AnimBmpData32b *src, ANIMBMP *dest)
{
    AnimBmpData32b o = *src;
    sw(o.palNum);
    sw(o.sizeX);
    sw(o.sizeY);
    sw(o.dataSize);
    sw(o.palData);
    sw(o.data);

    dest->pixSize = o.pixSize;
    dest->dataFmt = o.dataFmt;
    dest->palNum = o.palNum;
    dest->sizeX = o.sizeX;
    dest->sizeY = o.sizeY;
    dest->dataSize = o.dataSize;
    dest->palData = P<void>(o.palData);
    dest->data = P<void>(o.data);
}

void byteswap_animframedata(ANIMFRAME *src)
{
    sw(src->pat);
    sw(src->time);
    sw(src->shiftX);
    sw(src->shiftY);
    sw(src->flip);
    sw(src->pad);
}

void byteswap_animlayerdata(ANIMLAYER *src)
{
    sw(src->bmpNo);
    sw(src->startX);
    sw(src->startY);
    sw(src->sizeX);
    sw(src->sizeY);
    sw(src->shiftX);
    sw(src->shiftY);
    sw_array(src->vtx, (int)(sizeof(src->vtx) / sizeof(src->vtx[0])));
}

/* ------------------------------------------------------------------------------------------ */
/* HSF                                                                                         */
/* ------------------------------------------------------------------------------------------ */

void byteswap_hsfheader(HSFHEADER *src)
{
    HSFSECTION *sec = &src->scene;
    int n = (int)((sizeof(HSFHEADER) - sizeof(src->magic)) / sizeof(HSFSECTION));
    for (int i = 0; i < n; i++) {
        sw(sec[i].ofs);
        sw(sec[i].num);
    }
}

void byteswap_hsfcluster(HsfCluster32b *src, HSFCLUSTER *dest)
{
    HsfCluster32b o = *src;
    sw_array(o.name, 2);
    sw(o.targetName);
    sw(o.part);
    sw(o.index);
    sw_array(o.weight, 32);
    sw(o.type);
    sw(o.vertexNum);
    sw(o.vertex);

    dest->name[0] = P<char>(o.name[0]);
    dest->name[1] = P<char>(o.name[1]);
    dest->targetName = P<char>(o.targetName);
    dest->part = P<HSFPART>(o.part);
    dest->index = o.index;
    memcpy(dest->weight, o.weight, sizeof(dest->weight));
    dest->adjusted = o.adjusted;
    dest->unk95 = o.unk95;
    dest->type = o.type;
    dest->vertexNum = o.vertexNum;
    dest->vertex = P<HSFBUFFER *>(o.vertex);
}

void byteswap_hsfattribute(HsfAttribute32b *src, HSFATTRIBUTE *dest)
{
    HsfAttribute32b o = *src;
    sw(o.name);
    sw(o.animWorkP);
    sw(o.kColor);
    sw(o.nbtTpLvl);
    sw(o.unk20);
    sw(o.scaleX);
    sw(o.scaleY);
    sw(o.transX);
    sw(o.transY);
    sw(o.wrapS);
    sw(o.wrapT);
    sw(o.maxLod);
    sw(o.flag);
    sw(o.bitmap);

    dest->name = P<char>(o.name);
    dest->animWorkP = P<void>(o.animWorkP);
    memcpy(dest->unk8, o.unk8, sizeof(dest->unk8));
    dest->kColor = o.kColor;
    memcpy(dest->unk10, o.unk10, sizeof(dest->unk10));
    dest->nbtTpLvl = o.nbtTpLvl;
    memcpy(dest->unk18, o.unk18, sizeof(dest->unk18));
    dest->unk20 = o.unk20;
    memcpy(dest->unk24, o.unk24, sizeof(dest->unk24));
    dest->scale.x = o.scaleX;
    dest->scale.y = o.scaleY;
    dest->trans.x = o.transX;
    dest->trans.y = o.transY;
    memcpy(dest->unk38, o.unk38, sizeof(dest->unk38));
    dest->wrapS = o.wrapS;
    dest->wrapT = o.wrapT;
    memcpy(dest->unk6C, o.unk6C, sizeof(dest->unk6C));
    dest->maxLod = o.maxLod;
    dest->flag = o.flag;
    dest->bitmap = P<HSFBITMAP>(o.bitmap);
}

void byteswap_hsfmaterial(HsfMaterial32b *src, HSFMATERIAL *dest)
{
    HsfMaterial32b o = *src;
    sw(o.name);
    sw(o.pass);
    sw(o.hiliteScale);
    sw(o.unk18);
    sw(o.invAlpha);
    sw_array(o.unk20, 2);
    sw(o.refAlpha);
    sw(o.unk2C);
    sw(o.flags);
    sw(o.attrNum);
    sw(o.attr);

    dest->name = P<char>(o.name);
    memcpy(dest->unk4, o.unk4, sizeof(dest->unk4));
    dest->pass = o.pass;
    dest->vtxMode = o.vtxMode;
    memcpy(dest->litColor, o.litColor, sizeof(dest->litColor));
    memcpy(dest->color, o.color, sizeof(dest->color));
    memcpy(dest->shadowColor, o.shadowColor, sizeof(dest->shadowColor));
    dest->hiliteScale = o.hiliteScale;
    dest->unk18 = o.unk18;
    dest->invAlpha = o.invAlpha;
    dest->unk20[0] = o.unk20[0];
    dest->unk20[1] = o.unk20[1];
    dest->refAlpha = o.refAlpha;
    dest->unk2C = o.unk2C;
    dest->flags = o.flags;
    dest->attrNum = o.attrNum;
    dest->attr = reinterpret_cast<decltype(dest->attr)>(static_cast<uintptr_t>(o.attr));
}

void byteswap_hsfscene(HSFSCENE *src)
{
    /* The first word of the MP5 file entry is a byte colour (4c4c4c00, ffffff00 ...), not an enum as the
       field name fogType suggests (nothing reads it): left unswapped. fogColor (last word) is bytes too. */
    sw(src->fogStart);
    sw(src->fogEnd);
}

void byteswap_hsfbuffer(HsfBuffer32b *src, HSFBUFFER *dest)
{
    HsfBuffer32b o = *src;
    sw(o.name);
    sw(o.count);
    sw(o.data);

    dest->name = P<char>(o.name);
    dest->count = o.count;
    dest->data = P<void>(o.data);
}

void byteswap_hsfmatrix_nodata(HsfMatrix32b *src, HSFMATRIX *dest)
{
    HsfMatrix32b o = *src;
    sw(o.base_idx);
    sw(o.count);

    dest->base_idx = o.base_idx;
    dest->count = o.count;
    dest->data = reinterpret_cast<Mtx *>(src + 1);
}

void byteswap_hsfmatrix(HsfMatrix32b *src, HSFMATRIX *dest)
{
    /* The matrix data follows the header in the file and is swapped in place (only call once per buffer). */
    byteswap_hsfmatrix_nodata(src, dest);
    u32 matrices = dest->base_idx + dest->count + dest->base_idx * dest->count;
    for (u32 i = 0; i < matrices; i++) {
        for (u32 j = 0; j < 3; j++) {
            sw_array(dest->data[i][j], 4);
        }
    }
}

void byteswap_hsfpalette(HsfPalette32b *src, HSFPALETTE *dest)
{
    HsfPalette32b o = *src;
    sw(o.name);
    sw(o.unk);
    sw(o.palSize);
    sw(o.data);

    dest->name = P<char>(o.name);
    dest->unk = o.unk;
    dest->palSize = o.palSize;
    dest->data = P<u16>(o.data);
}

void byteswap_hsfpart(HsfPart32b *src, HSFPART *dest)
{
    HsfPart32b o = *src;
    sw(o.name);
    sw(o.num);
    sw(o.vertex);

    dest->name = P<char>(o.name);
    dest->num = o.num;
    dest->vertex = P<u16>(o.vertex);
}

void byteswap_hsfbitmap(HsfBitmap32b *src, HSFBITMAP *dest)
{
    HsfBitmap32b o = *src;
    sw(o.name);
    sw(o.maxLod);
    sw(o.sizeX);
    sw(o.sizeY);
    sw(o.palSize);
    sw(o.palData);
    sw(o.unk);
    sw(o.data);

    dest->name = P<char>(o.name);
    dest->maxLod = o.maxLod;
    dest->dataFmt = o.dataFmt;
    dest->pixSize = o.pixSize;
    dest->sizeX = o.sizeX;
    dest->sizeY = o.sizeY;
    dest->palSize = o.palSize;
    dest->tint = o.tint;
    dest->palData = P<u16>(o.palData);
    dest->unk = o.unk;
    dest->data = P<void>(o.data);
}

void byteswap_hsfmapattr(HsfMapAttr32b *src, HSFMAPATTR *dest)
{
    HsfMapAttr32b o = *src;
    sw(o.minX);
    sw(o.minZ);
    sw(o.maxX);
    sw(o.maxZ);
    sw(o.data);
    sw(o.dataLen);

    dest->minX = o.minX;
    dest->minZ = o.minZ;
    dest->maxX = o.maxX;
    dest->maxZ = o.maxZ;
    dest->data = P<u16>(o.data);
    dest->dataLen = o.dataLen;
}

void byteswap_hsfskeleton(HsfSkeleton32b *src, HSFSKELETON *dest)
{
    HsfSkeleton32b o = *src;
    sw(o.name);
    sw(o.transform);

    dest->name = P<char>(o.name);
    dest->transform = o.transform;
}

void byteswap_hsfshape(HsfShape32b *src, HSFSHAPE *dest)
{
    HsfShape32b o = *src;
    sw(o.name);
    sw(o.num16[0]);
    sw(o.num16[1]);
    sw(o.vertex);

    dest->name = P<char>(o.name);
    dest->num16[0] = o.num16[0];
    dest->num16[1] = o.num16[1];
    dest->vertex = P<HSFBUFFER *>(o.vertex);
}

void byteswap_hsfcenv_single(HSFCENVSINGLE *src)
{
    sw(src->target);
    sw(src->pos);
    sw(src->posNum);
    sw(src->normal);
    sw(src->normalNum);
}

void byteswap_hsfcenv_dual_weight(HSFCENVDUALWEIGHT *src)
{
    sw(src->weight);
    sw(src->pos);
    sw(src->posNum);
    sw(src->normal);
    sw(src->normalNum);
}

void byteswap_hsfcenv_dual(HsfCenvDual32b *src, HSFCENVDUAL *dest)
{
    HsfCenvDual32b o = *src;
    sw(o.target1);
    sw(o.target2);
    sw(o.weightNum);
    sw(o.weight);

    dest->target1 = o.target1;
    dest->target2 = o.target2;
    dest->weightNum = o.weightNum;
    dest->weight = P<HSFCENVDUALWEIGHT>(o.weight);
}

void byteswap_hsfcenv_multi_weight(HSFCENVMULTIWEIGHT *src)
{
    sw(src->target);
    sw(src->value);
}

void byteswap_hsfcenv_multi(HsfCenvMulti32b *src, HSFCENVMULTI *dest)
{
    HsfCenvMulti32b o = *src;
    sw(o.weightNum);
    sw(o.pos);
    sw(o.posNum);
    sw(o.normal);
    sw(o.normalNum);
    sw(o.weight);

    dest->weightNum = o.weightNum;
    dest->pos = o.pos;
    dest->posNum = o.posNum;
    dest->normal = o.normal;
    dest->normalNum = o.normalNum;
    dest->weight = P<HSFCENVMULTIWEIGHT>(o.weight);
}

void byteswap_hsfcenv(HsfCenv32b *src, HSFCENV *dest)
{
    HsfCenv32b o = *src;
    sw(o.name);
    sw(o.singleData);
    sw(o.dualData);
    sw(o.multiData);
    sw(o.singleCount);
    sw(o.dualCount);
    sw(o.multiCount);
    sw(o.vtxCount);
    sw(o.copyCount);

    dest->name = P<char>(o.name);
    dest->singleData = P<HSFCENVSINGLE>(o.singleData);
    dest->dualData = P<HSFCENVDUAL>(o.dualData);
    dest->multiData = P<HSFCENVMULTI>(o.multiData);
    dest->singleCount = o.singleCount;
    dest->dualCount = o.dualCount;
    dest->multiCount = o.multiCount;
    dest->vtxCount = o.vtxCount;
    dest->copyCount = o.copyCount;
}

static void swap_mesh(HsfObjectData32b &o, HSFMESH &dest, u32 type)
{
    sw(o.parent);
    sw(o.childNum);
    sw(o.child);
    sw(o.base);
    sw(o.curr);
    sw(o.face);
    sw(o.vertex);
    sw(o.normal);
    sw(o.color);
    sw(o.st);
    sw(o.material);
    sw(o.attribute);
    sw(o.shapeNum);
    sw(o.shape);
    sw(o.clusterNum);
    sw(o.cluster);
    sw(o.cenvNum);
    sw(o.cenv);
    sw(o.vtxtop);
    sw(o.normtop);

    dest.parent = P<HSFOBJECT>(o.parent);
    dest.childNum = o.childNum;
    dest.child = P<HSFOBJECT *>(o.child);
    dest.base = o.base;
    dest.curr = o.curr;
    dest.face = P<HSFBUFFER>(o.face);
    dest.vertex = P<HSFBUFFER>(o.vertex);
    dest.normal = P<HSFBUFFER>(o.normal);
    dest.color = P<HSFBUFFER>(o.color);
    dest.st = P<HSFBUFFER>(o.st);
    dest.material = P<HSFMATERIAL>(o.material);
    dest.attribute = P<HSFATTRIBUTE>(o.attribute);
    dest.writeNum = o.writeNum;
    dest.unk121 = o.unk121;
    dest.shapeType = o.shapeType;
    dest.matPass = o.matPass;
    dest.shapeNum = o.shapeNum;
    dest.shape = P<HSFBUFFER *>(o.shape);
    dest.clusterNum = o.clusterNum;
    dest.cluster = P<HSFCLUSTER *>(o.cluster);
    dest.cenvNum = o.cenvNum;
    dest.cenv = P<HSFCENV>(o.cenv);
    dest.vtxtop = P<HuVecF>(o.vtxtop);
    dest.normtop = P<HuVecF>(o.normtop);

    switch (type) {
        case HSF_OBJ_MESH:
            sw(o.mesh.min);
            sw(o.mesh.max);
            sw(o.mesh.baseMorph);
            sw_array(o.mesh.morphWeight, 33);

            dest.mesh.min = o.mesh.min;
            dest.mesh.max = o.mesh.max;
            dest.mesh.baseMorph = o.mesh.baseMorph;
            memcpy(dest.mesh.morphWeight, o.mesh.morphWeight, sizeof(dest.mesh.morphWeight));
            break;
        case HSF_OBJ_REPLICA:
            sw(o.replica);
            dest.replica = P<HSFOBJECT>(o.replica);
            break;
        default:
            break;
    }
}

void byteswap_hsfobject(HsfObject32b *src, HSFOBJECT *dest)
{
    HsfObject32b o = *src;
    sw(o.name);
    sw(o.type);
    sw(o.constData);
    sw(o.flags);

    memset(dest, 0, sizeof(*dest));
    dest->name = P<char>(o.name);
    dest->type = o.type;
    dest->constData = P<void>(o.constData);
    dest->flags = o.flags;

    switch (o.type) {
        case HSF_OBJ_CAMERA:
            sw(o.camera.target);
            sw(o.camera.pos);
            sw(o.camera.upRot);
            sw(o.camera.fov);
            sw(o.camera.near);
            sw(o.camera.far);
            memcpy(&dest->camera, &o.camera, sizeof(dest->camera));
            break;
        case HSF_OBJ_LIGHT:
            sw(o.light.pos);
            sw(o.light.target);
            sw(o.light.unk2C);
            sw(o.light.refDistance);
            sw(o.light.refBrightness);
            sw(o.light.cutoff);
            memcpy(&dest->light, &o.light, sizeof(dest->light));
            break;
        default:
            swap_mesh(o.data, dest->mesh, o.type);
            break;
    }
}

void byteswap_hsfbitmapkey(HsfBitmapKey32b *src, HSFBITMAPKEY *dest)
{
    HsfBitmapKey32b o = *src;
    sw(o.time);
    sw(o.data);

    dest->time = o.time;
    dest->data = P<HSFBITMAP>(o.data);
}

void byteswap_hsftrack(HsfTrack32b *src, HSFTRACK *dest)
{
    HsfTrack32b o = *src;
    sw(o.target);
    sw(o.curveType);
    sw(o.numKeyframes);

    memset(dest, 0, sizeof(*dest));
    dest->type = o.type;
    dest->start = o.start;
    dest->target = o.target;
    dest->curveType = o.curveType;
    dest->numKeyframes = o.numKeyframes;

    if (o.curveType == HSF_CURVE_CONST) {
        sw(o.value);
        dest->value = o.value;
    } else {
        sw(o.data);
        dest->data = P<void>(o.data);
    }

    if (o.type == HSF_TRACK_CLUSTER_WEIGHT) {
        sw(o.clusterWeight);
        dest->clusterWeight = o.clusterWeight;
    } else {
        sw(o.attrIdx);
        sw(o.channel);
        dest->attrIdx = o.attrIdx;
        dest->channel = o.channel;
    }
}

void byteswap_hsfmotion(HsfMotion32b *src, HSFMOTION *dest)
{
    HsfMotion32b o = *src;
    sw(o.name);
    sw(o.numTracks);
    sw(o.track);
    sw(o.maxTime);

    dest->name = P<char>(o.name);
    dest->numTracks = o.numTracks;
    dest->track = P<HSFTRACK>(o.track);
    dest->maxTime = o.maxTime;
}

void byteswap_hsfface(HsfFace32b *src, HSFFACE *dest)
{
    HsfFace32b o = *src;
    sw(o.type);
    sw(o.mat);
    sw_array(o.nbt, 3);

    memset(dest, 0, sizeof(*dest));
    dest->type = o.type;
    dest->mat = o.mat;
    for (int i = 0; i < 3; i++) {
        dest->nbt[i] = o.nbt[i];
    }

    if ((o.typeSrc & HSF_FACE_MASK) == HSF_FACE_TRISTRIP) {
        sw(o.strip.count);
        sw(o.strip.data);
        sw_array(&o.strip.index[0].vertex, 3 * 4);

        dest->strip.count = o.strip.count;
        dest->strip.data = P<HSFFACEINDEX>(o.strip.data);
        memcpy(dest->strip.index, o.strip.index, sizeof(dest->strip.index));
    } else {
        sw_array(&o.index[0].vertex, 4 * 4);
        memcpy(dest->index, o.index, sizeof(dest->index));
    }
}

/* ------------------------------------------------------------------------------------------ */
/* game work / save data (plain members only, see byteswap.h)                                   */
/* ------------------------------------------------------------------------------------------ */

void byteswap_gwplayerconf(GWPLAYERCONF *src)
{
    sw(src->charNo);
    sw(src->padNo);
    sw(src->dif);
    sw(src->grp);
    sw(src->type);
}

void byteswap_gwplayer(GWPLAYER *src)
{
    /* bitfield words (dif..playerNo, color..grpBackup) are NOT handled, see byteswap.h */
    sw(src->masuId);
    sw(src->masuIdPrev);
    sw(src->masuIdNext);
    sw(src->capsuleUse);
    sw(src->coin);
    sw(src->coinTotalMg);
    sw(src->coinTotal);
    sw(src->coinMax);
    sw(src->coinBattle);
    sw(src->mgCoin);
    sw(src->mgCoinBonus);
    sw(src->mgScore);
    sw(src->star);
    sw(src->starMax);
    sw_array(src->starStat, GW_STAT_LEN);
    sw_array(src->coinStat, GW_STAT_LEN);
}

void byteswap_gwsystem(GWSYSTEM *src)
{
    /* bitfields (partyF, teamF, bonusStarF..saveMode, starPos/boardNo, mgEvent) are NOT handled */
    sw(src->saiMasuId);
    sw_array(src->mbSaveWork, 8);
    sw(src->mgNo);
    sw(src->subGameNo);
    sw(src->bankCoin);
    sw_array(src->masuCapsule, 256);
}

void byteswap_gwdecascore(GWDECASCORE *src)
{
    sw_array(src->mgScore, 10);
    sw(src->finalScore);
}

void byteswap_gwcommon(GWCOMMON *src)
{
    /* bitfield bytes (storyContinue .. partySaveMode) are NOT handled */
    sw(src->unk4);
    sw(src->totalStar);
    sw(src->time);
    sw_array(src->mgUnlock, 4);
    sw_array(src->mgRecord, 12);
    sw_array(&src->charPlayNum[0][0], 100);
    sw_array(src->playNum, 10);
    sw_array(&src->boardMaxStar[0][0], 100);
    sw_array(&src->boardMaxCoin[0][0], 100);
    sw_array(src->storyPlayNum, 10);
    sw_array(&src->charStoryPlayNum[0][0], 100);
    sw_array(src->sdPoint, 4);
    sw(src->sdVsPlayCnt);
    sw_array(&src->sdVsWinCnt[0][0], 6);
    for (int i = 0; i < 10; i++) {
        byteswap_gwdecascore(&src->decaScore[i]);
    }
    sw_array(src->decaHighScore, 10);
}

void byteswap_gwsdmachine(GWSDMACHINE *src)
{
    (void)src; /* all members are bytes */
}

void byteswap_gwsdpicture(GWSDPICTURE *src)
{
    sw(src->number);
}

void byteswap_gwsdcommon(GWSDCOMMON *src)
{
    /* the 14 flag bits (battleEasyWinF .. newPart3F) are NOT handled */
    sw_array(src->partFlag, 4);
    sw(src->picNo);
    for (int i = 0; i < 10; i++) {
        byteswap_gwsdpicture(&src->picture[i]);
    }
    sw(src->prevPoint);
}

void byteswap_gwsdbackup(GWSDBACKUP *src)
{
    (void)src; /* all members are bytes */
}

void byteswap_gwsdbattle(GWSDBATTLE *src)
{
    (void)src; /* all members are bytes */
}

void byteswap_gwcardcommon(GWCARDCOMMON *src)
{
    (void)src; /* all members are bytes */
}

} /* extern "C" */

#include "game/hsfload.h"
#include "string.h"
#include "ctype.h"

#ifdef BYTESWAPPING
#include <stdint.h>
#include "game/memory.h"
#include "port/byteswap.h"
#include "prompts.h"
#endif

GXColor rgba[100];
HSFHEADER head;
HSFDATA Model;

static BOOL MotionOnly;
static HSFDATA *MotionModel;
static void *VertexDataTop;
static void *NormalDataTop;
void *fileptr;
char *StringTable;
char *DicStringTable;
void **NSymIndex;
HSFOBJECT *objtop;
HSFBUFFER *vtxtop;
HSFCLUSTER *ClusterTop;
HSFATTRIBUTE *AttributeTop;
HSFMATERIAL *MaterialTop;
#ifdef BYTESWAPPING
HSFBUFFER *NormalTop;
HSFBUFFER *StTop;
HSFBUFFER *ColorTop;
HSFBUFFER *FaceTop;
HSFCENV *CenvTop;
HSFPART *PartTop;
HSFBITMAP *BitmapTop;

/* All tables of a model are converted into native-endian copies allocated with the malloc number HsfNo
   (the address of the new HSFDATA, which is what Hu3DModelCreate uses as mallocNo), so freeing that
   number frees everything. Data that stays in the (big endian) file buffer and is swapped in place
   (vertices, float keys ...) is only swapped the first time a buffer is loaded: the loader stamps
   byte 7 of the file magic ("HSFV037\0") afterwards. */
#define HSF_SWAPPED_MARK 0xA5
static HSFDATA *NewHsf;
static u32 HsfNo;
static BOOL SwapData;

static void *HsfAlloc(s32 count, s32 elemSize)
{
    if(count <= 0) {
        return NULL;
    }
    return HuMemDirectMallocNum(HEAP_MODEL, count*elemSize, HsfNo);
}

static inline void HsfSwapU32Bulk(void *ptr, s32 count)
{
    u8 *p = (u8 *)ptr;
    s32 i;
    for(i = 0; i < count; i++, p += 4) {
        u32 v;
        memcpy(&v, p, 4);
        v = __builtin_bswap32(v);
        memcpy(p, &v, 4);
    }
}

static inline void HsfSwapU16Bulk(void *ptr, s32 count)
{
    u8 *p = (u8 *)ptr;
    s32 i;
    for(i = 0; i < count; i++, p += 2) {
        u16 v;
        memcpy(&v, p, 2);
        v = __builtin_bswap16(v);
        memcpy(p, &v, 2);
    }
}

static inline void HsfSwapFaceInline(const HsfFace32b *src, HSFFACE *dest)
{
    u16 typeSrc;
    u16 matU;
    u32 k;
    memcpy(&typeSrc, &src->typeSrc, 2);
    typeSrc = __builtin_bswap16(typeSrc);
    memcpy(&matU, &src->mat, 2);
    matU = __builtin_bswap16(matU);
    dest->typeSrc = typeSrc;
    memcpy(&dest->mat, &matU, 2);
    for(k = 0; k < 3; k++) {
        u32 v;
        memcpy(&v, &src->nbt[k], 4);
        v = __builtin_bswap32(v);
        memcpy(&dest->nbt[k], &v, 4);
    }
    if((typeSrc & HSF_FACE_MASK) == HSF_FACE_TRISTRIP) {
        const u8 *sp = (const u8 *)&src->strip.index[0];
        u8 *dp = (u8 *)&dest->strip.index[0];
        u32 cnt, dataOfs;
        for(k = 0; k < 12; k++, sp += 2, dp += 2) {
            u16 v;
            memcpy(&v, sp, 2);
            v = __builtin_bswap16(v);
            memcpy(dp, &v, 2);
        }
        memcpy(&cnt, &src->strip.count, 4);
        dest->strip.count = __builtin_bswap32(cnt);
        memcpy(&dataOfs, &src->strip.data, 4);
        dest->strip.data = (HSFFACEINDEX *)(uintptr_t)__builtin_bswap32(dataOfs);
    } else {
        const u8 *sp = (const u8 *)&src->index[0];
        u8 *dp = (u8 *)&dest->index[0];
        for(k = 0; k < 16; k++, sp += 2, dp += 2) {
            u16 v;
            memcpy(&v, sp, 2);
            v = __builtin_bswap16(v);
            memcpy(dp, &v, 2);
        }
    }
}
#endif

static void FileLoad(void *data);
static HSFDATA *SetHsfModel(void);
static void MaterialLoad(void);
static void AttributeLoad(void);
static void SceneLoad(void);
static void ColorLoad(void);
static void VertexLoad(void);
static void NormalLoad(void);
static void STLoad(void);
static void FaceLoad(void);
static void ObjectLoad(void);
static void CenvLoad(void);
static void SkeletonLoad(void);
static void PartLoad(void);
static void ClusterLoad(void);
static void ShapeLoad(void);
static void MapAttrLoad(void);
static void PaletteLoad(void);
static void BitmapLoad(void);
static void MotionLoad(void);
static void MatrixLoad(void);

static s32 SearchObjectSetName(HSFDATA *data, char *name);
static HSFBUFFER *SearchVertexPtr(s32 id);
static HSFBUFFER *SearchNormalPtr(s32 id);
static HSFBUFFER *SearchStPtr(s32 id);
static HSFBUFFER *SearchColorPtr(s32 id);
static HSFBUFFER *SearchFacePtr(s32 id);
static HSFCENV *SearchCenvPtr(s32 id);
static HSFPART *SearchPartPtr(s32 id);
static HSFPALETTE *SearchPalettePtr(s32 id);

static HSFBITMAP *SearchBitmapPtr(s32 id);
static char *GetString(u32 *strOfs);
static char *GetMotionString(u16 *strOfs);

HSFDATA *LoadHSF(void *data)
{
    HSFDATA *hsf;
    Model.root = NULL;
    objtop = NULL;
#ifdef BYTESWAPPING
    byteswap_clear_visited_ptrs();
#endif
    FileLoad(data);
    SceneLoad();
    ColorLoad();
    PaletteLoad();
    BitmapLoad();
    MaterialLoad();
    AttributeLoad();
    VertexLoad();
    NormalLoad();
    STLoad();
    FaceLoad();
#ifndef BYTESWAPPING
    ObjectLoad();
#endif
    CenvLoad();
    SkeletonLoad();
    PartLoad();
    ClusterLoad();
    ShapeLoad();
    MapAttrLoad();
#ifdef BYTESWAPPING
    /* needs CenvTop, set by CenvLoad */
    ObjectLoad();
#endif
    MotionLoad();
    MatrixLoad();
    hsf = SetHsfModel();
#ifdef TARGET_PC
    mp5_gcart_patch_hsf(hsf);
    mp5_prompts_patch_hsf_shape(hsf);
#endif
    InitEnvelope(hsf);
    objtop = NULL;
#ifdef BYTESWAPPING
    ((u8 *)fileptr)[7] = HSF_SWAPPED_MARK;
#endif
    return hsf;
    
}

void ClusterAdjustObject(HSFDATA *model, HSFDATA *srcModel)
{
    HSFCLUSTER *cluster;
    s32 i;
    if(!srcModel) {
        return;
    }
    if(srcModel->clusterNum == 0) {
        return;
    }
    cluster = srcModel->cluster;
    if(cluster->adjusted) {
        return;
    }
    cluster->adjusted = 1;
    for(i=0; i<srcModel->clusterNum; i++, cluster++) {
        char *name = cluster->targetName;
        cluster->target = SearchObjectSetName(model, name);
    }
}

static void FileLoad(void *data)
{
#ifdef BYTESWAPPING
    s32 i;
    u32 *fileSym;
#endif
    fileptr = data;
    memcpy(&head, fileptr, sizeof(HSFHEADER));
    memset(&Model, 0, sizeof(HSFDATA));
#ifdef BYTESWAPPING
    NewHsf = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HSFDATA), HU_MEMNUM_OVL);
    memset(NewHsf, 0, sizeof(HSFDATA));
    HsfNo = (u32)NewHsf;
    SwapData = (((u8 *)fileptr)[7] != HSF_SWAPPED_MARK);
    byteswap_hsfheader(&head);
    NSymIndex = HsfAlloc(head.symbol.num, sizeof(void *));
    fileSym = (u32 *)((u32)fileptr+head.symbol.ofs);
    for(i=0; i<head.symbol.num; i++) {
        u32 sym = fileSym[i];
        byteswap_u32(&sym);
        NSymIndex[i] = (void *)sym;
    }
    StringTable = (char *)((u32)fileptr+head.string.ofs);
    ClusterTop = HsfAlloc(head.cluster.num, sizeof(HSFCLUSTER));
    for(i=0; i<head.cluster.num; i++) {
        byteswap_hsfcluster(&((HsfCluster32b *)((u32)fileptr+head.cluster.ofs))[i], &ClusterTop[i]);
    }
    AttributeTop = HsfAlloc(head.attribute.num, sizeof(HSFATTRIBUTE));
    for(i=0; i<head.attribute.num; i++) {
        byteswap_hsfattribute(&((HsfAttribute32b *)((u32)fileptr+head.attribute.ofs))[i], &AttributeTop[i]);
    }
    MaterialTop = HsfAlloc(head.material.num, sizeof(HSFMATERIAL));
    for(i=0; i<head.material.num; i++) {
        byteswap_hsfmaterial(&((HsfMaterial32b *)((u32)fileptr+head.material.ofs))[i], &MaterialTop[i]);
    }
#else
    NSymIndex = (void **)((u32)fileptr+head.symbol.ofs);
    StringTable = (char *)((u32)fileptr+head.string.ofs);
    ClusterTop = (HSFCLUSTER *)((u32)fileptr+head.cluster.ofs);
    AttributeTop = (HSFATTRIBUTE *)((u32)fileptr+head.attribute.ofs);
    MaterialTop = (HSFMATERIAL *)((u32)fileptr+head.material.ofs);
#endif
}

static HSFDATA *SetHsfModel(void)
{
#ifdef BYTESWAPPING
    HSFDATA *data = NewHsf;
    memcpy(data->magic, head.magic, sizeof(data->magic));
    data->color = Model.color;
    data->colorNum = Model.colorNum;
    data->symbol = NSymIndex;
    data->fileData = fileptr;
#else
    HSFDATA *data = fileptr;
#endif
    data->scene = Model.scene;
    data->sceneNum = Model.sceneNum;
    data->attribute = Model.attribute;
    data->attributeNum = Model.attributeNum;
    data->bitmap = Model.bitmap;
    data->bitmapNum = Model.bitmapNum;
    data->cenv = Model.cenv;
    data->cenvNum = Model.cenvNum;
    data->skeleton = Model.skeleton;
    data->skeletonNum = Model.skeletonNum;
    data->face = Model.face;
    data->faceNum = Model.faceNum;
    data->material = Model.material;
    data->materialNum = Model.materialNum;
    data->motion = Model.motion;
    data->motionNum = Model.motionNum;
    data->normal = Model.normal;
    data->normalNum = Model.normalNum;
    data->root = Model.root;
    data->objectNum = Model.objectNum;
    data->object = objtop;
    data->matrix = Model.matrix;
    data->matrixNum = Model.matrixNum;
    data->palette = Model.palette;
    data->paletteNum = Model.paletteNum;
    data->st = Model.st;
    data->stNum = Model.stNum;
    data->vertex = Model.vertex;
    data->vertexNum = Model.vertexNum;
    data->cenv = Model.cenv;
    data->cenvNum = Model.cenvNum;
    data->cluster = Model.cluster;
    data->clusterNum = Model.clusterNum;
    data->part = Model.part;
    data->partNum = Model.partNum;
    data->shape = Model.shape;
    data->shapeNum = Model.shapeNum;
    data->mapAttr = Model.mapAttr;
    data->mapAttrNum = Model.mapAttrNum;
    return data;
}

char *SetName(u32 *strOfs)
{
    char *ret = GetString(strOfs);
    return ret;
}

static inline char *SetMotionName(u16 *strOfs)
{
    char *ret = GetMotionString(strOfs);
    return ret;
}

static void MaterialLoad(void)
{
    s32 i;
    s32 j;
    if(head.material.num) {
#ifdef BYTESWAPPING
        HSFMATERIAL *fileMat = MaterialTop;
#else
        HSFMATERIAL *fileMat = (HSFMATERIAL *)((u32)fileptr+head.material.ofs);
#endif
        HSFMATERIAL *currMat;
        HSFMATERIAL *newMat;
        for(i=0; i<head.material.num; i++) {
            currMat = &fileMat[i];
        }
        newMat = fileMat;
        Model.material = newMat;
        Model.materialNum = head.material.num;
#ifdef BYTESWAPPING
        fileMat = MaterialTop;
#else
        fileMat = (HSFMATERIAL *)((u32)fileptr+head.material.ofs);
#endif
        for(i=0; i<head.material.num; i++, newMat++) {
            currMat = &fileMat[i];
            newMat->name = SetName((u32 *)&currMat->name);
            newMat->pass = currMat->pass;
            newMat->vtxMode = currMat->vtxMode;
            newMat->litColor[0] = currMat->litColor[0];
            newMat->litColor[1] = currMat->litColor[1];
            newMat->litColor[2] = currMat->litColor[2];
            newMat->color[0] = currMat->color[0];
            newMat->color[1] = currMat->color[1];
            newMat->color[2] = currMat->color[2];
            newMat->shadowColor[0] = currMat->shadowColor[0];
            newMat->shadowColor[1] = currMat->shadowColor[1];
            newMat->shadowColor[2] = currMat->shadowColor[2];
            newMat->hiliteScale = currMat->hiliteScale;
            newMat->unk18 = currMat->unk18;
            newMat->invAlpha = currMat->invAlpha;
            newMat->unk20[0] = currMat->unk20[0];
            newMat->unk20[1] = currMat->unk20[1];
            newMat->refAlpha = currMat->refAlpha;
            newMat->unk2C = currMat->unk2C;
            newMat->attrNum = currMat->attrNum;
            newMat->attr = (s32 *)(NSymIndex+((u32)currMat->attr));
#ifdef BYTESWAPPING
            /* rgba[] has 100 entries, models can have more materials (overflows in the original) */
            if(i < (s32)(sizeof(rgba)/sizeof(rgba[0]))) {
                rgba[i].r = newMat->litColor[0];
                rgba[i].g = newMat->litColor[1];
                rgba[i].b = newMat->litColor[2];
                rgba[i].a = 255;
            }
#else
            rgba[i].r = newMat->litColor[0];
            rgba[i].g = newMat->litColor[1];
            rgba[i].b = newMat->litColor[2];
            rgba[i].a = 255;
#endif
            for(j=0; j<newMat->attrNum; j++) {
                newMat->attr[j] = newMat->attr[j];
            }
        }
    }
}

static void AttributeLoad(void)
{
    HSFATTRIBUTE *fileAttr;
    HSFATTRIBUTE *newAttr;
    HSFATTRIBUTE *tempAttr;
    s32 i;
    if(head.attribute.num) {
#ifdef BYTESWAPPING
        tempAttr = fileAttr = AttributeTop;
#else
        tempAttr = fileAttr = (HSFATTRIBUTE *)((u32)fileptr+head.attribute.ofs);
#endif
        newAttr = tempAttr;
        Model.attribute = newAttr;
        Model.attributeNum = head.attribute.num;
        for(i=0; i<head.attribute.num; i++, newAttr++) {
            if((u32)fileAttr[i].name != -1) {
                newAttr->name = SetName((u32 *)&fileAttr[i].name);
            } else {
                newAttr->name = NULL;
            }
            newAttr->bitmap = SearchBitmapPtr((s32)fileAttr[i].bitmap);
        }
    }
}

static void SceneLoad(void)
{
    HSFSCENE *fileScene;
    HSFSCENE *newScene;
    if(head.scene.num) {
        fileScene = (HSFSCENE *)((u32)fileptr+head.scene.ofs);
#ifdef BYTESWAPPING
        if(SwapData) {
            s32 i;
            for(i=0; i<head.scene.num; i++) {
                byteswap_hsfscene(&fileScene[i]);
            }
        }
#endif
        newScene = fileScene;
        newScene->fogEnd = fileScene->fogEnd;
        newScene->fogStart = fileScene->fogStart;
        Model.scene = newScene;
        Model.sceneNum = head.scene.num;
    }
}

static void ColorLoad(void)
{
    s32 i;
    HSFBUFFER *fileColor;
    HSFBUFFER *newColor;
    void *data;
    u32 colorOfs;
    HSFBUFFER *tempColor;
    
    if(head.color.num) {
#ifdef BYTESWAPPING
        HsfBuffer32b *fileColorReal = (HsfBuffer32b *)((u32)fileptr+head.color.ofs);
        tempColor = fileColor = ColorTop = HsfAlloc(head.color.num, sizeof(HSFBUFFER));
        for(i=0; i<head.color.num; i++) {
            byteswap_hsfbuffer(&fileColorReal[i], &fileColor[i]);
        }
        newColor = tempColor;
        Model.color = newColor;
        Model.colorNum = head.color.num;
        data = &fileColorReal[head.color.num];
#else
        tempColor = fileColor = (HSFBUFFER *)((u32)fileptr+head.color.ofs);
        data = &fileColor[head.color.num];
        for(i=0; i<head.color.num; i++, fileColor++);
        newColor = tempColor;
        Model.color = newColor;
        Model.colorNum = head.color.num;
        fileColor = (HSFBUFFER *)((u32)fileptr+head.color.ofs);
        data = &fileColor[head.color.num];
#endif
        for(i=0; i<head.color.num; i++, newColor++, fileColor++) {
            colorOfs = (u32)fileColor->data;
            newColor->name = SetName((u32 *)&fileColor->name);
            newColor->data = (void *)((u32)data+colorOfs);
        }
    }
}

static void VertexLoad(void)
{
    s32 i, j;
    HSFBUFFER *fileVertex;
    HSFBUFFER *newVertex;
    void *data;
    HuVecF *dataPtr;
    u32 dataOfs;
    
    if(head.vertex.num) {
#ifdef BYTESWAPPING
        HsfBuffer32b *fileVertexReal = (HsfBuffer32b *)((u32)fileptr+head.vertex.ofs);
        vtxtop = fileVertex = HsfAlloc(head.vertex.num, sizeof(HSFBUFFER));
        for(i=0; i<head.vertex.num; i++) {
            byteswap_hsfbuffer(&fileVertexReal[i], &fileVertex[i]);
        }
        newVertex = vtxtop;
        Model.vertex = newVertex;
        Model.vertexNum = head.vertex.num;
        VertexDataTop = data = (void *)&fileVertexReal[head.vertex.num];
#else
        vtxtop = fileVertex = (HSFBUFFER *)((u32)fileptr+head.vertex.ofs);
        data = (void *)&fileVertex[head.vertex.num];
        for(i=0; i<head.vertex.num; i++, fileVertex++) {
            for(j=0; j<(u32)fileVertex->count; j++) {
                dataPtr = (HuVecF *)(((u32)data)+((u32)fileVertex->data)+(j*sizeof(HuVecF)));
            }
        }
        newVertex = vtxtop;
        Model.vertex = newVertex;
        Model.vertexNum = head.vertex.num;
        fileVertex = (HSFBUFFER *)((u32)fileptr+head.vertex.ofs);
        VertexDataTop = data = (void *)&fileVertex[head.vertex.num];
#endif
        for(i=0; i<head.vertex.num; i++, newVertex++, fileVertex++) {
            dataOfs = (u32)fileVertex->data;
            newVertex->count = fileVertex->count;
            newVertex->name = SetName((u32 *)&fileVertex->name);
            newVertex->data = (void *)((u32)data+dataOfs);
#ifdef BYTESWAPPING
            (void)j;
            (void)dataPtr;
            if(SwapData) {
                HsfSwapU32Bulk(newVertex->data, newVertex->count * 3);
            }
#else
            for(j=0; j<newVertex->count; j++) {
                dataPtr = (HuVecF *)(((u32)data)+dataOfs+(j*sizeof(HuVecF)));
                HuCopyVecF(&((HuVecF *)newVertex->data)[j], dataPtr);
            }
#endif
        }
    }
}

static void NormalLoad(void)
{
    s32 i, j;
    u32 dataOfs;
    HSFBUFFER *fileNormal;
    HSFBUFFER *newNormal;
    HSFBUFFER *tempNormal;
    void *data;
    
    
    if(head.normal.num) {
        s32 cenv_count = head.cenv.num;
#ifdef BYTESWAPPING
        HsfBuffer32b *fileNormalReal = (HsfBuffer32b *)((u32)fileptr+head.normal.ofs);
        tempNormal = fileNormal = NormalTop = HsfAlloc(head.normal.num, sizeof(HSFBUFFER));
        for(i=0; i<head.normal.num; i++) {
            byteswap_hsfbuffer(&fileNormalReal[i], &fileNormal[i]);
        }
        newNormal = tempNormal;
        Model.normal = newNormal;
        Model.normalNum = head.normal.num;
        NormalDataTop = data = (void *)&fileNormalReal[head.normal.num];
#else
        tempNormal = fileNormal = (HSFBUFFER *)((u32)fileptr+head.normal.ofs);
        data = (void *)&fileNormal[head.normal.num];
        newNormal = tempNormal;
        Model.normal = newNormal;
        Model.normalNum = head.normal.num;
        fileNormal = (HSFBUFFER *)((u32)fileptr+head.normal.ofs);
        NormalDataTop = data = (void *)&fileNormal[head.normal.num];
#endif
        for(i=0; i<head.normal.num; i++, newNormal++, fileNormal++) {
            dataOfs = (u32)fileNormal->data;
            newNormal->count = fileNormal->count;
            newNormal->name = SetName((u32 *)&fileNormal->name);
            newNormal->data = (void *)((u32)data+dataOfs);
#ifdef BYTESWAPPING
            /* normals are s8 triples without envelopes, floats with */
            (void)j;
            if(cenv_count != 0 && SwapData) {
                HsfSwapU32Bulk(newNormal->data, newNormal->count * 3);
            }
#endif
        }
    }
}

static void STLoad(void)
{
    s32 i, j;
    HSFBUFFER *fileST;
    HSFBUFFER *tempST;
    HSFBUFFER *newST;
    void *data;
    HuVec2f *dataElem;
    u32 dataOfs;
    
    if(head.st.num) {
#ifdef BYTESWAPPING
        HsfBuffer32b *fileSTReal = (HsfBuffer32b *)((u32)fileptr+head.st.ofs);
        tempST = fileST = StTop = HsfAlloc(head.st.num, sizeof(HSFBUFFER));
        for(i=0; i<head.st.num; i++) {
            byteswap_hsfbuffer(&fileSTReal[i], &fileST[i]);
        }
        newST = tempST;
        Model.st = newST;
        Model.stNum = head.st.num;
        data = (void *)&fileSTReal[head.st.num];
#else
        tempST = fileST = (HSFBUFFER *)((u32)fileptr+head.st.ofs);
        data = (void *)&fileST[head.st.num];
        for(i=0; i<head.st.num; i++, fileST++) {
            for(j=0; j<(u32)fileST->count; j++) {
                dataElem = (HuVec2f *)(((u32)data)+((u32)fileST->data)+(j*sizeof(HuVec2f)));
            }
        }
        newST = tempST;
        Model.st = newST;
        Model.stNum = head.st.num;
        fileST = (HSFBUFFER *)((u32)fileptr+head.st.ofs);
        data = (void *)&fileST[head.st.num];
#endif
        for(i=0; i<head.st.num; i++, newST++, fileST++) {
            dataOfs = (u32)fileST->data;
            newST->count = fileST->count;
            newST->name = SetName((u32 *)&fileST->name);
            newST->data = (void *)((u32)data+dataOfs);
#ifdef BYTESWAPPING
            (void)j;
            (void)dataElem;
            if(SwapData) {
                HsfSwapU32Bulk(newST->data, newST->count * 2);
            }
#else
            for(j=0; j<newST->count; j++) {
                dataElem = (HuVec2f *)(((u32)data)+dataOfs+(j*sizeof(HuVec2f)));
                HuCopyVec2F(&((HuVec2f *)newST->data)[j], dataElem);
            }
#endif
        }
    }
}

static void FaceLoad(void)
{
    HSFBUFFER *fileFace;
    HSFBUFFER *newFace;
    HSFBUFFER *tempFace;
    u32 dataOfs;
    HSFFACE *data;
    HSFFACE *fileFaceStrip;
    HSFFACE *newFaceStrip;
    u8 *strip;
    s32 i;
    s32 j;
    
    if(head.face.num) {
#ifdef BYTESWAPPING
        HsfBuffer32b *fileFaceReal = (HsfBuffer32b *)((u32)fileptr+head.face.ofs);
        HsfFace32b *fileFaceDataReal = (HsfFace32b *)&fileFaceReal[head.face.num];
        tempFace = fileFace = FaceTop = HsfAlloc(head.face.num, sizeof(HSFBUFFER));
        for(i=0; i<head.face.num; i++) {
            byteswap_hsfbuffer(&fileFaceReal[i], &fileFace[i]);
        }
        newFace = tempFace;
        Model.face = newFace;
        Model.faceNum = head.face.num;
#else
        tempFace = fileFace = (HSFBUFFER *)((u32)fileptr+head.face.ofs);
        data = (HSFFACE *)&fileFace[head.face.num];
        newFace = tempFace;
        Model.face = newFace;
        Model.faceNum = head.face.num;
        fileFace = (HSFBUFFER *)((u32)fileptr+head.face.ofs);
        data = (HSFFACE *)&fileFace[head.face.num];
#endif
        for(i=0; i<head.face.num; i++, newFace++, fileFace++) {
            dataOfs = (u32)fileFace->data;
            newFace->name = SetName((u32 *)&fileFace->name);
            newFace->count = fileFace->count;
#ifdef BYTESWAPPING
            {
                HsfFace32b *faceDataStart = (HsfFace32b *)((u32)fileFaceDataReal+dataOfs);
                data = HsfAlloc(newFace->count, sizeof(HSFFACE));
                for(j=0; j<newFace->count; j++) {
                    HsfSwapFaceInline(&faceDataStart[j], &data[j]);
                }
                newFace->data = data;
                strip = (u8 *)(&faceDataStart[newFace->count]);
            }
#else
            newFace->data = (void *)((u32)data+dataOfs);
            strip = (u8 *)(&((HSFFACE *)newFace->data)[newFace->count]);
#endif
        }
        newFace = tempFace;
        for(i=0; i<head.face.num; i++, newFace++) {
            fileFaceStrip = newFaceStrip = newFace->data;
            for(j=0; j<newFace->count; j++, newFaceStrip++, fileFaceStrip++) {
                if(fileFaceStrip->typeSrc == HSF_FACE_TRISTRIP) {
                    newFaceStrip->strip.data = (HSFFACEINDEX *)(strip+(u32)fileFaceStrip->strip.data*(sizeof(HSFFACEINDEX)));
#ifdef BYTESWAPPING
                    if(SwapData) {
                        HsfSwapU16Bulk(newFaceStrip->strip.data, (s32)(newFaceStrip->strip.count * 4));
                    }
#endif
                }
            }
        }
    }
}

#ifdef BYTESWAPPING
/* envelope source vertices/normals stay in the file buffer, big endian floats: swap them in place once */
static void LoadEnvelopeSourceData(HSFOBJECT *object, HSFMESH *data)
{
    s32 i;
    if(object->mesh.cenvNum == 0) {
        object->mesh.vtxtop = NULL;
        object->mesh.normtop = NULL;
        return;
    }
    if(data->vtxtop != NULL && object->mesh.vertex != NULL) {
        HuVecF *vtx = (HuVecF *)((u32)fileptr+(u32)data->vtxtop);
        (void)i;
        if(SwapData) {
            HsfSwapU32Bulk(vtx, object->mesh.vertex->count * 3);
        }
        object->mesh.vtxtop = vtx;
    } else {
        object->mesh.vtxtop = NULL;
    }
    if(data->normtop != NULL && object->mesh.normal != NULL) {
        HuVecF *norm = (HuVecF *)((u32)fileptr+(u32)data->normtop);
        if(SwapData) {
            HsfSwapU32Bulk(norm, object->mesh.normal->count * 3);
        }
        object->mesh.normtop = norm;
    } else {
        object->mesh.normtop = NULL;
    }
}
#endif

static void DispObject(HSFOBJECT *parent, HSFOBJECT *object)
{
    u32 i;
    HSFOBJECT *childObj;
    HSFOBJECT *tempObj;
    struct {
        HSFOBJECT *parent;
        HSFBUFFER *shape;
        HSFCLUSTER *cluster;
    } work;
    
    work.parent = parent;
    object->type = object->type;
    switch(object->type) {
        case HSF_OBJ_MESH:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            newObj->mesh.parent = parent;
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            newObj->type = HSF_OBJ_MESH;
            newObj->mesh.vertex = SearchVertexPtr((s32)data->vertex);
            newObj->mesh.normal = SearchNormalPtr((s32)data->normal);
            newObj->mesh.st = SearchStPtr((s32)data->st);
            newObj->mesh.color = SearchColorPtr((s32)data->color);
            newObj->mesh.face = SearchFacePtr((s32)data->face);
            newObj->mesh.shape = (HSFBUFFER **)&NSymIndex[(u32)data->shape];
            for(i=0; i<newObj->mesh.shapeNum; i++) {
                work.shape = &vtxtop[(u32)newObj->mesh.shape[i]];
                newObj->mesh.shape[i] = work.shape;
            }
            newObj->mesh.cluster = (HSFCLUSTER **)&NSymIndex[(u32)data->cluster];
            for(i=0; i<newObj->mesh.clusterNum; i++) {
                work.cluster = &ClusterTop[(u32)newObj->mesh.cluster[i]];
                newObj->mesh.cluster[i] = work.cluster;
            }
            newObj->mesh.cenv = SearchCenvPtr((s32)data->cenv);
            newObj->mesh.material = Model.material;
            if((s32)data->attribute >= 0) {
                newObj->mesh.attribute = Model.attribute;
            } else {
                newObj->mesh.attribute = NULL;
            }
#ifdef BYTESWAPPING
            LoadEnvelopeSourceData(newObj, data);
#else
            newObj->mesh.vtxtop = (void *)((u32)fileptr+(u32)data->vtxtop);
            newObj->mesh.normtop = (void *)((u32)fileptr+(u32)data->normtop);
#endif
            newObj->mesh.base.pos.x = data->base.pos.x;
            newObj->mesh.base.pos.y = data->base.pos.y;
            newObj->mesh.base.pos.z = data->base.pos.z;
            newObj->mesh.base.rot.x = data->base.rot.x;
            newObj->mesh.base.rot.y = data->base.rot.y;
            newObj->mesh.base.rot.z = data->base.rot.z;
            newObj->mesh.base.scale.x = data->base.scale.x;
            newObj->mesh.base.scale.y = data->base.scale.y;
            newObj->mesh.base.scale.z = data->base.scale.z;
            newObj->mesh.mesh.min.x = data->mesh.min.x;
            newObj->mesh.mesh.min.y = data->mesh.min.y;
            newObj->mesh.mesh.min.z = data->mesh.min.z;
            newObj->mesh.mesh.max.x = data->mesh.max.x;
            newObj->mesh.mesh.max.y = data->mesh.max.y;
            newObj->mesh.mesh.max.z = data->mesh.max.z;
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;
            
        case HSF_OBJ_NULL1:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.parent = parent;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;
        
        case HSF_OBJ_REPLICA:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.parent = parent;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            newObj->mesh.replica = &objtop[(u32)newObj->mesh.replica];
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;

        case HSF_OBJ_ROOT:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.parent = parent;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;
        
        case HSF_OBJ_JOINT:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.parent = parent;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;
        
        case HSF_OBJ_NULL2:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.parent = parent;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;
        
        case HSF_OBJ_MAP:
        {
            HSFMESH *data;
            HSFOBJECT *newObj;
            data = &object->mesh;
            newObj = tempObj = object;
            newObj->mesh.parent = parent;
            newObj->mesh.childNum = data->childNum;
            newObj->mesh.child = (HSFOBJECT **)&NSymIndex[(u32)data->child];
            for(i=0; i<newObj->mesh.childNum; i++) {
                childObj = &objtop[(u32)newObj->mesh.child[i]];
                newObj->mesh.child[i] = childObj;
            }
            if(Model.root == NULL) {
                Model.root = tempObj;
            }
            for(i=0; i<data->childNum; i++) {
                DispObject(newObj, newObj->mesh.child[i]);
            }
        }
        break;
        
        default:
            break;
    }
}

static inline void FixupObject(HSFOBJECT *object)
{
    HSFLIGHT *light;
    HSFCAMERA *camera;
    
    s32 type = object->type;
    switch(type) {
        case HSF_OBJ_LIGHT:
        {
            light = &object->light;
            object->type = HSF_OBJ_LIGHT;
        }
        break;
        
        case HSF_OBJ_CAMERA:
        {
            camera = &object->camera;
            object->type = HSF_OBJ_CAMERA;
        }
        break;
        
        default:
            break;
            
    }
}

static void ObjectLoad(void)
{
    s32 i;
    HSFOBJECT *object;
    HSFOBJECT *newObj;

    if(head.object.num) {
#ifdef BYTESWAPPING
        HsfObject32b *fileObjectReal = (HsfObject32b *)((u32)fileptr+head.object.ofs);
        objtop = object = HsfAlloc(head.object.num, sizeof(HSFOBJECT));
        for(i=0; i<head.object.num; i++) {
            byteswap_hsfobject(&fileObjectReal[i], &objtop[i]);
        }
#else
        objtop = object = (HSFOBJECT *)((u32)fileptr+head.object.ofs);
#endif
        for(i=0; i<head.object.num; i++, object++) {
            newObj = object;
            newObj->name = SetName((u32 *)&object->name);
        }
        object = objtop;
        for(i=0; i<head.object.num; i++, object++) {
            if((s32)object->mesh.parent == -1) {
                break;
            }
        }
#ifdef BYTESWAPPING
        /* camera/light-only files have no root: the original then walks past the end of the object array */
        if(i < head.object.num) {
            DispObject(NULL, object);
        }
#else
        DispObject(NULL, object);
#endif
        Model.objectNum = head.object.num;
        object = objtop;
        for(i=0; i<head.object.num; i++, object++) {
            FixupObject(object);
        }
    }
}

#ifdef BYTESWAPPING
static void CenvLoad(void)
{
    HSFCENVSINGLE *singleNew;
    HSFCENVDUAL *dualNew;
    HSFCENVMULTI *multiNew;
    HSFCENV *cenvNew;
    HSFCENV *cenvFile;
    HsfCenv32b *cenvFileReal;
    void *dataP;
    void *weightP;
    s32 j, k;
    s32 i;

    if(head.cenv.num) {
        cenvFileReal = (HsfCenv32b *)((u32)fileptr+head.cenv.ofs);
        cenvFile = CenvTop = HsfAlloc(head.cenv.num, sizeof(HSFCENV));
        for(i=0; i<head.cenv.num; i++) {
            byteswap_hsfcenv(&cenvFileReal[i], &cenvFile[i]);
        }
        dataP = &cenvFileReal[head.cenv.num];
        weightP = dataP;
        cenvNew = cenvFile;
        Model.cenvNum = head.cenv.num;
        Model.cenv = cenvFile;
        for(i=0; i<head.cenv.num; i++) {
            cenvNew[i].singleData = (HSFCENVSINGLE *)((u32)cenvFile[i].singleData+(u32)dataP);
            weightP = (void *)((u32)weightP+(cenvNew[i].singleCount*sizeof(HSFCENVSINGLE)));
            weightP = (void *)((u32)weightP+(cenvNew[i].dualCount*sizeof(HsfCenvDual32b)));
            weightP = (void *)((u32)weightP+(cenvNew[i].multiCount*sizeof(HsfCenvMulti32b)));
        }
        for(i=0; i<head.cenv.num; i++) {
            HsfCenvDual32b *dualReal = (HsfCenvDual32b *)((u32)cenvFile[i].dualData+(u32)dataP);
            HsfCenvMulti32b *multiReal = (HsfCenvMulti32b *)((u32)cenvFile[i].multiData+(u32)dataP);
            cenvNew[i].dualData = HsfAlloc(cenvNew[i].dualCount, sizeof(HSFCENVDUAL));
            cenvNew[i].multiData = HsfAlloc(cenvNew[i].multiCount, sizeof(HSFCENVMULTI));
            singleNew = cenvNew[i].singleData;
            if(SwapData) {
                for(j=0; j<cenvNew[i].singleCount; j++) {
                    byteswap_hsfcenv_single(&singleNew[j]);
                }
            }
            dualNew = cenvNew[i].dualData;
            for(j=0; j<cenvNew[i].dualCount; j++) {
                byteswap_hsfcenv_dual(&dualReal[j], &dualNew[j]);
                dualNew[j].weight = (HSFCENVDUALWEIGHT *)((u32)weightP+(u32)dualNew[j].weight);
                if(SwapData) {
                    for(k=0; k<dualNew[j].weightNum; k++) {
                        byteswap_hsfcenv_dual_weight(&dualNew[j].weight[k]);
                    }
                }
            }
            multiNew = cenvNew[i].multiData;
            for(j=0; j<cenvNew[i].multiCount; j++) {
                byteswap_hsfcenv_multi(&multiReal[j], &multiNew[j]);
                multiNew[j].weight = (HSFCENVMULTIWEIGHT *)((u32)weightP+(u32)multiNew[j].weight);
                if(SwapData) {
                    for(k=0; k<multiNew[j].weightNum; k++) {
                        byteswap_hsfcenv_multi_weight(&multiNew[j].weight[k]);
                    }
                }
            }
        }
    }
}
#else
static void CenvLoad(void)
{
    HSFCENVMULTI *multiFile;
    HSFCENVMULTI *multiNew;
    HSFCENVSINGLE *singleNew;
    HSFCENVSINGLE *singleFile;
    HSFCENVDUAL *dualFile;
    HSFCENVDUAL *dualNew;

    HSFCENV *cenvNew;
    HSFCENV *cenvFile;
    void *dataP;
    void *weightP;
    
    s32 j;
    s32 i;
    
    if(head.cenv.num) {
        cenvFile = (HSFCENV *)((u32)fileptr+head.cenv.ofs);
        dataP = &cenvFile[head.cenv.num];
        weightP = dataP;
        cenvNew = cenvFile;
        Model.cenvNum = head.cenv.num;
        Model.cenv = cenvFile;
        for(i=0; i<head.cenv.num; i++) {
            cenvNew[i].singleData = (HSFCENVSINGLE *)((u32)cenvFile[i].singleData+(u32)dataP);
            cenvNew[i].dualData = (HSFCENVDUAL *)((u32)cenvFile[i].dualData+(u32)dataP);
            cenvNew[i].multiData = (HSFCENVMULTI *)((u32)cenvFile[i].multiData+(u32)dataP);
            cenvNew[i].singleCount = cenvFile[i].singleCount;
            cenvNew[i].dualCount = cenvFile[i].dualCount;
            cenvNew[i].multiCount = cenvFile[i].multiCount;
            cenvNew[i].copyCount = cenvFile[i].copyCount;
            cenvNew[i].vtxCount = cenvFile[i].vtxCount;
            weightP = (void *)((u32)weightP+(cenvNew[i].singleCount*sizeof(HSFCENVSINGLE)));
            weightP = (void *)((u32)weightP+(cenvNew[i].dualCount*sizeof(HSFCENVDUAL)));
            weightP = (void *)((u32)weightP+(cenvNew[i].multiCount*sizeof(HSFCENVMULTI)));
        }
        for(i=0; i<head.cenv.num; i++) {
            singleNew = singleFile = cenvNew[i].singleData;
            for(j=0; j<cenvNew[i].singleCount; j++) {
                singleNew[j].target = singleFile[j].target;
                singleNew[j].posNum = singleFile[j].posNum;
                singleNew[j].pos = singleFile[j].pos;
                singleNew[j].normalNum = singleFile[j].normalNum;
                singleNew[j].normal = singleFile[j].normal;
                
            }
            dualNew = dualFile = cenvNew[i].dualData;
            for(j=0; j<cenvNew[i].dualCount; j++) {
                dualNew[j].target1 = dualFile[j].target1;
                dualNew[j].target2 = dualFile[j].target2;
                dualNew[j].weightNum = dualFile[j].weightNum;
                dualNew[j].weight = (HSFCENVDUALWEIGHT *)((u32)weightP+(u32)dualFile[j].weight);
            }
            multiNew = multiFile = cenvNew[i].multiData;
            for(j=0; j<cenvNew[i].multiCount; j++) {
                multiNew[j].weightNum = multiFile[j].weightNum;
                multiNew[j].pos = multiFile[j].pos;
                multiNew[j].posNum = multiFile[j].posNum;
                multiNew[j].normal = multiFile[j].normal;
                multiNew[j].normalNum = multiFile[j].normalNum;
                multiNew[j].weight = (HSFCENVMULTIWEIGHT *)((u32)weightP+(u32)multiFile[j].weight);
            }
            dualNew = dualFile = cenvNew[i].dualData;
            for(j=0; j<cenvNew[i].dualCount; j++) {
                HSFCENVDUALWEIGHT *discard = dualNew[j].weight;
            }
            multiNew = multiFile = cenvNew[i].multiData;
            for(j=0; j<cenvNew[i].multiCount; j++) {
                HSFCENVMULTIWEIGHT *weight = multiNew[j].weight;
                s32 k;
                for(k=0; k<multiNew[j].weightNum; k++, weight++);
            }
        }
    }
}
#endif

static void SkeletonLoad(void)
{
    HSFSKELETON *skeletonFile;
    HSFSKELETON *skeletonNew;
    s32 i;
    
    if(head.skeleton.num) {
#ifdef BYTESWAPPING
        HsfSkeleton32b *skeletonFileReal = (HsfSkeleton32b *)((u32)fileptr+head.skeleton.ofs);
        skeletonNew = skeletonFile = HsfAlloc(head.skeleton.num, sizeof(HSFSKELETON));
        for(i=0; i<head.skeleton.num; i++) {
            byteswap_hsfskeleton(&skeletonFileReal[i], &skeletonFile[i]);
        }
#else
        skeletonNew = skeletonFile = (HSFSKELETON *)((u32)fileptr+head.skeleton.ofs);
#endif
        Model.skeletonNum = head.skeleton.num;
        Model.skeleton = skeletonFile;
        for(i=0; i<head.skeleton.num; i++) {
            skeletonNew[i].name = SetName((u32 *)&skeletonFile[i].name);
            skeletonNew[i].transform.pos.x = skeletonFile[i].transform.pos.x;
            skeletonNew[i].transform.pos.y = skeletonFile[i].transform.pos.y;
            skeletonNew[i].transform.pos.z = skeletonFile[i].transform.pos.z;
            skeletonNew[i].transform.rot.x = skeletonFile[i].transform.rot.x;
            skeletonNew[i].transform.rot.y = skeletonFile[i].transform.rot.y;
            skeletonNew[i].transform.rot.z = skeletonFile[i].transform.rot.z;
            skeletonNew[i].transform.scale.x = skeletonFile[i].transform.scale.x;
            skeletonNew[i].transform.scale.y = skeletonFile[i].transform.scale.y;
            skeletonNew[i].transform.scale.z = skeletonFile[i].transform.scale.z;
        }
    }
}

static void PartLoad(void)
{
    HSFPART *partFile;
    HSFPART *partNew;
    
    u16 *data;
    s32 i, j;
    
    if(head.part.num) {
#ifdef BYTESWAPPING
        HsfPart32b *partFileReal = (HsfPart32b *)((u32)fileptr+head.part.ofs);
        partNew = partFile = PartTop = HsfAlloc(head.part.num, sizeof(HSFPART));
        for(i=0; i<head.part.num; i++) {
            byteswap_hsfpart(&partFileReal[i], &partFile[i]);
        }
        Model.partNum = head.part.num;
        Model.part = partFile;
        data = (u16 *)&partFileReal[head.part.num];
#else
        partNew = partFile = (HSFPART *)((u32)fileptr+head.part.ofs);
        Model.partNum = head.part.num;
        Model.part = partFile;
        data = (u16 *)&partFile[head.part.num];
#endif
        for(i=0; i<head.part.num; i++, partNew++) {
            partNew->name = SetName((u32 *)&partFile[i].name);
            partNew->num = partFile[i].num;
            partNew->vertex = &data[(u32)partFile[i].vertex];
            for(j=0; j<partNew->num; j++) {
                partNew->vertex[j] = partNew->vertex[j];
#ifdef BYTESWAPPING
                if(SwapData) {
                    byteswap_u16(&partNew->vertex[j]);
                }
#endif
            }
        }
    }
}

static void ClusterLoad(void)
{
    HSFCLUSTER *clusterFile;
    HSFCLUSTER *clusterNew;
    
    s32 i, j;
    
    if(head.cluster.num) {
#ifdef BYTESWAPPING
        clusterNew = clusterFile = ClusterTop;
#else
        clusterNew = clusterFile = (HSFCLUSTER *)((u32)fileptr+head.cluster.ofs);
#endif
        Model.clusterNum = head.cluster.num;
        Model.cluster = clusterFile;
        for(i=0; i<head.cluster.num; i++) {
            HSFBUFFER *vertex;
            u32 vertexSym;
            clusterNew[i].name[0] = SetName((u32 *)&clusterFile[i].name[0]);
            clusterNew[i].name[1] = SetName((u32 *)&clusterFile[i].name[1]);
            clusterNew[i].targetName = SetName((u32 *)&clusterFile[i].targetName);
            clusterNew[i].part = SearchPartPtr((s32)clusterFile[i].part);
            clusterNew[i].unk95 = clusterFile[i].unk95;
            clusterNew[i].type = clusterFile[i].type;
            clusterNew[i].vertexNum = clusterFile[i].vertexNum;
            vertexSym = (u32)clusterFile[i].vertex;
            clusterNew[i].vertex = (HSFBUFFER **)&NSymIndex[vertexSym];
            for(j=0; j<clusterNew[i].vertexNum; j++) {
                vertex = SearchVertexPtr((s32)clusterNew[i].vertex[j]);
                clusterNew[i].vertex[j] = vertex;
            }
        }
    }
}

static void ShapeLoad(void)
{
    s32 i, j;
    HSFSHAPE *shapeNew;
    HSFSHAPE *shapeFile;

    if(head.shape.num) {
#ifdef BYTESWAPPING
        HsfShape32b *shapeFileReal = (HsfShape32b *)((u32)fileptr+head.shape.ofs);
        shapeNew = shapeFile = HsfAlloc(head.shape.num, sizeof(HSFSHAPE));
        for(i=0; i<head.shape.num; i++) {
            byteswap_hsfshape(&shapeFileReal[i], &shapeFile[i]);
        }
#else
        shapeNew = shapeFile = (HSFSHAPE *)((u32)fileptr+head.shape.ofs);
#endif
        Model.shapeNum = head.shape.num;
        Model.shape = shapeFile;
        for(i=0; i<Model.shapeNum; i++) {
            u32 vertexSym;
            HSFBUFFER *vertex;

            shapeNew[i].name = SetName((u32 *)&shapeFile[i].name);
            shapeNew[i].num16[0] = shapeFile[i].num16[0];
            shapeNew[i].num16[1] = shapeFile[i].num16[1];
            vertexSym = (u32)shapeFile[i].vertex;
            shapeNew[i].vertex = (HSFBUFFER **)&NSymIndex[vertexSym];
            for(j=0; j<shapeNew[i].num16[1]; j++) {
                vertex = &vtxtop[(u32)shapeNew[i].vertex[j]];
                shapeNew[i].vertex[j] = vertex;
            }
        }
    }
}

static void MapAttrLoad(void)
{
    s32 i;
    HSFMAPATTR *mapAttrBase;
    HSFMAPATTR *mapAttrFile;
    HSFMAPATTR *mapAttrNew;
    u16 *data;
    
    if(head.mapAttr.num) {
#ifdef BYTESWAPPING
        HsfMapAttr32b *mapAttrFileReal = (HsfMapAttr32b *)((u32)fileptr+head.mapAttr.ofs);
        mapAttrFile = mapAttrBase = HsfAlloc(head.mapAttr.num, sizeof(HSFMAPATTR));
        for(i=0; i<head.mapAttr.num; i++) {
            byteswap_hsfmapattr(&mapAttrFileReal[i], &mapAttrBase[i]);
        }
        mapAttrNew = mapAttrBase;
        Model.mapAttrNum = head.mapAttr.num;
        Model.mapAttr = mapAttrBase;
        data = (u16 *)&mapAttrFileReal[head.mapAttr.num];
#else
        mapAttrFile = mapAttrBase = (HSFMAPATTR *)((u32)fileptr+head.mapAttr.ofs);
        mapAttrNew = mapAttrBase;
        Model.mapAttrNum = head.mapAttr.num;
        Model.mapAttr = mapAttrBase;
        data = (u16 *)&mapAttrBase[head.mapAttr.num];
#endif
        for(i=0; i<head.mapAttr.num; i++, mapAttrFile++, mapAttrNew++) {
            mapAttrNew->data = &data[(u32)mapAttrFile->data];
#ifdef BYTESWAPPING
            if(SwapData) {
                s32 j;
                for(j=0; j<mapAttrNew->dataLen; j++) {
                    byteswap_u16(&mapAttrNew->data[j]);
                }
            }
#endif
        }
    }
}

static void BitmapLoad(void)
{
    HSFBITMAP *bitmapFile;
    HSFBITMAP *bitmapTemp;
    HSFBITMAP *bitmapNew;
    HSFPALETTE *palette;
    void *dataP;
    s32 i;
    
    if(head.bitmap.num) {
#ifdef BYTESWAPPING
        HsfBitmap32b *bitmapFileReal = (HsfBitmap32b *)((u32)fileptr+head.bitmap.ofs);
        bitmapTemp = bitmapFile = BitmapTop = HsfAlloc(head.bitmap.num, sizeof(HSFBITMAP));
        for(i=0; i<head.bitmap.num; i++) {
            byteswap_hsfbitmap(&bitmapFileReal[i], &bitmapFile[i]);
        }
        bitmapNew = bitmapTemp;
        Model.bitmap = bitmapFile;
        Model.bitmapNum = head.bitmap.num;
        dataP = &bitmapFileReal[head.bitmap.num];
#else
        bitmapTemp = bitmapFile = (HSFBITMAP *)((u32)fileptr+head.bitmap.ofs);
        dataP = &bitmapFile[head.bitmap.num];
        for(i=0; i<head.bitmap.num; i++, bitmapFile++);
        bitmapNew = bitmapTemp;
        Model.bitmap = bitmapFile;
        Model.bitmapNum = head.bitmap.num;
        bitmapFile = (HSFBITMAP *)((u32)fileptr+head.bitmap.ofs);
        dataP = &bitmapFile[head.bitmap.num];
#endif
        for(i=0; i<head.bitmap.num; i++, bitmapFile++, bitmapNew++) {
            bitmapNew->name = SetName((u32 *)&bitmapFile->name);
            bitmapNew->dataFmt = bitmapFile->dataFmt;
            bitmapNew->pixSize = bitmapFile->pixSize;
            bitmapNew->sizeX = bitmapFile->sizeX;
            bitmapNew->sizeY = bitmapFile->sizeY;
            bitmapNew->palSize = bitmapFile->palSize;
            palette = SearchPalettePtr((u32)bitmapFile->palData);
            if(palette) {
                bitmapNew->palData = palette->data;
            }
            bitmapNew->data = (void *)((u32)dataP+(u32)bitmapFile->data);
#ifdef TARGET_PC
            mp5_prompts_patch_hsf_bitmap(bitmapNew);
            mp5_prompts_patch_hsf_world(bitmapNew, HsfNo);
            mp5_gcart_patch_hsf_bitmap(bitmapNew);
#endif
        }
    }
}

static void PaletteLoad(void)
{
    s32 i;
    s32 j;
    HSFPALETTE *paletteFile;
    HSFPALETTE *paletteTemp;
    HSFPALETTE *paletteNew;
    
    void *dataBase;
    u16 *dataTemp;
    u16 *data;
    
    if(head.palette.num) {
#ifdef BYTESWAPPING
        HsfPalette32b *paletteFileReal = (HsfPalette32b *)((u32)fileptr+head.palette.ofs);
        paletteTemp = paletteFile = HsfAlloc(head.palette.num, sizeof(HSFPALETTE));
        for(i=0; i<head.palette.num; i++) {
            byteswap_hsfpalette(&paletteFileReal[i], &paletteFile[i]);
        }
        Model.palette = paletteTemp;
        Model.paletteNum = head.palette.num;
        paletteNew = paletteTemp;
        dataBase = (u16 *)&paletteFileReal[head.palette.num];
#else
        paletteTemp = paletteFile = (HSFPALETTE *)((u32)fileptr+head.palette.ofs);
        dataBase = (u16 *)&paletteFile[head.palette.num];
        for(i=0; i<head.palette.num; i++, paletteFile++) {
            dataTemp = (u16 *)((u32)dataBase+(u32)paletteFile->data);
        }
        Model.palette = paletteTemp;
        Model.paletteNum = head.palette.num;
        paletteNew = paletteTemp;
        paletteFile = (HSFPALETTE *)((u32)fileptr+head.palette.ofs);
        dataBase = (u16 *)&paletteFile[head.palette.num];
#endif
        for(i=0; i<head.palette.num; i++, paletteFile++, paletteNew++) {
            dataTemp = (u16 *)((u32)dataBase+(u32)paletteFile->data);
            data = dataTemp;
            paletteNew->name = SetName((u32 *)&paletteFile->name);
            paletteNew->data = data;
            paletteNew->palSize = paletteFile->palSize;
            for(j=0; j<paletteFile->palSize; j++) {
                data[j] = data[j];
            }
        }
    }
}

char *MakeObjectName(char *name)
{
    static char buf[768];
    s32 index, numSeparate;
    char *nameP;
    numSeparate = 0;
    index = 0;
    nameP = name;
    while(*nameP) {
        if(*nameP == '-') {
            name = nameP+1;
            break;
        }
        nameP++;
    }
    while(*name) {
        if(numSeparate != 0) {
            break;
        }
        if(*name == '_' && !isalpha(name[1])) {
            numSeparate++;
            break;
        }
        buf[index] = name[0];
        name++;
        index++;
    }
    buf[index] = '\0';
    return buf;
}

s32 CmpObjectName(const char *name1, const char *name2)
{
    s32 temp = 0;
    return strcmp(name1, name2);
}

static inline char *MotionGetName(HSFTRACK *track)
{
    char *ret;
    if(DicStringTable) {
        ret = &DicStringTable[track->target];
    } else {
        ret = GetMotionString(&track->target);
    }
    return ret;
}

static inline s32 FindObjectName(char *name)
{
    s32 i;
    HSFOBJECT *object;
    
    object = objtop;
    for(i=0; i<head.object.num; i++, object++) {
        if(!CmpObjectName(object->name, name)) {
            return i;
        }
    }
    return -1;
}

static inline s32 FindClusterName(char *name)
{
    s32 i;
    HSFCLUSTER *cluster;
    
    cluster = ClusterTop;
    for(i=0; i<head.cluster.num; i++, cluster++) {
        if(!strcmp(cluster->name[0], name)) {
            return i;
        }
    }
    return -1;
}

static inline s32 FindMotionClusterName(char *name)
{
    s32 i;
    HSFCLUSTER *cluster;
    
    cluster = MotionModel->cluster;
    for(i=0; i<MotionModel->clusterNum; i++, cluster++) {
        if(!strcmp(cluster->name[0], name)) {
            return i;
        }
    }
    return -1;
}

static inline s32 FindAttributeName(char *name)
{
    s32 i;
    HSFATTRIBUTE *attribute;
    
    attribute = AttributeTop;
    for(i=0; i<head.attribute.num; i++, attribute++) {
        if(!attribute->name) {
            continue;
        }
        if(!strcmp(attribute->name, name)) {
            return i;
        }
    }
    return -1;
}

static inline s32 FindMotionAttributeName(char *name)
{
    s32 i;
    HSFATTRIBUTE *attribute;
    
    attribute = MotionModel->attribute;
    for(i=0; i<MotionModel->attributeNum; i++, attribute++) {
        if(!attribute->name) {
            continue;
        }
        if(!strcmp(attribute->name, name)) {
            return i;
        }
    }
    return -1;
}

#ifdef BYTESWAPPING
/* key data stays in the file buffer: swap in place, once */
static void ByteSwapCurveData(HSFTRACK *track, s32 floatsPerKey)
{
    if(!SwapData) {
        return;
    }
    HsfSwapU32Bulk(track->data, track->numKeyframes * floatsPerKey);
}
#endif

static inline void MotionLoadTransform(HSFTRACK *track, void *data)
{
    float *stepData;
    float *linearData;
    float *bezierData;
    HSFTRACK *outTrack;
    char *name;
    s32 dataNum;
    outTrack = track;
    name = MotionGetName(track);
    if(objtop) {
        outTrack->target = FindObjectName(name);
    }
    dataNum = track->dataNum;
    switch(track->curveType) {
        case HSF_CURVE_STEP:
        {
            stepData = (float *)((u32)data+(u32)track->data);
            outTrack->data = stepData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_LINEAR:
        {
            linearData = (float *)((u32)data+(u32)track->data);
            outTrack->data = linearData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_BEZIER:
        {
            bezierData = (float *)((u32)data+(u32)track->data);
            outTrack->data = bezierData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 4);
#endif
        }
        break;
        
        case HSF_CURVE_CONST:
            break;
    }
}

static inline void MotionLoadCluster(HSFTRACK *track, void *data)
{
    s32 dataNum;
    float *stepData;
    float *linearData;
    float *bezierData;
    HSFTRACK *outTrack;
    char *name;
    
    outTrack = track;
    name = SetMotionName(&track->target);
    if(!MotionOnly) {
        outTrack->cluster = FindClusterName(name);
    } else {
        outTrack->cluster = FindMotionClusterName(name);
    }
    dataNum = track->dataNum;
    (void)outTrack;
    switch(track->curveType) {
        case HSF_CURVE_STEP:
        {
            stepData = (float *)((u32)data+(u32)track->data);
            outTrack->data = stepData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_LINEAR:
        {
            linearData = (float *)((u32)data+(u32)track->data);
            outTrack->data = linearData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_BEZIER:
        {
            bezierData = (float *)((u32)data+(u32)track->data);
            outTrack->data = bezierData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 4);
#endif
        }
        break;
        
        case HSF_CURVE_CONST:
            break;
    }
}

static inline void MotionLoadClusterWeight(HSFTRACK *track, void *data)
{
    s32 dataNum;
    float *stepData;
    float *linearData;
    float *bezierData;
    HSFTRACK *outTrack;
    char *name;
    
    outTrack = track;
    name = SetMotionName(&track->target);
    if(!MotionOnly) {
        outTrack->cluster = FindClusterName(name);
    } else {
        outTrack->cluster = FindMotionClusterName(name);
    }
    dataNum = track->dataNum;
    (void)outTrack;
    switch(track->curveType) {
        case HSF_CURVE_STEP:
        {
            stepData = (float *)((u32)data+(u32)track->data);
            outTrack->data = stepData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_LINEAR:
        {
            linearData = (float *)((u32)data+(u32)track->data);
            outTrack->data = linearData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_BEZIER:
        {
            bezierData = (float *)((u32)data+(u32)track->data);
            outTrack->data = bezierData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 4);
#endif
        }
        break;
        
        case HSF_CURVE_CONST:
            break;
    }
}

static inline void MotionLoadMaterial(HSFTRACK *track, void *data)
{
    float *stepData;
    float *linearData;
    float *bezierData;
    s32 dataNum;
    HSFTRACK *outTrack;
    outTrack = track;
    dataNum = track->dataNum;
    switch(track->curveType) {
        case HSF_CURVE_STEP:
        {
            stepData = (float *)((u32)data+(u32)track->data);
            outTrack->data = stepData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_LINEAR:
        {
            linearData = (float *)((u32)data+(u32)track->data);
            outTrack->data = linearData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_BEZIER:
        {
            bezierData = (float *)((u32)data+(u32)track->data);
            outTrack->data = bezierData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 4);
#endif
        }
        break;
        
        case HSF_CURVE_CONST:
            break;
    }
}

static inline void MotionLoadAttribute(HSFTRACK *track, void *data)
{
    HSFBITMAPKEY *fileBitmap;
    HSFBITMAPKEY *newBitmap;
    s32 i;
    float *stepData;
    float *linearData;
    float *bezierData;
    HSFTRACK *outTrack;
    char *name;
    outTrack = track;
    if(outTrack->cluster != -1) {
        name = SetMotionName(&track->target);
        if(!MotionOnly) {
            outTrack->attrIdx = FindAttributeName(name);
        } else {
            outTrack->attrIdx = FindMotionAttributeName(name);
        }
    }
    
    switch(track->curveType) {
        case HSF_CURVE_STEP:
        {
            stepData = (float *)((u32)data+(u32)track->data);
            outTrack->data = stepData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_LINEAR:
        {
            linearData = (float *)((u32)data+(u32)track->data);
            outTrack->data = linearData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 2);
#endif
        }
        break;
        
        case HSF_CURVE_BEZIER:
        {
            bezierData = (float *)((u32)data+(u32)track->data);
            outTrack->data = bezierData;
#ifdef BYTESWAPPING
            ByteSwapCurveData(outTrack, 4);
#endif
        }
        break;
        
        case HSF_CURVE_BITMAP:
        {
#ifdef BYTESWAPPING
            HsfBitmapKey32b *fileBitmapReal = (HsfBitmapKey32b *)((u32)data+(u32)track->data);
            newBitmap = fileBitmap = track->dataTop = HsfAlloc(track->numKeyframes, sizeof(HSFBITMAPKEY));
#else
            newBitmap = fileBitmap = (HSFBITMAPKEY *)((u32)data+(u32)track->data);
#endif
            outTrack->data = fileBitmap;
            for(i=0; i<outTrack->numKeyframes; i++, fileBitmap++, newBitmap++) {
#ifdef BYTESWAPPING
                byteswap_hsfbitmapkey(&fileBitmapReal[i], newBitmap);
#endif
                newBitmap->data = SearchBitmapPtr((s32)fileBitmap->data);
            }
        }
        break;
        case HSF_CURVE_CONST:
            break;
    }
}

static void MotionLoad(void)
{
    HSFMOTION *fileMotion;
    HSFMOTION *tempMotion;
    HSFMOTION *newMotion;
    HSFTRACK *trackStart;
    void *trackData;
    s32 i;
    
    MotionOnly = FALSE;
    MotionModel = NULL;
    if(head.motion.num) {
#ifdef BYTESWAPPING
        HsfMotion32b *fileMotionReal = (HsfMotion32b *)((u32)fileptr+head.motion.ofs);
        HsfTrack32b *trackStartReal;
        tempMotion = fileMotion = HsfAlloc(head.motion.num, sizeof(HSFMOTION));
        for(i=0; i<head.motion.num; i++) {
            byteswap_hsfmotion(&fileMotionReal[i], &fileMotion[i]);
        }
        newMotion = tempMotion;
        Model.motion = newMotion;
        Model.motionNum = fileMotion->numTracks;
        trackStartReal = (HsfTrack32b *)&fileMotionReal[head.motion.num];
        trackStart = HsfAlloc(fileMotion->numTracks, sizeof(HSFTRACK));
        trackData = &trackStartReal[fileMotion->numTracks];
        for(i=0; i<fileMotion->numTracks; i++) {
            byteswap_hsftrack(&trackStartReal[i], &trackStart[i]);
        }
#else
        tempMotion = fileMotion = (HSFMOTION *)((u32)fileptr+head.motion.ofs);
        newMotion = tempMotion;
        Model.motion = newMotion;
        Model.motionNum = fileMotion->numTracks;
        trackStart = (HSFTRACK *)&fileMotion[head.motion.num];
        trackData = &trackStart[fileMotion->numTracks];
#endif
        newMotion->track = trackStart;
        for(i=0; i<(s32)fileMotion->numTracks; i++) {
            switch(trackStart[i].type) {
                case HSF_TRACK_TRANSFORM:
                case HSF_TRACK_MORPH:
                    MotionLoadTransform(&trackStart[i], trackData);
                    break;
                    
                case HSF_TRACK_CLUSTER:
                    MotionLoadCluster(&trackStart[i], trackData);
                    break;
                    
                case HSF_TRACK_CLUSTER_WEIGHT:
                    MotionLoadClusterWeight(&trackStart[i], trackData);
                    break;
                    
                case HSF_TRACK_MATERIAL:
                    MotionLoadMaterial(&trackStart[i], trackData);
                    break;
                    
                case HSF_TRACK_ATTRIBUTE:
                    MotionLoadAttribute(&trackStart[i], trackData);
                    break;
                    
                default:
                    break;
            }
        }
    }
    //HACK: Bump register of i to r31
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
}

static void MatrixLoad(void)
{
    HSFMATRIX *matrixFile;
    
    if(head.matrix.num) {
#ifdef BYTESWAPPING
        if(head.matrix.num > 1) {
            OSReport("MORE THAN ONE MATRIX, FIX PARSING!\n");
        }
        matrixFile = HsfAlloc(head.matrix.num, sizeof(HSFMATRIX));
        if(SwapData) {
            byteswap_hsfmatrix((HsfMatrix32b *)((u32)fileptr+head.matrix.ofs), matrixFile);
        } else {
            byteswap_hsfmatrix_nodata((HsfMatrix32b *)((u32)fileptr+head.matrix.ofs), matrixFile);
        }
#else
        matrixFile = (HSFMATRIX *)((u32)fileptr+head.matrix.ofs);
        matrixFile->data = (Mtx *)((u32)fileptr+head.matrix.ofs+sizeof(HSFMATRIX));
#endif
        Model.matrix = matrixFile;
        Model.matrixNum = head.matrix.num;
    }
}

static s32 SearchObjectSetName(HSFDATA *data, char *name)
{
    HSFOBJECT *object = data->object;
    s32 i;
    for(i=0; i<data->objectNum; i++, object++) {
        if(!CmpObjectName(object->name, name)) {
            return i;
        }
    }
    OSReport("Search Object Error %s\n", name);
    return -1;
}

static HSFBUFFER *SearchVertexPtr(s32 id)
{
    HSFBUFFER *vertex; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    vertex = vtxtop;
#else
    vertex = (HSFBUFFER *)((u32)fileptr+head.vertex.ofs);
#endif
    vertex += id;
    return vertex;
}

static HSFBUFFER *SearchNormalPtr(s32 id)
{
    HSFBUFFER *normal; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    normal = NormalTop;
#else
    normal = (HSFBUFFER *)((u32)fileptr+head.normal.ofs);
#endif
    normal += id;
    return normal;
}

static HSFBUFFER *SearchStPtr(s32 id)
{
    HSFBUFFER *st; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    st = StTop;
#else
    st = (HSFBUFFER *)((u32)fileptr+head.st.ofs);
#endif
    st += id;
    return st;
}

static HSFBUFFER *SearchColorPtr(s32 id)
{
    HSFBUFFER *color; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    color = ColorTop;
#else
    color = (HSFBUFFER *)((u32)fileptr+head.color.ofs);
#endif
    color += id;
    return color;
}

static HSFBUFFER *SearchFacePtr(s32 id)
{
    HSFBUFFER *face; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    face = FaceTop;
#else
    face = (HSFBUFFER *)((u32)fileptr+head.face.ofs);
#endif
    face += id;
    return face;
}

static HSFCENV *SearchCenvPtr(s32 id)
{
    HSFCENV *cenv; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    cenv = CenvTop;
#else
    cenv = (HSFCENV *)((u32)fileptr+head.cenv.ofs);
#endif
    cenv += id;
    return cenv;
}

static HSFPART *SearchPartPtr(s32 id)
{
    HSFPART *part; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    part = PartTop;
#else
    part = (HSFPART *)((u32)fileptr+head.part.ofs);
#endif
    part += id;
    return part;
}

static HSFPALETTE *SearchPalettePtr(s32 id)
{
    HSFPALETTE *palette; 
    if(id == -1) {
        return NULL;
    }
    palette = Model.palette;
    palette += id;
    return palette;
}

static HSFBITMAP *SearchBitmapPtr(s32 id)
{
    HSFBITMAP *bitmap; 
    if(id == -1) {
        return NULL;
    }
#ifdef BYTESWAPPING
    bitmap = BitmapTop;
#else
    bitmap = (HSFBITMAP *)((u32)fileptr+head.bitmap.ofs);
#endif
    bitmap += id;
    return bitmap;
}

static char *GetString(u32 *strOfs)
{
    char *ret = &StringTable[*strOfs];
    return ret;
}

static char *GetMotionString(u16 *strOfs)
{
    char *ret = &StringTable[*strOfs];
    return ret;
}
#ifdef BYTESWAPPING
/* Frees everything LoadHSF allocated for hsf: the converted tables, the HSFDATA and the file buffer
   (the original code frees the file buffer, which was the HSFDATA). */
void KillHSF(HSFDATA *hsf)
{
    void *fileData = hsf->fileData;
    HuMemDirectFreeNum(HEAP_MODEL, (u32)hsf);
    HuMemDirectFree(hsf);
    if(fileData) {
        HuMemDirectFree(fileData);
    }
}
#endif

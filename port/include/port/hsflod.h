/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Port: cheaper triangle lists for skinned meshes, see src/game/hsflod.c */
#ifndef PORT_HSFLOD_H
#define PORT_HSFLOD_H
#include "game/hu3d.h"
#define HSFLOD_SHADOW 5                 /* lv[5], lv[6]: for the shadow map */
#define HSFLOD_LEVELS 7
typedef struct HsfLodLevel_s {
    HSFBUFFER *face;                    /* one face a list, for FaceDraw's loop; NULL: level not made */
    HSFDRAWDATA *draw;
    void *dl;
    float err;                          /* how far the surface moved, in the object's units */
    u32 tris, vtx;
} HSFLODLEVEL;
typedef struct HsfLod_s {
    float radius;
    HSFLODLEVEL lv[HSFLOD_LEVELS];
} HSFLOD;
struct HsfLod_s *Hu3DLodMake(const HSFDATA *hsf, const HSFOBJECT *obj, const HSFCONSTDATA *info, BOOL posIdxF);
void Hu3DLodSceneEnd(void);
BOOL Hu3DLodReady(const struct HsfLod_s *lod);
const HSFLODLEVEL *Hu3DLodPick(const struct HsfLod_s *lod, const HU3DDRAWOBJ *drawObj, const HuVecF *at, BOOL shadowF, float th, float lines, u8 *last);
#endif

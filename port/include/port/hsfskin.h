/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Skinned HSF meshes on the GPU (src/game/hsfskin.c; switch MP5_GPU_SKIN, default 1).
 *
 * The game's way: the CPU writes every vertex and normal of an enveloped mesh again in every picture; the renderer then decodes, copies
 * and uploads them, twice with the shadow map.  Here the display lists are drawn from the bind pose (mesh.vtxtop / normtop), which never
 * changes, so they become static vertex buffers, and only the bone matrices are sent.  Per mesh, decided when its lists are made:
 *   STILL    no vertex hangs on a bone (eyes, buttons, hats: 3601 of the disc's 4558 enveloped meshes): it is simply not rewritten;
 *   RIGID    every vertex hangs on one and the same bone: drawn as an ordinary mesh with that bone's matrix, no new shader;
 *   PALETTE  up to HSFSKIN_BONES bones, up to 4 a vertex: bones and weight come from the extra attribute TEX7 (index = position index, the
 *            last u16 of each vertex of the lists), the matrices from the XF bone bank, the blend is made by the vertex shader
 *            (vgx_shadergen.cpp, VsKey::perVtxPos 9..12).
 * Anything else (shape or cluster deformation, bump mapping, vertices read by game code) stays with the CPU. */
#ifndef PORT_HSFSKIN_H
#define PORT_HSFSKIN_H

#include "game/hsfformat.h"
#include "game/hu3d.h"

#define HSFSKIN_BONES 64
enum { HSFSKIN_NONE, HSFSKIN_STILL, HSFSKIN_RIGID, HSFSKIN_PALETTE };

typedef struct HsfSkin_s {
    u8 kind;
    u8 cpu;       /* handed back to the CPU for good (game code reads or changes the vertices) */
    u8 four;      /* PALETTE: some vertex has 3 or 4 weights */
    u8 boneNum;
    u8 dirty;     /* the bone matrices have changed since pal[] was made */
    u16 meshNo;   /* number of the mesh among the model's meshes: which inverse bind matrices are its own */
    u16 objNo;
    u8 bank;            /* hsfdirect.inc: where the renderer keeps the bones it was sent last */
    u32 pose;           /* number of the pose in pal[]; no two poses of any mesh share one */
    HSFMATRIX *mtxP;
    HuVecF *vtx, *nrm;  /* the bind pose */
    float *bind;        /* PALETTE: two floats a position */
    s16 bone[HSFSKIN_BONES]; /* object number, -1: identity (vertices that hang on nothing) */
    float (*ball)[4];   /* per bone: a ball round its vertices in the bind pose */
    Mtx inv;            /* of the mesh object's own matrix */
    float scale;        /* hsfcrowd.inc: size of the first bone against the object's matrix, for the choice of a level; 0: 1 */
    Mtx *pal;           /* bind pose -> skinned, both in the mesh's space */
} HSFSKIN;

/* MDObjMesh, after the lists of an object are made: decides, builds the tables, adds TEX7 to the lists. */
void Hu3DGpuSkinMake(HSFDATA *hsf, HSFOBJECT *obj, HSFCONSTDATA *cd, u32 mallocNo);
/* do lists over this mesh's vertices end each vertex with the position index once more (TEX7)?  Asked by whoever makes other lists for it. */
static inline int Hu3DGpuSkinWide(const HSFCONSTDATA *cd) { return cd->skin && cd->skin->kind == HSFSKIN_PALETTE; }

/* EnvelopeProc, new pose in hsf->matrix: marks the palettes, returns how many meshes still need the CPU's pass. */
int Hu3DGpuSkinPose(HSFDATA *hsf);
/* does the CPU's pass leave this mesh out? */
static inline int Hu3DGpuSkinSkips(const HSFOBJECT *obj)
{
    const HSFSKIN *s = obj->constData ? ((const HSFCONSTDATA *)obj->constData)->skin : 0;
    return s && !s->cpu;
}
/* the record of a mesh that must be DRAWN from the bind pose now (RIGID, PALETTE), else NULL; its pal[] is up to date */
HSFSKIN *Hu3DGpuSkinDraw(const HSFOBJECT *obj);
/* whoever writes pal[] itself (hsfrig.inc) calls this after it: hsfdirect.inc sends the bones only when the pose has a new number */
void Hu3DGpuSkinPosed(HSFSKIN *s);
/* FALSE: no vertex of the mesh can be inside; the planes are |x| <= tw * d, |y| <= th * d, nearZ <= d <= farZ, d = -z, after mtx */
int Hu3DGpuSkinInside(const HSFSKIN *s, const Mtx mtx, float tw, float th, float nearZ, float farZ);
void Hu3DGpuSkinSend(const HSFSKIN *s);  /* the bone matrices, into the command stream */
u32 Hu3DGpuSkinMode(const HSFSKIN *s);   /* the mode word (XF register 0x1007); 0 for NULL */
/* Game code that reads (or writes) the skinned vertices of a mesh calls this first: from then on the CPU skins it, starting now. */
void Hu3DGpuSkinCpu(HSFOBJECT *obj);

/* EnvelopeExec.c */
void Hu3DSkinCpuPass(const HSFSKIN *skin, HSFOBJECT *obj, HuVecF *vtx, HuVecF *nrm); /* in place now; vtx / nrm: into these instead */

#endif

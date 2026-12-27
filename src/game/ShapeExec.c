#include "game/ShapeExec.h"
#include "game/EnvelopeExec.h"
#ifdef TARGET_PC
#include <stdlib.h>
#include <string.h>
#endif
#ifdef TARGET_PC
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif

/* Linearly blend count Vecs: dst = src0 + weight * (src1 - src0). src0 may alias dst. */
static void ShapeBlendVecArray(Vec *dst, const Vec *src0, const Vec *src1, float weight, s32 count) {
    if (count <= 0) {
        return;
    }
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    {
        float *d = &dst[0].x;
        const float *s0 = &src0[0].x;
        const float *s1 = &src1[0].x;
        s32 nfloats = count * 3;
        s32 k = 0;
        for (; k + 4 <= nfloats; k += 4) {
            float32x4_t vs0 = vld1q_f32(s0 + k);
            float32x4_t vs1 = vld1q_f32(s1 + k);
            float32x4_t vd = vmlaq_n_f32(vs0, vsubq_f32(vs1, vs0), weight);
            vst1q_f32(d + k, vd);
        }
        for (; k < nfloats; k++) {
            d[k] = s0[k] + weight * (s1[k] - s0[k]);
        }
    }
#else
    for (s32 i = 0; i < count; i++) {
        dst[i].x = src0[i].x + weight * (src1[i].x - src0[i].x);
        dst[i].y = src0[i].y + weight * (src1[i].y - src0[i].y);
        dst[i].z = src0[i].z + weight * (src1[i].z - src0[i].z);
    }
#endif
}
#endif

static void SetShapeMain(HSFOBJECT *arg0) {
    HSFBUFFER *temp_r28;
    HSFBUFFER *temp_r30;
    float var_f30;
    float var_f31;
    s32 temp_r27;
#ifndef TARGET_PC
    s32 var_r29;
#endif
    s32 var_r26;
    s32 i;

    if (arg0->mesh.shapeType == 2) {
        var_f30 = 0.0f;
        for (i = 0; i < arg0->mesh.shapeNum; i++) {
            var_f30 += arg0->mesh.mesh.morphWeight[i];
        }
        temp_r30 = *arg0->mesh.shape;
#ifdef TARGET_PC
        if (temp_r30->count > 0) {
            memcpy(Vertextop, temp_r30->data, (size_t)temp_r30->count * sizeof(Vec));
        }
#else
        for (i = 0; i < temp_r30->count; i++) {
            Vertextop[i].x = ((Vec*) temp_r30->data)[i].x;
            Vertextop[i].y = ((Vec*) temp_r30->data)[i].y;
            Vertextop[i].z = ((Vec*) temp_r30->data)[i].z;
        }
#endif
        for (i = 0; i < arg0->mesh.shapeNum; i++) {
            temp_r30 = arg0->mesh.shape[i];
            var_f31 = arg0->mesh.mesh.morphWeight[i];
            if (var_f31 < 0.0f) {
                var_f31 = 0.0f;
            } else if (var_f30 > 1.0f) {
                var_f31 /= var_f30;
            }
#ifdef TARGET_PC
            if (var_f31 == 0.0f) {
                continue;
            }
            ShapeBlendVecArray(Vertextop, Vertextop, (const Vec*) temp_r30->data, var_f31, temp_r30->count);
#else
            for (var_r29 = 0; var_r29 < temp_r30->count; var_r29++) {
                Vertextop[var_r29].x += var_f31 * (((Vec*) temp_r30->data)[var_r29].x - Vertextop[var_r29].x);
                Vertextop[var_r29].y += var_f31 * (((Vec*) temp_r30->data)[var_r29].y - Vertextop[var_r29].y);
                Vertextop[var_r29].z += var_f31 * (((Vec*) temp_r30->data)[var_r29].z - Vertextop[var_r29].z);
            }
#endif
        }
    } else {
        temp_r27 = arg0->mesh.mesh.baseMorph;
        var_r26 = temp_r27 + 1;
        if (var_r26 >= arg0->mesh.shapeNum) {
            var_r26 = temp_r27;
        }
        var_f31 = arg0->mesh.mesh.baseMorph - temp_r27;
        temp_r30 = arg0->mesh.shape[temp_r27];
        temp_r28 = arg0->mesh.shape[var_r26];
#ifdef TARGET_PC
        if (var_f31 == 0.0f || var_r26 == temp_r27) {
            if (temp_r30->count > 0) {
                memcpy(Vertextop, temp_r30->data, (size_t)temp_r30->count * sizeof(Vec));
            }
        } else {
            ShapeBlendVecArray(Vertextop, (const Vec*) temp_r30->data, (const Vec*) temp_r28->data, var_f31, temp_r30->count);
        }
#else
        for (i = 0; i < temp_r30->count; i++) {
            Vertextop[i].x = ((Vec*) temp_r30->data)[i].x + var_f31 * (((Vec*) temp_r28->data)[i].x - ((Vec*) temp_r30->data)[i].x);
            Vertextop[i].y = ((Vec*) temp_r30->data)[i].y + var_f31 * (((Vec*) temp_r28->data)[i].y - ((Vec*) temp_r30->data)[i].y);
            Vertextop[i].z = ((Vec*) temp_r30->data)[i].z + var_f31 * (((Vec*) temp_r28->data)[i].z - ((Vec*) temp_r30->data)[i].z);
        }
#endif
    }
}

#ifdef TARGET_PC
/* MP5_LAZY_SETTLE: blend into a scratch buffer first; a shape that did not move must not make Hu3DExec wait for the last picture */
static int ShapeUnchanged(HSFOBJECT *obj)
{
    static Vec *scratch;
    static s32 cap;
    s32 n = obj->mesh.vertex->count;
    s32 i;

    for (i = 0; i < obj->mesh.shapeNum; i++) {
        if (((HSFBUFFER *)obj->mesh.shape[i])->count > n) {
            return 0; /* writes past the vertex buffer: leave it to the in-place pass */
        }
    }
    if (n > cap) {
        Vec *p = realloc(scratch, n * sizeof(Vec));
        if (!p) {
            return 0;
        }
        scratch = p;
        cap = n;
    }
    memcpy(scratch, obj->mesh.vertex->data, n * sizeof(Vec)); /* what the pass does not write stays */
    Vertextop = scratch;
    SetShapeMain(obj);
    return memcmp(scratch, obj->mesh.vertex->data, n * sizeof(Vec)) == 0;
}
#endif

void ShapeProc(HSFDATA *hsf) {
    HSFOBJECT *var_r31;
    s32 i;

    var_r31 = hsf->object;
    for (i = 0; i < hsf->objectNum; i++, var_r31++) {
        if (var_r31->type == 2 && var_r31->mesh.shapeNum != 0) {
#ifdef TARGET_PC
            if (Hu3DLazyOn && ShapeUnchanged(var_r31)) {
                var_r31->mesh.writeNum++; /* same vertices as in the buffer: nothing written, nothing to wait for */
                continue;
            }
            Hu3DSettle(HU3D_SETTLE_SHAPE);
#endif
            Vertextop = var_r31->mesh.vertex->data;
            SetShapeMain(var_r31);
            DCStoreRange(Vertextop, var_r31->mesh.vertex->count * sizeof(Vec));
            var_r31->mesh.writeNum++;
        }
    }
}

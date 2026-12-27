#include "game/ClusterExec.h"
#include "game/EnvelopeExec.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#ifdef TARGET_PC
#include <stdlib.h>
#include <string.h>
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif

/* Linearly blend count contiguous Vecs: dst = src0 + weight * (src1 - src0). src0 may alias dst. */
static void ClusterBlendVecArray(Vec *dst, const Vec *src0, const Vec *src1, float weight, u32 count) {
    if (count == 0) {
        return;
    }
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    {
        float *d = &dst[0].x;
        const float *s0 = &src0[0].x;
        const float *s1 = &src1[0].x;
        u32 nfloats = count * 3;
        u32 k = 0;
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
    for (u32 k = 0; k < count; k++) {
        dst[k].x = src0[k].x + weight * (src1[k].x - src0[k].x);
        dst[k].y = src0[k].y + weight * (src1[k].y - src0[k].y);
        dst[k].z = src0[k].z + weight * (src1[k].z - src0[k].z);
    }
#endif
}
#endif

float GetClusterCurve(HSFTRACK *arg0, float arg1) {
    float *var_r30;

    switch (arg0->curveType) {
        case 1:
            return GetLinear(arg0->numKeyframes, arg0->data, arg1);
        case 2:
            return GetBezier(arg0->numKeyframes, arg0, arg1);
        case 4:
            var_r30 = &arg0->value;
            return *var_r30;
    }
    return 0.0f;
}

float GetClusterWeightCurve(HSFTRACK *arg0, float arg1) {
    float *var_r30;

    switch (arg0->curveType) {
        case 1:
            return GetLinear(arg0->numKeyframes, arg0->data, arg1);
        case 2:
            return GetBezier(arg0->numKeyframes, arg0, arg1);
        case 4:
            var_r30 = &arg0->value;
            return *var_r30;
    }
    return 0.0f;
}

void SetClusterMain(HSFCLUSTER *arg0) {
    float var_f30;
    float var_f31;
    s32 temp_r24;
    s32 temp_r29;
    u16 *var_r28;
    s32 var_r23;
    s32 i;
    s32 j;
    HSFBUFFER *temp_r25;
    HSFPART *temp_r27;
    HSFBUFFER *temp_r30;

    temp_r27 = arg0->part;
    if (arg0->vertexNum != 0) {
#ifdef TARGET_PC
        u32 num = temp_r27->num;
        u32 base = 0;
        BOOL contiguous = FALSE;
        if (num > 0) {
            const u16 *idx = temp_r27->vertex;
            base = idx[0];
            contiguous = TRUE;
            for (u32 k = 1; k < num; k++) {
                if (idx[k] != base + k) {
                    contiguous = FALSE;
                    break;
                }
            }
        }
#endif
        if (arg0->type == 2) {
            var_r28 = temp_r27->vertex;
            temp_r30 = *arg0->vertex;
            var_f30 = 0.0f;
            for (i = 0; i < arg0->vertexNum; i++) {
                var_f30 += arg0->weight[i];
            }
#ifdef TARGET_PC
            if (contiguous) {
                memcpy(&Vertextop[base], temp_r30->data, (size_t)num * sizeof(Vec));
            } else {
                for (i = 0; i < (s32)num; i++, var_r28++) {
                    temp_r29 = *var_r28;
                    Vertextop[temp_r29].x = ((Vec*) temp_r30->data)[i].x;
                    Vertextop[temp_r29].y = ((Vec*) temp_r30->data)[i].y;
                    Vertextop[temp_r29].z = ((Vec*) temp_r30->data)[i].z;
                }
            }
#else
            for (i = 0; i < temp_r27->num; i++, var_r28++) {
                temp_r29 = *var_r28;
                Vertextop[temp_r29].x = ((Vec*) temp_r30->data)[i].x;
                Vertextop[temp_r29].y = ((Vec*) temp_r30->data)[i].y;
                Vertextop[temp_r29].z = ((Vec*) temp_r30->data)[i].z;
            }
#endif
            for (i = 1; i < arg0->vertexNum; i++) {
                temp_r30 = arg0->vertex[i];
                var_r28 = temp_r27->vertex;
                var_f31 = arg0->weight[i];
                if (var_f31 < 0.0f) {
                    var_f31 = 0.0f;
                } else if (var_f30 > 1.0f) {
                    var_f31 /= var_f30;
                }
#ifdef TARGET_PC
                if (var_f31 == 0.0f) {
                    continue;
                }
                if (contiguous) {
                    ClusterBlendVecArray(&Vertextop[base], &Vertextop[base], (const Vec*) temp_r30->data, var_f31, num);
                } else {
                    for (j = 0; j < (s32)num; j++, var_r28++) {
                        temp_r29 = *var_r28;
                        Vertextop[temp_r29].x += var_f31 * (((Vec*) temp_r30->data)[j].x - Vertextop[temp_r29].x);
                        Vertextop[temp_r29].y += var_f31 * (((Vec*) temp_r30->data)[j].y - Vertextop[temp_r29].y);
                        Vertextop[temp_r29].z += var_f31 * (((Vec*) temp_r30->data)[j].z - Vertextop[temp_r29].z);
                    }
                }
#else
                for (j = 0; j < temp_r27->num; j++, var_r28++) {
                    temp_r29 = *var_r28;
                    Vertextop[temp_r29].x += var_f31 * (((Vec*) temp_r30->data)[j].x - Vertextop[temp_r29].x);
                    Vertextop[temp_r29].y += var_f31 * (((Vec*) temp_r30->data)[j].y - Vertextop[temp_r29].y);
                    Vertextop[temp_r29].z += var_f31 * (((Vec*) temp_r30->data)[j].z - Vertextop[temp_r29].z);
                }
#endif
            }
            return;
        }
        temp_r24 = arg0->index;
        var_r23 = temp_r24 + 1;
        if (var_r23 >= arg0->vertexNum) {
            var_r23 = temp_r24;
        }
        var_f31 = arg0->index - temp_r24;
        temp_r30 = arg0->vertex[temp_r24];
        temp_r25 = arg0->vertex[var_r23];
        var_r28 = temp_r27->vertex;
#ifdef TARGET_PC
        if (contiguous) {
            if (var_f31 == 0.0f || var_r23 == temp_r24) {
                memcpy(&Vertextop[base], temp_r30->data, (size_t)num * sizeof(Vec));
            } else {
                ClusterBlendVecArray(&Vertextop[base], (const Vec*) temp_r30->data, (const Vec*) temp_r25->data, var_f31, num);
            }
        } else if (var_f31 == 0.0f || var_r23 == temp_r24) {
            for (i = 0; i < (s32)num; i++, var_r28++) {
                temp_r29 = *var_r28;
                Vertextop[temp_r29].x = ((Vec*) temp_r30->data)[i].x;
                Vertextop[temp_r29].y = ((Vec*) temp_r30->data)[i].y;
                Vertextop[temp_r29].z = ((Vec*) temp_r30->data)[i].z;
            }
        } else {
            for (i = 0; i < (s32)num; i++, var_r28++) {
                temp_r29 = *var_r28;
                Vertextop[temp_r29].x = ((Vec*) temp_r30->data)[i].x + var_f31 * (((Vec*) temp_r25->data)[i].x - ((Vec*) temp_r30->data)[i].x);
                Vertextop[temp_r29].y = ((Vec*) temp_r30->data)[i].y + var_f31 * (((Vec*) temp_r25->data)[i].y - ((Vec*) temp_r30->data)[i].y);
                Vertextop[temp_r29].z = ((Vec*) temp_r30->data)[i].z + var_f31 * (((Vec*) temp_r25->data)[i].z - ((Vec*) temp_r30->data)[i].z);
            }
        }
#else
        for (i = 0; i < temp_r27->num; i++, var_r28++) {
            temp_r29 = *var_r28;
            Vertextop[temp_r29].x = ((Vec*) temp_r30->data)[i].x + var_f31 * (((Vec*) temp_r25->data)[i].x - ((Vec*) temp_r30->data)[i].x);
            Vertextop[temp_r29].y = ((Vec*) temp_r30->data)[i].y + var_f31 * (((Vec*) temp_r25->data)[i].y - ((Vec*) temp_r30->data)[i].y);
            Vertextop[temp_r29].z = ((Vec*) temp_r30->data)[i].z + var_f31 * (((Vec*) temp_r25->data)[i].z - ((Vec*) temp_r30->data)[i].z);
        }
#endif
    }
}

#ifdef TARGET_PC
static BOOL ClusterUnchanged(HSFCLUSTER *cluster, HSFOBJECT *obj)
{
    static Vec *scratch;
    static s32 cap;
    const s32 n = obj->mesh.vertex->count;
    const HSFPART *part = cluster->part;
    u32 i;

    if (n <= 0) {
        return FALSE;
    }
    if (n > cap) {
        Vec *p = realloc(scratch, n * sizeof(Vec));
        if (!p) {
            return FALSE;
        }
        scratch = p;
        cap = n;
    }
    if (cluster->vertexNum != 0) {
        for (i = 0; i < part->num; i++) {
            if (part->vertex[i] >= n) {
                return FALSE; /* writes past the vertex buffer: leave it to the pass itself */
            }
        }
    }
    memcpy(scratch, obj->mesh.vertex->data, n * sizeof(Vec)); /* what the cluster does not move stays */
    Vertextop = scratch;
    SetClusterMain(cluster);
    return memcmp(scratch, obj->mesh.vertex->data, n * sizeof(Vec)) == 0;
}
#endif

void ClusterProc(HU3DMODEL *arg0) {
    s32 temp_r24;
    s32 i;
    s32 j;
#ifndef TARGET_PC
    s32 k;
#endif
    HSFDATA *temp_r27;
    HSFDATA *temp_r23;
    HU3DMOTION *temp_r22;
    HSFCLUSTER *var_r29;
    HSFOBJECT *temp_r31;

    for (i = 0; i < 4; i++) {
        temp_r24 = arg0->motIdCluster[i];
        if (temp_r24 != -1) {
            temp_r22 = &Hu3DMotion[temp_r24];
            temp_r27 = temp_r22->hsf;
            temp_r23 = arg0->hsf;
            var_r29 = temp_r27->cluster;
            for (j = 0; j < temp_r27->clusterNum; j++, var_r29++) {
                if (var_r29->target != -1) {
                    temp_r31 = temp_r23->object;
                    temp_r31 += var_r29->target;
#ifdef TARGET_PC
                    if (temp_r31->mesh.cenvNum == 0 && ClusterUnchanged(var_r29, temp_r31)) {
                        temp_r31->mesh.writeNum++;
                        continue; /* the same vertices as in the buffer: nothing written, nothing to decode again, nothing to wait for */
                    }
                    Hu3DSettle(HU3D_SETTLE_CLUSTER);
#endif
                    Vertextop = temp_r31->mesh.vertex->data;
                    if (temp_r31->mesh.cenvNum) {
#ifdef TARGET_PC
                        if (Vertextop != temp_r31->mesh.vtxtop && temp_r31->mesh.vertex->count > 0) {
                            memcpy(Vertextop, temp_r31->mesh.vtxtop, (size_t)temp_r31->mesh.vertex->count * sizeof(Vec));
                        }
#else
                        for (k = 0; k < temp_r31->mesh.vertex->count; k++) {
                            Vertextop[k].x = ((Vec*) temp_r31->mesh.vtxtop)[k].x;
                            Vertextop[k].y = ((Vec*) temp_r31->mesh.vtxtop)[k].y;
                            Vertextop[k].z = ((Vec*) temp_r31->mesh.vtxtop)[k].z;
                        }
#endif
                    }
                    SetClusterMain(var_r29);
                    DCStoreRangeNoSync(Vertextop, temp_r31->mesh.vertex->count * sizeof(Vec));
                    temp_r31->mesh.writeNum++;
                }
            }
        }
    }
}

void ClusterMotionExec(HU3DMODEL *arg0) {
    float temp_f31;
    s32 i;
    s32 j;
    s16 var_r20;
    HSFCLUSTER *temp_r26;
    HSFDATA *temp_r28;
    HSFMOTION *temp_r27; // ! - uninitialized
    HSFTRACK *var_r31;
    HSFTRACK *var_r30;
    HU3DMOTION *var_r23;
#ifndef TARGET_PC
    /* dead stores (overwritten before use below); on the console they read through a possibly-NULL hsf->motion harmlessly, natively it faults
     * (Party Board ClusterMotionExec removes the same read) */
    temp_r28 = arg0->hsf;
    temp_r27 = temp_r28->motion;
    var_r31 = temp_r27->track;
#endif
    for (i = 0; i < 4; i++) {
        if (arg0->motIdCluster[i] != -1) {
            var_r20 = arg0->motIdCluster[i];
            var_r23 = &Hu3DMotion[var_r20];
            temp_r28 = var_r23->hsf;
            temp_r27 = temp_r28->motion;
            var_r31 = temp_r27->track;
            temp_f31 = arg0->clusterTime[i];
            for (j = 0; j < temp_r27->numTracks; j++, var_r31++) {
                switch (var_r31->type) {
                    case 5:
                        temp_r26 = &temp_r28->cluster[var_r31->cluster];
                        temp_r26->index = GetClusterCurve(var_r31, temp_f31);
                        break;
                    case 6:
                        var_r30 = var_r31;
                        temp_r26 = &temp_r28->cluster[var_r30->cluster];
                        temp_r26->weight[var_r30->clusterWeight] = GetClusterCurve(var_r30, temp_f31);
                        break;
                }
            }
        }
    }
}

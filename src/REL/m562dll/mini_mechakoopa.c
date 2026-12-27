#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/effect.h"

#include "game/gamework.h"
#include "game/hu3d.h"
#include "string.h"

extern double sin(double x);
extern double cos(double x);
extern double atan2(double y, double x);

// TODO(shared header): prototypes of other units of this module
void fn_1_2CE8C(M562ColList *list, s16 id, s32 flag, Vec *pos, float radius, s32 user);

static void fn_1_182B8(M562MechaBolt *bolt, M562Mecha *mecha);
static void fn_1_1848C(M562MechaBolt *bolt);
static s32 fn_1_184D4(M562MechaBolt *bolt);
static void fn_1_18D28(M562MechaBolt *bolt, Vec *pos, float angle, s32 flip);

void fn_1_177EC(M562Mecha *mecha, M562Work *work);
void fn_1_17984(M562Mecha *mecha);
void fn_1_17A28(M562Mecha *mecha);
M562MechaBolt *fn_1_181FC(M562Mecha *mecha, Vec *pos, float angle);

#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))
#define M562_CLAMP(x, lo, hi) (((x) > (hi)) ? (hi) : (((x) < (lo)) ? (lo) : (x)))
#define M562_ANG(x, z) (180.0 * (atan2((x), (z)) / 3.141592653589793))

Vec lbl_1_data_9F8 = { 0.0f, 1200.0f, 0.0f };
Vec lbl_1_data_A04 = { 0.0f, -1.0f, 0.01f };
GXColor lbl_1_data_A10 = { 0xFF, 0x30, 0x00, 0xFF };
char lbl_1_data_A14[14] = "g000m0-ns_hed";
char lbl_1_data_A22[14] = "g000mSP-head";

s16 lbl_1_bss_7840;

void fn_1_177EC(M562Mecha *mecha, M562Work *work)
{
    s16 mdl;
    s32 i;
    M562MechaBolt *bolt;

    memset(mecha, 0, sizeof(M562Mecha));
    mecha->work = work;
    mdl = Hu3DModelCreateData(0x750018);
    mecha->mdlA = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mecha->motA = Hu3DJointMotionData(mdl, 0x75003B);
    Hu3DMotionSet(mdl, mecha->motA);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750019);
    mecha->mdlB = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mecha->motB = Hu3DJointMotionData(mdl, 0x75003C);
    Hu3DMotionSet(mdl, mecha->motB);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    for (i = 0; i < 34; i++) {
        bolt = &mecha->bolt[i];
        fn_1_182B8(bolt, mecha);
    }
    mecha->light = -1;
    mecha->snd = -1;
}

void fn_1_17984(M562Mecha *mecha)
{
    M562MechaBolt *bolt;
    s32 i;

    if (mecha->light >= 0) {
        Hu3DGLightKill(mecha->light);
    }
    for (i = 0; i < 34; i++) {
        bolt = &mecha->bolt[i];
        fn_1_1848C(bolt);
    }
    Hu3DMotionKill(mecha->motB);
    Hu3DMotionKill(mecha->motA);
    Hu3DModelKill(mecha->mdlB);
    Hu3DModelKill(mecha->mdlA);
    memset(mecha, 0, sizeof(M562Mecha));
}

// NONMATCHING: compare operand loads and one hoisted float constant differ; same behavior
void fn_1_17A28(M562Mecha *mecha)
{
    M562Work *work = mecha->work;
    M562Koopa *koopa = &work->koopa;
    M562KoopaPart *part = &work->koopa.part;
    M562MechaBolt *bolt;
    Mtx mtx;
    Vec avg;
    Vec sum;
    Vec dir;
    GXColor col;
    float tt;
    float yaw;
    s16 best;
    s32 i;

    if (mecha->count == 0 && mecha->snd >= 0) {
        fn_1_83C(mecha->snd);
        mecha->snd = -1;
    }
    if (mecha->enable != 0 && mecha->running == 0) {
        mecha->running = 1;
    } else if (mecha->enable == 0 && mecha->running != 0) {
        if (mecha->count != 0) {
            for (i = 0; i < 34; i++) {
                bolt = &mecha->bolt[i];
                if (bolt->active != 0) {
                    Hu3DModelAttrSet(bolt->mdl6, 1);
                    Hu3DModelAttrSet(bolt->mdl8, 1);
                    bolt->active = 0;
                }
            }
            mecha->count = 0;
        }
        if (mecha->light >= 0) {
            Hu3DGLightKill(mecha->light);
            mecha->light = -1;
        }
        mecha->running = 0;
    }
    if (mecha->running != 0) {
        if (work->stage == 3) {
            Hu3DModelObjMtxGet(koopa->mdl20, "g000m0-ns_hed", mtx);
            yaw = koopa->rotY;
        } else if (part->active != 0) {
            Hu3DModelObjMtxGet(part->mdl20, lbl_1_data_A22, mtx);
            yaw = part->rotY;
        }
        dir.x = mtx[0][0];
        dir.y = 0.0f;
        dir.z = mtx[2][0];
        if (dir.x != 0.0f || dir.z != 0.0f) {
            VECNormalize(&dir, &dir);
            yaw = (M562_ANG(dir.x, dir.z) > 180.0f)
                ? M562_ANG(dir.x, dir.z) - 360.0
                : ((M562_ANG(dir.x, dir.z) <= -180.0f) ? 360.0 + M562_ANG(dir.x, dir.z) : M562_ANG(dir.x, dir.z));
        }
        mecha->yaw = yaw;
        {
            Vec z0 = { 0.0f, 0.0f, 0.0f };
            Vec *p0 = &z0;

            mecha->soundPos = *p0;
        }
        best = 0;
        {
            Vec z1 = { 0.0f, 0.0f, 0.0f };
            Vec *p1 = &z1;

            sum = *p1;
        }
        for (i = 0; i < 34; i++) {
            bolt = &mecha->bolt[i];
            if (bolt->active != 0) {
                fn_1_184D4(bolt);
                sum.x += bolt->pos.x;
                sum.y += bolt->pos.y;
                sum.z += bolt->pos.z;
                if (best < bolt->timer) {
                    best = bolt->timer;
                    mecha->soundPos = bolt->pos;
                }
            }
        }
        if (mecha->count != 0) {
            if (mecha->snd < 0) {
                if (work->stage == 3) {
                    mecha->snd = fn_1_934(0x8A5, &mecha->soundPos);
                } else {
                    mecha->snd = fn_1_934(0x8AD, &mecha->soundPos);
                }
            } else {
                fn_1_964(mecha->snd, &mecha->soundPos);
            }
        }
        if (mecha->count != 0) {
            col = lbl_1_data_A10;
            if (mecha->light < 0) {
                mecha->light = Hu3DGLightCreateV(&lbl_1_data_9F8, &lbl_1_data_A04, &lbl_1_data_A10);
                Hu3DGLightStaticSet(mecha->light, 1);
                Hu3DGLightSpotSet(mecha->light, GX_SP_COS, 30.0f);
                Hu3DGLightInfinitytSet(mecha->light);
            }
            if (mecha->light >= 0) {
                avg.x = sum.x / mecha->count;
                avg.y = 1000.0f;
                avg.z = sum.z / mecha->count;
                tt = (float)(work->frameCnt % 4) * 0.25f;
                tt = 0.7f + 0.3f * sin(3.141592653589793 * (180.0f * tt) / 180.0);
                tt = tt * ((float)mecha->count / 34.0f);
                col.r = lbl_1_data_A10.r * tt;
                col.g = lbl_1_data_A10.g * tt;
                col.b = lbl_1_data_A10.b * tt;
                col.a = 0xFF;
                Hu3DGLightPosSetV(mecha->light, &avg, &lbl_1_data_A04);
                Hu3DGLightColorSet(mecha->light, col.r, col.g, col.b, col.a);
            }
        } else if (mecha->light >= 0) {
            Hu3DGLightColorSet(mecha->light, 0, 0, 0, 0);
            Hu3DGLightKill(mecha->light);
            mecha->light = -1;
        }
    }
}

M562MechaBolt *fn_1_181FC(M562Mecha *mecha, Vec *pos, float angle)
{
    M562MechaBolt *found = 0;
    s32 i;
    M562MechaBolt *bolt;

    for (i = 0; i < 34; i++) {
        bolt = &mecha->bolt[i];
        if (bolt->active == 0) {
            fn_1_18D28(bolt, pos, angle, lbl_1_bss_7840 & 1);
            lbl_1_bss_7840++;
            found = bolt;
            break;
        }
    }
    return found;
}

static void fn_1_182B8(M562MechaBolt *bolt, M562Mecha *mecha_)
{
    M562Mecha *mecha = mecha_;
    M562Work *work = mecha->work;
    M562Camera *camera = &work->camera[0];
    s16 mdl;

    memset(bolt, 0, sizeof(M562MechaBolt));
    bolt->mecha = mecha_;
    mdl = Hu3DModelLink(mecha->mdlA);
    bolt->mdl6 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, mecha->motA);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelLink(mecha->mdlB);
    bolt->mdl8 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, mecha->motB);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
}

static void fn_1_1848C(M562MechaBolt *bolt)
{
    Hu3DModelKill(bolt->mdl8);
    Hu3DModelKill(bolt->mdl6);
    memset(bolt, 0, sizeof(M562MechaBolt));
}

// NONMATCHING: argument evaluation order of the collision calls (li r7) differs; same behavior
static s32 fn_1_184D4(M562MechaBolt *bolt)
{
    M562Mecha *mecha = bolt->mecha;
    M562Work *work = mecha->work;
    M562Koopa *koopa = &work->koopa;
    s16 dur;
    s32 ret = 0;
    Vec d;
    Vec p;
    Vec a;
    Vec b;
    float k;
    float t;
    float rise;
    float scale;
    float range;

    if (bolt->active == 0) {
        Hu3DModelAttrSet(bolt->mdl6, 1);
        Hu3DModelAttrSet(bolt->mdl8, 1);
        return 1;
    }
    dur = 0x20;
    if (work->stage == 3) {
        range = 500.0f;
        rise = 130.0f;
    } else {
        range = 1800.0f;
        rise = 150.0f;
    }
    t = (float)bolt->timer / (float)dur;
    t = M562_CLAMP01(t);
    if (work->stage == 3) {
        range = range * t;
        d.x = sin(3.141592653589793 * bolt->angle / 180.0);
        d.y = 0.0f;
        d.z = cos(3.141592653589793 * bolt->angle / 180.0);
        VECScale(&d, &d, range);
        VECAdd(&bolt->start, &d, &a);
        d.x = sin(3.141592653589793 * mecha->yaw / 180.0);
        d.y = 0.0f;
        d.z = cos(3.141592653589793 * mecha->yaw / 180.0);
        VECScale(&d, &d, range);
        VECAdd(&bolt->start, &d, &b);
        p.x = a.x * (t * t) + b.x * (1.0f - t * t);
        p.z = a.z * (t * t) + b.z * (1.0f - t * t);
        k = 90.0f + 270.0f * t;
        k = M562_CLAMP(k, 90.0f, 270.0f);
        p.y = 0.5 * (1.0 + sin(3.141592653589793 * k / 180.0));
        p.y = rise + p.y * (bolt->start.y - rise);
        scale = 6.0f * (0.05f + 0.95f * (t * t));
    } else {
        d.x = sin(3.141592653589793 * bolt->angle / 180.0);
        d.y = 0.0f;
        d.z = cos(3.141592653589793 * bolt->angle / 180.0);
        range = range * t;
        VECScale(&d, &d, range);
        VECAdd(&bolt->start, &d, &p);
        k = 90.0f + 380.0f * t;
        k = M562_CLAMP(k, 90.0f, 270.0f);
        p.y = 0.5 * (1.0 + sin(3.141592653589793 * k / 180.0));
        p.y = rise + p.y * ((bolt->start.y - 50.0f) - rise);
        scale = 8.0f * (0.15f + 0.85f * t);
    }
    bolt->pos = p;
    Hu3DModelPosSet(bolt->mdl6, p.x, p.y, p.z);
    Hu3DModelPosSet(bolt->mdl8, p.x, p.y, p.z);
    Hu3DModelScaleSet(bolt->mdl6, scale, scale, scale);
    Hu3DModelScaleSet(bolt->mdl8, scale, scale, scale);
    if (bolt->flip != 0) {
        Hu3DModelAttrReset(bolt->mdl6, 1);
        Hu3DModelAttrSet(bolt->mdl8, 1);
    } else {
        Hu3DModelAttrSet(bolt->mdl6, 1);
        Hu3DModelAttrReset(bolt->mdl8, 1);
    }
    if (work->stage == 3) {
        fn_1_2CE8C((M562ColList *)((char *)work + 0x287C), 4, 0, &p, 50.0f * (0.2f + 0.8f * t), 0);
    } else if (work->stage == 4) {
        fn_1_2CE8C((M562ColList *)((char *)work + 0x288C), 4, 0, &p, 250.0f * (0.1f + 0.9f * t), 0);
        p.y = 50.0f;
        fn_1_2CE8C((M562ColList *)((char *)work + 0x288C), 4, 0, &p, 250.0f * (0.1f + 0.9f * t), 0);
    }
    if (++bolt->timer >= dur) {
        Hu3DModelAttrSet(bolt->mdl6, 1);
        Hu3DModelAttrSet(bolt->mdl8, 1);
        bolt->active = 0;
        mecha->count--;
        ret = 1;
    }
    return ret;
}

static void fn_1_18D28(M562MechaBolt *bolt, Vec *pos, float angle, s32 flip)
{
    M562Mecha *mecha = bolt->mecha;
    M562Work *work = mecha->work;

    if (bolt->active == 0) {
        bolt->pos = *pos;
        bolt->start = bolt->pos;
        bolt->angle = angle;
        bolt->active = 1;
        bolt->flip = flip;
        Hu3DModelPosSet(bolt->mdl6, pos->x, pos->y, pos->z);
        Hu3DModelPosSet(bolt->mdl8, pos->x, pos->y, pos->z);
        Hu3DModelScaleSet(bolt->mdl6, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(bolt->mdl8, 0.0f, 0.0f, 0.0f);
        Hu3DMotionTimeSet(bolt->mdl6, 0.0f);
        Hu3DMotionTimeSet(bolt->mdl8, 0.0f);
        bolt->timer = 0;
        mecha->count++;
    }
}

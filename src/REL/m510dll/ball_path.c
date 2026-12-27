#include "REL/m510dll.h"
#include "string.h"

void fn_1_C590(M510Path *path);
void fn_1_C5C0(M510Path *path);
void fn_1_C5F0(M510Path *path);
void fn_1_C650(M510Path *path, Vec *pos, s32 dur);
void fn_1_C70C(Vec *out, M510Path *path, s32 time, float tension);
static void fn_1_CAD0(Vec *out, M510Path *path, s32 idx, float tension);
static void fn_1_CC58(Vec *out, float t, Vec p0, Vec p1, Vec t0, Vec t1);
static float fn_1_CD18(float t, float p0, float p1, float t0, float t1);

void fn_1_C590(M510Path *volatile path)
{
    memset(path, 0, sizeof(M510Path));
}

void fn_1_C5C0(M510Path *volatile path)
{
    memset(path, 0, sizeof(M510Path));
}

void fn_1_C5F0(M510Path *path)
{
    path->count = 0;
    memset(path->pts, 0, sizeof(path->pts));
    memset(path->dur, 0, sizeof(path->dur));
    memset(path->cum, 0, sizeof(path->cum));
}

void fn_1_C650(M510Path *path, Vec *pos, s32 dur)
{
    if (path->count < 24) {
        path->pts[path->count] = *pos;
        path->dur[path->count] = dur;
        if (path->count != 0) {
            path->cum[path->count] = path->cum[path->count - 1] + path->dur[path->count];
        } else {
            path->cum[path->count] = path->dur[path->count];
        }
        path->count++;
    }
}

void fn_1_C70C(Vec *out, M510Path *path, s32 time, float tension)
{
    Vec result;
    Vec p0, p1, t0, t1;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec *zp = &zero;
    float frac;
    s32 seg;
    s32 i;

    result = *zp;

    time = (time > path->cum[path->count - 1]) ? path->cum[path->count - 1] : ((time < 0) ? 0 : time);
    for (i = 0; i < path->count; i++) {
        if (time <= path->cum[i]) {
            if (i == 0) {
                frac = (float)time / (float)path->cum[0];
            } else {
                frac = (float)(time - path->cum[i - 1]) / (float)(path->cum[i] - path->cum[i - 1]);
            }
            seg = i;
            if (seg == path->count - 1) {
                seg--;
                frac = 1.0f;
            }
            p0.x = path->pts[seg].x;
            p0.y = path->pts[seg].y;
            p0.z = path->pts[seg].z;
            p1.x = path->pts[seg + 1].x;
            p1.y = path->pts[seg + 1].y;
            p1.z = path->pts[seg + 1].z;
            fn_1_CAD0(&t0, path, seg, tension);
            fn_1_CAD0(&t1, path, seg + 1, tension);
            {
                frac = (frac > 1.0f) ? 1.0f : ((frac < 0.0f) ? 0.0f : frac);
                fn_1_CC58(&result, frac, p0, p1, t0, t1);
            }
            break;
        }
    }
    *out = result;
}

static void fn_1_CAD0(Vec *out, M510Path *path, s32 idx, float tension)
{
    Vec v;

    if (idx <= 0) {
        v.x = path->pts[1].x - path->pts[0].x;
        v.y = path->pts[1].y - path->pts[0].y;
        v.z = path->pts[1].z - path->pts[0].z;
    } else if (idx >= path->count - 1) {
        v.x = path->pts[path->count - 1].x - path->pts[path->count - 2].x;
        v.y = path->pts[path->count - 1].y - path->pts[path->count - 2].y;
        v.z = path->pts[path->count - 1].z - path->pts[path->count - 2].z;
    } else {
        v.x = tension * (path->pts[idx + 1].x - path->pts[idx - 1].x);
        v.y = tension * (path->pts[idx + 1].y - path->pts[idx - 1].y);
        v.z = tension * (path->pts[idx + 1].z - path->pts[idx - 1].z);
    }
    *out = v;
}

static void fn_1_CC58(Vec *out, float t, Vec p0, Vec p1, Vec t0, Vec t1)
{
    Vec v;

    v.x = fn_1_CD18(t, p0.x, p1.x, t0.x, t1.x);
    v.y = fn_1_CD18(t, p0.y, p1.y, t0.y, t1.y);
    v.z = fn_1_CD18(t, p0.z, p1.z, t0.z, t1.z);
    *out = v;
}

static float fn_1_CD18(float t, float p0, float p1, float t0, float t1)
{
    float r;

    r = (t1 * ((t - 1.0f) * (t * t))) + ((t0 * (t * ((1.0f - t) * (1.0f - t)))) + ((p0 * ((1.0f + (2.0f * t)) * ((t - 1.0f) * (t - 1.0f)))) + (p1 * ((3.0f - (2.0f * t)) * (t * t)))));
    return r;
}

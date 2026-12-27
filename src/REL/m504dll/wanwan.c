#include "REL/m504dll.h"

#include "game/data.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "math.h"
#include "string.h"

#define M504_ATAN(y, x) (180.0 * (atan2((y), (x)) / 3.141592653589793))
#define M504_ABS(x) ((x) >= 0.0 ? (x) : -(x))
#define M504_WRAP(a) ((a) > 180.0 ? (a) - 360.0 : ((a) <= -180.0 ? 360.0 + (a) : (a)))

extern int rand8(void);

// TODO(shared header): rand8 declared locally
s32 fn_1_5EC(s32 id);
s32 fn_1_4030(M504Stage *stage, Vec *pos, float radius, Vec *out, s32 flag, s16 *wallIdx, s16 *unk);
void fn_1_5870(M504Stage *stage, s16 wallIdx);
void fn_1_C99C(M504Camera *cam, u16 axis, s32 time, float amp, float decay, float speed);
void fn_1_D1F0(s16 cameraMask, Vec *pos);
extern s32 lbl_1_data_45E0[4];

Vec lbl_1_data_4C4[8] = {
    { 0.0f, 0.0f, -1.0f },
    { 1.0f, 0.0f, -1.0f },
    { 1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f },
    { -1.0f, 0.0f, 1.0f },
    { -1.0f, 0.0f, 0.0f },
    { -1.0f, 0.0f, -1.0f },
};

void fn_1_9680(M504Wanwan *ww, M504Slot *slot);
void fn_1_9C10(M504Wanwan *ww);
s32 fn_1_9CAC(M504Wanwan *ww);
void fn_1_AB40(float *mtx, Vec *out);
s32 fn_1_AEE0(M504Wanwan *ww, float *outAngle);
void fn_1_B1AC(M504Wanwan *ww);
s32 fn_1_B43C(M504Wanwan *volatile ww, Vec *volatile target, Vec *volatile out, volatile s32 flag, float radius);
s32 fn_1_B52C(M504Wanwan *ww, Vec *out);

// NONMATCHING: float register allocation
void fn_1_9680(M504Wanwan *ww, M504Slot *slot)
{
    s16 cam;
    s16 mdl;
    M504Slot *s;
    M504Game *game;
    s16 *gmdl;

    s = slot;
    game = s->game;
    gmdl = game->mdl;
    cam = s->idx;
    memset(ww, 0, sizeof(M504Wanwan));
    ww->slot = slot;
    ww->soundOn = 0;
    ww->count = 0;
    ww->level = 0;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0000, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mdl = mdl;
    Hu3DModelReflectTypeSet(mdl, 4);
    ww->mtn[0] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E003D, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[1] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E003E, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[2] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E003F, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[3] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0040, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[4] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0041, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[5] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0042, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[6] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0043, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[7] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0044, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[8] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0045, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->mtn[9] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0046, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdl, ww->mtn[0]);
    Hu3DMotionSpeedSet(mdl, 2.0f);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelShadowSet(mdl);
    Hu3DModelCameraSet(mdl, lbl_1_data_45E0[slot->idx]);
    Hu3DModelAttrReset(mdl, 1);
    ww->pos = (Vec){ 0.0f, 0.0f, 0.0f };
    ww->rot = (Vec){ 0.0f, 0.0f, 0.0f };
    Hu3DModelPosSet(mdl, ww->pos.x, ww->pos.y, ww->pos.z);
    Hu3DModelRotSet(mdl, ww->rot.x, ww->rot.y, ww->rot.z);
    ww->state = 5;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0024, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->effMdlA = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 4.0f, 4.0f, 4.0f);
    Hu3DModelCameraSet(mdl, lbl_1_data_45E0[cam]);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    ww->effMtnA = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0047, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdl, ww->effMtnA);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    ww->effActA = 0;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0025, HU_MEMNUM_OVL, HEAP_MODEL));
    ww->effMdlB = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 2.5f, 2.5f, 2.5f);
    Hu3DModelCameraSet(mdl, lbl_1_data_45E0[cam]);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    ww->effMtnB = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0048, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdl, ww->effMtnB);
    Hu3DMotionSpeedSet(mdl, 2.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    ww->effActB = 0;
}

void fn_1_9C10(M504Wanwan *ww)
{
    s32 i;

    Hu3DMotionKill(ww->effMtnB);
    Hu3DMotionKill(ww->effMtnA);
    Hu3DModelKill(ww->effMdlB);
    Hu3DModelKill(ww->effMdlA);
    Hu3DModelAttrSet(ww->mdl, 0x40000002);
    for (i = 0; i < 10; i++) {
        Hu3DMotionKill(ww->mtn[i]);
    }
    Hu3DModelKill(ww->mdl);
    memset(ww, 0, sizeof(M504Wanwan));
}

// NONMATCHING: float register allocation/branch layout
s32 fn_1_9CAC(M504Wanwan *ww)
{
    M504Char *chr;
    float dot;
    M504Slot *slot;
    float speed;
    M504Camera *cam;
    Vec hit;
    Vec ang;
    Vec dir;
    s16 wallIdx;
    s16 unk;
    float t;
    float acosv;
    float v8;
    float mag;
    float angle;
    M504Stage *stage;
    M504Game *game;
    float v9;
    s32 ret;
    float maxTime;

    slot = ww->slot;
    stage = &slot->stage;
    cam = &slot->cam;
    chr = &slot->chr;
    game = slot->game;
    if (game->endFlag != 0) {
        return 0;
    }
    ww->ofs = (Vec){ 0.0f, 0.0f, 0.0f };
    ret = 0;
    switch (ww->state) {
        case 0:
            if (ww->soundOn != 0) {
                ww->state = 1;
            }
            break;
        case 1:
            Hu3DMotionShiftSet(ww->mdl, ww->mtn[4], 0.0f, 8.0f, 0);
            ww->state = 2;
            break;
        case 2:
            ww->rot.y += 24.0f;
            ww->rot.y = ww->rot.y > 180.0f ? ww->rot.y - 360.0f : (ww->rot.y <= -180.0f ? 360.0f + ww->rot.y : ww->rot.y);
            if (!(ww->rot.y < 0.0f) && !(ww->rot.y > 24.0f)) {
                if (ww->count != 0) {
                    ww->count--;
                }
                if (ww->count == 0 && chr->state != 3) {
                    ww->vel.y = 20.0f;
                    ww->unk74 = 6.0 + 0.8 * (float)ww->level;
                    ww->rot.y = ww->dir;
                    ww->unk68 = 20.0f;
                    ww->unk6C = 0.0f;
                    ww->timer = 30;
                    Hu3DModelAttrReset(ww->mdl, 0x40000001);
                    Hu3DMotionShiftSet(ww->mdl, ww->mtn[1], 0.0f, 8.0f, 0);
                    if (ww->soundOn != 0) {
                        fn_1_5EC(0x2D8);
                    }
                    ww->state = 3;
                }
            }
            break;
        case 3:
            ww->unk6C += 10.0f;
            if (ww->unk6C > 90.0f) {
                ww->unk6C = 0.0f;
            }
            t = cos(3.141592653589793 * ww->unk6C / 180.0);
            ww->rot.x = ww->unk68 * t;
            ww->ofs.x = (50.0f * t) * sin(3.141592653589793 * ww->rot.y / 180.0);
            ww->ofs.z = (50.0f * t) * cos(3.141592653589793 * ww->rot.y / 180.0);
            if (ww->timer != 0) {
                ww->timer--;
            }
            if (ww->timer == 0) {
                Hu3DMotionShiftSet(ww->mdl, ww->mtn[2], 0.0f, 8.0f, 0x40000001);
                ww->rot.x = 0.0f;
                ww->state = 4;
            }
            break;
        case 4:
            ww->unk74 += 0.8;
            ww->vel.y += -3.75f;
            speed = ww->unk74 + 0.8f * ww->vel.y;
            ww->vel.x = speed * sin(3.141592653589793 * ww->dir / 180.0);
            ww->vel.z = speed * cos(3.141592653589793 * ww->dir / 180.0);
            ww->pos.x += ww->vel.x;
            ww->pos.y += ww->vel.y;
            ww->pos.z += ww->vel.z;
            if (ww->pos.y < 0.0f) {
                fn_1_D1F0(lbl_1_data_45E0[slot->idx], &ww->pos);
                if (ww->soundOn != 0) {
                    if (slot->teamFlag != 0) {
                        fn_1_5EC(0x646);
                    } else {
                        fn_1_5EC(0x647);
                    }
                }
                ww->pos.y = 0.0f;
                ww->vel.y = 20.0f;
            }
            ww->timer = 1;
            if (fn_1_4030(stage, &ww->pos, 100.0f, &hit, 1, &wallIdx, &unk) != 0) {
                mag = PSVECMag(&hit);
                if (unk < 0 || !(mag < speed)) {
                    dir = ww->vel;
                    dir.y = 0.0f;
                    PSVECNormalize(&dir, &dir);
                    ang.x = -hit.x;
                    ang.z = -hit.z;
                    ang.y = 0.0f;
                    PSVECNormalize(&ang, &ang);
                    dot = PSVECDotProduct(&dir, &ang);
                    acosv = acos(dot);
                    angle = 180.0 * (acosv / 3.141592653589793);
                    if (wallIdx >= 0) {
                        if (stage->walls[wallIdx].kind == 1) {
                            if (angle > 45.0f) {
                            } else {
                                goto hit;
                            }
                        } else if (angle > 75.0f) {
                        } else {
                            goto hit;
                        }
                    } else if (!(angle > 75.0f)) {
                    hit:
                        ww->timer = 0;
                        Hu3DModelPosSet(ww->effMdlA, ww->pos.x, 200.0f + ww->pos.y, ww->pos.z);
                        Hu3DMotionTimeSet(ww->effMdlA, 0.0f);
                        Hu3DModelAttrReset(ww->effMdlA, 1);
                        ww->effActA = 1;
                        if (ww->soundOn != 0) {
                            if (slot->teamFlag != 0) {
                                fn_1_5EC(0x649);
                            } else {
                                fn_1_5EC(0x64A);
                            }
                        }
                        omVibrate(slot->idx, 20, 6, 6);
                        Hu3DModelAttrReset(ww->mdl, 0x40000001);
                        Hu3DMotionShiftSet(ww->mdl, ww->mtn[7], 0.0f, 2.0f, 0);
                        fn_1_C99C(&stage->slot->cam, 0, 60, 25.0f, 0.95f, 90.0f);
                        fn_1_5870(stage, wallIdx);
                        ww->state = 5;
                    }
                }
            }
            break;
        case 5:
            if (Hu3DMotionShiftIDGet(ww->mdl) < 0) {
                Hu3DMotionShiftSet(ww->mdl, ww->mtn[6], 0.0f, 8.0f, 0x40000001);
                ww->state = 6;
            }
            // fallthrough
        case 6:
            ww->vel.y += -3.75f;
            ww->pos.y += ww->vel.y;
            if (!(ww->pos.y > 0.0f)) {
                ww->pos.y = 0.0f;
                if (ww->timer++ >= 0x78U) {
                    chr->state != 0; // ORIGINAL: dead expression
                }
            }
            break;
        case 7:
            if (ww->timer++ >= 30) {
                ww->timer = 0;
                ww->state = 1;
            }
            break;
        case 8:
            ww->unk74 += 0.6;
            ww->vel.y += -3.75f;
            ww->rot.y *= 0.9f;
            speed = ww->unk74 + 0.8f * ww->vel.y;
            ww->vel.x = 0.1f * -ww->pos.x;
            ww->vel.z = speed;
            ww->pos.x += ww->vel.x;
            ww->pos.y += ww->vel.y;
            ww->pos.z += ww->vel.z;
            if (ww->pos.y < 0.0f) {
                ww->pos.y = 0.0f;
                ww->vel.y = 40.0f;
            }
            if (ww->pos.z > 3700.0f) {
                ww->pos.z = 3700.0f;
                v8 = ww->rot.y >= 0.0f ? ww->rot.y : -ww->rot.y;
                if (v8 < 3.0f) {
                    if (ww->pos.y <= 0.0f) {
                        ww->rot.y = 0.0f;
                        Hu3DMotionShiftSet(ww->mdl, ww->mtn[8], 0.0f, 8.0f, 0x40000001);
                        ww->state = 10;
                    }
                }
            }
            break;
        case 9:
            ww->pos.y = 0.0f;
            v9 = ww->rot.y >= 0.0f ? ww->rot.y : -ww->rot.y;
            if (v9 > 24.0f) {
                ww->rot.y += 24.0f;
                ww->rot.y = ww->rot.y > 180.0f ? ww->rot.y - 360.0f : (ww->rot.y <= -180.0f ? 360.0f + ww->rot.y : ww->rot.y);
            } else {
                ww->rot.y = 0.0f;
            }
            break;
        case 10:
            break;
    }
    if (ww->state < 8 && ww->pos.z > 3550.0f) {
        ww->soundOn = 0;
        ret = 1;
    }
    if (fn_1_4030(stage, &ww->pos, 100.0f, &hit, 1, &wallIdx, &unk) != 0) {
        ww->pos.x += hit.x;
        ww->pos.z += hit.z;
    }
    Hu3DModelPosSet(ww->mdl, ww->pos.x + ww->ofs.x, ww->pos.y + ww->ofs.y, ww->pos.z + ww->ofs.z);
    Hu3DModelRotSet(ww->mdl, ww->rot.x, ww->rot.y, ww->rot.z);
    if (ww->stopFlag != 0 && ww->state != 9) {
        Hu3DMotionShiftSet(ww->mdl, ww->mtn[8], 0.0f, 8.0f, 0x40000001);
        ww->ofs = (Vec){ 0.0f, 0.0f, 0.0f };
        ww->pos.y = 0.0f;
        ww->rot.x = 0.0f;
        ww->state = 9;
    }
    if (ww->effActA != 0) {
        maxTime = Hu3DMotionMaxTimeGet(ww->effMdlA);
        if (Hu3DMotionTimeGet(ww->effMdlA) >= maxTime) {
            Hu3DModelAttrSet(ww->effMdlA, 1);
            ww->effActA = 0;
        }
    }
    if (ww->effActB != 0) {
        maxTime = Hu3DMotionMaxTimeGet(ww->effMdlB);
        if (Hu3DMotionTimeGet(ww->effMdlB) >= maxTime) {
            Hu3DModelAttrSet(ww->effMdlB, 1);
            ww->effActB = 0;
        }
    }
    return ret;
}

void fn_1_AB40(float *mtx, Vec *rot)
{
    float s;
    float cs;

    rot->x = 180.0 * (atan2(mtx[6], mtx[10]) / 3.141592653589793);
    if (rot->x < 0.0f) {
        rot->x += 360.0f;
    }
    rot->z = 180.0 * (atan2(mtx[1], mtx[0]) / 3.141592653589793);
    if (rot->z < 0.0f) {
        rot->z += 360.0f;
    }
    s = -mtx[2];
    cs = sqrtf(M504_ABS(1.0 - s * s));
    if (rot->x > 90.0f && rot->x < 270.0f && rot->z > 90.0f && rot->z < 270.0f) {
        rot->x = fmod(180.0f + rot->x, 360.0);
        rot->z = fmod(180.0f + rot->z, 360.0);
        cs = -cs;
    }
    rot->y = 180.0 * (atan2(s, cs) / 3.141592653589793);
    if (rot->y < 0.0f) {
        rot->y += 360.0f;
    }
}

s32 fn_1_AEE0(M504Wanwan *ww, float *outAngle)
{
    M504Char *chr;
    Vec dir;
    Vec fwd;
    float dot;
    float deg;
    float acosv;

    chr = &ww->slot->chr;
    PSVECSubtract(&chr->pos, &ww->pos, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    *outAngle = M504_WRAP(M504_ATAN(dir.x, dir.z));
    fwd.x = sin(3.141592653589793 * ww->rot.y / 180.0);
    fwd.y = 0.0f;
    fwd.z = cos(3.141592653589793 * ww->rot.y / 180.0);
    dot = PSVECDotProduct(&dir, &fwd);
    acosv = acos(dot);
    deg = 180.0 * (acosv / 3.141592653589793);
    if (deg < 24.0f) {
        return 1;
    }
    return 0;
}

void fn_1_B1AC(M504Wanwan *ww)
{
    M504Slot *slot;
    M504Char *chr;
    Vec dir;

    slot = ww->slot;
    chr = &slot->chr;
    if (ww->soundOn != 0 && (ww->state == 5 || ww->state == 6)) {
        ww->rot.x = ww->rot.z = 0.0f;
        ww->rot.y = ww->dir;
        ww->pos.y = 0.0f;
        ww->count = rand8() % 3;
        ww->level = 0;
        Hu3DModelAttrReset(ww->mdl, 0x40000001);
        Hu3DMotionShiftSet(ww->mdl, ww->mtn[5], 0.0f, 8.0f, 0);
        PSVECSubtract(&chr->pos, &ww->pos, &dir);
        dir.y = 0.0f;
        PSVECNormalize(&dir, &dir);
        ww->dir = M504_WRAP(M504_ATAN(dir.x, dir.z));
        ww->timer = 0;
        ww->state = 7;
    }
}

// NONMATCHING: float register allocation
s32 fn_1_B43C(M504Wanwan *volatile ww, Vec *volatile target, Vec *volatile out, volatile s32 flag, float radius)
{
    Vec delta;
    float dist;
    float scale;

    PSVECSubtract(target, &ww->pos, &delta);
    if (flag == 0) {
        delta.y = 0.0f;
    }
    dist = PSVECMag(&delta);
    if (dist < 100.0f + radius) {
        PSVECNormalize(&delta, &delta);
        scale = 100.0f + radius - dist;
        PSVECScale(&delta, out, scale);
        return 1;
    }
    return 0;
}

s32 fn_1_B52C(M504Wanwan *ww, Vec *out)
{
    M504Char *chr;
    s32 tries;
    s32 bestIdx;
    s32 count;
    M504Slot *slot;
    M504Stage *stage;
    s32 i;
    float radius;
    float angle;
    float best;
    float dot;
    float acosv;
    Vec pts[8];
    s32 cand[8];
    Vec tmp;
    Vec cur;
    Vec hit;
    s16 wallIdx;
    s16 unk;

    slot = ww->slot;
    chr = &slot->chr;
    stage = &slot->stage;
    radius = 250.0f;
    count = tries = 0;
    while (count == 0) {
        count = 0;
        for (i = 0; i < 8; i++) {
            PSVECNormalize(&lbl_1_data_4C4[i], &tmp);
            PSVECScale(&tmp, &tmp, radius);
            PSVECAdd(&tmp, &ww->pos, &tmp);
            if (fn_1_4030(stage, &tmp, 50.0f, &hit, 0, &wallIdx, &unk) == 0) {
                cand[count] = i;
                pts[count] = tmp;
                count++;
            }
        }
        radius += 100.0f;
        if (tries++ > 4) {
            break;
        }
    }
    if (count == 0) {
        return 0;
    }
    best = 0.0f;
    bestIdx = 0;
    for (i = 0; i < count; i++) {
        PSVECSubtract(&pts[i], &ww->pos, &tmp);
        PSVECNormalize(&tmp, &tmp);
        if (ww->state != 2) {
            cur.x = sin(3.141592653589793 * ww->rot.y / 180.0);
            cur.y = 0.0f;
            cur.z = cos(3.141592653589793 * ww->rot.y / 180.0);
        } else {
            PSVECSubtract(&ww->pos, &chr->pos, &cur);
            cur.y = 0.0f;
            PSVECNormalize(&cur, &cur);
        }
        dot = PSVECDotProduct(&tmp, &cur);
        acosv = acos(dot);
        angle = 180.0 * (acosv / 3.141592653589793);
        if (angle > best) {
            best = angle;
            bestIdx = i;
        }
    }
    *out = pts[bestIdx];
    return 1;
}

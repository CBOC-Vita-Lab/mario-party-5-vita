#include "REL/m516Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/memory.h"
#include "game/pad.h"
#include "math.h"
#include "string.h"

static void fn_1_2624(OMOBJ *obj);
static void fn_1_28E0(OMOBJ *obj);
static void fn_1_2C68(OMOBJ *obj);
static void fn_1_2E7C(OMOBJ *obj);
static void fn_1_2F08(OMOBJ *obj);
static void fn_1_3110(OMOBJ *obj);
static void fn_1_3734(OMOBJ *obj);
static void fn_1_3BBC(OMOBJ *obj);
static void fn_1_3D40(OMOBJ *obj);
static M516Collider *fn_1_4298(OMOBJ *obj, float xOfs, float yOfs);
static M516Collider *fn_1_42E8(OMOBJ *obj, float xOfs, float yOfs, float halfWidth);
static void fn_1_43B8(OMOBJ *obj, float dir, float mag);
static void fn_1_4558(OMOBJ *obj, u32 motion);
static s32 fn_1_4650(OMOBJ *obj);
static s32 fn_1_46BC(OMOBJ *obj);
s32 fn_1_471C(OMOBJ *obj, u32 motion);
s32 fn_1_4878(OMOBJ *obj, HuVecF *pos, float *rotY);

// character motion data numbers
static u32 lbl_1_data_98[8] = {
    0x8C0000, 0x8C0001, 0x8C0002, 0x8C0006, 0x8C0031, 0x8C0003, 0x8C0004, 0x8C0016,
};

typedef struct M516MotionInfo_s {
    /* 0x0 */ u16 mot; // index into obj->mtnId
    /* 0x4 */ float shift;
    /* 0x8 */ u32 attr;
} M516MotionInfo; // size 0xC

static M516MotionInfo lbl_1_data_B8[8] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0 },
    { 6, 0.2f, 0 },
    { 7, 0.2f, 0x40000001 },
};

// CPU steering gain per level
static float lbl_1_data_118[4] = { 0.0f, -0.02f, 0.02f, 0.05f };
// CPU jump threshold per level
static s32 lbl_1_data_128[4] = { 0x1B, 0x12, 0xC, 6 };

static OMOBJ *lbl_1_bss_28[4];

void fn_1_254C(HUPROCESS *proc)
{
    s32 i;
    OMOBJ *obj;

    omMakeGroupEx(proc, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_28[i] = omAddObjEx(proc, 30, 1, 8, 0, fn_1_2624);
        obj->work[0] = i;
        obj->work[1] = GwPlayerConf[i].grp;
        obj->work[2] = i;
    }
}

void fn_1_2600(void)
{
    CharModelKill(-1);
}

// NONMATCHING: register assignment of playerNo/i swapped; logic identical
static void fn_1_2624(OMOBJ *obj)
{
    s32 playerNo;
    s32 i;
    s32 charNo;
    s16 mdl;
    s16 motId;
    M516Player *work;
    M516Collider *body;
    u32 unused;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516Player), 0x10000000);
    work = obj->data;
    memset(work, 0, sizeof(M516Player));
    obj->stat |= 0x100;
    playerNo = obj->work[0];
    work->playerNo = playerNo;
    work->grp = obj->work[1];
    unused = work->index = obj->work[2];
    charNo = GwPlayerConf[playerNo].charNo;
    work->charNo = charNo;
    fn_1_19E0(playerNo, work->grp, work->charNo);
    work->dif = GwPlayerConf[playerNo].dif & 3;
    work->type = GwPlayerConf[playerNo].type;
    work->aiJumpCnt = 0;
    work->aiWait = 0;
    work->aiAirF = 0;
    mdl = CharModelCreate(charNo, 2);
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 5);
    CharEffectLayerSet(6);
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_98[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motion = -1;
    fn_1_4558(obj, 0);
    obj->trans.x = work->pos.x = obj->trans.y = work->pos.y = obj->trans.z = work->pos.z = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->rotY = 0.0f;
    work->squashState = 0;
    work->squashTimer = 0;
    work->moveScale = 1.0f;
    work->yScale = 1.0f;
    work->blinkTimer = 0;
    body = &work->body;
    body->flags = 0;
    body->type = 0;
    body->id = playerNo;
    body->disabled = 0;
    body->owner = obj;
    body->update = (void (*)(void *))fn_1_3BBC; // called with the owning OMOBJ
    body->pos = &work->pos;
    body->vel = &work->vel;
    body->u.body.height = work->height = 0.8 * CharModelHeightGet(charNo);
    body->u.body.halfWidth = 40.0f;
    fn_1_8D88(body);
    work->shadow.active = 1;
    work->shadow.size = 70.0f;
    work->shadow.pos = &work->shadowPos;
    fn_1_796C(&work->shadow);
    work->state = 0;
    obj->objFunc = fn_1_28E0;
}

static void fn_1_28E0(OMOBJ *obj)
{
    M516Player *work;
    HuVecF prev;
    s32 padNo;
    float stickX;
    float stickY;

    work = obj->data;
    work->btnDown = 0;
    work->btn = 0;
    work->stickAngle = 0.0f;
    work->stickMag = 0.0f;
    switch (work->state) {
        case 0:
            prev = work->pos;
            if (fn_1_6DEC(work->playerNo, &work->pos, &work->rotY) != 0) {
                PSVECSubtract(&work->pos, &prev, &work->vel);
                if (work->frame == 0 || PSVECMag(&work->vel) < 1.0) {
                    fn_1_4558(obj, 0);
                } else {
                    fn_1_4558(obj, 2);
                }
                fn_1_2E7C(obj);
                return;
            }
            work->body.flags |= 1;
            work->state++;
        case 1:
            if (fn_1_1850() != 2U) {
                break;
            }
            work->state++;
        case 2:
            if (fn_1_1850() != 2U) {
                work->state++;
                work->stateTimer = 0;
                work->lockMove = 1;
            } else if (work->type != 0) {
                fn_1_3D40(obj);
            } else {
                padNo = GwPlayerConf[work->playerNo].padNo;
                stickX = HuPadStkX[padNo];
                stickY = -HuPadStkY[padNo];
                work->btn = HuPadBtn[padNo];
                work->btnDown = HuPadBtnDown[padNo];
                work->stickAngle = 180.0 * (atan2(stickX, stickY) / 3.141592653589793);
                work->stickMag = 0.01785714365541935 * fabs(stickX);
                if (work->stickMag > 1.0f) {
                    work->stickMag = 1.0f;
                }
            }
            break;
        case 3:
            if (++work->stateTimer < 20) {
                break;
            }
            work->state++;
            fn_1_4558(obj, 0);
        case 4:
            if (fn_1_1850() == 3U && fn_1_1940() != 0) {
                work->state = 0;
                obj->objFunc = fn_1_2C68;
            }
            break;
    }
    fn_1_3110(obj);
    fn_1_2F08(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_2E7C(obj);
}

static void fn_1_2C68(OMOBJ *obj)
{
    M516Player *work;

    work = obj->data;
    work->btnDown = 0;
    work->btn = 0;
    work->stickAngle = 0.0f;
    work->stickMag = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    switch (work->state) {
        case 0:
            fn_1_18E0(work->playerNo);
            work->lockMove = 0;
            work->landing = 0;
            work->state++;
        case 1:
            fn_1_2F08(obj);
            if (fn_1_1868() != 0U) {
                work->state++;
                work->stateTimer = 0;
            }
            break;
        case 2:
            fn_1_2F08(obj);
            work->rotY = fn_1_1D34(work->rotY, 0.0f, 0.1f);
            if (++work->stateTimer >= 10) {
                work->state++;
                work->stateTimer = 0;
            }
            break;
        case 3:
            fn_1_2F08(obj);
            work->rotY = fn_1_1D34(work->rotY, 0.0f, 0.1f);
            if (++work->stateTimer >= 20) {
                if (fn_1_18B0(work->playerNo) >= 0) {
                    fn_1_4558(obj, 3);
                } else {
                    fn_1_4558(obj, 4);
                    fn_1_1A20(work->playerNo);
                }
                work->state++;
            }
            break;
        case 5:
            if (fn_1_4650(obj) != 0) {
                fn_1_1910(work->playerNo);
            }
            break;
    }
    fn_1_3110(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_2E7C(obj);
}

static void fn_1_2E7C(OMOBJ *obj)
{
    M516Player *work;
    s32 pan;

    work = obj->data;
    work->frame++;
    pan = fn_1_1AF8(&work->pos, 1);
    CharModelVoicePanSet(work->charNo, pan);
    if (work->landing != 0 && fn_1_4650(obj) != 0) {
        work->landing = 0;
    }
}

static void fn_1_2F08(OMOBJ *obj)
{
    M516Player *work;
    float mag;
    float threshold;
    float speed;
    s32 idle;
    s32 walk;
    s32 run;
    s32 landing;

    work = obj->data;
    mag = work->stickMag * work->moveScale;
    idle = 0;
    walk = 1;
    run = 2;
    if (work->airborne != 0) {
        work->rotY = fn_1_1D34(work->rotY, work->stickAngle, 0.3f);
        return;
    }
    landing = work->landing;
    if (work->motion == 6) {
        landing = 0;
    }
    if (mag > 0.05f && work->lockMove == 0 && landing == 0) {
        work->landing = 0;
        work->rotY = fn_1_1D34(work->rotY, work->stickAngle, 0.3f);
        work->vel.x = 0.01666666753590107 * (550.0 * (mag * sin((3.141592653589793 * work->stickAngle) / 180.0)));
        if (fn_1_46BC(obj) != 0) {
            threshold = 0.5f;
            if (work->motion == run) {
                threshold = 0.45f;
            }
            if (mag > threshold) {
                fn_1_4558(obj, run);
                speed = mag;
            } else {
                fn_1_4558(obj, walk);
                speed = mag / threshold;
            }
            Hu3DMotionSpeedSet(obj->mdlId[0], speed);
        }
    } else {
        if (work->landing == 0) {
            fn_1_4558(obj, idle);
        }
        work->vel.x = 0.0f;
    }
    work->vel.x = work->vel.x + work->floorVelX;
}

// NONMATCHING: block order around the airborne==0 fall/landing branches differs slightly; logic identical
static void fn_1_3110(OMOBJ *obj)
{
    M516Player *work;
    HuVecF probe;
    float moveX;
    float ang;
    s32 hit;
    M516Box *other;
    M516Box *tmpc;

    work = obj->data;
    fn_1_3734(obj);
    work->floorVelX = 0.0f;
    moveX = 0.01666666753590107 * (550.0 * (work->stickMag * sin((3.141592653589793 * work->stickAngle) / 180.0)));
    moveX *= work->moveScale;
    if (work->airborne == 0) {
        if (work->moveScale != 0.0f && (work->btnDown & 0x100) != 0) {
            work->vel.x = moveX;
            work->vel.y = 26.66666805744171 * work->moveScale;
            work->airborne = 1;
            fn_1_4558(obj, 5);
            return;
        }
        probe.x = work->pos.x;
        probe.y = work->pos.y - 10.0;
        probe.z = work->pos.z;
        hit = fn_1_89EC(&probe, work->body.u.body.halfWidth);
        if (hit >= 0) {
            tmpc = (M516Box *)fn_1_8E78(hit);
            other = tmpc;
            if (other->c.vel != NULL && other->c.vel->y > 0.0f) {
                if (work->pos.x > other->c.pos->x) {
                    work->vel.x += 5.000000260770321;
                } else {
                    work->vel.x -= 5.000000260770321;
                }
                work->vel.y += 16.66666753590107;
                work->airborne = 1;
                fn_1_4558(obj, 5);
                omVibrate(work->playerNo, 12, 6, 6);
            }
        }
        while (hit < 0) {
            if (fabs(moveX) > 5.000000260770321) {
                ang = fmodf(work->stickAngle, 360.0f);
                if (ang < 0.0f) {
                    ang += 360.0f;
                }
                if (ang > 45.0 && ang < 135.0) {
                    probe.x += 120.0;
                }
                if (ang > 225.0 && ang < 315.0) {
                    probe.x -= 120.0;
                }
                hit = fn_1_89EC(&probe, work->body.u.body.halfWidth);
                if (hit >= 0) {
                    break;
                }
            }
            work->airborne = 1;
            if (work->moveScale != 0.0f) {
                fn_1_4558(obj, 5);
            }
            break;
        }
        if (hit >= 0) {
            work->pos.y = probe.y;
            tmpc = (M516Box *)fn_1_8E78(hit);
            other = tmpc;
            if (other->c.vel != NULL) {
                work->floorVelX = other->c.vel->x;
            }
        }
    } else {
        work->vel.x += 0.05 * moveX;
        work->vel.x *= 0.98;
        if ((work->btn & 0x100) != 0 && work->vel.y >= 0.0f) {
            work->vel.y -= 0.9166667144745589;
        } else {
            work->vel.y -= 1.6333334185183048;
        }
        probe.x = work->pos.x;
        probe.y = work->pos.y - 10.0;
        probe.z = work->pos.z;
        hit = fn_1_89EC(&probe, work->body.u.body.halfWidth);
        if (work->vel.y < 0.0f && hit >= 0) {
            work->pos.y = probe.y;
            work->vel.x = work->vel.y = 0.0f;
            work->airborne = 0;
            CharModelLandDustCreate(work->charNo, &work->pos);
            if (work->moveScale != 0.0f) {
                fn_1_4558(obj, 6);
                work->landing = 1;
            }
        }
        probe.x = work->pos.x;
        probe.y = 10.0 + (work->pos.y + work->body.u.body.height);
        probe.z = work->pos.z;
        hit = fn_1_89EC(&probe, work->body.u.body.halfWidth);
        if (work->vel.y > 0.0f && hit >= 0) {
            tmpc = (M516Box *)fn_1_8E78(hit);
            other = tmpc;
            if (other->hitFlag == 0) {
                other->hitFlag = 1;
                other->hitObj = obj;
                other->hitPlayer = work->playerNo;
            }
            if (work->vel.y > 0.0f) {
                work->vel.y = 0.0f;
            }
        }
    }
}

static void fn_1_3734(OMOBJ *obj)
{
    M516Player *work;
    HuVecF other;
    float scaleA;
    float scaleB;

    work = obj->data;
    scaleA = 1.0f;
    scaleB = 1.0f;
    if (work->body.u.body.hitTop != 0) {
        fn_1_4878((OMOBJ *)work->body.hitId, &other, NULL); // PTR: hitId holds an OMOBJ pointer here (s32 on GC)
        if (work->pos.x > other.x) {
            work->vel.x += 5.000000260770321;
        } else {
            work->vel.x -= 5.000000260770321;
        }
        work->vel.y += 16.66666753590107;
        work->airborne = 1;
        fn_1_4558(obj, 5);
        omVibrate(work->playerNo, 12, 6, 6);
    }
    if (work->body.u.body.hitBottom != 0) {
        if (work->squashState == 0 && work->blinkTimer == 0) {
            if (work->vel.y <= 0.0f) {
                work->squashState = 1;
                CharFXPlayPan(work->charNo, 0x202, fn_1_1AF8(&work->pos, 1));
            }
            omVibrate(work->playerNo, 12, 6, 6);
        }
        work->vel.x *= 0.5;
    }
    switch (work->squashState) {
        case 0:
            break;
        case 1:
            work->squashState++;
            work->squashTimer = 0;
        case 2:
            scaleA = 0.5f;
            scaleB = 0.1282051282051282 * work->squashTimer;
            scaleB = 1.0 - 0.5 * scaleB;
            if (!(++work->squashTimer < 7.800000000000001)) {
                work->squashState++;
                work->squashTimer = 0;
            }
            break;
        case 3:
            scaleA = 0.5f;
            scaleB = 0.5f;
            if (!(++work->squashTimer < 90.0)) {
                work->squashState++;
                work->squashTimer = 0;
            }
            break;
        case 4:
            scaleA = 0.5f;
            scaleB = 0.050505050505050504 * work->squashTimer;
            scaleB = 0.5 * (1.0 + -cos(6.283185307179586 * (1.5 * scaleB)));
            scaleB = 0.5 + 0.5 * scaleB;
            if (!(++work->squashTimer < 19.8)) {
                work->squashState = 0;
                work->blinkTimer = 90;
                scaleB = 1.0f;
            }
            break;
    }
    work->moveScale = work->moveScale + (0.2 * (scaleA - work->moveScale));
    work->yScale = scaleB;
    work->body.u.body.height = work->height * scaleB;
}

static void fn_1_3BBC(OMOBJ *obj)
{
    M516Player *work;
    s16 mdl;
    float xz;

    work = obj->data;
    mdl = obj->mdlId[0];
    if (work->pos.x < -1100.0) {
        work->pos.x += 2200.0;
    }
    if (work->pos.x > 1100.0) {
        work->pos.x = work->pos.x - 2200.0;
    }
    Hu3DModelPosSetV(mdl, &work->pos);
    Hu3DModelRotSet(mdl, 0.0f, work->rotY, 0.0f);
    xz = 1.0 + (0.5 * (1.0 - work->yScale));
    Hu3DModelScaleSet(mdl, xz, work->yScale, xz);
    if (work->blinkTimer > 0) {
        if ((--work->blinkTimer & 1) != 0) {
            Hu3DModelAttrSet(mdl, 1);
        } else {
            Hu3DModelAttrReset(mdl, 1);
        }
    }
    fn_1_8BF0(&work->pos, &work->shadowPos);
}

static void fn_1_3D40(OMOBJ *obj)
{
    M516Player *work;
    M516Collider *ahead;
    float groundH;
    float steer;

    work = obj->data;
    if (work->aiAirF != work->airborne) {
        work->aiAirF = work->airborne;
        work->aiJumpCnt = 0;
    }
    if (work->airborne != 0) {
        work->btn |= 0x100;
    } else if (work->aiWait > 0) {
        work->aiWait--;
        if (work->aiWait == 0 && ((s32)frand() & 3) != 0) {
            work->btn |= 0x100;
        }
    } else {
        groundH = fn_1_6E94(work->pos.y);
        ahead = fn_1_4298(obj, 0.0f, 350.0f);
        if (ahead != NULL) {
            if (ahead->hitId != 0) {
                if (work->aiJumpCnt > lbl_1_data_128[work->dif]) {
                    work->btn |= 0x100;
                }
                if (fabs(groundH) < 1.666666753590107) {
                    work->aiAngle = 0.0f;
                    work->aiMag = 0.0f;
                } else {
                    steer = groundH * lbl_1_data_118[work->dif];
                    work->aiMag = fabs(steer);
                    if (steer < 0.0f) {
                        work->aiAngle = 270.0f;
                    } else {
                        work->aiAngle = 90.0f;
                    }
                }
            } else {
                fn_1_43B8(obj, groundH, 0.6f);
            }
        } else {
            if (groundH >= 0.0f && fn_1_4298(obj, -100.0f, 350.0f) == NULL) {
                work->aiAngle = 270.0f;
                work->aiMag = 0.8f;
                if (!(fabs(fn_1_1E50(work->aiAngle, work->rotY)) > 60.0)) {
                    if (work->dif == 0) {
                        if (work->pos.y < 1000.0) {
                            work->btn |= 0x100;
                        }
                    } else if (work->pos.y < 600.0 && fn_1_4298(obj, -200.0f, 350.0f) != NULL) {
                        work->btn |= 0x100;
                        work->aiMag = 0.4f;
                    }
                }
            } else if (groundH <= 0.0f && fn_1_4298(obj, 100.0f, 350.0f) == NULL) {
                work->aiAngle = 90.0f;
                work->aiMag = 0.8f;
                if (!(fabs(fn_1_1E50(work->aiAngle, work->rotY)) > 60.0)) {
                    if (work->dif == 0) {
                        if (work->pos.y < 1000.0) {
                            work->btn |= 0x100;
                        }
                    } else if (work->pos.y < 600.0 && fn_1_4298(obj, 200.0f, 350.0f) != NULL) {
                        work->btn |= 0x100;
                        work->aiMag = 0.4f;
                    }
                }
            } else {
                fn_1_43B8(obj, groundH, 0.8f);
            }
        }
    }
    work->stickAngle = work->aiAngle;
    work->stickMag = work->aiMag;
    if (work->stickMag > 1.0) {
        work->stickMag = 1.0f;
    }
    if ((work->btn & 0x100) != 0) {
        work->btnDown |= 0x100;
    }
    work->aiJumpCnt++;
}

static M516Collider *fn_1_4298(OMOBJ *obj, float xOfs, float yOfs)
{
    M516Player *work = obj->data;
    return fn_1_42E8(obj, xOfs, yOfs, work->body.u.body.halfWidth);
}

static M516Collider *fn_1_42E8(OMOBJ *obj, float xOfs, float yOfs, float halfWidth)
{
    M516Player *work;
    HuVecF probe;
    s32 hit;
    M516Collider *c;

    work = obj->data;
    probe.x = work->pos.x + xOfs;
    probe.y = work->pos.y + yOfs;
    probe.z = work->pos.z;
    hit = fn_1_89EC(&probe, halfWidth);
    if (hit < 0) {
        return NULL;
    }
    c = fn_1_8E78(hit);
    if (c == NULL) {
        return NULL;
    }
    if (c->disabled != 0) {
        return NULL;
    }
    return c;
}

// NONMATCHING: operand load order of probe.y (pos.y + -50.0f) differs; logic identical
static void fn_1_43B8(OMOBJ *obj, float dir, float mag)
{
    M516Player *work;
    M516Player *work2;
    HuVecF probe;
    M516Collider *found;
    double ofs;
    float xOfs;
    s32 hit;
    M516Collider *c;

    work = obj->data;
    if (dir >= 0.0f) {
        ofs = 100.0;
    } else {
        ofs = -100.0;
    }
    xOfs = ofs;
    work2 = obj->data;
    probe.x = work2->pos.x + xOfs;
    probe.y = -50.0f + work2->pos.y;
    probe.z = work2->pos.z;
    hit = fn_1_89EC(&probe, 150.0f);
    if (hit < 0) {
        found = NULL;
    } else {
        c = fn_1_8E78(hit);
        if (c == NULL) {
            found = NULL;
        } else if (c->disabled != 0) {
            found = NULL;
        } else {
            found = c;
        }
    }
    if (found == NULL) {
        dir = -dir;
        work->aiWait = 12;
    }
    if (dir >= 0.0f) {
        work->aiAngle = 90.0f;
        work->aiMag = mag;
        return;
    }
    work->aiAngle = 270.0f;
    work->aiMag = mag;
}

static void fn_1_4558(OMOBJ *obj, u32 motion)
{
    M516Player *work;
    float shift;

    work = obj->data;
    if (work->motion != motion && motion < 8) {
        if (work->motion < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_B8[motion].shift;
        }
        work->motion = motion;
        CharMotionShiftSet(work->charNo, obj->mtnId[lbl_1_data_B8[motion].mot], 0.0f, shift, lbl_1_data_B8[motion].attr);
    }
}

static s32 fn_1_4650(OMOBJ *obj)
{
    M516Player *work;

    work = obj->data;
    if (CharMotionEndCheck(work->charNo) != 0 && CharMotionShiftIDGet(work->charNo) < 0) {
        return 1;
    }
    return 0;
}

static s32 fn_1_46BC(OMOBJ *obj)
{
    M516Player *work;
    s32 ret;

    work = obj->data;
    ret = 0;
    if (CharMotionShiftIDGet(work->charNo) < 0) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_471C(OMOBJ *obj, u32 motion)
{
    s32 ret;

    ret = 0;
    if (fn_1_4650(obj) != 0) {
        fn_1_4558(obj, motion);
        ret = 1;
    }
    return ret;
}

s32 fn_1_485C(OMOBJ *obj)
{
    M516Player *work = obj->data;
    return work->playerNo;
}

s32 fn_1_4878(OMOBJ *obj, HuVecF *pos, float *rotY)
{
    M516Player *work;

    work = obj->data;
    if (pos != NULL) {
        *pos = work->pos;
    }
    if (rotY != NULL) {
        *rotY = work->rotY;
    }
    return 1;
}

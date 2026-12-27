#include "REL/m504dll.h"

#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "string.h"

// TODO(shared header): game/hsfex.h declares the camera as s16; the original passes a plain int
void Hu3D3Dto2D(Vec *src, s32 cameraBit, Vec *dst);

#define M504_ABSF(x) ((x) >= 0.0f ? (x) : -(x))

// other units of this module (TODO(shared header): move into include/REL/m504dll.h)
extern s32 fn_1_5EC(s32 seNo);
void fn_1_5934(M504Char *chr, s32 idx, M504Slot *slot);
void fn_1_5E1C(M504Char *chr);
s32 fn_1_5EC8(M504Char *chr);
void fn_1_9680(M504Wanwan *ww, M504Slot *slot);
void fn_1_9C10(M504Wanwan *ww);
s32 fn_1_9CAC(M504Wanwan *ww);
void fn_1_C4F4(M504Camera *cam, s32 idx, s32 arg2);
void fn_1_C71C(M504Camera *cam);
void fn_1_C74C(M504Camera *cam);
extern s32 lbl_1_data_45E0[4];

extern M504WallTable lbl_1_data_A8;

void fn_1_255C(M504Stage *stage, s32 idx, M504Slot *slot);
void fn_1_3B9C(M504Stage *stage);
void fn_1_3D9C(M504Stage *stage);
s32 fn_1_3FCC(Vec *pt);
void fn_1_4FA4(M504Stage *stage);
void fn_1_4FEC(M504Stage *stage);
void fn_1_5168(M504Stage *stage);
void fn_1_51B4(M504Stage *stage, u16 idx);
void fn_1_53AC(M504Stage *stage);
void fn_1_572C(M504Stage *stage);

void fn_1_23DC(M504Slot *slot, s32 idx, M504Game *game)
{
    s32 flag;

    memset(slot, 0, sizeof(M504Slot));
    slot->game = game;
    slot->idx = idx;
    if ((idx & 1) != 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    slot->teamFlag = flag;
    fn_1_C4F4(&slot->cam, idx, (s32)(long)slot); // original passes the pointer as s32 (stored in an unused field)
    fn_1_255C(&slot->stage, idx, slot);
    fn_1_5934(&slot->chr, idx, slot);
    slot->chr.stopFlag = 0;
    fn_1_9680(&slot->wanwan, slot);
    slot->chr.stopFlag = 0;
}

void fn_1_24A0(M504Slot *slot)
{
    fn_1_9C10(&slot->wanwan);
    fn_1_5E1C(&slot->chr);
    fn_1_3B9C(&slot->stage);
    fn_1_C71C(&slot->cam);
    memset(slot, 0, sizeof(M504Slot));
}

s32 fn_1_24F8(M504Slot *slot)
{
    s32 ret;

    ret = 0;
    fn_1_5EC8(&slot->chr);
    if (fn_1_9CAC(&slot->wanwan) != 0) {
        ret = 1;
    }
    fn_1_3D9C(&slot->stage);
    fn_1_C74C(&slot->cam);
    return ret;
}

#define M504_STAGE_MDL_INIT(m, cam, layer) \
    Hu3DModelPosSet((m), 0.0f, 0.0f, 0.0f); \
    Hu3DModelRotSet((m), 0.0f, 0.0f, 0.0f); \
    Hu3DModelCameraSet((m), (u16)lbl_1_data_45E0[(cam)]); \
    Hu3DModelLayerSet((m), (layer))

void fn_1_255C(M504Stage *stage, s32 idx, M504Slot *slot)
{
    s16 mdl;
    s16 *gmdl;
    M504StageWall *wall;
    M504WallDef *def;
    s32 i;

    gmdl = slot->game->mdl;
    memset(stage, 0, sizeof(M504Stage));
    stage->slot = slot;

    mdl = Hu3DModelLink(gmdl[1]);
    stage->mdl4 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[2]);
    stage->mdl6 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrSet(mdl, 1);

    mdl = Hu3DModelLink(gmdl[3]);
    stage->mdl8 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[9]);
    stage->mdlC = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[4]);
    stage->mdlE = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[5]);
    stage->mdl10 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[6]);
    stage->mdl12 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[10]);
    stage->mdl14 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[7]);
    stage->mdl16 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[8]);
    stage->mdl18 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[11]);
    stage->mdl1A = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);

    mdl = Hu3DModelLink(gmdl[12]);
    stage->mdl1C = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrSet(mdl, 1);

    mdl = Hu3DModelLink(gmdl[13]);
    stage->mdl1E = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrSet(mdl, 1);

    mdl = Hu3DModelLink(gmdl[14]);
    stage->mdl20 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrSet(mdl, 1);

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0016, 0x10000000, HEAP_MODEL));
    stage->mdlBody = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);
    stage->mtnBody[0] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0026, 0x10000000, HEAP_MODEL));
    stage->mtnBody[1] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0027, 0x10000000, HEAP_MODEL));
    stage->mtnBody[2] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0028, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, stage->mtnBody[0]);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrSet(mdl, 0x40000001);

    for (i = 0; i < 3; i++) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0017, 0x10000000, HEAP_MODEL));
        stage->mdlA[i] = mdl;
        M504_STAGE_MDL_INIT(mdl, idx, 0);
        Hu3DModelAttrSet(mdl, 1);
    }
    stage->mtnA[0] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0029, 0x10000000, HEAP_MODEL));
    stage->mtnA[1] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E002A, 0x10000000, HEAP_MODEL));
    stage->mtnA[2] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E002B, 0x10000000, HEAP_MODEL));
    stage->mtnA[3] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E002C, 0x10000000, HEAP_MODEL));
    stage->mtnA[4] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E002D, 0x10000000, HEAP_MODEL));
    stage->mtnA[5] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E002E, 0x10000000, HEAP_MODEL));
    stage->mtnA[6] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E002F, 0x10000000, HEAP_MODEL));
    Hu3DMotionSpeedSet(stage->mdlA[0], 1.0f);
    Hu3DMotionSpeedSet(stage->mdlA[1], 1.0f);
    Hu3DMotionSpeedSet(stage->mdlA[2], 1.0f);
    Hu3DMotionSet(stage->mdlA[0], stage->mtnA[0]);
    Hu3DModelAttrSet(stage->mdlA[0], 0x40000001);
    Hu3DModelAttrReset(stage->mdlA[0], 1);

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0018, 0x10000000, HEAP_MODEL));
    stage->mdl4A = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 4);
    Hu3DModelAttrSet(mdl, 1);
    stage->mtn52 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0030, 0x10000000, HEAP_MODEL));

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0019, 0x10000000, HEAP_MODEL));
    stage->mdl4E = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 4);
    Hu3DModelAttrSet(mdl, 1);
    stage->mtn56 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0031, 0x10000000, HEAP_MODEL));

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001A, 0x10000000, HEAP_MODEL));
    stage->mdl4C = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 5);
    Hu3DModelAttrSet(mdl, 1);
    stage->mtn54 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0032, 0x10000000, HEAP_MODEL));

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001B, 0x10000000, HEAP_MODEL));
    stage->mdl50 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 5);
    Hu3DModelAttrSet(mdl, 1);
    stage->mtn58 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0033, 0x10000000, HEAP_MODEL));

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0013, 0x10000000, HEAP_MODEL));
    stage->mdl60 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 4);
    Hu3DModelAttrReset(mdl, 1);
    stage->mtn66 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0034, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(stage->mdl60, stage->mtn66);
    Hu3DMotionTimeSet(stage->mdl60, 0.0f);
    Hu3DMotionSpeedSet(stage->mdl60, 1.0f);
    Hu3DModelAttrSet(stage->mdl60, 0x40000001);

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0014, 0x10000000, HEAP_MODEL));
    stage->mdl62 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 4);
    Hu3DModelAttrSet(mdl, 1);
    stage->mtn68 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0035, 0x10000000, HEAP_MODEL));

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E0015, 0x10000000, HEAP_MODEL));
    stage->mdl64 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 4);
    Hu3DModelAttrSet(mdl, 1);
    stage->mtn6A = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0036, 0x10000000, HEAP_MODEL));
    stage->sfxId = -1;

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001C, 0x10000000, HEAP_MODEL));
    stage->mdl72 = mdl;
    M504_STAGE_MDL_INIT(mdl, idx, 0);
    Hu3DModelAttrReset(mdl, 1);
    stage->mtn74 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0037, 0x10000000, HEAP_MODEL));
    stage->mtn76 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0038, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, stage->mtn74);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrSet(mdl, 0x40000001);

    for (i = 0; i < 10; i++) {
        wall = &stage->walls[i];
        def = &lbl_1_data_A8.def[i];
        memset(wall, 0, sizeof(M504StageWall));
        wall->stage = stage;
        if (def->noCollide != 0 || def->mdlIdx == -1) {
            mdl = -1;
        } else {
            mdl = Hu3DModelLink(gmdl[def->mdlIdx]);
        }
        wall->mdl = mdl;
        wall->kind = def->kind;
        wall->p0 = def->p0;
        wall->p1 = def->p1;
        wall->hidden = 0;
        wall->noCollide = def->noCollide;
        wall->active = 1;
        if (def->noCollide == 0 && mdl != -1) {
            M504_STAGE_MDL_INIT(mdl, idx, 0);
            Hu3DModelAttrSet(mdl, 1);
        }
    }
}

void fn_1_3B9C(M504Stage *stage)
{
    s32 i;
    M504StageWall *wall;

    for (i = 0; i < 2; i++) {
        Hu3DMotionKill((&stage->mtn74)[i]);
    }
    Hu3DMotionKill(stage->mtn6A);
    Hu3DMotionKill(stage->mtn68);
    Hu3DMotionKill(stage->mtn58);
    Hu3DMotionKill(stage->mtn54);
    Hu3DMotionKill(stage->mtn56);
    Hu3DMotionKill(stage->mtn52);
    for (i = 0; i < 7; i++) {
        Hu3DMotionKill(stage->mtnA[i]);
    }
    for (i = 0; i < 3; i++) {
        Hu3DMotionKill(stage->mtnBody[i]);
    }
    for (i = 0; i < 6; i++) {
        wall = &stage->walls[i];
        if (wall->noCollide == 0 && wall->mdl != -1) {
            Hu3DModelKill(wall->mdl);
        }
    }
    Hu3DModelKill(stage->mdl72);
    Hu3DModelKill(stage->mdl64);
    Hu3DModelKill(stage->mdl62);
    Hu3DModelKill(stage->mdl60);
    Hu3DModelKill(stage->mdl50);
    Hu3DModelKill(stage->mdl4C);
    Hu3DModelKill(stage->mdl4E);
    Hu3DModelKill(stage->mdl4A);
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(stage->mdlA[i]);
    }
    Hu3DModelKill(stage->mdlBody);
    Hu3DModelKill(stage->mdl20);
    Hu3DModelKill(stage->mdl1E);
    Hu3DModelKill(stage->mdl1C);
    Hu3DModelKill(stage->mdl1A);
    Hu3DModelKill(stage->mdl18);
    Hu3DModelKill(stage->mdl16);
    Hu3DModelKill(stage->mdl14);
    Hu3DModelKill(stage->mdl12);
    Hu3DModelKill(stage->mdl10);
    Hu3DModelKill(stage->mdlE);
    Hu3DModelKill(stage->mdlC);
    Hu3DModelKill(stage->mdl8);
    Hu3DModelKill(stage->mdl6);
    Hu3DModelKill(stage->mdl4);
    memset(stage, 0, sizeof(M504Stage));
}

void fn_1_3D9C(M504Stage *stage)
{
    M504Slot *slot;
    M504Game *game;
    M504StageWall *wall;
    s32 i;

    slot = stage->slot;
    game = slot->game;
    for (i = 0; i < 6; i++) {
        wall = &stage->walls[i];
        if (wall->noCollide == 0) {
            Vec c0;
            Vec c1;
            Vec c2;
            Vec c3;
            Vec scr0;
            Vec scr1;
            Vec scr2;
            Vec scr3;

            c0 = c1 = c2 = c3 = (Vec){ 0.0f, 0.0f, 0.0f };
            c0.x = wall->p0.x;
            c0.z = wall->p0.z;
            c1.x = wall->p1.x;
            c1.z = wall->p0.z;
            c2.x = wall->p0.x;
            c2.z = wall->p1.z;
            c3.x = wall->p1.x;
            c3.z = wall->p1.z;
            Hu3D3Dto2D(&c0, stage->slot->cam.camNo, &scr0);
            Hu3D3Dto2D(&c1, stage->slot->cam.camNo, &scr1);
            Hu3D3Dto2D(&c2, stage->slot->cam.camNo, &scr2);
            Hu3D3Dto2D(&c3, stage->slot->cam.camNo, &scr3);
            if (game->endFlag != 0 && i == 2) {
                wall->hidden = 1;
                Hu3DModelAttrReset(wall->mdl, 1);
            } else if (fn_1_3FCC(&scr0) != 0 || fn_1_3FCC(&scr1) != 0 || fn_1_3FCC(&scr2) != 0 || fn_1_3FCC(&scr3) != 0) {
                if (wall->hidden == 0) {
                    wall->hidden = 1;
                    Hu3DModelAttrReset(wall->mdl, 1);
                }
            } else if (wall->hidden != 0) {
                wall->hidden = 0;
                Hu3DModelAttrSet(wall->mdl, 1);
            }
        }
    }
    fn_1_4FA4(stage);
}

s32 fn_1_3FCC(Vec *pt)
{
    float margin = 96.0f;

    if (pt->y < -margin || pt->y >= 576.0f + margin) {
        return 0;
    }
    return 1;
}

// NONMATCHING: float register allocation of the many locals differs; logic follows the asm
s32 fn_1_4030(M504Stage *stage, Vec *pos, float radius, Vec *out, s32 flag, s16 *wallIdx, s16 *side)
{
    Vec n;
    Vec p;
    Vec vC;
    Vec dirX = (Vec){ 1.0f, 0.0f, 0.0f };
    Vec dirZ = (Vec){ 0.0f, 0.0f, 1.0f };
    Vec vA;
    Vec vB;
    Vec vD;
    Vec vE;
    Vec d0;
    Vec d1;
    Vec d2;
    Vec d3;
    Vec e0;
    Vec e1;
    s32 hit;
    float dx;
    float dz;
    float x0;
    float x1;
    float z0;
    float z1;
    float mA;
    float mB;
    float mC;
    float m01;
    float m11;
    float wr;
    float ov;
    float tT;
    float tB;
    float tL;
    float tR;
    s16 i;
    M504StageWall *wall;

    p = *pos;
    *wallIdx = -1;
    *side = -1;
    hit = 0;
    *out = (Vec){ 0.0f, 0.0f, 0.0f };
    dx = dz = 0.0f;
    x0 = -400.0f;
    x1 = 400.0f;
    if (p.x - radius < x0) {
        dx += x0 - (p.x - radius);
        hit = 1;
    } else if (p.x + radius > x1) {
        dx += x1 - (p.x + radius);
        hit = 1;
    }
    z0 = 0.0f;
    z1 = 3550.0f;
    if (p.z - radius < z0) {
        dz += z0 - (p.z - radius);
        hit = 1;
    } else if (p.z + radius > z1) {
        vA = (Vec){ -230.0f, 0.0f, z1 };
        PSVECSubtract(&vA, &p, &d0);
        mA = PSVECMag(&d0);
        vB = (Vec){ 230.0f, 0.0f, z1 };
        PSVECSubtract(&vB, &p, &d1);
        mB = PSVECMag(&d1);
        if (mA < radius && p.x > vA.x) {
            PSVECNormalize(&d0, &n);
            PSVECScale(&n, &n, radius);
            PSVECSubtract(&n, &d0, &n);
            dx += -n.x;
            dz += -n.z;
            hit = 1;
        } else if (mB < radius && p.x < vA.x) { // ORIGINAL BUG?: compares against vA.x (-230), not vB.x
            PSVECNormalize(&d1, &n);
            PSVECScale(&n, &n, radius);
            PSVECSubtract(&n, &d1, &n);
            dx += -n.x;
            dz += -n.z;
            hit = 1;
        } else if (p.x - radius < -230.0f || p.x + radius > 230.0f) {
            if (p.z < z1) {
                dz += z1 - (p.z + radius);
                hit = 1;
            } else if (p.z - radius < z1) {
                dz += z1 - (p.z - radius);
                hit = 1;
            }
        }
        if (p.z > z1) {
            vC = (Vec){ 0.0f, 0.0f, 3700.0f };
            PSVECSubtract(&vC, &p, &n);
            mC = PSVECMag(&n);
            if (mC > 250.0f - radius) {
                PSVECNormalize(&n, &n);
                PSVECScale(&n, &n, mC - (250.0f - radius));
                dx += n.x;
                dz += n.z;
                hit = 1;
            }
        }
    }
    p.x += dx;
    p.z += dz;
    dz = dx = 0.0f;
    for (i = 0; i < 10; i++) {
        wall = &stage->walls[i];
        if (wall->active != 0 && (wall->noCollide == 0 || flag != 0)) {
            if (wall->kind == 1) {
                wr = wall->p1.x;
                PSVECSubtract(&wall->p0, &p, &n);
                n.y = 0.0f;
                mC = PSVECMag(&n);
                if (mC < radius + wr) {
                    ov = (radius + wr) - mC;
                    PSVECNormalize(&n, &n);
                    PSVECScale(&n, &e1, radius - ov);
                    PSVECAdd(&e1, &p, &e1);
                    PSVECScale(&n, &e0, -(wr - ov));
                    PSVECAdd(&e0, &wall->p0, &e0);
                    dx += e1.x - e0.x;
                    dz += e1.z - e0.z;
                    hit = 1;
                    if (i < 6) {
                        *wallIdx = i;
                    }
                }
            } else {
                x0 = wall->p0.x;
                x1 = wall->p1.x;
                z0 = wall->p0.z;
                z1 = wall->p1.z;
                if (p.x - radius < x1 && p.x + radius > x0 && p.z - radius < z1 && p.z + radius > z0) {
                    vA = (Vec){ x0, 0.0f, z0 };
                    PSVECSubtract(&vA, &p, &d0);
                    mA = PSVECMag(&d0);
                    vB = (Vec){ x1, 0.0f, z0 };
                    PSVECSubtract(&vB, &p, &d1);
                    mB = PSVECMag(&d1);
                    vD = (Vec){ x0, 0.0f, z1 };
                    PSVECSubtract(&vD, &p, &d2);
                    m01 = PSVECMag(&d2);
                    vE = (Vec){ x1, 0.0f, z1 };
                    PSVECSubtract(&vE, &p, &d3);
                    m11 = PSVECMag(&d3);
                    if (mA < radius && p.x < x0 && p.z < z0) {
                        PSVECNormalize(&d0, &n);
                        PSVECScale(&n, &n, radius - mA);
                        dx += -n.x;
                        dz += -n.z;
                        *side = 0;
                        hit = 1;
                    } else if (mB < radius && p.x > x1 && p.z < z0) {
                        PSVECNormalize(&d1, &n);
                        PSVECScale(&n, &n, radius - mB);
                        dx += -n.x;
                        dz += -n.z;
                        *side = 1;
                        hit = 1;
                    } else if (m01 < radius && p.x < x0 && p.z > z1) {
                        PSVECNormalize(&d2, &n);
                        PSVECScale(&n, &n, radius - m01);
                        dx += -n.x;
                        dz += -n.z;
                        *side = 2;
                        hit = 1;
                    } else if (m11 < radius && p.x > x1 && p.z > z1) {
                        PSVECNormalize(&d3, &n);
                        PSVECScale(&n, &n, radius - m11);
                        dx += -n.x;
                        dz += -n.z;
                        *side = 3;
                        hit = 1;
                    } else if (p.x > x0 && p.x < x1 && p.z < z0) {
                        dz += z0 - (p.z + radius);
                        hit = 1;
                    } else if (p.x > x0 && p.x < x1 && p.z > z1) {
                        dz += z1 - (p.z - radius);
                        hit = 1;
                    } else if (p.z > z0 && p.z < z1 && p.x < x0) {
                        dx += x0 - (p.x + radius);
                        hit = 1;
                        *wallIdx = i;
                    } else if (p.z > z0 && p.z < z1 && p.x > x1) {
                        dx += x1 - (p.x - radius);
                        hit = 1;
                    } else if (flag == 0) {
                        tT = z0 - (p.z + radius);
                        tB = z1 - (p.z - radius);
                        tL = x0 - (p.x + radius);
                        tR = x1 - (p.x - radius);
                        if (M504_ABSF(tL) < M504_ABSF(tR) && M504_ABSF(tL) < M504_ABSF(tT) && M504_ABSF(tL) < M504_ABSF(tB)) {
                            dx += tL;
                        } else if (M504_ABSF(tR) < M504_ABSF(tL) && M504_ABSF(tR) < M504_ABSF(tT) && M504_ABSF(tR) < M504_ABSF(tB)) {
                            dx += tR;
                        } else if (M504_ABSF(tT) < M504_ABSF(tL) && M504_ABSF(tT) < M504_ABSF(tR) && M504_ABSF(tT) < M504_ABSF(tB)) {
                            dz += tT;
                        } else {
                            dz += tB;
                        }
                        hit = 1;
                    }
                    if (i < 6 && hit != 0) {
                        *wallIdx = i;
                    }
                }
            }
        }
    }
    p.x += dx;
    p.z += dz;
    out->x = p.x - pos->x;
    out->z = p.z - pos->z;
    return hit;
}

void fn_1_4FA4(M504Stage *stage)
{
    fn_1_4FEC(stage);
    fn_1_5168(stage);
    fn_1_53AC(stage);
    fn_1_572C(stage);
}

void fn_1_4FEC(M504Stage *stage)
{
    M504Slot *slot;
    M504Game *game;

    slot = stage->slot;
    game = slot->game;
    switch (stage->bodyState) {
        case 1:
            Hu3DMotionShiftSet(stage->mdlBody, stage->mtnBody[2], 0.0f, 4.0f, 0);
            stage->bodyState++;
            if (game->unk1210 != 0) {
                if (slot->teamFlag != 0) {
                    fn_1_5EC(0x653);
                } else {
                    fn_1_5EC(0x654);
                }
            }
            break;
        case 0:
            break;
        case 2:
            if (Hu3DMotionShiftIDGet(stage->mdlBody) < 0) {
                Hu3DMotionShiftSet(stage->mdlBody, stage->mtnBody[1], 0.0f, 30.0f, 0x40000001);
                stage->bodyTimer = 0x168;
                stage->bodyState++;
            }
            break;
        case 3:
            if (stage->bodyTimer-- <= 0) {
                Hu3DMotionShiftSet(stage->mdlBody, stage->mtnBody[0], 0.0f, 10.0f, 0x40000001);
                stage->bodyTimer = 0;
                stage->bodyState = 0;
            }
            break;
    }
}

void fn_1_5168(M504Stage *stage)
{
    fn_1_51B4(stage, 0);
    fn_1_51B4(stage, 1);
    fn_1_51B4(stage, 2);
}

// NONMATCHING: switch layout/register allocation
void fn_1_51B4(M504Stage *stage, u16 idx)
{
    M504Slot *slot;
    M504Game *game;
    s16 mtnA;
    s16 mtnB;
    float maxTime;

    slot = stage->slot;
    game = slot->game;
    mtnA = idx == 0 ? stage->mtnA[1] : (idx == 1 ? stage->mtnA[3] : stage->mtnA[5]);
    mtnB = idx == 0 ? stage->mtnA[2] : (idx == 1 ? stage->mtnA[4] : stage->mtnA[6]);
    switch (stage->stateA[idx]) {
        case 1:
            Hu3DModelAttrReset(stage->mdlA[idx], 1);
            Hu3DModelAttrReset(stage->mdlA[idx], 0x40000001);
            Hu3DMotionSet(stage->mdlA[idx], mtnA);
            stage->stateA[idx]++;
            if (game->unk1210 != 0) {
                if (slot->teamFlag != 0) {
                    fn_1_5EC(0x651);
                } else {
                    fn_1_5EC(0x652);
                }
            }
            break;
        case 0:
            break;
        case 2:
            maxTime = Hu3DMotionMaxTimeGet(stage->mdlA[idx]);
            if (Hu3DMotionTimeGet(stage->mdlA[idx]) >= maxTime) {
                Hu3DModelAttrSet(stage->mdlA[idx], 0x40000001);
                Hu3DMotionSet(stage->mdlA[idx], mtnB);
                stage->stateA[idx]++;
            }
            break;
        case 4:
        default:
            break;
    }
}

// NONMATCHING: switch layout/register allocation
void fn_1_53AC(M504Stage *stage)
{
    float time;
    float max;
    M504Slot *slot;
    M504Game *game;

    slot = stage->slot;
    game = slot->game;
    switch (stage->state6C) {
        case 0:
            break;
        case 1:
            Hu3DMotionShapeSet(stage->mdl62, stage->mtn68);
            Hu3DMotionShapeTimeSet(stage->mdl62, 0.0f);
            Hu3DMotionShapeSpeedSet(stage->mdl62, 1.0f);
            Hu3DModelAttrReset(stage->mdl62, 0x40000001);
            Hu3DModelAttrSet(stage->mdl60, 1);
            Hu3DModelAttrReset(stage->mdl62, 1);
            if (game->unk1210 != 0) {
                if (slot->teamFlag != 0) {
                    fn_1_5EC(0x657);
                } else {
                    fn_1_5EC(0x658);
                }
            }
            stage->state6C++;
            break;
        case 2:
            time = Hu3DData[stage->mdl62].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(stage->mdl62);
            if (time >= max) {
                Hu3DMotionShapeSet(stage->mdl64, stage->mtn6A);
                Hu3DMotionShapeTimeSet(stage->mdl64, 0.0f);
                Hu3DMotionShapeSpeedSet(stage->mdl64, 1.0f);
                Hu3DModelAttrSet(stage->mdl64, 0x40000001);
                Hu3DModelAttrSet(stage->mdl62, 1);
                Hu3DModelAttrReset(stage->mdl64, 1);
                stage->state6C++;
            }
            break;
        case 3:
            time = Hu3DData[stage->mdl64].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(stage->mdl64);
            if (time >= max) {
                Hu3DMotionShapeTimeSet(stage->mdl64, 0.0f);
            }
            break;
    }
    switch (stage->state6E) {
        case 1:
            Hu3DMotionShapeSet(stage->mdl4A, stage->mtn52);
            Hu3DMotionShapeSet(stage->mdl4C, stage->mtn54);
            Hu3DModelAttrReset(stage->mdl4A, 1);
            Hu3DModelAttrReset(stage->mdl4C, 1);
            stage->state6E++;
            return;
        case 2:
            time = Hu3DData[stage->mdl4A].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(stage->mdl4A);
            if (time >= max) {
                Hu3DMotionShapeSet(stage->mdl4E, stage->mtn56);
                Hu3DMotionShapeSet(stage->mdl50, stage->mtn58);
                Hu3DModelAttrSet(stage->mdl4A, 1);
                Hu3DModelAttrSet(stage->mdl4C, 1);
                Hu3DModelAttrReset(stage->mdl4E, 1);
                Hu3DModelAttrReset(stage->mdl50, 1);
                stage->state6E++;
                return;
            }
        case 0:
            return;
        case 3:
            time = Hu3DData[stage->mdl4E].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(stage->mdl4E);
            if (time >= max) {
                Hu3DMotionShapeTimeSet(stage->mdl4E, 0.0f);
            }
            time = Hu3DData[stage->mdl50].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(stage->mdl50);
            if (time >= max) {
                Hu3DMotionShapeTimeSet(stage->mdl50, 0.0f);
            }
            break;
    }
}

// NONMATCHING: switch layout/register allocation
void fn_1_572C(M504Stage *stage)
{
    float time;
    float max;
    M504Slot *slot;
    M504Game *game;

    slot = stage->slot;
    game = slot->game;
    switch (stage->state78) {
        case 1:
            Hu3DMotionShapeSet(stage->mdl72, stage->mtn76);
            Hu3DMotionShapeSpeedSet(stage->mdl72, 1.0f);
            Hu3DModelAttrReset(stage->mdl72, 0x40000001);
            stage->walls[1].active = 0;
            if (game->unk1210 != 0) {
                if (slot->teamFlag != 0) {
                    fn_1_5EC(0x655);
                } else {
                    fn_1_5EC(0x656);
                }
            }
            stage->state78++;
            return;
        case 2:
            time = Hu3DData[stage->mdl72].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(stage->mdl72);
            if (time >= max) {
                Hu3DModelAttrSet(stage->mdl72, 1);
                stage->state78++;
            }
        case 3:
            break;
        case 0:
            return;
    }
}

// NONMATCHING: switch layout/register allocation
void fn_1_5870(M504Stage *stage, s16 wallIdx)
{
    switch (wallIdx) {
        case 1:
            if (stage->state78 == 0) {
                stage->state78 = 1;
                return;
            }
            return;
        case 3:
            if (stage->stateA[0] == 0) {
                stage->stateA[0] = 1;
                return;
            }
            if (stage->stateA[1] == 0) {
                stage->stateA[1] = 1;
                return;
            }
            if (stage->stateA[2] == 0) {
                stage->stateA[2] = 1;
                return;
            }
            break;
        case 4:
            stage->bodyState = 1;
            return;
        case 5:
            if (stage->state6C == 0) {
                stage->state6C = 1;
            }
            if (stage->state6E == 0) {
                stage->state6E = 1;
            }
            break;
    }
}

#include "REL/m516Dll.h"

#include "game/data.h"
#include "game/frand.h"
#include "game/memory.h"
#include "math.h"
#include "string.h"

// Uniform random in [0, 1): frand() returns 16 bits
#define M516_FRAND01() (1.52587890625e-05 * (f32)(s32)(u16)frand())

// Generic 0x8C-byte stage element: blocks, effects, clouds, fish and birds all use this layout
typedef struct M516Prop_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 timer; // blocks: hits left
    /* 0x0C */ s32 kind; // blocks: 0 empty, 1 coin, 2 many coins
    /* 0x10 */ s16 mdl;
    /* 0x12 */ s16 mdl2; // blocks: coin model, -1 none
    /* 0x14 */ HuVecF pos;
    /* 0x20 */ HuVecF vel;
    /* 0x2C */ HuVecF rot;
    /* 0x38 */ float angle; // blocks: resting height
    /* 0x3C */ s32 row;
    /* 0x40 */ u8 pad40[0xC];
    /* 0x4C */ M516Box box; // blocks only; box.hitPlayer/hitFlag/hitObj written by the collision code
} M516Prop; // size 0x8C

typedef struct M516FieldModel_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 layer;
    /* 0x08 */ float spin;
    /* 0x0C */ HuVecF start;
    /* 0x18 */ HuVecF end;
} M516FieldModel; // size 0x24

// Stage work (OMOBJ.data of lbl_1_bss_38), size 0x3100
typedef struct M516StageWork_s {
    /* 0x0000 */ HuVecF pos; // ground box position
    /* 0x000C */ M516Box ground;
    /* 0x004C */ HSFOBJECT *rowObj[6]; // block_LA..LC, block_RA..RC
    /* 0x0064 */ float scroll[3];
    /* 0x0070 */ s32 sndHandle;
    /* 0x0074 */ s32 timer;
    /* 0x0078 */ float timerLimit;
    /* 0x007C */ float dirSpeed;
    /* 0x0080 */ float rowY[3];
    /* 0x008C */ float rowZ[3];
    /* 0x0098 */ float rowVel[3];
    /* 0x00A4 */ float rise;
    /* 0x00A8 */ M516Prop block[66];
    /* 0x24C0 */ s32 effActive[12];
    /* 0x24F0 */ M516Prop effect[12];
    /* 0x2B80 */ M516Prop cloud[4];
    /* 0x2DB0 */ M516Prop fish[3];
    /* 0x2F54 */ M516Prop bird[3];
    /* 0x30F8 */ float waterU;
    /* 0x30FC */ float waterV;
} M516StageWork; // size 0x3100

static void fn_1_4960(OMOBJ *obj);
static void fn_1_4CF8(OMOBJ *obj);
static void fn_1_4DB4(OMOBJ *obj);
static void fn_1_51C4(OMOBJ *obj);
static void fn_1_59EC(OMOBJ *obj);
static void fn_1_5AC4(OMOBJ *obj);
static void fn_1_5B6C(HuVecF *pos);
static void fn_1_5C70(OMOBJ *obj);
static void fn_1_5D2C(OMOBJ *obj);
static void fn_1_5EDC(HuVecF *pos);
static void fn_1_5F6C(OMOBJ *obj);
static void fn_1_601C(OMOBJ *obj);
static void fn_1_6154(OMOBJ *obj);
static void fn_1_6234(OMOBJ *obj);
static void fn_1_6814(HuVecF *pos);
static void fn_1_6870(OMOBJ *obj);
static void fn_1_69A4(OMOBJ *obj);
static void fn_1_6C54(OMOBJ *obj);
static void fn_1_6CF4(OMOBJ *obj);

static char lbl_1_data_138[6][10] = {
    "block_LA", "block_LB", "block_LC", "block_RA", "block_RB", "block_RC",
};

static M516FieldModel lbl_1_data_174[4] = {
    { 0x4A0006, 4, 0.2f, { -2500.0f, 1000.0f, -3000.0f }, { 2500.0f, 1800.0f, -3000.0f } },
    { 0x4A0007, 4, 0.0f, { -1600.0f, 0.0f, 0.0f }, { 350.0f, 0.0f, 0.0f } },
    { 0x4A0008, 4, 0.0f, { -2400.0f, 0.0f, 0.0f }, { -950.0f, 0.0f, 0.0f } },
    { 0x4A0009, 4, 0.0f, { -2700.0f, 0.0f, 0.0f }, { -2100.0f, 0.0f, 0.0f } },
};

static HuVecF lbl_1_data_204[3] = {
    { -1000.0f, -150.0f, -650.0f },
    { -650.0f, -150.0f, -650.0f },
    { 800.0f, -150.0f, -650.0f },
};

static HuVecF lbl_1_data_228[3] = {
    { -600.0f, 150.0f, 150.0f },
    { 300.0f, 150.0f, 150.0f },
    { 600.0f, 150.0f, 150.0f },
};

static s32 lbl_1_data_24C[4] = { 0x6E9, 0x6EA, 0x6EB, 0x6EC };
static s32 lbl_1_data_25C[4] = { 0x6ED, 0x6EE, 0x6EF, 0x6F0 };
static HuVecF lbl_1_data_26C[2] = {
    { -4000.0f, -100.0f, -5000.0f },
    { 4000.0f, -100.0f, -100.0f },
};
static GXColor lbl_1_data_284 = { 0xFF, 0xFF, 0xFF, 0xFF };
static float lbl_1_data_288[2][3] = {
    { 0.04f, 0.0f, 0.0f },
    { 0.0f, 0.04f, 0.0f },
};
static char lbl_1_data_2A0[4][8] = { "Chara1", "Chara2", "Chara3", "Chara4" };

static OMOBJ *lbl_1_bss_38;

void fn_1_48CC(HUPROCESS *proc)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(proc, 0x14, 0x86, 0, -1, fn_1_4960);
    lbl_1_bss_38 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516StageWork), 0x10000000); // PTR: struct holds pointers; size must follow the host ABI
    obj->data = data;
    memset(data, 0, sizeof(M516StageWork));
    obj->work[0] = 0;
}

void fn_1_495C(void)
{
}

static void fn_1_4960(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Box *box;
    HU3DMODELID mdl;
    HSFOBJECT *hsf;
    s32 i;

    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0000, 0x10000000, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 4);
    for (i = 0; i < 3; i++) {
        hsf = Hu3DModelObjPtrGet(mdl, lbl_1_data_138[i]);
        stage->rowObj[i] = hsf;
        stage->scroll[i] = 0.0f;
        if (hsf != NULL) {
            stage->rowY[i] = hsf->mesh.base.pos.y;
            stage->rowZ[i] = hsf->mesh.base.pos.z;
            stage->rowVel[i] = 0.0f;
        }
        hsf = Hu3DModelObjPtrGet(mdl, lbl_1_data_138[i + 3]);
        stage->rowObj[i + 3] = hsf;
        (hsf != NULL); // result unused in the original; kept for codegen
    }
    stage->pos.x = 0.0f;
    stage->pos.y = 0.0f;
    stage->pos.z = 0.0f;
    box = &stage->ground;
    box->c.flags = 1;
    box->c.type = 1;
    box->c.id = 0;
    box->c.disabled = 0;
    box->c.owner = obj;
    box->c.update = NULL;
    box->c.pos = &stage->pos;
    box->c.vel = NULL;
    box->c.u.box.left = -3000.0f;
    box->c.u.box.top = 0.0f;
    box->c.u.box.right = 3000.0f;
    box->c.u.box.bottom = -300.0f;
    box->c.hitId = 0;
    box->hitFlag = 0;
    box->hitObj = NULL;
    fn_1_8E00(&box->c);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0001, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelLayerSet(mdl, 4);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0002, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0003, 0x10000000, HEAP_MODEL));
    obj->mdlId[3] = mdl;
    Hu3DModelLayerSet(mdl, 4);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0005, 0x10000000, HEAP_MODEL));
    obj->mdlId[0x7A] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000040);
    Hu3DModelLayerSet(mdl, 0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0004, 0x10000000, HEAP_MODEL));
    obj->mdlId[0x7B] = mdl;
    Hu3DModelLayerSet(mdl, 4);
    fn_1_4DB4(obj);
    fn_1_59EC(obj);
    fn_1_5C70(obj);
    fn_1_5F6C(obj);
    fn_1_6154(obj);
    fn_1_6870(obj);
    fn_1_6C54(obj);
    obj->objFunc = fn_1_4CF8;
}

static void fn_1_4CF8(OMOBJ *obj)
{
    HU3DMODELID mdl;

    mdl = obj->mdlId[1];
    if (Hu3DMotionEndCheck(mdl) != 0) {
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DMotionStartEndSet(mdl, 250.0f, Hu3DMotionMaxTimeGet(mdl));
    }
    fn_1_51C4(obj);
    fn_1_5AC4(obj);
    fn_1_5D2C(obj);
    fn_1_601C(obj);
    fn_1_6234(obj);
    fn_1_69A4(obj);
    fn_1_6CF4(obj);
    obj->work[0] += 1;
}

// NONMATCHING: saved-register assignment of obj/baseBlock/baseCoin differs; logic identical
static void fn_1_4DB4(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    s32 idx = 0;
    HU3DMODELID baseCoin = -1;
    HU3DMODELID baseBlock = -1;
    s32 kinds[3][22] = {
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 1, 1, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    };
    HuVecF pos;
    M516Prop *blk;
    M516Box *box;
    HU3DMODELID mdl;
    HU3DMODELID mdl2;
    s32 *rk;
    s32 row;
    s32 j;
    s32 k;
    s32 tmp;

    stage->sndHandle = -1;
    stage->timer = 0;
    stage->timerLimit = 1.0f;
    stage->dirSpeed = 3.3333335f;
    stage->rise = 200.0f;
    for (row = 0; row < 3; row++) {
        rk = kinds[row];
        for (j = 10; j < 22; j++) {
            rk[j] = 0;
        }
        for (j = 0; j < 22; j++) {
            k = (s32)(22.0 * M516_FRAND01());
            tmp = rk[k];
            rk[k] = rk[j];
            rk[j] = tmp;
        }
    }
    for (row = 0; row < 3; row++) {
        pos.x = -1050.0f;
        pos.y = stage->rowY[row];
        pos.z = stage->rowZ[row];
        rk = kinds[row];
        for (j = 0; j < 22; j++, idx++) {
            blk = &stage->block[idx];
            blk->kind = rk[j];
            blk->pos = pos;
            blk->angle = pos.y;
            blk->row = row;
            switch (blk->kind) {
                case 1:
                    blk->timer = 1;
                    break;
                case 2:
                    blk->timer = 10;
                    break;
                default:
                    blk->timer = 0;
                    break;
            }
            if (baseBlock == -1) {
                baseBlock = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A000D, 0x10000000, HEAP_MODEL));
                mdl = baseBlock;
            } else {
                mdl = Hu3DModelLink(baseBlock);
            }
            obj->mdlId[idx + 6] = mdl;
            blk->mdl = mdl;
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelLayerSet(mdl, 4);
            Hu3DModelPosSetV(mdl, &pos);
            pos.x += 100.0;
            if (blk->kind != 0) {
                if (baseCoin == -1) {
                    baseCoin = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A000E, 0x10000000, HEAP_MODEL));
                    mdl2 = baseCoin;
                } else {
                    mdl2 = Hu3DModelLink(baseCoin);
                }
                blk->mdl2 = mdl2;
                Hu3DModelAttrSet(mdl2, 1);
                Hu3DModelAttrSet(mdl2, 0x40000002);
                Hu3DModelLayerSet(mdl2, 4);
            } else {
                blk->mdl2 = -1;
            }
            box = &blk->box;
            box->c.flags = 1;
            box->c.type = 2;
            box->c.id = idx;
            box->c.disabled = 0;
            box->c.owner = obj;
            box->c.update = NULL;
            box->c.pos = &blk->pos;
            box->c.vel = &blk->vel;
            box->c.u.box.left = -50.0f;
            box->c.u.box.top = 0.0f;
            box->c.u.box.right = 50.0f;
            box->c.u.box.bottom = -100.0f;
            box->c.hitId = 1;
            box->hitPlayer = 0;
            box->hitFlag = 0;
            box->hitObj = NULL;
            fn_1_8E00(&box->c);
        }
    }
}

static void fn_1_51C4(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Prop *blk;
    float speed;
    float v;
    HSFOBJECT *hsf;
    s32 pitch;
    s32 i;

    if ((u32)fn_1_1838() != 1) {
        stage->rise -= 2.0;
        if (stage->rise < 0.0f) {
            stage->rise = 0.0f;
        }
    }
    if (++stage->timer > stage->timerLimit) {
        stage->timer = 0;
        stage->timerLimit = 420.0 + (s32)(180.0 * M516_FRAND01());
        v = 0.016666668f * (150.0 + 180.0 * M516_FRAND01());
        if (stage->dirSpeed > 0.0f) {
            v = -v;
        }
        stage->dirSpeed = v;
    }
    for (i = 0; i < 3; i++) {
        if (fn_1_1850() == 2) {
            if (stage->timer < stage->timerLimit - 240.0) {
                if ((i & 1) != 0) {
                    v = stage->dirSpeed;
                } else {
                    v = -stage->dirSpeed;
                }
            } else {
                v = 0.0f;
            }
        } else {
            stage->timer = 0;
            v = 0.0f;
        }
        stage->rowVel[i] += 0.04 * (v - stage->rowVel[i]);
    }
    speed = fabs(stage->rowVel[0]);
    if (speed < 0.1) {
        speed = 0.0f;
    }
    if (0.0 != speed) {
        if (stage->sndHandle == -1) {
            stage->sndHandle = HuAudFXPlay(0x6F1);
        } else {
            float maxSpeed = 5.5000005f;

            pitch = -8191.0f + 8191.0f * (speed / maxSpeed);
            if (pitch < -0x1FFF) {
                pitch = -0x1FFF;
            }
            if (pitch > 0) {
                pitch = 0;
            }
            HuAudFXPitchSet(stage->sndHandle, pitch);
        }
    } else if (stage->sndHandle != -1) {
        HuAudFXFadeOut(stage->sndHandle, 1000);
        stage->sndHandle = -1;
    }
    for (i = 0; i < 3; i++) {
        stage->scroll[i] += stage->rowVel[i];
        v = fmodf(stage->scroll[i], 100.0f);
        if (v < 0.0f) {
            v += 100.0;
        }
        hsf = stage->rowObj[i];
        if (hsf != NULL) {
            hsf->mesh.base.pos.x = -1100.0 + v;
        }
        hsf = stage->rowObj[i + 3];
        if (hsf != NULL) {
            hsf->mesh.base.pos.x = 1000.0 + v;
        }
    }
    for (i = 0; i < 66; i++) {
        blk = &stage->block[i];
        v = stage->rowVel[blk->row];
        blk->vel.x = v;
        blk->pos.x = blk->pos.x + v;
        if (v < 0.0f && blk->pos.x < -1100.0) {
            blk->pos.x += 2200.0;
        }
        if (v > 0.0f && blk->pos.x > 1100.0) {
            blk->pos.x -= 2200.0;
        }
        switch (blk->state) {
            case 0:
                if (blk->box.hitFlag != 0) {
                    switch (blk->kind) {
                        case 1:
                        case 2:
                            fn_1_800C(blk->box.hitObj, 1);
                            fn_1_5EDC(&blk->pos);
                            blk->vel.y = 8.333334f;
                            blk->state = 1;
                            fn_1_1B8C(7, &blk->pos);
                            break;
                        default:
                            blk->vel.y = 8.333334f;
                            Hu3DModelAttrSet(blk->mdl, 1);
                            fn_1_5B6C(&blk->pos);
                            blk->state = 3;
                            fn_1_1B8C(lbl_1_data_24C[blk->box.hitPlayer], &blk->pos);
                            break;
                    }
                }
                break;
            case 1:
                blk->pos.y = blk->pos.y + blk->vel.y;
                blk->vel.y -= 1.666666753590107;
                if (blk->vel.y < 0.0f && blk->timer <= 1) {
                    Hu3DModelAttrSet(blk->mdl, 1);
                    Hu3DModelAttrReset(blk->mdl2, 1);
                }
                if (!(blk->pos.y > blk->angle)) {
                    blk->pos.y = blk->angle;
                    if (--blk->timer > 0) {
                        blk->state = 0;
                    } else {
                        blk->box.c.hitId = 0;
                        blk->state = 2;
                    }
                }
                break;
            case 2:
                if (blk->box.hitFlag != 0) {
                    fn_1_1B8C(lbl_1_data_25C[blk->box.hitPlayer], &blk->pos);
                }
                break;
            case 3:
                blk->box.c.flags &= ~1;
                blk->state--;
                break;
        }
        blk->box.hitFlag = 0;
        blk->box.hitObj = NULL;
        Hu3DModelPosSet(blk->mdl, blk->pos.x, blk->pos.y + stage->rise, blk->pos.z);
        if (blk->mdl2 != -1) {
            Hu3DModelPosSet(blk->mdl2, blk->pos.x, blk->pos.y + stage->rise, blk->pos.z);
        }
    }
}

static void fn_1_59EC(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    s32 i;
    HU3DMODELID mdl;
    HU3DMODELID base;

    for (i = 0; i < 12; i++) {
        if (i == 0) {
            base = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A000F, 0x10000000, HEAP_MODEL));
            mdl = base;
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->mdlId[i + 0x62] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 4);
        stage->effActive[i] = 0;
    }
}

static void fn_1_5AC4(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    HU3DMODELID mdl;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (stage->effActive[i] != 0) {
            mdl = obj->mdlId[i + 0x62];
            if (Hu3DMotionEndCheck(mdl) != 0) {
                Hu3DModelAttrSet(mdl, 1);
                stage->effActive[i] = 0;
            }
        }
    }
}

static void fn_1_5B6C(HuVecF *pos)
{
    OMOBJ *obj;
    M516StageWork *stage;
    HU3DMODELID mdl;
    s32 i;

    obj = lbl_1_bss_38;
    stage = obj->data;
    for (i = 0; i < 12; i++) {
        if (stage->effActive[i] == 0) {
            stage->effActive[i] = 1;
            mdl = obj->mdlId[i + 0x62];
            Hu3DModelPosSetV(mdl, pos);
            Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(mdl, 1);
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DMotionTimeSet(mdl, 0.0f);
            return;
        }
    }
}

static void fn_1_5C70(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    HU3DMODELID base;
    HU3DMODELID mdl;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (i == 0) {
            base = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A0010, 0x10000000, HEAP_MODEL));
            mdl = base;
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->mdlId[i + 0x6E] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelLayerSet(mdl, 4);
    }
}

static void fn_1_5D2C(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Prop *p;
    HU3DMODELID mdl;
    s32 i;

    for (i = 0; i < 12; i++) {
        p = &stage->effect[i];
        mdl = obj->mdlId[i + 0x6E];
        switch (p->state) {
            case 0:
                break;
            case 1:
                p->state++;
                p->timer = 0;
                Hu3DModelPosSetV(mdl, &p->pos);
                Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(mdl, 1);
                break;
            case 2:
                p->pos.y += 5.0;
                Hu3DModelPosSetV(mdl, &p->pos);
                Hu3DModelRotSet(mdl, 0.0f, p->timer * 20, 0.0f);
                if (!(++p->timer < 24.0)) {
                    p->state = 0;
                    Hu3DModelAttrSet(mdl, 1);
                }
                break;
        }
    }
}

static void fn_1_5EDC(HuVecF *pos)
{
    OMOBJ *obj;
    M516StageWork *stage;
    M516Prop *e;
    s32 i;

    obj = lbl_1_bss_38;
    stage = obj->data;
    for (i = 0; i < 12; i++) {
        e = &stage->effect[i];
        if (e->state == 0) {
            e->state++;
            e->pos = *pos;
            return;
        }
    }
}

static void fn_1_5F6C(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Prop *p;
    M516FieldModel *info;
    HU3DMODELID mdl;
    s32 i;

    for (i = 0; i < 4; i++) {
        p = &stage->cloud[i];
        info = &lbl_1_data_174[i];
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(info->dataNum, 0x10000000, HEAP_MODEL));
        obj->mdlId[i + 0x7C] = mdl;
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, info->layer);
    }
}

static void fn_1_601C(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Prop *p;
    M516FieldModel *info;
    HU3DMODELID mdl;
    float t;
    s32 i;

    t = (float)obj->work[0] / 2400.0;
    for (i = 0; i < 4; i++) {
        p = &stage->cloud[i];
        info = &lbl_1_data_174[i];
        mdl = obj->mdlId[i + 0x7C];
        p->pos.x = info->start.x + t * (info->end.x - info->start.x);
        p->pos.y = info->start.y + t * (info->end.y - info->start.y);
        p->pos.z = info->start.z + t * (info->end.z - info->start.z);
        p->rot.y = p->rot.y + info->spin;
        Hu3DModelPosSetV(mdl, &p->pos);
        Hu3DModelRotSetV(mdl, &p->rot);
    }
}

static void fn_1_6154(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    HU3DMODELID base;
    HU3DMOTID motion;
    HU3DMODELID mdl;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i == 0) {
            base = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A000B, 0x10000000, HEAP_MODEL));
            mdl = base;
            motion = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x4A000C, 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->mdlId[i + 0x80] = mdl;
        Hu3DMotionSet(mdl, motion);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 0);
    }
}

static void fn_1_6234(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Prop *p;
    HU3DMODELID mdl;
    float a;
    s32 i;

    for (i = 0; i < 3; i++) {
        p = &stage->fish[i];
        mdl = obj->mdlId[i + 0x80];
        switch (p->state) {
            case 0:
                p->state++;
                p->timer = 240.0 + (s32)(240.0 * M516_FRAND01());
                p->pos = lbl_1_data_204[i];
                p->vel.y = 0.0f;
                p->angle = 360.0 * M516_FRAND01();
            case 1:
                p->rot.x = fn_1_1D34(p->rot.x, 0.0f, 0.1f);
                if (--p->timer <= 0) {
                    a = p->angle;
                    if (!(a < 135.0f) && (!(a > 180.0f) || !(a < 315.0f))) {
                        p->timer = 5;
                        p->state++;
                    case 2:
                        p->rot.x = fn_1_1D34(p->rot.x, -70.0f, 0.1f);
                        if (--p->timer <= 0) {
                            p->state++;
                            p->vel.y = 30.000002f;
                            fn_1_6814(&p->pos);
                        case 3:
                            p->rot.x += 1.5;
                            p->vel.y = p->vel.y - 1.3333334028720856;
                            if (!(p->vel.y > 0.0f) && !(p->pos.y > lbl_1_data_204[i].y)) {
                                fn_1_6814(&p->pos);
                                p->pos.y = lbl_1_data_204[i].y;
                                p->vel.y = 0.0f;
                                p->state = 1;
                                p->timer = 240.0 + (s32)(240.0 * M516_FRAND01());
                            }
                        }
                    }
                }
                break;
        }
        p->angle = fmodf(1.2 + p->angle, 360.0f);
        if (p->angle < 0.0) {
            p->angle += 360.0;
        }
        p->vel.x = (lbl_1_data_204[i].x + 100.0 * (3.0 * sin(3.141592653589793 * p->angle / 180.0))) - p->pos.x;
        p->vel.z = (lbl_1_data_204[i].z + 100.0 * cos(3.141592653589793 * p->angle / 180.0)) - p->pos.z;
        a = 180.0 * (atan2(p->vel.x, p->vel.z) / 3.141592653589793);
        p->rot.y = fn_1_1D34(p->rot.y, a, 0.1f);
        PSVECAdd(&p->pos, &p->vel, &p->pos);
        Hu3DModelPosSetV(mdl, &p->pos);
        Hu3DModelRotSetV(mdl, &p->rot);
    }
}

static void fn_1_6814(HuVecF *pos)
{
    HuVecF v;

    v.x = pos->x;
    v.y = -100.0f;
    v.z = pos->z;
    fn_1_78B8(&v, 10.0f);
}

// NONMATCHING: operand order of one fmul (rand * maxTime) differs; logic identical
static void fn_1_6870(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    HU3DMODELID base;
    HU3DMODELID mdl;
    double maxTime;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i == 0) {
            base = Hu3DModelCreate(HuDataSelHeapReadNum(0x4A000A, 0x10000000, HEAP_MODEL));
            mdl = base;
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->mdlId[i + 0x83] = mdl;
        Hu3DModelAttrSet(mdl, 0x40000001);
        maxTime = Hu3DMotionMaxTimeGet(mdl) - 1.0;
        Hu3DMotionTimeSet(mdl, maxTime * M516_FRAND01());
        Hu3DModelLayerSet(mdl, 4);
    }
}

static void fn_1_69A4(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;
    M516Prop *p;
    HU3DMODELID mdl;
    float ang;
    s32 i;

    for (i = 0; i < 3; i++) {
        p = &stage->bird[i];
        mdl = obj->mdlId[i + 0x83];
        switch (p->state) {
            case 0:
                p->state++;
                p->timer = 0;
                p->pos = lbl_1_data_228[i];
            case 1:
                p->vel.x += 0.05 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
                p->vel.z += 0.05 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
                if (p->vel.x > 0.5) {
                    p->vel.x = 0.5f;
                }
                if (p->vel.x < -0.5) {
                    p->vel.x = -0.5f;
                }
                if (p->vel.z > 0.3) {
                    p->vel.z = 0.3f;
                }
                if (p->vel.z < -0.3) {
                    p->vel.z = -0.3f;
                }
                break;
        }
        ang = 180.0 + 180.0 * (atan2(p->vel.x, p->vel.z) / 3.141592653589793);
        p->rot.y = fn_1_1D34(p->rot.y, ang, 0.05f);
        PSVECAdd(&p->pos, &p->vel, &p->pos);
        Hu3DModelPosSetV(mdl, &p->pos);
        Hu3DModelRotSetV(mdl, &p->rot);
    }
}

static void fn_1_6C54(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;

    stage->waterU = stage->waterV = 0.0f;
    Hu3DWaterCreate(2, (void *)1, NULL, NULL, 0, &lbl_1_data_26C[0], &lbl_1_data_26C[1]);
    Hu3DWaterPadYSet(-100.0f);
    Hu3DWaterGlowSet(8, &lbl_1_data_284);
    Hu3DWaterIndTexMtxSet(lbl_1_data_288);
}

static void fn_1_6CF4(OMOBJ *obj)
{
    M516StageWork *stage = obj->data;

    stage->waterU += 0.0005;
    stage->waterV += 0.0005;
    Hu3DWaterTexPosSet(stage->waterU, stage->waterV, 0.0f);
}

s32 fn_1_6D78(void)
{
    OMOBJ *obj = lbl_1_bss_38;
    M516StageWork *stage = obj->data;
    M516Prop *blk;
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 66; i++) {
        blk = &stage->block[i];
        if (blk->state != 2) {
            count++;
        }
    }
    return count;
}

s32 fn_1_6DEC(s32 playerNo, HuVecF *pos, float *rotY)
{
    OMOBJ *obj = lbl_1_bss_38;
    HU3DMODELID mdl;
    HSFOBJECT *hsf;

    mdl = obj->mdlId[0x7B];
    hsf = Hu3DModelObjPtrGet(mdl, lbl_1_data_2A0[playerNo]);
    if (hsf != NULL) {
        pos->x = hsf->mesh.curr.pos.x;
        pos->y = hsf->mesh.curr.pos.y;
        pos->z = hsf->mesh.curr.pos.z;
        *rotY = hsf->mesh.curr.rot.y;
    }
    return Hu3DMotionEndCheck(mdl) == 0;
}

float fn_1_6E94(float x)
{
    OMOBJ *obj = lbl_1_bss_38;
    M516StageWork *stage = obj->data;
    s32 row;

    row = (s32)((x + 0.5 * stage->rowY[0]) / stage->rowY[0]);
    if (row < 0) {
        row = 0;
    }
    if (row >= 3) {
        return 0.0f;
    }
    return stage->rowVel[row];
}

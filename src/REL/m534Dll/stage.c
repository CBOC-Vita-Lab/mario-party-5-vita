#include "game/audio.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfformat.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "math.h"

#include "string.h"
#include "REL/m534Dll.h"

// Stage work (OMOBJ.data of the stage object, 0x200 bytes)
typedef struct M534SeSlot_s {
    /* 0x0 */ s32 seId;
    /* 0x4 */ s32 handle;
} M534SeSlot;

typedef struct M534Stage_s {
    /* 0x000 */ M534SeSlot se[32];
    /* 0x100 */ Vec cloudPos[5];
    /* 0x13C */ f32 cloudSpeed[5];
    /* 0x150 */ s32 dustActive[16];
    /* 0x190 */ f32 buttBaseY[4];
    /* 0x1A0 */ f32 buttOfs[4];
    /* 0x1B0 */ s32 flag1B0;
    /* 0x1B4 */ s32 state;
    /* 0x1B8 */ s32 timer;
    /* 0x1BC */ s32 seHandle;
    /* 0x1C0 */ s32 dustCount;
    /* 0x1C4 */ s32 hitTimer;
    /* 0x1C8 */ f32 footAmp;
    /* 0x1CC */ f32 footAngle;
    /* 0x1D0 */ f32 bodyAmp;
    /* 0x1D4 */ f32 bodyAngle;
    /* 0x1D8 */ f32 vel;
    /* 0x1DC */ f32 centerY;
    /* 0x1E0 */ f32 shakeAmp;
    /* 0x1E4 */ f32 shakeAngle;
    /* 0x1E8 */ f32 rate;
    /* 0x1EC */ f32 targetY;
    /* 0x1F0 */ f32 footY;
    /* 0x1F4 */ f32 rotLeft;
    /* 0x1F8 */ f32 footRotY;
    /* 0x1FC */ f32 rotRight;
} M534Stage;

typedef struct M534Cloud_s {
    u32 dataNum;
    Vec pos;
    f32 scale;
    f32 speed;
} M534Cloud;

void fn_1_33EC(OMOBJ *obj);
void fn_1_3624(OMOBJ *obj);
void fn_1_3674(s16 mdl, s16 staticF);
void fn_1_3AC8(OMOBJ *obj);
void fn_1_3B1C(OMOBJ *obj);
void fn_1_3BA8(OMOBJ *obj, s32 seId);
void fn_1_3C1C(OMOBJ *obj, s32 seId, s32 speed);
void fn_1_3CAC(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_3D58(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_3E04(OMOBJ *obj);
void fn_1_3F04(OMOBJ *obj);
void fn_1_3FA0(OMOBJ *obj);
void fn_1_406C(OMOBJ *obj);
void fn_1_4114(s32 side);
void fn_1_426C(OMOBJ *obj);
void fn_1_430C(OMOBJ *obj);
void fn_1_43D4(s32 side);
void fn_1_4450(OMOBJ *obj);
void fn_1_449C(s32 side);
s32 fn_1_4624(void);
f32 fn_1_46A8(void);
f32 fn_1_4848(void);
void fn_1_4970(void);
s32 fn_1_49BC(void);
s32 fn_1_49FC(void);
void fn_1_4A3C(OMOBJ *obj);
void fn_1_5B64(void);
void fn_1_5CB0(s32 count);
void fn_1_5E20(s32 count, Vec *center);
void fn_1_5F94(void);

M534Cloud lbl_1_data_190[5] = {
    { 0x5C0001, { -5000.0f, 1900.0f, -4000.0f }, 0.5f, 3.0f },
    { 0x5C0002, { -1000.0f, 1700.0f, -4800.0f }, 0.45f, 2.0f },
    { 0x5C0003, { -4000.0f, 1500.0f, -6000.0f }, 0.4f, 1.5f },
    { 0x5C0004, { -2000.0f, 1300.0f, -6500.0f }, 0.35f, 1.2f },
    { 0x5C0005, { 1000.0f, 1200.0f, -7000.0f }, 0.25f, 0.8f },
};

Vec lbl_1_data_208[16] = {
    { -257.24f, 17.81f, 98.81f },
    { -109.67f, 17.81f, 98.81f },
    { 109.67f, 17.81f, 98.81f },
    { 257.24f, 17.81f, 98.81f },
};

char lbl_1_data_2C8[4][8] = { "butt_ll", "butt_lr", "butt_rl", "butt_rr" };

Vec lbl_1_data_2E8[2] = {
    { -200.0f, 20.0f, 110.0f },
    { 200.0f, 20.0f, 110.0f },
};

OMOBJ *lbl_1_bss_48;

void fn_1_3360(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 0x14, 0x1C, 0, -1, fn_1_33EC);
    lbl_1_bss_48 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, 0x200, 0x10000000);
    obj->data = work;
    memset(work, 0, 0x200);
}

void fn_1_33E8(void) { }

void fn_1_33EC(OMOBJ *obj)
{
    s16 mdl;

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C0000, 0x10000000, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelClusterAttrSet(mdl, 0, -0x3FFFFFFF);
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelLayerSet(mdl, 0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C000B, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelClusterAttrSet(mdl, 0, -0x3FFFFFFF);
    Hu3DModelLayerSet(mdl, 2);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C0006, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = mdl;
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C0007, 0x10000000, HEAP_MODEL));
    obj->mdlId[3] = mdl;
    Hu3DModelLayerSet(mdl, 0);
    fn_1_3674(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C0008, 0x10000000, HEAP_MODEL));
    obj->mdlId[4] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrReset(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 0);
    fn_1_3AC8(obj);
    mdl = Hu3DHookFuncCreate(fn_1_3CAC);
    obj->mdlId[0x1A] = mdl;
    Hu3DModelLayerSet(mdl, 1);
    mdl = Hu3DHookFuncCreate(fn_1_3D58);
    obj->mdlId[0x1B] = mdl;
    Hu3DModelLayerSet(mdl, 3);
    fn_1_4450(obj);
    fn_1_3E04(obj);
    fn_1_3FA0(obj);
    fn_1_426C(obj);
    obj->objFunc = fn_1_3624;
}

void fn_1_3624(OMOBJ *obj)
{
    fn_1_3B1C(obj);
    fn_1_3F04(obj);
    fn_1_406C(obj);
    fn_1_4A3C(obj);
    fn_1_430C(obj);
}

// Creates the local lights of a model from the light objects in its HSF data
// NONMATCHING: li r5,2 (GX_DA_MEDIUM) scheduled before float arg load
void fn_1_3674(s16 mdl, s16 staticF)
{
    Mtx mtx;
    Vec aim;
    Vec pos;
    Vec dir;
    f32 angX;
    f32 angY;
    HSFOBJECT *iter;
    s16 i;
    s16 light;
    HU3DMODEL *modelP;
    HSFDATA *hsf;
    HSFOBJECT *obj;

    modelP = &Hu3DData[mdl];
    hsf = modelP->hsf;
    if (modelP->lLightId[0] == -1) {
        iter = hsf->object;
        for (i = 0; i < hsf->objectNum; i++, iter++) {
            obj = iter;
            if (obj->type == HSF_OBJ_LIGHT) {
                dir.x = obj->light.target.x - obj->light.pos.x;
                dir.y = obj->light.target.y - obj->light.pos.y;
                dir.z = obj->light.target.z - obj->light.pos.z;
                light = Hu3DLLightCreate(mdl, obj->light.pos.x, obj->light.pos.y, obj->light.pos.z, dir.x, dir.y, dir.z, obj->light.r, obj->light.g, obj->light.b);
                Hu3DLLightStaticSet(mdl, light, staticF);
                switch (obj->light.type) {
                    case 0:
                        Hu3DLLightSpotSet(mdl, light, GX_SP_COS, obj->light.cutoff);
                        break;
                    case 1:
                        Hu3DLLightPointSet(mdl, light, obj->light.refBrightness - obj->light.refDistance, 1.0f, GX_DA_MEDIUM);
                        angX = atan2(dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
                        angY = atan2(-dir.x, -dir.z);
                        aim.x = aim.y = aim.z = 0.0f;
                        pos.x = pos.z = 0.0f;
                        pos.y = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                        mtxRot(mtx, 57.29578f * angX, 57.29578f * angY, 0.0f);
                        PSMTXMultVec(mtx, &pos, &pos);
                        Hu3DLLightPosAimSetV(mdl, light, &pos, &aim);
                        break;
                    case 2:
                        Hu3DLLightInfinitytSet(mdl, light);
                        break;
                }
            }
        }
    }
}

void fn_1_3AC8(OMOBJ *obj)
{
    M534Stage *stage;
    M534SeSlot *slot;
    s32 i;

    stage = obj->data;
    slot = stage->se;
    for (i = 0; i < 32; i++, slot++) {
        slot->seId = -1;
        slot->handle = -1;
    }
}

void fn_1_3B1C(OMOBJ *obj)
{
    M534Stage *stage;
    M534SeSlot *slot;
    s32 i;

    stage = obj->data;
    slot = stage->se;
    for (i = 0; i < 32; i++, slot++) {
        if (slot->handle != -1 && HuAudFXStatusGet(slot->handle) != 2) {
            slot->seId = -1;
            slot->handle = -1;
        }
    }
}

void fn_1_3BA8(OMOBJ *obj, s32 seId)
{
    M534Stage *stage;
    M534SeSlot *slot;
    s32 i;

    stage = obj->data;
    slot = stage->se;
    for (i = 0; i < 32; i++, slot++) {
        if (slot->handle == -1) {
            slot->seId = seId;
            slot->handle = HuAudFXPlay(seId);
            return;
        }
    }
}

void fn_1_3C1C(OMOBJ *obj, s32 seId, s32 speed)
{
    M534Stage *stage;
    M534SeSlot *slot;
    s32 i;

    stage = obj->data;
    slot = stage->se;
    for (i = 0; i < 32; i++, slot++) {
        if (slot->handle != -1 && slot->seId == seId) {
            HuAudFXFadeOut(slot->handle, speed);
        }
    }
}

void fn_1_3CAC(HU3DMODEL *modelP, Mtx *mtx)
{
    GXColor color = { 0xC8, 0xC8, 0xFF, 0x00 };

    GXSetFog(GX_FOG_LIN, 1000.0f, 8000.0f, 10.0f, 20000.0f, color);
}

void fn_1_3D58(HU3DMODEL *modelP, Mtx *mtx)
{
    GXColor color = { 0xFF, 0xFF, 0xFF, 0x00 };

    GXSetFog(GX_FOG_NONE, 1000.0f, 8000.0f, 10.0f, 20000.0f, color);
}

void fn_1_3E04(OMOBJ *obj)
{
    M534Stage *stage;
    M534Cloud *cloud;
    f32 scale;
    s32 i;
    s16 mdl;

    stage = obj->data;
    cloud = lbl_1_data_190;
    for (i = 0; i < 5; i++, cloud++) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(cloud->dataNum, 0x10000000, HEAP_MODEL));
        obj->mdlId[i + 5] = mdl;
        stage->cloudPos[i] = cloud->pos;
        stage->cloudSpeed[i] = cloud->speed;
        scale = cloud->scale;
        Hu3DModelPosSetV(mdl, &cloud->pos);
        Hu3DModelScaleSet(mdl, scale, scale, scale);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 0);
    }
}

void fn_1_3F04(OMOBJ *obj)
{
    M534Stage *stage;
    s32 i;
    s16 mdl;

    stage = obj->data;
    for (i = 0; i < 5; i++) {
        stage->cloudPos[i].x += stage->cloudSpeed[i];
        mdl = obj->mdlId[i + 5];
        Hu3DModelPosSetV(mdl, &stage->cloudPos[i]);
    }
}

void fn_1_3FA0(OMOBJ *obj)
{
    M534Stage *stage;
    s32 i;
    s16 mdl;

    stage = obj->data;
    for (i = 0; i < 16; i++) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C000A, 0x10000000, HEAP_MODEL));
        obj->mdlId[i + 10] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 6);
        stage->dustActive[i] = 0;
    }
}

void fn_1_406C(OMOBJ *obj)
{
    M534Stage *stage;
    s32 i;
    s16 mdl;

    stage = obj->data;
    for (i = 0; i < 16; i++) {
        if (stage->dustActive[i] != 0) {
            mdl = obj->mdlId[i + 10];
            if (Hu3DMotionEndCheck(mdl) != 0) {
                Hu3DModelAttrSet(mdl, 1);
                stage->dustActive[i] = 0;
            }
        }
    }
}

void fn_1_4114(s32 side)
{
    OMOBJ *obj;
    M534Stage *stage;
    s32 i;
    s16 mdl;

    obj = lbl_1_bss_48;
    stage = obj->data;
    for (i = 0; i < 16; i++) {
        if (stage->dustActive[i] == 0) {
            stage->dustActive[i] = 1;
            mdl = obj->mdlId[i + 10];
            Hu3DModelPosSetV(mdl, &lbl_1_data_208[side]);
            Hu3DModelRotSet(mdl, 0.0f, 360.0 * (1.52587890625e-05 * (f32)(s32)(u16)frand()), 0.0f);
            Hu3DModelAttrReset(mdl, 1);
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DMotionTimeSet(mdl, 0.0f);
            return;
        }
    }
}

void fn_1_426C(OMOBJ *obj)
{
    M534Stage *stage;
    HSFOBJECT *hsfObj;
    s32 i;
    s16 mdl;

    stage = obj->data;
    mdl = obj->mdlId[0];
    for (i = 0; i < 4; i++) {
        hsfObj = Hu3DModelObjPtrGet(mdl, lbl_1_data_2C8[i]);
        if (hsfObj != NULL) {
            stage->buttBaseY[i] = hsfObj->mesh.base.pos.y;
        }
        stage->buttOfs[i] = 0.0f;
    }
}

void fn_1_430C(OMOBJ *obj)
{
    M534Stage *stage;
    HSFOBJECT *hsfObj;
    f32 y;
    s32 i;
    s16 mdl;

    stage = obj->data;
    mdl = obj->mdlId[0];
    for (i = 0; i < 4; i++) {
        y = stage->buttOfs[i];
        y *= 0.5;
        stage->buttOfs[i] = y;
        y += stage->buttBaseY[i];
        hsfObj = Hu3DModelObjPtrGet(mdl, lbl_1_data_2C8[i]);
        if (hsfObj != NULL) {
            hsfObj->mesh.base.pos.y = y;
        }
    }
}

void fn_1_43D4(s32 side)
{
    OMOBJ *obj;
    M534Stage *stage;

    obj = lbl_1_bss_48;
    stage = obj->data;
    stage->buttOfs[side] = -12.0f;
    if (side < 2) {
        HuAudFXPlay(0x7BD);
        return;
    }
    HuAudFXPlay(0x7BE);
}

void fn_1_4450(OMOBJ *obj)
{
    M534Stage *stage;

    stage = obj->data;
    stage->state = 0;
    stage->hitTimer = 0xC;
    stage->rate = 0.5f;
    stage->targetY = stage->footY = -710.0f;
}

void fn_1_449C(s32 side)
{
    OMOBJ *obj;
    M534Stage *stage;
    s32 lead;

    obj = lbl_1_bss_48;
    stage = obj->data;
    if (stage->state == 4) {
        fn_1_74B0(side, 1);
        if (--stage->hitTimer <= 0) {
            stage->hitTimer = 0x3C;
            if (stage->targetY < 0.0f) {
                stage->targetY += 60.0;
            }
            fn_1_5CB0(8);
            stage->dustCount = 0x14;
            stage->footAmp = 3.0f;
            stage->bodyAmp = 0.2f;
            stage->bodyAngle = 0.0f;
            lead = fn_1_4624();
            if (lead != -1) {
                fn_1_3BA8(obj, 0x7BF);
            }
            if (lead != 1) {
                fn_1_3BA8(obj, 0x7C0);
            }
        }
    }
}

s32 fn_1_4624(void)
{
    OMOBJ *obj;
    M534Stage *stage;
    s32 a;
    s32 b;

    obj = lbl_1_bss_48;
    stage = obj->data;
    a = fn_1_74E8(0);
    b = fn_1_74E8(1);
    if (a > b) {
        return 1;
    }
    if (a < b) {
        return -1;
    }
    return 0;
}

f32 fn_1_46A8(void)
{
    OMOBJ *obj;
    M534Stage *stage;
    f32 b;
    f32 diff;

    obj = lbl_1_bss_48;
    stage = obj->data;
    b = fn_1_74E8(1);
    diff = fn_1_74E8(0) - b;
    if (diff >= 0.0) {
        if (diff <= 4.0) {
            diff = 0.0f;
        }
        else {
            diff -= 4.0;
        }
    }
    else {
        if (diff >= -4.0) {
            diff = 0.0f;
        }
        else {
            diff += 4.0;
        }
    }
    diff *= 5.0;
    if (diff > 20.0) {
        diff = 20.0f;
    }
    if (diff < -20.0) {
        diff = -20.0f;
    }
    return diff;
}

f32 fn_1_4848(void)
{
    OMOBJ *obj;
    M534Stage *stage;
    f32 v;

    obj = lbl_1_bss_48;
    stage = obj->data;
    v = 0.0f;
    if (fn_1_4624()) {
        v = stage->rotLeft / 76.0;
    }
    else {
        v = stage->rotRight / 90.0;
    }
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    return v;
}

void fn_1_4970(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        omVibrate(i, 0x28, 0xC, 0);
    }
}

s32 fn_1_49BC(void)
{
    OMOBJ *obj = lbl_1_bss_48;
    M534Stage *stage = obj->data;

    return stage->state == 0xC;
}

s32 fn_1_49FC(void)
{
    OMOBJ *obj = lbl_1_bss_48;
    M534Stage *stage = obj->data;

    return stage->state == 8;
}

// NONMATCHING: register allocation of float/int locals and inlined fn_1_46A8/fn_1_4624 temporaries
void fn_1_4A3C(OMOBJ *obj)
{
    M534Stage *stage;
    HSFOBJECT *hsfObj;
    Vec pos;
    f32 n;
    s32 i;
    s16 mdl;

    stage = obj->data;
    switch (stage->state) {
        case 0:
            if (fn_1_16AC() == 5) {
                Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
                for (i = 0; i < 4; i++) {
                    omVibrate(i, 0x28, 0xC, 0);
                }
                stage->state = 1;
            }
            break;
        case 1:
            fn_1_5B64();
            if (fn_1_16AC() == 6) {
                stage->state = 2;
                stage->timer = 0;
                stage->rate = 0.1f;
                stage->targetY = -400.0f;
                Hu3DModelAttrReset(obj->mdlId[4], 0x40000002);
                Hu3DModelAttrReset(obj->mdlId[4], 1);
                stage->flag1B0 = 1;
                HuAudFXPlay(0x7BC);
            }
            break;
        case 2:
            if ((++stage->timer & 1) == 0) {
                fn_1_5B64();
            }
            if (stage->footY < -500.0) {
                Hu3DModelShadowSet(obj->mdlId[3]);
                stage->footAmp = 3.0f;
                stage->bodyAmp = 0.2f;
                stage->bodyAngle = 0.0f;
            }
            if (!(stage->footY < -400.1)) {
                stage->rate = 0.02f;
                stage->state = 3;
            }
            break;
        case 3:
            stage->dustCount = 5;
            if ((u32)fn_1_1694() == 2) {
                stage->state = 4;
                stage->timer = 0;
            }
            break;
        case 4:
            if ((u32)fn_1_1694() != 3) {
                if (fn_1_179C() == 0) {
                    stage->footRotY += 0.1 * (fn_1_46A8() - stage->footRotY);
                }
            }
            else {
                s32 lead;

                stage->state = 5;
                stage->timer = 0;
                stage->centerY = Center.y;
                lead = fn_1_4624();
                if (lead != -1) {
                    fn_1_3BA8(obj, 0x7BF);
                }
                if (lead != 1) {
                    fn_1_3BA8(obj, 0x7C0);
                }
            }
            break;
        case 5:
            stage->bodyAmp = 0.15f;
            stage->bodyAngle = 0.0f;
            if ((++stage->timer & 3) == 0) {
                fn_1_5CB0(3);
                stage->dustCount = 8;
                stage->footAmp = 5.0f;
                stage->targetY += 20.0;
                if (!(stage->targetY < 0.0f)) {
                    stage->targetY = 0.0f;
                    stage->state = 6;
                    stage->timer = 0;
                    fn_1_3C1C(obj, 0x7BF, 0x1F4);
                    fn_1_3C1C(obj, 0x7C0, 0x1F4);
                }
            }
            break;
        case 6:
            stage->bodyAmp = 0.1f;
            stage->state = 7;
            stage->timer = 0;
            break;
        case 7:
            stage->bodyAmp = 0.1f;
            if (!((f64)++stage->timer < 42.0)) {
                stage->state = 8;
                stage->timer = 0;
            }
            break;
        case 8:
            stage->vel = stage->vel - 0.1;
            if (fn_1_4624() != 0) {
                stage->rotLeft += stage->vel;
                if (stage->rotLeft > -40.0) {
                    break;
                }
            }
            else {
                stage->footRotY += 0.1 * (90.0f - stage->footRotY);
                stage->rotRight += stage->vel;
                if (stage->rotRight > -40.0) {
                    break;
                }
            }
            stage->state = 9;
            stage->timer = 0;
            break;
        case 9:
            stage->vel += 0.2;
            if (stage->vel > 0.0f) {
                stage->vel = 0.0f;
            }
            if (fn_1_4624() != 0) {
                stage->rotLeft += stage->vel;
            }
            else {
                stage->footRotY += 0.1 * (90.0f - stage->footRotY);
                stage->rotRight += stage->vel;
            }
            if (!(stage->vel < 0.0f)) {
                if (++stage->timer >= 0xF) {
                    stage->state = 0xA;
                    stage->timer = 0;
                    stage->seHandle = -1;
                }
            }
            break;
        case 10: {
            s32 done;
            s32 lead;

            done = 0;
            lead = fn_1_4624();
            stage->vel += 0.3;
            if (lead != 0) {
                stage->rotLeft += stage->vel;
                if (stage->rotLeft >= 76.0) {
                    stage->footAmp = stage->bodyAmp = 0.0f;
                    stage->rotLeft = 76.0f;
                    stage->vel = 0.5 * -stage->vel;
                    if (stage->vel < -1.0) {
                        stage->shakeAmp = -20.0 * stage->vel;
                    }
                    else {
                        done = 1;
                    }
                }
                if (stage->rotLeft >= 61.0) {
                    if (++stage->timer < 0xA) {
                        if (lead == -1) {
                            fn_1_5E20(2, &lbl_1_data_2E8[0]);
                        }
                        else {
                            fn_1_5E20(2, &lbl_1_data_2E8[1]);
                        }
                    }
                }
                n = 20.0f * lead;
                stage->footRotY += 0.05 * (n - stage->footRotY);
                if (stage->seHandle == -1) {
                    if (stage->rotLeft >= 50.0) {
                        if (lead == -1) {
                            stage->seHandle = HuAudFXPlay(0x7C1);
                        }
                        if (lead == 1) {
                            stage->seHandle = HuAudFXPlay(0x7C2);
                        }
                    }
                }
            }
            else {
                stage->rotRight += stage->vel;
                if (stage->rotRight >= 90.0) {
                    stage->footAmp = stage->bodyAmp = 0.0f;
                    stage->rotRight = 90.0f;
                    stage->vel = 0.3 * -stage->vel;
                    if (stage->vel < -1.0) {
                        stage->shakeAmp = -20.0 * stage->vel;
                    }
                    else {
                        done = 1;
                    }
                }
                if (stage->rotRight >= 75.0) {
                    if (++stage->timer < 0xA) {
                        fn_1_5E20(2, &lbl_1_data_2E8[0]);
                        fn_1_5E20(2, &lbl_1_data_2E8[1]);
                    }
                }
                stage->footRotY += 0.1 * (90.0f - stage->footRotY);
                if (stage->seHandle == -1) {
                    if (stage->rotRight >= 60.0) {
                        stage->seHandle = HuAudFXPlay(0x7C1);
                        stage->seHandle = HuAudFXPlay(0x7C2);
                    }
                }
            }
            if (done != 0) {
                stage->state = 0xB;
                stage->timer = 0;
            }
            break;
        }
        case 11:
            if (stage->shakeAmp == 0.0f) {
                stage->state = 0xC;
                stage->timer = 0;
                Center.y = stage->centerY;
            }
            break;
        case 12:
            break;
    }
    if (stage->shakeAmp >= 1.0) {
        Center.y = stage->centerY + (stage->shakeAmp * sin((3.141592653589793 * stage->shakeAngle) / 180.0)) MUL_SHAKE;
        stage->shakeAngle += 70.0f;
        stage->shakeAmp *= 0.9;
    }
    else {
        stage->shakeAmp = 0.0f;
    }
    stage->footY += stage->rate * (stage->targetY - stage->footY);
    stage->footAmp = 0.98 * stage->footAmp;
    stage->footAngle += 70.0f;
    stage->bodyAmp = 0.98 * stage->bodyAmp;
    stage->bodyAngle += 8.0f;
    mdl = obj->mdlId[3];
    hsfObj = Hu3DModelObjPtrGet(mdl, "l_han_foot");
    if (hsfObj != NULL) {
        hsfObj->mesh.base.pos.x = stage->footAmp * sin((3.141592653589793 * stage->footAngle) / 180.0);
        hsfObj->mesh.base.pos.y = stage->footY;
        hsfObj->mesh.base.rot.y = stage->footRotY;
    }
    hsfObj = Hu3DModelObjPtrGet(mdl, "l_han_body");
    if (hsfObj != NULL) {
        hsfObj->mesh.base.rot.x = stage->rotLeft + (2.0 * (stage->footAmp * sin((3.141592653589793 * stage->bodyAngle) / 180.0)));
        hsfObj->mesh.base.rot.z = stage->rotRight + (stage->bodyAmp * sin((3.141592653589793 * stage->bodyAngle) / 180.0));
    }
    if (stage->flag1B0 != 0) {
        mdl = obj->mdlId[4];
        if (Hu3DMotionEndCheck(mdl) != 0) {
            Hu3DModelAttrSet(mdl, 1);
            stage->flag1B0 = 0;
        }
        else {
            pos.x = 0.0f;
            pos.y = stage->footY;
            pos.z = 0.0f;
            Hu3DModelPosSetV(mdl, &pos);
        }
    }
    if (stage->dustCount > 0) {
        f32 step = 2.0f;
        n = stage->dustCount;
        while (n > 0.0f) {
            fn_1_5F94();
            n -= step;
        }
        stage->dustCount = stage->dustCount - 1.0;
    }
}

void fn_1_5B64(void)
{
    Vec pos;

    pos.x = 250.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
    pos.y = 80.0 + (100.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000)));
    pos.z = (250.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000))) - 500.0;
    fn_1_6458(&pos);
}

void fn_1_5CB0(s32 count)
{
    Vec pos;
    s32 i;

    for (i = 0; i < count; i++) {
        pos.x = 150.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
        pos.y = (50.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000))) - 50.0;
        pos.z = (150.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000))) - 500.0;
        fn_1_6458(&pos);
    }
}

void fn_1_5E20(s32 count, Vec *center)
{
    Vec pos;
    s32 i;

    for (i = 0; i < count; i++) {
        pos.x = center->x + (100.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000)));
        pos.y = center->y + (100.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000)));
        pos.z = center->z + (100.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000)));
        fn_1_6458(&pos);
    }
}

void fn_1_5F94(void)
{
    M534Stage *stage;
    Vec pos;
    Vec accel;
    f32 s;
    f32 c;
    f32 ang;
    f32 dist;
    f32 off;

    stage = lbl_1_bss_48->data;
    pos.y = stage->footY + (640.0 + (10.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000))));
    accel.y = (0.2 * (1.52587890625e-05 * (f32)(s32)(u16)frand())) - 1.5;
    ang = stage->footRotY;
    s = sin((3.141592653589793 * ang) / 180.0);
    c = cos((3.141592653589793 * ang) / 180.0);
    if (fabs(ang) < 8.0f) {
        dist = 130.0f;
    }
    else {
        dist = 140.0f;
    }
    off = 200.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
    pos.x = (c * -dist) + (s * off);
    pos.z = ((s * -dist) + (c * off)) - 500.0;
    accel.x = -5.0 * c;
    accel.z = -5.0 * s;
    fn_1_6938(&pos, &accel);
    off = 200.0 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
    pos.x = (c * dist) + (s * off);
    pos.z = ((s * dist) + (c * off)) - 500.0;
    accel.x = 5.0 * c;
    accel.z = 5.0 * s;
    fn_1_6938(&pos, &accel);
}

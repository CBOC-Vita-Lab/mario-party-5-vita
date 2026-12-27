#include "REL/m523Dll.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_12C(s16 mode, s16 frameNo);
void fn_1_524(s16 mode, s16 frameNo);
void fn_1_634(s16 mode, s16 frameNo);
void fn_1_674(s16 mode, s16 frameNo);
void fn_1_6CC(s16 mode, s16 frameNo);
void fn_1_714(s16 mode, s16 frameNo);
void fn_1_76C(s16 mode, s16 frameNo);
void fn_1_8C0(s16 mode, s16 frameNo);
void fn_1_8D4(s16 mode, s16 frameNo);
void fn_1_8E8(OMOBJ *obj);
void fn_1_BB0(void);
f32 fn_1_C88(Vec *a, Vec *b);
f32 fn_1_CEC(f32 a, f32 b);
f32 fn_1_D58(Vec *p, Vec *a, Vec *b, Vec *out);
void fn_1_E58(Vec *pos, s16 *pan, s16 *vol);
s32 fn_1_F34(Vec *pos, s16 fx);
void fn_1_1014(void);
M523Camera *fn_1_1068(M523Camera *src);
void fn_1_1154(M523Camera *camera);
s16 fn_1_11A4(M523Light *light);
void fn_1_1200(OMOBJ *obj);
void fn_1_1678(M523Camera *camera);
void fn_1_1724(M523Camera *camera);
void fn_1_1754(M523Camera *camera);
void fn_1_1E18(M523Camera *camera);
void fn_1_221C(OMOBJ *obj);
OMOBJ *MgCameraMoveEntry(M523Camera *camera, M523Camera *dest, f32 time);
s32 fn_1_2534(OMOBJ *obj);
void fn_1_2568(OMOBJ *obj);
void fn_1_259C(OMOBJ *obj);
void fn_1_26E4(M523Camera *camera, u32 time, u32 amp);
f32 fn_1_27A0(s16 pad);
f32 fn_1_2924(s16 pad);
void fn_1_2A34(OMOBJ *obj);
void fn_1_2AE4(OMOBJ *obj);
OMOBJ *fn_1_2B1C(void (**funcTbl)(OMOBJ *));
void MgFlowSet(OMOBJ *obj, s32 step);
void MgFlowNext(OMOBJ *obj);
s32 fn_1_2CBC(OMOBJ *obj);
s32 fn_1_2CD8(OMOBJ *obj, s32 step);
void fn_1_2D24(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record);
s32 fn_1_2D58(OMOBJ *obj);
void fn_1_2D94(OMOBJ *obj);
void fn_1_2DD4(void);
void fn_1_2DD8(OMOBJ *obj);
void fn_1_2E50(OMOBJ *obj);
void fn_1_2EB4(OMOBJ *obj, s16 type, s16 sub);
void fn_1_2F70(OMOBJ *obj);
void fn_1_3024(OMOBJ *obj);
void fn_1_30D8(OMOBJ *obj);
void fn_1_3178(M523Player *player, s16 no);
s32 fn_1_3244(Vec *pos, Vec *target, Vec *rot, f32 speed);
f32 fn_1_3368(f32 from, f32 to, f32 step);
s32 fn_1_34D8(Vec *a, Vec *b, Vec *c, f32 radius);
void fn_1_3710(Vec *a, Vec *b, Vec *c, Vec *out);
f32 fn_1_3788(Vec *normal, Vec *origin, Vec *point);
s32 fn_1_37CC(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out);

// player.c
void fn_1_39DC(void);
void fn_1_405C(void);
void fn_1_4858(void);
void fn_1_7C84(OMOBJ *obj);

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (*ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (*dtors)();
        dtors++;
    }
}

char lbl_1_data_0[] = "MgCameraMoveEntry : Camera Number Different\n";
char lbl_1_data_2D[] = "MgFlowSet : Value is Max Over\n";
char lbl_1_data_4C[] = "MgFlowNext : Value is Max Over\n";

M523Camera lbl_1_data_6C = {
    1, 1, 20.0f, 20.0f, 8000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 190.0f, 72.0f },
    -20.0f, 0.0f, 0.0f, 1000.0f,
};

M523Camera lbl_1_data_B4 = {
    1, 1, 20.0f, 20.0f, 8000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 259.0f, 72.0f },
    -42.5f, 0.0f, 0.0f, 4886.4f,
};

M523Camera lbl_1_data_FC = {
    1, 1, 20.0f, 20.0f, 8000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 300.0f, 72.0f },
    -30.0f, 0.0f, 0.0f, 2800.0f,
};

M523Camera lbl_1_data_144 = {
    1, 1, 20.0f, 20.0f, 8000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 400.0f, 72.0f },
    -8.6f, 0.0f, 0.0f, 2800.0f,
};

Vec lbl_1_data_18C = { 0.0f, 100000.0f, 1.0f };
Vec lbl_1_data_198 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_1A4 = { 0.0f, 0.0f, 0.0f };
Vec lbl_1_data_1B0 = { 0.0f, 0.0f, 0.0f };

MGSEQ_PARAM lbl_1_data_1BC = {
    0x1E,
    2,
    fn_1_12C,
    fn_1_524,
    fn_1_634,
    fn_1_6CC,
    fn_1_714,
    fn_1_76C,
    fn_1_8C0,
    NULL,
    fn_1_8D4,
};

Vec lbl_1_data_1E4[3] = {
    { 0.0f, 0.0f, 600.0f },
    { -485.0f, 0.0f, -342.0f },
    { 570.0f, 0.0f, -120.0f },
};

OMOBJ *lbl_1_bss_0;
OMOBJ *lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_C;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
s32 lbl_1_bss_24[8];
M523Camera lbl_1_bss_44;
s16 lbl_1_bss_8C[6];
M523Camera lbl_1_bss_98;
s16 lbl_1_bss_E0;
OMOBJMAN *lbl_1_bss_E4;

static inline s32 M523CamMoveBusy(OMOBJ *obj)
{
    M523CamMove *move = obj->data;

    if (move->flag & 2) {
        return 1;
    }
    return 0;
}

static inline void M523ObjDel(OMOBJ *obj)
{
    omDelObjEx(lbl_1_bss_E4, obj);
}

void ObjectSetup(void)
{
    lbl_1_bss_E4 = omInitObjMan(200, 0x1000);
    lbl_1_bss_E0 = -1;
    omGameSysInit(lbl_1_bss_E4);
    MgSeqCreatePrio(&lbl_1_data_1BC, 2000);
    MgSeqModeHookAdd(4, fn_1_674);
    MgSeqModeDelaySet(2, 300);
    MgSeqModeDelaySet(7, 300);
}

const s32 lbl_1_rodata_8C[5] = { 0x510000, 0x510001, 0x510002, 0x510005, 0x510003 };

const M523Light lbl_1_rodata_A0 = { { -800.0f, 1500.0f, 800.0f }, { 800.0f, -1500.0f, -800.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } };

void fn_1_12C(s16 mode, s16 frameNo)
{
    s16 mdlId[3];
    M523Light light;
    s16 base;
    s16 lightId;
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_bss_8C[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_8C[i], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8C[i], 0x40000001);
        Hu3DModelPosSet(lbl_1_bss_8C[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_8C[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_8C[i], 0);
    }
    Hu3DModelLayerSet(lbl_1_bss_8C[1], 3);
    Hu3DMotionSpeedSet(lbl_1_bss_8C[3], 0.4f);
    base = Hu3DModelCreate(HuDataSelHeapReadNum(0x510004, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            mdlId[i] = base;
        } else {
            mdlId[i] = Hu3DModelLink(base);
        }
        Hu3DModelPosSetV(mdlId[i], &lbl_1_data_1E4[i]);
        Hu3DModelLayerSet(mdlId[i], 2);
    }
    fn_1_1068(&lbl_1_data_6C);
    lbl_1_bss_44 = lbl_1_data_6C;
    light = lbl_1_rodata_A0;
    lightId = Hu3DGLightCreateV(&light.pos, &light.dir, &light.color);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(1.0f, lbl_1_data_B4.near, 100000.0f);
    Hu3DShadowTPLvlSet(0.35f);
    Hu3DShadowPosSet(&lbl_1_data_18C, &lbl_1_data_198, &lbl_1_data_1A4);
    Hu3DModelShadowMapSet(lbl_1_bss_8C[0]);
    Hu3DModelShadowMapSet(lbl_1_bss_8C[1]);
    for (i = 0; i < 3; i++) {
        Hu3DModelShadowMapSet(mdlId[i]);
    }
    fn_1_39DC();
    lbl_1_bss_8 = -1;
    lbl_1_bss_24[0] = 10;
    lbl_1_bss_20 = 0;
    Hu3DModelAttrSet(lbl_1_bss_8C[0], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_8C[0], 0x40000001);
    omAddObjEx(lbl_1_bss_E4, 0x1300, 0, 0, -1, fn_1_8E8);
    lbl_1_bss_C = HuAudFXPlay(0x751);
    lbl_1_bss_18 = 0;
    lbl_1_bss_14 = 0;
    MgSeqModeNext();
}

void fn_1_524(s16 mode, s16 frameNo)
{
    if (frameNo == 30) {
        HuAudFXPlay(0x74A);
    }
    switch (lbl_1_bss_14) {
        case 3:
            lbl_1_bss_4 = MgCameraMoveEntry(&lbl_1_bss_44, &lbl_1_data_B4, 30.0f);
            lbl_1_bss_14 = 4;
            break;
        case 4:
            if (M523CamMoveBusy(lbl_1_bss_4) == 0) {
                M523ObjDel(lbl_1_bss_4);
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_634(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_10 = HuAudSStreamPlay(0x34);
    }
}

void fn_1_674(s16 mode, s16 frameNo)
{
    lbl_1_bss_1C = 0;
    fn_1_405C();
    omAddObjEx(lbl_1_bss_E4, 0x1100, 0, 0, -1, fn_1_7C84);
}

void fn_1_6CC(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_13C->state == 2) {
        lbl_1_bss_1C = 1;
        MgSeqModeNext();
    }
}

void fn_1_714(s16 mode, s16 frameNo)
{
    lbl_1_bss_18 = 2;
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_10, 100);
        fn_1_BB0();
        fn_1_4858();
    }
}

void fn_1_76C(s16 mode, s16 frameNo)
{
    s32 allDone;
    s32 i;

    allDone = 1;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_140[i]->unk54 == 0) {
            allDone = 0;
        }
    }
    if (lbl_1_bss_0 == NULL) {
        if (allDone != 0) {
            if (lbl_1_bss_1C == 0) {
                lbl_1_bss_0 = MgCameraMoveEntry(&lbl_1_bss_44, &lbl_1_data_FC, 30.0f);
            } else {
                lbl_1_bss_0 = MgCameraMoveEntry(&lbl_1_bss_44, &lbl_1_data_144, 30.0f);
            }
        }
    } else {
        if (M523CamMoveBusy(lbl_1_bss_0) == 0) {
            M523ObjDel(lbl_1_bss_0);
            MgSeqModeNext();
        }
    }
}

void fn_1_8C0(s16 mode, s16 frameNo)
{
    lbl_1_bss_18 = 4;
}

void fn_1_8D4(s16 mode, s16 frameNo)
{
    lbl_1_bss_18 = 5;
}

void fn_1_8E8(OMOBJ *obj)
{
    s32 i;
    s32 moving;
    s16 vol;
    f32 rate;

    if (lbl_1_bss_18 != 5) {
        rate = (lbl_1_bss_44.dist - lbl_1_data_6C.dist) / (lbl_1_data_B4.dist - lbl_1_data_6C.dist);
        vol = 127.0f - (63.0f * rate);
        HuAudFXVolSet(lbl_1_bss_C, vol);
        moving = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_140[i]->grp != 0 && lbl_1_bss_140[i]->state != 6 && PSVECMag(&lbl_1_bss_140[i]->vel) > 0.1f) {
                moving = 1;
            }
        }
        if (moving != 0) {
            if (lbl_1_bss_8 == -1) {
                lbl_1_bss_8 = HuAudFXPlay(0x74B);
            }
        } else if (lbl_1_bss_8 != -1) {
            HuAudFXStop(lbl_1_bss_8);
            lbl_1_bss_8 = -1;
        }
        if (lbl_1_bss_20 != 0) {
            if (Hu3DMotionEndCheck(lbl_1_bss_8C[0]) != 0) {
                Hu3DModelAttrSet(lbl_1_bss_8C[0], 0x40000002);
                lbl_1_bss_24[0] = frandmod(120) + 120;
                lbl_1_bss_20 = 0;
            }
        } else if (lbl_1_bss_24[0] > 0) {
            lbl_1_bss_24[0]--;
            if (lbl_1_bss_24[0] == 0) {
                HuAudFXPlay(0x752);
                Hu3DModelAttrReset(lbl_1_bss_8C[0], 0x40000002);
                Hu3DMotionTimeSet(lbl_1_bss_8C[0], 0.0f);
                lbl_1_bss_20 = 1;
            }
        }
    }
}

void fn_1_BB0(void)
{
    s16 winner[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        winner[i] = -1;
        if (lbl_1_bss_1C == lbl_1_bss_140[i]->grp) {
            winner[i] = lbl_1_bss_140[i]->charNo;
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[i].mgCoinBonus = 10;
            }
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
}

f32 fn_1_C88(Vec *a, Vec *b)
{
    Vec diff;

    PSVECSubtract(b, a, &diff);
    return M523_RAD2DEG(atan2(diff.x, diff.z));
}

f32 fn_1_CEC(f32 a, f32 b)
{
    f32 diff;

    diff = b - a;
    if (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

f32 fn_1_D58(Vec *p, Vec *a, Vec *b, Vec *out)
{
    Vec ab;
    Vec ap;
    Vec proj;
    Vec perp;
    f32 lenSq;
    f32 t;

    PSVECSubtract(b, a, &ab);
    PSVECSubtract(p, a, &ap);
    lenSq = PSVECSquareMag(&ab);
    t = PSVECDotProduct(&ab, &ap) / lenSq;
    if (t < 0.0f || t > 1.0f) {
        return -1.0f;
    }
    PSVECScale(&ab, &proj, t);
    PSVECAdd(a, &proj, out);
    PSVECSubtract(&proj, &ap, &perp);
    return PSVECMag(&perp);
}

void fn_1_E58(Vec *pos, s16 *vol, s16 *pan)
{
    Vec scr;

    Hu3D3Dto2D(pos, (s16)lbl_1_bss_44.no, &scr);
    *pan = 48.0f + (32.0f * (scr.x / 576.0f));
    *vol = 96.0f + (31.0f * (scr.y / 480.0f));
}

s32 fn_1_F34(Vec *pos, s16 fx)
{
    Vec scr;
    s16 pan;
    s16 vol;

    Hu3D3Dto2D(pos, (s16)lbl_1_bss_44.no, &scr);
    pan = 48.0f + (32.0f * (scr.x / 576.0f));
    vol = 96.0f + (31.0f * (scr.y / 480.0f));
    return HuAudFXPlayVolPan(fx, vol, pan);
}

void fn_1_1014(void)
{
    lbl_1_bss_E4 = omInitObjMan(200, 0x1000);
    lbl_1_bss_E0 = -1;
    omGameSysInit(lbl_1_bss_E4);
}

M523Camera *fn_1_1068(M523Camera *src)
{
    M523Camera *camera;

    camera = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M523Camera), 0x10000000);
    *camera = *src;
    Hu3DCameraCreate(src->no);
    Hu3DCameraViewportSet(src->no, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(src->no, src->fov, src->near, src->far, 1.2f);
    fn_1_1154(src);
    return camera;
}

void fn_1_1154(M523Camera *camera)
{
    if (camera->mode == 1) {
        fn_1_1754(camera);
    }
    Hu3DCameraPosSetV(camera->no, &camera->pos, &camera->up, &camera->target);
}

s16 fn_1_11A4(M523Light *light)
{
    s16 id;

    id = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightStaticSet(id, 1);
    Hu3DGLightInfinitytSet(id);
    return id;
}

void fn_1_1200(OMOBJ *obj)
{
    M523Camera *camera;

    camera = (M523Camera *)obj->work[0];
    if (HuPadBtn[0] & 0x800) {
        if (HuPadBtnDown[0] & 0x1000) {
            *camera = lbl_1_bss_98;
        }
        if (HuPadBtnDown[0] & 0x200) {
            obj->work[1]++;
            if (obj->work[1] == 2) {
                obj->work[1] = 0;
            }
        }
        switch (obj->work[1]) {
            case 0:
                camera->pos.z -= 0.1f * HuPadTrigL[0];
                camera->pos.z += 0.1f * HuPadTrigR[0];
                camera->pos.x += 0.1f * HuPadStkX[0];
                camera->pos.y += 0.1f * HuPadStkY[0];
                fn_1_1E18(camera);
                break;
            case 1:
                camera->rotX -= 0.1f * HuPadStkY[0];
                camera->rotY += 0.1f * HuPadStkX[0];
                camera->dist -= 0.1f * HuPadTrigL[0];
                camera->dist += 0.1f * HuPadTrigR[0];
                fn_1_1754(camera);
                break;
        }
        if (HuPadBtn[0] & 0x400) {
            camera->target.z -= 0.1f * HuPadSubStkY[0];
        } else {
            camera->target.x += 0.1f * HuPadSubStkX[0];
            camera->target.y += 0.1f * HuPadSubStkY[0];
        }
        Hu3DCameraPosSetV(camera->no, &camera->pos, &camera->up, &camera->target);
    }
}

void fn_1_1678(M523Camera *camera)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_E4, 0x4000, 0, 0, -1, fn_1_1200);
    obj->work[0] = (u32)camera;
    if (camera->mode == 0) {
        obj->work[1] = 0;
    } else {
        obj->work[1] = 1;
    }
    lbl_1_bss_98 = *camera;
}

void fn_1_1724(M523Camera *camera)
{
    lbl_1_bss_98 = *camera;
}

void fn_1_1754(M523Camera *camera)
{
    Vec axis;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 f28;
    f32 f27;
    f32 f26;

    rotX = camera->rotX;
    rotY = camera->rotY;
    rotZ = camera->rotZ;
    camera->pos.x = camera->target.x + (camera->dist * (sin(M523_DEG2RAD(rotY)) * cos(M523_DEG2RAD(rotX))));
    camera->pos.y = camera->target.y + (camera->dist * -sin(M523_DEG2RAD(rotX)));
    camera->pos.z = camera->target.z + (camera->dist * (cos(M523_DEG2RAD(rotY)) * cos(M523_DEG2RAD(rotX))));
    PSVECSubtract(&camera->pos, &camera->target, &axis);
    PSVECNormalize(&axis, &axis);
    f28 = sin(M523_DEG2RAD(rotY)) * sin(M523_DEG2RAD(rotX));
    f27 = cos(M523_DEG2RAD(rotX));
    f26 = cos(M523_DEG2RAD(rotY)) * sin(M523_DEG2RAD(rotX));
    camera->up.x = (f28 * ((axis.x * axis.x) + ((1.0f - (axis.x * axis.x)) * cos(M523_DEG2RAD(rotZ)))))
        + (f27 * (((axis.x * axis.y) * (1.0 - cos(M523_DEG2RAD(rotZ)))) - (axis.z * sin(M523_DEG2RAD(rotZ)))))
        + (f26 * (((axis.x * axis.z) * (1.0 - cos(M523_DEG2RAD(rotZ)))) + (axis.y * sin(M523_DEG2RAD(rotZ)))));
    camera->up.y = (f27 * ((axis.y * axis.y) + ((1.0f - (axis.y * axis.y)) * cos(M523_DEG2RAD(rotZ)))))
        + (f28 * (((axis.x * axis.y) * (1.0 - cos(M523_DEG2RAD(rotZ)))) + (axis.z * sin(M523_DEG2RAD(rotZ)))))
        + (f26 * (((axis.y * axis.z) * (1.0 - cos(M523_DEG2RAD(rotZ)))) - (axis.x * sin(M523_DEG2RAD(rotZ)))));
    camera->up.z = (f26 * ((axis.z * axis.z) + ((1.0f - (axis.z * axis.z)) * cos(M523_DEG2RAD(rotZ)))))
        + ((f28 * (((axis.x * axis.z) * (1.0 - cos(M523_DEG2RAD(rotZ)))) - (axis.y * sin(M523_DEG2RAD(rotZ)))))
           + (f27 * (((axis.y * axis.z) * (1.0 - cos(M523_DEG2RAD(rotZ)))) + (axis.x * sin(M523_DEG2RAD(rotZ))))));
    PSVECNormalize(&camera->up, &camera->up);
}

void fn_1_1E18(M523Camera *camera)
{
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ang;
    s32 i;
    s32 j;
    f32 mtx[4][4];
    f32 zcol;
    f32 xv;
    f32 yv;

    dx = camera->pos.x - camera->target.x;
    dy = camera->pos.y - camera->target.y;
    dz = camera->pos.z - camera->target.z;
    camera->dist = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
    ang = M523_RAD2DEG(atan2(dz, dx));
    camera->rotY = -(ang - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M523_DEG2RAD(-ang));
    mtx[2][0] = -sin(M523_DEG2RAD(-ang));
    mtx[0][2] = sin(M523_DEG2RAD(-ang));
    mtx[1][1] = mtx[3][3] = 1.0f;
    xv = (dz * mtx[2][0]) + ((dx * mtx[0][0]) + (dy * mtx[1][0]));
    yv = (dz * mtx[2][1]) + ((dx * mtx[0][1]) + (dy * mtx[1][1]));
    zcol = (dz * mtx[2][3]) + ((dx * mtx[0][3]) + (dy * mtx[1][3]));
    camera->rotX = -M523_RAD2DEG(atan2(yv, xv));
    camera->rotZ = 0.0f;
}

OMOBJ *MgCameraMoveEntry(M523Camera *camera, M523Camera *dest, f32 time);

void fn_1_221C(OMOBJ *obj)
{
    M523CamMove *move;
    M523Camera *camera;
    M523Camera *start;
    M523Camera *end;
    f32 t;

    move = obj->data;
    if (move->flag & 2) {
        camera = move->camera;
        start = &move->start;
        end = &move->end;
        move->time += 1.0f;
        t = move->time / move->maxTime;
        if (camera->mode == 0) {
            camera->pos.x = start->pos.x + (t * (end->pos.x - start->pos.x));
            camera->pos.y = start->pos.y + (t * (end->pos.y - start->pos.y));
            camera->pos.z = start->pos.z + (t * (end->pos.z - start->pos.z));
        } else {
            camera->dist = start->dist + (t * (end->dist - start->dist));
            camera->rotX = start->rotX + (t * (end->rotX - start->rotX));
            camera->rotY = start->rotY + (t * (end->rotY - start->rotY));
        }
        camera->target.x = start->target.x + (t * (end->target.x - start->target.x));
        camera->target.y = start->target.y + (t * (end->target.y - start->target.y));
        camera->target.z = start->target.z + (t * (end->target.z - start->target.z));
        if (move->time >= move->maxTime) {
            *camera = *end;
            move->flag &= ~2;
        }
        fn_1_1154(camera);
    }
}

OMOBJ *MgCameraMoveEntry(M523Camera *camera, M523Camera *dest, f32 time)
{
    OMOBJ *obj;
    M523CamMove *move;

    if (camera->no != dest->no) {
        OSReport(lbl_1_data_0);
        return;
    }
    obj = omAddObjEx(lbl_1_bss_E4, 0x2000, 0, 0, -1, fn_1_221C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M523CamMove), 0x10000000);
    move = obj->data;
    move->maxTime = time;
    move->time = 0.0f;
    move->camera = camera;
    move->start = *camera;
    move->end = *dest;
    move->flag = 3;
    if (camera->mode == 1) {
        fn_1_1754(&move->start);
        fn_1_1754(&move->end);
    }
    return obj;
}

s32 fn_1_2534(OMOBJ *obj)
{
    M523CamMove *move = obj->data;

    if (move->flag & 2) {
        return 1;
    }
    return 0;
}

void fn_1_2568(OMOBJ *obj)
{
    omDelObjEx(lbl_1_bss_E4, obj);
}

void fn_1_259C(OMOBJ *obj)
{
    M523Camera *camera;
    s32 amp;

    camera = obj->data;
    amp = obj->work[1];
    if (obj->work[0] == 0) {
        fn_1_1154((M523Camera *)obj->work[2]);
        omDelObjEx(lbl_1_bss_E4, obj);
        return;
    }
    camera->target.x = (((M523Camera *)obj->work[2])->target.x + (s32)frandmod(amp * 2)) - amp;
    camera->target.y = (((M523Camera *)obj->work[2])->target.y + (s32)frandmod(amp * 2)) - amp;
    fn_1_1154(camera);
    obj->work[0]--;
}

void fn_1_26E4(M523Camera *camera, u32 time, u32 amp)
{
    OMOBJ *obj;
    M523Camera *dst;

    obj = omAddObjEx(lbl_1_bss_E4, 0x2000, 0, 0, -1, fn_1_259C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M523Camera), 0x10000000);
    dst = obj->data;
    obj->work[0] = time;
    obj->work[1] = amp;
    *dst = *camera;
    obj->work[2] = (u32)camera;
}

f32 fn_1_27A0(s16 pad)
{
    f32 sq;

    sq = (HuPadStkX[pad] * HuPadStkX[pad]) + (HuPadStkY[pad] * HuPadStkY[pad]);
    return sqrtf(sq);
}

f32 fn_1_2924(s16 pad)
{
    f32 ang;

    ang = M523_RAD2DEG(atan2((f32)HuPadStkY[pad], (f32)HuPadStkX[pad])) - 90.0;
    if (ang < 0.0f) {
        ang += 360.0f;
    }
    return ang;
}

void fn_1_2AE4(OMOBJ *obj);

void fn_1_2A34(OMOBJ *obj)
{
    M523Flow *flow;

    flow = obj->data;
    if (omSysExitReq != 0) {
        if (lbl_1_bss_E0 != -1) {
            HuAudFadeOut(1000);
            lbl_1_bss_E0 = -1;
        }
        obj->objFunc = fn_1_2AE4;
        WipeCreate(2, 6, 60);
        return;
    }
    flow->funcTbl[flow->step](obj);
}

void fn_1_2AE4(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

OMOBJ *fn_1_2B1C(void (**funcTbl)(OMOBJ *))
{
    OMOBJ *obj;
    M523Flow *flow;
    s32 i;
    s32 count;

    for (count = 0; funcTbl[count] != NULL; count++) { }
    obj = omAddObjEx(lbl_1_bss_E4, 0x2000, 0, 0, -1, fn_1_2A34);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M523Flow), 0x10000000);
    flow = obj->data;
    flow->stepMax = count;
    flow->funcTbl = funcTbl;
    flow->step = 0;
    flow->mesId = -1;
    for (i = 0; i < 16; i++) {
        flow->work[i] = 0;
    }
    return obj;
}

void MgFlowSet(OMOBJ *obj, s32 step)
{
    M523Flow *flow;

    flow = obj->data;
    if (step >= flow->stepMax) {
        OSReport(lbl_1_data_2D);
        return;
    }
    flow->step = step;
}

void MgFlowNext(OMOBJ *obj)
{
    M523Flow *flow;

    flow = obj->data;
    if (flow->step == flow->stepMax - 1) {
        OSReport(lbl_1_data_4C);
        return;
    }
    flow->step++;
}

s32 fn_1_2CBC(OMOBJ *obj)
{
    M523Flow *flow;

    flow = obj->data;
    return flow->step;
}

s32 fn_1_2CD8(OMOBJ *obj, s32 step)
{
    M523Flow *flow;

    flow = obj->data;
    if (step == fn_1_2CBC(obj)) {
        return 1;
    }
    return 0;
}

void fn_1_2D24(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record)
{
    M523Flow *flow;

    flow = obj->data;
    flow->timerType = type;
    flow->timerMax = max * 60;
    flow->timerEnd = end * 60;
    flow->timerRecord = record * 60;
}

s32 fn_1_2D58(OMOBJ *obj)
{
    M523Flow *flow;

    flow = obj->data;
    return MgTimerDoneCheck(flow->timer);
}

void fn_1_2D94(OMOBJ *obj)
{
    M523Flow *flow;

    flow = obj->data;
    if (flow->timer->stopF == 0) {
        flow->timer->stopF = 1;
        flow->timer->mode = 1;
    }
}

void fn_1_2DD4(void)
{
}

void fn_1_2DD8(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        MgFlowNext(obj);
    }
}

void fn_1_2E50(OMOBJ *obj)
{
    if (lbl_1_bss_E0 != -1) {
        HuAudFadeOut(1000);
        lbl_1_bss_E0 = -1;
    }
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_2EB4(OMOBJ *obj, s16 type, s16 sub)
{
    M523Flow *flow;

    flow = obj->data;
    if (flow->mesId == -1) {
        flow->mesId = GameMesCreate(type, sub);
        return;
    }
    if (GameMesStatGet(flow->mesId) == 0) {
        flow->mesId = -1;
        MgFlowNext(obj);
    }
}

void fn_1_2F70(OMOBJ *obj)
{
    fn_1_2EB4(obj, 2, 0);
}

void fn_1_3024(OMOBJ *obj)
{
    fn_1_2EB4(obj, 2, 1);
}

void fn_1_30D8(OMOBJ *obj)
{
    M523Flow *flow;

    flow = obj->data;
    flow->timer = MgTimerCreate(flow->timerType);
    MgTimerParamSet(flow->timer, flow->timerMax, flow->timerEnd, flow->timerRecord);
    MgTimerModeOnSet(flow->timer, 1);
    MgFlowNext(obj);
}

void fn_1_3178(M523Player *player, s16 no)
{
    player->no = no;
    player->charNo = GwPlayerConf[no].charNo;
    player->padNo = GwPlayerConf[no].padNo;
    player->grp = GwPlayerConf[no].grp;
    player->type = GwPlayerConf[no].type;
    player->dif = GwPlayerConf[no].dif;
    player->state = 0;
    player->pos.x = player->pos.y = player->pos.z = 0.0f;
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
}

s32 fn_1_3244(Vec *pos, Vec *target, Vec *rot, f32 speed)
{
    Vec dir;
    f32 dist;

    PSVECSubtract(target, pos, &dir);
    dist = PSVECMag(&dir);
    if (dist == 0.0f) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, speed);
    if (PSVECMag(&dir) >= dist) {
        *pos = *target;
        return 1;
    }
    PSVECAdd(pos, &dir, pos);
    rot->y = M523_RAD2DEG(atan2(dir.x, dir.z));
    return 0;
}

f32 fn_1_3368(f32 from, f32 to, f32 step)
{
    f32 diff;
    f32 res;

    diff = fmodf(to - from, 360.0f);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    if (fabs(diff) > step) {
        if (diff < 0.0f) {
            diff = -step;
        } else {
            diff = step;
        }
    }
    res = fmodf(from + diff, 360.0f);
    if (res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

s32 fn_1_34D8(Vec *a, Vec *b, Vec *c, f32 radius)
{
    Vec delta;
    Vec diff;
    Vec orig;
    f32 mag;
    f32 ang;

    orig = *b;
    while (1) {
        PSVECSubtract(b, a, &delta);
        if (PSVECMag(&delta) == 0.0f) {
            return 0;
        }
        PSVECSubtract(b, c, &diff);
        mag = PSVECMag(&diff);
        if (mag < radius) {
            if (mag != 0.0f) {
                PSVECNormalize(&diff, &diff);
                PSVECScale(&diff, &diff, radius);
                PSVECAdd(c, &diff, b);
            } else {
                *b = *a;
            }
            PSVECSubtract(b, a, &diff);
            if (PSVECMag(&diff) < 0.001f) {
                mag = PSVECMag(&delta);
                ang = M523_RAD2DEG(atan2(diff.z, diff.x));
                ang += 30.0f;
                delta.x = mag * sin(M523_DEG2RAD(ang));
                delta.z = mag * cos(M523_DEG2RAD(ang));
                PSVECAdd(a, &delta, b);
                continue;
            }
            return 1;
        }
        return 0;
    }
}

void fn_1_3710(Vec *a, Vec *b, Vec *c, Vec *out)
{
    Vec v1;
    Vec v2;

    PSVECSubtract(c, b, &v1);
    PSVECSubtract(b, a, &v2);
    PSVECCrossProduct(&v1, &v2, out);
    PSVECNormalize(out, out);
}

f32 fn_1_3788(Vec *normal, Vec *origin, Vec *point)
{
    Vec diff;

    PSVECSubtract(point, origin, &diff);
    return PSVECDotProduct(normal, &diff);
}

s32 fn_1_37CC(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out)
{
    Vec dir;
    f32 d1;
    f32 d2;

    PSVECSubtract(b, a, &dir);
    d1 = fn_1_3788(normal, origin, a);
    d2 = fn_1_3788(normal, b, a);
    if (d2 == 0.0f) {
        return 0;
    }
    PSVECScale(&dir, &dir, d1 / d2);
    PSVECAdd(a, &dir, out);
    return 1;
}


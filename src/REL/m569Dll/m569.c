#include "REL/m569Dll.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
int _prolog(void);
void _epilog(void);
void fn_1_110(s16 mode, s16 frameNo);
void fn_1_820(s16 mode, s16 frameNo);
void fn_1_94C(s16 mode, s16 frameNo);
void fn_1_9C4(s16 mode, s16 frameNo);
void fn_1_DD0(s16 mode, s16 frameNo);
void fn_1_E20(s16 mode, s16 frameNo);
void fn_1_FA8(s16 mode, s16 frameNo);
void fn_1_1010(s16 mode, s16 frameNo);
void fn_1_1148(void);
M569Camera *fn_1_119C(M569Camera *src);
void fn_1_1288(M569Camera *camera);
s16 fn_1_12D8(M569Light *light);
void fn_1_1334(OMOBJ *obj);
void fn_1_17AC(M569Camera *camera);
void fn_1_1858(M569Camera *camera);
void fn_1_1888(M569Camera *camera);
void fn_1_1F4C(M569Camera *camera);
void fn_1_2350(OMOBJ *obj);
OMOBJ *MgCameraMoveEntry(M569Camera *camera, M569Camera *dest, f32 time);
s32 fn_1_2668(OMOBJ *obj);
void fn_1_269C(OMOBJ *obj);
void fn_1_26D0(OMOBJ *obj);
void fn_1_2818(M569Camera *camera, u32 time, u32 amp);
f32 fn_1_28D4(s16 pad);
f32 fn_1_2A58(s16 pad);
void fn_1_2B68(OMOBJ *obj);
void fn_1_2C18(OMOBJ *obj);
OMOBJ *fn_1_2C50(void (**funcTbl)(OMOBJ *));
void MgFlowSet(OMOBJ *obj, s32 step);
void MgFlowNext(OMOBJ *obj);
s32 fn_1_2DF0(OMOBJ *obj);
s32 fn_1_2E0C(OMOBJ *obj, s32 step);
void fn_1_2E58(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record);
s32 fn_1_2E8C(OMOBJ *obj);
void fn_1_2EC8(OMOBJ *obj);
void fn_1_2F08(void);
void fn_1_2F0C(OMOBJ *obj);
void fn_1_2F84(OMOBJ *obj);
void fn_1_2FE8(OMOBJ *obj, s16 type, s16 sub);
void fn_1_30A4(OMOBJ *obj);
void fn_1_3158(OMOBJ *obj);
void fn_1_320C(OMOBJ *obj);
f32 fn_1_38BC(Vec *normal, Vec *origin, Vec *point);
void fn_1_3844(Vec *a, Vec *b, Vec *c, Vec *out);
s32 fn_1_3900(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out);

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

M569Camera lbl_1_data_6C = {
    1, 1, 0.0f, 0.0f, 0.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 100.0f, -800.0f },
    -10.0f, 0.0f, 0.0f, 900.0f,
};

HuVecF lbl_1_data_B4 = { 0.0f, 2500.0f, 100.0f };
HuVecF lbl_1_data_C0 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_CC = { 0.0f, 0.0f, 0.0f };

HuVecF lbl_1_data_D8[5] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -350.0f, 450.0f, -200.0f },
    { 350.0f, 450.0f, -200.0f },
    { 0.0f, 0.0f, 0.0f },
};

MGSEQ_PARAM lbl_1_data_114 = {
    0,
    0,
    fn_1_110,
    fn_1_820,
    NULL,
    fn_1_9C4,
    fn_1_DD0,
    fn_1_E20,
    fn_1_FA8,
    NULL,
    fn_1_1010,
};

char lbl_1_data_13C[] = "inf_light1";

OMOBJ *lbl_1_bss_0;
s32 lbl_1_bss_4;
s16 lbl_1_bss_8;
M569Kuribo *lbl_1_bss_C;
MGTIMER *lbl_1_bss_10;
s32 lbl_1_bss_14;
M569Light lbl_1_bss_18;
M569Camera lbl_1_bss_34;
s16 lbl_1_bss_7C[6];
M569Camera lbl_1_bss_88;
s16 lbl_1_bss_D0;
OMOBJMAN *lbl_1_bss_D4;
M569Team lbl_1_bss_D8[2];
OMOBJ **lbl_1_bss_F8;

const s32 lbl_1_rodata_8C[5] = { 0x7C0000, 0x7C0001, 0x7C0002, 0x7C0003, 0x7C0004 };

void ObjectSetup(void)
{
    lbl_1_bss_D4 = omInitObjMan(0xC8, 0x1000);
    lbl_1_bss_D0 = -1;
    omGameSysInit(lbl_1_bss_D4);
    MgSeqCreate(&lbl_1_data_114);
    MgSeqModeHookAdd(4, fn_1_94C);
}

void fn_1_110(s16 mode, s16 frameNo)
{
    f32 dz;
    f32 dy;
    f32 dx;
    f32 ang;
    s32 k;
    s32 j;
    s32 i;
    s16 lightId;
    f32 mtx[4][4];
    f32 zcol;
    f32 yv;
    f32 xv;
    f32 sq;

    for (k = 0; k < 5; k++) {
        lbl_1_bss_7C[k] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_8C[k], 0x10000000, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_7C[k], 0);
        Hu3DModelPosSetV(lbl_1_bss_7C[k], &lbl_1_data_D8[k]);
        Hu3DModelRotSet(lbl_1_bss_7C[k], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_7C[k], 0x40000001);
    }
    Hu3DCameraCreate(lbl_1_data_6C.no);
    Hu3DCameraViewportSet(lbl_1_data_6C.no, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DModelCameraInfoSet(lbl_1_bss_7C[0], lbl_1_data_6C.no);
    Hu3DCameraPerspectiveGet(lbl_1_data_6C.no, &lbl_1_data_6C.fov, &lbl_1_data_6C.near, &lbl_1_data_6C.far);
    lbl_1_bss_34 = lbl_1_data_6C;
    Hu3DCameraPosGet(lbl_1_bss_34.no, &lbl_1_bss_34.pos, &lbl_1_bss_34.up, &lbl_1_bss_34.target);
    dx = lbl_1_bss_34.pos.x - lbl_1_bss_34.target.x;
    dy = lbl_1_bss_34.pos.y - lbl_1_bss_34.target.y;
    dz = lbl_1_bss_34.pos.z - lbl_1_bss_34.target.z;
    sq = (dz * dz) + ((dx * dx) + (dy * dy));
    lbl_1_bss_34.dist = sqrtf(sq);
    ang = M569_RAD2DEG(atan2(dz, dx));
    lbl_1_bss_34.rotY = -(ang - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M569_DEG2RAD(-ang));
    mtx[2][0] = -sin(M569_DEG2RAD(-ang));
    mtx[0][2] = sin(M569_DEG2RAD(-ang));
    mtx[1][1] = mtx[3][3] = 1.0f;
    xv = (dz * mtx[2][0]) + ((dx * mtx[0][0]) + (dy * mtx[1][0]));
    yv = (dz * mtx[2][1]) + ((dx * mtx[0][1]) + (dy * mtx[1][1]));
    zcol = (dz * mtx[2][3]) + ((dx * mtx[0][3]) + (dy * mtx[1][3]));
    lbl_1_bss_34.rotX = -M569_RAD2DEG(atan2(yv, xv));
    lbl_1_bss_34.rotZ = 0.0f;
    fn_1_1288(&lbl_1_data_6C);
    Hu3DModelLightInfoSet(lbl_1_bss_7C[0], 1);
    lightId = Hu3DModelLightIdGet(lbl_1_bss_7C[0], lbl_1_data_13C);
    Hu3DGLightParamGet(lightId, &lbl_1_bss_18.pos, &lbl_1_bss_18.dir, &lbl_1_bss_18.color);
    Hu3DShadowCreate(lbl_1_data_6C.fov, lbl_1_data_6C.near, lbl_1_data_6C.far);
    Hu3DShadowTPLvlSet(0.35f);
    Hu3DShadowPosSet(&lbl_1_data_B4, &lbl_1_data_C0, &lbl_1_data_CC);
    Hu3DModelShadowMapSet(lbl_1_bss_7C[0]);
    fn_1_3A48();
    lbl_1_bss_C = fn_1_582C();
    fn_1_6DB4();
    fn_1_80AC();
    lbl_1_bss_14 = 0;
    lbl_1_bss_8 = -1;
    fn_1_9B2C();
    MgSeqModeNext();
}

void fn_1_820(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    if (frameNo == 0) {
        fn_1_74B0();
        lbl_1_bss_8 = HuAudJinglePlay(0x88);
    }
    switch (lbl_1_bss_14) {
        case 1:
            if (lbl_1_bss_0 == NULL) {
                lbl_1_bss_0 = MgCameraMoveEntry(&lbl_1_data_6C, &lbl_1_bss_34, 90.0f);
            }
            break;
        case 2:
            if (lbl_1_bss_0 != NULL) {
                obj = lbl_1_bss_0;
                omDelObjEx(lbl_1_bss_D4, obj);
                for (i = 0; i < 4; i++) {
                    fn_1_4EB4(i, 1);
                }
                lbl_1_bss_0 = NULL;
            }
            break;
    }
}

void fn_1_94C(s16 mode, s16 frameNo)
{
    fn_1_87D4();
    lbl_1_bss_10 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_10, 0x258, 0, 0);
    MgTimerModeOnSet(lbl_1_bss_10, 1);
    fn_1_80FC();
    lbl_1_bss_14 = 3;
}

void fn_1_9C4(s16 mode, s16 frameNo)
{
    s32 team;
    s32 i;
    s32 allDone;

    if (lbl_1_bss_14 >= 3 && lbl_1_bss_14 <= 6) {
        team = 0;
    } else {
        team = 1;
    }
    switch (lbl_1_bss_14) {
        case 3:
        case 8:
            if (fn_1_8544() != 0) {
                for (i = 0; i < 3; i++) {
                    if (lbl_1_bss_D8[team].player[i] != -1) {
                        fn_1_4EB4(lbl_1_bss_D8[team].player[i], 2);
                    }
                }
                lbl_1_bss_14++;
                return;
            }
            break;
        case 4:
        case 9:
            if (MgTimerDoneCheck(lbl_1_bss_10) != 0) {
                fn_1_8614();
                lbl_1_bss_14++;
                return;
            }
            if (fn_1_85C0() != 0) {
                if (lbl_1_bss_10->stopF == 0) {
                    lbl_1_bss_10->stopF = 1;
                    lbl_1_bss_10->mode = 1;
                }
                lbl_1_bss_14++;
                return;
            }
            break;
        case 5:
        case 10:
            lbl_1_bss_4++;
            if (lbl_1_bss_4 == 0x5A) {
                lbl_1_bss_D8[team].count = fn_1_86C4();
                fn_1_8A74(team, fn_1_86C4());
                return;
            }
            if (lbl_1_bss_4 > 0x5A && fn_1_8AAC(team) != 0) {
                fn_1_833C();
                lbl_1_bss_4 = 0;
                lbl_1_bss_14++;
                fn_1_54A8(team);
                if (lbl_1_bss_D8[team].count > 0) {
                    fn_1_6D9C(&lbl_1_bss_C->mode);
                    fn_1_74B0();
                    fn_1_735C();
                    return;
                }
            }
            break;
        case 6:
        case 11:
            lbl_1_bss_4++;
            if (lbl_1_bss_4 == 0x78) {
                lbl_1_bss_4 = 0;
                lbl_1_bss_14++;
                return;
            }
            break;
        case 7:
            if (lbl_1_bss_4++ == 0) {
                fn_1_4F14(lbl_1_bss_D8[0].player[0]);
                for (i = 0; i < 3; i++) {
                    fn_1_5138(lbl_1_bss_D8[1].player[i]);
                }
                return;
            }
            allDone = 1;
            for (i = 0; i < 4; i++) {
                if (fn_1_4EE4(i) != 0) {
                    allDone = 0;
                }
            }
            if (allDone != 0) {
                MgTimerParamSet(lbl_1_bss_10, 0x258, 0, 0);
                MgTimerModeOnSet(lbl_1_bss_10, 1);
                fn_1_80FC();
                lbl_1_bss_4 = 0;
                lbl_1_bss_14 = 8;
                return;
            }
            break;
        case 12:
            MgSeqModeNext();
            break;
    }
}

void fn_1_DD0(s16 mode, s16 frameNo)
{
    s32 i;

    if (frameNo == 0x1E) {
        for (i = 0; i < 4; i++) {
            fn_1_52F8(i);
        }
    }
}

void fn_1_E20(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    M569Player *player;

    if (frameNo == 0) {
        fn_1_8ADC();
    }
    if (frameNo == 0x46) {
        if (lbl_1_bss_D8[0].count != 0 || lbl_1_bss_D8[1].count != 0) {
            win = 0;
            HuAudJinglePlay(0x79);
        } else {
            win = 1;
            HuAudJinglePlay(0x7B);
        }
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_F8[i]->data;
            if (player->coin != 0) {
                fn_1_4B8C(lbl_1_bss_F8[i], 4);
            } else {
                if (win != 0) {
                    player->voice = 1;
                } else {
                    player->voice = 0;
                }
                fn_1_4B8C(lbl_1_bss_F8[i], 5);
            }
        }
    }
    if (frameNo >= 0x3C) {
        if (frameNo == 0x3C) {
            fn_1_74B0();
            fn_1_741C();
        }
        if (lbl_1_bss_D8[0].count != 0 || lbl_1_bss_D8[1].count != 0) {
            fn_1_6D9C(&lbl_1_bss_C->mode);
        }
    }
}

void fn_1_FA8(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_D8[0].count != 0 || lbl_1_bss_D8[1].count != 0) {
        fn_1_6D9C(&lbl_1_bss_C->mode);
    }
    if (frameNo == 0x28) {
        MgSeqModeNext();
    }
}

void fn_1_1010(s16 mode, s16 frameNo)
{
}

s16 fn_1_1014(HuVecF *pos)
{
    HuVecF scr;
    s16 pan;

    Hu3D3Dto2D(pos, (s16)lbl_1_bss_34.no, &scr);
    pan = 32.0f + (64.0f * (scr.x / 576.0f));
    return pan;
}

void fn_1_109C(HuVecF *pos, s16 seId)
{
    HuAudFXPlayPan(seId, fn_1_1014(pos));
}

void fn_1_1148(void)
{
    lbl_1_bss_D4 = omInitObjMan(200, 0x1000);
    lbl_1_bss_D0 = -1;
    omGameSysInit(lbl_1_bss_D4);
}

M569Camera *fn_1_119C(M569Camera *src)
{
    M569Camera *camera;

    camera = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M569Camera), 0x10000000);
    *camera = *src;
    Hu3DCameraCreate(src->no);
    Hu3DCameraViewportSet(src->no, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(src->no, src->fov, src->near, src->far, 1.2f);
    fn_1_1288(src);
    return camera;
}

void fn_1_1288(M569Camera *camera)
{
    if (camera->mode == 1) {
        fn_1_1888(camera);
    }
    Hu3DCameraPosSetV(camera->no, &camera->pos, &camera->up, &camera->target);
}

s16 fn_1_12D8(M569Light *light)
{
    s16 id;

    id = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightStaticSet(id, 1);
    Hu3DGLightInfinitytSet(id);
    return id;
}

void fn_1_1334(OMOBJ *obj)
{
    M569Camera *camera;

    camera = (M569Camera *)obj->work[0];
    if (HuPadBtn[0] & 0x800) {
        if (HuPadBtnDown[0] & 0x1000) {
            *camera = lbl_1_bss_88;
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
                fn_1_1F4C(camera);
                break;
            case 1:
                camera->rotX -= 0.1f * HuPadStkY[0];
                camera->rotY += 0.1f * HuPadStkX[0];
                camera->dist -= 0.1f * HuPadTrigL[0];
                camera->dist += 0.1f * HuPadTrigR[0];
                fn_1_1888(camera);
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

void fn_1_17AC(M569Camera *camera)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_D4, 0x4000, 0, 0, -1, fn_1_1334);
    obj->work[0] = (u32)camera;
    if (camera->mode == 0) {
        obj->work[1] = 0;
    } else {
        obj->work[1] = 1;
    }
    lbl_1_bss_88 = *camera;
}

void fn_1_1858(M569Camera *camera)
{
    lbl_1_bss_88 = *camera;
}

void fn_1_1888(M569Camera *camera)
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
    camera->pos.x = camera->target.x + (camera->dist * (sin(M569_DEG2RAD(rotY)) * cos(M569_DEG2RAD(rotX))));
    camera->pos.y = camera->target.y + (camera->dist * -sin(M569_DEG2RAD(rotX)));
    camera->pos.z = camera->target.z + (camera->dist * (cos(M569_DEG2RAD(rotY)) * cos(M569_DEG2RAD(rotX))));
    PSVECSubtract(&camera->pos, &camera->target, &axis);
    PSVECNormalize(&axis, &axis);
    f28 = sin(M569_DEG2RAD(rotY)) * sin(M569_DEG2RAD(rotX));
    f27 = cos(M569_DEG2RAD(rotX));
    f26 = cos(M569_DEG2RAD(rotY)) * sin(M569_DEG2RAD(rotX));
    camera->up.x = (f28 * ((axis.x * axis.x) + ((1.0f - (axis.x * axis.x)) * cos(M569_DEG2RAD(rotZ)))))
        + (f27 * (((axis.x * axis.y) * (1.0 - cos(M569_DEG2RAD(rotZ)))) - (axis.z * sin(M569_DEG2RAD(rotZ)))))
        + (f26 * (((axis.x * axis.z) * (1.0 - cos(M569_DEG2RAD(rotZ)))) + (axis.y * sin(M569_DEG2RAD(rotZ)))));
    camera->up.y = (f27 * ((axis.y * axis.y) + ((1.0f - (axis.y * axis.y)) * cos(M569_DEG2RAD(rotZ)))))
        + (f28 * (((axis.x * axis.y) * (1.0 - cos(M569_DEG2RAD(rotZ)))) + (axis.z * sin(M569_DEG2RAD(rotZ)))))
        + (f26 * (((axis.y * axis.z) * (1.0 - cos(M569_DEG2RAD(rotZ)))) - (axis.x * sin(M569_DEG2RAD(rotZ)))));
    camera->up.z = (f26 * ((axis.z * axis.z) + ((1.0f - (axis.z * axis.z)) * cos(M569_DEG2RAD(rotZ)))))
        + ((f28 * (((axis.x * axis.z) * (1.0 - cos(M569_DEG2RAD(rotZ)))) - (axis.y * sin(M569_DEG2RAD(rotZ)))))
           + (f27 * (((axis.y * axis.z) * (1.0 - cos(M569_DEG2RAD(rotZ)))) + (axis.x * sin(M569_DEG2RAD(rotZ))))));
    PSVECNormalize(&camera->up, &camera->up);
}

void fn_1_1F4C(M569Camera *camera)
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
    ang = M569_RAD2DEG(atan2(dz, dx));
    camera->rotY = -(ang - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M569_DEG2RAD(-ang));
    mtx[2][0] = -sin(M569_DEG2RAD(-ang));
    mtx[0][2] = sin(M569_DEG2RAD(-ang));
    mtx[1][1] = mtx[3][3] = 1.0f;
    xv = (dz * mtx[2][0]) + ((dx * mtx[0][0]) + (dy * mtx[1][0]));
    yv = (dz * mtx[2][1]) + ((dx * mtx[0][1]) + (dy * mtx[1][1]));
    zcol = (dz * mtx[2][3]) + ((dx * mtx[0][3]) + (dy * mtx[1][3]));
    camera->rotX = -M569_RAD2DEG(atan2(yv, xv));
    camera->rotZ = 0.0f;
}

OMOBJ *MgCameraMoveEntry(M569Camera *camera, M569Camera *dest, f32 time);

void fn_1_2350(OMOBJ *obj)
{
    M569CamMove *move;
    M569Camera *camera;
    M569Camera *start;
    M569Camera *end;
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
        fn_1_1288(camera);
    }
}

OMOBJ *MgCameraMoveEntry(M569Camera *camera, M569Camera *dest, f32 time)
{
    OMOBJ *obj;
    M569CamMove *move;

    if (camera->no != dest->no) {
        OSReport(lbl_1_data_0);
        return;
    }
    obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 0, 0, -1, fn_1_2350);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M569CamMove), 0x10000000);
    move = obj->data;
    move->maxTime = time;
    move->time = 0.0f;
    move->camera = camera;
    move->start = *camera;
    move->end = *dest;
    move->flag = 3;
    if (camera->mode == 1) {
        fn_1_1888(&move->start);
        fn_1_1888(&move->end);
    }
    return obj;
}

s32 fn_1_2668(OMOBJ *obj)
{
    M569CamMove *move = obj->data;

    if (move->flag & 2) {
        return 1;
    }
    return 0;
}

void fn_1_269C(OMOBJ *obj)
{
    omDelObjEx(lbl_1_bss_D4, obj);
}

void fn_1_26D0(OMOBJ *obj)
{
    M569Camera *camera;
    s32 amp;

    camera = obj->data;
    amp = obj->work[1];
    if (obj->work[0] == 0) {
        fn_1_1288((M569Camera *)obj->work[2]);
        omDelObjEx(lbl_1_bss_D4, obj);
        return;
    }
    camera->target.x = (((M569Camera *)obj->work[2])->target.x + (s32)frandmod(amp * 2)) - amp;
    camera->target.y = (((M569Camera *)obj->work[2])->target.y + (s32)frandmod(amp * 2)) - amp;
    fn_1_1288(camera);
    obj->work[0]--;
}

void fn_1_2818(M569Camera *camera, u32 time, u32 amp)
{
    OMOBJ *obj;
    M569Camera *dst;

    obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 0, 0, -1, fn_1_26D0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M569Camera), 0x10000000);
    dst = obj->data;
    obj->work[0] = time;
    obj->work[1] = amp;
    *dst = *camera;
    obj->work[2] = (u32)camera;
}

f32 fn_1_28D4(s16 pad)
{
    f32 sq;

    sq = (HuPadStkX[pad] * HuPadStkX[pad]) + (HuPadStkY[pad] * HuPadStkY[pad]);
    return sqrtf(sq);
}

f32 fn_1_2A58(s16 pad)
{
    f32 ang;

    ang = M569_RAD2DEG(atan2((f32)HuPadStkY[pad], (f32)HuPadStkX[pad])) - 90.0;
    if (ang < 0.0f) {
        ang += 360.0f;
    }
    return ang;
}

void fn_1_2C18(OMOBJ *obj);

void fn_1_2B68(OMOBJ *obj)
{
    M569Flow *flow;

    flow = obj->data;
    if (omSysExitReq != 0) {
        if (lbl_1_bss_D0 != -1) {
            HuAudFadeOut(1000);
            lbl_1_bss_D0 = -1;
        }
        obj->objFunc = fn_1_2C18;
        WipeCreate(2, 6, 60);
        return;
    }
    flow->funcTbl[flow->step](obj);
}

void fn_1_2C18(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

OMOBJ *fn_1_2C50(void (**funcTbl)(OMOBJ *))
{
    OMOBJ *obj;
    M569Flow *flow;
    s32 i;
    s32 count;

    for (count = 0; funcTbl[count] != NULL; count++) { }
    obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 0, 0, -1, fn_1_2B68);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M569Flow), 0x10000000);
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
    M569Flow *flow;

    flow = obj->data;
    if (step >= flow->stepMax) {
        OSReport(lbl_1_data_2D);
        return;
    }
    flow->step = step;
}

void MgFlowNext(OMOBJ *obj)
{
    M569Flow *flow;

    flow = obj->data;
    if (flow->step == flow->stepMax - 1) {
        OSReport(lbl_1_data_4C);
        return;
    }
    flow->step++;
}

s32 fn_1_2DF0(OMOBJ *obj)
{
    M569Flow *flow;

    flow = obj->data;
    return flow->step;
}

s32 fn_1_2E0C(OMOBJ *obj, s32 step)
{
    M569Flow *flow;

    flow = obj->data;
    if (step == fn_1_2DF0(obj)) {
        return 1;
    }
    return 0;
}

void fn_1_2E58(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record)
{
    M569Flow *flow;

    flow = obj->data;
    flow->timerType = type;
    flow->timerMax = max * 60;
    flow->timerEnd = end * 60;
    flow->timerRecord = record * 60;
}

s32 fn_1_2E8C(OMOBJ *obj)
{
    M569Flow *flow;

    flow = obj->data;
    return MgTimerDoneCheck(flow->timer);
}

void fn_1_2EC8(OMOBJ *obj)
{
    M569Flow *flow;

    flow = obj->data;
    if (flow->timer->stopF == 0) {
        flow->timer->stopF = 1;
        flow->timer->mode = 1;
    }
}

void fn_1_2F08(void)
{
}

void fn_1_2F0C(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        MgFlowNext(obj);
    }
}

void fn_1_2F84(OMOBJ *obj)
{
    if (lbl_1_bss_D0 != -1) {
        HuAudFadeOut(1000);
        lbl_1_bss_D0 = -1;
    }
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_2FE8(OMOBJ *obj, s16 type, s16 sub)
{
    M569Flow *flow;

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

void fn_1_30A4(OMOBJ *obj)
{
    fn_1_2FE8(obj, 2, 0);
}

void fn_1_3158(OMOBJ *obj)
{
    fn_1_2FE8(obj, 2, 1);
}

void fn_1_320C(OMOBJ *obj)
{
    M569Flow *flow;

    flow = obj->data;
    flow->timer = MgTimerCreate(flow->timerType);
    MgTimerParamSet(flow->timer, flow->timerMax, flow->timerEnd, flow->timerRecord);
    MgTimerModeOnSet(flow->timer, 1);
    MgFlowNext(obj);
}

void fn_1_32AC(M569Player *player, s16 no)
{
    player->no = no;
    player->charNo = GwPlayerConf[no].charNo;
    player->padNo = GwPlayerConf[no].padNo;
    player->team = GwPlayerConf[no].grp;
    player->isCom = GwPlayerConf[no].type;
    player->dif = GwPlayerConf[no].dif;
    player->state = 0;
    player->pos.x = player->pos.y = player->pos.z = 0.0f;
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
}

s32 fn_1_3378(Vec *pos, Vec *target, Vec *rot, f32 speed)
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
    rot->y = M569_RAD2DEG(atan2(dir.x, dir.z));
    return 0;
}

f32 fn_1_349C(f32 from, f32 to, f32 step)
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

s32 fn_1_360C(Vec *a, Vec *b, Vec *c, f32 radius)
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
                ang = M569_RAD2DEG(atan2(diff.z, diff.x));
                ang += 30.0f;
                delta.x = mag * sin(M569_DEG2RAD(ang));
                delta.z = mag * cos(M569_DEG2RAD(ang));
                PSVECAdd(a, &delta, b);
                continue;
            }
            return 1;
        }
        return 0;
    }
}

void fn_1_3844(Vec *a, Vec *b, Vec *c, Vec *out)
{
    Vec v1;
    Vec v2;

    PSVECSubtract(c, b, &v1);
    PSVECSubtract(b, a, &v2);
    PSVECCrossProduct(&v1, &v2, out);
    PSVECNormalize(out, out);
}

f32 fn_1_38BC(Vec *normal, Vec *origin, Vec *point)
{
    Vec diff;

    PSVECSubtract(point, origin, &diff);
    return PSVECDotProduct(normal, &diff);
}

s32 fn_1_3900(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out)
{
    Vec dir;
    f32 d1;
    f32 d2;

    PSVECSubtract(b, a, &dir);
    d1 = fn_1_38BC(normal, origin, a);
    d2 = fn_1_38BC(normal, b, a);
    if (d2 == 0.0f) {
        return 0;
    }
    PSVECScale(&dir, &dir, d1 / d2);
    PSVECAdd(a, &dir, out);
    return 1;
}


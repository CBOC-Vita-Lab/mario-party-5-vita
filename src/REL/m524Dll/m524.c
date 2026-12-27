#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/mg/timer.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Camera (size 0x48)
typedef struct M524Camera_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 mode; // 1 = angle/distance mode
    /* 0x08 */ f32 fov;
    /* 0x0C */ f32 near;
    /* 0x10 */ f32 far;
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec up;
    /* 0x2C */ Vec target;
    /* 0x38 */ f32 rotX;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 rotZ;
    /* 0x44 */ f32 dist;
} M524Camera;

// Camera move work (size 0xA0)
typedef struct M524CamMove_s {
    /* 0x00 */ M524Camera *camera;
    /* 0x04 */ M524Camera start;
    /* 0x4C */ M524Camera end;
    /* 0x94 */ f32 maxTime;
    /* 0x98 */ f32 time;
    /* 0x9C */ s32 flag;
} M524CamMove;

// Flow work (size 0x68)
typedef struct M524Flow_s {
    /* 0x00 */ s32 step;
    /* 0x04 */ void (**funcTbl)(OMOBJ *);
    /* 0x08 */ s32 stepMax;
    /* 0x0C */ s16 mesId;
    /* 0x10 */ MGTIMER *timer;
    /* 0x14 */ s32 timerType;
    /* 0x18 */ s32 timerMax;
    /* 0x1C */ s32 timerEnd;
    /* 0x20 */ s32 timerRecord;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 work[16];
} M524Flow;

// Player work (size 0x68)
typedef struct M524Player_s {
    /* 0x00 */ s16 no;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 grp;
    /* 0x08 */ s16 dif;
    /* 0x0C */ s32 type;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ s32 state;
    /* 0x2C */ f32 targetAngle;
    /* 0x30 */ f32 angle;
    /* 0x34 */ s32 dir;
    /* 0x38 */ f32 motTime;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ Vec itemPos;
    /* 0x4C */ Vec itemVel;
    /* 0x58 */ u16 timer;
    /* 0x5A */ s16 parManId;
    /* 0x5C */ s32 coinNum;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
} M524Player;

// Coin work (size 0x1C)
typedef struct M524Coin_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 velY;
    /* 0x18 */ f32 unk18;
} M524Coin;

typedef struct M524Light_s {
    Vec pos;
    Vec dir;
    GXColor color;
} M524Light;

void ObjectSetup(void);
void fn_1_438(void);
void fn_1_478(void);
void fn_1_6D8(void);
void fn_1_848(OMOBJ *obj);
void fn_1_AD0(OMOBJ *obj);
void fn_1_C24(OMOBJ *obj);
void fn_1_D08(OMOBJ *obj);
void fn_1_E2C(OMOBJ *obj);
void fn_1_F84(OMOBJ *obj);
void fn_1_11D4(OMOBJ *obj);
void fn_1_161C(OMOBJ *obj);
void fn_1_1CBC(OMOBJ *obj);
void fn_1_1DF8(OMOBJ *obj);
void fn_1_1FB8(OMOBJ *obj);
void fn_1_20A0(OMOBJ *obj);
void fn_1_21BC(OMOBJ *obj);
void fn_1_23C8(OMOBJ *obj, Vec *pos, s32 num);
void fn_1_2630(OMOBJ *obj);
void fn_1_2760(OMOBJ *obj);
void fn_1_27D8(OMOBJ *obj);
void fn_1_28C8(OMOBJ *obj, Vec *pos);
void fn_1_29F4(OMOBJ *obj);
void fn_1_2D30(OMOBJ *obj);
void fn_1_2DB4(OMOBJ *obj);
void fn_1_2EEC(OMOBJ *obj);
void fn_1_2FB0(OMOBJ *obj);
void fn_1_30BC(OMOBJ *obj);
void fn_1_31EC(OMOBJ *obj);
void fn_1_32F0(OMOBJ *obj);
void fn_1_33B4(OMOBJ *obj);


void fn_1_3694(M524Camera *camera);
void fn_1_3DD0(M524Camera *camera);
void fn_1_4494(M524Camera *camera);
void fn_1_3740(OMOBJ *obj);
void fn_1_4898(OMOBJ *obj);
void fn_1_4C18(OMOBJ *obj);
void fn_1_50B0(OMOBJ *obj);
void fn_1_5160(OMOBJ *obj);
void fn_1_5454(OMOBJ *obj);
void fn_1_54CC(OMOBJ *obj);
void fn_1_55EC(OMOBJ *obj);
void fn_1_56A0(OMOBJ *obj);
void fn_1_5754(OMOBJ *obj);

void fn_1_3554(void);
M524Camera *fn_1_35A8(M524Camera *src);
void fn_1_3694(M524Camera *camera);
s16 fn_1_36E4(M524Light *light);
OMOBJ *fn_1_5198(void (**funcTbl)(OMOBJ *));
void fn_1_3740(OMOBJ *obj);
void fn_1_3CF4(M524Camera *camera);
void fn_1_3DA0(M524Camera *camera);
void fn_1_3DD0(M524Camera *camera);
void fn_1_4494(M524Camera *camera);
void fn_1_4898(OMOBJ *obj);
OMOBJ *MgCameraMoveEntry(M524Camera *camera, M524Camera *dest, f32 time);
s32 fn_1_4BB0(OMOBJ *obj);
void fn_1_4BE4(OMOBJ *obj);
void fn_1_4C18(OMOBJ *obj);
void fn_1_4D60(M524Camera *camera, u32 time, u32 amp);
f32 fn_1_4E1C(s16 pad);
f32 fn_1_4FA0(s16 pad);
void fn_1_50B0(OMOBJ *obj);
void fn_1_5160(OMOBJ *obj);
void MgFlowSet(OMOBJ *obj, s32 step);
void MgFlowNext(OMOBJ *obj);
s32 fn_1_5338(OMOBJ *obj);
s32 fn_1_5354(OMOBJ *obj, s32 step);
void fn_1_53A0(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record);
s32 fn_1_53D4(OMOBJ *obj);
void fn_1_5410(OMOBJ *obj);
void fn_1_5450(void);
void fn_1_5454(OMOBJ *obj);
void fn_1_54CC(OMOBJ *obj);
void fn_1_5530(OMOBJ *obj, s16 type, s16 sub);
void fn_1_55EC(OMOBJ *obj);
void fn_1_56A0(OMOBJ *obj);
void fn_1_5754(OMOBJ *obj);
void fn_1_57F4(M524Player *player, s16 no);
s32 fn_1_58C0(Vec *pos, Vec *target, Vec *rot, f32 speed);
f32 fn_1_59E4(f32 from, f32 to, f32 step);
s32 fn_1_5B54(Vec *a, Vec *b, Vec *c, f32 radius);
void fn_1_5D8C(Vec *a, Vec *b, Vec *c, Vec *out);
f32 fn_1_5E04(Vec *normal, Vec *origin, Vec *point);
s32 fn_1_5E48(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out);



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

char lbl_1_data_0[] = "pos : x=%.2f y=%.2f z=%.2f";
char lbl_1_data_1B[] = "int : x=%.2f y=%.2f z=%.2f";
char lbl_1_data_36[] = "up  : x=%.2f y=%.2f z=%.2f";
char lbl_1_data_51[] = "ang : x=%f y=%f";
char lbl_1_data_61[] = "dis : %.2f";
char lbl_1_data_6C[] = "mod : pos";
char lbl_1_data_76[] = "mod : ang";
char lbl_1_data_80[] = "MgCameraMoveEntry : Camera Number Different\n";
char lbl_1_data_AD[] = "MgFlowSet : Value is Max Over\n";
char lbl_1_data_CC[] = "MgFlowNext : Value is Max Over\n";

M524Light lbl_1_data_EC = {
    { -800.0f, 1500.0f, 800.0f },
    { 800.0f, -1500.0f, -800.0f },
    { 0xFF, 0xFF, 0xFF, 0xFF },
};

M524Camera lbl_1_data_108 = {
    1, 1, 20.0f, 20.0f, 7000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.98f, -0.17f }, // 19 Dec data sweep: up/target/rotX were shifted by one word
    { 0.0f, 150.0f, 0.0f },
    -10.0f, 0.0f, 0.0f, 2250.0f,
};

M524Camera lbl_1_data_150 = {
    1, 1, 20.0f, 20.0f, 7000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 300.0f, 0.0f },
    -0.3f, 0.0f, 0.0f, 2650.0f,
};

M524Camera lbl_1_data_198 = {
    1, 0, 20.0f, 20.0f, 7000.0f,
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 500.0f, 0.0f },
    -10.0f, 0.0f, 0.0f, 5000.0f,
};

Vec lbl_1_data_1E0 = { 0.0f, 0.0f, 300.0f };

void (*lbl_1_data_1EC[11])(OMOBJ *) = {
    fn_1_5454,
    fn_1_2FB0,
    fn_1_55EC,
    fn_1_5754,
    fn_1_30BC,
    fn_1_31EC,
    fn_1_32F0,
    fn_1_56A0,
    fn_1_33B4,
    fn_1_54CC,
    NULL,
};

f32 lbl_1_data_218[4] = { -300.0f, -100.0f, 100.0f, 300.0f };
s16 lbl_1_data_228[4] = { 0x28, 0x38, 0x48, 0x58 };
s16 lbl_1_data_230[4] = { 0x754, 0x755, 0x756, 0x757 };
s16 lbl_1_data_238[4] = { 0x758, 0x759, 0x75A, 0x75B };
s16 lbl_1_data_240[4] = { 0x75C, 0x75D, 0x75E, 0x75F };
s16 lbl_1_data_248[4] = { 0x760, 0x761, 0x762, 0x763 };
s16 lbl_1_data_250[4] = { 0x764, 0x765, 0x766, 0x767 };

HU3DPARMANPARAM lbl_1_data_258 = {
    0x32,
    0,
    20.0f,
    100.0f,
    0.0f,
    { 0.0f, 0.0f, 0.0f },
    1.0f,
    0.0f,
    400.0f,
    0.97f,
    1,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0xFF, 0xFF, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

unsigned int lbl_1_data_2A8[10] = {
    0x8C0000,
    0x8C0001,
    0x8C000D,
    0x8C000E,
    0x8C0038,
    0x870049,
    0x8C001B,
    0x8C0039,
    0x8C0006,
    0,
};

OMOBJMAN *lbl_1_bss_80;
s16 lbl_1_bss_7C;
M524Camera lbl_1_bss_34;
s32 lbl_1_bss_30;
s16 lbl_1_bss_24[6];
OMOBJ *lbl_1_bss_20;
OMOBJ **lbl_1_bss_1C;
M524Camera *lbl_1_bss_18;
s16 lbl_1_bss_10[4];
s16 lbl_1_bss_E;
s16 lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

#define M524_DEG2RAD(x) ((3.141592653589793 * (x)) / 180.0)
#define M524_RAD2DEG(x) (180.0 * ((x) / 3.141592653589793))

void fn_1_3554(void)
{
    lbl_1_bss_80 = omInitObjMan(200, 0x1000);
    lbl_1_bss_7C = -1;
    omGameSysInit(lbl_1_bss_80);
}

M524Camera *fn_1_35A8(M524Camera *src)
{
    M524Camera *camera;

    camera = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524Camera), 0x10000000);
    *camera = *src;
    Hu3DCameraCreate(src->no);
    Hu3DCameraViewportSet(src->no, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(src->no, src->fov, src->near, src->far, 1.2f);
    fn_1_3694(src);
    return camera;
}

void fn_1_3694(M524Camera *camera)
{
    if (camera->mode == 1) {
        fn_1_3DD0(camera);
    }
    Hu3DCameraPosSetV(camera->no, &camera->pos, &camera->up, &camera->target);
}

s16 fn_1_36E4(M524Light *light)
{
    s16 id;

    id = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightStaticSet(id, 1);
    Hu3DGLightInfinitytSet(id);
    return id;
}

void fn_1_3740(OMOBJ *obj)
{
    M524Camera *camera;

    camera = (M524Camera *)obj->work[0];
    if (HuPadBtn[0] & 0x800) {
        print8(0x10, 0x30, 1.5f, lbl_1_data_0, camera->pos.x, camera->pos.y, camera->pos.z);
        print8(0x10, 0x40, 1.5f, lbl_1_data_1B, camera->target.x, camera->target.y, camera->target.z);
        print8(0x10, 0x50, 1.5f, lbl_1_data_36, camera->up.x, camera->up.y, camera->up.z);
        print8(0x10, 0x60, 1.5f, lbl_1_data_51, camera->rotX, camera->rotY);
        print8(0x10, 0x70, 1.5f, lbl_1_data_61, camera->dist);
        if (obj->work[1] == 0) {
            print8(0x10, 0x80, 1.5f, lbl_1_data_6C);
        } else {
            print8(0x10, 0x80, 1.5f, lbl_1_data_76);
        }
        if (HuPadBtnDown[0] & 0x1000) {
            *camera = lbl_1_bss_34;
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
                fn_1_4494(camera);
                break;
            case 1:
                camera->rotX -= 0.1f * HuPadStkY[0];
                camera->rotY += 0.1f * HuPadStkX[0];
                camera->dist -= 0.1f * HuPadTrigL[0];
                camera->dist += 0.1f * HuPadTrigR[0];
                fn_1_3DD0(camera);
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

void fn_1_3CF4(M524Camera *camera)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_80, 0x4000, 0, 0, -1, fn_1_3740);
    obj->work[0] = (u32)camera;
    if (camera->mode == 0) {
        obj->work[1] = 0;
    } else {
        obj->work[1] = 1;
    }
    lbl_1_bss_34 = *camera;
}

void fn_1_3DA0(M524Camera *camera)
{
    lbl_1_bss_34 = *camera;
}

void fn_1_3DD0(M524Camera *camera)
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
    camera->pos.x = camera->target.x + (camera->dist * (sin(M524_DEG2RAD(rotY)) * cos(M524_DEG2RAD(rotX))));
    camera->pos.y = camera->target.y + (camera->dist * -sin(M524_DEG2RAD(rotX)));
    camera->pos.z = camera->target.z + (camera->dist * (cos(M524_DEG2RAD(rotY)) * cos(M524_DEG2RAD(rotX))));
    PSVECSubtract(&camera->pos, &camera->target, &axis);
    PSVECNormalize(&axis, &axis);
    f28 = sin(M524_DEG2RAD(rotY)) * sin(M524_DEG2RAD(rotX));
    f27 = cos(M524_DEG2RAD(rotX));
    f26 = cos(M524_DEG2RAD(rotY)) * sin(M524_DEG2RAD(rotX));
    camera->up.x = (f28 * ((axis.x * axis.x) + ((1.0f - (axis.x * axis.x)) * cos(M524_DEG2RAD(rotZ)))))
        + (f27 * (((axis.x * axis.y) * (1.0 - cos(M524_DEG2RAD(rotZ)))) - (axis.z * sin(M524_DEG2RAD(rotZ)))))
        + (f26 * (((axis.x * axis.z) * (1.0 - cos(M524_DEG2RAD(rotZ)))) + (axis.y * sin(M524_DEG2RAD(rotZ)))));
    camera->up.y = (f27 * ((axis.y * axis.y) + ((1.0f - (axis.y * axis.y)) * cos(M524_DEG2RAD(rotZ)))))
        + (f28 * (((axis.x * axis.y) * (1.0 - cos(M524_DEG2RAD(rotZ)))) + (axis.z * sin(M524_DEG2RAD(rotZ)))))
        + (f26 * (((axis.y * axis.z) * (1.0 - cos(M524_DEG2RAD(rotZ)))) - (axis.x * sin(M524_DEG2RAD(rotZ)))));
    camera->up.z = (f26 * ((axis.z * axis.z) + ((1.0f - (axis.z * axis.z)) * cos(M524_DEG2RAD(rotZ)))))
        + ((f28 * (((axis.x * axis.z) * (1.0 - cos(M524_DEG2RAD(rotZ)))) - (axis.y * sin(M524_DEG2RAD(rotZ)))))
           + (f27 * (((axis.y * axis.z) * (1.0 - cos(M524_DEG2RAD(rotZ)))) + (axis.x * sin(M524_DEG2RAD(rotZ))))));
    PSVECNormalize(&camera->up, &camera->up);
}

void fn_1_4494(M524Camera *camera)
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
    ang = M524_RAD2DEG(atan2(dz, dx));
    camera->rotY = -(ang - 90.0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = 0.0f;
        }
    }
    mtx[0][0] = mtx[2][2] = cos(M524_DEG2RAD(-ang));
    mtx[2][0] = -sin(M524_DEG2RAD(-ang));
    mtx[0][2] = sin(M524_DEG2RAD(-ang));
    mtx[1][1] = mtx[3][3] = 1.0f;
    xv = (dz * mtx[2][0]) + ((dx * mtx[0][0]) + (dy * mtx[1][0]));
    yv = (dz * mtx[2][1]) + ((dx * mtx[0][1]) + (dy * mtx[1][1]));
    zcol = (dz * mtx[2][3]) + ((dx * mtx[0][3]) + (dy * mtx[1][3]));
    camera->rotX = -M524_RAD2DEG(atan2(yv, xv));
    camera->rotZ = 0.0f;
}

OMOBJ *MgCameraMoveEntry(M524Camera *camera, M524Camera *dest, f32 time);

void fn_1_4898(OMOBJ *obj)
{
    M524CamMove *move;
    M524Camera *camera;
    M524Camera *start;
    M524Camera *end;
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
        fn_1_3694(camera);
    }
}

OMOBJ *MgCameraMoveEntry(M524Camera *camera, M524Camera *dest, f32 time)
{
    OMOBJ *obj;
    M524CamMove *move;

    if (camera->no != dest->no) {
        OSReport(lbl_1_data_80);
        return;
    }
    obj = omAddObjEx(lbl_1_bss_80, 0x2000, 0, 0, -1, fn_1_4898);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524CamMove), 0x10000000);
    move = obj->data;
    move->maxTime = time;
    move->time = 0.0f;
    move->camera = camera;
    move->start = *camera;
    move->end = *dest;
    move->flag = 3;
    if (camera->mode == 1) {
        fn_1_3DD0(&move->start);
        fn_1_3DD0(&move->end);
    }
    return obj;
}

s32 fn_1_4BB0(OMOBJ *obj)
{
    M524CamMove *move = obj->data;

    if (move->flag & 2) {
        return 1;
    }
    return 0;
}

void fn_1_4BE4(OMOBJ *obj)
{
    omDelObjEx(lbl_1_bss_80, obj);
}

void fn_1_4C18(OMOBJ *obj)
{
    M524Camera *camera;
    s32 amp;

    camera = obj->data;
    amp = obj->work[1];
    if (obj->work[0] == 0) {
        fn_1_3694((M524Camera *)obj->work[2]);
        omDelObjEx(lbl_1_bss_80, obj);
        return;
    }
    camera->target.x = (((M524Camera *)obj->work[2])->target.x + (s32)frandmod(amp * 2)) - amp;
    camera->target.y = (((M524Camera *)obj->work[2])->target.y + (s32)frandmod(amp * 2)) - amp;
    fn_1_3694(camera);
    obj->work[0]--;
}

void fn_1_4D60(M524Camera *camera, u32 time, u32 amp)
{
    OMOBJ *obj;
    M524Camera *dst;

    obj = omAddObjEx(lbl_1_bss_80, 0x2000, 0, 0, -1, fn_1_4C18);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524Camera), 0x10000000);
    dst = obj->data;
    obj->work[0] = time;
    obj->work[1] = amp;
    *dst = *camera;
    obj->work[2] = (u32)camera;
}

f32 fn_1_4E1C(s16 pad)
{
    f32 sq;

    sq = (HuPadStkX[pad] * HuPadStkX[pad]) + (HuPadStkY[pad] * HuPadStkY[pad]);
    return sqrtf(sq);
}

f32 fn_1_4FA0(s16 pad)
{
    f32 ang;

    ang = M524_RAD2DEG(atan2((f32)HuPadStkY[pad], (f32)HuPadStkX[pad])) - 90.0;
    if (ang < 0.0f) {
        ang += 360.0f;
    }
    return ang;
}

void fn_1_5160(OMOBJ *obj);

void fn_1_50B0(OMOBJ *obj)
{
    M524Flow *flow;

    flow = obj->data;
    if (omSysExitReq != 0) {
        if (lbl_1_bss_7C != -1) {
            HuAudFadeOut(1000);
            lbl_1_bss_7C = -1;
        }
        obj->objFunc = fn_1_5160;
        WipeCreate(2, 6, 60);
        return;
    }
    flow->funcTbl[flow->step](obj);
}

void fn_1_5160(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

OMOBJ *fn_1_5198(void (**funcTbl)(OMOBJ *))
{
    OMOBJ *obj;
    M524Flow *flow;
    s32 i;
    s32 count;

    for (count = 0; funcTbl[count] != NULL; count++) { }
    obj = omAddObjEx(lbl_1_bss_80, 0x2000, 0, 0, -1, fn_1_50B0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524Flow), 0x10000000);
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
    M524Flow *flow;

    flow = obj->data;
    if (step >= flow->stepMax) {
        OSReport(lbl_1_data_AD);
        return;
    }
    flow->step = step;
}

void MgFlowNext(OMOBJ *obj)
{
    M524Flow *flow;

    flow = obj->data;
    if (flow->step == flow->stepMax - 1) {
        OSReport(lbl_1_data_CC);
        return;
    }
    flow->step++;
}

s32 fn_1_5338(OMOBJ *obj)
{
    M524Flow *flow;

    flow = obj->data;
    return flow->step;
}

s32 fn_1_5354(OMOBJ *obj, s32 step)
{
    M524Flow *flow;

    flow = obj->data;
    if (step == fn_1_5338(obj)) {
        return 1;
    }
    return 0;
}

void fn_1_53A0(OMOBJ *obj, s32 type, s32 max, s32 end, s32 record)
{
    M524Flow *flow;

    flow = obj->data;
    flow->timerType = type;
    flow->timerMax = max * 60;
    flow->timerEnd = end * 60;
    flow->timerRecord = record * 60;
}

s32 fn_1_53D4(OMOBJ *obj)
{
    M524Flow *flow;

    flow = obj->data;
    return MgTimerDoneCheck(flow->timer);
}

void fn_1_5410(OMOBJ *obj)
{
    M524Flow *flow;

    flow = obj->data;
    if (flow->timer->stopF == 0) {
        flow->timer->stopF = 1;
        flow->timer->mode = 1;
    }
}

void fn_1_5450(void)
{
}

void fn_1_5454(OMOBJ *obj)
{
    if (WipeCheckEnd() == 0) {
        MgFlowNext(obj);
    }
}

void fn_1_54CC(OMOBJ *obj)
{
    if (lbl_1_bss_7C != -1) {
        HuAudFadeOut(1000);
        lbl_1_bss_7C = -1;
    }
    if (WipeCheckEnd() == 0) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_5530(OMOBJ *obj, s16 type, s16 sub)
{
    M524Flow *flow;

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

void fn_1_55EC(OMOBJ *obj)
{
    fn_1_5530(obj, 2, 0);
}

void fn_1_56A0(OMOBJ *obj)
{
    fn_1_5530(obj, 2, 1);
}

void fn_1_5754(OMOBJ *obj)
{
    M524Flow *flow;

    flow = obj->data;
    flow->timer = MgTimerCreate(flow->timerType);
    MgTimerParamSet(flow->timer, flow->timerMax, flow->timerEnd, flow->timerRecord);
    MgTimerModeOnSet(flow->timer, 1);
    MgFlowNext(obj);
}

void fn_1_57F4(M524Player *player, s16 no)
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

s32 fn_1_58C0(Vec *pos, Vec *target, Vec *rot, f32 speed)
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
    rot->y = M524_RAD2DEG(atan2(dir.x, dir.z));
    return 0;
}

f32 fn_1_59E4(f32 from, f32 to, f32 step)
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

s32 fn_1_5B54(Vec *a, Vec *b, Vec *c, f32 radius)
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
                ang = M524_RAD2DEG(atan2(diff.z, diff.x));
                ang += 30.0f;
                delta.x = mag * sin(M524_DEG2RAD(ang));
                delta.z = mag * cos(M524_DEG2RAD(ang));
                PSVECAdd(a, &delta, b);
                continue;
            }
            return 1;
        }
        return 0;
    }
}

void fn_1_5D8C(Vec *a, Vec *b, Vec *c, Vec *out)
{
    Vec v1;
    Vec v2;

    PSVECSubtract(c, b, &v1);
    PSVECSubtract(b, a, &v2);
    PSVECCrossProduct(&v1, &v2, out);
    PSVECNormalize(out, out);
}

f32 fn_1_5E04(Vec *normal, Vec *origin, Vec *point)
{
    Vec diff;

    PSVECSubtract(point, origin, &diff);
    return PSVECDotProduct(normal, &diff);
}

s32 fn_1_5E48(Vec *normal, Vec *origin, Vec *a, Vec *b, Vec *out)
{
    Vec dir;
    f32 d1;
    f32 d2;

    PSVECSubtract(b, a, &dir);
    d1 = fn_1_5E04(normal, origin, a);
    d2 = fn_1_5E04(normal, b, a);
    if (d2 == 0.0f) {
        return 0;
    }
    PSVECScale(&dir, &dir, d1 / d2);
    PSVECAdd(a, &dir, out);
    return 1;
}

const s32 lbl_1_rodata_94[5] = { 0x520010, 0x520000, 0x520001, 0x520003, 0x520002 };
const s32 lbl_1_rodata_A8[4] = { 0x520006, 0x520007, 0x520008, 0x520009 };
const s32 lbl_1_rodata_B8[4] = { 0x52000A, 0x52000B, 0x52000C, 0x52000D };
const s16 lbl_1_rodata_C8[2][4] = { { 0, 1, 2, 3 }, { 0, 0, 2, 3 } };
const s16 lbl_1_rodata_D8[4] = { 0, 1, 0xA, 0x14 };

s16 fn_1_A0(Vec *pos)
{
    s16 id;
    void *data;
    ANIMDATA *anim;

    data = HuDataSelHeapReadNum(0x210002, 0x10000000, HEAP_MODEL);
    anim = HuSprAnimRead(data);
    id = Hu3DParManCreate(anim, 100, &lbl_1_data_258);
    Hu3DParManRotSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DParManPosSet(id, pos->x, pos->y, pos->z);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(id), 2);
    return id;
}

void ObjectSetup(void)
{
    OMOBJ *obj;
    s32 i;

    fn_1_3554();
    fn_1_438();
    lbl_1_bss_18 = fn_1_35A8(&lbl_1_data_108);
    fn_1_36E4(&lbl_1_data_EC);
    Hu3DShadowCreate(20.0f, 20.0f, 7000.0f);
    Hu3DShadowTPLvlSet(0.35f);
    Hu3DShadowPosSet(&lbl_1_data_EC.pos, &lbl_1_data_108.up, &lbl_1_data_1E0);
    Hu3DShadowSizeSet(320);
    fn_1_478();
    omMakeGroupEx(lbl_1_bss_80, 0, 4);
    lbl_1_bss_1C = omGetGroupMemberListEx(lbl_1_bss_80, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_80, 0x2000, 5, 9, 0, fn_1_848);
        lbl_1_bss_1C[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524Player), 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_20 = fn_1_5198(lbl_1_data_1EC);
    fn_1_53A0(lbl_1_bss_20, 0, 5, 0, 0);
    WipeCreate(1, 5, 60);
}

void fn_1_438(void)
{
    fn_1_6D8();
    lbl_1_bss_30 = 0;
    lbl_1_bss_C = -1;
}

void fn_1_478(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_bss_24[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_94[i], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_24[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_24[i], 0x40000002);
        Hu3DModelPosSet(lbl_1_bss_24[i], 0.0f, 0.0f, 0.0f);
        switch (i) {
            case 0:
                Hu3DCameraMotionOn(lbl_1_bss_24[i], lbl_1_data_108.no);
                Hu3DModelPosSet(lbl_1_bss_24[i], lbl_1_data_218[1], 0.0f, 200.0f);
                break;
            case 1:
                Hu3DModelShadowMapSet(lbl_1_bss_24[i]);
                break;
            case 4:
                Hu3DModelAttrReset(lbl_1_bss_24[i], 0x40000002);
                Hu3DModelAttrSet(lbl_1_bss_24[i], 0x40000001);
                break;
        }
        Hu3DModelRotSet(lbl_1_bss_24[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_24[i], 1);
    }
    lbl_1_bss_E = Hu3DModelCreate(HuDataSelHeapReadNum(0x52000E, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_E, 1);
}

void fn_1_6D8(void)
{
    s16 i;
    s16 rnd;
    u32 r;
    s16 tmp;

    r = frandmod(2);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_10[i] = lbl_1_rodata_C8[r][i];
    }
    for (i = 0; i < 4; i++) {
        rnd = frandmod(4);
        tmp = lbl_1_bss_10[i];
        lbl_1_bss_10[i] = lbl_1_bss_10[rnd];
        lbl_1_bss_10[rnd] = tmp;
    }
    for (i = 0; i < 4; i++) {
        GWMgCoinSet(i, lbl_1_rodata_D8[lbl_1_bss_10[i]]);
    }
}

void fn_1_848(OMOBJ *obj)
{
    M524Player *player;
    s32 charNo;
    s16 mdl;

    player = obj->data;
    fn_1_57F4(player, obj->work[0]);
    player->motTime = 0.0f;
    player->dir = 0;
    player->unk3C = 0;
    player->unk60 = 0;
    player->unk64 = 0;
    player->coinNum = -1;
    charNo = player->charNo;
    mdl = CharModelMotListCreate(charNo, 2, lbl_1_data_2A8, obj->mtnId);
    obj->mdlId[0] = mdl;
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharModelAttrSet(charNo, 0x40000001);
    CharMotionSet(charNo, obj->mtnId[0]);
    CharEffectLayerSet(2);
    player->pos.x = lbl_1_data_218[player->no] - 70.0f;
    player->pos.y = 0.0f;
    player->pos.z = 320.0f;
    player->rot.x = 0.0f;
    player->rot.y = 90.0f;
    player->rot.z = 0.0f;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    fn_1_AD0(obj);
    fn_1_C24(obj);
    fn_1_D08(obj);
    CharModelVoicePanSet(player->charNo, lbl_1_data_228[player->no]);
    obj->work[0] = 0;
    obj->objFunc = fn_1_E2C;
}

void fn_1_AD0(OMOBJ *obj)
{
    M524Player *player;
    s16 mdl;

    player = obj->data;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x520004, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelPosSet(mdl, lbl_1_data_218[player->no], 0.0f, 200.0f);
    Hu3DMotionStartEndSet(mdl, 0.0f, 60.0f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x520005, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelPosSet(mdl, lbl_1_data_218[player->no] - 6.0f, 75.0f, 238.0f);
}

void fn_1_C24(OMOBJ *obj)
{
    s16 mdl;
    M524Player *player;
    s32 num;

    player = obj->data;
    num = lbl_1_rodata_B8[lbl_1_bss_10[player->no]];
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(num, 0x10000000, HEAP_MODEL));
    obj->mdlId[3] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelPosSet(mdl, lbl_1_data_218[player->no], 0.0f, 200.0f);
}

void fn_1_D08(OMOBJ *obj)
{
    s16 mdl;
    M524Player *player;
    s32 num;

    player = obj->data;
    num = lbl_1_rodata_A8[lbl_1_bss_10[player->no]];
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(num, 0x10000000, HEAP_MODEL));
    obj->mdlId[4] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 1);
    player->itemPos.x = lbl_1_data_218[player->no];
    player->itemPos.y = 1000.0f;
    player->itemPos.z = -400.0f;
    player->itemVel.x = 0.0f;
    player->itemVel.y = -40.0f;
    player->itemVel.z = 0.0f;
    Hu3DModelPosSetV(mdl, &player->itemPos);
}

void fn_1_E2C(OMOBJ *obj)
{
    M524Player *player;
    s32 playerNo;

    player = obj->data;
    playerNo = player->no;
    switch (player->state) {
        case 0:
            fn_1_F84(obj);
            break;
        case 1:
            if (fn_1_5354(lbl_1_bss_20, 3) != 0) {
                player->state = 2;
            }
            break;
        case 2:
            fn_1_11D4(obj);
            if (player->state != 2) {
                obj->work[0] = 0;
                obj->work[1] = -1;
            }
            break;
        case 3:
            fn_1_161C(obj);
            if (player->state != 3) {
                obj->work[0] = 0;
            }
            break;
        case 4:
            fn_1_1CBC(obj);
            break;
        case 5:
            fn_1_1DF8(obj);
            break;
        case 6:
            fn_1_1FB8(obj);
            break;
        case 7:
            fn_1_20A0(obj);
            break;
        case 8:
            fn_1_21BC(obj);
            break;
        case 9:
            fn_1_2D30(obj);
            break;
        case 10:
            fn_1_2DB4(obj);
            break;
        case 11:
            fn_1_2EEC(obj);
            break;
        case 12:
            break;
    }
}

void fn_1_F84(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    if (obj->work[0] == 0) {
        if (fn_1_5354(lbl_1_bss_20, 2) != 0) {
            Hu3DModelAttrReset(obj->mdlId[1], 0x40000002);
            CharModelAttrReset(player->charNo, 0x40000001);
            CharMotionSet(player->charNo, obj->mtnId[2]);
            CharMotionStartEndSet(player->charNo, 61.0f, 120.0f);
            CharMotionTimeSet(player->charNo, 61.0f);
            CharMotionShiftSet(player->charNo, obj->mtnId[1], 0.0f, 60.0f, 0x40000001);
            goto block_6;
        }
    } else {
block_6:
        obj->work[0]++;
        player->rot.y += 1.5f;
        player->pos.x = (1.1666666f * obj->work[0]) + (lbl_1_data_218[player->no] - 70.0f);
        omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
        omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
        if (obj->work[0] == 60) {
            player->pos.x = lbl_1_data_218[player->no];
            omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
            CharModelAttrSet(player->charNo, 0x40000002);
            CharMotionShiftSet(player->charNo, obj->mtnId[4], 0.0f, 15.0f, 0x40000002);
            obj->work[0] = 0;
            player->state = 1;
        }
    }
}

void fn_1_11D4(OMOBJ *obj)
{
    M524Player *player;
    s32 playerNo;
    f32 mag;
    f32 ang;
    M524Flow *flow;
    OMOBJ *flowObj;

    player = obj->data;
    playerNo = player->no;
    flowObj = lbl_1_bss_20;
    flow = flowObj->data;
    if (MgTimerDoneCheck(flow->timer) != 0) {
        player->state = 4;
        return;
    }
    if (player->type != 0) {
        if (obj->work[0] == 0) {
            obj->work[0] = 1;
            obj->work[1] = frandmod(20) * 5;
        }
        if (obj->work[1] == 0) {
            player->targetAngle = 0.0f;
            obj->work[0] = 0;
            player->state = 3;
        }
        obj->work[1]--;
        return;
    }
    if (fn_1_4E1C(player->padNo) >= 50.0f) {
        player->targetAngle = fn_1_4FA0(player->padNo);
        player->state = 3;
    }
}

f32 fn_1_1568(f32 a, f32 b)
{
    f32 diff;

    if (b > 180.0f) {
        b -= 360.0f;
    }
    if (a > 180.0f) {
        a -= 360.0f;
    }
    diff = b - a;
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    if (diff < -180.0f) {
        diff += 360.0f;
    }
    return diff;
}

void fn_1_161C(OMOBJ *obj)
{
    M524Player *player;
    s32 playerNo;
    s16 pad;
    f32 mag;
    f32 diff;
    f32 maxTime;
    M524Flow *flow;
    OMOBJ *flowObj;

    player = obj->data;
    playerNo = player->no;
    pad = player->padNo;
    flowObj = lbl_1_bss_20;
    flow = flowObj->data;
    if (MgTimerDoneCheck(flow->timer) != 0) {
        player->state = 4;
        return;
    }
    if (player->type != 0) {
        mag = 20.0f;
        player->angle = player->targetAngle + ((f32)(s32)frandmod(150) / 10.0f);
    } else {
        mag = fn_1_4E1C(pad);
        player->angle = fn_1_4FA0(pad);
    }
    if (mag < 10.0f) {
        player->state = 2;
        return;
    }
    diff = fn_1_1568(player->targetAngle, player->angle);
    player->targetAngle = player->angle;
    if (player->dir == 0) {
        if (fabs(diff) < 10.0) {
            return;
        }
        if (diff < 0.0f) {
            player->dir = -1;
            player->motTime = CharMotionMaxTimeGet(player->charNo);
        } else {
            player->dir = 1;
        }
    } else if (((f32)player->dir * diff) <= 0.0f) {
        return;
    }
    if (fabs(diff) >= 50.0) {
        return;
    }
    maxTime = CharMotionMaxTimeGet(player->charNo);
    player->motTime += diff / (360.0f / maxTime);
    if (obj->work[1] == -1) {
        obj->work[1] = HuAudFXPlay(lbl_1_data_230[player->no]);
    } else if (HuAudFXStatusGet(obj->work[1]) == 0) {
        obj->work[1] = -1;
    }
    if ((player->dir == 1 && player->motTime >= maxTime) || (player->dir == -1 && player->motTime <= 0.0f)) {
        player->motTime = 0.0f;
        CharMotionTimeSet(player->charNo, maxTime);
        Hu3DMotionTimeSet(obj->mdlId[2], 60.0f);
        Hu3DModelAttrReset(obj->mdlId[1], 0x40000001);
        player->state = 5;
        return;
    }
    CharMotionTimeSet(player->charNo, player->motTime);
    Hu3DMotionTimeSet(obj->mdlId[2], player->motTime);
}

void fn_1_1CBC(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    if (obj->work[0] == 0) {
        CharModelAttrReset(player->charNo, 0x40000002);
        Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
        Hu3DModelAttrReset(obj->mdlId[1], 0x40000001);
        if (player->dir == -1) {
            CharModelAttrSet(player->charNo, 0x40000004);
            Hu3DModelAttrSet(obj->mdlId[2], 0x40000004);
        }
        obj->work[0] = 1;
        obj->work[2] = 0;
    }
    if (obj->work[1] != -1 && HuAudFXStatusGet(obj->work[1]) == 0) {
        obj->work[1] = -1;
    }
    if (obj->work[1] == -1) {
        obj->work[1] = HuAudFXPlay(lbl_1_data_230[player->no]);
    }
    if (CharMotionEndCheck(player->charNo) != 0) {
        obj->work[0] = 0;
        player->state = 5;
    }
    obj->work[2]++;
}

void fn_1_1DF8(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    switch (obj->work[0]) {
        case 0:
            Hu3DMotionStartEndSet(obj->mdlId[1], 60.0f, 100.0f);
            Hu3DMotionTimeSet(obj->mdlId[1], 60.0f);
            Hu3DModelAttrReset(obj->mdlId[3], 1);
            Hu3DModelAttrReset(obj->mdlId[3], 0x40000002);
            obj->work[0] = 1;
            obj->work[1] = 55;
            break;
        case 1:
            if (obj->work[1] != 0) {
                obj->work[1]--;
                if (obj->work[1] == 13) {
                    HuAudFXPlay(lbl_1_data_238[player->no]);
                }
                if (obj->work[1] == 0) {
                    CharMotionShiftSet(player->charNo, obj->mtnId[5], 0.0f, 30.0f, 0);
                    obj->work[0] = 2;
                    obj->work[1] = 60;
                }
            }
            break;
        case 2:
            obj->work[1]--;
            if (obj->work[1] == 0) {
                CharMotionShiftSet(player->charNo, obj->mtnId[0], 0.0f, 20.0f, 0x40000001);
                player->unk3C = 1;
                obj->work[0] = obj->work[1] = 0;
                player->state = 6;
            }
            break;
    }
}

void fn_1_1FB8(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    if (fn_1_5354(lbl_1_bss_20, 6) != 0) {
        if (obj->work[0] == 0) {
            obj->work[0] = 1;
            obj->work[1] = player->no * 40;
        }
        if (obj->work[1] == 0) {
            obj->work[0] = 0;
            HuAudFXPlay(lbl_1_data_240[player->no]);
            Hu3DModelAttrReset(obj->mdlId[4], 1);
            player->state = 7;
            return;
        }
        obj->work[1]--;
    }
}

void fn_1_20A0(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    if (Hu3DMotionEndCheck(obj->mdlId[4]) != 0) {
        player->state = 8;
        return;
    }
    if (!(Hu3DMotionTimeGet(obj->mdlId[4]) > 60.0f)) {
        if (player->itemPos.y <= 760.0f && player->itemVel.z == 0.0f) {
            player->itemPos.y = 760.0f;
            player->itemVel.y = -5.2f;
            player->itemVel.z = 12.333333f;
            Hu3DModelAttrReset(obj->mdlId[4], 0x40000002);
        }
        player->itemPos.y += player->itemVel.y;
        player->itemPos.z += player->itemVel.z;
        Hu3DModelPosSetV(obj->mdlId[4], &player->itemPos);
    }
}

void fn_1_21BC(OMOBJ *obj)
{
    M524Player *player;
    Vec pos;

    player = obj->data;
    pos.x = player->itemPos.x;
    pos.y = player->itemPos.y;
    pos.z = 150.0f + player->itemPos.z;
    player->parManId = fn_1_A0(&pos);
    Hu3DParManTimeLimitSet(player->parManId, 1);
    Hu3DModelKill(obj->mdlId[4]);
    HuAudFXPlay(lbl_1_data_248[player->no]);
    switch (lbl_1_bss_10[player->no]) {
        case 0:
            player->coinNum = 1;
            fn_1_28C8(obj, &player->itemPos);
            break;
        case 1:
            player->coinNum = 1;
            fn_1_23C8(obj, &player->itemPos, player->coinNum);
            break;
        case 2:
            player->coinNum = 10;
            fn_1_23C8(obj, &player->itemPos, player->coinNum);
            break;
        case 3:
            player->coinNum = 20;
            fn_1_23C8(obj, &player->itemPos, player->coinNum);
            break;
    }
    CharMotionShiftSet(player->charNo, obj->mtnId[6], 0.0f, 10.0f, 0);
    player->timer = 10;
    player->state = 9;
}

void fn_1_23C8(OMOBJ *obj, Vec *pos, s32 num)
{
    M524Player *player;
    OMOBJ *coinObj;
    M524Coin *coin;
    s16 mdl;
    s32 i;

    player = obj->data;
    for (i = 0; i < num; i++) {
        coinObj = omAddObjEx(lbl_1_bss_80, 0x2000, 1, 0, -1, fn_1_2760);
        coinObj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524Coin), 0x10000000);
        coinObj->work[0] = player->no;
        coinObj->work[1] = i;
        coinObj->work[2] = i * 3;
        coin = coinObj->data;
        mdl = Hu3DModelLink(lbl_1_bss_E);
        coinObj->mdlId[0] = mdl;
        coin->pos.x = (pos->x + (f32)(s32)frandmod(80)) - 40.0f;
        coin->pos.y = (pos->y + (f32)(s32)frandmod(200)) - 100.0f;
        coin->pos.z = (pos->z + (f32)(s32)frandmod(100)) - 50.0f;
        coin->unk10 = 0.0f;
        coin->velY = 0.0f;
        coin->unk18 = 0.0f;
        omSetTra(coinObj, coin->pos.x, coin->pos.y, coin->pos.z);
        omSetSca(coinObj, 1.0f, 1.0f, 1.0f);
        Hu3DMotionTimeSet(mdl, (f32)(s32)frandmod(58));
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelShadowSet(mdl);
    }
}

void fn_1_2630(OMOBJ *obj)
{
    M524Coin *coin;
    M524Player *player;
    Vec pos;

    coin = obj->data;
    if (obj->work[2] != 0) {
        obj->work[2]--;
        return;
    }
    player = lbl_1_bss_1C[obj->work[0]]->data;
    coin->velY += 1.96f;
    coin->pos.y -= coin->velY;
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    if (coin->pos.y <= CharModelHeightGet(player->charNo)) {
        pos.x = player->pos.x;
        pos.y = coin->pos.y;
        pos.z = player->pos.z;
        HuAudFXPlayPan(7, lbl_1_data_228[player->no]);
        CharEffectCoinGlowCreate(lbl_1_data_108.no, &pos);
        player->coinNum--;
        obj->objFunc = fn_1_27D8;
    }
}

void fn_1_2760(OMOBJ *obj)
{
    M524Player *player;

    player = lbl_1_bss_1C[obj->work[0]]->data;
    if (player->timer == 0) {
        if (lbl_1_bss_10[player->no] == 0) {
            obj->objFunc = fn_1_29F4;
            return;
        }
        obj->objFunc = fn_1_2630;
    }
}

void fn_1_27D8(OMOBJ *obj)
{
    M524Player *player;

    player = lbl_1_bss_1C[obj->work[0]]->data;
    if (lbl_1_bss_10[player->no] != 0) {
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_80, obj);
        return;
    }
    if (obj->work[1] != 0) {
        obj->work[1]--;
        if (obj->work[1] == 0) {
            Hu3DMotionTimeSet(obj->mdlId[0], (f32)(s32)(frandmod(150) + 50));
        }
    }
}

void fn_1_28C8(OMOBJ *obj, Vec *pos)
{
    M524Player *player;
    OMOBJ *coinObj;
    M524Coin *coin;
    s16 mdl;

    player = obj->data;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x52000F, 0x10000000, HEAP_MODEL));
    coinObj = omAddObjEx(lbl_1_bss_80, 0x2000, 1, 0, -1, fn_1_2760);
    coinObj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M524Coin), 0x10000000);
    coinObj->work[0] = player->no;
    coin = coinObj->data;
    coinObj->mdlId[0] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelShadowSet(mdl);
    coin->pos.x = pos->x;
    coin->pos.y = pos->y - 100.0f;
    coin->pos.z = pos->z;
    coin->unk10 = 0.0f;
    coin->velY = 0.0f;
    coin->unk18 = 0.0f;
    omSetTra(coinObj, coin->pos.x, coin->pos.y, coin->pos.z);
}

void fn_1_29F4(OMOBJ *obj)
{
    M524Coin *coin;
    M524Player *player;
    OMOBJ *playerObj;
    s16 idx;

    coin = obj->data;
    idx = obj->work[0];
    playerObj = lbl_1_bss_1C[idx];
    player = lbl_1_bss_1C[idx]->data;
    coin->velY += 1.96f;
    coin->pos.y -= coin->velY;
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    if (coin->pos.y < CharModelHeightGet(player->charNo) && player->unk60 == 0) {
        CharModelAttrReset(player->charNo, 0x40000002);
        CharMotionShiftSet(player->charNo, playerObj->mtnId[7], 0.0f, 5.0f, 0);
        Hu3DMotionShiftStartEndSet(playerObj->mdlId[0], 0.0f, 30.0f);
        Hu3DModelAttrReset(playerObj->mdlId[1], 0x40000002);
        Hu3DModelAttrReset(playerObj->mdlId[1], 0x40000001);
        Hu3DMotionStartEndSet(playerObj->mdlId[1], 101.0f, 105.0f);
        Hu3DMotionTimeSet(playerObj->mdlId[1], 101.0f);
        player->unk60 = 1;
    }
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    if (coin->pos.y <= 0.0f) {
        coin->pos.y = 0.0f;
        omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
        player->coinNum--;
        Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
        Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
        coin->pos.z += 150.0f;
        CharEffectSmokeCreate(lbl_1_data_108.no, &coin->pos);
        fn_1_4D60(lbl_1_bss_18, 15, 5);
        omVibrate(player->no, 15, 12, 0);
        HuAudFXPlayPan(0x2C1, lbl_1_data_228[player->no]);
        HuAudFXPlay(lbl_1_data_250[player->no]);
        obj->work[1] = 50;
        obj->objFunc = fn_1_27D8;
    }
}

void fn_1_2D30(OMOBJ *obj)
{
    M524Player *player;
    s32 i;

    player = obj->data;
    if (player->timer != 0) {
        player->timer--;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_1C[i]->data;
        if (player->coinNum != 0) {
            return;
        }
    }
    player = obj->data;
    player->unk64 = 1;
    player->state = 10;
}

void fn_1_2DB4(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    if (lbl_1_bss_10[player->no] != 0) {
        if (obj->work[0] == 0) {
            obj->work[0] = 1;
            CharModelAttrReset(player->charNo, 0x40000002);
            CharMotionShiftSet(player->charNo, obj->mtnId[3], 1.0f, 20.0f, 0);
            Hu3DMotionShiftStartEndSet(obj->mdlId[0], 1.0f, 60.0f);
            return;
        }
        player->rot.y -= 3.0f;
        omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
        if (CharMotionShiftIDGet(player->charNo) == -1 && CharMotionEndCheck(player->charNo) != 0) {
            obj->work[0] = 0;
            player->state = 11;
        }
    } else {
        player->state = 11;
    }
}

void fn_1_2EEC(OMOBJ *obj)
{
    M524Player *player;

    player = obj->data;
    if (fn_1_5354(lbl_1_bss_20, 8) != 0) {
        if (lbl_1_bss_10[player->no] != 0) {
            CharMotionShiftSet(player->charNo, obj->mtnId[8], 0.0f, 20.0f, 0);
        }
        player->state = 12;
    }
}

void fn_1_2FB0(OMOBJ *obj)
{
    if (lbl_1_bss_0 == 0) {
        Hu3DCameraMotionStart(lbl_1_bss_24[0], lbl_1_data_108.no);
        Hu3DModelAttrReset(lbl_1_bss_24[0], 0x40000002);
        lbl_1_bss_7C = HuAudSStreamPlay(0x12);
        HuAudFXPlay(0x753);
        lbl_1_bss_0 = 1;
    }
    if (Hu3DMotionEndCheck(lbl_1_bss_24[0]) != 0) {
        Hu3DModelKill(lbl_1_bss_24[0]);
        MgFlowNext(obj);
    }
}

void fn_1_30BC(OMOBJ *obj)
{
    M524Player *player;
    s32 i;

    if (lbl_1_bss_4 == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_1C[i]->data;
            if (player->state < 5) {
                break;
            }
        }
        if (i == 4) {
            fn_1_5410(obj);
            lbl_1_bss_4 = 1;
        }
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_1C[i]->data;
        if (player->unk3C == 0) {
            return;
        }
    }
    MgFlowNext(obj);
}

void fn_1_31EC(OMOBJ *obj)
{
    if (lbl_1_bss_8 == NULL) {
        lbl_1_bss_8 = MgCameraMoveEntry(lbl_1_bss_18, &lbl_1_data_150, 30.0f);
    }
    if (fn_1_4BB0(lbl_1_bss_8) == 0) {
        fn_1_4BE4(lbl_1_bss_8);
        MgFlowNext(obj);
    }
}

void fn_1_32F0(OMOBJ *obj)
{
    s32 i;
    M524Player *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_1C[i]->data;
        if (player->unk64 == 0) {
            return;
        }
    }
    HuAudSStreamFadeOut(lbl_1_bss_7C, 100);
    MgFlowNext(obj);
}

void fn_1_33B4(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        obj->work[0] = 1;
        obj->work[1] = 210;
        lbl_1_bss_C = HuAudJinglePlay(0x79);
    }
    obj->work[1]--;
    if (obj->work[1] == 0) {
        WipeCreate(2, 6, 60);
        lbl_1_bss_18->mode = 0;
        lbl_1_data_198 = *lbl_1_bss_18;
        fn_1_3DD0(&lbl_1_data_198);
        lbl_1_data_198.pos.z += 1000.0f;
        lbl_1_data_198.target.y += 400.0f;
        lbl_1_data_198.pos.y -= 200.0f;
        MgCameraMoveEntry(lbl_1_bss_18, &lbl_1_data_198, 120.0f);
        MgFlowNext(obj);
    }
}

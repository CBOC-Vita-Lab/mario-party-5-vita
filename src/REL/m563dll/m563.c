#define HU_ORIG_CharModelVoiceVolSet
#define HU_ORIG_CharModelVoicePanSet
#include "REL/m563dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/data.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/process.h"
#include "game/wipe.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// util.c
extern Vec lbl_1_data_358[2][30];
extern s32 fn_1_767C(float *x, float *y, float *z, s32 quad, s32 *idx);
extern void fn_1_7818(float *x, float *y, float *z, s32 quad);
extern s32 fn_1_79A8(s32 quad, s32 idx);
extern void fn_1_79C8(s32 quad, s32 idx, s32 val);
extern void fn_1_79E8(void); // takes no argument (original never reads r3)

void ObjectSetup(void);
void fn_1_9A0(OMOBJ *obj);
void fn_1_EC0(OMOBJ *obj);
s32 fn_1_12A4(OMOBJ *obj);
void fn_1_1340(s32 side, s32 mot, u32 attr);
void fn_1_13F4(s32 side, s32 mot);
void fn_1_1488(OMOBJ *obj);
void fn_1_15AC(OMOBJ *obj);
void fn_1_162C(OMOBJ *obj);
void fn_1_16FC(OMOBJ *obj);
void fn_1_18BC(OMOBJ *obj);
void fn_1_1E7C(OMOBJ *obj);
void fn_1_2244(OMOBJ *obj);
s32 fn_1_2998(OMOBJ *obj);
void fn_1_2AC0(OMOBJ *obj);
s32 fn_1_2B28(Vec *pos);
void fn_1_2B90(s16 mode, s16 frameNo);
void fn_1_2C5C(s16 mode, s16 frameNo);
void fn_1_2EB0(s16 mode, s16 frameNo);
void fn_1_2F34(s16 mode, s16 frameNo);
void fn_1_305C(s16 mode, s16 frameNo);
void fn_1_359C(s16 mode, s16 frameNo);
void fn_1_3A74(void);
void fn_1_3A78(void);
void fn_1_3AC4(void);
s32 fn_1_3EF0(void);
void fn_1_4068(OMOBJ *obj);
void fn_1_414C(float *a, float *b, float c, float d, float e, float f);
void fn_1_41B0(OMOBJ *obj);
void fn_1_4334(OMOBJ *obj);
float fn_1_473C(float a, float b);
float fn_1_4868(float a, float b);
s32 fn_1_49F4(Vec *a, Vec *b, float ra, float rb);
void fn_1_4BEC(float x, float y, float z);
void fn_1_4CB8(OMOBJ *obj);
void fn_1_4D2C(OMOBJ *obj);
void fn_1_4E54(OMOBJ *obj);
void fn_1_4F2C(float x, float y, float z, s32 type);
void fn_1_5004(OMOBJ *obj);
void fn_1_5078(OMOBJ *obj);
void fn_1_534C(OMOBJ *obj);
s32 fn_1_5424(Vec *src, Vec *out, float range);
s32 fn_1_557C(Vec *src, Vec *out);
s32 fn_1_56C8(Vec *src, Vec *out, s32 *outIdx, float range);
s32 fn_1_5814(Vec *src, Vec *out, s32 *outA, s32 *outB, float range);
s32 fn_1_5974(Vec *src, Vec *out, float range);
s32 fn_1_5A7C(Vec *pos);
void fn_1_5B14(s32 enable);
void fn_1_5BC0(void);
s32 fn_1_5D40(void);
void fn_1_5F14(OMOBJ *obj, s32 mot, float shift, u32 attr);
void fn_1_6038(OMOBJ *obj, s16 stepFx);
void fn_1_60B4(OMOBJ *obj);
s32 fn_1_60D4(s32 min, s32 max);
float fn_1_6110(float x1, float z1, float x2, float z2);
void fn_1_6280(void);
void fn_1_660C(OMOBJ *obj);
void fn_1_66D4(void);
void fn_1_66F8(u16 key, s16 val);
s16 fn_1_6780(s16 key);
void fn_1_6824(void);
s16 fn_1_687C(u32 dataNum);
void fn_1_6990(float t, Vec *a, Vec *b, Vec *out);
void fn_1_6AEC(Vec *pos, Vec *up, Vec *target);
s32 fn_1_6B78(float t, Vec *up);
s32 fn_1_6EAC(float t, Vec *up);
float fn_1_7290(float a, float b, float t);
void fn_1_7394(s32 speed);
void fn_1_7400(s16 mdl, char *name, Vec *out);
s32 fn_1_7458(s32 min, s32 max);
s32 fn_1_7494(Vec *a, Vec *b, float ra, float rb);
s32 fn_1_74F4(Vec *pos, s32 min, s32 max);
s32 fn_1_75B8(Vec *pos, s32 min, s32 max);

s32 _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

u32 lbl_1_data_0[13] = { 0x960020, 0x960021, 0x960022, 0x960023, 0x960024, 0x960026, 0x960027, 0x960028, 0x960029, 0x96002A, 0x96002B, 0x96002C, 0x96002D };
u32 lbl_1_data_34[5] = { 0x8C0000, 0x870073, 0x8C0031, 0x8C0001, 0x8C0002 };
OMCAMERAVIEW lbl_1_data_48[2] = {
    { { 0.0f, 387.0f, -500.0f }, { 0.0f, 0.0f, 0.0f }, 500.0f },
    { { 0.0f, 985.0f, -500.0f }, { 0.0f, 0.0f, 0.0f }, 1009.0f },
};
OMCAMERAVIEW lbl_1_data_80 = { { 0.0f, 210.0f, 50.0f }, { -36.6f, 0.3f, 0.0f }, 2016.0f };
OMCAMERAVIEW lbl_1_data_9C = { { 0.0f, 386.86f, 50.0f }, { 1.57f, 0.3f, 0.0f }, 1522.0f };
Vec lbl_1_data_B8[4] = {
    { -480.0f, 243.0f, -315.0f },
    { 480.0f, 243.0f, -315.0f },
    { -430.0f, 93.0f, 310.0f },
    { 430.0f, 93.0f, 310.0f },
};
Vec lbl_1_data_E8[4] = {
    { -239.66f, 137.86f, 297.0f },
    { -100.36f, 155.07f, 297.0f },
    { 100.36f, 155.07f, 297.0f },
    { 239.66f, 137.86f, 297.0f },
};
Vec lbl_1_data_118[2] = { { -50.0f, 300.0f, -895.0f }, { 50.0f, 300.0f, -895.0f } };
Vec lbl_1_data_130 = { 0.0f, 300.0f, -895.0f };
u32 lbl_1_data_13C[12] = { 0x760017, 0x760018, 0x760019, 0x76001A, 0x76001B, 0x76001C, 0x76001D, 0x76001E, 0x76001F, 0x760020, 0x760021, 0x760022 };
Vec lbl_1_data_16C = { -5000.0f, 10000.0f, 0.0f };
Vec lbl_1_data_178 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_184 = { 0xFF, 0xFF, 0xFF, 0xFF };
Vec lbl_1_data_188 = { -100.0f, 8000.0f, 0.0f };
Vec lbl_1_data_194 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_1A0 = { 0.0f, 0.0f, 0.0f };
MGSEQ_PARAM lbl_1_data_1AC = {
    30,
    0,
    fn_1_2B90,
    fn_1_2C5C,
    NULL,
    fn_1_2EB0,
    fn_1_2F34,
    fn_1_305C,
    fn_1_359C,
    NULL,
    NULL,
};
struct {
    s32 type[4][3];
    float unk30[4][4];
} lbl_1_data_1D4 = {
    { { 0x11, 0x12, 0x14 }, { 1, 6, 0xC }, { 0x11, 0x12, 0x14 }, { 1, 6, 0xC } },
    { { -700.0f, -550.0f, 0.0f, 0.0f }, { 0.0f, -550.0f, 700.0f, 0.0f }, { -700.0f, 0.0f, 0.0f, 550.0f }, { 0.0f, 0.0f, 700.0f, 550.0f } },
};
Vec lbl_1_data_244[4] = {
    { 900.0f, 2000.0f, 750.0f },
    { -900.0f, 2000.0f, 750.0f },
    { 900.0f, 2000.0f, -750.0f },
    { -900.0f, 2000.0f, -750.0f },
};
s32 lbl_1_data_274[3][4] = { { 0, 1, 2, 3 }, { 1, 0, 3, 2 }, { 0, 3, 2, 1 } };
float lbl_1_data_2A4[4][2] = { { 64.0f, 60.0f }, { 168.0f, 60.0f }, { 408.0f, 60.0f }, { 512.0f, 60.0f } };

M563Node lbl_1_bss_3B4;
HUPROCESS *lbl_1_bss_3B0;
Vec lbl_1_bss_3A4;
Vec lbl_1_bss_398;
Vec lbl_1_bss_38C;
Vec lbl_1_bss_380;
Vec lbl_1_bss_350[4];
Vec lbl_1_bss_320[4];
Vec lbl_1_bss_2F0[4];
Vec lbl_1_bss_2C0[4];
s32 lbl_1_bss_2B4[3];
s32 lbl_1_bss_2B0;
struct {
    M563ModelCache c[32];
    s32 pad;
} lbl_1_bss_1AC;
OMOBJ *lbl_1_bss_134[30];
OMOBJ **lbl_1_bss_130;
OMOBJ **lbl_1_bss_128[2];
OMOBJ **lbl_1_bss_124;
OMOBJ **lbl_1_bss_11C[2];
OMOBJ *lbl_1_bss_118;
OMOBJ *lbl_1_bss_110[2];
s16 lbl_1_bss_F8[12];
s16 lbl_1_bss_F0[4];
Vec lbl_1_bss_C0[4];
Vec lbl_1_bss_B4;
Vec lbl_1_bss_A8;
Vec lbl_1_bss_9C;
s32 lbl_1_bss_98;
s32 lbl_1_bss_94;
s32 lbl_1_bss_90;
s32 lbl_1_bss_8C;
s32 lbl_1_bss_88;
s32 lbl_1_bss_84;
s32 lbl_1_bss_80;
s32 lbl_1_bss_7C;
s16 lbl_1_bss_78;
float lbl_1_bss_74;
s32 lbl_1_bss_70;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_60;
s32 lbl_1_bss_50[4];
s32 lbl_1_bss_4C;
s32 lbl_1_bss_40[3];
s32 lbl_1_bss_3C;
s16 lbl_1_bss_24[12];
MGPLAYER *lbl_1_bss_14[4];
s32 lbl_1_bss_8[3];
s32 lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

void fn_1_66D4(void)
{
    lbl_1_bss_3B4.prev = 0;
    lbl_1_bss_3B4.next = 0;
}

void fn_1_66F8(u16 key, s16 val)
{
    M563Node *node;
    M563Node *list;
    M563Node *next;

    node = HuMemDirectMallocNum(HEAP_HEAP, 0xC, 0x10000000);
    node->key = key;
    node->val = val;
    list = &lbl_1_bss_3B4;
    next = list->next;
    list->next = node;
    if (NULL != next) {
        next->prev = node;
    }
    node->prev = list;
    node->next = next;
}

s16 fn_1_6780(s16 key)
{
    M563Node *node;
    M563Node *prev;
    M563Node *next;
    s16 val;

    node = lbl_1_bss_3B4.next;
    while (NULL != node) {
        if (key == node->key) {
            val = node->val;
            prev = node->prev;
            next = node->next;
            prev->next = next;
            if (NULL != next) {
                next->prev = prev;
            }
            HuMemDirectFree(node);
            return val;
        }
        node = node->next;
    }
    return -1;
}

void fn_1_6824(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_1AC.c[i].dataNum = 0;
        lbl_1_bss_1AC.c[i].mdlId = -1;
    }
}

s16 fn_1_687C(u32 dataNum)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_1AC.c[i].dataNum) {
            return Hu3DModelLink(lbl_1_bss_1AC.c[i].mdlId);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_1AC.c[i].dataNum == 0) {
            lbl_1_bss_1AC.c[i].dataNum = dataNum;
            lbl_1_bss_1AC.c[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
            return lbl_1_bss_1AC.c[i].mdlId;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
}

void fn_1_6990(float t, Vec *a, Vec *b, Vec *out)
{
    float s;

    if (1.0f < t) {
        t = 1.0f;
    }
    s = sin(3.141592653589793 * (90.0f * t) / 180.0) * sin(3.141592653589793 * (90.0f * t) / 180.0);
    out->x = a->x + (s * (b->x - a->x));
    out->y = a->y + (s * (b->y - a->y));
    out->z = a->z + (s * (b->z - a->z));
}

void fn_1_6AEC(Vec *pos, Vec *up, Vec *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_3A4 = *pos;
    lbl_1_bss_38C = *target;
}

s32 fn_1_6B78(float t, Vec *up)
{
    Vec pos;
    Vec target;
    float s1;
    float s2;
    float t1;
    float t2;

    t1 = t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    s1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
    pos.x = lbl_1_bss_3A4.x + (s1 * (lbl_1_bss_398.x - lbl_1_bss_3A4.x));
    pos.y = lbl_1_bss_3A4.y + (s1 * (lbl_1_bss_398.y - lbl_1_bss_3A4.y));
    pos.z = lbl_1_bss_3A4.z + (s1 * (lbl_1_bss_398.z - lbl_1_bss_3A4.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
    target.x = lbl_1_bss_38C.x + (s2 * (lbl_1_bss_380.x - lbl_1_bss_38C.x));
    target.y = lbl_1_bss_38C.y + (s2 * (lbl_1_bss_380.y - lbl_1_bss_38C.y));
    target.z = lbl_1_bss_38C.z + (s2 * (lbl_1_bss_380.z - lbl_1_bss_38C.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_2B0 = 1;
    return 0;
}

s32 fn_1_6EAC(float t, Vec *up)
{
    Vec pos;
    Vec target;
    float s1;
    float s2;
    float t1;
    float t2;
    int i;

    for (i = 0; i < 4; i++) {
        t1 = t;
        if (1.0f < t1) {
            t1 = 1.0f;
        }
        s1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
        pos.x = lbl_1_bss_350[i].x + (s1 * (lbl_1_bss_320[i].x - lbl_1_bss_350[i].x));
        pos.y = lbl_1_bss_350[i].y + (s1 * (lbl_1_bss_320[i].y - lbl_1_bss_350[i].y));
        pos.z = lbl_1_bss_350[i].z + (s1 * (lbl_1_bss_320[i].z - lbl_1_bss_350[i].z));
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        s2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
        target.x = lbl_1_bss_2F0[i].x + (s2 * (lbl_1_bss_2C0[i].x - lbl_1_bss_2F0[i].x));
        target.y = lbl_1_bss_2F0[i].y + (s2 * (lbl_1_bss_2C0[i].y - lbl_1_bss_2F0[i].y));
        target.z = lbl_1_bss_2F0[i].z + (s2 * (lbl_1_bss_2C0[i].z - lbl_1_bss_2F0[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_2B0 = 1;
    return 0;
}

float fn_1_7290(float a, float b, float t)
{
    float delta;
    float result;

    delta = fmod(b - a, 360.0);
    if (0.0f > delta) {
        delta += 360.0f;
    }
    if (180.0f < delta) {
        delta -= 360.0f;
    }
    result = fmod(a + (delta * t), 360.0);
    if (0.0f > result) {
        result += 360.0f;
    }
    return result;
}

void fn_1_7394(s32 speed)
{
    if (lbl_1_bss_2B4[0] >= 0) {
        if (speed < 0) {
            speed = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_2B4[0], speed);
    }
    lbl_1_bss_2B4[0] = -1;
}

void fn_1_7400(s16 mdl, char *name, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdl, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

s32 fn_1_7458(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

s32 fn_1_7494(Vec *a, Vec *b, float ra, float rb)
{
    if (((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z)) < ((ra + rb) * (ra + rb))) {
        return 1;
    }
    return 0;
}

s32 fn_1_74F4(Vec *pos, s32 min, s32 max)
{
    Vec scr;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &scr);
    ret = (float)min + ((scr.x / 576.0f) * (float)(max - min));
    return ret;
}

s32 fn_1_75B8(Vec *pos, s32 min, s32 max)
{
    Vec scr;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &scr);
    ret = (float)min + ((scr.y / 480.0f) * (float)(max - min));
    return ret;
}

// Inline copies of fn_1_74F4 / fn_1_75B8 as they were expanded at the call sites.
static inline s32 M563PanInline(Vec *pos, s32 min, s32 max)
{
    Vec scr;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &scr);
    ret = (float)min + ((scr.x / 576.0f) * (float)(max - min));
    return ret;
}

static inline s32 M563VolInline(Vec *pos, s32 min, s32 max)
{
    Vec scr;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &scr);
    ret = (float)min + ((scr.y / 480.0f) * (float)(max - min));
    return ret;
}

// TODO(shared header): game/audio.h declares HuAudFXPlayVolPan(int, s16, s16); the original call sites pass
// plain ints (no sign extension), so a few instructions differ.

void ObjectSetup(void)
{
    OMOBJ *obj;
    M563Player *player;
    int i;

    OSReport("******* M563 ObjectSetup *********\n");
    lbl_1_bss_3B0 = MgActorObjectSetup();
    lbl_1_bss_2B4[0] = -1;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSet(lbl_1_data_48);
    lbl_1_bss_118 = omAddObjEx(lbl_1_bss_3B0, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_118->work[0] = 2;
    lbl_1_bss_78 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_78, &lbl_1_data_16C, &lbl_1_data_178);
    Hu3DGLightStaticSet(lbl_1_bss_78, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_78);
    Hu3DGLightColorSet(lbl_1_bss_78, lbl_1_data_184.r, lbl_1_data_184.g, lbl_1_data_184.b, lbl_1_data_184.a);
    Hu3DShadowCreate(10.0f, 10.0f, 10000.0f);
    Hu3DShadowColSet(0x10, 0x10, 0x10);
    Hu3DShadowPosSet(&lbl_1_data_188, &lbl_1_data_194, &lbl_1_data_1A0);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_0 = omAddObjEx(lbl_1_bss_3B0, 0x67, 12, 0, -1, fn_1_18BC);
    omAddObjEx(lbl_1_bss_3B0, 0x67, 0, 0, -1, fn_1_1488);
    omMakeGroupEx(lbl_1_bss_3B0, 5, 1);
    lbl_1_bss_11C[0] = omGetGroupMemberListEx(lbl_1_bss_3B0, 5);
    obj = omAddObjEx(lbl_1_bss_3B0, 0x69, 0, 0, 5, fn_1_9A0);
    *lbl_1_bss_11C[0] = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x50, 0x10000000);
    obj->work[0] = 0;
    lbl_1_bss_3B4.prev = 0;
    lbl_1_bss_3B4.next = 0;
    for (i = 0; i < 30; i++) {
        lbl_1_bss_134[i] = NULL;
    }
    omMakeGroupEx(lbl_1_bss_3B0, 1, 30);
    omGetGroupMemberListEx(lbl_1_bss_3B0, 1);
    lbl_1_bss_98 = 0;
    lbl_1_bss_90 = Hu3DModelCreate(HuDataSelHeapReadNum(0x760000, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_90, 1);
    Hu3DModelAttrSet(lbl_1_bss_90, 0);
    lbl_1_bss_84 = Hu3DModelCreate(HuDataSelHeapReadNum(0x760001, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_84, 1);
    Hu3DModelAttrSet(lbl_1_bss_84, 0);
    omMakeGroupEx(lbl_1_bss_3B0, 2, 30);
    lbl_1_bss_130 = omGetGroupMemberListEx(lbl_1_bss_3B0, 2);
    lbl_1_bss_94 = 0;
    lbl_1_bss_8C = Hu3DModelCreate(HuDataSelHeapReadNum(0x76000C, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8C, 1);
    Hu3DModelAttrSet(lbl_1_bss_8C, 0);
    lbl_1_bss_88 = Hu3DModelCreate(HuDataSelHeapReadNum(0x76000D, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_88, 1);
    Hu3DModelAttrSet(lbl_1_bss_88, 0);
    omAddObjEx(lbl_1_bss_3B0, 0x65, 0, 0, -1, fn_1_162C);
    omAddObjEx(lbl_1_bss_3B0, 0x6A, 0, 0, -1, fn_1_660C);
    lbl_1_bss_4 = 0;
    lbl_1_bss_8[0] = 0;
    omMakeGroupEx(lbl_1_bss_3B0, 0, 4);
    lbl_1_bss_124 = omGetGroupMemberListEx(lbl_1_bss_3B0, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_3B0, 0x64, 0, 0, 0, fn_1_1E7C);
        lbl_1_bss_124[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xB0, 0x10000000);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_3B0, 4, 10);
    lbl_1_bss_128[0] = omGetGroupMemberListEx(lbl_1_bss_3B0, 4);
    lbl_1_bss_80 = 0;
    lbl_1_bss_7C = Hu3DModelCreate(HuDataSelHeapReadNum(0x76000E, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_7C, 1);
    lbl_1_bss_3C = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_F0[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760002, 0x10000000, HEAP_MODEL));
        lbl_1_bss_C0[i].x = lbl_1_data_E8[i].x;
        lbl_1_bss_C0[i].y = 135.0f + (800.0f + lbl_1_data_E8[i].y);
        lbl_1_bss_C0[i].z = lbl_1_data_E8[i].z;
        Hu3DModelPosSet(lbl_1_bss_F0[i], lbl_1_bss_C0[i].x, lbl_1_bss_C0[i].y, lbl_1_bss_C0[i].z);
        Hu3DModelRotSet(lbl_1_bss_F0[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_F0[i], 1);
    }
    MgSeqCreate(&lbl_1_data_1AC);
}

void fn_1_9A0(OMOBJ *obj)
{
    M563Duck *duck;
    int i;

    duck = obj->data;
    duck->modelL = Hu3DModelCreate(HuDataSelHeapReadNum(0x760015, 0x10000000, HEAP_MODEL));
    duck->modelR = Hu3DModelCreate(HuDataSelHeapReadNum(0x760016, 0x10000000, HEAP_MODEL));
    duck->modelC = Hu3DModelCreate(HuDataSelHeapReadNum(0x760003, 0x10000000, HEAP_MODEL));
    duck->modelD = Hu3DModelCreate(HuDataSelHeapReadNum(0x760004, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(duck->modelD, 1);
    Hu3DModelAttrSet(duck->modelD, 0x40000002);
    Hu3DModelPosSet(duck->modelD, 50.0f, 300.0f, -620.0f);
    duck->mdlPos.x = 0.0f;
    duck->mdlPos.y = 0.0f;
    duck->mdlPos.z = 0.0f;
    duck->mdlRot.x = 0.0f;
    duck->mdlRot.y = 0.0f;
    duck->mdlRot.z = 0.0f;
    Hu3DModelPosSet(duck->modelC, duck->mdlPos.x, duck->mdlPos.y, duck->mdlPos.z);
    Hu3DModelRotSet(duck->modelC, duck->mdlRot.x, duck->mdlRot.y, duck->mdlRot.z);
    Hu3DModelHookSet(duck->modelR, "itemhook_r", duck->modelC);
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrSet((&duck->modelL)[i], 0x40000001);
        Hu3DModelPosSet((&duck->modelL)[i], lbl_1_data_118[i].x, lbl_1_data_118[i].y, lbl_1_data_118[i].z);
        Hu3DModelRotSet((&duck->modelL)[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelShadowSet((&duck->modelL)[i]);
    }
    lbl_1_bss_24[0] = Hu3DJointMotion(duck->modelL, HuDataSelHeapReadNum(lbl_1_data_13C[0], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[1] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[1], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[2] = Hu3DJointMotion(duck->modelL, HuDataSelHeapReadNum(lbl_1_data_13C[2], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[3] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[3], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[4] = Hu3DJointMotion(duck->modelL, HuDataSelHeapReadNum(lbl_1_data_13C[4], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[5] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[5], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[6] = Hu3DJointMotion(duck->modelL, HuDataSelHeapReadNum(lbl_1_data_13C[6], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[7] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[7], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[8] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[8], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[9] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[9], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[10] = Hu3DJointMotion(duck->modelL, HuDataSelHeapReadNum(lbl_1_data_13C[10], 0x10000000, HEAP_MODEL));
    lbl_1_bss_24[11] = Hu3DJointMotion(duck->modelR, HuDataSelHeapReadNum(lbl_1_data_13C[11], 0x10000000, HEAP_MODEL));
    fn_1_1340(0, 0, 0x40000001);
    fn_1_1340(1, 8, 0x40000001);
    duck->pos.x = lbl_1_data_130.x;
    duck->pos.y = lbl_1_data_130.y;
    duck->pos.z = lbl_1_data_130.z;
    duck->rot.x = duck->rot.y = duck->rot.z = 0.0f;
    duck->state = 1;
    duck->lastState = 1;
    duck->timer = 0;
    obj->objFunc = fn_1_EC0;
}

void fn_1_EC0(OMOBJ *obj)
{
    M563Duck *duck = obj->data;

    switch (duck->state) {
        case 0:
            fn_1_1340(0, 2, 0x40000001);
            fn_1_1340(1, 3, 0x40000001);
            duck->pos.z += 1.8333334f;
            Hu3DModelPosSet(duck->modelL, duck->pos.x - 50.0f, duck->pos.y, duck->pos.z);
            Hu3DModelPosSet(duck->modelR, 50.0f + duck->pos.x, duck->pos.y, duck->pos.z);
            break;
        case 1:
            fn_1_1340(0, 0, 0x40000001);
            fn_1_1340(1, 9, 0x40000001);
            break;
        case 2:
            // NONMATCHING: original passes a third arg (li r5,0) that fn_1_13F4 ignores; harmless.
            fn_1_13F4(1, 8);
            break;
        case 3:
            fn_1_1340(0, 0, 0x40000001);
            fn_1_1340(1, 9, 0);
            break;
        case 4:
            fn_1_1340(0, 0, 0x40000001);
            fn_1_1340(1, 1, 0x40000001);
            break;
        case 5:
            fn_1_1340(0, 0, 0x40000001);
            fn_1_1340(1, 1, 0x40000001);
            duck->timer++;
            if (duck->timer > 60) {
                duck->state = fn_1_12A4(obj);
                duck->timer = 0;
            }
            break;
        case 6:
            fn_1_1340(0, 4, 0);
            fn_1_1340(1, 5, 0);
            duck->timer++;
            if (duck->timer > 308) {
                duck->state = 5;
                duck->timer = 0;
            }
            break;
        case 7:
            fn_1_1340(0, 4, 0);
            fn_1_1340(1, 7, 0);
            duck->timer++;
            if (duck->timer > 308) {
                duck->state = 5;
                duck->timer = 0;
            }
            break;
        case 8:
            fn_1_1340(0, 6, 0);
            fn_1_1340(1, 7, 0);
            duck->timer++;
            if (duck->timer > 308) {
                duck->state = 5;
                duck->timer = 0;
            }
            break;
        case 9:
            fn_1_1340(0, 10, 0x40000001);
            fn_1_1340(1, 11, 0x40000001);
            break;
        case 10:
            fn_1_1340(0, 2, 0x40000001);
            fn_1_1340(1, 3, 0x40000001);
            duck->rot.y = duck->rot.y - 6.0f;
            Hu3DModelRotSet(duck->modelL, duck->rot.x, duck->rot.y, duck->rot.z);
            Hu3DModelRotSet(duck->modelR, duck->rot.x, 360.0f - duck->rot.y, duck->rot.z);
            break;
        case 11:
            fn_1_1340(0, 2, 0x40000001);
            fn_1_1340(1, 3, 0x40000001);
            duck->pos.z = duck->pos.z - 2.2916667f;
            Hu3DModelPosSet(duck->modelL, duck->pos.x - 50.0f, duck->pos.y, duck->pos.z);
            Hu3DModelPosSet(duck->modelR, 50.0f + duck->pos.x, duck->pos.y, duck->pos.z);
            break;
    }
}

s32 fn_1_12A4(OMOBJ *obj)
{
    s32 newState;
    M563Duck *duck;
    s32 rnd;

    duck = obj->data;
    do {
        rnd = frandmod(3);
        switch (rnd) {
            case 0:
                newState = 6;
                break;
            case 1:
                newState = 7;
                break;
            case 2:
                newState = 8;
                break;
        }
    } while (newState == duck->lastState);
    duck->lastState = newState;
    return newState;
}

void fn_1_1340(s32 side, s32 mot, u32 attr)
{
    M563Duck *duck = (*lbl_1_bss_11C[0])->data;

    if (duck->motNo[side] != mot) {
        duck->motNo[side] = mot;
        Hu3DMotionShiftSet((&duck->modelL)[side], lbl_1_bss_24[mot], 0.0f, 8.0f, attr);
    }
}

void fn_1_13F4(s32 side, s32 mot)
{
    M563Duck *duck = (*lbl_1_bss_11C[0])->data;

    if (duck->motNo[side] != mot) {
        duck->motNo[side] = mot;
        Hu3DMotionSet((&duck->modelL)[side], lbl_1_bss_24[mot]);
    }
}

void fn_1_1488(OMOBJ *obj)
{
    float indMtx[2][3] = { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };
    Vec posMin = { -500.0f, -10.0f, -350.0f };
    Vec posMax = { 500.0f, -10.0f, 800.0f };

    Hu3DWaterCreate(1, (void *)1, (void *)1, (void *)1, 1, &posMin, &posMax);
    Hu3DWaterTexScaleSet(1.5f, 3.0f, 1.5f);
    Hu3DWaterHiliteSet(0.3f);
    Hu3DWaterIndTexMtxSet(indMtx);
    lbl_1_bss_74 = 0.0f;
    obj->objFunc = fn_1_15AC;
}

void fn_1_15AC(OMOBJ *obj)
{
    lbl_1_bss_74 += 1.0f;
    Hu3DWaterTexPosSet(0.0005 * lbl_1_bss_74, 0.0f, 0.0f);
}

void fn_1_162C(OMOBJ *obj)
{
    lbl_1_bss_70 = 0;
    lbl_1_bss_68 = 0;
    lbl_1_bss_64 = 0;
    lbl_1_bss_60 = 0;
    lbl_1_bss_4C = 0;
    fn_1_79E8();
    lbl_1_bss_40[0] = fn_1_60D4(1, 10);
    lbl_1_bss_40[1] = fn_1_60D4(11, 20);
    lbl_1_bss_40[2] = fn_1_60D4(21, 28);
    obj->objFunc = fn_1_16FC;
}

void fn_1_16FC(OMOBJ *obj)
{
    u32 time;

    if (MgSeqModeGet() > 3 && MgSeqModeGet() <= 5) {
        time = MgSeqTimerValueGet();
        time /= 60;
        time = 30 - time;
        if (time != 0 && time < 11) {
            lbl_1_bss_70 = 0;
            lbl_1_bss_6C = 30;
        } else if (time > 10 && time < 21) {
            lbl_1_bss_70 = 1;
            lbl_1_bss_6C = 20;
        } else if (time > 20 && time < 30) {
            lbl_1_bss_70 = 2;
            lbl_1_bss_6C = 15;
        }
        lbl_1_bss_64++;
        if (lbl_1_bss_64 >= 90) {
            lbl_1_bss_64 = 0;
            lbl_1_bss_68++;
            if (lbl_1_bss_68 >= 4) {
                lbl_1_bss_68 = 0;
            }
        }
        lbl_1_bss_60++;
        if (lbl_1_bss_60 >= lbl_1_bss_6C) {
            lbl_1_bss_60 = 0;
            fn_1_3AC4();
        }
    }
}

void fn_1_18BC(OMOBJ *obj)
{
    COL_ATTRPARAM attrA;
    COL_ATTRPARAM attrB;
    MGACTOR_PARAM param;
    s16 colMdl[5];
    int i;

    lbl_1_bss_F8[0] = obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760005, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[1] = obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x76000A, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_F8[1], 0x40000001);
    lbl_1_bss_F8[2] = obj->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x76000B, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[3] = obj->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760006, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[4] = obj->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760007, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[5] = obj->mdlId[5] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760008, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[6] = obj->mdlId[6] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760009, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[7] = obj->mdlId[7] = colMdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x76000F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[8] = obj->mdlId[8] = colMdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760010, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[9] = obj->mdlId[9] = colMdl[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760011, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[10] = obj->mdlId[10] = colMdl[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760012, 0x10000000, HEAP_MODEL));
    lbl_1_bss_F8[11] = obj->mdlId[11] = colMdl[4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x760013, 0x10000000, HEAP_MODEL));
    Hu3DModelShadowMapSet(obj->mdlId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DModelAttrSet(obj->mdlId[2], 1);
    Hu3DModelAttrSet(obj->mdlId[4], 0);
    Hu3DMotionSpeedSet(lbl_1_bss_F8[4], 0.0f);
    Hu3DMotionClusterSpeedSet(lbl_1_bss_F8[4], 0, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[5], 0x40000001);
    Hu3DModelAttrSet(obj->mdlId[7], 1);
    Hu3DModelAttrSet(obj->mdlId[8], 1);
    Hu3DModelAttrSet(obj->mdlId[9], 1);
    Hu3DModelAttrSet(obj->mdlId[10], 1);
    Hu3DModelAttrSet(obj->mdlId[11], 1);
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    MgActorColMapInit(colMdl, 5, 9);
    attrA.speed = 0.7f;
    attrA.yDeviate = 1.0f;
    attrA.attr = 0;
    attrA.type = 1;
    attrA.maxDot = 1.0f;
    MgActorColAttrParamSet(&attrA, 2);
    attrB.speed = 1.0f;
    attrB.yDeviate = 0.0f;
    attrB.attr = 0;
    attrB.type = 1;
    attrB.maxDot = 1.0f;
    MgActorColAttrParamSet(&attrB, 4);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_14[i] = MgPlayerCreate(i, &param, 2, 1, 0x23, NULL);
        MgPlayerVibrateCreate(lbl_1_bss_14[i]);
        param.param++;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_14[i]->actor->pos.x = lbl_1_data_B8[i].x;
        lbl_1_bss_14[i]->actor->pos.y = lbl_1_data_B8[i].y;
        lbl_1_bss_14[i]->actor->pos.z = lbl_1_data_B8[i].z;
    }
    fn_1_5B14(0);
    for (i = 0; i < 4; i++) {
        Hu3DModelShadowSet(lbl_1_bss_14[i]->actor->mdlId);
        Hu3DModelLayerSet(lbl_1_bss_14[i]->actor->mdlId, 1);
    }
    obj->objFunc = NULL;
}

void fn_1_1E7C(OMOBJ *obj)
{
    M563Player *player;
    int i;

    player = obj->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->score = 0;
    player->oldVelY = 0.0f;
    player->velY = 0.0f;
    player->stkX = 0;
    player->stkY = 0;
    player->btnDown = 0;
    player->unkA8 = 0;
    player->btn = 0;
    player->waveTimer = 0;
    for (i = 0; i < 5; i++) {
        player->mot[i] = CharMotionCreate(player->charNo, lbl_1_data_34[i]);
    }
    player->motNo = 5;
    player->stepFx = 0;
    player->aiState = 2;
    player->dif = GwPlayerConf[player->no].dif;
    player->unk8C = 0;
    player->unkAC = 0;
    player->searchWait = 0;
    switch (player->dif) {
        case 0:
            player->searchRange = 50.0f;
            player->searchRange = 800.0f;
            player->searchWaitMax = fn_1_60D4(50, 60);
            break;
        case 1:
            player->searchRange = 250.0f;
            player->searchRange = 800.0f;
            player->searchWaitMax = fn_1_60D4(35, 45);
            break;
        case 2:
            player->searchRange = 550.0f;
            player->searchRange = 800.0f;
            player->searchWaitMax = fn_1_60D4(10, 25);
            break;
        case 3:
            player->searchRange = 800.0f;
            player->searchWaitMax = fn_1_60D4(1, 5);
            break;
    }
    OSReport("%d pdp->SearchWaitMax:%d\n", player->no, player->searchWaitMax);
    player->scoreWin = MgScoreWinCreate(0x60, 0x28);
    MgScoreWinTPLvlSet(player->scoreWin, 0.85f);
    MgScoreWinPosSet(player->scoreWin, lbl_1_data_2A4[player->no][0], lbl_1_data_2A4[player->no][1]);
    MgScoreWinDispSet(player->scoreWin, 0);
    player->espId = espEntry(lbl_1_data_0[player->charNo], 0, 0);
    espDispOff(player->espId);
    espDrawNoSet(player->espId, 0);
    espPosSet(player->espId, lbl_1_data_2A4[player->no][0] - 24.0f, lbl_1_data_2A4[player->no][1]);
    espAttrSet(player->espId, 1);
    player->scoreSpr = MgScoreCreate(0x960031, -1, 1);
    MgScoreValueSet(player->scoreSpr, player->score);
    MgScorePosSet(player->scoreSpr, 8.0f + lbl_1_data_2A4[player->no][0], lbl_1_data_2A4[player->no][1]);
    MgScoreMaxDigitSet(player->scoreSpr, 2);
    MgScoreDispOff(player->scoreSpr);
    obj->objFunc = fn_1_2244;
}

void fn_1_2244(OMOBJ *obj)
{
    Vec splash;
    M563Player *player;
    s32 jumping;
    u32 mode;

    player = obj->data;
    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_14[player->no]->motNo == 1 || lbl_1_bss_14[player->no]->motNo == 2) {
            jumping = 1;
        } else {
            jumping = 0;
        }
        player->groundAttr = lbl_1_bss_14[player->no]->actor->colGroundAttr;
        if (GwPlayerConf[player->no].type != 0) {
            player->stkX = 0;
            player->stkY = 0;
            player->btnDown = 0;
            if (player->unkA8 == 0) {
                player->btn = 0;
            }
            switch (player->aiState) {
                case 0:
                    if (fn_1_56C8(&player->pos, &player->target, &player->targetIdx, player->searchRange) != 0) {
                        player->aiState = 1;
                    } else {
                        player->aiState = 2;
                    }
                    break;
                case 1:
                    if (fn_1_2998(obj) != 0) {
                        player->aiState = 2;
                    } else if ((player->groundAttr & 0xBF80) != 0) {
                        if (player->unkAC == 0) {
                            player->btnDown |= 0x100;
                            player->btn |= 0x100;
                            player->unkAC = 1;
                        }
                    } else {
                        player->unkAC = 0;
                        player->unkA8 = 0;
                    }
                    if (player->unkAC != 0) {
                        if (player->unkA8 < 10) {
                            player->unkA8++;
                            player->btnDown |= 0x100;
                            player->btn |= 0x100;
                        } else {
                            player->unkAC = 0;
                        }
                    }
                    break;
                case 2:
                    player->searchWait++;
                    if (player->searchWait > player->searchWaitMax) {
                        player->aiState = 0;
                        player->searchWait = 0;
                    }
                    break;
            }
            MgPlayerPadSet(lbl_1_bss_14[player->no], player->stkX, player->stkY, player->btnDown, player->btn);
        }
        if (lbl_1_bss_14[player->no]->actor->velY == 0.0f) {
            player->oldGroundAttr = lbl_1_bss_14[player->no]->actor->colGroundAttr;
        } else {
            player->unk28 = 0;
            player->unk24 = 0;
        }
        player->oldVelY = player->velY;
        player->velY = lbl_1_bss_14[player->no]->actor->velY;
        if (player->oldVelY == 0.0f && player->velY > player->oldVelY && (player->oldGroundAttr & 2) != 0) {
            fn_1_4BEC(player->pos.x, -10.0f, player->pos.z);
            splash.x = player->pos.x;
            splash.y = 5.0f + player->pos.y;
            splash.z = player->pos.z;
            Hu3DWaterWaveCreate(&splash, 100.0f, 300.0f);
        }
        if (lbl_1_bss_14[player->no]->actor->velY == 0.0f && (player->oldGroundAttr & 2) != 0 && player->unk28 == 0) {
            fn_1_4BEC(player->pos.x, -10.0f, player->pos.z);
            splash.x = player->pos.x;
            splash.y = 5.0f + player->pos.y;
            splash.z = player->pos.z;
            Hu3DWaterWaveCreate(&splash, 100.0f, 300.0f);
            player->unk28 = 1;
        }
        if (player->oldGroundAttr == 2) {
            CharModelFxFlagSet(player->charNo, 0);
            CharModelFxFlagSet(player->charNo, 0);
            fn_1_6038(lbl_1_bss_124[player->no], 3);
            if (jumping != 0) {
                player->waveTimer++;
                if (player->waveTimer > 30) {
                    splash.x = player->pos.x;
                    splash.y = 5.0f + player->pos.y;
                    splash.z = player->pos.z;
                    Hu3DWaterWaveCreate(&splash, 100.0f, 300.0f);
                    player->waveTimer = 0;
                }
            } else {
                player->waveTimer = 0;
            }
        } else {
            player->waveTimer = 0;
            CharModelFxFlagSet(player->charNo, 1);
            CharModelFxFlagSet(player->charNo, 1);
            fn_1_6038(lbl_1_bss_124[player->no], 0);
        }
    }
    mode = MgSeqModeGet();
    if (mode == 5 || mode == 6 || mode == 7 || mode == 8) {
        MgScoreWinDispSet(player->scoreWin, 1);
        espDispOn(player->espId);
        if (player->score <= 99) {
            MgScoreDispOn(player->scoreSpr);
            MgScoreValueSet(player->scoreSpr, player->score);
        }
    }
    player->pos.x = lbl_1_bss_14[player->no]->actor->pos.x;
    player->pos.y = lbl_1_bss_14[player->no]->actor->pos.y;
    player->pos.z = lbl_1_bss_14[player->no]->actor->pos.z;
    player->rot.x = 0.0f;
    player->rot.y = lbl_1_bss_14[player->no]->actor->rotY;
    player->rot.z = 0.0f;
    if (MgSeqModeGet() == 5) {
        CharModelVoicePanSet(player->charNo, M563PanInline(&player->pos, 48, 80));
        CharModelVoiceVolSet(player->charNo, M563VolInline(&player->pos, 96, 127));
    }
}

s32 fn_1_2998(OMOBJ *obj)
{
    float limit = 1600.001f;
    Vec dir;
    Vec move;
    M563Player *player = obj->data;

    if (lbl_1_bss_134[player->targetIdx] == NULL) {
        return 1;
    }
    PSVECSubtract(&player->target, &player->pos, &dir);
    dir.y = 0.0f;
    if (PSVECSquareMag(&dir) < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    move.x = dir.x;
    move.y = dir.z;
    player->stkX = (s8)(56.0f * move.x);
    player->stkY = (s8)(56.0f * -move.y);
    return 0;
}

void fn_1_2AC0(OMOBJ *obj)
{
    Vec pos;
    M563Player *player = obj->data;

    fn_1_7818(&pos.x, &pos.y, &pos.z, fn_1_2B28(&player->pos));
    player->target.x = pos.x;
    player->target.y = pos.y;
    player->target.z = pos.z;
}

s32 fn_1_2B28(Vec *pos)
{
    if (pos->x < 0.0f) {
        if (pos->z < 0.0f) {
            return 0;
        }
        return 2;
    }
    if (pos->z < 0.0f) {
        return 1;
    }
    return 3;
}

void fn_1_2B90(s16 mode, s16 frameNo)
{
    int i;
    int j;
    M563Player *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_124[i]->data;
        for (j = 0; j < 5; j++) {
            player->mot[j] = CharMotionCreate(lbl_1_bss_14[player->no]->charNo, lbl_1_data_34[j]);
        }
    }
    if (WipeCheckEnd() == 0) {
        MgActorExec();
        MgSeqModeNext();
    }
}

void fn_1_2C5C(s16 mode, s16 frameNo)
{
    M563Duck *duck;
    int i;

    duck = (*lbl_1_bss_11C[0])->data;
    HuAudFXPlay(0x8D3);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    Hu3DMotionSpeedSet(lbl_1_bss_F8[4], 1.0f);
    Hu3DMotionClusterSpeedSet(lbl_1_bss_F8[4], 0, 1.0f);
    HuAudFXPlay(0x8CB);
    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
    }
    Hu3DMotionSpeedSet(lbl_1_bss_F8[4], 0.0f);
    Hu3DMotionClusterSpeedSet(lbl_1_bss_F8[4], 0, 0.0f);
    duck->state = 0;
    HuAudFXPlay(0x8CC);
    for (i = 0; i < 150; i++) {
        HuPrcVSleep();
    }
    duck->state = 3;
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
    }
    duck->state = 2;
    HuPrcVSleep();
    Hu3DModelHookObjReset(duck->modelR, "itemhook_r");
    Hu3DModelAttrSet(duck->modelC, 1);
    Hu3DModelAttrReset(duck->modelD, 1);
    Hu3DModelAttrReset(duck->modelD, 0x40000002);
    Hu3DMotionTimeSet(duck->modelD, 0.0f);
    Hu3DMotionSpeedSet(duck->modelD, 1.0f);
    for (i = 0; i < 130; i++) {
        if (i == 45) {
            HuAudFXPlay(0x8CD);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrSet(duck->modelD, 1);
    duck->state = 4;
    omCameraViewMoveSimple(&lbl_1_data_80, 90);
    for (i = 0; i < 90; i++) {
        HuPrcVSleep();
    }
    Hu3DCameraPosGet(1, &lbl_1_bss_B4, &lbl_1_bss_A8, &lbl_1_bss_9C);
    fn_1_6280();
    HuAudFXPlay(0x8CF);
    lbl_1_bss_2B4[0] = HuAudSStreamPlay(0x35);
    MgSeqModeNext();
}

void fn_1_2EB0(s16 mode, s16 frameNo)
{
    M563Duck *duck;
    u32 time;

    fn_1_3A74();
    fn_1_3A78();
    if (MgSeqFrameNoGet() == 0) {
        duck = (*lbl_1_bss_11C[0])->data;
        duck->state = 5;
    }
    time = MgSeqTimerValueGet();
    if (time == 0) {
        fn_1_5B14(0);
    } else {
        fn_1_5B14(1);
    }
    MgActorExec();
}

void fn_1_2F34(s16 mode, s16 frameNo)
{
    s32 zero = 0;
    M563Player *player;
    M563Duck *duck;
    int i;

    fn_1_3A78();
    if (MgSeqFrameNoGet() == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_2B4[0], 100);
        fn_1_5B14(0);
        duck = (*lbl_1_bss_11C[0])->data;
        duck->state = 4;
        lbl_1_bss_3C = fn_1_5D40();
        lbl_1_bss_110[0] = omAddObjEx(lbl_1_bss_3B0, 0x64, 0, 0, -1, fn_1_60B4);
    }
    if (MgSeqFrameNoGet() > 300) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_124[i]->data;
            Hu3DModelAttrReset(lbl_1_bss_14[i]->actor->mdlId, 1);
        }
        MgSeqModeNext();
    }
}

void fn_1_305C(s16 mode, s16 frameNo)
{
    M563Duck *duck;
    int i;
    M563Player *player;
    int k;

    duck = (*lbl_1_bss_11C[0])->data;
    if (_CheckFlag(0x30002) != 0) {
        if (MgSeqFrameNoGet() == 30) {
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_124[i]->data;
                GWMgScoreSet(player->no, player->score);
                OSReport("%d POINT:%d\n", player->no, player->score);
            }
            MgSeqModeSet(9);
        }
    } else {
        fn_1_3A78();
        if (MgSeqFrameNoGet() == 30) {
            WipeCreate(2, 6, 30);
            WipeColorSet(0xFF, 0xFF, 0xFF);
            do {
                HuPrcVSleep();
            } while (WipeCheckEnd() != 0);
            omDelObjEx(lbl_1_bss_3B0, lbl_1_bss_110[0]);
            omCameraViewSet(&lbl_1_data_9C);
            if (lbl_1_bss_3C != 0) {
                Hu3DModelAttrSet(lbl_1_bss_F8[1], 1);
                Hu3DModelAttrReset(lbl_1_bss_F8[2], 1);
            } else {
                Hu3DModelAttrReset(lbl_1_bss_F8[1], 1);
                Hu3DModelAttrSet(lbl_1_bss_F8[2], 1);
            }
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_124[i]->data;
                player->pos.x = lbl_1_data_E8[i].x;
                player->pos.y = lbl_1_data_E8[i].y;
                player->pos.z = lbl_1_data_E8[i].z;
                Hu3DModelPosSet(lbl_1_bss_14[i]->actor->mdlId, lbl_1_data_E8[i].x, lbl_1_data_E8[i].y - 75.0f, lbl_1_data_E8[i].z);
                Hu3DModelRotSet(lbl_1_bss_14[i]->actor->mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(lbl_1_bss_14[i]->actor->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(lbl_1_bss_14[i]->actor->mdlId, 1);
                fn_1_5F14(lbl_1_bss_124[player->no], 0, 0.0f, 0x40000001);
                lbl_1_bss_C0[i].x = lbl_1_data_E8[i].x;
                lbl_1_bss_C0[i].y = 135.0f + (800.0f + lbl_1_data_E8[i].y);
                lbl_1_bss_C0[i].z = lbl_1_data_E8[i].z;
                if (lbl_1_bss_50[player->no] != -1) {
                    Hu3DModelAttrReset(lbl_1_bss_F0[player->no], 1);
                }
            }
            WipeCreate(1, 5, 30);
            do {
                HuPrcVSleep();
            } while (WipeCheckEnd() != 0);
            if (lbl_1_bss_3C == 0) {
                lbl_1_bss_4 = 1;
                for (k = 0; k < 30; k++) {
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_C0[i].y -= 17.64151f;
                        Hu3DModelPosSet(lbl_1_bss_F0[i], lbl_1_bss_C0[i].x, lbl_1_bss_C0[i].y, lbl_1_bss_C0[i].z);
                    }
                    HuPrcVSleep();
                }
            }
            MgSeqModeNext();
        }
    }
}

void fn_1_359C(s16 mode, s16 frameNo)
{
    M563Duck *duck;
    M563Player *player;
    OMOBJ *obj;
    char *hook;
    int i;

    obj = *lbl_1_bss_11C[0];
    duck = obj->data;
    fn_1_3A78();
    if (lbl_1_bss_3C == 0) {
        if (MgSeqFrameNoGet() == 0) {
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_124[i]->data;
                if (lbl_1_bss_50[player->no] == -1) {
                    fn_1_5F14(lbl_1_bss_124[player->no], 2, 8.0f, 0);
                } else {
                    fn_1_5F14(lbl_1_bss_124[player->no], 1, 8.0f, 0);
                    CharFXPlayPan(player->charNo, 0x1FA, M563PanInline(&player->pos, 48, 80));
                    GWMgCoinBonusAdd(player->no, 10);
                    duck->state = 9;
                }
            }
        }
        if (MgSeqFrameNoGet() == 23) {
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_124[i]->data;
                if (lbl_1_bss_50[player->no] != -1) {
                    hook = CharModelItemHookGet(lbl_1_bss_14[player->no]->charNo, 2, 0);
                    OSReport("FLO:%d\n", player->no, hook);
                    Hu3DModelPosSet(lbl_1_bss_F0[i], 0.0f, 0.0f, 0.0f);
                    Hu3DModelHookSet(lbl_1_bss_14[player->no]->actor->mdlId, hook, lbl_1_bss_F0[player->no]);
                }
            }
        }
        if (MgSeqFrameNoGet() < 23) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_C0[i].y -= 15.094339f;
                Hu3DModelPosSet(lbl_1_bss_F0[i], lbl_1_bss_C0[i].x, lbl_1_bss_C0[i].y, lbl_1_bss_C0[i].z);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_124[i]->data;
            fn_1_5F14(lbl_1_bss_124[player->no], 2, 8.0f, 0);
            CharFXPlay(player->charNo, 0x200);
        }
        duck->state = 10;
        for (i = 0; i < 30; i++) {
            HuPrcVSleep();
        }
        duck->state = 11;
        for (i = 0; i < 30; i++) {
            HuPrcVSleep();
        }
        Hu3DModelAttrSet(lbl_1_bss_F8[4], 0x40000004);
        Hu3DModelClusterAttrSet(lbl_1_bss_F8[4], 0, 0xC0000004);
        Hu3DMotionSpeedSet(lbl_1_bss_F8[4], 1.2f);
        Hu3DMotionClusterSpeedSet(lbl_1_bss_F8[4], 0, 1.2f);
        for (i = 0; i < 160; i++) {
            if (i == 80) {
                HuAudFXPlay(0x8D2);
            }
            HuPrcVSleep();
        }
        MgSeqModeNext();
    }
}

void fn_1_3A74(void)
{
}

void fn_1_3A78(void)
{
    M563Player *pdp[4];
    int i;

    for (i = 0; i < 4; i++) {
        pdp[i] = lbl_1_bss_124[i]->data;
    }
}

void fn_1_3AC4(void)
{
    Vec spawn;
    Vec dest;
    s32 idx;
    s32 isBonus;
    OMOBJ *obj;
    M563Item *item;
    float frames;

    if (lbl_1_bss_98 <= 29) {
        do {
            do {
                isBonus = fn_1_767C(&spawn.x, &spawn.y, &spawn.z, lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68], &idx);
            } while (spawn.x == 0.0f && spawn.z == 0.0f);
        } while (fn_1_79A8(lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68], idx) != 0);
        fn_1_79C8(lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68], idx, 1);
        dest.x = lbl_1_data_244[lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68]].x;
        dest.y = lbl_1_data_244[lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68]].y;
        dest.z = lbl_1_data_244[lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68]].z;
        if (spawn.x != 0.0f || spawn.z != 0.0f) {
            lbl_1_bss_98++;
            obj = omAddObjEx(lbl_1_bss_3B0, 0x65, 1, 0, 1, fn_1_41B0);
            obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x68, 0x10000000);
            obj->work[0] = fn_1_3EF0();
            item = obj->data;
            item->spawn.x = spawn.x;
            item->spawn.y = spawn.y;
            item->spawn.z = spawn.z;
            item->side = lbl_1_bss_70;
            item->idxA = lbl_1_data_274[lbl_1_bss_70][lbl_1_bss_68];
            item->idxB = idx;
            item->phase = 0.0f;
            item->state = 1;
            item->active = 0;
            item->rot.x = item->rot.y = item->rot.z = 0.0f;
            item->pos.x = dest.x;
            item->pos.y = dest.y;
            item->pos.z = dest.z;
            item->dest.x = spawn.x;
            item->dest.y = spawn.y;
            item->dest.z = spawn.z;
            item->isBonus = isBonus;
            frames = 90.0f + (0.23529413f * (frand() & 0xFF));
            item->vel.x = (item->dest.x - item->pos.x) / frames;
            item->vel.y = (item->dest.y - item->pos.y) / frames;
            item->vel.z = (item->dest.z - item->pos.z) / frames;
        }
    }
}

s32 fn_1_3EF0(void)
{
    u32 time;
    s32 ret;

    ret = 0;
    time = 30 - ((u32)MgSeqTimerValueGet() / 60);
    if (time != 0 && time < 11) {
        if (time == lbl_1_bss_40[0] && lbl_1_bss_4C == 0) {
            ret = 1;
            lbl_1_bss_4C++;
        } else {
            ret = 0;
        }
    } else if (time > 10 && time < 21) {
        if (time == lbl_1_bss_40[1] && lbl_1_bss_4C == 1) {
            ret = 1;
            lbl_1_bss_4C++;
        } else {
            ret = 0;
        }
    } else if (time > 20 && time < 28) {
        if (time == lbl_1_bss_40[2] && lbl_1_bss_4C == 2) {
            ret = 1;
            lbl_1_bss_4C++;
        } else {
            ret = 0;
        }
    }
    return ret;
}

void fn_1_4068(OMOBJ *obj)
{
    M563Item *item;
    int i;

    item = obj->data;
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelKill(*obj->mdlId);
    lbl_1_bss_98--;
    for (i = 0; i < 30;) {
        if (obj == lbl_1_bss_134[i]) {
            lbl_1_bss_134[i] = NULL;
            break;
        }
        i++;
    }
    fn_1_79C8(item->idxA, item->idxB, 0);
    omDelObjEx(lbl_1_bss_3B0, obj);
}

void fn_1_414C(float *a, float *b, float c, float d, float e, float f)
{
    *a = fn_1_473C(c, e);
    *b = fn_1_473C(d, f);
}

void fn_1_41B0(OMOBJ *obj)
{
    M563Item *item;
    int i;

    item = obj->data;
    if (obj->work[0] == 0) {
        *obj->mdlId = Hu3DModelLink(lbl_1_bss_90);
        item->value = 1;
    } else {
        *obj->mdlId = Hu3DModelLink(lbl_1_bss_84);
        item->value = 3;
    }
    Hu3DModelShadowSet(*obj->mdlId);
    Hu3DModelLayerSet(*obj->mdlId, 2);
    omSetTra(obj, item->pos.x, item->pos.y, item->pos.z);
    omSetRot(obj, item->rot.x, item->rot.y, item->rot.z);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 30;) {
        // NONMATCHING: original materialises NULL in a register (li r5,0; cmplw) instead of cmplwi; same compare.
        if (lbl_1_bss_134[i] == NULL) {
            lbl_1_bss_134[i] = obj;
            item->slot = i;
            break;
        }
        i++;
    }
    Hu3DModelAttrReset(*obj->mdlId, 0x40000002);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    obj->objFunc = fn_1_4334;
}

void fn_1_4334(OMOBJ *obj)
{
    Vec splash;
    M563Item *item;
    M563Player *player;
    int i;
    int j;

    item = obj->data;
    if (MgSeqModeGet() >= 6 && MgSeqFrameNoGet() == 0) {
        item->timer = 60;
        item->state = 2;
    }
    switch (item->state) {
        case 1:
            item->pos.x = item->pos.x + item->vel.x;
            item->pos.y = item->pos.y + item->vel.y;
            item->pos.z = item->pos.z + item->vel.z;
            item->rot.y += 10.0f;
            if (item->pos.y < item->dest.y) {
                item->pos.y = item->dest.y;
                item->state = 0;
                item->timer = 120;
                if (item->isBonus != 0) {
                    splash.x = item->pos.x;
                    splash.y = 5.0f + item->pos.y;
                    splash.z = item->pos.z;
                    Hu3DWaterWaveCreate(&splash, 100.0f, 300.0f);
                }
            }
            break;
        case 0:
            item->timer--;
            if (item->timer < 0) {
                item->timer = 120;
                item->state = 2;
            }
            break;
        case 2:
            item->timer--;
            if (item->timer < 0) {
                item->timer = 0;
                item->state = 3;
                return;
            }
            if ((MgSeqFrameNoGet() & 1) != 0) {
                Hu3DModelAttrSet(*obj->mdlId, 1);
            } else {
                Hu3DModelAttrReset(*obj->mdlId, 1);
            }
            break;
        case 3: {
            M563Item *it = obj->data;
            Hu3DModelAttrSet(*obj->mdlId, 1);
            Hu3DModelKill(*obj->mdlId);
            lbl_1_bss_98--;
            for (i = 0; i < 30;) {
                if (obj == lbl_1_bss_134[i]) {
                    lbl_1_bss_134[i] = NULL;
                    break;
                }
                i++;
            }
            fn_1_79C8(it->idxA, it->idxB, 0);
            omDelObjEx(lbl_1_bss_3B0, obj);
            return;
        }
    }
    if (item->state == 0 || item->state == 2) {
        item->active = 1;
    }
    if (MgSeqModeGet() == 5) {
        for (j = 0; j < 4; j++) {
            player = lbl_1_bss_124[j]->data;
            if (fn_1_49F4(&item->pos, &player->pos, 40.0f, 50.0f) != 0) {
                player->score += item->value;
                item->state = 3;
                fn_1_4F2C(item->pos.x, item->pos.y, item->pos.z, item->value);
                omVibrate(player->no, 12, 6, 6);
                return;
            }
        }
    }
    if ((item->state == 0 || item->state == 2) && item->isBonus != 0) {
        item->pos.x = item->pos.x + 0.3f * sin(item->phase * 3.141592653589793 / 180.0);
        item->phase += 2.0f;
    }
    omSetTra(obj, item->pos.x, item->pos.y, item->pos.z);
    omSetRot(obj, item->rot.x, item->rot.y, item->rot.z);
}

float fn_1_473C(float a, float b)
{
    float result;

    if (b == a) {
        result = b;
    }
    if (a < 0.0f) {
        a = fabs(a);
        result = a + (b - (0.003921569f * a * (frand() & 0xFF)));
        result = -result;
    } else if (a == 0.0f) {
        result = 0.003921569f * b * (frand() & 0xFF);
    }
    return result;
}

float fn_1_4868(float a, float b)
{
    float result;
    float fa;
    float fb;

    if (a < 0.0f && b < 0.0f) {
        fa = fabs(a);
        fb = fabs(b);
        result = fb + (fa - (0.003921569f * fb * (frand() & 0xFF)));
    } else if (a >= 0.0f && b >= 0.0f) {
        result = a + (b - (0.003921569f * a * (frand() & 0xFF)));
    }
    return result;
}

s32 fn_1_49F4(Vec *a, Vec *b, float ra, float rb)
{
    float dx;
    float dy;
    float dz;
    float sum;
    float dist;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    sum = ra + rb;
    if (sum > dist) {
        return 1;
    }
    return 0;
}

void fn_1_4BEC(float x, float y, float z)
{
    OMOBJ *obj;
    Vec *data;

    if (lbl_1_bss_80 <= 9) {
        lbl_1_bss_80++;
        obj = omAddObjEx(lbl_1_bss_3B0, 0x68, 1, 0, 4, fn_1_4D2C);
        obj->work[0] = 0;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xC, 0x10000000);
        data = obj->data;
        data->x = x;
        data->y = y;
        data->z = z;
    }
}

void fn_1_4CB8(OMOBJ *obj)
{
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelKill(*obj->mdlId);
    lbl_1_bss_80--;
    omDelObjEx(lbl_1_bss_3B0, obj);
}

void fn_1_4D2C(OMOBJ *obj)
{
    Vec *pos = obj->data;

    *obj->mdlId = Hu3DModelLink(lbl_1_bss_7C);
    Hu3DModelLayerSet(*obj->mdlId, 2);
    omSetTra(obj, pos->x, pos->y, pos->z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    Hu3DMotionTimeSet(*obj->mdlId, 0.0f);
    Hu3DMotionSpeedSet(*obj->mdlId, 1.0f);
    Hu3DModelAttrSet(*obj->mdlId, 0);
    obj->objFunc = fn_1_4E54;
}

void fn_1_4E54(OMOBJ *obj)
{
    Vec *pos = obj->data;

    if (Hu3DMotionEndCheck(*obj->mdlId) != 0) {
        Hu3DModelAttrSet(*obj->mdlId, 1);
        Hu3DModelKill(*obj->mdlId);
        lbl_1_bss_80--;
        omDelObjEx(lbl_1_bss_3B0, obj);
        return;
    }
    omSetTra(obj, pos->x, pos->y, pos->z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
}

void fn_1_4F2C(float x, float y, float z, s32 type)
{
    OMOBJ *obj;
    M563Fx *data;

    if (lbl_1_bss_80 <= 29) {
        lbl_1_bss_94++;
        obj = omAddObjEx(lbl_1_bss_3B0, 0x65, 1, 0, 2, fn_1_5078);
        obj->work[0] = 0;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x10, 0x10000000);
        data = obj->data;
        data->pos.x = x;
        data->pos.y = y;
        data->pos.z = z;
        data->type = type;
    }
}

void fn_1_5004(OMOBJ *obj)
{
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelKill(*obj->mdlId);
    lbl_1_bss_94--;
    omDelObjEx(lbl_1_bss_3B0, obj);
}

void fn_1_5078(OMOBJ *obj)
{
    M563Fx *fx;

    fx = obj->data;
    if (fx->type == 1) {
        *obj->mdlId = Hu3DModelLink(lbl_1_bss_8C);
        HuAudFXPlayVolPan(0x8D0, M563VolInline(&fx->pos, 96, 127), M563PanInline(&fx->pos, 48, 80));
    } else {
        *obj->mdlId = Hu3DModelLink(lbl_1_bss_88);
        HuAudFXPlayVolPan(0x8D1, M563VolInline(&fx->pos, 96, 127), M563PanInline(&fx->pos, 48, 80));
    }
    Hu3DModelLayerSet(*obj->mdlId, 2);
    omSetTra(obj, fx->pos.x, fx->pos.y, fx->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    Hu3DMotionTimeSet(*obj->mdlId, 0.0f);
    Hu3DMotionSpeedSet(*obj->mdlId, 1.0f);
    Hu3DModelAttrSet(*obj->mdlId, 0);
    obj->objFunc = fn_1_534C;
}

void fn_1_534C(OMOBJ *obj)
{
    M563Fx *fx = obj->data;

    if (Hu3DMotionEndCheck(*obj->mdlId) != 0) {
        Hu3DModelAttrSet(*obj->mdlId, 1);
        Hu3DModelKill(*obj->mdlId);
        lbl_1_bss_94--;
        omDelObjEx(lbl_1_bss_3B0, obj);
        return;
    }
    omSetTra(obj, fx->pos.x, fx->pos.y, fx->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
}

s32 fn_1_5424(Vec *src, Vec *out, float range)
{
    float dist;
    float minDist;
    Vec best;
    M563Item *item;
    int i;

    minDist = 1000000.0f;
    for (i = 0; i < 30; i++) {
        if (lbl_1_bss_134[i] != NULL) {
            item = lbl_1_bss_134[i]->data;
            dist = fn_1_6110(src->x, src->z, item->pos.x, item->pos.z);
            if (dist < range && item->active != 0 && fn_1_5A7C(&item->pos) != 0 && minDist > dist) {
                best.x = item->pos.x;
                best.y = item->pos.y;
                best.z = item->pos.z;
            }
        }
    }
    if (minDist != 1000000.0f) {
        out->x = best.x;
        out->y = best.y;
        out->z = best.z;
        return 1;
    }
    return 0;
}

s32 fn_1_557C(Vec *src, Vec *out)
{
    float dist;
    float minDist;
    Vec best;
    M563Item *item;
    int i;

    minDist = 1000000.0f;
    for (i = 0; i < 30; i++) {
        if (lbl_1_bss_134[i] != NULL) {
            item = lbl_1_bss_134[i]->data;
            if (item->active != 0 && fn_1_5A7C(&item->pos) != 0) {
                dist = fn_1_6110(src->x, src->z, item->pos.x, item->pos.z);
                if (minDist > dist) {
                    best.x = item->pos.x;
                    best.y = item->pos.y;
                    best.z = item->pos.z;
                    minDist = dist;
                }
            }
        }
    }
    if (minDist != 1000000.0f) {
        out->x = best.x;
        out->y = best.y;
        out->z = best.z;
        return 1;
    }
    return 0;
}

s32 fn_1_56C8(Vec *src, Vec *out, s32 *outIdx, float range)
{
    float dist;
    float minDist;
    Vec best;
    M563Item *item;
    int found;
    int i;

    minDist = 1000000.0f;
    found = -1;
    for (i = 0; i < 30; i++) {
        if (lbl_1_bss_134[i] != NULL) {
            item = lbl_1_bss_134[i]->data;
            if (item->active != 0 && fn_1_5A7C(&item->pos) != 0) {
                dist = fn_1_6110(src->x, src->z, item->pos.x, item->pos.z);
                if (minDist > dist) {
                    best.x = item->pos.x;
                    best.y = item->pos.y;
                    best.z = item->pos.z;
                    found = i;
                    minDist = dist;
                }
            }
        }
    }
    if (minDist != 1000000.0f) {
        out->x = best.x;
        out->y = best.y;
        out->z = best.z;
        *outIdx = found;
        return 1;
    }
    return 0;
}

s32 fn_1_5814(Vec *src, Vec *out, s32 *outA, s32 *outB, float range)
{
    float dist;
    float minDist;
    Vec best;
    M563Item *item;
    s32 a;
    s32 b;
    int i;

    minDist = 1000000.0f;
    for (i = 0; i < 30; i++) {
        if (lbl_1_bss_134[i] != NULL) {
            item = lbl_1_bss_134[i]->data;
            dist = fn_1_6110(src->x, src->z, item->pos.x, item->pos.z);
            if (dist < range && item->active != 0 && fn_1_5A7C(&item->pos) != 0 && minDist > dist) {
                best.x = item->pos.x;
                best.y = item->pos.y;
                best.z = item->pos.z;
                a = item->idxA;
                b = item->idxB;
            }
        }
    }
    if (minDist != 1000000.0f) {
        out->x = best.x;
        out->y = best.y;
        out->z = best.z;
        *outA = a;
        *outB = b;
        return 1;
    }
    return 0;
}

s32 fn_1_5974(Vec *src, Vec *out, float range)
{
    M563Item *item;
    int i;
    float dist;

    for (i = 0; i < 30; i++) {
        if (lbl_1_bss_134[i] != NULL) {
            item = lbl_1_bss_134[i]->data;
            dist = fn_1_6110(src->x, src->z, item->pos.x, item->pos.z);
            if (dist < range && item->active != 0 && fn_1_5A7C(&item->pos) != 0) {
                out->x = item->pos.x;
                out->y = item->pos.y;
                out->z = item->pos.z;
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_1_5A7C(Vec *pos)
{
    Vec min = { -650.0f, 240.0f, -450.0f };
    Vec max = { 650.0f, 240.0f, 700.0f };

    if (pos->x > min.x && pos->z > min.z && pos->x < max.x && pos->z < max.z) {
        return 1;
    }
    return 0;
}

void fn_1_5B14(s32 enable)
{
    int i;
    M563Player *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_124[i]->data;
        if (enable != 0) {
            MgPlayerAttrReset(lbl_1_bss_14[player->no], 1);
        } else {
            MgPlayerAttrSet(lbl_1_bss_14[player->no], 1);
        }
    }
}

void fn_1_5BC0(void)
{
    float delta;
    float newRot;
    float rot;
    float out;
    M563Player *player;
    int i;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_124[i]->data;
        rot = player->rot.y;
        // NONMATCHING: original emits fsubs (0.0f - rot); we get fneg. Differs only in the sign of a zero
        // result, which the following (0.0f > delta) test and rot + delta * 0.5f absorb: harmless.
        delta = fmod(0.0f - rot, 360.0);
        if (0.0f > delta) {
            delta += 360.0f;
        }
        if (180.0f < delta) {
            delta -= 360.0f;
        }
        newRot = fmod(rot + delta * 0.5f, 360.0);
        if (0.0f > newRot) {
            newRot += 360.0f;
        }
        out = newRot;
        player->rot.y = out;
        lbl_1_bss_14[player->no]->actor->rotY = player->rot.y;
    }
}

s32 fn_1_5D40(void)
{
    s32 scores[4];
    int i;
    s32 best;
    M563Player *player;
    s32 tie;
    s32 count;

    best = 0;
    tie = 0;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_124[i]->data;
        scores[i] = player->score;
        if (scores[i] > best) {
            best = scores[i];
        }
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_124[i]->data;
        if (best == scores[i]) {
            lbl_1_bss_50[i] = player->charNo;
        } else {
            lbl_1_bss_50[i] = -1;
        }
    }
    for (i = 0, count = 0; i < 4; i++) {
        if (best == scores[i]) {
            count++;
        }
    }
    if (count >= 2) {
        if (best < 10) {
            tie = 1;
        } else {
            tie = 0;
        }
    }
    if (tie != 0) {
        lbl_1_bss_50[0] = lbl_1_bss_50[1] = lbl_1_bss_50[2] = lbl_1_bss_50[3] = -1;
    }
    MgSeqWinnerSet(lbl_1_bss_50[0], lbl_1_bss_50[1], lbl_1_bss_50[2], lbl_1_bss_50[3]);
    return tie;
}

void fn_1_5F14(OMOBJ *obj, s32 mot, float shift, u32 attr)
{
    M563Player *player = obj->data;

    if (player->motNo != mot) {
        player->motNo = mot;
        if (shift > 0.0f) {
            CharMotionShiftSet(lbl_1_bss_14[player->no]->charNo, player->mot[mot], 0.0f, shift, attr);
            return;
        }
        CharMotionSet(lbl_1_bss_14[player->no]->charNo, player->mot[mot]);
        Hu3DModelAttrSet(lbl_1_bss_14[player->no]->actor->mdlId, attr);
    }
}

void fn_1_6038(OMOBJ *obj, s16 stepFx)
{
    M563Player *player = obj->data;

    if (player->stepFx != stepFx) {
        player->stepFx = stepFx;
        CharModelStepFxSet(lbl_1_bss_14[player->no]->charNo, stepFx);
    }
}

void fn_1_60B4(OMOBJ *obj)
{
    MgActorExec();
}

s32 fn_1_60D4(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

float fn_1_6110(float x1, float z1, float x2, float z2)
{
    float dx;
    float dz;
    float result;

    dx = x1 - x2;
    dz = z1 - z2;
    result = sqrtf(dx * dx + dz * dz);
    return result;
}

void fn_1_6280(void)
{
    Vec spawn;
    Vec dest;
    float sign;
    s32 isBonus;
    s32 col;
    s32 idx;
    OMOBJ *obj;
    M563Item *item;
    float frames;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            idx = lbl_1_data_1D4.type[i][j];
            switch (i) {
                case 0:
                    col = 0;
                    sign = 1.0f;
                    break;
                case 1:
                    col = 1;
                    sign = 1.0f;
                    break;
                case 2:
                    col = 0;
                    sign = -1.0f;
                    break;
                case 3:
                    col = 1;
                    sign = -1.0f;
                    break;
            }
            spawn.x = sign * lbl_1_data_358[col][idx].x;
            isBonus = (lbl_1_data_358[col][idx].y == 75.0f) ? 1 : 0;
            spawn.y = lbl_1_data_358[col][idx].y - 75.0f;
            spawn.z = lbl_1_data_358[col][idx].z;
            fn_1_79C8(i, idx, 1);
            dest.x = lbl_1_data_244[i].x;
            dest.y = lbl_1_data_244[i].y;
            dest.z = lbl_1_data_244[i].z;
            lbl_1_bss_98++;
            obj = omAddObjEx(lbl_1_bss_3B0, 0x65, 1, 0, 1, fn_1_41B0);
            obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x68, 0x10000000);
            obj->work[0] = 0;
            item = obj->data;
            item->spawn.x = spawn.x;
            item->spawn.y = spawn.y;
            item->spawn.z = spawn.z;
            item->side = 0;
            item->idxA = i;
            item->idxB = idx;
            item->phase = 0.0f;
            item->state = 1;
            item->active = 0;
            item->rot.x = item->rot.y = item->rot.z = 0.0f;
            item->pos.x = dest.x;
            item->pos.y = dest.y;
            item->pos.z = dest.z;
            item->dest.x = spawn.x;
            item->dest.y = spawn.y;
            item->dest.z = spawn.z;
            item->isBonus = isBonus;
            frames = 90.0f + (0.23529413f * (frand() & 0xFF));
            item->vel.x = (item->dest.x - item->pos.x) / frames;
            item->vel.y = (item->dest.y - item->pos.y) / frames;
            item->vel.z = (item->dest.z - item->pos.z) / frames;
        }
    }
}

void fn_1_660C(OMOBJ *obj)
{
    if (MgSeqModeGet() <= 8 && lbl_1_bss_4 != 0) {
        if (lbl_1_bss_8[0] != 0) {
            if (lbl_1_bss_8[0] == 5) {
                HuAudFXPlay(0x8CE);
            } else if ((lbl_1_bss_8[0] % 65) == 0) {
                HuAudFXPlay(0x8CE);
            }
        }
        lbl_1_bss_8[0]++;
    }
}

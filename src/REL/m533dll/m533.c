#ifdef TARGET_PC
#include "port/ws_overrides.h"
#endif
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "math.h"

#include "REL/m533dll.h"

#include "datadir_enum.h"

void ObjectSetup(void);
void fn_1_6A8(OMOBJ *obj);
void fn_1_A80(OMOBJ *obj);
void fn_1_165C(OMOBJ *obj);
void fn_1_1840(OMOBJ *obj);
void fn_1_1A5C(OMOBJ *obj, s32 motNo);
void fn_1_1AE8(OMOBJ *obj, s32 motNo, f32 shiftTime, u32 attr);
void fn_1_1BA0(OMOBJ *obj);
s32 fn_1_1CD0(OMOBJ *obj);
void fn_1_1DAC(OMOBJ *obj);
void fn_1_1E3C(OMOBJ *obj);
void fn_1_1F98(OMOBJ *obj);
s32 fn_1_2698(s32 teamNo);
void fn_1_2724(OMOBJ *obj);
void fn_1_2D4C(s16 mode, s16 frameNo);
void fn_1_3424(s16 mode, s16 frameNo);
void fn_1_3890(s16 mode, s16 frameNo);
void fn_1_3950(s16 mode, s16 frameNo);
void fn_1_3D50(s16 mode, s16 frameNo);
void fn_1_4080(s16 mode, s16 frameNo);
void fn_1_44D4(void);
void fn_1_44D8(void);
f32 fn_1_45B8(s32 arg0);
void fn_1_46A4(f32 arg0);
void fn_1_48B8(void);
void fn_1_48BC(s32 arg0);
void fn_1_4A44(OMOBJ *obj);
void fn_1_4CC8(OMOBJ *obj);
void fn_1_4F84(OMOBJ *obj);
void fn_1_5154(OMOBJ *obj);
void fn_1_52C4(void);
void fn_1_5544(void);
void fn_1_5580(void);
void fn_1_55A4(u16 arg0, s16 arg1);
s16 fn_1_562C(s16 arg0);
void fn_1_56D0(void);
s16 fn_1_5728(u32 dataNum);
void fn_1_583C(f32 t, Vec *a, Vec *b, Vec *out);
void fn_1_5998(Vec *pos, Vec *target, Vec *up);
s32 fn_1_5A24(f32 t, Vec *target);
s32 fn_1_5D58(f32 t, Vec *target);
f32 fn_1_613C(f32 a, f32 b, f32 t);
void fn_1_6240(s32 time);
void fn_1_62AC(s16 mdlId, char *objName, Vec *out);
s32 fn_1_6304(s32 min, s32 max);
s32 fn_1_6340(Vec *a, Vec *b, f32 ra, f32 rb);
s32 fn_1_63A0(Vec *pos, s32 min, s32 max);
s32 fn_1_6464(Vec *pos, s32 min, s32 max);

// pillar.c
void fn_1_6528(void);
void fn_1_6590(OMOBJ *obj);
void fn_1_6770(OMOBJ *obj, s32 arg1);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

int _prolog(void)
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

Vec lbl_1_data_0 = { 13000.0f, 10000.0f, 0.0f };
Vec lbl_1_data_C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_18 = { 0xFF, 0xFF, 0xFF, 0xFF };
s32 lbl_1_data_1C = -1;
u32 lbl_1_data_20[10] = {
    DATANUM(DATA_mariomot, 0),
    DATANUM(DATA_mariomot, 6),
    DATANUM(DATA_mariomot, 0x31),
    DATANUM(DATA_mariomot, 0x4C),
    DATANUM(DATA_mariomot, 1),
    DATANUM(DATA_mariomot, 2),
    DATANUM(DATA_mariomot, 0x51),
    DATANUM(DATA_mariomot, 0x4B),
    DATANUM(DATA_mariomot, 0x32),
    DATANUM(DATA_mariomot, 0x32),
};
s32 lbl_1_data_48[2] = { DATANUM(DATA_m533, 0x11), DATANUM(DATA_m533, 0x12) };
float lbl_1_data_50[13] = { 1.0f, 1.0f, 2.0f, 1.0f, 1.5f, 2.0f, 1.3f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_84[9] = {
    DATANUM(DATA_m533, 0),
    DATANUM(DATA_m533, 1),
    DATANUM(DATA_m533, 2),
    DATANUM(DATA_m533, 3),
    DATANUM(DATA_m533, 4),
    DATANUM(DATA_m533, 5),
    DATANUM(DATA_m533, 0xA),
    DATANUM(DATA_m533, 0xB),
    DATANUM(DATA_m533, 9),
};
Vec lbl_1_data_A8[4] = {
    { 4800.0f, -850.0f, 550.0f },
    { 4800.0f, -850.0f, 550.0f },
    { 5100.0f, -850.0f, 550.0f },
    { 5100.0f, -850.0f, 550.0f },
};
Vec lbl_1_data_D8[4] = {
    { 11920.0f, -850.0f, 550.0f },
    { 11920.0f, -850.0f, 550.0f },
    { 12220.0f, -850.0f, 550.0f },
    { 12220.0f, -850.0f, 550.0f },
};
M533Scenery lbl_1_data_108[24] = {
    { 7500.0f, 100.0f, -150.0f, 0, -10.0f },
    { 7500.0f, 100.0f, -150.0f, 0, -10.0f },
    { 7500.0f, -50.0f, -200.0f, 1, -15.0f },
    { 7500.0f, -50.0f, -200.0f, 1, -15.0f },
    { 7500.0f, -200.0f, -250.0f, 2, -12.0f },
    { 7500.0f, -200.0f, -250.0f, 2, -12.0f },
    { 7700.0f, 125.0f, -200.0f, 2, -12.0f },
    { 7700.0f, 125.0f, -200.0f, 2, -12.0f },
    { 7700.0f, -50.0f, -250.0f, 0, -8.5f },
    { 7700.0f, -50.0f, -250.0f, 0, -8.5f },
    { 7700.0f, -180.0f, -150.0f, 1, -10.0f },
    { 7700.0f, -180.0f, -150.0f, 1, -10.0f },
    { -1000.0f, 100.0f, -250.0f, 0, -10.0f },
    { -1000.0f, 100.0f, -250.0f, 0, -10.0f },
    { -1000.0f, 100.0f, -250.0f, 1, -12.5f },
    { -1000.0f, 100.0f, -250.0f, 1, -12.5f },
    { -1000.0f, 100.0f, -250.0f, 2, -15.0f },
    { -1000.0f, 100.0f, -250.0f, 2, -15.0f },
    { -1000.0f, 100.0f, -250.0f, 0, -10.0f },
    { -1000.0f, 100.0f, -250.0f, 0, -10.0f },
    { -1000.0f, 100.0f, -250.0f, 1, -12.5f },
    { -1000.0f, 100.0f, -250.0f, 1, -12.5f },
    { -1000.0f, 100.0f, -250.0f, 2, -15.0f },
    { -1000.0f, 100.0f, -250.0f, 2, -15.0f },
};
M533Scenery lbl_1_data_2E8[24] = {
    { 13370.0f, 212.5f, -250.0f, -1, -10.0f },
    { 13370.0f, 212.5f, -250.0f, -1, -10.0f },
    { 13370.0f, 37.5f, -250.0f, -1, -8.0f },
    { 13370.0f, 37.5f, -250.0f, -1, -8.0f },
    { 13670.0f, 300.0f, -250.0f, -1, -8.0f },
    { 13670.0f, 300.0f, -250.0f, -1, -8.0f },
    { 13690.0f, 125.0f, -250.0f, -1, -11.0f },
    { 13690.0f, 125.0f, -250.0f, -1, -11.0f },
    { 13670.0f, -50.0f, -250.0f, -1, -9.5f },
    { 13670.0f, -50.0f, -250.0f, -1, -9.5f },
    { 13970.0f, 212.5f, -250.0f, -1, -8.5f },
    { 13970.0f, 212.5f, -250.0f, -1, -8.5f },
    { 14020.0f, 37.5f, -250.0f, -1, -12.0f },
    { 14020.0f, 37.5f, -250.0f, -1, -12.0f },
    { 14270.0f, 400.0f, -250.0f, -1, -10.0f },
    { 14270.0f, 400.0f, -250.0f, -1, -10.0f },
    { 14310.0f, 125.0f, -250.0f, -1, -11.0f },
    { 14310.0f, 125.0f, -250.0f, -1, -11.0f },
    { 14420.0f, -100.0f, -250.0f, -1, -7.5f },
    { 14420.0f, -100.0f, -250.0f, -1, -7.5f },
    { 14570.0f, 212.5f, -250.0f, -1, -10.5f },
    { 14570.0f, 212.5f, -250.0f, -1, -10.5f },
    { 14620.0f, 37.5f, -250.0f, -1, -12.0f },
    { 14620.0f, 37.5f, -250.0f, -1, -12.0f },
};
MGSEQ_PARAM lbl_1_data_4C8 = {
    300,
    0,
    fn_1_2D4C,
    fn_1_3424,
    NULL,
    fn_1_3890,
    fn_1_3950,
    fn_1_3D50,
    fn_1_4080,
    NULL,
    NULL,
};
Vec lbl_1_data_4F0 = { 0.0f, 300.0f, 0.0f };
Vec lbl_1_data_4FC = { 1500.0f, -100.0f, 0.0f };
OMCAMERAVIEW lbl_1_data_508 = { { 0.5f, 500.0f, 0.0f }, { -2.0f, 0.0f, 0.0f }, 4100.0f };
OMCAMERAVIEW lbl_1_data_524 = { { 1500.0f, 0.0f, 0.0f }, { -6.0f, 0.0f, 0.0f }, 2700.0f };
#ifdef TARGET_PC
s32 lbl_1_data_540[5][6] = {
#else
s32 lbl_1_data_540[4][6] = {
#endif
    { 0x10, 0x15, 0x15, 0x1A, 0x1A, 0x1E },
    { 0xD, 0x12, 0x12, 0x17, 0x17, 0x1C },
    { 0xA, 0xF, 0xF, 0x14, 0x15, 0x19 },
    { 7, 0xC, 0xC, 0x11, 0x11, 0x16 },
#ifdef TARGET_PC /* a human player is number 4: the original took the floats of the next two tables (the result is not used, the random numbers are) */
    { 0x40400000, 0x40200000, 0x40000000, 0x3FC00000, 0x3FC00000, 0x41200000 },
#endif
};
float lbl_1_data_5A0[5] = { 3.0f, 2.5f, 2.0f, 1.5f, 1.5f };
float lbl_1_data_5B4[5] = { 10.0f, 15.0f, 20.0f, 25.0f, 25.0f };

M533Node lbl_1_bss_2BC;
HUPROCESS *lbl_1_bss_2B8;
Vec lbl_1_bss_2AC;
Vec lbl_1_bss_2A0;
Vec lbl_1_bss_294;
Vec lbl_1_bss_288;
Vec lbl_1_bss_258[4];
Vec lbl_1_bss_228[4];
Vec lbl_1_bss_1F8[4];
Vec lbl_1_bss_1C8[4];
s32 lbl_1_bss_1C0[2]; // unreferenced (tail of the 0xC-byte symbol)
s32 lbl_1_bss_1BC;
s32 lbl_1_bss_1B8;
s32 lbl_1_bss_1B4; // unreferenced (tail of the 0x104-byte symbol)
M533ModelCache lbl_1_bss_B4[32];
OMOBJ *lbl_1_bss_B0;
OMOBJ **lbl_1_bss_AC;
OMOBJ **lbl_1_bss_A8;
OMOBJ **lbl_1_bss_A4;
OMOBJ **lbl_1_bss_A0;
OMOBJ **lbl_1_bss_9C;
OMOBJ *lbl_1_bss_98;
s16 lbl_1_bss_90[4];
s16 lbl_1_bss_88[4];
s16 lbl_1_bss_84[2];
s16 lbl_1_bss_54[24];
s16 lbl_1_bss_50[2];
s16 lbl_1_bss_4C[2];
f32 lbl_1_bss_44[2];
s16 lbl_1_bss_42;
s16 lbl_1_bss_40;
s16 lbl_1_bss_3E;
s16 lbl_1_bss_3C;
s16 lbl_1_bss_34[4];
u32 lbl_1_bss_30;
u32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
f32 lbl_1_bss_24;
s16 lbl_1_bss_10[10];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

// Library block (originally at the end of the text): placed first so the constant pool order matches.
#pragma dont_inline on
void fn_1_5544(void)
{
    Hu3DModelKill(lbl_1_bss_10[6]);
    Hu3DModelKill(lbl_1_bss_10[7]);
}

void fn_1_5580(void)
{
    lbl_1_bss_2BC.prev = NULL;
    lbl_1_bss_2BC.next = NULL;
}

void fn_1_55A4(u16 arg0, s16 arg1)
{
    M533Node *node;
    M533Node *head;
    M533Node *next;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Node), HU_MEMNUM_OVL);
    node->id = arg0;
    node->val = arg1;
    head = &lbl_1_bss_2BC;
    next = head->next;
    head->next = node;
    if (NULL != next) {
        next->prev = node;
    }
    node->prev = head;
    node->next = next;
}

s16 fn_1_562C(s16 arg0)
{
    M533Node *node;
    M533Node *prev;
    M533Node *next;
    s16 val;

    node = lbl_1_bss_2BC.next;
    while (NULL != node) {
        if (arg0 == node->id) {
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

void fn_1_56D0(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_B4[i].dataNum = 0;
        lbl_1_bss_B4[i].mdlId = -1;
    }
}

s16 fn_1_5728(u32 dataNum)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_B4[i].dataNum) {
            return Hu3DModelLink(lbl_1_bss_B4[i].mdlId);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_B4[i].dataNum == 0) {
            lbl_1_bss_B4[i].dataNum = dataNum;
            lbl_1_bss_B4[i].mdlId = Hu3DModelCreateData(dataNum);
            return lbl_1_bss_B4[i].mdlId;
        }
    }
    return Hu3DModelCreateData(dataNum);
}

void fn_1_583C(f32 t, Vec *a, Vec *b, Vec *out)
{
    f32 ease;

    if (1.0f < t) {
        t = 1.0f;
    }
    ease = sin(3.141592653589793 * (90.0f * t) / 180.0) * sin(3.141592653589793 * (90.0f * t) / 180.0);
    out->x = a->x + ease * (b->x - a->x);
    out->y = a->y + ease * (b->y - a->y);
    out->z = a->z + ease * (b->z - a->z);
}

void fn_1_5998(Vec *pos, Vec *target, Vec *up)
{
    Hu3DCameraPosSetV(1, pos, target, up);
    lbl_1_bss_2AC = *pos;
    lbl_1_bss_294 = *up;
}

s32 fn_1_5A24(f32 t, Vec *target)
{
    Vec pos;
    Vec up;
    f32 ease1;
    f32 ease2;
    f32 t1;
    f32 t2;

    t1 = t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    ease1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
    pos.x = lbl_1_bss_2AC.x + ease1 * (lbl_1_bss_2A0.x - lbl_1_bss_2AC.x);
    pos.y = lbl_1_bss_2AC.y + ease1 * (lbl_1_bss_2A0.y - lbl_1_bss_2AC.y);
    pos.z = lbl_1_bss_2AC.z + ease1 * (lbl_1_bss_2A0.z - lbl_1_bss_2AC.z);
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    ease2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
    up.x = lbl_1_bss_294.x + ease2 * (lbl_1_bss_288.x - lbl_1_bss_294.x);
    up.y = lbl_1_bss_294.y + ease2 * (lbl_1_bss_288.y - lbl_1_bss_294.y);
    up.z = lbl_1_bss_294.z + ease2 * (lbl_1_bss_288.z - lbl_1_bss_294.z);
    Hu3DCameraPosSetV(1, &pos, target, &up);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_1B8 = 1;
    return 0;
}

s32 fn_1_5D58(f32 t, Vec *target)
{
    Vec pos;
    Vec up;
    f32 ease1;
    f32 ease2;
    f32 t1;
    f32 t2;
    s32 i;

    for (i = 0; i < 4; i++) {
        t1 = t;
        if (1.0f < t1) {
            t1 = 1.0f;
        }
        ease1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
        pos.x = lbl_1_bss_258[i].x + ease1 * (lbl_1_bss_228[i].x - lbl_1_bss_258[i].x);
        pos.y = lbl_1_bss_258[i].y + ease1 * (lbl_1_bss_228[i].y - lbl_1_bss_258[i].y);
        pos.z = lbl_1_bss_258[i].z + ease1 * (lbl_1_bss_228[i].z - lbl_1_bss_258[i].z);
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        ease2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
        up.x = lbl_1_bss_1F8[i].x + ease2 * (lbl_1_bss_1C8[i].x - lbl_1_bss_1F8[i].x);
        up.y = lbl_1_bss_1F8[i].y + ease2 * (lbl_1_bss_1C8[i].y - lbl_1_bss_1F8[i].y);
        up.z = lbl_1_bss_1F8[i].z + ease2 * (lbl_1_bss_1C8[i].z - lbl_1_bss_1F8[i].z);
        Hu3DCameraPosSetV(1 << i, &pos, target, &up);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_1B8 = 1;
    return 0;
}

f32 fn_1_613C(f32 a, f32 b, f32 t)
{
    f32 diff;
    f32 result;

    diff = fmod(b - a, 360.0);
    if (0.0f > diff) {
        diff += 360.0f;
    }
    if (180.0f < diff) {
        diff -= 360.0f;
    }
    result = fmod(a + diff * t, 360.0);
    if (0.0f > result) {
        result += 360.0f;
    }
    return result;
}

void fn_1_6240(s32 time)
{
    if (lbl_1_bss_1BC >= 0) {
        if (time < 0) {
            time = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_1BC, time);
    }
    lbl_1_bss_1BC = -1;
}

void fn_1_62AC(s16 mdlId, char *objName, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdlId, objName, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

s32 fn_1_6304(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

s32 fn_1_6340(Vec *a, Vec *b, f32 ra, f32 rb)
{
    if ((b->x - a->x) * (b->x - a->x) + (b->z - a->z) * (b->z - a->z) < (ra + rb) * (ra + rb)) {
        return 1;
    }
    return 0;
}

s32 fn_1_63A0(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 result;

    Hu3D3Dto2D(pos, 1, &screen);
    result = min + (screen.x / 576.0f) * (max - min);
    return result;
}

s32 fn_1_6464(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 result;

    Hu3D3Dto2D(pos, 1, &screen);
    result = min + (screen.y / 480.0f) * (max - min);
    return result;
}
#pragma dont_inline reset

void ObjectSetup(void)
{
    s32 unused = 0;
    s32 grpPick[2] = { -1, -1 };
    OMOBJ *obj;
    s32 i;
    s32 grp;

    OSReport("******* M533 ObjectSetup *********\n");
    lbl_1_bss_2B8 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_2B8);
    lbl_1_bss_1BC = -1;
    omCameraViewSetMulti(3, &lbl_1_data_508);
    Hu3DCameraCreate(3);
    fn_1_46A4(0.0f);
    lbl_1_bss_98 = omAddObjEx(lbl_1_bss_2B8, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_98->work[0] = 2;
    lbl_1_bss_42 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_42, &lbl_1_data_0, &lbl_1_data_C);
    Hu3DGLightStaticSet(lbl_1_bss_42, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_42);
    Hu3DGLightColorSet(lbl_1_bss_42, lbl_1_data_18.r, lbl_1_data_18.g, lbl_1_data_18.b, lbl_1_data_18.a);
    omMakeGroupEx(lbl_1_bss_2B8, 0, 4);
    lbl_1_bss_AC = omGetGroupMemberListEx(lbl_1_bss_2B8, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_2B8, 100, 1, 10, 0, fn_1_6A8);
        lbl_1_bss_AC[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Player), HU_MEMNUM_OVL);
        obj->work[0] = i;
        grp = GwPlayerConf[i].grp;
        obj->work[1] = grp;
        if (grpPick[grp] == -1) {
            grpPick[grp] = frandmod(2);
            obj->work[2] = grpPick[grp];
        } else if (grpPick[grp] == 0) {
            obj->work[2] = 1;
        } else {
            obj->work[2] = 0;
        }
    }
    omMakeGroupEx(lbl_1_bss_2B8, 1, 4);
    lbl_1_bss_A8 = omGetGroupMemberListEx(lbl_1_bss_2B8, 1);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_2B8, 0x65, 1, 1, 1, fn_1_165C);
        lbl_1_bss_A8[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Shadow), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_2B8, 2, 2);
    lbl_1_bss_A4 = omGetGroupMemberListEx(lbl_1_bss_2B8, 2);
    for (i = 0; i < 2; i++) {
        obj = omAddObjEx(lbl_1_bss_2B8, 100, 1, 3, 2, fn_1_1F98);
        lbl_1_bss_A4[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Team), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_C = -1;
    lbl_1_bss_8 = -1;
    lbl_1_bss_4 = -1;
    lbl_1_bss_0 = -1;
    omMakeGroupEx(lbl_1_bss_2B8, 4, 4);
    lbl_1_bss_A0 = omGetGroupMemberListEx(lbl_1_bss_2B8, 4);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_2B8, 0x68, 1, 2, 4, fn_1_4A44);
        lbl_1_bss_A0[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Bird), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_2B8, 5, 24);
    lbl_1_bss_9C = omGetGroupMemberListEx(lbl_1_bss_2B8, 5);
    for (i = 0; i < 24; i++) {
        obj = omAddObjEx(lbl_1_bss_2B8, 0x69, 1, 1, 5, fn_1_4F84);
        lbl_1_bss_9C[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Scn), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    fn_1_6528();
    fn_1_6590(obj);
    lbl_1_bss_B0 = obj;
    MgSeqCreate(&lbl_1_data_4C8);
}

void fn_1_6A8(OMOBJ *obj)
{
    M533Player *player;
    s32 i;

    player = obj->data;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->teamNo = obj->work[1];
    player->flags = 0;
    player->shiftTimer = 0;
    if ((obj->work[2] & 1) == 0) {
        player->flags |= 1;
        player->rotY = -90.0f;
    } else {
        player->flags |= 2;
        player->rotY = 0.0f;
    }
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->motNo = 0;
    player->camNo = player->teamNo;
    player->btn = 0;
    player->btnTimer = 0;
    player->pullCount = 0;
    player->swapTimer = 0;
    player->swapAngle = 180.0f;
    player->swapStep = 3.0f;
    player->stamina = 100.0f;
    player->unk44 = player->unk48 = player->unk4C = 0.0f;
    for (i = 0; i < 4; i++) {
        if (i != player->playerNo && player->teamNo == GwPlayerConf[i].grp) {
            player->partnerNo = i;
            break;
        }
    }
    player->dif = GwPlayerConf[player->playerNo].dif;
    if (GwPlayerConf[player->playerNo].type != 0) {
        player->comDif = player->dif;
    } else {
        player->comDif = 4;
    }
    player->comStaminaLimit = 50.0f;
    fn_1_1E3C(obj);
    player->comWaitCnt = 0;
    *obj->mdlId = CharModelCreate(player->charNo, 4);
    lbl_1_bss_90[player->playerNo] = *obj->mdlId;
    Hu3DModelCameraSet(*obj->mdlId, 1 << player->camNo);
    for (i = 0; i < 10; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_20[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    CharMotionVoiceOnSet(player->charNo, 0x4B, 0);
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    Hu3DMotionSet(*obj->mdlId, obj->mtnId[0]);
    player->rotX = player->rotZ = 0.0f;
    obj->trans.x = player->posX = 0.0f;
    obj->trans.y = player->posY = 0.0f;
    obj->trans.z = player->posZ = 0.0f;
    player->posX = 0.0f;
    player->posY = 0.0f;
    player->posZ = 0.0f;
    omSetTra(obj, player->posX, player->posY, player->posZ);
    omSetRot(obj, player->rotX, player->rotY, player->rotZ);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_A80;
}

// NONMATCHING: same logic as the original; only temp register choice (r0/r3/r4 order) and
// the placement of some mr copies after MgSeq*Get() calls differ.
void fn_1_A80(OMOBJ *obj)
{
    Vec teamPos;
    M533Player *player;
    M533Player *partner;
    M533Team *team;
    u16 mask;

    player = obj->data;
    partner = lbl_1_bss_AC[player->partnerNo]->data;
    team = lbl_1_bss_A4[player->teamNo]->data;
    if (player->flags & 4) {
        fn_1_1A5C(obj, 5);
        if (--player->swapTimer < 0) {
            fn_1_1A5C(obj, 0);
            player->flags &= ~4;
            player->flags |= 2;
            player->flags &= ~1;
            player->swapTimer = 0;
            player->swapAngle = 180.0f;
            player->rotY = 0.0f;
            partner->flags &= ~8;
            partner->flags |= 1;
            partner->flags &= ~2;
            partner->swapTimer = 0;
            partner->swapAngle = 180.0f;
            partner->rotY = -90.0f;
        } else {
            player->swapAngle -= player->swapStep;
            player->posZ = 100.0 * -sin(3.141592653589793 * player->swapAngle / 180.0);
            player->rotY -= player->swapStep;
            player->posX += 3.1666667f;
            Hu3DModelAttrReset(lbl_1_bss_4C[player->teamNo], 0x40000001);
            team->pulling = 0;
            player->motSpeed = 0.0f;
            Hu3DMotionTimeSet(lbl_1_bss_4C[player->teamNo], 0.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_4C[player->teamNo], 0.0f);
        }
    } else if (player->flags & 8) {
        lbl_1_bss_44[player->teamNo] = 99.0f;
        fn_1_1A5C(obj, 5);
        if (--player->swapTimer < 0) {
            fn_1_1A5C(obj, 0);
            fn_1_1E3C(obj);
        } else {
            player->swapAngle -= player->swapStep;
            player->posZ = 100.0 * sin(3.141592653589793 * player->swapAngle / 180.0);
            player->rotY -= player->swapStep;
            player->posX -= 3.1666667f;
        }
    }
    if (MgSeqModeGet() == 3 && (player->flags & 1)) {
        fn_1_1BA0(obj);
    }
    if (MgSeqModeGet() == 6 && MgSeqFrameNoGet() == 0) {
        fn_1_1A5C(obj, 0);
    }
    if (MgSeqModeGet() >= 6) {
        teamPos.x = team->posX;
        teamPos.y = team->posY;
        teamPos.z = team->posZ;
        omSetTra(obj, player->posX + teamPos.x, player->posY + teamPos.y, player->posZ + teamPos.z);
        omSetRot(obj, player->rotX, player->rotY, player->rotZ);
        return;
    }
    if (MgSeqModeGet() == 5) {
        if (MgSeqModeGet() == 5) {
            if (MgSeqFrameNoGet() == 0) {
                if (player->flags & 1) {
                    obj->trans.x = player->posX = lbl_1_data_4FC.x - 80.0f;
                } else {
                    obj->trans.x = player->posX = 110.0f + lbl_1_data_4FC.x;
                }
                obj->trans.y = player->posY = lbl_1_data_4FC.y;
                obj->trans.z = player->posZ = lbl_1_data_4FC.z;
                omSetTra(obj, player->posX, player->posY, player->posZ);
                return;
            }
            if (MgSeqFrameNoGet() == 1) {
                if (player->flags & 1) {
                    obj->trans.x = player->posX = -80.0f;
                } else {
                    obj->trans.x = player->posX = 110.0f;
                }
                obj->trans.y = player->posY = 0.0f;
                obj->trans.z = player->posZ = 0.0f;
                omSetTra(obj, player->posX, player->posY, player->posZ);
            }
        }
        if (player->flags & 1) {
            fn_1_1BA0(obj);
            if (Hu3DMotionShiftIDGet(*obj->mdlId) == 0) {
                Hu3DMotionSpeedSet(*obj->mdlId, 2.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4C[player->teamNo], 2.0f);
            }
            if ((player->flags & 0x20) == 0) {
                if (GwPlayerConf[player->playerNo].type != 0) {
                    player->btn = player->btn | fn_1_1CD0(obj);
                } else {
                    player->btn |= HuPadBtnDown[player->padNo];
                }
            }
            mask = 0x60;
            if ((player->btn & 0x800) && (player->flags & 0x20) == 0) {
                player->flags |= 0x20;
            }
            if ((player->flags & 0x20) && player->motNo == 3 && (Hu3DMotionEndCheck(*obj->mdlId) || Hu3DMotionTimeGet(*obj->mdlId) == 0.0f)) {
                player->btn = 0;
                player->flags &= ~1;
                player->flags |= 4;
                player->swapTimer = 0x3C;
                player->rotY = 180.0f;
                player->flags &= ~0x20;
                partner->flags &= ~2;
                partner->flags |= 8;
                partner->swapTimer = 0x3C;
                partner->rotY = 0.0f;
            }
            if (mask == (player->btn & mask)) {
                player->btn &= ~mask;
                player->btnTimer = 0;
                player->frameDiff = MgSeqFrameNoGet() - player->lastFrame;
                player->lastFrame = MgSeqFrameNoGet();
                player->motSpeed = 0.25f * (2.0f * fn_1_45B8(player->frameDiff));
                Hu3DMotionSpeedSet(*obj->mdlId, player->motSpeed);
                Hu3DMotionSpeedSet(lbl_1_bss_4C[player->teamNo], player->motSpeed);
                team->speed += 1.5f;
                player->pullCount++;
                if (team->posX < 10670.0f) {
                    player->stamina -= lbl_1_data_5A0[player->comDif];
                    if (player->stamina < 0.0f) {
                        player->stamina = 0.0f;
                    }
                }
            }
            if (player->btn != 0) {
                if (++player->btnTimer >= 6) {
                    player->btn &= ~mask;
                    player->btnTimer = 0;
                }
            }
            if (player->motNo == 3) {
                if ((u32)(MgSeqFrameNoGet() - player->lastFrame) > 0x1E) {
                    Hu3DModelAttrReset(*obj->mdlId, 0x40000001);
                    Hu3DModelAttrReset(lbl_1_bss_4C[player->teamNo], 0x40000001);
                    team->pulling = 0;
                } else {
                    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
                    Hu3DModelAttrSet(lbl_1_bss_4C[player->teamNo], 0x40000001);
                    team->pulling = 1;
                }
            }
        }
        if (player->flags & 2) {
            player->btn = HuPadBtnDown[player->padNo];
            if (GwPlayerConf[player->playerNo].type == 0 && (player->btn & 0x100) && Hu3DMotionEndCheck(lbl_1_bss_50[player->teamNo])) {
                HuAudFXPlay(0x7BA);
                Hu3DMotionTimeSet(lbl_1_bss_50[player->teamNo], 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_50[player->teamNo], 1.0f);
                Hu3DMotionClusterSpeedSet(lbl_1_bss_50[player->teamNo], 0, 1.0f);
                Hu3DMotionClusterTimeSet(lbl_1_bss_50[player->teamNo], 0, 0.0f);
            }
            if (player->stamina < 100.0f) {
                fn_1_1A5C(obj, 6);
                player->stamina += lbl_1_data_5B4[player->comDif] / 60.0f;
                if (player->stamina > 100.0f) {
                    player->stamina = 100.0f;
                }
            } else {
                fn_1_1A5C(obj, 0);
            }
        }
        teamPos.x = team->posX;
        teamPos.y = team->posY;
        teamPos.z = team->posZ;
        omSetTra(obj, player->posX + teamPos.x, player->posY + teamPos.y, player->posZ + teamPos.z);
        omSetRot(obj, player->rotX, player->rotY, player->rotZ);
        if (team->speed > 0.0f && (player->flags & 1)) {
            float time = Hu3DMotionTimeGet(lbl_1_bss_4C[player->teamNo]);
            if (time < lbl_1_bss_44[player->teamNo]) {
                if (team->teamNo == 0) {
                    HuAudFXPlay(0x7B8);
                } else if (team->teamNo == 1) {
                    HuAudFXPlay(0x7B8);
                }
            }
            lbl_1_bss_44[player->teamNo] = time;
        }
    }
}

void fn_1_165C(OMOBJ *obj)
{
    M533Shadow *shadow;
    M533Player *player;

    shadow = obj->data;
    shadow->playerNo = obj->work[0];
    player = lbl_1_bss_AC[shadow->playerNo]->data;
    *obj->mdlId = Hu3DModelCreateData(DATANUM(DATA_m533, 9));
    lbl_1_bss_88[shadow->playerNo] = *obj->mdlId;
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelCameraSet(*obj->mdlId, 1 << player->camNo);
    obj->trans.x = shadow->posX = 0.0f;
    obj->trans.y = shadow->posY = 0.0f;
    obj->trans.z = shadow->posZ = 0.0f;
    shadow->posX = 0.0f;
    shadow->posY = 0.0f;
    shadow->posZ = 0.0f;
    omSetTra(obj, shadow->posX, shadow->posY, shadow->posZ);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, lbl_1_data_50[player->charNo], lbl_1_data_50[player->charNo], lbl_1_data_50[player->charNo]);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    obj->objFunc = fn_1_1840;
}

void fn_1_1840(OMOBJ *obj)
{
    Vec teamPos;
    M533Shadow *shadow;
    M533Player *player;
    M533Team *team;

    shadow = obj->data;
    player = lbl_1_bss_AC[shadow->playerNo]->data;
    team = lbl_1_bss_A4[player->teamNo]->data;
    if (MgSeqModeGet() >= 5) {
        if (MgSeqModeGet() == 5) {
            if (MgSeqFrameNoGet() == 0) {
                if (player->flags & 1) {
                    obj->trans.x = shadow->posX = lbl_1_data_4FC.x - 80.0f;
                } else {
                    obj->trans.x = shadow->posX = 110.0f + lbl_1_data_4FC.x;
                }
                obj->trans.y = shadow->posY = lbl_1_data_4FC.y;
                obj->trans.z = shadow->posZ = lbl_1_data_4FC.z;
                omSetTra(obj, shadow->posX, shadow->posY, shadow->posZ);
                return;
            }
            if (MgSeqFrameNoGet() == 1) {
                if (player->flags & 1) {
                    obj->trans.x = shadow->posX = -80.0f;
                } else {
                    obj->trans.x = shadow->posX = 110.0f;
                }
                obj->trans.y = shadow->posY = 0.0f;
                obj->trans.z = shadow->posZ = 0.0f;
                omSetTra(obj, shadow->posX, shadow->posY, shadow->posZ);
            }
        }
        teamPos.x = team->posX;
        teamPos.y = team->posY;
        teamPos.z = team->posZ;
        shadow->posX = player->posX;
        shadow->posY = player->posY;
        shadow->posZ = player->posZ;
        omSetTra(obj, shadow->posX + teamPos.x, shadow->posY + teamPos.y, shadow->posZ + teamPos.z);
    }
}

void fn_1_1A5C(OMOBJ *obj, s32 motNo)
{
    M533Player *player = obj->data;

    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motNo], 0.0f, 8.0f, 0x40000001);
    }
}

void fn_1_1AE8(OMOBJ *obj, s32 motNo, f32 shiftTime, u32 attr)
{
    M533Player *player = obj->data;

    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motNo], 0.0f, shiftTime, attr);
        if (lbl_1_bss_30 == -1 && motNo == 2) {
            CharFXPlay(player->charNo, 0x200);
        }
    }
}

void fn_1_1BA0(OMOBJ *obj)
{
    M533Player *player = obj->data;

    if (player->motNo != 3) {
        player->motNo = 3;
        Hu3DMotionShiftSet(*obj->mdlId, obj->mtnId[player->motNo], 0.0f, 8.0f, 0);
        player->shiftTimer = 8;
        return;
    }
    if (player->shiftTimer-- == 0) {
        Hu3DMotionTimeSet(*obj->mdlId, 0.0f);
        Hu3DMotionSpeedSet(*obj->mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_4C[player->teamNo], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4C[player->teamNo], 0.0f);
        player->motSpeed = 0.0f;
    }
}

s32 fn_1_1CD0(OMOBJ *obj)
{
    s32 btn;
    M533Player *player;
    M533Team *team;

    player = obj->data;
    team = lbl_1_bss_A4[player->teamNo]->data;
    btn = 0;
    player->comWait = player->comWaitMax;
    if (player->stamina > player->comStaminaLimit || team->posX >= 10670.0f) {
        if (player->comWaitCnt >= player->comWait) {
            btn = 0x60;
            player->comWaitCnt = 0;
            fn_1_1E3C(obj);
        } else {
            player->comWaitCnt++;
            btn = 0;
        }
    } else {
        btn = 0x800;
    }
    return btn;
}

void fn_1_1DAC(OMOBJ *obj)
{
    float max;
    float min;
    M533Player *player = obj->data;

    max = player->comStaminaMax;
    min = player->comStaminaMin;
    player->comStaminaLimit = min + frandmod(max - min);
}

void fn_1_1E3C(OMOBJ *obj)
{
    s32 max;
    s32 min;
    M533Player *player = obj->data;

    if (player->stamina <= 100.0f && player->stamina >= 80.0f) {
        max = lbl_1_data_540[player->comDif][1];
        min = lbl_1_data_540[player->comDif][0];
    } else if (player->stamina <= 79.0f && player->stamina >= 60.0f) {
        max = lbl_1_data_540[player->comDif][3];
        min = lbl_1_data_540[player->comDif][2];
    } else {
        max = lbl_1_data_540[player->comDif][5];
        min = lbl_1_data_540[player->comDif][4];
    }
    player->comWaitMax = min + frandmod(max - min);
}

void fn_1_1F98(OMOBJ *obj)
{
    M533Player *players[4];
    M533Team *team;
    s32 idx;
    s32 mdlIdx;
    s32 i;
    s16 playIdx;
    s16 waitIdx;

    team = obj->data;
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    team->teamNo = obj->work[0];
    team->bobAngle = 0.0f;
    team->flag3C = 0;
    team->flag40 = 0;
    team->speed = team->unk28 = team->unk2C = 0.0f;
    team->progress = 0.0f;
    team->finished = 0;
    mdlIdx = 0;
    if (team->teamNo == 0) {
        idx = fn_1_2698(0);
        if (players[idx]->flags & 1) {
            playIdx = idx;
            waitIdx = players[idx]->partnerNo;
        } else {
            waitIdx = idx;
            playIdx = players[idx]->partnerNo;
        }
        obj->mdlId[mdlIdx] = Hu3DModelCreateData(lbl_1_data_84[0]);
    } else {
        idx = fn_1_2698(1);
        if (players[idx]->flags & 1) {
            playIdx = idx;
            waitIdx = players[idx]->partnerNo;
        } else {
            waitIdx = idx;
            playIdx = players[idx]->partnerNo;
        }
        obj->mdlId[mdlIdx] = Hu3DModelCreateData(lbl_1_data_84[1]);
    }
    lbl_1_bss_84[team->teamNo] = obj->mdlId[mdlIdx];
    Hu3DModelCameraSet(obj->mdlId[mdlIdx], 1 << team->teamNo);
    Hu3DMotionSpeedSet(obj->mdlId[mdlIdx], 0.0f);
    Hu3DModelAttrSet(obj->mdlId[mdlIdx], 1);
    team->rotX = team->rotY = team->rotZ = 0.0f;
    team->posX = 0.0f;
    team->posY = 0.0f;
    team->posZ = 0.0f;
    obj->trans.x = team->posX = lbl_1_data_4F0.x;
    obj->trans.y = team->posY = lbl_1_data_4F0.y;
    obj->trans.z = team->posZ = lbl_1_data_4F0.z;
    omSetTra(obj, team->posX, team->posY, team->posZ);
    omSetRot(obj, team->rotX, team->rotY, team->rotZ);
    lbl_1_bss_50[team->teamNo] = Hu3DModelCreateData(lbl_1_data_84[3]);
    Hu3DModelAttrSet(lbl_1_bss_50[team->teamNo], 1);
    Hu3DModelCameraSet(lbl_1_bss_50[team->teamNo], 1 << team->teamNo);
    Hu3DModelPosSet(lbl_1_bss_50[team->teamNo], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_50[team->teamNo], 0.0f, 0.0f, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_50[team->teamNo], 0.0f);
    Hu3DMotionTimeSet(lbl_1_bss_50[team->teamNo], Hu3DMotionMaxTimeGet(lbl_1_bss_50[team->teamNo]));
    lbl_1_bss_4C[team->teamNo] = Hu3DModelCreateData(lbl_1_data_84[2]);
    Hu3DModelAttrSet(lbl_1_bss_4C[team->teamNo], 1);
    Hu3DModelCameraSet(lbl_1_bss_4C[team->teamNo], 1 << team->teamNo);
    Hu3DModelPosSet(lbl_1_bss_4C[team->teamNo], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_4C[team->teamNo], 0.0f, 0.0f, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_4C[team->teamNo], 0.0f);
    lbl_1_bss_44[team->teamNo] = 99.0f;
    Hu3DModelHookSet(lbl_1_bss_84[team->teamNo], "itemhook_play", lbl_1_bss_90[playIdx]);
    Hu3DModelHookSet(lbl_1_bss_84[team->teamNo], "itemhook_taiki", lbl_1_bss_90[waitIdx]);
    Hu3DModelHookSet(lbl_1_bss_84[team->teamNo], "front_itemhook", lbl_1_bss_50[team->teamNo]);
    Hu3DModelHookSet(lbl_1_bss_84[team->teamNo], "back_itemhook", lbl_1_bss_4C[team->teamNo]);
    Hu3DModelAttrReset(obj->mdlId[mdlIdx], 1);
    Hu3DModelAttrReset(lbl_1_bss_50[team->teamNo], 1);
    Hu3DModelAttrReset(lbl_1_bss_4C[team->teamNo], 1);
    obj->objFunc = fn_1_2724;
}

s32 fn_1_2698(s32 teamNo)
{
    M533Player *players[4];
    s32 result;
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    for (i = 0; i < 4; i++) {
        if (teamNo == players[i]->teamNo) {
            result = i;
            break;
        }
    }
    return result;
}

void fn_1_2724(OMOBJ *obj)
{
    M533Bird *birds[4];
    M533Scn *scn[24];
    M533Team *team;
    s32 i;

    team = obj->data;
    for (i = 0; i < 4; i++) {
        birds[i] = lbl_1_bss_A0[i]->data;
    }
    for (i = 0; i < 24; i++) {
        scn[i] = lbl_1_bss_9C[i]->data;
    }
    if (5.0f < team->speed) {
        team->speed = 5.0f;
    }
    team->posX += team->speed;
    team->progress += team->speed;
    if (MgSeqModeGet() >= 5) {
        team->bobAngle += 2.0f;
        if (team->bobAngle > 360.0f) {
            team->bobAngle = 0.0f;
        }
        team->posY = lbl_1_data_4FC.y + 20.0 * sin(3.141592653589793 * team->bobAngle / 180.0);
    }
    if (team->flag3C == 0 && team->progress > 3333.0f) {
        if (team->teamNo == 0) {
            if (birds[0]->active == 0) {
                birds[0]->active = 1;
                birds[2]->active = 1;
            }
        } else if (birds[1]->active == 0) {
            birds[1]->active = 1;
            birds[3]->active = 1;
        }
        team->flag3C = 1;
    }
    if (team->flag40 == 0 && team->posX > 6000.0f) {
        if (team->teamNo == 0) {
            if (scn[0]->active == 0) {
                for (i = 0; i < 24; i += 2) {
                    scn[i]->active = 1;
                    if (i > 12) {
                        Hu3DModelAttrSet(lbl_1_bss_54[i], 1);
                    }
                }
            }
        } else if (scn[1]->active == 0) {
            for (i = 1; i < 24; i += 2) {
                scn[i]->active = 1;
                if (i > 12) {
                    Hu3DModelAttrSet(lbl_1_bss_54[i], 1);
                }
            }
        }
        team->flag40 = 1;
    }
    if (MgSeqModeGet() == 5) {
        team->speed -= 0.05f;
        if (team->speed < 0.0f) {
            team->speed = 0.0f;
        }
    }
    if (MgSeqModeGet() == 5 && MgSeqFrameNoGet() == 0) {
        obj->trans.x = team->posX = lbl_1_data_4FC.x;
        obj->trans.y = team->posY = lbl_1_data_4FC.y;
        obj->trans.z = team->posZ = lbl_1_data_4FC.z;
        Hu3DMotionTimeSet(*obj->mdlId, 0.0f);
        Hu3DMotionSpeedSet(*obj->mdlId, 0.0f);
        Hu3DModelAttrReset(*obj->mdlId, 0x40000001);
        Hu3DModelHookObjReset(*obj->mdlId, "itemhook_play");
        Hu3DModelHookObjReset(*obj->mdlId, "itemhook_taiki");
        Hu3DModelHookObjReset(*obj->mdlId, "itemhook_p_shadow");
        Hu3DModelHookObjReset(*obj->mdlId, "itemhook_t_shadow");
    }
    omSetTra(obj, team->posX, team->posY, team->posZ);
    omSetRot(obj, team->rotX, team->rotY, team->rotZ);
    if (MgSeqModeGet() >= 5) {
        CenterM[team->teamNo].x = team->posX;
        CenterM[team->teamNo].y = 0.0f;
        CenterM[team->teamNo].z = team->posZ;
    }
    if (team->posX >= 11170.0f) {
        team->progress = 9670.0f;
        team->finished = 1;
        if (MgSeqModeGet() == 5) {
            MgSeqModeNext();
            lbl_1_bss_2C = MgSeqFrameNoGet();
        }
    }
    if (team->teamNo == 0) {
        if (team->speed > 0.0f) {
            if (lbl_1_bss_C == -1) {
                lbl_1_bss_C = HuAudFXPlay(0x7B7);
            }
        } else if (lbl_1_bss_C != -1) {
            HuAudFXStop(lbl_1_bss_C);
            lbl_1_bss_C = -1;
        }
    } else if (team->speed > 0.0f) {
        if (lbl_1_bss_8 == -1) {
            lbl_1_bss_8 = HuAudFXPlay(0x7B7);
        }
    } else if (lbl_1_bss_8 != -1) {
        HuAudFXStop(lbl_1_bss_8);
        lbl_1_bss_8 = -1;
    }
}

void fn_1_2D4C(s16 mode, s16 frameNo)
{
    M533Player *players[4];
    M533Team *teams[2];
    s32 i;
    s32 idx;
    s16 playIdx;
    s16 waitIdx;

    for (i = 0; i < 2; i++) {
        teams[i] = lbl_1_bss_A4[i]->data;
    }
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    lbl_1_bss_28 = 0;
    fn_1_44D4();
    lbl_1_bss_24 = 0.0f;
    lbl_1_bss_10[5] = Hu3DModelCreateData(lbl_1_data_84[5]);
    Hu3DModelAttrSet(lbl_1_bss_10[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_10[5], 0x40000001);
    Hu3DModelCameraSet(lbl_1_bss_10[5], 3);
    Hu3DModelPosSet(lbl_1_bss_10[5], 0.0f, 300.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_10[5], 0.0f, 0.0f, 0.0f);
    lbl_1_bss_10[4] = Hu3DModelCreateData(lbl_1_data_84[4]);
    Hu3DModelAttrSet(lbl_1_bss_10[4], 1);
    Hu3DModelCameraSet(lbl_1_bss_10[4], 3);
    Hu3DModelPosSet(lbl_1_bss_10[4], 0.0f, 300.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_10[4], 0.0f, 0.0f, 0.0f);
    lbl_1_bss_10[6] = Hu3DModelCreateData(lbl_1_data_84[6]);
    Hu3DModelAttrSet(lbl_1_bss_10[6], 1);
    Hu3DModelCameraSet(lbl_1_bss_10[6], 3);
    Hu3DModelPosSet(lbl_1_bss_10[6], 0.0f, 300.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_10[6], 0.0f, 0.0f, 0.0f);
    lbl_1_bss_10[7] = Hu3DModelCreateData(lbl_1_data_84[7]);
    Hu3DModelAttrSet(lbl_1_bss_10[7], 1);
    Hu3DModelCameraSet(lbl_1_bss_10[7], 3);
    Hu3DModelPosSet(lbl_1_bss_10[7], 0.0f, 300.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_10[7], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_10[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_10[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_10[6], 1);
    Hu3DModelAttrReset(lbl_1_bss_10[7], 1);
    lbl_1_bss_40 = espEntry(DATANUM(DATA_m533, 0xD), 10, 0);
    espDispOff(lbl_1_bss_40);
    espDrawNoSet(lbl_1_bss_40, 0);
    espPosSet(lbl_1_bss_40, 16.0f, 224.0f);
    lbl_1_bss_3E = espEntry(DATANUM(DATA_m533, 0xE), 10, 0);
    espDispOff(lbl_1_bss_3E);
    espDrawNoSet(lbl_1_bss_3E, 0);
    espPosSet(lbl_1_bss_3E, 16.0f, 256.0f);
    lbl_1_bss_3C = espEntry(DATANUM(DATA_m533, 0xC), 11, 0);
    espDispOff(lbl_1_bss_3C);
    espDrawNoSet(lbl_1_bss_3C, 0);
    espPosSet(lbl_1_bss_3C, 320.0f, 240.0f);
#ifdef TARGET_PC
    /* 16:9: the progress bar between the two views is stretched to the whole width: its two marks run along the whole of it */
    espWsSet(lbl_1_bss_3C, PORT_WSA_FILL);
    espWsSet(lbl_1_bss_40, PORT_WSA_SPREAD);
    espWsSet(lbl_1_bss_3E, PORT_WSA_SPREAD);
#endif
    fn_1_48BC(0);
    for (i = 0; i < 2; i++) {
        idx = fn_1_2698(i);
        if (players[idx]->flags & 1) {
            playIdx = idx;
            waitIdx = players[idx]->partnerNo;
        } else {
            waitIdx = idx;
            playIdx = players[idx]->partnerNo;
        }
        Hu3DModelHookSet(lbl_1_bss_84[teams[i]->teamNo], "itemhook_p_shadow", lbl_1_bss_88[playIdx]);
        Hu3DModelHookSet(lbl_1_bss_84[teams[i]->teamNo], "itemhook_t_shadow", lbl_1_bss_88[waitIdx]);
    }
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_3424(s16 mode, s16 frameNo)
{
    s16 camMove;
    M533Team *teams[2];
    M533Player *players[4];
    s32 i;
    f32 sinVal;
    f32 t;
    f32 step;

    for (i = 0; i < 2; i++) {
        teams[i] = lbl_1_bss_A4[i]->data;
    }
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    fn_1_46A4(0.0f);
    lbl_1_data_1C = HuAudFXPlay(0x7B9);
    Hu3DModelAttrReset(lbl_1_bss_10[4], 0x40000001);
    Hu3DModelAttrReset(lbl_1_bss_10[6], 0x40000001);
    Hu3DModelAttrReset(lbl_1_bss_10[7], 0x40000001);
    for (i = 0; i < 125; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        omVibrate(i, 15, 12, 0);
    }
    HuAudFXPlay(0x7B6);
    for (i = 0; i < 2; i++) {
        Hu3DMotionTimeSet(lbl_1_bss_84[i], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_84[i], 1.0f);
    }
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
    }
    camMove = omCameraViewMoveSimpleMulti(3, &lbl_1_data_524, 240);
    for (i = 0; i < 4; i++) {
        {
            OMOBJ *obj = lbl_1_bss_AC[i];
            M533Player *pl = obj->data;

            if (pl->motNo != 7) {
                pl->motNo = 7;
                CharMotionShiftSet(pl->charNo, obj->mtnId[pl->motNo], 0.0f, 8.0f, 0x40000001);
            }
        }
        if (players[i]->teamNo == 0) {
            CharFXPlay(players[i]->charNo, 0x1FF);
        }
    }
    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        fn_1_1AE8(lbl_1_bss_AC[i], 0, 10.0f, 0x40000001);
    }
    for (i = 0; i < 17; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 55.0f; i++) {
        HuPrcVSleep();
    }
    step = 0.016666668f;
    t = 0.0f;
    do {
        sinVal = sin(3.141592653589793 * (90.0f * t) / 180.0);
        sinVal *= sinVal;
        fn_1_46A4(0.5f * sinVal);
        HuPrcVSleep();
        t += step;
    } while (t < 1.0f);
    fn_1_48BC(1);
    lbl_1_bss_1BC = HuAudSStreamPlay(0x33);
    MgSeqModeNext();
}

void fn_1_3890(s16 mode, s16 frameNo)
{
    M533Player *players[4];
    M533Player *pair[2];
    u32 time;
    s32 i;

    fn_1_44D4();
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    for (i = 0; i < 2; i++) {
        pair[i] = lbl_1_bss_AC[i]->data;
    }
    fn_1_48B8();
    time = MgSeqTimerValueGet();
    if (time == 0) {
        MgSeqModeNext();
    }
    fn_1_48BC(1);
}

void fn_1_3950(s16 mode, s16 frameNo)
{
    M533Player *players[4];
    M533Team *teams[2];
    s32 winIdx[2];
    s32 i;
    s32 k;
    s16 coin;

    fn_1_44D4();
    if (MgSeqFrameNoGet() == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_1BC, 100);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_34[i] = -1;
            players[i] = lbl_1_bss_AC[i]->data;
            if (players[i]->flags & 1) {
                fn_1_1AE8(lbl_1_bss_AC[i], 0, 8.0f, 0x40000001);
            }
        }
        for (i = 0; i < 2; i++) {
            teams[i] = lbl_1_bss_A4[i]->data;
            Hu3DModelAttrReset(lbl_1_bss_4C[i], 0x40000001);
            teams[i]->pulling = 0;
        }
        if (teams[0]->finished == 0 && teams[1]->finished == 0) {
            lbl_1_bss_30 = -1;
        } else if (teams[0]->finished != 0 && teams[1]->finished != 0) {
            lbl_1_bss_30 = frandmod(2);
        } else if (teams[0]->finished != 0) {
            lbl_1_bss_30 = 0;
        } else {
            lbl_1_bss_30 = 1;
        }
        if (lbl_1_bss_30 == 0) {
            fn_1_6770(lbl_1_bss_B0, 1);
        } else if (lbl_1_bss_30 == 1) {
            fn_1_6770(lbl_1_bss_B0, 2);
        }
        i = 0;
        k = 0;
        for (; i < 4; i++) {
            if (lbl_1_bss_30 == players[i]->teamNo) {
                lbl_1_bss_34[k] = players[i]->charNo;
                winIdx[k] = players[i]->playerNo;
                k++;
                coin = GWMgCoinBonusGet(i) + 10;
                GWMgCoinBonusSet(i, coin);
            }
        }
        if (lbl_1_bss_30 == -1) {
            MgSeqWinnerSet(-1, -1, -1, -1);
            return;
        }
        if (players[winIdx[0]]->flags & 1) {
            MgSeqWinnerSet(lbl_1_bss_34[0], lbl_1_bss_34[1], -1, -1);
            return;
        }
        MgSeqWinnerSet(lbl_1_bss_34[1], lbl_1_bss_34[0], -1, -1);
    }
}

void fn_1_3D50(s16 mode, s16 frameNo)
{
    struct {
        Vec target;
        Vec lookAt;
        float dist;
    } cam;
    M533Player *players[4];
    M533Team *teams[2];
    float t;
    float sinVal;
    float step;
    s32 i;

    fn_1_44D4();
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    for (i = 0; i < 2; i++) {
        teams[i] = lbl_1_bss_A4[i]->data;
    }
    if (lbl_1_bss_30 == -1) {
        if (frameNo == 0x3C) {
            MgSeqModeNext();
        }
        return;
    }
    if (MgSeqFrameNoGet() >= 0x3C) {
        cam.target.x = 50.0f + teams[lbl_1_bss_30]->posX;
        cam.target.y = 100.0f + teams[lbl_1_bss_30]->posY;
        cam.target.z = teams[lbl_1_bss_30]->posZ;
        cam.lookAt.x = 0.0f;
        cam.lookAt.y = 0.0f;
        cam.lookAt.z = 0.0f;
        cam.dist = 1200.0f;
        if (lbl_1_bss_2C < 0x960) {
            fn_1_52C4();
        }
        fn_1_48BC(0);
        step = 0.016666668f;
        t = 0.0f;
        if (lbl_1_bss_30 == 0) {
            do {
                sinVal = sin(3.141592653589793 * (90.0f * t) / 180.0);
                sinVal *= sinVal;
                fn_1_46A4(0.5f - 0.5f * sinVal);
                HuPrcVSleep();
                t += step;
            } while (t < 1.0f);
            fn_1_46A4(0.0f);
        } else {
            do {
                sinVal = sin(3.141592653589793 * (90.0f * t) / 180.0);
                sinVal *= sinVal;
                fn_1_46A4(0.5f + 0.5f * sinVal);
                HuPrcVSleep();
                t += step;
            } while (t < 1.0f);
            fn_1_46A4(1.0f);
        }
        MgSeqModeNext();
    }
}

void fn_1_4080(s16 mode, s16 frameNo)
{
    M533Player *players[4];
    s32 i;
    s32 j;

    fn_1_44D4();
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    if (lbl_1_bss_30 == -1) {
        for (i = 0; i < 4; i++) {
            fn_1_1AE8(lbl_1_bss_AC[i], 2, 8.0f, 0);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_30 == players[i]->teamNo) {
                if (players[i]->charNo == 6) {
                    fn_1_1AE8(lbl_1_bss_AC[i], 8, 8.0f, 0);
                } else if (players[i]->charNo == 8) {
                    fn_1_1AE8(lbl_1_bss_AC[i], 9, 8.0f, 0);
                } else {
                    fn_1_1AE8(lbl_1_bss_AC[i], 1, 8.0f, 0);
                }
            } else {
                fn_1_1AE8(lbl_1_bss_AC[i], 2, 8.0f, 0);
            }
        }
    }
    for (j = 0; j < 4; j++) {
        if (players[j]->flags & 1) {
            if (players[j]->rotY < 0.0f) {
                players[j]->rotY += 11.25f;
                players[j]->posX += 1.25f;
            } else {
                players[j]->rotY = 0.0f;
            }
        }
    }
}

void fn_1_44D4(void)
{
}

void fn_1_44D8(void)
{
    M533Player *players[4];
    GXColor color;
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_AC[i]->data;
    }
    color.a = 0xC0;
    color.r = 0;
    color.g = 0;
    color.b = 0x90;
    printWin(0x10, 0x28, 0x1E0, 0x60, &color);
    fontcolor = 0xE;
    print8(0x10, 0x28, 1.5f, "POSX:%.02f POSY:%.02f POSZ:%.02f", players[0]->posX, players[0]->posY, players[0]->posZ);
}

f32 fn_1_45B8(s32 arg0)
{
    f32 result;

    if (arg0 >= 1 && arg0 <= 5) {
        result = 4.0f;
    } else if (arg0 >= 6 && arg0 <= 10) {
        result = 3.5f;
    } else if (arg0 >= 11 && arg0 <= 15) {
        result = 3.0f;
    } else if (arg0 >= 16 && arg0 <= 20) {
        result = 2.5f;
    } else if (arg0 >= 21 && arg0 <= 25) {
        result = 2.0f;
    } else if (arg0 >= 26 && arg0 <= 30) {
        result = 1.5f;
    } else {
        result = 1.0f;
    }
    return result;
}

void fn_1_46A4(f32 f)
{
    Hu3DCameraPerspectiveSet(1, 30.0f, 10.0f, 10000.0f, 1.3333334f);
    Hu3DCameraViewportSet(1, 0.0f, -((480.0f * f) / 2), 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480.0f * (1.0f - f));
    Hu3DCameraPerspectiveSet(2, 30.0f, 10.0f, 10000.0f, 1.3333334f);
    Hu3DCameraViewportSet(2, 0.0f, (480.0f - 480.0f * f) / 2, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 480.0f - 480.0f * f, 640, 480.0f * f);
}

void fn_1_48B8(void)
{
}

void fn_1_48BC(s32 arg0)
{
    M533Team *teams[2];
    s32 i;
    f32 x;

    for (i = 0; i < 2; i++) {
        teams[i] = lbl_1_bss_A4[i]->data;
    }
    x = 512.0f * (teams[0]->progress / 10000.0f);
    espPosSet(lbl_1_bss_40, 32.0f + x, 224.0f);
    x = 512.0f * (teams[1]->progress / 10000.0f);
    espPosSet(lbl_1_bss_3E, 32.0f + x, 256.0f);
    if (arg0 != 0) {
        espDispOn(lbl_1_bss_40);
        espDispOn(lbl_1_bss_3E);
        espDispOn(lbl_1_bss_3C);
        return;
    }
    espDispOff(lbl_1_bss_40);
    espDispOff(lbl_1_bss_3E);
    espDispOff(lbl_1_bss_3C);
}

void fn_1_4A44(OMOBJ *obj)
{
    M533Bird *bird;
    s32 i;

    bird = obj->data;
    *obj->mdlId = Hu3DModelCreateData(DATANUM(DATA_m533, 0x10));
    for (i = 0; i < 2; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(*obj->mdlId, lbl_1_data_48[i]);
    }
    bird->idx = obj->work[0];
    bird->y = -250.0f + 0.003921569f * (100.0f * (f32)(frand() & 0xFF));
    bird->angle = 180.0 * (atan2(500.0f + obj->trans.x, 100.0f + obj->trans.y) / 3.141592653589793);
    bird->active = 0;
    bird->timerMax = bird->timer = (frand() % 30) + 30;
    bird->speed = 0.0f;
    Hu3DModelCameraSet(*obj->mdlId, 1 << (bird->idx % 2));
    obj->trans.x = lbl_1_data_A8[bird->idx].x;
    obj->trans.y = 300.0f + lbl_1_data_A8[bird->idx].y;
    obj->trans.z = lbl_1_data_A8[bird->idx].z;
    omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    obj->objFunc = fn_1_4CC8;
}

void fn_1_4CC8(OMOBJ *obj)
{
    M533Bird *bird;

    bird = obj->data;
    if (bird->active != 0) {
        if (bird->speed == 0.0f) {
            if (bird->timer == 0) {
                bird->speed = 8.0f + 0.003921569f * (10.0f * (f32)(frand() & 0xFF));
            } else {
                if (bird->timer == 6) {
                    Hu3DMotionShiftSet(*obj->mdlId, obj->mtnId[1], 0.0f, 8.0f, 0);
                    Hu3DModelAttrReset(*obj->mdlId, 0x40000001);
                }
                bird->timer--;
                bird->y -= 1.5f;
            }
        } else {
            bird->y = bird->y + bird->speed * sin(3.141592653589793 * bird->angle / 180.0);
            obj->trans.x += 5.0f;
            bird->speed *= 0.94f;
            if (bird->speed < 0.1f) {
                bird->speed = 0.0f;
                bird->timerMax = bird->timer = (frand() % 30) + 30;
                Hu3DMotionSet(*obj->mdlId, obj->mtnId[0]);
                Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
            }
        }
        omSetTra(obj, obj->trans.x, bird->y, obj->trans.z);
        if (obj->trans.y > 1000.0f) {
            Hu3DModelAttrSet(*obj->mdlId, 1);
            omSetTra(obj, lbl_1_data_D8[bird->idx].x, lbl_1_data_D8[bird->idx].y, lbl_1_data_D8[bird->idx].z);
            bird->active = 0;
        }
    }
}

void fn_1_4F84(OMOBJ *obj)
{
    M533Scn *scn;
    M533Scenery *init;

    scn = obj->data;
    scn->idx = obj->work[0];
    scn->active = 0;
    scn->type = scn->idx % 2;
    scn->dist = 0.0f;
    init = &lbl_1_data_108[scn->idx];
    scn->speed = init->speed;
    switch (init->type) {
        case 0:
            *obj->mdlId = Hu3DModelCreateData(DATANUM(DATA_m533, 6));
            break;
        case 1:
            *obj->mdlId = Hu3DModelCreateData(DATANUM(DATA_m533, 7));
            break;
        case 2:
            *obj->mdlId = Hu3DModelCreateData(DATANUM(DATA_m533, 8));
            break;
    }
    lbl_1_bss_54[scn->idx] = *obj->mdlId;
    Hu3DModelCameraSet(*obj->mdlId, 1 << (scn->idx % 2));
    obj->trans.x = init->x;
    obj->trans.y = init->y;
    obj->trans.z = init->z;
    omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    obj->objFunc = fn_1_5154;
}

void fn_1_5154(OMOBJ *obj)
{
    M533Scn *scn;
    M533Scenery *spawn;
    f32 absSpeed;

    scn = obj->data;
    spawn = &lbl_1_data_2E8[scn->idx];
    if (scn->active != 0) {
        if (MgSeqModeGet() == 5) {
            if (scn->idx < 12) {
                Hu3DModelAttrReset(*obj->mdlId, 1);
            } else {
                Hu3DModelAttrSet(*obj->mdlId, 1);
            }
        } else {
            Hu3DModelAttrReset(*obj->mdlId, 1);
        }
        obj->trans.x += scn->speed;
        if (scn->speed < 0.0f) {
            absSpeed = -scn->speed;
        } else {
            absSpeed = scn->speed;
        }
        scn->dist += absSpeed;
        omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
        if (scn->dist > 3000.0f) {
            Hu3DModelAttrSet(*obj->mdlId, 1);
            omSetTra(obj, spawn->x, spawn->y, spawn->z);
            scn->active = 0;
            scn->speed = spawn->speed;
            scn->dist = 0.0f;
        }
    }
}

// NONMATCHING: same logic as the original; only temp registers differ (r3/r4 shifted by one
// in the pointer-array loads and the i % 2 conditions).
void fn_1_52C4(void)
{
    M533Bird *birds[4];
    M533Scn *scn[24];
    s32 i;

    for (i = 0; i < 4; i++) {
        birds[i] = lbl_1_bss_A0[i]->data;
    }
    for (i = 0; i < 24; i++) {
        scn[i] = lbl_1_bss_9C[i]->data;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_30 == i % 2) {
            birds[i]->active = 1;
            birds[i]->speed = 0.0f;
            birds[i]->angle = 180.0 * (atan2(500.0f + lbl_1_bss_A0[i]->trans.x, 100.0f + lbl_1_bss_A0[i]->trans.y) / 3.141592653589793);
            birds[i]->y = -250.0f + 0.003921569f * (100.0f * (f32)(frand() & 0xFF));
            Hu3DModelAttrReset(*lbl_1_bss_A0[i]->mdlId, 1);
        }
    }
    for (i = 0; i < 24; i++) {
        if (lbl_1_bss_30 == i % 2) {
            scn[i]->active = 1;
            Hu3DModelAttrReset(*lbl_1_bss_9C[i]->mdlId, 1);
        }
    }
}

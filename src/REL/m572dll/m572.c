#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/wipe.h"
#include "math.h"

#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"

#include "REL/m572dll.h"
typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];


void fn_1_4D08(void);
void fn_1_4D2C(u16 key, s16 val);
s16 fn_1_4DB4(s16 key);
void fn_1_4E58(void);
s16 fn_1_4EB0(u32 dataNum);
void fn_1_4FC4(float t, Vec *a, Vec *b, Vec *out);
void fn_1_5120(Vec *pos, Vec *up, Vec *target);
s32 fn_1_51AC(float t, Vec *up);
s32 fn_1_54E0(float t, Vec *up);
float fn_1_58C4(float cur, float target, float rate);
void fn_1_59C8(s32 speed);
void fn_1_5A34(s16 model, char *name, Vec *out);
s32 fn_1_5A8C(s32 min, s32 max);
s32 fn_1_5AC8(Vec *a, Vec *b, float r1, float r2);
s32 fn_1_5B28(Vec *pos, s32 min, s32 max);
s32 fn_1_5BEC(Vec *pos, s32 min, s32 max);
void fn_1_5CB0(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_5DB8(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_5E34(OMOBJ *obj, s32 motNo);
void fn_1_5E94(OMOBJ *obj);
void fn_1_601C(OMOBJ *obj);
void fn_1_619C(OMOBJ *obj);
void fn_1_85E4(OMOBJ *obj);
s32 fn_1_89EC(void);
void fn_1_8A3C(OMOBJ *obj);
void fn_1_8D6C(OMOBJ *obj);
void fn_1_92A0(OMOBJ *obj);
void fn_1_92D4(void);
void fn_1_9334(s32 flag);
void fn_1_9344(s32 c0, s32 c1, s32 c2, s32 c3, s32 type);
void fn_1_93EC(s32 idx, s32 val);
void fn_1_9404(s32 type);
void fn_1_94F8(OMOBJ *obj);
void fn_1_95C8(OMOBJ *obj);
void fn_1_98BC(OMOBJ *obj);
void fn_1_99CC(Vec *pos, s32 playerNo);
void fn_1_9B1C(OMOBJ *obj);
void fn_1_9CC8(Vec *pos, s32 playerNo, s32 kind);
s32 fn_1_9D7C(void);
void fn_1_9DD0(void);
void fn_1_9DE4(void);
void fn_1_9E14(void);
s32 fn_1_9E44(Vec *a, Vec *b, float r1, float r2);
s32 fn_1_A03C(Vec *a, Vec *b, float r1, float r2);
float fn_1_A09C(float x1, float z1, float x2, float z2);
s32 fn_1_A20C(s32 min, s32 max);
s32 fn_1_A248(Vec *pos);
s32 fn_1_A2C4(Vec *pos);
void ObjectSetup(void);
void fn_1_710(OMOBJ *obj);
void fn_1_9E4(OMOBJ *obj);
void fn_1_AC4(OMOBJ *obj);
void fn_1_C54(OMOBJ *obj);
void fn_1_D94(OMOBJ *obj);
void fn_1_1050(OMOBJ *obj);
void fn_1_1500(OMOBJ *obj);
s32 fn_1_1F94(OMOBJ *obj, s32 lane);
void fn_1_20A8(Vec *pos);
void fn_1_214C(OMOBJ *obj);
void fn_1_2404(OMOBJ *obj);
void fn_1_2574(OMOBJ *obj);
void fn_1_26EC(OMOBJ *obj);
void fn_1_27FC(OMOBJ *obj);
void fn_1_2974(s16 mode, s16 frameNo);
void fn_1_2AD8(s16 mode, s16 frameNo);
void fn_1_2C9C(s16 mode, s16 frameNo);
void fn_1_2CFC(s16 mode, s16 frameNo);
void fn_1_2DF0(s16 mode, s16 frameNo);
void fn_1_30FC(s16 mode, s16 frameNo);
void fn_1_32A8(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_3344(OMOBJ *obj, s32 motNo);
void fn_1_33A4(void);
void fn_1_33A8(void);
void fn_1_3454(float x, float y, float z, u32 kind, s32 idx);
void fn_1_35A8(OMOBJ *obj);
void fn_1_3634(void);
void fn_1_370C(OMOBJ *obj);
void fn_1_3954(OMOBJ *obj);
void fn_1_3C9C(OMOBJ *obj, s32 motNo, float shift, u32 attr);
s32 fn_1_3D28(OMOBJ *obj, s32 mode);
s32 fn_1_42DC(OMOBJ *obj, s32 mode);
s32 fn_1_45A4(s32 idx, s32 playerNo);
void fn_1_45E0(void);
void fn_1_463C(void);
void fn_1_498C(void);
void fn_1_4C04(Vec *out, s32 idx);

static u32 lbl_1_data_0[13] = {
    0x960020, 0x960021, 0x960022, 0x960023, 0x960024, 0x960026, 0x960027, 0x960028, 0x960029, 0x96002A, 0x96002B, 0x96002C, 0x96002D,
};
static s32 lbl_1_data_34[15] = {
    0x7E0008, 0x7E0009, 0x7E000A, 0x7E000D, 0x7E000E, 0x7E000F, 0x7E0010, 0x7E0011, 0x7E0012, 0x7E0013, 0x7E0014, 0x7E0015, 0x7E0016, 0x7E000B, 0x7E000C,
};
static Vec lbl_1_data_70 = { 0.0f, 100.0f, -750.0f };
static float lbl_1_data_7C[4][2] = { { 71.0f, 60.0f }, { 191.0f, 60.0f }, { 385.0f, 60.0f }, { 505.0f, 60.0f } };
static Vec lbl_1_data_9C[2] = { { -880.0f, 0.0f, -140.0f }, { 880.0f, 0.0f, -140.0f } };
static Vec lbl_1_data_B4[2] = { { 0.0f, 90.0f, 0.0f }, { 0.0f, 270.0f, 0.0f } };
static Vec lbl_1_data_CC[2] = { { -700.0f, 0.0f, -140.0f }, { 700.0f, 0.0f, -140.0f } };
static Vec lbl_1_data_E4 = { 0.0f, 10000.0f, 10000.0f };
static Vec lbl_1_data_F0 = { 0.0f, 0.0f, 0.0f };
static GXColor lbl_1_data_FC = { 0xFF, 0xFF, 0xFF, 0xFF };

static s16 lbl_1_bss_4;
static s16 lbl_1_bss_6;
static s16 lbl_1_bss_8;
static s32 lbl_1_bss_C;
static s16 lbl_1_bss_10[2];
static s16 lbl_1_bss_14;
static OMOBJ *lbl_1_bss_18;
static OMOBJ *lbl_1_bss_1C[225];
static OMOBJ **lbl_1_bss_3A0;
static OMOBJ **lbl_1_bss_3A4;
static OMOBJ **lbl_1_bss_3A8;
static s32 lbl_1_bss_3B0;
static s32 lbl_1_bss_3B4;
static s16 lbl_1_bss_3B8;
static OMOBJ *lbl_1_bss_3BC[20];
static MGSCORE *lbl_1_bss_40C[4];
static s16 lbl_1_bss_41C[4];
static s16 lbl_1_bss_424[4];
static s16 lbl_1_bss_42C[4];
static s16 lbl_1_bss_434[4];
static float lbl_1_bss_43C[4];
static s32 lbl_1_bss_44C[4];
static s32 lbl_1_bss_45C[4];
static s32 lbl_1_bss_46C[4];
static s32 lbl_1_bss_47C[4];
static s32 lbl_1_bss_48C;
static s32 lbl_1_bss_490[4];
static s16 lbl_1_bss_4A0[16];
static s32 lbl_1_bss_4C0;
static OMOBJ *lbl_1_bss_4C4[2];
static OMOBJ **lbl_1_bss_4CC;
static struct {
    M572ModelCache cache[32];
    s32 unk100;
} lbl_1_bss_4D0;
static s32 lbl_1_bss_5D4;
static s32 lbl_1_bss_5D8[3];
static Vec lbl_1_bss_5E4[4];
static Vec lbl_1_bss_614[4];
static Vec lbl_1_bss_644[4];
static Vec lbl_1_bss_674[4];
static Vec lbl_1_bss_6A4;
static Vec lbl_1_bss_6B0;
static Vec lbl_1_bss_6BC;
static Vec lbl_1_bss_6C8;
static OMOBJMAN *lbl_1_bss_6D4;
static M572ListNode lbl_1_bss_6D8;

// TODO(shared header): game/gamework.h GWMgCoinBonusGet returns s16; original behaves as s32
static inline s32 M572BonusGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

static inline s16 M572PanGet(Vec *pos)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 32.0f + (64.0f * (screen.x / 576.0f));
    return ret;
}

static inline s16 M572VolGet(Vec *pos)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 96.0f + (31.0f * (screen.y / 480.0f));
    return ret;
}

static inline s16 M572PanRange(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + ((max - min) * (screen.x / 576.0f));
    return ret;
}

static inline s16 M572PanRangeF(Vec *pos, float min, float range)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + (range * (screen.x / 576.0f));
    return ret;
}

static inline s32 M572HitCheck(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

void fn_1_4D08(void)
{
    lbl_1_bss_6D8.prev = NULL;
    lbl_1_bss_6D8.next = NULL;
}

void fn_1_4D2C(u16 key, s16 val)
{
    M572ListNode *node;
    M572ListNode *list;
    M572ListNode *oldHead;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572ListNode), 0x10000000);
    node->key = key;
    node->val = val;
    list = &lbl_1_bss_6D8;
    oldHead = list->next;
    list->next = node;
    if (NULL != oldHead) {
        oldHead->prev = node;
    }
    node->prev = list;
    node->next = oldHead;
}

s16 fn_1_4DB4(s16 key)
{
    M572ListNode *node;
    M572ListNode *prev;
    M572ListNode *next;
    s16 val;

    node = lbl_1_bss_6D8.next;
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

void fn_1_4E58(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_4D0.cache[i].dataNum = 0;
        lbl_1_bss_4D0.cache[i].model = -1;
    }
}

s16 fn_1_4EB0(u32 dataNum)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_4D0.cache[i].dataNum) {
        return Hu3DModelLink(lbl_1_bss_4D0.cache[i].model);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_4D0.cache[i].dataNum == 0) {
        lbl_1_bss_4D0.cache[i].dataNum = dataNum;
        lbl_1_bss_4D0.cache[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        return lbl_1_bss_4D0.cache[i].model;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
}

void fn_1_4FC4(float t, Vec *a, Vec *b, Vec *out)
{
    float s;

    if (1.0f < t) {
        t = 1.0f;
    }
    s = sin(M_PI * (90.0f * t) / 180.0) * sin(M_PI * (90.0f * t) / 180.0);
    out->x = a->x + (s * (b->x - a->x));
    out->y = a->y + (s * (b->y - a->y));
    out->z = a->z + (s * (b->z - a->z));
}

void fn_1_5120(Vec *pos, Vec *up, Vec *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_6C8 = *pos;
    lbl_1_bss_6B0 = *target;
}

s32 fn_1_51AC(float t, Vec *up)
{
    Vec pos;
    Vec target;
    float t1;
    float t2;
    float s1;
    float s2;

    t1 = t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    s1 = sin(M_PI * (90.0f * t1) / 180.0) * sin(M_PI * (90.0f * t1) / 180.0);
    pos.x = lbl_1_bss_6C8.x + (s1 * (lbl_1_bss_6BC.x - lbl_1_bss_6C8.x));
    pos.y = lbl_1_bss_6C8.y + (s1 * (lbl_1_bss_6BC.y - lbl_1_bss_6C8.y));
    pos.z = lbl_1_bss_6C8.z + (s1 * (lbl_1_bss_6BC.z - lbl_1_bss_6C8.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = sin(M_PI * (90.0f * t2) / 180.0) * sin(M_PI * (90.0f * t2) / 180.0);
    target.x = lbl_1_bss_6B0.x + (s2 * (lbl_1_bss_6A4.x - lbl_1_bss_6B0.x));
    target.y = lbl_1_bss_6B0.y + (s2 * (lbl_1_bss_6A4.y - lbl_1_bss_6B0.y));
    target.z = lbl_1_bss_6B0.z + (s2 * (lbl_1_bss_6A4.z - lbl_1_bss_6B0.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_5D4 = 1;
    return 0;
}

s32 fn_1_54E0(float t, Vec *up)
{
    Vec pos;
    Vec target;
    float t1;
    float t2;
    float s1;
    float s2;
    s32 i;

    for (i = 0; i < 4; i++) {
        t1 = t;
        if (1.0f < t1) {
        t1 = 1.0f;
        }
        s1 = sin(M_PI * (90.0f * t1) / 180.0) * sin(M_PI * (90.0f * t1) / 180.0);
        pos.x = lbl_1_bss_674[i].x + (s1 * (lbl_1_bss_644[i].x - lbl_1_bss_674[i].x));
        pos.y = lbl_1_bss_674[i].y + (s1 * (lbl_1_bss_644[i].y - lbl_1_bss_674[i].y));
        pos.z = lbl_1_bss_674[i].z + (s1 * (lbl_1_bss_644[i].z - lbl_1_bss_674[i].z));
        t2 = t;
        if (1.0f < t2) {
        t2 = 1.0f;
        }
        s2 = sin(M_PI * (90.0f * t2) / 180.0) * sin(M_PI * (90.0f * t2) / 180.0);
        target.x = lbl_1_bss_614[i].x + (s2 * (lbl_1_bss_5E4[i].x - lbl_1_bss_614[i].x));
        target.y = lbl_1_bss_614[i].y + (s2 * (lbl_1_bss_5E4[i].y - lbl_1_bss_614[i].y));
        target.z = lbl_1_bss_614[i].z + (s2 * (lbl_1_bss_5E4[i].z - lbl_1_bss_614[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_5D4 = 1;
    return 0;
}

float fn_1_58C4(float cur, float target, float rate)
{
    float diff;
    float ret;

    diff = fmod(target - cur, 360.0);
    if (0.0f > diff) {
        diff += 360.0f;
    }
    if (180.0f < diff) {
        diff -= 360.0f;
    }
    ret = fmod(cur + (diff * rate), 360.0);
    if (0.0f > ret) {
        ret += 360.0f;
    }
    return ret;
}

void fn_1_59C8(s32 speed)
{
    if (lbl_1_bss_5D8[0] >= 0) {
        if (speed < 0) {
        speed = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_5D8[0], speed);
    }
    lbl_1_bss_5D8[0] = -1;
}

void fn_1_5A34(s16 model, char *name, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(model, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

// Small helpers: defined first so that CodeWarrior inlines them into the functions below
s32 fn_1_5A8C(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

// distance check helper
s32 fn_1_5AC8(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

s32 fn_1_5B28(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + ((screen.x / 576.0f) * (max - min));
    return ret;
}

s32 fn_1_5BEC(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + ((screen.y / 480.0f) * (max - min));
    return ret;
}

void fn_1_5CB0(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M572Boss *boss;

    boss = obj->data;
    if (motNo == 8) {
        Hu3DMotionSpeedSet(boss->model, 2.0f);
    }
    else {
        Hu3DMotionSpeedSet(boss->model, 1.0f);
    }
    if (boss->motion != motNo) {
        if (motNo == 2 || motNo == 13) {
        HuAudFXPlay(0x2DB);
        }
        else if (motNo == 14) {
        HuAudFXPlay(0x2DD);
        }
        boss->motion = motNo;
        Hu3DMotionShiftSet(boss->model, lbl_1_bss_4A0[motNo], 0.0f, shift, attr);
        if (motNo == 14) {
        HuAudJinglePlay(0x7A);
        }
        if (motNo == 13) {
        HuAudJinglePlay(0x79);
        }
    }
}

void fn_1_5DB8(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M572Boss *boss;

    boss = obj->data;
    boss->motion = motNo;
    Hu3DMotionShiftSet(boss->model, lbl_1_bss_4A0[motNo], 0.0f, shift, attr);
}

void fn_1_5E34(OMOBJ *obj, s32 motNo)
{
    M572Boss *boss;

    boss = obj->data;
    boss->motion = motNo;
    Hu3DMotionSet(boss->model, lbl_1_bss_4A0[motNo]);
}

void fn_1_5E94(OMOBJ *obj)
{
    M572Boss *boss;

    boss = obj->data;
    if (boss->counter % 3 == 0) {
        Hu3DModelHookObjReset(boss->model, "a-itemhook-l");
        Hu3DModelHookSet(boss->model, "a-itemhook-r", boss->hookR);
        Hu3DModelAttrReset(boss->hookR, 1);
        Hu3DModelAttrSet(boss->hookL, 1);
        return;
    }
    if (boss->counter % 3 == 1) {
        Hu3DModelHookObjReset(boss->model, "a-itemhook-r");
        Hu3DModelHookSet(boss->model, "a-itemhook-l", boss->hookL);
        Hu3DModelAttrReset(boss->hookL, 1);
        Hu3DModelAttrSet(boss->hookL, 0x40000002);
        Hu3DMotionTimeSet(boss->hookL, 0.0f);
        Hu3DModelAttrSet(boss->hookR, 1);
        return;
    }
    if (boss->counter % 3 == 2) {
        Hu3DModelHookObjReset(boss->model, "a-itemhook-r");
        Hu3DModelHookObjReset(boss->model, "a-itemhook-l");
        Hu3DModelAttrSet(boss->hookR, 1);
        Hu3DModelAttrSet(boss->hookL, 1);
    }
}

void fn_1_601C(OMOBJ *obj)
{
    M572Boss *boss;

    boss = obj->data;
    if (boss->counter % 3 == 0) {
        boss->rot.y = 90.0f;
        Hu3DModelHookObjReset(boss->model2, "itemhook1");
        Hu3DModelHookSet(boss->model2, "itemhook2", boss->model);
        boss->model2RotY = 180.0f;
        return;
    }
    if (boss->counter % 3 == 1) {
        boss->rot.y = 270.0f;
        Hu3DModelHookObjReset(boss->model2, "itemhook2");
        Hu3DModelHookSet(boss->model2, "itemhook1", boss->model);
        boss->model2RotY = 0.0f;
        return;
    }
    if (boss->counter % 3 == 2) {
        boss->rot.y = 90.0f;
        Hu3DModelHookObjReset(boss->model2, "itemhook1");
        Hu3DModelHookSet(boss->model2, "itemhook2", boss->model);
        boss->model2RotY = 180.0f;
    }
}

void fn_1_619C(OMOBJ *obj)
{
    M572Boss *boss;

    boss = obj->data;
    switch (boss->state) {
        case 1:
        fn_1_5CB0(obj, 2, 8.0f, 0);
        break;
        case 2:
        if (boss->timer == 0) {
            fn_1_5CB0(obj, 3, 8.0f, 0);
            HuAudFXPlay(0x969);
        }
        else if (boss->timer > 5) {
            if (boss->timer > 30) {
                boss->state = 0;
                fn_1_5CB0(obj, 0, 8.0f, 0x40000001);
                Hu3DModelAttrSet(boss->model, 1);
            }
            else {
                boss->pos.y = boss->baseY + (300.0 * sin(M_PI * boss->sinAngle / 180.0));
                boss->sinAngle += 3.6f;
            }
        }
        boss->timer++;
        break;
        case 3:
        boss->rot.y = 90.0f;
        boss->pos.x = boss->pos.y = boss->pos.z = 0.0f;
        boss->counter = 0;
        fn_1_601C(obj);
        fn_1_5E94(obj);
        fn_1_5CB0(obj, (boss->counter % 3) + 5, 0.0f, 0x40000002);
        Hu3DMotionSpeedSet(boss->model, 0.0f);
        boss->zSwing = -60.0f;
        boss->zBase = 0.0f;
        boss->swingAngle = -90.0f;
        boss->model2RotX = 0.0f;
        boss->model2RotY = 180.0f;
        Hu3DModelRotSet(boss->model2, boss->model2RotX, boss->model2RotY, boss->zBase + boss->zSwing);
        Hu3DModelAttrReset(boss->model, 1);
        Hu3DModelAttrReset(boss->model2, 1);
        boss->state = 4;
        break;
        case 4:
        boss->zSwing = (90.0 * sin(M_PI * boss->swingAngle / 180.0)) / 1.5;
        boss->swingAngle += 1.0f;
        boss->unk60++;
        Hu3DModelRotSet(boss->model2, boss->model2RotX, boss->model2RotY, boss->zBase + boss->zSwing);
        if (boss->unk60 > 180) {
            boss->state = 5;
            boss->timer = 0;
        }
        else {
            if (boss->unk60 == 30) {
                Hu3DModelAttrReset(boss->model, 0x40000002);
                Hu3DMotionSpeedSet(boss->model, 1.0f);
                if (boss->counter % 3 == 1) {
                    Hu3DModelAttrReset(boss->hookL, 0x40000002);
                    Hu3DModelAttrSet(boss->hookL, 0);
                }
            }
            if (boss->counter == 1 && boss->unk60 == 102) {
                HuAudFXPlay(0x96A);
            }
        }
        break;
        case 5:
        if (boss->timer > 30) {
            boss->state = 4;
            boss->timer = 0;
            boss->unk60 = 0;
            boss->counter++;
            fn_1_601C(obj);
            fn_1_5E94(obj);
            fn_1_5CB0(obj, (boss->counter % 3) + 5, 0.0f, 0x40000002);
            Hu3DMotionSpeedSet(boss->model, 0.0f);
            if (boss->counter >= 3) {
                boss->state = 0;
            }
        }
        else {
            boss->timer++;
        }
        break;
        case 6:
        if (boss->timer == 0) {
            if (fn_1_89EC() == 0) {
                fn_1_5CB0(obj, 14, 8.0f, 0);
            }
            else {
                fn_1_5CB0(obj, 13, 8.0f, 0);
            }
        }
        break;
        case 7:
        boss->moveStart.x = boss->pos.x;
        boss->moveStart.y = boss->pos.y;
        boss->moveStart.z = boss->pos.z;
        boss->moveStep.x = (boss->moveTarget.x - boss->moveStart.x) / (float)boss->moveFrames;
        boss->moveStep.y = (boss->moveTarget.y - boss->moveStart.y) / (float)boss->moveFrames;
        boss->moveStep.z = (boss->moveTarget.z - boss->moveStart.z) / (float)boss->moveFrames;
        boss->rot.y = 180.0 * (atan2(boss->moveTarget.x - boss->pos.x, boss->moveTarget.z - boss->pos.z) / M_PI);
        boss->state = 8;
        fn_1_5CB0(obj, 1, 8.0f, 0x40000001);
        break;
        case 8:
        if (boss->timer > boss->moveFrames) {
            if (boss->nextState != -1) {
                boss->state = boss->nextState;
                boss->nextState = -1;
                boss->timer = 0;
            }
            else {
                boss->state = 0;
            }
        }
        else {
            boss->timer++;
            boss->pos.x += boss->moveStep.x;
            boss->pos.y += boss->moveStep.y;
            boss->pos.z += boss->moveStep.z;
        }
        break;
        case 9:
        boss->sinAngle = 0.0f;
        boss->baseY = boss->pos.y;
        boss->state = 10;
        break;
        case 10:
        if (boss->timer > boss->hopFrames) {
            if (boss->hopWait > 0) {
                boss->state = 11;
                boss->timer = 0;
            }
            else if (boss->nextState != -1) {
                boss->state = boss->nextState;
                boss->nextState = -1;
                boss->timer = 0;
            }
            else {
                boss->state = 0;
            }
            fn_1_5CB0(obj, 0, 8.0f, 0x40000001);
        }
        else {
            fn_1_5CB0(obj, 3, 8.0f, 0);
            boss->pos.y = boss->baseY + (100.0 * sin(M_PI * boss->sinAngle / 180.0));
            boss->pos.x = boss->pos.x + ((boss->hopDist * sin(M_PI * boss->rot.y / 180.0)) / boss->hopFrames);
            boss->pos.z = boss->pos.z + ((boss->hopDist * cos(M_PI * boss->rot.y / 180.0)) / boss->hopFrames);
            boss->timer++;
            boss->sinAngle += 180.0f / (float)boss->hopFrames;
        }
        break;
        case 11:
        if (boss->timer > boss->hopWait) {
            if (boss->nextState != -1) {
                boss->state = boss->nextState;
                boss->nextState = -1;
                boss->timer = 0;
            }
            else {
                boss->state = 0;
            }
        }
        else {
            boss->timer++;
            boss->pos.y = boss->baseY + (100.0 * sin(M_PI * (boss->sinAngle + (float)boss->timer) / 180.0));
        }
        break;
        case 12:
        fn_1_5CB0(obj, 1, 8.0f, 0x40000001);
        if (boss->timer > 30) {
            boss->state = 7;
            boss->moveTarget.x = 180.0f;
            boss->moveTarget.y = boss->pos.y;
            boss->moveTarget.z = -800.0f;
            boss->moveFrames = 30;
            boss->nextState = 13;
            boss->timer = 0;
        }
        else {
            boss->timer++;
            boss->rot.y += 3.6666667f;
        }
        break;
        case 13:
        boss->state = 9;
        boss->nextState = 15;
        boss->hopFrames = 40;
        boss->hopWait = 0;
        boss->hopDist = 200.0f;
        boss->timer = 0;
        break;
        case 14:
        boss->state = 7;
        boss->moveTarget.x = 410.0f;
        boss->moveTarget.y = 0.0f;
        boss->moveTarget.z = -880.0f;
        boss->moveFrames = 30;
        boss->nextState = 15;
        boss->timer = 0;
        break;
        case 15:
        fn_1_5CB0(obj, 8, 8.0f, 0x40000001);
        if (boss->timer > 180) {
            boss->rot.x = 0.0f;
            boss->state = 9;
            boss->nextState = 16;
            boss->hopFrames = 45;
            boss->hopWait = 15;
            boss->hopDist = 100.0f;
            boss->timer = 0;
        }
        else {
            boss->timer++;
            boss->pos.x += -0.075f;
            boss->pos.y += 4.3333335f;
            boss->pos.z += -0.575f;
            boss->rot.y = 215.0f;
            boss->rot.x = 10.0f;
        }
        break;
        case 16:
        boss->state = 7;
        boss->moveTarget.x = 220.0f;
        boss->moveTarget.y = 860.0f;
        boss->moveTarget.z = -1050.0f;
        boss->moveFrames = 30;
        boss->nextState = 17;
        boss->timer = 0;
        break;
        case 17:
        fn_1_5CB0(obj, 10, 8.0f, 0x40000001);
        if (boss->timer > 120) {
            boss->state = 7;
            boss->moveTarget.x = 10.0f;
            boss->moveTarget.y = 860.0f;
            boss->moveTarget.z = -1070.0f;
            boss->moveFrames = 30;
            boss->nextState = 18;
            boss->timer = 0;
        }
        else {
            boss->rot.y = fn_1_58C4(boss->rot.y, 0.0f, 0.5f);
            boss->timer++;
        }
        break;
        case 18:
        fn_1_5CB0(obj, 8, 8.0f, 0x40000001);
        if (boss->timer > 180) {
            boss->rot.x = 0.0f;
            boss->state = 9;
            boss->nextState = 19;
            boss->hopFrames = 45;
            boss->hopWait = 20;
            boss->hopDist = 100.0f;
            boss->timer = 0;
        }
        else {
            boss->timer++;
            boss->pos.y += 3.2777777f;
            boss->rot.y = -161.0f;
            boss->rot.x = 10.0f;
        }
        break;
        case 19:
        boss->state = 7;
        boss->moveTarget.x = -180.0f;
        boss->moveTarget.y = 1450.0f;
        boss->moveTarget.z = -1150.0f;
        boss->moveFrames = 30;
        boss->nextState = 21;
        boss->baseY = boss->pos.y;
        boss->sinAngle = 0.0f;
        boss->timer = 0;
        break;
        case 20:
        fn_1_5CB0(obj, 9, 8.0f, 0x40000001);
        if (boss->timer > 120) {
            boss->state = 0;
            boss->timer = 0;
        }
        else {
            boss->rot.y = fn_1_58C4(boss->rot.y, 0.0f, 0.5f);
            boss->timer++;
        }
        break;
        case 21:
        if ((float)boss->timer > 60.0f) {
            boss->state = 22;
            fn_1_5CB0(obj, 4, 8.0f, 0);
            boss->timer = 0;
        }
        else {
            fn_1_5CB0(obj, 3, 8.0f, 0);
            boss->pos.y = boss->baseY + (450.0 * sin(M_PI * boss->sinAngle / 180.0));
            boss->pos.x = boss->pos.x + ((200.0 * sin(M_PI * boss->rot.y / 180.0)) / 90.0);
            boss->pos.z = boss->pos.z + ((200.0 * cos(M_PI * boss->rot.y / 180.0)) / 90.0);
            boss->timer++;
            boss->sinAngle += 2.0f;
        }
        break;
        case 22:
        boss->timer++;
        if (boss->timer > 30) {
            fn_1_5CB0(obj, 9, 8.0f, 0x40000001);
        }
        boss->rot.y = fn_1_58C4(boss->rot.y, 0.0f, 0.5f);
        break;
        case 24:
        if (boss->timer > 40) {
            boss->timer = 0;
            boss->state = 25;
        }
        else {
            boss->timer++;
        }
        break;
        case 25:
        boss->pos.x = lbl_1_data_9C[boss->effectNo].x;
        boss->pos.y = lbl_1_data_9C[boss->effectNo].y;
        boss->pos.z = lbl_1_data_9C[boss->effectNo].z;
        boss->rot.x = lbl_1_data_B4[boss->effectNo].x;
        boss->rot.y = lbl_1_data_B4[boss->effectNo].y;
        boss->rot.z = lbl_1_data_B4[boss->effectNo].z;
        Hu3DModelAttrReset(boss->model, 1);
        boss->state = 26;
        fn_1_5DB8(obj, 1, 8.0f, 0x40000001);
        Hu3DModelAttrReset(boss->effect[boss->effectNo], 0x40000002);
        Hu3DMotionTimeSet(boss->effect[boss->effectNo], 0.0f);
        if (boss->effectNo == 0) {
            HuAudFXPlay(0x978);
        }
        else if (boss->effectNo == 1) {
            HuAudFXPlay(0x979);
        }
        break;
        case 26:
        if (boss->effectNo % 2 == 0) {
            boss->pos.x += 2.0f;
        }
        else {
            boss->pos.x -= 2.0f;
        }
        if (boss->timer > 100) {
            boss->timer = 0;
            boss->state = 28;
            if (boss->effectNo % 2 == 0) {
                fn_1_5CB0(obj, 11, 8.0f, 0);
                Hu3DModelHookSet(boss->model, "a-itemhook-l", boss->effectItem);
                Hu3DModelAttrReset(boss->effectItem, 1);
                Hu3DModelAttrReset(boss->effectItem, 0x40000002);
            }
            else {
                fn_1_5CB0(obj, 12, 8.0f, 0);
            }
        }
        else {
            boss->timer++;
        }
        break;
        case 27:
        if (boss->effectNo % 2 == 0) {
            boss->pos.x -= 3.3333333f;
        }
        else {
            boss->pos.x += 3.3333333f;
        }
        if (boss->timer > 60) {
            boss->timer = 0;
            boss->state = 24;
            boss->effectNo++;
            if (boss->effectNo >= 2) {
                boss->effectNo = 0;
                fn_1_5DB8(obj, 0, 0.0f, 0);
                boss->state = 23;
            }
        }
        else {
            boss->timer++;
        }
        break;
        case 28:
        if (boss->timer > 112) {
            boss->timer = 0;
            boss->state = 27;
            fn_1_5DB8(obj, 1, 8.0f, 0);
            Hu3DModelHookObjReset(boss->model, "a-itemhook-l");
            Hu3DModelAttrSet(boss->effectItem, 1);
        }
        else {
            boss->timer++;
        }
        if (boss->effectNo == 0 && boss->timer == 52) {
            HuAudFXPlayPan(0x96A, 32);
        }
        break;
    }
    Hu3DModelPosSet(boss->model, boss->pos.x, boss->pos.y, boss->pos.z);
    Hu3DModelRotSet(boss->model, boss->rot.x, boss->rot.y, boss->rot.z);
}

void fn_1_85E4(OMOBJ *obj)
{
    M572Boss *boss;
    s32 i;

    boss = obj->data;
    boss->model = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0007, 0x10000000, HEAP_MODEL));
    if (obj->work[0] == 0) {
        boss->model2 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0017, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(boss->model2, 1);
        Hu3DModelPosSet(boss->model2, 0.0f, 1050.0f, 300.0f);
        Hu3DModelRotSet(boss->model2, 0.0f, 180.0f, 0.0f);
        Hu3DMotionClusterSpeedSet(boss->model2, 0, 1.0f);
        Hu3DModelClusterAttrSet(boss->model2, 0, 0xC0000001);
        boss->hookR = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001D, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(boss->hookR, 1);
        boss->hookL = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001B, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(boss->hookL, 0x40000002);
        Hu3DModelAttrSet(boss->hookL, 1);
    }
    else if (obj->work[0] == 1) {
    }
    else if (obj->work[0] == 2) {
        for (i = 0; i < 2; i++) {
            boss->effect[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x800002, 0x10000000, HEAP_MODEL));
            Hu3DModelPosSet(boss->effect[i], lbl_1_data_CC[i].x, lbl_1_data_CC[i].y, lbl_1_data_CC[i].z);
            Hu3DModelAttrSet(boss->effect[i], 0x40000002);
            if (i == 0) {
                Hu3DModelScaleSet(boss->effect[i], 1.0f, 1.0f, 1.0f);
            }
            else {
                Hu3DModelScaleSet(boss->effect[i], -1.0f, 1.0f, 1.0f);
            }
        }
        boss->effectItem = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001C, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(boss->effectItem, 0x40000002);
        Hu3DModelAttrSet(boss->effectItem, 1);
    }
    for (i = 0; i < 15; i++) {
        lbl_1_bss_4A0[i] = Hu3DJointMotion(boss->model, HuDataSelHeapReadNum(lbl_1_data_34[i], 0x10000000, HEAP_MODEL));
    }
    boss->motion = 0;
    Hu3DMotionSet(boss->model, lbl_1_bss_4A0[0]);
    Hu3DModelAttrSet(boss->model, 0x40000001);
    Hu3DModelShadowSet(boss->model);
    boss->pos.x = lbl_1_data_70.x;
    boss->pos.y = lbl_1_data_70.y;
    boss->pos.z = lbl_1_data_70.z;
    boss->rot.x = boss->rot.y = boss->rot.z = 0.0f;
    boss->state = 0;
    boss->nextState = -1;
    boss->timer = 0;
    boss->unk28 = 0.0f;
    boss->unk60 = 0;
    boss->counter = 0;
    boss->baseY = boss->pos.y;
    boss->sinAngle = 0.0f;
    boss->effectNo = 0;
    obj->objFunc = fn_1_619C;
}

s32 fn_1_89EC(void)
{
    s32 sum;
    s32 i;

    sum = 0;
    for (i = 0; i < 4; i++) {
        sum += lbl_1_bss_47C[i];
    }
    return sum;
}

void fn_1_8A3C(OMOBJ *obj)
{
    s32 i;

    if (MgSeqModeGet() >= 5) {
        for (i = 0; i < 4; i++) {
            MgScoreWinDispSet(lbl_1_bss_434[i], 1);
            espDispOn(lbl_1_bss_42C[i]);
            espDispOn(lbl_1_bss_424[i]);
            espDispOn(lbl_1_bss_41C[i]);
            MgScoreDispOn(lbl_1_bss_40C[i]);
            if (lbl_1_bss_47C[i] > 99) {
                MgScoreValueSet(lbl_1_bss_40C[i], 99);
            }
            else {
                MgScoreValueSet(lbl_1_bss_40C[i], lbl_1_bss_47C[i]);
            }
            if (lbl_1_bss_45C[i] != 0) {
                if (lbl_1_bss_46C[i] > 12) {
                    lbl_1_bss_45C[i] = 0;
                    lbl_1_bss_46C[i] = 0;
                    lbl_1_bss_43C[i] = 1.0f;
                    MgScoreDigitScaleSet(lbl_1_bss_40C[i], lbl_1_bss_43C[i], lbl_1_bss_43C[i]);
                }
                else {
                    if (lbl_1_bss_46C[i] < 4) {
                        if ((lbl_1_bss_43C[i] += 0.2f) >= 1.8f) {
                            lbl_1_bss_43C[i] = 1.8f;
                        }
                    }
                    else {
                        if ((lbl_1_bss_43C[i] -= 0.1f) <= 1.0f) {
                            lbl_1_bss_43C[i] = 1.0f;
                        }
                    }
                    lbl_1_bss_46C[i]++;
                    MgScoreDigitScaleSet(lbl_1_bss_40C[i], lbl_1_bss_43C[i], lbl_1_bss_43C[i]);
                }
            }
        }
    }
}

void fn_1_8D6C(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_434[i] = MgScoreWinCreate(0x70, 0x28);
        MgScoreWinTPLvlSet(lbl_1_bss_434[i], 0.85f);
        MgScoreWinPosSet(lbl_1_bss_434[i], lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        MgScoreWinDispSet(lbl_1_bss_434[i], 0);
        lbl_1_bss_42C[i] = espEntry(lbl_1_data_0[lbl_1_bss_490[i]], 0x63, 0);
        espDispOff(lbl_1_bss_42C[i]);
        espDrawNoSet(lbl_1_bss_42C[i], 0);
        espPosSet(lbl_1_bss_42C[i], lbl_1_data_7C[i][0] - 38.0f, lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_42C[i], 1);
        if (lbl_1_bss_48C == 0) {
            lbl_1_bss_424[i] = espEntry(0x7E001E, 0x63, 0);
        }
        else if (lbl_1_bss_48C == 1) {
            lbl_1_bss_424[i] = espEntry(0x7F0014, 0x63, 0);
        }
        else {
            lbl_1_bss_424[i] = espEntry(0x800006, 0x63, 0);
        }
        espDispOff(lbl_1_bss_424[i]);
        espDrawNoSet(lbl_1_bss_424[i], 0);
        espPosSet(lbl_1_bss_424[i], lbl_1_data_7C[i][0] - 15.0f, lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_424[i], 1);
        lbl_1_bss_41C[i] = espEntry(0x960030, 0x63, 15);
        espDispOff(lbl_1_bss_41C[i]);
        espDrawNoSet(lbl_1_bss_41C[i], 0);
        espPosSet(lbl_1_bss_41C[i], 4.0f + lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_41C[i], 1);
        lbl_1_bss_40C[i] = MgScoreCreate(0x960031, -1, 1);
        MgScoreValueSet(lbl_1_bss_40C[i], 0);
        MgScorePosSet(lbl_1_bss_40C[i], 22.0f + lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        MgScoreMaxDigitSet(lbl_1_bss_40C[i], 2);
        MgScoreDispOff(lbl_1_bss_40C[i]);
        MgScorePriSet(lbl_1_bss_40C[i], 0x63);
        lbl_1_bss_45C[i] = 0;
        lbl_1_bss_46C[i] = 0;
        lbl_1_bss_44C[i] = 0;
        lbl_1_bss_43C[i] = 1.0f;
    }
    obj->objFunc = fn_1_8A3C;
}

void fn_1_92A0(OMOBJ *obj)
{
    if (lbl_1_bss_4C0 != 0) {
        MgActorExec();
    }
}

void fn_1_92D4(void)
{
    lbl_1_bss_4C0 = 1;
    lbl_1_bss_4C4[0] = omAddObjEx(lbl_1_bss_6D4, 0x64, 0, 0, -1, fn_1_92A0);
}

void fn_1_9334(s32 flag)
{
    lbl_1_bss_4C0 = flag;
}

void fn_1_9344(s32 c0, s32 c1, s32 c2, s32 c3, s32 type)
{
    lbl_1_bss_490[0] = c0;
    lbl_1_bss_490[1] = c1;
    lbl_1_bss_490[2] = c2;
    lbl_1_bss_490[3] = c3;
    lbl_1_bss_48C = type;
    omAddObjEx(lbl_1_bss_6D4, 0x65, 0, 0, -1, fn_1_8D6C);
}

void fn_1_93EC(s32 idx, s32 val)
{
    lbl_1_bss_47C[idx] = val;
}

void fn_1_9404(s32 type)
{
    s32 i;

    if (type == 0) {
        lbl_1_bss_3B8 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001A, 0x10000000, HEAP_MODEL));
    }
    else if (type == 1) {
        lbl_1_bss_3B8 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0011, 0x10000000, HEAP_MODEL));
    }
    else {
        lbl_1_bss_3B8 = Hu3DModelCreate(HuDataSelHeapReadNum(0x800003, 0x10000000, HEAP_MODEL));
    }
    Hu3DModelAttrSet(lbl_1_bss_3B8, 1);
    for (i = 0; i < 20; i++) {
        lbl_1_bss_3BC[i] = NULL;
    }
}

void fn_1_94F8(OMOBJ *obj)
{
    M572Coin *coin;
    s32 i;

    coin = obj->data;
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_3B4--;
    for (i = 0; i < 20; i++) {
        if (obj == lbl_1_bss_3BC[i]) {
        lbl_1_bss_3BC[i] = NULL;
        break;
        }
    }
    omDelObjEx(lbl_1_bss_6D4, obj);
}

void fn_1_95C8(OMOBJ *obj)
{
    M572Coin *coin;
#ifdef TARGET_PC
    M572Coin last;
#endif

    coin = obj->data;
    switch (coin->state) {
        case 0:
            Hu3D2Dto3D(&coin->screen, 1, &coin->target);
            coin->vel.x = (coin->target.x - coin->pos.x) / (30.0f - (float)coin->timer);
            coin->vel.y = (coin->target.y - coin->pos.y) / (30.0f - (float)coin->timer);
            coin->vel.z = (coin->target.z - coin->pos.z) / (30.0f - (float)coin->timer);
            coin->pos.x = coin->pos.x + coin->vel.x;
            coin->pos.y = coin->pos.y + coin->vel.y;
            coin->pos.z = coin->pos.z + coin->vel.z;
            coin->rot.y += 10.0f;
            coin->timer++;
            if ((float)coin->timer > 30.0f) {
                coin->pos.y = coin->target.y;
                coin->pos.y = coin->target.y;
                coin->pos.y = coin->target.y;
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
                last = *coin;
                coin = &last;
#endif
                fn_1_94F8(obj);
                lbl_1_bss_47C[coin->playerNo]++;
                lbl_1_bss_45C[coin->playerNo] = 1;
                HuAudFXPlay(0x96D);
            }
        break;
    }
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    omSetRot(obj, coin->rot.x, coin->rot.y, coin->rot.z);
}

void fn_1_98BC(OMOBJ *obj)
{
    M572Coin *coin;
    s32 i;

    coin = obj->data;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_3B8);
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    omSetRot(obj, coin->rot.x, coin->rot.y, coin->rot.z);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 20; i++) {
        if (NULL == lbl_1_bss_3BC[i]) {
            lbl_1_bss_3BC[i] = obj;
            break;
        }
    }
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    obj->objFunc = fn_1_95C8;
}

void fn_1_99CC(Vec *pos, s32 playerNo)
{
    OMOBJ *obj;
    M572Coin *coin;

    lbl_1_bss_3B4++;
    obj = omAddObjEx(lbl_1_bss_6D4, 0x66, 1, 0, -1, fn_1_98BC);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Coin), 0x10000000);
    coin = obj->data;
    coin->state = 0;
    coin->timer = 0;
    coin->screen.x = lbl_1_data_7C[playerNo][0];
    coin->screen.y = 20.0f + lbl_1_data_7C[playerNo][1];
    coin->screen.z = 1500.0f;
    coin->rot.x = coin->rot.y = coin->rot.z = 0.0f;
    coin->pos.x = pos->x;
    coin->pos.y = pos->y;
    coin->pos.z = pos->z;
    coin->vel.x = coin->target.y = coin->vel.z = 0.0f;
    coin->playerNo = playerNo;
}

void fn_1_9B1C(OMOBJ *obj)
{
    M572Pop *pop;
#ifdef TARGET_PC
    M572Pop last;
#endif
    M572Coin *coin;
    OMOBJ *coinObj;
    s32 playerNo;

    pop = obj->data;
    if (pop->state % 15 == 0) {
        playerNo = pop->playerNo;
        lbl_1_bss_3B4++;
        coinObj = omAddObjEx(lbl_1_bss_6D4, 0x66, 1, 0, -1, fn_1_98BC);
        coinObj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Coin), 0x10000000);
        coin = coinObj->data;
        coin->state = 0;
        coin->timer = 0;
        coin->screen.x = lbl_1_data_7C[playerNo][0];
        coin->screen.y = 20.0f + lbl_1_data_7C[playerNo][1];
        coin->screen.z = 1500.0f;
        coin->rot.x = coin->rot.y = coin->rot.z = 0.0f;
        coin->pos.x = pop->pos.x;
        coin->pos.y = pop->pos.y;
        coin->pos.z = pop->pos.z;
        coin->vel.x = coin->target.y = coin->vel.z = 0.0f;
        coin->playerNo = playerNo;
        pop->kind--;
        if (pop->kind <= 0) {
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
            last = *pop;
            pop = &last;
#endif
            omDelObjEx(lbl_1_bss_6D4, obj);
        }
    }
    pop->state++;
}

void fn_1_9CC8(Vec *pos, s32 playerNo, s32 kind)
{
    OMOBJ *obj;
    M572Pop *pop;

    obj = omAddObjEx(lbl_1_bss_6D4, 0x66, 0, 0, -1, fn_1_9B1C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Pop), 0x10000000);
    pop = obj->data;
    pop->pos.x = pos->x;
    pop->pos.y = pos->y;
    pop->pos.z = pos->z;
    pop->playerNo = playerNo;
    pop->kind = kind;
    pop->state = 0;
}

s32 fn_1_9D7C(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_3BC[i] != NULL) {
        return 1;
        }
    }
    return 1;
}

void fn_1_9DD0(void)
{
    lbl_1_bss_3B0 = -1;
}

void fn_1_9DE4(void)
{
    lbl_1_bss_3B0 = HuAudSStreamPlay(0x3D);
}

void fn_1_9E14(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_3B0, 100);
}

s32 fn_1_9E44(Vec *a, Vec *b, float r1, float r2)
{
    float dx;
    float dy;
    float dz;
    float sum;
    float d;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    d = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
    sum = r1 + r2;
    if (sum > d) {
        return 1;
    }
    return 0;
}

s32 fn_1_A03C(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

// distance helpers
float fn_1_A09C(float x1, float z1, float x2, float z2)
{
    float dx = x1 - x2;
    float dz = z1 - z2;
    float d;

    d = sqrtf((dx * dx) + (dz * dz));
    return d;
}

s32 fn_1_A20C(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

// pan/volume helpers
s32 fn_1_A248(Vec *pos)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 32.0f + (64.0f * (screen.x / 576.0f));
    return ret;
}

s32 fn_1_A2C4(Vec *pos)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 96.0f + (31.0f * (screen.y / 480.0f));
    return ret;
}


static u32 lbl_1_data_1A4[8] = { 0x8C0000, 0x8C0006, 0x8C0031, 0x8C0001, 0x870099, 0x87009A, 0x8C0078, 0x8C006E };
static u32 lbl_1_data_1C4[9] = { 0x7F0003, 0x7F0004, 0x7F0005, 0x7F0006, 0x7F0007, 0x7F0008, 0x7F0009, 0x7F000A, 0x7F000B };
static OMCAMERAVIEW lbl_1_data_1E8 = { { 0.0f, 221.5f, -500.0f }, { 4.4f, 0.0f, 0.0f }, 526.0f };
static OMCAMERAVIEW lbl_1_data_204 = { { 0.0f, 350.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1729.0f };
static OMCAMERAVIEW lbl_1_data_220 = { { 0.0f, 221.5f, -500.0f }, { 4.4f, 0.0f, 0.0f }, 1200.0f };
static Vec lbl_1_data_23C[4] = { { -360.0f, 0.0f, 0.0f }, { -120.0f, 0.0f, 0.0f }, { 120.0f, 0.0f, 0.0f }, { 360.0f, 0.0f, 0.0f } };
static s32 lbl_1_data_26C[4] = { 1, 3, 5, 7 };
static float lbl_1_data_27C[9] = { -480.0f, -360.0f, -240.0f, -120.0f, 0.0f, 120.0f, 240.0f, 360.0f, 480.0f };
static Vec lbl_1_data_2A0[5] = {
    { -240.0f, 0.0f, -450.0f },
    { -80.36f, 0.0f, -450.0f },
    { 80.36f, 0.0f, -450.0f },
    { 240.66f, 0.0f, -450.0f },
    { 0.0f, 100.0f, -800.0f },
};
static Vec lbl_1_data_2DC[2] = { { 1000.0f, 1700.0f, -900.0f }, { 1100.0f, 1800.0f, -800.0f } };
static Vec lbl_1_data_2F4[2] = { { -1100.0f, 2700.0f, -500.0f }, { -1000.0f, 2900.0f, -400.0f } };
static Vec lbl_1_data_30C[2] = { { -10.0f, 30.0f, 0.0f }, { -10.0f, 30.0f, 0.0f } };
static Vec lbl_1_data_324[2] = { { 60.0f, 30.0f, 0.0f }, { 60.0f, 30.0f, 0.0f } };
static Vec lbl_1_data_33C = { 0.0f, 10000.0f, 10000.0f };
static Vec lbl_1_data_348 = { 0.0f, 0.0f, 0.0f };
static GXColor lbl_1_data_354 = { 0xFF, 0xFF, 0xFF, 0xFF };
static Vec lbl_1_data_358 = { -100.0f, 8000.0f, 0.0f };
static Vec lbl_1_data_364 = { 0.0f, 1.0f, 0.0f };
static Vec lbl_1_data_370 = { 0.0f, 0.0f, 0.0f };
static MGSEQ_PARAM lbl_1_data_37C = {
    10, 0, fn_1_2974, fn_1_2AD8, NULL, fn_1_2C9C, fn_1_2CFC, fn_1_2DF0, fn_1_30FC, NULL, NULL,
};
static s32 lbl_1_data_3A4[3][225] = {
    {
        0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 1, -1, 0,
        0, 1, 0, -1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, -1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0,
        0, 1, 0, -1, 0, -1, 1, 0, 1, 0, -1, 0, 0, 1, 0,
        0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 0, 0, 0, 0, -1, 0, 0, 0, 0, 5, 1, -1, 0, 0,
        0, 1, -1, 0, 0, 0, 0, 0, 5, -1, 0, 0, 0, -1, 0,
        0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 5, 0, 0,
        0, 0, 0, 5, -1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
        0, -1, 0, 0, 0, -1, 0, 1, 0, 0, 1, 0, 1, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, -1, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, -1, 1, -1, 0, 1, 0, 0,
        -1, 0, 0, 0, 0, 0, -1, 0, 0, 0, 1, 0, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0,
        0, 0, 1, 0, -1, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0,
        1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 1, 5, -1, 0, -1, 0, 1, 0,
        0, 0, -1, 0, 0, 0, 0, -1, 0, 1, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 5, 0, 1, 0, 0,
        0, -1, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, -1, 0, -1,
        0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1, 0,
        0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 5, 0, -1,
        0, 0, 0, 0, -1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
        -1, 0, 0, 5, 0, -1, 0, 0, 0, 0, 0, 0, -1, 0, 0,
        0, 1, 1, 0, 1, 1, 0, 0, 1, 1, -1, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    {
        0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
        0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, -1, 1,
        -1, 0, -1, 1, -1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
        5, 0, 5, 0, 0, 0, 5, 0, 5, 0, 0, 0, 0, 0, 0,
        0, 0, 0, -1, 1, -1, 0, 0, 0, -1, 1, -1, 0, 0, 0,
        1, -1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
        0, 0, 0, -1, -1, 1, -1, 0, -1, 1, -1, -1, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1,
        0, 1, 0, 0, 0, -1, 0, 0, 0, -1, 0, 0, 1, 0, 0,
        0, -1, 0, 0, 0, 1, -1, 0, 0, 0, 0, 0, 0, 0, -1,
        0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};
static s16 lbl_1_data_E30[9] = { 32, 40, 48, 56, 64, 72, 80, 88, 96 };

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

void ObjectSetup(void)
{
    OMOBJ *obj;
    s32 i;
    s32 k;

    OSReport("******* M572 ObjectSetup *********\n");
    lbl_1_bss_6D4 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_6D4);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSet(&lbl_1_data_1E8);
    lbl_1_bss_18 = omAddObjEx(lbl_1_bss_6D4, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_18->work[0] = 2;
    lbl_1_bss_14 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_14, &lbl_1_data_33C, &lbl_1_data_348);
    Hu3DGLightStaticSet(lbl_1_bss_14, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_14);
    Hu3DGLightColorSet(lbl_1_bss_14, lbl_1_data_354.r, lbl_1_data_354.g, lbl_1_data_354.b, lbl_1_data_354.a);
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowColSet(0x10, 0x10, 0x10);
    Hu3DShadowPosSet(&lbl_1_data_358, &lbl_1_data_364, &lbl_1_data_370);
    Hu3DShadowTPLvlSet(0.6f);
    omMakeGroupEx(lbl_1_bss_6D4, 0, 4);
    lbl_1_bss_3A8 = omGetGroupMemberListEx(lbl_1_bss_6D4, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_6D4, 0x64, 1, 8, 0, fn_1_D94);
        lbl_1_bss_3A8[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Player), 0x10000000);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_6D4, 3, 1);
    lbl_1_bss_4CC = omGetGroupMemberListEx(lbl_1_bss_6D4, 3);
    obj = omAddObjEx(lbl_1_bss_6D4, 0x68, 0, 0, 3, fn_1_85E4);
    *lbl_1_bss_4CC = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Boss), 0x10000000);
    obj->work[0] = 1;
    omMakeGroupEx(lbl_1_bss_6D4, 2, 9);
    lbl_1_bss_3A0 = omGetGroupMemberListEx(lbl_1_bss_6D4, 2);
    for (i = 0; i < 9; i++) {
        obj = omAddObjEx(lbl_1_bss_6D4, 0x66, 2, 0, 2, fn_1_C54);
        lbl_1_bss_3A0[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Lane), 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_C = 0;
    omMakeGroupEx(lbl_1_bss_6D4, 1, 225);
    lbl_1_bss_8 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0010, 0x10000000, HEAP_MODEL));
    lbl_1_bss_6 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0012, 0x10000000, HEAP_MODEL));
    lbl_1_bss_4 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F000D, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8, 1);
    Hu3DModelAttrSet(lbl_1_bss_6, 1);
    Hu3DModelAttrSet(lbl_1_bss_4, 1);
    omMakeGroupEx(lbl_1_bss_6D4, 4, 2);
    lbl_1_bss_3A4 = omGetGroupMemberListEx(lbl_1_bss_6D4, 4);
    for (i = 0; i < 2; i++) {
        obj = omAddObjEx(lbl_1_bss_6D4, 0x69, 1, 1, 4, fn_1_710);
        lbl_1_bss_3A4[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Light), 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_3B8 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0011, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3B8, 1);
    for (k = 0; k < 20; k++) {
        lbl_1_bss_3BC[k] = NULL;
    }
    lbl_1_bss_3B0 = -1;
    fn_1_33A8();
    MgSeqCreatePrio(&lbl_1_data_37C, 1000);
}

void fn_1_710(OMOBJ *obj)
{
    M572Light *light;

    light = obj->data;
    light->no = obj->work[0];
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0013, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    light->pos.x = lbl_1_data_2DC[light->no].x;
    light->pos.y = lbl_1_data_2DC[light->no].y;
    light->pos.z = lbl_1_data_2DC[light->no].z;
    light->rot.x = lbl_1_data_30C[light->no].x;
    light->rot.y = lbl_1_data_30C[light->no].y;
    light->rot.z = lbl_1_data_30C[light->no].z;
    light->vel.x = (lbl_1_data_2F4[light->no].x - lbl_1_data_2DC[light->no].x) / 200.0f;
    light->vel.y = (lbl_1_data_2F4[light->no].y - lbl_1_data_2DC[light->no].y) / 200.0f;
    light->vel.z = (lbl_1_data_2F4[light->no].z - lbl_1_data_2DC[light->no].z) / 200.0f;
    light->rotVel.x = (lbl_1_data_324[light->no].x - lbl_1_data_30C[light->no].x) / 200.0f;
    light->rotVel.y = (lbl_1_data_324[light->no].y - lbl_1_data_30C[light->no].y) / 200.0f;
    light->rotVel.z = (lbl_1_data_324[light->no].z - lbl_1_data_30C[light->no].z) / 200.0f;
    obj->objFunc = fn_1_9E4;
}

void fn_1_9E4(OMOBJ *obj)
{
    M572Light *light;

    light = obj->data;
    if (MgSeqModeGet() == 5 && MgSeqFrameNoGet() >= 400 && MgSeqFrameNoGet() <= 600) {
        light->pos.x += light->vel.x;
        light->pos.y += light->vel.y;
        light->pos.z += light->vel.z;
        light->rot.x += light->rotVel.x;
        light->rot.y += light->rotVel.y;
        light->rot.z += light->rotVel.z;
    }
    omSetTra(obj, light->pos.x, light->pos.y, light->pos.z);
    omSetRot(obj, light->rot.x, light->rot.y, light->rot.z);
}

void fn_1_AC4(OMOBJ *obj)
{
    M572Lane *lane;
    float y;

    lane = obj->data;
    switch (lane->state) {
        case 0:
            break;
        case 1:
            if ((float)lane->timer > 45.0f) {
                lane->state = 0;
                lane->timer = 0;
                lane->pos.y = 0.0f;
            }
            else {
                lane->timer++;
                lane->angle -= 2.0f;
                if (lane->angle < 0.0f) {
                    lane->state = 0;
                    lane->timer = 0;
                    lane->pos.y = 0.0f;
                }
                y = 45.0 + (700.0 * sin((M_PI * lane->angle) / 180.0));
                lane->pos.y = y;
            }
            break;
    }
    Hu3DModelPosSet(lane->model, lane->pos.x, lane->pos.y, lane->pos.z);
    Hu3DModelRotSet(lane->model, lane->rot.x, lane->rot.y, lane->rot.z);
}

void fn_1_C54(OMOBJ *obj)
{
    M572Lane *lane;

    lane = obj->data;
    lane->no = obj->work[0];
    lane->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C4[lane->no], 0x10000000, HEAP_MODEL));
    lane->model2 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F000C, 0x10000000, HEAP_MODEL));
    Hu3DModelPosSet(lane->model2, lbl_1_data_27C[lane->no], 0.0f, 0.0f);
    Hu3DModelAttrSet(lane->model2, 0x40000002);
    lane->pos.x = 0.0f;
    lane->pos.y = 745.0f;
    lane->pos.z = 0.0f;
    lane->rot.x = lane->rot.y = lane->rot.z = 0.0f;
    lane->state = 0;
    lane->timer = 0;
    lane->angle = 90.0f;
    obj->objFunc = fn_1_AC4;
}

void fn_1_D94(OMOBJ *obj)
{
    M572Player *player;
    float tx;
    float ty;
    float tz;
    s32 i;

    player = obj->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->score = 0;
    player->state = 0;
    player->timer = 0;
    player->btnDown = player->btn = 0;
    player->moveState = 0;
    player->moveTimer = 0;
    player->moveFrames = 0;
    player->btnDown = 0;
    player->sndId = -1;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    for (i = 0; i < 8; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_1A4[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    player->motion = 0;
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelShadowSet(obj->mdlId[0]);
    player->model = obj->mdlId[0];
    player->dif = GwPlayerConf[player->no].dif;
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
    tz = lbl_1_data_23C[player->no].z;
    ty = lbl_1_data_23C[player->no].y;
    tx = lbl_1_data_23C[player->no].x;
    player->pos.x = tx;
    player->pos.y = ty;
    player->pos.z = tz;
    player->lane = lbl_1_data_26C[player->no];
    player->targetLane = -1;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_1050;
}

void fn_1_1050(OMOBJ *obj)
{
    M572Player *player;
    s32 hit;
    s32 hit2;

    player = obj->data;
    switch (player->state) {
        case 0:
            break;
        case 1:
            fn_1_32A8(lbl_1_bss_3A8[player->no], 3, 8.0f, 0x40000001);
            player->rot.y += 6.0f;
            if (player->rot.y > 180.0f) {
                player->rot.y = 180.0f;
                player->state = 2;
                fn_1_32A8(lbl_1_bss_3A8[player->no], 4, 8.0f, 0x40000001);
            }
            break;
        case 2:
            if (player->timer > 8.0f) {
                player->state = 3;
                Hu3DMotionSpeedSet(player->model, 0.0f);
                player->timer = 0;
            }
            else {
                player->timer++;
                player->pos.z -= 3.0f;
            }
            break;
        case 3:
            if (GwPlayerConf[player->no].type != 0) {
                switch (player->dif) {
                    case 0:
                        fn_1_2404(obj);
                        break;
                    case 1:
                        fn_1_2574(obj);
                        break;
                    case 2:
                        fn_1_26EC(obj);
                        break;
                    case 3:
                        fn_1_27FC(obj);
                        break;
                }
            }
            else {
                player->btnDown = HuPadBtnDown[player->padNo];
                player->btn = HuPadBtn[player->padNo];
            }
            fn_1_1500(obj);
            hit = fn_1_3D28(obj, 0);
            if (hit != -2) {
                hit2 = fn_1_45A4(hit, player->no);
                if (hit2 == -1) {
                    player->state = 4;
                    omVibrate(player->padNo, 15, 12, 0);
                    player->timer = 0;
                    player->unk2C = 0.0f;
                    player->hitY = player->pos.y;
                    HuAudFXPlayPan(0x977, lbl_1_data_E30[player->lane]);
                }
                else {
                    HuAudFXPlayPan(0x96C, lbl_1_data_E30[player->lane]);
                }
            }
            break;
        case 4:
            if (player->timer > 25) {
                player->timer = 0;
                player->state = 3;
                player->unk2C = 0.0f;
                Hu3DModelAttrReset(obj->mdlId[0], 1);
                fn_1_32A8(lbl_1_bss_3A8[player->no], 4, 8.0f, 0x40000001);
            }
            else {
                fn_1_32A8(lbl_1_bss_3A8[player->no], 7, 8.0f, 0x40000001);
                player->timer++;
                player->pos.y -= 3.4041665f;
                if ((player->timer & 1) != 0) {
                    Hu3DModelAttrSet(obj->mdlId[0], 1);
                }
                else {
                    Hu3DModelAttrReset(obj->mdlId[0], 1);
                }
            }
            break;
    }
    if (MgSeqModeGet() == 6 && (s32)player->moveState != 3 && (s32)player->moveState != 4) {
        Hu3DMotionSpeedSet(player->model, 0.0f);
    }
    fn_1_20A8(&player->pos);
    fn_1_214C(obj);
    player->prevPos = player->pos;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_1500(OMOBJ *obj)
{
    M572Player *player;

    player = obj->data;
    switch (player->moveState) {
        case 0:
            if (MgSeqModeGet() == 5) {
                if ((player->btn & 0x100) != 0) {
                    player->pos.y += 6.45f;
                    Hu3DModelAttrReset(player->model, 0x40000004);
                    Hu3DMotionSpeedSet(player->model, 3.0f);
                    if (player->sndId == -1) {
                        player->sndId = HuAudFXPlayPan(player->no + 0x96F, lbl_1_data_E30[player->lane]);
                    }
                    else if (HuAudFXStatusGet(player->sndId) == 0) {
                        player->sndId = -1;
                    }
                }
                if ((player->btn & 0x200) != 0) {
                    player->pos.y -= 6.808333f;
                    Hu3DModelAttrSet(player->model, 0x40000004);
                    Hu3DMotionSpeedSet(player->model, 3.0f);
                }
                if ((player->btn & 0x100) == 0 && (player->btn & 0x200) == 0) {
                    Hu3DMotionSpeedSet(player->model, 0.0f);
                }
                if ((player->btnDown & 0x40) != 0) {
                    player->moveTimer = 0;
                    if (fn_1_1F94(obj, player->lane - 1) != 0) {
                        player->moveState = 3;
                        player->targetLane = player->lane - 1;
                        fn_1_32A8(lbl_1_bss_3A8[player->no], 5, 8.0f, 0);
                        HuAudFXPlayPan(player->no + 0x973, lbl_1_data_E30[player->lane]);
                    }
                    else {
                        player->moveState = 5;
                    }
                }
                if ((player->btnDown & 0x20) != 0) {
                    player->moveTimer = 0;
                    if (fn_1_1F94(obj, player->lane + 1) != 0) {
                        player->moveState = 4;
                        player->targetLane = player->lane + 1;
                        fn_1_32A8(lbl_1_bss_3A8[player->no], 6, 8.0f, 0);
                        HuAudFXPlayPan(player->no + 0x973, lbl_1_data_E30[player->lane]);
                        return;
                    }
                    player->moveState = 6;
                    return;
                }
            }
            break;
        case 5:
            player->moveTimer++;
            if (player->moveTimer > 20.0f) {
                fn_1_3344(lbl_1_bss_3A8[player->no], 4);
                Hu3DModelAttrSet(player->model, 0x40000001);
                Hu3DMotionSpeedSet(player->model, 0.0f);
                player->moveTimer = 0;
                player->moveState = 0;
                player->pos.x = lbl_1_data_27C[player->lane];
                return;
            }
            if (player->moveTimer < 10.0f) {
                fn_1_32A8(lbl_1_bss_3A8[player->no], 5, 8.0f, 0);
                player->pos.x -= 3.0f;
                return;
            }
            Hu3DModelAttrSet(player->model, 0x40000004);
            player->pos.x += 3.0f;
            return;
        case 6:
            player->moveTimer++;
            if (player->moveTimer > 20.0f) {
                fn_1_3344(lbl_1_bss_3A8[player->no], 4);
                Hu3DModelAttrSet(player->model, 0x40000001);
                Hu3DMotionSpeedSet(player->model, 0.0f);
                player->moveTimer = 0;
                player->moveState = 0;
                player->pos.x = lbl_1_data_27C[player->lane];
                return;
            }
            if (player->moveTimer < 10.0f) {
                fn_1_32A8(lbl_1_bss_3A8[player->no], 6, 8.0f, 0);
                player->pos.x += 3.0f;
                return;
            }
            Hu3DModelAttrSet(player->model, 0x40000004);
            player->pos.x -= 3.0f;
            return;
        case 7:
            if (player->moveTimer > player->moveFrames) {
                fn_1_3344(lbl_1_bss_3A8[player->no], 4);
                Hu3DModelAttrSet(player->model, 0x40000001);
                Hu3DMotionSpeedSet(player->model, 0.0f);
                player->moveTimer = 0;
                player->moveState = 0;
                player->pos.x = lbl_1_data_27C[player->lane];
                return;
            }
            Hu3DModelAttrSet(player->model, 0x40000004);
            player->pos.x += player->moveStep;
            player->moveTimer++;
            return;
        case 8:
            if (player->moveTimer > player->moveFrames) {
                fn_1_3344(lbl_1_bss_3A8[player->no], 4);
                Hu3DModelAttrSet(player->model, 0x40000001);
                Hu3DMotionSpeedSet(player->model, 0.0f);
                player->moveTimer = 0;
                player->moveState = 0;
                player->pos.x = lbl_1_data_27C[player->lane];
                return;
            }
            Hu3DModelAttrSet(player->model, 0x40000004);
            player->pos.x -= player->moveStep;
            player->moveTimer++;
            return;
        case 3:
            player->moveTimer++;
            if (player->moveTimer > 20.0f) {
                player->moveTimer = 0;
                player->moveState = 0;
                player->lane--;
                player->targetLane = -1;
                fn_1_3344(lbl_1_bss_3A8[player->no], 4);
                Hu3DModelAttrSet(player->model, 0x40000001);
                Hu3DMotionSpeedSet(player->model, 0.0f);
                if (player->lane < 0) {
                    player->lane = 0;
                }
                player->pos.x = lbl_1_data_27C[player->lane];
                return;
            }
            if (fn_1_1F94(obj, player->lane - 1) == 0) {
                player->moveFrames = player->moveTimer;
                player->moveStep = fabs(lbl_1_data_27C[player->lane] - player->pos.x) / player->moveFrames;
                player->moveTimer = 0;
                player->moveState = 7;
                return;
            }
            player->pos.x -= 6.0f;
            return;
        case 4:
            player->moveTimer++;
            if (player->moveTimer > 20.0f) {
                player->moveTimer = 0;
                player->moveState = 0;
                player->lane++;
                player->targetLane = -1;
                fn_1_3344(lbl_1_bss_3A8[player->no], 4);
                Hu3DModelAttrSet(player->model, 0x40000001);
                Hu3DMotionSpeedSet(player->model, 0.0f);
                if (player->lane >= 9) {
                    player->lane = 8;
                }
                player->pos.x = lbl_1_data_27C[player->lane];
                return;
            }
            if (fn_1_1F94(obj, player->lane + 1) == 0) {
                player->moveFrames = player->moveTimer;
                player->moveStep = fabs(player->pos.x - lbl_1_data_27C[player->lane]) / player->moveFrames;
                player->moveTimer = 0;
                player->moveState = 8;
                return;
            }
            player->pos.x += 6.0f;
            break;
    }
}

s32 fn_1_1F94(OMOBJ *obj, s32 lane)
{
    M572Player *player;
    M572Player *other;
    float dist;
    s32 i;

    player = obj->data;
    if (lane < 0) {
        return 0;
    }
    if (lane >= 9) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (i != player->no) {
            other = lbl_1_bss_3A8[i]->data;
            if (lane == other->lane || lane == other->targetLane) {
                dist = fabs(player->pos.y - other->pos.y);
                if (dist <= 150.0f) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

void fn_1_20A8(Vec *pos)
{
    float max;
    float min;

    max = 280.0f + Center.y;
    min = Center.y - 350.0f;
    if (max < 150.0f + pos->y) {
        pos->y = max - 150.0f;
    }
    if (min > pos->y) {
        pos->y = min;
    }
}

void fn_1_214C(OMOBJ *obj)
{
    M572Player *player;
    M572Player *other;
    Vec diff;
    Vec dir;
    Vec a;
    Vec b;
    float mag;
    float mag2;
    float dist;
    float weight;
    s32 dummy;
    s32 i;

    player = obj->data;
    if (player->no == 1) {
        dummy = 0;
    }
    PSVECSubtract(&player->pos, &player->prevPos, &diff);
    mag = PSVECMag(&diff);
    if (mag != 0.0f) {
        for (i = 0; i < 4; i++) {
            if (i != player->no) {
                other = lbl_1_bss_3A8[i]->data;
                if (player->lane == other->lane) {
                    if (player->no == 1 && other->no == 0) {
                        dummy = 0;
                    }
                    a.x = player->pos.x;
                    a.y = player->pos.y;
                    a.z = player->pos.z;
                    a.z = 0.0f;
                    b.x = other->pos.x;
                    b.y = other->pos.y;
                    b.z = other->pos.z;
                    b.z = 0.0f;
                    PSVECSubtract(&a, &b, &diff);
                    dist = PSVECMag(&diff);
                    if (!(dist >= 159.2f)) {
                        PSVECSubtract(&other->pos, &other->prevPos, &diff);
                        mag2 = PSVECMag(&diff);
                        PSVECSubtract(&a, &b, &dir);
                        // ORIGINAL BUG: dir.x is tested twice, dir.z never
                        if (dir.x != 0.0f || dir.y != 0.0f || dir.x != 0.0f) {
                            PSVECNormalize(&dir, &dir);
                            dist = 160.0f - dist;
                            weight = ((0.6f * mag2) + (0.4f * mag)) / (mag + mag2);
                            player->pos.y += weight * (dist * dir.y);
                            // ORIGINAL BUG: uses mag for both terms
                            weight = ((0.6f * mag) + (0.4f * mag)) / (mag + mag2);
                            other->pos.y += weight * (dist * -dir.y);
                        }
                    }
                }
            }
        }
    }
}

static inline void M572AiPick(M572Player *player, s32 left, s32 right)
{
    if (left == 1 && right == 1) {
        if (frandmod(2) == 0) {
            player->btnDown |= 0x40;
            return;
        }
        player->btnDown |= 0x20;
        return;
    }
    if (left != 0) {
        player->btnDown |= 0x40;
        return;
    }
    if (right != 0) {
        player->btnDown |= 0x20;
    }
}

void fn_1_2404(OMOBJ *obj)
{
    M572Player *player;
    s32 hit;
    s32 r;
    s32 left;
    s32 right;

    player = obj->data;
    player->btn |= 0x100;
    player->btnDown = 0;
    hit = fn_1_3D28(obj, 1);
    if (hit == 1 || hit == 5) {
        r = frandmod(2);
        if (r == 0) {
            player->btnDown |= 0x40;
        }
        else if (r == 1) {
            player->btnDown |= 0x20;
        }
    }
    hit = fn_1_3D28(obj, 2);
    if (hit == -1) {
        left = 1;
    }
    else {
        left = 0;
    }
    hit = fn_1_3D28(obj, 3);
    if (hit == -1) {
        right = 1;
    }
    else {
        right = 0;
    }
    M572AiPick(player, left, right);
}

void fn_1_2574(OMOBJ *obj)
{
    M572Player *player;
    s32 r;
    s32 hit;
    s32 left;
    s32 right;

    player = obj->data;
    player->btn |= 0x100;
    player->btnDown = 0;
    hit = fn_1_3D28(obj, 1);
    if (hit == 5) {
        r = frandmod(2);
        if (r == 0) {
            player->btnDown |= 0x40;
        }
        else if (r == 1) {
            player->btnDown |= 0x20;
        }
    }
    hit = fn_1_3D28(obj, 2);
    if (hit == -1 || hit == 1) {
        left = 1;
    }
    else {
        left = 0;
    }
    hit = fn_1_3D28(obj, 3);
    if (hit == -1 || hit == 1) {
        right = 1;
    }
    else {
        right = 0;
    }
    M572AiPick(player, left, right);
}

void fn_1_26EC(OMOBJ *obj)
{
    M572Player *player;
    s32 hit;
    s32 left;
    s32 right;

    player = obj->data;
    player->btn |= 0x100;
    player->btnDown = 0;
    hit = fn_1_3D28(obj, 2);
    if (hit != -2) {
        left = 1;
    }
    else {
        left = 0;
    }
    hit = fn_1_3D28(obj, 3);
    if (hit != -2) {
        right = 1;
    }
    else {
        right = 0;
    }
    M572AiPick(player, left, right);
}

void fn_1_27FC(OMOBJ *obj)
{
    M572Player *player;
    s32 r;
    s32 hit;
    s32 left;
    s32 right;

    player = obj->data;
    player->btn |= 0x100;
    player->btnDown = 0;
    hit = fn_1_3D28(obj, 1);
    if (hit == -1) {
        r = frandmod(2);
        if (r == 0) {
            player->btnDown |= 0x40;
        }
        else if (r == 1) {
            player->btnDown |= 0x20;
        }
    }
    hit = fn_1_3D28(obj, 2);
    if (hit != -1 && hit != -2) {
        left = 1;
    }
    else {
        left = 0;
    }
    hit = fn_1_3D28(obj, 3);
    if (hit != -1 && hit != -2) {
        right = 1;
    }
    else {
        right = 0;
    }
    M572AiPick(player, left, right);
}

void fn_1_2974(s16 mode, s16 frameNo)
{
    s32 chars[4];
    M572Player *player;
    s32 i;

    lbl_1_bss_10[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0000, 0x10000000, HEAP_MODEL));
    lbl_1_bss_10[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0001, 0x10000000, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_10[1]);
    Hu3DModelAttrSet(lbl_1_bss_10[0], 0x40000001);
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_3A8[i]->data;
        chars[i] = player->charNo;
    }
    fn_1_9344(chars[0], chars[1], chars[2], chars[3], 1);
    MgSeqModeNext();
    lbl_1_bss_3B0 = HuAudSStreamPlay(0x3D);
}

void fn_1_2AD8(s16 mode, s16 frameNo)
{
    M572Boss *boss;
    M572Lane *lane;
    M572Player *player;
    s32 i;
    s32 j;

    boss = (*lbl_1_bss_4CC)->data;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    boss->state = 1;
    for (i = 0; i < 150; i++) {
        HuPrcVSleep();
    }
    omCameraViewMoveSimple(&lbl_1_data_204, 90);
    boss->timer = 0;
    boss->state = 12;
    HuAudFXPlay(0x96E);
    for (i = 0; i < 9; i++) {
        lane = lbl_1_bss_3A0[i]->data;
        lane->state = 1;
        Hu3DModelAttrReset(lane->model2, 0x40000002);
        for (j = 0; j < 5; j++) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 45.0f; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_3A8[i]->data;
        player->state = 1;
    }
    for (i = 0; i < 30.0f; i++) {
        HuPrcVSleep();
    }
    MgSeqModeNext();
}

void fn_1_2C9C(s16 mode, s16 frameNo)
{
    M572Boss *boss;

    boss = (*lbl_1_bss_4CC)->data;
    (void)(MgSeqFrameNoGet() == 0);
    fn_1_33A4();
    fn_1_45E0();
    if (lbl_1_bss_C == 0) {
        MgSeqModeNext();
    }
}

void fn_1_2CFC(s16 mode, s16 frameNo)
{
    M572Player *player;
    s32 done;
    s32 i;
    s32 j;

    if (MgSeqFrameNoGet() == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_3B0, 100);
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_3A8[i]->data;
            Hu3DMotionSpeedSet(player->model, 0.0f);
        }
    }
    if (MgSeqFrameNoGet() > 300) {
        // original asm sets done = 1 on both paths (loop result is irrelevant)
        for (j = 0; j < 20; j++) {
            if (lbl_1_bss_3BC[j] != NULL) {
                done = 1;
                goto check;
            }
        }
        done = 1;
check:
        if (done != 0) {
            MgSeqModeNext();
        }
    }
}

void fn_1_2DF0(s16 mode, s16 frameNo)
{
    M572Boss *boss;
    M572Boss *boss2;
    OMOBJ *bossObj;
    M572Player *player;
    M572Lane *lane;
    s32 i;

    boss = (*lbl_1_bss_4CC)->data;
    if (MgSeqFrameNoGet() == 30) {
        WipeCreate(2, 6, 30);
        WipeColorSet(0xFF, 0xFF, 0xFF);
        do {
            HuPrcVSleep();
        } while (WipeCheckEnd() != 0);
        omCameraViewSet(&lbl_1_data_220);
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_3A8[i]->data;
            player->pos.x = lbl_1_data_2A0[i].x;
            player->pos.y = lbl_1_data_2A0[i].y;
            player->pos.z = lbl_1_data_2A0[i].z;
            player->rot.x = player->rot.y = player->rot.z = 0.0f;
            Hu3DModelAttrReset(player->model, 1);
            fn_1_32A8(lbl_1_bss_3A8[player->no], 0, 0.0f, 0x40000001);
            player->score = lbl_1_bss_47C[player->no];
            CharModelVoicePanSet(player->charNo, M572PanRangeF(&player->pos, 32.0f, 64.0f));
        }
        boss->state = 0;
        bossObj = *lbl_1_bss_4CC;
        boss2 = bossObj->data;
        Hu3DMotionSpeedSet(boss2->model, 1.0f);
        if (boss2->motion != 0) {
            boss2->motion = 0;
            Hu3DMotionShiftSet(boss2->model, lbl_1_bss_4A0[0], 0.0f, 0.0f, 0x40000001);
        }
        boss->pos.x = lbl_1_data_70.x;
        boss->pos.y = lbl_1_data_70.y;
        boss->pos.z = lbl_1_data_70.z;
        boss->rot.x = boss->rot.y = boss->rot.z = 0.0f;
        fn_1_3634();
        for (i = 0; i < 9; i++) {
            lane = lbl_1_bss_3A0[i]->data;
            Hu3DModelAttrSet(lane->model, 1);
            Hu3DModelAttrSet(lane->model2, 1);
        }
        WipeCreate(1, 5, 30);
        do {
            HuPrcVSleep();
        } while (WipeCheckEnd() != 0);
        MgSeqModeNext();
    }
}

void fn_1_30FC(s16 mode, s16 frameNo)
{
    s32 i;
    M572Player *player;
    M572Boss *boss;

    boss = (*lbl_1_bss_4CC)->data;
    if (MgSeqFrameNoGet() == 0) {
        boss->state = 6;
        boss->timer = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_3A8[i]->data;
            if (player->score >= 1) {
                fn_1_32A8(lbl_1_bss_3A8[player->no], 1, 8.0f, 0);
            }
            else {
                fn_1_32A8(lbl_1_bss_3A8[player->no], 2, 8.0f, 0);
                if (lbl_1_bss_47C[0] == 0 && lbl_1_bss_47C[1] == 0 && lbl_1_bss_47C[2] == 0 && lbl_1_bss_47C[3] == 0) {
                    CharFXPlay(player->charNo, 0x200);
                }
            }
            GWMgCoinBonusSet(player->no, M572BonusGet(player->no) + player->score);
        }
    }
}

void fn_1_32A8(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M572Player *player;

    player = obj->data;
    if (player->motion != motNo) {
        player->motion = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motion], 0.0f, shift, attr);
        player->unk30 = 0.0f;
    }
}

void fn_1_3344(OMOBJ *obj, s32 motNo)
{
    M572Player *player;

    player = obj->data;
    player->motion = motNo;
    CharMotionSet(player->charNo, obj->mtnId[player->motion]);
}

void fn_1_33A4(void)
{
}

void fn_1_33A8(void)
{
    Vec pos;
    s32 map;
    s32 i;

    map = frandmod(3);
    for (i = 0; i < 225; i++) {
        if (lbl_1_data_3A4[map][i] != 0) {
            fn_1_4C04(&pos, i);
            fn_1_3454(pos.x, pos.y, pos.z, lbl_1_data_3A4[map][i], i);
        }
    }
}

void fn_1_3454(float x, float y, float z, u32 kind, s32 idx)
{
    OMOBJ *obj;
    M572Item *item;

    if (lbl_1_bss_C <= 224) {
        lbl_1_bss_C++;
        obj = omAddObjEx(lbl_1_bss_6D4, 0x65, 1, 2, 1, fn_1_370C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Item), 0x10000000);
        obj->work[0] = kind;
        item = obj->data;
        item->pos.x = x;
        item->pos.y = y;
        item->pos.z = z;
        item->rot.x = item->rot.y = item->rot.z = 0.0f;
        item->kind = kind;
        item->sca.x = item->sca.y = item->sca.z = 1.0f;
        item->state = 0;
        item->timer = 0;
        item->idx = idx;
        item->column = idx % 9;
        item->motion = 2;
    }
}

void fn_1_35A8(OMOBJ *obj)
{
    M572Item *item;

    item = obj->data;
    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_C--;
    lbl_1_bss_1C[item->idx] = NULL;
    omDelObjEx(lbl_1_bss_6D4, obj);
}

void fn_1_3634(void)
{
    s32 i;
    M572Item *item;
    OMOBJ *obj;

    for (i = 0; i < 225; i++) {
        if (lbl_1_bss_1C[i] != NULL) {
            obj = lbl_1_bss_1C[i];
            item = obj->data;
            Hu3DModelKill(obj->mdlId[0]);
            lbl_1_bss_C--;
            lbl_1_bss_1C[item->idx] = NULL;
            omDelObjEx(lbl_1_bss_6D4, obj);
        }
    }
}

void fn_1_370C(OMOBJ *obj)
{
    M572Item *item;
    float maxTime;
    float time;
    float offset;

    item = obj->data;
    if (obj->work[0] == 1) {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_8);
        offset = 30.0f;
    }
    else if (obj->work[0] == 5) {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_6);
        offset = 30.0f;
    }
    else {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_4);
        obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(0x7F000E, 0x10000000, HEAP_MODEL));
        obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(0x7F000F, 0x10000000, HEAP_MODEL));
        Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
        Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
        maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[0]);
        time = 0.003921569f * maxTime * (u8)frand();
        Hu3DMotionTimeSet(obj->mdlId[0], time);
        offset = 0.0f;
    }
    item->pos.y -= offset;
    omSetTra(obj, item->pos.x, item->pos.y, item->pos.z);
    omSetRot(obj, item->rot.x, item->rot.y, item->rot.z);
    omSetSca(obj, item->sca.x, item->sca.y, item->sca.z);
    lbl_1_bss_1C[item->idx] = obj;
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    obj->objFunc = fn_1_3954;
}

static inline void M572ItemKill(OMOBJ *obj)
{
    M572Item *item = obj->data;

    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_C--;
    lbl_1_bss_1C[item->idx] = NULL;
    omDelObjEx(lbl_1_bss_6D4, obj);
}

static inline void M572PopCreate(Vec *pos, s32 playerNo, s32 kind)
{
    OMOBJ *obj;
    M572Pop *pop;

    obj = omAddObjEx(lbl_1_bss_6D4, 0x66, 0, 0, -1, fn_1_9B1C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M572Pop), 0x10000000);
    pop = obj->data;
    pop->pos.x = pos->x;
    pop->pos.y = pos->y;
    pop->pos.z = pos->z;
    pop->playerNo = playerNo;
    pop->kind = kind;
    pop->state = 0;
}

void fn_1_3954(OMOBJ *obj)
{
    M572Item *item;
#ifdef TARGET_PC
    M572Item last;
#endif
    M572Lane *lane;
    float offset;

    item = obj->data;
    lane = lbl_1_bss_3A0[item->column]->data;
    switch (item->state) {
        case 0:
            break;
        case 1:
            if (item->kind == -1) {
                if (item->timer > 30) {
                    fn_1_3C9C(obj, 0, 8.0f, 0x40000001);
                    item->state = 2;
                    item->timer = 0;
                }
                else {
                    fn_1_3C9C(obj, 1, 8.0f, 0x40000001);
                    item->timer++;
                    if ((item->timer & 1) != 0) {
                        Hu3DModelAttrSet(obj->mdlId[0], 1);
                    }
                    else {
                        Hu3DModelAttrReset(obj->mdlId[0], 1);
                    }
                }
            }
            else {
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
                last = *item;
                item = &last;
#endif
                M572ItemKill(obj);
                if (item->kind == 1) {
                    M572PopCreate(&item->pos, item->playerNo, 1);
                }
                else if (item->kind == 5) {
                    M572PopCreate(&item->pos, item->playerNo, 5);
                }
            }
            break;
        case 2:
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
            last = *item;
            item = &last;
#endif
            M572ItemKill(obj);
            break;
    }
    offset = lane->pos.y - 45.0f;
    omSetTra(obj, item->pos.x, item->pos.y + offset, item->pos.z);
    omSetRot(obj, item->rot.x, item->rot.y, item->rot.z);
    omSetSca(obj, item->sca.x, item->sca.y, item->sca.z);
}

void fn_1_3C9C(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M572Item *item;

    item = obj->data;
    if (item->motion != motNo) {
        item->motion = motNo;
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[item->motion], 0.0f, shift, attr);
    }
}

s32 fn_1_3D28(OMOBJ *obj, s32 mode)
{
    M572Player *player;
    M572Item *item;
    Vec itemPos;
    Vec probe;
    Vec cell;
    float radius;
    s32 i;

    player = obj->data;
    for (i = 0; i < 225; i++) {
        if (lbl_1_bss_1C[i] != NULL) {
            item = lbl_1_bss_1C[i]->data;
            if (item->state == 0 && ((mode != 0 && mode != 1) || player->lane == item->column)) {
                fn_1_4C04(&cell, i);
                itemPos.x = cell.x;
                itemPos.y = 0.0f;
                itemPos.z = cell.y;
                probe.y = 0.0f;
                if (item->kind == 1) {
                    radius = 25.0f;
                }
                else if (item->kind == 5) {
                    radius = 40.0f;
                }
                else {
                    radius = 40.0f;
                }
                if (mode == 1) {
                    probe.x = player->pos.x;
                    probe.z = 35.0f + (150.0f + player->pos.y);
                    if (M572HitCheck(&itemPos, &probe, radius, 0.0f) != 0) {
                        return item->kind;
                    }
                }
                else if (mode == 2) {
                    probe.x = player->pos.x - 120.0f;
                    probe.z = 75.0f + player->pos.y;
                    if (M572HitCheck(&itemPos, &probe, radius, 0.0f) != 0) {
                        return item->kind;
                    }
                }
                else if (mode == 3) {
                    probe.x = 120.0f + player->pos.x;
                    probe.z = 75.0f + player->pos.y;
                    if (M572HitCheck(&itemPos, &probe, radius, 0.0f) != 0) {
                        return item->kind;
                    }
                }
                else if (mode == 4) {
                    probe.x = player->pos.x - 120.0f;
                    probe.z = 50.0f + (150.0f + player->pos.y);
                    if (M572HitCheck(&itemPos, &probe, radius, 0.0f) != 0) {
                        return item->kind;
                    }
                }
                else if (mode == 5) {
                    probe.x = 120.0f + player->pos.x;
                    probe.z = 50.0f + (150.0f + player->pos.y);
                    if (M572HitCheck(&itemPos, &probe, radius, 0.0f) != 0) {
                        return item->kind;
                    }
                }
                else {
                    probe.x = player->pos.x;
                    probe.z = 75.0f + player->pos.y;
                    if (M572HitCheck(&itemPos, &probe, radius, 75.0f) != 0) {
                        return i;
                    }
                }
            }
        }
    }
    return -2;
}

s32 fn_1_42DC(OMOBJ *obj, s32 mode)
{
    M572Player *player;
    M572Item *item;
    Vec itemPos;
    Vec probe;
    Vec cell;
    float radius;
    s32 i;

    player = obj->data;
    for (i = 0; i < 225; i++) {
        if (lbl_1_bss_1C[i] != NULL) {
            item = lbl_1_bss_1C[i]->data;
            if (item->state == 0 && player->lane == item->column) {
                fn_1_4C04(&cell, i);
                itemPos.x = cell.x;
                itemPos.y = 0.0f;
                itemPos.z = cell.y;
                probe.x = player->pos.x;
                probe.y = 0.0f;
                if (item->kind == 1) {
                    radius = 25.0f;
                }
                else if (item->kind == 5) {
                    radius = 40.0f;
                }
                else {
                    radius = 40.0f;
                }
                if (mode == 1) {
                    probe.z = 50.0f + (150.0f + player->pos.y);
                    if (M572HitCheck(&itemPos, &probe, radius, 0.0f) != 0) {
                        OSReport("%d COM HIT ppos.z:%f kind:%d\n", i, probe.z, item->kind);
                        return item->kind;
                    }
                }
                else {
                    probe.z = 75.0f + player->pos.y;
                    if (M572HitCheck(&itemPos, &probe, radius, 75.0f) != 0) {
                        OSReport("%d BANANA HIT ppos.z:%f kind:%d\n", i, probe.z, item->kind);
                        return i;
                    }
                }
            }
        }
    }
    return -2;
}

s32 fn_1_45A4(s32 idx, s32 playerNo)
{
    M572Item *item;

    item = lbl_1_bss_1C[idx]->data;
    item->state = 1;
    item->playerNo = playerNo;
    return item->kind;
}

void fn_1_45E0(void)
{
    Center.y += 3.5833333f;
    if (Center.y > 2500.0f) {
        Center.y = 2500.0f;
    }
}

void fn_1_463C(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0x90;
    color.a = 0xC0;
    CZoom += HuPadTrigL[0] / 5;
    CZoom -= HuPadTrigR[0] / 5;
    Center.y -= 2.0f * (HuPadSubStkY[0] / 59.0f);
    CRot.x += 5.0f * (HuPadSubStkY[1] / 59.0f);
    CRot.y -= 5.0f * (HuPadSubStkX[1] / 59.0f);
    printWin(16, 40, 384, 36, &color);
    fontcolor = 14;
    print8(16, 40, 1.5f, "Center X:%.02f Y:%.02f Z:%.02f", Center.x, Center.y, Center.z);
    print8(16, 52, 1.5f, "CRot X:%.02f Y:%.02f Z:%.02f", CRot.x, CRot.y, CRot.z);
    print8(16, 64, 1.5f, "CZoom:%.02f", CZoom);
    if ((HuPadBtnDown[0] & 0x400) != 0) {
        omCameraViewSet(&lbl_1_data_204);
    }
}

void fn_1_498C(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0x90;
    color.a = 0xC0;
    if (HuPadSubStkY[0] > 29.5f) {
        Center.y += 3.5833333f;
        if (Center.y > 2500.0f) {
            Center.y = 2500.0f;
        }
    }
    if (HuPadSubStkY[0] < -29.5f) {
        Center.y -= 3.5833333f;
        if (Center.y < 350.0f) {
            Center.y = 350.0f;
        }
    }
    CRot.x += 5.0f * (HuPadSubStkY[1] / 59.0f);
    CRot.y -= 5.0f * (HuPadSubStkX[1] / 59.0f);
    if ((HuPadBtnDown[0] & 0x400) != 0) {
        omCameraViewSet(&lbl_1_data_204);
    }
}

void fn_1_4C04(Vec *out, s32 idx)
{
    s32 col;
    s32 row;

    col = idx % 9;
    row = idx / 9;
    out->x = (120.0f * col) - 480.0f;
    out->y = 2000.0f - ((100.0f * row) - 400.0f);
    out->z = -40.0f;
}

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

#include "REL/m571dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

s32 fn_1_4B18(s32 min, s32 max);
s32 fn_1_4BB4(Vec *pos, s32 min, s32 max);
s32 fn_1_4C78(Vec *pos, s32 min, s32 max);
s32 fn_1_4B54(Vec *a, Vec *b, float r1, float r2);
void fn_1_8D54(Vec *pos, s32 playerNo, s32 kind);
s32 fn_1_8E08(void);
void fn_1_83D0(s32 c0, s32 c1, s32 c2, s32 c3, s32 type);
void fn_1_8584(OMOBJ *obj);
void fn_1_8A58(Vec *pos, s32 playerNo);
void fn_1_8E5C(void);
void fn_1_8E70(void);
void fn_1_8EA0(void);
void ObjectSetup(void);
void fn_1_68C(OMOBJ *obj);
void fn_1_BF4(OMOBJ *obj);
void fn_1_D58(OMOBJ *obj);
void fn_1_1078(OMOBJ *obj);
s32 fn_1_1168(OMOBJ *obj);
s32 fn_1_1264(Vec *pos, Vec *out);
void fn_1_1518(s16 mode, s16 frameNo);
void fn_1_1630(s16 mode, s16 frameNo);
void fn_1_16F4(s16 mode, s16 frameNo);
void fn_1_1760(s16 mode, s16 frameNo);
void fn_1_1898(OMOBJ *obj);
void fn_1_18B8(s16 mode, s16 frameNo);
void fn_1_1BA0(s16 mode, s16 frameNo);
void fn_1_1D44(s32 idx);
void fn_1_1F00(OMOBJ *obj);
void fn_1_1F74(OMOBJ *obj);
void fn_1_2088(OMOBJ *obj);
void fn_1_21DC(float x, float y, float z, u32 kind, s32 idx, s32 playerNo);
void fn_1_231C(OMOBJ *obj);
void fn_1_2388(OMOBJ *obj);
void fn_1_2468(OMOBJ *obj);
void fn_1_27E8(OMOBJ *obj, s32 motion, float shift, u32 attr);
void fn_1_2870(s32 flag);
s32 fn_1_28F4(Vec *pos);
s32 fn_1_2A14(OMOBJ *obj, s32 mode);
void fn_1_2D54(void);
void fn_1_2D58(void);
void fn_1_2E28(void);
void fn_1_2F04(float x, float y, float z, u32 type, s32 idx);
s32 fn_1_2FE0(OMOBJ *obj, s32 playerNo);
void fn_1_3520(void);
void fn_1_3594(OMOBJ *obj);
void fn_1_36B8(OMOBJ *obj);
void fn_1_3700(OMOBJ *obj);
void fn_1_38E8(OMOBJ *obj);
void fn_1_3944(void);
void fn_1_3D94(void);
void fn_1_3DB8(u16 key, s16 val);
s16 fn_1_3E40(s16 key);
void fn_1_3EE4(void);
s16 fn_1_3F3C(u32 dataNum);
void fn_1_4050(float t, Vec *a, Vec *b, Vec *out);
void fn_1_41AC(Vec *pos, Vec *up, Vec *target);
s32 fn_1_4238(float t, Vec *up);
s32 fn_1_456C(float t, Vec *up);
float fn_1_4950(float cur, float target, float rate);
void fn_1_4A54(s32 speed);
void fn_1_4AC0(s16 model, char *name, Vec *out);
void fn_1_4D3C(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_4E44(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_4EC0(OMOBJ *obj, s32 motNo);
void fn_1_4F20(OMOBJ *obj);
void fn_1_50A8(OMOBJ *obj);
void fn_1_5228(OMOBJ *obj);
void fn_1_7670(OMOBJ *obj);
s32 fn_1_7A78(void);
void fn_1_7AC8(OMOBJ *obj);
void fn_1_7DF8(OMOBJ *obj);
void fn_1_832C(OMOBJ *obj);
void fn_1_8360(void);
void fn_1_83C0(s32 flag);
void fn_1_8478(s32 idx, s32 val);
void fn_1_8490(s32 type);
void fn_1_8654(OMOBJ *obj);
void fn_1_8948(OMOBJ *obj);
void fn_1_8BA8(OMOBJ *obj);
s32 fn_1_8ED0(Vec *a, Vec *b, float r1, float r2);
s32 fn_1_90C8(Vec *a, Vec *b, float r1, float r2);
float fn_1_9128(float x1, float z1, float x2, float z2);
s32 fn_1_9298(s32 min, s32 max);
s32 fn_1_92D4(Vec *pos);
s32 fn_1_9350(Vec *pos);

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

static OMOBJ *lbl_1_bss_0;
static s32 lbl_1_bss_4;
static s32 lbl_1_bss_8;
static s16 lbl_1_bss_C;
static s16 lbl_1_bss_E;
static s16 lbl_1_bss_10;
static s16 lbl_1_bss_12;
static s16 lbl_1_bss_14[100];
static MGPLAYER *lbl_1_bss_DC[4];
static s32 lbl_1_bss_EC;
#pragma pack(push, 2)
static struct {
    s32 count;
    s16 unk4[49];
} lbl_1_bss_F0;
#pragma pack(pop)
static s16 lbl_1_bss_156[53];
static OMOBJ *lbl_1_bss_1C0;
static OMOBJ *lbl_1_bss_1C4;
static OMOBJ *lbl_1_bss_1C8[49];
static OMOBJ *lbl_1_bss_28C[49];
static OMOBJ **lbl_1_bss_350;
static OMOBJ **lbl_1_bss_354;
static s16 lbl_1_bss_358;
static s32 lbl_1_bss_35C;
static s32 lbl_1_bss_360;
static s16 lbl_1_bss_364;
static OMOBJ *lbl_1_bss_368[20];
static MGSCORE *lbl_1_bss_3B8[4];
static s16 lbl_1_bss_3C8[4];
static s16 lbl_1_bss_3D0[4];
static s16 lbl_1_bss_3D8[4];
static s16 lbl_1_bss_3E0[4];
static float lbl_1_bss_3E8[4];
static s32 lbl_1_bss_3F8[4];
static s32 lbl_1_bss_408[4];
static s32 lbl_1_bss_418[4];
static s32 lbl_1_bss_428[4];
static s32 lbl_1_bss_438;
static s32 lbl_1_bss_43C[4];
static s16 lbl_1_bss_44C[16];
static s32 lbl_1_bss_46C;
static OMOBJ *lbl_1_bss_470[2];
static OMOBJ **lbl_1_bss_478;
static struct {
    M571ModelCache cache[32];
    s32 unk100;
} lbl_1_bss_47C;
static s32 lbl_1_bss_580;
static s32 lbl_1_bss_584[3];
static Vec lbl_1_bss_590[4];
static Vec lbl_1_bss_5C0[4];
static Vec lbl_1_bss_5F0[4];
static Vec lbl_1_bss_620[4];
static Vec lbl_1_bss_650;
static Vec lbl_1_bss_65C;
static Vec lbl_1_bss_668;
static Vec lbl_1_bss_674;
static HUPROCESS *lbl_1_bss_680;
static M571ListNode lbl_1_bss_684;


// pan/volume helpers (inline variants)
// TODO(shared header): game/gamework.h GWMgCoinBonusGet returns s16; original behaves as s32
static inline s32 M571BonusGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

static inline s16 M571PanGet(Vec *pos)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 32.0f + (64.0f * (screen.x / 576.0f));
    return ret;
}

static inline s16 M571VolGet(Vec *pos)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 96.0f + (31.0f * (screen.y / 480.0f));
    return ret;
}

static inline s16 M571PanRange(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + ((max - min) * (screen.x / 576.0f));
    return ret;
}

static inline s16 M571PanRangeF(Vec *pos, float min, float range)
{
    Vec screen;
    s16 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + (range * (screen.x / 576.0f));
    return ret;
}

void fn_1_3D94(void)
{
    lbl_1_bss_684.prev = NULL;
    lbl_1_bss_684.next = NULL;
}

void fn_1_3DB8(u16 key, s16 val)
{
    M571ListNode *node;
    M571ListNode *list;
    M571ListNode *oldHead;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571ListNode), 0x10000000);
    node->key = key;
    node->val = val;
    list = &lbl_1_bss_684;
    oldHead = list->next;
    list->next = node;
    if (NULL != oldHead) {
        oldHead->prev = node;
    }
    node->prev = list;
    node->next = oldHead;
}

s16 fn_1_3E40(s16 key)
{
    M571ListNode *node;
    M571ListNode *prev;
    M571ListNode *next;
    s16 val;

    node = lbl_1_bss_684.next;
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

void fn_1_3EE4(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_47C.cache[i].dataNum = 0;
        lbl_1_bss_47C.cache[i].model = -1;
    }
}

s16 fn_1_3F3C(u32 dataNum)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_47C.cache[i].dataNum) {
        return Hu3DModelLink(lbl_1_bss_47C.cache[i].model);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_47C.cache[i].dataNum == 0) {
        lbl_1_bss_47C.cache[i].dataNum = dataNum;
        lbl_1_bss_47C.cache[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        return lbl_1_bss_47C.cache[i].model;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
}

void fn_1_4050(float t, Vec *a, Vec *b, Vec *out)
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

void fn_1_41AC(Vec *pos, Vec *up, Vec *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_674 = *pos;
    lbl_1_bss_65C = *target;
}

s32 fn_1_4238(float t, Vec *up)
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
    pos.x = lbl_1_bss_674.x + (s1 * (lbl_1_bss_668.x - lbl_1_bss_674.x));
    pos.y = lbl_1_bss_674.y + (s1 * (lbl_1_bss_668.y - lbl_1_bss_674.y));
    pos.z = lbl_1_bss_674.z + (s1 * (lbl_1_bss_668.z - lbl_1_bss_674.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = sin(M_PI * (90.0f * t2) / 180.0) * sin(M_PI * (90.0f * t2) / 180.0);
    target.x = lbl_1_bss_65C.x + (s2 * (lbl_1_bss_650.x - lbl_1_bss_65C.x));
    target.y = lbl_1_bss_65C.y + (s2 * (lbl_1_bss_650.y - lbl_1_bss_65C.y));
    target.z = lbl_1_bss_65C.z + (s2 * (lbl_1_bss_650.z - lbl_1_bss_65C.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_580 = 1;
    return 0;
}

s32 fn_1_456C(float t, Vec *up)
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
        pos.x = lbl_1_bss_620[i].x + (s1 * (lbl_1_bss_5F0[i].x - lbl_1_bss_620[i].x));
        pos.y = lbl_1_bss_620[i].y + (s1 * (lbl_1_bss_5F0[i].y - lbl_1_bss_620[i].y));
        pos.z = lbl_1_bss_620[i].z + (s1 * (lbl_1_bss_5F0[i].z - lbl_1_bss_620[i].z));
        t2 = t;
        if (1.0f < t2) {
        t2 = 1.0f;
        }
        s2 = sin(M_PI * (90.0f * t2) / 180.0) * sin(M_PI * (90.0f * t2) / 180.0);
        target.x = lbl_1_bss_5C0[i].x + (s2 * (lbl_1_bss_590[i].x - lbl_1_bss_5C0[i].x));
        target.y = lbl_1_bss_5C0[i].y + (s2 * (lbl_1_bss_590[i].y - lbl_1_bss_5C0[i].y));
        target.z = lbl_1_bss_5C0[i].z + (s2 * (lbl_1_bss_590[i].z - lbl_1_bss_5C0[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_580 = 1;
    return 0;
}

float fn_1_4950(float cur, float target, float rate)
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

void fn_1_4A54(s32 speed)
{
    if (lbl_1_bss_584[0] >= 0) {
        if (speed < 0) {
        speed = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_584[0], speed);
    }
    lbl_1_bss_584[0] = -1;
}

void fn_1_4AC0(s16 model, char *name, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(model, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

// Small helpers: defined first so that CodeWarrior inlines them into the functions below
s32 fn_1_4B18(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

// distance check helper
s32 fn_1_4B54(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

s32 fn_1_4BB4(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + ((screen.x / 576.0f) * (max - min));
    return ret;
}

s32 fn_1_4C78(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = min + ((screen.y / 480.0f) * (max - min));
    return ret;
}

void fn_1_4D3C(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M571Boss *boss;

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
        Hu3DMotionShiftSet(boss->model, lbl_1_bss_44C[motNo], 0.0f, shift, attr);
        if (motNo == 14) {
        HuAudJinglePlay(0x7A);
        }
        if (motNo == 13) {
        HuAudJinglePlay(0x79);
        }
    }
}

void fn_1_4E44(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M571Boss *boss;

    boss = obj->data;
    boss->motion = motNo;
    Hu3DMotionShiftSet(boss->model, lbl_1_bss_44C[motNo], 0.0f, shift, attr);
}

void fn_1_4EC0(OMOBJ *obj, s32 motNo)
{
    M571Boss *boss;

    boss = obj->data;
    boss->motion = motNo;
    Hu3DMotionSet(boss->model, lbl_1_bss_44C[motNo]);
}

void fn_1_4F20(OMOBJ *obj)
{
    M571Boss *boss;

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

void fn_1_50A8(OMOBJ *obj)
{
    M571Boss *boss;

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

void fn_1_5228(OMOBJ *obj)
{
    M571Boss *boss;

    boss = obj->data;
    switch (boss->state) {
        case 1:
        fn_1_4D3C(obj, 2, 8.0f, 0);
        break;
        case 2:
        if (boss->timer == 0) {
            fn_1_4D3C(obj, 3, 8.0f, 0);
            HuAudFXPlay(0x969);
        }
        else if (boss->timer > 5) {
            if (boss->timer > 30) {
                boss->state = 0;
                fn_1_4D3C(obj, 0, 8.0f, 0x40000001);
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
        fn_1_50A8(obj);
        fn_1_4F20(obj);
        fn_1_4D3C(obj, (boss->counter % 3) + 5, 0.0f, 0x40000002);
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
            fn_1_50A8(obj);
            fn_1_4F20(obj);
            fn_1_4D3C(obj, (boss->counter % 3) + 5, 0.0f, 0x40000002);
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
            if (fn_1_7A78() == 0) {
                fn_1_4D3C(obj, 14, 8.0f, 0);
            }
            else {
                fn_1_4D3C(obj, 13, 8.0f, 0);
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
        fn_1_4D3C(obj, 1, 8.0f, 0x40000001);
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
            fn_1_4D3C(obj, 0, 8.0f, 0x40000001);
        }
        else {
            fn_1_4D3C(obj, 3, 8.0f, 0);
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
        fn_1_4D3C(obj, 1, 8.0f, 0x40000001);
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
        fn_1_4D3C(obj, 8, 8.0f, 0x40000001);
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
        fn_1_4D3C(obj, 10, 8.0f, 0x40000001);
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
            boss->rot.y = fn_1_4950(boss->rot.y, 0.0f, 0.5f);
            boss->timer++;
        }
        break;
        case 18:
        fn_1_4D3C(obj, 8, 8.0f, 0x40000001);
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
        fn_1_4D3C(obj, 9, 8.0f, 0x40000001);
        if (boss->timer > 120) {
            boss->state = 0;
            boss->timer = 0;
        }
        else {
            boss->rot.y = fn_1_4950(boss->rot.y, 0.0f, 0.5f);
            boss->timer++;
        }
        break;
        case 21:
        if ((float)boss->timer > 60.0f) {
            boss->state = 22;
            fn_1_4D3C(obj, 4, 8.0f, 0);
            boss->timer = 0;
        }
        else {
            fn_1_4D3C(obj, 3, 8.0f, 0);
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
            fn_1_4D3C(obj, 9, 8.0f, 0x40000001);
        }
        boss->rot.y = fn_1_4950(boss->rot.y, 0.0f, 0.5f);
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
        fn_1_4E44(obj, 1, 8.0f, 0x40000001);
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
                fn_1_4D3C(obj, 11, 8.0f, 0);
                Hu3DModelHookSet(boss->model, "a-itemhook-l", boss->effectItem);
                Hu3DModelAttrReset(boss->effectItem, 1);
                Hu3DModelAttrReset(boss->effectItem, 0x40000002);
            }
            else {
                fn_1_4D3C(obj, 12, 8.0f, 0);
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
                fn_1_4E44(obj, 0, 0.0f, 0);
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
            fn_1_4E44(obj, 1, 8.0f, 0);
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

void fn_1_7670(OMOBJ *obj)
{
    M571Boss *boss;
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
        lbl_1_bss_44C[i] = Hu3DJointMotion(boss->model, HuDataSelHeapReadNum(lbl_1_data_34[i], 0x10000000, HEAP_MODEL));
    }
    boss->motion = 0;
    Hu3DMotionSet(boss->model, lbl_1_bss_44C[0]);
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
    obj->objFunc = fn_1_5228;
}

s32 fn_1_7A78(void)
{
    s32 sum;
    s32 i;

    sum = 0;
    for (i = 0; i < 4; i++) {
        sum += lbl_1_bss_428[i];
    }
    return sum;
}

void fn_1_7AC8(OMOBJ *obj)
{
    s32 i;

    if (MgSeqModeGet() >= 5) {
        for (i = 0; i < 4; i++) {
            MgScoreWinDispSet(lbl_1_bss_3E0[i], 1);
            espDispOn(lbl_1_bss_3D8[i]);
            espDispOn(lbl_1_bss_3D0[i]);
            espDispOn(lbl_1_bss_3C8[i]);
            MgScoreDispOn(lbl_1_bss_3B8[i]);
            if (lbl_1_bss_428[i] > 99) {
                MgScoreValueSet(lbl_1_bss_3B8[i], 99);
            }
            else {
                MgScoreValueSet(lbl_1_bss_3B8[i], lbl_1_bss_428[i]);
            }
            if (lbl_1_bss_408[i] != 0) {
                if (lbl_1_bss_418[i] > 12) {
                    lbl_1_bss_408[i] = 0;
                    lbl_1_bss_418[i] = 0;
                    lbl_1_bss_3E8[i] = 1.0f;
                    MgScoreDigitScaleSet(lbl_1_bss_3B8[i], lbl_1_bss_3E8[i], lbl_1_bss_3E8[i]);
                }
                else {
                    if (lbl_1_bss_418[i] < 4) {
                        if ((lbl_1_bss_3E8[i] += 0.2f) >= 1.8f) {
                            lbl_1_bss_3E8[i] = 1.8f;
                        }
                    }
                    else {
                        if ((lbl_1_bss_3E8[i] -= 0.1f) <= 1.0f) {
                            lbl_1_bss_3E8[i] = 1.0f;
                        }
                    }
                    lbl_1_bss_418[i]++;
                    MgScoreDigitScaleSet(lbl_1_bss_3B8[i], lbl_1_bss_3E8[i], lbl_1_bss_3E8[i]);
                }
            }
        }
    }
}

void fn_1_7DF8(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_3E0[i] = MgScoreWinCreate(0x70, 0x28);
        MgScoreWinTPLvlSet(lbl_1_bss_3E0[i], 0.85f);
        MgScoreWinPosSet(lbl_1_bss_3E0[i], lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        MgScoreWinDispSet(lbl_1_bss_3E0[i], 0);
        lbl_1_bss_3D8[i] = espEntry(lbl_1_data_0[lbl_1_bss_43C[i]], 0x63, 0);
        espDispOff(lbl_1_bss_3D8[i]);
        espDrawNoSet(lbl_1_bss_3D8[i], 0);
        espPosSet(lbl_1_bss_3D8[i], lbl_1_data_7C[i][0] - 38.0f, lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_3D8[i], 1);
        if (lbl_1_bss_438 == 0) {
            lbl_1_bss_3D0[i] = espEntry(0x7E001E, 0x63, 0);
        }
        else if (lbl_1_bss_438 == 1) {
            lbl_1_bss_3D0[i] = espEntry(0x7F0014, 0x63, 0);
        }
        else {
            lbl_1_bss_3D0[i] = espEntry(0x800006, 0x63, 0);
        }
        espDispOff(lbl_1_bss_3D0[i]);
        espDrawNoSet(lbl_1_bss_3D0[i], 0);
        espPosSet(lbl_1_bss_3D0[i], lbl_1_data_7C[i][0] - 15.0f, lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_3D0[i], 1);
        lbl_1_bss_3C8[i] = espEntry(0x960030, 0x63, 15);
        espDispOff(lbl_1_bss_3C8[i]);
        espDrawNoSet(lbl_1_bss_3C8[i], 0);
        espPosSet(lbl_1_bss_3C8[i], 4.0f + lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_3C8[i], 1);
        lbl_1_bss_3B8[i] = MgScoreCreate(0x960031, -1, 1);
        MgScoreValueSet(lbl_1_bss_3B8[i], 0);
        MgScorePosSet(lbl_1_bss_3B8[i], 22.0f + lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        MgScoreMaxDigitSet(lbl_1_bss_3B8[i], 2);
        MgScoreDispOff(lbl_1_bss_3B8[i]);
        MgScorePriSet(lbl_1_bss_3B8[i], 0x63);
        lbl_1_bss_408[i] = 0;
        lbl_1_bss_418[i] = 0;
        lbl_1_bss_3F8[i] = 0;
        lbl_1_bss_3E8[i] = 1.0f;
    }
    obj->objFunc = fn_1_7AC8;
}

void fn_1_832C(OMOBJ *obj)
{
    if (lbl_1_bss_46C != 0) {
        MgActorExec();
    }
}

void fn_1_8360(void)
{
    lbl_1_bss_46C = 1;
    lbl_1_bss_470[0] = omAddObjEx(lbl_1_bss_680, 0x64, 0, 0, -1, fn_1_832C);
}

void fn_1_83C0(s32 flag)
{
    lbl_1_bss_46C = flag;
}

void fn_1_83D0(s32 c0, s32 c1, s32 c2, s32 c3, s32 type)
{
    lbl_1_bss_43C[0] = c0;
    lbl_1_bss_43C[1] = c1;
    lbl_1_bss_43C[2] = c2;
    lbl_1_bss_43C[3] = c3;
    lbl_1_bss_438 = type;
    omAddObjEx(lbl_1_bss_680, 0x65, 0, 0, -1, fn_1_7DF8);
}

void fn_1_8478(s32 idx, s32 val)
{
    lbl_1_bss_428[idx] = val;
}

void fn_1_8490(s32 type)
{
    s32 i;

    if (type == 0) {
        lbl_1_bss_364 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001A, 0x10000000, HEAP_MODEL));
    }
    else if (type == 1) {
        lbl_1_bss_364 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0011, 0x10000000, HEAP_MODEL));
    }
    else {
        lbl_1_bss_364 = Hu3DModelCreate(HuDataSelHeapReadNum(0x800003, 0x10000000, HEAP_MODEL));
    }
    Hu3DModelAttrSet(lbl_1_bss_364, 1);
    for (i = 0; i < 20; i++) {
        lbl_1_bss_368[i] = NULL;
    }
}

void fn_1_8584(OMOBJ *obj)
{
    M571Coin *coin;
    s32 i;

    coin = obj->data;
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_360--;
    for (i = 0; i < 20; i++) {
        if (obj == lbl_1_bss_368[i]) {
        lbl_1_bss_368[i] = NULL;
        break;
        }
    }
    omDelObjEx(lbl_1_bss_680, obj);
}

void fn_1_8654(OMOBJ *obj)
{
    M571Coin *coin;
#ifdef TARGET_PC
    M571Coin last;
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
                fn_1_8584(obj);
                lbl_1_bss_428[coin->playerNo]++;
                lbl_1_bss_408[coin->playerNo] = 1;
                HuAudFXPlay(0x96D);
            }
        break;
    }
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    omSetRot(obj, coin->rot.x, coin->rot.y, coin->rot.z);
}

void fn_1_8948(OMOBJ *obj)
{
    M571Coin *coin;
    s32 i;

    coin = obj->data;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_364);
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    omSetRot(obj, coin->rot.x, coin->rot.y, coin->rot.z);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 20; i++) {
        if (NULL == lbl_1_bss_368[i]) {
            lbl_1_bss_368[i] = obj;
            break;
        }
    }
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    obj->objFunc = fn_1_8654;
}

void fn_1_8A58(Vec *pos, s32 playerNo)
{
    OMOBJ *obj;
    M571Coin *coin;

    lbl_1_bss_360++;
    obj = omAddObjEx(lbl_1_bss_680, 0x66, 1, 0, -1, fn_1_8948);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Coin), 0x10000000);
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

void fn_1_8BA8(OMOBJ *obj)
{
    M571Pop *pop;
#ifdef TARGET_PC
    M571Pop last;
#endif
    M571Coin *coin;
    OMOBJ *coinObj;
    s32 playerNo;

    pop = obj->data;
    if (pop->state % 15 == 0) {
        playerNo = pop->playerNo;
        lbl_1_bss_360++;
        coinObj = omAddObjEx(lbl_1_bss_680, 0x66, 1, 0, -1, fn_1_8948);
        coinObj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Coin), 0x10000000);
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
            omDelObjEx(lbl_1_bss_680, obj);
        }
    }
    pop->state++;
}

void fn_1_8D54(Vec *pos, s32 playerNo, s32 kind)
{
    OMOBJ *obj;
    M571Pop *pop;

    obj = omAddObjEx(lbl_1_bss_680, 0x66, 0, 0, -1, fn_1_8BA8);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Pop), 0x10000000);
    pop = obj->data;
    pop->pos.x = pos->x;
    pop->pos.y = pos->y;
    pop->pos.z = pos->z;
    pop->playerNo = playerNo;
    pop->kind = kind;
    pop->state = 0;
}

s32 fn_1_8E08(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_368[i] != NULL) {
        return 1;
        }
    }
    return 1;
}

void fn_1_8E5C(void)
{
    lbl_1_bss_35C = -1;
}

void fn_1_8E70(void)
{
    lbl_1_bss_35C = HuAudSStreamPlay(0x3D);
}

void fn_1_8EA0(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_35C, 100);
}

s32 fn_1_8ED0(Vec *a, Vec *b, float r1, float r2)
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

s32 fn_1_90C8(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

// distance helpers
float fn_1_9128(float x1, float z1, float x2, float z2)
{
    float dx = x1 - x2;
    float dz = z1 - z2;
    float d;

    d = sqrtf((dx * dx) + (dz * dz));
    return d;
}

s32 fn_1_9298(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

// pan/volume helpers
s32 fn_1_92D4(Vec *pos)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 32.0f + (64.0f * (screen.x / 576.0f));
    return ret;
}

s32 fn_1_9350(Vec *pos)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 96.0f + (31.0f * (screen.y / 480.0f));
    return ret;
}

static u32 lbl_1_data_1A4[5] = { 0x8C0000, 0x8C0006, 0x8C0031, 0x8C0001, 0x8C0002 };
static OMCAMERAVIEW lbl_1_data_1B8 = { { 0.0f, 221.5f, -500.0f }, { 4.4f, 0.0f, 0.0f }, 526.0f };
static OMCAMERAVIEW lbl_1_data_1D4 = { { 0.0f, 221.9f, 268.8f }, { -27.8f, 0.9f, 0.0f }, 1749.0f };
static OMCAMERAVIEW lbl_1_data_1F0 = { { 0.0f, 221.5f, -500.0f }, { 4.4f, 0.0f, 0.0f }, 1200.0f };
static Vec lbl_1_data_20C[4] = {
    { -475.0f, 50.0f, -470.0f },
    { 475.0f, 50.0f, -470.0f },
    { -400.0f, 50.0f, 470.0f },
    { 400.0f, 50.0f, 470.0f },
};
static Vec lbl_1_data_23C[4] = {
    { -240.0f, 0.0f, -450.0f },
    { -80.36f, 0.0f, -450.0f },
    { 80.36f, 0.0f, -450.0f },
    { 240.66f, 0.0f, -450.0f },
};
static Vec lbl_1_data_26C[49] = {
    { -360.0f, 0.0f, -360.0f },
    { -240.0f, 0.0f, -360.0f },
    { -120.0f, 0.0f, -360.0f },
    { 0.0f, 0.0f, -360.0f },
    { 120.0f, 0.0f, -360.0f },
    { 240.0f, 0.0f, -360.0f },
    { 360.0f, 0.0f, -360.0f },
    { -360.0f, 0.0f, -240.0f },
    { -240.0f, 0.0f, -240.0f },
    { -120.0f, 0.0f, -240.0f },
    { 0.0f, 0.0f, -240.0f },
    { 120.0f, 0.0f, -240.0f },
    { 240.0f, 0.0f, -240.0f },
    { 360.0f, 0.0f, -240.0f },
    { -360.0f, 0.0f, -120.0f },
    { -240.0f, 0.0f, -120.0f },
    { -120.0f, 0.0f, -120.0f },
    { 0.0f, 0.0f, -120.0f },
    { 120.0f, 0.0f, -120.0f },
    { 240.0f, 0.0f, -120.0f },
    { 360.0f, 0.0f, -120.0f },
    { -360.0f, 0.0f, 0.0f },
    { -240.0f, 0.0f, 0.0f },
    { -120.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 120.0f, 0.0f, 0.0f },
    { 240.0f, 0.0f, 0.0f },
    { 360.0f, 0.0f, 0.0f },
    { -360.0f, 0.0f, 120.0f },
    { -240.0f, 0.0f, 120.0f },
    { -120.0f, 0.0f, 120.0f },
    { 0.0f, 0.0f, 120.0f },
    { 120.0f, 0.0f, 120.0f },
    { 240.0f, 0.0f, 120.0f },
    { 360.0f, 0.0f, 120.0f },
    { -360.0f, 0.0f, 240.0f },
    { -240.0f, 0.0f, 240.0f },
    { -120.0f, 0.0f, 240.0f },
    { 0.0f, 0.0f, 240.0f },
    { 120.0f, 0.0f, 240.0f },
    { 240.0f, 0.0f, 240.0f },
    { 360.0f, 0.0f, 240.0f },
    { -360.0f, 0.0f, 360.0f },
    { -240.0f, 0.0f, 360.0f },
    { -120.0f, 0.0f, 360.0f },
    { 0.0f, 0.0f, 360.0f },
    { 120.0f, 0.0f, 360.0f },
    { 240.0f, 0.0f, 360.0f },
    { 360.0f, 0.0f, 360.0f },
};
// ORIGINAL: 3 more 7x7 maps (not referenced by code)
static s32 lbl_1_data_4B8[3][49] = {
    { 1, 0, 1, 0, 1, 1, 1, 0, 1, 5, 1, 0, 1, 0, 1, 1, 0, 0, 1, 5, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 5, 0, 1, 1, 5, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1 },
    { 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0, 5, 1, 1, 1, 1, 0, 1, 0, 5, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5, 0, 1, 1, 0, 1, 0, 1, 1, 1, 0, 5, 0, 1, 0 },
    { 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 5, 0, 1, 5, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 5, 1, 0, 5, 1, 0, 1, 1, 1, 1, 0, 1, 1, 0, 0, 1, 1, 1, 1 },
};
static s32 lbl_1_data_704[8][49] = {
    { -1, -1, -1, 0, -1, -1, -1, -1, -1, 5, 1, 0, -1, -1, -1, 5, 0, 1, 1, 5, -1, 0, 1, 5, 5, 1, 1, 0, -1, 5, 0, 1, 5, 5, -1, -1, -1, 1, 0, 1, -1, -1, -1, -1, -1, 1, -1, -1, -1 },
    { -1, -1, -1, 5, -1, -1, -1, -1, -1, 0, 1, 0, -1, -1, -1, 0, 5, 1, 5, 1, -1, 5, 1, 0, 1, 0, 1, 5, -1, 5, 1, 1, 5, 0, -1, -1, -1, 1, 5, 1, -1, -1, -1, -1, -1, 0, -1, -1, -1 },
    { 0, 1, -1, 5, -1, -1, 0, 1, -1, 5, 1, -1, 5, -1, 0, -1, 0, 1, 1, -1, -1, 5, -1, 1, 0, 5, -1, -1, 0, -1, 0, 1, 0, -1, -1, 1, -1, 1, 5, -1, 5, -1, 0, 5, -1, 1, -1, -1, 0 },
    { 0, 5, -1, 1, -1, -1, 1, 1, -1, 0, 5, -1, 0, -1, 0, -1, 1, 5, 1, -1, -1, 0, -1, 5, 0, 0, -1, -1, 5, -1, 0, 1, 1, -1, -1, 1, -1, 0, 1, -1, 5, -1, 1, 0, -1, 5, -1, -1, 5 },
    { -1, -1, -1, 5, -1, -1, -1, -1, -1, 5, 1, 0, -1, -1, -1, 0, 1, 0, 1, 5, -1, 1, 5, 1, 0, 1, 5, 1, -1, -1, 1, 5, 0, -1, -1, -1, -1, 0, 0, 5, -1, -1, -1, -1, 5, 1, 1, -1, -1 },
    { -1, -1, -1, 0, -1, -1, -1, -1, -1, 1, 0, 5, -1, -1, -1, 1, 5, 1, 5, 1, -1, 5, 0, 1, 5, 0, 1, 1, -1, -1, 5, 0, 5, -1, -1, -1, -1, 1, 5, 0, -1, -1, -1, -1, 1, 0, 1, -1, -1 },
    { -1, 0, -1, -1, -1, 0, -1, 0, 1, 5, -1, 5, 1, 0, -1, 1, -1, 5, -1, 5, -1, -1, -1, 1, 1, 1, -1, -1, -1, 5, -1, 5, -1, 1, -1, 0, 5, 0, -1, 5, 1, 1, -1, 1, -1, -1, -1, 0, -1 },
    { -1, 1, -1, -1, -1, 5, -1, 5, 5, 0, -1, 0, 0, 0, -1, 0, -1, 5, -1, 0, -1, -1, -1, 5, 1, 5, -1, -1, -1, 1, -1, 5, -1, 1, -1, 1, 0, 1, -1, 1, 5, 1, -1, 1, -1, -1, -1, 1, -1 },
};
static Vec lbl_1_data_D24 = { -100.0f, 8000.0f, 0.0f };
static Vec lbl_1_data_D30 = { 0.0f, 1.0f, 0.0f };
static Vec lbl_1_data_D3C = { 0.0f, 0.0f, 0.0f };
static MGSEQ_PARAM lbl_1_data_D48 = {
    10, 0, fn_1_1518, fn_1_1630, NULL, fn_1_16F4, fn_1_1760, fn_1_18B8, fn_1_1BA0, NULL, NULL,
};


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

// NONMATCHING: register allocation of loop var vs obj (r30/r31 swapped)
void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;
    s32 k;

    OSReport("******* M571 ObjectSetup *********\n");
    OSReport("SOUNDMODE:%d\n", OSGetSoundMode());
    lbl_1_bss_680 = MgActorObjectSetup();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSet(&lbl_1_data_1B8);
    lbl_1_bss_1C4 = omAddObjEx(lbl_1_bss_680, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_358 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_358, &lbl_1_data_E4, &lbl_1_data_F0);
    Hu3DGLightStaticSet(lbl_1_bss_358, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_358);
    Hu3DGLightColorSet(lbl_1_bss_358, lbl_1_data_FC.r, lbl_1_data_FC.g, lbl_1_data_FC.b, lbl_1_data_FC.a);
    Hu3DShadowCreate(10.0f, 10.0f, 10000.0f);
    Hu3DShadowColSet(0x10, 0x10, 0x10);
    Hu3DShadowPosSet(&lbl_1_data_D24, &lbl_1_data_D30, &lbl_1_data_D3C);
    Hu3DShadowTPLvlSet(0.6f);
    fn_1_2D58();
    lbl_1_bss_12 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0002, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_12, 1);
    lbl_1_bss_10 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0006, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_10, 1);
    for (i = 0; i < 49; i++) {
        lbl_1_bss_28C[i] = NULL;
    }
    lbl_1_bss_E = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001A, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001D, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_E, 1);
    Hu3DModelAttrSet(lbl_1_bss_C, 1);
    lbl_1_bss_F0.count = 0;
    lbl_1_bss_EC = 0;
    fn_1_2E28();
    lbl_1_bss_0 = omAddObjEx(lbl_1_bss_680, 0x66, 0x36, 0, -1, fn_1_68C);
    HuPrcVSleep();
    omMakeGroupEx(lbl_1_bss_680, 1, 4);
    lbl_1_bss_350 = omGetGroupMemberListEx(lbl_1_bss_680, 1);
    omMakeGroupEx(lbl_1_bss_680, 0, 4);
    lbl_1_bss_354 = omGetGroupMemberListEx(lbl_1_bss_680, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_680, 0x64, 0, 0, 0, fn_1_BF4);
        lbl_1_bss_354[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Player), 0x10000000);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_680, 5, 1);
    lbl_1_bss_478 = omGetGroupMemberListEx(lbl_1_bss_680, 5);
    obj = omAddObjEx(lbl_1_bss_680, 0x6A, 0, 0, 5, fn_1_7670);
    *lbl_1_bss_478 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Boss), 0x10000000);
    obj->work[0] = 0;
    lbl_1_bss_364 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001A, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_364, 1);
    for (k = 0; k < 20; k++) {
        lbl_1_bss_368[k] = NULL;
    }
    lbl_1_bss_35C = -1;
    fn_1_2870(0);
    MgSeqCreatePrio(&lbl_1_data_D48, 1000);
}

void fn_1_68C(OMOBJ *obj)
{
    MGACTOR_PARAM param;
    Vec pos;
    s32 i;

    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0000, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0001, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = lbl_1_bss_156[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0003, 0x10000000, HEAP_MODEL));
    obj->mdlId[3] = lbl_1_bss_156[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0004, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 49; i++) {
        obj->mdlId[i + 4] = lbl_1_bss_156[i + 2] = Hu3DModelLink(lbl_1_bss_12);
        if (lbl_1_data_704[lbl_1_bss_8][i] == -1) {
            pos.y = -1000.0f;
        }
        else {
            pos.y = lbl_1_data_26C[i].y;
        }
        pos.x = lbl_1_data_26C[i].x;
        pos.z = lbl_1_data_26C[i].z;
        Hu3DModelPosSet(obj->mdlId[i + 4], pos.x, pos.y, pos.z);
    }
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    MgActorColMapInit(lbl_1_bss_156, 0x33, 0x37);
    lbl_1_bss_DC[0] = MgPlayerCreate(0, &param, 4, 1, -3, NULL);
    param.param++;
    lbl_1_bss_DC[1] = MgPlayerCreate(1, &param, 4, 1, -3, NULL);
    param.param++;
    lbl_1_bss_DC[2] = MgPlayerCreate(2, &param, 4, 1, -3, NULL);
    param.param++;
    lbl_1_bss_DC[3] = MgPlayerCreate(3, &param, 4, 1, -3, NULL);
    param.param++;
    lbl_1_bss_DC[0]->actor->pos.x = lbl_1_data_20C[0].x;
    lbl_1_bss_DC[0]->actor->pos.y = lbl_1_data_20C[0].y;
    lbl_1_bss_DC[0]->actor->pos.z = lbl_1_data_20C[0].z;
    lbl_1_bss_DC[1]->actor->pos.x = lbl_1_data_20C[1].x;
    lbl_1_bss_DC[1]->actor->pos.y = lbl_1_data_20C[1].y;
    lbl_1_bss_DC[1]->actor->pos.z = lbl_1_data_20C[1].z;
    lbl_1_bss_DC[2]->actor->pos.x = lbl_1_data_20C[2].x;
    lbl_1_bss_DC[2]->actor->pos.y = lbl_1_data_20C[2].y;
    lbl_1_bss_DC[2]->actor->pos.z = lbl_1_data_20C[2].z;
    lbl_1_bss_DC[3]->actor->pos.x = lbl_1_data_20C[3].x;
    lbl_1_bss_DC[3]->actor->pos.y = lbl_1_data_20C[3].y;
    lbl_1_bss_DC[3]->actor->pos.z = lbl_1_data_20C[3].z;
    MgPlayerVibrateCreate(lbl_1_bss_DC[0]);
    MgPlayerVibrateCreate(lbl_1_bss_DC[1]);
    MgPlayerVibrateCreate(lbl_1_bss_DC[2]);
    MgPlayerVibrateCreate(lbl_1_bss_DC[3]);
    MgActorColCylSet();
    Hu3DModelShadowMapSet(obj->mdlId[0]);
    Hu3DModelAttrSet(obj->mdlId[1], 0x40000001);
    CharEffectLayerSet(5);
    Hu3DModelAttrSet(obj->mdlId[2], 1);
    Hu3DModelAttrSet(obj->mdlId[3], 1);
    for (i = 0; i < 49; i++) {
        Hu3DModelAttrSet(obj->mdlId[i + 4], 1);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelShadowSet(lbl_1_bss_DC[i]->actor->mdlId);
    }
    obj->objFunc = NULL;
}

void fn_1_BF4(OMOBJ *obj)
{
    M571Player *player;

    player = obj->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->unkC = 0;
    player->score = 0;
    player->btn = 0;
    player->btnDown = 0;
    player->dif = GwPlayerConf[player->no].dif;
    player->aiState = 0;
    player->aiTimer = 0;
    switch (player->dif) {
        case 0:
        player->aiWait = fn_1_4B18(60, 80);
        player->unk88 = 2;
        break;
        case 1:
        player->aiWait = fn_1_4B18(30, 45);
        player->unk88 = 7;
        break;
        case 2:
        player->aiWait = fn_1_4B18(10, 25);
        player->unk88 = 15;
        break;
        case 3:
        player->aiWait = fn_1_4B18(1, 5);
        player->unk88 = 0;
        break;
    }
    obj->objFunc = fn_1_D58;
}

void fn_1_D58(OMOBJ *obj)
{
    M571Player *player;
    s32 idx;

    player = obj->data;
    if (MgSeqModeGet() == 5) {
        fn_1_2870(1);
        if (GwPlayerConf[player->no].type != 0) {
        player->stickX = 0;
        player->stickY = 0;
        player->btnDown = 0;
        player->btn = 0;
        fn_1_1078(obj);
        MgPlayerPadSet(lbl_1_bss_DC[player->no], player->stickX, player->stickY, player->btnDown, player->btn);
        }
        player->colAttr = lbl_1_bss_DC[player->no]->actor->colGroundAttr;
        player->colMesh = lbl_1_bss_DC[player->no]->actor->colMesh;
        player->mode = lbl_1_bss_DC[player->no]->mode;
        if (player->mode == 3) {
        if (player->pos.y < 190.0f && player->canSwing != 0) {
            player->swingTimer++;
            idx = fn_1_2A14(obj, 0);
            if (idx != -1) {
                fn_1_2FE0(lbl_1_bss_1C8[idx], player->no);
                fn_1_1D44(idx);
                omVibrate(player->padNo, 15, 6, 6);
                player->canSwing = 0;
            }
        }
        }
        else {
        player->swingTimer = 0;
        player->canSwing = 1;
        }
    }
    else {
        fn_1_2870(0);
    }
    player->pos.x = lbl_1_bss_DC[player->no]->actor->pos.x;
    player->pos.y = lbl_1_bss_DC[player->no]->actor->pos.y;
    player->pos.z = lbl_1_bss_DC[player->no]->actor->pos.z;
    player->unk24 = 0.0f;
    player->rotY = lbl_1_bss_DC[player->no]->actor->rotY;
    player->unk2C = 0.0f;
    player->velY = lbl_1_bss_DC[player->no]->actor->velY;
    CharModelVoicePanSet(player->charNo, M571PanRange(&player->pos, 32, 96));
}

void fn_1_1078(OMOBJ *obj)
{
    M571Player *player;

    player = obj->data;
    switch (player->aiState) {
        case 0:
        if (fn_1_1264(&player->pos, &player->target) != 0) {
            player->aiState = 1;
        }
        else {
            player->aiState = 2;
        }
        break;
        case 1:
        if (fn_1_1168(obj) != 0) {
            player->aiState = 2;
        }
        else if ((player->colAttr & 0xBF80) != 0) {
            player->btnDown |= 0x200;
        }
        break;
        case 2:
        player->aiTimer++;
        if (player->aiTimer > player->aiWait) {
            player->aiState = 0;
            player->aiTimer = 0;
        }
        break;
    }
}

s32 fn_1_1168(OMOBJ *obj)
{
    M571Player *player;
    Vec dir;
    float radius = 3600.001f;
    float v[3];

    player = obj->data;
    PSVECSubtract(&player->target, &player->pos, &dir);
    dir.y = 0.0f;
    if (PSVECSquareMag(&dir) < radius) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    v[0] = dir.x;
    v[1] = dir.z;
    player->stickX = (s8)(56.0f * v[0]);
    player->stickY = (s8)(56.0f * -v[1]);
    return 0;
}

s32 fn_1_1264(Vec *pos, Vec *out)
{
    Vec best;
    float dist;
    float bestDist;
    s32 i;

    bestDist = 1000000.0f;
    for (i = 0; i < 49; i++) {
        if (lbl_1_bss_1C8[i] != NULL) {
        dist = fn_1_9128(pos->x, pos->z, lbl_1_data_26C[i].x, lbl_1_data_26C[i].z);
        if (bestDist > dist) {
            best.x = lbl_1_data_26C[i].x;
            best.y = lbl_1_data_26C[i].y;
            best.z = lbl_1_data_26C[i].z;
            bestDist = dist;
        }
        }
    }
    if (bestDist != 1000000.0f) {
        out->x = best.x;
        out->y = best.y;
        out->z = best.z;
        return 1;
    }
    return 0;
}

void fn_1_1518(s16 mode, s16 frameNo)
{
    M571Chars chars;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        for (i = 0; i < 4; i++) {
        M571Player *player = lbl_1_bss_354[i]->data;
        chars.c[i] = player->charNo;
        }
        fn_1_83D0(chars.c[0], chars.c[1], chars.c[2], chars.c[3], 0);
    }
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
        MgActorExec();
    }
    fn_1_8E70();
}

void fn_1_1630(s16 mode, s16 frameNo)
{
    M571Boss *boss;
    s32 i;

    boss = (*lbl_1_bss_478)->data;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    boss->state = 1;
    for (i = 0; i < 150; i++) {
        HuPrcVSleep();
    }
    omCameraViewMoveSimple(&lbl_1_data_1D4, 90);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    boss->timer = 0;
    boss->unk28 = 1300.0f;
    boss->state = 2;
    MgSeqModeNext();
}

void fn_1_16F4(s16 mode, s16 frameNo)
{
    M571Boss *boss;

    boss = (*lbl_1_bss_478)->data;
    if (MgSeqFrameNoGet() == 0) {
        boss->state = 3;
    }
    fn_1_2D54();
    MgActorExec();
    if (lbl_1_bss_4 == 0) {
        MgSeqModeNext();
    }
}

void fn_1_1760(s16 mode, s16 frameNo)
{
    M571Player *player;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        fn_1_8EA0();
        lbl_1_bss_1C0 = omAddObjEx(lbl_1_bss_680, 0x64, 0, 0, -1, fn_1_1898);
    }
    if (MgSeqFrameNoGet() > 300) {
        if (fn_1_8E08() != 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_354[i]->data;
            Hu3DModelAttrReset(lbl_1_bss_DC[i]->actor->mdlId, 1);
        }
        MgSeqModeNext();
        }
    }
}

void fn_1_1898(OMOBJ *obj)
{
    MgActorExec();
}

void fn_1_18B8(s16 mode, s16 frameNo)
{
    M571Player *player;
    M571Boss *boss;
    M571Boss *boss2;
    OMOBJ *obj;
    OMOBJ *bossObj;
    s32 i;

    boss = (*lbl_1_bss_478)->data;
    if (MgSeqFrameNoGet() == 30) {
        WipeCreate(2, 6, 30);
        WipeColorSet(0xFF, 0xFF, 0xFF);
        do {
        HuPrcVSleep();
        } while (WipeCheckEnd() != 0);
        omDelObjEx(lbl_1_bss_680, lbl_1_bss_1C0);
        omCameraViewSet(&lbl_1_data_1F0);
        for (i = 0; i < 4; i++) {
        player = lbl_1_bss_354[i]->data;
        MgActorKill((MGACTOR *)lbl_1_bss_DC[i]);
        omDelObjEx(lbl_1_bss_680, lbl_1_bss_354[i]);
        }
        CharModelKill(-1);
        for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_680, 0x65, 1, 3, 1, fn_1_3700);
        lbl_1_bss_350[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Result), 0x10000000);
        obj->work[0] = i;
        }
        fn_1_3520();
        boss->state = 0;
        bossObj = *lbl_1_bss_478;
        boss2 = bossObj->data;
        Hu3DMotionSpeedSet(boss2->model, 1.0f);
        if (boss2->motion != 0) {
        boss2->motion = 0;
        Hu3DMotionShiftSet(boss2->model, lbl_1_bss_44C[0], 0.0f, 0.0f, 0x40000001);
        }
        Hu3DModelAttrReset(boss->model, 1);
        Hu3DModelHookObjReset(boss->model2, "itemhook1");
        Hu3DModelHookObjReset(boss->model2, "itemhook2");
        Hu3DModelHookObjReset(boss->model, "a-itemhook-l");
        Hu3DModelHookObjReset(boss->model, "a-itemhook-r");
        Hu3DModelAttrSet(boss->model2, 1);
        Hu3DModelAttrSet(boss->hookL, 1);
        Hu3DModelAttrSet(boss->hookR, 1);
        HuPrcVSleep();
        boss->pos.x = lbl_1_data_70.x;
        boss->pos.y = lbl_1_data_70.y;
        boss->pos.z = lbl_1_data_70.z;
        boss->rot.x = boss->rot.y = boss->rot.z = 0.0f;
        WipeCreate(1, 5, 30);
        do {
        HuPrcVSleep();
        } while (WipeCheckEnd() != 0);
        MgSeqModeNext();
    }
}

void fn_1_1BA0(s16 mode, s16 frameNo)
{
    OMOBJ *obj;
    M571Boss *boss;
    M571Result *result;
    s16 bonus;
    s32 no;
    s32 i;

    boss = (*lbl_1_bss_478)->data;
    if (MgSeqFrameNoGet() == 0) {
        boss->state = 6;
        boss->timer = 0;
        for (i = 0; i < 4; i++) {
        result = lbl_1_bss_350[i]->data;
        if (result->score >= 1) {
            fn_1_27E8(lbl_1_bss_350[i], 1, 8.0f, 0);
        }
        else {
            fn_1_27E8(lbl_1_bss_350[i], 2, 8.0f, 0);
            if (lbl_1_bss_428[0] == 0 && lbl_1_bss_428[1] == 0 && lbl_1_bss_428[2] == 0 && lbl_1_bss_428[3] == 0) {
                CharFXPlay(result->charNo, 0x200);
            }
        }
        GWMgCoinBonusSet(result->no, M571BonusGet(result->no) + result->score);
        }
    }
}

void fn_1_1D44(s32 idx)
{
    OMOBJ *obj;
    M571Drop *drop;

    if (lbl_1_bss_F0.count <= 48) {
        lbl_1_bss_F0.count++;
        obj = omAddObjEx(lbl_1_bss_680, 0x68, 1, 0, -1, fn_1_1F74);
        obj->work[0] = 0;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Drop), 0x10000000);
        drop = obj->data;
        drop->pos.x = lbl_1_data_26C[idx].x;
        drop->pos.y = lbl_1_data_26C[idx].y;
        drop->pos.z = lbl_1_data_26C[idx].z;
        drop->state = 0;
        HuAudFXPlayVolPan(0x96B, M571VolGet(&drop->pos), M571PanGet(&drop->pos));
    }
}

void fn_1_1F00(OMOBJ *obj)
{
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_F0.count--;
    omDelObjEx(lbl_1_bss_680, obj);
}

void fn_1_1F74(OMOBJ *obj)
{
    M571Drop *drop;

    drop = obj->data;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_10);
    omSetTra(obj, drop->pos.x, drop->pos.y, drop->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    Hu3DMotionTimeSet(obj->mdlId[0], 0.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
    Hu3DModelAttrSet(obj->mdlId[0], 0);
    obj->objFunc = fn_1_2088;
}

void fn_1_2088(OMOBJ *obj)
{
    M571Drop *drop;

    drop = obj->data;
    switch (drop->state) {
        case 0:
        if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
            drop->timer = 0;
            drop->state = 1;
        }
        break;
        case 1:
        if (drop->timer > 30) {
            fn_1_1F00(obj);
            return;
        }
        drop->timer++;
        if ((drop->timer & 1) != 0) {
            Hu3DModelAttrSet(obj->mdlId[0], 1);
        }
        else {
            Hu3DModelAttrReset(obj->mdlId[0], 1);
        }
        break;
    }
    omSetTra(obj, drop->pos.x, drop->pos.y, drop->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
}

void fn_1_21DC(float x, float y, float z, u32 kind, s32 idx, s32 playerNo)
{
    OMOBJ *obj;
    M571Effect *eff;

    if (lbl_1_bss_EC <= 48) {
        lbl_1_bss_EC++;
        obj = omAddObjEx(lbl_1_bss_680, 0x69, 1, 0, -1, fn_1_2388);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Effect), 0x10000000);
        obj->work[0] = kind;
        eff = obj->data;
        eff->pos.x = x;
        eff->pos.y = y;
        eff->pos.z = z;
        eff->rot.x = eff->rot.y = eff->rot.z = 0.0f;
        eff->kind = kind;
        eff->sca.x = eff->sca.y = eff->sca.z = 0.1f;
        eff->state = 1;
        eff->timer = 0;
        eff->angle = 0.0f;
        eff->idx = idx;
        eff->playerNo = playerNo;
    }
}

void fn_1_231C(OMOBJ *obj)
{
    M571Effect *eff;

    eff = obj->data;
    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_EC--;
    omDelObjEx(lbl_1_bss_680, obj);
}

void fn_1_2388(OMOBJ *obj)
{
    M571Effect *eff;

    eff = obj->data;
    if (obj->work[0] == 0) {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_E);
    }
    else {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_C);
    }
    Hu3DModelShadowSet(obj->mdlId[0]);
    omSetTra(obj, eff->pos.x, eff->pos.y, eff->pos.z);
    omSetRot(obj, eff->rot.x, eff->rot.y, eff->rot.z);
    omSetSca(obj, eff->sca.x, eff->sca.y, eff->sca.z);
    lbl_1_bss_28C[eff->idx] = obj;
    obj->objFunc = fn_1_2468;
}

void fn_1_2468(OMOBJ *obj)
{
    M571Effect *eff;
    float s;

    eff = obj->data;
    switch (eff->state) {
        case 1:
        Hu3DModelAttrReset(obj->mdlId[0], 1);
        eff->timer++;
        if (eff->timer > 30) {
            eff->timer = 0;
            eff->sca.x = eff->sca.y = eff->sca.z = 1.0f;
            eff->state = 0;
        }
        else {
            s = sin(M_PI * eff->angle / 180.0);
            eff->angle += 4.3333335f;
            eff->sca.x = eff->sca.y = eff->sca.z = 1.25 * s;
            if (eff->angle <= 90.0f) {
                eff->pos.y += 10.0f;
            }
        }
        break;
        case 0:
        if (eff->timer > 10) {
            eff->timer = 0;
            if (eff->playerNo != -1) {
                if (eff->kind == 0) {
                    fn_1_8D54(&eff->pos, eff->playerNo, 1);
                }
                else if (eff->kind == 1) {
                    fn_1_8D54(&eff->pos, eff->playerNo, 5);
                }
            }
            eff->state = 3;
        }
        else {
            eff->timer++;
        }
        break;
        case 2:
        if (eff->timer > 30) {
            eff->state = 3;
        }
        else {
            eff->timer++;
            if ((eff->timer & 1) != 0) {
                Hu3DModelAttrSet(obj->mdlId[0], 1);
            }
            else {
                Hu3DModelAttrReset(obj->mdlId[0], 1);
            }
        }
        break;
        case 3:
        fn_1_231C(obj);
        return;
    }
    omSetTra(obj, eff->pos.x, eff->pos.y, eff->pos.z);
    omSetRot(obj, eff->rot.x, eff->rot.y, eff->rot.z);
    omSetSca(obj, eff->sca.x, eff->sca.y, eff->sca.z);
}

void fn_1_27E8(OMOBJ *obj, s32 motion, float shift, u32 attr)
{
    M571Result *result;

    result = obj->data;
    if (result->motion != motion) {
        result->motion = motion;
        CharMotionShiftSet(result->charNo, result->mtn[motion], 0.0f, shift, attr);
    }
}

void fn_1_2870(s32 flag)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (flag != 0) {
        MgPlayerAttrReset(lbl_1_bss_DC[i], 1);
        }
        else {
        MgPlayerAttrSet(lbl_1_bss_DC[i], 1);
        }
    }
}

s32 fn_1_28F4(Vec *pos)
{
    Vec b;
    Vec a;
    s32 i;

    for (i = 0; i < 49; i++) {
        if (lbl_1_bss_1C8[i] != NULL) {
        b.x = lbl_1_data_26C[i].x;
        b.y = lbl_1_data_26C[i].y;
        b.z = lbl_1_data_26C[i].z;
        a.x = pos->x;
        a.y = pos->y;
        a.z = pos->z;
        if (fn_1_4B54(&b, &a, 50.0f, 40.0f) != 0) {
            return i;
        }
        }
    }
    return -1;
}

s32 fn_1_2A14(OMOBJ *obj, s32 mode)
{
    M571Player *player;
    Vec off;

    player = obj->data;
    if (mode == 0) {
        off.x = 3.5 * (player->swingTimer * sin(M_PI * player->rotY / 180.0));
        off.y = 0.0f;
        off.z = 3.5 * (player->swingTimer * cos(M_PI * player->rotY / 180.0));
    }
    else {
        off.x = 3.5 * (player->unk38 * sin(M_PI * player->rotY / 180.0));
        off.y = 0.0f;
        off.z = 3.5 * (player->unk38 * cos(M_PI * player->rotY / 180.0));
    }
    off.x += player->pos.x;
    off.z += player->pos.z;
    return fn_1_28F4(&off);
}

void fn_1_2D54(void)
{
}

void fn_1_2D58(void)
{
    s32 i;

    omMakeGroupEx(lbl_1_bss_680, 2, 49);
    lbl_1_bss_14[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0005, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_14[0], 1);
    lbl_1_bss_1C8[0] = (OMOBJ *)omGetGroupMemberListEx(lbl_1_bss_680, 2);
    lbl_1_bss_4 = 0;
    for (i = 0; i < 49; i++) {
        lbl_1_bss_1C8[i] = NULL;
    }
}

void fn_1_2E28(void)
{
    s32 i;
    s32 map;

    map = frandmod(8);
    lbl_1_bss_8 = map;
    for (i = 0; i < 49; i++) {
        if (lbl_1_data_704[map][i] != -1) {
        fn_1_2F04(lbl_1_data_26C[i].x, lbl_1_data_26C[i].y, lbl_1_data_26C[i].z, lbl_1_data_704[map][i], i);
        }
    }
}

void fn_1_2F04(float x, float y, float z, u32 type, s32 idx)
{
    OMOBJ *obj;
    M571Tile *tile;

    if (lbl_1_bss_4 <= 48) {
        obj = omAddObjEx(lbl_1_bss_680, 0x67, 1, 0, 2, fn_1_3594);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M571Tile), 0x10000000);
        obj->work[0] = type;
        tile = obj->data;
        tile->pos.x = x;
        tile->pos.y = y;
        tile->pos.z = z;
        tile->idx = idx;
        lbl_1_bss_4++;
    }
}

s32 fn_1_2FE0(OMOBJ *obj, s32 playerNo)
{
    M571Tile *tile;
    Vec pos;
    s32 type;

    tile = obj->data;
    Hu3DModelKill(obj->mdlId[0]);
    pos.x = lbl_1_data_26C[tile->idx].x;
    pos.y = lbl_1_data_26C[tile->idx].y;
    pos.z = lbl_1_data_26C[tile->idx].z;
    type = lbl_1_data_704[lbl_1_bss_8][tile->idx];
    Hu3DModelPosSet(lbl_1_bss_156[tile->idx + 2], pos.x, -1000.0f, pos.z);
    if (playerNo != -1) {
        if (type == 1) {
        fn_1_21DC(pos.x, pos.y, pos.z, 0, tile->idx, playerNo);
        HuAudFXPlayVolPan(0x96C, M571VolGet(&pos), M571PanGet(&pos));
        }
        else if (type == 5) {
        fn_1_21DC(pos.x, pos.y, pos.z, 1, tile->idx, playerNo);
        HuAudFXPlayVolPan(0x96C, M571VolGet(&pos), M571PanGet(&pos));
        }
    }
    lbl_1_bss_1C8[tile->idx] = NULL;
    lbl_1_bss_4--;
    omDelObjEx(lbl_1_bss_680, obj);
    return type;
}

void fn_1_3520(void)
{
    s32 i;

    for (i = 0; i < 49; i++) {
        if (lbl_1_bss_1C8[i] != NULL) {
        fn_1_2FE0(lbl_1_bss_1C8[i], -1);
        }
    }
}

void fn_1_3594(OMOBJ *obj)
{
    M571Tile *tile;

    tile = obj->data;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_14[0]);
    Hu3DModelShadowMapSet(obj->mdlId[0]);
    omSetTra(obj, tile->pos.x, tile->pos.y, tile->pos.z);
    omSetRot(obj, 0.0f, 1.4117647f * (u8)frand(), 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    lbl_1_bss_1C8[tile->idx] = obj;
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    obj->objFunc = fn_1_36B8;
}

void fn_1_36B8(OMOBJ *obj)
{
    M571Tile *tile;

    tile = obj->data;
    omSetTra(obj, tile->pos.x, tile->pos.y, tile->pos.z);
}

void fn_1_3700(OMOBJ *obj)
{
    M571Result *result;
    s32 i;

    result = obj->data;
    result->no = obj->work[0];
    result->charNo = GwPlayerConf[result->no].charNo;
    result->score = lbl_1_bss_428[result->no];
    obj->mdlId[0] = CharModelCreate(result->charNo, 2);
    for (i = 0; i < 3; i++) {
        result->mtn[i] = CharMotionCreate(result->charNo, lbl_1_data_1A4[i]);
    }
    CharMotionSet(result->charNo, result->mtn[0]);
    result->motion = 3;
    result->model = obj->mdlId[0];
    result->pos.x = lbl_1_data_23C[result->no].x;
    result->pos.y = lbl_1_data_23C[result->no].y;
    result->pos.z = lbl_1_data_23C[result->no].z;
    result->rot.x = result->rot.y = result->rot.z = 0.0f;
    Hu3DModelAttrSet(result->model, 0x40000001);
    Hu3DModelShadowSet(result->model);
    CharModelVoicePanSet(result->charNo, M571PanRangeF(&result->pos, 32.0f, 64.0f));
    obj->objFunc = fn_1_38E8;
}

void fn_1_38E8(OMOBJ *obj)
{
    M571Result *result;

    result = obj->data;
    omSetTra(obj, result->pos.x, result->pos.y, result->pos.z);
    omSetRot(obj, result->rot.x, result->rot.y, result->rot.z);
}

void fn_1_3944(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0x90;
    color.a = 0xC0;
    CZoom += HuPadTrigL[0] / 5;
    CZoom -= HuPadTrigR[0] / 5;
    Center.x += 10.0f * (HuPadSubStkX[0] / 59.0f);
    Center.z -= 10.0f * (HuPadSubStkY[0] / 59.0f);
    CRot.x += 5.0f * (HuPadSubStkY[1] / 59.0f);
    CRot.y -= 5.0f * (HuPadSubStkX[1] / 59.0f);
    printWin(16, 40, 324, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.5f, "Center.x:%.02f", Center.x);
    print8(16, 52, 1.5f, "Center.y:%.02f", Center.y);
    print8(16, 64, 1.5f, "Center.z:%.02f", Center.z);
    print8(16, 76, 1.5f, "CRot.x:%.02f", CRot.x);
    print8(16, 88, 1.5f, "CRot.y:%.02f", CRot.y);
    print8(16, 100, 1.5f, "CRot.y:%.02f", CRot.z);
    print8(16, 112, 1.5f, "CZoom:%.02f", CZoom);
    if ((HuPadBtnDown[0] & 0x400) != 0) {
        omCameraViewSet(&lbl_1_data_1D4);
    }
}

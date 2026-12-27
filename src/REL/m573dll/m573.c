#define HU_ORIG_CharModelVoicePanSet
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

#include "REL/m573dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);

s32 fn_1_4084(s32 min, s32 max);

void fn_1_5C8(OMOBJ *obj);
void fn_1_8BC(OMOBJ *obj);
void fn_1_DAC(OMOBJ *obj);
s32 fn_1_EE4(OMOBJ *obj);
s32 fn_1_1028(Vec *pos, Vec *out);
void fn_1_12B8(M573Player *player, OMOBJ *obj);
s32 fn_1_171C(Vec *pos, float radius);
void fn_1_182C(Vec *a, Vec *b, float r1, float r2);
void fn_1_1A14(s16 mode, s16 frameNo);
void fn_1_1B78(s16 mode, s16 frameNo);
void fn_1_1C3C(s16 mode, s16 frameNo);
void fn_1_1CA4(s16 mode, s16 frameNo);
void fn_1_1DC4(s16 mode, s16 frameNo);
void fn_1_20B4(s16 mode, s16 frameNo);
void fn_1_2260(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_22EC(void);
void fn_1_22F0(OMOBJ *obj);
void fn_1_25B4(void);
void fn_1_2690(float x, float y, float z, s32 type, s32 idx);
s32 fn_1_2814(s32 idx, s32 playerNo);
void fn_1_2850(OMOBJ *obj);
void fn_1_28E8(void);
void fn_1_29CC(OMOBJ *obj);
void fn_1_2AE4(OMOBJ *obj);
s32 fn_1_2DA0(Vec *pos, float radius);
void fn_1_2F40(void);
void fn_1_3300(void);
void fn_1_3324(u16 key, s16 val);
s16 fn_1_33AC(s16 key);
void fn_1_3450(void);
s16 fn_1_34A8(u32 dataNum);
void fn_1_35BC(float t, Vec *a, Vec *b, Vec *out);
void fn_1_3718(Vec *pos, Vec *up, Vec *target);
s32 fn_1_37A4(float t, Vec *up);
s32 fn_1_3AD8(float t, Vec *up);
float fn_1_3EBC(float cur, float target, float rate);
void fn_1_3FC0(s32 speed);
void fn_1_402C(s16 model, char *name, Vec *out);

s32 fn_1_40C0(Vec *a, Vec *b, float r1, float r2);
s32 fn_1_4120(Vec *pos, s32 min, s32 max);
s32 fn_1_41E4(Vec *pos, s32 min, s32 max);
void fn_1_42A8(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_43B0(OMOBJ *obj, s32 motNo, float shift, u32 attr);
void fn_1_442C(OMOBJ *obj, s32 motNo);
void fn_1_448C(OMOBJ *obj);
void fn_1_4614(OMOBJ *obj);
void fn_1_4794(OMOBJ *obj);
void fn_1_6BDC(OMOBJ *obj);
s32 fn_1_6FE4(void);
void fn_1_7034(OMOBJ *obj);
void fn_1_7364(OMOBJ *obj);
void fn_1_7898(OMOBJ *obj);
void fn_1_78CC(void);
void fn_1_792C(s32 flag);
void fn_1_793C(s32 p0, s32 p1, s32 p2, s32 p3, s32 type);
void fn_1_79E4(s32 playerNo, s32 score);
void fn_1_79FC(s32 type);
void fn_1_7AF0(OMOBJ *obj);
void fn_1_7BC0(OMOBJ *obj);
void fn_1_7EB4(OMOBJ *obj);
void fn_1_7FC4(Vec *pos, s32 playerNo);
void fn_1_8114(OMOBJ *obj);
void fn_1_82C0(Vec *pos, s32 playerNo, s32 count);
s32 fn_1_8374(void);
void fn_1_83C8(void);
void fn_1_83DC(void);
void fn_1_840C(void);
s32 fn_1_843C(Vec *a, Vec *b, float r1, float r2);
s32 fn_1_8634(Vec *a, Vec *b, float r1, float r2);
float fn_1_8694(float x1, float z1, float x2, float z2);
s32 fn_1_8804(s32 min, s32 max);
s32 fn_1_8840(Vec *pos);
s32 fn_1_88BC(Vec *pos);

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
static s32 lbl_1_bss_0;
static s16 lbl_1_bss_4;
static s16 lbl_1_bss_6;
static s16 lbl_1_bss_8;
static s32 lbl_1_bss_C;
static s16 lbl_1_bss_10[2];
static OMOBJ *lbl_1_bss_14;
static OMOBJ *lbl_1_bss_18[81];
static OMOBJ **lbl_1_bss_15C;
static s16 lbl_1_bss_160;
static s32 lbl_1_bss_164;
static s32 lbl_1_bss_168;
static s16 lbl_1_bss_16C;
static OMOBJ *lbl_1_bss_170[20];
static MGSCORE *lbl_1_bss_1C0[4];
static s16 lbl_1_bss_1D0[4];
static s16 lbl_1_bss_1D8[4];
static s16 lbl_1_bss_1E0[4];
static s16 lbl_1_bss_1E8[4];
static float lbl_1_bss_1F0[4];
static s32 lbl_1_bss_200[4];
static s32 lbl_1_bss_210[4];
static s32 lbl_1_bss_220[4];
static s32 lbl_1_bss_230[4];
static s32 lbl_1_bss_240;
static s32 lbl_1_bss_244[4];
static s16 lbl_1_bss_254[16];
static s32 lbl_1_bss_274;
static OMOBJ *lbl_1_bss_278;
static OMOBJ **lbl_1_bss_280;
static M573ModelCache lbl_1_bss_284[32];
static s32 lbl_1_bss_388;
static s32 lbl_1_bss_38C[3];
static Vec lbl_1_bss_398[4];
static Vec lbl_1_bss_3C8[4];
static Vec lbl_1_bss_3F8[4];
static Vec lbl_1_bss_428[4];
static Vec lbl_1_bss_458;
static Vec lbl_1_bss_464;
static Vec lbl_1_bss_470;
static Vec lbl_1_bss_47C;
static OMOBJMAN *lbl_1_bss_488;
static M573ListNode lbl_1_bss_48C;

// TODO(shared header): game/gamework.h GWMgCoinBonusGet returns s16; original behaves as s32
static inline s32 M573BonusGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

static inline float M573Dist(float x1, float z1, float x2, float z2)
{
    float dx = x1 - x2;
    float dz = z1 - z2;
    float d;

    d = sqrtf((dx * dx) + (dz * dz));
    return d;
}

void fn_1_3300(void)
{
    lbl_1_bss_48C.prev = NULL;
    lbl_1_bss_48C.next = NULL;
}

void fn_1_3324(u16 key, s16 val)
{
    M573ListNode *node;
    M573ListNode *list;
    M573ListNode *oldHead;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573ListNode), 0x10000000);
    node->key = key;
    node->val = val;
    list = &lbl_1_bss_48C;
    oldHead = list->next;
    list->next = node;
    if (NULL != oldHead) {
        oldHead->prev = node;
    }
    node->prev = list;
    node->next = oldHead;
}

s16 fn_1_33AC(s16 key)
{
    M573ListNode *node;
    M573ListNode *prev;
    M573ListNode *next;
    s16 val;

    node = lbl_1_bss_48C.next;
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

void fn_1_3450(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_284[i].dataNum = 0;
        lbl_1_bss_284[i].model = -1;
    }
}

s16 fn_1_34A8(u32 dataNum)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_284[i].dataNum) {
            return Hu3DModelLink(lbl_1_bss_284[i].model);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_284[i].dataNum == 0) {
            lbl_1_bss_284[i].dataNum = dataNum;
            lbl_1_bss_284[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
            return lbl_1_bss_284[i].model;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
}

void fn_1_35BC(float t, Vec *a, Vec *b, Vec *out)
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

void fn_1_3718(Vec *pos, Vec *up, Vec *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_47C = *pos;
    lbl_1_bss_464 = *target;
}

s32 fn_1_37A4(float t, Vec *up)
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
    pos.x = lbl_1_bss_47C.x + (s1 * (lbl_1_bss_470.x - lbl_1_bss_47C.x));
    pos.y = lbl_1_bss_47C.y + (s1 * (lbl_1_bss_470.y - lbl_1_bss_47C.y));
    pos.z = lbl_1_bss_47C.z + (s1 * (lbl_1_bss_470.z - lbl_1_bss_47C.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = sin(M_PI * (90.0f * t2) / 180.0) * sin(M_PI * (90.0f * t2) / 180.0);
    target.x = lbl_1_bss_464.x + (s2 * (lbl_1_bss_458.x - lbl_1_bss_464.x));
    target.y = lbl_1_bss_464.y + (s2 * (lbl_1_bss_458.y - lbl_1_bss_464.y));
    target.z = lbl_1_bss_464.z + (s2 * (lbl_1_bss_458.z - lbl_1_bss_464.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_388 = 1;
    return 0;
}

s32 fn_1_3AD8(float t, Vec *up)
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
        pos.x = lbl_1_bss_428[i].x + (s1 * (lbl_1_bss_3F8[i].x - lbl_1_bss_428[i].x));
        pos.y = lbl_1_bss_428[i].y + (s1 * (lbl_1_bss_3F8[i].y - lbl_1_bss_428[i].y));
        pos.z = lbl_1_bss_428[i].z + (s1 * (lbl_1_bss_3F8[i].z - lbl_1_bss_428[i].z));
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        s2 = sin(M_PI * (90.0f * t2) / 180.0) * sin(M_PI * (90.0f * t2) / 180.0);
        target.x = lbl_1_bss_3C8[i].x + (s2 * (lbl_1_bss_398[i].x - lbl_1_bss_3C8[i].x));
        target.y = lbl_1_bss_3C8[i].y + (s2 * (lbl_1_bss_398[i].y - lbl_1_bss_3C8[i].y));
        target.z = lbl_1_bss_3C8[i].z + (s2 * (lbl_1_bss_398[i].z - lbl_1_bss_3C8[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_388 = 1;
    return 0;
}

float fn_1_3EBC(float cur, float target, float rate)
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

void fn_1_3FC0(s32 speed)
{
    if (lbl_1_bss_38C[0] >= 0) {
        if (speed < 0) {
            speed = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_38C[0], speed);
    }
    lbl_1_bss_38C[0] = -1;
}

void fn_1_402C(s16 model, char *name, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(model, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

s32 fn_1_4084(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

s32 fn_1_40C0(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

s32 fn_1_4120(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = (float)min + ((screen.x / 576.0f) * (float)(max - min));
    return ret;
}

s32 fn_1_41E4(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = (float)min + ((screen.y / 480.0f) * (float)(max - min));
    return ret;
}

void fn_1_42A8(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M573Boss *boss;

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
        Hu3DMotionShiftSet(boss->model, lbl_1_bss_254[motNo], 0.0f, shift, attr);
        if (motNo == 14) {
            HuAudJinglePlay(0x7A);
        }
        if (motNo == 13) {
            HuAudJinglePlay(0x79);
        }
    }
}

void fn_1_43B0(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M573Boss *boss;

    boss = obj->data;
    boss->motion = motNo;
    Hu3DMotionShiftSet(boss->model, lbl_1_bss_254[motNo], 0.0f, shift, attr);
}

void fn_1_442C(OMOBJ *obj, s32 motNo)
{
    M573Boss *boss;

    boss = obj->data;
    boss->motion = motNo;
    Hu3DMotionSet(boss->model, lbl_1_bss_254[motNo]);
}

void fn_1_448C(OMOBJ *obj)
{
    M573Boss *boss;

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

void fn_1_4614(OMOBJ *obj)
{
    M573Boss *boss;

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

void fn_1_4794(OMOBJ *obj)
{
    M573Boss *boss;
    float ang;

    boss = obj->data;
    switch (boss->state) {
        case 1:
            fn_1_42A8(obj, 2, 8.0f, 0);
            break;
        case 2:
            if (boss->timer == 0) {
                fn_1_42A8(obj, 3, 8.0f, 0);
                HuAudFXPlay(0x969);
            }
            else if (boss->timer > 5) {
                if (boss->timer > 30) {
                    boss->state = 0;
                    fn_1_42A8(obj, 0, 8.0f, 0x40000001);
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
            fn_1_4614(obj);
            fn_1_448C(obj);
            fn_1_42A8(obj, (boss->counter % 3) + 5, 0.0f, 0x40000002);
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
                fn_1_4614(obj);
                fn_1_448C(obj);
                fn_1_42A8(obj, (boss->counter % 3) + 5, 0.0f, 0x40000002);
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
                if (fn_1_6FE4() == 0) {
                    fn_1_42A8(obj, 14, 8.0f, 0);
                }
                else {
                    fn_1_42A8(obj, 13, 8.0f, 0);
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
            fn_1_42A8(obj, 1, 8.0f, 0x40000001);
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
                fn_1_42A8(obj, 0, 8.0f, 0x40000001);
            }
            else {
                fn_1_42A8(obj, 3, 8.0f, 0);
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
            fn_1_42A8(obj, 1, 8.0f, 0x40000001);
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
            fn_1_42A8(obj, 8, 8.0f, 0x40000001);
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
            fn_1_42A8(obj, 10, 8.0f, 0x40000001);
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
                boss->rot.y = fn_1_3EBC(boss->rot.y, 0.0f, 0.5f);
                boss->timer++;
            }
            break;
        case 18:
            fn_1_42A8(obj, 8, 8.0f, 0x40000001);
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
            fn_1_42A8(obj, 9, 8.0f, 0x40000001);
            if (boss->timer > 120) {
                boss->state = 0;
                boss->timer = 0;
            }
            else {
                boss->rot.y = fn_1_3EBC(boss->rot.y, 0.0f, 0.5f);
                boss->timer++;
            }
            break;
        case 21:
            if ((float)boss->timer > 60.0f) {
                boss->state = 22;
                fn_1_42A8(obj, 4, 8.0f, 0);
                boss->timer = 0;
            }
            else {
                fn_1_42A8(obj, 3, 8.0f, 0);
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
                fn_1_42A8(obj, 9, 8.0f, 0x40000001);
            }
            boss->rot.y = fn_1_3EBC(boss->rot.y, 0.0f, 0.5f);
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
            fn_1_43B0(obj, 1, 8.0f, 0x40000001);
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
                    fn_1_42A8(obj, 11, 8.0f, 0);
                    Hu3DModelHookSet(boss->model, "a-itemhook-l", boss->effectItem);
                    Hu3DModelAttrReset(boss->effectItem, 1);
                    Hu3DModelAttrReset(boss->effectItem, 0x40000002);
                }
                else {
                    fn_1_42A8(obj, 12, 8.0f, 0);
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
                    fn_1_43B0(obj, 0, 0.0f, 0);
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
                fn_1_43B0(obj, 1, 8.0f, 0);
                Hu3DModelHookObjReset(boss->model, "a-itemhook-l");
                Hu3DModelAttrSet(boss->effectItem, 1);
            }
            else {
                boss->timer++;
            }
            if (boss->effectNo == 0 && boss->timer == 52) {
                HuAudFXPlayPan(0x96A, 0x20);
            }
            break;
    }
    Hu3DModelPosSet(boss->model, boss->pos.x, boss->pos.y, boss->pos.z);
    Hu3DModelRotSet(boss->model, boss->rot.x, boss->rot.y, boss->rot.z);
}

// NONMATCHING: minor codegen difference, cause not found
void fn_1_6BDC(OMOBJ *obj)
{
    M573Boss *boss;
    s32 i;
    s32 j;

    boss = obj->data;
    boss->model = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0007, 0x10000000, HEAP_MODEL));
    if (obj->work[0] == 0) {
        boss->model2 = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0017, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(boss->model2, 1);
        Hu3DModelPosSet(boss->model2, 0.0f, 1050.0f, 300.0f);
        Hu3DModelRotSet(boss->model2, 0.0f, 180.0f, 0.0f);
        Hu3DMotionClusterSpeedSet(boss->model2, 0, 1.0f);
        Hu3DModelClusterAttrSet(boss->model2, 0, -0x3FFFFFFF);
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
    for (j = 0; j < 15; j++) {
        lbl_1_bss_254[j] = Hu3DJointMotion(boss->model, HuDataSelHeapReadNum(lbl_1_data_34[j], 0x10000000, HEAP_MODEL));
    }
    boss->motion = 0;
    Hu3DMotionSet(boss->model, lbl_1_bss_254[0]);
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
    obj->objFunc = fn_1_4794;
}

s32 fn_1_6FE4(void)
{
    s32 total;
    s32 i;

    total = 0;
    for (i = 0; i < 4; i++) {
        total += lbl_1_bss_230[i];
    }
    return total;
}

void fn_1_7034(OMOBJ *obj)
{
    s32 i;

    if (MgSeqModeGet() >= 5) {
        for (i = 0; i < 4; i++) {
            MgScoreWinDispSet(lbl_1_bss_1E8[i], 1);
            espDispOn(lbl_1_bss_1E0[i]);
            espDispOn(lbl_1_bss_1D8[i]);
            espDispOn(lbl_1_bss_1D0[i]);
            MgScoreDispOn(lbl_1_bss_1C0[i]);
            if (lbl_1_bss_230[i] > 99) {
                MgScoreValueSet(lbl_1_bss_1C0[i], 99);
            }
            else {
                MgScoreValueSet(lbl_1_bss_1C0[i], lbl_1_bss_230[i]);
            }
            if (lbl_1_bss_210[i] != 0) {
                if (lbl_1_bss_220[i] > 12) {
                    lbl_1_bss_210[i] = 0;
                    lbl_1_bss_220[i] = 0;
                    lbl_1_bss_1F0[i] = 1.0f;
                    MgScoreDigitScaleSet(lbl_1_bss_1C0[i], lbl_1_bss_1F0[i], lbl_1_bss_1F0[i]);
                }
                else {
                    if (lbl_1_bss_220[i] < 4) {
                        if ((lbl_1_bss_1F0[i] += 0.2f) >= 1.8f) {
                            lbl_1_bss_1F0[i] = 1.8f;
                        }
                    }
                    else {
                        if ((lbl_1_bss_1F0[i] -= 0.1f) <= 1.0f) {
                            lbl_1_bss_1F0[i] = 1.0f;
                        }
                    }
                    lbl_1_bss_220[i]++;
                    MgScoreDigitScaleSet(lbl_1_bss_1C0[i], lbl_1_bss_1F0[i], lbl_1_bss_1F0[i]);
                }
            }
        }
    }
}

void fn_1_7364(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_1E8[i] = MgScoreWinCreate(0x70, 0x28);
        MgScoreWinTPLvlSet(lbl_1_bss_1E8[i], 0.85f);
        MgScoreWinPosSet(lbl_1_bss_1E8[i], lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        MgScoreWinDispSet(lbl_1_bss_1E8[i], 0);
        lbl_1_bss_1E0[i] = espEntry(lbl_1_data_0[lbl_1_bss_244[i]], 0x63, 0);
        espDispOff(lbl_1_bss_1E0[i]);
        espDrawNoSet(lbl_1_bss_1E0[i], 0);
        espPosSet(lbl_1_bss_1E0[i], lbl_1_data_7C[i][0] - 38.0f, lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_1E0[i], 1);
        if (lbl_1_bss_240 == 0) {
            lbl_1_bss_1D8[i] = espEntry(0x7E001E, 0x63, 0);
        }
        else if (lbl_1_bss_240 == 1) {
            lbl_1_bss_1D8[i] = espEntry(0x7F0014, 0x63, 0);
        }
        else {
            lbl_1_bss_1D8[i] = espEntry(0x800006, 0x63, 0);
        }
        espDispOff(lbl_1_bss_1D8[i]);
        espDrawNoSet(lbl_1_bss_1D8[i], 0);
        espPosSet(lbl_1_bss_1D8[i], lbl_1_data_7C[i][0] - 15.0f, lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_1D8[i], 1);
        lbl_1_bss_1D0[i] = espEntry(0x960030, 0x63, 0xF);
        espDispOff(lbl_1_bss_1D0[i]);
        espDrawNoSet(lbl_1_bss_1D0[i], 0);
        espPosSet(lbl_1_bss_1D0[i], 4.0f + lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        espAttrSet(lbl_1_bss_1D0[i], 1);
        lbl_1_bss_1C0[i] = MgScoreCreate(0x960031, -1, 1);
        MgScoreValueSet(lbl_1_bss_1C0[i], 0);
        MgScorePosSet(lbl_1_bss_1C0[i], 22.0f + lbl_1_data_7C[i][0], lbl_1_data_7C[i][1]);
        MgScoreMaxDigitSet(lbl_1_bss_1C0[i], 2);
        MgScoreDispOff(lbl_1_bss_1C0[i]);
        MgScorePriSet(lbl_1_bss_1C0[i], 0x63);
        lbl_1_bss_210[i] = 0;
        lbl_1_bss_220[i] = 0;
        lbl_1_bss_200[i] = 0;
        lbl_1_bss_1F0[i] = 1.0f;
    }
    obj->objFunc = fn_1_7034;
}

void fn_1_7898(OMOBJ *obj)
{
    if (lbl_1_bss_274 != 0) {
        MgActorExec();
    }
}

void fn_1_78CC(void)
{
    lbl_1_bss_274 = 1;
    lbl_1_bss_278 = omAddObjEx(lbl_1_bss_488, 100, 0, 0, -1, fn_1_7898);
}

void fn_1_792C(s32 flag)
{
    lbl_1_bss_274 = flag;
}

void fn_1_793C(s32 p0, s32 p1, s32 p2, s32 p3, s32 type)
{
    lbl_1_bss_244[0] = p0;
    lbl_1_bss_244[1] = p1;
    lbl_1_bss_244[2] = p2;
    lbl_1_bss_244[3] = p3;
    lbl_1_bss_240 = type;
    omAddObjEx(lbl_1_bss_488, 0x65, 0, 0, -1, fn_1_7364);
}

void fn_1_79E4(s32 playerNo, s32 score)
{
    lbl_1_bss_230[playerNo] = score;
}

void fn_1_79FC(s32 type)
{
    s32 i;

    if (type == 0) {
        lbl_1_bss_16C = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E001A, 0x10000000, HEAP_MODEL));
    }
    else if (type == 1) {
        lbl_1_bss_16C = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0011, 0x10000000, HEAP_MODEL));
    }
    else {
        lbl_1_bss_16C = Hu3DModelCreate(HuDataSelHeapReadNum(0x800003, 0x10000000, HEAP_MODEL));
    }
    Hu3DModelAttrSet(lbl_1_bss_16C, 1);
    for (i = 0; i < 20; i++) {
        lbl_1_bss_170[i] = NULL;
    }
}

void fn_1_7AF0(OMOBJ *obj)
{
    void *data;
    s32 i;

    data = obj->data;
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelKill(obj->mdlId[0]);
    lbl_1_bss_168--;
    for (i = 0; i < 20; i++) {
        if (obj == lbl_1_bss_170[i]) {
            lbl_1_bss_170[i] = NULL;
            break;
        }
    }
    omDelObjEx(lbl_1_bss_488, obj);
}

// NONMATCHING: minor codegen difference, cause not found
void fn_1_7BC0(OMOBJ *obj)
{
    M573Coin *coin;
#ifdef TARGET_PC
    M573Coin lastCoin;
#endif
    void *data;
    s32 i;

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
        coin->rot.y = coin->rot.y + 10.0f;
        coin->timer++;
        if ((float)coin->timer > 30.0f) {
            coin->pos.y = coin->target.y;
            coin->pos.y = coin->target.y;
            coin->pos.y = coin->target.y;
            data = obj->data;
            Hu3DModelAttrSet(obj->mdlId[0], 1);
            Hu3DModelKill(obj->mdlId[0]);
            lbl_1_bss_168--;
            for (i = 0; i < 20; i++) {
                if (obj == lbl_1_bss_170[i]) {
                    lbl_1_bss_170[i] = NULL;
                    break;
                }
            }
#ifdef TARGET_PC /* the block is free after this and read to the end of the function */
            lastCoin = *coin;
            coin = &lastCoin;
#endif
            omDelObjEx(lbl_1_bss_488, obj);
            lbl_1_bss_230[coin->playerNo]++;
            lbl_1_bss_210[coin->playerNo] = 1;
            HuAudFXPlay(0x96D);
        }
        break;
    }
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    omSetRot(obj, coin->rot.x, coin->rot.y, coin->rot.z);
}

void fn_1_7EB4(OMOBJ *obj)
{
    M573Coin *coin;
    s32 i;

    coin = obj->data;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_16C);
    omSetTra(obj, coin->pos.x, coin->pos.y, coin->pos.z);
    omSetRot(obj, coin->rot.x, coin->rot.y, coin->rot.z);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 20; i++) {
        if (NULL == lbl_1_bss_170[i]) {
            lbl_1_bss_170[i] = obj;
            break;
        }
    }
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    obj->objFunc = fn_1_7BC0;
}

void fn_1_7FC4(Vec *pos, s32 playerNo)
{
    OMOBJ *obj;
    M573Coin *coin;

    lbl_1_bss_168++;
    obj = omAddObjEx(lbl_1_bss_488, 0x66, 1, 0, -1, fn_1_7EB4);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573Coin), 0x10000000);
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

void fn_1_8114(OMOBJ *obj)
{
    M573Pop *pop;
#ifdef TARGET_PC
    M573Pop last;
#endif
    M573Coin *coin;
    OMOBJ *coinObj;
    s32 playerNo;

    pop = obj->data;
    if (pop->timer % 15 == 0) {
        playerNo = pop->playerNo;
        lbl_1_bss_168++;
        coinObj = omAddObjEx(lbl_1_bss_488, 0x66, 1, 0, -1, fn_1_7EB4);
        coinObj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573Coin), 0x10000000);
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
        pop->count--;
        if (pop->count <= 0) {
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
            last = *pop;
            pop = &last;
#endif
            omDelObjEx(lbl_1_bss_488, obj);
        }
    }
    pop->timer++;
}

void fn_1_82C0(Vec *pos, s32 playerNo, s32 count)
{
    OMOBJ *obj;
    M573Pop *pop;

    obj = omAddObjEx(lbl_1_bss_488, 0x66, 0, 0, -1, fn_1_8114);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573Pop), 0x10000000);
    pop = obj->data;
    pop->pos.x = pos->x;
    pop->pos.y = pos->y;
    pop->pos.z = pos->z;
    pop->playerNo = playerNo;
    pop->count = count;
    pop->timer = 0;
}

s32 fn_1_8374(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_170[i] != NULL) {
            return 1;
        }
    }
    return 1;
}

void fn_1_83C8(void)
{
    lbl_1_bss_164 = -1;
}

void fn_1_83DC(void)
{
    lbl_1_bss_164 = HuAudSStreamPlay(0x3D);
}

void fn_1_840C(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_164, 100);
}

s32 fn_1_843C(Vec *a, Vec *b, float r1, float r2)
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

s32 fn_1_8634(Vec *a, Vec *b, float r1, float r2)
{
    if ((((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z))) < ((r1 + r2) * (r1 + r2))) {
        return 1;
    }
    return 0;
}

float fn_1_8694(float x1, float z1, float x2, float z2)
{
    float dx = x1 - x2;
    float dz = z1 - z2;
    float d;

    d = sqrtf((dx * dx) + (dz * dz));
    return d;
}

s32 fn_1_8804(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

s32 fn_1_8840(Vec *pos)
{
    Vec screen;

    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 32.0f + (64.0f * (screen.x / 576.0f));
    return ret;
}

s32 fn_1_88BC(Vec *pos)
{
    Vec screen;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &screen);
    ret = 96.0f + (31.0f * (screen.y / 480.0f));
    return ret;
}

static u32 lbl_1_data_1A4[7] = { 0x8C0000, 0x8C0006, 0x8C0031, 0x8C0001, 0x8C0002, 0x8C0069, 0x8C0018 };
static OMCAMERAVIEW lbl_1_data_1C0 = { { 0.0f, 221.5f, -500.0f }, { 4.4f, 0.0f, 0.0f }, 526.0f };
static OMCAMERAVIEW lbl_1_data_1DC = { { 0.0f, 183.4f, 86.1f }, { -52.3f, 0.0f, 0.0f }, 2223.0f };
static OMCAMERAVIEW lbl_1_data_1F8 = { { 0.0f, 221.5f, -500.0f }, { 4.4f, 0.0f, 0.0f }, 1200.0f };
static Vec lbl_1_data_214[4] = {
    { -75.0f, 0.0f, -75.0f },
    { 75.0f, 0.0f, -75.0f },
    { -75.0f, 0.0f, 75.0f },
    { 75.0f, 0.0f, 75.0f },
};
static Vec lbl_1_data_244[5] = {
    { -240.0f, 0.0f, -450.0f },
    { -80.36f, 0.0f, -450.0f },
    { 80.36f, 0.0f, -450.0f },
    { 240.66f, 0.0f, -450.0f },
    { 0.0f, 100.0f, -800.0f },
};
static Vec lbl_1_data_280 = { -100.0f, 8000.0f, 0.0f };
static Vec lbl_1_data_28C = { 0.0f, 1.0f, 0.0f };
static Vec lbl_1_data_298 = { 0.0f, 0.0f, 0.0f };
static MGSEQ_PARAM lbl_1_data_2A4 = {
    10,
    0,
    fn_1_1A14,
    fn_1_1B78,
    NULL,
    fn_1_1C3C,
    fn_1_1CA4,
    fn_1_1DC4,
    fn_1_20B4,
    NULL,
    NULL,
};
static Vec lbl_1_data_2CC[81] = {
    { -480.0f, 0.0f, -480.0f },
    { -360.0f, 0.0f, -480.0f },
    { -240.0f, 0.0f, -480.0f },
    { -120.0f, 0.0f, -480.0f },
    { 0.0f, 0.0f, -480.0f },
    { 120.0f, 0.0f, -480.0f },
    { 240.0f, 0.0f, -480.0f },
    { 360.0f, 0.0f, -480.0f },
    { 480.0f, 0.0f, -480.0f },
    { -480.0f, 0.0f, -360.0f },
    { -360.0f, 0.0f, -360.0f },
    { -240.0f, 0.0f, -360.0f },
    { -120.0f, 0.0f, -360.0f },
    { 0.0f, 0.0f, -360.0f },
    { 120.0f, 0.0f, -360.0f },
    { 240.0f, 0.0f, -360.0f },
    { 360.0f, 0.0f, -360.0f },
    { 480.0f, 0.0f, -360.0f },
    { -480.0f, 0.0f, -240.0f },
    { -360.0f, 0.0f, -240.0f },
    { -240.0f, 0.0f, -240.0f },
    { -120.0f, 0.0f, -240.0f },
    { 0.0f, 0.0f, -240.0f },
    { 120.0f, 0.0f, -240.0f },
    { 240.0f, 0.0f, -240.0f },
    { 360.0f, 0.0f, -240.0f },
    { 480.0f, 0.0f, -240.0f },
    { -480.0f, 0.0f, -120.0f },
    { -360.0f, 0.0f, -120.0f },
    { -240.0f, 0.0f, -120.0f },
    { -120.0f, 0.0f, -120.0f },
    { 0.0f, 0.0f, -120.0f },
    { 120.0f, 0.0f, -120.0f },
    { 240.0f, 0.0f, -120.0f },
    { 360.0f, 0.0f, -120.0f },
    { 480.0f, 0.0f, -120.0f },
    { -480.0f, 0.0f, 0.0f },
    { -360.0f, 0.0f, 0.0f },
    { -240.0f, 0.0f, 0.0f },
    { -120.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 120.0f, 0.0f, 0.0f },
    { 240.0f, 0.0f, 0.0f },
    { 360.0f, 0.0f, 0.0f },
    { 480.0f, 0.0f, 0.0f },
    { -480.0f, 0.0f, 120.0f },
    { -360.0f, 0.0f, 120.0f },
    { -240.0f, 0.0f, 120.0f },
    { -120.0f, 0.0f, 120.0f },
    { 0.0f, 0.0f, 120.0f },
    { 120.0f, 0.0f, 120.0f },
    { 240.0f, 0.0f, 120.0f },
    { 360.0f, 0.0f, 120.0f },
    { 480.0f, 0.0f, 120.0f },
    { -480.0f, 0.0f, 240.0f },
    { -360.0f, 0.0f, 240.0f },
    { -240.0f, 0.0f, 240.0f },
    { -120.0f, 0.0f, 240.0f },
    { 0.0f, 0.0f, 240.0f },
    { 120.0f, 0.0f, 240.0f },
    { 240.0f, 0.0f, 240.0f },
    { 360.0f, 0.0f, 240.0f },
    { 480.0f, 0.0f, 240.0f },
    { -480.0f, 0.0f, 360.0f },
    { -360.0f, 0.0f, 360.0f },
    { -240.0f, 0.0f, 360.0f },
    { -120.0f, 0.0f, 360.0f },
    { 0.0f, 0.0f, 360.0f },
    { 120.0f, 0.0f, 360.0f },
    { 240.0f, 0.0f, 360.0f },
    { 360.0f, 0.0f, 360.0f },
    { 480.0f, 0.0f, 360.0f },
    { -480.0f, 0.0f, 480.0f },
    { -360.0f, 0.0f, 480.0f },
    { -240.0f, 0.0f, 480.0f },
    { -120.0f, 0.0f, 480.0f },
    { 0.0f, 0.0f, 480.0f },
    { 120.0f, 0.0f, 480.0f },
    { 240.0f, 0.0f, 480.0f },
    { 360.0f, 0.0f, 480.0f },
    { 480.0f, 0.0f, 480.0f },
};
static s32 lbl_1_data_698[3][81] = {
    {
        1, 1, 0, -1, 1, -1, -1, 5, 1,
        -1, -1, 1, -1, 0, 1, 1, 0, -1,
        1, 0, 0, 1, 1, -1, -1, 0, 1,
        -1, 1, -1, 0, 0, 0, -1, 1, -1,
        5, 1, 0, 0, 0, 0, -1, 1, 5,
        -1, -1, 1, 0, 0, 0, 1, 0, -1,
        -1, 1, 1, 0, -1, 0, 1, 0, 1,
        5, 0, -1, 1, 1, 1, -1, 1, -1,
        -1, 1, 1, -1, 1, -1, 1, 0, 1,
    },
    {
        -1, 5, -1, -1, 1, 1, -1, 5, -1,
        1, 0, 1, 0, 1, 0, -1, 0, 1,
        -1, 1, -1, 1, -1, 1, 1, 0, 0,
        -1, 0, 1, 0, 0, 0, 1, -1, -1,
        1, 1, -1, 0, 0, 0, 0, 1, 1,
        0, -1, 1, 0, 0, 0, -1, 0, 1,
        1, 1, 0, 1, 0, -1, -1, 1, -1,
        -1, 1, -1, 1, 0, 1, 5, 1, 1,
        -1, 1, -1, 5, -1, 1, -1, 1, -1,
    },
    {
        -1, -1, 1, 1, 1, -1, -1, 1, 1,
        5, 0, 1, -1, 0, 1, 1, 0, -1,
        0, -1, -1, 1, 0, 1, -1, 1, 5,
        1, 1, 0, 0, 0, 0, 1, -1, 1,
        -1, 0, -1, 0, 0, 0, 0, 1, 0,
        -1, 1, 1, 0, 0, 0, -1, 1, -1,
        1, 1, -1, -1, 1, 1, 0, 0, 5,
        -1, 0, 1, 1, 1, -1, -1, 1, 1,
        -1, 5, -1, -1, 0, 1, 0, 1, -1,
    },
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

void ObjectSetup(void)
{
    OMOBJ *obj;
    s32 i;
    s32 j;

    OSReport("******* M573 ObjectSetup *********\n");
    lbl_1_bss_488 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_488);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSet(&lbl_1_data_1C0);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_488, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_14->work[0] = 2;
    lbl_1_bss_160 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_160, &lbl_1_data_E4, &lbl_1_data_F0);
    Hu3DGLightStaticSet(lbl_1_bss_160, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_160);
    Hu3DGLightColorSet(lbl_1_bss_160, lbl_1_data_FC.r, lbl_1_data_FC.g, lbl_1_data_FC.b, lbl_1_data_FC.a);
    Hu3DShadowCreate(10.0f, 10.0f, 10000.0f);
    Hu3DShadowColSet(0x10, 0x10, 0x10);
    Hu3DShadowPosSet(&lbl_1_data_280, &lbl_1_data_28C, &lbl_1_data_298);
    Hu3DShadowTPLvlSet(0.6f);
    omMakeGroupEx(lbl_1_bss_488, 0, 4);
    lbl_1_bss_15C = omGetGroupMemberListEx(lbl_1_bss_488, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_488, 100, 1, 7, 0, fn_1_5C8);
        lbl_1_bss_15C[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573Player), 0x10000000);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_488, 2, 1);
    lbl_1_bss_280 = omGetGroupMemberListEx(lbl_1_bss_488, 2);
    obj = omAddObjEx(lbl_1_bss_488, 0x67, 0, 0, 2, fn_1_6BDC);
    *lbl_1_bss_280 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573Boss), 0x10000000);
    obj->work[0] = 2;
    lbl_1_bss_C = 0;
    omMakeGroupEx(lbl_1_bss_488, 1, 81);
    lbl_1_bss_8 = Hu3DModelCreate(HuDataSelHeapReadNum(0x800003, 0x10000000, HEAP_MODEL));
    lbl_1_bss_6 = Hu3DModelCreate(HuDataSelHeapReadNum(0x800004, 0x10000000, HEAP_MODEL));
    lbl_1_bss_4 = Hu3DModelCreate(HuDataSelHeapReadNum(0x800005, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8, 1);
    Hu3DModelAttrSet(lbl_1_bss_6, 1);
    Hu3DModelAttrSet(lbl_1_bss_4, 1);
    lbl_1_bss_16C = Hu3DModelCreate(HuDataSelHeapReadNum(0x800003, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_16C, 1);
    for (j = 0; j < 20; j++) {
        lbl_1_bss_170[j] = NULL;
    }
    lbl_1_bss_164 = -1;
    fn_1_25B4();
    MgSeqCreatePrio(&lbl_1_data_2A4, 1000);
}

// NONMATCHING: original struct-copies lbl_1_data_214[no] through f29..f31 (register allocation differs)
void fn_1_5C8(OMOBJ *obj)
{
    M573Player *player;
    s32 i;

    player = obj->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->score = 0;
    player->stickX = player->stickY = 0.0f;
    player->state = 0;
    player->timer = 0;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    for (i = 0; i < 7; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_1A4[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    player->motion = 0;
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelShadowSet(obj->mdlId[0]);
    player->dif = GwPlayerConf[player->no].dif;
    player->aiState = 0;
    player->aiTimer2 = 0;
    player->aiTimer = 0;
    switch (player->dif) {
        case 0:
            player->aiWait = fn_1_4084(60, 80);
            break;
        case 1:
            player->aiWait = fn_1_4084(30, 45);
            break;
        case 2:
            player->aiWait = fn_1_4084(10, 25);
            break;
        case 3:
            player->aiWait = fn_1_4084(1, 5);
            break;
    }
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
    player->pos.x = lbl_1_data_214[player->no].x;
    player->pos.y = lbl_1_data_214[player->no].y;
    player->pos.z = lbl_1_data_214[player->no].z;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_8BC;
}

// NONMATCHING: pan/vol inline results go through s16 stack temps in original; oldPos copy is struct assignment
void fn_1_8BC(OMOBJ *obj)
{
    M573Player *player;
    s32 idx;

    player = obj->data;
    if (GwPlayerConf[player->no].type != 0) {
        fn_1_DAC(obj);
    }
    else {
        player->stickX = HuPadStkX[player->padNo];
        player->stickY = HuPadStkY[player->padNo];
    }
    switch (player->state) {
        case 0:
            if (MgSeqModeGet() == 5) {
                player->oldPos = player->pos;
                fn_1_12B8(player, obj);
                idx = fn_1_2DA0(&player->pos, 50.0f);
                if (idx != -1) {
                    if (fn_1_2814(idx, player->no) == -1) {
                        fn_1_2260(lbl_1_bss_15C[player->no], 5, 8.0f, 0);
                        player->state = 1;
                        omVibrate(player->padNo, 15, 12, 0);
                        HuAudFXPlayVolPan(0x97A, fn_1_88BC(&player->pos), fn_1_8840(&player->pos));
                    }
                    else {
                        HuAudFXPlayVolPan(0x96C, fn_1_88BC(&player->pos), fn_1_8840(&player->pos));
                    }
                }
            }
            break;
        case 1:
            player->stickX = player->stickY = 0.0f;
            if (player->timer > 63) {
                player->timer = 0;
                player->state = 2;
                CharMotionUpdateSet(player->charNo, 0x8C0018, 0);
                fn_1_2260(lbl_1_bss_15C[player->no], 6, 8.0f, 0);
                Hu3DModelAttrReset(obj->mdlId[0], 1);
            }
            else {
                player->timer++;
            }
            break;
        case 2:
            player->stickX = player->stickY = 0.0f;
            if (player->timer > 38) {
                player->timer = 0;
                player->state = 0;
                fn_1_2260(lbl_1_bss_15C[player->no], 0, 8.0f, 0x40000001);
            }
            else {
                player->timer++;
            }
            break;
    }
    CharModelVoicePanSet(player->charNo, fn_1_8840(&player->pos));
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_DAC(OMOBJ *obj)
{
    M573Player *player;

    player = obj->data;
    switch (player->aiState) {
        case 0:
            if (fn_1_1028(&player->pos, &player->target) != 0) {
                player->aiState = 1;
                return;
            }
            player->aiState = 2;
            player->stickX = player->stickY = 0.0f;
            return;
        case 1:
            player->aiTimer2++;
            if (player->aiTimer2 > 120) {
                player->aiTimer2 = 0;
                player->aiState = 0;
                return;
            }
            if (fn_1_EE4(obj) != 0) {
                player->aiState = 2;
                player->stickX = player->stickY = 0.0f;
            }
            break;
        case 2:
            player->stickX = player->stickY = 0.0f;
            player->aiTimer++;
            if (player->aiTimer > player->aiWait) {
                player->aiState = 0;
                player->aiTimer = 0;
            }
            break;
    }
}

s32 fn_1_EE4(OMOBJ *obj)
{
    float limit = 25.001f;
    M573Player *player;
    Vec dir;
    Vec stick;

    player = obj->data;
    PSVECSubtract(&player->target, &player->pos, &dir);
    dir.y = 0.0f;
    if (PSVECSquareMag(&dir) < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    stick.x = dir.x;
    stick.y = dir.z;
    player->stickX = (s8)(56.0f * stick.x);
    player->stickY = (s8)(56.0f * -stick.y);
    return 0;
}

s32 fn_1_1028(Vec *pos, Vec *out)
{
    float bestDist;
    float dist;
    Vec found;
    M573Item *item;
    s32 i;

    bestDist = 1000000.0f;
    for (i = 0; i < 81; i++) {
        if (lbl_1_bss_18[i] != NULL) {
            item = lbl_1_bss_18[i]->data;
            if (item->type != -1) {
                dist = M573Dist(pos->x, pos->z, item->pos.x, item->pos.z);
                if (bestDist > dist) {
                    found.x = item->pos.x;
                    found.y = item->pos.y;
                    found.z = item->pos.z;
                    bestDist = dist;
                }
            }
        }
    }
    if (bestDist != 1000000.0f) {
        out->x = found.x;
        out->y = found.y;
        out->z = found.z;
        return 1;
    }
    return 0;
}

// NONMATCHING: original uses extra float temps (8 fp regs) and different constant load order in vel/rot math
void fn_1_12B8(M573Player *player, OMOBJ *obj)
{
    float dx;
    float diff;
    float newRot;
    float cur;
    float rot;
    float ang;
    s16 motion;
    s32 pad;

    if (player->stickX == 1.0f) {
        pad = 0;
    }
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->vel.x = player->stickX * 0.25f;
    player->vel.z = -player->stickY * 0.25f;
    motion = 0;
    dx = (player->vel.x * player->vel.x) + (player->vel.z * player->vel.z);
    player->speed = sqrtf(dx);
    if (0.0f < player->speed) {
        if (10.0f <= player->speed) {
            player->vel.x = player->vel.x / player->speed;
            player->vel.z = player->vel.z / player->speed;
            player->speed = 10.0f;
            player->vel.x = 10.0f * player->vel.x;
            player->vel.z = 10.0f * player->vel.z;
        }
        ang = (float)(180.0 * (atan2(player->vel.x, player->vel.z) / 3.141592653589793));
        cur = player->rot.y;
        diff = fmod(ang - cur, 360.0);
        if (0.0f > diff) {
            diff += 360.0f;
        }
        if (180.0f < diff) {
            diff -= 360.0f;
        }
        newRot = fmod(cur + (diff * 0.4f), 360.0);
        if (0.0f > newRot) {
            newRot += 360.0f;
        }
        rot = newRot;
        player->rot.y = rot;
        if (7.0f <= player->speed) {
            motion = 4;
        }
        else {
            motion = 3;
        }
    }
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_171C(&player->pos, 50.0f);
    fn_1_22F0(obj);
    fn_1_171C(&player->pos, 50.0f);
    player->prevPos.x = player->pos.x;
    player->prevPos.y = player->pos.y;
    player->prevPos.z = player->pos.z;
    if (player->motion != motion) {
        player->motion = motion;
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[player->motion], 0.0f, 8.0f, 0x40000001);
    }
}

s32 fn_1_171C(Vec *pos, float radius)
{
    float limit;
    s32 ret;

    ret = 0;
    limit = 575.0f - radius;
    if (limit < pos->x) {
        pos->x = limit;
    }
    if (limit < pos->z) {
        pos->z = limit;
    }
    if (-limit > pos->x) {
        pos->x = -limit;
    }
    if (-limit > pos->z) {
        pos->z = -limit;
    }
    if (limit == (0.0f > pos->x ? -pos->x : pos->x) || limit == (0.0f > pos->z ? -pos->z : pos->z)) {
        ret = 1;
    }
    return ret;
}

void fn_1_182C(Vec *a, Vec *b, float r1, float r2)
{
    float dx;
    float dz;
    float dist;

    dx = a->x - b->x;
    dz = a->z - b->z;
    dist = sqrtf((dx * dx) + (dz * dz));
    if ((r1 + r2) > dist) {
        if (dist == 0.0f) {
            dx = 0.0f;
            dz = -1.0f;
        }
        else {
            dx = dx / dist;
            dz = dz / dist;
        }
        a->x = b->x + (dx * (r1 + r2));
        a->z = b->z + (dz * (r1 + r2));
    }
}

// NONMATCHING: only bss_10[1] symbol name differs (original references an unnamed gap symbol); code identical
void fn_1_1A14(s16 mode, s16 frameNo)
{
    s32 chars[4];
    M573Player *player;
    s32 i;

    lbl_1_bss_10[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0000, 0x10000000, HEAP_MODEL));
    lbl_1_bss_10[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x7E0001, 0x10000000, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_10[0]);
    Hu3DModelAttrSet(lbl_1_bss_10[1], 0x40000001);
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_15C[i]->data;
        chars[i] = player->charNo;
    }
    fn_1_793C(chars[0], chars[1], chars[2], chars[3], 2);
    MgSeqModeNext();
    lbl_1_bss_164 = HuAudSStreamPlay(0x3D);
}

void fn_1_1B78(s16 mode, s16 frameNo)
{
    M573Boss *boss;
    s32 i;

    boss = (*lbl_1_bss_280)->data;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    boss->state = 1;
    for (i = 0; i < 150; i++) {
        HuPrcVSleep();
    }
    omCameraViewMoveSimple(&lbl_1_data_1DC, 90);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    boss->timer = 0;
    boss->unk28 = 1300.0f;
    boss->state = 2;
    MgSeqModeNext();
}

void fn_1_1C3C(s16 mode, s16 frameNo)
{
    M573Boss *boss;

    boss = (*lbl_1_bss_280)->data;
    if (MgSeqFrameNoGet() == 0) {
        boss->state = 24;
    }
    fn_1_22EC();
    if (lbl_1_bss_C == 0) {
        MgSeqModeNext();
    }
}

void fn_1_1CA4(s16 mode, s16 frameNo)
{
    M573Player *player;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_15C[i]->data;
            if (player->state == 0) {
                fn_1_2260(lbl_1_bss_15C[player->no], 0, 8.0f, 0x40000001);
            }
        }
        HuAudSStreamFadeOut(lbl_1_bss_164, 100);
    }
    if (MgSeqFrameNoGet() > 300) {
        if (fn_1_8374() != 0) {
            MgSeqModeNext();
        }
    }
}

// NONMATCHING: one extsh after inlined fn_1_8840 pan result not reproduced
void fn_1_1DC4(s16 mode, s16 frameNo)
{
    M573Boss *boss;
    M573Player *player;
    Vec pos;
    s32 i;

    boss = (*lbl_1_bss_280)->data;
    if (MgSeqFrameNoGet() == 30) {
        WipeCreate(2, 6, 30);
        WipeColorSet(0xFF, 0xFF, 0xFF);
        do {
            HuPrcVSleep();
        } while (WipeCheckEnd() != 0);
        omCameraViewSet(&lbl_1_data_1F8);
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_15C[i]->data;
            player->pos.x = lbl_1_data_244[i].x;
            player->pos.y = lbl_1_data_244[i].y;
            player->pos.z = lbl_1_data_244[i].z;
            player->rot.x = player->rot.y = player->rot.z = 0.0f;
            Hu3DModelAttrReset(lbl_1_bss_15C[player->no]->mdlId[0], 1);
            fn_1_2260(lbl_1_bss_15C[player->no], 0, 0.0f, 0x40000001);
            player->score = lbl_1_bss_230[player->no];
            CharModelVoicePanSet(player->charNo, fn_1_8840(&player->pos));
        }
        boss->state = 0;
        fn_1_42A8(*lbl_1_bss_280, 0, 0.0f, 0x40000001);
        Hu3DModelAttrReset(boss->model, 1);
        boss->pos.x = lbl_1_data_70.x;
        boss->pos.y = lbl_1_data_70.y;
        boss->pos.z = lbl_1_data_70.z;
        boss->rot.x = boss->rot.y = boss->rot.z = 0.0f;
        fn_1_28E8();
        WipeCreate(1, 5, 30);
        do {
            HuPrcVSleep();
        } while (WipeCheckEnd() != 0);
        MgSeqModeNext();
    }
}

void fn_1_20B4(s16 mode, s16 frameNo)
{
    M573Player *player;
    s32 i;
    M573Boss *boss;

    boss = (*lbl_1_bss_280)->data;
    if (MgSeqFrameNoGet() == 0) {
        boss->state = 6;
        boss->timer = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_15C[i]->data;
            if (player->score >= 1) {
                fn_1_2260(lbl_1_bss_15C[player->no], 1, 8.0f, 0);
            }
            else {
                fn_1_2260(lbl_1_bss_15C[player->no], 2, 8.0f, 0);
                if (lbl_1_bss_230[0] == 0 && lbl_1_bss_230[1] == 0 && lbl_1_bss_230[2] == 0 && lbl_1_bss_230[3] == 0) {
                    CharFXPlay(player->charNo, 0x200);
                }
            }
            GWMgCoinBonusSet(player->no, M573BonusGet(player->no) + player->score);
        }
    }
}

void fn_1_2260(OMOBJ *obj, s32 motNo, float shift, u32 attr)
{
    M573Player *player;

    player = obj->data;
    if (player->motion != motNo) {
        player->motion = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motion], 0.0f, shift, attr);
    }
}

void fn_1_22EC(void)
{
}

void fn_1_22F0(OMOBJ *obj)
{
    M573Player *player;
    M573Player *other;
    Vec diff;
    Vec dir;
    Vec posA;
    Vec posB;
    float len;
    float otherLen;
    float dist;
    float ratioA;
    s32 i;

    player = obj->data;
    PSVECSubtract(&player->pos, &player->oldPos, &diff);
    len = PSVECMag(&diff);
    if (len != 0.0f) {
        for (i = 0; i < 4; i++) {
            if (i != player->no) {
                other = lbl_1_bss_15C[i]->data;
                posA.x = player->pos.x;
                posA.y = player->pos.y;
                posA.z = player->pos.z;
                posA.y = 0.0f;
                posB.x = other->pos.x;
                posB.y = other->pos.y;
                posB.z = other->pos.z;
                posB.y = 0.0f;
                PSVECSubtract(&posA, &posB, &diff);
                dist = PSVECMag(&diff);
                if (!(dist >= 99.5f)) {
                    PSVECSubtract(&other->pos, &other->oldPos, &diff);
                    otherLen = PSVECMag(&diff);
                    PSVECSubtract(&posA, &posB, &dir);
                    PSVECNormalize(&dir, &dir);
                    dist = 100.0f - dist;
                    ratioA = ((0.6f * otherLen) + (0.4f * len)) / (len + otherLen);
                    player->pos.x = player->pos.x + (ratioA * (dist * dir.x));
                    player->pos.y = player->pos.y + (ratioA * (dist * dir.y));
                    player->pos.z = player->pos.z + (ratioA * (dist * dir.z));
                    ratioA = ((0.6f * len) + (0.4f * len)) / (len + otherLen);
                    other->pos.x = other->pos.x + (ratioA * (dist * -dir.x));
                    other->pos.y = other->pos.y + (ratioA * (dist * -dir.y));
                    other->pos.z = other->pos.z + (ratioA * (dist * -dir.z));
                    fn_1_22F0(lbl_1_bss_15C[i]);
                }
            }
        }
    }
}

void fn_1_25B4(void)
{
    s32 layout;
    s32 i;

    layout = frandmod(3);
    lbl_1_bss_0 = layout;
    for (i = 0; i < 81; i++) {
        if (lbl_1_data_698[layout][i] != 0) {
            fn_1_2690(lbl_1_data_2CC[i].x, lbl_1_data_2CC[i].y, lbl_1_data_2CC[i].z, lbl_1_data_698[layout][i], i);
        }
    }
}

void fn_1_2690(float x, float y, float z, s32 type, s32 idx)
{
    OMOBJ *obj;
    M573Item *item;

    if (lbl_1_bss_C <= 80) {
        obj = omAddObjEx(lbl_1_bss_488, 0x65, 1, 0, 1, fn_1_29CC);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M573Item), 0x10000000);
        obj->work[0] = type;
        item = obj->data;
        item->pos.x = x;
        item->pos.y = y;
        if (type == 1) {
            item->rot.x = -30.0f;
            item->pos.z = 30.0f + z;
        }
        else {
            item->rot.x = 0.0f;
            item->pos.z = z;
        }
        item->rot.y = 0.0f;
        item->rot.z = 0.0f;
        item->type = type;
        item->scale.x = item->scale.y = item->scale.z = 1.0f;
        item->taken = 0;
        item->timer = 0;
        item->idx = idx;
        if (item->type != -1) {
            lbl_1_bss_C++;
        }
    }
}

s32 fn_1_2814(s32 idx, s32 playerNo)
{
    M573Item *item;

    item = lbl_1_bss_18[idx]->data;
    item->taken = 1;
    item->playerNo = playerNo;
    return item->type;
}

void fn_1_2850(OMOBJ *obj)
{
    M573Item *item;

    item = obj->data;
    Hu3DModelKill(obj->mdlId[0]);
    if (item->type != -1) {
        lbl_1_bss_C--;
    }
    lbl_1_bss_18[item->idx] = NULL;
    omDelObjEx(lbl_1_bss_488, obj);
}

void fn_1_28E8(void)
{
    s32 i;
    OMOBJ *obj;
    M573Item *item;

    for (i = 0; i < 81; i++) {
        if (lbl_1_bss_18[i] != NULL) {
            obj = lbl_1_bss_18[i];
            item = obj->data;
            Hu3DModelKill(obj->mdlId[0]);
            if (item->type != -1) {
                lbl_1_bss_C--;
            }
            lbl_1_bss_18[item->idx] = NULL;
            omDelObjEx(lbl_1_bss_488, obj);
        }
    }
}

void fn_1_29CC(OMOBJ *obj)
{
    M573Item *item;

    item = obj->data;
    if (obj->work[0] == 1) {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_8);
    }
    else if (obj->work[0] == 5) {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_6);
    }
    else {
        obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_4);
    }
    Hu3DModelShadowSet(obj->mdlId[0]);
    omSetTra(obj, item->pos.x, item->pos.y, item->pos.z);
    omSetRot(obj, item->rot.x, item->rot.y, item->rot.z);
    omSetSca(obj, item->scale.x, item->scale.y, item->scale.z);
    lbl_1_bss_18[item->idx] = obj;
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    obj->objFunc = fn_1_2AE4;
}

void fn_1_2AE4(OMOBJ *obj)
{
    M573Item *item;
    M573Item *item2;
    M573Item *item3;
#ifdef TARGET_PC
    M573Item lastItem;
#endif

    item = obj->data;
    switch (item->taken) {
    case 0:
        break;
    case 1:
    {
        if (item->type == -1) {
            if (item->timer > 30) {
                item2 = obj->data;
                Hu3DModelKill(obj->mdlId[0]);
                if (item2->type != -1) {
                    lbl_1_bss_C--;
                }
                lbl_1_bss_18[item2->idx] = NULL;
                omDelObjEx(lbl_1_bss_488, obj);
                return;
            }
            item->timer++;
            if ((item->timer & 1) != 0) {
                Hu3DModelAttrSet(obj->mdlId[0], 1);
            }
            else {
                Hu3DModelAttrReset(obj->mdlId[0], 1);
            }
        }
        else {
            item3 = obj->data;
            Hu3DModelKill(obj->mdlId[0]);
            if (item3->type != -1) {
                lbl_1_bss_C--;
            }
            lbl_1_bss_18[item3->idx] = NULL;
#ifdef TARGET_PC /* the block is free after this, and a new object is made before its place is read */
            lastItem = *item;
            item = &lastItem;
#endif
            omDelObjEx(lbl_1_bss_488, obj);
            if (item->type == 1) {
                fn_1_82C0(&item->pos, item->playerNo, 1);
            }
            else if (item->type == 5) {
                fn_1_82C0(&item->pos, item->playerNo, 5);
            }
        }
    }
    break;
    }
    omSetTra(obj, item->pos.x, item->pos.y, item->pos.z);
    omSetRot(obj, item->rot.x, item->rot.y, item->rot.z);
    omSetSca(obj, item->scale.x, item->scale.y, item->scale.z);
}

s32 fn_1_2DA0(Vec *pos, float radius)
{
    Vec itemPos;
    Vec checkPos;
    float itemRadius;
    M573Item *item;
    s32 hit;
    s32 i;

    for (i = 0; i < 81; i++) {
        if (lbl_1_bss_18[i] != NULL) {
            item = lbl_1_bss_18[i]->data;
            if (item->taken == 0) {
                itemPos.x = lbl_1_data_2CC[i].x;
                itemPos.y = lbl_1_data_2CC[i].y;
                itemPos.z = lbl_1_data_2CC[i].z;
                checkPos.x = pos->x;
                checkPos.y = pos->y;
                checkPos.z = pos->z;
                if (item->type == 1) {
                    itemRadius = 25.0f;
                }
                else if (item->type == 5) {
                    itemRadius = 40.0f;
                }
                else {
                    itemRadius = 40.0f;
                }
                if (((checkPos.x - itemPos.x) * (checkPos.x - itemPos.x)) + ((checkPos.z - itemPos.z) * (checkPos.z - itemPos.z))
                    < ((itemRadius + radius) * (itemRadius + radius))) {
                    hit = 1;
                }
                else {
                    hit = 0;
                }
                if (hit != 0) {
                    return i;
                }
            }
        }
    }
    return -1;
}

void fn_1_2F40(void)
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
    printWin(16, 40, 384, 36, &color);
    fontcolor = 14;
    print8(16, 40, 1.5f, "Center X:%.02f Y:%.02f Z:%.02f", Center.x, Center.y, Center.z);
    print8(16, 52, 1.5f, "CRot X:%.02f Y:%.02f Z:%.02f", CRot.x, CRot.y, CRot.z);
    print8(16, 64, 1.5f, "CZoom:%.02f", CZoom);
    if ((HuPadBtnDown[0] & 0x400) != 0) {
        omCameraViewSet(&lbl_1_data_1DC);
    }
}


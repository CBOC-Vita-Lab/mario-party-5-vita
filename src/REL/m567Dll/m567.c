#define HU_ORIG_frandmod_noproto
#include "REL/m567Dll.h"

#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Camera key: first vector is the orbit center, the second is (angleX, angleY, dist)
typedef struct M567ViewKey_s {
    HuVecF center;
    HuVecF orbit;
} M567ViewKey;

void ObjectSetup(void);
static void fn_1_1FC(s16 mode, s16 frameNo);
static void fn_1_32C(s16 mode, s16 frameNo);
static void fn_1_FB8(s16 mode, s16 frameNo);
static void fn_1_108C(s16 mode, s16 frameNo);
static void fn_1_1160(s16 mode, s16 frameNo);
static void fn_1_1474(s16 mode, s16 frameNo);
static void fn_1_32CC(s16 mode, s16 frameNo);
static void fn_1_362C(s16 mode, s16 frameNo);
static void fn_1_371C(s16 mode, s16 frameNo);
static void fn_1_3758(OMOBJ *obj);
static void fn_1_3908(OMOBJ *obj);
static void fn_1_3990(void);
static void fn_1_3994(OMOBJ *obj);
static void fn_1_39F8(OMOBJ *obj);
static void fn_1_3B74(void);
static void fn_1_3B78(M567Work *work);
static void fn_1_3BF8(M567Work *work);
static void fn_1_3C80(M567Work *work);
static void fn_1_3E94(M567Split *split);
static void fn_1_3EEC(M567Split *split);
static void fn_1_4164(M567Split *split);
static void fn_1_4168(M567Work *work);
static void fn_1_42A8(M567Work *work, s32 flip);
static void fn_1_439C(M567View *view, s16 cameraBit);
static void fn_1_4404(M567View *view, HuVecF *out);
static void fn_1_4680(M567List *list, M567ListNode *pool, s32 count);
static M567ListNode *fn_1_4704(M567List *list, s32 (*func)(M567ListNode *node), void *data);
static void fn_1_4758(M567ListNode *node);
static void fn_1_47D0(M567List *list);
static void fn_1_48B0(M567Work *work);
static void fn_1_5BD4(s16 (*grid)[5]);
static void fn_1_60F8(M567Work *work);
static void fn_1_959C(s16 (*grid)[5], s16 row, s16 col);
static s32 fn_1_9694(s16 (*grid)[5], s16 row, s16 col);
static s32 fn_1_9470(M567ListNode *node);
static void fn_1_69B4(M567SideFx *fx, s32 idx);
static void fn_1_7DB4(M567Hud *hud, M567View *view, s16 idx);
static void fn_1_8794(M567Ctrl *ctrl, s32 idx);
static void fn_1_89F4(M567Ctrl *ctrl);
static s32 fn_1_7084(M567Side *side);
static void fn_1_8330(M567Hud *hud, HuVecF *pos);
static void fn_1_8EC8(M567Player *player);
static void fn_1_8F1C(M567Player *player);
static s32 fn_1_5F04(s32 type);
static s32 fn_1_5FC0(s32 type);
static void fn_1_6094(s16 (*dst)[5], s16 (*src)[5]);
static void fn_1_8DE0(M567Ctrl *anim);
static void fn_1_92B0(M567Player *player);
static s32 fn_1_979C(M567ListNode *node);
static s32 fn_1_9828(M567ListNode *node);
static s32 fn_1_988C(M567ListNode *node);
static s32 fn_1_98F0(M567ListNode *node);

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

static MGSEQ_PARAM lbl_1_data_0 = {
    0x12C,
    0,
    fn_1_1FC,
    fn_1_32C,
    fn_1_FB8,
    fn_1_108C,
    fn_1_1160,
    fn_1_1474,
    fn_1_32CC,
    fn_1_362C,
    fn_1_371C,
};
// motion data numbers per character (5 each)
static u32 lbl_1_data_28[13][5] = {
    { 0x8C0000, 0x8C006A, 0x8C003F, 0x8C0006, 0x8C0017 },
    { 0x330000, 0x33006A, 0x33003F, 0x330006, 0x330017 },
    { 0xB70000, 0xB7006A, 0xB7003F, 0xB70006, 0xB70017 },
    { 0xED0000, 0xED006A, 0xED003F, 0xED0006, 0xED0017 },
    { 0xE60000, 0xE6006A, 0xE6003F, 0xE60006, 0xE60017 },
    { 0x170000, 0x17006A, 0x17003F, 0x170006, 0x170017 },
    { 0xE00000, 0xE0006A, 0xE0003F, 0xE00006, 0xE00017 },
    { 0x2D0000, 0x2D006A, 0x2D003F, 0x2D0006, 0x2D0017 },
    { 0xC90000, 0xC9006A, 0xC9003F, 0xC90006, 0xC90017 },
    { 0xB00000, 0xB0006A, 0xB0003F, 0xB00006, 0xB00017 },
    { 0xB00000, 0xB0006A, 0xB0003F, 0xB00006, 0xB00017 },
    { 0xB00000, 0xB0006A, 0xB0003F, 0xB00006, 0xB00017 },
    { 0xB00000, 0xB0006A, 0xB0003F, 0xB00006, 0xB00017 },
};
static s32 lbl_1_data_12C[0x41] = {
    0x7A000B, 0x7A000C, 0x7A000D, 0x7A000E, 0x7A000F, 0x7A0010, 0x7A0011, 0x7A0012, 0x7A0013, 0x7A0014, 0x7A0015,
    0x7A0016, 0x7A0017, 0x7A0018, 0x7A0019, 0x7A001A, 0x7A001B, 0x7A001C, 0x7A0009, 0x7A000A, 0x7A001D, 0x7A001E,
    0x7A001F, 0x7A0020, 0x7A0021, 0x7A0022, 0x7A0023, 0x7A0024, 0x7A0025, 0x7A0026, 0x7A0027, 0x7A0028, 0x7A0029,
    0x7A002A, 0x7A002B, 0x7A002C, 0x7A002D, 0x7A002E, 0x7A002F, 0x7A0030, 0x7A0031, 0x7A0032, 0x7A0033, 0x7A0034,
    0x7A0035, 0x7A0036, 0x7A0037, 0x7A0038, 0x7A0039, 0x7A003A, 0x7A003B, 0x7A003C, 0x7A003D, 0x7A003E, 0x7A003F,
    0x7A0040, 0x7A0041, 0x7A0042, 0x7A0043, 0x7A0044, 0x7A0045, 0x7A0046, 0x7A0047, 0x7A0048, 0x7A0049,
};
static s32 lbl_1_data_230[9] = {
    0x7A0000, 0x7A0001, 0x7A0002, 0x7A0003, 0x7A0004, 0x7A0005, 0x7A0006, 0x7A0007, 0x7A0008,
};
static M567ViewKey lbl_1_data_254[10] = {
    { { 0.0f, 0.0f, 2600.0f }, { 90.0f, 41.0f, 1890.0f } },
    { { 0.0f, 0.0f, -2150.0f }, { 270.0f, 41.0f, 1890.0f } },
    { { 0.0f, 0.0f, -2400.0f }, { 90.0f, 41.0f, 1400.0f } },
    { { 0.0f, 500.0f, 2150.0f }, { 90.0f, 50.0f, 1700.0f } },
    { { 0.0f, 0.0f, 2150.0f }, { 90.0f, 41.0f, 1890.0f } },
    { { 0.0f, 500.0f, -2150.0f }, { 270.0f, 50.0f, 1700.0f } },
    { { 0.0f, 0.0f, -2150.0f }, { 270.0f, 41.0f, 1890.0f } },
    { { 0.0f, 0.0f, 2000.0f }, { 90.0f, 31.0f, 1730.0f } },
    { { 0.0f, 0.0f, -2000.0f }, { 270.0f, 31.0f, 1730.0f } },
    { { 0.0f, 0.0f, -781.0f }, { 90.0f, 21.0f, 2120.0f } },
};
static s16 lbl_1_data_344[5][24] = {
    { 2, 6, 7, 0, 5, 2, 3, 6, 0, 2, 0, 3, 1, 5, 7, 0, 2, 6, 1, 4, 5, 2, 1, 2 },
    { 0, 2, 7, 7, 6, 1, 5, 4, 2, 0, 7, 6, 5, 1, 4, 7, 5, 7, 3, 0, 2, 0, 7, 5 },
    { 7, 1, 4, 6, 5, 6, 0, 7, 0, 4, 6, 2, 3, 2, 7, 2, 4, 6, 1, 0, 2, 6, 3, 0 },
    { 1, 0, 5, 3, 7, 3, 0, 2, 6, 5, 1, 2, 7, 3, 6, 6, 4, 5, 7, 2, 1, 3, 5, 3 },
    { 4, 6, 4, 5, 3, 7, 0, 1, 5, 7, 4, 0, 6, 5, 6, 4, 2, 4, 1, 0, 2, 0, 6, 3 },
};
static s32 lbl_1_data_434[2] = { -1, -1 };
static s32 lbl_1_data_43C[2] = { -1, -1 };

static const u16 lbl_1_camBit[4] = { 1, 2, 4, 8 }; // lbl_1_rodata_10

static s32 lbl_1_bss_0;
static OMOBJ *lbl_1_bss_4;
static OMOBJMAN *lbl_1_bss_8;

void ObjectSetup(void)
{
    OMOBJ *obj;
    M567Work *work;
    s32 i;

    lbl_1_bss_8 = omInitObjMan(10, 0x2000);
    omGameSysInit(lbl_1_bss_8);
    obj = omAddObjEx(lbl_1_bss_8, 0x65, 0, 0, -1, fn_1_3994);
    lbl_1_bss_4 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M567Work), HU_MEMNUM_OVL);
    work = obj->data;
    work->unkCF4 = 0;
    work->unkCF6 = 0;
    fn_1_3C80(work);
    fn_1_3BF8(work);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_8, 0x64, 1, 5, 0, fn_1_3758);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M567Player), HU_MEMNUM_OVL);
        obj->work[0] = i;
        work->player[i] = obj->data;
    }
    fn_1_3B78(work);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    MgSeqCreate(&lbl_1_data_0);
}

static void fn_1_1FC(s16 mode, s16 frameNo)
{
    M567Work *work;

    work = lbl_1_bss_4->data;
    work->unkCF4 = 0;
    work->unkCF6 = 0;
    work->unkCEC = 0;
    work->unkCF2 = 0;
    fn_1_60F8(work);
    fn_1_48B0(work);
    fn_1_3E94(&work->split);
    work->view[0].angleX = lbl_1_data_254[2].orbit.x;
    work->view[0].angleY = lbl_1_data_254[2].orbit.y;
    work->view[0].dist = lbl_1_data_254[2].orbit.z;
    work->view[0].center.x = lbl_1_data_254[2].center.x;
    work->view[0].center.y = lbl_1_data_254[2].center.y;
    work->view[0].center.z = lbl_1_data_254[2].center.z;
    work->view[1].angleX = lbl_1_data_254[5].orbit.x;
    work->view[1].angleY = lbl_1_data_254[5].orbit.y;
    work->view[1].dist = lbl_1_data_254[5].orbit.z;
    work->view[1].center.x = lbl_1_data_254[5].center.x;
    work->view[1].center.y = lbl_1_data_254[5].center.y;
    work->view[1].center.z = lbl_1_data_254[5].center.z;
    MgSeqModeNext();
}

static void fn_1_32C(s16 mode, s16 frameNo)
{
    M567Work *work;
    float t;
    float x;
    float a;
    float b;
    float c;
    float d;
    float e;

    work = lbl_1_bss_4->data;
    switch (work->unkCEC) {
        case 0:
            MgSeqModeChangeOff();
            HuAudFXPlay(0x8FD);
            work->step = 0;
            work->timer = 0;
            work->unkCEC++;
            // fallthrough
        case 1:
            work->timer++;
            if (work->timer == 0x96) {
                work->unkCEC++;
            }
            x = (float)work->timer / 150.0f;
            t = 1.0 - (0.5 + (0.5 * HuCos(180.0f * x)));
            a = 1.0f - t;
            work->view[0].angleX = (lbl_1_data_254[2].orbit.x * a) + (lbl_1_data_254[3].orbit.x * t);
            work->view[0].angleY = (lbl_1_data_254[2].orbit.y * a) + (lbl_1_data_254[3].orbit.y * t);
            work->view[0].dist = (lbl_1_data_254[2].orbit.z * a) + (lbl_1_data_254[3].orbit.z * t);
            work->view[0].center.x = (lbl_1_data_254[2].center.x * a) + (lbl_1_data_254[3].center.x * t);
            work->view[0].center.y = (lbl_1_data_254[2].center.y * a) + (lbl_1_data_254[3].center.y * t);
            work->view[0].center.z = (lbl_1_data_254[2].center.z * a) + (lbl_1_data_254[3].center.z * t);
            break;
        case 2:
            work->timer = 0;
            work->unkCEC++;
            // fallthrough
        case 3:
            work->timer++;
            if (work->timer == 0x1E) {
                work->unkCEC++;
            }
            t = (float)work->timer / 30.0f;
            work->split.x = (640.0f * (1.0f - t)) + (320.0f * t);
            break;
        case 4:
            HuAudFXPlay(0x8EC);
            Hu3DModelAttrSet(work->unkCF8[0xC], 1);
            work->timer = 0;
            work->unkCEC++;
            // fallthrough
        case 5:
            work->timer++;
            if (work->timer == 0xF) {
                HuAudFXPlay(0x8FE);
                Hu3DModelAttrReset(work->side[0].hud.mdlC[0], 0x40000002);
                Hu3DModelAttrReset(work->side[1].hud.mdlC[0], 0x40000002);
                Hu3DModelAttrReset(work->side[1].hud.mdlC[1], 0x40000002);
                Hu3DModelAttrReset(work->side[1].hud.mdlC[2], 0x40000002);
                work->unkCEC++;
            }
            x = (float)work->timer / 15.0f;
            t = 1.0 - (0.5 + (0.5 * HuCos(180.0f * x)));
            work->side[0].hud.scr.y = (500.0f * (1.0f - t)) + (401.0f * t);
            work->side[1].hud.scr.y = (500.0f * (1.0f - t)) + (401.0f * t);
            x = (float)work->timer / 240.0f;
            t = 1.0 - (0.5 + (0.5 * HuCos(180.0f * x)));
            b = 1.0f - t;
            work->view[0].angleX = (lbl_1_data_254[3].orbit.x * b) + (lbl_1_data_254[4].orbit.x * t);
            work->view[0].angleY = (lbl_1_data_254[3].orbit.y * b) + (lbl_1_data_254[4].orbit.y * t);
            work->view[0].dist = (lbl_1_data_254[3].orbit.z * b) + (lbl_1_data_254[4].orbit.z * t);
            work->view[0].center.x = (lbl_1_data_254[3].center.x * b) + (lbl_1_data_254[4].center.x * t);
            work->view[0].center.y = (lbl_1_data_254[3].center.y * b) + (lbl_1_data_254[4].center.y * t);
            work->view[0].center.z = (lbl_1_data_254[3].center.z * b) + (lbl_1_data_254[4].center.z * t);
            c = 1.0f - t;
            work->view[1].angleX = (lbl_1_data_254[5].orbit.x * c) + (lbl_1_data_254[6].orbit.x * t);
            work->view[1].angleY = (lbl_1_data_254[5].orbit.y * c) + (lbl_1_data_254[6].orbit.y * t);
            work->view[1].dist = (lbl_1_data_254[5].orbit.z * c) + (lbl_1_data_254[6].orbit.z * t);
            work->view[1].center.x = (lbl_1_data_254[5].center.x * c) + (lbl_1_data_254[6].center.x * t);
            work->view[1].center.y = (lbl_1_data_254[5].center.y * c) + (lbl_1_data_254[6].center.y * t);
            work->view[1].center.z = (lbl_1_data_254[5].center.z * c) + (lbl_1_data_254[6].center.z * t);
            break;
        case 6:
            work->timer++;
            if (work->timer == 0x23) {
                Hu3DModelAttrSet(work->side[0].hud.mdlC[0], 0x40000002);
                Hu3DModelAttrSet(work->side[1].hud.mdlC[0], 0x40000002);
                Hu3DModelAttrSet(work->side[1].hud.mdlC[1], 0x40000002);
                Hu3DModelAttrSet(work->side[1].hud.mdlC[2], 0x40000002);
            }
            if (work->timer == 0xAF) {
                Hu3DModelAttrReset(work->side[0].hud.mdlC[0], 0x40000002);
                Hu3DModelAttrReset(work->side[1].hud.mdlC[0], 0x40000002);
            }
            if (work->timer == 0xB9) {
                Hu3DModelAttrReset(work->side[1].hud.mdlC[1], 0x40000002);
            }
            if (work->timer == 0xC3) {
                Hu3DModelAttrReset(work->side[1].hud.mdlC[2], 0x40000002);
            }
            if (work->timer == 0xBE) {
                HuAudFXPlayPan(0x8ED, 0x30);
                HuAudFXPlayPan(0x8EE, 0x48);
                Hu3DModelAttrReset(work->side[0].hud.mdlA[0], 0x40000002);
                Hu3DModelAttrReset(work->side[1].hud.mdlA[0], 0x40000002);
                fn_1_4704(&work->list, fn_1_98F0, &work->side[0].hud.pulse[0]);
                work->side[0].hud.pulse[0].state = 2;
                work->side[0].hud.pulse[0].timer = 0xF;
                fn_1_4704(&work->list, fn_1_98F0, &work->side[0].hud.pulse[1]);
                work->side[0].hud.pulse[1].state = 2;
                work->side[0].hud.pulse[1].timer = 0xF;
                fn_1_4704(&work->list, fn_1_98F0, &work->side[1].hud.pulse[0]);
                work->side[1].hud.pulse[0].state = 2;
                work->side[1].hud.pulse[0].timer = 0xF;
            }
            if (work->timer == 0xC8) {
                HuAudFXPlayPan(0x8EF, 0x50);
                Hu3DModelAttrReset(work->side[1].hud.mdlA[1], 0x40000002);
                fn_1_4704(&work->list, fn_1_98F0, &work->side[1].hud.pulse[1]);
                work->side[1].hud.pulse[1].state = 2;
                work->side[1].hud.pulse[1].timer = 0xF;
            }
            if (work->timer == 0xD2) {
                HuAudFXPlayPan(0x8F0, 0x58);
                Hu3DModelAttrReset(work->side[1].hud.mdlA[2], 0x40000002);
                fn_1_4704(&work->list, fn_1_98F0, &work->side[1].hud.pulse[2]);
                work->side[1].hud.pulse[2].state = 2;
                work->side[1].hud.pulse[2].timer = 0xF;
            }
            if (work->timer == 0xF0) {
                work->unkCEC++;
            }
            x = (float)work->timer / 240.0f;
            t = 1.0 - (0.5 + (0.5 * HuCos(180.0f * x)));
            d = 1.0f - t;
            work->view[0].angleX = (lbl_1_data_254[3].orbit.x * d) + (lbl_1_data_254[4].orbit.x * t);
            work->view[0].angleY = (lbl_1_data_254[3].orbit.y * d) + (lbl_1_data_254[4].orbit.y * t);
            work->view[0].dist = (lbl_1_data_254[3].orbit.z * d) + (lbl_1_data_254[4].orbit.z * t);
            work->view[0].center.x = (lbl_1_data_254[3].center.x * d) + (lbl_1_data_254[4].center.x * t);
            work->view[0].center.y = (lbl_1_data_254[3].center.y * d) + (lbl_1_data_254[4].center.y * t);
            work->view[0].center.z = (lbl_1_data_254[3].center.z * d) + (lbl_1_data_254[4].center.z * t);
            e = 1.0f - t;
            work->view[1].angleX = (lbl_1_data_254[5].orbit.x * e) + (lbl_1_data_254[6].orbit.x * t);
            work->view[1].angleY = (lbl_1_data_254[5].orbit.y * e) + (lbl_1_data_254[6].orbit.y * t);
            work->view[1].dist = (lbl_1_data_254[5].orbit.z * e) + (lbl_1_data_254[6].orbit.z * t);
            work->view[1].center.x = (lbl_1_data_254[5].center.x * e) + (lbl_1_data_254[6].center.x * t);
            work->view[1].center.y = (lbl_1_data_254[5].center.y * e) + (lbl_1_data_254[6].center.y * t);
            work->view[1].center.z = (lbl_1_data_254[5].center.z * e) + (lbl_1_data_254[6].center.z * t);
            break;
        case 7:
            lbl_1_bss_0 = HuAudBGMPlay(0x34);
            MgSeqModeNext();
            break;
    }
}

static void fn_1_FB8(s16 mode, s16 frameNo)
{
    M567Work *work;

    work = lbl_1_bss_4->data;
    switch (work->step) {
        case 0:
            Hu3DModelAttrSet(work->side[0].hud.mdlA[0], 1);
            Hu3DModelAttrSet(work->side[1].hud.mdlA[0], 1);
            Hu3DModelAttrSet(work->side[1].hud.mdlA[1], 1);
            Hu3DModelAttrSet(work->side[1].hud.mdlA[2], 1);
            Hu3DModelAttrSet(work->side[0].hud.mdlC[0], 1);
            Hu3DModelAttrSet(work->side[1].hud.mdlC[0], 1);
            Hu3DModelAttrSet(work->side[1].hud.mdlC[1], 1);
            Hu3DModelAttrSet(work->side[1].hud.mdlC[2], 1);
            work->side[0].hud.flag = 1;
            work->side[1].hud.flag = 1;
            work->unkCEC = 0;
            work->step++;
            // fallthrough
        case 1:
            break;
    }
}

static void fn_1_108C(s16 mode, s16 frameNo)
{
    M567Work *work;

    work = lbl_1_bss_4->data;
    switch (work->unkCEC) {
        case 0:
            work->side[0].state = 1;
            work->side[1].state = 1;
            work->step = 0;
            work->unkCF4 = 1;
            work->unkCF6 = 1;
            work->unkCEC++;
            // fallthrough
        case 1:
            if (work->winSide >= 0) {
                work->unkCF4 = 0;
                MgSeqModeChangeOff();
                work->unkCEC++;
            }
            break;
        case 2:
            if (work->side[work->winSide].state == 7) {
                MgSeqModeNext();
            }
            break;
    }
}

// NONMATCHING: switch case 4 emits one extra beq
static void fn_1_1160(s16 mode, s16 frameNo)
{
    M567Work *work;
    float t;
    float x;

    work = lbl_1_bss_4->data;
    switch (work->step) {
        case 0:
            if (work->side[0].state != 4 && work->side[0].state != 7 && work->side[0].state != 8) {
                work->side[0].state = 7;
            }
            if (work->side[1].state != 4 && work->side[1].state != 7 && work->side[1].state != 8) {
                work->side[1].state = 7;
            }
            if (work->winSide < 0) {
                if (work->side[0].unk1AA == 9) {
                    work->side[0].unk1AA = work->side[0].unk1A6;
                    work->side[0].unkAC = work->side[0].unkA0;
                }
                if (work->side[1].unk1AA == 9) {
                    work->side[1].unk1AA = work->side[1].unk1A6;
                    work->side[1].unkAC = work->side[1].unkA0;
                }
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            else if (work->winSide == 0) {
                MgSeqWinnerSet(work->side[0].players[0]->charNo, -1, -1, -1);
            }
            else {
                MgSeqWinnerSet(work->side[1].players[0]->charNo, work->side[1].players[1]->charNo,
                               work->side[1].players[2]->charNo, -1);
            }
            work->unkCEC = 0;
            work->unkCF4 = 0;
            work->unkCF6 = 0;
            work->timer = 0;
            HuAudSStreamFadeOut(lbl_1_bss_0, 1000);
            work->step++;
            // fallthrough
        case 1:
            work->timer++;
            if (work->timer == 0xF) {
                work->step++;
            }
            x = (float)work->timer / 15.0f;
            t = 1.0 - (0.5 + (0.5 * HuCos(180.0f * x)));
            work->side[0].hud.scr.y = (401.0f * (1.0f - t)) + (500.0f * t);
            work->side[1].hud.scr.y = (401.0f * (1.0f - t)) + (500.0f * t);
            break;
        case 2:
            Hu3DModelAttrSet(work->side[0].hud.mdl, 1);
            Hu3DModelAttrSet(work->side[1].hud.mdl, 1);
            work->step++;
            break;
        case 4:
        default:
            break;
    }
}

#define M567_PLACE(p)                                                                                               \
    Hu3DModelPosSetV((p)->mdl, &(p)->pos);                                                                          \
    omSetTra((p)->obj, (p)->pos.x, (p)->pos.y, (p)->pos.z)
#define M567_PLACE_ROT(p)                                                                                           \
    Hu3DModelRotSetV((p)->mdl, &(p)->rot);                                                                          \
    omSetRot((p)->obj, (p)->rot.x, (p)->rot.y, (p)->rot.z)
#define M567_PLAYER_SET(p, px, py, pz, ry)                                                                          \
    (p)->pos.x = (px);                                                                                              \
    (p)->pos.y = (py);                                                                                              \
    (p)->pos.z = (pz);                                                                                              \
    (p)->rot.x = 0.0f;                                                                                              \
    (p)->rot.y = (ry);                                                                                              \
    (p)->rot.z = 0.0f
#define M567_HOOK_RELEASE(model, name, p)                                                                           \
    Hu3DModelObjMtxGet((model), (name), mtx);                                                                       \
    Hu3DMtxTransGet(mtx, &(p)->pos);                                                                                \
    Hu3DMtxRotGet(mtx, &(p)->rot);                                                                                  \
    M567_PLACE(p);                                                                                                  \
    M567_PLACE_ROT(p);                                                                                              \
    Hu3DModelHookObjReset((model), (name))

static void fn_1_1474(s16 mode, s16 frameNo)
{
    s16 pans[3] = { 0x20, 0x40, 0x60 };
    Mtx mtx;
    M567Work *work;
    M567SideFx *fx;
    float time;
    s32 i;
    s32 j;

    work = lbl_1_bss_4->data;
    switch (work->unkCEC) {
        case 0:
            MgSeqModeChangeOff();
            work->step = 0;
            work->timer = 0;
            work->unkCEC++;
            break;
        case 1:
            if (work->winSide < 0) {
                Hu3DMotionShiftSet(work->side[0].mdl, work->side[0].mot[2], 0.0f, 5.0f, 0);
                Hu3DMotionShiftSet(work->side[1].mdl, work->side[1].mot[2], 0.0f, 5.0f, 0);
            }
            else {
                Hu3DMotionShiftSet(work->side[work->winSide ^ 1].mdl, work->side[work->winSide ^ 1].mot[2], 0.0f, 5.0f,
                                   0);
            }
            work->unkCEC++;
            break;
        case 2:
            work->timer++;
            if (work->timer == 0x28) {
                if (work->winSide != 0) {
                    M567_HOOK_RELEASE(work->side[0].mdl, "m567-play0", work->side[0].players[0]);
                    omVibrate(work->side[0].players[0]->no, 0x19, 0xC, 0);
                    HuAudFXPlayPan(0x8FB, pans[work->side[0].unk1AC - 1]);
                }
                if (work->winSide != 1) {
                    M567_HOOK_RELEASE(work->side[1].mdl, "m567-play3", work->side[1].players[0]);
                    M567_HOOK_RELEASE(work->side[1].mdl, "m567-play1", work->side[1].players[1]);
                    M567_HOOK_RELEASE(work->side[1].mdl, "m567-play2", work->side[1].players[2]);
                    omVibrate(work->side[1].players[0]->no, 0x23, 0xC, 0);
                    omVibrate(work->side[1].players[1]->no, 0x23, 0xC, 0);
                    omVibrate(work->side[1].players[2]->no, 0x23, 0xC, 0);
                    HuAudFXPlayPan(0x8FC, pans[work->side[1].unk1AC - 1]);
                }
                work->unkCEC++;
            }
            break;
        case 3:
            work->timer++;
            if (work->timer == 0x32) {
                work->unkCEC++;
            }
            if (work->winSide != 0) {
                work->side[0].players[0]->pos.y += 50.0f;
                M567_PLACE(work->side[0].players[0]);
            }
            if (work->winSide != 1) {
                work->side[1].players[0]->pos.y += 50.0f;
                work->side[1].players[0]->pos.x += 5.0f;
                M567_PLACE(work->side[1].players[0]);
                work->side[1].players[1]->pos.y += 50.0f;
                M567_PLACE(work->side[1].players[1]);
                work->side[1].players[2]->pos.y += 50.0f;
                work->side[1].players[2]->pos.x -= 5.0f;
                M567_PLACE(work->side[1].players[2]);
            }
            break;
        case 4:
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreate(2, 0, 0x3C);
            work->unkCEC++;
            if (work->winSide != 0) {
                work->side[0].players[0]->pos.y += 50.0f;
                M567_PLACE(work->side[0].players[0]);
            }
            if (work->winSide != 1) {
                work->side[1].players[0]->pos.y += 50.0f;
                work->side[1].players[0]->pos.x += 5.0f;
                M567_PLACE(work->side[1].players[0]);
                work->side[1].players[1]->pos.y += 50.0f;
                M567_PLACE(work->side[1].players[1]);
                work->side[1].players[2]->pos.y += 50.0f;
                work->side[1].players[2]->pos.x -= 5.0f;
                M567_PLACE(work->side[1].players[2]);
            }
            break;
        case 5:
            if (work->winSide != 0) {
                work->side[0].players[0]->pos.y += 50.0f;
                M567_PLACE(work->side[0].players[0]);
            }
            if (work->winSide != 1) {
                work->side[1].players[0]->pos.y += 50.0f;
                work->side[1].players[0]->pos.x += 5.0f;
                M567_PLACE(work->side[1].players[0]);
                work->side[1].players[1]->pos.y += 50.0f;
                M567_PLACE(work->side[1].players[1]);
                work->side[1].players[2]->pos.y += 50.0f;
                work->side[1].players[2]->pos.x -= 5.0f;
                M567_PLACE(work->side[1].players[2]);
            }
            if (WipeCheckEnd() == 0) {
                work->unkCEC++;
            }
            break;
        case 6:
            for (i = 0; i < 0x20; i++) {
                if (work->unkC44[i] >= 0) {
                    Hu3DModelAttrSet(work->unkC44[i], 1);
                }
            }
            if (work->winSide != 0) {
                Hu3DModelAttrSet(work->side[0].mdl, 1);
                Hu3DModelAttrReset(work->unkCF8[0x3F], 1);
                CharMotionSet(work->side[0].players[0]->charNo, work->side[0].players[0]->obj->mtnId[4]);
                CharModelAttrReset(work->side[0].players[0]->charNo, 0x40000002);
                CharModelAttrSet(work->side[0].players[0]->charNo, 0x40000001);
            }
            if (work->winSide != 1) {
                Hu3DModelAttrSet(work->side[1].mdl, 1);
                Hu3DModelAttrReset(work->unkCF8[0x40], 1);
                CharMotionSet(work->side[1].players[0]->charNo, work->side[1].players[0]->obj->mtnId[4]);
                CharMotionSet(work->side[1].players[1]->charNo, work->side[1].players[1]->obj->mtnId[4]);
                CharMotionSet(work->side[1].players[2]->charNo, work->side[1].players[2]->obj->mtnId[4]);
                CharModelAttrReset(work->side[1].players[0]->charNo, 0x40000002);
                CharModelAttrReset(work->side[1].players[1]->charNo, 0x40000002);
                CharModelAttrReset(work->side[1].players[2]->charNo, 0x40000002);
                CharModelAttrSet(work->side[1].players[0]->charNo, 0x40000001);
                CharModelAttrSet(work->side[1].players[1]->charNo, 0x40000001);
                CharModelAttrSet(work->side[1].players[2]->charNo, 0x40000001);
            }
            if (work->winSide >= 0) {
                work->split.x = 640.0f;
                fn_1_42A8(work, work->winSide);
                work->view[0].angleX = lbl_1_data_254[9].orbit.x;
                work->view[0].angleY = lbl_1_data_254[9].orbit.y;
                work->view[0].dist = lbl_1_data_254[9].orbit.z;
                work->view[0].center.x = lbl_1_data_254[9].center.x;
                work->view[0].center.y = lbl_1_data_254[9].center.y;
                work->view[0].center.z = lbl_1_data_254[9].center.z;
                Hu3DModelAttrReset(work->unkCF8[0xB], 1);
                Hu3DModelCameraSet(work->side[0].players[0]->mdl, lbl_1_camBit[0]);
                Hu3DModelCameraSet(work->side[1].players[0]->mdl, lbl_1_camBit[0]);
                Hu3DModelCameraSet(work->side[1].players[1]->mdl, lbl_1_camBit[0]);
                Hu3DModelCameraSet(work->side[1].players[2]->mdl, lbl_1_camBit[0]);
                for (i = 0; i < 7; i++) {
                    for (j = 0; j < 3; j++) {
                        Hu3DModelAttrSet(work->mdlA[i][j], 1);
                        Hu3DModelCameraSet(work->mdlB[i][j], lbl_1_camBit[0]);
                    }
                }
                Hu3DModelCameraSet(work->mdlA[7][0], lbl_1_camBit[0]);
                Hu3DModelCameraSet(work->mdlA[7][1], lbl_1_camBit[0]);
                Hu3DModelCameraSet(work->mdlA[7][2], lbl_1_camBit[0]);
                Hu3DModelAttrReset(work->unkCF8[8], 1);
                Hu3DModelAttrSet(work->unkCF8[9], 1);
                work->side[work->winSide].pos.x = 0.0f;
                work->side[work->winSide].pos.y = 0.0f;
                work->side[work->winSide].pos.z = -300.0f;
                work->side[work->winSide].rot.x = 0.0f;
                work->side[work->winSide].rot.y = 0.0f;
                work->side[work->winSide].rot.z = 0.0f;
                work->side[work->winSide ^ 1].pos.x = 150.0f;
                work->side[work->winSide ^ 1].pos.y = 0.0f;
                work->side[work->winSide ^ 1].pos.z = -900.0f;
                work->side[work->winSide ^ 1].rot.x = 0.0f;
                work->side[work->winSide ^ 1].rot.y = 0.0f;
                work->side[work->winSide ^ 1].rot.z = 0.0f;
                Hu3DModelPosSetV(work->side[work->winSide].mdl, &work->side[work->winSide].pos);
                Hu3DModelRotSetV(work->side[work->winSide].mdl, &work->side[work->winSide].rot);
                for (i = 0; i < 3; i++) {
                    Hu3DModelShadowMapSet(work->mdlB[7][i]);
                    Hu3DModelShadowMapSet(work->mdlC[i]);
                }
                work->side[work->winSide].fxMdl = work->unkCF8[0x1D];
                if (work->winSide == 0) {
                    Hu3DModelHookObjReset(work->side[0].mdl, "m567-play0");
                    M567_PLAYER_SET(work->side[0].players[0], 0.0f, 0.0f, 0.0f, 0.0f);
                    M567_PLAYER_SET(work->side[1].players[0], -300.0f, 0.0f, -200.0f, 0.0f);
                    M567_PLAYER_SET(work->side[1].players[1], 225.0f, 0.0f, -200.0f, 0.0f);
                    M567_PLAYER_SET(work->side[1].players[2], 375.0f, 0.0f, -200.0f, 0.0f);
                    Hu3DModelPosSetV(work->unkCF8[0x40], &work->side[1].pos);
                    Hu3DModelRotSetV(work->unkCF8[0x40], &work->side[1].rot);
                    CharMotionSet(work->side[0].players[0]->charNo, work->side[0].players[0]->obj->mtnId[3]);
                    Hu3DMotionSet(work->side[0].mdl, work->side[0].mot[3]);
                    Hu3DModelAttrSet(work->side[0].mdl, 0x40000001);
                    Hu3DModelCameraSet(work->side[0].mdl, lbl_1_camBit[0]);
                }
                else {
                    Hu3DModelHookObjReset(work->side[1].mdl, "m567-play3");
                    Hu3DModelHookObjReset(work->side[1].mdl, "m567-play1");
                    Hu3DModelHookObjReset(work->side[1].mdl, "m567-play2");
                    M567_PLAYER_SET(work->side[0].players[0], -300.0f, 0.0f, -200.0f, 0.0f);
                    M567_PLAYER_SET(work->side[1].players[0], -200.0f, 0.0f, 0.0f, 0.0f);
                    M567_PLAYER_SET(work->side[1].players[1], 0.0f, 0.0f, 0.0f, 0.0f);
                    M567_PLAYER_SET(work->side[1].players[2], 200.0f, 0.0f, 0.0f, 0.0f);
                    Hu3DModelPosSetV(work->unkCF8[0x3F], &work->side[0].pos);
                    Hu3DModelRotSetV(work->unkCF8[0x3F], &work->side[0].rot);
                    CharMotionSet(work->side[1].players[0]->charNo, work->side[1].players[0]->obj->mtnId[3]);
                    CharMotionSet(work->side[1].players[1]->charNo, work->side[1].players[1]->obj->mtnId[3]);
                    CharMotionSet(work->side[1].players[2]->charNo, work->side[1].players[2]->obj->mtnId[3]);
                    Hu3DModelRotSet(work->unkCF8[0x17], 0.0f, 180.0f, 0.0f);
                    Hu3DModelRotSet(work->mdlC[0], 0.0f, 180.0f, 0.0f);
                    Hu3DModelRotSet(work->mdlC[1], 0.0f, 180.0f, 0.0f);
                    Hu3DModelRotSet(work->mdlC[2], 0.0f, 180.0f, 0.0f);
                    Hu3DMotionSet(work->side[1].mdl, work->side[1].mot[3]);
                    Hu3DModelAttrSet(work->side[1].mdl, 0x40000001);
                    Hu3DModelCameraSet(work->side[1].mdl, lbl_1_camBit[0]);
                }
            }
            else {
                fn_1_4168(work);
                work->side[0].pos.x = 0.0f;
                work->side[0].pos.y = 0.0f;
                work->side[0].pos.z = 2100.0f;
                work->side[0].rot.x = 0.0f;
                work->side[0].rot.y = 0.0f;
                work->side[0].rot.z = 0.0f;
                M567_PLAYER_SET(work->side[0].players[0], 0.0f, 0.0f, 2400.0f, 0.0f);
                work->side[1].pos.x = 0.0f;
                work->side[1].pos.y = 0.0f;
                work->side[1].pos.z = -2100.0f;
                work->side[1].rot.x = 0.0f;
                work->side[1].rot.y = 180.0f;
                work->side[1].rot.z = 0.0f;
                M567_PLAYER_SET(work->side[1].players[0], 200.0f, 0.0f, -2400.0f, 180.0f);
                M567_PLAYER_SET(work->side[1].players[1], 0.0f, 0.0f, -2400.0f, 180.0f);
                M567_PLAYER_SET(work->side[1].players[2], -200.0f, 0.0f, -2400.0f, 180.0f);
                work->view[0].angleX = lbl_1_data_254[7].orbit.x;
                work->view[0].angleY = lbl_1_data_254[7].orbit.y;
                work->view[0].dist = lbl_1_data_254[7].orbit.z;
                work->view[0].center.x = lbl_1_data_254[7].center.x;
                work->view[0].center.y = lbl_1_data_254[7].center.y;
                work->view[0].center.z = lbl_1_data_254[7].center.z;
                work->view[1].angleX = lbl_1_data_254[8].orbit.x;
                work->view[1].angleY = lbl_1_data_254[8].orbit.y;
                work->view[1].dist = lbl_1_data_254[8].orbit.z;
                work->view[1].center.x = lbl_1_data_254[8].center.x;
                work->view[1].center.y = lbl_1_data_254[8].center.y;
                work->view[1].center.z = lbl_1_data_254[8].center.z;
                Hu3DModelCameraSet(work->side[0].players[0]->mdl, lbl_1_camBit[0]);
                Hu3DModelCameraSet(work->side[1].players[0]->mdl, lbl_1_camBit[1]);
                Hu3DModelCameraSet(work->side[1].players[1]->mdl, lbl_1_camBit[1]);
                Hu3DModelCameraSet(work->side[1].players[2]->mdl, lbl_1_camBit[1]);
                Hu3DModelPosSetV(work->unkCF8[0x3F], &work->side[0].pos);
                Hu3DModelPosSetV(work->unkCF8[0x40], &work->side[1].pos);
                Hu3DModelRotSetV(work->unkCF8[0x3F], &work->side[0].rot);
                Hu3DModelRotSetV(work->unkCF8[0x40], &work->side[1].rot);
                for (i = 0; i < 3; i++) {
                    Hu3DModelCameraSet(work->mdlA[0][i], lbl_1_camBit[0]);
                    Hu3DModelShadowMapSet(work->mdlA[0][i]);
                    Hu3DModelCameraSet(work->mdlB[0][i], lbl_1_camBit[1]);
                    Hu3DModelShadowMapSet(work->mdlB[0][i]);
                }
                for (i = 0; i < 8; i++) {
                    for (j = 0; j < 3; j++) {
                        Hu3DModelAttrReset(work->mdlA[i][j], 1);
                        Hu3DModelAttrReset(work->mdlB[i][j], 1);
                    }
                }
            }
            M567_PLACE(work->side[0].players[0]);
            M567_PLACE_ROT(work->side[0].players[0]);
            M567_PLACE(work->side[1].players[0]);
            M567_PLACE_ROT(work->side[1].players[0]);
            M567_PLACE(work->side[1].players[1]);
            M567_PLACE_ROT(work->side[1].players[1]);
            M567_PLACE(work->side[1].players[2]);
            M567_PLACE_ROT(work->side[1].players[2]);
            Hu3DModelShadowSet(work->side[0].players[0]->mdl);
            Hu3DModelShadowSet(work->side[1].players[0]->mdl);
            Hu3DModelShadowSet(work->side[1].players[1]->mdl);
            Hu3DModelShadowSet(work->side[1].players[2]->mdl);
            WipeCreate(1, 0, 0x3C);
            work->unkCEC++;
            break;
        case 7:
            if (WipeCheckEnd() == 0) {
                work->unkCEC++;
            }
            if (work->winSide >= 0) {
                fx = (M567SideFx *)((u8 *)work + (work->winSide * 0x1B4) + 0x90);
                time = Hu3DMotionTimeGet(fx->motMdl);
                if (time >= 40.0f && time < 41.0f) {
                    fn_1_4704(&work->list, fn_1_988C, fx);
                    Hu3DModelAttrReset(fx->mdl, 1);
                    Hu3DModelAttrReset(fx->mdl, 0x40000002);
                    Hu3DMotionTimeSet(fx->mdl, 0.0f);
                    Hu3DModelPosSet(fx->mdl, fx->pos.x, fx->pos.y, fx->pos.z);
                    if (work->winSide == 0) {
                        lbl_1_data_43C[0] = HuAudFXPlay(0x8F6);
                    }
                    if (work->winSide == 1) {
                        lbl_1_data_43C[1] = HuAudFXPlay(0x8F8);
                    }
                }
            }
            break;
        case 8:
            if (work->winSide >= 0) {
                fx = (M567SideFx *)((u8 *)work + (work->winSide * 0x1B4) + 0x90);
                time = Hu3DMotionTimeGet(fx->motMdl);
                if (time >= 40.0f && time < 41.0f) {
                    fn_1_4704(&work->list, fn_1_988C, fx);
                    Hu3DModelAttrReset(fx->mdl, 1);
                    Hu3DModelAttrReset(fx->mdl, 0x40000002);
                    Hu3DMotionTimeSet(fx->mdl, 0.0f);
                    Hu3DModelPosSet(fx->mdl, fx->pos.x, fx->pos.y, fx->pos.z);
                    if (work->winSide == 0) {
                        lbl_1_data_43C[0] = HuAudFXPlay(0x8F6);
                    }
                    if (work->winSide == 1) {
                        lbl_1_data_43C[1] = HuAudFXPlay(0x8F8);
                    }
                }
            }
            MgSeqModeNext();
            break;
    }
}

static void fn_1_32CC(s16 mode, s16 frameNo)
{
    M567Work *work;
    M567SideFx *fx;
    s32 no0;
    s32 no1;
    s32 no2;
    s32 no3;
    float time;

    work = lbl_1_bss_4->data;
    switch (work->step) {
        case 0:
            if (work->winSide == 0) {
                no0 = work->side[0].players[0]->no;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[no0].mgCoinBonus = 0xA;
                }
                CharModelAttrReset(work->side[0].players[0]->charNo, 0x40000002);
            }
            if (work->winSide == 1) {
                no1 = work->side[1].players[0]->no;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[no1].mgCoinBonus = 0xA;
                }
                no2 = work->side[1].players[1]->no;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[no2].mgCoinBonus = 0xA;
                }
                no3 = work->side[1].players[2]->no;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[no3].mgCoinBonus = 0xA;
                }
                CharModelAttrReset(work->side[1].players[0]->charNo, 0x40000002);
                CharModelAttrReset(work->side[1].players[1]->charNo, 0x40000002);
                CharModelAttrReset(work->side[1].players[2]->charNo, 0x40000002);
            }
            if (work->winSide < 0) {
                CharModelVoicePanSet(work->side[0].players[0]->charNo, 0x30);
                CharModelVoicePanSet(work->side[1].players[0]->charNo, 0x50);
                CharModelVoicePanSet(work->side[1].players[1]->charNo, 0x50);
                CharModelVoicePanSet(work->side[1].players[2]->charNo, 0x50);
                CharLoseVoicePlay(work->player[0]->charNo, work->player[1]->charNo, work->player[2]->charNo,
                                  work->player[3]->charNo);
            }
            work->step++;
            // fallthrough
        case 1:
            if (work->winSide >= 0) {
                work->unkCF2++;
                fx = (M567SideFx *)((u8 *)work + (work->winSide * 0x1B4) + 0x90);
                time = Hu3DMotionTimeGet(fx->motMdl);
                if (time >= 40.0f && time < 41.0f) {
                    fn_1_4704(&work->list, fn_1_988C, fx);
                    Hu3DModelAttrReset(fx->mdl, 1);
                    Hu3DModelAttrReset(fx->mdl, 0x40000002);
                    Hu3DMotionTimeSet(fx->mdl, 0.0f);
                    Hu3DModelPosSetV(fx->mdl, &fx->pos);
                    if (work->unkCF2 < 0xB4) {
                        if (work->winSide == 0) {
                            lbl_1_data_43C[0] = HuAudFXPlay(0x8F6);
                        }
                        if (work->winSide == 1) {
                            lbl_1_data_43C[1] = HuAudFXPlay(0x8F8);
                        }
                    }
                    else if (HuAudFXStatusGet(lbl_1_data_43C[work->winSide]) == 2) {
                        HuAudFXFadeOut(lbl_1_data_43C[work->winSide], 1000);
                    }
                }
            }
            break;
    }
}

static void fn_1_362C(s16 mode, s16 frameNo)
{
    M567Work *work;
    M567SideFx *fx;
    float time;

    work = lbl_1_bss_4->data;
    if (work->winSide >= 0) {
        fx = (M567SideFx *)((u8 *)work + (work->winSide * 0x1B4) + 0x90);
        time = Hu3DMotionTimeGet(fx->motMdl);
        if (time >= 40.0f && time < 41.0f) {
            fn_1_4704(&work->list, fn_1_988C, fx);
            Hu3DModelAttrReset(fx->mdl, 1);
            Hu3DModelAttrReset(fx->mdl, 0x40000002);
            Hu3DMotionTimeSet(fx->mdl, 0.0f);
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
        }
    }
}

static void fn_1_371C(s16 mode, s16 frameNo)
{
    M567Work *work;

    work = lbl_1_bss_4->data;
    fn_1_4164(&work->split);
}

static void fn_1_3758(OMOBJ *obj)
{
    M567Player *player;
    M567Work *work;
    s32 i;

    player = obj->data;
    work = lbl_1_bss_4->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->grp = GwPlayerConf[player->no].grp;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->type = GwPlayerConf[player->no].type;
    player->dif = GwPlayerConf[player->no].dif;
    player->obj = obj;
    work->player[player->no] = player;
    obj->mdlId[0] = CharModelCreate(player->charNo, 8);
    player->mdl = obj->mdlId[0];
    for (i = 0; i < 5; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_28[player->charNo][i]);
    }
    CharMotionSet(player->charNo, obj->mtnId[1]);
    CharModelAttrSet(player->charNo, 0x40000002);
    Hu3DModelLayerSet(obj->mdlId[0], 2);
    CharEffectLayerSet(4);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_3908;
}

static void fn_1_3908(OMOBJ *obj)
{
    M567Player *player;
    M567Work *work;

    player = obj->data;
    work = lbl_1_bss_4->data;
    if (work->unkCF4 != 0 && player->ctrl->state == 0xF) {
        if (player->type != 0) {
            fn_1_8F1C(player);
            return;
        }
        fn_1_8EC8(player);
    }
}

static void fn_1_3990(void)
{
}

static void fn_1_3994(OMOBJ *obj)
{
    M567Work *work;

    work = lbl_1_bss_4->data;
    fn_1_4680(&work->list, work->pool, 100);
    work->winSide = -1;
    obj->objFunc = fn_1_39F8;
}

static void fn_1_39F8(OMOBJ *obj)
{
    HuVecF pos;
    M567Work *work;
    M567Side *other;
    s32 hitA;
    s32 hitB;

    work = lbl_1_bss_4->data;
    hitA = fn_1_7084(&work->side[0]);
    hitB = fn_1_7084(&work->side[1]);
    if (hitA != 0 || hitB != 0) {
        if (hitA != 0) {
            if (hitB != 0) {
                work->winSide = frandmod(2);
            }
            else {
                work->winSide = 0;
            }
        }
        else if (hitB != 0) {
            work->winSide = 1;
        }
        if (work->side[0].state != 4 && work->side[0].state != 7 && work->side[0].state != 8) {
            work->side[0].state = 7;
        }
        if (work->side[1].state != 4 && work->side[1].state != 7 && work->side[1].state != 8) {
            work->side[1].state = 7;
        }
        other = &work->side[work->winSide ^ 1];
        if (other->unk1AA == 9) {
            other->unk1AA = other->unk1A6;
            other->unkAC = other->unkA0;
        }
    }
    fn_1_4404(&work->view[0], &pos);
    fn_1_8330(&work->side[0].hud, &pos);
    fn_1_4404(&work->view[1], &pos);
    fn_1_8330(&work->side[1].hud, &pos);
    fn_1_3EEC(&work->split);
    fn_1_47D0(&work->list);
}

static void fn_1_3B74(void)
{
}

static void fn_1_3B78(M567Work *work)
{
    s32 i;

    for (i = 0; i < 0x41; i++) {
        work->unkCF8[i] = -1;
    }
    for (i = 0; i < 9; i++) {
        work->unkD7A[i] = -1;
    }
    for (i = 0; i < 0x20; i++) {
        work->unkC44[i] = -1;
    }
}

static void fn_1_3BF8(M567Work *work)
{
    s16 light;

    light = Hu3DGLightCreate(0.0f, 4000.0f, 0.0f, 0.0f, -1.0f, -1.0f, 0x7F, 0x7F, 0x7F);
    Hu3DGLightInfinitytSet(light);
}

static void fn_1_3C80(M567Work *work)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DCameraCreate(lbl_1_camBit[i]);
        Hu3DCameraPerspectiveSet(lbl_1_camBit[i], 45.0f, 20.0f, 20000.0f, 0.6f);
        Hu3DCameraPosSet(lbl_1_camBit[i], 0.0f, 300.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 150.0f, 0.0f);
        fn_1_439C(&work->view[i], lbl_1_camBit[i]);
        work->view[i].angleX = lbl_1_data_254[i].orbit.x;
        work->view[i].angleY = lbl_1_data_254[i].orbit.y;
        work->view[i].dist = lbl_1_data_254[i].orbit.z;
        work->view[i].center.x = lbl_1_data_254[i].center.x;
        work->view[i].center.y = lbl_1_data_254[i].center.y;
        work->view[i].center.z = lbl_1_data_254[i].center.z;
    }
}

static void fn_1_3E94(M567Split *split)
{
    split->x = 640.0f;
    split->speed = 0.0f;
    split->mode = 0;
    fn_1_3EEC(split);
}

static void fn_1_3EEC(M567Split *split)
{
    s32 i;
    float aspect;

    i = 0;
    Hu3DCameraViewportSet(lbl_1_camBit[i], 0.0f, 0.0f, 16.0f + split->x, 480.0f, 0.0f, 1.0f);
    i++;
    Hu3DCameraViewportSet(lbl_1_camBit[i], split->x - 16.0f, 0.0f, 16.0f + (640.0f - split->x), 480.0f, 0.0f, 1.0f);
    i = 0;
    Hu3DCameraScissorSet(lbl_1_camBit[i], 0, 0, split->x - 1.0f, 480);
    i++;
    Hu3DCameraScissorSet(lbl_1_camBit[i], 1.0f + split->x, 0, (640.0f - split->x) - 1.0f, 480);
    i = 0;
    aspect = (0.9f * split->x) / 480.0f;
    if (aspect < 0.0f) {
        aspect = 0.0f;
    }
    Hu3DCameraPerspectiveSet(lbl_1_camBit[i], 45.0f, 20.0f, 20000.0f, aspect);
    i++;
}

static void fn_1_4164(M567Split *split)
{
}

static void fn_1_4168(M567Work *work)
{
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF pos = { 0.0f, 2000.0f, 2000.0f };
    HuVecF target = { 0.1f, 0.0f, 2000.0f };
    s16 bits;

    bits = lbl_1_camBit[0] | lbl_1_camBit[1];
    Hu3DShadowMultiCreate(45.0f, 20.0f, 20000.0f, bits);
    Hu3DShadowMultiPosSet(&pos, &up, &target, lbl_1_camBit[0]);
    pos.z *= -1.0f;
    target.z *= -1.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, lbl_1_camBit[1]);
}

static void fn_1_42A8(M567Work *work, s32 flip)
{
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF pos = { 0.0f, 2000.0f, -300.0f };
    HuVecF target = { 0.1f, 0.0f, -300.0f };

    Hu3DShadowCreate(45.0f, 20.0f, 20000.0f);
    if (flip != 0) {
        pos.z *= -1.0f;
        target.z *= -1.0f;
    }
    Hu3DShadowPosSet(&pos, &up, &target);
}

static void fn_1_439C(M567View *view, s16 cameraBit)
{
    view->center.x = 0.0f;
    view->center.y = 0.0f;
    view->center.z = 0.0f;
    view->angleX = 0.0f;
    view->angleY = 0.0f;
    view->dist = 3000.0f;
    view->cameraBit = cameraBit;
}

static void fn_1_4404(M567View *view, HuVecF *out)
{
    while (view->angleX > 360.0f) {
        view->angleX -= 360.0f;
    }
    while (view->angleX < 0.0f) {
        view->angleX += 360.0f;
    }
    while (view->angleY > 360.0f) {
        view->angleY -= 360.0f;
    }
    while (view->angleY < 0.0f) {
        view->angleY += 360.0f;
    }
    out->x = view->center.x + (view->dist * HuCos(view->angleY) * HuCos(view->angleX));
    out->y = view->center.y + (view->dist * HuSin(view->angleY));
    out->z = view->center.z + (view->dist * HuCos(view->angleY) * HuSin(view->angleX));
    Hu3DCameraPosSet(view->cameraBit, out->x, out->y, out->z, 0.0f, 1.0f, 0.0f, view->center.x, view->center.y, view->center.z);
}

static void fn_1_4680(M567List *list, M567ListNode *pool, s32 count)
{
    s32 i;

    list->used = NULL;
    list->free = pool;
    for (i = 0; i < count - 1; i++, pool++) {
        pool->prev = NULL;
        pool->next = pool + 1;
        pool->func = NULL;
        pool->data = NULL;
        pool->owner = list;
    }
    pool->prev = NULL;
    pool->next = NULL;
    pool->func = NULL;
    pool->data = NULL;
    pool->owner = list;
}

static M567ListNode *fn_1_4704(M567List *list, s32 (*func)(M567ListNode *node), void *data)
{
    M567ListNode *node;

    node = list->free;
    if (node != 0) {
        list->free = node->next;
        node->func = func;
        node->data = data;
        node->next = list->used;
        if (node->next != 0) {
            node->next->prev = node;
        }
        list->used = node;
    }
    return node;
}

static void fn_1_4758(M567ListNode *node)
{
    M567List *list;

    if (node != 0) {
        list = node->owner;
        if (node->prev != 0) {
            node->prev->next = node->next;
        }
        else {
            list->used = node->next;
        }
        if (node->next != 0) {
            node->next->prev = node->prev;
        }
        node->prev = NULL;
        node->next = list->free;
        node->func = NULL;
        list->free = node;
    }
}

static void fn_1_47D0(M567List *list)
{
    M567ListNode *node;
    M567ListNode *next;

    node = list->used;
    while (node != 0) {
        next = node->next;
        if (node->func != 0 && node->func(node) != 0) {
            fn_1_4758(node);
        }
        node = next;
    }
}

#define M567_MDL(idx)                                                                                               \
    if (work->unkCF8[idx] < 0) {                                                                                    \
        mdl = work->unkCF8[idx] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_12C[idx], 0x10000000, HEAP_MODEL)); \
    }                                                                                                               \
    else {                                                                                                          \
        mdl = Hu3DModelLink(work->unkCF8[idx]);                                                                     \
    }

static void fn_1_48B0(M567Work *work)
{
    s16 mdl;
    s32 j;
    s32 i;
    s32 k;
    s32 rnd;
    s32 cnt;
    s16 (*grid)[5];
    s32 unused;
    s16 pick[8][3];

    M567_MDL(8);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, lbl_1_camBit[0]);
    M567_MDL(9);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0xA);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0xB);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, lbl_1_camBit[0]);
    M567_MDL(0xC);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, lbl_1_camBit[0]);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0x17);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0x19);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0x1A);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0x3F);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    M567_MDL(0x40);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    M567_MDL(0x1D);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, lbl_1_camBit[0]);
    grid = work->side[0].grid;
    cnt = 0;
    rnd = frandmod(5);
    k = 0;
    unused = 0;
    for (i = 1; i < 9; i++) {
        for (j = 1; j < 4; j++) {
            if (grid[i][j] == -1) {
                pick[i - 1][j - 1] = frandmod(4);
                M567_MDL(pick[i - 1][j - 1] + 0xD);
                work->unkC44[cnt] = mdl;
                cnt++;
                Hu3DModelAttrSet(mdl, 1);
                Hu3DModelAttrSet(mdl, 0x40000002);
                Hu3DModelLayerSet(mdl, 0);
                Hu3DModelPosSet(mdl, 300.0f * (float)(j - 2), 0.0f, 2700.0f - (300.0f * (float)i));
                Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
                Hu3DModelAttrReset(mdl, 1);
            }
            M567_MDL(lbl_1_data_344[rnd][k]);
            k++;
            Hu3DModelAttrSet(mdl, 1);
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelLayerSet(mdl, 0);
            Hu3DModelPosSet(mdl, 300.0f * (float)(j - 2), 0.0f, 2700.0f - (300.0f * (float)i));
            Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
            Hu3DModelAttrReset(mdl, 1);
            work->mdlA[i - 1][j - 1] = mdl;
        }
    }
    for (j = 1; j < 4; j++) {
        M567_MDL(0x11);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelPosSet(mdl, 300.0f * (float)(j - 2), 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdl, 1);
        work->mdlC[j - 1] = mdl;
    }
    k = 0;
    for (i = 1; i < 9; i++) {
        for (j = 1; j < 4; j++) {
            if (grid[i][j] == -1) {
                M567_MDL(pick[i - 1][j - 1] + 0xD);
                work->unkC44[cnt] = mdl;
                cnt++;
                Hu3DModelAttrSet(mdl, 1);
                Hu3DModelAttrSet(mdl, 0x40000002);
                Hu3DModelLayerSet(mdl, 0);
                Hu3DModelPosSet(mdl, 300.0f * (float)-(j - 2), 0.0f, -2700.0f + (300.0f * (float)i));
                Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(mdl, 1);
            }
            M567_MDL(lbl_1_data_344[rnd][k]);
            k++;
            Hu3DModelAttrSet(mdl, 1);
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelLayerSet(mdl, 0);
            Hu3DModelPosSet(mdl, 300.0f * (float)-(j - 2), 0.0f, -2700.0f + (300.0f * (float)i));
            Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(mdl, 1);
            work->mdlB[i - 1][j - 1] = mdl;
        }
    }
}

static void fn_1_5BD4(s16 (*grid)[5])
{
    s16 tbl[9][5] = {
        { -1, 0, 0, 0, -1 },
        { -1, -1, 0, 0, -1 },
        { -1, 0, -1, 0, -1 },
        { -1, -1, -1, 0, -1 },
        { -1, 0, 0, -1, -1 },
        { -1, -1, 0, -1, -1 },
        { -1, 0, -1, -1, -1 },
        { -1, 0, 0, 0, -1 },
        { -1, 2, 2, 2, -1 },
    };
    s16 cnt[3];
    s16 starts[3] = { 1, 2, 4 };
    s32 pat;
    s32 mask;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        grid[0][i] = -1;
        grid[10][i] = -1;
    }
    for (i = 0; i < 5; i++) {
        grid[1][i] = tbl[7][i];
        grid[9][i] = tbl[8][i];
    }
    pat = starts[frandmod(3)];
    for (j = 0; j < 5; j++) {
        grid[2][j] = tbl[pat][j];
    }
    for (i = 3; i < 9; i++) {
        cnt[0] = 0;
        cnt[1] = 0;
        cnt[2] = 0;
        if (i >= 5) {
            for (j = i - 4; j < i; j++) {
                cnt[0] += grid[j][1] == 0;
                cnt[1] += grid[j][2] == 0;
                cnt[2] += grid[j][3] == 0;
            }
        }
        mask = 0;
        if (cnt[0] == 4) {
            mask += 1;
        }
        if (cnt[1] == 4) {
            mask += 2;
        }
        if (cnt[2] == 4) {
            mask += 4;
        }
        if (mask != 0 && i < 8) {
            if (pat != 0) {
                pat = 0;
                for (j = 0; j < 5; j++) {
                    grid[i][j] = tbl[pat][j];
                }
                i++;
            }
            pat = mask;
            for (j = 0; j < 5; j++) {
                grid[i][j] = tbl[pat][j];
            }
        }
        else {
            if (i == 8) {
                pat = fn_1_5FC0(pat);
            }
            else {
                pat = fn_1_5F04(pat);
            }
            for (j = 0; j < 5; j++) {
                grid[i][j] = tbl[pat][j];
            }
        }
    }
}

static s32 fn_1_5F04(s32 type)
{
    s32 tbl[3] = { 0, 2, 4 };
    s32 res;

    switch (type) {
        case 0:
            res = frandmod(6) + 1;
            break;
        case 1:
            res = tbl[frandmod(3)];
            break;
        case 4:
            res = frandmod(3);
            break;
        case 2:
        case 3:
        case 5:
        case 6:
            res = 0; // ORIGINAL BUG: other values leave res uninitialized
            break;
    }
    return res;
}

static s32 fn_1_5FC0(s32 type)
{
    s32 tblA[2] = { 0, 4 };
    s32 tblB[2] = { 0, 1 };
    s32 res;

    switch (type) {
        case 0:
            res = frandmod(6) + 1;
            break;
        case 1:
            res = tblA[frandmod(2)];
            break;
        case 4:
            res = tblB[frandmod(2)];
            break;
        case 2:
        case 3:
        case 5:
        case 6:
            res = 0; // ORIGINAL BUG: other values leave res uninitialized
            break;
    }
    return res;
}

static void fn_1_6094(s16 (*dst)[5], s16 (*src)[5])
{
    s32 i;
    s32 j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 5; j++) {
            dst[i][j] = src[i][j];
        }
    }
}

static void fn_1_60F8(M567Work *work)
{
    M567Player *others[3];
    M567Player *player;
    M567Player *tmp;
    M567SideFx *fx;
    s16 a;
    s16 b;
    s16 mdl;
    s32 n;
    s32 i;
    s32 cj;
    s32 ci;

    work->side[0].unk1A4 = 0;
    work->side[1].unk1A4 = 1;
    work->side[0].unk1A6 = 1;
    work->side[0].unk1A8 = 2;
    work->side[1].unk1A6 = 1;
    work->side[1].unk1A8 = 2;
    n = 0;
    for (i = 0; i < 4; i++) {
        player = work->player[i];
        if (player->grp == 0) {
            work->side[0].players[0] = player;
        }
        else {
            others[n] = player;
            n++;
        }
    }
    for (i = 0; i < 3; i++) {
        a = frandmod(3);
        b = frandmod(3);
        tmp = others[a];
        others[a] = others[b];
        others[b] = tmp;
    }
    for (i = 0; i < 3; i++) {
        work->side[1].players[i] = others[i];
    }
    work->side[0].players[0]->slot = 0;
    work->side[1].players[0]->slot = 0;
    work->side[1].players[1]->slot = 1;
    work->side[1].players[2]->slot = 2;
    work->side[0].players[0]->side = &work->side[0];
    work->side[1].players[0]->side = &work->side[1];
    work->side[1].players[1]->side = &work->side[1];
    work->side[1].players[2]->side = &work->side[1];
    work->side[0].view = &work->view[0];
    work->side[1].view = &work->view[1];
    fn_1_5BD4(work->side[0].grid);
    for (ci = 0; ci < 12; ci++) {
        for (cj = 0; cj < 5; cj++) {
            ((s16(*)[5])work->side[1].grid)[ci][cj] = ((s16(*)[5])work->side[0].grid)[ci][cj];
        }
    }
    player = work->side[0].players[0];
    M567_PLAYER_SET(player, 0.0f, 0.0f, 0.0f, 0.0f);
    M567_PLACE(player);
    M567_PLACE_ROT(player);
    for (i = 0; i < 3; i++) {
        player = work->side[1].players[i];
        M567_PLAYER_SET(player, 0.0f, 0.0f, 0.0f, 0.0f);
        M567_PLACE(player);
        M567_PLACE_ROT(player);
    }
    fx = (M567SideFx *)&work->side[0].pos;
    fn_1_69B4(fx, 0);
    fx->pos.x = 0.0f;
    fx->pos.y = 0.0f;
    fx->pos.z = 2400.0f;
    fx->rot.x = 0.0f;
    fx->rot.y = 180.0f;
    fx->rot.z = 0.0f;
    Hu3DModelPosSetV(fx->motMdl, &fx->pos);
    Hu3DModelRotSetV(fx->motMdl, &fx->rot);
    fx = (M567SideFx *)&work->side[1].pos;
    fn_1_69B4(fx, 1);
    fx->pos.x = 0.0f;
    fx->pos.y = 0.0f;
    fx->pos.z = -2400.0f;
    fx->rot.x = 0.0f;
    fx->rot.y = 0.0f;
    fx->rot.z = 0.0f;
    Hu3DModelPosSetV(fx->motMdl, &fx->pos);
    Hu3DModelRotSetV(fx->motMdl, &fx->rot);
    work->side[0].hud.ctrl[0].miniMdl = work->side[0].miniMdl[0];
    work->side[1].hud.ctrl[0].miniMdl = work->side[1].miniMdl[0];
    work->side[1].hud.ctrl[1].miniMdl = work->side[1].miniMdl[1];
    work->side[1].hud.ctrl[2].miniMdl = work->side[1].miniMdl[2];
    fn_1_7DB4(&work->side[0].hud, work->side[0].view, 0);
    fn_1_7DB4(&work->side[1].hud, work->side[1].view, 1);
    Hu3DModelHookSet(work->side[0].mdl, "m567-play0", work->side[0].players[0]->mdl);
    Hu3DModelHookSet(work->side[1].mdl, "m567-play3", work->side[1].players[0]->mdl);
    Hu3DModelHookSet(work->side[1].mdl, "m567-play1", work->side[1].players[1]->mdl);
    Hu3DModelHookSet(work->side[1].mdl, "m567-play2", work->side[1].players[2]->mdl);
    Hu3DModelHookSet(work->side[0].mdl, "m567-1pa_mini", work->side[0].miniMdl[0]);
    Hu3DModelHookSet(work->side[1].mdl, "m567-3pa_mini", work->side[1].miniMdl[0]);
    Hu3DModelHookSet(work->side[1].mdl, "m567-3pb_mini", work->side[1].miniMdl[1]);
    Hu3DModelHookSet(work->side[1].mdl, "m567-3pc_mini", work->side[1].miniMdl[2]);
    Hu3DModelHookSet(work->side[0].mdl, "m567-pum0", work->side[0].pumMdl[0]);
    Hu3DModelHookSet(work->side[1].mdl, "m567-pum3", work->side[1].pumMdl[0]);
    Hu3DModelHookSet(work->side[1].mdl, "m567-pum1", work->side[1].pumMdl[1]);
    Hu3DModelHookSet(work->side[1].mdl, "m567-pum2", work->side[1].pumMdl[2]);
    work->side[0].players[0]->ctrl = &work->side[0].hud.ctrl[0];
    work->side[1].players[0]->ctrl = &work->side[1].hud.ctrl[0];
    work->side[1].players[1]->ctrl = &work->side[1].hud.ctrl[1];
    work->side[1].players[2]->ctrl = &work->side[1].hud.ctrl[2];
    work->side[0].players[0]->pumMdl = work->side[0].pumMdl[0];
    work->side[1].players[0]->pumMdl = work->side[1].pumMdl[0];
    work->side[1].players[1]->pumMdl = work->side[1].pumMdl[1];
    work->side[1].players[2]->pumMdl = work->side[1].pumMdl[2];
    work->side[0].state = 0;
    work->side[1].state = 0;
    work->side[0].unk1B2 = 0x14;
    work->side[1].unk1B2 = 0x1E;
    M567_MDL(work->side[0].players[0]->charNo + 0x1E);
    work->side[0].hud.mdlA[0] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    for (i = 0; i < 3; i++) {
        M567_MDL(work->side[1].players[i]->charNo + 0x2B);
        work->side[1].hud.mdlA[i] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 6);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdl, 1);
    }
}

#define M567_MOT(slot, data)                                                                                        \
    if (work->unkD7A[slot] < 0) {                                                                                   \
        mot = work->unkD7A[slot] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_230[data], 0x10000000, HEAP_MODEL)); \
    }                                                                                                               \
    else {                                                                                                          \
        mot = work->unkD7A[slot];                                                                                   \
    }

static void fn_1_69B4(M567SideFx *fx, s32 idx)
{
    M567Work *work;
    s16 mdl;
    s16 mot;
    s32 i;
    s32 count;
    s32 n;

    work = lbl_1_bss_4->data;
    if (idx == 0) {
        M567_MDL(0x12);
        M567_MOT(1, 1);
        fx->mot[0] = mot;
        Hu3DMotionSet(mdl, mot);
        M567_MOT(2, 2);
        fx->mot[1] = mot;
        M567_MOT(3, 3);
        fx->mot[2] = mot;
        M567_MOT(4, 4);
        fx->mot[3] = mot;
    }
    else {
        M567_MDL(0x13);
        M567_MOT(5, 5);
        fx->mot[0] = mot;
        Hu3DMotionSet(mdl, mot);
        M567_MOT(6, 6);
        fx->mot[1] = mot;
        M567_MOT(7, 7);
        fx->mot[2] = mot;
        M567_MOT(8, 8);
        fx->mot[3] = mot;
    }
    fx->motMdl = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    if (idx != 0) {
        count = 3;
    }
    else {
        count = 1;
    }
    n = count;
    for (i = 0; i < n; i++) {
        M567_MDL(0x38);
        fx->miniMdl[i] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 2);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdl, 1);
        if (idx != 0) {
            M567_MDL(0x3E);
        }
        else {
            M567_MDL(0x3D);
        }
        fx->pumMdl[i] = mdl;
        M567_MOT(0, 0);
        Hu3DMotionSet(mdl, mot);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 2);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdl, 1);
    }
    M567_MDL(0x1C);
    fx->mdl = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
}

// NONMATCHING: float temp t kept in f31 between fsubs and fmuls
static s32 fn_1_7084(M567Side *side)
{
    s32 hit = 0;
    s16 pans[3] = { 0x20, 0x40, 0x60 };
    M567Work *work;
    s32 i;
    s32 cnt;
    float t;

    work = lbl_1_bss_4->data;
    if (work->unkCF6 != 0) {
        if (side->unk1A4 != 0) {
            side->view->center.x = 0.5f * side->pos.x;
            side->view->center.z = 250.0f + side->pos.z;
        }
        else {
            side->view->center.x = 0.5f * side->pos.x;
            side->view->center.z = side->pos.z - 250.0f;
        }
    }
    switch (side->state) {
        case 1:
            side->unk1B0 = 0;
            cnt = side->unk1A4 != 0 ? 3 : 1;
            for (i = 0; i < cnt; i++) {
                side->players[i]->ctrl->state = 0xA;
                side->players[i]->aiState = 0;
            }
            if (work->unkCF4 != 0) {
                if (side->unk1A4 == 0) {
                    if (lbl_1_data_434[0] < 0) {
                        lbl_1_data_434[0] = HuAudFXPlayPan(0x8F1, 0x30);
                    }
                }
                else if (lbl_1_data_434[1] < 0) {
                    lbl_1_data_434[1] = HuAudFXPlayPan(0x8F2, 0x50);
                }
            }
            side->hud.state = 2;
            fn_1_959C(side->grid, side->unk1A6, side->unk1A8);
            side->state++;
            // fallthrough
        case 2:
            cnt = side->unk1A4 != 0 ? 3 : 1;
            for (i = 0; i < cnt; i++) {
                if (side->players[i]->ctrl->state != 0x3C) {
                    break;
                }
            }
            if (i == cnt) {
                if (side->unk1A4 == 0) {
                    if (lbl_1_data_434[0] >= 0) {
                        HuAudFXStop(lbl_1_data_434[0]);
                        lbl_1_data_434[0] = -1;
                    }
                }
                else if (lbl_1_data_434[1] >= 0) {
                    HuAudFXStop(lbl_1_data_434[1]);
                    lbl_1_data_434[1] = -1;
                }
                side->state++;
                side->hud.cur = 0;
            }
            break;
        case 3:
            side->unk1AA = side->unk1A6 + side->players[side->hud.cur]->ctrl->dRow;
            side->unk1AC = side->unk1A8 + side->players[side->hud.cur]->ctrl->dCol;
            if (side->grid[side->unk1AA][side->unk1AC] != 0 && side->grid[side->unk1AA][side->unk1AC] != 2) {
                side->unk1AA = side->unk1A6;
                side->unk1AC = side->unk1A8;
                if (side->unk1A4 == 0) {
                    omVibrate(side->players[0]->no, 0x19, 4, 2);
                }
                else {
                    omVibrate(side->players[0]->no, 0x19, 4, 2);
                    omVibrate(side->players[1]->no, 0x19, 4, 2);
                    omVibrate(side->players[2]->no, 0x19, 4, 2);
                }
                i = side->hud.cur;
                Hu3DModelAttrReset(side->hud.mdlB[i], 1);
                Hu3DModelPosSetV(side->hud.mdlB[i], &side->hud.objPos[i]);
                Hu3DModelRotSetV(side->hud.mdlB[i], &side->hud.rot);
                if (side->unk1A4 == 0) {
                    HuAudFXPlayPan(0x8F9, 0x30);
                }
                else {
                    HuAudFXPlayPan(0x8FA, 0x50);
                }
            }
            if (side->unk1A4 == 0) {
                side->unk98 = (300.0f * (float)side->unk1A8) - 600.0f;
                side->unkA0 = 2700.0f + (300.0f * (float)-side->unk1A6);
                side->unkA4 = (300.0f * (float)side->unk1AC) - 600.0f;
                side->unkAC = 2700.0f + (300.0f * (float)-side->unk1AA);
                HuAudFXPlayPan(0x8F5, pans[side->unk1AC - 1]);
            }
            else {
                side->unk98 = 600.0f + (300.0f * (float)-side->unk1A8);
                side->unkA0 = (300.0f * (float)side->unk1A6) - 2700.0f;
                side->unkA4 = 600.0 + (300.0 * (double)-side->unk1AC);
                side->unkAC = (300.0f * (float)side->unk1AA) - 2700.0f;
                HuAudFXPlayPan(0x8F7, pans[side->unk1AC - 1]);
            }
            if (side->unk1AA == 9) {
                hit = 1;
            }
            side->state++;
            side->unk1B0 = 0;
            Hu3DMotionShiftSet(side->mdl, side->mot[1], 0.0f, 5.0f, 0);
            fn_1_4704(&work->list, fn_1_979C, &side->pos);
            break;
        case 4:
            side->unk1B0++;
            if (side->unk1B0 == side->unk1B2) {
                side->unk1A6 = side->unk1AA;
                side->unk1A8 = side->unk1AC;
                if (work->unkCF4 != 0) {
                    side->state++;
                }
                else {
                    side->state = 7;
                }
                Hu3DModelAttrSet(side->hud.mdlB[side->hud.cur], 1);
            }
            if (side->unk1A4 != 0) {
                if (side->unk1B0 < 0x11) {
                    t = 0.0f;
                }
                else if (side->unk1B0 < 0x1C) {
                    t = ((float)side->unk1B0 - 16.0f) / 11.0f;
                }
                else {
                    t = 1.0f;
                }
                if (side->unk1B0 == 0x1C) {
                    fn_1_4704(&work->list, fn_1_988C, &side->pos);
                    Hu3DModelAttrReset(side->fxMdl, 1);
                    Hu3DModelAttrReset(side->fxMdl, 0x40000002);
                    Hu3DMotionTimeSet(side->fxMdl, 0.0f);
                    Hu3DModelPosSetV(side->fxMdl, &side->pos);
                    HuAudFXPlayPan(0x8F8, pans[side->unk1AC - 1]);
                }
                if (side->unk1AA == 9 && side->unk1B0 == 0x16) {
                    Hu3DModelAttrReset(work->unkCF8[0x19], 0x40000002);
                    Hu3DModelAttrReset(work->unkCF8[0x1A], 0x40000002);
                }
            }
            else {
                if (side->unk1B0 < 0xB) {
                    t = 0.0f;
                }
                else if (side->unk1B0 < 0x13) {
                    t = (float)side->unk1B0 - 10.0f;
                    t = t * 0.125f;
                }
                else {
                    t = 1.0f;
                }
                if (side->unk1B0 == 0x13) {
                    fn_1_4704(&work->list, fn_1_988C, &side->pos);
                    Hu3DModelAttrReset(side->fxMdl, 1);
                    Hu3DModelAttrReset(side->fxMdl, 0x40000002);
                    Hu3DMotionTimeSet(side->fxMdl, 0.0f);
                    Hu3DModelPosSetV(side->fxMdl, &side->pos);
                    HuAudFXPlayPan(0x8F6, pans[side->unk1AC - 1]);
                }
                if (side->unk1AA == 9 && side->unk1B0 == 0xF) {
                    Hu3DModelAttrReset(work->unkCF8[0x19], 0x40000002);
                    Hu3DModelAttrReset(work->unkCF8[0x1A], 0x40000002);
                }
            }
            side->pos.x = (side->unk98 * (1.0f - t)) + (side->unkA4 * t);
            side->pos.z = (side->unkA0 * (1.0f - t)) + (side->unkAC * t);
            Hu3DModelPosSetV(side->mdl, &side->pos);
            break;
        case 5:
            side->players[side->hud.cur]->ctrl->state = 0x46;
            side->state++;
            // fallthrough
        case 6:
            if (side->players[side->hud.cur]->ctrl->state == 1) {
                side->hud.cur++;
                cnt = side->unk1A4 != 0 ? 3 : 1;
                if (side->hud.cur == cnt) {
                    side->state = 1;
                }
                else {
                    side->state = 9;
                }
            }
            break;
        case 7:
            cnt = side->unk1A4 != 0 ? 3 : 1;
            for (i = 0; i < cnt; i++) {
                side->players[i]->ctrl->state = 0x46;
            }
            Hu3DMotionShiftSet(side->mdl, side->mot[0], 0.0f, 5.0f, 0x40000001);
            if (side->unk1A4 == 0) {
                if (lbl_1_data_434[0] >= 0) {
                    HuAudFXStop(lbl_1_data_434[0]);
                    lbl_1_data_434[0] = -1;
                }
            }
            else if (lbl_1_data_434[1] >= 0) {
                HuAudFXStop(lbl_1_data_434[1]);
                lbl_1_data_434[1] = -1;
            }
            side->state++;
            break;
        case 9:
            side->unk1B0 = 0;
            side->state++;
            // fallthrough
        case 10:
            side->unk1B0++;
            if (side->unk1B0 == 0x1E) {
                side->state = 3;
            }
            break;
    }
    return hit;
}

static void fn_1_7DB4(M567Hud *hud, M567View *view, s16 idx)
{
    M567Work *work;
    s16 mdl;
    s32 n;
    s32 i;

    work = lbl_1_bss_4->data;
    hud->view = view;
    hud->idx = idx;
    if (idx == 0) {
        M567_MDL(0x14);
    }
    else {
        M567_MDL(0x15);
    }
    hud->mdl = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, hud->view->cameraBit);
    Hu3DModelAttrReset(mdl, 1);
    if (idx == 0) {
        hud->pulse[0].tint = &Hu3DData[mdl].hsf->material[3];
        hud->pulse[1].tint = &Hu3DData[mdl].hsf->material[4];
    }
    else {
        hud->pulse[0].tint = &Hu3DData[mdl].hsf->material[6];
        hud->pulse[1].tint = &Hu3DData[mdl].hsf->material[5];
        hud->pulse[2].tint = &Hu3DData[mdl].hsf->material[7];
    }
    n = idx == 0 ? 1 : 3;
    for (i = 0; i < n; i++) {
        M567_MDL(0x18);
        hud->mdlB[i] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 6);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, hud->view->cameraBit);
        if (idx == 0) {
            M567_MDL(0x39);
        }
        else {
            M567_MDL(i + 0x3A);
        }
        hud->mdlC[i] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelLayerSet(mdl, 6);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, hud->view->cameraBit);
        Hu3DModelAttrReset(mdl, 1);
        fn_1_8794(&hud->ctrl[i], idx);
    }
    if (idx == 0) {
        Hu3DModelHookSet(hud->mdl, "slot04-1pa", hud->ctrl[0].mdl);
    }
    else {
        Hu3DModelHookSet(hud->mdl, "m567-3pa", hud->ctrl[0].mdl);
        Hu3DModelHookSet(hud->mdl, "m567-3pb", hud->ctrl[1].mdl);
        Hu3DModelHookSet(hud->mdl, "m567-3pc", hud->ctrl[2].mdl);
    }
    hud->scr.x = 288.0f;
    hud->scr.y = 500.0f;
    hud->scr.z = 494.0f;
    hud->state = 0;
    hud->flag = 0;
}

static void fn_1_8330(M567Hud *hud, HuVecF *pos)
{
    HuVecF p;
    M567Work *work;
    M567View *view;
    s32 n;
    s32 i;

    work = lbl_1_bss_4->data;
    view = hud->view;
    Hu3D2Dto3D(&hud->scr, view->cameraBit, &p);
    hud->rot.x = -view->angleY;
    hud->rot.y = 90.0f - view->angleX;
    hud->rot.z = 0.0f;
    Hu3DModelPosSetV(hud->mdl, &p);
    Hu3DModelRotSetV(hud->mdl, &hud->rot);
    if (hud->idx != 0) {
        Hu3DModelObjPosGet(hud->mdl, "m567-3pa", &hud->objPos[0]);
        Hu3DModelObjPosGet(hud->mdl, "m567-3pb", &hud->objPos[1]);
        Hu3DModelObjPosGet(hud->mdl, "m567-3pc", &hud->objPos[2]);
    }
    else {
        Hu3DModelObjPosGet(hud->mdl, "slot04-1pa", &hud->objPos[0]);
    }
    n = hud->idx != 0 ? 3 : 1;
    for (i = 0; i < n; i++) {
        fn_1_89F4(&hud->ctrl[i]);
    }
    if (hud->flag == 0) {
        for (i = 0; i < n; i++) {
            Hu3DModelPosSetV(hud->mdlA[i], &hud->objPos[i]);
            Hu3DModelRotSetV(hud->mdlA[i], &hud->rot);
            Hu3DModelPosSetV(hud->mdlC[i], &hud->objPos[i]);
            Hu3DModelRotSetV(hud->mdlC[i], &hud->rot);
        }
    }
    if (hud->idx == 0) {
        switch (hud->state) {
            case 0:
                hud->timer = 0;
                hud->state++;
                break;
            case 2:
                fn_1_4704(&work->list, fn_1_98F0, &hud->pulse[0]);
                hud->pulse[0].state = 0;
                hud->state++;
                // fallthrough
            case 3:
                hud->timer++;
                if (hud->timer == 0xF) {
                    fn_1_4704(&work->list, fn_1_98F0, &hud->pulse[1]);
                    hud->pulse[1].state = 0;
                    hud->state = 0;
                }
                break;
        }
    }
    else {
        switch (hud->state) {
            case 0:
                hud->timer = 0;
                hud->state++;
                break;
            case 2:
                fn_1_4704(&work->list, fn_1_98F0, &hud->pulse[0]);
                hud->pulse[0].state = 0;
                hud->state++;
                // fallthrough
            case 3:
                hud->timer++;
                if (hud->timer == 5) {
                    fn_1_4704(&work->list, fn_1_98F0, &hud->pulse[1]);
                    hud->pulse[1].state = 0;
                    hud->state++;
                }
                break;
            case 4:
                hud->timer++;
                if (hud->timer == 0xA) {
                    fn_1_4704(&work->list, fn_1_98F0, &hud->pulse[2]);
                    hud->pulse[2].state = 0;
                    hud->state = 0;
                }
                break;
        }
    }
}

static void fn_1_8794(M567Ctrl *ctrl, s32 idx)
{
    M567Work *work;
    s16 mdl;

    work = lbl_1_bss_4->data;
    M567_MDL(0x16);
    ctrl->mdl = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    M567_MDL(0x1B);
    ctrl->mdl2 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    ctrl->state = 0;
    ctrl->timer = 0;
    ctrl->mat = Hu3DData[ctrl->mdl].hsf->material;
    ctrl->mat->color[0] = 0x7F;
    ctrl->mat->color[1] = 0x7F;
    ctrl->mat->color[2] = 0x7F;
    ctrl->mode = 0;
    ctrl->frame = 0;
    ctrl->frameMax = 0x3C;
    ctrl->step = 0x14;
    ctrl->idx = idx;
}

static void fn_1_89F4(M567Ctrl *ctrl)
{
    s32 se[2] = { 0x8F3, 0x8F4 };
    s16 pan[2] = { 0x30, 0x50 };
    s32 v;
    float t;

    switch (ctrl->state) {
        case 0x0:
            ctrl->mode = 0;
            ctrl->state++;
            break;
        case 0xA:
            ctrl->mat->color[0] = 0x7F;
            ctrl->mat->color[1] = 0x7F;
            ctrl->mat->color[2] = 0x7F;
            ctrl->timer = 0;
            ctrl->state++;
            // fallthrough
        case 0xB:
            ctrl->timer++;
            if (ctrl->timer == 5) {
                ctrl->state++;
            }
            break;
        case 0xC:
            ctrl->mode = 1;
            ctrl->timer = 0;
            ctrl->state++;
            // fallthrough
        case 0xD:
            ctrl->timer++;
            if (ctrl->timer == 0x19) {
                ctrl->state++;
            }
            break;
        case 0xE:
            ctrl->mat->color[0] = 0xFF;
            ctrl->mat->color[1] = 0xFF;
            ctrl->mat->color[2] = 0xFF;
            ctrl->state++;
            break;
        case 0x14:
            if (ctrl->frame < ctrl->step) {
                ctrl->target = ctrl->step;
                ctrl->state = 0x1E;
                ctrl->dCol = 1;
                ctrl->dRow = 0;
            }
            else if (ctrl->frame < ctrl->step * 2) {
                ctrl->target = ctrl->step * 2;
                ctrl->state = 0x28;
                ctrl->dCol = -1;
                ctrl->dRow = 0;
            }
            else {
                ctrl->target = ctrl->step * 2;
                ctrl->state = 0x32;
                ctrl->dCol = 0;
                ctrl->dRow = 1;
            }
            break;
        case 0x1E:
        case 0x28:
            if (ctrl->frame >= ctrl->target) {
                ctrl->frame = ctrl->target;
                ctrl->mode = 0;
                ctrl->state = 0x3C;
                HuAudFXPlayPan(se[ctrl->idx], pan[ctrl->idx]);
            }
            break;
        case 0x32:
            if (ctrl->frame < ctrl->target) {
                ctrl->frame = 0;
                ctrl->mode = 0;
                ctrl->state = 0x3C;
                HuAudFXPlayPan(se[ctrl->idx], pan[ctrl->idx]);
            }
            break;
        case 0x46:
            ctrl->timer = 0;
            ctrl->state++;
            // fallthrough
        case 0x47:
            ctrl->timer++;
            if (ctrl->timer == 5) {
                ctrl->state = 0;
            }
            t = 1.0f - ((float)ctrl->timer / 5.0f);
            v = 128.0f * t;
            ctrl->mat->color[0] = v + 0x7F;
            ctrl->mat->color[1] = v + 0x7F;
            ctrl->mat->color[2] = v + 0x7F;
            break;
        case 0x50:
            ctrl->mat->color[0] = 0x7F;
            ctrl->mat->color[1] = 0x7F;
            ctrl->mat->color[2] = 0x7F;
            ctrl->state++;
            break;
        case 0x51:
            break;
    }
    fn_1_8DE0(ctrl);
    t = Hu3DMotionTimeGet(ctrl->mdl);
    Hu3DMotionTimeSet(ctrl->miniMdl, t);
}

static void fn_1_8DE0(M567Ctrl *anim)
{
    float t;

    switch (anim->mode) {
        case 0:
            break;
        case 1:
            anim->frame++;
            anim->frame %= anim->frameMax;
            break;
    }
    t = (60.0f * anim->frame) / anim->frameMax;
    Hu3DMotionTimeSet(anim->mdl, t);
}

static void fn_1_8EC8(M567Player *player)
{
    if (HuPadBtnDown[player->padNo] & 0x100) {
        fn_1_92B0(player);
    }
}

static void fn_1_8F1C(M567Player *player)
{
    s32 range[2][4] = { { 50, 30, 20, 10 }, { 60, 40, 25, 15 } };
    s32 base[2][4] = { { 30, 30, 20, 10 }, { 30, 40, 25, 15 } };
    s32 prob[4][4] = { { 45, 65, 75, 85 }, { 45, 65, 75, 85 }, { 45, 60, 75, 80 }, { 45, 55, 75, 75 } };
    s32 v;

    switch (player->aiState) {
        case 0:
            player->aiWait = base[player->grp][player->dif] + frandmod(range[player->grp][player->dif]);
            player->aiTimer = 0;
            player->aiState++;
            // fallthrough
        case 1:
            player->aiTimer++;
            if (player->aiTimer == player->aiWait) {
                player->aiState++;
            }
            break;
        case 2:
            v = player->grp + player->slot;
            if (frandmod(100) < prob[v][player->dif]) {
                player->aiDir = player->side->lane[player->slot];
            }
            else {
                player->aiDir = (player->side->lane[player->slot] + frandmod(2) + 1) % 3;
            }
            player->aiState++;
            break;
        case 3:
            switch (player->aiDir) {
                case 0:
                    if (player->ctrl->frame > player->ctrl->step * 2) {
                        fn_1_92B0(player);
                        player->aiState++;
                    }
                    break;
                case 1:
                    if (player->ctrl->frame <= player->ctrl->step && player->ctrl->frame > 0) {
                        fn_1_92B0(player);
                        player->aiState++;
                    }
                    break;
                case 2:
                    if (player->ctrl->frame <= player->ctrl->step * 2 && player->ctrl->frame > player->ctrl->step) {
                        fn_1_92B0(player);
                        player->aiState++;
                    }
                    break;
            }
            break;
    }
}

// NONMATCHING: inlined fn_1_4704 return value gets an extra register (saves r23 vs r25)
static void fn_1_92B0(M567Player *player)
{
    M567Work *work;
    M567Ctrl *ctrl;
    M567Hud *hud;
    s32 slot;

    work = lbl_1_bss_4->data;
    ctrl = player->ctrl;
    hud = &player->side->hud;
    slot = player->slot;
    if (fn_1_4704(&work->list, fn_1_9828, ctrl) != 0) {
        Hu3DModelPosSet(ctrl->mdl2, hud->objPos[slot].x, hud->objPos[slot].y, hud->objPos[slot].z - 2.0f);
        Hu3DModelRotSetV(ctrl->mdl2, &hud->rot);
        Hu3DModelAttrReset(ctrl->mdl2, 1);
        Hu3DModelAttrReset(ctrl->mdl2, 0x40000002);
        Hu3DMotionTimeSet(ctrl->mdl2, 0.0f);
    }
    if (fn_1_4704(&work->list, fn_1_9470, player) != 0) {
        player->motState = 0;
    }
    if (player->grp == 0) {
        hud->pulse[0].state++;
        hud->pulse[1].state++;
    }
    else {
        hud->pulse[slot].state++;
    }
    omVibrate(player->no, 0xC, 6, 6);
    ctrl->state = 0x14;
}

static s32 fn_1_9470(M567ListNode *node)
{
    s32 done;
    M567Player *player;

    done = 0;
    player = node->data;
    switch (player->motState) {
        case 0:
            CharModelAttrReset(player->charNo, 0x40000002);
            Hu3DModelAttrReset(player->pumMdl, 0x40000002);
            player->motState++;
            // fallthrough
        case 1:
            if (CharMotionEndCheck(player->charNo) != 0) {
                CharModelAttrSet(player->charNo, 0x40000004);
                Hu3DModelAttrSet(player->pumMdl, 0x40000004);
                player->motState++;
            }
            break;
        case 2:
            if (CharMotionEndCheck(player->charNo) != 0) {
                CharModelAttrReset(player->charNo, 0x40000004);
                Hu3DModelAttrReset(player->pumMdl, 0x40000004);
                CharModelAttrSet(player->charNo, 0x40000002);
                Hu3DModelAttrSet(player->pumMdl, 0x40000002);
                done = 1;
            }
            break;
    }
    return done;
}

static void fn_1_959C(s16 (*grid)[5], s16 row, s16 col)
{
    s32 i;
    s32 d;
    s32 v;

    for (i = 0; i < 3; i++) {
        if (grid[row + 1][col] == 0 || grid[row + 1][col] == 2) {
            grid[11][i] = 0;
            if (row < 8) {
                row++;
            }
        }
        else {
            d = fn_1_9694(grid, row, col);
            if (d < 0) {
                v = 2;
            }
            else {
                v = 1;
            }
            grid[11][i] = v;
            col += d;
        }
    }
}

static s32 fn_1_9694(s16 (*grid)[5], s16 row, s16 col)
{
    s32 c1;
    s32 c0;
    s32 i;
    s32 res;

    c1 = col + 1;
    c0 = col - 1;
    if (grid[row][c0] == -1) {
        return 1;
    }
    if (grid[row][c1] == -1) {
        return -1;
    }
    for (i = row + 1; i < 9; i++) {
        if (grid[i][c0] == -1) {
            return 1;
        }
        if (grid[i][c1] == -1) {
            return -1;
        }
    }
    if ((s32)frandmod(2) != 0) {
        res = 1;
    }
    else {
        res = -1;
    }
    return res;
}

static s32 fn_1_979C(M567ListNode *node)
{
    s32 done;
    M567MotWatch *watch;

    done = 0;
    watch = node->data;
    if (watch->watchMot == Hu3DMotionIDGet(watch->mdl) && Hu3DMotionEndCheck(watch->mdl) != 0) {
        Hu3DMotionSet(watch->mdl, watch->nextMot);
        Hu3DModelAttrSet(watch->mdl, 0x40000001);
        done = 1;
    }
    return done;
}

static s32 fn_1_9828(M567ListNode *node)
{
    s32 done;
    M567HideFx *fx;

    done = 0;
    fx = node->data;
    if (Hu3DMotionEndCheck(fx->mdl) != 0) {
        Hu3DModelAttrSet(fx->mdl, 1);
        done = 1;
    }
    return done;
}

static s32 fn_1_988C(M567ListNode *node)
{
    s32 done;
    M567SideFx *fx;

    done = 0;
    fx = node->data;
    if (Hu3DMotionEndCheck(fx->mdl) != 0) {
        Hu3DModelAttrSet(fx->mdl, 1);
        done = 1;
    }
    return done;
}

static s32 fn_1_98F0(M567ListNode *node)
{
    float s;
    float t;
    s32 done;
    u8 r;
    u8 g;
    M567PulseFx *fx;

    done = 0;
    fx = node->data;
    switch (fx->state) {
        case 0:
            fx->timer = 0;
            fx->state++;
            // fallthrough
        case 1:
            fx->timer++;
            fx->timer %= 30;
            t = fx->timer / 30.0f;
            s = HuSin(180.0f * t);
            r = 150.0f + (94.0f * s);
            g = 100.0f + (100.0f * s);
            fx->tint->color[0] = r;
            fx->tint->color[1] = g;
            fx->tint->color[2] = 0;
            break;
        case 2:
            fx->timer++;
            if (fx->timer == 0x1E) {
                done = 1;
            }
            t = fx->timer / 30.0f;
            s = HuSin(180.0f * t);
            r = 150.0f + (94.0f * s);
            g = 100.0f + (100.0f * s);
            fx->tint->color[0] = r;
            fx->tint->color[1] = g;
            fx->tint->color[2] = 0;
            break;
    }
    return done;
}

#include "REL/m504dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "math.h"
#include "string.h"

#define M504_ABSF(x) ((x) >= 0.0f ? (x) : -(x))
#define M504_WRAPF(a) ((a) > 180.0f ? (a) - 360.0f : ((a) <= -180.0f ? 360.0f + (a) : (a)))
#define M504_ATAN(y, x) (180.0 * (atan2((y), (x)) / 3.141592653589793))

extern M504Game *lbl_1_bss_0;

M504Node lbl_1_bss_7810;

// other units of this module (TODO(shared header): move into include/REL/m504dll.h)
extern s32 fn_1_4030(M504Stage *stage, Vec *pos, float radius, Vec *out, s32 flag, s16 *wallIdx, s16 *side);
extern s32 fn_1_5EC(s32 seNo);
extern void fn_1_B1AC(M504Wanwan *ww);
#ifdef TARGET_PC
/* PORT: the original player.c declares fn_1_B43C with radius third, but wanwan.c defines it with radius last.
 * Harmless on PPC and on ARM (radius travels in an FP register either way), but on a stack ABI (x86 host) the
 * arguments land in the wrong slots. Call the real signature; the MWCC path below is unchanged. */
extern s32 fn_1_B43C(M504Wanwan *ww, Vec *target, Vec *out, s32 flag, float radius);
#define fn_1_B43C(ww, target, radius, out, flag) (fn_1_B43C)((ww), (target), (out), (flag), (radius))
#else
extern s32 fn_1_B43C(M504Wanwan *ww, Vec *target, float radius, Vec *out, s32 flag);
#endif
extern s32 fn_1_B52C(M504Wanwan *ww, Vec *out);
extern void fn_1_B828(M504Input *input, s32 idx, M504Char *chr);
extern void fn_1_B898(M504Input *input);
extern void fn_1_B8D8(M504Input *input);
extern s32 lbl_1_data_45E0[4];

void fn_1_5934(M504Char *chr, s32 idx, M504Slot *slot);
void fn_1_5E1C(M504Char *chr);
s32 fn_1_5EC8(M504Char *chr);
s32 fn_1_5F58(M504Char *chr);
void fn_1_613C(M504Char *chr);
float fn_1_68E8(float start, float end, float t);
void fn_1_6A04(M504Char *chr);
void fn_1_6AA0(M504Char *chr);
void fn_1_7710(M504Char *chr);
void fn_1_85AC(M504Char *chr);
void fn_1_8A40(M504Char *chr);
void fn_1_91B0(M504Char *chr);
void fn_1_9334(M504Char *chr);

M504WallTable lbl_1_data_A8 = {
    {
        { 17, 0, { -425.0f, 0.0f, 1701.0f }, { -350.0f, 0.0f, 2075.0f }, 0 },
        { -1, 1, { 320.0f, 0.0f, 2350.0f }, { 60.0f, 0.0f, 0.0f }, 0 },
        { 15, 0, { 25.0f, 0.0f, 400.0f }, { 250.0f, 0.0f, 600.0f }, 0 },
        { 16, 0, { -300.0f, 0.0f, 1050.0f }, { 25.0f, 0.0f, 1450.0f }, 0 },
        { -1, 0, { 0.0f, 0.0f, 1750.0f }, { 250.0f, 0.0f, 2150.0f }, 0 },
        { 18, 1, { -50.0f, 0.0f, 2800.0f }, { 194.0f, 0.0f, 0.0f }, 0 },
        { -1, 0, { -400.0f, 0.0f, 1050.0f }, { -200.0f, 0.0f, 1450.0f }, 1 },
        { -1, 0, { 250.0f, 0.0f, 400.0f }, { 400.0f, 0.0f, 600.0f }, 1 },
        { -1, 0, { 250.0f, 0.0f, 1750.0f }, { 400.0f, 0.0f, 2150.0f }, 1 },
        { -1, 0, { -400.0f, 0.0f, 2719.0f }, { -244.0f, 0.0f, 2880.0f }, 1 },
    },
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0 },
};

u32 lbl_1_data_204[13][12] = {
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C002B, 0x008C0017, 0x008C0018, 0x008C001A, 0x0087005F, 0x0087005C, 0x008C002F, 0x008C0031, 0x008C002C },
    { 0x00330000, 0x00330001, 0x00330002, 0x0033002B, 0x00330017, 0x00330018, 0x0033001A, 0x002E005F, 0x002E005C, 0x0033002F, 0x00330031, 0x0033002C },
    { 0x00B70000, 0x00B70001, 0x00B70002, 0x00B7002B, 0x00B70017, 0x00B70018, 0x00B7001A, 0x00B2005F, 0x00B2005C, 0x00B7002F, 0x00B70031, 0x00B7002C },
    { 0x00ED0000, 0x00ED0001, 0x00ED0002, 0x00ED002B, 0x00ED0017, 0x00ED0018, 0x00ED001A, 0x00E8005F, 0x00E8005C, 0x00ED002F, 0x00ED0031, 0x00ED002C },
    { 0x00E60000, 0x00E60001, 0x00E60002, 0x00E6002B, 0x00E60017, 0x00E60018, 0x00E6001A, 0x00E1005F, 0x00E1005C, 0x00E6002F, 0x00E60031, 0x00E6002C },
    { 0x00170000, 0x00170001, 0x00170002, 0x0017002B, 0x00170017, 0x00170018, 0x0017001A, 0x0012005F, 0x0012005C, 0x0017002F, 0x00170031, 0x0017002C },
    { 0x00E00000, 0x00E00001, 0x00E00002, 0x00E0002B, 0x00E00017, 0x00E00018, 0x00E0001A, 0x00DB005F, 0x00DB005C, 0x00E0002F, 0x00E00031, 0x00E0002C },
    { 0x002D0000, 0x002D0001, 0x002D0002, 0x002D002B, 0x002D0017, 0x002D0018, 0x002D001A, 0x0028005F, 0x0028005C, 0x002D002F, 0x002D0031, 0x002D002C },
    { 0x00C90000, 0x00C90001, 0x00C90002, 0x00C9002B, 0x00C90017, 0x00C90018, 0x00C9001A, 0x00C4005F, 0x00C4005C, 0x00C9002F, 0x00C90031, 0x00C9002C },
    { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B0002B, 0x00B00017, 0x00B00018, 0x00B0001A, 0x009C005F, 0x009C005C, 0x00B0002F, 0x00B00031, 0x00B0002C },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C002B, 0x008C0017, 0x008C0018, 0x008C001A, 0x0087005F, 0x0087005C, 0x008C002F, 0x008C0031, 0x008C002C },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C002B, 0x008C0017, 0x008C0018, 0x008C001A, 0x0087005F, 0x0087005C, 0x008C002F, 0x008C0031, 0x008C002C },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C002B, 0x008C0017, 0x008C0018, 0x008C001A, 0x0087005F, 0x0087005C, 0x008C002F, 0x008C0031, 0x008C002C },
};

Vec lbl_1_data_474 = { 800.0f, 4000.0f, 1500.0f };
Vec lbl_1_data_480 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_48C = { 0.0f, 0.0f, 0.0f };

void fn_1_5934(M504Char *chr, s32 idx, M504Slot *slot)
{
    OMOBJ *obj;
    M504Game *game;
    s16 mdl;
    u16 i;
    char *hook;

    game = slot->game;
    obj = NULL;
    memset(chr, 0, sizeof(M504Char));
    chr->slot = slot;
    chr->playerNo = idx;
    chr->grp = GwPlayerConf[chr->playerNo].grp;
    chr->charNo = GwPlayerConf[chr->playerNo].charNo;
    obj = omAddObjEx(game->objman, 0x64, 1, 0xC, -1, NULL);
    chr->obj = obj;
    chr->stopFlag = 0;
    *obj->mdlId = CharModelCreate(chr->charNo, 8);
    Hu3DModelShadowSet(*obj->mdlId);
    CharModelStepFxSet(chr->charNo, 0);
    CharEffectLayerSet(4);
    for (i = 0; i < 0xC; i++) {
        obj->mtnId[i] = CharMotionCreate(chr->charNo, lbl_1_data_204[chr->charNo][i]);
        CharMotionSet(chr->charNo, obj->mtnId[i]);
    }
    Hu3DMotionShiftSet(*chr->obj->mdlId, *chr->obj->mtnId, 0.0f, 4.0f, 0);
    chr->mtnReq = chr->mtnCur = 0;
    chr->loop = 1;
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    Hu3DModelLayerSet(*obj->mdlId, 3);
    Hu3DMotionSet(*obj->mdlId, *obj->mtnId);
    Hu3DModelCameraSet(*obj->mdlId, (u16)lbl_1_data_45E0[idx]);
    {
        Vec start = { 220.0f, 0.0f, 250.0f };
        Vec *p = &start;

        chr->pos = *p;
    }
    omSetTra(obj, chr->pos.x, chr->pos.y, chr->pos.z);
    omSetRot(obj, 0.0f, -120.0f, 0.0f);
    chr->rotY = chr->dirTarget = -120.0f;
    Hu3DModelAttrReset(*obj->mdlId, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001E, 0x10000000, HEAP_MODEL));
    chr->mdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 2.0f, 2.0f, 2.0f);
    Hu3DModelCameraSet(mdl, (u16)lbl_1_data_45E0[idx]);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    chr->mtn = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x3E0039, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, chr->mtn);
    Hu3DMotionSpeedSet(mdl, 1.0f);
    Hu3DModelAttrSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 0x400000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3E001D, 0x10000000, HEAP_MODEL));
    chr->mdlHook = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, (u16)lbl_1_data_45E0[idx]);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    hook = CharModelItemHookGet(chr->charNo, 8, 0);
    Hu3DModelHookSet(*obj->mdlId, hook, mdl);
    fn_1_B828(&chr->input, idx, chr);
}

void fn_1_5E1C(M504Char *chr)
{
    M504Slot *slot;
    M504Game *game;

    slot = chr->slot;
    game = slot->game;
    fn_1_B898(&chr->input);
    Hu3DModelHookReset(*chr->obj->mdlId);
    Hu3DModelKill(chr->mdlHook);
    Hu3DMotionKill(chr->mtn);
    Hu3DModelKill(chr->mdl);
    if (chr->obj != 0) {
        CharModelKill(chr->charNo);
        omDelObjEx(game->objman, chr->obj);
        chr->obj = NULL;
    }
    memset(chr, 0, sizeof(M504Char));
}

s32 fn_1_5EC8(M504Char *chr)
{
    M504Game *game;

    game = chr->slot->game;
    if (chr->stopFlag != 0) {
        fn_1_B8D8(&chr->input);
    } else {
        chr->input.btn = chr->input.btnDown = chr->input.stkX = chr->input.stkY = 0;
    }
    chr->unk4 = 0;
    if (game->endFlag == 0) {
        fn_1_5F58(chr);
        fn_1_9334(chr);
    }
    return 0;
}

s32 fn_1_5F58(M504Char *chr)
{
    M504Slot *slot;
    M504Game *game;
    OMOBJ *obj;
    s16 mdl;
    s32 pan;
    u32 attr;

    slot = chr->slot;
    game = slot->game;
    obj = chr->obj;
    switch (chr->state) {
        case 0:
            fn_1_613C(chr);
            break;
        case 1:
            fn_1_6AA0(chr);
            break;
        case 2:
            fn_1_7710(chr);
            break;
        case 3:
            fn_1_8A40(chr);
            break;
        case 4:
            fn_1_85AC(chr);
            break;
    }
    if (game->endFlag == 0) {
        if (slot->teamFlag != 0) {
            pan = 0x30;
        } else {
            pan = 0x50;
        }
        CharModelVoicePanSet(chr->charNo, pan);
    } else {
        CharModelVoicePanSet(chr->charNo, 0x40);
    }
    mdl = *obj->mdlId;
    if (chr->mtnCur != chr->mtnReq && Hu3DMotionShiftIDGet(mdl) < 0) {
        chr->mtnCur = chr->mtnReq;
        Hu3DModelAttrReset(mdl, 0x40000001);
        if (chr->loop != 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(mdl, obj->mtnId[chr->mtnCur], 0.0f, 4.0f, attr);
        if (chr->mtnCur != 7 && chr->mtnCur != 8) {
            Hu3DModelAttrSet(chr->mdlHook, 1);
        }
    }
    omSetTra(chr->obj, chr->pos.x, chr->pos.y, chr->pos.z);
    omSetRot(chr->obj, 0.0f, chr->rotY, 0.0f);
    return 0;
}

// NONMATCHING: float local register/spill allocation differs
void fn_1_613C(M504Char *chr)
{
    M504Game *game;
    M504Slot *slot;
    M504Stage *stage;
    M504Wanwan *ww;
    M504Input *in;
    float sq;
    Vec move;
    Vec hit;
    s16 wallIdx;
    s16 side;

    game = chr->slot->game;
    slot = chr->slot;
    stage = &slot->stage;
    ww = &slot->wanwan;
    in = &chr->input;
    if (lbl_1_bss_0->unk122C != 0 && chr->goal != 0 && ww->state == 6 && ww->soundOn == 0) {
        chr->speed = 0.0f;
        if (M504_ABSF(chr->rotY) > 3.0f) {
            chr->rotY = fn_1_68E8(0.0f, M504_WRAPF(chr->rotY), 0.9f);
            chr->rotY = M504_WRAPF(chr->rotY);
            chr->mtnReq = 1;
            chr->loop = 1;
        } else {
            chr->rotY = 0.0f;
            chr->mtnReq = 0;
            chr->loop = 1;
        }
        return;
    }
    sq = (float)in->stkX * (float)in->stkX + (float)in->stkY * (float)in->stkY;
    chr->speed = 14.0f * (sqrtf(sq) / 56.0f);
    if (chr->speed >= 0.001f) {
        if (chr->speed > 6.0f) {
            chr->mtnReq = 2;
            chr->loop = 1;
        } else {
            chr->mtnReq = 1;
            chr->loop = 1;
        }
        chr->dirTarget = M504_ATAN((double)in->stkX, (double)-in->stkY);
    } else {
        chr->speed = 0.0f;
        chr->mtnReq = 0;
        chr->loop = 1;
    }
    if (chr->speed < 4.2000003f && chr->stopFlag != 0) {
        if (++chr->idleCnt > 0xF) {
            chr->state = 1;
            chr->timer = 0;
            chr->sub = 0;
        }
    } else {
        chr->timer = 0;
        chr->idleCnt = 0;
        chr->unk94 = 0;
    }
    chr->dir = fn_1_68E8(chr->dirTarget, chr->dir, 0.5f);
    chr->rotY = fn_1_68E8(chr->dirTarget, chr->rotY, 0.2f);
    move.x = chr->speed * sin(3.141592653589793 * chr->dir / 180.0);
    move.z = chr->speed * cos(3.141592653589793 * chr->dir / 180.0);
    chr->pos.x += move.x;
    chr->pos.z += move.z;
    if (fn_1_B43C(ww, &chr->pos, 50.0f, &hit, 0) != 0) {
        chr->state = 3;
        chr->sub = 0;
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
        omVibrate(slot->idx, 0x1E, 0xC, 0);
        fn_1_6A04(chr);
        Hu3DModelAttrSet(chr->mdlHook, 1);
        if (chr->stopFlag != 0) {
            if (slot->teamFlag != 0) {
                fn_1_5EC(0x64B);
            } else {
                fn_1_5EC(0x64C);
            }
        }
        return;
    }
    if (fn_1_4030(stage, &chr->pos, 50.0f, &hit, 0, &wallIdx, &side) != 0) {
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
    }
    if ((in->btnDown & 0x100) != 0) {
        chr->state = 2;
        chr->sub = 0;
    }
    if (chr->unk8C != 0) {
        chr->state = 4;
        chr->timer = 0;
        chr->sub = 0;
    }
}

float fn_1_68E8(float start, float end, float t)
{
    float result;
    float a;
    float b;

    a = fmod(end - start, 360.0);
    result = a;
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    b = fmod(start + (t * result), 360.0);
    result = b;
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

void fn_1_6A04(M504Char *chr)
{
    M504Slot *slot;
    M504Wanwan *ww;
    M504Camera *cam;
    M504Stage *stage;

    slot = chr->slot;
    cam = &slot->cam;
    stage = &slot->stage;
    ww = &slot->wanwan;
    Hu3DModelPosSet(ww->effMdlB, chr->pos.x, 200.0f + chr->pos.y, chr->pos.z);
    Hu3DMotionTimeSet(ww->effMdlB, 0.0f);
    Hu3DModelAttrReset(ww->effMdlB, 1);
    ww->effActB = 1;
}

// NONMATCHING: float local register/spill allocation differs
void fn_1_6AA0(M504Char *chr)
{
    float wrapped;
    M504Slot *slot;
    M504Stage *stage;
    M504Wanwan *ww;
    M504Input *in;
    float sq;
    float dot;
    float ang;
    float atanV;
    M504Game *game;
    Vec fwd;
    Vec diff;
    Vec hit;
    s16 wallIdx;
    s16 side;

    game = chr->slot->game;
    slot = chr->slot;
    stage = &slot->stage;
    ww = &slot->wanwan;
    in = &chr->input;
    sq = (float)in->stkX * (float)in->stkX + (float)in->stkY * (float)in->stkY;
    chr->speed = 14.0f * (sqrtf(sq) / 56.0f);
    if (chr->speed > 4.2000003f) {
        chr->state = 0;
        chr->timer = 0;
        chr->sub = 0;
        return;
    }
    fwd.x = sin(3.141592653589793 * chr->dir / 180.0);
    fwd.y = 0.0f;
    fwd.z = cos(3.141592653589793 * chr->dir / 180.0);
    PSVECSubtract(&ww->pos, &chr->pos, &diff);
    diff.y = 0.0f;
    PSVECNormalize(&diff, &diff);
    dot = PSVECDotProduct(&fwd, &diff);
    ang = acos(dot);
    ang = 180.0 * (ang / 3.141592653589793);
    wrapped = M504_ATAN((double)diff.x, (double)diff.z);
    wrapped = M504_WRAPF(wrapped);
    switch (chr->sub) {
        case 0:
            chr->unk98 = 0;
            chr->unk94 = 0;
            chr->sub++;
            break;
        case 1:
            if (M504_ABSF(ang) > 10.0f) {
                chr->mtnReq = 1;
                chr->loop = 1;
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            } else {
                chr->dirTarget = wrapped;
                chr->sub++;
            }
            break;
        case 2:
            if (M504_ABSF(ang) > 10.0f) {
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            }
            chr->mtnReq = 7;
            chr->loop = 0;
            chr->timer = 0;
            chr->sub++;
            break;
        case 3:
            if (M504_ABSF(ang) > 10.0f) {
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            }
            if (chr->timer == 4) {
                Hu3DModelAttrReset(chr->mdlHook, 1);
            }
            if (chr->timer >= 0x18) {
                chr->unk94 = 1;
            }
            chr->timer++;
            break;
    }
    chr->dir = fn_1_68E8(chr->dirTarget, chr->dir, 0.5f);
    chr->rotY = fn_1_68E8(chr->dirTarget, chr->rotY, 0.2f);
    if (fn_1_B43C(ww, &chr->pos, 50.0f, &hit, 0) != 0) {
        chr->state = 3;
        chr->sub = 0;
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
        omVibrate(slot->idx, 0x1E, 0xC, 0);
        fn_1_6A04(chr);
        Hu3DModelAttrSet(chr->mdlHook, 1);
        if (chr->stopFlag != 0) {
            if (slot->teamFlag != 0) {
                fn_1_5EC(0x64B);
            } else {
                fn_1_5EC(0x64C);
            }
        }
        return;
    }
    if (fn_1_4030(stage, &chr->pos, 50.0f, &hit, 0, &wallIdx, &side) != 0) {
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
    }
    if ((in->btnDown & 0x100) != 0) {
        chr->unk98 = 1;
    }
    if (chr->unk98 != 0 && chr->unk94 != 0) {
        chr->unk98 = 0;
        chr->state = 2;
        chr->sub = 0;
    }
    if (chr->unk8C != 0) {
        chr->state = 4;
        chr->timer = 0;
        chr->sub = 0;
    }
    if (chr->stopFlag == 0) {
        chr->state = 0;
        chr->timer = 0;
        chr->sub = 0;
        chr->idleCnt = 0;
    }
}

// NONMATCHING: float local register/spill allocation differs
void fn_1_7710(M504Char *chr)
{
    M504Game *game;
    M504Slot *slot;
    M504Stage *stage;
    M504Wanwan *ww;
    M504Input *in;
    OMOBJ *obj;
    s16 mdl;
    float dot;
    float ang;
    float atanV;
    float wrapped;
    float t;
    float tMax;
    Vec fwd;
    Vec diff;
    Vec hit;
    s16 wallIdx;
    s16 side;

    game = chr->slot->game;
    slot = chr->slot;
    stage = &slot->stage;
    ww = &slot->wanwan;
    in = &chr->input;
    obj = chr->obj;
    mdl = *chr->obj->mdlId;
    fwd.x = sin(3.141592653589793 * chr->dir / 180.0);
    fwd.y = 0.0f;
    fwd.z = cos(3.141592653589793 * chr->dir / 180.0);
    PSVECSubtract(&ww->pos, &chr->pos, &diff);
    diff.y = 0.0f;
    PSVECNormalize(&diff, &diff);
    dot = PSVECDotProduct(&fwd, &diff);
    ang = acos(dot);
    ang = 180.0 * (ang / 3.141592653589793);
    atanV = M504_ATAN((double)diff.x, (double)diff.z);
    wrapped = M504_WRAPF(atanV);
    switch (chr->sub) {
        case 0:
            if (chr->unk94 != 0) {
                chr->sub = 3;
                chr->mtnCur = 7;
                chr->mtnReq = 8;
                chr->loop = 0;
                chr->timer = 0;
                Hu3DModelAttrReset(chr->mdlHook, 1);
            } else if (M504_ABSF(ang) > 10.0f) {
                chr->mtnReq = 1;
                chr->loop = 1;
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            } else {
                chr->dirTarget = wrapped;
                chr->sub++;
            }
            break;
        case 1:
            if (M504_ABSF(ang) > 10.0f) {
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            }
            chr->mtnReq = 7;
            chr->loop = 0;
            chr->timer = 0;
            chr->sub++;
            break;
        case 2:
            if (M504_ABSF(ang) > 10.0f) {
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            }
            if (chr->timer++ >= 0x18) {
                chr->mtnReq = 8;
                chr->loop = 0;
                chr->timer = 0;
                chr->sub++;
            }
            if (chr->timer == 4) {
                Hu3DModelAttrReset(chr->mdlHook, 1);
            }
            break;
        case 3:
            if (M504_ABSF(ang) > 10.0f) {
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
            }
            if (chr->timer++ >= 0x1E) {
                omVibrate(slot->idx, 0xF, 6, 6);
                Hu3DModelPosSet(chr->mdl, chr->pos.x, 90.0f, chr->pos.z);
                Hu3DModelRotSet(chr->mdl, 0.0f, chr->dirTarget - 180.0f, 0.0f);
                Hu3DMotionTimeSet(chr->mdl, 0.0f);
                Hu3DMotionSpeedSet(chr->mdl, 2.0f);
                Hu3DModelAttrReset(chr->mdl, 1);
                chr->sub++;
                if (chr->stopFlag != 0) {
                    if (slot->teamFlag != 0) {
                        fn_1_5EC(0x65C);
                    } else {
                        fn_1_5EC(0x65D);
                    }
                }
            }
            break;
        case 4:
            if (M504_ABSF(ang) > 10.0f) {
                chr->dirTarget = fn_1_68E8(wrapped, chr->dirTarget, 0.5f);
                Hu3DModelRotSet(chr->mdl, 0.0f, chr->dirTarget - 180.0f, 0.0f);
            }
            t = Hu3DMotionTimeGet(chr->mdl);
            tMax = Hu3DMotionMaxTimeGet(chr->mdl);
            if (t >= 0.5f * tMax &&(ww->state == 5 || ww->state == 6)) {
                fn_1_B1AC(ww);
            }
            if (chr->timer++ >= 0x3C) {
                Hu3DModelAttrSet(chr->mdl, 1);
                chr->timer = 0x1E;
                chr->state = 1;
                chr->sub = 3;
            }
            break;
    }
    chr->dir = fn_1_68E8(chr->dirTarget, chr->dir, 0.5f);
    chr->rotY = fn_1_68E8(chr->dirTarget, chr->rotY, 0.2f);
    if (fn_1_B43C(ww, &chr->pos, 50.0f, &hit, 0) != 0) {
        Hu3DModelAttrSet(chr->mdlHook, 1);
        chr->state = 3;
        chr->sub = 0;
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
        omVibrate(slot->idx, 0x28, 0xC, 0);
        fn_1_6A04(chr);
        if (chr->stopFlag != 0) {
            if (slot->teamFlag != 0) {
                fn_1_5EC(0x64B);
            } else {
                fn_1_5EC(0x64C);
            }
        }
        return;
    }
    if (fn_1_4030(stage, &chr->pos, 50.0f, &hit, 0, &wallIdx, &side) != 0) {
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
    }
    if (chr->stopFlag == 0) {
        chr->state = 0;
        chr->timer = 0;
        chr->sub = 0;
        chr->idleCnt = 0;
    }
}

// NONMATCHING: float local register/spill allocation differs
// VARS OK: the flagged registers are temporaries of the inlined fn_1_68E8 (the original reuses f30/stack temps between
// its inline expansions); the C variables used are the same as in the original.
void fn_1_85AC(M504Char *chr)
{
    M504Game *game;
    M504Slot *slot;
    s16 mdl;
    M504Wanwan *ww;
    M504Input *in;
    OMOBJ *obj;
    M504Stage *stage;
    Vec hit;
    s16 wallIdx;
    s16 side;

    game = chr->slot->game;
    slot = chr->slot;
    stage = &slot->stage;
    ww = &slot->wanwan;
    in = &chr->input;
    obj = chr->obj;
    mdl = *chr->obj->mdlId;
    switch (chr->sub) {
        case 1:
            break;
        case 0:
            Hu3DModelAttrSet(chr->mdlHook, 1);
            chr->mtnReq = 0xA;
            chr->loop = 0;
            chr->timer = 0;
            chr->sub++;
            break;
    }
    chr->dir = fn_1_68E8(chr->dirTarget, chr->dir, 0.5f);
    chr->rotY = fn_1_68E8(chr->dirTarget, chr->rotY, 0.2f);
    if (fn_1_B43C(ww, &chr->pos, 50.0f, &hit, 0) != 0) {
        Hu3DModelAttrSet(chr->mdlHook, 1);
        chr->state = 3;
        chr->sub = 0;
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
        omVibrate(slot->idx, 0x28, 0xC, 0);
        fn_1_6A04(chr);
        if (chr->stopFlag != 0) {
            if (slot->teamFlag != 0) {
                fn_1_5EC(0x64B);
            } else {
                fn_1_5EC(0x64C);
            }
        }
        return;
    }
    if (fn_1_4030(stage, &chr->pos, 50.0f, &hit, 0, &wallIdx, &side) != 0) {
        chr->pos.x += hit.x;
        chr->pos.z += hit.z;
    }
}

void fn_1_8A40(M504Char *chr)
{
    M504Slot *slot;
    M504Stage *stage;
    M504Wanwan *ww;
    s16 mdl;
    float f;
    float ang;
    float h;
    Vec cur;
    Vec hit;
    s16 wallIdx;
    s16 side;

    slot = chr->slot;
    stage = &slot->stage;
    ww = &slot->wanwan;
    mdl = *chr->obj->mdlId;
    switch (chr->sub) {
        case 0:
            Hu3DModelAttrSet(chr->mdlHook, 1);
            chr->mtnReq = 3;
            chr->loop = 0;
            chr->jumpTime = 0;
            if (chr->stopFlag != 0) {
                if (slot->teamFlag != 0) {
                    fn_1_5EC(0x64D);
                } else {
                    fn_1_5EC(0x64E);
                }
            }
            chr->sub++;
            // fallthrough
        case 1:
            f = (float)chr->jumpTime / 60.0f;
            ang = 180.0f * f;
            h = sin(3.141592653589793 * ang / 180.0);
            chr->pos.y = 1000.0f * h;
            chr->jumpTime++;
            if (chr->pos.y <= 0.0f && chr->jumpTime >= 0x1E) {
                chr->pos.y = 0.0f;
                chr->mtnReq = 4;
                chr->loop = 1;
                chr->timer = 0x3C;
                chr->sub++;
                return;
            }
            if (chr->jumpTime >= 0x1E && fn_1_B43C(ww, &chr->pos, 60.000004f, &hit, 1) != 0) {
                fn_1_6A04(chr);
                fn_1_91B0(chr);
                omVibrate(slot->idx, 0x14, 0xC, 0);
                if (chr->stopFlag != 0) {
                    if (slot->teamFlag != 0) {
                        fn_1_5EC(0x64F);
                        return;
                    }
                    fn_1_5EC(0x650);
                    return;
                }
            }
            break;
        case 2:
            if (fn_1_B43C(ww, &chr->pos, 75.0f, &hit, 1) != 0) {
                chr->pos.x += hit.x;
                chr->pos.z += hit.z;
            }
            if (fn_1_4030(stage, &chr->pos, 50.0f, &hit, 0, &wallIdx, &side) != 0) {
                chr->pos.x += hit.x;
                chr->pos.z += hit.z;
            }
            if (--chr->timer == 0) {
                chr->mtnReq = 5;
                chr->loop = 0;
                chr->timer = 0;
                chr->sub++;
                return;
            }
            break;
        case 3:
            if (chr->timer++ >= 0x1E) {
                chr->mtnReq = 0;
                chr->loop = 1;
                chr->state = 0;
                chr->timer = 0;
                chr->idleCnt = 0;
                chr->sub = 0;
                return;
            }
            break;
        case 4:
            chr->vel.y += -2.4333334f;
            switch (chr->jumpPhase) {
                case 0:
                    f = (float)chr->jumpTime / 15.0f;
                    ang = 90.0f * f;
                    h = sin(3.141592653589793 * ang / 180.0);
                    h = chr->jumpStart.y + (h * (chr->jumpMid.y - chr->jumpStart.y));
                    PSVECSubtract(&chr->jumpMid, &chr->jumpStart, &cur);
                    cur.x = cur.x * f;
                    cur.y = h;
                    cur.z *= f;
                    cur.x = cur.x + chr->jumpStart.x;
                    cur.z += chr->jumpStart.z;
                    chr->pos = cur;
                    if (chr->jumpTime >= 0xF) {
                        chr->jumpPhase++;
                    }
                    break;
                case 1:
                    f = (float)(chr->jumpTime - 0xF) / 15.0f;
                    ang = 90.0f + (90.0f * f);
                    h = sin(3.141592653589793 * ang / 180.0);
                    h = chr->jumpEnd.y + (h * (chr->jumpMid.y - chr->jumpEnd.y));
                    PSVECSubtract(&chr->jumpEnd, &chr->jumpMid, &cur);
                    cur.x *= f;
                    cur.y = h;
                    cur.z *= f;
                    cur.x += chr->jumpMid.x;
                    cur.z += chr->jumpMid.z;
                    chr->pos = cur;
                    if (chr->jumpTime >= 0x1E) {
                        chr->jumpPhase++;
                    }
                    break;
                case 2:
                    chr->pos.y += chr->vel.y;
                    break;
            }
            chr->jumpTime++;
            if (chr->pos.y <= 0.0f) {
                chr->pos.y = 0.0f;
                chr->mtnReq = 4;
                chr->loop = 1;
                chr->timer = 0x3C;
                chr->sub = 2;
                return;
            }
            if (chr->jumpPhase != 0 && fn_1_B43C(ww, &chr->pos, 60.000004f, &hit, 1) != 0) {
                chr->pos.x += hit.x;
                chr->pos.z += hit.z;
            }
            if (fn_1_4030(stage, &chr->pos, 50.0f, &hit, 0, &wallIdx, &side) != 0) {
                chr->pos.x += hit.x;
                chr->pos.z += hit.z;
            }
            break;
    }
}

void fn_1_91B0(M504Char *chr)
{
    M504Slot *slot;
    M504Wanwan *ww;
    Vec mid;
    Vec target;

    slot = chr->slot;
    ww = &slot->wanwan;
    if (fn_1_B52C(ww, &target) == 0) {
        chr->vel.x = 0.0f;
        chr->vel.y = 40.0f;
        chr->vel.z = 0.0f;
        chr->sub = 1;
        return;
    }
    chr->jumpPhase = 0;
    chr->jumpTime = 0;
    chr->jumpStart = chr->pos;
    chr->jumpEnd = target;
    PSVECSubtract(&chr->jumpEnd, &chr->jumpStart, &mid);
    PSVECScale(&mid, &mid, 0.5f);
    PSVECAdd(&mid, &chr->jumpStart, &mid);
    mid.y += 600.0f;
    chr->jumpMid = mid;
    {
        Vec v = { 0.0f, 0.0f, 0.0f };
        Vec *p = &v;

        chr->vel = *p;
    }
    chr->sub = 4;
}

void fn_1_9334(M504Char *chr)
{
    M504Slot *slot;
    M504Camera *cam;
    M504Stage *stage;
    M504Wanwan *ww;
    float d;
    float z;
    float k;
    float zFar;
    float camY;
    float zNear;
    float yOfs;

    slot = chr->slot;
    cam = &slot->cam;
    stage = &slot->stage;
    ww = &slot->wanwan;
    z = chr->pos.z;
    d = M504_ABSF(chr->pos.z - ww->pos.z);
    d = d < 300.0f ? 0.0f : d - 300.0f;
    k = d / 1200.0f;
    k = k > 1.0f ? 1.0f : (k < 0.0f ? 0.0f : k);
    if (chr->pos.z > ww->pos.z) {
        zFar = 1000.0f + (1000.0f * k);
        camY = 1800.0f;
        zNear = -200.0f * k;
    } else {
        zFar = 1000.0f;
        camY = 1800.0f;
        zNear = 200.0f * k;
    }
    yOfs = chr->state == 3 ? 0.5f * chr->pos.y : 0.0f;
    cam->lookGoal.z = z + zNear;
    cam->lookGoal.y = 300.0f + yOfs;
    cam->posGoal.z = z + zFar;
    cam->posGoal.y = camY + yOfs;
    cam->rate = 0.1f;
    lbl_1_data_474.z = z + (500.0f + zFar);
    lbl_1_data_48C.z = z;
    Hu3DShadowMultiPosSet(&lbl_1_data_474, &lbl_1_data_480, &lbl_1_data_48C, lbl_1_data_45E0[chr->slot->idx]);
}

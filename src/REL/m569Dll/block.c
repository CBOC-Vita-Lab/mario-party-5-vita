#include "REL/m569Dll.h"
#include "datanum/mgconst.h"

#define _MATH_H
double sin(double x);

extern OMOBJMAN *lbl_1_bss_D4;

s16 fn_1_74E0(HuVecF *pos);
void fn_1_75F8(OMOBJ *obj);
void fn_1_77D8(OMOBJ *obj);
OMOBJ *fn_1_7DC0(u8 type, HuVecF *pos);
void fn_1_7F94(OMOBJ *obj);
void fn_1_80AC(void);
void fn_1_80FC(void);
void fn_1_833C(void);
void fn_1_839C(s32 no);
s32 fn_1_848C(s32 no);
s32 fn_1_84A8(void);
s32 fn_1_8544(void);
s32 fn_1_85C0(void);
void fn_1_8614(void);
s32 fn_1_86C4(void);

const s32 lbl_1_rodata_198[2] = { 0x7C000F, 0x7C0010 };

u8 lbl_1_data_320[2][6] = {
    { 0, 1, 2, 3, 4, 5 },
    { 0, 2, 0, 1, 0, 2 },
};

HuVecF lbl_1_data_32C[3] = {
    { -200.0f, 270.0f, -50.0f },
    { 0.0f, 270.0f, -50.0f },
    { 200.0f, 270.0f, -50.0f },
};

u8 lbl_1_data_350[3] = { 0, 1, 0 };

HU3DPARMANPARAM lbl_1_data_354 = {
    0x32,
    0,
    50.0f,
    0.0f,
    65.0f,
    { 0.0f, -0.195f, 0.0f },
    15.0f,
    0.95f,
    35.0f,
    0.999f,
    4,
    {
        { 0xFF, 0xFF, 0x20, 0xFF },
        { 0xFF, 0xFF, 0, 0xFF },
        { 0xFF, 0xFF, 0x80, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
    },
    {
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xFF, 0xFF, 0xFF, 0 },
    },
};

s32 lbl_1_bss_150;
s16 lbl_1_bss_154;
M569Block *lbl_1_bss_158[3];

s16 fn_1_74E0(HuVecF *pos)
{
    ANIMDATA *anim;
    void *data;
    s16 parMan;
    s16 mdl;

    data = HuDataSelHeapReadNum(0x210001, 0x10000000, HEAP_MODEL);
    anim = HuSprAnimRead(data);
    parMan = Hu3DParManCreate(anim, 0x32, &lbl_1_data_354);
    Hu3DParManAttrSet(parMan, 0x108);
    Hu3DParManPosSet(parMan, pos->x, pos->y, pos->z);
    Hu3DParManRotSet(parMan, 0.0f, 0.0f, 0.0f);
    Hu3DParManVecSet(parMan, 0.0f, 0.4f, 0.2f);
    Hu3DParManTimeLimitSet(parMan, 0x32);
    mdl = Hu3DParManModelIDGet(parMan);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DParticleBlendModeSet(mdl, 0);
    return parMan;
}

void fn_1_75F8(OMOBJ *obj)
{
    M569Block *work = obj->data;

    work->rotY += 0x19;
    if (work->rotY >= 0x438) {
        work->state = 1;
        work->scale = 1.0f;
        work->rotY = 0;
        work->timer = 0;
        return;
    }
    if (work->timer < 0xB4) {
        work->scale = sin((3.141592653589793 * (float)(work->timer % 180)) / 180.0);
    } else {
        work->scale = 1.0 + (0.5 * sin((3.141592653589793 * (float)(work->timer % 180)) / 180.0));
    }
    if (work->timer < 0x168) {
        if (work->timer < 0xB4) {
            work->timer += 6;
        } else {
            work->timer += 0x12;
        }
        if (work->timer > 0x168) {
            work->timer = 0x168;
        }
    }
}

void fn_1_77D8(OMOBJ *obj)
{
    M569Block *work = obj->data;
#ifdef TARGET_PC
    M569Block last;
#endif

    switch (work->state) {
        case 0:
            fn_1_75F8(obj);
            break;
        case 1:
            work->bobAngle += 4.0f;
            if (work->bobAngle > 360.0f) {
                work->bobAngle -= 360.0f;
            }
            work->pos.y = 270.0 + (5.0 * sin((3.141592653589793 * work->bobAngle) / 180.0));
            break;
        case 2:
            work->state = 3;
            break;
        case 3:
            work->timer++;
            Hu3DModelTPLvlSet(obj->mdlId[0], 1.0f - (0.2f * work->timer));
            if (work->timer > 4) {
                work->timer = 0;
                fn_1_7F94(obj);
                Hu3DModelAttrSet(obj->mdlId[0], 1);
                work->parManId = fn_1_74E0(&work->pos);
                work->state = 4;
            }
            break;
        case 5:
            work->timer++;
            Hu3DModelTPLvlSet(obj->mdlId[1], 1.0f - (0.1f * work->timer));
            if (work->timer == 10) {
                work->state = 6;
            }
            return;
        case 6:
            Hu3DModelKill(obj->mdlId[0]);
            Hu3DModelKill(obj->mdlId[1]);
            if (work->parManId != -1) {
                Hu3DParManKill(work->parManId);
            }
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
            last = *work;
            work = &last;
#endif
            omDelObjEx(lbl_1_bss_D4, obj);
            break;
    }
    if (work->state <= 1) {
        work->motTime++;
        if (work->motTime == 3) {
            work->motTime = 0;
            work->motIdx++;
            if (work->motIdx == 6) {
                work->motIdx = 0;
            }
            Hu3DMotionTimeSet(obj->mdlId[0], work->motTbl[work->motIdx]);
        }
    }
    omSetRot(obj, 0.0f, work->rotY, 0.0f);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetSca(obj, work->scale, work->scale, work->scale);
}

OMOBJ *fn_1_7DC0(u8 type, HuVecF *pos)
{
    OMOBJ *obj;
    M569Block *work;
    s16 mdl;
    s32 i;

    obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 2, 0, -1, fn_1_77D8);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x30, 0x10000000);
    work = obj->data;
    work->pos = *pos;
    work->type = type;
    work->scale = 0.0f;
    work->timer = 0;
    work->rotY = 0;
    work->parManId = -1;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_198[work->type], 0x10000000, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    Hu3DModelPosSetV(mdl, &work->pos);
    Hu3DModelScaleSet(mdl, work->scale, work->scale, work->scale);
    Hu3DModelAttrSet(mdl, 0x40000002);
    for (i = 0; i < 6; i++) {
        work->motTbl[i] = lbl_1_data_320[type][i];
    }
    work->motIdx = frandmod(6);
    work->motTime = 0;
    work->state = 0;
    work->bobAngle = (s32)frandmod(0x168);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetSca(obj, work->scale, work->scale, work->scale);
    return obj;
}

void fn_1_7F94(OMOBJ *obj)
{
    M569Block *work = obj->data;
    s16 mdl;

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C0011, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelPosSet(mdl, work->pos.x, 270.0f, work->pos.z);
    Hu3DModelLayerSet(mdl, 1);
    if (work->type == 0) {
        Hu3DMotionTimeSet(mdl, work->motTbl[work->motIdx]);
    } else {
        Hu3DMotionTimeSet(mdl, work->motTbl[work->motIdx] + 6);
    }
    obj->mdlId[1] = mdl;
}

void fn_1_80AC(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        lbl_1_bss_158[i] = NULL;
    }
    lbl_1_bss_150 = -1;
}

void fn_1_80FC(void)
{
    OMOBJ *obj;
    s32 i;

    for (i = 0; i < 3; i++) {
        obj = fn_1_7DC0(lbl_1_data_350[i], &lbl_1_data_32C[i]);
        lbl_1_bss_158[i] = obj->data;
    }
    lbl_1_bss_154 = 3;
    lbl_1_bss_150 = HuAudFXPlay(0x1D);
}

void fn_1_833C(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        lbl_1_bss_158[i]->state = 5;
        lbl_1_bss_158[i]->timer = 0;
    }
}

void fn_1_839C(s32 no)
{
    M569Block **blockP = &lbl_1_bss_158[no];

    if (lbl_1_bss_158[no]->state == 1) {
        lbl_1_bss_158[no]->state = 2;
        lbl_1_bss_154--;
        if (lbl_1_bss_154 == 0) {
            if (lbl_1_bss_150 != -1) {
                HuAudFXStop(lbl_1_bss_150);
                lbl_1_bss_150 = -1;
            }
            HuAudFXPlay(0x1E);
            return;
        }
        HuAudFXPlay(0x21);
    }
}

s32 fn_1_848C(s32 no)
{
    return lbl_1_bss_158[no]->state;
}

s32 fn_1_84A8(void)
{
    s32 list[3];
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_158[i]->state == 1) {
            list[count++] = i;
        }
    }
    if (count != 0) {
        return list[frandmod(count)];
    }
    return -1;
}

s32 fn_1_8544(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_158[i] == NULL) {
            return 0;
        }
        if (lbl_1_bss_158[i]->state != 1) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_85C0(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_158[i]->state != 4) {
            return 0;
        }
    }
    return 1;
}

void fn_1_8614(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_158[i]->state == 1) {
            lbl_1_bss_158[i]->state = 2;
        }
    }
    if (lbl_1_bss_150 != -1) {
        HuAudFXStop(lbl_1_bss_150);
        HuAudFXPlay(0x1E);
        lbl_1_bss_150 = -1;
    }
}

s32 fn_1_86C4(void)
{
    s32 result;
    u8 a, b, op;

    result = 0;
    a = lbl_1_bss_158[0]->motTbl[lbl_1_bss_158[0]->motIdx] + 1;
    b = lbl_1_bss_158[2]->motTbl[lbl_1_bss_158[2]->motIdx] + 1;
    op = lbl_1_bss_158[1]->motTbl[lbl_1_bss_158[1]->motIdx];
    switch (op) {
        case 1:
            result = a - b;
            if (result < 0) {
                result = 0;
            }
            break;
        case 0:
            result = a + b;
            break;
        case 2:
            result = a * b;
            break;
    }
    return result;
}

#define _MATH_H
#include "REL/m545Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/mg/seqman.h"
#include "dolphin/gx.h"
#include "string.h"
double cos(double x);
double sin(double x);

// m545.c
void fn_1_106C(void);
void fn_1_1474(void);
void fn_1_17EC(void);
void fn_1_1980(Vec *pos);
void fn_1_2368(void);
void fn_1_2398(s16 stream, s16 speed);
void fn_1_2460(s16 no);
void fn_1_24D8(s16 no, s16 vol, s16 pan);
void fn_1_8C4(s16 arg0);

// game.c
s32 fn_1_26BC(M545Work *work);
s32 fn_1_2E88(M545Work *work);
s32 fn_1_2FE8(M545Work *work);
s32 fn_1_3030(M545Work *work);
s32 fn_1_3480(M545Work *work);
s32 fn_1_34EC(M545Work *work);
s32 fn_1_3538(M545Work *work);
s32 fn_1_3600(M545Work *work);
s32 fn_1_3638(void);
void fn_1_3654(M545Work *work);
void fn_1_373C(M545Work *work);
void fn_1_40AC(M545Work *work);
void fn_1_41D4(M545Work *work, s16 plNo);
s16 fn_1_4400(M545Work *work, s16 plNo);
void fn_1_44D8(M545Work *work);
s16 fn_1_499C(M545Work *work, s16 arg1);
s16 fn_1_4B2C(M545Work *work, s16 arg1, s16 arg2);
s16 fn_1_5794(M545Work *work, s16 plNo);
s16 fn_1_5BC4(M545Work *work, s16 plNo);
void fn_1_6590(M545Work *work);
void fn_1_6668(M545Work *work, f32 speed);
void fn_1_695C(M545Work *work, s16 plNo, f32 ang);
void fn_1_6BC4(M545Work *work, s16 plNo, f32 speed);
s32 fn_1_6D40(M545Work *work);
s32 fn_1_70E8(M545Work *work);
void fn_1_762C(M545Work *work, s16 plNo);

#define M545_ABSD(a, b) (((a) - (b)) > 0.0f ? ((a) - (b)) : ((a) - (-1.0f * (b))))

typedef struct M545Seq_s {
    s16 id;     // 0x00
    s16 timer;  // 0x02
} M545Seq;

Vec lbl_1_bss_8D8[14];
M545Seq lbl_1_bss_980[7];
struct {
    s16 v[2][6];
    s32 pad;
} lbl_1_bss_99C;

s32 fn_1_26BC(M545Work *work)
{
    s16 i;
    s16 a;
    s16 b;
    s32 ret;
    s16 tmp;

    ret = 1;

    memset(&lbl_1_bss_19C, 0, 0xA4);
    memset(lbl_1_bss_C, 0, 0x190);
    for (i = 0; i < 0xC; i++) {
        lbl_1_bss_19C.fxOn[i] = -1;
    }
    lbl_1_bss_C[0].scl.x = 1.0f;
    lbl_1_bss_C[0].scl.y = 1.0f;
    lbl_1_bss_C[0].scl.z = 1.0f;
    lbl_1_bss_C[1].scl.x = 1.0f;
    lbl_1_bss_C[1].scl.y = 1.0f;
    lbl_1_bss_C[1].scl.z = 1.0f;
    lbl_1_bss_C[0].alive = 1;
    lbl_1_bss_C[1].alive = 1;
    lbl_1_bss_C[0].mode = 1;
    lbl_1_bss_C[1].mode = 1;
    for (i = 0; i < 2; i++) {
        for (a = 0; a < 2; a++) {
            lbl_1_bss_C[i].hook[a] = CharModelItemHookGet(work->pl[i].charNo, 1, 0);
        }
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_980[i].id = -1;
        lbl_1_bss_980[i].timer = 0;
    }
    for (i = 1; i < 7; i++) {
        do {
            lbl_1_bss_980[i].id = frandmod(6);
            a = 1;
            b = 0;
            for (; a < 7; a++) {
                if (lbl_1_bss_980[i].id == lbl_1_bss_980[a].id) {
                    b++;
                }
            }
        } while (b > 1);
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_980[i].timer = frandmod(0x79) + 0x3C;
    }
    for (i = 0; i < 6; i++) {
        b = lbl_1_bss_980[i + 1].id * 2;
        lbl_1_bss_99C.v[0][i] = b;
        lbl_1_bss_99C.v[1][i] = b + 1;
    }
    i = 0;
    b = 0;
    a = 0xC;
    for (; i < 0xC; i++, b++, a++) {
        work->models[b].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(work->data[i / 2], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(work->models[b].modelId, 1);
        Hu3DModelCameraSet(work->models[b].modelId, 1);
        Hu3DModelLayerSet(work->models[b].modelId, 1);
        tmp = frandmod(0xF) - 7;
        work->models[b].rot.x = 0.0f;
        work->models[b].rot.y = tmp;
        work->models[b].rot.z = 0.0f;
        work->models[a].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(work->data[6], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(work->models[a].modelId, 9);
        Hu3DModelCameraSet(work->models[a].modelId, 1);
        Hu3DModelLayerSet(work->models[a].modelId, 5);
        Hu3DModelShadowSet(work->models[a].modelId);
        Hu3DModelShadowDispOn(work->models[a].modelId);
        work->models[a].rot = work->models[b].rot;
        lbl_1_bss_19C.tpLvl[i] = 0.0f;
        Hu3DModelTPLvlSet(work->models[a].modelId, lbl_1_bss_19C.tpLvl[i]);
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_8D8[lbl_1_bss_99C.v[0][i]].x = 0.0f;
        lbl_1_bss_8D8[lbl_1_bss_99C.v[0][i]].y = 600.0f + 100.0f * i;
        lbl_1_bss_8D8[lbl_1_bss_99C.v[0][i]].z = -70.0f;
        lbl_1_bss_8D8[lbl_1_bss_99C.v[1][i]].x = 0.0f;
        lbl_1_bss_8D8[lbl_1_bss_99C.v[1][i]].y = 600.0f + 100.0f * i;
        lbl_1_bss_8D8[lbl_1_bss_99C.v[1][i]].z = -70.0f;
    }
    fn_1_40AC(work);
    fn_1_17EC();
    return ret;
}

s32 fn_1_2E88(M545Work *work)
{
    s32 ret;
    s16 i;
    M545Anim *anim;

    ret = 0;
    switch (work->phase) {
        case 0:
            if (lbl_1_bss_19C.flag52 == 0) {
                fn_1_2368();
                lbl_1_bss_19C.flag52 = 1;
            }
            if (work->timer++ > 0x64) {
                work->phase++;
            }
            break;
        case 1:
            if (fn_1_6D40(work) != 0) {
                work->phase++;
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                anim = &work->anim[i];
                anim->shiftState = 1;
                anim->shiftMot = 1;
                anim->shiftSpeed = 0.0f;
                anim->shiftLen = 30.0f;
                anim->shiftAttr = 0x40000001;
            }
            work->phase++;
            break;
        case 3:
            ret = 1;
            break;
    }
    fn_1_40AC(work);
    return ret;
}

s32 fn_1_2FE8(M545Work *work)
{
    s32 ret;

    ret = 0;
    work->timer = 0;
    fn_1_40AC(work);
    return ret;
}

s32 fn_1_3030(M545Work *work)
{
    s16 i;
    s32 ret;
    s32 t1;
    s32 t0;
    s32 spC;
    s32 sp8;

    ret = 0;
    spC = 0;
    sp8 = 0;
    switch (work->mode) {
        case 0:
            if (fn_1_4B2C(work, lbl_1_bss_C[0].step, lbl_1_bss_C[0].step) != 0) {
                work->mode = 4;
            }
            break;
        case 1:
            fn_1_44D8(work);
            fn_1_6590(work);
            if ((lbl_1_bss_980[lbl_1_bss_C[0].step].timer -= 1) <= 0 && lbl_1_bss_C[0].s5C == 1 && lbl_1_bss_C[0].step < 6) {
                work->mode = 2;
            }
            if (lbl_1_bss_C[0].alive == 0 || lbl_1_bss_C[1].alive == 0) {
                work->mode = 5;
                lbl_1_bss_19C.winner = -1;
                if (lbl_1_bss_C[0].alive == 1) {
                    lbl_1_bss_19C.winner = 0;
                } else if (lbl_1_bss_C[1].alive == 1) {
                    lbl_1_bss_19C.winner = 1;
                }
            }
            break;
        case 2:
            fn_1_6590(work);
            if (fn_1_499C(work, 0) != 0) {
                work->mode = 3;
            }
            break;
        case 3:
            if (fn_1_4B2C(work, lbl_1_bss_C[0].step, lbl_1_bss_C[0].step) != 0) {
                work->mode = 4;
            }
            fn_1_6590(work);
            break;
        case 4:
            if (lbl_1_bss_19C.cnt4E++ > 0x1E) {
                lbl_1_bss_19C.cnt4E = 0;
                work->mode = 1;
            }
            fn_1_6590(work);
            break;
        case 5:
            if (fn_1_499C(work, 1) != 0) {
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_C[i].alive == 0) {
                        CharFXPlayVolPan(work->pl[i].charNo, 0x202, 0x7F, (i * 32) + 0x30);
                    }
                }
                work->mode = 6;
            }
            break;
        case 6:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_C[i].alive == 0 && fn_1_5794(work, i) != 0) {
                    work->mode = 7;
                }
            }
            break;
        case 7:
            if (lbl_1_bss_C[0].alive == 0 && lbl_1_bss_C[1].alive == 0) {
                MgSeqWinnerSet(-1, -1, -1, -1);
            } else if (lbl_1_bss_C[0].alive == 0) {
                MgSeqWinnerSet(work->pl[1].charNo, -1, -1, -1);
                t1 = work->pl[1].plIdx;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[t1].mgCoinBonus = 0xA;
                }
            } else if (lbl_1_bss_C[1].alive == 0) {
                MgSeqWinnerSet(work->pl[0].charNo, -1, -1, -1);
                t0 = work->pl[0].plIdx;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[t0].mgCoinBonus = 0xA;
                }
            }
            lbl_1_bss_19C.flag52 = 0;
            work->mode = 0;
            ret = 1;
            break;
    }
    fn_1_40AC(work);
    return ret;
}

// Probability table (percent) per CPU level and step.
s16 lbl_1_data_2D8[4][7] = {
    { 100, 80, 40, 0, 0, 0, 0 },
    { 100, 100, 80, 60, 40, 20, 0 },
    { 100, 100, 100, 80, 60, 40, 20 },
    { 100, 100, 100, 100, 80, 60, 40 },
};

s32 fn_1_3480(M545Work *work)
{
    s32 ret;

    ret = 0;
    if (lbl_1_bss_19C.flag52 == 0) {
        fn_1_2398(1, 0x64);
        lbl_1_bss_19C.flag52 = 1;
    }
    fn_1_40AC(work);
    ret = 1;
    return ret;
}

s32 fn_1_34EC(M545Work *work)
{
    s32 ret;

    ret = 0;
    ret = fn_1_70E8(work);
    fn_1_40AC(work);
    return ret;
}

s32 fn_1_3538(M545Work *work)
{
    M545Anim *anim;
    s32 ret;

    ret = 0;
    anim = &work->anim[lbl_1_bss_19C.winner];
    if (work->subE4 == 0) {
        anim = &work->anim[lbl_1_bss_19C.winner];
        anim->motNo = 4;
        anim->speed = 1.0f;
        anim->attr = 0;
        anim->attrReset = 0x40000001;
        anim->time = 0.0f;
        work->subE4 = 1;
    }
    fn_1_40AC(work);
    return ret;
}

s32 fn_1_3600(M545Work *work)
{
    s32 ret;

    ret = 1;
    fn_1_40AC(work);
    return ret;
}

s32 fn_1_3638(void)
{
    s32 ret;

    ret = 1;
    return ret;
}

void fn_1_3654(M545Work *work)
{
    s16 i;

    for (i = 0; i < 0x26; i++) {
        Hu3DModelPosSet(work->models[i].modelId, work->models[i].pos.x, work->models[i].pos.y, work->models[i].pos.z);
        Hu3DModelRotSet(work->models[i].modelId, work->models[i].rot.x, work->models[i].rot.y, work->models[i].rot.z);
    }
}

void fn_1_373C(M545Work *work)
{
    s16 i;
    s16 j;
    HU3DMODEL *m;

    for (i = 0; i < 2; i++) {
        Hu3DModelObjMtxGet(work->models[i + 0x24].modelId, lbl_1_bss_C[i].hook[0], lbl_1_bss_C[i].mtx);
        lbl_1_bss_C[i].pos.x = lbl_1_bss_C[i].mtx[0][3];
        lbl_1_bss_C[i].pos.y = lbl_1_bss_C[i].mtx[1][3];
        lbl_1_bss_C[i].pos.z = lbl_1_bss_C[i].mtx[2][3];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            m = &Hu3DData[work->models[lbl_1_bss_99C.v[i][j]].modelId];
            switch (lbl_1_bss_C[i].mode) {
                case 0:
                    if (j < lbl_1_bss_C[i].step) {
                        PSMTXCopy(lbl_1_bss_C[i].mtx, m->mtx);
                    } else {
                        PSMTXIdentity(m->mtx);
                        work->models[lbl_1_bss_99C.v[i][j]].pos.x = lbl_1_bss_C[i].pos.x;
                        work->models[lbl_1_bss_99C.v[i][j]].pos.y = lbl_1_bss_C[i].pos.y;
                        work->models[lbl_1_bss_99C.v[i][j]].pos.z = lbl_1_bss_C[i].pos.z;
                        if (work->models[lbl_1_bss_99C.v[i][j]].pos.y <= 150.0f) {
                            work->models[lbl_1_bss_99C.v[i][j]].pos.y = 150.0f;
                        }
                    }
                    break;
                case 1:
                    PSMTXIdentity(m->mtx);
                    work->models[lbl_1_bss_99C.v[i][j]].pos.x = lbl_1_bss_C[i].pos.x;
                    work->models[lbl_1_bss_99C.v[i][j]].pos.y = lbl_1_bss_C[i].pos.y;
                    work->models[lbl_1_bss_99C.v[i][j]].pos.z = lbl_1_bss_C[i].pos.z;
                    if (work->models[lbl_1_bss_99C.v[i][j]].pos.y <= 150.0f) {
                        work->models[lbl_1_bss_99C.v[i][j]].pos.y = 150.0f;
                    }
                    break;
                case 2:
                    PSMTXIdentity(m->mtx);
                    work->models[lbl_1_bss_99C.v[i][j]].pos.x = 0.0f;
                    work->models[lbl_1_bss_99C.v[i][j]].pos.z = 0.0f;
                    work->models[lbl_1_bss_99C.v[i][j]].pos.y = lbl_1_bss_C[i].pos.y;
                    if (work->models[lbl_1_bss_99C.v[i][j]].pos.y <= 150.0f) {
                        work->models[lbl_1_bss_99C.v[i][j]].pos.y = 150.0f;
                    }
                    break;
                case 3:
                    PSMTXIdentity(m->mtx);
                    work->models[lbl_1_bss_99C.v[i][j]].pos.x = 0.0f;
                    work->models[lbl_1_bss_99C.v[i][j]].pos.y = 0.0f;
                    work->models[lbl_1_bss_99C.v[i][j]].pos.z = 0.0f;
                    break;
            }
            work->models[lbl_1_bss_99C.v[i][j]].pos.x += lbl_1_bss_8D8[lbl_1_bss_99C.v[i][j]].x;
            work->models[lbl_1_bss_99C.v[i][j]].pos.y += lbl_1_bss_8D8[lbl_1_bss_99C.v[i][j]].y;
            work->models[lbl_1_bss_99C.v[i][j]].pos.z += lbl_1_bss_8D8[lbl_1_bss_99C.v[i][j]].z;
            work->models[lbl_1_bss_99C.v[i][j] + 0xC].pos = work->models[lbl_1_bss_99C.v[i][j]].pos;
            work->models[lbl_1_bss_99C.v[i][j] + 0xC].pos.y = 101.0f;
        }
    }
}

void fn_1_40AC(M545Work *work)
{
    fn_1_373C(work);
    fn_1_3654(work);
    fn_1_8C4(0);
    fn_1_106C();
    fn_1_1474();
    lbl_1_bss_C[0].t98++;
    lbl_1_bss_C[1].t98++;
}

void fn_1_41D4(M545Work *work, s16 plNo)
{
    if (work->pl[plNo].btnDown & 0x100) {
        lbl_1_bss_C[plNo].cnt[0]++;
        lbl_1_bss_C[plNo].total[0]++;
    }
    if (work->pl[plNo].btnDown & 0x200) {
        lbl_1_bss_C[plNo].cnt[1]++;
        lbl_1_bss_C[plNo].total[1]++;
    }
    if (work->pl[plNo].btnDown & 0x800) {
        lbl_1_bss_C[plNo].cnt[3]++;
        lbl_1_bss_C[plNo].total[3]++;
    }
    if (work->pl[plNo].btnDown & 0x400) {
        lbl_1_bss_C[plNo].cnt[2]++;
        lbl_1_bss_C[plNo].total[2]++;
    }
    if (work->pl[plNo].btnDown & 0x40) {
        lbl_1_bss_C[plNo].cnt[4]++;
        lbl_1_bss_C[plNo].total[4]++;
    }
    if (work->pl[plNo].btnDown & 0x20) {
        lbl_1_bss_C[plNo].cnt[5]++;
        lbl_1_bss_C[plNo].total[5]++;
    }
}

s16 fn_1_4400(M545Work *work, s16 plNo)
{
    s16 i;
    s16 ret;

    ret = 1;
    for (i = 1; i <= lbl_1_bss_C[plNo].step; i++) {
        if (lbl_1_bss_C[plNo].cnt[lbl_1_bss_980[i].id] < 2) {
            ret = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_C[plNo].cnt[i] = 0;
    }
    return ret;
}

void fn_1_44D8(M545Work *work)
{
    s16 i;
    s16 j;
    s16 flag = 0;

    for (i = 0; i < 2; i++) {
        if (work->pl[i].dif == 0) {
            fn_1_41D4(work, i);
        }
        j = 1;
        flag = 0;
        for (; j <= lbl_1_bss_C[i].step; j++) {
            if (lbl_1_bss_C[i].cnt[lbl_1_bss_980[j].id] < 2) {
                flag = 1;
            }
        }
        if (flag == 1) {
            omVibrate(work->pl[i].plIdx, 1, 0xC, 0);
        }
        if (++lbl_1_bss_C[i].t9C >= 0x3C) {
            if (work->pl[i].dif != 0) {
                fn_1_762C(work, i);
            }
            lbl_1_bss_C[i].alive = fn_1_4400(work, i);
            lbl_1_bss_C[i].s5C = 1;
            lbl_1_bss_C[i].t9C = 0;
            lbl_1_bss_C[i].tA0 = 0;
        } else {
            lbl_1_bss_C[i].s5C = 0;
        }
    }
}

s16 fn_1_499C(M545Work *work, s16 arg1)
{
    f32 lim[2];
    M545Anim *anim;
    s16 i;
    s16 ret;

    ret = 0;
    anim = &work->anim[0];
    switch (anim->motNo) {
        case 2:
            if (arg1 == 0) {
                lim[0] = 13.0f;
                lim[1] = 13.9f;
            } else if (arg1 == 1) {
                lim[0] = 1.0f;
                lim[1] = 1.9f;
            }
            if ((anim->time >= lim[0] && anim->time <= lim[1]) || lbl_1_bss_19C.cnt50++ > 0x258) {
                lbl_1_bss_19C.cnt50 = 0;
                ret = 1;
            }
            break;
        default:
            lbl_1_bss_19C.cnt50 = 0;
            ret = 1;
            break;
    }
    if (arg1 == 1 && ret == 1) {
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_C[i].alive == 0) {
                omVibrate(work->pl[i].plIdx, 0x40, 0xC, 0);
            }
        }
    }
    return ret;
}

s16 fn_1_4B2C(M545Work *work, s16 arg1, s16 arg2)
{
    f32 frames;
    Vec v;
    M545Model *mdlA;
    M545Model *mdlB;
    M545Anim *anim;
    s16 ret;

    ret = 0;
    frames = 30.0f;
    switch (work->subE8) {
        case 0:
            Hu3DModelAttrReset(work->models[lbl_1_bss_99C.v[0][arg1]].modelId, 1);
            Hu3DModelAttrReset(work->models[lbl_1_bss_99C.v[1][arg1]].modelId, 1);
            Hu3DModelAttrReset(work->models[lbl_1_bss_99C.v[0][arg1] + 0xC].modelId, 1);
            Hu3DModelAttrReset(work->models[lbl_1_bss_99C.v[1][arg1] + 0xC].modelId, 1);
            lbl_1_bss_19C.unk8 = -8.259f;
            fn_1_2460(0);
            work->subE8++;
            break;
        case 1: {
            f32 target;
            f32 base;
            f32 step;

            mdlA = &work->models[lbl_1_bss_99C.v[0][arg1]];
            mdlB = &work->models[lbl_1_bss_99C.v[1][arg1]];
            base = 600.0f + 100.0f * arg2;
            target = 100.0f * arg2;
            lbl_1_bss_19C.unk8 -= 0.753f;
            lbl_1_bss_8D8[lbl_1_bss_99C.v[0][arg1]].y += lbl_1_bss_19C.unk8;
            lbl_1_bss_8D8[lbl_1_bss_99C.v[1][arg1]].y += lbl_1_bss_19C.unk8;
            step = M545_ABSD(base, target);
            base = M545_ABSD(base, lbl_1_bss_8D8[lbl_1_bss_99C.v[0][arg1]].y);
            if (step <= base) {
                lbl_1_bss_8D8[lbl_1_bss_99C.v[0][arg1]].y = target;
                lbl_1_bss_8D8[lbl_1_bss_99C.v[1][arg1]].y = target;
                work->subE8++;
                lbl_1_bss_C[0].step++;
                lbl_1_bss_C[1].step++;
            }
            base = 250.0f;
            target = 430.0f;
            step = (target - base) / (6.0f * frames);
            lbl_1_bss_8->target.y += step;
            base = 800.0f;
            target = 1400.0f;
            step = (target - base) / (6.0f * frames);
            lbl_1_bss_8->zoom += step;
            work->models[lbl_1_bss_99C.v[0][arg1] + 0xC].pos = work->models[lbl_1_bss_99C.v[0][arg1]].pos;
            work->models[lbl_1_bss_99C.v[1][arg1] + 0xC].pos = work->models[lbl_1_bss_99C.v[1][arg1]].pos;
            work->models[lbl_1_bss_99C.v[0][arg1] + 0xC].pos.y = 101.0f;
            work->models[lbl_1_bss_99C.v[1][arg1] + 0xC].pos.y = 101.0f;
            lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[0][arg1]] += 0.034f;
            lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[1][arg1]] += 0.034f;
            if (lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[0][arg1]] >= 1.0f) {
                lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[0][arg1]] = 1.0f;
                lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[1][arg1]] = 1.0f;
            }
            Hu3DModelTPLvlSet(work->models[lbl_1_bss_99C.v[0][arg1] + 0xC].modelId, lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[0][arg1]]);
            Hu3DModelTPLvlSet(work->models[lbl_1_bss_99C.v[1][arg1] + 0xC].modelId, lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[1][arg1]]);
            if (work->subE8 == 2) {
                omVibrate(work->pl[0].plIdx, 0xC, 0xC, 0);
                omVibrate(work->pl[1].plIdx, 0xC, 0xC, 0);
                if (arg2 != 0) {
                    v = work->models[0x24].pos;
                    v.y = (lbl_1_bss_C[0].pos.y - 60.0f) + (f32) (arg2 * 0x64);
                    v.z = lbl_1_bss_C[0].pos.z - 110.0f;
                    fn_1_1980(&v);
                    v.x += -50.0f;
                    fn_1_1980(&v);
                    v.x += 100.0f;
                    fn_1_1980(&v);
                    v = work->models[0x25].pos;
                    v.y = (lbl_1_bss_C[1].pos.y - 60.0f) + (f32) (arg2 * 0x64);
                    v.z = lbl_1_bss_C[1].pos.z - 110.0f;
                    fn_1_1980(&v);
                    v.x += -50.0f;
                    fn_1_1980(&v);
                    v.x += 100.0f;
                    fn_1_1980(&v);
                    fn_1_2460(arg2 + 1);
                } else {
                    fn_1_2460(1);
                }
                anim = &work->anim[0];
                anim->speed = 0.0f;
                anim = &work->anim[1];
                anim->speed = 0.0f;
                lbl_1_bss_C[0].mode = 1;
                lbl_1_bss_C[1].mode = 1;
            }
            break;
        }
        case 2:
            lbl_1_bss_C[0].scl.y -= 0.016f;
            lbl_1_bss_C[1].scl.y -= 0.016f;
            if (lbl_1_bss_C[0].scl.y <= 0.92f) {
                work->subE8++;
            }
            Hu3DModelScaleSetV(work->models[0x24].modelId, &lbl_1_bss_C[0].scl);
            Hu3DModelScaleSetV(work->models[0x25].modelId, &lbl_1_bss_C[1].scl);
            break;
        case 3:
            lbl_1_bss_C[0].scl.y += 0.016f;
            lbl_1_bss_C[1].scl.y += 0.016f;
            if (lbl_1_bss_C[0].scl.y >= 1.0f) {
                lbl_1_bss_19C.unk8 = 0.0f;
                work->subE8 = 0;
                anim = &work->anim[0];
                anim->speed = 1.0f;
                anim = &work->anim[1];
                anim->speed = 1.0f;
                lbl_1_bss_C[0].mode = 1;
                lbl_1_bss_C[1].mode = 1;
                ret = 1;
            }
            Hu3DModelScaleSetV(work->models[0x24].modelId, &lbl_1_bss_C[0].scl);
            Hu3DModelScaleSetV(work->models[0x25].modelId, &lbl_1_bss_C[1].scl);
            break;
    }
    return ret;
}

s16 fn_1_5794(M545Work *work, s16 plNo)
{
    Vec v;
    f32 div;
    s16 ret;
    s16 i;

    ret = 0;
    div = 10.0f;
    lbl_1_bss_C[plNo].mode = 1;
    lbl_1_bss_C[plNo].scl.y -= 1.0f / div;
    if (lbl_1_bss_C[plNo].scl.y <= 0.1f) {
        lbl_1_bss_C[plNo].scl.x = 0.1f;
        lbl_1_bss_C[plNo].scl.y = 0.1f;
        lbl_1_bss_C[plNo].scl.z = 0.1f;
        ret = 1;
    }
    Hu3DModelScaleSetV(work->models[plNo + 0x24].modelId, &lbl_1_bss_C[plNo].scl);
    if (ret == 1) {
        v = work->models[plNo + 0x24].pos;
        v.z = lbl_1_bss_C[plNo].pos.z - 40.0f;
        fn_1_1980(&v);
        v.x += -50.0f;
        fn_1_1980(&v);
        v.x += 100.0f;
        fn_1_1980(&v);
        lbl_1_bss_C[plNo].mode = 3;
        fn_1_24D8(9, 0x7F, (plNo * 32) + 0x30);
        for (i = 0; i < lbl_1_bss_C[plNo].step; i++) {
            lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x = lbl_1_bss_C[plNo].pos.x + lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x;
            lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y = 150.0f + 100.0f * i;
            lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].z = lbl_1_bss_C[plNo].pos.z + lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].z;
        }
    }
    return ret;
}

s16 fn_1_5BC4(M545Work *work, s16 plNo)
{
    f32 sp8;
    s16 ret;
    s16 i;
    M545Anim *anim;
    f32 hi;
    f32 lo;
    f32 d;

    ret = 0;
    sp8 = 50.0f;
    switch (work->subEC) {
        case 0:
            lbl_1_bss_19C.unk8 = 35.0f;
            anim = &work->anim[plNo];
            anim->shiftState = 1;
            anim->shiftMot = 3;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 10.0f;
            anim->shiftAttr = 0;
            anim->attrReset = 0x40000001;
            lbl_1_bss_C[plNo].mode = 2;
            for (i = 0; i < lbl_1_bss_C[plNo].step; i++) {
                lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x = lbl_1_bss_C[plNo].pos.x + lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x;
                lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y += 10.0f;
                lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].z = lbl_1_bss_C[plNo].pos.z + lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].z;
            }
            fn_1_2460((s16) (plNo + 0xA));
            work->subEC++;
            break;
        case 1:
            anim = &work->anim[plNo];
            if (anim->shiftState == 0) {
                anim->motPrev = anim->motNo = 3;
                anim->speed = 0.0f;
                lbl_1_bss_C[plNo].mode = 3;
                for (i = 0; i < lbl_1_bss_C[plNo].step; i++) {
                    lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y = lbl_1_bss_C[plNo].pos.y + lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y;
                }
                work->subEC++;
            }
            break;
        case 2:
            break;
        case 3:
            anim = &work->anim[plNo];
            anim->speed = 1.0f;
            anim->shiftState = 1;
            anim->shiftMot = 0;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 10.0f;
            anim->shiftAttr = 0;
            anim->attrReset = 0x40000001;
            work->subEC++;
            break;
        case 4:
            anim = &work->anim[plNo];
            if (anim->shiftState == 0) {
                anim = &work->anim[plNo];
                anim->motNo = 0;
                anim->attr = 0x40000001;
                ret = 1;
            }
            break;
    }
    if (work->subEC == 2) {
        for (i = 0; i < lbl_1_bss_C[plNo].step; i++) {
            lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y += lbl_1_bss_19C.unk8;
            hi = 250.0f + (f32) (i * 0x64);
            lo = 1300.0f + (f32) (i * 0x64);
            if (i != 0) {
                if (i % 2 != 0) {
                    lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x += 4.0f + 3.0f * (f32) (i / 2);
                } else {
                    lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x -= 4.0f + 3.0f * (f32) (i / 2);
                }
            }
            d = M545_ABSD(hi, lo);
            hi = M545_ABSD(hi, lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y);
            if (d <= hi) {
                lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].y = lo;
                work->subEC = 3;
            }
            if ((lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[plNo][i]] -= 0.034f) <= 0.0f) {
                lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[plNo][i]] = 0.0f;
            }
            Hu3DModelTPLvlSet(work->models[lbl_1_bss_99C.v[plNo][i] + 0xC].modelId, lbl_1_bss_19C.tpLvl[lbl_1_bss_99C.v[plNo][i]]);
        }
        lbl_1_bss_19C.unk8 -= 0.4f;
    }
    return ret;
}

void fn_1_6590(M545Work *work)
{
    switch (lbl_1_bss_C[0].step) {
        case 2:
            fn_1_6668(work, 0.7f);
            break;
        case 3:
            fn_1_6668(work, 0.8f);
            break;
        case 4:
            fn_1_6668(work, 0.9f);
            break;
        case 5:
            fn_1_6668(work, 1.0f);
            break;
        case 6:
            fn_1_6668(work, 1.1f);
            break;
        case 0:
        case 1:
            break;
    }
}

void fn_1_6668(M545Work *work, f32 speed)
{
    s16 i;
    s16 j;
    M545Anim *anim;

    switch (lbl_1_bss_19C.unk2) {
        case 0:
            for (i = 0; i < 2; i++) {
                anim = &work->anim[i];
                anim->shiftState = 1;
                anim->shiftMot = 2;
                anim->shiftSpeed = 0.0f;
                anim->shiftLen = 14.0f;
                anim->shiftAttr = 0;
                anim->attrReset = 0x40000001;
                lbl_1_bss_C[i].mode = 1;
                for (j = 0; j < 6; j++) {
                    lbl_1_bss_C[i].ang[j] = 30.0f * j + 180.0f * i;
                }
            }
            lbl_1_bss_19C.unk2++;
            return;
        case 1:
            for (i = 0; i < 2; i++) {
                anim = &work->anim[i];
                if (anim->shiftState == 0) {
                    anim = &work->anim[i];
                    anim->motNo = 2;
                    anim->speed = speed;
                    anim->time = 7.0f * i;
                    anim->attr = 0x40000001;
                    lbl_1_bss_19C.unk2 = 2;
                }
                lbl_1_bss_C[i].mode = 1;
            }
            return;
        case 2:
            for (i = 0; i < 2; i++) {
                anim = &work->anim[i];
                anim->speed = speed;
                lbl_1_bss_C[i].mode = 1;
                fn_1_6BC4(work, i, anim->speed);
            }
            break;
    }
}

void fn_1_695C(M545Work *work, s16 plNo, f32 ang)
{
    Vec v;
    s16 i;
    M545Model *m;

    ang += 90.0f;
    for (i = 0; i < lbl_1_bss_C[plNo].step; i++) {
        m = &work->models[lbl_1_bss_99C.v[plNo][i]];
        v = m->pos;
        v.x = 100.0 * (i * cos(1.5707963267948966));
        v.y = 100.0 * (i * sin(1.5707963267948966));
        m->pos.x = 100.0 * (i * cos(3.141592653589793 * ang / 180.0));
        m->pos.y = 100.0 * (i * sin(3.141592653589793 * ang / 180.0));
        PSVECSubtract(&m->pos, &v, &v);
    }
}

void fn_1_6BC4(M545Work *work, s16 plNo, f32 speed)
{
    s16 i;

    for (i = 0; i < lbl_1_bss_C[plNo].step; i++) {
        lbl_1_bss_8D8[lbl_1_bss_99C.v[plNo][i]].x = 1.5 * ((f32) i * sin(3.141592653589793 * lbl_1_bss_C[plNo].ang[i] / 180.0));
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_C[plNo].ang[i] += 20.0f * speed;
    }
}

s32 fn_1_6D40(M545Work *work)
{
    f32 frames;
    f32 from;
    f32 to;
    f32 temp;
    s32 ret;

    ret = 0;
    frames = 100.0f;
    from = 430.0f;
    to = 250.0f;
    temp = (to - from) / frames;
    lbl_1_bss_8->target.y += temp;
    temp = M545_ABSD(from, to);
    from = M545_ABSD(from, lbl_1_bss_8->target.y);
    if (temp <= from) {
        lbl_1_bss_8->target.y = to;
    }
    from = 1400.0f;
    to = 800.0f;
    temp = (to - from) / frames;
    lbl_1_bss_8->zoom += temp;
    temp = M545_ABSD(from, to);
    from = M545_ABSD(from, lbl_1_bss_8->zoom);
    if (temp <= from) {
        lbl_1_bss_8->zoom = to;
    }
    from = -20.0f;
    to = 0.0f;
    temp = (to - from) / frames;
    lbl_1_bss_8->rot.x += temp;
    temp = M545_ABSD(from, to);
    from = M545_ABSD(from, lbl_1_bss_8->rot.x);
    if (temp <= from) {
        lbl_1_bss_8->rot.x = to;
        ret = 1;
    }
    return ret;
}

s32 fn_1_70E8(M545Work *work)
{
    f32 frames;
    f32 from;
    f32 to;
    f32 temp;
    s32 ret;
    s16 limit;

    ret = 0;
    frames = 30.0f;
    switch (work->mode) {
        case 0:
            if (lbl_1_bss_19C.winner == -1) {
                limit = 0xB4;
            } else {
                limit = 0x3C;
            }
            if (lbl_1_bss_19C.unk6++ > limit) {
                work->mode++;
            }
            break;
        case 1:
            if (lbl_1_bss_19C.winner == -1) {
                work->mode = 0x3E7;
            } else if (fn_1_5BC4(work, lbl_1_bss_19C.winner) != 0) {
                work->mode++;
                lbl_1_bss_19C.camY = lbl_1_bss_8->target.y;
                lbl_1_bss_19C.camZoom = lbl_1_bss_8->zoom;
            }
            break;
        case 2:
            from = lbl_1_bss_19C.camY;
            to = 250.0f;
            temp = (to - from) / frames;
            lbl_1_bss_8->target.y += temp;
            temp = M545_ABSD(from, to);
            from = M545_ABSD(from, lbl_1_bss_8->target.y);
            if (temp <= from) {
                lbl_1_bss_8->target.y = to;
            }
            from = 0.0f;
            to = -150.0f + 300.0f * lbl_1_bss_19C.winner;
            temp = (to - from) / frames;
            lbl_1_bss_8->target.x += temp;
            temp = M545_ABSD(from, to);
            from = M545_ABSD(from, lbl_1_bss_8->target.x);
            if (temp <= from) {
                lbl_1_bss_8->target.x = to;
                work->mode++;
                ret = 1;
            }
            from = lbl_1_bss_19C.camZoom;
            to = 550.0f;
            temp = (to - from) / frames;
            lbl_1_bss_8->zoom += temp;
            temp = M545_ABSD(from, to);
            from = M545_ABSD(from, lbl_1_bss_8->zoom);
            if (temp <= from) {
                lbl_1_bss_8->zoom = to;
            }
            break;
        case 3:
            work->mode = 0x3E7;
            work->subE4 = 0;
            ret = 1;
            break;
        default:
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_762C(M545Work *work, s16 plNo)
{
    s32 r;
    s16 lvl;
    s16 i;

    lvl = work->pl[plNo].dif - 1;
    r = frandmod(0x65);
    i = lbl_1_bss_C[plNo].step;
    if (i >= 6) {
        lbl_1_bss_C[plNo].s06++;
    }
    if (lvl == 0 && i >= 3 && lbl_1_bss_980[i].timer < 0x3C) {
        r = 0x65;
    }
    if (lbl_1_data_2D8[lvl][lbl_1_bss_C[plNo].step - 1] >= r && lbl_1_bss_C[plNo].s06 < 0x14) {
        for (i = 0; i <= 5; i++) {
            lbl_1_bss_C[plNo].cnt[i] = 3;
        }
        return;
    }
    for (i = 0; i <= 5; i++) {
        lbl_1_bss_C[plNo].cnt[i] = 0;
    }
}

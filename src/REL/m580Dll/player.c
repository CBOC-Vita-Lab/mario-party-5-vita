#include "REL/m580Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "humath.h"
#include "math.h"
#include "string.h"

void fn_1_2A10(OMOBJ *obj);
void fn_1_2EA0(OMOBJ *obj);
void fn_1_37C0(OMOBJ *obj);
void fn_1_3B30(OMOBJ *obj);
void fn_1_3E94(OMOBJ *obj);
void fn_1_4124(OMOBJ *obj, s32 sfx);
void fn_1_4198(OMOBJ *obj);
void fn_1_440C(OMOBJ *obj);
void fn_1_4488(OMOBJ *obj);
void fn_1_4DDC(OMOBJ *obj);
s32 fn_1_4F58(OMOBJ *obj, Vec *target, float rotSpeed, float speed);
s32 fn_1_5504(OMOBJ *obj);
s32 fn_1_55A0(OMOBJ *obj);
s32 fn_1_5704(void);
s32 fn_1_5770(OMOBJ *obj);
s32 fn_1_583C(OMOBJ *obj);
void fn_1_5C64(OMOBJ *obj, void (*func)(OMOBJ *obj));
void fn_1_6548(OMOBJ *obj);
s32 fn_1_78B4(OMOBJ *obj);
void fn_1_6450(OMOBJ *obj);
void fn_1_6754(OMOBJ *obj);
void fn_1_6878(OMOBJ *obj);
void fn_1_6D84(OMOBJ *obj);
void fn_1_6FC4(OMOBJ *obj);
void fn_1_74D4(OMOBJ *obj);
s32 fn_1_5CB0(OMOBJ *obj, Vec *target, float rot, float speed);
s32 fn_1_63D4(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_B0;
void fn_1_83FC(OMOBJ *obj);

#define M580_RAND01() (1.52587890625e-05 * (float)(s32)(u16)frand())
s32 fn_1_58D8(M580Collider *self, M580Collider *other);
void fn_1_5A14(OMOBJ *obj);
void fn_1_5B94(OMOBJ *obj);
void fn_1_7634(OMOBJ *obj, u32 motion);
s32 fn_1_774C(OMOBJ *obj);
OMOBJ *fn_1_7818(OMOBJ *obj);
float fn_1_79C4(OMOBJ *obj, Vec *target);
float fn_1_7A6C(OMOBJ *obj, Vec *target);

static u32 lbl_1_data_90[8] = {
    0x8700D5,
    0x8700D6,
    0x8700D7,
    0x8700D8,
    0x8700D9,
    0x8C008E,
    0x8C008F,
    0x8C0090,
};

typedef struct M580PlayerMotion_s {
    u16 motion;
    float shift;
    u32 attr;
} M580PlayerMotion;

static M580PlayerMotion lbl_1_data_B0[9] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.1f, 0 },
    { 3, 0.1f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.15f, 0 },
    { 6, 0.2f, 0x40000001 },
    { 6, 0.2f, 0x40000001 },
    { 7, 0.2f, 0 },
};
static Vec lbl_1_data_11C[4] = {
    { -550.0f, 0.0f, -100.0f },
    { -250.0f, 0.0f, 100.0f },
    { 250.0f, 0.0f, 100.0f },
    { 550.0f, 0.0f, -100.0f },
};
static float lbl_1_data_14C[4] = { 90.0f, 90.0f, 270.0f, 270.0f };
static Vec lbl_1_data_15C[2] = { { 0.0f, -10.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
static Vec lbl_1_data_174[2] = { { -1200.0f, 0.0f, 0.0f }, { 1200.0f, 0.0f, 0.0f } };
static Vec lbl_1_data_18C[4] = {
    { -140.0f, 0.0f, 0.0f },
    { 140.0f, 0.0f, 0.0f },
    { -600.0f, 0.0f, 0.0f },
    { 600.0f, 0.0f, 0.0f },
};
static Vec lbl_1_data_1BC[2] = { { 200.0f, 0.0f, 0.0f }, { -200.0f, 0.0f, 0.0f } };
static s32 lbl_1_data_1D4[2] = { 0x86000B, 0x86000C };
static s32 lbl_1_data_1DC[2] = { 0x86000D, 0x86000E };

typedef struct M580CpuLevel_s {
    float f[4];
    s32 a;
    s32 b;
} M580CpuLevel;

static M580CpuLevel lbl_1_data_208[4] = {
    { { 0.3f, 0.2f, 0.05f, 0.0f }, 10, 6 },
    { { 0.5f, 0.4f, 0.2f, 0.0f }, 9, 4 },
    { { 0.7f, 0.6f, 0.5f, 0.15f }, 8, 3 },
    { { 0.95f, 0.8f, 0.8f, 0.3f }, 7, 2 },
};
static Vec lbl_1_data_268[4] = {
    { -700.0f, 0.0f, -400.0f },
    { -700.0f, 0.0f, 400.0f },
    { 700.0f, 0.0f, -400.0f },
    { 700.0f, 0.0f, 400.0f },
};

static s32 lbl_1_bss_50;
static float lbl_1_bss_54[4];
static Vec lbl_1_bss_64[4];
static s16 lbl_1_bss_94[2];
static s16 lbl_1_bss_98;
static OMOBJ *lbl_1_bss_9C[5];

// NONMATCHING: only the symbol name of lbl_1_bss_94[1] differs (original names the unnamed gap at bss+0x96); same address, same code
void fn_1_2804(HUPROCESS *process)
{
    s32 cnt[2] = { 0, 0 };
    s32 slot[2] = { 0, 2 };
    s32 team[4];
    s32 bad;
    s32 grp;
    OMOBJ *obj;
    s32 i;

    bad = 0;
    for (i = 0; i < 4; i++) {
        grp = GwPlayerConf[i].grp;
        team[i] = grp;
        if (grp >= 2) {
            bad = 1;
        } else {
            cnt[grp]++;
        }
    }
    if (cnt[0] != 2 || cnt[1] != 2) {
        bad = 1;
    }
    if (bad != 0) {
        for (i = 0; i < 4; i++) {
            team[i] = i >> 1;
        }
    }
    omMakeGroupEx(process, 0, 4);
    lbl_1_bss_98 = -1;
    lbl_1_bss_94[0] = lbl_1_bss_94[1] = -1;
    lbl_1_bss_50 = 0;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_9C[i] = omAddObjEx(process, 0x32, 2, 8, 0, fn_1_2A10);
        obj->work[0] = i;
        grp = team[i];
        obj->work[1] = grp;
        obj->work[2] = slot[grp]++;
        fn_1_1E14(i, grp, GwPlayerConf[i].charNo);
    }
}

void fn_1_29EC(void)
{
    CharModelKill(-1);
}

void fn_1_2A10(OMOBJ *obj)
{
    M580PlayerWork *work;
    s32 charNo;
    s16 mdl;
    s16 hook;
    s16 mtn;
    s32 i;
    s32 no;
    s32 team;
    s32 slot;
    char *name;
    M580ShadowEntry *shadow;
    M580Collider *collider;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580PlayerWork), HU_MEMNUM_OVL);
    work = obj->data;
    memset(work, 0, sizeof(M580PlayerWork));
    obj->stat |= 0x100;
    no = obj->work[0];
    work->no = no;
    team = obj->work[1];
    work->team = team;
    slot = obj->work[2];
    work->slot = slot;
    charNo = GwPlayerConf[no].charNo;
    work->charNo = charNo;
    work->dif = GwPlayerConf[no].dif & 3;
    work->cpu = GwPlayerConf[no].type;
    work->unk30 = 0;
    mdl = CharModelCreate(charNo, 8);
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 5);
    CharEffectLayerSet(5);
    for (i = 0; i < 8; i++) {
        mtn = CharMotionCreate(charNo, lbl_1_data_90[i]);
        obj->mtnId[i] = mtn;
        if (i == 6) {
            Hu3DMotionAttrSet(mtn, 1);
        }
    }
    CharMotionDataClose(charNo);
    if (lbl_1_bss_98 < 0) {
        hook = lbl_1_bss_98 = Hu3DModelCreate(HuDataSelHeapReadNum(0x86000A, HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        hook = Hu3DModelLink(lbl_1_bss_98);
    }
    name = CharModelItemHookGet(charNo, 8, 2);
    Hu3DModelHookSet(mdl, name, hook);
    hook = Hu3DModelLink(lbl_1_bss_98);
    name = CharModelItemHookGet(charNo, 8, 3);
    Hu3DModelHookSet(mdl, name, hook);
    if (lbl_1_bss_94[team] < 0) {
        hook = lbl_1_bss_94[team] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1D4[team], HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        hook = Hu3DModelLink(lbl_1_bss_94[team]);
    }
    name = CharModelItemHookGet(charNo, 8, 0);
    Hu3DModelHookSet(mdl, name, hook);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1DC[team], HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 5);
    work->shadowOn = 0;
    work->shadowAlpha = 0.0f;
    work->motion = -1;
    fn_1_7634(obj, 0);
    work->pos = lbl_1_data_11C[slot];
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->rotY = lbl_1_data_14C[slot];
    work->unk9C = ((work->slot ^ lbl_1_bss_50) & 1) == 0;
    shadow = &work->shadow;
    shadow->enabled = 1;
    shadow->type = charNo;
    shadow->unk08 = team;
    shadow->pos = &work->pos;
    shadow->offset = lbl_1_data_15C;
    shadow->rotY = &work->rotY;
    fn_1_ED34(shadow);
    collider = &work->collider;
    collider->flags = 0;
    collider->mask = 7;
    collider->shape = 0;
    collider->id = no;
    collider->kind = 0;
    collider->user = obj;
    collider->callback = fn_1_5A14;
    collider->hitCallback = fn_1_58D8;
    collider->u.dyn.pos = &work->pos;
    collider->u.dyn.vel = &work->vel;
    collider->u.dyn.prevPos = *collider->u.dyn.pos;
    collider->u.dyn.radius = 40.0f;
    collider->u.dyn.mass = 0.5f;
    fn_1_11DC4(collider);
    work->state = 0;
    work->voiceVol = 1;
    work->sfx = -1;
    obj->objFunc = fn_1_2EA0;
}

void fn_1_2EA0(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *other;
    Vec prev;
    Vec target;
    float x;
    float y;
    float rot;
    s32 idx;
    s32 padB;
    OMOBJ *partnerObj;
    s32 pad;

    work = obj->data;
    partnerObj = fn_1_7818(obj);
    other = partnerObj->data;
    work->btnDown = 0;
    work->btn = 0;
    work->stickAng = 0.0f;
    work->stickLen = 0.0f;
    switch (work->state) {
        case 0:
            prev = work->pos;
            if (fn_1_89A8(work->slot, &work->pos, &work->rotY) != 0) {
                PSVECSubtract(&work->pos, &prev, &work->vel);
                if (work->frame == 0 || PSVECMag(&work->vel) < 1.0) {
                    fn_1_7634(obj, 0);
                } else {
                    fn_1_7634(obj, 1);
                }
                fn_1_3B30(obj);
                return;
            }
            idx = work->slot;
            lbl_1_bss_64[idx] = work->pos;
            lbl_1_bss_54[idx] = work->rotY;
            work->shadowOn = 1;
            work->collider.flags |= 1;
            work->state++;
            work->timer = 0;
        case 1:
            work->state++;
            work->timer = 0;
            work->unk9C = ((work->slot ^ lbl_1_bss_50) & 1) == 0;
            work->unk30 = 0;
        case 2:
            if (fn_1_1D04() < 2) {
                work->state = 7;
                break;
            }
            if (MgSeqModeGet() == 6) {
                work->state = 7;
                break;
            }
            idx = (work->slot & 3) ^ (lbl_1_bss_50 & 1);
            target = lbl_1_bss_64[idx];
            rot = lbl_1_bss_54[idx];
            if (++work->timer < 180.0 && fn_1_4F58(obj, &target, rot, 3.0f) == 0) {
                break;
            }
            work->state++;
            work->timer = 0;
            work->unk98 = 0;
        case 3:
            if (MgSeqModeGet() == 6) {
                work->state = 7;
                break;
            }
            idx = (work->slot & 3) ^ (lbl_1_bss_50 & 1);
            if ((idx & 1) == 0) {
                target = lbl_1_data_18C[work->team];
            } else {
                target = lbl_1_bss_64[idx];
            }
            rot = lbl_1_bss_54[idx];
            fn_1_4F58(obj, &target, rot, 2.0f);
            if (fn_1_D544() != 0) {
                break;
            }
            work->unk98 = 0;
            if (work->unk9C != 0) {
                work->state++;
                work->timer = 0;
            } else {
                work->state += 2;
                work->timer = 0;
            }
        case 4:
            if (MgSeqModeGet() == 6) {
                work->state = 7;
                break;
            }
            if (work->cpu != 0) {
                fn_1_5B94(obj);
            } else {
                pad = GwPlayerConf[work->no].padNo;
                work->btn = HuPadBtn[pad];
                work->btnDown = HuPadBtnDown[pad];
            }
            if (fn_1_D6EC() != 0) {
                break;
            }
            work->state++;
            work->timer = 0;
        case 5:
            if (++work->timer < 18.0) {
                break;
            }
            work->state++;
            work->timer = 0;
        case 6:
            if (MgSeqModeGet() == 6) {
                work->state++;
            } else if (fn_1_D544() != 0) {
                work->state = 1;
                work->timer = 0;
                if (work->no == 0) {
                    lbl_1_bss_50 ^= 1;
                    HuAudFXPlay(0x965);
                    fn_1_246C(180);
                }
                if (work->team == fn_1_D7B8()) {
                    fn_1_7634(obj, 6);
                    work->busy = 1;
                    fn_1_4124(obj, 0x1F8);
                }
            } else if (work->cpu != 0) {
                fn_1_5B94(obj);
            } else {
                padB = GwPlayerConf[work->no].padNo;
                x = HuPadStkX[padB];
                y = -HuPadStkY[padB];
                work->btn = HuPadBtn[padB];
                work->btnDown = HuPadBtnDown[padB];
                work->stickAng = 180.0 * (atan2(x, y) / 3.141592653589793);
                work->stickLen = 0.017857144f * sqrtf(x * x + y * y);
                if (work->stickLen > 1.0f) {
                    work->stickLen = 1.0f;
                }
            }
            break;
        case 7:
            if (MgSeqModeGet() == 5) {
                PSVECScale(&work->vel, &work->vel, 0.98f);
                break;
            }
            work->state++;
            work->timer = 0;
            work->unk90 = 1;
            work->shadowOn = 0;
        case 8:
            if (++work->timer >= 10) {
                fn_1_7634(obj, 0);
                work->state = 0;
                obj->objFunc = fn_1_37C0;
            }
            break;
    }
    if (work->motion == 6 && work->motionTime > 60.0) {
        work->busy = 0;
    }
    fn_1_4488(obj);
    fn_1_4198(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_3B30(obj);
}

void fn_1_37C0(OMOBJ *obj)
{
    M580PlayerWork *work;
    float x;
    s32 t;
    s32 done;

    work = obj->data;
    work->btnDown = 0;
    work->btn = 0;
    work->stickAng = 0.0f;
    work->stickLen = 0.0f;
    switch (work->state) {
        case 0:
            fn_1_7634(obj, 0);
            work->unk90 = 1;
            work->busy = 0;
            work->state++;
        case 1:
            PSVECScale(&work->vel, &work->vel, 0.98f);
            if (MgSeqModeGet() == 6) {
                break;
            }
            work->state++;
            work->timer = 0;
        case 2:
            t = work->timer;
            work->timer = t + 1;
            x = work->pos.x;
            if ((x > -800.0 && x < 800.0) || t > 60.0) {
                work->collider.flags &= ~1;
            }
            if (t > 120.0) {
                work->collider.flags |= 1;
            }
            done = fn_1_4F58(obj, &lbl_1_data_11C[work->slot], 0.0f, 1.5f);
            if (done != 0 || !(t < 180.0)) {
                work->state++;
                work->collider.flags |= 1;
                fn_1_1EC4(work->no);
            }
            break;
        case 3:
            fn_1_4F58(obj, &lbl_1_data_11C[work->slot], 0.0f, 1.0f);
            if (MgSeqModeGet() == 8 && fn_1_1EE4() != 0) {
                work->voiceVol = 0;
                CharModelVoiceVolSet(work->charNo, 127);
                if (fn_1_1D40(work->no) >= 0) {
                    fn_1_7634(obj, 7);
                    CharFXPlayPan(work->charNo, 0x1FA, fn_1_2004(&work->pos));
                } else {
                    fn_1_7634(obj, 8);
                    fn_1_1F34(work->no);
                }
                work->state++;
            }
            break;
        case 4:
            if (fn_1_774C(obj) != 0) {
                work->state++;
            }
            break;
        case 5:
            break;
    }
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_3B30(obj);
}

void fn_1_3B30(OMOBJ *obj)
{
    M580PlayerWork *work;
    float x;
    float z;
    float ang;
    float rad;

    work = obj->data;
    work->frame++;
    work->motionTime++;
    if (work->busy != 0 && fn_1_774C(obj) != 0) {
        work->busy = 0;
    }
    if (fn_1_D30C(NULL, NULL) == obj) {
        work->collider.flags |= 0x10;
    } else {
        work->collider.flags &= ~0x10;
    }
    if (work->shadowOn != 0) {
        if ((work->shadowAlpha += 0.05) > 1.0) {
            work->shadowAlpha = 1.0f;
        }
    } else {
        if ((work->shadowAlpha -= 0.05) <= 0.0) {
            work->shadowAlpha = 0.0f;
        }
    }
    if (fn_1_D6EC() != 0 && work->unk9C == 0) {
        rad = 350.0f;
        x = work->pos.x;
        z = work->pos.z;
        if (sqrtf(x * x + z * z) < rad) {
            ang = 180.0 * (atan2(x, z) / 3.141592653589793);
            work->pos.x = rad * sin(3.141592653589793 * ang / 180.0);
            work->pos.z = rad * cos(3.141592653589793 * ang / 180.0);
        }
    }
    fn_1_3E94(obj);
}

void fn_1_3E94(OMOBJ *obj)
{
    M580PlayerWork *work;
    Vec rPos;
    Vec lPos;
    s32 charNo;
    s16 mdl;
    s32 side;
    char *lName;
    char *rName;

    work = obj->data;
    side = 0;
    CharModelVoicePanSet(work->charNo, fn_1_2004(&work->pos));
    if (work->voiceVol != 0) {
        CharModelVoiceVolSet(work->charNo, fn_1_2098(&work->pos));
    }
    if (((work->frame ^ work->no) & 1) != 0 && PSVECMag(&work->vel) > 2.0) {
        charNo = work->charNo;
        mdl = obj->mdlId[0];
        lName = CharModelItemHookGet(charNo, 8, 2);
        rName = CharModelItemHookGet(charNo, 8, 3);
        Hu3DModelObjPosGet(mdl, lName, &lPos);
        Hu3DModelObjPosGet(mdl, rName, &rPos);
        if (lPos.y < rPos.y) {
            fn_1_EBCC(&lPos);
            side = 1;
        } else {
            fn_1_EBCC(&rPos);
            side = 0;
        }
        if (work->frame > 30.0 && work->footSide != side) {
            fn_1_212C(0x961, &work->pos);
        }
        work->footSide = side;
    }
    if (MgSeqModeGet() == 5) {
        if (work->unkC0 != 0) {
            work->unkC4 = 0;
        } else {
            if (++work->unkC4 < 18) {
                work->unkC0 = work->unkBC;
            }
        }
        if (work->unkBC == 0 && work->unkC0 != 0) {
            fn_1_212C(0x967, &work->pos);
        }
        work->unkBC = work->unkC0;
        work->unkC0 = 0;
        if (work->unkCC != 0) {
            work->unkD0 = 0;
        } else {
            if (++work->unkD0 < 18) {
                work->unkCC = work->unkC8;
            }
        }
        if (work->unkC8 == 0 && work->unkCC != 0) {
            fn_1_212C(0x968, &work->pos);
        }
        work->unkC8 = work->unkCC;
        work->unkCC = 0;
    }
    if (work->sfx != -1) {
        if (HuAudFXStatusGet(work->sfx) == 2) {
            fn_1_2318(work->sfx, &work->pos);
            return;
        }
        work->sfx = -1;
    }
}

void fn_1_4124(OMOBJ *obj, s32 sfx)
{
    M580PlayerWork *work;
    s16 pan;

    work = obj->data;
    pan = fn_1_2004(&work->pos);
    work->sfx = CharFXPlayVolPan(work->charNo, sfx, fn_1_2098(&work->pos), pan);
}

void fn_1_4198(OMOBJ *obj)
{
    M580PlayerWork *work;
    float len;
    float spd;
    float vx;
    float vz;

    work = obj->data;
    len = work->stickLen;
    if (work->unk98 == 0 && fn_1_D544() == 0 && (fn_1_D6EC() == 0 || work->unk9C == 0)) {
        if (obj == fn_1_D30C(NULL, NULL)) {
            len *= 0.7;
        }
        if (len > 0.05f && work->unk90 == 0) {
            if (work->unkA8 == 0) {
                work->rotY = fn_1_2634(work->rotY, work->stickAng, 0.3f);
            }
            if (work->busy == 0) {
                vx = 0.01666666753590107 * (1000.0 * (len * sin(3.141592653589793 * work->stickAng / 180.0)));
                vz = 0.01666666753590107 * (1000.0 * (len * cos(3.141592653589793 * work->stickAng / 180.0)));
                work->vel.x = work->vel.x + 0.03 * (vx - work->vel.x);
                work->vel.z = work->vel.z + 0.03 * (vz - work->vel.z);
                fn_1_7634(obj, 1);
                spd = 1.2f * len;
                Hu3DMotionSpeedSet(obj->mdlId[0], spd);
            }
        } else {
            if (work->busy == 0) {
                fn_1_7634(obj, 0);
            }
            PSVECScale(&work->vel, &work->vel, 0.99f);
        }
    }
}

void fn_1_440C(OMOBJ *obj)
{
    M580PlayerWork *work = obj->data;

    work->unkA4 = 0;
    work->unkA8 = 0;
    work->unkAC = 0;
    work->unkB0 = 0;
    work->unkB4 = 0;
    work->unkB8 = 0;
    CharMotionSpeedSet(work->charNo, 1.0f);
}

void fn_1_4488(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *partner;
    OMOBJ *partnerObj;
    OMOBJ *hitter;
    Vec ppos;
    Vec target;
    Vec pvel;
    float reach;
    float len;
    float range;
    float t;
    float ang;
    s32 ok;

    work = obj->data;
    reach = 120.0f;
    work->collider.flags &= ~4;
    if (fn_1_D544() != 0) {
        fn_1_440C(obj);
        return;
    }
    if (fn_1_D6EC() != 0 && work->unk9C != 0) {
        fn_1_4DDC(obj);
        return;
    }
    if (work->unkA4 != 0) {
        work->unkA4--;
    }
    if (work->unkB8 != 0) {
        work->unkB8--;
    }
    if (work->unkAC != 0) {
        work->unkAC--;
    }
    if (work->unkB4 != 0) {
        work->unkB4--;
        PSVECScale(&work->vel, &work->vel, 0.9f);
        work->collider.flags |= 4;
    }
    if (work->motion == 2 && work->motionTime > 60) {
        work->busy = 0;
    }
    partnerObj = fn_1_7818(obj);
    partner = partnerObj->data;
    hitter = fn_1_D30C(&ppos, &pvel);
    len = sqrtf(pvel.x * pvel.x + pvel.z * pvel.z);
    if (hitter != obj) {
        work->unkA4 = 0;
        work->unkA8 = 0;
        work->unkB0 = 0;
        if (work->unkB8 == 0) {
            ok = 0;
            if (work->unkAC == 0) {
                range = 45.0f;
                ok = 1;
            } else {
                range = 120.0f;
                ok = 1;
            }
            if (hitter != NULL && hitter->work[0] >= 4) {
                ok = 0;
            }
            if (ok != 0 && fn_1_D054(&work->pos, work->rotY, range, reach) != 0) {
                hitter = fn_1_D390(NULL, 1.0f, NULL, obj);
                work->unkA4 = 30;
                fn_1_7634(obj, 4);
                work->busy = 1;
            }
        }
        if (work->unkB4 == 0 && hitter != obj && (work->btnDown & 0x200) != 0) {
            fn_1_7634(obj, 5);
            work->busy = 1;
        }
        if (work->motion == 5 && work->motionTime == 12) {
            work->vel.x = 0.01666666753590107 * (100.0 * (15.0 * sin(3.141592653589793 * work->rotY / 180.0)));
            work->vel.z = 0.01666666753590107 * (100.0 * (15.0 * cos(3.141592653589793 * work->rotY / 180.0)));
            work->unkB4 = 18;
        }
    }
    while (hitter == obj) {
        if (fn_1_7A6C(obj, &ppos) > 80.0 + reach) {
            hitter = fn_1_D390(NULL, 1.0f, NULL, NULL);
            break;
        } else {
            work->unkB0++;
            ang = work->rotY;
            ppos.x = work->pos.x + reach * sin(3.141592653589793 * ang / 180.0);
            ppos.y = work->pos.y;
            ppos.z = work->pos.z + reach * cos(3.141592653589793 * ang / 180.0);
            pvel.x = pvel.y = pvel.z = 0.0f;
            if (work->motion != 2) {
                if ((work->btnDown & 0x200) != 0) {
                    fn_1_7634(obj, 2);
                    work->busy = 1;
                }
            } else {
                PSVECScale(&work->vel, &work->vel, 0.98f);
                if (work->motionTime < 24) {
                    if (CharMotionTimeGet(work->charNo) >= 15.0) {
                        CharMotionSpeedSet(work->charNo, 0.0f);
                    }
                } else {
                    CharMotionSpeedSet(work->charNo, 1.0f);
                }
                if (work->motionTime == 28) {
                    work->unkB8 = 12;
                    ang = work->rotY;
                    t = 66.66667f;
                    pvel.x = t * sin(3.141592653589793 * ang / 180.0);
                    pvel.y = 20.000002f;
                    pvel.z = t * cos(3.141592653589793 * ang / 180.0);
                    hitter = fn_1_D390(NULL, 1.0f, NULL, NULL);
                    omVibrate(work->no, 20, 6, 6);
                }
            }
            if (hitter != NULL && (work->btn & 0x400) != 0) {
                fn_1_7634(obj, 3);
                work->busy = 1;
            }
            if (hitter != NULL) {
                if (work->unkA8 == 0) {
                    if (work->unkA4 == 0 && (work->btn & 0x100) != 0) {
                        work->unkA8 = 1;
                    }
                } else {
                    if (work->unkA8 == 1) {
                        fn_1_7634(obj, 3);
                        work->busy = 1;
                    }
                    t = fn_1_7A6C(obj, &partner->pos) / 33.33333507180214;
                    target.x = partner->pos.x + partner->vel.x * t;
                    target.y = partner->pos.y;
                    target.z = partner->pos.z + partner->vel.z * t;
                    work->rotY = fn_1_2634(work->rotY, fn_1_79C4(obj, &target), 0.3f);
                    work->unkA8++;
                }
            }
            if (hitter != NULL && work->motion == 3 && work->motionTime == 13) {
                work->unkB8 = 12;
                partner->unkAC = 90;
                ang = work->rotY;
                t = 33.333336f;
                pvel.x = t * sin(3.141592653589793 * ang / 180.0);
                pvel.z = t * cos(3.141592653589793 * ang / 180.0);
                hitter = fn_1_D390(NULL, 1.0f, NULL, NULL);
                omVibrate(work->no, 12, 6, 6);
            }
            fn_1_D390(&ppos, 0.3f, &pvel, hitter);
            break;
        }
    }
    if (hitter != obj) {
        work->unkA4 = 0;
        work->unkA8 = 0;
    }
}

void fn_1_4DDC(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *partner;
    OMOBJ *partnerObj;
    OMOBJ *holder;
    Vec ppos;
    Vec pvel;
    float ang;
    float dist;

    work = obj->data;
    dist = 120.0f;
    partnerObj = fn_1_7818(obj);
    partner = partnerObj->data;
    if ((work->btnDown & 0x100) != 0) {
        fn_1_7634(obj, 4);
        work->busy = 1;
        if (fn_1_D714(obj) != 0) {
            work->unkA8 = 1;
            partner->unkAC = 90;
        }
    }
    holder = fn_1_D30C(&ppos, &pvel);
    if (holder == obj) {
        ang = work->rotY;
        ppos.x = work->pos.x + dist * sin(3.141592653589793 * ang / 180.0);
        ppos.y = work->pos.y;
        ppos.z = work->pos.z + dist * cos(3.141592653589793 * ang / 180.0);
        pvel.x = pvel.y = pvel.z = 0.0f;
        fn_1_D390(&ppos, 0.3f, &pvel, obj);
    }
}

s32 fn_1_4F58(OMOBJ *obj, Vec *target, float rot, float speed)
{
    M580PlayerWork *work;
    float dx;
    float dz;
    float dist;
    float t;
    float vz;
    float k;
    float vx;

    work = obj->data;
    if (obj == fn_1_D30C(NULL, NULL)) {
        speed *= 0.7;
    }
    work->unk98 = 1;
    dx = target->x - work->pos.x;
    dz = target->z - work->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist < 200.0) {
        speed = 0.5f;
        if (dist < 100.0) {
            speed = 0.2f;
        }
    }
    if (dist < 70.0) {
        if (work->busy == 0) {
            if (dist < 20.0) {
                fn_1_7634(obj, 0);
            } else {
                fn_1_7634(obj, 1);
                t = 0.5f;
                Hu3DMotionSpeedSet(obj->mdlId[0], t);
            }
        }
        work->pos.x = work->pos.x + 0.1 * dx;
        work->pos.z = work->pos.z + 0.1 * dz;
        PSVECScale(&work->vel, &work->vel, 0.8f);
        work->rotY = fn_1_2634(work->rotY, rot, 0.1f);
        if (dist > 35.0) {
            return 0;
        }
        if (fn_1_2750(work->rotY, rot) > 4.0) {
            return 0;
        }
        if (PSVECMag(&work->vel) > 2.0) {
            return 0;
        }
        work->vel.x = work->vel.z = 0.0f;
        work->rotY = rot;
        work->unk98 = 0;
        return 1;
    }
    if (work->busy == 0) {
        fn_1_7634(obj, 1);
        t = 0.8f * speed;
        Hu3DMotionSpeedSet(obj->mdlId[0], t);
    }
    t = 180.0 * (atan2(dx, dz) / 3.141592653589793);
    work->rotY = fn_1_2634(work->rotY, t, 0.3f);
    vx = 0.01666666753590107 * (1000.0 * (speed * sin(3.141592653589793 * work->rotY / 180.0)));
    vz = 0.01666666753590107 * (1000.0 * (speed * cos(3.141592653589793 * work->rotY / 180.0)));
    k = 0.1f;
    work->vel.x = work->vel.x + k * (vx - work->vel.x);
    if (fn_1_5504(obj) != 0) {
        if (work->pos.z < 0.0f) {
            vz = -16.666668f;
        } else {
            vz = 16.666668f;
        }
        k = 0.2f;
    }
    work->vel.z = work->vel.z + k * (vz - work->vel.z);
    return 0;
}

s32 fn_1_5504(OMOBJ *obj)
{
    M580PlayerWork *work;

    work = obj->data;
    if (work->pos.z < -250.0) {
        return 0;
    }
    if (work->pos.z > 250.0) {
        return 0;
    }
    if (work->pos.x < -1100.0) {
        return 1;
    }
    if (work->pos.x > 1100.0) {
        return 1;
    }
    return 0;
}

s32 fn_1_55A0(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *w;
    s32 ret;

    w = obj->data;
    if (w->pos.z < -250.0) {
        ret = 0;
    } else if (w->pos.z > 250.0) {
        ret = 0;
    } else if (w->pos.x < -1100.0) {
        ret = 1;
    } else if (w->pos.x > 1100.0) {
        ret = 1;
    } else {
        ret = 0;
    }
    if (ret != 0) {
        work = obj->data;
        if (work->pos.x < 0.0f) {
            if (work->rotY < 45.0) {
                return 0;
            }
            if (work->rotY > 135.0) {
                return 0;
            }
            return 1;
        }
        if (work->rotY < 225.0) {
            return 0;
        }
        if (work->rotY > 315.0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

s32 fn_1_5704(void)
{
    Vec pos;

    fn_1_D30C(&pos, NULL);
    if (pos.x < -1000.0) {
        return 1;
    }
    if (pos.x > 1000.0) {
        return 1;
    }
    return 0;
}

s32 fn_1_5770(OMOBJ *obj)
{
    M580PlayerWork *work;

    work = obj->data;
    if (work->pos.z < -250.0) {
        return 0;
    }
    if (work->pos.z > 250.0) {
        return 0;
    }
    if (work->pos.x > -1000.0 && work->pos.x < -800.0) {
        return 1;
    }
    if (work->pos.x > 800.0 && work->pos.x < 1000.0) {
        return 1;
    }
    return 0;
}

s32 fn_1_583C(OMOBJ *obj)
{
    M580PlayerWork *work;

    work = obj->data;
    if (work->pos.z < -250.0) {
        return 0;
    }
    if (work->pos.z > 250.0) {
        return 0;
    }
    if (work->pos.x < -900.0) {
        return 1;
    }
    if (work->pos.x > 900.0) {
        return 1;
    }
    return 0;
}

s32 fn_1_58D8(M580Collider *self, M580Collider *other)
{
    OMOBJ *obj;
    M580PlayerWork *work;
    M580PlayerWork *w2;
    OMOBJ *otherObj;
    M580PlayerWork *otherWork;
    s16 pan;

    obj = self->user;
    work = obj->data;
    if ((other->flags & 4) != 0) {
        if (obj == fn_1_D30C(NULL, NULL)) {
            fn_1_D390(NULL, 1.0f, NULL, NULL);
            work->unkB8 = 30;
        }
        omVibrate(work->no, 20, 12, 0);
        w2 = obj->data;
        pan = fn_1_2004(&w2->pos);
        w2->sfx = CharFXPlayVolPan(w2->charNo, 0x1FC, fn_1_2098(&w2->pos), pan);
        if (other->shape == 0) {
            otherObj = other->user;
            otherWork = otherObj->data;
            omVibrate(otherWork->no, 20, 12, 0);
        }
    }
    switch (other->shape) {
        case 2:
        case 0:
            work->unkC0 = 1;
            break;
        case 3:
            work->unkCC = 1;
            break;
    }
    return 1;
}

void fn_1_5A14(OMOBJ *obj)
{
    M580PlayerWork *work;
    s16 mdl;

    work = obj->data;
    work->rotY = fmodf(work->rotY, 360.0f);
    if (work->rotY < 0.0) {
        work->rotY += 360.0;
    }
    mdl = obj->mdlId[0];
    Hu3DModelPosSetV(mdl, &work->pos);
    Hu3DModelRotSet(mdl, 0.0f, work->rotY, 0.0f);
    mdl = obj->mdlId[1];
    if (work->shadowAlpha > 0.0) {
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelPosSetV(mdl, &work->pos);
        Hu3DModelScaleSet(mdl, work->shadowAlpha, 1.0f, work->shadowAlpha);
    } else {
        Hu3DModelAttrSet(mdl, 1);
    }
    work->collider.u.dyn.prevPos = work->pos;
    fn_1_1908(&work->pos);
}

void fn_1_5B94(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580CpuLevel *level;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    work->unk98 = 0;
    if (work->unk38 != 0) {
        work->unk38--;
    }
    switch (work->unk30) {
        case 0:
            work->unk30++;
            work->unk3C = -1;
            work->unk50 = -1;
            fn_1_5C64(obj, fn_1_6548);
        case 1:
            work->unk3C = fn_1_78B4(obj);
            work->cpuFunc(obj);
            break;
    }
}

void fn_1_5C64(OMOBJ *obj, void (*func)(OMOBJ *obj))
{
    M580PlayerWork *work;

    work = obj->data;
    work->cpuFunc = func;
    work->unk54 = 0;
    work->unk58 = 0;
    work->unk5C = 0.0f;
    work->unk60 = 0;
    work->unk64 = 0;
}

s32 fn_1_5CB0(OMOBJ *obj, Vec *target, float rot, float speed)
{
    M580PlayerWork *work;
    M580CpuLevel *level;
    Vec pos;
    Vec back;
    float dx;
    float dz;
    float dist;
    s32 idx;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    pos = *target;
    if (work->unk3C != 1) {
        if (fn_1_5704() != 0) {
            if (fn_1_5770(obj) != 0) {
                if (fn_1_583C(obj) != 0) {
                    pos = work->pos;
                    pos.x = 0.0f;
                } else {
                    idx = (work->pos.x < 0.0f) ? 0 : 2;
                    if (work->pos.z > 0.0f) {
                        idx += 1;
                    }
                    pos = lbl_1_data_268[idx];
                }
            }
        }
    }
    dx = pos.x - work->pos.x;
    dz = pos.z - work->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 100.0) {
        back.x = pos.x - 50.0 * sin(3.141592653589793 * work->rotY / 180.0);
        back.y = pos.y;
        back.z = pos.z - 50.0 * cos(3.141592653589793 * work->rotY / 180.0);
        work->stickAng = fn_1_79C4(obj, &back);
        work->stickLen = speed;
    } else if (dist < 50.0) {
        work->stickAng = rot;
        if (dist > 20.0) {
            work->stickLen = 0.0f;
        } else {
            work->stickLen = 0.1f;
        }
        return 1;
    } else {
        work->stickAng = fn_1_79C4(obj, &pos);
        work->stickLen = 0.5 * speed;
    }
    if (fn_1_55A0(obj) != 0) {
        if (work->rotY < 180.0) {
            work->stickAng += 30.0;
        } else {
            work->stickAng -= 30.0;
        }
    }
    return 0;
}

s32 fn_1_63D4(OMOBJ *obj)
{
    M580PlayerWork *work;

    work = obj->data;
    if (work->unk3C != work->unk50) {
        fn_1_5C64(obj, fn_1_6450);
        return 1;
    }
    return 0;
}

void fn_1_6450(OMOBJ *obj)
{
    M580PlayerWork *work;
    void (*func)(OMOBJ *obj);

    work = obj->data;
    switch (work->unk3C) {
        case 0:
            func = fn_1_6754;
            break;
        case 1:
            func = fn_1_6878;
            break;
        case 2:
            func = fn_1_6D84;
            break;
        case 3:
            func = fn_1_6FC4;
            break;
        default:
            func = fn_1_74D4;
            break;
    }
    fn_1_5C64(obj, func);
    work->unk50 = work->unk3C;
    work->cpuFunc(obj);
}

void fn_1_6548(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580CpuLevel *level;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    switch (work->unk54) {
        case 0:
            work->unk54++;
        case 1:
            if (fn_1_D544() != 0) {
                break;
            }
            work->unk54++;
            work->unk58 = 6;
        case 2:
            if (work->unk9C != 0) {
                if (--work->unk58 <= 0) {
                    work->btnDown |= 0x100;
                    work->btn |= 0x100;
                    work->unk58 = level->a + (s32)(level->b * M580_RAND01());
                }
            }
            if (fn_1_D6EC() != 0) {
                break;
            }
            work->unk54++;
            work->unk58 = 0;
        case 3:
            if (!(++work->unk58 < 30.0)) {
                fn_1_5C64(obj, fn_1_6450);
            }
            break;
    }
}

void fn_1_6754(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580CpuLevel *level;
    OMOBJ *hitter;
    s32 flag;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    if (fn_1_63D4(obj) == 0) {
        flag = 0;
        if (work->unkAC != 0) {
            flag = 1;
        }
        if (++work->unk58 > 30) {
            work->unk58 = 0;
            flag = 1;
        }
        if (flag != 0) {
            hitter = fn_1_D30C(&work->cpuTarget, NULL);
        }
        fn_1_5CB0(obj, &work->cpuTarget, 0.0f, 1.0f);
    }
}

void fn_1_6878(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *partner;
    M580CpuLevel *level;
    OMOBJ *partnerObj;
    OMOBJ *hitter;
    OMOBJ *tgt;
    Vec ppos;
    Vec aim;
    Vec pvel;
    float d1;
    float d2;
    float gx;
    s32 flag;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    partnerObj = fn_1_7818(obj);
    partner = partnerObj->data;
    hitter = fn_1_D30C(&ppos, &pvel);
    if (fn_1_63D4(obj) == 0 && work->motion != 3) {
        if (work->unk54 == 0) {
            while (++work->unk58 < 30) {
                if (work->unk58 == 1) {
                    if (work->team == 0 && work->pos.x < 0.0f) {
                        break;
                    }
                    if (work->team == 1 && work->pos.x > 0.0f) {
                        break;
                    }
                    tgt = fn_1_7E48(work->team ^ 1, NULL, &work->pos, work->rotY, 60.0f, 300.0f, 1);
                    if (tgt == NULL) {
                        break;
                    }
                    fn_1_8194(tgt, &work->cpuTarget, NULL);
                }
                work->stickAng = 180.0 + fn_1_79C4(obj, &work->cpuTarget);
                work->stickLen = 1.0f;
                return;
            }
            work->unk54++;
            work->unk58 = 0;
        }
        d1 = fn_1_7A6C(obj, &lbl_1_data_174[work->team ^ 1]);
        d2 = fn_1_7A6C(partnerObj, &lbl_1_data_174[work->team ^ 1]);
        flag = 0;
        if (d1 > 100.0 + d2) {
            flag = 1;
        }
        if (fn_1_7E48(work->team ^ 1, NULL, &work->pos, work->rotY, 50.0f, 300.0 + 100.0 * (1.5 * level->f[0]), 1) != NULL) {
            flag = 1;
        }
        if (work->unkA4 != 0) {
            flag = 0;
        }
        if (flag != 0 && M580_RAND01() < level->f[2] && fn_1_7BE4(obj, &partner->pos, 28.0f) != 0) {
            work->btnDown |= 0x100;
            work->btn |= 0x100;
            return;
        }
        if (work->motion != 2) {
            flag = 0;
            gx = lbl_1_data_1BC[work->team].x;
            if (gx > 0.0f) {
                if (work->pos.x >= gx - 50.0) {
                    flag = 1;
                }
            } else {
                if (work->pos.x <= 50.0 + gx) {
                    flag = 1;
                }
            }
            if (flag != 0) {
                work->btnDown |= 0x200;
                work->btn |= 0x200;
                work->cpuTarget = lbl_1_data_174[work->team ^ 1];
                return;
            }
            aim.x = gx;
            aim.y = work->pos.y;
            aim.z = 0.8 * work->pos.z;
            fn_1_5CB0(obj, &aim, lbl_1_data_14C[work->slot], 1.0f);
            work->stickAng += 15.0;
            return;
        }
        work->stickAng = fn_1_79C4(obj, &work->cpuTarget);
        work->stickLen = 0.5f;
    }
}

void fn_1_6D84(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *partner;
    OMOBJ *partnerObj;
    M580CpuLevel *level;
    OMOBJ *hitter;
    Vec ppos;
    Vec aim;
    Vec pvel;
    double ofs;
    double zz;
    float tz;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    partnerObj = fn_1_7818(obj);
    partner = partnerObj->data;
    hitter = fn_1_D30C(&ppos, &pvel);
    if (fn_1_63D4(obj) == 0) {
        aim = partner->pos;
        if (partner->vel.x < 0.0f) {
            ofs = -200.0;
        } else {
            ofs = 200.0;
        }
        aim.x = aim.x + ofs;
        if (aim.x > 750.0) {
            aim.x = 750.0f;
        }
        if (aim.x < -750.0) {
            aim.x = -750.0f;
        }
        if (aim.z < 0.0f) {
            zz = 500.0;
        } else {
            zz = -500.0;
        }
        tz = zz;
        aim.z = aim.z + 0.8 * (tz - aim.z);
        fn_1_5CB0(obj, &aim, 180.0 + partner->rotY, 1.0f);
    }
}

void fn_1_6FC4(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580PlayerWork *partner;
    M580CpuLevel *level;
    OMOBJ *partnerObj;
    OMOBJ *hitter;
    Vec ppos;
    Vec aim;
    Vec pvel;
    float d1;
    float d2;
    s32 chase;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    partnerObj = fn_1_7818(obj);
    partner = partnerObj->data;
    hitter = fn_1_D30C(&ppos, &pvel);
    if (work->unk3C != 0) {
        if (work->unk3C == 2) {
            if (partner->unkB0 > 30.0) {
                if (fn_1_63D4(obj) != 0) {
                    return;
                }
            }
        } else {
            if (fn_1_63D4(obj) != 0) {
                return;
            }
        }
    }
    if (work->unk54 == 0) {
        work->unk54++;
        work->unk60 = (M580_RAND01() < level->f[0]) ? 0 : 1;
    }
    d1 = fn_1_7A6C(obj, &ppos);
    d2 = fn_1_7A6C(partnerObj, &ppos);
    chase = 0;
    if (work->unk60 == 0) {
        if (d1 < d2) {
            chase = 1;
        }
    } else {
        chase = 1;
    }
    if (chase != 0) {
        if (--work->unk58 <= 0) {
            work->unk64 = (M580_RAND01() < level->f[1]) ? 0 : 1;
            work->unk58 = 60;
        }
        if ((work->unk5C -= level->f[1]) < 0.0) {
            work->unk5C = 2.0f;
            work->cpuTarget = ppos;
        }
        fn_1_5CB0(obj, &work->cpuTarget, 0.0f, 1.0f);
        if (work->unk64 != 0) {
            work->stickAng += 25.0;
        }
        if (d1 < 350.0 && work->unk38 == 0 && M580_RAND01() < level->f[3]) {
            work->btn |= 0x200;
            work->btnDown |= 0x200;
            work->unk38 = 120;
        }
        if (work->unk38 < 60.0) {
            work->stickAng += 15.0;
        }
    } else {
        aim = lbl_1_data_174[work->team];
        aim.x = aim.x + 0.6 * (ppos.x - aim.x);
        aim.z = aim.z + 0.6 * (ppos.z - aim.z);
        fn_1_5CB0(obj, &aim, lbl_1_data_14C[work->slot], 1.0f);
    }
}

void fn_1_74D4(OMOBJ *obj)
{
    M580PlayerWork *work;
    M580CpuLevel *level;
    s32 idx;

    work = obj->data;
    level = &lbl_1_data_208[work->dif];
    if (work->unk3C == -1) {
        work->unk58 = 0;
    }
    if (++work->unk58 > 42.0) {
        if (fn_1_63D4(obj) != 0) {
            return;
        }
    }
    idx = (work->slot & 3) ^ (lbl_1_bss_50 & 1);
    fn_1_5CB0(obj, &lbl_1_bss_64[idx], lbl_1_bss_54[idx], 1.0f);
}

void fn_1_7634(OMOBJ *obj, u32 motion)
{
    M580PlayerWork *work;
    float shift;
    u32 attr;
    HU3DMOTID mot;

    work = obj->data;
    if ((u32)work->motion != motion && motion < 9) {
        if (work->motion < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_B0[motion].shift;
        }
        work->motion = motion;
        work->motionTime = 0;
        mot = obj->mtnId[lbl_1_data_B0[motion].motion];
        attr = lbl_1_data_B0[motion].attr;
        CharMotionShiftSet(work->charNo, mot, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
    }
}

s32 fn_1_774C(OMOBJ *obj)
{
    M580PlayerWork *work;

    work = obj->data;
    if (CharMotionEndCheck(work->charNo) != 0 && CharMotionShiftIDGet(work->charNo) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_77B8(OMOBJ *obj)
{
    M580PlayerWork *work;
    s32 ret;

    work = obj->data;
    ret = 0;
    if (CharMotionShiftIDGet(work->charNo) < 0) {
        ret = 1;
    }
    return ret;
}

OMOBJ *fn_1_7818(OMOBJ *obj)
{
    M580PlayerWork *work;
    OMOBJ *other;
    s32 i;
    M580PlayerWork *otherWork;
    u32 team;

    work = obj->data;
    if (work->partner != NULL) {
        return work->partner;
    }
    team = work->team;
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_9C[i];
        if (other != obj) {
            otherWork = other->data;
            if (otherWork->team == team) {
                work->partner = other;
                return other;
            }
        }
    }
    return NULL;
}

s32 fn_1_78B4(OMOBJ *obj)
{
    OMOBJ *hitter;

    if (fn_1_D544() != 0) {
        return -1;
    }
    hitter = fn_1_D30C(NULL, NULL);
    if (hitter == NULL) {
        return 0;
    }
    if (hitter == obj) {
        return 1;
    }
    if (hitter->work[0] >= 4) {
        return -1;
    }
    if (hitter == fn_1_7818(obj)) {
        return 2;
    }
    return 3;
}

float fn_1_79C4(OMOBJ *obj, Vec *target)
{
    M580PlayerWork *work;
    float dx;
    float dz;

    work = obj->data;
    dx = target->x - work->pos.x;
    dz = target->z - work->pos.z;
    return 180.0 * (atan2(dx, dz) / 3.141592653589793);
}

float fn_1_7A6C(OMOBJ *obj, Vec *target)
{
    M580PlayerWork *work;
    float dx;
    float dz;

    work = obj->data;
    dx = target->x - work->pos.x;
    dz = target->z - work->pos.z;
    return sqrtf(dx * dx + dz * dz);
}

s32 fn_1_7BE4(OMOBJ *obj, Vec *target, float cone)
{
    M580PlayerWork *work;
    OMOBJ *found;

    work = obj->data;
    found = fn_1_7E48(work->team ^ 1, NULL, &work->pos, fn_1_79C4(obj, target), cone, 350.0 + fn_1_7A6C(obj, target), 1);
    if (found != NULL) {
        return 0;
    }
    return 1;
}

s32 fn_1_7E2C(OMOBJ *obj)
{
    M580PlayerWork *work;

    work = obj->data;
    return work->no;
}

OMOBJ *fn_1_7E48(u32 team, OMOBJ *exclude, Vec *pos, float rotY, float cone, float maxDist, s32 nearest)
{
    M580PlayerWork *work;
    OMOBJ *obj;
    OMOBJ *near;
    OMOBJ *far;
    float dx;
    float dz;
    float dist;
    float nearDist;
    float farDist;
    float ang;
    s32 i;

    near = NULL;
    far = NULL;
    nearDist = 100000.0f;
    farDist = 0.0f;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_9C[i];
        if (obj != exclude) {
            work = obj->data;
            if (work->team == team) {
                dx = work->pos.x - pos->x;
                dz = work->pos.z - pos->z;
                if (cone < 180.0) {
                    ang = 180.0 * (atan2(dx, dz) / 3.141592653589793);
                    ang = fmodf(ang - rotY, 360.0f);
                    if (ang < 0.0f) {
                        ang += 360.0f;
                    }
                    if (!(ang > cone) || !(ang < 360.0f - cone)) {
                        goto inCone;
                    }
                } else {
inCone:
                    dist = sqrtf(dx * dx + dz * dz);
                    if (!(dist > maxDist)) {
                        if (dist < nearDist) {
                            nearDist = dist;
                            near = obj;
                        }
                        if (dist > farDist) {
                            farDist = dist;
                            far = obj;
                        }
                    }
                }
            }
        }
    }
    if (nearest != 0) {
        return near;
    }
    return far;
}

// ORIGINAL BUG: obj may be NULL (fn_1_7E48 found nobody) and is dereferenced anyway
s32 fn_1_8194(OMOBJ *obj, Vec *pos, float *rot)
{
    M580PlayerWork *work;
    s32 invalid;

    invalid = 0;
    if (obj == NULL) {
        invalid = 1;
    }
#ifdef TARGET_PC
    if (obj == NULL) {
        invalid = 1;
    } else
#endif
    if (obj->work[0] >= 4) {
        invalid = 1;
    }
    if (pos != NULL) {
        if (invalid == 0) {
            work = obj->data;
            *pos = work->pos;
        } else {
            pos->x = pos->y = pos->z = 0.0f;
        }
    }
    if (rot != NULL) {
        if (invalid == 0) {
            work = obj->data;
            *rot = work->rotY;
        } else {
            *rot = 0.0f;
        }
    }
    return 1;
}

s32 fn_1_8258(u32 team)
{
    M580PlayerWork *work;
    s32 i;
    OMOBJ *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_9C[i];
        work = player->data;
        if (work->team == team && work->cpu == 0) {
            return 1;
        }
    }
    return 0;
}

void fn_1_82CC(u32 team)
{
    M580PlayerWork *work;
    s32 i;
    OMOBJ *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_9C[i];
        work = player->data;
        if (work->team == team) {
            omVibrate(work->no, 15, 6, 6);
        }
    }
}

void fn_1_8358(HUPROCESS *process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x1E, 10, 1, -1, fn_1_83FC);
    lbl_1_bss_B0 = obj;
    obj->stat |= 0x100;
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580StageWork), HU_MEMNUM_OVL);
    obj->data = data;
    memset(data, 0, sizeof(M580StageWork));
    obj->work[0] = 0;
}

void fn_1_83F8(void)
{
}

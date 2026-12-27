#include "game/data.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m565dll.h"

#define M565_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))

// other units of this module (TODO(shared header): m565dll.h)
void fn_1_5EB0(M565Stage *stage, Vec *pos, s32 type, M565Cell **out);
void fn_1_C98(s32 seNo, s32 pan);
void fn_1_CC8(s32 seNo, s32 vol);

void fn_1_8E10(M565PukuItem *item, M565Puku *puku);
void fn_1_907C(M565PukuItem *item);
s32 fn_1_90F0(M565PukuItem *item);
void fn_1_9AC8(M565PukuItem *item);

void fn_1_8AD0(M565Puku *puku, M565Game *volatile game)
{
    s32 i;

    memset(puku, 0, 0x1D8);
    puku->game = game;
    for (i = 0; i < 5; i++) {
        fn_1_8E10(&puku->item[i], puku);
    }
}

void fn_1_8B44(M565Puku *puku)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        fn_1_907C(&puku->item[i]);
    }
    memset(puku, 0, 0x1D8);
}

void fn_1_8BA8(M565Puku *puku)
{
    M565PukuItem *item;
    s32 i;

    for (i = 0; i < 5; i++) {
        item = &puku->item[i];
        if (fn_1_90F0(item) != 0 && item->active != 0) {
            Hu3DModelAttrSet(item->mdl8, 1);
            Hu3DModelAttrSet(item->mdlA, 1);
            item->active = 0;
            puku->unk1D0--;
            if (item->type != 0) {
                puku->unk1D2--;
            }
            else {
                puku->unk1D4--;
            }
        }
    }
}

M565PukuItem *fn_1_8C70(M565Puku *puku, Vec *start, Vec *end, s32 type, volatile float arg)
{
    M565PukuItem *item;
    s32 i;

    for (i = 0; i < 5; i++) {
        item = &puku->item[i];
        if (item->active == 0) {
            item->start = *start;
            item->end = *end;
            item->pos = *start;
            item->rot = (Vec){ 0.0f, 0.0f, 0.0f };
            item->unk50 = arg;
            item->time = 0;
            item->type = type;
            item->unk30 = 0x28;
            item->unk32 = 0x64;
            if (type != 0) {
                Hu3DModelAttrReset(item->mdl8, 1);
                Hu3DModelShadowSet(item->mdl8);
            }
            else {
                Hu3DModelAttrReset(item->mdlA, 1);
                Hu3DModelShadowSet(item->mdlA);
            }
            item->active = 1;
            fn_1_90F0(item);
            puku->unk1D0++;
            if (type != 0) {
                puku->unk1D2++;
            }
            else {
                puku->unk1D4++;
            }
            puku->unk1D6++;
            return item;
        }
    }
    return NULL;
}

void fn_1_8E10(M565PukuItem *item, M565Puku *puku)
{
    s16 mdl;
    volatile s32 first = *(s32 *)puku;

    memset(item, 0, 0x5C);
    item->puku = puku;
    item->active = 0;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x78006B, 0x10000000, HEAP_MODEL));
    item->mdl8 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.01f, 0.01f, 0.01f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    item->motion = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780079, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, item->motion);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x78006C, 0x10000000, HEAP_MODEL));
    item->mdlA = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.01f, 0.01f, 0.01f);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    item->motion = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780079, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, item->motion);
    Hu3DModelAttrSet(mdl, 0x40000001);
}

void fn_1_907C(M565PukuItem *item)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        Hu3DMotionKill((&item->motion)[i]);
    }
    Hu3DModelKill(item->mdlA);
    Hu3DModelKill(item->mdl8);
    memset(item, 0, 0x5C);
}

// NONMATCHING: harmless - float temporaries s2/s5 live in FP registers here but in stack slots in the original
s32 fn_1_90F0(M565PukuItem *item)
{
    M565Game *game = item->puku->game;
    M565Stage *stage = &game->stage;
    Vec dir;
    Vec p;
    Vec np;
    float t;
    float t1;
    float r;
    float r1;
    float a;
    float a1;
    float k;
    float scale;
    float s0;
    float s1;
    float s2;
    float s3;
    float s4;
    float s5;
    float s6;

    if (item->active == 0) {
        return 0;
    }
    VECSubtract(&item->end, &item->start, &dir);
    dir.y = 0.0f;
    t = (float)item->time / (float)(item->unk32 + (item->unk30 * 2));
    if (item->pos.y > 0.0f) {
        r = item->pos.y / item->unk50;
    }
    else {
        r = 0.0f;
    }
    if (item->time < item->unk30) {
        a = 0.0f;
    }
    else {
        a = (item->time > item->unk30 + item->unk32) ? 1.0f : (float)(item->time - item->unk30) / (float)item->unk32;
    }
    t1 = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    r1 = (r > 1.0f) ? 1.0f : ((r < 0.0f) ? 0.0f : r);
    a1 = (a > 1.0f) ? 1.0f : ((a < 0.0f) ? 0.0f : a);
    if (t1 < 0.5f) {
        np.y = item->start.y + ((item->unk50 - item->start.y) * HuSin(90.0f * (t1 / 0.5f)));
        k = t1 * r1;
        np.x = item->start.x + (dir.x * k);
        np.z = item->start.z + (dir.z * k);
    }
    else {
        np.y = item->end.y + ((item->unk50 - item->end.y) * HuSin(90.0f + (90.0f * ((t1 - 0.5f) / 0.5f))));
        k = 0.5f + (0.5f - ((1.0f - t1) * r1));
        np.x = item->start.x + (dir.x * k);
        np.z = item->start.z + (dir.z * k);
    }
    if (t1 < 0.5f) {
        s2 = ((item->pos.y >= 0.0f) ? item->pos.y : -item->pos.y) / ((item->start.y >= 0.0f) ? item->start.y : -item->start.y);
    }
    else {
        s2 = ((item->pos.y >= 0.0f) ? item->pos.y : -item->pos.y) / ((item->end.y >= 0.0f) ? item->end.y : -item->end.y);
    }
    if (item->pos.y < 0.0f) {
        s5 = s2;
    }
    else {
        s5 = 0.0f;
    }
    k = s5 * (s5 * s5);
    s6 = (k > 1.0f) ? 1.0f : ((k < 0.0f) ? 0.0f : k);
    k = 1.0f - s6;
    if (item->type != 0) {
        scale = 3.0f * k;
    }
    else {
        scale = 1.3f * k;
    }
    Hu3DModelScaleSet(item->mdl8, scale, scale, scale);
    Hu3DModelScaleSet(item->mdlA, scale, scale, scale);
    if (t1 >= 0.5f) {
        if (np.y <= 0.0f && item->unk2C == 0) {
            p = np;
            fn_1_5EB0(stage, &p, item->type, 0);
            if (game->unk3824 != 0) {
                Hu3DMotionSpeedSet(game->mdlId, 1.0f);
                game->unk3824 = 0;
            }
        }
        if (np.y < 65.0f) {
            Hu3DModelShadowReset(item->mdl8);
            Hu3DModelShadowReset(item->mdlA);
        }
    }
    if (item->unk2C == 0) {
        item->pos.x = np.x;
        item->pos.y = np.y;
        item->pos.z = np.z;
        Hu3DModelPosSet(item->mdl8, item->pos.x, item->pos.y, item->pos.z);
        Hu3DModelPosSet(item->mdlA, item->pos.x, item->pos.y, item->pos.z);
    }
    VECNormalize(&dir, &dir);
    item->rot.y = HuAtan(dir.x, dir.z);
    if (item->unk2C == 0) {
        item->rot.x = -90.0f + (180.0f * a1);
    }
    Hu3DModelRotSet(item->mdl8, item->rot.x, item->rot.y, item->rot.z);
    Hu3DModelRotSet(item->mdlA, item->rot.x, item->rot.y, item->rot.z);
    if (item->unk2C == 0) {
        fn_1_9AC8(item);
    }
    if (item->unk2C != 0) {
        Hu3DMotionSpeedSet(item->mdl8, 0.0f);
        Hu3DMotionSpeedSet(item->mdlA, 0.0f);
        if (item->type != 0) {
            if ((item->unk58 & 1) != 0) {
                Hu3DModelAttrSet(item->mdl8, 1);
            }
            else {
                Hu3DModelAttrReset(item->mdl8, 1);
            }
        }
        else if ((item->unk58 & 1) != 0) {
            Hu3DModelAttrSet(item->mdlA, 1);
        }
        else {
            Hu3DModelAttrReset(item->mdlA, 1);
        }
        if (--item->unk58 == 0) {
            return 1;
        }
    }
    item->time++;
    if (item->time >= item->unk32 + (item->unk30 * 2)) {
        return 1;
    }
    return 0;
}

void fn_1_9AC8(M565PukuItem *item)
{
    s32 i;
    M565Game *game;
    M565Puku *puku;
    M565Work *work;
    M565Player *player;
    M565Stage *stage;
    Vec diff;
    Vec mid;
    float vol;
    float pan;
    float dist;
    float limit;
    float ang;
    s32 se;

    puku = item->puku;
    game = puku->game;
    work = game->work;
    stage = &game->stage;
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        VECSubtract(player->pos, &item->pos, &diff);
        dist = VECMag(&diff);
        if (player->fallen == 0) {
            if (player->mgPlayer->stunTime <= 0.0f) {
                limit = (item->type != 0) ? 150.0f : 65.0f;
                if (dist < limit) {
                    diff.y = 0.0f;
                    ang = 0.0f;
                    if (0.0f == diff.x && 0.0f == diff.z) { // ORIGINAL BUG: inverted test (angle is always 0)
                        VECNormalize(&diff, &diff);
                        ang = M565_WRAP(HuAtan(diff.x, diff.z));
                    }
                    fn_1_89D4(player, 1, ang);
                    if (work->unk3870 != 0 && player->fallen == 0) {
                        omVibrate(player->no, 0x1E, 0xC, 0);
                    }
                    mid.x = 0.5f * (player->pos->x + item->pos.x);
                    mid.y = 0.5f * (player->pos->y + item->pos.y);
                    mid.z = 0.5f * (player->pos->z + item->pos.z);
                    Hu3DModelPosSet(player->effMdl, mid.x, mid.y, mid.z);
                    if (MgSeqModeGet() == 5) {
                        fn_1_A10(player->pos, &vol, &pan);
                        se = fn_1_C18(0x8DC);
                        fn_1_CC8(se, (s32)vol);
                        fn_1_C98(se, (s32)pan);
                    }
                }
            }
        }
    }
}

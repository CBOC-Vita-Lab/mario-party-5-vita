#include "dolphin.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m510dll.h"

// other units of this module (TODO(shared header): move into include/REL/m510dll.h)
s32 fn_1_5B4(s32 seNo);
void fn_1_634(s32 seNo, s32 pan); // the original passes the s32 straight through

void fn_1_295C(M510Stage *stage, M510Game *game);
void fn_1_2F8C(M510Stage *stage);
void fn_1_3020(M510Stage *stage);
void fn_1_30D8(M510Fan *fan, u16 type, Vec *pos, float scale, M510Stage *stage);
void fn_1_33C0(M510Fan *fan);
void fn_1_3418(M510Fan *fan);
void fn_1_3598(M510Digit *digit, s16 value, Vec *pos, M510Stage *stage);
void fn_1_3834(M510Digit *digit);
void fn_1_38A0(M510Digit *digit);

static Vec lbl_1_data_60[0xB] = {
    { 385.0f, 60.0f, -850.0f },
    { 470.0f, 70.0f, -815.0f },
    { 560.0f, 80.0f, -780.0f },
    { 630.0f, 88.0f, -745.0f },
    { 450.0f, 90.0f, -865.0f },
    { 545.0f, 105.0f, -830.0f },
    { 610.0f, 115.0f, -810.0f },
    { 420.0f, 105.0f, -905.0f },
    { 500.0f, 125.0f, -890.0f },
    { 590.0f, 145.0f, -865.0f },
    { 660.0f, 160.0f, -840.0f },
};
static float lbl_1_data_E4[0xB] = { 0.65f, 0.7f, 0.7f, 0.75f, 0.6f, 0.65f, 0.7f, 0.55f, 0.6f, 0.6f, 0.55f };

void fn_1_295C(M510Stage *stage, M510Game *game)
{
    Vec pos;
    s16 order[0xB];
    s16 mdl;
    s32 i;
    s32 j;
    M510Fan *fan;
    s16 a;
    s16 b;
    s16 t;
    M510Game *g;
    M510Camera *camera;

    g = game;
    camera = &g->camera;
    memset(stage, 0, sizeof(M510Stage));
    stage->game = game;
    mdl = Hu3DModelCreateData(0x440006);
    stage->mdlA = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelShadowMapSet(mdl);
    mdl = Hu3DModelCreateData(0x440007);
    stage->mdlB = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelPosSet(mdl, 380.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(mdl);
    mdl = Hu3DModelCreateData(0x440005);
    stage->mdlC = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelPosSet(mdl, 380.0f, 0.0f, 0.0f);
    stage->mtnC = Hu3DJointMotionData(mdl, 0x440017);
    Hu3DMotionSet(mdl, stage->mtnC);
    Hu3DModelAttrSet(mdl, 0x40000001);
    for (i = 0; i < 0xB; i++) {
        order[i] = i;
    }
    for (i = 0; i < 0x32; i++) {
        a = i % 0xB;
        b = frand() % 0xB;
        t = order[a];
        order[a] = order[b];
        order[b] = t;
    }
    i = 0;
    j = 0;
    for (; i < 8; i++) {
        fan = &stage->fan[i];
        pos.x = 380.0f + lbl_1_data_60[order[j]].x;
        pos.y = lbl_1_data_60[order[j]].y;
        pos.z = lbl_1_data_60[order[j]].z;
        fn_1_30D8(fan, i % 3, &pos, lbl_1_data_E4[order[j]], stage);
        j++;
    }
    j = 0xA;
    for (; i < 0x10; i++) {
        fan = &stage->fan[i];
        pos.x = 380.0f + -lbl_1_data_60[order[j]].x;
        pos.y = lbl_1_data_60[order[j]].y;
        pos.z = lbl_1_data_60[order[j]].z;
        fn_1_30D8(fan, i % 3, &pos, lbl_1_data_E4[order[j]], stage);
        j--;
    }
    {
        Vec posOnes = { 420.0f, 190.0f, -910.0f };
        Vec *vp = &posOnes;
        pos = *vp;
    }
    fn_1_3598(&stage->digit[0], g->remain % 10, &pos, stage);
    {
        Vec posTens = { 340.0f, 190.0f, -910.0f };
        Vec *vp = &posTens;
        pos = *vp;
    }
    fn_1_3598(&stage->digit[1], g->remain / 10, &pos, stage);
}

void fn_1_2F8C(M510Stage *stage)
{
    s32 i;

    fn_1_3834(&stage->digit[1]);
    fn_1_3834(&stage->digit[0]);
    // ORIGINAL BUG: only the first 3 of the 16 fans are killed, the rest leak (no memory safety issue).
    for (i = 0; i < 3; i++) {
        fn_1_33C0(&stage->fan[i]);
    }
    Hu3DMotionKill(stage->mtnC);
    Hu3DModelKill(stage->mdlC);
    Hu3DModelKill(stage->mdlB);
    Hu3DModelKill(stage->mdlA);
    memset(stage, 0, sizeof(M510Stage));
}

void fn_1_3020(M510Stage *stage)
{
    s32 i;
    M510Fan *fan;
    s32 remain;
    M510Game *game;

    game = stage->game;
    for (i = 0; i < 0x10; i++) {
        fan = &stage->fan[i];
        fn_1_3418(fan);
    }
    remain = game->remain;
    stage->digit[1].target = remain / 10;
    stage->digit[0].target = remain % 10;
    fn_1_38A0(&stage->digit[0]);
    fn_1_38A0(&stage->digit[1]);
}

void fn_1_30D8(M510Fan *fan, u16 type, Vec *pos, float scale, M510Stage *stage)
{
    s16 mdl;
    M510Stage *stg;
    M510Game *game;
    M510Camera *camera;

    stg = stage;
    game = stg->game;
    camera = &game->camera;
    memset(fan, 0, 0x20);
    fan->stage = stage;
    fan->type = type;
    fan->pos = *pos;
    if (type == 0) {
        mdl = Hu3DModelCreateData(0x440012);
        fan->mdlId = mdl;
        fan->mtnIdle = Hu3DJointMotionData(mdl, 0x440020);
        fan->mtnCheer = Hu3DJointMotionData(mdl, 0x440021);
        fan->mtnShift = Hu3DJointMotionData(mdl, 0x440022);
    } else if (type == 1) {
        mdl = Hu3DModelCreateData(0x440013);
        fan->mdlId = mdl;
        fan->mtnIdle = Hu3DJointMotionData(mdl, 0x440023);
        fan->mtnCheer = Hu3DJointMotionData(mdl, 0x440024);
        fan->mtnShift = Hu3DJointMotionData(mdl, 0x440025);
    } else {
        mdl = Hu3DModelCreateData(0x440014);
        fan->mdlId = mdl;
        fan->mtnIdle = Hu3DJointMotionData(mdl, 0x440026);
        fan->mtnCheer = Hu3DJointMotionData(mdl, 0x440027);
        fan->mtnShift = Hu3DJointMotionData(mdl, 0x440028);
    }
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, scale, scale, scale);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    Hu3DMotionSet(mdl, fan->mtnIdle);
    Hu3DModelAttrSet(mdl, 0x40000001);
}

void fn_1_33C0(M510Fan *fan)
{
    Hu3DMotionKill(fan->mtnShift);
    Hu3DMotionKill(fan->mtnCheer);
    Hu3DMotionKill(fan->mtnIdle);
    Hu3DModelKill(fan->mdlId);
    memset(fan, 0, 0x20);
}

void fn_1_3418(M510Fan *fan)
{
    Vec scr;
    s32 id;
    float pan;

    switch (fan->state) {
        case 0:
            break;
        case 1:
            Hu3DMotionShiftSet(fan->mdlId, fan->mtnShift, 0.0f, 4.0f, 0x40000001);
            fan->timer = 0;
            fan->state++;
            Hu3D3Dto2D(&fan->pos, 1, &scr);
            pan = 2.0f * (scr.x / 576.0f - 0.5f);
            pan = 64.0f + 16.0f * pan;
            id = fn_1_5B4(0x6A1);
            fn_1_634(id, (s32)pan);
            break;
        case 2:
            if (fan->timer++ > 0x3C) {
                Hu3DMotionShiftSet(fan->mdlId, fan->mtnIdle, 0.0f, 4.0f, 0x40000001);
                fan->timer = 0;
                fan->state = 0;
            }
            break;
    }
}

// NONMATCHING: register allocation / stack layout only
void fn_1_3598(M510Digit *digit, s16 value, Vec *pos, M510Stage *stage)
{
    s16 mdl;
    M510Stage *stg;
    M510Game *game;
    M510Camera *camera;

    stg = stage;
    game = stg->game;
    camera = &game->camera;
    memset(digit, 0, 0x24);
    digit->stage = stage;
    digit->target = value;
    digit->cur = value;
    mdl = Hu3DModelCreateData(0x440015);
    digit->mdlId = mdl;
    digit->mtnId[0] = Hu3DJointMotionData(mdl, 0x440029);
    digit->mtnId[1] = Hu3DJointMotionData(mdl, 0x44002A);
    digit->mtnId[2] = Hu3DJointMotionData(mdl, 0x44002B);
    digit->mtnId[3] = Hu3DJointMotionData(mdl, 0x44002C);
    digit->mtnId[4] = Hu3DJointMotionData(mdl, 0x44002D);
    digit->mtnId[5] = Hu3DJointMotionData(mdl, 0x44002E);
    digit->mtnId[6] = Hu3DJointMotionData(mdl, 0x44002F);
    digit->mtnId[7] = Hu3DJointMotionData(mdl, 0x440030);
    digit->mtnId[8] = Hu3DJointMotionData(mdl, 0x440031);
    digit->mtnId[9] = Hu3DJointMotionData(mdl, 0x440032);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    Hu3DModelAttrReset(mdl, 0x40000001);
    Hu3DModelAttrReset(mdl, 0x40000004);
    Hu3DMotionSet(mdl, digit->mtnId[value]);
    Hu3DMotionTimeSet(mdl, Hu3DMotionMaxTimeGet(mdl));
}

void fn_1_3834(M510Digit *digit)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        Hu3DMotionKill(digit->mtnId[i]);
    }
    Hu3DModelKill(digit->mdlId);
    memset(digit, 0, 0x24);
}

void fn_1_38A0(M510Digit *digit)
{
    s16 diff;
    float maxTime;

    if (digit->cur != digit->target) {
        diff = digit->target - digit->cur;
        if (((diff >= 0) ? diff : -diff) > 5) {
            diff = (diff > 0) ? diff - 0xA : diff + 0xA;
        }
        if (diff > 0) {
            Hu3DModelAttrReset(digit->mdlId, 0x40000004);
            maxTime = Hu3DMotionMaxTimeGet(digit->mdlId);
            if (Hu3DMotionTimeGet(digit->mdlId) >= maxTime) {
                digit->cur = (digit->cur >= 9) ? 0 : digit->cur + 1;
                Hu3DMotionSet(digit->mdlId, digit->mtnId[digit->cur]);
            }
        } else {
            Hu3DModelAttrSet(digit->mdlId, 0x40000004);
            if (Hu3DMotionTimeGet(digit->mdlId) <= 0.0f) {
                digit->cur = (digit->cur <= 0) ? 9 : digit->cur - 1;
                Hu3DMotionSet(digit->mdlId, digit->mtnId[digit->cur]);
                Hu3DMotionTimeSet(digit->mdlId, Hu3DMotionMaxTimeGet(digit->mdlId));
                if (digit->cur == digit->target) {
                    Hu3DModelAttrReset(digit->mdlId, 0x40000004);
                }
            }
        }
    }
}

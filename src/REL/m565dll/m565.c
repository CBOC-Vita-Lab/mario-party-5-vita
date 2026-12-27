#include "game/audio.h"
#include "game/gamemes.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "string.h"

#include "REL/m565dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_43C(s16 mode, s16 frameNo);
void fn_1_498(s16 mode, s16 frameNo);
void fn_1_4EC(s16 mode, s16 frameNo);
void fn_1_548(s16 mode, s16 frameNo);
void fn_1_59C(s16 mode, s16 frameNo);
void fn_1_5EC(s16 mode, s16 frameNo);
void fn_1_820(s16 mode, s16 frameNo);
void fn_1_864(s16 mode, s16 frameNo);
void fn_1_8B8(s16 mode, s16 frameNo);
void fn_1_8984(M565Player *player, s32 arg1);

void fn_1_0(M565List *volatile list)
{
    memset(list, 0, 0xC);
}

void fn_1_30(M565List *list)
{
    M565Node *node = list->head;
    M565Node *next;

    while (node != 0) {
        next = node->next;
        memset(node, 0, 0x10);
        node = next;
    }
    memset(list, 0, 0xC);
}

void fn_1_A0(M565List *list, M565Node *node, void *data)
{
    node->data = data;
    if (list->head == 0) {
        list->head = node;
        list->tail = node;
    }
    else {
        list->tail->next = node;
        node->prev = list->tail;
        list->tail = node;
    }
    node->list = list;
    list->count++;
}

void fn_1_E4(M565List *list, M565Node *node)
{
    if (node == list->head) {
        list->head = node->next;
        if (list->head != 0) {
            list->head->prev = NULL;
        }
    }
    else if (node == list->tail) {
        list->tail = node->prev;
        if (list->tail != 0) {
            list->tail->next = NULL;
        }
    }
    else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    node->list = 0;
    node->next = node->prev = 0;
    list->count--;
}

s32 _prolog(void)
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

s32 lbl_1_data_0 = 1;
MGSEQ_PARAM lbl_1_data_4 = {
    0x3C,
    0,
    fn_1_3C8,
    fn_1_498,
    fn_1_4EC,
    fn_1_59C,
    fn_1_5EC,
    fn_1_820,
    fn_1_864,
    fn_1_8B8,
    fn_1_43C,
};
Vec lbl_1_data_30 = { 1000.0f, 7000.0f, 1000.0f };
Vec lbl_1_data_3C = { 0.0f, 0.0f, -1.0f };
float lbl_1_data_48[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

M565Work *lbl_1_bss_0;
static OMOBJMAN *lbl_1_bss_4;

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    CRot.x = -55.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 20.0f;
    CZoom = 1800.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_548);
}

void fn_1_3C8(s16 mode, s16 frameNo)
{
    M565Work *work;

    work = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, 0x3880, 0x10000000);
    memset(lbl_1_bss_0, 0, 0x3880);
    fn_1_E48(work, lbl_1_bss_4);
    MgSeqModeNext();
}

void fn_1_43C(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    fn_1_F48(work);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_498(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (fn_1_104C(work) != 0) {
        MgSeqModeNext();
    }
    fn_1_FA8(work, 0);
}

void fn_1_4EC(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;
    s16 mesId;

    mesId = MgSeqGameMesIdGet();
    if (work->bgmStream < 0) {
        work->bgmStream = fn_1_DC8(0x37);
    }
    fn_1_FA8(work, 0);
}

void fn_1_548(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    fn_1_1074(work);
    fn_1_FA8(work, 0);
    lbl_1_data_0 = 1;
}

void fn_1_59C(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    work->unk3870 = 1;
    if (fn_1_FA8(work, 1) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_5EC(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;
    M565Game *game = &work->game;
    M565Stage *stage = &game->stage;
    M565Player *player;
    M565Cell *cell;
    M565PukuItem *item;
    GAMEMESID mesId;
    s32 i;

    if (lbl_1_data_0 != 0) {
        for (i = 0; i < 4; i++) {
            player = &work->game.player[i];
            player->ctrlOn = 0;
            if (player->fallen == 0) {
                cell = &stage->cell[player->gridZ][player->gridX];
                if (cell->state == 0x64 || cell->state == 0x65) {
                    if (player->mgPlayer->mode == 0) {
                        if (player->pos->y >= -2.0f && player->pos->y < 5.0f) {
                            fn_1_8984(player, 0);
                            Hu3DMotionSet(player->mdlId, player->motion[0]);
                            Hu3DModelAttrSet(player->mdlId, 0x40000001);
                            Hu3DModelAttrReset(player->mdlId, 1);
                            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                        }
                    }
                }
            }
        }
        for (i = 0; i < 5; i++) {
            item = &game->puku.item[i];
            if (item->active != 0) {
                item->unk2C = 1;
                item->unk58 = 0x3C;
            }
        }
        MgPlayerVibrateKill(player->mgPlayer);
        lbl_1_data_0 = 0;
        work->mode = 0;
    }
    mesId = MgSeqGameMesIdGet();
    if (work->bgmStream >= 0 && (GameMesStatGet(mesId) & 0x10) != 0) {
        fn_1_D78(work->bgmStream, 0x64);
        work->bgmStream = -1;
        if (stage->seId >= 0) {
            fn_1_C40(stage->seId);
            stage->seId = -1;
        }
    }
    work->unk3870 = 0;
    fn_1_FA8(work, 0);
}

void fn_1_820(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    MgSeqModeChangeOff();
    MgSeqModeNext();
    fn_1_FA8(work, 0);
}

void fn_1_864(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (fn_1_10E0(work) != 0) {
        MgSeqModeNext();
    }
    fn_1_FA8(work, 0);
}

void fn_1_8B8(s16 mode, s16 frameNo)
{
    M565Work *work = lbl_1_bss_0;

    fn_1_FA8(work, 0);
}

float fn_1_8F4(float cur, float target, float rate)
{
    float diff;
    float tmp1;
    float tmp2;

    tmp1 = fmod(target - cur, 360.0);
    diff = tmp1;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    tmp2 = fmod(cur + (rate * diff), 360.0);
    diff = tmp2;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    return diff;
}

void fn_1_A10(Vec *pos, float *vol, float *pan)
{
    Vec screen;
    float x;
    float z;
    float volume;

    Hu3D3Dto2D(pos, 1, &screen);
    x = 2.0f * ((screen.x / 576.0f) - 0.5f);
    x = (x > 1.0f) ? 1.0f : ((x < -1.0f) ? -1.0f : x);
    z = (pos->z - -550.0f) / 1100.0f;
    z = (z > 1.0f) ? 1.0f : ((z < 0.0f) ? 0.0f : z);
    x = 64.0f + (16.0f * x);
    volume = 96.0f + (31.0f * z);
    *vol = volume;
    *pan = x;
}

s32 fn_1_C18(volatile s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_C40(volatile s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_C68(volatile s32 seNo, volatile s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_C98(s32 seNo, s16 pan)
{
    &seNo;
    &pan;
    HuAudFXPanning(seNo, pan);
}

void fn_1_CC8(s32 seNo, s16 vol)
{
    &seNo;
    &vol;
    HuAudFXVolSet(seNo, vol);
}

void fn_1_CF8(Vec *volatile pos, Vec *volatile heading, volatile float sndDist, volatile float sndSpeed, volatile float startDis, volatile float frontSurDis, volatile float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_D50(s16 streamId)
{
    &streamId;
    return HuAudSStreamPlay(streamId);
}

void fn_1_D78(volatile s32 streamNo, volatile s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_DA8(void)
{
    HuAudAllStop();
}

s32 fn_1_DC8(s16 streamId)
{
    &streamId;
    return HuAudBGMPlay(streamId);
}

s32 fn_1_DF0(s16 streamId)
{
    &streamId;
    return HuAudJinglePlay(streamId);
}

s32 fn_1_E18(s16 streamId, s16 chanNo)
{
    &streamId;
    &chanNo;
    return HuAudSStreamChanPlay(streamId, chanNo);
}

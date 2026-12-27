#include "REL/m562dll.h"

#include "game/audio.h"
#include "game/memory.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/object.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// other units of this module (TODO(shared header): move into include/REL/m562dll.h once typed)
extern void fn_1_AC4(M562Work *work, OMOBJMAN *objman);
extern void fn_1_FB0(M562Work *work);
extern s32 fn_1_1330(M562Work *work, s32 arg);
extern void fn_1_16F0(M562Work *work, s32 arg);
extern void fn_1_1CB0(M562Work *work, s32 a, s32 b);
extern void fn_1_1D9C(M562Work *work);
extern s32 fn_1_1F54(M562Work *work);
extern void fn_1_2034(M562Work *work);
extern s32 fn_1_2C118(M562Work *work);
extern void fn_1_4748(M562Back *back, s32 arg, float f);

void ObjectSetup(void);
void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_1B0(s16 mode, s16 frameNo);
void fn_1_20C(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_380(s16 mode, s16 frameNo);
void fn_1_410(s16 mode, s16 frameNo);
void fn_1_460(s16 mode, s16 frameNo);
void fn_1_5DC(s16 mode, s16 frameNo);
void fn_1_6DC(s16 mode, s16 frameNo);
void fn_1_7C8(s16 mode, s16 frameNo);
s32 fn_1_814(s32 seNo);
void fn_1_83C(s32 seNo);
void fn_1_864(s32 seNo, s32 speed);
void fn_1_894(s32 seNo, s16 pan);
void fn_1_8C4(Vec *pos, Vec *heading, float sndDist, float sndSpeed);
void fn_1_904(Vec *pos, Vec *heading);
s32 fn_1_934(s32 seId, Vec *pos);
void fn_1_964(s32 seNo, Vec *pos);
s32 fn_1_994(s16 streamId);
void fn_1_9BC(s32 streamNo, u8 vol, u32 speed);
void fn_1_9F4(s32 streamNo, s32 speed);
void fn_1_A24(void);
s32 fn_1_A44(s16 streamId);
s32 fn_1_A6C(s16 streamId);
s32 fn_1_A94(s16 streamId, s16 chanNo);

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

static s32 lbl_1_data_0 = 1;
static s32 lbl_1_data_4 = 1;
MGSEQ_PARAM lbl_1_data_8 = {
    0,
    2,
    fn_1_E8,
    fn_1_20C,
    fn_1_2D0,
    fn_1_410,
    fn_1_460,
    fn_1_5DC,
    fn_1_6DC,
    fn_1_7C8,
    fn_1_1B0,
};

M562Work *lbl_1_bss_0;
static OMOBJMAN *lbl_1_bss_4;

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_8);
    MgSeqModeHookAdd(4, fn_1_380);
}

void fn_1_E8(s16 mode, s16 frameNo)
{
    M562Work *work;

    work = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M562Work), 0x10000000);
    memset(lbl_1_bss_0, 0, sizeof(M562Work));
    fn_1_AC4(work, lbl_1_bss_4);
    work->mode = 0;
    work->stage = 1;
    fn_1_16F0(work, 0);
    fn_1_22694(&work->light, 0, 1.0f);
    fn_1_4748(&work->back, 0, 1.0f);
    MgSeqStatBitReset(0x20);
    MgSeqModeNext();
}

void fn_1_1B0(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    fn_1_FB0(work);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_20C(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (fn_1_1F54(work) != 0) {
        switch (work->stage) {
            case 1:
                fn_1_16F0(work, 0);
                break;
            case 2:
                fn_1_16F0(work, 1);
                break;
            case 3:
                fn_1_16F0(work, 2);
                break;
            case 4:
                fn_1_16F0(work, 3);
                break;
        }
        MgSeqModeNext();
    }
    work->mode = 1;
    fn_1_1330(work, 0);
}

void fn_1_2D0(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    if (work->stage == 1 && work->bgmStream < 0) {
        work->bgmStream = fn_1_A44(0x40);
        fn_1_9BC(work->bgmStream, 0x7F, 0);
    } else if (work->stage == 4 && work->bgmStream < 0) {
        work->bgmStream = fn_1_A44(0x41);
        fn_1_9BC(work->bgmStream, 0x7F, 0);
    }
    work->mode = 2;
    fn_1_1330(work, 0);
}

void fn_1_380(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    fn_1_2034(work);
    work->mode = 3;
    fn_1_1330(work, 0);
    lbl_1_data_0 = 1;
    if ((work->stage == 2 || work->stage == 3) && work->bgmStream >= 0) {
        fn_1_9BC(work->bgmStream, 0x7F, 1000);
    }
}

void fn_1_410(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    work->mode = 4;
    if (fn_1_1330(work, 1) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_460(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    if (lbl_1_data_0 != 0) {
        work->player.unk88 = 0;
        switch (work->stage) {
            case 1:
                fn_1_1CB0(work, 0, 0);
                break;
            case 2:
                fn_1_1CB0(work, 1, 0);
                break;
            case 3:
                fn_1_1CB0(work, 2, 0);
                break;
            case 4:
                fn_1_1CB0(work, 3, 0);
                break;
        }
        if (work->timer != 0) {
            MgTimerKill(work->timer);
            if (work->timer->stopF == 0) {
                work->timer->stopF = 1;
                work->timer->mode = 1;
            }
            work->timer = NULL;
        }
        if (work->stage == 4) {
            fn_1_1D9C(work);
        }
        lbl_1_data_4 = 1;
        lbl_1_data_0 = 0;
        if (work->stage == 3 || work->stage == 4) {
            fn_1_9F4(work->bgmStream, 100);
            work->bgmStream = -1;
        }
    }
    work->mode = 5;
    fn_1_1330(work, 0);
}

void fn_1_5DC(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (lbl_1_data_4 != 0) {
        if ((work->stage == 1 || work->stage == 2) && work->bgmStream >= 0) {
            fn_1_9BC(work->bgmStream, 0x60, 1000);
        }
        lbl_1_data_4 = 0;
    }
    if (work->unk22 == 0 && (work->stage == 3 || work->stage == 4)) {
        if (fn_1_1F54(work) != 0) {
            MgSeqModeNext();
            work->unk10 = 0;
            work->unk1C = 0;
        }
    } else {
        MgSeqModeNext();
        work->unk10 = 0;
        work->unk1C = 0;
    }
    work->mode = 6;
    fn_1_1330(work, 0);
}

void fn_1_6DC(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (work->unk22 == 0) {
        if (work->stage == 4) {
            MgSeqModeNext();
        } else {
            switch (work->stage) {
                case 1:
                    work->stage = 2;
                    MgSeqStatBitSet(0x20);
                    break;
                case 2:
                    work->stage = 3;
                    MgSeqStatBitSet(0x20);
                    break;
                case 3:
                    work->stage = 4;
                    MgSeqStatBitReset(0x20);
                    break;
            }
            MgSeqModeSet(2);
        }
    } else if (fn_1_2C118(work) != 0) {
        MgSeqModeSet(10);
    }
    work->mode = 7;
    fn_1_1330(work, 0);
}

void fn_1_7C8(s16 mode, s16 frameNo)
{
    M562Work *work = lbl_1_bss_0;

    fn_1_1F54(work);
    work->mode = 8;
    fn_1_1330(work, 0);
}

s32 fn_1_814(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_83C(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_864(s32 seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_894(s32 seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_8C4(Vec *pos, Vec *heading, float sndDist, float sndSpeed)
{
    HuAudFXListnerSet(pos, heading, sndDist, sndSpeed);
}

void fn_1_904(Vec *pos, Vec *heading)
{
    HuAudFXListnerUpdate(pos, heading);
}

s32 fn_1_934(s32 seId, Vec *pos)
{
    return HuAudFXEmiterPlay(seId, pos);
}

void fn_1_964(s32 seNo, Vec *pos)
{
    HuAudFXEmiterUpDate(seNo, pos);
}

s32 fn_1_994(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_9BC(s32 streamNo, u8 vol, u32 speed)
{
    HuAudSStreamVolSet(streamNo, vol, speed);
}

void fn_1_9F4(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_A24(void)
{
    HuAudAllStop();
}

s32 fn_1_A44(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_A6C(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_A94(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}

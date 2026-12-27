#include "REL/mgwarsDll.h"

#define _MATH_H
double sin(double);
#ifndef TARGET_PC
void *memset(void *, int, unsigned long);
#else
#include <string.h>
#endif

typedef struct MgwarsScoreEntry_s {
    s32 value; // 0x00 (relative to entry)
    s16 grpId; // 0x04
    MGSCORE *score; // 0x08
} MGWARS_SCORE_ENTRY;

typedef struct MgwarsScoreWork_s {
    s16 time; // 0x00
    s8 state; // 0x02
    s8 mode; // 0x03
    MGWARS_SCORE_ENTRY entry[4]; // 0x04
} MGWARS_SCORE_WORK;

typedef struct MgwarsScorePos_s {
    float x0;
    float y0;
    float x1;
    float y1;
} MGWARS_SCORE_POS;

void fn_1_EF70(s32 arg0, HuVec2f *pos);
void fn_1_F068(void);
void fn_1_F0B8(void);
void fn_1_F808(s32 arg0);
void fn_1_F828(s32 arg0);
void fn_1_F848(s32 arg0, s32 arg1);
void fn_1_F860(void);
void fn_1_F884(void);

struct {
    MGWARS_SCORE_POS pos[4]; // 0x00
    s32 ids[15]; // 0x40
} lbl_1_data_670 = {
    {
        { 100.0f, 130.0f, -220.0f, 130.0f },
        { 480.0f, 130.0f, 800.0f, 130.0f },
        { 100.0f, 255.0f, -220.0f, 255.0f },
        { 480.0f, 255.0f, 800.0f, 255.0f },
    },
    { 0x9B002F, 0x9B0030, 0x9B0031, 0x9B0032, 0x9B0033, 0x9B0034, 0x9B0035, 0x9B0036, 0x9B0037, 0x9B0038, 0x9B0039, 0x9B003A, 0x9B003B, 0x9B0038, 0x9B0038 }
};
s32 lbl_1_data_6EC[4] = { 0x9B002B, 0x9B002C, 0x9B002D, 0x9B002E };

MGWARS_SCORE_WORK lbl_1_bss_418;

#define SCORE_POS_SET(i, x, y) \
    do { \
        HuSprGrpPosSet(lbl_1_bss_418.entry[(i)].grpId, (x), (y)); \
        switch (i) { \
            case 0: \
            case 1: \
                MgScorePosSet(lbl_1_bss_418.entry[(i)].score, (x) - 10.0f, 6.0f + (y)); \
                break; \
            case 2: \
            case 3: \
                MgScorePosSet(lbl_1_bss_418.entry[(i)].score, (x) - 10.0f, (y) - 6.0f); \
                break; \
        } \
    } while (0)

void fn_1_EF70(s32 arg0, HuVec2f *pos)
{
    SCORE_POS_SET(arg0, pos->x, pos->y);
}

void fn_1_F068(void)
{
    memset(&lbl_1_bss_418, 0, sizeof(lbl_1_bss_418));
    HuPrcChildCreate(fn_1_F0B8, 100, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: operand order of 3.141592653589793 * t * 0.5 (compiler evaluates t * 0.5 first)
void fn_1_F0B8(void)
{
    MGWARS_SCORE_WORK *work = &lbl_1_bss_418;
    s32 i;
    s32 j;
    s32 m;
    MGSCORE *score;
    s32 value;
    s16 grp;
    ANIMDATA *anim;
    MGSCORE *score2;
    s16 spr;

    while (1) {
        switch (lbl_1_bss_418.state) {
            case 0:
                for (j = 0; j < 4; j++) {
                    grp = HuSprGrpCreate(1);
                    work->entry[j].grpId = grp;
                    score = MgScoreCreate(0x960031, -1, 1);
                    work->entry[j].score = score;
                    MgScoreMaxDigitSet(score, 2);
                    MgScoreDispOn(score);
                    MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
                    anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_6EC[j], 0x10000000, HEAP_MODEL));
                    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 100, 0));
                    for (m = 0; m < 1; m++) {
                        HuSprAttrSet(grp, m, 1);
                    }
                    fn_1_EF70(j, (HuVec2f *)&lbl_1_data_670.pos[j].x1);
                }
                lbl_1_bss_418.mode = 2;
                lbl_1_bss_418.state = 1;
                break;
            case 1:
                switch (work->mode) {
                    case 1: {
                        float t;
                        HuVec2f pos;
                        t = (float)work->time / 60.0f;
                        t = sin(3.141592653589793 * t * 0.5);
                        t = sin(3.141592653589793 * t * 0.5);
                        if (work->time > 60) {
                            work->time = 0;
                            work->mode = 2;
                        } else {
                            for (i = 4; i-- != 0;) {
                                pos.x = lbl_1_data_670.pos[i].x0 + (t * (lbl_1_data_670.pos[i].x1 - lbl_1_data_670.pos[i].x0));
                                pos.y = lbl_1_data_670.pos[i].y0 + (t * (lbl_1_data_670.pos[i].y1 - lbl_1_data_670.pos[i].y0));
                                fn_1_EF70(i, &pos);
                            }
                            work->time++;
                        }
                        break;
                    }
                    case 2:
                        break;
                    case 0: {
                        float t;
                        HuVec2f pos;
                        t = (float)work->time / 60.0f;
                        t = sin(3.141592653589793 * t * 0.5);
                        t = sin(3.141592653589793 * t * 0.5);
                        if (work->time > 60) {
                            work->time = 0;
                            work->mode = 2;
                        } else {
                            for (i = 4; i-- != 0;) {
                                pos.x = lbl_1_data_670.pos[i].x1 + (t * (lbl_1_data_670.pos[i].x0 - lbl_1_data_670.pos[i].x1));
                                pos.y = lbl_1_data_670.pos[i].y1 + (t * (lbl_1_data_670.pos[i].y0 - lbl_1_data_670.pos[i].y1));
                                fn_1_EF70(i, &pos);
                            }
                            work->time++;
                        }
                        break;
                    }
                }
                for (i = 0; i < 4; i++) {
                    spr = work->entry[i].grpId;
                    value = work->entry[i].value;
                    if (value > 99) {
                        value = 99;
                    }
                    score2 = work->entry[i].score;
                    MgScoreValueSet(score2, value);
                }
                break;
        }
        HuPrcVSleep();
    }
}

void fn_1_F808(s32 arg0)
{
    lbl_1_bss_418.entry[arg0].value++;
}

void fn_1_F828(s32 arg0)
{
    lbl_1_bss_418.entry[arg0].value--;
}

void fn_1_F848(s32 arg0, s32 arg1)
{
    lbl_1_bss_418.entry[arg0].value = arg1;
}

void fn_1_F860(void)
{
    lbl_1_bss_418.mode = 0;
    lbl_1_bss_418.time = 0;
}

void fn_1_F884(void)
{
    lbl_1_bss_418.mode = 1;
    lbl_1_bss_418.time = 0;
}

#include "game/audio.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/saveload.h"
#include "game/sprite.h"
#include "game/thpmain.h"
#include "game/window.h"
#include "game/wipe.h"

#include "math.h"
#ifdef TARGET_PC
#include "game/disp.h"
#include "port/widescreen.h"
#endif

#ifdef TARGET_PC
/* 16:9: the film is 544x304 and stood in the middle of a black picture.  It is enlarged evenly until it is as wide as the screen (nothing is cut off), stands at the
 * upper edge, and fades to black towards the lines of text, which move down a little. */
#define STAFF_FILM_W 544.0f
#define STAFF_FILM_H 304.0f
#define STAFF_TEXT_DOWN 36.0f
#define STAFF_END_TIME 90.0f
static float staffFilmFull;   /* 0..1: when the last line has left, the darkness goes and the film (its stars, END) grows to the whole height; only its plain sides leave the picture */
static float StaffFilmScale(void)
{
    float wide = (PORT_WS_LOGICAL_W + 2.0f * PORT_WS_PAD) / STAFF_FILM_W, t = staffFilmFull * staffFilmFull * (3.0f - 2.0f * staffFilmFull);
    return PortWsActive() ? wide + (HU_DISP_HEIGHT / STAFF_FILM_H - wide) * t : 1.0f;
}
static float StaffFilmY(void) { return PortWsActive() ? StaffFilmScale() * STAFF_FILM_H * 0.5f : 192.0f; }
static float StaffTextDown(void) { return PortWsActive() ? STAFF_TEXT_DOWN : 0.0f; }
static void StaffFadeDraw(HUSPRITE *sp);
#define STAFF_SIDE PortWsPad()   /* the lines come from and go beyond the wider edge */
#else
#define StaffTextDown() 0.0f
#define STAFF_SIDE 0.0f
#endif

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);
void StaffStub(void);
float StaffPosGet(float time, float accel, float mid, float decel);
void StaffMain(OMOBJ *obj);
void StaffInit(OMOBJ *obj);
void StaffExit(OMOBJ *obj);

// Credits script, one table per language (0 and 1). Entries >= 0 are message numbers.
// -1: end of list, -2 <time>: wait <time>/10 seconds then next page,
// -3 <win>: keep window <win> on screen, -4 <type>: set next page type, -5 <type>: set page type.
static const s32 staffData[2][0x400] = {
    {
        -2, 50, 0x1006E, 0x10000,
        -2, 30, 0x1006F, 0x10001,
        -2, 30, 0x10070, 0x10002,
        -2, 30, 0x10071, 0x10003,
        -2, 30, -3, 0, 0x10071, 0x10004, 0x10005, 0x10006,
        -2, 30, -3, 0, 0x10071, 0x10007, 0x10008,
        -2, 30, -3, 0, 0x10071, 0x10009, 0x1000A,
        -2, 30, 0x10072, 0x1000B,
        -2, 30, 0x10073, 0x1000C, 0x1000D, 0x1000E,
        -2, 30, -3, 0, 0x10073, 0x1000F, 0x10010,
        -2, 30, -3, 0, 0x10073, 0x10011, 0x10012,
        -2, 30, -3, 0, 0x10073, 0x10013, 0x10014,
        -2, 30, -3, 0, 0x10073, 0x10015, 0x10016, 0x10017,
        -2, 30, -3, 0, 0x10073, 0x10018, 0x10019,
        -2, 30, -3, 0, 0x10073, 0x1001A, 0x1001B,
        -2, 30, -3, 0, 0x10073, 0x1001C, 0x1001D, 0x1001E,
        -2, 30, -3, 0, 0x10073, 0x1001F, 0x10020,
        -2, 30, 0x10074, 0x10021,
        -2, 30, 0x10075, 0x10022,
        -2, 30, 0x10076, 0x10023, 0x10024, 0x10025,
        -2, 30, -3, 0, 0x10076, 0x10026, 0x10027,
        -2, 30, -3, 0, 0x10076, 0x10028, 0x10029,
        -2, 30, -3, 0, 0x10076, 0x1002A, 0x1002B,
        -2, 30, -3, 0, 0x10076, 0x1002C, 0x1002D, 0x1002E,
        -2, 30, -3, 0, 0x10076, 0x1002F, 0x10030, 0x10031,
        -2, 30, -3, 0, 0x10076, 0x10032, 0x10033,
        -2, 30, -3, 0, 0x10076, 0x10034, 0x10035, 0x10036,
        -2, 30, -3, 0, 0x10076, 0x10037, 0x10038, 0x10039,
        -2, 30, -3, 0, 0x10076, 0x1003A, 0x1003B, 0x1003C,
        -2, 30, -3, 0, 0x10076, 0x1003D, 0x1003E, 0x1003F,
        -2, 30, -3, 0, 0x10076, 0x10040, 0x10041,
        -2, 30, 0x10077, 0x10042, 0x10043,
        -2, 30, 0x10078, 0x10044,
        -2, 30, 0x10079, 0x10045,
        -2, 30, 0x1007A, 0x10046,
        -2, 30, 0x1007B, 0x10047, 0x10048, 0x10049,
        -2, 30, -3, 0, 0x1007B, 0x1004A, 0x1004B,
        -2, 30, 0x1007C, 0x1004C, 0x1004D,
        -2, 30, 0x1007D, 0x1004E, 0x1004F,
        -2, 30, 0x1007E, 0x10050,
        -2, 30, 0x1007F, 0x10052, 0x10053,
        -2, 30, -3, 0, 0x1007F, 0x10054, 0x10055,
        -2, 30, -3, 0, 0x1007F, 0x10056, 0x10057, 0x10058,
        -2, 30, -3, 0, 0x1007F, 0x10059,
        -2, 30, -3, 0, 0x1007F, 0x1005A, 0x1005B, 0x1005C,
        -2, 30, 0x10081, 0x1005F, 0x10060,
        -2, 30, 0x10082, 0x10061, 0x10066, 0x10062,
        -2, 30, 0x10083, 0x1005E, 0x1005D,
        -2, 30, 0x10080, 0x10063,
        -2, 30, 0x10084, 0x10064, 0x10065,
        -2, 30, -1,
    },
    {
        -2, 50, 0x1006E, 0x10000,
        -2, 30, 0x1006F, 0x10001,
        -2, 30, 0x10070, 0x10002,
        -2, 30, 0x10071, 0x10003,
        -2, 30, -3, 0, 0x10071, 0x10004, 0x10005, 0x10006,
        -2, 30, -3, 0, 0x10071, 0x10007, 0x10008,
        -2, 30, -3, 0, 0x10071, 0x10009, 0x1000A,
        -2, 30, -5, -24, 0x10072, 0x1000B,
        -2, 30, 0x10073, 0x1000C, 0x1000D, 0x1000E,
        -2, 30, -3, 0, 0x10073, 0x1000F, 0x10010,
        -2, 30, -3, 0, 0x10073, 0x10011, 0x10012,
        -2, 30, -3, 0, 0x10073, 0x10013, 0x10014,
        -2, 30, -3, 0, 0x10073, 0x10015, 0x10016, 0x10017,
        -2, 30, -3, 0, 0x10073, 0x10018, 0x10019,
        -2, 30, -3, 0, 0x10073, 0x1001A, 0x1001B,
        -2, 30, -3, 0, 0x10073, 0x1001C, 0x1001D, 0x1001E,
        -2, 30, -3, 0, 0x10073, 0x1001F, 0x10020,
        -2, 30, -5, -64, 0x10074, 0x10021,
        -2, 30, 0x10075, 0x10022,
        -2, 30, 0x10076, 0x10023, 0x10024, 0x10025,
        -2, 30, -3, 0, 0x10076, 0x10026, 0x10027,
        -2, 30, -3, 0, 0x10076, 0x10028, 0x10029,
        -2, 30, -3, 0, 0x10076, 0x1002A, 0x1002B,
        -2, 30, -3, 0, 0x10076, 0x1002C, 0x1002D, 0x1002E,
        -2, 30, -3, 0, 0x10076, 0x1002F, 0x10030, 0x10031,
        -2, 30, -3, 0, 0x10076, 0x10032, 0x10033,
        -2, 30, -3, 0, 0x10076, 0x10034, 0x10035, 0x10036,
        -2, 30, -3, 0, 0x10076, 0x10037, 0x10038, 0x10039,
        -2, 30, -3, 0, 0x10076, 0x1003A, 0x1003B, 0x1003C,
        -2, 30, -3, 0, 0x10076, 0x1003D, 0x1003E, 0x1003F,
        -2, 30, -3, 0, 0x10076, 0x10040, 0x10041,
        -2, 30, 0x10077, 0x10042, 0x10043,
        -2, 30, -5, -64, 0x10078, 0x10044,
        -2, 30, 0x10079, 0x10045,
        -2, 30, -5, 16, 0x1007A, 0x10046,
        -2, 30, 0x1007B, 0x10047, 0x10048, 0x10049,
        -2, 30, -3, 0, 0x1007B, 0x1004A, 0x1004B,
        -2, 30, 0x1007C, 0x1004C, 0x1004D,
        -2, 30, -5, -16, 0x1007D, 0x1004E, 0x1004F,
        -2, 30, 0x1007E, 0x10050,
        -2, 30, -5, -64, 0x10085, 0x10088, 0x10089, 0x1008A,
        -2, 30, -3, 0, 0x10085, 0x1008B, 0x1008C,
        -2, 30, -5, -64, 0x10086, 0x1008D, 0x1008E,
        -2, 30, 0x10087, 0x1008F, 0x10090, 0x10091,
        -2, 30, -3, 0, 0x10087, 0x10092, 0x10093,
        -2, 30, -3, 0, 0x10087, 0x10094, 0x10095,
        -2, 30, -5, -16, 0x1007F, 0x10096, 0x10097,
        -2, 30, -3, 0, 0x10052, 0x10053,
        -2, 30, -3, 0, 0x1007F, 0x10054, 0x10055,
        -2, 30, -3, 0, 0x1007F, 0x10056, 0x10057, 0x10058,
        -2, 30, -3, 0, 0x1007F, 0x10059,
        -2, 30, -3, 0, 0x1007F, 0x1005A, 0x1005B, 0x1005C,
        -2, 30, 0x10081, 0x1005F, 0x10060,
        -2, 30, 0x10082, 0x10061, 0x10066, 0x10062,
        -2, 30, 0x10083, 0x1005E, 0x1005D,
        -2, 30, 0x10080, 0x10063,
        -2, 30, -4, 1, 0x10084, 0x10064, 0x10065,
        -2, 30, -1,
    },
};

// Unreferenced initialized data at the start of .data (original values -1, 1).
s32 lbl_1_data_0[2] = { -1, 1 };
static s32 staffMode = -1;
static s16 staffWinMoveF[5] = { 0, 0, 0, 0, 0 };

static OMOBJ *staffObj;
static OMOBJ *staffOutView;
static HUPROCESS *objman;
static s16 staffMes;
u8 lbl_1_bss_A0[6];
static s32 glightId;
static s32 staffEndSprId;
static s32 staffEndMesSprId;
s32 lbl_1_bss_90;
static s32 staffCopyrightSprId;
static s16 staffTHPSprId;
static s16 staffTHPSprGId;
static s16 staffWinId[5];
static HuVec2f staffWinSize[5];
static HuVec2f staffWinPos[5];
static s16 staffType;
static s16 staffNextType;
static s32 staffTime;
static s32 staffNo;
static s32 staffLineNo;
s32 lbl_1_bss_14[2];
static s32 staffEndF;
s32 lbl_1_bss_C[2];
static s32 staffTHPMode;
static float staffEndMesTime;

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

void StaffStub(void)
{
}

float StaffPosGet(float time, float accel, float mid, float decel)
{
    float total;
    float pos;
    float pos2;
    float pos3;

    total = decel / 2.0f + (accel / 2.0f + mid);
    if (time < accel) {
        pos = (((1.0f + time) / 2.0f * time) / accel) / total;
    } else {
        if (time < accel + mid) {
            pos2 = ((((1.0f + accel) / 2.0f * accel) / accel) / total) + ((time - accel) / total);
        } else {
            if (time < (decel + (accel + mid)) - 1.0f) {
                pos3 = 1.0f - ((((1.0f + (((decel + (accel + mid)) - time) - 1.0f)) / 2.0f * ((((decel + (accel + mid)) - 1.0f) - time) - 1.0f)) / (decel - 1.0f)) / total);
            } else {
                pos3 = 1.0f;
            }
            pos2 = pos3;
        }
        pos = pos2;
    }
    return pos;
}

// NONMATCHING: logic identical (control flow and data accesses line up with the original);
// remaining differences are scratch-register choice and float-constant load order.
void StaffMain(OMOBJ *obj)
{
    float slide1;
    float slide5;
    float slide7;
    float winScale;
    float winScaleY;
    float totalW;
    float totalH;
    float addW;
    float addH;
    s32 i;
    s32 len;
    s32 lang;
    s32 j;
    s32 sum;
    s32 btn;
    s32 nextF;
    s32 fadeTime;
    s32 volume;
    s16 wipeTime;

    lang = GWLanguageGet();
    switch (lang) {
        case 0:
            lang = 0;
            len = 0x12;
            break;
        case 1:
            lang = 1;
            len = 9;
            break;
    }
#ifdef TARGET_PC
    {
        float scale, y;
        if (staffMode >= 8 && staffFilmFull < 1.0f) {
            staffFilmFull += 1.0f / STAFF_END_TIME;
            if (staffFilmFull > 1.0f) {
                staffFilmFull = 1.0f;
            }
        }
        scale = StaffFilmScale();
        y = StaffFilmY();
        if (staffTHPMode >= 2 && staffTHPMode <= 5) {
            HuSprPosSet(staffTHPSprId, 0, 288.0f, y);
            HuSprScaleSet(staffTHPSprId, 0, scale, scale);
        }
        espPosSet(staffEndSprId, 288.0f, y);
        espScaleSet(staffEndSprId, scale, scale);
        espPosSet(staffEndMesSprId, 288.0f + 3.0f * scale, y + 8.0f * scale);
        espScaleSet(staffEndMesSprId, scale, scale);
    }
#endif
    if (staffTHPMode == 0) {
        staffTHPSprId = HuSprGrpCreate(1);
        staffTHPMode += 1;
    }
    if (staffTHPMode == 1) {
        staffTHPSprGId = HuTHPSprCreateVol("movie/st_movie.thp", 0, 5, 105.0f);
        if (staffTHPSprGId != -1) {
            HuSprGrpMemberSet(staffTHPSprId, 0, staffTHPSprGId);
            HuSprPosSet(staffTHPSprId, 0, 288.0f, 192.0f);
            HuSprGrpDrawNoSet(staffTHPSprId, 0x7F);
            HuSprPriSet(staffTHPSprId, 0, 5);
            staffTHPMode += 1;
        }
    } else if (staffTHPMode == 2 || staffTHPMode == 3) {
        staffTHPMode += 1;
    } else if (staffTHPMode == 4) {
        if (HuTHPFrameGet() <= 0x78 && HuTHPFrameGet() >= 0x3C) {
            espDispOn(staffEndSprId);
        }
        if (HuTHPEndCheck()) {
            HuTHPClose();
            staffTHPMode += 1;
        }
    } else if (staffTHPMode == 5) {
        if (!HuTHPProcCheck()) {
            HuSprGrpKill(staffTHPSprId);
            staffTHPMode += 1;
            staffEndMesTime = 0.0f;
        }
    } else if (staffTHPMode == 6) {
        staffEndMesTime += 1.0f;
        espDispOn(staffEndMesSprId);
        espTPLvlSet(staffEndMesSprId, staffEndMesTime / 120.0f);
        if (staffEndMesTime >= 120.0f) {
            staffTHPMode += 1;
        }
    } else {
        // ORIGINAL BUG: no-op comparison, probably meant to do something at mode 7
        staffTHPMode == 7;
    }
    if (staffTHPMode >= 4) {
        if (lang == 0) {
            winScale = 0.75f;
            winScaleY = 0.75f;
        } else {
            winScale = 1.0f;
            winScaleY = 0.75f;
        }
        if (staffMode == -1) {
            if (staffData[lang][staffNo] != -2) {
                staffMode += 1;
                staffTime = 0;
            } else {
                staffTime += 1;
                if (staffTime >= (staffData[lang][staffNo + 1] * 0x3C) / 10) {
                    staffMode += 1;
                    staffTime = 0;
                    staffNo += 2;
                }
            }
        } else if (staffMode == 0) {
            staffLineNo = 0;
            if (staffData[lang][staffNo] == -4) {
                staffNo += 1;
                staffNextType = staffData[lang][staffNo];
                staffNo += 1;
            } else if (staffData[lang][staffNo] == -5) {
                staffNo += 1;
                staffType = staffData[lang][staffNo];
                staffNo += 1;
            } else {
                totalW = 0.0f;
                totalH = 0.0f;
                for (i = 0; i < 5; i++) {
                    if (staffData[lang][staffNo] < 0) {
                        break;
                    }
                    HuWinMesMaxSizeGet(1, &staffWinSize[i], staffData[lang][staffNo]);
                    staffWinSize[i].y = (i == 0) ? 0x1C : 0x1C;
                    if (staffWinMoveF[i] == 0) {
                        staffWinId[i] = HuWinCreate(-200.0f, -200.0f, staffWinSize[i].x, staffWinSize[i].y, 1);
                        HuWinBGTPLvlSet(staffWinId[i], 0.0f);
                        HuWinMesSpeedSet(staffWinId[i], 0);
                        HuWinMesSet(staffWinId[i], staffData[lang][staffNo]);
                        HuWinScaleSet(staffWinId[i], winScale, winScaleY);
                    }
                    staffLineNo += 1;
                    staffNo += 1;
                }
                for (i = 0; i < staffLineNo; i++) {
                    if (i != 0) {
                        addW = winScale * staffWinSize[i].x;
                    } else {
                        addW = 0.0f;
                    }
                    totalW += addW;
                    if (i != 0) {
                        addH = winScaleY * staffWinSize[i].y;
                    } else {
                        addH = 0.0f;
                    }
                    totalH += addH;
                }
                for (i = 0; i < staffLineNo; i++) {
                    if (staffWinMoveF[i] != 1) {
                        nextF = 0;
                        if (staffNextType == 0 && i == 0) {
                            nextF = 1;
                        }
                        staffWinPos[i].x = nextF ? 82.28571f : 288.0f - (winScale * staffWinSize[i].x / 2.0f);
                    }
                    staffWinPos[i].y = (i == 0) ? 346.0
                        : (i == 1) ? (((417.0f + (28.0f * (1.0f - winScaleY))) - (2.0f * (28.0f * winScaleY))) - (totalH / 2.0f)) + (winScaleY * staffWinSize[i].y)
                                   : (winScaleY * staffWinSize[i].y / 2.0f) + (staffWinPos[i - 1].y + (winScaleY * staffWinSize[i - 1].y / 2.0f));
                }
                staffMode += 1;
                staffTime = 0;
                staffType = 0;
            }
        } else if (staffMode == 1 || staffMode == 3) {
            float t1;
            float t3;

            staffTime += 1;
            slide1 = (staffMode == 1)
                ? (t1 = StaffPosGet((float)staffTime, 1.0f, (float)(len - len / 2), (float)(len / 2))) - 1.0f
                : (t3 = StaffPosGet((float)staffTime, (float)len, (float)(len - len), 1.0f));
            for (i = staffLineNo - 1; i >= 0; i--) {
                if (staffWinMoveF[i] != 1) {
                    #ifdef TARGET_PC
                    HuWinPosSet(staffWinId[i], staffWinPos[i].x - ((480.0f + PortWsPad()) * slide1), staffWinPos[i].y + StaffTextDown());   /* WS3: slide in from beyond the wider left edge */
#else
                    HuWinPosSet(staffWinId[i], staffWinPos[i].x - (480.0f * slide1), staffWinPos[i].y);
#endif
                }
            }
            if (staffTime >= len) {
                staffMode += 1;
                staffTime = 0;
                if (staffMode == 2) {
                    for (i = 0; i < 5; i++) {
                        staffWinMoveF[i] = 0;
                    }
                }
            }
        } else if (staffMode == 2) {
            if (staffData[lang][staffNo] != -2) {
                staffMode += 1;
                staffTime = 0;
            } else {
                staffTime += 1;
                if (staffTime >= (staffData[lang][staffNo + 1] * 0x3C) / 10) {
                    staffMode += 1;
                    staffTime = 0;
                    staffNo += 2;
                    if (staffData[lang][staffNo] == -3) {
                        staffNo += 1;
                        staffWinMoveF[staffData[lang][staffNo]] = 1;
                        staffNo += 1;
                    }
                }
            }
        } else if (staffMode == 4) {
            for (i = 0; i < staffLineNo; i++) {
                if (staffWinMoveF[i] == 0) {
                    HuWinExKill(staffWinId[i]);
                }
            }
            staffMode = 0;
            if (staffData[lang][staffNo] == -1) {
                staffNo = 0;
                staffMode = 5;
                staffTime = 0;
            }
        } else if (staffMode == 5) {
            float t5;

            staffTime += 1;
            t5 = StaffPosGet((float)staffTime, 1.0f, 11.0f, 11.0f);
            slide5 = t5 - 1.0f;
            espDispOn(staffCopyrightSprId);
            espPosSet(staffCopyrightSprId, (s32)(288.0f - ((640.0f + STAFF_SIDE) * slide5)), 392.0f + StaffTextDown());
            if (staffTime >= 0x16) {
                staffMode += 1;
                staffTime = 0;
            }
        } else if (staffMode == 6) {
            staffTime += 1;
            if (staffTime >= 0x4B0) {
                staffMode += 1;
                staffTime = 0;
            }
        } else if (staffMode == 7) {
            float t7;

            staffTime += 1;
            t7 = StaffPosGet((float)staffTime, 11.0f, 11.0f, 1.0f);
            slide7 = t7;
            espDispOn(staffCopyrightSprId);
            espPosSet(staffCopyrightSprId, (s32)(288.0f - ((640.0f + STAFF_SIDE) * slide7)), 392.0f + StaffTextDown());
            if (staffTime >= 0x16) {
                staffMode += 1;
                staffTime = 0;
            }
        }
    }
    if (staffEndF == 0) {
        sum = 0;
        for (j = 0; j < 10; j++) {
            sum += GwCommon.storyPlayNum[j];
        }
        for (j = 0; j < 4; j++) {
            if (GwPlayerConf[j].type == 0) {
                btn = HuPadBtn[GwPlayerConf[j].padNo];
                if ((sum > 1 && !WipeCheckEnd() && (btn & 0x1000) != 0) || (staffTHPMode >= 7 && (btn & 0x1300) != 0)) {
                    staffEndF = 1;
                }
            }
        }
        if (omSysExitReq != 0) {
            staffEndF = 1;
        }
        if (staffEndF == 1) {
            if (staffTHPMode == 7) {
                fadeTime = 0xDAC;
            } else {
                fadeTime = 0x4E2;
            }
            HuAudFadeOut(fadeTime);
            if (HuTHPProcCheck()) {
                if (staffTHPMode == 7) {
                    volume = 0xDAC;
                } else {
                    volume = 0x4E2;
                }
                HuTHPSetVolume(0, volume);
            }
            if (staffTHPMode == 7) {
                wipeTime = 0x78;
            } else {
                wipeTime = 0x2D;
            }
            WipeCreate(2, 0, wipeTime);
        }
    }
    staffEndF += staffEndF > 0;
    if (staffEndF > 2 && !WipeCheckEnd()) {
        obj->objFunc = StaffExit;
    }
}

#ifdef TARGET_PC
/* strips of growing darkness over the lower part of the film; the state is that of the plain screen fade (wipe.c) */
static void StaffFadeDraw(HUSPRITE *sp)
{
    enum { TOP = 303, STEP = 3, NUM = 42 };
    Mtx44 proj;
    Mtx modelview;
    s32 i;

    if (!PortWsActive() || staffFilmFull >= 1.0f) {
        return;
    }
    MTXOrtho(proj, 0, HU_FB_HEIGHT, 0, HU_FB_WIDTH, 0, 10);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    MTXIdentity(modelview);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetScissor(0, 0, HU_FB_WIDTH, HU_FB_HEIGHT);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    for (i = 0; i < NUM; i++) {
        float t = (i + 1) / (float)NUM;
        GXColor color = { 0, 0, 0, 0 };
        color.a = (u8)(255.0f * t * t * (3.0f - 2.0f * t) * (1.0f - staffFilmFull));
        GXSetTevColor(GX_COLOR1, color);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2u16(0, TOP + i * STEP);
        GXPosition2u16(HU_FB_WIDTH, TOP + i * STEP);
        GXPosition2u16(HU_FB_WIDTH, TOP + (i + 1) * STEP);
        GXPosition2u16(0, TOP + (i + 1) * STEP);
        GXEnd();
    }
}
#endif

void StaffInit(OMOBJ *obj)
{
    staffEndSprId = espEntry(0xC00000, 10, 0);
    espDispOff(staffEndSprId);
    espPosSet(staffEndSprId, 288.0f, 192.0f);
    espDrawNoSet(staffEndSprId, 0x7F);
    staffEndMesSprId = espEntry(0xC00001, 8, 0);
    espDispOff(staffEndMesSprId);
    espTPLvlSet(staffEndMesSprId, 0.0f);
    espPosSet(staffEndMesSprId, 291.0f, 200.0f);
    espDrawNoSet(staffEndMesSprId, 0);
    staffCopyrightSprId = espEntry(0xC00002, 5, 0);
    espDispOff(staffCopyrightSprId);
    espDrawNoSet(staffCopyrightSprId, 0);
    espPosSet(staffCopyrightSprId, 288.0f, 392.0f);
    espAttrSet(staffCopyrightSprId, 8);
#ifdef TARGET_PC
    staffFilmFull = 0.0f;
    espAttrSet(staffCopyrightSprId, HUSPR_ATTR_ADDCOL);   /* white on a black plate: added, the plate does not cut a box out of the film */
    espAttrSet(staffEndSprId, HUSPR_ATTR_LINEAR);
    espAttrSet(staffEndMesSprId, HUSPR_ATTR_LINEAR);
    {
        HUSPRGRPID grp = HuSprGrpCreate(1);
        HUSPRID spr = HuSprFuncCreate(StaffFadeDraw, 1);
        if (grp != HUSPR_GRP_NONE && spr != HUSPR_NONE) {
            HuSprGrpMemberSet(grp, 0, spr);
            HuSprGrpDrawNoSet(grp, 0x7F);   /* the film's layer, over the film */
        }
    }
#endif
    WipeCreate(1, 0, 0x3C);
    obj->objFunc = StaffMain;
}

void ObjectSetup(void)
{
    OSReport("******* Staff ObjectSetup *********\n");
    objman = omInitObjMan(0x258, 0x2000);
    omGameSysInit(objman);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 0x280, 0x1E0);
    CZoom = 4000.0f;
    Center.x = 1800.0f;
    Center.y = -150.0f;
    Center.z = 0.0f;
    CRot.x = -40.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    {
        HuVecF lightPos = { 0.0f, 5000.0f, 0.0f };
        HuVecF lightDir = { 0.0f, -1.0f, -0.5f };
        GXColor lightColor = { 0xFF, 0xFF, 0xFF, 0xFF };

        glightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    }
    Hu3DGLightStaticSet(glightId, 1);
    Hu3DGLightInfinitytSet(glightId);
    staffMes = -1;
    staffOutView = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutView);
    staffOutView->work[0] = 1;
    staffObj = omAddObjEx(objman, 0, 0, 0, -1, StaffInit);
}

void StaffExit(OMOBJ *obj)
{
    if (!WipeCheckEnd()) {
        HuTHPClose();
        while (HuTHPProcCheck()) {
            HuPrcVSleep();
        }
        if (staffMes >= 0) {
            GameMesKill(staffMes);
        }
        GameMesClose();
        HuAudAllStop();
        SLSaveStaffExec();
        omOvlReturnEx(2, 1);
        while (1) {
            HuPrcVSleep();
        }
    }
}

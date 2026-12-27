// TODO(shared header): game/audio.h declares HuAudFXPanning as void (int, s16); the original
// code was compiled against int (int, int), so rename the header's declaration here.
#define HuAudFXPanning HuAudFXPanning_hdr
// The real math.h would make sqrtf a C++-mangled weak function; the original has an unmangled
// weak sqrtf at the end of .text, so declare the math functions by hand and define sqrtf below.
#define _MATH_H
#define M_PI 3.141592653589793
double atan2(double y, double x);
double cos(double x);
double sin(double x);
#define fabs(x) __fabs(x)
float sqrtf(float x);
#include "humath.h"
#include "string.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"

#include "REL/m566Dll.h"

#include "datanum/char.h"
#include "datanum/charmot.h"
#include "datanum/mgconst.h"

#include "game/audio.h"

#undef HuAudFXPanning
int HuAudFXPanning(int seNo, int pan);

// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

typedef struct M566Esprite_s {
    s16 memberNo;
    s16 animNo;
} M566ESPRITE;

typedef struct M566Espanim_s {
    u32 dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M566ESPANIM;

extern M566ESPRITE esprite[];
extern M566ESPANIM espanim[];

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_A0(void);
void fn_1_518(s32 seNo, float x, float z);
void fn_1_668(OMOBJ *obj);
void fn_1_48F8(OMOBJ *obj);
void fn_1_8F1C(OMOBJ *obj);
void fn_1_9F20(HU3DMODEL *model, Mtx mtx);
void fn_1_A654(HU3DMODEL *model, Mtx mtx);
void fn_1_C06C(HU3DMODEL *model, Mtx mtx);
void fn_1_C708(OMOBJ *obj);
void fn_1_DACC(OMOBJ *obj);
void fn_1_DEAC(OMOBJ *obj);
void fn_1_E4EC(OMOBJ *obj);
void fn_1_E544(OMOBJ *obj);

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

int rand8(void);

static s32 lbl_1_data_0[7] = { 0x79001C, 0x79001C, 0x79001C, 0x79001D, 0x79001D, 0x79001D, 0x79000F };
// espEntry ids: [player][7] (0x1C bytes each), followed by 0x30 bytes of data that the code never reads
static s32 lbl_1_data_1C[0x29] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x00890000, 0x00300000, 0x00B40000, 0x00EA0000, 0x00E30000, 0x00140000, 0x00DD0000, 0x002A0000, 0x00C60000, 0x00AD0000, 0, 0, 0,
};
#define ESP_IDS ((s32 (*)[7])lbl_1_data_1C) // [player][7]
static u32 lbl_1_data_C0[0xA] = {
    0x8C0000, 0x8C0001, 0x8C0002, 0x8C000F, 0x8C004B, 0x870069, 0x8C0016, 0x8C004F, 0x8C001F, 0x8C0031,
};
static u8 lbl_1_data_E8[0xA] = { 0, 0, 0, 1, 0, 1, 0, 0, 0, 1 };
static u8 lbl_1_data_F2[0xA] = { 8, 8, 8, 0, 8, 8, 8, 8, 8, 8 };
static s32 lbl_1_data_FC[0xA] = { 0, 0, 0, 0, 0x1C, 0, 0, 0, 0, 0 };
static s32 lbl_1_data_124[4] = { 0, 0, 0, 0 };
static s16 lbl_1_data_134 = -1;
static s32 lbl_1_data_138[2] = { -1, 0x708 };
static s32 lbl_1_data_140 = -1;
static s32 lbl_1_data_144 = -1;
static s32 lbl_1_data_148 = 1;
static s32 lbl_1_data_14C[3] = { 0, 4, 3 };
static s32 lbl_1_data_158 = 1;
static M566SpawnPos lbl_1_data_15C[4] = {
    { -100.0f, 0.0f, -100.0f, 0.0f },
    { 100.0f, 0.0f, -100.0f, 0.0f },
    { -100.0f, 0.0f, 100.0f, 0.0f },
    { 100.0f, 0.0f, 100.0f, 0.0f },
};
static s32 lbl_1_data_19C[0x1D] = { 0 };
static char lbl_1_data_210[0xC] = "ske_head";
static s32 lbl_1_data_21C[5] = { 0, 0, 0, 0, 0 };
static s32 lbl_1_data_230[5] = { -1, -1, -1, -1, -1 };
static s32 lbl_1_data_244[5] = { 0, 0, 0, 0, 0 };
static f32 lbl_1_data_258 = -10000.0f;
static char lbl_1_data_25C[0xC] = "itemhook_c";

static f32 lbl_1_bss_0;
static s32 lbl_1_bss_8;
static s32 lbl_1_bss_C;
static s32 lbl_1_bss_10[0x1D];
static s16 lbl_1_bss_84[4];
static s32 lbl_1_bss_8C;
static s32 lbl_1_bss_90[2];
static s32 lbl_1_bss_98[5];
static s32 lbl_1_bss_AC;
static s32 lbl_1_bss_B0;
static s16 lbl_1_bss_B4;
static HUPROCESS *lbl_1_bss_B8;
static s32 lbl_1_bss_BC;
static OMOBJ *lbl_1_bss_C0;
static OMOBJ *lbl_1_bss_C4;
static OMOBJ *lbl_1_bss_C8[4];
static OMOBJ *lbl_1_bss_D8;
static OMOBJ *lbl_1_bss_DC;
static M566Snd lbl_1_bss_E0[0x29];
static M566Particle lbl_1_bss_600[0x80];
static M566Obstacle lbl_1_bss_1600[0xB];
static M566Item lbl_1_bss_1810[0x1D];

// NONMATCHING: regalloc/stack order
void fn_1_A0(void)
{
    Vec eye;
    Vec target;
    Vec up;
    float rotX;
    float rotY;

    CenterM[1].y += 20.0 * (0.0078125 * (HuPadTrigL[0] - HuPadTrigR[0]));
    CZoomM[1] += 25.0 * (((HuPadBtn[0] & 0x400) != 0) - ((HuPadBtn[0] & 0x800) != 0));
    CRotM[1].y += HuPadSubStkX[0] * 0.03125;
    CRotM[1].x += HuPadSubStkY[0] / -32.0;
    rotX = CRotM[1].x;
    rotY = CRotM[1].y;
    up.z = CRotM[1].z;
    eye.x = CenterM[1].x + CZoomM[1] * (HuSin(rotY) * HuCos(rotX));
    eye.y = CenterM[1].y + CZoomM[1] * -HuSin(rotX);
    eye.z = CenterM[1].z + CZoomM[1] * (HuCos(rotY) * HuCos(rotX));
    target.x = CenterM[1].x;
    target.y = CenterM[1].y;
    target.z = CenterM[1].z;
    up.x = HuSin(rotY) * HuSin(rotX);
    up.y = HuCos(rotX);
    up.z = HuCos(rotY) * HuSin(rotX);
}

#pragma dont_inline on
void fn_1_518(s32 seNo, float x, float z)
{
    s16 vol;
    s32 vol3;
    s32 vol2;

    HuAudFXPanning(seNo, (s32)(0.5 + (64.0f + 63.0f * (0.25f * (x / 650.0f)))));
    vol = (s16)(0.5 + (104.0f + 23.0f * (1.0f + (z / 550.0f))));
    if (vol < 0x68) {
        vol3 = 0x68;
    } else {
        if (vol > 0x7F) {
            vol2 = 0x7F;
        } else {
            vol2 = vol;
        }
        vol3 = vol2;
    }
    vol = vol3;
    HuAudFXVolSet(seNo, vol);
}
#pragma dont_inline reset

/*@@BIG@@*/

// NONMATCHING: stack layout (frame 0x460 vs 0x4D0), regalloc
void fn_1_668(OMOBJ *obj)
{
    M566Player *player;
    M566Player *players[4];
    f32 stickX;
    f32 stickY;
    f32 btn;
    s16 anim;
    s32 i;
    s32 j;
    s32 adj;
    s32 kind;
    s32 flag;
    s32 count;
    f32 len;
    Mtx rotM;
    Mtx objM;

    player = obj->data;
    stickX = 0.0f;
    stickY = 0.0f;
    btn = 0.0f;
    anim = -1;
    if (player->unk0 == 0) {
        for (i = 0; i < 0x1D; i++) {
            lbl_1_bss_10[i] = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    player->unk48 = 0.0f;
    player->unk40 = 0.0f;
    adj = (obj->rot.y > 180.0f) ? -360 : ((obj->rot.y < -180.0f) ? 360 : 0);
    obj->rot.y = obj->rot.y + (f32)adj;
    if (player->unk24 == 2) {
        if (lbl_1_bss_BC < 0x3EB) {
            if (lbl_1_bss_BC == 0x3E8) {
                if (lbl_1_bss_0 >= 43.0f) {
                    if (lbl_1_bss_0 <= 53.0f) {
                        s32 tblX[4] = { 20, -20, 20, -20 };
                        s32 tblY[4] = { -20, -20, 20, 20 };
                        stickX = (tblX[player->unk0] / 20) * 10;
                        stickY = (tblY[player->unk0] / 20) * 10;
                    }
                }
            }
            if (lbl_1_bss_BC == 0x3E9 && player->unk0 == 0 && lbl_1_bss_0 == 168.0f) {
                btn = 1.0f;
            }
            if (lbl_1_bss_BC == 0x3EA) {
                s32 headTbl[10] = { 1, 1, 0, 0, 0, 0, 0, 1, 1, 1 };
                f64 headAng;
                if (lbl_1_bss_0 < 110.0f) {
                    headAng = HuAtan(lbl_1_bss_1600[lbl_1_bss_1810[0].unk4].unk14 - 50.0f, -lbl_1_bss_C8[0]->trans.x);
                } else {
                    headAng = 0.9f * player->unk58;
                }
                player->unk58 = headAng;
                player->unk58 = (player->unk58 < 0.0f) ? 0.0f : ((player->unk58 > 60.0f) ? 60.0f : player->unk58);
                if (headTbl[player->unk8] != 0) {
                    headAng = 180.0f - (45.0f * (player->unk58 / 60.0f));
                } else {
                    headAng = 90.0 - ((45.0f * (player->unk58 / 60.0f)) * ((player->unk8 != 2) ? 1.0 : 0.35));
                }
                Hu3DMotionForceSet(obj->mdlId[0], lbl_1_data_210, 0x200, headAng);
            }
            if (lbl_1_bss_BC == 0x3EB && player->unk58 != 0.0f) {
                player->unk58 = 0.0f;
                Hu3DMotionNoMotReset(obj->mdlId[0], lbl_1_data_210, 0x200);
            }
        } else if (lbl_1_bss_BC < 0x3EC) {
            // ORIGINAL BUG: when player->unk10 == -1 and pad 0 holds the 0x200 button, HuPadStkX[-1] is read
            if (player->unk10 != -1 || (HuPadBtn[0] & 0x200) != 0) {
#ifdef TARGET_PC
                if (player->unk10 < 0) {
                    stickX = stickY = 0;
                    btn = 0;
                } else
#endif
                {
                stickX = HuPadStkX[player->unk10];
                stickY = HuPadStkY[player->unk10];
                btn = HuPadBtnDown[player->unk10] & 0x100;
                }
            } else {
                switch (player->unk60) {
                    case 0: {
                        s32 waitTbl[8] = { 45, 30, 15, 5, 30, 30, 10, 5 };
                        f32 bestScore;
                        f32 score;
                        f32 dist;
                        count = 0;
                        for (i = 0; i < 0x1D; i++) {
                            count += player->unk70[i] == 0;
                        }
                        if (count == 0) {
                            for (i = 0; i < 0x1D; i++) {
                                player->unk70[i] = (player->unk70[i] == 2) ? 0 : player->unk70[i];
                            }
                        }
                        player->unk64++;
                        if (player->unk68 == 0) {
                            player->unk68 = (f32)waitTbl[player->unk14] + ((f32)waitTbl[player->unk14 + 4] * ((f32)rand8() / 255.0f));
                        }
                        if (player->unk64 >= player->unk68) {
                            bestScore = 1048576.0f;
                            player->unk6C = -1;
                            for (i = 0; i < 0x1D; i++) {
                                if (player->unk70[i] == 0 && lbl_1_bss_1810[i].unk0 != 0 && lbl_1_bss_1810[i].unk14 == 0) {
                                    dist = sqrtf(((lbl_1_bss_1810[i].unk28 - obj->trans.x) * (lbl_1_bss_1810[i].unk28 - obj->trans.x))
                                                 + ((lbl_1_bss_1810[i].unk30 - obj->trans.z) * (lbl_1_bss_1810[i].unk30 - obj->trans.z)));
                                    score = (10.0f * ((f32)rand8() * 0.00390625f)) + dist;
                                    if (bestScore > score) {
                                        player->unk6C = i;
                                        bestScore = score;
                                    }
                                }
                            }
                            if (player->unk6C != -1) {
                                player->unk60 = 1;
                                player->unk64 = 0;
                                player->unkF8 = 10000.0f;
                                player->unkFC = 0;
                                player->unk100 = 0x46;
                                player->unk104 = 0;
                            }
                        }
                        break;
                    }
                    case 1: {
                        f32 dx;
                        f32 dz;
                        f32 angTarget;
                        f32 angBlock;
                        f32 angItem;
                        s32 sat;
                        s32 step;
                        s32 step2;
                        s32 near0;
                        f64 absDiff;

                        dx = lbl_1_bss_1810[player->unk6C].unk28 - obj->trans.x;
                        dz = lbl_1_bss_1810[player->unk6C].unk30 - obj->trans.z;
                        if (player->unkE4 != -1 && player->unk100 >= 0x14) {
                            angTarget = HuAtan(dx, dz);
                            angBlock = HuAtan(player->unkE8 - obj->trans.x, player->unkEC - obj->trans.z);
                            adj = ((angBlock - angTarget) <= -180.0f) ? 360 : (((angBlock - angTarget) > 180.0f) ? -360 : 0);
                            angBlock += (f32)adj;
                            sat = 1;
                            if (!(player->unkF0 >= 90.0f)) {
                                if (!(player->unkF0 <= -90.0f)) {
                                    sat = 0;
                                }
                            }
                            step = sat ? 0 : (((angBlock - angTarget) < 0.0f) ? 4 : -4);
                            player->unkF0 = player->unkF0 + (f32)step;
                            if (player->unk104 == 0) {
                                player->unk104 = (step < 0) ? -1 : ((step > 0) ? 1 : 0);
                            } else if (step * player->unk104 < 0) {
                                player->unk100 = player->unk100 - 0x14;
                                player->unk104 = (step < 0) ? -1 : ((step > 0) ? 1 : 0);
                            }
                        } else {
                            near0 = 0;
                            if (player->unkF0 < 6.0f && player->unkF0 > -6.0f) {
                                near0 = 1;
                            }
                            step2 = near0 ? 0 : ((player->unkF0 < 0.0f) ? 6 : -6);
                            player->unkF0 = player->unkF0 + (f32)step2;
                        }
                        if (((player->unkF8 * player->unkF8) - 100.0f) > ((dx * dx) + (dz * dz))) {
                            player->unkF8 = sqrtf((dx * dx) + (dz * dz));
                            player->unkFC = 0;
                        }
                        player->unkFC = player->unkFC + 1;
                        player->unk64 = player->unk64 + 1;
                        player->unk100 = player->unk100 + ((player->unk100 < 0x46) ? 1 : 0);
                        player->unkE4 = -1;
                        {
                            Vec dir = { 0.0f, 0.0f, 0.0f };
                            dir.x = dx / 0.25;
                            dir.z = -(-dz / 0.25);
                            PSMTXRotRad(rotM, 'y', 0.017453292f * player->unkF0);
                            PSMTXMultVec(rotM, &dir, &dir);
                            stickX = dir.x;
                            stickY = -dir.z;
                        }
                        if (lbl_1_bss_1810[player->unk6C].unk0 == 0 || lbl_1_bss_1810[player->unk6C].unk14 != 0) {
                            player->unk60 = 0;
                            player->unk64 = 0;
                            player->unk68 = 0;
                        } else if (player->unkF4 == player->unk6C) {
                            angItem = HuAtan(lbl_1_bss_1810[player->unk6C].unk28 - obj->trans.x, lbl_1_bss_1810[player->unk6C].unk30 - obj->trans.z);
                            // ORIGINAL BUG: wrap-around adds +360 in both branches
                            adj = ((angItem - obj->rot.y) <= -180.0f) ? 360 : (((angItem - obj->rot.y) > 180.0f) ? 360 : 0);
                            angItem += (f32)adj;
                            absDiff = fabs((f64)(angItem - obj->rot.y));
                            if (absDiff <= 45.0) {
                                player->unk60 = 2;
                                player->unk64 = 0;
                                player->unk68 = 0;
                            }
                        } else if (player->unkFC > (player->unk0 * 5) + 0x5A) {
                            player->unk70[player->unk6C] = 2;
                            player->unk60 = 0;
                            player->unk64 = 0;
                            player->unk68 = 1;
                        }
                        break;
                    }
                    case 2: {
                        s32 pressTbl[8] = { 120, 90, 60, 45, 60, 60, 60, 30 };
                        s32 missTbl[4] = { 50, 65, 80, 90 };
                        player->unk64++;
                        if (player->unk68 == 0) {
                            player->unk68 = (f32)pressTbl[player->unk14] + ((f32)pressTbl[player->unk14 + 4] * ((f32)rand8() / 255.0f));
                        }
                        if (player->unk64 >= player->unk68) {
                            player->unk60 = 0;
                            player->unk64 = 0;
                            player->unk68 = 0;
                            if (lbl_1_bss_1810[player->unkF4].unk0 == 1) {
                                btn = 1.0f;
                            }
                            if ((f32)rand8() < ((256.0f * (f32)missTbl[player->unk14]) / 100.0f)) {
                                btn = btn;
                            } else {
                                btn = !(btn != 0.0f);
                            }
                            player->unk70[player->unk6C] = 1;
                        } else if (player->unkF4 != player->unk6C) {
                            player->unk60 = 1;
                            player->unk64 = 0;
                        }
                        break;
                    }
                }
            }
        }
        {
        f32 mx = 0.25 * stickX;
        f32 mz = 0.25 * -stickY;
        Vec mv = { 0.0f, 0.0f, 0.0f };

        mv.x = mx;
        mv.z = mz;
        PSMTXRotRad(rotM, 'y', 0.017453292f * CRotM[1].y);
        PSMTXMultVec(rotM, &mv, &mv);
        mx = mv.x;
        mz = mv.z;
        len = sqrtf((mx * mx) + (mz * mz));
        if (len >= 0.5f) {
            if (len < 10.0f) {
                player->unk40 = mx;
                player->unk48 = player->unk48 + mz;
            } else {
                mx = mx / len;
                mz = mz / len;
                len = 10.0f;
                player->unk40 = mx * len;
                player->unk48 = mz * len;
            }
            player->unk3C = len;
            if (player->unk24 == 2) {
                obj->rot.y = HuAtan(player->unk40, player->unk48);
            }
            if (player->unk24 == 2) {
                if (player->unk3C >= 8.0f) {
                    anim = 2;
                } else {
                    anim = 1;
                }
            }
        } else if (player->unk24 == 2) {
            anim = 0;
        }
        }
    } else if (player->unk24 == 3) {
        // item = lbl_1_bss_1810[player->unk4C] (re-indexed at each use in the original)
        player->unk50 = 0;
        if (player->unk28 < 10) {
            f32 dist;
            f32 t;
            f32 ang;
            dist = sqrtf(((lbl_1_bss_1810[player->unk4C].unk28 - obj->trans.x) * (lbl_1_bss_1810[player->unk4C].unk28 - obj->trans.x)) + ((lbl_1_bss_1810[player->unk4C].unk30 - obj->trans.z) * (lbl_1_bss_1810[player->unk4C].unk30 - obj->trans.z)));
            t = (f32)player->unk28 / 9.0f;
            ang = HuAtan(lbl_1_bss_1810[player->unk4C].unk28 - obj->trans.x, lbl_1_bss_1810[player->unk4C].unk30 - obj->trans.z);
            adj = ((ang - obj->rot.y) < -180.0f) ? 360 : (((ang - obj->rot.y) > 180.0f) ? -360 : 0);
            ang = ang + (f32)adj;
            obj->rot.y = (obj->rot.y * (1.0f - t)) + (ang * t);
            dist = (dist == 0.0f) ? 0.000001f : dist;
            obj->trans.x = (obj->trans.x * (1.0f - t)) + (t * (lbl_1_bss_1810[player->unk4C].unk28 - (75.0f * ((lbl_1_bss_1810[player->unk4C].unk28 - obj->trans.x) / dist))));
            obj->trans.z = (obj->trans.z * (1.0f - t)) + (t * (lbl_1_bss_1810[player->unk4C].unk30 - (75.0f * ((lbl_1_bss_1810[player->unk4C].unk30 - obj->trans.z) / dist))));
            lbl_1_bss_1810[player->unk4C].unk14 = 4;
            lbl_1_data_19C[player->unk4C] = 0;
        } else if (player->unk28 == 10) {
            char *hook;
            if (lbl_1_bss_E0[1].cnt < 3) {
                lbl_1_bss_E0[1].x[lbl_1_bss_E0[1].cnt] = lbl_1_bss_1810[player->unk4C].unk28;
                lbl_1_bss_E0[1].z[lbl_1_bss_E0[1].cnt] = lbl_1_bss_1810[player->unk4C].unk30;
                lbl_1_bss_E0[1].cnt++;
            }
            switch (lbl_1_bss_1810[player->unk4C].unk0) {
                case 1:
                    lbl_1_bss_1810[player->unk4C].unk14 = 1;
                    break;
                case 2:
                    lbl_1_bss_1810[player->unk4C].unk14 = 2;
                    break;
                case 3:
                    lbl_1_bss_1810[player->unk4C].unk14 = 3;
                    break;
            }
            lbl_1_bss_1810[player->unk4C].unk18 = 0;
            lbl_1_bss_1810[player->unk4C].unk1C = player->unk0;
            hook = CharModelItemHookGet(obj->mdlId[0], 4, 0);
            Hu3DModelHookSet(obj->mdlId[0], hook, lbl_1_bss_C4->mdlId[player->unk4C + 0x1D]);
            Hu3DModelPosSet(lbl_1_bss_C4->mdlId[player->unk4C + 0x1D], 0.0f, 0.0f, 0.0f);
            if (lbl_1_bss_1810[player->unk4C].unk0 == 2) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_data_124[i] == 0) {
                        break;
                    }
                }
                if (i < 4) {
                    lbl_1_bss_1810[player->unk4C].unkC = i;
                    lbl_1_data_124[i] = 1;
                } else {
                    lbl_1_bss_1810[player->unk4C].unkC = -1;
                }
            }
        } else {
            s32 lim = (lbl_1_bss_1810[player->unk4C].unk0 != 2) ? 0x14 : 0x28;
            if (player->unk28 == lim) {
                if (lbl_1_bss_1810[player->unk4C].unk0 != 3) {
                    s32 spawned = 0;
                    HU3DMODEL *itemMdl = &Hu3DData[lbl_1_bss_C4->mdlId[player->unk4C + 0x1D]];
                    Vec off = { 0.0f, 30.0f, 0.0f };
                    Vec pos;
                    char *hook = CharModelItemHookGet(obj->mdlId[0], 4, 0);
                    Hu3DModelObjMtxGet(obj->mdlId[0], hook, objM);
                    PSMTXMultVec(objM, &off, &pos);
                    for (i = 0; i < 0x80; i++) {
                        if (lbl_1_bss_600[i].unk0 > 0) {
                            continue;
                        }
                        lbl_1_bss_600[i].unk0 = 1;
                        lbl_1_bss_600[i].unk4 = 0x80;
                        lbl_1_bss_600[i].unk8 = pos.x;
                        lbl_1_bss_600[i].unkC = pos.y;
                        lbl_1_bss_600[i].unk10 = pos.z;
                        lbl_1_bss_600[i].unk14 = 12.0f * ((2.0f * ((f32)rand8() / 255.0f)) - 1.0f);
                        lbl_1_bss_600[i].unk18 = 12.0f * ((2.0f * ((f32)rand8() / 255.0f)) - 1.0f);
                        lbl_1_bss_600[i].unk1C = 12.0f * ((2.0f * ((f32)rand8() / 255.0f)) - 1.0f);
                        spawned++;
                        if (spawned >= 0x20) {
                            break;
                        }
                    }
                    Hu3DModelAttrSet(lbl_1_bss_C4->mdlId[player->unk4C + 0x1D], 1);
                } else {
                    Vec trans;
                    char *hook = CharModelItemHookGet(obj->mdlId[0], 4, 0);
                    Hu3DModelObjMtxGet(obj->mdlId[0], hook, objM);
                    C_QUATMtx(&lbl_1_bss_1810[player->unk4C].unk4C, objM);
                    PSQUATInverse(&lbl_1_bss_1810[player->unk4C].unk4C, &lbl_1_bss_1810[player->unk4C].unk4C);
                    Hu3DMtxTransGet(objM, &trans);
                    lbl_1_bss_1810[player->unk4C].unk34 = trans.x;
                    lbl_1_bss_1810[player->unk4C].unk38 = trans.y;
                    lbl_1_bss_1810[player->unk4C].unk3C = trans.z;
                    Hu3DModelHookReset(obj->mdlId[0]);
                    Hu3DModelPosSet(lbl_1_bss_C4->mdlId[player->unk4C + 0x1D], lbl_1_bss_1810[player->unk4C].unk34, lbl_1_bss_1810[player->unk4C].unk38, lbl_1_bss_1810[player->unk4C].unk3C);
                    PSMTXQuat(objM, &lbl_1_bss_1810[player->unk4C].unk4C);
                    Hu3DMtxRotGet(objM, &trans);
                    Hu3DModelRotSet(lbl_1_bss_C4->mdlId[player->unk4C + 0x1D], trans.x, trans.y, trans.z);
                }
            }
        }
        anim = 5;
        switch (lbl_1_bss_1810[player->unk4C].unk0) {
            case 1:
                if (player->unk28 >= 0x14) {
                    anim = 0;
                }
                if (player->unk28 >= ((lbl_1_bss_BC == 0x3EA) ? 0xA : 0x3C) + 0x14) {
                    if (lbl_1_bss_BC == 0x3EB) {
                        if (player->unk18 < 4) {
                            player->unk2C[player->unk18] = 0x1E;
                        }
                        if (player->unk18 + lbl_1_bss_1810[player->unk4C].unk10 < 4) {
                            player->unk2C[player->unk18 + lbl_1_bss_1810[player->unk4C].unk10] = 0x1E;
                        }
                        player->unk18 = lbl_1_bss_1810[player->unk4C].unk10 + player->unk18 + 1;
                    }
                    player->unk24 = 2;
                    player->unk28 = 0;
                }
                break;
            case 2:
            case 3:
                if (player->unk28 >= ((lbl_1_bss_1810[player->unk4C].unk0 == 3) ? 0x14 : 0x28)) {
                    player->unk24 = 4;
                    player->unk28 = 0;
                    if (lbl_1_bss_1810[player->unk4C].unk0 == 2) {
                        omVibrate(player->unk4, 0xC, 0xC, 0);
                    }
                }
                break;
        }
    } else if (player->unk24 == 4) {
        // item = lbl_1_bss_1810[player->unk4C] (re-indexed at each use in the original)
        if (lbl_1_bss_1810[player->unk4C].unk0 == 3) {
            anim = (player->unk28 <= 0x36) ? 4 : ((player->unk28 <= 0x72) ? 6 : 0);
            if (player->unk28 == 3) {
                fn_1_518(CharFXPlay(player->unkC, 0x1F9), obj->trans.x, obj->trans.z);
            }
            if (player->unk28 >= 0x78) {
                player->unk24 = 2;
            }
            if (player->unk28 < 0x3C && player->unk28 % 30 == 1) {
                omVibrate(player->unk4, 0xC, 0xC, 0);
            }
        } else {
            if (player->unk28 == 0x28) {
                Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
            }
            anim = (player->unk28 <= 0x27) ? 3 : 6;
            if (player->unk28 == 1) {
                f32 ang;
                f32 ang2;
                f32 absAng;
                ang = HuAtan(lbl_1_bss_1810[player->unk4C].unk28 - obj->trans.x, lbl_1_bss_1810[player->unk4C].unk30 - obj->trans.z);
                ang2 = ((ang <= -180.0f) ? (360.0f + ang) : ((ang > 180.0f) ? (ang - 360.0f) : ang));
                absAng = fabs(ang2);
                obj->rot.y = ang;
                omVibrate(player->unk4, 0xC, 0xC, 0);
                fn_1_518(CharFXPlay(player->unkC, 0x202), obj->trans.x, obj->trans.z);
            }
            if (player->unk28 >= 0x69) {
                player->unk24 = 2;
            }
            if (player->unk28 <= 0x2D) {
                player->unk40 = (100.0 * -HuSin(obj->rot.y)) / 45.0;
                player->unk48 = (100.0 * -HuCos(obj->rot.y)) / 45.0;
            }
        }
    }
    player->unk28 = player->unk28 + 1;
    obj->trans.x += player->unk40;
    obj->trans.z += player->unk48;
    if (lbl_1_bss_BC < 0x3ED) {
        f32 ox;
        f32 oz;
        f32 d;
        s32 radius;
        for (i = 0; i < 4; i++) {
            ox = lbl_1_bss_C8[i]->trans.x - obj->trans.x;
            oz = lbl_1_bss_C8[i]->trans.z - obj->trans.z;
            if (i != player->unk0) {
                if (ox == 0.0f && oz == 0.0f) {
                    oz = -1.0f;
                }
                d = sqrtf((ox * ox) + (oz * oz));
                if (d < 100.0f) {
                    obj->trans.x = lbl_1_bss_C8[i]->trans.x - (ox * (100.0f / d));
                    obj->trans.z = lbl_1_bss_C8[i]->trans.z - (oz * (100.0f / d));
                    if (player->unk10 == -1 && player->unk60 == 1) {
                        player->unkE4 = i;
                        player->unkE8 = lbl_1_bss_C8[i]->trans.x;
                        player->unkEC = lbl_1_bss_C8[i]->trans.z;
                    }
                }
            }
        }
        radius = (player->unk24 != 3) ? 90.0f : 74.0f;
        for (i = 0; i < 0x1D; i++) {
            ox = lbl_1_bss_1810[i].unk28 - obj->trans.x;
            oz = lbl_1_bss_1810[i].unk30 - obj->trans.z;
            if (lbl_1_bss_1810[i].unk0 != 0
                && (player->unk0 != lbl_1_bss_1810[i].unk1C || (lbl_1_bss_1810[i].unk14 != 2 && lbl_1_bss_1810[i].unk14 != 1))) {
                if (ox == 0.0f && oz == 0.0f) {
                    oz = -1.0f;
                }
                d = sqrtf((ox * ox) + (oz * oz));
                if (d < (f32)radius) {
                    ox = ox * ((f32)radius / d);
                    obj->trans.x = lbl_1_bss_1810[i].unk28 - ox;
                    obj->trans.z = lbl_1_bss_1810[i].unk30 - (oz * ((f32)radius / d));
                    if (player->unk10 == -1 && player->unk60 == 1) {
                        player->unkE4 = i + 4;
                        player->unkE8 = lbl_1_bss_1810[i].unk28;
                        player->unkEC = lbl_1_bss_1810[i].unk30;
                    }
                }
            }
        }
        d = sqrtf((obj->trans.x * obj->trans.x) + (obj->trans.z * obj->trans.z));
        if (d > 650.0f) {
            obj->trans.x *= 650.0f / d;
            obj->trans.z *= 650.0f / d;
        }
    }
    player->unkF4 = 0;
    Hu3DModelAttrSet(lbl_1_bss_C4->mdlId[player->unk0 + 9], 1);
    if (lbl_1_bss_BC >= 0x3E8 && player->unk24 <= 2) {
        s32 bestIdx = -1;
        f32 bestDist = 10000.0f;
        for (i = 0; i < 0x1D; i++) {
            if (lbl_1_bss_1810[i].unk0 != 0 && lbl_1_bss_1810[i].unk14 == 0) {
                f32 d = sqrtf(((lbl_1_bss_1810[i].unk28 - obj->trans.x) * (lbl_1_bss_1810[i].unk28 - obj->trans.x))
                              + ((lbl_1_bss_1810[i].unk30 - obj->trans.z) * (lbl_1_bss_1810[i].unk30 - obj->trans.z)));
                if (!(d > 120.0f)) {
                    f32 rel = HuAtan(lbl_1_bss_1810[i].unk28 - obj->trans.x, lbl_1_bss_1810[i].unk30 - obj->trans.z) - obj->rot.y;
                    adj = (rel <= -180.0f) ? 360 : ((rel > 180.0f) ? -360 : 0);
                    rel = rel + (f32)adj;
                    if (!(fabs(rel) > 100.0) && bestDist > d) {
                        bestIdx = i;
                        bestDist = d;
                    }
                }
            }
        }
        player->unk50 = (player->unk4C != bestIdx) ? 0 : player->unk50;
        player->unk4C = bestIdx;
        if (player->unk4C != -1) {
            s32 pulse = 0;
            s32 timer = player->unk50;
            s32 seq[8] = { 0, 3, 4, 3, 0, 1, 2, 1 };
            // sel = lbl_1_bss_1810[player->unk4C] (re-indexed at each use in the original)
            if (lbl_1_bss_1810[player->unk4C].unk0 != 0) {
                player->unkF4 = player->unk4C;
            }
            switch ((lbl_1_bss_1810[player->unk4C].unk0 == 1) ? lbl_1_data_14C[0] : ((lbl_1_bss_1810[player->unk4C].unk0 == 2) ? lbl_1_data_14C[1] : lbl_1_data_14C[2])) {
                case 0:
                    if (timer % 90 < 0x3C && timer % 12 < 6) {
                        pulse = 1;
                    }
                    break;
                case 1:
                    if (((timer % 90 < 0x1B || (timer % 90 >= 0x21 && timer % 90 < 0x3C)) && (timer % 2 == 0)) || timer % 90 < 3) {
                        pulse = 1;
                    }
                    break;
                case 2:
                    if ((timer % 90 < 0x28 && (timer % 90) % 20 < 0xA)
                        || (timer % 90 >= 0x28 && timer % 90 < 0x50 && (timer % 2 == 0))) {
                        pulse = 1;
                    }
                    break;
                case 3:
                    if (timer % 30 < 0x14) {
                        pulse = 1;
                    }
                    break;
                case 4:
                    if (timer % 30 < 6) {
                        pulse = 1;
                    }
                    break;
            }
            if (lbl_1_data_158 != 0) {
                if (pulse != 0) {
                    omVibrate(player->unk4, 1, 1, 0);
                }
            } else {
                player->unk54 = (pulse != 0) ? (player->unk54 + 1) : 0;
            }
            player->unk50 = player->unk50 + 1;
            lbl_1_bss_1810[player->unk4C].unk20 += (lbl_1_bss_1810[player->unk4C].unk20 == 0) ? 8 : 0;
            lbl_1_bss_1810[player->unk4C].unk24 = 1;
            Hu3DModelAttrReset(lbl_1_bss_C4->mdlId[player->unk0 + 9], 1);
            Hu3DModelPosSet(lbl_1_bss_C4->mdlId[player->unk0 + 9], lbl_1_bss_1810[player->unk4C].unk28, lbl_1_bss_1810[player->unk4C].unk2C, lbl_1_bss_1810[player->unk4C].unk30);
            if (btn != 0.0f && lbl_1_bss_1810[player->unk4C].unk14 == 0 && lbl_1_bss_1810[player->unk4C].unk0 != 0 && lbl_1_data_19C[player->unk4C] == 0) {
                lbl_1_data_19C[player->unk4C] = 1;
                player->unk24 = 3;
                player->unk28 = 0;
                if (lbl_1_bss_1810[player->unk4C].unk0 == 1) {
                    count = 0;
                    for (i = 0; i < 0x1D; i++) {
                        if (i != player->unk4C) {
                            flag = 0;
                            if (lbl_1_bss_1810[i].unk14 == 0 && lbl_1_bss_1810[i].unk0 == 1) {
                                flag = 1;
                            }
                            count += flag;
                        }
                    }
                    if (count == 5) {
                        do {
                            do {
                                j = rand8() % 29;
                            } while (lbl_1_bss_1810[j].unk0 != 1 || lbl_1_bss_1810[j].unk14 != 0);
                        } while (j == player->unk4C);
                        // ORIGINAL BUG: the random pick j is unused; the first free item from index 1 is marked instead
                        for (j = 1;; j++) {
                            if (lbl_1_bss_1810[j].unk0 != 1) {
                                continue;
                            }
                            if (lbl_1_bss_1810[j].unk14 != 0) {
                                continue;
                            }
                            if (j == player->unk4C) {
                                continue;
                            }
                            break;
                        }
                        lbl_1_bss_1810[j].unk10 = 1;
                    }
                }
            }
        } else {
            player->unk54 = 0;
        }
    } else {
        player->unk50 = player->unk54 = 0;
    }
    if (player->unk24 == 5) {
        anim = 0;
    } else if (player->unk24 == 6) {
        anim = 9;
        obj->rot.y *= 0.8f;
        if (player->unk28 == 0x19) {
            for (i = 0; i < 0xB; i++) {
                if (player->unk0 == lbl_1_bss_1600[i].unk8 && lbl_1_bss_1600[i].unk0 == 4) {
                    lbl_1_bss_1600[i].unk0 = 6;
                    lbl_1_bss_1600[i].unk4 = 0;
                }
            }
        }
    } else if (player->unk24 == 7) {
        s32 cnt;
        s32 k;
        anim = 0;
        obj->rot.y *= 0.8f;
        if (player->unk28 == 0x19) {
            cnt = 0;
            k = 0;
            for (i = 0; i < 0xB; i++) {
                if (player->unk0 == lbl_1_bss_1600[i].unk8 && lbl_1_bss_1600[i].unk0 == 4) {
                    lbl_1_bss_1600[i].unk0 = 5;
                    lbl_1_bss_1600[i].unk4 = 0;
                    cnt++;
                }
            }
            for (i = 0; i < 0xB; i++) {
                if (player->unk0 == lbl_1_bss_1600[i].unk8 && lbl_1_bss_1600[i].unk0 == 5) {
                    lbl_1_bss_1600[i].unk1C = 70.0 * HuSin(((180.0f / (f32)cnt) * 0.5f) + (90.0f + ((180.0f / (f32)cnt) * (f32)k)));
                    lbl_1_bss_1600[i].unk24 = (70.0 * HuCos(((180.0f / (f32)cnt) * 0.5f) + (90.0f + ((180.0f / (f32)cnt) * (f32)k)))) - 35.0;
                    lbl_1_bss_1600[i].unk20 = CharModelHeightGet(player->unkC) - 20.0f;
                    k++;
                }
            }
        }
        if (player->unk28 == 0xB5) {
            Hu3DMotionOverlaySet(obj->mdlId[0], obj->mtnId[8]);
            Hu3DMotionOverlayTimeSet(obj->mdlId[0], 0.0f);
            Hu3DModelAttrReset(obj->mdlId[0], 0x40000400);
        }
        if (player->unk28 >= 0xB5) {
            s32 deathTbl[10] = { 1, 1, 0, 0, 0, 0, 0, 1, 1, 1 };
            s32 frame;
            anim = 7;
            obj->rot.y *= 0.8f;
            if (Hu3DMotionOverlayTimeGet(obj->mdlId[0]) >= 73.9) {
                Hu3DMotionOverlayTimeSet(obj->mdlId[0], 35.0f);
                Hu3DModelAttrReset(obj->mdlId[0], 0x40000400);
            }
            if (deathTbl[player->unk8] != 0) {
                frame = 0xB4 - ((player->unk8 != 9) * 0x2D);
            } else {
                s32 sub = 0;
                if (player->unk8 != 2 && player->unk8 != 5) {
                    sub = 1;
                }
                frame = 0x5A - (sub * 0x2D);
            }
            Hu3DMotionForceSet(obj->mdlId[0], lbl_1_data_210, 0x200, frame);
        }
        obj->trans.y += (180.0f * (0.866f * ((player->unk28 < 0xAF) ? 0.0f : ((player->unk28 < 0xCD) ? 6.0f * ((f32)(player->unk28 - 0xAF) / 30.0f) * ((f32)player->unk18 / 3.0f) : 6.0f * ((f32)player->unk18 / 3.0f))))) / 210.0f;
        obj->trans.z += (180.0f * (0.5f * ((player->unk28 < 0xAF) ? 0.0f : ((player->unk28 < 0xCD) ? 6.0f * ((f32)(player->unk28 - 0xAF) / 30.0f) * ((f32)player->unk18 / 3.0f) : 6.0f * ((f32)player->unk18 / 3.0f))))) / 210.0f;
    }
    if (player->unk20 >= 0) {
        anim = player->unk20;
    }
    if (anim >= 0 && anim != player->unk1C) {
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[anim], lbl_1_data_FC[anim], lbl_1_data_F2[anim], (lbl_1_data_E8[anim] != 0) ? 0 : 0x40000001);
        player->unk1C = anim;
    }
    for (i = 0; i < 3; i++) {
        if (player->unk2C[i] > 0) {
            f32 t0 = 1.0 - ((f64)(player->unk2C[i] - 1) / 30.0);
            s32 sprNo = i + 3;
            f32 t1 = (0.5 * t0) + (0.5 * (1.0f - ((1.0f - t0) * (1.0f - t0))));
            f32 a = (t1 < 0.75) ? ((f64)t1 / 0.75) : 1.0;
            f32 alpha = a;
            f32 t2 = 1.0f - ((1.0f - t1) * (1.0f - t1));
            alpha = 1.0f - ((1.0f - a) * (1.0f - alpha));
            if (player->unk2C[i] == 0x1E) {
                espDispOn(ESP_IDS[player->unk0][sprNo]);
                espDispOff(ESP_IDS[player->unk0][i]);
            }
            espTPLvlSet(ESP_IDS[player->unk0][sprNo], alpha);
            espScaleSet(ESP_IDS[player->unk0][sprNo], 4.0f - (3.0f * t2), 4.0f - (3.0f * t2));
            player->unk2C[i]--;
        }
    }
}

// NONMATCHING: stack layout (frame 0x350 vs 0x2E0), local scoping/regalloc
// NONMATCHING: harmless leftovers only. The original keeps a spare 1.0f in a float register
// (two extra constant loads), and holds `near` / `step` on the stack. Logic is identical.
void fn_1_48F8(OMOBJ *obj)
{
    s32 beamCnt[4] = { 0, 0, 0, 0 };
    M566Player *players[4];
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 cnt;
    M566Obstacle *ob;
    Mtx objM;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    if (lbl_1_bss_BC == 0x3E8 && (lbl_1_bss_0 == 1.0f || lbl_1_bss_0 == 2.0f)) {
        for (i = 0; i < 8; i++) {
            if (lbl_1_bss_0 == 1.0f) {
                Hu3DModelAttrReset(obj->mdlId[i + 0x50], 1);
            } else {
                Hu3DModelAttrSet(obj->mdlId[i + 0x50], 1);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (lbl_1_data_230[i] == -1) {
            lbl_1_data_230[i] = (rand8() % 128) + 0x14;
        }
        if (lbl_1_data_21C[i] == 0) {
            lbl_1_data_230[i]--;
            if (lbl_1_data_230[i] == 0) {
                lbl_1_data_21C[i] = 1;
                lbl_1_data_230[i] = ((rand8() % 4) + 1) * 0x10;
                if (lbl_1_bss_1810[lbl_1_data_244[i]].unk20 <= lbl_1_data_230[i]) {
                    lbl_1_bss_1810[lbl_1_data_244[i]].unk20 = lbl_1_data_230[i] + (lbl_1_bss_1810[lbl_1_data_244[i]].unk20 % 8);
                    lbl_1_bss_1810[lbl_1_data_244[i]].unk24 = 0;
                }
                while (1) {
                    lbl_1_data_244[i] = (rand8() % 28) + 1;
                    for (j = 0; j < 5; j++) {
                        if (i != j && lbl_1_data_244[i] == lbl_1_data_244[j]) {
                            break;
                        }
                    }
                    if (j == 5) {
                        break;
                    }
                }
            }
        } else if (lbl_1_data_21C[i] == 1) {
            lbl_1_data_230[i]--;
            if (lbl_1_bss_1810[lbl_1_data_244[i]].unk0 != 0) {
                k = (lbl_1_bss_1810[lbl_1_data_244[i]].unk14 == 0); // dead store in the original
            }
            if (lbl_1_data_230[i] == 0) {
                lbl_1_data_21C[i] = 0;
                lbl_1_data_230[i] = (rand8() % 128) + 0x3C;
            }
        }
    }
    for (i = 0; i < 0x1D; i++) {
        s32 amp = (lbl_1_bss_1810[i].unk24 != 0) ? 6 : 4;
        Hu3DModelRotSet(obj->mdlId[i + 0x1D], 0.0f, 0.0f, amp * HuSin(-360.0f * (f32)(lbl_1_bss_1810[i].unk20 % 8) * 0.125f));
        lbl_1_bss_1810[i].unk20 -= lbl_1_bss_1810[i].unk20 > 0;
    }
    for (i = 0; i < 0x1D; i++) {
#define item (&lbl_1_bss_1810[i]) // original re-indexes the table per use
        switch (item->unk14) {
            case 1:
                if (item->unk18 == 0) {
                    for (j = 0; j < item->unk10 + 1; j++) {
                        s32 obNo = (j == 0) ? item->unk4 : 0xA;
                        f32 dx;
                        f32 dz;
                        f64 ang;
                        lbl_1_bss_1600[obNo].unk0 = 2;
                        lbl_1_bss_1600[obNo].unk4 = 0;
                        lbl_1_bss_1600[obNo].unk8 = item->unk1C;
                        lbl_1_bss_1600[obNo].unkC = j;
                        lbl_1_bss_1600[obNo].unk10 = item->unk28 + (f32)((item->unk10 != 0) ? (((j * 2) - 1) * 0xF) : 0);
                        lbl_1_bss_1600[obNo].unk14 = item->unk2C;
                        lbl_1_bss_1600[obNo].unk18 = item->unk30;
                        lbl_1_bss_1600[obNo].unk1C = lbl_1_bss_1600[obNo].unk24 = 0.0f;
                        lbl_1_bss_1600[obNo].unk20 = 100.0f + CharModelHeightGet(players[item->unk1C]->unkC);
                        dx = lbl_1_bss_1600[obNo].unk10 - lbl_1_bss_C8[lbl_1_bss_1600[obNo].unk8]->trans.x;
                        dz = lbl_1_bss_1600[obNo].unk18 - lbl_1_bss_C8[lbl_1_bss_1600[obNo].unk8]->trans.z;
                        if (i == 0) {
                            ang = 0.0;
                        } else {
                            ang = HuAtan(dx, dz);
                        }
                        lbl_1_bss_1600[obNo].unk28 = ang;
                        lbl_1_bss_1600[obNo].unk28 += (f32)((lbl_1_bss_1600[obNo].unk28 < -180.0f) ? 360 : ((lbl_1_bss_1600[obNo].unk28 > 180.0f) ? -360 : 0));
                        lbl_1_bss_1600[obNo].unk2C = sqrtf((dx * dx) + (dz * dz));
                        Hu3DModelPosSet(obj->mdlId[obNo + 0x3A], lbl_1_bss_1600[obNo].unk10, lbl_1_bss_1600[obNo].unk14, lbl_1_bss_1600[obNo].unk18);
                        Hu3DModelRotSet(obj->mdlId[obNo + 0x3A], 0.0f, 180.0f + lbl_1_bss_C8[item->unk1C]->rot.y, 0.0f);
                        Hu3DMotionTimeSet(obj->mdlId[obNo + 0x3A], 0.0f);
                        Hu3DModelAttrReset(obj->mdlId[obNo + 0x3A], 1);
                    }
                }
                if (item->unk18 == 6) {
                    k = (lbl_1_bss_BC < 0x3EA); // dead store in the original
                }
                if (item->unk18 == 0xC) {
                    cnt = 0;
                    for (k = 0; k < 0xB; k++) {
                        s32 f = 0;
                        if (lbl_1_bss_1600[k].unk8 == item->unk1C && lbl_1_bss_1600[k].unk0 >= 2) {
                            f = 1;
                        }
                        cnt += f;
                    }
                    idx = 0;
                    for (k = 0; k < 0xB; k++) {
                        if (lbl_1_bss_1600[k].unk8 == item->unk1C && lbl_1_bss_1600[k].unk0 != 0 && lbl_1_bss_1600[k].unk0 != 1) {
                            lbl_1_bss_1600[k].unk0 = (lbl_1_bss_BC == 0x3EA) ? 1 : 3;
                            lbl_1_bss_1600[k].unk4 = 0;
                            lbl_1_bss_1600[k].unk1C = (cnt > 1) * (30.0 * HuSin((f32)idx * (360.0f / (f32)cnt) + (f32)((cnt == 2) ? -0x5A : ((cnt == 4) ? -0x2D : 0))));
                            lbl_1_bss_1600[k].unk24 = (cnt > 1) * (30.0 * HuCos((f32)idx * (360.0f / (f32)cnt) + (f32)((cnt == 2) ? -0x5A : ((cnt == 4) ? -0x2D : 0))));
                            idx++;
                        }
                    }
                    if (lbl_1_bss_E0[7].cnt < 3) {
                        lbl_1_bss_E0[7].x[lbl_1_bss_E0[7].cnt] = item->unk28;
                        lbl_1_bss_E0[7].z[lbl_1_bss_E0[7].cnt] = item->unk30;
                        lbl_1_bss_E0[7].cnt++;
                    }
                    if (lbl_1_bss_BC <= 0x3EA) {
                        lbl_1_data_144 = HuAudFXPlay(0x8E1);
                    } else if (lbl_1_bss_E0[item->unk4 + 9].cnt < 3) {
                        lbl_1_bss_E0[item->unk4 + 9].x[lbl_1_bss_E0[item->unk4 + 9].cnt] = lbl_1_bss_1600[item->unk4].unk10;
                        lbl_1_bss_E0[item->unk4 + 9].z[lbl_1_bss_E0[item->unk4 + 9].cnt] = lbl_1_bss_1600[item->unk4].unk18;
                        lbl_1_bss_E0[item->unk4 + 9].cnt++;
                    }
                }
                if (item->unk18 >= 0xA && players[item->unk1C]->unk24 != 3) {
                    item->unk0 = 0;
                    item->unk14 = 0;
                    item->unk18 = 0;
                }
                break;
            case 2:
                if (item->unk18 == 0) {
                    Hu3DModelPosSet(obj->mdlId[item->unk4 + 0x45], item->unk28, item->unk2C, item->unk30);
                    Hu3DModelRotSet(obj->mdlId[item->unk4 + 0x45], 0.0f, 180.0f + lbl_1_bss_C8[item->unk1C]->rot.y, 0.0f);
                    Hu3DMotionTimeSet(obj->mdlId[item->unk4 + 0x45], 0.0f);
                    Hu3DModelAttrReset(obj->mdlId[item->unk4 + 0x45], 1);
                    if (item->unkC != -1) {
                        Hu3DModelHookReset(obj->mdlId[item->unkC + 0x58]);
                        Hu3DModelHookSet(obj->mdlId[item->unk4 + 0x45], lbl_1_data_25C, obj->mdlId[item->unkC + 0x58]);
                        Hu3DModelAttrReset(obj->mdlId[item->unkC + 0x58], 1);
                        Hu3DMotionTimeSet(obj->mdlId[item->unkC + 0x58], 0.0f);
                    }
                    if (lbl_1_bss_E0[8].cnt < 3) {
                        lbl_1_bss_E0[8].x[lbl_1_bss_E0[8].cnt] = item->unk28;
                        lbl_1_bss_E0[8].z[lbl_1_bss_E0[8].cnt] = item->unk30;
                        lbl_1_bss_E0[8].cnt++;
                    }
                }
                if (item->unk18 >= 0 && item->unk18 <= 3) {
                    f32 sc = 0.75 * (0.5 + (0.5 * ((f32)item->unk18 / 3.0f)));
                    Hu3DModelScaleSet(obj->mdlId[item->unk4 + 0x45], sc, sc, sc);
                    if (item->unkC != -1) {
                        Hu3DModelScaleSet(obj->mdlId[item->unk4 + 0x45], sc, sc, sc);
                    }
                }
                if (item->unk0 != 0 && item->unk18 >= 0x1E && players[item->unk1C]->unk24 != 3) {
                    item->unk0 = 0;
                    Hu3DModelAttrSet(obj->mdlId[item->unk4 + 0x45], 1);
                    if (item->unkC != -1) {
                        Hu3DModelAttrReset(obj->mdlId[item->unkC + 0x58], 1);
                        Hu3DModelAttrReset(obj->mdlId[item->unkC + 0x5C], 1);
                        Hu3DModelPosSet(obj->mdlId[item->unkC + 0x5C], item->unk28, item->unk2C, item->unk30);
                        Hu3DMotionTimeSet(obj->mdlId[item->unkC + 0x5C], 0.0f);
                    }
                    if (lbl_1_bss_E0[3].cnt < 3) {
                        lbl_1_bss_E0[3].x[lbl_1_bss_E0[3].cnt] = item->unk28;
                        lbl_1_bss_E0[3].z[lbl_1_bss_E0[3].cnt] = item->unk30;
                        lbl_1_bss_E0[3].cnt++;
                    }
                }
                if (item->unk18 >= 0x1E && item->unk18 <= 0x28) {
                    for (j = 0; j < 4; j++) {
                        f32 dx = item->unk28 - lbl_1_bss_C8[j]->trans.x;
                        f32 dz = item->unk30 - lbl_1_bss_C8[j]->trans.z;
                        if (((dx * dx) + (dz * dz)) <= 14400.0f && players[j]->unk24 == 2) {
                            f32 ang = HuAtan(dx, dz);
                            f32 ang2 = (ang <= -180.0f) ? (360.0f + ang) : ((ang > 180.0f) ? (ang - 360.0f) : ang);
                            f32 absAng = fabs(ang2);
                            lbl_1_bss_C8[j]->rot.y = ang;
                            players[j]->unk24 = 4;
                            players[j]->unk28 = 0;
                            players[j]->unk4C = i;
                        }
                    }
                }
                if (item->unk18 == 0x41) {
                    if (item->unkC != -1) {
                        lbl_1_data_124[item->unkC] = 0;
                        Hu3DModelAttrSet(obj->mdlId[item->unkC + 0x5C], 1);
                    }
                    item->unk14 = 0;
                }
                break;
            case 3:
                if (item->unk18 == 0) {
                    Hu3DModelPosSet(obj->mdlId[item->unk4 + 0x50], item->unk28, item->unk2C, item->unk30);
                    Hu3DModelRotSet(obj->mdlId[item->unk4 + 0x50], 0.0f, 180.0f + lbl_1_bss_C8[item->unk1C]->rot.y, 0.0f);
                    Hu3DMotionTimeSet(obj->mdlId[item->unk4 + 0x50], 0.0f);
                    Hu3DModelAttrReset(obj->mdlId[item->unk4 + 0x50], 1);
                }
                if (item->unk18 == 8 && lbl_1_bss_E0[4].cnt < 3) {
                    lbl_1_bss_E0[4].x[lbl_1_bss_E0[4].cnt] = item->unk28;
                    lbl_1_bss_E0[4].z[lbl_1_bss_E0[4].cnt] = item->unk30;
                    lbl_1_bss_E0[4].cnt++;
                }
                // ORIGINAL BUG: condition is always true (should be &&)
                if (item->unk18 >= 0x12 || item->unk18 <= 0x50) {
                    Hu3DModelAttrReset(obj->mdlId[item->unk1C + 0x60], 1);
                    Hu3DModelPosSet(obj->mdlId[item->unk1C + 0x60], (0.35 * item->unk28) + (0.65 * lbl_1_bss_C8[item->unk1C]->trans.x), 70.0f + item->unk2C,
                                    60.0 + ((0.35 * item->unk30) + (0.65 * lbl_1_bss_C8[item->unk1C]->trans.z)));
                    Hu3DModelScaleSet(obj->mdlId[item->unk1C + 0x60], 0.4f, 0.4f, 0.4f);
                    if (item->unk18 == 0x12 || item->unk18 == 0x28) {
                        Hu3DMotionTimeSet(obj->mdlId[item->unk1C + 0x60], 0.0f);
                    }
                } else {
                    Hu3DModelAttrSet(obj->mdlId[item->unk1C + 0x60], 1);
                }
                if (item->unk18 >= 0xA && item->unk18 <= 0x5A) {
                    Vec axis = { 0.0f, 1.0f, 0.0f };
                    Quaternion q;
                    f32 t = (f32)(item->unk18 - 0xA) / 80.0f;
                    f32 inv = 1.0f - t;
                    C_QUATRotAxisRad(&q, &axis, 0.0f);
                    Hu3DModelPosSet(obj->mdlId[i + 0x1D], (t * item->unk28) + (inv * item->unk34),
                                    (400.0f * (1.0f - (((2.0f * t) - 1.0f) * ((2.0f * t) - 1.0f)))) + ((t * item->unk2C) + (inv * item->unk38)),
                                    (t * item->unk30) + (inv * item->unk3C));
                    C_QUATSlerp(&item->unk4C, &q, &q, t);
                    PSMTXQuat(objM, &q);
                    Hu3DMtxRotGet(objM, &axis);
                    Hu3DModelRotSet(obj->mdlId[i + 0x1D], axis.x, axis.y, axis.z);
                }
                if (item->unk18 == 0x5A) {
                    Hu3DModelAttrSet(obj->mdlId[item->unk4 + 0x50], 1);
                    item->unk14 = 0;
                    if (lbl_1_bss_E0[5].cnt < 3) {
                        lbl_1_bss_E0[5].x[lbl_1_bss_E0[5].cnt] = item->unk28;
                        lbl_1_bss_E0[5].z[lbl_1_bss_E0[5].cnt] = item->unk30;
                        lbl_1_bss_E0[5].cnt++;
                    }
                }
                break;
            case 0:
            case 4:
                break;
        }
        item->unk18 += 1;
#undef item
    }
    for (i = 0; i < 0x10; i++) {
        Hu3DModelAttrSet(lbl_1_bss_C4->mdlId[i + 0xD], 1);
    }
    Hu3DModelAttrSet(lbl_1_bss_C4->mdlId[8], 1);
    Hu3DModelRotSet(obj->mdlId[0x3A], 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 0xB; i++) {
#define ob (&lbl_1_bss_1600[i]) // original re-indexes the table per use
        {
            switch (ob->unk0) {
                case 1: {
                    f32 sc = 1.6f * (1.0f - (ob->unk14 / 1000.0f));
                    ob->unk14 += 4.0f;
                    Hu3DModelPosSet(obj->mdlId[i + 0x3A], ob->unk10, ob->unk14, ob->unk18);
                    Hu3DModelRotSet(obj->mdlId[i + 0x3A], 0.0f, 0.0f, 0.0f);
                    Hu3DModelScaleSet(obj->mdlId[8], sc, sc, sc);
                    Hu3DModelPosSet(obj->mdlId[8], ob->unk10, 1000.0f, ob->unk18);
                    Hu3DModelRotSet(obj->mdlId[8], 0.0f, 0.0f, 0.0f);
                    Hu3DModelAttrReset(lbl_1_bss_C4->mdlId[8], 1);
                    if (rand8() % 3 == 0) {
                        Hu3DModelAttrReset(obj->mdlId[i + 0x3A], 1);
                    }
                    if (ob->unk14 > 1000.0f) {
                        ob->unk0 = 0;
                        Hu3DModelAttrSet(obj->mdlId[i + 0x3A], 1);
                        HuAudFXStop(lbl_1_data_144);
                    }
                    break;
                }
                case 3: {
                    f32 prevX = ob->unk10;
                    f32 dy = ob->unk14;
                    f32 prevZ = ob->unk18;
                    f32 dx;
                    f32 dz;
                    s32 div;
                    s32 near;
                    ob->unk10 -= ob->unk2C * HuSin(ob->unk28);
                    ob->unk18 -= ob->unk2C * HuCos(ob->unk28);
                    div = (ob->unkC != 0) ? 2 : 1;
                    ob->unk28 += 360.0 * ((6.0f / (f32)div) / (M_PI * ob->unk2C));
                    ob->unk28 += (f32)((ob->unk28 < -360.0f) ? 360 : ((ob->unk28 > 360.0f) ? -360 : 0));
                    near = 0;
                    if (ob->unk14 > (ob->unk20 - 100.0f) && ob->unk2C > 20.0f) {
                        near = 1;
                    }
                    ob->unk2C -= (f32)(near ? 2 : 0);
                    ob->unk10 += ob->unk2C * HuSin(ob->unk28);
                    ob->unk18 += ob->unk2C * HuCos(ob->unk28);
                    ob->unk14 += 4.0f;
                    dx = ob->unk10 - prevX;
                    dy = ob->unk14 - dy;
                    dz = ob->unk18 - prevZ;
                    Hu3DModelPosSet(obj->mdlId[i + 0x3A], ob->unk10, ob->unk14, ob->unk18);
                    if (dx != 0.0f || dz != 0.0f) {
                        Hu3DModelRotSet(obj->mdlId[i + 0x3A], 0.0f, HuAtan(dx, dz), 0.0f);
                    }
                    if (ob->unk14 > ob->unk20) {
                        ob->unk0 = 4;
                        ob->unk4 = 0;
                        if (i != 0xA && lbl_1_bss_E0[i + 9].handle != -1) {
                            HuAudFXStop(lbl_1_bss_E0[i + 9].handle);
                        }
                    }
                    break;
                }
                case 4:
                case 6: {
                    f32 dx = (ob->unk1C + lbl_1_bss_C8[ob->unk8]->trans.x) - ob->unk10;
                    f32 dy = ob->unk20 - ob->unk14;
                    f32 dz = (ob->unk24 + lbl_1_bss_C8[ob->unk8]->trans.z) - ob->unk18;
                    f32 dist = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
                    f32 step;
                    step = (dist > 1.0f) ? ((dist - 1.0f) * 0.125f) : dist;
                    if (step > 0.0f) {
                        ob->unk10 += step * (dx / dist);
                        ob->unk14 += step * (dy / dist);
                        ob->unk18 += step * (dz / dist);
                    }
                    Hu3DModelPosSet(obj->mdlId[i + 0x3A], ob->unk10, ob->unk14, ob->unk18);
                    if (dx != 0.0f || dz != 0.0f) {
                        Hu3DModelRotSet(obj->mdlId[i + 0x3A], 0.0f, HuAtan(dx, dz), 0.0f);
                    }
                    if (ob->unk0 == 6 && lbl_1_data_138[0] != 4 && lbl_1_data_138[0] != -1 && lbl_1_data_138[0] != ob->unk8) {
                        f32 wx = lbl_1_bss_C8[lbl_1_data_138[0]]->trans.x;
                        f32 wy = 40.0f + lbl_1_bss_C8[lbl_1_data_138[0]]->trans.y;
                        f32 wz = lbl_1_bss_C8[lbl_1_data_138[0]]->trans.z;
                        f32 vx = ob->unk10 - wx;
                        f32 vy = (ob->unk14 - wy) * 0.5f;
                        f32 vz = (ob->unk18 - wz) / 1.5f;
                        f32 len = sqrtf((vz * vz) + ((vx * vx) + (vy * vy)));
                        if (len < 90.0f) {
                            if (vx == 0.0f && vz == 0.0f) {
                                vx = ((rand8() % 2) * 2) - 1;
                                vz = 0.0f;
                            }
                            ob->unk10 = wx + (90.0f * (vx / len));
                            ob->unk14 = wy + (2.0f * (90.0f * (vy / len)));
                            ob->unk18 = wz + (1.5f * (90.0f * (vz / len)));
                        }
                    }
                    break;
                }
                case 5: {
                    f32 half = (players[lbl_1_data_138[0]]->unk28 < 0x53) ? 0.5 : 1.0;
                    f32 dx = ((half * ob->unk1C) + lbl_1_bss_C8[ob->unk8]->trans.x) - ob->unk10;
                    f32 dy = (half * ob->unk20) - ob->unk14;
                    f32 dz = (ob->unk24 + lbl_1_bss_C8[ob->unk8]->trans.z) - ob->unk18;
                    f32 dist = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
                    f32 step;
                    f32 lift;
                    if (dist > 32.0f) {
                        step = 4.0f;
                    } else {
                        step = dist * 0.125f;
                    }
                    if (step > 0.0f) {
                        ob->unk10 += step * (dx / dist);
                        ob->unk14 += step * (dy / dist);
                        ob->unk18 += step * (dz / dist);
                    }
                    if (players[lbl_1_data_138[0]]->unk28 < 0xAF) {
                        lift = 0.0f;
                    } else if (players[lbl_1_data_138[0]]->unk28 < 0xD7) {
                        lift = 6.0f * ((f32)(players[lbl_1_data_138[0]]->unk28 - 0xAF) / 40.0f) * ((f32)players[lbl_1_data_138[0]]->unk18 / 3.0f);
                    } else {
                        lift = 6.0f * ((f32)players[lbl_1_data_138[0]]->unk18 / 3.0f);
                    }
                    ob->unk14 += lift;
                    if (players[lbl_1_data_138[0]]->unk28 < 0xAF) {
                        lift = 0.0f;
                    } else if (players[lbl_1_data_138[0]]->unk28 < 0xD7) {
                        lift = 6.0f * ((f32)(players[lbl_1_data_138[0]]->unk28 - 0xAF) / 40.0f) * ((f32)players[lbl_1_data_138[0]]->unk18 / 3.0f);
                    } else {
                        lift = 6.0f * ((f32)players[lbl_1_data_138[0]]->unk18 / 3.0f);
                    }
                    ob->unk20 += lift;
                    Hu3DModelPosSet(obj->mdlId[i + 0x3A], ob->unk10, ob->unk14, ob->unk18);
                    Hu3DModelRotSet(obj->mdlId[i + 0x3A], 0.0f, 0.0f, 0.0f);
                    break;
                }
                case 0:
                case 2:
                    break;
            }
        }
        ob->unk4 += 1;
        if (beamCnt[ob->unk8] < 4 && ob->unk0 == 5 && players[lbl_1_data_138[0]]->unk28 >= 0x3C) {
            s32 mdlNo = (ob->unk8 * 4) + beamCnt[ob->unk8] + 0xD;
            s32 yAdj[10] = { -10, 0, 30, -50, -10, -35, 60, -70, -55, -120 };
            s32 zAdj[10] = { 0, 0, 0, -15, -35, 0, -20, -5, 0, -30 };
            f32 bx;
            f32 by;
            f32 bz;
            f32 dx;
            f32 dy;
            f32 dz;
            s32 flagA;
            s32 flagB;
            lbl_1_bss_C += 1;
            lbl_1_bss_C = lbl_1_bss_C % 4;
            bx = lbl_1_bss_C8[ob->unk8]->trans.x;
            flagA = 0;
            if (lbl_1_bss_BC >= 0x3ED && players[ob->unk8]->unk8 == 6) {
                flagA = 1;
            }
            by = (80.0f + lbl_1_bss_C8[ob->unk8]->trans.y + (f32)yAdj[players[ob->unk8]->unk8]) - (f32)(flagA ? 0x5A : 0);
            flagB = 0;
            if (lbl_1_bss_BC >= 0x3ED && players[ob->unk8]->unk8 == 7) {
                flagB = 1;
            }
            bz = ((lbl_1_bss_C8[ob->unk8]->trans.z - 30.0f) + (f32)zAdj[players[ob->unk8]->unk8]) - (f32)(flagB ? 0x19 : 0);
            dx = ob->unk10 - bx;
            dy = ob->unk14 - by;
            dz = ob->unk18 - bz;
            Hu3DModelPosSet(lbl_1_bss_C4->mdlId[mdlNo], bx, by, bz);
            Hu3DModelRotSet(lbl_1_bss_C4->mdlId[mdlNo], HuAtan(dy, sqrtf((dx * dx) + (dz * dz))), 180.0 + HuAtan(dx, dz), 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_C4->mdlId[mdlNo], 1.0f, 1.0f, sqrtf((dz * dz) + ((dx * dx) + (dy * dy))) / 150.0f);
            Hu3DModelAttrReset(lbl_1_bss_C4->mdlId[mdlNo], 1);
            beamCnt[ob->unk8] += 1;
        }
#undef ob
    }
    for (i = 0; i < 4; i++) {
        lbl_1_data_124[i] +=lbl_1_data_124[i] > 0;
    }
    for (i = 0; i < 0x80; i++) {
        if (lbl_1_bss_600[i].unk0 != 0) {
            lbl_1_bss_600[i].unk0 += 1;
            lbl_1_bss_600[i].unk8 += lbl_1_bss_600[i].unk14;
            lbl_1_bss_600[i].unkC += lbl_1_bss_600[i].unk18;
            lbl_1_bss_600[i].unk10 += lbl_1_bss_600[i].unk1C;
            lbl_1_bss_600[i].unk14 *= 0.85f;
            lbl_1_bss_600[i].unk18 *= 0.85f;
            lbl_1_bss_600[i].unk1C *= 0.85f;
            lbl_1_bss_600[i].unk4 *= 0.95f;
            if (lbl_1_bss_600[i].unk4 <= 0) {
                lbl_1_bss_600[i].unk0 = 0;
            }
        }
    }
    if (lbl_1_bss_BC == 0x3EA || (lbl_1_bss_BC == 0x3EB && CZoomM[1] != 2472.0f)) {
        CZoomM[1] = 77.25f + (0.96875f * CZoomM[1]);
        CRotM[1].x = (0.96875f * CRotM[1].x) - 1.01875;
        CenterM[1].y = 2.625f + (0.96875f * CenterM[1].y);
    } else if (lbl_1_bss_BC == 0x3ED && lbl_1_data_138[0] != 4) {
        if (lbl_1_data_258 == -10000.0f) {
            lbl_1_data_258 = lbl_1_bss_C8[lbl_1_data_138[0]]->trans.z - 25.0f;
        }
        CZoomM[1] = 112.5f + (0.875f * CZoomM[1]);
        CenterM[1].x = (0.875f * CenterM[1].x) + (0.125f * lbl_1_bss_C8[lbl_1_data_138[0]]->trans.x);
        CenterM[1].y = (0.875f * CenterM[1].y) + (0.125f * ((866.0f * (f32)players[lbl_1_data_138[0]]->unk18) / 3.0f));
        CenterM[1].z = (0.875f * CenterM[1].z) + (0.125f * (lbl_1_data_258 + ((500.0f * (f32)players[lbl_1_data_138[0]]->unk18) / 3.0f)));
        CRotM[1].x = (0.9375f * CRotM[1].x) - 3.75f;
    }
    for (i = 0; i < 0x1D; i++) {
        if (lbl_1_bss_1810[i].unk0 == 0 || (lbl_1_bss_1810[i].unk14 != 0 && lbl_1_bss_1810[i].unk14 != 4)) {
            Hu3DModelShadowDispOff(obj->mdlId[i + 0x1D]);
        } else {
            Hu3DModelShadowDispOn(obj->mdlId[i + 0x1D]);
        }
    }
}

// NONMATCHING: stack layout, players[] offset
void fn_1_8F1C(OMOBJ *obj)
{
    M566Player *players[4];
    s32 prevState;
    s32 prevTimer;
    s32 winner;
    s32 i;
    s32 j;
    s32 handle;
    s16 pan;
    s32 vol;
    s32 vol2;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    for (i = 0; i < 0x29; i++) {
        s32 seTbl[0x29] = { 0x8E1, 0x8E2, 0x8E4, 0x8E6, 0x2D8, 0x8E8, 0x8E9, 0x2C4, 0x2D7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        if (lbl_1_bss_E0[i].cnt > 3) {
            lbl_1_bss_E0[i].cnt = 3;
        }
        if (lbl_1_bss_E0[i].cnt > 0) {
            if (i >= 9 || seTbl[i] != -1) {
                handle = HuAudFXPlay(seTbl[(i >= 9) ? 2 : i]);
                lbl_1_bss_E0[i].handle = handle;
                HuAudFXPanning(handle, (s16)(0.5 + (64.0f + (63.0f * (0.25f * (lbl_1_bss_E0[i].x[lbl_1_bss_E0[i].cnt - 1] / 650.0f))))));
                vol = (s32)(0.5 + (104.0f + (23.0f * (1.0f + (lbl_1_bss_E0[i].z[lbl_1_bss_E0[i].cnt - 1] / 550.0f)))));
                vol = (vol < 0) ? 0 : ((vol >= 0x7F) ? 0x7F : vol);
                HuAudFXVolSet(handle, vol);
            }
            lbl_1_bss_E0[i].cnt--;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_BC == 0x3ED && lbl_1_data_138[0] != 4) {
            CharModelVoicePanSet(players[i]->unkC, 0x40);
            CharModelVoiceVolSet(players[i]->unkC, 0x7F);
        } else {
            CharModelVoicePanSet(players[i]->unkC, (s16)(0.5 + (64.0f + (63.0f * (0.25f * (lbl_1_bss_C8[i]->trans.x / 650.0f))))));
            vol2 = (s32)(0.5 + (104.0f + (23.0f * (1.0f + (lbl_1_bss_C8[i]->trans.z / 550.0f)))));
            vol2 = (vol2 < 0) ? 0 : ((vol2 >= 0x7F) ? 0x7F : vol2);
            CharModelVoiceVolSet(players[i]->unkC, vol2);
        }
    }
    if (omSysExitReq != 0 && WipeCheckEnd() == 0 && lbl_1_bss_8 == 0) {
        HuAudFadeOut(0x3E8);
        lbl_1_data_148 = 1;
        lbl_1_bss_8 = 1;
    }
    switch (lbl_1_bss_BC) {
        case 0x3E8:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f) {
                HuAudFXPlay(0x8EA);
            }
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_BC++;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            return;
        case 0x3E9:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 >= 180.0f) {
                lbl_1_bss_BC++;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3EA:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f && lbl_1_bss_B4 < 0) {
                lbl_1_bss_B4 = GameMesCreate(2, 0, &lbl_1_bss_B4, &lbl_1_bss_0);
            }
            if (lbl_1_bss_0 >= 5.0f && lbl_1_data_140 == -1) {
                lbl_1_data_140 = HuAudSStreamPlay(0x34);
            }
            if (lbl_1_bss_0 >= 5.0f && GameMesStatGet(lbl_1_bss_B4) == 0 && lbl_1_bss_B4 >= 0) {
                lbl_1_bss_BC++;
                lbl_1_bss_B0 = 0xE10;
                lbl_1_bss_B4 = -1;
                lbl_1_bss_0 = 0.0f;
                for (i = 0; i < 4; i++) {
                    players[i]->unk24 = 2;
                    for (j = 0; j < 7; j++) {
                        if (j < 3 || j > 5) {
                            espDispOn(ESP_IDS[i][j]);
                        }
                    }
                    MgScoreWinDispSet(lbl_1_bss_84[i], 1);
                }
                return;
            }
            break;
        case 0x3EB:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_data_134 == -1 && lbl_1_bss_B0 == 0xE10) {
                lbl_1_data_134 = GameMesCreate(1, lbl_1_bss_B0 / 60, -1, -1);
                GameMesPosSet(lbl_1_data_134, 288.0f, 64.0f);
            }
            if (lbl_1_data_134 != -1 && lbl_1_bss_B0 <= 0xE10) {
                GameMesDispSet(lbl_1_data_134, 1, (lbl_1_bss_B0 + 0x3A) / 60);
            }
            lbl_1_bss_B0--;
            j = rand8() % 4; // dead store in the original (j is not read afterwards); only the RNG advance matters
            for (i = 0; i < 4; i++) {
                if (players[i]->unk18 >= 3) {
                    if (lbl_1_data_138[0] == -1) {
                        lbl_1_data_138[0] = i;
                    } else if (players[i]->unk18 > lbl_1_data_138[0]) {
                        lbl_1_data_138[0] = i;
                    }
                }
            }
            if (lbl_1_bss_B0 <= 0 || lbl_1_data_138[0] != -1) {
                lbl_1_bss_BC = 0x3EC;
                lbl_1_bss_0 = 0.0f;
                lbl_1_data_138[0] = (lbl_1_data_138[0] != -1) ? lbl_1_data_138[0] : 4;
                return;
            }
            break;
        case 0x3EC:
            if (lbl_1_bss_B4 < 0 && lbl_1_bss_0 == 0.0f) {
                GameMesDispSet(lbl_1_data_134, 2, -1);
                lbl_1_bss_B4 = GameMesCreate(2, 1);
                if (lbl_1_data_140 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_140, 0x64);
                }
            } else if (GameMesStatGet(lbl_1_bss_B4) == 0) {
                if (lbl_1_bss_0 >= 180.0f
                    && (lbl_1_data_138[0] == 4 || (players[lbl_1_data_138[0]]->unk24 == 7 && players[lbl_1_data_138[0]]->unk28 >= 0x3C))) {
                    lbl_1_bss_BC++;
                    lbl_1_bss_0 = -1.0f;
                    if (lbl_1_data_138[0] != 4) {
                        winner = players[lbl_1_data_138[0]]->unk4;
                        if (_CheckFlag(0x1000F) == 0) {
                            GwPlayer[winner].mgCoinBonus = 10;
                        }
                        lbl_1_bss_B4 = GameMesCreate(4, 3, players[lbl_1_data_138[0]]->unkC, -1, -1, -1);
                        HuAudSStreamPlay(0x79);
                        lbl_1_data_144 = HuAudFXPlay(0x8E9);
                        CharFXPlay(players[lbl_1_data_138[0]]->unkC, 0x1F8);
                    } else {
                        lbl_1_bss_B4 = GameMesCreate(2, 2);
                        HuAudSStreamPlay(0x7B);
                        for (i = 0; i < 4; i++) {
                            CharFXPlay(players[i]->unkC, 0x200);
                        }
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                prevState = players[i]->unk24;
                players[i]->unk24 = (players[i]->unk24 == 2) ? ((lbl_1_data_138[0] == i) ? 7 : 5) : players[i]->unk24;
                players[i]->unk28 = (prevState != players[i]->unk24) ? 0 : players[i]->unk28;
            }
            lbl_1_bss_0 += 1.0f;
            return;
        case 0x3ED:
            lbl_1_bss_0 += 1.0f;
            for (i = 0; i < 4; i++) {
                prevTimer = players[i]->unk24;
                players[i]->unk24 = (players[i]->unk24 == 5) ? ((lbl_1_data_138[0] == i) ? 7 : 6) : players[i]->unk24;
                players[i]->unk28 = (prevTimer != players[i]->unk24) ? 0 : players[i]->unk28;
            }
            if (210.0f < lbl_1_bss_0 && lbl_1_bss_8 == 0) {
                if (lbl_1_data_138[0] != 4) {
                    HuAudFXFadeOut(lbl_1_data_144, 0x3E8);
                }
                lbl_1_bss_B4 = -1;
                lbl_1_bss_8 = 1;
                return;
            }
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", lbl_1_bss_BC);
            break;
    }
}

void fn_1_9F20(HU3DMODEL *model, Mtx mtx)
{
    Mtx view;
    Mtx viewT;
    HuVecF corner[4] = { { -40.0f, 40.0f, 0.0f }, { 40.0f, 40.0f, 0.0f }, { 40.0f, -40.0f, 0.0f }, { -40.0f, -40.0f, 0.0f } };
    HuVecF out[4];
    HU3DCAMERA *cam;
    s32 i;

    cam = &Hu3DCamera[1];
    C_MTXLookAt(view, &cam->pos, &cam->up, &cam->target);
    PSMTXTranspose(view, viewT);
    PSMTXMultVecArray(viewT, corner, out, 4);
    GXLoadPosMtxImm(mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_98[0]].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    for (i = 0; i < 0x80; i++) {
        if (lbl_1_bss_600[i].unk0 != 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(out[0].x + lbl_1_bss_600[i].unk8, out[0].y + lbl_1_bss_600[i].unkC, out[0].z + lbl_1_bss_600[i].unk10);
            GXColor4u8(0xF0, 0xF0, 0xF0, lbl_1_bss_600[i].unk4);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(out[1].x + lbl_1_bss_600[i].unk8, out[1].y + lbl_1_bss_600[i].unkC, out[1].z + lbl_1_bss_600[i].unk10);
            GXColor4u8(0xF0, 0xF0, 0xF0, lbl_1_bss_600[i].unk4);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(out[2].x + lbl_1_bss_600[i].unk8, out[2].y + lbl_1_bss_600[i].unkC, out[2].z + lbl_1_bss_600[i].unk10);
            GXColor4u8(0xF0, 0xF0, 0xF0, lbl_1_bss_600[i].unk4);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(out[3].x + lbl_1_bss_600[i].unk8, out[3].y + lbl_1_bss_600[i].unkC, out[3].z + lbl_1_bss_600[i].unk10);
            GXColor4u8(0xC0, 0xC0, 0xC0, lbl_1_bss_600[i].unk4);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
    GXPixModeSync();
}

#define M566_TIMER_MOD(t) (((t) % 4 == 3) ? 1 : ((t) % 4))

// NONMATCHING: regalloc, savegpr count
void fn_1_A654(HU3DMODEL *model, Mtx mtx)
{
    Mtx view;
    Mtx viewT;
    HuVecF corner[4] = { { -45.0f, 54.0f, 0.0f }, { 45.0f, 54.0f, 0.0f }, { 45.0f, -54.0f, 0.0f }, { -45.0f, -54.0f, 0.0f } };
    M566Player *players[4];
    HuVecF out[4];
    HU3DCAMERA *cam;
    s32 i;
    s32 layer;
    s32 j;
    s32 k;
    s32 kind;
    f32 cx;
    f32 cy;
    f32 cz;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    cam = &Hu3DCamera[1];
    C_MTXLookAt(view, &cam->pos, &cam->up, &cam->target);
    PSMTXTranspose(view, viewT);
    PSMTXMultVecArray(viewT, corner, out, 4);
    GXLoadPosMtxImm(mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 0x7F, GX_AOP_AND, GX_GEQUAL, 0x7F);
    GXSetZCompLoc(GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (layer = 0; layer < 2; layer++) {
        HuSprTexLoad(espanim[esprite[lbl_1_bss_90[layer]].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        for (i = 0; i < 4; i++) {
            s32 unusedA[4] = { 0, -7, 0, 7 };
            f32 scale = 1.0f;
            f32 uv[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
            s32 yofs[10] = { 0, 0, 0, 0, 0, 0, 30, 0, 0, 0 };
            s32 zofs[10] = { 0, 0, 0, 0, 0, 0, 30, 0, 0, 0 };

            if (lbl_1_data_158 == 0 && (layer != 0 || players[i]->unk50 != 0) && (layer != 1 || players[i]->unk50 != 0)) {
                if (layer == 1) {
                    switch ((lbl_1_bss_1810[players[i]->unk4C].unk0 == 1) ? lbl_1_data_14C[0]
                            : ((lbl_1_bss_1810[players[i]->unk4C].unk0 == 2) ? lbl_1_data_14C[1] : lbl_1_data_14C[2])) {
                        case 0:
                            scale = (players[i]->unk50 % 90 < 0x38)
                                ? (((players[i]->unk50 % 90) % 12 < 8)
                                       ? (0.8 + 0.6 * ((f32)((players[i]->unk50 % 90) % 12) * 0.125f))
                                       : (0.8 + 0.6 * ((f32)(0xC - ((players[i]->unk50 % 90) % 12)) * 0.25f)))
                                : (0.8 + 0.6 * ((f32)(0x5A - (players[i]->unk50 % 90)) / 34.0f));
                            break;
                        case 1:
                            scale = (players[i]->unk50 % 90 < 0x1B)
                                ? (0.6 + 0.5 * ((f32)(players[i]->unk50 % 90) / 27.0f) + 0.1 * M566_TIMER_MOD(players[i]->unk50))
                                : ((players[i]->unk50 % 90 < 0x21)
                                       ? (1.1 - 0.4 * ((f32)((players[i]->unk50 % 90) - 0x1B) / 6.0f))
                                       : ((players[i]->unk50 % 90 < 0x3C)
                                              ? (0.7 + 0.5 * ((f32)((players[i]->unk50 % 90) - 0x21) / 27.0f) + 0.1 * M566_TIMER_MOD(players[i]->unk50))
                                              : ((players[i]->unk50 % 90 < 0x5A)
                                                     ? (1.2 - 0.6 * ((f32)((players[i]->unk50 % 90) - 0x3C) / 30.0f))
                                                     : 0.0)));
                            break;
                        case 2:
                            scale = (players[i]->unk50 % 90 < 7)
                                ? (0.7 + 0.6 * ((f32)(players[i]->unk50 % 90) / 7.0f))
                                : ((players[i]->unk50 % 90 < 0x14)
                                       ? (1.2999999999999998 - 0.6 * ((f32)((players[i]->unk50 % 90) - 7) / 13.0f))
                                       : ((players[i]->unk50 % 90 < 0x1B)
                                              ? (0.7 + 0.6 * ((f32)((players[i]->unk50 % 90) - 0x14) / 7.0f))
                                              : ((players[i]->unk50 % 90 < 0x28)
                                                     ? (1.2999999999999998 - 0.6 * ((f32)((players[i]->unk50 % 90) - 0x1B) / 13.0f))
                                                     : ((players[i]->unk50 % 90 < 0x50)
                                                            ? (0.7 + 0.7 * ((f32)((players[i]->unk50 % 90) - 0x28) / 40.0f) + 0.1 * M566_TIMER_MOD(players[i]->unk50))
                                                            : ((players[i]->unk50 % 90 < 0x5A)
                                                                   ? (1.4 - 0.7 * ((f32)((players[i]->unk50 % 90) - 0x50) / 10.0f))
                                                                   : 0.0)))));
                            break;
                        case 3:
                            scale = (players[i]->unk50 % 30 < 0x14) ? (1.3 + 0.3 * M566_TIMER_MOD(players[i]->unk50)) : 1.3;
                            break;
                        case 4:
                            scale = (players[i]->unk50 % 30 < 8)
                                ? (0.6 + 0.4 * ((f32)(players[i]->unk50 % 30) * 0.125f))
                                : (0.6 + 0.4 * ((f32)(0x1E - (players[i]->unk50 % 30)) / 22.0f));
                            break;
                    }
                }
                for (j = 0; j < 4; j++) {
                    for (k = 0; k < 2; k++) {
                        uv[j][k] = 0.5f + ((uv[j][k] - 0.5f) / scale);
                    }
                }
                cx = lbl_1_bss_C8[i]->trans.x;
                cy = (f32)yofs[players[i]->unk8] + (22.0f + (lbl_1_bss_C8[i]->trans.y + CharModelHeightGet(players[i]->unkC)));
                cz = 20.0f + lbl_1_bss_C8[i]->trans.z + (f32)zofs[players[i]->unk8];
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(cx + out[0].x * scale, cy + out[0].y * scale, cz + out[0].z * scale + (f32)(layer * 2));
                GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(cx + out[1].x * scale, cy + out[1].y * scale, cz + out[1].z * scale + (f32)(layer * 2));
                GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(cx + out[2].x * scale, cy + out[2].y * scale, cz + out[2].z * scale + (f32)(layer * 2));
                GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(cx + out[3].x * scale, cy + out[3].y * scale, cz + out[3].z * scale + (f32)(layer * 2));
                GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }
        GXPixModeSync();
    }
}

void fn_1_C06C(HU3DMODEL *model, Mtx mtx)
{
    s32 i;

    GXLoadPosMtxImm(mtx, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_8C].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    for (i = 0; i < 0x1D; i++) {
        if (lbl_1_bss_1810[i].unk0 != 0 && (lbl_1_bss_1810[i].unk14 == 0 || lbl_1_bss_1810[i].unk14 == 4)) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(1.0f + (lbl_1_bss_1810[i].unk28 - 66.0f), 1.0f, 4.0f + (lbl_1_bss_1810[i].unk30 - 66.0f));
            GXColor4u8(0, 0, 0, 0x7F);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(1.0f + (66.0f + lbl_1_bss_1810[i].unk28), 1.0f, 4.0f + (lbl_1_bss_1810[i].unk30 - 66.0f));
            GXColor4u8(0, 0, 0, 0x7F);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(1.0f + (66.0f + lbl_1_bss_1810[i].unk28), 1.0f, 4.0f + (66.0f + lbl_1_bss_1810[i].unk30));
            GXColor4u8(0, 0, 0, 0x7F);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(1.0f + (lbl_1_bss_1810[i].unk28 - 66.0f), 1.0f, 4.0f + (66.0f + lbl_1_bss_1810[i].unk30));
            GXColor4u8(0, 0, 0, 0x7F);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
    GXPixModeSync();
}


void fn_1_C708(OMOBJ *obj)
{
    M566Player *players[4];
    s32 i;
    s32 j;
    s32 n;
    s32 type;
    s32 mdlNo;
    s32 idx;
    s32 col;
    s32 charNo;
    s16 layer;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    obj->mdlId[5] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_9F20);
    Hu3DModelLayerSet(obj->mdlId[5], 4);
    Hu3DModelCameraSet(obj->mdlId[5], 2);
    obj->mdlId[6] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_A654);
    Hu3DModelLayerSet(obj->mdlId[6], 2);
    Hu3DModelCameraSet(obj->mdlId[6], 2);
    obj->mdlId[7] = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_C06C);
    Hu3DModelLayerSet(obj->mdlId[7], 0);
    Hu3DModelCameraSet(obj->mdlId[7], 2);
    for (i = 0; i < 5; i++) {
        s32 modelNum[5] = { 0x790000, 0x790001, 0x790002, 0x790003, 0x790004 };
        obj->mdlId[i] = Hu3DModelCreateData(modelNum[i]);
        if (i <= 1) {
            layer = 0;
        } else {
            layer = 3;
        }
        Hu3DModelLayerSet(obj->mdlId[i], layer);
        Hu3DModelCameraSet(obj->mdlId[i], 2);
        Hu3DModelAttrSet(obj->mdlId[i], 0x40000001);
        if (i == 0) {
            Hu3DModelShadowMapSet(obj->mdlId[i]);
        }
    }
    for (i = 0; i < 0x10; i++) {
        mdlNo = i + 0xD;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(0x790005);
        } else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[0xD]);
        }
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], 2);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 1);
        Hu3DModelShadowSet(obj->mdlId[mdlNo]);
    }
    for (i = 0; i < 4; i++) {
        mdlNo = i + 9;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(0x79000E);
        } else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[9]);
        }
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], 2);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 1);
    }
    for (i = 0; i < 6; i++) {
        s32 mdlCnt[6] = { 11, 11, 8, 4, 4, 4 };
        s32 mdlStart[6] = { 0x3A, 0x45, 0x50, 0x58, 0x5C, 0x60 };
        s32 mtnIdx[3] = { 0, 1, 2 };
        s32 mdlData[6] = { 0x790021, 0x790023, 0x790027, 0x790026, 0x790025, 0x79000D };
        s32 mtnData[3] = { 0x790022, 0x790024, 0x790028 };
        for (j = 0; j < mdlCnt[i]; j++) {
            mdlNo = j + mdlStart[i];
            if (j == 0 || i < 3) {
                obj->mdlId[mdlNo] = Hu3DModelCreateData(mdlData[i]);
            } else {
                obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[mdlStart[i]]);
            }
            if (j == 0 && i < 3) {
                obj->mtnId[mtnIdx[i]] = Hu3DJointMotionData(obj->mdlId[mdlNo], mtnData[i]);
            }
            if (i < 3) {
                Hu3DMotionSet(obj->mdlId[mdlNo], obj->mtnId[mtnIdx[i]]);
                Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
                if (i != 0 || j != 0) {
                    Hu3DModelShadowSet(obj->mdlId[mdlNo]);
                }
            }
            Hu3DMotionTimeSet(obj->mdlId[mdlNo], 0.0f);
            if (i < 3) {
                layer = 1;
            } else {
                layer = 3;
            }
            Hu3DModelLayerSet(obj->mdlId[mdlNo], layer);
            Hu3DModelCameraSet(obj->mdlId[mdlNo], 2);
            Hu3DModelAttrSet(obj->mdlId[mdlNo], 1);
            if (i == 0) {
                Hu3DModelScaleSet(obj->mdlId[mdlNo], 1.6f, 1.6f, 1.6f);
            } else if (i == 1 || i == 3) {
                Hu3DModelScaleSet(obj->mdlId[mdlNo], 0.75f, 0.75f, 0.75f);
            }
            Hu3DModelPosSet(obj->mdlId[mdlNo], 0.0f, 14000.0f, 0.0f);
        }
    }
    obj->mdlId[8] = Hu3DModelLink(obj->mdlId[0x3A]);
    Hu3DModelShadowSet(obj->mdlId[8]);
    Hu3DModelLayerSet(obj->mdlId[8], 1);
    Hu3DModelCameraSet(obj->mdlId[8], 2);
    Hu3DModelAttrSet(obj->mdlId[8], 1);
    memset(lbl_1_bss_600, 0, 0x1000);
    memset(lbl_1_bss_1600, 0, 0x210);
    memset(lbl_1_bss_1810, 0, 0xAE0);
    n = 0;
    {
    s32 usedCnt[7] = { 0, 0, 0, 0, 0, 0, 0 };
    s32 mdlCache[7] = { -1, -1, -1, -1, -1, -1, -1 };
    s32 dataNum[7] = { 0x790006, 0x790007, 0x790008, 0x790009, 0x79000A, 0x79000B, 0x79000C };
    for (i = 0; i < 0x1D; i++) {
        do {
            type = rand8() % 7;
        } while (n / 7 != usedCnt[type]);
        mdlNo = i + 0x1D;
        if (mdlCache[type] == -1) {
            s16 id = Hu3DModelCreateData(dataNum[type]);
            obj->mdlId[mdlNo] = id;
            mdlCache[type] = id;
        } else {
            obj->mdlId[mdlNo] = Hu3DModelLink(mdlCache[type]);
        }
        lbl_1_bss_1810[i].unk8 = type;
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], 2);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        Hu3DModelShadowSet(obj->mdlId[mdlNo]);
        n++;
        usedCnt[type]++;
        if (i == 0) {
            lbl_1_bss_1810[i].unk28 = lbl_1_bss_1810[i].unk30 = 0.0f;
        } else if (i <= 0xB) {
            lbl_1_bss_1810[i].unk28 = 355.0 * HuSin((360.0f * (i - 1)) / 11.0f);
            lbl_1_bss_1810[i].unk30 = 355.0 * HuCos((360.0f * (i - 1)) / 11.0f);
        } else if (i <= 0x1C) {
            lbl_1_bss_1810[i].unk28 = 555.0 * HuSin(180.0f + ((360.0f * (i - 0xC)) / 17.0f));
            lbl_1_bss_1810[i].unk30 = 555.0 * HuCos(180.0f + ((360.0f * (i - 0xC)) / 17.0f));
        }
        Hu3DModelPosSet(obj->mdlId[mdlNo], lbl_1_bss_1810[i].unk28, lbl_1_bss_1810[i].unk2C, lbl_1_bss_1810[i].unk30);
        lbl_1_bss_1810[i].unk14 = 0;
    }
    }
    {
    s32 itemType[0x1D] = { 1, 1, 2, 3, 2, 1, 1, 2, 3, 2, 1, 1, 2, 3, 2, 1, 1, 2, 3, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3 };
    s32 flags[0x1D] = { 0 };
    s32 grpCnt[3] = { 0, 0, 0 };
    for (i = 0; i < 0x1D; i++) {
        if (i == 0) {
            idx = 0;
        } else {
            do {
                idx = rand8() % 29;
            } while (flags[idx] != 0);
        }
        flags[idx] = 1;
        lbl_1_bss_1810[(i * 4) % 29].unk0 = itemType[idx];
        lbl_1_bss_1810[(i * 4) % 29].unk10 = 0;
        lbl_1_bss_1810[(i * 4) % 29].unk4 = grpCnt[itemType[idx] - 1];
        grpCnt[itemType[idx] - 1]++;
    }
    }
    for (i = 0; i < 4; i++) {
        s32 slotX[4] = { 70, 190, 388, 508 };
        for (j = 0; j < 7; j++) {
            s32 offs[7] = { -8, 14, 36, -36, 0, 0, 0 };
            if (j == 6) {
                charNo = players[i]->unkC;
            } else {
                charNo = 0;
            }
            ESP_IDS[i][j] = espEntry(lbl_1_data_0[j] + charNo, 0, 0);
            espDispOff(ESP_IDS[i][j]);
            espAttrSet(ESP_IDS[i][j], 1);
            espBankSet(ESP_IDS[i][j], 0);
            if (j == 6) {
                col = 3;
            } else {
                col = j % 3;
            }
            espPosSet(ESP_IDS[i][j], slotX[i] + offs[col] - 2, 56.0f);
        }
        lbl_1_bss_84[i] = MgScoreWinCreate(0x70, 0x24);
        MgScoreWinPosSet(lbl_1_bss_84[i], slotX[i], 56.0f);
        MgScoreWinDispSet(lbl_1_bss_84[i], 0);
    }
    lbl_1_bss_98[0] = espEntry(0x210002, 0, 0);
    espDispOff(lbl_1_bss_98[0]);
    lbl_1_bss_90[0] = espEntry(0x79001E, 0, 0);
    espDispOff(lbl_1_bss_90[0]);
    lbl_1_bss_90[1] = espEntry(0x79001F, 0, 0);
    espDispOff(lbl_1_bss_90[1]);
    lbl_1_bss_8C = espEntry(0x790020, 0, 0);
    espDispOff(lbl_1_bss_8C);
    lbl_1_data_14C[0] = rand8() % 4;
    do {
        lbl_1_data_14C[1] = rand8() % 4;
    } while (lbl_1_data_14C[0] == lbl_1_data_14C[1]);
    do {
        lbl_1_data_14C[2] = rand8() % 4;
    } while (lbl_1_data_14C[0] == lbl_1_data_14C[2] || lbl_1_data_14C[1] == lbl_1_data_14C[2]);
    lbl_1_data_14C[0] = (lbl_1_data_14C[0] == 3) ? 4 : lbl_1_data_14C[0];
    lbl_1_data_14C[1] = (lbl_1_data_14C[1] == 3) ? 4 : lbl_1_data_14C[1];
    lbl_1_data_14C[2] = (lbl_1_data_14C[2] == 3) ? 4 : lbl_1_data_14C[2];
    obj->objFunc = fn_1_48F8;
}

void fn_1_DACC(OMOBJ *obj)
{
    s32 order[4] = { 0, 1, 2, 3 };
    s32 i;
    s32 j;
    s32 n;
    M566Player *player;

    n = 0;
    player = obj->data;
    memset(player, 0, 0x108);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grp) {
                order[n] = j;
                n++;
            }
        }
    }
    player->unk0 = obj->work[0];
    player->unk4 = order[player->unk0];
    if (player->unk4 == 4) {
        player->unk4 = player->unk0;
    }
    player->unkC = GwPlayerConf[player->unk4].charNo;
    player->unk8 = (player->unkC >= 9) ? 9 : player->unkC;
    player->unk10 = (GwPlayerConf[player->unk4].type != 0) ? -1 : GwPlayerConf[player->unk4].padNo;
    {
        s32 rumbleBit[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };
        s32 rumbleOn = GwCommon.rumbleF;
        player->unk5C = (rumbleOn == 0) ? 0 : ((player->unk10 == -1) ? 1 : (rumbleBit[player->unk10] & HuPadRumbleGet()));
    }
    if (player->unk5C == 0) {
        lbl_1_data_158 = 0;
    }
    player->unk14 = (player->unk10 != -1) ? 0 : GwPlayerConf[player->unk4].dif;
    player->unk24 = 2;
    player->unk4C = -1;
    obj->mdlId[0] = CharModelCreate(player->unkC, 4);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelCameraSet(obj->mdlId[0], 2);
    CharEffectLayerSet(3);
    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
    Hu3DModelShadowSet(obj->mdlId[0]);
    player->unk1C = 0;
    player->unk20 = -1;
    for (i = 0; i < 0xA; i++) {
        obj->mtnId[i] = CharMotionCreate(player->unkC, lbl_1_data_C0[i]);
    }
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    CharMotionVoiceOnSet(player->unkC, obj->mtnId[9], 0);
    obj->trans.x = lbl_1_data_15C[player->unk0].x;
    obj->trans.y = lbl_1_data_15C[player->unk0].y;
    obj->trans.z = lbl_1_data_15C[player->unk0].z;
    obj->rot.y = lbl_1_data_15C[player->unk0].rotY;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->objFunc = fn_1_668;
}

void fn_1_DEAC(OMOBJ *obj)
{
    lbl_1_bss_BC = 0x3E8;
    WipeCreate(1, 5, 0x3C);
    obj->objFunc = fn_1_8F1C;
}

void ObjectSetup(void)
{
    static const Vec kLightPos = { 0.0f, 5000.0f, 0.0f };
    static const Vec kLightDir = { 0.0f, -1.0f, -0.5f };
    static const GXColor kLightColor = { 0xFF, 0xFF, 0xFF, 0xFF };
    Vec lightPos;
    Vec lightDir;
    GXColor lightColor;
    Vec shadowPos;
    Vec shadowUp;
    Vec shadowTarget;
    s32 i;

    OSReport("******* M566 ObjectSetup *********\n");
    lbl_1_bss_B8 = omInitObjMan(0x258, 0x2000);
    omGameSysInit(lbl_1_bss_B8);
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 30.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    CZoomM[0] = 2472.0f;
    CenterM[0].x = 0.0f;
    CenterM[0].y = 84.0f;
    CenterM[0].z = 0.0f;
    CRotM[0].x = -32.6f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[1] = 1000.0f;
    CenterM[1].x = 0.0f;
    CenterM[1].y = 30.0f;
    CenterM[1].z = 0.0f;
    CRotM[1].x = -32.6f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    Hu3DLighInit();
    lightPos = kLightPos;
    lightDir = kLightDir;
    lightColor = kLightColor;
    lbl_1_bss_AC = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    Hu3DGLightStaticSet(lbl_1_bss_AC, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_AC);
    shadowPos.x = 0.0f;
    shadowPos.y = 10000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = -0.1f;
    Hu3DShadowCreate(8.5f, 5000.0f, 13000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    lbl_1_bss_B4 = -1;
    lbl_1_data_138[0] = -1;
    lbl_1_bss_C4 = omAddObjEx(lbl_1_bss_B8, 0x65, 0x64, 3, 1, fn_1_C708);
    for (i = 0; i < 4; i++) {
        OMOBJ *player;
        player = lbl_1_bss_C8[i] = omAddObjEx(lbl_1_bss_B8, 0x64, 1, 0xA, 0, fn_1_DACC);
        player->data = HuMemDirectMallocNum(HEAP_HEAP, 0x108, HU_MEMNUM_OVL);
        player->work[0] = i;
    }
    lbl_1_bss_D8 = omAddObjEx(lbl_1_bss_B8, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_D8->work[0] = 2;
    lbl_1_bss_DC = omAddObjEx(lbl_1_bss_B8, 0x66, 0, 0, -1, fn_1_DEAC);
    lbl_1_bss_C0 = omAddObjEx(lbl_1_bss_B8, 0x67, 1, 0, -1, fn_1_E4EC);
}

void fn_1_E4EC(OMOBJ *obj)
{
    if (lbl_1_bss_8 != 0) {
        WipeCreate(2, 6, 0x3C);
        obj->objFunc = fn_1_E544;
    }
}

void fn_1_E544(OMOBJ *obj)
{
    s32 i;
    M566Player *player;

    if (WipeCheckEnd() == 0) {
        for (i = 0; i < 4; i++) {
            player = (M566Player *)lbl_1_bss_C8[i]->data;
            CharModelKill(player->unkC);
        }
        if (lbl_1_bss_B4 >= 0) {
            GameMesKill(lbl_1_bss_B4);
        }
        GameMesClose();
        HuAudAllStop();
        omOvlReturnEx(lbl_1_data_148, 1);
    }
}

extern inline float sqrtf(float x)
{
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

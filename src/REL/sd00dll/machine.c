#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"

#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"
#ifdef TARGET_PC
#include "port/ws_overrides.h"
/* 16:9: the left hearts and the flags keep to their screen edge however many are left, the right hearts to the divider and the timer beside them; the radar and all that moves on it stay in the middle */
#define SD_WS(espId, anchor) espWsSet((espId), (anchor))
#else
#define SD_WS(espId, anchor)
#endif

// TODO(shared header): REL/sd00dll.h (owned by another worker)
void SdBulletDraw(HU3DMODEL *modelP, Mtx *mtx);
s32 SdRabbitCheck(void);
void SdRabbitPosGet(Vec *pos);
void SdRabbitSprDispOff(void);
void SdStageSprPosGet(float *a, float *scale);
extern s32 sdCameraBitTbl[];
extern int rand8(void);
// math.h is not included (its inline sqrtf shifts the rodata)
double atan2(double y, double x);

typedef struct SdEsprite_s {
    s16 memberNo;
    s16 animNo;
} SdEsprite;
extern SdEsprite esprite[];

static void MapSprCreate(void);
static void ScoreSprPosGet(Vec *dst, Vec src);
static void SdImpactSet(s32 seId, Vec pos, float vol, s32 vibrate, float range);
static void SdMachinePartcleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void MapSprKill(void);
void SdImpactStart(s32 seId, Vec pos, float vol, s32 vibrate, float range);
void SdMachineBodyCreate(s32 bodyNo, s16 *mdl);
void SdMachineCharCreate(s32 charNo, s16 *mdl);
void SdMachineDestroy(SdMachine *m);
void SdMachineFxStart(SdMachine *m);
void SdMachineFxStop(SdMachine *m);
void SdMachineGunCreate(s32 gunNo, s16 *mdl);
void SdMachineParticleKill(void);
void SdMachineTireCreate(s32 tireNo, s16 *mdl);
void SdSprKill(void);

static s32 effectFileTbl[12] = {
    0xBC008C, 0xBC008F, 0xBC0092, 0xBC008B, 0xBC008C, 0xBC008D,
    0xBC008E, 0xBC0090, 0xBC0091, 0xBC0093, 0xBC008B, 0xBC0094,
};

static s32 randomTireTbl[7] = { 1, 2, 3, 4, 5, 6, 10 };
static s32 lbl_1_data_154[9] = { 1, 2, 3, 4, 5, 6, 7, 9, 10 };

typedef struct SdConfigPart_s {
    s32 body;
    s32 tire;
    s32 armor;
    s32 gun;
    s32 chara;
} SdConfigPart;

static SdConfigPart configPartTbl[13] = {
    { 8, 8, 8, 8, 10 }, { 8, 8, 8, 8, 10 }, { 2, 4, 9, 6, 11 }, { 6, 9, 3, 1, 1 },
    { 3, 1, 6, 9, 0 }, { 9, 7, 5, 3, 2 }, { 2, 6, 5, 5, 4 }, { 7, 5, 4, 7, 8 },
    { 4, 1, 2, 4, 3 }, { 5, 1, 3, 2, 6 }, { 1, 2, 7, 3, 5 }, { 0, 0, 0, 0, 7 },
    { 1, 2, 6, 1, 9 },
};
static s32 engineSeIdTbl[11] = { 0x533, 0x533, 0x533, 0x533, 0x533, 0x535, 0x539, 0x539, 0x533, 0x537, 0x533 };
static s32 lbl_1_data_2B4[11] = { 0x525, 0x525, 0x531, 0x525, 0, 0x527, 0x531, 0, 0x52D, 0, 0x527 };
static s32 gunSeIdTbl[13] = { 0x53B, 0x53D, 0x53F, 0x541, 0x543, 0x545, 0x547, 0x549, 0x54B, 0x54D, 0x54F, 0x551, 0x553 };
static s32 impactSeIdTbl[13] = { 0x555, 0x555, 0x559, 0x557, 0x555, 0x555, 0, 0x555, 0x559, 0x557, 0x55B, 0, 0x559 };

static s32 playerSeIdTbl[12][6] = {
    { 0x1FF, 0x1F9, 0x1F8, 0x200, 0x1F8, 0x1FA },
    { 0x1EB, 0x1E5, 0x1E4, 0x1EC, 0x1E4, 0x1E6 },
    { 0x263, 0x25D, 0x25C, 0x264, 0x25C, 0x25E },
    { 0x2B3, 0x2AD, 0x2AC, 0x2B4, 0x2AC, 0x2AE },
    { 0x28B, 0x285, 0x284, 0x28C, 0x284, 0x286 },
    { 0x1C3, 0x1BD, 0x1BC, 0x1C4, 0x1BC, 0x1BE },
    { 0x29F, 0x299, 0x298, 0x2A0, 0x298, 0x29A },
    { 0x1D7, 0x1D1, 0x1D0, 0x1D8, 0x1D0, 0x1D2 },
    { 0x277, 0x271, 0x270, 0x278, 0x270, 0x272 },
    { 0x23B, 0x235, 0x234, 0x23C, 0x234, 0x236 },
    { 0x2DD, 0x2DD, 0x2DB, 0x2DD, 0x2DB, 0x2DB },
    { 0x2CB, 0x2CA, 0x2C9, 0x2CA, 0x2C9, 0x2C9 },
};

SdMachineTire sdMachineTireTbl[11] = {
    { { 0xBC001E, 0xBC001F, 0xBC001E, 0xBC001F }, { 0, 0, 0 }, 50.0f, 50.0f, 50.0f, 30.0f, 0.0f, 0.0f, 0x0 },
    { { 0xBC0020, 0xBC0021, 0xBC0022, 0xBC0023 }, { 3, 3, -1 }, 50.0f, 40.0f, 60.0f, 35.0f, 0.0f, 0.0f, 0x0 },
    { { 0xBC0024, 0xBC0025, 0xBC0024, 0xBC0025 }, { -3, -3, 0 }, 56.0f, 56.0f, 56.0f, 50.0f, 0.0f, 80.0f, 0x1 },
    { { 0xBC0026, 0xBC0027, 0xBC0026, 0xBC0027 }, { 0, 1, -4 }, 50.0f, 50.0f, 50.0f, 20.0f, 0.0f, 0.0f, 0x0 },
    { { 0xBC0028, 0xBC0029, 0xBC0028, 0xBC0029 }, { 0, -1, -2 }, 50.0f, 50.0f, 50.0f, 28.0f, 0.0f, 0.0f, 0x10 },
    { { 0xBC002A, 0xBC002B, 0xBC002A, 0xBC002B }, { 4, 4, -1 }, 40.0f, 40.0f, 40.0f, 40.0f, 0.0f, 110.0f, 0x1 },
    { { 0xBC002C, 0xBC002D, 0xBC002C, 0xBC002D }, { -4, -4, -1 }, 56.0f, 56.0f, 56.0f, 50.0f, 0.0f, 80.0f, 0x1 },
    { { 0xBC002E, 0xBC002E, 0xBC002E, 0xBC002E }, { -1, -2, 3 }, 30.0f, 90.0f, 90.0f, 80.0f, 0.0f, 80.0f, 0x52 },
    { { 0xBC002F, 0xBC0030, 0xBC002F, 0xBC0030 }, { 0, 0, 0 }, 50.0f, 50.0f, 50.0f, 40.0f, 0.0f, 0.0f, 0x80 },
    { { 0xBC0031, 0xBC0031, 0xBC0031, 0xBC0031 }, { -1, -1, 2 }, 70.0f, 50.0f, 50.0f, 100.0f, 0.0f, 100.0f, 0x52 },
    { { 0xBC0032, 0xBC0033, 0xBC0032, 0xBC0033 }, { 0, 1, 1 }, 50.0f, 50.0f, 50.0f, 28.0f, 0.0f, 0.0f, 0x20 },
};

SdMachineBody sdMachineBodyTbl[11] = {
    { 0xBC0034, 0, 0, 0, 120.0f, 180.0f, 2 },
    { 0xBC0035, 2, -2, 0, 130.0f, 220.0f, 4 },
    { 0xBC0036, 0, 4, 0, 125.0f, 180.0f, 1 },
    { 0xBC0037, 3, 1, 0, 90.0f, 240.0f, 2 },
    { 0xBC0038, 0, 2, 1, 90.0f, 180.0f, 1 },
    { 0xBC0039, -3, 1, 3, 120.0f, 170.0f, 2 },
    { 0xBC003A, 4, -4, 0, 90.0f, 160.0f, 2 },
    { 0xBC003B, 2, -1, 1, 90.0f, 200.0f, 2 },
    { 0xBC003C, -4, 3, 4, 80.0f, 180.0f, 2 },
    { 0xBC003D, 2, 2, 2, 90.0f, 185.0f, 4 },
    { 0xBC003E, -1, 1, 2, 80.0f, 190.0f, 2 },
};

SdMachineGun sdMachineGunTbl[13] = {
    { 0xBC003F, 0xBC004C, 0, -1, 1, 5, 24 },
    { 0xBC0040, 0xBC004D, 3, -1, 1, 9, 6 },
    { 0xBC0041, 0xBC004E, -2, 2, 1, 3, 1 },
    { 0xBC0042, 0xBC004F, -1, 0, 1, 4, 30 },
    { 0xBC0043, 0xBC0050, 0, 1, 2, 4, 18 },
    { 0xBC0044, -1, 0, 2, 1, 2, 1 },
    { 0xBC0045, -1, -1, 3, 1, 1, 1 },
    { 0xBC0046, 0xBC0051, 2, 2, 1, 3, 40 },
    { 0xBC0047, 0xBC0052, -3, 4, 1, 2, 60 },
    { 0xBC0048, 0xBC0053, 0, 1, 1, 4, 18 },
    { 0xBC0049, 0xBC0054, -3, 4, 1, 1, 60 },
    { 0xBC004A, -1, -3, 4, 1, 1, 1 },
    { 0xBC004B, 0xBC0055, -2, 2, 1, 4, 30 },
};

SdBulletParam sdBulletParam[13] = {
    { 1, 5, 5, 2400.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f,
      { 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 10, 8, 1800.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f,
      { 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0 } },
    { 2, 3, 3, 1680.0f, 60.0f, 40.0f, 400.0f, 0.0f, 100.0f,
      { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 4, 5, 180.0f, 0.0f, 30.0f, 200.0f, 90.0f, 100.0f,
      { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 4, 4, 2400.0f, 0.0f, 30.0f, 0.0f, 0.0f, 600.0f,
      { 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 6, 6, 3600.0f, 0.0f, 70.0f, 0.0f, 0.0f, 100.0f,
      { 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 6, 6, 0.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f,
      { 0, 0, 0, 0, 0, 30, 0, 0, 0, 0, 0, 0 } },
    { 0, 3, 15, 3600.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f,
      { 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0 } },
    { 0, 2, 4, 2880.0f, 0.0f, 30.0f, 400.0f, 0.0f, 100.0f,
      { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 7, 4, 300.0f, 0.0f, 30.0f, 300.0f, 60.0f, 100.0f,
      { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 20, 0 } },
    { 0, 2, 3, 2880.0f, 0.0f, 30.0f, 600.0f, 0.0f, 100.0f,
      { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 2, 4, 2880.0f, 0.0f, 40.0f, 0.0f, 0.0f, 100.0f,
      { 0, 0, 0, 8, 0, 0, 0, 0, 12, 0, 0, 0 } },
    { 1, 5, 5, 110.0f, 60.0f, 40.0f, 400.0f, 0.0f, 100.0f,
      { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
};

SdMachineArmor lbl_1_data_DB4[11] = {
    { -1, 0, 0, 0, 0 },
    { -1, 3, 3, -1, 0 },
    { -1, -3, -3, 0, 0 },
    { -1, 0, 1, -3, 0 },
    { -1, -1, -2, -2, 0 },
    { -1, 4, 4, -1, 0 },
    { -1, -4, -4, -1, 0 },
    { -1, 1, 1, -4, 0 },
    { -1, 0, 0, 0, 0 },
    { -1, -2, 2, -1, 0 },
    { -1, 1, 2, -3, 1 },
};

static s32 playerModelTbl[12] = {
    0xBC0012, 0xBC0013, 0xBC0014, 0xBC0015, 0xBC0016, 0xBC0017,
    0xBC0018, 0xBC0019, 0xBC001A, 0xBC001B, 0xBC001C, 0xBC001D,
};
const char *sdMachineHookTbl[17] = {
    "itemhook_a", "itemhook_b", "itemhook_e", "itemhook_f", "itemhook_m", "itemhook_n",
    "itemhook_gf", "itemhook_v", "itemhook_w", "itemhook_x", "itemhook_w2", "itemhook_x2",
    "itemhook_z", "itemhook_t1", "itemhook_t2", "itemhook_t3", "itemhook_t4",
};
static float machineYOfsTbl[11] = { -22.0f, -38.0f, -26.0f, -33.0f, 0.0f, 0.0f, 0.0f, -16.0f, -15.0f, -38.0f, -22.0f };
static const char *sdMachineTireHookTbl[3] = { "chn_tl", "chn_tr", "chn_hover" };

#define SD_CLAMP_PARAM(v) ((v) > 8 ? 8 : ((v) < 1 ? 1 : (v)))
#define TIRE_UNK30(t) ((t)->unk30)

// NONMATCHING: 78.2% - register allocation / stack layout differences only (logic verified against asm)
void SdMachineParamSet(SdMachine *m, s32 tire, s32 body, s32 armor, s32 gun)
{
    m->param[0] = (sdMachineTireTbl[tire].unk10[0] + lbl_1_data_DB4[armor].unk4) + 5;
    m->param[1] = sdMachineTireTbl[tire].unk10[1] + sdMachineBodyTbl[body].unk4 + lbl_1_data_DB4[armor].unk8
        + sdMachineGunTbl[gun].unk8 + 5;
    m->param[2] = sdMachineTireTbl[tire].unk10[2] + lbl_1_data_DB4[armor].unkC + 5;
    m->param[3] = sdMachineBodyTbl[body].unkC + sdMachineGunTbl[gun].unkC + 4;
    m->param[4] = sdMachineBodyTbl[body].unk8 + 5;
    m->param[0] = SD_CLAMP_PARAM(m->param[0]);
    m->param[1] = SD_CLAMP_PARAM(m->param[1]);
    m->param[2] = SD_CLAMP_PARAM(m->param[2]);
    m->param[3] = SD_CLAMP_PARAM(m->param[3]);
    m->param[4] = SD_CLAMP_PARAM(m->param[4]);
}

// NONMATCHING: stack layout of the locals/Vec temporaries (the original spills the Vec* temp to the stack) and register allocation; structdiff 19 Dec: only the temp-pointer copy differs, logic equals the asm
void SdMachineCreate(SdMachine *m)
{
    SdMachineHook *h;
    Mtx mtxA;
    Mtx mtxB;
    Vec tmp;
    Vec v0;
    s32 i;
    s32 j;
    s32 tire;
    s32 armor;
    s32 body;
    s32 gun;
    s32 layout;
    float scale;
    float shScale;
    SdGunMount *mt;
    SdBullet *b;
    Vec *pv;

    SdMachineBodyCreate(m->bodyNo, &m->bodyMdl);
    SdMachineTireCreate(m->tireNo, m->tireMdl);
    SdMachineGunCreate(m->gunNo, &m->gunMdl);
    SdMachineCharCreate(m->charNo, &m->charMdl);
    SdMachineHookSet(m->tireNo, m->bodyMdl, m->tireMdl, m->gunMdl, m->charMdl);
    m->enemy = &sys->machine[m->side ^ 1];
    tire = m->tireNo;
    if (tire == 8) {
        if (rand8() % 100 < 30) {
            tire = 0;
        } else {
            tire = randomTireTbl[rand8() % 7];
        }
    }
    armor = m->armorNo;
    if (armor == 8) {
        if (rand8() % 100 < 25) {
            armor = 0;
        } else {
            armor = lbl_1_data_154[rand8() % 9];
        }
    }
    gun = m->gunNo;
    body = m->bodyNo;
    m->param[0] = sdMachineTireTbl[tire].unk10[0] + lbl_1_data_DB4[armor].unk4 + 5;
    m->param[1] = sdMachineTireTbl[tire].unk10[1] + sdMachineBodyTbl[body].unk4 + lbl_1_data_DB4[armor].unk8
        + sdMachineGunTbl[gun].unk8 + 5;
    m->param[2] = sdMachineTireTbl[tire].unk10[2] + lbl_1_data_DB4[armor].unkC + 5;
    m->param[3] = sdMachineBodyTbl[body].unkC + sdMachineGunTbl[gun].unkC + 4;
    m->param[4] = sdMachineBodyTbl[body].unk8 + 5;
    m->param[0] = SD_CLAMP_PARAM(m->param[0]);
    m->param[1] = SD_CLAMP_PARAM(m->param[1]);
    m->param[2] = SD_CLAMP_PARAM(m->param[2]);
    m->param[3] = SD_CLAMP_PARAM(m->param[3]);
    m->param[4] = SD_CLAMP_PARAM(m->param[4]);
    m->hp = m->param[4] * 4;
    m->unk360 = sdMachineTireTbl[m->tireNo].hookOfs2;
    m->unk364 = sdMachineTireTbl[m->tireNo].unk24;
    m->unk368 = sdMachineTireTbl[m->tireNo].flags;
    m->unk39C = lbl_1_data_DB4[m->armorNo].unk10;
    if (m->tireNo == 8) {
        if (tire == 4) {
            m->unk368 = 0x10;
        }
        if (tire == 10) {
            m->unk368 = 0x20;
        }
    }
    if (m->armorNo == 8 && armor == 10) {
        m->unk39C = 1;
    }
    layout = m->unk368 & 0xF;
    m->unk358 = sdMachineBodyTbl[m->bodyNo].unk10;
    m->unk354 = sdMachineTireTbl[m->tireNo].hookOfs;
    if (layout == 2) {
        m->unk354 = m->unk354 - machineYOfsTbl[m->bodyNo];
    }
    m->unk35C = sdMachineBodyTbl[m->bodyNo].unk14;
    m->hookNum = sdMachineBodyTbl[m->bodyNo].unk18;
    m->gunNum = sdMachineGunTbl[m->gunNo].unk10;
    m->bulletNum = sdMachineGunTbl[m->gunNo].unk14;
    m->unk20C = sdMachineGunTbl[m->gunNo].unk18;
    Hu3DModelCameraSet(m->bodyMdl, 3);
    Hu3DModelLayerSet(m->bodyMdl, 1);
    Hu3DModelAttrSet(m->bodyMdl, 0x40000041);
    if (m->bodyNo == 6 || m->bodyNo == 4 || m->bodyNo == 1 || m->bodyNo == 7 || m->bodyNo == 0) {
        Hu3DModelAttrReset(m->bodyMdl, 0x40000082);
        Hu3DMotionSpeedSet(m->bodyMdl, 0.0f);
        Hu3DMotionShapeSpeedSet(m->bodyMdl, 0.0f);
    }
    {
        Vec far = { 10000.0f, 10000.0f, 10000.0f };
        pv = &far;
        m->tirePos[3] = *pv;
    }
    m->tirePos[2] = m->tirePos[3];
    m->tirePos[1] = m->tirePos[2];
    m->tirePos[0] = m->tirePos[1];
    m->hookP = HuMemDirectMallocNum(HEAP_HEAP, m->hookNum * 0x10, HU_MEMNUM_OVL);
    memset(m->hookP, 0, m->hookNum * 0x10);
    m->fxP = HuMemDirectMallocNum(HEAP_HEAP, 0x110, HU_MEMNUM_OVL);
    memset(m->fxP, 0, 0x110);
    for (i = 0; i < m->hookNum; i++) {
        h = &m->hookP[i];
        Hu3DModelObjPosGet(m->bodyMdl, sdMachineHookTbl[i + 8], &h->pos);
        PSVECSubtract(&h->pos, &m->pos, &h->pos);
    }
    for (i = 0; i < 4; i++) {
        m->unk170[i] = 0.0f;
        if (layout == 0) {
            m->tireObj[i] = Hu3DModelObjPtrGet(m->tireMdl[i], sdMachineTireHookTbl[i % 2]);
            Hu3DModelObjMtxGet(m->bodyMdl, sdMachineHookTbl[i], mtxA);
            Hu3DModelObjMtxGet(m->tireMdl[i], sdMachineTireHookTbl[i % 2], mtxB);
            if (m->tireNo == 6) {
                Hu3DModelAttrSet(m->tireMdl[i], 0x40000040);
            }
        } else if (layout == 1) {
            if (i >= 2) {
                continue;
            }
            Hu3DModelAttrSet(m->tireMdl[i], 0x40000041);
            Hu3DMotionShapeSpeedSet(m->tireMdl[i], 0.0f);
            Hu3DMotionSpeedSet(m->tireMdl[i], 0.0f);
            Hu3DModelObjMtxGet(m->bodyMdl, sdMachineHookTbl[i + 4], mtxA);
            if (m->tireNo != 5) {
                Hu3DModelObjMtxGet(m->tireMdl[i], sdMachineTireHookTbl[i % 2], mtxB);
            } else {
                PSMTXIdentity(mtxB);
            }
        } else {
            if (i >= 1) {
                continue;
            }
            Hu3DModelAttrSet(m->tireMdl[i], 0x40000040);
            Hu3DModelObjMtxGet(m->bodyMdl, sdMachineHookTbl[7], mtxA);
            Hu3DModelObjMtxGet(m->tireMdl[i], sdMachineTireHookTbl[2], mtxB);
        }
        Hu3DModelCameraSet(m->tireMdl[i], 3);
        Hu3DModelLayerSet(m->tireMdl[i], 1);
        if (m->tireNo == 9) {
            Hu3DModelAttrSet(m->tireMdl[i], 0x40000001);
        }
        PSMTXConcat(mtxA, mtxB, mtxA);
        {
            Vec zero = { 0.0f, 0.0f, 0.0f };
            tmp = zero;
        }
        tmp.x = mtxA[0][3];
        tmp.y = mtxA[1][3];
        tmp.z = mtxA[2][3];
        m->tirePos[i] = tmp;
        if (m->tirePos[i].x < 20.0f && m->tirePos[i].x > -20.0f) {
            if (i % 2 != 0) {
                m->tirePos[i].x = -20.0f;
            } else {
                m->tirePos[i].x = 20.0f;
            }
        }
    }
    if (layout == 0) {
        m->tirePos[1].x = m->tirePos[1].x - sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[0].x = -m->tirePos[1].x;
        m->tirePos[2].x = m->tirePos[0].x;
        m->tirePos[3].x = m->tirePos[1].x;
        m->tirePos[0].y = m->tirePos[1].y;
        m->tirePos[2].y = m->tirePos[3].y;
    } else if (layout == 1) {
        m->tirePos[0].y = m->tirePos[1].y;
        m->tirePos[2] = m->tirePos[0];
        m->tirePos[3] = m->tirePos[1];
        m->tirePos[0].x = m->tirePos[0].x + sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[0].z = TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
        m->tirePos[1].x = m->tirePos[1].x - sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[1].z = TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
        m->tirePos[2].x = m->tirePos[2].x + sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[2].z = -TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
        m->tirePos[3].x = m->tirePos[3].x - sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[3].z = -TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
    } else if (layout == 2) {
        m->tirePos[3] = m->tirePos[0];
        m->tirePos[2] = m->tirePos[3];
        m->tirePos[1] = m->tirePos[2];
        m->tirePos[0].x = sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[0].z = TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
        m->tirePos[1].x = -sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[1].z = TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
        m->tirePos[2].x = sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[2].z = -TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
        m->tirePos[3].x = -sdMachineTireTbl[m->tireNo].unk28;
        m->tirePos[3].z = -TIRE_UNK30(&sdMachineTireTbl[m->tireNo]);
    }
    v0.x = m->tirePos[0].x;
    v0.y = m->tirePos[0].y;
    v0.z = m->tirePos[0].z;
    v0.y = 0.0f;
    scale = PSVECMag(&v0);
    if (scale > m->unk358) {
        m->unk358 = scale;
    }
    Hu3DModelObjMtxGet(m->bodyMdl, sdMachineHookTbl[6], mtxA);
    Hu3DModelAttrSet(m->gunMdl, 0x40000082);
    Hu3DModelLayerSet(m->gunMdl, 1);
    Hu3DModelCameraSet(m->gunMdl, 3);
    if (m->gunNo == 10 || m->gunNo == 4) {
        Hu3DModelAttrReset(m->gunMdl, 0x40000002);
        Hu3DModelAttrSet(m->gunMdl, 0x40000001);
    }
    m->unk3AC = -1;
    Hu3DModelCameraSet(m->charMdl, 3);
    Hu3DModelLayerSet(m->charMdl, 1);
    m->mount = HuMemDirectMallocNum(HEAP_HEAP, m->gunNum * 0x44, HU_MEMNUM_OVL);
    memset(m->mount, 0, m->gunNum * 0x44);
    for (i = 0; i < m->gunNum; i++) {
        mt = &m->mount[i];
        if (m->gunNo != 11) {
            Hu3DModelObjMtxGet(m->gunMdl, sdMachineHookTbl[i + 13], mtxB);
        } else {
            PSMTXIdentity(mtxB);
        }
        PSMTXConcat(mtxA, mtxB, mt->mtx);
        mt->bullet = HuMemDirectMallocNum(HEAP_HEAP, m->bulletNum * 0x140, HU_MEMNUM_OVL);
        memset(mt->bullet, 0, m->bulletNum * 0x140);
        for (j = 0; j < m->bulletNum; j++) {
            b = &mt->bullet[j];
            b->model = b->shadow = b->hookModel = -1;
            b->motionA = b->motionB = -1;
            b->owner = m;
            b->mount = mt;
            b->param = &sdBulletParam[m->gunNo];
            if (m->gunNo != 6 && m->gunNo != 11) {
                if ((u32)(sdMachineGunTbl[m->gunNo].bulletDataNum + 0x10000) != 0xFFFF) {
                    if (m->gunNo == 4 || m->gunNo == 1) {
                        if (i == 0 && j == 0) {
                            b->model = Hu3DModelCreate(HuDataSelHeapReadNum(sdMachineGunTbl[m->gunNo].bulletDataNum, HU_MEMNUM_OVL, HEAP_MODEL));
                        }
                    } else {
                        b->model = Hu3DModelCreate(HuDataSelHeapReadNum(sdMachineGunTbl[m->gunNo].bulletDataNum, HU_MEMNUM_OVL, HEAP_MODEL));
                    }
                    if (b->model != -1) {
                        Hu3DModelCameraSet(b->model, 3);
                        Hu3DModelLayerSet(b->model, 3);
                        Hu3DModelAttrSet(b->model, 1);
                    }
                    if (m->gunNo == 2 || m->gunNo == 12) {
                        Hu3DModelAttrSet(b->model, 0x40000001);
                        b->hookModel = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC006C, HU_MEMNUM_OVL, HEAP_MODEL));
                        Hu3DModelHookSet(b->model, "itemhook_c", b->hookModel);
                        Hu3DModelAttrSet(b->hookModel, 1);
                        Hu3DModelAttrSet(b->hookModel, 0x40000001);
                        Hu3DModelLayerSet(b->hookModel, 3);
                        Hu3DModelCameraSet(b->hookModel, 3);
                        if (m->gunNo == 2) {
                            Hu3DModelScaleSet(b->hookModel, 1.5f, 1.5f, 1.5f);
                            b->motionA = Hu3DJointMotion(b->model, HuDataSelHeapReadNum(0xBC0056, HU_MEMNUM_OVL, HEAP_MODEL));
                            b->motionB = Hu3DJointMotion(b->model, HuDataSelHeapReadNum(0xBC0057, HU_MEMNUM_OVL, HEAP_MODEL));
                        } else {
                            Hu3DModelScaleSet(b->hookModel, 1.0f, 1.0f, 1.0f);
                            b->motionA = Hu3DJointMotion(b->model, HuDataSelHeapReadNum(0xBC0058, HU_MEMNUM_OVL, HEAP_MODEL));
                            b->motionB = Hu3DJointMotion(b->model, HuDataSelHeapReadNum(0xBC0059, HU_MEMNUM_OVL, HEAP_MODEL));
                        }
                        Hu3DMotionSet(b->model, b->motionA);
                    }
                }
                if (m->gunNo != 7) {
                    b->shadow = Hu3DModelLink(sys->shadowMdl);
                    Hu3DModelShadowSet(b->shadow);
                    Hu3DModelCameraSet(b->shadow, 3);
                    Hu3DModelScaleSet(b->shadow, 0.4f, 0.4f, 0.4f);
                    Hu3DModelLayerSet(b->shadow, 3);
                    Hu3DModelAttrSet(b->shadow, 1);
                    Hu3DModelAttrSet(b->shadow, 8);
                }
            }
        }
    }
    shScale = (2.0f * m->unk358) / 100.0f;
    m->shadowMdl = Hu3DModelLink(sys->shadowMdl);
    Hu3DModelShadowSet(m->shadowMdl);
    Hu3DModelScaleSet(m->shadowMdl, shScale, 1.0f, shScale);
    Hu3DModelLayerSet(m->shadowMdl, 3);
    Hu3DModelCameraSet(m->shadowMdl, 3);
    Hu3DModelAttrReset(m->shadowMdl, 1);
    Hu3DModelAttrSet(m->shadowMdl, 8);
    if (sys->bulletHook == -1) {
        if (m->gunNo == 4 || m->enemy->gunNo == 4 || m->gunNo == 1 || m->enemy->gunNo == 1) {
            sys->bulletHook = Hu3DHookFuncCreate(SdBulletDraw);
            Hu3DModelCameraSet(sys->bulletHook, 3);
            Hu3DModelLayerSet(sys->bulletHook, 3);
        }
    } else if (m->gunNo != 4 && m->enemy->gunNo != 4 && m->gunNo != 1 && m->enemy->gunNo != 1) {
        Hu3DModelKill(sys->bulletHook);
        sys->bulletHook = -1;
    }
    Hu3DData[m->bodyMdl].pos.y = m->unk354;
    SdMachineFxStart(m);
}

// NONMATCHING: the original passes the machine in r3 to SdSprKill (K&R-style call of a void function: harmless extra argument)
void SdMachineKill(SdMachine *m)
{
    s32 i;

    SdMachineFxStop(m);
    SdMachineParticleKill();
    SdSprKill();
    if (m->hookP) {
        HuMemDirectFree(m->hookP);
    }
    if (m->fxP) {
        HuMemDirectFree(m->fxP);
    }
    m->hookP = NULL;
    m->fxP = NULL;
    Hu3DModelKill(m->shadowMdl);
    Hu3DModelHookReset(m->bodyMdl);
    Hu3DModelKill(m->bodyMdl);
    for (i = 0; i < 4; i++) {
        if (m->tireMdl[i] != -1) {
            Hu3DModelKill(m->tireMdl[i]);
        }
    }
    if (m->unk3AC != -1) {
        Hu3DModelKill(m->unk3AC);
    }
    Hu3DModelKill(m->gunMdl);
    Hu3DModelKill(m->charMdl);
    SdMachineDestroy(m);
}

// NONMATCHING: 98.6% - register allocation / stack layout differences only (logic verified against asm)
void SdMachineDestroy(SdMachine *m)
{
    s32 i;
    s32 j;
    SdBullet *b;

    for (i = 0; i < m->gunNum; i++) {
        for (j = 0; j < m->bulletNum; j++) {
            b = &m->mount[i].bullet[j];
            if (b->motionA != -1) {
                Hu3DMotionSet(b->model, -1);
                Hu3DMotionKill(b->motionA);
                Hu3DMotionKill(b->motionB);
                b->motionA = b->motionB = -1;
            }
            if (b->hookModel != -1) {
                Hu3DModelHookReset(b->model);
                Hu3DModelKill(b->hookModel);
            }
            if (b->model != -1) {
                Hu3DModelKill(b->model);
            }
            if (b->shadow != -1) {
                Hu3DModelKill(b->shadow);
            }
        }
        HuMemDirectFree(m->mount[i].bullet);
    }
    HuMemDirectFree(m->mount);
}

static Vec SdMachineFwdGet(SdMachine *m)
{
    Vec v = { 0.0f, 0.0f, 0.0f };

    v.x = m->mtx[0][2];
    v.y = m->mtx[1][2];
    v.z = m->mtx[2][2];
    return v;
}

// NONMATCHING: hidden Vec-return temp pointer / register allocation only (structdiff 19 Dec: logic equals the asm)
void SdSprCreate(void)
{
    Vec out;
    Vec fp;
    Vec rp;
    SdSprWork *w;
    SdMachine *m;
    s16 *p;
    s32 side;
    s32 i;
    s32 j;
    s32 k;
    s32 lim;

    w = &sys->spr;
    w->frame = w->hidden = 0;
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        side = m->side;
        w->posSpr[side] = espEntry(0xBC0095, 0, 0);
        SD_WS(w->posSpr[side], PORT_WSA_CENTRE);
        espDrawNoSet(w->posSpr[side], 0);
        espBankSet(w->posSpr[side], (s16)(side * 2));
        espScaleSet(w->posSpr[side], 0.5f, 0.5f);
        espPriSet(w->posSpr[side], 0x1D0);
        ScoreSprPosGet(&out, m->pos);
        espPosSet(w->posSpr[side], out.x, out.y);
        out = SdMachineFwdGet(m);
        espZRotSet(w->posSpr[side], (float)-(180.0 * (atan2((double)out.x, (double)out.z) / 3.141592653589793)));
        if (sys->mode == 0) {
            for (j = 0; j < 8; j++) {
                w->hpSpr[side][j] = espEntry(0xBC0096, 0, 0);
                SD_WS(w->hpSpr[side][j], side == 0 ? PORT_WSA_HUD_L : PORT_WSA_CENTRE);
                espDrawNoSet(w->hpSpr[side][j], 0);
                lim = m->hp - j * 4;
                if (lim > 0) {
                    espBankSet(w->hpSpr[side][j], 0);
                } else {
                    espBankSet(w->hpSpr[side][j], 3);
                    espDispOff(w->hpSpr[side][j]);
                }
                espPriSet(w->hpSpr[side][j], 0x1E0);
                espScaleSet(w->hpSpr[side][j], 0.6f, 0.6f);
                espPosSet(w->hpSpr[side][j], 32.0f + (316.0f * (float)side) + (28.0f * (float)j), 56.0f);
            }
        }
        w->bulletSpr[side] = HuMemDirectMallocNum(HEAP_HEAP, m->bulletNum * (m->gunNum * 2), HU_MEMNUM_OVL);
        for (j = 0; j < m->gunNum; j++) {
            for (k = 0; k < m->bulletNum; k++) {
                p = &w->bulletSpr[side][k + j * m->bulletNum];
                *p = espEntry(0xBC0095, 0, 0);
                SD_WS(*p, PORT_WSA_CENTRE);
                espDrawNoSet(*p, 0);
                espBankSet(*p, (s16)(side * 2 + 1));
                espDispOff(*p);
                espPriSet(*p, 0x1D0);
                espScaleSet(*p, 0.25f, 0.25f);
            }
        }
    }
    w->centerSpr = espEntry(0xBC009C, 0, 0);
    SD_WS(w->centerSpr, PORT_WSA_SPREAD);
    espDrawNoSet(w->centerSpr, 0);
    espPriSet(w->centerSpr, 0x1F0);
    espPosSet(w->centerSpr, 288.0f, 240.0f);
    if (sys->mode == 1) {
        w->flagSpr = espEntry(0xBC009A, 0, 0);
        SD_WS(w->flagSpr, PORT_WSA_CENTRE);
        espDrawNoSet(w->flagSpr, 0);
        espScaleSet(w->flagSpr, 0.5f, 0.5f);
        espPriSet(w->flagSpr, 0x1D0);
        SdFlagPosGet(&fp);
        ScoreSprPosGet(&out, fp);
        espPosSet(w->flagSpr, out.x, out.y);
        espDispOff(w->flagSpr);
    }
    if (sys->mode == 2) {
        w->rabbitSpr = espEntry(0xBC009B, 0, 0);
        SD_WS(w->rabbitSpr, PORT_WSA_CENTRE);
        espDrawNoSet(w->rabbitSpr, 0);
        espScaleSet(w->rabbitSpr, 0.5f, 0.5f);
        espPriSet(w->rabbitSpr, 0x1D0);
        SdRabbitPosGet(&rp);
        ScoreSprPosGet(&out, rp);
        espPosSet(w->rabbitSpr, out.x, out.y);
        espDispOff(w->rabbitSpr);
    }
    MapSprCreate();
}

static void MapSprCreate(void)
{
    SdSprWork *w;

    w = &sys->spr;
    if (sys->stage == 0) {
        w->mapSpr = espEntry(0xBC0098, 0, 0);
    } else if (sys->stage == 7) {
        w->mapSpr = espEntry(0xBC0099, 0, 0);
    } else {
        w->mapSpr = espEntry(0xBC0097, 0, 0);
    }
    SD_WS(w->mapSpr, PORT_WSA_CENTRE);
    espDrawNoSet(w->mapSpr, 0);
    espPriSet(w->mapSpr, 0x1E0);
    espPosSet(w->mapSpr, 288.0f, 360.0f);
    espScaleSet(w->mapSpr, 0.5f, 0.5f);
}

static void MapSprKill(void)
{
    SdSprWork *w;

    w = &sys->spr;
    espKill(w->mapSpr);
}

// NONMATCHING: hidden Vec-return temp pointer / register allocation only (structdiff 19 Dec: logic equals the asm)
void SdHpSprCreate(void)
{
    Vec out;
    SdSprWork *w;
    SdMachine *m;
    s32 side;
    s32 i;
    s32 j;
    s32 k;
    s32 lim;

    w = &sys->spr;
    espDispOff(w->mapSpr);
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        side = m->side;
        espDispOff(w->posSpr[side]);
        for (j = 0; j < 3; j++) {
            w->hitSpr[side][j] = espEntry(0xBC0095, 0, 0);
            SD_WS(w->hitSpr[side][j], PORT_WSA_CENTRE);
            espDrawNoSet(w->hitSpr[side][j], 0);
            espBankSet(w->hitSpr[side][j], (s16)(side * 2));
            espScaleSet(w->hitSpr[side][j], 2.5f, 2.5f);
            espPriSet(w->hitSpr[side][j], 0x1D0);
            ScoreSprPosGet(&out, m->pos);
            espPosSet(w->hitSpr[side][j], out.x, out.y);
            out = SdMachineFwdGet(m);
            espZRotSet(w->hitSpr[side][j], (float)-(180.0 * (atan2((double)out.x, (double)out.z) / 3.141592653589793)));
            espDispOff(w->hitSpr[side][j]);
            espTPLvlSet(w->hitSpr[side][j], 0.1f);
            HuSprAttrSet(espGrpIDGet(), esprite[w->hitSpr[side][j]].memberNo, 0x80);
        }
        if (sys->mode == 0) {
            for (j = 0; j < 8; j++) {
                espDispOff(w->hpSpr[side][j]);
                lim = m->hp - j * 4;
                for (k = 0; k < 3; k++) {
                    w->hitHpSpr[side][j][k] = espEntry(0xBC0096, 0, 0);
                    SD_WS(w->hitHpSpr[side][j][k], side == 0 ? PORT_WSA_HUD_L : PORT_WSA_CENTRE);
                    espDrawNoSet(w->hitHpSpr[side][j][k], 0);
                    if (lim > 0) {
                        espBankSet(w->hitHpSpr[side][j][k], 0);
                    } else {
                        espBankSet(w->hitHpSpr[side][j][k], 3);
                        espDispOff(w->hitHpSpr[side][j][k]);
                    }
                    espPriSet(w->hitHpSpr[side][j][k], 0x1E0);
                    espScaleSet(w->hitHpSpr[side][j][k], 2.5f, 2.5f);
                    espPosSet(w->hitHpSpr[side][j][k], 32.0f + (316.0f * (float)side) + (28.0f * (float)j), 56.0f);
                    espDispOff(w->hitHpSpr[side][j][k]);
                    HuSprAttrSet(espGrpIDGet(), esprite[w->hitHpSpr[side][j][k]].memberNo, 0x80);
                }
            }
        }
    }
}

// NONMATCHING: 92.4% - register allocation / stack layout differences only (logic verified against asm)
static void ScoreSprPosGet(Vec *dst, Vec src)
{
    Vec out;
    float scale;
    float tmp;

    if (sys->stage == 0) {
        out.x = 288.0 + (64.0f * src.x) / 2400.0;
        out.y = 360.0 + (64.0f * src.z) / 2400.0;
    } else if (sys->stage == 7) {
        out.x = 288.0f + (64.0f * src.x) / 3540.0f;
        out.y = 360.0f + (72.0f * src.z) / 3540.0f;
    } else {
        SdStageSprPosGet(&tmp, &scale);
        out.x = 288.0f + (64.0f * src.x) / scale;
        out.y = 360.0f + (64.0f * src.z) / scale;
    }
    *dst = out;
}

void SdSprKill(void)
{
    SdSprWork *w;
    SdMachine *m;
    s16 *p;
    s32 side;
    s32 i;
    s32 j;
    s32 k;

    w = &sys->spr;
    if (sys->mode == 1) {
        espKill(w->flagSpr);
    }
    if (sys->mode == 2) {
        espKill(w->rabbitSpr);
    }
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        side = m->side;
        espKill(w->posSpr[side]);
        if (sys->mode == 0) {
            for (j = 0; j < 8; j++) {
                espKill(w->hpSpr[side][j]);
            }
        }
        for (j = 0; j < m->gunNum; j++) {
            for (k = 0; k < m->bulletNum; k++) {
                p = &w->bulletSpr[side][k + j * m->bulletNum];
                espKill(*p);
            }
        }
        HuMemDirectFree(w->bulletSpr[side]);
    }
    MapSprKill();
    espKill(w->centerSpr);
}

void SdHpSprKill(void)
{
    SdSprWork *w;
    SdMachine *m;
    s32 side;
    s32 i;
    s32 j;
    s32 k;

    w = &sys->spr;
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        side = m->side;
        for (j = 0; j < 3; j++) {
            espKill(w->hitSpr[side][j]);
            w->hitSpr[side][j] = -1;
        }
        if (sys->mode == 0) {
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 3; k++) {
                    espKill(w->hitHpSpr[side][j][k]);
                    w->hitHpSpr[side][j][k] = -1;
                }
            }
        }
    }
}

void SdSprScissorUpdate(s16 espId, s32 cam)
{
    HuSprScissorSet(espGrpIDGet(), esprite[espId].memberNo, Hu3DCamera[cam].scissorX, Hu3DCamera[cam].scissorY,
        Hu3DCamera[cam].scissorW, Hu3DCamera[cam].scissorH);
}

// NONMATCHING: hidden Vec-return temp pointer / register allocation only (structdiff 19 Dec: logic equals the asm)
void SdSprUpdate(void)
{
    Vec sp;
    Vec fp;
    Vec rp;
    SdSprWork *w;
    SdMachine *m;
    SdBullet *b;
    s16 *p;
    s32 side;
    s32 i;
    s32 j;
    s32 k;
    s32 hp;

    w = &sys->spr;
    if (MgSeqModeGet() >= 5 && w->hidden == 0) {
        w->frame = w->frame + 1;
        w->frame = w->frame % 600;
        for (i = 0; i < 2; i++) {
            m = &sys->machine[i];
            side = m->side;
            ScoreSprPosGet(&sp, m->pos);
            espPosSet(w->posSpr[side], sp.x, sp.y);
            sp = SdMachineFwdGet(m);
            espZRotSet(w->posSpr[side], (float)-(180.0 * (atan2((double)sp.x, (double)sp.z) / 3.141592653589793)));
            if (sys->mode == 0) {
                for (j = 0; j < 8; j++) {
                    hp = m->hp - j * 4;
                    if (hp > 0) {
                        espDispOn(w->hpSpr[side][j]);
                        if (hp >= 4) {
                            espBankSet(w->hpSpr[side][j], 0);
                        } else {
                            espBankSet(w->hpSpr[side][j], (s16)(4 - hp % 4));
                        }
                    } else {
                        espDispOff(w->hpSpr[side][j]);
                    }
                }
            }
            for (j = 0; j < m->gunNum; j++) {
                for (k = 0; k < m->bulletNum; k++) {
                    b = &m->mount[j].bullet[k];
                    p = &w->bulletSpr[side][k + j * m->bulletNum];
                    if (b->state == 0) {
                        espDispOff(*p);
                    } else if (m->gunNo == 6 || m->gunNo == 11) {
                        espDispOff(*p);
                    } else {
                        sp = b->pos;
                        espDispOn(*p);
                        ScoreSprPosGet(&sp, sp);
                        espPosSet(*p, sp.x, sp.y);
                    }
                }
            }
        }
        if (sys->mode == 1) {
            if (SdFlagCheck() != 0) {
                SdFlagPosGet(&fp);
                ScoreSprPosGet(&sp, fp);
                espPosSet(w->flagSpr, sp.x, sp.y);
                espDispOn(w->flagSpr);
            } else {
                espDispOff(w->flagSpr);
            }
        }
        if (sys->mode == 2) {
            if (SdRabbitCheck() != 0) {
                SdRabbitPosGet(&rp);
                ScoreSprPosGet(&sp, rp);
                espPosSet(w->rabbitSpr, sp.x, sp.y);
                espDispOn(w->rabbitSpr);
                return;
            }
            espDispOff(w->rabbitSpr);
        }
    }
}

void SdSprHideAll(void)
{
    s32 i;
    SdSprWork *w;
    s32 j;

    w = &sys->spr;
    w->hidden = 1;
    for (i = 0; i < 2; i++) {
        espDispOff(w->posSpr[i]);
    }
    espDispOff(w->mapSpr);
    if (sys->mode == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                if (w->hpSpr[i][j] != -1) {
                    espDispOff(w->hpSpr[i][j]);
                }
            }
        }
        return;
    }
    if (sys->mode == 1) {
        SdFlagSprDispOff();
        return;
    }
    SdRabbitSprDispOff();
}

// NONMATCHING: 94.6% - register allocation / stack layout differences only (logic verified against asm)
void SdMachineConfigSet(s32 idx)
{
    GWSDMACHINE *g;
    SdMachine *m;
    s32 t;

    g = &GwSdBattle.machine[idx];
    m = &sys->machine[idx];
    if (GwPlayerConf[idx].type != 0 && g->charNo >= 0x20) {
        t = g->charNo - 0x20;
        m->bodyNo = configPartTbl[t + 1].body;
        m->tireNo = configPartTbl[t + 1].tire;
        m->armorNo = configPartTbl[t + 1].armor;
        m->gunNo = configPartTbl[t + 1].gun;
        m->charNo = configPartTbl[t + 1].chara;
        m->com.cpuType = t;
        return;
    }
    if (GwPlayerConf[idx].type != 0) {
        m->com.cpuType = -1;
    }
    m->bodyNo = g->partNo[0];
    m->tireNo = g->partNo[1];
    m->armorNo = g->partNo[2];
    m->gunNo = g->partNo[3];
    m->charNo = g->charNo;
}

void SdMachineEffectCreate(void)
{
    sys->shadowMdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC005A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(sys->shadowMdl, 1);
    sys->impactMdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC006D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(sys->impactMdl, 1);
    Hu3DModelLayerSet(sys->impactMdl, 3);
    Hu3DModelAttrSet(sys->impactMdl, 0x40000001);
    Hu3DMotionAttrSet(Hu3DMotionIDGet(sys->impactMdl), 1);
    sys->mdl1E6 = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC006E, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(sys->mdl1E6, 1);
    Hu3DModelLayerSet(sys->mdl1E6, 3);
    sys->mdl1E8 = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC006F, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(sys->mdl1E8, 1);
    Hu3DModelLayerSet(sys->mdl1E8, 3);
    Hu3DModelAttrSet(sys->mdl1E8, 0x40000001);
    Hu3DMotionAttrSet(Hu3DMotionIDGet(sys->mdl1E8), 1);
    sys->mdl1EA = Hu3DModelCreate(HuDataSelHeapReadNum(0xBC0070, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(sys->mdl1EA, 1);
    Hu3DModelLayerSet(sys->mdl1EA, 3);
}

// NONMATCHING: 75.2% - register allocation / stack layout differences only (logic verified against asm)
void SdMachineParticleCreate(void)
{
    s32 blend[12] = { 1, 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1 };
    SdMachine *m;
    SdBullet *b;
    SdBox *bx;
    SdMachineHook *h;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *pd;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    for (i = 0; i < 12; i++) {
        sys->effAnim[i] = HuSprAnimRead(HuDataSelHeapReadNum(effectFileTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
        sys->effMdl[i] = -1;
        sys->effCnt[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        m = &sys->machine[i];
        memset(m->fxP, 0, 0x110);
        for (j = 0; j < 2; j++) {
            ((s32 (*)[4])m->fxP)[j][0] = sys->effCnt[3];
            sys->effCnt[3] += 30;
            ((s32 (*)[4])m->fxP)[j][1] = sys->effCnt[2];
            sys->effCnt[2] += 30;
            ((s32 (*)[4])m->fxP)[j][2] = sys->effCnt[9];
            sys->effCnt[9] += 30;
            ((s32 (*)[4])m->fxP)[j][3] = sys->effCnt[11];
            sys->effCnt[11] += 30;
        }
        for (j = 0; j < m->gunNum; j++) {
            for (k = 0; k < m->bulletNum; k++) {
                b = &m->mount[j].bullet[k];
                for (n = 0; n < 12; n++) {
                    b->particleOfs[n] = sys->effCnt[n];
                    sys->effCnt[n] += b->param->particleCnt[n];
                }
            }
        }
        for (j = 0; j < m->hookNum; j++) {
            h = &m->hookP[j];
            if (m->bodyNo != 1 && m->bodyNo != 9 && m->bodyNo != 10) {
                h->unk0 = sys->effCnt[3];
                sys->effCnt[3] += 30;
            } else {
                h->unk0 = sys->effCnt[10];
                sys->effCnt[10] += 30;
            }
        }
    }
    if (sys->box) {
        for (i = 0; i < 8; i++) {
            bx = &sys->box[i];
            if (bx->unk14 != -1 && (bx->type == 1 || bx->type == 2)) {
                bx->unk20 = sys->effCnt[3];
                sys->effCnt[3] += 0x30;
                bx->unk24 = sys->effCnt[4];
                sys->effCnt[4] += 0x19;
            }
        }
    }
    if (sys->stage == 7) {
        sys->unkFE8 = sys->effCnt[0];
        sys->effCnt[0] += 0x1FE;
    }
    for (i = 0; i < 12; i++) {
        if (sys->effCnt[i] == 0) {
            sys->effCnt[i] = 1;
        }
        sys->effMdl[i] = Hu3DParticleCreate(sys->effAnim[i], (s16)sys->effCnt[i]);
        par = Hu3DData[sys->effMdl[i]].hookData;
        pd = par->data;
        Hu3DParticleColSet(sys->effMdl[i], 0xFF, 0xFF, 0xFF);
        Hu3DParticleBlendModeSet(sys->effMdl[i], (u8)blend[i]);
        Hu3DParticleHookSet(sys->effMdl[i], SdMachinePartcleHook);
        Hu3DModelLayerSet(sys->effMdl[i], 3);
        Hu3DModelPosSet(sys->effMdl[i], 0.0f, 0.0f, 0.0f);
        Hu3DParticleAnimModeSet(sys->effMdl[i], 0);
        for (j = 0; j < par->maxCnt; j++) {
            pd->time = 0;
            pd->scale = 0.0f;
            pd->cameraBit = 3;
            pd++;
        }
    }
}

void SdMachineParticleKill(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (sys->effMdl[i] != -1) {
            Hu3DModelKill(sys->effMdl[i]);
        }
        sys->effAnim[i] = NULL;
        sys->effMdl[i] = -1;
        sys->effCnt[i] = 0;
    }
}

static void SdMachinePartcleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;

    data = particleP->data;
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * 0x44);
}

// NONMATCHING: 96.5% - register allocation / stack layout differences only (logic verified against asm)
void SdMachineFxStart(SdMachine *m)
{
    m->engineSe = m->slideSe = m->gunSe = m->unk3F0 = -1;
    m->engineSe = HuAudFXPlayVolPan(m->side + engineSeIdTbl[m->armorNo], 0x7F, (s16)((m->side << 5) + 0x30));
    HuAudFXPitchSet(m->engineSe, 0);
    if (lbl_1_data_2B4[m->tireNo] != 0) {
        m->slideSe = HuAudFXPlayVolPan(m->side + lbl_1_data_2B4[m->tireNo], 0, (s16)((m->side << 5) + 0x30));
    }
    if (m->gunNo == 6) {
        m->gunSe = HuAudFXPlayVolPan(m->side + gunSeIdTbl[m->gunNo], 0, (s16)((m->side << 5) + 0x30));
    }
    m->unk3F0 = HuAudFXPlayVolPan(m->side + 0x55F, 0, (s16)((m->side << 5) + 0x30));
}

void SdMachineFxStop(SdMachine *m)
{
    if (m->engineSe != -1) {
        HuAudFXStop(m->engineSe);
    }
    if (m->slideSe != -1) {
        HuAudFXStop(m->slideSe);
    }
    if (m->gunSe != -1) {
        HuAudFXStop(m->gunSe);
    }
    if (m->unk3F0 != -1) {
        HuAudFXStop(m->unk3F0);
    }
}

// NONMATCHING: hidden Vec-return temp pointer / register allocation only (structdiff 19 Dec: logic equals the asm)
void SdMachineFxUpdate(SdMachine *m)
{
    Vec n;
    Vec g;
    float dot;
    float speed;

    if (lbl_1_data_2B4[m->tireNo] != 0) {
        if (m->unk90 != 0) {
            HuAudFXVolSet(m->slideSe, 0);
            return;
        }
        if (m->state != 1 && m->state != 2) {
            HuAudFXVolSet(m->slideSe, 0);
            return;
        }
        speed = PSVECMag(&m->vel);
        if (speed < 1.0f) {
            HuAudFXVolSet(m->slideSe, 0);
            return;
        }
        PSVECNormalize(&m->vel, &n);
        g = SdMachineFwdGet(m);
        dot = PSVECDotProduct(&n, &g);
        if (dot > 0.8f) {
            HuAudFXVolSet(m->slideSe, 0);
            return;
        }
        if (HuAudFXStatusGet(m->slideSe) == 0) {
            m->slideSe = HuAudFXPlayPan(m->side + lbl_1_data_2B4[m->tireNo], (s16)((m->side << 5) + 0x30));
        }
        if (dot < 0.0f) {
            dot = 0.0f;
        }
        if (speed > 10.0f) {
            speed = 10.0f;
        }
        dot = 1.0f - dot;
        speed = speed / 10.0f;
        HuAudFXVolSet(m->slideSe, (s16)(127.0f * ((0.75f * dot) + (0.25f * speed))));
    }
}

void SdMachineFxGunPlay(SdBullet *b)
{
    SdMachine *m;

    m = b->owner;
    if (m->gunNo != 6) {
        HuAudFXPlayVolPan(m->side + gunSeIdTbl[m->gunNo], 0x7F, (s16)((m->side << 5) + 0x30));
    }
}

void SdMachineFxImpactPlay(SdBullet *b)
{
    SdMachine *m;

    m = b->owner;
    if (impactSeIdTbl[m->gunNo] != 0) {
        if (impactSeIdTbl[m->gunNo] == 0x555) {
            SdImpactStart(impactSeIdTbl[m->gunNo], b->pos, 1.0f, 0, 100.0f);
            return;
        }
        SdImpactStart(impactSeIdTbl[m->gunNo], b->pos, 1.0f, 1, b->param->unk18);
    }
}

void SdImpactStart(s32 seId, Vec pos, float vol, s32 vibrate, float range)
{
    SdImpactSet(seId, pos, vol, vibrate, range);
}

void SdImpactSoundStart(s32 seId, Vec pos, float vol)
{
    SdImpactSet(seId, pos, vol, 0, 0.0f);
}

// NONMATCHING: hidden Vec temp pointers (the original copies each (Vec){} through a pointer), stack layout, one re-computed array index; structdiff 19 Dec: logic equals the asm
static void SdImpactSet(s32 seId, Vec pos, float vol, s32 vibrate, float range)
{
    Mtx camMtx[2];
    Vec scr;
    Vec up;
    Vec right;
    Vec tv;
    float f1;
    float f2;
    s32 i;
    s32 c;
    SdImpact *imp;

    PSVECSubtract(&Hu3DCamera[0].target, &Hu3DCamera[0].pos, &scr);
    MathPlaneRotMtxGet(&scr, &Hu3DCamera[0].up, camMtx[0], 0.0f);
    PSVECSubtract(&Hu3DCamera[1].target, &Hu3DCamera[1].pos, &scr);
    MathPlaneRotMtxGet(&scr, &Hu3DCamera[1].up, camMtx[1], 0.0f);
    for (i = 0; i < 30; i++) {
        imp = &sys->impact[i];
        if (imp->active != 0) {
            continue;
        }
        imp->active = 1;
        imp->timer = 0;
        imp->vibrate = vibrate;
        for (c = 0; c < 2; c++) {
            imp->seId[c] = 0;
            SdScreenPosGet(&pos, (s16)sdCameraBitTbl[c], &scr);
            scr.x = 2.0f * (scr.x - 144.0f);
            if (scr.x < 0.0f || scr.x > 576.0f || scr.y < 0.0f || scr.y > 480.0f || scr.z > 0.0f) {
                if (range != 0.0f) {
                    Vec z0 = { 0.0f, 0.0f, 0.0f };
                    tv = z0;
                    up = tv;
                    right = tv;
                    if (scr.x < 0.0f) {
                        Vec z1 = { 0.0f, 0.0f, 0.0f };
                        tv = z1;
                        tv.x = camMtx[c][0][0];
                        tv.y = camMtx[c][1][0];
                        tv.z = camMtx[c][2][0];
                        right = tv;
                        PSVECScale(&right, &right, -1.0f);
                    } else if (scr.x > 576.0f) {
                        Vec z2 = { 0.0f, 0.0f, 0.0f };
                        tv = z2;
                        tv.x = camMtx[c][0][0];
                        tv.y = camMtx[c][1][0];
                        tv.z = camMtx[c][2][0];
                        right = tv;
                    }
                    if (scr.y > 480.0f || scr.z > 0.0f) {
                        Vec z3 = { 0.0f, 0.0f, 0.0f };
                        tv = z3;
                        tv.x = camMtx[c][0][1];
                        tv.y = camMtx[c][1][1];
                        tv.z = camMtx[c][2][1];
                        up = tv;
                    } else if (scr.y < 0.0f) {
                        Vec z4 = { 0.0f, 0.0f, 0.0f };
                        tv = z4;
                        tv.x = camMtx[c][0][1];
                        tv.y = camMtx[c][1][1];
                        tv.z = camMtx[c][2][1];
                        up = tv;
                        PSVECScale(&up, &up, -1.0f);
                    }
                    PSVECAdd(&right, &up, &right);
                    if (PSVECMag(&right) == 0.0f) {
                        Vec o = { 1.0f, 1.0f, 1.0f };
                        right = o;
                    }
                    PSVECNormalize(&right, &right);
                    PSVECScale(&right, &right, range);
                    PSVECAdd(&right, &pos, &right);
                    SdScreenPosGet(&right, (s16)sdCameraBitTbl[c], &right);
                    right.x = 2.0f * (right.x - 144.0f);
                    if (!(right.x < 0.0f) && !(right.x > 576.0f) && !(right.y < 0.0f) && !(right.y > 480.0f)
                        && !(right.z > 0.0f)) {
                        goto inScreen;
                    }
                }
            } else {
inScreen:
                scr.x = 0.5f * (scr.x + (576.0f * (float)c));
                if (scr.x > 576.0f) {
                    f1 = 576.0f;
                } else {
                    if (scr.x < 0.0f) {
                        f2 = 0.0f;
                    } else {
                        f2 = scr.x;
                    }
                    f1 = f2;
                }
                scr.x = f1;
                imp->seId[c] = seId + c;
                imp->pan[c] = (s16)((127.0f * scr.x) / 576.0f);
                PSVECSubtract(&Hu3DCamera[c].pos, &pos, &scr);
                f1 = PSVECMag(&scr);
                imp->delay[c] = (s16)(f1 / 555.55554f);
                imp->vol[c] = (s16)(32.0f + (96.0f - ((63.0f * f1) / 8400.0f)));
                imp->vol[c] = imp->vol[c] > 0x7F ? 0x7F : (imp->vol[c] < 0x20 ? 0x20 : imp->vol[c]);
                imp->vol[c] = (s16)((float)imp->vol[c] * vol);
            }
        }
        return;
    }
}

// NONMATCHING: 99.2% - register allocation / stack layout differences only (logic verified against asm)
void SdImpactUpdate(void)
{
    s32 i;
    s32 c;
    SdImpact *imp;

    for (i = 0; i < 30; i++) {
        imp = &sys->impact[i];
        if (imp->active != 0) {
            if (imp->seId[0] == 0 && imp->seId[1] == 0) {
                imp->active = 0;
            } else {
                for (c = 0; c < 2; c++) {
                    if (imp->seId[c] != 0 && imp->timer >= imp->delay[c]) {
                        HuAudFXPlayVolPan(imp->seId[c], imp->vol[c], imp->pan[c]);
                        if (imp->vibrate != 0) {
                            sys->cam[c].vibe = 5.0f * (1.0f - MathLerp(1, (float)(0x7F - imp->vol[c]) / 100.0f));
                            SdVibrate(sys->machine[c].side, 0, (s32)(2.0f * sys->cam[c].vibe));
                        }
                        imp->seId[c] = 0;
                    }
                }
                imp->timer++;
            }
        }
    }
}

void SdPlayerSoundPlay(SdMachine *m, s32 idx)
{
    s16 pan;

    pan = (idx == 5) ? 0x40 : ((m->side << 5) + 0x30);
    HuAudFXPlayPan(playerSeIdTbl[m->charNo][idx], pan);
}

void SdMachineBodyCreate(s32 bodyNo, s16 *mdl)
{
    *mdl = Hu3DModelCreate(HuDataSelHeapReadNum(sdMachineBodyTbl[bodyNo].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
}

void SdMachineTireCreate(s32 tireNo, s16 *mdl)
{
    u32 flags;
    s32 layout;
    s32 i;

    flags = sdMachineTireTbl[tireNo].flags;
    layout = flags & 0xF;
    for (i = 0; i < 4; i++) {
        mdl[i] = -1;
        if (layout == 1) {
            if (i >= 2) {
            } else {
                goto create;
            }
        } else if (layout != 2 || i < 1) {
create:
            mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(sdMachineTireTbl[tireNo].dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
}

void SdMachineGunCreate(s32 gunNo, s16 *mdl)
{
    *mdl = Hu3DModelCreate(HuDataSelHeapReadNum(sdMachineGunTbl[gunNo].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
}

void SdMachineCharCreate(s32 charNo, s16 *mdl)
{
    *mdl = Hu3DModelCreate(HuDataSelHeapReadNum(playerModelTbl[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
}

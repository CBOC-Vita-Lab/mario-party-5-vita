#define _MATH_H

#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "game/sprite.h"

#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"

double atan2(double y, double x);
double sin(double x);
double cos(double x);

// Local declarations (not yet in the shared header)
s32 SdRabbitCheck(void);
s32 SdRabbitDoneCheck(void);
void SdRabbitPlayerCheck(s32 side);
void SdRabbitPosGet(Vec *dst);
s32 SdMachineDamage(SdMachine *m, Vec dir, s32 dmg);
void SdMachineFxGunPlay(SdBullet *b);
void SdMachineFxImpactPlay(SdBullet *b);
void SdImpactSoundStart(s32 seId, Vec pos, float vol);
s32 SdStageFloorCheck(Vec *pos, Vec *out);
s32 SdStageWallCheck(Vec *pos, Vec *out);
s32 SdStageObjHitCheck2(Vec pos, float radius, s32 type);
int rand8(void);

typedef void (*SdBulletFunc)(SdBullet *b);
typedef void (*SdBulletMtxFunc)(SdBullet *b, Mtx mtx);

typedef struct SdFlameFx_s {
    HU3DPARTICLEDATA a[8];
    HU3DPARTICLEDATA b[8];
    HU3DPARTICLEDATA c[0x30];
} SdFlameFx;

typedef struct SdKillerFx_s {
    HU3DPARTICLEDATA a[1];
    HU3DPARTICLEDATA b[1];
} SdKillerFx;

void SdGunUpdate(SdMachine *m);
void SdBulletUpdate(SdMachine *m);
static void BulletKinokoUpdate(SdBullet *b);
static void BulletSuikaUpdate(SdBullet *b);
static void BulletBombUpdate(SdBullet *b);
static void BulletKillerUpdate(SdBullet *b);
static void BulletSanboUpdate(SdBullet *b);
static void BulletPakkunUpdate(SdBullet *b);
static void BulletKoopaFireUpdate(SdBullet *b);
static void BulletAikunUpdate(SdBullet *b);
static void BulletBananaUpdate(SdBullet *b);
static void BulletLaserUpdate(SdBullet *b);
static void BulletHaruUpdate(SdBullet *b);
static void BulletKoopaArmUpdate(SdBullet *b);
static void BulletBombSmallUpdate(SdBullet *b);
static s32 BulletMachineCol(SdBullet *b);
static s32 BulletParticleCol(SdBullet *b, s32 idx, u32 flags);
static s32 BulletObjHitCheck(SdBullet *b);
static s32 BulletParticleObjHitCheck(SdBullet *b, s32 idx);
static void BulletParticleObjHitCreate(SdBullet *b, s32 idx);
static s32 BulletRabbitHitCheck(SdBullet *b);
static s32 BulletParticleRabbitHitCheck(SdBullet *b, s32 idx);
static void BulletLaserCheck(SdBullet *b);
static void BulletEffectUpdate(SdBullet *b);
static void BulletEffectCreate(SdBullet *b, Mtx mtx);
static void BulletAirEffectCreate(SdBullet *b, Mtx mtx);
static void BulletImpactCreate(SdBullet *b, Mtx mtx);
static void KinokoEffectUpdate(SdBullet *b);
static void ShootEffectCreate(SdBullet *b, Mtx mtx);
static void DustCloudImpactCreate(SdBullet *b, Mtx mtx);
static void KinokoEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
static void SuikaEffectUpdate(SdBullet *b);
static void SuikaEffectCreate(SdBullet *b, Mtx mtx);
static void SuikaImpactCreate(SdBullet *b, Mtx mtx);
static void SuikaEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
static void FlameEffectUpdate(SdBullet *b);
static void FlameEffectUpdateData(SdBullet *b);
static void BomheiAirEffectUpdate(SdBullet *b, Mtx mtx);
static void BulletDustImpactCreate(SdBullet *b, Mtx mtx);
static void KillerEffectUpdate(SdBullet *b);
static void SanboEffectCreate(SdBullet *b, Mtx mtx);
static void SanboImpactCreate(SdBullet *b, Mtx mtx);
static void PakkunEffectUpdate(SdBullet *b);
static void PakkunEffectCreate(SdBullet *b, Mtx mtx);
static void PakkunAirEffectUpdate(SdBullet *b, Mtx mtx);
static void PakkunImpactCreate(SdBullet *b, Mtx mtx);
static void PakkunEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
static void PakkunEffectData2Update(HU3DPARTICLEDATA *data, s32 num);
static void BulletExplodeUpdate(SdBullet *b);
static void KoopaFireEffectCreate(SdBullet *b, Mtx mtx);
static void KoopaFireEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
static void AikunEffectUpdate(SdBullet *b);
static void AikunEffectCreate(SdBullet *b, Mtx mtx);
static void AikunImpactCreate(SdBullet *b, Mtx mtx);
static void AikunEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
static void LaserAirEffectUpdate(SdBullet *b, Mtx mtx);
static void LaserEffectUpdate(SdBullet *b);
static void LaserEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
static void KoopaArmEffectUpdate(SdBullet *b);
static void StarEffectUpdate(SdBullet *b);
static void KoopaArmImpactCreate(SdBullet *b, Mtx mtx);
static void StarEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num);
#ifdef TARGET_PC
#define SD_EFFECT_STATIC /* global in the original (stage.c calls them) */
#else
#define SD_EFFECT_STATIC static
#endif
SD_EFFECT_STATIC void SdEffectDustCreateData(Vec *pos, HU3DPARTICLEDATA *a, HU3DPARTICLEDATA *b, float f);
SD_EFFECT_STATIC void SdEffectFlameUpdate(HU3DPARTICLEDATA *data, s32 num);
SD_EFFECT_STATIC void SdEffectFlameUpdateData(HU3DPARTICLEDATA *data, s32 num);

static SdBulletFunc bulletUpdateFuncTbl[13] = {
    BulletKinokoUpdate, BulletSuikaUpdate, BulletBombUpdate, BulletKillerUpdate, BulletSanboUpdate,
    BulletPakkunUpdate, BulletKoopaFireUpdate, BulletAikunUpdate, BulletBananaUpdate, BulletLaserUpdate,
    BulletHaruUpdate, BulletKoopaArmUpdate, BulletBombSmallUpdate,
};
static SdBulletMtxFunc effectCreateFuncTbl[13] = {
    ShootEffectCreate, SuikaEffectCreate, ShootEffectCreate, ShootEffectCreate, SanboEffectCreate,
    PakkunEffectCreate, KoopaFireEffectCreate, AikunEffectCreate, ShootEffectCreate, ShootEffectCreate,
    ShootEffectCreate, ShootEffectCreate, ShootEffectCreate,
};
static SdBulletMtxFunc airEffectUpdateFuncTbl[13] = {
    NULL, NULL, BomheiAirEffectUpdate, NULL, NULL,
    PakkunAirEffectUpdate, NULL, NULL, NULL, LaserAirEffectUpdate,
    NULL, NULL, BomheiAirEffectUpdate,
};
static SdBulletMtxFunc impactCreateFuncTbl[13] = {
    DustCloudImpactCreate, SuikaImpactCreate, BulletDustImpactCreate, BulletDustImpactCreate, SanboImpactCreate,
    PakkunImpactCreate, DustCloudImpactCreate, AikunImpactCreate, BulletDustImpactCreate, BulletDustImpactCreate,
    BulletDustImpactCreate, KoopaArmImpactCreate, BulletDustImpactCreate,
};
static SdBulletFunc effectUpdateFuncTbl[13] = {
    KinokoEffectUpdate, NULL, FlameEffectUpdate, FlameEffectUpdate, KillerEffectUpdate,
    NULL, NULL, NULL, FlameEffectUpdate, FlameEffectUpdate,
    FlameEffectUpdate, KoopaArmEffectUpdate, FlameEffectUpdate,
};
static SdBulletFunc flameEffectFuncTbl[13] = {
    NULL, NULL, FlameEffectUpdateData, FlameEffectUpdateData, NULL,
    NULL, NULL, NULL, FlameEffectUpdateData, FlameEffectUpdateData,
    FlameEffectUpdateData, NULL, FlameEffectUpdateData,
};
static SdBulletFunc bulletExplodeFuncTbl[13] = {
    NULL, NULL, NULL, NULL, NULL,
    NULL, BulletExplodeUpdate, NULL, NULL, NULL,
    NULL, NULL, NULL,
};
static SdBulletFunc aikunEffectFuncTbl[13] = {
    NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, AikunEffectUpdate, NULL, NULL,
    NULL, NULL, NULL,
};
static SdBulletFunc pakkunEffectFuncTbl[13] = {
    NULL, NULL, NULL, NULL, NULL,
    PakkunEffectUpdate, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL,
};
static SdBulletFunc suikaEffectFuncTbl[13] = {
    NULL, SuikaEffectUpdate, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL,
};
static SdBulletFunc starEffectFuncTbl[13] = {
    NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL,
    NULL, StarEffectUpdate, NULL,
};
static SdBulletFunc laserEffectFuncTbl[13] = {
    NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, LaserEffectUpdate,
    NULL, NULL, NULL,
};
static const char *bulletObjTbl[13] = {
    "", "bul02", "", "", "bul05",
    "", "", "", "", "",
    "", "", "",
};

static inline void BulletUpGet(SdBullet *b, Vec *out)
{
    Vec z = { 0.0f, 0.0f, 0.0f };
    Vec *zp;

    z.x = b->mtx[0][1];
    z.y = b->mtx[1][1];
    z.z = b->mtx[2][1];
    zp = &z;
    *out = *zp;
}

static inline void BulletFwdGet(SdBullet *b, Vec *out)
{
    Vec z = { 0.0f, 0.0f, 0.0f };
    Vec *zp;

    z.x = b->mtx[0][2];
    z.y = b->mtx[1][2];
    z.z = b->mtx[2][2];
    zp = &z;
    *out = *zp;
}

static inline void BulletMtxPosGet(Mtx m, Vec *out)
{
    Vec z = { 0.0f, 0.0f, 0.0f };
    Vec *zp;

    z.x = m[0][3];
    z.y = m[1][3];
    z.z = m[2][3];
    zp = &z;
    *out = *zp;
}

static inline void BulletYGet(Vec *out)
{
    Vec t = { 0.0f, 1.0f, 0.0f };
    Vec *tp;

    tp = &t;
    *out = *tp;
}

// NONMATCHING: 85.2% - local/stack layout (original saves 2 more FPRs); fire-trigger test (hold ? Down : Btn) is
// the same condition but laid out with a goto here (orig branch order differs only). Logic equivalent (structdiff).
void SdGunUpdate(SdMachine *m)
{
    Vec wk;
    Vec dirB;
    float angA;
    float angB;
    Mtx mtx;
    Vec rabbit;
    Vec dirA;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec fwd;
    Vec vec;
    SdMachine *enemy = m->enemy;
    s8 holdTbl[13] = { 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1 };
    float dA;
    float dB;
    float dist;
    s32 fired;
    s32 ok;
    s32 i;
    s32 j;
    SdGunMount *mt;
    SdBullet *b;

    fired = 0;
    if (holdTbl[m->gunNo] == 0) {
        if ((HuPadBtn[m->padNo] & 0x200) != 0) {
            goto fire;
        }
    } else if ((HuPadBtnDown[m->padNo] & 0x200) != 0) {
fire:
        for (i = 0; i < m->gunNum; i++) {
            mt = &m->mount[i];
            if (mt->cooldown <= 0) {
                for (j = 0; j < m->bulletNum; j++) {
                    if (mt->bullet[j].state == 0) {
                        b = &mt->bullet[j];
                        b->state = 1;
                        b->unk4 = b->unk14 = b->unk18 = 0;
                        b->unk120 = 0.0f;
                        b->unk64 = b->param->unk14;
                        PSMTXTrans(mtx, m->pos.x, m->pos.y, m->pos.z);
                        PSMTXConcat(mtx, m->mtx, mtx);
                        PSMTXConcat(mtx, mt->mtx, b->mtx);
                        {
                            Vec t = { 0.0f, 0.0f, 0.0f };
                            Vec *tp;

                            t.x = b->mtx[0][3];
                            t.y = b->mtx[1][3];
                            t.z = b->mtx[2][3];
                            tp = &t;
                            b->pos = *tp;
                        }
                        b->prev = b->pos;
                        b->target0 = b->prev;
                        if (sys->mode != 2) {
                            vec = enemy->pos;
                            vec.y += enemy->unk35C * 0.5f;
                        } else {
                            ok = 0;
                            SdRabbitPosGet(&vec);
                            PSVECSubtract(&vec, &m->pos, &dirA);
                            PSVECSubtract(&enemy->pos, &m->pos, &dirB);
                            dirA.y = dirB.y = 0.0f;
                            dA = PSVECMag(&dirA);
                            dB = PSVECMag(&dirB);
                            if (SdRabbitDoneCheck() != 0) {
                                ok = 1;
                            }
                            if (SdRabbitCheck() == 0) {
                                ok = 1;
                            } else if (enemy->unk0 >= 2 || enemy->unk210 != 0) {
                                ok = 0;
                            } else if (dA < 0.5f || dB < 0.5f) {
                                ok = 1;
                            } else {
                                {
                                    Vec t = { 0.0f, 0.0f, 0.0f };
                                    Vec *tp;

                                    t.x = m->mtx[0][2];
                                    t.y = m->mtx[1][2];
                                    t.z = m->mtx[2][2];
                                    tp = &t;
                                    wk = *tp;
                                }
                                PSVECNormalize(&dirA, &dirA);
                                angA = PSVECDotProduct(&dirA, &wk);
                                PSVECNormalize(&dirB, &dirB);
                                if (angA < PSVECDotProduct(&dirB, &wk)) {
                                    ok = 1;
                                }
                            }
                            if (ok == 0) {
                                SdRabbitPosGet(&vec);
                                vec.y += 45.0f;
                            } else {
                                vec = enemy->pos;
                                vec.y += enemy->unk35C * 0.5f;
                            }
                        }
                        PSVECSubtract(&vec, &b->target0, &dirA);
                        if (b->param->unk0 == 2) {
                            PSVECNormalize(&dirA, &dirA);
                            PSVECScale(&dirA, &dirA, 150.0f);
                            b->unk124 = 22.5f;
                        }
                        dist = PSVECMag(&dirA);
                        if (dist < b->param->unk20) {
                            {
                                Vec t = { 0.0f, 0.0f, 0.0f };
                                Vec *tp;

                                t.x = dirA.x;
                                t.z = dirA.z;
                                tp = &t;
                                dirB = *tp;
                            }
                            PSVECNormalize(&dirB, &dirB);
                            PSVECScale(&dirB, &dirB, b->param->unk20);
                            {
                                Vec t = { 0.0f, 0.0f, 0.0f };
                                Vec *tp;

                                t.x = dirB.x;
                                t.y = dirA.y;
                                t.z = dirB.z;
                                tp = &t;
                                dirA = *tp;
                            }
                        } else if (b->param->unk1C == 0.0f && dist > b->param->unkC) {
                            {
                                Vec t = { 0.0f, 0.0f, 0.0f };
                                Vec *tp;

                                t.x = dirA.x;
                                t.z = dirA.z;
                                tp = &t;
                                dirB = *tp;
                            }
                            PSVECNormalize(&dirB, &dirB);
                            PSVECScale(&dirB, &dirB, b->param->unkC);
                            {
                                Vec t = { 0.0f, 0.0f, 0.0f };
                                Vec *tp;

                                t.x = dirB.x;
                                t.y = dirA.y;
                                t.z = dirB.z;
                                tp = &t;
                                dirA = *tp;
                            }
                        }
                        b->speed = PSVECMag(&dirA);
                        angA = (float)(180.0 * (atan2((double)b->mtx[0][2], (double)b->mtx[2][2]) / 3.141592653589793));
                        PSVECNormalize(&dirA, &dirA);
                        angB = (float)(180.0 * (atan2((double)dirA.x, (double)dirA.z) / 3.141592653589793));
                        if ((angA - angB) < 7.5f && (angA - angB) > -7.5f) {
                            PSMTXIdentity(mtx);
                        } else {
                            PSMTXRotRad(mtx, 'y', 0.017453292f * (angA - angB));
                        }
                        PSMTXMultVec(mtx, &dirA, &dirA);
                        MathPlaneRotMtxGet(&dirA, NULL, b->mtx, 0.0f);
                        MathMtxRotGet(b->mtx, &b->rot);
                        PSVECScale(&dirA, &dirA, b->speed);
                        PSVECAdd(&dirA, &b->target0, &b->target1);
                        if (m->gunNo == 0xC) {
                            b->target1.y = b->target0.y;
                        }
                        b->mount->cur = b;
                        b->unkFC = 5.0f * (float)b->param->unk8;
                        if (b->model != -1 && m->gunNo != 4 && m->gunNo != 1) {
                            Hu3DModelAttrReset(b->model, 1);
                        }
                        if (b->shadow != -1) {
                            Hu3DModelAttrReset(b->shadow, 1);
                        }
                        mt->cooldown = m->unk20C;
                        if (fired == 0) {
                            SdMachineFxGunPlay(b);
                            fired = 1;
                        }
                        if (b->speed < 1.0f) {
                            b->speed = 1.0f;
                        }
                        break;
                    }
                }
            }
        }
    }
}

void SdBulletUpdate(SdMachine *m)
{
    s32 i;
    s32 j;
    SdGunMount *mt;
    SdBullet *b;

    for (i = 0; i < m->gunNum; i++) {
        mt = &m->mount[i];
        if (mt->cooldown != 0) {
            mt->cooldown--;
        }
        for (j = 0; j < m->bulletNum; j++) {
            b = &mt->bullet[j];
            bulletUpdateFuncTbl[m->gunNo](b);
            BulletEffectUpdate(b);
            if (b->model != -1) {
                Hu3DModelPosSetV(b->model, &b->pos);
                Hu3DModelRotSetV(b->model, &b->rot);
            }
            if (b->shadow != -1) {
                Hu3DModelPosSetV(b->shadow, &b->pos);
            }
        }
    }
}

// NONMATCHING: 94.7% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletKinokoUpdate(SdBullet *b)
{
    Mtx mtx;
    Vec dir;
    Vec upCopy;
    Vec interp;
    s32 hit;

    switch (b->state) {
    case 0:
        break;
    case 1:
        b->prev = b->pos;
        b->unk120 += b->unkFC / b->speed;
        MathVecInterpolate(&interp, b->target0, b->target1, 0.15f * b->speed, b->unk120);
        b->pos = interp;
        PSVECSubtract(&b->pos, &b->prev, &dir);
        BulletUpGet(b, &upCopy);
        MathPlaneRotMtxGet(&dir, &upCopy, &mtx[0], 0.0f);
        if (b->unk14 == 0) {
            mtx[0][3] = b->pos.x;
            mtx[1][3] = b->pos.y;
            mtx[2][3] = b->pos.z;
            BulletEffectCreate(b, mtx);
            Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
            Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
            b->unk14 = 1;
        }
        MathMtxRotGet(mtx, &b->rot);
        hit = 0;
        if (BulletMachineCol(b) != 0) {
            hit = 1;
        } else if (MgSeqModeGet() > 5) {
            hit = 1;
        } else if (BulletRabbitHitCheck(b) != 0) {
            hit = 1;
        } else if (SdStageWallCheck(&b->pos, &dir) != 0) {
            hit = 2;
        } else if (BulletObjHitCheck(b) != 0) {
            hit = 2;
        } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
            hit = 2;
        }
        if (hit != 0) {
            SdMachineFxImpactPlay(b);
            if (hit == 2) {
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
            }
            mtx[0][3] = b->pos.x;
            mtx[1][3] = b->pos.y;
            mtx[2][3] = b->pos.z;
            BulletImpactCreate(b, mtx);
            Hu3DModelAttrSet(b->model, 1);
            if (b->shadow != -1) {
                Hu3DModelAttrSet(b->shadow, 1);
            }
            b->state = 0;
        }
    }
}

// NONMATCHING: 90.5% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletSuikaUpdate(SdBullet *b)
{
    Mtx mtx;
    Vec dir;
    Vec upCopy;
    Vec interp;
    Vec diff;
    s32 hit;
    float len;

    switch (b->state) {
        case 0:
            break;
        case 1:
            {
                GXColor col = { 0xFF, 0x00, 0x20, 0x80 };
                GXColor *cp;

                cp = &col;
                *(GXColor *)b->mount->color = *cp;
                b->state++;
            }
        case 2:
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, 0.0f, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &upCopy);
            MathPlaneRotMtxGet(&dir, &upCopy, mtx, 0.0f);
            if (b->unk14 == 0) {
                if (b->owner->gunNo != 4) {
                    Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                    Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                }
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
                b->unk14 = 1;
            }
            MathMtxRotGet(mtx, &b->rot);
            hit = 0;
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageWallCheck(&b->pos, &dir) != 0) {
                hit = 2;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
                hit = 2;
            } else {
                PSVECSubtract(&b->pos, &b->target0, &diff);
                len = PSVECMag(&diff);
                if (len > b->param->unkC) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                SdMachineFxImpactPlay(b);
                if (hit == 2) {
                    MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                }
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletImpactCreate(b, mtx);
                if (b->model != -1) {
                    Hu3DModelAttrSet(b->model, 1);
                }
                if (b->shadow != -1) {
                    Hu3DModelAttrSet(b->shadow, 1);
                }
                b->state = 0;
            }
            return;
    }
}

// NONMATCHING: 88.2% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order; 3 inline slots
static void BulletBombUpdate(SdBullet *b)
{
    Mtx mtx;
    Vec dir;
    Vec upCopy;
    Vec interp;
    s32 hit;

    switch (b->state) {
        case 0:
            break;
        case 1:
            BulletLaserCheck(b);
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, 2.0f * b->unk124, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &upCopy);
            MathPlaneRotMtxGet(&dir, &upCopy, mtx, 0.0f);
            if (b->unk14 == 0) {
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000002);
                Hu3DMotionTimeSet(b->owner->gunMdl, 0.0f);
                b->unk14 = 1;
            }
            MathMtxRotGet(mtx, &b->rot);
            hit = 0;
            BulletYGet(&dir);
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageWallCheck(&b->pos, NULL) != 0) {
                hit = 2;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
                hit = 3;
            }
            if (hit != 0) {
                if (hit != 3) {
                    SdMachineFxImpactPlay(b);
                } else {
                    SdImpactSoundStart(0x555, b->pos, 0.75f);
                }
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                b->unk14 = 0;
                if (hit < 3) {
                    BulletImpactCreate(b, mtx);
                    if (hit == 2) {
                        b->unk64 = b->param->unk18;
                        PSVECSubtract(&b->owner->enemy->pos, &b->pos, &dir);
                        MathPlaneRotMtxGet(&dir, NULL, b->mtx, 0.0f);
                        BulletMachineCol(b);
                        BulletRabbitHitCheck(b);
                        BulletObjHitCheck(b);
                    }
                    Hu3DModelAttrSet(b->model, 1);
                    if (b->shadow != -1) {
                        Hu3DModelAttrSet(b->shadow, 1);
                    }
                    b->state = 0;
                    return;
                }
                Hu3DMotionSet(b->model, b->motionB);
                Hu3DModelAttrSet(b->model, 0x40000001);
                Hu3DMotionTimeSet(b->model, 0.0f);
                Hu3DModelAttrReset(b->hookModel, 1);
                Hu3DMotionTimeSet(b->hookModel, 0.0f);
                BulletAirEffectCreate(b, mtx);
                b->state++;
                return;
            }
            return;
        case 2:
            if (MgSeqModeGet() != 5 || !((float)(++b->unk14) < b->param->unk10)) {
                BulletYGet(&dir);
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletImpactCreate(b, mtx);
                b->unk64 = b->param->unk18;
                PSVECSubtract(&b->owner->enemy->pos, &b->pos, &dir);
                MathPlaneRotMtxGet(&dir, NULL, b->mtx, 0.0f);
                SdMachineFxImpactPlay(b);
                if (MgSeqModeGet() == 5) {
                    BulletMachineCol(b);
                    BulletRabbitHitCheck(b);
                    BulletObjHitCheck(b);
                }
                Hu3DModelAttrSet(b->model, 1);
                Hu3DModelAttrSet(b->shadow, 1);
                Hu3DModelAttrSet(b->hookModel, 1);
                Hu3DMotionSet(b->model, b->motionA);
                Hu3DMotionTimeSet(b->model, 0.0f);
                SdModelGlowSet(b->model);
                b->unk14 = b->state = 0;
            }
            break;
    }
}

// NONMATCHING: 94.8% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletKillerUpdate(SdBullet *b)
{
    Vec acc;
    Vec d0;
    Vec d1;
    Vec tgt;
    Mtx imtx;
    s32 hit;

    switch (b->state) {
        case 0:
            break;
        case 1:
            b->prev = b->pos;
            BulletFwdGet(b, &d0);
            PSVECScale(&d0, &acc, b->param->unk1C - 1.0f);
            if (b->owner->enemy->com.unk84 == 0) {
                tgt = b->owner->enemy->pos;
                tgt.y += b->owner->enemy->unk358;
            } else {
                PSVECAdd(&b->pos, &d0, &tgt);
            }
            PSVECSubtract(&tgt, &b->pos, &d0);
            PSVECNormalize(&d0, &d0);
            PSVECAdd(&acc, &d0, &acc);
            PSVECScale(&acc, &acc, b->unkFC / b->param->unk1C);
            PSVECAdd(&b->prev, &acc, &b->pos);
            BulletUpGet(b, &d1);
            MathPlaneRotMtxGet(&acc, &d1, b->mtx, 0.0f);
            if (b->unk14 == 0) {
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                b->mtx[0][3] = b->pos.x;
                b->mtx[1][3] = b->pos.y;
                b->mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, b->mtx);
            }
            if (b->owner->gunNo == 9) {
                BulletAirEffectCreate(b, b->mtx);
            }
            b->unk14++;
            MathMtxRotGet(b->mtx, &b->rot);
            hit = 0;
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageWallCheck(&b->pos, NULL) != 0) {
                hit = 2;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            } else if ((float)b->unk14 >= b->param->unkC) {
                hit = 2;
            } else if (SdStageFloorCheck(&b->pos, NULL) != 0) {
                hit = 2;
            }
            if (hit != 0) {
                SdMachineFxImpactPlay(b);
                BulletYGet(&acc);
                MathPlaneRotMtxGet(&acc, NULL, imtx, 0.0f);
                imtx[0][3] = b->pos.x;
                imtx[1][3] = b->pos.y;
                imtx[2][3] = b->pos.z;
                BulletImpactCreate(b, imtx);
                if (hit == 2) {
                    b->unk64 = b->param->unk18;
                    PSVECSubtract(&b->owner->enemy->pos, &b->pos, &acc);
                    MathPlaneRotMtxGet(&acc, NULL, b->mtx, 0.0f);
                    BulletMachineCol(b);
                    BulletRabbitHitCheck(b);
                    BulletObjHitCheck(b);
                }
                Hu3DModelAttrSet(b->model, 1);
                if (b->shadow != -1) {
                    Hu3DModelAttrSet(b->shadow, 1);
                }
                b->state = 0;
            }
            break;
    }
}

static void BulletSanboUpdate(SdBullet *b)
{
    BulletSuikaUpdate(b);
}

// NONMATCHING: 95.9% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletPakkunUpdate(SdBullet *b)
{
    Mtx mtx;
    Vec dir;
    Vec up;
    Vec interp;
    s32 hit;
    s32 cnt;

    switch (b->state) {
        case 0:
            break;
        case 1:
            BulletLaserCheck(b);
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, b->unk124, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &up);
            MathPlaneRotMtxGet(&dir, &up, mtx, 0.0f);
            if (b->unk14 == 0) {
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
            }
            b->unk14++;
            if ((b->unk14 & 3) == 0) {
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletAirEffectCreate(b, mtx);
            }
            MathMtxRotGet(mtx, &b->rot);
            hit = 0;
            BulletYGet(&dir);
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
                hit = 2;
            } else if (SdStageWallCheck(&b->pos, &dir) != 0) {
                hit = 2;
                dir.y = -0.5f;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            }
            if (hit == 0) {
                cnt = b->owner->param[3] / 3;
                if (cnt == 0) {
                    cnt = 1;
                }
                BulletParticleCol(b, 1, cnt);
                BulletParticleRabbitHitCheck(b, 1);
                BulletParticleObjHitCheck(b, 1);
                return;
            }
            SdMachineFxImpactPlay(b);
            if (b->shadow != -1) {
                Hu3DModelAttrSet(b->shadow, 1);
            }
            MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
            mtx[0][3] = b->pos.x;
            mtx[1][3] = b->pos.y;
            mtx[2][3] = b->pos.z;
            BulletImpactCreate(b, mtx);
            if (hit == 1) {
                b->state = 0;
                return;
            }
            b->unk14 = 0;
            b->state = 2;
            return;
        case 2:
            cnt = b->owner->param[3] / 3;
            if (cnt == 0) {
                cnt = 1;
            }
            if (MgSeqModeGet() == 5) {
                BulletParticleCol(b, 1, cnt);
                BulletParticleRabbitHitCheck(b, 1);
                BulletParticleObjHitCheck(b, 1);
            }
            if ((float)(++b->unk14) >= 60.0f) {
                b->state = 0;
            }
            return;
    }
}

static void BulletKoopaFireUpdate(SdBullet *b)
{
    Mtx mtx;
    Mtx rot;
    Vec saved;
    SdMachine *m;
    SdGunMount *mt;

    switch (b->state) {
        case 0:
            break;
        case 1:
        case 2:
            m = b->owner;
            mt = b->mount;
            b->unk14++;
            if (b->unk14 == 1) {
                HuAudFXVolSet(b->owner->gunSe, 0x7F);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000002);
                Hu3DMotionTimeSet(b->owner->gunMdl, 0.0f);
            }
            if (b->unk14 == 6) {
                Hu3DModelAttrSet(b->owner->gunMdl, 0x40000002);
            }
            if (b->unk14 % 2 == 0) {
                b->prev.y = PSVECMag(&m->vel);
                PSMTXTrans(mtx, m->pos.x, m->pos.y, m->pos.z);
                PSMTXConcat(mtx, m->mtx, mtx);
                PSMTXConcat(mtx, mt->mtx, mtx);
                PSMTXRotRad(rot, 'x', 0.34906584f);
                BulletMtxPosGet(mtx, &saved);
                PSMTXConcat(mtx, rot, mtx);
                mtx[0][3] = saved.x;
                mtx[1][3] = saved.y;
                mtx[2][3] = saved.z;
                BulletEffectCreate(b, mtx);
            }
            BulletParticleObjHitCreate(b, 5);
            if (MgSeqModeGet() == 5) {
                BulletParticleCol(b, 5, b->owner->param[3]);
                BulletParticleRabbitHitCheck(b, 5);
                BulletParticleObjHitCheck(b, 5);
            }
            if (b->state == 1) {
                if ((HuPadBtn[b->owner->padNo] & 0x200) == 0 || MgSeqModeGet() != 5
                    || (float)b->unk14 >= 240.0f) {
                    if ((float)b->unk14 >= 240.0f) {
                        b->mount->cooldown = 0x3C;
                    }
                    HuAudFXVolSet(b->owner->gunSe, 0);
                    b->state = 2;
                }
            } else {
                if ((float)b->unk14 >= 15.0f) {
                    Hu3DModelAttrReset(b->owner->gunMdl, 0x40000002);
                    b->state = 0;
                }
            }
            break;
    }
}

// NONMATCHING: 96.9% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletAikunUpdate(SdBullet *b)
{
    Mtx mtx;
    Mtx tmtx;
    Vec dir;
    Vec up;
    Vec chk;
    Vec diff;
    Vec interp;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    SdMachine *m;
    SdGunMount *mt;
    s32 hit;
    float len;

    switch (b->state) {
        case 0:
            break;
        case 1:
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, 0.0f, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->target0, &dir);
            len = 0.8f * PSVECMag(&dir);
            if ((float)b->unk14 < 30.0f) {
                Hu3DModelScaleSet(b->model, 0.75f, 0.75f, len / 40.0f);
            }
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &up);
            MathPlaneRotMtxGet(&dir, &up, mtx, 0.0f);
            if (b->unk14 == 0) {
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                b->unk14 = 1;
            }
            MathMtxRotGet(mtx, &b->rot);
            chk = b->pos;
            hit = 0;
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageWallCheck(&chk, NULL) != 0) {
                hit = 1;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageFloorCheck(&chk, &dir) != 0) {
                hit = 1;
            } else {
                PSVECSubtract(&b->pos, &b->target0, &diff);
                len = PSVECMag(&diff);
                if (len > b->param->unkC) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                SdMachineFxImpactPlay(b);
                BulletYGet(&dir);
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletImpactCreate(b, mtx);
                b->state++;
            }
            break;
        case 2:
            Hu3DData[b->model].scale.z -= b->unkFC / 40.0f;
            if (!(Hu3DData[b->model].scale.z > 0.1f)) {
                Hu3DData[b->model].scale.z = 0.1f;
                Hu3DModelAttrSet(b->model, 1);
                par = Hu3DData[sys->effMdl[6]].hookData;
                if (par->data->time == 0) {
                    b->state = 0;
                }
            }
            break;
    }
    if (b->state != 0) {
        par = Hu3DData[sys->effMdl[6]].hookData;
        data = par->data + b->particleOfs[6];
        if (data->time != 0) {
            m = b->owner;
            mt = b->mount;
            PSMTXTrans(tmtx, m->pos.x, m->pos.y, m->pos.z);
            PSMTXConcat(tmtx, m->mtx, tmtx);
            PSMTXConcat(tmtx, mt->mtx, tmtx);
            BulletMtxPosGet(tmtx, &chk);
            data[2].pos = chk;
            data[1].pos = data[2].pos;
            data[0].pos = data[1].pos;
        }
    }
}

// NONMATCHING: 94.4% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletBananaUpdate(SdBullet *b)
{
    Mtx mtx;
    Mtx rot;
    Vec dir;
    Vec up;
    Vec diff;
    Vec interp;
    s32 hit;
    float len;

    switch (b->state) {
        case 0:
            break;
        case 1:
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, 0.0f, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &up);
            MathPlaneRotMtxGet(&dir, &up, mtx, 0.0f);
            if (b->unk14 == 0) {
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
            }
            b->unk14++;
            PSMTXRotRad(rot, 'z', 0.017453292f * (2.5f * (float)b->unk14));
            PSMTXConcat(mtx, rot, mtx);
            MathMtxRotGet(mtx, &b->rot);
            hit = 0;
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageWallCheck(&b->pos, NULL) != 0) {
                hit = 2;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
                hit = 2;
            } else {
                PSVECSubtract(&b->pos, &b->target0, &diff);
                len = PSVECMag(&diff);
                if (len > b->param->unkC) {
                    hit = 2;
                }
            }
            if (hit != 0) {
                SdMachineFxImpactPlay(b);
                BulletYGet(&dir);
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletImpactCreate(b, mtx);
                if (hit == 2) {
                    b->unk64 = b->param->unk18;
                    PSVECSubtract(&b->owner->enemy->pos, &b->pos, &dir);
                    MathPlaneRotMtxGet(&dir, NULL, b->mtx, 0.0f);
                    BulletMachineCol(b);
                    BulletRabbitHitCheck(b);
                    BulletObjHitCheck(b);
                }
                Hu3DModelAttrSet(b->model, 1);
                if (b->shadow != -1) {
                    Hu3DModelAttrSet(b->shadow, 1);
                }
                b->state = 0;
            }
            break;
    }
}

static void BulletLaserUpdate(SdBullet *b)
{
    BulletKillerUpdate(b);
}

// NONMATCHING: 94.5% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletHaruUpdate(SdBullet *b)
{
    Mtx mtx;
    Mtx rot;
    Vec dir;
    Vec up;
    Vec diff;
    Vec interp;
    s32 hit;
    float len;

    switch (b->state) {
        case 0:
            break;
        case 1:
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, 0.0f, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &up);
            MathPlaneRotMtxGet(&dir, &up, mtx, 0.0f);
            if (b->unk14 == 0) {
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
            }
            b->unk14++;
            PSMTXRotRad(rot, 'z', 0.017453292f * (5.0f * (float)b->unk14));
            PSMTXConcat(mtx, rot, mtx);
            MathMtxRotGet(mtx, &b->rot);
            hit = 0;
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if ((HuPadBtn[b->owner->padNo] & 0x200) == 0) {
                hit = 2;
            } else if (SdStageWallCheck(&b->pos, NULL) != 0) {
                hit = 2;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
                hit = 2;
            } else {
                PSVECSubtract(&b->pos, &b->target0, &diff);
                len = PSVECMag(&diff);
                if (len > b->param->unkC) {
                    hit = 2;
                }
            }
            if (hit != 0) {
                SdMachineFxImpactPlay(b);
                BulletYGet(&dir);
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletImpactCreate(b, mtx);
                if (hit == 2) {
                    b->unk64 = b->param->unk18;
                    PSVECSubtract(&b->owner->enemy->pos, &b->pos, &dir);
                    MathPlaneRotMtxGet(&dir, NULL, b->mtx, 0.0f);
                    BulletMachineCol(b);
                    BulletRabbitHitCheck(b);
                    BulletObjHitCheck(b);
                }
                Hu3DModelAttrSet(b->model, 1);
                if (b->shadow != -1) {
                    Hu3DModelAttrSet(b->shadow, 1);
                }
                b->mount->cooldown = b->owner->unk20C;
                b->state = 0;
            }
            break;
    }
}
// NONMATCHING: 99.1% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order
static void BulletKoopaArmUpdate(SdBullet *b)
{
    Mtx mtx;
    Vec v;
    SdMachine *m;
    SdGunMount *mt;
    float time;
    float maxTime;

    switch (b->state) {
        case 0:
            break;
        case 1:
            m = b->owner;
            mt = b->mount;
            if (b->unk14 == 0) {
                b->pos.y += 50.0f;
                b->mtx[0][3] = b->pos.x;
                b->mtx[1][3] = b->pos.y;
                b->mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, b->mtx);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                Hu3DMotionShapeSpeedSet(b->owner->gunMdl, 1.0f);
                b->unk14 = 1;
            }
            time = Hu3DData[b->owner->gunMdl].motShapeWork.time;
            maxTime = Hu3DMotionShapeMaxTimeGet(b->owner->gunMdl);
            if (time < 10.0f) {
                PSMTXTrans(mtx, m->pos.x, m->pos.y, m->pos.z);
                PSMTXConcat(mtx, m->mtx, mtx);
                PSMTXConcat(mtx, mt->mtx, mtx);
                {
                    Vec z = { 0.0f, 0.0f, 0.0f };
                    Vec *zp;

                    z.y = 20.0f - 18.0f * time;
                    z.z = 184.0f + 51.25f * time;
                    zp = &z;
                    v = *zp;
                }
                PSMTXMultVec(mtx, &v, &b->pos);
                if (BulletObjHitCheck(b) != 0) {
                    if (Hu3DData[b->owner->gunMdl].motShapeWork.time >= 1.0f) {
                        b->mtx[0][3] = b->pos.x;
                        b->mtx[1][3] = b->pos.y;
                        b->mtx[2][3] = b->pos.z;
                        BulletImpactCreate(b, b->mtx);
                        Hu3DMotionShapeSpeedSet(b->owner->gunMdl, -0.15f);
                        HuAudFXPlayVolPan(b->owner->side + 0x563, 0x7F, (s16)((b->owner->side << 5) + 0x30));
                        b->state = 2;
                        return;
                    }
                }
                if (MgSeqModeGet() == 5 && (BulletMachineCol(b) != 0 || BulletRabbitHitCheck(b) != 0)) {
                    b->mtx[0][3] = b->pos.x;
                    b->mtx[1][3] = b->pos.y;
                    b->mtx[2][3] = b->pos.z;
                    BulletImpactCreate(b, b->mtx);
                }
            }
            if (time >= maxTime) {
                b->state = 0;
            }
            break;
        case 2:
            if (Hu3DData[b->owner->gunMdl].motShapeWork.time < 0.1f) {
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                b->state = 0;
            }
            break;
    }
}

// NONMATCHING: 88.4% - MathPlaneRotMtxGet arg load order (0.0f before Mtx addr) and inline-Vec temp stack slot order; 3 inline slots
static void BulletBombSmallUpdate(SdBullet *b)
{
    Mtx mtx;
    Vec dir;
    Vec up;
    Vec interp;
    s32 hit;

    switch (b->state) {
        case 0:
            break;
        case 1:
            b->prev = b->pos;
            b->unk120 += b->unkFC / b->speed;
            MathVecInterpolate(&interp, b->target0, b->target1, 25.0f, b->unk120);
            b->pos = interp;
            PSVECSubtract(&b->pos, &b->prev, &dir);
            BulletUpGet(b, &up);
            MathPlaneRotMtxGet(&dir, &up, mtx, 0.0f);
            if (b->unk14 == 0) {
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletEffectCreate(b, mtx);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000080);
                Hu3DMotionShapeTimeSet(b->owner->gunMdl, 0.0f);
                Hu3DModelAttrReset(b->owner->gunMdl, 0x40000002);
                Hu3DMotionTimeSet(b->owner->gunMdl, 0.0f);
                b->unk14 = 1;
            }
            MathMtxRotGet(mtx, &b->rot);
            hit = 0;
            BulletYGet(&dir);
            if (BulletMachineCol(b) != 0) {
                hit = 1;
            } else if (MgSeqModeGet() > 5) {
                hit = 1;
            } else if (BulletRabbitHitCheck(b) != 0) {
                hit = 1;
            } else if (SdStageWallCheck(&b->pos, NULL) != 0) {
                hit = 2;
            } else if (BulletObjHitCheck(b) != 0) {
                hit = 2;
            } else if (SdStageFloorCheck(&b->pos, &dir) != 0) {
                hit = 3;
            }
            if (hit != 0) {
                if (hit != 3) {
                    SdMachineFxImpactPlay(b);
                } else {
                    SdImpactSoundStart(0x555, b->pos, 0.75f);
                }
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                b->unk14 = 0;
                if (hit < 3) {
                    BulletImpactCreate(b, mtx);
                    if (hit == 2) {
                        b->unk64 = b->param->unk18;
                        PSVECSubtract(&b->owner->enemy->pos, &b->pos, &dir);
                        MathPlaneRotMtxGet(&dir, NULL, b->mtx, 0.0f);
                        BulletRabbitHitCheck(b);
                        BulletMachineCol(b);
                        BulletObjHitCheck(b);
                    }
                    Hu3DModelAttrSet(b->model, 1);
                    if (b->shadow != -1) {
                        Hu3DModelAttrSet(b->shadow, 1);
                    }
                    b->state = 0;
                    return;
                }
                Hu3DMotionSet(b->model, b->motionB);
                Hu3DModelAttrSet(b->model, 0x40000041);
                Hu3DMotionTimeSet(b->model, 0.0f);
                Hu3DModelAttrReset(b->hookModel, 1);
                Hu3DMotionTimeSet(b->hookModel, 0.0f);
                BulletAirEffectCreate(b, mtx);
                b->state++;
                return;
            }
            return;
        case 2:
            if (MgSeqModeGet() != 5 || !((float)(++b->unk14) < b->param->unk10)) {
                SdMachineFxImpactPlay(b);
                BulletYGet(&dir);
                MathPlaneRotMtxGet(&dir, NULL, mtx, 0.0f);
                mtx[0][3] = b->pos.x;
                mtx[1][3] = b->pos.y;
                mtx[2][3] = b->pos.z;
                BulletImpactCreate(b, mtx);
                b->unk64 = b->param->unk18;
                PSVECSubtract(&b->owner->enemy->pos, &b->pos, &dir);
                MathPlaneRotMtxGet(&dir, NULL, b->mtx, 0.0f);
                if (MgSeqModeGet() == 5) {
                    BulletMachineCol(b);
                    BulletRabbitHitCheck(b);
                    BulletObjHitCheck(b);
                }
                Hu3DModelAttrSet(b->model, 1);
                Hu3DModelAttrSet(b->shadow, 1);
                Hu3DModelAttrSet(b->hookModel, 1);
                Hu3DMotionSet(b->model, b->motionA);
                Hu3DMotionTimeSet(b->model, 0.0f);
                SdModelGlowSet(b->model);
                b->unk14 = b->state = 0;
            }
            break;
    }
}

// NONMATCHING: 90.9% - register/temp ordering
static s32 BulletMachineCol(SdBullet *b)
{
    SdMachine *e;
    Vec diff;
    Vec pos;
    float r;
    float mag;

    e = b->owner->enemy;
    if (e->unk0 != 1) {
        return 0;
    }
    if (e->unk210 != 0) {
        return 0;
    }
    pos = e->pos;
    if (b->owner->gunNo != 0xB) {
        r = b->unk64;
    } else {
        r = 80.0f;
    }
    if (pos.y - e->unk354 > b->pos.y + r) {
        return 0;
    }
    if (pos.y + e->unk35C < b->pos.y - r) {
        return 0;
    }
    PSVECSubtract(&pos, &b->pos, &diff);
    diff.y = 0.0f;
    mag = PSVECMag(&diff);
    if (mag <= e->unk358 + r) {
        BulletFwdGet(b, &pos);
        SdMachineDamage(e, pos, b->owner->param[3]);
        return 1;
    }
    return 0;
}

static s32 BulletParticleCol(SdBullet *b, s32 idx, u32 flags)
{
    SdMachine *e;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    s32 i;
    Vec diff;
    Vec pos;
    float mag;

    e = b->owner->enemy;
    par = Hu3DData[sys->effMdl[idx]].hookData;
    data = par->data + b->particleOfs[idx];
    if (e->unk0 != 1) {
        return 0;
    }
    if (e->unk210 != 0) {
        return 0;
    }
    pos = e->pos;
    pos.y += e->unk358;
    for (i = 0; i < b->param->particleCnt[idx]; i++) {
        if (data[i].scale != 0.0f) {
            PSVECSubtract(&pos, &data[i].pos, &diff);
            mag = PSVECMag(&diff);
            if (mag <= e->unk358 + 0.5f * data[i].scale) {
                PSVECSubtract(&e->pos, &b->owner->pos, &pos);
                SdMachineDamage(e, pos, flags);
                return 1;
            }
        }
    }
    return 0;
}

static s32 BulletObjHitCheck(SdBullet *b)
{
    return SdStageObjHitCheck2(b->pos, b->unk64, 1);
}

static s32 BulletParticleObjHitCheck(SdBullet *b, s32 idx)
{
    s32 i;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[idx]].hookData;
    data = par->data + b->particleOfs[idx];
    for (i = 0; i < b->param->particleCnt[idx]; i++) {
        if (data[i].scale != 0.0f) {
            if (SdStageObjHitCheck2(data[i].pos, 0.5f * data[i].scale, 1) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

static void BulletParticleObjHitCreate(SdBullet *b, s32 idx)
{
    s32 i;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[idx]].hookData;
    data = par->data + b->particleOfs[idx];
    for (i = 0; i < b->param->particleCnt[idx]; i++) {
        if (data[i].scale != 0.0f) {
            if (SdStageObjHitCheck2(data[i].pos, 0.5f * data[i].scale, 1) != 0) {
                data[i].time = data[i].parManId = 0;
                data[i].scale = 0.0f;
            }
        }
    }
}

// NONMATCHING: 98.1% - minor register/constant scheduling
static s32 BulletRabbitHitCheck(SdBullet *b)
{
    Vec rp;
    Vec p;

    if (sys->mode != 2) {
        return 0;
    }
    if (SdRabbitDoneCheck() != 0) {
        return 0;
    }
    if (SdRabbitCheck() == 0) {
        return 0;
    }
    SdRabbitPosGet(&rp);
    if (b->owner->gunNo != 0xB) {
        if (b->pos.y - b->unk64 > 90.0f + rp.y) {
            return 0;
        }
        if (b->pos.y + b->unk64 < rp.y) {
            return 0;
        }
    }
    p = b->pos;
    p.y = rp.y = 0.0f;
    if (PSVECDistance(&rp, &p) > 100.0f + b->unk64) {
        return 0;
    }
    SdRabbitPlayerCheck(b->owner->side);
    HuAudFXPlayVolPan(b->owner->side + 0x565, 0x7F, (s16)((b->owner->side << 5) + 0x30));
    HuAudFXPlayVolPan(b->owner->side + 0x567, 0x7F, (s16)((b->owner->side << 5) + 0x30));
    SdPlayerSoundPlay(b->owner, 4);
    return 1;
}

// NONMATCHING: 98.8% - minor register/constant scheduling
static s32 BulletParticleRabbitHitCheck(SdBullet *b, s32 idx)
{
    Vec rp;
    Vec p;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    s32 i;

    par = Hu3DData[sys->effMdl[idx]].hookData;
    data = par->data + b->particleOfs[idx];
    if (sys->mode != 2) {
        return 0;
    }
    if (SdRabbitDoneCheck() != 0) {
        return 0;
    }
    if (SdRabbitCheck() == 0) {
        return 0;
    }
    SdRabbitPosGet(&rp);
    for (i = 0; i < b->param->particleCnt[idx]; i++) {
        if (data[i].scale != 0.0f
            && (b->owner->gunNo == 6
                || (!(data[i].pos.y - 0.5f * data[i].scale > 90.0f + rp.y)
                    && !(data[i].pos.y + 0.5f * data[i].scale < rp.y)))) {
            p = data[i].pos;
            p.y = rp.y = 0.0f;
            if (!(PSVECDistance(&rp, &p) > 100.0f + 0.5f * data[i].scale)) {
                HuAudFXPlayVolPan(b->owner->side + 0x565, 0x7F, (s16)((b->owner->side << 5) + 0x30));
                HuAudFXPlayVolPan(b->owner->side + 0x567, 0x7F, (s16)((b->owner->side << 5) + 0x30));
                SdPlayerSoundPlay(b->owner, 4);
                SdRabbitPlayerCheck(b->owner->side);
                return 1;
            }
        }
    }
    return 0;
}

static void BulletLaserCheck(SdBullet *b)
{
    Vec d;
    float oldSpeed;
    float y;

    if (b->mount->cur == b) {
        if ((HuPadBtn[b->owner->padNo] & 0x200) != 0) {
            PSVECSubtract(&b->target1, &b->target0, &d);
            y = d.y;
            d.y = 0.0f;
            oldSpeed = b->speed;
            b->speed = PSVECMag(&d);
            b->speed += b->param->unkC / 45.0f;
            b->speed = (b->speed > b->param->unkC) ? b->param->unkC : ((b->speed < 1.0f) ? 1.0f : b->speed);
            b->unk120 *= oldSpeed / b->speed;
            b->unk124 = b->speed * (0.15f - 0.05f * (b->speed / b->param->unkC));
            PSVECNormalize(&d, &d);
            PSVECScale(&d, &d, b->speed);
            d.y = y;
            PSVECAdd(&d, &b->target0, &b->target1);
        } else {
            b->mount->cur = 0;
        }
    }
}

static void BulletEffectUpdate(SdBullet *b)
{
    s32 gun = b->owner->gunNo;

    if (effectUpdateFuncTbl[gun] != 0) {
        effectUpdateFuncTbl[gun](b);
    }
    if (flameEffectFuncTbl[gun] != 0) {
        flameEffectFuncTbl[gun](b);
    }
    if (bulletExplodeFuncTbl[gun] != 0) {
        bulletExplodeFuncTbl[gun](b);
    }
    if (aikunEffectFuncTbl[gun] != 0) {
        aikunEffectFuncTbl[gun](b);
    }
    if (pakkunEffectFuncTbl[gun] != 0) {
        pakkunEffectFuncTbl[gun](b);
    }
    if (suikaEffectFuncTbl[gun] != 0) {
        suikaEffectFuncTbl[gun](b);
    }
    if (starEffectFuncTbl[gun] != 0) {
        starEffectFuncTbl[gun](b);
    }
    if (laserEffectFuncTbl[gun] != 0) {
        laserEffectFuncTbl[gun](b);
    }
}

static void BulletEffectCreate(SdBullet *b, Mtx mtx)
{
    s32 gun = b->owner->gunNo;

    if (effectCreateFuncTbl[gun] != 0) {
        effectCreateFuncTbl[gun](b, mtx);
    }
}

static void BulletAirEffectCreate(SdBullet *b, Mtx mtx)
{
    s32 gun = b->owner->gunNo;

    if (airEffectUpdateFuncTbl[gun] != 0) {
        airEffectUpdateFuncTbl[gun](b, mtx);
    }
}

static void BulletImpactCreate(SdBullet *b, Mtx mtx)
{
    s32 gun = b->owner->gunNo;

    if (impactCreateFuncTbl[gun] != 0) {
        impactCreateFuncTbl[gun](b, mtx);
    }
}

static void KinokoEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[3]].hookData;
    data = par->data + b->particleOfs[3];
    if (data[0].time != 0) {
        KinokoEffectDataUpdate(&data[0], 8);
    }
    if (data[8].time != 0) {
        KinokoEffectDataUpdate(&data[8], 8);
    }
}

static void ShootEffectCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[3];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 8; i++) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *pp;

        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        pp = &pos;
        data[i].pos = *pp;
        PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f * (float)i));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0xDA, 0xCB, 0x9E, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 50.0f;
    }
}

static void DustCloudImpactCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[3];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    data += 8;
    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 8; i++) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *pp;

        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        pp = &pos;
        data[i].pos = *pp;
        PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f * (float)i));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0xDA, 0xCB, 0x9E, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 50.0f;
    }
}

// NONMATCHING: 99.0% - constant-load scheduling only
static void KinokoEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        data[i].pos.x += data[i].vel.x;
        data[i].pos.y += data[i].vel.y;
        data[i].pos.z += data[i].vel.z;
        PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
        data[i].scale *= 1.04f;
        data[i].color.a *= 0.9f;
    }
    if (++data->parManId >= 0x3C) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}

static void SuikaEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[7]].hookData;
    data = par->data + b->particleOfs[7];
    if (data[0].time != 0) {
        SuikaEffectDataUpdate(&data[0], 4);
    }
    if (data[4].time != 0) {
        SuikaEffectDataUpdate(&data[4], 4);
    }
}

static void SuikaEffectCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[7]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[7];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    float base;
    float ang;
    s32 i;

    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    base = (float)(rand8() % 60);
    for (i = 0; i < 4; i++) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *pp;

        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        pp = &pos;
        data[i].pos = *pp;
        ang = base + 90.0f * (float)i;
        PSMTXRotRad(rot, 'z', 0.017453292f * ang);
        data[i].zRot = 0.017453292f * -ang;
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        data[i].color = *(GXColor *)b->mount->color;
        data[i].scale = 40.0f;
    }
}

static void SuikaImpactCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[7]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[7];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    float base;
    float ang;
    s32 i;

    data += 4;
    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    base = (float)(rand8() % 60);
    for (i = 0; i < 4; i++) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *pp;

        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        pp = &pos;
        data[i].pos = *pp;
        ang = base + 90.0f * (float)i;
        PSMTXRotRad(rot, 'z', 0.017453292f * ang);
        data[i].zRot = 0.017453292f * -ang;
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        data[i].color = *(GXColor *)b->mount->color;
        data[i].scale = 40.0f;
    }
}

// NONMATCHING: 99.0% - constant-load scheduling only
static void SuikaEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        data[i].pos.x += data[i].vel.x;
        data[i].pos.y += data[i].vel.y;
        data[i].pos.z += data[i].vel.z;
        PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
        data[i].scale *= 1.04f;
        data[i].color.a *= 0.9f;
    }
    if (++data->parManId >= 0x3C) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}
// NONMATCHING: 68.2% - original addresses 2nd particle block base+disp; mine emits indexed lfsx
static void FlameEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 j;
    s32 unused;

    par = Hu3DData[sys->effMdl[3]].hookData;
    data = par->data + b->particleOfs[3];
    unused = 0;
    if (data[0].time != 0) {
        for (i = 0; i < 8; i++) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            data[i].scale *= 1.04f;
            data[i].color.a *= 0.9f;
        }
        if (++data[0].parManId >= 0x3C) {
            data[0].time = data[0].parManId = 0;
            for (i = 0; i < 8; i++) {
                data[i].scale = 0.0f;
            }
        }
    }
    if (((SdFlameFx *)data)->b[0].time != 0) {
        for (j = 0; j < 8; j++) {
            (data + 8)[j].pos.x += (data + 8)[j].vel.x;
            (data + 8)[j].pos.y += (data + 8)[j].vel.y;
            (data + 8)[j].pos.z += (data + 8)[j].vel.z;
            PSVECScale(&(data + 8)[j].vel, &(data + 8)[j].vel, 0.9f);
            (data + 8)[j].scale *= 1.04f;
            (data + 8)[j].color.a *= 0.9f;
        }
        if (++((SdFlameFx *)data)->b[0].parManId >= 0x3C) {
            ((SdFlameFx *)data)->b[0].time = ((SdFlameFx *)data)->b[0].parManId = 0;
            for (j = 0; j < 8; j++) {
                (data + 8)[j].scale = 0.0f;
            }
        }
    }
    if (((SdFlameFx *)data)->c[0].time != 0) {
        SdEffectFlameUpdate(((SdFlameFx *)data)->c, 0x30);
    }
}

static void FlameEffectUpdateData(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    s32 unused;

    par = Hu3DData[sys->effMdl[4]].hookData;
    data = par->data + b->particleOfs[4];
    unused = 0;
    if (data->time != 0) {
        SdEffectFlameUpdateData(data, 0x19);
    }
}

static void BomheiAirEffectUpdate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[3];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    data += 8;
    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 8; i++) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *pp;

        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        pp = &pos;
        data[i].pos = *pp;
        PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f * (float)i));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0xDA, 0xCB, 0x9E, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 50.0f;
    }
}

static void BulletDustImpactCreate(SdBullet *b, Mtx mtx)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    HU3DPARTICLE *par2;
    HU3DPARTICLEDATA *data2;
    Vec pos;
    Vec *pp;

    par = Hu3DData[sys->effMdl[3]].hookData;
    data = par->data + b->particleOfs[3];
    par2 = Hu3DData[sys->effMdl[4]].hookData;
    data2 = par2->data + b->particleOfs[4];
    pos = b->pos;
    pp = &pos;
    SdEffectDustCreateData(pp, data + 16, data2, b->param->unk18 / 300.0f);
}

// NONMATCHING: 67.9% - original addresses 2nd particle block base+disp; mine emits indexed lfsx
static void KillerEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 j;

    par = Hu3DData[sys->effMdl[3]].hookData;
    data = par->data + b->particleOfs[3];
    if (data[0].time != 0) {
        for (i = 0; i < 1; i++) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            data[i].scale *= 1.04f;
            data[i].color.a *= 0.9f;
        }
        if (++data[0].parManId >= 0x3C) {
            data[0].time = data[0].parManId = 0;
            for (i = 0; i < 1; i++) {
                data[i].scale = 0.0f;
            }
        }
    }
    if (((SdKillerFx *)data)->b[0].time != 0) {
        for (j = 0; j < 1; j++) {
            ((SdKillerFx *)data)->b[j].pos.x += ((SdKillerFx *)data)->b[j].vel.x;
            ((SdKillerFx *)data)->b[j].pos.y += ((SdKillerFx *)data)->b[j].vel.y;
            ((SdKillerFx *)data)->b[j].pos.z += ((SdKillerFx *)data)->b[j].vel.z;
            PSVECScale(&((SdKillerFx *)data)->b[j].vel, &((SdKillerFx *)data)->b[j].vel, 0.9f);
            ((SdKillerFx *)data)->b[j].scale *= 1.04f;
            ((SdKillerFx *)data)->b[j].color.a *= 0.9f;
        }
        if (++((SdKillerFx *)data)->b[0].parManId >= 0x3C) {
            ((SdKillerFx *)data)->b[0].time = ((SdKillerFx *)data)->b[0].parManId = 0;
            for (j = 0; j < 1; j++) {
                ((SdKillerFx *)data)->b[j].scale = 0.0f;
            }
        }
    }
}

static void SanboEffectCreate(SdBullet *b, Mtx mtx)
{
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[3];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 1; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        {
            Vec v = { 0.0f, 0.0f, 0.0f };
            Vec *vp;

            v.x = mtx[0][2];
            v.y = mtx[1][2];
            v.z = mtx[2][2];
            vp = &v;
            data[i].vel = *vp;
        }
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0xDA, 0xCB, 0x9E, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 75.0f;
    }
}

static void SanboImpactCreate(SdBullet *b, Mtx mtx)
{
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[3]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[3];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    data += 1;
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 1; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        {
            Vec v = { 0.0f, 0.0f, 0.0f };
            Vec *vp;

            v.x = mtx[0][2];
            v.y = mtx[1][2];
            v.z = mtx[2][2];
            vp = &v;
            data[i].vel = *vp;
        }
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0xDA, 0xCB, 0x9E, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 50.0f;
    }
}

static void PakkunEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[1]].hookData;
    data = par->data + b->particleOfs[1];
    if (data[0].time != 0) {
        PakkunEffectDataUpdate(&data[0], 4);
    }
    PakkunEffectData2Update(&data[4], 12);
    if (data[16].time != 0) {
        PakkunEffectDataUpdate(&data[16], 8);
    }
}

static void PakkunEffectCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[1]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[1];
    Vec dir = { 0.0f, 0.5f, 1.0f };
    s32 i;

    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 4; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f + 90.0f * (float)i));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        {
            Vec acc = { 0.0f, -1.0f, 0.0f };
            Vec *ap;

            ap = &acc;
            data[i].accel = *ap;
        }
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0, 0, 0, 0xB4 };
            GXColor *cp;

            col.r = rand8() % 128 + 128;
            col.g = rand8() % 128 + 128;
            col.b = rand8() % 128 + 128;
            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 80.0f;
    }
}

static void PakkunAirEffectUpdate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    Mtx m2;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[1]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[1];
    Vec dir = { 0.0f, 1.0f, 0.0f };
    s32 i;
    s32 r;

    data += 4;
    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    for (i = 0; i < 0xC; i++) {
        if (data[i].time == 0) {
            r = rand8() % 41 - 20;
            PSMTXRotRad(rot, 'y', 0.017453292f * (float)r);
            PSMTXConcat(tmp, rot, m2);
            r = rand8() % 21 - 10;
            PSMTXRotRad(rot, 'x', 0.017453292f * (float)r);
            PSMTXConcat(m2, rot, m2);
            data[i].time = 1;
            data[i].parManId = 0;
            {
                Vec pos = { 0.0f, 0.0f, 0.0f };
                Vec *pp;

                pos.x = mtx[0][3];
                pos.y = mtx[1][3];
                pos.z = mtx[2][3];
                pp = &pos;
                data[i].pos = *pp;
            }
            {
                Vec v = { 0.0f, 0.0f, 0.0f };
                Vec *vp;

                v.x = m2[0][2];
                v.y = m2[1][2];
                v.z = m2[2][2];
                vp = &v;
                data[i].vel = *vp;
            }
            PSVECScale(&data[i].vel, &data[i].vel, b->unkFC);
            {
                Vec acc = { 0.0f, -1.0f, 0.0f };
                Vec *ap;

                ap = &acc;
                data[i].accel = *ap;
            }
            {
                GXColor col = { 0, 0, 0, 0xB4 };
                GXColor *cp;

                col.r = rand8() % 128 + 128;
                col.g = rand8() % 128 + 128;
                col.b = rand8() % 128 + 128;
                cp = &col;
                data[i].color = *cp;
            }
            data[i].scale = 90.0f + (float)(rand8() % 20);
            data[i].zRot = (float)(rand8() % 120);
            return;
        }
    }
}

static void PakkunImpactCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[1]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[1];
    Vec dir = { 0.0f, 1.0f, 1.0f };
    s32 i;

    data += 16;
    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 8; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f * (float)i));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        {
            Vec acc = { 0.0f, -1.5f, 0.0f };
            Vec *ap;

            ap = &acc;
            data[i].accel = *ap;
        }
        PSVECScale(&data[i].vel, &data[i].vel, 15.0f);
        {
            GXColor col = { 0, 0, 0, 0xB4 };
            GXColor *cp;

            col.r = rand8() % 128 + 128;
            col.g = rand8() % 128 + 128;
            col.b = rand8() % 128 + 128;
            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 80.0f;
    }
}

// NONMATCHING: 99.1% - constant-load scheduling only
static void PakkunEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        data[i].pos.x += data[i].vel.x;
        data[i].pos.y += data[i].vel.y + data[i].accel.y;
        data[i].pos.z += data[i].vel.z;
        PSVECScale(&data[i].vel, &data[i].vel, 0.98f);
        data[i].accel.y *= 1.08f;
        data[i].scale *= 0.98f;
        if (data->parManId % 2 == 0) {
            data[i].zRot += 45.0f;
        }
    }
    if (++data->parManId >= 0x3C) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}

// NONMATCHING: 98.3% - constant-load scheduling only
static void PakkunEffectData2Update(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        if (data[i].time != 0) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y + data[i].accel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            data[i].accel.y *= 1.1f;
            data[i].scale *= 0.98f;
            if (data[i].parManId % 2 == 0) {
                data[i].zRot += 45.0f;
            }
            if (++data[i].parManId >= 0x24) {
                data[i].time = data[i].parManId = 0;
                data[i].scale = 0.0f;
            }
        }
    }
}

static void BulletExplodeUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[5]].hookData;
    data = par->data + b->particleOfs[5];
    KoopaFireEffectDataUpdate(data, 30);
}

static void KoopaFireEffectCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    Mtx m2;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[5]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[5];
    Vec dir = { 0.0f, 0.0f, 1.0f };
    Vec dir2 = { 0.0f, 0.0f, 1.0f };
    s32 i;
    s32 r;

    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    for (i = 0; i < 0x1E; i++) {
        if (data[i].time == 0) {
            r = rand8() % 31 - 15;
            PSMTXRotRad(rot, 'y', 0.017453292f * (float)r);
            PSMTXConcat(tmp, rot, m2);
            r = rand8() % 15 - 7;
            PSMTXRotRad(rot, 'x', 0.017453292f * (float)r);
            PSMTXConcat(m2, rot, m2);
            data[i].time = 1;
            data[i].parManId = 0;
            {
                Vec pos = { 0.0f, 0.0f, 0.0f };
                Vec *pp;

                pos.x = mtx[0][3];
                pos.y = mtx[1][3];
                pos.z = mtx[2][3];
                pp = &pos;
                data[i].pos = *pp;
            }
            PSMTXMultVec(m2, &dir, &data[i].vel);
            PSVECScale(&data[i].vel, &data[i].vel, 25.0f + b->prev.y);
            data[i].accel.y = 1.0f;
            {
                GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
                GXColor *cp;

                cp = &col;
                data[i].color = *cp;
            }
            data[i].scale = 45.0f + (float)(rand8() % 15);
            return;
        }
    }
}

// NONMATCHING: 99.0% - constant-load scheduling only
static void KoopaFireEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        if (data[i].time != 0) {
            if (data[i].scale > 0.0f) {
                data[i].pos.x += data[i].vel.x;
                data[i].pos.y += data[i].vel.y + data[i].accel.y;
                data[i].pos.z += data[i].vel.z;
                PSVECScale(&data[i].vel, &data[i].vel, 0.95f);
                data[i].accel.y *= 1.02f;
                data[i].scale *= 1.08f;
                if (data[i].scale > 200.0f) {
                    data[i].scale = 200.0f;
                }
                data[i].color.r *= 0.995f;
                data[i].color.g *= 0.98f;
                data[i].color.b *= 0.9f;
                data[i].color.a *= 0.92f;
                if (data[i].color.a < 2) {
                    data[i].scale = 0.0f;
                }
            }
            if (++data[i].parManId >= 0x3C) {
                data[i].time = data[i].parManId = 0;
                data[i].scale = 0.0f;
            }
        }
    }
}

static void AikunEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[6]].hookData;
    data = par->data + b->particleOfs[6];
    if (data[0].time != 0) {
        AikunEffectDataUpdate(&data[0], 3);
    }
    if (data[3].time != 0) {
        AikunEffectDataUpdate(&data[3], 3);
    }
}

static void AikunEffectCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[6]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[6];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 3; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        {
            GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 50.0f;
    }
}

static void AikunImpactCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[6]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[6];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    s32 i;

    data += 3;
    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 3; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        {
            GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
            GXColor *cp;

            cp = &col;
            data[i].color = *cp;
        }
        data[i].scale = 50.0f;
    }
}

// NONMATCHING: 98.9% - constant-load scheduling only
static void AikunEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        if (data->parManId >= i * 10 + 60) {
            data[i].scale = 0.0f;
        } else if (data->parManId >= i * 10) {
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            data[i].scale *= 1.04f;
            data[i].color.a *= 0.9f;
        }
    }
    if (++data->parManId >= 0x50) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}

static void LaserAirEffectUpdate(SdBullet *b, Mtx mtx)
{
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[10]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[10];
    GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
    Vec p;
    s32 i;

    {
        Vec dir = { 0.0f, 0.0f, 0.0f };
        Vec *dp;

        dir.x = mtx[0][2];
        dir.y = mtx[1][2];
        dir.z = mtx[2][2];
        dp = &dir;
        p = *dp;
    }
    PSVECScale(&p, &p, -80.0f);
    PSVECAdd(&b->pos, &p, &p);
    for (i = 0; i < 0x14; i++) {
        if (data[i].time == 0) {
            data[i].time = 1;
            data[i].parManId = 0;
            {
                Vec v = { 0.0f, 0.0f, 0.0f };
                Vec *vp;

                vp = &v;
                data[i].vel = *vp;
            }
            {
                Vec acc = { 0.0f, 0.0f, 0.0f };
                Vec *ap;

                ap = &acc;
                data[i].accel = *ap;
            }
            data[i].pos = p;
            data[i].scale = 45.0f;
            data[i].color = col;
            return;
        }
    }
}

static void LaserEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[10]].hookData;
    data = par->data + b->particleOfs[10];
    LaserEffectDataUpdate(data, 0x14);
}

// NONMATCHING: 98.4% - constant-load scheduling only
static void LaserEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    GXColor col = { 0x00, 0xFF, 0xFF, 0xB4 };
    s32 i;

    for (i = 0; i < num; i++) {
        if (data[i].time != 0) {
            data[i].scale *= 0.98f;
            if (data[i].parManId <= 6) {
                data[i].color.r = 0xFF - (0xFF - col.r) * data[i].parManId / 6;
                data[i].color.g = 0xFF - (0xFF - col.g) * data[i].parManId / 6;
                data[i].color.b = 0xFF - (0xFF - col.b) * data[i].parManId / 6;
            }
            data[i].color.a *= 0.85f;
            if (++data[i].parManId >= 0x14) {
                data[i].time = data[i].parManId = 0;
                data[i].scale = 0.0f;
            }
        }
    }
}

// NONMATCHING: 99.2% - constant-load scheduling only
static void KoopaArmEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;
    s32 i;

    par = Hu3DData[sys->effMdl[3]].hookData;
    data = par->data + b->particleOfs[3];
    if (data->time != 0) {
        for (i = 0; i < 8; i++) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            data[i].scale *= 1.04f;
            data[i].color.a *= 0.9f;
        }
        if (++data->parManId >= 0x3C) {
            data->time = data->parManId = 0;
            for (i = 0; i < 8; i++) {
                data[i].scale = 0.0f;
            }
        }
    }
}

static void StarEffectUpdate(SdBullet *b)
{
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    par = Hu3DData[sys->effMdl[8]].hookData;
    data = par->data + b->particleOfs[8];
    if (data->time != 0) {
        StarEffectDataUpdate(data, 0xC);
    }
}

static void KoopaArmImpactCreate(SdBullet *b, Mtx mtx)
{
    Mtx tmp;
    Mtx rot;
    HU3DPARTICLE *par = Hu3DData[sys->effMdl[8]].hookData;
    HU3DPARTICLEDATA *data = par->data + b->particleOfs[8];
    Vec dir = { 0.0f, 1.0f, 1.5f };
    Vec dir2 = { 0.0f, 1.0f, -0.25f };
    s32 i;

    PSMTXCopy(mtx, tmp);
    tmp[0][3] = tmp[1][3] = tmp[2][3] = 0.0f;
    PSVECNormalize(&dir, &dir);
    PSVECNormalize(&dir2, &dir2);
    data->time = 1;
    data->parManId = 0;
    for (i = 0; i < 8; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f * (float)i));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 25.0f);
        data[i].color.a = 0xFF;
        data[i].scale = 30.0f;
    }
    for (i = 8; i < 0xC; i++) {
        {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            pp = &pos;
            data[i].pos = *pp;
        }
        PSMTXRotRad(rot, 'z', 0.017453292f * (60.0f + 90.0f * (float)(i - 8)));
        PSMTXConcat(tmp, rot, rot);
        PSMTXMultVec(rot, &dir2, &data[i].vel);
        PSVECScale(&data[i].vel, &data[i].vel, 40.0f);
        data[i].color.a = 0xFF;
        data[i].scale = 15.0f;
    }
}

// NONMATCHING: 99.1% - constant-load scheduling only
static void StarEffectDataUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        data[i].pos.x += data[i].vel.x;
        data[i].pos.y += data[i].vel.y;
        data[i].pos.z += data[i].vel.z;
        PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
        data[i].scale *= 1.04f;
        if (data[i].scale > 80.0f) {
            data[i].scale = 80.0f;
        }
        data[i].color.a *= 0.95f;
    }
    if (++data->parManId >= 0x3C) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}

// NONMATCHING: 96.6% - ring-angle float expression order
SD_EFFECT_STATIC void SdEffectDustCreateData(Vec *pos, HU3DPARTICLEDATA *a, HU3DPARTICLEDATA *b, float f)
{
    Vec v68 = { 0.0f, 5.0f, 1.0f };
    Vec v5c = { 0.0f, 1.5f, 1.0f };
    Vec v50 = { 0.0f, 1.0f, 1.5f };
    Vec v44 = { 0.0f, 0.0f, 1.0f };
    Vec v38 = { 0.0f, 0.15f, 1.0f };
    Mtx m;
    Mtx m2;
    Mtx rot;
    float sc;
    float sc2;
    s32 i;

    PSMTXIdentity(m);
    PSMTXCopy(m, m2);
    m[0][3] = pos->x;
    m[1][3] = pos->y;
    m[2][3] = pos->z;
    PSVECNormalize(&v68, &v68);
    PSVECNormalize(&v5c, &v5c);
    PSVECNormalize(&v50, &v50);
    PSVECNormalize(&v44, &v44);
    PSVECNormalize(&v38, &v38);
    a->time = 1;
    for (i = 0; i < 0x30; i++) {
        a[i].parManId = 0;
        {
            Vec p = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            p.x = m[0][3];
            p.y = m[1][3];
            p.z = m[2][3];
            pp = &p;
            a[i].pos = *pp;
        }
        a[i].color.r = a[i].color.g = a[i].color.b = a[i].color.a = 0xFF;
    }
    for (i = 0; i < 0x20; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (360.0f * (float)i * 0.03125f));
        PSMTXConcat(m2, rot, rot);
        PSMTXMultVec(rot, &v38, &a[i].vel);
        PSVECScale(&a[i].vel, &a[i].vel, 40.0f * f);
        if (i % 2 != 0) {
            sc = 50.0f * f;
        } else {
            sc = 60.0f * f;
        }
        a[i].scale = sc;
    }
    for (i = 0x20; i < 0x30; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (360.0f * (float)i * 0.0625f));
        PSMTXConcat(m2, rot, rot);
        PSMTXMultVec(rot, &v68, &a[i].vel);
        PSVECScale(&a[i].vel, &a[i].vel, 40.0f * f);
        if (i % 2 != 0) {
            sc2 = 50.0f * f;
        } else {
            sc2 = 40.0f * f;
        }
        a[i].scale = sc2;
    }
    b->time = 1;
    for (i = 0; i < 0x19; i++) {
        b[i].parManId = 0;
        {
            Vec p = { 0.0f, 0.0f, 0.0f };
            Vec *pp;

            p.x = m[0][3];
            p.y = m[1][3];
            p.z = m[2][3];
            pp = &p;
            b[i].pos = *pp;
        }
        b[i].color.r = b[i].color.g = b[i].color.b = b[i].color.a = 0xFF;
    }
    for (i = 0; i < 1; i++) {
        {
            Vec v = { 0.0f, 1.0f, 0.0f };
            Vec *vp;

            vp = &v;
            b[i].vel = *vp;
        }
        PSVECScale(&b[i].vel, &b[i].vel, 15.0f * f);
        b[i].scale = 100.0f * f;
    }
    for (i = 1; i < 4; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (120.0f * (float)i));
        PSMTXMultVec(rot, &v5c, &b[i].vel);
        PSVECScale(&b[i].vel, &b[i].vel, 15.0f * f);
        b[i].scale = 100.0f * f;
    }
    for (i = 4; i < 9; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (72.0f * (float)i));
        PSMTXMultVec(rot, &v50, &b[i].vel);
        PSVECScale(&b[i].vel, &b[i].vel, 15.0f * f);
        b[i].scale = 100.0f * f;
    }
    for (i = 9; i < 16; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (51.5f * (float)i));
        PSMTXMultVec(rot, &v44, &b[i].vel);
        PSVECScale(&b[i].vel, &b[i].vel, 15.0f * f);
        b[i].scale = 100.0f * f;
    }
    for (i = 16; i < 21; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (72.0f * (float)i));
        PSMTXMultVec(rot, &v50, &b[i].vel);
        PSVECScale(&b[i].vel, &b[i].vel, -15.0f * f);
        b[i].scale = 100.0f * f;
    }
    for (i = 21; i < 24; i++) {
        PSMTXRotRad(rot, 'y', 0.017453292f * (120.0f * (float)i));
        PSMTXMultVec(rot, &v5c, &b[i].vel);
        PSVECScale(&b[i].vel, &b[i].vel, -15.0f * f);
        b[i].scale = 100.0f * f;
    }
    for (i = 0x18; i < 0x19; i++) {
        {
            Vec v = { 0.0f, 1.0f, 0.0f };
            Vec *vp;

            vp = &v;
            b[i].vel = *vp;
        }
        PSVECScale(&b[i].vel, &b[i].vel, -12.0f * f);
        b[i].scale = 100.0f * f;
    }
}

// NONMATCHING: 99.3% - constant-load scheduling only
SD_EFFECT_STATIC void SdEffectFlameUpdate(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        if (data[i].scale != 0.0f) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            if (data->parManId % 2 != 0) {
                data[i].zRot += 45.0f;
            }
            data[i].scale *= 1.04f;
            if (data[i].scale > 320.0f) {
                data[i].scale = 320.0f;
            }
            data[i].color.a *= 0.9f;
            if (data[i].color.a < 2) {
                data[i].scale = 0.0f;
            }
        }
    }
    if (++data->parManId >= 0x3C) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}

// NONMATCHING: 99.5% - constant-load scheduling only
SD_EFFECT_STATIC void SdEffectFlameUpdateData(HU3DPARTICLEDATA *data, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        if (data[i].scale != 0.0f) {
            data[i].pos.x += data[i].vel.x;
            data[i].pos.y += data[i].vel.y;
            data[i].pos.z += data[i].vel.z;
            PSVECScale(&data[i].vel, &data[i].vel, 0.9f);
            data[i].scale *= 1.05f;
            if (data[i].scale > 320.0f) {
                data[i].scale = 320.0f;
            }
            data[i].color.r *= 0.995f;
            data[i].color.g *= 0.98f;
            data[i].color.b *= 0.9f;
            data[i].color.a *= 0.92f;
            if (data[i].color.a < 2) {
                data[i].scale = 0.0f;
            }
        }
    }
    if (++data->parManId >= 0x3C) {
        data->time = data->parManId = 0;
        for (i = 0; i < num; i++) {
            data[i].scale = 0.0f;
        }
    }
}

void SdBulletDraw(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx m;
    SdMachine *mach;
    SdBullet *bul;
    s16 mdl;
    s32 i;
    s32 j;
    s32 k;

    if (MgSeqModeGet() == 5) {
        Hu3DModelObjDrawInit();
        for (i = 0; i < 2; i++) {
            mach = &sys->machine[i];
            if (mach->gunNo == 4 || mach->gunNo == 1) {
                mdl = mach->mount->bullet->model;
                Hu3DModelAttrReset(mdl, 1);
                for (j = 0; j < mach->gunNum; j++) {
                    for (k = 0; k < mach->bulletNum; k++) {
                        bul = &mach->mount[j].bullet[k];
                        if (bul->state != 0) {
                            PSMTXTrans(m, bul->pos.x, bul->pos.y, bul->pos.z);
                            PSMTXConcat(*mtx, m, m);
                            {
                                Vec saved;
                                Vec z = { 0.0f, 0.0f, 0.0f };
                                Vec *zp;

                                z.x = m[0][3];
                                z.y = m[1][3];
                                z.z = m[2][3];
                                zp = &z;
                                saved = *zp;
                                PSMTXConcat(m, bul->mtx, m);
                                m[0][3] = saved.x;
                                m[1][3] = saved.y;
                                m[2][3] = saved.z;
                            }
                            Hu3DModelObjDraw(mdl, bulletObjTbl[mach->gunNo], m);
                        }
                    }
                }
                Hu3DModelAttrSet(mdl, 1);
            }
        }
    }
}

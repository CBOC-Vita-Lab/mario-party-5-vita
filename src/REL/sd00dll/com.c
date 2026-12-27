#include "game/gamework.h"
#include "game/pad.h"

#include "REL/sd00dll.h"
#include "REL/sd00dll/machine.h"

// TODO(shared header): REL/sd00dll.h (owned by another worker)
extern int rand8(void);
s32 SdRabbitCheck(void);
void SdRabbitPosGet(Vec *pos);
void SdRabbitZAxisGet(Vec *axis);
// math.h is not included (its inline sqrtf shifts the rodata)
double atan2(double y, double x);
double sin(double x);
double cos(double x);

void SdMachineParamSet(SdMachine *m, s32 tire, s32 body, s32 armor, s32 gun);
#define SD_CLAMP_PARAM(v) ((v) > 8 ? 8 : ((v) < 1 ? 1 : (v)))

static float ComObjDistGet(SdMachine *m, Vec *dir);
static s32 ComNextModeFarGet(SdMachine *m);
static s32 ComNextModeNearGet(SdMachine *m);
static void ComStageObjPosGet(Vec *dst, SdMachine *m);
static void ComRandomizeMachine(SdMachine *m, s32 a, s32 b, s32 c);

// comDataTbl[cpuType][sys->mode]: CPU level per game mode
static s32 comDataTbl[12][3] = {
    { 1, 2, 2 },
    { 1, 2, 2 },
    { 2, 1, 2 },
    { 2, 1, 1 },
    { 2, 1, 1 },
    { 2, 3, 3 },
    { 3, 2, 2 },
    { 3, 3, 3 },
    { 3, 3, 3 },
    { 3, 3, 3 },
    { 3, 3, 3 },
    { 5, 5, 5 },
};

static Vec ComFwdGet(SdMachine *m)
{
    Vec v = { 0.0f, 0.0f, 0.0f };

    v.x = m->mtx[0][2];
    v.y = m->mtx[1][2];
    v.z = m->mtx[2][2];
    return v;
}

static Vec ComRightGet(SdMachine *m)
{
    Vec v = { 0.0f, 0.0f, 0.0f };

    v.x = m->mtx[0][0];
    v.y = m->mtx[1][0];
    v.z = m->mtx[2][0];
    return v;
}

// NONMATCHING: 31% - remaining diffs are codegen only: by-value Vec arg temp copies via pointer, a switch (mine) vs if-chain (orig) on level, one cmplwi-vs-li/cmplw; 19 Dec sweep fixed two inverted float compares (od>=0, dist>=1000)
void SdComMain(SdMachine *m)
{
    s32 flags[5] = { 0, 0, 0, 0, 0 };
    s32 lvlTbl[3] = { 5, 3, 1 };
    Mtx rotM;
    Vec fwdN;
    Vec fwdBack;
    Vec rightN;
    Vec rightBack;
    Vec objPos;
    Vec objTgt;
    Vec objDir;
    Vec tgtPos;
    Vec tgtVel;
    Vec aimPos;
    Vec velN;
    Vec diff;
    Vec diffNeg;
    Vec tmp;
    Vec tmp2;
    Vec q;
    Vec zero;
    float dObj;
    float dist;
    float ang;
    float thr;
    float lim;
    float chk;
    float best;
    float f;
    float od;
    float d;
    float dotA;
    float dotB;
    s32 avail;
    s32 i;
    s32 fire;
    s32 t;
    SdCom *com;
    SdMachine *e;
    SdBullet *b;

    com = &m->com;
    e = m->enemy;
    HuPadStkX[m->padNo] = 0;
    HuPadBtnDown[m->padNo] = 0;
    HuPadBtn[m->padNo] = 0;
    if (com->mode != 0) {
        HuPadBtn[m->padNo] |= 0x100;
    }
    fwdN = ComFwdGet(m);
    fwdN.y = 0.0f;
    PSVECNormalize(&fwdN, &fwdN);
    PSVECScale(&fwdN, &fwdBack, -1.0f);
    rightN = ComRightGet(m);
    rightN.y = 0.0f;
    PSVECNormalize(&rightN, &rightN);
    PSVECScale(&rightN, &rightBack, -1.0f);
    if (com->cpuType != -1) {
        com->level = comDataTbl[com->cpuType][sys->mode];
    } else {
        com->level = lvlTbl[sys->comLevel];
    }
    if (sys->mode != 0) {
        if (sys->mode == 1) {
            avail = SdFlagCheck();
            SdFlagPosGet(&objPos);
            objTgt = e->pos;
            zero = (Vec) { 0.0f, 0.0f, 0.0f };
            objDir = zero;
        } else {
            avail = SdRabbitCheck();
            SdRabbitPosGet(&objPos);
            objTgt = objPos;
            SdRabbitZAxisGet(&objDir);
        }
        PSVECSubtract(&m->pos, &objPos, &diff);
        dObj = PSVECMag(&diff);
        if (e->unk0 >= 2 || e->unk210 != 0) {
            if (avail == 0) {
                com->mode = 2;
            } else {
                com->mode = ComNextModeNearGet(m);
            }
        } else if (com->level >= 3) {
            if (avail != 0) {
                com->mode = ComNextModeNearGet(m);
            } else {
                com->mode = 2;
            }
        } else if (avail == 0) {
            com->mode = 1;
        } else {
            PSVECSubtract(&e->pos, &objPos, &tmp2);
            if (dObj < PSVECMag(&tmp2)) {
                com->mode = ComNextModeNearGet(m);
            } else {
                com->mode = 1;
            }
        }
    } else {
        com->mode = ComNextModeFarGet(m);
    }
    if (com->mode == 0) {
        return;
    }
    if (rand8() == 0) {
        if (GwPlayerConf[m->side].type != 0 && GwPlayerConf[e->side].type != 0) {
            s32 rc = rand8() % 5;
            s32 rb = rand8() % 5;
            s32 ra = rand8() % 5;
            ComRandomizeMachine(m, ra - 2, rb - 2, rc - 2);
        } else {
            s32 rc = rand8() % 2;
            s32 rb = rand8() % 2;
            s32 ra = rand8() % 2;
            ComRandomizeMachine(m, ra - 1, rb, rc - 1);
        }
    }
    if (com->mode != 7) {
        com->objPos.x = -10000.0f;
    }
    if (com->mode != 4) {
        com->randPos.x = -10000.0f;
    }
    if ((u32)com->mode <= 8) {
        switch (com->mode) {
            case 1:
                aimPos = e->pos;
                tgtPos = aimPos;
                tgtVel = e->vel;
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
            case 2:
                tgtPos = e->pos;
                aimPos = ComRightGet(e);
                PSVECScale(&aimPos, &aimPos, 4.0f * e->unk358);
                PSVECAdd(&aimPos, &e->pos, &aimPos);
                tgtVel = e->vel;
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
            case 3:
                PSVECSubtract(&m->pos, &e->pos, &tmp);
                if (PSVECMag(&tmp) == 0.0f) {
                    tmp = (Vec) { 1.0f, 1.0f, 1.0f };
                }
                PSVECNormalize(&tmp, &tmp);
                PSVECScale(&tmp, &tmp, 300.0f);
                PSVECAdd(&m->pos, &tmp, &tmp);
                tgtPos = tmp;
                aimPos = tgtPos;
                zero = (Vec) { 0.0f, 0.0f, 0.0f };
                tgtVel = zero;
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
            case 4:
                if (com->randPos.x == -10000.0f || com->timer % 90 == 0) {
                    SdStageRandomPosGet(&q, -200.0f);
                    com->randPos = q;
                }
                aimPos = com->randPos;
                tgtPos = aimPos;
                zero = (Vec) { 0.0f, 0.0f, 0.0f };
                tgtVel = zero;
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
            case 5:
                tgtPos = e->pos;
                aimPos = ComRightGet(e);
                PSVECScale(&aimPos, &aimPos, 2.0f * e->unk358);
                PSVECAdd(&aimPos, &e->pos, &aimPos);
                tgtVel = e->vel;
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
            case 6:
                tgtPos = e->pos;
                tmp = ComRightGet(e);
                PSVECScale(&tmp, &tmp, -1.5f);
                q = ComFwdGet(e);
                PSVECScale(&q, &q, -1.0f);
                PSVECAdd(&tmp, &q, &tmp);
                if (PSVECMag(&tmp) == 0.0f) {
                    tmp = (Vec) { 1.0f, 1.0f, 1.0f };
                }
                PSVECNormalize(&tmp, &tmp);
                PSVECScale(&tmp, &aimPos, 2.0f * e->unk358);
                PSVECAdd(&aimPos, &e->pos, &aimPos);
                tgtVel = e->vel;
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
            case 8:
                aimPos = objPos;
                tgtVel = objDir;
                dist = dObj;
                tgtPos = objTgt;
                break;
            case 7:
                tgtPos = e->pos;
                if (com->objPos.x != -10000.0f) {
                    ComStageObjPosGet(&q, m);
                    com->objPos = q;
                }
                if (com->objPos.x != -10000.0f) {
                    aimPos = com->objPos;
                    zero = (Vec) { 0.0f, 0.0f, 0.0f };
                    tgtVel = zero;
                } else {
                    com->objPos.x = e->pos.x;
                    com->objPos.y = e->pos.y;
                    com->objPos.z = e->pos.z;
                    aimPos = com->objPos;
                    tgtVel = e->vel;
                }
                PSVECSubtract(&m->pos, &aimPos, &diff);
                dist = PSVECMag(&diff);
                break;
        }
    }
    if (PSVECMag(&tgtVel) == 0.0f) {
        tgtVel = (Vec) { 1.0f, 1.0f, 1.0f };
    }
    PSVECNormalize(&tgtVel, &velN);
    if (PSVECMag(&diff) == 0.0f) {
        diff = (Vec) { 1.0f, 1.0f, 1.0f };
    }
    PSVECNormalize(&diff, &diff);
    PSVECScale(&diff, &diffNeg, -1.0f);
    dotA = PSVECDotProduct(&velN, &diff);
    dotB = PSVECDotProduct(&fwdN, &diffNeg);
    com->timer = com->timer + 1;
    if ((m->gunNo == 1 || m->gunNo == 6) && com->level != 5) {
        HuPadBtn[m->padNo] |= 0x200;
    }
    if (m->gunNo == 12) {
        if (com->level == 5) {
            if (com->timer % 180 == 0) {
                HuPadBtnDown[m->padNo] |= 0x200;
            }
        } else if (com->level >= 3) {
            if (com->timer % 30 == 0) {
                HuPadBtnDown[m->padNo] |= 0x200;
            }
        } else {
            HuPadBtnDown[m->padNo] |= 0x200;
        }
    }
    if (m->gunNo == 10) {
        b = m->mount->bullet;
        if (b->state != 0) {
            HuPadBtn[m->padNo] |= 0x200;
            PSVECSubtract(&b->pos, &tgtPos, &diff);
            if (PSVECMag(&diff) <= 600.0f) {
                HuPadBtn[m->padNo] &= ~0x200;
            }
        } else if (dist < 600.0f && (HuPadBtn[m->padNo] & 0x200) == 0) {
            HuPadBtnDown[m->padNo] |= 0x200;
            HuPadBtn[m->padNo] |= 0x200;
        }
    }
    if (m->gunNo == 2 || m->gunNo == 5) {
        b = m->mount->cur;
        if (b != NULL && b->state != 0) {
            HuPadBtn[m->padNo] |= 0x200;
            PSVECSubtract(&tgtPos, &b->target0, &diff);
            f = PSVECMag(&diff);
            PSVECSubtract(&b->target1, &b->target0, &diff);
            if (PSVECMag(&diff) >= f) {
                HuPadBtn[m->padNo] &= ~0x200;
            }
        }
    }
    if (dist < 600.0f && m->gunNo == 2 && (HuPadBtn[m->padNo] & 0x200) == 0) {
        HuPadBtnDown[m->padNo] |= 0x200;
        HuPadBtn[m->padNo] |= 0x200;
    }
    com->avoid = 0;
    if (m->state == 1) {
        chk = 150.0f;
    } else {
        if (m->state == 2) {
            chk = 200.0f;
        } else {
            chk = 100.0f;
        }
    }
    if ((sys->stage == 0 || sys->stage == 7) && (m->unk368 & 0x50) == 0) {
        for (i = 0; i < 3; i++) {
            PSVECScale(&fwdN, &tmp, m->unk358 + (chk * (float)(m->unk288 + 3)));
            if (i == 0) {
                PSVECScale(&rightN, &q, m->unk358);
                PSVECAdd(&tmp, &q, &tmp);
            } else if (i == 2) {
                PSVECScale(&rightN, &q, -m->unk358);
                PSVECAdd(&tmp, &q, &tmp);
            }
            PSVECAdd(&tmp, &m->pos, &tmp);
            if (SdStageDistCalc(tmp) < SdStageRadiusCalc()) {
                flags[i] = 1;
            }
        }
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                PSVECScale(&rightN, &tmp, 400.0f + m->unk358);
            } else {
                PSVECScale(&rightN, &tmp, -(400.0f + m->unk358));
            }
            PSVECAdd(&tmp, &m->pos, &tmp);
            d = SdStageDistCalc(tmp);
            if (d < SdStageRadiusCalc() || d == -10000.0f) {
                flags[i + 3] = 1;
            }
        }
    }
    q = fwdN;
    od = ComObjDistGet(m, &q);
    if (od != -10000.0f) {
        if (od >= 0.0f) {
            flags[0] = 1;
        } else {
            flags[2] = 1;
        }
    }
    if (flags[3] != 0) {
        com->avoid = 1;
    } else if (flags[4] != 0) {
        com->avoid = 2;
    } else if (flags[0] != 0 && flags[2] != 0) {
        com->avoid = 1;
    } else if (flags[0] != 0) {
        com->avoid = 1;
    } else if (flags[2] != 0) {
        com->avoid = 2;
    }
    if (com->mode == 7) {
        com->avoid = 0;
    }
    if (com->mode == 8 && dist < 150.0f) {
        com->avoid = 0;
    }
    if (com->avoid == 1) {
        HuPadStkX[m->padNo] = 0x38;
    }
    if (com->avoid == 2) {
        HuPadStkX[m->padNo] = -0x38;
    }
    f = PSVECMag(&tgtVel);
    if (f > 0.1f) {
        if (com->level <= 2) {
            d = f * (dist / (5.0f * (float)m->mount->bullet->param->unk8));
            PSVECNormalize(&tgtVel, &tmp2);
            if (m->gunNo != 2) {
                PSVECScale(&tmp2, &tmp2, d);
            } else {
                PSVECScale(&tmp2, &tmp2, d + (float)(rand8() % 30));
            }
            PSVECAdd(&tgtPos, &tmp2, &tmp2);
        } else {
            tmp2 = tgtPos;
        }
    } else {
        tmp2 = tgtPos;
    }
    PSVECSubtract(&m->pos, &tmp2, &tmp2);
    tmp2.y = 0.0f;
    if (PSVECMag(&tmp2) == 0.0f) {
        tmp2 = (Vec) { 1.0f, 1.0f, 1.0f };
    }
    PSVECNormalize(&tmp2, &tmp2);
    PSMTXRotRad(rotM, 'y', 0.017453292f * -(float)(180.0 * (atan2((double)fwdBack.x, (double)fwdBack.z) / 3.141592653589793)));
    PSMTXMultVec(rotM, &tmp2, &tmp2);
    ang = (float)(180.0 * (atan2((double)tmp2.x, (double)tmp2.z) / 3.141592653589793));
    if (m->gunNo == 12 && dist < 600.0f) {
        ang += 180.0f;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
    }
    if (sys->mode == 0 && (m->gunNo == 3 || m->gunNo == 9)) {
        if (m->gunNo == 3) {
            if (com->level <= 3) {
                if (dist >= 1000.0f) {
                    thr = 10.0f;
                } else {
                    thr = 5.0f;
                }
            } else {
                thr = 2.0f;
            }
        } else if (com->level <= 3) {
            if (dist >= 1000.0f) {
                thr = 45.0f;
            } else {
                thr = 10.0f;
            }
        } else {
            thr = 2.0f;
        }
    } else if (m->gunNo == 4) {
        if (sys->mode == 1 && com->mode == 7) {
            thr = 2.0f;
        } else {
            thr = 15.0f;
        }
    } else if (sys->mode != 1 || com->mode != 8) {
        thr = 2.0f;
    } else {
        thr = 0.5f;
    }
    if (dist < 600.0f) {
        thr += (60.0f * (600.0f - dist)) / 600.0f;
        if (thr > 60.0f) {
            thr = 60.0f;
        }
    }
    fire = 0;
    t = com->timer % 180;
    if (com->level == 5) {
        if (t < 60) {
            fire = 1;
        }
    } else if (com->level == 4) {
        if (t < 90) {
            fire = 1;
        }
    } else if (com->level == 3) {
        if (t < 120) {
            fire = 1;
        }
    } else if (com->level == 2) {
        if (t < 150) {
            fire = 1;
        }
    } else {
        fire = 1;
    }
    if (ang <= thr) {
        if (ang >= -thr && fire == 1 && (HuPadBtn[m->padNo] & 0x200) == 0) {
            HuPadBtnDown[m->padNo] |= 0x200;
            HuPadBtn[m->padNo] |= 0x200;
        }
    }
    PSVECSubtract(&m->pos, &aimPos, &diff);
    if (PSVECMag(&diff) <= 200.0f) {
        diff = tmp2;
    }
    PSMTXRotRad(rotM, 'y', 0.017453292f * -(float)(180.0 * (atan2((double)fwdBack.x, (double)fwdBack.z) / 3.141592653589793)));
    PSMTXMultVec(rotM, &diff, &diff);
    ang = (float)(180.0 * (atan2((double)diff.x, (double)diff.z) / 3.141592653589793));
    if (ang >= thr) {
        if (com->turnDir != 1) {
            com->turnDir = 1;
            com->turnWait = (s32)(30.0f + (0.25f * (float)com->level));
            com->turnTimer = 0;
        }
    } else if (ang <= -thr) {
        if (com->turnDir != 2) {
            com->turnDir = 2;
            com->turnWait = (s32)(30.0f + (0.25f * (float)com->level));
            com->turnTimer = 0;
        }
    } else {
        com->turnDir = 0;
        com->turnTimer = 0;
        com->turnWait = 0;
    }
    com->turnTimer = com->turnTimer + 1;
    if (com->turnTimer >= com->turnWait && com->avoid == 0) {
        switch (com->turnDir) {
            case 0:
                com->stick = com->stick * 0.9f;
                break;
            case 1:
                com->stick = com->stick - 8.0f;
                break;
            case 2:
                com->stick = com->stick + 8.0f;
                break;
        }
        if (m->param[0] < 3) {
            lim = 60.0f - (4.0f * (float)(3 - m->param[0]));
        } else {
            lim = 60.0f;
        }
        if (com->stick > lim) {
            com->stick = lim;
        } else if (com->stick < -lim) {
            com->stick = -lim;
        }
        HuPadStkX[m->padNo] = (s8)com->stick;
    }
    if (m->unk0 == 3) {
        if (m->unk4 == 0) {
            if (sys->stage == 0) {
                if (com->mode == 8 && dist < 1000.0f) {
                    PSVECSubtract(&m->pos, &aimPos, &tmp);
                } else {
                    best = 10000.0f;
                    for (i = 0; i < 5; i++) {
                        if (sys->basePos[i].x != -10000.0f) {
                            PSVECSubtract(&m->pos, &sys->basePos[i], &diff);
                            d = PSVECMag(&diff);
                            if (best > d) {
                                best = d;
                                tmp = diff;
                            }
                        }
                    }
                }
            } else if (sys->stage == 7) {
                tmp = m->pos;
                if (PSVECMag(&m->pos) >= 1500.0f) {
                    PSVECScale(&tmp, &tmp, -1.0f);
                }
                if (PSVECMag(&tmp) == 0.0f) {
                    tmp = (Vec) { 1.0f, 1.0f, 1.0f };
                }
                PSVECNormalize(&tmp, &tmp);
            }
            if (PSVECMag(&tmp) == 0.0f) {
                tmp = (Vec) { 1.0f, 1.0f, 1.0f };
            }
            PSVECNormalize(&tmp, &tmp);
            ang = (float)(180.0 * (atan2((double)tmp.x, (double)tmp.z) / 3.141592653589793));
            ang = ang - (float)(180.0 * (atan2((double)fwdN.x, (double)fwdN.z) / 3.141592653589793));
            if (ang > 180.0f) {
                ang -= 360.0f;
            }
            if (ang < -180.0f) {
                ang += 360.0f;
            }
            com->stickX = (float)(-56.0 * sin((3.141592653589793 * (double)ang) / 180.0));
            com->stickY = (float)(56.0 * cos((3.141592653589793 * (double)ang) / 180.0));
            return;
        }
        HuPadStkX[m->padNo] = (s8)com->stickX;
        HuPadStkY[m->padNo] = (s8)com->stickY;
    }
}

// Exact match (19 Dec match-up): the two atan2 angles go into ang2/angB and are subtracted.
static float ComObjDistGet(SdMachine *m, Vec *dir)
{
    Vec v;
    Vec sv;
    Vec p;
    Vec one;
    float cosA;
    float angB;
    float cosB;
    float rad;
    float cosv;
    float ang2;
    s32 lvl;
    s32 i;
    SdBox *box;
    SdCom *com;

    p = m->pos;
    com = &m->com;
    lvl = 7 - com->level;
    cosA = 12.0f * (float)lvl;
    if (sys->box == 0) {
        return 0.0f;
    }
    cosA = (float)cos((3.141592653589793 * (double)cosA) / 180.0);
    cosB = (float)cos(1.3089969389957472);
    dir->y = 0.0f;
    if (PSVECMag(dir) == 0.0f) {
        *dir = (Vec) { 1.0f, 1.0f, 1.0f };
    }
    PSVECNormalize(dir, dir);
    for (i = 0; i < 8; i++) {
        box = &sys->box[i];
        if (box->unk14 != -1 && box->active != 0 && box->type != 4 && box->type != 5) {
            if (box->type == 0) {
                rad = 150.0f + m->unk358;
                cosv = cosB;
            } else {
                rad = m->unk358 + (100.0f * (float)lvl);
                cosv = cosA;
            }
            PSVECAdd(&box->pos, &box->obj->pos, &v);
            PSVECSubtract(&v, &p, &v);
            sv = v;
            if (box->obj->type == 1) {
                v.y = 0.0f;
            }
            ang2 = PSVECMag(&v);
            if (!(ang2 > (rad + box->radius))) {
                if (PSVECMag(&v) == 0.0f) {
                    v = (Vec) { 1.0f, 1.0f, 1.0f };
                }
                PSVECNormalize(&v, &v);
                if (!(PSVECDotProduct(dir, &v) < cosv)) {
                    ang2 = (float)(180.0 * (atan2((double)v.x, (double)v.z) / 3.141592653589793));
                    angB = (float)(180.0 * (atan2((double)dir->x, (double)dir->z) / 3.141592653589793));
                    ang2 = ang2 - angB;
                    if (ang2 > 180.0f) {
                        ang2 -= 360.0f;
                    }
                    if (ang2 < -180.0f) {
                        ang2 = 360.0f + ang2;
                    }
                    return ang2;
                }
            }
        }
    }
    return -10000.0f;
}

static s32 ComNextModeFarGet(SdMachine *m)
{
    SdCom *com;
    SdMachine *e;
    s32 mhp;
    s32 ehp;
    s32 r;

    com = &m->com;
    e = m->enemy;
    mhp = m->hp / e->param[3];
    ehp = e->hp / e->param[3];
    if (GwPlayerConf[e->side].type == 0) {
        if (com->level == 5) {
            if (e->com.unk84 != 0) {
                return 4;
            }
            if (com->timer % 180 == 0) {
                r = rand8() % 100;
                if (r < 15) {
                    return 1;
                }
                if (r < 45) {
                    return 0;
                }
                if (r < 90) {
                    return 4;
                }
                return 3;
            }
            return com->mode;
        }
        if (com->level == 3) {
            if (e->com.unk84 != 0) {
                return 4;
            }
            if (com->timer % 180 == 0) {
                r = rand8() % 100;
                if (r < 20) {
                    return 4;
                }
                if (r < 25) {
                    return 3;
                }
                goto common;
            }
            if (com->mode == 4 || com->mode == 3) {
                return com->mode;
            }
            goto common;
        }
        if (com->level == 2) {
            if (com->timer % 180 == 0) {
                r = rand8() % 100;
                if (r < 10) {
                    return 4;
                }
                goto common;
            }
            if (com->mode == 4) {
                return com->mode;
            }
            goto common;
        }
        goto common;
    }
    if (com->mode == 4) {
        if (com->timer % 30 != 0) {
            return com->mode;
        }
        goto common;
    }
    if (com->timer % 240 == 0) {
        return 4;
    }
common:
    if (mhp > ehp) {
        return 1;
    }
    if (mhp == ehp && e->unk210 == 0 && m->unk210 != 0) {
        if (com->level < 3) {
            return 1;
        }
        return 2;
    }
    if (e->unk0 >= 2 || e->unk210 != 0) {
        if (com->level < 3) {
            return 2;
        }
        return 1;
    }
    if (m->unk210 != 0) {
        if (com->level <= 3) {
            return 1;
        }
        return 2;
    }
    if ((m->gunNo == 6 || m->gunNo == 11) && e->gunNo != 6 && e->gunNo != 11 && m->hp > 4) {
        return 7;
    }
    if (m->unk28C > e->unk28C && m->unk288 < e->unk288) {
        if (e->gunNo == 12) {
            return 5;
        }
        return 6;
    }
    return 1;
}

static s32 ComNextModeNearGet(SdMachine *m)
{
    SdCom *com;
    SdMachine *e;
    s32 r;

    com = &m->com;
    e = m->enemy;
    if (GwPlayerConf[e->side].type == 0) {
        if (com->timer % 60 == 0) {
            r = rand8() % 100;
            if (com->level == 5) {
                if (r < 80) {
                    return 4;
                }
                return 8;
            }
            if (com->level == 3) {
                if (r < 20) {
                    return 4;
                }
                return 8;
            }
            if (com->level == 2) {
                if (r < 10) {
                    return 4;
                }
                return 8;
            }
            goto common;
        }
        if (com->level != 1) {
            return com->mode;
        }
        goto common;
    }
    if (com->mode == 4) {
        if (com->timer % 30 != 0) {
            return com->mode;
        }
        goto common;
    }
    if (com->timer % 240 == 0) {
        return 4;
    }
common:
    return 8;
}

static void ComStageObjPosGet(Vec *dst, SdMachine *m)
{
    SdBox *box;
    s32 i;
    SdCom *com = &m->com;
    SdMachine *e = m->enemy;
    SdBox *best = NULL;
    Vec def = { -10000.0f, 0.0f, 0.0f };
    Vec v;
    s32 bestPri = 10000;
    float bestDist = 10000.0f;
    float d;

    if (e->param[3] == 1) {
        *dst = e->pos;
        return;
    }
    if (sys->box != 0) {
        for (i = 0; i < 8; i++) {
            box = &sys->box[i];
            if (box->unk14 != -1 && box->active != 0 && box->type < 4 && box->obj->priority != 0
                && bestPri >= box->obj->priority) {
                PSVECSubtract(&m->pos, &box->pos, &v);
                d = PSVECMag(&v);
                if (!(bestDist < d)) {
                    bestDist = d;
                    bestPri = box->obj->priority;
                    best = box;
                }
            }
        }
    }
    if (best != 0) {
        *dst = best->pos;
        return;
    }
    *dst = def;
}

static void ComRandomizeMachine(SdMachine *m, s32 a, s32 b, s32 c)
{
    SdMachineParamSet(m, m->tireNo, m->bodyNo, m->armorNo, m->gunNo);
    m->param[1] = m->param[1] + a;
    m->param[0] = m->param[0] + b;
    m->param[2] = m->param[2] + c;
    m->param[0] = SD_CLAMP_PARAM(m->param[0]);
    m->param[1] = SD_CLAMP_PARAM(m->param[1]);
    m->param[2] = SD_CLAMP_PARAM(m->param[2]);
    m->param[3] = SD_CLAMP_PARAM(m->param[3]);
    m->param[4] = SD_CLAMP_PARAM(m->param[4]);
}

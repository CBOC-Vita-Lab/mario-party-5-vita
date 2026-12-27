#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/effect.h"

#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/object.h"
#include "string.h"

extern double sin(double x);

#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))
#define M562_CLAMP(x, lo, hi) (((x) > (hi)) ? (hi) : (((x) < (lo)) ? (lo) : (x)))
#define M562_ABS(x) (((x) >= 0.0f) ? (x) : -(x))

struct M562SunBombs_s;

// One sun bomb thrown by Bowser, size 0x78
typedef struct M562SunBomb_s {
    /* 0x00 */ struct M562SunBombs_s *bombs;
    /* 0x04 */ u16 state;
    /* 0x06 */ char unk6[2];
    /* 0x08 */ s16 timer;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ s16 kind;
    /* 0x0E */ char unkE[2];
    /* 0x10 */ s32 active;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ s32 landed;
    /* 0x1C */ float glow;
    /* 0x20 */ s32 pushed;
    /* 0x24 */ s16 mdl24;
    /* 0x26 */ s16 mdl26;
    /* 0x28 */ s16 mdl28;
    /* 0x2A */ s16 mdl2A;
    /* 0x2C */ s16 mdl2C;
    /* 0x2E */ s16 mdl2E;
    /* 0x30 */ s16 mdl30;
    /* 0x32 */ char unk32[2];
    /* 0x34 */ float scale;
    /* 0x38 */ Vec pos;
    /* 0x44 */ Vec ofs;
    /* 0x50 */ Vec start;
    /* 0x5C */ Vec goal;
    /* 0x68 */ float velY;
    /* 0x6C */ float velX;
    /* 0x70 */ char unk70[4];
    /* 0x74 */ float velZ;
} M562SunBomb;

// Sun bomb set, size 0x2A8
typedef struct M562SunBombs_s {
    /* 0x000 */ void **boss;     // boss object; its first word is the M562Work pointer
    /* 0x004 */ M562SunBomb bomb[5];
    /* 0x25C */ s16 count;
    /* 0x25E */ s16 mdl25E;
    /* 0x260 */ s16 mdl260;
    /* 0x262 */ s16 mdl262;
    /* 0x264 */ s16 mdl264;
    /* 0x266 */ s16 mdl266;
    /* 0x268 */ s16 mdl268;
    /* 0x26A */ s16 mdl26A;
    /* 0x26C */ s16 mot26C;
    /* 0x26E */ s16 mot26E;
    /* 0x270 */ s16 mot270;
    /* 0x272 */ s16 mot272;
    /* 0x274 */ s16 mot274;
    /* 0x276 */ char unk276[0x1E];
    /* 0x294 */ s32 blocked;     // a blocking disc around center is active
    /* 0x298 */ Vec center;
    /* 0x2A4 */ float radius;
} M562SunBombs;

// TODO(shared header): prototypes of other units of this module
float (*fn_1_1010C(void *boss))[4];
void fn_1_21B68(M562Camera *cam, u16 axis, s32 time, float amp, float decay, float speed);
s32 fn_1_934(s32 seId, Vec *pos);

void fn_1_1EE3C(M562SunBombs *bombs, void **boss);
void fn_1_1F138(M562SunBombs *bombs);
void fn_1_1F208(M562SunBombs *bombs);
M562SunBomb *fn_1_1F298(M562SunBombs *bombs, Vec *pos);
static void fn_1_1F324(M562SunBomb *bomb, M562SunBombs *bombs_);
static void fn_1_1F818(M562SunBomb *bomb);
static void fn_1_1F870(M562SunBomb *bomb);

void fn_1_1EE3C(M562SunBombs *bombs, void **boss)
{
    s16 mdl;
    s32 i;
    M562SunBomb *bomb;

    memset(bombs, 0, sizeof(M562SunBombs));
    bombs->boss = boss;
    mdl = Hu3DModelCreateData(0x75001B);
    bombs->mdl25E = mdl;
    Hu3DModelAttrSet(mdl, 1);
    bombs->mot26C = Hu3DJointMotionData(mdl, 0x750050);
    Hu3DMotionSet(mdl, bombs->mot26C);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750023);
    bombs->mdl260 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    bombs->mot26E = Hu3DJointMotionData(mdl, 0x750058);
    Hu3DMotionSet(mdl, bombs->mot26E);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750024);
    bombs->mdl262 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    bombs->mot270 = Hu3DJointMotionData(mdl, 0x750059);
    Hu3DMotionSet(mdl, bombs->mot270);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750025);
    bombs->mdl264 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    bombs->mot272 = Hu3DJointMotionData(mdl, 0x75005A);
    Hu3DMotionSet(mdl, bombs->mot272);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750026);
    bombs->mdl266 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    bombs->mot274 = Hu3DJointMotionData(mdl, 0x75005B);
    Hu3DMotionSet(mdl, bombs->mot274);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750015);
    bombs->mdl268 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x750016);
    bombs->mdl26A = mdl;
    Hu3DModelAttrSet(mdl, 1);
    for (i = 0; i < 5; i++) {
        bomb = &bombs->bomb[i];
        fn_1_1F324(bomb, bombs);
    }
}

void fn_1_1F138(M562SunBombs *bombs)
{
    s32 i;
    M562SunBomb *bomb;

    Hu3DModelKill(bombs->mdl26A);
    Hu3DModelKill(bombs->mdl268);
    Hu3DMotionKill(bombs->mot274);
    Hu3DModelKill(bombs->mdl266);
    Hu3DMotionKill(bombs->mot272);
    Hu3DModelKill(bombs->mdl264);
    Hu3DMotionKill(bombs->mot270);
    Hu3DModelKill(bombs->mdl262);
    Hu3DMotionKill(bombs->mot26E);
    Hu3DModelKill(bombs->mdl260);
    Hu3DMotionKill(bombs->mot26C);
    Hu3DModelKill(bombs->mdl25E);
    for (i = 0; i < 5; i++) {
        bomb = &bombs->bomb[i];
        fn_1_1F818(bomb);
    }
    memset(bombs, 0, sizeof(M562SunBombs));
}

void fn_1_1F208(M562SunBombs *bombs)
{
    void **boss = bombs->boss;
    Vec up = { 0.0f, 1.0f, 0.0f };
    s32 i;
    M562SunBomb *bomb;

    for (i = 0; i < 5; i++) {
        bomb = &bombs->bomb[i];
        fn_1_1F870(bomb);
    }
    bombs->blocked = 0;
}

M562SunBomb *fn_1_1F298(M562SunBombs *bombs, Vec *pos)
{
    s32 i;
    M562SunBomb *bomb;
    M562SunBomb *found = NULL;

    for (i = 0; i < 5; i++) {
        bomb = &bombs->bomb[i];
        if (bomb->active == 0) {
            bomb->goal = *pos;
            bomb->active = 1;
            bombs->count++;
            found = bomb;
            break;
        }
    }
    return found;
}

static void fn_1_1F324(M562SunBomb *bomb, M562SunBombs *bombs_)
{
    M562SunBombs *bombs = bombs_;
    void **boss = bombs->boss;
    M562Work *work = *boss;
    M562Camera *camera = &work->camera[0];
    s16 mdl;

    memset(bomb, 0, sizeof(M562SunBomb));
    bomb->bombs = bombs_;
    mdl = Hu3DModelLink(bombs->mdl25E);
    bomb->mdl24 = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, bombs->mot26C);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelLink(bombs->mdl260);
    bomb->mdl26 = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, bombs->mot26E);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelLink(bombs->mdl262);
    bomb->mdl28 = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, bombs->mot270);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelLink(bombs->mdl264);
    bomb->mdl2A = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, bombs->mot272);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelLink(bombs->mdl266);
    bomb->mdl2C = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSet(mdl, bombs->mot274);
    Hu3DMotionSpeedSet(mdl, 8.96f);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelLink(bombs->mdl268);
    bomb->mdl2E = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelLink(bombs->mdl26A);
    bomb->mdl30 = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
}

static void fn_1_1F818(M562SunBomb *bomb)
{
    Hu3DModelKill(bomb->mdl2A);
    Hu3DModelKill(bomb->mdl28);
    Hu3DModelKill(bomb->mdl26);
    Hu3DModelKill(bomb->mdl24);
    memset(bomb, 0, sizeof(M562SunBomb));
}

// NONMATCHING: register allocation of temporaries differs (logic matches the asm)
static void fn_1_1F870(M562SunBomb *bomb)
{
    M562SunBombs *bombs = bomb->bombs;
    void **boss = bombs->boss;
    M562Work *work = (M562Work *)*boss;
    M562Player *player = &work->player;
    M562Camera *camera = &work->camera[0];
    Vec delta;
    Vec pos;
    s32 pushed;
    Vec ofs = { 0.0f, 50.0f, 100.0f };
    Vec *op = &ofs;
    float (*mp)[4];
    Vec ofs2;
    float t;
    float dist;
    float yOfs;
    float groundY;
    float lim;
    float s;
    float a;
    float b;
    float c;

    ofs2 = *op;
    if (bomb->active == 0 && bomb->state > 1) {
        Hu3DModelAttrSet(bomb->mdl24, 1);
        Hu3DModelAttrSet(bomb->mdl26, 1);
        Hu3DModelAttrSet(bomb->mdl28, 1);
        Hu3DModelAttrSet(bomb->mdl2A, 1);
        Hu3DModelAttrSet(bomb->mdl2C, 1);
        Hu3DModelAttrSet(bomb->mdl2E, 1);
        Hu3DModelAttrSet(bomb->mdl30, 1);
        bomb->state = 0;
    }
    yOfs = 0.0f;
    switch (bomb->state) {
        case 0:
            bomb->kind = 0;
            Hu3DModelAttrSet(bomb->mdl24, 1);
            Hu3DModelAttrSet(bomb->mdl26, 1);
            Hu3DModelAttrSet(bomb->mdl28, 1);
            Hu3DModelAttrSet(bomb->mdl2A, 1);
            Hu3DModelAttrSet(bomb->mdl2C, 1);
            Hu3DModelAttrSet(bomb->mdl2E, 1);
            Hu3DModelAttrSet(bomb->mdl30, 1);
            bomb->landed = 0;
            bomb->glow = 120.0f;
            bomb->pushed = 0;
            bomb->state = 1;
        case 1:
            if (bomb->active != 0) {
                bomb->scale = 0.0f;
                Hu3DModelScaleSet(bomb->mdl24, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(bomb->mdl24, 1);
                Hu3DModelScaleSet(bomb->mdl2E, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(bomb->mdl2E, 1);
                mp = fn_1_1010C(boss);
                Hu3DMtxTransGet(mp, &pos);
                PSVECAdd(&pos, &ofs2, &bomb->pos);
                bomb->landed = 0;
                bomb->timer = 0;
                bomb->state = 2;
            }
            break;
        case 2:
            mp = fn_1_1010C(boss);
                Hu3DMtxTransGet(mp, &pos);
            PSVECAdd(&pos, &ofs2, &bomb->pos);
            t = (float)bomb->timer / 30.0f;
            t = M562_CLAMP01(t);
            s = 2.0f * t;
            bomb->scale = s;
            Hu3DModelScaleSet(bomb->mdl24, s, s, s);
            s = s * 1.5f;
            Hu3DModelScaleSet(bomb->mdl2E, s, s, s);
            bomb->timer++;
            if (bomb->landed != 0) {
                bomb->landed = 0;
                bomb->start = bomb->pos;
                bomb->timer = 0;
                bomb->state = 3;
            }
            break;
        case 3:
            t = (float)bomb->timer / 40.0f;
            if (t < 0.4f) {
                a = t / 0.4f;
                a = (float)sin(3.141592653589793 * (90.0f * a) / 180.0);
                bomb->pos.y = bomb->start.y + 250.0f * a;
            } else {
                a = (t - 0.4f) / 0.6f;
                a = (float)sin(3.141592653589793 * (90.0f + 90.0f * a) / 180.0);
                bomb->pos.y = bomb->goal.y + a * (250.0f + (bomb->start.y - bomb->goal.y));
            }
            bomb->pos.x = bomb->start.x + t * (bomb->goal.x - bomb->start.x);
            bomb->pos.z = bomb->start.z + t * (bomb->goal.z - bomb->start.z);
            if (++bomb->timer >= 40) {
                bomb->pos = bomb->goal;
                bomb->pos.y = 0.0f;
                Hu3DMotionTimeSet(bomb->mdl26, 0.0f);
                Hu3DMotionSpeedSet(bomb->mdl26, 0.5f);
                Hu3DModelAttrReset(bomb->mdl26, 1);
                bomb->timer = 0;
                bomb->state = 4;
                fn_1_934(0x8AB, &bomb->pos);
                s = 1.0f;
                Hu3DModelScaleSet(bomb->mdl2E, s, s, s);
                fn_1_21B68(camera, 1, 50, 40.0f, 0.6f, 90.0f);
                omVibrate(player->unk14, 10, 12, 0);
            }
            break;
        case 4:
            Hu3DMotionTimeSet(bomb->mdl28, 0.0f);
            if (bomb->timer < 10) {
                t = (float)bomb->timer / 10.0f;
                t = 1.0f - M562_CLAMP01(t);
                t = 0.3f + 0.7f * t;
                s = 2.0f * t;
                bomb->scale = s;
                Hu3DModelScaleSet(bomb->mdl24, s, s, s);
            } else if (bomb->timer == 10) {
                Hu3DModelAttrSet(bomb->mdl24, 1);
            }
            t = (float)bomb->timer / 60.0f;
            bomb->glow = 100.0f + 100.0f * t;
            bomb->timer++;
            if (bomb->timer == 10) {
                s = 1.0f;
                Hu3DModelScaleSet(bomb->mdl28, s, s, s);
                Hu3DMotionTimeSet(bomb->mdl28, 0.0f);
                Hu3DModelAttrReset(bomb->mdl28, 1);
            } else if (bomb->timer > 10 && bomb->timer < 40) {
                t = (float)(bomb->timer - 10) / 30.0f;
                t = M562_CLAMP01(t);
                yOfs = 300.0 * sin(3.141592653589793 * (180.0f * t) / 180.0);
            } else if (bomb->timer >= 60) {
                bomb->kind = 1;
                Hu3DModelAttrSet(bomb->mdl24, 1);
                Hu3DModelAttrSet(bomb->mdl26, 1);
                bomb->timer = 0;
                bomb->state = 5;
                bomb->glow = 40.0f;
            }
            break;
        case 6:
            if (bomb->timer == 0) {
                fn_1_934(0x8AE, &bomb->pos);
            }
            bomb->kind = 2;
            t = 2.5 * sin(3.141592653589793 * (180.0f * ((float)bomb->timer / 40.0f)) / 180.0);
            Hu3DModelScaleSet(bomb->mdl2C, t, t, t);
            Hu3DModelAttrReset(bomb->mdl2C, 1);
            if (bomb->timer == 20) {
                Hu3DModelAttrSet(bomb->mdl28, 1);
                Hu3DModelAttrReset(bomb->mdl2A, 1);
                s = 1.5f;
                Hu3DModelScaleSet(bomb->mdl2A, s, s, s);
                s = 2.0f;
                Hu3DModelScaleSet(bomb->mdl30, s, s, s);
                Hu3DModelAttrReset(bomb->mdl30, 1);
            }
            if (++bomb->timer >= 40) {
                Hu3DModelAttrSet(bomb->mdl2E, 1);
                Hu3DModelAttrSet(bomb->mdl2C, 1);
                bomb->timer = 0;
                bomb->state = 7;
            }
            break;
        case 7:
            t = (bomb->pos.y - 50.0f) / 150.0f;
            t = 2.0f + 2.0f * M562_CLAMP01(t);
            Hu3DModelScaleSet(bomb->mdl30, t, t, t);
            break;
        case 8:
            t = (float)bomb->timer / 10.0f;
            a = M562_CLAMP01(t);
            t = bomb->scale * (1.0f - a);
            Hu3DModelScaleSet(bomb->mdl24, t, t, t);
            t = t * 1.5f;
            Hu3DModelScaleSet(bomb->mdl2E, t, t, t);
            if (++bomb->timer >= 10) {
                Hu3DModelAttrSet(bomb->mdl24, 1);
                Hu3DModelAttrSet(bomb->mdl26, 1);
                Hu3DModelAttrSet(bomb->mdl28, 1);
                Hu3DModelAttrSet(bomb->mdl2E, 1);
                Hu3DModelAttrSet(bomb->mdl2A, 1);
                Hu3DModelAttrSet(bomb->mdl30, 1);
                Hu3DModelAttrSet(bomb->mdl2C, 1);
                bomb->timer = 0;
                bomb->state = 10;
            }
            break;
        case 9:
            if (bomb->kind == 0 || bomb->kind == 1) {
                if ((bomb->timer & 1) != 0) {
                    Hu3DModelAttrSet(bomb->mdl28, 1);
                    Hu3DModelAttrSet(bomb->mdl2E, 1);
                } else {
                    Hu3DModelAttrReset(bomb->mdl28, 1);
                    Hu3DModelAttrReset(bomb->mdl2E, 1);
                }
            } else if (bomb->kind == 2) {
                if ((bomb->timer & 1) != 0) {
                    Hu3DModelAttrSet(bomb->mdl2A, 1);
                    Hu3DModelAttrSet(bomb->mdl30, 1);
                } else {
                    Hu3DModelAttrReset(bomb->mdl2A, 1);
                    Hu3DModelAttrReset(bomb->mdl30, 1);
                }
            }
            if (++bomb->timer >= 60) {
                Hu3DModelAttrSet(bomb->mdl24, 1);
                Hu3DModelAttrSet(bomb->mdl26, 1);
                Hu3DModelAttrSet(bomb->mdl28, 1);
                Hu3DModelAttrSet(bomb->mdl2E, 1);
                Hu3DModelAttrSet(bomb->mdl2A, 1);
                Hu3DModelAttrSet(bomb->mdl30, 1);
                Hu3DModelAttrSet(bomb->mdl2C, 1);
                bomb->timer = 0;
                bomb->state = 10;
            }
            break;
        case 10:
            bomb->timer = 0;
            bomb->active = 0;
            bombs->count--;
            break;
    }
    pushed = 0;
    if (bombs->blocked != 0 && bomb != player->unk134) {
        PSVECSubtract(&bomb->pos, &bombs->center, &delta);
        delta.y = 0.0f;
        dist = PSVECMag(&delta);
        if (dist < bombs->radius && dist > bombs->radius - 100.0f) {
            if (delta.x != 0.0f || delta.z != 0.0f) {
                PSVECNormalize(&delta, &delta);
            } else {
                delta.z = 1.0f;
            }
            PSVECScale(&delta, &delta, bombs->radius - dist);
            PSVECAdd(&bomb->pos, &delta, &pos);
            if (pos.z < bombs->center.z) {
                pos.z += 0.1f * (bombs->center.z - pos.z);
            }
            bomb->pos = pos;
            bomb->pushed = 1;
            pushed = 1;
        }
    }
    if (bomb != player->unk134) {
        if (bomb->state >= 5) {
            groundY = (bomb->pos.z < -360.0f) ? 55.0f : 0.0f;
            if (bomb->pos.y > groundY) {
                bomb->velY -= 1.5f;
                bomb->pos.x += bomb->velX;
                bomb->pos.z += bomb->velZ;
                bomb->pos.y += bomb->velY;
                if (bomb->pos.y <= 0.0f) {
                    bomb->velX = bomb->velZ = 0.0f;
                    bomb->pos.y = groundY;
                    bomb->velY = 0.0f;
                }
            }
        }
        if (bomb->state >= 4 && pushed == 0) {
            bomb->pos.x = M562_CLAMP(bomb->pos.x, -1125.0f, 1125.0f);
            bomb->pos.z = M562_CLAMP(bomb->pos.z, bomb->pos.z, 600.0f);
            if (bomb->pos.z < -360.0f && bomb->pos.y < 55.0f) {
                c = M562_ABS(-360.0f - bomb->pos.z);
                b = M562_ABS(55.0f - bomb->pos.y);
                if (b < c) {
                    bomb->pos.y = 55.0f;
                    if (bomb->state <= 7) {
                        bomb->timer = 0;
                        bomb->state = 9;
                    }
                } else {
                    bomb->pos.z = -360.0f;
                }
            }
        }
    }
    PSVECAdd(&bomb->pos, &bomb->ofs, &pos);
    Hu3DModelPosSet(bomb->mdl24, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(bomb->mdl26, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(bomb->mdl28, pos.x, pos.y + yOfs, pos.z);
    Hu3DModelPosSet(bomb->mdl2A, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(bomb->mdl2C, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(bomb->mdl2E, pos.x, 0.0f, pos.z);
    Hu3DModelPosSet(bomb->mdl30, pos.x, 0.0f, pos.z);
    if (bomb->active != 0 && bomb != player->unk134 && bomb->state >= 3 && bomb->state < 9) {
        fn_1_2CE8C((M562ColList *)((char *)work + 0x288C), 5, 0, &bomb->pos, 300.0f, (s32)bomb);
    }
}

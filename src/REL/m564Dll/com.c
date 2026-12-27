#include "game/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/frand.h"
#include "game/mg/actman.h"
#include "game/pad.h"
#include "math.h"

#include "REL/m564Dll.h"

void MgActorPosGet(MGACTOR *actorP, HuVecF *pos); // TODO(shared header): game/mg/actman.h

void fn_1_9AC0(M564Player *player);
void fn_1_9ADC(M564Player *player);
void fn_1_9C00(M564Player *player, s16 state);
void fn_1_9C20(M564Player *player);
void fn_1_9D28(M564Player *player);
void fn_1_9D90(M564Player *player);
void fn_1_9E30(M564Player *player);
void fn_1_9EB8(M564Player *player);
void fn_1_A008(M564Player *player);
s32 fn_1_A218(M564Player *player, s16 bombNo);
s16 fn_1_A38C(M564Player *player);
s16 fn_1_A594(M564Player *player);
s32 fn_1_A678(M564Player *player);
f32 fn_1_A6C0(M564Player *player);
void fn_1_A780(M564Player *player, s16 target);
void fn_1_A830(M564Player *player, s16 target);
s32 fn_1_A8D8(M564Player *player, s32 arg1);
s32 fn_1_AB2C(M564Player *player, M564Player *other);
s32 fn_1_AD38(M564Player *player);
s32 fn_1_B00C(M564Player *player);
s32 fn_1_B2DC(M564Player *player);
f32 fn_1_B380(Point3d *a, Point3d *b, Point3d *c, Point3d *out);

void fn_1_9AC0(M564Player *player) {
    player->aiState = 0;
    player->aiBomb = -1;
    player->aiPlayer = -1;
}

void fn_1_9ADC(M564Player *player) {
    s16 tbl[4] = { 0x64, 0x50, 0x3C, 0x28 };

    if (player->player->mode == 0) {
        if (player->hasBomb != 0 && lbl_1_bss_1E8[player->bombNo]->unk22 < tbl[player->dif]) {
            player->btnDown = 0x100;
            fn_1_9C00(player, 0);
            return;
        }
        switch (player->aiState) {
            case 0:
                fn_1_9C20(player);
                return;
            case 1:
                fn_1_9D28(player);
                return;
            case 2:
                fn_1_9D90(player);
                return;
            case 3:
                fn_1_9E30(player);
                return;
            case 4:
                fn_1_9EB8(player);
                break;
        }
    }
}

void fn_1_9C00(M564Player *player, s16 state) {
    if (state != player->aiState) {
        player->aiState = state;
        player->aiTimer = 0;
    }
}

void fn_1_9C20(M564Player *player) {
    if (fn_1_AD38(player) != 0) {
        fn_1_9C00(player, 3);
        return;
    }
    if (fn_1_B00C(player) != 0) {
        fn_1_9C00(player, 2);
        return;
    }
    if (fn_1_B2DC(player) != 0) {
        fn_1_9C00(player, 1);
        return;
    }
    if (player->hasBomb != 0) {
        fn_1_A008(player);
        return;
    }
    player->aiBomb = fn_1_A38C(player);
    if (player->aiBomb != -1) {
        fn_1_9C00(player, 4);
        return;
    }
}

void fn_1_9D28(M564Player *player) {
    player->aiTimer++;
    fn_1_A8D8(player, 1);
    if (player->aiTimer >= 0x1E) {
        fn_1_9C00(player, 0);
    }
}

void fn_1_9D90(M564Player *player) {
    Point3d pos;

    player->aiTimer++;
    if (player->aiTimer >= 0xA) {
        if (fn_1_902C(&player->pos, &pos) != 0) {
            player->target = pos;
            player->aiTimer = 0;
        } else {
            fn_1_9C00(player, 0);
        }
    }
    fn_1_A8D8(player, 1);
}

void fn_1_9E30(M564Player *player) {
    if (fn_1_AD38(player) == 0) {
        fn_1_9C00(player, 0);
        return;
    }
    if (fn_1_A8D8(player, 1) != 0) {
        fn_1_9C00(player, 0);
    }
}

void fn_1_9EB8(M564Player *player) {
    s16 res;

    if (player->dif >= 2) {
        if (fn_1_AD38(player) != 0) {
            fn_1_9C00(player, 3);
            return;
        }
        if (fn_1_B00C(player) != 0) {
            fn_1_9C00(player, 2);
            return;
        }
    }
    if (fn_1_8D60(player->aiBomb) == 0) {
        fn_1_9C00(player, 0);
        return;
    }
    res = fn_1_8340(&player->pos, player->player->actor->rotY);
    MgActorPosGet(lbl_1_bss_1E8[player->aiBomb]->actor, &player->target);
    if (res != -1) {
        player->aiBomb = -1;
        player->btnDown = 0x100;
        fn_1_9C00(player, 0);
        return;
    }
    fn_1_A8D8(player, 0);
}

void fn_1_A008(M564Player *player) {
    s32 tbl[4] = { 0x50, 0x55, 0x5A, 0x64 };
    Point3d vec;
    f32 dist;
    f32 ang;

    if (player->aiPlayer == -1) {
        player->aiPlayer = fn_1_A594(player);
    }
    if (player->aiPlayer != -1) {
        player->target = lbl_1_bss_100[player->aiPlayer]->pos;
        dist = fn_1_13F0(&player->pos, &player->target, &vec);
        if (dist >= 170.0f && dist <= 450.0f) {
            ang = 180.0 * (atan2(vec.x, vec.z) / 3.141592653589793);
            ang = fabs(fn_1_1338(player->player->actor->rotY, ang));
            if (ang < 20.0f && fn_1_A678(player) != 0 && (s32) frandmod(0x64U) < tbl[player->dif]) {
                player->btnDown = 0x100;
                player->aiPlayer = -1;
                return;
            }
            fn_1_A8D8(player, 0);
        }
        if (dist > 450.0f) {
            fn_1_A8D8(player, 0);
        }
    }
}

s32 fn_1_A218(M564Player *player, s16 bombNo) {
    s16 tbl[4] = { 0x78, 0x6E, 0x64, 0x5A };
    f32 dist;
    f32 other;
    s32 i;

    if (fn_1_8D60(bombNo) == 0) {
        return 0;
    }
    if (lbl_1_bss_1E8[bombNo]->unk22 < tbl[player->dif]) {
        return 0;
    }
    dist = fn_1_13A4(&player->pos, &lbl_1_bss_1E8[bombNo]->pos);
    for (i = 0; i < 4; i++) {
        if (player->no != i && fn_1_5E5C(i) == 0) {
            other = fn_1_13A4(&lbl_1_bss_100[i]->pos, &lbl_1_bss_1E8[bombNo]->pos);
            if (other < dist) {
                return 0;
            }
        }
    }
    return 1;
}

s16 fn_1_A38C(M564Player *player) {
    Point3d pos;
    f32 dist;
    f32 best;
    s16 bestNo;
    s32 i;

    bestNo = -1;
    best = 9999.9f;
    for (i = 0; i < 0xF; i++) {
        if (fn_1_A218(player, i) != 0) {
            MgActorPosGet(lbl_1_bss_1E8[i]->actor, &pos);
            dist = fn_1_13A4(&player->pos, &pos);
            if (dist < best) {
                best = dist;
                bestNo = i;
            }
        }
    }
    return bestNo;
}

s16 fn_1_A594(M564Player *player) {
    f32 best;
    f32 dist;
    s16 bestNo;
    s32 i;

    bestNo = -1;
    best = 9999.9f;
    for (i = 0; i < 4; i++) {
        if (player->no != i && fn_1_5E5C(i) == 0) {
            dist = fn_1_13A4(&lbl_1_bss_100[i]->pos, &player->pos);
            if (dist < best && dist > 170.0f) {
                best = dist;
                bestNo = i;
            }
        }
    }
    return bestNo;
}

s32 fn_1_A678(M564Player *player) {
    if (fn_1_A6C0(player) < 120.0f) {
        return 0;
    }
    return 1;
}

f32 fn_1_A6C0(M564Player *player) {
    f32 best;
    f32 dist;
    s32 i;

    best = 9999.9f;
    for (i = 0; i < 4; i++) {
        if (i != player->no && fn_1_5E5C(i) == 0) {
            dist = fn_1_13A4(&player->pos, &lbl_1_bss_100[i]->pos);
            if (dist < best) {
                best = dist;
            }
        }
    }
    return best;
}

void fn_1_A780(M564Player *player, s16 target) {
    Point3d vec;
    f32 ang;

    fn_1_13F0(&player->pos, &lbl_1_bss_100[target]->pos, &vec);
    ang = 180.0 * (atan2(vec.x, vec.z) / 3.141592653589793);
    ang += 100.0f;
    player->player->actor->rotY = ang;
}

void fn_1_A830(M564Player *player, s16 target) {
    Point3d vec;

    fn_1_13F0(&player->pos, &lbl_1_bss_100[target]->pos, &vec);
    PSVECNormalize(&vec, &vec);
    PSVECScale(&vec, &vec, 101.0f);
    PSVECAdd(&lbl_1_bss_100[target]->pos, &vec, &player->target);
}

s32 fn_1_A8D8(M564Player *player, s32 arg1) {
    f32 tbl[4] = { 0.8f, 0.9f, 1.0f, 1.0f };
    Point3d vec;
    f32 ang;
    f32 dist;
    f32 diff;
    f32 dir;

    dist = fn_1_13F0(&player->pos, &player->target, &vec);
    if (dist < 10.0f) {
        return 1;
    }
    if (arg1 != 0) {
        dir = player->player->actor->rotY;
        ang = fn_1_12D4(&player->pos, &player->target);
        diff = fn_1_1338(dir, ang);
        if (fabs(diff) < 15.0) {
            dir += diff;
        } else if (diff < 0.0f) {
            dir -= 15.0f;
        } else {
            dir += 15.0f;
        }
        vec.x = sin((3.141592653589793 * dir) / 180.0);
        vec.z = cos((3.141592653589793 * dir) / 180.0);
        vec.y = 0.0f;
    } else {
        PSVECNormalize(&vec, &vec);
    }
    player->stkX = 56.0f * vec.x * tbl[player->dif];
    player->stkY = 56.0f * -vec.z * tbl[player->dif];
    return 0;
}

s32 fn_1_AB2C(M564Player *player, M564Player *other) {
    Point3d end;
    Point3d hit;
    Point3d dir;
    f32 yaw;
    f32 dist;

    if (other->hasBomb == 0) {
        return 0;
    }
    yaw = other->player->actor->rotY;
    end.x = other->pos.x + (550.0 * sin((3.141592653589793 * yaw) / 180.0));
    end.z = other->pos.z + (550.0 * cos((3.141592653589793 * yaw) / 180.0));
    end.y = other->pos.y;
    dist = fn_1_B380(&player->pos, &other->pos, &end, &hit);
    if (dist > 150.0f || dist < 0.0f) {
        return 0;
    }
    PSVECSubtract(&player->pos, &hit, &dir);
    if (PSVECMag(&dir) == 0.0f) {
        return 0;
    }
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, 150.0f);
    PSVECAdd(&player->pos, &dir, &player->target);
    player->target.y = 0.0f;
    if (PSVECMag(&player->target) > 425.0f) {
        PSVECScale(&dir, &dir, 10.0f);
        PSVECSubtract(&hit, &dir, &player->target);
    }
    return 1;
}

s32 fn_1_AD38(M564Player *player) {
    s32 tbl[4] = { 0, 0x1E, 0x3C, 0x64 };
    s32 i;

    if ((s32) frandmod(0x64U) < tbl[player->dif]) {
        for (i = 0; i < 4; i++) {
            if (player->no != i && fn_1_5E5C(i) == 0) {
                if (fn_1_AB2C(player, lbl_1_bss_100[i]) != 0) {
                    fn_1_9C00(player, 3);
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 fn_1_B00C(M564Player *player) {
    s32 tbl[4] = { 0x3C, 0x50, 0x5A, 0x64 };
    Point3d pos;

    if ((s32) frandmod(0x64U) < tbl[player->dif] && fn_1_902C(&player->pos, &pos) != 0) {
        player->target = pos;
        fn_1_A8D8(player, 1);
        return 1;
    }
    return 0;
}

s32 fn_1_B2DC(M564Player *player) {
    s32 tbl[4] = { 0x2D, 0x1E, 0xA, 0 };

    if ((s32) frandmod(0x64U) < tbl[player->dif]) {
        fn_1_118C(&lbl_1_data_D8, 0.0f, 400.0f, &player->target);
        return 1;
    }
    return 0;
}

f32 fn_1_B380(Point3d *a, Point3d *b, Point3d *c, Point3d *out) {
    Point3d v1;
    Point3d v2;
    Point3d v3;
    Point3d v4;
    f32 sq;
    f32 t;

    PSVECSubtract(c, b, &v1);
    PSVECSubtract(a, b, &v2);
    sq = PSVECSquareMag(&v1);
    t = PSVECDotProduct(&v1, &v2) / sq;
    if (t < 0.0f || t > 1.0f) {
        return -1.0f;
    }
    PSVECScale(&v1, &v3, t);
    PSVECAdd(b, &v3, out);
    PSVECSubtract(&v3, &v2, &v4);
    return PSVECMag(&v4);
}

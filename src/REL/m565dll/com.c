#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m565dll.h"

#define M565_WRAPD(v) ((v) > 180.0 ? (v) - 360.0 : (((v) <= -180.0) ? 360.0 + (v) : (v)))
#define M565_WRAP(v) ((v) > 180.0f ? (v) - 360.0f : (((v) <= -180.0f) ? 360.0f + (v) : (v)))

#define M565_ABS(v) (((v) >= 0) ? (v) : -(v))
#define M565_SOLID(c) ((c)->state == 0x64 || (c)->state == 0x65)
#define M565_IN(v) ((v) >= 0 && (v) < 10)

// swap two entries of the candidate lists
#define M565_SWAP(x, y)                         \
    do {                                        \
        M565Cell *tc = lbl_1_bss_7844[x];       \
        s16 td;                                 \
        lbl_1_bss_7844[x] = lbl_1_bss_7844[y];  \
        lbl_1_bss_7844[y] = tc;                 \
        td = lbl_1_bss_7832[x];                 \
        lbl_1_bss_7832[x] = lbl_1_bss_7832[y];  \
        lbl_1_bss_7832[y] = td;                 \
    } while (0)

// other units of this module
void fn_1_A10(Vec *pos, float *vol, float *pan);

void fn_1_9EAC(M565Com *com, M565Player *player);
void fn_1_9FF4(M565Com *com);
void fn_1_A024(M565Com *com);
void fn_1_A050(M565Com *com);
s32 fn_1_A9D4(M565Com *com);
s32 fn_1_AB14(M565Com *com);
s32 fn_1_AC18(M565Com *com);
s32 fn_1_AEF4(M565Com *com);
s32 fn_1_B600(M565Com *com);
s32 fn_1_B96C(M565Com *com);
void fn_1_BD0C(M565Com *com);
void fn_1_BE54(M565Com *com, s16 *outCnt, M565Cell **out);
void fn_1_C1E8(M565Com *com, s16 state);
void fn_1_C368(M565Com *com, s16 col, s16 row, s16 state);
void fn_1_C62C(M565Com *com, M565Cell **out);
void fn_1_C9C8(s16 dx, s16 dz, s16 *out);
void fn_1_CAD8(s16 dir, s16 *dx, s16 *dz);
void fn_1_CBB4(s16 *out, float angle);
M565Player *fn_1_CDD8(M565Com *com, M565Cell *cell);
s32 fn_1_CE68(M565Com *com);
s32 fn_1_E534(M565Com *com, M565Cell *cell, float *dir, s32 line);
s32 fn_1_E714(M565Com *com, M565Cell *cell, s32 line);

// skill tables, indexed by M565Com.dif
static s32 lbl_1_data_B28[4] = { 2, 0xA, 0xF, 0x14 };
static u32 lbl_1_data_B38[4] = { 0, 0, 0x1F4, 0x3E8 };
static u32 lbl_1_data_B48[4] = { 0, 0, 0x1F4, 0x3E8 };
static u32 lbl_1_data_B58[4] = { 0x1770, 0x1388, 0xBB8, 0x7D0 };
static s32 lbl_1_data_B68[4] = { 0x5DC, 0x9C4, 0xDAC, 0xFA0 };
static s32 lbl_1_data_B78[4] = { 0x5DC, 0x9C4, 0xDAC, 0xFA0 };

static s16 lbl_1_bss_7830;
static s16 lbl_1_bss_7832[9];
static M565Cell *lbl_1_bss_7844[9];
static M565Cell *lbl_1_bss_7868[10];

void fn_1_9EAC(M565Com *com, M565Player *player)
{
    memset(com, 0, 0x54);
    com->player = player;
    com->active = GwPlayerConf[player->no].type;
    com->dif = (GwPlayerConf[player->no].dif == 3) ? 0
        : ((GwPlayerConf[player->no].dif == 2) ? 1 : ((GwPlayerConf[player->no].dif == 1) ? 2 : 3));
    com->atkTimer = lbl_1_data_B28[com->dif] + frand() % (lbl_1_data_B28[com->dif] / 2);
}

void fn_1_9FF4(M565Com *com)
{
    memset(com, 0, 0x54);
}

void fn_1_A024(M565Com *com)
{
    com->actTime = 0;
    com->prio = 4;
    com->action = 0;
    com->step = 0;
    com->moveMode = 0;
}

// random action duration: 60..90 frames
#define M565_ACT_TIME() ((s32)(60.0f + 30.0f * ((frand() % 10000) / 10000.0f)))

void fn_1_A050(M565Com *com)
{
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    M565Cell *cell;
    s32 r;

    com->btnDown = 0;
    com->stkX = 0;
    com->stkY = 0;
    com->btn = 0;
    if (player->fallen != 0) {
        return;
    }
    cell = &stage->cell[player->gridZ][player->gridX];
    if (com->actTime <= 0) {
        fn_1_A024(com);
    }
    if (com->prio > 0 && (cell->state == 0x65 || cell->state == 0x66)) {
        if (frand() % 10000 < lbl_1_data_B38[com->dif]) {
            com->action = 0;
            com->step = 0;
            com->actTime = M565_ACT_TIME();
            com->prio = 3;
            goto chain;
        }
        com->target = player->unk80;
        com->action = 1;
        com->step = 0;
        com->actTime = M565_ACT_TIME();
        com->prio = 0;
    }
    else {
chain:
        if (com->prio > 1) {
            if (cell->unk34 != 0) {
                if (frand() % 10000 < lbl_1_data_B48[com->dif]) {
                    com->action = 0;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 3;
                }
                else {
                    com->action = 3;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 1;
                }
            }
            else if (player->mgPlayer->stunType == 5) {
                com->action = 2;
                com->step = 0;
                com->actTime = M565_ACT_TIME();
                com->prio = 1;
            }
            else {
                goto chain2;
            }
        }
        else {
chain2:
            if (com->prio > 2 && player->unk80 != 0 && player->unk84 < 350.0f) {
                if (frand() % 10000 < lbl_1_data_B58[com->dif]) {
                    com->target = player->unk80;
                    com->action = 5;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 2;
                }
                else {
                    com->target = player->unk80;
                    com->action = 4;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 2;
                }
            }
            else if (com->prio > 3) {
                r = frand() % 10000;
                if (r < lbl_1_data_B68[com->dif]) {
                    com->action = 0;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 3;
                }
                else if (r < lbl_1_data_B68[com->dif] + lbl_1_data_B78[com->dif]) {
                    com->action = 6;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 3;
                }
                else {
                    com->target = player->unk80;
                    com->action = 5;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 3;
                }
            }
        }
    }
    switch (com->action) {
        case 0:
            if (fn_1_A9D4(com) != 0) {
                com->actTime = 0;
            }
            break;
        case 1:
            if (fn_1_AB14(com) != 0) {
                com->actTime = 0;
            }
            break;
        case 2:
            if (fn_1_AEF4(com) != 0) {
                com->actTime = 0;
            }
            break;
        case 3:
            if (fn_1_AC18(com) != 0) {
                com->actTime = 0;
            }
            break;
        case 4:
            if (fn_1_AEF4(com) != 0) {
                com->actTime = 0;
            }
            break;
        case 5:
            if (fn_1_B600(com) != 0) {
                com->actTime = 0;
            }
            break;
        case 6:
            if (fn_1_B96C(com) != 0) {
                com->actTime = 0;
            }
            break;
    }
    if (com->actTime != 0) {
        com->actTime--;
    }
}

s32 fn_1_A9D4(M565Com *com)
{
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    M565Cell *cell;
    M565Cell *found;

    cell = &stage->cell[player->gridZ][player->gridX];
    if (cell->state != 0x64 && cell->state != 0x65) {
        fn_1_C62C(com, &found);
        if (found != 0) {
            com->goalCol = found->col;
            com->goalRow = found->row;
            fn_1_CE68(com);
            com->action = 6;
            com->step = 0;
            com->actTime = M565_ACT_TIME();
            com->prio = 3;
        }
    }
    return 0;
}

s32 fn_1_AB14(M565Com *com)
{
    s16 cnt;
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    s32 ret = 0;
    M565Cell *cell;

    switch (com->step) {
        case 0:
            fn_1_BE54(com, &cnt, lbl_1_bss_7868);
            if (cnt != 0) {
                cell = lbl_1_bss_7868[0];
                com->goalCol = cell->col;
                com->goalRow = cell->row;
            }
            else {
                fn_1_BD0C(com);
            }
            com->step++;
        case 1:
            if (fn_1_CE68(com) != 0) {
                cell = &stage->cell[player->gridZ][player->gridX];
                if (cell->state == 0x64 || cell->state == 0x65) {
                    ret = 1;
                }
                com->step = 0;
            }
            break;
    }
    return ret;
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
s32 fn_1_AC18(M565Com *com)
{
    Vec dir;
    s16 oct;
    s16 dx;
    s16 dz;
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    s32 ret = 0;
    s32 ok;
    M565Cell *cell;

    switch (com->step) {
        case 0:
            ok = 0;
            cell = &stage->cell[player->gridZ][player->gridX];
            if (cell->unk34 != 0 && cell->unk38 != 0 && cell->unk38->active != 0) {
                PSVECSubtract(player->pos, &cell->unk38->pos, &dir);
                dir.y = 0.0f;
                PSVECNormalize(&dir, &dir);
                fn_1_CBB4(&oct, M565_WRAPD(HuAtan(dir.x, dir.z)));
                fn_1_CAD8(oct, &dx, &dz);
                com->goalCol = player->gridX + dx * 3;
                com->goalRow = player->gridZ + dz * 3;
                ok = 1;
            }
            if (ok == 0) {
                fn_1_BD0C(com);
            }
            com->step++;
        case 1:
            if (fn_1_CE68(com) != 0) {
                cell = &stage->cell[player->gridZ][player->gridX];
                if (cell->unk34 == 0) {
                    ret = 1;
                }
                com->step = 0;
            }
            break;
    }
    return ret;
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
s32 fn_1_AEF4(M565Com *com)
{
    Vec dir;
    Vec a;
    Vec b;
    s16 oct;
    s16 dx;
    s16 dz;
    s16 cx;
    s16 cz;
    s16 best;
    float dot;
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    s32 ret;
    s32 i;
    M565Cell *bestCell;
    M565Cell *c;
#ifdef TARGET_PC
    c = NULL;
#endif

    if (player->unk80 == 0) {
        return 1;
    }
    if (player->unk80->fallen != 0) {
        return 1;
    }
    ret = 0;
    switch (com->step) {
        case 0:
            fn_1_BD0C(com);
            if (frand() % 10000 < 0x1B58) {
                PSVECSubtract(player->pos, player->unk80->pos, &dir);
                dir.y = 0.0f;
                PSVECNormalize(&dir, &dir);
                fn_1_CBB4(&oct, M565_WRAPD(HuAtan(dir.x, dir.z)));
                best = 0;
                bestCell = NULL;
                for (i = 0; i < 3; i++) {
                    fn_1_CAD8((oct + 2 - i) % 8, &dx, &dz);
                    cx = player->gridX + dx * 3;
                    cz = player->gridZ + dz * 3;
                    if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
                        c = &stage->cell[cz][cx];
                        if (best < c->nearCnt) {
                            best = c->nearCnt;
                            bestCell = c;
                        }
                    }
                    cx = player->gridX + dx;
                    cz = player->gridZ + dz;
                    if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
                        c = &stage->cell[cz][cx];
                        if (best < c->nearCnt) {
                            best = c->nearCnt;
                            bestCell = c;
                        }
                    }
                    fn_1_CAD8((oct + i - 2) % 8, &dx, &dz);
                    cx = player->gridX + dx * 3;
                    cz = player->gridZ + dz * 3;
                    if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
                        c = &stage->cell[cz][cx];
                        if (best < c->nearCnt) {
                            best = c->nearCnt;
                            bestCell = c;
                        }
                    }
                    cx = player->gridX + dx;
                    cz = player->gridZ + dz;
                    // ORIGINAL BUG: c is not updated here, the cell of the previous probe is tested again
                    if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10 &&
#ifdef TARGET_PC
                        c != NULL && /* PORT: `c` is stale and uninitialised if no earlier probe was in range */
#endif
                        best < c->nearCnt) {
                        best = c->nearCnt;
                        bestCell = c;
                    }
                }
                if (bestCell != 0) {
                    com->goalCol = bestCell->col;
                    com->goalRow = bestCell->row;
                }
                else {
                    fn_1_BD0C(com);
                }
            }
            com->step++;
        case 1:
            if (fn_1_CE68(com) != 0) {
                com->step = 0;
            }
            if (player->unk80 != 0 && player->unk84 < 120.0f) {
                a.x = HuSin(player->rot->y);
                a.y = 0.0f;
                a.z = HuCos(player->rot->y);
                b.x = HuSin(player->unk80->rot->y);
                b.y = 0.0f;
                b.z = HuCos(player->unk80->rot->y);
                dot = PSVECDotProduct(&a, &b);
                if (dot < 0.0f) {
                    com->target = player->unk80;
                    com->action = 5;
                    com->step = 0;
                    com->actTime = M565_ACT_TIME();
                    com->prio = 2;
                }
            }
            break;
    }
    if (com->actTime <= 0) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_B600(M565Com *com)
{
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    s32 ret;
    float th;

    if (com->target == 0) {
        return 1;
    }
    if (com->target->fallen != 0) {
        return 1;
    }
    ret = 0;
    switch (com->step) {
        case 0:
            if (frand() % 10000 < 0x1B58) {
                com->goalCol = com->target->gridX;
                com->goalRow = com->target->gridZ;
            }
            else {
                fn_1_BD0C(com);
            }
            com->atkTimer = (lbl_1_data_B28[com->dif] + frand() % (lbl_1_data_B28[com->dif] / 2)) >> 1;
            com->step++;
        case 1:
            if (fn_1_CE68(com) != 0) {
                com->step = 0;
                if (com->actTime <= 0) {
                    ret = 1;
                }
                if (com->dif == 3 && player->unk84 > 150.0f) {
                    ret = 1;
                }
                else if (com->dif == 2 && player->unk84 > 200.0f) {
                    ret = 1;
                }
                else if (com->dif == 1 && player->unk84 > 300.0f) {
                    ret = 1;
                }
                else if (com->dif == 0 && player->unk84 > 400.0f) {
                    ret = 1;
                }
            }
            if (player->unk80 != 0) {
                th = (com->dif == 0) ? 190.0f : ((com->dif == 1) ? 170.0f : ((com->dif == 2) ? 150.0f : 130.0f));
                if (player->unk84 < th) {
                    com->faceTarget = 1;
                    if (com->atkTimer-- <= 0) {
                        com->btnDown |= 0x200;
                        com->atkTimer = lbl_1_data_B28[com->dif] + frand() % (lbl_1_data_B28[com->dif] / 2);
                    }
                }
            }
            break;
    }
    return ret;
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
s32 fn_1_B96C(M565Com *com)
{
    s16 oct;
    s16 dx;
    s16 dz;
    s16 cx;
    s16 cz;
    s16 best;
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    s32 ret = 0;
    s32 i;
    M565Cell *bestCell;
    M565Cell *c;
#ifdef TARGET_PC
    c = NULL;
#endif

    switch (com->step) {
        case 0:
            fn_1_BD0C(com);
            com->step++;
        case 1:
            if (fn_1_CE68(com) != 0) {
                if (com->actTime <= 0) {
                    ret = 1;
                }
                else {
                    fn_1_CBB4(&oct, player->rot->y);
                    best = 0;
                    bestCell = NULL;
                    for (i = 0; i < 3; i++) {
                        fn_1_CAD8((oct + 2 - i) % 8, &dx, &dz);
                        cx = player->gridX + dx * 3;
                        cz = player->gridZ + dz * 3;
                        if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
                            c = &stage->cell[cz][cx];
                            if (best < c->nearCnt) {
                                best = c->nearCnt;
                                bestCell = c;
                            }
                        }
                        cx = player->gridX + dx;
                        cz = player->gridZ + dz;
                        if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
                            c = &stage->cell[cz][cx];
                            if (best < c->nearCnt) {
                                best = c->nearCnt;
                                bestCell = c;
                            }
                        }
                        fn_1_CAD8((oct + i - 2) % 8, &dx, &dz);
                        cx = player->gridX + dx * 3;
                        cz = player->gridZ + dz * 3;
                        if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
                            c = &stage->cell[cz][cx];
                            if (best < c->nearCnt) {
                                best = c->nearCnt;
                                bestCell = c;
                            }
                        }
                        cx = player->gridX + dx;
                        cz = player->gridZ + dz;
                        // ORIGINAL BUG: c is not updated here, the cell of the previous probe is tested again
                        if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10 &&
#ifdef TARGET_PC
                        c != NULL && /* PORT: `c` is stale and uninitialised if no earlier probe was in range */
#endif
                        best < c->nearCnt) {
                            best = c->nearCnt;
                            bestCell = c;
                        }
                    }
                    if (bestCell != 0) {
                        com->goalCol = bestCell->col;
                        com->goalRow = bestCell->row;
                    }
                    else {
                        fn_1_BD0C(com);
                    }
                    goto near;
                }
            }
            else {
near:
                if (player->unk80 != 0 && player->unk80->fallen == 0 && player->unk84 < 150.0f) {
                    com->target = player->unk80;
                    com->action = 4;
                    com->step = 0;
                    com->prio = 2;
                }
            }
            break;
    }
    return ret;
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
void fn_1_BD0C(M565Com *com)
{
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Cell *c;
    M565Cell *bestCell;
    M565Stage *stage = &game->stage;
    s16 best;
    s32 i;
    s16 cx;
    s16 cz;

    c = bestCell = NULL;
    best = 0;
    for (i = 0; i < 8; i++) {
        cx = (frand() % 7 + player->gridX) - 3;
        cz = (frand() % 7 + player->gridZ) - 3;
        if (cx >= 0 && cx < 10 && cz >= 0 && cz < 10) {
            c = &stage->cell[cz][cx];
            if (best < c->nearCnt) {
                best = c->nearCnt;
                bestCell = c;
            }
        }
    }
    if (bestCell != 0) {
        com->goalCol = bestCell->col;
        com->goalRow = bestCell->row;
    }
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
void fn_1_BE54(M565Com *com, s16 *outCnt, M565Cell **out)
{
    M565Game *game = com->player->game;
    M565Stage *stage = &game->stage;
    s32 i;
    s32 j;
    M565Cell *a;
    M565Cell *b;

    lbl_1_bss_7830 = 0;
    fn_1_C1E8(com, 0x64);
    fn_1_C1E8(com, 0x65);
    for (i = 0; i < lbl_1_bss_7830; i++) {
        for (j = i + 1; j < lbl_1_bss_7830; j++) {
            a = lbl_1_bss_7844[i];
            b = lbl_1_bss_7844[j];
            if (a->state != 0x64 && b->state == 0x64) {
                M565_SWAP(i, j);
            }
            else if (a->state == b->state) {
                if (a->nearCnt < b->nearCnt) {
                    M565_SWAP(i, j);
                }
                else if (a->nearCnt == b->nearCnt && lbl_1_bss_7832[i] > lbl_1_bss_7832[j]) {
                    M565_SWAP(i, j);
                }
            }
        }
    }
    for (i = 0; i < lbl_1_bss_7830; i++) {
        out[i] = lbl_1_bss_7844[i];
    }
    *outCnt = lbl_1_bss_7830;
}

void fn_1_C1E8(M565Com *com, s16 state)
{
    M565Player *player = com->player;
    s16 col; // ORIGINAL BUG: uninitialised on the z == 0 pass of the first loop
    s16 row;
    s32 z;
    s32 x;

#ifdef TARGET_PC
    /* PORT: deterministic start for the original's uninitialised first probe (the player's own cell, which is what
     * the z == 0, x == 0 pass means); fn_1_C368 bounds-checks, so this only fixes the undefined value. */
    col = player->gridX;
    row = player->gridZ;
#endif
    for (z = 0; z < 5 && lbl_1_bss_7830 < 9; z++) {
        for (x = 0; x < 5 && lbl_1_bss_7830 < 9; x++) {
            if (z != 0) {
                col = player->gridX + x;
                row = player->gridZ - z;
            }
            fn_1_C368(com, col, row, state);
            if (x != 0) {
                col = player->gridX - x;
                row = player->gridZ - z;
                fn_1_C368(com, col, row, state);
            }
        }
        for (x = 0; x < 5 && lbl_1_bss_7830 < 9; x++) {
            if (z != 0) {
                col = player->gridX + x;
                row = player->gridZ + z;
                fn_1_C368(com, col, row, state);
            }
            if (x != 0) {
                col = player->gridX - x;
                row = player->gridZ + z;
                fn_1_C368(com, col, row, state);
            }
        }
    }
}

void fn_1_C368(M565Com *com, s16 col, s16 row, s16 state)
{
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    M565Cell *cell;

    if (col >= 0 && col < 10 && row >= 0 && row < 10) {
        cell = &stage->cell[row][col];
        if (lbl_1_bss_7830 < 9 && cell->state == state) {
            lbl_1_bss_7844[lbl_1_bss_7830] = cell;
            lbl_1_bss_7832[lbl_1_bss_7830] = sqrt((double)((player->gridX - col) * (player->gridX - col) + (player->gridZ - row) * (player->gridZ - row)));
            lbl_1_bss_7830++;
        }
    }
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
void fn_1_C62C(M565Com *com, M565Cell **out)
{
    M565Cell *c;
    s16 dx;
    s16 dz;
    s16 idx;
    s16 cx;
    s16 cz;
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    s32 found;
    s32 i;
    s16 oct;

    fn_1_CBB4(&oct, player->rot->y);
    found = 0;
    for (i = 0; i < 5; i++) {
        idx = (oct + i) % 8;
        fn_1_CAD8(idx, &dx, &dz);
        cx = player->gridX + dx;
        cz = player->gridZ + dz;
        if (M565_IN(cx) && M565_IN(cz) && ((c = &stage->cell[cz][cx])->state == 0x64 || c->state == 0x65)) {
            *out = c;
            found = 1;
            return;
        }
        idx = (oct - i) % 8;
        fn_1_CAD8(idx, &dx, &dz);
        cx = player->gridX + dx;
        cz = player->gridZ + dz;
        if (M565_IN(cx) && M565_IN(cz) && ((c = &stage->cell[cz][cx])->state == 0x64 || c->state == 0x65)) {
            *out = c;
            found = 1;
            return;
        }
    }
    for (i = 0; i < 5 && found == 0; i++) {
        idx = (oct + i) % 8;
        fn_1_CAD8(idx, &dx, &dz);
        cx = player->gridX + dx * 2;
        cz = player->gridZ + dz * 2;
        if (M565_IN(cx) && M565_IN(cz) && ((c = &stage->cell[cz][cx])->state == 0x64 || c->state == 0x65)) {
            *out = c;
            found = 1;
            return;
        }
        idx = (oct - i) % 8;
        fn_1_CAD8(idx, &dx, &dz);
        cx = player->gridX + dx * 2;
        cz = player->gridZ + dz * 2;
        if (M565_IN(cx) && M565_IN(cz) && ((c = &stage->cell[cz][cx])->state == 0x64 || c->state == 0x65)) {
            *out = c;
            found = 1;
            return;
        }
    }
    *out = NULL;
}

void fn_1_C9C8(s16 dx, s16 dz, s16 *out)
{
    *out = 8;
    if (dz == 1) {
        switch (dx) {
            case -1:
                *out = 5;
                return;
            case 0:
                *out = 4;
                return;
            case 1:
                *out = 3;
                break;
        }
    }
    else if (dz == -1) {
        switch (dx) {
            case -1:
                *out = 7;
                return;
            case 0:
                *out = 0;
                return;
            case 1:
                *out = 1;
                break;
        }
    }
    else if (dz == 0) {
        switch (dx) {
            case -1:
                *out = 6;
                return;
            case 0:
                *out = 8;
                return;
            case 1:
                *out = 2;
                break;
        }
    }
}

void fn_1_CAD8(s16 dir, s16 *dx, s16 *dz)
{
    switch (dir) {
        case 0:
            *dx = 0;
            *dz = -1;
            return;
        case -7:
        case 1:
            *dx = 1;
            *dz = -1;
            return;
        case -6:
        case 2:
            *dx = 1;
            *dz = 0;
            return;
        case -5:
        case 3:
            *dx = 1;
            *dz = 1;
            return;
        case -4:
        case 4:
            *dx = 0;
            *dz = 1;
            return;
        case -3:
        case 5:
            *dx = -1;
            *dz = 1;
            return;
        case -2:
        case 6:
            *dx = -1;
            *dz = 0;
            return;
        case -1:
        case 7:
            *dx = -1;
            *dz = -1;
            return;
        default:
            *dx = 0;
            *dz = 0;
            return;
    }
}

void fn_1_CBB4(s16 *out, float angle)
{
    float a;
    float u = 45.0f;

    a = angle;
    *out = 8;
    if (a < 0.5f * u && a > 0.5f * (-u)) {
        *out = 4;
        return;
    }
    if (a <= 0.5f * (-u) && a > 1.5f * (-u)) {
        *out = 5;
        return;
    }
    if (a <= 1.5f * (-u) && a > 2.5f * (-u)) {
        *out = 6;
        return;
    }
    if (a <= 2.5f * (-u) && a > 3.5f * (-u)) {
        *out = 7;
        return;
    }
    if (a < 1.5f * u && a >= 0.5f * u) {
        *out = 3;
        return;
    }
    if (a < 2.5f * u && a >= 1.5f * u) {
        *out = 2;
        return;
    }
    if (a < 3.5f * u && a >= 2.5f * u) {
        *out = 1;
        return;
    }
    *out = 0;
}

M565Player *fn_1_CDD8(M565Com *com, M565Cell *cell)
{
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Player *p;
    s32 i;

    for (i = 0; i < 4; i++) {
        p = &game->player[i];
        if (p != player && cell->col == p->gridX && cell->row == p->gridZ) {
            return p;
        }
    }
    return NULL;
}

// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
s32 fn_1_E534(M565Com *com, M565Cell *cell, float *dir, s32 line)
{
    Vec d;
    M565Player *player = com->player;
    M565Game *game = player->game;
    M565Stage *stage = &game->stage;
    M565Cell *c1;
    M565Cell *c2;
    M565Cell *target;

    com->dbg34 = line;
    c1 = &stage->cell[7][4];
    c2 = &stage->cell[7][5];
    target = cell;
    if (player->gridZ == 8 && player->gridX == 4 && cell->row == 8 && cell->col == 5) {
        if (M565_SOLID(c1) && M565_SOLID(c2)) {
            target = c1;
        }
        else if (player->mgPlayer->mode == 0) {
            fn_1_E714(com, cell, 0x57F);
        }
    }
    else if (player->gridZ == 8 && player->gridX == 5 && cell->row == 8 && cell->col == 4) {
        if (M565_SOLID(c1) && M565_SOLID(c2)) {
            target = c2;
        }
        else if (player->mgPlayer->mode == 0) {
            fn_1_E714(com, cell, 0x588);
        }
    }
    PSVECSubtract(&target->pos, player->pos, &d);
    d.y = 0.0f;
    if (d.x != 0.0f || d.z != 0.0f) {
        PSVECNormalize(&d, &d);
    }
    dir[0] = d.x;
    dir[1] = d.z;
    return 1;
}

// VARS OK: the clamp ternaries (x > 10 ? 10 : x < 0 ? 0 : x) use two temp registers in the original and one plus a stack spill in ours; same values
// NONMATCHING: register allocation / stack layout / call-argument order only (structdiff STRUCT OK)
s32 fn_1_CE68(M565Com *com)
{
    Vec a;
    Vec b;
    Vec f;
    M565Player *player = com->player;
    M565Game *volatile game = player->game;
    M565Stage *stage = &game->stage;
    float th;
    M565Cell *goal;
    float d1;
    M565Cell *n1;
    M565Cell *n2;
    s16 dx;
    s16 dz;
    M565Cell *c;
    s16 sx;
    s32 ret;
    s16 sz;
    float d2;
    float t;
    M565Cell *cur;
    float m;
    float k;

    if (com->goalCol < 0 || com->goalCol >= 10 || com->goalRow < 0 || com->goalRow >= 10) {
        com->goalCol = (com->goalCol > 10) ? 10 : ((com->goalCol < 0) ? 0 : com->goalCol);
        // ORIGINAL BUG: the row is clamped from the column value
        com->goalRow = (com->goalCol > 10) ? 10 : ((com->goalCol < 0) ? 0 : com->goalCol);
    }
    cur = &stage->cell[player->gridZ][player->gridX];
    goal = &stage->cell[com->goalRow][com->goalCol];
    dx = com->goalCol - player->gridX;
    dz = com->goalRow - player->gridZ;
    ret = 0;
    sz = sx = 0;
    {
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec *zp = &zero;
    Vec move = *zp; // x/z of the wanted move; the z component is kept in the y slot
    switch (com->moveMode) {
        case 0:
            if (dx == 0 && dz == 0) {
                ret = 1;
            }
            else {
                if (M565_ABS(dx) != 0 && M565_ABS(dz) != 0) {
                    sx = (dx < 0) ? -1 : 1;
                    sz = (dz < 0) ? -1 : 1;
                }
                else if (M565_ABS(dx) > M565_ABS(dz)) {
                    sx = (dx < 0) ? -1 : 1;
                }
                else {
                    sz = (dz < 0) ? -1 : 1;
                }
                if (goal->unk34 != 0 && cur->unk34 == 0 && M565_SOLID(cur) && sqrt((double)(dx * dx + dz * dz)) <= 1.0) {
                    ret = 1;
                }
                else {
                    if (!M565_SOLID(cur)) {
                        fn_1_C62C(com, &n1);
                        if (n1 != 0) {
                            if (player->pos->y < -3.0f) {
                                fn_1_E714(com, n1, 0x463);
                            }
                            else {
                                fn_1_E534(com, n1, &move.x, 0x465);
                            }
                        }
                    }
                    if (M565_IN(player->gridX + sx) && M565_IN(player->gridZ + sz)) {
                        c = &stage->cell[player->gridZ + sz][player->gridX + sx];
                        if (M565_SOLID(c)) {
                            if (M565_ABS(sx) != 0 && M565_ABS(sz) != 0) {
                                n1 = &stage->cell[player->gridZ][player->gridX + sx];
                                n2 = &stage->cell[player->gridZ + sz][player->gridX];
                                if (!M565_SOLID(n1) && !M565_SOLID(n2)) {
                                    if (player->mgPlayer->mode == 0) {
                                        fn_1_E714(com, c, 0x479);
                                    }
                                    else {
                                        ret = 1;
                                    }
                                }
                                else if (!M565_SOLID(n1) && M565_SOLID(n2)) {
                                    fn_1_E534(com, n2, &move.x, 0x481);
                                }
                                else if (M565_SOLID(n1) && !M565_SOLID(n2)) {
                                    fn_1_E534(com, n1, &move.x, 0x484);
                                }
                                else {
                                    fn_1_E534(com, c, &move.x, 0x489);
                                }
                            }
                            else {
                                fn_1_E534(com, c, &move.x, 0x48F);
                            }
                        }
                        else {
                            if (M565_ABS(sz) == M565_ABS(sx) && sx != 0 && sz != 0) {
                                if (M565_IN(player->gridX + sx) && M565_IN(player->gridZ) && ((c = &stage->cell[player->gridZ][player->gridX + sx])->state == 0x64 || c->state == 0x65)) {
                                    fn_1_E534(com, c, &move.x, 0x49C);
                                }
                                else if (M565_IN(player->gridX) && M565_IN(player->gridZ + sz) && ((c = &stage->cell[player->gridZ + sz][player->gridX])->state == 0x64 || c->state == 0x65)) {
                                    fn_1_E534(com, c, &move.x, 0x4A4);
                                }
                                else {
                                    goto side2;
                                }
                            }
                            else {
side2:
                                if (M565_IN(player->gridX + sx * 2) && M565_IN(player->gridZ + sz * 2) && c->state != 0
                                    && ((c = &stage->cell[player->gridZ + sz * 2][player->gridX + sx * 2])->state == 0x64 || c->state == 0x65) && player->mgPlayer->mode == 0) {
                                    fn_1_E714(com, c, 0x4B0);
                                }
                                else {
                                    if (M565_ABS(sz) == M565_ABS(sx) && sx != 0 && sz != 0) {
                                        if (M565_ABS(dx) >= 2) {
                                            if (M565_IN(player->gridX + sx * 2) && M565_IN(player->gridZ)
                                                && ((c = &stage->cell[player->gridZ][player->gridX + sx * 2])->state == 0x64 || c->state == 0x65) && player->mgPlayer->mode == 0) {
                                                fn_1_E714(com, c, 0x4BC);
                                            }
                                            else if (M565_IN(player->gridX) && M565_IN(player->gridZ + sz * 2)) {
                                                if (M565_ABS(dz) >= 2 && ((c = &stage->cell[player->gridZ + sz * 2][player->gridX])->state == 0x64 || c->state == 0x65) && player->mgPlayer->mode == 0) {
                                                    fn_1_E714(com, c, 0x4C4);
                                                }
                                                else {
                                                    goto last;
                                                }
                                            }
                                            else {
                                                goto last;
                                            }
                                        }
                                        else {
                                            goto last;
                                        }
                                    }
                                    else {
last:
                                        if (cur->state == 0x66 && c->state != 1 && c->state != 0) {
                                            if (player->pos->y < 30.0f && player->mgPlayer->mode == 0) {
                                                fn_1_E714(com, c, 0x4CD);
                                            }
                                            else {
                                                fn_1_E534(com, c, &move.x, 0x4CF);
                                            }
                                        }
                                        else {
                                            ret = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                        ret = 1;
                    }
                }
            }
            break;
        case 1:
            n1 = &stage->cell[player->gridZ][player->gridX];
            n2 = &stage->cell[com->stepRow][com->stepCol];
            PSVECSubtract(&n2->pos, player->pos, &a);
            PSVECSubtract(&n2->pos, &n1->pos, &b);
            a.y = b.y = 0.0f;
            d1 = PSVECMag(&a);
            d2 = PSVECMag(&b);
            if (d1 < d2 || !M565_SOLID(n1)) {
                com->btnDown |= 0x100;
                com->moveMode = 2;
            }
            c = &stage->cell[com->stepRow][com->stepCol];
            fn_1_E534(com, c, &move.x, 0x4F1);
            break;
        case 2:
            n1 = &stage->cell[com->stepRow][com->stepCol];
            if (n1->state == 1 || n1->state == 0 || n1->state == 0x66) {
                if (M565_SOLID(cur)) {
                    com->stepCol = player->gridX;
                    com->stepRow = player->gridZ;
                }
                else {
                    fn_1_C62C(com, &n2);
                    if (n2 != 0) {
                        com->stepCol = n2->col;
                        com->stepRow = n2->row;
                    }
                }
            }
            if (player->gridX == com->stepCol && player->gridZ == com->stepRow && player->unk8C < 30.0f && player->mgPlayer->mode != 1) {
                com->moveMode = 0;
            }
            else {
                if (com->jumpSet == 0) {
                    if (player->mgPlayer->mode == 1) {
                        com->jumpSet = 1;
                    }
                    else {
                        com->btnDown |= 0x100;
                    }
                }
                c = &stage->cell[com->stepRow][com->stepCol];
                fn_1_E534(com, c, &move.x, 0x51E);
                if (com->stepCol == player->gridX && com->stepRow == player->gridZ) {
                    t = player->unk8C / 30.0f;
                    k = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
                }
                else {
                    k = 1.0f;
                }
                move.x *= k;
                move.y *= k;
                com->btn |= 0x100;
                if (player->unk80 != 0) {
                    th = (com->dif == 0) ? 150.0f : ((com->dif == 1) ? 140.0f : 120.0f);
                    if (player->unk84 < th) {
                        if (com->atkTimer-- <= 0) {
                            com->btnDown |= 0x200;
                            com->atkTimer = lbl_1_data_B28[com->dif] + frand() % (lbl_1_data_B28[com->dif] / 2);
                        }
                    }
                }
            }
            break;
    }
    if (dx == 0 && dz == 0 && player->unk8C < 50.0f) {
        ret = 1;
    }
    if (com->faceTarget != 0 && player->unk80 != 0 && player->unk80->fallen == 0) {
        PSVECSubtract(player->unk80->pos, player->pos, &f);
        f.y = 0.0f;
        if (f.x != 0.0f || f.z != 0.0f) {
            PSVECNormalize(&f, &f);
        }
        move.x = f.x;
        move.y = f.z;
        t = player->unk84 / 30.0f;
        k = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
        move.x *= k;
        move.y *= k;
    }
    m = (com->dif == 0) ? 1.0f : ((com->dif == 1) ? 1.0f : ((com->dif == 2) ? 0.9f : 0.8f));
    k = (com->moveMode == 0) ? m : 1.0f;
    move.x = move.x * k;
    move.y = move.y * k;
    com->velX = 0.8f * com->velX + 0.2f * move.x;
    com->velZ = 0.8f * com->velZ + 0.2f * move.y;
    com->stkX = (s8)(56.0f * com->velX);
    com->stkY = (s8)(56.0f * -com->velZ);
    com->faceTarget = 0;
    }
    return ret;
}

s32 fn_1_E714(M565Com *com, M565Cell *cell, s32 line)
{
    com->stepCol = cell->col;
    com->stepRow = cell->row;
    com->moveMode = 1;
    com->jumpSet = 0;
    com->dbg30 = line;
    return 1;
}

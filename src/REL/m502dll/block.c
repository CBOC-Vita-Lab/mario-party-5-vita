#define _MATH_H
#include "REL/m502dll.h"

#include "game/audio.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "string.h"

extern s32 lbl_1_data_B60[8]; // camera.c
extern M502Game *lbl_1_data_0; // m502.c
s32 fn_1_198(s32 id);
void fn_1_218(s32 id, s16 pan);

void fn_1_6664(M502Field *field, s32 idx, M502Slot *slot);
void fn_1_6778(M502Field *field);
void fn_1_6808(M502Field *field);
s32 fn_1_6CB8(Vec *pos);
void fn_1_6CFC(s16 layer, s16 row, s16 col, Vec *pos);
void fn_1_6E1C(Vec *pos, s16 *layer, s16 *row, s16 *col);
s32 fn_1_70B0(M502Field *field, s16 layer, s16 row, s16 col, s16 count);
void fn_1_7290(M502Field *dst, M502Field *src);
void fn_1_735C(M502Field *field);
void fn_1_7548(M502Field *field, s16 layer, s16 col, s16 perm);
void fn_1_7BFC(M502Field *field);
void fn_1_7ECC(M502Field *field);
void fn_1_8290(M502Field *field);
void fn_1_8324(M502Cell *cell);
void fn_1_83AC(M502Field *field, s16 type, s16 layer, Vec *pos, u16 power);
void fn_1_8438(M502Fx *fx, M502Field *field);
void fn_1_850C(M502Fx *fx);
void fn_1_8594(M502Fx *fx);
void fn_1_876C(M502Fx *fx, s16 type, s16 layer, Vec *pos, u16 power);
void fn_1_8904(HU3DMODEL *model, Mtx *mtx);
void fn_1_8940(HU3DMODEL *model, Mtx *mtx);
void fn_1_897C(HU3DMODEL *model, Mtx *mtx);
void fn_1_89B8(HU3DMODEL *model, Mtx *mtx);
void fn_1_89F4(M502Field *field, HU3DMODEL *model, Mtx *mtx);
void fn_1_8DE4(M502Field *field, float *out);
void fn_1_8F04(M502Field *field);
void fn_1_8FDC(M502Splash *splash, M502Field *field);
void fn_1_9028(M502Splash *splash);
void fn_1_9058(M502Splash *splash);
void fn_1_912C(M502Splash *splash, s32 idx, Vec *pos);

void (*lbl_1_data_E98[4])(HU3DMODEL *, Mtx *) = {
    fn_1_8904,
    fn_1_8940,
    fn_1_897C,
    fn_1_89B8,
};
M502Field *lbl_1_data_EA8[4] = { NULL, NULL, NULL, NULL };
s32 lbl_1_data_EB8 = 1;
Vec lbl_1_data_EBC[8] = {
    { -0.8f, 1.6f, 0.0f }, { -0.2f, 1.6f, 0.0f }, { 0.8f, 1.6f, 0.0f }, { -0.8f, 1.6f, 0.0f },
    { -0.4f, 1.6f, 0.0f }, { -0.2f, 1.6f, 0.0f }, { 0.4f, 1.6f, 0.0f }, { 0.8f, 1.6f, 0.0f },
};
Vec lbl_1_data_F1C[8] = {
    { -1.6f, 2.4f, 0.0f }, { -0.1f, 2.8f, 0.0f }, { 1.6f, 2.4f, 0.0f }, { -1.6f, -2.8f, 0.0f },
    { -0.8f, 2.4f, 0.0f }, { -1.2f, -2.8f, 0.0f }, { 0.8f, 2.4f, 0.0f }, { 1.2f, 2.8f, 0.0f },
};
Vec lbl_1_data_F7C[8] = {
    { -1.6f, 3.2f, 0.0f }, { -0.1f, 3.6f, 0.0f }, { 1.6f, 3.2f, 0.0f }, { -1.6f, 3.6f, 0.0f },
    { -1.2f, -3.2f, 0.0f }, { -1.8f, 3.6f, 0.0f }, { 1.2f, -3.2f, 0.0f }, { 1.8f, 3.6f, 0.0f },
};

float lbl_1_bss_504C;
s32 lbl_1_bss_5048;

void fn_1_6664(M502Field *field, s32 idx, M502Slot *slot)
{
    s16 model;
    s32 i;

    memset(field, 0, sizeof(M502Field));
    field->slot = slot;
    lbl_1_data_EA8[idx] = field;
    for (i = 0; i < 3; i++) {
        fn_1_8438(&field->fx[i], field);
    }
    for (i = 0; i < 2; i++) {
        fn_1_8FDC(&field->splash[i], field);
    }
    model = Hu3DHookFuncCreate(lbl_1_data_E98[idx]);
    field->hook = model;
    Hu3DModelCameraSet(model, lbl_1_data_B60[idx]);
    lbl_1_data_EB8 = 1;
}

void fn_1_6778(M502Field *field)
{
    s32 i;

    Hu3DModelKill(field->hook);
    for (i = 0; i < 3; i++) {
        fn_1_850C(&field->fx[i]);
    }
    for (i = 0; i < 2; i++) {
        fn_1_9028(&field->splash[i]);
    }
    memset(field, 0, sizeof(M502Field));
}

void fn_1_6808(M502Field *field)
{
    M502Cell *cell;
    s32 layer;
    M502Slot *slot;
    M502Player *player;
    s32 i;
    s32 k;
    s16 diff;
    Vec pos;
    Vec bottom;
    Vec scr0;
    Vec scr1;

    slot = field->slot;
    player = &slot->player;
    for (layer = 0; layer < 3; layer++) {
        for (i = 0; i < 27; i++) {
            if (i % 3 == 0) {
                fn_1_6CFC(layer, i / 3, 1, &pos);
                bottom = pos;
                pos.y += 300.0f;
                bottom.y -= 300.0f;
                Hu3D3Dto2D(&pos, field->slot->camera.mask1, &scr0);
                Hu3D3Dto2D(&bottom, field->slot->camera.mask1, &scr1);
                if (fn_1_6CB8(&scr0) != 0 || fn_1_6CB8(&scr1) != 0) {
                    field->cells[layer][i].visible = 1;
                    field->cells[layer][i + 1].visible = 1;
                    field->cells[layer][i + 2].visible = 1;
                } else {
                    field->cells[layer][i].visible = 0;
                    field->cells[layer][i + 1].visible = 0;
                    field->cells[layer][i + 2].visible = 0;
                }
            }
            cell = &field->cells[layer][i];
            if (cell->timerB < 0x2710) {
                if (--cell->timerB <= 0) {
                    cell->model = cell->hp == 2 ? 0x1A : 0x1C;
                    cell->model = (i / 3) % 2 + cell->model - 0xC;
                    cell->model += layer == 0 ? 0xC : (layer == 1 ? 0x1E : 0x30);
                    cell->timerB = 0x2710;
                    for (k = 0; k < 2; k++) {
                        if (field->splash[k].state == 0) {
                            fn_1_912C(&field->splash[k], k, &cell->pos);
                            break;
                        }
                    }
                }
            }
            if (cell->timerA < 0x2710) {
                if (--cell->timerA <= 0) {
                    diff = player->hitRow - cell->hitRow;
                    diff = diff > 3 ? 3 : (diff < 1 ? 1 : diff);
                    fn_1_83AC(field, cell->state, layer, &cell->pos, diff);
                    if (cell->state != 2) {
                        fn_1_218(fn_1_198(0x62D), player->idx == 0 ? 0x28 : (player->idx == 1 ? 0x38 : (player->idx == 2 ? 0x48 : 0x58)));
                    } else {
                        fn_1_218(fn_1_198(0x62E), player->idx == 0 ? 0x28 : (player->idx == 1 ? 0x38 : (player->idx == 2 ? 0x48 : 0x58)));
                    }
                    fn_1_8324(cell);
                    player->delay = 2;
                }
            }
        }
    }
    for (k = 0; k < 3; k++) {
        fn_1_8594(&field->fx[k]);
    }
    for (k = 0; k < 2; k++) {
        fn_1_9058(&field->splash[k]);
    }
}

s32 fn_1_6CB8(Vec *pos)
{
    if (pos->y < 0.0f || pos->y >= 480.0f) {
        return 0;
    }
    return 1;
}

void fn_1_6CFC(s16 layer, s16 row, s16 col, Vec *pos)
{
    pos->x = -300.0f + 300.0f * col;
    pos->y = -(300.0f * row + (2700.0f * layer + 600.0f * layer));
    pos->z = 0.0f;
}

void fn_1_6E1C(Vec *pos, s16 *layer, s16 *row, s16 *col)
{
    float x;
    float y;
    float z;
    s16 l;
    s16 r;
    s16 c;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    l = 0;
    r = 0;
    c = 0;
    l = y > 0.0f ? 6 : (y > -2700.0f ? 0 : (y > -3300.0f ? 3 : (y > -6000.0f ? 1 : (y > -6600.0f ? 4 : (y > -9300.0f ? 2 : (y > -9900.0f ? 5 : 7))))));
    c = (s16)((300.0f + x) / 300.0f);
    if (l < 3) {
        r = (s16)((y + 3300.0f * l) / -300.0f);
        if (r >= 9) {
            r = 0;
            l = l == 0 ? 3 : (l == 3 ? 1 : (l == 1 ? 4 : (l == 4 ? 2 : (l == 2 ? 5 : 6))));
        }
    }
    *layer = l;
    *row = r;
    *col = c;
}

s32 fn_1_70B0(M502Field *field, s16 layer, s16 row, s16 col, s16 count)
{
    M502Cell *cell;
    s16 i;
    s16 hits;
    s16 idx;
    s32 result;
    u16 st;

    if (layer < 0 || layer > 2) {
        return 0;
    }
    result = 0;
    hits = 0;
    for (i = 0; i < count; i++) {
        idx = col + (row + i) * 3;
        if (idx >= 0x1B) {
            break;
        }
        cell = &field->cells[layer][idx];
        if (cell->state != 0) {
            st = cell->state;
            if (--cell->hp <= 0) {
                cell->timerA = i * 11 + 3;
                cell->hitRow = i;
                hits++;
                result = 1;
            }
            if (st == 2) {
                if (cell->hp > 0) {
                    cell->timerB = i * 11 + 3;
                    omVibrate(field->slot->idx, 0x14, 6, 6);
                }
                break;
            }
        }
    }
    if (hits != 0) {
        if (hits == 1) {
            omVibrate(field->slot->idx, 0x14, 6, 6);
        } else if (hits == 2) {
            omVibrate(field->slot->idx, 0x19, 4, 2);
        } else if (hits == 3) {
            omVibrate(field->slot->idx, 0x1E, 0xC, 0);
        }
    }
    return result;
}

void fn_1_7290(M502Field *dst, M502Field *src)
{
    s32 i;
    s32 j;
    M502Cell *d;
    M502Cell *s;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 27; j++) {
            d = &dst->cells[i][j];
            s = &src->cells[i][j];
            d->state = s->state;
            d->kind = s->kind;
            d->visible = s->visible;
            d->pos = s->pos;
            d->model = s->model;
            d->hp = s->hp;
            d->timerA = s->timerA;
            d->timerB = s->timerB;
        }
    }
}

void fn_1_735C(M502Field *field)
{
    s16 table[6][3] = {
        { 0, 1, 2 }, { 0, 2, 1 }, { 1, 0, 2 }, { 1, 2, 0 }, { 2, 0, 1 }, { 2, 1, 0 },
    };
    s16 pick[3];
    s16 i;
    s16 j;
    s16 v;

    for (i = 0; i < 3; i++) {
        v = rand8() % 6;
        pick[i] = v;
        if (i != 0 && pick[i] == pick[i - 1]) {
            v = (v + 3) % 6;
            pick[i] = v;
        }
        for (j = 0; j < 3; j++) {
            fn_1_7548(field, i, j, table[v][j]);
        }
    }
    fn_1_7BFC(field);
    fn_1_7ECC(field);
}

// VARS OK: the original declares j/k per case block, so the register of "j" and "k" swaps between the layer 1 and
// layer 2 cases (r27/r30); ours has one j and one k for the whole function. Roles and values are the same.
void fn_1_7548(M502Field *field, s16 layer, s16 col, s16 perm)
{
    s16 sel[4] = { 0, 0, 0, 0 };
    u8 unk[3] = { 0x40, 0x38, 0x71 };
    u8 count[9] = { 1, 2, 3, 1, 2, 4, 1, 2, 4 };
    u8 unused;
    s16 i;
    s16 j;
    s16 k;
    u8 t;
    s16 r;

    unused = unk[perm];
    for (i = 0; i < 9; i++) {
        if (i >= 7 && layer == 2) {
            field->cells[layer][col + i * 3].state = 2;
            field->cells[layer][col + i * 3].hp = 3;
        } else {
            field->cells[layer][col + i * 3].state = 1;
            field->cells[layer][col + i * 3].hp = 1;
        }
    }
    switch (layer) {
        case 0:
            switch (perm) {
                case 0:
                    sel[0] = (u8)(rand8() % 8) + 1;
                    break;
                case 1:
                    sel[0] = (u8)(rand8() % 4) + 1;
                    sel[1] = (u8)(rand8() % 4) + 5;
                    break;
                case 2:
                    sel[0] = 1;
                    sel[1] = (u8)(rand8() % 3) + 2;
                    sel[2] = (u8)(rand8() % 4) + 5;
                    break;
            }
            break;
        case 1:
            switch (perm) {
                case 0:
                    sel[0] = (u8)(rand8() % 9);
                    break;
                case 1:
                    sel[0] = rand8() % 9;
                    do {
                        t = rand8() % 9;
                    } while (sel[0] == t);
                    sel[1] = t;
                    break;
                case 2:
                    sel[0] = rand8() % 9;
                    k = 1;
                    do {
                        t = rand8() % 9;
                        j = 0;
                        r = 0;
                        for (; j < k; j++) {
                            // original compares sel[0] on every iteration (not sel[j]); matches orig asm
                            if (sel[0] != t) {
                                r++;
                            }
                        }
                        if (r == k) {
                            sel[k] = t;
                            k++;
                        }
                    } while (k != 4);
                    break;
            }
            break;
        case 2:
            switch (perm) {
                case 0:
                    if ((u8)(rand8() % 10) > 1U) {
                        t = rand8() % 3;
                    } else {
                        t = rand8() % 4 + 3;
                    }
                    sel[0] = t;
                    break;
                case 1:
                    sel[0] = (u8)(rand8() % 3 + 2);
                    sel[1] = (u8)(rand8() % 2 + 5);
                    break;
                case 2:
                    sel[0] = (u8)(rand8() % 3);
                    t = rand8() % 4;
                    k = 0;
                    for (j = 0; j < 4; j++) {
                        if (t != j) {
                            sel[k + 1] = j + 3;
                            k++;
                        }
                    }
                    break;
            }
            break;
    }
    for (i = 0; i < count[layer * 3 + perm]; i++) {
        field->cells[layer][col + sel[i] * 3].state = 2;
        field->cells[layer][col + sel[i] * 3].hp = 3;
    }
}

void fn_1_7BFC(M502Field *field)
{
    s32 found[3][2];
    u8 sel[2];
    u16 tblA[2][3] = { { 0, 1, 2 }, { 1, 0, 2 } };
    u16 tblB[9] = { 10, 9, 1, 2, 3, 4, 5, 10, 10 };
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    u16 v;

    sel[0] = rand8() % 2;
    sel[1] = rand8() % 2;
    for (i = 0; i < 3; i++) {
        found[i][0] = found[i][1] = 0;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 9; j++) {
            v = tblA[sel[1]][j % 3];
            cnt = 0;
            for (k = 0; k < 3; k++) {
                if (field->cells[i][k + j * 3].state != 2) {
                    field->cells[i][k + j * 3].kind = v;
                    if (j != 0) {
                        cnt++;
                    }
                } else {
                    field->cells[i][k + j * 3].kind = 4;
                }
            }
            if (cnt == 3 && found[i][0] == 0) {
                found[i][0] = i + 1;
                found[i][1] = j;
            }
        }
        sel[1] ^= 1;
    }
    for (i = 0; i < 3; i++) {
        if (found[i][0] != 0) {
            for (k = 0; k < 3; k++) {
                field->cells[found[i][0] - 1][k + found[i][1] * 3].kind = 3;
            }
        }
    }
}

void fn_1_7ECC(M502Field *field)
{
    Vec pos;
    s32 layer;
    s32 base;
    s32 i;
    u32 v;
    M502Cell *cell;

    for (layer = 0; layer < 3; layer++) {
        if (layer == 0) {
            base = 0xC;
        } else if (layer == 1) {
            base = 0x1E;
        } else {
            base = 0x30;
        }
        for (i = 0; i < 27; i++) {
            v = 0;
            switch (field->cells[layer][i].kind) {
                case 0:
                    v = (i % 6) / 3;
                    break;
                case 1:
                    v = (i % 6) / 3 + 2;
                    break;
                case 2:
                    v = (i % 6) / 3 + 4;
                    break;
                case 3:
                    v = (i % 3) + ((i % 6) / 3) * 3 + 6;
                    break;
                case 4:
                    v = (i % 6) / 3 + 0xC;
                    break;
            }
            field->cells[layer][i].model = v + base;
            fn_1_6CFC(layer, i / 3, i % 3, &pos);
            field->cells[layer][i].pos = pos;
            field->cells[layer][i].visible = 1;
            field->cells[layer][i].timerA = 0x2710;
            field->cells[layer][i].timerB = 0x2710;
        }
    }
}

void fn_1_8290(M502Field *field)
{
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 27; j++) {
            if (field->cells[i][j].model != 0) {
                fn_1_8324(&field->cells[i][j]);
            }
        }
    }
}

void fn_1_8324(M502Cell *cell)
{
    cell->state = 0;
    cell->kind = 0;
    cell->visible = 0;
    {
        Vec zero = { 0, 0, 0 };
        Vec *p = &zero;
        cell->pos = *p;
    }
    cell->model = 0;
    cell->hp = 0;
    cell->timerA = 0x2710;
    cell->timerB = 0x2710;
}

void fn_1_83AC(M502Field *field, s16 type, s16 layer, Vec *pos, u16 power)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (field->fx[i].state == 0) {
            fn_1_876C(&field->fx[i], type, layer, pos, power);
            return;
        }
    }
}

void fn_1_8438(M502Fx *fx, M502Field *field)
{
    M502Res *res;
    s32 i;

    res = &field->slot->game->res;
    memset(fx, 0, sizeof(M502Fx));
    fx->field = field;
    for (i = 0; i < 8; i++) {
        fx->model[i] = 0;
        {
            Vec zero = { 0, 0, 0 };
            Vec *p = &zero;
            fx->pos[i] = *p;
        }
    }
}

void fn_1_850C(M502Fx *fx)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (fx->model[i] != 0) {
            Hu3DModelKill(fx->model[i]);
            fx->model[i] = 0;
        }
    }
    memset(fx, 0, sizeof(M502Fx));
}

void fn_1_8594(M502Fx *fx)
{
    s32 i;

    switch (fx->state) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 8; i++) {
                fx->acc[i].y -= 0.4f;
                PSVECAdd(&fx->vel[i], &fx->acc[i], &fx->vel[i]);
                PSVECAdd(&fx->vel[i], &fx->pos[i], &fx->pos[i]);
            }
            if (fx->timer++ > 0x3C) {
                fx->state = 2;
            }
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                {
                    Vec a = { 0, 0, 0 };
                    Vec *pa = &a;
                    fx->pos[i] = *pa;
                }
                {
                    Vec b = { 0, 0, 0 };
                    Vec *pb = &b;
                    fx->vel[i] = *pb;
                }
                fx->model[i] = 0;
            }
            fx->state = 0;
            fx->timer = 0;
            fx->active = 0;
            break;
    }
}

void fn_1_876C(M502Fx *fx, s16 type, s16 layer, Vec *pos, u16 power)
{
    M502Res *res;
    s16 mdl;
    s32 base;
    s32 i;
    Vec *src;

    res = &fx->field->slot->game->res;
    if (type == 2) {
        base = layer == 0 ? 0x5A : (layer == 1 ? 0x62 : 0x6A);
    } else {
        base = layer == 0 ? 0x42 : (layer == 1 ? 0x4A : 0x52);
    }
    for (i = 0; i < 8; i++) {
        fx->model[i] = mdl = base + i;
        fx->pos[i] = *pos;
        src = power == 3 ? &lbl_1_data_F7C[i] : (power == 2 ? &lbl_1_data_F1C[i] : &lbl_1_data_EBC[i]);
        fx->acc[i] = *src;
        fx->active = 1;
    }
    fx->state = 1;
    fx->timer = 0;
}

void fn_1_8904(HU3DMODEL *model, Mtx *mtx)
{
    fn_1_89F4(lbl_1_data_EA8[0], model, mtx);
}

void fn_1_8940(HU3DMODEL *model, Mtx *mtx)
{
    fn_1_89F4(lbl_1_data_EA8[1], model, mtx);
}

void fn_1_897C(HU3DMODEL *model, Mtx *mtx)
{
    fn_1_89F4(lbl_1_data_EA8[2], model, mtx);
}

void fn_1_89B8(HU3DMODEL *model, Mtx *mtx)
{
    fn_1_89F4(lbl_1_data_EA8[3], model, mtx);
}

void fn_1_89F4(M502Field *field, HU3DMODEL *model, Mtx *mtx)
{
    Mtx m;
    s32 idx;
    float amb;
    float ambA;
    float ambB;
    u8 color;
    s32 i;
    s32 j;
    s16 mdl;
    M502Game *game;
    M502Slot *slot;
    M502Res *res;
    M502Light *light;
    M502Stage *stage;
    M502Light *light2;
    M502Cell *cell;
    M502Fx *fx;

    slot = field->slot;
    game = slot->game;
    res = &slot->game->res;
    light = &slot->game->light;
    stage = &slot->stage;
    if (field != 0) {
        idx = slot->idx;
        if (game->state != 6) {
            Hu3DModelObjDrawInit();
            light2 = &slot->game->light;
            amb = 1.0f;
            if (lbl_1_data_EB8 != 0) {
                fn_1_8DE4(field, &amb);
            }
            ambA = 0.3f + 0.3f * amb;
            ambB = 0.7f + 0.3f * amb;
            color = (s32)(255.0f * (0.2f + 0.6f * amb));
            if (lbl_1_data_EB8 != 0) {
                Hu3DGLightColorSet(light2->id, color, color, color, color);
            }
            for (i = 0; i < 8; i++) {
                mdl = res->model[stage->modelNo[i]];
                if (lbl_1_data_EB8 != 0) {
                    Hu3DModelAmbSet(mdl, ambA, ambA, ambA);
                }
                PSMTXTrans(m, 0.0f, 0.0f, 0.0f);
                PSMTXConcat(*mtx, m, m);
                Hu3DModelObjDraw(mdl, stage->modelName[i], m);
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 27; j++) {
                    cell = &field->cells[i][j];
                    if (cell->visible != 0 && cell->state != 0) {
                        PSMTXTrans(m, cell->pos.x, cell->pos.y, cell->pos.z);
                        PSMTXConcat(*mtx, m, m);
                        mdl = res->model[cell->model];
                        if (lbl_1_data_EB8 != 0) {
                            Hu3DModelAmbSet(mdl, ambB, ambB, ambB);
                        }
                        Hu3DModelObjDraw(mdl, res->name[cell->model], m);
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                fx = &field->fx[i];
                if (fx->active != 0) {
                    for (j = 0; j < 8; j++) {
                        PSMTXTrans(m, fx->pos[j].x, fx->pos[j].y, fx->pos[j].z);
                        PSMTXConcat(*mtx, m, m);
                        mdl = res->model[fx->model[j]];
                        if (lbl_1_data_EB8 != 0) {
                            Hu3DModelAmbSet(mdl, ambB, ambB, ambB);
                        }
                        Hu3DModelObjDraw(mdl, res->name[fx->model[j]], m);
                    }
                }
            }
            if (lbl_1_data_EB8 != 0) {
                Hu3DGLightColorSet(light->id, 0xFF, 0xFF, 0xFF, 0xFF);
            }
        }
    }
}

void fn_1_8DE4(M502Field *field, float *out)
{
    M502Slot *slot;
    M502Player *player;
    float t;
    float c;
    float c2;

    slot = field->slot;
    player = &slot->player;
    if (player->obj->trans.y < lbl_1_bss_504C) {
        t = (player->obj->trans.y - lbl_1_bss_504C) / (-9360.0f - lbl_1_bss_504C);
        if (t > 1.0f) {
            c = 1.0f;
        } else {
            if (t < 0.0f) {
                c2 = 0.0f;
            } else {
                c2 = t;
            }
            c = c2;
        }
        t = c;
        t = 1.0f - t;
    } else {
        t = 1.0f;
    }
    *out = t;
}

void fn_1_8F04(M502Field *field)
{
    M502Slot *slot;
    M502Res *res;
    M502Light *light;
    M502Stage *stage;
    s32 i;
    s16 mdl;

    slot = field->slot;
    res = &slot->game->res;
    light = &slot->game->light;
    stage = &slot->stage;
    for (i = 0; i < 8; i++) {
        mdl = res->model[stage->modelNo[i]];
        if (lbl_1_data_EB8 != 0) {
            Hu3DModelAmbSet(mdl, 1.0f, 1.0f, 1.0f);
        }
        Hu3DGLightColorSet(light->id, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    lbl_1_data_EB8 = 0;
}

void fn_1_8FDC(M502Splash *splash, M502Field *field)
{
    memset(splash, 0, sizeof(M502Splash));
    splash->field = field;
    splash->model = 0;
}

void fn_1_9028(M502Splash *splash)
{
    memset(splash, 0, sizeof(M502Splash));
}

void fn_1_9058(M502Splash *splash)
{
    M502Res *res;
    float t;
    float max;

    res = &splash->field->slot->game->res;
    switch (splash->state) {
        case 0:
            break;
        case 1:
            t = Hu3DData[res->model[splash->model]].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(res->model[splash->model]);
            if (t >= max) {
                Hu3DModelAttrSet(res->model[splash->model], 1);
                splash->state = 0;
            }
            break;
    }
}

void fn_1_912C(M502Splash *splash, s32 idx, Vec *pos)
{
    M502Res *res;
    s32 slotIdx;
    s32 iy;
    s32 row;
    Vec p;

    res = &splash->field->slot->game->res;
    slotIdx = splash->field->slot->idx;
    p = *pos;
    iy = (s32)pos->y;
    splash->model = slotIdx * 2 + idx + 0x79;
    Hu3DModelAttrReset(res->model[splash->model], 1);
    Hu3DMotionShapeSpeedSet(res->model[splash->model], 1.0f);
    Hu3DMotionShapeTimeSet(res->model[splash->model], 0.0f);
    Hu3DModelCameraSet(res->model[splash->model], lbl_1_data_B60[slotIdx]);
    if (pos->y > -2700.0f) {
        splash->amb[0] = 0.5f;
        splash->amb[1] = 0.5f;
        splash->amb[2] = 0.0f;
    } else if (pos->y > -6000.0f) {
        iy = (s32)((float)iy - 3300.0f);
        splash->amb[0] = 0.25f;
        splash->amb[1] = 0.15f;
        splash->amb[2] = 0.15f;
    } else {
        iy = (s32)((float)iy - 6600.0f);
        splash->amb[0] = 0.2f;
        splash->amb[1] = 0.0f;
        splash->amb[2] = 0.1f;
    }
    row = (s32)((float)iy / 300.0f);
    if (row % 2 != 0) {
        p.x -= 30.000002f;
    } else {
        p.x += 15.000001f;
    }
    p.y += 25.0f;
    Hu3DModelPosSet(res->model[splash->model], p.x, p.y, p.z);
    Hu3DModelAmbSet(res->model[splash->model], splash->amb[0], splash->amb[1], splash->amb[2]);
    splash->state = 1;
    splash->timer = 0;
}

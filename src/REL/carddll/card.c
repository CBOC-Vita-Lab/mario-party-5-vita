#include "REL/carddll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"

// unit functions
void fn_1_8EC8(CARDWORK *work);
void fn_1_9C74(Vec *out, s32 row, s32 col, s32 subRow, s32 subCol);
void fn_1_9DA8(Vec *out, CARDWORK *work);
static void fn_1_A520(CARDWORK *work);
PORT_GLOBAL void fn_1_AB64(s32 row, s32 col, s32 flags);
static void fn_1_B104(s32 size);
static void fn_1_BB70(s32 row, s32 col, s32 size);
void fn_1_C614(s32 arg0);
static void fn_1_C864(CARDWORK *work);
static void fn_1_D7BC(CARDWORK *work);
static void fn_1_DC9C(CARDWORK *work);
static void fn_1_E17C(CARDWORK *work);
s32 fn_1_EB38(s32 arg0, s32 arg1);
void fn_1_F104(s32 arg0, s32 arg1);
void fn_1_F1A8(s32 arg0, s32 arg1);
void fn_1_F24C(void);
PORT_GLOBAL s32 fn_1_F2A8(s32 arg0, s32 arg1, s32 arg2);

// externs from other units
// TODO(shared header): cardmain.c
extern s32 fn_1_8D04(s32 arg0, s16 arg1, s16 arg2);
#ifdef TARGET_PC
extern s32 fn_1_3ED3C(s32, Vec); /* kr_audit */
#define fn_1_3ED3C(a0, a1) (fn_1_3ED3C)(a0, (*(a1)))
#else
extern s32 fn_1_3ED3C(s32 arg0, Vec *arg1);
#endif
extern u32 lbl_1_data_B0[122];
extern u32 lbl_1_data_298[7];

s32 lbl_1_bss_320;
f32 lbl_1_bss_324;
f32 lbl_1_bss_328;
s32 lbl_1_bss_32C;
s16 lbl_1_bss_330[50];
s32 lbl_1_bss_394;
s32 lbl_1_bss_398;
s32 lbl_1_bss_39C[4];
s32 lbl_1_bss_3AC[4];
s32 lbl_1_bss_3BC[3];
s32 lbl_1_bss_3C8[4];
s32 lbl_1_bss_3D8[3];
Vec lbl_1_bss_3E4;
s32 lbl_1_bss_3F0;
s16 lbl_1_bss_3F4[30];
s16 lbl_1_bss_430[4][7];
s16 lbl_1_bss_468[4];
s16 lbl_1_bss_470[4];
s16 lbl_1_bss_478[10][10];
u8 lbl_1_bss_540[10][10][3][3];
s32 lbl_1_bss_8C4[10][10];
s32 lbl_1_bss_A54[10][10];

// NONMATCHING: float constant pool order / expression association in tile position math
void fn_1_8EC8(CARDWORK *work)
{
    CARDPLAYER *player;
    s32 i;
    s32 j;
    s32 end;
    f32 ang;

    end = work->g.boardEnd;
    player = work->player;
    {
        Vec p;
        Vec base = { 0.0f, 0.0f, 0.0f };
        Vec unused[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

    for (i = 0; i < 4; i++) {
        lbl_1_bss_470[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[GwPlayerConf[i].charNo + 6], 0x10000000, HEAP_MODEL));
        lbl_1_bss_468[i] = Hu3DModelCreate(HuDataSelHeapReadNum(player[i].pedestal + lbl_1_data_B0[GwPlayerConf[i].charNo * 3 + 0x24], 0x10000000, HEAP_MODEL));
        for (j = 0; j < 7; j++) {
            lbl_1_bss_430[i][j] = Hu3DJointMotion(lbl_1_bss_468[i], HuDataSelHeapReadNum(lbl_1_data_298[j], 0x10000000, HEAP_MODEL));
        }
        Hu3DMotionSet(lbl_1_bss_468[i], lbl_1_bss_430[i][6]);
        Hu3DModelCameraSet(lbl_1_bss_470[i], 1);
        Hu3DModelCameraSet(lbl_1_bss_468[i], 1);
        Hu3DModelScaleSet(lbl_1_bss_470[i], 1.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_468[i], 1);
        Hu3DModelLayerSet(lbl_1_bss_470[i], 2);
        Hu3DModelLayerSet(lbl_1_bss_468[i], 2);
        Hu3DModelShadowSet(lbl_1_bss_468[i]);
        Hu3DModelShadowMapSet(lbl_1_bss_470[i]);
    }
    lbl_1_bss_3AC[0] = 0;
    lbl_1_bss_39C[0] = frandmod(end - 2) + 1;
    lbl_1_bss_3AC[1] = end - 1;
    lbl_1_bss_39C[1] = frandmod(end - 2) + 1;
    lbl_1_bss_3AC[2] = frandmod(end - 2) + 1;
    lbl_1_bss_39C[2] = 0;
    lbl_1_bss_3AC[3] = frandmod(end - 2) + 1;
    lbl_1_bss_39C[3] = end - 1;
    fn_1_A520(work);
    for (i = 0; i < end; i++) {
        for (j = 0; j < end; j++) {
            lbl_1_bss_478[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[lbl_1_bss_A54[i][j]], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_478[i][j], 1);
            p.x = 150.0f + (300.0f * (f32)j + (base.x - 300.0f * (f32)end * 0.5f));
            p.y = base.y - 10.0f;
            p.z = 150.0f + (300.0f * (f32)i + (base.z - 300.0f * (f32)end * 0.5f));
            Hu3DModelPosSet(lbl_1_bss_478[i][j], -50.0f + p.x, p.y, p.z);
            Hu3DModelRotSet(lbl_1_bss_478[i][j], 0.0f, 0.0f, 180.0f);
            Hu3DModelAttrSet(lbl_1_bss_478[i][j], 1);
            Hu3DModelLayerSet(lbl_1_bss_478[i][j], 2);
            Hu3DModelShadowMapSet(lbl_1_bss_478[i][j]);
            if (lbl_1_bss_8C4[i][j] & 0xF00) {
                lbl_1_bss_3F4[lbl_1_bss_3F0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[((lbl_1_bss_8C4[i][j] & 0xF) == 15 ? 13 : ((lbl_1_bss_8C4[i][j] & 0xF) == 12 ? 14 : ((lbl_1_bss_8C4[i][j] & 0xF) == 3 ? 15 : ((lbl_1_bss_8C4[i][j] & 0xF) == 11 ? 16 : ((lbl_1_bss_8C4[i][j] & 0xF) == 13 ? 17 : ((lbl_1_bss_8C4[i][j] & 0xF) == 7 ? 18 : ((lbl_1_bss_8C4[i][j] & 0xF) == 14 ? 19 : ((lbl_1_bss_8C4[i][j] & 0xF) == 10 ? 20 : ((lbl_1_bss_8C4[i][j] & 0xF) == 9 ? 21 : ((lbl_1_bss_8C4[i][j] & 0xF) == 5 ? 22 : 0x17))))))))))], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_3F4[lbl_1_bss_3F0], 1);
                Hu3DModelPosSet(lbl_1_bss_3F4[lbl_1_bss_3F0], -50.0f + p.x, p.y, p.z);
                Hu3DModelRotSet(lbl_1_bss_3F4[lbl_1_bss_3F0], 0.0f, 0.0f, 180.0f);
                Hu3DModelAttrSet(lbl_1_bss_3F4[lbl_1_bss_3F0], 1);
                Hu3DModelLayerSet(lbl_1_bss_3F4[lbl_1_bss_3F0], 2);
                lbl_1_bss_3F0 += 1;
            }
            if (i == 0 && j == 0) {
                lbl_1_bss_3E4.x = p.x;
                lbl_1_bss_3E4.y = p.y;
                lbl_1_bss_3E4.z = p.z;
            }
            if (i == 0 && j == lbl_1_bss_39C[0]) {
                p.z -= 300.0f;
                ang = 0.0f;
                Hu3DModelPosSet(lbl_1_bss_470[0], -50.0f + p.x, p.y, p.z);
                Hu3DModelPosSet(lbl_1_bss_468[0], -50.0f + p.x, p.y, p.z);
                player[0].unk0 = 1;
                player[0].row = i;
                player[0].col = j;
                player[0].subRow = 1;
                player[0].subCol = 1;
                player[0].unk4 = 1;
                player[0].unk8 = i;
                player[0].unkC = j;
            }
            if (i == end - 1 && j == lbl_1_bss_39C[1]) {
                p.z += 300.0f;
                ang = 180.0f;
                Hu3DModelPosSet(lbl_1_bss_470[1], -50.0f + p.x, p.y, p.z);
                Hu3DModelPosSet(lbl_1_bss_468[1], -50.0f + p.x, p.y, p.z);
                player[1].unk0 = 2;
                player[1].row = i;
                player[1].col = j;
                player[1].subRow = 1;
                player[1].subCol = 1;
                player[1].unk4 = 2;
                player[1].unk8 = i;
                player[1].unkC = j;
            }
            if (j == 0 && i == lbl_1_bss_3AC[2]) {
                p.x -= 300.0f;
                ang = 90.0f;
                Hu3DModelPosSet(lbl_1_bss_470[2], -50.0f + p.x, p.y, p.z);
                Hu3DModelPosSet(lbl_1_bss_468[2], -50.0f + p.x, p.y, p.z);
                player[2].unk0 = 3;
                player[2].row = i;
                player[2].col = j;
                player[2].subRow = 1;
                player[2].subCol = 1;
                player[2].unk4 = 3;
                player[2].unk8 = i;
                player[2].unkC = j;
            }
            if (j == end - 1 && i == lbl_1_bss_3AC[3]) {
                p.x += 300.0f;
                ang = -90.0f;
                Hu3DModelPosSet(lbl_1_bss_470[3], -50.0f + p.x, p.y, p.z);
                Hu3DModelPosSet(lbl_1_bss_468[3], -50.0f + p.x, p.y, p.z);
                player[3].unk0 = 4;
                player[3].row = i;
                player[3].col = j;
                player[3].subRow = 1;
                player[3].subCol = 1;
                player[3].unk4 = 4;
                player[3].unk8 = i;
                player[3].unkC = j;
            }
        }
    }
    }
}

void fn_1_9C74(Vec *out, s32 row, s32 col, s32 subRow, s32 subCol)
{
    out->x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
    out->y = lbl_1_bss_3E4.y;
    out->z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
    if (subCol == 0) {
        out->x -= 98.4375f;
    } else if (subCol == 2) {
        out->x += 98.4375f;
    }
    if (subRow == 0) {
        out->z -= 98.4375f;
    } else if (subRow == 2) {
        out->z += 98.4375f;
    }
}

void fn_1_9DA8(Vec *out, CARDWORK *work)
{
    CARDPLAYER *player;

    player = &work->player[work->g.idx[work->g.curPlayer]];
    if (player->unk0 != 0) {
        if (player->unk0 == 1) {
            s32 subRow;
            s32 subCol;
            s32 row;
            s32 col;
            subCol = player->subCol;
            subRow = player->subRow;
            col = player->col;
            row = player->row - 1;
            out->x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
            out->y = lbl_1_bss_3E4.y;
            out->z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
            if (subCol == 0) {
                out->x -= 98.4375f;
            } else if (subCol == 2) {
                out->x += 98.4375f;
            }
            if (subRow == 0) {
                out->z -= 98.4375f;
            } else if (subRow == 2) {
                out->z += 98.4375f;
            }
            player->angle = 0.0f;
            player->unk1C = 0.0f;
            return;
        }
        if (player->unk0 == 2) {
            s32 subRow;
            s32 subCol;
            s32 row;
            s32 col;
            subCol = player->subCol;
            subRow = player->subRow;
            col = player->col;
            row = player->row + 1;
            out->x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
            out->y = lbl_1_bss_3E4.y;
            out->z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
            if (subCol == 0) {
                out->x -= 98.4375f;
            } else if (subCol == 2) {
                out->x += 98.4375f;
            }
            if (subRow == 0) {
                out->z -= 98.4375f;
            } else if (subRow == 2) {
                out->z += 98.4375f;
            }
            player->angle = 180.0f;
            player->unk1C = 180.0f;
            return;
        }
        if (player->unk0 == 3) {
            s32 subRow;
            s32 subCol;
            s32 row;
            s32 col;
            subCol = player->subCol;
            subRow = player->subRow;
            col = player->col - 1;
            row = player->row;
            out->x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
            out->y = lbl_1_bss_3E4.y;
            out->z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
            if (subCol == 0) {
                out->x -= 98.4375f;
            } else if (subCol == 2) {
                out->x += 98.4375f;
            }
            if (subRow == 0) {
                out->z -= 98.4375f;
            } else if (subRow == 2) {
                out->z += 98.4375f;
            }
            player->angle = 90.0f;
            player->unk1C = 90.0f;
            return;
        }
        if (player->unk0 == 4) {
            s32 subRow;
            s32 subCol;
            s32 row;
            s32 col;
            subCol = player->subCol;
            subRow = player->subRow;
            col = player->col + 1;
            row = player->row;
            out->x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
            out->y = lbl_1_bss_3E4.y;
            out->z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
            if (subCol == 0) {
                out->x -= 98.4375f;
            } else if (subCol == 2) {
                out->x += 98.4375f;
            }
            if (subRow == 0) {
                out->z -= 98.4375f;
            } else if (subRow == 2) {
                out->z += 98.4375f;
            }
            player->angle = -90.0f;
            player->unk1C = -90.0f;
        }
    } else {
        s32 subRow;
        s32 subCol;
        s32 row;
        s32 col;
        subCol = player->subCol;
        subRow = player->subRow;
        col = player->col;
        row = player->row;
        out->x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
        out->y = lbl_1_bss_3E4.y;
        out->z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
        if (subCol == 0) {
            out->x -= 98.4375f;
        } else if (subCol == 2) {
            out->x += 98.4375f;
        }
        if (subRow == 0) {
            out->z -= 98.4375f;
        } else if (subRow == 2) {
            out->z += 98.4375f;
        }
    }
}

static void fn_1_A520(CARDWORK *work)
{
    s32 end;
    s32 i;
    s32 j;

    end = work->g.boardEnd;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            lbl_1_bss_8C4[i][j] = 0;
        }
    }
    fn_1_B104(end);
    for (i = 1; i < end - 1; i++) {
        for (j = 1; j < end - 1; j++) {
            fn_1_BB70(i, j, end);
        }
    }
    fn_1_C864(work);
    for (i = 0; i < end; i++) {
        for (j = 0; j < end; j++) {
            lbl_1_bss_A54[i][j] = (lbl_1_bss_8C4[i][j] & 0x100) ? ((lbl_1_bss_8C4[i][j] & 4096) ? 24 : ((lbl_1_bss_8C4[i][j] & 8192) ? 25 : 26)) : ((lbl_1_bss_8C4[i][j] & 0x200) ? ((lbl_1_bss_8C4[i][j] & 4096) ? 27 : ((lbl_1_bss_8C4[i][j] & 8192) ? 28 : ((lbl_1_bss_8C4[i][j] & 16384) ? 29 : 30))) : ((lbl_1_bss_8C4[i][j] & 0x400) ? ((lbl_1_bss_8C4[i][j] & 4096) ? 33 : ((lbl_1_bss_8C4[i][j] & 8192) ? 34 : 35)) : ((lbl_1_bss_8C4[i][j] & 0x800) ? 0x1F : ((lbl_1_bss_8C4[i][j] & 0xF) == 15 ? 13 : ((lbl_1_bss_8C4[i][j] & 0xF) == 12 ? 14 : ((lbl_1_bss_8C4[i][j] & 0xF) == 3 ? 15 : ((lbl_1_bss_8C4[i][j] & 0xF) == 11 ? 16 : ((lbl_1_bss_8C4[i][j] & 0xF) == 13 ? 17 : ((lbl_1_bss_8C4[i][j] & 0xF) == 7 ? 18 : ((lbl_1_bss_8C4[i][j] & 0xF) == 14 ? 19 : ((lbl_1_bss_8C4[i][j] & 0xF) == 10 ? 20 : ((lbl_1_bss_8C4[i][j] & 0xF) == 9 ? 21 : ((lbl_1_bss_8C4[i][j] & 0xF) == 5 ? 22 : 0x17)))))))))))));
            fn_1_AB64(i, j, lbl_1_bss_8C4[i][j]);
            if (lbl_1_bss_8C4[i][j] & 0xF00) {
                lbl_1_bss_8C4[i][j] |= 0x80;
            }
        }
    }
    lbl_1_bss_398 = 0;
    lbl_1_bss_394 = 0;
    lbl_1_bss_3F0 = 0;
}

PORT_GLOBAL void fn_1_AB64(s32 row, s32 col, s32 flags)
{
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            lbl_1_bss_540[row][col][i][j] = 0;
        }
    }
    switch (flags & 0xF) {
        case 15:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 0xF;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            lbl_1_bss_540[row][col][2][1] = 3;
            return;
        case 12:
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 0xC;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            return;
        case 3:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][1] = 3;
            lbl_1_bss_540[row][col][2][1] = 3;
            return;
        case 11:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][1] = 0xB;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            lbl_1_bss_540[row][col][2][1] = 3;
            return;
        case 13:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 0xD;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            return;
        case 7:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 7;
            lbl_1_bss_540[row][col][2][1] = 3;
            return;
        case 14:
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 0xE;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            lbl_1_bss_540[row][col][2][1] = 3;
            return;
        case 10:
            lbl_1_bss_540[row][col][1][1] = 0xA;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            lbl_1_bss_540[row][col][2][1] = 3;
            return;
        case 9:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][1] = 9;
            lbl_1_bss_540[row][col][1][2] = 0xC;
            return;
        case 5:
            lbl_1_bss_540[row][col][0][1] = 3;
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 5;
            return;
        case 6:
            lbl_1_bss_540[row][col][1][0] = 0xC;
            lbl_1_bss_540[row][col][1][1] = 6;
            lbl_1_bss_540[row][col][2][1] = 3;
        default:
            return;
    }
}

static void fn_1_B104(s32 size)
{
    s32 i;
    s32 r;

    lbl_1_bss_8C4[0][0] = 0xA;
    lbl_1_bss_8C4[size - 1][0] = 9;
    lbl_1_bss_8C4[0][size - 1] = 6;
    lbl_1_bss_8C4[size - 1][size - 1] = 5;
    for (i = 1; i < size - 1; i++) {
        lbl_1_bss_8C4[0][i] |= (lbl_1_bss_8C4[0][i - 1] & 8) ? 4 : 0;
        if (lbl_1_bss_8C4[0][i] == 0) {
            lbl_1_bss_8C4[0][i] |= 2;
        } else {
            lbl_1_bss_8C4[0][i] |= frandmod(2) * 2;
        }
        if (i == size - 2) {
            lbl_1_bss_8C4[0][i] |= (lbl_1_bss_8C4[0][size - 1] & 4) ? 8 : 0;
        } else if (lbl_1_bss_8C4[0][i] == 4) {
            r = frandmod(3);
            if (r == 0) {
                lbl_1_bss_8C4[0][i] |= 0xA;
            } else if (r == 1) {
                lbl_1_bss_8C4[0][i] |= 8;
            } else {
                lbl_1_bss_8C4[0][i] |= 2;
            }
        } else if (lbl_1_bss_8C4[0][i] == 2) {
            lbl_1_bss_8C4[0][i] |= 8;
        } else {
            lbl_1_bss_8C4[0][i] |= frandmod(2) * 8;
        }
    }
    for (i = 1; i < size - 1; i++) {
        lbl_1_bss_8C4[size - 1][i] |= (lbl_1_bss_8C4[size - 1][i - 1] & 8) ? 4 : 0;
        if (lbl_1_bss_8C4[size - 1][i] == 0) {
            lbl_1_bss_8C4[size - 1][i] |= 1;
        } else {
            lbl_1_bss_8C4[size - 1][i] |= frandmod(2);
        }
        if (i == size - 2) {
            lbl_1_bss_8C4[size - 1][i] |= (lbl_1_bss_8C4[size - 1][size - 1] & 4) ? 8 : 0;
        } else if (lbl_1_bss_8C4[size - 1][i] == 4) {
            r = frandmod(3);
            if (r == 0) {
                lbl_1_bss_8C4[size - 1][i] |= 9;
            } else if (r == 1) {
                lbl_1_bss_8C4[size - 1][i] |= 8;
            } else {
                lbl_1_bss_8C4[size - 1][i] |= 1;
            }
        } else if (lbl_1_bss_8C4[size - 1][i] == 1) {
            lbl_1_bss_8C4[size - 1][i] |= 8;
        } else {
            lbl_1_bss_8C4[size - 1][i] |= frandmod(2) * 8;
        }
    }
    for (i = 1; i < size - 1; i++) {
        lbl_1_bss_8C4[i][0] |= (lbl_1_bss_8C4[i - 1][0] & 2) ? 1 : 0;
        if (lbl_1_bss_8C4[i][0] == 0) {
            lbl_1_bss_8C4[i][0] |= 8;
        } else {
            lbl_1_bss_8C4[i][0] |= frandmod(2) * 8;
        }
        if (i == size - 2) {
            lbl_1_bss_8C4[i][0] |= (lbl_1_bss_8C4[size - 1][0] & 1) ? 2 : 0;
        } else if (lbl_1_bss_8C4[i][0] == 1) {
            r = frandmod(3);
            if (r == 0) {
                lbl_1_bss_8C4[i][0] |= 0xA;
            } else if (r == 1) {
                lbl_1_bss_8C4[i][0] |= 2;
            } else {
                lbl_1_bss_8C4[i][0] |= 8;
            }
        } else if (lbl_1_bss_8C4[i][0] == 8) {
            lbl_1_bss_8C4[i][0] |= 2;
        } else {
            lbl_1_bss_8C4[i][0] |= frandmod(2) * 2;
        }
    }
    for (i = 1; i < size - 1; i++) {
        lbl_1_bss_8C4[i][size - 1] |= (lbl_1_bss_8C4[i - 1][size - 1] & 2) ? 1 : 0;
        if (lbl_1_bss_8C4[i][size - 1] == 0) {
            lbl_1_bss_8C4[i][size - 1] |= 4;
        } else {
            lbl_1_bss_8C4[i][size - 1] |= frandmod(2) * 4;
        }
        if (i == size - 2) {
            lbl_1_bss_8C4[i][size - 1] |= (lbl_1_bss_8C4[size - 1][size - 1] & 1) ? 2 : 0;
        } else if (lbl_1_bss_8C4[i][size - 1] == 1) {
            r = frandmod(3);
            if (r == 0) {
                lbl_1_bss_8C4[i][size - 1] |= 6;
            } else if (r == 1) {
                lbl_1_bss_8C4[i][size - 1] |= 2;
            } else {
                lbl_1_bss_8C4[i][size - 1] |= 4;
            }
        } else if (lbl_1_bss_8C4[i][size - 1] == 4) {
            lbl_1_bss_8C4[i][size - 1] |= 2;
        } else {
            lbl_1_bss_8C4[i][size - 1] |= frandmod(2) * 2;
        }
    }
}

// NONMATCHING: register allocation of locals (original has one more callee-saved local)
static void fn_1_BB70(s32 row, s32 col, s32 size)
{
    s32 r;
    s32 cur;

    lbl_1_bss_8C4[row][col] |= (lbl_1_bss_8C4[row - 1][col] & 2) ? 1 : 0;
    lbl_1_bss_8C4[row][col] |= (lbl_1_bss_8C4[row][col - 1] & 8) ? 4 : 0;
    if (col == size - 2) {
        lbl_1_bss_8C4[row][col] |= (lbl_1_bss_8C4[row][size - 1] & 4) ? 8 : 0;
    } else {
        lbl_1_bss_8C4[row][col] |= frandmod(2) * 8;
    }
    if (lbl_1_bss_8C4[row][col] == 0) {
        r = frandmod(4);
        if (r == 0) {
            lbl_1_bss_8C4[row][col] |= 0xD;
            lbl_1_bss_8C4[row - 1][col] |= 2;
            lbl_1_bss_8C4[row][col - 1] |= 8;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        } else if (r == 1) {
            lbl_1_bss_8C4[row][col] |= 5;
            lbl_1_bss_8C4[row - 1][col] |= 2;
            lbl_1_bss_8C4[row][col - 1] |= 8;
        } else if (r == 2) {
            lbl_1_bss_8C4[row][col] |= 9;
            lbl_1_bss_8C4[row - 1][col] |= 2;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        } else {
            lbl_1_bss_8C4[row][col] |= 0xC;
            lbl_1_bss_8C4[row][col - 1] |= 8;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        }
    } else if (lbl_1_bss_8C4[row][col] == 1) {
        r = frandmod(3);
        if (r == 0) {
            lbl_1_bss_8C4[row][col] |= 0xC;
            lbl_1_bss_8C4[row][col - 1] |= 8;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        } else if (r == 1) {
            lbl_1_bss_8C4[row][col] |= 4;
            lbl_1_bss_8C4[row][col - 1] |= 8;
        } else {
            lbl_1_bss_8C4[row][col] |= 8;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        }
    } else if (lbl_1_bss_8C4[row][col] == 4) {
        r = frandmod(3);
        if (r == 0) {
            lbl_1_bss_8C4[row][col] |= 9;
            lbl_1_bss_8C4[row - 1][col] |= 2;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        } else if (r == 1) {
            lbl_1_bss_8C4[row][col] |= 1;
            lbl_1_bss_8C4[row - 1][col] |= 2;
        } else {
            lbl_1_bss_8C4[row][col] |= 8;
            lbl_1_bss_8C4[row][col + 1] |= 4;
        }
    } else if (lbl_1_bss_8C4[row][col] == 8) {
        r = frandmod(3);
        if (r == 0) {
            lbl_1_bss_8C4[row][col] |= 5;
            lbl_1_bss_8C4[row - 1][col] |= 2;
            lbl_1_bss_8C4[row][col - 1] |= 8;
        } else if (r == 1) {
            lbl_1_bss_8C4[row][col] |= 1;
            lbl_1_bss_8C4[row - 1][col] |= 2;
        } else {
            lbl_1_bss_8C4[row][col] |= 4;
            lbl_1_bss_8C4[row][col - 1] |= 8;
        }
    }
    if (row == size - 2) {
        lbl_1_bss_8C4[row][col] |= (lbl_1_bss_8C4[size - 1][col] & 1) ? 2 : 0;
    } else if (lbl_1_bss_8C4[row][col] == 5 || lbl_1_bss_8C4[row][col] == 9) {
        lbl_1_bss_8C4[row][col] |= 2;
    } else {
        lbl_1_bss_8C4[row][col] |= frandmod(2) * 2;
    }
    if (col == size - 2) {
        cur = 0;
        r = 0;
        for (;;) {
            if (r == 0) {
                if ((lbl_1_bss_8C4[row][cur] & 2) == 0) {
                    cur += 1;
                    if (cur == size) {
                        r = frandmod(size) + 1;
                        cur = 0;
                    }
                    continue;
                }
            } else if (frandmod(5) == 0) {
                lbl_1_bss_8C4[row][cur] |= 2;
                lbl_1_bss_8C4[row + 1][cur] |= 1;
                cur += 1;
                r -= 1;
                if (cur == size) {
                    cur = 0;
                }
                if (r != 0) {
                    continue;
                }
            } else {
                continue;
            }
            break;
        }
    }
    if (row == size - 2) {
        cur = 0;
        r = 0;
        for (;;) {
            if (r == 0) {
                if ((lbl_1_bss_8C4[cur][col] & 8) == 0) {
                    cur += 1;
                    if (cur == size) {
                        r = frandmod(size) + 1;
                        cur = 0;
                    }
                    continue;
                }
            } else if (frandmod(5) == 0) {
                lbl_1_bss_8C4[cur][col] |= 8;
                lbl_1_bss_8C4[cur][col + 1] |= 4;
                cur += 1;
                r -= 1;
                if (cur == size) {
                    cur = 0;
                }
                if (r != 0) {
                    continue;
                }
            } else {
                continue;
            }
            break;
        }
    }
}

void fn_1_C614(s32 arg0)
{
    s32 i;
    s32 r;

    lbl_1_bss_3D8[0] = lbl_1_bss_3D8[1] = lbl_1_bss_3D8[2] = 0;
    lbl_1_bss_3C8[0] = lbl_1_bss_3C8[1] = lbl_1_bss_3C8[2] = lbl_1_bss_3C8[3] = 0;
    lbl_1_bss_3BC[0] = lbl_1_bss_3BC[1] = lbl_1_bss_3BC[2] = 0;
    for (i = 0; i < arg0; i++) {
        r = frandmod(100);
        if (r < 0x32) {
            lbl_1_bss_3D8[0] += 1;
        } else if (r < 0x50) {
            lbl_1_bss_3D8[1] += 1;
        } else {
            lbl_1_bss_3D8[2] += 1;
        }
    }
    for (i = 0; i < arg0; i++) {
        r = frandmod(100);
        if (r < 0xA) {
            lbl_1_bss_3C8[0] += 1;
        } else if (r < 0x28) {
            lbl_1_bss_3C8[1] += 1;
        } else if (r < 0x46) {
            lbl_1_bss_3C8[2] += 1;
        } else {
            lbl_1_bss_3C8[3] += 1;
        }
    }
    for (i = 0; i < arg0; i++) {
        r = frandmod(100);
        if (r < 0x3C) {
            lbl_1_bss_3BC[0] += 1;
        } else if (r < 0x50) {
            lbl_1_bss_3BC[1] += 1;
        } else {
            lbl_1_bss_3BC[2] += 1;
        }
    }
}

#define C864_SET(arr, k, f) \
    do { \
        lbl_1_bss_8C4[i][j] |= (f); \
        arr[k] = arr[k] - 1; \
    } while (0)

// NONMATCHING: register allocation of locals (original skips r27)
static void fn_1_C864(CARDWORK *work)
{
    s32 i;
    s32 j;
    s32 end;
    s32 c;
    s32 a;
    s32 b;
    s32 r;

    end = work->g.boardEnd;
    a = 0;
    b = 0;
    c = 0;
    for (;;) {
        work->g.unk1C8 = 0;
        work->g.unk1CC = 0;
        work->g.unk1D0 = 0;
        fn_1_D7BC(work);
        fn_1_DC9C(work);
        fn_1_E17C(work);
        a = work->g.unk1C8;
        b = work->g.unk1CC;
        c = work->g.unk1D0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_8C4[lbl_1_bss_3AC[i]][lbl_1_bss_39C[i]] & 0x100) {
                a -= 1;
            } else if (lbl_1_bss_8C4[lbl_1_bss_3AC[i]][lbl_1_bss_39C[i]] & 0x200) {
                b -= 1;
            } else if (lbl_1_bss_8C4[lbl_1_bss_3AC[i]][lbl_1_bss_39C[i]] & 0x400) {
                c -= 1;
            }
        }
        lbl_1_bss_8C4[lbl_1_bss_3AC[0]][lbl_1_bss_39C[0]] &= 0xFF;
        lbl_1_bss_8C4[lbl_1_bss_3AC[1]][lbl_1_bss_39C[1]] &= 0xFF;
        lbl_1_bss_8C4[lbl_1_bss_3AC[2]][lbl_1_bss_39C[2]] &= 0xFF;
        lbl_1_bss_8C4[lbl_1_bss_3AC[3]][lbl_1_bss_39C[3]] &= 0xFF;
        if (a < end || b < end || c < end) {
            for (i = 0; i < 10; i++) {
                for (j = 0; j < 10; j++) {
                    lbl_1_bss_8C4[i][j] &= 0xFF;
                }
            }
            continue;
        }
        break;
    }
    do {
        i = frandmod(end);
        j = frandmod(end);
        if ((lbl_1_bss_8C4[i][j] & 0x100) && a > end) {
            lbl_1_bss_8C4[i][j] &= 0xFF;
            a -= 1;
        }
        if ((lbl_1_bss_8C4[i][j] & 0x200) && b > end) {
            lbl_1_bss_8C4[i][j] &= 0xFF;
            b -= 1;
        }
        if ((lbl_1_bss_8C4[i][j] & 0x400) && c > end) {
            lbl_1_bss_8C4[i][j] &= 0xFF;
            c -= 1;
        }
    } while (a != end || b != end || c != end);
    work->g.unk1C8 = a;
    work->g.unk1CC = b;
    work->g.unk1D0 = c;
    fn_1_C614(end);
    for (i = 0; i < end; i++) {
        for (j = 0; j < end; j++) {
            if (lbl_1_bss_8C4[i][j] & 0x100) {
                r = frandmod(3);
                if (r == 0) {
                    if (lbl_1_bss_3D8[0] > 0) {
                        C864_SET(lbl_1_bss_3D8, 0, 0x1000);
                    } else if (lbl_1_bss_3D8[1] > 0) {
                        C864_SET(lbl_1_bss_3D8, 1, 0x2000);
                    } else {
                        C864_SET(lbl_1_bss_3D8, 2, 0x4000);
                    }
                } else if (r == 1) {
                    if (lbl_1_bss_3D8[1] > 0) {
                        C864_SET(lbl_1_bss_3D8, 1, 0x2000);
                    } else if (lbl_1_bss_3D8[0] > 0) {
                        C864_SET(lbl_1_bss_3D8, 0, 0x1000);
                    } else {
                        C864_SET(lbl_1_bss_3D8, 2, 0x4000);
                    }
                } else if (lbl_1_bss_3D8[2] > 0) {
                    C864_SET(lbl_1_bss_3D8, 2, 0x4000);
                } else if (lbl_1_bss_3D8[0] > 0) {
                    C864_SET(lbl_1_bss_3D8, 0, 0x1000);
                } else {
                    C864_SET(lbl_1_bss_3D8, 1, 0x2000);
                }
            } else if (lbl_1_bss_8C4[i][j] & 0x200) {
                r = frandmod(4);
                if (r == 0) {
                        if (lbl_1_bss_3C8[0] > 0) {
                            C864_SET(lbl_1_bss_3C8, 0, 0x1000);
                        } else if (lbl_1_bss_3C8[1] > 0) {
                            C864_SET(lbl_1_bss_3C8, 1, 0x2000);
                        } else if (lbl_1_bss_3C8[2] > 0) {
                            C864_SET(lbl_1_bss_3C8, 2, 0x4000);
                        } else {
                            C864_SET(lbl_1_bss_3C8, 3, 0x8000);
                        }
                    } else if (r == 1) {
                        if (lbl_1_bss_3C8[1] > 0) {
                            C864_SET(lbl_1_bss_3C8, 1, 0x2000);
                        } else if (lbl_1_bss_3C8[0] > 0) {
                            C864_SET(lbl_1_bss_3C8, 0, 0x1000);
                        } else if (lbl_1_bss_3C8[2] > 0) {
                            C864_SET(lbl_1_bss_3C8, 2, 0x4000);
                        } else {
                            C864_SET(lbl_1_bss_3C8, 3, 0x8000);
                        }
                    } else if (r == 2) {
                        if (lbl_1_bss_3C8[2] > 0) {
                            C864_SET(lbl_1_bss_3C8, 2, 0x4000);
                        } else if (lbl_1_bss_3C8[0] > 0) {
                            C864_SET(lbl_1_bss_3C8, 0, 0x1000);
                        } else if (lbl_1_bss_3C8[1] > 0) {
                            C864_SET(lbl_1_bss_3C8, 1, 0x2000);
                        } else {
                            C864_SET(lbl_1_bss_3C8, 3, 0x8000);
                        }
                    } else {
                        if (lbl_1_bss_3C8[3] > 0) {
                            C864_SET(lbl_1_bss_3C8, 3, 0x8000);
                        } else if (lbl_1_bss_3C8[0] > 0) {
                            C864_SET(lbl_1_bss_3C8, 0, 0x1000);
                        } else if (lbl_1_bss_3C8[1] > 0) {
                            C864_SET(lbl_1_bss_3C8, 1, 0x2000);
                        } else {
                            C864_SET(lbl_1_bss_3C8, 2, 0x4000);
                        }
                }
            } else if (lbl_1_bss_8C4[i][j] & 0x400) {
                r = frandmod(3);
                if (r == 0) {
                    if (lbl_1_bss_3BC[0] > 0) {
                        C864_SET(lbl_1_bss_3BC, 0, 0x1000);
                    } else if (lbl_1_bss_3BC[1] > 0) {
                        C864_SET(lbl_1_bss_3BC, 1, 0x2000);
                    } else {
                        C864_SET(lbl_1_bss_3BC, 2, 0x4000);
                    }
                } else if (r == 1) {
                    if (lbl_1_bss_3BC[1] > 0) {
                        C864_SET(lbl_1_bss_3BC, 1, 0x2000);
                    } else if (lbl_1_bss_3BC[0] > 0) {
                        C864_SET(lbl_1_bss_3BC, 0, 0x1000);
                    } else {
                        C864_SET(lbl_1_bss_3BC, 2, 0x4000);
                    }
                } else if (lbl_1_bss_3BC[2] > 0) {
                    C864_SET(lbl_1_bss_3BC, 2, 0x4000);
                } else if (lbl_1_bss_3BC[0] > 0) {
                    C864_SET(lbl_1_bss_3BC, 0, 0x1000);
                } else {
                    C864_SET(lbl_1_bss_3BC, 1, 0x2000);
                }
            }
        }
    }
}

static void fn_1_D7BC(CARDWORK *work)
{
    s32 i;
    s32 row;
    s32 end;
    s32 r;
    s32 start;

    end = work->g.boardEnd;
    row = 0;
    start = 1;
    for (i = start; i < end - 1; i++) {
        r = frandmod(3);
        if (r == 0) {
            if ((lbl_1_bss_8C4[row][i - 1] & 0x100) == 0) {
                lbl_1_bss_8C4[row][i] |= 0x100;
                work->g.unk1C8 = work->g.unk1C8 + 1;
            } else if (frandmod(2) != 0) {
                if (work->g.unk1CC < end) {
                    lbl_1_bss_8C4[row][i] |= 0x200;
                    work->g.unk1CC = work->g.unk1CC + 1;
                } else {
                    lbl_1_bss_8C4[row][i] |= 0x400;
                    work->g.unk1D0 = work->g.unk1D0 + 1;
                }
            } else if (work->g.unk1D0 < end) {
                lbl_1_bss_8C4[row][i] |= 0x400;
                work->g.unk1D0 = work->g.unk1D0 + 1;
            } else {
                lbl_1_bss_8C4[row][i] |= 0x200;
                work->g.unk1CC = work->g.unk1CC + 1;
            }
        } else if (r == 1) {
            if ((lbl_1_bss_8C4[row][i - 1] & 0x200) == 0) {
                lbl_1_bss_8C4[row][i] |= 0x200;
                work->g.unk1CC = work->g.unk1CC + 1;
            } else if (frandmod(2) != 0) {
                if (work->g.unk1C8 < end) {
                    lbl_1_bss_8C4[row][i] |= 0x100;
                    work->g.unk1C8 = work->g.unk1C8 + 1;
                } else {
                    lbl_1_bss_8C4[row][i] |= 0x400;
                    work->g.unk1D0 = work->g.unk1D0 + 1;
                }
            } else if (work->g.unk1D0 < end) {
                lbl_1_bss_8C4[row][i] |= 0x400;
                work->g.unk1D0 = work->g.unk1D0 + 1;
            } else {
                lbl_1_bss_8C4[row][i] |= 0x100;
                work->g.unk1C8 = work->g.unk1C8 + 1;
            }
        } else if ((lbl_1_bss_8C4[row][i - 1] & 0x400) == 0) {
            lbl_1_bss_8C4[row][i] |= 0x400;
            work->g.unk1D0 = work->g.unk1D0 + 1;
        } else if (frandmod(2) != 0) {
            if (work->g.unk1C8 < end) {
                lbl_1_bss_8C4[row][i] |= 0x100;
                work->g.unk1C8 = work->g.unk1C8 + 1;
            } else {
                lbl_1_bss_8C4[row][i] |= 0x200;
                work->g.unk1CC = work->g.unk1CC + 1;
            }
        } else if (work->g.unk1CC < end) {
            lbl_1_bss_8C4[row][i] |= 0x200;
            work->g.unk1CC = work->g.unk1CC + 1;
        } else {
            lbl_1_bss_8C4[row][i] |= 0x100;
            work->g.unk1C8 = work->g.unk1C8 + 1;
        }
    }
    for (i = start; i < end - 1; i++) {
        if (lbl_1_bss_8C4[row][i] & 0x400) {
            lbl_1_bss_8C4[row][i] &= ~0x400;
        }
    }
    work->g.unk1D0 = 0;
}

static void fn_1_DC9C(CARDWORK *work)
{
    s32 i;
    s32 row;
    s32 end;
    s32 r;
    s32 start;

    end = work->g.boardEnd;
    start = 1;
    row = 0;
    for (i = start; i < end - 1; i++) {
        r = frandmod(3);
        if (r == 0) {
            if ((lbl_1_bss_8C4[i - 1][row] & 0x100) == 0) {
                lbl_1_bss_8C4[i][row] |= 0x100;
                work->g.unk1C8 = work->g.unk1C8 + 1;
            } else if (frandmod(2) != 0) {
                if (work->g.unk1CC < end) {
                    lbl_1_bss_8C4[i][row] |= 0x200;
                    work->g.unk1CC = work->g.unk1CC + 1;
                } else {
                    lbl_1_bss_8C4[i][row] |= 0x400;
                    work->g.unk1D0 = work->g.unk1D0 + 1;
                }
            } else if (work->g.unk1D0 < end) {
                lbl_1_bss_8C4[i][row] |= 0x400;
                work->g.unk1D0 = work->g.unk1D0 + 1;
            } else {
                lbl_1_bss_8C4[i][row] |= 0x200;
                work->g.unk1CC = work->g.unk1CC + 1;
            }
        } else if (r == 1) {
            if ((lbl_1_bss_8C4[i - 1][row] & 0x200) == 0) {
                lbl_1_bss_8C4[i][row] |= 0x200;
                work->g.unk1CC = work->g.unk1CC + 1;
            } else if (frandmod(2) != 0) {
                if (work->g.unk1C8 < end) {
                    lbl_1_bss_8C4[i][row] |= 0x100;
                    work->g.unk1C8 = work->g.unk1C8 + 1;
                } else {
                    lbl_1_bss_8C4[i][row] |= 0x400;
                    work->g.unk1D0 = work->g.unk1D0 + 1;
                }
            } else if (work->g.unk1D0 < end) {
                lbl_1_bss_8C4[i][row] |= 0x400;
                work->g.unk1D0 = work->g.unk1D0 + 1;
            } else {
                lbl_1_bss_8C4[i][row] |= 0x100;
                work->g.unk1C8 = work->g.unk1C8 + 1;
            }
        } else if ((lbl_1_bss_8C4[i - 1][row] & 0x400) == 0) {
            lbl_1_bss_8C4[i][row] |= 0x400;
            work->g.unk1D0 = work->g.unk1D0 + 1;
        } else if (frandmod(2) != 0) {
            if (work->g.unk1C8 < end) {
                lbl_1_bss_8C4[i][row] |= 0x100;
                work->g.unk1C8 = work->g.unk1C8 + 1;
            } else {
                lbl_1_bss_8C4[i][row] |= 0x200;
                work->g.unk1CC = work->g.unk1CC + 1;
            }
        } else if (work->g.unk1CC < end) {
            lbl_1_bss_8C4[i][row] |= 0x200;
            work->g.unk1CC = work->g.unk1CC + 1;
        } else {
            lbl_1_bss_8C4[i][row] |= 0x100;
            work->g.unk1C8 = work->g.unk1C8 + 1;
        }
    }
    for (i = start; i < end - 1; i++) {
        if (lbl_1_bss_8C4[i][row] & 0x400) {
            lbl_1_bss_8C4[i][row] &= ~0x400;
        }
    }
    work->g.unk1D0 = 0;
}

// NONMATCHING: one branch offset differs (code otherwise identical)
static void fn_1_E17C(CARDWORK *work)
{
    s32 i;
    s32 j;
    s32 end;
    s32 r;
    s32 rs;
    s32 cs;
    s32 re;
    s32 ce;

    end = work->g.boardEnd;
    rs = 1;
    cs = 1;
    re = end;
    ce = end;
    for (i = rs; i < re; i++) {
        for (j = cs; j < ce; j++) {
            if (i != end - 1 || j != end - 1) {
                r = frandmod(3);
                if (r == 0) {
                    if ((lbl_1_bss_8C4[i - 1][j] & 0x100) == 0) {
                        if ((lbl_1_bss_8C4[i][j - 1] & 0x100) == 0) {
                            lbl_1_bss_8C4[i][j] |= 0x100;
                            work->g.unk1C8 = work->g.unk1C8 + 1;
                        } else if (lbl_1_bss_8C4[i - 1][j] & 0x200) {
                            lbl_1_bss_8C4[i][j] |= 0x400;
                            work->g.unk1D0 = work->g.unk1D0 + 1;
                        } else {
                            lbl_1_bss_8C4[i][j] |= 0x200;
                            work->g.unk1CC = work->g.unk1CC + 1;
                        }
                    } else if (lbl_1_bss_8C4[i][j - 1] & 0x100) {
                        if (frandmod(2) != 0) {
                            if (work->g.unk1CC < end) {
                                lbl_1_bss_8C4[i][j] |= 0x200;
                                work->g.unk1CC = work->g.unk1CC + 1;
                            } else {
                                lbl_1_bss_8C4[i][j] |= 0x400;
                                work->g.unk1D0 = work->g.unk1D0 + 1;
                            }
                        } else if (work->g.unk1D0 < end) {
                            lbl_1_bss_8C4[i][j] |= 0x400;
                            work->g.unk1D0 = work->g.unk1D0 + 1;
                        } else {
                            lbl_1_bss_8C4[i][j] |= 0x200;
                            work->g.unk1CC = work->g.unk1CC + 1;
                        }
                    } else if (lbl_1_bss_8C4[i][j - 1] & 0x200) {
                        lbl_1_bss_8C4[i][j] |= 0x400;
                        work->g.unk1D0 = work->g.unk1D0 + 1;
                    } else {
                        lbl_1_bss_8C4[i][j] |= 0x200;
                        work->g.unk1CC = work->g.unk1CC + 1;
                    }
                } else if (r == 1) {
                    if ((lbl_1_bss_8C4[i - 1][j] & 0x200) == 0) {
                        if ((lbl_1_bss_8C4[i][j - 1] & 0x200) == 0) {
                            lbl_1_bss_8C4[i][j] |= 0x200;
                            work->g.unk1CC = work->g.unk1CC + 1;
                        } else if (lbl_1_bss_8C4[i - 1][j] & 0x100) {
                            lbl_1_bss_8C4[i][j] |= 0x400;
                            work->g.unk1D0 = work->g.unk1D0 + 1;
                        } else {
                            lbl_1_bss_8C4[i][j] |= 0x100;
                            work->g.unk1C8 = work->g.unk1C8 + 1;
                        }
                    } else if (lbl_1_bss_8C4[i][j - 1] & 0x200) {
                        if (frandmod(2) != 0) {
                            if (work->g.unk1C8 < end) {
                                lbl_1_bss_8C4[i][j] |= 0x100;
                                work->g.unk1C8 = work->g.unk1C8 + 1;
                            } else {
                                lbl_1_bss_8C4[i][j] |= 0x400;
                                work->g.unk1D0 = work->g.unk1D0 + 1;
                            }
                        } else if (work->g.unk1D0 < end) {
                            lbl_1_bss_8C4[i][j] |= 0x400;
                            work->g.unk1D0 = work->g.unk1D0 + 1;
                        } else {
                            lbl_1_bss_8C4[i][j] |= 0x100;
                            work->g.unk1C8 = work->g.unk1C8 + 1;
                        }
                    } else if (lbl_1_bss_8C4[i][j - 1] & 0x100) {
                        lbl_1_bss_8C4[i][j] |= 0x400;
                        work->g.unk1D0 = work->g.unk1D0 + 1;
                    } else {
                        lbl_1_bss_8C4[i][j] |= 0x100;
                        work->g.unk1C8 = work->g.unk1C8 + 1;
                    }
                } else if ((lbl_1_bss_8C4[i - 1][j] & 0x400) == 0) {
                    if ((lbl_1_bss_8C4[i][j - 1] & 0x400) == 0) {
                        lbl_1_bss_8C4[i][j] |= 0x400;
                        work->g.unk1D0 = work->g.unk1D0 + 1;
                    } else if (lbl_1_bss_8C4[i - 1][j] & 0x100) {
                        lbl_1_bss_8C4[i][j] |= 0x200;
                        work->g.unk1CC = work->g.unk1CC + 1;
                    } else {
                        lbl_1_bss_8C4[i][j] |= 0x100;
                        work->g.unk1C8 = work->g.unk1C8 + 1;
                    }
                } else if (lbl_1_bss_8C4[i][j - 1] & 0x400) {
                    if (frandmod(2) != 0) {
                        if (work->g.unk1C8 < end) {
                            lbl_1_bss_8C4[i][j] |= 0x100;
                            work->g.unk1C8 = work->g.unk1C8 + 1;
                        } else {
                            lbl_1_bss_8C4[i][j] |= 0x200;
                            work->g.unk1CC = work->g.unk1CC + 1;
                        }
                    } else if (work->g.unk1CC < end) {
                        lbl_1_bss_8C4[i][j] |= 0x200;
                        work->g.unk1CC = work->g.unk1CC + 1;
                    } else {
                        lbl_1_bss_8C4[i][j] |= 0x100;
                        work->g.unk1C8 = work->g.unk1C8 + 1;
                    }
                } else if (lbl_1_bss_8C4[i][j - 1] & 0x100) {
                    lbl_1_bss_8C4[i][j] |= 0x200;
                    work->g.unk1CC = work->g.unk1CC + 1;
                } else {
                    lbl_1_bss_8C4[i][j] |= 0x100;
                    work->g.unk1C8 = work->g.unk1C8 + 1;
                }
            }
        }
    }
    for (i = rs; i < re; i++) {
        for (j = cs; j < ce; j++) {
            if ((i == end - 1 || j == end - 1) && (lbl_1_bss_8C4[i][j] & 0x400)) {
                lbl_1_bss_8C4[i][j] &= ~0x400;
                work->g.unk1D0 = work->g.unk1D0 - 1;
            }
        }
    }
}

s32 fn_1_EB38(s32 row, s32 col)
{
    s32 done = 0;
    char names[4][15] = { "S3_c_ura_item", "S3_c_ura_event", "c_ura_star", "S3_c_ura_r" };
    s32 a;
    s32 b;

    if (lbl_1_bss_398 == 0) {
        a = (lbl_1_bss_8C4[row][col] & 0xF) == 0xF ? 0 : (lbl_1_bss_8C4[row][col] & 0xF) == 0xC ? 1 : (lbl_1_bss_8C4[row][col] & 0xF) == 3 ? 2 : (lbl_1_bss_8C4[row][col] & 0xF) == 0xB ? 3 : (lbl_1_bss_8C4[row][col] & 0xF) == 0xD ? 4 : (lbl_1_bss_8C4[row][col] & 0xF) == 7 ? 5 : (lbl_1_bss_8C4[row][col] & 0xF) == 0xE ? 6 : (lbl_1_bss_8C4[row][col] & 0xF) == 0xA ? 7 : (lbl_1_bss_8C4[row][col] & 0xF) == 9 ? 8 : (lbl_1_bss_8C4[row][col] & 0xF) == 5 ? 9 : 10;
        b = (lbl_1_bss_8C4[row][col] & 0x100)
            ? 0
            : ((lbl_1_bss_8C4[row][col] & 0x200) ? 1 : ((lbl_1_bss_8C4[row][col] & 0x400) ? 2 : 3));
        lbl_1_bss_330[lbl_1_bss_394] = Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[a + 0x5B], 0x10000000), lbl_1_bss_478[row][col], names[b]);
        lbl_1_bss_394 += 1;
        lbl_1_bss_398 = 1;
        fn_1_F2A8(0, 0, 0);
    } else if (fn_1_F2A8(2, row, col) != 0) {
        lbl_1_bss_398 = 0;
        done = 1;
    }
    return done;
}

void fn_1_F104(s32 row, s32 col)
{
    lbl_1_bss_330[lbl_1_bss_394] = Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[32], 0x10000000), lbl_1_bss_478[row][col], "S3_c029");
    lbl_1_bss_394 += 1;
}

void fn_1_F1A8(s32 row, s32 col)
{
    lbl_1_bss_330[lbl_1_bss_394] = Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[32], 0x10000000), lbl_1_bss_478[row][col], "S3_c028");
    lbl_1_bss_394 += 1;
}

void fn_1_F24C(void)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_394; i++) {
        Hu3DAnimKill(lbl_1_bss_330[i]);
    }
}

PORT_GLOBAL s32 fn_1_F2A8(s32 mode, s32 row, s32 col)
{
    Vec pos;
    Vec pos2;
    s16 model;
    Vec *pp;
    s32 done;

    done = 0;
    if (mode == 0) {
        lbl_1_bss_32C = 1;
        lbl_1_bss_324 = 0.0f;
        lbl_1_bss_320 = 0;
        done = 1;
    } else if (lbl_1_bss_32C == 0) {
        if (mode == 1) {
            lbl_1_bss_328 -= 10.0f;
            if (lbl_1_bss_328 < 0.0f) {
                lbl_1_bss_328 = 180.0f;
                lbl_1_bss_32C = 2;
            } else {
                Hu3DModelRotSet(lbl_1_bss_478[row][col], 0.0f, 0.0f, lbl_1_bss_328);
            }
        } else {
            lbl_1_bss_328 += 10.0f;
            if (lbl_1_bss_328 > 180.0f) {
                lbl_1_bss_328 = 0.0f;
                lbl_1_bss_32C = 2;
            } else {
                Hu3DModelRotSet(lbl_1_bss_478[row][col], 0.0f, 0.0f, -lbl_1_bss_328);
            }
        }
    } else {
        pos.x = lbl_1_bss_3E4.x + 300.0f * (f32)col;
        pos.y = lbl_1_bss_3E4.y;
        pos.z = lbl_1_bss_3E4.z + 300.0f * (f32)row;
        Hu3DModelPosSet(lbl_1_bss_478[row][col], -50.0f + pos.x, pos.y + lbl_1_bss_324, pos.z);
        if (lbl_1_bss_32C == 1) {
            lbl_1_bss_324 += 5.0f;
            if (lbl_1_bss_324 > 100.0f) {
                lbl_1_bss_324 = 100.0f;
                lbl_1_bss_32C = 0;
                if (mode == 1) {
                    lbl_1_bss_328 = 180.0f;
                } else {
                    lbl_1_bss_328 = 0.0f;
                }
                if ((lbl_1_bss_8C4[row][col] & 0x400) && (lbl_1_bss_8C4[row][col] & 0x10) == 0) {
                    HuAudSStreamVolSet(0, 0, 1000);
                    if (lbl_1_bss_8C4[row][col] & 0x1000) {
                        fn_1_8D04(0x402, lbl_1_bss_478[row][col], 1);
                    } else if (lbl_1_bss_8C4[row][col] & 0x2000) {
                        fn_1_8D04(0x403, lbl_1_bss_478[row][col], 1);
                    } else if (lbl_1_bss_8C4[row][col] & 0x4000) {
                        fn_1_8D04(0x404, lbl_1_bss_478[row][col], 1);
                    }
                } else if ((lbl_1_bss_8C4[row][col] & 0x200) && (lbl_1_bss_8C4[row][col] & 0x10) == 0) {
                    if (lbl_1_bss_8C4[row][col] & 0xC000) {
                        fn_1_8D04(0x451, lbl_1_bss_478[row][col], 1);
                    } else {
                        fn_1_8D04(0x3F6, lbl_1_bss_478[row][col], 1);
                    }
                } else {
                    fn_1_8D04(0x3F6, lbl_1_bss_478[row][col], 1);
                }
            }
        } else {
            lbl_1_bss_324 -= 5.0f;
            if (lbl_1_bss_324 < 0.0f) {
                lbl_1_bss_8C4[row][col] |= 0x10;
                lbl_1_bss_324 = 0.0f;
                done = 1;
            }
            if (lbl_1_bss_320 == 0) {
                if (lbl_1_bss_324 <= 5.0f) {
                    pos.x += -50.0f;
                    pos.y += 1.0f;
                    pos2 = pos;
                    pp = &pos2;
                    model = fn_1_3ED3C(0, pp);
                    lbl_1_bss_320 = 1;
                    fn_1_8D04(0x454, lbl_1_bss_478[row][col], 1);
                }
            }
        }
    }
    return done;
}

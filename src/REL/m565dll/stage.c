#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "humath.h"
#include "string.h"

#include "REL/m565dll.h"

// TODO(shared header): rand8 has no declaration in include/game
int rand8(void);

// other units of this module (TODO(shared header): m565dll.h)
void fn_1_C98(s32 seNo, s32 pan);
void fn_1_CC8(s32 seNo, s32 vol);

void fn_1_4554(M565Stage *stage, M565Game *game);
void fn_1_4AE0(M565Stage *stage);
void fn_1_4BCC(M565Stage *stage);
void fn_1_5284(M565Stage *stage, M565Cell **out);
void fn_1_5700(M565Stage *stage, M565Cell *cell, M565List *group);
void fn_1_57E4(M565Stage *stage, M565Cell *from, s16 col, s16 row, M565List *group);
void fn_1_5998(M565Stage *stage);
void fn_1_5EB0(M565Stage *stage, Vec *pos, volatile s32 type, M565Cell **out);
void fn_1_5F24(M565Stage *stage, Vec *pos, M565Cell **out);
void fn_1_6140(M565Stage *stage, Vec *pos, M565Cell **out);
void fn_1_6474(M565Stage *stage, M565Cell *cell);
void fn_1_6540(M565Stage *volatile stage, M565Cell *cell);
void fn_1_66D4(M565Stage *volatile stage, M565Cell *cell);
void fn_1_677C(M565Stage *stage, M565Cell *cell);
void fn_1_68A0(M565Stage *stage, M565Cell *cell);
void fn_1_7578(M565Stage *volatile stage, Vec *pos);
void fn_1_7624(M565Stage *volatile stage);
void fn_1_76C0(M565Cell *cell);

M565CellInit lbl_1_data_58[10][10] = {
    {
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0x64, 0, 0x780003, 0x780036, 0, 0, 0.0f, 0.0f },
        { 0, 0, 0, 0, 0, 0, 40.0f, 0.0f },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0x64, 0, 0x780004, 0x780037, 0, 0, -10.0f, 0.0f },
        { 0x64, 0, 0x780005, 0x780038, 0, 0, 0.0f, -10.0f },
        { 0, 0, 0, 0, 0, 0, -20.0f, 0.0f },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0 },
        { 0 },
        { 0 },
        { 0, 0, 0, 0, 0, 0, -40.0f, 0.0f },
        { 0x64, 0, 0x780006, 0x780039, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780007, 0x78003A, 0, 0, 0.0f, 0.0f },
        { 0, 0, 0, 0, 0, 0, 40.0f, 0.0f },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0x64, 0, 0x780008, 0x78003B, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780009, 0x78003C, 0, 0, 20.0f, 0.0f },
        { 0x64, 0, 0x78000A, 0x78003D, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78000B, 0x78003E, 1, 0, 0.0f, 15.0f },
        { 0x64, 0, 0x78000C, 0x78003F, 1, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78000D, 0x780040, 1, 0, -20.0f, 15.0f },
        { 0x64, 0, 0x78000E, 0x780041, 1, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78000F, 0x780042, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780010, 0x780043, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780011, 0x780044, 0, 0, 0.0f, -5.0f },
    },
    {
        { 0, 0, 0, 0, 0, 0, -40.0f, 20.0f },
        { 0x64, 0, 0x780012, 0x780045, 0, 0, 0.0f, -10.0f },
        { 0x64, 0, 0x780013, 0x780046, 0, 0, -10.0f, 5.0f },
        { 0x64, 0, 0x780014, 0x780047, 1, 0, 10.0f, 10.0f },
        { 0x64, 0, 0x780015, 0x780048, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780016, 0x780049, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780017, 0x78004A, 1, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780018, 0x78004B, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780019, 0x78004C, 0, 0, -30.0f, 0.0f },
        { 0, 0, 0, 0, 0, 0, 40.0f, 20.0f },
    },
    {
        { 0 },
        { 0x64, 0, 0x78001A, 0x78004D, 0, 0, 25.0f, 0.0f },
        { 0x64, 0, 0x78001B, 0x78004E, 1, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78001C, 0x78004F, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78001D, 0x780050, 0, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78001E, 0x780051, 0, 0, -10.0f, -10.0f },
        { 0x64, 0, 0x78001F, 0x780052, 0, 0, 0.0f, -15.0f },
        { 0x64, 0, 0x780020, 0x780053, 1, 0, -10.0f, 0.0f },
        { 0x64, 0, 0x780021, 0x780054, 0, 0, -10.0f, 0.0f },
        { 0 },
    },
    {
        { 0 },
        { 0 },
        { 0x64, 0, 0x780022, 0x780055, 1, 0, 20.0f, 0.0f },
        { 0x64, 0, 0x780023, 0x780056, 1, 0, -10.0f, -20.0f },
        { 0x64, 0, 0x780024, 0x780057, 0, 0, 10.0f, -15.0f },
        { 0x64, 0, 0x780025, 0x780058, 0, 0, -10.0f, -10.0f },
        { 0x64, 0, 0x780026, 0x780059, 1, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x780027, 0x78005A, 1, 0, -20.0f, 0.0f },
        { 0 },
        { 0 },
    },
    {
        { 0 },
        { 0 },
        { 0x64, 0, 0x780028, 0x78005B, 0, 0, 0.0f, -25.0f },
        { 0x64, 0, 0x780029, 0x78005C, 0, 0, 0.0f, -10.0f },
        { 0x64, 0, 0x78002A, 0x78005D, 1, 0, 0.0f, 0.0f },
        { 0x64, 0, 0x78002B, 0x78005E, 1, 0, 0.0f, -15.0f },
        { 0x64, 0, 0x78002C, 0x78005F, 0, 0, -10.0f, 0.0f },
        { 0x64, 0, 0x78002D, 0x780060, 0, 0, -10.0f, 0.0f },
        { 0 },
        { 0 },
    },
    {
        { 0 },
        { 0 },
        { 0x64, 0, 0x78002E, 0x780061, 0, 0, 10.0f, -15.0f },
        { 0x64, 0, 0x78002F, 0x780062, 0, 0, 5.0f, -20.0f },
        { 0x64, 0, 0x780030, 0x780063, 1, 0, 25.0f, -25.0f },
        { 0x64, 0, 0x780031, 0x780064, 1, 0, -10.0f, -10.0f },
        { 0x64, 0, 0x780032, 0x780065, 0, 0, 0.0f, -15.0f },
        { 0x64, 0, 0x780033, 0x780066, 0, 0, 0.0f, -35.0f },
        { 0 },
        { 0 },
    },
    {
        { 0 },
        { 0 },
        { 0x64, 0, 0x780034, 0x780067, 0, 0, 0.0f, 0.0f },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0x64, 0, 0x780035, 0x780068, 0, 0, 0.0f, 0.0f },
        { 0 },
        { 0 },
    },
};

static s32 lbl_1_bss_7818;

// NONMATCHING: register allocation only
void fn_1_4554(M565Stage *stage, M565Game *game)
{
    M565Game *volatile gameV = game;
    M565Cell *cell;
    s32 i;
    s16 mdl;
    s32 j;
    M565StageFx *fx;
    float sumX[10];
    float sumZ[10];
    s16 cntX[10];
    s16 cntZ[10];

    memset(stage, 0, sizeof(M565Stage));
    stage->game = game;
    stage->seId = -1;
    fn_1_0(&stage->list0);
    fn_1_0(&stage->list);
    memset(sumX, 0, sizeof(sumX));
    memset(sumZ, 0, sizeof(sumZ));
    memset(cntX, 0, sizeof(cntX));
    memset(cntZ, 0, sizeof(cntZ));
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            cell = &stage->cell[i][j];
            memset(cell, 0, sizeof(M565Cell));
            cell->stage = stage;
            cell->state = lbl_1_data_58[i][j].state;
            cell->flag = lbl_1_data_58[i][j].flag;
            cell->col = j;
            cell->row = i;
            if (cell->state == 0x64) {
                mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_58[i][j].mdlNum, 0x10000000, HEAP_MODEL));
                cell->mdl = mdl;
                Hu3DModelShadowMapSet(mdl);
                Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(mdl, 1);
                Hu3DModelLayerSet(mdl, 0);
                Hu3DModelAttrReset(mdl, 1);
                mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_58[i][j].mdl2Num, 0x10000000, HEAP_MODEL));
                cell->mdl2 = mdl;
                Hu3DModelAttrSet(mdl, 1);
                fn_1_76C0(cell);
                sumX[cell->col] += cell->pos.x;
                sumZ[cell->row] += cell->pos.z;
                cntX[cell->col]++;
                cntZ[cell->row]++;
                fn_1_A0(&stage->list0, &cell->node4C, cell);
                fn_1_A0(&stage->list, &cell->node, cell);
            }
            else {
                cell->mdl = 0;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            cell = &stage->cell[i][j];
            if (cell->state == 0) {
                cell->pos.x = sumX[cell->col] / (float)cntX[cell->col];
                cell->pos.y = 0.0f;
                cell->pos.z = sumZ[cell->row] / (float)cntZ[cell->row];
                cell->pos.x += lbl_1_data_58[cell->row][cell->col].offX;
                cell->pos.z += lbl_1_data_58[cell->row][cell->col].offZ;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        fx = &stage->fx[i];
        memset(fx, 0, sizeof(M565StageFx));
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x780069, 0x10000000, HEAP_MODEL));
        fx->mdl = mdl;
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdl, 10.0f, 10.0f, 10.0f);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DModelLayerSet(mdl, 4);
        fx->motion = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x780077, 0x10000000, HEAP_MODEL));
        Hu3DMotionSpeedSet(mdl, 2.0f);
        Hu3DMotionSet(mdl, fx->motion);
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DModelAttrSet(mdl, 1);
    }
    fn_1_5998(stage);
}

void fn_1_4AE0(M565Stage *stage)
{
    s32 i;
    s32 j;
    M565Cell *cell;
    M565StageFx *fx;

    for (i = 0; i < 10; i++) {
        fx = &stage->fx[i];
        Hu3DMotionKill(fx->motion);
        Hu3DModelKill(fx->mdl);
        memset(fx, 0, sizeof(M565StageFx));
    }
    fn_1_30(&stage->list);
    fn_1_30(&stage->list0);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            cell = &stage->cell[i][j];
            Hu3DModelKill(cell->mdl2);
            Hu3DModelKill(cell->mdl);
            memset(cell, 0, sizeof(M565Cell));
        }
    }
    memset(stage, 0, sizeof(M565Stage));
}

void fn_1_4BCC(M565Stage *stage)
{
    M565Game *game = stage->game;
    M565Work *work = game->work;
    M565Node *node;
    M565Node *next;
    M565Cell *cell;
    M565List *group;
    float f31;
    s32 se;
    float f29;
    s16 tries;
    s32 i;
    s32 colDiff;
    s32 rowDiff;
    float sndVol;
    float sndPan;
    float sndVol2;
    float sndPan2;
    float f30;

    stage->unk30D0 = 0;
    for (node = stage->list.head; node != 0; node = node->next) {
        cell = node->data;
        if (cell->state == 0x65) {
            if (work->unk3870 != 0) {
                if (cell->timer <= 0) {
                    fn_1_6474(stage, cell);
                    if (stage->seId >= 0) {
                        fn_1_C40(stage->seId);
                        stage->seId = -1;
                    }
                    if (MgSeqModeGet() == 5 && stage->seTimer <= 0) {
                        fn_1_A10(&cell->pos, &sndVol, &sndPan);
                        se = fn_1_C18(0x8DB);
                        fn_1_CC8(se, (s32)sndVol);
                        fn_1_C98(se, (s32)sndPan);
                        stage->seTimer = 10;
                    }
                }
                else if (cell->timer <= 60) {
                    if ((lbl_1_bss_0->frame / 3) & 1) {
                        f31 = 1.0f;
                    }
                    else {
                        f31 = -1.0f;
                    }
                    f29 = 3.0f * f31;
                    Hu3DModelPosSet(cell->mdl, 0.0f, f29, 0.0f);
                    if (stage->seId < 0 && MgSeqModeGet() == 5) {
                        fn_1_A10(&cell->pos, &sndVol2, &sndPan2);
                        stage->seId = fn_1_C18(0x8E0);
                        fn_1_CC8(stage->seId, (s32)sndVol2);
                        fn_1_C98(stage->seId, (s32)sndPan2);
                    }
                }
            }
            else {
                Hu3DModelPosSet(cell->mdl, 0.0f, 0.0f, 0.0f);
                cell->state = 0x64;
            }
            if (cell->timer != 0) {
                cell->timer--;
            }
            if (stage->list.count <= 1) {
                cell->state = 0x64;
            }
        }
        else if (cell->state == 0x66) {
            fn_1_6540(stage, cell);
            stage->unk30D0 = 1;
        }
        memset(&cell->nodeGroup, 0, sizeof(M565Node));
        cell->mark = 0;
    }
    for (node = stage->fallList.head; node != 0; node = next) {
        cell = node->data;
        next = node->next;
        if (cell->unk28 < 200.0f) {
            f30 = 0.1f + 0.2f * cell->unk28;
        }
        else {
            f30 = 0.0f;
        }
        cell->unk28 += f30;
        cell->unk24 -= cell->unk28;
        if (cell->unk24 <= -10000.0f) {
            cell->unk24 = -10000.0f;
            fn_1_E4(&stage->fallList, &cell->nodeFall);
        }
        Hu3DModelPosSet(cell->mdl2, 0.0f, cell->unk24, 0.0f);
    }
    if (stage->changed != 0 && work->unk3870 != 0) {
        stage->groupCnt = stage->groupMax = 0;
        memset(stage->group, 0, sizeof(stage->group));
        for (node = stage->list.head; node != 0; node = node->next) {
            cell = node->data;
            if (cell->mark == 0) {
                group = &stage->group[stage->groupCnt];
                fn_1_5700(stage, cell, group);
                if (stage->groupMax < group->count) {
                    stage->groupMax = group->count;
                }
                stage->groupCnt++;
            }
        }
        for (i = 0; i < stage->groupCnt; i++) {
            group = &stage->group[i];
            if (group->count < 10 && group->count < stage->groupMax && stage->list.count > 9 && frand() % 100 < (u32)(100 - group->count * 10)) {
                for (node = group->head; node != 0; node = node->next) {
                    cell = node->data;
                    if (cell->state == 0x64) {
                        cell->state = 0x65;
                        cell->timer = 60;
                    }
                    else if (cell->state == 0x65) {
                        if (cell->timer > 60) {
                            cell->timer = 60;
                        }
                    }
                }
            }
        }
        fn_1_5998(stage);
    }
    if (stage->pick[0] == 0) {
        if (work->timer < 0x960 && work->timer > 0x4B0 && frand() % 10000 < 0x7D0) {
            fn_1_5284(stage, &stage->pick[0]);
            if (stage->pick[0] != 0) {
                tries = 0;
                for (;;) {
                    stage->pick[1] = NULL;
                    fn_1_5284(stage, &stage->pick[1]);
                    if (stage->pick[0] != 0 && stage->pick[1] != 0) {
                        if ((stage->pick[0]->col - stage->pick[1]->col) >= 0) {
                            colDiff = stage->pick[0]->col - stage->pick[1]->col;
                        }
                        else {
                            colDiff = -(stage->pick[0]->col - stage->pick[1]->col);
                        }
                        if (colDiff > 3) {
                            if ((stage->pick[0]->row - stage->pick[1]->row) >= 0) {
                                rowDiff = stage->pick[0]->row - stage->pick[1]->row;
                            }
                            else {
                                rowDiff = -(stage->pick[0]->row - stage->pick[1]->row);
                            }
                            if (rowDiff > 4) {
                                break;
                            }
                        }
                    }
                    if (tries++ > 20) {
                        stage->pick[1] = NULL;
                        break;
                    }
                }
            }
        }
        else {
            fn_1_5284(stage, &stage->pick[0]);
        }
    }
    fn_1_7624(stage);
    if (stage->seTimer != 0) {
        stage->seTimer--;
    }
    stage->changed = 0;
}

void fn_1_5284(M565Stage *stage, M565Cell **out)
{
    M565Game *game = stage->game;
    M565Puku *puku = &game->puku;
    s16 col;
    M565Cell *cell;
    s16 rnd;
    s32 edge;
    s32 flag;
    s16 tries;
    s16 retry;
    M565Work *work = game->work;
    s16 row;
    s32 fixed;
    float chance;

    if (*out != 0) {
        return;
    }
    flag = edge = fixed = 0;
    if (work->timer > 0xBB8) {
        flag = frand() % 10000 < 0x2328;
        edge = 0;
    }
    else if (work->timer > 0xA8C) {
        flag = frand() % 10000 < 0x1F40;
        edge = 0;
    }
    else if (work->timer > 0x960) {
        flag = frand() % 10000 < 0x1770;
        edge = 0;
    }
    else if (work->timer > 0x708) {
        flag = frand() % 10000 < 0x7D0;
        edge = 0;
    }
    else if (work->timer > 0x258) {
        flag = 0;
        edge = 0;
    }
    else {
        flag = frand() % 10000 < 0x2328;
        edge = 1;
    }
    if (puku->unk1D6 == 8) {
        flag = edge = 0;
        fixed = 1;
    }
    else if (puku->unk1D6 == 10) {
        flag = edge = 0;
        fixed = 1;
    }
    else if (puku->unk1D6 == 12) {
        flag = edge = 0;
        fixed = 1;
    }
    if (stage->list.count <= 9) {
        flag = edge = 1;
    }
    tries = 0;
    while (*out == 0) {
        if (fixed != 0) {
            retry = 0;
            while (1) {
                col = frand() % 10;
                row = frand() % 10;
                cell = &stage->cell[row][col];
                if (cell->state == 0x64 || cell->state == 0x65) {
                    break;
                }
                if (retry++ > 20) {
                    break;
                }
            }
        }
        else {
            if (edge != 0) {
                col = (frand() & 1) ? (frand() & 1) : 9 - (frand() & 1);
                row = (frand() & 1) ? (frand() & 1) : 9 - (frand() & 1);
            }
            else {
                col = frand() % 10;
                row = frand() % 10;
            }
            cell = &stage->cell[row][col];
        }
        if (flag != 0) {
            if (cell->state <= 1) {
                *out = cell;
                return;
            }
        }
        else if (edge != 0 || (edge == 0 && cell->state != 0)) {
            rnd = (u16)frand() ^ (u16)frand();
            chance = 100.0f * ((float)rnd / 65535.0f);
            switch (cell->flag) {
                case 1:
                    if (chance < 6.4941406f) {
                        *out = cell;
                    }
                    break;
                default:
                    if (chance < 1.5f) {
                        *out = cell;
                    }
                    break;
            }
        }
        if (tries++ > 20) {
            break;
        }
    }
}

void fn_1_5700(M565Stage *stage, M565Cell *cell, M565List *group)
{
    if (cell->mark == 0) {
        fn_1_A0(group, &cell->nodeGroup, cell);
        cell->mark = 1;
        fn_1_57E4(stage, cell, cell->col, cell->row - 1, group);
        fn_1_57E4(stage, cell, cell->col, cell->row + 1, group);
        fn_1_57E4(stage, cell, cell->col - 1, cell->row, group);
        fn_1_57E4(stage, cell, cell->col + 1, cell->row, group);
    }
}

#pragma dont_inline on
void fn_1_57E4(M565Stage *stage, M565Cell *from, s16 col, s16 row, M565List *group)
{
    M565Cell *cell;

    if (col >= 0 && col < 10 && row >= 0 && row < 10
        && ((cell = &stage->cell[row][col])->state == 0x64 || cell->state == 0x65)
        && cell->mark == 0
        && (from->row != 8 || from->col != 4 || row != 8 || col != 5)
        && (from->row != 8 || from->col != 5 || row != 8 || col != 4)
        && cell->mark == 0) {
        fn_1_A0(group, &cell->nodeGroup, cell);
        cell->mark = 1;
        fn_1_57E4(stage, cell, cell->col, cell->row - 1, group);
        fn_1_57E4(stage, cell, cell->col, cell->row + 1, group);
        fn_1_57E4(stage, cell, cell->col - 1, cell->row, group);
        fn_1_57E4(stage, cell, cell->col + 1, cell->row, group);
    }
}

#pragma dont_inline reset

#define M565_NEAR(c, r)                                                                      \
    if ((c) >= 0 && (c) < 10 && (r) >= 0 && (r) < 10                                         \
        && ((near = &stage->cell[r][c])->state == 0x64 || near->state == 0x65)) {          \
        near->nearCnt++;                                                                     \
    }

void fn_1_5998(M565Stage *stage)
{
    M565Cell *near;
    s16 col;
    s16 row;
    M565Cell *cell;

    for (row = 0; row < 10; row++) {
        for (col = 0; col < 10; col++) {
            cell = &stage->cell[row][col];
            cell->nearCnt = 0;
            if (cell->state == 0x64 || cell->state == 0x65) {
                M565_NEAR(col, row)
                M565_NEAR(col - 1, row)
                M565_NEAR(col + 1, row)
                M565_NEAR(col - 1, row - 1)
                M565_NEAR(col + 1, row - 1)
                M565_NEAR(col - 1, row + 1)
                M565_NEAR(col + 1, row + 1)
                M565_NEAR(col, row - 1)
                M565_NEAR(col, row + 1)
            }
        }
    }
}

void fn_1_5EB0(M565Stage *stage, Vec *pos, volatile s32 type, M565Cell **out)
{
    if (type == 0) {
        fn_1_5F24(stage, pos, out);
    }
    else {
        fn_1_6140(stage, pos, out);
    }
}

void fn_1_5F24(M565Stage *stage, Vec *pos, M565Cell **out)
{
    M565Cell *cell;
    Vec diff;
    M565Node *node;
    Vec effPos;
    float vol;
    M565Cell *found;
    float pan;
    s16 j;
    float best;
    s16 i;
    float dist;
    s32 hit;
    s32 se;

    found = 0;
    best = 50000.0f;
    node = stage->list0.head;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            cell = &stage->cell[i][j];
            PSVECSubtract(pos, &cell->pos, &diff);
            diff.y = 0.0f;
            dist = PSVECMag(&diff);
            if (dist < 200.0f && dist < best) {
                best = dist;
                found = cell;
            }
        }
    }
    hit = 0;
    if (out != 0) {
        out[0] = found;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
    }
    else if (found != 0) {
        if (found->state == 0x64 || found->state == 0x65) {
            fn_1_677C(stage, found);
            hit = 1;
        }
        else if (found->state == 0x66) {
            if (pos->y < found->unk24) {
                effPos.x = found->pos.x;
                effPos.y = pos->y;
                effPos.z = found->pos.z;
                fn_1_7578(stage, &effPos);
                fn_1_66D4(stage, found);
                hit = 1;
            }
        }
        if (hit != 0 && MgSeqModeGet() == 5) {
            fn_1_A10(&found->pos, &vol, &pan);
            se = fn_1_C18(0x8DA);
            fn_1_CC8(se, (s32)vol);
            fn_1_C98(se, (s32)pan);
        }
    }
}

void fn_1_6140(M565Stage *stage, Vec *pos, M565Cell **out)
{
    s32 k;
    float vol;
    s16 j;
    float best[4];
    M565Cell *found[4];
    s16 i;
    M565Cell *cell;
    float dist;
    Vec diff;
    Vec effPos;
    float pan;
    s32 idx;
    s16 sndCnt;
    s32 hit;
    s32 se;

    found[0] = found[1] = found[2] = found[3] = 0;
    best[0] = best[1] = best[2] = best[3] = 50000.0f;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            cell = &stage->cell[i][j];
            PSVECSubtract(pos, &cell->pos, &diff);
            diff.y = 0.0f;
            dist = PSVECMag(&diff);
            for (k = 0; k < 4; k++) {
                idx = (k + lbl_1_bss_7818) % 4;
                if (dist < 200.0f && dist < best[idx]) {
                    best[idx] = dist;
                    found[idx] = cell;
                    lbl_1_bss_7818 = lbl_1_bss_7818 + 1;
                    break;
                }
            }
        }
    }
    sndCnt = 0;
    hit = 0;
    if (out != 0) {
        out[0] = found[0];
        out[1] = found[1];
        out[2] = found[2];
        out[3] = found[3];
    }
    else {
        for (k = 0; k < 4; k++) {
            if (found[k] != 0) {
                if (found[k]->state == 0x64 || found[k]->state == 0x65) {
                    fn_1_677C(stage, found[k]);
                    hit = 1;
                }
                else if (found[k]->state == 0x66) {
                    if (pos->y < found[k]->unk24) {
                        effPos.x = found[k]->pos.x;
                        effPos.y = pos->y;
                        effPos.z = found[k]->pos.z;
                        fn_1_7578(stage, &effPos);
                        fn_1_66D4(stage, found[k]);
                        hit = 1;
                    }
                }
                if (hit != 0 && MgSeqModeGet() == 5 && sndCnt == 0) {
                    fn_1_A10(&found[k]->pos, &vol, &pan);
                    se = fn_1_C18(0x8DA);
                    fn_1_CC8(se, (s32)vol);
                    fn_1_C98(se, (s32)pan);
                    sndCnt++;
                }
            }
        }
    }
}

void fn_1_6474(M565Stage *stage, M565Cell *cell)
{
    Hu3DModelPosSet(cell->mdl, 0.0f, 0.0f, 0.0f);
    cell->unk24 = 0.0f;
    cell->unk28 = 0.1f * ((float)(frand() % 10000) / 10000.0f);
    cell->state = 0x66;
}

void fn_1_6540(M565Stage *volatile stage, M565Cell *cell)
{
    float f31;
    float f30;
    float f29;

    if ((lbl_1_bss_0->frame / 3) & 1) {
        f31 = 1.0f;
    }
    else {
        f31 = -1.0f;
    }
    f29 = 3.0f * f31;
    if (cell->unk28 < 100.0f) {
        f30 = 0.4f + 0.02f * cell->unk28;
    }
    else {
        f30 = 0.0f;
    }
    cell->unk28 += f30;
    cell->unk24 -= cell->unk28;
    Hu3DModelPosSet(cell->mdl, 0.0f, cell->unk24 + f29, 0.0f);
    Hu3DModelPosSet(cell->mdl2, 0.0f, cell->unk24, 0.0f);
    if (cell->unk24 <= -10000.0f) {
        fn_1_66D4(stage, cell);
    }
}

void fn_1_66D4(M565Stage *volatile stage, M565Cell *cell)
{
    Hu3DModelAttrSet(cell->mdl, 1);
    Hu3DModelPosSet(cell->mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(cell->mdl2, 0.0f, -10000.0f, 0.0f);
    fn_1_E4(&stage->list, &cell->node);
    cell->state = 1;
}

void fn_1_677C(M565Stage *stage, M565Cell *cell)
{
    Vec pos;
    float f31;

    if (stage->list.count > 1) {
        if (stage->seId >= 0) {
            fn_1_C40(stage->seId);
            stage->seId = -1;
        }
        Hu3DModelAttrSet(cell->mdl, 1);
        cell->state = 1;
        cell->unk24 = -50.0f;
        if (cell->unk28 < 5.0f) {
            f31 = 5.0f;
        }
        else {
            f31 = cell->unk28;
        }
        cell->unk28 = f31;
        fn_1_A0(&stage->fallList, &cell->nodeFall, cell);
        fn_1_E4(&stage->list, &cell->node);
        pos = cell->pos;
        pos.y = 0.0f;
        fn_1_7578(stage, &pos);
        fn_1_68A0(stage, cell);
        stage->changed = 1;
    }
}

void fn_1_7578(M565Stage *volatile stage, Vec *pos)
{
    s32 i;
    M565StageFx *fx;

    for (i = 0; i < 10; i++) {
        fx = &stage->fx[i];
        if (fx->active == 0) {
            Hu3DModelPosSet(fx->mdl, pos->x, pos->y, pos->z);
            Hu3DMotionTimeSet(fx->mdl, 0.0f);
            Hu3DModelAttrReset(fx->mdl, 1);
            fx->active = 1;
            return;
        }
    }
}

void fn_1_7624(M565Stage *volatile stage)
{
    s32 i;
    M565StageFx *fx;
    float maxTime;

    for (i = 0; i < 10; i++) {
        fx = &stage->fx[i];
        if (fx->active != 0) {
            maxTime = Hu3DMotionMaxTimeGet(fx->mdl);
            if (Hu3DMotionTimeGet(fx->mdl) >= maxTime) {
                Hu3DModelAttrSet(fx->mdl, 1);
                fx->active = 0;
            }
        }
    }
}

void fn_1_76C0(M565Cell *cell)
{
    HSFDATA *hsf = Hu3DData[cell->mdl2].hsf;
    HSFBUFFER *vtx = hsf->vertex;
    Vec *data = vtx->data;
    s32 cnt = 0;
    s32 i;
    Vec sum;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec *zp = &zero;

    sum = *zp;
    for (i = 0; i < vtx->count; i++) {
        if (data[i].y > -20.0f) {
            sum.x += data[i].x;
            sum.y += data[i].y;
            sum.z += data[i].z;
            cnt++;
        }
    }
    cell->pos.x = sum.x / cnt;
    cell->pos.y = sum.y / cnt;
    cell->pos.z = sum.z / cnt;
    cell->pos.x += lbl_1_data_58[cell->row][cell->col].offX;
    cell->pos.z += lbl_1_data_58[cell->row][cell->col].offZ;
}

// start the warning timer of a solid cell (random 60..600 frames)
#define M565_WARN(c)                                       \
    do {                                                   \
        (c)->state = 0x65;                                 \
        (c)->timer = 60.0f + 540.0f * ((rand8() % 256) / 255.0f);  \
    } while (0)

// NONMATCHING: register allocation only
void fn_1_68A0(M565Stage *stage, M565Cell *cell)
{
    s16 col = cell->col;
    s16 row = cell->row;
    M565Cell *c;
    s32 r;

    if (col >= 0 && col < 10 && row - 2 >= 0 && row - 2 < 10 && stage->cell[row - 2][col].state == 1) {
        c = &stage->cell[row - 1][col];
        if (c->state == 0x64) {
            M565_WARN(c);
        }
        return;
    }
    if (col + 2 >= 0 && col + 2 < 10 && row >= 0 && row < 10 && stage->cell[row][col + 2].state == 1) {
        c = &stage->cell[row][col + 1];
        if (c->state == 0x64) {
            M565_WARN(c);
        }
        return;
    }
    if (col >= 0 && col < 10 && row + 2 >= 0 && row + 2 < 10 && stage->cell[row + 2][col].state == 1) {
        c = &stage->cell[row + 1][col];
        if (c->state == 0x64) {
            M565_WARN(c);
        }
        return;
    }
    if (col - 2 >= 0 && col - 2 < 10 && row >= 0 && row < 10 && stage->cell[row][col - 2].state == 1) {
        c = &stage->cell[row][col - 1];
        if (c->state == 0x64) {
            M565_WARN(c);
        }
        return;
    }
    if (col + 1 >= 0 && col + 1 < 10 && row - 1 >= 0 && row - 1 < 10 && stage->cell[row - 1][col + 1].state == 1) {
        r = rand8() % 100;
        if (r < 30 || r >= 60) {
            c = &stage->cell[row - 1][col];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
            else {
                r = 60;
            }
        }
        if (r >= 30) {
            c = &stage->cell[row][col + 1];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
        }
        return;
    }
    if (col + 1 >= 0 && col + 1 < 10 && row + 1 >= 0 && row + 1 < 10 && stage->cell[row + 1][col + 1].state == 1) {
        r = rand8() % 100;
        if (r < 30 || r >= 60) {
            c = &stage->cell[row][col + 1];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
            else {
                r = 60;
            }
        }
        if (r >= 30) {
            c = &stage->cell[row + 1][col];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
        }
        return;
    }
    if (col - 1 >= 0 && col - 1 < 10 && row + 1 >= 0 && row + 1 < 10 && stage->cell[row + 1][col - 1].state == 1) {
        r = rand8() % 100;
        if (r < 30 || r >= 60) {
            c = &stage->cell[row + 1][col];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
            else {
                r = 60;
            }
        }
        if (r >= 30) {
            c = &stage->cell[row][col - 1];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
        }
        return;
    }
    if (col - 1 >= 0 && col - 1 < 10 && row >= 0 && row < 10 && stage->cell[row][col - 1].state == 1) {
        r = rand8() % 100;
        if (r < 30 || r >= 60) {
            c = &stage->cell[row][col - 1];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
            else {
                r = 60;
            }
        }
        if (r >= 30) {
            c = &stage->cell[row - 1][col];
            if (c->state == 0x64) {
                M565_WARN(c);
            }
        }
    }
}

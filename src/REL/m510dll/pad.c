#include "dolphin.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "string.h"

#include "REL/m510dll.h"

void fn_1_8184(M510Input *input, s32 slot, M510PlayerModel *model);
void fn_1_81F4(M510Input *input);
void fn_1_8234(M510Input *input);
void fn_1_8420(M510Com *com, M510Input *input);
void fn_1_8778(M510Com *com);
void fn_1_87A8(M510Com *com);

static s16 lbl_1_data_3C8[4] = { 0xF, 0x2B, 0x12, 0xA };

void fn_1_8184(M510Input *input, s32 slot, M510PlayerModel *model)
{
    memset(input, 0, 0x84);
    input->model = model;
    input->padNo = GwPlayerConf[slot].padNo;
    fn_1_8420(&input->com, input);
}

void fn_1_81F4(M510Input *input)
{
    fn_1_8778(&input->com);
    memset(input, 0, 0x84);
}

void fn_1_8234(M510Input *input)
{
    if (input->com.type != 0) {
        fn_1_87A8(&input->com);
        return;
    }
    input->btn = HuPadBtn[input->padNo];
    input->btnDown = HuPadBtnDown[input->padNo];
    input->btnRep = HuPadBtnRep[input->padNo];
    input->stkX = HuPadStkX[input->padNo];
    input->stkX = ((input->stkX >= 0) ? input->stkX : -input->stkX) < 0xA ? 0 : input->stkX;
    input->stkY = HuPadStkY[input->padNo];
    input->stkY = ((input->stkY >= 0) ? input->stkY : -input->stkY) < 0xA ? 0 : input->stkY;
    input->subX = HuPadSubStkX[input->padNo];
    input->subY = HuPadSubStkY[input->padNo];
    input->trigL = HuPadTrigL[input->padNo];
    input->trigR = HuPadTrigR[input->padNo];
    input->dstk = HuPadDStk[input->padNo];
    input->dstkRep = HuPadDStkRep[input->padNo];
}

void fn_1_8420(M510Com *com, M510Input *input)
{
    M510Input *in;
    M510PlayerModel *model;
    s32 i;
    s16 t;
    s16 swings;
    s16 r;
    s16 a;
    s16 b;
    s32 lvlA;
    s32 lvlB;
    s32 lvlC;

    in = input;
    model = in->model;
    memset(com, 0, 0x68);
    com->input = input;
    com->type = GwPlayerConf[model->slot].type;
    if (GwPlayerConf[model->slot].dif == 3) {
        lvlA = 0;
    } else {
        if (GwPlayerConf[model->slot].dif == 2) {
            lvlB = 1;
        } else {
            if (GwPlayerConf[model->slot].dif == 1) {
                lvlC = 2;
            } else {
                lvlC = 3;
            }
            lvlB = lvlC;
        }
        lvlA = lvlB;
    }
    com->level = lvlA;
    swings = 0;
    switch (com->level) {
        case 0:
            swings = (frand() % 6) + 0x12;
            break;
        case 1:
            swings = (frand() & 3) + 0xE;
            break;
        case 2:
            swings = (frand() % 5) + 9;
            break;
        default:
            swings = (frand() % 5) + 4;
            break;
    }
    for (i = 0; i < 0x1E; i++) {
        if (i < swings) {
            com->plan[i] = 1;
        } else {
            r = frand() % 10000;
            com->plan[i] = 0;
            switch (com->level) {
                case 0:
                    if (r < 0x5DC) {
                        com->plan[i] = 2;
                    }
                    break;
                case 1:
                    if (r < 0xBB8) {
                        com->plan[i] = 2;
                    }
                    break;
                case 2:
                    if (r < 0xFA0) {
                        com->plan[i] = 2;
                    }
                    break;
                default:
                    if (r < 0x1388) {
                        com->plan[i] = 2;
                    }
                    break;
            }
        }
    }
    for (i = 0; i < 0x78; i++) {
        a = i % 30;
        b = frand() % 30;
        t = com->plan[a];
        com->plan[a] = com->plan[b];
        com->plan[b] = t;
    }
    com->unkC = 0;
}

void fn_1_8778(M510Com *com)
{
    memset(com, 0, 0x68);
}

// NONMATCHING: register allocation / stack layout only
void fn_1_87A8(M510Com *com)
{
    M510Input *input;
    M510PlayerModel *model;
    M510Player *player;
    M510Game *game;
    M510Pitch *pitch;
    s16 idx;

    input = com->input;
    model = input->model;
    player = model->player;
    pitch = &player->pitch;
    game = player->game;
    idx = 0x1E - game->remain;
    input->btnDown = 0;
    switch (com->state) {
        case 0:
            if (pitch->state == 3) {
                com->timer = lbl_1_data_3C8[pitch->type];
                com->timer = (frand() % 3) + com->timer - 1;
                if (com->plan[idx] == 0) {
                    com->timer = 0;
                    com->state = 2;
                    return;
                }
                if (com->plan[idx] == 2) {
                    if (pitch->type == 1) {
                        com->timer = com->timer - ((frand() % 7) + 7);
                    } else {
                        com->timer = (frand() % 7) + com->timer + 7;
                    }
                    com->state = 1;
                    return;
                }
                com->state = 1;
                return;
            }
            return;
        case 1:
            if (com->timer-- <= 0) {
                model->input.btnDown |= 0x100;
                com->timer = 0;
                com->state = 2;
                return;
            }
            break;
        case 2:
            if (pitch->state == 5) {
                com->timer = 0;
                com->state = 0;
            }
            break;
    }
}

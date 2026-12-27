#include "REL/m502dll.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "game/frand.h"
#include "string.h"

void fn_1_6E1C(Vec *pos, s16 *layer, s16 *row, s16 *col);
void fn_1_57B4(M502Ai *ai, s32 idx, M502Input *input);
void fn_1_5818(M502Ai *ai);
void fn_1_5848(M502Ai *ai);
extern int rand8(void);

void fn_1_58E0(M502Ai *ai)
{
    M502Field *field;
    s32 min;
    s32 dif;
    M502Input *input;
    s16 layer, row, col;
    s32 i;
    s32 numCand;
    M502Player *player;
    s32 r;

    input = ai->input;
    player = input->player;
    field = &player->slot->field;
    dif = GwPlayerConf[player->idx].dif;
    {
    s32 counts[3] = { 0, 0, 0 };
    s32 candidates[3];
    switch (ai->step) {
        case 0:
            if (ai->targetSet == 0) {
                fn_1_6250(ai, &layer, &row, &col);
                if (layer < 3) {
                    for (i = 0; i < 3; i++) {
                        if (field->cells[layer][i].state == 2) {
                            counts[i]++;
                        }
                        if (field->cells[layer][i + 3].state == 2) {
                            counts[i]++;
                        }
                        if (field->cells[layer][i + 6].state == 2) {
                            counts[i]++;
                        }
                    }
                    min = 99999;
                    for (i = 0; i < 3; i++) {
                        if (min > counts[i]) {
                            min = counts[i];
                        }
                    }
                    numCand = 0;
                    for (i = 0; i < 3; i++) {
                        if (min == counts[i]) {
                            candidates[numCand] = i;
                            numCand++;
                        }
                    }
                    r = rand8() % 200;
                    ai->targetCol = 0;
                    if (numCand == 1) {
                        ai->targetCol = candidates[0];
                    } else if (numCand == 2) {
                        if (player->idx == 0) {
                            if (r <= 20) {
                                ai->targetCol = candidates[0];
                            } else {
                                ai->targetCol = candidates[1];
                            }
                        } else if (player->idx == 1) {
                            if (r <= 130) {
                                ai->targetCol = candidates[0];
                            } else {
                                ai->targetCol = candidates[1];
                            }
                        } else if (player->idx == 2) {
                            if (r <= 70) {
                                ai->targetCol = candidates[0];
                            } else {
                                ai->targetCol = candidates[1];
                            }
                        } else {
                            if (r <= 180) {
                                ai->targetCol = candidates[0];
                            } else {
                                ai->targetCol = candidates[1];
                            }
                        }
                    } else if (numCand == 3) {
                        if (player->idx == 0) {
                            if (r <= 66) {
                                ai->targetCol = candidates[0];
                            } else if (r <= 132) {
                                ai->targetCol = candidates[1];
                            } else {
                                ai->targetCol = candidates[2];
                            }
                        } else if (player->idx == 1) {
                            if (r <= 20) {
                                ai->targetCol = candidates[0];
                            } else if (r <= 40) {
                                ai->targetCol = candidates[1];
                            } else {
                                ai->targetCol = candidates[2];
                            }
                        } else if (player->idx == 2) {
                            if (r <= 20) {
                                ai->targetCol = candidates[0];
                            } else if (r <= 180) {
                                ai->targetCol = candidates[1];
                            } else {
                                ai->targetCol = candidates[2];
                            }
                        } else {
                            if (r <= 160) {
                                ai->targetCol = candidates[0];
                            } else if (r <= 180) {
                                ai->targetCol = candidates[1];
                            } else {
                                ai->targetCol = candidates[2];
                            }
                        }
                    }
                    r = rand8() % 100;
                    switch (dif) {
                        case 0:
                            if (r >= 10) {
                                ai->targetCol = r % 3;
                            }
                            break;
                        case 1:
                            if (r >= 40) {
                                ai->targetCol = r % 3;
                            }
                            break;
                        case 2:
                            if (r >= 100) {
                                ai->targetCol = r % 3;
                            }
                            break;
                        case 3:
                            if (r >= 100) {
                                ai->targetCol = r % 3;
                            }
                            break;
                    }
                    if (player->col < ai->targetCol) {
                        input->stkX = 1;
                    }
                    if (player->col > ai->targetCol) {
                        input->stkX = -1;
                    }
                    ai->targetSet = 1;
                } else {
                    break;
                }
            }
            ai->step++;
            break;
        case 1:
            if (player->col != ai->targetCol) {
                if (player->col < ai->targetCol) {
                    player->input.stkX = 1;
                }
                if (player->col > ai->targetCol) {
                    player->input.stkX = -1;
                }
            }
            if (player->state2 == 0) {
                ai->step = 0;
                ai->kind++;
            }
            break;
    }
    }
}

void fn_1_5EB8(M502Ai *ai)
{
    M502Input *input;
    M502Player *player;
    s16 layer, row, col;
    M502Field *field;
    s32 dif;
    s32 r;

    input = ai->input;
    player = input->player;
    field = &player->slot->field;
    dif = GwPlayerConf[player->idx].dif;
    switch (ai->step) {
        case 0:
            r = (rand8() % 100) / 20;
            switch (dif) {
                case 0:
                    ai->wait = r + 15;
                    break;
                case 1:
                    ai->wait = r + 11;
                    break;
                case 2:
                    ai->wait = r + 8;
                    break;
                case 3:
                    ai->wait = r + 4;
                    break;
            }
            ai->step++;
            ai->timer = 0;
            break;
        case 1:
            if (++ai->timer >= ai->wait) {
                input->btnDown |= 0x100;
                input->btn |= 0x100;
                fn_1_6250(ai, &layer, &row, &col);
                ai->wait = 7;
                ai->step++;
                ai->timer = 0;
                if (layer < 3) {
                    if (row > 0) {
                        ai->targetSet = 0;
                    }
                    r = rand8() % 100;
                    switch (dif) {
                        case 0:
                            ai->wait = 7;
                            break;
                        case 1:
                            if (r < 50) {
                                ai->wait = 7;
                            } else {
                                ai->wait = 15;
                            }
                            break;
                        case 2:
                            if (field->cells[layer][col + row * 3].state == 2) {
                                if (r < 40) {
                                    ai->wait = 15;
                                } else {
                                    ai->wait = 7;
                                }
                            } else {
                                if (r < 40) {
                                    ai->wait = 15;
                                } else {
                                    ai->wait = 30;
                                }
                            }
                            break;
                        case 3:
                            if (field->cells[layer][col + row * 3].state == 2) {
                                if (r < 10) {
                                    ai->wait = 15;
                                } else {
                                    ai->wait = 7;
                                }
                            } else {
                                if (r < 10) {
                                    ai->wait = 15;
                                } else {
                                    ai->wait = 30;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 2:
            if (ai->wait != 7) {
                input->btn |= 0x100;
            }
            if (++ai->timer >= ai->wait) {
                input->btnDown |= 0x100;
                ai->step++;
                ai->timer = 0;
            }
            break;
        case 3:
            if (player->state2 == 0) {
                ai->step = 0;
                if (player->mode == 0) {
                    ai->kind = 0;
                }
            }
            break;
    }
}

void fn_1_6250(M502Ai *ai, s16 *layer, s16 *row, s16 *col)
{
    Vec pos;
    M502Input *input;
    M502Player *player;

    input = ai->input;
    player = input->player;
    pos.x = player->obj->trans.x;
    pos.y = player->obj->trans.y;
    pos.z = player->obj->trans.z;
    pos.y -= 150.0f;
    pos.x = 300.0f * (s16)(pos.x / 300.0f);
    pos.y = 300.0f * (s16)(pos.y / 300.0f);
    pos.z = 300.0f * (s16)(pos.z / 300.0f);
    fn_1_6E1C(&pos, layer, row, col);
}

void fn_1_6400(M502Input *input, s32 idx, M502Player *player)
{
    memset(input, 0, sizeof(M502Input));
    input->player = player;
    input->padNo = GwPlayerConf[idx].padNo;
    fn_1_57B4(&input->ai, idx, input);
}

void fn_1_6478(M502Input *input)
{
    fn_1_5818(&input->ai);
    memset(input, 0, sizeof(M502Input));
}

void fn_1_64B8(M502Input *input)
{
    s32 absX;
    s8 x;

    if (input->ai.enable != 0) {
        fn_1_5848(&input->ai);
        return;
    }
    input->btn = HuPadBtn[input->padNo];
    input->btnDown = HuPadBtnDown[input->padNo];
    input->btnRep = HuPadBtnRep[input->padNo];
    input->stkX = HuPadStkX[input->padNo];
    if (input->stkX >= 0) {
        absX = input->stkX;
    } else {
        absX = -input->stkX;
    }
    if (absX < 10) {
        x = 0;
    } else {
        x = input->stkX;
    }
    input->stkX = x;
    input->stkY = HuPadStkY[input->padNo];
    input->subStkX = HuPadSubStkX[input->padNo];
    input->subStkY = HuPadSubStkY[input->padNo];
    input->trigL = HuPadTrigL[input->padNo];
    input->trigR = HuPadTrigR[input->padNo];
    input->dStk = HuPadDStk[input->padNo];
    input->dStkRep = HuPadDStkRep[input->padNo];
}

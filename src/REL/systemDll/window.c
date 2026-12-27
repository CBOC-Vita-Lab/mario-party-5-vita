#include "REL/systemDll/work.h"
#include "humath.h"

// TODO(shared header): these belong in include/REL/systemDll.h
void MdDebugFontPrint(const char *str, ...);
void MdMathLerp(float *out, float a, float b, float t);
void MdMathOscillate(int type, float *in, float *out, float t);
HuVec2f *MdSpritePosGet(int grpNo, int memberNo);
HuVec2f *MdSpriteScaleGet(int grpNo, int memberNo);

void MdMessProc(void);
void MdMessCreate(MDMESS_WORK *mess);
void MdMessMain(MDMESS_WORK *mess);
void MdMessDlgMesSet(int type, u32 mesId);
void MdMessDlgInsertMesReset(void);
void MdMessDlgInsertMesAdd(u32 mesId, s16 insertNo);
void MdMessDlgWinCreateInsert(u32 mesId);
void MdMessDlgWinKill(void);
void MdMessWinMesSet(int winNo, u32 mesId);
void MdMessWinKill(int winNo);
void MdMessWinPosSet(int winNo, float posX, float posY);
void MdMessWinSpeedSet(int winNo, s16 speed);
void fn_1_28F74(int winNo);
void fn_1_28FAC(int winNo);
void MdMessDlgSprUpdate(MDMESS_WORK *mess);
void MdMessDebug(MDMESS_WORK *mess);
void MdMessKill(void);


void MdMessProc(void)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    int *ctrl = &sys->ctrl.sel;
    MdMessCreate(mess);
    while(sys->mode == -1) {
        HuPrcVSleep();
    }
    while(1) {
        mess = sys->mess;
        ctrl = &sys->ctrl.sel;
        if(sys->mode == 0) {
            MdMessMain(mess);
        } else if(sys->mode == 1 && *ctrl == 2) {
            MdMessDebug(mess);
        }
        HuPrcVSleep();
    }
}

void MdMessCreate(MDMESS_WORK *mess)
{
    MDMESS_WIN *win;
    MDMESS_SPR *spr;
    int i;
    mess->mode = 0;
    mess->debugSel = 0;
    mess->debugCol = 7;
    mess->winId = -1;
    mess->createF = TRUE;
    HuWinInit(0);
    win = &mess->win[0];
    for(i=0; i<MDMESS_WIN_MAX; i++, win++) {
        win->winId = -1;
        win->unk4 = 0;
        win->unk8 = 0;
        win->unkC = 0;
    }
    spr = &mess->spr;
    spr->mode = 0;
    spr->time = 0;
    spr->ofsTime = 0;
    spr->t = 0;
    spr->ofsT = 0;
}

void MdMessMain(MDMESS_WORK *mess)
{
    s16 stat;
    switch(mess->mode) {
        case 1:
            MdMessDlgWinCreateInsert(mess->mesId);
            mess->mode = 3;
            break;

        case 2:
            MdMessDlgWinCreateInsert(mess->mesId);
            mess->mode = 4;
            break;

        case 3:
            stat = HuWinStatGet(mess->winId);
            if(stat == 0) {
                mess->mode = 5;
            }
            break;

        case 4:
            stat = HuWinStatGet(mess->winId);
            if(stat == 0) {
                mess->mode = 6;
            }
            break;

        case 6:
            mess->choice = HuWinChoiceGet(mess->winId, -1);
            mess->mode = 5;
            break;

        case 7:
            MdMessDlgWinKill();
            mess->mode = 0;
            break;
    }
}

void MdMessDlgMesSet(int type, u32 mesId)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_SPR *spr = &mess->spr;
    s16 stat;
    switch(type) {
        case 0:
            MdMessDlgWinKill();
            mess->mode = 0;
            break;

        case 1:
        case 3:
            if(mess->winId == -1) {
                if(type == 1) {
                    mess->insertF = 0;
                } else {
                    mess->insertF = 1;
                }
                mess->mesId = mesId;
                mess->mode = 1;
            }
            break;

        case 2:
        case 4:
            if(mess->winId == -1) {
                if(type == 2) {
                    mess->insertF = 0;
                } else {
                    mess->insertF = 1;
                }
                mess->mesId = mesId;
                mess->mode = 2;
            }
            break;

        case 5:
            switch(mess->mode) {
                case 0:
                case 5:
                    break;

                case 1:
                    MdMessDlgWinCreateInsert(mess->mesId);
                    mess->mode = 3;
                    break;

                case 2:
                    MdMessDlgWinCreateInsert(mess->mesId);
                    mess->mode = 4;
                    break;

                case 3:
                    stat = HuWinStatGet(mess->winId);
                    if(stat == 0) {
                        mess->mode = 5;
                    }
                    break;

                case 4:
                    stat = HuWinStatGet(mess->winId);
                    if(stat == 0) {
                        mess->mode = 6;
                    }
                    break;

                case 6:
                    mess->choice = HuWinChoiceGet(mess->winId, -1);
                    mess->mode = 5;
                    break;

                case 7:
                    MdMessDlgWinKill();
                    mess->mode = 0;
                    break;
            }
            break;

        case 6:
        case 7:
        case 8:
        case 9:
            if(type == 6) {
                spr->mode = 1;
            } else if(type == 7) {
                spr->mode = 2;
            } else if(type == 8) {
                spr->mode = 3;
            } else if(type == 9) {
                spr->mode = 4;
            }
            break;
    }
}

void MdMessDlgInsertMesReset(void)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_INSERT *ins = &mess->insert;
    ins->num = 0;
}

void MdMessDlgInsertMesAdd(u32 mesId, s16 insertNo)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_INSERT *ins = &mess->insert;
    ins->mes[ins->num] = mesId;
    ins->no[ins->num] = insertNo;
    if(ins->num < MDMESS_INSERT_MAX) {
        ins->num++;
    }
}

void MdMessDlgWinCreateInsert(u32 mesId)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_INSERT *ins = &mess->insert;
    HuVec2f size;
    int i;
    if(mess->winId == -1) {
        if(mess->insertF == 1) {
            for(i=0; i<ins->num; i++) {
                HuWinInsertMesSizeGet(ins->mes[i], ins->no[i]);
            }
        }
        HuWinMesMaxSizeGet(1, &size, mesId);
        if(size.x >= 472) {
            size.x = 472;
        }
        mess->winId = HuWinCreate(-10000, 374, size.x, 64, 0);
        if(mess->insertF == 1) {
            for(i=0; i<ins->num; i++) {
                HuWinInsertMesSet(mess->winId, ins->mes[i], ins->no[i]);
            }
        }
        HuWinBGTPLvlSet(mess->winId, 0);
        HuWinDrawNoSet(mess->winId, 0);
        HuWinPriSet(mess->winId, 0);
        HuWinPriSet(mess->winId, 0);
        HuWinMesSet(mess->winId, mesId);
        HuWinDispOn(mess->winId);
    }
}

void MdMessDlgWinKill(void)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    if(mess->winId != -1) {
        HuWinHomeClear(mess->winId);
        HuWinDispOff(mess->winId);
        HuWinKill(mess->winId);
        mess->winId = -1;
    }
}

void MdMessWinMesSet(int winNo, u32 mesId)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_WIN *win = &mess->win[winNo];
    HuVec2f size;
    if(win->winId == -1) {
        HuWinMesMaxSizeGet(1, &size, mesId);
        if(size.x >= 472) {
            size.x = 472;
        }
        win->winId = HuWinCreate(0, 0, size.x, 32, 0);
        HuWinBGTPLvlSet(win->winId, 0);
        HuWinDrawNoSet(win->winId, 0);
        HuWinPriSet(win->winId, 0);
        HuWinPriSet(win->winId, 0);
        HuWinMesSet(win->winId, mesId);
        HuWinDispOn(win->winId);
    }
}

void MdMessWinKill(int winNo)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != -1) {
        HuWinHomeClear(win->winId);
        HuWinDispOff(win->winId);
        HuWinKill(win->winId);
        win->winId = -1;
    }
}

void MdMessWinPosSet(int winNo, float posX, float posY)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_WIN *win = &mess->win[winNo];
    HuWinPosSet(win->winId, posX, posY);
}

void MdMessWinSpeedSet(int winNo, s16 speed)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_WIN *win = &mess->win[winNo];
    HuWinMesSpeedSet(win->winId, speed);
}

void fn_1_28F74(int winNo)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_WIN *win = &mess->win[winNo];
}

void fn_1_28FAC(int winNo)
{
    SYS *sys = &sysWork;
    MDMESS_WORK *mess = sys->mess;
    MDMESS_WIN *win = &mess->win[winNo];
}

void MdMessDlgSprUpdate(MDMESS_WORK *mess)
{
    SYS *sys = &sysWork;
    MDMESS_SPR *spr = &mess->spr;
    MDSPRITE_WORK *sprite = sys->sprite;
    s16 grpId = sprite->grpId[0];
    HuVec2f *pos1 = MdSpritePosGet(0, 1);
    HuVec2f *pos2 = MdSpritePosGet(0, 2);
    HuVec2f *pos0 = MdSpritePosGet(0, 0);
    HuVec2f *scale1 = MdSpriteScaleGet(0, 1);
    HuVec2f *scale2 = MdSpriteScaleGet(0, 2);
    HuVec2f *scale0 = MdSpriteScaleGet(0, 0);
    switch(spr->mode) {
        case 0:
        case 9:
            break;

        case 1:
        case 2:
        case 3:
        case 4:
            MdMessDlgMesSet(0, -1);
            spr->step = 0;
            spr->time = 0;
            spr->ofsTime = 0;
            spr->t = 0;
            spr->ofsT = 0;
            spr->posY1 = pos1->y;
            spr->posY2 = pos2->y;
            spr->scaleY0 = scale0->y;
            if(spr->mode == 1) {
                spr->mode = 5;
            } else if(spr->mode == 2) {
                spr->mode = 6;
            } else if(spr->mode == 3) {
                spr->mode = 7;
            } else if(spr->mode == 4) {
                spr->mode = 8;
            }
            break;

        case 5:
            MdMathOscillate(3, &spr->time, &spr->t, 30);
            MdMathLerp(&pos1->y, -28, -2, spr->t);
            MdMathLerp(&pos2->y, 32, 2, spr->t);
            MdMathLerp(&scale0->y, 8, 0, spr->t);
            if(spr->time >= 1) {
                spr->mode = 0;
            }
            break;

        case 6:
            MdMathOscillate(1, &spr->time, &spr->t, 15);
            MdMathLerp(&pos1->y, spr->posY1, -2, spr->t);
            MdMathLerp(&pos2->y, spr->posY2, 2, spr->t);
            MdMathLerp(&scale0->y, spr->scaleY0, 0, spr->t);
            if(spr->time >= 1) {
                spr->mode = 9;
            }
            break;

        case 7:
            MdMathOscillate(1, &spr->time, &spr->t, 15);
            MdMathLerp(&pos1->y, spr->posY1, -28, spr->t);
            MdMathLerp(&pos2->y, spr->posY2, 32, spr->t);
            MdMathLerp(&scale0->y, spr->scaleY0, 8, spr->t);
            if(spr->time >= 1) {
                spr->mode = 0;
            }
            break;

        case 8:
            if(spr->step == 0) {
                MdMathOscillate(1, &spr->time, &spr->t, 15);
                MdMathLerp(&pos1->y, spr->posY1, -2, spr->t);
                MdMathLerp(&pos2->y, spr->posY2, 2, spr->t);
                MdMathLerp(&scale0->y, spr->scaleY0, 0, spr->t);
                if(spr->time >= 1) {
                    spr->time = 0;
                    spr->step++;
                }
            } else if(spr->step == 1) {
                MdMathOscillate(3, &spr->time, &spr->t, 15);
                MdMathLerp(&pos1->y, -2, 0, spr->t);
                MdMathLerp(&pos2->y, 2, 0, spr->t);
                MdMathLerp(&scale1->x, 72, 0, spr->t);
                MdMathLerp(&scale2->x, 72, 0, spr->t);
                MdMathLerp(&scale0->x, 1, 0, spr->t);
                if(spr->time >= 1) {
                    spr->time = 0;
                    spr->step++;
                }
            } else if(spr->step == 2) {
                MdMathOscillate(1, &spr->time, &spr->t, 15);
                MdMathLerp(&pos1->y, -2, -28, spr->t);
                MdMathLerp(&pos2->y, 2, 32, spr->t);
                MdMathLerp(&scale0->y, 0, 8, spr->t);
                if(spr->time >= 1) {
                    spr->mode = 0;
                }
            }
            break;
    }
}

// NONMATCHING: the original keeps `stat` in a stack slot (sth r3, 8(r1)) and compares from r3 (extsh r0, r3); `volatile` reproduces the slot but reloads it (lha r0, 8(r1)), 1 instruction differs
void MdMessDebug(MDMESS_WORK *mess)
{
    volatile s16 stat;
    HuVec2f size;
    u32 mesTbl[4] = { 0x00440000, 0x00440001, 0x00440002, 0x00440003 };
    switch(mess->mode) {
        case 0:
            if(HuPadBtnDown[0] & PAD_TRIGGER_L) {
                if(--mess->debugSel == -1) {
                    mess->debugSel = 3;
                }
            }
            if(HuPadBtnDown[0] & PAD_TRIGGER_R) {
                mess->debugSel = ++mess->debugSel%4;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                HuWinMesMaxSizeGet(1, &size, mesTbl[mess->debugSel]);
                if(size.x >= 472) {
                    size.x = 472;
                }
                mess->winId = HuWinCreate(-10000, 374, size.x, 64, 0);
                HuWinBGTPLvlSet(mess->winId, 0);
                HuWinDrawNoSet(mess->winId, 0);
                HuWinPriSet(mess->winId, 0);
                HuWinMesColSet(mess->winId, mess->debugCol);
                HuWinMesSet(mess->winId, mesTbl[mess->debugSel]);
                HuWinDispOn(mess->winId);
                mess->exWinId = HuWinExCreateFrame(440, 304, 128, 64, -1, 1);
                HuWinPriSet(mess->exWinId, 0);
                HuWinExOpen(mess->exWinId);
                mess->mode++;
            }
            break;

        case 1:
            HuWinMesColSet(mess->winId, mess->debugCol);
            if((stat = HuWinStatGet(mess->winId)) == 0) {
                HuWinHomeClear(mess->winId);
                HuWinDispOff(mess->winId);
                HuWinKill(mess->winId);
                HuWinExClose(mess->exWinId);
                HuWinExKill(mess->exWinId);
                mess->mode = 0;
            }
            break;
    }
    if(HuPadBtnDown[0] & PAD_BUTTON_UP) {
        mess->debugCol = ++mess->debugCol%10;
    }
    MdDebugFontPrint("mess(%d / %d)", mess->debugSel, mess->debugCol);
}

void MdMessKill(void)
{
    HuWinAllKill();
}

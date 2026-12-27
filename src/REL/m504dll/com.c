#include "REL/m504dll.h"

#include "string.h"

extern int rand8(void);

u16 fn_1_C3E0(M504Com *com);

void fn_1_BC54(M504Com *com);
void fn_1_BC84(M504Com *com);
s32 fn_1_BEF0(M504Com *com, M504Path *path);
s32 fn_1_C178(M504Com *com);
s32 fn_1_C1E8(M504Com *com);
M504Node *fn_1_C2CC(M504Com *com, M504Node *node);

void fn_1_BC54(M504Com *volatile com)
{
    memset(com, 0, sizeof(M504Com));
}

void fn_1_BC84(M504Com *com)
{
    M504Input *input;
    M504Char *chr;
    M504Slot *slot;
    M504Wanwan *wanwan;
    M504Node *node;
    M504Path *pathA;
    M504Path *pathB;

    input = com->input;
    chr = input->chr;
    slot = chr->slot;
    wanwan = &slot->wanwan;
    input->btnDown = 0;
    input->stkX = input->stkY = 0;
    node = com->node;
    if (node) {
        pathA = node->pathA;
        pathB = node->pathB;
        if (pathA->count == 0) {
            com->state = 6;
        } else if (pathA->count < 0) {
            com->state = 7;
        }
        switch (com->state) {
            case 0:
                if (fn_1_BEF0(com, pathA) != 0) {
                    com->state = 1;
                    com->pathIdx = 0;
                    com->wait = fn_1_C3E0(com);
                    return;
                }
                break;
            case 1:
                if (com->wait != 0) {
                    com->wait--;
                    return;
                }
                if (com->level == 0 || com->level == 1) {
                    if (wanwan->state == 5 || wanwan->state == 6) {
                        com->state = 2;
                        com->wait = 0;
                        return;
                    }
                } else if (wanwan->state == 6) {
                    com->state = 2;
                    com->wait = 0;
                    return;
                }
                break;
            case 2:
                if (fn_1_C178(com) != 0) {
                    com->state = 3;
                    return;
                }
                break;
            case 3:
                if (fn_1_C1E8(com) != 0) {
                    com->state = 4;
                    return;
                }
                break;
            case 4:
                if (fn_1_BEF0(com, pathB) != 0) {
                    com->state = 5;
                    com->pathIdx = 0;
                    com->wait = fn_1_C3E0(com);
                    return;
                }
                break;
            case 5:
                if (com->wait != 0) {
                    com->wait--;
                    return;
                }
                if (com->level == 0 || com->level == 1) {
                    if (wanwan->state == 5) {
                        com->state = 6;
                        com->wait = 0;
                        return;
                    }
                } else if (wanwan->state == 6) {
                    com->state = 6;
                    com->wait = 0;
                    return;
                }
                break;
            case 6:
                com->node = fn_1_C2CC(com, node);
                com->state = 0;
                break;
            case 7:
                break;
        }
    }
}

s32 fn_1_BEF0(M504Com *com, M504Path *path)
{
    M504Input *input;
    M504Char *chr;
    M504Slot *slot;
    s32 done;
    Vec delta;
    Vec dir;
    Vec *target;
    float dist;
    float ratio;

    input = com->input;
    chr = input->chr;
    slot = chr->slot;
    done = 0;
    {
        Vec init = { 0.0f, 0.0f, 0.0f };
        Vec *p = &init;
        dir = *p;
    }
    target = &path->pts[com->pathIdx];
    PSVECSubtract(target, &chr->pos, &delta);
    delta.y = 0.0f;
    dist = PSVECMag(&delta);
    ratio = dist / 15.0f;
    ratio = ratio > 1.0f ? 1.0f : (ratio < 0.2f ? 0.2f : ratio);
    if (dist < 15.0f) {
        chr->pos = *target;
        com->pathIdx++;
        if (com->pathIdx >= path->count) {
            done = 1;
        }
    } else {
        PSVECNormalize(&delta, &dir);
        dir.x *= ratio;
        dir.z *= ratio;
        com->dir.x = 0.8f * com->dir.x + 0.2f * dir.x;
        com->dir.z = 0.8f * com->dir.z + 0.2f * dir.z;
        input->stkX = 56.0f * com->dir.x;
        input->stkY = 56.0f * -com->dir.z;
    }
    return done;
}

s32 fn_1_C178(M504Com *com)
{
    M504Input *input;
    M504Char *chr;
    M504Slot *slot;
    M504Wanwan *wanwan;
    s32 ret;

    input = com->input;
    chr = input->chr;
    slot = chr->slot;
    wanwan = &slot->wanwan;
    ret = 0;
    if (wanwan->state == 5 || wanwan->state == 6) {
        input->btnDown |= 0x100;
    } else {
        ret = 1;
    }
    return ret;
}

s32 fn_1_C1E8(M504Com *com)
{
    M504Input *input;
    M504Char *chr;
    M504Slot *slot;
    M504Wanwan *wanwan;
    Vec delta;
    float dist;
    s32 ret;

    input = com->input;
    chr = input->chr;
    slot = chr->slot;
    wanwan = &slot->wanwan;
    ret = 0;
    PSVECSubtract(&chr->pos, &wanwan->pos, &delta);
    dist = PSVECMag(&delta);
    if (com->level == 0 || com->level == 1) {
        if (wanwan->state == 7) {
            ret = 1;
        }
    } else if ((wanwan->state == 3 && dist < 600.0f) || (wanwan->state == 4 && dist < 700.0f)) {
        ret = 1;
    }
    return ret;
}

M504Node *fn_1_C2CC(M504Com *com, M504Node *node)
{
    M504Slot *slot;
#ifdef TARGET_PC
    s32 cand[12]; /* Node12 in input.c has 12 successors: the 8-entry array smashes the stack (the host aborts with stack smashing detected; the console just clobbers its own frame) */
#else
    s32 cand[8];
#endif
    s32 num;
    M504Node *n;
    M504Input *input;
    M504Char *chr;
    s32 minUse;
    s32 count;
    s32 i;
    M504Node *picked;
    s32 idx;
    s32 sel;

    input = com->input;
    chr = input->chr;
    slot = chr->slot;
    picked = NULL;
    num = node->numNext;
    minUse = 9999;
    for (i = 0; i < num; i++) {
        n = node->next[i];
        if (n->useCount < minUse) {
            minUse = n->useCount;
        }
    }
    count = 0;
    for (i = 0; i < num; i++) {
        n = node->next[i];
        if (n->useCount == minUse) {
            cand[count] = i;
            count++;
        }
    }
    idx = rand8() % (count * 10) / 10;
    sel = cand[idx];
    picked = node->next[sel];
    picked->useCount++;
    return picked;
}

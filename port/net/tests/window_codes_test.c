/* The game's message window against text that nobody checked: control codes whose argument leaves its table (31 insert, 14 icon, 28 voice, 30 colour), more
 * than 16 choices on a page, a message that inserts itself.  window.c itself is compiled in here (UBSan: index checks); everything else is a stub.
 * And the two places such text passes before: mp5_text_clean and mp5_msg_encode.   port/net/tests/window_codes_test.sh */
#include "../../../src/game/window.c"
#include "../mp5_text_clean.h"
#include "../../config/mp5_msgfix.h"

HUSPRGRP HuSprGrpDataTbl[HUSPR_GRP_MAX + 1];
HUSPRITE HuSprDataTbl[HUSPR_MAX + 1];
GWPLAYERCONF GwPlayerConf[GW_PLAYER_MAX];
static ANIMDATA s_anim;
static int s_fx, s_spr, fails;
int HuAudFXPlay(int n) { s_fx++; return 0; }
HUSPRID HuSprCreate(ANIMDATA *a, s16 prio, s16 bank) { if (a != &s_anim) { printf("FAIL: icon outside the table\n"); fails++; } s_spr++; return 5; }
void HuSprGrpMemberSet(HUSPRGRPID g, s16 m, HUSPRID s) {}
void HuSprPosSet(HUSPRGRPID g, s16 m, float x, float y) {}
void HuSprGrpDrawNoSet(HUSPRGRPID g, s32 d) {}
void HuSprKill(HUSPRID s) {}
void HuSprGrpMemberKill(HUSPRGRPID g, s16 m) {}
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

static WINCHARENTRY s_chars[4096];
static HUWIN *setup(const unsigned char *text)
{
    HUWIN *w = &winData[0];
    int i;
    memset(w, 0, sizeof *w);
    for (i = 0; i < HUWIN_SPR_MAX; i++) w->sprId[i] = HUSPR_NONE;
    w->charEntry = s_chars; w->charEntryMax = 4096;
    w->mesRectW = 30000; w->mesRectH = 30000; w->winW = 100; w->winH = 100;
    w->mesSpeed = 0; w->mesTime = 0; w->tabW = 24;
    w->stat = HUWIN_STAT_DRAWMES;
    w->messData = (char *) text;
    fontWidthP = charWETbl; winTabSize = 24;
    iconAnim = cursorAnim = cardAnimA = cardAnimB = &s_anim;
    s_fx = s_spr = 0;
    return w;
}
static int draw(HUWIN *w) { int i; for (i = 0; i < 3000 && w->stat == HUWIN_STAT_DRAWMES; i++) { w->mesTime = 1000; HuWinDrawMes(0); } return w->stat == HUWIN_STAT_NONE; }
static int measure(const unsigned char *t) { HuVec2f s; static unsigned char big[4096]; HuWinMesMaxSizeGet(1, &s, (u32) t); return (int) s.x; }

int main(void)
{
    static unsigned char t[4096], out[64];
    HUWIN *w;
    int c, a, i, n;
    char nm[16];
    setvbuf(stdout, NULL, _IONBF, 0);
    /* every code with every argument, in the middle and at the very end of the text */
    static const unsigned char codes[] = { 31, 14, 28, 30 };
    for (c = 0; c < 4; c++) for (a = 0; a < 256; a++) {
        t[0] = 'A'; t[1] = codes[c]; t[2] = (unsigned char) a; t[3] = 'B'; t[4] = 0; t[5] = 31; t[6] = 200; t[7] = 0;
        w = setup(t); CHECK(draw(w)); CHECK(w->charEntryNum == (a ? 4 : 2)); CHECK(w->mesCol >= 0 && w->mesCol < HUWIN_MESCOL_MAX);
        CHECK(measure(t) >= 0); (void) GetMesMaxSizeSub2(w, t);
        if (codes[c] == 14) CHECK(s_spr == (a >= 1 && a <= 23));
        if (codes[c] == 28) CHECK(s_fx == (a >= 1 && a <= 21));
    }
    /* 60 choices on one page: 16 are kept */
    for (i = 0; i < 60; i++) { t[2 * i] = 15; t[2 * i + 1] = 'x'; } t[120] = 0;
    w = setup(t); CHECK(draw(w)); CHECK(w->choiceNum == HUWIN_CHOICE_MAX);
    for (i = 0; i < 5; i++) { t[2 * i] = 15; t[2 * i + 1] = 'x'; } t[10] = 0;     /* the most any message of the game has */
    w = setup(t); CHECK(draw(w)); CHECK(w->choiceNum == 5);
    /* a text that inserts itself, and one honest insert (the game's own use) */
    t[0] = 'a'; t[1] = 31; t[2] = 1; t[3] = 'b'; t[4] = 0;
    w = setup(t); w->messDataInsert[0] = (char *) t; CHECK(draw(w)); CHECK(w->messSp == 0);
    w = setup(t); w->messDataInsert[0] = "zz"; CHECK(draw(w)); CHECK(w->charEntryNum == 8);
    t[2] = 14;
    w = setup(t); w->messDataInsert[13] = "zz"; CHECK(draw(w)); CHECK(w->charEntryNum == 8);
    /* a name with control codes: nothing of them is left, whichever of the two checks it meets */
    n = (int) mp5_text_clean(nm, sizeof nm, "A\x1f\xc8\x0f" "B\n\xffz", 15);
    CHECK(n == 3 && !strcmp(nm, "ABz"));
    CHECK(mp5_text_clean(nm, sizeof nm, "0123456789abcdefXYZ", 19) == 15 && nm[15] == 0);
    memset(nm, 'q', sizeof nm); CHECK(mp5_text_clean(nm, sizeof nm, "ab\0\x1f", 4) == 2 && nm[3] == 0 && nm[15] == 0);
    CHECK(mp5_text_clean_str(nm, sizeof nm, NULL) == 0);
    n = mp5_msg_encode("A\x1f\x01 \x0f\xc3\xa9*z.", out, sizeof out);
    { static const unsigned char want[] = { 'A', 195, 195, 16, 195, 195, 195, 'z', 133, 0 }; CHECK(n == 9 && !memcmp(out, want, 10)); }
    for (i = 1; i < 256; i++) {
        char s[2] = { (char) i, 0 };
        n = mp5_msg_encode(s, out, sizeof out);
        CHECK(n <= 1); if (n) CHECK(out[0] == 16 || (out[0] >= 48 && out[0] != 255));
    }
    printf(fails ? "window_codes_test: %d FAILED\n" : "window_codes_test: all passed\n", fails);
    return fails != 0;
}

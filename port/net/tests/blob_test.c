/* Board data from another console (saveload.c SLBoardBlobValid): every field the game indexes a table with, one value too far, is refused; the values an honest
 * party has pass.  saveload.c itself is compiled in here.  port/net/tests/window_codes_test.sh */
#include "../../../src/game/saveload.c"
static int fails;
static GWSYSTEM S;
static GWPLAYER P[4];
static BOOL valid(void)
{
    static u8 b[4096];
    int i;
    SLPackGWSYSTEM(b, &S);
    for (i = 0; i < 4; i++) SLPackGWPLAYER(b + SAVE_SIZEOF(GWSYSTEM) + i * SAVE_SIZEOF(GWPLAYER), &P[i]);
    return SLBoardBlobValid(b) && SLBoardBlobBoardNo(b) == S.boardNo;
}
static void honest(int board)
{
    int i, j;
    memset(&S, 0, sizeof S); memset(P, 0, sizeof P);
    S.partyF = 1; S.boardNo = board; S.turnNo = 7; S.turnMax = 20; S.mgNo = 3; S.messSpeed = 1; S.saiMasuId = 12; S.mgEvent = 15; S.playerMode = 7; S.last5Effect = 5; S.starPos = 7;
    S.mbSaveWork[0] = board == MBNO_WORLD_2 ? 3 : 0x01010202;
    for (i = 0; i < 256; i++) S.masuCapsule[i] = i % 5 ? CAPSULE_NULL : i % CAPSULE_MAX;
    S.masuCapsule[5] = 3 << 8 | 4;
    for (i = 0; i < 4; i++) {
        P[i].charNo = 6 + i; P[i].padNo = i; P[i].playerNo = i; P[i].orderNo = i; P[i].masuId = 40 + i; P[i].masuIdPrev = -1; P[i].masuIdNext = 41; P[i].capsuleUse = -1; P[i].walkNum = -1;
        P[i].saiMode = 1 + i; P[i].coin = 999; P[i].coinMax = 999; P[i].star = 999; P[i].starMax = 999; P[i].handicap = 9;
        for (j = 0; j < 3; j++) P[i].capsule[j] = j ? CAPSULE_NULL : CAPSULE_MAX - 1;
        for (j = 0; j < 7; j++) { P[i].starStat[j] = 999; P[i].coinStat[j] = 999; }
    }
}
#define OK(x) do { if (!valid()) { printf("FAIL line %d: %s refused\n", __LINE__, #x); fails++; } } while (0)
#define BAD(f) do { honest(b); f; if (valid()) { printf("FAIL line %d: board %d: %s passes\n", __LINE__, b, #f); fails++; } } while (0)
int main(void)
{
    int b;
    for (b = 0; b <= 6; b++) {
        honest(b); OK(honest);
        honest(b); S.turnNo = S.turnMax = 51; S.saiMasuId = -1; S.mgNo = GW_MGNO_NONE; P[2].walkNum = 60; P[0].saiMode = 0; OK(limits);
        BAD(S.turnNo = 0); BAD(S.turnNo = 52); BAD(S.turnMax = 52); BAD(S.turnMax = 0); BAD(S.mgPack = 5); BAD(S.messSpeed = 3); BAD(S.mgNo = 5000); BAD(S.boardNo = 7); BAD(S.turnPlayerNo = 4);
        BAD(S.saiMasuId = 256); BAD(S.masuCapsule[255] = CAPSULE_MAX); BAD(S.masuCapsule[0] = 4 << 8);
        if (b == MBNO_WORLD_2) BAD(S.mbSaveWork[0] = 4);
        BAD(P[3].charNo = 10); BAD(P[3].padNo = 4); BAD(P[3].padNo = -1); BAD(P[1].masuId = 256); BAD(P[1].masuIdPrev = -2); BAD(P[1].masuIdNext = 3000); BAD(P[0].capsule[2] = CAPSULE_MAX); BAD(P[0].capsuleUse = CAPSULE_MAX);
        BAD(P[2].saiMode = 5); BAD(P[2].walkNum = 100); BAD(P[2].walkNum = -10); BAD(P[2].star = 1000); BAD(P[2].star = -1); BAD(P[2].coin = 1000); BAD(P[2].coinMax = -5); BAD(P[2].starMax = 1000); BAD(P[2].handicap = -1);
        BAD(P[3].starStat[51] = 1000); BAD(P[3].coinStat[51] = 65535);
    }
    printf(fails ? "blob_test: %d FAILED\n" : "blob_test: all passed\n", fails);
    return fails != 0;
}

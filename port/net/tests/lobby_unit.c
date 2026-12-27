/* M2-2: unit test of the lobby model (seat rows, Start rule, message codec, name shortening).  Build: see lobby_test.sh */
#include "../ui/lobby_page.h"
#include <stdio.h>
#include <string.h>
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static Mp5HubPlayer pl(const char* n, int slot, int nseats, int host, int local, int conn, int rtt) {
    Mp5HubPlayer p; memset(&p, 0, sizeof p); strcpy(p.name, n); p.slot = slot; p.nseats = nseats; p.is_host = host; p.is_local = local; p.connected = conn; p.rtt_ms = rtt; return p;
}
int main(void) {
    Mp5HubPlayer p[4]; Mp5LobbyRow r[4]; uint8_t rdy[4] = { 0, 0, 0, 0 }; const char* why = NULL;
    p[0] = pl("KIRA", 0, 1, 1, 1, 1, 0);
    CHECK(mp5_lobby_rows(p, 1, rdy, r) == 1);
    CHECK(r[0].human && r[0].is_host && !r[1].human && !r[3].human);
    CHECK(!mp5_lobby_can_start(p, 1, rdy, &why) && why && strstr(why, "join"));
    p[1] = pl("YUKI", 1, 2, 0, 0, 1, 12);
    CHECK(mp5_lobby_rows(p, 2, rdy, r) == 3);
    CHECK(r[1].human && r[1].console == 1 && !r[1].second && r[2].human && r[2].second == 1 && !r[3].human);
    CHECK(r[1].rtt_ms == 12 && !r[1].ready);
    CHECK(!mp5_lobby_can_start(p, 2, rdy, &why) && strstr(why, "ready"));
    rdy[1] = 1;
    CHECK(mp5_lobby_can_start(p, 2, rdy, &why) && why[0] == 0);
    mp5_lobby_rows(p, 2, rdy, r); CHECK(r[1].ready && r[2].ready);
    p[1].connected = 0;
    CHECK(!mp5_lobby_can_start(p, 2, rdy, &why) && strstr(why, "answering"));
    p[1].connected = 1;
    p[2] = pl("MOMO", 3, 1, 0, 0, 1, 40);
    CHECK(!mp5_lobby_can_start(p, 3, rdy, &why));       /* slot 3 not ready */
    rdy[3] = 1; CHECK(mp5_lobby_can_start(p, 3, rdy, &why));
    CHECK(mp5_lobby_rows(p, 3, rdy, r) == 4 && r[3].console == 2);
    /* more seats than 4 are cut, never overflow */
    p[0].nseats = 4; CHECK(mp5_lobby_rows(p, 3, rdy, r) == 4 && r[3].console == 0);
    /* codec */
    { uint8_t b[4]; int s, rd, m;
      CHECK(mp5_lobby_msg_build(b, 2, 1, 1) == 4 && mp5_lobby_msg_parse(b, 4, &s, &rd, &m) == 0 && s == 2 && rd == 1 && m == 1);
      CHECK(mp5_lobby_msg_parse(b, 3, &s, &rd, &m) < 0);
      b[0] = 2; CHECK(mp5_lobby_msg_parse(b, 4, &s, &rd, &m) < 0);
      b[0] = 1; b[1] = 4; CHECK(mp5_lobby_msg_parse(b, 4, &s, &rd, &m) < 0);
      b[1] = 0; b[2] = 2; CHECK(mp5_lobby_msg_parse(b, 4, &s, &rd, &m) < 0);
      b[2] = 0; b[3] = 2; CHECK(mp5_lobby_msg_parse(b, 4, &s, &rd, &m) < 0);
      CHECK(mp5_lobby_msg_parse(NULL, 4, &s, &rd, &m) < 0);
      { unsigned i; unsigned seed = 1; int ok = 0; for (i = 0; i < 20000; i++) { uint8_t q[4]; int k; for (k = 0; k < 4; k++) { seed = seed * 1664525u + 1013904223u; q[k] = (uint8_t)(seed >> 24); }
          if (mp5_lobby_msg_parse(q, 4, &s, &rd, &m) == 0) { ok++; CHECK(s >= 0 && s < 4 && rd <= 1 && m <= 1); } }
        CHECK(ok >= 0); } }
    { char o[16];
      mp5_lobby_short_name("KIRA", o, sizeof o); CHECK(!strcmp(o, "KIRA"));
      mp5_lobby_short_name("ABCDEFGHIJ", o, sizeof o); CHECK(!strcmp(o, "ABCDEFGHIJ"));
      mp5_lobby_short_name("ABCDEFGHIJKLMNO", o, sizeof o); CHECK(!strcmp(o, "ABCDEFGHIJ..."));
      mp5_lobby_short_name("", o, sizeof o); CHECK(o[0] == 0);
      mp5_lobby_short_name("ABCDEFGHIJKL", o, 8); CHECK(strlen(o) < 8); }
    printf(fails ? "lobby_unit: %d FAILED\n" : "lobby_unit: all pass\n", fails);
    return fails != 0;
}

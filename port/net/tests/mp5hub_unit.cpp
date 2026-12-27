/* mp5hub pure-function tests: the rule block (build / parse / refusals) and the address parser. No sockets. exit 0 = all pass. */
#include "mp5net_hub.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

int main() {
    uint8_t b[MP5NET_BLOCK_MAX];
    Mp5HubRules r, o;
    memset(&r, 0, sizeof r);
    r.unlock_all = 0; r.mg_inst = 1; r.mg_com = 1; r.mg_pack = 5; r.mess_speed = 3; r.save_mode = 2;
    uint8_t gw[1400];
    for (int i = 0; i < (int)sizeof gw; i++) gw[i] = (uint8_t)(i * 7 + 3);
    int n = mp5hub_rules_build(&r, gw, sizeof gw, b, sizeof b);
    CHECK(n == 16 + (int)sizeof gw);
    const uint8_t* g = NULL; int gl = 0;
    CHECK(mp5hub_rules_parse(b, n, &o, &g, &gl) == 0);
    CHECK(o.unlock_all == 1);                       /* forced on: everything is unlocked online */
    CHECK(o.mg_inst == 1 && o.mg_com == 1 && o.mg_pack == 5 && o.mess_speed == 3 && o.save_mode == 2);
    CHECK(gl == (int)sizeof gw && g && memcmp(g, gw, sizeof gw) == 0);
    /* no GwCommon */
    n = mp5hub_rules_build(NULL, NULL, 0, b, sizeof b);
    CHECK(n == 16 && mp5hub_rules_parse(b, n, &o, &g, &gl) == 0 && gl == 0 && g == NULL && o.unlock_all == 1);
    /* refusals */
    uint8_t c[MP5NET_BLOCK_MAX];
    n = mp5hub_rules_build(&r, gw, 100, c, sizeof c);
    memcpy(b, c, (size_t)n);
    CHECK(mp5hub_rules_parse(b, n - 1, &o, &g, &gl) < 0);        /* truncated */
    CHECK(mp5hub_rules_parse(b, n + 1, &o, &g, &gl) < 0);        /* length does not match gw_len */
    CHECK(mp5hub_rules_parse(b, 15, &o, &g, &gl) < 0);           /* short */
    memcpy(b, c, (size_t)n); b[0] = 'X'; CHECK(mp5hub_rules_parse(b, n, &o, &g, &gl) < 0);
    memcpy(b, c, (size_t)n); b[4] = 2; CHECK(mp5hub_rules_parse(b, n, &o, &g, &gl) < 0);     /* another version */
    memcpy(b, c, (size_t)n); b[14] = 0xff; b[15] = 0xff; CHECK(mp5hub_rules_parse(b, n, &o, &g, &gl) < 0); /* huge gw_len */
    CHECK(mp5hub_rules_parse(NULL, 0, &o, &g, &gl) < 0);
    CHECK(mp5hub_rules_build(&r, gw, MP5HUB_GW_MAX + 1, b, sizeof b) < 0);
    CHECK(mp5hub_rules_build(&r, gw, 100, b, 50) < 0);           /* output too small */
    CHECK(mp5hub_rules_build(&r, NULL, 10, b, sizeof b) < 0);
    n = mp5hub_rules_build(&r, gw, MP5HUB_GW_MAX > (int)sizeof gw ? (int)sizeof gw : MP5HUB_GW_MAX, b, sizeof b);
    CHECK(n > 0 && n <= MP5NET_BLOCK_MAX);
    /* a block with unlock_all cleared parses but is flagged (the hub refuses it) */
    n = mp5hub_rules_build(&r, NULL, 0, b, sizeof b); b[5] = 0;
    CHECK(mp5hub_rules_parse(b, n, &o, &g, &gl) == 0 && o.unlock_all == 0);
    /* fuzz: random bytes never crash, and almost never parse */
    srand(5);
    int parsed = 0;
    for (int i = 0; i < 20000; i++) {
        int l = rand() % 64;
        for (int k = 0; k < l; k++) b[k] = (uint8_t)rand();
        if (l >= 5 && (rand() & 1)) { b[0] = 'M'; b[1] = '5'; b[2] = 'R'; b[3] = 'B'; b[4] = 1; }
        if (mp5hub_rules_parse(b, l, &o, &g, &gl) == 0) parsed++;
    }
    CHECK(parsed < 200);
    /* the passcode a room is offered: six characters of the page's set, never the same */
    char c1[8], c2[8];
    mp5hub_suggest_passcode(c1); mp5hub_suggest_passcode(c2);
    CHECK(strlen(c1) == 6 && strlen(c2) == 6 && strcmp(c1, c2) != 0 && strspn(c1, "ABCDEFGHJKLMNPQRSTUVWXYZ23456789") == 6);
    /* addresses */
    uint32_t ip; uint16_t port;
    CHECK(mp5hub_parse_ipv4("192.168.1.42", 0, &ip, &port) && ip == 0xC0A8012Au && port == MP5NET_PORT);
    CHECK(mp5hub_parse_ipv4("  10.0.0.7:1234 \n", 0, &ip, &port) && ip == 0x0A000007u && port == 1234);
    CHECK(mp5hub_parse_ipv4("10.0.0.7", 5555, &ip, &port) && port == 5555);
    CHECK(!mp5hub_parse_ipv4("", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("256.1.1.1", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("1.2.3", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("1.2.3.4.5", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("1.2.3.4:0", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("1.2.3.4:70000", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("0.0.0.0", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("255.255.255.255", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4("host.local", 0, &ip, &port));
    CHECK(!mp5hub_parse_ipv4(NULL, 0, &ip, &port));
    printf(fails ? "mp5hub_unit: %d FAILED\n" : "mp5hub_unit: all passed\n", fails);
    return fails ? 1 : 0;
}

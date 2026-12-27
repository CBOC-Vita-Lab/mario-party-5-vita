/* P6: the client-side scrub and the queue file format of vita_report_core.h (host test: run_report_test.sh) */
#include "../src/vita_report_core.h"
#include <assert.h>
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static void sc(const char* in, const char* want)
{
    char o[512]; mp5r_scrub(in, strlen(in), o, sizeof o);
    CHECK(strcmp(o, want) == 0, "scrub(\"%s\") = \"%s\", wanted \"%s\"", in, o, want);
}
int main(void)
{
    const char* tok = "q8Zk3mFv0pLw7xYtR2uN5oJcH1dGb4aE9sIeKfMh6Vc";
    char b[600], o[600];
    sc("peer 192.168.1.5:41000 ok", "peer <address> ok");
    sc("ip_1.2.3.4", "ip_<address>");
    sc("x192.168.1.1", "x<address>");
    sc("a 1.2.3.4:5 b", "a <address> b");
    sc("version 1.3.0 build 4d503500", "version 1.3.0 build 4d503500");
    sc("999.1.1.1 and 1.2.3", "999.1.1.1 and 1.2.3");
    sc("via fe80::1c2d:3eff:fe4f:5a6b ok", "via <address> ok");
    sc("v4in6 ::ffff:192.0.2.128 end", "v4in6 <address> end");
    sc("2001:db8:0:0:0:0:0:1", "<address>");
    sc("at 12:34:56 build 1.3.0 key=a:b", "at 12:34:56 build 1.3.0 key=a:b");
    sc("ux0:data/mp5/log.txt", "ux0:data/mp5/log.txt");
    sc("mac aa:bb:cc:dd:ee:ff x", "mac <address> x");
    sc("mac AA-BB-CC-DD-EE-FF x", "mac <address> x");
    sc("mac aabb.ccdd.eeff x", "mac <address> x");
    sc("mail me at some.one+x@example.co.uk now", "mail me at <email> now");
    sc("not an email a@b", "not an email a@b");
    snprintf(b, sizeof b, "Authorization: Bearer %s", tok); sc(b, "Authorization: Bearer <secret>");
    snprintf(b, sizeof b, "t=%s.", tok); mp5r_scrub(b, strlen(b), o, sizeof o); CHECK(!strstr(o, tok), "token removed: %s", o);
    sc("0123456789abcdef0123456789abcdef0123456789abcdef", "<secret>");
    sc("profile 123456 pid=99887 player 12 pid4711", "profile <id> pid=<id> player 12 pid4711");
    sc("a\001b\177c\n\td", "abc\n\td");
    /* never overruns, always terminated */
    { char s[8]; size_t n = mp5r_scrub("1.2.3.4 1.2.3.4 1.2.3.4", 23, s, sizeof s); CHECK(n < sizeof s && s[n] == 0, "cut output n=%zu", n); }
    /* idempotent */
    { const char* t = "x 10.0.0.1:99 y aa:bb:cc:dd:ee:ff z fe80::1 w"; char o1[200], o2[200]; mp5r_scrub(t, strlen(t), o1, sizeof o1); mp5r_scrub(o1, strlen(o1), o2, sizeof o2); CHECK(strcmp(o1, o2) == 0, "idempotent: %s | %s", o1, o2); }
    /* queue file round trip, caps cut from the front, bad files refused */
    {
        Mp5rReport r, q; size_t len, i; char* p; char* big = (char*) malloc(30001);
        memset(&r, 0, sizeof r); r.seq = 7; snprintf(r.kind, sizeof r.kind, "freeze");
        r.note = (char*) "it froze\nline two"; r.events = (char*) "kind=freeze"; r.conn = (char*) "online=off";
        for (i = 0; i < 30000; i++) big[i] = (char) (97 + i % 26);
        big[30000] = 0; big[29999] = 90;
        r.log = big;
        p = mp5r_pack(&r, &len);
        CHECK(p && mp5r_parse(p, len, &q), "parse a packed report");
        CHECK(q.seq == 7 && strcmp(q.kind, "freeze") == 0 && strcmp(q.note, "it froze\nline two") == 0 && strlen(q.log) == MP5R_LOG_MAX && q.log[MP5R_LOG_MAX - 1] == 'Z', "round trip, log cut to its last %d bytes", MP5R_LOG_MAX);
        mp5r_free(&q);
        CHECK(!mp5r_parse(p, len - 3, &q), "truncated file refused");
        p[0] = 'X'; CHECK(!mp5r_parse(p, len, &q), "bad magic refused");
        CHECK(!mp5r_parse("", 0, &q) && !mp5r_parse("MP5REPORT 1 1 manual\nnote 9999\nx\n", 31, &q), "empty and lying length refused");
        free(p); free(big);
    }
    printf("report core test: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}

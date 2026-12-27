/* P6 host test of the problem-report queue and send path (vita/src/vita_report.c, built with -DMP5_REPORT_HOST) against the server's local fake (mp5-online `node fake/server.mjs`).
 *   report_send_test BASE_URL WORKDIR [live|dead]       "live" (default) builds with MP5_REPORT_ONLINE_LIVE=1, "dead" with 0 (run by report_run.sh as two programs)
 * Checks: the queue (8 slots, the oldest replaced, a file that does not parse is dropped and never sent), scrubbing of the note and the log, the report holds the
 * log tail / last crash log / build / settings / scene / player, offline = no hang and the report stays on the card, online = sent in order and removed,
 * the server stored them (admin list), the 4th report of a day is refused politely and stays queued, and a build with Online not live never contacts the service. */
#include "../mp5svc.h"
#include "../../vita/src/vita_report.h"
#include "../../config/mp5_settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>

static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } else { printf("ok   "); printf(__VA_ARGS__); printf("\n"); } fflush(stdout); } while (0)
static long ms() { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000L + t.tv_nsec / 1000000L; }
template <class F> static bool until(int timeoutMs, F f) { long t0 = ms(); while (ms() - t0 < timeoutMs) { mp5svc_pump(); mp5_report_pump(); if (f()) return true; usleep(4000); } return false; }
static void put(const std::string& path, const std::string& s) { FILE* f = fopen(path.c_str(), "wb"); if (f) { fwrite(s.data(), 1, s.size(), f); fclose(f); } }
static std::string sh(const std::string& cmd) { std::string o; FILE* p = popen(cmd.c_str(), "r"); char b[4096]; size_t n; while (p && (n = fread(b, 1, sizeof b, p)) > 0) o.append(b, n); if (p) pclose(p); return o; }

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: report_send_test BASE_URL WORKDIR [live|dead]\n"); return 2; }
    const std::string base = argv[1], work = argv[2];
    const bool live = !(argc > 3 && !strcmp(argv[3], "dead"));
    const std::string root = work + "/mp5", acct = work + "/acct";
    mkdir(work.c_str(), 0777); mkdir(root.c_str(), 0777);
    mp5_report_set_dir((root + "/reports").c_str());
    CHECK(mp5_report_online_live() == (live ? 1 : 0), "build has Online live = %d", mp5_report_online_live());

    /* what a console has on its card: this run's log with addresses, the previous run's, a crash log, a player name, a changed setting */
    put(root + "/log.txt", "[boot] build abc\n[clocks] cpu 444 MHz gpu 222 MHz cores 4\n" + std::string(29000, 'x') + "\n[net] peer 192.168.1.5:41000 mac aa:bb:cc:dd:ee:ff mail me@example.com\nFATAL [WATCHDOG] no frame or progress for 240 s\n");
    put(root + "/log.txt.prev", "[prev] ran fine fe80::1c2d:3eff:fe4f:5a6b\n");
    put(root + "/log.txt.crash", "FATAL [FREEZE] L+R+SELECT held 3 s at +812 s\n");
    mp5s_set_path((root + "/config.ini").c_str()); mp5s_load();
    mp5s_set_player_name("Falco"); mp5s_set(MP5S_ASPECT, 1);
    setenv("MP5_REPORT_SCENE", "mdpartyDll", 1);

    /* queue three while the service cannot be reached */
    mp5svc_configure("http://127.0.0.1:1", "0.1.0", "4d503500a001", acct.c_str());
    CHECK(mp5_report_pending() == 0, "empty queue at start");
    CHECK(mp5_report_queue(MP5_REPORT_MANUAL, "it froze at 10.0.0.9:80\nline two") == 1, "report 1 queued");
    CHECK(mp5_report_queue(MP5_REPORT_FREEZE, "") == 1 && mp5_report_queue(MP5_REPORT_FATAL, NULL) == 1, "reports 2 and 3 queued (freeze, fatal; no note)");
    CHECK(mp5_report_pending() == 3, "3 waiting (%d)", mp5_report_pending());
    { std::string q = sh("cat " + root + "/reports/q0.rep");
      CHECK(q.find("192.168.1.5") == std::string::npos && q.find("aa:bb:cc") == std::string::npos && q.find("me@example") == std::string::npos && q.find("10.0.0.9") == std::string::npos && q.find("fe80::1c2d") == std::string::npos, "no address, MAC or e-mail reaches the card");
      CHECK(q.find("<address>") != std::string::npos && q.find("<email>") != std::string::npos, "placeholders are in the file");
      CHECK(q.find("kind=manual") != std::string::npos && q.find("build=hosttest") != std::string::npos && q.find("scene=mdpartyDll") != std::string::npos && q.find("player=Falco") != std::string::npos, "events: kind, build, scene, player");
      CHECK(q.find("setting Aspect") != std::string::npos || q.find("(changed)") != std::string::npos, "events: Settings with the changed row marked");
      CHECK(q.find("cpu 444 MHz") != std::string::npos, "events: the clock and core line");
      CHECK(q.find("--- last crash log ---") != std::string::npos && q.find("[FREEZE]") != std::string::npos, "events: the last crash log");
      CHECK(q.find("--- previous run ---") != std::string::npos && q.find("FATAL [WATCHDOG]") != std::string::npos, "log: previous run and the end of this run"); }
    { std::string n = sh("head -c 200000 " + root + "/reports/q0.rep | grep -a -c '^log '"); CHECK(atoi(n.c_str()) == 1, "one log section"); }
    /* a file that does not parse is never sent */
    put(root + "/reports/q5.rep", "garbage that is not a report");
    CHECK(mp5_report_pending() == 4, "a garbage file counts as waiting until it is replaced or dropped (%d)", mp5_report_pending());

    /* offline: the pump does nothing, does not hang, the reports stay */
    { long t0 = ms(); for (int i = 0; i < 50; i++) mp5_report_pump(); CHECK(ms() - t0 < 500 && mp5_report_pending() == 4 && mp5_report_sent() == 0, "offline pump: no hang, nothing lost (pending %d)", mp5_report_pending()); }
    /* (q5 garbage is replaced by the overflow below) */

    /* overflow: nine in all keeps eight, the oldest goes */
    for (int i = 0; i < 6; i++) mp5_report_queue(MP5_REPORT_MANUAL, ("extra " + std::to_string(i)).c_str());
    CHECK(mp5_report_pending() == 8, "8 slots at most (%d)", mp5_report_pending());
    { std::string all = sh("cat " + root + "/reports/q*.rep"); CHECK(all.find("extra 5") != std::string::npos && all.find("it froze") == std::string::npos, "the newest is kept, the oldest was replaced"); }
    /* clear all but 3 for the send run */
    for (int i = 3; i < 8; i++) remove((root + "/reports/q" + std::to_string(i) + ".rep").c_str());
    put(root + "/reports/q6.rep", "garbage that is not a report");   /* dropped by the send path, never sent */

    if (!live) {
        mp5svc_configure(base.c_str(), "0.1.0", "4d503500a001", acct.c_str());
        long t0 = ms(); while (ms() - t0 < 1500) { mp5_report_pump(); usleep(5000); }
        CHECK(mp5_report_online_ready() == 0 && mp5_report_sent() == 0 && mp5svc_status()->state == MP5SVC_IDLE, "Online not live: nothing is sent and the service is never asked (status state %d)", (int) mp5svc_status()->state);
        std::string n = sh("curl -s --noproxy '*' -H 'Authorization: Bearer test-admin-token-0123456789' " + base + "/v1/admin/reports");
        CHECK(n.find("\"id\"") == std::string::npos, "the server holds no report");
        printf("report send test (dead): %s\n", fails ? "FAILED" : "all ok"); return fails ? 1 : 0;
    }

    /* online: sign up on the fake, then the pump sends the oldest first and removes each file */
    mp5svc_configure(base.c_str(), "0.1.0", "4d503500a001", acct.c_str());
    CHECK(mp5_report_online_ready() == 0, "no account yet: not ready; the reports wait");
    for (int i = 0; i < 100; i++) { mp5_report_pump(); usleep(2000); }
    CHECK(mp5_report_pending() >= 3 && mp5_report_sent() == 0, "no account: nothing sent");
    mp5svc_register("Falco");
    CHECK(until(20000, [] { return mp5svc_op() != MP5SVC_LOADING && !mp5svc_busy(); }) && mp5svc_account()->registered, "account registered on the fake");
    CHECK(until(30000, [] { return mp5_report_sent() >= 3; }), "3 reports sent (sent %d, pending %d, err '%s')", mp5_report_sent(), mp5_report_pending(), mp5_report_error());
    CHECK(until(2000, [] { return mp5_report_pending() == 0; }), "queue empty after sending (the garbage file was dropped, not sent): pending %d", mp5_report_pending());
    std::string list = sh("curl -s --noproxy '*' -H 'Authorization: Bearer test-admin-token-0123456789' " + base + "/v1/admin/reports");
    size_t cnt = 0; for (size_t p = list.find("\"id\""); p != std::string::npos; p = list.find("\"id\"", p + 1)) cnt++;
    CHECK(cnt == 3, "the server stored 3 reports (%zu)", cnt);
    { std::string one = sh("curl -s --noproxy '*' -H 'Authorization: Bearer test-admin-token-0123456789' " + base + "/v1/admin/reports/1");
      CHECK(one.find("scene=mdpartyDll") != std::string::npos && one.find("player=Falco") != std::string::npos && one.find("192.168.1.5") == std::string::npos, "stored report has scene and player, no address"); }
    /* the 4th of the day: refused politely, stays queued, no tight retry */
    CHECK(mp5_report_queue(MP5_REPORT_MANUAL, "fourth") == 1, "4th queued");
    CHECK(until(20000, [] { return mp5_report_error()[0] != 0; }), "4th: the sentence for the player: '%s'", mp5_report_error());
    CHECK(mp5_report_pending() == 1 && mp5_report_sent() == 3, "the 4th stays on the card (pending %d, sent %d)", mp5_report_pending(), mp5_report_sent());
    printf("report send test (live): %s\n", fails ? "FAILED" : "all ok");
    return fails ? 1 : 0;
}

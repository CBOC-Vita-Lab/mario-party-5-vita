// g++ -std=c++17 msaa_policy_test.cpp && ./a.out
#include "../gxm_msaa_policy.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
using vgx::gxm::MsaaPolicy;
using vgx::gxm::MsaaSceneId;
static int fails;
#define CHECK(x) do { if (!(x)) { ++fails; std::printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)
// A scene that costs `ms2` at 2x, drawn by a console that follows the policy with 3 pictures of lag. Returns the number of level changes.
struct Sim {
    MsaaPolicy p;
    int drawn = 2, lag[3] = {2, 2, 2}, changes = 0, firstDown = -1, n = 0;
    void enter(const char* s) { const int l = p.enter(MsaaSceneId(s)); lag[0] = lag[1] = lag[2] = drawn = l; changes = 0; firstDown = -1; n = 0; }
    void pic(float ms2, float splits = 0.f) {
        const int s = lag[0]; lag[0] = lag[1]; lag[1] = lag[2]; lag[2] = drawn;
        const float ms = s == 4 ? ms2 * 1.2f : s == 2 ? ms2 : ms2 / 1.08f;
        const int want = p.picture(ms, s, splits);
        ++n;
        if (want != drawn) { ++changes; if (want < drawn && firstDown < 0) firstDown = n; drawn = want; }
    }
    void run(int k, float ms2, float splits = 0.f) { for (int i = 0; i < k; ++i) pic(ms2, splits); }
};
int main() {
    static Sim s;
    CHECK(s.p.picture(30.f, 2) == 2);                    // no scene yet
    s.enter("w01dll"); CHECK(s.drawn == 2);              // a new scene starts at 2x
    s.run(900, 7.f); CHECK(s.drawn == 2);                // not enough measured
    s.run(300, 7.f); CHECK(s.drawn == 4 && s.changes == 1);
    s.run(3000, 7.f); CHECK(s.changes == 1);
    s.enter("logos and title"); s.run(330, 3.7f); s.run(2000, 16.0f); CHECK(s.drawn == 1 && s.changes == 1);   // one step, not 2x 4x 2x 1x
    s.enter("m413dll");
    s.run(600, 16.f); CHECK(s.drawn == 1 && s.changes == 1);   // 14.8 at 1x: worth it
    CHECK(s.firstDown > 0 && s.firstDown <= 24);         // fast
    s.run(5000, 5.f); CHECK(s.drawn == 1 && s.changes == 1);   // no way back in the same visit
    s.enter("m579dll"); s.run(3000, 29.f); CHECK(s.drawn == 2 && s.changes == 0);   // 1x would not reach 60: smooth edges stay
    s.run(200, 16.f); CHECK(s.drawn == 1 && s.changes == 1);   // ... a stretch where it does
    s.enter("w01dll"); CHECK(s.drawn == 4);              // the board keeps what it held
    s.run(400, 7.f); s.run(200, 13.f);                   // a heavy stretch: 4x costs 15.6, 2x would do
    CHECK(s.drawn == 2 && s.changes == 1);
    s.run(5000, 7.f); CHECK(s.drawn == 2 && s.changes == 1);
    s.enter("m413dll"); CHECK(s.drawn == 1);             // starts at what it held
    s.run(2000, 5.f); CHECK(s.drawn == 1 && s.changes == 0);
    s.enter("x"); s.enter("m413dll"); CHECK(s.drawn == 1);   // a whole visit was clearly light: 2x may be reached once more, by measurement
    s.run(1500, 5.f); CHECK(s.drawn == 2 && s.changes == 1);
    s.run(100, 16.f); CHECK(s.drawn == 1 && s.changes == 2);
    s.run(5000, 5.f); CHECK(s.drawn == 1);
    s.enter("x"); s.enter("m413dll"); s.run(5000, 5.f); CHECK(s.drawn == 1 && s.changes == 0);   // ... and only once
    s.enter("jump"); s.run(1500, 6.f); CHECK(s.drawn == 4); s.run(60, 26.f); CHECK(s.drawn == 2 && s.changes == 2);   // far over: 2x, not 1x
    s.enter("mid"); s.run(5000, 12.f); CHECK(s.drawn == 2 && s.changes == 0);        // 12 ms fits, 4x would not
    s.enter("hitch"); for (int i = 0; i < 4000; ++i) s.pic(i % 20 == 0 ? 45.f : 11.f); CHECK(s.drawn == 2 && s.changes == 0);   // single slow pictures change nothing
    s.enter("hover"); for (int i = 0; i < 20000; ++i) s.pic(14.5f + 3.f * std::sin(i * 0.01f)); CHECK(s.changes <= 1);
    s.enter("wave"); for (int i = 0; i < 20000; ++i) s.pic(9.f + 6.f * std::sin(i * 0.002f)); CHECK(s.changes <= 3);
    s.enter("split0"); s.run(1500, 9.f, 0.f); CHECK(s.drawn == 4);                   // depth splits count against 4x
    s.enter("split8"); s.run(1500, 9.f, 8.f); CHECK(s.drawn == 2);
    s.p.maxLevel = 2; s.enter("w01b"); s.run(3000, 5.f); CHECK(s.drawn == 2 && s.changes == 0); s.p.maxLevel = 4;   // no 4x tier
    s.enter("room"); s.run(1500, 5.f); CHECK(s.drawn == 4); s.p.refused(2); s.drawn = 2; s.run(3000, 5.f); CHECK(s.drawn == 2);
    s.enter("x"); s.enter("room"); CHECK(s.drawn == 2);
    for (int i = 0; i < 1000; ++i) s.p.enter(1000u + i);  // table overflow must not loop or crash
    CHECK(s.p.enter(77777777u) == 2);
    std::printf(fails ? "%d FAILED\n" : "msaa policy: all passed\n", fails);
    return fails != 0;
}

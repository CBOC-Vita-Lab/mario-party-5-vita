// Host test of the Mario Party 5 boot UI and title-art pictures (no Vita calls): draws the loading screen at several points, every error screen,
// the stall screen, and runs the title-art picture builder on a synthetic 4:3 "capture" and on the disc banner plate.  Writes PPMs to argv[1].
//   build: see port/tools/titleart/build_ui_host_test.sh
#include "ui/boot.h"
#include "ui/boot_ctl.h"
#include "ui/boot_titleart_core.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static void write_ppm(const std::string& path, const uint32_t* px, int w, int h) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int i = 0; i < w * h; ++i) { unsigned char c[3] = {uint8_t(px[i]), uint8_t(px[i] >> 8), uint8_t(px[i] >> 16)}; std::fwrite(c, 1, 3, f); }
    std::fclose(f);
}
static std::vector<uint8_t> slurp(const char* p) {
    std::vector<uint8_t> v;
    if (FILE* f = std::fopen(p, "rb")) { uint8_t b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0) v.insert(v.end(), b, b + n); std::fclose(f); }
    return v;
}
// A synthetic 4:3 title-like frame: bars either side, sky gradient, a big yellow star and a logo-ish plate (NOT game art: only for geometry checks).
static void synth_capture(std::vector<uint32_t>& px) {
    px.assign(size_t(960) * 544, 0xFF000000u);
    for (int y = 0; y < 544; ++y)
        for (int x = mp5::titleart::kPicX; x < mp5::titleart::kPicX + mp5::titleart::kPicW; ++x) {
            const int r = 40 + y / 6, g = 90 + y / 5, b = 200 - y / 6;
            const int dx = x - 480, dy = y - 270;
            const bool disc = dx * dx + dy * dy < 150 * 150;
            px[size_t(y) * 960 + x] = disc ? 0xFF40D8FFu : (0xFF000000u | uint32_t(b) << 16 | uint32_t(g) << 8 | uint32_t(r));
        }
}
int main(int argc, char** argv) {
    const std::string out = argc > 1 ? argv[1] : "/tmp/mp5ui";
    const char* bnr = argc > 2 ? argv[2] : "/build/mp5-disc/files/opening.bnr";
    std::vector<uint32_t> px(size_t(BOOTUI_W) * BOOTUI_H);
    auto b = slurp(bnr);
    std::printf("banner %zu bytes -> %s\n", b.size(), bootui_set_banner(b.data(), uint32_t(b.size())) ? "decoded" : "NOT decoded");
    BootUiModel m;
    const float prog[] = {0.04f, 0.45f, 0.93f};
    for (int i = 0; i < 3; ++i) {
        std::memset(&m, 0, sizeof m);
        m.t = 1.5 + i; m.progress = prog[i]; m.label = bootui_stage_label(i == 0 ? BUI_STAGE_DISC : i == 1 ? BUI_STAGE_SHADERS : BUI_STAGE_GAME);
        m.sub = i == 1 ? "57 shaders compiled" : nullptr; m.hint = i == 1;
        bootui_compose(px.data(), &m);
        write_ppm(out + "/loading" + char('0' + i) + ".ppm", px.data(), BOOTUI_W, BOOTUI_H);
    }
    std::memset(&m, 0, sizeof m); m.t = 2; m.progress = -1.f; m.label = "Loading";
    bootui_compose(px.data(), &m); write_ppm(out + "/stall.ppm", px.data(), BOOTUI_W, BOOTUI_H);
    const int errs[] = {BUI_ERR_NO_DISC, BUI_ERR_BAD_DISC, BUI_ERR_WRONG_REV, BUI_ERR_NO_COMPILER, BUI_ERR_SAVE, BUI_ERR_OUT_OF_MEMORY};
    for (int e : errs) {
        std::memset(&m, 0, sizeof m); m.mode = 1; m.err = e; m.can_continue = (e == BUI_ERR_NO_COMPILER || e == BUI_ERR_SAVE);
        m.detail = e == BUI_ERR_NO_COMPILER ? "missing: ur0:data/libshacccg.suprx" : e == BUI_ERR_NO_DISC ? "looked in ux0:data/mp5/game" : "found game ID GALE01 in ux0:data/mp5/GP5E01.iso";
        bootui_compose(px.data(), &m);
        write_ppm(out + "/error" + std::to_string(e) + ".ppm", px.data(), BOOTUI_W, BOOTUI_H);
    }
    // the banner plate: the stand-in capture of MP5_ART_SOURCE=banner, and the pictures made from it
    std::vector<uint32_t> cap, platepx(px.size());
    bool plate = bootui_render_plate(platepx.data(), 3, 272);
    std::printf("plate %d\n", plate);
    if (plate) write_ppm(out + "/plate.ppm", platepx.data(), BOOTUI_W, BOOTUI_H);
    for (int pass = 0; pass < 2; ++pass) {
        if (pass == 0) { synth_capture(cap); std::printf("synthetic capture looks like a title: %d\n", mp5::titleart::LooksLikeTitle(reinterpret_cast<uint8_t*>(cap.data()), 4)); }
        else if (plate) cap = platepx;
        else break;
        struct Ctx { std::string dir; int n = 0; } ctx{out + (pass == 0 ? "/cap_" : "/banner_")};
        int made = 0;
        mp5::titleart::BuildPictures(reinterpret_cast<uint8_t*>(cap.data()), [](void* c, int which, const uint8_t* png, size_t len) {
            auto* cx = static_cast<Ctx*>(c);
            static const char* names[] = {"bg0.png", "startup.png", "icon0.png"};
            if (FILE* f = std::fopen((cx->dir + names[which]).c_str(), "wb")) { std::fwrite(png, 1, len, f); std::fclose(f); }
            ++cx->n; return true; }, &ctx, &made);
        std::printf("pass %d: %d pictures\n", pass, made);
        if (pass == 0) {
            std::vector<uint8_t> bd(mp5::titleart::kBackdropBytes);
            if (mp5::titleart::BuildBackdrop(reinterpret_cast<uint8_t*>(cap.data()), bd.data())) {
                bootui_set_backdrop(bd.data(), mp5::titleart::kBackdropW, mp5::titleart::kBackdropH, [](unsigned r) { return mp5::titleart::BackdropDim(r); });
                std::memset(&m, 0, sizeof m); m.t = 1; m.progress = 0.6f; m.label = "Starting the game";
                bootui_compose(px.data(), &m); write_ppm(out + "/loading_capture.ppm", px.data(), BOOTUI_W, BOOTUI_H);
            }
        }
    }
    return 0;
}

// SPDX-License-Identifier: GPL-3.0-or-later
// Mario Party 5 Vita title art worker (adapted from Melee HD's title_art.cpp).  The package ships only original generic art.  The first time the title
// screen's logo stands still (boot.c BootTitleExec, through port/title_hook.h), this worker copies the presented frame to ux0:data/mp5/art/title.rgba; the
// game holds "PRESS START" back for up to a second, so that it is not in the picture.  From it the worker makes the loading/Settings backdrop
// (backdrop.rgba, read by mp5_titleart_backdrop) and the home-screen pictures, kept as PNGs in ux0:data/mp5/art/live.
//
// Showing them: the home screen (SceShell) keeps its own copy of a game's LiveArea and does not notice when the files in ur0:appmeta change.  So the LiveArea
// is handed over with the system's own call for that, sceLiveAreaReplaceAllForTitleSync, which shows it at once.  There is no such call for the round icon:
// icon0.png (and pic0.png) are written to ur0:appmeta/<TITLE_ID>/ and show after the console has been restarted.  ux0:app is read-only on a retail console.
//
// Every start it compares the pictures the shell has with what it left there last time (sizes and checksum, in title.ver): after a package update, a
// "Refresh LiveArea" or a database rebuild the saved PNGs are handed over again, a second into the start.  MP5_TITLEART=0 keeps one's own pictures.
//
// It never touches the render path: the thread runs at the lowest user priority, reads the display buffer once in a few slices (the buffer is video memory,
// which the CPU reads slowly), and does the rest from its own memory (about 7 MiB at the peak, freed afterwards; not started at all when the C heap has less
// than 16 MiB free).  Every failure is silent apart from one log line.
#include "ui.h"
#include "boot.h"
#include "boot_titleart_core.h"
extern "C" void mp5_vita_ui_wait_vblank(void);   /* vita_pace.c */

#include <malloc.h>
#include <psp2/appmgr.h>
#include <psp2/display.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/livearea.h>
#include <psp2/sysmodule.h>

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

extern "C" int melee_cfg_int(const char* key, int fallback);
extern "C" void melee_vita_log_info(const char* format, ...);
extern "C" const char* melee_cfg_get(const char* key);
extern "C" unsigned int _newlib_heap_size_user;

namespace {
using namespace mp5::titleart;

#define TA_LOG(...) melee_vita_log_info(__VA_ARGS__)
constexpr size_t kMinHeapFree = 16u * 1024 * 1024;

std::atomic<int> g_titleUp{0}, g_blocked{0}, g_started{0}, g_captured{0}, g_wanted{0};
std::atomic<unsigned> g_generation{0};  // bumped when backdrop.rgba is replaced
std::atomic<unsigned> g_titleSerial{0};  // one more each time the title comes up

uint64_t NowUs() { return sceKernelGetProcessTimeWide(); }

long FileSize(const char* path) {
    SceIoStat st{};
    if (sceIoGetstat(path, &st) < 0 || !SCE_S_ISREG(st.st_mode) || st.st_size < 0) return -1;
    return static_cast<long>(st.st_size);
}
bool WriteAll(const char* path, const uint8_t* data, size_t size) {
    const SceUID f = sceIoOpen(path, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (f < 0) return false;
    size_t done = 0;
    bool ok = true;
    while (done < size) {
        const size_t piece = size - done < 65536 ? size - done : 65536;
        const int n = sceIoWrite(f, data + done, static_cast<SceSize>(piece));
        if (n <= 0) { ok = false; break; }
        done += static_cast<size_t>(n);
    }
    if (sceIoClose(f) < 0) ok = false;
    return ok && done == size;
}
// Written beside the target and renamed over it.  The console's rename need not replace an existing file, so an existing file is moved
// aside to `.bak` only after `.tmp` is completely written; `.bak` is removed after success or restored on rename failure.
bool ReplaceFile(const char* path, const uint8_t* data, size_t size) {
    char temporary[128], backup[128];
    const int nTmp = std::snprintf(temporary, sizeof temporary, "%s.tmp", path);
    const int nBak = std::snprintf(backup, sizeof backup, "%s.bak", path);
    if (nTmp < 0 || static_cast<size_t>(nTmp) >= sizeof temporary || nBak < 0 || static_cast<size_t>(nBak) >= sizeof backup) return false;
    if (!WriteAll(temporary, data, size)) {
        sceIoRemove(temporary);
        return false;
    }
    SceIoStat st{};
    const bool hadOriginal = sceIoGetstat(path, &st) >= 0;
    if (hadOriginal) {
        sceIoRemove(backup);
        if (sceIoRename(path, backup) < 0) {
            sceIoRemove(temporary);
            return false;
        }
    }
    if (sceIoRename(temporary, path) >= 0) {
        if (hadOriginal) sceIoRemove(backup);
        return true;
    }
    sceIoRemove(temporary);
    if (hadOriginal) (void)sceIoRename(backup, path);
    return false;
}
bool ReadSmall(const char* path, char* out, size_t size) {
    const SceUID f = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (f < 0) return false;
    const int n = sceIoRead(f, out, static_cast<SceSize>(size - 1));
    sceIoClose(f);
    if (n <= 0) return false;
    out[n] = 0;
    return true;
}
bool ReadExact(const char* path, uint8_t* out, size_t size) {
    const SceUID f = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (f < 0) return false;
    size_t got = 0;
    while (got < size) {
        const int n = sceIoRead(f, out + got, static_cast<SceSize>(size - got > 65536 ? 65536 : size - got));
        if (n <= 0) break;
        got += static_cast<size_t>(n);
    }
    sceIoClose(f);
    return got == size;
}

// BubbleSum (boot_titleart_core.h) of what the home screen has now: the shell's copies of the icon and of the LiveArea background.
uint32_t CurrentBubbleSum(const char* titleId) {
    BubbleSum sum;
    char paths[2][96];
    std::snprintf(paths[0], sizeof paths[0], "ur0:appmeta/%s/icon0.png", titleId);
    std::snprintf(paths[1], sizeof paths[1], "ur0:appmeta/%s/livearea/contents/bg0.png", titleId);
    for (const char* path : paths) {
        const long size = FileSize(path);
        Mem<uint8_t> data;
        long got = -1;
        if (size > 0 && size <= 4L * 1024 * 1024 && data.Alloc(static_cast<size_t>(size)) && ReadExact(path, data.p, static_cast<size_t>(size))) got = size;
        sum.File(got > 0 ? data.p : nullptr, got);
    }
    return sum.crc;
}

bool HeapAllows() {
    const struct mallinfo mi = mallinfo();
    const long freeBytes = static_cast<long>(_newlib_heap_size_user) - static_cast<long>(mi.uordblks);
    return freeBytes >= static_cast<long>(kMinHeapFree);
}

struct Display {
    const uint8_t* base = nullptr;
    size_t pitchBytes = 0;
    bool Query() {
        SceDisplayFrameBuf fb;
        std::memset(&fb, 0, sizeof fb);
        fb.size = sizeof fb;
        // The buffer set for the next frame: finished (vitaGL sets a buffer only once it has been drawn) and not being drawn into.
        if (sceDisplayGetFrameBuf(&fb, SCE_DISPLAY_SETBUF_NEXTFRAME) < 0 || !fb.base) return false;
        if (fb.pixelformat != SCE_DISPLAY_PIXELFORMAT_A8B8G8R8 || fb.width < kW || fb.height < kH || fb.pitch < kW) return false;
        base = static_cast<const uint8_t*>(fb.base);
        pitchBytes = static_cast<size_t>(fb.pitch) * 4;
        return true;
    }
};
bool SampleDisplay(uint8_t* out) {
    Display d;
    if (!d.Query()) return false;
    SampleFrame(d.base, d.pitchBytes, out);
    return true;
}
// The presented frame as 960x544 RGBA, in slices with a short pause between them (the video memory is slow to read and the game is drawing
// into it); checked afterwards against a fresh sample of the display, so that a swap during the copy (a torn frame) is not kept.
bool CaptureFrame(uint8_t* rgba) {
    mp5_vita_ui_wait_vblank();   /* not sceDisplayWaitVblankStart: hangs with the panel off */
    Display d;
    if (!d.Query()) return false;
    for (int y = 0; y < kH; ++y) {
        std::memcpy(rgba + static_cast<size_t>(y) * kW * 4, d.base + static_cast<size_t>(y) * d.pitchBytes, static_cast<size_t>(kW) * 4);
        if ((y & 31) == 31) sceKernelDelayThread(400);
    }
    for (size_t i = 3; i < kRgbaBytes; i += 4) rgba[i] = 255;
    uint8_t now[kSampleBytes], mine[kSampleBytes];
    if (!SampleDisplay(now)) return false;
    SampleFrame(rgba, static_cast<size_t>(kW) * 4, mine);
    return MeanAbsDiff(now, mine, kSampleBytes) <= 4.0;
}

// The finished pictures in ux0:data/mp5/art/live: a complete LiveArea folder (template.xml, bg0.png, startup.png), and beside it icon0.png and pic0.png.
constexpr const char* kLiveDir = "ux0:data/mp5/art/live";
// New pictures go to the home screen from the console's own memory: right after an installation the card can keep a write waiting for ten seconds and more,
// and the player may have closed the game by then.  The copies in ux0:data follow.
constexpr const char* kStageDir = "ur0:temp/mp5_live";
const char* PicturePath(int which) {
    static const char* const path[kPictureCount] = {"ux0:data/mp5/art/live/bg0.png", "ux0:data/mp5/art/live/startup.png", "ux0:data/mp5/art/icon0.png", "ux0:data/mp5/art/pic0.png"};
    return path[which];
}
// The package's own page (port/vita/livearea) with a higher revision.
constexpr char kTemplate[] =
    "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
    "<livearea style=\"a1\" format-ver=\"01.00\" content-rev=\"90\">\n"
    "  <livearea-background>\n    <image>bg0.png</image>\n  </livearea-background>\n"
    "  <gate>\n    <startup-image>startup.png</startup-image>\n  </gate>\n"
    "</livearea>\n";
bool HavePictures() {
    for (int i = 0; i < kPictureCount; ++i)
        if (FileSize(PicturePath(i)) <= 0) return false;
    return FileSize("ux0:data/mp5/art/live/template.xml") == static_cast<long>(sizeof kTemplate - 1);
}
bool CopyTo(const char* from, const char* to) {
    const long n = FileSize(from);
    Mem<uint8_t> data;
    return n > 0 && n <= 4L * 1024 * 1024 && data.Alloc(static_cast<size_t>(n)) && ReadExact(from, data.p, static_cast<size_t>(n)) && ReplaceFile(to, data.p, static_cast<size_t>(n));
}
bool Writable(const char* dir);

// Hands the LiveArea in `from` to the shell: 0 or the system's error.  When the call is refused, the files (`fallback`) are at least put where the shell reads them after a restart.
int ApplyLiveArea(const char* titleId, const char* from = kLiveDir, bool fallback = true) {
    const uint64_t t0 = NowUs();
    const int load = sceSysmoduleIsLoaded(SCE_SYSMODULE_LIVEAREA) == SCE_SYSMODULE_LOADED ? 0 : sceSysmoduleLoadModule(SCE_SYSMODULE_LIVEAREA);
    const int e = load < 0 ? load : sceLiveAreaReplaceAllForTitleSync(from, titleId, nullptr);
    TA_LOG("[titleart] LiveArea handed to the home screen: 0x%08X in %u ms", static_cast<unsigned>(e), static_cast<unsigned>((NowUs() - t0) / 1000u));
    if (e < 0 && fallback) {
        char dir[96], to[112];
        SceIoStat st{};
        std::snprintf(dir, sizeof dir, "ur0:appmeta/%s/livearea/contents", titleId);
        if (sceIoGetstat(dir, &st) >= 0 && SCE_S_ISDIR(st.st_mode) && Writable(dir)) {   // (a folder made here would hold a LiveArea without its template)
            std::snprintf(to, sizeof to, "%s/bg0.png", dir);
            CopyTo(PicturePath(kBackground), to);
            std::snprintf(to, sizeof to, "%s/startup.png", dir);
            CopyTo(PicturePath(kStartup), to);
        }
    }
    return e;
}
bool ApplyIcon(const char* titleId) {
    char dir[96], to[112];
    std::snprintf(dir, sizeof dir, "ur0:appmeta/%s", titleId);
    if (!Writable(dir)) { TA_LOG("[titleart] %s refused a test write: the icon stays", dir); return false; }
    std::snprintf(to, sizeof to, "%s/icon0.png", dir);
    const bool a = CopyTo(PicturePath(kIcon), to);
    std::snprintf(to, sizeof to, "%s/pic0.png", dir);
    const bool b = CopyTo(PicturePath(kPic0), to);
    return a && b;
}
void WriteStamp(const char* titleId, int capture, int picture) {
    char path[96], text[96];
    std::snprintf(path, sizeof path, "ur0:appmeta/%s/icon0.png", titleId);
    Stamp stamp;
    stamp.capture = capture;
    stamp.picture = picture;
    stamp.icon = FileSize(path);
    stamp.sum = CurrentBubbleSum(titleId);
    stamp.hasSum = true;
    const int length = FormatStamp(stamp, text, sizeof text);
    if (length > 0) ReplaceFile(kStampPath, reinterpret_cast<const uint8_t*>(text), static_cast<size_t>(length));
}

const char* StagePath(int which) { return which == kBackground ? "ur0:temp/mp5_live/bg0.png" : "ur0:temp/mp5_live/startup.png"; }
struct SinkContext {
    const char* titleId;
    bool staged = false;     // kStageDir holds the template
    bool shown = false;      // the LiveArea was handed over
    bool meta = false;       // ur0:appmeta takes files
    int written = 0;
};
// Hands each picture over as it is finished.  The LiveArea needs only the first two, so the player sees it change as early as possible.
bool Sink(void* context, int which, const uint8_t* png, size_t length) {
    auto& c = *static_cast<SinkContext*>(context);
    char to[112];
    if (which == kIcon || which == kPic0) {
        std::snprintf(to, sizeof to, "ur0:appmeta/%s/%s", c.titleId, which == kIcon ? "icon0.png" : "pic0.png");
        if (c.meta) ReplaceFile(to, png, length);
    } else if (c.staged) {
        if (WriteAll(StagePath(which), png, length)) {
            if (which == kStartup) c.shown = ApplyLiveArea(c.titleId, kStageDir, false) >= 0;
            ++c.written;
            return true;   // (MakePictures copies these two to the card afterwards)
        }
        c.staged = false;   // no room there: the card's folder it is, as for the kept ones
    }
    if (which <= kStartup) sceIoMkdir(kLiveDir, 0777);
    if (which == kStartup && FileSize(StagePath(kBackground)) > 0) CopyTo(StagePath(kBackground), PicturePath(kBackground));
    if (!ReplaceFile(PicturePath(which), png, length)) return false;
    ++c.written;
    return true;
}
// Can a file be made in `dir` (a test write, removed again)?
bool Writable(const char* dir) {
    char probe[112];
    std::snprintf(probe, sizeof probe, "%s/.mp5-art-probe", dir);
    const SceUID f = sceIoOpen(probe, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (f < 0) return false;
    sceIoClose(f);
    sceIoRemove(probe);
    return true;
}

// backdrop.rgba from the capture.  Returns true when it is in place.
bool MakeBackdrop(const uint8_t* rgba) {
    Mem<uint8_t> out;
    if (!out.Alloc(kBackdropBytes) || !BuildBackdrop(rgba, out.p)) return false;
    if (!ReplaceFile(kBackdropPath, out.p, kBackdropBytes)) return false;
    g_generation.fetch_add(1);
    return true;
}

// Makes the pictures from `rgba`, hands them over and records the stamp.  Returns true when all were made and kept.
bool MakePictures(const uint8_t* rgba, const char* titleId, bool bannerSource = false) {
    const uint64_t t0 = NowUs();
    SinkContext context{titleId};
    int made = 0;
    char meta[96];
    std::snprintf(meta, sizeof meta, "ur0:appmeta/%s", titleId);
    context.meta = Writable(meta);
    sceIoMkdir("ur0:temp", 0777);
    sceIoMkdir(kStageDir, 0777);
    context.staged = WriteAll("ur0:temp/mp5_live/template.xml", reinterpret_cast<const uint8_t*>(kTemplate), sizeof kTemplate - 1);
    bool built = BuildPictures(rgba, Sink, &context, &made);
    // the copies that are kept, for the next package update
    sceIoMkdir(kLiveDir, 0777);
    built = ReplaceFile("ux0:data/mp5/art/live/template.xml", reinterpret_cast<const uint8_t*>(kTemplate), sizeof kTemplate - 1) && built;
    if (context.staged) built = CopyTo(StagePath(kBackground), PicturePath(kBackground)) && CopyTo(StagePath(kStartup), PicturePath(kStartup)) && built;
    if (built && !context.shown) ApplyLiveArea(titleId);
    sceIoRemove("ur0:temp/mp5_live/template.xml");
    sceIoRemove(StagePath(kBackground));
    sceIoRemove(StagePath(kStartup));
    sceIoRmdir(kStageDir);
    // a change of the art source (MP5_ART_SOURCE) is noticed by the capture number; a build that failed is tried again at the next start
    WriteStamp(titleId, bannerSource ? kCaptureVersion + 100 : kCaptureVersion, built ? kPictureVersion : 0);
    TA_LOG("[titleart] %d of %d pictures made and kept (ID %s) in %u ms", context.written, int(kPictureCount), titleId, static_cast<unsigned>((NowUs() - t0) / 1000u));
    return built;
}

int Main(SceSize, void*) {
    const int mode = melee_cfg_int("MP5_TITLEART", 1);
    const bool banner = mp5_ui_art_source() == MP5_ART_BANNER;
    char titleId[32] = "";
    if (sceAppMgrAppParamGetString(0, 12, titleId, sizeof titleId) < 0 || !ValidTitleId(titleId)) std::snprintf(titleId, sizeof titleId, "%s", kDefaultTitleId);
    Stamp stamp;
    char text[96];
    if (!ReadSmall(kStampPath, text, sizeof text) || !ParseStamp(text, stamp)) stamp = Stamp{};
    if (banner) stamp.capture = stamp.capture == kCaptureVersion + 100 ? kCaptureVersion : -1;   // (the banner's own stamp value, see MakePictures)
    char icon[96];
    std::snprintf(icon, sizeof icon, "ur0:appmeta/%s/icon0.png", titleId);
    const bool haveTitle = banner || FileSize(kTitlePath) == static_cast<long>(kRgbaBytes);
    Plan plan = Decide(mode, haveTitle, stamp, FileSize(icon), stamp.hasSum ? CurrentBubbleSum(titleId) : 0u);
    if (banner && plan == Plan::kCapture) plan = Plan::kBuildOnly;
    if (plan == Plan::kNone && !banner && mode > 0 && FileSize(kBackdropPath) != static_cast<long>(kBackdropBytes)) plan = Plan::kBuildOnly;
    if (plan != Plan::kCapture && haveTitle) g_captured.store(1);
    if (plan == Plan::kNone) return sceKernelExitDeleteThread(0);
    if (!HeapAllows()) {
        TA_LOG("[titleart] skipped, the C heap has less than 16 MiB free");
        return sceKernelExitDeleteThread(0);
    }
    sceIoMkdir(kArtDir, 0777);
    if (plan == Plan::kBuildOnly) {
        while (g_blocked.load() != 0) sceKernelDelayThread(100000);
        if (stamp.picture == kPictureVersion && stamp.capture == kCaptureVersion && HavePictures() && FileSize(kBackdropPath) == static_cast<long>(kBackdropBytes)) {
            // a package update, a refresh or a database rebuild put the package's pictures back: hand the kept ones over again
            const int e = ApplyLiveArea(titleId);
            const bool ok = ApplyIcon(titleId);
            WriteStamp(titleId, banner ? kCaptureVersion + 100 : kCaptureVersion, kPictureVersion);
            TA_LOG("[titleart] the home screen had other pictures: the kept ones were handed over again (LiveArea 0x%08X, icon %s)", static_cast<unsigned>(e), ok ? "ok" : "failed");
            return sceKernelExitDeleteThread(0);
        }
        Mem<uint8_t> rgba;
        if (banner) {   // the disc's banner on the generic plate (boot.c bootui_render_plate), made as the stand-in for a capture
            sceKernelDelayThread(8000000);
            if (rgba.Alloc(kRgbaBytes) && bootui_render_plate(reinterpret_cast<uint32_t*>(rgba.p), 3, 272)) MakePictures(rgba.p, titleId, true);
            else TA_LOG("[titleart] banner source: the disc banner was not read; no pictures made");
            return sceKernelExitDeleteThread(0);
        }
        if (rgba.Alloc(kRgbaBytes) && ReadExact(kTitlePath, rgba.p, kRgbaBytes) && LooksLikeTitle(rgba.p, 4)) {
            MakePictures(rgba.p, titleId);
            MakeBackdrop(rgba.p);
            return sceKernelExitDeleteThread(0);
        }
        TA_LOG("[titleart] the saved capture cannot be read or is not a title picture; it is captured again");
        sceIoRemove(kTitlePath);
    }
    // The game says when its title logo stands still, and holds "PRESS START" back while g_wanted is set (a second at most).
    g_wanted.store(1);
    Mem<uint8_t> rgba;
    if (!rgba.Alloc(kRgbaBytes)) {
        g_wanted.store(0);
        TA_LOG("[titleart] no memory for the capture");
        return sceKernelExitDeleteThread(0);
    }
    int tries = 0;
    for (;;) {
        sceKernelDelayThread(20000);
        if (g_titleUp.load() == 0 || g_blocked.load() != 0) { tries = 0; continue; }
        if (tries == 0) sceKernelDelayThread(100000);   // the pictures still on their way to the display
        if (++tries > 40) continue;                     // (this title screen does not give a good one; the next may)
        const unsigned up = g_titleSerial.load();
        if (!CaptureFrame(rgba.p) || g_titleUp.load() == 0 || g_titleSerial.load() != up || !LooksLikeTitle(rgba.p, 4)) continue;
        break;
    }
    g_wanted.store(0);
    // The home screen first, about three seconds: the player may close the game at any moment.  The capture itself is 2 MB and waits; without it the
    // next start captures again.
    TA_LOG("[titleart] the title screen was captured (try %d)", tries);
    MakePictures(rgba.p, titleId);
    if (ReplaceFile(kTitlePath, rgba.p, kRgbaBytes)) g_captured.store(1);
    else TA_LOG("[titleart] the capture could not be kept on the card");
    MakeBackdrop(rgba.p);
    return sceKernelExitDeleteThread(0);
}

// ---- the backdrop cache: two slots, so a pointer handed out stays valid until the capture after next
std::mutex g_backdropLock;
uint8_t* g_slot[2] = {nullptr, nullptr};
int g_current = -1;
unsigned g_loadedGeneration = ~0u;
}  // namespace

extern "C" void mp5_titleart_start(void) {
    if (g_started.exchange(1)) return;
    if (mp5_ui_art_source() == MP5_ART_GENERIC) { TA_LOG("[titleart] art source generic: no capture, the shipped pictures stay"); return; }
    if (melee_cfg_int("MP5_TITLEART", 1) <= 0) return;  // read once: 0 = off, 1 = on (default), 2 = a new capture at every start
    // Lowest user priority, any user core: it only runs when a core would otherwise idle, and it never waits on the game.
    const SceUID thread = sceKernelCreateThread("mp5_titleart", Main, 0xBF, 256 * 1024, 0, 0x70000, nullptr);
    if (thread < 0) return;
    if (sceKernelStartThread(thread, 0, nullptr) < 0) sceKernelDeleteThread(thread);
}

extern "C" void mp5_titleart_scene(int scene_kind) {
    if (scene_kind == MP5_TITLEART_SCENE_TITLE) g_titleSerial.fetch_add(1);
    g_titleUp.store(scene_kind == MP5_TITLEART_SCENE_TITLE ? 1 : 0);
    mp5_titleart_start();
}

extern "C" void mp5_titleart_set_blocked(int blocked) { g_blocked.store(blocked != 0); }

extern "C" int mp5_titleart_wanted(void) { return g_wanted.load(); }

extern "C" int mp5_titleart_ready(void) { return g_captured.load() != 0 || FileSize(kBackdropPath) == static_cast<long>(kBackdropBytes); }

extern "C" const uint8_t* mp5_titleart_backdrop(int* width, int* height) {
    std::lock_guard<std::mutex> lock(g_backdropLock);
    const unsigned generation = g_generation.load();
    if (g_current < 0 || g_loadedGeneration != generation) {
        if (FileSize(kBackdropPath) != static_cast<long>(kBackdropBytes)) return g_current >= 0 ? g_slot[g_current] : nullptr;
        const int next = g_current < 0 ? 0 : 1 - g_current;
        uint8_t* fresh = static_cast<uint8_t*>(std::malloc(kBackdropBytes));
        if (!fresh) return g_current >= 0 ? g_slot[g_current] : nullptr;
        if (!ReadExact(kBackdropPath, fresh, kBackdropBytes)) {
            std::free(fresh);
            return g_current >= 0 ? g_slot[g_current] : nullptr;
        }
        std::free(g_slot[next]);
        g_slot[next] = fresh;
        g_current = next;
        g_loadedGeneration = generation;
    }
    if (width) *width = kBackdropW;
    if (height) *height = kBackdropH;
    return g_slot[g_current];
}

extern "C" unsigned mp5_titleart_backdrop_dim(unsigned screen_row) { return BackdropDim(screen_row); }

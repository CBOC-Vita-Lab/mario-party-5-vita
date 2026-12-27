// SPDX-License-Identifier: Unlicense (probe code adapted from Galaxy Vita 3.1.2 vita/runtime/memory.cpp) / GPL-3.0-or-later (Melee roles)
// Thread placement table (from Melee HD, roles unchanged for MP5); see vita_cores.h.
#include "vita_cores.h"
#include "vita_options.h"
#include "vita_fpu.h"
extern "C" {
#include "vita_log.h"
}

#include <port/core_layout.h>
#include <port/vita_fastclock.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <exception>
#else
#include "host_kernel.h"   // tests/stubs: a scripted kernel so the table and the probe run on a PC
#endif

namespace {

using namespace port::cores;

struct RoleInfo {
    const char* name;
    int prioOffset;     // 0x10000100 + this; lower = more urgent (melee-Vita used -20 for audio out, -12 for the mixer, -10 for the movie reader)
};

constexpr RoleInfo kRoles[MELEE_ROLE_COUNT] = {
    {"game", 0},          {"vgx-front", 0},     {"vgx-back", 0},      {"vgx-finish", 0},
    {"audio-mix", -12},   {"audio-out", -20},   {"dvd", -4},          {"movie-read", -10},
    {"movie-decode", 8},  {"clock", -30},       {"helper", 10},       {"skin", 4},   // below vgx-finish: they share core 3
    {"vgx-fe2", 12},
};

Switches gSwitches;
std::atomic<int> gSwitchesInit{0};   // 0 uninitialized, 1 initializing, 2 ready
bool gCore3Dvd = false;     // config core3_dvd=1: the disc reader may ask for the system core (Galaxy shipped this OFF, see core_layout.h GXV_CORE3_DISC)
bool gCore3Skin = true;     // the skinning helper (MP5_SKIN_WORKER) may ask for the system core; core3_skin=0 keeps skinning on the game thread
bool gCore3Thp = true;      // config core3_thp=0 turns the movie decoders' use off
bool gCore3Fe2 = true;      // config fe2_core=3 (the default): GXV_FE_TWOCORE's second worker asks for the system core; fe2_core=1|2 puts it on that user core instead
bool gCore3AudioMix = false;    // config core3_audio_mix=1: the AX mixer may ask for the system core.  Default off (14 Dec): the mixer holds the game's interrupt lock for the AX callback, a snapshot and a write-back, and the OS may keep a thread on the system core for 10+ ms (lockmax 11-13 ms in the build 23 logs); Galaxy's default is the output thread only for the same reason
int gAudioMixCore = -1;        // config audio_mix_core=0|1|2: pin audio-mix to a specific user core (default -1 = shared helper mask 0x60000)
bool gCore0Alone = true;    // the game thread keeps core 0 to itself (Galaxy GXV_CORE0_ALONE; default ON here, there default off)
std::atomic<int> gProven{-1};
std::atomic<int> gLock{0};
// Single-atomic post-resume reprobe state machine (Galaxy memory.cpp):
// 0 = idle, 1 = worker running, 2 = worker running + rerun requested.
std::atomic<int> gReprobeState{0};
std::atomic<int> gConsecutiveReprobeFailures{0};

struct Core3Pin { SceUID tid; int fallback; };
Core3Pin gCore3Pins[16];
std::atomic<int> gCore3PinLock{0};

void NoteCore3Pin(int fallback) {
    const SceUID tid = sceKernelGetThreadId();
    while (gCore3PinLock.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(100);
    int slotFree = -1;
    bool known = false;
    for (int i = 0; i < 16; ++i) {
        if (gCore3Pins[i].tid == tid) { gCore3Pins[i].fallback = fallback; known = true; break; }
        if (!gCore3Pins[i].tid && slotFree < 0) slotFree = i;
    }
    if (!known && slotFree < 0) {
        /* Prune finished/dead thread IDs so stale movie/worker TIDs never block rescue (D60/D69). */
        for (int i = 0; i < 16; ++i) {
            SceKernelThreadInfo info{};
            info.size = sizeof(info);
            if (sceKernelGetThreadInfo(gCore3Pins[i].tid, &info) < 0) {
                gCore3Pins[i].tid = 0;
                gCore3Pins[i].fallback = 0;
                if (slotFree < 0) slotFree = i;
            }
        }
    }
    if (!known && slotFree >= 0) gCore3Pins[slotFree] = {tid, fallback};
    gCore3PinLock.store(0, std::memory_order_release);
}

int MoveCore3PinsOff() {
    int moved = 0;
    while (gCore3PinLock.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(100);
    for (int i = 0; i < 16; ++i) {
        if (!gCore3Pins[i].tid) continue;
        const int fb = gCore3Pins[i].fallback ? gCore3Pins[i].fallback : (kUser1 | kUser2);
        if (sceKernelChangeThreadCpuAffinityMask(gCore3Pins[i].tid, fb) >= 0) ++moved;
        gCore3Pins[i].tid = 0;
    }
    gCore3PinLock.store(0, std::memory_order_release);
    return moved;
}

const char* CfgGet(const char* key) { return melee_cfg_get(key); }

void ReadSwitchesOnce() {
    if (gSwitchesInit.load(std::memory_order_acquire) == 2) return;
    int expected = 0;
    if (!gSwitchesInit.compare_exchange_strong(expected, 1, std::memory_order_acq_rel, std::memory_order_acquire)) {
        while (gSwitchesInit.load(std::memory_order_acquire) != 2) sceKernelDelayThread(100);
        return;
    }
    gSwitches = ReadSwitches(CfgGet);
    // Melee defaults differ from Galaxy's where the work differs: audio mixer AND output may use core 3 (Galaxy: output only, mixer with
    // GXV_CORE3=1), movie decoders yes.  GXV_CORE3=0 (or core3=0) still turns every use off.
    const char* all = CfgGet("GXV_CORE3");
    if (!all) all = CfgGet("core3");
    const bool off = all && *all == '0';
    if (!off) {
        if (!CfgGet("GXV_CORE3_AUDIO")) gSwitches.core3Audio = 1;
        gCore3Thp = melee_cfg_int("core3_thp", 1) != 0;
        gCore3Dvd = melee_cfg_int("core3_dvd", 0) == 1;
        // Run vgx-finish on Core 3 by default when CapUnlocker proves Core 3 (core3_split=1; overridable via core3_split=0 in config.txt);
        // the skinning helper too (core3_skin=0 off); the second front end stays off by default (fe2_core=3 for experiments).
        gCore3Skin = melee_cfg_int("core3_skin", 1) == 1;
        gCore3Fe2 = melee_cfg_int("fe2_core", 0) == 3;
        gCore3AudioMix = melee_cfg_int("core3_audio_mix", 0) == 1;
        gSwitches.core3Split = melee_cfg_int("core3_split", 1) != 0;
    } else {
        gSwitches.core3Audio = 0; gSwitches.core3Split = false; gSwitches.core3Io = false;
        gCore3Thp = false; gCore3Dvd = false; gCore3Skin = false; gCore3Fe2 = false; gCore3AudioMix = false;
    }
    gCore0Alone = melee_cfg_int("core0_alone", 1) != 0;
    gSwitches.core0Alone = gCore0Alone;
    gAudioMixCore = melee_cfg_int("audio_mix_core", -1);
    if (gAudioMixCore < 0 || gAudioMixCore > 2) gAudioMixCore = -1;
    gSwitchesInit.store(2, std::memory_order_release);
}

bool RoleWantsCore3(MeleeRole role) {
    ReadSwitchesOnce();
    switch (role) {
    case MELEE_ROLE_AUDIO_MIX: return gAudioMixCore < 0 && gSwitches.core3Audio == 1 && gCore3AudioMix;
    case MELEE_ROLE_AUDIO_OUT: return gSwitches.core3Audio == 1 || gSwitches.core3Audio == 2;
    case MELEE_ROLE_MOVIE_DECODE: return gCore3Thp;
    case MELEE_ROLE_DVD: return gCore3Dvd;
    case MELEE_ROLE_SKIN: return gCore3Skin;
    case MELEE_ROLE_VGX_FINISH: return gSwitches.core3Split;
    case MELEE_ROLE_VGX_FE2: return gCore3Fe2;
    default: return false;
    }
}

// ---- the fourth core's proof: Galaxy's ProofApi, one slot ring so a late probe thread never writes into the next attempt's slot
struct ProofSlot {
    std::atomic<int> inUse{0}, done{0}, abort{0};
    int cpu = -1, mask = 0;
    unsigned long long wallUs = 0, cpuUs = 0;
};
constexpr unsigned kRing = 8u;
static_assert(kRing >= kBootProofTries, "one slot per attempt");
ProofSlot gRing[kRing];
unsigned gRingNext = 0;

bool ThreadCpuUs(unsigned long long& out) {
    SceKernelThreadInfo info{};
    info.size = sizeof(info);
    if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) < 0) return false;
    out = static_cast<unsigned long long>(info.runClocks);
    return true;
}
struct ProofClock {
    bool Read(unsigned long long& r) { return ThreadCpuUs(r); }
    unsigned long long Wall() { return sceKernelGetProcessTimeWide(); }
    bool Yield() { return sceKernelDelayThread(50) >= 0; }
};
int ProofMain(SceSize args, void* argp) {
    if (args < sizeof(ProofSlot*) || !argp) return 0;
    ProofSlot* slot = *static_cast<ProofSlot* const*>(argp);
    if (!slot) return 0;
    const int first = sceKernelGetCpuId();
    const int mask = sceKernelGetThreadCpuAffinityMask(sceKernelGetThreadId());
    unsigned long long cpu0 = 0, cpuUs = 0, wallUs = 0;
    const bool sampled = ThreadCpuUs(cpu0);
    const unsigned long long wall0 = sceKernelGetProcessTimeWide();
    unsigned long long wall = wall0;
    while (wall - wall0 < kProofSpinUs) {
        if (slot->abort.load(std::memory_order_relaxed)) {
            slot->inUse.store(0, std::memory_order_release);
            return 0;
        }
        wall = sceKernelGetProcessTimeWide();
    }
    ProofClock clock;
    const bool valid = sampled && FinishSample(clock, cpu0, wall0, cpuUs, wallUs);
    const int last = sceKernelGetCpuId();
    slot->mask = mask;
    slot->cpuUs = valid ? cpuUs : 0;
    slot->wallUs = wallUs;
    slot->cpu = first == last ? first : -1;
    slot->done.store(valid ? 1 : 0, std::memory_order_release);
    slot->inUse.store(0, std::memory_order_release);
    return 0;
}
struct ProofApi {
    ProofSlot* slot = nullptr;
    bool started = false;
    bool timedOut = false;
    int Create(int mask) {
        if (started) { slot = nullptr; started = false; }
        timedOut = false;
        if (!slot) {
            for (unsigned i = 0; i < kRing; ++i) {
                const unsigned idx = (gRingNext + i) & (kRing - 1u);
                if (gRing[idx].inUse.load(std::memory_order_acquire) == 0) {
                    slot = &gRing[idx];
                    gRingNext = (idx + 1u) & (kRing - 1u);
                    break;
                }
            }
            if (!slot) return -1;
            slot->done.store(0, std::memory_order_relaxed);
            slot->abort.store(0, std::memory_order_relaxed);
            slot->cpu = -1; slot->mask = 0; slot->wallUs = 0; slot->cpuUs = 0;
        }
        return sceKernelCreateThread("melee_core3_proof", &ProofMain, 0x10000100, 64 * 1024, 0, mask, nullptr);
    }
    int Change(int id, int mask) { return sceKernelChangeThreadCpuAffinityMask(id, mask); }
    int Start(int id) {
        if (!slot) return -1;
        started = true;
        timedOut = false;
        slot->inUse.store(1, std::memory_order_release);
        ProofSlot* p = slot;
        const int rc = sceKernelStartThread(id, sizeof(ProofSlot*), &p);
        if (rc < 0) slot->inUse.store(0, std::memory_order_release);
        return rc;
    }
    int Wait(int id, unsigned timeoutUs) {
        SceUInt timeout = timeoutUs;
        const int rc = sceKernelWaitThreadEnd(id, nullptr, &timeout);
        if (rc < 0) {
            timedOut = true;
            return rc;
        }
        return 0;
    }
    void Delete(int id) {
        if (timedOut) {
            timedOut = false;
            if (slot) slot->abort.store(1, std::memory_order_release);
#ifdef __vita__
            sceKernelChangeThreadPriority(id, 191);
#endif
            sceKernelChangeThreadCpuAffinityMask(id, 0x10000 | 0x20000 | 0x40000);
            SceUInt grace = 50000u;
            if (sceKernelWaitThreadEnd(id, nullptr, &grace) >= 0) {
                sceKernelDeleteThread(id);
                return;
            }
#ifdef __vita__
            SceKernelThreadInfo info{};
            info.size = sizeof(info);
            if (sceKernelGetThreadInfo(id, &info) >= 0 &&
                (info.status & (SCE_THREAD_DORMANT | SCE_THREAD_DEAD | SCE_THREAD_DELETED))) {
                sceKernelDeleteThread(id);
            }
#endif
            return;
        }
        sceKernelDeleteThread(id);
    }
    void Sleep(unsigned us) { sceKernelDelayThread(us); }
    bool Reported() { return slot && slot->done.load(std::memory_order_acquire) != 0; }
    int Cpu() { return slot ? slot->cpu : -1; }
    int Mask() { return slot ? slot->mask : 0; }
    unsigned long long SpinWallUs() { return slot ? slot->wallUs : 0; }
    unsigned long long SpinCpuUs() { return slot ? slot->cpuUs : 0; }
};

struct SelfKernel {
    int Set(int mask) { return sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), mask); }
    int Get() { return sceKernelGetThreadCpuAffinityMask(sceKernelGetThreadId()); }
};

int Prove() {
    int cached = gProven.load(std::memory_order_acquire);
    if (cached >= 0) return cached;
    while (gLock.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(100);
    int proven = gProven.load(std::memory_order_acquire);
    if (proven < 0) {
        ProofApi api;
        int tries = 0;
        unsigned low = 0;
        const Proof r = ProveBootCore(api, tries, low);
        proven = r.proven ? 1 : 0;
        melee_vita_log_boot("core3: fourth core %s (%s; cpu %d mask 0x%X share %u%% tries %d); on failure its threads run on cores 1+2", proven ? "available" : "not available",
                            r.why, r.cpu, static_cast<unsigned>(r.mask), r.sharePct, tries);
        gProven.store(proven, std::memory_order_release);
    }
    gLock.store(0, std::memory_order_release);
    return proven;
}

bool AnyRoleWantsCore3() {
    ReadSwitchesOnce();
    for (int r = 0; r < MELEE_ROLE_COUNT; ++r) {
        if (RoleWantsCore3(static_cast<MeleeRole>(r))) return true;
    }
    return false;
}

void RunOneCore3Reprobe() {
    if (!AnyRoleWantsCore3()) {
        while (gLock.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(100);
        gProven.store(0, std::memory_order_release);
        gLock.store(0, std::memory_order_release);
        (void) MoveCore3PinsOff();
        return;
    }

    while (gLock.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(100);
    ProofApi api;
    int tries = 0;
    Proof r = ProveSystemCoreRetry(api, &tries);
    gLock.store(0, std::memory_order_release);

    if (!r.proven && (r.lowShareOnly || r.waitRc < 0)) {
        /* Give wake-up / CapUnlocker contention 500 ms to settle before declaring Core 3 lost. */
        sceKernelDelayThread(500 * 1000);
        while (gLock.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(100);
        ProofApi retryApi;
        tries = 0;
        r = ProveSystemCoreRetry(retryApi, &tries);
        gLock.store(0, std::memory_order_release);
    }

    const int prev = gProven.load(std::memory_order_acquire);
    if (r.proven) {
        gConsecutiveReprobeFailures.store(0, std::memory_order_relaxed);
        gProven.store(1, std::memory_order_release);
        if (prev != 1) {
            melee_vita_log_info("cores: post-resume fourth core available (mask 0x80000)");
        }
        return;
    }

    const int fails = gConsecutiveReprobeFailures.fetch_add(1, std::memory_order_relaxed) + 1;
    /* Two probe timeouts 500 ms apart (waitRc < 0) mean Core 3 is not scheduling us:
     * move pinned threads off immediately rather than deferring to a second sleep/resume (C79). */
    const bool transient = r.lowShareOnly && r.waitRc >= 0;
    if (transient && fails < 2) {
        melee_vita_log_warn("cores: post-resume fourth core probe transient failure (%s); keeping core 3 for next resume", r.why);
        return;
    }

    gProven.store(0, std::memory_order_release);
    const int moved = MoveCore3PinsOff();
    if (prev != 0 || moved > 0) {
        melee_vita_log_warn("cores: post-resume fourth core unavailable (%s; falling back to helper cores, %d thread(s) moved off core 3)",
                            r.why, moved);
    }
}

int ReprobeThreadMain(SceSize, void*) {
    for (;;) {
        RunOneCore3Reprobe();
        int expected = 1;
        if (gReprobeState.compare_exchange_strong(expected, 0, std::memory_order_acq_rel, std::memory_order_acquire)) {
            break;
        }
        gReprobeState.store(1, std::memory_order_release);
    }
#ifdef __vita__
    return sceKernelExitDeleteThread(0);
#else
    return 0;
#endif
}

int HelpersMaskFor(MeleeRole role) {
    ReadSwitchesOnce();
    // Without the fourth core (or when a part is off) the helper threads share cores 1+2.  The clock-class threads follow ClockMask.
    if (role == MELEE_ROLE_CLOCK) return ClockMask(gSwitches);
    return HelperMask(gSwitches);
}

}  // namespace

extern "C" {

#ifndef MELEE_FPU_FZ_DEFAULT
#define MELEE_FPU_FZ_DEFAULT 1   // FPSCR FZ=1 + DN=1 on by default (verified bit-identical across 11/11 screenshots and 26/26 state hashes; config.txt fpu_fz=0 overrides)
#endif
int melee_fpu_fz = MELEE_FPU_FZ_DEFAULT;

void melee_cores_init(void) {
    ReadSwitchesOnce();
    // On vitaGL, the front-end split (vgx's GXV_SPLIT, default 1 on the Vita) is off by default: its finishing thread would share core 1 with the back end (the
    // bottleneck) and the front end waits for it at every picture's end (Melee FoD 4P: 42.8 -> 59.0 fps).  On direct-GXM (MP5_VITA_GXM=1), core 1 has 5-7 ms idle
    // headroom, so GXV_SPLIT=1 is on by default (config.txt fe_split=0 or GXV_SPLIT=0 disables it).
    {
#if defined(MP5_VITA_GXM) && MP5_VITA_GXM
        constexpr int kFeSplitDefault = 1;
#else
        constexpr int kFeSplitDefault = 0;
#endif
        const char* splitCfg = CfgGet("GXV_SPLIT");
        const int feSplit = melee_cfg_int("fe_split", kFeSplitDefault);
        if (!splitCfg) setenv("GXV_SPLIT", feSplit ? "1" : "0", 0);
        melee_vita_log_boot("[cores] front-end split %s",
                            splitCfg ? splitCfg
                                     : (feSplit ? "on (GXV_SPLIT=1)" : "off (GXV_SPLIT=0)"));
    }
    melee_fpu_fz = melee_cfg_int("fpu_fz", MELEE_FPU_FZ_DEFAULT) != 0;
    melee_fpu_thread_init();   // the calling (game) thread
}

int melee_cores_mask(MeleeRole role) {
    ReadSwitchesOnce();
    switch (role) {
    case MELEE_ROLE_GAME: return kUser0;
    case MELEE_ROLE_VGX_FRONT: return kUser2;
    case MELEE_ROLE_VGX_BACK: return kUser1;
    case MELEE_ROLE_VGX_FINISH: {
        // (On by default for direct-GXM; off by default for vitaGL unless GXV_SPLIT=1 / fe_split=1.)  The finishing thread belongs on the BACK END's core (core 1, GXV_SPLIT_CORE's default: it is the core with idle time, and the front end's own core
        // is the one the finisher exists to relieve).  SplitCore maps a request for core 0 (the game's) to core 1 when core 0 is alone and returns the core NUMBER;
        // this used to compare that number with 0 and so put the finisher on the front end's core 2 whenever core 0 was alone.
        const char* req = CfgGet("GXV_SPLIT_CORE");
        const int want = req && *req ? std::atoi(req) : 1;
        int core = SplitCore(gSwitches, want < 0 ? 1 : want > 2 ? 2 : want);
        if (core < 0 || core > 2) core = 1;
        return kUser0 << core;
    }
    case MELEE_ROLE_CLOCK:
        // Keep high-priority clock/power/pad threads off Core 1 (vgx-back bottleneck) on Core 2 by default;
        // explicit GXV_CLOCK_CORE=1|2 still overrides.
        if (gSwitches.clockCore) return ClockMask(gSwitches);
        return (gSwitches.helperCores || gSwitches.core0Alone) ? kUser2 : 0;
    case MELEE_ROLE_AUDIO_MIX:
        // The AX mixer may run on core 1 or 2, whichever is free (audio_mix_float=0: core 2 only, as before).  Core 2 is the front end's,
        // which the mixer (higher priority) stops for its ~2.5 ms each step; the back end's core has idle time in the heavy scenes.
        if (gAudioMixCore >= 0) return kUser0 << gAudioMixCore;
        if (gSwitches.helperCore) return HelpersMaskFor(role);
        if (!(gSwitches.helperCores || gSwitches.core0Alone)) return 0;
        return melee_cfg_int("audio_mix_float", 1) != 0 ? (kUser1 | kUser2) : kUser2;
    case MELEE_ROLE_DVD:
    case MELEE_ROLE_HELPER:
    case MELEE_ROLE_MOVIE_READ:
        // Keep DVD/helper/movie-read off Core 1 (vgx-back) onto Core 2 by default;
        // explicit GXV_HELPER_CORE=1|2 still overrides.
        if (gSwitches.helperCore) return HelpersMaskFor(role);
        return (gSwitches.helperCores || gSwitches.core0Alone) ? kUser2 : 0;
    default: return HelpersMaskFor(role);
    }
}

int melee_cores_priority(MeleeRole role) { return 0x10000100 + kRoles[role].prioOffset; }

int melee_cores_role_wants_core3(MeleeRole role) { return RoleWantsCore3(role) ? 1 : 0; }

/* Runs the fourth-core proof now if it has not run (a short-lived thread asks for mask 0x80000, spins 4 ms, must report cpu 3); 1 = proven.  Pins nothing. */
int melee_cores_probe_fourth(void) { return Prove() ? 1 : 0; }

int melee_cores_fourth_available(void) { return gProven.load(std::memory_order_acquire) == 1 ? 1 : 0; }

int melee_cores_place_self(MeleeRole role) {
    melee_fpu_thread_init();
    if (!RoleWantsCore3(role)) return 0;
    if (!Prove()) return 0;
    SelfKernel kernel;
    const int fallback = melee_cores_mask(role);
    const Placement p = PlaceOnSystemCore(kernel, fallback);
    if (p.onSystem) NoteCore3Pin(fallback);
    return p.mask;
}

void melee_vita_cores_on_resume(void) {
    if (gProven.load(std::memory_order_acquire) < 0) return;
    int st = gReprobeState.load(std::memory_order_acquire);
    for (;;) {
        if (st == 2) break;
        const int next = (st == 0) ? 1 : 2;
        if (gReprobeState.compare_exchange_weak(st, next, std::memory_order_acq_rel, std::memory_order_acquire)) {
            if (st == 0) {
                ReadSwitchesOnce();
                const int mask = HelperMask(gSwitches);
                const int aff = mask ? mask : (kUser1 | kUser2);
                const SceUID tid = sceKernelCreateThread("melee_core3_reprobe", &ReprobeThreadMain, 0x10000100, 64 * 1024, 0, aff, nullptr);
                if (tid < 0 || sceKernelStartThread(tid, 0, nullptr) < 0) {
                    if (tid >= 0) sceKernelDeleteThread(tid);
                    gReprobeState.store(0, std::memory_order_release);
                    melee_vita_log_warn("cores: post-resume fourth-core re-check could not start (thread 0x%08X); the previous core plan stays until the next resume", (unsigned) tid);
                }
            }
            break;
        }
    }
}

void mp5_vita_fastclock_on_resume(void) {
    port::NoteSteadyClockResume();
    port::ReseedSteadyClock();
}

const char* melee_cores_role_name(MeleeRole role) { return role < MELEE_ROLE_COUNT ? kRoles[role].name : "?"; }

void melee_cores_log_table(void (*emit)(const char* line)) {
    char line[96];
    for (int r = 0; r < MELEE_ROLE_COUNT; ++r) {
        const MeleeRole role = static_cast<MeleeRole>(r);
        std::snprintf(line, sizeof(line), "cores: %-12s mask 0x%05X prio %+d core3 %s", kRoles[r].name, static_cast<unsigned>(melee_cores_mask(role)),
                      kRoles[r].prioOffset, RoleWantsCore3(role) ? (melee_cores_fourth_available() ? "yes (proven)" : "wanted") : "no");
        emit(line);
    }
}

#ifdef __vita__
static int g_inTerminate = 0;
void mp5_heap_numbers(unsigned* used_kib, unsigned* free_kib) __attribute__((weak));   // vita_oom.cpp
static void VitaTerminateHandler() {
    if (__atomic_exchange_n(&g_inTerminate, 1, __ATOMIC_ACQ_REL)) {
        std::abort();
    }
    melee_vita_log_err("FATAL: std::terminate invoked (uncaught C++ failure or unjoined std::thread)");
    if (mp5_heap_numbers) {
        unsigned used = 0, freeKib = 0;
        mp5_heap_numbers(&used, &freeKib);
        melee_vita_log_err("FATAL: C heap at that moment: %u KiB used, %u KiB free", used, freeKib);
    }
    melee_vita_log_flush();
    std::abort();
}

void melee_vita_install_terminate_handler(void) {
    std::set_terminate(VitaTerminateHandler);
}
#endif

}  // extern "C"

// SPDX-License-Identifier: Unlicense (adapted from Galaxy Vita sampler30 / samp57, platform/src/port/sampler_vita.cpp) / GPL-3.0-or-later (MP5 parts)
// MP5 on-device PC sampler, test builds only (switches and output: vita_sampler.h).
//
// A sampler thread wakes about every MP5_SAMPLER_US and, for each target thread: reads its state (sceKernelGetThreadInfo); a thread that is not running is
// counted by its wait type; a running one is suspended (sceKernelSuspendThreadForVM), its registers read (sceKernelGetThreadContextForVM) and resumed; pc and
// lr go into the histogram of port/sampler_hist.h.  Between suspend and resume the sampler makes no other call.  The three ForVM calls need CapUnlocker
// (virtual-machine capability); without it they are refused: one log line, no sampling.  The register layout of the context buffer is undocumented, so at
// start the sampler finds it on a thread that spins in a known function (calibration).
// MP5 additions: the game-phase word (g_mp5_prof_phase, port/prof.h) is read at each sample of the "game" thread and stored in the wait-type field of the
// sample's meta word (kind 0 = running); the window opens N seconds after the first picture (or while overlay N runs); the GXM wait counters are logged with
// every dump.
// Credit: the idea (ForVM calls, calibration on a spinning thread, wait types for non-running threads) is from NFS Underground 2 Vita (MIT, src/platform/
// sampler.cpp, https://github.com/danos-x5/NFSUG2_VITA); new implementation, no code copied from it.
#include "vita_sampler.h"

#if defined(__vita__) && !defined(MELEE_VITA_RELEASE)

#include "port/sampler_ring.h"
#include "port/sampler_hist.h"
#include "../../include/port/prof_phase.h"   // (no -I for port/include on this target)
#include "vita_log.h"
#include "gxm_backend.h"
#include "../../include/port/perfwait.h"

#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/modulemgr.h>
#include <atomic>
#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
// Not in the SDK headers. SceThreadmgr / SceLibKernel exports; refused at run time without CapUnlocker.
int sceKernelSuspendThreadForVM(SceUID thid);
int sceKernelResumeThreadForVM(SceUID thid);
int sceKernelGetThreadContextForVM(SceUID thid, void* cpuRegisters, void* vfpRegisters);
}

namespace {
using namespace port::sampler;

enum State { kOff = 0, kStarting, kWaiting, kSampling, kDone, kFailed };
std::atomic<int> g_state{kOff};
std::atomic<bool> g_stop{false};

// ---- registered threads (any thread calls port_sampler_note_thread for itself) ----
struct Noted { std::atomic<SceUID> uid{0}; char label[24] = {}; };
Noted g_noted[kMaxSlots];
std::atomic<int> g_nNoted{0};

struct Config {
    bool game = true, vgx = true, all = false;
    int nExtra = 0;
    char extra[3][24] = {};
    uint32_t periodUs = kDefaultPeriodUs, atSec = 20, seconds = 30, dumpSecs = 10;
    int ovl = -1;
};
Config g_cfg;

// ---- the calibration (Galaxy's: find the pc / lr words of the context on a spinning thread) ----
constexpr uint32_t kCtxWords = 128;
alignas(8) uint32_t g_cpu[kCtxWords];
alignas(8) uint32_t g_vfp[kCtxWords];
uint32_t g_cpuBytes = 0, g_vfpBytes = 0;
int g_pcWord = -1, g_lrWord = -1;

std::atomic<bool> g_calSpin{true};
std::atomic<SceUID> g_calTid{-1};
__attribute__((noinline)) void CalSpin() {
    while (g_calSpin.load(std::memory_order_relaxed)) { __asm__ volatile("" ::: "memory"); }
}
__attribute__((noinline)) int CalEntry(SceSize, void*) {
    g_calTid.store(sceKernelGetThreadId(), std::memory_order_relaxed);
    CalSpin();
    __asm__ volatile("" ::: "memory");   // (a call, not a jump: lr in CalSpin points into this function)
    return 0;
}
bool Within(uint32_t word, uint32_t base, uint32_t size) { return ((word & ~1u) - base) < size; }

int GetContext(SceUID tid) {
    g_cpu[0] = g_cpuBytes;
    if (g_vfpBytes) g_vfp[0] = g_vfpBytes;
    return sceKernelGetThreadContextForVM(tid, g_cpu, g_vfpBytes ? g_vfp : nullptr);
}
int FindSizes(SceUID tid) {
    int r = -1;
    for (uint32_t vfp : {0u, 268u})
        for (uint32_t cpu = 4; cpu <= kCtxWords * 4; cpu += 4) {
            g_cpuBytes = cpu; g_vfpBytes = vfp;
            r = GetContext(tid);
            if (r >= 0) return r;
        }
    return r;
}

bool Calibrate() {
    SceUID tid = sceKernelCreateThread("mp5_samplecal", CalEntry, 0x10000100, 64 * 1024, 0, 0x20000 /* core 1 */, nullptr);
    if (tid < 0 || sceKernelStartThread(tid, 0, nullptr) < 0) {
        melee_vita_log_info("[sampler] calibration thread could not start (0x%08x); not sampling", static_cast<unsigned>(tid));
        if (tid >= 0) sceKernelDeleteThread(tid);
        return false;
    }
    for (int i = 0; i < 50 && g_calTid.load(std::memory_order_relaxed) < 0; ++i) sceKernelDelayThread(2000);
    sceKernelDelayThread(5000);
    const SceUID spinner = g_calTid.load(std::memory_order_relaxed);
    const uint32_t spin = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&CalSpin)) & ~1u;
    const uint32_t entry = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&CalEntry)) & ~1u;
    bool ok = false;
    const int s0 = spinner >= 0 ? sceKernelSuspendThreadForVM(spinner) : -1;
    if (s0 < 0) {
        melee_vita_log_info("[sampler] needs CapUnlocker (the ForVM calls were refused: 0x%08x); not sampling", static_cast<unsigned>(s0));
    } else {
        const int r = FindSizes(spinner);
        sceKernelResumeThreadForVM(spinner);
        if (r < 0) {
            melee_vita_log_info("[sampler] calibration failed: GetThreadContextForVM accepted no buffer size (last 0x%08x); not sampling", static_cast<unsigned>(r));
        } else {
            uint32_t seenPc = ~0u, seenLr = ~0u;
            int got = 0;
            for (int k = 0; k < 5; ++k) {
                if (sceKernelSuspendThreadForVM(spinner) < 0) break;
                const int rr = GetContext(spinner);
                sceKernelResumeThreadForVM(spinner);
                if (rr < 0) break;
                uint32_t pcMask = 0, lrMask = 0;
                for (uint32_t i = 1; i < g_cpuBytes / 4 && i < 32; ++i) {
                    // (CalEntry follows CalSpin at once: a 64-byte window took the return address, which points into CalEntry, for the pc)
                    if (Within(g_cpu[i], spin, entry > spin && entry - spin < 64 ? entry - spin : 64) && !Within(g_cpu[i], entry, 64)) pcMask |= 1u << i;
                    if (Within(g_cpu[i], entry, 256)) lrMask |= 1u << i;
                }
                seenPc &= pcMask; seenLr &= lrMask;
                ++got;
                sceKernelDelayThread(1500);
            }
            if (got == 5 && seenPc) {
                g_pcWord = __builtin_ctz(seenPc);
                seenLr &= ~(1u << g_pcWord);
                g_lrWord = seenLr ? __builtin_ctz(seenLr) : -1;
                ok = true;
                melee_vita_log_info("[sampler] calibrated (CapUnlocker is loaded): context cpu %u bytes, vfp %u bytes, pc word %d, lr word %d%s", g_cpuBytes, g_vfpBytes,
                                    g_pcWord, g_lrWord, g_lrWord < 0 ? " (lr not found: callers will be missing)" : "");
            } else {
                melee_vita_log_info("[sampler] calibration failed: no context word held the spinning thread's pc in 5 readings (%d read); not sampling", got);
            }
        }
    }
    g_calSpin.store(false, std::memory_order_relaxed);
    SceUInt timeout = 1000000;
    sceKernelWaitThreadEnd(spinner >= 0 ? spinner : tid, nullptr, &timeout);
    sceKernelDeleteThread(tid);
    return ok;
}

// ---- targets ----
Header g_hdr;                 // slots (uid, name, fails), layout
int g_gameSlot = -1;

int SlotFor(SceUID uid, const char* name) {
    for (int i = 0; i < kMaxSlots; ++i) if (g_hdr.slots[i].used && static_cast<SceUID>(g_hdr.slots[i].uid) == uid) return i;
    for (int i = 0; i < kMaxSlots; ++i) {
        if (g_hdr.slots[i].used) continue;
        g_hdr.slots[i].used = true;
        g_hdr.slots[i].uid = static_cast<uint32_t>(uid);
        snprintf(g_hdr.slots[i].name, sizeof g_hdr.slots[i].name, "%s", name);
        if (!strcmp(name, "game")) g_gameSlot = i;
        return i;
    }
    return -1;
}
void AddKernelNamed(const char* name, SceUID self) {
    SceKernelThreadInfo info;
    int misses = 0;
    for (SceUID uid = 0x40010001; uid < 0x40020000 && misses < 500; ++uid) {
        if (sceKernelGetThreadmgrUIDClass(uid) != SCE_KERNEL_TMID_Thread) { ++misses; continue; }
        memset(&info, 0, sizeof info);
        info.size = sizeof info;
        if (sceKernelGetThreadInfo(uid, &info) != 0) { ++misses; continue; }
        misses = 0;
        if (uid != self && !strcmp(info.name, name)) SlotFor(uid, name);
    }
}
void ResolveTargets(bool scanKernel) {
    const SceUID self = sceKernelGetThreadId();
    const int n = g_nNoted.load(std::memory_order_acquire);
    for (int i = 0; i < n && i < kMaxSlots; ++i) {
        const SceUID uid = g_noted[i].uid.load(std::memory_order_acquire);
        if (!uid || uid == self) continue;
        const char* l = g_noted[i].label;
        bool want = g_cfg.all || (g_cfg.game && !strcmp(l, "game")) || (g_cfg.vgx && !strncmp(l, "vgx", 3));
        for (int k = 0; k < g_cfg.nExtra; ++k) if (!strcmp(l, g_cfg.extra[k])) want = true;
        if (want) SlotFor(uid, l);
    }
    if (scanKernel) for (int k = 0; k < g_cfg.nExtra; ++k) AddKernelNamed(g_cfg.extra[k], self);
}

// ---- the histogram and the dumps ----
constexpr uint32_t kHistCap = 32768;   // entries (512 KiB), a power of two
Hist g_hist;
struct SlotHold { uint32_t us = 0, stops = 0, maxUs = 0, fails = 0; };
SlotHold g_slotHold[kMaxSlots];
uint32_t g_runSamples = 0, g_waitSamples = 0, g_phaseSamples[PROF_N + 1];
uint32_t g_binIndex = 0, g_textBase = 0, g_textSize = 0, g_consecutiveFails = 0;
uint64_t g_busyUs = 0;
Mp5GxmWait g_gxmPrev;

void FindText() {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&FindText));
    SceUID ids[64];
    SceSize n = 64;
    if (sceKernelGetModuleList(0xFF, ids, &n) < 0) return;
    for (SceSize i = 0; i < n; ++i) {
        SceKernelModuleInfo mi;
        memset(&mi, 0, sizeof mi);
        mi.size = sizeof mi;
        if (sceKernelGetModuleInfo(ids[i], &mi) < 0) continue;
        for (int s = 0; s < 4; ++s) {
            const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mi.segments[s].vaddr));
            if (mi.segments[s].memsz && me - base < mi.segments[s].memsz) { g_textBase = base; g_textSize = mi.segments[s].memsz; return; }
        }
    }
}

void DumpBin(uint64_t openedUs, uint64_t intervalStartUs, bool last) {
    const uint64_t now = sceKernelGetProcessTimeWide();
    BinHeader h;
    memset(&h, 0, sizeof h);
    memcpy(h.magic, "GXVSAMP1", 8);
    h.version = 1;
    h.periodUs = g_cfg.periodUs;
    h.intervalMs = static_cast<uint32_t>((now - intervalStartUs) / 1000);
    h.windowMs = static_cast<uint32_t>((now - openedUs) / 1000);
    h.textBase = g_textBase; h.textSize = g_textSize;
    h.anchorAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&port_sampler_boot)) & ~1u;
    h.runSamples = g_runSamples; h.waitSamples = g_waitSamples;
    h.pcWord = static_cast<uint32_t>(g_pcWord); h.lrWord = static_cast<uint32_t>(g_lrWord);
    snprintf(h.stage, sizeof h.stage, "ovl%d", PortProfOvl());
    snprintf(h.anchorName, sizeof h.anchorName, "port_sampler_boot");
    uint32_t failed = 0;
    for (int i = 0; i < kMaxSlots; ++i) {
        BinSlot& b = h.slots[i];
        b.used = g_hdr.slots[i].used; b.uid = g_hdr.slots[i].uid;
        snprintf(b.name, sizeof b.name, "%s", g_hdr.slots[i].name);
        b.stops = g_slotHold[i].stops; b.holdUs = g_slotHold[i].us; b.holdMaxUs = g_slotHold[i].maxUs; b.fails = g_slotHold[i].fails;
        failed += g_slotHold[i].fails;
    }
    h.failed = failed;
    char path[64] = "";
    bool wrote = false;
    for (int tries = 0; tries < 1000 && !wrote; ++tries) {   // (the first free number: a new run does not overwrite the last one's files)
        snprintf(path, sizeof path, "ux0:data/mp5/sampler-%u.bin", ++g_binIndex);
        if (FILE* t = fopen(path, "rb")) { fclose(t); continue; }
        h.index = g_binIndex;
        if (FILE* f = fopen(path, "wb")) { wrote = WriteBin(f, h, g_hist); wrote = (fclose(f) == 0) && wrote; }
        break;
    }
    const uint64_t spanUs = now - intervalStartUs ? now - intervalStartUs : 1;
    melee_vita_log_info("[sampler] bin #%u%s: %s, %u ms, ovl%d, %u run + %u wait samples, %u distinct, %u dropped, %u failed, text base 0x%08x anchor 0x%08x",
                        h.index, last ? " (last)" : "", wrote ? path : "NOT WRITTEN", h.intervalMs, PortProfOvl(), g_runSamples, g_waitSamples, g_hist.Used(), g_hist.Dropped(), failed, h.textBase, h.anchorAddr);
    // the game-phase split of the game thread's running samples (ids: port/prof.h ProfPhase; 0 = outside every phase)
    char ph[400];
    int o = snprintf(ph, sizeof ph, "[sampler] game-thread phases (samples):");
    for (int i = 0; i <= PROF_N && o < static_cast<int>(sizeof ph) - 24; ++i) if (g_phaseSamples[i]) o += snprintf(ph + o, sizeof ph - o, " %d=%u", i, g_phaseSamples[i]);
    melee_vita_log_info("%s", ph);
    char ov[600];
    o = snprintf(ov, sizeof ov, "[sampler] overhead: sampler busy %.1f%% of %u ms;", 100.0 * double(g_busyUs) / double(spanUs), h.intervalMs);
    for (int i = 0; i < kMaxSlots && o < static_cast<int>(sizeof ov) - 120; ++i) {
        if (!g_hdr.slots[i].used || !g_slotHold[i].stops) continue;
        o += snprintf(ov + o, sizeof ov - o, " %s: %u stops avg %u us max %u us stopped %.2f%%;", g_hdr.slots[i].name, g_slotHold[i].stops, g_slotHold[i].us / g_slotHold[i].stops,
                      g_slotHold[i].maxUs, 100.0 * double(g_slotHold[i].us) / double(spanUs));
    }
    melee_vita_log_info("%s", ov);
    // GXM wait counters (deltas over the interval): the render thread waiting for the oldest frame in flight, and full idles (sceGxmFinish + display queue)
    Mp5GxmWait w;
    mp5_gxm_wait_counters(&w);
    melee_vita_log_info("[sampler] gxm waits this interval: fence %u waits %u us (max %u us), idle %u waits %u us, frames %u (of the interval's %u ms)",
                        w.fence_waits - g_gxmPrev.fence_waits, w.fence_us - g_gxmPrev.fence_us, w.fence_max_us, w.idle_waits - g_gxmPrev.idle_waits, w.idle_us - g_gxmPrev.idle_us,
                        w.frames - g_gxmPrev.frames, h.intervalMs);
    g_gxmPrev = w;
    g_hist.Clear();
    for (int i = 0; i < kMaxSlots; ++i) g_slotHold[i] = SlotHold();
    memset(g_phaseSamples, 0, sizeof g_phaseSamples);
    g_runSamples = g_waitSamples = 0;
    g_busyUs = 0;
}

void SampleOne(int slot, SceUID uid) {
    SceKernelThreadInfo info;
    info.size = sizeof info;
    if (sceKernelGetThreadInfo(uid, &info) < 0) { ++g_hdr.slots[slot].fails; ++g_consecutiveFails; return; }
    if (info.status & (SCE_THREAD_DORMANT | SCE_THREAD_DEAD | SCE_THREAD_DELETED | SCE_THREAD_STANDBY)) return;
    if (!(info.status & SCE_THREAD_RUNNING)) {
        const uint32_t waitKind = (info.status & SCE_THREAD_READY) ? 0xFFFFu : info.waitType;
        const uint32_t waitKey = (info.status & SCE_THREAD_READY) ? 0u : static_cast<uint32_t>(info.waitId);
        g_hist.Add(waitKey, 0, MakeTag(static_cast<uint32_t>(slot), kWait, waitKind));
        ++g_waitSamples;
        return;
    }
    const uint64_t t0 = sceKernelGetProcessTimeWide();
    if (sceKernelSuspendThreadForVM(uid) < 0) { ++g_hdr.slots[slot].fails; ++g_consecutiveFails; return; }
    const int r = GetContext(uid);
    int resume = sceKernelResumeThreadForVM(uid);
    for (int tries = 0; resume < 0 && tries < 5; ++tries) resume = sceKernelResumeThreadForVM(uid);   // (a thread left suspended would stop the game)
    const uint32_t hold = static_cast<uint32_t>(sceKernelGetProcessTimeWide() - t0);
    g_slotHold[slot].us += hold; ++g_slotHold[slot].stops;
    if (hold > g_slotHold[slot].maxUs) g_slotHold[slot].maxUs = hold;
    if (r < 0) { ++g_hdr.slots[slot].fails; ++g_slotHold[slot].fails; ++g_consecutiveFails; return; }
    g_consecutiveFails = 0;
    const uint32_t pc = g_cpu[g_pcWord], lr = g_lrWord >= 0 ? g_cpu[g_lrWord] : 0;
    // the game-phase word is read right after the resume: the game thread moves on during the few microseconds, an error of one phase edge at most
    const uint32_t phase = slot == g_gameSlot ? g_mp5_prof_phase : 0;
    g_hist.Add(pc, lr, MakeTag(static_cast<uint32_t>(slot), kRun, phase));
    if (slot == g_gameSlot) ++g_phaseSamples[phase > PROF_N ? PROF_N : phase];
    ++g_runSamples;
}

int SamplerMain(SceSize, void*) {
    if (!Calibrate()) { g_state.store(kFailed); return sceKernelExitDeleteThread(0); }
    BinEntry* histStore = static_cast<BinEntry*>(malloc(sizeof(BinEntry) * kHistCap));
    if (!histStore) { melee_vita_log_info("[sampler] no memory for the histogram; not sampling"); g_state.store(kFailed); return sceKernelExitDeleteThread(0); }
    g_hist.Init(histStore, kHistCap);
    FindText();
    g_state.store(kWaiting);
    melee_vita_log_info("[sampler] armed: period %u us, window %u s after %u s of play%s, dumps every %u s, text base 0x%08x", g_cfg.periodUs, g_cfg.seconds, g_cfg.atSec,
                        g_cfg.ovl >= 0 ? " (only while the chosen overlay runs)" : "", g_cfg.dumpSecs, g_textBase);
    // wait for the first picture, then AT_SEC (and the overlay, when one is chosen)
    uint64_t firstFrameUs = 0;
    for (;;) {
        if (g_stop.load(std::memory_order_relaxed)) break;
        sceKernelDelayThread(20000);
        const uint64_t now = sceKernelGetProcessTimeWide();
        if (!firstFrameUs) { if (PortProfOvl() >= 0) firstFrameUs = now; else continue; }
        if (now - firstFrameUs < static_cast<uint64_t>(g_cfg.atSec) * 1000000u) continue;
        if (g_cfg.ovl >= 0 && PortProfOvl() != g_cfg.ovl) continue;
        break;
    }
    if (!g_stop.load(std::memory_order_relaxed)) {
        const int startOvl = PortProfOvl();
        ResolveTargets(true);
        int nSlots = 0;
        for (int i = 0; i < kMaxSlots; ++i) nSlots += g_hdr.slots[i].used;
        melee_vita_log_info("[sampler] window opens in ovl%d (%d thread(s))", startOvl, nSlots);
        mp5_gxm_wait_counters(&g_gxmPrev);
        g_state.store(kSampling);
        const uint64_t t0 = sceKernelGetProcessTimeWide();
        const uint64_t maxUs = static_cast<uint64_t>(g_cfg.seconds) * 1000000u;
        const char* reason = "seconds";
        uint64_t next = t0, lastResolve = t0, lastDump = t0;
        for (;;) {
            if (g_stop.load(std::memory_order_relaxed)) { reason = "shutdown"; break; }
            if (g_cfg.ovl >= 0 && PortProfOvl() != g_cfg.ovl) { reason = "overlay-change"; break; }
            uint64_t now = sceKernelGetProcessTimeWide();
            if (now - t0 >= maxUs) break;
            if (now - lastResolve >= 2000000u) { ResolveTargets(true); lastResolve = now; }
            else if (now - lastResolve >= 250000u) { ResolveTargets(false); lastResolve = now; }
            const uint64_t passStart = now;
            for (int i = 0; i < kMaxSlots; ++i) if (g_hdr.slots[i].used) SampleOne(i, static_cast<SceUID>(g_hdr.slots[i].uid));
            g_busyUs += sceKernelGetProcessTimeWide() - passStart;
            if (g_cfg.dumpSecs && sceKernelGetProcessTimeWide() - lastDump >= static_cast<uint64_t>(g_cfg.dumpSecs) * 1000000u) {
                DumpBin(t0, lastDump, false);
                lastDump = sceKernelGetProcessTimeWide();
                next = lastDump;
            }
            if (g_consecutiveFails >= 200) { reason = "failures"; break; }
            next += g_cfg.periodUs;
            now = sceKernelGetProcessTimeWide();
            uint64_t wait = next > now ? next - now : 0;
            if (wait > g_cfg.periodUs) wait = g_cfg.periodUs;
            if (next + 20 * static_cast<uint64_t>(g_cfg.periodUs) < now) next = now;
            sceKernelDelayThread(static_cast<SceUInt>(wait < 50 ? 50 : wait));
        }
        DumpBin(t0, lastDump, true);
        melee_vita_log_info("[sampler] window closed: %s", reason);
    } else {
        melee_vita_log_info("[sampler] stopped before the window opened");
    }
    free(histStore);
    g_state.store(kDone);
    return sceKernelExitDeleteThread(0);
}

void AtExit() {
    if (g_state.load() != kSampling && g_state.load() != kWaiting) return;
    g_stop.store(true);
    for (int i = 0; i < 300 && g_state.load() != kDone; ++i) sceKernelDelayThread(10000);
}

const char* Env(const char* k) { const char* v = getenv(k); return v && *v ? v : nullptr; }

// ---- MP5_PERF: the vgx threads' part of the once-per-second "[perf]" line (port/prof.c prints it) ----
struct PerfPrev { uint64_t run = 0; bool have = false; };
PerfPrev g_perfRun[kMaxSlots];
uint32_t g_perfWaitPrev[PW_N];
Mp5GxmWait g_perfGxmPrev;
int64_t g_perfFinWaitPrev = 0;

}  // namespace

namespace vgx { namespace split { void Counters(int64_t& finisherCpuUs, int64_t& playerWaitNs, uint32_t& frames); } }

// CPU per thread (kernel runClocks, ms per step; the kernel brings it up to date when a thread leaves its core) and the vgx threads' waits.
extern "C" void port_perf_threads(char* out, unsigned cap, unsigned steps) {
    if (!cap) return;
    out[0] = 0;
    if (!steps) return;
    const double k = 1.0 / (1000.0 * steps);
    unsigned o = 0;
    auto put = [&](const char* fmt, const char* s, double v) {
        if (o + 1 >= cap) return;
        const int w = snprintf(out + o, cap - o, fmt, s, v);
        if (w > 0) o += static_cast<unsigned>(w) < cap - o ? static_cast<unsigned>(w) : cap - o - 1;
    };
    const int n = g_nNoted.load(std::memory_order_acquire);
    for (int i = 0; i < n && i < kMaxSlots; ++i) {
        const SceUID uid = g_noted[i].uid.load(std::memory_order_acquire);
        if (!uid) continue;
        SceKernelThreadInfo info;
        memset(&info, 0, sizeof info);
        info.size = sizeof info;
        if (sceKernelGetThreadInfo(uid, &info) < 0) continue;
        const uint64_t run = static_cast<uint64_t>(info.runClocks);
        if (g_perfRun[i].have) put(" %s-cpu=%.2f", g_noted[i].label, static_cast<double>(run - g_perfRun[i].run) * k);
        g_perfRun[i].run = run;
        g_perfRun[i].have = true;
    }
    uint32_t d[PW_N];
    for (int i = PW_GAME_N; i < PW_N; ++i) {
        const uint32_t v = __atomic_load_n(&g_port_perf_us[i], __ATOMIC_RELAXED);
        d[i] = v - g_perfWaitPrev[i];
        g_perfWaitPrev[i] = v;
    }
    int64_t finCpu = 0, finWaitNs = 0;
    uint32_t finFrames = 0;
    vgx::split::Counters(finCpu, finWaitNs, finFrames);
    Mp5GxmWait w;
    mp5_gxm_wait_counters(&w);
    put(" |%s fe-wait-input=%.2f", "", d[PW_FE_IN] * k);
    put("%s fe-wait-backend=%.2f", "", d[PW_FE_BUF] * k);
    put("%s fe-wait-finisher=%.2f", "", static_cast<double>(finWaitNs - g_perfFinWaitPrev) / 1000.0 * k);
    put("%s be-wait-input=%.2f", "", d[PW_BE_IN] * k);
    put("%s be-wait-gpu=%.2f", "", ((w.fence_us - g_perfGxmPrev.fence_us) + (w.idle_us - g_perfGxmPrev.idle_us)) * k);
    g_perfFinWaitPrev = finWaitNs;
    g_perfGxmPrev = w;
}

extern "C" void port_sampler_note_thread(const char* label) {
    if (!label) return;
    const SceUID me = sceKernelGetThreadId();
    const int n = g_nNoted.load(std::memory_order_acquire);
    for (int i = 0; i < n && i < kMaxSlots; ++i) if (g_noted[i].uid.load(std::memory_order_acquire) == me) return;
    const int i = g_nNoted.fetch_add(1, std::memory_order_acq_rel);
    if (i >= kMaxSlots) return;
    snprintf(g_noted[i].label, sizeof g_noted[i].label, "%s", label);   // (spaces become the file's field separator: keep it one word)
    for (char* p = g_noted[i].label; *p; ++p) if (*p == ' ') *p = '-';
    g_noted[i].uid.store(me, std::memory_order_release);
}

extern "C" void port_sampler_boot(void) {
    port_sampler_note_thread("game");   // (the main thread is the game thread; registered even when the sampler is off: one slot, a few instructions)
    const char* on = Env("MP5_SAMPLER");
    if (!on || *on != '1') return;
    Config& c = g_cfg;
    c.game = c.vgx = c.all = false;
    const char* th = Env("MP5_SAMPLER_THREADS");
    if (!th) th = "game,vgx";
    while (*th) {
        while (*th == ',' || *th == ' ') ++th;
        const char* b = th;
        while (*th && *th != ',') ++th;
        size_t n = static_cast<size_t>(th - b);
        while (n && b[n - 1] == ' ') --n;
        if (!n) continue;
        if (n == 4 && !strncmp(b, "game", 4)) c.game = true;
        else if (n == 3 && !strncmp(b, "vgx", 3)) c.vgx = true;
        else if (n == 3 && !strncmp(b, "all", 3)) c.all = true;
        else if (c.nExtra < 3 && n < sizeof c.extra[0]) { memcpy(c.extra[c.nExtra], b, n); c.extra[c.nExtra][n] = 0; ++c.nExtra; }
    }
    if (!c.game && !c.vgx && !c.all && !c.nExtra) c.game = true;
    // 4000 us by default (250 Hz): four threads at 1 kHz stop each of them about 1000 times a second, several percent of the frame
    c.periodUs = Env("MP5_SAMPLER_US") ? ParsePeriod(Env("MP5_SAMPLER_US")) : 4000u;
    if (const char* v = Env("MP5_SAMPLER_AT_SEC")) c.atSec = static_cast<uint32_t>(strtoul(v, nullptr, 10));
    if (const char* v = Env("MP5_SAMPLER_SEC")) { const uint32_t s = ParseSeconds(v); if (s) c.seconds = s; }
    if (const char* v = Env("MP5_SAMPLER_DUMP_SECS")) c.dumpSecs = ParseDumpSecs(v);
    if (const char* v = Env("MP5_SAMPLER_OVL")) c.ovl = atoi(v);
    g_state.store(kStarting);
    SceUID tid = sceKernelCreateThread("mp5_sampler", SamplerMain, 0x60, 128 * 1024, 0, 0x60000 /* cores 1 and 2 */, nullptr);
    if (tid < 0 || sceKernelStartThread(tid, 0, nullptr) < 0) {
        if (tid >= 0) sceKernelDeleteThread(tid);
        melee_vita_log_info("[sampler] the sampler thread could not start (0x%08x); not sampling", static_cast<unsigned>(tid));
        g_state.store(kFailed);
        return;
    }
    atexit(AtExit);
    melee_vita_log_info("[sampler] MP5_SAMPLER=1: calibrating");
}

#else  // release builds and non-Vita hosts: empty stubs (no strings)
extern "C" void port_sampler_boot(void) {}
extern "C" void port_sampler_note_thread(const char*) {}
#endif

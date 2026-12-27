// GXV_JOBSHARE: independent pieces of the finishing thread's work, taken by whichever thread has nothing better to do.
//
// The operations of the front-end split stay one ordered stream with one runner (vgx_fesplit.cpp). What is independent in it (the vertex decode of a draw: it
// reads the game's arrays and writes that draw's own room in the arena; the copy of a cached list's vertices) is also put into a ring of jobs when the
// player sends it. A job is run once, by whoever claims it first:
//   - the runner, when it reaches the job's operation and nobody has it (then everything is as without the switch);
//   - the player (front end, core 2) where it would wait: at the draw-done and the picture's end;
//   - the game thread (core 0) where it is blocked on the front end: it waits for exactly this work;
//   - the back end (core 1) while it has no picture to draw.
// The last two are never kept from their own work for longer than one job (a draw's decode, tens of microseconds). The results are used in the stream's
// order: the runner does not pass the operation before the job is done, and takes the job's results (the box, the counts) there. So what reaches the back end is the
// same whoever ran what.
// No kernel call is made to hand a job over: a thread that waits looks at the ring before it sleeps, and sleeps shorter while a picture is being made
// (kNapUs). The ring's lines move between the cores only when a job is claimed.
//   GXV_JOBSHARE=1 (default) on; 0 off.  GXV_JOBSHARE_WHO=<mask> who may help: 1 the player, 2 the game thread, 4 the back end (default 7).
//   GXV_JOBSHARE_COPY=1 (default) the back end's copy of a picture's vertices to the GPU's memory is shared likewise, in pieces (SharedCopy); 0 off.
//   GXV_JOBSHARE_TEST=<n>: n more threads that take jobs all the time (host tests).
//   Every 600 pictures one line: "jobshare: ..." with the vertices each thread did.
#pragma once
#include <atomic>
#include <cstdint>

namespace vgx {
namespace share {
enum Who : int { FINISHER = 0, PLAYER = 1, GAME = 2, BACKEND = 3, TESTER = 4, WHO = 5 };
constexpr uint32_t kNone = ~0u;
constexpr uint32_t kNapUs = 200, kIdleNapUs = 1000;
struct Job;
using JobFn = void (*)(Job&);
struct alignas(64) Job {
    std::atomic<uint32_t> st{0}; // 0 nothing, 1 waiting, 2 being done, 3 done
    JobFn fn = nullptr;
    uint32_t dst = 0, src = 0, arg = 0, n = 0; // (addresses: a 32-bit process; see Fits)
    uint32_t oob = 0, boxed = 0;               // results
    float box[6];
};
#if defined(VGX_CLONE_B)
constexpr bool kFits = false; // (GXV_FE_TWOCORE's second worker sends no such work)
#elif defined(VGX_JOBSHARE_LOWMEM) // (the 64-bit ThreadSanitizer test: its buffers are below 4 GiB)
constexpr bool kFits = true;
#else
constexpr bool kFits = sizeof(void*) == 4;
#endif
bool On();                       // GXV_JOBSHARE
bool Helps(Who w);               // ... and that thread may
bool Active();                   // jobs were put out in the picture being made
bool RunOne(Who w);              // does one waiting job, if there is one
bool HelpCopy();                 // one piece of the back end's copy (SharedCopy), if one is open; for a thread that has nothing else at all
// (player) puts a job out; kNone: the ring is full (the caller sends the work as an operation of its own)
uint32_t Add(JobFn fn, uint32_t dst, uint32_t src, uint32_t arg, uint32_t n);
Job& Need(uint32_t at);          // (the operations' runner, in order) the job is done when this returns
void Release(uint32_t at);       // (the runner) its results were taken
bool Settled();                  // (player) nothing put out is unfinished
void Settle();                   // (player) every job put out so far is done
// (back end) copy(dst, src, bytes) in pieces, by this thread and any that waits; returns when all of it is done. One at a time.
void SharedCopy(void* dst, const void* src, uint32_t bytes, void (*copy)(void*, const void*, uint32_t));
void PictureDone();              // (player, everything is done) counters
} // namespace share
} // namespace vgx

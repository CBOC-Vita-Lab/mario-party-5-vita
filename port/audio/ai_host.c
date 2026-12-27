/* MP5 native port: Dolphin AI (audio interface) for the host/Vita build.
 *
 * On the console MusyX owns the AI DMA: it double-buffers 5 ms of 32 kHz stereo PCM and its DMA-done interrupt runs the
 * MusyX service; msm chains its own callback in front (msmSysServer) via AIRegisterDMACallback. Here the native MusyX is
 * pulled by the mixer (port_audio.c), so this layer only provides:
 *   - AIInit: brings up the mixer/sink (idempotent)
 *   - AIRegisterDMACallback: the callback is run once per 5 ms cycle by the mixer. The "previous" callback returned to the
 *     first registrant is a no-op (on the console it is MusyX's own DMA service, already covered by sndPCRender).
 *   - AIInitDMA/AIStartDMA: a game-supplied DMA buffer (THPSimple's movie audio, big-endian S16 stereo, 32 kHz) is added to
 *     the mixed output, 5 ms per cycle, looping like the hardware until a new AIInitDMA.
 * Replaces the AI* stubs in runtime/misc_stub.c (remove those when linking mp5_audio). */
#include <stdint.h>
#include <string.h>
#include <dolphin.h>
#include "port_audio.h"

static AIDCallback s_cb;
static int s_cb_registered;
static u32 s_dma_addr, s_dma_len, s_dma_pos;
static BOOL s_dma_on;
static u32 s_dsp_rate = 32000, s_stream_rate = 32000;
static u32 s_stream_state, s_stream_trigger, s_stream_count;
static u8 s_vol_l, s_vol_r;
static AISCallback s_stream_cb;

static void ai_noop(void) {}

void AIInit(u8 *stack)
{
    (void)stack;
    port_audio_init();
}
BOOL AICheckInit(void) { return port_audio_is_init(); }
void AIReset(void) {}

AIDCallback AIRegisterDMACallback(AIDCallback cb)
{
    AIDCallback old;
    /* the callback runs on the mixer: after this returns, the old one is no longer running (THP frees its buffers next) */
    port_audio_lock();
    old = s_cb_registered ? s_cb : ai_noop;
    s_cb = cb;
    s_cb_registered = 1;
    port_audio_unlock();
    return old == NULL ? NULL : old;
}

void AIInitDMA(u32 addr, u32 len) { port_audio_lock(); s_dma_addr = addr; s_dma_len = len & ~0x1Fu; s_dma_pos = 0; port_audio_unlock(); }
void AIStartDMA(void) { port_audio_lock(); s_dma_on = TRUE; port_audio_unlock(); }
void AIStopDMA(void) { port_audio_lock(); s_dma_on = FALSE; port_audio_unlock(); }
BOOL AIGetDMAEnableFlag(void) { return s_dma_on; }
u32 AIGetDMAStartAddr(void) { return s_dma_addr; }
u32 AIGetDMALength(void) { return s_dma_len; }
u32 AIGetDMABytesLeft(void) { return s_dma_len > s_dma_pos ? s_dma_len - s_dma_pos : 0; }
u32 AIGetDSPSampleRate(void) { return s_dsp_rate; }
void AISetDSPSampleRate(u32 rate) { s_dsp_rate = rate; }
AISCallback AIRegisterStreamCallback(AISCallback cb) { AISCallback o = s_stream_cb; s_stream_cb = cb; return o; }
u32 AIGetStreamSampleCount(void) { return s_stream_count; }
void AIResetStreamSampleCount(void) { s_stream_count = 0; }
void AISetStreamTrigger(u32 t) { s_stream_trigger = t; }
u32 AIGetStreamTrigger(void) { return s_stream_trigger; }
void AISetStreamPlayState(u32 s) { s_stream_state = s; }
u32 AIGetStreamPlayState(void) { return s_stream_state; }
void AISetStreamSampleRate(u32 r) { s_stream_rate = r; }
u32 AIGetStreamSampleRate(void) { return s_stream_rate; }
void AISetStreamVolLeft(u8 v) { s_vol_l = v; }
void AISetStreamVolRight(u8 v) { s_vol_r = v; }
u8 AIGetStreamVolLeft(void) { return s_vol_l; }
u8 AIGetStreamVolRight(void) { return s_vol_r; }

/* one 5 ms cycle: mix the DMA buffer (if any), then the DMA-done callback */
void port_ai_tick(int16_t *pcm, uint32_t frames)
{
    if (s_dma_on && s_dma_len >= 4 && s_dma_addr) {
        const u8 *src = (const u8 *)(uintptr_t)s_dma_addr;
        uint32_t i;
        for (i = 0; i < frames * 2; i++) {
            int32_t v = (int16_t)((src[s_dma_pos] << 8) | src[s_dma_pos + 1]);
            v += pcm[i];
            pcm[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
            s_dma_pos += 2;
            if (s_dma_pos >= s_dma_len) s_dma_pos = 0;
        }
    }
    if (s_cb) s_cb();
}

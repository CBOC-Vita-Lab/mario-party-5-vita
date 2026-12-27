/* MP5 native port: audio output.
 *
 * The native MusyX (AxioDL, third_party/musyx) renders 32 kHz interleaved stereo S16 PCM on request (sndPCRender), exactly the
 * GameCube's rate. The mixer here pulls that PCM in 5 ms cycles (160 frames, the GameCube's AI DMA period), calls the AI DMA
 * callback registered by msm once per cycle (msm's service clock: music/SE/stream fades and DVD stream feeding), and hands the
 * PCM to a `port_audio_sink`. Sinks:
 *   - null:  discards (default on the host)
 *   - wav:   writes a 16-bit stereo WAV file (host: MP5_AUDIO_DUMP=<file>)
 *   - Vita:  to be added in port/vita (SceAudio at 48 kHz: resample 32 kHz -> 48 kHz inside the sink's write(), or into a ring
 *            buffer that the SceAudio thread drains; pump from the game thread so msm/MusyX state needs no extra locking).
 *
 * Driving it: call port_audio_frame() once per video frame (60 Hz; it renders 32000/60 frames on average, exactly
 * 200 cycles per 60 frames), or port_audio_pump(frames) for an arbitrary amount (a real-time audio thread on the Vita).
 * All calls must come from one thread (or be externally serialised) because msm and MusyX state are not locked against the
 * pump (the GameCube ran the callback in interrupt context and used OSDisableInterrupts around msm calls). */
#ifndef PORT_AUDIO_H
#define PORT_AUDIO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_AUDIO_RATE 32000       /* GameCube DSP rate */
#define PORT_AUDIO_CHANNELS 2
#define PORT_AUDIO_CYCLE_FRAMES 160 /* 5 ms: one AI DMA period */

typedef struct port_audio_sink {
    const char *name;
    /* returns 0 on success */
    int (*open)(void *user, uint32_t rate, uint32_t channels);
    /* interleaved S16 (native endian), frames * channels samples; never called before open() succeeded */
    void (*write)(void *user, const int16_t *pcm, uint32_t frames);
    void (*close)(void *user);
    void *user;
    /* optional, for free running: input frames the sink wants now (0 = full).  A sink without it is filled per video tick. */
    uint32_t (*want)(void *user);
} port_audio_sink;

/* Free running (Vita default, MP5_AUDIO_THREAD=0 restores the per-tick mix; host: MP5_AUDIO_REALTIME=1): the audio thread mixes whenever
 * the sink wants frames, so sound follows the wall clock and not the game's frame rate, and port_audio_frame / kick / join do nothing.
 * A network session runs in lockstep (per tick, as before), because the game reads sound status. */
void port_audio_set_lockstep(int on);
void port_audio_mix_urgent(void);   /* Vita, from the output thread: the ring is running low (port_audio.c, MP5_AUDIO_MIX_YIELD) */
int port_audio_free_running(void);
/* what the game's "wait until the sounds stopped" loops call: one video frame of sound progress */
void port_audio_wait_frame(void);

/* audio_sync.c */
void port_audio_lock_init(void);
void port_audio_lock(void);
void port_audio_unlock(void);
int port_audio_lock_held(void);
void port_audio_stream_start(void);
void port_audio_stream_stop(void);
void port_audio_stream_flush(void);
int port_audio_on_stream_thread(void);

extern const port_audio_sink port_audio_sink_null;
/* WAV file writer; user = const char * path (NULL -> "mp5_audio.wav") */
port_audio_sink port_audio_sink_wav(const char *path);

/* Select the sink before port_audio_init() (default: wav if MP5_AUDIO_DUMP is set, else null). The struct is copied. */
void port_audio_set_sink(const port_audio_sink *sink);

/* Configures MusyX (32 kHz stereo) and opens the sink. Idempotent; called automatically by AIInit() (msmSysInit). */
void port_audio_init(void);
/* Stops and closes the sink (finalises the WAV). Registered with atexit() after init. */
void port_audio_shutdown(void);
int port_audio_is_init(void);

/* Render at least `frames` frames (rounded up to whole 5 ms cycles) and write them to the sink. Returns frames rendered. */
uint32_t port_audio_pump(uint32_t frames);
/* One video frame at 60 Hz: pump(160 * 200/60 cycles) with exact fractional carry. No-op before init. */
void port_audio_frame(void);
/* Frame-overlapped audio mix worker (Vita): kick before Hu3DExec(), join before msm/retrace.
 * On non-Vita or when MP5_AUDIO_ASYNC=0 these are no-ops and port_audio_frame() runs synchronously. */
void port_audio_frame_kick(void);
void port_audio_frame_join(void);
int port_audio_is_inflight(void);
int port_audio_consume_kicked(void);
void port_audio_cadence_reset(void);

uint64_t port_audio_frames_rendered(void);
/* peak |sample| of the last rendered cycle and of everything since init (for tests / diagnostics) */
int port_audio_peak_last(void);
int port_audio_peak_total(void);

#ifdef __cplusplus
}
#endif
#endif

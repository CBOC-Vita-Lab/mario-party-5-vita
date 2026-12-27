/* MP5 native port: THP movie support (container-independent pieces). The game's own THPSimple.c reads the .thp file through the
 * port DVD layer; what the Dolphin SDK's thp library did in hardware-specific code is provided here:
 *   THPInit(), THPVideoDecode(), THPAudioDecode()  (names/contracts of the SDK, see include/dolphin/thp*.h)
 * plus a few helpers shared with the host test tool. */
#ifndef PORT_THP_PORT_H
#define PORT_THP_PORT_H
#include <stdint.h>
#include "thp_jpeg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ADPCM component -> interleaved native-endian S16 stereo; returns sample frames. */
uint32_t thp_audio_decode(int16_t *out, const uint8_t *audioFrame);

/* One video frame (frame component data) -> GX I8 tiled Y/U/V planes. Returns 0 on success. Chooses the Vita hardware JPEG
 * decoder when built with THP_USE_VITA_JPEG and it works, else the software decoder. */
int thp_video_decode(const uint8_t *data, size_t cap, uint8_t *tileY, uint8_t *tileU, uint8_t *tileV, thp_jpeg_info *info /* may be NULL */);

#ifdef __cplusplus
}
#endif
#endif

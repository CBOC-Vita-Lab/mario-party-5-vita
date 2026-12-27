/* symbols the runtime pieces linked into mp5_audio_test expect from the GX side of the host build */
#include <stddef.h>
void host_gx_notify_write(const void *p, size_t n) { (void)p; (void)n; }
void host_gx_init(void) {}
int gxglue_threaded(void) { return 0; }
void gxglue_irq_wait(void) {}
/* os_host.c (session clock) reads the retrace counter; the audio test has no video, so it stays at 0 */
unsigned int VIGetRetraceCount(void) { return 0; }

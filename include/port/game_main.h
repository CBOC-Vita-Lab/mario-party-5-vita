#ifndef PORT_GAME_MAIN_H
#define PORT_GAME_MAIN_H

/*
 * Hooks between src/game/main.c (TARGET_PC) and the platform layer (port/vita, host test harness).
 *
 * The platform's real entry point (SDL/Vita main, test harness) initialises the OS/SDK/GX/audio shims and then
 * calls game_main(), which is the original `void main(void)` of src/game/main.c renamed. It runs the frame loop
 * until PortFrameBegin() returns 0 (quit requested, harness frame limit reached, ...) and returns 0.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* The game's main (was `void main(void)`). Implemented in src/game/main.c. */
int game_main(void);

/* Called at the very top of every iteration of the frame loop, including iterations skipped by a soft reset or
 * a DVD error wait (poll input/events here). Return 0 to leave the loop and end the game, nonzero to run the frame. */
int PortFrameBegin(void);

/* Called at the end of every executed frame, after HuSysDoneRender (present, frame limiter, harness hooks). */
void PortFrameEnd(void);

/* A game heap block (ptr, size bytes) was freed; its memory may be reused with new contents (GX cache coherence). */
void port_gx_notify_free(const void *ptr, unsigned size);
void port_gx_notify_free_new(const void *ptr, unsigned size); /* a block no earlier picture can have read: no wait */
/* readback1: EFB copies the CPU reads. port_gx_cpu_copy: just before GXCopyTex into [dest, dest+size) (the copy is then read back from the GPU into dest after the
 * picture ran). port_gx_cpu_sync: before the CPU reads or changes [p, p+size) (waits for that read-back; later draws decode the guest bytes). Both are no-ops with the
 * null renderer's picture; call them only under TARGET_PC. */
void port_gx_cpu_copy(void *dest, unsigned size);
void port_gx_cpu_sync(const void *p, unsigned size);
/* port_gx_cpu_drop: the CPU wrote [p, p+size) of a buffer an EFB copy once filled (no read-back needed): the copy texture there no longer shadows the new bytes. */
void port_gx_cpu_drop(const void *p, unsigned size);

/* An overlay was killed (omOvlKill): drop every EFB-copy texture (stale shadow/reflection/water captures must never outlive their scene). */
void port_gx_overlay_reset(void);

#ifdef __cplusplus
}
#endif

#endif

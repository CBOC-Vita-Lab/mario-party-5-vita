/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A thread for work that may take its time: it runs on any core the game and the renderer leave idle (port/runtime/lod_thread.c). */
#ifndef PORT_LOD_THREAD_H
#define PORT_LOD_THREAD_H
int LodThreadStart(void (*drain)(void));   /* 1: drain() runs there after each kick */
void LodThreadKick(void);
#endif

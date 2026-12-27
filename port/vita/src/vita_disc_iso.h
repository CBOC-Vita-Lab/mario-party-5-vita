/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* Opens a raw GameCube disc image and switches the DVD entry points (link wraps in vita_disc_iso.c) over to it.  0 = ok, -1 = failed (logged). */
int mp5_disc_iso_open(const char* path);
int mp5_disc_iso_active(void);
int mp5_disc_iso_read_file(const char* path, unsigned char** out, unsigned* size);   /* whole file (<= 4 MiB) into a malloc buffer */
void mp5_disc_iso_log_stats(void);
void mp5_disc_iso_close(void);                 /* back to the runtime's own DVD entry points */
int mp5_disc_iso_preload(const char* path);    /* whole file into the pinned part of the file cache (MP5_CACHE_MB, default 32); 0 = pinned */
#ifdef __cplusplus
}
#endif

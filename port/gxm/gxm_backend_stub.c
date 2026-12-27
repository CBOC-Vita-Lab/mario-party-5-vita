// MP5_GX_BACKEND=vitagl: the platform code still calls the gxm interface; every call says "not built".
#include "gxm_backend.h"
#include <string.h>
void mp5_gxm_config_defaults(Mp5GxmConfig* c) { memset(c, 0, sizeof *c); c->struct_size = sizeof *c; }
int mp5_gxm_init(const Mp5GxmConfig* c) { (void)c; return -1; }
void mp5_gxm_begin_frame(void) {}
void mp5_gxm_present(void) {}
void mp5_gxm_wait_idle(void) {}
void mp5_gxm_set_display_rect(int x, int y, int w, int h) { (void)x; (void)y; (void)w; (void)h; }
void mp5_gxm_shutdown(void) {}
void mp5_gxm_get_info(Mp5GxmInfo* o) { memset(o, 0, sizeof *o); }
void mp5_gxm_wait_counters(Mp5GxmWait* o) { memset(o, 0, sizeof *o); }
int mp5_gxm_precompile_dump(const char* p, void (*cb)(uint32_t, uint32_t)) { (void)p; (void)cb; return -1; }
int mp5_gxm_export_pack(const char* p) { (void)p; return -1; }
int mp5_gxm_is_active(void) { return 0; }

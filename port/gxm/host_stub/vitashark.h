#pragma once
#include "psp2/gxm.h"
typedef enum shark_opt { SHARK_OPT_SLOW, SHARK_OPT_SAFE, SHARK_OPT_DEFAULT, SHARK_OPT_FAST, SHARK_OPT_UNSAFE } shark_opt;
typedef enum shark_type { SHARK_VERTEX_SHADER, SHARK_FRAGMENT_SHADER } shark_type;
#define SHARK_DISABLE 0
#define SHARK_ENABLE 1
#ifdef __cplusplus
extern "C" {
#endif
int shark_init(const char* path);
void shark_end(void);
void shark_set_allocators(void* (*m)(size_t), void (*f)(void*));
SceGxmProgram* shark_compile_shader_extended(const char* src, uint32_t* size, shark_type type, shark_opt opt, int32_t fastmath, int32_t fastprec, int32_t fastint);
void shark_clear_output(void);
#ifdef __cplusplus
}
#endif

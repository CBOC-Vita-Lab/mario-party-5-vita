/* host harness plumbing: log, quit flag, frame counter */
#include "port/test_env.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include "host.h"
static int s_quit, s_verbose = -1;
static FILE *s_logf;
int host_verbose(void) { if (s_verbose < 0) s_verbose = MP5_TEST_ENV("MP5_VERBOSE") != NULL; return s_verbose; }
void host_log(const char *fmt, ...) {
    va_list a; va_start(a, fmt);
    fputs("[host] ", stderr); vfprintf(stderr, fmt, a); fputc('\n', stderr);
    va_end(a);
}
void host_request_quit(void) { s_quit = 1; }
int host_quit_requested(void) { return s_quit; }

/* host test stub: the game's log function (pc_log_line) that the vendored hdnet_port_log.cpp routes to. In the port it is the platform log. */
#include <stdarg.h>
#include <stdio.h>
extern "C" void pc_log_line(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}
